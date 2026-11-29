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

static void frame_out(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }
static void frame_s0_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
static void tail_s0_s1(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

void f_08863114(Cpu *c); void f_088D3A64(Cpu *c); void f_0886D468(Cpu *c); void f_088370D8(Cpu *c);
void f_088D31AC(Cpu *c); void f_08821368(Cpu *c); void f_088D2E04(Cpu *c); void f_089D8C40(Cpu *c);
void f_08821AA8(Cpu *c); void f_08821044(Cpu *c);


void f_0887C408(Cpu *c); void f_08837098(Cpu *c); void f_08821330(Cpu *c); void f_08822EAC(Cpu *c);

/* (fighter): 0x08861848 until bit 7 of its +75 is set; then 0x0886B144 (fighter, the half for its +194
 * at 0x08A83132), +7 one up, its speeds set (+96 -0x20000, +100 0x44000, +104 0, +108 -0x4800), in the
 * air (+73 = 1) and 0x088616EC (fighter, 0xD) (s0 kept, 0x20 frame). */
SFA_FUNC(089542E4, by_75_b144_by_194_leap_16ec_d) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x08954304u; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0x08A83132u;
    ARG(0) += ARG(0);
    ARG(0) += c->r[5];
    c->r[5] = *H(ARG(0));
    ARG(0) = c->r[16]; c->r[31] = 0x0895432Cu; f_0886B144(c);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 0xFFFE0000u;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[16] + 96) = 0xFFFE0000u;
    ARG(0) = 0x44000;
    *W(c->r[16] + 100) = 0x44000;
    ARG(0) = 0xFFFFB800u;
    *W(c->r[16] + 104) = 0;
    c->r[5] = 1;
    *W(c->r[16] + 108) = 0xFFFFB800u;
    *B(c->r[16] + 73) = 1;
    ARG(0) = c->r[16];
    c->r[5] = 0xD; c->r[31] = 0x0895436Cu; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848 until bit 7 of its +75 is set; then its owner's (+92) +568 and +698 = 1,
 * 0x0886B144 (fighter, 0x49), +7 one up, its speeds set (+96 -0x20000, +100 0x44000, +104 0, +108
 * -0x4800), in the air (+73 = 1) and 0x088616EC (fighter, 0xD) (s0, s1 kept, 0x20 frame). The same as
 * 0x0890B634. */
SFA_FUNC(08955270, by_75_owner_b144_49_leap_16ec_d_b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x08955294u; f_08861848(c); tail_s0_s1(c); return; }
    ARG(0) = *W(c->r[16] + 92);
    c->r[17] = 1;
    *B(ARG(0) + 568) = 1;
    *B(ARG(0) + 698) = 1;
    ARG(0) = c->r[16];
    c->r[5] = 0x49; c->r[31] = 0x089552B8u; f_0886B144(c);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 0xFFFE0000u;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[16] + 96) = 0xFFFE0000u;
    ARG(0) = 0x44000;
    *W(c->r[16] + 100) = 0x44000;
    ARG(0) = 0xFFFFB800u;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 108) = 0xFFFFB800u;
    *B(c->r[16] + 73) = 1;
    ARG(0) = c->r[16];
    c->r[5] = 0xD; c->r[31] = 0x089552F4u; f_088616EC(c);
    tail_s0_s1(c);
}

/* (fighter): bit +337 set in the byte at 0x092E1233 when bit 7 of its +75 is set; a pending +77 cleared
 * with new objects 0x08822EAC (0x73, 0) and (0x73, 1) owned by it (+88, +1 cleared); then 0x08861848 (s0
 * kept, 0x20 frame). */
SFA_FUNC(08956AE0, by_75_mark_if_77_spawn_73_pair) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 337);
        c->r[5] = 1;
        ARG(0) = c->r[5] << (ARG(0) & 31);
        c->r[5] = 0x092E1228u;
        c->r[6] = (uint32_t)S8(c->r[5] + 11);
        ARG(0) = c->r[6] | ARG(0);
        *B(c->r[5] + 11) = (uint8_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = 0x73;
        c->r[5] = 0; c->r[31] = 0x08956B34u; f_08822EAC(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            *B(ARG(0) + 1) = 0;
            *W(ARG(0) + 88) = c->r[16];
            ARG(0) = 0x73;
            c->r[5] = 1; c->r[31] = 0x08956B54u; f_08822EAC(c);
            ARG(0) = c->r[2];
            if (ARG(0) != 0) {
                *B(ARG(0) + 1) = 0;
                *W(ARG(0) + 88) = c->r[16];
            }
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08956B70u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): +7 one up, +123 and +10 cleared, +260 the byte for its +194 at 0x08A842D4, 0x0887C408
 * (fighter, +337, 0x208 + +194), 0x0886CA2C (fighter, 2), 0x08837098, +262 = 1, +83 = 0x18 and
 * 0x088616EC (fighter, 0x17 + +194) (s0 kept, 0x20 frame). */
SFA_FUNC(08959440, start_260_by_194_c408_ca2c_16ec_17) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 0x08A80000u;
    *B(c->r[16] + 123) = 0;
    ARG(0) += 0x42D4;
    *B(c->r[16] + 10) = 0;
    ARG(0) = c->r[6] + ARG(0);
    ARG(0) = (uint32_t)S8(ARG(0));
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    *B(c->r[16] + 260) = (uint8_t)ARG(0);
    c->r[6] += 0x208;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0895948Cu; f_0887C408(c);
    ARG(0) = c->r[16]; c->r[5] = 2; c->r[31] = 0x08959498u; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089594A0u; f_08837098(c);
    ARG(0) = 1;
    *B(c->r[16] + 262) = 1;
    ARG(0) = c->r[16] + 0x53;
    c->r[5] = 0x18;
    *B(ARG(0)) = 0x18;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x17) & 0xFFFF; c->r[31] = 0x089594CCu; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): x (+16) by +96 and +96 by +104; once it passes its target x (+100, by the sign of +96), +6
 * one up, x the target, +82 = 0x3E and its x, y (+18, +22) kept at +0x3B0; else 0x08861848 (0x20
 * frame). */
SFA_FUNC(08962040, slide_to_100_mark_3b0) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = *W(ARG(0) + 104);
    c->r[5] += c->r[6];
    *W(ARG(0) + 16) = c->r[5];
    c->r[7] = c->r[6] + c->r[7];
    *W(ARG(0) + 96) = c->r[7];
    c->r[6] = 1;
    c->r[5] = *W(ARG(0) + 100);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[7] < 0) c->r[6] = 0xFFFFFFFFu;
    c->r[7] = *W(ARG(0) + 16);
    c->r[7] = c->r[5] - c->r[7];
    c->r[6] ^= c->r[7];
    if ((int32_t)c->r[6] >= 0) { c->r[31] = 0x089620C8u; f_08861848(c); frame_out(c); return; }
    c->r[6] = *B(ARG(0) + 6) + 1u;
    c->r[7] = 0x3E;
    *B(ARG(0) + 6) = (uint8_t)c->r[6];
    *W(ARG(0) + 16) = c->r[5];
    *H(ARG(0) + 82) = 0x3E;
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    c->r[6] = ARG(0) + 0x3B0;
    *H(c->r[6]) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)S16(ARG(0) + 22);
    *H(c->r[6] + 2) = (uint16_t)ARG(0);
    frame_out(c);
}

/* (obj): its count at +82 one down; once it runs below zero +4 = 2; until then x (+16) by +96, and +5 one
 * up once it is more than 0x1E0 from 0x08821330's answer (x +18), else 0x088219B0 and 0x088215C4 (s0
 * kept, 0x20 frame). */
SFA_FUNC(08970700, count_82_slide_by_1330) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] -= 1;
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    int out = (int32_t)ARG(0) < 0;
    ARG(0) = 2;
    if (out) { *B(c->r[16] + 4) = 2; frame_s0_out(c); return; }
    c->r[5] = *W(c->r[16] + 16);
    c->r[6] = *W(c->r[16] + 96);
    ARG(0) = c->r[16];
    c->r[5] += c->r[6];
    *W(c->r[16] + 16) = c->r[5]; c->r[31] = 0x08970744u; f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    c->r[5] = (uint32_t)S16(c->r[2] + 18);
    ARG(0) -= c->r[5];
    ARG(0) += 0x60;
    ARG(0) &= 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < 577;
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5) + 1u;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        frame_s0_out(c);
        return;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0897076Cu; f_088219B0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08970774u; f_088215C4(c);
    frame_s0_out(c);
}

void f_0886A6D4(Cpu *c); void f_0887DD30(Cpu *c); void f_0897C42C(Cpu *c); void f_0887DF88(Cpu *c);
void f_0886E3CC(Cpu *c);

/* (fighter): 0x08861848 until bit 7 of its +75 is set; then when 0x0886A6D4 (fighter, 0x29) says so,
 * step 3, +240 the half for its +194 at 0x08A902AC, 0x088616EC (fighter, 0x18) and 0x0886DEC8, else +7
 * one up and 0x088616EC (fighter, 1) (s0 kept, 0x20 frame). */
SFA_FUNC(08977810, by_75_a6d4_29_16ec_18_or_1) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    int set = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!set) { c->r[31] = 0x08977838u; f_08861848(c); frame_s0_out(c); return; }
    c->r[5] = 0x29; c->r[31] = 0x08977848u; f_0886A6D4(c);
    if (c->r[2] == 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 1; c->r[31] = 0x08977868u; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 3;
    *B(c->r[16] + 7) = 3;
    c->r[5] = 0x08A902ACu;
    ARG(0) += ARG(0);
    ARG(0) += c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0));
    ARG(0) = c->r[16];
    *H(c->r[16] + 240) = (uint16_t)c->r[5];
    c->r[5] = 0x18; c->r[31] = 0x0897789Cu; f_088616EC(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089778A4u; f_0886DEC8(c);
    frame_s0_out(c);
}

/* (fighter): 0x0886469C when bit 7 of its +75 is set; else 0x08861848 until its +77 is set, then +77
 * cleared, 0x0887DD30 (fighter, 0x59), 0x0886B144 (fighter, 0x26), step 6, 0x08861848 and 0x0886E3CC
 * (9, 8) for it and its owner (+92) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08978390, by_75_469c_or_77_dd30_b144_26) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] &= 0x80;
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x089783BCu; f_0886469C(c); tail_s0_s1(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089783D8u; f_08861848(c); tail_s0_s1(c); return; }
    *B(c->r[16] + 77) = 0;
    ARG(0) = c->r[16]; c->r[5] = 0x59; c->r[31] = 0x089783ECu; f_0887DD30(c);
    ARG(0) = c->r[16]; c->r[5] = 0x26; c->r[31] = 0x089783F8u; f_0886B144(c);
    ARG(0) = 6;
    *B(c->r[16] + 7) = 6;
    ARG(0) = c->r[16]; c->r[31] = 0x08978408u; f_08861848(c);
    ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 8; c->r[31] = 0x08978418u; f_0886E3CC(c);
    ARG(0) = c->r[17]; c->r[5] = 9; c->r[6] = 8; c->r[31] = 0x08978428u; f_0886E3CC(c);
    tail_s0_s1(c);
}

/* (fighter): 0x0897C42C while its +386 is set; else steps 1, 0, 7, 0, +236 = 10, +696 and +127 cleared,
 * +235 = 1, facing (+11) from +697, its owner's (+92) +127 = 0x15, +573 = 0x19, +777 = 1, 0x088616EC
 * (fighter, 0x18) and v0 = 1 (s0 kept, 0x20 frame). */
SFA_FUNC(0897C394, by_386_c42c_or_start_16ec_18) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = *W(ARG(0) + 92);
    if (c->r[6] != 0) { c->r[31] = 0x0897C3B4u; f_0897C42C(c); frame_s0_out(c); return; }
    c->r[6] = 1;
    *B(ARG(0) + 4) = 1;
    c->r[6] = 7;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 7;
    c->r[6] = 0xA;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 236) = 0xA;
    *B(ARG(0) + 696) = 0;
    c->r[16] = 1;
    c->r[6] = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 235) = 1;
    *B(ARG(0) + 127) = 0;
    *B(ARG(0) + 11) = (uint8_t)c->r[6];
    c->r[6] = 0x15;
    *B(c->r[5] + 127) = 0x15;
    c->r[5] = 0x19;
    *B(ARG(0) + 573) = 0x19;
    *B(ARG(0) + 777) = 1;
    c->r[5] = 0x18; c->r[31] = 0x0897C418u; f_088616EC(c);
    c->r[2] = c->r[16];
    frame_s0_out(c);
}

/* (fighter): +7 one up, +832 cleared, +127 = 0xE, its owner's (+92) +127 = 0x1A, 0x0887DD30 (fighter,
 * 0x68), 0x0886E3CC (fighter, 10, 0x1E) and (owner, 10, 0x3C) and 0x088616EC (fighter, 0x3F, or 0x40
 * with +193 set) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0898B734, dd30_68_e3cc_pair_16ec_3f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 92);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 0xE;
    *W(c->r[16] + 832) = 0;
    *B(c->r[16] + 127) = 0xE;
    ARG(0) = 0x1A;
    *B(c->r[17] + 127) = 0x1A;
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0x68; c->r[31] = 0x0898B778u; f_0887DD30(c);
    ARG(0) = c->r[16]; c->r[5] = 0xA; c->r[6] = 0x1E; c->r[31] = 0x0898B788u; f_0886E3CC(c);
    ARG(0) = c->r[17]; c->r[5] = 0xA; c->r[6] = 0x3C; c->r[31] = 0x0898B798u; f_0886E3CC(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    int set = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (set) { c->r[5] = 0x40; c->r[31] = 0x0898B7C0u; f_088616EC(c); }
    else { c->r[5] = 0x3F; c->r[31] = 0x0898B7B0u; f_088616EC(c); }
    tail_s0_s1(c);
}

/* (obj): +9 cleared, +13 = 2 * +121 and +12 = -1 (0 when that is clear), placed at its owner's (+88) x
 * (+18) with y (+22) up by 0x60, +121 flipped, 0x0887C408 (owner, owner's +337, 1), +86 = 5, +148
 * cleared and 0x0887DF88 (obj, 1) (s0 kept, 0x20 frame). */
