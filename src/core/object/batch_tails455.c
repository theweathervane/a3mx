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


void f_08876BE4(Cpu *c); void f_0887A10C(Cpu *c); void f_08879C8C(Cpu *c); void f_0887CA88(Cpu *c);
void f_0887CAF4(Cpu *c); void f_0882B9BC(Cpu *c);

/* (fighter, other, rec): v0 = 1 when its +8 is clear, the two face different ways (+11), the rec's +19
 * is not 2 and its +696 is set; then the byte at 0x0935843D = 1 and the other's handler (+416's +140
 * first word) called on it; else v0 = 0 (0x20 frame). */
SFA_FUNC(08870DF8, check_696_then_other_handler) {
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
                int clear = ARG(0) == 0;
                c->r[6] = 0x09360000u;
                if (!clear) {
                    ARG(0) = 1;
                    c->r[6] -= 0x7BF0;
                    *B(c->r[6] + 45) = 1;
                    c->r[6] = *W(c->r[5] + 416);
                    ARG(0) = c->r[5];
                    c->r[5] = *W(c->r[6] + 140);
                    c->r[5] = *W(c->r[5]);
                    c->r[31] = 0x08870E5Cu; rt_call_indirect(c, c->r[5]);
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

/* (fighter, list): when 0x08876BE4 (fighter, list) says so, +482 = 6, +483 = 1, steps 1, 0, 6, 4 and v0
 * the list; else 0x0887A10C (fighter, list) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08877E8C, by_6be4_steps_or_a10c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = c->r[5]; c->r[31] = 0x08877EA8u; f_08876BE4(c);
    int yes = c->r[2] != 0;
    ARG(0) = 6;
    if (!yes) {
        ARG(0) = c->r[17]; c->r[5] = c->r[16]; c->r[31] = 0x08877EBCu; f_0887A10C(c);
        tail_s0_s1(c);
        return;
    }
    c->r[5] = 1;
    *B(c->r[17] + 482) = 6;
    *B(c->r[17] + 483) = 1;
    *B(c->r[17] + 4) = 1;
    *B(c->r[17] + 5) = 0;
    c->r[5] = 4;
    *B(c->r[17] + 6) = 6;
    *B(c->r[17] + 7) = 4;
    c->r[2] = c->r[16];
    tail_s0_s1(c);
}

/* (fighter, x): 0x0887A10C (fighter, x) when its owner (+92) is in the air (+73 is 1) with +78 = -1;
 * else 0x08879C8C (fighter, x) (0x20 frame). */
SFA_FUNC(08879040, by_owner_78_a10c_or_9c8c) {
    c->r[29] -= 0x20;
    c->r[6] = *W(ARG(0) + 92);
    c->r[7] = c->r[5];
    c->r[8] = (uint32_t)S8(c->r[6] + 73);
    c->r[5] = ARG(0);
    c->r[9] = 1;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[7];
    uint32_t back = 0x088790A0u;
    if (c->r[8] == 1) {
        c->r[6] = (uint32_t)S8(c->r[6] + 78);
        c->r[7] = 0xFFFFFFFFu;
        int other = c->r[6] != 0xFFFFFFFFu;
        c->r[6] = ARG(0);
        if (!other) {
            ARG(0) = c->r[5]; c->r[5] = c->r[6]; c->r[31] = 0x08879084u; f_0887A10C(c);
            frame_out(c);
            return;
        }
        back = 0x088790B8u;
    }
    c->r[6] = ARG(0);
    ARG(0) = c->r[5]; c->r[5] = c->r[6]; c->r[31] = back; f_08879C8C(c);
    frame_out(c);
}

/* (obj, fighter): 0x0887CA88 and 0x0887CAF4 (obj, its answer); then +296 the 12-byte entry for its
 * +28's +8 in the fighter's (+416) +16 table, and +256 and +204 the word of +200's table for that
 * entry's first byte (s0, s1 kept, 0x20 frame). */
SFA_FUNC(088857FC, ca88_caf4_set_296_256) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = c->r[5]; c->r[31] = 0x08885818u; f_0887CA88(c);
    ARG(0) = c->r[16]; c->r[5] = c->r[2]; c->r[31] = 0x08885824u; f_0887CAF4(c);
    ARG(0) = *W(c->r[16] + 28);
    c->r[5] = *W(c->r[17] + 416);
    ARG(0) = *H(ARG(0) + 8);
    c->r[6] = ARG(0) + ARG(0);
    c->r[5] = *W(c->r[5] + 16);
    ARG(0) += c->r[6];
    ARG(0) <<= 2;
    ARG(0) = c->r[5] + ARG(0);
    *W(c->r[16] + 296) = ARG(0);
    ARG(0) = *B(ARG(0));
    c->r[5] = *W(c->r[16] + 200);
    ARG(0) = c->r[5] + (ARG(0) << 2);
    *W(c->r[16] + 256) = ARG(0);
    *W(c->r[16] + 204) = ARG(0);
    tail_s0_s1(c);
}

/* (rec): its count at +18 one down; unless that reaches zero, it is set back to 2, +5 one up and the
 * three 16-byte entries from +0x40 flip (+10 inverted, +11 doubled). */
SFA_FUNC(0888695C, count_18_flip_entries) {
    c->r[5] = ARG(0) + 0x12;
    c->r[7] = (uint32_t)S8(c->r[5]) - 1;
    c->r[8] = c->r[7] << 24;
    *B(c->r[5]) = (uint8_t)c->r[7];
    c->r[7] = (uint32_t)((int32_t)c->r[8] >> 24);
    int done = c->r[7] == 0;
    c->r[6] = 2;
    if (done) return;
    c->r[7] = *B(ARG(0) + 5) + 1u;
    c->r[8] = 2;
    *B(ARG(0) + 5) = (uint8_t)c->r[7];
    *B(c->r[5]) = 2;
    ARG(0) += 0x40;
    do {
        c->r[5] = *B(ARG(0) + 11);
        c->r[7] = (uint32_t)S8(ARG(0) + 10);
        c->r[5] += c->r[5];
        *B(ARG(0) + 11) = (uint8_t)c->r[5];
        c->r[5] = ~c->r[7];
        *B(ARG(0) + 10) = (uint8_t)c->r[5];
        c->r[5] = c->r[6] - 1;
        c->r[7] = c->r[6];
        c->r[6] = c->r[5] << 16;
        ARG(0) += 0x10;
        c->r[6] = (uint32_t)((int32_t)c->r[6] >> 16);
    } while (c->r[7] != 0);
}

/* (rec): when 0x0882B9BC says so, or its count at +18 runs out (below zero), its step (+4) = 3, the
 * byte at 0x08E75937 = -1 and the one at 0x092E1237 = 1 (s0 kept, 0x10 frame). */
SFA_FUNC(08886B74, b9bc_or_count_18_step_3) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08886B88u; f_0882B9BC(c);
    int yes = c->r[2] != 0;
    ARG(0) = 3;
    if (!yes) {
        ARG(0) = c->r[16] + 0x12;
        c->r[5] = (uint32_t)S8(ARG(0)) - 1;
        c->r[6] = c->r[5] << 24;
        *B(ARG(0)) = (uint8_t)c->r[5];
        ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
        yes = (int32_t)ARG(0) < 0;
        if (yes) ARG(0) = 3;
    }
    if (yes) {
        *B(c->r[16] + 4) = 3;
        c->r[5] = 0x08E75910u;
        ARG(0) = 0xFFFFFFFFu;
        *B(c->r[5] + 39) = 0xFF;
        ARG(0) = 0x092E1228u;
        c->r[6] = 1;
        *B(ARG(0) + 15) = 1;
    }
    c->r[16] = *W(c->r[29]);
    c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

void f_0881304C(Cpu *c); void f_0880AEA8(Cpu *c); void f_088B0A50(Cpu *c); void f_088B0AA8(Cpu *c);
void f_088B54FC(Cpu *c); void f_088B53F4(Cpu *c); void f_088B544C(Cpu *c); void f_0882235C(Cpu *c);
void f_08822EAC(Cpu *c); void f_0880ABD4(Cpu *c); void f_088D3724(Cpu *c);

/* (obj): its count at +112 one down; once below zero, +108 the half-word for its +141 at 0x08A25B80,
 * +141 one up and +112 the byte for the old +141 at 0x08A25B88; when that is below zero too, +129 one
 * up, +141 cleared and +112 = 3. */
SFA_FUNC(0888829C, count_112_next_by_5b80) {
    c->r[5] = *W(ARG(0) + 112) - 1;
    *W(ARG(0) + 112) = c->r[5];
    if ((int32_t)c->r[5] >= 0) return;
    c->r[5] = *B(ARG(0) + 141);
    c->r[6] = 0x08A25B80u;
    c->r[5] = c->r[5] + c->r[5] + c->r[6];
    c->r[6] = ARG(0) + 1;
    c->r[5] = (uint32_t)S16(c->r[5]);
    c->r[7] = *B(c->r[6] + 140);
    *W(ARG(0) + 108) = c->r[5];
    c->r[5] = c->r[7] + 1;
    *B(c->r[6] + 140) = (uint8_t)c->r[5];
    c->r[5] = 0x08A25B88u;
    c->r[5] = c->r[7] + c->r[5];
    c->r[5] = (uint32_t)S8(c->r[5]);
    *W(ARG(0) + 112) = c->r[5];
    if ((int32_t)c->r[5] >= 0) return;
    c->r[5] = *B(ARG(0) + 129) + 1u;
    c->r[6] = 3;
    *B(ARG(0) + 129) = (uint8_t)c->r[5];
    *B(ARG(0) + 141) = 0;
    *W(ARG(0) + 112) = 3;
}

/* The end of a routine with s0, s1 kept in a 0x30 frame: 0x0881304C (0x092E4338, 0x092E47D0,
 * 0x092E4C68), 0x0880AEA8 (1, the word at 0x08A057B8, 0, 0x38, 6), the half-word at 0x08E75C50 from
 * the one at 0x092E89F8, then s0's +18 = 60 and +157 = -1. */
SFA_FUNC(08896724, tail_304c_b_aea8_set_5c50) {
    ARG(0) = 0x092E4338u;
    c->r[5] = 0x092E47D0u;
    c->r[6] = 0x092E4C68u; c->r[31] = 0x08896740u; f_0881304C(c);
    ARG(0) = 0x08A0577Cu;
    c->r[5] = *W(ARG(0) + 60);
    ARG(0) = 1;
    c->r[6] = 0;
    c->r[7] = 0x38;
    c->r[8] = 6; c->r[31] = 0x08896784u; f_0880AEA8(c);
    ARG(0) = *H(0x092E89F8u);
    c->r[5] = 0x08E70000u;
    *H(0x08E75C50u) = (uint16_t)ARG(0);
    ARG(0) = 0x3C;
    c->r[5] = 0xFFFFFFFFu;
    *H(c->r[16] + 18) = 0x3C;
    *B(c->r[16] + 157) = 0xFF;
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* (obj): step (+4) one up and its picture set (+148, +164 cleared, +86 = 12, +9 = 3, +38 and +11..+15
 * cleared, +24 = 5), then 0x088B0A50 and 0x088B0AA8 (0x20 frame). */
SFA_FUNC(088B04DC, set_picture_c_0a50_0aa8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4) + 1u;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = 0xC;
    *W(c->r[16] + 148) = 0;
    *H(c->r[16] + 86) = 0xC;
    ARG(0) = 3;
    *W(c->r[16] + 164) = 0;
    c->r[5] = 0;
    *B(c->r[16] + 9) = 3;
    *H(c->r[16] + 38) = 0;
    for (int k = 15; k >= 12; k--) *B(c->r[16] + k) = 0;
    ARG(0) = 5;
    *B(c->r[16] + 11) = 0;
    *H(c->r[16] + 24) = 5;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x088B053Cu; f_088B0A50(c);
    ARG(0) = c->r[16]; c->r[31] = 0x088B0544u; f_088B0AA8(c);
    frame_s0_out(c);
}

/* (obj): 0x088B54FC, step (+4) one up and its picture set (+148 cleared, +86 = 10, +9 from its +78,
 * +38 and +11..+14 cleared, +24 = 7), then 0x088B53F4 and 0x088B544C (s0, s1 kept, 0x20 frame). */
SFA_FUNC(088B3F5C, f54fc_set_picture_53f4_544c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 0; c->r[31] = 0x088B3F78u; f_088B54FC(c);
    ARG(0) = *B(c->r[16] + 4) + 1u;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *W(c->r[16] + 148) = 0;
    c->r[5] = 0xA;
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    *H(c->r[16] + 86) = 0xA;
    *B(c->r[16] + 9) = (uint8_t)ARG(0);
    *H(c->r[16] + 38) = 0;
    for (int k = 14; k >= 12; k--) *B(c->r[16] + k) = 0;
    ARG(0) = 7;
    *B(c->r[16] + 11) = 0;
    *H(c->r[16] + 24) = 7;
    ARG(0) = c->r[16]; c->r[31] = 0x088B3FBCu; f_088B53F4(c);
    ARG(0) = c->r[16]; c->r[31] = 0x088B3FC4u; f_088B544C(c);
    tail_s0_s1(c);
}

/* (rec): its count at +18 one down; once below zero, 0x0882235C (with the count), +6 one up, +18 =
 * 0xB4, the byte at 0x092E891B = 4, a new object 0x08822EAC (0x92, 0) and 0x0880ABD4 (0x20 frame). */
SFA_FUNC(088D1B30, count_18_spawn_92) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] -= 1;
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(0) < 0) {
        c->r[31] = 0x088D1B64u; f_0882235C(c);
        ARG(0) = *H(c->r[16] + 6) + 1u;
        c->r[5] = 0xB4;
        *H(c->r[16] + 6) = (uint16_t)ARG(0);
        *H(c->r[16] + 18) = 0xB4;
        c->r[5] = 0x092E88A0u;
        ARG(0) = 4;
        *B(c->r[5] + 123) = 4;
        ARG(0) = 0x92;
        c->r[5] = 0; c->r[31] = 0x088D1B94u; f_08822EAC(c);
        c->r[31] = 0x088D1B9Cu; f_0880ABD4(c);
    }
    frame_s0_out(c);
}

