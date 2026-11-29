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
void f_0881DF10(Cpu *c); void f_08821F9C(Cpu *c); void f_08824164(Cpu *c); void f_08827668(Cpu *c);
void f_088288F0(Cpu *c); void f_088303B8(Cpu *c); void f_08837098(Cpu *c); void f_088616EC(Cpu *c);
void f_0886175C(Cpu *c); void f_08861848(Cpu *c); void f_088632C4(Cpu *c); void f_0886CA2C(Cpu *c);
void f_0886DB2C(Cpu *c); void f_0886DC3C(Cpu *c); void f_0886E3CC(Cpu *c); void f_0887684C(Cpu *c);
void f_08876998(Cpu *c); void f_08881F70(Cpu *c); void f_088D325C(Cpu *c); void f_088D32D8(Cpu *c);
void f_088E3630(Cpu *c); void f_08939DAC(Cpu *c); void f_0894CC08(Cpu *c); void f_08950374(Cpu *c);
void f_089E0F0C(Cpu *c);

/* (a, with owner +88 o): the start (+4 on, +9 0, o's +24/+132/+292, the 0x08A6E404/0x08A6E478
 * and 0x08A6DF70/0x08A6DDB8 tables), +0x150/+0x152 from o's target +16 (by +96 against +11) and
 * +100, 0x08876998, +123/+73 cleared; the row r from +346 (3 on with +347), +344 and 0x0887684C
 * from the 0x08A70C84 bytes (0x08E75952 bit 1), the 0x08A70C9C speeds to +96/+104/+100/+108
 * (negated unless +11), the 0x08A70C6C offsets by +3 to +18/+22, then 0x08939DAC. */
SFA_FUNC(0893B830, child_shot_start) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4) + 1;
    c->r[5] = *W(c->r[16] + 88);
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *B(c->r[16] + 9) = 0;
    ARG(0) = *H(c->r[5] + 24);
    *H(c->r[16] + 24) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[5] + 132);
    *H(c->r[16] + 132) = (uint16_t)ARG(0);
    ARG(0) = *W(c->r[5] + 292);
    *W(c->r[16] + 292) = ARG(0);
    c->r[6] = 0x08A6E404u;
    *W(c->r[16] + 352) = c->r[6];
    ARG(0) = 0x08A6E478u;
    *W(c->r[16] + 356) = ARG(0);
    ARG(0) = *W(c->r[5] + 92);
    c->r[6] = *B(c->r[16] + 11);
    *W(c->r[29] + 20) = c->r[17];
    ARG(0) = *W(ARG(0) + 16);
    *W(c->r[29] + 24) = c->r[18];
    c->r[5] = *W(c->r[16] + 96);
    c->r[17] = 0x08A70C9Cu;
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[31];
    c->r[18] = 0x08A70C6Cu;
    ARG(0) = c->r[6] != 0 ? ARG(0) - c->r[5] : ARG(0) + c->r[5];
    ARG(0) = (uint32_t)((int32_t)ARG(0) >> 16);
    c->r[5] = c->r[16] + 0x150;
    *H(c->r[5]) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)*W(c->r[16] + 100) >> 16);
    c->r[5] = c->r[16] + 0x152;
    *H(c->r[5]) = (uint16_t)ARG(0);
    *W(c->r[16] + 128) = 0x08A6DF70u;
    ARG(0) = 0x08A6DDB8u;
    *W(c->r[16] + 200) = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x0893B8FCu; f_08876998(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 346);
    *B(c->r[16] + 123) = 0;
    *B(c->r[16] + 73) = 0;
    c->r[5] = (uint32_t)S8(c->r[16] + 347);
    if (c->r[5] != 0) ARG(0) = (uint32_t)(int32_t)(int8_t)(ARG(0) + 3);
    ARG(0) <<= 2;
    c->r[19] = (uint32_t)(int32_t)(int8_t)ARG(0);
    ARG(0) = (uint32_t)S8(0x08E75910u + 66) & 0x2;
    c->r[5] = 0x08A70C84u;
    ARG(0) = (uint32_t)S8(c->r[19] + ARG(0) + c->r[5]);
    c->r[5] = c->r[19] + c->r[5];
    *B(c->r[16] + 344) = (uint8_t)ARG(0);
    c->r[5] = (uint32_t)S8(c->r[5] + 1);
    ARG(0) = c->r[16];
    c->r[5] &= 0xFFFF; c->r[31] = 0x0893B970u; f_0887684C(c);
    ARG(0) = (c->r[19] << 2) + c->r[17];
    c->r[5] = *W(ARG(0) + 4);
    c->r[6] = *B(c->r[16] + 3);
    *W(c->r[16] + 100) = c->r[5];
    c->r[5] = *W(ARG(0) + 12);
    c->r[9] = *B(c->r[16] + 11);
    c->r[6] <<= 1;
    *W(c->r[16] + 108) = c->r[5];
    c->r[6] += c->r[6];
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    c->r[6] += c->r[18];
    c->r[7] = (uint32_t)S16(c->r[6]);
    c->r[8] = (uint32_t)S16(c->r[16] + 22);
    if (c->r[9] == 0) {
        c->r[5] -= c->r[7];
        *H(c->r[16] + 18) = (uint16_t)c->r[5];
        c->r[5] = 0 - *W(ARG(0));
        *W(c->r[16] + 96) = c->r[5];
        ARG(0) = 0 - *W(ARG(0) + 8);
        *W(c->r[16] + 104) = ARG(0);
    } else {
        c->r[5] += c->r[7];
        *H(c->r[16] + 18) = (uint16_t)c->r[5];
        c->r[5] = *W(ARG(0));
        *W(c->r[16] + 96) = c->r[5];
        ARG(0) = *W(ARG(0) + 8);
        *W(c->r[16] + 104) = ARG(0);
    }
    ARG(0) = c->r[8] + (uint32_t)S16(c->r[6] + 2);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x0893BA04u; f_08939DAC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* The 0894A394 slide: +16 moved by +96 (against +11). */