SFA_FUNC(0898E010, toggle_121_c408_df88_1) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 88);
    ARG(0) = (uint32_t)S8(c->r[16] + 121);
    *B(c->r[16] + 9) = 0;
    c->r[6] = ARG(0) << 1;
    *B(c->r[16] + 13) = (uint8_t)c->r[6];
    c->r[6] &= 0xFF;
    *W(c->r[29] + 20) = c->r[31];
    int zero = c->r[6] == 0;
    c->r[6] = 0xFFFFFFFFu;
    *B(c->r[16] + 12) = zero ? 0 : 0xFF;
    c->r[6] = (uint32_t)S16(c->r[5] + 18);
    c->r[7] = (uint32_t)S16(c->r[16] + 22);
    *H(c->r[16] + 18) = (uint16_t)c->r[6];
    c->r[6] = c->r[7] + 0x60;
    ARG(0) ^= 1;
    *H(c->r[16] + 22) = (uint16_t)c->r[6];
    *B(c->r[16] + 121) = (uint8_t)ARG(0);
    ARG(0) = c->r[5];
    c->r[5] = (uint32_t)S8(c->r[5] + 337);
    c->r[6] = 1; c->r[31] = 0x0898E07Cu; f_0887C408(c);
    ARG(0) = 5;
    *H(c->r[16] + 86) = 5;
    *W(c->r[16] + 148) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 1; c->r[31] = 0x0898E094u; f_0887DF88(c);
    frame_s0_out(c);
}

/* (obj, owner): while the owner is at steps 1, 0, 7 (+4..+6), 0x088219B0, a pending +76 cleared with x
 * (+18) moved 0xC its way (+11), and 0x088215C4; once the owner moves on, +4 one up (s0 kept, 0x20
 * frame). */
SFA_FUNC(08993610, while_owner_107_19b0_nudge_15c4) {
    c->r[29] -= 0x20;
    c->r[6] = *B(c->r[5] + 4);
    c->r[7] = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    int on = c->r[6] == c->r[7];
    if (on) {
        ARG(0) = *B(c->r[5] + 5);
        on = ARG(0) == 0;
        if (on) {
            ARG(0) = *B(c->r[5] + 6);
            c->r[5] = 7;
            on = ARG(0) == c->r[5];
        }
    }
    if (!on) {
        ARG(0) = *B(c->r[16] + 4) + 1u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        frame_s0_out(c);
        return;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08993660u; f_088219B0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) != 0) {
        c->r[5] = *B(c->r[16] + 11);
        *B(c->r[16] + 76) = 0;
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        ARG(0) += c->r[5] != 0 ? 0xC : 0xFFFFFFF4u;
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08993698u; f_088215C4(c);
    frame_s0_out(c);
}

void f_0886C2B4(Cpu *c); void f_0886BF84(Cpu *c); void f_0886DBE8(Cpu *c);

/* (obj, owner): while the owner is at steps 1, 0, 7 (+4..+6), y (+20) by +100 and +100 by +108, then +4
 * one up once bit 7 of its +75 is set, else 0x088219B0 and 0x088215C4; once the owner moves on, +4 one
 * up (s0 kept, 0x20 frame). Two copies. */
static void while_owner_107_fall_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[6] = *B(c->r[5] + 4);
    c->r[7] = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    int on = c->r[6] == c->r[7];
    if (on) {
        ARG(0) = *B(c->r[5] + 5);
        on = ARG(0) == 0;
        if (on) {
            ARG(0) = *B(c->r[5] + 6);
            c->r[5] = 7;
            on = ARG(0) == c->r[5];
        }
    }
    if (on) {
        ARG(0) = *W(c->r[16] + 20);
        c->r[5] = *W(c->r[16] + 100);
        c->r[6] = *W(c->r[16] + 108);
        ARG(0) += c->r[5];
        *W(c->r[16] + 20) = ARG(0);
        ARG(0) = c->r[5] + c->r[6];
        c->r[5] = (uint32_t)S8(c->r[16] + 75);
        *W(c->r[16] + 100) = ARG(0);
        if ((int32_t)c->r[5] >= 0) {
            ARG(0) = c->r[16]; c->r[31] = b[0]; f_088219B0(c);
            ARG(0) = c->r[16]; c->r[31] = b[1]; f_088215C4(c);
            frame_s0_out(c);
            return;
        }
    }
    ARG(0) = *B(c->r[16] + 4) + 1u;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    frame_s0_out(c);
}
SFA_FUNC(089936A8, while_owner_107_fall_a) {
    static const uint32_t b[2] = { 0x08993728u, 0x08993730u };
    while_owner_107_fall_at(c, b);
}
SFA_FUNC(089999C4, while_owner_107_fall_b) {
    static const uint32_t b[2] = { 0x08999A44u, 0x08999A4Cu };
    while_owner_107_fall_at(c, b);
}

/* (fighter): v0 = 1 when 0x0886C2B4 (in the air, +73 set; +236 = 3) or 0x0886BF84 (on the ground; +236 =
 * 2 and facing (+11) from +697) says so; then steps 1, 0, 7, 0, +235 = 1 and 0x0886DBE8 (s0, s1 kept,
 * 0x20 frame). */
SFA_FUNC(089AB068, try_start_7_by_air_dbe8) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 73);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089AB090u; f_0886C2B4(c);
        int no = c->r[2] == 0;
        ARG(0) = 3;
        if (!no) {
            c->r[17] = 1;
            *B(c->r[16] + 236) = 3;
        }
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x089AB0ACu; f_0886BF84(c);
        int no = c->r[2] == 0;
        ARG(0) = 2;
        if (!no) {
            c->r[5] = (uint32_t)S8(c->r[16] + 697);
            *B(c->r[16] + 236) = 2;
            c->r[17] = 1;
            *B(c->r[16] + 11) = (uint8_t)c->r[5];
        }
    }
    int none = c->r[17] == 0;
    ARG(0) = 1;
    if (!none) {
        *B(c->r[16] + 4) = 1;
        ARG(0) = 7;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 7;
        ARG(0) = 1;
        *B(c->r[16] + 7) = 0;
        *B(c->r[16] + 235) = 1;
        ARG(0) = c->r[16]; c->r[31] = 0x089AB0F0u; f_0886DBE8(c);
    }
    c->r[2] = c->r[17];
    tail_s0_s1(c);
}

/* (fighter): +543 = 2; once +96 is below zero, step 4; until then (in the air, +73 = 1, y +20 by +100
 * and +100 by +108 while its +77 is clear) x (+16) by +96 its way (+11) and +96 by +104; then 0x08861848
 * (0x20 frame). As 0x088F459C. */
static void drift_until_96_step_4_at(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 96);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 543) = 2;
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = 4;
        *B(ARG(0) + 7) = 4;
    } else {
        c->r[7] = (uint32_t)S8(ARG(0) + 77);
        c->r[6] = *W(ARG(0) + 16);
        if (c->r[7] == 0) {
            c->r[7] = *W(ARG(0) + 20);
            c->r[8] = 1;
            c->r[9] = *W(ARG(0) + 100);
            *B(ARG(0) + 73) = 1;
            c->r[8] = *W(ARG(0) + 108);
            c->r[7] += c->r[9];
            *W(ARG(0) + 20) = c->r[7];
            c->r[7] = c->r[9] + c->r[8];
            *W(ARG(0) + 100) = c->r[7];
        }
        c->r[7] = *B(ARG(0) + 11);
        c->r[6] = c->r[7] == 0 ? c->r[6] - c->r[5] : c->r[6] + c->r[5];
        *W(ARG(0) + 16) = c->r[6];
        c->r[6] = *W(ARG(0) + 104);
        c->r[5] += c->r[6];
        *W(ARG(0) + 96) = c->r[5];
    }
    c->r[31] = back; f_08861848(c);
    frame_out(c);
}
SFA_FUNC(089AC810, drift_until_96_step_4_c) { drift_until_96_step_4_at(c, 0x089AC894u); }

/* (fighter): x (+16) by +96, y (+20) by +100 and +100 by +108; once +100 runs below zero, +7 one up,
 * +100, +104, +96 cleared, +108 = -0x9000 and 0x088616EC (fighter, 0x3D); until then 0x08861848; then
 * 0x0886DDCC (s0 kept, 0x20 frame). As 0x088FB0E0. */
static void arc_until_100_16ec_3d_ddcc_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = *W(ARG(0) + 20);
    c->r[5] += c->r[6];
    c->r[6] = *W(ARG(0) + 100);
    *W(ARG(0) + 16) = c->r[5];
    c->r[5] = *W(ARG(0) + 108);
    c->r[7] += c->r[6];
    *W(ARG(0) + 20) = c->r[7];
    c->r[5] = c->r[6] + c->r[5];
    *W(ARG(0) + 100) = c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; c->r[31] = b[1]; f_08861848(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        *W(c->r[16] + 100) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 96) = 0;
        ARG(0) = 0xFFFF7000u;
        *W(c->r[16] + 108) = 0xFFFF7000u;
        ARG(0) = c->r[16];
        c->r[5] = 0x3D; c->r[31] = b[0]; f_088616EC(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b[2]; f_0886DDCC(c);
    frame_s0_out(c);
}
SFA_FUNC(089AE468, arc_until_100_16ec_3d_ddcc_b) {
    static const uint32_t b[3] = { 0x089AE4D8u, 0x089AE4E8u, 0x089AE4F0u };
    arc_until_100_16ec_3d_ddcc_at(c, b);
}

/* (fighter): y (+20) by +100, x (+16) by +96 and +100 by +108; once y (+22) is below its floor (+132),
 * it stands on it, the byte at 0x092E124B = 0x18, step 5 and +96 = 0x60000 (negated when its +11 is
 * set); then 0x08861848 (0x20 frame). As 0x088FBA00. */
static void arc_below_floor_step_5_slide_at(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 20);
    c->r[6] = *W(ARG(0) + 16);
    c->r[7] = *W(ARG(0) + 100);
    c->r[8] = *W(ARG(0) + 96);
    c->r[5] += c->r[7];
    c->r[6] += c->r[8];
    *W(ARG(0) + 20) = c->r[5];
    *W(ARG(0) + 16) = c->r[6];
    c->r[5] = *W(ARG(0) + 108);
    c->r[6] = (uint32_t)S16(ARG(0) + 22);
    c->r[7] += c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 132);
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] = (int32_t)c->r[6] < (int32_t)c->r[5];
    *W(ARG(0) + 100) = c->r[7];
    if (c->r[6] != 0) {
        *H(ARG(0) + 22) = (uint16_t)c->r[5];
        c->r[6] = 0x092E0000u;
        *H(ARG(0) + 20) = 0;
        c->r[5] = 0x18;
        c->r[6] += 0x1228;
        *B(c->r[6] + 35) = 0x18;
        c->r[5] = 5;
        *B(ARG(0) + 7) = 5;
        c->r[5] = 0x60000;
        c->r[6] = *B(ARG(0) + 11);
        *W(ARG(0) + 96) = 0x60000;
        if (c->r[6] != 0) {
            c->r[5] = 0 - *W(ARG(0) + 96);
            *W(ARG(0) + 96) = c->r[5];
        }
    }
    c->r[31] = back; f_08861848(c);
    frame_out(c);
}
SFA_FUNC(089AEE1C, arc_below_floor_step_5_slide_b) { arc_below_floor_step_5_slide_at(c, 0x089AEEA4u); }

void f_088D3A64(Cpu *c); void f_088D35D0(Cpu *c); void f_088D36D0(Cpu *c); void f_088D2DBC(Cpu *c);
void f_088D3960(Cpu *c); void f_0886BB1C(Cpu *c); void f_0886AE04(Cpu *c);

/* (fighter): +7 one up, +123 and +10 cleared, +260 the byte for its +194 at 0x08AA3CC0, 0x0887C408
 * (fighter, +337, 0x208 + +194), 0x0886CA2C (fighter, 2), 0x08837098, +262 = 1, +83 = 0x18 and
 * 0x088616EC (fighter, 0x17 + +194) (s0 kept, 0x20 frame). As 0x08959440 with another table. */
SFA_FUNC(089B1794, start_260_by_194_c408_ca2c_16ec_17_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 0x08AA0000u;
    *B(c->r[16] + 123) = 0;
    ARG(0) += 0x3CC0;
    *B(c->r[16] + 10) = 0;
    ARG(0) = c->r[6] + ARG(0);
    ARG(0) = (uint32_t)S8(ARG(0));
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    *B(c->r[16] + 260) = (uint8_t)ARG(0);
    c->r[6] += 0x208;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089B17E0u; f_0887C408(c);
    ARG(0) = c->r[16]; c->r[5] = 2; c->r[31] = 0x089B17ECu; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089B17F4u; f_08837098(c);
    ARG(0) = 1;
    *B(c->r[16] + 262) = 1;
    ARG(0) = c->r[16] + 0x53;
    c->r[5] = 0x18;
    *B(ARG(0)) = 0x18;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x17) & 0xFFFF; c->r[31] = 0x089B1820u; f_088616EC(c);
    frame_s0_out(c);
}

