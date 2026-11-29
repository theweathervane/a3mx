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


void f_0886C508(Cpu *c); void f_0887E420(Cpu *c); void f_08863114(Cpu *c);

/* (fighter): v0 = 1 when its +568 is clear and 0x0886C508 says so; then steps 1, 0, 7, 0, +236 = 6,
 * +235 = 1 and +194 = 1 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0895381C, unless_568_if_c508_steps) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 568);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08953844u; f_0886C508(c);
        int yes = c->r[2] != 0;
        ARG(0) = 1;
        if (yes) {
            *B(c->r[16] + 4) = 1;
            ARG(0) = 7;
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = 7;
            ARG(0) = 6;
            *B(c->r[16] + 7) = 0;
            c->r[5] = 1;
            *B(c->r[16] + 236) = 6;
            *B(c->r[16] + 235) = 1;
            c->r[17] = 1;
            *B(c->r[16] + 194) = 1;
        }
    }
    c->r[2] = c->r[17];
    tail_s0_s1(c);
}

/* (fighter): +123 cleared, +7 one up, 0x0887E420 (fighter, -0x1B, 0), +96 and +104 from the 8 bytes for
 * its +194 at 0x08A831FC, then 0x088616EC (fighter, 0x12) (0x20 frame). */
SFA_FUNC(08955690, up_e420_speeds_by_194_16ec_12) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 123) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0xFFFFFFE5u;
    *W(c->r[29] + 20) = c->r[31];
    c->r[6] = 0; c->r[31] = 0x089556C0u; f_0887E420(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194) << 3;
    c->r[5] = 0x08A831FCu;
    c->r[5] = ARG(0) + c->r[5];
    c->r[6] = *W(c->r[5]);
    *W(c->r[16] + 96) = c->r[6];
    c->r[6] = *W(c->r[5] + 4);
    ARG(0) = c->r[16];
    c->r[5] = 0x12;
    *W(c->r[16] + 104) = c->r[6]; c->r[31] = 0x089556F4u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): +7 one up, +235 = 1, facing (+11) from +697, 0x08863114, 0x0886CA2C (fighter, +194) and
 * 0x08861674 (fighter, 0xC + +194, 3 more when its +193 is set) (0x20 frame). Four copies. */
static void up_3114_ca2c_1674_by_193_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[5] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    ARG(0) = (ARG(0) + 0xC) & 0xFFFF;
    if (c->r[5] != 0) ARG(0) = (ARG(0) + 3) & 0xFFFF;
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = b[2]; f_08861674(c);
    frame_s0_out(c);
}

/* (fighter): +7 one up, +262 = 1, its speeds (+96, +104, +108 from the 12 bytes for its +194 at
 * a table, +100 = 0xC0000), then 0x088616EC (fighter, 0x22 + +194) (0x20 frame). Two copies. */
static void up_262_leap_by_194_16ec_22_at(Cpu *c, uint32_t table, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    c->r[6] = (uint32_t)S8(ARG(0) + 194);
    c->r[5] += 1;
    c->r[7] = 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[8] = c->r[6] + c->r[6];
    *B(ARG(0) + 262) = 1;
    c->r[5] = c->r[6] + c->r[8];
    c->r[7] = table;
    c->r[5] <<= 2;
    c->r[5] += c->r[7];
    c->r[7] = *W(c->r[5]);
    c->r[8] = 0xC0000;
    *W(ARG(0) + 96) = c->r[7];
    *W(ARG(0) + 100) = 0xC0000;
    c->r[7] = *W(c->r[5] + 4);
    *W(ARG(0) + 104) = c->r[7];
    c->r[6] += 0x22;
    c->r[7] = *W(c->r[5] + 8);
    c->r[5] = c->r[6] & 0xFFFF;
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 108) = c->r[7]; c->r[31] = back; f_088616EC(c);
    frame_out(c);
}

/* (fighter): +543 = 2, 0x08861848; then unless bit 7 of its +77 is set, +237 cleared, +7 one up and
 * +573 the byte at 0x08A8433C for 3 (when +81 is set) or for its +194 (0x20 frame). */
SFA_FUNC(08959FB8, f61848_573_by_433c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 2;
    *B(c->r[16] + 543) = 2;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08959FD8u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) >= 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 237) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = 3;
        if (c->r[5] == 0) ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 0x08A8433Cu;
        ARG(0) += c->r[5];
        ARG(0) = (uint32_t)S8(ARG(0));
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
    }
    frame_s0_out(c);
}

/* (obj): its count at +83 one down; once below zero its step (+4) one up; else 0x088215C4 when the
 * bytes at 0x08E7594B and 0x08E75952 add up odd (0x20 frame). Two copies. */
static void count_83_next_or_blink_at(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x53;
    c->r[6] = (uint32_t)S8(c->r[5]) - 1;
    c->r[7] = c->r[6] << 24;
    *B(c->r[5]) = (uint8_t)c->r[6];
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 24);
    *W(c->r[29] + 16) = c->r[31];
    int done = (int32_t)c->r[5] < 0;
    c->r[5] = 0x08E70000u;
    if (done) {
        c->r[5] = *B(ARG(0) + 4) + 1u;
        *B(ARG(0) + 4) = (uint8_t)c->r[5];
        frame_out(c);
        return;
    }
    c->r[5] += 0x5910;
    c->r[6] = (uint32_t)S8(c->r[5] + 59);
    c->r[5] = (uint32_t)S8(c->r[5] + 66);
    c->r[5] = (c->r[6] + c->r[5]) & 1;
    if (c->r[5] != 0) { c->r[31] = back; f_088215C4(c); }
    frame_out(c);
}

void f_0887DF88(Cpu *c); void f_08961448(Cpu *c); void f_0886B68C(Cpu *c); void f_0886E3CC(Cpu *c);

/* (obj): step (+4) one up, its picture from its owner's (+88) (+14, +24, at its x +18 and y +22), +12
 * cleared, +86 = 5, then 0x0887DF88 (obj, 0x48 when its +3 is 5, else 0x49) (0x20 frame). Two
 * copies. */
static void copy_owner_picture_df88_at(Cpu *c, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 4);
    c->r[6] = *W(ARG(0) + 88);
    c->r[5] += 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    c->r[5] = *B(c->r[6] + 14);
    *B(ARG(0) + 14) = (uint8_t)c->r[5];
    c->r[5] = *H(c->r[6] + 24);
    *B(ARG(0) + 12) = 0;
    *H(ARG(0) + 24) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[6] + 18);
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[6] + 22);
    c->r[6] = *B(ARG(0) + 3);
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    c->r[7] = 5;
    c->r[5] = 5;
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 86) = 5;
    if (c->r[6] == 5) { c->r[5] = 0x48; c->r[31] = b1; f_0887DF88(c); }
    else { c->r[5] = 0x49; c->r[31] = b2; f_0887DF88(c); }
    frame_out(c);
}

/* (fighter): at step 0, +7 = 1, +262 = 1, +254 one down unless its +80 is set, +696 cleared and
 * 0x088616EC (fighter, k); later 0x0886469C when bit 7 of its +75 is set, else 0x08861848 (0x20
 * frame). Two copies. */
static void start_262_254_16ec_or_by_75_at(Cpu *c, uint32_t k, const uint32_t *b) {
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
    c->r[5] = k; c->r[31] = b[0]; f_088616EC(c);
    frame_out(c);
}

/* (fighter): unless its +77 is set, +74 = 1 and 0x08861848; then 0x08961448, and when that answers
 * below zero and y (+22) is not past its floor (+132), +196 one up, +73 cleared, +74 = 1 and 0x08861848
 * (0x20 frame). */
SFA_FUNC(0895E088, unless_77_74_then_1448_196) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = 1;
        *B(c->r[16] + 74) = 1;
        ARG(0) = c->r[16]; c->r[31] = 0x0895E0B0u; f_08861848(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0895E0B8u; f_08961448(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (ARG(0) == 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 196) + 1;
            c->r[5] = 1;
            *B(c->r[16] + 196) = (uint8_t)ARG(0);
            *B(c->r[16] + 73) = 0;
            *B(c->r[16] + 74) = 1;
            ARG(0) = c->r[16]; c->r[31] = 0x0895E0F4u; f_08861848(c);
        }
    }
    frame_s0_out(c);
}

/* (fighter): 0x08961448; when it answers below zero and y (+22) is not past its floor (+132), y set
 * to it, +7 one up, +73 cleared, +82 = 16 and 0x0886163C (fighter, 0x11); else 0x08861848 (0x20
 * frame). */