/* (fighter): 0x088D3724 (fighter, the midpoint of +714/+716, of +718/+720, 13, 0xFF, 1) (0x30 frame). */
SFA_FUNC(088D3850, d3724_at_midpoint) {
    c->r[29] -= 0x30;
    c->r[5] = (uint32_t)S16(ARG(0) + 714);
    c->r[6] = (uint32_t)S16(ARG(0) + 716);
    c->r[5] -= c->r[6];
    c->r[8] = (uint32_t)((int32_t)c->r[5] >> 1);
    c->r[7] = (uint32_t)S16(ARG(0) + 718);
    c->r[8] >>= 31;
    c->r[9] = (uint32_t)S16(ARG(0) + 720);
    c->r[5] += c->r[8];
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> 1);
    c->r[7] -= c->r[9];
    c->r[5] += c->r[6];
    c->r[6] = (uint32_t)((int32_t)c->r[7] >> 1);
    c->r[6] >>= 31;
    c->r[6] = c->r[7] + c->r[6];
    c->r[6] = (uint32_t)((int32_t)c->r[6] >> 1);
    c->r[6] += c->r[9];
    c->r[5] = (uint32_t)(int32_t)(int16_t)c->r[5];
    c->r[6] = (uint32_t)(int32_t)(int16_t)c->r[6];
    c->r[7] = 0xD;
    c->r[8] = 0xFF;
    *W(c->r[29] + 32) = c->r[31];
    c->r[9] = 1; c->r[31] = 0x088D38B8u; f_088D3724(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

void f_0880A6CC(Cpu *c); void f_088EB790(Cpu *c); void f_0882E138(Cpu *c); void f_0887DD30(Cpu *c);
void f_0886E3CC(Cpu *c); void f_08863A50(Cpu *c); void f_0886CA2C(Cpu *c);

/* (obj): +6 and +10 the two half-words for the player record's (0x09525DA0) +43 at 0x08A3F424; +93 =
 * 1 when the half-word at 0x08E75916 is set and the one at 0x08E75918 clear, else cleared. */
SFA_FUNC(088EA718, place_by_player_43) {
    c->r[5] = 0x09525DA0u;
    c->r[6] = (uint32_t)S8(c->r[5] + 43);
    c->r[7] = 0x08A3F424u;
    c->r[6] <<= 1;
    c->r[6] += c->r[6];
    c->r[6] += c->r[7];
    c->r[6] = *H(c->r[6]);
    *H(ARG(0) + 6) = (uint16_t)c->r[6];
    c->r[5] = (uint32_t)S8(c->r[5] + 43);
    c->r[6] = 0x08E70000u;
    c->r[5] <<= 1;
    c->r[5] += c->r[5];
    c->r[5] += c->r[7];
    c->r[5] = *H(c->r[5] + 2);
    *H(ARG(0) + 10) = (uint16_t)c->r[5];
    c->r[5] = c->r[6] + 0x5910;
    c->r[6] = *H(c->r[5] + 6);
    if (c->r[6] == 0) { *B(ARG(0) + 93) = 0; return; }
    c->r[5] = *H(c->r[5] + 8);
    int set = c->r[5] != 0;
    c->r[5] = 1;
    *B(ARG(0) + 93) = set ? 0 : 1;
}

/* The end of a routine with s0 kept in a 0x30 frame (a0 a record, a1 a count): for counts 0 and 1,
 * 0x0880A6CC (the word at 0x08A3F698 + w, 2, x, 0x70, 11 when the record's +46 is 1, else 10); then
 * unless 0x088EB790 (n) says so, s0's +129 = 1 and +93 cleared. Two copies. */
static void tail_a6cc_by_46_at(Cpu *c, uint32_t w, uint32_t x, uint32_t n, const uint32_t *b) {
    c->r[5] = (int32_t)c->r[5] < 2;
    if (c->r[5] != 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 46);
        ARG(0) = 0x08A3F698u;
        c->r[6] = 1;
        int one = c->r[5] == 1;
        ARG(0) = *W(ARG(0) + w);
        c->r[5] = 2;
        c->r[6] = x;
        c->r[7] = 0x70;
        if (one) { c->r[8] = 0xB; c->r[31] = b[0]; f_0880A6CC(c); }
        else { c->r[8] = 0xA; c->r[31] = b[1]; f_0880A6CC(c); }
    }
    ARG(0) = n; c->r[31] = b[2]; f_088EB790(c);
    int yes = c->r[2] != 0;
    ARG(0) = 1;
    if (!yes) {
        *B(c->r[16] + 129) = 1;
        *B(c->r[16] + 93) = 0;
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}
SFA_FUNC(088EBAA8, tail_a6cc_by_46_98) {
    static const uint32_t b[3] = { 0x088EBB30u, 0x088EBB4Cu, 0x088EBB54u };
    tail_a6cc_by_46_at(c, 16, 0x98, 4, b);
}
SFA_FUNC(088EBBB8, tail_a6cc_by_46_68) {
    static const uint32_t b[3] = { 0x088EBC40u, 0x088EBC5Cu, 0x088EBC64u };
    tail_a6cc_by_46_at(c, 24, 0x68, 5, b);
}

/* (fighter, obj): its count at +82 one down; once below zero, step 3, 0x0882E138, the obj shown (+1),
 * +10 = 0xFF, +82 = 0x3E and +825 cleared (s0, s1 kept, 0x20 frame). */
SFA_FUNC(088F6328, count_82_step_3_e138_show) {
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
        ARG(0) = c->r[17]; c->r[31] = 0x088F6368u; f_0882E138(c);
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
 * its +82 is set, else 0x6A) and 0x0886E3CC (its owner (+92), 9, 4) (0x20 frame). */
SFA_FUNC(088F6958, count_825_dd30_e3cc) {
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
        ARG(0) = c->r[16]; c->r[31] = 0x088F69B0u; f_0887DD30(c);
        ARG(0) = *W(c->r[16] + 92); c->r[5] = 9; c->r[6] = 4; c->r[31] = 0x088F69C0u; f_0886E3CC(c);
    }
    frame_s0_out(c);
}

