/* More character and object steps no scenario reaches, each written by hand from its translation,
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

/* (fighter): when 0x08862004 says so, +73 cleared, y (+20) its floor (+132) and 0x0886469C; else
 * 0x08861848 (0x20 frame). */
static void land_if_62004_at(Cpu *c, uint32_t b0, uint32_t b_else, uint32_t b_land) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b0; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 73) = 0;
        ARG(0) <<= 16;
        *W(c->r[16] + 20) = ARG(0);
        ARG(0) = c->r[16];
        c->r[31] = b_land; f_0886469C(c);
    } else {
        ARG(0) = c->r[16];
        c->r[31] = b_else; f_08861848(c);
    }
    frame_s0_out(c);
}
SFA_FUNC(089B7540, land_if_62004_g) { land_if_62004_at(c, 0x089B7554u, 0x089B7564u, 0x089B7580u); }
SFA_FUNC(089BDD4C, land_if_62004_h) { land_if_62004_at(c, 0x089BDD60u, 0x089BDD70u, 0x089BDD8Cu); }

/* The end of a routine with the fighter in s0 (0x20 frame): step 4, +123 cleared, +194 and +235 = 1,
 * facing (+11) from +697, 0x08863114, 0x0886CA2C (s0, +194), then 0x088D3A64 (s0, 0x23). */
SFA_FUNC(089BFFBC, tail_step_4_kind_1) {
    ARG(0) = 4;
    *B(c->r[16] + 7) = 4;
    *B(c->r[16] + 123) = 0;
    ARG(0) = 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 194) = 1;
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    ARG(0) = c->r[16]; c->r[31] = 0x089BFFE4u; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x089BFFF0u; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[5] = 0x23; c->r[31] = 0x089BFFFCu; f_088D3A64(c);
    frame_s0_out(c);
}

/* (fighter): +7 one up, +194 = 2, 0x0886D468, 0x088370D8, then 0x088616EC (fighter, 0x20) (0x20 frame). */
SFA_FUNC(089C2538, up_kind_2_three_calls) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = 2;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 194) = 2;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089C2564u; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089C256Cu; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[5] = 0x20; c->r[31] = 0x089C2578u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): 0x088D3EC0; then 0x088D31AC when its +77 is 1, else +7 one up (0x20 frame). */
SFA_FUNC(089C2988, d3ec0_then_31ac_or_up) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089C299Cu; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 1;
    if (ARG(0) != c->r[5]) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x089C29B4u; f_088D31AC(c);
    }
    frame_s0_out(c);
}

/* (fighter): 0x088D3EC0; unless its +77 is set, +7 one up, +73 = 1 and 0x08862004 (0x20 frame). */
SFA_FUNC(089C68E0, d3ec0_unless_77_up) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089C68F4u; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
        ARG(0) = c->r[16]; c->r[31] = 0x089C691Cu; f_08862004(c);
    }
    frame_s0_out(c);
}

/* (player): of the four fighters listed at 0x08A17F88, the first whose player (+337) it is; else 0. */
SFA_FUNC(089CA224, fighter_of_player) {
    c->r[6] = ARG(0) & 0xFF;
    ARG(0) = 0x08A17F88u;
    c->r[5] = 0;
    c->r[7] = 0;
    for (;;) {
        c->r[2] = *W(c->r[7] + ARG(0));
        c->r[7] = (uint32_t)S8(c->r[2] + 337);
        int found = c->r[7] == c->r[6];
        c->r[5] += 1;
        if (found) return;
        c->r[5] &= 0xFF;
        c->r[7] = (int32_t)c->r[5] < 4;
        int more = c->r[7] != 0;
        c->r[7] = c->r[5] << 2;
        if (!more) break;
    }
    c->r[2] = 0;
}

/* The end of a routine with the fighter in s0 (s0, s1 kept, 0x20 frame): 0x088D3A64 (s0, 10 when its
 * +508 is below 56, else 11), then 0x088D2E04 (s0, 9) on an even 0x08821368. */
SFA_FUNC(089CA74C, tail_3a64_by_508_56) {
    c->r[5] = (int32_t)S16(c->r[16] + 508) < 56;
    ARG(0) = c->r[5] != 0 ? 0xA : 0xB;
    c->r[5] = ARG(0);
    ARG(0) = c->r[16];
    c->r[31] = 0x089CA76Cu; f_088D3A64(c);
    c->r[31] = 0x089CA774u; f_08821368(c);
    ARG(0) = c->r[2] & 1;
    int odd = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!odd) { c->r[5] = 9; c->r[31] = 0x089CA788u; f_088D2E04(c); }
    tail_s0_s1(c);
}

/* (obj, rec): unless the rec's +2 is below the obj's +120, 0x088219B0 and 0x088215C4 (0x20 frame). */
SFA_FUNC(089CD914, unless_below_120_two) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 120);
    c->r[5] = (uint32_t)S16(ARG(1) + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089CD948u; f_088219B0(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089CD950u; f_088215C4(c);
    }
    frame_s0_out(c);
}

/* (obj): when +75 is below zero, +5 one up, its floor (+132) its y (+22) and 0x089D8C40 (obj, 0x1A);
 * else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D00D0, floor_then_8c40_by_75) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x089D0114u; f_08821AA8(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = (uint32_t)S16(ARG(0) + 22);
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    *H(ARG(0) + 132) = (uint16_t)c->r[6];
    c->r[5] = 0x1A;
    c->r[31] = 0x089D0100u; f_089D8C40(c);
    frame_out(c);
}

/* (obj): 0x08821044, then 0x08821AA8 while its floor (+132) is below its y (+22), else step 2 (0x20 frame). */
SFA_FUNC(089D0120, f1044_aa8_or_2_by_floor) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089D0134u; f_08821044(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    int below = ARG(0) != 0;
    ARG(0) = 2;
    if (below) { ARG(0) = c->r[16]; c->r[31] = 0x089D0150u; f_08821AA8(c); }
    else *B(c->r[16] + 4) = 2;
    frame_s0_out(c);
}

/* (obj, rec): unless the rec's +2 is below the obj's +120, +5 one up and 0x089D8C40 (obj, 0) (0x20 frame). */
SFA_FUNC(089D1394, unless_below_120_8c40) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 120);
    c->r[5] = (uint32_t)S16(ARG(1) + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[6] = *B(ARG(0) + 5) + 1u;
        c->r[5] = 0;
        *B(ARG(0) + 5) = (uint8_t)c->r[6];
        c->r[31] = 0x089D13D0u; f_089D8C40(c);
    }
    frame_out(c);
}

/* (obj, rec): unless the rec's +2 is below the obj's +120, +5 one up; then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D15CC, unless_below_120_up) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 120);
    c->r[5] = (uint32_t)S16(ARG(1) + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 5) + 1u;
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
    }
    c->r[31] = 0x089D1608u; f_08821AA8(c);
    frame_out(c);
}

/* (obj): when bit 1 of its +77 is set, +5 one up, +123 = -1 and +127 = 4; then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D37C8, if_77_bit1_up) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 2;
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 5) + 1u;
        c->r[6] = 0xFFFFFFFFu;
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
        c->r[5] = 4;
        *B(ARG(0) + 123) = 0xFF;
        *B(ARG(0) + 127) = 4;
    }
    c->r[31] = 0x089D3804u; f_08821AA8(c);
    frame_out(c);
}

void f_0880ABD4(Cpu *c); void f_08822EAC(Cpu *c); void f_08823338(Cpu *c);

/* (obj, rec): unless the obj's +93 is set, the byte at 0x092E891B cleared, the obj's next step (+8,
 * +10 cleared), the rec's +36 cleared and 0x0880ABD4 (rec, obj) (0x10 frame). */
SFA_FUNC(0883B0D0, next_then_abd4) {
    c->r[29] -= 0x10;
    c->r[6] = ARG(1);
    c->r[7] = (uint32_t)S8(ARG(0) + 93);
    c->r[5] = ARG(0);
    *W(c->r[29]) = c->r[31];
    ARG(0) = c->r[6];
    if (c->r[7] == 0) {
        c->r[6] = 0x092E88A0u;
        *B(0x092E88A0u + 123) = 0;
        c->r[6] = *H(c->r[5] + 8);
        *H(c->r[5] + 10) = 0;
        c->r[6] += 1;
        *H(c->r[5] + 8) = (uint16_t)c->r[6];
        *B(ARG(0) + 36) = 0;
        c->r[31] = 0x0883B110u; f_0880ABD4(c);
    }
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* 0x08822EAC (0x80, 4); its answer's +84 the half-word for the byte at 0x08B01F61 in the table at
 * 0x08A11F80; then 0x08823338 (0x16, 0) (0x20 frame). */
SFA_FUNC(0883B448, eac_80_4_then_3338) {
    c->r[29] -= 0x20;
    ARG(0) = 0x80;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = 4;
    c->r[31] = 0x0883B45Cu; f_08822EAC(c);
    ARG(0) = (uint32_t)S8(0x08B01F61u);
    c->r[5] = 0x08A11F80u;
    ARG(0) = ARG(0) + ARG(0) + c->r[5];
    c->r[5] = *H(ARG(0));
    ARG(0) = 0x16;
    *H(c->r[2] + 84) = (uint16_t)c->r[5];
    c->r[5] = 0;
    c->r[31] = 0x0883B48Cu; f_08823338(c);
    frame_out(c);
}

/* (obj, n): the n-th half-word at 0x09524A98 = the obj's +4, with 0x80 set unless bit 7 of +6 is. */
SFA_FUNC(0883BC78, list_4a98_from_obj) {
    c->r[6] = ARG(0);
    c->r[7] = (uint32_t)S8(c->r[6] + 4);
    c->r[5] = ARG(1) + ARG(1);
    ARG(0) = c->r[5] + 0x09524A98u;
    *H(ARG(0)) = (uint16_t)c->r[7];
    c->r[5] = (uint32_t)S8(c->r[6] + 6) & 0x80;
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S16(ARG(0)) | 0x80;
        *H(ARG(0)) = (uint16_t)c->r[5];
    }
}

/* (a, b): b's +20 = a's +24 without bits 13, 14 and 29..31; b's +28 = how many bits that leaves. */
SFA_FUNC(0883CEC4, mask_and_count) {
    c->r[8] = *W(ARG(0) + 24) & 0x5FFF9FFFu;
    ARG(0) = 0x5FFF9FFFu;
    *W(ARG(1) + 20) = c->r[8];
    c->r[7] = 0;
    c->r[6] = 0;
    ARG(0) = 1;
    c->r[9] = 1;
    for (;;) {
        c->r[9] = c->r[8] & c->r[9];
        if (c->r[9] != 0) c->r[7] += 1;
        c->r[6] += 1;
        int more = (int32_t)c->r[6] < 32;
        c->r[9] = 1u << (c->r[6] & 31);
        if (!more) break;
    }
    *B(ARG(1) + 28) = (uint8_t)c->r[7];
}

/* (obj): +148 = 3, +86 = 0x1D, +84 from the table at 0x08A12A1C by the byte at 0x09517DD0, placed at (0x20, 0x30). */
SFA_FUNC(088405DC, obj_setup_1d) {
    c->r[5] = 3;
    *W(ARG(0) + 148) = 3;
    c->r[6] = 0x1D;
    *H(ARG(0) + 86) = 0x1D;
    c->r[5] = (uint32_t)S8(0x09517DD0u);
    c->r[6] = 0x08A12A1Cu;
    c->r[5] = (uint32_t)S16(c->r[5] + c->r[5] + c->r[6]);
    c->r[6] = 0x20;
    *H(ARG(0) + 84) = (uint16_t)c->r[5];
    c->r[5] = 0x30;
    *H(ARG(0) + 18) = 0x20;
    *H(ARG(0) + 22) = 0x30;
}

/* (obj): 0x08821424 when the half-word at 0x0951CE2A is 2, the byte at 0x0951CE44 at least 7 and the
 * byte at 0x0951CE42 at least 2 (0x20 frame). */
SFA_FUNC(08841C18, f1424_if_ce28) {
    c->r[29] -= 0x20;
    c->r[5] = 0x0951CE28u;
    c->r[7] = *H(0x0951CE2Au);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[7] == c->r[6]) {
        c->r[6] = (int32_t)S8(0x0951CE28u + 28) < 7;
        if (c->r[6] == 0) {
            c->r[5] = (int32_t)S8(0x0951CE28u + 26) < 2;
            if (c->r[5] == 0) { c->r[31] = 0x08841C60u; f_08821424(c); }
        }
    }
    frame_out(c);
}

