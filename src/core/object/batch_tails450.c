/* More longer character and object steps no scenario reaches, each written by hand from its translation,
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

void f_0886E3CC(Cpu *c); void f_0886B68C(Cpu *c); void f_088D3A64(Cpu *c);

/* (fighter): its count at +820 one down; once it is used up while the round's +36 and +28 are clear,
 * +7 one up and 0x0886163C (fighter, 0x24); else 0x08861848 (0x20 frame). */
SFA_FUNC(089A87B0, count_820_quiet_163c_24) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 820) - 1;
    c->r[6] = 0x092E0000u;
    *W(ARG(0) + 820) = c->r[5];
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[5] + 36);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == 0) {
        c->r[5] = (uint32_t)S8(c->r[5] + 28);
        if (c->r[5] == 0) {
            c->r[5] = *W(ARG(0) + 820);
            if ((int32_t)c->r[5] <= 0) {
                c->r[6] = *B(ARG(0) + 7);
                c->r[5] = 0x24;
                c->r[6] += 1;
                *B(ARG(0) + 7) = (uint8_t)c->r[6];
                c->r[31] = 0x089A8814u; f_0886163C(c);
                frame_out(c);
                return;
            }
        }
    }
    c->r[31] = 0x089A87F8u; f_08861848(c);
    frame_out(c);
}

/* (fighter): its count at +82 one down; once it is below zero, step 5, +82 = 120, its place (+18, +22)
 * kept at +0x334 and 0x0886163C (fighter, 0x15); else 0x08861848 (0x20 frame). */
SFA_FUNC(089A9868, count_82_keep_place_163c_b) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x089A98C8u; f_08861848(c); frame_out(c); return; }
    c->r[5] = 5;
    *B(ARG(0) + 7) = 5;
    c->r[6] = 0x78;
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    *H(ARG(0) + 82) = 0x78;
    c->r[6] = ARG(0) + 0x334;
    *H(c->r[6]) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 22);
    *H(c->r[6] + 2) = (uint16_t)c->r[5];
    c->r[5] = 0x15; c->r[31] = 0x089A98B4u; f_0886163C(c);
    frame_out(c);
}

/* (fighter): when its +77 is set, 0x0886E3CC (fighter, 8, 8) and (its owner +92, 8, 8), +7 one up,
 * 0x0886B68C (fighter, 0x5D) and 0x0886B144 (fighter, 0x5C); then 0x08861848 (0x20 frame). */
SFA_FUNC(089B2710, if_77_two_e3cc_b68c_5d) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[5] = 8; c->r[6] = 8; c->r[31] = 0x089B2738u; f_0886E3CC(c);
        ARG(0) = *W(c->r[16] + 92); c->r[5] = 8; c->r[6] = 8; c->r[31] = 0x089B2748u; f_0886E3CC(c);
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x5D; c->r[31] = 0x089B2760u; f_0886B68C(c);
        ARG(0) = c->r[16]; c->r[5] = 0x5C; c->r[31] = 0x089B276Cu; f_0886B144(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089B2774u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): +7 one up, +828, +82 and +3 cleared, 0x0886163C (fighter, 0), then x (+18) 0x42 its way
 * (back when its +337 is set) (0x20 frame). */
SFA_FUNC(089B4868, up_163c_0_x_42) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[16] + 828) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *H(c->r[16] + 82) = 0;
    *B(c->r[16] + 3) = 0;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0; c->r[31] = 0x089B489Cu; f_0886163C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    ARG(0) += c->r[5] != 0 ? 0xFFFFFFBEu : 0x42;
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    frame_s0_out(c);
}

/* The end of a routine with the fighter in s0 (s0, s1 kept, 0x20 frame): 0x088D3A64 (fighter, k): k =
 * a (a + 1 from +508 = t1 on) for a0 below 2, b (b + 1 from +508 = t2 on) for a0 = 2, else 0. Two
 * copies. */
static void tail_3a64_by_508_at(Cpu *c, uint32_t a, int t1, uint32_t b, int t2, uint32_t back) {
    c->r[5] = (int32_t)ARG(0) < 2;
    int low = c->r[5] != 0;
    ARG(0) = (int32_t)ARG(0) < 3;
    if (low) {
        c->r[5] = (uint32_t)S16(c->r[16] + 508);
        ARG(0) = a + 1;
        c->r[5] = (int32_t)c->r[5] < t1;
        if (c->r[5] != 0) ARG(0) = a;
        c->r[5] = ARG(0);
    } else if (ARG(0) != 0) {
        c->r[5] = (uint32_t)S16(c->r[16] + 508);
        ARG(0) = b + 1;
        c->r[5] = (int32_t)c->r[5] < t2;
        if (c->r[5] != 0) ARG(0) = b;
        c->r[5] = ARG(0);
    } else c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = back; f_088D3A64(c);
    tail_s0_s1(c);
}
SFA_FUNC(089B4CF0, tail_3a64_by_508) { tail_3a64_by_508_at(c, 2, 44, 4, 66, 0x089B4D64u); }
SFA_FUNC(089B4E24, tail_3a64_by_508_b) { tail_3a64_by_508_at(c, 8, 48, 0xA, 70, 0x089B4E98u); }

void f_088D3EC0(Cpu *c); void f_08862004(Cpu *c); void f_088D35D0(Cpu *c); void f_088D2DBC(Cpu *c);
void f_088D36D0(Cpu *c); void f_088D3960(Cpu *c);

/* (fighter): 0x088D3EC0; when its +77 is set, +77 and +123 cleared, +7 two up and 0x0886B144 (fighter,
 * 0x38); else 0x0886DDCC (0x20 frame). */
SFA_FUNC(089B67B4, d3ec0_if_77_up2_b144_38) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089B67C8u; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089B6810u; f_0886DDCC(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 77) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 123) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; c->r[5] = 0x38; c->r[31] = 0x089B6800u; f_0886B144(c);
    frame_s0_out(c);
}

/* (fighter): 0x088D3EC0; x (+18) moved by +76 its way (+11) once (+76 cleared); then 0x0886469C when
 * bit 7 of its +75 is set (0x20 frame). */
SFA_FUNC(089B72E0, d3ec0_x_by_76_469c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089B72F4u; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) != 0) {
        c->r[6] = *B(c->r[16] + 11);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = c->r[6] != 0 ? c->r[5] + ARG(0) : c->r[5] - ARG(0);
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        *B(c->r[16] + 76) = 0;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = 0x089B7338u; f_0886469C(c); }
    frame_s0_out(c);
}

/* The end of a routine with the fighter in s0 (s0, s1 kept, 0x20 frame): 0x088D3A64 (fighter, k): k =
 * 2 (3 from +508 = 46 on) for a1 below 2, 4 (5 from +508 = 58 on) for a1 = 2, else 0. */
