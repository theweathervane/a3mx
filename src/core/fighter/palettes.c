/* A fighter's palettes by its shade.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../select/slot_tables.h"
#include "../guest_mem.h"

void f_0880AEA8(Cpu *c);   /* (0, colours, 0, slot, 1): a palette slot set */

#define F_SLOT         13            /* its palette slot; the shade goes in the next */
#define F_ID           337           /* its side */
#define F_COLOUR       376           /* s8 */
#define F_DATA         416           /* its data: +132 the shades, 32 bytes a row */
#define F_SHADE        657           /* s8: the shade it has */

/* (0, colours, 0, slot, 1) */
static void palette_set(Cpu *c, gaddr colours, uint32_t slot) {
    CALL5(f_0880AEA8, 0, colours, 0, slot, 1);
}

/* (fighter, shade): unless it already has this shade, its palettes again: the shade's row (shade +
   3 x colour - 0x12) into the slot after its own, and its colour from its side's list into its own. */
SFA_FUNC(0886F684, fighter_shade_palettes) {
    gaddr fighter = ARG(0);
    int32_t shade = (int8_t)ARG(1);
    gaddr shades = *W(*W(fighter + F_DATA) + 132);
    if (S8(fighter + F_SHADE) == shade) { ARG(0) = shades; return; }
    int32_t colour = S8(fighter + F_COLOUR);
    uint32_t row = ((uint32_t)(shade + 3 * colour - 0x12) & 0xFFFF) << 5;
    palette_set(c, shades + row, *B(fighter + F_SLOT) + 1u);
    gaddr side = *W(list_palettes_at((uint32_t)(int32_t)S8(fighter + F_ID)));
    palette_set(c, side + 160u * (uint32_t)(int32_t)S8(fighter + F_COLOUR), *B(fighter + F_SLOT));
}

void f_0886EB48(Cpu *c);   /* (fighter, n, table) */
void f_08822F54(Cpu *c);   /* (list, 0): an object made */

#define F_PICTURES     416           /* its 39-word picture table */
#define F_HELPER       40            /* its list-0 helper */
#define PICTURES_17    0x08A8A6F8u

/* (fighter): +171 cleared, +12 = -1, its picture table from PICTURES_17, 0x0886EB48 (0x17, 0x08A8A794),
   +164 = 1, +828 cleared and a helper of list 0 linked both ways. */
SFA_FUNC(08961AA8, fighter_table_copy_17) {
    gaddr fighter = ARG(0);
    *B(fighter + 171) = 0;
    gaddr to = *W(fighter + F_PICTURES);
    *B(fighter + 12) = 0xFF;
    for (uint32_t n = 0; n < 0x27; n++) *W(to + 4 * n) = *W(PICTURES_17 + 4 * n);
    ARG(0) = fighter; ARG(1) = 0x17; ARG(2) = 0x08A8A794u; f_0886EB48(c);
    *W(fighter + 164) = 1;
    *W(fighter + 828) = 0;
    ARG(0) = 0; ARG(1) = 0; f_08822F54(c);
    gaddr helper = c->r[2];
    if (helper != 0) { *W(helper + 88) = fighter; *W(fighter + F_HELPER) = helper; }
}

#define PICTURES_8     0x08A5FDD4u

/* (fighter): +171 cleared, +12 = -1, its picture table from PICTURES_8, 0x0886EB48 (8, 0x08A5FE70),
   its colour its side, +164 = 1 and a helper of list 8 facing its way, linked both ways. */
SFA_FUNC(08914344, fighter_table_copy_8) {
    gaddr fighter = ARG(0);
    *B(fighter + 171) = 0;
    gaddr to = *W(fighter + F_PICTURES);
    *B(fighter + 12) = 0xFF;
    for (uint32_t n = 0; n < 0x27; n++) *W(to + 4 * n) = *W(PICTURES_8 + 4 * n);
    ARG(0) = fighter; ARG(1) = 8; ARG(2) = 0x08A5FE70u; f_0886EB48(c);
    *H(fighter + 86) = (uint16_t)(int32_t)S8(fighter + F_ID);
    *W(fighter + 164) = 1;
    ARG(0) = 8; ARG(1) = 0; f_08822F54(c);
    gaddr helper = c->r[2];
    if (helper != 0) { *W(fighter + F_HELPER) = helper; *B(helper + 11) = *B(fighter + 11); *W(helper + 88) = fighter; }
}

#define PICTURES_B     0x08A6A20Cu

/* (fighter): +171 cleared, +12 = -1, its picture table from PICTURES_B, 0x0886EB48 (0xB, 0x08A6A2A8),
   its colour its side, +164 = 1, +820 cleared and a helper of list 0xB of its character linked both
   ways. */
SFA_FUNC(0892484C, fighter_table_copy_b) {
    gaddr fighter = ARG(0);
    *B(fighter + 171) = 0;
    gaddr to = *W(fighter + F_PICTURES);
    *B(fighter + 12) = 0xFF;
    for (uint32_t n = 0; n < 0x27; n++) *W(to + 4 * n) = *W(PICTURES_B + 4 * n);
    ARG(0) = fighter; ARG(1) = 0xB; ARG(2) = 0x08A6A2A8u; f_0886EB48(c);
    *H(fighter + 86) = (uint16_t)(int32_t)S8(fighter + F_ID);
    *W(fighter + 164) = 1;
    *W(fighter + 820) = 0;
    ARG(0) = 0xB; ARG(1) = 0; f_08822F54(c);
    gaddr helper = c->r[2];
    if (helper != 0) { *W(helper + 88) = fighter; *W(fighter + F_HELPER) = helper; *B(helper + 3) = (uint8_t)S8(fighter + 338); }
}

#define PICTURES_1D    0x08A954F4u

/* (fighter): +171 cleared, +12 = -1, its picture table from PICTURES_1D, 0x0886EB48 (0x1D, 0x08A95590)
   and +164 = 1. */
SFA_FUNC(0898920C, fighter_table_copy) {
    gaddr fighter = ARG(0);
    *B(fighter + 171) = 0;
    *B(fighter + 12) = 0xFF;
    gaddr to = *W(fighter + F_PICTURES);
    for (uint32_t n = 0; n < 0x27; n++) *W(to + 4 * n) = *W(PICTURES_1D + 4 * n);
    ARG(0) = fighter; ARG(1) = 0x1D; ARG(2) = 0x08A95590u; f_0886EB48(c);
    *W(fighter + 164) = 1;
}

