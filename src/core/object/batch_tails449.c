/* Longer character and object steps no scenario reaches, each written by hand from its translation,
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

void f_0887D144(Cpu *c); void f_0886D468(Cpu *c); void f_088370D8(Cpu *c); void f_08837098(Cpu *c);
void f_0882222C(Cpu *c); void f_088222C4(Cpu *c); void f_0882235C(Cpu *c); void f_088226E0(Cpu *c);
void f_088224DC(Cpu *c); void f_08847F2C(Cpu *c); void f_08847F90(Cpu *c); void f_08847FE4(Cpu *c);
void f_08848050(Cpu *c);

/* The fighters' set-up: 0x0882222C, 0x088222C4, 0x0882235C, the list at 0x092E22E8 = the four fighter
 * records (0x092E3EA0, 0x092E4338, 0x092E47D0, 0x092E4C68), then 0x088226E0 (1) and 0x088224DC (1)
 * (0x20 frame). */
SFA_FUNC(088221B8, set_up_fighter_list) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = 0x088221C8u; f_0882222C(c);
    c->r[31] = 0x088221D0u; f_088222C4(c);
    c->r[31] = 0x088221D8u; f_0882235C(c);
    ARG(0) = 0x092E3EA0u;
    c->r[5] = 0x092E0000u;
    *W(0x092E22E8u) = ARG(0);
    ARG(0) = 0x092E22E8u;
    c->r[5] = 0x092E4338u; *W(ARG(0) + 4) = c->r[5];
    c->r[5] = 0x092E47D0u; *W(ARG(0) + 8) = c->r[5];
    c->r[5] = 0x092E4C68u; *W(ARG(0) + 12) = c->r[5];
    ARG(0) = 1; c->r[31] = 0x08822218u; f_088226E0(c);
    ARG(0) = 1; c->r[31] = 0x08822220u; f_088224DC(c);
    frame_out(c);
}

/* (obj): step (+4) one up and set up: +38, +15, +14, +11, +9 cleared, at (60, 92), +24 = 7, +148 = 3,
 * +86 = 0x1D, +12 = 1, +13 = 0xD, +72 = 1. */
SFA_FUNC(0883FA20, next_set_up_at_60_92) {
    c->r[5] = *B(ARG(0) + 4);
    *H(ARG(0) + 38) = 0;
    c->r[5] += 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    *B(ARG(0) + 15) = 0;
    *B(ARG(0) + 14) = 0;
    c->r[5] = 0x3C;
    *B(ARG(0) + 11) = 0;
    c->r[6] = 0x5C;
    *H(ARG(0) + 18) = 0x3C;
    c->r[5] = 7;
    *H(ARG(0) + 22) = 0x5C;
    *H(ARG(0) + 24) = 7;
    c->r[5] = 3;
    *B(ARG(0) + 9) = 0;
    c->r[6] = 0x1D;
    *W(ARG(0) + 148) = 3;
    c->r[5] = 1;
    *H(ARG(0) + 86) = 0x1D;
    c->r[6] = 0xD;
    *B(ARG(0) + 12) = 1;
    *B(ARG(0) + 13) = 0xD;
    *B(ARG(0) + 72) = 1;
}

/* (obj): step (+4) one up and set up: shown (+1 = 1), +148 = 3, +86 = 0x21, +164 = 0, +24 = 6, +9 = 3,
 * +13, +12, +38, +11 cleared, +14 = 2, +84 = 1. */
SFA_FUNC(08844C14, next_set_up_86_21) {
    c->r[5] = *B(ARG(0) + 4);
    c->r[7] = 1;
    c->r[5] += 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    c->r[5] = 3;
    *B(ARG(0) + 1) = 1;
    c->r[8] = 0x21;
    *W(ARG(0) + 148) = 3;
    *H(ARG(0) + 86) = 0x21;
    c->r[5] = 6;
    *W(ARG(0) + 164) = 0;
    c->r[8] = 3;
    *H(ARG(0) + 24) = 6;
    c->r[6] = 0;
    *B(ARG(0) + 9) = 3;
    *B(ARG(0) + 13) = 0;
    c->r[5] = 0;
    *B(ARG(0) + 12) = 0;
    *H(ARG(0) + 38) = 0;
    c->r[6] = 2;
    *B(ARG(0) + 11) = 0;
    *B(ARG(0) + 14) = 2;
    *H(ARG(0) + 84) = 1;
}

/* (obj): every frame +136 takes the low byte of +98, and +98 eases 3 down while +94 is below 85 and 3 up
 * from 86 on; +94 counts 0..170. Only while +102 is clear. */
SFA_FUNC(08845D74, sway_98_by_94) {
    c->r[5] = (uint32_t)S16(ARG(0) + 102);
    if (c->r[5] != 0) return;
    c->r[6] = *H(ARG(0) + 98);
    c->r[5] = (uint32_t)S16(ARG(0) + 94);
    c->r[7] = c->r[6] & 0xFF;
    *B(ARG(0) + 136) = (uint8_t)c->r[7];
    c->r[7] = (int32_t)c->r[5] < 85;
    int down = c->r[7] != 0;
    c->r[7] = (int32_t)c->r[5] < 86;
    if (down) {
        c->r[6] -= 3;
        *H(ARG(0) + 98) = (uint16_t)c->r[6];
    } else {
        c->r[6] += 3;
        if (c->r[7] == 0) *H(ARG(0) + 98) = (uint16_t)c->r[6];
    }
    c->r[5] += 1;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 94) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    c->r[5] = (int32_t)c->r[5] < 171;
    if (c->r[5] == 0) *H(ARG(0) + 94) = 0;
}

/* (obj): step (+4) one up and set up: shown (+1 = 1), +148 = 3, +86 = 0x1D, +164 = 0, +24 = 5, +9 = 3,
 * +13, +12, +38, +11, +14 cleared, +84 = 0xCD. */
SFA_FUNC(08846948, next_set_up_84_cd) {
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
    *B(ARG(0) + 11) = 0;
    c->r[5] = 0xCD;
    *B(ARG(0) + 14) = 0;
    *H(ARG(0) + 84) = 0xCD;
}

/* The end of a routine with the object in s0 (0x20 frame): for a0 = 1, 2, 3 or 4, 0x08847F2C,
 * 0x08847F90, 0x08847FE4 or 0x08848050 on it; then 0x088215C4 when its +1 is set. */
SFA_FUNC(08847DF4, tail_by_a0_four_then_end) {
    static void (*const fns[4])(Cpu *) = { f_08847F2C, f_08847F90, f_08847FE4, f_08848050 };
    static const uint32_t backs[4] = { 0x08847E08u, 0x08847E24u, 0x08847E40u, 0x08847E5Cu };
    uint32_t k = ARG(0);
    c->r[5] = 1;
    for (uint32_t i = 1; i <= 4; i++) {
        int hit = k == i;
        if (i < 4) c->r[5] = i + 1;
        if (hit) { ARG(0) = c->r[16]; c->r[31] = backs[i - 1]; fns[i - 1](c); break; }
    }
    ARG(0) = *B(c->r[16] + 1);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08847E70u; f_088215C4(c); }
    frame_s0_out(c);
}

void f_08823220(Cpu *c); void f_088214E8(Cpu *c); void f_08821330(Cpu *c); void f_0887A10C(Cpu *c);
void f_08879C8C(Cpu *c); void f_0880AEA8(Cpu *c); void f_08823338(Cpu *c); void f_0882E0D0(Cpu *c);
void f_08821368(Cpu *c);

/* The end of a routine with the object in s0 (0x20 frame): for a0 other than 1, 0x08823220; else
 * 0x088219B0 unless the round's +37 or +52 is set, then 0x088214E8 (it, +96's low half) while its +96
 * is set, else 0x088215C4. */