/* (obj, rec): unless the rec's +2 is below the obj's +o, +5 one up and 0x089D8C40 (obj, 0); else
 * 0x08821AA8 (0x20 frame). Four copies. */
static void reached_or_8c40(Cpu *c, int o, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(1) + 2);
    c->r[6] = (uint32_t)S8(ARG(0) + o);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    if (c->r[5] != 0) { c->r[31] = b2; f_08821AA8(c); frame_out(c); return; }
    c->r[6] = *B(ARG(0) + 5) + 1u;
    c->r[5] = 0;
    *B(ARG(0) + 5) = (uint8_t)c->r[6];
    c->r[31] = b1; f_089D8C40(c);
    frame_out(c);
}
SFA_FUNC(089D3ED4, reached_80_8c40_a) { reached_or_8c40(c, 80, 0x089D3F04u, 0x089D3F18u); }
SFA_FUNC(089D526C, reached_80_8c40_b) { reached_or_8c40(c, 80, 0x089D529Cu, 0x089D52B0u); }
SFA_FUNC(089D5528, reached_136_8c40) { reached_or_8c40(c, 136, 0x089D5558u, 0x089D556Cu); }
SFA_FUNC(089D5FE8, reached_80_8c40_c) { reached_or_8c40(c, 80, 0x089D6018u, 0x089D602Cu); }

/* As 0x089D15CC. */
SFA_FUNC(089D511C, unless_below_120_up_b) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 120);
    c->r[5] = (uint32_t)S16(ARG(1) + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 5) + 1u;
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
    }
    c->r[31] = 0x089D5158u; f_08821AA8(c);
    frame_out(c);
}

/* (obj): 0x08821044; when its +100 is below zero, +5 one up and +78 = 2; then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D5820, f1044_falling_up) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089D5834u; f_08821044(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 5) + 1u;
        c->r[5] = 2;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        *B(c->r[16] + 78) = 2;
    }
    ARG(0) = c->r[16];
    c->r[31] = 0x089D585Cu; f_08821AA8(c);
    frame_s0_out(c);
}

/* (obj): thrown its way (+11): x speed 0x28000 (-0x28000 facing), +104 cleared, y speed 0x28000,
 * +108 = -0x4800. */
SFA_FUNC(089D8BF8, obj_thrown_28000) {
    c->r[6] = *B(ARG(0) + 11);
    c->r[5] = 0x28000;
    if (c->r[6] != 0) {
        c->r[6] = 0xFFFD8000u;
        *W(ARG(0) + 96) = 0xFFFD8000u;
    } else {
        *W(ARG(0) + 96) = 0x28000;
    }
    *W(ARG(0) + 104) = 0;
    c->r[6] = 0xFFFFB800u;
    *W(ARG(0) + 100) = 0x28000;
    *W(ARG(0) + 108) = 0xFFFFB800u;
}

/* (obj): y (+20) moved by +100; the two scroll records' x (0x092E8814, 0x0951F95C) moved by +96. */
SFA_FUNC(089DB9D8, scroll_with_obj) {
    c->r[5] = *W(ARG(0) + 20);
    c->r[6] = *W(ARG(0) + 100);
    c->r[7] = *W(ARG(0) + 96);
    *W(ARG(0) + 20) = c->r[5] + c->r[6];
    c->r[6] = *W(0x092E8814u) + c->r[7];
    c->r[8] = 0x09520000u;
    *W(0x092E8814u) = c->r[6];
    c->r[5] = 0x0951F950u;
    c->r[6] = *W(0x0951F95Cu);
    ARG(0) = *W(ARG(0) + 96);
    ARG(0) = c->r[6] + ARG(0);
    *W(0x0951F95Cu) = ARG(0);
}

void f_0880AEA8(Cpu *c); void f_08861724(Cpu *c); void f_0887A10C(Cpu *c); void f_08879C8C(Cpu *c);

/* (obj): the routine for its step (+4) from the table, then 0x0880AEA8 (2, 0x08ACCCB4, 0, 3, 1) (0x30 frame). */
static void steps_then_aea8(Cpu *c, uint32_t table, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x30;
    c->r[6] = table;
    c->r[5] = *W(((uint32_t)*B(ARG(0) + 4) << 2) + table);
    *W(c->r[29] + 32) = c->r[31];
    c->r[31] = b1; rt_call_indirect(c, c->r[5]);
    ARG(0) = 2; c->r[6] = 0; c->r[7] = 3; c->r[8] = 1;
    c->r[5] = 0x08ACCCB4u;
    c->r[31] = b2; f_0880AEA8(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}
SFA_FUNC(088456E4, steps_then_aea8_a) { steps_then_aea8(c, 0x08A13050u, 0x0884570Cu, 0x08845728u); }
SFA_FUNC(08847AE8, steps_then_aea8_b) { steps_then_aea8(c, 0x08A133D0u, 0x08847B10u, 0x08847B2Cu); }

/* (obj): its count at +0x52 one down; when it was out, its step one up and the round's +44 = 4; then
 * 0x088215C4 (0x20 frame). */
SFA_FUNC(08855984, count_52_then_round_44) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x52;
    c->r[6] = (uint32_t)S16(c->r[5]);
    *W(c->r[29] + 16) = c->r[31];
    c->r[7] = c->r[6] - 1;
    *H(c->r[5]) = (uint16_t)c->r[7];
    if (c->r[6] == 0) {
        c->r[5] = *B(ARG(0) + 4) + 1u;
        c->r[6] = 4;
        *B(ARG(0) + 4) = (uint8_t)c->r[5];
        c->r[5] = 0x092E1228u;
        *B(0x092E1228u + 44) = 4;
    }
    c->r[31] = 0x088559C4u; f_088215C4(c);
    frame_out(c);
}

/* (fighter): when bit 7 of its +75 is set, +7 one up, facing (+11) from +697 and 0x0886163C (fighter, 0);
 * else 0x08861848 (0x20 frame). */
static void face_697_by_75_high(Cpu *c, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 0x80;
    if (c->r[5] == 0) { c->r[31] = b2; f_08861848(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 7) + 1u;
    c->r[6] = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *B(ARG(0) + 11) = (uint8_t)c->r[6];
    c->r[5] = 0;
    c->r[31] = b1; f_0886163C(c);
    frame_out(c);
}
SFA_FUNC(0885F1CC, face_697_by_75_a) { face_697_by_75_high(c, 0x0885F200u, 0x0885F214u); }
SFA_FUNC(0885F564, face_697_by_75_b) { face_697_by_75_high(c, 0x0885F598u, 0x0885F5ACu); }

/* (fighter): its count at +82 one down; while running 0x08861848, when out +7 one up and
 * 0x08861724 (fighter, 0x19) (0x20 frame). */
static void count_82_or_up_19(Cpu *c, uint32_t b_up, uint32_t b_run) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if (c->r[5] != 0) { c->r[31] = b_run; f_08861848(c); frame_out(c); return; }
    c->r[6] = *B(ARG(0) + 7) + 1u;
    c->r[5] = 0x19;
    *B(ARG(0) + 7) = (uint8_t)c->r[6];
    c->r[31] = b_up; f_08861724(c);
    frame_out(c);
}
SFA_FUNC(0885F9C0, count_82_or_up_19_a) { count_82_or_up_19(c, 0x0885FA08u, 0x0885F9E8u); }
SFA_FUNC(0885FDC8, count_82_or_up_19_b) { count_82_or_up_19(c, 0x0885FE10u, 0x0885FDF0u); }

/* (fighter): unless the round's byte +151 (0x092E12BF) is clear, +7 one up and 0x088616EC (fighter, 0);
 * else 0x08861848 (0x20 frame). */
SFA_FUNC(08860CD4, up_if_round_151) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(0x092E1228u + 151);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = c->r[5] < 1u;
    if ((int32_t)c->r[5] > 0) { c->r[31] = 0x08860D1Cu; f_08861848(c); frame_out(c); return; }
    c->r[6] = *B(ARG(0) + 7) + 1u;
    c->r[5] = 0;
    *B(ARG(0) + 7) = (uint8_t)c->r[6];
    c->r[31] = 0x08860D08u; f_088616EC(c);
    frame_out(c);
}

/* (fighter): from its buttons (+752): 1 when `held` and 0x40 are set, or when `dir` and 0x200 are; else 0. */
static void buttons_752(Cpu *c, uint32_t held, uint32_t dir) {
    ARG(0) = *H(ARG(0) + 752);
    c->r[5] = ARG(0) & held;
    if (c->r[5] != 0) {
        c->r[5] = ARG(0) & 0x40;
        if (c->r[5] != 0) { c->r[2] = 1; return; }
    }
    c->r[5] = ARG(0) & dir;
    c->r[2] = 0;
    if (c->r[5] == 0) return;
    ARG(0) &= 0x200;
    if (ARG(0) != 0) c->r[2] = 1;
}
SFA_FUNC(0886A144, buttons_80_10) { buttons_752(c, 0x80, 0x10); }
SFA_FUNC(0886A194, buttons_100_20) { buttons_752(c, 0x100, 0x20); }

/* (fighter, side): unless its +657 is that side, 0x0880AEA8 (0, its record's +132 + 32 x +376, 0, +13, 1) (0x30 frame). */
SFA_FUNC(0886F58C, aea8_by_376_unless_side) {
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
        c->r[5] += ARG(0);
        ARG(0) = 0; c->r[6] = 0; c->r[8] = 1;
        c->r[31] = 0x0886F5CCu; f_0880AEA8(c);
    }
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (fighter, x): 0x08879C8C or 0x0887A10C (fighter, x) by its byte +o (0x20 frame). Three copies. */
static void a10c_or_c8c(Cpu *c, int o, int c8c_when_set, uint32_t b_a10c, uint32_t b_c8c) {
    c->r[29] -= 0x20;
    c->r[6] = ARG(1);
    c->r[7] = (uint32_t)S8(ARG(0) + o);
    c->r[5] = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[6];
    int c8c = (c->r[7] != 0) == c8c_when_set;
    c->r[6] = ARG(0);
    ARG(0) = c->r[5];
    c->r[5] = c->r[6];
    if (c8c) { c->r[31] = b_c8c; f_08879C8C(c); }
    else { c->r[31] = b_a10c; f_0887A10C(c); }
    frame_out(c);
}
SFA_FUNC(08879814, a10c_or_c8c_by_123) { a10c_or_c8c(c, 123, 0, 0x08879840u, 0x0887985Cu); }
SFA_FUNC(08879868, a10c_or_c8c_by_386) { a10c_or_c8c(c, 386, 1, 0x08879894u, 0x088798B0u); }
SFA_FUNC(08879AC8, a10c_or_c8c_by_251) { a10c_or_c8c(c, 251, 0, 0x08879AF4u, 0x08879B10u); }

void f_0887CB3C(Cpu *c); void f_0887D348(Cpu *c); void f_088A0594(Cpu *c); void f_088B90E4(Cpu *c);
void f_088B9790(Cpu *c); void f_088DD380(Cpu *c);

/* The end of a routine with the fighter in s0 (s0..s2 kept, 0x20 frame): +270, +244, +778, +125,
 * +126 cleared, +543 = 5, facing (+11) from +697, +510 = v0. */
SFA_FUNC(0887B8E4, tail_reset_543) {
    ARG(0) = 0;
    *B(c->r[16] + 270) = 0;
    *W(c->r[16] + 244) = 0;
    *H(c->r[16] + 778) = 0;
    *B(c->r[16] + 126) = 0;
    *B(c->r[16] + 125) = 0;
    ARG(0) = 5;
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 543) = 5;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 510) = (uint8_t)c->r[2];
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): when 0x0887CB3C says so, its partner's (+600) +656 = 4 and 0x0887D348 (fighter, partner,
 * 0x01000800) (0x20 frame). */
SFA_FUNC(0887CDD0, cb3c_then_d348) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 600);
    c->r[31] = 0x0887CDECu; f_0887CB3C(c);
    int no = c->r[2] == 0;
    ARG(0) = 4;
    if (!no) {
        *B(c->r[17] + 656) = 4;
        c->r[6] = 0x01000800u;
        ARG(0) = c->r[16];
        c->r[5] = c->r[17];
        c->r[31] = 0x0887CE0Cu; f_0887D348(c);
    }
    tail_s0_s1(c);
}

