/* Yet more character and object steps no scenario reaches, each written by hand from its translation,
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

void f_0882196C(Cpu *c); void f_0880A6CC(Cpu *c); void f_08821368(Cpu *c); void f_0884D0B4(Cpu *c);
void f_088214E8(Cpu *c); void f_0880AEA8(Cpu *c);

/* (obj): while its +78 is set and it is at +5 = 1, x (+16) by +96; once x reaches +104, +5 cleared and
 * the half-word at 0x08E7591A = 1; then 0x088215C4 (0x20 frame). */
SFA_FUNC(0883FFB4, slide_to_104_flag_591a) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 78);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 5);
        c->r[6] = 1;
        if (c->r[5] == 1) {
            c->r[5] = *W(ARG(0) + 16);
            c->r[6] = *W(ARG(0) + 96);
            c->r[7] = *W(ARG(0) + 104);
            c->r[5] += c->r[6];
            *W(ARG(0) + 16) = c->r[5];
            if (c->r[5] == c->r[7]) {
                c->r[6] = 0x08E70000u;
                *B(ARG(0) + 5) = 0;
                c->r[5] = 1;
                c->r[6] = 0x08E75910u;
                *H(c->r[6] + 10) = 1;
            }
        }
    }
    c->r[31] = 0x0884000Cu; f_088215C4(c);
    frame_out(c);
}

/* (obj): at +5 = 0, its count at +82 one down with +160 0x10 up each time, and once it is at zero +5 =
 * 1 and the half-word at 0x08E75918 = 1; then 0x088215C4 (0x20 frame). */
SFA_FUNC(088409AC, count_82_fade_160_flag_5918) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 5);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[6] = (uint32_t)S16(ARG(0) + 82);
        c->r[5] += 1;
        if (c->r[6] == 0) {
            *B(ARG(0) + 5) = (uint8_t)c->r[5];
            c->r[6] = 0x08E70000u;
            c->r[5] = 1;
            c->r[6] = 0x08E75910u;
            *H(c->r[6] + 8) = 1;
        } else {
            c->r[5] = *B(ARG(0) + 160);
            c->r[6] -= 1;
            c->r[5] += 0x10;
            *B(ARG(0) + 160) = (uint8_t)c->r[5];
            *H(ARG(0) + 82) = (uint16_t)c->r[6];
        }
    }
    c->r[31] = 0x08840A00u; f_088215C4(c);
    frame_out(c);
}


/* (obj): +9, +12, +13 cleared, +24 = 5, +148 = 3, placed at (100, 47), +84 = 0x5C when the byte at
 * 0x08E75986 is 1, else 0x5D. */
SFA_FUNC(088419E4, set_up_at_100_47) {
    c->r[5] = 5;
    *B(ARG(0) + 9) = 0;
    *H(ARG(0) + 24) = 5;
    *B(ARG(0) + 12) = 0;
    c->r[5] = 3;
    *B(ARG(0) + 13) = 0;
    c->r[6] = 0x64;
    *W(ARG(0) + 148) = 3;
    *H(ARG(0) + 18) = 0x64;
    c->r[5] = 0x2F;
    c->r[6] = 0x08E70000u;
    *H(ARG(0) + 22) = 0x2F;
    c->r[6] = 0x08E75910u;
    c->r[6] = (uint32_t)S8(c->r[6] + 118);
    c->r[5] = c->r[6] == 1 ? 0x5C : 0x5D;
    *H(ARG(0) + 84) = (uint16_t)c->r[5];
}

/* (rec, _, k): 0x0880A6CC (the word for +6 + k in the table at 0x08A13420, +4, +0, +2, +5) (0x30 frame). */
SFA_FUNC(088486CC, a6cc_by_rec) {
    c->r[29] -= 0x30;
    c->r[5] = *B(ARG(0) + 6);
    c->r[6] &= 0xFF;
    c->r[5] += c->r[6];
    c->r[6] = 0x08A13420u;
    c->r[5] = *W((c->r[5] << 2) + c->r[6]);
    c->r[6] = *B(ARG(0) + 4);
    c->r[7] = (uint32_t)S16(ARG(0));
    c->r[8] = (uint32_t)S16(ARG(0) + 2);
    c->r[9] = *B(ARG(0) + 5);
    ARG(0) = c->r[5];
    c->r[5] = c->r[6];
    c->r[6] = c->r[7];
    c->r[7] = c->r[8];
    *W(c->r[29] + 32) = c->r[31];
    c->r[8] = c->r[9];
    c->r[31] = 0x0884871Cu; f_0880A6CC(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* The end of a routine with the object in s0 (0x20 frame): when the byte at 0x0951786D is below zero,
 * 0x0884D0B4 when bit 5 of 0x08821368's answer is set, else +5 cleared and 0x0882196C (it, the word at
 * 0x08A14C30); then 0x088214E8 (it, 0x60). */
SFA_FUNC(0884CF88, tail_random_d0b4_or_196c) {
    ARG(0) = (uint32_t)S8(0x09517868u + 5);
    int neg = (int32_t)ARG(0) < 0;
    ARG(0) = c->r[16];
    if (neg) {
        c->r[31] = 0x0884CFA4u; f_08821368(c);
        ARG(0) = c->r[2] & 0x20;
        if (ARG(0) != 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x0884CFB8u; f_0884D0B4(c);
        } else {
            *B(c->r[16] + 5) = 0;
            c->r[5] = *W(0x08A14C30u);
            ARG(0) = c->r[16]; c->r[31] = 0x0884CFD4u; f_0882196C(c);
        }
        ARG(0) = c->r[16];
    }
    c->r[5] = 0x60; c->r[31] = 0x0884CFE0u; f_088214E8(c);
    frame_s0_out(c);
}

/* (fighter, k): unless its +657 is k (signed byte), 0x0880AEA8 (0, the entry for its +376 in the 160-byte
 * records at its +416's +o (136 or 132), 0, +13 + 1, 1) (0x30 frame). Three copies. */
static void aea8_unless_657_at(Cpu *c, int o, uint32_t back) {
    c->r[29] -= 0x30;
    c->r[6] = *W(ARG(0) + 416);
    c->r[5] <<= 24;
    c->r[8] = (uint32_t)S8(ARG(0) + 657);
    c->r[7] = (uint32_t)((int32_t)c->r[5] >> 24);
    *W(c->r[29] + 32) = c->r[31];
    c->r[5] = *W(c->r[6] + o);
    if (c->r[8] != c->r[7]) {
        c->r[6] = (uint32_t)S8(ARG(0) + 376);
        c->r[7] = *B(ARG(0) + 13);
        ARG(0) = c->r[6] << 2;
        ARG(0) = (c->r[6] + ARG(0)) & 0xFFFF;
        ARG(0) <<= 5;
        c->r[5] += ARG(0);
        c->r[7] += 1;
        ARG(0) = 0;
        c->r[6] = 0;
        c->r[8] = 1;
        c->r[31] = back; f_0880AEA8(c);
    }
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}
SFA_FUNC(0886FE24, aea8_unless_657) { aea8_unless_657_at(c, 136, 0x0886FE74u); }
SFA_FUNC(0886FEC8, aea8_unless_657_b) { aea8_unless_657_at(c, 136, 0x0886FF18u); }

void f_0887199C(Cpu *c); void f_0887A10C(Cpu *c); void f_08879C8C(Cpu *c);

SFA_FUNC(0886FF24, aea8_unless_657_132) { aea8_unless_657_at(c, 132, 0x0886FF74u); }

/* (obj): +9 = 2, +24 = k, +12 and +13 cleared, +148 = 6, +156 = w, placed at (x, y), then 0x0882196C
 * (obj, the word at pic) (0x20 frame). Two copies. */
static void set_up_at(Cpu *c, uint32_t k, uint32_t w, uint32_t x, uint32_t y, uint32_t pic, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = 2;
    c->r[6] = k;
    *B(ARG(0) + 9) = 2;
    *H(ARG(0) + 24) = (uint16_t)k;
    *B(ARG(0) + 12) = 0;
    c->r[5] = 6;
    *B(ARG(0) + 13) = 0;
    *W(ARG(0) + 148) = 6;
    c->r[5] = w;
    c->r[6] = x;
    *W(ARG(0) + 156) = w;
    c->r[5] = y;
    *H(ARG(0) + 18) = (uint16_t)x;
    *H(ARG(0) + 22) = (uint16_t)y;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(pic);
    c->r[31] = back; f_0882196C(c);
    frame_out(c);
}
SFA_FUNC(08841640, set_up_at_100_191) { set_up_at(c, 7, 0x08A12AD0u, 0x64, 0xBF, 0x08A12AF8u, 0x08841690u); }
SFA_FUNC(08884868, set_up_at_96_176) { set_up_at(c, 5, 0x08A25268u, 0x60, 0xB0, 0x08A25298u, 0x088848B8u); }

/* (fighter, x): 0x0887199C (fighter, x) unless its +599 is set; else +117 = 0x1E, +73 cleared, y (+22)
 * its floor (+132) and +698 = 1 (0x20 frame). */
SFA_FUNC(088719B0, f199c_unless_599_land) {
    c->r[29] -= 0x20;
    c->r[6] = c->r[5];
    c->r[7] = (uint32_t)S8(ARG(0) + 599);
    c->r[5] = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[6];
    if (c->r[7] == 0) {
        c->r[6] = ARG(0);
        ARG(0) = c->r[5];
        c->r[5] = c->r[6];
        c->r[31] = 0x088719DCu; f_0887199C(c);
        frame_out(c);
        return;
    }
    ARG(0) = 0x1E;
    c->r[6] = (uint32_t)S16(c->r[5] + 132);
    *B(c->r[5] + 117) = 0x1E;
    *B(c->r[5] + 73) = 0;
    ARG(0) = 1;
    *H(c->r[5] + 22) = (uint16_t)c->r[6];
    *B(c->r[5] + 698) = 1;
    frame_out(c);
}

/* (fighter, rec): +490 and +506 from the rec's first two half-words; 0x0887A10C (fighter, rec + 4)
 * while +490 is below +508, else +482 cleared and +483 = 0xC (0x20 frame). */
SFA_FUNC(08877D00, a10c_while_490_below_508) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(c->r[5]);
    c->r[5] += 2;
    *H(ARG(0) + 490) = (uint16_t)c->r[6];
    c->r[7] = (uint32_t)S16(c->r[5]);
    c->r[8] = (uint32_t)S16(ARG(0) + 508);
    c->r[6] -= c->r[8];
    c->r[2] = c->r[5] + 2;
    c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 506) = (uint16_t)c->r[7];
    if ((int32_t)c->r[6] < 0) { c->r[5] = c->r[2]; c->r[31] = 0x08877D3Cu; f_0887A10C(c); frame_out(c); return; }
    c->r[5] = 0xC;
    *B(ARG(0) + 482) = 0;
    *B(ARG(0) + 483) = 0xC;
    frame_out(c);
}

/* (fighter, rec): 0x0887A10C (fighter, rec + 2) while its owner's (+92) +112 is below the rec's
 * half-word, else 0x08879C8C (fighter, rec + 2) (0x20 frame). */
SFA_FUNC(08879260, a10c_or_9c8c_by_owner_112) {
    c->r[29] -= 0x20;
    c->r[6] = *H(c->r[5]);
    c->r[7] = *W(ARG(0) + 92);
    c->r[7] = (uint32_t)S16(c->r[7] + 112);
    c->r[8] = c->r[5] + 2;
    c->r[5] = ARG(0);
    c->r[6] = (int32_t)c->r[7] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    int below = c->r[6] != 0;
    ARG(0) = c->r[8];
    c->r[6] = ARG(0);
    ARG(0) = c->r[5];
    c->r[5] = c->r[6];
    if (below) { c->r[31] = 0x0887929Cu; f_0887A10C(c); }
    else { c->r[31] = 0x088792B8u; f_08879C8C(c); }
    frame_out(c);
}


/* (obj): 0x08821424 when the half-words at 0x08E75916 and 0x08E75918 are set and 1, and 3 x +45 + +46
 * of the record at 0x09525DA0 is below 24 (0x20 frame). */
SFA_FUNC(08884D34, f1424_if_5916_and_count) {
    c->r[29] -= 0x20;
    c->r[5] = 0x08E75910u;
    c->r[6] = *H(c->r[5] + 6);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] != 0) {
        c->r[5] = *H(c->r[5] + 8);
        c->r[6] = 1;
        int one = c->r[5] == 1;
        c->r[5] = 0x09520000u;
        if (one) {
            c->r[5] = 0x09525DA0u;
            c->r[6] = (uint32_t)S8(c->r[5] + 45);
            c->r[5] = (uint32_t)S8(c->r[5] + 46);
            c->r[7] = c->r[6] + c->r[6];
            c->r[6] += c->r[7];
            c->r[5] = c->r[6] + c->r[5];
            c->r[5] = (int32_t)c->r[5] < 24;
            if (c->r[5] != 0) { c->r[31] = 0x08884D8Cu; f_08821424(c); }
        }
    }
    frame_out(c);
}

/* (obj): at +5 = 0, +5 = 1 and the count +18 = 24 while the round's +2 is clear, else the next step;
 * at +5 set, the count +18 one down, and at zero the next step (+4 one up, +5 cleared). */
SFA_FUNC(08887664, wait_round_2_count_18) {
    c->r[5] = *B(ARG(0) + 5);
    c->r[6] = 0x092E0000u;
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 18) - 1u;
        *B(ARG(0) + 18) = (uint8_t)c->r[5];
        c->r[5] &= 0xFF;
        if (c->r[5] != 0) return;
    } else {
        c->r[6] = 0x092E1228u;
        c->r[6] = (uint32_t)S16(c->r[6] + 2);
        c->r[5] += 1;
        if (c->r[6] == 0) {
            c->r[6] = 0x18;
            *B(ARG(0) + 5) = (uint8_t)c->r[5];
            *B(ARG(0) + 18) = 0x18;
            return;
        }
    }
    c->r[5] = *B(ARG(0) + 4);
    *B(ARG(0) + 5) = 0;
    c->r[5] += 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
}

void f_08823304(Cpu *c); void f_0887C4CC(Cpu *c); void f_0880A39C(Cpu *c);

/* The end of a search with the fighter in s0 (s0..s4 kept, 0x30 frame): when bit 3 of s4 is set, s3
 * steps down (wrapping to s1 below zero) until a bit of the mask s2 is set at it; +438 = s3. */