/* (fighter): step 3, +235 = 1, 0x08863A50, 0x0886CA2C (fighter, +194) and 0x08861674 (fighter, +194 +
 * 0x1B when its +78 is set or 0x15, 3 less unless its +193 is set) (0x20 frame). */
SFA_FUNC(088FD190, step_3_3a50_ca2c_1674) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 3;
    c->r[5] = 1;
    *B(c->r[16] + 7) = 3;
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x088FD1B8u; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x088FD1C4u; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = 0x15;
    if (c->r[5] != 0) ARG(0) = 0x1B;
    c->r[6] = (uint32_t)S8(c->r[16] + 193);
    c->r[5] = ARG(0);
    if (c->r[6] == 0) c->r[5] = (ARG(0) - 3) & 0xFFFF;
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + c->r[6]) & 0xFFFF; c->r[31] = 0x088FD1FCu; f_08861674(c);
    frame_s0_out(c);
}

void f_08881F94(Cpu *c); void f_0886DB2C(Cpu *c); void f_0886A530(Cpu *c); void f_0886E294(Cpu *c);
void f_08908BD8(Cpu *c); void f_0886BB1C(Cpu *c);

/* (fighter): 0x0886A530 and 0x0886469C when bit 7 of its +75 is set; else 0x08881F94 (with +77
 * cleared) when its +77 is set, x (+16) by +96 and +96 by +104, 0x0886DB2C and 0x08861848 (0x20
 * frame). */
SFA_FUNC(088FF5D8, by_75_469c_or_1f94_slide) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x088FF644u; f_0886A530(c);
        ARG(0) = c->r[16]; c->r[31] = 0x088FF64Cu; f_0886469C(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x088FF608u; f_08881F94(c);
    }
    ARG(0) = *W(c->r[16] + 16);
    c->r[5] = *W(c->r[16] + 96);
    c->r[6] = *W(c->r[16] + 104);
    ARG(0) += c->r[5];
    *W(c->r[16] + 16) = ARG(0);
    ARG(0) = c->r[5] + c->r[6];
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x088FF62Cu; f_0886DB2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x088FF634u; f_08861848(c);
    frame_s0_out(c);
}

/* (obj): step (+4) one up, its owner's (+88) +656 = 0x29, +9 = 3, +139 from the owner's +337, its
 * picture from the owner's (+12 one less, +13 three more, +15, +38), +24 = 3, +14 = 2, +84 = 0x14C and
 * +148 = 3. */
SFA_FUNC(08900610, picture_from_owner_14c) {
    c->r[5] = *B(ARG(0) + 4);
    c->r[6] = *W(ARG(0) + 88);
    c->r[5] += 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    c->r[5] = 0x29;
    *B(c->r[6] + 656) = 0x29;
    c->r[5] = 3;
    *B(ARG(0) + 9) = 3;
    c->r[7] = (uint32_t)S8(c->r[6] + 337);
    *B(ARG(0) + 139) = (uint8_t)c->r[7];
    c->r[7] = (uint32_t)S8(c->r[6] + 12);
    c->r[8] = 2;
    c->r[7] -= 1;
    *B(ARG(0) + 12) = (uint8_t)c->r[7];
    c->r[7] = *B(c->r[6] + 13) + 3u;
    *B(ARG(0) + 13) = (uint8_t)c->r[7];
    *H(ARG(0) + 24) = 3;
    *B(ARG(0) + 14) = 2;
    c->r[5] = *B(c->r[6] + 15);
    c->r[7] = 0x14C;
    *B(ARG(0) + 15) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[6] + 38);
    c->r[6] = 3;
    *H(ARG(0) + 38) = (uint16_t)c->r[5];
    *H(ARG(0) + 84) = 0x14C;
    *W(ARG(0) + 148) = 3;
}

/* (fighter): its count at +82 one down; at zero, step 3, +237 cleared and +573 the byte of a table
 * for 0x0886E294's answer (when +81 is set) or for its +194 (0x20 frame). Two copies. */
static void count_82_573_by_table_at(Cpu *c, uint32_t table, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] -= 1;
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    int run = ARG(0) != 0;
    ARG(0) = 3;
    if (!run) {
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        *B(c->r[16] + 7) = 3;
        if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = back; f_0886E294(c); ARG(0) = c->r[2]; }
        else ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = table;
        ARG(0) += c->r[5];
        ARG(0) = (uint32_t)S8(ARG(0));
        *B(c->r[16] + 237) = 0;
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
    }
    frame_s0_out(c);
}

/* (fighter): steps 1, 0, 7, 5, +236 and +235 = 1, +194 = 2, facing (+11) from +697, +696 and +127
 * cleared, its owner's (+92) +127 = 0x1B, +573 = 0x1F, +777 = 1, then 0x088616EC (fighter, 1) (0x20
 * frame). */
SFA_FUNC(08906620, steps_1_0_7_5_owner_1b) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 92);
    c->r[6] = 1;
    *B(ARG(0) + 4) = 1;
    c->r[6] = 7;
    *B(ARG(0) + 5) = 0;
    c->r[7] = 5;
    *B(ARG(0) + 6) = 7;
    c->r[6] = 1;
    *B(ARG(0) + 7) = 5;
    *B(ARG(0) + 236) = 1;
    *B(ARG(0) + 235) = 1;
    c->r[7] = 2;
    c->r[8] = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 194) = 2;
    *B(ARG(0) + 11) = (uint8_t)c->r[8];
    *B(ARG(0) + 696) = 0;
    *B(ARG(0) + 127) = 0;
    c->r[7] = 0x1B;
    *B(c->r[5] + 127) = 0x1B;
    c->r[5] = 0x1F;
    *B(ARG(0) + 573) = 0x1F;
    *B(ARG(0) + 777) = 1;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = 1; c->r[31] = 0x08906688u; f_088616EC(c);
    frame_out(c);
}

/* (fighter): 0x08908BD8; once y (+22) is not past its floor (+132), it lands there (+20, +73 cleared)
 * and +7 one up; then 0x08861848 unless its +77 is 3, and 0x0886DDCC (0x20 frame). */
SFA_FUNC(08908160, bd8_land_unless_77_3_ddcc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08908174u; f_08908BD8(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) & 0xFFFF;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 7);
        c->r[6] = 0;
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *B(c->r[16] + 73) = 0;
        ARG(0) = 0;
        *H(c->r[16] + 20) = 0;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 3;
    if (ARG(0) != 3) { ARG(0) = c->r[16]; c->r[31] = 0x089081C4u; f_08861848(c); }
    ARG(0) = c->r[16]; c->r[31] = 0x089081CCu; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (fighter): 0x0886469C when bit 7 of its +75 is set; else, unless its +194 is 2 with its +80 set,
 * 0x0886BB1C (+7 cleared when it says so); then 0x08861848 (0x20 frame). */
SFA_FUNC(08914A6C, by_75_469c_or_bb1c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08914A94u; f_0886469C(c); frame_s0_out(c); return; }
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = 2;
    int skip = 0;
    if (c->r[5] == 2) {
        ARG(0) = (uint32_t)S8(c->r[16] + 80);
        skip = ARG(0) != 0;
    }
    if (skip) { ARG(0) = c->r[16]; c->r[31] = 0x08914AE4u; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = c->r[16]; c->r[31] = 0x08914AC4u; f_0886BB1C(c);
    if (c->r[2] != 0) *B(c->r[16] + 7) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x08914AD4u; f_08861848(c);
    frame_s0_out(c);
}

void f_089238A0(Cpu *c);

/* (fighter): its count at +82, when set, one down; at zero its side's bit (1 << +337) set in the byte
 * at 0x092E1233; then the handler the table at 0x08A64300 holds for its +78, called (0x20 frame). */