/* The end of a routine with s0, s1 kept in a 0x20 frame (s0 a fighter, a1 a kind): 0x088D3A64 (s0, n)
 * with n 8 or 9 (by +508 below 48) for kinds 0, 1; for kind 2 0xA while +508 is below 42, else step 2,
 * +96 = 0x80000 its way (+11), +104 cleared and 0xB; otherwise 0. */
SFA_FUNC(089B8E4C, tail_3a64_by_kind_508) {
    ARG(0) = (int32_t)c->r[5] < 2;
    int low = ARG(0) != 0;
    ARG(0) = (int32_t)c->r[5] < 3;
    if (low) {
        c->r[5] = (uint32_t)S16(c->r[16] + 508);
        ARG(0) = 9;
        c->r[5] = (int32_t)c->r[5] < 48;
        if (c->r[5] != 0) ARG(0) = 8;
        c->r[5] = ARG(0);
    } else if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 508);
        ARG(0) = (int32_t)ARG(0) < 42;
        int near = ARG(0) != 0;
        ARG(0) = 2;
        if (near) {
            ARG(0) = 0xA;
        } else {
            *B(c->r[16] + 7) = 2;
            ARG(0) = 0x80000;
            *W(c->r[16] + 96) = 0x80000;
            ARG(0) = *B(c->r[16] + 11);
            *W(c->r[16] + 104) = 0;
            if (ARG(0) == 0) {
                ARG(0) = 0 - *W(c->r[16] + 96);
                *W(c->r[16] + 96) = ARG(0);
            }
            ARG(0) = 0xB;
        }
        c->r[5] = ARG(0);
    } else {
        c->r[5] = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089B8EECu; f_088D3A64(c);
    tail_s0_s1(c);
}

/* (fighter): when 0x0886AE04 (fighter, 0x68) says so, +7 one up, turned round (+11), its speeds set (+96
 * 0x40000, negated when it now faces right; +104 0, +100 0x40000, +108 -0x8000) and 0x088616EC (fighter,
 * 0x49); else step 5 and 0x088616EC (fighter, 0x47) (s0 kept, 0x20 frame). */
SFA_FUNC(089BDAAC, ae04_68_turn_hop_16ec_49) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0x68; c->r[31] = 0x089BDAC4u; f_0886AE04(c);
    int yes = c->r[2] != 0;
    ARG(0) = 5;
    if (!yes) {
        *B(c->r[16] + 7) = 5;
        ARG(0) = c->r[16];
        c->r[5] = 0x47; c->r[31] = 0x089BDADCu; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) += 1;
    c->r[5] ^= 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    ARG(0) = 0x40000;
    *W(c->r[16] + 96) = 0x40000;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 100) = 0x40000;
    c->r[5] = 0xFFFF8000u;
    ARG(0) = *B(c->r[16] + 11);
    *W(c->r[16] + 108) = 0xFFFF8000u;
    if (ARG(0) != 0) {
        ARG(0) = 0 - *W(c->r[16] + 96);
        *W(c->r[16] + 96) = ARG(0);
    }
    ARG(0) = c->r[16];
    c->r[5] = 0x49; c->r[31] = 0x089BDB34u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): 0x088D3EC0; when its +77 is 1, +77 = -1 and 0x0886B144 (fighter, 0x68); then unless its +76
 * is set, +7 one up, in the air (+73 = 1) and its speeds set (+96 0x30000 its way, +11; +104 0, +100
 * 0x40000, +108 -0x6000) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089BDBF4, f3ec0_77_b144_68_leap) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089BDC0Cu; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[17] = 1;
    int one = ARG(0) == c->r[17];
    ARG(0) = 0xFFFFFFFFu;
    if (one) {
        *B(c->r[16] + 77) = 0xFF;
        ARG(0) = c->r[16];
        c->r[5] = 0x68; c->r[31] = 0x089BDC2Cu; f_0886B144(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = (uint8_t)c->r[17];
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 96) = 0x30000;
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0x40000;
        *W(c->r[16] + 100) = 0x40000;
        c->r[5] = 0xFFFFA000u;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 108) = 0xFFFFA000u;
        if (ARG(0) == 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
    }
    tail_s0_s1(c);
}

/* (fighter): 0x08862004; when 0x088D35D0 answers 1, +73 cleared, +7 one up, 0x088D36D0, 0x088616EC
 * (fighter, 0x19 + +194), 0x088D2DBC and 0x088D3960 (fighter, 0, 0); else, once bit 7 of its +75 is
 * set, +96 = 0x40000 its way (+11) and +104 cleared, and 0x088D3EC0 (s0 kept, 0x20 frame). */
SFA_FUNC(089C20B0, f35d0_land_16ec_19_or_slide) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089C20C4u; f_08862004(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089C20CCu; f_088D35D0(c);
    ARG(0) = 1;
    if (c->r[2] == ARG(0)) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x089C20F0u; f_088D36D0(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] += 0x19; c->r[31] = 0x089C2100u; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089C2108u; f_088D2DBC(c);
        ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0; c->r[31] = 0x089C2118u; f_088D3960(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    int clear = (int32_t)ARG(0) >= 0;
    ARG(0) = 0x40000;
    if (!clear) {
        *W(c->r[16] + 96) = 0x40000;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 104) = 0;
        if (ARG(0) == 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089C214Cu; f_088D3EC0(c);
    frame_s0_out(c);
}

/* (fighter): 0x088D3EC0; 0x0886469C when bit 7 of its +75 is set; else (with +373 clear and +77 set)
 * when bit 6 of its +836 (cleared after) or of its +760 is set, step 1, +123 cleared and 0x08861674
 * (fighter, 0x1E); then when 0x0886BB1C says so, +7 cleared and +567 = -1 (s0 kept, 0x20 frame). */
SFA_FUNC(089C6838, f3ec0_by_836_760_1674_1e_bb1c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089C684Cu; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = 0x089C6860u; f_0886469C(c); frame_s0_out(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) {
            ARG(0) = *W(c->r[16] + 836);
            int none = ARG(0) == 0;
            ARG(0) &= 0xFFFF;
            if (!none) {
                *W(c->r[16] + 836) = 0;
                ARG(0) &= 0x40;
            } else {
                ARG(0) = *H(c->r[16] + 760) & 0x40;
            }
            int set = ARG(0) != 0;
            ARG(0) = 1;
            if (set) {
                *B(c->r[16] + 7) = 1;
                *B(c->r[16] + 123) = 0;
                ARG(0) = c->r[16];
                c->r[5] = 0x1E; c->r[31] = 0x089C68B8u; f_08861674(c);
            }
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089C68C0u; f_0886BB1C(c);
    int no = c->r[2] == 0;
    ARG(0) = 0xFFFFFFFFu;
    if (!no) {
        *B(c->r[16] + 7) = 0;
        *B(c->r[16] + 567) = 0xFF;
    }
    frame_s0_out(c);
}

void f_089CEF04(Cpu *c); void f_08821A64(Cpu *c);

/* (menu): once only (+128 clear), +128 and +93 = 1, +2 and +3 cleared, +55 = 7, +56 = 9, +136 = 0x80,
 * +6, +12, +24 cleared, +10 = 0x100, +14 = 0x180, +26 = 0x100 and the rows at +36, +42, +48 cleared
 * (leaf). */
SFA_FUNC(088437A8, menu_open_once_rows_clear) {
    c->r[5] = *B(ARG(0) + 128);
    int done = c->r[5] != 0;
    c->r[5] += 1;
    if (done) return;
    c->r[6] = 1;
    *B(ARG(0) + 128) = (uint8_t)c->r[5];
    *B(ARG(0) + 93) = 1;
    c->r[5] = 7;
    *B(ARG(0) + 2) = 0;
    c->r[6] = 9;
    *B(ARG(0) + 55) = 7;
    c->r[5] = 0x80;
    *B(ARG(0) + 56) = 9;
    *B(ARG(0) + 136) = 0x80;
    *B(ARG(0) + 3) = 0;
    c->r[5] = 0x100;
    *H(ARG(0) + 6) = 0;
    *H(ARG(0) + 10) = 0x100;
    *H(ARG(0) + 12) = 0;
    c->r[6] = 0x180;
    *H(ARG(0) + 24) = 0;
    *H(ARG(0) + 14) = 0x180;
    *H(ARG(0) + 26) = 0x100;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 36 + k) = 0;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 42 + k) = 0;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 48 + k) = 0;
}

/* (angle, r): v0 = r * the sine for the low five bits of angle (a quarter-wave of halves at 0x08AB5FAA,
 * mirrored) / 0xFFFF, negated for the second half-turn (leaf). */
SFA_FUNC(089CB5B4, sine_by_angle_5faa) {
    ARG(0) &= 0xFF;
    ARG(0) &= 0x1F;
    c->r[6] = (int32_t)ARG(0) < 9;
    int q0 = c->r[6] != 0;
    c->r[6] = (int32_t)ARG(0) < 17;
    if (q0) {
        c->r[6] = (uint32_t)(int32_t)(int8_t)ARG(0);
    } else {
        int q1 = c->r[6] != 0;
        c->r[6] = (int32_t)ARG(0) < 25;
        if (q1) {
            c->r[6] = 0x10 - ARG(0);
            c->r[6] = (uint32_t)(int32_t)(int8_t)c->r[6];
        } else {
            int q2 = c->r[6] != 0;
            c->r[6] = 0x20;
            if (q2) {
                c->r[6] = ARG(0) & 0xF;
            } else {
                c->r[6] = c->r[6] - ARG(0);
                c->r[6] = (uint32_t)(int32_t)(int8_t)c->r[6];
            }
        }
    }
    c->r[7] = 0x08AB5FAAu;
    c->r[6] += c->r[6];
    c->r[6] += c->r[7];
    c->r[6] = *H(c->r[6]);
    c->r[7] = 0xFFFF;
    { int64_t m = (int64_t)(int32_t)c->r[6] * (int32_t)c->r[5]; c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
    c->r[5] = c->lo;
    DIV(c, c->r[5], c->r[7]);
    ARG(0) = (int32_t)ARG(0) < 16;
    c->r[2] = c->lo;
    if (ARG(0) == 0) c->r[2] = 0 - c->r[2];
}

/* (obj, rec): at its first step (+5), once the rec's +2 reaches its +120, step 1 and +78 cleared; at its
 * second, y (+20) by +100 and with bit 1 of +78 step 2, +100 and +108 from +96 and +104 and +88 = -+96;
 * then 0x088215C4 (0x20 frame). */
SFA_FUNC(089CE00C, by_120_start_then_rise) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 5);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == 0) {
        c->r[7] = *B(ARG(0) + 120) & 0xFF;
        c->r[5] = (uint32_t)S16(c->r[5] + 2);
        c->r[7] <<= 16;
        c->r[7] = (uint32_t)((int32_t)c->r[7] >> 16);
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[7];
        int before = c->r[5] != 0;
        c->r[5] = c->r[6] + 1;
        if (!before) {
            *B(ARG(0) + 5) = (uint8_t)c->r[5];
            *B(ARG(0) + 78) = 0;
        }
    } else {
        c->r[5] = 1;
        if (c->r[6] == c->r[5]) {
            c->r[5] = *W(ARG(0) + 20);
            c->r[7] = *W(ARG(0) + 100);
            c->r[8] = (uint32_t)S8(ARG(0) + 78);
            c->r[5] += c->r[7];
            *W(ARG(0) + 20) = c->r[5];
            c->r[5] = c->r[8] & 2;
            int clear = c->r[5] == 0;
            c->r[5] = c->r[6] + 1;
            if (!clear) {
                c->r[6] = *W(ARG(0) + 96);
                *B(ARG(0) + 5) = (uint8_t)c->r[5];
                c->r[5] = *W(ARG(0) + 104);
                *W(ARG(0) + 100) = c->r[6];
                *W(ARG(0) + 108) = c->r[5];
                c->r[5] = 0 - c->r[6];
                c->r[6] = ARG(0) + 0x58;
                *W(c->r[6]) = c->r[5];
            }
        }
    }
    c->r[31] = 0x089CE09Cu; f_088215C4(c);
    frame_out(c);
}

/* (obj, rec): at its first step (+5) step 1 and 0x089CEF04 (obj, 0x60); at its second, once the rec's +2
 * reaches its +120, step 2 and +112 = -0x1000; at its third step 3; then 0x088215C4 (s0 kept, 0x20
 * frame). */