SFA_FUNC(0895F7F0, f1448_land_82_163c_11) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0895F804u; f_08961448(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] == 0) {
            c->r[5] = *B(c->r[16] + 7);
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            ARG(0) = c->r[5] + 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *B(c->r[16] + 73) = 0;
            ARG(0) = 0x10;
            c->r[5] = c->r[16] + 0x52;
            *B(c->r[5]) = 0x10;
            ARG(0) = c->r[16]; c->r[5] = 0x11; c->r[31] = 0x0895F84Cu; f_0886163C(c);
            frame_s0_out(c);
            return;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0895F85Cu; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): its count at +82 one down; once below zero, +7 one up, +82 the half-word for its +194 at
 * 0x08A85DD6 and 0x088616EC (fighter, 0x62); else 0x08861848 (0x20 frame). */
SFA_FUNC(0896022C, count_82_16ec_62) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x08960254u; f_08861848(c); frame_out(c); return; }
    c->r[5] = ARG(0);
    ARG(0) = *B(c->r[5] + 7) + 1u;
    c->r[6] = (uint32_t)S8(c->r[5] + 194);
    *B(c->r[5] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[6] + c->r[6];
    c->r[6] = 0x08A85DD6u;
    ARG(0) += c->r[6];
    c->r[6] = *H(ARG(0));
    ARG(0) = c->r[5];
    *H(c->r[5] + 82) = (uint16_t)c->r[6];
    c->r[5] = 0x62; c->r[31] = 0x08960298u; f_088616EC(c);
    frame_out(c);
}

/* (fighter): +7 one up, the byte at 0x092E124B = 0x30, 0x0886B68C (fighter, 0x5D), 0x0886E3CC (fighter,
 * 9, 0x18) and (its owner (+92), 9, 0x18), then 0x0886DDCC (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08960A20, up_b68c_5d_two_e3cc_ddcc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 92);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[5] = 0x092E1228u;
    ARG(0) = 0x30;
    *B(c->r[5] + 35) = 0x30;
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0x5D; c->r[31] = 0x08960A60u; f_0886B68C(c);
    ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 0x18; c->r[31] = 0x08960A70u; f_0886E3CC(c);
    ARG(0) = c->r[17]; c->r[5] = 9; c->r[6] = 0x18; c->r[31] = 0x08960A80u; f_0886E3CC(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08960A88u; f_0886DDCC(c);
    tail_s0_s1(c);
}

void f_0882E138(Cpu *c); void f_08861724(Cpu *c); void f_0896A34C(Cpu *c); void f_08864740(Cpu *c);
void f_0896F658(Cpu *c);

SFA_FUNC(08958360, up_3114_ca2c_1674_by_193) {
    static const uint32_t b[3] = { 0x08958394u, 0x089583A0u, 0x089583C8u };
    up_3114_ca2c_1674_by_193_at(c, b);
}
SFA_FUNC(08962804, up_3114_ca2c_1674_by_193_b) {
    static const uint32_t b[3] = { 0x08962838u, 0x08962844u, 0x0896286Cu };
    up_3114_ca2c_1674_by_193_at(c, b);
}

/* (fighter): its count at +82 one down; once below zero, +6 one up, 0x0882E138, +10 = 0xFF, +82 =
 * 0x3E, +832 and +78 cleared and 0x08861724 (fighter, 0x2B) (0x20 frame). */
SFA_FUNC(08961EF0, count_82_e138_1724_2b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] -= 1;
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *B(c->r[16] + 6) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 6) = (uint8_t)c->r[5]; c->r[31] = 0x08961F30u; f_0882E138(c);
        ARG(0) = 0xFF;
        c->r[5] = 0x3E;
        *B(c->r[16] + 10) = 0xFF;
        *H(c->r[16] + 82) = 0x3E;
        *W(c->r[16] + 832) = 0;
        *B(c->r[16] + 78) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x2B; c->r[31] = 0x08961F54u; f_08861724(c);
    }
    frame_s0_out(c);
}

/* (fighter): +7 one up when its +123 is set, when bit 238 matches its facing (+11 + 1), or when its
 * +648 is clear and its count at +83 runs out; then 0x0896A34C (0x20 frame). */
SFA_FUNC(08967F9C, up_by_123_238_or_83_a34c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 123);
    *W(c->r[29] + 16) = c->r[31];
    int up = c->r[5] != 0;
    if (!up) {
        c->r[5] = *B(ARG(0) + 11);
        c->r[6] = (uint32_t)S8(ARG(0) + 238);
        c->r[5] += 1;
        c->r[5] = c->r[6] & c->r[5];
        up = c->r[5] != 0;
        if (!up) {
            c->r[5] = (uint32_t)S8(ARG(0) + 648);
            int set = c->r[5] != 0;
            c->r[5] = ARG(0) + 0x52;
            if (set) up = 1;
            else {
                c->r[6] = (uint32_t)S8(c->r[5] + 1) - 1;
                c->r[7] = c->r[6] << 24;
                *B(c->r[5] + 1) = (uint8_t)c->r[6];
                c->r[5] = (uint32_t)((int32_t)c->r[7] >> 24);
                up = c->r[5] == 0;
            }
        }
    }
    if (up) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
    }
    c->r[31] = 0x08968004u; f_0896A34C(c);
    frame_out(c);
}

/* (fighter): x (+16) by +96 its way (+11) and +96 by +104 (both cleared once it is below zero); then
 * 0x08864740 when bit 7 of its +75 is set, else 0x08861848 (0x20 frame). */
SFA_FUNC(089680C0, slow_slide_by_75_4740) {
    c->r[29] -= 0x20;
    c->r[7] = *B(ARG(0) + 11);
    c->r[6] = *W(ARG(0) + 16);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(ARG(0) + 96);
    c->r[6] = c->r[7] != 0 ? c->r[6] + c->r[5] : c->r[6] - c->r[5];
    *W(ARG(0) + 16) = c->r[6];
    c->r[6] = *W(ARG(0) + 104);
    c->r[5] += c->r[6];
    *W(ARG(0) + 96) = c->r[5];
    if ((int32_t)c->r[5] < 0) {
        *W(ARG(0) + 96) = 0;
        *W(ARG(0) + 104) = 0;
    }
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    if ((int32_t)c->r[5] < 0) { c->r[31] = 0x08968118u; f_08864740(c); }
    else { c->r[31] = 0x0896812Cu; f_08861848(c); }
    frame_out(c);
}

/* (fighter): 0x0896F658; once it is falling (+100 below zero) and y (+22) is not past its floor (+132)
 * (as half-words), it lands there (+20, +73 cleared) and +7 one up; else 0x08861848 (0x20 frame). */
SFA_FUNC(0896B3F0, f658_falling_land_up) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0896B404u; f_0896F658(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[6] = ARG(0) & 0xFFFF;
        c->r[5] &= 0xFFFF;
        c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
        if (c->r[5] == 0) {
            c->r[5] = *B(c->r[16] + 7);
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            ARG(0) = c->r[5] + 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *H(c->r[16] + 20) = 0;
            *B(c->r[16] + 73) = 0;
            frame_s0_out(c);
            return;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0896B45Cu; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848; then when bit 7 of its +75 is set, +7 one up, x (+16 cleared, +18 0x2E0 when
 * its +337 is set, else 0x220), it turns round (+11 flipped) and 0x08861724 (fighter, 0x1A) (0x20
 * frame). */
SFA_FUNC(0896BB68, f61848_by_75_place_turn_1724) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0896BB7Cu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 16) = 0;
        ARG(0) = c->r[5] != 0 ? 0x2E0 : 0x220;
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        c->r[5] = *B(c->r[16] + 11) ^ 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        c->r[5] = 0x1A; c->r[31] = 0x0896BBCCu; f_08861724(c);
    }
    frame_s0_out(c);
}

void f_08869FEC(Cpu *c); void f_0887D144(Cpu *c); void f_0886D468(Cpu *c); void f_088370D8(Cpu *c);
void f_0887FD2C(Cpu *c);

/* (fighter): steps 1, 0, 7, 0, +236 = 3, +696 and +127 cleared, +235 = 1, facing (+11) from +697, its
 * owner's (+92) +127 = 0x18, +573 = 0x1C, +193 and +777 = 1, then 0x088616EC (fighter, 0x1E) (0x20
 * frame). */
