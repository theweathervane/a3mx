/* Still longer character and object steps no scenario reaches, each written by hand from its translation,
 * the registers each leaves set kept as the PSP code leaves them. Checked with the snapshot test
 * (snaptest.c) where it can run them.
 */
#include "step.h"
#include "../guest_mem.h"

void f_08861848(Cpu *c); void f_0886163C(Cpu *c); void f_088616EC(Cpu *c); void f_08861674(Cpu *c);
void f_0886469C(Cpu *c); void f_0886DB2C(Cpu *c); void f_0886A530(Cpu *c); void f_08862004(Cpu *c);
void f_0886B144(Cpu *c); void f_0886DDCC(Cpu *c); void f_0886DEC8(Cpu *c); void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c); void f_08821424(Cpu *c); void f_0887C614(Cpu *c); void f_08864740(Cpu *c);
void f_088D3EC0(Cpu *c); void f_0886CA2C(Cpu *c);

void f_08863114(Cpu *c); void f_088D3A64(Cpu *c); void f_0886D468(Cpu *c); void f_088370D8(Cpu *c);
void f_088D31AC(Cpu *c); void f_08821368(Cpu *c); void f_088D2E04(Cpu *c); void f_089D8C40(Cpu *c);
void f_08821AA8(Cpu *c); void f_08821044(Cpu *c);

void f_0886B68C(Cpu *c); void f_0886E3CC(Cpu *c); void f_0887DD30(Cpu *c); void f_0887C408(Cpu *c);
void f_0882196C(Cpu *c); void f_08822EAC(Cpu *c); void f_0886E294(Cpu *c); void f_0886AE04(Cpu *c);
void f_0886C6EC(Cpu *c); void f_0886D2EC(Cpu *c); void f_08837098(Cpu *c); void f_08863A50(Cpu *c);
void f_088D35D0(Cpu *c); void f_088D36D0(Cpu *c); void f_08821330(Cpu *c); void f_0886BB1C(Cpu *c);
void f_088768F0(Cpu *c); void f_0887684C(Cpu *c); void f_0887DF88(Cpu *c); void f_088231C8(Cpu *c);
void f_08821A64(Cpu *c); void f_08863114(Cpu *c); void f_0886A6D4(Cpu *c); void f_0887FD2C(Cpu *c);
void f_0880A6CC(Cpu *c); void f_0880AEA8(Cpu *c); void f_08822D2C(Cpu *c); void f_089426E4(Cpu *c);
void f_088D3A64(Cpu *c); void f_088D2E04(Cpu *c); void f_088D31AC(Cpu *c); void f_08821AA8(Cpu *c);

void f_0887C4CC(Cpu *c);

/* The grid cursor's move sound (0x0887C4CC (0, 0x38, 0xC0)). */
static void grid_beep(Cpu *c, uint32_t back) {
    ARG(0) = 0; c->r[5] = 0x38; c->r[6] = 0xC0;
    c->r[31] = back; f_0887C4CC(c);
}

/* A grid axis stepped back, wrapping below 0 to last. */
static void grid_back(Cpu *c, uint32_t at, uint32_t last) {
    ARG(0) = (uint32_t)S8(at) - 1;
    c->r[5] = ARG(0) << 24;
    *B(at) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 24);
    int wrap = (int32_t)ARG(0) < 0;
    ARG(0) = last;
    if (wrap) *B(at) = (uint8_t)ARG(0);
}

/* A grid axis stepped on, wrapping at n to 0. */
static void grid_on(Cpu *c, uint32_t at, int32_t n) {
    ARG(0) = (uint32_t)S8(at) + 1;
    c->r[5] = ARG(0) << 24;
    *B(at) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 24);
    ARG(0) = (int32_t)ARG(0) < n;
    if (ARG(0) == 0) *B(at) = 0;
}

/* A press: the sound, the repeat delay (0x08B02E70's +6) set to 20 and the axis stepped. */
static void grid_press(Cpu *c, uint32_t back) {
    grid_beep(c, back);
    c->r[5] = 0x08B02E70u;
    ARG(0) = 0x14;
    *B(c->r[5] + 6) = (uint8_t)ARG(0);
}

/* A hold: the repeat delay counted down; when it runs out the sound, the delay set to 6 and 1
 * returned for the axis to step. */
static int grid_hold(Cpu *c, uint32_t back) {
    c->r[17] = 0x08B02E70u;
    ARG(0) = (uint32_t)S8(c->r[17] + 6) - 1;
    c->r[5] = ARG(0) << 24;
    *B(c->r[17] + 6) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 24);
    int wait = (int32_t)ARG(0) >= 0;
    ARG(0) = 0;
    if (wait) return 0;
    c->r[5] = 0x38; c->r[6] = 0xC0;
    c->r[31] = back; f_0887C4CC(c);
    ARG(0) = 6;
    *B(c->r[17] + 6) = (uint8_t)ARG(0);
    return 1;
}

/* (pad, grid): the 2 x 3 grid cursor: the pad's 44 bytes kept at +60 (+72 the presses, +64 the held
 * buttons); up / down (2 / 1) step the row (+7, 0..1) and right / left (8 / 4) the column (+8, 0..2),
 * a press at once and a hold after the repeat delay; one move a frame, in that order (s0, s1 and ra
 * kept at +104, 0x80 frame). */