SFA_FUNC(0884BC48, tail_by_a0_19b0_14e8) {
    c->r[5] = 1;
    int one = ARG(0) == 1;
    ARG(0) = 0x092E0000u;
    if (!one) { ARG(0) = c->r[16]; c->r[31] = 0x0884BCACu; f_08823220(c); frame_s0_out(c); return; }
    ARG(0) = 0x092E1228u;
    c->r[5] = (uint32_t)S8(ARG(0) + 37);
    ARG(0) = (uint32_t)S8(ARG(0) + 52);
    ARG(0) = c->r[5] | ARG(0);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0884BC74u; f_088219B0(c); }
    ARG(0) = *W(c->r[16] + 96);
    c->r[5] = ARG(0) << 16;
    if (ARG(0) != 0) {
        c->r[5] = (uint32_t)((int32_t)c->r[5] >> 16);
        ARG(0) = c->r[16]; c->r[31] = 0x0884BC9Cu; f_088214E8(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x0884BC88u; f_088215C4(c);
    }
    frame_s0_out(c);
}

/* (fighter): its +606 goes round 0..7, then 0x088616EC (fighter, the byte for it at 0x08A188F0, or at
 * 0x08A188F8 when its +696 is set) (0x20 frame). */
SFA_FUNC(0885BF54, round_606_16ec_by_696) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 606) + 1;
    *B(ARG(0) + 606) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S8(ARG(0) + 606);
    c->r[6] = (uint32_t)S8(ARG(0) + 696);
    c->r[5] &= 7;
    *B(ARG(0) + 606) = (uint8_t)c->r[5];
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (uint32_t)S8(ARG(0) + 606);
    if (c->r[6] != 0) { c->r[6] = 0x08A188F8u; c->r[31] = 0x0885BFB4u; }
    else { c->r[6] = 0x08A188F0u; c->r[31] = 0x0885BF94u; }
    c->r[5] = *B(c->r[5] + c->r[6]);
    f_088616EC(c);
    frame_out(c);
}

/* (fighter): 0x08821330; while its x is within -0x40..0x1BF of what that answers, x (+16) 0x30000 its
 * way (+11); then 0x08861848 (0x20 frame). */
SFA_FUNC(0885F620, step_x_30000_near_1330) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0885F634u; f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    c->r[5] = (uint32_t)S16(c->r[2] + 18);
    ARG(0) = ARG(0) - c->r[5] + 0x40;
    ARG(0) = (int32_t)ARG(0) < 512;
    if (ARG(0) != 0) {
        c->r[6] = *B(c->r[16] + 11);
        c->r[5] = *W(c->r[16] + 16);
        ARG(0) = 0x30000;
        ARG(0) = c->r[6] != 0 ? c->r[5] + ARG(0) : c->r[5] - ARG(0);
        *W(c->r[16] + 16) = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0885F67Cu; f_08861848(c);
    frame_s0_out(c);
}

/* (_, pair): the +769 of the pair's first (+136) from the +126 of the fighter record at 0x092E4338; the
 * second's (+140) +769 the sum of the +126 of 0x092E47D0 and 0x092E4C68 (99 at most), and its +357 the
 * greater of that and itself. */
SFA_FUNC(0886B5D8, set_769_from_records) {
    c->r[6] = 0x092E0000u;
    ARG(0) = *W(c->r[5] + 136);
    c->r[6] = 0x092E4338u;
    c->r[6] = (uint32_t)S8(c->r[6] + 126);
    c->r[7] = 0x092E0000u;
    *B(ARG(0) + 769) = (uint8_t)c->r[6];
    c->r[5] = *W(c->r[5] + 140);
    ARG(0) = 0x092E47D0u;
    c->r[6] = 0x092E0000u;
    ARG(0) = (uint32_t)S8(ARG(0) + 126);
    c->r[6] = 0x092E4C68u;
    c->r[6] = (uint32_t)S8(c->r[6] + 126);
    ARG(0) += c->r[6];
    c->r[6] = (int32_t)ARG(0) < 99;
    if (c->r[6] == 0) ARG(0) = 0x63;
    c->r[6] = (uint32_t)S8(c->r[5] + 357);
    *B(c->r[5] + 769) = (uint8_t)ARG(0);
    c->r[6] = (int32_t)c->r[6] < (int32_t)ARG(0);
    if (c->r[6] != 0) *B(c->r[5] + 357) = (uint8_t)ARG(0);
}

/* (fighter, rec): 0x08879C8C (fighter, rec + 2) when the rec's half-word is below 0x08821368's answer &
 * 0x1F, else 0x0887A10C (fighter, rec + 2) (s0..s2 kept, 0x20 frame). */