/* (obj): its count at +0x52 (a byte) one down; when below zero, +5 one up and the count back to 7;
 * then 0x088219B0 (0x20 frame). */
SFA_FUNC(0887F5E8, count_52_up_7) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x52;
    c->r[6] = (uint32_t)S8(c->r[5]) - 1;
    *B(c->r[5]) = (uint8_t)c->r[6];
    c->r[6] &= 0x80;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] != 0) {
        c->r[6] = *B(ARG(0) + 5) + 1u;
        c->r[7] = 7;
        *B(ARG(0) + 5) = (uint8_t)c->r[6];
        *B(c->r[5]) = 7;
    }
    c->r[31] = 0x0887F628u; f_088219B0(c);
    frame_out(c);
}

/* (obj): 0x08821424 when the game's +6 (0x08E75916) is set, its +8 is 1 and the byte at 0x09525DCD
 * is at least 2 (0x20 frame). */
SFA_FUNC(08884CE0, f1424_if_round_1) {
    c->r[29] -= 0x20;
    c->r[5] = 0x08E75910u;
    c->r[6] = *H(0x08E75916u);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] != 0) {
        c->r[5] = *H(0x08E75918u);
        c->r[6] = 1;
        int other = c->r[5] != c->r[6];
        c->r[5] = 0x09520000u;
        if (!other) {
            c->r[5] = (int32_t)S8(0x09525DCDu) < 2;
            if (c->r[5] == 0) { c->r[31] = 0x08884D28u; f_08821424(c); }
        }
    }
    frame_out(c);
}

/* (obj, src): the next step, +148 cleared, +86 = 8, +14, +15, +38 from the src, +36 cleared, then
 * 0x088A0594 (0x20 frame). */
SFA_FUNC(0889FDC4, next_from_src_then_0594) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 4) + 1u;
    *B(ARG(0) + 4) = (uint8_t)c->r[6];
    c->r[7] = 8;
    *W(ARG(0) + 148) = 0;
    *H(ARG(0) + 86) = 8;
    c->r[6] = *B(ARG(1) + 14); *B(ARG(0) + 14) = (uint8_t)c->r[6];
    c->r[6] = *B(ARG(1) + 15); *B(ARG(0) + 15) = (uint8_t)c->r[6];
    c->r[5] = (uint32_t)S16(ARG(1) + 38);
    *H(ARG(0) + 36) = 0;
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 38) = (uint16_t)c->r[5];
    c->r[31] = 0x0889FE04u; f_088A0594(c);
    frame_out(c);
}

/* (fighter, n): for n below 3 the second fighter (0x092E4338), for n 3 the third (0x092E47D0): when
 * it is that one, +439 = 1 and +386 cleared. */
SFA_FUNC(088A2CFC, fighter_439_by_slot) {
    c->r[6] = (int32_t)ARG(1) < 3;
    c->r[5] = (int32_t)ARG(1) < 4;
    if (c->r[6] != 0) c->r[5] = 0x092E4338u;
    else {
        int three = c->r[5] != 0;
        c->r[5] = 0x092E0000u;
        if (!three) return;
        c->r[5] = 0x092E47D0u;
    }
    int other = ARG(0) != c->r[5];
    c->r[5] = 1;
    if (other) return;
    *B(ARG(0) + 439) = 1;
    *B(ARG(0) + 386) = 0;
}

/* (obj, n, k): +136 = k when n is below 18; +12, +24 cleared, +14 = 0x180, +26 = 0xF0; +55 and +56 = 7
 * when n is 0x11. */
SFA_FUNC(088B2C40, obj_setup_by_n) {
    c->r[7] = (int32_t)ARG(1) < 18;
    if (c->r[7] != 0) *B(ARG(0) + 136) = (uint8_t)ARG(2);
    *H(ARG(0) + 12) = 0;
    c->r[6] = 0x180;
    *H(ARG(0) + 24) = 0;
    c->r[7] = 0xF0;
    *H(ARG(0) + 14) = 0x180;
    c->r[6] = 0x11;
    *H(ARG(0) + 26) = 0xF0;
    if (ARG(1) != c->r[6]) return;
    c->r[5] = 7;
    *B(ARG(0) + 56) = 7;
    *B(ARG(0) + 55) = 7;
}

/* The end of a routine (s0..s5 kept, 0x40 frame): 0x088B90E4 (s0, s2, s1), 0x088B9790 (s0, s1), then
 * s1's +6 one up. */
SFA_FUNC(088BA19C, tail_90e4_9790) {
    ARG(0) = c->r[16]; c->r[5] = c->r[18]; c->r[6] = c->r[17];
    c->r[31] = 0x088BA1ACu; f_088B90E4(c);
    ARG(0) = c->r[16]; c->r[5] = c->r[17];
    c->r[31] = 0x088BA208u; f_088B9790(c);
    ARG(0) = (uint32_t)S16(c->r[17] + 6) + 1;
    *H(c->r[17] + 6) = (uint16_t)ARG(0);
    for (int k = 0; k < 6; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 56);
    c->r[29] += 0x40;
}

/* (obj): the next step, and the twelve half-words at 0x08B02E4C cleared. */
SFA_FUNC(088C319C, next_clear_2e4c) {
    c->r[5] = *B(ARG(0) + 4) + 1u;
    c->r[6] = 0x08B00000u;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    ARG(0) = 0x08B02E4Cu;
    for (int o = 22; o >= 0; o -= 2) *H(0x08B02E4Cu + o) = 0;
}

/* Whether the bytes at 0x095239AA and 0x095239AB are both clear, looked at when the game's +114
 * (0x08E75982) is 12 or the byte at 0x095239A2 is set; else 0. */
SFA_FUNC(088D7C90, mode_3980_both_clear) {
    c->r[6] = (uint32_t)S8(0x08E75982u);
    c->r[2] = 0;
    c->r[5] = 0xC;
    ARG(0) = 0x09523980u;
    if (c->r[6] != c->r[5]) {
        c->r[5] = *B(0x095239A2u);
        if (c->r[5] == 0) return;
    }
    c->r[5] = *B(0x095239AAu);
    if (c->r[5] != 0) return;
    ARG(0) = *B(0x095239ABu);
    if (ARG(0) != 0) return;
    c->r[2] = 1;
}

/* (a0, word): what 0x088DD380 answers, when any, gets the word's bytes 0 and 2 at +2, +3, and 0x438 at +0 (0x20 frame). */
SFA_FUNC(088E4114, dd380_set_438) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(1);
    c->r[31] = 0x088E4128u; f_088DD380(c);
    c->r[5] = c->r[2];
    ARG(0) = *W(c->r[16]);
    if (c->r[5] != 0) {
        c->r[6] = ARG(0) & 0xFF;
        ARG(0) >>= 16;
        *B(c->r[5] + 2) = (uint8_t)c->r[6];
        ARG(0) &= 0xFF;
        c->r[6] = 0x438;
        *B(c->r[5] + 3) = (uint8_t)ARG(0);
        *H(c->r[5]) = 0x438;
    }
    frame_s0_out(c);
}

/* (fighter): step 4 on its floor (y +20 from +132), +73 and +235 cleared, 0x0887C614, then 0x0886163C
 * (fighter, 0x11) (0x20 frame). */
SFA_FUNC(088EFEF0, land_step_4_then_163c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = 4;
    *B(c->r[16] + 7) = 4;
    ARG(0) <<= 16;
    *W(c->r[16] + 20) = ARG(0);
    *B(c->r[16] + 73) = 0;
    *B(c->r[16] + 235) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x088EFF24u; f_0887C614(c);
    ARG(0) = c->r[16]; c->r[5] = 0x11; c->r[31] = 0x088EFF30u; f_0886163C(c);
    frame_s0_out(c);
}

/* (fighter): +262 = 1, step 1, +644 = 2, +20 cleared, +73 = 1, x speed (+96) 0x40000 its way (+11),
 * then 0x088616EC (fighter, 0x2D) (0x20 frame). */
SFA_FUNC(088F4AF4, dash_40000) {
    c->r[29] -= 0x20;
    c->r[5] = 1;
    *B(ARG(0) + 262) = 1;
    c->r[6] = 2;
    *B(ARG(0) + 7) = 1;
    *B(ARG(0) + 644) = 2;
    *H(ARG(0) + 20) = 0;
    *B(ARG(0) + 73) = 1;
    c->r[6] = *B(ARG(0) + 11);
    c->r[5] = 0xFFFC0000u;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] != 0) c->r[5] = 0x40000;
    *W(ARG(0) + 96) = c->r[5];
    c->r[5] = 0x2D;
    c->r[31] = 0x088F4B34u; f_088616EC(c);
    frame_out(c);
}

/* (fighter): its count at +82 one down; when below zero, +6 = 3, +10 = 0xFF, +82 = 14, +0x339 = 2 and +78 cleared. */
static void count_82_then_6_3_leaf(Cpu *c) {
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    int running = (int32_t)c->r[5] >= 0;
    c->r[5] = 3;
    if (running) return;
    c->r[6] = 0xFF;
    *B(ARG(0) + 6) = 3;
    c->r[5] = 0xE;
    *B(ARG(0) + 10) = 0xFF;
    *H(ARG(0) + 82) = 0xE;
    c->r[5] = 2;
    c->r[6] = ARG(0) + 0x334;
    *B(c->r[6] + 5) = 2;
    *B(ARG(0) + 78) = 0;
}
SFA_FUNC(088F6714, count_82_then_6_3) { count_82_then_6_3_leaf(c); }

void f_08837098(Cpu *c); void f_0887D144(Cpu *c); void f_0886AE04(Cpu *c); void f_0882324C(Cpu *c);
void f_08908BA8(Cpu *c); void f_0882E264(Cpu *c);

/* (fighter): +262 = 1, step 1, 0x0886CA2C (fighter, 3), 0x08837098, +644 = 2, then 0x088616EC
 * (fighter, 0x1C) (0x20 frame). */
static void step_1_ca2c_3_644_at(Cpu *c, uint32_t b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 7) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 3;
    c->r[31] = b; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = b + 8; f_08837098(c);
    ARG(0) = 2;
    *B(c->r[16] + 644) = 2;
    ARG(0) = c->r[16]; c->r[5] = 0x1C; c->r[31] = b + 0x1C; f_088616EC(c);
    frame_s0_out(c);
}
SFA_FUNC(088F8B68, step_1_ca2c_3_644) { step_1_ca2c_3_644_at(c, 0x088F8B90u); }

/* (fighter): +502 = 1, step 1, 0x0887D144, 0x0886D468, 0x088370D8, then 0x088616EC (fighter, 0x21 + +194) (0x20 frame). */
static void step_1_502_four_calls_at(Cpu *c, uint32_t b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 502) = 1;
    *B(c->r[16] + 7) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[31] = b + 8; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = b + 0x10; f_088370D8(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x21) & 0xFFFF;
    c->r[31] = b + 0x24; f_088616EC(c);
    frame_s0_out(c);
}
SFA_FUNC(088F97D4, step_1_502_four_calls) { step_1_502_four_calls_at(c, 0x088F97F8u); }

/* (fighter): step 2 when 0x0886AE04 (fighter, 0x5C) says so, else step 1 and 0x088616EC (fighter, 3) (0x20 frame). */
static void ae04_step_2_or_1_at(Cpu *c, uint32_t b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0x5C;
    c->r[31] = b; f_0886AE04(c);
    int yes = c->r[2] != 0;
    ARG(0) = 2;
    if (yes) *B(c->r[16] + 7) = 2;
    else {
        ARG(0) = 1;
        *B(c->r[16] + 7) = 1;
        ARG(0) = c->r[16]; c->r[5] = 3; c->r[31] = b + 0x1C; f_088616EC(c);
    }
    frame_s0_out(c);
}
SFA_FUNC(088FB8F0, ae04_step_2_or_1) { ae04_step_2_or_1_at(c, 0x088FB908u); }

/* (obj, rec): the obj let go of in the rec's four slots (+40..+52), then 0x0882324C (0x20 frame). */
SFA_FUNC(089051A4, let_go_of_four_slots) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    for (int o = 40; o <= 52; o += 4) {
        c->r[6] = *W(ARG(1) + o);
        if (c->r[6] == ARG(0)) *W(ARG(1) + o) = 0;
    }
    c->r[31] = 0x089051E4u; f_0882324C(c);
    frame_out(c);
}

