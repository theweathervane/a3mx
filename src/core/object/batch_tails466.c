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

void f_0886B68C(Cpu *c); void f_0886E3CC(Cpu *c); void f_0887DD30(Cpu *c); void f_0887C408(Cpu *c);
void f_0882196C(Cpu *c); void f_08822EAC(Cpu *c); void f_0886E294(Cpu *c); void f_0886AE04(Cpu *c);
void f_0886C6EC(Cpu *c); void f_0886D2EC(Cpu *c); void f_08837098(Cpu *c); void f_08863A50(Cpu *c);
void f_088D35D0(Cpu *c); void f_088D36D0(Cpu *c); void f_08821330(Cpu *c); void f_0886BB1C(Cpu *c);
void f_088768F0(Cpu *c); void f_0887684C(Cpu *c); void f_0887DF88(Cpu *c); void f_088231C8(Cpu *c);
void f_08821A64(Cpu *c); void f_08863114(Cpu *c); void f_0886A6D4(Cpu *c); void f_0887FD2C(Cpu *c);
void f_0880A6CC(Cpu *c); void f_0880AEA8(Cpu *c); void f_08822D2C(Cpu *c); void f_089426E4(Cpu *c);
void f_088D3A64(Cpu *c); void f_088D2E04(Cpu *c); void f_088D31AC(Cpu *c); void f_08821AA8(Cpu *c);

void f_0881304C(Cpu *c); void f_088DE3D4(Cpu *c); void f_088616EC(Cpu *c); void f_0886163C(Cpu *c);
void f_08861674(Cpu *c); void f_08861848(Cpu *c); void f_0886CA2C(Cpu *c);

/* (the tail of a round setup; s0 the round block, s1 the fighter count): 0x0881304C for the other
 * three fighters (from 0x092E4338 with fewer than 3, from 0x092E3EA0 with 3), 0x0880AEA8 (1, the word at
 * 0x08A057B8, 0, 0x38, 6), the half at 0x08E75C50 from 0x092E89F8, the block's +18 = 0x3C and +157 =
 * -1; then the caller's s0, s1 and ra back and its 0x30 frame gone. */
SFA_FUNC(088966E8, round_setup_tail_304c) {
    ARG(0) = (int32_t)c->r[17] < 3;
    int few = ARG(0) != 0;
    ARG(0) = 0x092E0000u;
    if (few) {
        c->r[5] = 0x092E47D0u;
        c->r[6] = 0x092E4C68u;
        ARG(0) = 0x092E4338u; c->r[31] = 0x08896740u; f_0881304C(c);
    } else {
        ARG(0) = (int32_t)c->r[17] < 4;
        int three = ARG(0) != 0;
        ARG(0) = 0x092E0000u;
        if (three) {
            c->r[5] = 0x092E4338u;
            c->r[6] = 0x092E47D0u;
            ARG(0) = 0x092E3EA0u; c->r[31] = 0x08896764u; f_0881304C(c);
        }
    }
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

/* The same as 0x08844D18 with +86 = 0x12 and +84 from 0x08ACCC0C + 0x2B (0x30 frame). */
SFA_FUNC(088CE66C, effect_palette_by_32_aea8_c) {
    c->r[29] -= 0x30;
    c->r[5] = *B(ARG(0) + 4) + 1u;
    c->r[6] = 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    c->r[5] = 3;
    *B(ARG(0) + 1) = 1;
    c->r[6] = 0x12;
    *W(ARG(0) + 148) = 3;
    *H(ARG(0) + 86) = 0x12;
    c->r[5] = 6;
    *W(ARG(0) + 164) = 0;
    *H(ARG(0) + 24) = 6;
    *B(ARG(0) + 9) = 0;
    c->r[5] = 2;
    c->r[7] = (uint32_t)S8(ARG(0) + 78);
    *B(ARG(0) + 14) = 2;
    c->r[5] = 1;
    *B(ARG(0) + 11) = 0;
    *B(ARG(0) + 12) = 1;
    c->r[5] = (uint32_t)S16(ARG(0) + 32);
    c->r[7] += 4;
    c->r[6] = 0x08ACCC0Cu;
    *B(ARG(0) + 13) = (uint8_t)c->r[7];
    c->r[6] = c->r[5] + c->r[6];
    c->r[6] = *B(c->r[6]) + 0x2Bu;
    *H(ARG(0) + 84) = (uint16_t)c->r[6];
    c->r[5] = (c->r[5] << 5) + 0x08ACC480u;
    ARG(0) = 2;
    c->r[6] = 0;
    *W(c->r[29] + 32) = c->r[31];
    c->r[8] = 1; c->r[31] = 0x088CE704u; f_0880AEA8(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (bytes, text): six bytes written as twelve hex digits by 0x088DE3D4 (each nibble through a stack
 * byte), then a terminating zero (s0..s5 kept, 0x30 frame). */
SFA_FUNC(088DE3F8, hex_six_bytes) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 20) = c->r[16];
    *W(c->r[29] + 24) = c->r[17];
    *W(c->r[29] + 28) = c->r[18];
    *W(c->r[29] + 32) = c->r[19];
    *W(c->r[29] + 36) = c->r[20];
    c->r[20] = 0;
    c->r[19] = c->r[29] + 0x10;
    c->r[18] = c->r[29] + 0x11;
    c->r[17] = ARG(0);
    c->r[16] = c->r[5];
    *W(c->r[29] + 40) = c->r[21];
    *W(c->r[29] + 44) = c->r[31];
    do {
        c->r[21] = c->r[17] + c->r[20];
        ARG(0) = *B(c->r[21]);
        c->r[5] = c->r[19];
        ARG(0) = (uint32_t)((int32_t)ARG(0) >> 4) & 0xFF; c->r[31] = 0x088DE444u; f_088DE3D4(c);
        ARG(0) = *B(c->r[21]);
        c->r[5] = c->r[18];
        ARG(0) &= 0xF; c->r[31] = 0x088DE454u; f_088DE3D4(c);
        ARG(0) = (uint32_t)S8(c->r[29] + 16);
        c->r[5] = c->r[16] + 1;
        *B(c->r[16]) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[29] + 17);
        c->r[20] += 1;
        *B(c->r[5]) = (uint8_t)ARG(0);
        ARG(0) = (int32_t)c->r[20] < 6;
        c->r[16] = c->r[5] + 1;
    } while (ARG(0) != 0);
    *B(c->r[16]) = 0;
    for (int k = 0; k < 6; k++) c->r[16 + k] = *W(c->r[29] + 20 + 4 * k);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

/* (the tail of a fighter step; s0 the fighter, s1 a step byte): 0x0887C408 (fighter, +337, 0x209),
 * 0x0886CA2C (fighter, 6), 0x08837098, +108 and a push from the pair for its +194 at 0x08A454F4, +96
 * (halved when bit 7 of +78 is set) pushed further its way (by facing when still), the step byte = 3
 * and 0x088616EC (fighter, 0xE); then the caller's s0, s1 and ra back and its 0x20 frame gone. */
SFA_FUNC(088F3D1C, step_tail_c408_209_push) {
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    ARG(0) = c->r[16];
    c->r[6] = 0x209; c->r[31] = 0x088F3D2Cu; f_0887C408(c);
    ARG(0) = c->r[16];
    c->r[5] = 6; c->r[31] = 0x088F3D38u; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x088F3D40u; f_08837098(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194) << 3;
    c->r[5] = 0x08A454F4u;
    ARG(0) += c->r[5];
    c->r[5] = *W(ARG(0) + 4);
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    *W(c->r[16] + 108) = c->r[5];
    c->r[5] = *W(ARG(0));
    ARG(0) = *W(c->r[16] + 96);
    if ((int32_t)c->r[6] < 0) {
        ARG(0) = (uint32_t)((int32_t)ARG(0) >> 1);
        *W(c->r[16] + 96) = ARG(0);
    }
    int neg;
    if (ARG(0) == 0) {
        c->r[6] = *B(c->r[16] + 11);
        neg = c->r[6] == 0;
    } else {
        neg = (int32_t)ARG(0) < 0;
    }
    if (neg) c->r[5] = 0 - c->r[5];
    ARG(0) += c->r[5];
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = 3;
    *B(c->r[17]) = 3;
    ARG(0) = c->r[16];
    c->r[5] = 0xE; c->r[31] = 0x088F3DBCu; f_088616EC(c);
    tail_s0_s1(c);
}

/* (fighter): +82 two down and it shakes about its spot (+18, +22) by the byte pair for +82's low four
 * bits in the table; once +82 is zero step 1, 0, 0, 0 (+4..+7), it is back on the spot and 0x0886163C
 * (fighter, 0); until then 0x08861848 (0x20 frame). Three copies. */
static void shake_about_163c_0_at(Cpu *c, uint32_t spot, uint32_t table, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[6] = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[6] + 82) - 2;
    *H(c->r[6] + 82) = (uint16_t)ARG(0);
    c->r[7] = (uint32_t)S16(c->r[6] + 82);
    c->r[8] = table;
    c->r[5] = c->r[6] + spot;
    ARG(0) = (c->r[7] & 0xF) + c->r[8];
    c->r[9] = (uint32_t)S16(c->r[5] + 2);
    c->r[8] = c->r[9] + (uint32_t)S8(ARG(0) + 1);
    *H(c->r[6] + 22) = (uint16_t)c->r[8];
    c->r[8] = (uint32_t)S16(c->r[5]);
    c->r[9] = (uint32_t)S8(ARG(0));
    ARG(0) = c->r[6];
    c->r[8] += c->r[9];
    *W(c->r[29] + 16) = c->r[31];
    *H(c->r[6] + 18) = (uint16_t)c->r[8];
    if (c->r[7] != 0) { c->r[31] = b[0]; f_08861848(c); frame_out(c); return; }
    c->r[6] = ARG(0);
    ARG(0) = 1;
    *B(c->r[6] + 4) = 1;
    *B(c->r[6] + 5) = 0;
    *B(c->r[6] + 6) = 0;
    *B(c->r[6] + 7) = 0;
    c->r[7] = (uint32_t)S16(c->r[5]);
    ARG(0) = c->r[6];
    *H(c->r[6] + 18) = (uint16_t)c->r[7];
    c->r[7] = (uint32_t)S16(c->r[5] + 2);
    c->r[5] = 0;
    *H(c->r[6] + 22) = (uint16_t)c->r[7]; c->r[31] = b[1]; f_0886163C(c);
    frame_out(c);
}
SFA_FUNC(088F68AC, shake_about_334_163c_0) {
    static const uint32_t b[2] = { 0x088F694Cu, 0x088F6938u };
    shake_about_163c_0_at(c, 0x334, 0x08A49604u, b);
}
SFA_FUNC(089620D4, shake_about_3b0_163c_0) {
    static const uint32_t b[2] = { 0x08962174u, 0x08962160u };
    shake_about_163c_0_at(c, 0x3B0, 0x08A8A804u, b);
}
SFA_FUNC(089A9CBC, shake_about_334_163c_0_b) {
    static const uint32_t b[2] = { 0x089A9D5Cu, 0x089A9D48u };
    shake_about_163c_0_at(c, 0x334, 0x08AA29E0u, b);
}

/* (fighter): 0x08861848 while its +77 is set; else in the air (+73 = 1), y (+20) by +100, x (+16) by +96
 * and +100 by +108, and once y (+22) is down to its floor (+132) +7 = 3, it stands on it, +235 and +73
 * cleared and 0x08861674 (fighter, 0x20); until then 0x08861848 (0x20 frame). Two copies. */
static void arc_land_1674_20_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = b[0]; f_08861848(c); frame_out(c); return; }
    c->r[5] = *W(ARG(0) + 20);
    c->r[6] = *W(ARG(0) + 16);
    c->r[7] = *W(ARG(0) + 100);
    c->r[8] = 1;
    c->r[9] = *W(ARG(0) + 96);
    *B(ARG(0) + 73) = 1;
    c->r[5] += c->r[7];
    c->r[6] += c->r[9];
    *W(ARG(0) + 20) = c->r[5];
    *W(ARG(0) + 16) = c->r[6];
    c->r[6] = *W(ARG(0) + 108);
    c->r[5] = (uint32_t)S16(ARG(0) + 132);
    c->r[6] = c->r[7] + c->r[6];
    c->r[7] = (uint32_t)S16(ARG(0) + 22);
    *W(ARG(0) + 100) = c->r[6];
    c->r[6] = (int32_t)c->r[5] < (int32_t)c->r[7];
    int above = c->r[6] != 0;
    c->r[6] = 3;
    if (above) { c->r[31] = b[1]; f_08861848(c); frame_out(c); return; }
    *B(ARG(0) + 7) = 3;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    c->r[5] = 0;
    *B(ARG(0) + 235) = 0;
    *B(ARG(0) + 73) = 0;
    *H(ARG(0) + 20) = 0;
    c->r[5] = 0x20; c->r[31] = b[2]; f_08861674(c);
    frame_out(c);
}
SFA_FUNC(088F6DC0, arc_land_1674_20) {
    static const uint32_t b[3] = { 0x088F6E68u, 0x088F6E54u, 0x088F6E40u };
    arc_land_1674_20_at(c, b);
}
SFA_FUNC(089AA1D0, arc_land_1674_20_b) {
    static const uint32_t b[3] = { 0x089AA278u, 0x089AA264u, 0x089AA250u };
    arc_land_1674_20_at(c, b);
}

void f_08863114(Cpu *c); void f_0887C614(Cpu *c); void f_0886DEC8(Cpu *c); void f_0886DDCC(Cpu *c);
void f_0886B144(Cpu *c);

/* (fighter): +82 one down; once below zero +7 one up, it turns round (+11), its opponent's (+92) +698
 * = 1, in the air (+73 = 1), 0x0886B144 (fighter, 0x44), its speeds set (+96 0x18000, -0x18000 facing
 * right, +104 0, +100 0x50000, +108 -0x5000) and 0x0886163C (fighter, 0x30) (s0 kept, 0x20 frame). */
