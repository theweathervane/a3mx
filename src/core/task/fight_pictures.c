/* The pictures a fight needs before it starts: the sprite cells' textures, the screen picture, the
 * fighters' picture lists and their palette, and the fight task's step that sets them up.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../select/slot_tables.h"
#include "../guest_mem.h"

void f_0880B57C(Cpu *c); void f_088AC550(Cpu *c);
void f_0880E998(Cpu *c);   /* (count, lists, last): the picture cache's lists */
void f_089E0DE0(Cpu *c);   /* (texture, pixels, format, width, height): a texture made */
void f_089E1204(Cpu *c);   /* (entry, texture, number, flags): an entry made for a texture */
void f_089E1234(Cpu *c);   /* (number, a1): an entry number taken */
void f_089E0D54(Cpu *c);   /* (list): copies made (gfx/textures.c) */
void f_089F3470(Cpu *c);   /* (to, byte, bytes): memset */
void f_088D7EA0(Cpu *c);   /* (on): loading, around the set-up */
void f_089E15E8(Cpu *c); void f_088139CC(Cpu *c);
void f_089E04EC(Cpu *c);   /* (bytes): memory */
void f_088075F8(Cpu *c);   /* (file, 0, 0): a file read in the background */
void f_088054F0(Cpu *c);   /* (frames): waits for frames */
void f_089E11C8(Cpu *c);   /* (palette, colours, count): a palette set */
void f_08821FEC(Cpu *c); void f_088B2EFC(Cpu *c); void f_0881CBDC(Cpu *c);

#define GAME            0x08E75910u
#define G_STEP          4             /* u16 */
#define G_92            92
#define BATTLE          0x092E1228u

/* the sprite cells */
#define CACHE_LISTS     0x08AD9378u   /* three list pointers and a count */
#define CELLS_MADE      0x08A04010u   /* set once the cells exist */
#define CELL_TEXTURES   0x08AD93B8u   /* 512 textures, 44 bytes each */
#define CELL_ENTRIES    0x08ADEBB8u   /* and their entries, 12 bytes each, numbers 0x100 on */
#define CELL_PAGE       0x092E09A0u   /* the one 64 x 64 page all of them draw from */
#define CELL_COPIES     0x08A04008u
#define CELL_COUNT      512
#define FORMAT_4BIT     0x500

/* the screen picture */
#define SCREEN_PIXELS   0x092E22E4u   /* a pointer to the 256 x 224 picture */
#define SCREEN_TEXTURE  0x0951F908u
#define SCREEN_ENTRY    0x0951F938u
#define SCREEN_LIST     0x09358408u   /* a one-entry list: the entry, and 1 */
#define SCREEN_NUMBER   0xFF
#define FORMAT_32BIT    0x900

/* (): the sprite cells' pictures: the picture cache's lists; the first time only, the 512 cell
   textures (all on the one page) with their entries and copies; then the 128 bytes of cell flags set
   to 0xFF. */
SFA_FUNC(0880B57C, sprite_pictures_start) {
    *W(CACHE_LISTS) = 0x08AD9388u;
    *W(CACHE_LISTS + 4) = 0x08AD9398u;
    *W(CACHE_LISTS + 8) = 0x08AD93A8u;
    *W(CACHE_LISTS + 12) = 4;
    CALL3(f_0880E998, 4, CACHE_LISTS, 0x08AD93A8u);
    if (S8(CELLS_MADE) == 0) {
        *B(CELLS_MADE) = 1;
        for (uint32_t i = 0; i < CELL_COUNT; i++) {
            CALL5(f_089E0DE0, CELL_TEXTURES + i * 0x2C, CELL_PAGE, FORMAT_4BIT, 0x40, 0x40);
            CALL4(f_089E1204, CELL_ENTRIES + i * 0xC, CELL_TEXTURES, i + 0x100, 0x40800000u);
            CALL2(f_089E1234, i + 0x100, 0);
        }
        CALL1(f_089E0D54, CELL_COPIES);
    }
    CALL3(f_089F3470, 0x092E11A0u, 0xFF, 0x80);
    *B(0x092E1220u) = 0xFF;
    *W(0x08E7602Cu) = 0;
}

/* (): the screen picture: cleared to white, made a 512 x 256 texture, and entered as number 0xFF,
   alone in the screen's list, with its copy. */
SFA_FUNC(088AC550, screen_picture_start) {
    gaddr pixels = *W(SCREEN_PIXELS);
    for (uint32_t i = 0; i < 224u * 256u; i++) *W(pixels + i * 4) = 0xFFFFFFFFu;
    CALL5(f_089E0DE0, SCREEN_TEXTURE, *W(SCREEN_PIXELS), FORMAT_32BIT, 0x200, 0x100);
    CALL4(f_089E1204, SCREEN_ENTRY, SCREEN_TEXTURE, SCREEN_NUMBER, 0x40800000u);
    *W(SCREEN_LIST) = SCREEN_ENTRY;
    *W(SCREEN_LIST + 4) = 1;
    CALL2(f_089E1234, SCREEN_NUMBER, 0);
    CALL1(f_089E0D54, SCREEN_LIST);
    *W(0x092E22E0u) = 0;
}

/* Three words of a picture list (+48, +80, +108) copied from its model. */
static void list_words(gaddr to, gaddr from) {
    *W(to + 48) = *W(from + 48); *W(to + 80) = *W(from + 80); *W(to + 108) = *W(from + 108);
}

