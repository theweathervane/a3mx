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
void f_08809BC8(Cpu *c); void f_08809FC8(Cpu *c); void f_0880A004(Cpu *c); void f_0880A6CC(Cpu *c);
void f_0880B6CC(Cpu *c); void f_08814670(Cpu *c); void f_08819A20(Cpu *c); void f_0881DF10(Cpu *c);
void f_0881F684(Cpu *c); void f_08821F9C(Cpu *c); void f_0882DB4C(Cpu *c); void f_0882E0D0(Cpu *c);
void f_0882E264(Cpu *c); void f_0882F354(Cpu *c); void f_0882FC2C(Cpu *c); void f_08830384(Cpu *c);
void f_0884A264(Cpu *c); void f_0884AE40(Cpu *c); void f_088616EC(Cpu *c); void f_08861848(Cpu *c);
void f_0886469C(Cpu *c); void f_08877258(Cpu *c); void f_0888D5B0(Cpu *c); void f_088937D4(Cpu *c);
void f_088D43BC(Cpu *c); void f_088D4DE8(Cpu *c); void f_088DD124(Cpu *c); void f_088DD22C(Cpu *c);
void f_088E40D8(Cpu *c); void f_088E4B5C(Cpu *c); void f_0894C1E4(Cpu *c); void f_0894C268(Cpu *c);
void f_089E0B64(Cpu *c); void f_089F31AC(Cpu *c);

/* (a, b): the round's sides (x 0x092E3EA0, y 0x092E4338, swapped by a's +57/+41/b's +49): with a's
 * +114 8 y takes x's +386/+450 and both their +338 stance is mirrored (4/0x12 and 6/0x14 by
 * +386's sign); the +400/+404 flags shared; 0x0882F354 on +114 8 or 0xF; b's +20 the first of
 * the 0x09517988 picks that 0x08830384 refuses (up to b's +72), the third side 0x092E47D0's +338
 * and +386 from it and 0x095179B0, then 0x0882FC2C (a, b, x). */
