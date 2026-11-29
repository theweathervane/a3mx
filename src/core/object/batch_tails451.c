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

void f_088219B0(Cpu *c); void f_08821424(Cpu *c); void f_0892B188(Cpu *c); void f_0887D144(Cpu *c);
void f_0886CA2C(Cpu *c); void f_088370D8(Cpu *c); void f_0887C614(Cpu *c); void f_089376A8(Cpu *c);
void f_08861724(Cpu *c);

/* (obj): its step (+4) one up while the round's +42 is set or bit 7 of its +75 is set; else 0x088219B0
 * and 0x08821424 (0x20 frame). Two copies. */
static void by_round_42_75_next_at(Cpu *c, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(0x092E1228u + 42);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) >= 0) {
            ARG(0) = c->r[16]; c->r[31] = b1; f_088219B0(c);
            ARG(0) = c->r[16]; c->r[31] = b2; f_08821424(c);
            frame_s0_out(c);
            return;
        }
    }
    ARG(0) = *B(c->r[16] + 4) + 1u;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    frame_s0_out(c);
}
SFA_FUNC(0892908C, by_round_42_75_next) { by_round_42_75_next_at(c, 0x089290D0u, 0x089290D8u); }
SFA_FUNC(0892F41C, by_round_42_75_next_b) { by_round_42_75_next_at(c, 0x0892F460u, 0x0892F468u); }

/* (fighter): +7 one up, 0x0892B188, +262 = 1, 0x0887D144, 0x0886CA2C (fighter, -48), 0x088370D8, +235,
 * +194 and +552 cleared, +696 = 1, then 0x088616EC (fighter, 3) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0892C5A8, up_b188_ca2c_16ec_3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[17];
    c->r[5] += 1;
    *W(c->r[29] + 24) = c->r[31];
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[31] = 0x0892C5CCu; f_0892B188(c);
    c->r[17] = 1;
    *B(c->r[16] + 262) = 1;
    ARG(0) = c->r[16]; c->r[31] = 0x0892C5DCu; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[5] = 0xFFFFFFD0u; c->r[31] = 0x0892C5E8u; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0892C5F0u; f_088370D8(c);
    *B(c->r[16] + 235) = 0;
    *B(c->r[16] + 696) = 1;
    *B(c->r[16] + 194) = 0;
    *B(c->r[16] + 552) = 0;
    ARG(0) = c->r[16]; c->r[5] = 3; c->r[31] = 0x0892C60Cu; f_088616EC(c);
    tail_s0_s1(c);
}

/* (fighter): 0x08862004; when it says so and it is falling (+100 below zero), it lands (+235, +73
 * cleared, y +20 its floor +132), 0x0887C614, +197 = 2 and 0x0886163C (fighter, 0x11); else 0x08861848
 * (0x20 frame). */
SFA_FUNC(0892D5CC, f2004_falling_land_197_163c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0892D5E0u; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = *W(c->r[16] + 100);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            *B(c->r[16] + 235) = 0;
            ARG(0) <<= 16;
            *W(c->r[16] + 20) = ARG(0);
            *B(c->r[16] + 73) = 0;
            ARG(0) = c->r[16]; c->r[31] = 0x0892D61Cu; f_0887C614(c);
            ARG(0) = 2;
            *B(c->r[16] + 197) = 2;
            ARG(0) = c->r[16]; c->r[5] = 0x11; c->r[31] = 0x0892D630u; f_0886163C(c);
            frame_s0_out(c);
            return;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0892D5FCu; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): 0x089376A8; once y (+22) is above its floor (+132), it lands (+73, +20 cleared, y the
 * floor, +7 one up), +656 cleared, +82 = 4 and 0x08861724 (fighter, 0x14) (0x20 frame). */
SFA_FUNC(089345FC, f76a8_land_1724_14) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08934610u; f_089376A8(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *H(c->r[16] + 20) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *B(c->r[16] + 656) = 0;
        ARG(0) = 4;
        c->r[5] = c->r[16] + 0x52;
        *B(c->r[5]) = 4;
        ARG(0) = c->r[16]; c->r[5] = 0x14; c->r[31] = 0x08934658u; f_08861724(c);
    }
    frame_s0_out(c);
}

/* (fighter): 0x08862004; when it says so, +7 one up, it lands (+20 cleared, y +22 its floor +132; +73,
 * +235, +262 cleared), 0x0887C614 and 0x088616EC (fighter, 5); else 0x08861848 (0x20 frame). */
SFA_FUNC(089366E8, f2004_up_land_c614_16ec_5) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089366FCu; f_08862004(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0893674Cu; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *H(c->r[16] + 20) = 0;
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    *B(c->r[16] + 73) = 0;
    *B(c->r[16] + 235) = 0;
    *B(c->r[16] + 262) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x08936730u; f_0887C614(c);
    ARG(0) = c->r[16]; c->r[5] = 5; c->r[31] = 0x0893673Cu; f_088616EC(c);
    frame_s0_out(c);
}

void f_0886D468(Cpu *c); void f_0886C8BC(Cpu *c); void f_0886DBE8(Cpu *c);

/* (fighter): 0x089376A8; once y (+22) is above its floor (+132), step 7, it lands (+73, +20, +16
 * cleared, y the floor), +262 cleared, 0x0887C614 and 0x088616EC (fighter, 0x26); else 0x08861848 (0x20
 * frame). */
SFA_FUNC(08938CCC, f76a8_land_step_7_26) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08938CE0u; f_089376A8(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    int above = c->r[5] != 0;
    c->r[5] = 7;
    if (!above) { ARG(0) = c->r[16]; c->r[31] = 0x08938D30u; f_08861848(c); frame_s0_out(c); return; }
    *B(c->r[16] + 7) = 7;
    *B(c->r[16] + 73) = 0;
    *H(c->r[16] + 20) = 0;
    *H(c->r[16] + 16) = 0;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *B(c->r[16] + 262) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x08938D14u; f_0887C614(c);
    ARG(0) = c->r[16]; c->r[5] = 0x26; c->r[31] = 0x08938D20u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): +7 one up and its speeds +96 / +100 from the pair for its +194 at 0x08A743E0 when its +193
 * is set (else 0x54000 / -0x1F000), +96 turned round when it faces left (+11 clear). */
SFA_FUNC(0893CD14, up_speeds_by_193_43e0) {
    c->r[5] = *B(ARG(0) + 7);
    c->r[6] = (uint32_t)S8(ARG(0) + 193);
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    if (c->r[6] != 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 194);
        c->r[6] = 0x08A743E0u;
        c->r[5] = (c->r[5] << 3) + c->r[6];
        c->r[7] = *W(c->r[5] + 4);
        c->r[5] = *W(c->r[5]);
        *W(ARG(0) + 100) = c->r[7];
    } else {
        c->r[5] = 0xFFFE1000u;
        *W(ARG(0) + 100) = 0xFFFE1000u;
        c->r[5] = 0x54000;
    }
    c->r[6] = *B(ARG(0) + 11);
    if (c->r[6] == 0) c->r[5] = 0 - c->r[5];
    *W(ARG(0) + 96) = c->r[5];
}

/* (fighter): 0x08861848; when bit 0 of its +77 is set, +7 one up, facing (+11) from +697, +16 and +123
 * cleared, +237 = 1 when +81 is set (else -1) (0x20 frame). */
SFA_FUNC(0894AF6C, f61848_by_77_bit0_face_237) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0894AF80u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77) & 1;
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        *H(c->r[16] + 16) = 0;
        ARG(0) = (uint32_t)S8(c->r[16] + 81);
        *B(c->r[16] + 123) = 0;
        ARG(0) = ARG(0) != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
    }
    frame_s0_out(c);
}

/* (fighter): +7 = 1, 0x0886D468, 0x088370D8, 0x0887D144, x (+18) 24 its way (+11), then 0x088616EC
 * (fighter, 0x1C + 2 x +194) (0x20 frame). */
