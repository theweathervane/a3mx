/* The asset pack: see asset_pack.h. */
#include "asset_pack.h"
#include <ctype.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <io.h>
#define fseeko _fseeki64
#define ftello _ftelli64
#endif

uint64_t pack_hash(const void *p, size_t n) {
    const uint8_t *b = p;
    uint64_t h = 14695981039346656037ull;
    for (size_t i = 0; i < n; i++) h = (h ^ b[i]) * 1099511628211ull;
    return h;
}

static uint32_t rd32(const uint8_t *p) { return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24; }
static uint64_t rd64(const uint8_t *p) { return (uint64_t)rd32(p) | (uint64_t)rd32(p + 4) << 32; }
static void wr32(uint8_t *p, uint32_t v) { for (int i = 0; i < 4; i++) p[i] = (uint8_t)(v >> (8 * i)); }
static void wr64(uint8_t *p, uint64_t v) { for (int i = 0; i < 8; i++) p[i] = (uint8_t)(v >> (8 * i)); }

static void say(char *why, size_t whyn, const char *fmt, ...) {
    if (!why || !whyn) return;
    va_list ap; va_start(ap, fmt); vsnprintf(why, whyn, fmt, ap); va_end(ap);
}

static int stem_cmp(const char *a, const char *b) {
    for (;; a++, b++) {
        int x = tolower((unsigned char)*a), y = tolower((unsigned char)*b);
        if (x != y || !x) return x - y;
    }
}

/* ---------------------------------------------------------------- reading */
void asset_pack_close(AssetPack *p) {
    if (!p) return;
    if (p->f) fclose(p->f);
    free(p->arch); free(p->deps); free(p->strings); free(p);
}

static int read_at(FILE *f, uint64_t off, void *buf, size_t n) {
    return fseeko(f, (int64_t)off, SEEK_SET) == 0 && fread(buf, 1, n, f) == n ? 0 : -1;
}

AssetPack *asset_pack_open(const char *path, const char *builder, const char *assets_root, char *why, size_t whyn) {
    FILE *f = fopen(path, "rb");
    if (!f) { say(why, whyn, "no pack"); return NULL; }
    uint8_t h[PACK_HEADER];
    if (fread(h, 1, sizeof h, f) != sizeof h || memcmp(h, PACK_MAGIC, 8)) { fclose(f); say(why, whyn, "not a pack"); return NULL; }
    if (rd32(h + 8) != PACK_VERSION) { fclose(f); say(why, whyn, "pack format %u (this game reads %u)", rd32(h + 8), PACK_VERSION); return NULL; }
    AssetPack *p = calloc(1, sizeof *p);
    if (!p) { fclose(f); say(why, whyn, "out of memory"); return NULL; }
    p->f = f;
    snprintf(p->path, sizeof p->path, "%s", path);
    p->count = rd32(h + 12); p->ndeps = rd32(h + 16);
    uint32_t nstr = rd32(h + 20);
    uint64_t table = rd64(h + 24), deps = rd64(h + 32), strings = rd64(h + 40);
    p->index_size = (int64_t)rd64(h + 48); p->index_time = (int64_t)rd64(h + 56);
    memcpy(p->builder, h + 64, 32); p->builder[32] = 0;
    memcpy(p->region, h + 96, 16); p->region[16] = 0;
    if (builder && strcmp(builder, p->builder)) {
        say(why, whyn, "made by %s, this is %s", p->builder[0] ? p->builder : "?", builder);
        asset_pack_close(p); return NULL;
    }
    if (assets_root) {
        char ip[1200]; int64_t s, t;
        snprintf(ip, sizeof ip, "%s/index.json", assets_root);
        if (asset_file_stamp(ip, &s, &t) != 0 || s != p->index_size || t != p->index_time) {
            say(why, whyn, "made for another index.json than %s's", assets_root);
            asset_pack_close(p); return NULL;
        }
    }
    if (p->count > 100000 || p->ndeps > 10000000 || nstr > (256u << 20)) { say(why, whyn, "damaged header"); asset_pack_close(p); return NULL; }
    uint8_t *tb = malloc((size_t)p->count * PACK_REC + 1), *db = malloc((size_t)p->ndeps * PACK_DEP + 1);
    p->strings = malloc((size_t)nstr + 1);
    p->arch = calloc(p->count + 1, sizeof *p->arch);
    p->deps = calloc(p->ndeps + 1, sizeof *p->deps);
    if (!tb || !db || !p->strings || !p->arch || !p->deps
        || read_at(f, table, tb, (size_t)p->count * PACK_REC) || read_at(f, deps, db, (size_t)p->ndeps * PACK_DEP)
        || read_at(f, strings, p->strings, nstr)) {
        free(tb); free(db); say(why, whyn, "damaged (its index cannot be read)"); asset_pack_close(p); return NULL;
    }
    p->strings[nstr] = 0;
#define STR(off) ((off) < nstr ? p->strings + (off) : "")
    int bad = 0;
    for (uint32_t i = 0; i < p->count; i++) {
        const uint8_t *r = tb + (size_t)i * PACK_REC;
        PackArchive *a = &p->arch[i];
        a->stem = STR(rd32(r)); a->folder = STR(rd32(r + 4));
        a->offset = rd64(r + 8); a->size = rd32(r + 16); a->check = (int32_t)rd32(r + 20);
        a->hash = rd64(r + 24); a->report = STR(rd32(r + 32)); a->notes = STR(rd32(r + 36));
        a->dep_first = rd32(r + 40); a->dep_count = rd32(r + 44);
        a->disc_size = (int64_t)rd64(r + 48); a->disc_time = (int64_t)rd64(r + 56);
        if ((uint64_t)a->dep_first + a->dep_count > p->ndeps) bad = 1;
        if (i && stem_cmp(p->arch[i - 1].stem, a->stem) >= 0) bad = 1;
    }
    for (uint32_t i = 0; i < p->ndeps; i++) {
        const uint8_t *r = db + (size_t)i * PACK_DEP;
        p->deps[i].path = STR(rd32(r)); p->deps[i].exists = rd32(r + 4) & 1;
        p->deps[i].size = (int64_t)rd64(r + 8); p->deps[i].time = (int64_t)rd64(r + 16);
    }
#undef STR
    free(tb); free(db);
    if (bad) { say(why, whyn, "damaged (its index is out of order)"); asset_pack_close(p); return NULL; }
    return p;
}