/* (fighter): when 0x08908BA8 answers below zero, +77 cleared and +7 one up; then 0x08861848 unless
 * its +77 is below zero (0x20 frame). */
SFA_FUNC(089058EC, f8ba8_then_unless_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08905900u; f_08908BA8(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x0890592Cu; f_08861848(c); }
    frame_s0_out(c);
}

/* (fighter): +7 one up, +262 = 1, its count at +254 one down unless +80 is set, +696 and +235 cleared,
 * then 0x088616EC (fighter, k) (0x20 frame). Two copies. */
static void up_count_254_then(Cpu *c, uint32_t k, uint32_t back) {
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
    *B(ARG(0) + 696) = 0;
    *B(ARG(0) + 235) = 0;
    c->r[5] = k;
    c->r[31] = back; f_088616EC(c);
    frame_out(c);
}
SFA_FUNC(08907AC8, up_count_254_1b) { up_count_254_then(c, 0x1B, 0x08907B08u); }
SFA_FUNC(08911D34, up_count_254_1a) { up_count_254_then(c, 0x1A, 0x08911D74u); }

/* (fighter): step 3, +696 = 1; the half-word at 0x08B03F98 = 0xE (0x34 when bit 7 of +386 is set),
 * then 0x088616EC (fighter, it) (0x20 frame). */
SFA_FUNC(0891112C, step_3_with_3f98) {
    c->r[29] -= 0x20;
    c->r[5] = 3;
    c->r[6] = 1;
    *B(ARG(0) + 7) = 3;
    *B(ARG(0) + 696) = 1;
    c->r[6] = 0xE;
    c->r[5] = 0x08B00000u;
    *H(0x08B03F98u) = 0xE;
    c->r[6] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] &= 0x80;
    int clear = c->r[6] == 0;
    c->r[6] = 0x34;
    if (!clear) *H(0x08B03F98u) = 0x34;
    c->r[5] = *H(0x08B03F98u);
    c->r[31] = 0x0891116Cu; f_088616EC(c);
    frame_out(c);
}

/* (obj): 0x0882E264 on the word for its count (+82, one down when running) from the list at 0x08A5AEF8 (0x20 frame). */
SFA_FUNC(089125F8, e264_by_count_82) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = 0x08A60000u;
    if (c->r[6] == 0) {
        ARG(0) = *W(0x08A5AEF8u);
        c->r[31] = 0x08912614u; f_0882E264(c);
        frame_out(c);
        return;
    }
    c->r[6] -= 1;
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    ARG(0) = (uint32_t)S16(ARG(0) + 82);
    c->r[5] = 0x08A5AEF8u;
    ARG(0) = *W((ARG(0) << 2) + c->r[5]);
    c->r[31] = 0x08912640u; f_0882E264(c);
    frame_out(c);
}

/* (fighter): when its +77 is set, step 4 and 0x0886B144 (fighter, 0x5C); then 0x08861848 (0x20 frame). */
SFA_FUNC(08912BF4, if_77_step_4_5c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08912C14u; f_08861848(c);
    } else {
        ARG(0) = 4;
        *B(c->r[16] + 7) = 4;
        ARG(0) = c->r[16]; c->r[5] = 0x5C; c->r[31] = 0x08912C30u; f_0886B144(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08912C38u; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): when bit 7 of its +75 is set, +7 one up, turned round (+11) and 0x088616EC (fighter, 0x1F);
 * else 0x08861848 (0x20 frame). */
SFA_FUNC(08915C90, turn_up_by_75_high) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 0x80;
    if (c->r[5] == 0) { c->r[31] = 0x08915CB0u; f_08861848(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 7);
    c->r[6] = *B(ARG(0) + 11);
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = c->r[6] ^ 1;
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
    c->r[5] = 0x1F;
    c->r[31] = 0x08915CD8u; f_088616EC(c);
    frame_out(c);
}

/* (obj): placed on its owner (+88: x +18, y +22); its step one up when +75 is below zero; then 0x088219B0 (0x20 frame). */
SFA_FUNC(0891E6D0, on_owner_step_by_75) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0);
    ARG(0) = *W(c->r[5] + 88);
    c->r[6] = (uint32_t)S16(ARG(0) + 18);
    c->r[7] = (uint32_t)S8(c->r[5] + 75);
    *H(c->r[5] + 18) = (uint16_t)c->r[6];
    c->r[6] = (uint32_t)S16(ARG(0) + 22);
    ARG(0) = c->r[5];
    *W(c->r[29] + 16) = c->r[31];
    *H(c->r[5] + 22) = (uint16_t)c->r[6];
    if ((int32_t)c->r[7] < 0) {
        c->r[5] = *B(ARG(0) + 4) + 1u;
        *B(ARG(0) + 4) = (uint8_t)c->r[5];
    }
    c->r[31] = 0x0891E710u; f_088219B0(c);
    frame_out(c);
}

/* (fighter): unless +373 is set, when the stick (low two bits of +290) is pushed, x (+16) moved
 * 0x40000 forward (bit 1) or back, the other way when facing (+11). */
SFA_FUNC(08922BC0, fighter_walk_by_stick) {
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    if (c->r[5] != 0) return;
    c->r[5] = *H(ARG(0) + 290);
    c->r[6] = c->r[5] & 3;
    int none = c->r[6] == 0;
    c->r[6] = c->r[5] & 2;
    if (none) return;
    c->r[5] = c->r[6] == 0 ? 0x40000 : 0xFFFC0000u;
    c->r[7] = *B(ARG(0) + 11);
    c->r[6] = c->r[7] != 0 ? 0 - c->r[5] : c->r[5];
    c->r[5] = *W(ARG(0) + 16) + c->r[6];
    *W(ARG(0) + 16) = c->r[5];
}

/* (fighter): when 0x08862004 says so, y (+22) its floor (+132), 0x0887C614, +73 and +20 cleared and
 * 0x0886469C; else 0x08861848 (0x20 frame). */
SFA_FUNC(08923740, land_c614_if_62004) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08923754u; f_08862004(c);
    if (c->r[2] != 0) {
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) = c->r[16];
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        c->r[31] = 0x08923778u; f_0887C614(c);
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 20) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x08923788u; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x08923764u; f_08861848(c);
    }
    frame_s0_out(c);
}

void f_0882196C(Cpu *c); void f_0893B460(Cpu *c); void f_0893E0B0(Cpu *c); void f_0887C408(Cpu *c);
void f_0886E3CC(Cpu *c); void f_0887E560(Cpu *c);

/* (a, b, c, d): 1 when the +237 of a, b and c and the round's +78 add up to something (as a byte) and
 * d's +237 is clear; else 0. */
SFA_FUNC(08924070, four_237_check) {
    ARG(0) = (uint32_t)S8(ARG(0) + 237);
    c->r[5] = (uint32_t)S8(ARG(1) + 237);
    c->r[6] = (uint32_t)S8(ARG(2) + 237);
    ARG(0) += c->r[5];
    c->r[5] = (uint32_t)S8(0x092E1228u + 78);
    ARG(0) = ARG(0) + c->r[6] + c->r[5];
    ARG(0) = (uint32_t)(int32_t)(int8_t)ARG(0);
    if (ARG(0) == 0) { c->r[2] = 0; return; }
    ARG(0) = (uint32_t)S8(ARG(3) + 237);
    c->r[2] = ARG(0) != 0 ? 0 : 1;
}

/* (fighter): +7 one up, +262 = 1, its count at +254 one down unless +80 is set, +235 and +696
 * cleared, then 0x088616EC (fighter, k) (0x20 frame). */
static void up_count_254_235_then(Cpu *c, uint32_t k, uint32_t back) {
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
    *B(ARG(0) + 696) = 0;
    c->r[5] = k;
    c->r[31] = back; f_088616EC(c);
    frame_out(c);
}
SFA_FUNC(08927DE4, up_count_254_19) { up_count_254_235_then(c, 0x19, 0x08927E24u); }
SFA_FUNC(0893F708, up_count_254_9) { up_count_254_235_then(c, 9, 0x0893F748u); }

/* (fighter): step 0, facing (+11) from +697, +196 = 4, +197 = 1 when +696 is set (else cleared), then
 * 0x0886163C (fighter, 0xD when it is, else 0xA) (0x20 frame). */
SFA_FUNC(0892E198, restart_196_4) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 7) = 0;
    c->r[6] = 4;
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
    *B(ARG(0) + 196) = 4;
    *B(ARG(0) + 197) = 0;
    c->r[6] = (uint32_t)S8(ARG(0) + 696);
    *W(c->r[29] + 16) = c->r[31];
    int clear = c->r[6] == 0;
    c->r[5] = 0xA;
    if (!clear) { c->r[6] = 1; c->r[5] = 0xD; *B(ARG(0) + 197) = 1; }
    c->r[5] &= 0xFFFF;
    c->r[31] = 0x0892E1D8u; f_0886163C(c);
    frame_out(c);
}

/* (obj): +14 from its owner (+88), thrown up (speeds 0, 0x60000, 0, -0xA000), then 0x0882196C (obj,
 * the word at 0x08A6F198) (0x20 frame). */
SFA_FUNC(0893ABE8, thrown_up_picture) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    c->r[5] = *B(c->r[5] + 14);
    *W(ARG(0) + 104) = 0;
    *B(ARG(0) + 14) = (uint8_t)c->r[5];
    c->r[6] = 0x60000;
    *W(ARG(0) + 96) = 0;
    *W(ARG(0) + 100) = 0x60000;
    c->r[5] = 0xFFFF6000u;
    *W(ARG(0) + 108) = 0xFFFF6000u;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(0x08A6F198u);
    c->r[31] = 0x0893AC28u; f_0882196C(c);
    frame_out(c);
}

/* (obj): when its owner's (+88) +75 is below zero, +5 one up, +78 two up and 0x0893B460; else
 * 0x088219B0 (0x20 frame). */
SFA_FUNC(0893AF50, by_owner_75_b460) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    c->r[5] = (uint32_t)S8(c->r[5] + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x0893AF98u; f_088219B0(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = (uint32_t)S8(ARG(0) + 78);
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[5] = c->r[6] + 2;
    *B(ARG(0) + 78) = (uint8_t)c->r[5];
    c->r[31] = 0x0893AF84u; f_0893B460(c);
    frame_out(c);
}

/* (fighter): 0x08861848 and 0x0893E0B0; when +75 is below zero, steps 1, 1, 2, 0 and +73 cleared (0x20 frame). */
SFA_FUNC(0893EBC8, two_then_steps_by_75) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0893EBDCu; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0893EBE4u; f_0893E0B0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    int ahead = (int32_t)ARG(0) >= 0;
    ARG(0) = 1;
    if (!ahead) {
        *B(c->r[16] + 4) = 1;
        c->r[5] = 2;
        *B(c->r[16] + 5) = 1;
        *B(c->r[16] + 6) = 2;
        *B(c->r[16] + 7) = 0;
        *B(c->r[16] + 73) = 0;
    }
    frame_s0_out(c);
}

/* (obj): y (+20) moved by +100, +100 sped by +108; on reaching its floor (+132, compared unsigned)
 * it is set there (+22, +20 cleared). */
SFA_FUNC(0893F894, obj_fall_to_floor) {
    c->r[5] = *W(ARG(0) + 20);
    c->r[6] = *W(ARG(0) + 100);
    c->r[7] = *W(ARG(0) + 108);
    *W(ARG(0) + 20) = c->r[5] + c->r[6];
    c->r[5] = (uint32_t)S16(ARG(0) + 132);
    c->r[6] += c->r[7];
    c->r[7] = (uint32_t)S16(ARG(0) + 22);
    *W(ARG(0) + 100) = c->r[6];
    c->r[6] = c->r[5] & 0xFFFF;
    c->r[7] &= 0xFFFF;
    c->r[6] = (int32_t)c->r[6] < (int32_t)c->r[7];
    if (c->r[6] != 0) return;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    *H(ARG(0) + 20) = 0;
}