static void slide_by_speed(Cpu *c) {
    c->r[5] = *W(c->r[16] + 16);
    c->r[5] = c->r[8] != 0 ? c->r[5] + c->r[6] : c->r[5] - c->r[6];
    *W(c->r[16] + 16) = c->r[5];
}

/* (a): by step +7: 0 the start (+262 1, +644 2, 0x0886CA2C +194 + 5, 0x08837098, +11 from +697,
 * 0x088616EC +194 + 0x30); 1 with +77 on at 0x58000; 2 the slide and with +77 on (-0xC000 brake,
 * +82 3, +644 0); 3 the +82 count (0x08881F70 at 0, back to 3), on the ground 0x0894CC08 (+543
 * 5), else the slide, +96 by +104 stopping at 0, +77 ending it, 0x0886DB2C; 1..3 0x08861848. */
SFA_FUNC(0894A394, slide_kick_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    ARG(0) = *B(c->r[17] + 7);
    c->r[5] = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = c->r[17];
    if (ARG(0) == 0) {
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 262) = (uint8_t)c->r[5];
        ARG(0) = 2;
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        *B(c->r[16] + 644) = 2;
        c->r[5] += 5;
        ARG(0) = c->r[16]; c->r[31] = 0x0894A3DCu; f_0886CA2C(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0894A3E4u; f_08837098(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 697);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        c->r[5] = (c->r[5] + 0x30) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x0894A400u; f_088616EC(c);
        goto out;
    }
    {
        int other = ARG(0) != c->r[5];
        c->r[5] = 2;
        if (!other) {
            c->r[5] = (uint32_t)S8(c->r[16] + 77);
            ARG(0) += 1;
            if (c->r[5] != 0) {
                *B(c->r[16] + 7) = (uint8_t)ARG(0);
                ARG(0) = 0x58000;
                *W(c->r[16] + 96) = ARG(0);
            }
            ARG(0) = c->r[16]; c->r[31] = 0x0894A434u; f_08861848(c);
            goto out;
        }
    }
    {
        int other = ARG(0) != c->r[5];
        c->r[5] = ARG(0);
        if (!other) {
            c->r[8] = *B(c->r[16] + 11);
            c->r[7] = (uint32_t)S8(c->r[16] + 77);
            c->r[6] = *W(c->r[16] + 96);
            slide_by_speed(c);
            ARG(0) += 1;
            if (c->r[7] == 0) {
                *B(c->r[16] + 7) = (uint8_t)ARG(0);
                ARG(0) = 0xFFFF4000u;
                c->r[5] = 3;
                *W(c->r[16] + 104) = ARG(0);
                *H(c->r[16] + 82) = 3;
                *B(c->r[16] + 644) = 0;
            }
            ARG(0) = c->r[16]; c->r[31] = 0x0894A498u; f_08861848(c);
            goto out;
        }
    }
    ARG(0) = 3;
    if (c->r[5] != ARG(0)) goto out;
    c->r[5] = (uint32_t)S16(c->r[16] + 82);
    {
        int zero = c->r[5] == 0;
        c->r[5] -= 1;
        int fire = zero;
        if (!zero) {
            c->r[6] = c->r[5] << 16;
            *H(c->r[16] + 82) = (uint16_t)c->r[5];
            c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
            fire = c->r[5] == 0;
        }
        if (fire) {
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            ARG(0) = c->r[16]; c->r[31] = 0x0894A4D8u; f_08881F70(c);
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    {
        int air = (int32_t)ARG(0) >= 0;
        ARG(0) = 5;
        if (!air) {
            *B(c->r[17] + 543) = 5;
            *B(c->r[16] + 262) = 0;
            ARG(0) = c->r[16]; c->r[31] = 0x0894A4F4u; f_0894CC08(c);
            goto out;
        }
    }
    c->r[8] = *B(c->r[16] + 11);
    c->r[7] = (uint32_t)S8(c->r[16] + 77);
    c->r[6] = *W(c->r[16] + 96);
    slide_by_speed(c);
    ARG(0) = c->r[5];
    ARG(0) = c->r[6] + *W(c->r[16] + 104);
    *W(c->r[16] + 96) = ARG(0);
    if ((int32_t)ARG(0) < 0) {
        *W(c->r[16] + 96) = 0;
        *W(c->r[16] + 104) = 0;
        *H(c->r[16] + 82) = 0;
    }
    if (c->r[7] != 0) {
        *B(c->r[16] + 77) = 0;
        *B(c->r[16] + 262) = 0;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0894A558u; f_0886DB2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0894A560u; f_08861848(c);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* The 08950160 step on: +7 on, +262 cleared and 0x088616EC (2 +194 + 0xA). */
static void dizzy_step_on(Cpu *c) {
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] << 1;
    c->r[5] = ARG(0) + 0xA;
    *B(c->r[16] + 262) = 0;
    c->r[5] &= 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x0895034Cu; f_088616EC(c);
}

/* (a): in the air 0x08950374; with a pause flag (0x092E1235/6, 0x08E75936) or 0x088632C4 the
 * step on; else o's (+92) +592 to its +270, a +76 cue on +74 1 cleared (0x0886DC3C, 0x08837098,
 * +551 -1 when clear), and with a +760 button (bits 7/8/9 the kind) under the 0x08A7E5B8 limit
 * of +82 the mash: +82 0xF, 0x0886E3CC (0x08A7E5B4 kind, 8), 0x08861848 for the same +194, else
 * +194 the kind, 0x088616EC (2 +194 + 9), +28 by 10 +77 and 0x0886175C; else +82 counts down to
 * the step on or 0x08861848. */
SFA_FUNC(08950160, dizzy_mash_steps) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08950188u; f_08950374(c); goto out; }
    c->r[5] = (uint32_t)S8(0x092E1228u + 13);
    ARG(0) = (uint32_t)S8(0x092E1228u + 14);
    c->r[6] = 0x08E75910u;
    ARG(0) |= c->r[5];
    c->r[5] = (uint32_t)S8(c->r[6] + 38);
    ARG(0) |= c->r[5];
    if (ARG(0) != 0) { ARG(0) = *B(c->r[16] + 7); dizzy_step_on(c); goto out; }
    ARG(0) = c->r[16]; c->r[31] = 0x089501D4u; f_088632C4(c);
    if (c->r[2] != 0) { ARG(0) = *B(c->r[16] + 7); dizzy_step_on(c); goto out; }
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 592);
    {
        int set = c->r[5] != 0;
        c->r[5] = 1;
        if (set) {
            *B(ARG(0) + 270) = 1;
            *B(ARG(0) + 592) = 0;
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 74);
        c->r[5] = 1;
        if (ARG(0) == c->r[5]) {
            *B(c->r[16] + 76) = 0;
            ARG(0) = c->r[16]; c->r[31] = 0x0895021Cu; f_0886DC3C(c);
            ARG(0) = c->r[16]; c->r[31] = 0x08950224u; f_08837098(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 551);
            int set = ARG(0) != 0;
            ARG(0) = 0xFFFFFFFFu;
            if (!set) *B(c->r[16] + 551) = 0xFF;
        }
    }
    c->r[5] = *H(c->r[16] + 760) & 0x380;
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    if (c->r[5] != 0) {
        c->r[6] = c->r[5] & 0x80;
        c->r[17] = 0;
        if (c->r[6] == 0) {
            c->r[17] = 2;
            c->r[5] &= 0x100;
            if (c->r[5] != 0) c->r[17] = 1;
        }
        c->r[18] = c->r[17];
        c->r[6] = 0x08A7E5B8u;
        c->r[5] = (uint32_t)S16(c->r[18] + c->r[18] + c->r[6]);
        c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
        if (c->r[5] != 0) {
            ARG(0) = 0xF;
            *H(c->r[16] + 82) = 0xF;
            ARG(0) = c->r[17] + 0x08A7E5B4u;
            c->r[5] = *B(ARG(0));
            ARG(0) = c->r[16];
            c->r[6] = 8; c->r[31] = 0x089502A8u; f_0886E3CC(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 194);
            if (c->r[17] == ARG(0)) {
                ARG(0) = c->r[16]; c->r[31] = 0x089502BCu; f_08861848(c);
                goto out;
            }
            *B(c->r[16] + 194) = (uint8_t)c->r[18];
            ARG(0) = (uint32_t)S8(c->r[16] + 194);
            c->r[5] = (uint32_t)S8(c->r[16] + 77);
            ARG(0) <<= 1;
            c->r[17] = c->r[5] & 0xFF;
            c->r[5] = (ARG(0) + 0x9) & 0xFFFF;
            ARG(0) = c->r[16]; c->r[31] = 0x089502E4u; f_088616EC(c);
            ARG(0) = c->r[17] << 3;
            c->r[5] = *W(c->r[16] + 28);
            ARG(0) = c->r[17] + c->r[17] + ARG(0);
            ARG(0) += c->r[5];
            *W(c->r[16] + 28) = ARG(0);
            ARG(0) = c->r[16]; c->r[31] = 0x08950304u; f_0886175C(c);
            goto out;
        }
    }
    ARG(0) -= 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0895035Cu; f_08861848(c); goto out; }
    ARG(0) = *B(c->r[16] + 7);
    dizzy_step_on(c);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (a): whether the move kind +236 may start now (v0 1/0): 1 with +254 (+235 cleared); 2..4,
 * 10, 11 always; 5/7 with +73 and +22 at least 0x40 over +132 (+236 7); 6 0x088D325C when on
 * the ground with +73 and +536 clear; 8 the same test is 1; 9 also with 0x08E7595A clear and
 * 0x088D32D8; 0 with +73 clear and +536 0 (or below 2 with +251); 14 in the air with +73 clear
 * (+235 cleared); else 0. */
