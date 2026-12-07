/* IoFileMgrForUser, StdioForUser and sceUmdUser: the disc is the extracted ISO folder, ms0: is saves/.
 *
 * Archives from assets/ (docs/ASSET_LOADING.md): when rt_assets_root is set and a .pac opened from
 * the disc's data folder has an unpacked folder there (the one index.json names for it, with its
 * manifest.json; assets/LAYOUT.md), the descriptor is
 * served from an image of the archive built from that folder instead of the disc file. The game's
 * loaders make the same calls either way, so their timing is unchanged. */
#include "rt.h"
#include "asset_pac.h"
#include "asset_pack.h"
#include "perf.h"
#include "version.h"
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <sys/stat.h>
#ifdef _WIN32
#include <direct.h>
#define fseeko _fseeki64
#define ftello _ftelli64
#endif

char rt_disc_root[1024];
char rt_save_root[1024];
char rt_assets_root[1024];             /* assets/<region>, or empty: everything from the disc */
int rt_disc_archives;                  /* --disc-archives: the archives from the disc all the same (assets/'s
                                          own files, strings.txt and the extensions' pictures, still read) */
char rt_pack_path[1100];               /* --pack FILE; empty: <work>/assets-<region>.pack */
int rt_no_pack;                        /* --no-pack: every archive built from its folder (tests, mods) */

/* f: a host file; or mem: an archive built from assets/ (f then NULL), read at mem_pos */
typedef struct { FILE *f; char path[512]; int64_t async_result; int async_pending;
                 uint8_t *mem; size_t mem_size, mem_pos; } Fd;
static int fd_open(const Fd *d) { return d->f || d->mem; }
#define MAX_FD 64
static Fd fds[MAX_FD];

/* PSP path (disc0:/PSP_GAME/...) to host path. Returns 0 if the device is unknown. */
static int host_path(const char *psp, char *out, size_t n) {
    const char *colon = strchr(psp, ':');
    if (!colon) return 0;
    size_t dl = (size_t)(colon - psp);
    char dev[16] = {0};
    if (dl >= sizeof dev) return 0;
    for (size_t i = 0; i < dl; i++) dev[i] = (char)tolower((unsigned char)psp[i]);
    const char *root;
    if (!strncmp(dev, "disc", 4) || !strncmp(dev, "umd", 3)) root = rt_disc_root;
    else if (!strncmp(dev, "ms", 2) || !strncmp(dev, "fatms", 5)) root = rt_save_root;
    else return 0;
    const char *rest = colon + 1;
    while (*rest == '/' || *rest == '\\') rest++;
    snprintf(out, n, "%s/%s", root, rest);
    return 1;
}

static FILE *open_ci(const char *path, const char *mode) {
    FILE *f = fopen(path, mode);
    if (f) return f;
    /* the disc is case-insensitive; try lower and upper case of the last component */
    char tmp[1024]; strncpy(tmp, path, sizeof tmp - 1); tmp[sizeof tmp - 1] = 0;
    char *slash = strrchr(tmp, '/');
    char *p = slash ? slash + 1 : tmp;
    for (char *q = p; *q; q++) *q = (char)tolower((unsigned char)*q);
    if ((f = fopen(tmp, mode))) return f;
    for (char *q = p; *q; q++) *q = (char)toupper((unsigned char)*q);
    return fopen(tmp, mode);
}

/* ---------------------------------------------------------------- archives from assets/ */
/* The archive name if `psp` is a .pac in the disc's data folder (disc0:/PSP_GAME/USRDIR/<r>/data/). */
static int data_archive(const char *psp, char *stem, size_t n) {
    const char *colon = strchr(psp, ':');
    if (!colon || (strncmp(psp, "disc", 4) && strncmp(psp, "umd", 3))) return 0;
    const char *name = strrchr(psp, '/');
    if (!name || name - psp < 5 || strncmp(name - 5, "/data", 5)) return 0;
    name++;
    size_t len = strlen(name);
    if (len < 5 || len - 4 >= n) return 0;
    const char *ext = name + len - 4;
    if (ext[0] != '.' || tolower((unsigned char)ext[1]) != 'p' || tolower((unsigned char)ext[2]) != 'a' || tolower((unsigned char)ext[3]) != 'c') return 0;
    for (size_t i = 0; i < len - 4; i++) stem[i] = (char)tolower((unsigned char)name[i]);
    stem[len - 4] = 0;
    return 1;
}