SFA_FUNC(08973780, steps_1_0_7_0_owner_18) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 92);
    c->r[6] = 1;
    *B(ARG(0) + 4) = 1;
    c->r[6] = 7;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 7;
    c->r[6] = 3;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 236) = 3;
    *B(ARG(0) + 696) = 0;
    c->r[6] = 1;
    c->r[7] = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 235) = 1;
    *B(ARG(0) + 127) = 0;
    *B(ARG(0) + 11) = (uint8_t)c->r[7];
    c->r[7] = 0x18;
    *B(c->r[5] + 127) = 0x18;
    c->r[5] = 0x1C;
    *B(ARG(0) + 573) = 0x1C;
    *B(ARG(0) + 193) = 1;
    *B(ARG(0) + 777) = 1;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = 0x1E; c->r[31] = 0x089737E4u; f_088616EC(c);
    frame_out(c);
}

/* (fighter): 0x0886469C when bit 7 of its +75 is set; else x (+16) by +96 its way (+11) and +96 by
 * +104 (both cleared once it is below zero), then 0x08861848 (0x20 frame). */
SFA_FUNC(08975A2C, by_75_469c_or_slow_slide_b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 0x80;
    if (c->r[5] != 0) { c->r[31] = 0x08975A4Cu; f_0886469C(c); frame_out(c); return; }
    c->r[7] = *B(ARG(0) + 11);
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    if (c->r[7] != 0) c->r[5] += c->r[6];
    else { c->r[7] = 0 - c->r[6]; c->r[5] += c->r[7]; }
    c->r[7] = *W(ARG(0) + 104);
    *W(ARG(0) + 16) = c->r[5];
    c->r[5] = c->r[6] + c->r[7];
    *W(ARG(0) + 96) = c->r[5];
    if ((int32_t)c->r[5] < 0) {
        *W(ARG(0) + 104) = 0;
        *W(ARG(0) + 96) = 0;
    }
    c->r[31] = 0x08975A98u; f_08861848(c);
    frame_out(c);
}

/* (fighter): 0x08861848; it turns round (+11 flipped, +77 cleared) when its +77 is above zero; then
 * when bit 7 of its +75 is set, +7 one up, it turns round again and 0x0886163C (fighter, 10) (0x20
 * frame). */
SFA_FUNC(0897ACD0, f61848_turn_by_77_75_163c_a) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0897ACE4u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) > 0) {
        ARG(0) = *B(c->r[16] + 11);
        *B(c->r[16] + 77) = 0;
        ARG(0) ^= 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] ^ 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[5] = 0xA; c->r[31] = 0x0897AD34u; f_0886163C(c);
    }
    frame_s0_out(c);
}

/* (fighter): v0 = 1 when 0x08869FEC says so; else 1 when its buttons (+760 | +762) hold any of 0x70
 * above 0x20 with one of 0x30 among them, otherwise 0 (0x20 frame). */
SFA_FUNC(0897B72C, by_9fec_or_buttons_70) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0897B740u; f_08869FEC(c);
    if (c->r[2] != 0) { c->r[2] = 1; frame_s0_out(c); return; }
    ARG(0) = *H(c->r[16] + 760);
    c->r[5] = *H(c->r[16] + 762);
    ARG(0) |= c->r[5];
    c->r[16] = ARG(0) & 0xFFFF & 0x70;
    c->r[2] = 0;
    if (c->r[16] != 0) {
        ARG(0) = (int32_t)c->r[16] < 33;
        c->r[2] = 0;
        if (ARG(0) == 0) {
            c->r[2] = c->r[16] & 0x30;
            c->r[2] = 0 < c->r[2];
        }
    }
    frame_s0_out(c);
}

/* (fighter): +196 one up, 0x0887D144, 0x0886D468, 0x088370D8, +837, +123 and +10 cleared, +82 the
 * half-word for its +194 at 0x08A927E4, then 0x088616EC (fighter, 0x1F + +194) (0x20 frame). */
SFA_FUNC(0897FBB8, up_196_three_calls_16ec_1f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 196);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += 1;
    *B(c->r[16] + 196) = (uint8_t)c->r[5]; c->r[31] = 0x0897FBD8u; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0897FBE0u; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0897FBE8u; f_088370D8(c);
    ARG(0) = c->r[16] + 0x334;
    *B(ARG(0) + 17) = 0;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = 0x08A90000u;
    *B(c->r[16] + 123) = 0;
    c->r[5] = ARG(0) + ARG(0);
    c->r[6] += 0x27E4;
    *B(c->r[16] + 10) = 0;
    c->r[5] += c->r[6];
    c->r[5] = (uint32_t)S16(c->r[5]);
    ARG(0) += 0x1F;
    *H(c->r[16] + 82) = (uint16_t)c->r[5];
    c->r[5] = ARG(0) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x0897FC24u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): when its +76 is set, +196 one up, +237 = 1 when +81 is set (else -1) and 0x0887FD2C
 * (fighter, -0x1E, 0x51); then 0x08861848 (0x20 frame). */
SFA_FUNC(0897FC34, if_76_196_fd2c_51) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0897FC54u; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 196);
    c->r[5] = (uint32_t)S8(c->r[16] + 81);
    ARG(0) += 1;
    *B(c->r[16] + 196) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] != 0 ? 1 : 0xFFFFFFFFu;
    *B(c->r[16] + 237) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0xFFFFFFE2u;
    c->r[6] = 0x51; c->r[31] = 0x0897FC94u; f_0887FD2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0897FC9Cu; f_08861848(c);
    frame_s0_out(c);
}

void f_08987440(Cpu *c); void f_08822EAC(Cpu *c); void f_08861BE8(Cpu *c); void f_08861A38(Cpu *c);

SFA_FUNC(08989D2C, up_3114_ca2c_1674_by_193_c) {
    static const uint32_t b[3] = { 0x08989D60u, 0x08989D6Cu, 0x08989D94u };
    up_3114_ca2c_1674_by_193_at(c, b);
}

/* (fighter): 0x08862004; when it says so, step 2, +282 and +73 cleared, it lands (y +20 its floor
 * +132), x (+16) to its whole pixel, 0x0887C614 and 0x0886163C (fighter, 0x11); else 0x08861848 (0x20
 * frame). */
SFA_FUNC(089802B4, f2004_land_whole_163c_11) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089802C8u; f_08862004(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089802D8u; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = 2;
    *B(c->r[16] + 7) = 2;
    *B(c->r[16] + 282) = 0;
    ARG(0) <<= 16;
    c->r[5] = 0xFFFF0000u;
    c->r[6] = *W(c->r[16] + 16);
    *B(c->r[16] + 73) = 0;
    ARG(0) &= c->r[5];
    *W(c->r[16] + 20) = ARG(0);
    ARG(0) = c->r[6] & c->r[5];
    *W(c->r[16] + 16) = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x08980314u; f_0887C614(c);
    ARG(0) = c->r[16]; c->r[5] = 0x11; c->r[31] = 0x08980320u; f_0886163C(c);
    frame_s0_out(c);
}

/* (fighter): +196 one up, a new object 0x08822EAC (0x20, its +338) that it owns, shown, with its
 * picture (+12..+14) and kept at its +88; then 0x08861848 (0x20 frame). */
SFA_FUNC(089831DC, up_196_spawn_20_by_338) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 196);
    c->r[5] = (uint32_t)S8(c->r[16] + 338);
    ARG(0) += 1;
    *B(c->r[16] + 196) = (uint8_t)ARG(0);
    c->r[5] &= 0xFF;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 0x20; c->r[31] = 0x08983208u; f_08822EAC(c);
    ARG(0) = c->r[2];
    c->r[5] = 1;
    if (ARG(0) != 0) {
        *B(ARG(0) + 1) = 1;
        *W(ARG(0) + 88) = c->r[16];
        c->r[5] = (uint32_t)S8(c->r[16] + 12);
        *B(ARG(0) + 12) = (uint8_t)c->r[5];
        c->r[5] = *B(c->r[16] + 13);
        *B(ARG(0) + 13) = (uint8_t)c->r[5];
        c->r[5] = *B(c->r[16] + 14);
        *B(ARG(0) + 14) = (uint8_t)c->r[5];
        *W(c->r[16] + 88) = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08983240u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): 0x08987440; once y (+22) is not past its floor (+132), it lands there (+20, +73 cleared),
 * 0x0887C614, +7 one up and +74 = 1; then 0x08861848 unless its +77 is set (0x20 frame). */