SFA_FUNC(08915D7C, count_82_turn_leap_163c_30) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    c->r[6] = ARG(0) - 1;
    c->r[5] = c->r[6] << 16;
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    *H(c->r[16] + 82) = (uint16_t)c->r[6];
    if ((int32_t)c->r[5] >= 0) { frame_s0_out(c); return; }
    c->r[5] = *B(c->r[16] + 7) + 1u;
    c->r[6] = *B(c->r[16] + 11);
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = c->r[6] ^ 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    c->r[5] = 1;
    *B(ARG(0) + 698) = 1;
    *B(c->r[16] + 73) = 1;
    ARG(0) = c->r[16];
    c->r[5] = 0x44; c->r[31] = 0x08915DD8u; f_0886B144(c);
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = c->r[5] != 0 ? 0xFFFE8000u : 0x18000u;
    *W(c->r[16] + 96) = ARG(0);
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0x50000;
    c->r[5] = 0xFFFFB000u;
    *W(c->r[16] + 100) = 0x50000;
    *W(c->r[16] + 108) = 0xFFFFB000u;
    ARG(0) = c->r[16];
    c->r[5] = 0x30; c->r[31] = 0x08915E14u; f_0886163C(c);
    frame_s0_out(c);
}

/* (obj): three countdowns: +94 (from 0x13: +104 turned round and +9 flipped by 3), +95 (from 0x1F: +108
 * turned round) and +73 (from 0x27: +9 flipped by 3) (leaf). */
SFA_FUNC(0891E9E0, three_countdowns_flip) {
    c->r[5] = ARG(0) + 0x5C;
    c->r[6] = (uint32_t)S8(c->r[5] + 2) - 1;
    c->r[7] = c->r[6] << 24;
    *B(c->r[5] + 2) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)((int32_t)c->r[7] >> 24);
    int keep = (int32_t)c->r[6] >= 0;
    c->r[6] = 0x13;
    if (!keep) {
        *B(c->r[5] + 2) = 0x13;
        c->r[6] = *W(ARG(0) + 104);
        c->r[7] = *B(ARG(0) + 9);
        c->r[6] = 0 - c->r[6];
        *W(ARG(0) + 104) = c->r[6];
        c->r[6] = c->r[7] ^ 3;
        *B(ARG(0) + 9) = (uint8_t)c->r[6];
    }
    c->r[6] = (uint32_t)S8(c->r[5] + 3) - 1;
    c->r[7] = c->r[6] << 24;
    *B(c->r[5] + 3) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)((int32_t)c->r[7] >> 24);
    keep = (int32_t)c->r[6] >= 0;
    c->r[6] = 0x1F;
    if (!keep) {
        *B(c->r[5] + 3) = 0x1F;
        c->r[5] = 0 - *W(ARG(0) + 108);
        *W(ARG(0) + 108) = c->r[5];
    }
    c->r[5] = (uint32_t)S8(ARG(0) + 73) - 1;
    c->r[6] = c->r[5] << 24;
    *B(ARG(0) + 73) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 24);
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(ARG(0) + 9);
        c->r[6] = 0x27;
        *B(ARG(0) + 73) = 0x27;
        c->r[5] ^= 3;
        *B(ARG(0) + 9) = (uint8_t)c->r[5];
    }
}

/* (fighter): until bit 7 of its +75 is set 0x08861848 and x (+16) by +96 while +77 is set; then +7 = 2,
 * on the ground (+73 clear), +82 = 0x48, it faces its +697 (+11), 0x0886CA2C (fighter, 5), 0x088616EC
 * (fighter, 0x14, or 0x30 with +235 = 1 when +386 is -1) and 0x0886E3CC (fighter, 6, 0x38) (s0 kept,
 * 0x20 frame). */
SFA_FUNC(0892C0DC, by_75_ca2c_16ec_e3cc_6_38) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0892C164u; f_08861848(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) {
            ARG(0) = *W(c->r[16] + 16);
            c->r[5] = *W(c->r[16] + 96);
            ARG(0) += c->r[5];
            *W(c->r[16] + 16) = ARG(0);
        }
        frame_s0_out(c);
        return;
    }
    ARG(0) = 2;
    *B(c->r[16] + 7) = 2;
    *B(c->r[16] + 73) = 0;
    ARG(0) = 0x48;
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *H(c->r[16] + 82) = 0x48;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    ARG(0) = c->r[16];
    c->r[5] = 5; c->r[31] = 0x0892C11Cu; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 386);
    c->r[6] = 0xFFFFFFFFu;
    int other = c->r[5] != c->r[6];
    ARG(0) = 0x14;
    if (!other) {
        ARG(0) = 1;
        *B(c->r[16] + 235) = 1;
        ARG(0) = 0x30;
    }
    c->r[5] = ARG(0) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x0892C144u; f_088616EC(c);
    ARG(0) = c->r[16];
    c->r[5] = 6;
    c->r[6] = 0x38; c->r[31] = 0x0892C154u; f_0886E3CC(c);
    frame_s0_out(c);
}

/* (fighter): x (+16) by +96, y (+20) by +100, +96 by +104 and +100 by +108; once y (+22) is down to its
 * floor (+132) +7 = 3, it stands on it, +262 and +73 cleared, 0x0887C614, +696 = 1 and 0x088616EC
 * (fighter, 0x10); until then 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0892CC3C, arc_land_c614_696_16ec_10) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 16);
    c->r[5] = *W(c->r[16] + 96);
    c->r[6] = *W(c->r[16] + 20);
    c->r[7] = *W(c->r[16] + 100);
    c->r[8] = *W(c->r[16] + 104);
    ARG(0) += c->r[5];
    *W(c->r[16] + 16) = ARG(0);
    ARG(0) = c->r[6] + c->r[7];
    c->r[5] += c->r[8];
    *W(c->r[16] + 20) = ARG(0);
    *W(c->r[16] + 96) = c->r[5];
    ARG(0) = *W(c->r[16] + 108);
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    ARG(0) = c->r[7] + ARG(0);
    *W(c->r[16] + 100) = ARG(0);
    c->r[6] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = c->r[5];
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[6];
    *W(c->r[29] + 20) = c->r[31];
    int above = c->r[5] != 0;
    c->r[5] = 3;
    if (above) { ARG(0) = c->r[16]; c->r[31] = 0x0892CCD8u; f_08861848(c); frame_s0_out(c); return; }
    *B(c->r[16] + 7) = 3;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *B(c->r[16] + 262) = 0;
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x0892CCB4u; f_0887C614(c);
    ARG(0) = 1;
    *B(c->r[16] + 696) = 1;
    ARG(0) = c->r[16];
    c->r[5] = 0x10; c->r[31] = 0x0892CCC8u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter, step, n): +235 = 1, +7 = 1, it faces its +697 (+11), 0x08863114 and 0x0886CA2C (fighter,
 * +194); then the step, one more when n is below its +508 (with +373 set, or +386 not above zero) or
 * (with +373 clear and +386 above zero) bit 0 of +290 is clear (s0..s2 kept, 0x20 frame). */
SFA_FUNC(0892FB60, start_step_by_508_290) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[18];
    c->r[16] = ARG(0);
    c->r[18] = c->r[5] & 0xFFFF;
    ARG(0) = 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
    *B(c->r[16] + 7) = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0892FBA0u; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x0892FBACu; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    int by290 = 0;
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 386);
        by290 = (int32_t)ARG(0) > 0;
    }
    if (by290) {
        ARG(0) = *H(c->r[16] + 290) & 1;
        if (ARG(0) == 0) c->r[18] = (c->r[18] + 1) & 0xFFFF;
    } else {
        ARG(0) = (uint32_t)S16(c->r[16] + 508);
        ARG(0) = (int32_t)c->r[17] < (int32_t)ARG(0);
        if (ARG(0) != 0) c->r[18] = (c->r[18] + 1) & 0xFFFF;
    }
    c->r[2] = c->r[18];
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): the handler for its +7 from the list at 0x08A6DC70 (+192 at 2), 0x08A6DC58 (+193 set) or
 * 0x08A6DC34, then 0x0886DEC8 with +76 set, else 0x0886DDCC (s0 kept, 0x20 frame). */
SFA_FUNC(08932264, handler_by_192_193_dec8_ddcc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 192);
    ARG(0) = *B(c->r[16] + 7);
    c->r[6] = 2;
    *W(c->r[29] + 20) = c->r[31];
    int two = c->r[5] == c->r[6];
    ARG(0) <<= 2;
    uint32_t list, ra;
    if (two) { list = 0x08A6DC70u; ra = 0x089322E8u; }
    else {
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
        if (c->r[5] != 0) { list = 0x08A6DC58u; ra = 0x089322C8u; }
        else { list = 0x08A6DC34u; ra = 0x089322ACu; }
    }
    c->r[5] = *W(ARG(0) + list);
    ARG(0) = c->r[16]; c->r[31] = ra; rt_call_indirect(c, c->r[5]);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x089322FCu; f_0886DEC8(c); }
    else { ARG(0) = c->r[16]; c->r[31] = 0x0893230Cu; f_0886DDCC(c); }
    frame_s0_out(c);
}

void f_0886B164(Cpu *c); void f_0887E560(Cpu *c); void f_08828C04(Cpu *c); void f_0886BF84(Cpu *c);

/* (fighter): +7 one up, it faces its +697 (+11), +235 = 1, 0x08863114, 0x0886CA2C (fighter, +194), and
 * with +193 set at +194 = 2, +7 = 2 and its push set (+96 0xA0000 facing right, else -0xA0000, +104 the
 * other way 0xC000); then 0x08861674 (fighter, +194 + 0xC, or + 0xF with +193 set) (s0 kept, 0x20
 * frame). */
SFA_FUNC(08934B04, face_ca2c_push_1674_by_193) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08934B38u; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x08934B44u; f_0886CA2C(c);
    c->r[6] = (uint32_t)S8(c->r[16] + 193);
    ARG(0) = 0xC;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    if (c->r[6] != 0) {
        c->r[6] = 2;
        int two = c->r[5] == c->r[6];
        ARG(0) = 0xF;
        if (two) {
            c->r[6] = 2;
            c->r[7] = *B(c->r[16] + 11);
            *B(c->r[16] + 7) = 2;
            if (c->r[7] != 0) {
                *W(c->r[16] + 96) = 0xA0000;
                c->r[6] = 0xFFFF4000u;
                *W(c->r[16] + 104) = 0xFFFF4000u;
            } else {
                c->r[6] = 0xFFF60000u;
                c->r[7] = 0xC000;
                *W(c->r[16] + 96) = 0xFFF60000u;
                *W(c->r[16] + 104) = 0xC000;
            }
        }
    }
    c->r[5] = (ARG(0) + c->r[5]) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x08934BA8u; f_08861674(c);
    frame_s0_out(c);
}

/* (fighter): +7 = 1, +955 = -1, 0x0886CA2C (fighter, +194); then from a +508 of 87, +7 = 2, 0x08861674
 * (fighter, +194 + 9) and +955 cleared; before that 0x08861674 (fighter, +194 + 0x21 with +386 at -1,
 * else + 0x49) (s0..s2 kept, 0x20 frame). */
SFA_FUNC(0893C624, start_by_508_1674) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *B(c->r[16] + 7) = 1;
    c->r[18] = 0xFFFFFFFFu;
    c->r[17] = c->r[16] + 0x3B8;
    *B(c->r[17] + 3) = 0xFF;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0893C65Cu; f_0886CA2C(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 508) & 0xFFFF;
    c->r[5] = (int32_t)c->r[5] < 87;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    if (c->r[5] == 0) {
        c->r[5] = 2;
        ARG(0) += 9;
        *B(c->r[16] + 7) = 2;
        c->r[5] = ARG(0) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x0893C688u; f_08861674(c);
        *B(c->r[17] + 3) = 0;
    } else {
        c->r[5] = (uint32_t)S8(c->r[16] + 386);
        int neg = c->r[5] == c->r[18];
        c->r[5] = ARG(0) + 0x21;
        if (neg) {
            c->r[5] &= 0xFFFF;
            ARG(0) = c->r[16]; c->r[31] = 0x0893C6C0u; f_08861674(c);
        } else {
            c->r[5] = (ARG(0) + 0x49) & 0xFFFF;
            ARG(0) = c->r[16]; c->r[31] = 0x0893C6ACu; f_08861674(c);
        }
    }
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): +83 one down; until below zero 0x08861848; then +237 cleared, +7 one up, 0x0886E294, +573
 * the byte at 0x08A744F0 for its answer (for +194 with +81 clear), +78 = 0x16 and 0x088616EC (fighter,
 * +194 + 0x1A) (s0 kept, 0x20 frame). */