SFA_FUNC(0891841C, count_82_mark_side_by_78) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[31];
    int none = c->r[5] == 0;
    c->r[5] -= 1;
    if (!none) {
        c->r[6] = c->r[5] << 16;
        *H(ARG(0) + 82) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
        if (c->r[5] == 0) {
            c->r[5] = (uint32_t)S8(ARG(0) + 337);
            c->r[6] = 1;
            c->r[5] = c->r[6] << (c->r[5] & 31);
            c->r[6] = 0x092E1228u;
            c->r[7] = (uint32_t)S8(c->r[6] + 11);
            c->r[5] = c->r[7] | c->r[5];
            *B(c->r[6] + 11) = (uint8_t)c->r[5];
        }
    }
    c->r[5] = (uint32_t)S8(ARG(0) + 78);
    c->r[6] = 0x08A64300u;
    c->r[5] = (c->r[5] << 2) + c->r[6];
    c->r[5] = *W(c->r[5]);
    c->r[31] = 0x08918484u; rt_call_indirect(c, c->r[5]);
    frame_out(c);
}

/* (fighter): its count at the byte +82 one down; once below zero, +7 one up, all four speeds halved and
 * 0x08861848 (0x20 frame). */
SFA_FUNC(0891C38C, count_82b_halve_speeds) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x52;
    c->r[6] = (uint32_t)S8(c->r[5]) - 1;
    c->r[7] = c->r[6] << 24;
    *B(c->r[5]) = (uint8_t)c->r[6];
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 24);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(ARG(0) + 7);
        c->r[6] = *W(ARG(0) + 96);
        c->r[5] += 1;
        c->r[7] = *W(ARG(0) + 104);
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[6] >> 1);
        c->r[6] = *W(ARG(0) + 100);
        *W(ARG(0) + 96) = c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[7] >> 1);
        c->r[7] = *W(ARG(0) + 108);
        *W(ARG(0) + 104) = c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[6] >> 1);
        *W(ARG(0) + 100) = c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[7] >> 1);
        *W(ARG(0) + 108) = c->r[5]; c->r[31] = 0x0891C3F4u; f_08861848(c);
    }
    frame_out(c);
}

/* (fighter): 0x08861848; then its count at +83, when set, one down, and at zero its side's bit
 * (1 << +337) set in the byte at 0x092E1233 (0x20 frame). */
SFA_FUNC(0891FE88, f61848_count_83_mark_side) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0891FE9Cu; f_08861848(c);
    ARG(0) = c->r[16] + 0x52;
    c->r[5] = (uint32_t)S8(ARG(0) + 1);
    ARG(0) += 1;
    if (c->r[5] != 0) {
        c->r[5] = (uint32_t)S8(ARG(0)) - 1;
        c->r[6] = c->r[5] << 24;
        *B(ARG(0)) = (uint8_t)c->r[5];
        ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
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
    frame_s0_out(c);
}

/* (fighter): steps 1, 0, 7, 0, +236 = 9, +696 and +127 cleared, its owner's (+92) +127 = 0x1C, +573 =
 * 0x24, 0x089238A0, 0x088616EC (fighter, 0x19) and +777 = 1 (0x20 frame). */
SFA_FUNC(08920E3C, steps_1_0_7_0_38a0_16ec_19) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 4) = 1;
    ARG(0) = 7;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 7;
    ARG(0) = 9;
    *B(c->r[16] + 7) = 0;
    *B(c->r[16] + 236) = 9;
    *B(c->r[16] + 696) = 0;
    ARG(0) = *W(c->r[16] + 92);
    *B(c->r[16] + 127) = 0;
    c->r[5] = 0x1C;
    *B(ARG(0) + 127) = 0x1C;
    ARG(0) = 0x24;
    *B(c->r[16] + 573) = 0x24;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08920E90u; f_089238A0(c);
    ARG(0) = c->r[16]; c->r[5] = 0x19; c->r[31] = 0x08920E9Cu; f_088616EC(c);
    ARG(0) = 1;
    *B(c->r[16] + 777) = 1;
    frame_s0_out(c);
}

/* (fighter): the low byte of +82 one down; at zero, +7 one up, in the air (+73 = 1), +96 = 0x30000 its
 * way (+11) and 0x088616EC (fighter, 0x21); then 0x08861848 (0x20 frame). */
SFA_FUNC(0892C6E4, count_82lo_hop_16ec_21) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    c->r[6] = (c->r[5] & 0xFF) - 1;
    c->r[5] &= 0xFF00;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] |= c->r[6];
    *W(c->r[29] + 20) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    if (c->r[6] == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = 0x30000;
        if (c->r[5] == 0) ARG(0) = 0xFFFD0000u;
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = c->r[16]; c->r[5] = 0x21; c->r[31] = 0x0892C744u; f_088616EC(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0892C74Cu; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): when bit 7 of its +75 is set, +197 one up, +696 and +543 cleared, in the air (+73 = 1) and
 * 0x0886163C (fighter, 0x13 when its +78 is 1, 0x14 when -1, else 0x12); else 0x08861848 (0x20
 * frame). */
SFA_FUNC(0892D3C0, by_75_197_163c_by_78) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x0892D430u; f_08861848(c); frame_out(c); return; }
    c->r[5] = (uint32_t)S8(ARG(0) + 197) + 1;
    c->r[7] = 1;
    *B(ARG(0) + 197) = (uint8_t)c->r[5];
    *B(ARG(0) + 696) = 0;
    *B(ARG(0) + 73) = 1;
    *B(ARG(0) + 543) = 0;
    c->r[5] = (uint32_t)S8(ARG(0) + 78);
    int one = c->r[5] == 1;
    c->r[6] = 0x13;
    if (!one) {
        c->r[6] = c->r[5];
        c->r[5] = 0x12;
        c->r[7] = 0xFFFFFFFFu;
        if (c->r[6] == 0xFFFFFFFFu) c->r[5] = 0x14;
        c->r[6] = c->r[5];
    }
    c->r[5] = c->r[6] & 0xFFFF; c->r[31] = 0x0892D41Cu; f_0886163C(c);
    frame_out(c);
}

void f_089376A8(Cpu *c); void f_0886B144(Cpu *c); void f_0886E17C(Cpu *c); void f_0887684C(Cpu *c);
void f_0887C408(Cpu *c);

/* (obj, x): while the byte at 0x092E1252 is set, steps 2, 0, 0, 0; else the handler the table at
 * 0x08A6DD4C holds for its +5, called with (obj, x), then 0x08821424 (0x20 frame). */
SFA_FUNC(089335C4, by_1252_reset_or_step_5) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(0x092E1228u + 42);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[5];
    if (c->r[6] != 0) {
        ARG(0) = 2;
        *B(c->r[16] + 4) = 2;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 0;
        *B(c->r[16] + 7) = 0;
        frame_s0_out(c);
        return;
    }
    c->r[5] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    c->r[6] = 0x08A6DD4Cu;
    ARG(0) = (ARG(0) << 2) + c->r[6];
    c->r[6] = *W(ARG(0));
    ARG(0) = c->r[16]; c->r[31] = 0x08933624u; rt_call_indirect(c, c->r[6]);
    ARG(0) = c->r[16]; c->r[31] = 0x0893362Cu; f_08821424(c);
    frame_s0_out(c);
}

/* (obj, owner): it moves (x +16 by +96, y +20 by +100, +100 by +108); once y (+22) is no more than
 * 0x55 below the owner's floor (+132), +5 one up and +82 = 4; then 0x088219B0 (0x20 frame). */
SFA_FUNC(0893363C, fall_to_owner_floor_19b0) {
    c->r[29] -= 0x20;
    c->r[6] = *W(ARG(0) + 16);
    c->r[7] = *W(ARG(0) + 96);
    c->r[8] = *W(ARG(0) + 20);
    c->r[6] += c->r[7];
    c->r[7] = *W(ARG(0) + 100);
    *W(ARG(0) + 16) = c->r[6];
    c->r[6] = *W(ARG(0) + 108);
    c->r[8] += c->r[7];
    *W(ARG(0) + 20) = c->r[8];
    c->r[6] = c->r[7] + c->r[6];
    *W(ARG(0) + 100) = c->r[6];
    c->r[5] = (uint32_t)S16(c->r[5] + 132);
    c->r[6] = (uint32_t)S16(ARG(0) + 22);
    c->r[5] += 0x55;
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 5) + 1u;
        c->r[6] = 4;
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
        *H(ARG(0) + 82) = 4;
    }
    c->r[31] = 0x089336A4u; f_088219B0(c);
    frame_out(c);
}

/* (fighter): 0x089376A8 and 0x08861848; when its +77 is set, +7 one up, +77 cleared, its owner's (+92)
 * +16 cleared and 0x0886B144 (fighter, k when the owner's +698 is set, else 0x28); else 0x0886E17C
 * (0x20 frame). Two copies. */
static void f76a8_if_77_b144_at(Cpu *c, uint32_t k, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b[0]; f_089376A8(c);
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = b[4]; f_0886E17C(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = *W(c->r[16] + 92);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 77) = 0;
    ARG(0) = (uint32_t)S8(c->r[5] + 698);
    *H(c->r[5] + 16) = 0;
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[5] = k; c->r[31] = b[3]; f_0886B144(c); }
    else { ARG(0) = c->r[16]; c->r[5] = 0x28; c->r[31] = b[2]; f_0886B144(c); }
    frame_s0_out(c);
}
SFA_FUNC(0893962C, f76a8_if_77_b144_27) {
    static const uint32_t b[5] = { 0x08939640u, 0x08939648u, 0x08939680u, 0x08939694u, 0x089396A4u };
    f76a8_if_77_b144_at(c, 0x27, b);
}
SFA_FUNC(089398FC, f76a8_if_77_b144_29) {
    static const uint32_t b[5] = { 0x08939910u, 0x08939918u, 0x08939950u, 0x08939964u, 0x08939974u };
    f76a8_if_77_b144_at(c, 0x29, b);
}

