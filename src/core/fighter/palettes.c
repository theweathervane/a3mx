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


void f_08821368(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08864740(Cpu *c);
void f_0886A530(Cpu *c);
void f_088D2E04(Cpu *c);
void f_088D3A64(Cpu *c);

static void tail_3a64_1c(Cpu *c, uint32_t back) {
    ARG(0) = c->r[16]; ARG(1) = 0x1C;
    c->r[31] = back; f_088D3A64(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* Ends of routines with the object in s0 (0x20 frame): 0x088D3A64 (it, a), then, when the low bits
   (mask) of 0x08821368's answer are all clear, 0x088D2E04 (it, b). */
static void tail_3a64_maybe_2e04(Cpu *c, uint32_t a, uint32_t mask, uint32_t b, uint32_t back) {
    ARG(0) = c->r[16]; ARG(1) = a;
    c->r[31] = back; f_088D3A64(c);
    c->r[31] = back + 8; f_08821368(c);
    ARG(0) = c->r[2] & mask;
    int skip = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!skip) { ARG(1) = b; c->r[31] = back + 28; f_088D2E04(c); }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089B7884, tail_3a64_1c_a) { tail_3a64_1c(c, 0x089B7890u); }

SFA_FUNC(089BE10C, tail_3a64_1c_b) { tail_3a64_1c(c, 0x089BE118u); }

/* The end of a routine with s0, s1 kept (0x20 frame): 0x088D3A64 (s0, 0x20), then s0's +7 = 3. */
SFA_FUNC(089CA38C, tail_3a64_20_set_7) {
    ARG(1) = 0x20; ARG(0) = c->r[16];
    f_088D3A64(c);
    ARG(0) = 3;
    *B(c->r[16] + 7) = 3;
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): +7 = 2, +82 = -1, then 0x08861674 on (fighter, 0x1F) (0x20 frame). */
SFA_FUNC(088FCDD8, step_7_is_2_then_61674) {
    c->r[29] -= 0x20;
    ARG(1) = 2; ARG(2) = 0xFFFFFFFFu;
    *B(ARG(0) + 7) = 2;
    *H(ARG(0) + 82) = 0xFFFF;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x1F;
    f_08861674(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +7 one up unless its +77 is set; then 0x08861848 (0x20 frame). */
SFA_FUNC(088FCEE8, step_7_up_unless_77_then_61848) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
    }
    f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089CA820, tail_3a64_12_maybe_2e04) { tail_3a64_maybe_2e04(c, 0x12, 3, 0xA, 0x089CA82Cu); }

SFA_FUNC(089CA8E0, tail_3a64_15_maybe_2e04) { tail_3a64_maybe_2e04(c, 0x15, 3, 0x18, 0x089CA8ECu); }

SFA_FUNC(089CA9A8, tail_3a64_18_maybe_2e04) { tail_3a64_maybe_2e04(c, 0x18, 3, 0x8, 0x089CA9B4u); }

SFA_FUNC(089CAA68, tail_3a64_1b_maybe_2e04) { tail_3a64_maybe_2e04(c, 0x1B, 3, 0x18, 0x089CAA74u); }

/* The end of a routine with s0, s1 kept (0x20 frame): s0's +828 = 2, 0x088616EC (s0, 0x1C), then
   its +262 takes s1. */
SFA_FUNC(089CAC38, tail_828_then_616ec_262) {
    ARG(0) = 2;
    *W(c->r[16] + 828) = 2;
    ARG(0) = c->r[16]; ARG(1) = 0x1C;
    f_088616EC(c);
    *B(c->r[16] + 262) = (uint8_t)c->r[17];
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x08864740 when landed (+75 below zero), then 0x0886A530 and 0x08861848 (0x20 frame,
   s0 the fighter). */
SFA_FUNC(088FD0AC, maybe_4740_then_a530_61848) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) { ARG(0) = c->r[16]; f_08864740(c); }
    ARG(0) = c->r[16]; f_0886A530(c);
    ARG(0) = c->r[16]; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(0897A308, step_up_60_turn_then_6163c_c) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(2) = 0x3C;
    ARG(1) = (uint32_t)S8(ARG(0) + 697);
    *H(ARG(0) + 82) = 0x3C;
    *B(ARG(0) + 11) = (uint8_t)ARG(1);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0;
    f_0886163C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +7 one up, +11 takes +697, +591 = -1, then 0x0886163C (fighter, 0x23) (0x20 frame). */
SFA_FUNC(0897A42C, step_up_turn_591_then_6163c) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 7) = (uint8_t)(*B(ARG(0) + 7) + 1u);
    ARG(1) = 0xFFFFFFFFu;
    *B(ARG(0) + 11) = (uint8_t)ARG(2);
    *B(ARG(0) + 591) = 0xFF;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x23;
    f_0886163C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_0880AEA8(Cpu *c);
void f_08821368(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_08864740(Cpu *c);
void f_0886A530(Cpu *c);

/* (fighter): its +692 becomes the signed byte the low four bits of 0x08821368's answer pick in
   `table` (0x10 frame, s0 at +0). Several tables. */
static void fighter_692_from_s8(Cpu *c, gaddr table, uint32_t back) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = back; f_08821368(c);
    c->r[5] = table;
    ARG(0) = (uint32_t)S8((c->r[2] & 0xF) + table);
    *B(c->r[16] + 692) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29]); c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

/* (fighter): its +7 one up, +83 = 60, +11 takes +697, then 0x0886163C (fighter, 0) (0x20 frame;
   a2 left holding the +697). Two copies. */
static void step_up_83_turn_then_6163c(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1u;
    c->r[6] = ARG(0) + 0x52;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x3C;
    c->r[6] += 1;
    *B(c->r[6]) = 0x3C;
    c->r[6] = (uint32_t)S8(ARG(0) + 697);
    ARG(1) = 0;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 11) = (uint8_t)c->r[6];
    c->r[31] = back; f_0886163C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +692 becomes the byte the low four bits of 0x08821368's answer pick at 0x08A8FF3C
   (0x10 frame, s0 at +0). */
SFA_FUNC(089720F0, fighter_692_from_ff3c) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[31];
    c->r[16] = ARG(0);
    f_08821368(c);
    c->r[5] = 0x08A8FF3Cu;
    ARG(0) = *B((c->r[2] & 0xF) + 0x08A8FF3Cu);
    *B(c->r[16] + 692) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29]); c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

/* (fighter): its +692 becomes the byte the low four bits of 0x08821368's answer pick at 0x08A92438
   (0x10 frame, s0 at +0). */
SFA_FUNC(0897A298, fighter_692_from_2438) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[31];
    c->r[16] = ARG(0);
    f_08821368(c);
    c->r[5] = 0x08A92438u;
    ARG(0) = *B((c->r[2] & 0xF) + 0x08A92438u);
    *B(c->r[16] + 692) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29]); c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

SFA_FUNC(0899DC1C, fighter_692_from_be54) { fighter_692_from_s8(c, 0x08A9BE54u, 0x0899DC30u); }

/* (fighter, n): unless its +657 is n already, 0x0880AEA8 (0, the word at +132 of its +416 record,
   0, its +13, 1) (0x30 frame, the return address at +32). */
SFA_FUNC(08870100, aea8_unless_657) {
    c->r[29] -= 0x30;
    ARG(2) = *W(ARG(0) + 416);
    ARG(3) = (uint32_t)(int32_t)(int8_t)ARG(1);
    c->r[8] = (uint32_t)S8(ARG(0) + 657);
    *W(c->r[29] + 32) = c->r[31];
    ARG(1) = *W(ARG(2) + 132);
    if (c->r[8] != ARG(3)) {
        ARG(3) = *B(ARG(0) + 13);
        ARG(0) = 0; ARG(2) = 0; c->r[8] = 1;
        f_0880AEA8(c);
    }
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

SFA_FUNC(0896AAFC, step_up_83_turn_then_6163c_b) { step_up_83_turn_then_6163c(c, 0x0896AB30u); }

/* (fighter): its +692 becomes the word (cut to a byte) the low four bits of 0x08821368's answer pick
   at 0x08A8DC48 (0x10 frame, s0 at +0). */
SFA_FUNC(0896AA88, fighter_692_from_dc48) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[31];
    c->r[16] = ARG(0);
    f_08821368(c);
    c->r[5] = 0x08A8DC48u;
    ARG(0) = *W(((c->r[2] & 0xF) << 2) + 0x08A8DC48u);
    *B(c->r[16] + 692) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29]); c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

/* (fighter): when bit 7 of its +74 is set, its +7 goes one up and +74 becomes 1; then 0x08861848
   (0x20 frame). */
SFA_FUNC(0897A8B4, step_up_on_74) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 74) & 0x80u;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        ARG(2) = 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        *B(ARG(0) + 74) = 1;
    }
    f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): landed (+75 below zero), 0x0886A530 and 0x08864740; otherwise 0x08861848 (0x20 frame,
   s0). */
SFA_FUNC(0899ADDC, landed_a530_4740_or_go) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        f_0886A530(c);
        ARG(0) = c->r[16]; f_08864740(c);
    } else {
        f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_0880AEA8(Cpu *c);
void f_08821330(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861674(Cpu *c);
void f_08861848(Cpu *c);

static void frame_out(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }
static void frame_s0_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter, side): unless its +657 is that side, 0x0880AEA8 (0, its record's +132, 0, +13 + 1, 1) (0x30 frame). */
static void aea8_unless_side(Cpu *c, uint32_t back) {
    c->r[29] -= 0x30;
    c->r[6] = *W(ARG(0) + 416);
    c->r[8] = (uint32_t)S8(ARG(0) + 657);
    c->r[7] = (uint32_t)((int32_t)(ARG(1) << 24) >> 24);
    *W(c->r[29] + 32) = c->r[31];
    c->r[5] = *W(c->r[6] + 132);
    if (c->r[8] != c->r[7]) {
        c->r[7] = *B(ARG(0) + 13) + 1u;
        ARG(0) = 0; c->r[6] = 0; c->r[8] = 1;
        c->r[31] = back; f_0880AEA8(c);
    }
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (fighter): when bit 7 of its byte +o is set, +7 one up and 0x0886163C (fighter, k); else 0x08861848
 * (0x20 frame). */
static void up_by_bit7(Cpu *c, int o, int s8, uint32_t k, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = s8 ? (uint32_t)S8(ARG(0) + o) : *B(ARG(0) + o);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 0x80;
    if (c->r[5] == 0) { c->r[31] = b2; f_08861848(c); frame_out(c); return; }
    c->r[6] = *B(ARG(0) + 7) + 1u;
    c->r[5] = k;
    *B(ARG(0) + 7) = (uint8_t)c->r[6];
    c->r[31] = b1; f_0886163C(c);
    frame_out(c);
}

/* (fighter, side): unless its +657 is that side, 0x0880AEA8 (0, its record's +136 + n, 0, +13 + 1, 1) (0x30 frame). */
static void aea8_136_unless_side(Cpu *c, uint32_t n, uint32_t back) {
    c->r[29] -= 0x30;
    c->r[6] = *W(ARG(0) + 416);
    c->r[8] = (uint32_t)S8(ARG(0) + 657);
    c->r[7] = (uint32_t)((int32_t)(ARG(1) << 24) >> 24);
    *W(c->r[29] + 32) = c->r[31];
    c->r[5] = *W(c->r[6] + 136);
    if (c->r[8] != c->r[7]) {
        c->r[7] = *B(ARG(0) + 13) + 1u;
        c->r[5] += n;
        ARG(0) = 0; c->r[6] = 0; c->r[8] = 1;
        c->r[31] = back; f_0880AEA8(c);
    }
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (fighter): its count at +82, if running, one down; when it runs out, its bit (1 << +337) set in the
 * round's byte at 0x092E1233. Two more copies of 0x08932ED4. */
static void count_82_mark(Cpu *c) {
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    int idle = c->r[5] == 0;
    c->r[5] -= 1;
    if (idle) return;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    if (c->r[5] != 0) return;
    ARG(0) = (uint32_t)S8(ARG(0) + 337);
    c->r[5] = 1;
    ARG(0) = 1u << (ARG(0) & 31);
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(0x092E1228u + 11);
    ARG(0) |= c->r[6];
    *B(0x092E1228u + 11) = (uint8_t)ARG(0);
}

SFA_FUNC(0886F734, aea8_unless_side_a) { aea8_unless_side(c, 0x0886F76Cu); }

SFA_FUNC(0886F9F8, aea8_unless_side_b) { aea8_unless_side(c, 0x0886FA30u); }

SFA_FUNC(0897A8F4, up_by_75_high_26) { up_by_bit7(c, 75, 1, 0x26, 0x0897A920u, 0x0897A934u); }

SFA_FUNC(0886FE80, aea8_136_140) { aea8_136_unless_side(c, 0x140, 0x0886FEBCu); }

SFA_FUNC(0886FF80, aea8_136_160) { aea8_136_unless_side(c, 0x160, 0x0886FFBCu); }

/* (obj): x (+18) set from what 0x08821330 answers: its x + 0x1C0 when facing (+11), else - 0x40;
 * then 0x08861848 (0x20 frame). */
SFA_FUNC(0897A5EC, x_from_1330) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08821330(c);
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = (uint32_t)S16(c->r[2] + 18);
    ARG(0) += c->r[5] != 0 ? 0x1C0 : 0xFFFFFFC0u;
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = c->r[16];
    f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): when bit 7 of its +75 is set, +10 cleared, +7 one up and 0x08861674 (fighter, 0x1F);
 * else 0x08861848 (0x20 frame). */
SFA_FUNC(0897A7C8, up_1f_by_75_high) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) &= 0x80;
    if (ARG(1) == 0) { f_08861848(c); frame_out(c); return; }
    ARG(1) = *B(ARG(0) + 7);
    *B(ARG(0) + 10) = 0;
    ARG(1) += 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = 0x1F;
    f_08861674(c);
    frame_out(c);
}

SFA_FUNC(0898947C, count_82_mark_c) { count_82_mark(c); }

/* (fighter): step 5, thrown (speeds 0x40000, 0x30000, 0, -0x4000), +73 = 1, then 0x08861674 (fighter, 0x21) (0x20 frame). */
SFA_FUNC(0899AB40, step_5_thrown_21) {
    c->r[29] -= 0x20;
    ARG(1) = 5;
    *B(ARG(0) + 7) = 5;
    *W(ARG(0) + 96) = 0x40000;
    *W(ARG(0) + 104) = 0;
    ARG(2) = 0xFFFFC000u;
    *W(ARG(0) + 100) = 0x30000;
    ARG(1) = 1;
    *W(ARG(0) + 108) = 0xFFFFC000u;
    *B(ARG(0) + 73) = 1;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x21;
    f_08861674(c);
    frame_out(c);
}



void f_0880AEA8(Cpu *c);
void f_08821368(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_088D2E04(Cpu *c);
void f_088D3A64(Cpu *c);
void f_0899CF0C(Cpu *c);

static void frame_s0_out_tails444(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (player): of the four fighters listed at 0x08A17F88, the first whose player (+337) it is; else 0. */
SFA_FUNC(089CA224, fighter_of_player) {
    ARG(2) = ARG(0) & 0xFF;
    ARG(0) = 0x08A17F88u;
    ARG(1) = 0;
    ARG(3) = 0;
    for (;;) {
        c->r[2] = *W(ARG(3) + ARG(0));
        ARG(3) = (uint32_t)S8(c->r[2] + 337);
        int found = ARG(3) == ARG(2);
        ARG(1) += 1;
        if (found) return;
        ARG(1) &= 0xFF;
        ARG(3) = (int32_t)ARG(1) < 4;
        int more = ARG(3) != 0;
        ARG(3) = ARG(1) << 2;
        if (!more) break;
    }
    c->r[2] = 0;
}

/* The end of a routine with the fighter in s0 (s0, s1 kept, 0x20 frame): 0x088D3A64 (s0, 10 when its
 * +508 is below 56, else 11), then 0x088D2E04 (s0, 9) on an even 0x08821368. */
SFA_FUNC(089CA74C, tail_3a64_by_508_56) {
    c->r[5] = (int32_t)S16(c->r[16] + 508) < 56;
    ARG(0) = c->r[5] != 0 ? 0xA : 0xB;
    c->r[5] = ARG(0);
    ARG(0) = c->r[16];
    f_088D3A64(c);
    f_08821368(c);
    ARG(0) = c->r[2] & 1;
    int odd = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!odd) { c->r[5] = 9; f_088D2E04(c); }
    tail_s0_s1(c);
}

/* (fighter, side): unless its +657 is that side, 0x0880AEA8 (0, its record's +132 + 32 x +376, 0, +13, 1) (0x30 frame). */
SFA_FUNC(0886F58C, aea8_by_376_unless_side) {
    c->r[29] -= 0x30;
    ARG(2) = *W(ARG(0) + 416);
    c->r[8] = (uint32_t)S8(ARG(0) + 657);
    ARG(3) = (uint32_t)((int32_t)(ARG(1) << 24) >> 24);
    *W(c->r[29] + 32) = c->r[31];
    ARG(1) = *W(ARG(2) + 132);
    if (c->r[8] != ARG(3)) {
        ARG(2) = (uint32_t)S8(ARG(0) + 376);
        ARG(3) = *B(ARG(0) + 13);
        ARG(0) = ARG(2) << 5;
        ARG(1) += ARG(0);
        ARG(0) = 0; ARG(2) = 0; c->r[8] = 1;
        f_0880AEA8(c);
    }
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (fighter): 0x08861848, then when +77 is set, +7 one up, +77 cleared and turned round (+11) (0x20 frame). */
SFA_FUNC(0897A464, f61848_if_77_up_turn) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[5] ^ 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
    }
    frame_s0_out_tails444(c);
}

/* (fighter): when +75 is below zero 0x0886469C; else 0x0899CF0C unless its +77 is set, then
 * 0x08861848 (0x20 frame). */
SFA_FUNC(0899AD08, cf0c_or_469c_by_75) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = c->r[16]; f_0886469C(c);
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; f_0899CF0C(c); }
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out_tails444(c);
}

/* The end of a routine with the fighter in s0 (s0, s1 kept, 0x20 frame): 0x088D3A64 (s0, 6 when its
 * +508 is below 48, else 7), +310 = s1, then 0x088D2E04 (s0, 0x18) when 0x08821368's low two bits are clear. */