SFA_FUNC(0893ED78, count_83_e294_573_16ec) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x53;
    c->r[6] = (uint32_t)S8(c->r[5]);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] - 1;
    c->r[6] = ARG(0) << 24;
    *B(c->r[5]) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x0893EE14u; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 237) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x0893EDC4u; f_0886E294(c);
    c->r[6] = (uint32_t)S8(c->r[16] + 81);
    c->r[5] = c->r[2];
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    if (c->r[6] == 0) c->r[5] = ARG(0);
    c->r[6] = 0x08A744F0u;
    c->r[5] = (uint32_t)S8(c->r[5] + c->r[6]);
    c->r[6] = 0x16;
    *B(c->r[16] + 573) = (uint8_t)c->r[5];
    c->r[5] = ARG(0) + 0x1A;
    *B(c->r[16] + 78) = 0x16;
    c->r[5] &= 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x0893EE04u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): 0x0886E3CC (its opponent (+92), 9, 8) and (fighter, 9, 0xC), +7 one up, the opponent's +698
 * = 1, 0x0887DD30 (fighter, 6), 0x0886B164 (fighter, the byte for +194 at 0x08A74530), in the air (+73
 * = 1) and its speeds set (+96 0x24000, +100 0x60000, +104 -0x500, +108 -0x3000) (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(0893F458, e3cc_pair_dd30_b164_leap) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = 9;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[6] = 8; c->r[31] = 0x0893F47Cu; f_0886E3CC(c);
    ARG(0) = c->r[16];
    c->r[5] = 9;
    c->r[6] = 0xC; c->r[31] = 0x0893F48Cu; f_0886E3CC(c);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = *W(c->r[16] + 92);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[17] = 1;
    *B(c->r[5] + 698) = 1;
    ARG(0) = c->r[16];
    c->r[5] = 6; c->r[31] = 0x0893F4B0u; f_0887DD30(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0x08A74530u;
    ARG(0) += c->r[5];
    c->r[5] = (uint32_t)S8(ARG(0));
    ARG(0) = c->r[16]; c->r[31] = 0x0893F4CCu; f_0886B164(c);
    *B(c->r[16] + 73) = 1;
    *W(c->r[16] + 96) = 0x24000;
    ARG(0) = 0x60000;
    c->r[5] = 0xFFFFFB00u;
    *W(c->r[16] + 100) = 0x60000;
    ARG(0) = 0xFFFFD000u;
    *W(c->r[16] + 104) = 0xFFFFFB00u;
    *W(c->r[16] + 108) = 0xFFFFD000u;
    tail_s0_s1(c);
}

/* (fighter): 0x08861848; at +77 = 1, +77 cleared, 0x0886B68C (fighter, +194 + 0x52), the round's byte at
 * 0x092E124B = 0x3C, 0x0887E560 and 0x0886E3CC (fighter, 8, 0x10) and (its opponent (+92), 8, 0x10); at
 * +77 = 2, +7 = 3, +77 cleared and x (+18) 0x3C back from the way it faces (+11); then 0x0886DDCC (s0
 * kept, 0x20 frame). */
SFA_FUNC(089449F8, after_1848_by_77_1_2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x08944A0Cu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 1;
    if (ARG(0) != 0) {
        int one = ARG(0) == c->r[5];
        c->r[5] = 2;
        if (one) {
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            ARG(0) = c->r[16];
            c->r[5] += 0x52; c->r[31] = 0x08944A30u; f_0886B68C(c);
            c->r[5] = 0x092E1228u;
            *B(c->r[16] + 77) = 0;
            ARG(0) = 0x3C;
            *B(c->r[5] + 35) = 0x3C;
            ARG(0) = c->r[16]; c->r[31] = 0x08944A4Cu; f_0887E560(c);
            ARG(0) = c->r[16];
            c->r[5] = 8;
            c->r[6] = 0x10; c->r[31] = 0x08944A5Cu; f_0886E3CC(c);
            ARG(0) = *W(c->r[16] + 92);
            c->r[5] = 8;
            c->r[6] = 0x10; c->r[31] = 0x08944A6Cu; f_0886E3CC(c);
        } else {
            int two = ARG(0) == c->r[5];
            ARG(0) = 3;
            if (two) {
                *B(c->r[16] + 7) = 3;
                *B(c->r[16] + 77) = 0;
                c->r[5] = *B(c->r[16] + 11);
                ARG(0) = c->r[5] != 0 ? 0xFFFFFFC4u : 0x3Cu;
                c->r[5] = (uint32_t)S16(c->r[16] + 18);
                ARG(0) = c->r[5] - ARG(0);
                *H(c->r[16] + 18) = (uint16_t)ARG(0);
            }
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08944AA8u; f_0886DDCC(c);
    frame_s0_out(c);
}

/* The same as 0x089AAA18 with +236 = 9 and +235 = 1 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0894FB04, try_bf84_step_1_0_7_8c04_b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 251);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 254);
        if (ARG(0) == 0) { c->r[2] = 0; tail_s0_s1(c); return; }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0894FB38u; f_0886BF84(c);
    int go = c->r[2] != 0;
    ARG(0) = 1;
    if (go) {
        *B(c->r[16] + 4) = 1;
        ARG(0) = 7;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 7;
        ARG(0) = 9;
        *B(c->r[16] + 7) = 0;
        *B(c->r[16] + 236) = 9;
        c->r[5] = 1;
        ARG(0) = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 235) = 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        c->r[17] = 1;
        ARG(0) = c->r[16]; c->r[31] = 0x0894FB98u; f_08828C04(c);
    }
    c->r[2] = c->r[17];
    tail_s0_s1(c);
}

void f_08961448(Cpu *c); void f_08864740(Cpu *c); void f_088219B0(Cpu *c);

/* (fighter): +7 = 1, +262 = 1, 0x0886CA2C (fighter, +194 + 5), 0x08837098, its speeds the four words
 * for +194 at 0x08A7E7E0 (+96, +104, +100, +108), in the air (+73 = 1) and 0x088616EC (fighter, +194 *
 * 2 + 0x29) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08950528, start_leap_by_194_e7e0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 7) = 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 262) = 1;
    c->r[5] += 5;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0895055Cu; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08950564u; f_08837098(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = ARG(0) << 4;
    c->r[5] = c->r[6] + 0x08A7E7E0u;
    *W(c->r[16] + 96) = *W(c->r[5]);
    *W(c->r[16] + 104) = *W(c->r[5] + 4);
    c->r[6] = *W(c->r[5] + 8);
    c->r[5] += 12;
    *W(c->r[16] + 100) = c->r[6];
    c->r[5] = *W(c->r[5]);
    ARG(0) <<= 1;
    *W(c->r[16] + 108) = c->r[5];
    c->r[5] = ARG(0) + 0x29;
    *B(c->r[16] + 73) = 1;
    c->r[5] &= 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x089505C0u; f_088616EC(c);
    tail_s0_s1(c);
}

/* The same as 0x089AAA18 with +236 = 7 and +235 = 1 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08953968, try_bf84_step_1_0_7_8c04_c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 251);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 254);
        if (ARG(0) == 0) { c->r[2] = 0; tail_s0_s1(c); return; }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0895399Cu; f_0886BF84(c);
    int go = c->r[2] != 0;
    ARG(0) = 1;
    if (go) {
        *B(c->r[16] + 4) = 1;
        ARG(0) = 7;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 7;
        *B(c->r[16] + 7) = 0;
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 236) = 7;
        ARG(0) = 1;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        *B(c->r[16] + 235) = 1;
        c->r[17] = 1;
        ARG(0) = c->r[16]; c->r[31] = 0x089539FCu; f_08828C04(c);
    }
    c->r[2] = c->r[17];
    tail_s0_s1(c);
}

/* (fighter): 0x08861848 unless its +77 is 2; then 0x08961448, and when that answers below zero and y
 * (+22) is down to its floor (+132), it stands on it, +196 one up, +73 cleared, 0x0886B68C (fighter,
 * 0x5B), 0x0886E3CC (fighter, 9, 0x10) and (its opponent (+92), 9, 0x10), +74 = 1 and 0x08861848; then
 * 0x0886DDCC (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0895DF54, by_1448_land_b68c_5b_e3cc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != c->r[6]) { ARG(0) = c->r[16]; c->r[31] = 0x0895DF80u; f_08861848(c); }
    ARG(0) = c->r[16]; c->r[31] = 0x0895DF88u; f_08961448(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] == 0) {
            c->r[5] = (uint32_t)S8(c->r[16] + 196);
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            ARG(0) = c->r[5] + 1;
            *B(c->r[16] + 196) = (uint8_t)ARG(0);
            *H(c->r[16] + 20) = 0;
            *B(c->r[16] + 73) = 0;
            ARG(0) = c->r[16];
            c->r[5] = 0x5B; c->r[31] = 0x0895DFC8u; f_0886B68C(c);
            ARG(0) = c->r[16];
            c->r[5] = 9;
            c->r[6] = 0x10; c->r[31] = 0x0895DFD8u; f_0886E3CC(c);
            ARG(0) = c->r[17];
            c->r[5] = 9;
            c->r[6] = 0x10; c->r[31] = 0x0895DFE8u; f_0886E3CC(c);
            ARG(0) = 1;
            *B(c->r[16] + 74) = 1;
            ARG(0) = c->r[16]; c->r[31] = 0x0895DFF8u; f_08861848(c);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0895E000u; f_0886DDCC(c);
    tail_s0_s1(c);
}

/* (obj): with the round's byte at 0x092E124D clear, while its owner (+88) is at step 1, 0, 8 (+4..+6)
 * 0x088219B0 and it sits 0x20 ahead of the owner's x (+18, behind with its +78 set); once the owner
 * leaves that step +5 cleared and +4 one up (returning at once); then 0x08821424 (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(089664E4, follow_owner_at_108_1424) {
    c->r[29] -= 0x20;
    c->r[5] = 0x092E0000u;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 88);
    c->r[5] = (uint32_t)S8(0x092E124Du);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        int at = 0;
        ARG(0) = *B(c->r[17] + 4);
        c->r[5] = 1;
        if (ARG(0) == c->r[5]) {
            ARG(0) = *B(c->r[17] + 5);
            if (ARG(0) == 0) {
                ARG(0) = *B(c->r[17] + 6);
                c->r[5] = 8;
                at = ARG(0) == c->r[5];
            }
        }
        if (!at) {
            ARG(0) = *B(c->r[16] + 4);
            *B(c->r[16] + 5) = 0;
            ARG(0) += 1;
            *B(c->r[16] + 4) = (uint8_t)ARG(0);
            tail_s0_s1(c);
            return;
        }
        ARG(0) = c->r[16]; c->r[31] = 0x08966540u; f_088219B0(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 78);
        c->r[17] = (uint32_t)S16(c->r[17] + 18);
        ARG(0) = c->r[17] + (ARG(0) != 0 ? 0xFFFFFFE0u : 0x20u);
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08966588u; f_08821424(c);
    tail_s0_s1(c);
}

/* (fighter): 0x08861848; then once bit 7 of its +75 is set, at +194 = 2 +123 cleared, +7 one up, +96 =
 * 0xA0000, +104 = -0xB000 and 0x088616EC (fighter, 0x27), else 0x08864740 (s0 kept, 0x20 frame). The
 * original's +77 test can never pass, so its x nudge never runs. */
SFA_FUNC(08968010, after_1848_by_75_194_16ec_27) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x08968024u; f_08861848(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 77);
    ARG(0) = 2;
    c->r[5] = c->r[5] < 1u;
    if (c->r[5] == ARG(0)) {
        c->r[6] = *B(c->r[16] + 11);
        *B(c->r[16] + 77) = 0;
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        c->r[5] += c->r[6] != 0 ? 0x10u : 0xFFFFFFF0u;
        *H(c->r[16] + 18) = (uint16_t)c->r[5];
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        if (c->r[5] == ARG(0)) {
            ARG(0) = *B(c->r[16] + 7);
            *B(c->r[16] + 123) = 0;
            ARG(0) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *W(c->r[16] + 96) = 0xA0000;
            ARG(0) = 0xFFFF5000u;
            *W(c->r[16] + 104) = 0xFFFF5000u;
            ARG(0) = c->r[16];
            c->r[5] = 0x27; c->r[31] = 0x089680B0u; f_088616EC(c);
        } else {
            ARG(0) = c->r[16]; c->r[31] = 0x0896807Cu; f_08864740(c);
        }
    }
    frame_s0_out(c);
}

void f_08971D6C(Cpu *c); void f_088215C4(Cpu *c); void f_08987D2C(Cpu *c); void f_08987D68(Cpu *c);
void f_08987D8C(Cpu *c); void f_089880E4(Cpu *c);

/* (obj): 0x08971D6C; once y (+22) is down to its floor (+132, as unsigned halves), +5 one up, it stands
 * on it, +104 and +96 cleared, +100 a quarter of itself turned round and 0x0882196C (obj, the script for
 * its +82 at 0x08A8CA14); before that 0x088219B0; then 0x088215C4 (s0 kept, 0x20 frame). */
SFA_FUNC(08970F68, d6c_land_by_82_196c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x08970F7Cu; f_08971D6C(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) & 0xFFFF;
    c->r[5] &= 0xFFFF;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08971000u; f_088219B0(c);
    } else {
        c->r[5] = *B(c->r[16] + 5) + 1u;
        c->r[6] = *W(c->r[16] + 100);
        *B(c->r[16] + 5) = (uint8_t)c->r[5];
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        *W(c->r[16] + 104) = 0;
        ARG(0) = (uint32_t)((int32_t)c->r[6] >> 2);
        *W(c->r[16] + 96) = 0;
        ARG(0) = 0 - ARG(0);
        *W(c->r[16] + 100) = ARG(0);
        ARG(0) = (uint32_t)S8(c->r[16] + 0x52) << 2;
        c->r[5] = 0x08A8C90Cu;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0) + 264);
        ARG(0) = c->r[16]; c->r[31] = 0x08970FF0u; f_0882196C(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08971008u; f_088215C4(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848; when its +76 is clear, +237 cleared, +7 one up, 0x0886E294, +573 the byte for
 * +194 at 0x08A92684 and +96, +104 the pair for +194 at 0x08A92688 (facing right) or 0x08A926A0 (s0
 * kept, 0x20 frame). */
SFA_FUNC(0897DB3C, after_1848_e294_573_push) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x0897DB50u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 237) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x0897DB74u; f_0886E294(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 0x08A92684u;
        c->r[5] = (uint32_t)S8(ARG(0) + c->r[5]);
        c->r[6] = *B(c->r[16] + 11);
        ARG(0) <<= 3;
        *B(c->r[16] + 573) = (uint8_t)c->r[5];
        c->r[5] = c->r[6] != 0 ? 0x08A92688u : 0x08A926A0u;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        *W(c->r[16] + 96) = c->r[5];
        ARG(0) = *W(ARG(0) + 4);
        *W(c->r[16] + 104) = ARG(0);
    }
    frame_s0_out(c);
}

/* (fighter): with its +76 set, the push pair for it (0 when bit 7 is set) at 0x08A92704 (the index kept
 * at 0x08B03FE0) as +96 and +104, both inverted when it faces right (+11, through 0x08B03FE4 and
 * 0x08B03FE8) (leaf). */
SFA_FUNC(0897E4A4, push_by_76_2704) {
    c->r[8] = (uint32_t)S8(ARG(0) + 76);
    c->r[5] = 0x08A90000u;
    if (c->r[8] == 0) return;
    c->r[7] = 0;
    c->r[9] = c->r[8] & 0x80;
    c->r[5] = 0x08A92704u;
    c->r[6] = 0x08B00000u;
    if (c->r[9] == 0) c->r[7] = c->r[8];
    *W(0x08B03FE0u) = c->r[7];
    c->r[8] = c->r[7] << 1;
    c->r[7] = c->r[8] << 2;
    c->r[9] = *B(ARG(0) + 11);
    c->r[7] += c->r[5];
    c->r[7] = *W(c->r[7]);
    if (c->r[9] == 0) {
        *W(ARG(0) + 96) = c->r[7];
        c->r[6] = *W(0x08B03FE0u);
        c->r[6] = ((c->r[6] << 1) + 1) << 2;
        c->r[5] = *W(c->r[6] + c->r[5]);
        *W(ARG(0) + 104) = c->r[5];
        return;
    }
    c->r[6] = (c->r[8] + 1) << 2;
    c->r[8] = 0x08B00000u;
    *W(0x08B03FE4u) = c->r[7];
    c->r[5] = *W(c->r[6] + c->r[5]);
    c->r[6] = *W(0x08B03FE4u);
    c->r[7] = 0x08B00000u;
    *W(0x08B03FE8u) = c->r[5];
    c->r[5] = ~c->r[6];
    *W(ARG(0) + 96) = c->r[5];
    c->r[5] = ~*W(0x08B03FE8u);
    *W(ARG(0) + 104) = c->r[5];
}

/* (obj): its opponent's (+92) +824 cleared, at the opponent's spot (+18, +22) 0x40 up, +5 = 2, the
 * opponent's facing (+11), speeds set (+96 -0x40000, +104 0x500, +100 0xA0000, +108 -0x10000), and with
 * its x within 193 of 0x08821330's answer's (as an unsigned half) +96 0x40000 and +104 -0x500 (s0 kept,
 * 0x20 frame). */
SFA_FUNC(0898179C, launch_from_opponent_by_1330) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = ARG(0) + 0x334;
    *B(c->r[5] + 4) = 0;
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    *H(c->r[16] + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 22);
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = 2;
    *B(c->r[16] + 5) = 2;
    c->r[5] += 0x40;
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    c->r[5] = *B(ARG(0) + 11);
    c->r[6] = 0xFFFC0000u;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    c->r[5] = 0x500;
    *W(c->r[16] + 96) = 0xFFFC0000u;
    *W(c->r[16] + 104) = 0x500;
    *W(c->r[16] + 100) = 0xA0000;
    c->r[5] = 0xFFFF0000u;
    *W(c->r[29] + 20) = c->r[31];
    *W(c->r[16] + 108) = 0xFFFF0000u; c->r[31] = 0x08981808u; f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    c->r[5] = (uint32_t)S16(c->r[2] + 18);
    ARG(0) = (ARG(0) - c->r[5]) & 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < 193;
    int near = ARG(0) != 0;
    ARG(0) = 0x40000;
    if (near) {
        c->r[5] = 0xFFFFFB00u;
        *W(c->r[16] + 96) = 0x40000;
        *W(c->r[16] + 104) = 0xFFFFFB00u;
    }
    frame_s0_out(c);
}

