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


void f_08993064(Cpu *c); void f_08999370(Cpu *c); void f_0887FD2C(Cpu *c); void f_08863A50(Cpu *c);
void f_0886CA2C(Cpu *c); void f_08861674(Cpu *c);

/* (fighter): unless its +77 is set, +74 = 1 and 0x08861848; then fn, and when it says so and y (+22)
 * is not past its floor (+132), +7 one up, y +20 the floor, +74 = 1 and 0x08861848 (0x20 frame). Two
 * copies. */
static void unless_77_74_fn_land_at(Cpu *c, void (*fn)(Cpu *), const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = 1;
        *B(c->r[16] + 74) = 1;
        ARG(0) = c->r[16]; c->r[31] = b[0]; f_08861848(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b[1]; fn(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] == 0) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) <<= 16;
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 1;
            *W(c->r[16] + 20) = ARG(0);
            *B(c->r[16] + 74) = 1;
            ARG(0) = c->r[16]; c->r[31] = b[2]; f_08861848(c);
        }
    }
    frame_s0_out(c);
}
SFA_FUNC(089923EC, unless_77_74_3064_land) {
    static const uint32_t b[3] = { 0x08992414u, 0x0899241Cu, 0x0899245Cu };
    unless_77_74_fn_land_at(c, f_08993064, b);
}
SFA_FUNC(0899873C, unless_77_74_9370_land) {
    static const uint32_t b[3] = { 0x08998764u, 0x0899876Cu, 0x089987ACu };
    unless_77_74_fn_land_at(c, f_08999370, b);
}

/* (fighter): 0x08861848 unless its +77 is 2; then fn, and when it says so and y (+22) is not past its
 * floor (+132), +7 one up, y +20 the floor, +74 = 1 and 0x08861848; then 0x0886DDCC (0x20 frame). (A
 * copy of 0x0899226C.) */
SFA_FUNC(089985BC, unless_77_2_then_9370_land_ddcc) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 2) { ARG(0) = c->r[16]; c->r[31] = 0x089985E0u; f_08861848(c); }
    ARG(0) = c->r[16]; c->r[31] = 0x089985E8u; f_08999370(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] == 0) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) <<= 16;
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 1;
            *W(c->r[16] + 20) = ARG(0);
            *B(c->r[16] + 74) = 1;
            ARG(0) = c->r[16]; c->r[31] = 0x08998628u; f_08861848(c);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08998630u; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (fighter): steps 1, 0, 7, 6, +236 = 2, +696 and +127 cleared, +235 = 1, +194 = 2, facing (+11) from
 * +697, its owner's (+92) +127 = 0x15, +573 = 0x19, +777 = 1, then 0x088616EC (fighter, 0x28) (0x20
 * frame). (A copy of 0x0895CCB0.) */
SFA_FUNC(08994A1C, steps_1_0_7_6_owner_15_c) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 92);
    c->r[6] = 1;
    *B(ARG(0) + 4) = 1;
    c->r[6] = 7;
    *B(ARG(0) + 5) = 0;
    c->r[7] = 6;
    *B(ARG(0) + 6) = 7;
    c->r[6] = 2;
    *B(ARG(0) + 7) = 6;
    *B(ARG(0) + 236) = 2;
    c->r[7] = 1;
    *B(ARG(0) + 696) = 0;
    *B(ARG(0) + 235) = 1;
    c->r[8] = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 194) = 2;
    *B(ARG(0) + 127) = 0;
    *B(ARG(0) + 11) = (uint8_t)c->r[8];
    c->r[6] = 0x15;
    *B(c->r[5] + 127) = 0x15;
    c->r[5] = 0x19;
    *B(ARG(0) + 573) = 0x19;
    *B(ARG(0) + 777) = 1;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = 0x28; c->r[31] = 0x08994A84u; f_088616EC(c);
    frame_out(c);
}

/* (fighter): +543 = 2; when bit 7 of its +77 is set, +7 one up, +82 = 0x31, +237 = 1 when +81 is set
 * (else -1) and 0x0887FD2C (fighter, 11, 0x58); then 0x08861848 (0x20 frame). (A copy of
 * 0x08990B34.) */
SFA_FUNC(0899708C, by_77_neg_82_fd2c_58_b) {
    c->r[29] -= 0x20;
    c->r[5] = 2;
    c->r[6] = (uint32_t)S8(ARG(0) + 77);
    *B(ARG(0) + 543) = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[6] < 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 0x31;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[16] + 81);
        *H(c->r[16] + 82) = 0x31;
        ARG(0) = ARG(0) != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0xB;
        c->r[6] = 0x58; c->r[31] = 0x089970ECu; f_0887FD2C(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089970F4u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): step 3, +235 = 1, 0x08863A50, 0x0886CA2C (fighter, +194) and 0x08861674 (fighter, +194 +
 * 0x15 when its +193 is set or 0x12, 6 more when its +78 is set) (0x20 frame). */
SFA_FUNC(0899AEC8, step_3_3a50_ca2c_1674_by_193_78) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 3;
    c->r[5] = 1;
    *B(c->r[16] + 7) = 3;
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0899AEF0u; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x0899AEFCu; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    ARG(0) = 0x12;
    if (c->r[5] != 0) ARG(0) = 0x15;
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    c->r[5] = ARG(0);
    if (c->r[6] != 0) c->r[5] = (ARG(0) + 6) & 0xFFFF;
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + c->r[6]) & 0xFFFF; c->r[31] = 0x0899AF34u; f_08861674(c);
    frame_s0_out(c);
}

void f_08862004(Cpu *c); void f_0899FC90(Cpu *c); void f_0887D144(Cpu *c); void f_0886D468(Cpu *c);
void f_088370D8(Cpu *c);

/* (fighter): at step 0, +7 and +262 = 1, +254 one down unless its +80 is set, +696 and +235 cleared
 * and 0x088616EC (fighter, k); later 0x0886469C when bit 7 of its +75 is set, else 0x08861848 (0x20
 * frame). Two copies. */
static void start_262_254_235_at(Cpu *c, uint32_t k, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    int later = c->r[5] != 0;
    c->r[5] += 1;
    if (later) {
        c->r[5] = (uint32_t)S8(ARG(0) + 75);
        if ((int32_t)c->r[5] < 0) { c->r[31] = b[1]; f_0886469C(c); }
        else { c->r[31] = b[2]; f_08861848(c); }
        frame_out(c);
        return;
    }
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[6] = 1;
    c->r[5] = (uint32_t)S8(ARG(0) + 80);
    *B(ARG(0) + 262) = 1;
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)c->r[5];
    }
    *B(ARG(0) + 696) = 0;
    *B(ARG(0) + 235) = 0;
    c->r[5] = k; c->r[31] = b[0]; f_088616EC(c);
    frame_out(c);
}
SFA_FUNC(0899B91C, start_262_254_235_16ec_11) {
    static const uint32_t b[3] = { 0x0899B960u, 0x0899B980u, 0x0899B994u };
    start_262_254_235_at(c, 0x11, b);
}
SFA_FUNC(0899F534, start_262_254_235_16ec_3b) {
    static const uint32_t b[3] = { 0x0899F578u, 0x0899F598u, 0x0899F5ACu };
    start_262_254_235_at(c, 0x3B, b);
}

/* (fighter): 0x08861848 and 0x08862004; when it says so, +7 one up, +73 and +16 cleared, x (+18) 0x2E0
 * when its +337 is set (else 0x220), it lands (y +20 its floor +132) and 0x0886163C (fighter, 0x11)
 * (0x20 frame). */
SFA_FUNC(0899E2D4, f2004_land_place_163c_11) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0899E2E8u; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0899E2F0u; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[16] + 337);
        *H(c->r[16] + 16) = 0;
        ARG(0) = ARG(0) != 0 ? 0x2E0 : 0x220;
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) = c->r[16];
        c->r[5] <<= 16;
        *W(c->r[16] + 20) = c->r[5];
        c->r[5] = 0x11; c->r[31] = 0x0899E340u; f_0886163C(c);
    }
    frame_s0_out(c);
}

/* (fighter): 0x08861848, +7 one up, in the air (+73 = 1) and its speeds set (+96 0x40000 its way with
 * +104 -0x1800 against it, +100 0x20000, +108 -0x4400) (0x20 frame). */
SFA_FUNC(0899E894, f61848_up_hop_40000) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0899E8A8u; f_08861848(c);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[16] + 11);
    c->r[5] = 1;
    *B(c->r[16] + 73) = 1;
    if (ARG(0) != 0) {
        ARG(0) = 0x40000; c->r[5] = 0xFFFFE800u;
    } else {
        ARG(0) = 0xFFFC0000u; c->r[5] = 0x1800;
    }
    *W(c->r[16] + 96) = ARG(0);
    *W(c->r[16] + 104) = c->r[5];
    ARG(0) = 0x20000;
    c->r[5] = 0xFFFFBC00u;
    *W(c->r[16] + 100) = 0x20000;
    *W(c->r[16] + 108) = 0xFFFFBC00u;
    frame_s0_out(c);
}

/* (fighter): 0x0899FC90; once y (+22) is above its floor (+132), +7 one up, it lands (y +20 the floor;
 * +73, +235, +262 cleared) and 0x088616EC (fighter, 0x39); else +77 cleared and 0x08861848 (0x20
 * frame). */
SFA_FUNC(0899F7A8, fc90_land_16ec_39) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0899F7BCu; f_0899FC90(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x0899F814u; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) <<= 16;
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *B(c->r[16] + 73) = 0;
    *W(c->r[16] + 20) = ARG(0);
    *B(c->r[16] + 235) = 0;
    *B(c->r[16] + 262) = 0;
    ARG(0) = c->r[16]; c->r[5] = 0x39; c->r[31] = 0x0899F7FCu; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): +7 one up, +262 = 1, +828 cleared, its speeds set (+96 0x90000, +100 0x60000, +104
 * -0x2800, +108 -0x3C00), 0x0887D144, 0x0886D468, 0x088370D8, then 0x088616EC (fighter, 0x3C) (0x20
 * frame). */