SFA_FUNC(089C6FE0, move_kind_ready) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 236);
    *W(c->r[29] + 20) = c->r[17];
    c->r[5] = ARG(0) < 0xFu;
    *W(c->r[29] + 24) = c->r[31];
    if (c->r[5] == 0) goto no;
    {
        static const uint16_t to[15] = { 0x7190, 0x701C, 0x7044, 0x7044, 0x7044, 0x705C, 0x709C, 0x705C,
                                         0x714C, 0x70DC, 0x7044, 0x7044, 0x7134, 0x7134, 0x71EC };
        uint32_t k = ARG(0);
        ARG(0) = k << 2;
        c->r[1] = 0x089C0000u + to[k];
        switch (to[k]) {
        case 0x701C:
            ARG(0) = (uint32_t)S8(c->r[16] + 254);
            if (ARG(0) == 0) goto no;
            *B(c->r[16] + 235) = 0;
            goto yes;
        case 0x7044:
            goto yes;
        case 0x705C:
            ARG(0) = (uint32_t)S8(c->r[16] + 73);
            if (ARG(0) == 0) goto no;
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            c->r[5] = (uint32_t)S16(c->r[16] + 22);
            ARG(0) += 0x40;
            ARG(0) = (int32_t)c->r[5] < (int32_t)ARG(0);
            {
                int near_ = ARG(0) != 0;
                ARG(0) = 7;
                if (near_) goto no;
            }
            *B(c->r[16] + 236) = 7;
            goto yes;
        case 0x709C:
            ARG(0) = (uint32_t)S8(c->r[16] + 386);
            if (ARG(0) != 0) goto no;
            ARG(0) = (uint32_t)S8(c->r[16] + 73);
            if (ARG(0) != 0) goto no;
            ARG(0) = *B(c->r[16] + 536);
            if (ARG(0) != 0) goto no;
            ARG(0) = c->r[16]; c->r[31] = 0x089C70C8u; f_088D325C(c);
            goto out;
        case 0x70DC:
            ARG(0) = (uint32_t)S8(c->r[16] + 386);
            if ((int32_t)ARG(0) > 0) goto no;
            ARG(0) = *B(c->r[16] + 536);
            {
                int busy = ARG(0) != 0;
                ARG(0) = 0x08E70000u;
                if (busy) goto no;
            }
            ARG(0) = (uint32_t)S8(0x08E75910u + 74);
            if (ARG(0) != 0) goto no;
            ARG(0) = (uint32_t)S8(c->r[16] + 73);
            if (ARG(0) != 0) goto no;
            ARG(0) = c->r[16]; c->r[31] = 0x089C7118u; f_088D325C(c);
            c->r[17] = 1;
            if (c->r[2] != c->r[17]) goto no;
            ARG(0) = c->r[16]; c->r[31] = 0x089C712Cu; f_088D32D8(c);
            if (c->r[2] == 0) goto no;
            c->r[2] = c->r[17];
            goto out;
        case 0x714C:
            ARG(0) = (uint32_t)S8(c->r[16] + 386);
            if (ARG(0) != 0) goto no;
            ARG(0) = (uint32_t)S8(c->r[16] + 73);
            if (ARG(0) != 0) goto no;
            ARG(0) = c->r[16]; c->r[31] = 0x089C716Cu; f_088D325C(c);
            c->r[17] = 1;
            if (c->r[2] != c->r[17]) goto no;
            c->r[2] = c->r[17];
            goto out;
        case 0x7190:
            ARG(0) = (uint32_t)S8(c->r[16] + 73);
            if (ARG(0) != 0) goto no;
            ARG(0) = (uint32_t)S8(c->r[16] + 251);
            c->r[16] = *B(c->r[16] + 536);
            if (ARG(0) != 0) {
                ARG(0) = (int32_t)c->r[16] < 2;
                if (ARG(0) == 0) goto no;
                goto yes;
            }
            if (c->r[16] != 0) goto no;
            goto yes;
        case 0x71EC:
            ARG(0) = (uint32_t)S8(c->r[16] + 386);
            if (ARG(0) == 0) goto no;
            ARG(0) = (uint32_t)S8(c->r[16] + 73);
            if (ARG(0) != 0) goto no;
            *B(c->r[16] + 235) = 0;
            goto yes;
        default:
            goto no;
        }
    }
