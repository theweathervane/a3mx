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
void f_08821368(Cpu *c); void f_08837098(Cpu *c); void f_08861674(Cpu *c); void f_088616EC(Cpu *c);
void f_08861848(Cpu *c); void f_08861F68(Cpu *c); void f_08862004(Cpu *c); void f_08863114(Cpu *c);
void f_08864888(Cpu *c); void f_0886731C(Cpu *c); void f_0886B144(Cpu *c); void f_0886B68C(Cpu *c);
void f_0886B880(Cpu *c); void f_0886B954(Cpu *c); void f_0886BB1C(Cpu *c); void f_0886CA2C(Cpu *c);
void f_0886D678(Cpu *c); void f_0886E3CC(Cpu *c); void f_0887684C(Cpu *c); void f_08876998(Cpu *c);
void f_0887C408(Cpu *c); void f_088D2DBC(Cpu *c); void f_088D3140(Cpu *c); void f_088D31EC(Cpu *c);
void f_088D35D0(Cpu *c); void f_088D36D0(Cpu *c); void f_088D3960(Cpu *c); void f_088D3A64(Cpu *c);
void f_088D3ABC(Cpu *c); void f_088D3EC0(Cpu *c); void f_088DD114(Cpu *c); void f_088E4CF0(Cpu *c);
void f_088EA688(Cpu *c); void f_0891BEA4(Cpu *c); void f_0894EE78(Cpu *c); void f_0894F150(Cpu *c);
void f_089524C4(Cpu *c); void f_08956270(Cpu *c); void f_08956880(Cpu *c); void f_089AF40C(Cpu *c);
void f_089AF87C(Cpu *c); void f_089B3CFC(Cpu *c);

/* (a): with +37 rows (r = +37 - 1): 0x088DD114 (n) and 0x088E4CF0; for the 8 slots from 7 down
 * (0x08B03F50 their ids), the slot j with the same id as the 0x08B03EE0 entry (7 id + r) pairs
 * the bytes x (0x08B03F18 + 0x31 + r - 7 i) and y (0x08B03F18 + 7 j + r): past n with i also past
 * it a random -1/0/1 (0x08821368) to x and minus it to y; on stage 4/5 (+43) x clear made -1/1;
 * then x + y nonzero leaves the one set and makes the other its negative. The second entry is
 * the slot search's next step. */