SFA_FUNC(088A36E4, tail_find_bit_down_438) {
    ARG(0) = c->r[20] & 8;
    int skip = ARG(0) == 0;
    ARG(0) = 1;
    if (!skip) {
        c->r[5] = c->r[19] - 1;
        for (;;) {
            c->r[6] = c->r[19];
            c->r[19] = (uint32_t)((int32_t)(c->r[5] << 16) >> 16);
            if (c->r[6] == 0) c->r[19] = c->r[17];
            c->r[5] = ARG(0) << (c->r[19] & 31);
            c->r[5] = c->r[18] & c->r[5];
            int none = c->r[5] == 0;
            c->r[5] = c->r[19] - 1;
            if (!none) break;
        }
    }
    *B(c->r[16] + 438) = (uint8_t)c->r[19];
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[20] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (obj): placed (x +18, y +22) at the pair for 4 x +3 + 2 x the byte at 0x08B02748 in the table at
 * 0x08A2BECC. */
SFA_FUNC(088A8E0C, place_by_3_and_2748) {
    c->r[5] = *B(ARG(0) + 3);
    c->r[6] = 0x08B00000u;
    c->r[5] = (uint32_t)((int32_t)(c->r[5] << 16) >> 16) << 2;
    c->r[6] = (uint32_t)S8(0x08B02748u);
    c->r[5] = (uint32_t)((int32_t)(c->r[5] << 16) >> 16);
    c->r[6] <<= 1;
    c->r[5] += c->r[6];
    c->r[5] = (uint32_t)((int32_t)(c->r[5] << 16) >> 16);
    c->r[6] = 0x08A2BECCu;
    c->r[5] = c->r[5] + c->r[5] + c->r[6];
    c->r[6] = (uint32_t)S16(c->r[5]);
    *H(ARG(0) + 18) = (uint16_t)c->r[6];
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
}

/* The +123 of the record at 0x092E88A0 cleared and 0x08823304 on it; the byte at 0x08E75916 = 4,
 * 0x0887C4CC (0, 0x39, 0xC0), 0x0880A39C, then the byte at 0x08E75912 one up (0x20 frame). */
SFA_FUNC(088BF7F0, reset_88a0_c4cc_39) {
    c->r[29] -= 0x20;
    ARG(0) = 0x092E88A0u;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    *B(ARG(0) + 123) = 0;
    c->r[31] = 0x088BF80Cu; f_08823304(c);
    c->r[5] = 0x08E75910u;
    ARG(0) = 4;
    c->r[16] = c->r[5] + 2;
    *B(c->r[16] + 4) = 4;
    ARG(0) = 0;
    c->r[5] = 0x39;
    c->r[6] = 0xC0; c->r[31] = 0x088BF830u; f_0887C4CC(c);
    c->r[31] = 0x088BF838u; f_0880A39C(c);
    ARG(0) = (uint32_t)S8(c->r[16]) + 1;
    *B(c->r[16]) = (uint8_t)ARG(0);
    frame_s0_out(c);
}

/* (obj): the handler the table at 0x08A3C53C holds for its step (+4), called; then 0x08821424 while
 * the step is below 2; +1 = 1 (0x20 frame). */
SFA_FUNC(088C35D0, step_c53c_then_1424) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    c->r[5] = 0x08A3C53Cu;
    c->r[5] = *W((ARG(0) << 2) + c->r[5]);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x088C3600u; rt_call_indirect(c, c->r[5]);
    ARG(0) = *B(c->r[16] + 4);
    ARG(0) = (int32_t)ARG(0) < 2;
    int low = ARG(0) != 0;
    ARG(0) = 1;
    if (low) { ARG(0) = c->r[16]; c->r[31] = 0x088C3618u; f_08821424(c); ARG(0) = 1; }
    *B(c->r[16] + 1) = 1;
    frame_s0_out(c);
}

/* (obj): step (+4) one up and set up: shown (+1 = 1), +148 = 3, +86 = 0x12, +164 = 0, +12 = 1, +13 =
 * 0xE, +24 = 6, +9, +14, +11 cleared, +84 = 0x13. */
SFA_FUNC(088D07FC, next_set_up_84_13) {
    c->r[5] = *B(ARG(0) + 4) + 1u;
    c->r[6] = 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    c->r[5] = 3;
    *B(ARG(0) + 1) = 1;
    c->r[6] = 0x12;
    *W(ARG(0) + 148) = 3;
    *H(ARG(0) + 86) = 0x12;
    c->r[5] = 1;
    *W(ARG(0) + 164) = 0;
    c->r[6] = 0xE;
    *B(ARG(0) + 12) = 1;
    c->r[5] = 6;
    *B(ARG(0) + 13) = 0xE;
    *H(ARG(0) + 24) = 6;
    *B(ARG(0) + 9) = 0;
    *B(ARG(0) + 14) = 0;
    c->r[5] = 0x13;
    *B(ARG(0) + 11) = 0;
    *H(ARG(0) + 84) = 0x13;
}

/* (fighter): the four flags for its +438 set: +373 = -1 for 4, +428 = 1 for 1, +385 = 1 for 2, +431 =
 * 1 for 3 (each cleared first). */
SFA_FUNC(088D5A74, flags_by_438) {
    *B(ARG(0) + 373) = 0;
    *B(ARG(0) + 428) = 0;
    *B(ARG(0) + 385) = 0;
    c->r[6] = (uint32_t)S8(ARG(0) + 438);
    *B(ARG(0) + 431) = 0;
    c->r[7] = 4;
    c->r[5] = 1;
    if (c->r[6] == 4) { c->r[7] = 0xFFFFFFFFu; *B(ARG(0) + 373) = 0xFF; }
    if (c->r[6] == 1) *B(ARG(0) + 428) = 1;
    c->r[7] = 2;
    if (c->r[6] == 2) { c->r[7] = 1; *B(ARG(0) + 385) = 1; }
    c->r[7] = 3;
    if (c->r[6] == 3) *B(ARG(0) + 431) = 1;
}

/* The end of a routine with the record in s0 (s0..s2 kept at 32.., 0x30 frame): +44 = 1, +50 = a0,
 * +46 cleared, +0 = a2 (one more when the byte at 0x095239AB is neither s1 nor s2). */
SFA_FUNC(088D8838, tail_44_50_46_count) {
    c->r[5] = 1;
    *B(c->r[16] + 44) = 1;
    c->r[5] = *B(0x09523980u + 43);
    if (c->r[5] != c->r[17] && c->r[5] != c->r[18]) {
        *H(c->r[16]) = (uint16_t)c->r[6];
        c->r[6] = *H(c->r[16]) + 1u;
    }
    *H(c->r[16] + 50) = (uint16_t)ARG(0);
    *B(c->r[16] + 46) = 0;
    *H(c->r[16]) = (uint16_t)c->r[6];
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}


void f_0887FD2C(Cpu *c);

/* (fighter): 0x0886469C when bit 7 of its +75 is set; else, when its +77 is set, x (+16) 0x20000 its
 * way (+11), then 0x08861848 (0x20 frame). Two copies. */
static void by_75_469c_or_step_x_at(Cpu *c, uint32_t b_469c, uint32_t b_61848) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) { c->r[31] = b_469c; f_0886469C(c); frame_out(c); return; }
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    if (c->r[5] != 0) {
        c->r[6] = *B(ARG(0) + 11);
        c->r[5] = c->r[6] == 0 ? 0xFFFE0000u : 0x20000u;
        c->r[6] = *W(ARG(0) + 16);
        c->r[5] = c->r[6] + c->r[5];
        *W(ARG(0) + 16) = c->r[5];
    }
    c->r[31] = b_61848; f_08861848(c);
    frame_out(c);
}
SFA_FUNC(088F2814, by_75_469c_or_step_x_20000) { by_75_469c_or_step_x_at(c, 0x088F286Cu, 0x088F2858u); }
SFA_FUNC(088F6BE8, by_75_469c_or_step_x_20000_b) { by_75_469c_or_step_x_at(c, 0x088F6C40u, 0x088F6C2Cu); }

/* (fighter): the high byte of its +82 one down while set; when it reaches zero, the round's +11 gets
 * the fighter's bit (1 << +337); then 0x08861848 (0x20 frame). */
SFA_FUNC(0890011C, count_82_high_mark_round_11) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] = c->r[5] & 0xFF00;
    c->r[5] -= 0x100;
    if (c->r[6] != 0) {
        *H(ARG(0) + 82) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)S16(ARG(0) + 82) & 0xFF00;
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
    c->r[31] = 0x08900170u; f_08861848(c);
    frame_out(c);
}


/* (fighter): +7 = 6, 0x088616EC (fighter, 0x23) and 0x0886DEC8 when its +193 is set; else +7 = 2,
 * 0x088616EC (fighter, 0x22) and 0x0886DDCC (0x20 frame). */
SFA_FUNC(089083F0, by_193_16ec_22_or_23) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 193);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = 2;
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16]; c->r[5] = 0x22; c->r[31] = 0x0890841Cu; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08908424u; f_0886DDCC(c);
    } else {
        ARG(0) = 6;
        *B(c->r[16] + 7) = 6;
        ARG(0) = c->r[16]; c->r[5] = 0x23; c->r[31] = 0x08908440u; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08908448u; f_0886DEC8(c);
    }
    frame_s0_out(c);
}

/* (fighter): while the count at +0x337 is set, one down; else, when its +77 is set, +7 one up, in the
 * air (+73 = 1) and +0x33C cleared, then 0x08861848 (0x20 frame). */
static void count_337_or_jump_at(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[6] = ARG(0) + 0x334;
    c->r[5] = (uint32_t)S8(c->r[6] + 3);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        ARG(0) = c->r[5] - 1;
        *B(c->r[6] + 3) = (uint8_t)ARG(0);
        frame_out(c);
        return;
    }
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        c->r[7] = 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        *B(ARG(0) + 73) = 1;
        *B(c->r[6] + 8) = 0;
    }
    c->r[31] = back; f_08861848(c);
    frame_out(c);
}

/* (fighter): 0x08862004; when it answers no, +7 one up, it lands (y +22 its floor +132; +20, +16 and
 * +73 cleared) and 0x0886163C (fighter, 0x11); else 0x08861848 (0x20 frame). */
static void f2004_no_land_163c_at(Cpu *c, uint32_t b1, uint32_t b_else, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = c->r[16]; c->r[31] = b_else; f_08861848(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        *H(c->r[16] + 20) = 0;
        *H(c->r[16] + 16) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x11; c->r[31] = b2; f_0886163C(c);
    }
    frame_s0_out(c);
}

/* (fighter): unless its +77 is set, +7 one up, in the air (+73 = 1) and its speeds set (+96 0x70000,
 * +104 -0x1000, +100 0x50000, +108 -0x8000); then 0x08861848 (0x20 frame). */
SFA_FUNC(08910EDC, unless_77_jump_70000) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        c->r[6] = 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        *B(ARG(0) + 73) = 1;
        c->r[5] = 0x70000;
        c->r[6] = 0xFFFFF000u;
        *W(ARG(0) + 96) = 0x70000;
        *W(ARG(0) + 104) = 0xFFFFF000u;
        c->r[5] = 0x50000;
        c->r[6] = 0xFFFF8000u;
        *W(ARG(0) + 100) = 0x50000;
        *W(ARG(0) + 108) = 0xFFFF8000u;
    }
    c->r[31] = 0x08910F2Cu; f_08861848(c);
    frame_out(c);
}

/* (fighter): 0x08862004; when it says so, +7 one up, it lands (y +20 its floor +132, +73 cleared),
 * 0x0887C614 and 0x0886163C (fighter, 0x11); else 0x08861848 (0x20 frame). */
SFA_FUNC(08915E24, f2004_up_land_c614_163c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08915E38u; f_08862004(c);
    if (c->r[2] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08915E48u; f_08861848(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] << 16;
        *W(c->r[16] + 20) = ARG(0);
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x08915E70u; f_0887C614(c);
        ARG(0) = c->r[16]; c->r[5] = 0x11; c->r[31] = 0x08915E7Cu; f_0886163C(c);
    }
    frame_s0_out(c);
}

void f_08821330(Cpu *c); void f_08929118(Cpu *c);

/* (fighter): 0x08862004; when it says so, +7 one up, it lands (y +20 its floor +132; +16 and +73
 * cleared) and 0x0886163C (fighter, 0x11); else 0x08861848 (0x20 frame). */
SFA_FUNC(089177DC, f2004_up_land_163c_11) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089177F0u; f_08862004(c);
    if (c->r[2] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08917800u; f_08861848(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] << 16;
        *W(c->r[16] + 20) = ARG(0);
        *H(c->r[16] + 16) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x11; c->r[31] = 0x08917830u; f_0886163C(c);
    }
    frame_s0_out(c);
}

/* (fighter): when its +77 is set, +7 one up and pushed its way (+11): +96 = v, +104 = -0x8000 (or -v,
 * 0x8000 facing left); then 0x08861848 (0x20 frame). Two copies. */
static void if_77_push_way_at(Cpu *c, uint32_t v, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 7);
        c->r[6] = *B(ARG(0) + 11);
        c->r[5] += 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        if (c->r[6] != 0) { c->r[5] = v; c->r[6] = 0xFFFF8000u; }
        else { c->r[5] = 0 - v; c->r[6] = 0x8000; }
        *W(ARG(0) + 96) = c->r[5];
        *W(ARG(0) + 104) = c->r[6];
    }
    c->r[31] = back; f_08861848(c);
    frame_out(c);
}
SFA_FUNC(08920498, if_77_push_way_c0000) { if_77_push_way_at(c, 0xC0000, 0x089204ECu); }
SFA_FUNC(089226AC, if_77_push_way_e0000) { if_77_push_way_at(c, 0xE0000, 0x08922700u); }

/* (fighter): steps 3, 0, 0, 0 once its x is more than 0x840 below, or more than 0x9C0 above, the x of
 * what 0x08821330 answers (0x20 frame). */
SFA_FUNC(08923EE0, steps_3_when_far_from_1330) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08923EF4u; f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    c->r[5] = (uint32_t)S16(c->r[2] + 18);
    ARG(0) = ARG(0) - c->r[5] + 0x840;
    ARG(0) = (uint32_t)((int32_t)(ARG(0) << 16) >> 16) & 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < 4609;
    int near = ARG(0) != 0;
    ARG(0) = 3;
    if (!near) {
        *B(c->r[16] + 4) = 3;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 0;
        *B(c->r[16] + 7) = 0;
    }
    frame_s0_out(c);
}

