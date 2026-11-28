/* Still more character and object steps no scenario reaches, each written by hand from its translation,
 * the registers each leaves set kept as the PSP code leaves them. Checked with the snapshot test
 * (snaptest.c) where it can run them.
 */
#include "step.h"
#include "../guest_mem.h"

void f_08861848(Cpu *c); void f_0886163C(Cpu *c); void f_088616EC(Cpu *c); void f_08861674(Cpu *c);
void f_0886469C(Cpu *c); void f_0886DB2C(Cpu *c); void f_0886A530(Cpu *c); void f_08862004(Cpu *c);
void f_0886B144(Cpu *c); void f_0886DDCC(Cpu *c); void f_0886DEC8(Cpu *c); void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c); void f_08821424(Cpu *c); void f_0887C614(Cpu *c); void f_08864740(Cpu *c);
void f_088D3EC0(Cpu *c); void f_0886CA2C(Cpu *c); void f_08837098(Cpu *c); void f_0887DD30(Cpu *c); void f_0880AEA8(Cpu *c); void f_0882196C(Cpu *c); void f_088D3C88(Cpu *c);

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


void f_0887A10C(Cpu *c); void f_08879C8C(Cpu *c); void f_0887B6B8(Cpu *c); void f_0887B7CC(Cpu *c);
void f_0887B1A8(Cpu *c); void f_08822EAC(Cpu *c); void f_0880A6CC(Cpu *c); void f_089E40B4(Cpu *c);
void f_08891FA0(Cpu *c); void f_0889DB2C(Cpu *c);

/* (fighter, x): 0x08879C8C (fighter, x) when its byte +o is (or is not) k, else 0x0887A10C (0x20 frame). */
static void a10c_or_c8c_by(Cpu *c, int o, uint32_t k, int c8c_if_other, uint32_t b_a10c, uint32_t b_c8c) {
    c->r[29] -= 0x20;
    c->r[6] = ARG(1);
    c->r[7] = (uint32_t)S8(ARG(0) + o);
    c->r[5] = ARG(0);
    c->r[8] = k;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[6];
    int c8c = (c->r[7] != c->r[8]) == c8c_if_other;
    c->r[6] = ARG(0);
    ARG(0) = c->r[5];
    c->r[5] = c->r[6];
    if (c8c) { c->r[31] = b_c8c; f_08879C8C(c); }
    else { c->r[31] = b_a10c; f_0887A10C(c); }
    frame_out(c);
}
SFA_FUNC(08879910, c8c_unless_386_minus1) { a10c_or_c8c_by(c, 386, 0xFFFFFFFFu, 1, 0x08879940u, 0x0887995Cu); }
SFA_FUNC(08879968, c8c_if_386_minus1) { a10c_or_c8c_by(c, 386, 0xFFFFFFFFu, 0, 0x08879998u, 0x088799B4u); }
SFA_FUNC(088799C0, c8c_unless_386_one) { a10c_or_c8c_by(c, 386, 1, 1, 0x088799F0u, 0x08879A0Cu); }
SFA_FUNC(08879A70, c8c_unless_123_one) { a10c_or_c8c_by(c, 123, 1, 1, 0x08879AA0u, 0x08879ABCu); }

/* (fighter, list): 0x08879C8C (fighter, list + 2) unless its move (+338) is the list's first half-word,
 * else 0x0887A10C (0x20 frame). */
SFA_FUNC(088797BC, c8c_unless_move_listed) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(1));
    c->r[7] = ARG(1) + 2;
    c->r[8] = (uint32_t)S8(ARG(0) + 338);
    c->r[5] = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[7];
    int c8c = c->r[8] != c->r[6];
    c->r[6] = ARG(0);
    ARG(0) = c->r[5];
    c->r[5] = c->r[6];
    if (c8c) { c->r[31] = 0x08879808u; f_08879C8C(c); }
    else { c->r[31] = 0x088797ECu; f_0887A10C(c); }
    frame_out(c);
}

/* (obj): 0x0887B7CC when 0x0887B6B8 says so; else 0x0887B1A8 when its +6 is clear or its +696 is (0x20 frame). */
SFA_FUNC(0887A538, b6b8_b7cc_or_b1a8_by_6) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0887A54Cu; f_0887B6B8(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0887A55Cu; f_0887B7CC(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 6);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0887A574u; f_0887B1A8(c); frame_s0_out(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 696);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0887A58Cu; f_0887B1A8(c); }
    frame_s0_out(c);
}

/* (fighter): a new object 0x08822EAC (9, 0) owned by it (+88), its +73 and +10 cleared, +14 from the
 * fighter and +82 its move (+338) (0x20 frame). */
SFA_FUNC(088806B4, spawn_9_for_move) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 9;
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0;
    c->r[31] = 0x088806D0u; f_08822EAC(c);
    *B(c->r[2] + 73) = 0;
    ARG(0) = *B(c->r[16] + 14);
    *B(c->r[2] + 14) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 338);
    *W(c->r[2] + 88) = c->r[16];
    *H(c->r[2] + 82) = (uint16_t)ARG(0);
    *B(c->r[2] + 10) = 0;
    frame_s0_out(c);
}

/* (obj): 0x0880A6CC (its +116-th five-byte name at 0x08A251B5, 1, 0x148, 0x58, 10), then 0x088215C4 (0x30 frame). */
SFA_FUNC(08883D88, name_51b5_then_15c4) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 116);
    c->r[6] = ARG(0) << 2;
    ARG(0) += c->r[6];
    c->r[6] = 0x08A251B5u;
    ARG(0) += c->r[6];
    c->r[5] = 1; c->r[6] = 0x148; c->r[7] = 0x58;
    *W(c->r[29] + 36) = c->r[31];
    c->r[8] = 0xA;
    c->r[31] = 0x08883DC4u; f_0880A6CC(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08883DCCu; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* The end of a routine with the record in s0 (0x20 frame): for a1 below 2 and its +93 clear, step 7 at
 * +0, +8 = a1 + 1, the byte at 0x08E759CD cleared and 0x089E40B4 (the half-word at 0x08A058F8). */
SFA_FUNC(0888B97C, tail_step_7_40b4) {
    ARG(0) = (int32_t)ARG(1) < 2;
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 93);
        int set = ARG(0) != 0;
        ARG(0) = 7;
        if (!set) {
            c->r[5] = ARG(1) + 1;
            *H(c->r[16]) = 7;
            *H(c->r[16] + 8) = (uint16_t)c->r[5];
            ARG(0) = 0x08E75910u;
            c->r[5] = 0x08A058A0u;
            *B(0x08E759CDu) = 0;
            ARG(0) = (uint32_t)S16(0x08A058F8u);
            c->r[31] = 0x0888B9F8u; f_089E40B4(c);
        }
    }
    frame_s0_out(c);
}

/* The end of a routine (s0..s3 kept, 0x30 frame): 0x08891FA0 (s2) for a0 1; then when both s3's and
 * s2's +341 are s1, s0's +8 one up. */
SFA_FUNC(088929B0, tail_both_341_up) {
    c->r[5] = 1;
    if (ARG(0) == c->r[5]) { ARG(0) = c->r[18]; c->r[31] = 0x088929C4u; f_08891FA0(c); }
    ARG(0) = (uint32_t)S8(c->r[19] + 341);
    if (ARG(0) == c->r[17]) {
        ARG(0) = (uint32_t)S8(c->r[18] + 341);
        if (ARG(0) == c->r[17]) {
            ARG(0) = *H(c->r[16] + 8) + 1u;
            *H(c->r[16] + 8) = (uint16_t)ARG(0);
        }
    }
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (obj): 0x0889DB2C when the game's +40 (0x08E75938) is set, else the routine for its step (+4) from
 * the table at 0x08A2AC04 (0x20 frame). */
SFA_FUNC(0889D448, db2c_or_steps_ac04) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(0x08E75938u);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = 0x0889D46Cu; f_0889DB2C(c); frame_out(c); return; }
    c->r[6] = 0x08A2AC04u;
    c->r[5] = *W(((uint32_t)*B(ARG(0) + 4) << 2) + c->r[6]);
    c->r[31] = 0x0889D494u; rt_call_indirect(c, c->r[5]);
    frame_out(c);
}

/* (obj, n): for n below 2, its +84 from the bytes at 0x08A3B481 (kind +3 is 1) or 0x08A3B482 (then x
 * +18 = 0x138 too). */
SFA_FUNC(088C0548, obj_84_by_kind) {
    c->r[5] = (int32_t)ARG(1) < 2;
    if (c->r[5] == 0) return;
    c->r[6] = *B(ARG(0) + 3);
    c->r[7] = 1;
    c->r[5] = 0x08A3B47Eu;
    if (c->r[6] == c->r[7]) {
        c->r[5] = *B(0x08A3B47Eu + 3) & 0xFF;
        *H(ARG(0) + 84) = (uint16_t)c->r[5];
        return;
    }
    c->r[5] = *B(0x08A3B47Eu + 4) & 0xFF;
    c->r[6] = 0x138;
    *H(ARG(0) + 84) = (uint16_t)c->r[5];
    *H(ARG(0) + 18) = 0x138;
}

void f_0886AE04(Cpu *c); void f_089049E4(Cpu *c); void f_08864888(Cpu *c); void f_0890CC44(Cpu *c);
void f_0890CC04(Cpu *c);

/* (obj, n): as 0x088C0548, with the bytes at 0x08A3B865 / 0x08A3B866. */
SFA_FUNC(088C195C, obj_84_by_kind_b) {
    c->r[5] = (int32_t)ARG(1) < 2;
    if (c->r[5] == 0) return;
    c->r[6] = *B(ARG(0) + 3);
    c->r[7] = 1;
    c->r[5] = 0x08A3B862u;
    if (c->r[6] == c->r[7]) {
        c->r[5] = *B(0x08A3B862u + 3) & 0xFF;
        *H(ARG(0) + 84) = (uint16_t)c->r[5];
        return;
    }
    c->r[5] = *B(0x08A3B862u + 4) & 0xFF;
    c->r[6] = 0x138;
    *H(ARG(0) + 84) = (uint16_t)c->r[5];
    *H(ARG(0) + 18) = 0x138;
}

/* (obj): the routine for its step (+4) from the table, then its +1 cleared when the byte at 0x09525881
 * is set (0x20 frame). Two copies. */
static void steps_then_clear_1_by_5881(Cpu *c, uint32_t table, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = table;
    ARG(0) = ((uint32_t)*B(c->r[16] + 4) << 2) + table;
    c->r[5] = *W(ARG(0));
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16];
    c->r[31] = back; rt_call_indirect(c, c->r[5]);
    ARG(0) = (uint32_t)S8(0x09525881u);
    if (ARG(0) != 0) *B(c->r[16] + 1) = 0;
    frame_s0_out(c);
}
SFA_FUNC(088CE61C, steps_c9bc_clear_1) { steps_then_clear_1_by_5881(c, 0x08A3C9BCu, 0x088CE64Cu); }
SFA_FUNC(088CEB10, steps_ca14_clear_1) { steps_then_clear_1_by_5881(c, 0x08A3CA14u, 0x088CEB40u); }

/* (key): the record in the list at 0x09523908 (linked by +0) whose +228 is the key; the head
 * 0x09523820 when it is that; the list's last record when none is, 0 for an empty list. */
SFA_FUNC(088DD1D4, find_by_228) {
    c->r[2] = 0x09523820u;
    c->r[5] = *W(0x09523820u + 228);
    if (c->r[5] == ARG(0)) return;
    c->r[2] = *W(0x09523820u + 232);
    if (c->r[2] == 0) return;
    c->r[5] = *W(c->r[2] + 228);
    for (;;) {
        if (c->r[5] == ARG(0)) return;
        c->r[5] = *W(c->r[2]);
        if (c->r[5] == 0) return;
        c->r[2] = c->r[5];
        c->r[5] = *W(c->r[2] + 228);
    }
}

/* (fighter): step 2 with +82 = 12 when 0x0886AE04 (fighter, 0x6C) says so; else step 1 and 0x088616EC
 * (fighter, 0x2C) (0x20 frame). */
SFA_FUNC(088F569C, ae04_6c_step_2_or_1) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0x6C;
    c->r[31] = 0x088F56B4u; f_0886AE04(c);
    int no = c->r[2] == 0;
    ARG(0) = 1;
    if (!no) {
        ARG(0) = 2; c->r[5] = 0xC;
        *B(c->r[16] + 7) = 2;
        *H(c->r[16] + 82) = 0xC;
    } else {
        *B(c->r[16] + 7) = 1;
        ARG(0) = c->r[16]; c->r[5] = 0x2C; c->r[31] = 0x088F56E0u; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* (fighter): x (+16) moved by +96; when its +77 is set, step 6 and 0x0886B144 (fighter, k); then
 * 0x08861848 (0x20 frame). Two copies. */
static void move_x_if_77_step_6(Cpu *c, uint32_t k, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = (uint32_t)S8(ARG(0) + 77);
    c->r[5] += c->r[6];
    *W(ARG(0) + 16) = c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[7] != 0) {
        ARG(0) = 6;
        *B(c->r[16] + 7) = 6;
        ARG(0) = c->r[16]; c->r[5] = k; c->r[31] = b1; f_0886B144(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b2; f_08861848(c);
    frame_s0_out(c);
}
SFA_FUNC(088F581C, move_x_if_77_step_6_6c) { move_x_if_77_step_6(c, 0x6C, 0x088F5858u, 0x088F5860u); }
SFA_FUNC(088FBA94, move_x_if_77_step_6_5c) { move_x_if_77_step_6(c, 0x5C, 0x088FBAD0u, 0x088FBAD8u); }

/* (fighter): 1 when its +386 is not below zero; else whether its steps are 1, 1, 2, 0. */
static void steps_1_1_2_0_leaf(Cpu *c) {
    c->r[6] = (uint32_t)S8(ARG(0) + 386);
    c->r[5] = 1;
    if ((int32_t)c->r[6] >= 0) { c->r[2] = 1; return; }
    c->r[6] = *B(ARG(0) + 4);
    c->r[2] = 0;
    if (c->r[6] != c->r[5]) return;
    c->r[6] = *B(ARG(0) + 5);
    if (c->r[6] != c->r[5]) return;
    c->r[5] = *B(ARG(0) + 6);
    c->r[6] = 2;
    if (c->r[5] != c->r[6]) return;
    ARG(0) = *B(ARG(0) + 7);
    if (ARG(0) != 0) return;
    c->r[2] = 1;
}
SFA_FUNC(08902424, fighter_steps_1_1_2_0) { steps_1_1_2_0_leaf(c); }

/* (fighter): 0x08864888 when 0x089049E4 answers below zero and it is on or below its floor (+132 not
 * below y +22); else 0x08861848 (0x20 frame). */
SFA_FUNC(0890490C, f49e4_then_4888) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08904920u; f_089049E4(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08904944u; f_08864888(c); frame_s0_out(c); return; }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0890495Cu; f_08861848(c);
    frame_s0_out(c);
}

/* (a, b): b's steps set to 1, 0, 7, 0 with +236 = 11, +645 = 1, +127 = 12; +502 and +235 of both
 * cleared, a's +127 = 16. */
static void throw_steps_b_leaf(Cpu *c) {
    c->r[6] = 1;
    *B(ARG(1) + 4) = 1;
    c->r[6] = 7;
    *B(ARG(1) + 5) = 0;
    *B(ARG(1) + 6) = 7;
    c->r[6] = 0xB;
    *B(ARG(1) + 7) = 0;
    c->r[7] = 1;
    *B(ARG(1) + 236) = 0xB;
    *B(ARG(1) + 645) = 1;
    *B(ARG(1) + 502) = 0;
    *B(ARG(1) + 235) = 0;
    *B(ARG(0) + 502) = 0;
    c->r[6] = 0x10;
    *B(ARG(0) + 235) = 0;
    *B(ARG(0) + 127) = 0x10;
    ARG(0) = 0xC;
    *B(ARG(1) + 127) = 0xC;
}
SFA_FUNC(08909F1C, throw_steps_b) { throw_steps_b_leaf(c); }

/* (fighter): its count at +0x336 (a byte) one down; when below zero +7 one up (nothing called), else
 * 0x08861848 (0x20 frame). */
static void count_336_or_61848_at(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x334;
    c->r[6] = (uint32_t)S8(c->r[5] + 2) - 1;
    c->r[7] = c->r[6] << 24;
    *B(c->r[5] + 2) = (uint8_t)c->r[6];
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 24);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = back; f_08861848(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    frame_out(c);
}
SFA_FUNC(0890B37C, count_336_or_61848) { count_336_or_61848_at(c, 0x0890B3C4u); }

/* (fighter): 0x0890CC44; on reaching its floor (+132 not below y +22), +73 cleared, y set there,
 * 0x0887C614 and 0x0886469C; else 0x0890CC04 (0x20 frame). */
SFA_FUNC(0890B6CC, cc44_land_or_cc04) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0890B6E0u; f_0890CC44(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x0890B710u; f_0887C614(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0890B718u; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x0890B6FCu; f_0890CC04(c);
    }
    frame_s0_out(c);
}

void f_0887D144(Cpu *c); void f_0887FD2C(Cpu *c); void f_089376A8(Cpu *c); void f_089363D0(Cpu *c);
void f_08936178(Cpu *c); void f_08869E20(Cpu *c); void f_0886C2B4(Cpu *c);

/* (fighter): +7 one up, +0x335 and +0x336 cleared, 0x0887D144, 0x0886D468, 0x088370D8, then
 * 0x088616EC (fighter, 0x24) (0x20 frame). */
SFA_FUNC(089118CC, up_clear_335_four_calls) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = c->r[16] + 0x334;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[5] + 1) = 0;
    *B(c->r[5] + 2) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089118FCu; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08911904u; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0891190Cu; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[5] = 0x24; c->r[31] = 0x08911918u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): x (+16) moved by +96, +96 sped by +104; when that stops it, +7 one up, +16 to a whole
 * pixel, +74 = 1 and 0x08861848 (0x20 frame). */
