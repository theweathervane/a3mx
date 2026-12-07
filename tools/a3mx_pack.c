/* a3mx-pack: makes the asset pack (src/platform/asset_pack.h, docs/ASSET_LOADING.md "The pack").
 *
 * Every archive index.json names is built from its folder by the game's own builder (asset_pac_build)
 * and checked against the disc's archive (asset_pac_check), as the game would do when it opens it; the
 * image, the check's result and the list of files the build read go into the pack. An archive whose
 * files are all unchanged since the old pack keeps its image from it, so after one edit only that
 * archive is built again.
 *
 *   a3mx-pack --assets assets/us --disc work/iso/PSP_GAME/USRDIR/usa/data --out work/assets-us.pack
 *             [--depfile FILE] [--verify] [--status] [--force] [--quiet]
 *
 *   --depfile  also write a Makefile-style list of the files the pack was made from (Ninja's DEPFILE)
 *   --verify   build every archive from its folder and compare it with the pack's image; writes nothing
 *   --status   say how many archives are up to date in the pack; writes nothing (the launcher)
 *   --force    build every archive again (no reuse)
 * Exit 0 on success (--status: 0 up to date, 3 some archives changed, 4 no usable pack), 1 on errors.
 */
#include "../src/platform/asset_pac.h"
#include "../src/platform/asset_pack.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifdef _WIN32
#include <io.h>
#define unlink _unlink
#else
#include <unistd.h>
#endif
#ifndef A3MX_VERSION
#define A3MX_VERSION "v?"
#endif

static double now_s(void) { return (double)clock() / CLOCKS_PER_SEC; }

static uint8_t *slurp(const char *path, size_t *n) {
    FILE *f = fopen(path, "rb");
    *n = 0;
    if (!f) return NULL;
    fseek(f, 0, SEEK_END); long len = ftell(f); fseek(f, 0, SEEK_SET);
    uint8_t *b = malloc(len > 0 ? (size_t)len : 1);
    if (b && len > 0 && fread(b, 1, (size_t)len, f) != (size_t)len) { free(b); b = NULL; }
    fclose(f);
    if (b) *n = (size_t)len;
    return b;
}

/* the files one build looked at: recorded through asset_pac_record */
typedef struct { const char *root; size_t rootn; PackDep *d; uint32_t n, cap; } Deps;
static void on_dep(void *ud, const char *path, int exists, int64_t size, int64_t t) {
    Deps *ds = ud;
    const char *rel = path;
    if (!strncmp(path, ds->root, ds->rootn) && (path[ds->rootn] == '/' || path[ds->rootn] == '\\')) rel = path + ds->rootn + 1;
    char norm[1400];
    snprintf(norm, sizeof norm, "%s", rel);
    for (char *q = norm; *q; q++) if (*q == '\\') *q = '/';
    for (uint32_t i = 0; i < ds->n; i++) if (!strcmp(ds->d[i].path, norm)) return;   /* once each */
    if (ds->n == ds->cap) {
        ds->cap = ds->cap ? ds->cap * 2 : 64;
        ds->d = realloc(ds->d, ds->cap * sizeof *ds->d);
        if (!ds->d) { fprintf(stderr, "a3mx-pack: out of memory\n"); exit(1); }
    }
    PackDep *x = &ds->d[ds->n++];
    char *copy = malloc(strlen(norm) + 1); strcpy(copy, norm);
    x->path = copy; x->exists = exists; x->size = size; x->time = t;
}

/* the disc's archive: as it is named, else lower or upper case (the disc ignores case) */
static int disc_file(const char *dir, const char *stem, char *out, size_t outn, int64_t *size, int64_t *t) {
    char name[64]; size_t k = 0;
    for (int pass = 0; pass < 3; pass++) {
        for (k = 0; stem[k] && k < 50; k++) name[k] = pass == 2 ? (char)(stem[k] >= 'a' && stem[k] <= 'z' ? stem[k] - 32 : stem[k]) : stem[k];
        snprintf(name + k, sizeof name - k, pass == 2 ? ".PAC" : ".pac");
        snprintf(out, outn, "%s/%s", dir, name);
        if (asset_file_stamp(out, size, t) == 0) return 0;
    }
    *size = -1; *t = 0;
    return -1;
}

static void dep_escape(FILE *f, const char *p) {
    fputc(' ', f);
    for (; *p; p++) { if (*p == ' ' || *p == '#') fputc('\\', f); if (*p == '$') fputc('$', f); fputc(*p == '\\' ? '/' : *p, f); }
}