/* (obj): +9 = 1, y (+22) from its owner (+88), +78 from +13, +123 cleared, +86 and +164 from the
 * owner's +337 and +164, then 0x0882196C (obj, the word at 0x08A657A8) (0x20 frame). */
SFA_FUNC(0892443C, from_owner_picture_57a8) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = 1;
    *B(ARG(0) + 9) = 1;
    c->r[6] = (uint32_t)S16(c->r[5] + 22);
    c->r[7] = *B(ARG(0) + 13);
    *H(ARG(0) + 22) = (uint16_t)c->r[6];
    *B(ARG(0) + 78) = (uint8_t)c->r[7];
    *B(ARG(0) + 123) = 0;
    c->r[6] = (uint32_t)S8(c->r[5] + 337);
    *H(ARG(0) + 86) = (uint16_t)c->r[6];
    c->r[5] = *W(c->r[5] + 164);
    c->r[6] = 0x08A60000u;
    *W(ARG(0) + 164) = c->r[5];
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(0x08A657A8u);
    c->r[31] = 0x0892448Cu; f_0882196C(c);
    frame_out(c);
}

/* (fighter): when bit 7 of its +75 is set, +73 cleared, +7 one up, 0x0887C614 and 0x088616EC (fighter,
 * 0x36 + +194); else 0x08861848 (0x20 frame). */
SFA_FUNC(08927328, by_75_up_c614_16ec_36) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08927348u; f_08861848(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x08927368u; f_0887C614(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] = (c->r[5] + 0x36) & 0xFFFF;
        c->r[31] = 0x0892737Cu; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* (fighter): 0x08929118; when it answers no, +7 one up, it lands (y +22 its floor +132; +73, +20
 * cleared), 0x0887C614 and 0x088616EC (fighter, 0x12); else 0x08861848 (0x20 frame). */
SFA_FUNC(08927D04, f9118_no_land_16ec_12) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08927D18u; f_08929118(c);
    if (c->r[2] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08927D28u; f_08861848(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 20) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x08927D50u; f_0887C614(c);
        ARG(0) = c->r[16]; c->r[5] = 0x12; c->r[31] = 0x08927D5Cu; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* (fighter): 0x08861848; unless its +76 is set, step 3, +237 cleared and +573 the byte at 0x08A6BB1C
 * for its +194 (or for 3 when its +81 is set) (0x20 frame). */
SFA_FUNC(0892B790, f61848_step_3_573_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0892B7A4u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    int set = ARG(0) != 0;
    ARG(0) = 3;
    if (!set) {
        *B(c->r[16] + 7) = 3;
        *B(c->r[16] + 237) = 0;
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = 3;
        if (c->r[5] == 0) ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 0x08A6BB1Cu;
        ARG(0) += c->r[5];
        ARG(0) = (uint32_t)S8(ARG(0));
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
    }
    frame_s0_out(c);
}

void f_0892B188(Cpu *c); void f_0886E3CC(Cpu *c);

/* (fighter): +7 = 1, 0x0892B188, +262 and +73 = 1, +696 cleared, +96 = -0x30000 (0x30000 when +11 is
 * clear), then 0x088616EC (fighter, 0x13) (0x20 frame). */
SFA_FUNC(0892C1D8, b188_jump_16ec_13) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 7) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0892C1F8u; f_0892B188(c);
    ARG(0) = 1;
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 73) = 1;
    *B(c->r[16] + 696) = 0;
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = c->r[5] == 0 ? 0x30000u : 0xFFFD0000u;
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = c->r[16]; c->r[5] = 0x13; c->r[31] = 0x0892C228u; f_088616EC(c);
    frame_s0_out(c);
}

/* (obj): one step of its flight (x +16 by +96, y +20 by +100, sped by +104 and +108); v0 = 1 once y
 * (+22) is not past its floor (+132), else 0. */
static void fly_step_until_floor_at(Cpu *c) {
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = *W(ARG(0) + 20);
    c->r[8] = *W(ARG(0) + 100);
    c->r[9] = *W(ARG(0) + 104);
    c->r[5] += c->r[6];
    *W(ARG(0) + 16) = c->r[5];
    c->r[5] = c->r[7] + c->r[8];
    c->r[6] += c->r[9];
    *W(ARG(0) + 20) = c->r[5];
    *W(ARG(0) + 96) = c->r[6];
    c->r[5] = *W(ARG(0) + 108);
    c->r[6] = (uint32_t)S16(ARG(0) + 132);
    c->r[5] = c->r[8] + c->r[5];
    c->r[7] = (uint32_t)S16(ARG(0) + 22);
    *W(ARG(0) + 100) = c->r[5];
    c->r[2] = 0;
    ARG(0) = (int32_t)c->r[6] < (int32_t)c->r[7];
    if (ARG(0) == 0) c->r[2] = 1;
}

/* (fighter): unless its +228 is set, its +82 one down while above zero; when bit 7 of its +75 is set,
 * 0x0886469C once +82 is 0 or below; else 0x08861848 (0x20 frame). */
SFA_FUNC(08933C6C, count_82_by_228_469c) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 228);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S16(ARG(0) + 82);
        int left = (int32_t)c->r[5] > 0;
        c->r[5] -= 1;
        if (left) *H(ARG(0) + 82) = (uint16_t)c->r[5];
    }
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x08933CC4u; f_08861848(c); frame_out(c); return; }
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    if ((int32_t)c->r[5] <= 0) { c->r[31] = 0x08933CB0u; f_0886469C(c); }
    frame_out(c);
}

/* (fighter): when its +77 is set, x (+16) by +96 and +96 sped by +104; then 0x08864740 when bit 7 of
 * its +75 is set, else 0x08861848 (0x20 frame). */
SFA_FUNC(08934BB8, if_77_slide_by_75_4740) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[5] = *W(ARG(0) + 16);
        c->r[6] = *W(ARG(0) + 96);
        c->r[7] = *W(ARG(0) + 104);
        c->r[5] += c->r[6];
        *W(ARG(0) + 16) = c->r[5];
        c->r[5] = c->r[6] + c->r[7];
        *W(ARG(0) + 96) = c->r[5];
    }
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    if ((int32_t)c->r[5] < 0) { c->r[31] = 0x08934BFCu; f_08864740(c); }
    else { c->r[31] = 0x08934C10u; f_08861848(c); }
    frame_out(c);
}

/* (fighter): its count at +83 one down; once it is below zero, +7 one up, +100 = 0, +108 = -0x8000,
 * +74 = 1 and 0x08861848 (0x20 frame). */
SFA_FUNC(08935DC0, count_83_fall) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x53;
    c->r[6] = (uint32_t)S8(c->r[5]) - 1;
    c->r[7] = c->r[6] << 24;
    *B(c->r[5]) = (uint8_t)c->r[6];
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 24);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        c->r[6] = 0xFFFF8000u;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        *W(ARG(0) + 100) = 0;
        c->r[5] = 1;
        *W(ARG(0) + 108) = 0xFFFF8000u;
        *B(ARG(0) + 74) = 1;
        c->r[31] = 0x08935E10u; f_08861848(c);
    }
    frame_out(c);
}

/* (obj): the handler the table at 0x08A70B0C holds for its +5, called; then 0x08821424 when bit 0 of
 * the byte at 0x08E7594B is set (0x20 frame). */
SFA_FUNC(0893A1E8, step_5_0b0c_1424_by_594b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    c->r[5] = 0x08A70B0Cu;
    c->r[5] = *W((ARG(0) << 2) + c->r[5]);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0893A218u; rt_call_indirect(c, c->r[5]);
    ARG(0) = (uint32_t)S8(0x08E7594Bu) & 1;
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0893A238u; f_08821424(c); }
    frame_s0_out(c);
}

/* (fighter): x (+16) by +96, +96 sped by +104; once it stops (+96 zero), +7 one up and 0x08861674
 * (fighter, 0x34 + +194); else 0x08861848 (0x20 frame). */
SFA_FUNC(0893C77C, slide_until_stop_1674) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = *W(ARG(0) + 104);
    c->r[5] += c->r[6];
    *W(ARG(0) + 16) = c->r[5];
    c->r[5] = c->r[6] + c->r[7];
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 96) = c->r[5];
    if (c->r[5] != 0) { c->r[31] = 0x0893C7D4u; f_08861848(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 7);
    c->r[6] = (uint32_t)S8(ARG(0) + 194);
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = (c->r[6] + 0x34) & 0xFFFF;
    c->r[31] = 0x0893C7C0u; f_08861674(c);
    frame_out(c);
}

/* (fighter): 0x08861848; when bit 7 of its +75 is set, +7 one up, +596 cleared and 0x088616EC (fighter,
 * 0x27 + +194); then 0x0886E3CC (fighter, 8, 4) (0x20 frame). */
SFA_FUNC(0893EEB0, f61848_by_75_16ec_27_e3cc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0893EEC4u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    int high = (int32_t)ARG(0) < 0;
    ARG(0) = c->r[16];
    if (high) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] += 0x27;
        *B(c->r[16] + 596) = 0;
        c->r[5] &= 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x0893EEF4u; f_088616EC(c);
        ARG(0) = c->r[16];
    }
    c->r[5] = 8; c->r[6] = 4; c->r[31] = 0x0893EF04u; f_0886E3CC(c);
    frame_s0_out(c);
}

void f_0887D144(Cpu *c); void f_0886D468(Cpu *c); void f_088370D8(Cpu *c); void f_08837098(Cpu *c);

/* (fighter): its count at +82 one down; when it runs out, +7 = 2, +82 = 0x35, +237 = 1 when +81 is set
 * (else -1) and 0x0887FD2C (fighter, -6, 0x4A) (0x20 frame). Two copies. */
static void count_82_fd2c_4a_at(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if (c->r[5] == 0) {
        c->r[5] = 2;
        c->r[6] = 0x35;
        *B(ARG(0) + 7) = 2;
        *H(ARG(0) + 82) = 0x35;
        c->r[6] = (uint32_t)S8(ARG(0) + 81);
        c->r[5] = c->r[6] != 0 ? 1 : 0xFFFFFFFFu;
        *B(ARG(0) + 237) = (uint8_t)c->r[5];
        c->r[5] = 0xFFFFFFFAu;
        c->r[6] = 0x4A; c->r[31] = back; f_0887FD2C(c);
    }
    frame_out(c);
}
SFA_FUNC(08903A50, count_82_fd2c_4a) { count_82_fd2c_4a_at(c, 0x08903AA0u); }
SFA_FUNC(08951540, count_82_fd2c_4a_b) { count_82_fd2c_4a_at(c, 0x08951590u); }

/* (fighter): 0x08862004; when it says so, step s, it lands (y +20 its floor +132, +235 and +73
 * cleared), 0x0887C614 and 0x088616EC (fighter, 0x1B); else 0x08861848 (0x20 frame). Two copies. */
static void land_step_235_16ec_1b_at(Cpu *c, uint32_t s, uint32_t b1, uint32_t b_else, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f_08862004(c);
    if (c->r[2] == 0) {
        ARG(0) = c->r[16]; c->r[31] = b_else; f_08861848(c);
    } else {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = s;
        *B(c->r[16] + 7) = (uint8_t)s;
        ARG(0) <<= 16;
        *W(c->r[16] + 20) = ARG(0);
        *B(c->r[16] + 235) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[31] = b2; f_0887C614(c);
        ARG(0) = c->r[16]; c->r[5] = 0x1B; c->r[31] = b3; f_088616EC(c);
    }
    frame_s0_out(c);
}
SFA_FUNC(08945618, land_step_5_16ec_1b) { land_step_235_16ec_1b_at(c, 5, 0x0894562Cu, 0x0894563Cu, 0x08945664u, 0x08945670u); }
SFA_FUNC(08945758, land_step_8_16ec_1b) { land_step_235_16ec_1b_at(c, 8, 0x0894576Cu, 0x0894577Cu, 0x089457A4u, 0x089457B0u); }

/* (fighter): +7 one up, +310 = 1, +83 = 50, 0x0887D144, 0x0886D468, 0x088370D8, then 0x088616EC
 * (fighter, 0x25) (0x20 frame). */
SFA_FUNC(0893FBAC, up_310_83_four_calls_25) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 310) = 1;
    ARG(0) = c->r[16] + 0x53;
    c->r[5] = 0x32;
    *B(ARG(0)) = 0x32;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0893FBE8u; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0893FBF0u; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0893FBF8u; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[5] = 0x25; c->r[31] = 0x0893FC04u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): 0x08862004; when it says so, +7 one up, it lands (y +20 its floor +132, +73 cleared) and
 * 0x088616EC (fighter, 0x2C); else 0x08861848 (0x20 frame). */