SFA_FUNC(089CE430, steps_ef04_by_120_112) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    c->r[6] = (int32_t)ARG(0) < 2;
    if (c->r[6] == 0) {
        c->r[5] = (int32_t)ARG(0) < 3;
        int two = c->r[5] != 0;
        ARG(0) += 1;
        if (two) *B(c->r[16] + 5) = (uint8_t)ARG(0);
    } else if ((int32_t)ARG(0) >= 0) {
        if ((int32_t)ARG(0) > 0) {
            c->r[6] = *B(c->r[16] + 120);
            c->r[5] = (uint32_t)S16(c->r[5] + 2);
            c->r[6] &= 0xFF;
            c->r[6] <<= 16;
            c->r[6] = (uint32_t)((int32_t)c->r[6] >> 16);
            c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
            int before = c->r[5] != 0;
            ARG(0) += 1;
            if (!before) {
                c->r[5] = 0xFFFFF000u;
                *B(c->r[16] + 5) = (uint8_t)ARG(0);
                *H(c->r[16] + 112) = 0xF000;
            }
        } else {
            ARG(0) += 1;
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x60; c->r[31] = 0x089CE474u; f_089CEF04(c);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089CE4C8u; f_088215C4(c);
    frame_s0_out(c);
}

/* (obj, k): +86 from the fighter whose +338 matches its +73 (0x092E4338, else 0x092E3EA0, else for
 * +73 10 the first), +164 = 1 and 0x08821A64 (obj, the k'th script of the list at 0x09358CF0) (0x20
 * frame). */
SFA_FUNC(089DD448, look_by_73_1a64_by_k) {
    c->r[29] -= 0x20;
    c->r[7] = c->r[5] & 0xFFFF;
    c->r[5] = 0x092E4338u;
    c->r[6] = (uint32_t)S8(ARG(0) + 73);
    c->r[8] = (uint32_t)S8(c->r[5] + 338);
    *W(c->r[29] + 16) = c->r[31];
    int first = c->r[6] == c->r[8];
    c->r[8] = 0x092E0000u;
    if (first) {
        c->r[5] = *H(c->r[5] + 86);
        *H(ARG(0) + 86) = (uint16_t)c->r[5];
    } else {
        c->r[9] = c->r[6];
        c->r[8] += 0x3EA0;
        c->r[6] = (uint32_t)S8(c->r[8] + 338);
        int second = c->r[9] == c->r[6];
        c->r[9] = 0xA;
        if (second) {
            c->r[5] = *H(c->r[8] + 86);
            *H(ARG(0) + 86) = (uint16_t)c->r[5];
        } else if (c->r[6] != c->r[9]) {
            c->r[5] = *H(c->r[8] + 86);
            *H(ARG(0) + 86) = (uint16_t)c->r[5];
        } else {
            c->r[5] = *H(c->r[5] + 86);
            *H(ARG(0) + 86) = (uint16_t)c->r[5];
        }
    }
    c->r[5] = 1;
    c->r[6] = 0x09358BE0u;
    *W(ARG(0) + 164) = 1;
    c->r[6] = *W(c->r[6] + 272);
    c->r[5] = c->r[7] << 2;
    c->r[5] = c->r[6] + c->r[5];
    c->r[5] = *W(c->r[5]); c->r[31] = 0x089DD4D4u; f_08821A64(c);
    frame_out(c);
}

/* (obj): its count at +82 one down while set; it rides its owner (+88): facing (+11) the owner's, x (+16)
 * and y (+20) the owner's whole parts plus +112 (its way) and +114 and the pair of words for the count
 * at 0x08AB6E1C (leaf). */
SFA_FUNC(089DD960, ride_owner_by_count_82) {
    c->r[6] = ARG(0) + 0x52;
    c->r[7] = *B(c->r[6]);
    c->r[7] <<= 24;
    c->r[7] = (uint32_t)((int32_t)c->r[7] >> 24);
    c->r[5] = *W(ARG(0) + 88);
    if (c->r[7] != 0) {
        c->r[7] -= 1;
        *B(c->r[6]) = (uint8_t)c->r[7];
    }
    c->r[6] = c->r[7] << 1;
    c->r[7] = c->r[6] << 2;
    c->r[6] = 0x08AB6E1Cu;
    c->r[8] = *B(c->r[5] + 11);
    c->r[7] += c->r[6];
    *B(ARG(0) + 11) = (uint8_t)c->r[8];
    c->r[6] = (uint32_t)S16(ARG(0) + 112);
    if (c->r[8] != 0) c->r[6] = 0 - c->r[6];
    c->r[8] = *W(c->r[5] + 16);
    c->r[9] = 0xFFFF0000u;
    c->r[8] &= c->r[9];
    c->r[6] <<= 16;
    c->r[10] = *W(c->r[7]);
    c->r[6] = c->r[8] + c->r[6];
    c->r[6] += c->r[10];
    *W(ARG(0) + 16) = c->r[6];
    c->r[5] = *W(c->r[5] + 20);
    c->r[6] = (uint32_t)S16(ARG(0) + 114);
    c->r[5] &= c->r[9];
    c->r[6] <<= 16;
    c->r[7] = *W(c->r[7] + 4);
    c->r[5] += c->r[6];
    c->r[5] += c->r[7];
    *W(ARG(0) + 20) = c->r[5];
}

void f_0880AEA8(Cpu *c);

/* (side): the two players' +386 + 1 written to the bytes at 0x08B0264C and 0x08B0264D (swapped by bit 0
 * of the byte at 0x08E75945), then the byte at 0x08A13864 for the side's one stored at 0x0950FF6C (side
 * 0) or 0x0950FF6D (leaf). */
SFA_FUNC(0884A158, set_sides_by_386_3864) {
    c->r[10] = ARG(0) & 0xFF;
    ARG(0) = 0x08E75910u;
    ARG(0) = (uint32_t)S8(ARG(0) + 53);
    c->r[5] = 0x092E3EA0u;
    c->r[11] = ARG(0) & 1;
    ARG(0) = 0x092E4338u;
    c->r[8] = (uint32_t)S8(c->r[5] + 386);
    c->r[6] = (uint32_t)S8(ARG(0) + 386);
    c->r[9] = 0x0950FF60u;
    ARG(0) = 0x08A13864u;
    c->r[8] += 1;
    c->r[6] += 1;
    c->r[7] = 0x08B00000u;
    c->r[5] = 0x08B00000u;
    if (c->r[11] != 0) {
        *B(c->r[7] + 9804) = (uint8_t)c->r[8];
        *B(c->r[5] + 9805) = (uint8_t)c->r[6];
    } else {
        *B(c->r[7] + 9804) = (uint8_t)c->r[6];
        *B(c->r[5] + 9805) = (uint8_t)c->r[8];
    }
    if (c->r[10] != 0) {
        c->r[5] = *B(c->r[5] + 9805);
        ARG(0) = c->r[5] + ARG(0);
        ARG(0) = *B(ARG(0));
        *B(c->r[9] + 13) = (uint8_t)ARG(0);
    } else {
        c->r[5] = *B(c->r[7] + 9804);
        ARG(0) = c->r[5] + ARG(0);
        ARG(0) = *B(ARG(0));
        *B(c->r[9] + 12) = (uint8_t)ARG(0);
    }
}

/* (fighter): v0 = 1 when the 8-entry row for its +508 + 0x10 (below 257) and its height gap to its owner
 * (+92, below 128) at 0x08A1BF94 names a record (not 0xFF); then +192..+194 and +290 from that 4-byte
 * record at 0x08A1BD98; else v0 = 0 (leaf). */
SFA_FUNC(0886CCC0, pick_192_by_508_height) {
    c->r[5] = *W(ARG(0) + 92);
    c->r[6] = (uint32_t)S16(ARG(0) + 22);
    c->r[7] = (uint32_t)S16(c->r[5] + 22);
    c->r[5] = (uint32_t)S16(ARG(0) + 508);
    c->r[6] -= c->r[7];
    if ((int32_t)c->r[6] < 0) c->r[6] = 0 - c->r[6];
    c->r[5] += 0x10;
    c->r[7] = (int32_t)c->r[5] < 257;
    int ok = c->r[7] != 0;
    c->r[7] = (int32_t)c->r[6] < 128;
    if (!ok) { c->r[2] = 0; return; }
    ok = c->r[7] != 0;
    c->r[6] = (uint32_t)((int32_t)c->r[6] >> 4);
    if (!ok) { c->r[2] = 0; return; }
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> 5);
    c->r[6] <<= 2;
    c->r[5] += c->r[6];
    c->r[6] = 0x08A1BF94u;
    c->r[6] = c->r[5] + c->r[6];
    c->r[6] = *B(c->r[6]);
    c->r[5] = 0xFF;
    int none = c->r[6] == c->r[5];
    c->r[5] = c->r[6] << 2;
    if (none) { c->r[2] = 0; return; }
    c->r[6] = 0x08A1BD98u;
    c->r[5] += c->r[6];
    c->r[6] = *B(c->r[5]);
    *B(ARG(0) + 192) = (uint8_t)c->r[6];
    c->r[6] = *B(c->r[5] + 1);
    *B(ARG(0) + 193) = (uint8_t)c->r[6];
    c->r[6] = *B(c->r[5] + 2);
    c->r[2] = 1;
    *B(ARG(0) + 194) = (uint8_t)c->r[6];
    c->r[5] = *B(c->r[5] + 3) & 0xFF;
    *H(ARG(0) + 290) = (uint16_t)c->r[5];
}

/* (fighter, look): unless its +657 is look, 0x0880AEA8 (0, its sheet (+416 +132) + off, 0, +13, 1) and
 * (.., +13 + 1, 1), then (0, the sheet, 0, +13 + 2, 1) (s0..s2 kept, 0x30 frame). Two copies. */
static void draw_three_aea8_at(Cpu *c, uint32_t off, const uint32_t *b) {
    c->r[29] -= 0x30;
    c->r[6] = *W(ARG(0) + 416);
    *W(c->r[29] + 36) = c->r[17];
    c->r[17] = *W(c->r[6] + 132);
    c->r[5] <<= 24;
    c->r[6] = (uint32_t)S8(ARG(0) + 657);
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> 24);
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 40) = c->r[18];
    *W(c->r[29] + 44) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[6] != c->r[5]) {
        c->r[18] = c->r[17] + off;
        c->r[7] = *B(c->r[16] + 13);
        ARG(0) = 0;
        c->r[5] = c->r[18];
        c->r[6] = 0;
        c->r[8] = 1; c->r[31] = b[0]; f_0880AEA8(c);
        c->r[7] = *B(c->r[16] + 13);
        ARG(0) = 0;
        c->r[7] += 1;
        c->r[5] = c->r[18];
        c->r[6] = 0;
        c->r[8] = 1; c->r[31] = b[1]; f_0880AEA8(c);
        c->r[7] = *B(c->r[16] + 13);
        ARG(0) = 0;
        c->r[7] += 2;
        c->r[5] = c->r[17];
        c->r[6] = 0;
        c->r[8] = 1; c->r[31] = b[2]; f_0880AEA8(c);
    }
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}
SFA_FUNC(0886FFC8, draw_three_aea8_520) {
    static const uint32_t b[3] = { 0x08870014u, 0x08870030u, 0x0887004Cu };
    draw_three_aea8_at(c, 0x520, b);
}
SFA_FUNC(08870064, draw_three_aea8_540) {
    static const uint32_t b[3] = { 0x088700B0u, 0x088700CCu, 0x088700E8u };
    draw_three_aea8_at(c, 0x540, b);
}

/* (obj): +4 one up, +1 = 1, +148 = 10, +164, +13, +12, +38, +14, +11, +9 cleared, +24 = 7, +72 and +168
 * = 1, +84 the half for its +78 at 0x08A3CD58, x (+18) the half for it at 0x08A3D2B0 and y (+22) = 0x30
 * (leaf). */
SFA_FUNC(088D12E0, start_label_by_78) {
    c->r[5] = *B(ARG(0) + 4);
    c->r[7] = 1;
    c->r[5] += 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    c->r[5] = 0xA;
    *B(ARG(0) + 1) = 1;
    *W(ARG(0) + 148) = 0xA;
    c->r[6] = 0;
    *W(ARG(0) + 164) = 0;
    *B(ARG(0) + 13) = 0;
    c->r[5] = 0;
    *B(ARG(0) + 12) = 0;
    *H(ARG(0) + 38) = 0;
    *B(ARG(0) + 14) = 0;
    *B(ARG(0) + 11) = 0;
    *B(ARG(0) + 9) = 0;
    c->r[6] = 7;
    c->r[7] = (uint32_t)S8(ARG(0) + 78);
    c->r[5] = 1;
    *H(ARG(0) + 24) = 7;
    *B(ARG(0) + 72) = 1;
    *B(ARG(0) + 168) = 1;
    c->r[6] = 0x08A3CD58u;
    c->r[5] = c->r[7] + c->r[7];
    c->r[6] = c->r[5] + c->r[6];
    c->r[6] = (uint32_t)S16(c->r[6]);
    c->r[7] = 0x08A40000u;
    *H(ARG(0) + 84) = (uint16_t)c->r[6];
    c->r[6] = c->r[7] - 0x2D50;
    c->r[5] += c->r[6];
    c->r[5] = *H(c->r[5]);
    c->r[6] = 0x30;
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    *H(ARG(0) + 22) = 0x30;
}

/* (menu): +128 one up, +3 cleared, +55 = 7, +6 = 0xC0, +10 = 0x50, +12 = -0x70, +24 = 0x14, +14 = 0xF0,
 * +26 = 0x24, +56 = 10, +136 = 0xA0, the rows at +36 and +42 cleared and at +48 set to 0xE0 (leaf). */