yes:
    c->r[2] = 1;
    goto out;
no:
    c->r[2] = 0;
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (a): a sprite quad to 0x089E0F0C: the corners from +6/+10 (+10 flipped from 0xF0 unless
 * +89) with +12/+14 and +24/+26, scaled and moved by the 0x08E759E8/0x08E759EC scales and
 * 0x08E75A04/0x08E75A0C offsets, the four colours from the +36..+39/+42..+45/+48..+51 bytes with
 * +136 alpha, and the 0x08AE03B8 texture by 0x08AD9320's +44. */
SFA_FUNC(08810128, sprite_quad_draw) {
    c->r[29] -= 0x50;
    c->r[5] = c->r[29] + 0x20;
    c->r[6] = c->r[29] + 0x30;
    *W(c->r[29] + 16) = c->r[5];
    *W(c->r[29] + 20) = c->r[6];
    c->r[5] = 4;
    *W(c->r[29] + 24) = 0;
    *W(c->r[29] + 28) = 4;
    c->r[8] = *B(ARG(0) + 89);
    c->r[6] = (uint32_t)S16(ARG(0) + 6);
    c->r[5] = (uint32_t)S16(ARG(0) + 10);
    *W(c->r[29] + 64) = c->r[31];
    c->r[7] = 0x08AD9320u;
    if (c->r[8] == 0) {
        c->r[8] = 0xF0;
        c->r[5] = (uint32_t)(int32_t)(int16_t)(c->r[8] - c->r[5]);
    }
    c->r[8] = (uint32_t)S16(ARG(0) + 12);
    c->r[9] = (uint32_t)S16(ARG(0) + 24);
    c->r[6] = (uint32_t)(int32_t)(int16_t)(c->r[6] + c->r[8]);
    c->r[8] = (uint32_t)S16(ARG(0) + 14);
    c->r[8] = c->r[6] + c->r[8];
    c->f[12] = c->r[6];
    FSET(c, 12, (float)(int32_t)c->f[12]);
    c->r[6] = (uint32_t)(int32_t)(int16_t)c->r[8];
    c->f[13] = c->r[6];
    c->r[5] -= c->r[9];
    FSET(c, 13, (float)(int32_t)c->f[13]);
    c->r[9] = (uint32_t)S16(ARG(0) + 26);
    c->r[6] = 0x08E70000u;
    c->f[14] = *W(0x08E759E8u);
    c->r[5] = (uint32_t)(int32_t)(int16_t)c->r[5];
    c->r[8] = c->r[5] + c->r[9];
    c->f[15] = c->r[5];
    FSET(c, 12, FS(c, 12) * FS(c, 14));
    FSET(c, 13, FS(c, 13) * FS(c, 14));
    c->f[16] = *W(0x08E75A04u);
    FSET(c, 15, (float)(int32_t)c->f[15]);
    c->r[8] = (uint32_t)(int32_t)(int16_t)c->r[8];
    c->r[5] = 0x08E70000u;
    FSET(c, 12, FS(c, 12) + FS(c, 16));
    FSET(c, 13, FS(c, 13) + FS(c, 16));
    c->f[17] = *W(0x08E759ECu);
    c->f[19] = c->r[8];
    FSET(c, 14, FS(c, 15) * FS(c, 17));
    c->f[18] = *W(0x08E75A0Cu);
    c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 12));
    FSET(c, 16, (float)(int32_t)c->f[19]);
    c->f[13] = (uint32_t)CVT_TRUNC(c, FS(c, 13));
    FSET(c, 14, FS(c, 14) + FS(c, 18));
    c->r[6] = c->f[12];
    FSET(c, 15, FS(c, 16) * FS(c, 17));
    *H(c->r[29] + 44) = (uint16_t)c->r[6];
    *H(c->r[29] + 32) = (uint16_t)c->r[6];
    c->r[6] = c->f[13];
    *H(c->r[29] + 40) = (uint16_t)c->r[6];
    c->f[14] = (uint32_t)CVT_TRUNC(c, FS(c, 14));
    FSET(c, 15, FS(c, 15) + FS(c, 18));
    *H(c->r[29] + 36) = (uint16_t)c->r[6];
    c->r[9] = c->f[14];
    c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 15));
    *H(c->r[29] + 38) = (uint16_t)c->r[9];
    *H(c->r[29] + 34) = (uint16_t)c->r[9];
    c->r[10] = c->f[12];
    *H(c->r[29] + 46) = (uint16_t)c->r[10];
    *H(c->r[29] + 42) = (uint16_t)c->r[10];
    c->r[8] = (uint32_t)*B(ARG(0) + 136) << 24;
    for (int i = 0; i < 4; i++) {
        c->r[9] = (uint32_t)*B(ARG(0) + 36 + i) << 16;
        c->r[10] = (uint32_t)*B(ARG(0) + 42 + i) << 8;
        c->r[11] = *B(ARG(0) + 48 + i);
        c->r[6] = c->r[8] | c->r[9] | c->r[10] | c->r[11];
        *W(c->r[29] + 48 + 4 * i) = c->r[6];
    }
    c->r[6] = c->r[9] | c->r[10];
    c->r[11] = *B(ARG(0) + 45);
    ARG(0) = *W(c->r[7] + 44);
    c->r[5] = 0x08AE03B8u;
    ARG(0) += ARG(0);
    c->r[5] = ARG(0) + c->r[5];
    c->r[6] = *H(c->r[5]);
    ARG(0) = c->r[29] + 0x10;
    c->f[12] = c->r[6];
    c->r[5] = 4;
    c->r[6] = 0x40;
    FSET(c, 12, (float)(int32_t)c->f[12]); c->r[31] = 0x08810320u; f_089E0F0C(c);
    c->r[31] = *W(c->r[29] + 64);
    c->r[29] += 0x50;
}