static unsigned asset_opens, asset_fallbacks, pack_opens, pack_stale;
static AssetPack *pack;                /* the asset pack (asset_pack.h), or NULL: every archive from its folder */
static int old_layout_said;   /* for the end-of-run report */

/* What was last said about each modded archive, so the log does not repeat it on every load. */
static struct { char stem[48]; unsigned hash; } said[64];
static int said_before(const char *stem, const char *text) {
    unsigned h = 2166136261u;
    for (const char *p = text; *p; p++) h = (h ^ (unsigned char)*p) * 16777619u;
    int free_slot = -1;
    for (int i = 0; i < 64; i++) {
        if (!said[i].stem[0]) { if (free_slot < 0) free_slot = i; continue; }
        if (!strcmp(said[i].stem, stem)) { if (said[i].hash == h) return 1; said[i].hash = h; return 0; }
    }
    if (free_slot >= 0) { snprintf(said[free_slot].stem, sizeof said[0].stem, "%s", stem); said[free_slot].hash = h; }
    return 0;
}

static uint8_t *read_whole(const char *path, size_t *n) {
    FILE *f = open_ci(path, "rb");
    if (!f) return NULL;
    fseeko(f, 0, SEEK_END); int64_t len = ftello(f); fseeko(f, 0, SEEK_SET);
    uint8_t *b = len > 0 ? malloc((size_t)len) : NULL;
    if (b && fread(b, 1, (size_t)len, f) != (size_t)len) { free(b); b = NULL; }
    fclose(f);
    *n = b ? (size_t)len : 0;
    return b;
}

/* stat with the disc's case-insensitive names, as open_ci */
static int stamp_ci(const char *path, int64_t *size, int64_t *t) {
    if (asset_file_stamp(path, size, t) == 0) return 0;
    char tmp[1024]; snprintf(tmp, sizeof tmp, "%s", path);
    char *slash = strrchr(tmp, '/');
    char *p = slash ? slash + 1 : tmp;
    for (char *q = p; *q; q++) *q = (char)tolower((unsigned char)*q);
    if (asset_file_stamp(tmp, size, t) == 0) return 0;
    for (char *q = p; *q; q++) *q = (char)toupper((unsigned char)*q);
    if (asset_file_stamp(tmp, size, t) == 0) return 0;
    *size = -1; *t = 0;
    return -1;
}

/* The archive from the pack, when nothing it was built from has changed since: 1 served (img filled;
   with size_only just img->size), -1 the pack says to read it from the disc (the reason logged as a
   build from the folder would), 0 not in the pack or changed since (build it from the folder). */
static int pack_archive(const char *stem, const char *folder, const char *disc_path, PacImage *img, int size_only) {
    int i = pack ? asset_pack_find(pack, stem) : -1;
    if (i < 0) return 0;
    const PackArchive *a = &pack->arch[i];
    int64_t ds, dt;
    stamp_ci(disc_path, &ds, &dt);
    char why[600];
    if (!asset_pack_fresh(pack, i, rt_assets_root, ds, dt, why, sizeof why)) {
        pack_stale++;
        char text[700];
        snprintf(text, sizeof text, "pack: %s", why);
        if (!said_before(stem, text)) rt_log("assets: %s.pac from its folder (%s since the pack was made)", stem, why);
        return 0;
    }
    if (a->check < 0) {
        asset_fallbacks++;
        if (!said_before(stem, a->report)) {
            if (a->check == -2) rt_log("assets: %s.pac from the disc: %s", stem, a->report);
            else rt_log("assets: %s.pac from the disc: %s (%s)", stem, a->report, folder);
        }
        return -1;
    }
    if (size_only) { img->data = NULL; img->size = a->size; img->notes[0] = 0; return 1; }
    if (asset_pack_read(pack, i, img) != 0) return 0;
    pack_opens++;
    char rep[2048];
    snprintf(rep, sizeof rep, "%s", a->report);
    if (a->notes[0]) {
        size_t used = strlen(rep);
        snprintf(rep + used, sizeof rep - used, "%s%s", used ? "; " : "", a->notes);
    }
    if (rep[0] && !said_before(stem, rep)) rt_log("assets: %s.pac from %s: %s", stem, folder, rep);
    return 1;
}

/* The archive `psp` built from assets/ (or taken from the pack), or 0 to read it from the disc (no
   folder for it, or the folder cannot be used: the reason is logged). size_only: only img->size is
   needed (sceIoGetstat); img->data may then be NULL. */
