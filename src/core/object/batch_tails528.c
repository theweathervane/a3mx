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
void f_0880A6CC(Cpu *c); void f_0880A838(Cpu *c); void f_088356E8(Cpu *c); void f_0887C4CC(Cpu *c);
void f_088DD114(Cpu *c); void f_088DD124(Cpu *c); void f_088E4B5C(Cpu *c); void f_088E586C(Cpu *c);

/* (a): the ranking reveal: 0x088E586C, the 0x08A01424 title; the 0x08A3F256 timer runs to
 * 0xFFFF. Before 464 the rows (n by the stage or 0x088DD114, as 1 << 3/5/7, or 8 on stage 4/5)
 * slide in from the right by the 0x08A3F2C0 timings (each row later by its +8 step: in at
 * 0x180 - 288 t / +32, then 0x60 - 288 (t - +12) / +32), else the final layout (3 rows, the
 * 0x08A3F2BE spacing); each row on screen draws its place (0x08A3F246 / 0x08A3F22C, colour
 * 1/4/3/0xB, with a 0x3B / 0x39 cue as it lands), the first three their medal (0x0880A838
 * 0/3/4) once in, and the team name (0x088E4B5C, 0xA for 0x088DD124's team). */
static void ranking_reveal_run(Cpu *c, int at_cue) {
    if (at_cue) goto landing_cue;
    c->r[29] -= 0x60;
    for (int k = 0; k < 8; k++) *W(c->r[29] + 52 + 4 * k) = c->r[16 + k];
    *W(c->r[29] + 84) = c->r[30];
    *W(c->r[29] + 88) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x088E80CCu; f_088E586C(c);
    c->r[18] = 2;
    c->r[5] = 2;
    c->r[6] = 0x90;
    c->r[7] = 0x18;
    c->r[8] = 9;
    ARG(0) = 0x08A01424u; c->r[31] = 0x088E80ECu; f_0880A6CC(c);
    c->r[20] = 0x08A40000u;
    ARG(0) = *H(0x08A3F256u);
    c->r[5] = (int32_t)ARG(0) < 464;
    c->r[19] = 0x08A3F2BEu;
    *W(c->r[29] + 48) = c->r[16];
    if (c->r[5] == 0) {
        *B(c->r[29] + 46) = (uint8_t)c->r[18];
        c->r[5] = 0x10;
        c->r[7] = (uint32_t)S16(c->r[19]);
        *H(c->r[29] + 44) = 0x10;
        c->r[5] = (uint32_t)S16(c->r[19] + 4);
        c->r[6] = ARG(0) + 0xFFFFFE30u;
        c->r[5] = c->r[7] - c->r[5];
        c->r[23] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
        c->r[20] = (uint32_t)((int32_t)(c->r[5] << 16) >> 16);
        c->r[30] = 3;
        c->r[17] = 0;
    } else {
        c->r[6] = 1;
        c->r[5] = *B(c->r[16] + 43);
        c->r[7] = 8;
        *B(c->r[29] + 46) = 1;
        c->r[6] = 4;
        *H(c->r[29] + 44) = 8;
        c->r[17] = 3;
        if (c->r[5] == c->r[6] || (c->r[6] = 5, c->r[5] == c->r[6])) {
            c->r[23] = (uint32_t)((int32_t)(ARG(0) << 16) >> 16);
            c->r[30] = 8;
        } else {
            c->r[31] = 0x088E8188u; f_088DD114(c);
            ARG(0) = *H(c->r[20] + (uint32_t)-3498);
            c->r[5] = c->r[2];
            c->r[23] = ARG(0) << 16;
            c->r[30] = 3;
            c->r[6] = (int32_t)c->r[5] < 4;
            c->r[23] = (uint32_t)((int32_t)c->r[23] >> 16);
            if (c->r[6] == 0) {
                c->r[30] = 7;
                c->r[5] = (int32_t)c->r[5] < 6;
                if (c->r[5] != 0) c->r[30] = 5;
            }
            c->r[5] = 1;
            c->r[30] = (c->r[5] << (c->r[30] & 31)) & 0xFF;
        }
        c->r[19] += 2;
        c->r[5] = (uint32_t)S16(c->r[19]);
        c->r[6] = (uint32_t)S16(c->r[19] + 4);
        c->r[20] = (uint32_t)((int32_t)((c->r[5] - c->r[6]) << 16) >> 16);
    }
    c->r[5] = (int32_t)c->r[17] < (int32_t)c->r[30];
    {
        int none = c->r[5] == 0;
        c->r[5] = 0xFFFF;
        if (none) goto timer;
    }
    *W(c->r[29] + 40) = 0x08B03F78u;
    c->r[5] = 0x08A3F246u;
    ARG(0) = 0x08A3F22Cu;
    *W(c->r[29] + 36) = c->r[5];
    *W(c->r[29] + 32) = ARG(0);
    do {
        ARG(0) = *W(c->r[29] + 40);
        c->r[21] = c->r[30] - c->r[17];
        c->r[5] = (uint32_t)S16(c->r[19] + 8);
        ARG(0) = c->r[17] + ARG(0);
        c->r[21] -= 1;
        ARG(0) = (uint32_t)S8(ARG(0));
        {
            int64_t m = (int64_t)(int32_t)c->r[21] * (int32_t)c->r[5];
            c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
        }
        c->r[5] = (uint32_t)S16(c->r[19] + 4);
        c->r[22] = ARG(0) << 24;
        ARG(0) = c->r[20] + c->r[5];
        c->r[20] = ARG(0) << 16;
        ARG(0) = c->r[23] - c->lo;
        c->r[18] = ARG(0) << 16;
        ARG(0) = (uint32_t)S16(c->r[19] + 32);
        c->r[18] = (uint32_t)((int32_t)c->r[18] >> 16);
        c->r[22] = (uint32_t)((int32_t)c->r[22] >> 24);
        c->r[20] = (uint32_t)((int32_t)c->r[20] >> 16);
        c->r[5] = (int32_t)c->r[18] < (int32_t)ARG(0);
        c->r[6] = 0x60;
        if (c->r[5] != 0) {
            c->r[6] = c->r[18] << 5;
            c->r[5] = (c->r[18] << 8) + c->r[6];
            DIV(c, c->r[5], ARG(0));
            c->r[5] = c->lo;
            ARG(0) = 0x180 - c->r[5];
            c->r[18] = (uint32_t)(int32_t)(int16_t)ARG(0);
            ARG(0) = (int32_t)c->r[18] < -207;
        } else {
            c->r[5] = (uint32_t)S16(c->r[19] + 12);
            c->r[7] = (int32_t)c->r[18] < (int32_t)c->r[5];
            if (c->r[7] != 0) {
                c->r[7] = (int32_t)c->r[17] < 3;
                c->r[18] = c->r[6];
                ARG(0) = 0;
            } else {
                c->r[7] = (int32_t)c->r[17] < 3;
                int early = c->r[7] == 0;
                c->r[5] = c->r[18] - c->r[5];
                if (!early) {
                    c->r[18] = c->r[6];
                    ARG(0) = 0;
                } else {
                    c->r[5] = (uint32_t)(int32_t)(int16_t)c->r[5];
                    c->r[7] = c->r[5] << 8;
                    c->r[5] = c->r[7] + (c->r[5] << 5);
                    DIV(c, c->r[5], ARG(0));
                    ARG(0) = c->r[6] - c->lo;
                    c->r[18] = (uint32_t)(int32_t)(int16_t)ARG(0);
                    ARG(0) = (int32_t)c->r[18] < -207;
                }
            }
        }
        {
            int off = ARG(0) != 0;
            ARG(0) = c->r[17] + 1;
            if (off) goto next;
        }
        ARG(0) = (int32_t)c->r[18] < 384;
        {
            int off = ARG(0) == 0;
            ARG(0) = c->r[17] + 1;
            if (off) goto next;
        }
        ARG(0) = (uint32_t)S16(c->r[19] + 16);
        c->r[5] = (uint32_t)S16(c->r[19] + 20);
        {
            int64_t m = (int64_t)(int32_t)c->r[21] * (int32_t)ARG(0);
            c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
        }
        ARG(0) = c->r[23] - c->lo;
        c->r[6] = (int32_t)ARG(0) < (int32_t)c->r[5];
        {
            int early = c->r[6] != 0;
            c->r[6] = 1;
            if (!early) {
                c->r[16] = c->r[6];
                if (c->r[17] != 0) {
                    c->r[16] = 4;
                    if (c->r[17] != c->r[6]) {
                        c->r[16] = 0xB;
                        c->r[6] = 2;
                        if (c->r[17] == c->r[6]) c->r[16] = 3;
                    }
                }
                if (ARG(0) == c->r[5]) {
                    if (c->r[17] == 0) {
                        ARG(0) = 0; c->r[5] = 0x3B; c->r[6] = 0xC0;
                        c->r[31] = 0x088E835Cu; f_0887C4CC(c);
                    } else {
landing_cue:
                        ARG(0) = 0; c->r[5] = 0x39; c->r[6] = 0xC0;
                        c->r[31] = 0x088E8374u; f_0887C4CC(c);
                    }
                }
                ARG(0) = *W(c->r[29] + 36);
                c->r[5] = c->r[17] + c->r[17];
                ARG(0) = c->r[5] + ARG(0);
                c->r[5] = *B(c->r[29] + 46);
                c->r[6] = c->r[18];
                c->r[7] = c->r[20];
                c->r[8] = c->r[16]; c->r[31] = 0x088E8394u; f_0880A6CC(c);
                ARG(0) = *W(c->r[29] + 32);
                c->r[5] = c->r[17] + c->r[17];
                c->r[6] = (uint32_t)S16(c->r[29] + 44);
                c->r[5] = c->r[17] + c->r[5];
                ARG(0) = c->r[5] + ARG(0);
                c->r[6] = c->r[18] + c->r[6];
                c->r[5] = 1;
                c->r[7] = c->r[20];
                c->r[8] = c->r[16]; c->r[31] = 0x088E83BCu; f_0880A6CC(c);
            }
        }
        ARG(0) = (int32_t)c->r[17] < 3;
        if (ARG(0) != 0) {
            ARG(0) = (uint32_t)S16(c->r[19] + 24);
            {
                int64_t m = (int64_t)(int32_t)c->r[21] * (int32_t)ARG(0);
                c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
            }
            ARG(0) = (uint32_t)S16(c->r[19] + 28);
            c->r[5] = c->r[23] - c->lo;
            ARG(0) = (int32_t)c->r[5] < (int32_t)ARG(0);
            if (ARG(0) == 0) {
                ARG(0) = c->r[18] + 0xFFFFFFDCu;
                if (c->r[17] == 0) {
                    c->r[5] = ARG(0);
                    c->r[6] = c->r[20] + 0xFFFFFFD4u;
                    ARG(0) = 0; c->r[31] = 0x088E8400u; f_0880A838(c);
                } else {
                    c->r[6] = 1;
                    int one = c->r[17] == c->r[6];
                    c->r[5] = c->r[20] + 0xFFFFFFD8u;
                    c->r[6] = c->r[5];
                    c->r[5] = ARG(0);
                    ARG(0) = one ? 3 : 4; c->r[31] = one ? 0x088E8424u : 0x088E843Cu; f_0880A838(c);
                }
            }
        }
        c->r[16] = 0; c->r[31] = 0x088E8444u; f_088DD124(c);
        if (c->r[22] == c->r[2]) c->r[16] = 0xA;
        ARG(0) = *W(c->r[29] + 48);
        c->r[6] = c->r[18] + 0x40;
        c->r[5] = c->r[22];
        c->r[7] = c->r[20];
        c->r[8] = 0x10;
        c->r[9] = c->r[16]; c->r[31] = 0x088E8468u; f_088E4B5C(c);
        ARG(0) = c->r[17] + 1;
    next:
        c->r[17] = (uint32_t)(int32_t)(int16_t)ARG(0);
        ARG(0) = (int32_t)c->r[17] < (int32_t)c->r[30];
        int more = ARG(0) != 0;
        ARG(0) = 0x08A40000u;
        if (!more) break;
    } while (1);
    ARG(0) = *H(0x08A3F256u);
    c->r[5] = 0xFFFF;
timer:
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    {
        int full = c->r[5] == 0;
        ARG(0) += 1;
        if (!full) {
            c->r[5] = 0x08A40000u;
            *H(0x08A3F256u) = (uint16_t)ARG(0);
        }
    }
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 52 + 4 * k);
    c->r[30] = *W(c->r[29] + 84);
    c->r[31] = *W(c->r[29] + 88);
    c->r[29] += 0x60;
}
SFA_FUNC(088E8098, ranking_reveal_draw) { ranking_reveal_run(c, 0); }
/* A later row's landing cue (0x39), where the original branches in, then the rest of the pass. */
SFA_FUNC(088E8364, ranking_reveal_at_cue) { ranking_reveal_run(c, 1); }

