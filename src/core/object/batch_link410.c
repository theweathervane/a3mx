/* The link play's lobby: its list of players drawn. Offsets stay numbers until something shows
   what they are.
 */
#include "step.h"
#include "../guest_mem.h"

#define GAME 0x08E75910u
#define NETP 0x09523980u
#define LIST 0x09523720u /* the list's state: +0 its first entry, +8 its lock, +12 the cursor,
                            +14 how many there are, +16 a count of frames, +18 the first one
                            shown */

void f_088D591C(Cpu *c); void f_0880E788(Cpu *c); void f_0880A7B0(Cpu *c); void f_088DDB68(Cpu *c);
void f_089F31AC(Cpu *c); void f_0880A6CC(Cpu *c); void f_088DDC30(Cpu *c); void f_088DC948(Cpu *c);
void f_088D595C(Cpu *c);
void hle_sceKernelWaitSema(Cpu *c); void hle_sceKernelSignalSema(Cpu *c);

/* A box from (x0, y0) to (x1, y1) in the colour given. */
static void box(Cpu *c, uint32_t x0, uint32_t y0, uint32_t x1, uint32_t y1, uint32_t colour, uint32_t back) {
    ARG(0) = x0; ARG(1) = y0; ARG(2) = x1; ARG(3) = y1; c->r[8] = colour; c->r[9] = 0xE;
    c->r[31] = back; f_0880E788(c);
}
/* An entry that is skipped has what hangs from its +148 let go. */
static void entry_release(Cpu *c, gaddr entry, uint32_t back) {
    ARG(0) = *W(entry + 148);
    if (ARG(0) != 0) {
        c->r[31] = back; f_088DDB68(c);
        *W(entry + 148) = 0;
    }
}

/* The lobby's list is drawn: a frame of as many rows as the routine at 0x088D591C says less one
   (lower down for three), each row's box, then up to seven entries from the first one shown,
   which follows the cursor (never more than six above it). Each entry by its kind (+154): 0 a
   player to pick, drawn brighter with the cursor's box (pulsing with the game's frame count)
   when the cursor is on it, and in its "ready" style when its +152 is above 0 and its +144 is
   1; 1 nothing; anything else a seat's label ("1P", "2P"..., unless the link's +43 is 4) with
   its name. A cursor on what cannot be picked moves on by itself (up, or down from the top)
   once the count at +16 runs out. Arrows show when there is more above or below. Last, a small
   box with how many players there are of how many the room takes. The list's lock is held
   while its entries are read. A 0x60 frame keeping s0..s8, with a count at +32, the cursor's
   colour at +40 and the move asked for at +48. */