#define PICTURES_3     0x08A4B88Cu

/* (fighter): +171 cleared, +12 = -1, its picture table from PICTURES_3, 0x0886EB48 (3, 0x08A4B928),
   +549 cleared, its colour its side, +164 = 1 and a helper of list 3 linked both ways, with the
   fighter's side, +164, +12 and +14. */
SFA_FUNC(088FC974, fighter_table_copy_3) {
    gaddr fighter = ARG(0);
    *B(fighter + 171) = 0;
    gaddr to = *W(fighter + F_PICTURES);
    *B(fighter + 12) = 0xFF;
    for (uint32_t n = 0; n < 0x27; n++) *W(to + 4 * n) = *W(PICTURES_3 + 4 * n);
    ARG(0) = fighter; ARG(1) = 3; ARG(2) = 0x08A4B928u; f_0886EB48(c);
    *B(fighter + 549) = 0;
    *H(fighter + 86) = (uint16_t)(int32_t)S8(fighter + F_ID);
    *W(fighter + 164) = 1;
    ARG(0) = 3; ARG(1) = 0; f_08822F54(c);
    gaddr helper = c->r[2];
    if (helper == 0) return;
    *W(helper + 88) = fighter;
    *H(helper + 86) = (uint16_t)(int32_t)S8(fighter + F_ID);
    *W(helper + 164) = *W(fighter + 164);
    *W(fighter + F_HELPER) = helper;
    *B(helper + 12) = (uint8_t)S8(fighter + 12);
    *B(helper + 14) = *B(fighter + 14);
}

void f_08822EAC(Cpu *c);   /* (list, n): an object made */

#define PICTURES_20    0x08A9ACCCu
#define PICTURES_1A    0x08A8FE6Cu

/* (fighter): +171 cleared, +12 = -1, its picture table from PICTURES_20, 0x0886EB48 (0x20, 0x08A9AD68),
   +549 cleared, its colour its side, +164 = 1 and a helper of list 0x16 linked both ways, with the
   fighter's side, +164, +12 and +14. */
SFA_FUNC(0899A86C, fighter_table_copy_20) {
    gaddr fighter = ARG(0);
    *B(fighter + 171) = 0;
    gaddr to = *W(fighter + F_PICTURES);
    *B(fighter + 12) = 0xFF;
    for (uint32_t n = 0; n < 0x27; n++) *W(to + 4 * n) = *W(PICTURES_20 + 4 * n);
    ARG(0) = fighter; ARG(1) = 0x20; ARG(2) = 0x08A9AD68u; f_0886EB48(c);
    *B(fighter + 549) = 0;
    *H(fighter + 86) = (uint16_t)(int32_t)S8(fighter + F_ID);
    *W(fighter + 164) = 1;
    ARG(0) = 0x16; ARG(1) = 0; f_08822F54(c);
    gaddr helper = c->r[2];
    if (helper == 0) return;
    *W(helper + 88) = fighter;
    *H(helper + 86) = (uint16_t)(int32_t)S8(fighter + F_ID);
    *W(helper + 164) = *W(fighter + 164);
    *W(fighter + F_HELPER) = helper;
    *B(helper + 12) = (uint8_t)S8(fighter + 12);
    *B(helper + 14) = *B(fighter + 14);
}

/* (fighter): +171 cleared, +12 = -1, +164 = 1, its picture table from PICTURES_1A, 0x0886EB48 (0x1A,
   0x08A8FF08) and an object of list 0x16 of its character with it as owner, with its +12 .. +15, +24
   and +38, +72 = 1 and +73 cleared. */
SFA_FUNC(08971FE4, fighter_table_copy_1a) {
    gaddr fighter = ARG(0);
    *B(fighter + 171) = 0;
    gaddr to = *W(fighter + F_PICTURES);
    *B(fighter + 12) = 0xFF;
    *W(fighter + 164) = 1;
    for (uint32_t n = 0; n < 0x27; n++) *W(to + 4 * n) = *W(PICTURES_1A + 4 * n);
    ARG(0) = fighter; ARG(1) = 0x1A; ARG(2) = 0x08A8FF08u; f_0886EB48(c);
    ARG(0) = 0x16; ARG(1) = 0; f_08822EAC(c);
    gaddr helper = c->r[2];
    if (helper == 0) return;
    *B(helper + 73) = 0;
    *B(helper + 3) = (uint8_t)S8(fighter + 338);
    *W(helper + 88) = fighter;
    *B(helper + 12) = (uint8_t)S8(fighter + 12);
    *B(helper + 13) = *B(fighter + 13);
    *B(helper + 14) = *B(fighter + 14);
    *B(helper + 72) = 1;
    *H(helper + 24) = *H(fighter + 24);
    *H(helper + 38) = (uint16_t)S16(fighter + 38);
    *B(helper + 15) = *B(fighter + 15);
}

#define PICTURES_19    0x08A8DB74u

/* (fighter): +171 cleared, +12 = -1, its picture table from PICTURES_19, 0x0886EB48 (0x19, 0x08A8DC10),
   its colour its side, +164 = 1 and a helper of list 0x19 of its character linked both ways, its
   timer cleared, with the fighter's side and +164. */
SFA_FUNC(0896A964, fighter_table_copy_19) {
    gaddr fighter = ARG(0);
    *B(fighter + 171) = 0;
    gaddr to = *W(fighter + F_PICTURES);
    *B(fighter + 12) = 0xFF;
    for (uint32_t n = 0; n < 0x27; n++) *W(to + 4 * n) = *W(PICTURES_19 + 4 * n);
    ARG(0) = fighter; ARG(1) = 0x19; ARG(2) = 0x08A8DC10u; f_0886EB48(c);
    *H(fighter + 86) = (uint16_t)(int32_t)S8(fighter + F_ID);
    *W(fighter + 164) = 1;
    ARG(0) = 0x19; ARG(1) = *B(fighter + 338); f_08822F54(c);
    gaddr helper = c->r[2];
    if (helper == 0) return;
    *W(helper + 88) = fighter;
    *H(helper + 82) = 0;
    *W(fighter + F_HELPER) = helper;
    *H(helper + 86) = (uint16_t)(int32_t)S8(fighter + F_ID);
    *W(helper + 164) = *W(fighter + 164);
}