/* 08835E3C: the cursor cue 0x0887C4CC (6, 0x38, 0xC0). */
static void pad_cue(Cpu *c, uint32_t ra) {
    ARG(0) = 6;
    c->r[5] = 0x38;
    c->r[6] = 0xC0; c->r[31] = ra; f_0887C4CC(c);
}

/* 08835E3C: a fresh press sets the 0x08B01F4E repeat delay to 0x14. */
static void pad_press(Cpu *c) {
    ARG(0) = 0x14;
    c->r[5] = 0x08B00000u;
    *H(0x08B01F4Eu) = 0x14;
}

/* 08835E3C: a held direction counts the repeat delay down; at -1 it is 6 again and the step
 * happens. Returns nonzero when it does. */
static int pad_repeat(Cpu *c) {
    ARG(0) = 0x08B00000u;
    c->r[5] = (uint32_t)S16(ARG(0) + 8014) - 1;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 8014) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    int wait = (int32_t)c->r[5] >= 0;
    c->r[5] = 6;
    if (wait) return 0;
    *H(ARG(0) + 8014) = 6;
    return 1;
}

/* 08835E3C: the row count less k (0x08A0F900 by 0x088356E8). */
static uint32_t pad_rows(Cpu *c, uint32_t ra, uint32_t k) {
    c->r[31] = ra; f_088356E8(c);
    c->r[5] = 0x08A0F900u;
    ARG(0) = c->r[2] + c->r[2] + c->r[5];
    ARG(0) = *H(ARG(0));
    ARG(0) -= k;
    return ARG(0);
}