SFA_FUNC(089B8844, tail_3a64_by_508_a1) {
    ARG(0) = (int32_t)c->r[5] < 2;
    int low = ARG(0) != 0;
    ARG(0) = (int32_t)c->r[5] < 3;
    if (low) {
        c->r[5] = (uint32_t)S16(c->r[16] + 508);
        ARG(0) = 3;
        c->r[5] = (int32_t)c->r[5] < 46;
        if (c->r[5] != 0) ARG(0) = 2;
        c->r[5] = ARG(0);
    } else if (ARG(0) != 0) {
        c->r[5] = (uint32_t)S16(c->r[16] + 508);
        ARG(0) = 5;
        c->r[5] = (int32_t)c->r[5] < 58;
        if (c->r[5] != 0) ARG(0) = 4;
        c->r[5] = ARG(0);
    } else c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x089B88C0u; f_088D3A64(c);
    tail_s0_s1(c);
}

/* (fighter): 0x088D3EC0, 0x08862004 and 0x088D35D0; when that answers 1, +73 cleared, +7 one up,
 * 0x088616EC (fighter, k), 0x088D2DBC, 0x088D36D0 and 0x088D3960 (fighter, 0, 0) (0x20 frame). Three
 * copies. */
static void d35d0_1_up_landing_at(Cpu *c, uint32_t k, uint32_t b1, uint32_t b2, uint32_t b3, uint32_t b4, uint32_t b5, uint32_t b6, uint32_t b7) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f_088D3EC0(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f_08862004(c);
    ARG(0) = c->r[16]; c->r[31] = b3; f_088D35D0(c);
    ARG(0) = 1;
    if (c->r[2] == 1) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[5] = k; c->r[31] = b4; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[31] = b5; f_088D2DBC(c);
        ARG(0) = c->r[16]; c->r[31] = b6; f_088D36D0(c);
        ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0; c->r[31] = b7; f_088D3960(c);
    }
    frame_s0_out(c);
}
SFA_FUNC(089BA95C, d35d0_1_up_landing_12) { d35d0_1_up_landing_at(c, 0x12, 0x089BA970u, 0x089BA978u, 0x089BA980u, 0x089BA9A8u, 0x089BA9B0u, 0x089BA9B8u, 0x089BA9C8u); }
SFA_FUNC(089BB030, d35d0_1_up_landing_18) { d35d0_1_up_landing_at(c, 0x18, 0x089BB044u, 0x089BB04Cu, 0x089BB054u, 0x089BB07Cu, 0x089BB084u, 0x089BB08Cu, 0x089BB09Cu); }
SFA_FUNC(089BB2B8, d35d0_1_up_landing_1e) { d35d0_1_up_landing_at(c, 0x1E, 0x089BB2CCu, 0x089BB2D4u, 0x089BB2DCu, 0x089BB304u, 0x089BB30Cu, 0x089BB314u, 0x089BB324u); }

void f_088D31AC(Cpu *c); void f_088D2DB4(Cpu *c);

SFA_FUNC(089BDC8C, d35d0_1_up_landing_4b) { d35d0_1_up_landing_at(c, 0x4B, 0x089BDCA0u, 0x089BDCA8u, 0x089BDCB0u, 0x089BDCD8u, 0x089BDCE0u, 0x089BDCE8u, 0x089BDCF8u); }

/* (fighter): 0x088D3EC0, 0x08862004 and 0x088D35D0; when that answers 1, +73 cleared, +7 one up,
 * 0x088D2DBC, 0x088D36D0, 0x088D3960 (fighter, 0, 0) and 0x088616EC (fighter, 0x34) (0x20 frame). */
SFA_FUNC(089BBC2C, d35d0_1_up_landing_34_last) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089BBC40u; f_088D3EC0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089BBC48u; f_08862004(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089BBC50u; f_088D35D0(c);
    ARG(0) = 1;
    if (c->r[2] == 1) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x089BBC74u; f_088D2DBC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089BBC7Cu; f_088D36D0(c);
        ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0; c->r[31] = 0x089BBC8Cu; f_088D3960(c);
        ARG(0) = c->r[16]; c->r[5] = 0x34; c->r[31] = 0x089BBC98u; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* (fighter): 0x088D3EC0, 0x08862004 and 0x088D35D0; when that answers 1, +73 cleared, +7 one up,
 * 0x088D36D0, 0x088616EC (fighter, 0x22), 0x088D2DBC and 0x088D3960 (fighter, 0, 0) (0x20 frame). */
SFA_FUNC(089C2828, d35d0_1_up_landing_22) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089C283Cu; f_088D3EC0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089C2844u; f_08862004(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089C284Cu; f_088D35D0(c);
    ARG(0) = 1;
    if (c->r[2] == 1) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x089C2870u; f_088D36D0(c);
        ARG(0) = c->r[16]; c->r[5] = 0x22; c->r[31] = 0x089C287Cu; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089C2884u; f_088D2DBC(c);
        ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0; c->r[31] = 0x089C2894u; f_088D3960(c);
    }
    frame_s0_out(c);
}

/* (fighter): 0x088D3EC0 and 0x088D31AC; unless its +77 is set, +7 = 1, +82 = 60, +96 = -0x80000 its way
 * (0x80000 facing left), +104 = 0 and 0x088D2DB4 (0x20 frame). */
SFA_FUNC(089BD248, d3ec0_31ac_push_back_2db4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089BD25Cu; f_088D3EC0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089BD264u; f_088D31AC(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    int set = ARG(0) != 0;
    ARG(0) = 1;
    if (!set) {
        c->r[5] = 0x3C;
        *B(c->r[16] + 7) = 1;
        *H(c->r[16] + 82) = 0x3C;
        ARG(0) = 0xFFF80000u;
        *W(c->r[16] + 96) = 0xFFF80000u;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 104) = 0;
        if (ARG(0) == 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x089BD2A4u; f_088D2DB4(c);
    }
    frame_s0_out(c);
}

/* (fighter): 0x088D3EC0; unless its +77 is set, when 0x08862004 says so, +7 one up, 0x088D36D0, +82 =
 * 32, turned round (+11) and 0x088616EC (fighter, 3) (0x20 frame). */
SFA_FUNC(089C6448, d3ec0_f2004_turn_16ec_3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089C645Cu; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089C6470u; f_08862004(c);
        if (c->r[2] != 0) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[31] = 0x089C648Cu; f_088D36D0(c);
            ARG(0) = *B(c->r[16] + 11);
            c->r[5] = 0x20;
            *H(c->r[16] + 82) = 0x20;
            ARG(0) ^= 1;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
            ARG(0) = c->r[16]; c->r[5] = 3; c->r[31] = 0x089C64ACu; f_088616EC(c);
        }
    }
    frame_s0_out(c);
}

/* (fighter): 0x088D3EC0; its count at +82 one down while above zero (+74 = 1 when it reaches zero);
 * then, when bit 7 of its +75 is set, +7 one up and 0x088616EC (fighter, 4) (0x20 frame). */
SFA_FUNC(089C64BC, d3ec0_count_82_74_by_75) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089C64D0u; f_088D3EC0(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    int left = (int32_t)ARG(0) > 0;
    ARG(0) -= 1;
    if (left) {
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        int more = ARG(0) != 0;
        ARG(0) = 1;
        if (!more) *B(c->r[16] + 74) = 1;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 4; c->r[31] = 0x089C6518u; f_088616EC(c);
    }
    frame_s0_out(c);
}

void f_08821368(Cpu *c); void f_088D2E04(Cpu *c); void f_089CEFC8(Cpu *c); void f_089D8C40(Cpu *c);
void f_08821AA8(Cpu *c);