void f_089C393C(Cpu *c);   /* (fighter, n): its parts reset */
void f_089C3B0C(Cpu *c);   /* (fighter, kind, b): fighter_helper_32 */

#define PICTURES_32    0x08AB16DCu

/* (fighter): +171 = 1, +12 = -1, its picture table from PICTURES_32, its parts reset (0x28), its
   colour its side, +164 = 1 and a helper of list 0x32 (kind 4). */
SFA_FUNC(089C33E4, fighter_table_parts_32) {
    gaddr fighter = ARG(0);
    *B(fighter + 171) = 1;
    gaddr to = *W(fighter + F_PICTURES);
    *B(fighter + 12) = 0xFF;
    for (uint32_t n = 0; n < 0x27; n++) *W(to + 4 * n) = *W(PICTURES_32 + 4 * n);
    ARG(0) = fighter; ARG(1) = 0x28; f_089C393C(c);
    *H(fighter + 86) = (uint16_t)(int32_t)S8(fighter + F_ID);
    *W(fighter + 164) = 1;
    ARG(0) = fighter; ARG(1) = 4; ARG(2) = 0; f_089C3B0C(c);
}

#define PICTURES_E     0x08A7057Cu

/* (fighter): +171 cleared, +12 = -1, its picture table from PICTURES_E, 0x0886EB48 (0xE, 0x08A70618),
   its colour its side, +164 = 1 and a helper of list 0xE of its character linked both ways, with the
   fighter's place, facing, +12 .. +14, character, side and +164. */
SFA_FUNC(089337D4, fighter_table_copy_e) {
    gaddr fighter = ARG(0);
    *B(fighter + 171) = 0;
    gaddr to = *W(fighter + F_PICTURES);
    *B(fighter + 12) = 0xFF;
    for (uint32_t n = 0; n < 0x27; n++) *W(to + 4 * n) = *W(PICTURES_E + 4 * n);
    ARG(0) = fighter; ARG(1) = 0xE; ARG(2) = 0x08A70618u; f_0886EB48(c);
    *H(fighter + 86) = (uint16_t)(int32_t)S8(fighter + F_ID);
    *W(fighter + 164) = 1;
    ARG(0) = 0xE; ARG(1) = *B(fighter + 338); f_08822F54(c);
    gaddr helper = c->r[2];
    if (helper == 0) return;
    *W(helper + 88) = fighter;
    *W(fighter + F_HELPER) = helper;
    *W(helper + 16) = *W(fighter + 16);
    *W(helper + 20) = *W(fighter + 20);
    *B(helper + 11) = *B(fighter + 11);
    *B(helper + 14) = *B(fighter + 14);
    *B(helper + 12) = (uint8_t)S8(fighter + 12);
    *B(helper + 13) = *B(fighter + 13);
    *B(helper + 3) = (uint8_t)S8(fighter + 338);
    *H(helper + 86) = (uint16_t)(int32_t)S8(fighter + F_ID);
    *W(helper + 164) = *W(fighter + 164);
}

#define PICTURES_10    0x08A763ECu

/* (fighter): +171 cleared, +12 = -1, its picture table from PICTURES_10, 0x0886EB48 (0x10, 0x08A76488),
   +164 = 1 and a helper of list 0x10 (its side, +164, +138 = 1) linked both ways. */
SFA_FUNC(08942764, fighter_table_copy_10) {
    gaddr fighter = ARG(0);
    *B(fighter + 171) = 0;
    gaddr to = *W(fighter + F_PICTURES);
    *B(fighter + 12) = 0xFF;
    for (uint32_t n = 0; n < 0x27; n++) *W(to + 4 * n) = *W(PICTURES_10 + 4 * n);
    ARG(0) = fighter; ARG(1) = 0x10; ARG(2) = 0x08A76488u; f_0886EB48(c);
    *W(fighter + 164) = 1;
    ARG(0) = 0x10; ARG(1) = 0; f_08822F54(c);
    gaddr helper = c->r[2];
    if (helper == 0) return;
    *W(helper + 88) = fighter;
    *H(helper + 86) = (uint16_t)(int32_t)S8(fighter + F_ID);
    *W(helper + 164) = *W(fighter + 164);
    *B(helper + 138) = 1;
    *W(fighter + F_HELPER) = helper;
}

/* The start shared by the picture-table set-ups below: +171 cleared, +12 = -1, the table from `from`,
   0x0886EB48 (k, table), its colour its side, +164 = 1. */
static void table_copy(Cpu *c, gaddr fighter, gaddr from, uint32_t k, gaddr table) {
    *B(fighter + 171) = 0;
    gaddr to = *W(fighter + F_PICTURES);
    *B(fighter + 12) = 0xFF;
    for (uint32_t n = 0; n < 0x27; n++) *W(to + 4 * n) = *W(from + 4 * n);
    ARG(0) = fighter; ARG(1) = k; ARG(2) = table; f_0886EB48(c);
    *H(fighter + 86) = (uint16_t)(int32_t)S8(fighter + F_ID);
    *W(fighter + 164) = 1;
}

/* (fighter): its picture table from 0x08A64238 (9, 0x08A642D4), +0x338 / +0x33C cleared and a helper of
   list 9 of its character linked both ways (its +44), with the fighter's place, facing, +12 .. +14,
   side and +164. */
SFA_FUNC(08917FE0, fighter_table_copy_9) {
    gaddr fighter = ARG(0);
    table_copy(c, fighter, 0x08A64238u, 9, 0x08A642D4u);
    *B(fighter + 0x33C) = 0; *B(fighter + 0x338) = 0;
    ARG(0) = 9; ARG(1) = *B(fighter + 338); f_08822F54(c);
    gaddr helper = c->r[2];
    if (helper == 0) return;
    *W(helper + 88) = fighter;
    *W(fighter + 44) = helper;
    *W(helper + 16) = *W(fighter + 16);
    *W(helper + 20) = *W(fighter + 20);
    *B(helper + 11) = *B(fighter + 11);
    *B(helper + 14) = *B(fighter + 14);
    *B(helper + 12) = (uint8_t)S8(fighter + 12);
    *B(helper + 13) = *B(fighter + 13);
    *H(helper + 86) = (uint16_t)(int32_t)S8(fighter + F_ID);
    *W(helper + 164) = *W(fighter + 164);
}