static void lobby_rows(Cpu *c, int at_name);
SFA_FUNC(088DDDF0, lobby_list_draw) {
    uint32_t sv[10];
    for (int i = 0; i < 8; i++) sv[i] = c->r[16 + i];
    sv[8] = c->r[30]; sv[9] = c->r[31];
    c->r[29] -= 0x60;
    gaddr sp = c->r[29];
    *W(sp + 80) = sv[6];
    c->r[22] = LIST;
    *W(sp + 32) = 0;
    *W(sp + 56) = sv[0]; *W(sp + 60) = sv[1]; *W(sp + 64) = sv[2]; *W(sp + 68) = sv[3];
    *W(sp + 72) = sv[4]; *W(sp + 76) = sv[5]; *W(sp + 84) = sv[7]; *W(sp + 88) = sv[8];
    *W(sp + 92) = sv[9];
    c->r[31] = 0x088DDE30u; f_088D591C(c);
    int32_t rows = (int32_t)c->r[2] - 1;
    c->r[20] = (uint32_t)rows;
    c->r[19] = 0x68;
    c->r[21] = 2;
    c->r[18] = 0xC0000026u;
    *W(sp + 52) = 0x08A3F20Cu;
    uint32_t top_y = rows == 2 ? 0x60 : 0x2E;
    c->r[16] = top_y;
    c->r[17] = top_y;
    int32_t pulse = S8(GAME + 32);
    if (pulse < 0) pulse = (int8_t)(0 - pulse);
    *W(sp + 40) = 0x7A802880u + ((uint32_t)pulse << 24);
    c->r[23] = top_y + (uint32_t)rows * 24;
    box(c, 0x62, top_y - 0x10, 0x11A, c->r[23] - 0xE, 0x2040A0FFu, 0x088DDECCu);
    box(c, 0x5E, top_y - 0x14, 0x116, c->r[23] - 0x11, 0xC0000026u, 0x088DDEE8u);
    c->r[18] = 0x3A010000u;
    if (rows > 0) {
        c->r[18] = 0x3A0080FFu;
        for (c->r[16] = (uint32_t)rows; (int32_t)c->r[16] > 0; c->r[16]--, c->r[17] += 0x18)
            box(c, 0x68, c->r[17], 0x10E, c->r[17] + 4, c->r[18], 0x088DDF14u);
    }
    int32_t cursor = S16(LIST + 12), first = S16(LIST + 18);
    uint32_t y = rows == 2 ? 0x61 : 0x2F;
    *W(sp + 36) = 0x6A;
    *W(sp + 48) = 0;
    c->r[20] = y;
    if (cursor < first) { *H(LIST + 18) = (uint16_t)cursor; first = S16(LIST + 18); }
    else if (first + 6 < cursor) { *H(LIST + 18) = (uint16_t)(cursor - 6); first = S16(LIST + 18); }
    if (first < 0) { *H(LIST + 18) = 0; first = S16(LIST + 18); }
    if (first != 0) {
        ARG(2) = (uint32_t)(int16_t)(y - 0x15); ARG(1) = 0x114; ARG(0) = 5;
        c->r[31] = 0x088DDFA0u; f_0880A7B0(c);
    }
    if (*W(LIST + 8) != 0) {
        ARG(0) = *W(LIST + 8); ARG(1) = 1; ARG(2) = 0;
        c->r[31] = 0x088DDFB4u; hle_sceKernelWaitSema(c);
    }
    gaddr entry = *W(LIST);
    c->r[17] = entry;
    for (c->r[16] = (uint32_t)S16(LIST + 18); entry != 0 && (int32_t)c->r[16] > 0 && *W(entry) != 0; c->r[16]--) {
        entry_release(c, entry, 0x088DDFECu);
        entry = *W(entry);
        c->r[17] = entry;
    }
    c->r[21] = *W(sp + 52);
    ARG(0) = 0x08A012E4u;
    c->r[23] = NETP;
    c->r[19] = 0;
    c->r[30] = 0x1E;
    *W(sp + 44) = ARG(0);
    c->r[6] = 1;
    lobby_rows(c, 0);
}

/* The rows from the first one shown and what follows, register for register (s1 the entry, s3
   the row, s4 its y, s5 the seat labels, s6 LIST, s7 NETP, fp 0x1E; sp + 32 the count, +36 the
   box x, +40 its colour, +44 the label format, +48 the move asked for), so that the original's
   branch into a plain name (s2 the name, s0 its y) can enter here too. */