SFA_FUNC(089CA5B8, tail_3a64_by_508_48) {
    c->r[5] = (int32_t)S16(c->r[16] + 508) < 48;
    ARG(0) = c->r[5] != 0 ? 6 : 7;
    c->r[5] = ARG(0);
    ARG(0) = c->r[16];
    f_088D3A64(c);
    *B(c->r[16] + 310) = (uint8_t)c->r[17];
    f_08821368(c);
    ARG(0) = c->r[2] & 3;
    int set = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!set) { c->r[5] = 0x18; f_088D2E04(c); }
    tail_s0_s1(c);
}



void f_0880AEA8(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861674(Cpu *c);
void f_08861848(Cpu *c);

static void frame_out_tails445(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter): when the round's +36 and +28 are both clear, +7 one up and 0x0886163C (fighter, k);
 * else 0x08861848 (0x20 frame). */
static void up_k_if_round_quiet(Cpu *c, uint32_t k, uint32_t b_up, uint32_t b_else) {
    c->r[29] -= 0x20;
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(0x092E1228u + 36);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == 0) {
        c->r[5] = (uint32_t)S8(0x092E1228u + 28);
        if (c->r[5] == 0) {
            c->r[6] = *B(ARG(0) + 7) + 1u;
            c->r[5] = k;
            *B(ARG(0) + 7) = (uint8_t)c->r[6];
            c->r[31] = b_up; f_0886163C(c);
            frame_out_tails445(c);
            return;
        }
    }
    c->r[31] = b_else; f_08861848(c);
    frame_out_tails445(c);
}

SFA_FUNC(0896AC4C, up_26_if_round_quiet) { up_k_if_round_quiet(c, 0x26, 0x0896AC88u, 0x0896AC9Cu); }

SFA_FUNC(0897A340, up_26_if_round_quiet_b) { up_k_if_round_quiet(c, 0x26, 0x0897A37Cu, 0x0897A390u); }

/* (fighter): step 2, thrown (speeds 0x60000, 0x20000, -0x1000, -0x9C00), +73 = 1, then 0x08861674
 * (fighter, 0xB) (0x20 frame). */
SFA_FUNC(0899ABF8, step_2_thrown_b) {
    c->r[29] -= 0x20;
    ARG(1) = 2;
    *B(ARG(0) + 7) = 2;
    ARG(2) = 0xFFFFF000u;
    *W(ARG(0) + 96) = 0x60000;
    *W(ARG(0) + 104) = 0xFFFFF000u;
    *W(ARG(0) + 100) = 0x20000;
    ARG(1) = 0xFFFF6400u;
    ARG(2) = 1;
    *W(ARG(0) + 108) = 0xFFFF6400u;
    *B(ARG(0) + 73) = 1;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0xB;
    f_08861674(c);
    frame_out_tails445(c);
}

/* (fighter, side): unless its +657 is that side, 0x0880AEA8 (0, its record's +132 + 32 x +376 + 0xC0,
 * 0, +13 + 2, 1) (0x30 frame). */
SFA_FUNC(0886F950, aea8_by_376_c0) {
    c->r[29] -= 0x30;
    ARG(2) = *W(ARG(0) + 416);
    c->r[8] = (uint32_t)S8(ARG(0) + 657);
    ARG(3) = (uint32_t)((int32_t)(ARG(1) << 24) >> 24);
    *W(c->r[29] + 32) = c->r[31];
    ARG(1) = *W(ARG(2) + 132);
    if (c->r[8] != ARG(3)) {
        ARG(2) = (uint32_t)S8(ARG(0) + 376);
        ARG(3) = *B(ARG(0) + 13);
        ARG(0) = ARG(2) << 5;
        ARG(1) += ARG(0) + 0xC0;
        ARG(3) += 2;
        ARG(0) = 0; ARG(2) = 0; c->r[8] = 1;
        f_0880AEA8(c);
    }
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}



void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0887C614(Cpu *c);
void f_088FF65C(Cpu *c);

static void frame_out_tails446(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails446(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): step 4, pushed by bit 1 of +290 (+96 0x30000 / +104 -0x1800, or -0x30000 / 0x1000), then
 * 0x08861674 (fighter, 0x20) (0x20 frame). */
SFA_FUNC(0899AB88, step_4_push_by_290) {
    c->r[29] -= 0x20;
    ARG(1) = 4;
    ARG(2) = *H(ARG(0) + 290);
    *B(ARG(0) + 7) = 4;
    ARG(1) = ARG(2) & 2;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) { ARG(1) = 0xFFFD0000u; ARG(2) = 0x1000; }
    else { ARG(1) = 0x30000; ARG(2) = 0xFFFFE800u; }
    *W(ARG(0) + 96) = ARG(1);
    *W(ARG(0) + 104) = ARG(2);
    ARG(1) = 0x20;
    f_08861674(c);
    frame_out_tails446(c);
}

/* (fighter): 0x0886469C when bit 7 of its +75 is set; else, unless its +77 is set, x (+16) by +96 and
 * +96 sped by +104, then 0x08861848 (0x20 frame). */
SFA_FUNC(088FCF1C, by_75_469c_or_slide) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) { f_0886469C(c); frame_out_tails446(c); return; }
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    if (ARG(1) == 0) {
        ARG(1) = *W(ARG(0) + 16);
        ARG(2) = *W(ARG(0) + 96);
        ARG(3) = *W(ARG(0) + 104);
        ARG(1) += ARG(2);
        *W(ARG(0) + 16) = ARG(1);
        ARG(1) = ARG(2) + ARG(3);
        *W(ARG(0) + 96) = ARG(1);
    }
    f_08861848(c);
    frame_out_tails446(c);
}

/* (fighter): when 0x088FF65C answers zero or more, +7 one up, +73 cleared, y (+22) its floor (+132),
 * 0x0887C614 and 0x088616EC (fighter, 0x31); else 0x08861848 (0x20 frame). */
SFA_FUNC(088FD048, f65c_land_16ec_31) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088FF65C(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = c->r[16]; f_08861848(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        ARG(0) = c->r[16]; f_0887C614(c);
        ARG(0) = c->r[16]; c->r[5] = 0x31; f_088616EC(c);
    }
    frame_s0_out_tails446(c);
}

/* (fighter): on its first time (+6 clear) +6 = 0xFF and +692 = 7 when the round's +13 is set; then
 * the handler the table at 0x08A8DC28 holds for its +692, called (0x20 frame). */
SFA_FUNC(0896AA2C, first_692_7_by_round_13) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 6);
    *W(c->r[29] + 16) = c->r[31];
    int again = ARG(1) != 0;
    ARG(1) = 0xFF;
    if (!again) {
        *B(ARG(0) + 6) = 0xFF;
        ARG(1) = (uint32_t)S8(0x092E1228u + 13);
        int set = ARG(1) != 0;
        ARG(1) = 7;
        if (set) *B(ARG(0) + 692) = 7;
    }
    ARG(1) = (uint32_t)S8(ARG(0) + 692);
    ARG(2) = 0x08A8DC28u;
    ARG(1) = *W((ARG(1) << 2) + ARG(2));
    rt_call_indirect(c, ARG(1));
    frame_out_tails446(c);
}



void f_0880AEA8(Cpu *c);
void f_08861674(Cpu *c);
void f_08870140(Cpu *c);

static void frame_out_tails447(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void tail_s0_s1_tails447(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter, k): unless its +657 is k (signed byte), 0x0880AEA8 (0, the entry for its +376 in the 160-byte
 * records at its +416's +o (136 or 132), 0, +13 + 1, 1) (0x30 frame). Three copies. */
static void aea8_unless_657_at(Cpu *c, int o, uint32_t back) {
    c->r[29] -= 0x30;
    c->r[6] = *W(ARG(0) + 416);
    c->r[5] <<= 24;
    c->r[8] = (uint32_t)S8(ARG(0) + 657);
    c->r[7] = (uint32_t)((int32_t)c->r[5] >> 24);
    *W(c->r[29] + 32) = c->r[31];
    c->r[5] = *W(c->r[6] + o);
    if (c->r[8] != c->r[7]) {
        c->r[6] = (uint32_t)S8(ARG(0) + 376);
        c->r[7] = *B(ARG(0) + 13);
        ARG(0) = c->r[6] << 2;
        ARG(0) = (c->r[6] + ARG(0)) & 0xFFFF;
        ARG(0) <<= 5;
        c->r[5] += ARG(0);
        c->r[7] += 1;
        ARG(0) = 0;
        c->r[6] = 0;
        c->r[8] = 1;
        c->r[31] = back; f_0880AEA8(c);
    }
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

SFA_FUNC(0886FE24, aea8_unless_657_fe24) { aea8_unless_657_at(c, 136, 0x0886FE74u); }

SFA_FUNC(0886FEC8, aea8_unless_657_b) { aea8_unless_657_at(c, 136, 0x0886FF18u); }

SFA_FUNC(0886FF24, aea8_unless_657_132) { aea8_unless_657_at(c, 132, 0x0886FF74u); }

/* (fighter, k): unless its +657 is k (signed byte), 0x08870140 (fighter, 0, 0x8000), and (fighter, 1,
 * 0x8000) too when its +593 is 2 or more (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0886F3C4, two_0140_unless_657) {
    c->r[29] -= 0x20;
    c->r[5] <<= 24;
    c->r[6] = (uint32_t)S8(ARG(0) + 657);
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> 24);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[6] != c->r[5]) {
        c->r[17] = 0x8000;
        ARG(0) = c->r[16];
        c->r[5] = 0;
        c->r[6] = 0x8000; f_08870140(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 593);
        ARG(0) = (int32_t)ARG(0) < 2;
        int low = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!low) { c->r[5] = 1; c->r[6] = c->r[17]; f_08870140(c); }
    }
    tail_s0_s1_tails447(c);
}

/* (fighter): step 3, pushed (+96 0x30000 / +104 -0x1800 facing right, the other way facing left, and
 * all turned round when bit 1 of +290 is clear), then 0x08861674 (fighter, 0x20) (0x20 frame). */
SFA_FUNC(088FCD78, step_3_push_by_11_290) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 11);
    ARG(1) = 3;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 7) = 3;
    if (ARG(2) != 0) { ARG(1) = 0xFFFFE800u; ARG(2) = 0x30000; }
    else { ARG(1) = 0x1800; ARG(2) = 0xFFFD0000u; }
    ARG(3) = *H(ARG(0) + 290) & 2;
    if (ARG(3) == 0) { ARG(2) = 0 - ARG(2); ARG(1) = 0 - ARG(1); }
    *W(ARG(0) + 96) = ARG(2);
    *W(ARG(0) + 104) = ARG(1);
    ARG(1) = 0x20; f_08861674(c);
    frame_out_tails447(c);
}



void f_08821368(Cpu *c);
void f_08861848(Cpu *c);
void f_088D2E04(Cpu *c);
void f_088D3A64(Cpu *c);
void f_0899CF6C(Cpu *c);

static void frame_out_tails448(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails448(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails448(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): the handler for its +692 from the table at 0x08A92400 (0x08A9241C when the round's +5 is
 * set), called (0x20 frame). */
SFA_FUNC(0897A230, step_692_by_round_5) {
    c->r[29] -= 0x20;
    ARG(2) = 0x092E0000u;
    ARG(1) = (uint32_t)S8(ARG(0) + 692);
    ARG(2) = 0x092E1228u;
    ARG(2) = (uint32_t)S8(ARG(2) + 5);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) <<= 2;
    if (ARG(2) != 0) { ARG(2) = 0x08A9241Cu; }
    else { ARG(2) = 0x08A92400u; }
    ARG(1) = *W(ARG(1) + ARG(2));
    rt_call_indirect(c, ARG(1));
    frame_out_tails448(c);
}

/* The end of a set-up with the fighter in s0 (s0, s1 kept, 0x20 frame): its partner (+600) is the
 * record at 0x092E47D0 (0x092E4C68 when bit 0 of its +337 is clear) when that one's +338 is 0x1F, else
 * none; none when its +337 is clear. */
SFA_FUNC(08993960, tail_partner_by_337) {
    ARG(0) = (uint32_t)S8(c->r[16] + 337);
    c->r[5] = ARG(0) & 1;
    if (ARG(0) == 0) { *W(c->r[16] + 600) = 0; tail_s0_s1_tails448(c); return; }
    ARG(0) = 0x1F;
    c->r[6] = c->r[5] == 0 ? 0x092E4C68u : 0x092E47D0u;
    c->r[5] = (uint32_t)S8(c->r[6] + 338);
    *W(c->r[16] + 600) = c->r[5] == 0x1F ? c->r[6] : 0;
    tail_s0_s1_tails448(c);
}

/* (fighter): 0x0899CF6C; when it answers below zero and y (+22) is not past its floor (+132), it lands
 * (y the floor, +7 one up, +20 and +73 cleared, +74 = 1) and 0x08861848 (0x20 frame). */
SFA_FUNC(0899AC64, cf6c_land_74_61848) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0899CF6C(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] == 0) {
            c->r[5] = *B(c->r[16] + 7);
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            ARG(0) = c->r[5] + 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *H(c->r[16] + 20) = 0;
            ARG(0) = 1;
            *B(c->r[16] + 73) = 0;
            *B(c->r[16] + 74) = 1;
            ARG(0) = c->r[16]; f_08861848(c);
        }
    }
    frame_s0_out_tails448(c);
}

/* The end of a routine with the fighter in s0 (0x20 frame): for a1 below 2, 0x088D3A64 (fighter,
 * 0x1C) and, on an even 0x08821368, 0x088D2E04 (fighter, 0xA); for a1 = 2, 0x088D3A64 (fighter, 0x1D)
 * and on an even 0x08821368 0x088D2E04 (fighter, 0x1B). */
SFA_FUNC(089CAA48, tail_3a64_random_2e04_by_a1) {
    ARG(0) = (int32_t)c->r[5] < 2;
    int low = ARG(0) != 0;
    ARG(0) = c->r[16];
    uint32_t k1, k2, b1, b2, b3;
    if (low) { k1 = 0x1C; k2 = 0xA; b1 = 0x089CAAA0u; b2 = 0x089CAAA8u; b3 = 0x089CAABCu; }
    else {
        ARG(0) = (int32_t)c->r[5] < 3;
        int two = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!two) { frame_s0_out_tails448(c); return; }
        k1 = 0x1D; k2 = 0x1B; b1 = 0x089CAACCu; b2 = 0x089CAAD4u; b3 = 0x089CAAE8u;
    }
    c->r[5] = k1; c->r[31] = b1; f_088D3A64(c);
    c->r[31] = b2; f_08821368(c);
    ARG(0) = c->r[2] & 1;
    int odd = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!odd) { c->r[5] = k2; c->r[31] = b3; f_088D2E04(c); }
    frame_s0_out_tails448(c);
}



void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0887C614(Cpu *c);
void f_0899CF6C(Cpu *c);

static void frame_out_tails449(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails449(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): while the round's +36 and +28 are clear, +7 one up and 0x0886163C (fighter, the half-word
 * for its +692 in the table given); else 0x08861848 (0x20 frame). Two copies. */
static void quiet_round_163c_by_692_at(Cpu *c, uint32_t table, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[5] + 36);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == 0) {
        c->r[5] = (uint32_t)S8(c->r[5] + 28);
        if (c->r[5] == 0) {
            c->r[5] = *B(ARG(0) + 7);
            c->r[6] = (uint32_t)S8(ARG(0) + 692);
            c->r[5] += 1;
            *B(ARG(0) + 7) = (uint8_t)c->r[5];
            c->r[5] = c->r[6] + c->r[6];
            c->r[6] = table;
            c->r[5] += c->r[6];
            c->r[5] = *H(c->r[5]);
            c->r[31] = b1; f_0886163C(c);
            frame_out_tails449(c);
            return;
        }
    }
    c->r[31] = b2; f_08861848(c);
    frame_out_tails449(c);
}

SFA_FUNC(0896AB3C, quiet_round_163c_by_692_dc98) { quiet_round_163c_by_692_at(c, 0x08A8DC98u, 0x0896AB8Cu, 0x0896ABA0u); }

/* (fighter): 0x0899CF6C; once y (+22) is not past its floor (+132), it lands (y the floor, +7 one up,
 * +20 and +73 cleared), 0x0887C614 and 0x088616EC (fighter, 0x21); else 0x08861848 (0x20 frame). */
SFA_FUNC(0899AD6C, cf6c_land_c614_16ec_21) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0899CF6C(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] != 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails449(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[5] + 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *H(c->r[16] + 20) = 0;
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16]; f_0887C614(c);
    ARG(0) = c->r[16]; c->r[5] = 0x21; f_088616EC(c);
    frame_s0_out_tails449(c);
}



void f_08821368(Cpu *c);
void f_088D2E04(Cpu *c);
void f_088D3A64(Cpu *c);

static void frame_s0_out_tails450(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* The end of a routine with the fighter in s0 (0x20 frame): for a1 below 2, 0x088D3A64 (fighter, a3)
 * and, on an even 0x08821368, 0x088D2E04 (fighter, a2); for a1 = 2 the same with b3 and b2. Three
 * copies. */
static void tail_3a64_random_2e04_at(Cpu *c, uint32_t a3, uint32_t a2, uint32_t b3, uint32_t b2, const uint32_t *backs) {
    ARG(0) = (int32_t)c->r[5] < 2;
    int low = ARG(0) != 0;
    ARG(0) = c->r[16];
    uint32_t k1, k2;
    const uint32_t *bk;
    if (low) { k1 = a3; k2 = a2; bk = backs; }
    else {
        ARG(0) = (int32_t)c->r[5] < 3;
        int two = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!two) { frame_s0_out_tails450(c); return; }
        k1 = b3; k2 = b2; bk = backs + 3;
    }
    c->r[5] = k1; c->r[31] = bk[0]; f_088D3A64(c);
    c->r[31] = bk[1]; f_08821368(c);
    ARG(0) = c->r[2] & 1;
    int odd = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!odd) { c->r[5] = k2; c->r[31] = bk[2]; f_088D2E04(c); }
    frame_s0_out_tails450(c);
}

SFA_FUNC(089CA800, tail_3a64_random_2e04_13) {
    static const uint32_t b[6] = { 0x089CA858u, 0x089CA860u, 0x089CA874u, 0x089CA884u, 0x089CA88Cu, 0x089CA8A0u };
    tail_3a64_random_2e04_at(c, 0x13, 8, 0x14, 9, b);
}