/* (fighter): 0x089376A8; once y (+22) is above its floor (+132), +7 one up, it lands (+73, +20, +16,
 * +656 cleared, y the floor), 0x0887C614, +74 = 1 and 0x08861848; else 0x0886E17C (0x20 frame). */
SFA_FUNC(089396B4, f76a8_land_c614_74) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089396C8u; f_089376A8(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08939724u; f_0886E17C(c); frame_s0_out(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    *B(c->r[16] + 73) = 0;
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *H(c->r[16] + 20) = 0;
    *H(c->r[16] + 16) = 0;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *B(c->r[16] + 656) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x08939704u; f_0887C614(c);
    ARG(0) = 1;
    *B(c->r[16] + 74) = 1;
    ARG(0) = c->r[16]; c->r[31] = 0x08939714u; f_08861848(c);
    frame_s0_out(c);
}

/* (obj): +5 one up and its owner's (+88) +228 cleared; then steps 3, 0, 0, 0 when its +123 is set,
 * else +100 = 0xA0000, +108 = -0x10000, 0x0887684C (obj, 3) and 0x0887C408 (owner, its +337, 0x228)
 * (0x20 frame). */
SFA_FUNC(0893A248, up_5_clear_228_or_jump) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 5);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = *W(ARG(0) + 88);
    c->r[5] += 1;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    *W(c->r[16] + 228) = 0;
    c->r[5] = (uint32_t)S8(ARG(0) + 123);
    *W(c->r[29] + 20) = c->r[31];
    int set = c->r[5] != 0;
    c->r[5] = 0xA0000;
    if (set) {
        c->r[5] = 3;
        *B(ARG(0) + 4) = 3;
        *B(ARG(0) + 5) = 0;
        *B(ARG(0) + 6) = 0;
        *B(ARG(0) + 7) = 0;
        frame_s0_out(c);
        return;
    }
    *W(ARG(0) + 100) = 0xA0000;
    c->r[5] = 0xFFFF0000u;
    *W(ARG(0) + 108) = 0xFFFF0000u;
    c->r[5] = 3; c->r[31] = 0x0893A2A0u; f_0887684C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    ARG(0) = c->r[16];
    c->r[6] = 0x228; c->r[31] = 0x0893A2B0u; f_0887C408(c);
    frame_s0_out(c);
}

void f_08864888(Cpu *c);

/* (fighter): when bit 7 of its +75 is set, +7 one up, +108 and +100 cleared, +96 = 0xC0000 its way
 * (+11) with +104 = 0x10000 against it, and 0x088616EC (fighter, 0x18); else 0x08861848 (0x20 frame). */
SFA_FUNC(0893F5B8, by_75_dash_c0000_16ec_18) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x0893F628u; f_08861848(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 7);
    *W(ARG(0) + 108) = 0;
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = *B(ARG(0) + 11);
    *W(ARG(0) + 100) = 0;
    if (c->r[5] != 0) {
        c->r[5] = 0xC0000; *W(ARG(0) + 96) = 0xC0000;
        c->r[5] = 0xFFFF0000u; *W(ARG(0) + 104) = 0xFFFF0000u;
    } else {
        c->r[5] = 0xFFF40000u; *W(ARG(0) + 96) = 0xFFF40000u;
        c->r[5] = 0x10000; *W(ARG(0) + 104) = 0x10000;
    }
    c->r[5] = 0x18; c->r[31] = 0x0893F614u; f_088616EC(c);
    frame_out(c);
}

/* (fighter): its count at +83 one down; once below zero, +237 cleared, +7 one up and +573 the byte at
 * 0x08A7457C for 3 (when +81 is set) or for its +194; then 0x08861848 (0x20 frame). */
SFA_FUNC(0893FC14, count_83_573_by_457c) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x53;
    c->r[6] = (uint32_t)S8(c->r[5]) - 1;
    c->r[7] = c->r[6] << 24;
    *B(c->r[5]) = (uint8_t)c->r[6];
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 24);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(ARG(0) + 7);
        *B(ARG(0) + 237) = 0;
        c->r[5] += 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        c->r[6] = (uint32_t)S8(ARG(0) + 81);
        c->r[5] = 3;
        if (c->r[6] == 0) c->r[5] = (uint32_t)S8(ARG(0) + 194);
        c->r[6] = 0x08A7457Cu;
        c->r[5] += c->r[6];
        c->r[5] = (uint32_t)S8(c->r[5]);
        *B(ARG(0) + 573) = (uint8_t)c->r[5];
    }
    c->r[31] = 0x0893FC7Cu; f_08861848(c);
    frame_out(c);
}

/* (fighter): 0x08862004; when it says so and y (+22) is no more than 20 above its floor (+132), +20,
 * +235 and +73 cleared and 0x08864888; else 0x08861848 (0x20 frame). */
SFA_FUNC(0894305C, f2004_near_floor_4888) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08943070u; f_08862004(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089430B0u; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) - 20;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    int high = c->r[5] != 0;
    ARG(0) <<= 16;
    if (high) { ARG(0) = c->r[16]; c->r[31] = 0x08943098u; f_08861848(c); frame_s0_out(c); return; }
    *H(c->r[16] + 20) = (uint16_t)ARG(0);
    *B(c->r[16] + 235) = 0;
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x089430D4u; f_08864888(c);
    frame_s0_out(c);
}

/* (fighter): at step 0, +7 and +262 = 1, +254 one down unless its +80 is set, +696 and +235 cleared
 * and 0x088616EC (fighter, 0x2D); later 0x0886469C when bit 7 of its +75 is set, else 0x08861848 (0x20
 * frame). */
SFA_FUNC(08943BF8, start_262_254_235_16ec_2d_or_by_75) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    int start = c->r[5] == 0;
    c->r[5] = 1;
    if (!start) {
        c->r[5] = (uint32_t)S8(ARG(0) + 75);
        if ((int32_t)c->r[5] < 0) { c->r[31] = 0x08943C20u; f_0886469C(c); }
        else { c->r[31] = 0x08943C34u; f_08861848(c); }
        frame_out(c);
        return;
    }
    *B(ARG(0) + 7) = 1;
    c->r[6] = 1;
    c->r[5] = (uint32_t)S8(ARG(0) + 80);
    *B(ARG(0) + 262) = 1;
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)c->r[5];
    }
    *B(ARG(0) + 696) = 0;
    *B(ARG(0) + 235) = 0;
    c->r[5] = 0x2D; c->r[31] = 0x08943C70u; f_088616EC(c);
    frame_out(c);
}

/* (obj, x): its step (+4) = 2 while the byte at 0x092E1252 is set or x's +338 is not its +127; else the
 * handler the table at 0x08A76740 holds for its +3, called with (obj, x) (0x20 frame). */
SFA_FUNC(08948368, by_1252_338_reset_or_step_3) {
    c->r[29] -= 0x20;
    c->r[6] = c->r[5];
    c->r[5] = 0x092E1228u;
    c->r[7] = (uint32_t)S8(c->r[5] + 42);
    c->r[5] = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[6];
    int go = 0;
    if (c->r[7] == 0) {
        c->r[6] = (uint32_t)S8(ARG(0) + 338);
        c->r[7] = (uint32_t)S8(c->r[5] + 127);
        go = c->r[6] == c->r[7];
        c->r[6] = ARG(0);
    }
    if (!go) { ARG(0) = 2; *B(c->r[5] + 4) = 2; frame_out(c); return; }
    ARG(0) = *B(c->r[5] + 3);
    c->r[7] = 0x08A76740u;
    ARG(0) = (ARG(0) << 2) + c->r[7];
    c->r[7] = *W(ARG(0));
    ARG(0) = c->r[5];
    c->r[5] = c->r[6]; c->r[31] = 0x089483D4u; rt_call_indirect(c, c->r[7]);
    frame_out(c);
}

/* (fighter): when bit 7 of its +75 is set, +7 one up, +96 = 0x200000, +104 = -0x24000, 0x0887DD30
 * (fighter, 0x53), 0x088616EC (fighter, 0x4D) and 0x0886E3CC (its owner (+92), 8, 8); else 0x08861848
 * (0x20 frame). */
SFA_FUNC(08948A58, by_75_rush_dd30_16ec_e3cc) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x08948AC8u; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 0x200000;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 0xFFFE0000u;
    *W(c->r[16] + 96) = 0x200000;
    ARG(0) = 0xFFFDC000u;
    *W(c->r[16] + 104) = 0xFFFDC000u;
    ARG(0) = c->r[16]; c->r[5] = 0x53; c->r[31] = 0x08948A9Cu; f_0887DD30(c);
    ARG(0) = c->r[16]; c->r[5] = 0x4D; c->r[31] = 0x08948AA8u; f_088616EC(c);
    ARG(0) = *W(c->r[16] + 92); c->r[5] = 8; c->r[6] = 8; c->r[31] = 0x08948AB8u; f_0886E3CC(c);
    frame_s0_out(c);
}