SFA_FUNC(08831318, round_sides_pick) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = c->r[5];
    ARG(0) = 0x092E3EA0u;
    c->r[9] = (uint32_t)S8(c->r[16] + 57);
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 32) = c->r[20];
    c->r[18] = ARG(0);
    c->r[6] = 3;
    c->r[8] = (uint32_t)S8(c->r[16] + 114);
    c->r[7] = 8;
    c->r[5] = 0x092E4338u;
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 36) = c->r[21];
    *W(c->r[29] + 40) = c->r[31];
    c->r[20] = 0x09517988u;
    if (c->r[9] == c->r[6]) {
        c->r[9] = c->r[6];
        c->r[6] = (uint32_t)S8(c->r[16] + 41);
        int other = c->r[6] != c->r[9];
        c->r[6] &= 0x1;
        int swap;
        if (!other) {
            c->r[6] = (uint32_t)S8(c->r[17] + 49);
            swap = c->r[6] == 0;
        } else {
            swap = c->r[6] != 0;
        }
        if (swap) { c->r[18] = c->r[5]; c->r[5] = ARG(0); }
    }
    if (c->r[8] == c->r[7]) {
        ARG(0) = (uint32_t)S8(c->r[18] + 386);
        *B(c->r[5] + 386) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[18] + 450);
        *B(c->r[5] + 450) = (uint8_t)ARG(0);
        c->r[6] = (uint32_t)S8(c->r[18] + 386);
        {
            int fwd = (int32_t)c->r[6] >= 0;
            ARG(0) = (uint32_t)S8(c->r[18] + 338);
            c->r[8] = fwd ? 0x12 : 4;
            c->r[6] = fwd ? 0x14 : 6;
            if (ARG(0) == c->r[8]) {
                ARG(0) = fwd ? 4 : 0x12;
                *B(c->r[18] + 338) = (uint8_t)ARG(0);
                ARG(0) = (uint32_t)S8(c->r[18] + 338);
            }
            int eq = ARG(0) == c->r[6];
            ARG(0) = fwd ? 6 : 0x14;
            if (eq) *B(c->r[18] + 338) = (uint8_t)ARG(0);
        }
        ARG(0) = (uint32_t)S8(c->r[5] + 386);
        {
            int fwd = (int32_t)ARG(0) >= 0;
            c->r[6] = (uint32_t)S8(c->r[5] + 338);
            c->r[8] = fwd ? 0x12 : 4;
            ARG(0) = fwd ? 0x14 : 6;
            if (c->r[6] == c->r[8]) {
                c->r[6] = fwd ? 4 : 0x12;
                *B(c->r[5] + 338) = (uint8_t)c->r[6];
                c->r[6] = (uint32_t)S8(c->r[5] + 338);
            }
            int eq = c->r[6] == ARG(0);
            ARG(0) = fwd ? 6 : 0x14;
            if (eq) *B(c->r[5] + 338) = (uint8_t)ARG(0);
        }
    }
    ARG(0) = *W(c->r[18] + 400);
    c->r[6] = *W(c->r[5] + 400);
    ARG(0) |= c->r[6];
    *W(c->r[5] + 400) = ARG(0);
    *W(c->r[18] + 400) = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[18] + 404);
    c->r[6] = (uint32_t)S16(c->r[5] + 404);
    ARG(0) |= c->r[6];
    *H(c->r[5] + 404) = (uint16_t)ARG(0);
    *H(c->r[18] + 404) = (uint16_t)ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 114);
    ARG(0) = c->r[16];
    if (c->r[5] == c->r[7] || (ARG(0) = 0xF, c->r[5] == ARG(0))) {
        ARG(0) = c->r[16];
        c->r[5] = c->r[17]; c->r[31] = 0x088314BCu; f_0882F354(c);
    }
    ARG(0) = (uint32_t)S16(c->r[17] + 72);
    c->r[19] = 0;
    ARG(0) = (int32_t)ARG(0) < 0;
    c->r[21] = c->r[20];
    if (ARG(0) != 0) {
        *H(c->r[17] + 20) = (uint16_t)c->r[19];
    } else {
        for (;;) {
            ARG(0) = *B(c->r[21]);
            c->r[5] = c->r[18]; c->r[31] = 0x088314DCu; f_08830384(c);
            if (c->r[2] == 0) { *H(c->r[17] + 20) = (uint16_t)c->r[19]; break; }
            ARG(0) = (uint32_t)S16(c->r[17] + 72);
            c->r[19] += 1;
            ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[19];
            c->r[21] = c->r[19] + c->r[20];
            if (ARG(0) != 0) { *H(c->r[17] + 20) = (uint16_t)c->r[19]; break; }
        }
    }
    ARG(0) = *B(c->r[21]);
    c->r[5] = 0x092E47D0u;
    *B(c->r[5] + 338) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[19] + 0x095179B0u);
    c->r[7] = (uint32_t)S8(c->r[5] + 338);
    *B(c->r[5] + 386) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = c->r[17];
    c->r[6] = c->r[18]; c->r[31] = 0x08831534u; f_0882FC2C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[20] = *W(c->r[29] + 32);
    c->r[21] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* (a): the training/demo restart: the first frame +3 on unless 0x08E7596D; then 0x08E75969/A
 * cleared, the side by 0x08E75945 bit 0 reset by +9 (0x0884A264 0 or 1, +557/+555 cleared),
 * 0x0882DB4C, 0x0880A004, 0x08809BC8 (0x1E); for mode +5 5/6 (+23 clear) or +21 1, or 0x08B02648
 * not the mode and the mode 4 or 0: both fighters 0x0886469C and put back at 0x220/0x2E0 x 0x28,
 * the camera and the round state cleared, and the round restart calls. */
