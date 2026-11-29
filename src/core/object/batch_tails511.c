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
void f_0880A39C(Cpu *c); void f_0880AEA8(Cpu *c); void f_08821424(Cpu *c); void f_0882196C(Cpu *c);
void f_088219B0(Cpu *c); void f_08821F9C(Cpu *c); void f_08822D2C(Cpu *c); void f_08822EAC(Cpu *c);
void f_08837098(Cpu *c); void f_0883CE48(Cpu *c); void f_0883CEC4(Cpu *c); void f_088616EC(Cpu *c);
void f_08861848(Cpu *c); void f_08864740(Cpu *c); void f_0886CA2C(Cpu *c); void f_0886E3CC(Cpu *c);
void f_0887684C(Cpu *c); void f_08876998(Cpu *c); void f_0887C408(Cpu *c); void f_0887C4CC(Cpu *c);
void f_0887DF88(Cpu *c); void f_088BF854(Cpu *c); void f_088BF908(Cpu *c); void f_088D2E04(Cpu *c);
void f_088D3A30(Cpu *c); void f_088D3A64(Cpu *c); void f_088D3EC0(Cpu *c); void f_088EA99C(Cpu *c);
void f_08913C50(Cpu *c); void f_08913C8C(Cpu *c); void f_08928EEC(Cpu *c); void f_0892CB00(Cpu *c);
void f_089529CC(Cpu *c); void f_08956270(Cpu *c); void f_089826D0(Cpu *c); void f_0898270C(Cpu *c);
void f_0899A068(Cpu *c); void f_0899A324(Cpu *c); void f_089AB8F4(Cpu *c); void f_089B47B4(Cpu *c);

/* (code): the 0x0951CE28 score panel set up: for 0 the side's (by 0x08E75945 bit 0) score entry
 * (+29 0), for bit 7 the 0x09519588 entry by the low bits (852 each, +29 1), else the side's entry
 * (+29 2); timers cleared, +16 the entry, +24/+25 from it and 0x08E7598C, 0x0883CEC4,
 * 0x0883CE48, +30/+31 from it, 0x08821F9C and 0x0880AEA8 (0, 0x092D9E74 word, 0, 0, 0x12). */