SFA_FUNC(089204F8, slide_until_still) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = *W(ARG(0) + 104);
    *W(ARG(0) + 16) = c->r[5] + c->r[6];
    c->r[5] = c->r[6] + c->r[7];
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 96) = c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        c->r[6] = 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        *H(ARG(0) + 16) = 0;
        *B(ARG(0) + 74) = 1;
        c->r[31] = 0x0892053Cu; f_08861848(c);
    }
    frame_out(c);
}

/* (fighter): with +430 set, whether +366 (unsigned) is at least 144; else 0 when +386 is 1, otherwise
 * whether +366 is at least 48. */
SFA_FUNC(08921028, fighter_366_by_430_b) {
    c->r[5] = (uint32_t)S8(ARG(0) + 430);
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S16(ARG(0) + 366) & 0xFFFF;
        ARG(0) = (int32_t)ARG(0) < 144;
        c->r[2] = ARG(0) != 0 ? 0 : 1;
        return;
    }
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    c->r[2] = 1;
    if (c->r[5] == c->r[2]) { c->r[2] = 0; return; }
    ARG(0) = (uint32_t)S16(ARG(0) + 366) & 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < 48;
    if (ARG(0) != 0) c->r[2] = 0;
}

/* (fighter): when bit 7 of its +75 is set, its owner's (+92) +543 = 5 and 0x08864740; else 0x0886DB2C
 * then 0x08861848 (0x20 frame). */
SFA_FUNC(08926B84, owner_543_4740_by_75_high) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 75);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] &= 0x80;
    ARG(0) = *W(c->r[16] + 92);
    if (c->r[5] != 0) {
        c->r[5] = 5;
        *B(ARG(0) + 543) = 5;
        ARG(0) = c->r[16]; c->r[31] = 0x08926BB4u; f_08864740(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x08926BC4u; f_0886DB2C(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08926BCCu; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): when its +77 is set, +7 one up, +237 = -1 and 0x0887FD2C (fighter, -15, 0x62); then
 * 0x08861848 (0x20 frame). */
SFA_FUNC(08928084, if_77_up_fd2c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 0xFFFFFFFFu;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 237) = 0xFF;
        ARG(0) = c->r[16]; c->r[5] = 0xFFFFFFF1u; c->r[6] = 0x62;
        c->r[31] = 0x089280C0u; f_0887FD2C(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089280C8u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): step 1 and 0x088616EC (fighter, 0x22); or step 2 and 0x26 when 0x0886AE04 (fighter, 0x58)
 * says so (0x20 frame). */
SFA_FUNC(0892E704, ae04_58_by_step) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 7) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0x58;
    c->r[31] = 0x0892E728u; f_0886AE04(c);
    int no = c->r[2] == 0;
    ARG(0) = 0x22;
    if (!no) { ARG(0) = 2; *B(c->r[16] + 7) = 2; ARG(0) = 0x26; }
    c->r[5] = ARG(0);
    ARG(0) = c->r[16];
    c->r[31] = 0x0892E74Cu; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): when the round's +36 and +28 are both clear, +7 one up and 0x0886163C (fighter, k);
 * else 0x08861848 (0x20 frame). */
static void up_k_if_round_quiet(Cpu *c, uint32_t k, uint32_t b_up, uint32_t b_else) {
    c->r[29] -= 0x20;
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(0x092E1228u + 36);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == 0) {
        c->r[5] = (uint32_t)S8(0x092E1228u + 28);
        if (c->r[5] == 0) {
            c->r[6] = *B(ARG(0) + 7) + 1u;
            c->r[5] = k;
            *B(ARG(0) + 7) = (uint8_t)c->r[6];
            c->r[31] = b_up; f_0886163C(c);
            frame_out(c);
            return;
        }
    }
    c->r[31] = b_else; f_08861848(c);
    frame_out(c);
}
SFA_FUNC(08932DB8, up_34_if_round_quiet) { up_k_if_round_quiet(c, 0x34, 0x08932E04u, 0x08932DE8u); }

/* (fighter): when +75 is below zero, +6 one up, 0x0886163C (fighter, 0x32) and +7 cleared; else
 * 0x08861848 (0x20 frame). */
SFA_FUNC(08933BA4, up_6_32_by_75) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08933BC4u; f_08861848(c);
    } else {
        c->r[5] = *B(c->r[16] + 6) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 6) = (uint8_t)c->r[5];
        c->r[5] = 0x32;
        c->r[31] = 0x08933BE4u; f_0886163C(c);
        *B(c->r[16] + 7) = 0;
    }
    frame_s0_out(c);
}

/* (fighter): 0x089376A8 and 0x089363D0 (fighter, 5); then 0x08936178 while its y (+22) is below its
 * floor (+132), else 0x08861848 (0x20 frame). */
SFA_FUNC(08936328, two_then_6178_by_floor) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0893633Cu; f_089376A8(c);
    ARG(0) = c->r[16]; c->r[5] = 5; c->r[31] = 0x08936348u; f_089363D0(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08936364u; f_08936178(c); }
    else { ARG(0) = c->r[16]; c->r[31] = 0x08936374u; f_08861848(c); }
    frame_s0_out(c);
}

/* (fighter): x speed and acceleration (+96, +104) for its kind (+194) from the pairs at 0x08A708EC,
 * turned the other way when not facing (+11). */
SFA_FUNC(08937DA4, fighter_speed_by_kind) {
    c->r[6] = 0x08A708ECu;
    c->r[5] = ((uint32_t)S8(ARG(0) + 194) << 3) + c->r[6];
    c->r[6] = *W(c->r[5]);
    c->r[7] = *B(ARG(0) + 11);
    *W(ARG(0) + 96) = c->r[6];
    c->r[5] = *W(c->r[5] + 4);
    *W(ARG(0) + 104) = c->r[5];
    if (c->r[7] != 0) return;
    c->r[5] = *W(ARG(0) + 96);
    c->r[6] = *W(ARG(0) + 104);
    *W(ARG(0) + 96) = 0 - c->r[5];
    c->r[5] = 0 - c->r[6];
    *W(ARG(0) + 104) = c->r[5];
}

/* (fighter): 1 when it is the player's (+373 clear) and both 0x08869E20 and 0x0886C2B4 say so; else 0 (0x20 frame). */
SFA_FUNC(08939984, player_and_two_checks) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[2] = 0;
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089399A4u; f_08869E20(c);
        if (c->r[2] != 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x089399B4u; f_0886C2B4(c);
            if (c->r[2] != 0) { c->r[2] = 1; frame_s0_out(c); return; }
        }
    }
    c->r[2] = 0;
    frame_s0_out(c);
}

/* (fighter): its +0x3BE / +0x3BF from the half-word for 0x08821368's low four bits in the table at
 * 0x08A70AC0 (high and low byte) (0x10 frame, s0 at +0, the return address at +4). */
SFA_FUNC(08939D28, fighter_3be_random) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08939D3Cu; f_08821368(c);
    ARG(0) = c->r[2] & 0xF;
    c->r[5] = 0x08A70AC0u;
    ARG(0) = *H(ARG(0) + ARG(0) + c->r[5]);
    c->r[5] = c->r[16] + 0x3A0;
    c->r[6] = (uint32_t)((int32_t)ARG(0) >> 8);
    ARG(0) &= 0xFF;
    *B(c->r[5] + 30) = (uint8_t)c->r[6];
    *B(c->r[5] + 31) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29]);
    c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

/* (fighter): by its +236: 1 -> whether +254 is set; below 10 -> 1; 10 with +386 set -> 0; otherwise
 * whether +366 is at least 48. */
SFA_FUNC(089439F4, fighter_check_by_236) {
    c->r[5] = (uint32_t)S8(ARG(0) + 236);
    c->r[2] = 1;
    c->r[6] = (int32_t)c->r[5] < 10;
    if (c->r[5] == c->r[2]) {
        c->r[2] = (uint32_t)S8(ARG(0) + 254);
        c->r[2] = 0 < c->r[2];
        return;
    }
    int below = c->r[6] != 0;
    c->r[6] = 0xA;
    if (below) return;
    if (c->r[5] == c->r[6]) {
        c->r[5] = (uint32_t)S8(ARG(0) + 386);
        if (c->r[5] != 0) { c->r[2] = 0; return; }
    }
    ARG(0) = (uint32_t)S16(ARG(0) + 366);
    c->r[2] = ((int32_t)ARG(0) < 48) ^ 1;
}

/* (fighter): when 0x08862004 says so, step 8 on its floor (y +20 from +132) and 0x088616EC (fighter, 0x1B);
 * else 0x08861848 (0x20 frame). */
SFA_FUNC(08945BEC, land_step_8_if_62004) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08945C00u; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = 8;
        *B(c->r[16] + 7) = 8;
        ARG(0) <<= 16;
        *W(c->r[16] + 20) = ARG(0);
        ARG(0) = c->r[16]; c->r[5] = 0x1B; c->r[31] = 0x08945C34u; f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x08945C10u; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): +7 one up, +262 = 1, 0x0886CA2C (fighter, 5 + +194), 0x08837098, then 0x088616EC (fighter, 0x33) (0x20 frame). */
SFA_FUNC(0894A5A8, up_ca2c_by_kind_33) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[5] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 262) = 1;
    c->r[5] = ARG(0) + 5;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0894A5DCu; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0894A5E4u; f_08837098(c);
    ARG(0) = c->r[16]; c->r[5] = 0x33; c->r[31] = 0x0894A5F0u; f_088616EC(c);
    frame_s0_out(c);
}

SFA_FUNC(0894FEEC, fighter_steps_1_1_2_0_b) { steps_1_1_2_0_leaf(c); }

/* (fighter): +262 = 1, step 1, 0x0886CA2C (fighter, 3 + +194), 0x08837098, then 0x088616EC (fighter,
 * 0x10 + +194) (0x20 frame). */
SFA_FUNC(08951008, step_1_ca2c_by_kind_10) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 7) = 1;
    c->r[5] += 3;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08951034u; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0895103Cu; f_08837098(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x10) & 0xFFFF;
    c->r[31] = 0x08951050u; f_088616EC(c);
    frame_s0_out(c);
}

SFA_FUNC(08953B58, throw_steps_b_2) { throw_steps_b_leaf(c); }
SFA_FUNC(08954FB8, count_336_or_61848_b) { count_336_or_61848_at(c, 0x08955000u); }

/* (fighter): when its +77 is set, step 2 and 0x0886B144 (fighter, 0x40 when +193 is set, else 0x3F);
 * then 0x08861848 (0x20 frame). */
SFA_FUNC(08956478, if_77_step_2_3f_40) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = 2;
        *B(c->r[16] + 7) = 2;
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
        ARG(0) = c->r[5] != 0 ? 0x40 : 0x3F;
        c->r[5] = ARG(0);
        ARG(0) = c->r[16];
        c->r[31] = 0x089564B4u; f_0886B144(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089564BCu; f_08861848(c);
    frame_s0_out(c);
}

/* (obj): its count at +0x52 (a byte) one down; when below zero, +7 one up, +0x53 = -1 and x speed
 * (+96) 0xA0000, +104 cleared. */
static void count_52_then_dash_leaf(Cpu *c) {
    c->r[5] = ARG(0) + 0x52;
    c->r[6] = (uint32_t)S8(c->r[5]) - 1;
    c->r[7] = c->r[6] << 24;
    *B(c->r[5]) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)((int32_t)c->r[7] >> 24);
    if ((int32_t)c->r[6] >= 0) return;
    c->r[6] = *B(ARG(0) + 7) + 1u;
    c->r[7] = 0xFFFFFFFFu;
    *B(ARG(0) + 7) = (uint8_t)c->r[6];
    c->r[5] += 1;
    *B(c->r[5]) = 0xFF;
    c->r[5] = 0xA0000;
    *W(ARG(0) + 96) = 0xA0000;
    *W(ARG(0) + 104) = 0;
}
SFA_FUNC(08957DA4, count_52_then_dash) { count_52_then_dash_leaf(c); }

/* (obj): when +75 is below zero, +5 one up and +0x53 = 0x20; then 0x088219B0 and 0x088215C4 (0x20 frame). */
static void up_53_20_by_75_at(Cpu *c, uint32_t b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = *B(c->r[16] + 5) + 1u;
        c->r[5] = c->r[16] + 0x52;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = 0x20;
        c->r[5] += 1;
        *B(c->r[5]) = 0x20;
    }
    ARG(0) = c->r[16]; c->r[31] = b; f_088219B0(c);
    ARG(0) = c->r[16]; c->r[31] = b + 8; f_088215C4(c);
    frame_s0_out(c);
}
SFA_FUNC(0895B088, up_53_20_by_75) { up_53_20_by_75_at(c, 0x0895B0C4u); }

