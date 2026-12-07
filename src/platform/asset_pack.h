/* The asset pack (docs/ASSET_LOADING.md, "The pack"): every archive built from assets/ ahead of time,
 * in one file per region (work/assets-<region>.pack), so the game opens one file instead of the 15 to
 * 100 files of each archive's folder, and converts no PNG while it plays.
 *
 * The pack is made by tools/a3mx_pack.c (a3mx-pack, run by the build and the launcher's Repack) with the
 * game's own builder (asset_pac_build), so each image in it is byte for byte what the game would build
 * from the folder. With each image it keeps the list of files the build read or looked for (path, size,
 * modified time), and the disc archive's stamp and its check against it. The game stats that list when
 * it opens the archive: if anything differs (an edit, a mod, a new extraction) it builds from the
 * folder as before, so assets/ stays the only thing anyone edits and the pack can always be made again.
 * The pack is never shipped: it holds the game's data, made on the player's machine from their disc.
 *
 * Format (all little endian; version 1):
 *   header (128 bytes): "A3MXPAK1", u32 version, u32 archives, u32 deps, u32 strings size,
 *     u64 table offset, u64 deps offset, u64 strings offset, i64 index.json size, i64 its time (ns),
 *     char builder[32] (the A3MX version that built it), char region[16], reserved
 *   table: one 64-byte record an archive, sorted by stem (pack_rec below)
 *   deps: one 24-byte record a file: u32 path (string), u32 flags (1 = there), i64 size, i64 time (ns)
 *   strings: NUL-terminated, paths relative to the assets folder with '/'; offset 0 is ""
 *   images: each at a 4 KB boundary
 * Standalone (no runtime dependencies) so the pack tool and the tests can link it.
 */
#pragma once
#include "asset_pac.h"
#include <stdint.h>
#include <stdio.h>

#define PACK_MAGIC    "A3MXPAK1"
#define PACK_VERSION  1u
#define PACK_HEADER   128u
#define PACK_REC      64u
#define PACK_DEP      24u
#define PACK_ALIGN    4096u

/* An archive's check against the disc, as asset_pac_check gave it (0 safe, 1 warning) or why it can't
   be used: -1 refused by the check, -2 the folder could not be built (report says why). */
typedef struct {
    const char *stem, *folder;     /* folder: relative to the assets folder */
    uint64_t offset;               /* of the image in the pack (0: none, check < 0) */
    uint32_t size;
    int32_t  check;
    uint64_t hash;                 /* pack_hash of the image */
    const char *report, *notes;    /* the check's report and the build's notes, as the game logs them */
    uint32_t dep_first, dep_count;
    int64_t  disc_size, disc_time; /* the disc archive's stamp; size -1 if there was none */
} PackArchive;

typedef struct {
    const char *path;              /* relative to the assets folder ('/'), or absolute */
    int exists;
    int64_t size, time;
} PackDep;

typedef struct {
    FILE *f;
    char path[1100];
    char builder[33], region[17];
    int64_t index_size, index_time;
    uint32_t count, ndeps;
    PackArchive *arch;
    PackDep *deps;
    char *strings;
} AssetPack;

uint64_t pack_hash(const void *p, size_t n);   /* FNV-1a, 64 bits */

/* Opens a pack and reads its index (not the images). NULL, with the reason in why, if it isn't there or
   isn't one this builder (A3MX version) made for this assets folder (its index.json's stamp). builder or
   assets_root may be NULL: not checked. */
AssetPack *asset_pack_open(const char *path, const char *builder, const char *assets_root, char *why, size_t whyn);
void asset_pack_close(AssetPack *p);
/* The archive named stem (case ignored), or -1. */
int asset_pack_find(const AssetPack *p, const char *stem);
/* 1 if nothing archive i was built from has changed since (each of its files, stat'ed; and the disc
   archive's stamp, size -1 for none); otherwise 0 and the first file that differs, and how, in why. */
int asset_pack_fresh(const AssetPack *p, int i, const char *assets_root, int64_t disc_size, int64_t disc_time,
                     char *why, size_t whyn);
/* Archive i's image, read from the pack into img (free with pac_image_free; notes copied). 0 on success. */
int asset_pack_read(const AssetPack *p, int i, PacImage *img);

/* ---------------------------------------------------------------- writing (a3mx-pack, tests) */
typedef struct {
    char *stem, *folder, *report, *notes;
    uint8_t *image; uint32_t size;
    int32_t check;
    int64_t disc_size, disc_time;
    PackDep *deps; uint32_t ndeps;   /* paths owned (malloc'd) */
} PackOut;
/* Writes a pack of n archives (sorted here by stem) to path. 0 on success, else -1 and why. */
int asset_pack_write(const char *path, const char *builder, const char *region, int64_t index_size,
                     int64_t index_time, PackOut *a, uint32_t n, char *why, size_t whyn);