SFA_FUNC(089A127C, up_262_leap_three_calls_16ec_3c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 262) = 1;
    ARG(0) = c->r[16] + 0x334;
    *B(ARG(0) + 8) = 0;
    ARG(0) = 0x90000;
    *W(c->r[16] + 96) = 0x90000;
    ARG(0) = 0x60000;
    c->r[5] = 0xFFFFD800u;
    *W(c->r[16] + 100) = 0x60000;
    ARG(0) = 0xFFFFC400u;
    *W(c->r[16] + 104) = 0xFFFFD800u;
    *W(c->r[16] + 108) = 0xFFFFC400u;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089A12D0u; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089A12D8u; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089A12E0u; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[5] = 0x3C; c->r[31] = 0x089A12ECu; f_088616EC(c);
    frame_s0_out(c);
}

void f_0882E138(Cpu *c); void f_0887DD30(Cpu *c); void f_0886E3CC(Cpu *c); void f_089B2A18(Cpu *c);
void f_089B298C(Cpu *c); void f_088D35D0(Cpu *c); void f_088D36D0(Cpu *c); void f_088D3960(Cpu *c);
void f_088D3EC0(Cpu *c);

/* (fighter): steps 1, 0, 7, 0, +236 = 3, +235 = 1, +127 and +696 cleared, facing (+11) from +697, +573
 * = 0x1E, +193 = 2, its owner's (+92) +127 = 0x18, +777 = 1, then 0x088616EC (fighter, 0x22) (0x20
 * frame). */
SFA_FUNC(089A6030, steps_1_0_7_0_owner_18_b) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 92);
    c->r[6] = 1;
    *B(ARG(0) + 4) = 1;
    c->r[6] = 7;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 7;
    c->r[6] = 3;
    *B(ARG(0) + 7) = 0;
    c->r[7] = 1;
    *B(ARG(0) + 236) = 3;
    *B(ARG(0) + 235) = 1;
    c->r[6] = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 127) = 0;
    *B(ARG(0) + 696) = 0;
    c->r[8] = 0x1E;
    *B(ARG(0) + 11) = (uint8_t)c->r[6];
    c->r[6] = 2;
    *B(ARG(0) + 573) = 0x1E;
    *B(ARG(0) + 193) = 2;
    c->r[6] = 0x18;
    *B(c->r[5] + 127) = 0x18;
    *B(ARG(0) + 777) = 1;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = 0x22; c->r[31] = 0x089A6098u; f_088616EC(c);
    frame_out(c);
}

/* (fighter, obj): its count at +82 one down; once below zero, step 3, 0x0882E138, the obj shown (+1),
 * +10 = 0xFF, +82 = 0x3E and +825 cleared (s0, s1 kept, 0x20 frame). (A copy of 0x088F6328.) */
SFA_FUNC(089A9738, count_82_step_3_e138_show_b) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 20) = c->r[17];
    c->r[6] -= 1;
    c->r[17] = ARG(0);
    c->r[7] = c->r[6] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    ARG(0) = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = c->r[5];
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = 3;
        *B(c->r[17] + 7) = 3;
        ARG(0) = c->r[17]; c->r[31] = 0x089A9778u; f_0882E138(c);
        ARG(0) = 1;
        *B(c->r[16] + 1) = 1;
        ARG(0) = 0xFF;
        c->r[5] = 0x3E;
        *B(c->r[17] + 10) = 0xFF;
        *H(c->r[17] + 82) = 0x3E;
        ARG(0) = c->r[17] + 0x334;
        *B(ARG(0) + 5) = 0;
    }
    tail_s0_s1(c);
}

/* (fighter): its count at +825 one up, kept below 4; at zero, 0x0887DD30 (fighter, 0x68 when bit 3 of
 * its +82 is set, else 0x6A) and 0x0886E3CC (its owner (+92), 9, 4) (0x20 frame). (A copy of
 * 0x088F6958.) */
SFA_FUNC(089A9D68, count_825_dd30_e3cc_b) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x334;
    c->r[6] = (uint32_t)S8(c->r[5] + 5) + 1;
    *B(c->r[5] + 5) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)S8(c->r[5] + 5);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] & 3;
    *B(c->r[5] + 5) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[5] + 5);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        c->r[5] = (uint32_t)S16(c->r[16] + 82) & 8;
        ARG(0) = 0x6A;
        if (c->r[5] != 0) ARG(0) = 0x68;
        c->r[5] = ARG(0) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x089A9DC0u; f_0887DD30(c);
        ARG(0) = *W(c->r[16] + 92); c->r[5] = 9; c->r[6] = 4; c->r[31] = 0x089A9DD0u; f_0886E3CC(c);
    }
    frame_s0_out(c);
}

/* (obj): 0x089B2A18 and 0x089B298C; once x (+18) is 0x30..0x150 past its +108, +7 one up and +104 =
 * -0xA000 (0x20 frame). */
SFA_FUNC(089B00A0, a18_98c_until_past_108) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089B00B4u; f_089B2A18(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089B00BCu; f_089B298C(c);
    ARG(0) = c->r[16] + 0x6C;
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    ARG(0) = *H(ARG(0));
    ARG(0) = (uint32_t)(int32_t)(int16_t)(c->r[5] - ARG(0));
    ARG(0) = (uint32_t)(int32_t)(int16_t)(ARG(0) - 0x30) & 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < 289;
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 0xFFFF0000u;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0xFFFF6000u;
        *W(c->r[16] + 104) = 0xFFFF6000u;
    }
    frame_s0_out(c);
}

/* (fighter): 0x08862004 and 0x088D35D0; when that answers 1, step 1, +73 and +235 cleared, 0x088D36D0,
 * 0x088D3960 (fighter, 0, 0), +74 = 1 and 0x088D3EC0; else 0x088D3EC0 unless its +77 is set (s0, s1
 * kept, 0x20 frame). */
SFA_FUNC(089C026C, f35d0_land_36d0_3960_3ec0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089C0284u; f_08862004(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089C028Cu; f_088D35D0(c);
    c->r[17] = 1;
    int other = c->r[2] != 1;
    ARG(0) = 1;
    if (other) {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089C02E4u; f_088D3EC0(c); }
        tail_s0_s1(c);
        return;
    }
    *B(c->r[16] + 7) = 1;
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x089C02A8u; f_088D36D0(c);
    *B(c->r[16] + 235) = 0;
    ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0; c->r[31] = 0x089C02BCu; f_088D3960(c);
    *B(c->r[16] + 74) = 1;
    ARG(0) = c->r[16]; c->r[31] = 0x089C02C8u; f_088D3EC0(c);
    tail_s0_s1(c);
}

/* (fighter): 0x088D3EC0; then when its +77 is 1, in the air (+73 = 1), +7 one up, its speeds set (+96
 * 0x80000 its way (+11), +104 0, +100 0x80000, +108 -0x6000) and +282 cleared (0x20 frame). */
SFA_FUNC(089C29D4, f3ec0_if_77_1_leap) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089C29E8u; f_088D3EC0(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 77);
    ARG(0) = 1;
    if (c->r[5] == 1) {
        c->r[5] = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 1;
        ARG(0) = c->r[5] + 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x80000;
        *W(c->r[16] + 96) = 0x80000;
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 100) = 0x80000;
        c->r[5] = 0xFFFFA000u;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 108) = 0xFFFFA000u;
        if (ARG(0) == 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
        *B(c->r[16] + 282) = 0;
    }
    frame_s0_out(c);
}

void f_088D2E04(Cpu *c); void f_08823338(Cpu *c); void f_08821044(Cpu *c);

/* (fighter): 0x088D3EC0 and 0x08862004; when it says so, +7 one up, its +228's +5 one up, 0x088D2E04
 * (fighter, 0x38), 0x088D36D0, +100 = 0x3C000 and 0x0886163C (fighter, 0x30) (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(089C63C4, f3ec0_2004_up_2e04_163c_30) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 228); c->r[31] = 0x089C63E0u; f_088D3EC0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089C63E8u; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] = *B(c->r[17] + 5);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[17] + 5) = (uint8_t)c->r[5];
        c->r[5] = 0x38; c->r[31] = 0x089C6414u; f_088D2E04(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089C641Cu; f_088D36D0(c);
        ARG(0) = 0x3C000;
        *W(c->r[16] + 100) = 0x3C000;
        ARG(0) = c->r[16]; c->r[5] = 0x30; c->r[31] = 0x089C6434u; f_0886163C(c);
    }
    tail_s0_s1(c);
}

/* (list, obj): adds obj to the first free slot (+40, +44, +48, +52) of the chain of records from the
 * list's +40 whose kind (+2) matches the obj's; stops at a record of another kind. */
SFA_FUNC(089CAD50, chain_add_by_kind) {
    c->r[6] = *W(ARG(0) + 40);
    if (c->r[6] == 0) { *W(ARG(0) + 40) = c->r[5]; return; }
    ARG(0) = *B(c->r[5] + 2);
    c->r[7] = *B(c->r[6] + 2);
    if (ARG(0) != c->r[7]) return;
    c->r[7] = *W(c->r[6] + 40);
    for (;;) {
        if (c->r[7] == 0) { *W(c->r[6] + 40) = c->r[5]; return; }
        c->r[8] = *W(c->r[6] + 44);
        if (c->r[8] == 0) { *W(c->r[6] + 44) = c->r[5]; return; }
        c->r[8] = *W(c->r[6] + 48);
        if (c->r[8] == 0) { *W(c->r[6] + 48) = c->r[5]; return; }
        c->r[8] = *W(c->r[6] + 52);
        if (c->r[8] == 0) { *W(c->r[6] + 52) = c->r[5]; return; }
        c->r[6] = c->r[7];
        c->r[7] = *B(c->r[6] + 2);
        if (ARG(0) != c->r[7]) return;
        c->r[7] = *W(c->r[6] + 40);
    }
}