void f_0894CBCC(Cpu *c); void f_08863114(Cpu *c); void f_08861674(Cpu *c); void f_0887DF88(Cpu *c);

SFA_FUNC(08903AAC, count_82_573_by_1610) { count_82_573_by_table_at(c, 0x08A51610u, 0x08903AECu); }
SFA_FUNC(0895159C, count_82_573_by_e8e8) { count_82_573_by_table_at(c, 0x08A7E8E8u, 0x089515DCu); }

/* (fighter): x (+16) by +96 its way (+11) and +96 by +104 (both cleared once it is below zero); then,
 * when bit 7 of its +75 is set, its owner's (+92) +543 = 5 and 0x0894CBCC, else 0x08861848 (0x20
 * frame). */
SFA_FUNC(0894B260, slow_slide_by_75_cbcc) {
    c->r[29] -= 0x20;
    c->r[7] = *W(ARG(0) + 92);
    c->r[8] = *B(ARG(0) + 11);
    c->r[6] = *W(ARG(0) + 16);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(ARG(0) + 96);
    c->r[6] = c->r[8] != 0 ? c->r[6] + c->r[5] : c->r[6] - c->r[5];
    *W(ARG(0) + 16) = c->r[6];
    c->r[6] = *W(ARG(0) + 104);
    c->r[5] += c->r[6];
    *W(ARG(0) + 96) = c->r[5];
    if ((int32_t)c->r[5] < 0) {
        *W(ARG(0) + 96) = 0;
        *W(ARG(0) + 104) = 0;
    }
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    int clear = (int32_t)c->r[5] >= 0;
    c->r[5] = 5;
    if (clear) { c->r[31] = 0x0894B2D0u; f_08861848(c); frame_out(c); return; }
    *B(c->r[7] + 543) = 5; c->r[31] = 0x0894B2BCu; f_0894CBCC(c);
    frame_out(c);
}

/* (fighter): +7 one up, facing (+11) from +697, +235 = 1, 0x08863114, 0x0886CA2C (fighter, +194) and
 * 0x08861674 (fighter, 2 * +194, 6 more when its +193 is set) (0x20 frame). */
SFA_FUNC(089582A4, up_3114_ca2c_1674_by_2x194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089582D8u; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x089582E4u; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    ARG(0) = 0;
    if (c->r[5] != 0) ARG(0) = 6;
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = ARG(0);
    c->r[6] += c->r[6];
    c->r[5] += c->r[6];
    ARG(0) = c->r[16];
    c->r[5] &= 0xFFFF; c->r[31] = 0x08958310u; f_08861674(c);
    frame_s0_out(c);
}

/* (obj): step (+4) one up, +9 and +12 cleared, its picture and place from its owner's (+88) (+14, +24,
 * facing +11, x +18 also kept at +98, y +22), +82 cleared, +86 = 5, then 0x0887DF88 (obj, 15) (0x20
 * frame). */
SFA_FUNC(0895B534, copy_owner_place_df88_f) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 4);
    c->r[6] = *W(ARG(0) + 88);
    c->r[5] += 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    *B(ARG(0) + 9) = 0;
    c->r[5] = *B(c->r[6] + 14);
    *B(ARG(0) + 14) = (uint8_t)c->r[5];
    c->r[5] = *H(c->r[6] + 24);
    *H(ARG(0) + 24) = (uint16_t)c->r[5];
    c->r[5] = *B(c->r[6] + 11);
    *B(ARG(0) + 12) = 0;
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[6] + 18);
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[6] + 22);
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[6] + 18);
    c->r[7] = ARG(0) + 0x60;
    *H(c->r[7] + 2) = (uint16_t)c->r[5];
    c->r[6] = 5;
    *H(ARG(0) + 82) = 0;
    *H(ARG(0) + 86) = 5;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = 0xF; c->r[31] = 0x0895B59Cu; f_0887DF88(c);
    frame_out(c);
}

/* (fighter): steps 1, 0, 7, 6, +236 = 2, +696 and +127 cleared, +235 = 1, +194 = 2, facing (+11) from
 * +697, its owner's (+92) +127 = 0x15, +573 = 0x19, +777 = 1, then 0x088616EC (fighter, 0x28) (0x20
 * frame). Two copies. */
static void steps_1_0_7_6_owner_15_at(Cpu *c, uint32_t back) {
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
    c->r[5] = 0x28; c->r[31] = back; f_088616EC(c);
    frame_out(c);
}

/* (fighter): +196 one up, its owner's (+92) +698 = 1, 0x0886B144 (fighter, 0x60), its speeds set (+96
 * 0x13000, +100 0x80000, +104 0, +108 -0xB000) and in the air (+73 = 1) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0895E014, up_196_b144_60_leap) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 196);
    c->r[5] = *W(c->r[16] + 92);
    ARG(0) += 1;
    *W(c->r[29] + 20) = c->r[17];
    *B(c->r[16] + 196) = (uint8_t)ARG(0);
    c->r[17] = 1;
    *B(c->r[5] + 698) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0x60; c->r[31] = 0x0895E04Cu; f_0886B144(c);
    ARG(0) = 0x13000;
    *W(c->r[16] + 96) = 0x13000;
    ARG(0) = 0x80000;
    *W(c->r[16] + 100) = 0x80000;
    ARG(0) = 0xFFFF0000u;
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0xFFFF5000u;
    *W(c->r[16] + 108) = 0xFFFF5000u;
    *B(c->r[16] + 73) = 1;
    tail_s0_s1(c);
}

void f_08961448(Cpu *c);

/* (fighter): 0x08861848; then its count at the byte +82 one down; once below zero, step 9, +237 and
 * +573 cleared, +671 = 1, facing (+11) from +697, y (+22) 0x20 more and 0x088616EC (fighter, 0x4F)
 * (0x20 frame). */
SFA_FUNC(0895F574, f61848_count_82b_16ec_4f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0895F588u; f_08861848(c);
    ARG(0) = c->r[16] + 0x52;
    c->r[5] = (uint32_t)S8(ARG(0)) - 1;
    c->r[6] = c->r[5] << 24;
    *B(ARG(0)) = (uint8_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
    int run = (int32_t)ARG(0) >= 0;
    ARG(0) = 9;
    if (!run) {
        *B(c->r[16] + 7) = 9;
        *B(c->r[16] + 237) = 0;
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        ARG(0) = 1;
        c->r[6] = (uint32_t)S16(c->r[16] + 22);
        *B(c->r[16] + 671) = 1;
        *B(c->r[16] + 573) = 0;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        ARG(0) = c->r[6] + 0x20;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[16]; c->r[5] = 0x4F; c->r[31] = 0x0895F5DCu; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* (fighter): 0x08961448; once y (+22) is not past its floor (+132), it lands there (+20, +73, +77
 * cleared), +7 one up and 0x08861848; otherwise 0x08861848 unless its +77 is set; then 0x0886DDCC (0x20
 * frame). */
SFA_FUNC(0895F990, f1448_land_or_77_ddcc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0895F9A4u; f_08961448(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0895F9FCu; f_08861848(c); }
        ARG(0) = c->r[16]; c->r[31] = 0x0895FA04u; f_0886DDCC(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = *B(c->r[16] + 7);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[5] + 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *H(c->r[16] + 20) = 0;
    *B(c->r[16] + 73) = 0;
    *B(c->r[16] + 77) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x0895F9DCu; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0895F9E4u; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (fighter, k): +96 and +100 from the pair of half-words for k at 0x08A85CAC (each << 8), then
 * 0x088616EC (fighter, 0x52 + the byte for k at 0x08A85C6C) (0x20 frame). */
SFA_FUNC(08960130, speeds_by_k_16ec_52) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)(int32_t)(int8_t)c->r[5];
    c->r[6] = c->r[5] << 1;
    c->r[7] = 0x08A85CACu;
    c->r[6] += c->r[6];
    c->r[6] += c->r[7];
    c->r[7] = (uint32_t)S16(c->r[6]);
    *W(ARG(0) + 96) = c->r[7];
    c->r[6] = (uint32_t)S16(c->r[6] + 2);
    c->r[7] = *W(ARG(0) + 96);
    *W(ARG(0) + 100) = c->r[6];
    c->r[6] = *W(ARG(0) + 100);
    c->r[7] <<= 8;
    *W(ARG(0) + 96) = c->r[7];
    c->r[6] <<= 8;
    *W(ARG(0) + 100) = c->r[6];
    c->r[6] = 0x08A85C6Cu;
    c->r[5] += c->r[6];
    c->r[5] = *B(c->r[5]);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (c->r[5] + 0x52) & 0xFFFF; c->r[31] = 0x08960198u; f_088616EC(c);
    frame_out(c);
}

/* (fighter): 0x08861848 unless its +77 is 2; then 0x08961448, and when that answers below zero and y
 * (+22) is not past its floor (+132), it lands there (+20 cleared), +7 one up, +74 = 1 and 0x08861848;
 * then 0x0886DDCC (0x20 frame). */
SFA_FUNC(0896099C, unless_77_2_then_1448_land_ddcc) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 2) { ARG(0) = c->r[16]; c->r[31] = 0x089609C0u; f_08861848(c); }
    ARG(0) = c->r[16]; c->r[31] = 0x089609C8u; f_08961448(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] == 0) {
            c->r[5] = *B(c->r[16] + 7);
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            ARG(0) = c->r[5] + 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = 1;
            *H(c->r[16] + 20) = 0;
            *B(c->r[16] + 74) = 1;
            ARG(0) = c->r[16]; c->r[31] = 0x08960A08u; f_08861848(c);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08960A10u; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (fighter): when bit 7 of its +75 is set, its count at +820 one down and at zero +7 one up and
 * 0x088616EC (fighter, 0x20 + +194); otherwise +20 less 0x2000 and 0x08861848 (0x20 frame). */
SFA_FUNC(08964798, by_75_count_820_16ec_20) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 0x80;
    uint32_t back = 0x08964810u;
    if (c->r[5] != 0) {
        c->r[5] = *W(ARG(0) + 820) - 1;
        *W(ARG(0) + 820) = c->r[5];
        if (c->r[5] == 0) {
            c->r[5] = *B(ARG(0) + 7);
            c->r[6] = (uint32_t)S8(ARG(0) + 194);
            c->r[5] += 1;
            *B(ARG(0) + 7) = (uint8_t)c->r[5];
            c->r[5] = (c->r[6] + 0x20) & 0xFFFF; c->r[31] = 0x089647DCu; f_088616EC(c);
            frame_out(c);
            return;
        }
        back = 0x089647F8u;
    }
    c->r[6] = *W(ARG(0) + 20) - 0x2000;
    *W(ARG(0) + 20) = c->r[6]; c->r[31] = back; f_08861848(c);
    frame_out(c);
}

/* (fighter): +236 = 3, steps 1, 0, 7, 0, +696 and +127 cleared, +235 = 1, facing (+11) from +697, +193
 * = 2, its owner's (+92) +127 = 0x17, +573 = 0x1B, +777 = 1, then 0x088616EC (fighter, 11) (0x20
 * frame). */
SFA_FUNC(08967648, steps_1_0_7_0_owner_17_d) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 92);
    c->r[6] = 3;
    c->r[7] = 1;
    *B(ARG(0) + 236) = 3;
    *B(ARG(0) + 4) = 1;
    c->r[6] = 7;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 7;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 696) = 0;
    c->r[6] = 1;
    c->r[7] = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 235) = 1;
    *B(ARG(0) + 127) = 0;
    c->r[8] = 2;
    *B(ARG(0) + 11) = (uint8_t)c->r[7];
    *B(ARG(0) + 193) = 2;
    c->r[7] = 0x17;
    *B(c->r[5] + 127) = 0x17;
    c->r[5] = 0x1B;
    *B(ARG(0) + 573) = 0x1B;
    *B(ARG(0) + 777) = 1;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = 0xB; c->r[31] = 0x089676B0u; f_088616EC(c);
    frame_out(c);
}