/* (fighter, n): 0x08861674 (fighter, n + 0x12, 0x18 when +78 is set, 3 more when +193 is) (0x20 frame). */
SFA_FUNC(08942FDC, f61674_by_78_193) {
    c->r[29] -= 0x20;
    c->r[6] = ARG(1) & 0xFF;
    c->r[7] = (uint32_t)S8(ARG(0) + 78);
    c->r[5] = 0x12;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[7] != 0) c->r[5] = 0x18;
    c->r[7] = (uint32_t)S8(ARG(0) + 193);
    if (c->r[7] == 0) c->r[5] += c->r[6];
    else c->r[5] = (uint32_t)(int32_t)(int16_t)(c->r[5] + 3) + c->r[6];
    c->r[5] &= 0xFFFF;
    c->r[31] = 0x0894301Cu; f_08861674(c);
    frame_out(c);
}

/* (fighter): when +75 is below zero, its owner's (+92) +543 = 5, it turns round (+11) and 0x08864740;
 * else 0x08861848 (0x20 frame). */
SFA_FUNC(08945A1C, turn_4740_by_75) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int ahead = (int32_t)c->r[5] >= 0;
    c->r[5] = ARG(0);
    if (ahead) { c->r[31] = 0x08945A64u; f_08861848(c); frame_out(c); return; }
    ARG(0) = *W(c->r[5] + 92);
    c->r[6] = 5;
    *B(ARG(0) + 543) = 5;
    c->r[6] = *B(c->r[5] + 11) ^ 1u;
    ARG(0) = c->r[5];
    *B(c->r[5] + 11) = (uint8_t)c->r[6];
    c->r[31] = 0x08945A50u; f_08864740(c);
    frame_out(c);
}

/* The end of a routine with the fighter in s0 (s0..s2 kept, 0x20 frame): 0x0887C408 (s0, +337, the
 * half-word at 0x08A749F4), 0x0886E3CC (8, 0x10) on it and its owner (+92), then 0x0887E560. */
SFA_FUNC(0894601C, tail_c408_e3cc_e560) {
    ARG(0) = 0x08A749E4u;
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    c->r[6] = *H(0x08A749F4u);
    ARG(0) = c->r[16]; c->r[31] = 0x08946034u; f_0887C408(c);
    ARG(0) = c->r[16]; c->r[5] = 8; c->r[6] = 0x10; c->r[31] = 0x08946044u; f_0886E3CC(c);
    ARG(0) = *W(c->r[16] + 92); c->r[5] = 8; c->r[6] = 0x10; c->r[31] = 0x08946054u; f_0886E3CC(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0894605Cu; f_0887E560(c);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): step 4, 0x0886CA2C (fighter, 3), +240 = 100, +824 and +82 cleared, then 0x088616EC (fighter, 0) (0x20 frame). */
SFA_FUNC(0894679C, step_4_240_100) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 4;
    *B(c->r[16] + 7) = 4;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 3;
    c->r[31] = 0x089467C0u; f_0886CA2C(c);
    ARG(0) = 0x64;
    *H(c->r[16] + 240) = 0x64;
    *W(c->r[16] + 824) = 0;
    *H(c->r[16] + 82) = 0;
    ARG(0) = c->r[16]; c->r[5] = 0; c->r[31] = 0x089467DCu; f_088616EC(c);
    frame_s0_out(c);
}

/* (obj): when +75 is below zero, its count at +82 one down and +5 = 4 when that is below zero; then
 * 0x088219B0 and 0x088215C4 (0x20 frame). */
SFA_FUNC(08948620, count_82_by_75_then_two) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 82);
        int running = (int32_t)ARG(0) >= 0;
        ARG(0) = 4;
        if (!running) *B(c->r[16] + 5) = 4;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0894865Cu; f_088219B0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08948664u; f_088215C4(c);
    frame_s0_out(c);
}

/* (fighter): +7 one up, 0x0886D468, 0x088370D8, 0x0887D144, then 0x088616EC (fighter, 0x4C + twice +194) (0x20 frame). */
SFA_FUNC(0894AF14, up_three_calls_4c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7) + 1u;
    *W(c->r[29] + 20) = c->r[31];
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[31] = 0x0894AF34u; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0894AF3Cu; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0894AF44u; f_0887D144(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194) << 1;
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x4C) & 0xFFFF;
    c->r[31] = 0x0894AF5Cu; f_088616EC(c);
    frame_s0_out(c);
}

void f_0896F5F8(Cpu *c); void f_08978890(Cpu *c);

/* (obj, rec): the obj let go of in the rec's four slots (+40..+52), then 0x0882324C (0x20 frame). */
SFA_FUNC(08952738, let_go_of_four_slots_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    for (int o = 40; o <= 52; o += 4) {
        c->r[6] = *W(ARG(1) + o);
        if (c->r[6] == ARG(0)) *W(ARG(1) + o) = 0;
    }
    c->r[31] = 0x08952778u; f_0882324C(c);
    frame_out(c);
}

/* (fighter): with +373 set, its +100 to a whole pixel and whether its owner's (+92) +73 is set; else
 * whether its buttons (+752) have one of 0x380 and none of 0x70. */
SFA_FUNC(08959E34, fighter_ready_by_373) {
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    if (c->r[5] != 0) {
        c->r[5] = *W(ARG(0) + 100);
        c->r[6] = 0xFFFFFF00u;
        c->r[5] &= c->r[6];
        c->r[6] = *W(ARG(0) + 92);
        *W(ARG(0) + 100) = c->r[5];
        ARG(0) = (uint32_t)S8(c->r[6] + 73);
        c->r[2] = ARG(0) != 0;
        return;
    }
    ARG(0) = *H(ARG(0) + 752);
    c->r[5] = ARG(0) & 0x70;
    ARG(0) &= 0x380;
    if (c->r[5] != 0 || ARG(0) == 0) { c->r[2] = 0; return; }
    c->r[2] = 1;
}

/* (obj): when its owner's (+88) +77 is below zero and the owner is within 0xB0 behind to 0xB0 ahead
 * of it in x (+18), +5 one up. */
static void up_if_owner_near_leaf(Cpu *c) {
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = (uint32_t)S8(c->r[5] + 77);
    if ((int32_t)c->r[6] >= 0) return;
    c->r[5] = (uint32_t)S16(c->r[5] + 18);
    c->r[6] = (uint32_t)S16(ARG(0) + 18);
    c->r[5] = (uint32_t)(int32_t)(int16_t)(c->r[5] - c->r[6] + 0xB0) & 0xFFFF;
    c->r[5] = (int32_t)c->r[5] < 353;
    if (c->r[5] == 0) return;
    c->r[5] = *B(ARG(0) + 5) + 1u;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
}
SFA_FUNC(0895ADDC, up_if_owner_near) { up_if_owner_near_leaf(c); }

/* (fighter): 0 unless +73 is set and +78 above zero; then whether its y (+22) is at least its floor
 * (+132) plus 0x40 (0x58 while +100 is below zero). */
SFA_FUNC(0895CDE0, at_or_above_floor_by) {
    c->r[5] = (uint32_t)S8(ARG(0) + 73);
    if (c->r[5] == 0) { c->r[2] = 0; return; }
    c->r[5] = (uint32_t)S8(ARG(0) + 78);
    if ((int32_t)c->r[5] <= 0) { c->r[2] = 0; return; }
    c->r[6] = *W(ARG(0) + 100);
    c->r[5] = (int32_t)c->r[6] < 0 ? 0x58 : 0x40;
    c->r[6] = (uint32_t)S16(ARG(0) + 132);
    ARG(0) = (uint32_t)S16(ARG(0) + 22);
    c->r[5] = c->r[6] + c->r[5];
    c->r[2] = ((int32_t)ARG(0) < (int32_t)c->r[5]) ^ 1;
}

/* (fighter): when +75 is below zero, its owner's (+92) +543 = 5 and f; else 0x0886DB2C then
 * 0x08861848 (0x20 frame). */
SFA_FUNC(08960574, owner_543_469c_by_75) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 75);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = *W(c->r[16] + 92);
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = 5;
        *B(ARG(0) + 543) = 5;
        ARG(0) = c->r[16]; c->r[31] = 0x089605A0u; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x089605B0u; f_0886DB2C(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089605B8u; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): its count at +0x53 (a byte) one down; when below zero, +7 one up and the count cleared;
 * then f (0x20 frame). Two copies. */
static void count_53_up_then(Cpu *c, GuestFn f, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x52;
    c->r[6] = (uint32_t)S8(c->r[5] + 1) - 1;
    c->r[7] = c->r[6] << 24;
    *B(c->r[5] + 1) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)((int32_t)c->r[7] >> 24);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[6] < 0) {
        c->r[6] = *B(ARG(0) + 7) + 1u;
        *B(ARG(0) + 7) = (uint8_t)c->r[6];
        *B(c->r[5] + 1) = 0;
    }
    c->r[31] = back; f(c);
    frame_out(c);
}
SFA_FUNC(08960D68, count_53_up_ddcc) { count_53_up_then(c, f_0886DDCC, 0x08960DA8u); }
SFA_FUNC(08960E68, count_53_up_dec8) { count_53_up_then(c, f_0886DEC8, 0x08960EA8u); }

/* (fighter): when +75 is below zero 0x08864740; else 0x0896F5F8 when its +77 is set, then 0x08861848 (0x20 frame). */
SFA_FUNC(0896C298, f5f8_or_4740_by_75) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0896C2DCu; f_08864740(c);
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0896C2C4u; f_0896F5F8(c); }
        ARG(0) = c->r[16]; c->r[31] = 0x0896C2CCu; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): when +75 is below zero, its owner's (+92) +543 = 5 and 0x08864740; else 0x0886DB2C then
 * 0x08861848 (0x20 frame). */
SFA_FUNC(0896CDD0, owner_543_4740_by_75) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 5;
        *B(ARG(0) + 543) = 5;
        ARG(0) = c->r[16]; c->r[31] = 0x0896CDFCu; f_08864740(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x0896CE0Cu; f_0886DB2C(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0896CE14u; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): when bit 7 of its +75 is set 0x0886469C; else +7 one up when +123 is set, then
 * 0x08861848 (0x20 frame). */
SFA_FUNC(08972C74, up_by_123_or_469c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 0x80;
    if (c->r[5] != 0) { c->r[31] = 0x08972C94u; f_0886469C(c); frame_out(c); return; }
    c->r[5] = (uint32_t)S8(ARG(0) + 123);
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
    }
    c->r[31] = 0x08972CBCu; f_08861848(c);
    frame_out(c);
}

/* (fighter): when its +77 is set, step 3, 0x0886B144 (fighter, 0x57) and 0x08861848; else 0x08978890 (0x20 frame). */
SFA_FUNC(0897773C, if_77_step_3_57_or_8890) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0897775Cu; f_08978890(c);
    } else {
        ARG(0) = 3;
        *B(c->r[16] + 7) = 3;
        ARG(0) = c->r[16]; c->r[5] = 0x57; c->r[31] = 0x08977778u; f_0886B144(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08977780u; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): 0x08861848, then when +77 is set, +7 one up, +77 cleared and turned round (+11) (0x20 frame). */
SFA_FUNC(0897A464, f61848_if_77_up_turn) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0897A478u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[5] ^ 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
    }
    frame_s0_out(c);
}

/* (fighter): +7 one up, then 0x088616EC (fighter, the half-word for 0x08821368's low three bits in the
 * table at 0x08A925B4) (0x20 frame). */
SFA_FUNC(0897C7BC, up_then_random_25b4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    *W(c->r[29] + 20) = c->r[31];
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[31] = 0x0897C7DCu; f_08821368(c);
    ARG(0) = c->r[2] & 7;
    c->r[5] = 0x08A925B4u;
    ARG(0) = ARG(0) + ARG(0) + c->r[5];
    c->r[5] = *H(ARG(0));
    ARG(0) = c->r[16];
    c->r[31] = 0x0897C7FCu; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848, then when +77 is set, +196 one up, +77 cleared and turned round (+11) (0x20 frame). */
SFA_FUNC(0897FACC, f61848_if_77_196_turn) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0897FAE0u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 196);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) += 1;
        *B(c->r[16] + 196) = (uint8_t)ARG(0);
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[5] ^ 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
    }
    frame_s0_out(c);
}

void f_08987404(Cpu *c); void f_08861BE8(Cpu *c); void f_08861A38(Cpu *c);

/* (obj): when bit 7 of its +75 is set, 0x088219B0 and 0x08821424; else its step one up (0x20 frame). */
SFA_FUNC(08981A5C, two_or_step_by_75_high) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 4) + 1u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x08981A84u; f_088219B0(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08981A8Cu; f_08821424(c);
    }
    frame_s0_out(c);
}