/* (obj): unless its opponent's (+92) +824 is set, at the opponent's spot (+820, +822), +5 = 2, the
 * opponent's facing (+11), speeds set (+96 -0x40000, +104 0x500, +100 0xA0000, +108 -0x10000), and with
 * its x less than 193 past 0x08821330's answer's (for the opponent) +96 0x40000 and +104 -0x500 (s0
 * kept, 0x20 frame). */
SFA_FUNC(089818C8, launch_from_opponent_spot_by_1330) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 92);
    ARG(0) = c->r[5] + 0x334;
    c->r[6] = (uint32_t)S8(ARG(0) + 4);
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[6] != 0) { frame_s0_out(c); return; }
    c->r[6] = (uint32_t)S16(ARG(0));
    c->r[7] = 2;
    *H(c->r[16] + 18) = (uint16_t)c->r[6];
    ARG(0) = (uint32_t)S16(ARG(0) + 2);
    *B(c->r[16] + 5) = 2;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = *B(c->r[5] + 11);
    c->r[6] = 0xFFFC0000u;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    ARG(0) = 0x500;
    *W(c->r[16] + 96) = 0xFFFC0000u;
    *W(c->r[16] + 104) = 0x500;
    ARG(0) = 0xA0000;
    *W(c->r[16] + 100) = 0xA0000;
    ARG(0) = 0xFFFF0000u;
    *W(c->r[16] + 108) = 0xFFFF0000u;
    ARG(0) = c->r[5]; c->r[31] = 0x08981934u; f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    c->r[5] = (uint32_t)S16(c->r[2] + 18);
    ARG(0) = (uint32_t)((int32_t)((ARG(0) - c->r[5]) << 16) >> 16);
    ARG(0) = (int32_t)ARG(0) < 193;
    int near = ARG(0) != 0;
    ARG(0) = 0x40000;
    if (near) {
        c->r[5] = 0xFFFFFB00u;
        *W(c->r[16] + 96) = 0x40000;
        *W(c->r[16] + 104) = 0xFFFFFB00u;
    }
    frame_s0_out(c);
}

/* (the tail of an object step; a0 a count, s0 the obj, s1 its block, s2 a pick, s3 its owner): the block's
 * +6 = the count less one; with the obj's +3 not the owner's +338, 0x08987D2C; else by the owner's script
 * (+296) half at +10: zero clears the obj's +100; otherwise 0x08987D68 (obj, owner), +1 = 1 when the
 * pick's byte is set, and the setter (obj, the half for it in the pairs at 0x08A93D8C) when +100
 * differs; then the caller's s0..s4 and ra back and its 0x30 frame gone. Two copies. */
static void step_tail_by_script_10_at(Cpu *c, uint32_t half, uint32_t pick, void (*set)(Cpu *), const uint32_t *b) {
    ARG(0) -= 1;
    *B(c->r[17] + 6) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[16] + 3);
    c->r[5] = (uint32_t)S8(c->r[19] + 338);
    if (ARG(0) != c->r[5]) {
        ARG(0) = c->r[16]; c->r[31] = b[0]; f_08987D2C(c);
    } else {
        ARG(0) = *W(c->r[19] + 296);
        c->r[5] = *B(ARG(0) + 10);
        ARG(0) = *B(ARG(0) + 11);
        c->r[5] <<= 8;
        ARG(0) = c->r[5] | ARG(0);
        c->r[17] = c->r[16] + 0x60;
        if (ARG(0) == 0) {
            *H(c->r[17] + 4) = 0;
        } else {
            ARG(0) <<= 1;
            c->r[5] = 0x08A93D8Cu;
            ARG(0) += ARG(0);
            c->r[20] = c->r[18];
            ARG(0) += c->r[5];
            c->r[18] = *H(ARG(0) + half);
            ARG(0) = c->r[16];
            c->r[5] = c->r[19]; c->r[31] = b[1]; f_08987D68(c);
            ARG(0) = (uint32_t)S8(c->r[20] + pick);
            int none = ARG(0) == 0;
            ARG(0) = 1;
            if (!none) *B(c->r[16] + 1) = 1;
            ARG(0) = *H(c->r[17] + 4);
            int same = ARG(0) == c->r[18];
            ARG(0) = c->r[16];
            if (!same) { c->r[5] = c->r[18]; c->r[31] = b[2]; set(c); }
        }
    }
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}
SFA_FUNC(08987B18, step_tail_by_script_10) {
    static const uint32_t b[3] = { 0x08987B38u, 0x08987B88u, 0x08987BACu };
    step_tail_by_script_10_at(c, 0, 1, f_08987D8C, b);
}
SFA_FUNC(08987EF0, step_tail_by_script_10_b) {
    static const uint32_t b[3] = { 0x08987F10u, 0x08987F60u, 0x08987F84u };
    step_tail_by_script_10_at(c, 2, 0, f_089880E4, b);
}

void f_08861A38(Cpu *c); void f_08861BE8(Cpu *c); void f_08999370(Cpu *c); void f_08995134(Cpu *c);

/* (fighter): 0x08861848 while its +77 is clear; with +77 positive +77 cleared, +82 one down,
 * 0x0886E3CC (fighter, 9, 6) and (its opponent (+92), 9, 6), 0x0886B68C (fighter, 0x64) and 0x08861848;
 * with bit 7 of +77 set, once +82 is zero +7 one up and 0x088616EC (fighter, 0x28), else 0x08861848 (s0,
 * s1 kept, 0x20 frame). */
SFA_FUNC(0898C4C4, by_77_e3cc_pair_b68c_64) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0898C4ECu; f_08861848(c); tail_s0_s1(c); return; }
    c->r[5] = ARG(0) & 0x80;
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    if (c->r[5] == 0) {
        ARG(0) -= 1;
        *B(c->r[16] + 77) = 0;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 9;
        c->r[6] = 6; c->r[31] = 0x0898C51Cu; f_0886E3CC(c);
        ARG(0) = c->r[17];
        c->r[5] = 9;
        c->r[6] = 6; c->r[31] = 0x0898C52Cu; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x64; c->r[31] = 0x0898C538u; f_0886B68C(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0898C540u; f_08861848(c);
    } else if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0898C558u; f_08861848(c);
    } else {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x28; c->r[31] = 0x0898C574u; f_088616EC(c);
    }
    tail_s0_s1(c);
}

/* (attacker, fighter): once bit 7 of the fighter's +75 is set and the attacker's +78 with bit 1 set has
 * bit 7 set, the attacker's +196 one up, the fighter in the air (+73 = 1), its speeds set (+96 0x70000
 * and +104 0x1000 away from the attacker's facing (+11), +100 0x40000, +108 -0x6000) and 0x08861A38
 * (fighter, 0x64, 1); else 0x08861BE8 (fighter) (0x20 frame). Two copies. */
static void throw_by_78_1a38_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(c->r[5] + 75);
    *W(c->r[29] + 16) = c->r[31];
    int go = 0;
    if ((int32_t)c->r[6] < 0) {
        c->r[6] = (uint32_t)S8(ARG(0) + 78) | 2;
        c->r[7] = c->r[6] << 24;
        *B(ARG(0) + 78) = (uint8_t)c->r[6];
        c->r[6] = (uint32_t)((int32_t)c->r[7] >> 24);
        go = (int32_t)c->r[6] < 0;
    }
    if (!go) { ARG(0) = c->r[5]; c->r[31] = b[1]; f_08861BE8(c); frame_out(c); return; }
    c->r[6] = (uint32_t)S8(ARG(0) + 196) + 1;
    c->r[7] = 1;
    *B(ARG(0) + 196) = (uint8_t)c->r[6];
    *B(c->r[5] + 73) = 1;
    ARG(0) = *B(ARG(0) + 11);
    if (ARG(0) != 0) {
        ARG(0) = 0xFFF90000u;
        c->r[6] = 0xFFFFF000u;
    } else {
        ARG(0) = 0x70000;
        c->r[6] = 0x1000;
    }
    *W(c->r[5] + 96) = ARG(0);
    *W(c->r[5] + 104) = c->r[6];
    ARG(0) = 0x40000;
    c->r[6] = 0xFFFFA000u;
    *W(c->r[5] + 100) = 0x40000;
    *W(c->r[5] + 108) = 0xFFFFA000u;
    ARG(0) = c->r[5];
    c->r[5] = 0x64;
    c->r[6] = 1; c->r[31] = b[0]; f_08861A38(c);
    frame_out(c);
}
SFA_FUNC(08991218, throw_by_78_1a38) {
    static const uint32_t b[2] = { 0x089912A8u, 0x089912BCu };
    throw_by_78_1a38_at(c, b);
}
SFA_FUNC(08997770, throw_by_78_1a38_b) {
    static const uint32_t b[2] = { 0x08997800u, 0x08997814u };
    throw_by_78_1a38_at(c, b);
}

/* (fighter): 0x08999370; 0x08995134 when its +77 and +123 are both set; else +123 cleared, +82 one down
 * and at zero +7 one up and its speeds set (+96 the word for +194 at 0x08A988DC, +104 -0x3000, +100
 * 0x80000, +108 -0x6000); then 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(089962C8, after_9370_5134_or_count_82_leap) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x089962DCu; f_08999370(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 123);
        if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x089962FCu; f_08995134(c); frame_s0_out(c); return; }
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    *B(c->r[16] + 123) = 0;
    ARG(0) -= 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] << 2;
        c->r[5] = 0x08A988DCu;
        ARG(0) = *W(ARG(0) + c->r[5]);
        c->r[5] = 0xFFFFD000u;
        *W(c->r[16] + 96) = ARG(0);
        *W(c->r[16] + 104) = 0xFFFFD000u;
        ARG(0) = 0x80000;
        c->r[5] = 0xFFFFA000u;
        *W(c->r[16] + 100) = 0x80000;
        *W(c->r[16] + 108) = 0xFFFFA000u;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08996368u; f_08861848(c);
    frame_s0_out(c);
}

/* (obj): +96 and +104 cleared, +100 = -0x20000, +108 = -0x6000, then by the four bytes for its +78 at
 * 0x08A98B68: +9 the second, +82 the third, x (+18) moved by the fourth its way (+11), y (+22) 0xE0 up and
 * 0x0882196C (obj, the script for the first at 0x08A96F98) (0x20 frame). */
SFA_FUNC(08999754, setup_by_78_8b68_196c) {
    c->r[29] -= 0x20;
    *W(ARG(0) + 96) = 0;
    *W(ARG(0) + 104) = 0;
    c->r[5] = 0xFFFE0000u;
    c->r[6] = (uint32_t)S8(ARG(0) + 78);
    c->r[7] = 0xFFFFA000u;
    *W(ARG(0) + 100) = 0xFFFE0000u;
    *W(ARG(0) + 108) = 0xFFFFA000u;
    c->r[5] = 0x08A98B68u;
    c->r[7] = (c->r[6] << 2) + c->r[5];
    c->r[5] = (uint32_t)S8(c->r[7] + 1);
    *B(ARG(0) + 9) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S8(c->r[7] + 2);
    c->r[8] = *B(ARG(0) + 11);
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[6] = (uint32_t)S16(ARG(0) + 18);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (uint32_t)S8(c->r[7] + 3);
    c->r[5] = c->r[8] != 0 ? c->r[6] - c->r[5] : c->r[6] + c->r[5];
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 22) + 0xE0;
    c->r[6] = 0x08A90000u;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S8(c->r[7]);
    c->r[6] = 0x08A96F98u;
    c->r[5] = (c->r[5] << 2) + c->r[6];
    c->r[5] = *W(c->r[5]); c->r[31] = 0x089997ECu; f_0882196C(c);
    frame_out(c);
}