void f_0896A34C(Cpu *c); void f_08978890(Cpu *c); void f_0886B68C(Cpu *c);

/* (fighter): +123 cleared and +7 one up when its +123 is set, when bit 238 matches its facing (+11 +
 * 1), or when its +648 is clear and its count at +83 runs out; then 0x0896A34C (0x20 frame). */
SFA_FUNC(08967E20, up_clear_123_by_238_or_83_a34c) {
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
        c->r[5] = *B(ARG(0) + 7);
        *B(ARG(0) + 123) = 0;
        c->r[5] += 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
    }
    c->r[31] = 0x08967E8Cu; f_0896A34C(c);
    frame_out(c);
}

/* (fighter): x (+16) by +96; once it passes the target x (+104), it is set there, +20 and +656
 * cleared, steps 1, 0, 0, 0 and 0x0886163C (fighter, 0); else 0x08861848 (0x20 frame). */
SFA_FUNC(0896B46C, slide_past_104_163c_0) {
    c->r[29] -= 0x20;
    c->r[6] = *W(ARG(0) + 16);
    c->r[7] = *W(ARG(0) + 96);
    c->r[5] = *W(ARG(0) + 104);
    c->r[6] += c->r[7];
    c->r[8] = c->r[5] - c->r[6];
    *W(ARG(0) + 16) = c->r[6];
    c->r[6] = c->r[8] ^ c->r[7];
    c->r[7] = 0x80000000u;
    c->r[6] &= c->r[7];
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == 0) { c->r[31] = 0x0896B4DCu; f_08861848(c); frame_out(c); return; }
    *W(ARG(0) + 16) = c->r[5];
    c->r[5] = 1;
    *H(ARG(0) + 20) = 0;
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 0;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 656) = 0;
    c->r[5] = 0; c->r[31] = 0x0896B4C8u; f_0886163C(c);
    frame_out(c);
}

/* (fighter): step 3, +235 = 1, 0x08863A50, 0x0886CA2C (fighter, +194) and 0x08861674 (fighter, +194 +
 * 0x18 when its +78 is set or 0x12, 3 more when its +193 is set) (0x20 frame). Two copies. */
static void step_3_3a50_ca2c_1674_b_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 3;
    c->r[5] = 1;
    *B(c->r[16] + 7) = 3;
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = 0x12;
    if (c->r[5] != 0) ARG(0) = 0x18;
    c->r[6] = (uint32_t)S8(c->r[16] + 193);
    c->r[5] = ARG(0);
    if (c->r[6] != 0) c->r[5] = (ARG(0) + 3) & 0xFFFF;
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + c->r[6]) & 0xFFFF; c->r[31] = b[2]; f_08861674(c);
    frame_s0_out(c);
}

/* (fighter): x (+16) by +96 its way (+11) and +96 by +104 (both cleared once it is below zero); then
 * 0x0886469C when bit 7 of its +75 is set, else 0x08861848 (0x20 frame). */
SFA_FUNC(08974758, slow_slide_by_75_469c) {
    c->r[29] -= 0x20;
    c->r[7] = *B(ARG(0) + 11);
    c->r[6] = *W(ARG(0) + 16);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(ARG(0) + 96);
    if (c->r[7] != 0) c->r[6] += c->r[5];
    else { c->r[7] = 0 - c->r[5]; c->r[6] += c->r[7]; }
    c->r[7] = *W(ARG(0) + 104);
    *W(ARG(0) + 16) = c->r[6];
    c->r[5] += c->r[7];
    *W(ARG(0) + 96) = c->r[5];
    if ((int32_t)c->r[5] < 0) {
        *W(ARG(0) + 104) = 0;
        *W(ARG(0) + 96) = 0;
    }
    c->r[5] = (uint32_t)S8(ARG(0) + 75) & 0x80;
    if (c->r[5] != 0) { c->r[31] = 0x089747B4u; f_0886469C(c); }
    else { c->r[31] = 0x089747C8u; f_08861848(c); }
    frame_out(c);
}

/* (fighter): 0x08862004; when it says so, +7 one up, it lands (y +22 its floor +132; +73, +20
 * cleared), the byte at 0x092E124B = 0x2D, 0x0886B68C (fighter, 0x5A), 0x088616EC (fighter, 0x1A) and
 * 0x0886DDCC; else 0x08978890 (0x20 frame). */
SFA_FUNC(08977AD4, f2004_land_b68c_16ec_1a) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08977AE8u; f_08862004(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08977AF8u; f_08978890(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 73) = 0;
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    c->r[5] = 0x092E0000u;
    *H(c->r[16] + 20) = 0;
    ARG(0) = 0x2D;
    c->r[5] += 0x1228;
    *B(c->r[5] + 35) = 0x2D;
    ARG(0) = c->r[16]; c->r[5] = 0x5A; c->r[31] = 0x08977B34u; f_0886B68C(c);
    ARG(0) = c->r[16]; c->r[5] = 0x1A; c->r[31] = 0x08977B40u; f_088616EC(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08977B48u; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (obj): its count at +82 one down (at zero +5 one up and +82 = 0x78); then it, its owner (+88) and
 * the owner's +92 all move by +96 along x (+16), its way (+11). */
SFA_FUNC(089799DC, count_82_push_three) {
    c->r[7] = *W(ARG(0) + 88);
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    c->r[6] = *W(c->r[7] + 92);
    c->r[5] -= 1;
    c->r[8] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[8] = (uint32_t)((int32_t)c->r[8] >> 16);
    c->r[5] = *W(ARG(0) + 96);
    if (c->r[8] == 0) {
        c->r[8] = *B(ARG(0) + 5) + 1u;
        c->r[9] = 0x78;
        *B(ARG(0) + 5) = (uint8_t)c->r[8];
        *H(ARG(0) + 82) = 0x78;
    }
    c->r[8] = *B(ARG(0) + 11);
    if (c->r[8] == 0) c->r[5] = 0 - c->r[5];
    c->r[8] = *W(ARG(0) + 16) + c->r[5];
    *W(ARG(0) + 16) = c->r[8];
    ARG(0) = *W(c->r[7] + 16) + c->r[5];
    *W(c->r[7] + 16) = ARG(0);
    ARG(0) = *W(c->r[6] + 16) + c->r[5];
    *W(c->r[6] + 16) = ARG(0);
}

void f_0882196C(Cpu *c);

SFA_FUNC(0896C2EC, step_3_3a50_ca2c_1674_b) {
    static const uint32_t b[3] = { 0x0896C314u, 0x0896C320u, 0x0896C358u };
    step_3_3a50_ca2c_1674_b_at(c, b);
}
SFA_FUNC(08989DC0, step_3_3a50_ca2c_1674_c) {
    static const uint32_t b[3] = { 0x08989DE8u, 0x08989DF4u, 0x08989E2Cu };
    step_3_3a50_ca2c_1674_b_at(c, b);
}

/* (fighter): 0x08861848; facing (+11) = +76 ^ +78; then when its +77 is set, +77 cleared and its count
 * at +82 one down, and once below zero +7 one up and 0x088616EC (fighter, 0x25 + +194) (0x20 frame). */
SFA_FUNC(0897DD28, f61848_face_by_76_78_count_82) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0897DD3Cu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    c->r[5] = (uint32_t)S8(c->r[16] + 78);
    c->r[6] = (uint32_t)S8(c->r[16] + 77);
    ARG(0) ^= c->r[5];
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    if (c->r[6] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 82);
        *B(c->r[16] + 77) = 0;
        ARG(0) -= 1;
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = *B(c->r[16] + 7);
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            ARG(0) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            c->r[5] = (c->r[5] + 0x25) & 0xFFFF;
            ARG(0) = c->r[16]; c->r[31] = 0x0897DD94u; f_088616EC(c);
        }
    }
    frame_s0_out(c);
}