static void demo_round_restart_run(Cpu *c, int entry) {
    switch (entry) {
    case 0: break;
    case 1: goto e_088497F0;
    }
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    ARG(0) = *B(c->r[16] + 3);
    c->r[19] = 0x092E3EA0u;
    c->r[18] = 0x092E4338u;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 32) = c->r[20];
    *W(c->r[29] + 36) = c->r[31];
    c->r[17] = 0x08E75910u;
    if (ARG(0) == 0) {
        c->r[5] = (uint32_t)S8(c->r[17] + 93);
        ARG(0) += 1;
        if (c->r[5] == 0) *B(c->r[16] + 3) = (uint8_t)ARG(0);
        goto out;
    }
    *B(c->r[17] + 89) = 0;
    ARG(0) = (uint32_t)S8(c->r[17] + 53);
    *B(c->r[17] + 90) = 0;
    c->r[5] = ARG(0) & 0x1;
    ARG(0) = *B(c->r[16] + 9);
    c->r[20] = c->r[5] != 0 ? c->r[18] : c->r[19];
    if (ARG(0) == 0 || (c->r[5] = 1, ARG(0) == c->r[5])) {
        c->r[5] = 1;
        ARG(0) = c->r[20];
        c->r[5] = 0; c->r[31] = 0x088497E8u; f_0884A264(c);
        *B(c->r[20] + 557) = 0;
    } else {
e_088497F0:;
        c->r[5] = 2;
        int two = ARG(0) == c->r[5];
        ARG(0) = c->r[20];
        if (two) { c->r[5] = 1; c->r[31] = 0x08849804u; f_0884A264(c); }
        *B(c->r[20] + 557) = 0;
    }
    *B(c->r[20] + 555) = 0; c->r[31] = 0x08849810u; f_0882DB4C(c);
    c->r[31] = 0x08849818u; f_0880A004(c);
    ARG(0) = 0x1E; c->r[31] = 0x08849820u; f_08809BC8(c);
    c->r[20] = *B(c->r[16] + 5);
    ARG(0) = 5;
    {
        int five = c->r[20] == ARG(0);
        ARG(0) = 6;
        if (five || c->r[20] == ARG(0)) {
            ARG(0) = *B(c->r[16] + 23);
            if (ARG(0) != 0) goto restart;
            else { ARG(0) = 0x08B00000u; goto mode; }
        } else {
            ARG(0) = *B(c->r[16] + 21);
            c->r[5] = 1;
            int one = ARG(0) == c->r[5];
            ARG(0) = 0x08B00000u;
            if (one) {
                ARG(0) = *B(c->r[16] + 23);
                if (ARG(0) != 0) goto restart;
                else { ARG(0) = 0x08B00000u; goto mode; }
            } else {
                goto mode;
            }
        }
    }
mode:
    ARG(0) = *W(ARG(0) + 9800);
    {
        int same = ARG(0) == c->r[20];
        ARG(0) = 4;
        if (same) goto out;
    }
    if (c->r[20] != ARG(0) && c->r[20] != 0) goto out;
restart:
    ARG(0) = c->r[19]; c->r[31] = 0x0884987Cu; f_0886469C(c);
    ARG(0) = c->r[18]; c->r[31] = 0x08849884u; f_0886469C(c);
    ARG(0) = 0x220;
    c->r[5] = 0x28;
    *H(c->r[19] + 18) = 0x220;
    ARG(0) = 1;
    *H(c->r[19] + 22) = 0x28;
    c->r[6] = 1;
    *B(c->r[19] + 11) = 1;
    *B(c->r[19] + 697) = 1;
    *B(c->r[19] + 590) = 0;
    ARG(0) = 0x2E0;
    *H(c->r[18] + 18) = 0x2E0;
    *H(c->r[18] + 22) = 0x28;
    *B(c->r[18] + 11) = 0;
    *B(c->r[18] + 697) = 0;
    *B(c->r[18] + 590) = 0;
    *H(c->r[17] + 22) = 0;
    *H(c->r[17] + 20) = 0;
    *H(c->r[17] + 18) = 0;
    ARG(0) = 0x092E88A0u;
    c->r[5] = (uint32_t)S16(ARG(0) + 10);
    c->r[6] = (uint32_t)S16(ARG(0) + 14);
    *H(ARG(0) + 34) = (uint16_t)c->r[5];
    *H(ARG(0) + 38) = (uint16_t)c->r[6];
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    *H(ARG(0) + 22) = (uint16_t)c->r[6];
    *H(c->r[17] + 10) = 0;
    *H(c->r[17] + 8) = 0;
    *H(c->r[17] + 6) = 0;
    ARG(0) = 0x092E1228u;
    *B(ARG(0) + 45) = 0;
    *H(c->r[16] + 36) = 0;
    *H(c->r[16] + 34) = 0;
    *H(c->r[16] + 32) = 0;
    *H(c->r[18] + 782) = 0;
    *H(c->r[16] + 30) = 0;
    *H(c->r[19] + 782) = 0;
    *B(c->r[18] + 357) = 0;
    *B(c->r[19] + 357) = 0;
    *B(c->r[16] + 40) = 0;
    *B(c->r[16] + 41) = 0; c->r[31] = 0x08849930u; f_08821F9C(c);
    c->r[31] = 0x08849938u; f_0881F684(c);
    c->r[31] = 0x08849940u; f_0882E0D0(c);
    ARG(0) = 0; c->r[31] = 0x08849948u; f_0882E264(c);
    c->r[31] = 0x08849950u; f_0881DF10(c);
    c->r[31] = 0x08849958u; f_0888D5B0(c);
    c->r[31] = 0x08849960u; f_08819A20(c);
    c->r[31] = 0x08849968u; f_0884AE40(c);
    c->r[31] = 0x08849970u; f_0880B6CC(c);
    c->r[31] = 0x08849978u; f_08809FC8(c);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[20] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