static int asset_archive_build(const char *psp, const char *disc_path, PacImage *img, int size_only) {
    char stem[48], folder[1200], manifest[1300];
    if (!rt_assets_root[0] || rt_disc_archives || !data_archive(psp, stem, sizeof stem)) return 0;
    int where = asset_index_folder(rt_assets_root, stem, folder, sizeof folder);
    if (where > 0) return 0;                   /* the index has no folder for it */
    if (where < 0 && !old_layout_said) {
        old_layout_said = 1;
        rt_log("assets: no index.json in %s: using the layout from before 0.37.0 (pac/<archive>/); "
               "run tools/extract_assets.py again to move to the new one (your edits are carried over)", rt_assets_root);
    }
    snprintf(manifest, sizeof manifest, "%s/manifest.json", folder);
    struct stat s;
    if (stat(manifest, &s) != 0) return 0;
    {   int from_pack = pack_archive(stem, folder, disc_path, img, size_only);
        if (from_pack) return from_pack > 0; }
    char err[512];
    if (asset_pac_build(folder, img, err, sizeof err) != 0) {
        asset_fallbacks++;
        if (!said_before(stem, err)) rt_log("assets: %s.pac from the disc: %s", stem, err);
        return 0;
    }
    size_t dn = 0;
    uint8_t *disc = read_whole(disc_path, &dn);
    char report[2048];
    int ok = asset_pac_check(img, disc, dn, report, sizeof report);
    free(disc);
    if (ok < 0) {
        asset_fallbacks++;
        if (!said_before(stem, report)) rt_log("assets: %s.pac from the disc: %s (%s)", stem, report, folder);
        pac_image_free(img);
        return 0;
    }
    if (img->notes[0]) {                       /* entries from edited PNGs, or PNGs that could not be used */
        size_t used = strlen(report);
        snprintf(report + used, sizeof report - used, "%s%s", used ? "; " : "", img->notes);
    }
    if (report[0] && !said_before(stem, report)) rt_log("assets: %s.pac from %s: %s", stem, folder, report);
    return 1;
}

/* How long the game's thread waits for its archives (rt_io_report): each open served from assets/,
   from the pack or built from its folder, timed whole; one slower than 20 ms is logged once. */
static uint64_t open_us_total, open_us_max;
static unsigned open_timed;
static char open_slowest[48];
static int asset_archive_ex(const char *psp, const char *disc_path, PacImage *img, int size_only) {
    if (size_only) return asset_archive_build(psp, disc_path, img, 1);
    unsigned packed = pack_opens;
    uint64_t t0 = perf_now_us();
    int r = asset_archive_build(psp, disc_path, img, 0);
    if (r != 1) return r;
    uint64_t us = perf_now_us() - t0;
    char stem[48];
    if (!data_archive(psp, stem, sizeof stem)) snprintf(stem, sizeof stem, "?");
    open_us_total += us; open_timed++;
    if (us > open_us_max) { open_us_max = us; snprintf(open_slowest, sizeof open_slowest, "%s", stem); }
    static char slow_said[64][48];               /* (said_before keeps one message per stem: its own list) */
    int seen = 0, slot = -1;
    for (int i = 0; i < 64 && !seen; i++) {
        if (!slow_said[i][0]) { if (slot < 0) slot = i; }
        else if (!strcmp(slow_said[i], stem)) seen = 1;
    }
    if (us > 20000 && !seen) {
        if (slot >= 0) snprintf(slow_said[slot], sizeof slow_said[0], "%s", stem);
        rt_log("assets: %s.pac took %.1f ms (%s)", stem, (double)us / 1000.0, pack_opens != packed ? "from the pack" : "from its folder");
    }
    return r;
}
static int asset_archive(const char *psp, const char *disc_path, PacImage *img) { return asset_archive_ex(psp, disc_path, img, 0); }

/* Opening assets/ ahead (0.179.1). The first time a file is opened after the computer starts, or
 * after the virus scanner's definitions change, Windows scans it (Defender: about 2 - 3 ms a file on
 * the RTX 4070 laptop), and an archive's folder holds 15 to 100 files (raw entries, .pad files, PNGs).
 * So the first time a fighter or stage was built from assets/ the game's thread stood still for 50 -
 * 300 ms as its fight began, though every byte was already on the disk. A thread of low priority now
 * opens (and closes: nothing is read, nothing kept) each file under assets/ that a build always opens
 * once at the start, the fighters' and stages' folders first, so the scan is done before the game
 * asks. Left out: PNGs and TXTs (opened only when edited after their raw file) and sprites/ folders
 * (tools/sprites.py: thousands of PNGs, the same). It touches nothing the game uses: what the game is
 * given and when stay the same. Not with --fast (tests). */