/* (a, b): the round result. With b's +5 or a's +63 set: +15/b's +125 1 and the winner by the
 * 0x09517A28/0x09517A50 round counts into +112/+116 (a draw clears both streaks, else the
 * winner's +426 streak and +437 wins count up to 99, +451 the streak, the loser's cleared), +55
 * and +56 cleared. Else 0x08827668 for the pair (by a's +12 3 both ways and 0x08824164 with
 * +48 -1, else once with the +337 side and 0x08824164 after +48 and +357), then +15/+125 1,
 * 0x088303B8, 0x088288F0, 0x088E3630, 0x08821F9C and 0x0881DF10. */
SFA_FUNC(0882744C, round_result_set) {
    c->r[29] -= 0x30;
    c->r[11] = c->r[5];
    c->r[2] = (uint32_t)S8(c->r[11] + 5);
    c->r[10] = 0x092E3EA0u;
    c->r[9] = 0x092E4338u;
    c->r[8] = 0x09517A28u;
    c->r[7] = 0x09517A50u;
    c->r[5] = ARG(0);
    c->r[6] = 1;
    *W(c->r[29] + 44) = c->r[31];
    ARG(0) = c->r[11];
    if (c->r[2] == 0) {
        c->r[11] = (uint32_t)S8(ARG(0) + 63);
        if (c->r[11] == 0) { c->r[11] = (uint32_t)S8(ARG(0) + 12); goto matches; }
    }
    *B(ARG(0) + 15) = 1;
    *B(c->r[5] + 125) = 1;
    c->r[11] = (uint32_t)S8(c->r[8]);
    c->r[2] = (uint32_t)S8(c->r[7] + 2);
    c->r[3] = (uint32_t)S8(c->r[7]);
    c->r[8] = (uint32_t)S8(c->r[8] + 2);
    c->r[7] = c->r[11] - c->r[2] + 1;
    c->r[8] = c->r[3] - c->r[8] + 1;
    {
        int draw = c->r[7] == c->r[8];
        c->r[7] = (int32_t)c->r[8] < (int32_t)c->r[7];
        if (draw) {
            *H(c->r[9] + 426) = 0;
            *H(c->r[10] + 426) = 0;
            *W(ARG(0) + 112) = c->r[10];
            *W(ARG(0) + 116) = c->r[9];
            goto done;
        }
    }
    {
        int first = c->r[7] != 0;
        c->r[7] = c->r[10];
        if (first) {
            *W(ARG(0) + 112) = c->r[10];
            *W(ARG(0) + 116) = c->r[9];
        } else {
            *W(ARG(0) + 112) = c->r[9];
            c->r[10] = c->r[9];
            *W(ARG(0) + 116) = c->r[7];
            c->r[9] = c->r[7];
        }
    }
    c->r[7] = (uint32_t)S16(c->r[10] + 426);
    c->r[8] = (int32_t)c->r[7] < 99;
    c->r[7] += 1;
    if (c->r[8] != 0) *H(c->r[10] + 426) = (uint16_t)c->r[7];
    c->r[7] = (uint32_t)S8(c->r[10] + 437);
    c->r[8] = (int32_t)c->r[7] < 99;
    c->r[7] += 1;
    if (c->r[8] != 0) *B(c->r[10] + 437) = (uint8_t)c->r[7];
    c->r[7] = (uint32_t)S16(c->r[10] + 426);
    *B(c->r[10] + 451) = (uint8_t)c->r[7];
    *H(c->r[9] + 426) = 0;
done:
    *B(ARG(0) + 15) = (uint8_t)c->r[6];
    *B(c->r[5] + 125) = (uint8_t)c->r[6];
    *B(ARG(0) + 55) = 0;
    *H(ARG(0) + 56) = 0;
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
    return;
matches:
    c->r[2] = 3;
    *W(c->r[29] + 40) = c->r[5];
    if (c->r[11] != c->r[2]) {
        c->r[9] = *W(ARG(0) + 116);
        c->r[10] = *W(ARG(0) + 112);
        c->r[11] = (uint32_t)S8(c->r[9] + 337);
        if (c->r[11] != 0) c->r[8] = c->r[7];
        c->r[6] = c->r[5];
        c->r[5] = ARG(0);
        *W(c->r[29] + 36) = ARG(0);
        *W(c->r[29] + 20) = c->r[10];
        ARG(0) = c->r[6];
        *W(c->r[29] + 16) = c->r[9];
        c->r[6] = c->r[9];
        c->r[7] = c->r[8]; c->r[31] = 0x08827598u; f_08827668(c);
        ARG(0) = *W(c->r[29] + 20);
        c->r[6] = *W(c->r[29] + 36);
        c->r[7] = (uint32_t)S8(ARG(0) + 337);
        c->r[5] = *W(c->r[29] + 16);
        *B(c->r[6] + 48) = (uint8_t)c->r[7];
        *B(ARG(0) + 357) = 0; c->r[31] = 0x088275B4u; f_08824164(c);
    } else {
        *W(c->r[29] + 36) = ARG(0);
        c->r[6] = c->r[5];
        *W(c->r[29] + 32) = c->r[10];
        c->r[5] = ARG(0);
        *W(c->r[29] + 28) = c->r[9];
        *W(c->r[29] + 24) = c->r[7];
        ARG(0) = c->r[6];
        c->r[6] = c->r[10];
        c->r[7] = c->r[8]; c->r[31] = 0x088275ECu; f_08827668(c);
        ARG(0) = *W(c->r[29] + 40);
        c->r[5] = *W(c->r[29] + 36);
        c->r[6] = *W(c->r[29] + 28);
        c->r[7] = *W(c->r[29] + 24); c->r[31] = 0x08827600u; f_08827668(c);
        ARG(0) = *W(c->r[29] + 36);
        c->r[5] = 0xFFFFFFFFu;
        *B(ARG(0) + 48) = 0xFF;
        ARG(0) = *W(c->r[29] + 32);
        c->r[5] = *W(c->r[29] + 28); c->r[31] = 0x08827618u; f_08824164(c);
    }
    ARG(0) = *W(c->r[29] + 36);
    c->r[6] = 1;
    c->r[5] = *W(c->r[29] + 40);
    c->r[7] = ARG(0);
    *B(c->r[7] + 15) = (uint8_t)c->r[6];
    *B(c->r[5] + 125) = (uint8_t)c->r[6];
    ARG(0) = c->r[5];
    c->r[5] = c->r[7]; c->r[31] = 0x0882763Cu; f_088303B8(c);
    c->r[31] = 0x08827644u; f_088288F0(c);
    c->r[31] = 0x0882764Cu; f_088E3630(c);
    c->r[31] = 0x08827654u; f_08821F9C(c);
    c->r[31] = 0x0882765Cu; f_0881DF10(c);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}