/* (obj): +82 cleared; when its +117 is set, a new object 0x08823338 (0xD, 4) owned by it (+124) with
 * +6 cleared, +28 from its +137, +10 its y (+22) + 0x100, +14 = 0x180 and +26 = 16 (0x20 frame). */
SFA_FUNC(089CD34C, by_117_spawn_d_4) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 117);
    *H(ARG(0) + 82) = 0;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = 0xD;
        c->r[5] = 4; c->r[31] = 0x089CD374u; f_08823338(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            c->r[5] = (uint32_t)S8(c->r[16] + 137);
            *H(ARG(0) + 6) = 0;
            *H(ARG(0) + 28) = (uint16_t)c->r[5];
            c->r[5] = (uint32_t)S16(c->r[16] + 22);
            c->r[6] = 0x180;
            c->r[5] += 0x100;
            *H(ARG(0) + 10) = (uint16_t)c->r[5];
            c->r[5] = 0x10;
            *H(ARG(0) + 14) = 0x180;
            *H(ARG(0) + 26) = 0x10;
            *W(ARG(0) + 124) = c->r[16];
        }
    }
    frame_s0_out(c);
}

/* (obj): first +5 = 1 and +82 = 0x100; after that 0x08821044 and its count at +82 one down, and once
 * below zero +82 = 0x100 and it is placed at (-0x40, 0x80); then 0x088215C4 (0x20 frame). */
SFA_FUNC(089CDB38, f1044_count_82_wrap) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    int later = ARG(0) != 0;
    ARG(0) += 1;
    if (!later) {
        c->r[5] = 0x100;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        *H(c->r[16] + 82) = 0x100;
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x089CDB6Cu; f_08821044(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        int run = (int32_t)ARG(0) >= 0;
        ARG(0) = 0x100;
        if (!run) {
            *H(c->r[16] + 82) = 0x100;
            ARG(0) = 0xFFC00000u;
            *W(c->r[16] + 16) = 0xFFC00000u;
            ARG(0) = 0x800000;
            *W(c->r[16] + 20) = 0x800000;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089CDBA4u; f_088215C4(c);
    frame_s0_out(c);
}

/* (obj): x (+16) and y (+20) by +96 and +100; its count at +82 one down, and at zero +82 = 0x20, x (+18)
 * 0x100 less and y (+22) 0x100 more; then 0x088215C4 (0x20 frame). */
SFA_FUNC(089CEA4C, move_count_82_jump_back) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = *W(ARG(0) + 20);
    c->r[5] += c->r[6];
    c->r[6] = *W(ARG(0) + 100);
    c->r[8] = (uint32_t)S16(ARG(0) + 82);
    *W(ARG(0) + 16) = c->r[5];
    c->r[5] = c->r[7] + c->r[6];
    c->r[6] = c->r[8] - 1;
    *W(ARG(0) + 20) = c->r[5];
    c->r[5] = (uint32_t)(int32_t)(int16_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S16(ARG(0) + 18);
        c->r[6] = 0x20;
        c->r[7] = (uint32_t)S16(ARG(0) + 22);
        *H(ARG(0) + 82) = 0x20;
        c->r[5] -= 0x100;
        *H(ARG(0) + 18) = (uint16_t)c->r[5];
        c->r[5] = c->r[7] + 0x100;
        *H(ARG(0) + 22) = (uint16_t)c->r[5];
    }
    c->r[31] = 0x089CEAB4u; f_088215C4(c);
    frame_out(c);
}

/* (obj, rec): its step (+4) = 2 once the rec's +2 reaches its +119; until then the handler a table
 * holds for its +5, called with (obj, rec) (0x20 frame). Three copies. */
static void until_119_step_5_at(Cpu *c, uint32_t table, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119);
    c->r[7] = c->r[5];
    c->r[5] = (uint32_t)S16(c->r[7] + 2);
    c->r[6] = (int32_t)c->r[5] < (int32_t)c->r[6];
    c->r[5] = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[7];
    if (c->r[6] == 0) { ARG(0) = 2; *B(c->r[5] + 4) = 2; frame_out(c); return; }
    c->r[6] = ARG(0);
    ARG(0) = *B(c->r[5] + 5);
    c->r[7] = table;
    ARG(0) = (ARG(0) << 2) + c->r[7];
    c->r[7] = *W(ARG(0));
    ARG(0) = c->r[5];
    c->r[5] = c->r[6]; c->r[31] = back; rt_call_indirect(c, c->r[7]);
    frame_out(c);
}

void f_089D8C40(Cpu *c); void f_08821AA8(Cpu *c); void f_089CEFC8(Cpu *c);

SFA_FUNC(089D0A64, until_119_step_5_6554) { until_119_step_5_at(c, 0x08AB6554u, 0x089D0ABCu); }
SFA_FUNC(089D6B40, until_119_step_5_6884) { until_119_step_5_at(c, 0x08AB6884u, 0x089D6B98u); }
SFA_FUNC(089D6EEC, until_119_step_5_68a4) { until_119_step_5_at(c, 0x08AB68A4u, 0x089D6F44u); }

/* (obj): it blinks between pictures +137 and +138 (+13) by bit 1 of its count at +82; the count one
 * down, and at zero +5 one up, +13 from +137 and 0x089D8C40 (obj, 0); else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D1260, blink_13_count_82_8c40) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] = c->r[5] & 2;
    c->r[6] = c->r[6] != 0 ? (uint32_t)S8(ARG(0) + 138) : (uint32_t)S8(ARG(0) + 137);
    *B(ARG(0) + 13) = (uint8_t)c->r[6];
    c->r[5] -= 1;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    if (c->r[5] != 0) { c->r[31] = 0x089D12D0u; f_08821AA8(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = (uint32_t)S8(ARG(0) + 137);
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    *B(ARG(0) + 13) = (uint8_t)c->r[6];
    c->r[5] = 0; c->r[31] = 0x089D12BCu; f_089D8C40(c);
    frame_out(c);
}

/* (obj): y (+20) by +100 and +100 by +108; once y (+22) is not past its floor (+132) (as half-words), y
 * set to it, +5 one up and 0x08821AA8; otherwise 0x08821AA8 unless its +77 is set (0x20 frame). */
SFA_FUNC(089D27F0, fall_to_floor_aa8) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 20);
    c->r[6] = *W(ARG(0) + 100);
    c->r[7] = *W(ARG(0) + 108);
    c->r[5] += c->r[6];
    *W(ARG(0) + 20) = c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 132);
    c->r[6] += c->r[7];
    c->r[7] = (uint32_t)S16(ARG(0) + 22);
    *W(ARG(0) + 100) = c->r[6];
    c->r[6] = c->r[5] & 0xFFFF;
    c->r[7] &= 0xFFFF;
    c->r[6] = (int32_t)c->r[6] < (int32_t)c->r[7];
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] != 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 77);
        if (c->r[5] == 0) { c->r[31] = 0x089D2860u; f_08821AA8(c); }
        frame_out(c);
        return;
    }
    c->r[6] = *B(ARG(0) + 5);
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    c->r[5] = c->r[6] + 1;
    *B(ARG(0) + 5) = (uint8_t)c->r[5]; c->r[31] = 0x089D2844u; f_08821AA8(c);
    frame_out(c);
}

/* (obj): x (+16) by +96; once x (+18) reaches its bound (+114 facing right, +112 facing left), it is set
 * there, +5 one up and it turns round (+11 flipped, +96 negated); then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D2E2C, pace_between_112_114) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16);
    c->r[7] = *W(ARG(0) + 96);
    c->r[6] = *B(ARG(0) + 11);
    c->r[5] += c->r[7];
    *W(ARG(0) + 16) = c->r[5];
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    if (c->r[6] != 0) {
        c->r[8] = (uint32_t)S16(ARG(0) + 114);
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[8];
    } else {
        c->r[8] = (uint32_t)S16(ARG(0) + 112);
        c->r[5] = (int32_t)c->r[8] < (int32_t)c->r[5];
    }
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 5);
        c->r[6] ^= 1;
        c->r[5] += 1;
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
        *H(ARG(0) + 18) = (uint16_t)c->r[8];
        c->r[5] = 0 - c->r[7];
        *B(ARG(0) + 11) = (uint8_t)c->r[6];
        *W(ARG(0) + 96) = c->r[5];
    }
    c->r[31] = 0x089D2E94u; f_08821AA8(c);
    frame_out(c);
}

/* (obj): when its +83 is clear, +13 from +73 and its count at +82 = 3; else the count one down, and
 * once below zero +13 from +138; then 0x089CEFC8 and 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D6174, picture_by_83_82_efc8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[16] + 0x52;
    c->r[5] = (uint32_t)S8(ARG(0) + 1);
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 73);
        c->r[6] = 3;
        *B(c->r[16] + 13) = (uint8_t)c->r[5];
        *B(ARG(0)) = 3;
    } else {
        c->r[5] = (uint32_t)S8(ARG(0)) - 1;
        c->r[6] = c->r[5] << 24;
        *B(ARG(0)) = (uint8_t)c->r[5];
        ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 138);
            *B(c->r[16] + 13) = (uint8_t)ARG(0);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089D61D8u; f_089CEFC8(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089D61E0u; f_08821AA8(c);
    frame_s0_out(c);
}

void f_088233BC(Cpu *c); void f_0880A6CC(Cpu *c); void f_0880ABD4(Cpu *c);

/* (obj, rec): its step (+4) = 2 once the rec's +2 reaches its +119; until then, first +5 = 1 and +14 =
 * 2, later 0x08821AA8, and each time 0x088215C4 (0x20 frame). */