/* The end of a routine with the fighter in s0 (0x20 frame): for a1 below 2, 0x088D3A64 (fighter, a3)
 * and, on an even 0x08821368, 0x088D2E04 (fighter, a2); for a1 = 2 the same with b3 and b2. Three
 * copies. */
static void tail_3a64_random_2e04_at(Cpu *c, uint32_t a3, uint32_t a2, uint32_t b3, uint32_t b2, const uint32_t *backs) {
    ARG(0) = (int32_t)c->r[5] < 2;
    int low = ARG(0) != 0;
    ARG(0) = c->r[16];
    uint32_t k1, k2;
    const uint32_t *bk;
    if (low) { k1 = a3; k2 = a2; bk = backs; }
    else {
        ARG(0) = (int32_t)c->r[5] < 3;
        int two = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!two) { frame_s0_out(c); return; }
        k1 = b3; k2 = b2; bk = backs + 3;
    }
    c->r[5] = k1; c->r[31] = bk[0]; f_088D3A64(c);
    c->r[31] = bk[1]; f_08821368(c);
    ARG(0) = c->r[2] & 1;
    int odd = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!odd) { c->r[5] = k2; c->r[31] = bk[2]; f_088D2E04(c); }
    frame_s0_out(c);
}
SFA_FUNC(089CA800, tail_3a64_random_2e04_13) {
    static const uint32_t b[6] = { 0x089CA858u, 0x089CA860u, 0x089CA874u, 0x089CA884u, 0x089CA88Cu, 0x089CA8A0u };
    tail_3a64_random_2e04_at(c, 0x13, 8, 0x14, 9, b);
}
SFA_FUNC(089CA8C0, tail_3a64_random_2e04_16) {
    static const uint32_t b[6] = { 0x089CA918u, 0x089CA920u, 0x089CA934u, 0x089CA944u, 0x089CA94Cu, 0x089CA960u };
    tail_3a64_random_2e04_at(c, 0x16, 0xA, 0x17, 0x1B, b);
}
SFA_FUNC(089CA988, tail_3a64_random_2e04_19) {
    static const uint32_t b[6] = { 0x089CA9E0u, 0x089CA9E8u, 0x089CA9FCu, 0x089CAA0Cu, 0x089CAA14u, 0x089CAA28u };
    tail_3a64_random_2e04_at(c, 0x19, 0xA, 0x1A, 9, b);
}

/* The end of a routine with the object in s0 and its owner in s1 (s0, s1 kept, 0x20 frame): +5 = a1 + 1
 * once a0 reaches the object's +120; the owner's +162 and +166 from the record at 0x092E88A0 (+18, +22),
 * and +10 and +314 from its +162. */
SFA_FUNC(089CE748, tail_follow_88a0) {
    c->r[6] = *B(c->r[16] + 120);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[6];
    int below = ARG(0) != 0;
    ARG(0) = 0x092F0000u;
    if (!below) {
        ARG(0) = c->r[5] + 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = 0x092F0000u;
    }
    ARG(0) = 0x092E88A0u;
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    ARG(0) = (uint32_t)S16(ARG(0) + 22);
    *H(c->r[17] + 162) = (uint16_t)c->r[5];
    *H(c->r[17] + 166) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[17] + 162);
    *H(c->r[17] + 10) = (uint16_t)ARG(0);
    *H(c->r[17] + 314) = (uint16_t)ARG(0);
    tail_s0_s1(c);
}

/* (obj, rec): 0x089CEFC8 (obj, rec); when the rec's +2 has reached the obj's +80, +5 one up and
 * 0x089D8C40 (obj, 0x1B), else 0x08821AA8 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089CFED0, efc8_reached_80_8c40_1b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = c->r[5];
    c->r[31] = 0x089CFEECu; f_089CEFC8(c);
    ARG(0) = (uint32_t)S16(c->r[17] + 2);
    c->r[5] = (uint32_t)S8(c->r[16] + 80);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x089CFF28u; f_08821AA8(c); }
    else {
        c->r[5] = *B(c->r[16] + 5);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 5) = (uint8_t)c->r[5];
        c->r[5] = 0x1B; c->r[31] = 0x089CFF18u; f_089D8C40(c);
    }
    tail_s0_s1(c);
}

/* (obj, rec): when the rec's +2 has reached the obj's +120, +5 one up and +82 from +80; then 0x08821AA8
 * and 0x088215C4 (0x20 frame). */
SFA_FUNC(089D0ADC, reached_120_82_from_80) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 120);
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = (uint32_t)S8(c->r[16] + 80) << 24;
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 24);
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089D0B2Cu; f_08821AA8(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089D0B34u; f_088215C4(c);
    frame_s0_out(c);
}

void f_08821044(Cpu *c); void f_089CF0A4(Cpu *c);

/* (obj): 0x08821044; once y (+22) is not past its floor (+132) (compared as half-words), y the floor,
 * +5 one up and 0x089D8C40 (obj, 0); else 0x08821AA8 (0x20 frame). Three copies. */
static void f1044_land_8c40_0_at(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b_else) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f_08821044(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) & 0xFFFF;
    c->r[5] &= 0xFFFF;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = b_else; f_08821AA8(c); frame_s0_out(c); return; }
    c->r[5] = *B(c->r[16] + 5);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[5] + 1;
    *B(c->r[16] + 5) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; c->r[5] = 0; c->r[31] = b2; f_089D8C40(c);
    frame_s0_out(c);
}
SFA_FUNC(089D3A5C, f1044_land_8c40_0) { f1044_land_8c40_0_at(c, 0x089D3A70u, 0x089D3AA8u, 0x089D3AB8u); }
SFA_FUNC(089D41B8, f1044_land_8c40_0_b) { f1044_land_8c40_0_at(c, 0x089D41CCu, 0x089D4204u, 0x089D4214u); }
SFA_FUNC(089D4260, f1044_land_8c40_0_c) { f1044_land_8c40_0_at(c, 0x089D4274u, 0x089D42ACu, 0x089D42BCu); }

/* (obj): 0x08821044; once y (+22) is not past its floor (+132) (as half-words), y the floor, +5 one up
 * and 0x08821AA8; before that 0x08821AA8 only while its +77 is clear (0x20 frame). */
SFA_FUNC(089D18C0, f1044_land_or_1aa8_by_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089D18D4u; f_08821044(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) & 0xFFFF;
    c->r[5] &= 0xFFFF;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 5);
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[5] + 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x089D1908u; f_08821AA8(c);
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089D1920u; f_08821AA8(c); }
    }
    frame_s0_out(c);
}