static void row_pair_bias_run(Cpu *c, int mid) {
    if (mid) goto next_slot;
    c->r[29] -= 0x40;
    *W(c->r[29] + 36) = c->r[20];
    c->r[20] = *B(ARG(0) + 37);
    *W(c->r[29] + 20) = c->r[16];
    *W(c->r[29] + 24) = c->r[17];
    *W(c->r[29] + 28) = c->r[18];
    *W(c->r[29] + 32) = c->r[19];
    *W(c->r[29] + 40) = c->r[21];
    *W(c->r[29] + 44) = c->r[22];
    *W(c->r[29] + 48) = c->r[23];
    *W(c->r[29] + 52) = c->r[30];
    *W(c->r[29] + 56) = c->r[31];
    c->r[23] = ARG(0);
    if (c->r[20] == 0) goto out;
    c->r[19] = 7;
    c->r[20] -= 1; c->r[31] = 0x088E4E90u; f_088DD114(c);
    c->r[21] = c->r[2];
    ARG(0) = c->r[23]; c->r[31] = 0x088E4E9Cu; f_088E4CF0(c);
    ARG(0) = 0x08B03EE0u;
    c->r[22] = 0x08B03F18u;
    c->r[18] = c->r[20] + 0x31 + c->r[22];
    c->r[16] = 0x08B03F50u;
    *W(c->r[29] + 16) = ARG(0);
    c->r[30] = 1;
    do {
        ARG(0) = (uint32_t)S8(c->r[19] + c->r[16]);
        c->r[5] = *W(c->r[29] + 16);
        c->r[6] = ARG(0) << 3;
        ARG(0) = (uint32_t)S8(c->r[6] - ARG(0) + c->r[20] + c->r[5]);
        c->r[17] = 7;
        c->r[5] = c->r[17] + c->r[16];
        for (;;) {
            c->r[5] = (uint32_t)S8(c->r[5]);
            if (c->r[5] == ARG(0)) { ARG(0) = c->r[17] << 3; break; }
next_slot:
            c->r[17] -= 1;
            int more = (int32_t)c->r[17] >= 0;
            c->r[5] = c->r[17] + c->r[16];
            if (!more) { c->r[17] = 0; ARG(0) = 0; break; }
        }
        c->r[5] = (int32_t)c->r[21] < (int32_t)c->r[17];
        ARG(0) -= c->r[17];
        c->r[17] = ARG(0) + c->r[20] + c->r[22];
        if (c->r[5] != 0) {
            ARG(0) = (int32_t)c->r[21] < (int32_t)c->r[19];
            if (ARG(0) != 0) {
                c->r[31] = 0x088E4F3Cu; f_08821368(c);
                ARG(0) = (c->r[2] & 0x3) - 1;
                c->r[5] = (int32_t)ARG(0) < 2;
                if (c->r[5] == 0) ARG(0) = 0xFFFFFFFFu;
                *B(c->r[18]) = (uint8_t)ARG(0);
                ARG(0) = 0 - ARG(0);
                *B(c->r[17]) = (uint8_t)ARG(0);
            }
        }
        c->r[5] = *B(c->r[23] + 43);
        c->r[6] = 4;
        ARG(0) = (uint32_t)S8(c->r[18]);
        if (c->r[5] == c->r[6] || (c->r[6] = 5, c->r[5] == c->r[6])) {
            if (ARG(0) == 0) {
                ARG(0) = 0xFFFFFFFFu;
                *B(c->r[18]) = 0xFF;
                *B(c->r[17]) = (uint8_t)c->r[30];
                ARG(0) = (uint32_t)S8(c->r[18]);
            }
        }
        c->r[5] = (uint32_t)S8(c->r[17]);
        c->r[6] = ARG(0) + c->r[5];
        if (c->r[6] != 0) {
            int x0 = ARG(0) == 0;
            ARG(0) = 0 - ARG(0);
            if (!x0) *B(c->r[17]) = (uint8_t)ARG(0);
            else {
                int y0 = c->r[5] == 0;
                ARG(0) = 0 - c->r[5];
                if (!y0) *B(c->r[18]) = (uint8_t)ARG(0);
            }
        }
        c->r[19] -= 1;
        c->r[18] += 0xFFFFFFF9u;
    } while ((int32_t)c->r[19] >= 0);
out:
    c->r[16] = *W(c->r[29] + 20);
    c->r[17] = *W(c->r[29] + 24);
    c->r[18] = *W(c->r[29] + 28);
    c->r[19] = *W(c->r[29] + 32);
    c->r[20] = *W(c->r[29] + 36);
    c->r[21] = *W(c->r[29] + 40);
    c->r[22] = *W(c->r[29] + 44);
    c->r[23] = *W(c->r[29] + 48);
    c->r[30] = *W(c->r[29] + 52);
    c->r[31] = *W(c->r[29] + 56);
    c->r[29] += 0x40;
}
SFA_FUNC(088E4E4C, row_pair_bias) { row_pair_bias_run(c, 0); }
/* The slot search's next step (ARG(0) the id sought, s1 the slot), where the original loops. */
SFA_FUNC(088E4F00, row_pair_bias_next_slot) { row_pair_bias_run(c, 1); }

/* The 088EAAD4 glow: the four levels to +36..+39 when lit, else to +42..+45, the rest and
 * +48..+51 cleared. */
static void glow_set(Cpu *c, int lit, const uint8_t v[4]) {
    for (int i = 0; i < 4; i++) {
        *B(c->r[16] + 36 + i) = lit ? v[i] : 0;
        *B(c->r[16] + 42 + i) = lit ? 0 : v[i];
        *B(c->r[16] + 48 + i) = 0;
    }
}

/* (a): the cell k = 3 row + column of 0x09525DA0 (+45/+46); 0x088EA688 (a, 0x1A, k); the glow
 * (0xFF/0x80/0x40/0x60 when a's +98 is k % 6, else 0x80/0x40/0x20/0x30 for the half row) lit
 * when the 0x08A3E850 bit is set in 0x09525DA0's +12. */