SFA_FUNC(088CD490, grid_cursor) {
    c->r[29] -= 0x80;
    c->r[6] = *W(ARG(0));
    c->r[7] = *W(ARG(0) + 4);
    c->r[8] = *W(ARG(0) + 12);
    c->r[9] = *W(ARG(0) + 8);
    *W(c->r[29] + 60) = c->r[6];
    *W(c->r[29] + 64) = c->r[7];
    c->r[6] = *W(ARG(0) + 16);
    *W(c->r[29] + 72) = c->r[8];
    *W(c->r[29] + 68) = c->r[9];
    c->r[7] = *W(ARG(0) + 20);
    c->r[8] = *W(ARG(0) + 24);
    *W(c->r[29] + 76) = c->r[6];
    c->r[6] = *W(ARG(0) + 28);
    *W(c->r[29] + 80) = c->r[7];
    c->r[7] = *W(ARG(0) + 32);
    *W(c->r[29] + 84) = c->r[8];
    c->r[8] = *W(ARG(0) + 36);
    *W(c->r[29] + 88) = c->r[6];
    c->r[6] = *W(ARG(0) + 40);
    *W(c->r[29] + 92) = c->r[7];
    ARG(0) = *W(c->r[29] + 72);
    *W(c->r[29] + 96) = c->r[8];
    *W(c->r[29] + 100) = c->r[6];
    *W(c->r[29] + 104) = c->r[16];
    *W(c->r[29] + 108) = c->r[17];
    *W(c->r[29] + 112) = c->r[31];
    c->r[16] = c->r[5];
    uint32_t row = c->r[16] + 7, col = c->r[16] + 8;
    c->r[6] = ARG(0) & 2;
    if (c->r[6] != 0) { grid_press(c, 0x088CD518u); grid_back(c, row, 1); goto out; }
    c->r[5] = ARG(0) & 1;
    if (c->r[5] != 0) { grid_press(c, 0x088CD568u); grid_on(c, row, 2); goto out; }
    c->r[5] = *W(c->r[29] + 64);
    c->r[6] = c->r[5] & 2;
    int held2 = c->r[6] != 0;
    c->r[6] = c->r[5] & 1;
    if (held2) { if (grid_hold(c, 0x088CD5DCu)) grid_back(c, row, 1); goto out; }
    int held1 = c->r[6] != 0;
    c->r[6] = ARG(0) & 8;
    if (held1) { if (grid_hold(c, 0x088CD640u)) grid_on(c, row, 2); goto out; }
    ARG(0) &= 4;
    if (c->r[6] != 0) { grid_press(c, 0x088CD688u); grid_back(c, col, 2); goto out; }
    int press4 = ARG(0) != 0;
    ARG(0) = c->r[5] & 8;
    if (press4) { grid_press(c, 0x088CD6D4u); grid_on(c, col, 3); goto out; }
    int held8 = ARG(0) != 0;
    ARG(0) = c->r[5] & 4;
    if (held8) { if (grid_hold(c, 0x088CD744u)) grid_back(c, col, 2); goto out; }
    int held4 = ARG(0) != 0;
    c->r[17] = 0x08B00000u;
    if (held4 && grid_hold(c, 0x088CD7A4u)) grid_on(c, col, 3);
out:
    c->r[16] = *W(c->r[29] + 104);
    c->r[17] = *W(c->r[29] + 108);
    c->r[31] = *W(c->r[29] + 112);
    c->r[29] += 0x80;
}

/* A three-digit count (at most 999) written from r7: the hundreds from the digit table at r2, the tens
 * from r10's table (r2's when there are no hundreds), r7 left at the units, r6 the count mod 100. */
static void count_digits(Cpu *c) {
    c->r[12] = 100;
    DIV(c, c->r[6], c->r[12]);
    c->r[13] = c->r[6];
    c->r[14] = c->lo;
    DIV(c, c->r[6], c->r[12]);
    c->r[6] = (uint32_t)S8(c->r[14] + c->r[2]);
    *B(c->r[7]) = (uint8_t)c->r[6];
    c->r[7] += 1;
    c->r[6] = c->hi;
    DIV(c, c->r[13], c->r[12]);
    c->r[12] = c->lo;
    c->r[6] &= 0xFFFF;
    DIV(c, c->r[6], c->r[11]);
    if (c->r[12] != 0) {
        c->r[2] = c->lo + c->r[10];
    } else {
        c->r[12] = c->lo;
        c->r[2] = c->r[12] + c->r[2];
    }
    c->r[2] = (uint32_t)S8(c->r[2]);
    *B(c->r[7]) = (uint8_t)c->r[2];
    c->r[7] += 1;
}

/* (fighter, y): the fighter's corner count when the round's banner (0x092E1228's +36) is off and the
 * fighter is in play (+373 clear; in mode 7 with +79 4 / 5 also a computer side once +16 is set):
 * in mode 7 the combo / time count (+20 + 1, or +79's 0x08A25A80 / 0x08A25A88 texts for kinds below
 * 7 / 7..8 with 0x095179E0's +10 + +108) as three digits, drawn (0x0880A6CC (text, 1, y, 0, 5)) unless
 * 0x08E75910's +32 has 0x40; otherwise the score (+352) as up to seven digits (spaces before the
 * first, '0' when none) in 0x08A25A84's text, drawn the same (s0 and ra kept at +32, 0x30 frame). */
SFA_FUNC(08887798, corner_count) {
    c->r[29] -= 0x30;
    c->r[7] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[7] + 36);
    c->r[5] <<= 16;
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 36) = c->r[31];
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> 16);
    if (c->r[6] != 0) goto out;
    c->r[8] = 0x08E75910u;
    c->r[10] = (uint32_t)S8(c->r[8] + 114);
    c->r[9] = 0;
    c->r[3] = 7;
    c->r[6] = (uint32_t)S8(c->r[7] + 16);
    int cpu_side = 0;
    if (c->r[10] == c->r[3]) {
        c->r[2] = (uint32_t)S8(c->r[7] + 79);
        c->r[11] = 4;
        int k4 = c->r[2] == c->r[11];
        c->r[11] = 5;
        if (k4 || c->r[2] == c->r[11]) {
            c->r[11] = (uint32_t)S8(ARG(0) + 373);
            if (c->r[11] == 0 && c->r[6] != 0) { c->r[9] = 1; cpu_side = 1; }
        }
    }
    if (!cpu_side) {
        if (c->r[6] != 0) goto out;
        c->r[6] = (uint32_t)S8(ARG(0) + 373);
        if (c->r[6] != 0) goto out;
    }
    c->r[11] = 0x08A20000u;
    if (c->r[10] != c->r[3]) goto score;
    c->r[6] = ((uint32_t)S16(c->r[7] + 20) + 1) & 0xFFFF;
    c->r[2] = (uint32_t)S8(c->r[7] + 79);
    if (c->r[6] == 0 && c->r[2] == 0) goto no_count;
    c->r[10] = 0x08A20000u;
    c->r[12] = (int32_t)c->r[2] < 7;
    c->r[11] = 0xA;
    c->r[10] = 0x08A25A96u;
    if (c->r[12] != 0) {
        c->r[7] = 0x08A20000u;
        c->r[3] = *W(c->r[7] + 23168);
        c->r[2] = 0x08A20000u;
        c->r[12] = (int32_t)c->r[6] < 1000;
        c->r[7] = c->r[3] + 5;
        c->r[2] = 0x08A25A8Cu;
        if (c->r[12] == 0) c->r[6] = 999;
        count_digits(c);
    } else {
        int k7 = c->r[2] == c->r[3];
        c->r[3] = 8;
        if (k7 || c->r[2] == c->r[3]) {
            c->r[6] = 0x08A25A80u;
            c->r[3] = *W(c->r[6] + 8);
            c->r[6] = (uint32_t)S8(c->r[7] + 108);
            c->r[7] = (uint32_t)S16(0x095179E0u + 10);
            c->r[2] = 0x08A20000u;
            c->r[6] = (c->r[7] + c->r[6]) & 0xFFFF;
            c->r[7] = (int32_t)c->r[6] < 1000;
            c->r[2] = 0x08A25A8Cu;
            if (c->r[7] == 0) c->r[6] = 999;
            c->r[7] = c->r[3];
            count_digits(c);
        }
    }
    DIV(c, c->r[6], c->r[11]);
    c->r[6] = (uint32_t)S8(c->hi + c->r[10]);
    *B(c->r[7]) = (uint8_t)c->r[6];
    *B(c->r[3] + 8) = 0;
    if (c->r[9] == 0) {
        c->r[6] = *B(c->r[8] + 32) & 0x40;
        if (c->r[6] != 0) goto no_count;
    }
    c->r[6] = c->r[5];
    c->r[16] = 1;
    ARG(0) = c->r[3];
    c->r[5] = 1; c->r[7] = 0; c->r[8] = 5;
    c->r[31] = 0x08887A04u; f_0880A6CC(c);
    ARG(0) = 7;
    *B(c->r[2] + 3) = (uint8_t)ARG(0);
    *B(c->r[2] + 12) = (uint8_t)c->r[16];
    goto out;