SFA_FUNC(08942BDC, f2004_up_land_16ec_2c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08942BF0u; f_08862004(c);
    if (c->r[2] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08942C00u; f_08861848(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] << 16;
        *W(c->r[16] + 20) = ARG(0);
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x2C; c->r[31] = 0x08942C34u; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* (fighter): when bit 7 of its +75 is set, +262 cleared, its owner's (+92) +543 = 5, turned round (+11)
 * and 0x0886469C; else 0x0886DB2C and 0x08861848 (0x20 frame). */
SFA_FUNC(08944D94, by_75_turn_469c_or_db2c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = *W(c->r[16] + 92);
        *B(c->r[16] + 262) = 0;
        c->r[5] = 5;
        *B(ARG(0) + 543) = 5;
        c->r[5] = *B(c->r[16] + 11) ^ 1;
        ARG(0) = c->r[16];
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        c->r[31] = 0x08944DD0u; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x08944DE0u; f_0886DB2C(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08944DE8u; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): +7 = 1, +262 = 1, 0x0886CA2C (fighter, 3 + +194), 0x08837098, +551 cleared, then
 * 0x088616EC (fighter, 9 + 2 x +194) (0x20 frame). */
SFA_FUNC(08950058, ca2c_7098_16ec_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 7) = 1;
    c->r[5] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 262) = 1;
    c->r[5] = ARG(0) + 3;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08950088u; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08950090u; f_08837098(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194) << 1;
    c->r[5] = ARG(0) + 9;
    *B(c->r[16] + 551) = 0;
    c->r[5] &= 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x089500ACu; f_088616EC(c);
    frame_s0_out(c);
}

/* (obj): one step of its flight: x (+16) by +96 its way (+11), +96 slowed by +104 and both cleared
 * below zero; y (+20) by +100, +100 sped by +108 (v0 the new +100). */
SFA_FUNC(08952500, fly_step_slowing) {
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = *B(ARG(0) + 11);
    c->r[5] = c->r[7] == 0 ? 0 - c->r[6] : c->r[6];
    c->r[7] = *W(ARG(0) + 16);
    c->r[8] = *W(ARG(0) + 104);
    c->r[5] = c->r[7] + c->r[5];
    *W(ARG(0) + 16) = c->r[5];
    c->r[5] = c->r[6] + c->r[8];
    *W(ARG(0) + 96) = c->r[5];
    if ((int32_t)c->r[5] < 0) { *W(ARG(0) + 104) = 0; *W(ARG(0) + 96) = 0; }
    c->r[5] = *W(ARG(0) + 20);
    c->r[2] = *W(ARG(0) + 100);
    c->r[6] = *W(ARG(0) + 108);
    c->r[5] += c->r[2];
    *W(ARG(0) + 20) = c->r[5];
    c->r[2] += c->r[6];
    *W(ARG(0) + 100) = c->r[2];
}

SFA_FUNC(0890AD48, count_337_or_jump) { count_337_or_jump_at(c, 0x0890AD9Cu); }
SFA_FUNC(08954984, count_337_or_jump_b) { count_337_or_jump_at(c, 0x089549D8u); }
SFA_FUNC(0890CBA0, f2004_no_land_163c) { f2004_no_land_163c_at(c, 0x0890CBB4u, 0x0890CBC4u, 0x0890CBF4u); }
SFA_FUNC(089567DC, f2004_no_land_163c_b) { f2004_no_land_163c_at(c, 0x089567F0u, 0x08956800u, 0x08956830u); }
SFA_FUNC(0892F294, fly_step_until_floor) { fly_step_until_floor_at(c); }
SFA_FUNC(0895768C, fly_step_until_floor_b) { fly_step_until_floor_at(c); }



/* (fighter): its count at +82 one down; once it is below zero, its owner's (+92) +543 = 5 and
 * 0x0886469C; else 0x0886DB2C and 0x08861848 (0x20 frame). */
SFA_FUNC(089602A4, count_82_owner_543_469c) {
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
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = 5;
        *B(ARG(0) + 543) = 5;
        ARG(0) = c->r[16]; c->r[31] = 0x089602E0u; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x089602F0u; f_0886DB2C(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089602F8u; f_08861848(c);
    }
    frame_s0_out(c);
}


/* (fighter): 0x08861848; when its +77 is below zero, +7 one up, +77 cleared, in the air (+73 = 1) and
 * 0x0886B144 (fighter, 0x58); else 0x0886DDCC (0x20 frame). */
SFA_FUNC(08960FA8, f61848_by_77_neg_jump_b144_58) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08960FBCu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 77) = 0;
        *B(c->r[16] + 73) = 1;
        ARG(0) = c->r[16]; c->r[5] = 0x58; c->r[31] = 0x08960FECu; f_0886B144(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x08960FFCu; f_0886DDCC(c);
    }
    frame_s0_out(c);
}

void f_0887C408(Cpu *c);

/* (fighter): 0x0886469C when bit 7 of its +75 is set; else, when its +77 is set, x (+16) 0x20000 its
 * way (+11), then 0x08861848 (0x20 frame). */
SFA_FUNC(089624B0, by_75_469c_or_step_x_20000_c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) { c->r[31] = 0x089624CCu; f_0886469C(c); frame_out(c); return; }
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    if (c->r[5] != 0) {
        c->r[7] = *B(ARG(0) + 11);
        c->r[6] = *W(ARG(0) + 16);
        c->r[5] = 0x20000;
        c->r[5] = c->r[7] != 0 ? c->r[6] + c->r[5] : c->r[6] - c->r[5];
        *W(ARG(0) + 16) = c->r[5];
    }
    c->r[31] = 0x0896250Cu; f_08861848(c);
    frame_out(c);
}

/* (fighter): step 3 and 0x088616EC (fighter, 0) when its +193 is clear; else step 5, +240 = 180, +82
 * and +820 cleared, turned round (+11) and 0x088616EC (fighter, 1) (0x20 frame). */
SFA_FUNC(08969F24, by_193_step_3_or_turn) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 193);
    *W(c->r[29] + 16) = c->r[31];
    int set = c->r[5] != 0;
    c->r[5] = 5;
    if (!set) {
        c->r[5] = 3;
        *B(ARG(0) + 7) = 3;
        c->r[5] = 0; c->r[31] = 0x08969F48u; f_088616EC(c);
        frame_out(c);
        return;
    }
    *B(ARG(0) + 7) = 5;
    c->r[6] = 0xB4;
    c->r[5] = *B(ARG(0) + 11);
    *H(ARG(0) + 240) = 0xB4;
    *H(ARG(0) + 82) = 0;
    *W(ARG(0) + 820) = 0;
    c->r[5] ^= 1;
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
    c->r[5] = 1; c->r[31] = 0x08969F7Cu; f_088616EC(c);
    frame_out(c);
}

/* (fighter): its count at +83 one down; once it is below zero, +7 one up, +100 = 0, +108 = -0x5800 and
 * 0x0887C408 (fighter, +337, 0x211) (0x20 frame). */
SFA_FUNC(0896B2F8, count_83_fall_c408) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x53;
    c->r[6] = (uint32_t)S8(c->r[5]) - 1;
    c->r[7] = c->r[6] << 24;
    *B(c->r[5]) = (uint8_t)c->r[6];
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 24);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        c->r[6] = 0xFFFFA800u;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        *W(ARG(0) + 100) = 0;
        c->r[5] = (uint32_t)S8(ARG(0) + 337);
        *W(ARG(0) + 108) = 0xFFFFA800u;
        c->r[6] = 0x211; c->r[31] = 0x0896B348u; f_0887C408(c);
    }
    frame_out(c);
}

/* (fighter): +7 one up, +644 = 3, +262 = 1, +543 = 8, +696 and +235 cleared, 0x08837098, then 0x088616EC
 * (fighter, 4) (0x20 frame). */
SFA_FUNC(0896CE58, up_644_543_8_7098_16ec_4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = 3;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 644) = 3;
    c->r[5] = 8;
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 543) = 8;
    *B(c->r[16] + 696) = 0;
    *B(c->r[16] + 235) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0896CE9Cu; f_08837098(c);
    ARG(0) = c->r[16]; c->r[5] = 4; c->r[31] = 0x0896CEA8u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): when its +77 is above zero, +7 one up, its speeds set (+96 -0x10000, +104 0, +100
 * 0x58000) and 0x0886B144 (fighter, 0x46); then 0x08861848 (0x20 frame). */
SFA_FUNC(0896F438, if_77_jump_b144_46) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] > 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xFFFF0000u;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 96) = 0xFFFF0000u;
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0x58000;
        *W(c->r[16] + 100) = 0x58000;
        ARG(0) = c->r[16]; c->r[5] = 0x46; c->r[31] = 0x0896F480u; f_0886B144(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0896F488u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): 0x0886469C when bit 7 of its +75 is set; else, unless its +76 is set, x (+16) 0x30000
 * back from its way (+11), then 0x08861848 (0x20 frame). */
SFA_FUNC(08972CC8, by_75_469c_or_back_30000) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 0x80;
    if (c->r[5] != 0) { c->r[31] = 0x08972CE8u; f_0886469C(c); frame_out(c); return; }
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    if (c->r[5] == 0) {
        c->r[6] = *W(ARG(0) + 16);
        c->r[7] = *B(ARG(0) + 11);
        c->r[5] = c->r[7] != 0 ? 0xFFFD0000u : 0x30000u;
        c->r[5] = c->r[6] + c->r[5];
        *W(ARG(0) + 16) = c->r[5];
    }
    c->r[31] = 0x08972D20u; f_08861848(c);
    frame_out(c);
}

/* (fighter): 0x08862004; when it says so, +7 one up, it lands (y +22 its floor +132; +20, +73 cleared)
 * and 0x0887C614; then 0x08861848 unless its +77 is set (0x20 frame). */
SFA_FUNC(08975AA4, f2004_land_unless_77_61848) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08975AB8u; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        *H(c->r[16] + 20) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x08975AE4u; f_0887C614(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08975AF8u; f_08861848(c); }
    frame_s0_out(c);
}

/* (fighter): 0x0886469C when bit 7 of its +75 is set; else, when its +77 is set, +77 cleared and
 * 0x0886B144 (fighter, 0x31), then 0x08861848 and 0x0886DDCC (0x20 frame). */
SFA_FUNC(089765AC, by_75_469c_or_b144_31) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089765D4u; f_0886469C(c);
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) {
            *B(c->r[16] + 77) = 0;
            ARG(0) = c->r[16]; c->r[5] = 0x31; c->r[31] = 0x089765F4u; f_0886B144(c);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x089765FCu; f_08861848(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08976604u; f_0886DDCC(c);
    }
    frame_s0_out(c);
}

void f_08822EAC(Cpu *c);

/* (fighter): the handler for its +7 from table A (table B when its +192 is 2), called (0x20 frame).
 * Three copies. */
static void step_7_by_192_at(Cpu *c, uint32_t tA, uint32_t tB, uint32_t bA, uint32_t bB) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 192);
    c->r[5] = *B(ARG(0) + 7);
    c->r[7] = 2;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] <<= 2;
    if (c->r[6] == 2) { c->r[6] = tB; c->r[31] = bB; }
    else { c->r[6] = tA; c->r[31] = bA; }
    c->r[5] = *W(c->r[5] + c->r[6]);
    rt_call_indirect(c, c->r[5]);
    frame_out(c);
}
SFA_FUNC(089605C8, step_7_by_192_5e10) { step_7_by_192_at(c, 0x08A85E10u, 0x08A85E44u, 0x089605FCu, 0x08960620u); }
SFA_FUNC(0897FD90, step_7_by_192_27f4) { step_7_by_192_at(c, 0x08A927F4u, 0x08A92818u, 0x0897FDC4u, 0x0897FDE8u); }
SFA_FUNC(08991EC4, step_7_by_192_6874) { step_7_by_192_at(c, 0x08A96874u, 0x08A968A8u, 0x08991F1Cu, 0x08991EF8u); }


/* (obj): step (+4) one up, +86, +164 and +148 from its owner (+88), +9 = 3, +82 = 600, then 0x0882196C
 * (obj, the word at 0x08A8E9E0) (0x20 frame). */
SFA_FUNC(089791A8, from_owner_600_picture_e9e0) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 4);
    c->r[6] = *W(ARG(0) + 88);
    c->r[5] += 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    c->r[5] = *H(c->r[6] + 86);  *H(ARG(0) + 86) = (uint16_t)c->r[5];
    c->r[5] = *W(c->r[6] + 164); *W(ARG(0) + 164) = c->r[5];
    c->r[5] = *W(c->r[6] + 148);
    c->r[7] = 3;
    *W(ARG(0) + 148) = c->r[5];
    c->r[6] = 0x258;
    *B(ARG(0) + 9) = 3;
    *H(ARG(0) + 82) = 0x258;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(0x08A8E9E0u);
    c->r[31] = 0x089791F8u; f_0882196C(c);
    frame_out(c);
}

/* (fighter): +7 one up, +262 = 1, +696 cleared, 0x0886CA2C (fighter, 3 + +194), 0x08837098, then
 * 0x088616EC (fighter, 0xB + +194) (0x20 frame). */
SFA_FUNC(0897C954, up_262_ca2c_7098_16ec_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[5] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 262) = 1;
    c->r[5] = ARG(0) + 3;
    *B(c->r[16] + 696) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0897C98Cu; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0897C994u; f_08837098(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0xB) & 0xFFFF;
    c->r[31] = 0x0897C9A8u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): when its +0x345 is set, facing (+11) from +697 and 0x0886469C; else steps reset (+7, +196
 * cleared, +197 = 2, +696 = 1, +235, +551, +567 cleared) and 0x0886163C (fighter, 1) (0x20 frame). */
SFA_FUNC(0897EF7C, by_345_469c_or_reset_163c) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x334;
    c->r[5] = (uint32_t)S8(c->r[5] + 17);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[6] = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 11) = (uint8_t)c->r[6];
        c->r[31] = 0x0897EFD4u; f_0886469C(c);
        frame_out(c);
        return;
    }
    *B(ARG(0) + 7) = 0;
    c->r[5] = 2;
    *B(ARG(0) + 196) = 0;
    c->r[6] = 1;
    *B(ARG(0) + 197) = 2;
    *B(ARG(0) + 696) = 1;
    *B(ARG(0) + 235) = 0;
    *B(ARG(0) + 551) = 0;
    *B(ARG(0) + 567) = 0;
    c->r[5] = 1; c->r[31] = 0x0897EFC0u; f_0886163C(c);
    frame_out(c);
}

/* (fighter): when bit 7 of its +75 is set: facing (+11) from +697 and 0x0886469C when its +0x345 is
 * set, else +7, +196, +123 and +235 cleared and 0x08861848; otherwise 0x08861848 (0x20 frame). */
SFA_FUNC(0897FB18, by_75_345_469c_or_reset) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 0x80;
    int high = c->r[5] != 0;
    c->r[5] = ARG(0) + 0x334;
    if (!high) { c->r[31] = 0x0897FB78u; f_08861848(c); frame_out(c); return; }
    c->r[5] = (uint32_t)S8(c->r[5] + 17);
    if (c->r[5] != 0) {
        c->r[6] = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 11) = (uint8_t)c->r[6];
        c->r[31] = 0x0897FB64u; f_0886469C(c);
        frame_out(c);
        return;
    }
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 196) = 0;
    *B(ARG(0) + 123) = 0;
    *B(ARG(0) + 235) = 0;
    c->r[31] = 0x0897FB50u; f_08861848(c);
    frame_out(c);
}