void f_0899CF4C(Cpu *c); void f_0886DB94(Cpu *c);

/* (fighter): 0x0899CF4C; when that answers below zero and y (+22) is down to its floor (+132) it stands
 * on it, +7 one up, +73 cleared, the round's byte at 0x092E124B = 0x30, 0x0886E3CC (its opponent (+92), 9,
 * 4) and (fighter, 9, 4), 0x0886B68C (fighter, 0x55) and 0x088616EC (fighter, 4); otherwise 0x08861848
 * (s0 kept, 0x20 frame). */
SFA_FUNC(0899CABC, by_cf4c_land_e3cc_pair_b68c_55) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x0899CAD0u; f_0899CF4C(c);
    if ((int32_t)c->r[2] >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x0899CAE0u; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0899CB6Cu; f_08861848(c); frame_s0_out(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[5] + 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[5] = 0x092E1228u;
    *B(c->r[16] + 73) = 0;
    ARG(0) = 0x30;
    *B(c->r[5] + 35) = 0x30;
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = 9;
    c->r[6] = 4; c->r[31] = 0x0899CB34u; f_0886E3CC(c);
    ARG(0) = c->r[16];
    c->r[5] = 9;
    c->r[6] = 4; c->r[31] = 0x0899CB44u; f_0886E3CC(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x55; c->r[31] = 0x0899CB50u; f_0886B68C(c);
    ARG(0) = c->r[16];
    c->r[5] = 4; c->r[31] = 0x0899CB5Cu; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): unless bit 7 of its +386 is set, with +251 set or +542 clear and 0x0886BF84 answering,
 * step 1, 0, 7, 0 (+4..+7), +236 = 0xD, it faces its +697 (+11), 0x0886DB94 and 1; otherwise 0 (s0, s1
 * kept, 0x20 frame). */
SFA_FUNC(089AA968, try_bf84_step_1_0_7_db94_d) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) { c->r[2] = 0; tail_s0_s1(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 251);
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 542);
        if (ARG(0) != 0) { c->r[2] = 0; tail_s0_s1(c); return; }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089AA9A8u; f_0886BF84(c);
    int go = c->r[2] != 0;
    ARG(0) = 1;
    if (go) {
        *B(c->r[16] + 4) = 1;
        ARG(0) = 7;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 7;
        *B(c->r[16] + 7) = 0;
        ARG(0) = 0xD;
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 236) = 0xD;
        c->r[17] = 1;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        ARG(0) = c->r[16]; c->r[31] = 0x089AAA00u; f_0886DB94(c);
    }
    c->r[2] = c->r[17];
    tail_s0_s1(c);
}

/* (fighter): when (with +251 set) +536 is below 2 or (with +251 clear) +536 is clear, and 0x0886BF84
 * answers, +236 = 0xA, it faces its +697 (+11), step 1, 0, 7, 0 (+4..+7), +235 = 1, 0x0886DB94 and 1;
 * otherwise 0 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089AAB48, try_bf84_step_1_0_7_db94_a) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 251);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = *B(c->r[16] + 536);
    if (c->r[5] != 0) {
        ARG(0) = (int32_t)ARG(0) < 2;
        if (ARG(0) != 0) c->r[17] = 1;
    } else if (ARG(0) == 0) {
        c->r[17] = 1;
    }
    if (c->r[17] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089AAB9Cu; f_0886BF84(c);
        int none = c->r[2] == 0;
        ARG(0) = 0xA;
        if (none) {
            c->r[17] = 0;
        } else {
            c->r[5] = (uint32_t)S8(c->r[16] + 697);
            *B(c->r[16] + 236) = 0xA;
            ARG(0) = 1;
            *B(c->r[16] + 11) = (uint8_t)c->r[5];
            *B(c->r[16] + 4) = 1;
            ARG(0) = 7;
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = 7;
            ARG(0) = 1;
            *B(c->r[16] + 7) = 0;
            *B(c->r[16] + 235) = 1;
            ARG(0) = c->r[16]; c->r[31] = 0x089AABD8u; f_0886DB94(c);
        }
    }
    c->r[2] = c->r[17];
    tail_s0_s1(c);
}

/* (obj): at its first sub-step (+5) +5 = 1, +82 = 0xF and +83 = 2; then every third frame (+83) the half
 * at 0x0951FA8A one down (kept to a byte), and every sixteenth (+82) the half at 0x0951F9F6 flipped by 1
 * (leaf). */
SFA_FUNC(089CDA98, blink_by_82_83) {
    c->r[6] = *B(ARG(0) + 5);
    c->r[5] = ARG(0) + 0x52;
    if (c->r[6] == 0) {
        c->r[6] += 1;
        *B(ARG(0) + 5) = (uint8_t)c->r[6];
        ARG(0) = 0xF;
        c->r[6] = 2;
        *B(c->r[5]) = 0xF;
        *B(c->r[5] + 1) = 2;
    }
    ARG(0) = (uint32_t)S8(c->r[5] + 1) - 1;
    c->r[6] = ARG(0) << 24;
    *B(c->r[5] + 1) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
    int keep = (int32_t)ARG(0) >= 0;
    ARG(0) = 2;
    if (!keep) {
        *B(c->r[5] + 1) = 2;
        ARG(0) = 0x0951F950u;
        c->r[6] = (uint32_t)S16(ARG(0) + 314) - 1;
        *H(ARG(0) + 314) = (uint16_t)c->r[6];
        c->r[6] = (uint32_t)S16(ARG(0) + 314) & 0xFF;
        *H(ARG(0) + 314) = (uint16_t)c->r[6];
    }
    ARG(0) = (uint32_t)S8(c->r[5]) - 1;
    c->r[6] = ARG(0) << 24;
    *B(c->r[5]) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
    keep = (int32_t)ARG(0) >= 0;
    ARG(0) = 0xF;
    if (!keep) {
        *B(c->r[5]) = 0xF;
        ARG(0) = 0x0951F950u;
        c->r[5] = (uint32_t)S16(ARG(0) + 166) ^ 1;
        *H(ARG(0) + 166) = (uint16_t)c->r[5];
    }
}

void f_08826424(Cpu *c); void f_08836F24(Cpu *c); void f_088BAC18(Cpu *c); void f_0887A10C(Cpu *c);
void f_08879C8C(Cpu *c); void f_089D8C40(Cpu *c);

/* (the tail of a round start; a0 a fighter, s0 the round, s1 the round block, s2 a value): the
 * fighter's +422 its +366, 0x08826424 (block, round), with the round's +13 clear +28 = 0x3C and +29, +30
 * = 3; the block's +6 one up and +8 cleared, the round's +14 and +7 and the block's +43 = s2, the block's
 * +72 = -1, the round's +45 and the four fighters' +237 cleared and 0x08836F24; then the caller's s0..s3
 * and ra back and its 0x30 frame gone. */
SFA_FUNC(0883815C, round_start_tail_6424_6f24) {
    c->r[5] = (uint32_t)S16(ARG(0) + 366);
    *H(ARG(0) + 422) = (uint16_t)c->r[5];
    ARG(0) = c->r[17];
    c->r[5] = c->r[16]; c->r[31] = 0x088381D0u; f_08826424(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 13);
    int set = ARG(0) != 0;
    ARG(0) = 0x3C;
    if (!set) {
        c->r[5] = 3;
        *B(c->r[16] + 28) = 0x3C;
        *B(c->r[16] + 29) = 3;
        *B(c->r[16] + 30) = 3;
    }
    ARG(0) = *H(c->r[17] + 6);
    *H(c->r[17] + 8) = 0;
    ARG(0) += 1;
    *H(c->r[17] + 6) = (uint16_t)ARG(0);
    *B(c->r[16] + 14) = (uint8_t)c->r[18];
    ARG(0) = 0xFFFFFFFFu;
    *B(c->r[17] + 43) = (uint8_t)c->r[18];
    *B(c->r[17] + 72) = 0xFF;
    *B(c->r[16] + 7) = (uint8_t)c->r[18];
    *B(c->r[16] + 45) = 0;
    *B(0x092E3EA0u + 237) = 0;
    *B(0x092E4338u + 237) = 0;
    *B(0x092E47D0u + 237) = 0;
    ARG(0) = 0x092E4C68u;
    *B(ARG(0) + 237) = 0; c->r[31] = 0x08838248u; f_08836F24(c);
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(c->r[29] + 24 + 4 * k);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* (effect): with its side +102 (0x354-byte blocks at 0x09524AF0) nonzero, +136 = 0xB8 when the block's
 * +58 is set, else 0x50; with side 0, 0x088BAC18, +136 halved, then with +58 set +136 0x50 more and kind
 * 7, 7 (+55, +56), else 6, 4 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08845B08, effect_136_by_side_58) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 102);
    c->r[6] = 0x354;
    { int64_t m = (int64_t)(int32_t)c->r[5] * (int32_t)c->r[6]; c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
    *W(c->r[29] + 16) = c->r[16];
    c->r[6] = 0x09520000u;
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0x09524AF0u;
    ARG(0) = c->lo;
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = ARG(0) + c->r[17];
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S8(c->r[17] + 58);
        int none = ARG(0) == 0;
        ARG(0) = 0x50;
        if (!none) ARG(0) = 0xB8;
        *B(c->r[16] + 136) = (uint8_t)ARG(0);
        tail_s0_s1(c);
        return;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08845B44u; f_088BAC18(c);
    ARG(0) = (uint32_t)*B(c->r[16] + 136) >> 1;
    *B(c->r[16] + 136) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[17] + 58);
    int none = ARG(0) == 0;
    ARG(0) = 6;
    if (!none) {
        ARG(0) = *B(c->r[16] + 136) + 0x50u;
        c->r[5] = 7;
        *B(c->r[16] + 136) = (uint8_t)ARG(0);
        *B(c->r[16] + 55) = 7;
        *B(c->r[16] + 56) = 7;
    } else {
        c->r[5] = 4;
        *B(c->r[16] + 55) = 6;
        *B(c->r[16] + 56) = 4;
    }
    tail_s0_s1(c);
}

/* (fighter, arg): 0x0887A10C (fighter, arg) when its opponent's (+92) +536 is set and its held one
 * (+228) has a byte of 3 or more for its +2 and +346 at 0x08A22198 (16 per row); otherwise 0x08879C8C
 * (fighter, arg) (0x20 frame). */
SFA_FUNC(088795E8, by_held_2198_a10c_or_9c8c) {
    c->r[29] -= 0x20;
    c->r[6] = *W(ARG(0) + 92);
    c->r[7] = c->r[5];
    c->r[6] = *B(c->r[6] + 536);
    c->r[5] = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[7];
    uint32_t ra = 0x08879684u;
    if (c->r[6] != 0) {
        c->r[6] = *W(c->r[5] + 228);
        if (c->r[6] == 0) {
            c->r[6] = ARG(0);
            ra = 0x08879668u;
        } else {
            c->r[7] = *B(c->r[6] + 2);
            c->r[6] = (uint32_t)S8(c->r[6] + 346);
            c->r[7] <<= 4;
            c->r[6] = c->r[7] + c->r[6];
            c->r[7] = 0x08A22198u;
            c->r[6] = *B(c->r[6] + c->r[7]);
            c->r[6] = (int32_t)c->r[6] < 3;
            int low = c->r[6] != 0;
            c->r[6] = ARG(0);
            if (!low) {
                ARG(0) = c->r[5];
                c->r[5] = c->r[6]; c->r[31] = 0x08879650u; f_0887A10C(c);
                frame_out(c);
                return;
            }
            ra = 0x0887969Cu;
        }
    }
    c->r[6] = ARG(0);
    ARG(0) = c->r[5];
    c->r[5] = c->r[6]; c->r[31] = ra; f_08879C8C(c);
    frame_out(c);
}

/* (obj): +4 one up, +12 and +13 cleared, +9 = 3, it takes its owner's (+88) +14, +15, +24, +38, y (+22)
 * and +72, 0x0882196C (obj, the script for the owner's look's (+28) +2 at 0x08A24F80) and +160 = 0xC0,
 * +161..+163 cleared (s0 kept, 0x20 frame). */
SFA_FUNC(08882720, copy_owner_script_4f80) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    c->r[5] = *W(c->r[16] + 88);
    ARG(0) += 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *B(c->r[16] + 12) = 0;
    *B(c->r[16] + 13) = 0;
    *B(c->r[16] + 9) = 3;
    *B(c->r[16] + 14) = *B(c->r[5] + 14);
    *B(c->r[16] + 15) = *B(c->r[5] + 15);
    *H(c->r[16] + 24) = *H(c->r[5] + 24);
    *H(c->r[16] + 38) = *H(c->r[5] + 38);
    *H(c->r[16] + 22) = *H(c->r[5] + 22);
    ARG(0) = (uint32_t)S8(c->r[5] + 72);
    *B(c->r[16] + 72) = (uint8_t)ARG(0);
    ARG(0) = *W(c->r[5] + 28);
    ARG(0) = (uint32_t)S8(ARG(0) + 2);
    c->r[5] = 0x08A24F80u;
    ARG(0) = (ARG(0) << 2) + c->r[5];
    c->r[5] = *W(ARG(0));
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x088827A4u; f_0882196C(c);
    ARG(0) = 0xC0;
    *B(c->r[16] + 160) = 0xC0;
    *B(c->r[16] + 161) = 0;
    *B(c->r[16] + 162) = 0;
    *B(c->r[16] + 163) = 0;
    frame_s0_out(c);
}

/* (obj): 0x08821044; it turns round (+11, +96) once x (+18) leaves its +112..+114; once y (+22) is down
 * to its floor (+132, as unsigned halves) it stands on it, +5 one up and 0x089D8C40 (obj, 0x1B); before
 * that 0x08821AA8 (s0 kept, 0x20 frame). */