/* (fighter): 0x08987404, then 0x08861848 while it is more than 32 above its floor (+132 - 32 below
 * y +22), else 0x0886469C (0x20 frame). */
SFA_FUNC(08986FB0, f7404_then_by_height) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08986FC4u; f_08987404(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (int32_t)(ARG(0) - 32) < (int32_t)c->r[5];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08986FE4u; f_08861848(c); }
    else { ARG(0) = c->r[16]; c->r[31] = 0x08986FF4u; f_0886469C(c); }
    frame_s0_out(c);
}

/* (fighter): facing (+11) from +697, 0x0887C408 (fighter, +337, 0x20A), +236 = 9, step 6, +38 cleared (0x20 frame). */
SFA_FUNC(08987064, face_c408_20a_step_6) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[6] = 0x20A;
    c->r[31] = 0x0898708Cu; f_0887C408(c);
    ARG(0) = 9;
    c->r[5] = 6;
    *B(c->r[16] + 236) = 9;
    *B(c->r[16] + 7) = 6;
    *H(c->r[16] + 38) = 0;
    frame_s0_out(c);
}

/* (fighter): 0x08862004; when its +100 is below zero, +7 one up and x speeds (+96, +104) cleared;
 * else 0x08861848 (0x20 frame). */
SFA_FUNC(0898BED0, stop_x_when_falling) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0898BEE4u; f_08862004(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        *W(c->r[16] + 104) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 96) = 0;
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x0898BEF8u; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): +7 one up, +262 = 1, 0x0886CA2C (fighter, 1), 0x08837098, then 0x088616EC (fighter, 0) (0x20 frame). */
SFA_FUNC(0898C3A4, up_262_ca2c_1_7098) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 262) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1;
    c->r[31] = 0x0898C3D4u; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0898C3DCu; f_08837098(c);
    ARG(0) = c->r[16]; c->r[5] = 0; c->r[31] = 0x0898C3E8u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): when bit 7 of its +75 is set, turned round (+11) when its word/byte at +o is set, then
 * 0x0886469C; else 0x08861848 (0x20 frame). Two kinds. */
SFA_FUNC(0898CAC0, turn_by_820_then_469c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 0x80;
    if (c->r[5] == 0) { c->r[31] = 0x0898CAE0u; f_08861848(c); frame_out(c); return; }
    c->r[5] = *W(ARG(0) + 820);
    if (c->r[5] != 0) { c->r[5] = *B(ARG(0) + 11) ^ 1u; *B(ARG(0) + 11) = (uint8_t)c->r[5]; }
    c->r[31] = 0x0898CB08u; f_0886469C(c);
    frame_out(c);
}
SFA_FUNC(0898D144, turn_by_193_then_469c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 0x80;
    if (c->r[5] == 0) { c->r[31] = 0x0898D164u; f_08861848(c); frame_out(c); return; }
    c->r[5] = (uint32_t)S8(ARG(0) + 193);
    if (c->r[5] != 0) { c->r[5] = *B(ARG(0) + 11) ^ 1u; *B(ARG(0) + 11) = (uint8_t)c->r[5]; }
    c->r[31] = 0x0898D18Cu; f_0886469C(c);
    frame_out(c);
}

/* (obj, fighter): when the byte (+o of the obj, or of the fighter) is below zero, the obj's count at
 * +196 one up and 0x08861A38 (fighter, k, 1); else 0x08861BE8 (fighter) (0x20 frame). */
static void hit_or_61be8(Cpu *c, int of_fighter, int o, uint32_t k, uint32_t b_hit, uint32_t b_else) {
    c->r[29] -= 0x20;
    c->r[6] = ARG(1);
    c->r[7] = (uint32_t)S8((of_fighter ? c->r[6] : ARG(0)) + o);
    c->r[5] = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[6];
    if ((int32_t)c->r[7] >= 0) { c->r[31] = b_else; f_08861BE8(c); frame_out(c); return; }
    c->r[6] = (uint32_t)S8(c->r[5] + 196) + 1;
    *B(c->r[5] + 196) = (uint8_t)c->r[6];
    c->r[5] = k;
    c->r[6] = 1;
    c->r[31] = b_hit; f_08861A38(c);
    frame_out(c);
}
SFA_FUNC(08990584, hit_66_by_78) { hit_or_61be8(c, 0, 78, 0x66, 0x089905CCu, 0x089905A8u); }
SFA_FUNC(08991D78, hit_6c_by_75_a) { hit_or_61be8(c, 1, 75, 0x6C, 0x08991DC0u, 0x08991D9Cu); }
SFA_FUNC(08997EFC, hit_6c_by_75_b) { hit_or_61be8(c, 1, 75, 0x6C, 0x08997F44u, 0x08997F20u); }

/* (obj, fighter): unless the obj's +78 is set, the fighter placed on it (x +18, y +22) and 0x08861A38
 * (fighter, 0x6C + the obj's +77, 1) (0x20 frame). */
static void place_and_hit_6c_at(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[6] = ARG(1);
    c->r[7] = (uint32_t)S8(ARG(0) + 78);
    c->r[5] = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[6];
    if (c->r[7] == 0) {
        c->r[6] = (uint32_t)S16(c->r[5] + 18); *H(ARG(0) + 18) = (uint16_t)c->r[6];
        c->r[6] = (uint32_t)S16(c->r[5] + 22); *H(ARG(0) + 22) = (uint16_t)c->r[6];
        c->r[5] = (uint32_t)S8(c->r[5] + 77);
        c->r[6] = 1;
        c->r[5] = (c->r[5] + 0x6C) & 0xFFFF;
        c->r[31] = back; f_08861A38(c);
    }
    frame_out(c);
}
SFA_FUNC(08991DF4, place_and_hit_6c) { place_and_hit_6c_at(c, 0x08991E34u); }

/* (fighter): 0x08861848; then when +77 is set: 0x0886DEC8 when its bit 7 is, else +77 cleared and +7
 * one up (0x20 frame). */
SFA_FUNC(08992098, f61848_then_by_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089920ACu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    int clear = ARG(0) == 0;
    ARG(0) &= 0x80;
    if (!clear) {
        if (ARG(0) == 0) {
            ARG(0) = *B(c->r[16] + 7);
            *B(c->r[16] + 77) = 0;
            ARG(0) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
        } else {
            ARG(0) = c->r[16]; c->r[31] = 0x089920C8u; f_0886DEC8(c);
        }
    }
    frame_s0_out(c);
}

/* (fighter): 0x08861848 and 0x0886DDCC; then when bit 7 of its +77 is set, +7 one up and 0x0886B144
 * (fighter, 0x4A) (0x20 frame). */
SFA_FUNC(0899216C, two_then_b144_4a) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08992180u; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08992188u; f_0886DDCC(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77) & 0x80;
    if (ARG(0) != 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x4A;
        c->r[31] = 0x089921B0u; f_0886B144(c);
    }
    frame_s0_out(c);
}

/* (obj): one step of its flight (x only while +96 is set); whether +100 is now below zero. */
static void obj_fly_step_x(Cpu *c) {
    c->r[5] = *W(ARG(0) + 96);
    if (c->r[5] != 0) {
        c->r[6] = *W(ARG(0) + 16);
        c->r[7] = *W(ARG(0) + 104);
        c->r[6] += c->r[5];
        *W(ARG(0) + 16) = c->r[6];
        c->r[5] += c->r[7];
        *W(ARG(0) + 96) = c->r[5];
    }
    c->r[5] = *W(ARG(0) + 20);
    c->r[6] = *W(ARG(0) + 100);
    c->r[7] = *W(ARG(0) + 108);
    c->r[5] += c->r[6];
    *W(ARG(0) + 20) = c->r[5];
    c->r[2] = c->r[6] + c->r[7];
    *W(ARG(0) + 100) = c->r[2];
    c->r[2] = (int32_t)c->r[2] < 0;
}
SFA_FUNC(08992668, obj_fly_step_b) { obj_fly_step_x(c); }

void f_0899CF0C(Cpu *c); void f_08876998(Cpu *c); void f_08822F54(Cpu *c);

SFA_FUNC(08997F78, place_and_hit_6c_b) { place_and_hit_6c_at(c, 0x08997FB8u); }
SFA_FUNC(089989B8, obj_fly_step_c) { obj_fly_step_x(c); }

/* (fighter): when +75 is below zero 0x0886469C; else 0x0899CF0C unless its +77 is set, then
 * 0x08861848 (0x20 frame). */
SFA_FUNC(0899AD08, cf0c_or_469c_by_75) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0899AD28u; f_0886469C(c);
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0899AD44u; f_0899CF0C(c); }
        ARG(0) = c->r[16]; c->r[31] = 0x0899AD4Cu; f_08861848(c);
    }
    frame_s0_out(c);
}

SFA_FUNC(089A5264, land_if_62004_i) { land_if_62004_at(c, 0x089A5278u, 0x089A52A8u, 0x089A5298u); }

/* (fighter): when its +77 is set, +7 one up, +100 cleared and +108 = -0x8000; then 0x08861848 and
 * 0x0886DDCC (0x20 frame). */
SFA_FUNC(089A82C0, if_77_up_drop_then_two) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 0xFFFF8000u;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 100) = 0;
        *W(c->r[16] + 108) = 0xFFFF8000u;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089A82F8u; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089A8300u; f_0886DDCC(c);
    frame_s0_out(c);
}

SFA_FUNC(089A9B24, count_82_then_6_3_b) { count_82_then_6_3_leaf(c); }

/* (fighter): +262 = 1, step 1, 0x0886CA2C (fighter, 4), 0x08837098, then 0x088616EC (fighter, 0x15 + +194) (0x20 frame). */
SFA_FUNC(089AB7B4, step_1_ca2c_4_15) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 7) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 4;
    c->r[31] = 0x089AB7DCu; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089AB7E4u; f_08837098(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x15) & 0xFFFF;
    c->r[31] = 0x089AB7F8u; f_088616EC(c);
    frame_s0_out(c);
}

SFA_FUNC(089ABEF8, step_1_ca2c_3_644_b) { step_1_ca2c_3_644_at(c, 0x089ABF20u); }
SFA_FUNC(089ACBD8, step_1_502_four_calls_b) { step_1_502_four_calls_at(c, 0x089ACBFCu); }

/* (fighter): its count at +82 one down; when out, +7 two up, +237 cleared and the count back to 4;
 * then 0x08861848 (0x20 frame). */
SFA_FUNC(089AD350, count_82_skip_step) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 7) + 2u;
        c->r[6] = 4;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        *B(ARG(0) + 237) = 0;
        *H(ARG(0) + 82) = 4;
    }
    c->r[31] = 0x089AD390u; f_08861848(c);
    frame_out(c);
}

SFA_FUNC(089AED0C, ae04_step_2_or_1_b) { ae04_step_2_or_1_at(c, 0x089AED24u); }

/* (fighter): its +128 = the word for (the byte for +346 in 0x08AA2D18) + its +112 in the table at
 * 0x08AA06B4, then 0x08876998 (0x20 frame). */
SFA_FUNC(089AF87C, fighter_128_from_2d18) {
    c->r[29] -= 0x20;
    c->r[6] = 0x08AA2D1Bu;
    c->r[5] = *B((uint32_t)S8(ARG(0) + 346) + c->r[6] - 3);
    c->r[6] = (uint32_t)S16(ARG(0) + 112);
    c->r[7] = 0x08AA0000u;
    c->r[5] = (c->r[5] + c->r[6]) << 2;
    c->r[6] = 0x08AA06B4u;
    c->r[5] = *W(c->r[5] + c->r[6]);
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 128) = c->r[5];
    c->r[31] = 0x089AF8BCu; f_08876998(c);
    frame_out(c);
}

SFA_FUNC(089B3124, up_if_owner_near_b) { up_if_owner_near_leaf(c); }

/* (obj): a new object of kind 0x34 (0x08822F54): in use, owned by it (+88), its +139 and +14, kept at
 * the obj's +44 (0x20 frame). */
SFA_FUNC(089B7BCC, spawn_34) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 0x34;
    c->r[31] = 0x089B7BE4u; f_08822F54(c);
    int none = c->r[2] == 0;
    ARG(0) = 1;
    if (!none) {
        *B(c->r[2]) = 1;
        *W(c->r[2] + 88) = c->r[16];
        ARG(0) = (uint32_t)S8(c->r[16] + 139);
        *B(c->r[2] + 139) = (uint8_t)ARG(0);
        ARG(0) = *B(c->r[16] + 14);
        *B(c->r[2] + 14) = (uint8_t)ARG(0);
        *W(c->r[16] + 44) = c->r[2];
    }
    frame_s0_out(c);
}