/* (fighter): 0x08861848; then 0x0886DEC8 when its +77 is below zero, else +196 one up, 0x0886CA2C
 * (fighter, 7) and 0x0886DDCC (0x20 frame). */
SFA_FUNC(0895DE90, f61848_then_by_77_sign) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0895DEA4u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0895DEB8u; f_0886DEC8(c);
    } else {
        c->r[5] = (uint32_t)S8(c->r[16] + 196);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 196) = (uint8_t)c->r[5];
        c->r[5] = 7;
        c->r[31] = 0x0895DED4u; f_0886CA2C(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0895DEDCu; f_0886DDCC(c);
    }
    frame_s0_out(c);
}

/* (fighter): when +75 is below zero, its count at +0x52 (a byte) one down and 0x0886469C once it is
 * below zero; otherwise 0x08861848 (0x20 frame). */
SFA_FUNC(0895F86C, count_52_by_75_then_469c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int ahead = (int32_t)c->r[5] >= 0;
    c->r[5] = ARG(0) + 0x52;
    if (!ahead) {
        c->r[6] = (uint32_t)S8(c->r[5]) - 1;
        c->r[7] = c->r[6] << 24;
        *B(c->r[5]) = (uint8_t)c->r[6];
        c->r[5] = (uint32_t)((int32_t)c->r[7] >> 24);
        if ((int32_t)c->r[5] < 0) { c->r[31] = 0x0895F8B8u; f_0886469C(c); frame_out(c); return; }
    }
    c->r[31] = 0x0895F8A4u; f_08861848(c);
    frame_out(c);
}

void f_08961448(Cpu *c); void f_0896A34C(Cpu *c); void f_0896F62C(Cpu *c); void f_08978890(Cpu *c);

/* (fighter): +7 one up and 0x088616EC (fighter, 0x4E) when 0x08961448 answers below zero, else
 * 0x08861848; then 0x0886DDCC (0x20 frame). */
SFA_FUNC(0895F934, f1448_up_4e_then_ddcc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0895F948u; f_08961448(c);
    if ((int32_t)c->r[2] < 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x4E;
        c->r[31] = 0x0895F968u; f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x0895F978u; f_08861848(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0895F980u; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (fighter): step 11, thrown back (speeds -0xC000, 0x80000, 0, -0x6000), +591 cleared, then
 * 0x088616EC (fighter, 9 + +194) (0x20 frame). */
SFA_FUNC(0895FBA8, step_11_thrown) {
    c->r[29] -= 0x20;
    c->r[5] = 0xB;
    *B(ARG(0) + 7) = 0xB;
    c->r[5] = 0xFFFF4000u;
    *W(ARG(0) + 96) = 0xFFFF4000u;
    *W(ARG(0) + 104) = 0;
    *W(ARG(0) + 100) = 0x80000;
    c->r[5] = (uint32_t)S8(ARG(0) + 194);
    c->r[6] = 0xFFFFA000u;
    *W(ARG(0) + 108) = 0xFFFFA000u;
    c->r[5] += 9;
    *B(ARG(0) + 591) = 0;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 0xFFFF;
    c->r[31] = 0x0895FBECu; f_088616EC(c);
    frame_out(c);
}

/* (fighter): 0x08861848; then 0x0886DEC8 when its +77 is below zero, or when above zero +77 cleared
 * and +7 one up (0x20 frame). */
SFA_FUNC(089607A4, f61848_by_77_sign) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089607B8u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089607CCu; f_0886DEC8(c);
    } else if ((int32_t)ARG(0) > 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    }
    frame_s0_out(c);
}

/* (fighter): 0x0896A34C; on reaching its floor (+132 not below y +22), +73 cleared, y set there, +20
 * cleared and 0x0886469C; else 0x08861848 (0x20 frame). */
SFA_FUNC(08969CFC, a34c_land_or_61848) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08969D10u; f_0896A34C(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x08969D44u; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x08969D2Cu; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): when its +77 is set, +7 one up and 0x0886B144 (fighter, 0x4C); else 0x08861848 and
 * 0x0886DDCC (0x20 frame). */
SFA_FUNC(08969FC4, if_77_up_4c_or_two) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x4C;
        c->r[31] = 0x08969FF4u; f_0886B144(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x0896A004u; f_08861848(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0896A00Cu; f_0886DDCC(c);
    }
    frame_s0_out(c);
}

/* (fighter): when 0x08862004 says so, +73 cleared, y (+22) its floor (+132), +20 cleared, 0x0887C614
 * and 0x0886469C; else 0x08861848 (0x20 frame). */
SFA_FUNC(0896A284, land_two_if_62004) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0896A298u; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x0896A2B8u; f_0887C614(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0896A2C0u; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x0896A2D0u; f_08861848(c);
    }
    frame_s0_out(c);
}

SFA_FUNC(0896AC4C, up_26_if_round_quiet) { up_k_if_round_quiet(c, 0x26, 0x0896AC88u, 0x0896AC9Cu); }

/* (fighter): 0x0896F62C; while its +100 is below zero, +7 one up and 0x088616EC (fighter, 3); else
 * 0x08861848 (0x20 frame). */
SFA_FUNC(0896CD10, f62c_up_3_when_falling) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0896CD24u; f_0896F62C(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 3;
        c->r[31] = 0x0896CD48u; f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x0896CD58u; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): when its +77 is set, it is cleared and the count at +82 one down; 0x0886469C when that
 * goes below zero, else 0x08861848 (0x20 frame). */
SFA_FUNC(0896ECF0, if_77_count_82_469c) {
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
        if ((int32_t)c->r[5] < 0) { c->r[31] = 0x0896ED2Cu; f_0886469C(c); frame_out(c); return; }
    }
    c->r[31] = 0x0896ED40u; f_08861848(c);
    frame_out(c);
}

/* (fighter): when 0x08862004 says so, step 4 on its floor (y +22 from +132, +20 cleared) and
 * 0x088616EC (fighter, 6); else 0x08861848 (0x20 frame). */
SFA_FUNC(08975510, land_step_4_6_if_62004) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08975524u; f_08862004(c);
    int yes = c->r[2] != 0;
    ARG(0) = 4;
    if (yes) {
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 7) = 4;
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        *H(c->r[16] + 20) = 0;
        ARG(0) = c->r[16]; c->r[5] = 6; c->r[31] = 0x08975558u; f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x08975534u; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): when its +77 is set, +7 one up, 0x088616EC (fighter, 0x19) and 0x0886DDCC; else 0x08978890 (0x20 frame). */
SFA_FUNC(089760F0, if_77_up_19_or_8890) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08976110u; f_08978890(c);
    } else {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x19;
        c->r[31] = 0x08976130u; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08976138u; f_0886DDCC(c);
    }
    frame_s0_out(c);
}

/* (fighter): when its +77 is set, step 3, 0x0887DD30 (fighter, 0x55) and 0x0886B144 (fighter, 0x53);
 * else 0x08978890 (0x20 frame). */
SFA_FUNC(089772B8, if_77_step_3_dd30_or_8890) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089772D8u; f_08978890(c);
    } else {
        ARG(0) = 3;
        *B(c->r[16] + 7) = 3;
        ARG(0) = c->r[16]; c->r[5] = 0x55; c->r[31] = 0x089772F4u; f_0887DD30(c);
        ARG(0) = c->r[16]; c->r[5] = 0x53; c->r[31] = 0x08977300u; f_0886B144(c);
    }
    frame_s0_out(c);
}

void f_08987440(Cpu *c); void f_089885CC(Cpu *c);

/* (obj): its count at +82 one down (the next step, +5 cleared, when it runs out); x (+16) one pixel
 * its way (back when facing, +11). */
SFA_FUNC(08979A88, count_82_and_creep) {
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 4) + 1u;
        *B(ARG(0) + 5) = 0;
        *B(ARG(0) + 4) = (uint8_t)c->r[5];
    }
    c->r[6] = *W(ARG(0) + 16);
    c->r[7] = *B(ARG(0) + 11);
    c->r[5] = c->r[7] != 0 ? 0xFFFF0000u : 0x10000;
    *W(ARG(0) + 16) = c->r[6] + c->r[5];
}

SFA_FUNC(0897A340, up_26_if_round_quiet_b) { up_k_if_round_quiet(c, 0x26, 0x0897A37Cu, 0x0897A390u); }

/* (fighter): when bit 7 of its +75 is set, facing (+11) from +697 and 0x0886469C; else 0x0886DB2C then
 * 0x08861848 (0x20 frame). Two copies. */
static void face_469c_by_75_high(Cpu *c, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        ARG(0) = c->r[16];
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        c->r[31] = b1; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = b2; f_0886DB2C(c);
        ARG(0) = c->r[16]; c->r[31] = b2 + 8; f_08861848(c);
    }
    frame_s0_out(c);
}
SFA_FUNC(0897CC00, face_469c_by_75_a) { face_469c_by_75_high(c, 0x0897CC30u, 0x0897CC40u); }
SFA_FUNC(0897E6D0, face_469c_by_75_b) { face_469c_by_75_high(c, 0x0897E700u, 0x0897E710u); }

/* (fighter): 0x08861848; its count at +82 one down, and when it runs out, cleared, facing (+11) from
 * +697 and 0x0886469C (0x20 frame). */
SFA_FUNC(0897D5DC, f61848_count_82_face) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0897D5F0u; f_08861848(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 697);
        *H(c->r[16] + 82) = 0;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x0897D620u; f_0886469C(c);
    }
    frame_s0_out(c);
}

/* (fighter): +196 = 2, facing (+11) 0 when bit 1 of +362 is set (else 1), x speed (+96) 0x2C000 and
 * +104 cleared, then 0x0886163C (fighter, 2) (0x20 frame). */
SFA_FUNC(0897EED0, face_by_362_dash) {
    c->r[29] -= 0x20;
    c->r[5] = 2;
    c->r[6] = *H(ARG(0) + 362);
    *B(ARG(0) + 196) = 2;
    c->r[5] = c->r[6] & 2;
    *W(c->r[29] + 16) = c->r[31];
    int clear = c->r[5] == 0;
    c->r[5] = 1;
    *B(ARG(0) + 11) = clear ? 1 : 0;
    c->r[5] = 0x2C000;
    *W(ARG(0) + 96) = 0x2C000;
    *W(ARG(0) + 104) = 0;
    c->r[5] = 2;
    c->r[31] = 0x0897EF14u; f_0886163C(c);
    frame_out(c);
}

/* (fighter): unless its +77 is set, +7 one up, its owner's (+92) +698 = 1 and 0x0886B144 (fighter, k);
 * then 0x08861848 (0x20 frame). Two copies. */
static void unless_77_up_owner_698(Cpu *c, uint32_t k, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = *W(c->r[16] + 92);
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 1;
        *B(c->r[5] + 698) = 1;
        ARG(0) = c->r[16]; c->r[5] = k; c->r[31] = b1; f_0886B144(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b2; f_08861848(c);
    frame_s0_out(c);
}
SFA_FUNC(089851E0, unless_77_up_698_2e) { unless_77_up_owner_698(c, 0x2E, 0x0898521Cu, 0x08985224u); }
SFA_FUNC(08986390, unless_77_up_698_3f) { unless_77_up_owner_698(c, 0x3F, 0x089863CCu, 0x089863D4u); }

/* (fighter): 0x08987440; when its +77 is set, +7 one up and +108 = -0x10400; else 0x08861848 (0x20 frame). */
SFA_FUNC(08986260, f7440_if_77_drop) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08986274u; f_08987440(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xFFFF0000u;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0xFFFEFC00u;
        *W(c->r[16] + 108) = 0xFFFEFC00u;
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x08986288u; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): +7 one up, +543 = 8, 0x0887D144, 0x0886D468, 0x088370D8, then 0x088616EC (fighter,
 * 0x31 + +194) (0x20 frame). */
SFA_FUNC(089866CC, up_543_8_four_calls) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = 8;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 543) = 8;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089866F8u; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08986700u; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08986708u; f_088370D8(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] += 0x31;
    c->r[31] = 0x08986718u; f_088616EC(c);
    frame_s0_out(c);
}

/* (obj): when its kind (+3) is its owner's (+88) move (+338), the routine for its step (+4) from the
 * table at 0x08A94828; else 0x089885CC (0x20 frame). */
SFA_FUNC(089885F0, steps_4828_if_move) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = *B(ARG(0) + 3);
    c->r[5] = (uint32_t)S8(c->r[5] + 338);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] != c->r[5]) { c->r[31] = 0x08988614u; f_089885CC(c); frame_out(c); return; }
    c->r[6] = 0x08A94828u;
    c->r[5] = *W(((uint32_t)*B(ARG(0) + 4) << 2) + c->r[6]);
    c->r[31] = 0x0898863Cu; rt_call_indirect(c, c->r[5]);
    frame_out(c);
}

/* (fighter): when its +77 is set, step 2, 0x0886B144 (fighter, 0x65 + +194) and +262 cleared; else
 * 0x08861848 (0x20 frame). */
SFA_FUNC(0898C588, if_77_step_2_65) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0898C5A8u; f_08861848(c);
    } else {
        ARG(0) = 2;
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        *B(c->r[16] + 7) = 2;
        c->r[5] += 0x65;
        ARG(0) = c->r[16];
        c->r[31] = 0x0898C5C8u; f_0886B144(c);
        *B(c->r[16] + 262) = 0;
    }
    frame_s0_out(c);
}

void f_0899302C(Cpu *c); void f_08861A38(Cpu *c); void f_08861674(Cpu *c); void f_0899FC90(Cpu *c);
void f_089A04D8(Cpu *c);

/* (fighter): its partner (+600) set to steps 1, 0, 7, 3 with +236 = 7, +235 cleared and facing (+11)
 * from its +697; then 0x0899302C (fighter, 0x400) (0x20 frame). */
SFA_FUNC(0898EC4C, partner_steps_then_302c) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 600);
    c->r[6] = 1;
    *B(c->r[5] + 4) = 1;
    *B(c->r[5] + 5) = 0;
    c->r[7] = 3;
    *B(c->r[5] + 6) = 7;
    *B(c->r[5] + 7) = 3;
    c->r[6] = 7;
    c->r[7] = (uint32_t)S8(c->r[5] + 697);
    *B(c->r[5] + 236) = 7;
    *B(c->r[5] + 235) = 0;
    *B(c->r[5] + 11) = (uint8_t)c->r[7];
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = 0x400;
    c->r[31] = 0x0898EC90u; f_0899302C(c);
    frame_out(c);
}

/* (obj, fighter): the obj's count at +196 one up; the fighter hit (+262 = 1, +696 cleared, +656 = 0x23,
 * +573 = 0x7F, +579 = 1) and 0x08861A38 (fighter, 0x58, 1) (0x20 frame). */
SFA_FUNC(08990400, hit_58_656_23) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 196) + 1;
    c->r[7] = 1;
    *B(ARG(0) + 196) = (uint8_t)c->r[6];
    *B(ARG(1) + 262) = 1;
    ARG(0) = 0x23;
    *B(ARG(1) + 696) = 0;
    c->r[6] = 0x7F;
    *B(ARG(1) + 656) = 0x23;
    *B(ARG(1) + 573) = 0x7F;
    *B(ARG(1) + 579) = 1;
    ARG(0) = ARG(1);
    c->r[5] = 0x58;
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] = 1;
    c->r[31] = 0x08990444u; f_08861A38(c);
    frame_out(c);
}