SFA_FUNC(089CA8C0, tail_3a64_random_2e04_16) {
    static const uint32_t b[6] = { 0x089CA918u, 0x089CA920u, 0x089CA934u, 0x089CA944u, 0x089CA94Cu, 0x089CA960u };
    tail_3a64_random_2e04_at(c, 0x16, 0xA, 0x17, 0x1B, b);
}

SFA_FUNC(089CA988, tail_3a64_random_2e04_19) {
    static const uint32_t b[6] = { 0x089CA9E0u, 0x089CA9E8u, 0x089CA9FCu, 0x089CAA0Cu, 0x089CAA14u, 0x089CAA28u };
    tail_3a64_random_2e04_at(c, 0x19, 0xA, 0x1A, 9, b);
}



void f_08861848(Cpu *c);
void f_08870140(Cpu *c);

static void frame_out_tails452(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void tail_s0_s1_tails452(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter, k): unless its +657 is already k, 0x08870140 (fighter, 0, the half-word for k at
 * 0x08A1C0AA), and again with 1 when its +593 is set (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0886F518, set_657_by_table_0140) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = (uint32_t)(int32_t)(int8_t)c->r[5];
    c->r[5] = (uint32_t)S8(ARG(0) + 657);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != c->r[17]) {
        ARG(0) = 0x08A1C0B8u;
        c->r[17] = c->r[17] + c->r[17] + ARG(0);
        c->r[6] = *H(c->r[17] - 14);
        ARG(0) = c->r[16]; c->r[5] = 0; f_08870140(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 593);
        if (ARG(0) != 0) {
            c->r[6] = *H(c->r[17] - 14);
            ARG(0) = c->r[16]; c->r[5] = 1; f_08870140(c);
        }
    }
    tail_s0_s1_tails452(c);
}

/* (fighter): its count at +83 one down; once below zero, +7 one up and its side's bit (1 << +337) set
 * in the byte at 0x092E1233; then 0x08861848 (0x20 frame). */
SFA_FUNC(0896ABAC, count_83_up_mark_side) {
    c->r[29] -= 0x20;
    ARG(1) = ARG(0) + 0x53;
    ARG(2) = (uint32_t)S8(ARG(1)) - 1;
    ARG(3) = ARG(2) << 24;
    *B(ARG(1)) = (uint8_t)ARG(2);
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 24);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        ARG(2) = 0x092E0000u;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        ARG(1) = ARG(2) + 0x1228;
        ARG(2) = (uint32_t)S8(ARG(0) + 337);
        ARG(3) = (uint32_t)S8(ARG(1) + 11);
        c->r[8] = 1;
        ARG(2) = c->r[8] << (ARG(2) & 31);
        ARG(2) = ARG(3) | ARG(2);
        *B(ARG(1) + 11) = (uint8_t)ARG(2);
    }
    f_08861848(c);
    frame_out_tails452(c);
}



void f_0880AEA8(Cpu *c);

/* (fighter, k): unless its +657 is already k, 0x0880AEA8 (0, the picture at its +416's +132 +
 * ((k - 0x24 + 6 * +376 + 1) << 5), 0, its +13, 2) (0x30 frame). */
SFA_FUNC(0886FBC8, picture_for_k_aea8) {
    c->r[29] -= 0x30;
    ARG(2) = *W(ARG(0) + 416);
    ARG(3) = *W(ARG(2) + 132);
    ARG(1) <<= 24;
    c->r[8] = (uint32_t)S8(ARG(0) + 657);
    ARG(2) = (uint32_t)((int32_t)ARG(1) >> 24);
    *W(c->r[29] + 32) = c->r[31];
    int same = c->r[8] == ARG(2);
    ARG(1) = ARG(3);
    if (!same) {
        ARG(3) = (uint32_t)S8(ARG(0) + 376);
        ARG(2) -= 0x24;
        c->r[8] = ARG(3) + ARG(3);
        ARG(3) += c->r[8];
        ARG(2) &= 0xFFFF;
        ARG(3) += ARG(3);
        ARG(2) = ARG(3) + ARG(2) + 1;
        ARG(2) &= 0xFFFF;
        ARG(2) <<= 5;
        ARG(3) = *B(ARG(0) + 13);
        ARG(1) += ARG(2);
        ARG(0) = 0;
        ARG(2) = 0;
        c->r[8] = 2; f_0880AEA8(c);
    }
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}



void f_08861674(Cpu *c);
void f_08863A50(Cpu *c);
void f_0886CA2C(Cpu *c);

static void frame_s0_out_tails455(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): step 3, +235 = 1, 0x08863A50, 0x0886CA2C (fighter, +194) and 0x08861674 (fighter, +194 +
 * 0x1B when its +78 is set or 0x15, 3 less unless its +193 is set) (0x20 frame). */
SFA_FUNC(088FD190, step_3_3a50_ca2c_1674) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 3;
    c->r[5] = 1;
    *B(c->r[16] + 7) = 3;
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = 0x15;
    if (c->r[5] != 0) ARG(0) = 0x1B;
    c->r[6] = (uint32_t)S8(c->r[16] + 193);
    c->r[5] = ARG(0);
    if (c->r[6] == 0) c->r[5] = (ARG(0) - 3) & 0xFFFF;
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + c->r[6]) & 0xFFFF; f_08861674(c);
    frame_s0_out_tails455(c);
}



void f_08861674(Cpu *c);
void f_08863A50(Cpu *c);
void f_0886CA2C(Cpu *c);

static void frame_s0_out_tails456(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): step 3, +235 = 1, 0x08863A50, 0x0886CA2C (fighter, +194) and 0x08861674 (fighter, +194 +
 * 0x15 when its +193 is set or 0x12, 6 more when its +78 is set) (0x20 frame). */
SFA_FUNC(0899AEC8, step_3_3a50_ca2c_1674_by_193_78) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 3;
    c->r[5] = 1;
    *B(c->r[16] + 7) = 3;
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    ARG(0) = 0x12;
    if (c->r[5] != 0) ARG(0) = 0x15;
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    c->r[5] = ARG(0);
    if (c->r[6] != 0) c->r[5] = (ARG(0) + 6) & 0xFFFF;
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + c->r[6]) & 0xFFFF; f_08861674(c);
    frame_s0_out_tails456(c);
}



void f_08821368(Cpu *c);
void f_0886163C(Cpu *c);
void f_088D2E04(Cpu *c);
void f_088D3A64(Cpu *c);

static void frame_s0_out_tails457(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +6 one up, +82 = 60; unless its +692 is set, it becomes the byte at 0x08A8A7BC for the low
 * nibble of 0x08821368's answer; then 0x0886163C (fighter, the half-word for +692 at 0x08A8A7CC) (0x20
 * frame). */
SFA_FUNC(08961BF0, pick_692_by_a7bc_163c) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 6) + 1u;
    *B(ARG(0) + 6) = (uint8_t)c->r[5];
    c->r[6] = 0x3C;
    c->r[5] = (uint32_t)S8(ARG(0) + 692);
    *H(ARG(0) + 82) = 0x3C;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        f_08821368(c);
        c->r[5] = 0x08A8A7BCu;
        ARG(0) = c->r[2] & 0xF;
        ARG(0) += c->r[5];
        ARG(0) = *B(ARG(0));
        *B(c->r[16] + 692) = (uint8_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 692);
    c->r[5] = 0x08A8A7CCu;
    ARG(0) = ARG(0) + ARG(0) + c->r[5];
    c->r[5] = *H(ARG(0));
    ARG(0) = c->r[16]; f_0886163C(c);
    frame_s0_out_tails457(c);
}

/* The end of a routine with s0, s1 kept in a 0x20 frame (s0 a fighter, s1 a kind): 0x088D3A64 (s0, 6
 * or 7: by bit 0 of +290 when its +373 is clear and its +386 is s1, else by +508 below 48), +310 = s1,
 * then 0x088D2E04 (s0, 0x18) one time in four (by 0x08821368). */
SFA_FUNC(089CA584, tail_3a64_by_508_or_290) {
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    int by508 = ARG(0) != 0;
    if (!by508) {
        ARG(0) = (uint32_t)S8(c->r[16] + 386);
        by508 = ARG(0) != c->r[17];
    }
    if (by508) {
        c->r[5] = (uint32_t)S16(c->r[16] + 508);
        ARG(0) = 7;
        c->r[5] = (int32_t)c->r[5] < 48;
        if (c->r[5] != 0) ARG(0) = 6;
    } else {
        c->r[5] = *H(c->r[16] + 290) & 1;
        ARG(0) = 7;
        if (c->r[5] != 0) ARG(0) = 6;
    }
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; f_088D3A64(c);
    *B(c->r[16] + 310) = (uint8_t)c->r[17]; f_08821368(c);
    ARG(0) = c->r[2] & 3;
    int skip = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!skip) { c->r[5] = 0x18; f_088D2E04(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_08821368(Cpu *c);
void f_0886163C(Cpu *c);
void f_088D2E04(Cpu *c);
void f_088D3A64(Cpu *c);

static void frame_s0_out_tails458(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +6 one up, +82 = 60; unless its +692 is set, it becomes one more than the byte at
 * 0x08A6A2D0 for the low nibble of 0x08821368's answer; then 0x0886163C (fighter, the half-word for
 * +692 at 0x08A6A2E0) (0x20 frame). */
SFA_FUNC(089249AC, pick_692_by_a2d0_163c) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 6) + 1u;
    *B(ARG(0) + 6) = (uint8_t)c->r[5];
    c->r[6] = 0x3C;
    c->r[5] = (uint32_t)S8(ARG(0) + 692);
    *H(ARG(0) + 82) = 0x3C;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        f_08821368(c);
        c->r[5] = 0x08A6A2D0u;
        ARG(0) = c->r[2] & 0xF;
        ARG(0) += c->r[5];
        ARG(0) = *B(ARG(0)) + 1u;
        *B(c->r[16] + 692) = (uint8_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 692);
    c->r[5] = 0x08A6A2E0u;
    ARG(0) = ARG(0) + ARG(0) + c->r[5];
    c->r[5] = *H(ARG(0));
    ARG(0) = c->r[16]; f_0886163C(c);
    frame_s0_out_tails458(c);
}

/* The end of a routine with s0, s1 kept in a 0x20 frame (s0 a fighter, s1 a kind): 0x088D2E04 (s0, 10)
 * one time in four (by 0x08821368), then 0x088D3A64 (s0, 0 or 1: by bit 0 of +290 when its +373 is
 * clear and its +386 is s1, else by +508 below 32). */
SFA_FUNC(089CA2F0, tail_2e04_3a64_by_508_or_290) {
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    int by508 = ARG(0) != 0;
    if (!by508) {
        ARG(0) = (uint32_t)S8(c->r[16] + 386);
        by508 = ARG(0) != c->r[17];
    }
    if (by508) {
        ARG(0) = (uint32_t)S16(c->r[16] + 508);
        c->r[17] = 1;
        ARG(0) = (int32_t)ARG(0) < 32;
        if (ARG(0) != 0) c->r[17] = 0;
    } else {
        ARG(0) = *H(c->r[16] + 290);
        c->r[17] = 1;
        ARG(0) &= 1;
        if (ARG(0) != 0) c->r[17] = 0;
    }
    f_08821368(c);
    ARG(0) = c->r[2] & 3;
    int skip = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!skip) {
        c->r[5] = 0xA; f_088D2E04(c);
        ARG(0) = c->r[16];
    }
    c->r[5] = c->r[17]; f_088D3A64(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_0880AEA8(Cpu *c);

/* (fighter): 0x0880AEA8 (0, the record for its +376 in the table for its +337 at 0x092D9E00, 0 apart
 * 0x100 when its +338 is 0x29 and 0xA0 otherwise, 0, its +13, 3) (0x30 frame). */
SFA_FUNC(0886F108, aea8_by_337_376) {
    c->r[29] -= 0x30;
    ARG(1) = (uint32_t)S8(ARG(0) + 337);
    ARG(2) = 0x092D9E00u;
    ARG(1) <<= 2;
    ARG(3) = (uint32_t)S8(ARG(0) + 338);
    ARG(2) = ARG(1) + ARG(2);
    ARG(2) = *W(ARG(2));
    ARG(1) = (uint32_t)S8(ARG(0) + 376);
    c->r[8] = 0x29;
    *W(c->r[29] + 32) = c->r[31];
    int other = ARG(3) != c->r[8];
    ARG(0) = *B(ARG(0) + 13);
    ARG(3) = ARG(0);
    if (!other) {
        ARG(1) <<= 8;
        ARG(1) = ARG(2) + ARG(1);
    } else {
        ARG(0) = ARG(1) << 7;
        ARG(1) <<= 5;
        ARG(1) = ARG(0) + ARG(1);
        ARG(1) = ARG(2) + ARG(1);
    }
    ARG(0) = 0;
    ARG(2) = 0;
    c->r[8] = 3; c->r[31] = other ? 0x0886F188u : 0x0886F158u; f_0880AEA8(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}



void f_08821368(Cpu *c);
void f_0886163C(Cpu *c);

static void frame_s0_out_tails461(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +6 one up, +82 = 0x3C, +692 one down (below zero: picked again from 0x08A955B8 by
 * 0x08821368 & 0xF), then 0x0886163C (fighter, the half for +692 at 0x08A955C8) (s0 kept, 0x20
 * frame). */
SFA_FUNC(08989330, count_692_by_55b8_163c_by_55c8) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 6);
    c->r[6] = (uint32_t)S8(ARG(0) + 692);
    c->r[5] += 1;
    c->r[7] = 0x3C;
    *B(ARG(0) + 6) = (uint8_t)c->r[5];
    c->r[5] = c->r[6] - 1;
    *H(ARG(0) + 82) = 0x3C;
    c->r[6] = c->r[5] << 24;
    *B(ARG(0) + 692) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 24);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        f_08821368(c);
        c->r[5] = 0x08A955B8u;
        ARG(0) = (c->r[2] & 0xF) + c->r[5];
        ARG(0) = *B(ARG(0));
        *B(c->r[16] + 692) = (uint8_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 692);
    c->r[5] = 0x08A955C8u;
    ARG(0) += ARG(0);
    ARG(0) += c->r[5];
    c->r[5] = *H(ARG(0));
    ARG(0) = c->r[16]; f_0886163C(c);
    frame_s0_out_tails461(c);
}

/* (fighter): +6 one up, +82 = 0x3C, then 0x0886163C (fighter, the half for its +692 at 0x08A5FEA8; for
 * 0x08821368 & 0xF's byte at 0x08A5FE98 when +692 is clear) (s0 kept, 0x20 frame). */
SFA_FUNC(089144A0, f163c_by_692_or_fe98) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 6);
    c->r[5] = (uint32_t)S8(c->r[16] + 692);
    ARG(0) += 1;
    c->r[5] <<= 24;
    *B(c->r[16] + 6) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 24);
    c->r[5] = ARG(0) << 16;
    c->r[6] = 0x3C;
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    *H(c->r[16] + 82) = 0x3C;
    if (c->r[5] == 0) {
        f_08821368(c);
        c->r[5] = 0x08A5FE98u;
        ARG(0) = (c->r[2] & 0xF) + c->r[5];
        ARG(0) = *B(ARG(0)) & 0xFF;
        ARG(0) <<= 16;
        ARG(0) = (uint32_t)((int32_t)ARG(0) >> 16);
    }
    c->r[5] = 0x08A5FEA8u;
    ARG(0) += ARG(0);
    ARG(0) += c->r[5];
    c->r[5] = *H(ARG(0));
    ARG(0) = c->r[16]; f_0886163C(c);
    frame_s0_out_tails461(c);
}



void f_0880AEA8(Cpu *c);

/* (fighter, look): unless its +657 is look, 0x0880AEA8 (0, its sheet (+416 +132) + off, 0, +13 + d, 1)
 * and 0x0880AEA8 (0, the record for its +376 in the table for its +337 at 0x092D9E00, 0, +13, n) (s0
 * kept, 0x30 frame). Four copies. */
static void draw_two_aea8_at(Cpu *c, uint32_t off, uint32_t d, uint32_t n, const uint32_t *b) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 416);
    c->r[5] <<= 24;
    c->r[6] = (uint32_t)S8(c->r[16] + 657);
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> 24);
    *W(c->r[29] + 36) = c->r[31];
    int same = c->r[6] == c->r[5];
    ARG(0) = *W(ARG(0) + 132);
    if (!same) {
        c->r[7] = *B(c->r[16] + 13);
        c->r[5] = ARG(0) + off;
        c->r[7] += d;
        ARG(0) = 0;
        c->r[6] = 0;
        c->r[8] = 1; c->r[31] = b[0]; f_0880AEA8(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 337);
        c->r[5] = 0x092D9E00u;
        ARG(0) <<= 2;
        ARG(0) += c->r[5];
        c->r[5] = (uint32_t)S8(c->r[16] + 376);
        ARG(0) = *W(ARG(0));
        c->r[6] = c->r[5] << 7;
        c->r[5] <<= 5;
        c->r[5] = c->r[6] + c->r[5];
        c->r[5] = ARG(0) + c->r[5];
        c->r[7] = *B(c->r[16] + 13);
        ARG(0) = 0;
        c->r[6] = 0;
        c->r[8] = n; c->r[31] = b[1]; f_0880AEA8(c);
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

SFA_FUNC(0886F778, draw_two_aea8_20_2) {
    static const uint32_t b[2] = { 0x0886F7BCu, 0x0886F7FCu };
    draw_two_aea8_at(c, 0x20, 2, 1, b);
}

SFA_FUNC(0886F80C, draw_two_aea8_20_1) {
    static const uint32_t b[2] = { 0x0886F850u, 0x0886F890u };
    draw_two_aea8_at(c, 0x20, 1, 1, b);
}

SFA_FUNC(0886FB34, draw_two_aea8_0_2_n2) {
    static const uint32_t b[2] = { 0x0886FB78u, 0x0886FBB8u };
    draw_two_aea8_at(c, 0, 2, 2, b);
}

SFA_FUNC(0886FD90, draw_two_aea8_0_3) {
    static const uint32_t b[2] = { 0x0886FDD4u, 0x0886FE14u };
    draw_two_aea8_at(c, 0, 3, 1, b);
}



void f_0880AEA8(Cpu *c);

/* (fighter, look): unless its +657 is look, 0x0880AEA8 (0, its sheet (+416 +132) + off, 0, +13, 1) and
 * (.., +13 + 1, 1), then (0, the sheet, 0, +13 + 2, 1) (s0..s2 kept, 0x30 frame). Two copies. */
static void draw_three_aea8_at(Cpu *c, uint32_t off, const uint32_t *b) {
    c->r[29] -= 0x30;
    c->r[6] = *W(ARG(0) + 416);
    *W(c->r[29] + 36) = c->r[17];
    c->r[17] = *W(c->r[6] + 132);
    c->r[5] <<= 24;
    c->r[6] = (uint32_t)S8(ARG(0) + 657);
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> 24);
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 40) = c->r[18];
    *W(c->r[29] + 44) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[6] != c->r[5]) {
        c->r[18] = c->r[17] + off;
        c->r[7] = *B(c->r[16] + 13);
        ARG(0) = 0;
        c->r[5] = c->r[18];
        c->r[6] = 0;
        c->r[8] = 1; c->r[31] = b[0]; f_0880AEA8(c);
        c->r[7] = *B(c->r[16] + 13);
        ARG(0) = 0;
        c->r[7] += 1;
        c->r[5] = c->r[18];
        c->r[6] = 0;
        c->r[8] = 1; c->r[31] = b[1]; f_0880AEA8(c);
        c->r[7] = *B(c->r[16] + 13);
        ARG(0) = 0;
        c->r[7] += 2;
        c->r[5] = c->r[17];
        c->r[6] = 0;
        c->r[8] = 1; c->r[31] = b[2]; f_0880AEA8(c);
    }
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

