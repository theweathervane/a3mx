/* The ENTRY screen (the six saved entries, 0x354-byte records at 0x09519588): its objects, and the
 * entries' names with their numbers.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../frames.h"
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
    *B(RESULT + 3) = TEXT_COLOUR;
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
        uint32_t bcd = RESULT, tens = (bcd >> 4) & 0xF;
        gaddr line = NUMBER_LINES + i * NUMBER_LINE_SIZE;
        *B(line) = (uint8_t)S8((tens != 0 ? DIGITS : BLANK_DIGITS) + tens);
        *B(line + 1) = (uint8_t)S8(DIGITS + (bcd & 0xF));
        text_at(c, line, 1, (int16_t)(x + 0x18), y);
    }
}

static gaddr made(Cpu *c, GuestFunc make, uint32_t kind, uint32_t type) { ARG(0) = kind; ARG(1) = type; make(c); return RESULT; }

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
    RETURN(n); ARG(1) = 32; ARG(2) = 0;
}

SFA_FUNC(088CE5F0, count_bits_c) { count_bits(c); }



/* (obj): the routine for its step (+4) from the table, then its +1 cleared when the byte at 0x09525881
 * is set (0x20 frame). Two copies. */
static void steps_then_clear_1_by_5881(Cpu *c, uint32_t table, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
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

/* (obj): step (+4) one up, shown (+1), its picture set (+148, +164 cleared, +86 = 0x12, +24 = 6, +9 =
 * 3, +13, +12, +38, +11 cleared, +14 = 2), then 0x0882196C (obj, the word at 0x08A3C89C) (0x20
 * frame). */
SFA_FUNC(088CE578, set_picture_12_196c) {
    frame_ra_in(c);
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
    ARG(1) = *W(ARG(1) + 32); call(c, f_0882196C, 0x088CE5E4u);
    frame_out(c);
}



void f_0880AEA8(Cpu *c);

/* The same as 0x08844D18 with +86 = 0x12 and +84 from 0x08ACCC0C + 0x2B (0x30 frame). */
SFA_FUNC(088CE66C, effect_palette_by_32_aea8_c) {
    frame_ra_in_at(c, 0x30, 32);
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
    ARG(4) = 1; call(c, f_0880AEA8, 0x088CE704u);
    frame_out_at(c, 0x30, 32);
}



void f_0880AEA8(Cpu *c);
void f_088231C8(Cpu *c);

/* (panel): +1 cleared; at screen state 2 (+6 of 0x08E75910, with +4 set) and its slot's (the 0x354-byte
 * slots at 0x09524AF0 by +78) +0 set +1 = 1, the box 0x78 left of and 9 below its owner (+88), +84 = 0x2B
 * plus the slot's +1 byte of 0x08ACCC0C, and the slot's 32-byte name at 0x08ACC480 by 0x0880AEA8 (2, it,
 * 0, +78 + 4, 1); with +4 of 0x08E75910 clear 0x088231C8 (s0, s1 kept, 0x30 frame). */
SFA_FUNC(088CE710, panel_slot_name_4af0) {
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1);
    frame_alloc(c, 0x30);
    frame_keep_s(c, 32, 0);
    gaddr s0 = set_s(c, 0, ARG(0));
    ARG(2) = (uint32_t)S8(s0 + 78);
    ARG(0) = 0x354;
    { int64_t m = (int64_t)(int32_t)ARG(2) * (int32_t)ARG(0); c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
    frame_keep_s(c, 36, 1);
    ARG(3) = *W(s0 + 88);
    gaddr s1 = set_s(c, 1, 0x08E75910u);
    ARG(1) = 0x09524AF0u;
    *B(s0 + 1) = 0;
    ARG(0) = c->lo;
    t0 = set_reg(c, R_T0, *H(s1 + 6));
    ARG(1) = ARG(0) + ARG(1);
    t1 = set_reg(c, R_T1, 2);
    frame_keep_ra(c, 40);
    ARG(0) = *H(s1 + 4);
    if (t0 == t1 && ARG(0) != 0) {
        t0 = set_reg(c, R_T0, (uint32_t)S8(ARG(1)));
        if (t0 != 0) {
            *B(s0 + 1) = 1;
            *H(s0 + 18) = (uint16_t)((uint32_t)S16(ARG(3) + 18) - 0x78);
            ARG(0) = (uint32_t)S16(ARG(3) + 22) + 9;
            ARG(3) = 0x08ACCC0Cu;
            *H(s0 + 22) = (uint16_t)ARG(0);
            ARG(0) = *B((uint32_t)S8(ARG(1) + 1) + ARG(3)) + 0x2B;
            *H(s0 + 84) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)S8(ARG(1) + 1);
            ARG(3) = ARG(2) + 4;
            ARG(1) = (ARG(0) << 5) + 0x08ACC480u;
            ARG(0) = 2;
            ARG(2) = 0;
            t0 = set_reg(c, R_T0, 1); call(c, f_0880AEA8, 0x088CE7D8u);
            ARG(0) = *H(s1 + 4);
        }
    }
    if (ARG(0) == 0) { ARG(0) = s0; call(c, f_088231C8, 0x088CE7ECu); }
    frame_take_s(c, 32, 0);
    frame_take_s(c, 36, 1);
    frame_take_ra(c, 40);
    frame_free(c, 0x30);
}