SFA_FUNC(089D732C, until_119_first_14_or_aa8) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119);
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = 2; *B(c->r[16] + 4) = 2; frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 5);
    int later = ARG(0) != 0;
    ARG(0) += 1;
    if (!later) {
        c->r[5] = 2;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        *B(c->r[16] + 14) = 2;
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x089D737Cu; f_08821AA8(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089D7384u; f_088215C4(c);
    frame_s0_out(c);
}

/* (obj): 0x08821044 and 0x08821AA8; once y (+22) reaches its floor (+132) + 0x50, +5 one up,
 * 0x089D8C40 (obj, 3 + +80) and its speeds set (+96 0x40000, +100 and +104 0, +108 -0x8000) (0x20
 * frame). */
SFA_FUNC(089D8758, f1044_aa8_past_floor_8c40) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089D876Cu; f_08821044(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089D8774u; f_08821AA8(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) += 0x50;
    ARG(0) = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = (uint32_t)S8(c->r[16] + 80);
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        c->r[5] = (c->r[5] + 3) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x089D87ACu; f_089D8C40(c);
        ARG(0) = 0x40000;
        *W(c->r[16] + 96) = 0x40000;
        *W(c->r[16] + 100) = 0;
        ARG(0) = 0xFFFF8000u;
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 108) = 0xFFFF8000u;
    }
    frame_s0_out(c);
}

/* (obj): the object kept at 0x09525E04 (when the byte at 0x09525E00 says one is) let go with
 * 0x088233BC; a new one 0x08823338 (0xD, 0x1A) kept there, the byte set, the byte at 0x08E7596E = 1 and
 * its step (+4) = 2 (s0..s2 kept, 0x20 frame). */
SFA_FUNC(089DB5BC, replace_5e04_spawn_d_1a) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = 0x09520000u;
    c->r[5] = *B(c->r[18] + 24064);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 28) = c->r[31];
    c->r[17] = 0x09520000u;
    if (c->r[5] != 0) { ARG(0) = *W(c->r[17] + 24068); c->r[31] = 0x089DB5ECu; f_088233BC(c); }
    ARG(0) = 0xD;
    c->r[5] = 0x1A; c->r[31] = 0x089DB5F8u; f_08823338(c);
    ARG(0) = 1;
    *W(c->r[17] + 24068) = c->r[2];
    *B(c->r[18] + 24064) = 1;
    ARG(0) = 0x08E75910u;
    c->r[5] = 1;
    *B(ARG(0) + 94) = 1;
    ARG(0) = 2;
    *B(c->r[16] + 4) = 2;
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (obj, rec): while the rec's +2 is below its +119, at its owner's (+88) place moved by +108 and +104
 * and 0x08821424; then its step (+4) one up (0x20 frame). */
SFA_FUNC(089DBA1C, follow_owner_until_119) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119);
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    int wait = c->r[5] != 0;
    c->r[5] = ARG(0);
    if (!wait) {
        c->r[5] = *B(ARG(0) + 4) + 1u;
        *B(ARG(0) + 4) = (uint8_t)c->r[5];
        frame_out(c);
        return;
    }
    ARG(0) = *W(c->r[5] + 88);
    c->r[6] = *W(c->r[5] + 108);
    c->r[7] = (uint32_t)S16(ARG(0) + 18);
    c->r[8] = *W(c->r[5] + 104);
    c->r[6] = c->r[7] + c->r[6];
    *H(c->r[5] + 18) = (uint16_t)c->r[6];
    c->r[6] = (uint32_t)S16(ARG(0) + 22);
    ARG(0) = c->r[5];
    c->r[6] += c->r[8];
    *H(c->r[5] + 22) = (uint16_t)c->r[6]; c->r[31] = 0x089DBA88u; f_08821424(c);
    frame_out(c);
}

/* (obj): y (+20) by +100; once y (+22) is above its +114, +5 one up and its speeds swap round (+100
 * from +96, +108 from +104, +96 and +104 cleared, +88 the negated new +100); then 0x08821AA8 (0x20
 * frame). */
SFA_FUNC(089DBD98, rise_to_114_swap_speeds) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 20);
    c->r[6] = *W(ARG(0) + 100);
    c->r[7] = (uint32_t)S16(ARG(0) + 114);
    c->r[5] += c->r[6];
    *W(ARG(0) + 20) = c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 22);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[7];
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 5);
        c->r[6] = *W(ARG(0) + 96);
        c->r[5] += 1;
        *W(ARG(0) + 100) = c->r[6];
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
        c->r[5] = *W(ARG(0) + 104);
        c->r[6] = *W(ARG(0) + 100);
        *W(ARG(0) + 108) = c->r[5];
        *W(ARG(0) + 104) = 0;
        c->r[5] = 0 - c->r[6];
        *W(ARG(0) + 96) = 0;
        c->r[6] = ARG(0) + 0x58;
        *W(c->r[6]) = c->r[5];
    }
    c->r[31] = 0x089DBE00u; f_08821AA8(c);
    frame_out(c);
}

/* (obj): while its +93 is clear, +4 one up, +6 cleared and 0x0880ABD4; else its frame (+20) one up,
 * wrapping 8 to 1, and 0x0880A6CC (0x08A01CF8, 2, 0x18, 0x70, the frame) (0x30 frame). */
SFA_FUNC(089DEE20, frame_20_a6cc_or_abd4) {
    c->r[29] -= 0x30;
    c->r[5] = (uint32_t)S8(ARG(0) + 93);
    *W(c->r[29] + 32) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = *H(ARG(0) + 4);
        *H(ARG(0) + 6) = 0;
        c->r[5] += 1;
        *H(ARG(0) + 4) = (uint16_t)c->r[5]; c->r[31] = 0x089DEE48u; f_0880ABD4(c);
    } else {
        c->r[5] = (uint32_t)S16(ARG(0) + 20);
        c->r[6] = 8;
        c->r[5] += 1;
        c->r[7] = c->r[5] << 16;
        *H(ARG(0) + 20) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
        int eight = c->r[5] == 8;
        c->r[5] = 1;
        if (eight) *H(ARG(0) + 20) = 1;
        c->r[8] = (uint32_t)S16(ARG(0) + 20);
        ARG(0) = 0x08A01CF8u;
        c->r[5] = 2;
        c->r[6] = 0x18;
        c->r[7] = 0x70; c->r[31] = 0x089DEE90u; f_0880A6CC(c);
    }
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

void f_088D5E44(Cpu *c); void f_0882BB68(Cpu *c); void f_0882B8EC(Cpu *c); void f_0887EF10(Cpu *c);
void f_08822EAC(Cpu *c); void f_0889E318(Cpu *c); void f_0889E3F8(Cpu *c); void f_0882196C(Cpu *c);

/* (rec, x): v0 = 0x0882BB68 (rec, x) when 0x088D5E44 says so or the rec's +57 is 3, else 0x0882B8EC
 * (rec, x) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0882BA8C, by_5e44_or_57_bb68_or_b8ec) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = c->r[5];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = ARG(0); c->r[31] = 0x0882BAA8u; f_088D5E44(c);
    int yes = c->r[2] != 0;
    c->r[6] = 0x83F0;
    if (yes) {
        ARG(0) = c->r[17]; c->r[5] = c->r[16]; c->r[31] = 0x0882BABCu; f_0882BB68(c);
        tail_s0_s1(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[17] + 57);
    c->r[5] = 3;
    int three = ARG(0) == 3;
    c->r[6] = 0x83F0;
    if (three) { ARG(0) = c->r[17]; c->r[5] = c->r[16]; c->r[31] = 0x0882BAF4u; f_0882BB68(c); }
    else { ARG(0) = c->r[17]; c->r[5] = c->r[16]; c->r[31] = 0x0882BAE0u; f_0882B8EC(c); }
    c->r[17] = c->r[2];
    c->r[2] = c->r[17];
    tail_s0_s1(c);
}

/* (obj): step (+4) 1, its picture reset (+20, +16, +38, +15, +14, +11, +9 cleared, +24 = 5, +72 = 1,
 * +12 = 0xFF, +13 = 6), then the handler the table at 0x08A129DC holds for its +3, called (0x20
 * frame). */
SFA_FUNC(08840414, reset_picture_then_by_3) {
    c->r[29] -= 0x20;
    c->r[5] = 1;
    *B(ARG(0) + 4) = 1;
    *H(ARG(0) + 20) = 0;
    *H(ARG(0) + 16) = 0;
    *H(ARG(0) + 38) = 0;
    *B(ARG(0) + 15) = 0;
    *B(ARG(0) + 14) = 0;
    c->r[5] = 5;
    *B(ARG(0) + 11) = 0;
    *H(ARG(0) + 24) = 5;
    c->r[5] = 1;
    *B(ARG(0) + 9) = 0;
    *B(ARG(0) + 72) = 1;
    c->r[6] = 0xFFFFFFFFu;
    c->r[5] = *B(ARG(0) + 3);
    *B(ARG(0) + 12) = 0xFF;
    c->r[6] = 0x08A129DCu;
    c->r[7] = 6;
    c->r[5] <<= 2;
    *B(ARG(0) + 13) = 6;
    c->r[5] += c->r[6];
    c->r[5] = *W(c->r[5]);
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = 0x08840480u; rt_call_indirect(c, c->r[5]);
    frame_out(c);
}

