/* The program image from BOOT.BIN at start-up (psp_image.h): the C form of tools/recomp/psp_elf.py's
 * relocate() and tools/recomp/psp_imports.py. */
#include "psp_image.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SHF_ALLOC        2u
#define SHT_NOBITS       8u
#define SHT_PSP_REL      0x700000A0u   /* PSP PRX relocations */

enum { R_MIPS_NONE = 0, R_MIPS_32 = 2, R_MIPS_26 = 4, R_MIPS_HI16 = 5, R_MIPS_LO16 = 6 };

typedef struct { uint32_t name, type, flags, addr, off, size, info; } Section;
typedef struct { uint32_t off; uint8_t type, ofs_base, addr_base; } Reloc;

static uint32_t rd32(const uint8_t *p) { return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24; }
static uint16_t rd16(const uint8_t *p) { return (uint16_t)(p[0] | p[1] << 8); }
static void wr32(uint8_t *p, uint32_t v) { p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); p[2] = (uint8_t)(v >> 16); p[3] = (uint8_t)(v >> 24); }

static int fail(char *err, size_t errn, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    if (err && errn) vsnprintf(err, errn, fmt, ap);
    va_end(ap);
    return 0;
}

/* The OS functions the program imports: each .lib.stub entry names a library and lists its NIDs and stubs
   (8 bytes each). Read from the image before relocation, where its pointers are offsets from 0. */
static int read_imports(const uint8_t *flat, uint32_t flat_size, const Section *stub, PspImage *out, char *err, size_t errn) {
    if (!stub) return fail(err, errn, "no .lib.stub section (not a PSP program?)");
    unsigned cap = 0;
    for (uint32_t a = stub->addr; a + 20 <= stub->addr + stub->size; ) {
        const uint8_t *e = flat + a;
        uint32_t lib = rd32(e), nids = rd32(e + 12), funcs = rd32(e + 16);
        unsigned entlen = e[8], count = rd16(e + 10);
        if (!entlen) return fail(err, errn, ".lib.stub entry at %X has length 0", a);
        if (lib >= flat_size || nids + 4u * count > flat_size || funcs + 8u * count > flat_size)
            return fail(err, errn, ".lib.stub entry at %X points outside the program", a);
        for (unsigned i = 0; i < count; i++) {
            if (out->n_imports == cap) {
                cap = cap ? cap * 2 : 256;
                PspImport *grown = realloc(out->imports, cap * sizeof *grown);
                if (!grown) return fail(err, errn, "out of memory");
                out->imports = grown;
            }
            PspImport *imp = &out->imports[out->n_imports++];
            imp->addr = PSP_IMAGE_BASE + funcs + 8u * i;
            imp->nid = rd32(flat + nids + 4u * i);
            size_t k = 0;
            while (k + 1 < sizeof imp->module && lib + k < flat_size && flat[lib + k]) { imp->module[k] = (char)flat[lib + k]; k++; }
            imp->module[k] = 0;
        }
        a += entlen * 4u;
    }
    return 1;
}