/* (obj): y (+20) by +100 and 0x089CF0A4; unless its +78 is set, +5 one up, +100 from +96 and +88 =
 * -+96; then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D1A64, fall_f0a4_unless_78) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 20);
    c->r[6] = *W(c->r[16] + 100);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += c->r[6];
    *W(c->r[16] + 20) = c->r[5];
    c->r[31] = 0x089D1A88u; f_089CF0A4(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = *W(c->r[16] + 96);
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        *W(c->r[16] + 100) = c->r[5];
        ARG(0) = 0 - c->r[5];
        c->r[5] = c->r[16] + 0x58;
        *W(c->r[5]) = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089D1ABCu; f_08821AA8(c);
    frame_s0_out(c);
}

/* (obj, rec): when the rec's +2 has reached the obj's +120, +5 one up, +132 from y (+22), +127 and +121
 * cleared and 0x089D8C40 (obj, 0x1A); else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D2580, reached_120_8c40_1a_b) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 120);
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = 0x089D25E0u; f_08821AA8(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 5);
    c->r[6] = (uint32_t)S16(ARG(0) + 22);
    c->r[5] += 1;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    *H(ARG(0) + 132) = (uint16_t)c->r[6];
    *B(ARG(0) + 127) = 0;
    *B(ARG(0) + 121) = 0;
    c->r[5] = 0x1A; c->r[31] = 0x089D25CCu; f_089D8C40(c);
    frame_out(c);
}

/* (obj, rec): x (+16) by +96; when the rec's +2 has reached the obj's +80, +5 one up, turned round
 * (+11) and 0x089D8C40 (obj, 0); else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D43A4, slide_reached_80_turn_8c40) {
    c->r[29] -= 0x20;
    c->r[6] = *W(ARG(0) + 16);
    c->r[7] = *W(ARG(0) + 96);
    c->r[8] = (uint32_t)S8(ARG(0) + 80);
    c->r[6] += c->r[7];
    *W(ARG(0) + 16) = c->r[6];
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[8];
    if (c->r[5] != 0) { c->r[31] = 0x089D4404u; f_08821AA8(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 5);
    c->r[6] = *B(ARG(0) + 11);
    c->r[5] += 1;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[5] = c->r[6] ^ 1;
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
    c->r[5] = 0; c->r[31] = 0x089D43F0u; f_089D8C40(c);
    frame_out(c);
}

/* (obj, rec): when the rec's +2 has reached the obj's +120, +5 one up, +92 = -+96 and 0x089D8C40 (obj,
 * 0x11); else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D71FC, reached_120_back_8c40_11) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 120);
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = 0x089D725Cu; f_08821AA8(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 5);
    c->r[6] = *W(ARG(0) + 96);
    c->r[5] += 1;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[5] = 0 - c->r[6];
    c->r[6] = ARG(0) + 0x58;
    *W(c->r[6] + 4) = c->r[5];
    c->r[5] = 0x11; c->r[31] = 0x089D7248u; f_089D8C40(c);
    frame_out(c);
}

/* (obj): once y (+22) is above +34, +5 one up, y set to +34, its speeds (+96, +100, +104, +108)
 * cleared, +82 = 60 and 0x089D8C40 (obj, +73) (0x20 frame). */
SFA_FUNC(089D76F0, up_to_34_stop_8c40_by_73) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 22);
    c->r[5] = (uint32_t)S16(ARG(0) + 34);
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] = (int32_t)c->r[6] < (int32_t)c->r[5];
    if (c->r[6] != 0) {
        c->r[6] = *B(ARG(0) + 5);
        *H(ARG(0) + 22) = (uint16_t)c->r[5];
        c->r[5] = c->r[6] + 1;
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
        *W(ARG(0) + 108) = 0;
        c->r[5] = (uint32_t)S8(ARG(0) + 73);
        *W(ARG(0) + 100) = 0;
        *W(ARG(0) + 104) = 0;
        c->r[5] <<= 24;
        c->r[6] = 0x3C;
        *W(ARG(0) + 96) = 0;
        c->r[5] = (uint32_t)((int32_t)c->r[5] >> 24);
        *H(ARG(0) + 82) = 0x3C;
        c->r[5] &= 0xFFFF;
        c->r[31] = 0x089D7748u; f_089D8C40(c);
    }
    frame_out(c);
}

/* (obj, rec): +5 one up, +132 from y (+22), +34 from x (+18), +32 = +100 >> 8, +82 cleared; +5 one more
 * up when the rec's +2 has reached its +120. */
SFA_FUNC(089D7C54, keep_place_next_by_120) {
    c->r[6] = *B(ARG(0) + 5);
    c->r[7] = (uint32_t)S16(ARG(0) + 22);
    c->r[6] += 1;
    *B(ARG(0) + 5) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)S16(ARG(0) + 18);
    c->r[8] = *W(ARG(0) + 100);
    *H(ARG(0) + 132) = (uint16_t)c->r[7];
    *H(ARG(0) + 34) = (uint16_t)c->r[6];
    c->r[6] = (uint32_t)((int32_t)c->r[8] >> 8);
    *H(ARG(0) + 32) = (uint16_t)c->r[6];
    c->r[6] = *B(ARG(0) + 120);
    *H(ARG(0) + 82) = 0;
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    if (c->r[5] != 0) return;
    c->r[5] = *B(ARG(0) + 5) + 1u;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
}

/* (obj, rec): until the rec's +2 reaches its +120, x (+18) jitters one either side of +34 (by +82's
 * bit 0, +82 counting up); then x back to +34 and +5 one up. */
SFA_FUNC(089D7CB4, jitter_until_120) {
    c->r[6] = *B(ARG(0) + 120);
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] = (int32_t)c->r[5] < (int32_t)c->r[6];
    c->r[5] = (uint32_t)S16(ARG(0) + 34);
    if (c->r[6] == 0) {
        c->r[6] = *B(ARG(0) + 5);
        *H(ARG(0) + 18) = (uint16_t)c->r[5];
        c->r[5] = c->r[6] + 1;
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
        return;
    }
    c->r[6] = (uint32_t)S16(ARG(0) + 82);
    c->r[7] = c->r[6] & 1;
    c->r[5] = c->r[7] != 0 ? c->r[5] - 1 : c->r[5] + 1;
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = c->r[6] + 1;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
}

/* (obj, rec): once the rec's +2 has reached the obj's +118, the handler the table at 0x08AB6D40 holds
 * for its +3, called (obj, rec) (0x20 frame). */
SFA_FUNC(089DC1E0, reached_118_step_by_3) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 118);
    c->r[7] = c->r[5];
    c->r[5] = (uint32_t)S16(c->r[7] + 2);
    c->r[6] = (int32_t)c->r[5] < (int32_t)c->r[6];
    c->r[5] = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[7];
    if (c->r[6] == 0) {
        c->r[6] = ARG(0);
        ARG(0) = *B(c->r[5] + 3);
        c->r[7] = 0x08AB6D40u;
        c->r[7] = *W((ARG(0) << 2) + c->r[7]);
        ARG(0) = c->r[5];
        c->r[5] = c->r[6];
        c->r[31] = 0x089DC238u; rt_call_indirect(c, c->r[7]);
    }
    frame_out(c);
}

void f_0887C614(Cpu *c);

/* (obj): step (+4) one up; in the record its +88 points to, the five half-words +2..+10 each lose
 * the one ten bytes on (+12..+20). */
SFA_FUNC(0883FD44, next_sub_5_halves) {
    c->r[5] = *B(ARG(0) + 4) + 1u;
    c->r[6] = *W(ARG(0) + 88);
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    for (int i = 0; i < 5; i++) {
        uint32_t v = (uint32_t)S16(c->r[6] + 2 + 2 * i) - (uint32_t)S16(c->r[6] + 12 + 2 * i);
        *H(c->r[6] + 2 + 2 * i) = (uint16_t)v;
        if (i == 3) c->r[5] = v;
        if (i == 4) ARG(0) = v;
    }
    c->r[7] = (uint32_t)S16(c->r[6] + 20);
}