/* (fighter, n): a new object 0x08822EAC (0x22, 3) owned by it (+88), +86 = 5, +148 = 0, +120 = n
 * (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0898D634, spawn_22_with_n) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[16] = ARG(0);
    c->r[17] = (uint32_t)((int32_t)(c->r[5] << 16) >> 16);
    ARG(0) = 0x22;
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 3; c->r[31] = 0x0898D65Cu; f_08822EAC(c);
    ARG(0) = c->r[2];
    c->r[5] = 5;
    if (ARG(0) != 0) {
        *H(ARG(0) + 86) = 5;
        *W(ARG(0) + 148) = 0;
        *W(ARG(0) + 88) = c->r[16];
        ARG(0) += 0x78;
        *H(ARG(0)) = (uint16_t)c->r[17];
    }
    tail_s0_s1(c);
}

void f_08869FEC(Cpu *c); void f_0886AE04(Cpu *c);

/* (fighter): 0x08862004; when it says so, +7 one up, it lands (y +22 its floor +132; +20 and +73
 * cleared) and 0x088616EC (fighter, k); else 0x08861848 (0x20 frame). Three copies. */
static void f2004_up_land_16ec_at(Cpu *c, uint32_t k, uint32_t b1, uint32_t b_else, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f_08862004(c);
    if (c->r[2] == 0) {
        ARG(0) = c->r[16]; c->r[31] = b_else; f_08861848(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        ARG(0) = c->r[16]; c->r[5] = k; c->r[31] = b2; f_088616EC(c);
    }
    frame_s0_out(c);
}
SFA_FUNC(089A701C, f2004_up_land_16ec_7) { f2004_up_land_16ec_at(c, 7, 0x089A7030u, 0x089A7070u, 0x089A7060u); }
SFA_FUNC(089A7894, f2004_up_land_16ec_18) { f2004_up_land_16ec_at(c, 0x18, 0x089A78A8u, 0x089A78E8u, 0x089A78D8u); }
SFA_FUNC(089A843C, f2004_up_land_16ec_7_b) { f2004_up_land_16ec_at(c, 7, 0x089A8450u, 0x089A8490u, 0x089A8480u); }

SFA_FUNC(089A9FF8, by_75_469c_or_step_x_20000_d) { by_75_469c_or_step_x_at(c, 0x089AA050u, 0x089AA03Cu); }

/* (fighter): 0x08861848; unless its +76 is set, +7 one up, +237 cleared and +573 the half-word at
 * 0x08A9E868 for its +194 (0x20 frame). */
SFA_FUNC(089A7394, f61848_up_573_by_194_e868) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089A73A8u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] + c->r[5];
        c->r[5] = 0x08A9E868u;
        *B(c->r[16] + 237) = 0;
        ARG(0) += c->r[5];
        ARG(0) = (uint32_t)S16(ARG(0));
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
    }
    frame_s0_out(c);
}

/* (fighter): when 0x0886AE04 (fighter, 0x3A) says so, +7 = 2, 0x088616EC (fighter, 0x20) and
 * 0x0886DDCC; else +7 one up and 0x088616EC (fighter, 0x1F) (0x20 frame). */
SFA_FUNC(089A8214, ae04_3a_step_2_ddcc_or_up) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0x3A; c->r[31] = 0x089A822Cu; f_0886AE04(c);
    int yes = c->r[2] != 0;
    ARG(0) = 2;
    if (yes) {
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16]; c->r[5] = 0x20; c->r[31] = 0x089A8244u; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089A824Cu; f_0886DDCC(c);
    } else {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x1F; c->r[31] = 0x089A826Cu; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* (obj, src): placed at src (x +18, y +22) moved by the pair for src's +77 in the table at 0x08A9E9C0,
 * its x mirrored when the obj faces left (+11 clear). */
SFA_FUNC(089A9144, place_by_src_77_e9c0) {
    c->r[6] = (uint32_t)S8(c->r[5] + 77) << 1;
    c->r[7] = 0x08AA0000u;
    c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
    c->r[6] += c->r[6];
    c->r[7] = 0x08A9E9C0u;
    c->r[6] += c->r[7];
    c->r[7] = (uint32_t)S16(c->r[6]);
    c->r[8] = *B(ARG(0) + 11);
    c->r[6] = (uint32_t)S16(c->r[6] + 2);
    if (c->r[8] == 0) c->r[7] = (uint32_t)((int32_t)((0 - c->r[7]) << 16) >> 16);
    c->r[8] = (uint32_t)S16(c->r[5] + 18);
    c->r[7] = c->r[8] + c->r[7];
    *H(ARG(0) + 18) = (uint16_t)c->r[7];
    c->r[5] = (uint32_t)S16(c->r[5] + 22) + c->r[6];
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
}

/* (fighter): +193 and +194 cleared; unless all three punches are held (+760 | +762 & 0x70), +193 one up
 * when 0x08869FEC answers no (0x20 frame). */
SFA_FUNC(089AAD28, count_193_by_punches) {
    c->r[29] -= 0x20;
    c->r[5] = *H(ARG(0) + 760);
    c->r[6] = *H(ARG(0) + 762);
    c->r[5] |= c->r[6];
    *B(ARG(0) + 193) = 0;
    c->r[5] &= 0xFFFF;
    *B(ARG(0) + 194) = 0;
    c->r[5] &= 0x70;
    c->r[6] = 0x70;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0x70) {
        ARG(0) = c->r[16]; c->r[31] = 0x089AAD64u; f_08869FEC(c);
        if (c->r[2] == 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 193) + 1;
            *B(c->r[16] + 193) = (uint8_t)ARG(0);
        }
    }
    frame_s0_out(c);
}

/* (fighter): when bit 7 of its +75 is set, its count at +0x338 one down, and at zero step 3 and
 * 0x088616EC (fighter, 0xD); otherwise x (+16) by +96 and 0x08861848 (0x20 frame). */
SFA_FUNC(089ABB4C, by_75_count_338_or_slide) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int high = (int32_t)c->r[5] < 0;
    c->r[5] = ARG(0) + 0x334;
    if (high) {
        c->r[6] = (uint32_t)S8(c->r[5] + 4) - 1;
        c->r[7] = c->r[6] << 24;
        *B(c->r[5] + 4) = (uint8_t)c->r[6];
        c->r[5] = (uint32_t)((int32_t)c->r[7] >> 24);
        int left = c->r[5] != 0;
        c->r[5] = 3;
        if (!left) {
            *B(ARG(0) + 7) = 3;
            c->r[5] = 0xD; c->r[31] = 0x089ABB88u; f_088616EC(c);
            frame_out(c);
            return;
        }
    }
    c->r[6] = *W(ARG(0) + 16);
    c->r[7] = *W(ARG(0) + 96);
    c->r[6] += c->r[7];
    *W(ARG(0) + 16) = c->r[6];
    c->r[31] = 0x089ABBA8u; f_08861848(c);
    frame_out(c);
}

void f_08863114(Cpu *c); void f_088D3140(Cpu *c); void f_08861674(Cpu *c); void f_088D35D0(Cpu *c);
void f_088D2DBC(Cpu *c); void f_088D36D0(Cpu *c); void f_088D3960(Cpu *c); void f_088D35C0(Cpu *c);
void f_088D31AC(Cpu *c); void f_088D3DD8(Cpu *c);

/* (fighter): when bit 7 of its +75 is set, +7 = 1, its speeds set (+96 0xA8000, +100 0xC0000, +104 0,
 * +108 -0x12000) and 0x088616EC (fighter, k); else 0x08861848 (0x20 frame). Two copies. */
static void by_75_jump_a8000_at(Cpu *c, uint32_t k, uint32_t b_16ec, uint32_t b_else) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int high = (int32_t)c->r[5] < 0;
    c->r[5] = 1;
    if (!high) { c->r[31] = b_else; f_08861848(c); frame_out(c); return; }
    *B(ARG(0) + 7) = 1;
    c->r[5] = 0xA8000;
    *W(ARG(0) + 96) = 0xA8000;
    c->r[5] = 0xC0000;
    *W(ARG(0) + 100) = 0xC0000;
    *W(ARG(0) + 104) = 0;
    c->r[5] = 0xFFFEE000u;
    *W(ARG(0) + 108) = 0xFFFEE000u;
    c->r[5] = k;
    c->r[31] = b_16ec; f_088616EC(c);
    frame_out(c);
}
SFA_FUNC(089593A8, by_75_jump_a8000_16ec_22) { by_75_jump_a8000_at(c, 0x22, 0x089593ECu, 0x08959400u); }
SFA_FUNC(089B16FC, by_75_jump_a8000_16ec_6) { by_75_jump_a8000_at(c, 6, 0x089B1740u, 0x089B1754u); }

/* (fighter): when its +77 is above zero, +7 one up, 0x0886B144 (fighter, k), 0x0886E3CC (fighter, 8, 8)
 * and (its owner +92, 8, 8); then 0x08861848 (0x20 frame). Two copies. */
static void if_77_b144_two_e3cc_at(Cpu *c, uint32_t k, uint32_t b1, uint32_t b2, uint32_t b3, uint32_t b4) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] > 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = k; c->r[31] = b1; f_0886B144(c);
        ARG(0) = c->r[16]; c->r[5] = 8; c->r[6] = 8; c->r[31] = b2; f_0886E3CC(c);
        ARG(0) = *W(c->r[16] + 92); c->r[5] = 8; c->r[6] = 8; c->r[31] = b3; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b4; f_08861848(c);
    frame_s0_out(c);
}
SFA_FUNC(0895A5DC, if_77_b144_2b_two_e3cc) { if_77_b144_two_e3cc_at(c, 0x2B, 0x0895A60Cu, 0x0895A61Cu, 0x0895A62Cu, 0x0895A634u); }
SFA_FUNC(089B2924, if_77_b144_5e_two_e3cc) { if_77_b144_two_e3cc_at(c, 0x5E, 0x089B2954u, 0x089B2964u, 0x089B2974u, 0x089B297Cu); }

/* (fighter): when bit 7 of its +75 is set, +7 one up, 0x0886163C (fighter, 0x18), 0x0887C408 (fighter,
 * +337, 0x229) and +82 = 32; else 0x088D3EC0 (0x20 frame). */
SFA_FUNC(089B85E4, by_75_163c_18_c408_229) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089B8638u; f_088D3EC0(c);
    } else {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x18; c->r[31] = 0x089B8614u; f_0886163C(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        ARG(0) = c->r[16];
        c->r[6] = 0x229; c->r[31] = 0x089B8624u; f_0887C408(c);
        ARG(0) = 0x20;
        *H(c->r[16] + 82) = 0x20;
    }
    frame_s0_out(c);
}

/* The end of a routine with the fighter in s0 (0x20 frame): +7 one up, +123 cleared, +194 and +235 =
 * 1, facing (+11) from +697, 0x08863114, 0x0886CA2C (fighter, +194), pushed (+96 0x100000, +104 0),
 * 0x088D3140, then 0x08861674 (fighter, 0x1F). */
SFA_FUNC(089B89A8, tail_up_push_100000) {
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 1;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 123) = 0;
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 194) = 1;
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x089B89D4u; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x089B89E0u; f_0886CA2C(c);
    ARG(0) = 0x100000;
    *W(c->r[16] + 96) = 0x100000;
    *W(c->r[16] + 104) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x089B89F4u; f_088D3140(c);
    ARG(0) = c->r[16]; c->r[5] = 0x1F; c->r[31] = 0x089B8A00u; f_08861674(c);
    frame_s0_out(c);
}

/* (fighter): 0x088D3EC0, 0x08862004 and 0x088D35D0; when that answers 1, step 3, +73 cleared,
 * 0x088616EC (fighter, 0x1A), 0x088D2DBC, 0x088D36D0 and 0x088D3960 (fighter, 0, 0) (0x20 frame). */
SFA_FUNC(089BB404, d35d0_1_step_3_landing) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089BB418u; f_088D3EC0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089BB420u; f_08862004(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089BB428u; f_088D35D0(c);
    ARG(0) = 1;
    int one = c->r[2] == 1;
    ARG(0) = 3;
    if (one) {
        *B(c->r[16] + 7) = 3;
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x1A; c->r[31] = 0x089BB448u; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089BB450u; f_088D2DBC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089BB458u; f_088D36D0(c);
        ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0; c->r[31] = 0x089BB468u; f_088D3960(c);
    }
    frame_s0_out(c);
}

/* (fighter): 0x088D3EC0; 0x088D35C0 (fighter, +11) once when its +76 is set (+76 cleared), 0x088D31AC
 * when its +77 is set, then 0x0886469C when bit 7 of its +75 is set (0x20 frame). */
SFA_FUNC(089BC9E4, d3ec0_35c0_31ac_469c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089BC9F8u; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) != 0) {
        c->r[5] = *B(c->r[16] + 11);
        *B(c->r[16] + 76) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x089BCA14u; f_088D35C0(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x089BCA28u; f_088D31AC(c); }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = 0x089BCA3Cu; f_0886469C(c); }
    frame_s0_out(c);
}

/* (fighter): 0x088D3DD8; when its +77 is set, +7 one up, its speeds +96 and +100 turned round and +141
 * = 30 (0x20 frame). */
SFA_FUNC(089C5010, d3dd8_if_77_bounce) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089C5024u; f_088D3DD8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = *W(c->r[16] + 96);
        ARG(0) += 1;
        c->r[6] = *W(c->r[16] + 100);
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0 - c->r[5];
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = 0 - c->r[6];
        c->r[5] = 0x1E;
        *W(c->r[16] + 100) = ARG(0);
        *B(c->r[16] + 141) = 0x1E;
    }
    frame_s0_out(c);
}

/* (fighter): 0x088D3EC0; once its owner (+92) is at step +7 29 or more, +7 one up, +82 = 0x38 and
 * 0x0886163C (fighter, 0x33) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089C6690, d3ec0_when_owner_7_29) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92);
    c->r[31] = 0x089C66ACu; f_088D3EC0(c);
    ARG(0) = *B(c->r[17] + 7);
    ARG(0) = (int32_t)ARG(0) < 29;
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0x38;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 82) = 0x38;
        ARG(0) = c->r[16]; c->r[5] = 0x33; c->r[31] = 0x089C66DCu; f_0886163C(c);
    }
    tail_s0_s1(c);
}

void f_08861724(Cpu *c); void f_08821AA8(Cpu *c); void f_089D8C40(Cpu *c); void f_089CEFC8(Cpu *c);

/* (fighter): 0x088D3EC0; its count at +832 one down, and once it is below zero +7 one up, 0x08861724
 * (its owner +92, 0x24) and +832 = 12 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089C9048, d3ec0_count_832_1724) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92);
    c->r[31] = 0x089C9064u; f_088D3EC0(c);
    ARG(0) = *W(c->r[16] + 832) - 1;
    *W(c->r[16] + 832) = ARG(0);
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[17];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x24; c->r[31] = 0x089C908Cu; f_08861724(c);
        ARG(0) = 0xC;
        *W(c->r[16] + 832) = 0xC;
    }
    tail_s0_s1(c);
}

/* (obj, rec): when the rec's +2 has reached the obj's +120, +5 one up and +82 = 0x28; then 0x08821AA8
 * and 0x088215C4 (0x20 frame). */