int asset_pack_find(const AssetPack *p, const char *stem) {
    int lo = 0, hi = (int)p->count - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2, c = stem_cmp(p->arch[mid].stem, stem);
        if (!c) return mid;
        if (c < 0) lo = mid + 1; else hi = mid - 1;
    }
    return -1;
}

int asset_pack_fresh(const AssetPack *p, int i, const char *assets_root, int64_t disc_size, int64_t disc_time,
                     char *why, size_t whyn) {
    const PackArchive *a = &p->arch[i];
    if (disc_size != a->disc_size || (disc_size >= 0 && disc_time != a->disc_time)) { say(why, whyn, "the disc's archive changed"); return 0; }
    char path[1400];
    for (uint32_t k = 0; k < a->dep_count; k++) {
        const PackDep *d = &p->deps[a->dep_first + k];
        if (d->path[0] == '/' || (d->path[0] && d->path[1] == ':')) snprintf(path, sizeof path, "%s", d->path);
        else snprintf(path, sizeof path, "%s/%s", assets_root, d->path);
        int64_t s = -1, t = 0;
        int there = asset_file_stamp(path, &s, &t) == 0;
        if (there != d->exists) { say(why, whyn, "%s %s", d->path, there ? "added" : "removed"); return 0; }
        if (there && (s != d->size || t != d->time)) { say(why, whyn, "%s changed", d->path); return 0; }
    }
    return 1;
}

int asset_pack_read(const AssetPack *p, int i, PacImage *img) {
    const PackArchive *a = &p->arch[i];
    img->data = NULL; img->size = 0; img->notes[0] = 0;
    if (a->check < 0 || !a->offset) return -1;
    uint8_t *b = malloc(a->size ? a->size : 1);
    if (!b) return -1;
    if (read_at(p->f, a->offset, b, a->size)) { free(b); return -1; }
    img->data = b; img->size = a->size;
    snprintf(img->notes, sizeof img->notes, "%s", a->notes);
    return 0;
}

/* ---------------------------------------------------------------- writing */
typedef struct { char *b; size_t n, cap; } Strs;
static uint32_t str_add(Strs *s, const char *t) {
    if (!t || !t[0]) return 0;
    size_t len = strlen(t) + 1;
    if (s->n + len > s->cap) {
        size_t cap = s->cap ? s->cap : 1 << 16;
        while (s->n + len > cap) cap *= 2;
        char *nb = realloc(s->b, cap);
        if (!nb) return 0;
        s->b = nb; s->cap = cap;
    }
    if (!s->n) s->b[s->n++] = 0;               /* offset 0: "" */
    memcpy(s->b + s->n, t, len);
    s->n += len;
    return (uint32_t)(s->n - len);
}