/* (obj): step (+4) one up and set up: shown (+1 = 1), +148 = 3, +86 = 0x1D, +164 = 0, +24 = 5, +9 = 3,
 * +13, +12, +38, +11 cleared, +14 = 2, +84 = 0xCE. */
SFA_FUNC(088466B0, next_set_up_84_ce) {
    c->r[5] = *B(ARG(0) + 4);
    c->r[7] = 1;
    c->r[5] += 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    c->r[5] = 3;
    *B(ARG(0) + 1) = 1;
    c->r[7] = 0x1D;
    *W(ARG(0) + 148) = 3;
    *H(ARG(0) + 86) = 0x1D;
    c->r[5] = 5;
    *W(ARG(0) + 164) = 0;
    c->r[7] = 3;
    *H(ARG(0) + 24) = 5;
    c->r[6] = 0;
    *B(ARG(0) + 9) = 3;
    *B(ARG(0) + 13) = 0;
    c->r[5] = 0;
    *B(ARG(0) + 12) = 0;
    *H(ARG(0) + 38) = 0;
    c->r[6] = 2;
    *B(ARG(0) + 11) = 0;
    c->r[5] = 0xCE;
    *B(ARG(0) + 14) = 2;
    *H(ARG(0) + 84) = 0xCE;
}

/* (obj): moves by the pair of words for its +78 at 0x08A153B8: x (+16) by the first (turned round
 * while x (+18) is below 0x401), y (+20) by the second (turned round while y (+22) is below 0xC1). */
SFA_FUNC(0884F764, drift_by_78_53b8) {
    c->r[5] = (uint32_t)S8(ARG(0) + 78);
    c->r[6] = 0x08A10000u;
    c->r[5] <<= 3;
    c->r[6] = 0x08A153B8u;
    c->r[5] += c->r[6];
    c->r[6] = *W(c->r[5]);
    c->r[5] = *W(c->r[5] + 4);
    c->r[7] = (uint32_t)S16(ARG(0) + 18) - 0x3B0;
    c->r[7] = (int32_t)c->r[7] < 81;
    if (c->r[7] != 0) c->r[6] = 0 - c->r[6];
    c->r[7] = (uint32_t)S16(ARG(0) + 22) - 0x40;
    c->r[7] = (int32_t)c->r[7] < 129;
    if (c->r[7] != 0) c->r[5] = 0 - c->r[5];
    c->r[7] = *W(ARG(0) + 16);
    c->r[8] = *W(ARG(0) + 20);
    c->r[6] = c->r[7] + c->r[6];
    *W(ARG(0) + 16) = c->r[6];
    c->r[5] = c->r[8] + c->r[5];
    *W(ARG(0) + 20) = c->r[5];
}

/* (fighter): while its +508 is below 64, +7 one up, facing (+11) from +697 and 0x0886163C (fighter, 0);
 * else x (+18) 3 its way and 0x08861848 (0x20 frame). */
SFA_FUNC(0885F2D0, by_508_163c_or_step_3) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 508);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (int32_t)c->r[5] < 64;
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 7);
        c->r[6] = (uint32_t)S8(ARG(0) + 697);
        c->r[5] += 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        *B(ARG(0) + 11) = (uint8_t)c->r[6];
        c->r[5] = 0; c->r[31] = 0x0885F304u; f_0886163C(c);
        frame_out(c);
        return;
    }
    c->r[6] = *B(ARG(0) + 11);
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    c->r[5] += c->r[6] != 0 ? 3 : 0xFFFFFFFDu;
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[31] = 0x0885F334u; f_08861848(c);
    frame_out(c);
}

/* (fighter): 0x08862004; when it says so, +7 one up, it lands (y +20 its floor +132; +100, +108, +73
 * cleared), 0x0887C614 and 0x0886163C (fighter, 0x11); else 0x08861848 (0x20 frame). */
SFA_FUNC(088608AC, f2004_land_stop_c614_163c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x088608C0u; f_08862004(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08860910u; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] << 16;
    *W(c->r[16] + 20) = ARG(0);
    *W(c->r[16] + 100) = 0;
    *W(c->r[16] + 108) = 0;
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x088608F4u; f_0887C614(c);
    ARG(0) = c->r[16]; c->r[5] = 0x11; c->r[31] = 0x08860900u; f_0886163C(c);
    frame_s0_out(c);
}

/* (fighter): v0 = 1 when its +508 is at most +495 and its height over its owner (+22 against the
 * owner's +92 +22) is within the band of +494 either side; else 0. */
SFA_FUNC(08876B7C, in_reach_by_494_495) {
    c->r[5] = (uint32_t)S8(ARG(0) + 495) & 0xFFFF;
    c->r[6] = (uint32_t)S16(ARG(0) + 508);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    if (c->r[5] != 0) { c->r[2] = 0; return; }
    c->r[5] = (uint32_t)S8(ARG(0) + 494);
    c->r[6] = *W(ARG(0) + 92);
    ARG(0) = (uint32_t)S16(ARG(0) + 22);
    c->r[6] = (uint32_t)S16(c->r[6] + 22);
    c->r[5] &= 0xFFFF;
    ARG(0) = (ARG(0) - c->r[6]) & 0xFFFF;
    ARG(0) = (ARG(0) + c->r[5]) & 0xFFFF;
    c->r[5] = (c->r[5] << 1) & 0xFFFF;
    c->r[2] = ((int32_t)c->r[5] < (int32_t)ARG(0)) ^ 1;
}

void f_0887A10C(Cpu *c); void f_08879C8C(Cpu *c); void f_08821330(Cpu *c); void f_088219B0(Cpu *c);
void f_0887DD04(Cpu *c); void f_0887DCCC(Cpu *c); void f_0880AEA8(Cpu *c);

/* (fighter, rec): 0x08879C8C (fighter, rec) when its +536 or +228 is set, else 0x0887A10C (fighter,
 * rec) (0x20 frame). */
SFA_FUNC(088791E8, by_536_228_9c8c_or_a10c) {
    c->r[29] -= 0x20;
    c->r[6] = c->r[5];
    c->r[7] = *B(ARG(0) + 536);
    c->r[5] = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[6];
    if (c->r[7] != 0) {
        c->r[6] = ARG(0); ARG(0) = c->r[5]; c->r[5] = c->r[6];
        c->r[31] = 0x0887923Cu; f_08879C8C(c);
        frame_out(c);
        return;
    }
    c->r[6] = *W(c->r[5] + 228);
    int set = c->r[6] != 0;
    c->r[6] = ARG(0);
    ARG(0) = c->r[5];
    c->r[5] = c->r[6];
    if (set) { c->r[31] = 0x08879254u; f_08879C8C(c); }
    else { c->r[31] = 0x08879220u; f_0887A10C(c); }
    frame_out(c);
}

/* (fighter, rec): 0x08879C8C (fighter, rec + 2) when its owner's (+92) height (+22) is past (or, with
 * `above`, short of) the owner's floor (+132) raised by the rec's half-word, else 0x0887A10C (fighter,
 * rec + 2) (0x20 frame). Two copies. */