SFA_FUNC(088EAAD4, cell_glow_set) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0x09525DA0u;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[17] + 45);
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = (uint32_t)S8(c->r[17] + 46);
    c->r[5] = ARG(0) + ARG(0);
    ARG(0) += c->r[5];
    c->r[18] = ARG(0) + c->r[18];
    ARG(0) = c->r[16];
    c->r[5] = 0x1A;
    *W(c->r[29] + 28) = c->r[31];
    c->r[6] = c->r[18]; c->r[31] = 0x088EAB18u; f_088EA688(c);
    ARG(0) = 6;
    DIV(c, c->r[18], ARG(0));
    ARG(0) = *H(c->r[16] + 98);
    c->r[6] = 0x08A3E850u;
    c->r[5] = *W(c->r[17] + 12);
    c->r[7] = 1;
    c->r[8] = 0x80;
    c->r[10] = c->hi;
    c->r[9] = 0x40;
    if (c->r[10] == ARG(0)) {
        ARG(0) = *B(c->r[18] + c->r[6]);
        c->r[18] = 0xFF;
        ARG(0) = c->r[7] << (ARG(0) & 31);
        c->r[5] &= ARG(0);
        ARG(0) = 0x60;
        static const uint8_t v[4] = { 0xFF, 0x80, 0x40, 0x60 };
        glow_set(c, c->r[5] != 0, v);
    } else {
        c->r[10] = (uint32_t)S8(c->r[17] + 45);
        c->r[11] = (uint32_t)((int32_t)c->r[10] >> 1) >> 31;
        c->r[10] = (uint32_t)((int32_t)(c->r[10] + c->r[11]) >> 1);
        c->r[11] = c->r[10] + c->r[10];
        c->r[10] += c->r[11];
        c->r[10] += c->r[10];
        ARG(0) = *B(c->r[10] + ARG(0) + c->r[6]);
        c->r[17] = 0x20;
        ARG(0) = c->r[7] << (ARG(0) & 31);
        c->r[5] &= ARG(0);
        ARG(0) = 0x30;
        static const uint8_t v[4] = { 0x80, 0x40, 0x20, 0x30 };
        glow_set(c, c->r[5] != 0, v);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* The 0891BCB0 finish: 0x0886B144 (a, kind) then 0x0891BEA4. */
static void grab_finish(Cpu *c, uint32_t kind, uint32_t ra) {
    c->r[5] = kind; c->r[31] = ra; f_0886B144(c);
    ARG(0) = c->r[16]; c->r[31] = ra + 8; f_0891BEA4(c);
}

/* (a, with the +0x334 partner p and +92 o): on p's +77 bit 1 (cleared) the +0x52 count on,
 * 0x0886E3CC (0x08A641EC +0/+1, 4) for a and o, 0x0887C408 (+337, 0x23F) on the first with o's
 * +698, and 0x0886B68C (0x36) to the 0x34 finish; else 0x0886B880, then with the count the o +698
 * check (0x0886B954, the 0x34 or 0x35 finish), o's +656 0xB or 0 by p's +77, o's +22 shake by the
 * +0x53 count and 0x08861848. */
SFA_FUNC(0891BCB0, grab_hold_steps) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[16] + 0x334;
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = *W(ARG(0));
    *W(c->r[29] + 28) = c->r[19];
    c->r[19] = *W(c->r[16] + 92);
    ARG(0) = (uint32_t)S8(c->r[18] + 77);
    *W(c->r[29] + 20) = c->r[17];
    c->r[5] = ARG(0) & 0x2;
    *W(c->r[29] + 32) = c->r[20];
    *W(c->r[29] + 36) = c->r[31];
    c->r[17] = c->r[16] + 0x52;
    if (c->r[5] != 0) {
        ARG(0) &= 0xFD;
        *B(c->r[18] + 77) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[17]) + 1;
        c->r[20] = 0x08A60000u;
        *B(c->r[17]) = (uint8_t)ARG(0);
        c->r[5] = *B(c->r[20] + 16876);
        ARG(0) = c->r[16];
        c->r[6] = 4; c->r[31] = 0x0891BD14u; f_0886E3CC(c);
        ARG(0) = c->r[20] + 0x41EC;
        c->r[5] = *B(ARG(0) + 1);
        ARG(0) = *W(c->r[16] + 92);
        c->r[6] = 4; c->r[31] = 0x0891BD28u; f_0886E3CC(c);
        ARG(0) = (uint32_t)S8(c->r[19] + 698);
        if (ARG(0) != 0) {
            ARG(0) = (uint32_t)S8(c->r[17]);
            c->r[5] = 1;
            if (ARG(0) == c->r[5]) {
                c->r[5] = (uint32_t)S8(c->r[16] + 337);
                ARG(0) = c->r[16];
                c->r[6] = 0x23F; c->r[31] = 0x0891BD54u; f_0887C408(c);
            }
        }
        ARG(0) = c->r[16];
        c->r[5] = 0x36; c->r[31] = 0x0891BD60u; f_0886B68C(c);
        ARG(0) = c->r[16];
        if (c->r[2] != 0) { grab_finish(c, 0x34, 0x0891BD90u); goto out; }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0891BD70u; f_0886B880(c);
    ARG(0) = (uint32_t)S8(c->r[17]);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(c->r[19] + 698);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; grab_finish(c, 0x35, 0x0891BE1Cu); goto out; }
        ARG(0) = c->r[16]; c->r[31] = 0x0891BDC8u; f_0886B954(c);
        ARG(0) = c->r[16];
        if (c->r[2] != 0) { grab_finish(c, 0x34, 0x0891BDECu); goto out; }
    }
    ARG(0) = (uint32_t)S8(c->r[18] + 77);
    {
        int clear = ARG(0) == 0;
        ARG(0) = 0xB;
        *B(c->r[19] + 656) = clear ? 0 : 0xB;
    }
    ARG(0) = (uint32_t)S16(c->r[19] + 22) + 1;
    *H(c->r[19] + 22) = (uint16_t)ARG(0);
    ARG(0) = *B(c->r[17] + 1) + 1;
    *B(c->r[17] + 1) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[17] + 1) & 0x1;
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S16(c->r[19] + 22) - 2;
        *H(c->r[19] + 22) = (uint16_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0891BE84u; f_08861848(c);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[20] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* The 0894EC88 start: +7 1, +11 from +697, +235 1, 0x08863114 and 0x0886CA2C (+194). */
static void turn_start_197(Cpu *c, uint32_t ra) {
    *B(c->r[16] + 7) = 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = (uint8_t)c->r[17];
    ARG(0) = c->r[16]; c->r[31] = ra; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = ra + 12; f_0886CA2C(c);
}

/* (a): by +192: 0 with step +7 0 the start and 0x08861674 (+194 twice, 6 more with +193, one on
 * by +290 bit 0 or the 0x08A7E5A8 limit against +508), else 0x0886D678; 1 +696 1 and with +193
 * 0x0894EE78, else the start and 0x08861674 (+194 + 0xC) or 0x0886D678; else with +199 clear
 * 0x0894F150 (+123), 0x08864888 (0x089524C4 negative, +132 not below +22) or 0x08861848. */
SFA_FUNC(0894EC88, turn_pose_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 192);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 1;
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 696) = 0;
        if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0894ED7Cu; f_0886D678(c); goto out; }
        ARG(0) = 1;
        turn_start_197(c, 0x0894ECD4u);
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
        ARG(0) = c->r[5] != 0 ? 6 : 0;
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        c->r[6] = (uint32_t)S8(c->r[16] + 373);
        c->r[5] <<= 1;
        ARG(0) = (ARG(0) + c->r[5]) & 0xFFFF;
        if (c->r[6] == 0) {
            c->r[5] = (uint32_t)S8(c->r[16] + 386);
            int other = c->r[5] != c->r[17];
            c->r[5] = (uint32_t)((int32_t)ARG(0) >> 1);
            if (!other) {
                c->r[5] = *H(c->r[16] + 290) & 0x1;
                int bit = c->r[5] != 0;
                c->r[5] = ARG(0);
                if (!bit) ARG(0) = (ARG(0) + 1) & 0xFFFF;
                c->r[5] = ARG(0);
                goto pose;
            }
        } else {
            c->r[5] = (uint32_t)((int32_t)ARG(0) >> 1);
        }
        c->r[6] = 0x08A7E5A8u;
        c->r[5] = (uint32_t)S16(c->r[5] + c->r[5] + c->r[6]);
        c->r[6] = (uint32_t)S16(c->r[16] + 508);
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
        {
            int below = c->r[5] != 0;
            c->r[5] = ARG(0);
            if (below) { ARG(0) = (ARG(0) + 1) & 0xFFFF; c->r[5] = ARG(0); }
        }
    pose:
        ARG(0) = c->r[16]; c->r[31] = 0x0894ED6Cu; f_08861674(c);
        goto out;
    }
    if (ARG(0) == c->r[17]) {
        ARG(0) = (uint32_t)S8(c->r[16] + 193);
        *B(c->r[16] + 696) = (uint8_t)c->r[17];
        if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0894EDFCu; f_0894EE78(c); goto out; }
        ARG(0) = *B(c->r[16] + 7);
        {
            int stepped = ARG(0) != 0;
            ARG(0) = 1;
            if (stepped) { ARG(0) = c->r[16]; c->r[31] = 0x0894EDECu; f_0886D678(c); goto out; }
        }
        turn_start_197(c, 0x0894EDBCu);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] = (c->r[5] + 0xC) & 0xFFFF; c->r[31] = 0x0894EDDCu; f_08861674(c);
        goto out;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 199);
    if (ARG(0) != 0) goto out;
    ARG(0) = (uint32_t)S8(c->r[16] + 123);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0894EE20u; f_0894F150(c); goto out; }
    ARG(0) = c->r[16]; c->r[31] = 0x0894EE30u; f_089524C4(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0894EE54u; f_08864888(c); goto out; }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0894EE64u; f_08861848(c);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (a): by step +7: 0 0x08956880, then the drop (+16 by +96, +96 by +104) until +22 reaches +132,
 * there the landing (+22 to +132, the hit flags cleared, 0x092E1228's +35 and +0x336 0xA,
 * 0x0887C408 (+337, 0x20B)); 1 0x0886CA2C (7), 0x08837098, +11 from +697 and 0x088616EC (0x22);
 * 2 on the ground 0x08861848, in the air the +0x33A 0x1E wait and 0x088616EC (0x23); 3 the wait
 * down (+16 0x80000 back) and 0x08861848, then 0x088616EC (0x24); 4 0x08956270. */
