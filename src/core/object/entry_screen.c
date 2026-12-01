/* The ENTRY screen (the six saved entries, 0x354-byte records at 0x09519588): its objects, and the
 * entries' names with their numbers.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../guest_mem.h"

#define SAVED_ENTRIES  0x09519588u   /* six records: +0 in use, +4 its number less 1 */
#define ENTRY_SIZE     0x354u
#define ENTRIES        6
#define NAME_PLACES    0x08A3C97Cu   /* (x, y) u16 by entry */
#define NAMES          0x08A3C994u   /* the six names' texts */
#define NO_ENTRY_TEXT  0x08A000C0u
#define DIGITS         0x08A3C7C6u   /* "0" - "9" */
#define BLANK_DIGITS   0x08A3C7D0u   /* " " for a leading 0 */
#define NUMBER_LINES   0x08A3C751u   /* 0x12 bytes by entry */
#define NUMBER_LINE_SIZE 0x12u
#define TEXT_COLOUR    6
#define SCREEN_OWNER   0x08B02E70u
#define POOL_4_FREE    (0x09510000u + 30451)   /* s8: free places in object pool 4 */

void f_0880A6CC(Cpu *c);   /* (text, kind, x, y, 0xB): a text shown; gives its record */
void f_088212F4(Cpu *c);   /* (n): in BCD */
void f_08822EAC(Cpu *c);   /* (kind, type): an object made (list 0x32) */
void f_08822F1C(Cpu *c);   /* (kind, type): one from list 0x16 */
void f_08822F54(Cpu *c);   /* (kind, type): one from list 0x2A */
void f_08823338(Cpu *c);   /* (kind, type): one from the third list */
void f_088CE33C(Cpu *c);   /* entry_names */

/* A text at (x, y), in the screen's colour. */
static void text_at(Cpu *c, gaddr text, uint32_t kind, int16_t x, int16_t y) {
    ARG(0) = text; ARG(1) = kind; ARG(2) = (uint32_t)(int32_t)x; ARG(3) = (uint32_t)(int32_t)y; c->r[8] = 0xB;
    f_0880A6CC(c);
    *B(c->r[2] + 3) = TEXT_COLOUR;
}

/* (): the six entries' names (0x78 left of their places) and, for an entry in use, its number in two
   digits (no leading 0) 0x18 right of the place; otherwise the "no entry" text 0x58 left, a row
   lower. */
SFA_FUNC(088CE33C, entry_names) {
    for (uint32_t i = 0; i < ENTRIES; i++) {
        gaddr place = NAME_PLACES + i * 4, entry = SAVED_ENTRIES + i * ENTRY_SIZE;
        int16_t x = (int16_t)*H(place), y = (int16_t)*H(place + 2);
        text_at(c, *W(NAMES + i * 4), 1, (int16_t)(x - 0x78), y);
        if (S8(entry) == 0) { text_at(c, NO_ENTRY_TEXT, 2, (int16_t)(x - 0x58), (int16_t)(y + 1)); continue; }
        ARG(0) = (uint32_t)*B(entry + 4) + 1; f_088212F4(c);
        uint32_t bcd = c->r[2], tens = (bcd >> 4) & 0xF;
        gaddr line = NUMBER_LINES + i * NUMBER_LINE_SIZE;
        *B(line) = (uint8_t)S8((tens != 0 ? DIGITS : BLANK_DIGITS) + tens);
        *B(line + 1) = (uint8_t)S8(DIGITS + (bcd & 0xF));
        text_at(c, line, 1, (int16_t)(x + 0x18), y);
    }
}

static gaddr made(Cpu *c, GuestFunc make, uint32_t kind, uint32_t type) { ARG(0) = kind; ARG(1) = type; make(c); return c->r[2]; }

/* (): the screen's objects: eight kind-0x85 ones (types 0 - 7, while eleven are free in pool 4) and
   type 0xB, owned by the screen; the third list's 6 / 0x10 - 0x14, 0x19 (stopping at the first that
   can't be made) and 0x12 / 1 - 6; six rows k: 0x85 / 0xA (+78 = k), 0x85 / 0xC following it, its
   0x26 / 1 shadow at its place (+40), a 0x12 / 7 at its place (+94 = k) and a 0x7D / 4 (+78 = k); then
   0x7D / 3, two 0x12 / 0xE (+94), 0x12 / 0xF, two 0x12 / 0x10 (+96) and 0x85 / 0x1A, 0x1B. */