SFA_FUNC(08849754, demo_round_restart) { demo_round_restart_run(c, 0); }

/* Tails of 08849754, entered at their own points in its frame. */
SFA_FUNC(088497F0, demo_round_restart_tail) { demo_round_restart_run(c, 1); }

/* (a, b): the ranking entry. Unless 0x088937D4 rejects the last row of the 0x08A07628 table
 * (+0x90, or +0x130 off stage 4 by 0x092E1228's +79) both +460 get 0xA and a's +474 -1; else the
 * rows above the place shift down (0x088937D4 per row, at most 9), both +460 the place and +474 1,
 * the row filled: "CAP"/"COM" per side by 0x08E75945 (clearing +474 for a COM), the two +448
 * characters, a's +450, +478, +472 and +469..+471. */
SFA_FUNC(088935D8, ranking_entry_add) {
    c->r[29] -= 0x40;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[7] = (uint32_t)S8(0x092E1228u + 79);
    ARG(0) = 0x08A07628u;
    c->r[6] = 4;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[20];
    *W(c->r[29] + 36) = c->r[21];
    *W(c->r[29] + 40) = c->r[22];
    *W(c->r[29] + 44) = c->r[23];
    *W(c->r[29] + 48) = c->r[31];
    c->r[17] = c->r[5];
    c->r[18] = c->r[7] != c->r[6] ? ARG(0) + 0xA0 + 0x90 : ARG(0) + 0x90;
    ARG(0) = c->r[16];
    c->r[5] = c->r[18]; c->r[31] = 0x08893640u; f_088937D4(c);
    ARG(0) = 0xA;
    if (c->r[2] == 0) {
        *B(c->r[16] + 460) = 0xA;
        *B(c->r[17] + 460) = 0xA;
        ARG(0) = 0xFFFFFFFFu;
        *B(c->r[16] + 474) = 0xFF;
        goto out;
    }
    c->r[22] = 0x08E75910u;
    c->r[19] = 9;
    c->r[21] = 1;
    c->r[23] = 0x43;
    c->r[20] = c->r[18];
    for (;;) {
        c->r[18] = c->r[20] - 16;
        ARG(0) = c->r[16];
        c->r[5] = c->r[18]; c->r[31] = 0x08893670u; f_088937D4(c);
        ARG(0) = c->r[18];
        if (c->r[2] == 0) break;
        for (c->r[5] = 0; c->r[5] < 0x10; ) {
            c->r[6] = *B(ARG(0));
            c->r[5] += 1;
            *B(c->r[20]) = (uint8_t)c->r[6];
            ARG(0) += 1;
            c->r[20] += 1;
        }
        c->r[6] = 0;
        c->r[19] -= 1;
        c->r[20] = c->r[18];
        if (c->r[19] == 0) break;
    }
    *B(c->r[16] + 460) = (uint8_t)c->r[19];
    *B(c->r[17] + 460) = (uint8_t)c->r[19];
    *B(c->r[16] + 474) = (uint8_t)c->r[21];
    *B(c->r[17] + 474) = (uint8_t)c->r[21];
    ARG(0) = (uint32_t)S8(c->r[16] + 337);
    c->r[5] = (uint32_t)S8(c->r[22] + 53);
    ARG(0) = c->r[5] & (c->r[21] << (ARG(0) & 31));
    {
        int human = ARG(0) != 0;
        ARG(0) = human ? 0x41 : 0x4F;
        c->r[5] = human ? 0x50 : 0x4D;
        *B(c->r[20]) = (uint8_t)c->r[23];
        *B(c->r[20] + 1) = (uint8_t)ARG(0);
        *B(c->r[20] + 2) = (uint8_t)c->r[5];
        if (!human) *B(c->r[16] + 474) = 0;
    }
    ARG(0) = (uint32_t)S8(c->r[17] + 337);
    c->r[5] = (uint32_t)S8(c->r[22] + 53);
    c->r[21] = c->r[5] & (c->r[21] << (ARG(0) & 31));
    {
        int human = c->r[21] != 0;
        ARG(0) = human ? 0x41 : 0x4F;
        c->r[5] = human ? 0x50 : 0x4D;
        *B(c->r[20] + 4) = (uint8_t)c->r[23];
        *B(c->r[20] + 5) = (uint8_t)ARG(0);
        *B(c->r[20] + 6) = (uint8_t)c->r[5];
        if (!human) *B(c->r[17] + 474) = 0;
    }
    c->r[23] = (uint32_t)S8(c->r[16] + 448);
    *B(c->r[20] + 8) = (uint8_t)c->r[23];
    ARG(0) = (uint32_t)S8(c->r[17] + 448);
    *B(c->r[20] + 9) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 450);
    *B(c->r[20] + 10) = (uint8_t)ARG(0);
    ARG(0) = *H(c->r[16] + 478);
    *B(c->r[20] + 12) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 472);
    *B(c->r[20] + 11) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 469);
    *B(c->r[20] + 13) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 470);
    *B(c->r[20] + 14) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 471);
    *B(c->r[20] + 15) = (uint8_t)ARG(0);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[20] = *W(c->r[29] + 32);
    c->r[21] = *W(c->r[29] + 36);
    c->r[22] = *W(c->r[29] + 40);
    c->r[23] = *W(c->r[29] + 44);
    c->r[31] = *W(c->r[29] + 48);
    c->r[29] += 0x40;
}