no_count:
    if (c->r[9] != 0) goto out;
    c->r[11] = 0x08A20000u;
score:
    c->r[11] += 0x5A80;
    c->r[7] = *W(c->r[11] + 4);
    c->r[9] = *W(ARG(0) + 352);
    c->r[10] = 1000000;
    c->r[2] = 0; c->r[6] = 0; c->r[8] = 0x20; ARG(0) = 0xA;
    do {
        DIVU(c, c->r[9], c->r[10]);
        c->r[12] = c->lo | c->r[2];
        c->r[3] = c->r[7] + 1;
        if (c->r[12] == 0) {
            *B(c->r[7]) = (uint8_t)c->r[8];
        } else {
            DIVU(c, c->r[9], c->r[10]);
            c->r[2] = 1;
            c->r[12] = c->lo + 0x30;
            *B(c->r[7]) = (uint8_t)c->r[12];
        }
        c->r[7] = c->r[3];
        DIVU(c, c->r[9], c->r[10]);
        c->r[6] = (c->r[6] + 1) & 0xFFFF;
        c->r[3] = (int32_t)c->r[6] < 7;
        c->r[9] = c->hi;
        DIVU(c, c->r[10], ARG(0));
        c->r[10] = c->lo;
    } while (c->r[3] != 0);
    c->r[6] = c->r[5];
    if (c->r[2] == 0) { ARG(0) = 0x30; *B(c->r[7] - 1) = (uint8_t)ARG(0); }
    *B(c->r[7]) = 0;
    ARG(0) = *W(c->r[11] + 4);
    c->r[16] = 1; c->r[5] = 1; c->r[7] = 0; c->r[8] = 5;
    c->r[31] = 0x08887AE0u; f_0880A6CC(c);
    ARG(0) = 7;
    *B(c->r[2] + 3) = (uint8_t)ARG(0);
    *B(c->r[2] + 12) = (uint8_t)c->r[16];
out:
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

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

void f_088231C8(Cpu *c); void f_08821368(Cpu *c);

/* A random 0..3 entry of one of the stack's halfword tables (at sp + t), by 0x08821368. */
static uint32_t flier_pick(Cpu *c, uint32_t t) {
    ARG(0) = c->r[2] & 3;
    ARG(0) += ARG(0);
    ARG(0) = c->r[29] + ARG(0);
    return (uint32_t)S16(ARG(0) + t);
}

/* (flier, +3 its kind): a background flier. Step 0 waits a random 0..63 frames (+82) on its look
 * (0x08A37968 + 48's list by kind), then sets it up: layer +9 3 / 2 / 2 by kind, a random rise
 * (-0x2000..-0x5000 at +96), fall (+100, 0xA00..0xD00) and pull (+108, 0x100..0x160), and starts it
 * 200 + 0..31 left of the camera (0x092E88A0's +18) at 24 - 0..31 moving right for even kinds, or
 * 480 + 0..31 right at 24 + 0..31 moving left for odd ones. Step 1 moves it (paused while 0x092E1228's
 * +37 or +52 is set) until it passes 0x200 right / 0x80 left of the camera or drops to y 337, then it
 * is freed (0x088231C8) (s0..s2 and ra kept at +44, 0x40 frame). */