SFA_FUNC(088CD7E4, entry_screen_objects) {
    const gaddr owner = SCREEN_OWNER;
    for (uint32_t k = 0; k < 8; k++) {
        if (S8(POOL_4_FREE) < 11) continue;
        *W(made(c, f_08822EAC, 0x85, k & 0xFF) + 88) = owner;
    }
    *W(made(c, f_08822EAC, 0x85, 0xB) + 88) = owner;
    static const uint8_t FIRST[6] = { 0x10, 0x11, 0x12, 0x13, 0x14, 0x19 };
    for (int i = 0; i < 6; i++)
        if (made(c, f_08823338, 6, FIRST[i]) == 0) return;
    for (uint32_t k = 1; k < 7; k++) {
        gaddr o = made(c, f_08823338, 0x12, k & 0xFF);
        if (o != 0) *W(o + 124) = owner;
    }
    for (uint32_t k = 0; k < 6; k++) {
        gaddr row = made(c, f_08822EAC, 0x85, 0xA);
        *B(row + 78) = (uint8_t)k;
        gaddr follower = made(c, f_08822EAC, 0x85, 0xC);
        *W(follower + 88) = row;
        *B(follower + 78) = (uint8_t)k;
        gaddr shadow = made(c, f_08822F54, 0x26, 1);
        if (shadow != 0) {
            *W(shadow + 88) = row;
            *W(row + 40) = shadow;
            *H(shadow + 18) = (uint16_t)S16(row + 18);
            *H(shadow + 22) = (uint16_t)S16(row + 22);
        }
        gaddr mark = made(c, f_08823338, 0x12, 7);
        *W(mark + 124) = row;
        *H(mark + 6) = (uint16_t)S16(row + 18);
        *H(mark + 94) = (uint16_t)k;
        *H(mark + 10) = (uint16_t)S16(row + 22);
        *B(made(c, f_08822F1C, 0x7D, 4) + 78) = (uint8_t)k;
    }
    *W(made(c, f_08822F1C, 0x7D, 3) + 88) = owner;
    for (uint32_t k = 0; k < 2; k++) {
        gaddr o = made(c, f_08823338, 0x12, 0xE);
        *H(o + 94) = (uint16_t)k;
        *W(o + 124) = owner;
    }
    *W(made(c, f_08823338, 0x12, 0xF) + 124) = owner;
    for (uint32_t k = 0; k < 2; k++) {
        gaddr o = made(c, f_08823338, 0x12, 0x10);
        *H(o + 96) = (uint16_t)k;
        *W(o + 124) = owner;
    }
    made(c, f_08822EAC, 0x85, 0x1A);
    made(c, f_08822EAC, 0x85, 0x1B);
}

#include "../select/slot_tables.h"

#define GAME_E         0x08E75910u
#define G_STEP_E       4             /* u16: set once the screen runs */
#define G_SCREEN_E     6             /* u16: 2 the entries' list */

/* (object): the entries' panel by type: 5 writes the entries' names; 6 and 7 (the arrows) shown on the
   entries' list once it runs, unless their owner's +1 is 2, blinking on +82's bit 5 unless a pad holds
   up or down. */
SFA_FUNC(088CE274, entries_panel) {
    gaddr o = ARG(0);
    uint32_t type = *B(o + 3);
    gaddr owner = *W(o + 88);
    ARG(1) = owner;
    if (type == 5) { ARG(2) = 5; ARG(3) = 5; f_088CE33C(c); return; }
    if (type != 6 && type != 7) return;
    *B(o + 1) = 0;
    if (*H(GAME_E + G_SCREEN_E) != 2 || *H(GAME_E + G_STEP_E) == 0) return;
    *B(o + 1) = 1;
    if (S8(owner + 1) == 2) return;
    int16_t n = (int16_t)(S16(o + 82) + 1);
    *H(o + 82) = (uint16_t)n;
    if (n & 0x20) *B(o + 1) = 0;
    if ((*W(pad_at(0) + 4) | *W(pad_at(1) + 4)) & 0xC) *B(o + 1) = 1;
}

#define KIND_PLACES    0x08A3C94Cu   /* six bytes by kind: the animation's number, x, y */
#define KIND_ANIMS     0x08A3C87Cu

void f_0882196C(Cpu *c);   /* (object, animation) */

/* (object): shown, the next step, set up at its kind's place with its animation, kind 5 as picture 3;
   kinds 6 and 7 hidden with no wait. */