SFA_FUNC(089516EC, three_calls_x_24_16ec_1c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 7) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0895170Cu; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08951714u; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0895171Cu; f_0887D144(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    c->r[6] = *B(c->r[16] + 11);
    ARG(0) = c->r[6] != 0 ? 0x18 : 0xFFFFFFE8u;
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[5] + ARG(0);
    c->r[5] = c->r[6] << 1;
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    c->r[5] = (c->r[5] + 0x1C) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x08951750u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): at +7 = 0, +262 and +7 = 1, its count at +254 one down unless +80 is set, and 0x088616EC
 * (fighter, 8); else 0x0886469C when bit 7 of its +75 is set, or 0x08861848 (0x20 frame). */
SFA_FUNC(08951D98, start_count_254_or_by_75_b) {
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
        c->r[5] = 8; c->r[31] = 0x08951DD0u; f_088616EC(c);
        frame_out(c);
        return;
    }
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    if ((int32_t)c->r[5] < 0) { c->r[31] = 0x08951E04u; f_0886469C(c); }
    else { c->r[31] = 0x08951DF0u; f_08861848(c); }
    frame_out(c);
}

/* (fighter): v0 = 1 after steps 1, 0, 7, 0, +236 = 0xC, +235 = 1 and 0x0886DBE8 when 0x0886C8BC says so;
 * else v0 = 0 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08953890, c8bc_steps_1_0_7_dbe8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 0;
    c->r[31] = 0x089538ACu; f_0886C8BC(c);
    int yes = c->r[2] != 0;
    ARG(0) = 1;
    if (yes) {
        *B(c->r[16] + 4) = 1;
        ARG(0) = 7;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 7;
        ARG(0) = 0xC;
        *B(c->r[16] + 7) = 0;
        c->r[5] = 1;
        *B(c->r[16] + 236) = 0xC;
        c->r[17] = 1;
        *B(c->r[16] + 235) = 1;
        ARG(0) = c->r[16]; c->r[31] = 0x089538E4u; f_0886DBE8(c);
    }
    c->r[2] = c->r[17];
    tail_s0_s1(c);
}

void f_0886BF84(Cpu *c); void f_08828C04(Cpu *c); void f_0887FD2C(Cpu *c);

/* (fighter): v0 = 1 after steps 1, 0, 7, 0, +236 = 0xA, facing (+11) from +697 and 0x0886DBE8 when
 * 0x0886BF84 says so; else v0 = 0 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08953AEC, bf84_steps_1_0_7_dbe8_a) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 0;
    c->r[31] = 0x08953B08u; f_0886BF84(c);
    int yes = c->r[2] != 0;
    ARG(0) = 1;
    if (yes) {
        *B(c->r[16] + 4) = 1;
        ARG(0) = 7;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 7;
        *B(c->r[16] + 7) = 0;
        ARG(0) = 0xA;
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 236) = 0xA;
        c->r[17] = 1;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        ARG(0) = c->r[16]; c->r[31] = 0x08953B40u; f_0886DBE8(c);
    }
    c->r[2] = c->r[17];
    tail_s0_s1(c);
}

/* (obj): its +78 goes round 0..31 and y (+22) bobs one up for the first half, one down for the second;
 * then 0x088219B0 and 0x08821424 (0x20 frame). */
SFA_FUNC(089573AC, bob_by_78_b) {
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
    c->r[31] = 0x08957400u; f_088219B0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08957408u; f_08821424(c);
    frame_s0_out(c);
}

/* (fighter): when its +251 or +254 is set and 0x0886BF84 says so, steps 1, 0, 7, 0, +236 = 6, facing
 * (+11) from +697 and 0x08828C04 (0x20 frame). */
SFA_FUNC(089586AC, by_251_254_bf84_8c04) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 251);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 254);
        if (ARG(0) == 0) { frame_s0_out(c); return; }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089586D8u; f_0886BF84(c);
    int yes = c->r[2] != 0;
    ARG(0) = 1;
    if (yes) {
        *B(c->r[16] + 4) = 1;
        ARG(0) = 7;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 7;
        *B(c->r[16] + 7) = 0;
        ARG(0) = 6;
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 236) = 6;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        ARG(0) = c->r[16]; c->r[31] = 0x0895870Cu; f_08828C04(c);
    }
    frame_s0_out(c);
}

/* (fighter): +235 and +696 cleared, +7 one up, +262 = 1, +83 = 0x1F, its count at +254 one down unless
 * +80 is set, +110 cleared, then 0x088616EC (fighter, 0x32) (0x20 frame). */
static void up_83_1f_count_254_16ec_32_at(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *B(ARG(0) + 235) = 0;
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = 1;
    *B(ARG(0) + 696) = 0;
    *B(ARG(0) + 262) = 1;
    c->r[5] = ARG(0) + 0x53;
    c->r[6] = 0x1F;
    *B(c->r[5]) = 0x1F;
    c->r[5] = (uint32_t)S8(ARG(0) + 80);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)c->r[5];
    }
    c->r[5] = ARG(0) + 0x6C;
    *H(c->r[5] + 2) = 0;
    c->r[5] = 0x32; c->r[31] = back; f_088616EC(c);
    frame_out(c);
}

/* (fighter): +543 = 2; when its +77 is below zero, +7 one up, +237 = 0 when +81 is set (else -1) and
 * 0x0887FD2C (fighter, a, b); then 0x08861848 (0x20 frame). Two copies. */