void f_08822EAC(Cpu *c);
void f_08822F1C(Cpu *c);
void f_08822F54(Cpu *c);
void f_08823338(Cpu *c);

/* A 0x354-byte palette block copied from src to dst two words at a time, each pair's next word read
 * before the pair is written (r4 src, r5 0x350, r6 0, r7 / r9 the last word's places, r8 its value). */
static void copy_palette_354(Cpu *c, uint32_t src, uint32_t dst) {
    ARG(0) = src;
    ARG(1) = 0; ARG(2) = 0x6A; c->r[9] = dst;
    ARG(3) = src;
    c->r[8] = *W(ARG(3));
    do {
        ARG(3) = *W(ARG(3) + 4);
        *W(c->r[9]) = c->r[8];
        ARG(1) += 8;
        *W(c->r[9] + 4) = ARG(3);
        ARG(3) = ARG(0) + ARG(1);
        ARG(2) -= 1;
        c->r[8] = *W(ARG(3));
        c->r[9] = dst + ARG(1);
    } while (ARG(2) != 0);
    *W(c->r[9]) = c->r[8];
}

/* (menu): the three option rows built (the menu's +1 counted, 0x092E88A0's +18 / +22 set to -161 /
 * 20): each row's palette (by its kind +9 and row from the byte tables at 0x08A3C650 / 0x08A3C665,
 * blocks at 0x09517E38 / 0x0951A980 by whether 0x08A05898 is set) copied to 0x09524AF0 + row * 0x354,
 * then its frame (0x85 look 8 at x 32, y 0x90 - row * 32), its two parts (looks 9 and 0xD), the
 * cursor (0x12), the two labels (0x26 looks 0 / 2) and the shine (0x7D), each tied to its parent
 * (+88) and row (+78) (s0..s7, fp and ra kept at +32, 0x50 frame). */