/* (fighter): 0x08861848; y (+20) its floor (+132) when its +77 is set; then 0x08864740 when bit 7 of
 * its +75 is set (0x20 frame). Two copies. */
static void f61848_floor_then_4740(Cpu *c, uint32_t b0, uint32_t b1) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b0; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132) << 16;
        *W(c->r[16] + 20) = ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = b1; f_08864740(c); }
    frame_s0_out(c);
}
SFA_FUNC(08992820, f61848_floor_4740_a) { f61848_floor_then_4740(c, 0x08992834u, 0x08992864u); }
SFA_FUNC(08998B70, f61848_floor_4740_b) { f61848_floor_then_4740(c, 0x08998B84u, 0x08998BB4u); }

/* (fighter): +7 one up, +262 = 1, +696 cleared, 0x0886CA2C (fighter, 6), 0x08837098, then 0x088616EC
 * (fighter, 0x2D) (0x20 frame). */
SFA_FUNC(08996C78, up_ca2c_6_2d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 696) = 0;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 6;
    c->r[31] = 0x08996CACu; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08996CB4u; f_08837098(c);
    ARG(0) = c->r[16]; c->r[5] = 0x2D; c->r[31] = 0x08996CC0u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): step 2, thrown (speeds 0x60000, 0x20000, -0x1000, -0x9C00), +73 = 1, then 0x08861674
 * (fighter, 0xB) (0x20 frame). */
SFA_FUNC(0899ABF8, step_2_thrown_b) {
    c->r[29] -= 0x20;
    c->r[5] = 2;
    *B(ARG(0) + 7) = 2;
    c->r[6] = 0xFFFFF000u;
    *W(ARG(0) + 96) = 0x60000;
    *W(ARG(0) + 104) = 0xFFFFF000u;
    *W(ARG(0) + 100) = 0x20000;
    c->r[5] = 0xFFFF6400u;
    c->r[6] = 1;
    *W(ARG(0) + 108) = 0xFFFF6400u;
    *B(ARG(0) + 73) = 1;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = 0xB;
    c->r[31] = 0x0899AC3Cu; f_08861674(c);
    frame_out(c);
}

/* (fighter): 0x0899FC90; while its +100 is below zero, +7 one up and 0x088616EC (fighter, 0x38); else
 * 0x08861848 (0x20 frame). */
SFA_FUNC(0899F750, fc90_up_38_when_falling) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0899F764u; f_0899FC90(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x38;
        c->r[31] = 0x0899F788u; f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x0899F798u; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): when +75 is below zero 0x0886469C; else +262 cleared when +77 is below zero, then
 * 0x0886DB2C, 0x08861848 and 0x089A04D8 (0x20 frame). */
SFA_FUNC(089A084C, three_or_469c_by_75) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089A086Cu; f_0886469C(c);
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if ((int32_t)ARG(0) < 0) *B(c->r[16] + 262) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x089A0888u; f_0886DB2C(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089A0890u; f_08861848(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089A0898u; f_089A04D8(c);
    }
    frame_s0_out(c);
}

/* (fighter): when its +77 is below zero, +7 one up and 0x0886B144 (fighter, 2); else 0x08861848 and
 * 0x0886DDCC (0x20 frame). */
SFA_FUNC(089A1BF0, if_77_negative_up_2_or_two) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 2;
        c->r[31] = 0x089A1C20u; f_0886B144(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x089A1C30u; f_08861848(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089A1C38u; f_0886DDCC(c);
    }
    frame_s0_out(c);
}

/* As 0x0896A284 (landing with 0x0887C614 when 0x08862004 says so). */
SFA_FUNC(089A6C68, land_two_if_62004_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089A6C7Cu; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *H(c->r[16] + 20) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x089A6C9Cu; f_0887C614(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089A6CA4u; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x089A6CB4u; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): when its +76 is set, +7 one up, +237 = -1 and 0x0887FD2C (fighter, -28, 0x7F); then
 * 0x08861848 (0x20 frame). */
SFA_FUNC(089A7340, if_76_up_fd2c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 0xFFFFFFFFu;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 237) = 0xFF;
        ARG(0) = c->r[16]; c->r[5] = 0xFFFFFFE4u; c->r[6] = 0x7F;
        c->r[31] = 0x089A737Cu; f_0887FD2C(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089A7384u; f_08861848(c);
    frame_s0_out(c);
}

SFA_FUNC(089AEEB0, move_x_if_77_step_6_5c_b) { move_x_if_77_step_6(c, 0x5C, 0x089AEEECu, 0x089AEEF4u); }

void f_088D3558(Cpu *c); void f_088D3C88(Cpu *c); void f_089BB0F0(Cpu *c); void f_0886BB1C(Cpu *c);

SFA_FUNC(089B0054, count_52_then_dash_b) { count_52_then_dash_leaf(c); }
SFA_FUNC(089B33D0, up_53_20_by_75_b) { up_53_20_by_75_at(c, 0x089B340Cu); }

/* The end of a routine with the fighter in s0 (0x20 frame): for a0 below 5, +7 one up and 0x088D2E04
 * (s0, 9) then (s0, 0x15); for a0 5, +262 cleared; +77 cleared either way. */
SFA_FUNC(089B5F48, tail_by_a0_5) {
    c->r[5] = (int32_t)ARG(0) < 5;
    ARG(0) = (int32_t)ARG(0) < 6;
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 9;
        c->r[31] = 0x089B5F9Cu; f_088D2E04(c);
        ARG(0) = c->r[16]; c->r[5] = 0x15; c->r[31] = 0x089B5FA8u; f_088D2E04(c);
    } else if (ARG(0) != 0) {
        *B(c->r[16] + 262) = 0;
    }
    *B(c->r[16] + 77) = 0;
    frame_s0_out(c);
}

/* (fighter): (0x088D3EC0 first when `first`); when its byte +o is set, +7 one up, +237 = -1 and
 * 0x088D3558 (fighter, k5, k6); (0x088D3EC0 last otherwise) (0x20 frame). */
static void flag_up_237_3558(Cpu *c, int first, int o, uint32_t k5, uint32_t k6, uint32_t b_d3558, uint32_t b_d3ec0) {
    c->r[29] -= 0x20;
    if (!first) c->r[5] = (uint32_t)S8(ARG(0) + o);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    int set;
    if (first) {
        c->r[31] = b_d3ec0; f_088D3EC0(c);
        ARG(0) = (uint32_t)S8(c->r[16] + o);
        set = ARG(0) != 0;
    } else set = c->r[5] != 0;
    if (set) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 0xFFFFFFFFu;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 237) = 0xFF;
        ARG(0) = c->r[16]; c->r[5] = k5; c->r[6] = k6;
        c->r[31] = b_d3558; f_088D3558(c);
    }
    if (!first) { ARG(0) = c->r[16]; c->r[31] = b_d3ec0; f_088D3EC0(c); }
    frame_s0_out(c);
}
SFA_FUNC(089B65AC, d3ec0_if_76_d3558) { flag_up_237_3558(c, 1, 76, 0xFFFFFFD8u, 0x60, 0x089B65F0u, 0x089B65C0u); }
SFA_FUNC(089BC77C, if_76_d3558_then_d3ec0) { flag_up_237_3558(c, 0, 76, 0xA, 0x35, 0x089BC7B8u, 0x089BC7C0u); }
SFA_FUNC(089C2588, if_77_d3558_then_d3ec0) { flag_up_237_3558(c, 0, 77, 0xFFFFFFECu, 0x2C, 0x089C25C4u, 0x089C25CCu); }

/* (obj): when its kind (+139) is its owner's (+88), the routine for its step (+4) from the table at
 * 0x08AA7288; else 0x088D3C88 (0x20 frame). */
SFA_FUNC(089B7ED8, steps_7288_if_owner_kind) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = (uint32_t)S8(ARG(0) + 139);
    c->r[5] = (uint32_t)S8(c->r[5] + 139);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != c->r[6]) { c->r[31] = 0x089B7EFCu; f_088D3C88(c); frame_out(c); return; }
    c->r[6] = 0x08AA7288u;
    c->r[5] = *W(((uint32_t)*B(ARG(0) + 4) << 2) + c->r[6]);
    c->r[31] = 0x089B7F24u; rt_call_indirect(c, c->r[5]);
    frame_out(c);
}

/* (fighter): when its +77 is set, +7 one up and 0x0886B144 (fighter, 0x28); else 0x088D3EC0 and
 * 0x0886DDCC (0x20 frame). */
SFA_FUNC(089B8CF8, if_77_up_28_or_two) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x28;
        c->r[31] = 0x089B8D28u; f_0886B144(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x089B8D38u; f_088D3EC0(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089B8D40u; f_0886DDCC(c);
    }
    frame_s0_out(c);
}

/* The end of a routine with the fighter in s0 (0x20 frame): +78 = 2, 0x089BB0F0, thrown up (+100
 * 0x60000, +108 -0x6000), then 0x0886DEC8 when its +76 is set, else 0x0886DDCC. */
SFA_FUNC(089BC05C, tail_rise_then_by_76) {
    ARG(0) = 2;
    *B(c->r[16] + 78) = 2;
    ARG(0) = c->r[16]; c->r[31] = 0x089BC06Cu; f_089BB0F0(c);
    ARG(0) = 0x60000;
    c->r[5] = 0xFFFFA000u;
    *W(c->r[16] + 100) = 0x60000;
    *W(c->r[16] + 108) = 0xFFFFA000u;
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x089BC100u; f_0886DEC8(c); }
    else { ARG(0) = c->r[16]; c->r[31] = 0x089BC0F0u; f_0886DDCC(c); }
    frame_s0_out(c);
}

/* (fighter): 0x088D3EC0; when its +77 is set, 0x0887DD30 (fighter, 0x6A), +77 cleared and 0x0886B144
 * (fighter, 0x44); then 0x0886469C when +75 is below zero (0x20 frame). */
SFA_FUNC(089BDA50, d3ec0_dd30_b144_then_469c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089BDA64u; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    int clear = ARG(0) == 0;
    ARG(0) = c->r[16];
    if (!clear) {
        c->r[5] = 0x6A;
        c->r[31] = 0x089BDA78u; f_0887DD30(c);
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x44; c->r[31] = 0x089BDA88u; f_0886B144(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = 0x089BDA9Cu; f_0886469C(c); }
    frame_s0_out(c);
}

/* The end of a routine with the fighter in s0 (0x20 frame): +7 one up, +123 cleared, +194 = 2, +235 = 1,
 * facing (+11) from +697, 0x08863114, 0x0886CA2C (s0, +194), then 0x08861674 (s0, 0x21). */
SFA_FUNC(089BFC10, tail_kind_2_then_1674) {
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = 2;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 123) = 0;
    *B(c->r[16] + 194) = 2;
    ARG(0) = 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    ARG(0) = c->r[16]; c->r[31] = 0x089BFC40u; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x089BFC4Cu; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[5] = 0x21; c->r[31] = 0x089BFC58u; f_08861674(c);
    frame_s0_out(c);
}

/* (fighter): 0x088D3EC0; when +75 is below zero 0x0886469C; else for the player's fighter (+373 clear),
 * when 0x0886BB1C says so, step 0 and +567 = -1 (0x20 frame). */
SFA_FUNC(089BFD94, d3ec0_then_bb1c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089BFDA8u; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089BFDBCu; f_0886469C(c);
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 373);
        if (ARG(0) == 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x089BFDD4u; f_0886BB1C(c);
            int no = c->r[2] == 0;
            ARG(0) = 0xFFFFFFFFu;
            if (!no) { *B(c->r[16] + 7) = 0; *B(c->r[16] + 567) = 0xFF; }
        }
    }
    frame_s0_out(c);
}

void f_088D35D0(Cpu *c); void f_088D36D0(Cpu *c);

/* (fighter): 0x08862004; while its +100 is below zero, +7 one up and 0x088616EC (fighter, 0x25); else
 * 0x088D3EC0 (0x20 frame). */
SFA_FUNC(089C2C14, f2004_up_25_or_d3ec0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089C2C28u; f_08862004(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x25;
        c->r[31] = 0x089C2C4Cu; f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x089C2C5Cu; f_088D3EC0(c);
    }
    frame_s0_out(c);
}

/* (obj): when its kind (+139) is its owner's (+88), the routine for its step (+4) from the table; else
 * 0x088D3C88 (0x20 frame). Three copies. */
static void steps_if_owner_kind(Cpu *c, uint32_t table, uint32_t b_steps, uint32_t b_else) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = (uint32_t)S8(ARG(0) + 139);
    c->r[5] = (uint32_t)S8(c->r[5] + 139);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != c->r[6]) { c->r[31] = b_else; f_088D3C88(c); frame_out(c); return; }
    c->r[6] = table;
    c->r[5] = *W(((uint32_t)*B(ARG(0) + 4) << 2) + table);
    c->r[31] = b_steps; rt_call_indirect(c, c->r[5]);
    frame_out(c);
}
SFA_FUNC(089C4DFC, steps_1834_if_owner_kind) { steps_if_owner_kind(c, 0x08AB1834u, 0x089C4E48u, 0x089C4E20u); }
SFA_FUNC(089C538C, steps_1864_if_owner_kind) { steps_if_owner_kind(c, 0x08AB1864u, 0x089C53D8u, 0x089C53B0u); }
SFA_FUNC(089CB8C4, steps_603c_if_owner_kind) { steps_if_owner_kind(c, 0x08AB603Cu, 0x089CB910u, 0x089CB8E8u); }

/* (fighter): 0x08862004, 0x088D3EC0 and 0x088D35D0; when that answers 1, step 1, 0x088D36D0, +73 and
 * +235 cleared and 0x08861674 (fighter, 0x1F) (0x20 frame). */
SFA_FUNC(089C692C, three_then_36d0_1674) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089C6940u; f_08862004(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089C6948u; f_088D3EC0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089C6950u; f_088D35D0(c);
    ARG(0) = 1;
    if (c->r[2] == ARG(0)) {
        *B(c->r[16] + 7) = 1;
        ARG(0) = c->r[16]; c->r[31] = 0x089C6968u; f_088D36D0(c);
        *B(c->r[16] + 73) = 0;
        *B(c->r[16] + 235) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x1F; c->r[31] = 0x089C697Cu; f_08861674(c);
    }
    frame_s0_out(c);
}

SFA_FUNC(089C84D8, if_76_d3558_then_d3ec0_b) { flag_up_237_3558(c, 0, 76, 0xD, 0x46, 0x089C8514u, 0x089C851Cu); }

/* (fighter): when 0x08862004 says so, +73 cleared, y (+20) its floor (+132), 0x0887C614 and
 * 0x0886469C; else 0x08861848 (0x20 frame). */
SFA_FUNC(089CA008, land_c614_if_62004_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089CA01Cu; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 73) = 0;
        ARG(0) <<= 16;
        *W(c->r[16] + 20) = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x089CA03Cu; f_0887C614(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089CA044u; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x089CA054u; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (obj): +86 = 11, +148 cleared, +164 = 1, then 0x0882196C (obj, the picture list (word at 0x08A27A50)
 * + 8 x (its +116, or 0x25 for 16)) (0x20 frame). */
SFA_FUNC(089CD6AC, picture_by_116) {
    c->r[29] -= 0x20;
    c->r[5] = 0xB;
    *H(ARG(0) + 86) = 0xB;
    c->r[5] = 1;
    *W(ARG(0) + 148) = 0;
    *W(ARG(0) + 164) = 1;
    c->r[6] = *W(0x08A27A50u);
    c->r[5] = *B(ARG(0) + 116);
    c->r[7] = 0x10;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == c->r[7]) c->r[5] = 0x25;
    c->r[5] = c->r[6] + (c->r[5] << 3);
    c->r[31] = 0x089CD6F0u; f_0882196C(c);
    frame_out(c);
}