/* (fighter): its picture table from 0x08A51384 (4, 0x08A51420) and two helpers of list 4 ((4, 0) as its
   +44, (4, 1) as its +40) with it as owner, its side, +164 and character (as +7); the second only when
   the first is made. */
SFA_FUNC(08900DF4, fighter_table_copy_4) {
    gaddr fighter = ARG(0);
    table_copy(c, fighter, 0x08A51384u, 4, 0x08A51420u);
    for (uint32_t k = 0; k < 2; k++) {
        ARG(0) = 4; ARG(1) = k; f_08822F54(c);
        gaddr helper = c->r[2];
        if (helper == 0) return;
        *W(helper + 88) = fighter;
        *H(helper + 86) = (uint16_t)(int32_t)S8(fighter + F_ID);
        *W(helper + 164) = *W(fighter + 164);
        *W(fighter + (k ? 40 : 44)) = helper;
        *B(helper + 7) = (uint8_t)S8(fighter + 338);
    }
}

/* (fighter, shade): unless it already has this shade, the row for its colour from its data's `at`
   (per rows a colour) into its slot + add, count palettes. */
static void shade_rows(Cpu *c, unsigned at, unsigned per, unsigned add, uint32_t count) {
    gaddr fighter = ARG(0);
    int32_t shade = (int8_t)ARG(1);
    gaddr shades = *W(*W(fighter + F_DATA) + at);
    if (S8(fighter + F_SHADE) == shade) { ARG(1) = shades; return; }
    uint32_t row = (((uint32_t)(int32_t)S8(fighter + F_COLOUR) * per) & 0xFFFF) << 5;
    CALL5(f_0880AEA8, 0, shades + row, 0, *B(fighter + F_SLOT) + add, count);
}
SFA_FUNC(0886F9A4, fighter_shade_rows_132) { shade_rows(c, 132, 4, 0, 1); }
SFA_FUNC(0886FADC, fighter_shade_rows_136) { shade_rows(c, 136, 2, 3, 2); }

#define F_CHARACTER    338

/* The colours of the fighter's side (its list's palettes). */
static gaddr side_colours(gaddr fighter) {
    return *W(list_palettes_at((uint32_t)(int32_t)S8(fighter + F_ID)));
}

/* (fighter, mode): unless it already has this mode (+657), its two palettes from its side's colours
   for its colour: character 0x29 by 256-byte rows (+0x80 into its slot + 4, four; then the row into its
   slot, two), the others by 160-byte rows (+0x60 into its slot + 3; then the row into its slot; two
   each). */
SFA_FUNC(0886EFEC, fighter_mode_palette) {
    gaddr fighter = ARG(0);
    int32_t mode = (int8_t)ARG(1);
    if (S8(fighter + F_SHADE) == mode) return;
    uint32_t colour = (uint32_t)(int32_t)S8(fighter + F_COLOUR);
    uint32_t slot = *B(fighter + F_SLOT);
    if (S8(fighter + F_CHARACTER) == 0x29) {
        CALL5(f_0880AEA8, 0, side_colours(fighter) + (colour << 8) + 0x80, 0, slot + 4, 4);
        CALL5(f_0880AEA8, 0, side_colours(fighter) + (colour << 8), 0, *B(fighter + F_SLOT), 2);
    } else {
        CALL5(f_0880AEA8, 0, side_colours(fighter) + colour * 160 + 0x60, 0, slot + 3, 2);
        CALL5(f_0880AEA8, 0, side_colours(fighter) + colour * 160, 0, *B(fighter + F_SLOT), 2);
    }
}

void f_089A8A18(Cpu *c);   /* (fighter, 0): its list-0x83 effect */

/* (fighter): its picture table from 0x08A9E62C (0x23, 0x08A9E6C8), then its list-0x83 effect. */
SFA_FUNC(089A57B4, fighter_table_copy_23) {
    gaddr fighter = ARG(0);
    table_copy(c, fighter, 0x08A9E62Cu, 0x23, 0x08A9E6C8u);
    CALL2(f_089A8A18, fighter, 0);
}

/* (fighter, mode): unless it already has this mode, palettes from its data's +128 colours: the shared
   row +0x1C0 into its slot + 4 and its colour's row (colour + 8) into its slot; character 0x29 first
   +0x4C0 into slot + 5 and its row + 0x300 into slot + 1. */
SFA_FUNC(0886EEC8, fighter_mode_palette_2) {
    gaddr fighter = ARG(0);
    int32_t mode = (int8_t)ARG(1);
    if (S8(fighter + F_SHADE) == mode) return;
    gaddr colours = *W(*W(fighter + F_DATA) + 128);
    uint32_t row = (((uint32_t)S8(fighter + F_COLOUR) + 8) & 0xFFFF) << 5;
    if (S8(fighter + F_CHARACTER) == 0x29) {
        palette_set(c, colours + 0x4C0, *B(fighter + F_SLOT) + 5u);
        palette_set(c, colours + 0x1C0, *B(fighter + F_SLOT) + 4u);
        palette_set(c, colours + row + 0x300, *B(fighter + F_SLOT) + 1u);
    } else palette_set(c, colours + 0x1C0, *B(fighter + F_SLOT) + 4u);
    palette_set(c, colours + row, *B(fighter + F_SLOT));
}

/* ---- character 0x1E's picture table and its 0x1F partner ------------------------------------------- */

#define GAME           0x08E75910u
#define BATTLE         0x092E1228u
#define B_LAYOUT       56            /* BATTLE + 56, s16: the line-up */
#define F_PARTNER_1F   600           /* the fighter of character 0x1F beside it, 0 for none */

/* The fighter of character 0x1F on its side of the line-up, if any: none in modes 0xF and 0x13, mode 7
   with BATTLE + 79 = 5, mode 0x10 with BATTLE + 159 = 3, or line-up 0 (no partners). Line-ups 1 and 2
   look at the partners (2 and 3: an odd side the first) and leave sides 0 and 1 out; line-up 3 looks at
   the players (an odd side the first) and leaves side 2 out. */