/* (obj): while its owner (+88) is shown (+1), it sits 0xD8 right of and 0x28 below the owner, with
 * picture +84 = 0x28 + the byte at 0x08ACCB64 for the owner's player's (+78) +1 when that player
 * record (0x354 bytes each from 0x09524AF0) is in use. */
SFA_FUNC(088457D4, beside_owner_by_player) {
    c->r[6] = *W(ARG(0) + 88);
    c->r[5] = *B(c->r[6] + 1);
    if (c->r[5] == 0) return;
    c->r[5] = (uint32_t)S8(c->r[6] + 78);
    c->r[7] = 0x354;
    { int64_t m = (int64_t)(int32_t)c->r[5] * (int32_t)c->r[7]; c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
    c->r[5] = 0x09524AF0u;
    c->r[7] = c->lo;
    c->r[5] = c->r[7] + c->r[5];
    c->r[7] = (uint32_t)S8(c->r[5]);
    if (c->r[7] != 0) {
        c->r[5] = (uint32_t)S8(c->r[5] + 1);
        c->r[7] = 0x08ACCB64u;
        c->r[5] += c->r[7];
        c->r[5] = *B(c->r[5]) + 0x28u;
        *H(ARG(0) + 84) = (uint16_t)c->r[5];
    }
    c->r[5] = (uint32_t)S16(c->r[6] + 18) + 0xD8;
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[6] + 22) + 0x28;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
}

/* (fighter): unless its +81 is set, its count at +127 one down; once below zero, the next pair at
 * 0x08A244F0 + its +82: +127 from the first byte and, unless the second is negative, +82 two on and a
 * new object 0x08822EAC (6, the second byte); then 0x0887EF10 and 0x088215C4 (0x20 frame). */
SFA_FUNC(0887EA70, count_127_script_spawn_6) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 81);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 127) - 1;
        c->r[5] = ARG(0) << 24;
        *B(c->r[16] + 127) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 24);
        if ((int32_t)ARG(0) < 0) {
            c->r[5] = (uint32_t)S16(c->r[16] + 82);
            ARG(0) = 0x08A244F0u;
            ARG(0) = c->r[5] + ARG(0);
            c->r[6] = (uint32_t)S8(ARG(0));
            *B(c->r[16] + 127) = (uint8_t)c->r[6];
            ARG(0) = (uint32_t)S8(ARG(0) + 1);
            int neg = (int32_t)ARG(0) < 0;
            c->r[5] += 2;
            if (!neg) {
                *H(c->r[16] + 82) = (uint16_t)c->r[5];
                c->r[5] = ARG(0) & 0xFF;
                ARG(0) = 6; c->r[31] = 0x0887EAD8u; f_08822EAC(c);
            }
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0887EAE0u; f_0887EF10(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0887EAE8u; f_088215C4(c);
    frame_s0_out(c);
}

/* (obj): its count at +82 one down; at zero its step (+4) one up and bit 0 of the half-word at
 * 0x08E75924 set; then on even counts 0x0889E318 and 0x0889E3F8 (0x20 frame). */
SFA_FUNC(0889E29C, count_82_mark_5924_even_calls) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] -= 1;
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 4) + 1u;
        c->r[5] = 0x08E70000u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] + 0x5910;
        c->r[5] = (uint32_t)S16(ARG(0) + 20) | 1;
        *H(ARG(0) + 20) = (uint16_t)c->r[5];
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 82) & 1;
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0889E300u; f_0889E318(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0889E308u; f_0889E3F8(c);
    }
    frame_s0_out(c);
}

/* (obj): step (+4) one up, shown (+1), its picture set (+148, +164 cleared, +86 = 0x12, +24 = 6, +9 =
 * 3, +13, +12, +38, +11 cleared, +14 = 2), then 0x0882196C (obj, the word at 0x08A3C89C) (0x20
 * frame). */
SFA_FUNC(088CE578, set_picture_12_196c) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 4) + 1u;
    c->r[7] = 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    *B(ARG(0) + 1) = 1;
    c->r[5] = 0x12;
    *W(ARG(0) + 148) = 0;
    *H(ARG(0) + 86) = 0x12;
    c->r[5] = 6;
    *W(ARG(0) + 164) = 0;
    c->r[7] = 3;
    *H(ARG(0) + 24) = 6;
    c->r[6] = 0;
    *B(ARG(0) + 9) = 3;
    *B(ARG(0) + 13) = 0;
    c->r[5] = 0;
    *B(ARG(0) + 12) = 0;
    *H(ARG(0) + 38) = 0;
    *B(ARG(0) + 11) = 0;
    c->r[6] = 2;
    c->r[5] = 0x08A3C87Cu;
    *B(ARG(0) + 14) = 2;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(c->r[5] + 32); c->r[31] = 0x088CE5E4u; f_0882196C(c);
    frame_out(c);
}

void f_0880AA74(Cpu *c);

/* (rec): its count at +18 one down; once below zero, +6 cleared and +4 one up (set to 5 instead unless
 * its +114 is 7 or 0x12), 0x0880AA74 and the byte at 0x092E891B cleared (0x10 frame). */
SFA_FUNC(088D1BF4, count_18_next_by_114) {
    c->r[29] -= 0x10;
    c->r[5] = (uint32_t)S16(ARG(0) + 18) - 1;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29]) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 114);
        c->r[6] = 7;
        int seven = c->r[5] == 7;
        c->r[6] = 0x12;
        int up = seven;
        if (!seven) {
            int other = c->r[5] != 0x12;
            c->r[5] = 5;
            up = !other;
        }
        if (up) {
            c->r[5] = *H(ARG(0) + 4);
            *H(ARG(0) + 6) = 0;
            c->r[5] += 1;
            *H(ARG(0) + 4) = (uint16_t)c->r[5];
        } else {
            *H(ARG(0) + 4) = 5;
            *H(ARG(0) + 6) = 0;
        }
        c->r[31] = 0x088D1C54u; f_0880AA74(c);
        ARG(0) = 0x092E88A0u;
        *B(ARG(0) + 123) = 0;
    }
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (): the player record's (0x09525DA0) +4 by the half-words at 0x08A3E8B8 for each of the 16 bits set
 * in the half-word at 0x08A058F2; it becomes 9999 when the low three bits of the byte at 0x08A058F0
 * are all set. */
SFA_FUNC(088D43BC, add_bonus_by_bits) {
    c->r[9] = 0x08A058A0u;
    c->r[6] = 0x09525DA0u;
    c->r[8] = (uint32_t)S16(c->r[9] + 82);
    ARG(0) = 0x08A3E8B8u;
    c->r[10] = 0;
    c->r[7] = 1;
    c->r[5] = *W(c->r[6] + 4);
    do {
        c->r[11] = c->r[7] << (c->r[10] & 31);
        c->r[11] = c->r[8] & c->r[11];
        if (c->r[11] != 0) {
            c->r[11] = *H(ARG(0));
            c->r[5] += c->r[11];
        }
        c->r[10] += 1;
        c->r[11] = c->r[10] < 0x10u;
        ARG(0) += 2;
    } while (c->r[11] != 0);
    ARG(0) = (uint32_t)S8(c->r[9] + 80);
    *W(c->r[6] + 4) = c->r[5];
    ARG(0) &= 7;
    c->r[5] = 7;
    int other = ARG(0) != 7;
    ARG(0) = 0x270F;
    if (!other) *W(c->r[6] + 4) = 0x270F;
}

/* (rec): +12 with bits 0x2000, 0x4000, 0x20000000 and 0x80000000 cleared, +44 the count of bits still
 * set; when its +47 is set, it is cleared once (+44 + 5) / 6 is 1. */
SFA_FUNC(088D4870, count_bits_12_into_44) {
    c->r[8] = *W(ARG(0) + 12);
    c->r[5] = 0x5FFF9FFFu;
    c->r[8] &= c->r[5];
    *W(ARG(0) + 12) = c->r[8];
    c->r[7] = 0;
    c->r[6] = 0;
    c->r[5] = 1;
    c->r[9] = 1;
    int more;
    do {
        c->r[9] = c->r[8] & c->r[9];
        if (c->r[9] != 0) c->r[7] += 1;
        c->r[6] += 1;
        more = (int32_t)c->r[6] < 32;
        c->r[9] = c->r[5] << (c->r[6] & 31);
    } while (more);
    c->r[5] = (uint32_t)S8(ARG(0) + 47);
    *B(ARG(0) + 44) = (uint8_t)c->r[7];
    if (c->r[5] == 0) return;
    c->r[5] = (uint32_t)S8(ARG(0) + 44) + 5;
    c->r[6] = 6;
    DIV(c, c->r[5], c->r[6]);
    c->r[5] = c->lo - 1;
    if (c->r[5] != 0) return;
    *B(ARG(0) + 47) = 0;
}

/* (obj, size): from the 16-byte size record, +12 and +24 the negated halves of its +0 and +2, +14 and
 * +26 those as they are, +60 its +4, +64, +76, +66, +78 its +8, +10, +12, +14. */