/* (): the fight screen's pictures, loaded with the loading flag on: the 2D library's set-up, the
   screen picture, memory for the palette's colours the first time, the three picture lists' words
   from their models, the current pad's record cleared, the fight's file read (waited for a frame at
   a time), and the palette set. */
SFA_FUNC(0881494C, fight_pictures_start) {
    const gaddr a = list_tiles_kept_at(0), a_to = 0x08E75A18u, b = 0x08A0577Cu, b_to = list_palettes_at(0);
    const gaddr d = list_pictures_kept_at(0), d_to = list_pictures_at(0), file_done = 0x08E76068u;
    CALL1(f_088D7EA0, 1);
    CALL2(f_089E15E8, 0x09351E00u, 0x180);
    *W(SCREEN_PIXELS) = 0x08F58140u;
    CALL2(f_088AC550, 0x08F58140u, 0x092E0000u);
    *W(a_to + 160) = *W(a + 160);
    if (*W(b + 160) == 0) *W(b + 160) = CALL1(f_089E04EC, 0x1400);
    CALL2(f_089E1234, 0x18, 0x40);
    *W(b_to + 48) = *W(b + 48);
    uint32_t b80 = *W(b + 80), b108 = *W(b + 108);
    *W(b_to + 80) = b80;
    list_words(d_to, d);
    list_words(list_tiles_at(0), 0x08A056D4u);
    *W(b_to + 108) = b108;
    CALL1(f_088139CC, 1);
    uint32_t d76 = *W(d + 76), a76 = *W(a + 76);
    *W(d_to + 76) = d76;
    gaddr pad = 0x08E76088u + (uint32_t)*B(0x08E76084u) * 216;
    *W(a_to + 76) = a76;
    *B(pad + 202) = 0; *B(pad + 203) = 0; *H(pad + 208) = 0; *B(pad + 204) = 0;
    CALL3(f_088075F8, *W(0x08A03190u), 0, 0);
    while (*B(file_done + 4) == 0) CALL1(f_088054F0, 1);
    *H(slot_character_live_at(2)) = 0xFFFF; *H(slot_character_live_at(1)) = 0xFFFF; *H(slot_character_live_at(0)) = 0xFFFF;
    CALL3(f_089E11C8, 0x092E0180u, *W(b + 160), 0x100);
    *W(0x092E0980u) = 1;
    CALL1(f_088D7EA0, 0);
}

/* (): the fight task's next step, its counters cleared, the sprite pictures started, then three
   more set-ups (they are called with the registers as they are; the return address is kept, as the
   last of them leaves its own behind). */
SFA_FUNC(088B2E68, fight_step_reset) {
    uint32_t back = c->r[31];
    uint16_t step = *H(GAME + G_STEP);
    *B(GAME + G_92) = 0;
    *H(GAME + G_STEP) = (uint16_t)(step + 1);
    *H(0x08B02852u) = 0;
    *H(BATTLE + 40) = 0;
    static const uint8_t CLEARED[] = { 10, 8, 6, 22, 20, 18, 16, 14 };
    for (unsigned i = 0; i < sizeof CLEARED; i++) *H(GAME + CLEARED[i]) = 0;
    f_0880B57C(c);
    f_08821FEC(c);
    f_088B2EFC(c);
    *H(GAME + 14) = 0;
    f_0881CBDC(c);
    c->r[31] = back;
}

/* ---- the fight's common pictures ---- */

#define LOADER_RECORDS 0x08E76088u   /* 216 bytes a record, the current one at 0x08E76084 */
#define LOADER_CURRENT 0x08E76084u   /* u8 */

void f_088D7EA0(Cpu *c);   /* (on): the loader's lock */
void f_08808424(Cpu *c);   /* (archive): queued */
void f_089E1234(Cpu *c);   /* (texture, size): made */

/* The loader's current record cleared for a new load. */
static void loader_record_clear(void) {
    gaddr rec = LOADER_RECORDS + (uint32_t)*B(LOADER_CURRENT) * 216;
    *B(rec + 202) = 0; *B(rec + 203) = 0; *H(rec + 208) = 0; *B(rec + 204) = 0;
}

/* List `list`'s tiles and pictures (and list 17's palettes) put back from the kept copies when it has
   none, then its archive queued. Gives whether it did. */
static int list_back(Cpu *c, uint32_t list, uint32_t archive) {
    if (*W(list_tile_sets_at(list)) != 0) return 0;
    *W(list_tile_sets_at(list)) = *W(list_tiles_kept_at(list));
    *W(list_pictures_at(list)) = *W(list_pictures_kept_at(list));
    if (list == 17) *W(list_palettes_at(list)) = *W(list_palettes_kept_at(list));
    ARG(0) = archive; f_08808424(c);
    return 1;
}

/* (): the fight's common pictures under the loader's lock: the record cleared; lists 9, 7, 17 and 24 put
   back with their archives where missing; with list 17 also its twelve textures 0x20 - 0x2B. */
SFA_FUNC(08813F44, fight_common_load) {
    ARG(0) = 1; f_088D7EA0(c);
    loader_record_clear();
    list_back(c, 9, 0x15);
    list_back(c, 7, 1);
    if (list_back(c, 17, 2))
        for (uint32_t t = 0; t < 12; t++) { ARG(0) = 0x20 + t; ARG(1) = t == 10 ? 0x62 : 0x3F; f_089E1234(c); }
    list_back(c, 24, 0x1A);
    ARG(0) = 0; f_088D7EA0(c);
}