int main(int argc, char **argv) {
    const char *assets = NULL, *disc = NULL, *out = NULL, *depfile = NULL;
    int verify = 0, status = 0, force = 0, quiet = 0;
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--assets") && i + 1 < argc) assets = argv[++i];
        else if (!strcmp(argv[i], "--disc") && i + 1 < argc) disc = argv[++i];
        else if (!strcmp(argv[i], "--out") && i + 1 < argc) out = argv[++i];
        else if (!strcmp(argv[i], "--depfile") && i + 1 < argc) depfile = argv[++i];
        else if (!strcmp(argv[i], "--verify")) verify = 1;
        else if (!strcmp(argv[i], "--status")) status = 1;
        else if (!strcmp(argv[i], "--force")) force = 1;
        else if (!strcmp(argv[i], "--quiet")) quiet = 1;
        else { fprintf(stderr, "a3mx-pack: unknown argument %s (see tools/a3mx_pack.c)\n", argv[i]); return 1; }
    }
    if (!assets || !disc || !out) { fprintf(stderr, "usage: a3mx-pack --assets DIR --disc DATA_DIR --out FILE [--depfile F] [--verify|--status] [--force]\n"); return 1; }
    char index[1200];
    int64_t isize, itime;
    snprintf(index, sizeof index, "%s/index.json", assets);
    if (asset_file_stamp(index, &isize, &itime) != 0 || !asset_index_stem(assets, 0)) {
        fprintf(stderr, "a3mx-pack: %s has no archives (run tools/extract_assets.py)\n", index); return 1;
    }
    char region[17];
    {   const char *s = assets + strlen(assets);
        while (s > assets && (s[-1] == '/' || s[-1] == '\\')) s--;
        const char *e = s;
        while (s > assets && s[-1] != '/' && s[-1] != '\\') s--;
        snprintf(region, sizeof region, "%.*s", (int)(e - s), s); }

    char why[512];
    AssetPack *old = asset_pack_open(out, A3MX_VERSION, assets, why, sizeof why);
    if (status) {
        if (!old) { printf("pack: none usable (%s)\n", why); return 4; }
        int changed = 0, total = 0;
        for (int n = 0; asset_index_stem(assets, n); n++) {
            const char *stem = asset_index_stem(assets, n);
            char folder[1200], dp[1300]; int64_t ds, dt;
            if (asset_index_folder(assets, stem, folder, sizeof folder) != 0) continue;
            total++;
            disc_file(disc, stem, dp, sizeof dp, &ds, &dt);
            int i = asset_pack_find(old, stem);
            if (i < 0 || !asset_pack_fresh(old, i, assets, ds, dt, why, sizeof why)) {
                if (changed++ < 10 && !quiet) printf("  %s: %s\n", stem, i < 0 ? "not in the pack" : why);
            }
        }
        printf("pack: %d of %d archives up to date\n", total - changed, total);
        asset_pack_close(old);
        return changed ? 3 : 0;
    }
    if (verify && !old) { fprintf(stderr, "a3mx-pack: --verify: %s: %s\n", out, why); return 1; }

    PackOut *a = calloc(1024, sizeof *a);
    uint32_t n = 0, cap = 1024, built = 0, reused = 0, refused = 0, bad = 0;
    double t0 = now_s();
    for (int k = 0; asset_index_stem(assets, k); k++) {
        const char *stem = asset_index_stem(assets, k);
        char folder[1200], manifest[1300], dp[1300];
        if (asset_index_folder(assets, stem, folder, sizeof folder) != 0) continue;
        snprintf(manifest, sizeof manifest, "%s/manifest.json", folder);
        int64_t ms, mt, ds, dt;
        if (asset_file_stamp(manifest, &ms, &mt) != 0) continue;   /* no folder: the game reads the disc */
        disc_file(disc, stem, dp, sizeof dp, &ds, &dt);
        if (n == cap) { a = realloc(a, (cap *= 2) * sizeof *a); }
        PackOut *o = &a[n];
        memset(o, 0, sizeof *o);
        o->stem = strdup(stem);
        o->folder = strdup(folder + strlen(assets) + 1);
        o->disc_size = ds; o->disc_time = dt;

        int oi = old ? asset_pack_find(old, stem) : -1;
        if (!verify && !force && oi >= 0 && asset_pack_fresh(old, oi, assets, ds, dt, why, sizeof why)) {
            const PackArchive *pa = &old->arch[oi];
            PacImage img;
            if (pa->check < 0 || asset_pack_read(old, oi, &img) == 0) {
                if (pa->check >= 0) { o->image = img.data; o->size = (uint32_t)img.size; }
                o->check = pa->check; o->report = strdup(pa->report); o->notes = strdup(pa->notes);
                o->ndeps = pa->dep_count;
                o->deps = calloc(o->ndeps + 1, sizeof *o->deps);
                for (uint32_t q = 0; q < o->ndeps; q++) {
                    o->deps[q] = old->deps[pa->dep_first + q];
                    o->deps[q].path = strdup(o->deps[q].path);
                }
                n++; reused++;
                continue;
            }
        }

        Deps ds_ = { assets, strlen(assets), NULL, 0, 0 };
        asset_pac_record(on_dep, &ds_);
        PacImage img; char err[512];
        int r = asset_pac_build(folder, &img, err, sizeof err);
        asset_pac_record(NULL, NULL);
        o->deps = ds_.d; o->ndeps = ds_.n;
        if (r != 0) { o->check = -2; o->report = strdup(err); o->notes = strdup(""); refused++; n++; continue; }
        size_t dn = 0;
        uint8_t *dd = ds >= 0 ? slurp(dp, &dn) : NULL;
        char report[2048];
        int ok = asset_pac_check(&img, dd, dn, report, sizeof report);
        free(dd);
        o->check = ok; o->report = strdup(report); o->notes = strdup(img.notes);
        if (ok < 0) { pac_image_free(&img); refused++; n++; continue; }
        if (verify) {
            const PackArchive *pa = oi >= 0 ? &old->arch[oi] : NULL;
            PacImage pi;
            if (!pa) { printf("  %s: not in the pack\n", stem); bad++; }
            else if (asset_pack_read(old, oi, &pi) != 0) { printf("  %s: its image cannot be read\n", stem); bad++; }
            else {
                if (pi.size != img.size || memcmp(pi.data, img.data, img.size) || pack_hash(pi.data, pi.size) != pa->hash) { printf("  %s: differs from its folder\n", stem); bad++; }
                pac_image_free(&pi);
            }
            pac_image_free(&img); n++; built++;
            continue;
        }
        o->image = img.data; o->size = (uint32_t)img.size;
        n++; built++;
    }
    if (verify) {
        printf("pack: %u archives checked against their folders, %u differ%s\n", built, bad, bad ? "" : " (none)");
        asset_pack_close(old);
        return bad ? 1 : 0;
    }
    if (old) asset_pack_close(old);

    char tmp[1200];
    snprintf(tmp, sizeof tmp, "%s.new", out);
    if (asset_pack_write(tmp, A3MX_VERSION, region, isize, itime, a, n, why, sizeof why) != 0) {
        fprintf(stderr, "a3mx-pack: %s\n", why); unlink(tmp); return 1;
    }
    unlink(out);
    if (rename(tmp, out) != 0) {
        fprintf(stderr, "a3mx-pack: %s is in use (close the game, then make the pack again)\n", out);
        unlink(tmp); return 1;
    }
    uint64_t bytes = 0, files = 0;
    for (uint32_t i = 0; i < n; i++) { bytes += a[i].size; files += a[i].ndeps; }
    if (!quiet)
        printf("pack: %s: %u archives (%u built, %u kept from the old pack, %u left to the disc), %.1f MB, %llu files listed, %.1f s\n",
               out, n, built, reused, refused, (double)bytes / (1 << 20), (unsigned long long)files, now_s() - t0);

    if (depfile) {
        FILE *f = fopen(depfile, "w");
        if (!f) { fprintf(stderr, "a3mx-pack: %s cannot be written\n", depfile); return 1; }
        fputs(out, f); fputc(':', f);
        dep_escape(f, index);
        char path[1400];
        for (uint32_t i = 0; i < n; i++) {
            for (uint32_t q = 0; q < a[i].ndeps; q++) if (a[i].deps[q].exists) {
                const char *p = a[i].deps[q].path;
                if (p[0] == '/' || (p[0] && p[1] == ':')) snprintf(path, sizeof path, "%s", p);
                else snprintf(path, sizeof path, "%s/%s", assets, p);
                fputs(" \\\n", f); dep_escape(f, path);
            }
            if (a[i].disc_size >= 0) { char dp[1300]; int64_t s, t; disc_file(disc, a[i].stem, dp, sizeof dp, &s, &t); fputs(" \\\n", f); dep_escape(f, dp); }
        }
        fputc('\n', f);
        fclose(f);
    }
    return 0;
}