SFA_FUNC(0883C730, score_panel_setup) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 36) = c->r[17];
    c->r[17] = 0x0951CE28u;
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 40) = c->r[31];
    c->r[5] = 0x08E75910u;
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[5] + 53) & 1;
        ARG(0) = ARG(0) != 0 ? 0x092E3EA0u : 0x092E4338u;
        c->r[16] = *W(ARG(0) + 784);
        *B(c->r[17] + 29) = 0;
    } else {
        c->r[6] = ARG(0) & 0x80;
        ARG(0) &= 0x7F;
        if (c->r[6] != 0) {
            c->r[6] = 0x354;
            int64_t m = (int64_t)(int32_t)ARG(0) * (int32_t)c->r[6];
            c->lo = (uint32_t)m;
            c->hi = (uint32_t)(m >> 32);
            ARG(0) = 1;
            *B(c->r[17] + 29) = (uint8_t)ARG(0);
            c->r[16] = 0x09519588u;
            ARG(0) = c->lo;
            c->r[16] = ARG(0) + c->r[16];
        } else {
            ARG(0) = (uint32_t)S8(c->r[5] + 53) & 1;
            ARG(0) = ARG(0) != 0 ? 0x092E3EA0u : 0x092E4338u;
            c->r[16] = *W(ARG(0) + 784);
            ARG(0) = 2;
            *B(c->r[17] + 29) = (uint8_t)ARG(0);
        }
    }
    *H(c->r[17] + 14) = 0;
    *H(c->r[17] + 12) = 0;
    *H(c->r[17] + 10) = 0;
    *H(c->r[17] + 8) = 0;
    *H(c->r[17] + 6) = 0;
    *H(c->r[17] + 4) = 0;
    *H(c->r[17] + 2) = 0;
    *H(c->r[17]) = 0;
    *W(c->r[17] + 16) = c->r[16];
    ARG(0) = (uint32_t)S8(c->r[16] + 2) + 1;
    *B(c->r[17] + 24) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[5] + 124);
    *B(c->r[17] + 26) = 0;
    *B(c->r[17] + 25) = (uint8_t)ARG(0);
    *B(c->r[17] + 27) = 0;
    ARG(0) = c->r[16];
    c->r[5] = c->r[17]; c->r[31] = 0x0883C830u; f_0883CEC4(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0883C838u; f_0883CE48(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 58);
    *B(c->r[17] + 30) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 59);
    *B(c->r[17] + 31) = (uint8_t)ARG(0); c->r[31] = 0x0883C84Cu; f_08821F9C(c);
    ARG(0) = 0x092D9E00u;
    c->r[5] = *W(ARG(0) + 116);
    ARG(0) = 0;
    c->r[6] = 0;
    c->r[7] = 0;
    c->r[8] = 0x12; c->r[31] = 0x0883C86Cu; f_0880AEA8(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* The 088BF2B0/088BF450 option page: 0x08E75916 set to `page`; on cancel 0x0887C4CC (0x2F),
 * 0x0880A39C, +7/+4 cleared and 0x088BF854; the first time (+4) 0x088BF908 and the 23 0x08822EAC
 * (kind, 22..0) rows. */
static void option_page_rows(Cpu *c, uint32_t base, uint32_t page, uint32_t kind) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = 0x08E75910u;
    c->r[5] = 0x08E75BA0u;
    c->r[6] = *W(c->r[5] + 12);
    ARG(0) = page;
    c->r[16] += 2;
    c->r[5] = *W(c->r[5] + 56);
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = (c->r[6] | c->r[5]) & 0x100;
    *W(c->r[29] + 20) = c->r[31];
    {
        int cancel = ARG(0) != 0;
        ARG(0) = 0;
        if (cancel) {
            c->r[5] = 0x2F; c->r[6] = 0xC0; c->r[31] = base + 0x4C; f_0887C4CC(c);
            c->r[31] = base + 0x54; f_0880A39C(c);
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 2) = 0; c->r[31] = base + 0x60; f_088BF854(c);
            goto done;
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 2);
    {
        int open = ARG(0) != 0;
        ARG(0) += 1;
        if (open) goto done;
    }
    *B(c->r[16] + 2) = (uint8_t)ARG(0); c->r[31] = base + 0x7C; f_088BF908(c);
    for (uint32_t i = 0; i <= 0x16; i++) {
        ARG(0) = kind;
        c->r[5] = 0x16 - i; c->r[31] = base + 0x88 + 12 * i; f_08822EAC(c);
    }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(088BF2B0, option_page_1) { option_page_rows(c, 0x088BF2B0u, 1, 0x94); }
SFA_FUNC(088BF450, option_page_2) { option_page_rows(c, 0x088BF450u, 2, 0x95); }

/* (panel): without the 0x0950FF4A flag 0x088EA99C; else after the +129 delay (only while the flag
 * is 2) the +42/+48 colour pulse by 2 between 0x40 and 0xA0 (direction +131) copied to +43..+45
 * and +49..+51, and with the flag not 3 +93 set and +10 from the 0x08A3F438 table by
 * 0x0950FF48. */
SFA_FUNC(088EA834, panel_pulse_step) {
    c->r[29] -= 0x20;
    c->r[5] = 0x0950FF40u;
    c->r[6] = *B(c->r[5] + 10);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == 0) { c->r[31] = 0x088EA858u; f_088EA99C(c); goto done; }
    c->r[7] = *B(ARG(0) + 129);
    if (c->r[7] == 0) {
        c->r[5] = 2;
        int other = c->r[6] != c->r[5];
        c->r[5] = c->r[7] + 1;
        if (!other) *B(ARG(0) + 129) = (uint8_t)c->r[5];
        goto done;
    }
    c->r[6] = *B(ARG(0) + 131);
    {
        int up = c->r[6] != 0;
        c->r[7] = *B(ARG(0) + 48);
        if (!up) {
            c->r[7] -= 2;
            c->r[8] = (int32_t)c->r[7] < 64;
            c->r[6] ^= 1;
            if (c->r[8] != 0) {
                c->r[7] = 0x40;
                *B(ARG(0) + 131) = (uint8_t)c->r[6];
                *B(ARG(0) + 42) = (uint8_t)c->r[7];
                *B(ARG(0) + 48) = (uint8_t)c->r[7];
            } else {
                c->r[6] = *B(ARG(0) + 42);
                *B(ARG(0) + 48) = (uint8_t)c->r[7];
                c->r[6] -= 2;
                *B(ARG(0) + 42) = (uint8_t)c->r[6];
            }
        } else {
            c->r[7] += 2;
            c->r[8] = (int32_t)c->r[7] < 161;
            c->r[6] ^= 1;
            if (c->r[8] == 0) {
                c->r[7] = 0xA0;
                *B(ARG(0) + 131) = (uint8_t)c->r[6];
                *B(ARG(0) + 42) = (uint8_t)c->r[7];
                *B(ARG(0) + 48) = (uint8_t)c->r[7];
            } else {
                c->r[6] = *B(ARG(0) + 42);
                *B(ARG(0) + 48) = (uint8_t)c->r[7];
                c->r[6] += 2;
                *B(ARG(0) + 42) = (uint8_t)c->r[6];
            }
        }
    }
    c->r[7] = *B(ARG(0) + 48);
    c->r[6] = *B(ARG(0) + 42);
    *B(ARG(0) + 45) = (uint8_t)c->r[6];
    *B(ARG(0) + 44) = (uint8_t)c->r[6];
    *B(ARG(0) + 43) = (uint8_t)c->r[6];
    *B(ARG(0) + 51) = (uint8_t)c->r[7];
    *B(ARG(0) + 50) = (uint8_t)c->r[7];
    *B(ARG(0) + 49) = (uint8_t)c->r[7];
    c->r[6] = *B(c->r[5] + 10);
    c->r[7] = 3;
    {
        int three = c->r[6] == c->r[7];
        c->r[6] = 1;
        if (three) { *B(ARG(0) + 93) = 0; goto done; }
    }
    *B(ARG(0) + 93) = (uint8_t)c->r[6];
    c->r[5] = *B(c->r[5] + 8);
    c->r[6] = 0x08A3F438u;
    c->r[5] = c->r[5] + c->r[5] + c->r[6];
    c->r[5] = (uint32_t)S16(c->r[5]);
    *H(ARG(0) + 10) = (uint16_t)c->r[5];
done:
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): the step (+4) on, facing against its parent's (+88), 40 below its floor, +80/+81 set,
 * 0x08913C8C, 0x0882196C (the 0x08A5869C word, or 0x08A586A0 for kind 0x13) and 0x08913C50;
 * unless kind 0x13 an 0x08822EAC (0x15, 0x13) partner (kind 0x15, +9 2, +78 -1, linked both ways,
 * x 16 on and the parent's look). */
SFA_FUNC(08913A6C, child_with_partner) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    ARG(0) = *B(c->r[16] + 4) + 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[16] + 11);
    c->r[5] = *B(c->r[17] + 11);
    ARG(0) ^= c->r[5];
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[17] + 132) - 0x28;
    c->r[5] = 1;
    *H(c->r[16] + 132) = (uint16_t)ARG(0);
    *B(c->r[16] + 80) = (uint8_t)c->r[5];
    *B(c->r[16] + 81) = (uint8_t)c->r[5];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08913AC4u; f_08913C8C(c);
    c->r[5] = *B(c->r[16] + 3);
    c->r[18] = 0x13;
    ARG(0) = 0x08A58688u;
    if (c->r[5] != c->r[18]) { c->r[5] = *W(ARG(0) + 20); ARG(0) = c->r[16]; c->r[31] = 0x08913AE4u; f_0882196C(c); }
    else { c->r[5] = *W(ARG(0) + 24); ARG(0) = c->r[16]; c->r[31] = 0x08913AF8u; f_0882196C(c); }
    ARG(0) = c->r[16]; c->r[31] = 0x08913B00u; f_08913C50(c);
    ARG(0) = *B(c->r[16] + 3);
    {
        int self = ARG(0) == c->r[18];
        ARG(0) = 0x15;
        if (self) goto done;
    }
    c->r[5] = 0x13; c->r[31] = 0x08913B14u; f_08822EAC(c);
    ARG(0) = c->r[2];
    c->r[5] = 1;
    if (ARG(0) == 0) goto done;
    *B(ARG(0)) = (uint8_t)c->r[5];
    c->r[6] = 0x15;
    *B(ARG(0) + 1) = 0;
    c->r[7] = 2;
    *B(ARG(0) + 2) = (uint8_t)c->r[6];
    *B(ARG(0) + 9) = (uint8_t)c->r[7];
    c->r[6] = *B(c->r[16] + 10);
    c->r[7] = 0xFFFFFFFFu;
    *B(ARG(0) + 10) = (uint8_t)c->r[6];
    *B(ARG(0) + 78) = (uint8_t)c->r[7];
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
    c->r[5] = *W(c->r[16] + 88);
    *W(ARG(0) + 92) = c->r[16];
    *W(ARG(0) + 88) = c->r[5];
    c->r[5] = (uint32_t)S8(c->r[17] + 337);
    *H(ARG(0) + 86) = (uint16_t)c->r[5];
    c->r[5] = *W(c->r[17] + 164);
    *W(ARG(0) + 164) = c->r[5];
    c->r[5] = *W(c->r[16] + 16) + 0x10;
    *W(ARG(0) + 16) = c->r[5];
    c->r[5] = *W(c->r[16] + 20);
    *W(ARG(0) + 20) = c->r[5];
    c->r[5] = *B(c->r[17] + 14);
    *B(ARG(0) + 14) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[17] + 38);
    *H(ARG(0) + 38) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S8(c->r[17] + 12);
    *B(ARG(0) + 12) = (uint8_t)c->r[5];
    c->r[5] = *B(c->r[17] + 13);
    *B(ARG(0) + 13) = (uint8_t)c->r[5];
    c->r[5] = *H(c->r[17] + 24);
    *H(ARG(0) + 24) = (uint16_t)c->r[5];
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (obj): step 0 turned round, 0x0882196C (0x08A67A10 word), 0x08821424 and 0x08928EEC; step 1 once
 * its parent's (+88) +77 is negative step 2 with y 0 .. -0x1800, then 0x08821424 and 0x08928EEC;
 * step 2 moved on y, and on the parent's +296 second byte step 3 with a launch (x 8 by facing, y
 * 10 .. -0x3800), then 0x08821424; later moved until 256 above its floor (then +4 on), 0x088219B0
 * and 0x08821424. */