SFA_FUNC(088CE18C, setup_by_kind_c94c) {
    gaddr o = ARG(0);
    uint32_t kind = *B(o + 3);
    gaddr place = KIND_PLACES + kind * 6;
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *B(o + 1) = 1;
    *W(o + 148) = 0; *H(o + 86) = 0x12; *W(o + 164) = 0;
    *B(o + 13) = 0; *B(o + 12) = 0; *H(o + 38) = 0;
    *B(o + 14) = 0; *B(o + 11) = 0; *B(o + 9) = 0;
    *H(o + 24) = 6;
    if (kind == 5) *B(o + 9) = 3;
    *H(o + 18) = *H(place + 2);
    *H(o + 22) = *H(place + 4);
    ARG(0) = o; ARG(1) = *W(KIND_ANIMS + (uint32_t)(int32_t)S8(place) * 4); f_0882196C(c);
    kind = *B(o + 3);
    if (kind == 6 || kind == 7) { *H(o + 82) = 0; *B(o + 1) = 0; }
}

/* ---- an ENTRY panel ---- */

void f_088CE89C(Cpu *c);   /* (panel, look): its record */

/* (panel): an ENTRY panel set up: on a step, drawn as kind 0x12 on layer 6 with look entry + 7; then its
   record. */
SFA_FUNC(088CE834, entry_panel_setup) {
    gaddr o = ARG(0);
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *B(o + 1) = 1;
    *W(o + 148) = 3;
    *H(o + 86) = 0x12;
    *W(o + 164) = 0;
    *H(o + 24) = 6;
    *B(o + 9) = 0;
    int8_t entry = S8(o + 78);
    *B(o + 14) = 0;
    *B(o + 11) = 0;
    *B(o + 12) = 1;
    *B(o + 13) = (uint8_t)(entry + 7);
    ARG(0) = o; ARG(1) = (uint32_t)(entry + 7); f_088CE89C(c);
}


/* (bits): how many bits are set (a0 left shifted down 32 times, a1 = 32, a2 = 0). Two copies. */
static void count_bits(Cpu *c) {
    uint32_t n = 0;
    for (int i = 0; i < 32; i++) { n += ARG(0) & 1; ARG(0) = (uint32_t)((int32_t)ARG(0) >> 1); }
    c->r[2] = n; ARG(1) = 32; ARG(2) = 0;
}

SFA_FUNC(088CE5F0, count_bits_c) { count_bits(c); }



static void frame_s0_out(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): the routine for its step (+4) from the table, then its +1 cleared when the byte at 0x09525881
 * is set (0x20 frame). Two copies. */
static void steps_then_clear_1_by_5881(Cpu *c, uint32_t table, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    ARG(1) = table;
    ARG(0) = ((uint32_t)*B(c->r[16] + 4) << 2) + table;
    ARG(1) = *W(ARG(0));
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16];
    c->r[31] = back; rt_call_indirect(c, ARG(1));
    ARG(0) = (uint32_t)S8(0x09525881u);
    if (ARG(0) != 0) *B(c->r[16] + 1) = 0;
    frame_s0_out(c);
}

SFA_FUNC(088CE61C, steps_c9bc_clear_1) { steps_then_clear_1_by_5881(c, 0x08A3C9BCu, 0x088CE64Cu); }



void f_0882196C(Cpu *c);

static void frame_out(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (obj): step (+4) one up, shown (+1), its picture set (+148, +164 cleared, +86 = 0x12, +24 = 6, +9 =
 * 3, +13, +12, +38, +11 cleared, +14 = 2), then 0x0882196C (obj, the word at 0x08A3C89C) (0x20
 * frame). */
SFA_FUNC(088CE578, set_picture_12_196c) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 4) + 1u;
    ARG(3) = 1;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    *B(ARG(0) + 1) = 1;
    ARG(1) = 0x12;
    *W(ARG(0) + 148) = 0;
    *H(ARG(0) + 86) = 0x12;
    ARG(1) = 6;
    *W(ARG(0) + 164) = 0;
    ARG(3) = 3;
    *H(ARG(0) + 24) = 6;
    ARG(2) = 0;
    *B(ARG(0) + 9) = 3;
    *B(ARG(0) + 13) = 0;
    ARG(1) = 0;
    *B(ARG(0) + 12) = 0;
    *H(ARG(0) + 38) = 0;
    *B(ARG(0) + 11) = 0;
    ARG(2) = 2;
    ARG(1) = 0x08A3C87Cu;
    *B(ARG(0) + 14) = 2;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(1) + 32); f_0882196C(c);
    frame_out(c);
}



