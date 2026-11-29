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
void f_08821368(Cpu *c); void f_08861674(Cpu *c); void f_088616EC(Cpu *c); void f_08861848(Cpu *c);
void f_08863114(Cpu *c); void f_0886B68C(Cpu *c); void f_0886CA2C(Cpu *c); void f_0886E3CC(Cpu *c);
void f_0887C408(Cpu *c); void f_0887E460(Cpu *c); void f_0887E4A0(Cpu *c); void f_0887E4E0(Cpu *c);
void f_08956840(Cpu *c); void f_089570D4(Cpu *c); void f_0899AB40(Cpu *c); void f_0899AB88(Cpu *c);
void f_0899ABDC(Cpu *c); void f_0899ABF8(Cpu *c);

/* (a, with the +92 target t): by +77: 0 0x08861848; 2 the walk turn at the screen edges (+11
 * from x 513/640/769) and 0x08861848; else falling (+96 below 0) the bounce count +0x339 (at 0
 * on with 0x088616EC 0x14, else 0x0886B68C 0x4A, the 0xA0000 / -0xE000 bounce, 0x092E124B 8,
 * 0x0887C408 0x225 and the 0x08A8339C pose); rising 0x08956840, 0x089570D4 when +194 + 3 is
 * below the count (unless 0x08E75930 bit 0), and every fourth frame a random hit spark
 * (0x0887E460, or 0x0887E4A0 / 0x0887E4E0 by a coin) with 0x0886E3CC for a and t, then
 * 0x08861848. */