static void set_543_2_by_77_neg_fd2c_at(Cpu *c, uint32_t a, uint32_t b, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = 2;
    c->r[6] = (uint32_t)S8(ARG(0) + 77);
    *B(ARG(0) + 543) = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[6] < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        if (c->r[5] != 0) *B(c->r[16] + 237) = 0;
        else { ARG(0) = 0xFFFFFFFFu; *B(c->r[16] + 237) = 0xFF; }
        ARG(0) = c->r[16];
        c->r[5] = a;
        c->r[6] = b; c->r[31] = b1; f_0887FD2C(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b2; f_08861848(c);
    frame_s0_out(c);
}
SFA_FUNC(08959B1C, set_543_2_by_77_neg_fd2c_58) { set_543_2_by_77_neg_fd2c_at(c, 0xFFFFFFEBu, 0x58, 0x08959B70u, 0x08959B78u); }
SFA_FUNC(08959F4C, set_543_2_by_77_neg_fd2c_44) { set_543_2_by_77_neg_fd2c_at(c, 0x23, 0x44, 0x08959FA0u, 0x08959FA8u); }

void f_08961448(Cpu *c); void f_0886DEC8(Cpu *c); void f_0896A34C(Cpu *c);

/* (fighter): 0x08961448; when it answers below zero and y (+22) is not past its floor (+132), step 3,
 * it lands (y the floor, +20 and +73 cleared), +104 = -0x4000 and 0x088616EC (fighter, 0x35); else
 * 0x08861848 (0x20 frame). */
SFA_FUNC(0895D7AC, f1448_land_step_3_35) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0895D7C0u; f_08961448(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        int past = c->r[5] != 0;
        c->r[5] = 3;
        if (!past) {
            *B(c->r[16] + 7) = 3;
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            *H(c->r[16] + 20) = 0;
            ARG(0) = 0xFFFFC000u;
            *B(c->r[16] + 73) = 0;
            *W(c->r[16] + 104) = 0xFFFFC000u;
            ARG(0) = c->r[16]; c->r[5] = 0x35; c->r[31] = 0x0895D800u; f_088616EC(c);
            frame_s0_out(c);
            return;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0895D810u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): +74 = 1 and 0x08861848 when its +77 is set; then 0x08961448, and 0x0886469C when that
 * answers below zero and y (+22) is not past its floor (+132), else 0x08861848 (0x20 frame). */
SFA_FUNC(0895FB34, if_77_74_then_1448_469c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = 1;
        *B(c->r[16] + 74) = 1;
        ARG(0) = c->r[16]; c->r[31] = 0x0895FB5Cu; f_08861848(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0895FB64u; f_08961448(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0895FB98u; f_0886469C(c); frame_s0_out(c); return; }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0895FB88u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848; when its +77 is set, +7 one up, its speeds set (+96 -0x10000, +100 0x40000,
 * +104 0, +108 -0x7000) and 0x0886DDCC; else 0x0886DEC8 (0x20 frame). */
SFA_FUNC(0896092C, f61848_if_77_jump_ddcc_or_dec8_c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08960940u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0896098Cu; f_0886DEC8(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 0xFFFF0000u;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[16] + 96) = 0xFFFF0000u;
    ARG(0) = 0x40000;
    *W(c->r[16] + 100) = 0x40000;
    ARG(0) = 0xFFFF9000u;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 108) = 0xFFFF9000u;
    ARG(0) = c->r[16]; c->r[31] = 0x0896097Cu; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (fighter): x (+16) by +96; once it reaches the target x (+108), it is set there, +6 one up, +82 = 15
 * and 0x088616EC (fighter, 0x33) (0x20 frame). */
SFA_FUNC(08961E88, slide_to_108_up_6) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16);
    c->r[7] = *W(ARG(0) + 96);
    c->r[5] += c->r[7];
    *W(ARG(0) + 16) = c->r[5];
    c->r[6] = 0;
    c->r[5] = *W(ARG(0) + 108);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[7] < 0) c->r[6] = 0xFFFFFFFFu;
    c->r[7] = *W(ARG(0) + 16);
    c->r[7] = c->r[5] - c->r[7];
    c->r[6] ^= c->r[7];
    if ((int32_t)c->r[6] < 0) {
        c->r[6] = *B(ARG(0) + 6) + 1u;
        c->r[7] = 0xF;
        *B(ARG(0) + 6) = (uint8_t)c->r[6];
        *W(ARG(0) + 16) = c->r[5];
        *H(ARG(0) + 82) = 0xF;
        c->r[5] = 0x33; c->r[31] = 0x08961EE4u; f_088616EC(c);
    }
    frame_out(c);
}

/* (fighter): it lands (y +22 its floor +132; +73, +20, +235 cleared) and 0x0887C614; then 0x0886469C
 * when its +373 is set, else step 4 and 0x0886163C (fighter, 0x11) (0x20 frame). */
SFA_FUNC(0896423C, land_c614_by_373) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = 0;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *B(c->r[16] + 73) = 0;
    ARG(0) = 0;
    *H(c->r[16] + 20) = 0;
    *B(c->r[16] + 235) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08964270u; f_0887C614(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    int set = ARG(0) != 0;
    ARG(0) = 4;
    if (set) { ARG(0) = c->r[16]; c->r[31] = 0x0896429Cu; f_0886469C(c); }
    else {
        *B(c->r[16] + 7) = 4;
        ARG(0) = c->r[16]; c->r[5] = 0x11; c->r[31] = 0x0896428Cu; f_0886163C(c);
    }
    frame_s0_out(c);
}

/* (fighter): 0x0896A34C; once +96 is below zero, +7 one up, +96 and +104 cleared, +100 = -0x40000, +108
 * = -0x4000 and 0x08861848; else 0x08861848 unless its +77 is set (0x20 frame). */
SFA_FUNC(089684E4, a34c_drop_when_back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089684F8u; f_0896A34C(c);
    ARG(0) = *W(c->r[16] + 96);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        *W(c->r[16] + 96) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0xFFFC0000u;
        c->r[5] = 0xFFFFC000u;
        *W(c->r[16] + 100) = 0xFFFC0000u;
        *W(c->r[16] + 108) = 0xFFFFC000u;
        ARG(0) = c->r[16]; c->r[31] = 0x08968530u; f_08861848(c);
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08968548u; f_08861848(c); }
    }
    frame_s0_out(c);
}

void f_0896F62C(Cpu *c); void f_08864888(Cpu *c); void f_088215C4(Cpu *c); void f_08978890(Cpu *c);

/* (fighter): 0x0896F62C; once it is falling (+100 below zero) and y (+22) is not past its floor (+132)
 * (as half-words), it lands there (+20, +73 cleared) and 0x08864888; else 0x08861848 (0x20 frame). */
static void falling_land_4888_at(Cpu *c, void (*fn)(Cpu *), uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; fn(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[6] = ARG(0) & 0xFFFF;
        c->r[5] &= 0xFFFF;
        c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
        if (c->r[5] == 0) {
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            *H(c->r[16] + 20) = 0;
            *B(c->r[16] + 73) = 0;
            ARG(0) = c->r[16]; c->r[31] = b2; f_08864888(c);
            frame_s0_out(c);
            return;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = b3; f_08861848(c);
    frame_s0_out(c);
}

/* (obj): while its owner's (+88) +77 is below zero: at the owner's place (x +18, y +22) with 0x088219B0
 * and 0x088215C4 while the owner is in use (+0), else its step (+4) one up (0x20 frame). */
SFA_FUNC(0897097C, follow_owner_while_77_neg) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 88);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(ARG(0));
        int off = c->r[5] == 0;
        c->r[5] = ARG(0);
        if (off) {
            ARG(0) = *B(c->r[16] + 4) + 1u;
            *B(c->r[16] + 4) = (uint8_t)ARG(0);
        } else {
            c->r[6] = (uint32_t)S16(c->r[5] + 18);
            ARG(0) = c->r[16];
            *H(c->r[16] + 18) = (uint16_t)c->r[6];
            c->r[5] = (uint32_t)S16(c->r[5] + 22);
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
            c->r[31] = 0x089709C0u; f_088219B0(c);
            ARG(0) = c->r[16]; c->r[31] = 0x089709C8u; f_088215C4(c);
        }
    }
    frame_s0_out(c);
}

/* (fighter): when its +77 is set, +7 one up, in the air (+73 = 1) and its speeds set (+100 0x50000,
 * +108 -0x6000, +104 0, +96 0x30000 its way); then 0x08861848 (0x20 frame). */
SFA_FUNC(089754A0, if_77_jump_50000_way) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 7);
        c->r[6] = 0x50000;
        c->r[5] += 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        c->r[5] = 0xFFFFA000u;
        *W(ARG(0) + 100) = 0x50000;
        *W(ARG(0) + 108) = 0xFFFFA000u;
        c->r[5] = 1;
        *W(ARG(0) + 104) = 0;
        *B(ARG(0) + 73) = 1;
        c->r[6] = *B(ARG(0) + 11);
        c->r[5] = c->r[6] != 0 ? 0x30000u : 0xFFFD0000u;
        *W(ARG(0) + 96) = c->r[5];
        c->r[31] = 0x08975504u; f_08861848(c);
    } else {
        c->r[31] = 0x089754BCu; f_08861848(c);
    }
    frame_out(c);
}

/* (fighter): when its +77 is set, +77 cleared, +7 one up, +104 = 0, +96 = 0x40000 against its way
 * (+11), 0x08861848 and 0x0886DDCC; else 0x08978890 (0x20 frame). Two copies. */
static void if_77_push_back_40000_at(Cpu *c, uint32_t b_else, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = b_else; f_08978890(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 77) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[16] + 104) = 0;
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = c->r[5] != 0 ? 0xFFFC0000u : 0x40000u;
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = b1; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f_0886DDCC(c);
    frame_s0_out(c);
}
SFA_FUNC(08975BF8, if_77_push_back_40000) { if_77_push_back_40000_at(c, 0x08975C18u, 0x08975C50u, 0x08975C58u); }
SFA_FUNC(08976148, if_77_push_back_40000_b) { if_77_push_back_40000_at(c, 0x08976168u, 0x089761A0u, 0x089761A8u); }

/* (fighter): when its +77 is set, +7 one up, +237 = 1 when +81 is set (else -1), 0x0887FD2C (fighter,
 * 0x20, 0x54) and 0x08861848; else 0x08861848 (0x20 frame). */
SFA_FUNC(08976D80, if_77_up_fd2c_54) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08976DA0u; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S8(c->r[16] + 81);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] != 0 ? 1 : 0xFFFFFFFFu;
    *B(c->r[16] + 237) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0x20;
    c->r[6] = 0x54; c->r[31] = 0x08976DD8u; f_0887FD2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08976DE0u; f_08861848(c);
    frame_s0_out(c);
}

void f_0886CA2C(Cpu *c); void f_08861674(Cpu *c);