SFA_FUNC(089D344C, pace_land_8c40_1b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x089D3460u; f_08821044(c);
    c->r[6] = *B(c->r[16] + 11);
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    if (c->r[6] != 0) {
        c->r[7] = (uint32_t)S16(c->r[16] + 114);
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[7];
    } else {
        c->r[7] = (uint32_t)S16(c->r[16] + 112);
        c->r[5] = (int32_t)c->r[7] < (int32_t)c->r[5];
    }
    if (c->r[5] == 0) {
        c->r[5] = *W(c->r[16] + 96);
        c->r[6] ^= 1;
        *B(c->r[16] + 11) = (uint8_t)c->r[6];
        c->r[5] = 0 - c->r[5];
        *W(c->r[16] + 96) = c->r[5];
    }
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) & 0xFFFF;
    c->r[5] &= 0xFFFF;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x089D34E8u; f_08821AA8(c); frame_s0_out(c); return; }
    c->r[5] = *B(c->r[16] + 5);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[5] + 1;
    *B(c->r[16] + 5) = (uint8_t)ARG(0);
    *H(c->r[16] + 20) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0x1B; c->r[31] = 0x089D34D8u; f_089D8C40(c);
    frame_s0_out(c);
}

/* (obj, spot, look): a new object 0x08822EAC (0x4D, 2) at the point pair for the spot at 0x08AB6998,
 * +116 = 0x77, +12 = 1, +13 the look, owned by it (+88), with its +119, +86 = 5 and its +148 (s0..s2
 * kept, 0x20 frame). */
SFA_FUNC(089D97C0, spawn_4d_at_6998) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = c->r[5] & 0xFF;
    c->r[17] = c->r[6] & 0xFF;
    ARG(0) = 0x4D;
    *W(c->r[29] + 28) = c->r[31];
    c->r[5] = 2; c->r[31] = 0x089D97ECu; f_08822EAC(c);
    ARG(0) = c->r[2];
    c->r[5] = c->r[18] << 1;
    if (ARG(0) != 0) {
        c->r[6] = 0x08AB6998u;
        c->r[5] += c->r[5];
        c->r[5] += c->r[6];
        c->r[6] = (uint32_t)S16(c->r[5]);
        c->r[5] += 2;
        *H(ARG(0) + 18) = (uint16_t)c->r[6];
        c->r[5] = (uint32_t)S16(c->r[5]);
        c->r[6] = 0x77;
        *H(ARG(0) + 22) = (uint16_t)c->r[5];
        c->r[5] = 1;
        *B(ARG(0) + 116) = 0x77;
        *B(ARG(0) + 12) = 1;
        *B(ARG(0) + 13) = (uint8_t)c->r[17];
        *W(ARG(0) + 88) = c->r[16];
        c->r[5] = *B(c->r[16] + 119);
        c->r[6] = 5;
        *B(ARG(0) + 119) = (uint8_t)c->r[5];
        *H(ARG(0) + 86) = 5;
        c->r[5] = *W(c->r[16] + 148);
        *W(ARG(0) + 148) = c->r[5];
    }
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

void f_0881CFD0(Cpu *c); void f_0882134C(Cpu *c); void f_08821368(Cpu *c);

/* (obj): +4 one up once its owner (+88) is past step 1 (+4); then while the owner's look (+28) has a +2,
 * the obj takes it as its +3 (a change runs 0x0882196C (obj, the script for it at 0x08A24F80)), its x
 * (+18) and, while the owner's +1 is set, 0x08821424; otherwise +1 cleared (s0, s1 kept, 0x20 frame). */
SFA_FUNC(088827C8, follow_owner_look_4f80) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 88);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[17] + 4);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = (int32_t)ARG(0) < 2;
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 4) + 1u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    ARG(0) = *W(c->r[17] + 28);
    ARG(0) = (uint32_t)S8(ARG(0) + 2);
    if (ARG(0) != 0) {
        c->r[5] = *B(c->r[16] + 3);
        int same = c->r[5] == ARG(0);
        c->r[5] = ARG(0) << 2;
        if (!same) {
            *B(c->r[16] + 3) = (uint8_t)ARG(0);
            ARG(0) = 0x08A24F80u;
            ARG(0) = c->r[5] + ARG(0);
            c->r[5] = *W(ARG(0));
            ARG(0) = c->r[16]; c->r[31] = 0x08882834u; f_0882196C(c);
        }
        ARG(0) = (uint32_t)S16(c->r[17] + 18);
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        ARG(0) = *B(c->r[17] + 1);
        if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08882850u; f_08821424(c); tail_s0_s1(c); return; }
    }
    *B(c->r[16] + 1) = 0;
    tail_s0_s1(c);
}

/* (obj): with its +65 set, the timer +18 counts down and at zero moves to the next of the byte pairs at
 * 0x08A259BC (+16 the index): the second byte to +75, +91 and +107, the first the new timer; a negative
 * timer ends it (+65, +81, +97 and +16 cleared) and answers 0; else answers 1 (0 with +65 clear) (leaf). */
SFA_FUNC(08886BE8, cycle_by_59bc_pairs) {
    c->r[6] = ARG(0) + 0x40;
    c->r[5] = *B(c->r[6] + 1);
    int off = c->r[5] == 0;
    c->r[5] = ARG(0) + 0x12;
    if (off) { c->r[2] = 0; return; }
    c->r[7] = (uint32_t)S8(c->r[5]) - 1;
    c->r[8] = c->r[7] << 24;
    *B(c->r[5]) = (uint8_t)c->r[7];
    c->r[7] = (uint32_t)((int32_t)c->r[8] >> 24);
    int keep = (int32_t)c->r[7] >= 0;
    ARG(0) += 0x10;
    if (keep) { c->r[2] = 1; return; }
    c->r[7] = (uint32_t)S8(ARG(0)) << 1;
    c->r[8] = 0x08A259BCu;
    c->r[7] = (uint32_t)S8(c->r[7] + c->r[8] + 1);
    c->r[9] = c->r[6] + 0x10;
    *B(c->r[6] + 11) = (uint8_t)c->r[7];
    *B(c->r[9] + 11) = (uint8_t)c->r[7];
    c->r[9] += 0x10;
    *B(c->r[9] + 11) = (uint8_t)c->r[7];
    c->r[7] = (uint32_t)S8(ARG(0));
    c->r[9] = c->r[7] << 1;
    c->r[7] += 1;
    *B(ARG(0)) = (uint8_t)c->r[7];
    c->r[7] = c->r[9] + c->r[8];
    c->r[7] = (uint32_t)S8(c->r[7]);
    *B(c->r[5]) = (uint8_t)c->r[7];
    if ((int32_t)c->r[7] >= 0) { c->r[2] = 1; return; }
    *B(c->r[6] + 1) = 0;
    c->r[5] = c->r[6] + 0x10;
    *B(c->r[5] + 1) = 0;
    c->r[5] += 0x10;
    *B(c->r[5] + 1) = 0;
    *B(ARG(0)) = 0;
    c->r[2] = 0;
}

/* (obj): +26 = 1 (3 when the first half is zero) and 0x0882196C (obj, the script at 0x08A2BE28 for the
 * second half) of the pair at 0x08A2BF14 for its +3 * 4 + the byte at 0x08B02748 * 2 (0x20 frame). */
SFA_FUNC(088A8E64, script_by_3_2748_bf14) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 3) & 0xFF;
    c->r[5] = (uint32_t)((int32_t)(c->r[5] << 16) >> 16);
    c->r[5] <<= 2;
    c->r[6] = (uint32_t)S8(0x08B02748u);
    c->r[5] = (uint32_t)((int32_t)(c->r[5] << 16) >> 16);
    c->r[6] <<= 1;
    c->r[5] += c->r[6];
    c->r[5] = (uint32_t)((int32_t)(c->r[5] << 16) >> 16);
    c->r[6] = 0x08A2BF14u;
    c->r[5] = (c->r[5] << 2) + c->r[6];
    c->r[6] = *W(c->r[5]);
    c->r[5] = *W(c->r[5] + 4);
    c->r[5] = (uint32_t)((int32_t)(c->r[5] << 16) >> 16);
    c->r[7] = 0x08A2BE28u;
    c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
    c->r[5] <<= 2;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] += c->r[7];
    if (c->r[6] != 0) {
        c->r[6] = 1;
        *H(ARG(0) + 26) = 1;
        c->r[5] = *W(c->r[5]); c->r[31] = 0x088A8F08u; f_0882196C(c);
    } else {
        c->r[6] = 3;
        *H(ARG(0) + 26) = 3;
        c->r[5] = *W(c->r[5]); c->r[31] = 0x088A8EECu; f_0882196C(c);
    }
    frame_out(c);
}

/* (obj): with its +3 set, 0x08821AA8 and 0x088215C4 while the round's byte at 0x092E124C is set, else
 * 0x088231C8; with +3 clear, 0x0881CFD0 (0x80, 0xB0) and the three texts at 0x08A001C0, 0x08A001D8 and
 * 0x08A001E8 drawn by 0x0880A6CC (s0 kept, 0x30 frame). */
SFA_FUNC(088D2818, by_3_draw_or_31c8) {
    c->r[29] -= 0x30;
    c->r[5] = *B(ARG(0) + 3);
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 36) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S8(0x092E124Cu);
        if (ARG(0) != 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x088D284Cu; f_08821AA8(c);
            ARG(0) = c->r[16]; c->r[31] = 0x088D2854u; f_088215C4(c);
        } else {
            ARG(0) = c->r[16]; c->r[31] = 0x088D2864u; f_088231C8(c);
        }
    } else {
        ARG(0) = 0x80;
        c->r[5] = 0xB0; c->r[31] = 0x088D2878u; f_0881CFD0(c);
        c->r[5] = 2; c->r[6] = 0x18; c->r[7] = 0x30; c->r[8] = 3;
        ARG(0) = 0x08A001C0u; c->r[31] = 0x088D2894u; f_0880A6CC(c);
        c->r[5] = 3; c->r[6] = 0x7C; c->r[7] = 0x8A; c->r[8] = 3;
        ARG(0) = 0x08A001D8u; c->r[31] = 0x088D28B0u; f_0880A6CC(c);
        c->r[5] = 1; c->r[6] = 0x68; c->r[7] = 0xD0; c->r[8] = 4;
        ARG(0) = 0x08A001E8u; c->r[31] = 0x088D28CCu; f_0880A6CC(c);
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (obj): the eight bytes at 0x08B03F50 set to 0..7, 0x0882134C (its +50 + +55), and with its +43 at 4
 * or 5 the bytes shuffled with 0x08821368 (each from the top swapped with another); then +262 cleared
 * (s0..s2 kept, 0x20 frame). */
SFA_FUNC(088E5FF4, order_3f50_shuffle_by_43) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = 7;
    c->r[16] = ARG(0);
    c->r[17] = 0x08B03F50u;
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = c->r[18] + c->r[17];
    do {
        *B(ARG(0)) = (uint8_t)c->r[18];
        c->r[18] -= 1;
        ARG(0) = c->r[18] + c->r[17];
    } while ((int32_t)c->r[18] >= 0);
    ARG(0) = (uint32_t)S16(c->r[16] + 50);
    c->r[5] = *B(c->r[16] + 55);
    ARG(0) += c->r[5]; c->r[31] = 0x088E603Cu; f_0882134C(c);
    ARG(0) = *B(c->r[16] + 43);
    c->r[5] = 4;
    int mix = ARG(0) == c->r[5];
    c->r[18] = 7;
    if (!mix) {
        c->r[5] = 5;
        mix = ARG(0) == c->r[5];
        if (mix) c->r[18] = 7;
    }
    if (mix) {
        do {
            c->r[31] = 0x088E6064u; f_08821368(c);
            ARG(0) = c->r[2] & 7;
            c->r[5] = c->r[18] + c->r[17];
            if (ARG(0) == c->r[18]) continue;
            ARG(0) += c->r[17];
            c->r[6] = (uint32_t)S8(c->r[5]);
            c->r[7] = (uint32_t)S8(ARG(0));
            c->r[18] -= 1;
            *B(c->r[5]) = (uint8_t)c->r[7];
            *B(ARG(0)) = (uint8_t)c->r[6];
            if ((int32_t)c->r[18] < 0) break;
        } while (1);
    }
    *B(c->r[16] + 262) = 0;
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): x (+16) by +96 its way (+11), +96 by +104 (both cleared once +96 drops below zero), y (+20)
 * by +100 and +100 by +108, and once y (+22) is below its floor (+132) +7 one up and y on the floor; then
 * 0x08861848 while +77 is clear (0x20 frame). */
SFA_FUNC(088F0D28, slide_rise_land_by_77_1848) {
    c->r[29] -= 0x20;
    c->r[8] = *B(ARG(0) + 11);
    c->r[7] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (uint32_t)S16(ARG(0) + 132);
    c->r[7] = c->r[8] != 0 ? c->r[7] + c->r[6] : c->r[7] - c->r[6];
    *W(ARG(0) + 16) = c->r[7];
    c->r[7] = *W(ARG(0) + 104);
    c->r[6] += c->r[7];
    *W(ARG(0) + 96) = c->r[6];
    if ((int32_t)c->r[6] < 0) {
        *W(ARG(0) + 96) = 0;
        *W(ARG(0) + 104) = 0;
    }
    c->r[6] = *W(ARG(0) + 20);
    c->r[7] = *W(ARG(0) + 100);
    c->r[8] = *W(ARG(0) + 108);
    c->r[6] += c->r[7];
    *W(ARG(0) + 20) = c->r[6];
    c->r[6] = c->r[7] + c->r[8];
    c->r[7] = (uint32_t)S16(ARG(0) + 22);
    *W(ARG(0) + 100) = c->r[6];
    c->r[6] = (int32_t)c->r[7] < (int32_t)c->r[5];
    if (c->r[6] != 0) {
        c->r[6] = *B(ARG(0) + 7) + 1u;
        c->r[5] <<= 16;
        *B(ARG(0) + 7) = (uint8_t)c->r[6];
        *W(ARG(0) + 20) = c->r[5];
    }
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    if (c->r[5] == 0) { c->r[31] = 0x088F0DC4u; f_08861848(c); }
    frame_out(c);
}