/* (obj): x (+16) moved by +96; once it is off the 4:3 picture (+18 + 0x40 past 512), step 2; else
 * 0x08821AA8 (0x20 frame). */
SFA_FUNC(089CFA74, move_x_until_off) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16) + *W(ARG(0) + 96);
    c->r[6] = *W(ARG(0) + 96);
    *W(ARG(0) + 16) = c->r[5];
    c->r[5] = ((uint32_t)S16(ARG(0) + 18) + 0x40) & 0xFFFF;
    c->r[5] = (int32_t)c->r[5] < 513;
    *W(c->r[29] + 16) = c->r[31];
    int off = c->r[5] == 0;
    c->r[5] = 2;
    if (off) { *B(ARG(0) + 4) = 2; frame_out(c); return; }
    c->r[31] = 0x089CFAACu; f_08821AA8(c);
    frame_out(c);
}

/* (obj): x (+16) moved by +96; once it is off the 4:3 picture, +5 one up; then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D1C54, move_x_up_when_off) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16) + *W(ARG(0) + 96);
    c->r[6] = *W(ARG(0) + 96);
    *W(ARG(0) + 16) = c->r[5];
    c->r[5] = ((uint32_t)S16(ARG(0) + 18) + 0x40) & 0xFFFF;
    c->r[5] = (int32_t)c->r[5] < 513;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 5) + 1u;
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
    }
    c->r[31] = 0x089D1C98u; f_08821AA8(c);
    frame_out(c);
}

/* (obj, rec): unless the rec's +2 is below the obj's +120, +5 one up and +78 = 3; then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D2090, unless_below_120_up_78_3) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 120);
    c->r[5] = (uint32_t)S16(ARG(1) + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 5) + 1u;
        c->r[6] = 3;
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
        *B(ARG(0) + 78) = 3;
    }
    c->r[31] = 0x089D20D4u; f_08821AA8(c);
    frame_out(c);
}

/* (obj, rec): when the rec's +2 has reached the obj's +80, +5 one up, +96 from +100 and 0x089D8C40
 * (obj, 0x1D); else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D3078, reached_80_96_8c40) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(1) + 2);
    c->r[6] = (uint32_t)S8(ARG(0) + 80);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    if (c->r[5] != 0) { c->r[31] = 0x089D30C4u; f_08821AA8(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = *W(ARG(0) + 100);
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    *W(ARG(0) + 96) = c->r[6];
    c->r[5] = 0x1D;
    c->r[31] = 0x089D30B0u; f_089D8C40(c);
    frame_out(c);
}

void f_089E0DC4(Cpu *c); void f_08816FBC(Cpu *c); void f_08847F90(Cpu *c); void f_08847FE4(Cpu *c);
void f_08848050(Cpu *c); void f_089DBF60(Cpu *c); void f_089DC074(Cpu *c); void f_089DA5DC(Cpu *c);

/* The end of a routine (s0..s5 kept, 0x30 frame): 0x089E0DC4 (0x0951A980, 0x08AF1624, 0x13F8),
 * 0x08816FBC (2, s1's +6); s0 returned. */
SFA_FUNC(088171FC, tail_0dc4_6fbc) {
    ARG(0) = 0x08AF0000u;
    c->r[5] = 0x08AF1624u;
    c->r[6] = 0x13F8;
    ARG(0) = 0x0951A980u;
    c->r[31] = 0x08817218u; f_089E0DC4(c);
    c->r[5] = (uint32_t)S8(c->r[17] + 6);
    ARG(0) = 2;
    c->r[31] = 0x08817224u; f_08816FBC(c);
    c->r[2] = c->r[16];
    for (int k = 0; k < 6; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* (rec, fighter): 1 when the fighter's player bit (1 << +337) is in the rec's +57 and the half-word for
 * its +775 (44 bytes each from 0x08E75BA0) is clear; else 0. */
SFA_FUNC(08835AD8, player_bit_and_slot_free) {
    c->r[6] = (uint32_t)S8(ARG(1) + 337);
    ARG(0) = (uint32_t)S8(ARG(0) + 57);
    c->r[2] = 1;
    c->r[6] = 1u << (c->r[6] & 31);
    ARG(0) &= c->r[6];
    if (ARG(0) == 0) { c->r[2] = 0; return; }
    ARG(0) = (uint32_t)S8(ARG(1) + 775);
    c->r[5] = ARG(0) << 4;
    ARG(0) = c->r[5] - ARG(0);
    ARG(0) <<= 2;
    ARG(0) -= c->r[5];
    c->r[5] = 0x08E75BA0u;
    ARG(0) = *H(ARG(0) + c->r[5]);
    if (ARG(0) != 0) c->r[2] = 0;
}

/* (obj): the next step, +14 and +11 cleared, +86 = 0x1D, +164 cleared, then the routine for its kind
 * (+3) from the table (0x20 frame). */
static void next_then_kind_table(Cpu *c, uint32_t table, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 4) + 1u;
    *B(ARG(0) + 14) = 0;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    c->r[6] = *B(ARG(0) + 3);
    c->r[5] = 0x1D;
    *B(ARG(0) + 11) = 0;
    *H(ARG(0) + 86) = 0x1D;
    c->r[5] = c->r[6] << 2;
    c->r[6] = table;
    *W(ARG(0) + 164) = 0;
    c->r[5] = *W(c->r[5] + c->r[6]);
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = back; rt_call_indirect(c, c->r[5]);
    frame_out(c);
}
SFA_FUNC(088415EC, next_then_kind_2b0c) { next_then_kind_table(c, 0x08A12B0Cu, 0x08841634u); }

/* The end of a routine with the object in s0 (0x20 frame): by a0, 2 runs 0x08847F90, 3 0x08847FE4 and
 * 4 0x08848050 on it; then 0x088215C4 on it when its +1 is set. */
SFA_FUNC(08847E10, tail_by_2_3_or_4) {
    c->r[5] = 2;
    int two = ARG(0) == c->r[5];
    c->r[5] = 3;
    if (two) { ARG(0) = c->r[16]; c->r[31] = 0x08847E24u; f_08847F90(c); }
    else {
        int three = ARG(0) == c->r[5];
        c->r[5] = 4;
        if (three) { ARG(0) = c->r[16]; c->r[31] = 0x08847E40u; f_08847FE4(c); }
        else if (ARG(0) == c->r[5]) { ARG(0) = c->r[16]; c->r[31] = 0x08847E5Cu; f_08848050(c); }
    }
    ARG(0) = *B(c->r[16] + 1);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08847E70u; f_088215C4(c); }
    frame_s0_out(c);
}

/* (obj, rec): when the rec's +2 has reached the obj's +136, +5 one up, +96 from +100 and 0x089D8C40
 * (obj, 0); else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D4030, reached_136_96_8c40) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(1) + 2);
    c->r[6] = (uint32_t)S8(ARG(0) + 136);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    if (c->r[5] != 0) { c->r[31] = 0x089D407Cu; f_08821AA8(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = *W(ARG(0) + 100);
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    *W(ARG(0) + 96) = c->r[6];
    c->r[5] = 0;
    c->r[31] = 0x089D4068u; f_089D8C40(c);
    frame_out(c);
}

/* (obj, rec): when the rec's +2 has reached the obj's +80, +5 one up, +82 = 4 and 0x089D8C40 (obj, 0);
 * else 0x08821AA8 (0x20 frame). Two copies. */
static void reached_80_82_4(Cpu *c, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(1) + 2);
    c->r[6] = (uint32_t)S8(ARG(0) + 80);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    if (c->r[5] != 0) { c->r[31] = b2; f_08821AA8(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = 4;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    *H(ARG(0) + 82) = 4;
    c->r[5] = 0;
    c->r[31] = b1; f_089D8C40(c);
    frame_out(c);
}
SFA_FUNC(089D5758, reached_80_82_4_a) { reached_80_82_4(c, 0x089D5790u, 0x089D57A4u); }
SFA_FUNC(089D5B6C, reached_80_82_4_b) { reached_80_82_4(c, 0x089D5BA4u, 0x089D5BB8u); }

/* (obj): placed where its owner (+92) was (its owner's +0 minus its +137) frames ago in the owner's
 * trail (+128): facing +11, +28, x +18, y +22. */
SFA_FUNC(089D68A8, obj_from_trail) {
    c->r[5] = *W(ARG(0) + 92);
    c->r[6] = (uint32_t)S8(ARG(0) + 137);
    c->r[5] = (uint32_t)S8(c->r[5]);
    c->r[7] = *W(ARG(0) + 128);
    c->r[5] = (c->r[5] - c->r[6]) & 0x1F;
    c->r[6] = c->r[5] + c->r[5];
    c->r[5] += c->r[6];
    c->r[5] = c->r[7] + (c->r[5] << 2);
    c->r[6] = (uint32_t)S8(c->r[5] + 8);  *B(ARG(0) + 11) = (uint8_t)c->r[6];
    c->r[6] = *W(c->r[5]);                *W(ARG(0) + 28) = c->r[6];
    c->r[6] = (uint32_t)S16(c->r[5] + 4); *H(ARG(0) + 18) = (uint16_t)c->r[6];
    c->r[5] = (uint32_t)S16(c->r[5] + 6); *H(ARG(0) + 22) = (uint16_t)c->r[5];
}

/* (obj, x): the next step, 0x089DBF60, 0x089DC074 (obj, its +116), then 0x089DA5DC (obj, x) (s0, s1
 * kept, 0x20 frame). Two copies. */
static void next_bf60_c074_a5dc(Cpu *c, uint32_t b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[17];
    ARG(0) += 1;
    c->r[17] = ARG(1);
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b; f_089DBF60(c);
    c->r[5] = *B(c->r[16] + 116);
    ARG(0) = c->r[16]; c->r[31] = b + 0xC; f_089DC074(c);
    ARG(0) = c->r[16]; c->r[5] = c->r[17]; c->r[31] = b + 0x18; f_089DA5DC(c);
    tail_s0_s1(c);
}
SFA_FUNC(089D9D90, next_bf60_c074_a5dc_a) { next_bf60_c074_a5dc(c, 0x089D9DBCu); }
SFA_FUNC(089DA388, next_bf60_c074_a5dc_b) { next_bf60_c074_a5dc(c, 0x089DA3B4u); }

/* (obj): its count at +0x53 (a byte) one down; when below zero, +5 one up and the count back to 0x17;
 * then 0x088219B0 (0x20 frame). */
SFA_FUNC(089DD278, count_53_up_17) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x52 + 1;
    c->r[6] = (uint32_t)S8(c->r[5]) - 1;
    *B(c->r[5]) = (uint8_t)c->r[6];
    c->r[6] &= 0x80;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] != 0) {
        c->r[6] = *B(ARG(0) + 5) + 1u;
        c->r[7] = 0x17;
        *B(ARG(0) + 5) = (uint8_t)c->r[6];
        *B(c->r[5]) = 0x17;
    }
    c->r[31] = 0x089DD2BCu; f_088219B0(c);
    frame_out(c);
}

/* The end of a routine (s0..s4 kept, 0x30 frame): for s0 below 4096, the s3-th record (4612 bytes
 * each) at 0x08ACCEE0 returned; else v0 as it is. */
SFA_FUNC(089E3010, tail_record_by_s3) {
    ARG(0) = (int32_t)c->r[16] < 4096;
    int small = ARG(0) != 0;
    ARG(0) = c->r[19] << 2;
    if (small) {
        c->r[5] = ARG(0);
        ARG(0) <<= 7;
        c->r[5] += ARG(0);
        ARG(0) <<= 3;
        c->r[2] = c->r[5] + ARG(0);
        ARG(0) = 0x08ACCEE0u;
        c->r[2] += ARG(0);
    }
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

void f_0887EF10(Cpu *c);

/* (fighter): for the second side (+337 bit 1), its +252 lowers the third (+337 2: 0x092E4C68) or the
 * second fighter's (0x092E47D0) +366 when it is below it. */
SFA_FUNC(08859A28, lower_partner_366) {
    c->r[5] = (uint32_t)S8(ARG(0) + 337);
    c->r[6] = c->r[5] & 2;
    int first = c->r[6] == 0;
    c->r[6] = 2;
    if (first) return;
    int other = c->r[5] != c->r[6];
    ARG(0) = (uint32_t)S16(ARG(0) + 252);
    c->r[5] = other ? 0x092E47D0u : 0x092E4C68u;
    c->r[6] = (uint32_t)S16(c->r[5] + 366);
    c->r[6] = (int32_t)ARG(0) < (int32_t)c->r[6];
    if (c->r[6] == 0) return;
    *H(c->r[5] + 366) = (uint16_t)ARG(0);
}

/* (fighter): when bit 7 of its +75 is set, steps 1, 1, 2, 0 with +698, +541, +539 cleared (nothing
 * called); else 0x08861848 (0x20 frame). */
SFA_FUNC(0885D614, steps_1_1_2_0_by_75_high) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 0x80;
    int clear = c->r[5] == 0;
    c->r[5] = 1;
    if (clear) { c->r[31] = 0x0885D660u; f_08861848(c); frame_out(c); return; }
    *B(ARG(0) + 4) = 1;
    c->r[6] = 2;
    *B(ARG(0) + 5) = 1;
    *B(ARG(0) + 6) = 2;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 698) = 0;
    *B(ARG(0) + 541) = 0;
    *B(ARG(0) + 539) = 0;
    frame_out(c);
}

/* (fighter): +7 one up, +1 = 1, +82 = 60, then 0x0886163C (fighter, 0x36 for move 12, 0x23 for move
 * 0x1D, else 0) (0x20 frame). */
SFA_FUNC(088604D0, up_163c_by_move) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1u;
    c->r[6] = 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x3C;
    *B(ARG(0) + 1) = 1;
    *H(ARG(0) + 82) = 0x3C;
    c->r[5] = (uint32_t)S8(ARG(0) + 338);
    c->r[7] = 0xC;
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] = 0x36;
    if (c->r[5] != c->r[7]) {
        c->r[6] = 0;
        c->r[7] = 0x1D;
        if (c->r[5] == c->r[7]) c->r[6] = 0x23;
    }
    c->r[5] = c->r[6];
    c->r[31] = 0x0886051Cu; f_0886163C(c);
    frame_out(c);
}

/* (fighter, *a, *b): for the second side both get the second fighter (0x092E4338); else *a the third
 * (0x092E47D0) and *b the fourth (0x092E4C68), or the third when the fourth's +810 is 4. */
SFA_FUNC(08863414, partners_by_side) {
    ARG(0) = (uint32_t)S8(ARG(0) + 337) & 2;
    int first = ARG(0) == 0;
    ARG(0) = ARG(1);
    if (!first) {
        ARG(0) = 0x092E4338u;
        *W(ARG(2)) = ARG(0);
        *W(ARG(1)) = ARG(0);
        return;
    }
    c->r[5] = 0x092E47D0u;
    *W(ARG(0)) = c->r[5];
    ARG(0) = 0x092E4C68u;
    c->r[8] = (uint32_t)S8(0x092E4C68u + 810);
    c->r[7] = 4;
    *W(ARG(2)) = c->r[8] != c->r[7] ? ARG(0) : c->r[5];
}