SFA_FUNC(088B5BB0, background_flier) {
    static const uint16_t rise[4] = { 0xE000, 0xD000, 0xC000, 0xB000 };
    static const uint16_t fall[4] = { 0xA00, 0xB00, 0xC00, 0xD00 };
    static const uint16_t pull[4] = { 0x100, 0x120, 0x140, 0x160 };
    c->r[29] -= 0x40;
    *W(c->r[29] + 44) = c->r[16];
    c->r[16] = ARG(0);
    for (int i = 0; i < 4; i++) {
        *H(c->r[29] + 16 + 2 * i) = rise[i];
        *H(c->r[29] + 24 + 2 * i) = fall[i];
        *H(c->r[29] + 32 + 2 * i) = pull[i];
    }
    ARG(0) = 3; c->r[5] = 2;
    *B(c->r[29] + 40) = (uint8_t)ARG(0);
    *B(c->r[29] + 41) = (uint8_t)c->r[5];
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 48) = c->r[17];
    *W(c->r[29] + 52) = c->r[18];
    *W(c->r[29] + 56) = c->r[31];
    *B(c->r[29] + 42) = (uint8_t)c->r[5];
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[17] = 0x08A37968u;
        if (ARG(0) == 0) {
            ARG(0) = 1;
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            c->r[31] = 0x088B5C60u; f_08821368(c);
            ARG(0) = *B(c->r[16] + 3);
            c->r[5] = c->r[2] & 0x3F;
            ARG(0) <<= 2;
            *H(c->r[16] + 82) = (uint16_t)c->r[5];
            c->r[17] = *W(ARG(0) + c->r[17] + 48);
        } else if (ARG(0) == 1) {
            c->r[5] = 1;
            c->r[18] = *B(c->r[16] + 3);
            ARG(0) = (uint32_t)S16(c->r[16] + 82);
            c->r[18] = (c->r[18] << 2) + c->r[17];
            if (ARG(0) == 0) { ARG(0) = 2; *B(c->r[16] + 5) = (uint8_t)ARG(0); }
            else { ARG(0) -= 1; *H(c->r[16] + 82) = (uint16_t)ARG(0); }
            c->r[17] = *W(c->r[18] + 48);
        } else {
            c->r[5] = 1;
            c->r[18] = *B(c->r[16] + 3);
            *B(c->r[16] + 15) = (uint8_t)c->r[5];
            ARG(0) = (uint32_t)((int32_t)c->r[18] >> 1);
            *B(c->r[16] + 4) = (uint8_t)c->r[5];
            ARG(0) = c->r[29] + ARG(0);
            *B(c->r[16] + 5) = 0;
            ARG(0) = (uint32_t)S8(ARG(0) + 40);
            *B(c->r[16] + 78) = 0;
            *B(c->r[16] + 9) = (uint8_t)ARG(0);
            ARG(0) = 2;
            *B(c->r[16] + 11) = 0;
            *B(c->r[16] + 14) = (uint8_t)ARG(0);
            ARG(0) = 7;
            *H(c->r[16] + 26) = 0;
            c->r[6] = 4;
            *H(c->r[16] + 24) = (uint16_t)ARG(0);
            ARG(0) = 4;
            *H(c->r[16] + 38) = (uint16_t)c->r[6];
            c->r[6] = 7;
            *H(c->r[16] + 86) = (uint16_t)ARG(0);
            *W(c->r[16] + 148) = c->r[6];
            *W(c->r[16] + 164) = c->r[5];
            c->r[31] = 0x088B5D14u; f_08821368(c);
            *W(c->r[16] + 100) = flier_pick(c, 24);
            c->r[31] = 0x088B5D2Cu; f_08821368(c);
            ARG(0) = flier_pick(c, 32);
            c->r[5] = *B(c->r[16] + 3);
            c->r[6] = 0x092F0000u;
            *W(c->r[16] + 108) = ARG(0);
            c->r[18] = 0x092E88A0u;
            ARG(0) = c->r[5] & 1;
            c->r[18] = (uint32_t)S16(c->r[18] + 18);
            if (ARG(0) == 0) {
                c->r[31] = 0x088B5D70u; f_08821368(c);
                ARG(0) = c->r[18] - (c->r[2] & 0x1F) - 200;
                *H(c->r[16] + 18) = (uint16_t)ARG(0);
                c->r[31] = 0x088B5D84u; f_08821368(c);
                ARG(0) = c->r[2] & 0x1F;
                c->r[5] = 0x18;
                ARG(0) = c->r[5] - ARG(0);
                *H(c->r[16] + 22) = (uint16_t)ARG(0);
                c->r[31] = 0x088B5D98u; f_08821368(c);
                ARG(0) = flier_pick(c, 16);
                c->r[5] = *B(c->r[16] + 3);
                *W(c->r[16] + 96) = ARG(0);
                c->r[6] = 0x200;
            } else {
                c->r[31] = 0x088B5DD0u; f_08821368(c);
                ARG(0) = c->r[18] + (c->r[2] & 0x1F) + 0x1E0;
                *H(c->r[16] + 18) = (uint16_t)ARG(0);
                c->r[31] = 0x088B5DE4u; f_08821368(c);
                ARG(0) = (c->r[2] & 0x1F) + 0x18;
                *H(c->r[16] + 22) = (uint16_t)ARG(0);
                c->r[31] = 0x088B5DF4u; f_08821368(c);
                ARG(0) = flier_pick(c, 16);
                c->r[5] = *B(c->r[16] + 3);
                ARG(0) = 0 - ARG(0);
                *W(c->r[16] + 96) = ARG(0);
                c->r[6] = 0xFFFFFE00u;
            }
            ARG(0) = c->r[5] << 2;
            *W(c->r[16] + 104) = c->r[6];
            c->r[17] = *W(ARG(0) + c->r[17] + 48);
        }
        ARG(0) = c->r[16]; c->r[5] = c->r[17];
        c->r[31] = 0x088B5E30u; f_0882196C(c);
        goto out;
    }
    c->r[5] = 1;
    if (ARG(0) != c->r[5]) {
        c->r[5] = 0x092E0000u;
        ARG(0) = c->r[16]; c->r[31] = 0x088B5F30u; f_088231C8(c);
        goto out;
    }
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[5] + 37);
    c->r[5] = (uint32_t)S8(c->r[5] + 52);
    c->r[5] = c->r[6] | c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = *W(c->r[16] + 16);
        c->r[6] = *W(c->r[16] + 96);
        c->r[7] = *W(c->r[16] + 104);
        c->r[5] += c->r[6];
        c->r[8] = *W(c->r[16] + 20);
        *W(c->r[16] + 16) = c->r[5];
        c->r[5] = c->r[6] + c->r[7];
        c->r[6] = *W(c->r[16] + 100);
        *W(c->r[16] + 96) = c->r[5];
        c->r[5] = *W(c->r[16] + 108);
        c->r[7] = c->r[8] + c->r[6];
        *W(c->r[16] + 20) = c->r[7];
        c->r[5] = c->r[6] + c->r[5];
        c->r[8] = *B(c->r[16] + 3);
        *W(c->r[16] + 100) = c->r[5];
        c->r[5] = (uint32_t)S16(0x092E88A0u + 18);
        c->r[7] = c->r[8] & 1;
        c->r[6] = (uint32_t)S16(c->r[16] + 18);
        int gone;
        if (c->r[7] == 0) {
            c->r[5] += 0x200;
            c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
        } else {
            c->r[5] -= 0x80;
            c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
        }
        gone = c->r[5] != 0;
        if (!gone) {
            c->r[5] = (uint32_t)S16(c->r[16] + 22);
            c->r[5] = (int32_t)c->r[5] < 337;
            gone = c->r[5] == 0;
        }
        if (gone) { ARG(0) += 1; *B(c->r[16] + 4) = (uint8_t)ARG(0); }
        ARG(0) = c->r[16]; c->r[31] = 0x088B5F18u; f_088219B0(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x088B5F20u; f_088215C4(c);
out:
    c->r[16] = *W(c->r[29] + 44);
    c->r[17] = *W(c->r[29] + 48);
    c->r[18] = *W(c->r[29] + 52);
    c->r[31] = *W(c->r[29] + 56);
    c->r[29] += 0x40;
}