SFA_FUNC(089D032C, reached_120_82_28_1aa8_15c4) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 120);
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = 0x28;
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        *H(c->r[16] + 82) = 0x28;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089D0374u; f_08821AA8(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089D037Cu; f_088215C4(c);
    frame_s0_out(c);
}

/* (obj, rec): when the rec's +2 has reached the obj's +120, +5 one up, the byte or half-word field set
 * and 0x089D8C40 (obj, k); else 0x08821AA8 (0x20 frame). */
static void reached_120_set_8c40_at(Cpu *c, int half, int o, uint32_t v, uint32_t k, uint32_t b_call, uint32_t b_else) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 120);
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = b_else; f_08821AA8(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 5);
    c->r[6] = v;
    c->r[5] += 1;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    if (half) *H(ARG(0) + o) = (uint16_t)v; else *B(ARG(0) + o) = (uint8_t)v;
    c->r[5] = k;
    c->r[31] = b_call; f_089D8C40(c);
    frame_out(c);
}
SFA_FUNC(089D16E0, reached_120_82_1_8c40_1b) { reached_120_set_8c40_at(c, 1, 82, 1, 0x1B, 0x089D1724u, 0x089D1738u); }
SFA_FUNC(089D1A00, reached_120_78_2_8c40_0) { reached_120_set_8c40_at(c, 0, 78, 2, 0, 0x089D1A44u, 0x089D1A58u); }

/* (obj, rec): 0x089CEFC8 (obj, rec); when the rec's +2 has reached the obj's +80, +5 one up and +96 =
 * 0x20000; then 0x08821AA8 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089D1BF4, efc8_reached_80_speed_20000) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = c->r[5];
    c->r[31] = 0x089D1C10u; f_089CEFC8(c);
    ARG(0) = (uint32_t)S16(c->r[17] + 2);
    c->r[5] = (uint32_t)S8(c->r[16] + 80);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = 0x20000;
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        *W(c->r[16] + 96) = 0x20000;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089D1C40u; f_08821AA8(c);
    tail_s0_s1(c);
}

/* (obj): x (+16) by +96; when its +123 is set, +5 one up, its speeds set (+96 0xC0000, +100 -0x8000)
 * and 0x089D8C40 (obj, 0); else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D22F4, slide_if_123_8c40_0) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = (uint32_t)S8(ARG(0) + 123);
    c->r[5] += c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 16) = c->r[5];
    if (c->r[7] == 0) { c->r[31] = 0x089D234Cu; f_08821AA8(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 5);
    c->r[6] = 0xC0000;
    c->r[5] += 1;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[5] = 0xFFFF8000u;
    *W(ARG(0) + 96) = 0xC0000;
    *W(ARG(0) + 100) = 0xFFFF8000u;
    c->r[5] = 0;
    c->r[31] = 0x089D2338u; f_089D8C40(c);
    frame_out(c);
}

/* (obj, rec): when the rec's +2 has reached the obj's +80, +5 one up, turned round (+11), +96 from +104
 * and 0x089D8C40 (obj, 0); else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D3D8C, reached_80_turn_96_8c40_0) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] = (uint32_t)S8(ARG(0) + 80);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    if (c->r[5] != 0) { c->r[31] = 0x089D3DE4u; f_08821AA8(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 5);
    c->r[6] = *B(ARG(0) + 11);
    c->r[5] += 1;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[5] = c->r[6] ^ 1;
    c->r[6] = *W(ARG(0) + 104);
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
    *W(ARG(0) + 96) = c->r[6];
    c->r[5] = 0;
    c->r[31] = 0x089D3DD0u; f_089D8C40(c);
    frame_out(c);
}

/* (obj): x (+16) by +96, +96 sped by +104; step 2 once its x (+18) is off the stretch -176..560, else
 * 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D4724, slide_until_off_x) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = *W(ARG(0) + 104);
    c->r[5] += c->r[6];
    *W(ARG(0) + 16) = c->r[5];
    c->r[5] = ((uint32_t)S16(ARG(0) + 18) + 0xB0) & 0xFFFF;
    c->r[6] += c->r[7];
    c->r[5] = (int32_t)c->r[5] < 737;
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 96) = c->r[6];
    if (c->r[5] != 0) { c->r[31] = 0x089D4764u; f_08821AA8(c); frame_out(c); return; }
    c->r[5] = 2;
    *B(ARG(0) + 4) = 2;
    frame_out(c);
}

void f_08836E60(Cpu *c); void f_08836E90(Cpu *c); void f_08821044(Cpu *c);

SFA_FUNC(0884173C, set_up_at_100_107) { set_up_at(c, 5, 0x08A12AD0u, 0x64, 0x6B, 0x08A12AFCu, 0x08841790u); }

/* (obj): +9 and +13 cleared, +24 = 7, +12 = 1, +148 = 3, placed at (x, y), +84 the half-word at
 * 0x08ACCA14 for the byte +1 of the record the word at rec points to. Two copies. */
static void set_up_by_rec_at(Cpu *c, uint32_t rec, uint32_t x, uint32_t y) {
    c->r[5] = *W(rec);
    c->r[6] = 7;
    *B(ARG(0) + 9) = 0;
    c->r[7] = 1;
    *H(ARG(0) + 24) = 7;
    *B(ARG(0) + 12) = 1;
    c->r[6] = 3;
    *B(ARG(0) + 13) = 0;
    c->r[7] = x;
    *W(ARG(0) + 148) = 3;
    c->r[6] = y;
    *H(ARG(0) + 18) = (uint16_t)x;
    *H(ARG(0) + 22) = (uint16_t)y;
    c->r[5] = (uint32_t)S8(c->r[5] + 1);
    c->r[6] = 0x08ACCA14u;
    c->r[5] = *H(c->r[5] + c->r[5] + c->r[6]);
    *H(ARG(0) + 84) = (uint16_t)c->r[5];
}
SFA_FUNC(088849D8, set_up_at_16_204) { set_up_by_rec_at(c, 0x09525DA0u, 0x10, 0xCC); }
SFA_FUNC(08841850, set_up_at_20_220) { set_up_by_rec_at(c, 0x0951CE38u, 0x14, 0xDC); }

/* (rec, i): +8 the half-word i at 0x08A02F82, +88 and +92 the words i at 0x08AD923C and 0x08AD9220, the
 * floats +36, +40, +44 = 1.0. */
SFA_FUNC(08805C64, set_up_by_i_2f82) {
    c->r[7] = 0x08A00000u;
    c->r[6] = c->r[5] + c->r[5];
    c->r[7] = 0x08A02F82u;
    c->r[6] = *H(c->r[6] + c->r[7]);
    c->r[5] <<= 2;
    *W(ARG(0) + 8) = c->r[6];
    c->r[6] = *W(c->r[5] + 0x08AD923Cu);
    c->r[7] = 0x08AE0000u;
    *W(ARG(0) + 88) = c->r[6];
    c->r[6] = 0x08AD9220u;
    c->r[5] = *W(c->r[5] + c->r[6]);
    c->r[6] = 0x3F800000u;
    *W(ARG(0) + 92) = c->r[5];
    c->f[12] = c->r[6];
    *W(ARG(0) + 36) = c->f[12];
    *W(ARG(0) + 40) = c->f[12];
    *W(ARG(0) + 44) = c->f[12];
}

/* (obj): +2 = 7 while its +7 is set; else, when any of the buttons 0x8180 in the word at 0x08B014D8 is
 * held, step 0x49 (0x4A when its +8 is clear), +2 = 8 and +9 = -1. */
SFA_FUNC(08817CCC, by_7_or_buttons_8180_b) {
    c->r[5] = (uint32_t)S8(ARG(0) + 7);
    int set = c->r[5] != 0;
    c->r[5] = 7;
    if (set) { *B(ARG(0) + 2) = 7; return; }
    c->r[5] = *W(0x08B014D8u) & 0x8180;
    if (c->r[5] == 0) return;
    c->r[5] = (uint32_t)S8(ARG(0) + 8);
    c->r[5] = c->r[5] == 0 ? 0x4A : 0x49;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    c->r[5] = 8;
    c->r[6] = 0xFFFFFFFFu;
    *B(ARG(0) + 2) = 8;
    *B(ARG(0) + 9) = 0xFF;
}

/* (fighter): the half-word at 0x09524A68 loses the byte for its +361 at 0x08A0FB58 (0x48 from 16 on);
 * then 0x08836E60 (the byte at 0x08A0FB68 for 0x08821368's answer & 0x1F) and 0x08836E90 (0x20 frame). */
SFA_FUNC(08836EBC, take_by_361_random_6e60) {
    c->r[29] -= 0x20;
    ARG(0) = (uint32_t)S8(ARG(0) + 361);
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] = (int32_t)ARG(0) < 16;
    c->r[5] = 0x48;
    if (c->r[6] != 0) {
        c->r[5] = 0x08A0FB58u;
        ARG(0) += c->r[5];
        c->r[5] = (uint32_t)S8(ARG(0));
    }
    ARG(0) = 0x09520000u;
    c->r[6] = (uint32_t)S16(0x09524A68u);
    c->r[5] = c->r[6] - c->r[5];
    *H(0x09524A68u) = (uint16_t)c->r[5];
    c->r[31] = 0x08836EF8u; f_08821368(c);
    c->r[5] = 0x08A0FB68u;
    ARG(0) = (c->r[2] & 0x1F) + c->r[5];
    ARG(0) = (uint32_t)S8(ARG(0));
    c->r[31] = 0x08836F10u; f_08836E60(c);
    c->r[31] = 0x08836F18u; f_08836E90(c);
    frame_out(c);
}

/* (obj): +5 one up, +132 from y (+22), its speeds set (+96 0x1000, +104 0, +100 0x40000, +108 -0x1800),
 * +96 and +104 turned round when it faces left (+11 clear). */
SFA_FUNC(089D7E88, next_hop_by_facing) {
    c->r[5] = *B(ARG(0) + 5);
    c->r[6] = (uint32_t)S16(ARG(0) + 22);
    c->r[5] += 1;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[5] = 0x1000;
    *H(ARG(0) + 132) = (uint16_t)c->r[6];
    *W(ARG(0) + 96) = 0x1000;
    *W(ARG(0) + 104) = 0;
    c->r[5] = 0x40000;
    *W(ARG(0) + 100) = 0x40000;
    c->r[6] = 0xFFFFE800u;
    c->r[5] = *B(ARG(0) + 11);
    *W(ARG(0) + 108) = 0xFFFFE800u;
    if (c->r[5] != 0) return;
    c->r[5] = *W(ARG(0) + 96);
    c->r[6] = *W(ARG(0) + 104);
    c->r[5] = 0 - c->r[5];
    *W(ARG(0) + 96) = c->r[5];
    c->r[5] = 0 - c->r[6];
    *W(ARG(0) + 104) = c->r[5];
}

/* (obj): 0x08821044; once y (+22) is above its floor (+132), +5 one up, y the floor and 0x089D8C40
 * (obj, the signed byte at +o) (0x20 frame). Two copies. */
static void f1044_land_8c40_at(Cpu *c, int o, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f_08821044(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 5);
        c->r[6] = (uint32_t)S8(c->r[16] + o);
        c->r[5] += 1;
        *B(c->r[16] + 5) = (uint8_t)c->r[5];
        c->r[5] = c->r[6] << 24;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        c->r[5] = (uint32_t)((int32_t)c->r[5] >> 24) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = b2; f_089D8C40(c);
    }
    frame_s0_out(c);
}
SFA_FUNC(089D7FA0, f1044_land_8c40_138) { f1044_land_8c40_at(c, 138, 0x089D7FB4u, 0x089D7FF0u); }
SFA_FUNC(089D82C8, f1044_land_8c40_137) { f1044_land_8c40_at(c, 137, 0x089D82DCu, 0x089D8318u); }

void f_0885C350(Cpu *c); void f_0885C374(Cpu *c); void f_088619EC(Cpu *c); void f_08828C04(Cpu *c);
void f_08870140(Cpu *c);

/* (obj): shown (+1 = 1) at its owner's (+88) place moved by (-0xB0, 9), then 0x0880AEA8 (2, the 32-byte
 * record for its +32 at 0x08ACC480, 0, 7, 1) (0x30 frame). */