static void lobby_rows(Cpu *c, int at_name) {
    gaddr sp = c->r[29];
    if (at_name) { ARG(0) = c->r[18]; goto name_plain; }
    for (;;) {
        c->r[8] = *W(sp + 40);
        if (c->r[17] == 0) { ARG(0) = (uint32_t)S16(c->r[22] + 12); break; }
        ARG(0) = (int32_t)c->r[19] < 7;
        if (ARG(0) == 0) { ARG(0) = (uint32_t)S16(c->r[22] + 12); break; }
        ARG(0) = (uint32_t)S8(c->r[17] + 154);
        if (ARG(0) == 0) {
            /* a player to pick */
            c->r[9] = (uint32_t)S16(c->r[17] + 152);
            ARG(0) = (uint32_t)S16(c->r[22] + 18);
            c->r[7] = c->r[20] - 9;
            c->r[5] = (uint32_t)S16(c->r[22] + 12);
            c->r[16] = (uint32_t)(int32_t)(int16_t)c->r[7];
            c->r[18] = c->r[17] + 4;
            ARG(0) = c->r[19] + ARG(0);
            c->r[7] = *W(sp + 36);
            int ready = (int32_t)c->r[9] > 0;
            if (ready) { c->r[9] = *W(c->r[17] + 144); ready = c->r[9] == c->r[6]; }
            if (ready) {
                int on = c->r[5] == ARG(0);
                ARG(0) = c->r[18];
                if (on) {
                    ARG(0) = c->r[7];
                    *H(c->r[22] + 16) = (uint16_t)c->r[30];
                    c->r[7] = c->r[20] + 4; c->r[6] = 0x111; c->r[5] = c->r[20]; c->r[9] = 0xE;
                    c->r[31] = 0x088DE118u; f_0880E788(c);
                    ARG(0) = c->r[18]; c->r[5] = 0x70; c->r[6] = c->r[16]; c->r[7] = 0xA; c->r[8] = 0x10;
                    c->r[31] = 0x088DE130u; f_088DDC30(c);
                    c->r[17] = *W(c->r[17]);
                    goto next;
                }
name_plain:
                c->r[5] = 0x70; c->r[6] = c->r[16]; c->r[7] = 0; c->r[8] = 0x10;
                c->r[31] = 0x088DE150u; f_088DDC30(c);
                c->r[17] = *W(c->r[17]);
                goto next;
            }
            {
                int on = c->r[5] == ARG(0);
                ARG(0) = c->r[18];
                if (on) {
                    /* the cursor on one not ready: it moves on once +16 runs out */
                    ARG(0) = (uint32_t)S16(c->r[22] + 16);
                    int out = ARG(0) == 0;
                    ARG(0) -= 1;
                    if (!out) *H(c->r[22] + 16) = (uint16_t)ARG(0);
                    else {
                        ARG(0) = c->r[6];
                        if (c->r[5] != 0) ARG(0) = 0xFFFFFFFFu;
                        *W(sp + 48) = ARG(0);
                    }
                    ARG(0) = c->r[7];
                    c->r[7] = c->r[20] + 4; c->r[6] = 0x111; c->r[5] = c->r[20]; c->r[9] = 0xE;
                    c->r[31] = 0x088DE19Cu; f_0880E788(c);
                    ARG(0) = c->r[18]; c->r[5] = 0x70; c->r[6] = c->r[16]; c->r[7] = 9; c->r[8] = 0x10;
                    c->r[31] = 0x088DE1B4u; f_088DDC30(c);
                } else {
                    c->r[5] = 0x70; c->r[6] = c->r[16]; c->r[7] = 9; c->r[8] = 0x10;
                    c->r[31] = 0x088DE1E8u; f_088DDC30(c);
                }
                ARG(0) = *B(c->r[23] + 44);
                c->r[5] = 1;
                if (ARG(0) == c->r[5]) {
                    ARG(0) = *W(sp + 32) + 1;
                    *W(sp + 32) = ARG(0);
                }
                c->r[17] = *W(c->r[17]);
                goto next;
            }
        }
        {
            int seat = ARG(0) != c->r[6];
            ARG(0) = c->r[20] - 9;
            if (seat) {
                /* a seat: its label (unless the link's +43 is 4), then the name */
                c->r[5] = *B(c->r[23] + 43);
                c->r[16] = ARG(0) << 16;
                ARG(0) = 4;
                int no_label = c->r[5] == ARG(0);
                c->r[16] = (uint32_t)((int32_t)c->r[16] >> 16);
                if (!no_label) {
                    ARG(0) = *W(sp + 32);
                    c->r[6] = c->r[19] - ARG(0);
                    ARG(0) = *W(c->r[21]);
                    c->r[5] = *W(sp + 44);
                    c->r[6] += 2;
                    c->r[31] = 0x088DE070u; f_089F31AC(c);
                    c->r[5] = c->r[20] - 13;
                    c->r[7] = (uint32_t)(int32_t)(int16_t)c->r[5];
                    ARG(0) = *W(c->r[21]); c->r[5] = 1; c->r[6] = 0x56; c->r[8] = 8;
                    c->r[31] = 0x088DE090u; f_0880A6CC(c);
                }
                ARG(0) = c->r[17] + 4; c->r[5] = 0x70; c->r[6] = c->r[16]; c->r[7] = 0; c->r[8] = 0x10;
                c->r[31] = 0x088DE0A8u; f_088DDC30(c);
            }
        }
        /* the cursor on a seat or an empty row keeps the count full */
        ARG(0) = (uint32_t)S16(c->r[22] + 18);
        c->r[5] = (uint32_t)S16(c->r[22] + 12);
        ARG(0) = c->r[19] + ARG(0);
        if (c->r[5] == ARG(0)) *H(c->r[22] + 16) = (uint16_t)c->r[30];
        c->r[17] = *W(c->r[17]);
next:
        c->r[20] += 0x18;
        c->r[19] += 1;
        c->r[21] += 4;
        c->r[6] = 1;
    }
    /* a cursor outside what is shown moves on by itself too */
    c->r[5] = (uint32_t)S16(c->r[22] + 18);
    c->r[6] = (int32_t)ARG(0) < (int32_t)c->r[5];
    c->r[5] += c->r[19];
    if (c->r[6] != 0 || (c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5]) == 0) {
        c->r[5] = (uint32_t)S16(c->r[22] + 16);
        if (c->r[5] != 0) {
            ARG(0) = c->r[5] - 1;
            *H(c->r[22] + 16) = (uint16_t)ARG(0);
        } else {
            c->r[5] = ARG(0);
            ARG(0) = 1;
            if (c->r[5] != 0) ARG(0) = 0xFFFFFFFFu;
            *W(sp + 48) = ARG(0);
        }
    }
    c->r[16] = *W(sp + 48);
    if (c->r[17] != 0) {
        /* more below: the arrow, and the rest let go */
        ARG(0) = c->r[20] - 0x22;
        c->r[6] = (uint32_t)(int32_t)(int16_t)ARG(0);
        c->r[5] = 0x114; ARG(0) = 4;
        c->r[31] = 0x088DE284u; f_0880A7B0(c);
        ARG(0) = *W(c->r[17] + 148);
        for (;;) {
            if (ARG(0) != 0) {
                c->r[31] = 0x088DE298u; f_088DDB68(c);
                *W(c->r[17] + 148) = 0;
            }
            c->r[17] = *W(c->r[17]);
            if (c->r[17] == 0) break;
            ARG(0) = *W(c->r[17] + 148);
        }
    }
    ARG(0) = *W(c->r[22] + 8);
    if (ARG(0) != 0) { c->r[5] = 1; c->r[31] = 0x088DE2BCu; hle_sceKernelSignalSema(c); }
    c->r[8] = 0x20410000u;
    if (c->r[16] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x088DE2CCu; f_088DC948(c); c->r[8] = 0x20410000u; }
    ARG(0) = 0x11F; c->r[5] = 0xB3; c->r[6] = 0x175; c->r[7] = 0xC9; c->r[9] = 0xE; c->r[8] = 0x2040A0FFu;
    c->r[31] = 0x088DE2ECu; f_0880E788(c);
    ARG(0) = 0x11D; c->r[5] = 0xB1; c->r[6] = 0x173; c->r[7] = 0xC7; c->r[9] = 0xE; c->r[8] = 0xC0000026u;
    c->r[31] = 0x088DE30Cu; f_0880E788(c);
    /* the players count: how many there are of how many the room takes */
    ARG(0) = *W(sp + 32);
    c->r[5] = (uint32_t)S16(c->r[22] + 14);
    c->r[6] = 0x08A40000u;
    c->r[17] = c->r[5] - ARG(0);
    ARG(0) = 0x08A00000u;
    c->r[16] = 0x08A3EB60u;
    c->r[18] = 0x08A012E8u;
    c->r[31] = 0x088DE32Cu; f_088D595C(c);
    c->r[7] = c->r[2] - 1;
    ARG(0) = c->r[16]; c->r[5] = c->r[18]; c->r[6] = c->r[17];
    c->r[31] = 0x088DE340u; f_089F31AC(c);
    c->r[6] = 0x120; c->r[7] = 0xB4; ARG(0) = c->r[16]; c->r[5] = 2; c->r[8] = 4;
    c->r[31] = 0x088DE358u; f_0880A6CC(c);
    c->r[16] = *W(sp + 56); c->r[17] = *W(sp + 60); c->r[18] = *W(sp + 64); c->r[19] = *W(sp + 68);
    c->r[20] = *W(sp + 72); c->r[21] = *W(sp + 76); c->r[22] = *W(sp + 80); c->r[23] = *W(sp + 84);
    c->r[30] = *W(sp + 88); c->r[31] = *W(sp + 92);
    c->r[29] += 0x60;
}
/* Where the original branches in to draw a plain name (s2 the name, s0 its y). */
SFA_FUNC(088DE138, lobby_list_at_name) { lobby_rows(c, 1); }