SFA_FUNC(08983878, f7440_land_c614_up_74) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0898388Cu; f_08987440(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    int past = c->r[5] != 0;
    c->r[5] = 0;
    if (!past) {
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *B(c->r[16] + 73) = 0;
        ARG(0) = 0;
        *H(c->r[16] + 20) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x089838B8u; f_0887C614(c);
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 74) = 1;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089838E0u; f_08861848(c); }
    frame_s0_out(c);
}

/* (fighter): steps 1, 0, 7, 0, +236 = 7, +696 = 1, +235 = 1, +127 cleared, facing (+11) from +697, its
 * owner's (+92) +127 = 0x17, +573 = 0x1B, +193 and +777 = 1, then 0x088616EC (fighter, 12) (0x20
 * frame). */
SFA_FUNC(0898A77C, steps_1_0_7_0_owner_17_c) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 92);
    c->r[6] = 1;
    *B(ARG(0) + 4) = 1;
    c->r[6] = 7;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 7;
    c->r[6] = 7;
    *B(ARG(0) + 7) = 0;
    c->r[7] = 1;
    *B(ARG(0) + 236) = 7;
    *B(ARG(0) + 696) = 1;
    c->r[6] = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 235) = 1;
    *B(ARG(0) + 127) = 0;
    *B(ARG(0) + 11) = (uint8_t)c->r[6];
    c->r[6] = 0x17;
    *B(c->r[5] + 127) = 0x17;
    c->r[5] = 0x1B;
    *B(ARG(0) + 573) = 0x1B;
    *B(ARG(0) + 193) = 1;
    *B(ARG(0) + 777) = 1;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = 0xC; c->r[31] = 0x0898A7E0u; f_088616EC(c);
    frame_out(c);
}

/* (rec, fighter): 0x08861BE8 (fighter); then when its +76 is set and 0x08862004 says so, the rec's +196
 * one up, it lands (y +20 its floor +132, +73 cleared) and 0x08861A38 (fighter, 0x5D, 1) (s0, s1 kept,
 * 0x20 frame). Two copies. */
static void f1be8_if_76_land_1a38_5d_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[16] = c->r[5];
    c->r[17] = ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_08861BE8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = b[1]; f_08862004(c);
        if (c->r[2] != 0) {
            ARG(0) = (uint32_t)S8(c->r[17] + 196) + 1;
            c->r[5] = 0x5D;
            *B(c->r[17] + 196) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            *B(c->r[16] + 73) = 0;
            ARG(0) <<= 16;
            *W(c->r[16] + 20) = ARG(0);
            ARG(0) = c->r[16];
            c->r[6] = 1; c->r[31] = b[2]; f_08861A38(c);
        }
    }
    tail_s0_s1(c);
}

void f_08999370(Cpu *c);

SFA_FUNC(089912C8, f1be8_if_76_land_1a38_5d) {
    static const uint32_t b[3] = { 0x089912E8u, 0x089912FCu, 0x08991330u };
    f1be8_if_76_land_1a38_5d_at(c, b);
}
SFA_FUNC(08997820, f1be8_if_76_land_1a38_5d_b) {
    static const uint32_t b[3] = { 0x08997840u, 0x08997854u, 0x08997888u };
    f1be8_if_76_land_1a38_5d_at(c, b);
}
SFA_FUNC(0895CE74, start_262_254_16ec_0_or_by_75) {
    static const uint32_t b[3] = { 0x0895CEB4u, 0x0895CED4u, 0x0895CEE8u };
    start_262_254_16ec_or_by_75_at(c, 0, b);
}
SFA_FUNC(08998194, start_262_254_16ec_4d_or_by_75) {
    static const uint32_t b[3] = { 0x089981D4u, 0x089981F4u, 0x08998208u };
    start_262_254_16ec_or_by_75_at(c, 0x4D, b);
}

/* (fighter): when its +77 is set, +7 one up, the byte at 0x092E124B = 0x30, 0x0886B68C (fighter, 0x51),
 * 0x0886E3CC (fighter, 9, 5) and (its owner (+92), 9, 5); then 0x08861848 and 0x0886DDCC (0x20
 * frame). */
SFA_FUNC(089920EC, if_77_b68c_51_two_e3cc_ddcc) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 0x30;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x092E1228u;
        *B(ARG(0) + 35) = 0x30;
        ARG(0) = c->r[16]; c->r[5] = 0x51; c->r[31] = 0x0899212Cu; f_0886B68C(c);
        ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 5; c->r[31] = 0x0899213Cu; f_0886E3CC(c);
        ARG(0) = *W(c->r[16] + 92); c->r[5] = 9; c->r[6] = 5; c->r[31] = 0x0899214Cu; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08992154u; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0899215Cu; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (fighter): +543 = 2; when bit 7 of its +77 is set, +7 one up, +237 = 1 when +81 is set (else -1)
 * and 0x0887FD2C (fighter, -6, 0x16); then 0x08861848 (0x20 frame). */
SFA_FUNC(08996034, by_77_neg_fd2c_16) {
    c->r[29] -= 0x20;
    c->r[5] = 2;
    c->r[6] = (uint32_t)S8(ARG(0) + 77);
    *B(ARG(0) + 543) = 2;
    c->r[5] = c->r[6] & 0x80;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0xFFFFFFFAu;
        c->r[6] = 0x16; c->r[31] = 0x08996090u; f_0887FD2C(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08996098u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848 unless its +77 is set; then 0x08999370, and once y (+22) is not past its floor
 * (+132), +7 one up, it lands (y +20 the floor, +73 cleared) and 0x088616EC (fighter, 0x4A + +194)
 * (0x20 frame). */
SFA_FUNC(08996420, f9370_land_16ec_4a) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08996440u; f_08861848(c); }
    ARG(0) = c->r[16]; c->r[31] = 0x08996448u; f_08999370(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 7);
        c->r[6] = (uint32_t)S8(c->r[16] + 194);
        c->r[5] += 1;
        ARG(0) <<= 16;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *W(c->r[16] + 20) = ARG(0);
        c->r[5] = c->r[6] + 0x4A;
        *B(c->r[16] + 73) = 0;
        c->r[5] &= 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x08996488u; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* The end of a routine with s0, s1 kept in a 0x20 frame: s0's +600 the player record (0x092E47D0 for
 * side bit 0 of its +337, else 0x092E4C68) when that record's +338 is 0x1E, else cleared (cleared too
 * when +337 is zero); then s1's +176 the word at 0x08A96FE0. */
SFA_FUNC(0899A550, tail_600_by_side_record) {
    ARG(0) = (uint32_t)S8(c->r[16] + 337);
    c->r[5] = ARG(0) & 1;
    if (ARG(0) == 0) *W(c->r[16] + 600) = 0;
    else {
        int odd = c->r[5] != 0;
        ARG(0) = 0x1E;
        c->r[6] = odd ? 0x092E47D0u : 0x092E4C68u;
        c->r[5] = (uint32_t)S8(c->r[6] + 338);
        *W(c->r[16] + 600) = c->r[5] == 0x1E ? c->r[6] : 0;
    }
    ARG(0) = 0x08A96F98u;
    ARG(0) = *W(ARG(0) + 72);
    *W(c->r[17] + 176) = ARG(0);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

void f_0886BF84(Cpu *c); void f_0886DB94(Cpu *c);

/* (fighter): 0x08861848 while the byte at 0x092E124C or 0x092E1244 is set; else +7 one up and 0x0886163C
 * (fighter, the half-word for its +692 at 0x08A9AF18) (0x20 frame). */
SFA_FUNC(0899CD68, unless_round_flags_163c_by_692_af18) {
    c->r[29] -= 0x20;
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[5] + 36);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] != 0) { c->r[31] = 0x0899CDACu; f_08861848(c); frame_out(c); return; }
    c->r[5] = (uint32_t)S8(c->r[5] + 28);
    if (c->r[5] != 0) { c->r[31] = 0x0899CD98u; f_08861848(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 7);
    c->r[6] = (uint32_t)S8(ARG(0) + 692);
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = c->r[6] + c->r[6];
    c->r[6] = 0x08A9AF18u;
    c->r[5] += c->r[6];
    c->r[5] = *H(c->r[5]); c->r[31] = 0x0899CDDCu; f_0886163C(c);
    frame_out(c);
}