SFA_FUNC(08879B94, by_random_9c8c_or_a10c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[6] = (uint32_t)S16(c->r[5]);
    c->r[17] = ARG(0);
    c->r[16] = c->r[5] + 2;
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[18] = c->r[6] & 0xFFFF;
    c->r[31] = 0x08879BBCu; f_08821368(c);
    ARG(0) = c->r[2] & 0x1F;
    ARG(0) = (int32_t)c->r[18] < (int32_t)ARG(0);
    int below = ARG(0) != 0;
    ARG(0) = c->r[17];
    c->r[5] = c->r[16];
    if (below) { c->r[31] = 0x08879BE8u; f_08879C8C(c); }
    else { c->r[31] = 0x08879BD8u; f_0887A10C(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (obj): +5 one up, shown (+1 = 1), 0x0880AEA8 (0, the 32-byte record for the round's +102 at
 * 0x08A258E8, 0, 30, 1), an object 0x08823338 (4, 2), then 0x0882E0D0 (0x30 frame). */
SFA_FUNC(088867A0, show_aea8_by_round_102) {
    c->r[29] -= 0x30;
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = 1;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    *B(ARG(0) + 1) = 1;
    ARG(0) = 0x092E1228u;
    c->r[5] = (uint32_t)S16(ARG(0) + 102);
    c->r[6] = 0x08A258E8u;
    c->r[5] = (c->r[5] << 5) + c->r[6];
    ARG(0) = 0;
    c->r[6] = 0;
    c->r[7] = 0x1E;
    *W(c->r[29] + 32) = c->r[31];
    c->r[8] = 1; c->r[31] = 0x088867ECu; f_0880AEA8(c);
    ARG(0) = 4; c->r[5] = 2; c->r[31] = 0x088867F8u; f_08823338(c);
    c->r[31] = 0x08886800u; f_0882E0D0(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

void f_0880A6CC(Cpu *c); void f_088EB790(Cpu *c); void f_08908C04(Cpu *c); void f_0886B68C(Cpu *c);

/* The end of a routine with the record in s0 (s0 kept at 32, 0x30 frame): 0x0880A6CC (the word at
 * 0x08A3F698, 2, 0x90, 0x60, 0xA when a0's +46 is set, else 0xB), then +129 = 1 and +93 cleared unless
 * 0x088EB790 (3) says so. */
SFA_FUNC(088EB960, tail_a6cc_by_46_b790) {
    c->r[5] = (uint32_t)S8(ARG(0) + 46);
    ARG(0) = *W(0x08A3F698u);
    c->r[5] = c->r[5] != 0;
    uint32_t k = c->r[5] ? 0xA : 0xB, back = c->r[5] ? 0x088EB9A0u : 0x088EB984u;
    c->r[5] = 2;
    c->r[6] = 0x90;
    c->r[7] = 0x60;
    c->r[8] = k; c->r[31] = back; f_0880A6CC(c);
    ARG(0) = 3; c->r[31] = 0x088EBA44u; f_088EB790(c);
    int yes = c->r[2] != 0;
    ARG(0) = 1;
    if (!yes) { *B(c->r[16] + 129) = 1; *B(c->r[16] + 93) = 0; }
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* The byte at 0x08A3F7A2 = 0x34 + the byte at 0x09523A89; 0x0880A6CC (0x08A3F7A2, 1, 0xC0, the +9 of the
 * 11-byte entry for the byte at 0x095239AF in the table at 0x08A3EA34, 0xB) (0x30 frame). */
SFA_FUNC(088ED0E0, text_by_39af_a6cc) {
    c->r[29] -= 0x30;
    ARG(0) = 0x09523980u;
    c->r[5] = (uint32_t)S8(ARG(0) + 47);
    c->r[6] = c->r[5] << 3;
    c->r[6] = c->r[5] + c->r[6];
    c->r[6] = c->r[5] + c->r[6];
    c->r[5] = c->r[5] + c->r[6];
    c->r[6] = 0x08A3EA34u;
    ARG(0) = (uint32_t)S8(ARG(0) + 265);
    c->r[5] += c->r[6];
    c->r[7] = *B(c->r[5] + 9);
    ARG(0) += 0x34;
    c->r[5] = 0x08A40000u;
    *B(0x08A3F7A2u) = (uint8_t)ARG(0);
    ARG(0) = 0x08A3F7A2u;
    c->r[5] = 1;
    c->r[6] = 0xC0;
    *W(c->r[29] + 32) = c->r[31];
    c->r[8] = 0xB; c->r[31] = 0x088ED138u; f_0880A6CC(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (fighter): its count at +82 one down; once it is below zero, step 5, +82 = 120, its place (+18, +22)
 * kept at +0x334 and 0x0886163C (fighter, 0x15); else 0x08861848 (0x20 frame). */
SFA_FUNC(088F6458, count_82_keep_place_163c) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x088F64B8u; f_08861848(c); frame_out(c); return; }
    c->r[5] = 5;
    *B(ARG(0) + 7) = 5;
    c->r[6] = 0x78;
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    *H(ARG(0) + 82) = 0x78;
    c->r[6] = ARG(0) + 0x334;
    *H(c->r[6]) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 22);
    *H(c->r[6] + 2) = (uint16_t)c->r[5];
    c->r[5] = 0x15; c->r[31] = 0x088F64A4u; f_0886163C(c);
    frame_out(c);
}

/* (fighter): the high byte of +82 = 6, +7 one up, 0x0887D144, 0x0886D468, 0x088370D8, then 0x088616EC
 * (fighter, 0x12 + +194) (0x20 frame). */
SFA_FUNC(088FE72C, set_82_high_6_four_calls_12) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) &= 0xFF;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = c->r[5] + 1;
    c->r[5] = (uint32_t)S16(c->r[16] + 82);
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] | 0x600;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x088FE768u; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[31] = 0x088FE770u; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x088FE778u; f_088370D8(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x12) & 0xFFFF;
    c->r[31] = 0x088FE78Cu; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848; when its +76 is set, +7 one up, +237 cleared and +573 = 0 (when +81 is set) or
 * the byte for its +194 at 0x08A4BB40 (0x20 frame). */
SFA_FUNC(088FE80C, f61848_if_76_573_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x088FE820u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 237) = 0;
        if (c->r[5] != 0) *B(c->r[16] + 573) = 0;
        else {
            ARG(0) = (uint32_t)S8(c->r[16] + 194);
            c->r[5] = 0x08A4BB40u;
            ARG(0) = *B(ARG(0) + c->r[5]);
            *B(c->r[16] + 573) = (uint8_t)ARG(0);
        }
    }
    frame_s0_out(c);
}

/* (fighter): 0x08908C04; once y (+22) is not past its floor (+132), +7 one up, it lands there (+73, +20
 * cleared) and 0x0886B68C (fighter, 0x61); then 0x0886DDCC (0x20 frame). */
SFA_FUNC(089084F4, f8c04_land_b68c_61) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08908508u; f_08908C04(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 7);
        c->r[6] = 0;
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *B(c->r[16] + 73) = 0;
        ARG(0) = 0;
        *H(c->r[16] + 20) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x61; c->r[31] = 0x08908548u; f_0886B68C(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08908550u; f_0886DDCC(c);
    frame_s0_out(c);
}

void f_08913018(Cpu *c); void f_08864888(Cpu *c); void f_0891B994(Cpu *c); void f_0891DD70(Cpu *c);


/* (fighter): 0x08861848; when its list's (+296) +1 is set, +7 one up, in the air (+73 = 1), +100 =
 * 0x20000, +108 = -0x1000 and the low byte of +82 cleared (0x20 frame). */
SFA_FUNC(0890E8C8, f61848_jump_by_296) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0890E8DCu; f_08861848(c);
    ARG(0) = *W(c->r[16] + 296);
    ARG(0) = *B(ARG(0) + 1);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
        ARG(0) = 0x20000;
        c->r[5] = (uint32_t)S16(c->r[16] + 82);
        c->r[6] = 0xFFFFF000u;
        *W(c->r[16] + 100) = 0x20000;
        *W(c->r[16] + 108) = 0xFFFFF000u;
        ARG(0) = c->r[5] & 0xFF00;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
    }
    frame_s0_out(c);
}

/* (fighter): 0x08913018; when it is falling (+100 below zero) and y (+22) is above its floor (+132),
 * 0x08864888; else 0x08861848 (0x20 frame). */
SFA_FUNC(08912F48, f3018_falling_4888) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08912F5Cu; f_08913018(c);
    ARG(0) = *W(c->r[16] + 100);
    c->r[5] = 0x80000000u;
    ARG(0) &= c->r[5];
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08912FACu; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08912F8Cu; f_08864888(c); }
    else { ARG(0) = c->r[16]; c->r[31] = 0x08912F9Cu; f_08861848(c); }
    frame_s0_out(c);
}

/* (fighter): 0x08861848; 0x0886469C when bit 7 of its +75 is set; else, when its +77 is set, +77
 * cleared and x (+18) 16 its way (+11) (0x20 frame). */
SFA_FUNC(08914AF4, f61848_469c_or_step_16) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08914B08u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08914B20u; f_0886469C(c); frame_s0_out(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        *B(c->r[16] + 77) = 0;
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        c->r[6] = *B(c->r[16] + 11);
        ARG(0) = c->r[6] == 0 ? 0xFFFFFFF0u : 0x10;
        ARG(0) = c->r[5] + ARG(0);
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
    }
    frame_s0_out(c);
}

/* (fighter): 0x0891B994 and 0x0891DD70; once it is falling (+100 below zero) or bit 7 of its +75 is set,
 * +7 one up and 0x088616EC (fighter, 0xA); else 0x08861848 (0x20 frame). */
SFA_FUNC(08919B78, b994_dd70_falling_16ec_a) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08919B8Cu; f_0891B994(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08919B94u; f_0891DD70(c);
    ARG(0) = *W(c->r[16] + 100);
    c->r[5] = 0x80000000u;
    ARG(0) &= c->r[5];
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x08919BBCu; f_08861848(c); frame_s0_out(c); return; }
    }
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) = c->r[16];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = 0xA; c->r[31] = 0x08919BE0u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): +77 cleared and +656 = 0x1F when +77 is set; then, when bit 7 of its +75 is set, +6 one
 * up, x (+18) from +104 and 0x088616EC (fighter, 0x1C); else 0x08861848 (0x20 frame). */
SFA_FUNC(0891FC48, clear_77_by_75_x_from_104) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    int set = c->r[5] != 0;
    c->r[5] = 0x1F;
    if (set) { *B(ARG(0) + 77) = 0; *B(ARG(0) + 656) = 0x1F; }
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    int high = (int32_t)c->r[5] < 0;
    c->r[5] = ARG(0);
    if (!high) { c->r[31] = 0x0891FCA8u; f_08861848(c); frame_out(c); return; }
    ARG(0) = *B(c->r[5] + 6) + 1u;
    c->r[6] = c->r[5] + 0x68;
    *B(c->r[5] + 6) = (uint8_t)ARG(0);
    c->r[6] = *H(c->r[6]);
    ARG(0) = c->r[5];
    *H(c->r[5] + 18) = (uint16_t)c->r[6];
    c->r[5] = 0x1C; c->r[31] = 0x0891FC94u; f_088616EC(c);
    frame_out(c);
}

void f_0887FD2C(Cpu *c); void f_08880034(Cpu *c); void f_0886E3CC(Cpu *c);

/* (fighter): its count at +82 one down, x (+18) shaken about +108 by the half-word for the count's low
 * two bits at 0x08A6A364; at zero, x back to +108, +7 one up and pushed (+96 -0x20000, +104 0x5C00). */