SFA_FUNC(08977508, if_77_push_back_40000_c) { if_77_push_back_40000_at(c, 0x08977528u, 0x08977560u, 0x08977568u); }
SFA_FUNC(0897799C, if_77_push_back_40000_d) { if_77_push_back_40000_at(c, 0x089779BCu, 0x089779F4u, 0x089779FCu); }

/* (obj): while its owner's (+88) +539 is set, +5 cleared and its step (+4) one up; else the handler the
 * table at 0x08A90404 holds for its +5, called, then 0x08821424 (0x20 frame). */
SFA_FUNC(08979970, by_owner_539_next_or_step_5) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[5] + 539);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 4);
        *B(c->r[16] + 5) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        frame_s0_out(c);
        return;
    }
    ARG(0) = *B(c->r[16] + 5);
    c->r[5] = 0x08A90404u;
    c->r[5] = *W((ARG(0) << 2) + c->r[5]);
    ARG(0) = c->r[16]; c->r[31] = 0x089799B0u; rt_call_indirect(c, c->r[5]);
    ARG(0) = c->r[16]; c->r[31] = 0x089799B8u; f_08821424(c);
    frame_s0_out(c);
}

/* (fighter): 0x0886CA2C (fighter, +194); +7 = 3 when its +193 is set and +194 is 1; then 0x08861674
 * (fighter, +194 + 0xF when +193 is set, else + 0xC) (0x20 frame). */
SFA_FUNC(0897B680, ca2c_1674_by_193) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    c->r[31] = 0x0897B698u; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    if (ARG(0) != 0) {
        c->r[6] = 1;
        int one = c->r[5] == 1;
        c->r[6] = ARG(0);
        if (one) { c->r[6] = 3; *B(c->r[16] + 7) = 3; c->r[6] = ARG(0); }
    } else c->r[6] = ARG(0);
    ARG(0) = (c->r[5] + 0xC) & 0xFFFF;
    if (c->r[6] != 0) ARG(0) = (c->r[5] + 0xF) & 0xFFFF;
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x0897B6DCu; f_08861674(c);
    frame_s0_out(c);
}

/* (fighter): v0 = 0. (Reads its steps +4..+7 one after another, stopping at the first that is not 1;
 * the check of +73, +702 and +112 after them can never be reached.) */
SFA_FUNC(0897C4E8, steps_check_always_0) {
    c->r[6] = *B(ARG(0) + 4);
    c->r[5] = 1;
    c->r[2] = 0;
    if (c->r[6] != 1) return;
    static const uint8_t more[3] = { 5, 6, 7 };
    for (int i = 0; i < 3; i++) {
        c->r[7] = *B(ARG(0) + more[i]);
        if (c->r[7] != 1) return;
    }
}

/* (fighter): +196 = 5, it lands (y +20 its floor +132, +73 cleared), x (+16) to its whole pixel, all
 * four speeds cleared, 0x0887C614 and 0x088616EC (fighter, 0x2C) (0x20 frame). */
SFA_FUNC(0897E3CC, land_stop_c614_16ec_2c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = 5;
    *B(c->r[16] + 196) = 5;
    ARG(0) <<= 16;
    c->r[5] = *W(c->r[16] + 16);
    *W(c->r[16] + 20) = ARG(0);
    ARG(0) = 0xFFFF0000u;
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[5] & ARG(0);
    *W(c->r[16] + 16) = ARG(0);
    *W(c->r[16] + 96) = 0;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 100) = 0;
    *W(c->r[16] + 108) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0897E41Cu; f_0887C614(c);
    ARG(0) = c->r[16]; c->r[5] = 0x2C; c->r[31] = 0x0897E428u; f_088616EC(c);
    frame_s0_out(c);
}

void f_0898C640(Cpu *c); void f_08861BE8(Cpu *c); void f_08822EAC(Cpu *c); void f_08861A38(Cpu *c);
void f_0882196C(Cpu *c); void f_08821330(Cpu *c);

/* (obj): while +96 is set, x (+16) by it (kept in the word at 0x08B03FD8); while +104 is set too, +96
 * sped by it, and the word at 0x08B03FDC = +104 ^ the speed kept (the speeds are never cleared here:
 * the test's mask can not match). */
SFA_FUNC(0897E438, slide_keep_speed_3fd8) {
    c->r[5] = *W(ARG(0) + 96);
    if (c->r[5] == 0) return;
    c->r[7] = *W(ARG(0) + 16);
    c->r[6] = 0x08B00000u;
    c->r[7] += c->r[5];
    *W(ARG(0) + 16) = c->r[7];
    *W(0x08B03FD8u) = c->r[5];
    c->r[5] = *W(ARG(0) + 104);
    if (c->r[5] == 0) return;
    c->r[7] = *W(ARG(0) + 96);
    c->r[8] = 0x08B00000u;
    c->r[7] += c->r[5];
    *W(ARG(0) + 96) = c->r[7];
    c->r[6] = *W(0x08B03FD8u);
    *W(0x08B03FDCu) = c->r[5];
    c->r[5] ^= c->r[6];
    c->r[6] = c->r[5] < 1u;
    *W(0x08B03FDCu) = c->r[5];
    c->r[5] = c->r[6] & 0x80;
    if (c->r[5] == 0) return;
    *W(ARG(0) + 96) = 0;
    *W(ARG(0) + 104) = 0;
}

/* (obj): +12 = 0x19, +13 = 1, x (+18) by the low half of +100 (its complement facing right), y (+22) by
 * +108, then 0x0882196C (obj, the word at 0x08A90F98) (0x20 frame). */
SFA_FUNC(08980F64, nudge_picture_0f98) {
    c->r[29] -= 0x20;
    c->r[5] = 0x19;
    *B(ARG(0) + 12) = 0x19;
    c->r[6] = 1;
    c->r[5] = *W(ARG(0) + 100);
    *B(ARG(0) + 13) = 1;
    c->r[6] = *B(ARG(0) + 11);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 0xFFFF;
    if (c->r[6] != 0) c->r[5] = ~c->r[5] & 0xFFFF;
    c->r[6] = (uint32_t)S16(ARG(0) + 18);
    c->r[7] = (uint32_t)S16(ARG(0) + 22);
    c->r[5] = c->r[6] + c->r[5];
    c->r[6] = *W(ARG(0) + 108);
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = c->r[7] + c->r[6];
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    c->r[5] = *W(0x08A90F98u);
    c->r[31] = 0x08980FC0u; f_0882196C(c);
    frame_out(c);
}

/* (fighter): its facing (+11): when its +373 is set, 1 once its x (+18) is more than 0xC0 past what
 * 0x08821330 answers, else 0; otherwise by its buttons +362 (bit 1 set: 1, bit 0 alone: 0, none: kept)
 * (0x20 frame). */
SFA_FUNC(089874E0, face_by_373_or_362) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08987500u; f_08821330(c);
        *B(c->r[16] + 11) = 0;
        ARG(0) = (uint32_t)S16(c->r[2] + 18);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) += 0xC0;
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        int past = ARG(0) != 0;
        ARG(0) = 1;
        if (past) *B(c->r[16] + 11) = 1;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        c->r[5] = ARG(0) & 3;
        ARG(0) &= 2;
        if (c->r[5] != 0) {
            *B(c->r[16] + 11) = 0;
            if (ARG(0) != 0) { ARG(0) = 1; *B(c->r[16] + 11) = 1; }
        }
    }
    frame_s0_out(c);
}

/* (fighter, k): +836 = 1, +235 cleared, 0x0898C640, +96 and +104 quartered, +236 = 5, then 0x088616EC
 * (fighter, k) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0898B05C, c640_quarter_speeds_16ec) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *W(c->r[16] + 836) = 1;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = c->r[5] & 0xFFFF;
    *B(c->r[16] + 235) = 0;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0898B088u; f_0898C640(c);
    ARG(0) = *W(c->r[16] + 96);
    c->r[5] = *W(c->r[16] + 104);
    ARG(0) = (uint32_t)((int32_t)ARG(0) >> 2);
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 2);
    c->r[5] = 5;
    *W(c->r[16] + 104) = ARG(0);
    *B(c->r[16] + 236) = 5;
    ARG(0) = c->r[16]; c->r[5] = c->r[17]; c->r[31] = 0x0898B0B4u; f_088616EC(c);
    tail_s0_s1(c);
}

/* (fighter): when its +77 is set, +77 cleared and its count at +82 one down; once that is below zero,
 * +7 one up and 0x088616EC (fighter, 0x29); otherwise 0x08861848 (0x20 frame). */