int psp_image_build(const uint8_t *d, size_t n, PspImage *out, char *err, size_t errn) {
    memset(out, 0, sizeof *out);
    if (n < 0x34 || memcmp(d, "\x7f" "ELF", 4)) return fail(err, errn, "not an ELF file (an encrypted BOOT.BIN?)");
    uint32_t phoff = rd32(d + 0x1C), shoff = rd32(d + 0x20);
    unsigned phnum = rd16(d + 0x2C), shnum = rd16(d + 0x30), shstr = rd16(d + 0x32);
    if ((uint64_t)shoff + 40ull * shnum > n || (uint64_t)phoff + 32ull * phnum > n || shstr >= shnum || phnum > 16)
        return fail(err, errn, "ELF headers outside the file");

    Section *sec = calloc(shnum ? shnum : 1, sizeof *sec);
    if (!sec) return fail(err, errn, "out of memory");
    uint32_t mem_hi = 0;
    for (unsigned i = 0; i < shnum; i++) {
        const uint8_t *h = d + shoff + 40u * i;
        sec[i] = (Section){ rd32(h), rd32(h + 4), rd32(h + 8), rd32(h + 12), rd32(h + 16), rd32(h + 20), rd32(h + 28) };
        if (sec[i].flags & SHF_ALLOC && sec[i].addr + sec[i].size > mem_hi) mem_hi = sec[i].addr + sec[i].size;
    }
    const Section *stub = NULL;
    uint32_t names = sec[shstr].off;
    for (unsigned i = 0; i < shnum; i++)
        if (names + sec[i].name + 10 <= n && !memcmp(d + names + sec[i].name, ".lib.stub", 10)) stub = &sec[i];
    if (!mem_hi || mem_hi > 0x01800000u) { free(sec); return fail(err, errn, "program size %X is not a PSP program's", mem_hi); }

    /* every loaded section at its address, bss zero; `orig` keeps the words before relocation */
    uint8_t *img = calloc(mem_hi + 4u, 1), *orig = calloc(mem_hi + 4u, 1);
    if (!img || !orig) { free(img); free(orig); free(sec); return fail(err, errn, "out of memory"); }
    for (unsigned i = 0; i < shnum; i++) {
        if (!(sec[i].flags & SHF_ALLOC) || sec[i].type == SHT_NOBITS) continue;
        if ((uint64_t)sec[i].off + sec[i].size > n) { free(img); free(orig); free(sec); return fail(err, errn, "section %u outside the file", i); }
        memcpy(img + sec[i].addr, d + sec[i].off, sec[i].size);
    }
    memcpy(orig, img, mem_hi);

    uint32_t segv[16] = { 0 };
    for (unsigned i = 0; i < phnum; i++) segv[i] = rd32(d + phoff + 32u * i + 8);

    /* the relocations in file order, every relocation section in turn */
    size_t nrel = 0;
    for (unsigned i = 0; i < shnum; i++) if (sec[i].type == SHT_PSP_REL) nrel += sec[i].size / 8;
    Reloc *rel = malloc((nrel ? nrel : 1) * sizeof *rel);
    if (!rel) { free(img); free(orig); free(sec); return fail(err, errn, "out of memory"); }
    nrel = 0;
    for (unsigned i = 0; i < shnum; i++) {
        if (sec[i].type != SHT_PSP_REL) continue;
        if ((uint64_t)sec[i].off + sec[i].size > n) { free(rel); free(img); free(orig); free(sec); return fail(err, errn, "relocations outside the file"); }
        for (uint32_t k = 0; k + 8 <= sec[i].size; k += 8) {
            uint32_t info = rd32(d + sec[i].off + k + 4);
            rel[nrel++] = (Reloc){ rd32(d + sec[i].off + k), (uint8_t)info, (uint8_t)(info >> 8), (uint8_t)(info >> 16) };
        }
    }

    /* As the PSP's loader does: a HI16 pairs with the next relocation that is not a HI16, whose original low
       half gives the carry; a LO16 adds the base to its own low half. */
    int ok = 1;
    for (size_t r = 0; r < nrel && ok; r++) {
        const Reloc *x = &rel[r];
        if (x->type == R_MIPS_NONE) continue;
        if (x->ofs_base >= 16 || x->addr_base >= 16) { ok = fail(err, errn, "relocation %zu names segment %u", r, x->ofs_base); break; }
        uint32_t a = segv[x->ofs_base] + x->off;
        if (a + 4 > mem_hi) { ok = fail(err, errn, "relocation %zu at %X is outside the program", r, a); break; }
        uint32_t w = rd32(orig + a), delta = PSP_IMAGE_BASE + segv[x->addr_base];
        switch (x->type) {
        case R_MIPS_32:
            wr32(img + a, w + delta);
            break;
        case R_MIPS_26: {
            uint32_t v = ((w & 0x03FFFFFFu) << 2) + delta;
            wr32(img + a, (w & 0xFC000000u) | ((v >> 2) & 0x03FFFFFFu));
            break;
        }
        case R_MIPS_HI16:
            for (size_t t = r + 1; t < nrel; t++) {
                if (rel[t].type == R_MIPS_HI16) continue;
                uint32_t lo_a = segv[rel[t].ofs_base < 16 ? rel[t].ofs_base : 0] + rel[t].off;
                if (lo_a + 4 > mem_hi) { ok = fail(err, errn, "relocation %zu at %X is outside the program", t, lo_a); break; }
                int32_t lo = (int16_t)(rd32(orig + lo_a) & 0xFFFFu);
                uint32_t v = ((w & 0xFFFFu) << 16) + (uint32_t)lo + delta;
                uint32_t hi = ((v >> 16) + ((v >> 15) & 1u)) & 0xFFFFu;
                wr32(img + a, (w & 0xFFFF0000u) | hi);
                break;
            }
            break;
        case R_MIPS_LO16:
            wr32(img + a, (w & 0xFFFF0000u) | ((w + delta) & 0xFFFFu));
            break;
        default:
            ok = fail(err, errn, "relocation type %u at %X is not one a PSP program uses", x->type, a);
        }
    }
    free(rel);
    if (ok) ok = read_imports(orig, mem_hi, stub, out, err, errn);
    free(orig);
    free(sec);
    if (!ok) { free(img); free(out->imports); memset(out, 0, sizeof *out); return 0; }
    out->image = img;
    out->size = mem_hi;
    return 1;
}

int psp_image_load(const char *path, PspImage *out, char *err, size_t errn) {
    memset(out, 0, sizeof *out);
    FILE *f = fopen(path, "rb");
    if (!f) return fail(err, errn, "%s not found", path);
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    uint8_t *d = n > 0 ? malloc((size_t)n) : NULL;
    if (!d || fread(d, 1, (size_t)n, f) != (size_t)n) { free(d); fclose(f); return fail(err, errn, "cannot read %s", path); }
    fclose(f);
    int ok = psp_image_build(d, (size_t)n, out, err, errn);
    free(d);
    return ok;
}

void psp_image_free(PspImage *img) {
    free(img->image);
    free(img->imports);
    memset(img, 0, sizeof *img);
}