SFA_FUNC(088EB338, set_box_from_size) {
    c->r[6] = 0 - (uint32_t)*H(c->r[5]);
    c->r[7] = (uint32_t)((int32_t)c->r[6] >> 1) >> 31;
    c->r[6] = (uint32_t)((int32_t)(c->r[6] + c->r[7]) >> 1);
    *H(ARG(0) + 12) = (uint16_t)c->r[6];
    c->r[6] = 0 - (uint32_t)*H(c->r[5] + 2);
    c->r[7] = (uint32_t)((int32_t)c->r[6] >> 1) >> 31;
    c->r[6] = (uint32_t)((int32_t)(c->r[6] + c->r[7]) >> 1);
    *H(ARG(0) + 24) = (uint16_t)c->r[6];
    c->r[6] = *H(c->r[5]);
    *H(ARG(0) + 14) = (uint16_t)c->r[6];
    c->r[6] = *H(c->r[5] + 2);
    *H(ARG(0) + 26) = (uint16_t)c->r[6];
    c->r[6] = *W(c->r[5] + 4);
    *W(ARG(0) + 60) = c->r[6];
    c->r[6] = *H(c->r[5] + 8);
    *H(ARG(0) + 64) = (uint16_t)c->r[6];
    c->r[6] = *H(c->r[5] + 10);
    *H(ARG(0) + 76) = (uint16_t)c->r[6];
    c->r[6] = *H(c->r[5] + 12);
    *H(ARG(0) + 66) = (uint16_t)c->r[6];
    c->r[5] = *H(c->r[5] + 14);
    *H(ARG(0) + 78) = (uint16_t)c->r[5];
}

/* (fighter): 0x08861848; when its +77 is set, +7 one up, +77 cleared, it turns round (+11 flipped), y
 * (+22) 0x27 less and x (+18) 0x11 forward its new way; then 0x0886DDCC (0x20 frame). */
SFA_FUNC(088FB060, f61848_if_77_turn_step) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x088FB074u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 22);
        c->r[5] ^= 1;
        *B(c->r[16] + 77) = 0;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        ARG(0) -= 0x27;
        c->r[5] = *B(c->r[16] + 11);
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        ARG(0) += c->r[5] != 0 ? 0xFFFFFFEFu : 0x11u;
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x088FB0D0u; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (fighter): when bit 7 of its +75 is set, step 11 and 0x088616EC (fighter, 0x18); else, when its +76
 * and +77 are clear and a direction of 0x70 is held (+760), +7 one up and 0x088616EC (fighter, 0x15);
 * otherwise 0x08861848 (0x20 frame). */
SFA_FUNC(088FE9A8, by_75_or_dir_16ec_18_15) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int neg = (int32_t)c->r[5] < 0;
    c->r[5] = 0xB;
    if (neg) {
        *B(ARG(0) + 7) = 0xB;
        c->r[5] = 0x18; c->r[31] = 0x088FEA2Cu; f_088616EC(c);
        frame_out(c);
        return;
    }
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    c->r[6] = (uint32_t)S8(ARG(0) + 77);
    c->r[5] |= c->r[6];
    if (c->r[5] != 0) { c->r[31] = 0x088FE9D8u; f_08861848(c); frame_out(c); return; }
    c->r[5] = *H(ARG(0) + 760) & 0x70;
    if (c->r[5] == 0) { c->r[31] = 0x088FE9F8u; f_08861848(c); frame_out(c); return; }
    c->r[6] = *B(ARG(0) + 7);
    c->r[5] = 0x15;
    c->r[6] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[6]; c->r[31] = 0x088FEA14u; f_088616EC(c);
    frame_out(c);
}

void f_0886DEC8(Cpu *c); void f_0886B144(Cpu *c); void f_0890C634(Cpu *c);

/* (fighter): 0x08861848; then when its +77 is set, +7 one up, in the air (+73 = 1), its speeds set (+96
 * -0x20000, +104 0, +100 0x60000, +108 -0x6000), 0x0886DDCC and 0x0886B144 (fighter, 0x5E); else
 * 0x0886DEC8 (0x20 frame). */
SFA_FUNC(08907F70, f61848_if_77_hop_b144_5e) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08907F84u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08907F98u; f_0886DEC8(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 1;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 73) = 1;
    ARG(0) = 0xFFFE0000u;
    *W(c->r[16] + 96) = 0xFFFE0000u;
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0x60000;
    c->r[5] = 0xFFFFA000u;
    *W(c->r[16] + 100) = 0x60000;
    *W(c->r[16] + 108) = 0xFFFFA000u;
    ARG(0) = c->r[16]; c->r[31] = 0x08907FDCu; f_0886DDCC(c);
    ARG(0) = c->r[16]; c->r[5] = 0x5E; c->r[31] = 0x08907FE8u; f_0886B144(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848; then when bit 7 of its +77 is set, +7 one up, 0x0886B144 (fighter, 0x60) and
 * 0x0886E3CC (fighter, the byte at 0x08A53755, 4) and (its owner (+92), the byte at 0x08A53757, 4);
 * else 0x0886DDCC (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08908560, f61848_by_77_neg_b144_two_e3cc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08908578u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x089085D4u; f_0886DDCC(c); tail_s0_s1(c); return; }
    c->r[5] = *B(c->r[16] + 7) + 1u;
    ARG(0) = c->r[16];
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x60; c->r[31] = 0x0890859Cu; f_0886B144(c);
    ARG(0) = 0x08A50000u;
    c->r[17] = ARG(0) + 0x3754;
    c->r[5] = *B(c->r[17] + 1);
    ARG(0) = c->r[16];
    c->r[6] = 4; c->r[31] = 0x089085B4u; f_0886E3CC(c);
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = *B(c->r[17] + 3);
    c->r[6] = 4; c->r[31] = 0x089085C4u; f_0886E3CC(c);
    tail_s0_s1(c);
}

/* (fighter): at step 0, +7 = 1, +262 = 1, +254 one down unless its +80 is set, +696 cleared and
 * 0x088616EC (fighter, 0x21); at step 1, 0x0890C634 when bit 7 of its +75 is set, else 0x08861848
 * (0x20 frame). */
SFA_FUNC(0890BF58, start_262_16ec_21_or_c634) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    int later = c->r[6] != 0;
    c->r[5] = 1;
    if (later) {
        if (c->r[6] == 1) {
            c->r[5] = (uint32_t)S8(ARG(0) + 75);
            if ((int32_t)c->r[5] < 0) { c->r[31] = 0x0890BFC0u; f_0890C634(c); }
            else { c->r[31] = 0x0890BFD4u; f_08861848(c); }
        }
        frame_out(c);
        return;
    }
    c->r[6] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)S8(ARG(0) + 80);
    *B(ARG(0) + 262) = 1;
    if (c->r[6] == 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)c->r[5];
    }
    *B(ARG(0) + 696) = 0;
    c->r[5] = 0x21; c->r[31] = 0x0890BF98u; f_088616EC(c);
    frame_out(c);
}

/* (fighter): its side's bit (1 << +337) set in the byte at 0x092E1233 when bit 7 of its +75 is set;
 * when its +77 is set, +77 cleared and a new hidden object 0x08822EAC (0x3A, k) it owns; then
 * 0x08861848 (0x20 frame). Two copies. */
static void mark_side_spawn_3a_at(Cpu *c, uint32_t k, const uint32_t *b) {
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
        ARG(0) = 0x3A;
        c->r[5] = k; c->r[31] = b[0]; f_08822EAC(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            *B(ARG(0) + 1) = 0;
            *W(ARG(0) + 88) = c->r[16];
        }
    }
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_08861848(c);
    frame_s0_out(c);
}
SFA_FUNC(0890CE24, mark_side_spawn_3a_6) {
    static const uint32_t b[2] = { 0x0890CE78u, 0x0890CE94u };
    mark_side_spawn_3a_at(c, 6, b);
}
SFA_FUNC(0890D06C, mark_side_spawn_3a_8) {
    static const uint32_t b[2] = { 0x0890D0C0u, 0x0890D0DCu };
    mark_side_spawn_3a_at(c, 8, b);
}

/* (fighter): v0 = 1 after steps 1, 0, 7, 0, +236 = 4, facing (+11) from +697, +235 = 1, +696 and +127
 * cleared, its owner's (+92) +127 = 0x11, +573 = 0x15, +777 = 1 and 0x088616EC (fighter, 6) (s0 kept,
 * 0x20 frame). */
SFA_FUNC(08910258, steps_1_0_7_0_owner_11_v0) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 92);
    c->r[6] = 1;
    *B(ARG(0) + 4) = 1;
    c->r[6] = 7;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 7;
    *B(ARG(0) + 7) = 0;
    c->r[6] = 4;
    c->r[7] = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 236) = 4;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = 1;
    *B(ARG(0) + 11) = (uint8_t)c->r[7];
    *B(ARG(0) + 235) = 1;
    *B(ARG(0) + 696) = 0;
    *B(ARG(0) + 127) = 0;
    c->r[6] = 0x11;
    *B(c->r[5] + 127) = 0x11;
    c->r[5] = 0x15;
    *B(ARG(0) + 573) = 0x15;
    *B(ARG(0) + 777) = 1;
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 6; c->r[31] = 0x089102BCu; f_088616EC(c);
    c->r[2] = c->r[16];
    frame_s0_out(c);
}

void f_0886E294(Cpu *c); void f_08821330(Cpu *c); void f_0887C408(Cpu *c);

/* (fighter): it moves (x +16 by +96, +96 by +104, y +20 by +100, +100 by +108); v0 = 1 once it is
 * falling (+100 below zero) and y (+22, 0x18 more when bit 7 of its +386 is set) is above its floor
 * (+132) (as half-words), else 0. */
SFA_FUNC(089217D4, move_check_falling_to_floor) {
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
    c->r[7] = c->r[8] + c->r[6];
    *W(ARG(0) + 20) = c->r[7];
    c->r[5] = c->r[6] + c->r[5];
    *W(ARG(0) + 100) = c->r[5];
    if ((int32_t)c->r[5] >= 0) { c->r[2] = 0; return; }
    c->r[6] = (uint32_t)S8(ARG(0) + 386);
    c->r[5] = (uint32_t)S16(ARG(0) + 22);
    if ((int32_t)c->r[6] < 0) c->r[5] = (uint32_t)(int32_t)(int16_t)(c->r[5] + 0x18);
    ARG(0) = (uint32_t)S16(ARG(0) + 132) & 0xFFFF;
    c->r[5] &= 0xFFFF;
    ARG(0) = (int32_t)c->r[5] < (int32_t)ARG(0);
    c->r[2] = ARG(0) != 0 ? 1 : 0;
}