SFA_FUNC(0898B934, by_77_count_82_16ec_29) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[5] = (uint32_t)S16(ARG(0) + 82);
        *B(ARG(0) + 77) = 0;
        c->r[5] -= 1;
        c->r[6] = c->r[5] << 16;
        *H(ARG(0) + 82) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
        if ((int32_t)c->r[5] < 0) {
            c->r[6] = *B(ARG(0) + 7) + 1u;
            c->r[5] = 0x29;
            *B(ARG(0) + 7) = (uint8_t)c->r[6];
            c->r[31] = 0x0898B98Cu; f_088616EC(c);
            frame_out(c);
            return;
        }
        c->r[31] = 0x0898B9A0u; f_08861848(c);
        frame_out(c);
        return;
    }
    c->r[31] = 0x0898B950u; f_08861848(c);
    frame_out(c);
}

/* (rec, fighter): 0x08861BE8 (fighter) unless bit 7 of the fighter's +75 is set; then the rec's +196
 * one up, a new object 0x08822EAC (0x44, 5) owned by the fighter, and 0x08861A38 (fighter, 0x65, 1)
 * (0x20 frame). */
SFA_FUNC(089904D4, by_75_spawn_44_1a38) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(c->r[5] + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = c->r[5];
    if ((int32_t)c->r[6] >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x089904F4u; f_08861BE8(c); frame_s0_out(c); return; }
    c->r[5] = ARG(0);
    c->r[6] = (uint32_t)S8(c->r[5] + 196) + 1;
    ARG(0) = 0x44;
    *B(c->r[5] + 196) = (uint8_t)c->r[6];
    c->r[5] = 5; c->r[31] = 0x08990518u; f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) *W(ARG(0) + 88) = c->r[16];
    ARG(0) = c->r[16];
    c->r[5] = 0x65;
    c->r[6] = 1; c->r[31] = 0x08990534u; f_08861A38(c);
    frame_s0_out(c);
}

void f_08993064(Cpu *c); void f_08999370(Cpu *c);

/* (fighter): step 5, +78 = -1, +96 = 0x10000 (-0x10000 facing right), +104 = 0, +100 = 0xA0000, +108 =
 * -0x8000, then 0x088616EC (fighter, 9 + +194) (0x20 frame). Two copies. */
static void step_5_jump_a0000_at(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = 5;
    *B(ARG(0) + 7) = 5;
    c->r[5] = *B(ARG(0) + 11);
    c->r[6] = 0xFFFFFFFFu;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 78) = 0xFF;
    c->r[5] = c->r[5] != 0 ? 0xFFFF0000u : 0x10000u;
    *W(ARG(0) + 96) = c->r[5];
    *W(ARG(0) + 104) = 0;
    c->r[5] = 0xA0000;
    c->r[6] = (uint32_t)S8(ARG(0) + 194);
    *W(ARG(0) + 100) = 0xA0000;
    c->r[7] = 0xFFFF8000u;
    c->r[5] = c->r[6] + 9;
    *W(ARG(0) + 108) = 0xFFFF8000u;
    c->r[5] &= 0xFFFF;
    c->r[31] = back; f_088616EC(c);
    frame_out(c);
}
SFA_FUNC(08991B2C, step_5_jump_a0000) { step_5_jump_a0000_at(c, 0x08991B88u); }
SFA_FUNC(08997CB0, step_5_jump_a0000_b) { step_5_jump_a0000_at(c, 0x08997D0Cu); }

/* (fighter): 0x08861848 unless its +77 is set; then, when fn says so and y (+22) is not past its floor
 * (+132), +7 one up, it lands (y +20 the floor, +73 cleared) and 0x0887C614 (0x20 frame). Two copies. */
static void land_after_check_at(Cpu *c, void (*fn)(Cpu *), uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = b1; f_08861848(c); }
    ARG(0) = c->r[16]; c->r[31] = b2; fn(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] == 0) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) <<= 16;
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            *W(c->r[16] + 20) = ARG(0);
            *B(c->r[16] + 73) = 0;
            ARG(0) = c->r[16]; c->r[31] = b3; f_0887C614(c);
        }
    }
    frame_s0_out(c);
}
SFA_FUNC(089929FC, land_after_3064) { land_after_check_at(c, f_08993064, 0x08992A1Cu, 0x08992A24u, 0x08992A60u); }
SFA_FUNC(08998D4C, land_after_9370) { land_after_check_at(c, f_08999370, 0x08998D6Cu, 0x08998D74u, 0x08998DB0u); }

/* (fighter): unless its +77 is set, +7 one up, in the air (+73 = 1), +82 = 5, +123 cleared, +104 = 0
 * and +96 the word for its +194 at 0x08A988D0; then 0x08861848 (0x20 frame). */
SFA_FUNC(08996260, unless_77_hop_by_194) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 7);
        c->r[6] = 1;
        c->r[5] += 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        c->r[7] = (uint32_t)S8(ARG(0) + 194);
        c->r[5] = 5;
        *B(ARG(0) + 73) = 1;
        *H(ARG(0) + 82) = 5;
        c->r[6] = 0x08A988D0u;
        c->r[5] = c->r[7] << 2;
        *B(ARG(0) + 123) = 0;
        c->r[5] = *W(c->r[5] + c->r[6]);
        *W(ARG(0) + 104) = 0;
        *W(ARG(0) + 96) = c->r[5];
    }
    c->r[31] = 0x089962BCu; f_08861848(c);
    frame_out(c);
}

/* (fighter): +7 one up, 0x0887D144, 0x0886D468, 0x088370D8, +108 = -0x6000, +100 the word for its +194
 * at 0x08A9C0D8, then 0x088616EC (fighter, 0x24 + +194) (0x20 frame). */
SFA_FUNC(089A0F1C, up_three_calls_jump_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[31] = 0x089A0F3Cu; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089A0F44u; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089A0F4Cu; f_088370D8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0xFFFFA000u;
    *W(c->r[16] + 108) = 0xFFFFA000u;
    c->r[6] = 0x08A9C0D8u;
    c->r[5] = *W((ARG(0) << 2) + c->r[6]);
    ARG(0) += 0x24;
    *W(c->r[16] + 100) = c->r[5];
    c->r[5] = ARG(0) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x089A0F80u; f_088616EC(c);
    frame_s0_out(c);
}

void f_089B29F8(Cpu *c); void f_0887CC68(Cpu *c); void f_0886D560(Cpu *c);

SFA_FUNC(08959614, up_83_1f_count_254_16ec_32) { up_83_1f_count_254_16ec_32_at(c, 0x08959670u); }
SFA_FUNC(089B1968, up_83_1f_count_254_16ec_32_b) { up_83_1f_count_254_16ec_32_at(c, 0x089B19C4u); }
SFA_FUNC(0896F3C0, f62c_falling_land_4888) { falling_land_4888_at(c, f_0896F62C, 0x0896F3D4u, 0x0896F410u, 0x0896F428u); }
SFA_FUNC(089B0784, b29f8_falling_land_4888) { falling_land_4888_at(c, f_089B29F8, 0x089B0798u, 0x089B07D4u, 0x089B07ECu); }

/* (fighter): 0x08862004; when it says so, it lands and stops (all four speeds and +73 cleared, y +20 its
 * floor +132); then 0x0886469C when bit 7 of its +75 is set, else 0x08861848 (0x20 frame). */
SFA_FUNC(089A1ED4, f2004_land_stop_by_75) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089A1EE8u; f_08862004(c);
    if (c->r[2] != 0) {
        *W(c->r[16] + 108) = 0;
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 100) = 0;
        *W(c->r[16] + 96) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) <<= 16;
        *W(c->r[16] + 20) = ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = 0x089A1F24u; f_0886469C(c); }
    else { ARG(0) = c->r[16]; c->r[31] = 0x089A1F34u; f_08861848(c); }
    frame_s0_out(c);
}