SFA_FUNC(08846AB0, on_owner_aea8_by_32) {
    c->r[29] -= 0x30;
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = 1;
    *B(ARG(0) + 1) = 1;
    c->r[6] = (uint32_t)S16(c->r[5] + 18);
    c->r[7] = (uint32_t)S16(ARG(0) + 32);
    c->r[6] -= 0xB0;
    *H(ARG(0) + 18) = (uint16_t)c->r[6];
    c->r[5] = (uint32_t)S16(c->r[5] + 22) + 9;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    ARG(0) = 0x08AD0000u;
    c->r[6] = c->r[7] << 5;
    c->r[5] = c->r[6] + 0x08ACC480u;
    ARG(0) = 2;
    c->r[6] = 0;
    c->r[7] = 7;
    *W(c->r[29] + 32) = c->r[31];
    c->r[8] = 1;
    c->r[31] = 0x08846B04u; f_0880AEA8(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* The end of a check (fighter in a0, n in a1, no frame): for n below 4 and bit 1 of its +337 clear, the
 * least +252 kept at +366 of the record at 0x092E3EA0 (0x092E4338 when +337 is clear). */
SFA_FUNC(08859A14, tail_least_252_366) {
    c->r[5] = (int32_t)c->r[5] < 4;
    if (c->r[5] == 0) return;
    c->r[5] = (uint32_t)S8(ARG(0) + 337);
    c->r[6] = c->r[5] & 2;
    if (c->r[6] != 0) return;
    int set = c->r[5] != 0;
    ARG(0) = (uint32_t)S16(ARG(0) + 252);
    c->r[5] = set ? 0x092E3EA0u : 0x092E4338u;
    c->r[6] = (uint32_t)S16(c->r[5] + 366);
    c->r[6] = (int32_t)ARG(0) < (int32_t)c->r[6];
    if (c->r[6] != 0) *H(c->r[5] + 366) = (uint16_t)ARG(0);
}

/* (fighter): +586 = 0x7F, +568 = 1, +116 = 8; when its +112 is not below zero, +538 set and +698 clear,
 * +655 = 0x16, +117 = 0xC and 0x0885C350; else +631 cleared and 0x0885C374 (0x20 frame). */
SFA_FUNC(0885C3E4, set_586_c350_or_c374) {
    c->r[29] -= 0x20;
    c->r[5] = 0x7F;
    c->r[6] = 1;
    *B(ARG(0) + 586) = 0x7F;
    *B(ARG(0) + 568) = 1;
    c->r[6] = (uint32_t)S16(ARG(0) + 112);
    c->r[5] = 8;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 116) = 8;
    if ((int32_t)c->r[6] >= 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 538);
        if (c->r[5] != 0) {
            c->r[5] = (uint32_t)S8(ARG(0) + 698);
            int set = c->r[5] != 0;
            c->r[5] = 0x16;
            if (!set) {
                c->r[6] = 0xC;
                *B(ARG(0) + 655) = 0x16;
                *B(ARG(0) + 117) = 0xC;
                c->r[31] = 0x0885C434u; f_0885C350(c);
                frame_out(c);
                return;
            }
        }
    }
    *B(ARG(0) + 631) = 0;
    c->r[31] = 0x0885C448u; f_0885C374(c);
    frame_out(c);
}

/* (fighter): when the round's +18 is 10, +7 one up, +671 and +591 = 1, turned round (+11) and
 * 0x0886163C (fighter, 2); else 0x08861848 (0x20 frame). */
SFA_FUNC(0885F5B8, round_18_10_turn_163c_2) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(0x092E1228u + 18);
    c->r[5] = 0xA;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] != 0xA) { c->r[31] = 0x0885F5E0u; f_08861848(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 7);
    c->r[7] = *B(ARG(0) + 11);
    c->r[5] += 1;
    c->r[6] = 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *B(ARG(0) + 671) = 1;
    *B(ARG(0) + 591) = 1;
    c->r[5] = c->r[7] ^ 1;
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
    c->r[5] = 2; c->r[31] = 0x0885F614u; f_0886163C(c);
    frame_out(c);
}

/* (fighter): y (+22) 4 up; while it is still past its floor (+132), 0x08861848; else +7 one up, y
 * +20 the floor and 0x088616EC (fighter, 0) (0x20 frame). */
SFA_FUNC(0885FB40, rise_4_until_floor) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 22);
    c->r[5] = (uint32_t)S16(ARG(0) + 132);
    c->r[6] -= 4;
    c->r[7] = c->r[6] << 16;
    *H(ARG(0) + 22) = (uint16_t)c->r[6];
    c->r[6] = (uint32_t)((int32_t)c->r[7] >> 16);
    c->r[6] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] != 0) { c->r[31] = 0x0885FB9Cu; f_08861848(c); frame_out(c); return; }
    c->r[6] = *B(ARG(0) + 7);
    c->r[5] <<= 16;
    c->r[6] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[6];
    *W(ARG(0) + 20) = c->r[5];
    c->r[5] = 0; c->r[31] = 0x0885FB88u; f_088616EC(c);
    frame_out(c);
}

/* (fighter): while its count at +127 is set, 0x088619EC and one down; else the handler the table at
 * 0x08A19588 holds for its +6, called; then 0x08828C04 (0x20 frame). */
SFA_FUNC(088615D4, count_127_or_step_6_9588) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 127);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x088615F4u; f_088619EC(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 127) - 1;
        *B(c->r[16] + 127) = (uint8_t)ARG(0);
    } else {
        ARG(0) = *B(c->r[16] + 6);
        c->r[5] = 0x08A19588u;
        c->r[5] = *W((ARG(0) << 2) + c->r[5]);
        ARG(0) = c->r[16]; c->r[31] = 0x08861624u; rt_call_indirect(c, c->r[5]);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0886162Cu; f_08828C04(c);
    frame_s0_out(c);
}

/* (fighter): when it stands free (steps 1, 1, 1, 1, +112 not below zero, +73 and +116 clear) and its
 * +74 is below 11, +123 cleared and +74 = 30. */
SFA_FUNC(0886E354, stands_74_30) {
    c->r[5] = 1;
    static const uint8_t steps[4] = { 4, 5, 6, 7 };
    for (int i = 0; i < 4; i++) {
        c->r[6] = *B(ARG(0) + steps[i]);
        if (c->r[6] != 1) return;
    }
    c->r[5] = (uint32_t)S16(ARG(0) + 112);
    if ((int32_t)c->r[5] < 0) return;
    c->r[5] = (uint32_t)S8(ARG(0) + 73);
    if (c->r[5] != 0) return;
    c->r[5] = *B(ARG(0) + 116);
    if (c->r[5] != 0) return;
    c->r[5] = (uint32_t)S8(ARG(0) + 74);
    c->r[5] = (int32_t)c->r[5] < 11;
    int low = c->r[5] != 0;
    c->r[5] = 0x1E;
    if (!low) return;
    *B(ARG(0) + 123) = 0;
    *B(ARG(0) + 74) = 0x1E;
}

/* (fighter, k): unless its +657 is k (signed byte), 0x08870140 (fighter, 0, 0x8000), and (fighter, 1,
 * 0x8000) too when its +593 is 2 or more (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0886F3C4, two_0140_unless_657) {
    c->r[29] -= 0x20;
    c->r[5] <<= 24;
    c->r[6] = (uint32_t)S8(ARG(0) + 657);
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> 24);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[6] != c->r[5]) {
        c->r[17] = 0x8000;
        ARG(0) = c->r[16];
        c->r[5] = 0;
        c->r[6] = 0x8000; c->r[31] = 0x0886F3FCu; f_08870140(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 593);
        ARG(0) = (int32_t)ARG(0) < 2;
        int low = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!low) { c->r[5] = 1; c->r[6] = c->r[17]; c->r[31] = 0x0886F418u; f_08870140(c); }
    }
    tail_s0_s1(c);
}

void f_08823338(Cpu *c); void f_088231C8(Cpu *c);

/* (fighter, rec): +492 from the rec's half-word; 0x08879C8C (fighter, rec + 2) when its low five bits
 * are below +375 (above it when `above`), else 0x0887A10C (fighter, rec + 2) (0x20 frame). Two copies. */
static void by_492_vs_375_at(Cpu *c, int above, uint32_t b_a10c, uint32_t b_9c8c) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(c->r[5]);
    c->r[7] = c->r[5] + 2;
    *H(ARG(0) + 492) = (uint16_t)c->r[6];
    c->r[5] = (uint32_t)S16(ARG(0) + 492) & 0x1F;
    c->r[6] = (uint32_t)S8(ARG(0) + 375);
    c->r[6] = above ? (int32_t)c->r[6] < (int32_t)c->r[5] : (int32_t)c->r[5] < (int32_t)c->r[6];
    c->r[5] = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    int yes = c->r[6] != 0;
    ARG(0) = c->r[7];
    c->r[6] = ARG(0);
    ARG(0) = c->r[5];
    c->r[5] = c->r[6];
    if (yes) { c->r[31] = b_9c8c; f_08879C8C(c); }
    else { c->r[31] = b_a10c; f_0887A10C(c); }
    frame_out(c);
}
SFA_FUNC(08879118, by_492_below_375) { by_492_vs_375_at(c, 0, 0x08879158u, 0x08879174u); }
SFA_FUNC(08879180, by_492_above_375) { by_492_vs_375_at(c, 1, 0x088791C0u, 0x088791DCu); }

/* (fighter, rec): when the rec's first half-word is below +375, the bits of its second cleared from
 * +544; then 0x0887A10C (fighter, rec + 4) (0x20 frame). */
SFA_FUNC(0887A018, clear_544_bits_a10c) {
    c->r[29] -= 0x20;
    c->r[6] = c->r[5] + 2;
    c->r[7] = (uint32_t)S16(c->r[6]);
    c->r[8] = c->r[6] + 2;
    c->r[7] ^= 0xFFFF;
    c->r[5] = (uint32_t)S16(c->r[5]);
    c->r[6] = c->r[7] << 16;
    c->r[7] = (uint32_t)S8(ARG(0) + 375);
    c->r[7] = (int32_t)c->r[5] < (int32_t)c->r[7];
    c->r[6] = (uint32_t)((int32_t)c->r[6] >> 16);
    c->r[5] = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[8];
    if (c->r[7] != 0) {
        c->r[7] = (uint32_t)S16(c->r[5] + 544);
        c->r[6] = c->r[7] & c->r[6];
        *H(c->r[5] + 544) = (uint16_t)c->r[6];
    }
    c->r[6] = ARG(0);
    ARG(0) = c->r[5];
    c->r[5] = c->r[6];
    c->r[31] = 0x0887A06Cu; f_0887A10C(c);
    frame_out(c);
}

/* The end of a set-up with the fighter in s0 (s0..s2 kept at 0.., 0x10 frame): +511 = bit 0 of s2, the
 * list the pair of words at s1 holds for it read: +486 its first half-word, +512 and +532 the rest;
 * +565 and +501 cleared. */
SFA_FUNC(0887B250, tail_list_by_s2_bit0) {
    ARG(0) = 0;
    c->r[5] = c->r[18] & 1;
    if (c->r[5] != 0) ARG(0) = 1;
    c->r[5] = ARG(0) << 2;
    c->r[17] += c->r[5];
    c->r[17] = *W(c->r[17]);
    *B(c->r[16] + 511) = (uint8_t)ARG(0);
    c->r[2] = c->r[17] + 2;
    ARG(0) = (uint32_t)S16(c->r[17]);
    *W(c->r[16] + 512) = c->r[2];
    *H(c->r[16] + 486) = (uint16_t)ARG(0);
    *W(c->r[16] + 532) = c->r[2];
    *B(c->r[16] + 565) = 0;
    *B(c->r[16] + 501) = 0;
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[18] = *W(c->r[29] + 8);
    c->r[31] = *W(c->r[29] + 12);
    c->r[29] += 0x10;
}

/* (obj): its count at +82 one down; once it is below zero step 2, else it flies one step (x +16 by +96,
 * y +20 by +100) and 0x088215C4 (0x20 frame). */
SFA_FUNC(0887EB24, count_82_fly_215c4) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if ((int32_t)c->r[5] < 0) { c->r[5] = 2; *B(ARG(0) + 4) = 2; frame_out(c); return; }
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = *W(ARG(0) + 20);
    c->r[5] += c->r[6];
    c->r[6] = *W(ARG(0) + 100);
    *W(ARG(0) + 16) = c->r[5];
    c->r[5] = c->r[7] + c->r[6];
    *W(ARG(0) + 20) = c->r[5];
    c->r[31] = 0x0887EB7Cu; f_088215C4(c);
    frame_out(c);
}

/* (obj): step (+4) one up; a new object 0x08823338 (1, 0) with +90 = 1, +8 from this one's +20, +108 = 0
 * and +26 = 0x60, when there is one; then 0x088231C8 on this one (0x20 frame). */
SFA_FUNC(08881B6C, next_new_3338_31c8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 4) + 1u;
    ARG(0) = 1;
    *B(c->r[16] + 4) = (uint8_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0; c->r[31] = 0x08881B94u; f_08823338(c);
    ARG(0) = c->r[2];
    c->r[5] = 1;
    if (ARG(0) != 0) {
        *B(ARG(0) + 90) = 1;
        c->r[5] = *W(c->r[16] + 20);
        c->r[6] = 0x60;
        *W(ARG(0) + 8) = c->r[5];
        *W(ARG(0) + 108) = 0;
        *H(ARG(0) + 26) = 0x60;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08881BC0u; f_088231C8(c);
    frame_s0_out(c);
}

/* (obj): +9, +12, +13 cleared, +24 = 5, +148 = 3; at (239, 29) with +84 = 0x6F when its +82 is 3, else
 * at (330, 29) with +84 = 0x70. */
SFA_FUNC(08884BC0, set_up_by_82_3) {
    *B(ARG(0) + 9) = 0;
    *B(ARG(0) + 12) = 0;
    *B(ARG(0) + 13) = 0;
    c->r[5] = 5;
    c->r[6] = (uint32_t)S16(ARG(0) + 82);
    *H(ARG(0) + 24) = 5;
    c->r[5] = 3;
    int three = c->r[6] == 3;
    c->r[6] = 0x70;
    if (three) { c->r[6] = 0x6F; c->r[7] = 0xEF; }
    else c->r[7] = 0x14A;
    *H(ARG(0) + 84) = (uint16_t)c->r[6];
    *H(ARG(0) + 18) = (uint16_t)c->r[7];
    c->r[6] = 0x1D;
    *H(ARG(0) + 22) = 0x1D;
    *W(ARG(0) + 148) = 3;
}

/* (obj): +0 = 2, +136 = 1; when its list's (+296) +1 is clear, +136 = -1 and +116 cleared; else, when
 * the +14 of its +224 differs from +116, +0 = 1, and when its +123 is set +0 = 2, +123 cleared and +116
 * takes that +14. */
SFA_FUNC(08885874, follow_224_14) {
    c->r[6] = 2;
    *B(ARG(0)) = 2;
    c->r[5] = 1;
    c->r[7] = *W(ARG(0) + 296);
    *B(ARG(0) + 136) = 1;
    c->r[5] = *B(c->r[7] + 1);
    int set = c->r[5] != 0;
    c->r[5] = 0xFFFFFFFFu;
    if (!set) { *B(ARG(0) + 136) = 0xFF; *B(ARG(0) + 116) = 0; return; }
    c->r[5] = *W(ARG(0) + 224);
    c->r[7] = *B(ARG(0) + 116);
    c->r[8] = *B(c->r[5] + 14);
    int same = c->r[8] == c->r[7];
    c->r[7] = 1;
    if (same) return;
    c->r[8] = (uint32_t)S8(ARG(0) + 123);
    *B(ARG(0)) = 1;
    if (c->r[8] == 0) return;
    *B(ARG(0)) = 2;
    *B(ARG(0) + 123) = 0;
    c->r[5] = *B(c->r[5] + 14);
    *B(ARG(0) + 116) = (uint8_t)c->r[5];
}

void f_088D7CE0(Cpu *c);

/* (obj): its +141 one up; its +10 moved against the way of +104 by the signed byte for +141 in the table
 * at 0x08A25BB4, and at a zero there +129 one up and +112 = 32. */
SFA_FUNC(088883B4, wave_10_by_141) {
    c->r[5] = *B(ARG(0) + 141) + 1u;
    c->r[6] = 0x08A20000u;
    *B(ARG(0) + 141) = (uint8_t)c->r[5];
    c->r[5] = *B(ARG(0) + 141);
    c->r[6] = 0x08A25BB4u;
    c->r[5] += c->r[6];
    c->r[6] = (uint32_t)S8(c->r[5]);
    c->r[5] = (uint32_t)S16(ARG(0) + 10);
    if (c->r[6] == 0) {
        c->r[7] = *B(ARG(0) + 129) + 1u;
        c->r[8] = 0x20;
        *B(ARG(0) + 129) = (uint8_t)c->r[7];
        *W(ARG(0) + 112) = 0x20;
    }
    c->r[7] = *W(ARG(0) + 104);
    c->r[5] = (int32_t)c->r[7] >= 0 ? c->r[5] - c->r[6] : c->r[5] + c->r[6];
    *H(ARG(0) + 10) = (uint16_t)c->r[5];
}

/* v0 = 1 when 0x088D7CE0 says so and the bytes at 0x08E75939, 0x08E75945 and 0x08E75949 OR-ed come
 * to exactly 1, else 0 (s0, s1 kept at 0.., 0x10 frame). */
SFA_FUNC(088A05D8, d7ce0_and_flags_one) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[17];
    c->r[17] = 0x08E70000u;
    c->r[16] = 0;
    *W(c->r[29] + 8) = c->r[31];
    c->r[17] = 0x08E75910u;
    c->r[31] = 0x088A05F8u; f_088D7CE0(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S8(c->r[17] + 57);
        c->r[5] = (uint32_t)S8(c->r[17] + 41);
        c->r[6] = (uint32_t)S8(c->r[17] + 53);
        ARG(0) = ARG(0) | c->r[5] | c->r[6];
        c->r[5] = 1;
        if (ARG(0) == 1) c->r[16] = 1;
    }
    c->r[2] = c->r[16];
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[31] = *W(c->r[29] + 8);
    c->r[29] += 0x10;
}