/* A gauge colour's red (+36), green (+42) and blue (+48) bytes copied to its other three corners
 * (r[a] red then blue, r[g] green). */
static void gauge_spread(Cpu *c, uint32_t at, int a, int g) {
    c->r[a] = *B(at + 36);
    c->r[g] = *B(at + 42);
    *B(at + 39) = (uint8_t)c->r[a]; *B(at + 38) = (uint8_t)c->r[a]; *B(at + 37) = (uint8_t)c->r[a];
    *B(at + 45) = (uint8_t)c->r[g];
    c->r[a] = *B(at + 48);
    *B(at + 44) = (uint8_t)c->r[g]; *B(at + 43) = (uint8_t)c->r[g];
    *B(at + 51) = (uint8_t)c->r[a]; *B(at + 50) = (uint8_t)c->r[a]; *B(at + 49) = (uint8_t)c->r[a];
}

/* A 15-bit colour (r8) split into the gauge's red, green and blue bytes. */
static void gauge_colour(Cpu *c, uint32_t at) {
    c->r[9] = (c->r[8] & 0x7C00) >> 7;
    c->r[2] = c->r[8] & 0x3E0;
    *B(at + 48) = (uint8_t)c->r[9];
    c->r[9] = c->r[2] >> 2;
    c->r[8] &= 0x1F;
    *B(at + 42) = (uint8_t)c->r[9];
    c->r[8] <<= 3;
    *B(at + 36) = (uint8_t)c->r[8];
    gauge_spread(c, at, 8, 9);
}

/* The gauge's colour at half brightness. */
static void gauge_dim(Cpu *c, uint32_t at) {
    c->r[5] = *B(at + 48);
    c->r[7] = *B(at + 42);
    c->r[5] >>= 1;
    c->r[8] = *B(at + 36);
    *B(at + 48) = (uint8_t)c->r[5];
    c->r[5] = c->r[7] >> 1;
    *B(at + 42) = (uint8_t)c->r[5];
    c->r[5] = c->r[8] >> 1;
    *B(at + 36) = (uint8_t)c->r[5];
    gauge_spread(c, at, 5, 7);
}

/* Whether the gauges are dimmed: the fighter's partner (+92) not in play (+237 clear) while
 * 0x08E75910's +89 or +145 is set, or in play. */
static int gauge_dimmed(Cpu *c) {
    c->r[5] = (uint32_t)S8(c->r[5] + 237);
    int on = c->r[5] != 0;
    c->r[5] = 0x08E70000u;
    if (on) return 1;
    c->r[5] = 0x08E75910u;
    c->r[7] = (uint32_t)S8(c->r[5] + 89);
    if (c->r[7] != 0) return 1;
    c->r[5] = (uint32_t)S8(c->r[5] + 145);
    return c->r[5] != 0;
}

/* (tail, a0 the gauge set, a1 the fighter, a2 the side, a3 the gauges, t0 the colours, t1 the width,
 * t2 the level): a side's level gauge (+0x3F4 left / +0xA34 right): its width (+14) and colour (the
 * level's from t0 +508 / +572) set, full white (width 0x90) when the fighter is in play and the
 * gauges' +9 has bit 0, dimmed by the partner; its x (0xB1 - width left, 0xCF right) and its
 * palette (a0's +64 entry 22 - level % 8, 32 bytes each) loaded (0x0880AEA8, slot 0xF / 0x11). */