SFA_FUNC(08924EF0, shake_82_then_push_a364) {
    c->r[6] = (uint32_t)S16(ARG(0) + 82);
    c->r[5] = *W(ARG(0) + 108);
    c->r[6] -= 1;
    c->r[7] = c->r[6] & 3;
    c->r[8] = 0x08A70000u;
    c->r[7] += c->r[7];
    c->r[8] = 0x08A6A364u;
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    c->r[6] = c->r[7] + c->r[8];
    c->r[6] = (uint32_t)S16(c->r[6]);
    c->r[7] = (uint32_t)S16(ARG(0) + 82);
    c->r[6] = c->r[5] + c->r[6];
    *H(ARG(0) + 18) = (uint16_t)c->r[6];
    if (c->r[7] != 0) return;
    c->r[6] = *B(ARG(0) + 7);
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = c->r[6] + 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = 0xFFFE0000u;
    c->r[6] = 0x5C00;
    *W(ARG(0) + 96) = 0xFFFE0000u;
    *W(ARG(0) + 104) = 0x5C00;
}

/* (fighter): 0x08861848; when its +77 is set, +7 one up, x (+18) 10 its way (+11) and in the air (+73
 * = 1) (0x20 frame). */
SFA_FUNC(089269DC, f61848_if_77_hop_10) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089269F0u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        ARG(0) += c->r[5] != 0 ? 0xA : 0xFFFFFFF6u;
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        ARG(0) = 1;
        *B(c->r[16] + 73) = 1;
    }
    frame_s0_out(c);
}

/* (fighter): when its +76 is set, +7 one up, +237 = 1 when +81 is set (else -1) and fn (fighter, a, b);
 * then 0x08861848 (0x20 frame). Two copies. */
static void if_76_up_237_call_at(Cpu *c, void (*fn)(Cpu *), uint32_t a, uint32_t b, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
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
        c->r[5] = a;
        c->r[6] = b; c->r[31] = b1; fn(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b2; f_08861848(c);
    frame_s0_out(c);
}
SFA_FUNC(0892717C, if_76_up_fd2c_61) { if_76_up_237_call_at(c, f_0887FD2C, 0xFFFFFFD8u, 0x61, 0x089271CCu, 0x089271D4u); }
SFA_FUNC(08927970, if_76_up_0034_47) { if_76_up_237_call_at(c, f_08880034, 0x10, 0x47, 0x089279C0u, 0x089279C8u); }

/* (fighter): when its +77 is set, +7 one up, +237 = -1, +82 = 50, 0x0887FD2C (fighter, -37, 0x41) and
 * 0x0886E3CC (fighter, 6, 0x22); then 0x08861848 (0x20 frame). */
SFA_FUNC(0892C620, if_77_fd2c_41_e3cc) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xFFFFFFFFu;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x32;
        *B(c->r[16] + 237) = 0xFF;
        *H(c->r[16] + 82) = 0x32;
        ARG(0) = c->r[16]; c->r[5] = 0xFFFFFFDBu; c->r[6] = 0x41; c->r[31] = 0x0892C664u; f_0887FD2C(c);
        ARG(0) = c->r[16]; c->r[5] = 6; c->r[6] = 0x22; c->r[31] = 0x0892C674u; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0892C67Cu; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): its four speeds (+96, +100, +104, +108) from the 16-byte entry at 0x08A6BB90 for its
 * buttons (+752: none, bit 1, or bit 0 alone), +96 and +104 turned round when it faces right (+11). */
SFA_FUNC(0892E10C, speeds_by_752_bb90) {
    c->r[6] = *H(ARG(0) + 752);
    c->r[7] = c->r[6] & 3;
    c->r[5] = 0;
    if (c->r[7] != 0) {
        c->r[6] &= 2;
        c->r[5] = 4;
        if (c->r[6] == 0) c->r[5] = 8;
    }
    c->r[6] = 0x08A70000u;
    c->r[5] <<= 2;
    c->r[6] = 0x08A6BB90u;
    c->r[5] += c->r[6];
    c->r[6] = *W(c->r[5] + 4);
    *W(ARG(0) + 100) = c->r[6];
    c->r[6] = *W(c->r[5] + 12);
    c->r[7] = *B(ARG(0) + 11);
    *W(ARG(0) + 108) = c->r[6];
    c->r[6] = *W(c->r[5]);
    c->r[5] = *W(c->r[5] + 8);
    if (c->r[7] != 0) { c->r[6] = 0 - c->r[6]; c->r[5] = 0 - c->r[5]; }
    *W(ARG(0) + 96) = c->r[6];
    *W(ARG(0) + 104) = c->r[5];
}

void f_08861724(Cpu *c); void f_089376A8(Cpu *c); void f_08864740(Cpu *c); void f_0887C408(Cpu *c);
void f_0886E17C(Cpu *c); void f_08876998(Cpu *c);

/* (fighter): 0x08861848; when its +77 is set, +7 one up, in the air (+73 = 1) and its speeds set (+96
 * 0x18000, +100 0x78000, +108 -0x6000) (0x20 frame). */
SFA_FUNC(08930C2C, f61848_if_77_jump_78000) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08930C40u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x18000;
        *B(c->r[16] + 73) = 1;
        *W(c->r[16] + 96) = 0x18000;
        ARG(0) = 0x78000;
        c->r[5] = 0xFFFFA000u;
        *W(c->r[16] + 100) = 0x78000;
        *W(c->r[16] + 108) = 0xFFFFA000u;
    }
    frame_s0_out(c);
}

/* (fighter): its count at +82 one down; when it runs out, +7 one up, in the air (+73 = 1), +100 =
 * 0x28000, +108 = -0x4800 and 0x08861724 (fighter, 0x15) (0x20 frame). */
SFA_FUNC(08934668, count_82_jump_1724) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x52;
    c->r[6] = (uint32_t)S8(c->r[5]) - 1;
    c->r[7] = c->r[6] << 24;
    *B(c->r[5]) = (uint8_t)c->r[6];
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 24);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        c->r[6] = 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x28000;
        *B(ARG(0) + 73) = 1;
        c->r[6] = 0xFFFFB800u;
        *W(ARG(0) + 100) = 0x28000;
        *W(ARG(0) + 108) = 0xFFFFB800u;
        c->r[5] = 0x15; c->r[31] = 0x089346C0u; f_08861724(c);
    }
    frame_out(c);
}

/* (fighter): 0x089376A8; once y (+22) is above its floor (+132), it lands (+73, +16, +20 cleared, y the
 * floor, +7 one up), 0x0887C614, facing (+11) from +697 and 0x08864740 (0x20 frame). */
SFA_FUNC(08938240, f76a8_land_c614_4740) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08938254u; f_089376A8(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *H(c->r[16] + 16) = 0;
        *H(c->r[16] + 20) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x0893828Cu; f_0887C614(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        ARG(0) = c->r[16];
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        c->r[31] = 0x0893829Cu; f_08864740(c);
    }
    frame_s0_out(c);
}

/* (fighter): 0x089376A8 and 0x08861848; when its +77 is set, +7 one up, +77 cleared, and when its owner's
 * (+92) +698 is set +656 = 0x17 and 0x0887C408 (fighter, +337, 0x207); then 0x0886E17C (0x20 frame). */
SFA_FUNC(089395B8, f76a8_61848_if_77_c408_207) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089395CCu; f_089376A8(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089395D4u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = *W(c->r[16] + 92);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 77) = 0;
        ARG(0) = (uint32_t)S8(c->r[5] + 698);
        int set = ARG(0) != 0;
        ARG(0) = 0x17;
        if (set) {
            c->r[5] = (uint32_t)S8(c->r[16] + 337);
            *B(c->r[16] + 656) = 0x17;
            ARG(0) = c->r[16];
            c->r[6] = 0x207; c->r[31] = 0x08939614u; f_0887C408(c);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0893961Cu; f_0886E17C(c);
    frame_s0_out(c);
}

/* (fighter): +78 = 1 when bit 1 of +752 is set (else -1), +236 = 2, +235 cleared, steps 1, 0, 7, 0,
 * facing (+11) from +697, +196..+199 cleared. */