#ifdef A3MX_SDL
#include <SDL3/SDL.h>
static SDL_Thread *warm_thread;
static SDL_AtomicInt warm_stop;
static int warm_files;                       /* (read by the main thread only after the thread has ended) */
static uint64_t warm_us;
static void warm_dir(const char *dir);
static SDL_EnumerationResult SDLCALL warm_entry(void *ud, const char *dirname, const char *fname) {
    (void)ud;
    if (SDL_GetAtomicInt(&warm_stop)) return SDL_ENUM_FAILURE;
    char path[1400];
    snprintf(path, sizeof path, "%s%s", dirname, fname);     /* (dirname ends with a separator) */
    SDL_PathInfo info;
    if (!SDL_GetPathInfo(path, &info)) return SDL_ENUM_CONTINUE;
    size_t n = strlen(fname);
    if (info.type == SDL_PATHTYPE_DIRECTORY) { if (SDL_strcasecmp(fname, "sprites")) warm_dir(path); }
    else if (info.type == SDL_PATHTYPE_FILE && !(n > 4 && (!SDL_strcasecmp(fname + n - 4, ".png") || !SDL_strcasecmp(fname + n - 4, ".txt")))) {
        SDL_IOStream *f = SDL_IOFromFile(path, "rb");
        if (f) { SDL_CloseIO(f); warm_files++; }
    }
    return SDL_GetAtomicInt(&warm_stop) ? SDL_ENUM_FAILURE : SDL_ENUM_CONTINUE;
}
static void warm_dir(const char *dir) { SDL_EnumerateDirectory(dir, warm_entry, NULL); }
/* characters/<fighter>/fighter: each fighter's own folder */
static SDL_EnumerationResult SDLCALL warm_fighter(void *ud, const char *dirname, const char *fname) {
    (void)ud;
    char path[1400];
    snprintf(path, sizeof path, "%s%s/fighter", dirname, fname);
    SDL_PathInfo info;
    if (SDL_GetPathInfo(path, &info) && info.type == SDL_PATHTYPE_DIRECTORY) warm_dir(path);
    return SDL_GetAtomicInt(&warm_stop) ? SDL_ENUM_FAILURE : SDL_ENUM_CONTINUE;
}
static int SDLCALL warm_main(void *ud) {
    (void)ud;
    uint64_t t0 = perf_now_us();
    SDL_SetCurrentThreadPriority(SDL_THREAD_PRIORITY_LOW);
    char path[1100];
    snprintf(path, sizeof path, "%s/characters", rt_assets_root);
    SDL_EnumerateDirectory(path, warm_fighter, NULL);       /* what a fight opens first */
    snprintf(path, sizeof path, "%s/stages", rt_assets_root);
    warm_dir(path);
    warm_dir(rt_assets_root);                               /* then the rest (opened again: quick) */
    warm_us = perf_now_us() - t0;
    return 0;
}
static void warm_start(void) {
    extern int rt_realtime;
    if (!rt_realtime) return;
    warm_thread = SDL_CreateThread(warm_main, "assets ahead", NULL);
}
static void warm_end(void) {
    if (!warm_thread) return;
    SDL_SetAtomicInt(&warm_stop, 1);
    SDL_WaitThread(warm_thread, NULL); warm_thread = NULL;
    if (warm_us) rt_log("assets: %d files opened ahead in %.1f s", warm_files, (double)warm_us / 1e6);
    else rt_log("assets: %d files opened ahead before the end (stopped)", warm_files);
}
#else
static void warm_start(void) {}
static void warm_end(void) {}
#endif

void rt_io_report(void) {
    if (rt_assets_root[0] && rt_disc_archives) rt_log("assets: every archive from the disc (--disc-archives), %s's own files used", rt_assets_root);
    else if (rt_assets_root[0]) rt_log("assets: %u archive opens served from %s (%u from the pack, %u built from their folders), %u from the disc instead",
                                       asset_opens, rt_assets_root, pack_opens, asset_opens - pack_opens, asset_fallbacks);
    if (rt_assets_root[0] && !rt_disc_archives && open_timed)
        rt_log("assets: archive opens took %.1f ms in all, slowest %.1f ms (%s)",
               (double)open_us_total / 1000.0, (double)open_us_max / 1000.0, open_slowest);
    warm_end();
    if (pack) { asset_pack_close(pack); pack = NULL; }
}