SFA_FUNC(088D1598, menu_rows_e0_c0_50) {
    c->r[5] = *B(ARG(0) + 128);
    c->r[6] = 7;
    c->r[5] += 1;
    *B(ARG(0) + 128) = (uint8_t)c->r[5];
    *B(ARG(0) + 3) = 0;
    c->r[5] = 0xC0;
    *B(ARG(0) + 55) = 7;
    c->r[6] = 0x50;
    *H(ARG(0) + 6) = 0xC0;
    c->r[5] = 0xFFFFFF90u;
    *H(ARG(0) + 10) = 0x50;
    c->r[6] = 0x14;
    *H(ARG(0) + 12) = 0xFF90;
    c->r[5] = 0xF0;
    *H(ARG(0) + 24) = 0x14;
    c->r[6] = 0x24;
    *H(ARG(0) + 14) = 0xF0;
    c->r[5] = 0xA;
    *H(ARG(0) + 26) = 0x24;
    c->r[6] = 0xA0;
    *B(ARG(0) + 56) = 0xA;
    *B(ARG(0) + 136) = 0xA0;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 42 + k) = 0;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 36 + k) = 0;
    c->r[5] = 0xE0;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 48 + k) = 0xE0;
}

void f_0887E84C(Cpu *c); void f_08863A50(Cpu *c); void f_0891CDFC(Cpu *c); void f_0887FD2C(Cpu *c);
void f_0892926C(Cpu *c); void f_0892EF20(Cpu *c); void f_088768F0(Cpu *c); void f_0886E294(Cpu *c);

/* The end of a routine with s0..s3 kept in a 0x30 frame (s0 a rec): a new object 0x08822EAC (0x92, 1)
 * placed at (0xC0, 0x28) with the rec's fighter (+112) as its owner (+88) and its +12, +13, +171; the
 * rec's +43 cleared and +68 the byte after the fighter's +386 at 0x08A3D330, then 0x0887E84C
 * (0x092E3EA0). */
SFA_FUNC(088D253C, tail_spawn_92_e84c) {
    ARG(0) = 0x92;
    c->r[5] = 1; c->r[31] = 0x088D2548u; f_08822EAC(c);
    c->r[18] = 0x08A40000u;
    c->r[17] = 0x092E0000u;
    ARG(0) = c->r[2];
    c->r[5] = *W(c->r[16] + 112);
    c->r[18] -= 0x2CD0;
    c->r[17] += 0x3EA0;
    if (ARG(0) != 0) {
        c->r[6] = (uint32_t)S8(c->r[5] + 12);
        c->r[7] = 0xC00000;
        *B(ARG(0) + 12) = (uint8_t)c->r[6];
        c->r[6] = *B(c->r[5] + 13);
        *B(ARG(0) + 13) = (uint8_t)c->r[6];
        c->r[6] = (uint32_t)S8(c->r[5] + 171);
        *W(ARG(0) + 16) = 0xC00000;
        *B(ARG(0) + 171) = (uint8_t)c->r[6];
        c->r[6] = 0x280000;
        *W(ARG(0) + 20) = 0x280000;
        *W(ARG(0) + 88) = c->r[5];
        c->r[5] = *W(c->r[16] + 112);
    }
    ARG(0) = (uint32_t)S8(c->r[5] + 386);
    *B(c->r[16] + 43) = 0;
    ARG(0) += c->r[18];
    c->r[5] = (uint32_t)S8(ARG(0) + 1);
    ARG(0) = c->r[17];
    *B(c->r[16] + 68) = (uint8_t)c->r[5]; c->r[31] = 0x088D25B0u; f_0887E84C(c);
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (fighter): step 3, +192 = 2, +235 = 1, 0x08863A50, +502 = 1 (cleared with 0x0886CA2C (fighter, +194)
 * unless its +540 is set) and 0x08861674 (fighter, 0x18 (0x12 when its +78 is clear), 3 more with +193,
 * plus +194) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08918AA4, step_3_3a50_by_540_1674_by_78) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 3;
    c->r[5] = 2;
    *B(c->r[16] + 7) = 3;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 192) = 2;
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08918AD8u; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 540);
    *B(c->r[16] + 502) = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    if (c->r[5] == 0) {
        c->r[5] = ARG(0);
        *B(c->r[16] + 502) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x08918AF8u; f_0886CA2C(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 78);
    c->r[6] = c->r[5] != 0 ? 0x18 : 0x12;
    c->r[7] = (uint32_t)S8(c->r[16] + 193);
    c->r[5] = c->r[6];
    if (c->r[7] != 0) c->r[5] = c->r[6] + 3;
    c->r[5] += ARG(0);
    c->r[5] &= 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x08918B2Cu; f_08861674(c);
    tail_s0_s1(c);
}

/* (fighter): 0x08861848; with its +77 clear, +237 cleared, +7 one up, +573 cleared, 0x0886E294, +573 = 4
 * unless its +81 is set and 0x0891CDFC; with +77 set and not 2, +77 = 2, +237 = 1 (-1 unless its +81 is
 * set) and 0x0887FD2C (fighter, 0, 0x54) (s0 kept, 0x20 frame). */
SFA_FUNC(0891AF74, f1848_by_77_e294_cdfc_or_fd2c_54) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0891AF88u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = ARG(0);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 237) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 573) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x0891AFB0u; f_0886E294(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 81);
        int set = ARG(0) != 0;
        ARG(0) = 4;
        if (!set) *B(c->r[16] + 573) = 4;
        ARG(0) = c->r[16]; c->r[31] = 0x0891AFC8u; f_0891CDFC(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = 2;
    if (c->r[5] == ARG(0)) { frame_s0_out(c); return; }
    *B(c->r[16] + 77) = 2;
    c->r[5] = 0xFFFFFFFFu;
    ARG(0) = (uint32_t)S8(c->r[16] + 81);
    *B(c->r[16] + 237) = 0xFF;
    if (ARG(0) != 0) {
        ARG(0) = 1;
        *B(c->r[16] + 237) = 1;
    }
    ARG(0) = c->r[16];
    c->r[5] = 0;
    c->r[6] = 0x54; c->r[31] = 0x0891B008u; f_0887FD2C(c);
    frame_s0_out(c);
}

/* (fighter): +7 one up, in the air (+73 = 1), its link (+0x334) at steps 2, 0, 0, 0, its owner (+92) on
 * its floor with +656 cleared and turned round (+11), its speeds set (+96 0x40000 its way, +11; +104,
 * +100 0, +108 -0x6000) and 0x088616EC (fighter, 2) (0x20 frame). */
SFA_FUNC(0891BEA4, link_2_owner_turn_hop_16ec_2) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 92);
    c->r[7] = *B(ARG(0) + 7);
    c->r[6] = ARG(0) + 0x334;
    c->r[6] = *W(c->r[6]);
    c->r[7] += 1;
    c->r[8] = 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[7];
    *B(ARG(0) + 73) = 1;
    c->r[7] = 2;
    *B(c->r[6] + 4) = 2;
    *B(c->r[6] + 5) = 0;
    *B(c->r[6] + 6) = 0;
    *B(c->r[6] + 7) = 0;
    c->r[6] = (uint32_t)S16(c->r[5] + 132);
    *B(c->r[5] + 656) = 0;
    *H(c->r[5] + 22) = (uint16_t)c->r[6];
    c->r[6] = 0x40000;
    *W(ARG(0) + 96) = 0x40000;
    *W(ARG(0) + 104) = 0;
    *W(ARG(0) + 100) = 0;
    c->r[7] = *B(ARG(0) + 11);
    c->r[6] = 0xFFFFA000u;
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 108) = 0xFFFFA000u;
    if (c->r[7] == 0) {
        c->r[6] = 0 - *W(ARG(0) + 96);
        *W(ARG(0) + 96) = c->r[6];
    }
    c->r[6] = *B(c->r[5] + 11) ^ 1;
    *B(c->r[5] + 11) = (uint8_t)c->r[6];
    c->r[5] = 2; c->r[31] = 0x0891BF2Cu; f_088616EC(c);
    frame_out(c);
}

/* (obj): unless the bytes at 0x092E124D or 0x092E1276 are set: at its first step (+6) step 1,
 * 0x0892926C, +82 = 2 and 0x088768F0; later its count at +82 one down and at zero +0 = 1 and steps 1,
 * 0, 0, 0; then 0x08821424 (s0 kept, 0x20 frame). */
SFA_FUNC(089287FC, start_926c_count_82_1424) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x092E1228u;
    c->r[5] = (uint32_t)S8(ARG(0) + 37);
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(ARG(0) + 78);
        if (ARG(0) == 0) {
            ARG(0) = *B(c->r[16] + 6);
            int later = ARG(0) != 0;
            ARG(0) = 1;
            if (!later) {
                *B(c->r[16] + 6) = 1;
                ARG(0) = c->r[16]; c->r[31] = 0x08928844u; f_0892926C(c);
                ARG(0) = 2;
                *H(c->r[16] + 82) = 2;
                ARG(0) = c->r[16]; c->r[31] = 0x08928854u; f_088768F0(c);
            } else {
                ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
                c->r[5] = ARG(0) << 16;
                *H(c->r[16] + 82) = (uint16_t)ARG(0);
                ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
                int run = ARG(0) != 0;
                ARG(0) = 1;
                if (!run) {
                    *B(c->r[16]) = 1;
                    *B(c->r[16] + 4) = 1;
                    *B(c->r[16] + 5) = 0;
                    *B(c->r[16] + 6) = 0;
                    *B(c->r[16] + 7) = 0;
                }
            }
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08928894u; f_08821424(c);
    frame_s0_out(c);
}

/* (obj): unless the bytes at 0x092E124D or 0x092E1276 are set: at its first step (+6) step 1, 0x0892EF20
 * and +82 = 2; later its count at +82 one down and at zero +0 = 1 and steps 1, 0, 0, 0; then
 * 0x088768F0; and 0x08821424 (s0 kept, 0x20 frame). */
SFA_FUNC(0892ED78, start_ef20_count_82_68f0_1424) {
    c->r[29] -= 0x20;
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[5] + 37);
    c->r[5] = (uint32_t)S8(c->r[5] + 78);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] | c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 6);
        int first = ARG(0) == 0;
        ARG(0) = 1;
        if (first) {
            *B(c->r[16] + 6) = 1;
            ARG(0) = c->r[16]; c->r[31] = 0x0892EDF0u; f_0892EF20(c);
            ARG(0) = 2;
            *H(c->r[16] + 82) = 2;
        } else {
            ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
            c->r[5] = ARG(0) << 16;
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
            int run = ARG(0) != 0;
            ARG(0) = 1;
            if (!run) {
                *B(c->r[16]) = 1;
                *B(c->r[16] + 4) = 1;
                *B(c->r[16] + 5) = 0;
                *B(c->r[16] + 6) = 0;
                *B(c->r[16] + 7) = 0;
            }
        }
        ARG(0) = c->r[16]; c->r[31] = 0x0892EE00u; f_088768F0(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0892EE08u; f_08821424(c);
    frame_s0_out(c);
}

void f_08934CC0(Cpu *c); void f_08934D08(Cpu *c); void f_0882196C(Cpu *c); void f_0893E0B0(Cpu *c); void f_08822D2C(Cpu *c);
void f_089426E4(Cpu *c);

/* (obj, owner): x (+16) by +96, y (+20) by +100 and +100 by +108; once it is down to the owner's floor
 * (+132), +5 one up, it stands on that floor and 0x0882196C (obj, the script word at 0x08A6C140); before
 * that 0x088219B0 (0x20 frame). */