/* (a): the stat editor start for the side by +53 bit 0 (its pad to 0x09525DF0, its +784 record
 * r), 0x08814670; the first frame the 0x08A3E8D8 defaults by r's +2 to the editor rows (+20..+28
 * and +30..+38) and r's +38..+46, the column +42, 1000 points, the rest cleared, the editor's
 * record r, 0x088D43BC, +8 and +16 from 0x08A05AA0; after it the page on, the fade by r's +2
 * (0x089E0B64) and 0x08821F9C, 0x088D4DE8. */
SFA_FUNC(088D4430, stat_edit_start) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 53);
    c->r[5] = 0x08E70000u;
    c->r[6] = ARG(0) & 0x1;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[6] != 0 ? 0x08E75BA0u : 0x08E75BCCu;
    *W(0x09525DF0u) = ARG(0);
    ARG(0) = 0x092E0000u;
    c->r[17] = *W((c->r[6] != 0 ? 0x092E3EA0u : 0x092E4338u) + 784);
    c->r[31] = 0x088D448Cu; f_08814670(c);
    ARG(0) = *H(c->r[16] + 6);
    {
        int later = ARG(0) != 0;
        ARG(0) += 1;
        if (later) {
            ARG(0) = *H(c->r[16] + 4);
            *H(c->r[16] + 6) = 0;
            ARG(0) += 1;
            *H(c->r[16] + 4) = (uint16_t)ARG(0);
            *H(c->r[16] + 8) = 0;
            *H(c->r[16] + 10) = 0;
            *H(c->r[16] + 12) = 0;
            c->r[16] = (uint32_t)S8(c->r[17] + 2);
            if ((int32_t)c->r[16] < 0) {
                ARG(0) = 0xFF800000u;
                c->r[5] = ARG(0);
                c->r[6] = 0xFF100000u; c->r[31] = 0x088D45F4u; f_089E0B64(c);
            } else if (c->r[16] == 0) {
                ARG(0) = 0xFF008000u;
                c->r[5] = ARG(0);
                c->r[6] = 0xFF001000u; c->r[31] = 0x088D461Cu; f_089E0B64(c);
            } else {
                ARG(0) = 0xFF000080u;
                c->r[5] = ARG(0);
                c->r[6] = 0xFF000010u; c->r[31] = 0x088D4638u; f_089E0B64(c);
            }
            c->r[31] = 0x088D4640u; f_08821F9C(c);
            c->r[31] = 0x088D4648u; f_088D4DE8(c);
            goto out;
        }
    }
    *H(c->r[16] + 6) = (uint16_t)ARG(0);
    c->r[5] = 0x08A3E8D8u;
    c->r[6] = 0x09520000u;
    c->r[16] = 0x09525DA0u;
    for (int i = 0; i < 5; i++) {
        c->r[7] = (uint32_t)S8(c->r[17] + 2);
        ARG(0) = (uint32_t)S8(c->r[7] + (c->r[7] << 2) + c->r[5] + 5 + i);
        *H(c->r[16] + 20 + 2 * i) = (uint16_t)ARG(0);
        *H(c->r[16] + 30 + 2 * i) = (uint16_t)ARG(0);
        *H(c->r[17] + 38 + 2 * i) = (uint16_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[17] + 2);
    c->r[5] = 0x3E8;
    *B(c->r[16] + 42) = (uint8_t)ARG(0);
    *W(c->r[16] + 4) = 0x3E8;
    *B(c->r[16] + 43) = 0;
    *W(c->r[16] + 12) = 0;
    *B(c->r[16] + 44) = 0;
    *B(c->r[16] + 45) = 0;
    *B(c->r[16] + 46) = 0;
    *B(c->r[16] + 47) = 0;
    *W(c->r[6] + 23968) = c->r[17]; c->r[31] = 0x088D45A4u; f_088D43BC(c);
    ARG(0) = *W(c->r[16] + 4);
    c->r[5] = 0x08A058A0u;
    *W(c->r[16] + 8) = ARG(0);
    ARG(0) = *W(c->r[5] + 512);
    *W(c->r[16] + 16) = ARG(0);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* One 088E5DC8 label: 0x0880A6CC on the second screen (b set), else 0x088E40D8. */
static void label_draw(Cpu *c, uint32_t ra_a, uint32_t ra_b) {
    if (c->r[21] != 0) { c->r[31] = ra_a; f_0880A6CC(c); }
    else { c->r[31] = ra_b; f_088E40D8(c); }
}

/* (a, b): the two name labels: 0x088DD22C; for the first (x 8, or 0xD8 with +32) and the
 * second (the other x) the 0x08B03F50 name by 0x088DD124 / +12 formatted (0x089F31AC with the
 * 0x08A013E8 text) into 0x08A3F118 / 0x08A3F137, drawn at x + 0x34 and b + 0x60, and
 * 0x088E4B5C (a, the name, x, b + 0x75, 0x13 or 0x10 with b, 0xA / 0); the 0x08A013F4 line at
 * b + 0x73; +56 b + 0x12 and +57 the row. */
SFA_FUNC(088E5DC8, name_labels_draw) {
    c->r[29] -= 0x60;
    *W(c->r[29] + 68) = c->r[21];
    c->r[21] = c->r[5];
    *W(c->r[29] + 48) = c->r[16];
    *W(c->r[29] + 52) = c->r[17];
    *W(c->r[29] + 56) = c->r[18];
    *W(c->r[29] + 60) = c->r[19];
    *W(c->r[29] + 64) = c->r[20];
    *W(c->r[29] + 72) = c->r[22];
    *W(c->r[29] + 76) = c->r[23];
    *W(c->r[29] + 80) = c->r[30];
    *W(c->r[29] + 84) = c->r[31];
    c->r[18] = ARG(0); c->r[31] = 0x088E5E00u; f_088DD22C(c);
    c->r[5] = *B(c->r[18] + 32);
    ARG(0) = c->r[21] + 0x70;
    *W(c->r[29] + 32) = 0x08A013E8u;
    c->r[6] = ARG(0) + 5;
    c->r[20] = ARG(0) - 16;
    *W(c->r[29] + 36) = c->r[6];
    ARG(0) += 3;
    c->r[6] = 0x08A013F4u;
    *W(c->r[29] + 40) = ARG(0);
    c->r[17] = 0x08A3F118u;
    c->r[30] = 0x08B03F50u;
    c->r[22] = 0x08A3F137u;
    c->r[19] = c->r[5] != 0 ? 0xD8 : 8;
    *W(c->r[29] + 44) = c->r[6];
    c->r[16] = c->r[19] + 0x34;
    c->r[23] = c->r[21] != 0 ? 0x10 : 0x13;
    c->r[31] = 0x088E5E70u; f_088DD124(c);
    ARG(0) = c->r[2] + c->r[30];
    c->r[6] = (uint32_t)S8(ARG(0)) + 1;
    c->r[5] = *W(c->r[29] + 32);
    ARG(0) = c->r[17]; c->r[31] = 0x088E5E88u; f_089F31AC(c);
    ARG(0) = c->r[17];
    c->r[5] = 1;
    c->r[6] = c->r[16];
    c->r[7] = c->r[20];
    c->r[8] = 4;
    label_draw(c, 0x088E5EA8u, 0x088E5EC4u);
    c->r[31] = 0x088E5ECCu; f_088DD124(c);
    c->r[7] = *W(c->r[29] + 36);
    ARG(0) = c->r[18];
    c->r[5] = c->r[2];
    c->r[6] = c->r[19];
    c->r[8] = c->r[23];
    c->r[9] = 0xA; c->r[31] = 0x088E5EE8u; f_088E4B5C(c);
    ARG(0) = *B(c->r[18] + 32);
    c->r[19] = *W(c->r[18] + 12);
    c->r[17] = *W(c->r[29] + 40);
    c->r[16] = ARG(0) != 0 ? 8 : 0xD8;
    ARG(0) = c->r[19] + c->r[30];
    c->r[6] = (uint32_t)S8(ARG(0)) + 1;
    c->r[5] = *W(c->r[29] + 32);
    ARG(0) = c->r[22]; c->r[31] = 0x088E5F18u; f_089F31AC(c);
    c->r[30] = c->r[16] + 0x34;
    ARG(0) = c->r[22];
    c->r[5] = 1;
    c->r[6] = c->r[30];
    c->r[7] = c->r[20];
    c->r[8] = 4;
    label_draw(c, 0x088E5F38u, 0x088E5F58u);
    c->r[30] = *W(c->r[18] + 12);
    c->r[7] = *W(c->r[29] + 36);
    ARG(0) = c->r[18];
    c->r[5] = c->r[30];
    c->r[6] = c->r[16];
    c->r[8] = c->r[23];
    c->r[9] = 0; c->r[31] = 0x088E5F78u; f_088E4B5C(c);
    ARG(0) = *W(c->r[29] + 44);
    c->r[5] = 2;
    c->r[6] = 0xB0;
    c->r[7] = c->r[17];
    c->r[8] = 9;
    label_draw(c, 0x088E5F98u, 0x088E5FB8u);
    ARG(0) = c->r[21] + 0x12;
    *B(c->r[18] + 56) = (uint8_t)ARG(0);
    *B(c->r[18] + 57) = (uint8_t)c->r[23];
    c->r[16] = *W(c->r[29] + 48);
    c->r[17] = *W(c->r[29] + 52);
    c->r[18] = *W(c->r[29] + 56);
    c->r[19] = *W(c->r[29] + 60);
    c->r[20] = *W(c->r[29] + 64);
    c->r[21] = *W(c->r[29] + 68);
    c->r[22] = *W(c->r[29] + 72);
    c->r[23] = *W(c->r[29] + 76);
    c->r[30] = *W(c->r[29] + 80);
    c->r[31] = *W(c->r[29] + 84);
    c->r[29] += 0x60;
}

/* (a): 0x0894C1E4; on the ground 0x08861848; else step +7 on and the hop pick (+824 on the
 * ground, 0x0894C268 with no 0x08877258 target, else 0x80/0x200/0x100 by the side and distance
 * of the 0x08821330 target) by its 0x380 kind turning +11, the 0x08A792D4 row by +194 and the
 * kind to +96/+104 (negated unless +11), +100, +108, +198 on, +824 cleared and 0x088616EC with
 * the +198 move. */
SFA_FUNC(0894BED0, hop_arc_pick) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); c->r[31] = 0x0894BEF0u; f_0894C1E4(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) >= 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0894BF04u; f_08861848(c);
        goto out;
    }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[18] = 0x08A792D4u;
    int ground = c->r[5] == 0, target = 0;
    if (!ground) {
        c->r[5] = 0x08A78EF0u;
        ARG(0) = c->r[16]; c->r[31] = 0x0894BF68u; f_08877258(c);
        target = c->r[2] != 0;
    }
    if (!target) {
        if (ground) {
            ARG(0) = (uint32_t)S8(c->r[16] + 194);
            c->r[17] = *W(c->r[16] + 824);
        } else {
            ARG(0) = c->r[16]; c->r[31] = 0x0894BF78u; f_0894C268(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 194);
        }
        c->r[7] = (uint32_t)S8(c->r[16] + 198);
        c->r[5] = (ARG(0) + ARG(0) + ARG(0)) << 2;
        ARG(0) = c->r[5] + c->r[7] + 0x8;
        c->r[6] = (uint32_t)(int32_t)(int16_t)ARG(0);
        c->r[17] = ground ? c->r[17] & 0xFFFF : c->r[2];
        c->r[7] += 1;
        c->r[8] = c->r[17] & 0x380;
    } else {
        ARG(0) = (uint32_t)S16(c->r[17] + 18);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        c->r[6] = (uint32_t)S16(c->r[16] + 18);
        c->r[7] = c->r[5] + c->r[5];
        c->r[5] += c->r[7];
        c->r[7] = (uint32_t)S8(c->r[16] + 198);
        ARG(0) -= c->r[6];
        c->r[5] <<= 2;
        c->r[6] = c->r[5] + c->r[7] + 0x8;
        ARG(0) = (uint32_t)((int32_t)(ARG(0) << 16) >> 16);
        c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
        c->r[17] = (int32_t)ARG(0) >= 0 ? 0x200 : 0x80;
        c->r[7] += 1;
        ARG(0) = (int32_t)((ARG(0) + 0x10) & 0xFFFF) < 33;
        if (ARG(0) != 0) c->r[17] = 0x100;
        c->r[8] = c->r[17] & 0x380;
    }
    ARG(0) = 1;
    if (c->r[8] != 0) {
        c->r[8] = c->r[17] & 0x100;
        int mid = c->r[8] != 0;
        c->r[8] = ARG(0) << 2;
        if (!mid) {
            ARG(0) = 0;
            c->r[8] = c->r[17] & 0x80;
            int back = c->r[8] != 0;
            *B(c->r[16] + 11) = 0;
            if (!back) {
                c->r[8] = 1;
                *B(c->r[16] + 11) = 1;
            }
            c->r[8] = ARG(0) << 2;
        }
    } else {
        c->r[8] = ARG(0) << 2;
    }
    c->r[5] = (uint32_t)(int32_t)(int16_t)(c->r[5] + c->r[8]);
    *W(c->r[16] + 824) = 0;
    c->r[5] <<= 2;
    c->r[9] = *B(c->r[16] + 11);
    c->r[5] += c->r[18];
    c->r[8] = *W(c->r[5]);
    if (c->r[9] == 0) {
        c->r[8] = 0 - c->r[8];
        *W(c->r[16] + 96) = c->r[8];
        c->r[8] = 0 - *W(c->r[5] + 4);
        *W(c->r[16] + 104) = c->r[8];
    } else {
        *W(c->r[16] + 96) = c->r[8];
        c->r[8] = *W(c->r[5] + 4);
        *W(c->r[16] + 104) = c->r[8];
    }
    c->r[8] = *W(c->r[5] + 8);
    c->r[9] = ARG(0);
    *W(c->r[16] + 100) = c->r[8];
    ARG(0) = *W(c->r[5] + 12);
    c->r[5] = c->r[6] << 2;
    *W(c->r[16] + 108) = ARG(0);
    *B(c->r[16] + 198) = (uint8_t)c->r[7];
    ARG(0) = c->r[5] + c->r[18];
    c->r[5] = *W(ARG(0));
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + c->r[9]) & 0xFFFF; c->r[31] = 0x0894C0B8u; f_088616EC(c);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}