static void by_owner_height_at(Cpu *c, int above, uint32_t b_a10c, uint32_t b_9c8c) {
    c->r[29] -= 0x20;
    c->r[6] = *H(c->r[5]);
    c->r[7] = *W(ARG(0) + 92);
    c->r[8] = (uint32_t)S16(c->r[7] + 132);
    c->r[9] = c->r[5] + 2;
    c->r[5] = (c->r[6] + c->r[8]) & 0xFFFF;
    c->r[6] = (uint32_t)S16(c->r[7] + 22);
    c->r[6] = above ? (int32_t)c->r[6] < (int32_t)c->r[5] : (int32_t)c->r[5] < (int32_t)c->r[6];
    c->r[5] = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    int yes = c->r[6] != 0;
    ARG(0) = c->r[9];
    c->r[6] = ARG(0);
    ARG(0) = c->r[5];
    c->r[5] = c->r[6];
    if (yes) { c->r[31] = b_9c8c; f_08879C8C(c); }
    else { c->r[31] = b_a10c; f_0887A10C(c); }
    frame_out(c);
}
SFA_FUNC(08879428, by_owner_height_below) { by_owner_height_at(c, 0, 0x08879470u, 0x0887948Cu); }
SFA_FUNC(08879498, by_owner_height_above) { by_owner_height_at(c, 1, 0x088794E0u, 0x088794FCu); }

/* (obj): unless the round's +78 is set: 0x0887DCCC when bit 7 of its +75 is set; else y (+22) 0x80
 * below what 0x08821330 answers and 0x088219B0; then 0x0887DD04 (0x20 frame). */
SFA_FUNC(0887DBDC, follow_1330_y_or_dccc) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(0x092E1228u + 78);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = 0x0887DC44u; f_0887DCCC(c); frame_s0_out(c); return; }
        ARG(0) = c->r[16]; c->r[31] = 0x0887DC10u; f_08821330(c);
        c->r[5] = (uint32_t)S16(c->r[2] + 22);
        ARG(0) = c->r[16];
        c->r[5] += 0x80;
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        c->r[31] = 0x0887DC24u; f_088219B0(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0887DC2Cu; f_0887DD04(c);
    frame_s0_out(c);
}

/* (obj): while its count at +82 runs, its picture (+84) blinks between 0x15D and 0x8000 (bit 1 of the
 * count); after that +84 counts up, and from 355 on its step (+4) goes one up. */
SFA_FUNC(088A9198, blink_then_count_84) {
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    if (c->r[5] != 0) {
        c->r[5] -= 1;
        *H(ARG(0) + 82) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)S16(ARG(0) + 82);
        c->r[6] = c->r[5] & 2;
        c->r[6] = c->r[6] == 0 ? 0x15D : 0x8000;
        *H(ARG(0) + 84) = (uint16_t)c->r[6];
    }
    if (c->r[5] != 0) return;
    c->r[5] = *H(ARG(0) + 84) + 1u;
    *H(ARG(0) + 84) = (uint16_t)c->r[5];
    c->r[5] = *H(ARG(0) + 84);
    c->r[5] = (int32_t)c->r[5] < 355;
    if (c->r[5] != 0) return;
    c->r[5] = *B(ARG(0) + 4) + 1u;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
}

/* (k): 0x0880AEA8 (1, a 32-byte record on the stack of 0x7FFF7FFF words with the first's low half
 * cleared, k, 0x1E, 1) (0x50 frame). */
SFA_FUNC(088AC420, aea8_blank_record) {
    c->r[29] -= 0x50;
    c->r[7] = (uint32_t)((int32_t)(ARG(0) << 24) >> 24);
    c->r[5] = 0x7FFF7FFFu;
    c->r[6] = 0;
    ARG(0) = c->r[29];
    *W(c->r[29] + 64) = c->r[31];
    do {
        *W(ARG(0) + 32) = c->r[5];
        c->r[6] += 1;
        c->r[8] = c->r[6] < 8u;
        ARG(0) += 4;
    } while (c->r[8] != 0);
    ARG(0) = *W(c->r[29] + 32);
    c->r[5] = 0xFFFF0000u;
    ARG(0) &= c->r[5];
    *W(c->r[29] + 32) = ARG(0);
    c->r[6] = c->r[7];
    c->r[5] = c->r[29] + 0x20;
    ARG(0) = 1;
    c->r[7] = 0x1E;
    c->r[8] = 1; c->r[31] = 0x088AC47Cu; f_0880AEA8(c);
    c->r[31] = *W(c->r[29] + 64);
    c->r[29] += 0x50;
}

void f_0880A6CC(Cpu *c); void f_088EB790(Cpu *c); void f_08861BCC(Cpu *c);

/* The end of a routine with the record in s0 (s0 kept at 32, 0x30 frame): 0x0880A6CC (the word at
 * 0x08A3F698 + o, 2, x, 0x60, 0xA when a0's +46 is set, else 0xB), then +129 = 1 and +93 cleared unless
 * 0x088EB790 (n) says so. Two copies. */
static void tail_a6cc_by_46_b790_at(Cpu *c, int o, uint32_t x, uint32_t n, uint32_t bA, uint32_t bB, uint32_t b790) {
    c->r[5] = (uint32_t)S8(ARG(0) + 46);
    ARG(0) = *W(0x08A3F698u + o);
    uint32_t k = c->r[5] != 0 ? 0xA : 0xB, back = c->r[5] != 0 ? bA : bB;
    c->r[5] = 2;
    c->r[6] = x;
    c->r[7] = 0x60;
    c->r[8] = k; c->r[31] = back; f_0880A6CC(c);
    ARG(0) = n; c->r[31] = b790; f_088EB790(c);
    int yes = c->r[2] != 0;
    ARG(0) = 1;
    if (!yes) { *B(c->r[16] + 129) = 1; *B(c->r[16] + 93) = 0; }
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}
SFA_FUNC(088EBABC, tail_a6cc_by_46_b790_4) { tail_a6cc_by_46_b790_at(c, 12, 0xA0, 4, 0x088EBB00u, 0x088EBAE4u, 0x088EBB54u); }
SFA_FUNC(088EBBCC, tail_a6cc_by_46_b790_5) { tail_a6cc_by_46_b790_at(c, 20, 0x68, 5, 0x088EBC10u, 0x088EBBF4u, 0x088EBC64u); }

/* (obj): step (+4) one up, the eight half-words at 0x08B02E2C cleared, then 0x0880AEA8 (0, the word at
 * 0x092D9E48, 0, 0, 0x10) (0x30 frame). */