void f_0887CF24(Cpu *c); void f_08912FEC(Cpu *c);

/* (fighter): +6 and +1 = 1, +100 its x word (+16), +96 0x70000 facing right (else -0x70000), x (+18)
 * from the object at 0x092E88A0 (-0x30 facing right, else +0x1B0), +10 cleared, +108 that object's x +
 * 0xA0 (0xE0) in the high half, 0x0887CF24 (fighter, fighter + 10), 0x0887C408 (fighter, +337, 0x221)
 * and 0x088616EC (fighter, 0x29) (s0 kept, 0x20 frame). */
SFA_FUNC(088F6604, launch_from_88a0_cf24_c408_221) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    c->r[5] = *W(c->r[16] + 16);
    *B(c->r[16] + 6) = 1;
    *B(c->r[16] + 1) = 1;
    c->r[6] = *B(c->r[16] + 11);
    *W(c->r[16] + 100) = c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 0x092E88A0u;
    if (c->r[6] != 0) {
        c->r[5] = 0x70000;
        *W(c->r[16] + 96) = 0x70000;
        c->r[5] = (uint32_t)S16(ARG(0) + 18) - 0x30;
        c->r[6] = 0xA0;
    } else {
        c->r[5] = 0xFFF90000u;
        *W(c->r[16] + 96) = 0xFFF90000u;
        c->r[5] = (uint32_t)S16(ARG(0) + 18) + 0x1B0;
        c->r[6] = 0xE0;
    }
    *H(c->r[16] + 18) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)S16(ARG(0) + 18);
    *B(c->r[16] + 10) = 0;
    ARG(0) = (ARG(0) + c->r[6]) << 16;
    *W(c->r[16] + 108) = ARG(0);
    c->r[5] = c->r[16] + 0xA;
    ARG(0) = c->r[16]; c->r[31] = 0x088F6688u; f_0887CF24(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    ARG(0) = c->r[16];
    c->r[6] = 0x221; c->r[31] = 0x088F6698u; f_0887C408(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x29; c->r[31] = 0x088F66A4u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848 while its +77 is set; else x (+16) by +96 its way (+11), y (+20) by +100 and +100
 * by +108, and once y (+22) is down to its floor (+132) 0x0887C614, +73 cleared, on the floor and
 * 0x0886469C; until then 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(088FB2EC, arc_land_c614_469c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x088FB30Cu; f_08861848(c); frame_s0_out(c); return; }
    c->r[6] = *B(c->r[16] + 11);
    c->r[5] = *W(c->r[16] + 16);
    ARG(0) = *W(c->r[16] + 96);
    ARG(0) = c->r[6] != 0 ? c->r[5] + ARG(0) : c->r[5] - ARG(0);
    *W(c->r[16] + 16) = ARG(0);
    ARG(0) = *W(c->r[16] + 20);
    c->r[5] = *W(c->r[16] + 100);
    c->r[6] = *W(c->r[16] + 108);
    ARG(0) += c->r[5];
    *W(c->r[16] + 20) = ARG(0);
    ARG(0) = c->r[5] + c->r[6];
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    c->r[6] = (uint32_t)S16(c->r[16] + 22);
    *W(c->r[16] + 100) = ARG(0);
    ARG(0) = (int32_t)c->r[5] < (int32_t)c->r[6];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x088FB394u; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = c->r[16]; c->r[31] = 0x088FB370u; f_0887C614(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    *B(c->r[16] + 73) = 0;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x088FB384u; f_0886469C(c);
    frame_s0_out(c);
}

/* (fighter): x (+18) nudged by its +76 its way (+11) and +76 cleared; when its +77 is set, +7 one up and
 * its speeds set (+96 0x40000 facing right, else -0x40000, +104 0, +100 0x48000, +108 -0x8000) in the
 * air (+73 = 1); then 0x08861848 (0x20 frame). */
SFA_FUNC(088FCFA0, nudge_76_by_77_leap_1848) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    c->r[5] = (uint32_t)((int32_t)(c->r[5] << 24) >> 24);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[7] = *B(ARG(0) + 11);
        *B(ARG(0) + 76) = 0;
        c->r[6] = (uint32_t)S16(ARG(0) + 18);
        c->r[5] = c->r[7] != 0 ? c->r[6] + c->r[5] : c->r[6] - c->r[5];
        *H(ARG(0) + 18) = (uint16_t)c->r[5];
    }
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        c->r[6] = *B(ARG(0) + 11);
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        c->r[5] = c->r[6] != 0 ? 0x40000u : 0xFFFC0000u;
        *W(ARG(0) + 96) = c->r[5];
        *W(ARG(0) + 104) = 0;
        c->r[5] = 0x48000;
        c->r[6] = 0xFFFF8000u;
        *W(ARG(0) + 100) = 0x48000;
        c->r[5] = 1;
        *W(ARG(0) + 108) = 0xFFFF8000u;
        *B(ARG(0) + 73) = 1;
    }
    c->r[31] = 0x088FD03Cu; f_08861848(c);
    frame_out(c);
}

/* (fighter): +7 one up, it faces its +697 (+11), +235 = 1, 0x08863114, 0x0886CA2C (fighter, +194) and
 * 0x08861674 (fighter, +194 * 2), or at +194 = 1 with bit 1 of +290 set +7 = 2, its push set (+96
 * 0x68000, +104 -0x8000) and 0x08861674 (fighter, 0x1E) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08905C28, face_ca2c_1674_by_290) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08905C60u; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x08905C6Cu; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = (uint32_t)((int32_t)((c->r[5] << 1) << 24) >> 24);
    if (c->r[5] == c->r[17]) {
        c->r[5] = *H(c->r[16] + 290) & 2;
        if (c->r[5] != 0) {
            ARG(0) = 2;
            *B(c->r[16] + 7) = 2;
            ARG(0) = 0x68000;
            c->r[5] = 0xFFFF8000u;
            *W(c->r[16] + 96) = 0x68000;
            *W(c->r[16] + 104) = 0xFFFF8000u;
            ARG(0) = 0x1E;
        }
    }
    ARG(0) <<= 24;
    c->r[5] = (uint32_t)((int32_t)ARG(0) >> 24) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x08905CC4u; f_08861674(c);
    tail_s0_s1(c);
}

/* (fighter): +82 one down and as it reaches zero the round's byte at 0x092E1233 gets the bit for its
 * +337; when its +77 is set, +77 cleared and two objects 0x08822EAC (kind, 2) and (kind, 3) owned by it
 * (+88) with +1 cleared; then 0x08861848 (s0 kept, 0x20 frame). Two copies. */
static void count_82_flag_spawn_pair_at(Cpu *c, uint32_t kind, const uint32_t *b) {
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
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = kind;
        c->r[5] = 2; c->r[31] = b[0]; f_08822EAC(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            *B(ARG(0) + 1) = 0;
            *W(ARG(0) + 88) = c->r[16];
            ARG(0) = kind;
            c->r[5] = 3; c->r[31] = b[1]; f_08822EAC(c);
            ARG(0) = c->r[2];
            if (ARG(0) != 0) {
                *B(ARG(0) + 1) = 0;
                *W(ARG(0) + 88) = c->r[16];
            }
        }
    }
    ARG(0) = c->r[16]; c->r[31] = b[2]; f_08861848(c);
    frame_s0_out(c);
}
SFA_FUNC(0890CFB4, count_82_flag_spawn_3a_pair) {
    static const uint32_t b[3] = { 0x0890D020u, 0x0890D040u, 0x0890D05Cu };
    count_82_flag_spawn_pair_at(c, 0x3A, b);
}
SFA_FUNC(08956BF0, count_82_flag_spawn_73_pair) {
    static const uint32_t b[3] = { 0x08956C5Cu, 0x08956C7Cu, 0x08956C98u };
    count_82_flag_spawn_pair_at(c, 0x73, b);
}

/* (fighter): 0x08912FEC; while rising (+100 not negative) 0x08861848; falling, once y (+22) is below its
 * floor (+132) +7 one up, y on the floor, +73 cleared and 0x0886469C when bit 7 of its opponent's (+92)
 * +112 is set, else 0x0887C614 and 0x088616EC (fighter, 0x2C); until then 0x08861848 (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(089124F4, after_2fec_fall_land_469c_or_16ec_2c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); c->r[31] = 0x08912510u; f_08912FEC(c);
    ARG(0) = *W(c->r[16] + 100);
    c->r[5] = 0x80000000u;
    ARG(0) &= c->r[5];
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089125A4u; f_08861848(c); tail_s0_s1(c); return; }
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08912594u; f_08861848(c); tail_s0_s1(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) <<= 16;
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *W(c->r[16] + 20) = ARG(0);
    *B(c->r[16] + 73) = 0;
    ARG(0) = (uint32_t)S16(c->r[17] + 112) & 0x80;
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08912568u; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x08912578u; f_0887C614(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x2C; c->r[31] = 0x08912584u; f_088616EC(c);
    }
    tail_s0_s1(c);
}

void f_08867708(Cpu *c); void f_0893DA50(Cpu *c); void f_0893DAF8(Cpu *c); void f_0893D964(Cpu *c);
void f_0893D1B0(Cpu *c); void f_0886A264(Cpu *c); void f_0893D5B8(Cpu *c); void f_0886A2D8(Cpu *c);
void f_0893D0E8(Cpu *c); void f_0894CC44(Cpu *c); void f_0886A6D4(Cpu *c); void f_0887CD7C(Cpu *c);

/* (fighter): +262 and +7 = 1, 0x0886CA2C (fighter, 6), 0x08837098, +696 cleared, +108 = -0x2800 and +96
 * (halved when bit 7 of +78 is set) pushed further its way (by facing when still) by the word for +194
 * at 0x08A6DC28, then 0x088616EC (fighter, 0x2F) (s0 kept, 0x20 frame). */
SFA_FUNC(0893210C, start_push_by_194_dc28_16ec_2f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 7) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 6; c->r[31] = 0x08932134u; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0893213Cu; f_08837098(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0xFFFFD800u;
    *B(c->r[16] + 696) = 0;
    *W(c->r[16] + 108) = 0xFFFFD800u;
    c->r[5] = 0x08A6DC28u;
    ARG(0) = (ARG(0) << 2) + c->r[5];
    c->r[5] = *W(ARG(0));
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = *W(c->r[16] + 96);
    if ((int32_t)c->r[6] < 0) {
        ARG(0) = (uint32_t)((int32_t)ARG(0) >> 1);
        *W(c->r[16] + 96) = ARG(0);
    }
    c->r[6] = *B(c->r[16] + 11);
    if (c->r[6] != 0) {
        if ((int32_t)ARG(0) < 0) c->r[5] = 0 - c->r[5];
    } else {
        c->r[5] = 0 - c->r[5];
        if ((int32_t)ARG(0) > 0) c->r[5] = 0 - c->r[5];
    }
    ARG(0) += c->r[5];
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0x2F; c->r[31] = 0x089321B0u; f_088616EC(c);
    frame_s0_out(c);
}

/* The tail of a fighter's input check (s0 the fighter): the first of four moves that 0x08867708 finds
 * (fighter, its input slot, kind) and whose own check answers; then a fifth check after 0x0886A264 and
 * a sixth after 0x0886A2D8; then the caller's s0 and ra back and its 0x20 frame gone. Two copies. */