SFA_FUNC(0886FFC8, draw_three_aea8_520) {
    static const uint32_t b[3] = { 0x08870014u, 0x08870030u, 0x0887004Cu };
    draw_three_aea8_at(c, 0x520, b);
}

SFA_FUNC(08870064, draw_three_aea8_540) {
    static const uint32_t b[3] = { 0x088700B0u, 0x088700CCu, 0x088700E8u };
    draw_three_aea8_at(c, 0x540, b);
}



void f_0880AEA8(Cpu *c);
void f_08861674(Cpu *c);
void f_08863114(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886D678(Cpu *c);

static void tail_s0_s1_tails464(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): +696 = 1; at step 0, step 1, facing (+11) from +697, +235 = 1, 0x08863114, 0x0886CA2C
 * (fighter, +194) and 0x08861674 (fighter, 0xC + +194, 3 more with +193); later 0x0886D678 (s0, s1 kept,
 * 0x20 frame). */
SFA_FUNC(088FD0EC, start_3114_ca2c_1674_c_or_d678) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *B(c->r[16] + 7);
    ARG(0) = 1;
    *W(c->r[29] + 24) = c->r[31];
    *B(c->r[16] + 696) = 1;
    if (c->r[17] != 0) { ARG(0) = c->r[16]; f_0886D678(c); tail_s0_s1_tails464(c); return; }
    c->r[5] = c->r[17] + 1;
    c->r[6] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *B(c->r[16] + 11) = (uint8_t)c->r[6];
    *B(c->r[16] + 235) = 1;
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] <<= 24;
    c->r[17] = (uint32_t)((int32_t)c->r[5] >> 24);
    c->r[17] &= 0xFFFF;
    c->r[5] = c->r[17]; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    c->r[5] = c->r[17] + 0xC;
    if (ARG(0) != 0) {
        c->r[17] = (c->r[17] + 3) & 0xFFFF;
        c->r[5] = c->r[17] + 0xC;
    }
    c->r[5] &= 0xFFFF;
    ARG(0) = c->r[16]; f_08861674(c);
    tail_s0_s1_tails464(c);
}

/* (fighter): +696 = 1; at its first step (+7 clear) +7 one up, it faces its +697 (+11), +235 = 1,
 * 0x08863114, 0x0886CA2C (fighter, the step for +194) and 0x08861674 (fighter, that step + 0xC, + 3 more
 * with +193 set); else 0x0886D678 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0899AE24, first_step_ca2c_1674_or_d678) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *B(c->r[16] + 7);
    ARG(0) = 1;
    *W(c->r[29] + 24) = c->r[31];
    *B(c->r[16] + 696) = 1;
    if (c->r[17] != 0) {
        ARG(0) = c->r[16]; f_0886D678(c);
        tail_s0_s1_tails464(c);
        return;
    }
    c->r[5] = c->r[17] + 1;
    c->r[6] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *B(c->r[16] + 11) = (uint8_t)c->r[6];
    *B(c->r[16] + 235) = 1;
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194) << 24;
    ARG(0) = c->r[16];
    c->r[17] = (uint32_t)((int32_t)c->r[5] >> 24) & 0xFFFF;
    c->r[5] = c->r[17]; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    if (ARG(0) != 0) c->r[17] = (c->r[17] + 3) & 0xFFFF;
    c->r[5] = (c->r[17] + 0xC) & 0xFFFF;
    ARG(0) = c->r[16]; f_08861674(c);
    tail_s0_s1_tails464(c);
}

/* (fighter, side): unless its +657 is that side, 0x0880AEA8 (0, the palette for its +337 in its block's
 * (+416) +132 list, 0, +13 + 1, 1) and (0, the 0xA0 bytes for its +376 at the list for its +337 at
 * 0x092D9E00, 0, +13, 1) (s0 kept, 0x30 frame). */
SFA_FUNC(0886FA3C, by_657_palettes_aea8_pair) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 416);
    c->r[5] = (uint32_t)((int32_t)(c->r[5] << 24) >> 24);
    c->r[6] = (uint32_t)S8(c->r[16] + 657);
    *W(c->r[29] + 36) = c->r[31];
    ARG(0) = *W(ARG(0) + 132);
    if (c->r[6] != c->r[5]) {
        c->r[5] = ((uint32_t)S8(c->r[16] + 337) & 1) << 5;
        c->r[5] = ARG(0) + c->r[5];
        c->r[7] = *B(c->r[16] + 13) + 1u;
        ARG(0) = 0;
        c->r[6] = 0;
        c->r[8] = 1; f_0880AEA8(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 337) << 2;
        c->r[5] = 0x092D9E00u;
        ARG(0) += c->r[5];
        c->r[5] = (uint32_t)S8(c->r[16] + 376);
        ARG(0) = *W(ARG(0));
        c->r[6] = c->r[5] << 7;
        c->r[5] = c->r[6] + (c->r[5] << 5);
        c->r[5] = ARG(0) + c->r[5];
        c->r[7] = *B(c->r[16] + 13);
        ARG(0) = 0;
        c->r[6] = 0;
        c->r[8] = 1; f_0880AEA8(c);
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (fighter, side): unless its +657 is that side, 0x0880AEA8 (0, its block's (+416) +132 list, 0, +13 +
 * 1, 1), (0, the list's 0x20 bytes for +376 + 1, 0, +13 + 3, 1) and (0, the list + 0xE0, 0, +13 + 4, 1)
 * (s0, s1 kept, 0x30 frame). */
SFA_FUNC(0886FCEC, by_657_palettes_aea8_three) {
    c->r[29] -= 0x30;
    c->r[6] = *W(ARG(0) + 416);
    *W(c->r[29] + 36) = c->r[17];
    c->r[17] = *W(c->r[6] + 132);
    c->r[5] = (uint32_t)((int32_t)(c->r[5] << 24) >> 24);
    c->r[6] = (uint32_t)S8(ARG(0) + 657);
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 40) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[6] != c->r[5]) {
        c->r[7] = *B(c->r[16] + 13) + 1u;
        ARG(0) = 0;
        c->r[5] = c->r[17];
        c->r[6] = 0;
        c->r[8] = 1; f_0880AEA8(c);
        ARG(0) = ((uint32_t)S8(c->r[16] + 376) + 1) & 0xFFFF;
        c->r[7] = *B(c->r[16] + 13) + 3u;
        c->r[5] = c->r[17] + (ARG(0) << 5);
        ARG(0) = 0;
        c->r[6] = 0;
        c->r[8] = 1; f_0880AEA8(c);
        c->r[7] = *B(c->r[16] + 13) + 4u;
        c->r[5] = c->r[17] + 0xE0;
        ARG(0) = 0;
        c->r[6] = 0;
        c->r[8] = 1; f_0880AEA8(c);
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}



void f_08821330(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);

static void frame_s0_out_tails465(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): x (+16) by +96 and +96 by +104; once it has gone past 0xC0 from 0x08821330's answer's x
 * the way it is heading, +7 one up, it turns round (+11) and 0x0886163C (fighter, 0xA); until then
 * 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0897A724, slide_past_c0_turn_163c_a) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 16);
    c->r[5] = *W(c->r[16] + 96);
    c->r[6] = *W(c->r[16] + 104);
    ARG(0) += c->r[5];
    *W(c->r[16] + 16) = ARG(0);
    ARG(0) = c->r[5] + c->r[6];
    *W(c->r[16] + 96) = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    c->r[6] = (uint32_t)S16(c->r[2] + 18);
    ARG(0) = 0xC0 - ARG(0);
    c->r[5] = *W(c->r[16] + 96);
    ARG(0) = c->r[6] + ARG(0);
    ARG(0) ^= c->r[5];
    c->r[5] = 0x80000000u;
    ARG(0) &= c->r[5];
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails465(c); return; }
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = *B(c->r[16] + 11);
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] ^ 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0xA; f_0886163C(c);
    frame_s0_out_tails465(c);
}



void f_08861848(Cpu *c);

static void frame_out_tails466(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter): x (+18) nudged by its +76 its way (+11) and +76 cleared; when its +77 is set, +7 one up and
 * its speeds set (+96 0x40000 facing right, else -0x40000, +104 0, +100 0x48000, +108 -0x8000) in the
 * air (+73 = 1); then 0x08861848 (0x20 frame). */
SFA_FUNC(088FCFA0, nudge_76_by_77_leap_1848) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 76);
    ARG(1) = (uint32_t)((int32_t)(ARG(1) << 24) >> 24);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) {
        ARG(3) = *B(ARG(0) + 11);
        *B(ARG(0) + 76) = 0;
        ARG(2) = (uint32_t)S16(ARG(0) + 18);
        ARG(1) = ARG(3) != 0 ? ARG(2) + ARG(1) : ARG(2) - ARG(1);
        *H(ARG(0) + 18) = (uint16_t)ARG(1);
    }
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    if (ARG(1) != 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        ARG(2) = *B(ARG(0) + 11);
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        ARG(1) = ARG(2) != 0 ? 0x40000u : 0xFFFC0000u;
        *W(ARG(0) + 96) = ARG(1);
        *W(ARG(0) + 104) = 0;
        ARG(1) = 0x48000;
        ARG(2) = 0xFFFF8000u;
        *W(ARG(0) + 100) = 0x48000;
        ARG(1) = 1;
        *W(ARG(0) + 108) = 0xFFFF8000u;
        *B(ARG(0) + 73) = 1;
    }
    f_08861848(c);
    frame_out_tails466(c);
}



void f_0880AEA8(Cpu *c);

/* (fighter, side): unless its +657 is that side, 0x0880AEA8 (0, the 0xA0 bytes for its +376 at the list
 * for its +337 at 0x092D9E00, 0, +13, 2) and (0, the 0x20 bytes for +376 * 3 + 0x2B in its block's
 * (+416) +132 list, 0, +13 + 2, 3) (s0, s1 kept, 0x30 frame). */
SFA_FUNC(0886FC38, by_657_palettes_aea8_2_3) {
    c->r[29] -= 0x30;
    c->r[6] = *W(ARG(0) + 416);
    *W(c->r[29] + 36) = c->r[17];
    c->r[17] = *W(c->r[6] + 132);
    c->r[5] = (uint32_t)((int32_t)(c->r[5] << 24) >> 24);
    c->r[6] = (uint32_t)S8(ARG(0) + 657);
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 40) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[6] != c->r[5]) {
        ARG(0) = (uint32_t)S8(c->r[16] + 337);
        c->r[6] = 0x092D9E00u;
        c->r[5] = (uint32_t)S8(c->r[16] + 376);
        ARG(0) = (ARG(0) << 2) + c->r[6];
        c->r[6] = c->r[5] << 7;
        ARG(0) = *W(ARG(0));
        c->r[5] = c->r[6] + (c->r[5] << 5);
        c->r[5] = ARG(0) + c->r[5];
        c->r[7] = *B(c->r[16] + 13);
        ARG(0) = 0;
        c->r[6] = 0;
        c->r[8] = 2; f_0880AEA8(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 376);
        c->r[7] = *B(c->r[16] + 13);
        c->r[5] = ARG(0) + ARG(0);
        ARG(0) = (ARG(0) + c->r[5] + 0x2B) & 0xFFFF;
        c->r[5] = c->r[17] + (ARG(0) << 5);
        c->r[7] += 2;
        ARG(0) = 0;
        c->r[6] = 0;
        c->r[8] = 3; f_0880AEA8(c);
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}



void f_08822EAC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);

static void frame_out_tails468(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails468(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; when its +77 is set, +7 one up, +77 cleared, it turns round (+11), +96 =
 * 0x40000, +104 = 0x4000, and a new object 0x08822EAC (0x1B, 0) set to 1, 0, 0x1B, 0 (+0..+3) with its
 * facing, +337 (+86), +164 and +121, owned by it (+88), and its own +108 the new object's first byte, as
 * the original does (s0 kept, 0x20 frame). */
SFA_FUNC(0897A4B0, after_1848_turn_spawn_1b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[5] ^ 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        ARG(0) = 0x40000;
        c->r[5] = 0x4000;
        *W(c->r[16] + 96) = 0x40000;
        *W(c->r[16] + 104) = 0x4000;
        ARG(0) = 0x1B;
        c->r[5] = 0; f_08822EAC(c);
        ARG(0) = c->r[2];
        c->r[5] = 1;
        if (ARG(0) != 0) {
            *B(ARG(0)) = 1;
            c->r[5] = 0x1B;
            *B(ARG(0) + 1) = 0;
            *B(ARG(0) + 2) = 0x1B;
            *B(ARG(0) + 3) = 0;
            c->r[5] = *B(c->r[16] + 11);
            *B(ARG(0) + 11) = (uint8_t)c->r[5];
            c->r[5] = (uint32_t)S8(c->r[16] + 337);
            *H(ARG(0) + 86) = (uint16_t)c->r[5];
            c->r[5] = *W(c->r[16] + 164);
            c->r[6] = *B(ARG(0));
            *W(ARG(0) + 164) = c->r[5];
            c->r[5] = (uint32_t)S8(c->r[16] + 121);
            *W(ARG(0) + 88) = c->r[16];
            *B(ARG(0) + 121) = (uint8_t)c->r[5];
            *W(c->r[16] + 108) = c->r[6];
        }
    }
    frame_s0_out_tails468(c);
}

/* (fighter): unless its +108 is set, +7 one up, it turns round (+11), +96 0xC0000 facing right (else
 * -0xC0000), +104 0 and a new object 0x08822EAC (0x1B, 1) set to 1, 0, 0x1B, 1 (+0..+3) with its facing,
 * +337 (+86), +164 and +121, owned by it (+88) (s0 kept, 0x20 frame). */
SFA_FUNC(0897A66C, turn_dash_spawn_1b_1) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 108);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) { frame_s0_out_tails468(c); return; }
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = *B(c->r[16] + 11) ^ 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *W(c->r[16] + 96) = 0xC0000;
    ARG(0) = *B(c->r[16] + 11);
    *W(c->r[16] + 104) = 0;
    if (ARG(0) == 0) {
        ARG(0) = 0xFFF40000u;
        *W(c->r[16] + 96) = 0xFFF40000u;
        *W(c->r[16] + 104) = 0;
    }
    ARG(0) = 0x1B;
    c->r[5] = 1; f_08822EAC(c);
    ARG(0) = c->r[2];
    c->r[5] = 1;
    if (ARG(0) != 0) {
        *B(ARG(0)) = 1;
        c->r[6] = 0x1B;
        *B(ARG(0) + 1) = 0;
        *B(ARG(0) + 2) = 0x1B;
        *B(ARG(0) + 3) = 1;
        c->r[5] = *B(c->r[16] + 11);
        *B(ARG(0) + 11) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        *H(ARG(0) + 86) = (uint16_t)c->r[5];
        c->r[5] = *W(c->r[16] + 164);
        *W(ARG(0) + 164) = c->r[5];
        c->r[5] = (uint32_t)S8(c->r[16] + 121);
        *W(ARG(0) + 88) = c->r[16];
        *B(ARG(0) + 121) = (uint8_t)c->r[5];
    }
    frame_s0_out_tails468(c);
}

/* (fighter): 0x0886469C once bit 7 of its +75 is set; else while its +77 or +76 says so, +82 takes a
 * new +77, and x (+16) moves its way (+11) by the word for +77 / 4 at 0x08A4B96C (+77 = 0x16 is cleared
 * and moves by the first); then 0x08861848 (0x20 frame). */
SFA_FUNC(088FCE20, by_77_glide_b96c) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) { f_0886469C(c); frame_out_tails468(c); return; }
    ARG(3) = (uint32_t)S8(ARG(0) + 77);
    ARG(1) = (uint32_t)S16(ARG(0) + 82);
    int changed = ARG(3) != ARG(1);
    ARG(1) = ARG(3) << 24;
    if (changed) {
        ARG(1) = (uint32_t)((int32_t)ARG(1) >> 24);
        *H(ARG(0) + 82) = (uint16_t)ARG(1);
    } else {
        ARG(1) = (uint32_t)S8(ARG(0) + 76);
        if (ARG(1) == 0) { f_08861848(c); frame_out_tails468(c); return; }
    }
    ARG(1) = 0x08A50000u;
    c->r[8] = 0x16;
    ARG(2) = *W(ARG(0) + 16);
    int k16 = ARG(3) == c->r[8];
    ARG(1) = 0x08A4B96Cu;
    if (k16) {
        *B(ARG(0) + 77) = 0;
        ARG(3) = (uint32_t)S8(ARG(0) + 77);
    }
    ARG(3) = (uint32_t)((int32_t)ARG(3) >> 2) << 2;
    c->r[8] = *B(ARG(0) + 11);
    ARG(1) = ARG(3) + ARG(1);
    ARG(1) = *W(ARG(1));
    ARG(1) = c->r[8] != 0 ? ARG(2) + ARG(1) : ARG(2) - ARG(1);
    *W(ARG(0) + 16) = ARG(1);
    f_08861848(c);
    frame_out_tails468(c);
}



void f_08821368(Cpu *c);
void f_08822F54(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);