SFA_FUNC(089559B0, throw_drop_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1;
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089559D4u; f_08956880(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] != 0) {
            ARG(0) = *W(c->r[16] + 16);
            c->r[5] = *W(c->r[16] + 96);
            c->r[6] = *W(c->r[16] + 104);
            *W(c->r[16] + 16) = ARG(0) + c->r[5];
            ARG(0) = c->r[5] + c->r[6];
            *W(c->r[16] + 96) = ARG(0);
            goto out;
        }
        c->r[5] = *B(c->r[16] + 7);
        *B(c->r[16] + 270) = 0;
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *B(c->r[16] + 562) = 0;
        *B(c->r[16] + 560) = 0;
        *B(c->r[16] + 561) = 0;
        c->r[5] = 0;
        *B(c->r[16] + 73) = 0;
        *B(c->r[16] + 125) = 0;
        *H(c->r[16] + 778) = 0;
        *B(c->r[16] + 126) = 0;
        *B(c->r[16] + 656) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        c->r[5] = 0x092E1228u;
        ARG(0) = 0xA;
        c->r[6] = c->r[16] + 0x334;
        *B(c->r[5] + 35) = 0xA;
        *B(c->r[6] + 2) = 0xA;
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        ARG(0) = c->r[16];
        c->r[6] = 0x20B; c->r[31] = 0x08955A68u; f_0887C408(c);
        goto out;
    }
    c->r[6] = 2;
    if (ARG(0) == c->r[5]) {
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 7; c->r[31] = 0x08955A8Cu; f_0886CA2C(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08955A94u; f_08837098(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        ARG(0) = c->r[16];
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        c->r[5] = 0x22; c->r[31] = 0x08955AA8u; f_088616EC(c);
        goto out;
    }
    if (ARG(0) == c->r[6]) {
        c->r[6] = (uint32_t)S8(c->r[16] + 75);
        int air = (int32_t)c->r[6] < 0;
        ARG(0) += 1;
        if (!air) { ARG(0) = c->r[16]; c->r[31] = 0x08955ACCu; f_08861848(c); goto out; }
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x1E;
        c->r[6] = c->r[16] + 0x334;
        *B(c->r[6] + 6) = 0x1E;
        *B(c->r[16] + 235) = (uint8_t)c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = 0x23; c->r[31] = 0x08955AF4u; f_088616EC(c);
        goto out;
    }
    c->r[5] = 3;
    {
        int other = ARG(0) != c->r[5];
        c->r[5] = 4;
        if (other) {
            if (ARG(0) == c->r[5]) { ARG(0) = c->r[16]; c->r[31] = 0x08955B84u; f_08956270(c); }
            goto out;
        }
    }
    ARG(0) = c->r[16] + 0x334;
    c->r[5] = (uint32_t)S8(ARG(0) + 6) - 1;
    c->r[6] = c->r[5] << 24;
    *B(ARG(0) + 6) = (uint8_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x24; c->r[31] = 0x08955B6Cu; f_088616EC(c);
        goto out;
    }
    c->r[6] = *B(c->r[16] + 11);
    c->r[5] = *W(c->r[16] + 16);
    ARG(0) = 0x80000;
    ARG(0) = c->r[6] != 0 ? c->r[5] + ARG(0) : c->r[5] - ARG(0);
    *W(c->r[16] + 16) = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x08955B50u; f_08861848(c);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (a, with owner +88 o): the start (+4 1, +9 0, +350 from +13, the 0x08A9F4DC/0x08A9F3D4 move
 * tables), 0x08876998, o's +24/+86/+164 copied, 0x089AF87C for a kind +3; the 0x08AA27A8 rise to
 * +22, the 0x08AA2818/0x08AA27B8 speeds by +346 to +100/+96 and the 0x08AA2798 offset to +18
 * (negated unless +11), kind 5 back to 1 with +346 less 12, the 0x08A9F2D8/0x08A9F358 tables,
 * 0x0887684C (+346), the kind 1 push (+96 by 0x10000 against +11) on o's +78 -1 and 0x089AF40C. */
SFA_FUNC(089AF268, child_launch_start) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = 1;
    ARG(0) = *B(c->r[16] + 13);
    *B(c->r[16] + 4) = 1;
    *B(c->r[16] + 9) = 0;
    *B(c->r[16] + 350) = (uint8_t)ARG(0);
    *W(c->r[16] + 128) = 0x08A9F4DCu;
    ARG(0) = 0x08A9F3D4u;
    *W(c->r[16] + 200) = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089AF2B4u; f_08876998(c);
    c->r[17] = *W(c->r[16] + 88);
    ARG(0) = *H(c->r[17] + 24);
    *H(c->r[16] + 24) = (uint16_t)ARG(0);
    ARG(0) = *H(c->r[17] + 86);
    c->r[5] = *B(c->r[16] + 3);
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    ARG(0) = *W(c->r[17] + 164);
    *W(c->r[16] + 164) = ARG(0);
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x089AF2E0u; f_089AF87C(c); }
    c->r[7] = *B(c->r[16] + 3);
    c->r[6] = c->r[7] + c->r[7];
    c->r[5] = (uint32_t)S16(c->r[6] + 0x08AA27A8u);
    ARG(0) = (uint32_t)S16(c->r[16] + 22) + c->r[5];
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 346);
    c->r[6] = (uint32_t)S16(c->r[6] + 0x08AA2798u);
    c->r[8] = c->r[5] << 2;
    ARG(0) = *W(c->r[8] + 0x08AA2818u);
    *W(c->r[16] + 100) = ARG(0);
    ARG(0) = *W(c->r[8] + 0x08AA27B8u);
    c->r[8] = 5;
    if (c->r[7] == c->r[8]) {
        c->r[5] += 0xFFFFFFF4u;
        *B(c->r[16] + 3) = (uint8_t)c->r[18];
        *B(c->r[16] + 346) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)S8(c->r[16] + 346);
    }
    c->r[7] = *B(c->r[16] + 11);
    if (c->r[7] == 0) {
        c->r[6] = (uint32_t)(int32_t)(int16_t)(0 - c->r[6]);
        ARG(0) = 0 - ARG(0);
    }
    c->r[7] = (uint32_t)S16(c->r[16] + 18);
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = c->r[7] + c->r[6];
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    *W(c->r[16] + 352) = 0x08A9F2D8u;
    ARG(0) = 0x08A9F358u;
    *W(c->r[16] + 356) = ARG(0);
    c->r[5] = (uint32_t)((int32_t)(c->r[5] << 24) >> 24) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x089AF3B0u; f_0887684C(c);
    ARG(0) = *B(c->r[16] + 3);
    c->r[5] = 1;
    if (ARG(0) == c->r[5]) {
        ARG(0) = (uint32_t)S8(c->r[17] + 78);
        c->r[5] = 0xFFFFFFFFu;
        if (ARG(0) == c->r[5]) {
            c->r[5] = *B(c->r[16] + 11);
            ARG(0) = c->r[5] != 0 ? 0xFFFF0000u : 0x10000u;
            c->r[5] = *W(c->r[16] + 96);
            ARG(0) = c->r[5] + ARG(0);
            *W(c->r[16] + 96) = ARG(0);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089AF3F4u; f_089AF40C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* One 089B4080 slot (as 0895BD3C's): with its first byte (t0) set it is taken over the best
 * (a3, its byte a2) when there is none or the best's +2 half is below its own. */
static void best_slot_b(Cpu *c, uint32_t p) {
    if (c->r[8] == 0) return;
    int none = c->r[6] == 0;
    c->r[8] = c->r[7] + 2;
    if (!none) {
        c->r[9] = p + 2;
        c->r[8] = *H(c->r[8]);
        c->r[9] = *H(c->r[9]);
        c->r[8] = (int32_t)c->r[8] < (int32_t)c->r[9];
        if (c->r[8] == 0) return;
    }
    c->r[7] = p;
    c->r[6] = *B(c->r[7]);
}

/* (a, with owner +88 o): as 0895BD3C, with the best slot to 0x089B3CFC. */
SFA_FUNC(089B4080, best_slot_pick_b) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    *B(ARG(0) + 1) = 0;
    c->r[6] = *B(ARG(0) + 3);
    c->r[7] = (uint32_t)S8(c->r[5] + 338);
    *W(c->r[29] + 16) = c->r[31];
    {
        int other = c->r[6] != c->r[7];
        c->r[6] = 0x092E0000u;
        if (other) {
            c->r[5] = *B(ARG(0) + 4) + 1;
            *B(ARG(0) + 4) = (uint8_t)c->r[5];
            goto out;
        }
    }
    c->r[6] = (uint32_t)S8(0x092E1228u + 36);
    if (c->r[6] != 0) goto out;
    c->r[6] = (uint32_t)S8(ARG(0) + 78);
    {
        static const uint16_t slots[2][4] = { { 0x378, 0x3A0, 0x3A8, 0x3B0 }, { 0x380, 0x3B8, 0x3C0, 0x3C8 } };
        const uint16_t *s = slots[c->r[6] != 0];
        c->r[7] = c->r[5] + s[0];
        for (int i = 1; i < 4; i++) {
            c->r[8] = *B(c->r[5] + s[i]);
            if (i == 1) c->r[6] = *B(c->r[7]);
            best_slot_b(c, c->r[5] + s[i]);
        }
    }
    if (c->r[6] == 0) goto out;
    c->r[5] = c->r[7]; c->r[31] = 0x089B420Cu; f_089B3CFC(c);
out:
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (a): in the air (+193) 0x088D3EC0, 0x088D31EC without a +76 cue and on landing (0x088D35D0 1)
 * +7 on, 0x088D36D0, 0x0886731C, +82 7 when +828 was -1, the 0x100000 bounce and 0x088D3140,
 * 0x088D3A64 (0x20), 0x088D2DBC and 0x088D3960 (0, 0); on the ground with +194 clear, +123, the
 * +832/+760 bit 6, +76 and +752 low 2 the +194 2 start (0x0886CA2C, 0x088D3A64 0x24); else
 * 0x088D3EC0, 0x08862004 and on landing 0x088D3ABC, 0x088D2DBC, 0x088D3960 (0, 0), or with +327
 * on the ground a 0x0886BB1C turn (0x08861F68 and the 1/0/3/3 start, +567 -1). */
SFA_FUNC(089C05A8, hop_land_steps) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 193);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089C05D0u; f_088D3EC0(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 76);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089C05E4u; f_088D31EC(c); }
        ARG(0) = c->r[16]; c->r[31] = 0x089C05ECu; f_088D35D0(c);
        if (c->r[2] != c->r[17]) goto out;
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 696) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x089C060Cu; f_088D36D0(c);
        *B(c->r[16] + 73) = 0;
        *B(c->r[16] + 235) = 0;
        *W(c->r[16] + 832) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x089C0620u; f_0886731C(c);
        ARG(0) = *W(c->r[16] + 828);
        c->r[5] = 0xFFFFFFFFu;
        {
            int was = ARG(0) == c->r[5];
            ARG(0) = 7;
            *W(c->r[16] + 828) = 0;
            *H(c->r[16] + 82) = was ? 7 : 0;
        }
        *B(c->r[16] + 235) = 0;
        ARG(0) = 0x100000;
        *W(c->r[16] + 96) = ARG(0);
        *W(c->r[16] + 104) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x089C065Cu; f_088D3140(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x20; c->r[31] = 0x089C0668u; f_088D3A64(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089C0670u; f_088D2DBC(c);
        ARG(0) = c->r[16];
        c->r[5] = 0;
        c->r[6] = 0; c->r[31] = 0x089C0680u; f_088D3960(c);
        goto out;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 123);
        if (ARG(0) != 0) {
            ARG(0) = *W(c->r[16] + 832);
            ARG(0) = ARG(0) == 0 ? *H(c->r[16] + 760) : ARG(0) & 0xFFFF;
            ARG(0) &= 0x40;
            if (ARG(0) != 0) {
                ARG(0) = (uint32_t)S8(c->r[16] + 76);
                if (ARG(0) != 0) {
                    c->r[5] = *H(c->r[16] + 752);
                    ARG(0) = 2;
                    c->r[5] &= 0xF;
                    if (c->r[5] == ARG(0)) {
                        *B(c->r[16] + 194) = 2;
                        c->r[5] = (uint32_t)S8(c->r[16] + 194);
                        *B(c->r[16] + 123) = 0;
                        *B(c->r[16] + 235) = (uint8_t)c->r[17];
                        ARG(0) = c->r[16]; c->r[31] = 0x089C073Cu; f_0886CA2C(c);
                        ARG(0) = c->r[16];
                        c->r[5] = 0x24; c->r[31] = 0x089C0748u; f_088D3A64(c);
                        goto out;
                    }
                }
            }
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089C06E8u; f_088D3EC0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089C06F0u; f_08862004(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089C06F8u; f_088D35D0(c);
    if (c->r[2] == c->r[17]) {
        ARG(0) = c->r[16]; c->r[31] = 0x089C0708u; f_088D3ABC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089C0710u; f_088D2DBC(c);
        ARG(0) = c->r[16];
        c->r[5] = 0;
        c->r[6] = 0; c->r[31] = 0x089C0720u; f_088D3960(c);
        goto out;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 327);
    if (ARG(0) == 0) goto out;
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    if (ARG(0) != 0) goto out;
    ARG(0) = c->r[16]; c->r[31] = 0x089C0778u; f_0886BB1C(c);
    if (c->r[2] == 0) goto out;
    ARG(0) = c->r[16]; c->r[31] = 0x089C0788u; f_08861F68(c);
    ARG(0) = 1;
    *B(c->r[16] + 4) = 1;
    ARG(0) = 3;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 3;
    c->r[5] = 0xFFFFFFFFu;
    *B(c->r[16] + 7) = 3;
    *B(c->r[16] + 567) = 0xFF;
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}