void f_0880AEA8(Cpu *c);

/* The same as 0x08844D18 with +86 = 0x12 and +84 from 0x08ACCC0C + 0x2B (0x30 frame). */
SFA_FUNC(088CE66C, effect_palette_by_32_aea8_c) {
    c->r[29] -= 0x30;
    ARG(1) = *B(ARG(0) + 4) + 1u;
    ARG(2) = 1;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    ARG(1) = 3;
    *B(ARG(0) + 1) = 1;
    ARG(2) = 0x12;
    *W(ARG(0) + 148) = 3;
    *H(ARG(0) + 86) = 0x12;
    ARG(1) = 6;
    *W(ARG(0) + 164) = 0;
    *H(ARG(0) + 24) = 6;
    *B(ARG(0) + 9) = 0;
    ARG(1) = 2;
    ARG(3) = (uint32_t)S8(ARG(0) + 78);
    *B(ARG(0) + 14) = 2;
    ARG(1) = 1;
    *B(ARG(0) + 11) = 0;
    *B(ARG(0) + 12) = 1;
    ARG(1) = (uint32_t)S16(ARG(0) + 32);
    ARG(3) += 4;
    ARG(2) = 0x08ACCC0Cu;
    *B(ARG(0) + 13) = (uint8_t)ARG(3);
    ARG(2) = ARG(1) + ARG(2);
    ARG(2) = *B(ARG(2)) + 0x2Bu;
    *H(ARG(0) + 84) = (uint16_t)ARG(2);
    ARG(1) = (ARG(1) << 5) + 0x08ACC480u;
    ARG(0) = 2;
    ARG(2) = 0;
    *W(c->r[29] + 32) = c->r[31];
    c->r[8] = 1; f_0880AEA8(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}



void f_0880AEA8(Cpu *c);
void f_088231C8(Cpu *c);

/* (panel): +1 cleared; at screen state 2 (+6 of 0x08E75910, with +4 set) and its slot's (the 0x354-byte
 * slots at 0x09524AF0 by +78) +0 set +1 = 1, the box 0x78 left of and 9 below its owner (+88), +84 = 0x2B
 * plus the slot's +1 byte of 0x08ACCC0C, and the slot's 32-byte name at 0x08ACC480 by 0x0880AEA8 (2, it,
 * 0, +78 + 4, 1); with +4 of 0x08E75910 clear 0x088231C8 (s0, s1 kept, 0x30 frame). */
SFA_FUNC(088CE710, panel_slot_name_4af0) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = 0x354;
    { int64_t m = (int64_t)(int32_t)c->r[6] * (int32_t)ARG(0); c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
    *W(c->r[29] + 36) = c->r[17];
    c->r[7] = *W(c->r[16] + 88);
    c->r[17] = 0x08E75910u;
    c->r[5] = 0x09524AF0u;
    *B(c->r[16] + 1) = 0;
    ARG(0) = c->lo;
    c->r[8] = *H(c->r[17] + 6);
    c->r[5] = ARG(0) + c->r[5];
    c->r[9] = 2;
    *W(c->r[29] + 40) = c->r[31];
    ARG(0) = *H(c->r[17] + 4);
    if (c->r[8] == c->r[9] && ARG(0) != 0) {
        c->r[8] = (uint32_t)S8(c->r[5]);
        if (c->r[8] != 0) {
            *B(c->r[16] + 1) = 1;
            *H(c->r[16] + 18) = (uint16_t)((uint32_t)S16(c->r[7] + 18) - 0x78);
            ARG(0) = (uint32_t)S16(c->r[7] + 22) + 9;
            c->r[7] = 0x08ACCC0Cu;
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            ARG(0) = *B((uint32_t)S8(c->r[5] + 1) + c->r[7]) + 0x2B;
            *H(c->r[16] + 84) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)S8(c->r[5] + 1);
            c->r[7] = c->r[6] + 4;
            c->r[5] = (ARG(0) << 5) + 0x08ACC480u;
            ARG(0) = 2;
            c->r[6] = 0;
            c->r[8] = 1; f_0880AEA8(c);
            ARG(0) = *H(c->r[17] + 4);
        }
    }
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_088231C8(c); }
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

