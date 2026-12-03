/* The game's program image made from the disc's BOOT.BIN (work/boot.elf) when the game starts, the way
 * the PSP's loader makes it: every section at its address, the PRX relocations applied for a load at
 * 0x08804000, and the list of OS functions it imports (module, NID, the address of each stub).
 *
 * A player build (A3MX_PLAYER) uses this instead of work/analysis.image.bin and the generated stub table,
 * so neither the build nor the game needs the files tools/recomp/psp_analyze.py writes. It is the C form of
 * tools/recomp/psp_elf.py's relocate() and psp_imports.py; tests/psp_image_test.c checks the two agree.
 *
 * No game state: plain C on a buffer, so the test can link it on its own.
 */
#pragma once
#include <stddef.h>
#include <stdint.h>

#define PSP_IMAGE_BASE 0x08804000u     /* where the PSP loads the game (and where every SFA_FUNC address lies) */

typedef struct {
    uint32_t addr;                     /* the stub's address in the loaded image */
    uint32_t nid;                      /* the function's NID */
    char module[32];                   /* its library, e.g. IoFileMgrForUser */
} PspImport;

typedef struct {
    uint8_t *image;                    /* the relocated image, size bytes from PSP_IMAGE_BASE (bss included, zero) */
    uint32_t size;
    PspImport *imports;
    unsigned n_imports;
} PspImage;

/* Reads an unencrypted PSP ELF/PRX (type 0xFFA0) from elf/elf_size and builds the image. Returns 1, or 0 with
   the reason in err. Free with psp_image_free. */
int psp_image_build(const uint8_t *elf, size_t elf_size, PspImage *out, char *err, size_t errn);
/* The same from a file (work/boot.elf). */
int psp_image_load(const char *path, PspImage *out, char *err, size_t errn);
void psp_image_free(PspImage *img);