SFA_FUNC(088CDA04, option_rows_build) {
    frame_alloc(c, 0x50);
    ARG(1) = (uint32_t)S8(ARG(0) + 1) + 1;
    *B(ARG(0) + 1) = (uint8_t)ARG(1);
    ARG(1) = 0x092E88A0u;
    ARG(2) = 0xFFFFFF5Fu;
    ARG(3) = 0x14;
    *H(ARG(1) + 18) = (uint16_t)ARG(2);
    *H(ARG(1) + 22) = (uint16_t)ARG(3);
    ARG(1) = 0x08A3C650u;
    *W(frame_at(c, 20)) = ARG(1);
    frame_keep_s(c, 36, 1);
    frame_keep_s(c, 48, 4);
    frame_keep_s(c, 60, 7);
    *W(frame_at(c, 64)) = get_reg(c, R_S8);
    ARG(2) = 0x09517E38u;
    ARG(1) = 0x09524AF0u;
    frame_keep_s(c, 40, 2);
    frame_keep_s(c, 44, 3);
    frame_keep_s(c, 52, 5);
    frame_keep_s(c, 56, 6);
    set_s(c, 2, 0);
    *W(frame_at(c, 16)) = ARG(2);
    set_s(c, 6, 0x20);
    set_s(c, 5, 0x90);
    set_s(c, 1, ARG(1));
    set_s(c, 3, ARG(0));
    set_reg(c, R_S8, 0x08A3C665u);
    set_s(c, 7, 0x0951A980u);
    set_s(c, 4, 0x08B02E70u);
    frame_keep_s(c, 32, 0);
    frame_keep_ra(c, 68);
    do {
        ARG(0) = (uint32_t)S8(get_s(c, 3) + 9);
        ARG(1) = 0x08A00000u;
        ARG(2) = ARG(0) + ARG(0);
        ARG(1) = *W(ARG(1) + 22680);
        ARG(0) = ARG(0) + ARG(2) + get_s(c, 2);
        uint32_t tab, blocks;
        if (ARG(1) == 0) {
            ARG(1) = *W(frame_at(c, 20));
            ARG(2) = 0x354;
            tab = ARG(1);
            blocks = *W(frame_at(c, 16));
            ARG(3) = blocks;
        } else {
            tab = get_reg(c, R_S8);
            ARG(1) = 0x354;
            blocks = get_s(c, 7);
        }
        ARG(0) = (uint32_t)S8(ARG(0) + tab);
        int64_t m = (int64_t)(int32_t)ARG(0) * 0x354;
        c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
        copy_palette_354(c, c->lo + blocks, get_s(c, 1));

        ARG(0) = 0x85; ARG(1) = 8;
        call(c, f_08822EAC, 0x088CDB80u);
        set_s(c, 0, RESULT);
        ARG(0) = get_s(c, 2) << 5;
        if (get_s(c, 0) != 0) {
            /* the frame */
            *H(get_s(c, 0) + 18) = (uint16_t)get_s(c, 6);
            ARG(0) = get_s(c, 5) - ARG(0);
            frame_keep_s(c, 28, 5);
            *H(get_s(c, 0) + 22) = (uint16_t)ARG(0);
            *W(get_s(c, 0) + 88) = get_s(c, 4);
            frame_keep_s(c, 24, 4);
            *B(get_s(c, 0) + 78) = (uint8_t)get_s(c, 2);
            /* its first part, 0xF0 right and 8 down */
            ARG(0) = 0x85; ARG(1) = 9;
            call(c, f_08822EAC, 0x088CDBB4u);
            ARG(0) = (uint32_t)S16(get_s(c, 0) + 18);
            set_s(c, 4, RESULT);
            *H(get_s(c, 4) + 18) = (uint16_t)(ARG(0) + 0xF0);
            ARG(0) = (uint32_t)S16(get_s(c, 0) + 22);
            *W(get_s(c, 4) + 88) = get_s(c, 0);
            *H(get_s(c, 4) + 22) = (uint16_t)(ARG(0) + 8);
            *B(get_s(c, 4) + 78) = (uint8_t)get_s(c, 2);
            ARG(1) = (uint32_t)S8(get_s(c, 1) + 1);
            ARG(0) = 0x85;
            *H(get_s(c, 4) + 32) = (uint16_t)ARG(1);
            /* its second part */
            ARG(1) = 0xD; call(c, f_08822EAC, 0x088CDBF4u);
            set_s(c, 5, RESULT);
            *W(get_s(c, 5) + 88) = get_s(c, 4);
            *B(get_s(c, 5) + 78) = (uint8_t)get_s(c, 2);
            /* the cursor, 360 left of the part and 1 down */
            ARG(0) = 0x12; ARG(1) = 0;
            call(c, f_08823338, 0x088CDC0Cu);
            *W(RESULT + 124) = get_s(c, 4);
            ARG(0) = (uint32_t)S16(get_s(c, 4) + 18);
            ARG(1) = 0;
            *H(RESULT + 6) = (uint16_t)(ARG(0) - 360);
            ARG(0) = (uint32_t)S16(get_s(c, 4) + 22);
            *H(RESULT + 94) = (uint16_t)get_s(c, 2);
            *H(RESULT + 10) = (uint16_t)(ARG(0) + 1);
            /* the first label, 44 right and 24 up of the part */
            ARG(0) = 0x26; call(c, f_08822F54, 0x088CDC38u);
            *W(RESULT + 88) = get_s(c, 4);
            ARG(0) = (uint32_t)S16(get_s(c, 4) + 18);
            *W(get_s(c, 4) + 40) = RESULT;
            *H(RESULT + 18) = (uint16_t)(ARG(0) + 0x2C);
            ARG(0) = (uint32_t)S16(get_s(c, 4) + 22);
            *H(RESULT + 22) = (uint16_t)(ARG(0) - 24);
            ARG(1) = (uint32_t)S8(get_s(c, 1) + 1);
            ARG(0) = 0x26;
            *H(RESULT + 32) = (uint16_t)ARG(1);
            /* the second label */
            ARG(1) = 2; call(c, f_08822F54, 0x088CDC74u);
            *W(RESULT + 88) = get_s(c, 5);
            *W(get_s(c, 5) + 40) = RESULT;
            *B(RESULT + 78) = (uint8_t)get_s(c, 2);
            /* the shine, as the first part */
            ARG(0) = 0x7D; ARG(1) = 0;
            call(c, f_08822F1C, 0x088CDC8Cu);
            ARG(0) = (uint32_t)S16(get_s(c, 0) + 18);
            *H(RESULT + 18) = (uint16_t)(ARG(0) + 0xF0);
            ARG(0) = (uint32_t)S16(get_s(c, 0) + 22);
            *W(RESULT + 88) = get_s(c, 0);
            *H(RESULT + 22) = (uint16_t)(ARG(0) + 8);
            *B(RESULT + 78) = (uint8_t)get_s(c, 2);
            frame_take_s(c, 24, 4);
            frame_take_s(c, 28, 5);
        }
        set_s(c, 2, get_s(c, 2) + (1));
        ARG(0) = (int32_t)get_s(c, 2) < 3;
        set_s(c, 1, get_s(c, 1) + (0x354));
    } while (ARG(0) != 0);
    frame_take_s(c, 32, 0);
    frame_take_s(c, 36, 1);
    frame_take_s(c, 40, 2);
    frame_take_s(c, 44, 3);
    frame_take_s(c, 48, 4);
    frame_take_s(c, 52, 5);
    frame_take_s(c, 56, 6);
    frame_take_s(c, 60, 7);
    set_reg(c, R_S8, *W(frame_at(c, 64)));
    frame_take_ra(c, 68);
    frame_free(c, 0x50);
}