/* (fighter): 0x08862004; then once its owner (+92) is within 55 of it (x +18), +7 one up, +82 = 16 and
 * +605 = 16 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0899E19C, f2004_near_owner_up_82_605) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); c->r[31] = 0x0899E1B8u; f_08862004(c);
    c->r[6] = (uint32_t)S16(c->r[16] + 18);
    c->r[5] = (uint32_t)S16(c->r[17] + 18);
    ARG(0) = c->r[6] - c->r[5];
    c->r[6] = c->r[5] - c->r[6];
    if ((int32_t)ARG(0) >= 0) c->r[6] = (int32_t)ARG(0) < 56;
    else c->r[6] = (int32_t)c->r[6] < 56;
    if (c->r[6] != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 0x10;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 82) = 0x10;
        *B(c->r[16] + 605) = 0x10;
    }
    tail_s0_s1(c);
}

/* (fighter): +7 one up, 0x0887D144, 0x0886D468, 0x088370D8, +100 and +108 cleared, +827 the byte for
 * its +194 at 0x08A9C0B4, then 0x088616EC (fighter, +827) (0x20 frame). */
SFA_FUNC(089A08DC, up_three_calls_827_16ec) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5]; c->r[31] = 0x089A08FCu; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089A0904u; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089A090Cu; f_088370D8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0x08A9C0B4u;
    *W(c->r[16] + 100) = 0;
    *W(c->r[16] + 108) = 0;
    ARG(0) += c->r[5];
    ARG(0) = *B(ARG(0));
    c->r[5] = c->r[16] + 0x334;
    *B(c->r[5] + 7) = (uint8_t)ARG(0);
    c->r[5] = (uint32_t)S8(c->r[5] + 7);
    ARG(0) = c->r[16];
    c->r[5] &= 0xFFFF; c->r[31] = 0x089A0948u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): when its +77 is set, +7 one up, it steps 0x20 forward (x +18, its way +11), 0x08861848 and
 * 0x0886DDCC; else 0x08861848 and 0x0886DEC8 (0x20 frame). */
SFA_FUNC(089A1B74, if_77_step_20_ddcc_or_dec8) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089A1BD8u; f_08861848(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089A1BE0u; f_0886DEC8(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    ARG(0) += c->r[5] != 0 ? 0x20 : 0xFFFFFFE0u;
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x089A1BC0u; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089A1BC8u; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (fighter): at step 0, +262 and +7 = 1, +254 one down unless its +80 is set, +696 and +235 cleared
 * and 0x088616EC (fighter, 15); later 0x0886469C when bit 7 of its +75 is set, else 0x08861848 (0x20
 * frame). */
SFA_FUNC(089A6628, start_262_254_235_16ec_f_or_by_75) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    int later = c->r[5] != 0;
    c->r[5] = 1;
    if (later) {
        c->r[5] = (uint32_t)S8(ARG(0) + 75);
        if ((int32_t)c->r[5] < 0) { c->r[31] = 0x089A6688u; f_0886469C(c); }
        else { c->r[31] = 0x089A669Cu; f_08861848(c); }
        frame_out(c);
        return;
    }
    *B(ARG(0) + 262) = 1;
    c->r[6] = (uint32_t)S8(ARG(0) + 80);
    *B(ARG(0) + 7) = 1;
    if (c->r[6] == 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)c->r[5];
    }
    *B(ARG(0) + 696) = 0;
    *B(ARG(0) + 235) = 0;
    c->r[5] = 0xF; c->r[31] = 0x089A6668u; f_088616EC(c);
    frame_out(c);
}

/* (fighter): v0 = 1 when bit 7 of its +386 is clear and 0x0886BF84 says so; then steps 1, 0, 7, 0,
 * +236 = 14, facing (+11) from +697 and 0x0886DB94 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089AA8F0, unless_386_if_bf84_steps_db94) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089AA918u; f_0886BF84(c);
        int yes = c->r[2] != 0;
        ARG(0) = 1;
        if (yes) {
            *B(c->r[16] + 4) = 1;
            ARG(0) = 7;
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = 7;
            *B(c->r[16] + 7) = 0;
            ARG(0) = 0xE;
            c->r[5] = (uint32_t)S8(c->r[16] + 697);
            *B(c->r[16] + 236) = 0xE;
            c->r[17] = 1;
            *B(c->r[16] + 11) = (uint8_t)c->r[5];
            ARG(0) = c->r[16]; c->r[31] = 0x089AA950u; f_0886DB94(c);
        }
    }
    c->r[2] = c->r[17];
    tail_s0_s1(c);
}

void f_0887FC70(Cpu *c);

SFA_FUNC(089591E4, up_262_leap_by_194_16ec_22) { up_262_leap_by_194_16ec_22_at(c, 0x08A842A0u, 0x08959248u); }
SFA_FUNC(089B1538, up_262_leap_by_194_16ec_22_b) { up_262_leap_by_194_16ec_22_at(c, 0x08AA3C8Cu, 0x089B159Cu); }
SFA_FUNC(089B0694, up_3114_ca2c_1674_by_193_d) {
    static const uint32_t b[3] = { 0x089B06C8u, 0x089B06D4u, 0x089B06FCu };
    up_3114_ca2c_1674_by_193_at(c, b);
}

/* (fighter): v0 = whether 0x0886BF84 says so; when it does, steps 1, 0, 7, 0, +236 cleared, +235 = 1,
 * facing (+11) and +78 from +697 and 0x0886DB94 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089AB254, if_bf84_steps_face_78_db94) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 0; c->r[31] = 0x089AB270u; f_0886BF84(c);
    int yes = c->r[2] != 0;
    ARG(0) = 1;
    if (yes) {
        *B(c->r[16] + 4) = 1;
        ARG(0) = 7;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 7;
        *B(c->r[16] + 7) = 0;
        *B(c->r[16] + 236) = 0;
        ARG(0) = 1;
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 235) = 1;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        c->r[17] = 1;
        *B(c->r[16] + 78) = (uint8_t)c->r[5];
        ARG(0) = c->r[16]; c->r[31] = 0x089AB2B0u; f_0886DB94(c);
    }
    c->r[2] = c->r[17];
    tail_s0_s1(c);
}

/* (fighter): its count at +82 one down; when its +77 is set, step 2, +237 = 1 when +81 is set (else -1),
 * 0x0887FD2C (fighter, 0x1E, 0x30) and 0x0887FC70 (fighter, -0x2C, 0x30); then 0x08861848 (0x20 frame). */
SFA_FUNC(089AC374, count_82_if_77_fd2c_fc70) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    c->r[6] = (uint32_t)S8(ARG(0) + 77);
    c->r[5] -= 1;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[6] != 0) {
        ARG(0) = 2;
        *B(c->r[16] + 7) = 2;
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = 0xFFFFFFFFu;
        if (c->r[5] != 0) ARG(0) = 1;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[5] = 0x1E; c->r[6] = 0x30; c->r[31] = 0x089AC3C4u; f_0887FD2C(c);
        ARG(0) = c->r[16]; c->r[5] = 0xFFFFFFD4u; c->r[6] = 0x30; c->r[31] = 0x089AC3D4u; f_0887FC70(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089AC3DCu; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848; then when its +77 is set, step 2, +77 cleared, in the air (+73 = 1) and its
 * speeds set (+104 0, +96 the word for its +194 at 0x08AA2C3C, +100 0x70000, +108 -0x5800) (0x20
 * frame). */
SFA_FUNC(089AD8B8, f61848_if_77_leap_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089AD8CCu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    int set = ARG(0) != 0;
    ARG(0) = 2;
    if (set) {
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        *B(c->r[16] + 7) = 2;
        ARG(0) = 1;
        *B(c->r[16] + 77) = 0;
        *B(c->r[16] + 73) = 1;
        ARG(0) = c->r[5] << 2;
        c->r[5] = 0x08AA2C3Cu;
        ARG(0) += c->r[5];
        ARG(0) = *W(ARG(0));
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = 0x70000;
        c->r[5] = 0xFFFFA800u;
        *W(c->r[16] + 100) = 0x70000;
        *W(c->r[16] + 108) = 0xFFFFA800u;
    }
    frame_s0_out(c);
}

/* (fighter): when its +77 is 1, +77 cleared and the byte at 0x092E124B = 0x18; its count at +82, when
 * set, one down, and at zero its side's bit (1 << +337) set in the byte at 0x092E1233; then 0x08861848
 * (0x20 frame). (A copy of 0x088FBC5C.) */
SFA_FUNC(089AF078, by_77_1_count_82_mark_side_b) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 77);
    c->r[5] = 1;
    *W(c->r[29] + 16) = c->r[31];
    int other = c->r[6] != 1;
    c->r[7] = 0x092E0000u;
    if (!other) {
        *B(ARG(0) + 77) = 0;
        c->r[6] = 0x18;
        c->r[7] += 0x1228;
        *B(c->r[7] + 35) = 0x18;
    }
    c->r[6] = (uint32_t)S16(ARG(0) + 82);
    int none = c->r[6] == 0;
    c->r[6] -= 1;
    if (!none) {
        c->r[7] = c->r[6] << 16;
        *H(ARG(0) + 82) = (uint16_t)c->r[6];
        c->r[6] = (uint32_t)((int32_t)c->r[7] >> 16);
        int run = c->r[6] != 0;
        c->r[7] = 0x092E0000u;
        if (!run) {
            c->r[6] = (uint32_t)S8(ARG(0) + 337);
            c->r[7] += 0x1228;
            c->r[8] = (uint32_t)S8(c->r[7] + 11);
            c->r[5] <<= (c->r[6] & 31);
            c->r[5] = c->r[8] | c->r[5];
            *B(c->r[7] + 11) = (uint8_t)c->r[5];
        }
    }
    c->r[31] = 0x089AF0E0u; f_08861848(c);
    frame_out(c);
}