static void partner_1f(gaddr fighter) {
    int32_t mode = S8(GAME + 114);
    if (mode == 0xF || mode == 0x13 || (mode == 7 && S8(BATTLE + 79) == 5) || (mode == 0x10 && S8(BATTLE + 159) == 3)) {
        *W(fighter + F_PARTNER_1F) = 0;
        return;
    }
    int32_t lineup = S16(BATTLE + B_LAYOUT);
    if (lineup < 0 || lineup > 3) return;
    int32_t side = S8(fighter + F_ID);
    if (lineup == 0 || (lineup == 1 && side == 0) || (lineup == 2 && side == 1) || (lineup == 3 && side == 2)) {
        *W(fighter + F_PARTNER_1F) = 0;
        return;
    }
    uint32_t other = lineup == 3 ? ((side & 1) ? 0 : 1) : ((side & 1) ? 2 : 3);
    gaddr partner = fighter_at(other);
    *W(fighter + F_PARTNER_1F) = S8(partner + F_CHARACTER) == 0x1F ? partner : 0;
}

/* (fighter): its picture table from 0x08A96A24 (0x1E, 0x08A96AC0; its colour left as it is), +164 = 1
   and its 0x1F partner. */
SFA_FUNC(08993844, fighter_table_copy_1e) {
    gaddr fighter = ARG(0);
    *B(fighter + 171) = 0;
    *B(fighter + 12) = 0xFF;
    gaddr to = *W(fighter + F_PICTURES);
    for (uint32_t n = 0; n < 0x27; n++) *W(to + 4 * n) = *W(0x08A96A24u + 4 * n);
    ARG(0) = fighter; ARG(1) = 0x1E; ARG(2) = 0x08A96AC0u; f_0886EB48(c);
    *W(fighter + 164) = 1;
    partner_1f(fighter);
}

/* (fighter): its picture table from 0x08A9BD84 (0x21, 0x08A9BE20; its colour left as it is), +164 = 1
   and a helper of list 0x24 linked both ways (its +88, the fighter's +40). */
SFA_FUNC(0899DB50, fighter_table_copy_21) {
    gaddr fighter = ARG(0);
    *B(fighter + 171) = 0;
    *B(fighter + 12) = 0xFF;
    gaddr to = *W(fighter + F_PICTURES);
    for (uint32_t n = 0; n < 0x27; n++) *W(to + 4 * n) = *W(0x08A9BD84u + 4 * n);
    ARG(0) = fighter; ARG(1) = 0x21; ARG(2) = 0x08A9BE20u; f_0886EB48(c);
    *W(fighter + 164) = 1;
    ARG(0) = 0x24; ARG(1) = 0; f_08822F54(c);
    gaddr helper = c->r[2];
    if (helper != 0) { *W(helper + 88) = fighter; *W(fighter + F_HELPER) = helper; }
}

void f_08822EAC(Cpu *c);   /* (list, kind): an object made */

#define G_MODE_114     114
#define F_OWN_BUTTONS  362           /* u16 */

/* (fighter): its picture table from 0x08A74290 (0xF, 0x08A7432C); outside mode 2, in a plain battle
   (BATTLE + 59 and the line-up clear), on stage 0xF or for a person holding 0x210, a helper of list
   0x46 pointing back at it with its side (as +122 and the colour), +121 and +164. */
SFA_FUNC(0893BA20, fighter_table_copy_f) {
    gaddr fighter = ARG(0);
    table_copy(c, fighter, 0x08A74290u, 0xF, 0x08A7432Cu);
    if (S8(GAME + G_MODE_114) == 2 || S8(BATTLE + 59) != 0 || S16(BATTLE + B_LAYOUT) != 0) return;
    if (!(S16(BATTLE) == 0xF || (S8(fighter + 373) == 0 && (*H(fighter + F_OWN_BUTTONS) & 0x210) == 0x210))) return;
    ARG(0) = 0x46; ARG(1) = 0; f_08822EAC(c);
    gaddr helper = c->r[2];
    if (helper == 0) return;
    *W(helper + 88) = fighter;
    *B(helper + 122) = (uint8_t)S8(fighter + F_ID);
    *B(helper + 121) = (uint8_t)S8(fighter + 121);
    *H(helper + 86) = (uint16_t)(int32_t)S8(fighter + F_ID);
    *W(helper + 164) = *W(fighter + 164);
}

void f_089B78B0(Cpu *c); void f_089BE2B0(Cpu *c); void f_089C5DD8(Cpu *c);   /* (fighter, 1) */

/* As table_copy, but +171 set: the table from `from`, 0x0886EB48 (k, table), its colour its side,
   +164 = 1; then `then` (fighter, 1). */
static void table_copy_171(Cpu *c, gaddr from, uint32_t k, gaddr table, GuestFunc then) {
    gaddr fighter = ARG(0);
    *B(fighter + 171) = 1;
    *B(fighter + 12) = 0xFF;
    gaddr to = *W(fighter + F_PICTURES);
    for (uint32_t n = 0; n < 0x27; n++) *W(to + 4 * n) = *W(from + 4 * n);
    ARG(0) = fighter; ARG(1) = k; ARG(2) = table; f_0886EB48(c);
    *H(fighter + 86) = (uint16_t)(int32_t)S8(fighter + F_ID);
    *W(fighter + 164) = 1;
    ARG(0) = fighter; ARG(1) = 1; then(c);
}
SFA_FUNC(089B7660, fighter_table_copy_26) { table_copy_171(c, 0x08AA7198u, 0x26, 0x08AA7234u, f_089B78B0); }
SFA_FUNC(089BDE60, fighter_table_copy_27) { table_copy_171(c, 0x08AAA268u, 0x27, 0x08AAA304u, f_089BE2B0); }
SFA_FUNC(089CA194, fighter_table_copy_29) { table_copy_171(c, 0x08AB5EE0u, 0x29, 0x08AB5F7Cu, f_089C5DD8); }