SFA_FUNC(088BFF94, next_clear_2e2c_aea8) {
    c->r[29] -= 0x30;
    c->r[5] = *B(ARG(0) + 4) + 1u;
    c->r[6] = 0x08B00000u;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    ARG(0) = 0x08B02E2Cu;
    for (int o = 14; o >= 2; o -= 2) *H(ARG(0) + o) = 0;
    ARG(0) = 0x092E0000u;
    *H(c->r[6] + 11820) = 0;
    ARG(0) = 0x092D9E00u;
    c->r[5] = *W(ARG(0) + 72);
    ARG(0) = 0;
    c->r[6] = 0;
    c->r[7] = 0;
    *W(c->r[29] + 32) = c->r[31];
    c->r[8] = 0x10; c->r[31] = 0x088BFFF0u; f_0880AEA8(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (obj): while its +78 is below 2, every 4th frame (+82 counting to 4) its picture index +84 goes round
 * 0..5; then 0x088215C4 (0x20 frame). */
SFA_FUNC(088D1034, anim_84_every_4) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 78);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (int32_t)c->r[5] < 2;
    if (c->r[5] != 0) {
        c->r[5] = (uint32_t)S16(ARG(0) + 82);
        c->r[6] = 4;
        c->r[5] += 1;
        c->r[7] = c->r[5] << 16;
        *H(ARG(0) + 82) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
        if (c->r[5] == 4) {
            c->r[5] = *H(ARG(0) + 84) + 1u;
            c->r[6] = c->r[5] & 0xFFFF;
            *H(ARG(0) + 84) = (uint16_t)c->r[5];
            c->r[5] = (int32_t)c->r[6] < 6;
            if (c->r[5] == 0) *H(ARG(0) + 84) = 0;
            *H(ARG(0) + 82) = 0;
        }
    }
    c->r[31] = 0x088D1094u; f_088215C4(c);
    frame_out(c);
}

/* (fighter): its count at +82 one down while set; when it runs out the round's +11 gets the fighter's
 * bit (1 << +337); then 0x08861848 and 0x08861BCC (0x20 frame). */
SFA_FUNC(088EDB70, count_82_mark_round_11_1bcc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    *W(c->r[29] + 20) = c->r[31];
    int zero = ARG(0) == 0;
    ARG(0) -= 1;
    if (!zero) {
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        if (ARG(0) == 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 337);
            c->r[5] = 1;
            ARG(0) = c->r[5] << (ARG(0) & 31);
            c->r[5] = 0x092E1228u;
            c->r[6] = (uint32_t)S8(c->r[5] + 11);
            ARG(0) = c->r[6] | ARG(0);
            *B(c->r[5] + 11) = (uint8_t)ARG(0);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x088EDBC8u; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x088EDBD0u; f_08861BCC(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848; 0x0886469C when bit 7 of its +75 is set; else x (+18) moved by +77 its way
 * (+11) and +77 cleared (0x20 frame). */
SFA_FUNC(088F2878, f61848_469c_or_x_by_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x088F288Cu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = 0x088F28A0u; f_0886469C(c); frame_s0_out(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = (uint32_t)((int32_t)(ARG(0) << 24) >> 24);
    *B(c->r[16] + 77) = 0;
    if (c->r[5] == 0) ARG(0) = (uint32_t)((int32_t)((0 - ARG(0)) << 16) >> 16);
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    ARG(0) = c->r[5] + ARG(0);
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    frame_s0_out(c);
}

void f_0887D144(Cpu *c); void f_0886D468(Cpu *c); void f_088370D8(Cpu *c); void f_08863748(Cpu *c);
void f_0887C5CC(Cpu *c); void f_08822EAC(Cpu *c);

/* (fighter): +7 = 1, 0x0887D144, 0x0886D468, 0x088370D8, +108 = -0x6000, +100 the word for its +194 at
 * 0x08A45524, then 0x088616EC (fighter, 0x1F + +194) (0x20 frame). */
SFA_FUNC(088F4014, three_calls_jump_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 7) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x088F4034u; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[31] = 0x088F403Cu; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x088F4044u; f_088370D8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0xFFFFA000u;
    *W(c->r[16] + 108) = 0xFFFFA000u;
    c->r[6] = 0x08A45524u;
    c->r[5] = *W((ARG(0) << 2) + c->r[6]);
    ARG(0) += 0x1F;
    *W(c->r[16] + 100) = c->r[5];
    c->r[5] = ARG(0) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x088F4078u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848; unless its +77 is set, step 2, x (+18) 20 its way, 0x08863748 and 0x0887C5CC;
 * then x (+16) by +96 (0x20 frame). */
SFA_FUNC(088F4B40, f61848_step_2_x_20_slide) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x088F4B54u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    int set = ARG(0) != 0;
    ARG(0) = 2;
    if (!set) {
        *B(c->r[16] + 7) = 2;
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        c->r[6] = *B(c->r[16] + 11);
        ARG(0) = c->r[6] != 0 ? 0x14 : 0xFFFFFFECu;
        ARG(0) = c->r[5] + ARG(0);
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x088F4B88u; f_08863748(c);
        ARG(0) = c->r[16]; c->r[31] = 0x088F4B90u; f_0887C5CC(c);
    }
    ARG(0) = *W(c->r[16] + 16);
    c->r[5] = *W(c->r[16] + 96);
    ARG(0) += c->r[5];
    *W(c->r[16] + 16) = ARG(0);
    frame_s0_out(c);
}

/* (fighter): steps 1, 0, 7, 0, +236 = 6, +127 and +696 cleared, facing (+11) from +697, +573 = 30, its
 * owner's (+92) +127 = 0x1A, +777 = 1, then 0x088616EC (fighter, 0x43) (0x20 frame). */
SFA_FUNC(088F7B2C, steps_1_0_7_0_573_owner_127) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 92);
    c->r[6] = 1;
    *B(ARG(0) + 4) = 1;
    c->r[6] = 7;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 7;
    c->r[6] = 6;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 236) = 6;
    c->r[6] = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 127) = 0;
    *B(ARG(0) + 696) = 0;
    c->r[7] = 0x1E;
    *B(ARG(0) + 11) = (uint8_t)c->r[6];
    *B(ARG(0) + 573) = 0x1E;
    c->r[6] = 0x1A;
    *B(c->r[5] + 127) = 0x1A;
    c->r[5] = 1;
    *B(ARG(0) + 777) = 1;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = 0x43; c->r[31] = 0x088F7B88u; f_088616EC(c);
    frame_out(c);
}

/* (obj): one step of its flight (x +16 by +96 sped by +104, y +20 by +100 sped by +108); the high byte
 * of +82 one down, and its step (+4) one up once that is below zero. */
SFA_FUNC(08900878, fly_step_count_82_high) {
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = *W(ARG(0) + 104);
    c->r[5] += c->r[6];
    c->r[8] = *W(ARG(0) + 20);
    *W(ARG(0) + 16) = c->r[5];
    c->r[5] = c->r[6] + c->r[7];
    c->r[6] = *W(ARG(0) + 100);
    *W(ARG(0) + 96) = c->r[5];
    c->r[5] = *W(ARG(0) + 108);
    c->r[7] = (uint32_t)S16(ARG(0) + 82);
    c->r[8] += c->r[6];
    *W(ARG(0) + 20) = c->r[8];
    c->r[5] = c->r[6] + c->r[5];
    c->r[6] = c->r[7] - 0x100;
    *W(ARG(0) + 100) = c->r[5];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    if ((int32_t)c->r[5] >= 0) return;
    c->r[5] = *B(ARG(0) + 4) + 1u;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
}

/* (fighter): at +7 = 0, +262 and +7 = 1, its count at +254 one down unless +80 is set, and 0x088616EC
 * (fighter, 8); else 0x0886469C when bit 7 of its +75 is set, or 0x08861848 (0x20 frame). */