SFA_FUNC(089399E4, steps_1_0_7_by_752) {
    c->r[5] = *H(ARG(0) + 752) & 2;
    c->r[5] = c->r[5] != 0 ? 1 : 0xFFFFFFFFu;
    *B(ARG(0) + 78) = (uint8_t)c->r[5];
    c->r[5] = 2;
    *B(ARG(0) + 236) = 2;
    c->r[5] = 1;
    *B(ARG(0) + 235) = 0;
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 5) = 0;
    c->r[5] = 7;
    c->r[6] = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 6) = 7;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 11) = (uint8_t)c->r[6];
    *B(ARG(0) + 196) = 0;
    *B(ARG(0) + 197) = 0;
    *B(ARG(0) + 198) = 0;
    *B(ARG(0) + 199) = 0;
}

/* (obj): +128 = word +112 of the list for its +346 at 0x08A746E4, 0x0887C408 (its owner +88, the owner's
 * +337, 0x220), then 0x08876998 (0x20 frame). */
SFA_FUNC(08941A4C, pick_128_c408_220) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 346);
    c->r[6] = 0x08A70000u;
    ARG(0) <<= 2;
    c->r[6] = 0x08A746E4u;
    c->r[5] = (uint32_t)S16(c->r[16] + 112);
    ARG(0) += c->r[6];
    ARG(0) = *W(ARG(0));
    c->r[5] <<= 2;
    ARG(0) += c->r[5];
    ARG(0) = *W(ARG(0));
    c->r[5] = *W(c->r[16] + 88);
    *W(c->r[16] + 128) = ARG(0);
    ARG(0) = c->r[5];
    c->r[5] = (uint32_t)S8(c->r[5] + 337);
    *W(c->r[29] + 20) = c->r[31];
    c->r[6] = 0x220; c->r[31] = 0x08941A9Cu; f_0887C408(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08941AA4u; f_08876998(c);
    frame_s0_out(c);
}

void f_0882196C(Cpu *c); void f_0886E294(Cpu *c);

/* (obj): +78 = 1 when its x (+18) is past its owner's (+88), else 0; when that changes, 0x0882196C
 * (obj, the word for it at 0x08A739BC) (0x20 frame). */
SFA_FUNC(08942564, side_of_owner_picture) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = *H(ARG(0) + 18);
    c->r[7] = *H(c->r[5] + 18);
    c->r[5] = 0;
    c->r[6] = (int32_t)c->r[7] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] != 0) c->r[5] = 1;
    c->r[6] = (uint32_t)S8(ARG(0) + 78);
    if (c->r[6] != c->r[5]) {
        *B(ARG(0) + 78) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)S8(ARG(0) + 78);
        c->r[6] = 0x08A739BCu;
        c->r[5] = *W((c->r[5] << 2) + c->r[6]);
        c->r[31] = 0x089425BCu; f_0882196C(c);
    }
    frame_out(c);
}

/* (fighter): 0x08862004; once +100 is below zero, step 5, +108 = -0x18000 (-0x9000 when +194 is clear)
 * and 0x088616EC (fighter, 0xB); then 0x0886DDCC (0x20 frame). */
SFA_FUNC(08944B50, f2004_falling_step_5_16ec_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08944B64u; f_08862004(c);
    ARG(0) = *W(c->r[16] + 100);
    int up = (int32_t)ARG(0) >= 0;
    ARG(0) = 5;
    if (!up) {
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        *B(c->r[16] + 7) = 5;
        ARG(0) = c->r[5] != 0 ? 0xFFFE8000u : 0xFFFF7000u;
        *W(c->r[16] + 108) = ARG(0);
        ARG(0) = c->r[16]; c->r[5] = 0xB; c->r[31] = 0x08944BA4u; f_088616EC(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08944BACu; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (obj): set up from the 8-byte entry for its +78 at 0x08A76388: x (+18), facing (+11), +73 and +82;
 * y (+22) = 16, +14 = 2, +9, +12 and +13 cleared. */
SFA_FUNC(08948120, set_up_by_78_6388) {
    c->r[5] = (uint32_t)S8(ARG(0) + 78);
    c->r[6] = 0x08A70000u;
    c->r[5] <<= 3;
    c->r[6] = 0x08A76388u;
    c->r[5] += c->r[6];
    c->r[6] = (uint32_t)S16(c->r[5]);
    c->r[7] = 0x10;
    *H(ARG(0) + 18) = (uint16_t)c->r[6];
    c->r[5] += 2;
    *H(ARG(0) + 22) = 0x10;
    c->r[6] = (uint32_t)S16(c->r[5]);
    c->r[5] += 2;
    *B(ARG(0) + 11) = (uint8_t)c->r[6];
    c->r[6] = 2;
    *B(ARG(0) + 9) = 0;
    *B(ARG(0) + 14) = 2;
    c->r[6] = (uint32_t)S16(c->r[5]);
    c->r[5] += 2;
    *B(ARG(0) + 73) = (uint8_t)c->r[6];
    *B(ARG(0) + 13) = 0;
    *B(ARG(0) + 12) = 0;
    c->r[5] = (uint32_t)S16(c->r[5]);
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
}

/* (fighter): 0x08861848; when its +77 is set, +7 one up, +237 = 1 when +81 is set (else -1) and
 * 0x0887FD2C (fighter, -53, 0x37) (0x20 frame). */
SFA_FUNC(0894B830, f61848_if_77_fd2c_37) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0894B844u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0xFFFFFFCBu;
        c->r[6] = 0x37; c->r[31] = 0x0894B888u; f_0887FD2C(c);
    }
    frame_s0_out(c);
}

/* (fighter): 0x08861848; unless its flag byte is set, step 3, +237 cleared and +573 the byte in the
 * table given for its +194 (or for what 0x0886E294 answers when its +81 is set) (0x20 frame). Two
 * copies. */
static void f61848_step_3_573_at(Cpu *c, int flag, uint32_t table, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + flag);
    int set = ARG(0) != 0;
    ARG(0) = 3;
    if (!set) {
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        *B(c->r[16] + 7) = 3;
        if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = b2; f_0886E294(c); ARG(0) = c->r[2]; }
        else ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = table;
        ARG(0) += c->r[5];
        ARG(0) = (uint32_t)S8(ARG(0));
        *B(c->r[16] + 237) = 0;
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
    }
    frame_s0_out(c);
}
SFA_FUNC(089517B8, f61848_step_3_573_e904) { f61848_step_3_573_at(c, 76, 0x08A7E904u, 0x089517CCu, 0x089517ECu); }
SFA_FUNC(08951A60, f61848_step_3_573_e950) { f61848_step_3_573_at(c, 77, 0x08A7E950u, 0x08951A74u, 0x08951A94u); }

void f_0886175C(Cpu *c); void f_0886BF84(Cpu *c); void f_0886DB94(Cpu *c); void f_08961448(Cpu *c);

/* (fighter): its script (+28): at an entry with bit 6 of +1 set, +75 = -1; else the script moves on by
 * 10 x the entry's +6 and 0x0886175C (0x20 frame). */
SFA_FUNC(08951D28, script_next_175c) {
    c->r[29] -= 0x20;
    c->r[6] = *W(ARG(0) + 28);
    c->r[5] = (uint32_t)S8(c->r[6] + 1);
    *W(c->r[29] + 16) = c->r[31];
    c->r[7] = c->r[5] & 0x40;
    if (c->r[7] != 0) { c->r[5] = 0xFFFFFFFFu; *B(ARG(0) + 75) = 0xFF; frame_out(c); return; }
    c->r[7] = (uint32_t)S16(c->r[6] + 6);
    c->r[5] &= 0x80;
    c->r[8] = c->r[7] << 3;
    c->r[8] = c->r[7] + c->r[8];
    c->r[7] = c->r[7] + c->r[8];
    c->r[6] += c->r[7];
    *W(ARG(0) + 28) = c->r[6];
    c->r[31] = c->r[5] == 0 ? 0x08951D8Cu : 0x08951D78u; f_0886175C(c);
    frame_out(c);
}