/* (fighter): its picture table from 0x08A9234C (0x1B, 0x08A923E8; its colour left as it is), +164 = 1,
   +0x338 cleared; the battle's first one (BATTLE + 58 counts them) makes a helper of list 0x1C (3);
   then a helper of list 0x1B as its +44; both shown and pointing back at it with its side (as the
   colour) and +164. */
SFA_FUNC(0897A0E8, fighter_table_copy_1b) {
    gaddr fighter = ARG(0);
    *B(fighter + 171) = 0;
    *B(fighter + 12) = 0xFF;
    gaddr to = *W(fighter + F_PICTURES);
    for (uint32_t n = 0; n < 0x27; n++) *W(to + 4 * n) = *W(0x08A9234Cu + 4 * n);
    ARG(0) = fighter; ARG(1) = 0x1B; ARG(2) = 0x08A923E8u; f_0886EB48(c);
    *W(fighter + 164) = 1;
    *B(fighter + 0x338) = 0;
    if (S8(BATTLE + 58) == 0) {
        ARG(0) = 0x1C; ARG(1) = 3; f_08822EAC(c);
        gaddr helper = c->r[2];
        if (helper != 0) {
            *B(helper) = 1; *B(helper + 1) = 0; *B(helper + 2) = 0x1C; *B(helper + 3) = 3;
            *W(helper + 88) = fighter;
            *H(helper + 86) = (uint16_t)(int32_t)S8(fighter + F_ID);
            *W(helper + 164) = *W(fighter + 164);
            *B(BATTLE + 58) = (uint8_t)(S8(BATTLE + 58) + 1);
        }
    }
    ARG(0) = 0x1B; ARG(1) = 0; f_08822F54(c);
    gaddr helper = c->r[2];
    if (helper == 0) return;
    *B(helper) = 1; *B(helper + 1) = 0; *B(helper + 2) = 0x1B; *B(helper + 3) = 0;
    *W(helper + 88) = fighter;
    *W(fighter + 44) = helper;
    *H(helper + 86) = (uint16_t)(int32_t)S8(fighter + F_ID);
    *W(helper + 164) = *W(fighter + 164);
}

/* (fighter): its picture table from 0x08A66B90 (0xA, 0x08A66C2C), and a helper of list 0xA for its
   character linked both ways (its +88, the fighter's +40) at its place, with its facing, +14,
   character (as +3), side (as the colour) and +164, +78 = -1. */
SFA_FUNC(0891F6E8, fighter_table_copy_a) {
    gaddr fighter = ARG(0);
    table_copy(c, fighter, 0x08A66B90u, 0xA, 0x08A66C2Cu);
    ARG(0) = 0xA; ARG(1) = *B(fighter + F_CHARACTER); f_08822F54(c);
    gaddr helper = c->r[2];
    if (helper == 0) return;
    *W(helper + 88) = fighter;
    *W(fighter + F_HELPER) = helper;
    *W(helper + 16) = *W(fighter + 16);
    *B(helper + 78) = 0xFF;
    *W(helper + 20) = *W(fighter + 20);
    *B(helper + 11) = *B(fighter + 11);
    *B(helper + 14) = *B(fighter + 14);
    *B(helper + 3) = (uint8_t)S8(fighter + F_CHARACTER);
    *H(helper + 86) = (uint16_t)(int32_t)S8(fighter + F_ID);
    *W(helper + 164) = *W(fighter + 164);
}

/* (fighter): its picture table from 0x08AA3ADC (0x25, 0x08AA3B78); a person in a plain battle (no
   line-up) holding 0xC0 gets +0x3D8 = 0x08AA2F88 and two helpers of list 0x15 as its +40 and +44 (+78 =
   0 and 1) pointing back at it with its side (as the colour) and +164; +0x3DC = 0x08AA2F24. */
SFA_FUNC(089AFDB0, fighter_table_copy_25) {
    gaddr fighter = ARG(0);
    table_copy(c, fighter, 0x08AA3ADCu, 0x25, 0x08AA3B78u);
    if (S8(fighter + 373) == 0 && S16(BATTLE + B_LAYOUT) == 0 && (*H(fighter + F_OWN_BUTTONS) & 0xC0) == 0xC0) {
        *W(fighter + 0x3D8) = 0x08AA2F88u;
        for (uint32_t k = 0; k < 2; k++) {
            ARG(0) = 0x15; ARG(1) = 0; f_08822F54(c);
            gaddr helper = c->r[2];
            if (helper == 0) break;
            *B(helper + 78) = (uint8_t)k;
            *W(helper + 88) = fighter;
            *W(fighter + (k ? 44 : 40)) = helper;
            *H(helper + 86) = (uint16_t)(int32_t)S8(fighter + F_ID);
            *W(helper + 164) = *W(fighter + 164);
        }
    }
    *W(fighter + 0x3DC) = 0x08AA2F24u;
}

/* (fighter, shade): unless it already has this shade, the row shade + 5 x colour - 24 of its shades
   into its slot. */
SFA_FUNC(0886F8A0, palette_by_n_colour) {
    gaddr fighter = ARG(0);
    int32_t shade = (int8_t)ARG(1);
    gaddr shades = *W(*W(fighter + F_DATA) + 132);
    if (S8(fighter + F_SHADE) == shade) { ARG(1) = shades; return; }
    uint32_t row = (uint32_t)(shade + S8(fighter + F_COLOUR) * 5 - 24) & 0xFFFF;
    palette_set(c, shades + (row << 5), *B(fighter + F_SLOT));
}

void f_0894D0E4(Cpu *c); void f_0894CC44(Cpu *c);

/* (fighter): 0x0894D0E4, its picture table's words 5 - 38 from 0x08A78F98, +164 = 1, its character set
   again (0x0894CC44) and a helper of list 0x11 for it linked both ways; its own +88 cleared. */
SFA_FUNC(089486C4, fighter_table_copy_11) {
    gaddr fighter = ARG(0);
    *B(fighter + 171) = 0;
    *B(fighter + 12) = 0xFF;
    CALL1(f_0894D0E4, fighter);
    gaddr to = *W(fighter + F_PICTURES) + 0x14;
    for (uint32_t n = 0; n < 0x27 - 5; n++) *W(to + 4 * n) = *W(0x08A78F98u + 4 * n);
    *W(fighter + 164) = 1;
    CALL2(f_0894CC44, fighter, *B(fighter + F_CHARACTER));
    ARG(0) = 0x11; ARG(1) = *B(fighter + F_CHARACTER); f_08822F54(c);
    gaddr helper = c->r[2];
    if (helper != 0) { *W(helper + 88) = fighter; *W(fighter + F_HELPER) = helper; }
    *W(fighter + 88) = 0;
}