/* (fighter): steps 1, 0, 7, 0, +236 = 6, +127 and +696 cleared, facing (+11) from +697, +573 = 30, its
 * owner's (+92) +127 = 0x1A, +777 = 1, then 0x088616EC (fighter, 0x43) (0x20 frame). */
SFA_FUNC(089AAF64, steps_1_0_7_0_573_owner_127_b) {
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
    c->r[5] = 0x43; c->r[31] = 0x089AAFC0u; f_088616EC(c);
    frame_out(c);
}

/* (fighter): +7 one up, +194 and +552 = 2, +82 = 50, +78 from its facing (+11), +235 cleared,
 * 0x0887CC68, 0x0886D560 (fighter, -0x90), 0x088370D8, then 0x088616EC (fighter, 0x29) (0x20 frame). */
SFA_FUNC(089AD250, up_cc68_d560_16ec_29) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = 2;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 194) = 2;
    *B(c->r[16] + 552) = 2;
    ARG(0) = 0x32;
    c->r[5] = *B(c->r[16] + 11);
    *H(c->r[16] + 82) = 0x32;
    *B(c->r[16] + 78) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089AD294u; f_0887CC68(c);
    ARG(0) = c->r[16]; c->r[5] = 0xFFFFFF70u; c->r[31] = 0x089AD2A0u; f_0886D560(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089AD2A8u; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[5] = 0x29; c->r[31] = 0x089AD2B4u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): step 6, its speeds set (+100 0x40000, +108 -0x5800, +104 0, +96 0x20000 its way),
 * 0x0886CA2C (fighter, 8), 0x088616EC (fighter, 0x2F) and 0x0886DEC8 (0x20 frame). */
SFA_FUNC(089ADC14, step_6_jump_ca2c_16ec_2f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 6;
    *B(c->r[16] + 7) = 6;
    ARG(0) = 0x40000;
    c->r[5] = 0xFFFFA800u;
    *W(c->r[16] + 100) = 0x40000;
    *W(c->r[16] + 108) = 0xFFFFA800u;
    *W(c->r[16] + 104) = 0;
    c->r[5] = *B(c->r[16] + 11);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[5] != 0 ? 0x20000u : 0xFFFE0000u;
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = c->r[16]; c->r[5] = 8; c->r[31] = 0x089ADC60u; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[5] = 0x2F; c->r[31] = 0x089ADC6Cu; f_088616EC(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089ADC74u; f_0886DEC8(c);
    frame_s0_out(c);
}

void f_089B298C(Cpu *c); void f_08821368(Cpu *c); void f_08821AA8(Cpu *c); void f_089D8C40(Cpu *c);

/* (obj): 0x089B298C, then while it is within 0x1C0 to the left or 0x40 to the right of what 0x08821330
 * answers (x +18), 0x088219B0 and 0x08821424; otherwise its step (+4) one up (0x20 frame). */
SFA_FUNC(089B31B8, f298c_near_or_next) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089B31CCu; f_089B298C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089B31D4u; f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    c->r[5] = (uint32_t)S16(c->r[2] + 18);
    ARG(0) = ARG(0) - c->r[5] + 0x40;
    ARG(0) = (uint32_t)(int32_t)(int16_t)ARG(0) & 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < 513;
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 4) + 1u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x089B3204u; f_088219B0(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089B320Cu; f_08821424(c);
    }
    frame_s0_out(c);
}

/* (fighter): unless its +692 is set, it becomes 0x08821368's answer kept below 6 (the remainder); then
 * +7 one up and 0x0886163C (fighter, 0x23 + the byte for +692 at 0x08AA6FE4) (0x20 frame). */
SFA_FUNC(089B42DC, pick_692_by_6_163c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 692);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        c->r[31] = 0x089B42FCu; f_08821368(c);
        ARG(0) = 6;
        DIV(c, c->r[2], ARG(0));
        ARG(0) = c->hi;
        *B(c->r[16] + 692) = (uint8_t)ARG(0);
    }
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = (uint32_t)S8(c->r[16] + 692);
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] + 0x08AA6FE4u;
    c->r[5] = *B(ARG(0)) + 0x23u;
    ARG(0) = c->r[16]; c->r[31] = 0x089B4338u; f_0886163C(c);
    frame_s0_out(c);
}

/* (obj, rec): while its +5 is clear, +5 = 1 once the rec's +2 is no less than its +119; after that,
 * 0x088219B0 and 0x088215C4 unless bit 7 of its +75 is set, which sets its step (+4) to 2 (0x20 frame). */
SFA_FUNC(089CDA24, wait_119_then_show_by_75) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        c->r[6] = *B(c->r[16] + 119);
        c->r[5] = (uint32_t)S16(c->r[5] + 2);
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
        ARG(0) += 1;
        if (c->r[5] == 0) *B(c->r[16] + 5) = (uint8_t)ARG(0);
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        int shown = (int32_t)ARG(0) >= 0;
        ARG(0) = 2;
        if (shown) {
            ARG(0) = c->r[16]; c->r[31] = 0x089CDA80u; f_088219B0(c);
            ARG(0) = c->r[16]; c->r[31] = 0x089CDA88u; f_088215C4(c);
        } else *B(c->r[16] + 4) = 2;
    }
    frame_s0_out(c);
}

/* (obj): a jitter: when +96 is set, x (+18) by it and it is cleared; otherwise one time in 64 (by
 * 0x08821368) x one right and +96 = -1 to bring it back; then 0x088215C4 (0x20 frame). */
SFA_FUNC(089CE848, jitter_x_96) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 96);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) {
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        *W(c->r[16] + 96) = 0;
        ARG(0) = c->r[5] + ARG(0);
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
    } else {
        c->r[31] = 0x089CE880u; f_08821368(c);
        ARG(0) = c->r[2] & 0x3F;
        if (ARG(0) == 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 18);
            c->r[5] = 0xFFFFFFFFu;
            *W(c->r[16] + 96) = 0xFFFFFFFFu;
            ARG(0) += 1;
            *H(c->r[16] + 18) = (uint16_t)ARG(0);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089CE8A8u; f_088215C4(c);
    frame_s0_out(c);
}

/* (obj): its count at +82 one down; once below zero its step (+4) = 2; otherwise it blinks (+1 flipped)
 * and, while shown, 0x08821AA8 and 0x088215C4 (0x20 frame). */
SFA_FUNC(089D038C, count_82_blink_aa8) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    int done = (int32_t)ARG(0) < 0;
    ARG(0) = 2;
    if (done) { *B(c->r[16] + 4) = 2; frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 1) ^ 1u;
    *B(c->r[16] + 1) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[16] + 1);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089D03D8u; f_08821AA8(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089D03E0u; f_088215C4(c);
    }
    frame_s0_out(c);
}

/* (obj, rec): 0x08821AA8 while the rec's +2 is below its +120; then +5 one up, its floor (+132) its y
 * (+22), +88 from +100 and 0x089D8C40 (obj, 0x1F) (0x20 frame). */
SFA_FUNC(089D181C, wait_120_then_8c40_1f) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 120);
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = 0x089D1880u; f_08821AA8(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = (uint32_t)S16(ARG(0) + 22);
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[5] = *W(ARG(0) + 100);
    *H(ARG(0) + 132) = (uint16_t)c->r[6];
    c->r[6] = ARG(0) + 0x58;
    *W(c->r[6]) = c->r[5];
    c->r[5] = 0x1F; c->r[31] = 0x089D186Cu; f_089D8C40(c);
    frame_out(c);
}

void f_08821044(Cpu *c); void f_089CF0A4(Cpu *c);