void f_088D4094(Cpu *c); void f_089C4CFC(Cpu *c); void f_088D2DDC(Cpu *c); void f_088D3848(Cpu *c);
void f_0887DD30(Cpu *c);

/* (fighter): when +75 is below zero 0x0886469C; else 0x088D31AC when +77 is set, then 0x088D3EC0 (0x20 frame). */
static void d31ac_d3ec0_or_469c(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = c->r[16]; c->r[31] = b1; f_0886469C(c);
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = b2; f_088D31AC(c); }
        ARG(0) = c->r[16]; c->r[31] = b3; f_088D3EC0(c);
    }
    frame_s0_out(c);
}
SFA_FUNC(089BA304, d31ac_d3ec0_or_469c_a) { d31ac_d3ec0_or_469c(c, 0x089BA324u, 0x089BA340u, 0x089BA348u); }
SFA_FUNC(089BCFD0, d31ac_d3ec0_or_469c_b) { d31ac_d3ec0_or_469c(c, 0x089BCFF0u, 0x089BD00Cu, 0x089BD014u); }

/* (fighter): 0x088D3EC0; unless its +77 is set, +237 cleared, +7 one up, 0x088D4094 and 0x089C4CFC (fighter, 0) (0x20 frame). */
SFA_FUNC(089C2490, d3ec0_unless_77_4cfc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089C24A4u; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 237) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x089C24C8u; f_088D4094(c);
        ARG(0) = c->r[16]; c->r[5] = 0; c->r[31] = 0x089C24D4u; f_089C4CFC(c);
    }
    frame_s0_out(c);
}

SFA_FUNC(089C32CC, land_if_62004_j) { land_if_62004_at(c, 0x089C32E0u, 0x089C3310u, 0x089C3300u); }

/* (fighter): +235 cleared, +7 one up, +696 cleared, +262 = 1, its count at +254 one down unless +80
 * is set, then 0x088616EC (fighter, 3) (0x20 frame). */
SFA_FUNC(089C7AE4, up_count_254_3) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *B(ARG(0) + 235) = 0;
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *B(ARG(0) + 696) = 0;
    c->r[6] = (uint32_t)S8(ARG(0) + 80);
    c->r[5] = 1;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 262) = 1;
    if (c->r[6] == 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)c->r[5];
    }
    c->r[5] = 3;
    c->r[31] = 0x089C7B24u; f_088616EC(c);
    frame_out(c);
}

/* (fighter): 0x088D3EC0; when its +77 is set, +7 one up, +73 = 1, 0x088D2DDC and 0x088D3848 (0x20 frame). */
SFA_FUNC(089C97B0, d3ec0_if_77_two) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089C97C4u; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
        ARG(0) = c->r[16]; c->r[31] = 0x089C97ECu; f_088D2DDC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089C97F4u; f_088D3848(c);
    }
    frame_s0_out(c);
}

/* (fighter): when its +77 is set, +7 one up, 0x0887DD30 (fighter, 0x54) and 0x0886B144 (fighter, 0x1F);
 * then 0x088D3EC0 (0x20 frame). */
SFA_FUNC(089C9CDC, if_77_dd30_b144) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x54;
        c->r[31] = 0x089C9D0Cu; f_0887DD30(c);
        ARG(0) = c->r[16]; c->r[5] = 0x1F; c->r[31] = 0x089C9D18u; f_0886B144(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089C9D20u; f_088D3EC0(c);
    frame_s0_out(c);
}

/* The end of a routine with the fighter in s0 (s0, s1 kept, 0x20 frame): 0x088D3A64 (s0, 6 when its
 * +508 is below 48, else 7), +310 = s1, then 0x088D2E04 (s0, 0x18) when 0x08821368's low two bits are clear. */
SFA_FUNC(089CA5B8, tail_3a64_by_508_48) {
    c->r[5] = (int32_t)S16(c->r[16] + 508) < 48;
    ARG(0) = c->r[5] != 0 ? 6 : 7;
    c->r[5] = ARG(0);
    ARG(0) = c->r[16];
    c->r[31] = 0x089CA5D8u; f_088D3A64(c);
    *B(c->r[16] + 310) = (uint8_t)c->r[17];
    c->r[31] = 0x089CA5E0u; f_08821368(c);
    ARG(0) = c->r[2] & 3;
    int set = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!set) { c->r[5] = 0x18; c->r[31] = 0x089CA5F4u; f_088D2E04(c); }
    tail_s0_s1(c);
}

/* (obj, rec): when its +119 is set and the rec's +2 has reached it, its step one up; then 0x088215C4 (0x20 frame). */
SFA_FUNC(089CF2E0, step_when_reached_119) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] != 0) {
        c->r[5] = (uint32_t)S16(ARG(1) + 2);
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
        if (c->r[5] == 0) {
            c->r[5] = *B(ARG(0) + 4) + 1u;
            *B(ARG(0) + 4) = (uint8_t)c->r[5];
        }
    }
    c->r[31] = 0x089CF324u; f_088215C4(c);
    frame_out(c);
}

/* (obj, rec): when the rec's +2 has reached the obj's +80, +5 one up and +78 = 1 (nothing called);
 * else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D095C, reached_80_up_78) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(1) + 2);
    c->r[6] = (uint32_t)S8(ARG(0) + 80);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    if (c->r[5] != 0) { c->r[31] = 0x089D09A0u; f_08821AA8(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = 1;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    *B(ARG(0) + 78) = 1;
    frame_out(c);
}

/* (obj): when +75 is below zero, +5 one up and 0x089D8C40 (obj, its +138); else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D14F0, up_8c40_138_by_75) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x089D1538u; f_08821AA8(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = (uint32_t)S8(ARG(0) + 138) << 24;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 24) & 0xFFFF;
    c->r[31] = 0x089D1524u; f_089D8C40(c);
    frame_out(c);
}

/* (obj, rec): x (+16) moved by +96; +5 one up when the rec's +2 has reached its +80; then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D1614, move_x_up_when_reached) {
    c->r[29] -= 0x20;
    c->r[6] = *W(ARG(0) + 16);
    c->r[7] = *W(ARG(0) + 96);
    c->r[8] = (uint32_t)S8(ARG(0) + 80);
    c->r[6] += c->r[7];
    *W(ARG(0) + 16) = c->r[6];
    c->r[5] = (uint32_t)S16(ARG(1) + 2);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[8];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 5) + 1u;
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
    }
    c->r[31] = 0x089D1654u; f_08821AA8(c);
    frame_out(c);
}

/* (obj): when +75 is below zero, +5 = n, +100 from +88 and 0x089D8C40 (obj, k); else 0x08821AA8 (0x20 frame). */
static void set_5_then_8c40_by_75(Cpu *c, uint32_t n, uint32_t k, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int ahead = (int32_t)c->r[5] >= 0;
    c->r[5] = ARG(0);
    if (ahead) { c->r[31] = b2; f_08821AA8(c); frame_out(c); return; }
    ARG(0) = n;
    *B(c->r[5] + 5) = (uint8_t)n;
    ARG(0) = c->r[5] + 0x58;
    c->r[6] = *W(ARG(0));
    ARG(0) = c->r[5];
    *W(c->r[5] + 100) = c->r[6];
    c->r[5] = k;
    c->r[31] = b1; f_089D8C40(c);
    frame_out(c);
}
SFA_FUNC(089D1930, set_5_1_then_8c40) { set_5_then_8c40_by_75(c, 1, 0x1F, 0x089D1964u, 0x089D1978u); }
SFA_FUNC(089D34F8, set_5_2_then_8c40) { set_5_then_8c40_by_75(c, 2, 0x1C, 0x089D352Cu, 0x089D3540u); }

void f_0881AB28(Cpu *c); void f_089DC074(Cpu *c); void f_089DA5DC(Cpu *c); void f_089E49FC(Cpu *c);

/* The end of a routine (s0, s1 kept, 0x20 frame): s1's +7 = a0 + 1; s0's +7 one up from 0, or else
 * 0x0881AB28 (s0, 0x08A0813C) when bit 2 of s1's +123 is set. */
SFA_FUNC(0881926C, tail_up_or_ab28) {
    ARG(0) += 1;
    *B(c->r[17] + 7) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    int zero = ARG(0) == 0;
    ARG(0) += 1;
    if (zero) *B(c->r[16] + 7) = (uint8_t)ARG(0);
    else {
        ARG(0) = *B(c->r[17] + 123) & 4u;
        int clear = ARG(0) == 0;
        c->r[5] = 0x08A00000u;
        if (!clear) {
            c->r[5] = 0x08A0813Cu;
            ARG(0) = c->r[16];
            c->r[31] = 0x088192A0u; f_0881AB28(c);
        }
    }
    tail_s0_s1(c);
}

/* 0x08822EAC (0x80, 6) owned by the record at 0x08B01F60 (+88); 0x08823338 (0x16, 1) set up: +6 = 0xD0,
 * +10 and +14 = 0xA0, +26 = 0x50 (0x20 frame). */
SFA_FUNC(0883B3F4, eac_80_6_then_3338) {
    c->r[29] -= 0x20;
    ARG(0) = 0x80;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = 6;
    c->r[31] = 0x0883B408u; f_08822EAC(c);
    ARG(0) = 0x08B01F60u;
    *W(c->r[2] + 88) = 0x08B01F60u;
    ARG(0) = 0x16;
    c->r[5] = 1;
    c->r[31] = 0x0883B420u; f_08823338(c);
    ARG(0) = 0xD0;
    c->r[5] = 0xA0;
    *H(c->r[2] + 6) = 0xD0;
    *H(c->r[2] + 10) = 0xA0;
    ARG(0) = 0x50;
    *H(c->r[2] + 14) = 0xA0;
    *H(c->r[2] + 26) = 0x50;
    frame_out(c);
}

/* 0x08822EAC (0x81, 0xE), then two of (0x80, 2) and (0x80, 3) kept at +40 and +44 of the record the
 * word at 0x08B01F80 names (the second's +78 cleared) (0x20 frame). */
SFA_FUNC(0883B498, eac_81_e_then_two) {
    c->r[29] -= 0x20;
    ARG(0) = 0x81;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0xE;
    c->r[31] = 0x0883B4B0u; f_08822EAC(c);
    c->r[6] = 0x08B01F60u;
    ARG(0) = 0x80;
    c->r[5] = 2;
    c->r[16] = *W(0x08B01F80u);
    c->r[31] = 0x0883B4C8u; f_08822EAC(c);
    *W(c->r[16] + 40) = c->r[2];
    ARG(0) = 0x80;
    c->r[5] = 3;
    c->r[31] = 0x0883B4D8u; f_08822EAC(c);
    *B(c->r[2] + 78) = 0;
    *W(c->r[16] + 44) = c->r[2];
    frame_s0_out(c);
}

/* (obj): its three colours +161..+163 = 0xFF when the byte at 0x0951CE41 is set, else 0x80; then
 * 0x08821424 (0x20 frame). */
SFA_FUNC(08841D5C, colour_by_ce41) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(0x0951CE41u);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = c->r[5] != 0 ? 0xFF : 0x80;
    *B(ARG(0) + 163) = (uint8_t)c->r[5];
    *B(ARG(0) + 162) = (uint8_t)c->r[5];
    *B(ARG(0) + 161) = (uint8_t)c->r[5];
    c->r[31] = 0x08841DA0u; f_08821424(c);
    frame_out(c);
}

/* (obj): +14 10 on and +26 6 on; once +14 reaches 160, +129 one up and they go back to 0x9A, 0x58. */
SFA_FUNC(08842FE8, obj_grow_14_26) {
    c->r[5] = (uint32_t)S16(ARG(0) + 14) + 10;
    c->r[6] = (uint32_t)S16(ARG(0) + 26);
    *H(ARG(0) + 14) = (uint16_t)c->r[5];
    c->r[5] = c->r[6] + 6;
    c->r[6] = (uint32_t)S16(ARG(0) + 14);
    *H(ARG(0) + 26) = (uint16_t)c->r[5];
    c->r[5] = (int32_t)c->r[6] < 160;
    if (c->r[5] != 0) return;
    c->r[5] = *B(ARG(0) + 129) + 1u;
    c->r[6] = 0x9A;
    *B(ARG(0) + 129) = (uint8_t)c->r[5];
    c->r[5] = 0x58;
    *H(ARG(0) + 14) = 0x9A;
    *H(ARG(0) + 26) = 0x58;
}