SFA_FUNC(089336F0, arc_to_owner_floor_196c) {
    c->r[29] -= 0x20;
    c->r[6] = *W(ARG(0) + 16);
    c->r[7] = *W(ARG(0) + 96);
    c->r[8] = c->r[5];
    c->r[5] = *W(ARG(0) + 20);
    c->r[6] += c->r[7];
    c->r[7] = *W(ARG(0) + 100);
    *W(ARG(0) + 16) = c->r[6];
    c->r[6] = *W(ARG(0) + 108);
    c->r[5] += c->r[7];
    *W(ARG(0) + 20) = c->r[5];
    c->r[5] = c->r[7] + c->r[6];
    *W(ARG(0) + 100) = c->r[5];
    c->r[6] = (uint32_t)S16(c->r[8] + 132);
    c->r[7] = (uint32_t)S16(ARG(0) + 22);
    c->r[5] = ARG(0);
    c->r[6] = (int32_t)c->r[6] < (int32_t)c->r[7];
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[8];
    if (c->r[6] != 0) { ARG(0) = c->r[5]; c->r[31] = 0x08933780u; f_088219B0(c); frame_out(c); return; }
    c->r[6] = *B(c->r[5] + 5) + 1u;
    *B(c->r[5] + 5) = (uint8_t)c->r[6];
    ARG(0) = (uint32_t)S16(ARG(0) + 132);
    c->r[6] = 0x08A70000u;
    *H(c->r[5] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[6] - 0x3F08;
    c->r[6] = *W(ARG(0) + 72);
    ARG(0) = c->r[5];
    c->r[5] = c->r[6]; c->r[31] = 0x0893376Cu; f_0882196C(c);
    frame_out(c);
}

/* (fighter): step 3, +192 = 2, +235 = 1, 0x08863A50; 0x08934D08 when 0x08934CC0 says so, else 0x0886CA2C
 * (fighter, +194) and 0x08861674 (fighter, 0x18 (0x12 with +78 clear), 3 more with +193, plus +194) (s0
 * kept, 0x20 frame). */
SFA_FUNC(08934C1C, step_3_3a50_4cc0_or_1674) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 3;
    c->r[5] = 2;
    *B(c->r[16] + 7) = 3;
    ARG(0) = 1;
    *B(c->r[16] + 192) = 2;
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08934C4Cu; f_08863A50(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08934C54u; f_08934CC0(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08934C64u; f_08934D08(c); frame_s0_out(c); return; }
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x08934C74u; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    c->r[5] = ARG(0) == 0 ? 0x12 : 0x18;
    c->r[6] = (uint32_t)S8(c->r[16] + 193);
    ARG(0) = c->r[5];
    if (c->r[6] != 0) ARG(0) = (c->r[5] + 3) & 0xFFFF;
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = ARG(0) + c->r[6];
    ARG(0) = c->r[16];
    c->r[5] &= 0xFFFF; c->r[31] = 0x08934CB0u; f_08861674(c);
    frame_s0_out(c);
}

/* (fighter): its count at +0x3B9 one down; once it runs below zero +7 one up, 0x08861674 (fighter,
 * 0x38), +0x3BD and +77 cleared and 0x0893E0B0; until then step 1 and 0x08861674 (fighter, 0x18) when
 * bit 4 of +752 is clear, else 0x08861848 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0893BF48, count_3b9_1674_38_e0b0_or_18) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0) + 0x3B8;
    c->r[5] = (uint32_t)S8(c->r[17] + 1);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] - 1;
    c->r[5] = ARG(0) << 24;
    *B(c->r[17] + 1) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 24);
    *W(c->r[29] + 24) = c->r[31];
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x38; c->r[31] = 0x0893BF94u; f_08861674(c);
        *B(c->r[17] + 5) = 0;
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x0893BFA4u; f_0893E0B0(c);
        tail_s0_s1(c);
        return;
    }
    ARG(0) = *H(c->r[16] + 752) & 0x10;
    int set = ARG(0) != 0;
    ARG(0) = 1;
    if (set) { ARG(0) = c->r[16]; c->r[31] = 0x0893BFD8u; f_08861848(c); tail_s0_s1(c); return; }
    *B(c->r[16] + 7) = 1;
    ARG(0) = c->r[16];
    c->r[5] = 0x18; c->r[31] = 0x0893BFC8u; f_08861674(c);
    tail_s0_s1(c);
}

/* (fighter): 0x08861848; then when its +77 is 2, +7 one up and a new object 0x08822D2C (fighter, 0x1E,
 * k); when there is one, 0x089426E4 (obj, fighter), its +81 the fighter's, +112 = 2 + +194, +255 = 5,
 * +347 = 1, the fighter's +228 the obj and +536 one up (s0, s1 kept, 0x20 frame). Two copies. */
static void if_77_2_spawn_1e_link_at(Cpu *c, uint32_t k, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b[0]; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 2;
    if (ARG(0) == c->r[5]) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x1E;
        c->r[6] = k; c->r[31] = b[1]; f_08822D2C(c);
        c->r[17] = c->r[2];
        ARG(0) = c->r[17];
        if (c->r[17] != 0) {
            c->r[5] = c->r[16]; c->r[31] = b[2]; f_089426E4(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 81);
            c->r[5] = 5;
            *B(c->r[17] + 81) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)S8(c->r[16] + 194);
            c->r[6] = 1;
            ARG(0) += 2;
            *H(c->r[17] + 112) = (uint16_t)ARG(0);
            *B(c->r[17] + 255) = 5;
            *B(c->r[17] + 347) = 1;
            ARG(0) = *B(c->r[16] + 536);
            *W(c->r[16] + 228) = c->r[17];
            ARG(0) += 1;
            *B(c->r[16] + 536) = (uint8_t)ARG(0);
        }
    }
    tail_s0_s1(c);
}
SFA_FUNC(0893FA78, if_77_2_spawn_1e_0_link) {
    static const uint32_t b[3] = { 0x0893FA90u, 0x0893FABCu, 0x0893FAD0u };
    if_77_2_spawn_1e_link_at(c, 0, b);
}
SFA_FUNC(0893FC88, if_77_2_spawn_1e_1_link) {
    static const uint32_t b[3] = { 0x0893FCA0u, 0x0893FCCCu, 0x0893FCE0u };
    if_77_2_spawn_1e_link_at(c, 1, b);
}

/* (fighter): 0x08861848; then when its +77 is 3, step 4, in the air (+73 = 1), +104 and +77 cleared and
 * its speeds set (+96 0x24000 its way, +11; +100 0x90000 + +194 << 16, +108 -0x8000 - +194 << 10); then
 * 0x0886DDCC (s0 kept, 0x20 frame). */
SFA_FUNC(08944AB8, f1848_if_77_3_leap_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08944ACCu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 3;
    int three = ARG(0) == c->r[5];
    ARG(0) = 4;
    if (three) {
        c->r[5] = 1;
        *B(c->r[16] + 7) = 4;
        *B(c->r[16] + 73) = 1;
        *W(c->r[16] + 104) = 0;
        *B(c->r[16] + 77) = 0;
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = c->r[5] != 0 ? 0x24000u : 0xFFFDC000u;
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = c->r[5] << 16;
        c->r[6] = 0x90000;
        ARG(0) += c->r[6];
        c->r[5] <<= 10;
        *W(c->r[16] + 100) = ARG(0);
        ARG(0) = 0xFFFF8000u;
        ARG(0) -= c->r[5];
        *W(c->r[16] + 108) = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08944B40u; f_0886DDCC(c);
    frame_s0_out(c);
}

void f_088D31AC(Cpu *c); void f_088231C8(Cpu *c); void f_0896A34C(Cpu *c); void f_0886C6EC(Cpu *c);
void f_0886D2EC(Cpu *c);

/* (fighter): 0x08861848; its count at +82 one down and 0x088D31AC while above zero; then when bit 7 of
 * its +75 is set, +7 one up, x (+16) the x at 0x092E88B0 + 0x5C0000 (0x1240000 when its +337 is set),
 * +591 cleared, 0x0886163C (fighter, 0x32) and +82 = 0x31 (s0 kept, 0x20 frame). */
SFA_FUNC(08947A7C, count_82_31ac_by_75_place_163c_32) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08947A90u; f_08861848(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    int down = (int32_t)ARG(0) <= 0;
    ARG(0) -= 1;
    if (!down) {
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x08947AA8u; f_088D31AC(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x092E88A0u;
        ARG(0) = *W(ARG(0) + 16);
        c->r[5] = c->r[5] != 0 ? 0x1240000u : 0x5C0000u;
        ARG(0) += c->r[5];
        *W(c->r[16] + 16) = ARG(0);
        *B(c->r[16] + 591) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0x32; c->r[31] = 0x08947B00u; f_0886163C(c);
        ARG(0) = 0x31;
        *H(c->r[16] + 82) = 0x31;
    }
    frame_s0_out(c);
}

/* (owner, obj): the obj takes the owner's +122, +121, +80, +14, +11, +12, +13, +38, x (+16) and y (+20),
 * +346 its +194, +347, +255 and +112 cleared and the owner as its own (+88); the owner's +228 the obj and
 * its +536 one up; then the obj's +260 = 10 and +311, +312 = 2 (leaf). */
SFA_FUNC(08951110, link_obj_to_owner_228_260) {
    c->r[6] = (uint32_t)S8(ARG(0) + 122);
    *B(c->r[5] + 122) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)S8(ARG(0) + 121);
    *B(c->r[5] + 121) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)S8(ARG(0) + 194);
    *B(c->r[5] + 346) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)S8(ARG(0) + 80);
    *B(c->r[5] + 347) = 0;
    *B(c->r[5] + 80) = (uint8_t)c->r[6];
    *B(c->r[5] + 255) = 0;
    c->r[6] = *B(ARG(0) + 14);
    *B(c->r[5] + 14) = (uint8_t)c->r[6];
    c->r[6] = *B(ARG(0) + 11);
    *B(c->r[5] + 11) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)S8(ARG(0) + 12);
    *B(c->r[5] + 12) = (uint8_t)c->r[6];
    c->r[6] = *B(ARG(0) + 13);
    *B(c->r[5] + 13) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)S16(ARG(0) + 38);
    *H(c->r[5] + 38) = (uint16_t)c->r[6];
    c->r[6] = *W(ARG(0) + 16);
    *W(c->r[5] + 16) = c->r[6];
    c->r[6] = *W(ARG(0) + 20);
    *H(c->r[5] + 112) = 0;
    *W(c->r[5] + 20) = c->r[6];
    *W(c->r[5] + 88) = ARG(0);
    c->r[6] = *B(ARG(0) + 536);
    *W(ARG(0) + 228) = c->r[5];
    c->r[6] += 1;
    *B(ARG(0) + 536) = (uint8_t)c->r[6];
    ARG(0) = 0xA;
    c->r[6] = 2;
    *B(c->r[5] + 260) = 0xA;
    *B(c->r[5] + 311) = 2;
    *B(c->r[5] + 312) = 2;
}

/* (obj): at step 0, step 1, +13 and +12 cleared, +72 = 1, +100 = 0x40000 and 0x0887DF88 (obj, 0x23); at
 * step 1 y (+20) by +100, step 2 once bit 7 of its +75 is set, 0x088219B0 and 0x08821424; later
 * 0x088231C8 (s0 kept, 0x20 frame). */
SFA_FUNC(08957030, start_df88_23_rise_or_31c8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[31];
    int later = c->r[5] != 0;
    ARG(0) = 1;
    if (!later) {
        c->r[5] += 1;
        *B(c->r[16] + 4) = (uint8_t)c->r[5];
        *B(c->r[16] + 13) = 0;
        *B(c->r[16] + 12) = 0;
        *B(c->r[16] + 72) = 1;
        ARG(0) = 0x40000;
        *W(c->r[16] + 100) = 0x40000;
        ARG(0) = c->r[16];
        c->r[5] = 0x23; c->r[31] = 0x08957074u; f_0887DF88(c);
        frame_s0_out(c);
        return;
    }
    if (c->r[5] != ARG(0)) { ARG(0) = c->r[16]; c->r[31] = 0x089570C4u; f_088231C8(c); frame_s0_out(c); return; }
    ARG(0) = *W(c->r[16] + 20);
    c->r[6] = *W(c->r[16] + 100);
    c->r[7] = (uint32_t)S8(c->r[16] + 75);
    ARG(0) += c->r[6];
    *W(c->r[16] + 20) = ARG(0);
    if ((int32_t)c->r[7] < 0) {
        ARG(0) = c->r[5] + 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089570ACu; f_088219B0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089570B4u; f_08821424(c);
    frame_s0_out(c);
}

/* (fighter): v0 = 1 when its +386 is clear, its +366 has reached 48 and 0x0886C6EC says so; then steps
 * 1, 0, 8, 0, +236 = 9, facing (+11) from +697, +235 = 1 and 0x0886D2EC; else v0 = 0 (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(08958D38, try_start_8_c6ec_236_9) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 366) & 0xFFFF;
        ARG(0) = (int32_t)ARG(0) < 48;
        if (ARG(0) == 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x08958D70u; f_0886C6EC(c);
            int no = c->r[2] == 0;
            ARG(0) = 1;
            if (!no) {
                *B(c->r[16] + 4) = 1;
                ARG(0) = 8;
                *B(c->r[16] + 5) = 0;
                *B(c->r[16] + 6) = 8;
                *B(c->r[16] + 7) = 0;
                ARG(0) = 9;
                c->r[5] = (uint32_t)S8(c->r[16] + 697);
                *B(c->r[16] + 236) = 9;
                c->r[17] = 1;
                *B(c->r[16] + 11) = (uint8_t)c->r[5];
                *B(c->r[16] + 235) = 1;
                ARG(0) = c->r[16]; c->r[31] = 0x08958DACu; f_0886D2EC(c);
                c->r[2] = c->r[17];
                tail_s0_s1(c);
                return;
            }
        }
    }
    c->r[2] = 0;
    tail_s0_s1(c);
}

/* (fighter): +7 one up, in the air (+73 = 1), +262 = 1, +123 cleared, +96 and +104 the pair of words for
 * its +194 at 0x08A85BF8, +100 = -0x40000, +108 = -0x8000, 0x0886CA2C (fighter, 6), 0x08837098 and
 * 0x088616EC (fighter, 0x29 + +194) (s0 kept, 0x20 frame). */
SFA_FUNC(0895F070, dive_by_194_ca2c_6_16ec_29) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[6] = 1;
    ARG(0) = c->r[5] << 3;
    *B(c->r[16] + 73) = 1;
    c->r[5] = 0x08A85BF8u;
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 123) = 0;
    ARG(0) += c->r[5];
    c->r[5] = *W(ARG(0));
    *W(c->r[16] + 96) = c->r[5];
    ARG(0) = *W(ARG(0) + 4);
    c->r[6] = 0xFFFC0000u;
    *W(c->r[16] + 104) = ARG(0);
    c->r[5] = 0xFFFF8000u;
    *W(c->r[16] + 100) = 0xFFFC0000u;
    *W(c->r[16] + 108) = 0xFFFF8000u;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 6; c->r[31] = 0x0895F0E0u; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0895F0E8u; f_08837098(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x29) & 0xFFFF; c->r[31] = 0x0895F0FCu; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): 0x0896A34C; once y (+22) is below its floor (+132), +73 cleared, +7 one up, it stands on
 * it and 0x08861848; before that 0x08861848 while its +76 is clear and x (+18) moved by its +77 its way
 * (+11), +77 cleared; then 0x0886DDCC (s0 kept, 0x20 frame). */
