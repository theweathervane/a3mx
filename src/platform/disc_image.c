/* Disc images: a plain .iso or a .chd (disc_image.h). */
#include "disc_image.h"
#include <libchdr/chd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#endif

#define SECTOR 2048
#define CD_FRAME 2448                 /* a CHD CD frame: 2352 bytes of sector and 96 of subcode */

struct DiscImage {
    FILE *f;
    chd_file *chd;                    /* NULL: a plain ISO, read straight from f */
    uint64_t size;
    /* a CHD: */
    uint32_t hunk_bytes;
    int cd;                           /* 1: CD frames (createcd), 0: the data as it is (createdvd) */
    uint32_t data_at;                 /* CD: where a frame's 2048 bytes of data start */
    uint64_t first_frame;             /* CD: the data track's first frame in the CHD */
    uint8_t *hunk;
    int64_t hunk_now;                 /* the hunk in `hunk`, or -1 */
    char kind[48], sha1[41], codecs[64], error[256];
};

static FILE *open_utf8(const char *path) {
#ifdef _WIN32
    wchar_t wide[4096];
    if (!MultiByteToWideChar(CP_UTF8, 0, path, -1, wide, 4096)) return NULL;
    return _wfopen(wide, L"rb");
#else
    return fopen(path, "rb");
#endif
}

static int seek64(FILE *f, uint64_t at) {
#ifdef _WIN32
    return _fseeki64(f, (__int64)at, SEEK_SET);
#else
    return fseeko(f, (off_t)at, SEEK_SET);
#endif
}

static uint64_t file_size(FILE *f) {
#ifdef _WIN32
    if (_fseeki64(f, 0, SEEK_END)) return 0;
    __int64 n = _ftelli64(f);
#else
    if (fseeko(f, 0, SEEK_END)) return 0;
    off_t n = ftello(f);
#endif
    return n > 0 ? (uint64_t)n : 0;
}

static void codec_name(uint32_t c, char *out, size_t n) {
    for (int i = 0; i < 4; i++) {
        char ch = (char)(c >> (24 - 8 * i));
        out[i] = ch >= 32 && ch < 127 ? ch : '?';
    }
    out[4] = 0;
    for (int i = 3; i > 0 && out[i] == ' '; i--) out[i] = 0;
    (void)n;
}

/* the first track of a CD image: which part of each frame is the data, and where the track starts */
static int cd_layout(DiscImage *d, char *err, size_t errn) {
    char meta[256] = "";
    uint32_t len = 0, tag = 0;
    uint8_t flags = 0;
    int v2 = chd_get_metadata(d->chd, CDROM_TRACK_METADATA2_TAG, 0, meta, sizeof meta - 1, &len, &tag, &flags) == CHDERR_NONE;
    if (!v2 && chd_get_metadata(d->chd, CDROM_TRACK_METADATA_TAG, 0, meta, sizeof meta - 1, &len, &tag, &flags) != CHDERR_NONE) {
        snprintf(err, errn, "a CHD, but not a disc image (no DVD or CD-ROM track information): a hard disk or LaserDisc CHD?");
        return 0;
    }
    meta[len < sizeof meta ? len : sizeof meta - 1] = 0;
    int track = 0, frames = 0, pregap = 0, postgap = 0;
    char type[256] = "", sub[256] = "", pgtype[256] = "", pgsub[256] = "";   /* (each no longer than meta) */
    if (v2) sscanf(meta, CDROM_TRACK_METADATA2_FORMAT, &track, type, sub, &frames, &pregap, pgtype, pgsub, &postgap);
    else sscanf(meta, CDROM_TRACK_METADATA_FORMAT, &track, type, sub, &frames);
    struct { const char *name; uint32_t at; } types[] = {
        { "MODE1", 0 }, { "MODE1_RAW", 16 }, { "MODE2_FORM1", 0 }, { "MODE2_RAW", 24 }, { "MODE2", 8 }, { "MODE2_FORM_MIX", 8 },
    };
    int found = 0;
    for (size_t i = 0; i < sizeof types / sizeof types[0]; i++)
        if (!strcmp(type, types[i].name)) { d->data_at = types[i].at; found = 1; }
    if (!found || frames <= 0) {
        snprintf(err, errn, "a CD CHD whose first track is %s, not a data track (%s)", type[0] ? type : "unknown", meta);
        return 0;
    }
    /* a pregap chdman kept in the file ("V..."): frames before the track's own */
    d->first_frame = pgtype[0] == 'V' && pregap > 0 ? (uint64_t)pregap : 0;
    d->cd = 1;
    d->size = (uint64_t)frames * SECTOR;
    if (d->hunk_bytes % CD_FRAME) { snprintf(err, errn, "a CD CHD with %u-byte hunks (not whole frames)", d->hunk_bytes); return 0; }
    snprintf(d->kind, sizeof d->kind, "CHD (CD, %s)", type);
    return 1;
}