/* (fighter): +656 cleared, x (+16) by +96 and its count at +82 one down; once below zero, +7 one up,
 * +502 cleared, facing (+11) from +697, shown (+1), +656 = 0x1F, y (+22) its floor (+132) and
 * 0x088616EC (fighter, 9) (0x20 frame). */
SFA_FUNC(08922384, slide_count_82_land_16ec_9) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = (uint32_t)S16(ARG(0) + 82);
    *B(ARG(0) + 656) = 0;
    c->r[5] += c->r[6];
    c->r[6] = c->r[7] - 1;
    *W(ARG(0) + 16) = c->r[5];
    c->r[5] = (uint32_t)(int32_t)(int16_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(ARG(0) + 7);
        c->r[6] = (uint32_t)S8(ARG(0) + 697);
        c->r[5] += 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        *B(ARG(0) + 502) = 0;
        c->r[5] = 1;
        *B(ARG(0) + 11) = (uint8_t)c->r[6];
        *B(ARG(0) + 1) = 1;
        c->r[6] = 0x1F;
        c->r[5] = (uint32_t)S16(ARG(0) + 132);
        *B(ARG(0) + 656) = 0x1F;
        *H(ARG(0) + 22) = (uint16_t)c->r[5];
        c->r[5] = 9; c->r[31] = 0x089223F0u; f_088616EC(c);
    }
    frame_out(c);
}

/* (fighter): 0x08861848; then unless its +76 is set, +7 one up, +237 cleared and +573 the byte at
 * 0x08A6A4BC for 0x0886E294's answer (when +81 is set) or for its +194 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089271E4, f61848_unless_76_573_by_a4bc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089271FCu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[17] = 0x08A6A4BCu;
        *B(c->r[16] + 237) = 0;
        if (c->r[5] != 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x08927244u; f_0886E294(c);
            ARG(0) = c->r[2] + c->r[17];
        } else {
            ARG(0) = (uint32_t)S8(c->r[16] + 194);
            ARG(0) += c->r[17];
        }
        ARG(0) = (uint32_t)S8(ARG(0));
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
    }
    tail_s0_s1(c);
}

/* (fighter): when its owner's (+92) +912 is set, step 6, x (+18) at what 0x08821330 answers (0x180
 * further when its +337 is set) and its speeds set (+96 0x30000, +104 0, +108 and +100 -0x2000)
 * (0x20 frame). */
SFA_FUNC(08929E90, by_owner_912_place_drift) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 92);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] + 0x390;
    ARG(0) = *B(ARG(0));
    *W(c->r[29] + 20) = c->r[31];
    int none = ARG(0) == 0;
    ARG(0) = 6;
    if (!none) {
        *B(c->r[16] + 7) = 6;
        ARG(0) = c->r[16]; c->r[31] = 0x08929EC0u; f_08821330(c);
        c->r[6] = (uint32_t)S8(c->r[16] + 337);
        c->r[5] = c->r[2];
        ARG(0) = 0;
        if (c->r[6] != 0) ARG(0) = 0x180;
        c->r[5] = (uint32_t)S16(c->r[5] + 18);
        c->r[6] = 0x30000;
        ARG(0) += c->r[5];
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        *W(c->r[16] + 96) = 0x30000;
        ARG(0) = 0xFFFFE000u;
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 108) = 0xFFFFE000u;
        *W(c->r[16] + 100) = 0xFFFFE000u;
    }
    frame_s0_out(c);
}

/* (fighter): its count at +82 one down; once below zero, steps 1, 0, 0, 0, 0x0887C408 (fighter, its
 * +337, 0x2E), +703 and +702 cleared and 0x0886163C (fighter, 0); else 0x08861848 (0x20 frame). */
SFA_FUNC(0892A020, count_82_reset_c408_163c_0) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] -= 1;
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    int run = (int32_t)ARG(0) >= 0;
    ARG(0) = 1;
    if (run) { ARG(0) = c->r[16]; c->r[31] = 0x0892A090u; f_08861848(c); frame_s0_out(c); return; }
    *B(c->r[16] + 4) = 1;
    *B(c->r[16] + 5) = 0;
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    *B(c->r[16] + 6) = 0;
    *B(c->r[16] + 7) = 0;
    ARG(0) = c->r[16];
    c->r[6] = 0x2E; c->r[31] = 0x0892A06Cu; f_0887C408(c);
    *B(c->r[16] + 703) = 0;
    *B(c->r[16] + 702) = 0;
    ARG(0) = c->r[16]; c->r[5] = 0; c->r[31] = 0x0892A080u; f_0886163C(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848; then when its +77 is set, +7 one up, in the air (+73 = 1), +696 cleared and
 * its speeds set (+96 0x1C000 its way, +104 0, +100 0x80000, +108 -0x5000) (0x20 frame). */
SFA_FUNC(0892C914, f61848_if_77_leap_1c000) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0892C928u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
        *B(c->r[16] + 696) = 0;
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = c->r[5] != 0 ? 0x1C000u : 0xFFFE4000u;
        *W(c->r[16] + 96) = ARG(0);
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0x80000;
        c->r[5] = 0xFFFFB000u;
        *W(c->r[16] + 100) = 0x80000;
        *W(c->r[16] + 108) = 0xFFFFB000u;
    }
    frame_s0_out(c);
}

void f_089320AC(Cpu *c); void f_0893207C(Cpu *c); void f_08931D14(Cpu *c); void f_08861A14(Cpu *c);
void f_08861BCC(Cpu *c); void f_0893A760(Cpu *c); void f_0893A7E4(Cpu *c); void f_0893E0B0(Cpu *c);

/* (fighter): step 3, +235 = 1, 0x08863A50, 0x0886CA2C (fighter, +194) and 0x08861674 (fighter, +194 +
 * 0x18 when its +78 is set or 0x12, 3 more when its +193 is set) (0x20 frame). */
SFA_FUNC(0892FC10, step_3_3a50_ca2c_1674_d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 3;
    c->r[5] = 1;
    *B(c->r[16] + 7) = 3;
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0892FC38u; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x0892FC44u; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = 0x12;
    if (c->r[5] != 0) ARG(0) = 0x18;
    c->r[6] = (uint32_t)S8(c->r[16] + 193);
    c->r[5] = ARG(0);
    if (c->r[6] != 0) {
        ARG(0) += 3;
        c->r[5] = (uint32_t)(int32_t)(int16_t)ARG(0);
    }
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + c->r[6]) & 0xFFFF; c->r[31] = 0x0892FC80u; f_08861674(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848 and 0x089320AC; while y (+22) is above its floor (+132), 0x0893207C, and once it
 * is falling (+100 below zero) with its +825 set, step 2, +123 cleared and 0x088616EC (fighter, 0x2B +
 * +194); on the floor, 0x08931D14 (0x20 frame). */
SFA_FUNC(08931F9C, f20ac_air_207c_or_1d14) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08931FB0u; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08931FB8u; f_089320AC(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0893201Cu; f_08931D14(c); frame_s0_out(c); return; }
    ARG(0) = c->r[16]; c->r[31] = 0x08931FD4u; f_0893207C(c);
    ARG(0) = *W(c->r[16] + 100);
    int rising = (int32_t)ARG(0) >= 0;
    ARG(0) = c->r[16] + 0x334;
    if (!rising) {
        ARG(0) = (uint32_t)S8(ARG(0) + 5);
        if (ARG(0) != 0) {
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            ARG(0) = 2;
            *B(c->r[16] + 7) = 2;
            c->r[5] += 0x2B;
            *B(c->r[16] + 123) = 0;
            c->r[5] &= 0xFFFF;
            ARG(0) = c->r[16]; c->r[31] = 0x0893200Cu; f_088616EC(c);
        }
    }
    frame_s0_out(c);
}

/* (fighter): its count at the byte +82 one down; at zero, +7 one up, its owner (+92) in the air (+73 =
 * 1), +100 = 0x28000, +108 = -0x4800 and 0x08861A14 (fighter, 0x15, 2); else 0x08861BCC (0x20 frame). */
SFA_FUNC(0893422C, count_82b_owner_air_1a14) {
    c->r[29] -= 0x20;
    c->r[6] = ARG(0) + 0x52;
    c->r[5] = *W(ARG(0) + 92);
    c->r[7] = (uint32_t)S8(c->r[6]) - 1;
    c->r[8] = c->r[7] << 24;
    *B(c->r[6]) = (uint8_t)c->r[7];
    c->r[6] = (uint32_t)((int32_t)c->r[8] >> 24);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] != 0) { c->r[31] = 0x089342A0u; f_08861BCC(c); frame_out(c); return; }
    c->r[6] = *B(ARG(0) + 7) + 1u;
    c->r[7] = 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[6];
    *B(c->r[5] + 73) = 1;
    c->r[5] = 0x28000;
    c->r[6] = 0xFFFFB800u;
    *W(ARG(0) + 100) = 0x28000;
    *W(ARG(0) + 108) = 0xFFFFB800u;
    c->r[5] = 0x15;
    c->r[6] = 2; c->r[31] = 0x0893428Cu; f_08861A14(c);
    frame_out(c);
}

/* (fighter, k): when its +194 is 1 and bit 1 of its +290 is set, step 2, in the air (+73 = 1),
 * 0x08861674 (fighter, 0x1E) and its speeds set (+100 0, +108 -0x50, +96 and +104 0); else 0x08861674
 * (fighter, k) (0x20 frame). */