void f_0886AE04(Cpu *c); void f_088D3EC0(Cpu *c); void f_089BB11C(Cpu *c); void f_089BB0F0(Cpu *c);
void f_088D2E04(Cpu *c); void f_088D2E54(Cpu *c); void f_088D3B88(Cpu *c); void f_088D3B64(Cpu *c);

SFA_FUNC(0895B0DC, count_83_next_or_blink) { count_83_next_or_blink_at(c, 0x0895B12Cu); }
SFA_FUNC(089B3424, count_83_next_or_blink_b) { count_83_next_or_blink_at(c, 0x089B3474u); }
SFA_FUNC(0895B2BC, copy_owner_picture_df88) { copy_owner_picture_df88_at(c, 0x0895B314u, 0x0895B328u); }
SFA_FUNC(089B3604, copy_owner_picture_df88_b) { copy_owner_picture_df88_at(c, 0x089B365Cu, 0x089B3670u); }

/* (fighter): when 0x0886AE04 (fighter, 0x66) says so, +7 one up, its speeds set (+104 0, +96 0, +100
 * 0x10000, +108 -0x6000) and 0x088616EC (fighter, 0x1A); else +7 = 2 and 0x088616EC (fighter, 0x2F)
 * (0x20 frame). */
SFA_FUNC(089B7348, ae04_hop_or_16ec_2f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0x66; c->r[31] = 0x089B7360u; f_0886AE04(c);
    int yes = c->r[2] != 0;
    ARG(0) = 2;
    if (!yes) {
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16]; c->r[5] = 0x2F; c->r[31] = 0x089B7378u; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[16] + 104) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[16] + 96) = 0;
    ARG(0) = 0x10000;
    c->r[5] = 0xFFFFA000u;
    *W(c->r[16] + 100) = 0x10000;
    *W(c->r[16] + 108) = 0xFFFFA000u;
    ARG(0) = c->r[16]; c->r[5] = 0x1A; c->r[31] = 0x089B73B0u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): 0x088D3EC0; unless its +76 is set, +7 one up, +591 = 1, 0x089BB0F0 (facing right, +11)
 * or 0x089BB11C, 0x088D2E04 (fighter, 0x22) and 0x088D2E54 (fighter, 0x54); then 0x0886DDCC (0x20
 * frame). */
SFA_FUNC(089BAD28, f3ec0_unless_76_turn_calls) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089BAD3Cu; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = *B(c->r[16] + 11);
        *B(c->r[16] + 591) = 1;
        if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x089BAD7Cu; f_089BB0F0(c); }
        else { ARG(0) = c->r[16]; c->r[31] = 0x089BAD6Cu; f_089BB11C(c); }
        ARG(0) = c->r[16]; c->r[5] = 0x22; c->r[31] = 0x089BAD88u; f_088D2E04(c);
        ARG(0) = c->r[16]; c->r[5] = 0x54; c->r[31] = 0x089BAD94u; f_088D2E54(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089BAD9Cu; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (obj): shown (+1) by the byte at its owner's (+88) record (+296) +k; when shown and its +78 already
 * holds that byte, 0x088D3B88 (obj, 0x08AAE47C), else +78 takes it and 0x088D3B64 (obj, 0x08AAE47C,
 * it); when hidden, +78 cleared too (0x20 frame). Two copies. */
static void shown_by_record_byte_at(Cpu *c, uint32_t k, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[6] = *W(ARG(0) + 88);
    c->r[7] = *W(c->r[6] + 296);
    c->r[7] = *B(c->r[7] + k);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = 0x08AAE47Cu;
    if (c->r[7] == 0) {
        *B(ARG(0) + 1) = 0;
        *B(ARG(0) + 78) = 0;
        frame_out(c);
        return;
    }
    c->r[7] = 1;
    *B(ARG(0) + 1) = 1;
    c->r[7] = *W(c->r[6] + 296);
    c->r[8] = (uint32_t)S8(ARG(0) + 78);
    c->r[7] = *B(c->r[7] + k);
    if (c->r[8] != c->r[7]) {
        *B(ARG(0) + 78) = (uint8_t)c->r[7];
        c->r[6] = *W(c->r[6] + 296);
        c->r[6] = *B(c->r[6] + k); c->r[31] = b[1]; f_088D3B64(c);
    } else {
        c->r[31] = b[0]; f_088D3B88(c);
    }
    frame_out(c);
}
SFA_FUNC(089C4C04, shown_by_record_10) {
    static const uint32_t b[2] = { 0x089C4C48u, 0x089C4C60u };
    shown_by_record_byte_at(c, 10, b);
}
SFA_FUNC(089C4C80, shown_by_record_11) {
    static const uint32_t b[2] = { 0x089C4CC4u, 0x089C4CDCu };
    shown_by_record_byte_at(c, 11, b);
}

void f_088D3DD8(Cpu *c); void f_089E0324(Cpu *c); void f_089D8C40(Cpu *c); void f_08821AA8(Cpu *c);

/* (obj): 0x088D3DD8, x (+16) and y (+20) by +96 and +100, and its count at +141 one down; at zero, +7
 * cleared, step (+4) one up and hidden (+1 cleared) (0x20 frame). */
SFA_FUNC(089C506C, d3dd8_move_count_141) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089C5080u; f_088D3DD8(c);
    ARG(0) = *W(c->r[16] + 16);
    c->r[5] = *W(c->r[16] + 96);
    c->r[6] = *W(c->r[16] + 20);
    ARG(0) += c->r[5];
    c->r[5] = *W(c->r[16] + 100);
    c->r[7] = (uint32_t)S8(c->r[16] + 141);
    *W(c->r[16] + 16) = ARG(0);
    ARG(0) = c->r[6] + c->r[5];
    c->r[5] = c->r[7] - 1;
    *W(c->r[16] + 20) = ARG(0);
    ARG(0) = (uint32_t)(int32_t)(int8_t)c->r[5];
    *B(c->r[16] + 141) = (uint8_t)c->r[5];
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 4);
        *B(c->r[16] + 7) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        *B(c->r[16] + 1) = 0;
    }
    frame_s0_out(c);
}

/* (obj): when the byte at its record's (+296) +11 is 1..8 and not already its +142, +142 takes it and
 * 0x088D2E54 (the owner (+88)'s +92, the byte for it at 0x08AB18A7); a zero clears +142 (0x20
 * frame). */
SFA_FUNC(089C5BF4, set_142_by_record_11_2e54) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 296);
    c->r[6] = *W(ARG(0) + 88);
    c->r[5] = *B(c->r[5] + 11) & 0xFF;
    c->r[7] = (int32_t)c->r[5] < 9;
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] = *W(c->r[6] + 92);
    if (c->r[7] != 0) {
        if (c->r[5] == 0) *B(ARG(0) + 142) = 0;
        else {
            c->r[7] = (uint32_t)S8(ARG(0) + 142);
            int same = c->r[7] == c->r[5];
            c->r[7] = c->r[5] - 1;
            if (!same) {
                *B(ARG(0) + 142) = (uint8_t)c->r[5];
                c->r[5] = 0x08AB18A8u;
                ARG(0) = (uint32_t)(int32_t)(int16_t)c->r[7] + c->r[5];
                c->r[7] <<= 16;
                c->r[5] = *B(ARG(0));
                ARG(0) = c->r[6]; c->r[31] = 0x089C5C58u; f_088D2E54(c);
            }
        }
    }
    frame_out(c);
}