/* The asset pack (asset_pack.h): <work>/assets-<region>.pack, made by a3mx-pack (the build, the
   launcher's Repack). Without one, or with one made by another version or for another index.json,
   every archive is built from its folder as before 0.299.0, and the files are opened ahead. */
static void pack_open(void) {
    extern const char *rt_work_dir;
    if (rt_no_pack || rt_disc_archives) return;
    char path[1100];
    if (rt_pack_path[0]) snprintf(path, sizeof path, "%s", rt_pack_path);
    else {
        const char *region = strrchr(rt_assets_root, '/');
        snprintf(path, sizeof path, "%s/assets-%s.pack", rt_work_dir, region ? region + 1 : rt_assets_root);
    }
    char why[400];
    uint64_t t0 = perf_now_us();
    pack = asset_pack_open(path, A3MX_VERSION, rt_assets_root, why, sizeof why);
    double ms = (double)(perf_now_us() - t0) / 1000.0;
    if (pack) rt_log("assets: the pack %s (%u archives, made by %s) opened in %.1f ms", path, pack->count, pack->builder, ms);
    else rt_log("assets: no pack used (%s: %s): archives are built from their folders (make one: the launcher's Repack, "
                "or build again)", path, why);
}

void rt_io_init(void) {
    if (rt_assets_root[0]) {
        rt_log("assets: archives with a folder in %s (index.json) are loaded from it", rt_assets_root);
        pack_open();
        if (!pack) warm_start();   /* with the pack, the game opens one file, not each folder's (0.299.0) */
    }
}

/* The folder of the last archive the game opened from the disc's data folder (disc0:/PSP_GAME/USRDIR/<r>/data),
   for rt_archive_read */
static char data_dir[256];

/* An archive of the disc's data folder read whole for an extension (not through the game): from assets/
   when the game's own opens would take it from there, else the disc. NULL if the game has opened no
   archive yet or it can't be read. free() it. */
uint8_t *rt_archive_read(const char *name, size_t *n) {
    *n = 0;
    if (!data_dir[0]) return NULL;
    char psp[512], hp[1024];
    snprintf(psp, sizeof psp, "%s/%s", data_dir, name);
    if (!host_path(psp, hp, sizeof hp)) return NULL;
    PacImage img;
    if (asset_archive(psp, hp, &img)) {
        uint8_t *b = malloc(img.size);
        if (b) { memcpy(b, img.data, img.size); *n = img.size; }
        pac_image_free(&img);
        return b;
    }
    return read_whole(hp, n);
}