static int out_cmp(const void *x, const void *y) { return stem_cmp(((const PackOut *)x)->stem, ((const PackOut *)y)->stem); }

int asset_pack_write(const char *path, const char *builder, const char *region, int64_t index_size,
                     int64_t index_time, PackOut *a, uint32_t n, char *why, size_t whyn) {
    qsort(a, n, sizeof *a, out_cmp);
    Strs s = { 0 };
    str_add(&s, "-");                           /* (makes offset 0 exist) */
    uint32_t ndeps = 0;
    for (uint32_t i = 0; i < n; i++) ndeps += a[i].ndeps;
    uint8_t *tb = calloc((size_t)n * PACK_REC + 1, 1), *db = calloc((size_t)ndeps * PACK_DEP + 1, 1);
    if (!tb || !db) { free(tb); free(db); free(s.b); say(why, whyn, "out of memory"); return -1; }
    uint64_t table = PACK_HEADER, deps = table + (uint64_t)n * PACK_REC, strings = deps + (uint64_t)ndeps * PACK_DEP;
    uint32_t d = 0;
    for (uint32_t i = 0; i < n; i++) {
        uint8_t *r = tb + (size_t)i * PACK_REC;
        wr32(r, str_add(&s, a[i].stem)); wr32(r + 4, str_add(&s, a[i].folder));
        wr32(r + 16, a[i].size); wr32(r + 20, (uint32_t)a[i].check);
        wr64(r + 24, a[i].image ? pack_hash(a[i].image, a[i].size) : 0);
        wr32(r + 32, str_add(&s, a[i].report)); wr32(r + 36, str_add(&s, a[i].notes));
        wr32(r + 40, d); wr32(r + 44, a[i].ndeps);
        wr64(r + 48, (uint64_t)a[i].disc_size); wr64(r + 56, (uint64_t)a[i].disc_time);
        for (uint32_t k = 0; k < a[i].ndeps; k++, d++) {
            uint8_t *q = db + (size_t)d * PACK_DEP;
            wr32(q, str_add(&s, a[i].deps[k].path)); wr32(q + 4, a[i].deps[k].exists ? 1 : 0);
            wr64(q + 8, (uint64_t)a[i].deps[k].size); wr64(q + 16, (uint64_t)a[i].deps[k].time);
        }
    }
    uint64_t pos = strings + s.n;
    for (uint32_t i = 0; i < n; i++) {          /* the images, each at a 4 KB boundary */
        if (!a[i].image) continue;
        pos = (pos + PACK_ALIGN - 1) & ~(uint64_t)(PACK_ALIGN - 1);
        wr64(tb + (size_t)i * PACK_REC + 8, pos);
        pos += a[i].size;
    }
    uint8_t h[PACK_HEADER] = { 0 };
    memcpy(h, PACK_MAGIC, 8);
    wr32(h + 8, PACK_VERSION); wr32(h + 12, n); wr32(h + 16, ndeps); wr32(h + 20, (uint32_t)s.n);
    wr64(h + 24, table); wr64(h + 32, deps); wr64(h + 40, strings);
    wr64(h + 48, (uint64_t)index_size); wr64(h + 56, (uint64_t)index_time);
    snprintf((char *)h + 64, 32, "%s", builder ? builder : "");
    snprintf((char *)h + 96, 16, "%s", region ? region : "");
    FILE *f = fopen(path, "wb");
    int ok = f != NULL;
    if (ok) ok = fwrite(h, 1, sizeof h, f) == sizeof h && fwrite(tb, 1, (size_t)n * PACK_REC, f) == (size_t)n * PACK_REC
              && fwrite(db, 1, (size_t)ndeps * PACK_DEP, f) == (size_t)ndeps * PACK_DEP && fwrite(s.b, 1, s.n, f) == s.n;
    static const uint8_t zero[PACK_ALIGN];
    for (uint32_t i = 0; ok && i < n; i++) {
        if (!a[i].image) continue;
        uint64_t at = rd64(tb + (size_t)i * PACK_REC + 8), here = (uint64_t)ftello(f);
        if (at > here) ok = fwrite(zero, 1, (size_t)(at - here), f) == at - here;
        if (ok) ok = fwrite(a[i].image, 1, a[i].size, f) == a[i].size;
    }
    if (f && fclose(f) != 0) ok = 0;
    free(tb); free(db); free(s.b);
    if (!ok) { say(why, whyn, "%s cannot be written", path); return -1; }
    return 0;
}