SFA_FUNC(08890508, level_gauge) {
    c->r[11] = c->r[10];
    c->r[10] = 0x16;
    if ((int32_t)c->r[11] >= 0) {
        c->r[11] &= 7;
    } else {
        c->r[11] = 0 - ((0 - c->r[11]) & 7);
    }
    c->r[10] = (c->r[10] - c->r[11]) & 0xFFFF;
    c->r[11] = c->r[10] << 5;
    int right = c->r[6] != 0;
    c->r[10] = c->r[7] + (right ? 0xA34 : 0x3F4);
    *H(c->r[10] + 14) = (uint16_t)c->r[9];
    c->r[8] = *H(c->r[8] + (right ? 572 : 508));
    gauge_colour(c, c->r[10]);
    c->r[8] = (uint32_t)S8(c->r[5] + 237);
    if (c->r[8] != 0) {
        c->r[8] = *B(c->r[7] + 9) & 1;
        c->r[7] = 0x90;
        if (c->r[8] != 0) {
            if (!right) {
                *H(c->r[10] + 14) = (uint16_t)c->r[7];
                c->r[7] = (uint32_t)S16(c->r[10] + 14);
                c->r[9] = 0xFF;
                *B(c->r[10] + 48) = (uint8_t)c->r[9];
                c->r[8] = 0xB0;
                *B(c->r[10] + 42) = (uint8_t)c->r[9];
                c->r[7] = c->r[8] - c->r[7];
                *B(c->r[10] + 36) = (uint8_t)c->r[9];
                *H(c->r[10] + 6) = (uint16_t)c->r[7];
            } else {
                c->r[8] = 0xFF;
                *B(c->r[10] + 48) = (uint8_t)c->r[8];
                *B(c->r[10] + 42) = (uint8_t)c->r[8];
                *B(c->r[10] + 36) = (uint8_t)c->r[8];
                *H(c->r[10] + 14) = (uint16_t)c->r[7];
            }
            gauge_spread(c, c->r[10], 7, 8);
        } else {
            *H(c->r[10] + 14) = (uint16_t)c->r[7];
        }
    }
    c->r[5] = *W(c->r[5] + 92);
    if (!right) {
        if (gauge_dimmed(c)) gauge_dim(c, c->r[10]);
        c->r[5] = (uint32_t)S16(c->r[10] + 14);
        c->r[7] = 0xB1;
        c->r[5] = c->r[7] - c->r[5];
    } else {
        if (gauge_dimmed(c)) gauge_dim(c, c->r[10]);
        c->r[5] = 0xCF;
    }
    *H(c->r[10] + 6) = (uint16_t)c->r[5];
    c->r[10] = *W(ARG(0) + 64) + c->r[11];
    ARG(0) = 0;
    c->r[5] = c->r[10]; c->r[6] = 0; c->r[7] = right ? 0x11 : 0xF; c->r[8] = 1;
    c->r[31] = right ? 0x08890860u : 0x08890840u; f_0880AEA8(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* A text drawn by 0x0880A6CC (text, align, x, y, 0xB) and given layer 5. */
static void info_text(Cpu *c, uint32_t text, uint32_t align, uint32_t x, uint32_t y, uint32_t back) {
    ARG(0) = text; c->r[5] = align; c->r[6] = x; c->r[7] = y; c->r[8] = 0xB;
    c->r[31] = back; f_0880A6CC(c);
    *B(c->r[2] + 3) = (uint8_t)c->r[21];
}

/* A shown count: the stored count + 1 (as a signed byte), at most 99. */
static uint32_t info_count(Cpu *c, uint32_t v) {
    v = (uint32_t)(int32_t)(int8_t)(v + 1);
    if (!((int32_t)v < 99)) v = 99;
    return v;
}

/* (): the training info panel for the side 0x08E75910's +53 picks (0x092E3EA0 / 0x092E4338's +784
 * record): the level (+4 + 1, at 0x90, 0x17), the mode name (+2, at 0xE0, 0x18) and that mode's count
 * (+6 + mode, at 0x138, 0x17); then 0x09517A78's current list (+852 entry +894): each of its entries
 * (+7 + 1, 0x18 bytes) not hidden (+15 >= 0) as a row from y 0xA7 down 0x10: the bullet, the
 * command (kinds 8 / 0xC / 0x15 two parts from 0x08A126D0 by +15 / +18, others one) and its name
 * (0x08A12934 by +13); and the page text (0x08A12778 by +856 and +894) unless +856 is 5 (s0..s7, fp
 * and ra kept at +44, 0x60 frame). */
SFA_FUNC(08841214, training_info) {
    c->r[29] -= 0x60;
    ARG(0) = 0x08E75910u;
    c->r[5] = 0x09510000u;
    c->r[6] = 0x09517A78u;
    ARG(0) = (uint32_t)S8(ARG(0) + 53);
    c->r[5] = 0x08A12AB8u;
    *W(c->r[29] + 48) = c->r[17];
    *W(c->r[29] + 52) = c->r[18];
    *W(c->r[29] + 64) = c->r[21];
    c->r[17] = 0xA;
    ARG(0) &= 1;
    c->r[21] = 5;
    c->r[18] = c->r[5] + 3;
    *W(c->r[29] + 44) = c->r[16];
    *W(c->r[29] + 56) = c->r[19];
    *W(c->r[29] + 60) = c->r[20];
    *W(c->r[29] + 68) = c->r[22];
    *W(c->r[29] + 72) = c->r[23];
    *W(c->r[29] + 76) = c->r[30];
    *W(c->r[29] + 80) = c->r[31];
    *W(c->r[29] + 40) = c->r[6];
    c->r[16] = ARG(0) == 0 ? 0x092E4338u : 0x092E3EA0u;
    c->r[16] = *W(c->r[16] + 784);
    c->r[6] = c->r[5] + 1;
    /* the level */
    ARG(0) = info_count(c, *B(c->r[16] + 4));
    c->r[7] = (int32_t)ARG(0) < 99;
    DIV(c, ARG(0), c->r[17]);
    c->r[7] = c->lo;
    if (c->r[7] == 0) { c->r[7] = 0x20; }
    else { DIV(c, ARG(0), c->r[17]); c->r[7] = c->lo + 0x30; }
    *B(c->r[5]) = (uint8_t)c->r[7];
    DIV(c, ARG(0), c->r[17]);
    c->r[9] = c->r[6];
    c->r[10] = c->hi + 0x30;
    *B(c->r[9]) = (uint8_t)c->r[10];
    info_text(c, c->r[5], 2, 0x90, 0x17, 0x08841300u);
    /* the mode */
    ARG(0) = (uint32_t)S8(c->r[16] + 2);
    c->r[6] = 0x08A12AC0u;
    info_text(c, ARG(0) + ARG(0) + c->r[6], 2, 0xE0, 0x18, 0x08841330u);
    /* its count */
    ARG(0) = (uint32_t)S8(c->r[16] + 2);
    ARG(0) = *B(c->r[16] + ARG(0) + 6);
    c->r[16] = c->r[18] + 1;
    ARG(0) = info_count(c, ARG(0));
    c->r[5] = (int32_t)ARG(0) < 99;
    DIV(c, ARG(0), c->r[17]);
    c->r[5] = c->lo;
    if (c->r[5] == 0) { c->r[5] = 0x20; }
    else { DIV(c, ARG(0), c->r[17]); c->r[5] = c->lo + 0x30; }
    *W(c->r[29] + 36) = c->r[18];
    *B(c->r[18]) = (uint8_t)c->r[5];
    c->r[5] = 0xA;
    DIV(c, ARG(0), c->r[5]);
    c->r[9] = c->hi + 0x30;
    *B(c->r[16]) = (uint8_t)c->r[9];
    ARG(0) = *W(c->r[29] + 36);
    c->r[5] = 2; c->r[6] = 0x138; c->r[7] = 0x17; c->r[8] = 0xB;
    c->r[31] = 0x088413B8u; f_0880A6CC(c);
    ARG(0) = *W(c->r[29] + 40);
    *B(c->r[2] + 3) = (uint8_t)c->r[21];
    /* the list's rows */
    c->r[5] = (uint32_t)S16(ARG(0) + 894);
    ARG(0) = *W(ARG(0) + 852);
    ARG(0) = *W(ARG(0) + (c->r[5] << 2));
    c->r[5] = (uint32_t)S8(ARG(0) + 7);
    c->r[16] = *W(ARG(0));
    c->r[18] = (uint32_t)(int32_t)(int8_t)(c->r[5] + 1);
    *W(c->r[29] + 32) = 0x089FE994u;
    c->r[17] = 0xA7; c->r[30] = 8; c->r[23] = 0xC; c->r[22] = 0x15;
    c->r[20] = 0x08A126D0u;
    c->r[19] = 0x08A12934u;
    do {
        ARG(0) = (uint32_t)S8(c->r[16] + 15);
        int hidden = (int32_t)ARG(0) < 0;
        ARG(0) = c->r[17] + 0x10;
        if (!hidden) {
            info_text(c, *W(c->r[29] + 32), 1, 0x66, c->r[17], 0x08841438u);
            c->r[5] = (uint32_t)S8(c->r[16] + 15);
            ARG(0) = (uint32_t)S8(c->r[16] + 13);
            c->r[5] = *W((c->r[5] << 2) + c->r[20]);
            if (ARG(0) == c->r[30] || ARG(0) == c->r[23] || ARG(0) == c->r[22]) {
                info_text(c, c->r[5], 0, 0x7C, c->r[17], 0x0884147Cu);
                ARG(0) = (uint32_t)S8(c->r[16] + 18);
                c->r[5] = c->r[17] + 8;
                ARG(0) = *W((ARG(0) << 2) + c->r[20]);
                info_text(c, ARG(0), 0, 0x7C, (uint32_t)(int32_t)(int16_t)c->r[5], 0x088414ACu);
            } else {
                info_text(c, c->r[5], 1, 0x7C, c->r[17], 0x088414D8u);
            }
            ARG(0) = (uint32_t)S8(c->r[16] + 13);
            c->r[5] = *W((ARG(0) << 2) + c->r[19]);
            info_text(c, c->r[5], 1, 0xC2, c->r[17], 0x08841504u);
            ARG(0) = c->r[17] + 0x10;
        }
        c->r[17] = (uint32_t)(int32_t)(int16_t)ARG(0);
        ARG(0) = c->r[18] - 1;
        c->r[18] = (uint32_t)(int32_t)(int8_t)ARG(0);
        c->r[16] += 0x18;
    } while (c->r[18] != 0);
    /* the page text */
    ARG(0) = *W(c->r[29] + 40);
    c->r[5] = 5;
    ARG(0) = (uint32_t)S8(ARG(0) + 856);
    if (ARG(0) != c->r[5]) {
        c->r[5] = *W(c->r[29] + 40);
        c->r[6] = 0x08A12AC4u;
        ARG(0) += ARG(0);
        c->r[5] = (uint32_t)S16(c->r[5] + 894);
        ARG(0) = *H(ARG(0) + c->r[6]);
        c->r[6] = 0x08A10000u;
        ARG(0) = (c->r[5] + ARG(0)) << 2;
        c->r[5] = 0x08A12778u;
        info_text(c, *W(ARG(0) + c->r[5]), 1, 0x150, 0xBA, 0x08841584u);
    }
    c->r[16] = *W(c->r[29] + 44);
    c->r[17] = *W(c->r[29] + 48);
    c->r[18] = *W(c->r[29] + 52);
    c->r[19] = *W(c->r[29] + 56);
    c->r[20] = *W(c->r[29] + 60);
    c->r[21] = *W(c->r[29] + 64);
    c->r[22] = *W(c->r[29] + 68);
    c->r[23] = *W(c->r[29] + 72);
    c->r[30] = *W(c->r[29] + 76);
    c->r[31] = *W(c->r[29] + 80);
    c->r[29] += 0x60;
}

void f_08848654(Cpu *c);

/* A training menu sound (0x0887C4CC (6, id, 0xC0)). */
static void tmenu_sound(Cpu *c, uint32_t id, uint32_t back) {
    ARG(0) = 6; c->r[5] = id; c->r[6] = 0xC0;
    c->r[31] = back; f_0887C4CC(c);
}

/* The training menu's options cleared (+1..+3) for leaving. */
static void tmenu_clear(Cpu *c) {
    *B(c->r[16] + 1) = 0; *B(c->r[16] + 2) = 0; *B(c->r[16] + 3) = 0;
}

/* The dummy's action (0x092E1228's +22) from the action table at 0x08A13824 by 0x08E75910's +48. */
static void tmenu_set_action(Cpu *c) {
    ARG(0) = (uint32_t)S8(c->r[17] + 48);
    c->r[5] = 0x08A13824u;
    ARG(0) = *B(ARG(0) + c->r[5]);
    c->r[5] = 0x092E1228u;
    *B(c->r[5] + 22) = (uint8_t)ARG(0);
}

/* (menu, presses): the training options menu: up / down (8 / 4) move the cursor (+22, 0..5, wrapping)
 * with a sound; 0x100 leaves; a confirm (0x80 / 0x8000) on row 5 leaves, on row 4 resets the options
 * (the dummy's +45 3, +116 / +46 1, action +48 / +118 / +27 cleared, then the action from +28); left /
 * right (2 / 1) change row 0's guard flag (+20 bit 0), row 1's speed (0x08E75910's +45, 0..7), row 2's
 * recovery (+46 / +116, 0..3) or row 3's action (+27, 0..7 with +48 / +118). Then the menu frame
 * (0x08848654 (0x08A13690, 7)) and the four rows' values drawn at x 0xB0 (s0..s2 and ra kept at +32,
 * 0x30 frame). */
SFA_FUNC(08849370, training_options) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 36) = c->r[17];
    *W(c->r[29] + 40) = c->r[18];
    c->r[18] = c->r[5] & 0xFFFF;
    c->r[17] = 0x08E75910u;
    c->r[5] = c->r[18] & 8;
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 44) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 22) - 1;
        c->r[5] = 0xFF;
        *B(c->r[16] + 22) = (uint8_t)ARG(0);
        ARG(0) &= 0xFF;
        if (ARG(0) == c->r[5]) { ARG(0) = 5; *B(c->r[16] + 22) = (uint8_t)ARG(0); }
        ARG(0) = 6;
        c->r[5] = 0x38; c->r[6] = 0xC0;
        c->r[31] = 0x088493D0u; f_0887C4CC(c);
        ARG(0) = c->r[18] & 0x100;
    } else {
        ARG(0) = c->r[18] & 4;
        int down = ARG(0) != 0;
        ARG(0) = c->r[18] & 0x100;
        if (down) {
            ARG(0) = *B(c->r[16] + 22) + 1;
            c->r[5] = 6;
            *B(c->r[16] + 22) = (uint8_t)ARG(0);
            ARG(0) &= 0xFF;
            if (ARG(0) == c->r[5]) *B(c->r[16] + 22) = 0;
            tmenu_sound(c, 0x38, 0x08849410u);
            ARG(0) = c->r[18] & 0x100;
        }
    }
    if (ARG(0) != 0) {
        tmenu_clear(c);
        tmenu_sound(c, 0x2F, 0x08849438u);
        goto draw;
    }
    ARG(0) = c->r[18] & 0x80;
    int ok = ARG(0) != 0;
    ARG(0) = c->r[18] & 0x8000;
    if (ok || ARG(0) != 0) {
        c->r[18] = *B(c->r[16] + 22);
        ARG(0) = 5;
        int leave = c->r[18] == ARG(0);
        ARG(0) = 4;
        if (leave) {
            tmenu_clear(c);
            tmenu_sound(c, 0x39, 0x08849480u);
            goto draw;
        }
        int reset = c->r[18] == ARG(0);
        ARG(0) = 0x08A10000u;
        if (!reset) goto draw;
        ARG(0) = *B(c->r[16] + 20);
        c->r[5] = 0xFFFFFFFEu;
        ARG(0) &= c->r[5];
        *B(c->r[16] + 20) = (uint8_t)ARG(0);
        ARG(0) = 3; c->r[5] = 1;
        *B(c->r[17] + 45) = (uint8_t)ARG(0);
        *B(c->r[17] + 116) = (uint8_t)c->r[5];
        *B(c->r[17] + 46) = (uint8_t)c->r[5];
        *B(c->r[17] + 48) = 0;
        *B(c->r[17] + 118) = 0;
        *B(c->r[16] + 27) = 0;
        tmenu_sound(c, 0x39, 0x088494D4u);
        ARG(0) = (uint32_t)S8(c->r[16] + 28);
        c->r[5] = 0x08A10000u;
        *B(c->r[17] + 48) = (uint8_t)ARG(0);
        *B(c->r[16] + 27) = (uint8_t)ARG(0);
        tmenu_set_action(c);
        goto draw;
    }
    ARG(0) = c->r[18] & 3;
    int lr = ARG(0) != 0;
    ARG(0) = 0x08A10000u;
    if (!lr) goto draw;
    c->r[5] = c->r[18] & 2;
    ARG(0) = 1;
    c->r[18] = *B(c->r[16] + 22);
    if (c->r[5] != 0) ARG(0) = 0xFFFFFFFFu;
    c->r[5] = 2;
    int row2 = c->r[18] == c->r[5];
    c->r[5] = 3;
    if (row2) {
        c->r[5] = (uint32_t)S8(c->r[17] + 46);
        c->r[6] = (uint32_t)S8(c->r[17] + 116);
        c->r[5] = (c->r[5] + ARG(0)) & 3;
        ARG(0) = c->r[6] + ARG(0);
        *B(c->r[17] + 46) = (uint8_t)c->r[5];
        ARG(0) &= 3;
        *B(c->r[17] + 116) = (uint8_t)ARG(0);
        tmenu_sound(c, 0x38, 0x0884955Cu);
        goto draw;
    }
    if (c->r[18] == c->r[5]) {
        c->r[5] = (uint32_t)S8(c->r[16] + 27);
        c->r[6] = 0xFFFFFFFFu;
        ARG(0) = c->r[5] + ARG(0);
        *B(c->r[16] + 27) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[16] + 27);
        c->r[5] = 8;
        if (ARG(0) == c->r[6]) { ARG(0) = 7; *B(c->r[16] + 27) = (uint8_t)ARG(0); ARG(0) = (uint32_t)S8(c->r[16] + 27); }
        if (ARG(0) == c->r[5]) { *B(c->r[16] + 27) = 0; ARG(0) = (uint32_t)S8(c->r[16] + 27); }
        *B(c->r[17] + 118) = 0;
        if (ARG(0) != 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 27);
            *B(c->r[17] + 48) = (uint8_t)ARG(0);
        } else {
            *B(c->r[17] + 48) = 0;
        }
        tmenu_sound(c, 0x38, 0x088495D4u);
        tmenu_set_action(c);
        goto draw;
    }
    c->r[5] = 1;
    if (c->r[18] == 0) {
        c->r[5] = *B(c->r[16] + 20) ^ 1;
        ARG(0) = 6;
        *B(c->r[16] + 20) = (uint8_t)c->r[5];
        c->r[5] = 0x38; c->r[6] = 0xC0;
        c->r[31] = 0x0884961Cu; f_0887C4CC(c);
        goto draw;
    }
    if (c->r[18] != c->r[5]) { ARG(0) = 0x08A10000u; goto draw; }
    c->r[5] = (uint32_t)S8(c->r[17] + 45);
    ARG(0) = c->r[5] + ARG(0);
    *B(c->r[17] + 45) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[17] + 45) + 8;
    *B(c->r[17] + 45) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[17] + 45);
    ARG(0) = (int32_t)ARG(0) >= 0 ? (ARG(0) & 7) : 0 - ((0 - ARG(0)) & 7);
    *B(c->r[17] + 45) = (uint8_t)ARG(0);
    tmenu_sound(c, 0x38, 0x08849678u);