/* (obj): 0x08821044 and 0x089CF0A4; while its +78 is clear, +5 one up, +82 = 0x100 and its speeds set
 * (+100 0x6000, +108 -0x200, +88 -0x6000); then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D1B84, f1044_f0a4_set_speeds_aa8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089D1B98u; f_08821044(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089D1BA0u; f_089CF0A4(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5) + 1u;
        c->r[5] = 0x100;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = 0x6000;
        *H(c->r[16] + 82) = 0x100;
        c->r[5] = 0xFFFFFE00u;
        *W(c->r[16] + 100) = 0x6000;
        *W(c->r[16] + 108) = 0xFFFFFE00u;
        ARG(0) = 0xFFFFA000u;
        c->r[5] = c->r[16] + 0x58;
        *W(c->r[5]) = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089D1BE4u; f_08821AA8(c);
    frame_s0_out(c);
}

/* (obj): x (+16) by +96; once x (+18) reaches +112 its way (+11), +5 one up and 0x089D8C40 (obj, 0x1B);
 * else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D25EC, slide_to_112_8c40_1b) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = *B(ARG(0) + 11);
    c->r[5] += c->r[6];
    *W(ARG(0) + 16) = c->r[5];
    c->r[6] = (uint32_t)S16(ARG(0) + 112);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    if (c->r[7] != 0) c->r[6] = (int32_t)c->r[5] < (int32_t)c->r[6];
    else c->r[6] = (int32_t)c->r[6] < (int32_t)c->r[5];
    if (c->r[6] != 0) { c->r[31] = 0x089D2650u; f_08821AA8(c); frame_out(c); return; }
    c->r[6] = *B(ARG(0) + 5) + 1u;
    c->r[5] = 0x1B;
    *B(ARG(0) + 5) = (uint8_t)c->r[6];
    c->r[31] = 0x089D263Cu; f_089D8C40(c);
    frame_out(c);
}

/* (obj): 0x08821044; once y (+22) is not past its floor (+132) (as half-words), it lands there (+20
 * cleared), +5 one up and 0x089D8C40 (obj, 0x13); else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D2BAC, f1044_land_8c40_13) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089D2BC0u; f_08821044(c);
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
        *H(c->r[16] + 20) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x13; c->r[31] = 0x089D2BFCu; f_089D8C40(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x089D2C0Cu; f_08821AA8(c);
    }
    frame_s0_out(c);
}

/* (obj): 0x08821044; once y (+22) is not past its floor (+132) (as half-words), +5 one up, +82 = 3 and
 * 0x089D8C40 (obj, 0); else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D3980, f1044_floor_8c40_0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089D3994u; f_08821044(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132) & 0xFFFF;
    c->r[5] = (uint32_t)S16(c->r[16] + 22) & 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5) + 1u;
        c->r[5] = 3;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        *H(c->r[16] + 82) = 3;
        ARG(0) = c->r[16]; c->r[5] = 0; c->r[31] = 0x089D39D0u; f_089D8C40(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x089D39E0u; f_08821AA8(c);
    }
    frame_s0_out(c);
}

/* (obj): its count at +82 one down; once below zero, +5 one up, its speeds set (+96 -0x20000, +104 0,
 * +100 0xA0000, +108 -0x3800) and 0x089D8C40 (obj, 0); else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D57B0, count_82_jump_8c40_0) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x089D5814u; f_08821AA8(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = 0xFFFE0000u;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    *W(ARG(0) + 96) = 0xFFFE0000u;
    *W(ARG(0) + 104) = 0;
    c->r[5] = 0xA0000;
    c->r[6] = 0xFFFFC800u;
    *W(ARG(0) + 100) = 0xA0000;
    *W(ARG(0) + 108) = 0xFFFFC800u;
    c->r[5] = 0; c->r[31] = 0x089D5800u; f_089D8C40(c);
    frame_out(c);
}

/* (obj, rec): 0x08821AA8 while the rec's +2 is below its +120; then +5 one up, +78 = 3 and 0x089D8C40
 * (obj, its +136) (0x20 frame). */
SFA_FUNC(089D5948, wait_120_then_8c40_136) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 120);
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = 0x089D59ACu; f_08821AA8(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = (uint32_t)S8(ARG(0) + 136);
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[5] = c->r[6];
    c->r[7] = 3;
    *B(ARG(0) + 78) = 3;
    c->r[5] &= 0xFFFF;
    c->r[31] = 0x089D5998u; f_089D8C40(c);
    frame_out(c);
}

void f_089DC074(Cpu *c); void f_089DA5DC(Cpu *c);

/* (obj, rec): 0x08821AA8 while the rec's +2 is below its +120; then +5 one up, it turns round (+11
 * flipped), +82 = 4 and 0x089D8C40 (obj, 0) (0x20 frame). */
SFA_FUNC(089D5D4C, wait_120_turn_8c40_0) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 120);
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = 0x089D5DB0u; f_08821AA8(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = *B(ARG(0) + 11);
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[5] = c->r[6] ^ 1;
    c->r[6] = 4;
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
    *H(ARG(0) + 82) = 4;
    c->r[5] = 0; c->r[31] = 0x089D5D9Cu; f_089D8C40(c);
    frame_out(c);
}

/* (obj): its count at +82 one down; once below zero, +5 one up, +82 from its +138 and 0x089D8C40 (obj,
 * its +80); else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D6448, count_82_8c40_80) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x089D64ACu; f_08821AA8(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = (uint32_t)S8(ARG(0) + 138) << 24;
    c->r[7] = (uint32_t)S8(ARG(0) + 80);
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 24);
    c->r[6] = c->r[7] << 24;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 24) & 0xFFFF;
    c->r[31] = 0x089D6498u; f_089D8C40(c);
    frame_out(c);
}

/* (obj): when its +77 is set, +77 cleared and its count at +82 one down; at zero, +5 one up, its child's
 * (+88) step (+4) = 2, +88 cleared and 0x089D8C40 (obj, +116 + 1) (0x20 frame). */
SFA_FUNC(089D79E4, if_77_count_82_drop_child_8c40) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[5] = (uint32_t)S16(ARG(0) + 82);
        *B(ARG(0) + 77) = 0;
        c->r[5] -= 1;
        c->r[6] = c->r[5] << 16;
        *H(ARG(0) + 82) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
        if (c->r[5] == 0) {
            c->r[5] = *B(ARG(0) + 5) + 1u;
            c->r[6] = *W(ARG(0) + 88);
            *B(ARG(0) + 5) = (uint8_t)c->r[5];
            c->r[5] = 2;
            *B(c->r[6] + 4) = 2;
            c->r[5] = *B(ARG(0) + 116);
            *W(ARG(0) + 88) = 0;
            c->r[5] = (c->r[5] + 1) & 0xFFFF;
            c->r[31] = 0x089D7A44u; f_089D8C40(c);
        }
    }
    frame_out(c);
}

/* (obj): 0x08821044; once y (+22) is above its floor (+132), +5 one up, y set to the floor, +100 = +32
 * << 7 and 0x089D8C40 (obj, its +137) (0x20 frame). */
SFA_FUNC(089D7D18, f1044_to_floor_8c40_137) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089D7D2Cu; f_08821044(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 5) + 1u;
        c->r[6] = (uint32_t)S16(c->r[16] + 32);
        c->r[7] = (uint32_t)S8(c->r[16] + 137);
        *B(c->r[16] + 5) = (uint8_t)c->r[5];
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[6] << 7;
        c->r[5] = c->r[7] << 24;
        *W(c->r[16] + 100) = ARG(0);
        c->r[5] = (uint32_t)((int32_t)c->r[5] >> 24) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x089D7D74u; f_089D8C40(c);
    }
    frame_s0_out(c);
}

/* (obj, k): step (+4) one up, +38 and +14 cleared, at (0xC0, 0x20), 0x089DC074 (obj, its +116), then
 * 0x089DA5DC (obj, k) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089DA108, place_c0_20_c074_a5dc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4) + 1u;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *H(c->r[16] + 38) = 0;
    ARG(0) = 0xC0;
    *B(c->r[16] + 14) = 0;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = c->r[5];
    *H(c->r[16] + 18) = 0xC0;
    c->r[5] = 0x20;
    c->r[6] = *B(c->r[16] + 116);
    *H(c->r[16] + 22) = 0x20;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[5] = c->r[6]; c->r[31] = 0x089DA154u; f_089DC074(c);
    ARG(0) = c->r[16]; c->r[5] = c->r[17]; c->r[31] = 0x089DA160u; f_089DA5DC(c);
    tail_s0_s1(c);
}

/* (obj): it shakes: +82 flipped each frame, and x (+18), y (+22) are its rest place (+126, +130) moved
 * by the low halves of +104 and +108 (the other way on the frames +82 is set). */