void hle_sceIoOpen(Cpu *c) {
    const char *p = rt_str(ARG(0)); uint32_t flags = ARG(1);
    char hp[1024];
    if (!p || !host_path(p, hp, sizeof hp)) { TRACE("sceIoOpen %s: unknown device", p ? p : "(null)"); RET(ERR_FILE_NOT_FOUND); }
    { char stem[48];
      if (data_archive(p, stem, sizeof stem)) { const char *slash = strrchr(p, '/'); size_t k = (size_t)(slash - p);
          if (k < sizeof data_dir) { memcpy(data_dir, p, k); data_dir[k] = 0; } } }
    if (!(flags & 0x0002)) {                    /* read-only: an archive from assets/? */
        PacImage img;
        if (asset_archive(p, hp, &img)) {
            for (int i = 3; i < MAX_FD; i++) if (!fd_open(&fds[i])) {
                Fd *d = &fds[i];
                asset_opens++;
                d->f = NULL; d->mem = img.data; d->mem_size = img.size; d->mem_pos = 0; d->async_pending = 0;
                strncpy(d->path, p, sizeof d->path - 1);
                TRACE("sceIoOpen %s -> fd %d (from assets)", p, i);
                RET(i);
            }
            pac_image_free(&img); RET(0x80020320);
        }
    }
    const char *mode = "rb";
    if (flags & 0x0002) mode = (flags & 0x0200) ? ((flags & 0x0400) ? "w+b" : "r+b") : "r+b";
    if ((flags & 0x0002) && (flags & 0x0400)) mode = "w+b";
    if ((flags & 0x0002) && (flags & 0x0100)) mode = "a+b";
    FILE *f = open_ci(hp, mode);
    if (!f && (flags & 0x0200)) f = open_ci(hp, "w+b");
    if (!f) { TRACE("sceIoOpen %s -> not found", p); RET(ERR_FILE_NOT_FOUND); }
    for (int i = 3; i < MAX_FD; i++) if (!fd_open(&fds[i])) {
        fds[i].f = f; fds[i].mem = NULL; strncpy(fds[i].path, p, sizeof fds[i].path - 1); fds[i].async_pending = 0;
        TRACE("sceIoOpen %s -> fd %d", p, i);
        RET(i);
    }
    fclose(f); RET(0x80020320);
}
void hle_sceIoClose(Cpu *c) {
    uint32_t fd = ARG(0);
    if (fd >= MAX_FD || !fd_open(&fds[fd])) RET(ERR_BAD_FD);
    if (fds[fd].f) fclose(fds[fd].f);
    free(fds[fd].mem);
    fds[fd].f = NULL; fds[fd].mem = NULL; RET(0);
}
static int64_t do_read(uint32_t fd, uint32_t buf, uint32_t size) {
    if (fd >= MAX_FD || !fd_open(&fds[fd])) return (int32_t)ERR_BAD_FD;
    Fd *d = &fds[fd];
    if (d->mem) {
        size_t n = d->mem_pos < d->mem_size ? d->mem_size - d->mem_pos : 0;
        if (n > size) n = size;
        memcpy(HOST(buf), d->mem + d->mem_pos, n);
        d->mem_pos += n;
        return (int64_t)n;
    }
    int64_t got = (int64_t)fread(HOST(buf), 1, size, d->f);
    { extern uint64_t rt_io_read_bytes; if (got > 0) rt_io_read_bytes += (uint64_t)got; }   /* perf.c: loads during a hitch */
    return got;
}
/* --io-faults (tests): every Nth call of a kind fails as a real disc can, so the game's retry paths
   run. Deterministic: the same calls fail in every run. */