/* ---- one colour into a palette ------------------------------------------------------------------- */

/* (fighter, slot, colour): a palette of colour 0 clear and fifteen of `colour`, built on the stack, into
   the fighter's palette slot plus `slot` (0x0880AEA8, list 0, one line). */
SFA_FUNC(08870140, palette_one_colour) {
    gaddr fighter = ARG(0);
    uint32_t slot = ARG(1) & 0xFF, colour = ARG(2) & 0xFFFF;
    c->r[29] -= 0x50;
    gaddr colours = c->r[29] + 0x20;
    *H(colours) = 0;
    for (int i = 1; i < 16; i++) *H(colours + 2 * i) = (uint16_t)colour;
    c->r[9] = 0;
    ARG(0) = 0; ARG(1) = colours; ARG(2) = 0; ARG(3) = *B(fighter + F_SLOT) + slot; c->r[8] = 1;
    f_0880AEA8(c);
    c->r[29] += 0x50;
}

/* ---- a fighter's palette by its colour mode ------------------------------------------------------ */

#define F_COLOUR_MODE  593           /* s8: 0 - 5 */

static void colour_line(Cpu *c, gaddr from, uint32_t line) {
    ARG(0) = 0; ARG(1) = from; ARG(2) = 0; ARG(3) = line; c->r[8] = 1; f_0880AEA8(c);
}

/* (fighter, colour): from its pictures' palette bank (+416's +128), row colour + 12 (32 bytes a row),
   by its colour mode into its slot: 0 the row; 1 the row 7 on; 2 / 3 the row, and 13 rows on into the
   next slot; 4 the row into both; 5 the row, and 24 rows on into the next slot. */
SFA_FUNC(0886F238, fighter_colour_mode_palette) {
    gaddr fighter = ARG(0);
    int32_t row = (int8_t)((int8_t)ARG(1) + 0xC);
    uint32_t mode = (uint32_t)S8(fighter + F_COLOUR_MODE);
    if (mode >= 6) return;
    gaddr colours = *W(*W(fighter + F_DATA) + 128) + ((uint32_t)row << 5);
    switch (mode) {
    case 0: colour_line(c, colours, *B(fighter + F_SLOT)); break;
    case 1: colour_line(c, colours + 0xE0, *B(fighter + F_SLOT)); break;
    case 2: case 3:
        colour_line(c, colours, *B(fighter + F_SLOT));
        colour_line(c, colours + 0x1A0, *B(fighter + F_SLOT) + 1u);
        break;
    case 4:
        colour_line(c, colours, *B(fighter + F_SLOT));
        colour_line(c, colours, *B(fighter + F_SLOT) + 1u);
        break;
    case 5:
        colour_line(c, colours, *B(fighter + F_SLOT));
        colour_line(c, colours + 0x300, *B(fighter + F_SLOT) + 1u);
        break;
    }
}

/* ---- a fighter's palette by its shade ------------------------------------------------------------ */

/* (fighter, shade): unless it has that shade already, its colour's palette from its data's +132 into
   its slot. */
SFA_FUNC(0886F904, palette_by_657) {
    gaddr fighter = ARG(0);
    int8_t shade = (int8_t)ARG(1);
    uint32_t palettes = *W(*W(fighter + F_DATA) + 132);
    ARG(1) = palettes;
    if (S8(fighter + F_SHADE) == shade) return;
    ARG(0) = 0; ARG(1) = palettes + ((uint32_t)(int32_t)S8(fighter + F_COLOUR) << 5); ARG(2) = 0;
    ARG(3) = *B(fighter + F_SLOT); c->r[8] = 1;
    f_0880AEA8(c);
}

/* ---- three fighters' colours made to differ ---- */

void f_088A1ED8(Cpu *c);   /* (a, b): b's colour picked again when it is a's */

/* Same character for colours: equal, or 0x15 and 0x25 either way. */
static int same_for_colours(int32_t x, int32_t y) {
    return x == y || (x == 0x15 && y == 0x25) || (x == 0x25 && y == 0x15);
}

static int colour_clash(gaddr x, gaddr y) {
    return same_for_colours(S8(x + F_CHARACTER), S8(y + F_CHARACTER)) && S8(x + F_COLOUR) == S8(y + F_COLOUR);
}

/* (a, b, d): the three fighters' colours picked again (a / b, b / d, a / d) while two of the same
   character share a colour, at most 15 more times. */
SFA_FUNC(088A1BA4, colours_differ) {
    gaddr a = ARG(0), b = ARG(1), d = ARG(2);
    for (int tries = 0; ; tries++) {
        ARG(0) = a; ARG(1) = b; f_088A1ED8(c);
        ARG(0) = b; ARG(1) = d; f_088A1ED8(c);
        ARG(0) = a; ARG(1) = d; f_088A1ED8(c);
        if (tries >= 15) break;
        if (!colour_clash(a, b) && !colour_clash(b, d) && !colour_clash(a, d)) break;
    }
}

/* ---- the VS screen's fighters' colours ---- */

void f_0880AEA8(Cpu *c);   /* (set, colours, 0, slot, count): palettes loaded */

/* One fighter's colours into palette slot `slot` of set 0, from its side's palette list at its colour:
   8 palettes of 256 bytes for character 0x29, else 5 of 160. */
static void fighter_colours_into(Cpu *c, gaddr f, uint32_t slot) {
    gaddr base = *W(list_palettes_at((uint32_t)(int32_t)S8(f + F_ID)));
    uint32_t colour = (uint32_t)(int32_t)S8(f + F_COLOUR);
    int big = S8(f + F_CHARACTER) == 0x29;
    ARG(0) = 0; ARG(1) = base + (big ? colour << 8 : colour * 160u); ARG(2) = 0; ARG(3) = slot; c->r[8] = big ? 8 : 5;
    f_0880AEA8(c);
}