SFA_FUNC(089699EC, a34c_land_or_nudge_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08969A00u; f_0896A34C(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x08969A34u; f_08861848(c);
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 76);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08969A4Cu; f_08861848(c); }
        c->r[6] = *B(c->r[16] + 11);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        ARG(0) = c->r[6] != 0 ? c->r[5] + ARG(0) : c->r[5] - ARG(0);
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        *B(c->r[16] + 77) = 0;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08969A7Cu; f_0886DDCC(c);
    frame_s0_out(c);
}

void f_0896F514(Cpu *c); void f_08978890(Cpu *c); void f_0887DD30(Cpu *c); void f_0886E3CC(Cpu *c);
void f_0886B68C(Cpu *c);

/* (fighter): step 2, in the air (+73 = 1), x (+18) the x of 0x08821330's answer + the half for its +11
 * at 0x08A8DD50, y (+22) up by 0x40, +656 = 0x1E, 0x0887C408 (fighter, +337, 0x210), +83 = 0x18 and
 * 0x0896F514 (s0 kept, 0x20 frame). */
SFA_FUNC(0896AF24, place_by_1330_c408_210_f514) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 2;
    c->r[5] = 1;
    *B(c->r[16] + 7) = 2;
    *B(c->r[16] + 73) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0896AF4Cu; f_08821330(c);
    ARG(0) = *B(c->r[16] + 11);
    c->r[6] = 0x08A8DD50u;
    ARG(0) += ARG(0);
    c->r[5] = (uint32_t)S16(c->r[2] + 18);
    ARG(0) += c->r[6];
    ARG(0) = (uint32_t)S16(ARG(0));
    c->r[6] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = c->r[5] + ARG(0);
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = c->r[6] + 0x40;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    c->r[5] = 0x1E;
    c->r[6] = (uint32_t)S8(c->r[16] + 337);
    *B(c->r[16] + 656) = 0x1E;
    c->r[5] = c->r[6];
    ARG(0) = c->r[16];
    c->r[6] = 0x210; c->r[31] = 0x0896AF98u; f_0887C408(c);
    ARG(0) = c->r[16] + 0x53;
    c->r[5] = 0x18;
    *B(ARG(0)) = 0x18;
    ARG(0) = c->r[16]; c->r[31] = 0x0896AFB0u; f_0896F514(c);
    frame_s0_out(c);
}

/* (fighter): 0x08862004; when it says so, +7 one up, it stands on its floor (+132), the byte at
 * 0x092E124B = 0x2D, 0x0887DD30 (fighter, 0x32), 0x0886E3CC (10, 0x1E) for it and its owner (+92),
 * 0x088616EC (fighter, 0x2F) and 0x0886DDCC; otherwise 0x08978890 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08976500, f2004_land_dd30_32_e3cc_16ec_2f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); c->r[31] = 0x0897651Cu; f_08862004(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0897652Cu; f_08978890(c); tail_s0_s1(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    c->r[5] = 0x092E0000u;
    *H(c->r[16] + 20) = 0;
    ARG(0) = 0x2D;
    c->r[5] += 0x1228;
    *B(c->r[5] + 35) = 0x2D;
    ARG(0) = c->r[16]; c->r[5] = 0x32; c->r[31] = 0x08976564u; f_0887DD30(c);
    ARG(0) = c->r[16]; c->r[5] = 0xA; c->r[6] = 0x1E; c->r[31] = 0x08976574u; f_0886E3CC(c);
    ARG(0) = c->r[17]; c->r[5] = 0xA; c->r[6] = 0x1E; c->r[31] = 0x08976584u; f_0886E3CC(c);
    ARG(0) = c->r[16]; c->r[5] = 0x2F; c->r[31] = 0x08976590u; f_088616EC(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08976598u; f_0886DDCC(c);
    tail_s0_s1(c);
}

/* (fighter): when bit 7 of its +75 is set, +7 one up and 0x088616EC (fighter, 0x3C + +194); else
 * 0x08861848 and, when bits 0..2 of its +76 are set, x (+18) moved by the half for them at 0x08A90228
 * its way (+11) and +76 cleared (s0 kept, 0x20 frame). */
SFA_FUNC(08976E4C, by_75_16ec_3c_or_nudge_by_76) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] = (c->r[5] + 0x3C) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x08976ED8u; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08976E74u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76) & 7;
    c->r[7] = 0x08A90000u;
    if (ARG(0) != 0) {
        c->r[6] = *B(c->r[16] + 11);
        ARG(0) += ARG(0);
        c->r[7] += 0x228;
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) += c->r[7];
        ARG(0) = (uint32_t)S16(ARG(0));
        ARG(0) = c->r[6] != 0 ? c->r[5] + ARG(0) : c->r[5] - ARG(0);
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        *B(c->r[16] + 76) = 0;
    }
    frame_s0_out(c);
}

/* (fighter): when its +77 is set, +7 one up, 0x0886E3CC (9, 0xF) for it and its owner (+92) and
 * 0x0886B144 (fighter, 0x6B/0x6C, or 1/0x1B when the owner's +698 is set; the second with its +820 set);
 * then 0x08861848 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0898CA20, if_77_e3cc_both_b144_by_698_820) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 9;
        c->r[6] = 0xF; c->r[31] = 0x0898CA5Cu; f_0886E3CC(c);
        ARG(0) = c->r[17]; c->r[5] = 9; c->r[6] = 0xF; c->r[31] = 0x0898CA6Cu; f_0886E3CC(c);
        ARG(0) = (uint32_t)S8(c->r[17] + 698);
        int set = ARG(0) != 0;
        c->r[17] = *W(c->r[16] + 820);
        if (set) ARG(0) = c->r[17] == 0 ? 1 : 0x1B;
        else ARG(0) = c->r[17] == 0 ? 0x6B : 0x6C;
        c->r[5] = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x0898CAA4u; f_0886B144(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0898CAACu; f_08861848(c);
    tail_s0_s1(c);
}

/* (obj): its count at +96 one down; once it runs below zero +196 cleared and +6 one up; while its link
 * (+600) +112 is below zero +6 one up; when the link is at steps 1, 4 with its +197 set, the link's +196
 * its +196, the link's step 4 (+6) and +6 one up; then 0x08861848 (0x20 frame). */
SFA_FUNC(08992BF0, count_96_hand_196_to_link) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 600);
    c->r[6] = *W(ARG(0) + 96);
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] -= 1;
    *W(ARG(0) + 96) = c->r[6];
    if ((int32_t)c->r[6] < 0) {
        c->r[5] = *B(ARG(0) + 6);
        *B(ARG(0) + 196) = 0;
        c->r[5] += 1;
        *B(ARG(0) + 6) = (uint8_t)c->r[5];
    } else {
        c->r[6] = (uint32_t)S16(c->r[5] + 112);
        if ((int32_t)c->r[6] < 0) {
            c->r[5] = *B(ARG(0) + 6) + 1u;
            *B(ARG(0) + 6) = (uint8_t)c->r[5];
        } else {
            c->r[6] = *B(c->r[5] + 4);
            c->r[7] = 1;
            if (c->r[6] == c->r[7]) {
                c->r[6] = *B(c->r[5] + 5);
                c->r[7] = 4;
                if (c->r[6] == c->r[7]) {
                    c->r[6] = (uint32_t)S8(c->r[5] + 197);
                    if (c->r[6] != 0) {
                        c->r[6] = (uint32_t)S8(ARG(0) + 196);
                        c->r[7] = 4;
                        *B(c->r[5] + 196) = (uint8_t)c->r[6];
                        *B(c->r[5] + 6) = 4;
                        c->r[5] = *B(ARG(0) + 6) + 1u;
                        *B(ARG(0) + 6) = (uint8_t)c->r[5];
                    }
                }
            }
        }
    }
    c->r[31] = 0x08992C88u; f_08861848(c);
    frame_out(c);
}

/* (obj, owner): +9 = 1, +13 up by 4, turned round (+11), x (+18) 0x80 back toward its old way, y (+22)
 * up by 0x20, 0x0882196C (obj, the script word at 0x08A95D90) and 0x0887C408 (owner, owner's +337,
 * 0x225) and (.., 0x228) (s0 kept, 0x20 frame). */
SFA_FUNC(08993244, turn_back_196c_c408_pair) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 13);
    *W(c->r[29] + 16) = c->r[16];
    c->r[7] = *B(ARG(0) + 11);
    c->r[8] = 1;
    c->r[16] = c->r[5];
    *B(ARG(0) + 9) = 1;
    c->r[5] = c->r[6] + 4;
    c->r[6] = c->r[7] ^ 1;
    *B(ARG(0) + 13) = (uint8_t)c->r[5];
    *B(ARG(0) + 11) = (uint8_t)c->r[6];
    c->r[6] = *B(ARG(0) + 11);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    c->r[5] += c->r[6] != 0 ? 0xFFFFFF80u : 0x80u;
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 22) + 0x20;
    c->r[6] = 0x08A90000u;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    c->r[5] = c->r[6] + 0x5D58;
    c->r[5] = *W(c->r[5] + 56); c->r[31] = 0x089932B0u; f_0882196C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    ARG(0) = c->r[16];
    c->r[6] = 0x225; c->r[31] = 0x089932C0u; f_0887C408(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    ARG(0) = c->r[16];
    c->r[6] = 0x228; c->r[31] = 0x089932D0u; f_0887C408(c);
    frame_s0_out(c);
}

void f_08999370(Cpu *c); void f_08864740(Cpu *c);

/* (obj, owner): +9 = 1, y (+22) up by the owner's floor (+132) + 0x70, +100 = -0x20000, +108 = -0x1000,
 * x (+18) moved by the half for +78 / 2 in tab its way (+11), then 0x0882196C (obj, the script word at
 * script) (0x20 frame). Two copies. */
static void drop_by_78_196c_at(Cpu *c, uint32_t tab, uint32_t script, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[6] = 1;
    *B(ARG(0) + 9) = 1;
    c->r[5] = (uint32_t)S16(c->r[5] + 132);
    c->r[6] = (uint32_t)S16(ARG(0) + 22);
    c->r[5] += c->r[6];
    c->r[7] = (uint32_t)S8(ARG(0) + 78);
    c->r[5] += 0x70;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    c->r[5] = 0xFFFE0000u;
    c->r[6] = 0xFFFFF000u;
    *W(ARG(0) + 100) = 0xFFFE0000u;
    *W(ARG(0) + 108) = 0xFFFFF000u;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 1);
    c->r[6] = tab;
    c->r[5] += c->r[5];
    c->r[7] = c->r[5] + c->r[6];
    c->r[8] = *B(ARG(0) + 11);
    c->r[7] = (uint32_t)S16(c->r[7]);
    c->r[6] = (uint32_t)S16(ARG(0) + 18);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = script;
    c->r[6] = c->r[8] != 0 ? c->r[6] - c->r[7] : c->r[6] + c->r[7];
    *H(ARG(0) + 18) = (uint16_t)c->r[6];
    c->r[7] = *W(c->r[5] + 4);
    c->r[5] = c->r[7]; c->r[31] = back; f_0882196C(c);
    frame_out(c);
}
SFA_FUNC(08993340, drop_by_78_196c_a) { drop_by_78_196c_at(c, 0x08A96960u, 0x08A95D58u, 0x089933C8u); }
SFA_FUNC(08999604, drop_by_78_196c_b) { drop_by_78_196c_at(c, 0x08A98B60u, 0x08A96F98u, 0x0899968Cu); }

/* (fighter): with its +196 clear, 0x08999370 and once it is down to its floor (+132) it stands on it,
 * +196 one up, +73 cleared and 0x088616EC (fighter, 0x1C), else 0x08861848; with +196 set, its owner's
 * (+92) +543 = 5 and 0x08864740 when bit 7 of its +75 is set, else 0x0886DB2C and 0x08861848 (s0 kept,
 * 0x20 frame). */
SFA_FUNC(08995EEC, by_196_9370_land_16ec_1c_or_4740) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 196);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = *W(c->r[16] + 92);
    if (c->r[5] != 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 75);
        int clear = (int32_t)c->r[5] >= 0;
        c->r[5] = 5;
        if (!clear) {
            *B(ARG(0) + 543) = 5;
            ARG(0) = c->r[16]; c->r[31] = 0x08995F74u; f_08864740(c);
        } else {
            ARG(0) = c->r[16]; c->r[31] = 0x08995F84u; f_0886DB2C(c);
            ARG(0) = c->r[16]; c->r[31] = 0x08995F8Cu; f_08861848(c);
        }
        frame_s0_out(c);
        return;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08995F10u; f_08999370(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08995F2Cu; f_08861848(c); frame_s0_out(c); return; }
    c->r[5] = (uint32_t)S8(c->r[16] + 196);
    ARG(0) <<= 16;
    c->r[5] += 1;
    *B(c->r[16] + 196) = (uint8_t)c->r[5];
    *W(c->r[16] + 20) = ARG(0);
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0x1C; c->r[31] = 0x08995F54u; f_088616EC(c);
    frame_s0_out(c);
}

/* (obj, owner): +9 = 1, +13 up by 4, turned round (+11), x (+18) 0x80 back toward its old way, y (+22)
 * up by 0x20, 0x0882196C (obj, the script word at 0x08A96FD0) and 0x0887C408 (owner, owner's +337,
 * 0x225) and (.., 0x228) (s0 kept, 0x20 frame). As 0x08993244 with another script. */