/* 08835E3C: the row +4 one up (wrapping to the last row) after the cue. */
static void row_up(Cpu *c, uint32_t ra_cue) {
    pad_cue(c, ra_cue);
    ARG(0) = *B(c->r[16] + 4);
    int some = ARG(0) != 0;
    ARG(0) -= 1;
    if (!some) pad_rows(c, ra_cue + 0x14, 6);
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
}

/* 08835E3C: the row +4 one down (wrapping to 0) after the cue. */
static void row_down(Cpu *c, uint32_t ra_cue) {
    pad_cue(c, ra_cue);
    ARG(0) = *B(c->r[16] + 4) + 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    c->r[17] = ARG(0) & 0xFF;
    if (c->r[17] == pad_rows(c, ra_cue + 0x14, 5)) *B(c->r[16] + 4) = 0;
}

/* 08835E3C: the column +5 one left (wrapping to 2) or right (wrapping to 0) after the press. */
static void col_step(Cpu *c, int right, uint32_t ra_cue) {
    pad_press(c);
    pad_cue(c, ra_cue);
    ARG(0) = *B(c->r[16] + 5);
    if (right) {
        c->r[5] = 3;
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) &= 0xFF;
        if (ARG(0) == c->r[5]) *B(c->r[16] + 5) = 0;
    } else {
        int some = ARG(0) != 0;
        ARG(0) -= 1;
        if (!some) ARG(0) = 2;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
}