typedef struct {
    uint32_t off[4], kind[4];
    void (*try_[6])(Cpu *);
    uint32_t ra[12];
} InputTail;
static void input_tail_moves_at(Cpu *c, const InputTail *t) {
    c->r[5] = c->r[16] + t->off[0];
    for (int k = 0; k < 4; k++) {
        ARG(0) = c->r[16];
        c->r[6] = t->kind[k]; c->r[31] = t->ra[2 * k]; f_08867708(c);
        int found = c->r[2] != 0;
        if (k < 3) c->r[5] = c->r[16] + t->off[k + 1];
        if (found) {
            ARG(0) = c->r[16]; c->r[31] = t->ra[2 * k + 1]; t->try_[k](c);
            if (c->r[2] != 0) goto out;
            if (k < 3) c->r[5] = c->r[16] + t->off[k + 1];
        }
    }
    ARG(0) = c->r[16]; c->r[31] = t->ra[8]; f_0886A264(c);
    if (c->r[2] != 0) {
        ARG(0) = c->r[16]; c->r[31] = t->ra[9]; t->try_[4](c);
        if (c->r[2] != 0) goto out;
    }
    ARG(0) = c->r[16]; c->r[31] = t->ra[10]; f_0886A2D8(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = t->ra[11]; t->try_[5](c); }
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
/* Its inputs at +872, +880, +864 and +888 for 0x13, 0x14, 1 and 0xB. */
SFA_FUNC(0893D000, input_tail_moves_7708) {
    static const InputTail t = {
        { 0x368, 0x370, 0x360, 0x378 }, { 0x13, 0x14, 1, 0xB },
        { f_0893DA50, f_0893DAF8, f_0893D964, f_0893D1B0, f_0893D5B8, f_0893D0E8 },
        { 0x0893D010u, 0x0893D020u, 0x0893D038u, 0x0893D048u, 0x0893D060u, 0x0893D070u,
          0x0893D088u, 0x0893D098u, 0x0893D0A8u, 0x0893D0B8u, 0x0893D0C8u, 0x0893D0D8u } };
    input_tail_moves_at(c, &t);
}

/* (fighter): +82 two down and it shakes about its spot at +104/+108 (the high halves) by the half pair
 * for +82's low four bits at 0x08A7904C; once +82 is zero +7 one up, it is back on the spot, 0x0894CC44
 * (fighter, 0x11), +10 cleared, 0x0887CF24 (fighter, fighter + 10) and 0x0886163C (fighter, 0x31);
 * until then 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(089489A4, shake_about_104_cc44_163c_31) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 2;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    c->r[6] = (uint32_t)S16(c->r[16] + 82);
    c->r[7] = 0x08A7904Cu;
    ARG(0) = c->r[6] & 0xF;
    ARG(0) += ARG(0);
    c->r[5] = *W(c->r[16] + 104);
    c->r[7] = ARG(0) + c->r[7];
    c->r[8] = (uint32_t)S16(c->r[7]);
    ARG(0) = *W(c->r[16] + 108);
    c->r[8] = c->r[5] + c->r[8];
    *H(c->r[16] + 18) = (uint16_t)c->r[8];
    c->r[7] = (uint32_t)S16(c->r[7] + 2);
    *W(c->r[29] + 20) = c->r[31];
    c->r[7] = ARG(0) + c->r[7];
    *H(c->r[16] + 22) = (uint16_t)c->r[7];
    if (c->r[6] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08948A48u; f_08861848(c); frame_s0_out(c); return; }
    c->r[6] = *B(c->r[16] + 7);
    *H(c->r[16] + 18) = (uint16_t)c->r[5];
    c->r[5] = c->r[6] + 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0x11; c->r[31] = 0x08948A1Cu; f_0894CC44(c);
    *B(c->r[16] + 10) = 0;
    c->r[5] = c->r[16] + 0xA;
    ARG(0) = c->r[16]; c->r[31] = 0x08948A2Cu; f_0887CF24(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x31; c->r[31] = 0x08948A38u; f_0886163C(c);
    frame_s0_out(c);
}

/* (fighter): when 0x0886A6D4 (fighter, the half for +194 at 0x08A830F0, 0x44 at step +6 = 0x10) answers,
 * +7 two up, on its floor (+132), +235 = 1, 0x0887CD7C at +6 = 8 and 0x088616EC (fighter, 6); else +7
 * one up and 0x088616EC (fighter, 0xE) (s0 kept, 0x20 frame). */
SFA_FUNC(08953F7C, by_a6d4_land_cd7c_16ec_6) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0x08A830F0u;
    ARG(0) = *H(ARG(0) + ARG(0) + c->r[5]);
    c->r[5] = *B(c->r[16] + 6);
    c->r[6] = 0x10;
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] == c->r[6]) ARG(0) = 0x44;
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x08953FC0u; f_0886A6D4(c);
    ARG(0) = *B(c->r[16] + 7);
    if (c->r[2] == 0) {
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0xE; c->r[31] = 0x08954020u; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) += 2;
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    ARG(0) = 1;
    c->r[5] = *B(c->r[16] + 6);
    *B(c->r[16] + 235) = 1;
    ARG(0) = 8;
    int eight = c->r[5] == ARG(0);
    ARG(0) = c->r[16];
    if (eight) { c->r[31] = 0x08953FF8u; f_0887CD7C(c); ARG(0) = c->r[16]; }
    c->r[5] = 6; c->r[31] = 0x08954004u; f_088616EC(c);
    frame_s0_out(c);
}

/* (obj): a new object 0x08822EAC (0x1D, 0) with +1 cleared, its +14, +24, +9, spot (+18, +22) and facing
 * (+11), moved 0x5C plus 0x08821368 & 0xF its way and down by another 0x08821368 & 0xF, +86 = 5 (s0, s1
 * kept, 0x20 frame). */
SFA_FUNC(089570D4, spawn_1d_scatter) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x1D;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0; c->r[31] = 0x089570F4u; f_08822EAC(c);
    c->r[17] = c->r[2];
    if (c->r[17] != 0) {
        *B(c->r[17] + 1) = 0;
        *B(c->r[17] + 14) = *B(c->r[16] + 14);
        *H(c->r[17] + 24) = *H(c->r[16] + 24);
        *B(c->r[17] + 9) = *B(c->r[16] + 9);
        *H(c->r[17] + 18) = *H(c->r[16] + 18);
        ARG(0) = (uint32_t)S16(c->r[16] + 22);
        *H(c->r[17] + 22) = (uint16_t)ARG(0); c->r[31] = 0x08957130u; f_08821368(c);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = (c->r[2] & 0xF) + 0x5C;
        *B(c->r[17] + 11) = (uint8_t)c->r[5];
        if (c->r[5] == 0) ARG(0) = 0 - ARG(0);
        c->r[5] = (uint32_t)S16(c->r[17] + 18);
        c->r[16] = (uint32_t)S16(c->r[17] + 22);
        ARG(0) = c->r[5] + ARG(0);
        *H(c->r[17] + 18) = (uint16_t)ARG(0); c->r[31] = 0x0895715Cu; f_08821368(c);
        ARG(0) = c->r[16] + (c->r[2] & 0xF);
        c->r[5] = 5;
        *H(c->r[17] + 22) = (uint16_t)ARG(0);
        *H(c->r[17] + 86) = 5;
    }
    tail_s0_s1(c);
}

void f_08962FE0(Cpu *c); void f_08962F28(Cpu *c); void f_08962EA8(Cpu *c); void f_089631C8(Cpu *c);
void f_08962D60(Cpu *c); void f_08962CD8(Cpu *c); void f_08861A14(Cpu *c); void f_08978890(Cpu *c);
void f_08987404(Cpu *c); void f_0887D144(Cpu *c); void f_0886D468(Cpu *c); void f_088370D8(Cpu *c);

/* Its inputs at +896, +848, +856 and +864 for 0x11, 1, 5 and 4. */
SFA_FUNC(08962B38, input_tail_moves_7708_b) {
    static const InputTail t = {
        { 0x380, 0x350, 0x358, 0x360 }, { 0x11, 1, 5, 4 },
        { f_08962FE0, f_08962F28, f_08962EA8, f_089631C8, f_08962D60, f_08962CD8 },
        { 0x08962B48u, 0x08962B58u, 0x08962B70u, 0x08962B80u, 0x08962B98u, 0x08962BA8u,
          0x08962BC0u, 0x08962BD0u, 0x08962BE0u, 0x08962BF0u, 0x08962C00u, 0x08962C10u } };
    input_tail_moves_at(c, &t);
}

/* (fighter): with its +912 set, +83 one down and below zero +7 one up, x (+18) the x of 0x08821330's
 * answer (+0x180 facing left), its speeds set (+96 0x60000, +100 0, +104 0, +108 -0x2800), 0x0887C408
 * (fighter, +337, 0x211) and 0x0886163C (fighter, 0x22) (s0 kept, 0x20 frame). */
SFA_FUNC(0896B898, by_390_count_83_place_163c_22) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 0x390);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { frame_s0_out(c); return; }
    ARG(0) = c->r[16] + 0x53;
    c->r[5] = (uint32_t)S8(ARG(0)) - 1;
    c->r[6] = c->r[5] << 24;
    *B(ARG(0)) = (uint8_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
    if ((int32_t)ARG(0) >= 0) { frame_s0_out(c); return; }
    c->r[5] = *B(c->r[16] + 7) + 1u;
    ARG(0) = c->r[16];
    *B(c->r[16] + 7) = (uint8_t)c->r[5]; c->r[31] = 0x0896B8ECu; f_08821330(c);
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = (uint32_t)S16(c->r[2] + 18);
    if (c->r[5] == 0) ARG(0) += 0x180;
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    *W(c->r[16] + 96) = 0x60000;
    *W(c->r[16] + 100) = 0;
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0xFFFFD800u;
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    *W(c->r[16] + 108) = 0xFFFFD800u;
    ARG(0) = c->r[16];
    c->r[6] = 0x211; c->r[31] = 0x0896B930u; f_0887C408(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x22; c->r[31] = 0x0896B93Cu; f_0886163C(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848; while its +77 is clear 0x0886DDCC; then +7 one up, 0x0887DD30 (fighter, 0x55),
 * its opponent (+92) put 0x60 ahead of it (+18, +22), 0x08861A14 (fighter, 3, 2) and 0x0886E3CC
 * (fighter, 9, 8) and (opponent, 9, 8) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08977310, after_1848_by_77_hold_dd30_55) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); c->r[31] = 0x0897732Cu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08977340u; f_0886DDCC(c); tail_s0_s1(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) = c->r[16];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x55; c->r[31] = 0x0897735Cu; f_0887DD30(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 22);
    *H(c->r[17] + 22) = (uint16_t)ARG(0);
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    *H(c->r[17] + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[17] + 18);
    c->r[6] = *B(c->r[16] + 11);
    ARG(0) = c->r[6] != 0 ? 0x60u : 0xFFFFFFA0u;
    ARG(0) = c->r[5] + ARG(0);
    *H(c->r[17] + 18) = (uint16_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 3;
    c->r[6] = 2; c->r[31] = 0x08977398u; f_08861A14(c);
    ARG(0) = c->r[16];
    c->r[5] = 9;
    c->r[6] = 8; c->r[31] = 0x089773A8u; f_0886E3CC(c);
    ARG(0) = c->r[17];
    c->r[5] = 9;
    c->r[6] = 8; c->r[31] = 0x089773B8u; f_0886E3CC(c);
    tail_s0_s1(c);
}

/* (fighter): 0x08864740 once bit 7 of its +75 is set; else with +77 clear 0x08978890; with +77 positive
 * +77 cleared, 0x0886B144 (fighter, 0x24) and 0x08861848; with bit 7 of +77 set +77 cleared, the round's
 * byte at 0x092E124B = 0x1E, 0x0887DD30 (fighter, 0x34) and 0x0886E3CC (fighter, 0xA, 0x14) and (its
 * opponent (+92), 0xA, 0x14) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08977E88, by_75_77_4740_8890_b144_dd30) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] &= 0x80;
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08977EB4u; f_08864740(c); tail_s0_s1(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    int set = ARG(0) != 0;
    ARG(0) &= 0x80;
    if (!set) { ARG(0) = c->r[16]; c->r[31] = 0x08977ED0u; f_08978890(c); tail_s0_s1(c); return; }
    c->r[5] = 0x092E0000u;
    if (ARG(0) == 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0x24; c->r[31] = 0x08977F34u; f_0886B144(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08977F3Cu; f_08861848(c);
        tail_s0_s1(c);
        return;
    }
    *B(c->r[16] + 77) = 0;
    ARG(0) = 0x1E;
    c->r[5] = 0x092E1228u;
    *B(c->r[5] + 35) = 0x1E;
    ARG(0) = c->r[16];
    c->r[5] = 0x34; c->r[31] = 0x08977EFCu; f_0887DD30(c);
    ARG(0) = c->r[16];
    c->r[5] = 0xA;
    c->r[6] = 0x14; c->r[31] = 0x08977F0Cu; f_0886E3CC(c);
    ARG(0) = c->r[17];
    c->r[5] = 0xA;
    c->r[6] = 0x14; c->r[31] = 0x08977F1Cu; f_0886E3CC(c);
    tail_s0_s1(c);
}

/* (fighter): 0x08987404; falling (+100 negative) to within 0x20 of its floor (+132) it lands (y on the
 * floor, +73 cleared) and 0x08864740; else from y 64 on with +238 set, +7 one up, +591 = 1, 0x0887D144,
 * 0x0886D468, 0x088370D8 and 0x088616EC (fighter, 0x21); otherwise 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0898595C, after_7404_land_4740_or_rise_16ec_21) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x08985970u; f_08987404(c);
    c->r[5] = *W(c->r[16] + 100);
    ARG(0) = (uint32_t)S16(c->r[16] + 22);
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        c->r[6] = c->r[5] - 0x20;
        c->r[6] = (int32_t)c->r[6] < (int32_t)ARG(0);
        int high = c->r[6] != 0;
        ARG(0) = (int32_t)ARG(0) < 64;
        if (!high) {
            ARG(0) = 0;
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
            *B(c->r[16] + 73) = 0;
            *H(c->r[16] + 20) = 0;
            ARG(0) = c->r[16]; c->r[31] = 0x089859ACu; f_08864740(c);
            frame_s0_out(c);
            return;
        }
    } else {
        ARG(0) = (int32_t)ARG(0) < 64;
    }
    int go = 0;
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 238);
        go = ARG(0) != 0;
    }
    if (!go) { ARG(0) = c->r[16]; c->r[31] = 0x089859D4u; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 1;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 591) = 1;
    ARG(0) = c->r[16]; c->r[31] = 0x089859F4u; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089859FCu; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08985A04u; f_088370D8(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x21; c->r[31] = 0x08985A10u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): +7 one up, 0x08821330, it faces right (+11 = 1) when (by bits 0..1 of its +362) bit 1 is
 * set, or with both clear it is not past 0xC0 right of that answer's x, else left; 0x0887CD7C, +237 = 1
 * with +81 set (else -1), 0x0887FD2C (fighter, 0x29 with bit 7 of +386 set, else -0x24, 0x72) and
 * 0x088616EC (fighter, 0x22) (s0 kept, 0x20 frame). */
SFA_FUNC(08985E90, face_by_362_cd7c_fd2c_16ec_22) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7) + 1u;
    *W(c->r[29] + 20) = c->r[31];
    *B(c->r[16] + 7) = (uint8_t)c->r[5]; c->r[31] = 0x08985EB0u; f_08821330(c);
    ARG(0) = *H(c->r[16] + 362);
    c->r[5] = c->r[2];
    c->r[6] = ARG(0) & 3;
    *B(c->r[16] + 11) = 0;
    if (c->r[6] != 0) {
        ARG(0) &= 2;
        int none = ARG(0) == 0;
        ARG(0) = 1;
        if (!none) *B(c->r[16] + 11) = 1;
    } else {
        ARG(0) = (uint32_t)S16(c->r[5] + 18);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) += 0xC0;
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        int past = ARG(0) != 0;
        ARG(0) = 1;
        if (!past) *B(c->r[16] + 11) = 1;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08985EFCu; f_0887CD7C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 81);
    ARG(0) = c->r[5] != 0 ? 1u : 0xFFFFFFFFu;
    *B(c->r[16] + 237) = (uint8_t)ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 386);
    ARG(0) = (int32_t)c->r[5] < 0 ? 0x29u : 0xFFFFFFDCu;
    c->r[5] = ARG(0);
    c->r[6] = 0x72;
    ARG(0) = c->r[16]; c->r[31] = 0x08985F30u; f_0887FD2C(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x22; c->r[31] = 0x08985F3Cu; f_088616EC(c);
    frame_s0_out(c);
}