/* (obj): its partner (+92) restarted: steps 1, 0, 0, 0 (1, 0, 0, 2 when the partner's +696 is set),
 * the partner's +135, +579 and the obj's +135 cleared. */
SFA_FUNC(0886B250, partner_restart) {
    c->r[6] = *W(ARG(0) + 92);
    c->r[7] = (uint32_t)S8(c->r[6] + 696);
    c->r[5] = 1;
    *B(c->r[6] + 4) = 1;
    *B(c->r[6] + 5) = 0;
    if (c->r[7] != 0) { c->r[5] = 2; *B(c->r[6] + 6) = 0; *B(c->r[6] + 7) = 2; }
    else { *B(c->r[6] + 6) = 0; *B(c->r[6] + 7) = 0; }
    *B(ARG(0) + 135) = 0;
    *B(c->r[6] + 135) = 0;
    *B(c->r[6] + 579) = 0;
}

/* (fighter, side): unless its +657 is that side, 0x0880AEA8 (0, its record's +132 + 32 x +376 + 0xC0,
 * 0, +13 + 2, 1) (0x30 frame). */
SFA_FUNC(0886F950, aea8_by_376_c0) {
    c->r[29] -= 0x30;
    c->r[6] = *W(ARG(0) + 416);
    c->r[8] = (uint32_t)S8(ARG(0) + 657);
    c->r[7] = (uint32_t)((int32_t)(ARG(1) << 24) >> 24);
    *W(c->r[29] + 32) = c->r[31];
    c->r[5] = *W(c->r[6] + 132);
    if (c->r[8] != c->r[7]) {
        c->r[6] = (uint32_t)S8(ARG(0) + 376);
        c->r[7] = *B(ARG(0) + 13);
        ARG(0) = c->r[6] << 5;
        c->r[5] += ARG(0) + 0xC0;
        c->r[7] += 2;
        ARG(0) = 0; c->r[6] = 0; c->r[8] = 1;
        c->r[31] = 0x0886F998u; f_0880AEA8(c);
    }
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (obj, list): 0x08879C8C (obj, list + 2) unless its owner's (+92) move (+338) is the list's first
 * half-word, else 0x0887A10C (0x20 frame). */
SFA_FUNC(08879760, c8c_unless_owner_move_listed) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(1));
    c->r[7] = *W(ARG(0) + 92);
    c->r[8] = ARG(1) + 2;
    c->r[7] = (uint32_t)S8(c->r[7] + 338);
    c->r[5] = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[8];
    int c8c = c->r[7] != c->r[6];
    c->r[6] = ARG(0);
    ARG(0) = c->r[5];
    c->r[5] = c->r[6];
    if (c8c) { c->r[31] = 0x088797B0u; f_08879C8C(c); }
    else { c->r[31] = 0x08879794u; f_0887A10C(c); }
    frame_out(c);
}

/* (obj): its count at +116 one down while running, its +160 four up; once out, +160 = 0xFF; then
 * 0x0887EF10 and 0x088215C4 (0x20 frame). */
SFA_FUNC(0887EA18, count_116_then_two) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 116);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = 0xFF;
        *B(c->r[16] + 160) = 0xFF;
    } else {
        c->r[5] = *B(c->r[16] + 160);
        ARG(0) -= 1;
        *B(c->r[16] + 116) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] + 4;
        *B(c->r[16] + 160) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0887EA58u; f_0887EF10(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0887EA60u; f_088215C4(c);
    frame_s0_out(c);
}

/* (n): the n-th word of the first fighter's (0x092E3EA0) record's (+416) list (+152), or the second
 * fighter's (0x092E4338) when bit 0 of the game's +57 is clear. */
SFA_FUNC(08883B50, fighter_list_word) {
    c->r[5] = (uint32_t)S8(0x08E75949u) & 1;
    int clear = c->r[5] == 0;
    ARG(0) <<= 2;
    c->r[5] = clear ? 0x092E4338u : 0x092E3EA0u;
    c->r[5] = *W(c->r[5] + 416);
    c->r[5] = *W(c->r[5] + 152);
    c->r[2] = c->r[5] + ARG(0);
    c->r[2] = *W(c->r[2]);
}

SFA_FUNC(08884814, next_then_kind_52ac) { next_then_kind_table(c, 0x08A252ACu, 0x0888485Cu); }

void f_088B7D08(Cpu *c); void f_08816EC4(Cpu *c); void f_08823338(Cpu *c); void f_088DD114(Cpu *c);
void f_088E40D8(Cpu *c); void f_088FF65C(Cpu *c); void f_08877258(Cpu *c);

/* (obj): its +79 stepped by 0x088B7D08 through the lists at 0x08E75BA0 and 0x08E75BCC (+79, 1), then
 * 0x08816EC4 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(088B7214, step_79_twice_then_6ec4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x08E70000u;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0x08E75BA0u;
    c->r[5] = (uint32_t)S8(c->r[16] + 79);
    ARG(0) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[6] = 1;
    c->r[31] = 0x088B7240u; f_088B7D08(c);
    *B(c->r[16] + 79) = (uint8_t)c->r[2];
    c->r[5] = (uint32_t)S8(c->r[16] + 79);
    ARG(0) = c->r[17] + 0x2C;
    c->r[6] = 1;
    c->r[31] = 0x088B7254u; f_088B7D08(c);
    *B(c->r[16] + 79) = (uint8_t)c->r[2];
    c->r[31] = 0x088B725Cu; f_08816EC4(c);
    tail_s0_s1(c);
}

/* (rec): the bytes at 0x0950FF4A and 0x0950FF48 = 1, objects 0x08823338 (0x1B, 5) and (0x1B, 6), then
 * the rec's step 2 (+4; +6 cleared) (0x20 frame). */
SFA_FUNC(088D4AE4, two_1b_then_step_2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = 0x0950FF40u;
    ARG(0) = 1;
    *B(0x0950FF40u + 10) = 1;
    *B(0x0950FF40u + 8) = 1;
    ARG(0) = 0x1B;
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 5;
    c->r[31] = 0x088D4B14u; f_08823338(c);
    ARG(0) = 0x1B; c->r[5] = 6;
    c->r[31] = 0x088D4B20u; f_08823338(c);
    ARG(0) = 2;
    *H(c->r[16] + 4) = 2;
    *H(c->r[16] + 6) = 0;
    frame_s0_out(c);
}

/* (rec): restarted (+0, +2, +47 cleared) on the script at 0x08A3EB14 (+24 cleared) when its +0 is 100,
 * else on 0x08A3EABC with +24 = 9. */
SFA_FUNC(088D6F14, rec_restart_script) {
    c->r[5] = *H(ARG(0));
    c->r[6] = 0x64;
    if (c->r[5] == c->r[6]) {
        c->r[5] = 0x08A3EB14u;
        *W(ARG(0) + 20) = c->r[5];
        *H(ARG(0) + 24) = 0;
        *H(ARG(0) + 2) = 0;
        *H(ARG(0)) = 0;
        *B(ARG(0) + 47) = 0;
        return;
    }
    c->r[5] = 0x08A3EABCu;
    *W(ARG(0) + 20) = c->r[5];
    *H(ARG(0) + 2) = 0;
    *H(ARG(0)) = 0;
    c->r[5] = 9;
    *B(ARG(0) + 47) = 0;
    *H(ARG(0) + 24) = 9;
}

/* (obj): 1 unless one of its flags +254.. (as many as 0x088DD114 answers, plus one) is clear: their
 * AND (0x10 frame, s0 at +0, s1 at +4, the return address at +8). */
SFA_FUNC(088E5458, and_of_254s) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 4) = c->r[17];
    *W(c->r[29] + 8) = c->r[31];
    c->r[17] = 1;
    c->r[31] = 0x088E5474u; f_088DD114(c);
    ARG(0) = c->r[2];
    while ((int32_t)ARG(0) >= 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + c->r[16] + 254);
        ARG(0) -= 1;
        c->r[17] &= c->r[5];
    }
    c->r[2] = c->r[17];
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[31] = *W(c->r[29] + 8);
    c->r[29] += 0x10;
}

/* The end of a routine (s0..s7 and fp kept, 0x60 frame): 0x088E40D8 (its +44, 2, 0xB0, s1, 9), then
 * s2's +56 = s5 + 0x12 and +57 = s7. */
SFA_FUNC(088E5FA0, tail_40d8_then_56) {
    ARG(0) = *W(c->r[29] + 44);
    c->r[5] = 2; c->r[6] = 0xB0; c->r[7] = c->r[17]; c->r[8] = 9;
    c->r[31] = 0x088E5FB8u; f_088E40D8(c);
    ARG(0) = c->r[21] + 0x12;
    *B(c->r[18] + 56) = (uint8_t)ARG(0);
    *B(c->r[18] + 57) = (uint8_t)c->r[23];
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 48 + 4 * k);
    c->r[30] = *W(c->r[29] + 80);
    c->r[31] = *W(c->r[29] + 84);
    c->r[29] += 0x60;
}

/* (obj): unless its +6 is 1, 0x0882196C (obj, the picture at `pic`) and +6 = 1; +1 = 1 either way (s0,
 * s1 kept, 0x20 frame). Two copies. */
static void picture_once(Cpu *c, uint32_t pic, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 6);
    *W(c->r[29] + 20) = c->r[17];
    c->r[6] = 1;
    c->r[17] = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != c->r[6]) {
        ARG(0) = 0x08A3F740u;
        c->r[5] = *W(pic);
        ARG(0) = c->r[16];
        c->r[31] = back; f_0882196C(c);
        *B(c->r[16] + 6) = (uint8_t)c->r[17];
    }
    *B(c->r[16] + 1) = (uint8_t)c->r[17];
    tail_s0_s1(c);
}
SFA_FUNC(088ECA54, picture_once_f750) { picture_once(c, 0x08A3F750u, 0x088ECA8Cu); }
SFA_FUNC(088ECCC0, picture_once_f754) { picture_once(c, 0x08A3F754u, 0x088ECCF8u); }

/* (fighter): +6 one up, facing (+11) from its owner (+92), +82 = 120, then 0x0886163C (fighter, 0x29
 * when the round's +76 is set, else 0x28) (0x20 frame). */
SFA_FUNC(088FBD40, face_owner_163c_by_76) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 6) + 1u;
    c->r[6] = *W(ARG(0) + 92);
    *B(ARG(0) + 6) = (uint8_t)c->r[5];
    c->r[5] = *B(c->r[6] + 11);
    c->r[6] = 0x78;
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
    *H(ARG(0) + 82) = 0x78;
    c->r[6] = (uint32_t)S8(0x092E1228u + 76);
    c->r[5] = 0x28;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] != 0) c->r[5] = 0x29;
    c->r[5] &= 0xFFFF;
    c->r[31] = 0x088FBD88u; f_0886163C(c);
    frame_out(c);
}

/* (fighter): when 0x088FF65C answers not below zero, +6 one up, y (+22) its floor (+132), 0x0887C614
 * and 0x0886163C (fighter, 0x30); else 0x08861848 (0x20 frame). */
SFA_FUNC(0890035C, f65c_land_163c_30) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08900370u; f_088FF65C(c);
    if ((int32_t)c->r[2] >= 0) {
        ARG(0) = *B(c->r[16] + 6);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) += 1;
        *B(c->r[16] + 6) = (uint8_t)ARG(0);
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        ARG(0) = c->r[16]; c->r[31] = 0x089003A0u; f_0887C614(c);
        ARG(0) = c->r[16]; c->r[5] = 0x30; c->r[31] = 0x089003ACu; f_0886163C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x08900380u; f_08861848(c);
    }
    frame_s0_out(c);
}

/* The end of a routine with the fighter in s0 (0x20 frame): when 0x08877258 (s0, list) says so,
 * +7 one up, +262 cleared and 0x088616EC (s0, 0xA + twice +194); else 0x08861848. */
static void tail_7258_up_16ec_at(Cpu *c, uint32_t list, uint32_t b0, uint32_t b_up, uint32_t b_else) {
    c->r[5] = list;
    ARG(0) = c->r[16];
    c->r[31] = b0; f_08877258(c);
    if (c->r[2] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] << 1;
        c->r[5] = ARG(0) + 0xA;
        *B(c->r[16] + 262) = 0;
        c->r[5] &= 0xFFFF;
        ARG(0) = c->r[16];
        c->r[31] = b_up; f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = b_else; f_08861848(c);
    }
    frame_s0_out(c);
}
SFA_FUNC(08902980, tail_7258_up_16ec) { tail_7258_up_16ec_at(c, 0x08A512D4u, 0x08902990u, 0x089029CCu, 0x089029A0u); }

void f_0891B994(Cpu *c); void f_088768F0(Cpu *c);

/* (fighter): 0x08861848 then 0x0886DDCC; when its +77 is 4, +7 one up first and 0x0886B144 (fighter,
 * 0x5F) after (0x20 frame). */
SFA_FUNC(089081DC, f61848_ddcc_if_77_4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089081F0u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 4;
    if (ARG(0) == c->r[5]) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[31] = 0x08908220u; f_0886DDCC(c);
        ARG(0) = c->r[16]; c->r[5] = 0x5F; c->r[31] = 0x0890822Cu; f_0886B144(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x08908208u; f_0886DDCC(c);
    }
    frame_s0_out(c);
}

/* (fighter): 0x08861848, then unless its +77 is set, +7 one up, +73 = 1 and thrown up (+100 0x50000,
 * +108 -0x4000) (0x20 frame). */
SFA_FUNC(08908978, f61848_unless_77_rise) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0890898Cu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
        ARG(0) = 0x50000;
        c->r[5] = 0xFFFFC000u;
        *W(c->r[16] + 100) = 0x50000;
        *W(c->r[16] + 108) = 0xFFFFC000u;
    }
    frame_s0_out(c);
}

/* (obj): its count at +82 one down; when below zero, +5 one up, the count back to 16 and it placed on
 * its owner (+88: x +18, y +22, +28). */
SFA_FUNC(089135F8, count_82_then_on_owner) {
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    c->r[7] = c->r[5] - 1;
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = (uint32_t)((int32_t)(c->r[7] << 16) >> 16);
    *H(ARG(0) + 82) = (uint16_t)c->r[7];
    if ((int32_t)c->r[6] >= 0) return;
    c->r[6] = *B(ARG(0) + 5) + 1u;
    c->r[7] = 0x10;
    *B(ARG(0) + 5) = (uint8_t)c->r[6];
    *H(ARG(0) + 82) = 0x10;
    c->r[6] = (uint32_t)S16(c->r[5] + 18); *H(ARG(0) + 18) = (uint16_t)c->r[6];
    c->r[6] = (uint32_t)S16(c->r[5] + 22); *H(ARG(0) + 22) = (uint16_t)c->r[6];
    c->r[5] = *W(c->r[5] + 28);           *W(ARG(0) + 28) = c->r[5];
}

/* (fighter): 0x0891B994; when its +100 or +75 is below zero, +7 one up and 0x088616EC (fighter, 10);
 * else 0x08861848 (0x20 frame). */