SFA_FUNC(089042B8, start_count_254_or_by_75) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    int started = c->r[5] != 0;
    c->r[5] = 1;
    if (!started) {
        *B(ARG(0) + 262) = 1;
        c->r[6] = (uint32_t)S8(ARG(0) + 80);
        *B(ARG(0) + 7) = 1;
        if (c->r[6] == 0) {
            c->r[5] = (uint32_t)S8(ARG(0) + 254) - 1;
            *B(ARG(0) + 254) = (uint8_t)c->r[5];
        }
        c->r[5] = 8; c->r[31] = 0x089042F0u; f_088616EC(c);
        frame_out(c);
        return;
    }
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    if ((int32_t)c->r[5] < 0) { c->r[31] = 0x08904324u; f_0886469C(c); }
    else { c->r[31] = 0x08904310u; f_08861848(c); }
    frame_out(c);
}

/* (fighter): when its +77 is set, +7 one up and a new object 0x08822EAC (0x76, 0xC), in use (+0 = 1,
 * +1 = 0), owned by it (+88), with +100 = -17 and +108 = 0x67; then 0x08861848 (0x20 frame). */
SFA_FUNC(08905AD4, if_77_spawn_76) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = 0x76;
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0xC; c->r[31] = 0x08905B04u; f_08822EAC(c);
        ARG(0) = c->r[2];
        c->r[5] = 1;
        if (ARG(0) != 0) {
            *B(ARG(0)) = 1;
            *B(ARG(0) + 1) = 0;
            c->r[5] = 0xFFFFFFEFu;
            *W(ARG(0) + 88) = c->r[16];
            c->r[6] = 0x67;
            *W(ARG(0) + 100) = 0xFFFFFFEFu;
            *W(ARG(0) + 108) = 0x67;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08905B34u; f_08861848(c);
    frame_s0_out(c);
}

void f_088219B0(Cpu *c); void f_08821424(Cpu *c); void f_0886DB2C(Cpu *c); void f_0886E294(Cpu *c);

/* (obj): its +78 goes round 0..31 and y (+22) bobs one up for the first half, one down for the second;
 * then 0x088219B0 and 0x08821424 (0x20 frame). */
SFA_FUNC(0890D770, bob_by_78) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 78) + 1;
    *B(c->r[16] + 78) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S8(c->r[16] + 78) & 0x1F;
    *B(c->r[16] + 78) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = 1;
    c->r[5] &= 0x10;
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] != 0) ARG(0) = 0xFFFFFFFFu;
    c->r[6] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = ARG(0);
    c->r[5] = c->r[6] + c->r[5];
    ARG(0) = c->r[16];
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    c->r[31] = 0x0890D7C4u; f_088219B0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0890D7CCu; f_08821424(c);
    frame_s0_out(c);
}

/* (fighter): when its +77 is set, +7 one up, its owner's (+92) +698 = 1, 0x0886B144 (fighter, 0x5F) and
 * +262 cleared; then 0x08861848 and 0x0886DDCC (0x20 frame). */
SFA_FUNC(08910A50, if_77_owner_698_b144_5f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 77);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = *W(c->r[16] + 92);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 7);
        c->r[6] = 1;
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *B(ARG(0) + 698) = 1;
        ARG(0) = c->r[16]; c->r[5] = 0x5F; c->r[31] = 0x08910AA4u; f_0886B144(c);
        *B(c->r[16] + 262) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x08910AB0u; f_08861848(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08910AB8u; f_0886DDCC(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x08910A74u; f_08861848(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08910A7Cu; f_0886DDCC(c);
    }
    frame_s0_out(c);
}

/* (fighter): its count at +0x33C one down (+262 cleared when it runs out); then 0x0886469C when bit 7
 * of its +75 is set, else 0x0886DB2C and 0x08861848 (0x20 frame). */
SFA_FUNC(08915A40, count_33c_by_75_469c) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x334;
    c->r[6] = (uint32_t)S8(c->r[5] + 8);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] - 1;
    c->r[6] = ARG(0) << 24;
    *B(c->r[5] + 8) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) *B(c->r[16] + 262) = 0;
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08915AA0u; f_0886469C(c); }
    else {
        ARG(0) = c->r[16]; c->r[31] = 0x08915A88u; f_0886DB2C(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08915A90u; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): steps 1, 0, 7, 0, +236 = 8, +127 cleared and its owner's (+92) +127 = 0x11, +573 = 0x15,
 * facing (+11) from +697, +194 and +196..+199 cleared, +777 = 1, +235 = 1. */
SFA_FUNC(08919004, steps_1_0_7_0_owner_127_11) {
    c->r[5] = 1;
    *B(ARG(0) + 4) = 1;
    c->r[5] = 7;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 7;
    c->r[5] = 8;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 236) = 8;
    c->r[5] = *W(ARG(0) + 92);
    *B(ARG(0) + 127) = 0;
    c->r[6] = 0x11;
    *B(c->r[5] + 127) = 0x11;
    c->r[5] = 0x15;
    c->r[6] = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 573) = 0x15;
    *B(ARG(0) + 11) = (uint8_t)c->r[6];
    *B(ARG(0) + 194) = 0;
    *B(ARG(0) + 199) = 0;
    *B(ARG(0) + 198) = 0;
    *B(ARG(0) + 197) = 0;
    c->r[5] = 1;
    *B(ARG(0) + 196) = 0;
    *B(ARG(0) + 777) = 1;
    *B(ARG(0) + 235) = 1;
}

/* (fighter): +656 cleared, +7 one up, +262 = 1, its count at +254 one down unless +80 is set, +235 and
 * +696 cleared, then 0x088616EC (fighter, 0x17, or 0x18 when bit 1 of +290 is set) (0x20 frame). */
SFA_FUNC(08922F24, up_count_254_16ec_17_18) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *B(ARG(0) + 656) = 0;
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S8(ARG(0) + 80);
    c->r[6] = 1;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 262) = 1;
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)c->r[5];
    }
    c->r[5] = *H(ARG(0) + 290);
    *B(ARG(0) + 235) = 0;
    c->r[5] &= 2;
    *B(ARG(0) + 696) = 0;
    if (c->r[5] != 0) { c->r[5] = 0x18; c->r[31] = 0x08922F74u; }
    else { c->r[5] = 0x17; c->r[31] = 0x08922F88u; }
    f_088616EC(c);
    frame_out(c);
}

/* (fighter): when bit 7 of its +75 is set, +7 one up, +820 one up, +237 cleared, +573 = 16, 0x0886E294
 * and 0x088616EC (fighter, 0x2B); else 0x08861848 (0x20 frame). */
SFA_FUNC(089280D8, by_75_up_820_e294_16ec_2b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x089280F8u; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = *W(c->r[16] + 820);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] + 1;
    *W(c->r[16] + 820) = ARG(0);
    ARG(0) = 0x10;
    *B(c->r[16] + 237) = 0;
    *B(c->r[16] + 573) = 0x10;
    ARG(0) = c->r[16]; c->r[31] = 0x0892812Cu; f_0886E294(c);
    ARG(0) = c->r[16]; c->r[5] = 0x2B; c->r[31] = 0x08928138u; f_088616EC(c);
    frame_s0_out(c);
}