int rt_io_fault_busy, rt_io_fault_error, rt_io_fault_poll, rt_io_fault_read;
static unsigned io_async_calls, io_poll_calls, io_read_calls;
#define ERR_ASYNC_BUSY 0x80020329u
#define ERR_IO_FAULT   0x80010005u
void hle_sceIoRead(Cpu *c) {
    io_read_calls++;
    if (rt_io_fault_read && io_read_calls % (unsigned)rt_io_fault_read == 0) RET(ERR_IO_FAULT);
    RET((uint32_t)do_read(ARG(0), ARG(1), ARG(2)));
}
void hle_sceIoReadAsync(Cpu *c) {
    uint32_t fd = ARG(0);
    if (fd >= MAX_FD || !fd_open(&fds[fd])) RET(ERR_BAD_FD);
    io_async_calls++;
    if (rt_io_fault_busy && io_async_calls % (unsigned)rt_io_fault_busy < 2) RET(ERR_ASYNC_BUSY);   /* two in a row: a retry can find it still busy */
    if (rt_io_fault_error && io_async_calls % (unsigned)rt_io_fault_error == 0) RET(ERR_IO_FAULT);
    fds[fd].async_result = do_read(fd, ARG(1), ARG(2)); fds[fd].async_pending = 1;
    RET(0);
}
void hle_sceIoPollAsync(Cpu *c) {
    uint32_t fd = ARG(0), res = ARG(1);
    if (fd >= MAX_FD || !fd_open(&fds[fd])) RET(ERR_BAD_FD);
    if (!fds[fd].async_pending) RET(1);          /* nothing pending */
    io_poll_calls++;
    if (rt_io_fault_poll && io_poll_calls % (unsigned)rt_io_fault_poll == 0) RET(1);   /* not finished yet */
    if (res) { WW(res, (uint32_t)fds[fd].async_result); WW(res + 4, (uint32_t)((uint64_t)fds[fd].async_result >> 32)); }
    fds[fd].async_pending = 0;
    RET(0);
}
void hle_sceIoWrite(Cpu *c) {
    uint32_t fd = ARG(0), buf = ARG(1), size = ARG(2);
    if (fd == 1 || fd == 2) { rt_log("[game] %.*s", (int)size, (char *)HOST(buf)); RET(size); }
    if (fd >= MAX_FD || !fds[fd].f) RET(ERR_BAD_FD);
    RET(fwrite(HOST(buf), 1, size, fds[fd].f));
}
void hle_sceIoLseek(Cpu *c) {
    uint32_t fd = ARG(0); int64_t off = (int64_t)ARG64(2); int whence = (int)ARG(4);
    if (fd >= MAX_FD || !fd_open(&fds[fd])) RET64((int64_t)(int32_t)ERR_BAD_FD);
    if (fds[fd].mem) {
        Fd *d = &fds[fd];
        int64_t pos = (whence == 1 ? (int64_t)d->mem_pos : whence == 2 ? (int64_t)d->mem_size : 0) + off;
        if (pos < 0) RET64((int64_t)(int32_t)0x80010016);   /* EINVAL, as a seek before the start */
        d->mem_pos = (size_t)pos;
        RET64(pos);
    }
    fseeko(fds[fd].f, off, whence == 1 ? SEEK_CUR : whence == 2 ? SEEK_END : SEEK_SET);
    RET64(ftello(fds[fd].f));
}
void hle_sceIoGetstat(Cpu *c) {
    const char *p = rt_str(ARG(0)); uint32_t st = ARG(1);
    char hp[1024]; struct stat s;
    if (!p || !host_path(p, hp, sizeof hp) || stat(hp, &s) != 0) RET(ERR_FILE_NOT_FOUND);
    {   /* an archive from assets/ has the size of its image */
        PacImage img;
        if (asset_archive_ex(p, hp, &img, 1)) { s.st_size = (off_t)img.size; pac_image_free(&img); }
    }
    memset(HOST(st), 0, 0x58);
    int dir = (s.st_mode & S_IFDIR) != 0;
    WW(st + 0, dir ? 0x11FF : 0x21FF);           /* mode */
    WW(st + 4, dir ? 0x10 : 0x20);               /* attr */
    WW(st + 8, (uint32_t)s.st_size); WW(st + 12, (uint32_t)((uint64_t)s.st_size >> 32));
    RET(0);
}
void hle_sceIoRename(Cpu *c) {
    char a[1024], b[1024];
    if (!host_path(rt_str(ARG(0)), a, sizeof a) || !host_path(rt_str(ARG(1)), b, sizeof b)) RET(ERR_FILE_NOT_FOUND);
    RET(rename(a, b) == 0 ? 0 : ERR_FILE_NOT_FOUND);
}
/* Devices: only the memory stick (fatms0:/ms0:) is asked anything; it is always inserted, never full. */
void hle_sceIoDevctl(Cpu *c) {
    const char *dev = rt_str(ARG(0)); uint32_t cmd = ARG(1), argp = ARG(2), argl = ARG(3), outp = ARG(4);
    TRACE("sceIoDevctl %s cmd=%08X", dev ? dev : "", cmd);
    switch (cmd) {
    case 0x02415821:                               /* register insert/eject callback: fire "inserted" now */
        if (argp && argl >= 4) rt_notify_callback(RW(argp), 1);
        RET(0);
    case 0x02415822: RET(0);                       /* unregister it */
    case 0x02415823: RET(0);                       /* set FAT state */
    case 0x02425823: if (outp) WW(outp, 1); RET(0);   /* FAT enabled / stick inserted */
    case 0x02425824: if (outp) WW(outp, 0); RET(0);   /* not write-protected */
    case 0x02425818:                               /* capacity: pointer to {max, free clusters, max sectors, sector size, count} */
        if (argp && argl >= 4) {
            uint32_t d = RW(argp);
            uint32_t clusters = (uint32_t)((uint64_t)1 << 30) / 0x8000u;   /* 1 GB free in 32 KB clusters */
            WW(d, clusters); WW(d + 4, clusters); WW(d + 8, clusters); WW(d + 12, 0x200); WW(d + 16, 0x40);
        }
        RET(0);
    default: RET(0);
    }
}

void hle_sceKernelStdin(Cpu *c) { RET(0); }
void hle_sceKernelStdout(Cpu *c) { RET(1); }
void hle_sceKernelStderr(Cpu *c) { RET(2); }

void hle_sceUmdCheckMedium(Cpu *c) { RET(1); }
void hle_sceUmdActivate(Cpu *c) { RET(0); }
void hle_sceUmdWaitDriveStat(Cpu *c) { RET(0); }
void hle_sceUmdGetDriveStat(Cpu *c) { RET(0x32); }   /* present | ready | readable */