void f_0887C4CC(Cpu *c);
void f_088CCEBC(Cpu *c);
void f_088CD2D8(Cpu *c);
void f_088CD490(Cpu *c);

/* (a): the record save page: by +2: 0 both pads' 0x088CD490, a confirm (0x39) to the overwrite
 * question (+13 1, 0x09525881 1) when the 0x09519588 slot (+7 + 2 +8) is used, else straight to
 * 2; a cancel (0x2F) +1 1; 1 (first frame +3 clear) the yes/no 0x088CD2D8 into +13, a confirm on
 * yes (+3 counts) or no, a cancel back; 2 0x088CCEBC and the record (+9, from 0x09517E38 or
 * 0x0951A980 by 0x08A05898) copied into the slot, +1 1. Always a 0x8000 press leaves the page. */
SFA_FUNC(088CDCF4, record_save_page) {
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    uint32_t t0 = get_reg(c, R_T0);
    frame_alloc(c, 0x20);
    frame_keep_s(c, 16, 0);
    s0 = set_s(c, 0, ARG(0));
    ARG(0) = (uint32_t)S8(s0 + 2);
    frame_keep_s(c, 20, 1);
    frame_keep_s(c, 24, 2);
    frame_keep_ra(c, 28);
    s1 = set_s(c, 1, 0x08E75BA0u);
    if (ARG(0) == 0) {
        ARG(0) = s1;
        ARG(1) = s0; call(c, f_088CD490, 0x088CDD28u);
        t0 = get_reg(c, R_T0);
        ARG(0) = s1 + 0x2C;
        ARG(1) = s0; call(c, f_088CD490, 0x088CDD34u);
        t0 = get_reg(c, R_T0);
        ARG(0) = *W(s1 + 12) | *W(s1 + 56);
        ARG(1) = ARG(0) & 0x80;
        ARG(0) &= 0x100;
        if (ARG(1) != 0) {
            ARG(0) = 0;
            ARG(1) = 0x39;
            ARG(2) = 0xC0; call(c, f_0887C4CC, 0x088CDD5Cu);
            t0 = get_reg(c, R_T0);
            ARG(0) = (uint32_t)S8(s0 + 8);
            ARG(1) = (uint32_t)S8(s0 + 7);
            ARG(0) = ARG(1) + (ARG(0) << 1);
            ARG(1) = 0x354;
            {
                int64_t m = (int64_t)(int32_t)ARG(0) * (int32_t)ARG(1);
                c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
            }
            ARG(1) = c->lo;
            ARG(0) = (uint32_t)S8(ARG(1) + 0x09519588u);
            int used = ARG(0) != 0;
            ARG(0) = 1;
            if (!used) {
                ARG(0) = 2;
                *B(s0 + 2) = 2;
            } else {
                ARG(1) = 0x09520000u;
                *B(0x09525881u) = 1;
                ARG(1) = (uint32_t)S8(s0 + 2);
                *B(s0 + 13) = 1;
                ARG(0) = ARG(1) + 1;
                *B(s0 + 2) = (uint8_t)ARG(0);
            }
            goto leave;
        }
        {
            int none = ARG(0) == 0;
            ARG(0) = 0;
            if (none) goto leave;
        }
        ARG(1) = 0x2F;
        ARG(2) = 0xC0; call(c, f_0887C4CC, 0x088CDDCCu);
        t0 = get_reg(c, R_T0);
        ARG(0) = 1;
        *B(s0 + 1) = 1;
        ARG(0) = 0x09520000u;
        *B(0x09525881u) = 0;
        goto leave;
    }
    s2 = set_s(c, 2, 1);
    {
        int other = ARG(0) != s2;
        ARG(1) = 2;
        if (other) {
            if (ARG(0) != ARG(1)) { ARG(0) = *W(s1 + 12); goto check; }
            ARG(0) = s0; call(c, f_088CCEBC, 0x088CDE98u);
            t0 = get_reg(c, R_T0);
            ARG(0) = (uint32_t)S8(s0 + 8);
            ARG(1) = (uint32_t)S8(s0 + 7);
            ARG(0) = ARG(1) + (ARG(0) << 1);
            ARG(1) = 0x354;
            {
                int64_t m = (int64_t)(int32_t)ARG(0) * (int32_t)ARG(1);
                c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
            }
            ARG(0) = (uint32_t)S8(s0 + 9);
            ARG(1) = 0x354;
            ARG(2) = *W(0x08A05898u);
            ARG(3) = 0x09519588u;
            t0 = set_reg(c, R_T0, c->lo);
            {
                int64_t m = (int64_t)(int32_t)ARG(0) * (int32_t)ARG(1);
                c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
            }
            ARG(1) = c->lo;
            ARG(0) = t0 + ARG(3);
            ARG(1) += ARG(2) != 0 ? 0x0951A980u : 0x09517E38u;
            for (uint32_t k = 0; k < 0x354; k += 4) *W(ARG(0) + k) = *W(ARG(1) + k);
            ARG(2) = 0x350;
            ARG(3) = 0;
            t0 = set_reg(c, R_T0, ARG(1) + 0x350);
            set_reg(c, R_T1, *W(t0));
            set_reg(c, R_T2, ARG(0) + 0x350);
            ARG(0) = 0x09520000u;
            *B(0x09525881u) = 0;
            *B(s0 + 1) = (uint8_t)s2;
            *B(s0 + 2) = 0;
            *B(s0 + 3) = 0;
            goto leave;
        }
    }
    ARG(1) = (uint32_t)S8(s0 + 3);
    {
        int later = ARG(1) != 0;
        ARG(0) += 1;
        if (later) { *B(s0 + 2) = (uint8_t)ARG(0); goto leave; }
    }
    ARG(1) = (uint32_t)S8(s0 + 13);
    ARG(0) = s1;
    ARG(2) = 1; call(c, f_088CD2D8, 0x088CDE08u);
    t0 = get_reg(c, R_T0);
    *B(s0 + 13) = (uint8_t)RESULT;
    ARG(1) = (uint32_t)S8(s0 + 13);
    ARG(0) = s1 + 0x2C;
    ARG(2) = 1; call(c, f_088CD2D8, 0x088CDE1Cu);
    t0 = get_reg(c, R_T0);
    *B(s0 + 13) = (uint8_t)RESULT;
    ARG(0) = *W(s1 + 12) | *W(s1 + 56);
    ARG(1) = ARG(0) & 0x80;
    ARG(0) &= 0x100;
    if (ARG(1) != 0) {
        ARG(0) = (uint32_t)S8(s0 + 13);
        if (ARG(0) == 0) {
            ARG(0) = (uint32_t)S8(s0 + 3) + 1;
            *B(s0 + 3) = (uint8_t)ARG(0);
        } else {
            *B(s0 + 2) = 0;
            *B(s0 + 3) = 0;
            ARG(0) = 0x09520000u;
            *B(0x09525881u) = 0;
        }
        goto leave;
    }
    if (ARG(0) == 0) { ARG(0) = *W(s1 + 12); goto check; }
    *B(s0 + 2) = 0;
    *B(s0 + 3) = 0;
    ARG(0) = 0x09520000u;
    *B(0x09525881u) = 0;
leave:
    ARG(0) = *W(s1 + 12);
check:
    ARG(1) = *W(s1 + 56);
    ARG(0) = (ARG(0) | ARG(1)) & 0x8000;
    {
        int none = ARG(0) == 0;
        ARG(0) = 0x08E70000u;
        if (!none) {
            ARG(0) = 0x08E75910u;
            *H(ARG(0) + 4) = 0;
            *B(s0 + 1) = 0;
            *B(s0 + 2) = 0;
            *B(s0 + 3) = 0;
            *B(s0 + 7) = 0;
            *B(s0 + 8) = 0;
            ARG(0) = 0x09520000u;
            *B(0x09525881u) = 0;
        }
    }
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_s(c, 24, 2);
    frame_take_ra(c, 28);
    frame_free(c, 0x20);
}


#include "step.h"

SFA_FUNC(088CE544, step_088CE544) { run_step(c, *B(ARG(0) + 4), 0x08A3C9ACu, 5, 0x088CE56Cu); }