static void frame_s0_out_tails469(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): until bit 7 of +75 is set 0x08861848; then +7 one up, a new object 0x08822F54 (0x19, 0)
 * owned by it (+88, its +44 holding it) with +0x53 = 2, +337 (+86) and +164; then +0x52 a count from
 * the byte list at 0x08A8DCB8 by the low bits of 0x08821368, +0x53 cleared and 0x0886163C (fighter,
 * that count + 0x31) (s0 kept, 0x20 frame). */
SFA_FUNC(0896ACA8, spawn_19_count_dcb8) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; f_08861848(c);
        frame_s0_out_tails469(c);
        return;
    }
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    ARG(0) = 0x19;
    c->r[5] = 0; f_08822F54(c);
    ARG(0) = c->r[2];
    c->r[5] = ARG(0) + 0x52;
    if (ARG(0) != 0) {
        *W(ARG(0) + 88) = c->r[16];
        c->r[6] = 2;
        c->r[5] += 1;
        *B(c->r[5]) = 2;
        *W(c->r[16] + 44) = ARG(0);
        *H(ARG(0) + 86) = (uint16_t)S8(c->r[16] + 337);
        c->r[5] = *W(c->r[16] + 164);
        *W(ARG(0) + 164) = c->r[5];
    }
    f_08821368(c);
    c->r[5] = c->r[16] + 0x52;
    *B(c->r[5]) = (uint8_t)S8((c->r[2] & 0xF) + 0x08A8DCB8u);
    ARG(0) = c->r[5] + 1;
    *B(ARG(0)) = 0;
    c->r[5] = (((uint32_t)S8(c->r[5]) + 0x31) & 0xFFFF);
    ARG(0) = c->r[16]; f_0886163C(c);
    frame_s0_out_tails469(c);
}



void f_0880AEA8(Cpu *c);
void f_08822EAC(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_08870140(Cpu *c);

static void frame_out_tails470(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails470(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* Two copies: the fighter (a0): at step 0 +7 = 1, +11 = +697 and 0x0886163C (fighter, 0); at step 1,
 * with no pause (+36 and +28 of 0x092E1228 clear) +7 = 2, +82 = 0x3C and 0x0886163C (fighter, the move),
 * else 0x08861848; at step 2 +82 counts down and at zero sets the fighter's bit (+337) in +11 of
 * 0x092E1228, then 0x08861848 (0x20 frame). */
static void wait_then_mark_bit_at(Cpu *c, uint32_t move, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] = 1;
    if (c->r[5] == 0) {
        c->r[5] = 1;
        c->r[6] = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 7) = 1;
        *B(ARG(0) + 11) = (uint8_t)c->r[6];
        c->r[5] = 0; c->r[31] = b[0]; f_0886163C(c);
        frame_out_tails470(c);
        return;
    }
    c->r[7] = 2;
    if (c->r[5] == c->r[6]) {
        c->r[6] = 0x092E1228u;
        c->r[7] = (uint32_t)S8(c->r[6] + 36);
        if (c->r[7] == 0) {
            c->r[6] = (uint32_t)S8(c->r[6] + 28);
            c->r[5] += 1;
            if (c->r[6] == 0) {
                c->r[6] = 0x3C;
                *B(ARG(0) + 7) = (uint8_t)c->r[5];
                *H(ARG(0) + 82) = 0x3C;
                c->r[5] = move; c->r[31] = b[2]; f_0886163C(c);
                frame_out_tails470(c);
                return;
            }
        }
        c->r[31] = b[1]; f_08861848(c);
        frame_out_tails470(c);
        return;
    }
    if (c->r[5] != c->r[7]) { frame_out_tails470(c); return; }
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    int zero = c->r[5] == 0;
    c->r[5] -= 1;
    if (!zero) {
        c->r[7] = c->r[5] << 16;
        *H(ARG(0) + 82) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
        int left = c->r[5] != 0;
        c->r[7] = 0x092E0000u;
        if (!left) {
            c->r[5] = (uint32_t)S8(ARG(0) + 337);
            c->r[7] += 0x1228;
            c->r[8] = (uint32_t)S8(c->r[7] + 11);
            c->r[5] = c->r[6] << (c->r[5] & 31);
            c->r[5] |= c->r[8];
            *B(c->r[7] + 11) = (uint8_t)c->r[5];
        }
    }
    c->r[31] = b[3]; f_08861848(c);
    frame_out_tails470(c);
}

/* (fighter): +74 = 1 when +760 is set and +373 clear; 0x08861848; at +77 (cleared) a new object
 * 0x08822EAC (0x27, 0) owned by it (+88) with look +0x52 + 4, its +82, +337 (+86) and +164, the count
 * +0x53 one up, and the fighter's bit (+337) set in +11 of 0x092E1228 (s0 kept, 0x20 frame). */
SFA_FUNC(0896AD78, spawn_27_mark_bit) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        int none = *H(c->r[16] + 760) == 0;
        ARG(0) = 1;
        if (!none) *B(c->r[16] + 74) = 1;
    }
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { frame_s0_out_tails470(c); return; }
    *B(c->r[16] + 77) = 0;
    ARG(0) = 0x27;
    c->r[5] = 0; f_08822EAC(c);
    ARG(0) = c->r[2];
    c->r[5] = c->r[16] + 0x52;
    if (ARG(0) != 0) {
        c->r[6] = (uint32_t)S8(c->r[5]) + 4;
        c->r[5] += 1;
        *B(ARG(0) + 3) = (uint8_t)c->r[6];
        c->r[6] = (uint32_t)S16(c->r[16] + 82);
        *W(ARG(0) + 88) = c->r[16];
        *H(ARG(0) + 82) = (uint16_t)c->r[6];
        c->r[6] = (uint32_t)S8(c->r[5]) + 1;
        *B(c->r[5]) = (uint8_t)c->r[6];
        *H(ARG(0) + 86) = (uint16_t)S8(c->r[16] + 337);
        c->r[5] = *W(c->r[16] + 164);
        *W(ARG(0) + 164) = c->r[5];
    }
    ARG(0) = 1u << ((uint32_t)S8(c->r[16] + 337) & 31);
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[5] + 11);
    ARG(0) |= c->r[6];
    *B(c->r[5] + 11) = (uint8_t)ARG(0);
    frame_s0_out_tails470(c);
}

/* (fighter): at step 0 +7 = 1, +82 = 0x3C, +11 = +697 and 0x0886163C (fighter, 0); at step 1, with no
 * pause (+36 and +28 of 0x092E1228 clear) +7 = 2 and 0x0886163C (fighter, 0x24), else 0x08861848; later
 * +82 counts down and at zero sets the fighter's bit (+337) in +11 of 0x092E1228, then 0x08861848 (0x20
 * frame). */
SFA_FUNC(0897212C, wait_3c_then_24_mark_bit) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    ARG(2) = 1;
    if (ARG(1) == 0) {
        *B(ARG(0) + 7) = 1;
        ARG(2) = 0x3C;
        ARG(1) = (uint32_t)S8(ARG(0) + 697);
        *H(ARG(0) + 82) = 0x3C;
        *B(ARG(0) + 11) = (uint8_t)ARG(1);
        ARG(1) = 0; f_0886163C(c);
        frame_out_tails470(c);
        return;
    }
    if (ARG(1) == ARG(2)) {
        ARG(2) = 0x092E1228u;
        ARG(3) = (uint32_t)S8(ARG(2) + 36);
        if (ARG(3) != 0) { f_08861848(c); frame_out_tails470(c); return; }
        ARG(2) = (uint32_t)S8(ARG(2) + 28);
        ARG(1) += 1;
        if (ARG(2) != 0) { f_08861848(c); frame_out_tails470(c); return; }
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        ARG(1) = 0x24; f_0886163C(c);
        frame_out_tails470(c);
        return;
    }
    ARG(1) = (uint32_t)S16(ARG(0) + 82);
    int zero = ARG(1) == 0;
    ARG(1) -= 1;
    if (!zero) {
        ARG(3) = ARG(1) << 16;
        *H(ARG(0) + 82) = (uint16_t)ARG(1);
        ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
        int left = ARG(1) != 0;
        ARG(3) = 0x092E0000u;
        if (!left) {
            ARG(1) = (uint32_t)S8(ARG(0) + 337);
            ARG(3) += 0x1228;
            c->r[8] = (uint32_t)S8(ARG(3) + 11);
            ARG(1) = ARG(2) << (ARG(1) & 31);
            ARG(1) |= c->r[8];
            *B(ARG(3) + 11) = (uint8_t)ARG(1);
        }
    }
    f_08861848(c);
    frame_out_tails470(c);
}

/* (fighter): the wait with the move 0x23. */
SFA_FUNC(0899DC58, wait_then_mark_bit_23) {
    static const uint32_t b[4] = { 0x0899DC84u, 0x0899DCC0u, 0x0899DCE0u, 0x0899DD34u };
    wait_then_mark_bit_at(c, 0x23, b);
}

/* (fighter): the wait with the move 0x24. */
SFA_FUNC(0899DD40, wait_then_mark_bit_24) {
    static const uint32_t b[4] = { 0x0899DD6Cu, 0x0899DDA8u, 0x0899DDC8u, 0x0899DE1Cu };
    wait_then_mark_bit_at(c, 0x24, b);
}

/* (fighter): its palette by 0x0880AEA8 (0, the side's (+337) palette base at 0x092D9E00 plus +376 rows
 * of 0x100, or of 0xA0 unless +338 is 0x29, 0, +13, 2), then 0x08870140 (fighter, n, 0x801F) for 4 and 5
 * (at 0x29), else 3 and 4 too with +593 at least 2 (s0, s1 kept, 0x30 frame). */
SFA_FUNC(0886F42C, palette_by_376_0140) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 337) << 2;
    c->r[5] = 0x092D9E00u;
    c->r[7] = (uint32_t)S8(c->r[16] + 338);
    c->r[6] = *W(ARG(0) + c->r[5]);
    c->r[5] = (uint32_t)S8(c->r[16] + 376);
    c->r[8] = 0x29;
    ARG(0) = *B(c->r[16] + 13);
    *W(c->r[29] + 36) = c->r[17];
    *W(c->r[29] + 40) = c->r[31];
    c->r[17] = 0x801F;
    if (c->r[7] == c->r[8]) {
        c->r[5] <<= 8;
        c->r[7] = ARG(0);
        c->r[5] = c->r[6] + c->r[5];
        ARG(0) = 0;
        c->r[6] = 0;
        c->r[8] = 2; f_0880AEA8(c);
        ARG(0) = c->r[16];
        c->r[5] = 4;
        c->r[6] = c->r[17]; f_08870140(c);
        ARG(0) = c->r[16];
        c->r[5] = 5;
        c->r[6] = c->r[17]; f_08870140(c);
    } else {
        c->r[7] = ARG(0);
        ARG(0) = c->r[5] << 7;
        c->r[5] <<= 5;
        c->r[5] = c->r[6] + ARG(0) + c->r[5];
        ARG(0) = 0;
        c->r[6] = 0;
        c->r[8] = 2; f_0880AEA8(c);
        ARG(0) = c->r[16];
        c->r[5] = 3;
        c->r[6] = c->r[17]; f_08870140(c);
        ARG(0) = (int32_t)S8(c->r[16] + 593) < 2;
        int few = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!few) {
            c->r[5] = 4;
            c->r[6] = c->r[17]; f_08870140(c);
        }
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}



void f_08861674(Cpu *c);
void f_08863114(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886D678(Cpu *c);

static void tail_s0_s1_tails471(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): at step 0 +7 = 1, +11 = +697, +235 = 1, 0x08863114, 0x0886CA2C (fighter, +194) and the move
 * +194 * 2 by 0x08861674, one more when +373 is set or +386 is not 1 and the side's half at 0x08A4B93E is
 * below +508, else when bit 0 of +290 is clear; later 0x0886D678 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(088FCAC0, start_move_by_b93e_or_d678) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[17] != 0) {
        ARG(0) = c->r[16]; f_0886D678(c);
        tail_s0_s1_tails471(c);
        return;
    }
    ARG(0) = c->r[17] + 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[17] = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = 1;
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = (uint32_t)S8(c->r[16] + 373);
    uint32_t move = (c->r[5] << 1) & 0xFFFF;
    uint32_t ra;
    if (c->r[6] != 0 || (uint32_t)S8(c->r[16] + 386) != c->r[17]) {
        c->r[5] = (uint32_t)S16(c->r[5] * 2 + 0x08A4B93Eu);
        c->r[6] = (uint32_t)S16(c->r[16] + 508);
        if ((int32_t)c->r[5] < (int32_t)c->r[6]) move = (move + 1) & 0xFFFF;
        ra = 0x088FCB98u;
    } else {
        c->r[6] = 0x08A50000u;
        if ((*H(c->r[16] + 290) & 1) == 0) { move = (move + 1) & 0xFFFF; ra = 0x088FCB58u; }
        else ra = 0x088FCB44u;
    }
    c->r[5] = move;
    ARG(0) = c->r[16]; c->r[31] = ra; f_08861674(c);
    tail_s0_s1_tails471(c);
}


void f_0880AEA8(Cpu *c);
void f_08837098(Cpu *c);
void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08863114(Cpu *c);
void f_08863A50(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886D678(Cpu *c);
void f_088D34F4(Cpu *c);
void f_088D3A64(Cpu *c);
void f_089B7590(Cpu *c);

static void frame_s0_out_tails475(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails475(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): at step 0 the next step, faces +697, +235 set, 0x08863114, 0x0886CA2C (+194) and
 * 0x08861674 with +194 * 2 (0x1E at +194 2 with pad +290 bit 2), one on with +386 at 1 (no +373)
 * when +290 bit 1 is clear, else when the +194 half of 0x08A9AD7E is under +508; later steps
 * 0x0886D678. */
SFA_FUNC(0899A9B8, attack_by_ad7e) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[17] != 0) {
        f_0886D678(c);
        tail_s0_s1_tails475(c);
        return;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 7) = 1;
    c->r[17] = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = 1;
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = (uint32_t)S8(c->r[16] + 373);
    ARG(0) = (c->r[5] << 1) & 0xFFFF;
    int by_508 = c->r[6] != 0;
    if (!by_508) {
        if (c->r[5] == 2 && (*H(c->r[16] + 290) & 2)) {
            ARG(0) = c->r[16]; c->r[5] = 0x1E;
            f_08861674(c);
            tail_s0_s1_tails475(c);
            return;
        }
        c->r[6] = (uint32_t)S8(c->r[16] + 386);
        by_508 = c->r[6] != c->r[17];
    }
    if (by_508) {
        c->r[6] = 0x08A9AD7Eu;
        c->r[5] = (int32_t)(uint32_t)S16(c->r[5] + c->r[5] + c->r[6]) < (int32_t)(uint32_t)S16(c->r[16] + 508);
        if (c->r[5] != 0) ARG(0) = (ARG(0) + 1) & 0xFFFF;
        c->r[5] = ARG(0);
        ARG(0) = c->r[16]; f_08861674(c);
    } else {
        c->r[5] = *H(c->r[16] + 290) & 1;
        if (c->r[5] == 0) {
            c->r[5] = (ARG(0) + 1) & 0xFFFF;
            ARG(0) = c->r[16]; f_08861674(c);
        } else {
            c->r[5] = ARG(0);
            ARG(0) = c->r[16]; f_08861674(c);
        }
    }
    tail_s0_s1_tails475(c);
}

/* (fighter, slot, row): the fighter's palette row (its side's +337 table at 0x092D9E00, the +376
 * colour's 160-byte block, or 256 for character 0x29) lightened by 4 in each channel (kept to 31) into
 * 16 halves on the stack (the first 0) and loaded by 0x0880AEA8 at +13 + slot (0x50 frame, ra at
 * +64). */
SFA_FUNC(08870198, lighten_palette_row) {
    c->r[29] -= 0x50;
    ARG(3) = (uint32_t)S8(ARG(0) + 337) << 2;
    c->r[9] = (uint32_t)S8(ARG(0) + 338);
    c->r[8] = *W(ARG(3) + 0x092D9E00u);
    ARG(2) &= 0xFF;
    ARG(3) = (uint32_t)S8(ARG(0) + 376);
    ARG(1) &= 0xFF;
    c->r[10] = 0x29;
    ARG(2) <<= 5;
    *W(c->r[29] + 64) = c->r[31];
    ARG(0) = *B(ARG(0) + 13);
    if (c->r[9] == c->r[10]) ARG(2) = c->r[8] + (ARG(3) << 8) + ARG(2);
    else ARG(2) = c->r[8] + (ARG(3) << 7) + (ARG(3) << 5) + ARG(2);
    c->r[10] = ARG(2) + 2;
    *H(c->r[29] + 32) = 0;
    ARG(2) = c->r[10];
    ARG(3) = c->r[29] + 2;
    for (c->r[9] = 1; (int32_t)c->r[9] < 16; c->r[9]++) {
        c->r[8] = *H(c->r[10]);
        c->r[10] = ARG(2) + 2;
        c->r[11] = (((c->r[8] & 0x7C00) >> 10) & 0xFFFF) + 4;
        ARG(2) = c->r[10];
        c->r[3] = (int32_t)c->r[11] < 31;
        c->r[2] = c->r[3] != 0 ? c->r[11] & 0xFFFF : 0x1F;
        c->r[3] = (((c->r[8] & 0x3E0) >> 5) & 0xFFFF) + 4;
        c->r[2] = (c->r[2] << 10) & 0xFFFF;
        c->r[12] = (int32_t)c->r[3] < 31;
        c->r[11] = c->r[12] != 0 ? c->r[3] & 0xFFFF : 0x1F;
        c->r[8] = (c->r[8] & 0x1F) + 4;
        c->r[3] = (c->r[11] << 5) & 0xFFFF;
        c->r[12] = (int32_t)c->r[8] < 31;
        c->r[11] = c->r[12] != 0 ? c->r[8] & 0xFFFF : 0x1F;
        c->r[8] = c->r[3] | c->r[11];
        c->r[11] = c->r[2] | 0x8000;
        c->r[8] |= c->r[11];
        *H(ARG(3) + 32) = (uint16_t)c->r[8];
        ARG(3) += 2;
    }
    c->r[8] = 0;
    ARG(3) = ARG(0) + ARG(1);
    ARG(1) = c->r[29] + 0x20;
    ARG(0) = 0; ARG(2) = 0; c->r[8] = 1;
    f_0880AEA8(c);
    c->r[31] = *W(c->r[29] + 64);
    c->r[29] += 0x50;
}