/* (obj): the routine for its step (+4) from the table at 0x08A13288, then 0x08821424 when its +1 is set (0x20 frame). */
SFA_FUNC(0884658C, steps_3288_then_1424) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = 0x08A13288u;
    ARG(0) = ((uint32_t)*B(c->r[16] + 4) << 2) + c->r[5];
    c->r[5] = *W(ARG(0));
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16];
    c->r[31] = 0x088465BCu; rt_call_indirect(c, c->r[5]);
    ARG(0) = *B(c->r[16] + 1);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x088465D0u; f_08821424(c); }
    frame_s0_out(c);
}

/* (obj): when its owner's (+88) +123 is set, +5 one up, +127 = 4 and 0x089D8C40 (obj, 0); else
 * 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D38F4, up_8c40_by_owner_123) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    c->r[5] = (uint32_t)S8(c->r[5] + 123);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) { c->r[31] = 0x089D393Cu; f_08821AA8(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = 4;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    *B(ARG(0) + 127) = 4;
    c->r[5] = 0;
    c->r[31] = 0x089D3928u; f_089D8C40(c);
    frame_out(c);
}

/* (obj, rec): unless the rec's +2 is below the obj's +120, +135 cleared and +5 one up; then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D4F58, unless_below_120_up_135) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 120);
    c->r[5] = (uint32_t)S16(ARG(1) + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 5);
        *B(ARG(0) + 135) = 0;
        c->r[5] += 1;
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
    }
    c->r[31] = 0x089D4F98u; f_08821AA8(c);
    frame_out(c);
}

/* (obj): when +75 is below zero, +5 one up, +98 from +112 and 0x089D8C40 (obj, 0); else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D5EBC, up_98_then_8c40_by_75) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x089D5F04u; f_08821AA8(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = (uint32_t)S16(ARG(0) + 112);
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[5] = ARG(0) + 0x60;
    *H(c->r[5] + 2) = (uint16_t)c->r[6];
    c->r[5] = 0;
    c->r[31] = 0x089D5EF0u; f_089D8C40(c);
    frame_out(c);
}

/* (obj, x): the next step, 0x089DC074 (obj, its +116), then 0x089DA5DC (obj, x) (s0, s1 kept, 0x20 frame). */
static void next_c074_a5dc(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(1);
    ARG(0) += 1;
    c->r[5] = *B(c->r[16] + 116);
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = back; f_089DC074(c);
    ARG(0) = c->r[16]; c->r[5] = c->r[17]; c->r[31] = back + 0xC; f_089DA5DC(c);
    tail_s0_s1(c);
}
SFA_FUNC(089DA0B8, next_c074_a5dc_a) { next_c074_a5dc(c, 0x089DA0E8u); }
SFA_FUNC(089DA4E4, next_c074_a5dc_b) { next_c074_a5dc(c, 0x089DA514u); }

/* How far 0x089E49FC's answer is between the words at 0x08B23354 and 0x08B23358, out of 100 (0x10 frame). */
SFA_FUNC(089E0AE8, percent_of_49fc) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[31];
    c->r[31] = 0x089E0AF8u; f_089E49FC(c);
    ARG(0) = *W(0x08B23354u) - c->r[2];
    c->r[5] = 0x08B20000u;
    c->r[6] = ARG(0) << 5;
    ARG(0) += c->r[6];
    c->r[5] = *W(0x08B23358u);
    ARG(0) <<= 2;
    ARG(0) -= c->r[6];
    c->r[5] -= c->r[2];
    DIVU(c, ARG(0), c->r[5]);
    c->r[2] = c->lo;
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

void f_0887C4CC(Cpu *c); void f_08848654(Cpu *c); void f_088214E8(Cpu *c); void f_0886A2F4(Cpu *c);
void f_0886AE58(Cpu *c);

/* (obj): the routine for its step (+4) from the table at 0x08A13368, then 0x08821424 when its +1 is set (0x20 frame). */
SFA_FUNC(08846C5C, steps_3368_then_1424) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = 0x08A13368u;
    ARG(0) = ((uint32_t)*B(c->r[16] + 4) << 2) + c->r[5];
    c->r[5] = *W(ARG(0));
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16];
    c->r[31] = 0x08846C8Cu; rt_call_indirect(c, c->r[5]);
    ARG(0) = *B(c->r[16] + 1);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08846CA0u; f_08821424(c); }
    frame_s0_out(c);
}

/* (obj): the next step and its set-up: +9, +11, +14 cleared, +24 = 6, +12 = 1, +13 = 0x12, +86 = 0x1D,
 * +84 = 0xCC, +148 = 3. */
SFA_FUNC(08846CB0, obj_next_setup_1d) {
    c->r[5] = *B(ARG(0) + 4) + 1u;
    c->r[6] = 6;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    *B(ARG(0) + 9) = 0;
    *H(ARG(0) + 24) = 6;
    *B(ARG(0) + 14) = 0;
    *B(ARG(0) + 11) = 0;
    *B(ARG(0) + 12) = 1;
    *B(ARG(0) + 13) = 0x12;
    *H(ARG(0) + 86) = 0x1D;
    c->r[6] = 0xCC;
    *H(ARG(0) + 84) = 0xCC;
    c->r[5] = 3;
    *W(ARG(0) + 148) = 3;
}

/* The end of a routine with the object in s0 (s0, s1 kept, 0x20 frame): for a1 3, its +1 = 9, +2, +3,
 * +22 cleared and 0x0887C4CC (6, 0x39, 0xC0); then 0x08848654 (0x08A134E8, 9). */
SFA_FUNC(08848BB0, tail_by_3_then_8654) {
    ARG(0) = 3;
    int other = ARG(1) != ARG(0);
    ARG(0) = 0x08A10000u;
    if (!other) {
        ARG(0) = 9;
        *B(c->r[16] + 1) = 9;
        *B(c->r[16] + 2) = 0;
        *B(c->r[16] + 3) = 0;
        *B(c->r[16] + 22) = 0;
        ARG(0) = 6; c->r[5] = 0x39; c->r[6] = 0xC0;
        c->r[31] = 0x08848BE0u; f_0887C4CC(c);
    }
    c->r[5] = 9;
    ARG(0) = 0x08A134E8u;
    c->r[31] = 0x08848BF0u; f_08848654(c);
    tail_s0_s1(c);
}

/* The end of a routine with the object in s0 (s0, s1 kept, 0x20 frame): 0x088219B0 unless the round's
 * +37 or +52 is set, then 0x088214E8 (s0, the low half of its +96). Three copies. */
static void tail_19b0_then_14e8(Cpu *c, uint32_t b1, uint32_t b2) {
    ARG(0) = 0x092E1228u;
    c->r[5] = (uint32_t)S8(0x092E1228u + 37);
    ARG(0) = (uint32_t)S8(0x092E1228u + 52);
    ARG(0) |= c->r[5];
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = b1; f_088219B0(c); }
    c->r[5] = *W(c->r[16] + 96);
    ARG(0) = c->r[16];
    c->r[5] = (uint32_t)((int32_t)(c->r[5] << 16) >> 16);
    c->r[31] = b2; f_088214E8(c);
    tail_s0_s1(c);
}
SFA_FUNC(0884CCB0, tail_19b0_14e8_a) { tail_19b0_then_14e8(c, 0x0884CCD4u, 0x0884CCE8u); }
SFA_FUNC(08851558, tail_19b0_14e8_b) { tail_19b0_then_14e8(c, 0x0885157Cu, 0x08851590u); }
SFA_FUNC(08851CD8, tail_19b0_14e8_c) { tail_19b0_then_14e8(c, 0x08851CFCu, 0x08851D10u); }

/* (fighter): +6 one up, +82 = 120, then 0x0886163C (fighter, 0x29 when the round's +76 is set, else 0x28) (0x20 frame). */
SFA_FUNC(0885EF9C, up_6_163c_by_round_76) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 6) + 1u;
    *B(ARG(0) + 6) = (uint8_t)c->r[5];
    c->r[6] = 0x78;
    *H(ARG(0) + 82) = 0x78;
    c->r[5] = (uint32_t)S8(0x092E1228u + 76);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[5] = 0x29; c->r[31] = 0x0885EFE8u; }
    else { c->r[5] = 0x28; c->r[31] = 0x0885EFD4u; }
    f_0886163C(c);
    frame_out(c);
}

/* (fighter): when the half-word at 0x08E75916 is 2, +7 one up, +82 = 60 and 0x0886163C (fighter, 0);
 * else 0x08861848 (0x20 frame). */
SFA_FUNC(0885FE6C, up_60_163c_if_5916) {
    c->r[29] -= 0x20;
    c->r[6] = *H(0x08E75916u);
    c->r[5] = 2;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] != c->r[5]) { c->r[31] = 0x0885FE94u; f_08861848(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 7) + 1u;
    c->r[6] = 0x3C;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *H(ARG(0) + 82) = 0x3C;
    c->r[5] = 0;
    c->r[31] = 0x0885FEB8u; f_0886163C(c);
    frame_out(c);
}

/* (fighter, x): 0x0886A2F4 (fighter, 0); then, unless its owner's (+92) +73 is set, 0x0886AE58 (fighter,
 * owner, x); 0 when it is (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0886B0AC, a2f4_then_ae58) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[16] = ARG(1);
    c->r[17] = ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0;
    c->r[31] = 0x0886B0CCu; f_0886A2F4(c);
    ARG(0) = *W(c->r[17] + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 73);
    int set = c->r[5] != 0;
    c->r[2] = 0;
    if (!set) {
        c->r[5] = ARG(0);
        ARG(0) = c->r[17];
        c->r[6] = c->r[16];
        c->r[31] = 0x0886B0ECu; f_0886AE58(c);
    }
    tail_s0_s1(c);
}

/* (fighter, n): unless the round's +13 / +14 or the game's +38 is set, its +112 grows by n while it is
 * not below zero, up to 144. */
SFA_FUNC(0886CC70, fighter_112_grow) {
    c->r[6] = 0x092E1228u;
    c->r[7] = (uint32_t)S8(0x092E1228u + 13);
    c->r[6] = (uint32_t)S8(0x092E1228u + 14);
    c->r[8] = 0x08E75910u;
    c->r[6] |= c->r[7];
    c->r[7] = (uint32_t)S8(0x08E75910u + 38);
    c->r[6] |= c->r[7];
    if (c->r[6] != 0) return;
    c->r[6] = (uint32_t)S16(ARG(0) + 112);
    int negative = (int32_t)c->r[6] < 0;
    c->r[5] += c->r[6];
    if (negative) return;
    c->r[6] = (int32_t)c->r[5] < 144;
    if (c->r[6] == 0) c->r[5] = 0x90;
    *H(ARG(0) + 112) = (uint16_t)c->r[5];
}

/* (fighter, x): 0x0887A10C (fighter, x) unless its +696 is set; then instead it is set to steps
 * 1, 0, 1, 2 with +482 cleared and +483 = 2 (0x20 frame). */
SFA_FUNC(0887768C, a10c_or_steps_by_696) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 696);
    *W(c->r[29] + 16) = c->r[31];
    c->r[2] = ARG(1);
    if (c->r[6] == 0) {
        c->r[5] = c->r[2];
        c->r[31] = 0x088776A8u; f_0887A10C(c);
        frame_out(c);
        return;
    }
    c->r[5] = 2;
    *B(ARG(0) + 482) = 0;
    c->r[6] = 1;
    *B(ARG(0) + 483) = 2;
    *B(ARG(0) + 6) = 1;
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 7) = 2;
    frame_out(c);
}

/* (fighter, x): 0x08879C8C (fighter, x) when 0x08821368's low two bits are set, else 0x0887A10C (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08879708, a10c_or_c8c_by_random) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(1);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = ARG(0);
    c->r[31] = 0x08879724u; f_08821368(c);
    ARG(0) = c->r[2] & 3;
    int zero = ARG(0) == 0;
    ARG(0) = c->r[17];
    c->r[5] = c->r[16];
    if (zero) { c->r[31] = 0x0887974Cu; f_0887A10C(c); }
    else { c->r[31] = 0x0887973Cu; f_08879C8C(c); }
    tail_s0_s1(c);
}
