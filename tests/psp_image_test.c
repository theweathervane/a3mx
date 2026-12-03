/* The program image the player build makes at start-up (src/platform/psp_image.c) against the files
 * tools/extract_assets.py writes for the normal build: the same bytes as work/analysis.image.bin, and the
 * same OS imports (address, NID, library) as work/imports.json. Needs the disc's work/ folder.
 *
 *   psp_image_test WORK_DIR
 */
#include "psp_image.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *read_all(const char *path, long *n) {
    FILE *f = fopen(path, "rb");
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    *n = ftell(f);
    fseek(f, 0, SEEK_SET);
    char *d = malloc((size_t)*n + 1);
    if (d && fread(d, 1, (size_t)*n, f) != (size_t)*n) { free(d); d = NULL; }
    if (d) d[*n] = 0;
    fclose(f);
    return d;
}

/* the next "key": "value" in imports.json after p (the file psp_imports.py writes: module, then each
   function's nid, name and stub) */
static const char *next_value(const char *p, const char *key, char *val, size_t n) {
    char pat[32];
    snprintf(pat, sizeof pat, "\"%s\": \"", key);
    const char *s = strstr(p, pat);
    if (!s) return NULL;
    s += strlen(pat);
    size_t k = 0;
    while (s[k] && s[k] != '"' && k + 1 < n) { val[k] = s[k]; k++; }
    val[k] = 0;
    return s + k;
}

int main(int argc, char **argv) {
    if (argc < 2) { fprintf(stderr, "usage: psp_image_test WORK_DIR\n"); return 2; }
    char path[1024], err[256];
    PspImage img;
    snprintf(path, sizeof path, "%s/boot.elf", argv[1]);
    if (!psp_image_load(path, &img, err, sizeof err)) { printf("FAIL %s: %s\n", path, err); return 1; }
    int failed = 0;

    long n = 0;
    snprintf(path, sizeof path, "%s/analysis.image.bin", argv[1]);
    char *want = read_all(path, &n);
    if (!want) { printf("FAIL cannot read %s\n", path); return 1; }
    if ((long)img.size != n) { printf("FAIL image is %u bytes, %s %ld\n", img.size, path, n); failed = 1; }
    else {
        long first = -1, diff = 0;
        for (long i = 0; i < n; i++) if ((uint8_t)want[i] != img.image[i]) { if (first < 0) first = i; diff++; }
        if (diff) { printf("FAIL image: %ld bytes differ, the first at %08lX\n", diff, (unsigned long)(PSP_IMAGE_BASE + first)); failed = 1; }
        else printf("ok   image: %u bytes, identical to analysis.image.bin\n", img.size);
    }
    free(want);

    snprintf(path, sizeof path, "%s/imports.json", argv[1]);
    char *js = read_all(path, &n);
    if (!js) { printf("FAIL cannot read %s\n", path); return 1; }
    unsigned count = 0, wrong = 0;
    const char *p = js;
    char module[64] = "", nid[32], name[64], stub[32];
    for (;;) {
        const char *m = strstr(p, "\"module\": \""), *f = strstr(p, "\"nid\": \"");
        if (!f) break;
        if (m && m < f) p = next_value(p, "module", module, sizeof module);
        p = next_value(p, "nid", nid, sizeof nid);
        p = next_value(p, "name", name, sizeof name);
        p = next_value(p, "stub", stub, sizeof stub);
        if (!p) break;
        uint32_t addr = PSP_IMAGE_BASE + (uint32_t)strtoul(stub, NULL, 16), id = (uint32_t)strtoul(nid, NULL, 16);
        const PspImport *got = count < img.n_imports ? &img.imports[count] : NULL;
        if (!got || got->addr != addr || got->nid != id || strcmp(got->module, module)) {
            if (wrong++ < 10) printf("FAIL import %u: imports.json %08X %08X %s (%s), made %08X %08X %s\n", count, addr, id, module, name,
                                     got ? got->addr : 0, got ? got->nid : 0, got ? got->module : "-");
        }
        count++;
    }
    free(js);
    if (count != img.n_imports) { printf("FAIL imports: %u in imports.json, %u made\n", count, img.n_imports); failed = 1; }
    else if (wrong) failed = 1;
    else printf("ok   imports: %u, identical to imports.json\n", count);
    psp_image_free(&img);
    return failed;
}