/* (fighter, fighter, partner or 0): the VS screen's fighters' colours into slots 0, 0x40 and (with a
   partner) 0x48. */
SFA_FUNC(0881304C, vs_fighter_colours) {
    gaddr f1 = ARG(0), f2 = ARG(1), f3 = ARG(2);
    fighter_colours_into(c, f1, 0);
    fighter_colours_into(c, f2, 0x40);
    if (f3 != 0) fighter_colours_into(c, f3, 0x48);
}

/* ---- a team's colours kept apart, a fighter's effect and side palettes ---- */

void f_08824164(Cpu *c);   /* (a, b): b's colour picked again when it is a's */

/* (a, b, d, flag): no two of a team's fighters in the same colour: with flag 1 b and d against a (b
   twice), else a against b and d, then b against d and a against d again. */
SFA_FUNC(08824200, team_colours) {
    gaddr a = ARG(0), b = ARG(1), d = ARG(2);
    c->r[8] = 1;
    if (ARG(3) == 1) {
        ARG(0) = b; ARG(1) = a; f_08824164(c);
        ARG(0) = d; ARG(1) = a; f_08824164(c);
        ARG(0) = b; ARG(1) = a; f_08824164(c);
    } else {
        ARG(0) = a; ARG(1) = b; f_08824164(c);
        ARG(0) = a; ARG(1) = d; f_08824164(c);
        ARG(0) = b; ARG(1) = d; f_08824164(c);
        ARG(0) = a; ARG(1) = d; f_08824164(c);
    }
}

/* (fighter, n): unless its shade is already n, two palettes of its table's effect row (5 x colour + 3)
   into its slot + 3 on, and its colour's palette from its side's list into its slot. */
SFA_FUNC(0886F5D8, palettes_effect_and_side) {
    gaddr f = ARG(0);
    int8_t n = (int8_t)ARG(1);
    if (S8(f + F_SHADE) == n) return;
    uint32_t effects = *W(*W(f + F_DATA) + 132);
    uint32_t row = ((uint32_t)(int32_t)S8(f + F_COLOUR) * 5 + 3) & 0xFFFF;
    ARG(0) = 0; ARG(1) = effects + (row << 5); ARG(2) = 0; ARG(3) = *B(f + F_SLOT) + 3u; c->r[8] = 2; f_0880AEA8(c);
    uint32_t colour = (uint32_t)(int32_t)S8(f + F_COLOUR);
    ARG(0) = 0; ARG(1) = *W(list_palettes_at((uint32_t)(int32_t)S8(f + F_ID))) + (colour << 7) + (colour << 5);
    ARG(2) = 0; ARG(3) = *B(f + F_SLOT); c->r[8] = 1; f_0880AEA8(c);
}

/* ---- a fighter's palette by its kind ---- */

/* One palette (32 bytes) into a slot. */
static void palette_into(Cpu *c, gaddr from, uint32_t slot) {
    ARG(0) = 0; ARG(1) = from; ARG(2) = 0; ARG(3) = slot; c->r[8] = 1; f_0880AEA8(c);
}

/* (fighter, n): the fighter's palette n (1 up, 64 bytes each from its data's +128) by its palette kind
   (+593, 0 - 5): the first 32 bytes or (GAME +59 bit 0) the second into its slot (+13), and for kinds
   2 - 5 one more into the next slot. Kind 1's one and the others' second come from 0x300 further,
   except kind 4, whose two are the same. */
SFA_FUNC(088702C8, fighter_palette_by_kind) {
    gaddr f = ARG(0);
    int32_t n = (int8_t)ARG(1);
    int32_t k = (int8_t)((n - 1) << 1);
    gaddr p = *W(*W(f + 416) + 128) + ((uint32_t)k << 5) + ((S8(GAME + 59) & 1) ? 0x20 : 0);
    uint32_t kind = (uint32_t)(int32_t)S8(f + 593);
    switch (kind) {
    case 0: palette_into(c, p, *B(f + 13)); break;
    case 1: palette_into(c, p + 0x300, *B(f + 13)); break;
    case 2: case 3: case 5:
        palette_into(c, p, *B(f + 13));
        palette_into(c, p + 0x300, *B(f + 13) + 1u);
        break;
    case 4:
        palette_into(c, p, *B(f + 13));
        palette_into(c, p, *B(f + 13) + 1u);
        break;
    default: break;
    }
}

/* ---- a mirror match's colour, and the colour by side ---- */

void f_08830334(Cpu *c);   /* (character): the one it counts as */

/* (fighter, other): when the two are the same character (as 0x08830334 counts them, 0x15 and 0x25 one)
   in the same colour, the other's colour moves on (0 - 5). */
SFA_FUNC(08824164, mirror_match_colour) {
    gaddr f = ARG(0), g = ARG(1);
    ARG(0) = (uint32_t)(int32_t)S8(f + 338); f_08830334(c);
    uint32_t a = c->r[2] & 0xFF;
    ARG(0) = (uint32_t)(int32_t)S8(g + 338); f_08830334(c);
    uint32_t b = c->r[2] & 0xFF;
    if (a != b && !(a == 0x15 && b == 0x25) && !(a == 0x25 && b == 0x15)) return;
    int8_t theirs = S8(g + 376);
    if (S8(f + 376) != theirs) return;
    *B(g + 376) = (uint8_t)(theirs + 1);
    if (S8(g + 376) >= 6) *B(g + 376) = 0;
}

/* (fighter, n): unless +657 is n, its colour of its side's palettes (list = side) into its slot (+13):
   three palettes, 256 bytes a colour for Ingrid (0x29), else 160. */
SFA_FUNC(0886EE28, palette_by_side) {
    gaddr f = ARG(0);
    if (S8(f + 657) == (int8_t)ARG(1)) return;
    gaddr t = *W(list_palettes_at((uint32_t)(int32_t)S8(f + 337)));
    uint32_t colour = (uint32_t)(int32_t)S8(f + 376);
    ARG(0) = 0; ARG(1) = t + (S8(f + 338) == 0x29 ? colour << 8 : colour * 160); ARG(2) = 0; ARG(3) = *B(f + 13); c->r[8] = 3;
    f_0880AEA8(c);
}