SFA_FUNC(08928D8C, launch_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = *W(c->r[16] + 88);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 11);
        c->r[5] = 1;
        *B(c->r[16] + 5) = (uint8_t)c->r[5];
        ARG(0) ^= 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        ARG(0) = 0x08A679B8u;
        c->r[5] = *W(ARG(0) + 88);
        ARG(0) = c->r[16]; c->r[31] = 0x08928DD0u; f_0882196C(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08928DD8u; f_08821424(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08928DE0u; f_08928EEC(c);
        goto done;
    }
    c->r[6] = 1;
    c->r[7] = ARG(0);
    if (ARG(0) == c->r[6]) {
        ARG(0) = (uint32_t)S8(c->r[5] + 77);
        int pos = (int32_t)ARG(0) >= 0;
        ARG(0) = 2;
        if (!pos) {
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            ARG(0) = 0xFFFFE800u;
            *W(c->r[16] + 100) = 0;
            *W(c->r[16] + 108) = ARG(0);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x08928E18u; f_08821424(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08928E20u; f_08928EEC(c);
        goto done;
    }
    c->r[6] = *W(c->r[16] + 100);
    ARG(0) = *W(c->r[16] + 108);
    c->r[9] = *W(c->r[16] + 20);
    ARG(0) = c->r[6] + ARG(0);
    c->r[8] = 2;
    {
        int later = c->r[7] != c->r[8];
        c->r[6] = c->r[9] + c->r[6];
        if (!later) {
            *W(c->r[16] + 20) = c->r[6];
            *W(c->r[16] + 100) = ARG(0);
            ARG(0) = *W(c->r[5] + 296);
            ARG(0) = *B(ARG(0) + 1);
            int go = ARG(0) != 0;
            ARG(0) = 3;
            if (go) {
                *B(c->r[16] + 5) = (uint8_t)ARG(0);
                c->r[5] = *B(c->r[16] + 11);
                ARG(0) = c->r[5] == 0 ? 0x80000 : 0xFFF80000u;
                *W(c->r[16] + 96) = ARG(0);
                *W(c->r[16] + 104) = 0;
                ARG(0) = 0xA0000;
                c->r[5] = 0xFFFFC800u;
                *W(c->r[16] + 100) = ARG(0);
                *W(c->r[16] + 108) = c->r[5];
            }
            ARG(0) = c->r[16]; c->r[31] = 0x08928E90u; f_08821424(c);
            goto done;
        }
    }
    c->r[5] = *W(c->r[16] + 16);
    c->r[7] = *W(c->r[16] + 96);
    *W(c->r[16] + 20) = c->r[6];
    c->r[5] += c->r[7];
    *W(c->r[16] + 16) = c->r[5];
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    *W(c->r[16] + 100) = ARG(0);
    ARG(0) = (int32_t)c->r[5] < 256;
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 4) + 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08928ED4u; f_088219B0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08928EDCu; f_08821424(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with +75 negative and the round neither paused nor held the state (+7) on, facing
 * from +697, grounded, +82's low byte from the 0x08A6BB38 table by its high byte, 0x0887C408 (+2,
 * the 0x08A6AAC8 entry by the 0x08A6BB3E table), the high byte on, move 0x1E and 0x0886E3CC (6, low
 * - 16); held 0x08864740; with +75 not negative 0x0892CB00. */
SFA_FUNC(0892C75C, combo_step_table) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x0892C8A0u; f_0892CB00(c); goto done; }
    ARG(0) = 0x092E1228u;
    c->r[5] = (uint32_t)S8(ARG(0) + 13);
    ARG(0) = (uint32_t)S8(ARG(0) + 14);
    c->r[6] = 0x08E70000u;
    ARG(0) = (uint32_t)((int32_t)((c->r[5] | ARG(0)) << 24) >> 24);
    c->r[5] = c->r[6] + 0x5910;
    c->r[5] = (uint32_t)S8(c->r[5] + 38);
    ARG(0) = (uint32_t)((int32_t)((ARG(0) | c->r[5]) << 24) >> 24);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0892C7B8u; f_08864740(c); goto done; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S16(c->r[16] + 82);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 696) = 0;
    *B(c->r[16] + 73) = 0;
    c->r[6] = (uint32_t)((int32_t)c->r[5] >> 8);
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)(c->r[6] << 24) >> 24);
    c->r[6] = ARG(0) + 0x08A6BB38u;
    c->r[6] = (uint32_t)S8(c->r[6]);
    c->r[5] &= 0xFF00;
    c->r[5] |= c->r[6];
    *H(c->r[16] + 82) = (uint16_t)c->r[5];
    c->r[5] = 0x08A6BB3Eu;
    ARG(0) += c->r[5];
    ARG(0) = (uint32_t)S8(ARG(0));
    c->r[6] = 0x08A6AAC8u;
    ARG(0) += ARG(0);
    c->r[5] = *B(c->r[16] + 2);
    ARG(0) += c->r[6];
    c->r[6] = *H(ARG(0));
    ARG(0) = c->r[16]; c->r[31] = 0x0892C83Cu; f_0887C408(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    c->r[5] = (uint32_t)((int32_t)ARG(0) >> 8);
    c->r[5] = (uint32_t)((int32_t)(c->r[5] << 16) >> 16) + 1;
    c->r[5] = (uint32_t)((int32_t)(c->r[5] << 16) >> 16) << 8;
    ARG(0) &= 0xFF;
    ARG(0) = c->r[5] | ARG(0);
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0x1E; c->r[31] = 0x0892C874u; f_088616EC(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 82);
    ARG(0) = c->r[16];
    c->r[5] &= 0xFF;
    c->r[6] = (c->r[5] - 0x10) & 0xFFFF;
    c->r[5] = 6; c->r[31] = 0x0892C890u; f_0886E3CC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): the step (+4) on; kind 2 copies its parent's (+88) look (+86, +164, +7 from +338, +12..+14,
 * +24; +9 2, +13 down 2) and 0x089529CC; else grounded and live, kind 0 0x0887DF88 (0xF) with +86 5
 * and 128 ahead, other kinds +86/+164 from the parent and 0x0882196C (0x08A79630 word); x 1 (mirrored
 * when facing 0) and +112 its x. */