/* (fighter): faces right when +238 is 1; by +194 (0: the next step with 0x1D; 1 and 2: 0x088D34F4 (4)
 * with step 4 and 0x19, or without +193 step 6 and 0x1B; others nothing), then 0x08837098 and +262
 * set. */
SFA_FUNC(089BE138, attack_by_194_d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 238);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 11) = c->r[5] == c->r[17] ? 1 : 0;
    int air = S8(c->r[16] + 193) != 0;
    int32_t k = (int32_t)ARG(0);
    if (k == 0) {
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        ARG(0) = c->r[16]; c->r[5] = 0x1D;
        c->r[31] = air ? 0x089BE1A0u : 0x089BE22Cu; f_088616EC(c);
    } else if (k == 1 || k == 2) {
        *B(c->r[16] + 7) = air ? 4 : 6;
        ARG(0) = c->r[16]; c->r[5] = 4;
        c->r[31] = air ? (k == 1 ? 0x089BE1F0u : 0x089BE1C8u) : (k == 1 ? 0x089BE260u : 0x089BE284u);
        f_088D34F4(c);
        ARG(0) = c->r[16]; c->r[5] = air ? 0x19 : 0x1B;
        c->r[31] = air ? (k == 1 ? 0x089BE1FCu : 0x089BE1D4u) : (k == 1 ? 0x089BE26Cu : 0x089BE290u);
        f_088616EC(c);
    } else if (k > 0) {
        c->r[5] = 0;
    }
    ARG(0) = c->r[16]; f_08837098(c);
    *B(c->r[16] + 262) = (uint8_t)c->r[17];
    tail_s0_s1_tails475(c);
}

/* (fighter): step 3 with +235 set, 0x08863A50, 0x0886CA2C (+194), 0x089B7590, then 0x088D3A64 with the
 * attack for +194 0..2: 0x12.. standing, 0x15.. with +193, 0x18.. in the air (+78), 0x1B.. both. */
SFA_FUNC(089B76F0, attack_by_194_e) {
    static const uint8_t base[4] = { 0x12, 0x15, 0x18, 0x1B };
    static const uint32_t ra[4][3] = {
        { 0x089B775Cu, 0x089B7790u, 0x089B7780u }, { 0x089B77B0u, 0x089B77E4u, 0x089B77D4u },
        { 0x089B780Cu, 0x089B7840u, 0x089B7830u }, { 0x089B7860u, 0x089B7890u, 0x089B78A0u } };
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 7) = 3;
    *W(c->r[29] + 20) = c->r[31];
    f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 235) = 1;
    ARG(0) = c->r[16]; f_0886CA2C(c);
    ARG(0) = c->r[16]; f_089B7590(c);
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    int row = (c->r[6] != 0 ? 2 : 0) + (ARG(0) != 0 ? 1 : 0);
    int32_t k = (int32_t)c->r[5];
    ARG(0) = c->r[16];
    if (k >= 0 && k <= 2) {
        c->r[5] = base[row] + (uint32_t)k;
        c->r[31] = ra[row][k]; f_088D3A64(c);
    }
    frame_s0_out_tails475(c);
}



void f_08821368(Cpu *c);
void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_088D2E04(Cpu *c);
void f_088D3180(Cpu *c);
void f_088D34F4(Cpu *c);
void f_088D3A64(Cpu *c);

static void tail_s0_s1_tails476(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* s1 the move, then on an even roll 0x088D2E04 (s0, anim). */
static void move_with_roll_anim(Cpu *c, uint32_t move, uint32_t ra_roll, uint32_t anim, uint32_t ra_anim) {
    c->r[17] = move;
    c->r[31] = ra_roll; f_08821368(c);
    ARG(0) = c->r[2] & 1;
    int odd = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!odd) {
        c->r[5] = anim;
        c->r[31] = ra_anim; f_088D2E04(c);
        ARG(0) = c->r[16];
    }
}

/* Whether the fighter s0 chooses by its +290 bit 1 (no +373 and +386 the side s1) rather than by its
 * +508 distance. */
static int by_flag_not_distance(Cpu *c) {
    return S8(c->r[16] + 373) == 0 && (uint32_t)S8(c->r[16] + 386) == c->r[17];
}

/* (fighter): the next step, +310 set; rising, a push by +194 (0x10000, 0x18000, 0x20000) on +96 the way
 * it runs (the facing when still) and +108 -0x2000 from 41 up; 0x088D34F4 (4), 0x08837098; then by
 * +194: 0 drops (+828 0x7F, speeds 0 but +100 -0x30000, step 0x15), 1 and 2 are steps 0x1C and 0x1D
 * with +828 2; +262 set. */
SFA_FUNC(089CAAF8, jump_kick_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    c->r[6] = *W(c->r[16] + 100);
    *B(c->r[16] + 310) = 1;
    c->r[5] = 0;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = *W(c->r[16] + 96);
    if ((int32_t)c->r[6] >= 0) {
        c->r[7] = (int32_t)((uint32_t)S16(c->r[16] + 22) - (uint32_t)S16(c->r[16] + 132)) < 41;
        if (c->r[7] == 0) *W(c->r[16] + 108) = 0xFFFFE000u;
        int32_t k = (int32_t)S8(c->r[16] + 194);
        c->r[6] = (uint32_t)k;
        if (k == 0) c->r[5] = 0x10000;
        else if (k == 1) c->r[5] = 0x18000;
        else if (k == 2) c->r[5] = 0x20000;
    }
    if (ARG(0) == 0) ARG(0) = *B(c->r[16] + 11) != 0 ? ARG(0) + c->r[5] : ARG(0) - c->r[5];
    else ARG(0) = (int32_t)ARG(0) >= 0 ? ARG(0) + c->r[5] : ARG(0) - c->r[5];
    *W(c->r[16] + 96) = ARG(0);
    *W(c->r[16] + 104) = 0;
    ARG(0) = c->r[16]; c->r[5] = 4;
    f_088D34F4(c);
    ARG(0) = c->r[16]; f_08837098(c);
    int32_t k = (int32_t)S8(c->r[16] + 194);
    c->r[6] = (uint32_t)k;
    if (k == 0) {
        *W(c->r[16] + 828) = 0x7F;
        *W(c->r[16] + 96) = 0;
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 100) = 0xFFFD0000u;
        *W(c->r[16] + 108) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x15;
        f_088616EC(c);
    } else if (k == 1 || k == 2) {
        *W(c->r[16] + 828) = 2;
        ARG(0) = c->r[16]; c->r[5] = k == 1 ? 0x1C : 0x1D;
        c->r[31] = k == 1 ? 0x089CAC4Cu : 0x089CAC64u; f_088616EC(c);
    } else {
        ARG(0) = k < 0 ? 0x7F : 2;
    }
    *B(c->r[16] + 262) = (uint8_t)c->r[17];
    tail_s0_s1_tails476(c);
}

/* (tail, a0 the step, s0 the fighter, s1 the side): steps 0 / 1 the move (0x20 and +7 3 for +290 bit
 * 2, else 2 / 3 by the flag or +508 under 44, with an even roll's 0x1B), step 2 (+7 2) the move 4 / 5
 * (by the flag or +508 under 58) with an even roll's 0x1B / 9; by 0x088D3A64 (s0, s1 and ra back from
 * +16). */
SFA_FUNC(089CA2D4, pick_move_by_distance_a) {
    if ((int32_t)ARG(0) < 2) {
        ARG(0) = *H(c->r[16] + 290);
        if ((ARG(0) & 2) != 0) {
            c->r[5] = 0x20;
            ARG(0) = c->r[16]; f_088D3A64(c);
            *B(c->r[16] + 7) = 3;
        } else {
            int near = by_flag_not_distance(c) ? (ARG(0) & 1) != 0 : S16(c->r[16] + 508) < 44;
            c->r[5] = near ? 2 : 3;
            ARG(0) = c->r[16]; f_088D3A64(c);
            f_08821368(c);
            ARG(0) = c->r[2] & 1;
            int odd = ARG(0) != 0;
            ARG(0) = c->r[16];
            if (!odd) { c->r[5] = 0x1B; f_088D2E04(c); }
        }
    } else if ((int32_t)ARG(0) < 3) {
        ARG(0) = 2;
        *B(c->r[16] + 7) = 2;
        if (by_flag_not_distance(c)) {
            if ((*H(c->r[16] + 290) & 1) != 0) move_with_roll_anim(c, 4, 0x089CA448u, 0x1B, 0x089CA460u);
            else move_with_roll_anim(c, 5, 0x089CA470u, 9, 0x089CA488u);
        } else {
            if (S16(c->r[16] + 508) < 58) move_with_roll_anim(c, 4, 0x089CA4A8u, 0x1B, 0x089CA4C0u);
            else move_with_roll_anim(c, 5, 0x089CA4D0u, 9, 0x089CA4E8u);
        }
        ARG(0) = c->r[16]; c->r[5] = c->r[17];
        f_088D3A64(c);
    }
    tail_s0_s1_tails476(c);
}

/* (tail, a0 the step, s0 the fighter, s1 the side): steps 0 / 1 the move: for +290 bit 2 a jump
 * (+7 2, +96..+108 the speeds, 0x088D3180) and 0x1E, else 8 / 9 by the flag or +508 under 48 with an
 * even roll's 0x1B / 0xA; step 2 the move 0xA / 0xB (by the flag or +508 under 56) with an even roll's
 * 9; by 0x088D3A64 (s0, s1 and ra back from +16). */
SFA_FUNC(089CA568, pick_move_by_distance_b) {
    if ((int32_t)ARG(0) < 2) {
        ARG(0) = *H(c->r[16] + 290);
        if ((ARG(0) & 2) != 0) {
            *B(c->r[16] + 7) = 2;
            *W(c->r[16] + 96) = 0x36000;
            *W(c->r[16] + 100) = 0x40000;
            *W(c->r[16] + 104) = 0;
            *W(c->r[16] + 108) = 0xFFFFA000u;
            ARG(0) = c->r[16]; f_088D3180(c);
            c->r[17] = 0x1E;
            ARG(0) = c->r[16];
        } else if (by_flag_not_distance(c)) {
            if ((ARG(0) & 1) != 0) move_with_roll_anim(c, 8, 0x089CA668u, 0x1B, 0x089CA680u);
            else move_with_roll_anim(c, 9, 0x089CA690u, 0xA, 0x089CA6A8u);
        } else {
            if (S16(c->r[16] + 508) < 48) move_with_roll_anim(c, 8, 0x089CA6C8u, 0x1B, 0x089CA6E0u);
            else move_with_roll_anim(c, 9, 0x089CA6F0u, 0xA, 0x089CA708u);
        }
        ARG(0) = c->r[16]; c->r[5] = c->r[17];
        f_088D3A64(c);
    } else if ((int32_t)ARG(0) < 3) {
        int near = by_flag_not_distance(c) ? (*H(c->r[16] + 290) & 1) != 0 : S16(c->r[16] + 508) < 56;
        c->r[5] = near ? 0xA : 0xB;
        ARG(0) = c->r[16]; f_088D3A64(c);
        f_08821368(c);
        ARG(0) = c->r[2] & 1;
        int odd = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!odd) { c->r[5] = 9; f_088D2E04(c); }
    }
    tail_s0_s1_tails476(c);
}



void f_08821368(Cpu *c);
void f_08863114(Cpu *c);
void f_08863A50(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_088D2E04(Cpu *c);
void f_088D3A64(Cpu *c);
void f_089CA2D4(Cpu *c);
void f_089CA568(Cpu *c);

static void tail_s0_s1_tails477(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* Whether the fighter s0 chooses by its +290 bit 1 (no +373 and +386 the side s1) rather than by its
 * +508 distance (as in batch 476). */
static int by_flag_not_distance_tails477(Cpu *c) {
    return S8(c->r[16] + 373) == 0 && (uint32_t)S8(c->r[16] + 386) == c->r[17];
}

/* The start shared by 0x089CA274 / 0x089CA508: +7 on, facing +697 (+235), 0x08863114 and the look
 * +194 (0x0886CA2C); r4 its +194 again (s0, s1 and ra kept at +16). */
static void pick_move_start(Cpu *c, uint32_t ra_a, uint32_t ra_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = ra_a; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = ra_b; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
}

/* (fighter): the move pick: +7 on facing +697 with its +194 look; +194 0 the move 0 / 1 by the flag
 * or +508 under 32 (an even-fourth roll's 0xA), 1.. as 0x089CA2D4 (s0, s1 and ra kept at +16). */
SFA_FUNC(089CA274, pick_move_a) {
    pick_move_start(c, 0x089CA2ACu, 0x089CA2B8u);
    if ((int32_t)ARG(0) > 0) { f_089CA2D4(c); return; }
    if ((int32_t)ARG(0) == 0) {
        int near = by_flag_not_distance_tails477(c) ? (*H(c->r[16] + 290) & 1) != 0 : S16(c->r[16] + 508) < 32;
        c->r[17] = near ? 0 : 1;
        f_08821368(c);
        ARG(0) = c->r[2] & 3;
        int skip = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!skip) { c->r[5] = 0xA; f_088D2E04(c); ARG(0) = c->r[16]; }
        c->r[5] = c->r[17];
        f_088D3A64(c);
    }
    tail_s0_s1_tails477(c);
}

/* (fighter): the move pick: +7 on facing +697 with its +194 look; +194 0 the move 6 / 7 by the flag
 * or +508 under 48 (+310 set, an even-fourth roll's 0x18), 1.. as 0x089CA568 (s0, s1 and ra kept at
 * +16). */
SFA_FUNC(089CA508, pick_move_b) {
    pick_move_start(c, 0x089CA540u, 0x089CA54Cu);
    if ((int32_t)ARG(0) > 0) { f_089CA568(c); return; }
    if ((int32_t)ARG(0) == 0) {
        int near = by_flag_not_distance_tails477(c) ? (*H(c->r[16] + 290) & 1) != 0 : S16(c->r[16] + 508) < 48;
        c->r[5] = near ? 6 : 7;
        ARG(0) = c->r[16]; f_088D3A64(c);
        *B(c->r[16] + 310) = (uint8_t)c->r[17];
        f_08821368(c);
        ARG(0) = c->r[2] & 3;
        int skip = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!skip) { c->r[5] = 0x18; f_088D2E04(c); }
    }
    tail_s0_s1_tails477(c);
}

/* (fighter): +7 3 with 0x08863A50, +235 and its +194 look; the move 0x12 + 3 * group + +194 (0..2;
 * the group by +78 and +193 set) by 0x088D3A64, and on an even roll (one in four for look 0) its
 * animation 0x088D2E04 (s0 and ra kept at +16). */
SFA_FUNC(089CA79C, pick_move_by_group) {
    static const uint8_t anim[4][3] = { { 0xA, 8, 9 }, { 0x18, 0xA, 0x1B }, { 8, 0xA, 9 }, { 0x18, 0xA, 0x1B } };
    static const uint32_t base[4] = { 0x089CA82Cu, 0x089CA8ECu, 0x089CA9B4u, 0x089CAA74u };
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 3;
    *B(c->r[16] + 7) = 3;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_08863A50(c);
    ARG(0) = 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 235) = 1;
    ARG(0) = c->r[16]; f_0886CA2C(c);
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    int g = (c->r[6] != 0 ? 2 : 0) + (ARG(0) != 0 ? 1 : 0);
    int32_t k = (int32_t)c->r[5];
    if (k >= 0 && k <= 2) {
        uint32_t ra = base[g] + 0x2C * (uint32_t)k;
        ARG(0) = c->r[16]; c->r[5] = 0x12 + 3 * (uint32_t)g + (uint32_t)k;
        c->r[31] = ra; f_088D3A64(c);
        c->r[31] = ra + 8; f_08821368(c);
        ARG(0) = c->r[2] & (k == 0 ? 3 : 1);
        int skip = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!skip) { c->r[5] = anim[g][k]; c->r[31] = ra + 0x1C; f_088D2E04(c); }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_0880AEA8(Cpu *c);

/* One of a fighter's palettes loaded (0x0880AEA8 (0, the palette, 0, slot, count)). */
static void fighter_palette(Cpu *c, uint32_t pal, uint32_t slot, uint32_t n, uint32_t back) {
    c->r[5] = pal; c->r[7] = slot; ARG(0) = 0; c->r[6] = 0; c->r[8] = n;
    c->r[31] = back; f_0880AEA8(c);
}

/* (fighter, colour): the fighter's palettes reloaded when the colour (+657) changes, from its
 * character data (+416's +128) by its colour index (+376) into slots from its own (+13) + 3: the
 * usual pair at +0x300; character 20 a 0x60-byte set at +0x480 (slot +337 + 0x1B) and +0x4A0;
 * 23 the pair at +0x2E0, 28 at +0x4A0, and 41 four single palettes at +0x600 / +0x780 (slots + 4..7)
 * (by the table at 0x089FEE48; s0..s2 and ra kept at +32, 0x30 frame). */