/* (fighter): v0 = 1 after steps 1, 0, 7, 0, +236 cleared, facing (+11) from +697 and 0x0886DB94 when
 * 0x0886BF84 says so; else v0 = 0 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08953460, bf84_steps_1_0_7_db94) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 0;
    c->r[31] = 0x0895347Cu; f_0886BF84(c);
    int yes = c->r[2] != 0;
    ARG(0) = 1;
    if (yes) {
        *B(c->r[16] + 4) = 1;
        ARG(0) = 7;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 7;
        ARG(0) = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 7) = 0;
        *B(c->r[16] + 236) = 0;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        c->r[17] = 1;
        ARG(0) = c->r[16]; c->r[31] = 0x089534B0u; f_0886DB94(c);
    }
    c->r[2] = c->r[17];
    tail_s0_s1(c);
}

/* (obj): its four speeds (+96, +104, +100, +108) from the 16-byte entry for its +3 at 0x08A8330C, +96
 * and +104 turned round when it faces right (+11 set). */
SFA_FUNC(08957780, speeds_by_3_330c) {
    c->r[5] = *B(ARG(0) + 3);
    c->r[6] = 0x08A80000u;
    c->r[5] <<= 4;
    c->r[6] = 0x08A8330Cu;
    c->r[5] += c->r[6];
    c->r[6] = *W(c->r[5]);      *W(ARG(0) + 96) = c->r[6];
    c->r[6] = *W(c->r[5] + 4);  *W(ARG(0) + 104) = c->r[6];
    c->r[6] = *W(c->r[5] + 8);
    c->r[7] = *B(ARG(0) + 11);
    *W(ARG(0) + 100) = c->r[6];
    c->r[5] = *W(c->r[5] + 12);
    *W(ARG(0) + 108) = c->r[5];
    if (c->r[7] == 0) return;
    c->r[5] = *W(ARG(0) + 96);
    c->r[6] = *W(ARG(0) + 104);
    c->r[5] = 0 - c->r[5];
    *W(ARG(0) + 96) = c->r[5];
    c->r[5] = 0 - c->r[6];
    *W(ARG(0) + 104) = c->r[5];
}

/* (fighter): when its +77 is set, 0x0886E3CC (fighter, 8, 8) and (its owner +92, 8, 8), +7 one up,
 * 0x0886B68C (fighter, 0x2A) and 0x0886B144 (fighter, 0x29); then 0x08861848 (0x20 frame). */
SFA_FUNC(0895A3C8, if_77_two_e3cc_b68c_b144) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[5] = 8; c->r[6] = 8; c->r[31] = 0x0895A3F0u; f_0886E3CC(c);
        ARG(0) = *W(c->r[16] + 92); c->r[5] = 8; c->r[6] = 8; c->r[31] = 0x0895A400u; f_0886E3CC(c);
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x2A; c->r[31] = 0x0895A418u; f_0886B68C(c);
        ARG(0) = c->r[16]; c->r[5] = 0x29; c->r[31] = 0x0895A424u; f_0886B144(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0895A42Cu; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848; when its +77 is set, +196 one up, in the air (+73 = 1) and its speeds set (+96
 * 0x10000, +100 0x40000, +104 0, +108 -0x7000); then 0x0886DDCC (0x20 frame). */
SFA_FUNC(0895DEEC, f61848_if_77_jump_196) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0895DF00u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 196);
        c->r[5] = 0x10000;
        ARG(0) += 1;
        *B(c->r[16] + 196) = (uint8_t)ARG(0);
        *W(c->r[16] + 96) = 0x10000;
        ARG(0) = 0x40000;
        *W(c->r[16] + 100) = 0x40000;
        ARG(0) = 0xFFFF9000u;
        *W(c->r[16] + 104) = 0;
        c->r[5] = 1;
        *W(c->r[16] + 108) = 0xFFFF9000u;
        *B(c->r[16] + 73) = 1;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0895DF44u; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (fighter): +74 = 1 and 0x08861848 when its +77 is set; then 0x08961448, and 0x08864740 when that
 * answers below zero and y (+22) is not past its floor (+132), else 0x08861848 (0x20 frame). */
SFA_FUNC(0895E3B8, if_77_74_then_1448_4740) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = 1;
        *B(c->r[16] + 74) = 1;
        ARG(0) = c->r[16]; c->r[31] = 0x0895E3E0u; f_08861848(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0895E3E8u; f_08961448(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0895E40Cu; f_08864740(c); frame_s0_out(c); return; }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0895E41Cu; f_08861848(c);
    frame_s0_out(c);
}

void f_0896F62C(Cpu *c);

/* (fighter): while the round's +36 and +28 are clear, +7 one up and 0x0886163C (fighter, the half-word
 * for its +692 in the table given); else 0x08861848 (0x20 frame). Two copies. */
static void quiet_round_163c_by_692_at(Cpu *c, uint32_t table, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[5] + 36);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == 0) {
        c->r[5] = (uint32_t)S8(c->r[5] + 28);
        if (c->r[5] == 0) {
            c->r[5] = *B(ARG(0) + 7);
            c->r[6] = (uint32_t)S8(ARG(0) + 692);
            c->r[5] += 1;
            *B(ARG(0) + 7) = (uint8_t)c->r[5];
            c->r[5] = c->r[6] + c->r[6];
            c->r[6] = table;
            c->r[5] += c->r[6];
            c->r[5] = *H(c->r[5]);
            c->r[31] = b1; f_0886163C(c);
            frame_out(c);
            return;
        }
    }
    c->r[31] = b2; f_08861848(c);
    frame_out(c);
}
SFA_FUNC(0890E074, quiet_round_163c_by_692_ac90) { quiet_round_163c_by_692_at(c, 0x08A5AC90u, 0x0890E0C4u, 0x0890E0D8u); }
SFA_FUNC(0896AB3C, quiet_round_163c_by_692_dc98) { quiet_round_163c_by_692_at(c, 0x08A8DC98u, 0x0896AB8Cu, 0x0896ABA0u); }

/* (fighter): 0x08861848 unless its +77 is set; then 0x08961448, and when that answers below zero and y
 * (+22) is not past its floor (+132), it lands (y the floor, +7 one up, +20 and +73 cleared) (0x20
 * frame). */
SFA_FUNC(0896100C, unless_77_61848_1448_land) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0896102Cu; f_08861848(c); }
    ARG(0) = c->r[16]; c->r[31] = 0x08961034u; f_08961448(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] == 0) {
            c->r[5] = *B(c->r[16] + 7);
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            ARG(0) = c->r[5] + 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *H(c->r[16] + 20) = 0;
            *B(c->r[16] + 73) = 0;
        }
    }
    frame_s0_out(c);
}

/* (fighter): when its +77 is set, +7 one up, +237 = 1 when +81 is set (else -1) and 0x0887FD2C
 * (fighter, 0, 0x5C); then 0x08861848 (0x20 frame). */
static void if_77_up_237_fd2c_at(Cpu *c, uint32_t a, uint32_t b, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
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
        c->r[5] = a;
        c->r[6] = b; c->r[31] = b1; f_0887FD2C(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b2; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848; its count at +82 one down: x (+16) by +96 while it lasts, and when it runs out
 * +7 one up and 0x088616EC (fighter, 0x39) (0x20 frame). */
SFA_FUNC(0896BB00, f61848_count_82_slide_16ec_39) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0896BB14u; f_08861848(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if (ARG(0) == 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x39; c->r[31] = 0x0896BB58u; f_088616EC(c);
    } else {
        ARG(0) = *W(c->r[16] + 16);
        c->r[5] = *W(c->r[16] + 96);
        ARG(0) += c->r[5];
        *W(c->r[16] + 16) = ARG(0);
    }
    frame_s0_out(c);
}

/* (fighter): 0x08861848; when its +77 is set, +7 one up, in the air (+73 = 1) and its speeds set (+96
 * 0x70000, +104 -0x1000, +100 0x40000, +108 -0x7000) (0x20 frame). */
SFA_FUNC(0896CCAC, f61848_if_77_jump_70000) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0896CCC0u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
        ARG(0) = 0x70000;
        c->r[5] = 0xFFFFF000u;
        *W(c->r[16] + 96) = 0x70000;
        *W(c->r[16] + 104) = 0xFFFFF000u;
        ARG(0) = 0x40000;
        c->r[5] = 0xFFFF9000u;
        *W(c->r[16] + 100) = 0x40000;
        *W(c->r[16] + 108) = 0xFFFF9000u;
    }
    frame_s0_out(c);
}