/* (obj): the handler the table at 0x08A2BEC4 holds for its +5, called; then its step (+4) one up unless
 * the half-word at 0x08E75910 is 1 (0x20 frame). */
SFA_FUNC(088A8CCC, step_5_bec4_next_by_5910) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    c->r[5] = 0x08A2BEC4u;
    c->r[5] = *W((ARG(0) << 2) + c->r[5]);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x088A8CFCu; rt_call_indirect(c, c->r[5]);
    c->r[5] = *H(0x08E75910u);
    ARG(0) = 1;
    if (c->r[5] != 1) {
        ARG(0) = *B(c->r[16] + 4) + 1u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    frame_s0_out(c);
}

/* (obj): step (+4) one up and set up from its owner (+88: +12, +24): +9, +14, +15 and +38 cleared,
 * +13 = 1, +82 = 32, +84 = 0x15D, +86 = 9, +148 = 10. */
SFA_FUNC(088A913C, next_set_up_from_owner) {
    c->r[5] = *B(ARG(0) + 4);
    c->r[6] = *W(ARG(0) + 88);
    c->r[5] += 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    *B(ARG(0) + 9) = 0;
    c->r[5] = (uint32_t)S8(c->r[6] + 12);
    c->r[7] = 1;
    *B(ARG(0) + 12) = (uint8_t)c->r[5];
    *B(ARG(0) + 13) = 1;
    *B(ARG(0) + 14) = 0;
    *B(ARG(0) + 15) = 0;
    c->r[5] = *H(c->r[6] + 24);
    c->r[6] = 0x20;
    *H(ARG(0) + 24) = (uint16_t)c->r[5];
    *H(ARG(0) + 38) = 0;
    c->r[5] = 0x15D;
    *H(ARG(0) + 82) = 0x20;
    c->r[6] = 9;
    *H(ARG(0) + 84) = 0x15D;
    c->r[5] = 0xA;
    *H(ARG(0) + 86) = 9;
    *W(ARG(0) + 148) = 0xA;
}

/* (obj): +13 flipped while its +121 is set; x (+16) by +96; its count at +82 one down, and at zero +5
 * one up and +13 = 0xB. */
SFA_FUNC(088BD06C, blink_slide_count_82) {
    c->r[5] = (uint32_t)S8(ARG(0) + 121);
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 13) ^ 1;
        *B(ARG(0) + 13) = (uint8_t)c->r[5];
    }
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = (uint32_t)S16(ARG(0) + 82);
    c->r[5] += c->r[6];
    c->r[6] = c->r[7] - 1;
    *W(ARG(0) + 16) = c->r[5];
    c->r[5] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if (c->r[5] != 0) return;
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = 0xB;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    *B(ARG(0) + 13) = 0xB;
}

/* Objects 0x08823338 (6, 0x1C), then (0x15, 0) .. (0x15, 7) (0x20 frame). */
SFA_FUNC(088BF908, objects_6_1c_and_15) {
    c->r[29] -= 0x20;
    ARG(0) = 6;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = 0x1C; c->r[31] = 0x088BF91Cu; f_08823338(c);
    for (uint32_t k = 0; k < 8; k++) {
        ARG(0) = 0x15; c->r[5] = k;
        c->r[31] = 0x088BF928u + 12u * k; f_08823338(c);
    }
    frame_out(c);
}

/* The end of a set-up with the object in s0 (0x20 frame): for a0 from 17 to 23, when the half-word
 * a0 - 17 in a1's table at +0x28 is below 15, 0x0882196C (it, that word at 0x08A3CC78); then +82,
 * +1 and +5 cleared. */
SFA_FUNC(088D0B40, tail_picture_by_index) {
    c->r[6] = (int32_t)ARG(0) < 17;
    int low = c->r[6] != 0;
    c->r[6] = (int32_t)ARG(0) < 24;
    if (!low) {
        int in = c->r[6] != 0;
        c->r[5] += 0x28;
        if (in) {
            ARG(0) += ARG(0);
            ARG(0) = c->r[5] + ARG(0);
            ARG(0) = *H(ARG(0) - 34);
            c->r[5] = (uint32_t)((int32_t)(ARG(0) << 16) >> 16);
            ARG(0) = (int32_t)c->r[5] < 15;
            int ok = ARG(0) != 0;
            ARG(0) = c->r[5] << 2;
            if (ok) {
                c->r[5] = 0x08A3CC78u;
                ARG(0) += c->r[5];
                c->r[5] = *W(ARG(0));
                ARG(0) = c->r[16]; c->r[31] = 0x088D0B8Cu; f_0882196C(c);
            }
        }
    }
    *H(c->r[16] + 82) = 0;
    *B(c->r[16] + 1) = 0;
    *B(c->r[16] + 5) = 0;
    frame_s0_out(c);
}

/* (fighter): 0x0886469C when bit 7 of its +75 is set; else, when its +77 is set, x (+16) 0x38000 its way
 * (+11), then 0x08861848 (0x20 frame). */
SFA_FUNC(088EE57C, by_75_469c_or_step_x_38000) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) { c->r[31] = 0x088EE598u; f_0886469C(c); frame_out(c); return; }
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    if (c->r[5] != 0) {
        c->r[7] = *B(ARG(0) + 11);
        c->r[6] = *W(ARG(0) + 16);
        c->r[5] = 0x38000;
        c->r[5] = c->r[7] != 0 ? c->r[6] + c->r[5] : c->r[6] - c->r[5];
        *W(ARG(0) + 16) = c->r[5];
    }
    c->r[31] = 0x088EE5DCu; f_08861848(c);
    frame_out(c);
}

/* (fighter): +7 one up, +262 = 1, its count at +254 one down unless +80 is set, +235 and +696
 * cleared, then 0x088616EC (fighter, 0x24, or 0x25 when bit 1 of +290 is set) (0x20 frame). */
SFA_FUNC(088F059C, up_count_254_16ec_by_290) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)S8(ARG(0) + 80);
    c->r[7] = 1;
    c->r[5] = 0x24;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 262) = 1;
    if (c->r[6] == 0) {
        c->r[6] = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)c->r[6];
    }
    c->r[6] = *H(ARG(0) + 290);
    *B(ARG(0) + 235) = 0;
    *B(ARG(0) + 696) = 0;
    c->r[6] &= 2;
    if (c->r[6] != 0) c->r[5] = 0x25;
    c->r[31] = 0x088F05F0u; f_088616EC(c);
    frame_out(c);
}

/* (fighter): 0x08861848; when its +77 is set, step 3 and its speeds set (+100 0x30000, +108 -0x6000,
 * +96 0x38000 or -0x38000 facing right) (0x20 frame). */
SFA_FUNC(088F4BB0, f61848_if_77_jump_back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x088F4BC4u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    int set = ARG(0) != 0;
    ARG(0) = 3;
    if (set) {
        *B(c->r[16] + 7) = 3;
        ARG(0) = 0x30000;
        c->r[5] = 0xFFFFA000u;
        *W(c->r[16] + 100) = 0x30000;
        *W(c->r[16] + 108) = 0xFFFFA000u;
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = c->r[5] == 0 ? 0x38000u : 0xFFFC8000u;
        *W(c->r[16] + 96) = ARG(0);
    }
    frame_s0_out(c);
}

/* (fighter): x (+16) by +96; once it reaches the target x (the word at +t), it is set there, the step
 * byte +s = 2, +82 = 15 and 0x088616EC (fighter, 0x2A) (0x20 frame). Two copies. */
static void slide_to_target_at(Cpu *c, int t, int s, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16);
    c->r[7] = *W(ARG(0) + 96);
    c->r[5] += c->r[7];
    *W(ARG(0) + 16) = c->r[5];
    c->r[6] = 0;
    c->r[5] = *W(ARG(0) + t);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[7] < 0) c->r[6] = 0xFFFFFFFFu;
    c->r[7] = *W(ARG(0) + 16);
    c->r[7] = c->r[5] - c->r[7];
    c->r[6] ^= c->r[7];
    int before = (int32_t)c->r[6] >= 0;
    c->r[6] = 2;
    if (!before) {
        *B(ARG(0) + s) = 2;
        c->r[6] = 0xF;
        *W(ARG(0) + 16) = c->r[5];
        *H(ARG(0) + 82) = 0xF;
        c->r[5] = 0x2A; c->r[31] = back; f_088616EC(c);
    }
    frame_out(c);
}
SFA_FUNC(088F62C8, slide_to_104_step_7) { slide_to_target_at(c, 104, 7, 0x088F631Cu); }
SFA_FUNC(088F66B4, slide_to_108_step_6) { slide_to_target_at(c, 108, 6, 0x088F6708u); }

/* (fighter): +7 one up, landed (y +22 its floor +132, +235 and +73 cleared), 0x0887C614, then
 * 0x088616EC (fighter, 0x1D when +11 is 1, else 0x1E) (0x20 frame). */
SFA_FUNC(088F8D84, up_land_c614_16ec_by_11) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    *B(c->r[16] + 235) = 0;
    *B(c->r[16] + 73) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x088F8DB8u; f_0887C614(c);
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = 0x1D;
    c->r[6] = 1;
    if (c->r[5] != 1) ARG(0) = 0x1E;
    c->r[5] = ARG(0) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x088F8DD8u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): +7 = 1, +543 = 2, pushed (+96 0x80000, +104 -0x8000), 0x0887D144, 0x0886D468, 0x088370D8,
 * then 0x088616EC (fighter, 0x26 + +194) (0x20 frame). */
SFA_FUNC(088F9190, push_80000_543_four_calls_26) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    c->r[5] = 2;
    *B(c->r[16] + 7) = 1;
    *B(c->r[16] + 543) = 2;
    ARG(0) = 0x80000;
    c->r[5] = 0xFFFF8000u;
    *W(c->r[16] + 96) = 0x80000;
    *W(c->r[16] + 104) = 0xFFFF8000u;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x088F91C8u; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[31] = 0x088F91D0u; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x088F91D8u; f_088370D8(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x26) & 0xFFFF;
    c->r[31] = 0x088F91ECu; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): +543 = 2; when its +77 is set, +7 = 2, +237 = 1 when +81 is set (else -1) and 0x0887FD2C
 * (fighter, -18, 0x30); then 0x08861848 (0x20 frame). */
SFA_FUNC(088F91FC, set_543_if_77_fd2c_30) {
    c->r[29] -= 0x20;
    c->r[5] = 2;
    c->r[6] = (uint32_t)S8(ARG(0) + 77);
    *B(ARG(0) + 543) = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[6] != 0) {
        ARG(0) = 2;
        *B(c->r[16] + 7) = 2;
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = c->r[5] != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0xFFFFFFEEu;
        c->r[6] = 0x30; c->r[31] = 0x088F9248u; f_0887FD2C(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x088F9250u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): step 3, pushed (+96 0x30000 / +104 -0x1800 facing right, the other way facing left, and
 * all turned round when bit 1 of +290 is clear), then 0x08861674 (fighter, 0x20) (0x20 frame). */
SFA_FUNC(088FCD78, step_3_push_by_11_290) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 11);
    c->r[5] = 3;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 7) = 3;
    if (c->r[6] != 0) { c->r[5] = 0xFFFFE800u; c->r[6] = 0x30000; }
    else { c->r[5] = 0x1800; c->r[6] = 0xFFFD0000u; }
    c->r[7] = *H(ARG(0) + 290) & 2;
    if (c->r[7] == 0) { c->r[6] = 0 - c->r[6]; c->r[5] = 0 - c->r[5]; }
    *W(ARG(0) + 96) = c->r[6];
    *W(ARG(0) + 104) = c->r[5];
    c->r[5] = 0x20; c->r[31] = 0x088FCDCCu; f_08861674(c);
    frame_out(c);
}