SFA_FUNC(089DB558, shake_about_rest) {
    c->r[5] = *W(ARG(0) + 104);
    c->r[7] = *W(ARG(0) + 108);
    c->r[8] = (uint32_t)S16(ARG(0) + 82);
    c->r[6] = c->r[5] << 16;
    c->r[5] = c->r[7] << 16;
    c->r[7] = c->r[8] ^ 1;
    *H(ARG(0) + 82) = (uint16_t)c->r[7];
    c->r[7] = (uint32_t)S16(ARG(0) + 82);
    c->r[6] = (uint32_t)((int32_t)c->r[6] >> 16);
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> 16);
    if (c->r[7] != 0) {
        c->r[6] = (uint32_t)(int32_t)(int16_t)(0 - c->r[6]);
        c->r[5] = (uint32_t)(int32_t)(int16_t)(0 - c->r[5]);
    }
    c->r[7] = ARG(0) + 0x7C;
    c->r[8] = (uint32_t)S16(c->r[7] + 2);
    c->r[7] = (uint32_t)S16(c->r[7] + 6);
    c->r[6] += c->r[8];
    c->r[5] += c->r[7];
    *H(ARG(0) + 18) = (uint16_t)c->r[6];
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
}

void f_089DBEC0(Cpu *c); void f_0887C4CC(Cpu *c); void f_0881A8E0(Cpu *c); void f_0881AB28(Cpu *c);

/* (obj, rec): while the rec's +2 is below its +119, +20 by +100, 0x089DBEC0 and 0x08821424; then its
 * step (+4) one up (0x20 frame). */
SFA_FUNC(089DB714, rise_until_119) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119);
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = *B(c->r[16] + 4) + 1u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    } else {
        c->r[5] = *W(c->r[16] + 20);
        c->r[6] = *W(c->r[16] + 100);
        c->r[5] += c->r[6];
        *W(c->r[16] + 20) = c->r[5];
        ARG(0) = c->r[16]; c->r[31] = 0x089DB768u; f_089DBEC0(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089DB770u; f_08821424(c);
    }
    frame_s0_out(c);
}

/* (obj): 0x08821044; once x (+18) reaches +112 its way (by +96), it is set at (+112, +114), +96 and
 * +104 cleared and +5 one up (0x20 frame). */
SFA_FUNC(089DC84C, f1044_arrive_112_114) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089DC860u; f_08821044(c);
    c->r[6] = *W(c->r[16] + 96);
    c->r[5] = (uint32_t)S16(c->r[16] + 112);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    if ((int32_t)c->r[6] >= 0) ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    else ARG(0) = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (ARG(0) == 0) {
        *W(c->r[16] + 96) = 0;
        ARG(0) = (uint32_t)S16(c->r[16] + 114);
        c->r[6] = *B(c->r[16] + 5);
        *W(c->r[16] + 104) = 0;
        *H(c->r[16] + 18) = (uint16_t)c->r[5];
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[6] + 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
    frame_s0_out(c);
}

/* (obj): when any of the buttons 0x8180 in the word at 0x08B014D8 is down: step (+4) 0x13 becomes 0x35;
 * any other step, 0x0887C4CC (0, 0x2F, 0xC0), +2 = 5, +9 = 1 and step 1 (0x20 frame). */
SFA_FUNC(088188A8, by_buttons_8180_step) {
    c->r[29] -= 0x20;
    c->r[5] = *W(0x08B014D8u);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x8180;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 4);
        c->r[5] = 0x13;
        int other = ARG(0) != 0x13;
        ARG(0) = 0;
        if (other) {
            c->r[5] = 0x2F;
            c->r[6] = 0xC0; c->r[31] = 0x088188F4u; f_0887C4CC(c);
            ARG(0) = 5;
            c->r[5] = 1;
            *B(c->r[16] + 2) = 5;
            *B(c->r[16] + 9) = 1;
            *B(c->r[16] + 4) = 1;
        } else {
            ARG(0) = 0x35;
            *B(c->r[16] + 4) = 0x35;
        }
    }
    frame_s0_out(c);
}

/* The end of a routine with s0..s2 kept in a 0x20 frame (a0 a count): s2's +7 = a0 + 1; then s0's +7
 * = 1 when it was clear; else, when bit 2 of s1's +123 is set, 0x0881AB28 (s0, 0x092ECA00) while s0's
 * +155 is clear, otherwise 0x0881A8E0 (s0, 0x092ECA00). */
SFA_FUNC(0881A250, tail_s2_7_then_a8e0_or_ab28) {
    ARG(0) += 1;
    *B(c->r[18] + 7) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    if (ARG(0) == 0) {
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    } else {
        ARG(0) = *B(c->r[17] + 123) & 4;
        int none = ARG(0) == 0;
        ARG(0) = 0x092F0000u;
        if (!none) {
            c->r[5] = (uint32_t)S8(c->r[16] + 155);
            ARG(0) = 0x092ECA00u;
            if (c->r[5] == 0) { c->r[5] = ARG(0); ARG(0) = c->r[16]; c->r[31] = 0x0881A2A4u; f_0881AB28(c); }
            else { c->r[5] = ARG(0); ARG(0) = c->r[16]; c->r[31] = 0x0881A290u; f_0881A8E0(c); }
        }
    }
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* The end of a routine (a0, a1 two fighters, t0/t1/t3 their records): v0 gets bit 0 when the record's
 * +112 is below zero and bit 1 when the other's is (when a1's +79 is 7 and its +109 is set, bit 0 is
 * left alone; bit 1 of a0's +57 swaps which records are read). */
SFA_FUNC(0882A47C, tail_bits_by_112) {
    c->r[6] = (uint32_t)S8(c->r[5] + 79);
    c->r[7] = 7;
    if (c->r[6] != 7) {
        ARG(0) = (uint32_t)S16(c->r[8] + 112);
        c->r[9] = (uint32_t)S16(c->r[9] + 112);
        if ((int32_t)ARG(0) < 0) c->r[2] = 1;
    } else {
        ARG(0) = (uint32_t)S8(ARG(0) + 57) & 2;
        if (ARG(0) != 0) { c->r[9] = c->r[8]; c->r[8] = c->r[11]; }
        ARG(0) = (uint32_t)S8(c->r[5] + 109);
        int set = ARG(0) != 0;
        c->r[9] = (uint32_t)S16(c->r[9] + 112);
        if (!set) {
            ARG(0) = (uint32_t)S16(c->r[8] + 112);
            if ((int32_t)ARG(0) < 0) c->r[2] = 1;
        }
    }
    if ((int32_t)c->r[9] < 0) c->r[2] |= 2;
}

/* (rec): when its +16 is set: for each of the 32 objects of 0xC0 from 0x09512770 in use, +24 = 7 for
 * kind (+2) 0x81 and 3 for kind 6; then +16 cleared. */
SFA_FUNC(0883A800, mark_kinds_81_6) {
    c->r[5] = (uint32_t)S16(ARG(0) + 16);
    c->r[11] = 0x09510000u;
    if (c->r[5] == 0) return;
    c->r[10] = 0;
    c->r[8] = 0x81;
    c->r[7] = 7;
    c->r[6] = 6;
    c->r[5] = 3;
    c->r[11] += 0x2770;
    do {
        c->r[9] = *B(c->r[11]);
        if (c->r[9] != 0) {
            c->r[9] = *B(c->r[11] + 2);
            if (c->r[9] == 0x81) *H(c->r[11] + 24) = 7;
            else if (c->r[9] == 6) *H(c->r[11] + 24) = 3;
        }
        c->r[10] += 1;
        c->r[9] = (int32_t)c->r[10] < 32;
        c->r[11] += 0xC0;
    } while (c->r[9] != 0);
    *H(ARG(0) + 16) = 0;
}