/* (fighter): 0x0896F62C; once y (+22) is not past its floor (+132) (compared as half-words), it lands
 * (y the floor, +7 one up, +20 and +73 cleared, +74 = 1) and 0x08861848 (0x20 frame). */
SFA_FUNC(0896CD68, f62c_land_74_61848) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0896CD7Cu; f_0896F62C(c);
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
        ARG(0) = 1;
        *B(c->r[16] + 73) = 0;
        *B(c->r[16] + 74) = 1;
        ARG(0) = c->r[16]; c->r[31] = 0x0896CDC0u; f_08861848(c);
    }
    frame_s0_out(c);
}

void f_08971DA8(Cpu *c); void f_0886A6D4(Cpu *c);

SFA_FUNC(0897DAD4, if_76_up_fd2c_51) { if_76_up_237_call_at(c, f_0887FD2C, 0xFFFFFFE2u, 0x51, 0x0897DB24u, 0x0897DB2Cu); }

/* (fighter): 0x08861848; when its +77 is set, +7 one up, in the air (+73 = 1) and its speeds set (+96
 * -0x90000, +104 0x2000, +100 0x40000, +108 -0x7000) (0x20 frame). */
SFA_FUNC(0896CEB8, f61848_if_77_jump_back_90000) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0896CECCu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
        ARG(0) = 0xFFF70000u;
        c->r[5] = 0x2000;
        *W(c->r[16] + 96) = 0xFFF70000u;
        *W(c->r[16] + 104) = 0x2000;
        ARG(0) = 0x40000;
        c->r[5] = 0xFFFF9000u;
        *W(c->r[16] + 100) = 0x40000;
        *W(c->r[16] + 108) = 0xFFFF9000u;
    }
    frame_s0_out(c);
}

/* (obj): step (+4) one up, 0x08971DA8, +9 = 2, +86 from +78, +164 from its owner (+88), then
 * 0x0882196C (obj, the word at 0x08A8C948) (0x20 frame). */
SFA_FUNC(08970914, next_1da8_picture_c948) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += 1;
    *B(c->r[16] + 4) = (uint8_t)c->r[5];
    c->r[31] = 0x08970934u; f_08971DA8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    c->r[5] = 2;
    *B(c->r[16] + 9) = 2;
    c->r[5] = *W(c->r[16] + 88);
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    ARG(0) = *W(c->r[5] + 164);
    c->r[5] = 0x08A90000u;
    *W(c->r[16] + 164) = ARG(0);
    ARG(0) = 0x08A8C90Cu;
    c->r[5] = *W(ARG(0) + 60);
    ARG(0) = c->r[16]; c->r[31] = 0x0897096Cu; f_0882196C(c);
    frame_s0_out(c);
}

/* (fighter): unless its +77 is set, 0x08862004, and when that says so +7 one up, it lands (+73 cleared,
 * y +22 its floor +132, +20 cleared) and 0x088616EC (fighter, 0x48); else 0x08861848 (0x20 frame). */
SFA_FUNC(089752C0, unless_77_f2004_land_16ec_48) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089752E0u; f_08862004(c);
        if (c->r[2] != 0) {
            ARG(0) = *B(c->r[16] + 7);
            c->r[5] = (uint32_t)S16(c->r[16] + 132);
            ARG(0) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *B(c->r[16] + 73) = 0;
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
            *H(c->r[16] + 20) = 0;
            ARG(0) = c->r[16]; c->r[5] = 0x48; c->r[31] = 0x0897531Cu; f_088616EC(c);
            frame_s0_out(c);
            return;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089752F0u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): when 0x0886A6D4 (fighter, k) says so, step s, turned round (+11), 0x088616EC (fighter, m)
 * and 0x0886DDCC; else step 0xB and 0x088616EC (fighter, 1) (0x20 frame). Two copies. */
static void a6d4_turn_or_step_b_at(Cpu *c, uint32_t k, uint32_t s, uint32_t m, uint32_t b1, uint32_t b_no, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = k; c->r[31] = b1; f_0886A6D4(c);
    int yes = c->r[2] != 0;
    ARG(0) = 0xB;
    if (!yes) {
        *B(c->r[16] + 7) = 0xB;
        ARG(0) = c->r[16]; c->r[5] = 1; c->r[31] = b_no; f_088616EC(c);
    } else {
        ARG(0) = *B(c->r[16] + 11);
        c->r[5] = s;
        *B(c->r[16] + 7) = (uint8_t)s;
        ARG(0) ^= 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[5] = m; c->r[31] = b2; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[31] = b3; f_0886DDCC(c);
    }
    frame_s0_out(c);
}
SFA_FUNC(0897594C, a6d4_2f_turn_or_step_b) { a6d4_turn_or_step_b_at(c, 0x2F, 0xC, 0x27, 0x08975964u, 0x0897597Cu, 0x089759A4u, 0x089759ACu); }
SFA_FUNC(089759BC, a6d4_30_turn_or_step_b) { a6d4_turn_or_step_b_at(c, 0x30, 0xD, 0x19, 0x089759D4u, 0x089759ECu, 0x08975A14u, 0x08975A1Cu); }

SFA_FUNC(0897DE80, if_76_up_fd2c_51_b) { if_76_up_237_call_at(c, f_0887FD2C, 0xFFFFFFE2u, 0x51, 0x0897DED0u, 0x0897DED8u); }

/* (fighter): +543 = 8; when its +77 is set, +7 one up, +237 = 1 when +81 is set (else -1) and
 * 0x0887FD2C (fighter, a, b); then 0x08861848 (0x20 frame). Three copies. */
static void set_543_8_if_77_fd2c_at(Cpu *c, uint32_t a, uint32_t b, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = 8;
    c->r[6] = (uint32_t)S8(ARG(0) + 77);
    *B(ARG(0) + 543) = 8;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[6] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = a;
        c->r[6] = b; c->r[31] = b1; f_0887FD2C(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b2; f_08861848(c);
    frame_s0_out(c);
}
SFA_FUNC(08986728, set_543_8_if_77_fd2c_39) { set_543_8_if_77_fd2c_at(c, 9, 0x39, 0x08986778u, 0x08986780u); }
SFA_FUNC(0898BBB8, set_543_8_if_77_fd2c_38) { set_543_8_if_77_fd2c_at(c, 0, 0x38, 0x0898BC08u, 0x0898BC10u); }
SFA_FUNC(0898BDAC, set_543_8_if_77_fd2c_39_b) { set_543_8_if_77_fd2c_at(c, 0xFFFFFFDAu, 0x39, 0x0898BDFCu, 0x0898BE04u); }

/* (fighter): +196 one up, +82 = 2, in the air (+73 = 1), its speeds set (+96 0x40000, +104 0x800,
 * +100 0x26000, +108 -0x6000), +96 and +104 turned round when it faces left (+11 clear). */
SFA_FUNC(0897E16C, hop_196_by_facing) {
    c->r[5] = (uint32_t)S8(ARG(0) + 196) + 1;
    c->r[6] = 2;
    *B(ARG(0) + 196) = (uint8_t)c->r[5];
    c->r[5] = 1;
    *H(ARG(0) + 82) = 2;
    *B(ARG(0) + 73) = 1;
    c->r[5] = 0x40000;
    *W(ARG(0) + 96) = 0x40000;
    c->r[6] = 0x800;
    c->r[5] = 0x20000;
    *W(ARG(0) + 104) = 0x800;
    c->r[5] += 0x6000;
    *W(ARG(0) + 100) = c->r[5];
    c->r[6] = 0xFFFFA000u;
    c->r[5] = *B(ARG(0) + 11);
    *W(ARG(0) + 108) = 0xFFFFA000u;
    if (c->r[5] != 0) return;
    c->r[5] = 0xFFFC0000u;
    c->r[6] = 0xFFFFF800u;
    *W(ARG(0) + 96) = 0xFFFC0000u;
    *W(ARG(0) + 104) = 0xFFFFF800u;
}

/* (fighter): 0x08861848 while its +0x340 is set; else, when its +373 is set or a punch is held (+760 |
 * +762 & 0x70), +0x340 = 1 and 0x088616EC (fighter, 0x1A + +194) (0x20 frame). */
SFA_FUNC(089855D4, by_punch_340_16ec_1a) {
    c->r[29] -= 0x20;
    c->r[6] = ARG(0) + 0x33C;
    c->r[5] = (uint32_t)S8(c->r[6] + 4);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = 0x089855F4u; f_08861848(c); frame_out(c); return; }
    c->r[7] = (uint32_t)S8(ARG(0) + 373);
    if (c->r[7] == 0) {
        c->r[7] = *H(ARG(0) + 760);
        c->r[8] = *H(ARG(0) + 762);
        c->r[7] |= c->r[8];
        c->r[7] &= 0x70;
        if (c->r[7] == 0) { frame_out(c); return; }
    }
    c->r[5] += 1;
    *B(c->r[6] + 4) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S8(ARG(0) + 194) + 0x1A;
    c->r[31] = 0x08985634u; f_088616EC(c);
    frame_out(c);
}