/* (obj): +78 the mask of which of +80, +136, +137, +138 are set (bits 0..3), each copied to +139..+142. */
SFA_FUNC(089CD408, mask_78_from_80_136_138) {
    c->r[5] = (uint32_t)S8(ARG(0) + 80);
    *B(ARG(0) + 78) = 0;
    *B(ARG(0) + 139) = (uint8_t)c->r[5];
    if (c->r[5] != 0) { c->r[5] = (uint32_t)S8(ARG(0) + 78) | 1; *B(ARG(0) + 78) = (uint8_t)c->r[5]; }
    static const uint8_t src[3] = { 136, 137, 138 };
    for (int i = 0; i < 3; i++) {
        c->r[5] = (uint32_t)S8(ARG(0) + src[i]);
        *B(ARG(0) + 140 + i) = (uint8_t)c->r[5];
        if (c->r[5] != 0) { c->r[5] = (uint32_t)S8(ARG(0) + 78) | (2u << i); *B(ARG(0) + 78) = (uint8_t)c->r[5]; }
    }
}

/* (obj): +5 one up; once it reaches 5, the byte at 0x08E7596D = 1, 0x089E0324 (0x12 when its +11 is set,
 * else 1) and its step (+4) = 2 (0x20 frame). */
SFA_FUNC(089CE654, count_5_then_e0324) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 5);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] += 1;
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] & 0xFF;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    ARG(0) = (int32_t)c->r[6] < 5;
    *W(c->r[29] + 20) = c->r[31];
    int early = ARG(0) != 0;
    c->r[5] = 0x08E70000u;
    if (!early) {
        ARG(0) = 1;
        c->r[5] += 0x5910;
        *B(c->r[5] + 93) = 1;
        ARG(0) = *B(c->r[16] + 11);
        if (ARG(0) != 0) { ARG(0) = 0x12; c->r[31] = 0x089CE6B0u; f_089E0324(c); }
        else { ARG(0) = 1; c->r[31] = 0x089CE6A0u; f_089E0324(c); }
        ARG(0) = 2;
        *B(c->r[16] + 4) = 2;
    }
    frame_s0_out(c);
}

/* (obj, rec): 0x08821AA8 while the rec's +2 is below its +136; then +5 one up, +78 = 1, its speeds set
 * (+96 -0x80000, +104 0x800, +108 and +100 0), x (+18) 0x1D0 and 0x089D8C40 (obj, 6) (0x20 frame). */
SFA_FUNC(089D1CA4, wait_136_slide_in_8c40_6) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] = (uint32_t)S8(ARG(0) + 136);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    if (c->r[5] != 0) { c->r[31] = 0x089D1D10u; f_08821AA8(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = 1;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    *B(ARG(0) + 78) = 1;
    c->r[5] = 0xFFF80000u;
    c->r[6] = 0x800;
    *W(ARG(0) + 96) = 0xFFF80000u;
    *W(ARG(0) + 104) = 0x800;
    *W(ARG(0) + 108) = 0;
    c->r[5] = 0x1D0;
    *W(ARG(0) + 100) = 0;
    *H(ARG(0) + 18) = 0x1D0;
    c->r[5] = 6; c->r[31] = 0x089D1CFCu; f_089D8C40(c);
    frame_out(c);
}

/* (obj): its count at +82 one down; once below zero, +5 = 2, +82 from its +138 and 0x089D8C40 (obj, its
 * +136); then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D6514, count_82_8c40_136_aa8) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] -= 1;
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 138);
        c->r[5] = 2;
        c->r[6] = (uint32_t)S8(c->r[16] + 136);
        *B(c->r[16] + 5) = 2;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        c->r[5] = c->r[6] & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x089D6570u; f_089D8C40(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089D6578u; f_08821AA8(c);
    frame_s0_out(c);
}

void f_08836E60(Cpu *c);

/* (obj): its child (+88) 0x08821044 and 0x08821AA8; once the child's y (+22) is above this object's
 * floor (+132), +5 one up, +135 cleared, the child set on the floor and 0x089D8C40 (child, 6 + +80)
 * (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089D87D4, child_1044_to_floor_8c40) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[17]; c->r[31] = 0x089D87F4u; f_08821044(c);
    ARG(0) = c->r[17]; c->r[31] = 0x089D87FCu; f_08821AA8(c);
    c->r[5] = (uint32_t)S16(c->r[17] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 5);
        *B(c->r[16] + 135) = 0;
        c->r[5] += 1;
        *B(c->r[16] + 5) = (uint8_t)c->r[5];
        *H(c->r[17] + 22) = (uint16_t)ARG(0);
        c->r[5] = (uint32_t)S8(c->r[16] + 80);
        ARG(0) = c->r[17];
        c->r[5] = (c->r[5] + 6) & 0xFFFF; c->r[31] = 0x089D8838u; f_089D8C40(c);
    }
    tail_s0_s1(c);
}

/* (obj): its step (+4) = 2 once the round clock (the half-word at 0x09358BE2) reaches its +119 or bit 7
 * of its +75 is set; until then 0x088219B0 and 0x088215C4 (0x20 frame). */
SFA_FUNC(089D96F8, until_clock_119_show) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 119);
    c->r[6] = 0x09358BE0u;
    c->r[6] = (uint32_t)S16(c->r[6] + 2);
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        int stop = (int32_t)ARG(0) < 0;
        ARG(0) = 2;
        if (!stop) {
            ARG(0) = c->r[16]; c->r[31] = 0x089D9740u; f_088219B0(c);
            ARG(0) = c->r[16]; c->r[31] = 0x089D9748u; f_088215C4(c);
            frame_s0_out(c);
            return;
        }
    } else ARG(0) = 2;
    *B(c->r[16] + 4) = 2;
    frame_s0_out(c);
}

/* (rec, x): +4..+22 cleared (all but +12), x's +15 and +81 cleared, +72 and +69 cleared, +43 = 1, and
 * +41, +57 from its +53 when that is 2 or 1. */
SFA_FUNC(0882C7A8, reset_rec_by_53) {
    static const uint8_t offs[9] = { 22, 20, 18, 16, 14, 10, 8, 6, 4 };
    for (int k = 0; k < 9; k++) *H(ARG(0) + offs[k]) = 0;
    *B(c->r[5] + 15) = 0;
    *B(c->r[5] + 81) = 0;
    *B(ARG(0) + 72) = 0;
    *B(ARG(0) + 69) = 0;
    c->r[7] = 1;
    c->r[6] = (uint32_t)S8(ARG(0) + 53);
    c->r[5] = 2;
    *B(ARG(0) + 43) = 1;
    if (c->r[6] == 2) {
        *B(ARG(0) + 53) = 2;
        *B(ARG(0) + 41) = 2;
        *B(ARG(0) + 57) = 2;
        return;
    }
    if (c->r[6] != 1) return;
    *B(ARG(0) + 53) = 1;
    *B(ARG(0) + 41) = 1;
    *B(ARG(0) + 57) = 1;
}

/* (fighter): 0x08836E60 (1) unless the byte at 0x08E75949 is 3, when its +373 is set, its +126 is at
 * least 2 and its owner's (+92) steps are 1, 0, 6 or 5 (0x20 frame). */
SFA_FUNC(08837170, by_owner_steps_6e60) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(0x08E75910u + 57);
    c->r[5] = 3;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == 3) { frame_out(c); return; }
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    if (c->r[5] == 0) { frame_out(c); return; }
    c->r[5] = (uint32_t)S8(ARG(0) + 126);
    c->r[5] = (int32_t)c->r[5] < 2;
    if (c->r[5] != 0) { frame_out(c); return; }
    ARG(0) = *W(ARG(0) + 92);
    c->r[5] = 1;
    c->r[6] = *B(ARG(0) + 4);
    if (c->r[6] != 1) { frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 5);
    if (c->r[5] != 0) { frame_out(c); return; }
    ARG(0) = *B(ARG(0) + 6);
    c->r[5] = 6;
    int six = ARG(0) == 6;
    c->r[5] = 5;
    if (!six && ARG(0) != 5) { frame_out(c); return; }
    ARG(0) = 1; c->r[31] = 0x088371ECu; f_08836E60(c);
    frame_out(c);
}

/* (obj): step (+4) one up and its picture set: shown (+1), +38, +15, +14, +11, +9 cleared, at (0x10,
 * 0x38), +24 = 7, +148 = 3, +86 = 0x1D, +84 = 0xE7, +12 = 1, +13 = 14, +72 = 1. */