draw:
    ARG(0) = 0x08A13690u; c->r[5] = 7;
    c->r[31] = 0x08849688u; f_08848654(c);
    ARG(0) = (*B(c->r[16] + 20) & 1) << 2;
    c->r[5] = 0x08A137CCu;
    ARG(0) = *W(ARG(0) + c->r[5]);
    c->r[5] = 3; c->r[6] = 0xB0; c->r[7] = 0x40; c->r[8] = 3;
    c->r[31] = 0x088496B8u; f_0880A6CC(c);
    ARG(0) = (uint32_t)S8(c->r[17] + 45) << 2;
    c->r[5] = 0x08A137D4u;
    ARG(0) = *W(ARG(0) + c->r[5]);
    c->r[5] = 3; c->r[6] = 0xB0; c->r[7] = 0x60; c->r[8] = 3;
    c->r[31] = 0x088496E4u; f_0880A6CC(c);
    ARG(0) = (uint32_t)S8(c->r[17] + 46) << 2;
    c->r[5] = 0x08A137F4u;
    ARG(0) = *W(ARG(0) + c->r[5]);
    c->r[5] = 3; c->r[6] = 0xB0; c->r[7] = 0x70; c->r[8] = 3;
    c->r[31] = 0x08849710u; f_0880A6CC(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 27) << 2;
    c->r[5] = 0x08A13804u;
    ARG(0) = *W(ARG(0) + c->r[5]);
    c->r[5] = 3; c->r[6] = 0xB0; c->r[7] = 0x80; c->r[8] = 3;
    c->r[31] = 0x0884973Cu; f_0880A6CC(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}