DiscImage *disc_image_open(const char *path, char *err, size_t errn) {
    char dummy[8];
    if (!err) { err = dummy; errn = sizeof dummy; }
    err[0] = 0;
    FILE *f = open_utf8(path);
    if (!f) { snprintf(err, errn, "cannot open %s", path); return NULL; }
    DiscImage *d = (DiscImage *)calloc(1, sizeof *d);
    d->f = f;
    d->hunk_now = -1;
    uint8_t magic[8] = { 0 };
    size_t got = fread(magic, 1, 8, f);
    if (got < 8 || memcmp(magic, "MComprHD", 8)) {            /* a plain image */
        d->size = file_size(f);
        snprintf(d->kind, sizeof d->kind, "ISO");
        return d;
    }
    seek64(f, 0);
    chd_error e = chd_open_file(f, CHD_OPEN_READ, NULL, &d->chd);
    if (e != CHDERR_NONE) {
        if (e == CHDERR_REQUIRES_PARENT) snprintf(err, errn, "a CHD that needs its parent CHD (a diff image): not supported");
        else snprintf(err, errn, "a CHD that cannot be read: %s", chd_error_string(e));
        d->chd = NULL;
        disc_image_close(d);
        return NULL;
    }
    const chd_header *h = chd_get_header(d->chd);
    d->hunk_bytes = h->hunkbytes;
    for (int i = 0; i < 20; i++) snprintf(d->sha1 + 2 * i, 3, "%02x", h->rawsha1[i]);
    for (int i = 0; i < 4 && h->compression[i]; i++) {
        char c[8];
        codec_name(h->compression[i], c, sizeof c);
        size_t used = strlen(d->codecs);
        snprintf(d->codecs + used, sizeof d->codecs - used, "%s%s", used ? ", " : "", c);
    }
    if (!d->codecs[0]) snprintf(d->codecs, sizeof d->codecs, "none");
    char meta[128];
    uint32_t len = 0, tag = 0;
    uint8_t flags = 0;
    if (chd_get_metadata(d->chd, DVD_METADATA_TAG, 0, meta, sizeof meta, &len, &tag, &flags) == CHDERR_NONE) {
        d->size = h->logicalbytes;
        snprintf(d->kind, sizeof d->kind, "CHD (DVD)");
    } else if (!cd_layout(d, err, errn)) {
        disc_image_close(d);
        return NULL;
    } else d->sha1[0] = 0;           /* a CD image's recorded SHA-1 is of its whole frames, not the ISO's bytes */
    d->hunk = (uint8_t *)malloc(d->hunk_bytes);
    if (!d->hunk || d->hunk_bytes == 0) { snprintf(err, errn, "a CHD with %u-byte hunks", d->hunk_bytes); disc_image_close(d); return NULL; }
    return d;
}

void disc_image_close(DiscImage *d) {
    if (!d) return;
    if (d->chd) chd_close(d->chd);       /* (chd_open_file never closes the FILE) */
    if (d->f) fclose(d->f);
    free(d->hunk);
    free(d);
}

uint64_t disc_image_size(const DiscImage *d) { return d->size; }
const char *disc_image_error(const DiscImage *d) { return d->error; }
const char *disc_image_kind(const DiscImage *d) { return d->kind; }
int disc_image_is_chd(const DiscImage *d) { return d->chd != NULL; }
const char *disc_image_chd_sha1(const DiscImage *d) { return d->sha1; }
const char *disc_image_chd_codecs(const DiscImage *d) { return d->codecs; }

/* the CHD's logical bytes [at, at+n) that lie in one hunk */
static int chd_bytes(DiscImage *d, uint64_t at, uint8_t *out, size_t n) {
    uint64_t hunk = at / d->hunk_bytes;
    if ((int64_t)hunk != d->hunk_now) {
        d->hunk_now = -1;
        chd_error e = chd_read(d->chd, (uint32_t)hunk, d->hunk);
        if (e != CHDERR_NONE) {
            snprintf(d->error, sizeof d->error, "hunk %llu of the CHD cannot be read: %s", (unsigned long long)hunk, chd_error_string(e));
            return -1;
        }
        d->hunk_now = (int64_t)hunk;
    }
    memcpy(out, d->hunk + at % d->hunk_bytes, n);
    return 0;
}

int disc_image_read(DiscImage *d, uint64_t offset, void *out, size_t n) {
    uint8_t *o = (uint8_t *)out;
    d->error[0] = 0;
    if (offset > d->size || n > d->size - offset) { snprintf(d->error, sizeof d->error, "past the end of the disc"); return -1; }
    if (!d->chd) {
        if (seek64(d->f, offset) || fread(o, 1, n, d->f) != n) { snprintf(d->error, sizeof d->error, "the image cannot be read"); return -1; }
        return 0;
    }
    while (n) {
        uint64_t at;
        size_t take;
        if (d->cd) {                                         /* a frame's data: never across a hunk (whole frames per hunk) */
            uint64_t sector = offset / SECTOR;
            uint32_t in = (uint32_t)(offset % SECTOR);
            take = SECTOR - in < n ? SECTOR - in : n;
            at = (d->first_frame + sector) * CD_FRAME + d->data_at + in;
        } else {
            uint32_t in = (uint32_t)(offset % d->hunk_bytes);
            take = d->hunk_bytes - in < n ? d->hunk_bytes - in : n;
            at = offset;
        }
        if (chd_bytes(d, at, o, take)) return -1;
        o += take; offset += take; n -= take;
    }
    return 0;
}