SFA_FUNC(089527C8, child_kind_setup) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    c->r[6] = *W(c->r[16] + 88);
    ARG(0) += 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    c->r[5] = *B(c->r[16] + 3);
    ARG(0) = c->r[6];
    c->r[6] = 2;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    {
        int two = c->r[5] == c->r[6];
        c->r[6] = 1;
        if (two) {
            c->r[5] = *H(ARG(0) + 86);
            c->r[6] = 2;
            *H(c->r[16] + 86) = (uint16_t)c->r[5];
            c->r[5] = *W(ARG(0) + 164);
            *W(c->r[16] + 164) = c->r[5];
            c->r[5] = (uint32_t)S8(ARG(0) + 338);
            *B(c->r[16] + 9) = (uint8_t)c->r[6];
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = (uint32_t)S8(ARG(0) + 12);
            *B(c->r[16] + 12) = (uint8_t)c->r[5];
            c->r[5] = *B(ARG(0) + 13);
            *B(c->r[16] + 13) = (uint8_t)c->r[5];
            c->r[5] = *B(ARG(0) + 14);
            *B(c->r[16] + 15) = 0;
            *B(c->r[16] + 14) = (uint8_t)c->r[5];
            ARG(0) = *H(ARG(0) + 24);
            c->r[5] = *B(c->r[16] + 13);
            *H(c->r[16] + 24) = (uint16_t)ARG(0);
            *H(c->r[16] + 38) = 0;
            *H(c->r[16] + 82) = 0;
            ARG(0) = c->r[5] - 2;
            *B(c->r[16] + 13) = (uint8_t)ARG(0);
            *B(c->r[16] + 78) = 0;
            ARG(0) = c->r[16]; c->r[31] = 0x089528FCu; f_089529CC(c);
            goto done;
        }
    }
    *B(c->r[16] + 73) = 0;
    *B(c->r[16] + 72) = (uint8_t)c->r[6];
    if (c->r[5] == 0) {
        ARG(0) = 5;
        *W(c->r[16] + 148) = 0;
        *H(c->r[16] + 86) = (uint16_t)ARG(0);
        c->r[17] = 0x80;
        ARG(0) = c->r[16];
        c->r[5] = 0xF; c->r[31] = 0x08952828u; f_0887DF88(c);
    } else {
        c->r[5] = *H(ARG(0) + 86);
        c->r[17] = 0;
        *H(c->r[16] + 86) = (uint16_t)c->r[5];
        ARG(0) = *W(ARG(0) + 164);
        *W(c->r[16] + 164) = ARG(0);
        c->r[5] = *W(0x08A80000u - 27088);
        ARG(0) = c->r[16]; c->r[31] = 0x08952858u; f_0882196C(c);
    }
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    c->r[6] = 0x10000;
    *W(c->r[16] + 96) = c->r[6];
    if (c->r[5] == 0) {
        c->r[5] = 0 - c->r[17];
        c->r[6] = *W(c->r[16] + 96);
        c->r[17] = (uint32_t)((int32_t)(c->r[5] << 16) >> 16);
        c->r[5] = 0 - c->r[6];
        *W(c->r[16] + 96) = c->r[5];
    }
    ARG(0) += c->r[17];
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    *H(c->r[16] + 112) = (uint16_t)ARG(0);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): state 0 at its floor, 0x092E124B and +822 10, 0x0886CA2C (7), 0x08837098, facing from
 * +697 and move 0x25; 1 once +75 is negative +826 +194 + 1, +235 set and move 0x26, else 0x08861848;
 * 2 the +826 count of hits (+77) then move 0x24, sliding 8 by facing meanwhile; 3 0x08956270. */