SFA_FUNC(0883F878, set_picture_e7_at_10_38) {
    c->r[5] = *B(ARG(0) + 4);
    c->r[6] = 1;
    c->r[5] += 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    *B(ARG(0) + 1) = 1;
    *H(ARG(0) + 38) = 0;
    *B(ARG(0) + 15) = 0;
    *B(ARG(0) + 14) = 0;
    c->r[5] = 0x10;
    *B(ARG(0) + 11) = 0;
    c->r[6] = 0x38;
    *H(ARG(0) + 18) = 0x10;
    c->r[5] = 7;
    *H(ARG(0) + 22) = 0x38;
    *H(ARG(0) + 24) = 7;
    c->r[5] = 3;
    *B(ARG(0) + 9) = 0;
    c->r[6] = 0x1D;
    *W(ARG(0) + 148) = 3;
    c->r[5] = 0xE7;
    *H(ARG(0) + 86) = 0x1D;
    c->r[6] = 1;
    *H(ARG(0) + 84) = 0xE7;
    c->r[5] = 0xE;
    *B(ARG(0) + 12) = 1;
    *B(ARG(0) + 13) = 0xE;
    *B(ARG(0) + 72) = 1;
}

/* (obj): 0x08821424 when the half-word at 0x0951CE2A is 2 and the record's 3 * +26 + +27 is below six
 * times ((+28 - 1) / 6), for +28 at least 7 (0x20 frame). */
SFA_FUNC(08841C6C, show_by_ce28_score) {
    c->r[29] -= 0x20;
    c->r[5] = 0x0951CE28u;
    c->r[7] = *H(c->r[5] + 2);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[7] == 2) {
        c->r[6] = (uint32_t)S8(c->r[5] + 26);
        c->r[7] = (uint32_t)S8(c->r[5] + 27);
        c->r[8] = c->r[6] + c->r[6];
        c->r[6] += c->r[8];
        c->r[5] = (uint32_t)S8(c->r[5] + 28);
        c->r[6] += c->r[7];
        c->r[7] = (int32_t)c->r[5] < 7;
        c->r[5] -= 1;
        if (c->r[7] == 0) {
            c->r[7] = 6;
            DIV(c, c->r[5], c->r[7]);
            c->r[5] = c->lo;
            c->r[7] = c->r[5] + c->r[5];
            c->r[5] += c->r[7];
            c->r[5] += c->r[5];
            c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
            if (c->r[5] != 0) { c->r[31] = 0x08841CDCu; f_08821424(c); }
        }
    }
    frame_out(c);
}

void f_08861724(Cpu *c);

/* (obj): the handler a table holds for its step (+4), called; then 0x08821424 while its player's
 * record (+78, 0x354 bytes each from 0x09524AF0) is in use (s0, s1 kept, 0x20 frame). Two copies. */
static void step_4_show_by_player_at(Cpu *c, uint32_t table, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    c->r[5] = 0x354;
    { int64_t m = (int64_t)(int32_t)ARG(0) * (int32_t)c->r[5]; c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
    ARG(0) = *B(c->r[16] + 4);
    c->r[5] = table;
    ARG(0) = (ARG(0) << 2) + c->r[5];
    c->r[5] = *W(ARG(0));
    ARG(0) = 0x09524AF0u;
    c->r[6] = c->lo;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = c->r[6] + ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b1; rt_call_indirect(c, c->r[5]);
    ARG(0) = (uint32_t)S8(c->r[17]);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = b2; f_08821424(c); }
    tail_s0_s1(c);
}
SFA_FUNC(08844CA0, step_4_show_by_player) { step_4_show_by_player_at(c, 0x08A13000u, 0x08844CF0u, 0x08844D04u); }
SFA_FUNC(08846740, step_4_show_by_player_b) { step_4_show_by_player_at(c, 0x08A132A8u, 0x08846790u, 0x088467A4u); }

/* (fighter): 0x08861848 unless the half-word at 0x08E75916 is 6; then +7 one up and, when its +599 is
 * set, the half-word at 0x08E75924 = 30 and 0x08861724 (fighter, 0x19); else step 2, facing (+11)
 * from +697 and 0x0886163C (fighter, 0) (0x20 frame). Two copies. */
static void by_mode_6_1724_or_163c_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = 0x08E75910u;
    c->r[7] = *H(c->r[5] + 6);
    c->r[6] = 6;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[7] != 6) { c->r[31] = b[0]; f_08861848(c); frame_out(c); return; }
    c->r[6] = *B(ARG(0) + 7);
    c->r[7] = (uint32_t)S8(ARG(0) + 599);
    c->r[6] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[6];
    if (c->r[7] != 0) {
        c->r[6] = 0x1E;
        *H(c->r[5] + 20) = 0x1E;
        c->r[5] = 0x19; c->r[31] = b[1]; f_08861724(c);
        frame_out(c);
        return;
    }
    c->r[5] = 2;
    c->r[6] = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 7) = 2;
    *B(ARG(0) + 11) = (uint8_t)c->r[6];
    c->r[5] = 0; c->r[31] = b[2]; f_0886163C(c);
    frame_out(c);
}
SFA_FUNC(0885F148, by_mode_6_1724_or_163c) {
    static const uint32_t b[3] = { 0x0885F170u, 0x0885F19Cu, 0x0885F1C0u };
    by_mode_6_1724_or_163c_at(c, b);
}
SFA_FUNC(0885F4E0, by_mode_6_1724_or_163c_b) {
    static const uint32_t b[3] = { 0x0885F508u, 0x0885F534u, 0x0885F558u };
    by_mode_6_1724_or_163c_at(c, b);
}

/* (x, rec): v0 = the rank of the rec's count at +2 (1 below 121, then 2..9 below 241, 481, 961, 1441,
 * 1921, 2401, 2881, 3361, else 10); the rec's +0, +2 and +7 cleared. */
SFA_FUNC(08869734, rank_of_count_2) {
    ARG(0) = c->r[5] + 2;
    ARG(0) = (uint32_t)S16(ARG(0));
    c->r[6] = (int32_t)ARG(0) < 121;
    int done = c->r[6] != 0;
    c->r[2] = 1;
    if (!done) {
        static const uint16_t th[7] = { 241, 481, 961, 1441, 1921, 2401, 2881 };
        int k;
        for (k = 0; k < 7; k++) {
            c->r[7] = (int32_t)ARG(0) < (int32_t)th[k];
            c->r[6] = (uint32_t)(k + 2);
            if (c->r[7] != 0) break;
        }
        if (k == 7) {
            c->r[6] = 0xA;
            ARG(0) = (int32_t)ARG(0) < 3361;
            if (ARG(0) != 0) c->r[6] = 9;
        }
        c->r[2] = c->r[6];
    }
    *B(c->r[5]) = 0;
    *B(c->r[5] + 2) = 0;
    *B(c->r[5] + 7) = 0;
}

/* (fighter, other, rec): v0 = 1 when its +8 is clear, the two face different ways (+11), the rec's +19
 * is not 2 and its +696 is clear; then the byte at 0x0935843D = 1 and the other's handler (+416's
 * +140 first word) called on it; else v0 = 0 (0x20 frame). */
SFA_FUNC(08870D74, check_then_other_handler) {
    c->r[29] -= 0x20;
    c->r[7] = *B(ARG(0) + 8);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[7] == 0) {
        c->r[7] = *B(ARG(0) + 11);
        c->r[8] = *B(c->r[5] + 11);
        if (c->r[7] != c->r[8]) {
            c->r[6] = *B(c->r[6] + 19);
            c->r[7] = 2;
            if (c->r[6] != 2) {
                ARG(0) = (uint32_t)S8(ARG(0) + 696);
                int set = ARG(0) != 0;
                c->r[6] = 0x09360000u;
                if (!set) {
                    ARG(0) = 1;
                    c->r[6] -= 0x7BF0;
                    *B(c->r[6] + 45) = 1;
                    c->r[6] = *W(c->r[5] + 416);
                    ARG(0) = c->r[5];
                    c->r[5] = *W(c->r[6] + 140);
                    c->r[5] = *W(c->r[5]);
                    c->r[31] = 0x08870DD8u; rt_call_indirect(c, c->r[5]);
                    c->r[2] = 1;
                    frame_out(c);
                    return;
                }
            }
        }
    }
    c->r[2] = 0;
    frame_out(c);
}