/* (fighter): 0x08861848; then unless its +76 is set, +7 one up, +76, +237 and +196 cleared,
 * 0x0886E294 and +573 = 4 unless its +81 is set (then the byte for its +194 at 0x08A926CC) (0x20
 * frame). */
SFA_FUNC(0897DEE8, f61848_unless_76_e294_573_26cc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0897DEFCu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 76) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 237) = 0;
        *B(c->r[16] + 196) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x0897DF28u; f_0886E294(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 81);
        int clear = ARG(0) == 0;
        ARG(0) = 4;
        if (!clear) {
            ARG(0) = (uint32_t)S8(c->r[16] + 194);
            c->r[5] = 0x08A926CCu;
            ARG(0) += c->r[5];
            ARG(0) = (uint32_t)S8(ARG(0));
        }
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
    }
    frame_s0_out(c);
}

/* (fighter): when its +77 is set, +7 one up, in the air (+73 = 1) and its speeds set (+100 0x80000,
 * +108 -0x5800, +96 0x38000 with +104 -0x800 facing right, -0x38000 with 0x800 facing left); then
 * 0x08861848 (0x20 frame). */
SFA_FUNC(08986C04, if_77_leap_38000) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 7);
        c->r[6] = 1;
        c->r[5] += 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        *B(ARG(0) + 73) = 1;
        c->r[5] = 0x80000;
        c->r[6] = 0xFFFFA800u;
        *W(ARG(0) + 100) = 0x80000;
        *W(ARG(0) + 108) = 0xFFFFA800u;
        c->r[7] = *B(ARG(0) + 11);
        c->r[6] = 0x38000;
        c->r[5] = 0xFFFFF800u;
        if (c->r[7] == 0) {
            c->r[6] = 0xFFFC8000u;
            c->r[5] = 0x800;
        }
        *W(ARG(0) + 96) = c->r[6];
        *W(ARG(0) + 104) = c->r[5];
    }
    c->r[31] = 0x08986C6Cu; f_08861848(c);
    frame_out(c);
}

/* (obj): its step (+4) = 2 while the byte at 0x092E1252 is set or its owner's (+88) +127 is not the
 * owner's +338; else the handler the table at 0x08A958F8 holds for its +3, called, then 0x088219B0
 * and 0x088215C4 (0x20 frame). */
SFA_FUNC(0898E0A4, by_1252_owner_reset_or_step_3) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(0x092E1228u + 42);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = *W(c->r[16] + 88);
    int go = 0;
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 127);
        ARG(0) = (uint32_t)S8(ARG(0) + 338);
        go = c->r[5] == ARG(0);
    }
    if (!go) { ARG(0) = 2; *B(c->r[16] + 4) = 2; frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 3);
    c->r[5] = 0x08A958F8u;
    ARG(0) = (ARG(0) << 2) + c->r[5];
    c->r[5] = *W(ARG(0));
    ARG(0) = c->r[16]; c->r[31] = 0x0898E100u; rt_call_indirect(c, c->r[5]);
    ARG(0) = c->r[16]; c->r[31] = 0x0898E108u; f_088219B0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0898E110u; f_088215C4(c);
    frame_s0_out(c);
}

/* (obj): its count at +82 one down; once below zero, +5 one up, +82 = 0x30, +96 = 0x40000 against its
 * way (+11) and 0x0882196C (obj, the word at 0x08A94BD8) (0x20 frame). */
SFA_FUNC(0898E1DC, count_82_back_196c) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(ARG(0) + 5) + 1u;
        c->r[6] = 0x30;
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
        c->r[7] = *B(ARG(0) + 11);
        *H(ARG(0) + 82) = 0x30;
        c->r[5] = 0x08A94BB0u;
        c->r[6] = c->r[7] != 0 ? 0xFFFC0000u : 0x40000u;
        *W(ARG(0) + 96) = c->r[6];
        c->r[5] = *W(c->r[5] + 40);
        c->r[31] = 0x0898E244u; f_0882196C(c);
    }
    frame_out(c);
}

void f_08821044(Cpu *c); void f_08821330(Cpu *c); void f_0887FD2C(Cpu *c); void f_08993064(Cpu *c);

SFA_FUNC(0895CCB0, steps_1_0_7_6_owner_15) { steps_1_0_7_6_owner_15_at(c, 0x0895CD18u); }
SFA_FUNC(0898F10C, steps_1_0_7_6_owner_15_b) { steps_1_0_7_6_owner_15_at(c, 0x0898F174u); }

/* (obj): its count at +82 one down; once below zero, +5 one up, +82 = 0x30 and its speeds set (+100
 * 0x60000, +108 -0x4000, +104 0, +96 0x10000 its way); then 0x08821044 (0x20 frame). */
SFA_FUNC(0898E2F4, count_82_hop_1044) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(ARG(0) + 5) + 1u;
        c->r[6] = 0x30;
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
        *H(ARG(0) + 82) = 0x30;
        c->r[5] = 0x60000;
        c->r[6] = 0xFFFFC000u;
        *W(ARG(0) + 100) = 0x60000;
        *W(ARG(0) + 108) = 0xFFFFC000u;
        c->r[5] = *B(ARG(0) + 11);
        *W(ARG(0) + 104) = 0;
        c->r[5] = c->r[5] != 0 ? 0x10000u : 0xFFFF0000u;
        *W(ARG(0) + 96) = c->r[5];
    }
    c->r[31] = 0x0898E360u; f_08821044(c);
    frame_out(c);
}

/* (obj): its count at +82 one down; once below zero, x (+16) by +96 and its step (+4) = 2 once it is
 * more than 0x50 to the left or 0x1D0 to the right of what 0x08821330 answers (x +18) (0x20 frame). */
SFA_FUNC(0898E548, count_82_slide_until_far) {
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
        c->r[5] = *W(c->r[16] + 16);
        c->r[6] = *W(c->r[16] + 96);
        ARG(0) = c->r[16];
        c->r[5] += c->r[6];
        *W(c->r[16] + 16) = c->r[5]; c->r[31] = 0x0898E58Cu; f_08821330(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        c->r[5] = (uint32_t)S16(c->r[2] + 18);
        ARG(0) = (ARG(0) - c->r[5] + 0x50) & 0xFFFF;
        ARG(0) = (int32_t)ARG(0) < 545;
        int near = ARG(0) != 0;
        ARG(0) = 2;
        if (!near) *B(c->r[16] + 4) = 2;
    }
    frame_s0_out(c);
}

/* (fighter): +543 = 2; when bit 7 of its +77 is set, +7 one up, +82 = 0x31, +237 = 1 when +81 is set
 * (else -1) and 0x0887FD2C (fighter, 11, 0x58); then 0x08861848 (0x20 frame). */
SFA_FUNC(08990B34, by_77_neg_82_fd2c_58) {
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
        c->r[6] = 0x58; c->r[31] = 0x08990B94u; f_0887FD2C(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08990B9Cu; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): at step 0, +7 and +262 = 1, +254 one down unless its +80 is set, +696 cleared and
 * 0x088616EC (fighter, 0x4D); later 0x0886469C when bit 7 of its +75 is set, else 0x08861848 (0x20
 * frame). */
SFA_FUNC(08991E40, start_262_254_16ec_4d_or_by_75_b) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    int later = c->r[5] != 0;
    c->r[5] += 1;
    if (later) {
        c->r[5] = (uint32_t)S8(ARG(0) + 75) & 0x80;
        if (c->r[5] != 0) { c->r[31] = 0x08991EA4u; f_0886469C(c); }
        else { c->r[31] = 0x08991EB8u; f_08861848(c); }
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
    c->r[5] = 0x4D; c->r[31] = 0x08991E80u; f_088616EC(c);
    frame_out(c);
}

/* (fighter): 0x08861848 unless its +77 is 2; then 0x08993064, and when it says so and y (+22) is not
 * past its floor (+132), +7 one up, y +20 the floor, +74 = 1 and 0x08861848; then 0x0886DDCC (0x20
 * frame). */
SFA_FUNC(0899226C, unless_77_2_then_3064_land_ddcc) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 2) { ARG(0) = c->r[16]; c->r[31] = 0x08992290u; f_08861848(c); }
    ARG(0) = c->r[16]; c->r[31] = 0x08992298u; f_08993064(c);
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
            ARG(0) = c->r[16]; c->r[31] = 0x089922D8u; f_08861848(c);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089922E0u; f_0886DDCC(c);
    frame_s0_out(c);
}