SFA_FUNC(08934A08, by_194_290_hop_or_1674) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = 1;
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] &= 0xFFFF;
    int go = 0;
    if (c->r[6] == 1) {
        c->r[6] = *H(c->r[16] + 290) & 2;
        go = c->r[6] != 0;
    }
    if (!go) { ARG(0) = c->r[16]; c->r[31] = 0x08934A7Cu; f_08861674(c); frame_s0_out(c); return; }
    c->r[5] = 2;
    *B(c->r[16] + 7) = 2;
    *B(c->r[16] + 73) = 1;
    ARG(0) = c->r[16]; c->r[5] = 0x1E; c->r[31] = 0x08934A50u; f_08861674(c);
    ARG(0) = 0xFFFFFFB0u;
    *W(c->r[16] + 100) = 0;
    *W(c->r[16] + 108) = 0xFFFFFFB0u;
    *W(c->r[16] + 96) = 0;
    *W(c->r[16] + 104) = 0;
    frame_s0_out(c);
}

/* (obj): 0x08821044; once y (+22) is above its owner's (+88) floor (+132), 0x0886E3CC (its +92, 8, 12),
 * step (+4) one up, y set to the floor (+20 cleared), 0x0893A760 and 0x0893A7E4 twice; then
 * 0x088219B0 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0893AE88, f1044_to_owner_floor_a760) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0893AEA0u; f_08821044(c);
    c->r[17] = *W(c->r[16] + 88);
    ARG(0) = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (uint32_t)S16(c->r[17] + 132);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) {
        ARG(0) = *W(c->r[16] + 92); c->r[5] = 8; c->r[6] = 0xC; c->r[31] = 0x0893AEC8u; f_0886E3CC(c);
        ARG(0) = *B(c->r[16] + 4) + 1u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[17] + 132);
        *H(c->r[16] + 20) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x0893AEE8u; f_0893A760(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0893AEF0u; f_0893A7E4(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0893AEF8u; f_0893A7E4(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0893AF00u; f_088219B0(c);
    tail_s0_s1(c);
}

/* (fighter): 0x08861848 and 0x0893E0B0; then unless its +76 is set, +7 one up, x (+16) from its +960,
 * y (+22) its floor (+132), facing (+11) from +697, and +125, +778, +126, +541, +698 cleared (0x20
 * frame). */
SFA_FUNC(0893EB4C, f61848_e0b0_place_reset) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0893EB60u; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0893EB68u; f_0893E0B0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = c->r[16] + 0x3B8;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = *W(c->r[5] + 8);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        *W(c->r[16] + 16) = ARG(0);
        ARG(0) = (uint32_t)S8(c->r[16] + 697);
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        c->r[5] = 0;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        *B(c->r[16] + 125) = 0;
        ARG(0) = 0;
        *H(c->r[16] + 778) = 0;
        *B(c->r[16] + 126) = 0;
        *B(c->r[16] + 541) = 0;
        *B(c->r[16] + 698) = 0;
    }
    frame_s0_out(c);
}

void f_0894CC44(Cpu *c); void f_0886BF84(Cpu *c); void f_0886DBE8(Cpu *c); void f_0886DB94(Cpu *c);

/* (fighter): 0x08862004; then +96 = 0x24000 its way (+11) with +104 = 0x800 against it; once falling
 * (+100 below zero) +7 one up, and then 0x20000 instead when its +194 is 2; then 0x08861848 (0x20
 * frame). */
SFA_FUNC(08942B60, f2004_drift_24000) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08942B74u; f_08862004(c);
    c->r[6] = *W(c->r[16] + 100);
    c->r[5] = 0x20000;
    ARG(0) = 0xFFFFF800u;
    int rising = (int32_t)c->r[6] >= 0;
    c->r[5] += 0x4000;
    if (!rising) {
        c->r[6] = *B(c->r[16] + 7);
        c->r[7] = (uint32_t)S8(c->r[16] + 194);
        c->r[6] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[6];
        c->r[6] = 2;
        if (c->r[7] == 2) c->r[5] = 0x20000;
    }
    c->r[6] = *B(c->r[16] + 11);
    if (c->r[6] == 0) {
        c->r[5] = 0 - c->r[5];
        ARG(0) = 0x800;
    }
    *W(c->r[16] + 96) = c->r[5];
    *W(c->r[16] + 104) = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x08942BCCu; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): step 1, +640 cleared, 0x0886D468, 0x088370D8, 0x0887D144, +104 = -0x8000, +108 = -0x5000,
 * +96 and +100 from the 8 bytes for its +194 at 0x08A76330, then 0x088616EC (fighter, 0x18) (0x20
 * frame). */
SFA_FUNC(08945380, start_three_calls_leap_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 7) = 1;
    *B(c->r[16] + 640) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089453A4u; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089453ACu; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089453B4u; f_0887D144(c);
    ARG(0) = 0xFFFF8000u;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    *W(c->r[16] + 104) = 0xFFFF8000u;
    ARG(0) = c->r[5] << 3;
    c->r[5] = 0x08A76330u;
    c->r[6] = 0xFFFFB000u;
    *W(c->r[16] + 108) = 0xFFFFB000u;
    c->r[5] = ARG(0) + c->r[5];
    c->r[6] = *W(c->r[5]);
    *W(c->r[16] + 96) = c->r[6];
    c->r[6] = *W(c->r[5] + 4);
    ARG(0) = c->r[16];
    c->r[5] = 0x18;
    *W(c->r[16] + 100) = c->r[6]; c->r[31] = 0x089453F4u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): when its +77 is 1, step 5, 0x0886B144 (fighter, 0x3A), in the air (+73 = 1) and its
 * speeds set (+100 0x60000, +108 -0x8800, +96 0x20000 its way); then 0x08861848 (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(08947160, if_77_1_b144_3a_leap) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 1) {
        ARG(0) = 5;
        *B(c->r[16] + 7) = 5;
        ARG(0) = c->r[16]; c->r[5] = 0x3A; c->r[31] = 0x08947194u; f_0886B144(c);
        *B(c->r[16] + 73) = 1;
        ARG(0) = 0x60000;
        *W(c->r[16] + 100) = 0x60000;
        ARG(0) = 0xFFFF7800u;
        c->r[5] = *B(c->r[16] + 11);
        *W(c->r[16] + 108) = 0xFFFF7800u;
        c->r[17] = 0x20000;
        if (c->r[5] == 0) c->r[17] = 0xFFFE0000u;
        *W(c->r[16] + 96) = c->r[17];
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089471C8u; f_08861848(c);
    tail_s0_s1(c);
}

/* (fighter): once its owner (+92) is within 0x60 of it (x +18), +7 one up, 0x0894CC44 (fighter, 0x13),
 * +82 = 0x1C and 0x0886163C (fighter, 0x15); else 0x08861848 (0x20 frame). */
SFA_FUNC(089488CC, near_owner_cc44_163c_15) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 92);
    c->r[6] = (uint32_t)S16(ARG(0) + 18);
    c->r[5] = (uint32_t)S16(c->r[5] + 18);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (c->r[5] - c->r[6] + 0x60) & 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < 193;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0894893Cu; f_08861848(c); frame_s0_out(c); return; }
    c->r[5] = *B(c->r[16] + 7) + 1u;
    ARG(0) = c->r[16];
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x13; c->r[31] = 0x08948918u; f_0894CC44(c);
    ARG(0) = 0x1C;
    *H(c->r[16] + 82) = 0x1C;
    ARG(0) = c->r[16]; c->r[5] = 0x15; c->r[31] = 0x0894892Cu; f_0886163C(c);
    frame_s0_out(c);
}

/* (fighter): v0 = 1 when bit 7 of its +386 is clear and 0x0886BF84 says so; then steps 1, 0, 7, 0,
 * +236 and +235 = 1, facing (+11) from +697, +123 cleared and 0x0886DBE8 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0894F644, unless_386_if_bf84_steps_dbe8) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0894F66Cu; f_0886BF84(c);
        int yes = c->r[2] != 0;
        ARG(0) = 1;
        if (yes) {
            *B(c->r[16] + 4) = 1;
            ARG(0) = 7;
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = 7;
            *B(c->r[16] + 7) = 0;
            ARG(0) = 1;
            c->r[5] = (uint32_t)S8(c->r[16] + 697);
            *B(c->r[16] + 236) = 1;
            *B(c->r[16] + 235) = 1;
            *B(c->r[16] + 11) = (uint8_t)c->r[5];
            c->r[17] = 1;
            *B(c->r[16] + 123) = 0;
            ARG(0) = c->r[16]; c->r[31] = 0x0894F6ACu; f_0886DBE8(c);
        }
    }
    c->r[2] = c->r[17];
    tail_s0_s1(c);
}

/* (fighter): v0 = 1 when bit 7 of its +386 is set and 0x0886BF84 says so; then steps 1, 0, 7, 0, +236
 * = 3, +235 = 1, facing (+11) from +697 and 0x0886DB94 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0894F78C, if_386_if_bf84_steps_db94) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0894F7B4u; f_0886BF84(c);
        int yes = c->r[2] != 0;
        ARG(0) = 1;
        if (yes) {
            *B(c->r[16] + 4) = 1;
            ARG(0) = 7;
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = 7;
            ARG(0) = 3;
            *B(c->r[16] + 7) = 0;
            *B(c->r[16] + 236) = 3;
            c->r[5] = 1;
            ARG(0) = (uint32_t)S8(c->r[16] + 697);
            *B(c->r[16] + 235) = 1;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
            c->r[17] = 1;
            ARG(0) = c->r[16]; c->r[31] = 0x0894F7F4u; f_0886DB94(c);
        }
    }
    c->r[2] = c->r[17];
    tail_s0_s1(c);
}