/* (): the 0x0950FF40 grid cursor (+4 row, +5 column) from the three pads' press and held words
 * at 0x08E75BA0 (+100/+92, +56/+48, +12/+4): the first of up/down pressed (repeat 0x14) or held
 * (repeat 6) moves the row with wrap over the 0x08A0F900 rows for 0x088356E8, else the first of
 * left/right pressed moves the column over 0..2; each move cues 0x38. */
SFA_FUNC(08835E3C, grid_cursor_pads) {
    c->r[29] -= 0x20;
    ARG(0) = 0x08E75BA0u;
    c->r[5] = *W(ARG(0) + 100);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = 0x0950FF40u;
    c->r[6] = c->r[5] & 0x8;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    if (c->r[6] != 0) { pad_press(c); row_up(c, 0x08835E84u); goto out; }
    c->r[6] = c->r[5] & 0x4;
    if (c->r[6] != 0) { pad_press(c); row_down(c, 0x08835EE8u); goto out; }
    c->r[6] = *W(ARG(0) + 92);
    c->r[7] = c->r[6] & 0x8;
    c->r[6] &= 0x4;
    if (c->r[7] != 0) { if (pad_repeat(c)) row_up(c, 0x08835F64u); goto out; }
    if (c->r[6] != 0) { if (pad_repeat(c)) row_down(c, 0x08835FDCu); goto out; }
    c->r[6] = *W(ARG(0) + 56);
    c->r[7] = c->r[6] & 0x8;
    {
        int up = c->r[7] != 0;
        c->r[7] = c->r[6] & 0x4;
        if (up) { pad_press(c); row_up(c, 0x08836040u); goto out; }
    }
    if (c->r[7] != 0) { pad_press(c); row_down(c, 0x088360A0u); goto out; }
    c->r[7] = *W(ARG(0) + 48);
    c->r[8] = c->r[7] & 0x8;
    c->r[7] &= 0x4;
    if (c->r[8] != 0) { if (pad_repeat(c)) row_up(c, 0x0883611Cu); goto out; }
    if (c->r[7] != 0) { if (pad_repeat(c)) row_down(c, 0x08836194u); goto out; }
    c->r[7] = *W(ARG(0) + 12);
    c->r[8] = c->r[7] & 0x8;
    {
        int up = c->r[8] != 0;
        c->r[8] = c->r[7] & 0x4;
        if (up) { pad_press(c); row_up(c, 0x088361F8u); goto out; }
    }
    if (c->r[8] != 0) { pad_press(c); row_down(c, 0x08836258u); goto out; }
    ARG(0) = *W(ARG(0) + 4);
    c->r[8] = ARG(0) & 0x8;
    ARG(0) &= 0x4;
    if (c->r[8] != 0) { if (pad_repeat(c)) row_up(c, 0x088362D4u); goto out; }
    {
        static const struct { uint8_t reg, bit, right; uint32_t ra; } lr[6] = {
            { 5, 2, 0, 0x088363ACu }, { 5, 1, 1, 0x088363F0u }, { 6, 2, 0, 0x08836438u },
            { 6, 1, 1, 0x0883647Cu }, { 7, 2, 0, 0x088364C4u }, { 7, 1, 1, 0x08836504u },
        };
        int held = ARG(0) != 0;
        ARG(0) = c->r[5] & 0x2;
        if (held) { if (pad_repeat(c)) row_down(c, 0x0883634Cu); goto out; }
        for (int i = 0; i < 6; i++) {
            int hit = ARG(0) != 0;
            ARG(0) = i < 5 ? c->r[lr[i + 1].reg] & lr[i + 1].bit : 0x14;
            if (hit) { col_step(c, lr[i].right, lr[i].ra); goto out; }
        }
    }
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}