SFA_FUNC(08870550, fighter_palettes) {
    c->r[29] -= 0x30;
    c->r[6] = *W(ARG(0) + 416);
    *W(c->r[29] + 36) = c->r[17];
    c->r[17] = *W(c->r[6] + 128);
    c->r[5] <<= 24;
    c->r[6] = (uint32_t)S8(ARG(0) + 657);
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> 24);
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 40) = c->r[18];
    *W(c->r[29] + 44) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[6] == c->r[5]) goto out;
    c->r[5] = (uint32_t)S8(c->r[16] + 338);
    c->r[6] = (int32_t)c->r[5] < 20;
    ARG(0) = (uint32_t)S8(c->r[16] + 376);
    if (c->r[6] != 0) goto usual;
    c->r[6] = (int32_t)c->r[5] < 42;
    c->r[5] -= 20;
    if (c->r[6] == 0) goto usual;
    c->r[5] <<= 2;
    c->r[1] = *W(0x08A00000u + c->r[5] - 4536);
    switch (c->r[1]) {
    case 0x088705B4u: {
        ARG(0) <<= 5;
        c->r[7] = (uint32_t)S8(c->r[16] + 337);
        c->r[17] += 0x480;
        fighter_palette(c, c->r[17] + ARG(0) * 3, c->r[7] + 0x1B, 1, 0x088705E0u);
        ARG(0) = (uint32_t)S8(c->r[16] + 376) << 5;
        c->r[7] = *B(c->r[16] + 13);
        ARG(0) = ARG(0) * 3;
        fighter_palette(c, ARG(0) + c->r[17] + 0x20, c->r[7] + 3, 2, 0x08870610u);
        goto out;
    }
    case 0x08870618u:
        fighter_palette(c, c->r[17] + 0x4A0 + (ARG(0) << 6), *B(c->r[16] + 13) + 3, 2, 0x0887063Cu);
        goto out;
    case 0x08870644u:
        fighter_palette(c, c->r[17] + 0x2E0 + (ARG(0) << 6), *B(c->r[16] + 13) + 3, 2, 0x08870668u);
        goto out;
    case 0x08870670u:
        c->r[18] = c->r[17] + 0x600;
        fighter_palette(c, c->r[18] + (ARG(0) << 6), *B(c->r[16] + 13) + 4, 1, 0x08870694u);
        ARG(0) = (uint32_t)S8(c->r[16] + 376) << 6;
        fighter_palette(c, c->r[18] + ARG(0) + 0x20, *B(c->r[16] + 13) + 6, 1, 0x088706BCu);
        ARG(0) = (uint32_t)S8(c->r[16] + 376);
        c->r[17] += 0x780;
        ARG(0) <<= 6;
        fighter_palette(c, c->r[17] + ARG(0), *B(c->r[16] + 13) + 5, 1, 0x088706E4u);
        ARG(0) = (uint32_t)S8(c->r[16] + 376) << 6;
        fighter_palette(c, c->r[17] + ARG(0) + 0x20, *B(c->r[16] + 13) + 7, 1, 0x0887070Cu);
        goto out;
    case 0x08870714u:
        goto usual;
    default:
        rt_bad_jump(c, c->r[1], 0x088705ACu); return;
    }
usual:
    fighter_palette(c, c->r[17] + 0x300 + (ARG(0) << 6), *B(c->r[16] + 13) + 3, 2, 0x08870738u);
out:
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}



void f_08861848(Cpu *c);
void f_088FCAC0(Cpu *c);
void f_088FCBBC(Cpu *c);
void f_0898947C(Cpu *c);
void f_0899A9B8(Cpu *c);
void f_0899AB0C(Cpu *c);

/* Two steps on the same object (s0 kept at +16, ra at +20, 0x20 frame). */
static void two_steps(Cpu *c, void (*f1)(Cpu *), uint32_t b1, void (*f2)(Cpu *), uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f1(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f2(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x0898947C then the fighter's 0x08861848. */
SFA_FUNC(089893F0, step_947c_then_61848) { two_steps(c, f_0898947C, 0x08989404u, f_08861848, 0x0898940Cu); }

/* (fighter): +696 cleared, then 0x088FCBBC when +193 is set, else 0x088FCAC0. */
SFA_FUNC(088FCA84, by_193_clear_696) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 193);
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 696) = 0;
    if (ARG(1) == 0) { f_088FCAC0(c); }
    else { f_088FCBBC(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): +696 cleared, then 0x0899A9B8 while +193 is clear, else 0x0899AB0C. */
SFA_FUNC(0899A97C, by_193_a9b8_ab0c) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 193);
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 696) = 0;
    if (ARG(1) == 0) { f_0899A9B8(c); }
    else { f_0899AB0C(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_08870198(Cpu *c);

/* (fighter): 0x08870198 (fighter, 0, 0), and (fighter, 1, 1) from +593 2 on. */
SFA_FUNC(0886F1F0, both_8198) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = 0;
    *W(c->r[29] + 20) = c->r[31];
    c->r[6] = 0; f_08870198(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 593);
    ARG(0) = (int32_t)ARG(0) < 2;
    int one = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!one) { c->r[5] = 1; c->r[6] = 1; f_08870198(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08822EAC(Cpu *c);
void f_08861848(Cpu *c);
void f_0898947C(Cpu *c);

/* (fighter): first (+7 clear) a child 0x3E (look +692) tied to it (+88); then 0x0898947C and
 * 0x08861848. */
SFA_FUNC(0898941C, first_child_3e) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    int started = ARG(0) != 0;
    ARG(0) += 1;
    if (!started) {
        c->r[5] = (uint32_t)S8(c->r[16] + 692);
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] &= 0xFF;
        ARG(0) = 0x3E; f_08822EAC(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) *W(ARG(0) + 88) = c->r[16];
    }
    ARG(0) = c->r[16]; f_0898947C(c);
    ARG(0) = c->r[16]; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08821330(Cpu *c);
void f_08861848(Cpu *c);
void f_0897FD20(Cpu *c);

/* (obj): 0x0897FD20, then with 0x08821330's +18 64 or more past its own (unsigned 16-bit, under
 * 512) the state (+7) on and its character's bit set in 0x092E1233; then 0x08861848. */
SFA_FUNC(0897A56C, far_mark) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0897FD20(c);
    ARG(0) = c->r[16]; f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    c->r[5] = (uint32_t)S16(c->r[2] + 18);
    ARG(0) = ((ARG(0) - c->r[5] + 0x40) & 0xFFFF);
    ARG(0) = (int32_t)ARG(0) < 512;
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0x092E0000u;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] + 0x1228;
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        c->r[6] = (uint32_t)S8(ARG(0) + 11);
        c->r[7] = 1;
        c->r[5] = c->r[7] << (c->r[5] & 31);
        c->r[5] = c->r[6] | c->r[5];
        *B(ARG(0) + 11) = (uint8_t)c->r[5];
    }
    ARG(0) = c->r[16]; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_0887DD30(Cpu *c);
void f_0897A8B4(Cpu *c);

/* (fighter): its owner (+92) kept at +832; when its move (+296) has +1 set and +10 is clear, +10 0xFF
 * and 0x0887DD30 with itself as owner (restored after); then 0x0897A8B4. */