SFA_FUNC(089577E0, bounce_spark_steps) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 2;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[20];
    *W(c->r[29] + 36) = c->r[31];
    c->r[17] = *W(c->r[16] + 92);
    if (ARG(0) == c->r[5]) {
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        c->r[5] = (int32_t)ARG(0) < 513;
        if (c->r[5] != 0) {
            ARG(0) = (int32_t)ARG(0) < 640;
            *B(c->r[16] + 11) = 0;
            if (ARG(0) != 0) {
                ARG(0) = *B(c->r[16] + 11) + 1;
                *B(c->r[16] + 11) = (uint8_t)ARG(0);
            }
        } else {
            c->r[5] = (int32_t)ARG(0) < 769;
            ARG(0) = (int32_t)ARG(0) < 640;
            if (c->r[5] == 0) {
                *B(c->r[16] + 11) = 0;
                if (ARG(0) != 0) {
                    ARG(0) = *B(c->r[16] + 11) + 1;
                    *B(c->r[16] + 11) = (uint8_t)ARG(0);
                }
            }
        }
        ARG(0) = c->r[16]; c->r[31] = 0x08957AE0u; f_08861848(c);
        goto out;
    }
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08957820u; f_08861848(c); goto out; }
    c->r[5] = 0x092E0000u;
    ARG(0) = *W(c->r[16] + 96);
    if ((int32_t)ARG(0) < 0) {
        c->r[17] = c->r[16] + 0x334;
        ARG(0) = (uint32_t)S8(c->r[17] + 5) - 1;
        c->r[5] = ARG(0) << 24;
        *B(c->r[17] + 5) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 24);
        int left = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!left) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 0x14; c->r[31] = 0x089578C4u; f_088616EC(c);
            goto out;
        }
        c->r[5] = 0x4A; c->r[31] = 0x089578D4u; f_0886B68C(c);
        ARG(0) = 0xA0000;
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = 0xFFFF2000u;
        *W(c->r[16] + 104) = ARG(0);
        c->r[5] = 0x092E1228u;
        ARG(0) = 8;
        *B(c->r[5] + 35) = 8;
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        ARG(0) = c->r[16];
        c->r[6] = 0x225; c->r[31] = 0x08957908u; f_0887C408(c);
        ARG(0) = (uint32_t)S8(c->r[17] + 5);
        c->r[5] = 0x08A8339Cu;
        ARG(0) = ARG(0) + ARG(0) + c->r[5];
        c->r[5] = *H(ARG(0));
        ARG(0) = c->r[16]; c->r[31] = 0x08957928u; f_088616EC(c);
        goto out;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08957938u; f_08956840(c);
    c->r[18] = 0x08E75910u;
    ARG(0) = *B(c->r[18] + 32) & 0x1;
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = c->r[16] + 0x334;
        c->r[5] = (uint32_t)S8(c->r[5] + 5);
        ARG(0) += 3;
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08957974u; f_089570D4(c); }
    }
    ARG(0) = *B(c->r[18] + 32) & 0x3;
    if (ARG(0) == 0) {
        c->r[31] = 0x0895798Cu; f_08821368(c);
        ARG(0) = c->r[2] & 0xF;
        c->r[18] = ARG(0) + 0x68; c->r[31] = 0x08957998u; f_08821368(c);
        ARG(0) = c->r[2] & 0xF;
        c->r[5] = c->r[16] + 0x334;
        c->r[19] = c->r[18] << 16;
        c->r[5] = (uint32_t)S8(c->r[5] + 5);
        c->r[20] = ARG(0) << 16;
        c->r[6] = 1;
        c->r[19] = (uint32_t)((int32_t)c->r[19] >> 16);
        c->r[18] = 0x08A82F54u;
        c->r[20] = (uint32_t)((int32_t)c->r[20] >> 16);
        if (c->r[5] == c->r[6]) {
            ARG(0) = c->r[16];
            c->r[5] = c->r[19];
            c->r[6] = c->r[20]; c->r[31] = 0x089579D4u; f_0887E460(c);
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            ARG(0) = c->r[16];
            c->r[5] = *B(c->r[5] + c->r[18]);
            c->r[6] = 4; c->r[31] = 0x089579ECu; f_0886E3CC(c);
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            ARG(0) = c->r[17];
            c->r[5] = *B(c->r[5] + c->r[18] + 1);
            c->r[6] = 4; c->r[31] = 0x08957A04u; f_0886E3CC(c);
        } else {
            c->r[31] = 0x08957A14u; f_08821368(c);
            ARG(0) = c->r[2] & 0xF;
            int odd = ARG(0) != 0;
            ARG(0) = c->r[16];
            c->r[5] = c->r[19];
            c->r[6] = c->r[20];
            if (!odd) { c->r[31] = 0x08957A30u; f_0887E4A0(c); }
            else { c->r[31] = 0x08957A4Cu; f_0887E4E0(c); }
            ARG(0) = (uint32_t)S8(c->r[16] + 194);
            c->r[19] = *B(ARG(0) + c->r[18]);
            ARG(0) = c->r[16];
            c->r[5] = c->r[19];
            c->r[6] = 4; c->r[31] = 0x08957A68u; f_0886E3CC(c);
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            ARG(0) = c->r[17];
            c->r[5] = *B(c->r[5] + c->r[18] + 1);
            c->r[6] = 4; c->r[31] = 0x08957A80u; f_0886E3CC(c);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08957A88u; f_08861848(c);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[20] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (a): the getting-up pose: step +7 on, +11 from +697, +235 1, 0x08863114, 0x0886CA2C (+194);
 * by +386 (-1, 0, 1; else nothing) and the +290 direction bits the recovery move: 0x0899AB40
 * (+194 0, or 1 on +386 1), 0x0899AB88 (+194 1), 0x0899ABDC (+508 under 72) or 0x0899ABF8, else
 * the pose 0x08861674 (6 or 7 by the 0x08A9AF98 limit against +508, + 2 +194, 0x18 more for
 * +194 2 on the ground; 0xB becomes 0x23). */
SFA_FUNC(0899D680, get_up_pick) {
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
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0899D6B8u; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x0899D6C4u; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 386);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = (int32_t)ARG(0) < -1;
        if (ARG(0) != 0) goto out;
        ARG(0) = *H(c->r[16] + 290) & 0x3;
        c->r[6] = (uint32_t)S8(c->r[16] + 194);
        if (ARG(0) != 0) {
            if (c->r[6] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0899D71Cu; f_0899AB40(c); goto out; }
            if (c->r[6] == c->r[17]) { ARG(0) = c->r[16]; c->r[31] = 0x0899D7ACu; f_0899AB88(c); goto out; }
            ARG(0) = (int32_t)S16(c->r[16] + 508) < 72;
            if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0899D790u; f_0899ABDC(c); goto out; }
        }
        ARG(0) = c->r[6] + c->r[6];
        c->r[5] = (uint32_t)S16(ARG(0) + 0x08A9AF98u);
        c->r[7] = (uint32_t)S16(c->r[16] + 508);
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[7];
        ARG(0) = 6;
        if (c->r[5] != 0) {
            ARG(0) = 2;
            if (c->r[6] == ARG(0)) { ARG(0) = c->r[16]; c->r[31] = 0x0899D7DCu; f_0899ABF8(c); goto out; }
            ARG(0) = 7;
        }
        c->r[5] = ((c->r[6] << 1) + ARG(0)) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x0899D780u; f_08861674(c);
        goto out;
    }
    {
        int zero = (int32_t)ARG(0) <= 0;
        ARG(0) = (int32_t)ARG(0) < 2;
        if (zero) {
            ARG(0) = *H(c->r[16] + 290) & 0x3;
            c->r[6] = (uint32_t)S8(c->r[16] + 194);
            if (ARG(0) != 0) {
                if (c->r[6] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0899D810u; f_0899AB40(c); goto out; }
                if (c->r[6] == c->r[17]) { ARG(0) = c->r[16]; c->r[31] = 0x0899D88Cu; f_0899AB88(c); goto out; }
                ARG(0) = (int32_t)S16(c->r[16] + 508) < 72;
                if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0899D870u; f_0899ABDC(c); goto out; }
            }
            ARG(0) = c->r[6] + c->r[6];
            c->r[5] = (uint32_t)S16(ARG(0) + 0x08A9AF98u);
            c->r[7] = (uint32_t)S16(c->r[16] + 508);
            c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[7];
            ARG(0) = c->r[5] == 0 ? 6 : 7;
            c->r[5] = 2;
            {
                int two = c->r[6] == c->r[5];
                c->r[5] = c->r[6] << 1;
                if (two) ARG(0) = (ARG(0) + 0x18) & 0xFFFF;
            }
            c->r[5] = (ARG(0) + c->r[5]) & 0xFFFF;
            ARG(0) = c->r[16]; c->r[31] = 0x0899D8C8u; f_08861674(c);
            goto out;
        }
        if (ARG(0) == 0) goto out;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    ARG(0) = 7;
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    if (c->r[5] == 0) {
        c->r[5] = *H(c->r[16] + 290);
        c->r[7] = c->r[5] & 0x3;
        if (c->r[7] != 0) {
            int one = c->r[6] == c->r[17];
            c->r[5] &= 0x1;
            if (one) { ARG(0) = c->r[16]; c->r[31] = 0x0899D90Cu; f_0899AB40(c); goto out; }
            if (c->r[5] != 0) ARG(0) = 6;
        }
    }
    c->r[5] = c->r[6] << 1;
    ARG(0) = (ARG(0) + c->r[5]) & 0xFFFF;
    c->r[5] = 0xB;
    if (ARG(0) == c->r[5]) ARG(0) = 0x23;
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x0899D944u; f_08861674(c);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}