SFA_FUNC(0891C400, b994_up_a_or_61848) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0891C414u; f_0891B994(c);
    ARG(0) = *W(c->r[16] + 100);
    int go = (int32_t)ARG(0) < 0;
    if (!go) { ARG(0) = (uint32_t)S8(c->r[16] + 75); go = (int32_t)ARG(0) < 0; }
    if (go) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0xA;
        c->r[31] = 0x0891C450u; f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x0891C434u; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): x (+16) moved by +96, +96 sped by +104; when that stops it, +7 one up, +16 to a whole
 * pixel and +74 = 1; then 0x08861848 (0x20 frame). */
SFA_FUNC(0892270C, slide_then_61848) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = *W(ARG(0) + 104);
    *W(ARG(0) + 16) = c->r[5] + c->r[6];
    c->r[5] = c->r[6] + c->r[7];
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 96) = c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        c->r[6] = 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        *H(ARG(0) + 16) = 0;
        *B(ARG(0) + 74) = 1;
    }
    c->r[31] = 0x08922754u; f_08861848(c);
    frame_out(c);
}

/* (obj): its count at +0x53 (a byte) one down; when out, +0 = 1 and steps 1, 0, 0, 0; then 0x088768F0 (0x20 frame). */
SFA_FUNC(08923D84, count_53_then_restart) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x52 + 1;
    c->r[6] = (uint32_t)S8(c->r[5]) - 1;
    c->r[7] = c->r[6] << 24;
    *B(c->r[5]) = (uint8_t)c->r[6];
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 24);
    *W(c->r[29] + 16) = c->r[31];
    int running = c->r[5] != 0;
    c->r[5] = 1;
    if (!running) {
        *B(ARG(0)) = 1;
        *B(ARG(0) + 4) = 1;
        *B(ARG(0) + 5) = 0; *B(ARG(0) + 6) = 0; *B(ARG(0) + 7) = 0;
    }
    c->r[31] = 0x08923DCCu; f_088768F0(c);
    frame_out(c);
}

/* (fighter): +7 one up, 0x0887D144, 0x0886CA2C (fighter, -0x30), 0x08837098, +235, +696, +552, +194
 * cleared, then 0x088616EC (fighter, 0x2A) (0x20 frame). */
SFA_FUNC(08928024, up_ca2c_m30_2a) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7) + 1u;
    *W(c->r[29] + 20) = c->r[31];
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[31] = 0x08928044u; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[5] = 0xFFFFFFD0u; c->r[31] = 0x08928050u; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08928058u; f_08837098(c);
    *B(c->r[16] + 235) = 0;
    *B(c->r[16] + 696) = 0;
    *B(c->r[16] + 552) = 0;
    *B(c->r[16] + 194) = 0;
    ARG(0) = c->r[16]; c->r[5] = 0x2A; c->r[31] = 0x08928074u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): +7 one up, +262 = 1, for the computer's fighter (+373) +78 from +497; 0x08837098, then
 * 0x088616EC (fighter, 8) (0x20 frame). */
SFA_FUNC(089367D4, up_78_from_497_then_two) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[6] = 1;
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    *B(ARG(0) + 262) = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 497);
        *B(c->r[16] + 78) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08936810u; f_08837098(c);
    ARG(0) = c->r[16]; c->r[5] = 8; c->r[31] = 0x0893681Cu; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): its +0x3BC = the half-word for its +375 at 0x08A70A80 plus 0x08821368's low five bits
 * (0x10 frame, s0 at +0, s1 at +4, the return address at +8). */
SFA_FUNC(08939CD4, fighter_3bc_random) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 375);
    c->r[5] = 0x08A70A80u;
    ARG(0) = ARG(0) + ARG(0) + c->r[5];
    *W(c->r[29] + 4) = c->r[17];
    *W(c->r[29] + 8) = c->r[31];
    c->r[17] = (uint32_t)S16(ARG(0));
    c->r[31] = 0x08939D04u; f_08821368(c);
    ARG(0) = c->r[2] & 0x1F;
    ARG(0) = c->r[17] + ARG(0);
    c->r[5] = c->r[16] + 0x3A0;
    *H(c->r[5] + 28) = (uint16_t)ARG(0);
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[31] = *W(c->r[29] + 8);
    c->r[29] += 0x10;
}

/* (obj): its speeds (+96, +104, +100, +108) from the four-word set for the game's +66 (low two bits) at
 * 0x08A70C0C. */
SFA_FUNC(0893B23C, obj_speeds_by_game_66) {
    c->r[5] = (uint32_t)S8(0x08E75952u);
    c->r[6] = 0x08A70000u;
    c->r[5] = (c->r[5] & 3) << 2;
    c->r[5] = (uint32_t)((int32_t)(c->r[5] << 24) >> 24) << 2;
    c->r[6] = 0x08A70C0Cu;
    c->r[5] += c->r[6];
    c->r[6] = *W(c->r[5]);      *W(ARG(0) + 96) = c->r[6];
    c->r[6] = *W(c->r[5] + 4);  *W(ARG(0) + 104) = c->r[6];
    c->r[6] = *W(c->r[5] + 8);  *W(ARG(0) + 100) = c->r[6];
    c->r[5] = *W(c->r[5] + 12); *W(ARG(0) + 108) = c->r[5];
}

void f_0886E3CC(Cpu *c);

/* (fighter): x (+16) moved by +96, +96 sped by +104; when that stops it, +7 one up and 0x08861674
 * (fighter, 0x36); else 0x08861848 (0x20 frame). */
SFA_FUNC(0893F634, slide_then_1674_36) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = *W(ARG(0) + 104);
    *W(ARG(0) + 16) = c->r[5] + c->r[6];
    c->r[5] = c->r[6] + c->r[7];
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 96) = c->r[5];
    if (c->r[5] != 0) { c->r[31] = 0x0893F684u; f_08861848(c); frame_out(c); return; }
    c->r[6] = *B(ARG(0) + 7) + 1u;
    c->r[5] = 0x36;
    *B(ARG(0) + 7) = (uint8_t)c->r[6];
    c->r[31] = 0x0893F670u; f_08861674(c);
    frame_out(c);
}

/* (fighter): +7 one up, +0x53 = 0x32, 0x0887D144, 0x0886D468, 0x088370D8, then 0x088616EC (fighter,
 * 0x23) (0x20 frame). */
SFA_FUNC(0893F910, up_53_32_four_calls) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = c->r[16] + 0x52;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 0x32;
    c->r[5] += 1;
    *B(c->r[5]) = 0x32;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0893F944u; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0893F94Cu; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0893F954u; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[5] = 0x23; c->r[31] = 0x0893F960u; f_088616EC(c);
    frame_s0_out(c);
}

/* (obj): by its owner's (+88) steps: 1, 1 -> whether its +117 is not 0xFF; 1, 3 -> 1; otherwise 0. */
SFA_FUNC(08942614, owner_steps_check) {
    ARG(0) = *W(ARG(0) + 88);
    c->r[5] = 1;
    c->r[6] = *B(ARG(0) + 4);
    c->r[7] = 1;
    if (c->r[6] == c->r[5]) {
        c->r[7] = *B(ARG(0) + 5);
        int other = c->r[7] != c->r[5];
        c->r[7] = 1;
        if (!other) {
            ARG(0) = *B(ARG(0) + 117);
            c->r[2] = 0 < (ARG(0) ^ 0xFF);
            return;
        }
    }
    c->r[5] = 0;
    if (c->r[6] != c->r[7]) { c->r[2] = 0; return; }
    ARG(0) = *B(ARG(0) + 5);
    c->r[6] = 3;
    c->r[2] = c->r[5];
    if (ARG(0) != c->r[6]) return;
    c->r[5] = 1;
    c->r[2] = 1;
}

/* (fighter): when 0x08862004 says so, step 6 on its floor (y +20 from +132), +73 cleared and
 * 0x088616EC (fighter, 0x1E); else 0x08861848 (0x20 frame). */
SFA_FUNC(089471DC, land_step_6_if_62004) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089471F0u; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = 6;
        *B(c->r[16] + 7) = 6;
        ARG(0) <<= 16;
        *W(c->r[16] + 20) = ARG(0);
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x1E; c->r[31] = 0x08947228u; f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x08947200u; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): 0x08861848; its count at +82 one down, and when below zero +7 one up and 0x0886163C
 * (fighter, 0x33) (0x20 frame). */
SFA_FUNC(08947B18, f61848_count_82_163c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08947B2Cu; f_08861848(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x33;
        c->r[31] = 0x08947B60u; f_0886163C(c);
    }
    frame_s0_out(c);
}

/* (obj, fighter): with the obj's +5 clear, it becomes 1 when the fighter's +77 is set; else step 2 when
 * +77 is clear, or 0x088219B0 and 0x088215C4 when it is set (0x20 frame). */
SFA_FUNC(089483E0, by_5_and_fighter_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = (uint32_t)S8(ARG(1) + 77);
    if (c->r[6] == 0) {
        int clear = ARG(0) == 0;
        ARG(0) = 1;
        if (!clear) *B(c->r[16] + 5) = 1;
    } else {
        int clear = ARG(0) == 0;
        ARG(0) = 2;
        if (clear) *B(c->r[16] + 4) = 2;
        else {
            ARG(0) = c->r[16]; c->r[31] = 0x0894840Cu; f_088219B0(c);
            ARG(0) = c->r[16]; c->r[31] = 0x08948414u; f_088215C4(c);
        }
    }
    frame_s0_out(c);
}

/* (fighter): when +75 is below zero, +7 one up, turned round (+11), +10 = 0xFF and 0x0886163C
 * (fighter, 10); else 0x08861848 (0x20 frame). */
SFA_FUNC(08948BE8, turn_up_by_75_163c_a) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x08948C38u; f_08861848(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 7) + 1u;
    c->r[6] = *B(ARG(0) + 11);
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = c->r[6] ^ 1;
    c->r[6] = 0xFF;
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
    *B(ARG(0) + 10) = 0xFF;
    c->r[5] = 0xA;
    c->r[31] = 0x08948C24u; f_0886163C(c);
    frame_out(c);
}

/* (fighter): +7 one up, +502 = 1, 0x0886D468, 0x088370D8, 0x0887D144, then 0x088616EC (fighter,
 * 0x5C + +194) (0x20 frame). */
SFA_FUNC(0894B7D0, up_502_three_calls_5c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 502) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0894B7FCu; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0894B804u; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0894B80Cu; f_0887D144(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x5C) & 0xFFFF;
    c->r[31] = 0x0894B820u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter, buttons): when it is facing (+11), the half-word at 0x08A79364 for its buttons 0x80, 0x100,
 * 0x200 (bits 0..2 of the index); else the buttons as they are. */
SFA_FUNC(0894C218, buttons_by_facing) {
    c->r[2] = ARG(1) & 0xFFFF;
    c->r[5] = *B(ARG(0) + 11);
    ARG(0) = 0;
    if (c->r[5] == 0) return;
    c->r[5] = c->r[2] & 0x80;
    if (c->r[5] != 0) ARG(0) = 1;
    c->r[5] = c->r[2] & 0x100;
    if (c->r[5] != 0) ARG(0) |= 2;
    c->r[5] = c->r[2] & 0x200;
    if (c->r[5] != 0) ARG(0) |= 4;
    c->r[5] = 0x08A79364u;
    ARG(0) = ARG(0) + ARG(0) + c->r[5];
    c->r[2] = *H(ARG(0));
}

/* The end of a routine with the fighter in s0 (s0..s2 kept, 0x20 frame): +7 one up, +262 cleared,
 * 0x088616EC (s0, 0x11 + twice +194), then 0x0886E3CC (s0, 8, 4). */
SFA_FUNC(0894DA48, tail_16ec_11_e3cc) {
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] << 1;
    c->r[5] = ARG(0) + 0x11;
    *B(c->r[16] + 262) = 0;
    c->r[5] &= 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x0894DA70u; f_088616EC(c);
    ARG(0) = c->r[16]; c->r[5] = 8; c->r[6] = 4; c->r[31] = 0x0894DA80u; f_0886E3CC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): the two words at +0x380 cleared, and the two at +0x358 unless its move (+338) is 4. */
SFA_FUNC(0894FDDC, clear_380_358) {
    c->r[7] = 0;
    c->r[6] = ARG(0) + 0x380;
    c->r[5] = 0;
    do {
        *W(c->r[6]) = 0;
        c->r[5] += 1;
        c->r[8] = c->r[5] < 2u;
        c->r[6] += 4;
    } while (c->r[8] != 0);
    c->r[5] = (uint32_t)S8(ARG(0) + 338);
    c->r[6] = 4;
    int four = c->r[5] == c->r[6];
    c->r[6] = ARG(0) + 0x358;
    if (four) return;
    c->r[5] = 0;
    do {
        *W(c->r[6]) = 0;
        c->r[5] += 1;
        ARG(0) = c->r[5] < 2u;
        c->r[6] += 4;
    } while (ARG(0) != 0);
}

SFA_FUNC(08950448, tail_7258_up_16ec_b) { tail_7258_up_16ec_at(c, 0x08A7E5C0u, 0x08950458u, 0x08950494u, 0x08950468u); }

/* (fighter): 0x08861848; when its byte +o is set, step 2, +237 = 1 (when +81 is set) or -1, and
 * 0x0887FD2C (fighter, k5, k6) (0x20 frame). Two copies. */
static void f61848_step_2_fd2c(Cpu *c, int o, uint32_t k5, uint32_t k6, uint32_t b0, uint32_t b1) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b0; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + o);
    int clear = ARG(0) == 0;
    ARG(0) = 2;
    if (!clear) {
        *B(c->r[16] + 7) = 2;
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = c->r[5] != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[5] = k5; c->r[6] = k6;
        c->r[31] = b1; f_0887FD2C(c);
    }
    frame_s0_out(c);
}
SFA_FUNC(08951760, f61848_step_2_fd2c_76) { f61848_step_2_fd2c(c, 76, 0x32, 0x2F, 0x08951774u, 0x089517A8u); }
SFA_FUNC(08951A08, f61848_step_2_fd2c_77) { f61848_step_2_fd2c(c, 77, 0xFFFFFFE6u, 0x33, 0x08951A1Cu, 0x08951A50u); }

/* (fighter): +7 one up, +0x337 cleared, +262 = 1, 0x0886CA2C (fighter, 5), 0x08837098, then
 * 0x088616EC (fighter, 5) (0x20 frame). */
SFA_FUNC(08953D7C, up_337_ca2c_5_16ec_5) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = c->r[16] + 0x334;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[5] + 3) = 0;
    ARG(0) = 1;
    *B(c->r[16] + 262) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 5;
    c->r[31] = 0x08953DB4u; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08953DBCu; f_08837098(c);
    ARG(0) = c->r[16]; c->r[5] = 5; c->r[31] = 0x08953DC8u; f_088616EC(c);
    frame_s0_out(c);
}

/* (obj): step 2 when the round's +42 is set; else the routine for its kind (+3) from the table at
 * 0x08A832C4 (0x20 frame). */
SFA_FUNC(08957354, step_2_or_kind_32c4) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(0x092E1228u + 42);
    *W(c->r[29] + 16) = c->r[31];
    int clear = c->r[5] == 0;
    c->r[5] = 2;
    if (!clear) { *B(ARG(0) + 4) = 2; frame_out(c); return; }
    c->r[6] = 0x08A832C4u;
    c->r[5] = *W(((uint32_t)*B(ARG(0) + 3) << 2) + c->r[6]);
    c->r[31] = 0x089573A0u; rt_call_indirect(c, c->r[5]);
    frame_out(c);
}