SFA_FUNC(0897A818, self_owner_dd30) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 296);
    c->r[5] = *W(c->r[16] + 92);
    *W(c->r[29] + 20) = c->r[17];
    ARG(0) = *B(ARG(0) + 1);
    c->r[17] = c->r[16] + 0x334;
    *W(c->r[17] + 12) = c->r[5];
    c->r[5] = *W(c->r[16] + 296);
    c->r[5] = *B(c->r[5] + 1);
    *W(c->r[29] + 24) = c->r[31];
    int has = c->r[5] != 0;
    ARG(0) &= 0xFF;
    if (!has) { ARG(0) = c->r[16]; f_0897A8B4(c); }
    else {
        c->r[5] = *B(c->r[16] + 10);
        int clear = c->r[5] == 0;
        c->r[5] = ARG(0);
        if (!clear) { ARG(0) = c->r[16]; f_0897A8B4(c); }
        else {
            ARG(0) = 0xFF;
            *B(c->r[16] + 10) = (uint8_t)ARG(0);
            *W(c->r[16] + 92) = c->r[16];
            ARG(0) = c->r[16]; f_0887DD30(c);
            c->r[5] = *W(c->r[17] + 12);
            ARG(0) = c->r[16];
            *W(c->r[16] + 92) = c->r[5];
            f_0897A8B4(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_08978AD8(Cpu *c);

/* (fighter): state 0: on, +82 60, facing from +697, 0x0886163C (0); state 1: once the round is
 * running and not over (0x092E124C/0x092E1244 clear) state 2, 0x08978AD8 (0) and 0x0886163C (0x25);
 * later the +82 count, at its end its bit (+337) set in 0x092E1233; else 0x08861848. */
SFA_FUNC(08972218, wait_round_flag) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1;
    if (ARG(0) == 0) {
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] = 0x3C;
        ARG(0) = (uint32_t)S8(c->r[16] + 697);
        *H(c->r[16] + 82) = (uint16_t)c->r[5];
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0; f_0886163C(c);
        goto done;
    }
    if (ARG(0) == c->r[5]) {
        c->r[5] = 0x092E1228u;
        c->r[6] = (uint32_t)S8(c->r[5] + 36);
        if (c->r[6] != 0) { ARG(0) = c->r[16]; f_08861848(c); goto done; }
        c->r[5] = (uint32_t)S8(c->r[5] + 28);
        int over = c->r[5] != 0;
        ARG(0) += 1;
        if (over) { ARG(0) = c->r[16]; f_08861848(c); goto done; }
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0; f_08978AD8(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x25; f_0886163C(c);
        goto done;
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    {
        int zero = ARG(0) == 0;
        ARG(0) -= 1;
        if (!zero) {
            c->r[6] = ARG(0) << 16;
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
            int left = ARG(0) != 0;
            c->r[6] = 0x092E0000u;
            if (!left) {
                ARG(0) = (uint32_t)S8(c->r[16] + 337);
                c->r[6] = 0x092E1228u;
                c->r[7] = (uint32_t)S8(c->r[6] + 11);
                ARG(0) = c->r[5] << (ARG(0) & 31);
                ARG(0) = c->r[7] | ARG(0);
                *B(c->r[6] + 11) = (uint8_t)ARG(0);
            }
        }
    }
    ARG(0) = c->r[16]; f_08861848(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}


void f_08821330(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_08978AD8(Cpu *c);

/* (fighter): state 0: on, +82 60, facing from +697 then toward the 0x08821330 side (within 192),
 * 0x0886163C (0); state 1: once the round is running and not over state 2, 0x08978AD8 (1) and
 * 0x0886163C (0x26); later the +82 count, at its end its bit (+337) set in 0x092E1233; else
 * 0x08861848. */
SFA_FUNC(08972314, wait_round_flag_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1;
    if (ARG(0) == 0) {
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] = 0x3C;
        ARG(0) = (uint32_t)S8(c->r[16] + 697);
        *H(c->r[16] + 82) = (uint16_t)c->r[5];
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; f_08821330(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        c->r[5] = (uint32_t)S16(c->r[2] + 18);
        ARG(0) -= c->r[5];
        ARG(0) = (int32_t)ARG(0) < 192;
        int near = ARG(0) != 0;
        ARG(0) = 1;
        *B(c->r[16] + 11) = near ? (uint8_t)ARG(0) : 0;
        ARG(0) = c->r[16];
        c->r[5] = 0; f_0886163C(c);
        goto done;
    }
    if (ARG(0) == c->r[5]) {
        c->r[5] = 0x092E1228u;
        c->r[6] = (uint32_t)S8(c->r[5] + 36);
        if (c->r[6] != 0) { ARG(0) = c->r[16]; f_08861848(c); goto done; }
        c->r[5] = (uint32_t)S8(c->r[5] + 28);
        int over = c->r[5] != 0;
        ARG(0) += 1;
        if (over) { ARG(0) = c->r[16]; f_08861848(c); goto done; }
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 1; f_08978AD8(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x26; f_0886163C(c);
        goto done;
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    {
        int zero = ARG(0) == 0;
        ARG(0) -= 1;
        if (!zero) {
            c->r[6] = ARG(0) << 16;
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
            int left = ARG(0) != 0;
            c->r[6] = 0x092E0000u;
            if (!left) {
                ARG(0) = (uint32_t)S8(c->r[16] + 337);
                c->r[6] = 0x092E1228u;
                c->r[7] = (uint32_t)S8(c->r[6] + 11);
                ARG(0) = c->r[5] << (ARG(0) & 31);
                ARG(0) = c->r[7] | ARG(0);
                *B(c->r[6] + 11) = (uint8_t)ARG(0);
            }
        }
    }
    ARG(0) = c->r[16]; f_08861848(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08861674(Cpu *c);
void f_08863114(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_088FCD78(Cpu *c);
void f_088FCDD8(Cpu *c);
void f_088FCF7C(Cpu *c);

/* (fighter): the state (+7) on, facing from +697, +235 set, 0x08863114, 0x0886CA2C (+194); with
 * +290 bits 0..1: level 0 and +386 negative 0x088FCF7C, level 1 0x088FCD78, level 2 0x088FCDD8;
 * else move +194 * 2 + 6 (+1 when, with +373 or +386 not 1, the 0x08A4B964 entry is below +508)
 * by 0x08861674. */
SFA_FUNC(088FCBF0, pick_by_level_bits) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = (uint8_t)c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 386);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    if ((int32_t)ARG(0) < 0 && c->r[5] == 0) {
        c->r[6] = *H(c->r[16] + 290) & 3;
        if (c->r[6] != 0) { ARG(0) = c->r[16]; f_088FCF7C(c); goto done; }
    }
    c->r[6] = 2;
    if (c->r[5] == c->r[17]) {
        c->r[6] = *H(c->r[16] + 290) & 3;
        if (c->r[6] != 0) { ARG(0) = c->r[16]; f_088FCD78(c); goto done; }
        c->r[6] = 2;
    }
    if (c->r[5] == c->r[6]) {
        c->r[6] = *H(c->r[16] + 290) & 3;
        if (c->r[6] != 0) { ARG(0) = c->r[16]; f_088FCDD8(c); goto done; }
    }
    c->r[6] = c->r[5] << 1;
    c->r[6] += 6;
    c->r[7] = (uint32_t)S8(c->r[16] + 373);
    c->r[6] &= 0xFFFF;
    if (c->r[7] == 0) {
        int one = ARG(0) == c->r[17];
        ARG(0) = c->r[16];
        if (one) { c->r[5] = c->r[6]; f_08861674(c); goto done; }
    }
    ARG(0) = c->r[5] + c->r[5];
    c->r[5] = 0x08A4B964u;
    ARG(0) += c->r[5];
    ARG(0) = (uint32_t)S16(ARG(0));
    c->r[5] = (uint32_t)S16(c->r[16] + 508);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) c->r[6] = (c->r[6] + 1) & 0xFFFF;
    ARG(0) = c->r[16];
    c->r[5] = c->r[6]; f_08861674(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_08821330(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_08979D80(Cpu *c);

/* The 0894DD64 grab-flag set: 0x092E1233 gets the side's (+337) bit. */
static void side_flag_set(Cpu *c) {
    ARG(0) = (uint32_t)S8(c->r[16] + 337);
    c->r[6] = 0x092E1228u;
    c->r[7] = (uint32_t)S8(c->r[6] + 11);
    ARG(0) = c->r[5] << (ARG(0) & 31);
    ARG(0) = c->r[7] | ARG(0);
    *B(c->r[6] + 11) = (uint8_t)ARG(0);
}

/* (a): by step +7: 0 the start (+82 60, +11 from +697 and toward the 0x08821330 target under
 * 192 away, 0x0886163C 0); 1 with the pause flags (0x092E124C/0x092E1244) 0x08861848, else on,
 * 0x08979D80 and 0x0886163C (0x27); 2 0x08861848; 3 on, +591 1, the 3-pixel walk (+96 by +11)
 * and 0x0886163C (0x40); 4 the +82 count (at 0 the side's 0x092E1233 bit), 0x08861848 and with
 * +77 on and turned (+11 flipped, +16 by +96); else the count, +16 by +96 and the walk stopped
 * past 0x280 of the target, 0x08861848. */
SFA_FUNC(0897243C, walk_turn_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1;
    if (ARG(0) == 0) {
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] = 0x3C;
        ARG(0) = (uint32_t)S8(c->r[16] + 697);
        *H(c->r[16] + 82) = 0x3C;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; f_08821330(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        c->r[5] = (uint32_t)S16(c->r[2] + 18);
        ARG(0) = (int32_t)(ARG(0) - c->r[5]) < 192;
        int near_ = ARG(0) != 0;
        ARG(0) = 1;
        *B(c->r[16] + 11) = near_ ? 1 : 0;
        ARG(0) = c->r[16];
        c->r[5] = 0; f_0886163C(c);
        goto out;
    }
    c->r[6] = 2;
    if (ARG(0) == c->r[5]) {
        c->r[5] = 0x092E1228u;
        c->r[6] = (uint32_t)S8(c->r[5] + 36);
        if (c->r[6] != 0) { ARG(0) = c->r[16]; f_08861848(c); goto out; }
        c->r[5] = (uint32_t)S8(c->r[5] + 28);
        ARG(0) += 1;
        if (c->r[5] != 0) { ARG(0) = c->r[16]; f_08861848(c); goto out; }
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; f_08979D80(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x27; f_0886163C(c);
        goto out;
    }
    {
        int other = ARG(0) != c->r[6];
        c->r[6] = 3;
        if (!other) { ARG(0) = c->r[16]; f_08861848(c); goto out; }
    }
    {
        int other = ARG(0) != c->r[6];
        c->r[6] = ARG(0);
        if (!other) {
            ARG(0) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = *B(c->r[16] + 11);
            *B(c->r[16] + 591) = (uint8_t)c->r[5];
            ARG(0) = ARG(0) != 0 ? 0xFFFD0000u : 0x30000u;
            *W(c->r[16] + 96) = ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x40; f_0886163C(c);
            goto out;
        }
    }
    c->r[7] = 4;
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    {
        int four = c->r[6] == c->r[7];
        int zero = ARG(0) == 0;
        ARG(0) -= 1;
        if (!zero) {
            c->r[6] = ARG(0) << 16;
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
            int left = ARG(0) != 0;
            c->r[6] = 0x092E0000u;
            if (!left) side_flag_set(c);
        }
        if (four) {
            ARG(0) = c->r[16]; f_08861848(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 77);
            if (ARG(0) == 0) goto out;
            ARG(0) = *B(c->r[16] + 7);
            c->r[5] = *B(c->r[16] + 11);
            ARG(0) += 1;
            c->r[6] = *W(c->r[16] + 16);
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[5] ^ 1;
            c->r[5] = *W(c->r[16] + 96);
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
            ARG(0) = c->r[6] + c->r[5];
            *W(c->r[16] + 16) = ARG(0);
            goto out;
        }
    }
    c->r[5] = *W(c->r[16] + 16);
    c->r[6] = *W(c->r[16] + 96);
    ARG(0) = c->r[16];
    c->r[5] += c->r[6];
    *W(c->r[16] + 16) = c->r[5]; f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    c->r[5] = (uint32_t)S16(c->r[2] + 18);
    ARG(0) = (int32_t)(ARG(0) - c->r[5] + 0x100) < 896;
    if (ARG(0) == 0) *W(c->r[16] + 96) = 0;
    ARG(0) = c->r[16]; f_08861848(c);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_088FCA84(Cpu *c);
void f_088FD0EC(Cpu *c);
void f_0899A97C(Cpu *c);
void f_0899AE24(Cpu *c);

/* One of two routines on x (a0) in a fresh 0x20 frame with ra at +16: `b` when take_b, else
 * `a`. */
static void ra20_pick(Cpu *c, int take_b, void (*a)(Cpu *), uint32_t ra_a, void (*b)(Cpu *), uint32_t ra_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    if (take_b) { c->r[31] = ra_b; b(c); }
    else { c->r[31] = ra_a; a(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (x): a step pair picked by x's flag: +192 (set: the first), +193 (with +696 set to 0 or 1),
 * +7, +5. */
SFA_FUNC(088FCA48, pick_192_fd0ec) {
    ARG(1) = (uint32_t)S8(ARG(0) + 192);
    ra20_pick(c, ARG(1) == 0, f_088FD0EC, 0x088FCA64u, f_088FCA84, 0x088FCA78u);
}

SFA_FUNC(0899A940, pick_192_ae24) {
    ARG(1) = (uint32_t)S8(ARG(0) + 192);
    ra20_pick(c, ARG(1) == 0, f_0899AE24, 0x0899A95Cu, f_0899A97C, 0x0899A970u);
}



void f_08863A50(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_088D3A64(Cpu *c);
void f_089B9114(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x, code, ra): a hit reaction's action 0x088D3A64 (x, code). */
static void react_action(Cpu *c, uint32_t x, uint32_t code, uint32_t ra) {
    ARG(0) = x; c->r[5] = code; c->r[31] = ra; f_088D3A64(c);
}

/* (x): a landed hit's reaction (step 3). The 2P side holding the +491 bit 8 takes the special
 * start 0x089B9114 instead. Else 0x08863A50 and 0x0886CA2C (+194, +235 1) run and the reaction
 * comes from the air state +78, the crouch +193 and the strength +194 (0..2):
 *   standing 0x12 / 0x13 / 0x14 (0x1E for the +290 bit 4 on a medium hit),
 *   crouching 0x15 / 0x16 / 0x17,
 *   in the air 0x18 / 0x19 / 0x1A (0x1E with +96 halved for the +290 bit 4), and
 *   crouching in the air 0x1B / 0x1C / 0x1D. */
SFA_FUNC(089BDEF0, hit_reaction_pick) {
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    uint32_t x = frame_x_in(c);
    if (c->r[5] != 0 && (S8(x + 491) & 8)) { call_x(c, x, f_089B9114, 0x089BDF5Cu); goto out; }
    *B(x + 7) = 3;
    call_x(c, x, f_08863A50, 0x089BDF28u);
    c->r[5] = (uint32_t)S8(x + 194);
    *B(x + 235) = 1;
    call_x(c, x, f_0886CA2C, 0x089BDF3Cu);
    c->r[6] = (uint32_t)S8(x + 78);
    int32_t s = S8(x + 194);
    c->r[5] = (uint32_t)s;
    int crouch = S8(x + 193) != 0;
    ARG(0) = x;
    if (s < 0 || s > 2) goto out;
    if (c->r[6] == 0) {
        if (!crouch) {
            static const uint32_t ra[3] = { 0x089BDF8Cu, 0x089BDFE0u, 0x089BDFACu };
            if (s == 1 && (*H(x + 290) & 4)) react_action(c, x, 0x1E, 0x089BDFD0u);
            else react_action(c, x, 0x12 + (uint32_t)s, ra[s]);
        } else {
            static const uint32_t ra[3] = { 0x089BE000u, 0x089BE034u, 0x089BE024u };
            react_action(c, x, 0x15 + (uint32_t)s, ra[s]);
        }
    } else if (!crouch) {
        static const uint32_t ra[3] = { 0x089BE05Cu, 0x089BE0C8u, 0x089BE07Cu };
        if (s == 1 && (*H(x + 290) & 4)) {
            int32_t v = (int32_t)*W(x + 96);
            c->r[5] = (uint32_t)(v >> 1) >> 31;
            *W(x + 96) = (uint32_t)((v + (int32_t)c->r[5]) >> 1);
            react_action(c, x, 0x1E, 0x089BE0B8u);
        } else react_action(c, x, 0x18 + (uint32_t)s, ra[s]);
    } else {
        static const uint32_t ra[3] = { 0x089BE0E8u, 0x089BE118u, 0x089BE128u };
        react_action(c, x, 0x1B + (uint32_t)s, ra[s]);
    }
out:
    frame_x_out(c);
}


#include "../object/step.h"

#define NONE 0xFFFFFFFFu

void f_08869008(Cpu *c);
void f_088697C0(Cpu *c);
void f_0886A1E4(Cpu *c);
void f_0886A264(Cpu *c);
void f_0886A2D8(Cpu *c);
void f_088FD370(Cpu *c);
void f_088FD448(Cpu *c);
void f_088FD4D4(Cpu *c);
void f_088FD578(Cpu *c);
void f_088FD614(Cpu *c);
void f_088FD6C4(Cpu *c);
void f_088FD770(Cpu *c);
void f_088FD81C(Cpu *c);
void f_088FD978(Cpu *c);
void f_0899B058(Cpu *c);
void f_0899B13C(Cpu *c);
void f_0899B1D0(Cpu *c);
void f_0899B394(Cpu *c);
void f_0899B424(Cpu *c);
void f_0899B4CC(Cpu *c);
void f_0899B578(Cpu *c);

/* One step: `check` (fighter, fighter + off, code), where NONE leaves that argument as it was, and
   the move's `start` (fighter) when it passes. */
typedef struct {
    void (*check)(Cpu *);
    uint32_t off, code, back_check;
    void (*start)(Cpu *);
    uint32_t back_start;
} Check;

/* (fighter): the steps in order; a start that returns nonzero ends them. The last start's answer
   is not looked at. A 0x20 frame keeping s0. */
static void run_checks(Cpu *c, const Check *t, int n) {
    gaddr o = ARG(0);
    uint32_t s0 = c->r[16], ra = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = s0; *W(c->r[29] + 20) = ra;
    c->r[16] = o;
    for (int i = 0; i < n; i++) {
        if (t[i].off != NONE) ARG(1) = o + t[i].off;
        ARG(0) = o;
        if (t[i].code != NONE) ARG(2) = t[i].code;
        c->r[31] = t[i].back_check;
        t[i].check(c);
        if (c->r[2] == 0) continue;
        ARG(0) = o;
        c->r[31] = t[i].back_start;
        t[i].start(c);
        if (c->r[2] != 0) break;
    }
    c->r[16] = s0; c->r[31] = ra; c->r[29] += 0x20;
}

SFA_FUNC(0899AF44, move_inputs_9af44) {
    static const Check t[7] = {
        { f_0886A1E4, NONE, NONE, 0x0899AF58u, f_0899B058, 0x0899AF68u },
        { f_08869008, 0x360, 0x35, 0x0899AF80u, f_0899B4CC, 0x0899AF90u },
        { f_08869008, 0x368, 0x31, 0x0899AFA8u, f_0899B578, 0x0899AFB8u },
        { f_08869008, 0x350, 0x2B, 0x0899AFD0u, f_0899B394, 0x0899AFE0u },
        { f_08869008, 0x358, 0x2C, 0x0899AFF8u, f_0899B424, 0x0899B008u },
        { f_0886A264, NONE, NONE, 0x0899B018u, f_0899B1D0, 0x0899B028u },
        { f_0886A2D8, NONE, NONE, 0x0899B038u, f_0899B13C, 0x0899B048u },
    };
    run_checks(c, t, 7);
}

SFA_FUNC(088FD20C, move_inputs_fd20c) {
    static const Check t[9] = {
        { f_0886A1E4, NONE, NONE, 0x088FD220u, f_088FD370, 0x088FD230u },
        { f_08869008, 0x370, 0x31, 0x088FD248u, f_088FD770, 0x088FD258u },
        { f_08869008, 0x368, 0x35, 0x088FD270u, f_088FD6C4, 0x088FD280u },
        { f_08869008, 0x360, 0x32, 0x088FD298u, f_088FD614, 0x088FD2A8u },
        { f_088697C0, 0x380, 0x0, 0x088FD2C0u, f_088FD578, 0x088FD2D0u },
        { f_0886A264, NONE, NONE, 0x088FD2E0u, f_088FD81C, 0x088FD2F0u },
        { f_08869008, 0x358, 0x2C, 0x088FD308u, f_088FD4D4, 0x088FD318u },
        { f_08869008, 0x350, 0x2B, 0x088FD330u, f_088FD448, 0x088FD340u },
        { f_0886A2D8, NONE, NONE, 0x088FD350u, f_088FD978, 0x088FD360u },
    };
    run_checks(c, t, 9);
}



void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_089A8A18(Cpu *c);

static void call1(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void enter(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* (fighter): step 0: step 1, 0x089A8A18 (1) and move 0x22; later standing once ended, else ticked. */
SFA_FUNC(089A5848, move_start_22_8a18) {
    gaddr o = ARG(0); uint32_t sv[2];
    uint32_t st = *B(o + 7);
    enter(c, o, sv);
    if (st == 0) {
        *B(o + 7) = 1;
        call2(c, o, 1, f_089A8A18, 0x089A5874u);
        call2(c, o, 0x22, f_0886163C, 0x089A5880u);
    } else if (S8(o + 75) < 0) {
        *B(o + 4) = 1; *B(o + 5) = 0; *B(o + 6) = 0; *B(o + 7) = 0;
        call2(c, o, 0, f_0886163C, 0x089A58B0u);
    } else call1(c, o, f_08861848, 0x089A58C0u);
    leave(c, sv);
}



void f_08861674(Cpu *c);
void f_08861848(Cpu *c);
void f_08863114(Cpu *c);
void f_08864740(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886D678(Cpu *c);

static void call1_moves264(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2_moves264(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void enter_moves264(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves264(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* (fighter): standing: +696 cleared and the step's handler from 0x08A9E6E0 (0x08A9E6E8 with +193).
   Crouching: +696 = 1; step 0: +235 = 1, step 1 (2 for +193 at strength 2), facing, 0x08863114, the meter
   by strength and move strength + 0xC (+3 with +193); step 1 the attack step; later crouched once ended,
   else ticked and moved by its frame push (+76, cleared) toward its facing. */
SFA_FUNC(089A58D0, crouch_attack_push) {
    gaddr o = ARG(0); uint32_t sv[2]; enter_moves264(c, o, sv);
    uint32_t st = *B(o + 7);
    if (S8(o + 192) == 0) {
        *B(o + 696) = 0;
        int k = S8(o + 193) != 0;
        gaddr tab = k ? 0x08A9E6E8u : 0x08A9E6E0u;
        uint32_t fn = *W(tab + (st << 2));
        ARG(0) = o; ARG(1) = fn; c->r[31] = k ? 0x089A5934u : 0x089A5914u;
        rt_call_indirect(c, fn);
    } else {
        *B(o + 696) = 1;
        if (st == 0) {
            *B(o + 235) = 1; *B(o + 7) = 1;
            int k = S8(o + 193);
            *B(o + 11) = *B(o + 697);
            if (k != 0 && S8(o + 194) == 2) *B(o + 7) = 2;
            call1_moves264(c, o, f_08863114, 0x089A597Cu);
            call2_moves264(c, o, (uint32_t)S8(o + 194), f_0886CA2C, 0x089A5988u);
            int32_t n = S8(o + 194);
            if (S8(o + 193) != 0) n = (int16_t)(n + 3);
            n = (int16_t)(n + 0xC);
            call2_moves264(c, o, (uint32_t)n & 0xFFFF, f_08861674, 0x089A59C0u);
        } else if (st == 1) call1_moves264(c, o, f_0886D678, 0x089A59D8u);
        else if (S8(o + 75) < 0) call1_moves264(c, o, f_08864740, 0x089A5A2Cu);
        else {
            call1_moves264(c, o, f_08861848, 0x089A59F0u);
            int32_t d = S8(o + 76);
            *B(o + 76) = 0;
            *H(o + 18) = (uint16_t)(S16(o + 18) + (*B(o + 11) != 0 ? d : -d));
        }
    }
    leave_moves264(c, sv);
}


void f_08861848(Cpu *c);

/* The 0x20 frame these routines keep (the return address at +16, s0 at +16 / ra at +20 when s0 is kept). */
static void frame_out_shapes442(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (obj): when the round's flags at +o1 and +o2 are both clear, the obj's +fld one up. Then f (obj). */
static void up_if_both_clear(Cpu *c, uint32_t round, int o1, int o2, int fld, GuestFn f, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = round;
    c->r[6] = (uint32_t)S8(round + o1);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == 0) {
        c->r[5] = (uint32_t)S8(round + o2);
        if (c->r[5] == 0) {
            c->r[5] = *B(ARG(0) + fld) + 1u;
            *B(ARG(0) + fld) = (uint8_t)c->r[5];
        }
    }
    c->r[31] = back; f(c);
    frame_out_shapes442(c);
}

/* (fighter): its count at +82, if running, one down; when it runs out, the fighter's bit (1 << +337)
 * is set in the round's byte at +o. Then f (fighter). */
static void count_82_then_mark(Cpu *c, uint32_t round, int o, GuestFn f, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[31];
    int idle = c->r[5] == 0;
    c->r[5] -= 1;
    if (!idle) {
        c->r[6] = c->r[5] << 16;
        *H(ARG(0) + 82) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
        if (c->r[5] == 0) {
            c->r[5] = (uint32_t)S8(ARG(0) + 337);
            c->r[6] = 1;
            c->r[5] = 1u << (c->r[5] & 31);
            c->r[6] = round;
            c->r[7] = (uint32_t)S8(round + o);
            c->r[5] |= c->r[7];
            *B(round + o) = (uint8_t)c->r[5];
        }
    }
    c->r[31] = back; f(c);
    frame_out_shapes442(c);
}

SFA_FUNC(08914458, quiet_up_08914458) { up_if_both_clear(c, 0x092E1228u, 36, 28, 6, f_08861848, 0x08914494u); }

SFA_FUNC(08924964, quiet_up_08924964) { up_if_both_clear(c, 0x092E1228u, 36, 28, 6, f_08861848, 0x089249A0u); }

SFA_FUNC(08961BA8, quiet_up_08961BA8) { up_if_both_clear(c, 0x092E1228u, 36, 28, 6, f_08861848, 0x08961BE4u); }

SFA_FUNC(089892E8, quiet_up_089892E8) { up_if_both_clear(c, 0x092E1228u, 36, 28, 6, f_08861848, 0x08989324u); }

SFA_FUNC(08914530, count_82_mark_08914530) { count_82_then_mark(c, 0x092E1228u, 11, f_08861848, 0x08914580u); }

SFA_FUNC(08924A2C, count_82_mark_08924A2C) { count_82_then_mark(c, 0x092E1228u, 11, f_08861848, 0x08924A7Cu); }

SFA_FUNC(08961C6C, count_82_mark_08961C6C) { count_82_then_mark(c, 0x092E1228u, 11, f_08861848, 0x08961CBCu); }

SFA_FUNC(0897A39C, count_82_mark_0897A39C) { count_82_then_mark(c, 0x092E1228u, 11, f_08861848, 0x0897A3ECu); }



SFA_FUNC(088FCBBC, step_088FCBBC) { run_step(c, *B(ARG(0) + 7), 0x08A4B944u, 5, 0x088FCBE4u); }

SFA_FUNC(089143F4, step_089143F4) { run_step(c, *B(ARG(0) + 6), 0x08A5FE88u, 5, 0x0891441Cu); }

SFA_FUNC(08924900, step_08924900) { run_step(c, *B(ARG(0) + 6), 0x08A6A2C0u, 5, 0x08924928u); }

SFA_FUNC(08961B44, step_08961B44) { run_step(c, *B(ARG(0) + 6), 0x08A8A7ACu, 5, 0x08961B6Cu); }

SFA_FUNC(0896AAC8, step_0896AAC8) { run_step(c, *B(ARG(0) + 7), 0x08A8DC88u, 5, 0x0896AAF0u); }

SFA_FUNC(0896AC18, step_0896AC18) { run_step(c, *B(ARG(0) + 7), 0x08A8DCA8u, 5, 0x0896AC40u); }

SFA_FUNC(089720BC, step_089720BC) { run_step(c, (uint32_t)S8(ARG(0) + 692), 0x08A8FF20u, 5, 0x089720E4u); }

SFA_FUNC(0897A2D4, step_0897A2D4) { run_step(c, *B(ARG(0) + 7), 0x08A92448u, 5, 0x0897A2FCu); }

SFA_FUNC(0897A3F8, step_0897A3F8) { run_step(c, *B(ARG(0) + 7), 0x08A92454u, 5, 0x0897A420u); }

SFA_FUNC(0897A638, step_0897A638) { run_step(c, *B(ARG(0) + 7), 0x08A92468u, 5, 0x0897A660u); }

SFA_FUNC(08989284, step_08989284) { run_step(c, *B(ARG(0) + 6), 0x08A955A8u, 5, 0x089892ACu); }

SFA_FUNC(089893BC, step_089893BC) { run_step(c, (uint32_t)S8(ARG(0) + 692), 0x08A955D4u, 5, 0x089893E4u); }

SFA_FUNC(0899AB0C, step_0899AB0C) { run_step(c, *B(ARG(0) + 7), 0x08A9AD84u, 5, 0x0899AB34u); }

SFA_FUNC(0899DBE8, step_0899DBE8) { run_step(c, (uint32_t)S8(ARG(0) + 692), 0x08A9BE38u, 5, 0x0899DC10u); }



#define WITH_S0(o) \
    uint32_t ra_ = c->r[31], s0_ = c->r[16]; \
    c->r[29] -= 0x20; *W(c->r[29] + 16) = s0_; *W(c->r[29] + 20) = ra_; c->r[16] = (o)
#define END_S0() do { c->r[16] = s0_; c->r[31] = ra_; c->r[29] += 0x20; } while (0)

void f_08870140(Cpu *c);

/* (fighter, n): unless +657 is n, its palette slot 0 flashed white (0x08870140 (fighter, 0, 0xFFFF));
   and slot 1 too when +593 is 2 or more. */
SFA_FUNC(0886F194, flash_white) {
    gaddr f = ARG(0);
    int8_t n = (int8_t)ARG(1);
    WITH_S0(f);
    if (S8(f + 657) != n) { ARG(0) = f; ARG(1) = 0; ARG(2) = 0xFFFF; c->r[31] = 0x0886F1C4u; f_08870140(c); }
    ARG(2) = 0xFFFF;
    ARG(0) = S8(f + 593) < 2;
    if (!ARG(0)) { ARG(0) = f; ARG(1) = 1; c->r[31] = 0x0886F1E0u; f_08870140(c); }
    END_S0();
}