void f_0886DEC8(Cpu *c); void f_08999370(Cpu *c); void f_0899CF6C(Cpu *c);

/* (fighter): +197 = -1; unless its partner (+600) is at steps 1, 0, 8, it lands (+573, +579, +73
 * cleared, y +20 its floor +132) and 0x08864740 (0x20 frame). Two copies. */
static void land_unless_partner_1_0_8_at(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 600);
    c->r[6] = 0xFFFFFFFFu;
    *B(ARG(0) + 197) = 0xFF;
    c->r[6] = *B(c->r[5] + 4);
    c->r[7] = 1;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == 1) {
        c->r[6] = *B(c->r[5] + 5);
        if (c->r[6] == 0) {
            c->r[5] = *B(c->r[5] + 6);
            c->r[6] = 8;
            if (c->r[5] == 8) { frame_out(c); return; }
        }
    }
    c->r[5] = (uint32_t)S16(ARG(0) + 132);
    *B(ARG(0) + 573) = 0;
    *B(ARG(0) + 579) = 0;
    *B(ARG(0) + 73) = 0;
    c->r[5] <<= 16;
    *W(ARG(0) + 20) = c->r[5];
    c->r[31] = back; f_08864740(c);
    frame_out(c);
}
SFA_FUNC(08990FC4, land_unless_partner_1_0_8) { land_unless_partner_1_0_8_at(c, 0x08991020u); }
SFA_FUNC(0899751C, land_unless_partner_1_0_8_b) { land_unless_partner_1_0_8_at(c, 0x08997578u); }

/* (fighter): 0x08861848; when its +77 is set, +7 one up, its speeds set (+96 -0x10000, +100 0x40000,
 * +104 0, +108 -0x7000) and 0x0886DDCC; else 0x0886DEC8 (0x20 frame). */
static void f61848_if_77_jump_ddcc_or_dec8_at(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = b2; f_0886DEC8(c); frame_s0_out(c); return; }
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
    ARG(0) = c->r[16]; c->r[31] = b3; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (fighter): +7 one up, the round's +35 = 0x30, 0x0886B68C (fighter, 0x52), 0x0886DDCC, then 0x0886E3CC
 * (fighter, 9, 5) and (its owner +92, 9, 5) (0x20 frame). */
static void up_round_35_b68c_52_two_e3cc_at(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3, uint32_t b4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 0x092E0000u;
    c->r[5] = 0x30;
    ARG(0) = 0x092E1228u;
    *B(ARG(0) + 35) = 0x30;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0x52; c->r[31] = b1; f_0886B68C(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f_0886DDCC(c);
    ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 5; c->r[31] = b3; f_0886E3CC(c);
    ARG(0) = *W(c->r[16] + 92); c->r[5] = 9; c->r[6] = 5; c->r[31] = b4; f_0886E3CC(c);
    frame_s0_out(c);
}

/* v0 from the round's +56: 1 for 1..3, 0 for 4 on or below zero; at zero, how many of the fighter
 * records at 0x092E3EA0 and 0x092E4338 have +338 = 10. */
static void count_by_round_56_at(Cpu *c) {
    ARG(0) = (uint32_t)S16(0x092E1228u + 56);
    c->r[2] = 0;
    if ((int32_t)ARG(0) > 0) {
        ARG(0) = (int32_t)ARG(0) < 4;
        if (ARG(0) != 0) c->r[2] = 1;
        return;
    }
    if ((int32_t)ARG(0) < 0) return;
    c->r[5] = 0x092E3EA0u;
    c->r[5] = (uint32_t)S8(c->r[5] + 338);
    ARG(0) = 0xA;
    if (c->r[5] == 0xA) c->r[2] = 1;
    c->r[5] = 0x092E4338u;
    c->r[5] = (uint32_t)S8(c->r[5] + 338);
    if (c->r[5] == 0xA) c->r[2] += 1;
}

/* (fighter): 0x08999370; when it says so and y (+22) is above its floor (+132), step 3, it lands (y
 * +20 the floor, +73 cleared) and 0x088616EC (fighter, 0x2C); else 0x08861848 (0x20 frame). */
SFA_FUNC(089954EC, f9370_land_step_3_2c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08995500u; f_08999370(c);
    if (c->r[2] != 0) {
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
        int above = c->r[5] != 0;
        c->r[5] = 3;
        if (above) {
            ARG(0) <<= 16;
            *B(c->r[16] + 7) = 3;
            *W(c->r[16] + 20) = ARG(0);
            *B(c->r[16] + 73) = 0;
            ARG(0) = c->r[16]; c->r[5] = 0x2C; c->r[31] = 0x08995548u; f_088616EC(c);
            frame_s0_out(c);
            return;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08995524u; f_08861848(c);
    frame_s0_out(c);
}

SFA_FUNC(08992200, f61848_if_77_jump_ddcc_or_dec8) { f61848_if_77_jump_ddcc_or_dec8_at(c, 0x08992214u, 0x08992228u, 0x0899225Cu); }
SFA_FUNC(08998550, f61848_if_77_jump_ddcc_or_dec8_b) { f61848_if_77_jump_ddcc_or_dec8_at(c, 0x08998564u, 0x08998578u, 0x089985ACu); }
SFA_FUNC(089922F0, up_round_35_b68c_52_two_e3cc) { up_round_35_b68c_52_two_e3cc_at(c, 0x08992328u, 0x08992330u, 0x08992340u, 0x08992350u); }
SFA_FUNC(08998640, up_round_35_b68c_52_two_e3cc_b) { up_round_35_b68c_52_two_e3cc_at(c, 0x08998678u, 0x08998680u, 0x08998690u, 0x089986A0u); }
SFA_FUNC(08992D68, count_by_round_56) { count_by_round_56_at(c); }
SFA_FUNC(08999070, count_by_round_56_b) { count_by_round_56_at(c); }
SFA_FUNC(08967C64, if_77_up_fd2c_5c) { if_77_up_237_fd2c_at(c, 0, 0x5C, 0x08967CB4u, 0x08967CBCu); }
SFA_FUNC(089A0958, if_77_up_fd2c_4f) { if_77_up_237_fd2c_at(c, 0xFFFFFFDDu, 0x4F, 0x089A09A8u, 0x089A09B0u); }
SFA_FUNC(089A12FC, if_77_up_fd2c_3a) { if_77_up_237_fd2c_at(c, 0xFFFFFFE4u, 0x3A, 0x089A134Cu, 0x089A1354u); }

/* (fighter): 0x0899CF6C; once y (+22) is not past its floor (+132), it lands (y the floor, +7 one up,
 * +20 and +73 cleared), 0x0887C614 and 0x088616EC (fighter, 0x21); else 0x08861848 (0x20 frame). */
SFA_FUNC(0899AD6C, cf6c_land_c614_16ec_21) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0899AD80u; f_0899CF6C(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0899AD9Cu; f_08861848(c); frame_s0_out(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[5] + 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *H(c->r[16] + 20) = 0;
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x0899ADC0u; f_0887C614(c);
    ARG(0) = c->r[16]; c->r[5] = 0x21; c->r[31] = 0x0899ADCCu; f_088616EC(c);
    frame_s0_out(c);
}