/* (obj): moved by the x / y pair for its kind (+3) at 0x08A832E8 (x the other way when facing, +11). */
SFA_FUNC(08957730, obj_move_by_kind) {
    c->r[6] = 0x08A832E8u;
    c->r[5] = ((uint32_t)*B(ARG(0) + 3) << 2) + c->r[6];
    c->r[6] = (uint32_t)S16(c->r[5]);
    c->r[7] = *B(ARG(0) + 11);
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    if (c->r[7] != 0) c->r[6] = (uint32_t)(int32_t)(int16_t)(0 - c->r[6]);
    c->r[7] = (uint32_t)S16(ARG(0) + 18);
    c->r[8] = (uint32_t)S16(ARG(0) + 22);
    c->r[6] = c->r[7] + c->r[6];
    *H(ARG(0) + 18) = (uint16_t)c->r[6];
    c->r[5] = c->r[8] + c->r[5];
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
}

/* (fighter): when +75 is below zero, 0x0886469C for +236 below 2, else 0x08864740; otherwise
 * 0x08861848 (0x20 frame). */
SFA_FUNC(089590F8, by_75_and_236) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x08959150u; f_08861848(c); frame_out(c); return; }
    c->r[5] = ((uint32_t)S8(ARG(0) + 236) & 0xFF);
    c->r[5] = (int32_t)c->r[5] < 2;
    if (c->r[5] != 0) { c->r[31] = 0x08959128u; f_0886469C(c); }
    else { c->r[31] = 0x0895913Cu; f_08864740(c); }
    frame_out(c);
}

/* (fighter): whether its owner (+92) is less than its +108 (unsigned) ahead of it in x (+18), the way it faces (+11). */
SFA_FUNC(0895915C, owner_within_108) {
    c->r[5] = *W(ARG(0) + 92);
    c->r[7] = *B(ARG(0) + 11);
    c->r[6] = (uint32_t)S16(ARG(0) + 18);
    c->r[5] = (uint32_t)S16(c->r[5] + 18);
    c->r[5] = c->r[7] != 0 ? c->r[5] - c->r[6] : c->r[6] - c->r[5];
    c->r[5] = (uint32_t)(int32_t)(int16_t)c->r[5];
    ARG(0) += 0x6C;
    ARG(0) = *H(ARG(0));
    c->r[2] = c->r[5] & 0xFFFF;
    c->r[2] = (int32_t)c->r[2] < (int32_t)ARG(0);
}

/* (fighter): unless its +77 is set, +7 one up and pushed (+96 0x70000 + +194 x 0x10000, +104 -0x6000);
 * then 0x08861848 (0x20 frame). */
SFA_FUNC(089594DC, unless_77_push) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        c->r[6] = (uint32_t)S8(ARG(0) + 194) << 16;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        c->r[5] = c->r[6] + 0x70000;
        c->r[6] = 0xFFFFA000u;
        *W(ARG(0) + 96) = c->r[5];
        *W(ARG(0) + 104) = 0xFFFFA000u;
    }
    c->r[31] = 0x08959524u; f_08861848(c);
    frame_out(c);
}

/* (fighter): +7 one up, +696 and +123 cleared, +836 and +840 cleared, +0x53 = +194 + 1, then
 * 0x088616EC (fighter, 0x3C + 4 x +194) (0x20 frame). */
SFA_FUNC(0895F31C, up_reset_16ec_by_kind) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *B(ARG(0) + 696) = 0;
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *B(ARG(0) + 123) = 0;
    c->r[5] = (uint32_t)S8(ARG(0) + 194);
    *W(ARG(0) + 836) = 0;
    *W(ARG(0) + 840) = 0;
    c->r[5] += 1;
    c->r[6] = ARG(0) + 0x52;
    *B(c->r[6] + 1) = (uint8_t)c->r[5];
    c->r[5] = ((uint32_t)S8(ARG(0) + 194) << 2) + 0x3C;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 0xFFFF;
    c->r[31] = 0x0895F364u; f_088616EC(c);
    frame_out(c);
}

/* (fighter): +7 one up, +262 = 1, +82 the half-word for its +194 at 0x08A85DD0, then 0x088616EC
 * (fighter, 0x5C + twice +194) (0x20 frame). */
SFA_FUNC(089601D8, up_82_by_kind_16ec) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1u;
    c->r[6] = (uint32_t)S8(ARG(0) + 194);
    c->r[7] = 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *B(ARG(0) + 262) = 1;
    c->r[7] = 0x08A85DD0u;
    c->r[5] = *H(c->r[6] + c->r[6] + c->r[7]);
    c->r[6] <<= 1;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = c->r[6] + 0x5C;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 0xFFFF;
    c->r[31] = 0x08960220u; f_088616EC(c);
    frame_out(c);
}

/* (fighter): 0x0896A34C; when its +77 is 2, +73, +262, +77 cleared and +7 one up; else 0x08861848 (0x20 frame). */
SFA_FUNC(0896897C, a34c_if_77_2_up) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08968990u; f_0896A34C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 2;
    if (ARG(0) == c->r[5]) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 262) = 0;
        *B(c->r[16] + 77) = 0;
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x089689A8u; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): its owner (+92) thrown (speeds 0x40000, 0x20000, -0x6000, -0xC000), then 0x08861848 and
 * 0x0886DDCC (0x20 frame). */
SFA_FUNC(0896947C, throw_owner_then_two) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 92);
    c->r[6] = 0xFFFFA000u;
    *W(ARG(0) + 96) = 0x40000;
    *W(ARG(0) + 104) = 0xFFFFA000u;
    *W(ARG(0) + 100) = 0x20000;
    c->r[5] = 0xFFFF4000u;
    *W(ARG(0) + 108) = 0xFFFF4000u;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089694BCu; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089694C4u; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (fighter): 0x0896A34C; on reaching its floor, +73 cleared, y set there, +20 cleared, 0x0887C614 and
 * 0x0886469C; else 0x08861848 (0x20 frame). */
SFA_FUNC(0896967C, a34c_land_c614) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08969690u; f_0896A34C(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x089696C4u; f_0887C614(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089696CCu; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x089696ACu; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): 0x08861848; then 0x0886469C when +75 is below zero, or when its +77 is 2, +77 cleared and
 * turned round (+11) (0x20 frame). */
SFA_FUNC(0896A01C, f61848_turn_if_77_2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0896A030u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0896A044u; f_0886469C(c);
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        c->r[5] = 2;
        if (ARG(0) == c->r[5]) {
            ARG(0) = *B(c->r[16] + 11);
            *B(c->r[16] + 77) = 0;
            ARG(0) ^= 1;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
        }
    }
    frame_s0_out(c);
}

/* (fighter): +7 one up, +644 = 3, +262 = 1, +696 and +235 cleared, 0x08837098, then 0x088616EC
 * (fighter, 2) (0x20 frame). */
SFA_FUNC(0896CC54, up_644_3_then_two) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = 3;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 644) = 3;
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 696) = 0;
    *B(c->r[16] + 235) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0896CC90u; f_08837098(c);
    ARG(0) = c->r[16]; c->r[5] = 2; c->r[31] = 0x0896CC9Cu; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): +7 one up, +262 = 1, its count at +254 one down unless +80 is set, +235 and +696 cleared,
 * +82 = 2, then 0x088616EC (fighter, 0x32) (0x20 frame). */
SFA_FUNC(0896EC9C, up_count_254_82_32) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S8(ARG(0) + 80);
    c->r[6] = 1;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 262) = 1;
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)c->r[5];
    }
    *B(ARG(0) + 235) = 0;
    c->r[5] = 2;
    *B(ARG(0) + 696) = 0;
    *H(ARG(0) + 82) = 2;
    c->r[5] = 0x32;
    c->r[31] = 0x0896ECE4u; f_088616EC(c);
    frame_out(c);
}

/* (obj): while its owner (+88) is in use (+0), its x (+18) the owner's and 0x088219B0, 0x088215C4;
 * once it is not, its step one up (0x20 frame). */
SFA_FUNC(08970888, follow_owner_x) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 88);
    c->r[5] = *B(ARG(0));
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] == 0) {
        ARG(0) = *B(c->r[16] + 4) + 1u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    } else {
        c->r[5] = (uint32_t)S16(ARG(0) + 18);
        ARG(0) = c->r[16];
        *H(c->r[16] + 18) = (uint16_t)c->r[5];
        c->r[31] = 0x089708B8u; f_088219B0(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089708C0u; f_088215C4(c);
    }
    frame_s0_out(c);
}

/* (fighter): when bit 7 of its +75 is set, +7 one up, turned round (+11), +82 = 30 and 0x0886163C
 * (fighter, 0); else 0x08861848 (0x20 frame). */
SFA_FUNC(08975744, turn_up_82_30_by_75_high) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 0x80;
    if (c->r[5] == 0) { c->r[31] = 0x08975764u; f_08861848(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 7);
    c->r[6] = *B(ARG(0) + 11);
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = c->r[6] ^ 1;
    c->r[6] = 0x1E;
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
    *H(ARG(0) + 82) = 0x1E;
    c->r[5] = 0;
    c->r[31] = 0x08975794u; f_0886163C(c);
    frame_out(c);
}

void f_08987440(Cpu *c);

/* (fighter): step 9, pushed (+96 0x80000, +104 -0x8000), +282 = 1, +260 the byte for its +194 at
 * 0x08A9015C, then 0x088616EC (fighter, 0x25) (0x20 frame). */
SFA_FUNC(089758A4, step_9_push_260) {
    c->r[29] -= 0x20;
    c->r[5] = 9;
    *B(ARG(0) + 7) = 9;
    c->r[5] = 0x80000;
    c->r[6] = 0xFFFF8000u;
    *W(ARG(0) + 96) = 0x80000;
    *W(ARG(0) + 104) = 0xFFFF8000u;
    c->r[5] = 1;
    c->r[6] = (uint32_t)S8(ARG(0) + 194);
    *B(ARG(0) + 282) = 1;
    c->r[5] = c->r[6] + 0x08A9015Cu;
    c->r[6] = (uint32_t)S8(c->r[5]);
    c->r[5] = 0x25;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 260) = (uint8_t)c->r[6];
    c->r[31] = 0x089758ECu; f_088616EC(c);
    frame_out(c);
}

/* (fighter): step 10, +73 = 1, thrown up (+100 0x40000, +104 and +96 cleared), +260 the byte for its
 * +194 at 0x08A9015F, then 0x088616EC (fighter, 0x26) (0x20 frame). */
SFA_FUNC(089758F8, step_10_rise_260) {
    c->r[29] -= 0x20;
    c->r[5] = 0xA;
    c->r[6] = 1;
    *B(ARG(0) + 7) = 0xA;
    *B(ARG(0) + 73) = 1;
    c->r[5] = 0x40000;
    *W(ARG(0) + 100) = 0x40000;
    c->r[5] = (uint32_t)S8(ARG(0) + 194);
    *W(ARG(0) + 104) = 0;
    c->r[6] = 0x08A9015Fu;
    *W(ARG(0) + 96) = 0;
    c->r[5] += c->r[6];
    c->r[6] = (uint32_t)S8(c->r[5]);
    c->r[5] = 0x26;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 260) = (uint8_t)c->r[6];
    c->r[31] = 0x08975940u; f_088616EC(c);
    frame_out(c);
}

/* (obj): the next step, +86, +164 and +148 from its owner (+88), +9 = 2, then 0x0882196C (obj, the
 * word at 0x08A8EA08) (0x20 frame). */
SFA_FUNC(08979B08, next_from_owner_picture) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 4) + 1u;
    c->r[6] = *W(ARG(0) + 88);
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    c->r[5] = *H(c->r[6] + 86);  *H(ARG(0) + 86) = (uint16_t)c->r[5];
    c->r[5] = *W(c->r[6] + 164); *W(ARG(0) + 164) = c->r[5];
    c->r[7] = 2;
    c->r[5] = *W(c->r[6] + 148);
    *B(ARG(0) + 9) = 2;
    *W(ARG(0) + 148) = c->r[5];
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(0x08A8EA08u);
    c->r[31] = 0x08979B50u; f_0882196C(c);
    frame_out(c);
}

/* (fighter): +7 one up, +696 = 1, then 0x088616EC (fighter, the half-word for 0x08821368's low three
 * bits in the table at 0x08A925CC) (0x20 frame). */
SFA_FUNC(0897C884, up_696_then_random_25cc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    *B(c->r[16] + 696) = 1;
    c->r[31] = 0x0897C8ACu; f_08821368(c);
    ARG(0) = c->r[2] & 7;
    c->r[5] = 0x08A925CCu;
    ARG(0) = ARG(0) + ARG(0) + c->r[5];
    c->r[5] = *H(ARG(0));
    ARG(0) = c->r[16];
    c->r[31] = 0x0897C8CCu; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): when its +0x345 is set, facing (+11) from +697 and 0x0886469C; else step 0 with +196,
 * +197, +696, +235, +551, +567 cleared and 0x0886163C (fighter, 0) (0x20 frame). */
SFA_FUNC(0897EF20, face_or_restart_by_345) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x334;
    c->r[5] = (uint32_t)S8(c->r[5] + 17);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[6] = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 11) = (uint8_t)c->r[6];
        c->r[31] = 0x0897EF70u; f_0886469C(c);
        frame_out(c);
        return;
    }
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 196) = 0;
    *B(ARG(0) + 197) = 0;
    *B(ARG(0) + 696) = 0;
    *B(ARG(0) + 235) = 0;
    *B(ARG(0) + 551) = 0;
    *B(ARG(0) + 567) = 0;
    c->r[5] = 0;
    c->r[31] = 0x0897EF5Cu; f_0886163C(c);
    frame_out(c);
}

/* (fighter): when its +77 is set, it is cleared, +196 one up and 0x0886B144 (fighter, 0x61); else
 * 0x08861848 and 0x0886DDCC (0x20 frame). */
SFA_FUNC(0897FA70, if_77_196_b144_61) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0897FA90u; f_08861848(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0897FA98u; f_0886DDCC(c);
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 196);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 196) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[5] = 0x61; c->r[31] = 0x0897FABCu; f_0886B144(c);
    }
    frame_s0_out(c);
}

/* (fighter): when its +77 is set, it is cleared, +7 one up and 0x0886B144 (fighter, 0x21); else
 * 0x08861848 and 0x0886DDCC (0x20 frame). */
SFA_FUNC(0897FFF4, if_77_up_b144_21) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[5] = 0x21; c->r[31] = 0x08980028u; f_0886B144(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x08980038u; f_08861848(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08980040u; f_0886DDCC(c);
    }
    frame_s0_out(c);
}

/* (fighter): 0x08861848 and 0x08987440; while falling (+100 below zero) with its +77 set, +7 one up
 * and y (+22) 0x48 lower (0x20 frame). */
SFA_FUNC(08986034, two_then_drop_48) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08986048u; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08986050u; f_08987440(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) {
            ARG(0) = *B(c->r[16] + 7);
            c->r[5] = (uint32_t)S16(c->r[16] + 22);
            ARG(0) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[5] + 0x48;
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
        }
    }
    frame_s0_out(c);
}
