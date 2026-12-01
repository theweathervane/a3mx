/* The VS screen's fighters in their select slots: the slots' pictures, the wait for the loader, the
 * slots' characters copied back, and the fighters' colours.
 *
 * Every read of the per-character slot tables goes through select/slot_tables.h.
 */
#include "../decomp.h"
#include "../guest_mem.h"
#include "slot_tables.h"

void f_08815D60(Cpu *c);   /* fighters_select_slots */
void f_088054F0(Cpu *c);   /* (n): a frame passes */
void f_088158A4(Cpu *c);   /* (slot characters): fighters_by_character_list */
void f_0881304C(Cpu *c);   /* (player 1, player 2, 0): the fighters' colours */

#define FILE_DONE      0x08E76068u   /* +4: the file read is done */
#define PLAYER(n)      (0x092E3EA0u + (uint32_t)(n) * 0x498u)

/* The VS fighters' slots: fighters_select_slots, a wait for the loader, the slots' characters copied
   back into the live list, fighters_by_character_list on it and both fighters' colours. */
SFA_FUNC(08813268, vs_fighters_slots) {
    f_08815D60(c);
    while (*B(FILE_DONE + 4) == 0) { ARG(0) = 1; f_088054F0(c); }
    for (uint32_t slot = 0; slot < SELECT_SLOTS; slot++)
        *H(slot_character_live_at(slot)) = (uint16_t)S16(slot_character_at(slot));
    ARG(0) = slot_character_live_at(0); f_088158A4(c);
    ARG(0) = PLAYER(0); ARG(1) = PLAYER(1); ARG(2) = 0; f_0881304C(c);
}

/* ---- a select slot's pictures loaded ---- */

#define CHARACTER_ARCHIVES (0x08A03140u + 1344)   /* by character */
#define SLOT_KEPT_LIST 0x24          /* the kept picture copies for slot 0 are list 0x24's */

void f_088075F8(Cpu *c);   /* (archive, 0, 0): loaded */
void f_089E0C24(Cpu *c);   /* (n): a texture freed */

/* (heap row, character, slot): a select slot's pictures loaded: its kept copies and tile area noted,
   the character kept (and loading), the side's heap row the slot, the loader's record for it, the
   character's archive loaded, the slot's texture freed, and the slot's list given back its kept
   picture list and tile set (the picture list noted too). */
SFA_FUNC(08813538, select_slot_load) {
    uint32_t row = ARG(0), ch = ARG(1), slot_arg = ARG(2);
    uint32_t slot = slot_arg & 0xFFFF;
    *W(slot_picture_note_at(slot)) = *W(list_pictures_kept_at(SLOT_KEPT_LIST + slot));
    *W(slot_tile_area_note_at(slot)) = slot_tile_area(slot);
    *H(slot_character_at(slot)) = (uint16_t)ch;
    *H(slot_character_live_at(slot)) = 0xFFFF;
    *W(side_heap_row_at(row)) = slot;
    gaddr rec = 0x08E76088u + (uint32_t)*B(0x08E76084u) * 216;
    *B(rec + 203) = (uint8_t)slot_arg; *B(rec + 202) = (uint8_t)slot_arg;
    *H(rec + 208) = (uint16_t)slot_arg; *B(rec + 204) = (uint8_t)slot_arg;
    *B(rec + 200) = (uint8_t)row; *B(rec + 201) = (uint8_t)slot_arg;
    ARG(0) = *W(CHARACTER_ARCHIVES + ((ch & 0xFFFF) << 2)); ARG(1) = 0; ARG(2) = 0; f_088075F8(c);
    ARG(0) = slot + SLOT_PICTURE_TEXTURE; f_089E0C24(c);
    uint32_t list = (slot + SELECT_LIST_FIRST) & 0xFF;
    uint32_t pics = *W(list_pictures_kept_at(list)), tiles = *W(list_tiles_kept_at(list));
    *W(slot_list_note_at(slot)) = pics;
    *W(list_tile_sets_at(list)) = tiles;
    *W(list_pictures_at(list)) = pics;
}


void f_088054F0(Cpu *c);
void f_0881304C(Cpu *c);
void f_088131E0(Cpu *c);
void f_088158A4(Cpu *c);

/* (a, b, c the three side records): 0x088131E0 (a, b, c), the wait for 0x08E7606C (0x088054F0 (1)
 * each frame), the camera (0x08E75C48..) from 0x092E89DC, 0x088158A4 and 0x0881304C (a, b, c). */
static void three_sides_setup(Cpu *c, uint32_t a, uint32_t b, uint32_t cc, uint32_t base) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 20) = c->r[17];
    c->r[19] = a;
    c->r[18] = b;
    c->r[17] = cc;
    ARG(0) = c->r[19];
    c->r[5] = c->r[18];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 32) = c->r[31];
    c->r[6] = c->r[17]; c->r[31] = base + 0x40; f_088131E0(c);
    c->r[16] = 0x08E76068u;
    ARG(0) = *B(c->r[16] + 4);
    if (ARG(0) == 0) {
        do {
            ARG(0) = 1; c->r[31] = base + 0x5C; f_088054F0(c);
            ARG(0) = *B(c->r[16] + 4);
        } while (ARG(0) == 0);
    }
    ARG(0) = 0x092F0000u;
    c->r[5] = (uint32_t)S16(ARG(0) - 30244);
    c->r[6] = ARG(0) + 0xFFFF89DCu;
    ARG(0) = 0x08E70000u;
    c->r[7] = (uint32_t)S16(c->r[6] + 2);
    *H(ARG(0) + 23624) = (uint16_t)c->r[5];
    ARG(0) += 0x5C48;
    c->r[5] = (uint32_t)S16(c->r[6] + 4);
    *H(ARG(0) + 2) = (uint16_t)c->r[7];
    *H(ARG(0) + 4) = (uint16_t)c->r[5];
    c->r[31] = base + 0x94; f_088158A4(c);
    ARG(0) = c->r[19];
    c->r[5] = c->r[18];
    c->r[6] = c->r[17]; c->r[31] = base + 0xA4; f_0881304C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

SFA_FUNC(088132F8, sides_setup_1_3_4) { three_sides_setup(c, 0x092E3EA0u, 0x092E47D0u, 0x092E4C68u, 0x088132F8u); }

SFA_FUNC(088133B8, sides_setup_2_3_4) { three_sides_setup(c, 0x092E4338u, 0x092E47D0u, 0x092E4C68u, 0x088133B8u); }

SFA_FUNC(08813478, sides_setup_1_2_3) { three_sides_setup(c, 0x092E3EA0u, 0x092E4338u, 0x092E47D0u, 0x08813478u); }