SFA_FUNC(08956068, slide_hits_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1;
    if (ARG(0) == 0) {
        ARG(0) += 1;
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        c->r[5] = 0x092E1228u;
        ARG(0) = 0xA;
        c->r[6] = c->r[16] + 0x334;
        *B(c->r[5] + 35) = (uint8_t)ARG(0);
        *B(c->r[6] + 2) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 7; c->r[31] = 0x089560B8u; f_0886CA2C(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089560C0u; f_08837098(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        ARG(0) = c->r[16];
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        c->r[5] = 0x25; c->r[31] = 0x089560D4u; f_088616EC(c);
        goto done;
    }
    if (ARG(0) == c->r[5]) {
        c->r[6] = (uint32_t)S8(c->r[16] + 75);
        int neg = (int32_t)c->r[6] < 0;
        ARG(0) += 1;
        if (!neg) { ARG(0) = c->r[16]; c->r[31] = 0x089560F8u; f_08861848(c); goto done; }
        c->r[6] = (uint32_t)S8(c->r[16] + 194);
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[6] + 1;
        c->r[6] = c->r[16] + 0x334;
        *B(c->r[6] + 6) = (uint8_t)ARG(0);
        *B(c->r[16] + 235) = (uint8_t)c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = 0x26; c->r[31] = 0x08956124u; f_088616EC(c);
        goto done;
    }
    c->r[5] = 2;
    {
        int other = ARG(0) != c->r[5];
        c->r[5] = 3;
        if (other) {
            if (ARG(0) == c->r[5]) { ARG(0) = c->r[16]; c->r[31] = 0x089561CCu; f_08956270(c); }
            goto done;
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        *B(c->r[16] + 77) = 0;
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
            c->r[5] = 0x24; c->r[31] = 0x08956194u; f_088616EC(c);
            goto done;
        }
    }
    c->r[6] = *B(c->r[16] + 11);
    c->r[5] = *W(c->r[16] + 16);
    ARG(0) = 0x80000;
    ARG(0) = c->r[6] != 0 ? c->r[5] + ARG(0) : c->r[5] - ARG(0);
    *W(c->r[16] + 16) = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x089561B4u; f_08861848(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): as 0x08913A6C with 0x0898270C/0x089826D0 and the 0x08A911C0 words; its partner (kind
 * 0x72) takes this object's +86/+164 and look instead of the parent's. */
SFA_FUNC(089824F4, child_with_partner_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    ARG(0) = *B(c->r[16] + 4) + 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[16] + 11);
    c->r[5] = *B(c->r[17] + 11);
    ARG(0) ^= c->r[5];
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[17] + 132) - 0x28;
    c->r[5] = 1;
    *H(c->r[16] + 132) = (uint16_t)ARG(0);
    *B(c->r[16] + 80) = (uint8_t)c->r[5];
    *B(c->r[16] + 81) = (uint8_t)c->r[5];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0898254Cu; f_0898270C(c);
    c->r[5] = *B(c->r[16] + 3);
    c->r[18] = 0x13;
    ARG(0) = 0x08A911ACu;
    if (c->r[5] != c->r[18]) { c->r[5] = *W(ARG(0) + 20); ARG(0) = c->r[16]; c->r[31] = 0x0898256Cu; f_0882196C(c); }
    else { c->r[5] = *W(ARG(0) + 24); ARG(0) = c->r[16]; c->r[31] = 0x08982580u; f_0882196C(c); }
    ARG(0) = c->r[16]; c->r[31] = 0x08982588u; f_089826D0(c);
    ARG(0) = *B(c->r[16] + 3);
    {
        int self = ARG(0) == c->r[18];
        ARG(0) = 0x72;
        if (self) goto done;
    }
    c->r[5] = 0x13; c->r[31] = 0x0898259Cu; f_08822EAC(c);
    ARG(0) = c->r[2];
    c->r[5] = 1;
    if (ARG(0) == 0) goto done;
    *B(ARG(0)) = (uint8_t)c->r[5];
    c->r[6] = 0x72;
    *B(ARG(0) + 1) = 0;
    c->r[7] = 2;
    *B(ARG(0) + 2) = (uint8_t)c->r[6];
    *B(ARG(0) + 9) = (uint8_t)c->r[7];
    c->r[6] = *B(c->r[16] + 10);
    c->r[7] = 0xFFFFFFFFu;
    *B(ARG(0) + 10) = (uint8_t)c->r[6];
    *B(ARG(0) + 78) = (uint8_t)c->r[7];
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
    c->r[5] = *W(c->r[16] + 88);
    *W(ARG(0) + 92) = c->r[16];
    *W(ARG(0) + 88) = c->r[5];
    c->r[5] = *H(c->r[16] + 86);
    *H(ARG(0) + 86) = (uint16_t)c->r[5];
    c->r[5] = *W(c->r[16] + 164);
    *W(ARG(0) + 164) = c->r[5];
    c->r[5] = *W(c->r[16] + 16) + 0x10;
    *W(ARG(0) + 16) = c->r[5];
    c->r[5] = *W(c->r[16] + 20);
    *W(ARG(0) + 20) = c->r[5];
    c->r[5] = *B(c->r[17] + 14);
    *B(ARG(0) + 14) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[17] + 38);
    *H(ARG(0) + 38) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S8(c->r[16] + 12);
    *B(ARG(0) + 12) = (uint8_t)c->r[5];
    c->r[5] = *B(c->r[16] + 13);
    *B(ARG(0) + 13) = (uint8_t)c->r[5];
    c->r[5] = *H(c->r[16] + 24);
    *H(ARG(0) + 24) = (uint16_t)c->r[5];
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (obj): the step (+4) on, +9 cleared, +344 -1, +24 and the floor from its parent (+88), the
 * 0x08A97098 tables into +352/+356/+128/+200, +86/+164 from the parent, 0x08876998, 0x0899A324,
 * x 9 by the parent's facing (89 ahead), 0x0887684C (0); with 0x095176F3 at least 2 two 0x08822EAC
 * (0x44, 9) trailing copies (+82 12 and 24); then 0x0899A068. */
SFA_FUNC(08999F18, child_trail_setup) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    ARG(0) += 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = 0xFFFFFFFFu;
    *B(c->r[16] + 9) = 0;
    *B(c->r[16] + 344) = (uint8_t)ARG(0);
    ARG(0) = *H(c->r[17] + 24);
    *H(c->r[16] + 24) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[17] + 132);
    c->r[5] = 0x08A97098u;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *W(c->r[16] + 352) = c->r[5];
    ARG(0) = 0x08A9709Cu;
    *W(c->r[16] + 356) = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[17] + 337);
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    ARG(0) = *W(c->r[17] + 164);
    c->r[5] = 0x08A90000u;
    *W(c->r[16] + 164) = ARG(0);
    *W(c->r[16] + 128) = 0x08A97140u;
    ARG(0) = 0x08A97106u;
    *W(c->r[16] + 200) = ARG(0);
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08999FACu; f_08876998(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08999FB4u; f_0899A324(c);
    *B(c->r[16] + 73) = 0;
    c->r[5] = *B(c->r[17] + 11);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    if (c->r[5] == 0) { c->r[5] = 0xFFF70000u; ARG(0) -= 0x59; }
    else { c->r[5] = 0x90000; ARG(0) += 0x59; }
    *W(c->r[16] + 96) = c->r[5];
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0; c->r[31] = 0x08999FF4u; f_0887684C(c);
    ARG(0) = (uint32_t)S8(0x09510000u + 30451);
    ARG(0) = (int32_t)ARG(0) < 2;
    c->r[18] = 1;
    if (ARG(0) == 0) {
        c->r[17] = 0xC;
        do {
            ARG(0) = 0x44;
            c->r[5] = 9; c->r[31] = 0x0899A018u; f_08822EAC(c);
            *W(c->r[2] + 88) = c->r[16];
            ARG(0) = *W(c->r[16] + 96);
            c->r[18] += 1;
            *W(c->r[2] + 96) = ARG(0);
            ARG(0) = (uint32_t)S16(c->r[16] + 18);
            *H(c->r[2] + 18) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)S16(c->r[16] + 22);
            *H(c->r[2] + 82) = (uint16_t)c->r[17];
            *H(c->r[2] + 22) = (uint16_t)ARG(0);
            ARG(0) = (int32_t)c->r[18] < 3;
            c->r[17] += 0xC;
        } while (ARG(0) != 0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0899A050u; f_0899A068(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (obj): 0x08861848; on +77 state 3, +82 6 and an 0x08822D2C (0x25, 2) child set up by 0x089AB8F4
 * (+346 + 6, +255 1, +112 +194, +260 from the 0x08AA2BC8 table, +311 2, +312 8); with +251 set and
 * +286 not below +662 a second one with +280 from +662. */
SFA_FUNC(089AD038, strike_spawn_c) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[20];
    *W(c->r[29] + 36) = c->r[21];
    *W(c->r[29] + 40) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x089AD060u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    {
        int clear = ARG(0) == 0;
        ARG(0) = 3;
        if (clear) goto done;
    }
    c->r[5] = 6;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *H(c->r[16] + 82) = (uint16_t)c->r[5];
    ARG(0) = c->r[16];
    c->r[5] = 0x25; c->r[6] = 2; c->r[31] = 0x089AD088u; f_08822D2C(c);
    c->r[21] = c->r[2];
    ARG(0) = c->r[16];
    if (c->r[21] == 0) goto done;
    c->r[5] = c->r[21]; c->r[31] = 0x089AD09Cu; f_089AB8F4(c);
    ARG(0) = (uint32_t)S8(c->r[21] + 346);
    c->r[20] = 1;
    ARG(0) += 6;
    *B(c->r[21] + 346) = (uint8_t)ARG(0);
    *B(c->r[21] + 255) = (uint8_t)c->r[20];
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    *H(c->r[21] + 112) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[19] = 0x08AA2BC8u;
    ARG(0) += c->r[19];
    ARG(0) = (uint32_t)S8(ARG(0));
    c->r[18] = 2;
    *B(c->r[21] + 260) = (uint8_t)ARG(0);
    c->r[17] = 8;
    *B(c->r[21] + 311) = (uint8_t)c->r[18];
    *B(c->r[21] + 312) = (uint8_t)c->r[17];
    ARG(0) = (uint32_t)S8(c->r[16] + 251);
    if (ARG(0) == 0) goto done;
    ARG(0) = (uint32_t)S16(c->r[16] + 286);
    c->r[5] = (uint32_t)S16(c->r[16] + 662);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    {
        int below = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (below) goto done;
    }
    c->r[5] = 0x25; c->r[6] = 2; c->r[31] = 0x089AD114u; f_08822D2C(c);
    c->r[21] = c->r[2];
    ARG(0) = c->r[16];
    if (c->r[21] == 0) goto done;
    c->r[5] = c->r[21]; c->r[31] = 0x089AD128u; f_089AB8F4(c);
    ARG(0) = (uint32_t)S8(c->r[21] + 346);
    *B(c->r[21] + 255) = (uint8_t)c->r[20];
    ARG(0) += 6;
    *B(c->r[21] + 346) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    *H(c->r[21] + 112) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 662);
    *B(c->r[21] + 280) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 194) + c->r[19];
    ARG(0) = (uint32_t)S8(ARG(0));
    *B(c->r[21] + 311) = (uint8_t)c->r[18];
    *B(c->r[21] + 260) = (uint8_t)ARG(0);
    *B(c->r[21] + 312) = (uint8_t)c->r[17];
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[20] = *W(c->r[29] + 32);
    c->r[21] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* (obj): while its step (+3) differs from its owner's: past 3 hops (+828) the state (+7) on, hops
 * and +82 cleared, 0x088D2E04 (0x17) and 0x088D3A64 (10); else on 0x089B47B4 (0x08AA703A row by
 * hop) +82 from the row, +3 the owner's, 0x088D2E04 (0x17) and the 0x08AA7034 move; then the +82
 * wait and at its end 0x088D3A30 (the 0x08AA7028 pair by hop), 0x088D2E04 (0x16) and the next hop;
 * always 0x088D3EC0. */
SFA_FUNC(089B48CC, hop_rows_d3a30) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = *W(ARG(0) + 92);
    c->r[5] = *B(ARG(0) + 3);
    c->r[6] = *B(c->r[18] + 3);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 28) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != c->r[6]) {
        c->r[17] = *W(c->r[16] + 828);
        ARG(0) = (int32_t)c->r[17] < 3;
        int more = ARG(0) != 0;
        ARG(0) = c->r[17] << 1;
        if (!more) {
            ARG(0) = *B(c->r[16] + 7);
            *W(c->r[16] + 828) = 0;
            ARG(0) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *H(c->r[16] + 82) = 0;
            *B(c->r[16] + 3) = 0;
            ARG(0) = c->r[16];
            c->r[5] = 0x17; c->r[31] = 0x089B4928u; f_088D2E04(c);
            ARG(0) = c->r[16];
            c->r[5] = 0xA; c->r[31] = 0x089B4934u; f_088D3A64(c);
        } else {
            c->r[17] = 0x08AA703Au;
            ARG(0) += c->r[17];
            c->r[5] = (uint32_t)S8(ARG(0));
            ARG(0) = c->r[16]; c->r[31] = 0x089B4958u; f_089B47B4(c);
            if (c->r[2] != 0) {
                ARG(0) = (*W(c->r[16] + 828) << 1) + c->r[17];
                ARG(0) = (uint32_t)S8(ARG(0) + 1);
                *H(c->r[16] + 82) = (uint16_t)ARG(0);
                c->r[5] = *B(c->r[18] + 3);
                ARG(0) = c->r[16];
                *B(c->r[16] + 3) = (uint8_t)c->r[5];
                c->r[5] = 0x17; c->r[31] = 0x089B4990u; f_088D2E04(c);
                ARG(0) = *W(c->r[16] + 828);
                c->r[5] = 0x08AA7034u;
                ARG(0) = ARG(0) + ARG(0) + c->r[5];
                c->r[5] = *H(ARG(0));
                ARG(0) = c->r[16]; c->r[31] = 0x089B49B0u; f_088616EC(c);
            }
        }
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    {
        int zero = ARG(0) == 0;
        ARG(0) -= 1;
        if (!zero) {
            c->r[5] = ARG(0) << 16;
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
            if (ARG(0) == 0) {
                ARG(0) = *W(c->r[16] + 828);
                c->r[5] = 0x08AA7028u;
                ARG(0) = (ARG(0) << 2) + c->r[5];
                c->r[5] = (uint32_t)S16(ARG(0));
                c->r[6] = (uint32_t)S16(ARG(0) + 2);
                ARG(0) = c->r[16]; c->r[31] = 0x089B49F8u; f_088D3A30(c);
                ARG(0) = c->r[16];
                c->r[5] = 0x16; c->r[31] = 0x089B4A04u; f_088D2E04(c);
                ARG(0) = *W(c->r[16] + 828) + 1;
                *W(c->r[16] + 828) = ARG(0);
            }
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089B4A18u; f_088D3EC0(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}