SFA_FUNC(08999558, turn_back_196c_c408_pair_b) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 13);
    *W(c->r[29] + 16) = c->r[16];
    c->r[7] = *B(ARG(0) + 11);
    c->r[8] = 1;
    c->r[16] = c->r[5];
    *B(ARG(0) + 9) = 1;
    c->r[5] = c->r[6] + 4;
    c->r[6] = c->r[7] ^ 1;
    *B(ARG(0) + 13) = (uint8_t)c->r[5];
    *B(ARG(0) + 11) = (uint8_t)c->r[6];
    c->r[6] = *B(ARG(0) + 11);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    c->r[5] += c->r[6] != 0 ? 0xFFFFFF80u : 0x80u;
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 22) + 0x20;
    c->r[6] = 0x08A90000u;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    c->r[5] = c->r[6] + 0x6F98;
    c->r[5] = *W(c->r[5] + 56); c->r[31] = 0x089995C4u; f_0882196C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    ARG(0) = c->r[16];
    c->r[6] = 0x225; c->r[31] = 0x089995D4u; f_0887C408(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    ARG(0) = c->r[16];
    c->r[6] = 0x228; c->r[31] = 0x089995E4u; f_0887C408(c);
    frame_s0_out(c);
}

/* (fighter): a pending +77 cleared with +7 one up, 0x0886B68C (fighter, 0x53) and 0x0886E3CC (9, 4) for
 * its owner (+92) and itself; then while the owner's +698 is clear step 2, 0x0886B144 (fighter, 1) and
 * 0x088616EC (fighter, 0xC), else 0x08861848 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089A1854, if_77_b68c_53_by_owner_698) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[5] = 0x53; c->r[31] = 0x089A1890u; f_0886B68C(c);
        ARG(0) = *W(c->r[16] + 92); c->r[5] = 9; c->r[6] = 4; c->r[31] = 0x089A18A0u; f_0886E3CC(c);
        ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 4; c->r[31] = 0x089A18B0u; f_0886E3CC(c);
    }
    ARG(0) = (uint32_t)S8(c->r[17] + 698);
    int set = ARG(0) != 0;
    ARG(0) = 2;
    if (set) { ARG(0) = c->r[16]; c->r[31] = 0x089A18C4u; f_08861848(c); tail_s0_s1(c); return; }
    *B(c->r[16] + 7) = 2;
    ARG(0) = c->r[16]; c->r[5] = 1; c->r[31] = 0x089A18DCu; f_0886B144(c);
    ARG(0) = c->r[16]; c->r[5] = 0xC; c->r[31] = 0x089A18E8u; f_088616EC(c);
    tail_s0_s1(c);
}

/* (fighter): its owner (+92) takes its four speeds and moves by them (x +16, y +20, +96 by +104, +100 by
 * +108); v0 = 1 when the owner's y (+22) + its script's (+296) +3 is still below the fighter's floor
 * (+132), else 0 (leaf). */
SFA_FUNC(089A1F44, owner_takes_speeds_below_floor) {
    c->r[5] = *W(ARG(0) + 92);
    c->r[6] = *W(ARG(0) + 96);
    *W(c->r[5] + 96) = c->r[6];
    c->r[6] = *W(ARG(0) + 100);
    *W(c->r[5] + 100) = c->r[6];
    c->r[6] = *W(ARG(0) + 104);
    c->r[7] = *W(c->r[5] + 16);
    *W(c->r[5] + 104) = c->r[6];
    c->r[6] = *W(ARG(0) + 108);
    c->r[8] = *W(c->r[5] + 96);
    *W(c->r[5] + 108) = c->r[6];
    c->r[6] = *W(c->r[5] + 104);
    c->r[7] += c->r[8];
    c->r[9] = *W(c->r[5] + 20);
    *W(c->r[5] + 16) = c->r[7];
    c->r[6] = c->r[8] + c->r[6];
    c->r[7] = *W(c->r[5] + 100);
    *W(c->r[5] + 96) = c->r[6];
    c->r[6] = *W(c->r[5] + 108);
    c->r[8] = c->r[9] + c->r[7];
    *W(c->r[5] + 20) = c->r[8];
    c->r[6] = c->r[7] + c->r[6];
    *W(c->r[5] + 100) = c->r[6];
    c->r[6] = *W(c->r[5] + 296);
    c->r[5] = (uint32_t)S16(c->r[5] + 22);
    c->r[6] = *B(c->r[6] + 3);
    ARG(0) = (uint32_t)S16(ARG(0) + 132);
    c->r[5] += c->r[6];
    c->r[5] += 0x100;
    ARG(0) += 0x100;
    c->r[2] = 0;
    ARG(0) = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (ARG(0) != 0) c->r[2] = 1;
}

void f_089B298C(Cpu *c); void f_089B2A64(Cpu *c); void f_088D3968(Cpu *c); void f_088D2D54(Cpu *c);
void f_088D2D74(Cpu *c);

/* (fighter): x (+16) by +96, y (+20) by +100 and +100 by +108; once +100 runs below zero, step 2, +0x338
 * = 2 * +194 (one more when that is zero) and 0x088616EC (fighter, 0xE + +194); until then 0x08861848
 * (0x20 frame). */
SFA_FUNC(089ABAB0, arc_until_100_338_16ec_e) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = *W(ARG(0) + 20);
    c->r[5] += c->r[6];
    c->r[6] = *W(ARG(0) + 100);
    *W(ARG(0) + 16) = c->r[5];
    c->r[5] = *W(ARG(0) + 108);
    c->r[7] += c->r[6];
    *W(ARG(0) + 20) = c->r[7];
    c->r[5] = c->r[6] + c->r[5];
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 100) = c->r[5];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x089ABB40u; f_08861848(c); frame_out(c); return; }
    c->r[5] = (uint32_t)S8(ARG(0) + 194);
    c->r[6] = 2;
    *B(ARG(0) + 7) = 2;
    c->r[6] = c->r[5] << 1;
    c->r[5] = ARG(0) + 0x334;
    c->r[7] = c->r[6] << 24;
    *B(c->r[5] + 4) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)((int32_t)c->r[7] >> 24);
    if (c->r[6] == 0) {
        c->r[6] = (uint32_t)S8(c->r[5] + 4) + 1;
        *B(c->r[5] + 4) = (uint8_t)c->r[6];
    }
    c->r[5] = (uint32_t)S8(ARG(0) + 194);
    c->r[5] = (c->r[5] + 0xE) & 0xFFFF; c->r[31] = 0x089ABB2Cu; f_088616EC(c);
    frame_out(c);
}

/* (fighter): 0x08861848; a pending +76 (bit 7) cleared with 0x0887DD30 (fighter, 0x60) and (fighter,
 * 0x61) and 0x0887C408 (fighter, +337, 0x220); 0x089B298C; then +7 one up once x (+18) is within
 * 0x60..0x120 of its mark (+108) (s0 kept, 0x20 frame). */
SFA_FUNC(089B0118, f1848_76_dd30_pair_298c_by_mark) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089B012Cu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if ((int32_t)ARG(0) < 0) {
        *B(c->r[16] + 76) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x60; c->r[31] = 0x089B0148u; f_0887DD30(c);
        ARG(0) = c->r[16]; c->r[5] = 0x61; c->r[31] = 0x089B0154u; f_0887DD30(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        ARG(0) = c->r[16];
        c->r[6] = 0x220; c->r[31] = 0x089B0164u; f_0887C408(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089B016Cu; f_089B298C(c);
    ARG(0) = c->r[16] + 0x6C;
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    ARG(0) = *H(ARG(0));
    ARG(0) = c->r[5] - ARG(0);
    ARG(0) = (uint32_t)(int32_t)(int16_t)ARG(0);
    ARG(0) -= 0x60;
    ARG(0) = (uint32_t)(int32_t)(int16_t)ARG(0);
    ARG(0) &= 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < 193;
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    }
    frame_s0_out(c);
}

/* (fighter): 0x08861848; a pending +77 cleared with +7 one up and 0x089B2A64 (fighter, 0) and (fighter,
 * 1); then its count at +83 one down and, below zero, bit +337 set in the byte at 0x092E1233 (s0 kept,
 * 0x20 frame). */
SFA_FUNC(089B03CC, f1848_if_77_2a64_pair_count_83) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089B03E0u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    int set = ARG(0) != 0;
    ARG(0) = c->r[16] + 0x52;
    if (set) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[5] = 0; c->r[31] = 0x089B0408u; f_089B2A64(c);
        ARG(0) = c->r[16]; c->r[5] = 1; c->r[31] = 0x089B0414u; f_089B2A64(c);
        ARG(0) = c->r[16] + 0x52;
    }
    ARG(0) += 1;
    c->r[5] = (uint32_t)S8(ARG(0)) - 1;
    c->r[6] = c->r[5] << 24;
    *B(ARG(0)) = (uint8_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 337);
        c->r[5] = 1;
        ARG(0) = c->r[5] << (ARG(0) & 31);
        c->r[5] = 0x092E1228u;
        c->r[6] = (uint32_t)S8(c->r[5] + 11);
        ARG(0) = c->r[6] | ARG(0);
        *B(c->r[5] + 11) = (uint8_t)ARG(0);
    }
    frame_s0_out(c);
}

/* (fighter): 0x088D3EC0, 0x08862004 and 0x088D35D0; when that answers 1, +73 cleared, +7 one up,
 * 0x088D36D0, 0x088D2DBC, 0x088616EC (fighter, 0x11), 0x0886DDCC, 0x088D3960 (fighter, 0, 0),
 * 0x088D3968 (fighter, -0x2E, 0), 0x088D2D54, 0x088D2D74 (owner +92) and 0x0886B68C (fighter, 0x29);
 * then 0x0886DDCC (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089BA7F0, f35d0_land_36d0_16ec_11_b68c_29) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); c->r[31] = 0x089BA80Cu; f_088D3EC0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089BA814u; f_08862004(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089BA81Cu; f_088D35D0(c);
    ARG(0) = 1;
    if (c->r[2] == ARG(0)) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x089BA840u; f_088D36D0(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089BA848u; f_088D2DBC(c);
        ARG(0) = c->r[16]; c->r[5] = 0x11; c->r[31] = 0x089BA854u; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089BA85Cu; f_0886DDCC(c);
        ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0; c->r[31] = 0x089BA86Cu; f_088D3960(c);
        ARG(0) = c->r[16]; c->r[5] = 0xFFFFFFD2u; c->r[6] = 0; c->r[31] = 0x089BA87Cu; f_088D3968(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089BA884u; f_088D2D54(c);
        ARG(0) = c->r[17]; c->r[31] = 0x089BA88Cu; f_088D2D74(c);
        ARG(0) = c->r[16]; c->r[5] = 0x29; c->r[31] = 0x089BA898u; f_0886B68C(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089BA8A0u; f_0886DDCC(c);
    tail_s0_s1(c);
}

/* (fighter): 0x088D3EC0, 0x08862004 and 0x088D35D0; when that answers 1, +591 cleared, +7 one up,
 * 0x088D36D0, 0x088D2DBC, 0x088D3960 (fighter, 0, 0), 0x088616EC (fighter, 0x17), 0x0886B68C (fighter,
 * 0x4D + +194), 0x088D3968 (fighter, -0x18, 0), 0x088D2D54 and 0x088D2D74 (owner +92); then 0x0886DDCC
 * (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089BAED0, f35d0_land_36d0_16ec_17_b68c_4d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); c->r[31] = 0x089BAEECu; f_088D3EC0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089BAEF4u; f_08862004(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089BAEFCu; f_088D35D0(c);
    ARG(0) = 1;
    if (c->r[2] == ARG(0)) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 591) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x089BAF20u; f_088D36D0(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089BAF28u; f_088D2DBC(c);
        ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0; c->r[31] = 0x089BAF38u; f_088D3960(c);
        ARG(0) = c->r[16]; c->r[5] = 0x17; c->r[31] = 0x089BAF44u; f_088616EC(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] += 0x4D; c->r[31] = 0x089BAF54u; f_0886B68C(c);
        ARG(0) = c->r[16]; c->r[5] = 0xFFFFFFE8u; c->r[6] = 0; c->r[31] = 0x089BAF64u; f_088D3968(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089BAF6Cu; f_088D2D54(c);
        ARG(0) = c->r[17]; c->r[31] = 0x089BAF74u; f_088D2D74(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089BAF7Cu; f_0886DDCC(c);
    tail_s0_s1(c);
}

/* (fighter): 0x088D3EC0; when its +77 is 1, +77 = -1 and 0x0886B144 (fighter, 0x2D); then unless its +76
 * is set, +7 one up, in the air (+73 = 1) and its speeds set (+96 0x30000 its way, +11; +104 0, +100
 * 0x40000, +108 -0x6000); then 0x0886DDCC (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089BAF90, f3ec0_77_b144_2d_leap_ddcc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089BAFA8u; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[17] = 1;
    int one = ARG(0) == c->r[17];
    ARG(0) = 0xFFFFFFFFu;
    if (one) {
        *B(c->r[16] + 77) = 0xFF;
        ARG(0) = c->r[16];
        c->r[5] = 0x2D; c->r[31] = 0x089BAFC8u; f_0886B144(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = (uint8_t)c->r[17];
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 96) = 0x30000;
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0x40000;
        *W(c->r[16] + 100) = 0x40000;
        c->r[5] = 0xFFFFA000u;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 108) = 0xFFFFA000u;
        if (ARG(0) == 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089BB01Cu; f_0886DDCC(c);
    tail_s0_s1(c);
}
