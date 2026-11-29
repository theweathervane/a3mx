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


void f_0887DD30(Cpu *c); void f_0886E294(Cpu *c);

/* (fighter): 0x08861848; then when its +77 is set, +7 one up, +77 cleared, in the air (+73 = 1),
 * 0x0887DD30 (fighter, 6), +100 = 0x40000, +108 = -0x6000, +96 = 0x36000 (-0x36000 when its +11 is
 * set) and 0x0886B144 (fighter, 0x1F) (s0 kept, 0x20 frame). */
SFA_FUNC(08932A98, f1848_if_77_dd30_6_leap_b144_1f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08932AACu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 77) = 0;
        *B(c->r[16] + 73) = 1;
        ARG(0) = c->r[16];
        c->r[5] = 6; c->r[31] = 0x08932ADCu; f_0887DD30(c);
        ARG(0) = 0x40000;
        c->r[5] = 0xFFFFA000u;
        *W(c->r[16] + 100) = 0x40000;
        *W(c->r[16] + 108) = 0xFFFFA000u;
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = c->r[5] == 0 ? 0x36000u : 0xFFFCA000u;
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x1F; c->r[31] = 0x08932B14u; f_0886B144(c);
    }
    frame_s0_out(c);
}

/* (fighter): unless the bytes at 0x092E122F or 0x092E1235 are set, once it is more than 0x10 above its
 * floor (+132, as unsigned halves), +78 = 1 (-1 with bit 0 of +752), step 0, facing (+11) from +697,
 * +196..+199 cleared and +235 = 1 (leaf). */
SFA_FUNC(0893909C, high_reset_78_by_752) {
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[5] + 7);
    c->r[5] = (uint32_t)S8(c->r[5] + 13);
    c->r[5] = c->r[6] | c->r[5];
    if (c->r[5] != 0) return;
    c->r[5] = (uint32_t)S16(ARG(0) + 132) + 0x10;
    c->r[6] = (uint32_t)S16(ARG(0) + 22);
    c->r[5] &= 0xFFFF;
    c->r[6] &= 0xFFFF;
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    if (c->r[5] == 0) return;
    c->r[6] = *H(ARG(0) + 752) & 1;
    int set = c->r[6] != 0;
    c->r[5] = 1;
    if (set) {
        c->r[6] = 0xFFFFFFFFu;
        *B(ARG(0) + 78) = 0xFF;
    } else {
        *B(ARG(0) + 78) = 1;
    }
    c->r[6] = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 11) = (uint8_t)c->r[6];
    *B(ARG(0) + 196) = 0;
    *B(ARG(0) + 197) = 0;
    *B(ARG(0) + 198) = 0;
    *B(ARG(0) + 199) = 0;
    *B(ARG(0) + 235) = 1;
}

/* (fighter): step 2, +0x3BB = -1, 0x0886CA2C (fighter, +194), then 0x08861674 (fighter, 0x1E + +194)
 * while its +508 is below 87, else +0x3BB cleared and 0x08861674 (fighter, 6 + +194) (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(0893C490, ca2c_1674_by_508) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 2;
    *B(c->r[16] + 7) = 2;
    *W(c->r[29] + 20) = c->r[17];
    ARG(0) = 0xFFFFFFFFu;
    c->r[17] = c->r[16] + 0x3B8;
    *B(c->r[17] + 3) = 0xFF;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0893C4C4u; f_0886CA2C(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 508) & 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < 87;
    if (ARG(0) != 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] = (c->r[5] + 0x1E) & 0xFFFF; c->r[31] = 0x0893C508u; f_08861674(c);
    } else {
        *B(c->r[17] + 3) = 0;
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] = (c->r[5] + 6) & 0xFFFF; c->r[31] = 0x0893C4F0u; f_08861674(c);
    }
    tail_s0_s1(c);
}

/* (fighter): steps 1, 0, 7, 0, +236 = 9, facing (+11) from +697, +235 = 1, +696 and +127 cleared, +573
 * = 0x1E, its owner's (+92) +127 = 0x1A, 0x088616EC (fighter, 0x16) and +777 = 1 (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(0893D69C, start_16ec_16_777) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 4) = 1;
    ARG(0) = 7;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 7;
    *B(c->r[16] + 7) = 0;
    ARG(0) = 9;
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 236) = 9;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 696) = 0;
    *B(c->r[16] + 127) = 0;
    ARG(0) = 0x1E;
    c->r[5] = *W(c->r[16] + 92);
    *B(c->r[16] + 573) = 0x1E;
    ARG(0) = 0x1A;
    *B(c->r[5] + 127) = 0x1A;
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0x16; c->r[31] = 0x0893D708u; f_088616EC(c);
    *B(c->r[16] + 777) = 1;
    tail_s0_s1(c);
}

/* (fighter): its count at +83 one down; once it runs below zero +237 cleared, +7 one up and +573 the
 * byte at 0x08A74560 for its +194 (for 0x0886E294's answer when its +81 is set); then 0x08861848 (s0
 * kept, 0x20 frame). */
SFA_FUNC(0893F9F0, count_83_573_by_4560_1848) {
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
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 237) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x0893FA3Cu; f_0886E294(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = c->r[2];
        if (c->r[5] == 0) ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 0x08A74560u;
        ARG(0) += c->r[5];
        ARG(0) = (uint32_t)S8(ARG(0));
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0893FA68u; f_08861848(c);
    frame_s0_out(c);
}

/* (obj): +4 = 2 when the byte at 0x092E1252 is set or its +3 is not its owner's (+88) +338; else unless
 * the byte at 0x092E124D is set, the handler for its +5 at 0x08A7472C called with it; then 0x08821424
 * (s0 kept, 0x20 frame). */
SFA_FUNC(08941FCC, by_owner_338_handler_1424) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x092E1228u;
    c->r[5] = (uint32_t)S8(ARG(0) + 42);
    *W(c->r[29] + 20) = c->r[31];
    int out = c->r[5] != 0;
    if (!out) {
        c->r[5] = *W(c->r[16] + 88);
        c->r[6] = *B(c->r[16] + 3);
        c->r[5] = (uint32_t)S8(c->r[5] + 338);
        out = c->r[5] != c->r[6];
    }
    if (out) {
        ARG(0) = 2;
        *B(c->r[16] + 4) = 2;
        frame_s0_out(c);
        return;
    }
    ARG(0) = (uint32_t)S8(ARG(0) + 37);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = 0x08A7472Cu;
        ARG(0) <<= 2;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        ARG(0) = c->r[16]; c->r[31] = 0x08942030u; rt_call_indirect(c, c->r[5]);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08942038u; f_08821424(c);
    frame_s0_out(c);
}

void f_0886D468(Cpu *c); void f_088370D8(Cpu *c); void f_0887D144(Cpu *c); void f_0886BF84(Cpu *c);
void f_0886C8BC(Cpu *c); void f_0886DB94(Cpu *c); void f_0886DBE8(Cpu *c);

/* (fighter): 0x08861848 until its +77 is set; then step 0x11, in the air (+73 = 1), +104 and +77
 * cleared, +100 = 0x80000, +108 = -0x8800, +96 = 0x48000 (-0x48000 when its +11 is set), its owner's
 * (+92) +568 and +698 = 1 and 0x0886B144 (fighter, 0x61) (0x20 frame). */
SFA_FUNC(08945B60, by_77_leap_owner_b144_61) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    int set = c->r[5] != 0;
    c->r[5] = 0x11;
    if (!set) { c->r[31] = 0x08945B7Cu; f_08861848(c); frame_out(c); return; }
    c->r[6] = 1;
    *B(ARG(0) + 7) = 0x11;
    *B(ARG(0) + 73) = 1;
    *W(ARG(0) + 104) = 0;
    *B(ARG(0) + 77) = 0;
    *W(ARG(0) + 100) = 0x80000;
    c->r[5] = 0xFFFF7800u;
    *W(ARG(0) + 108) = 0xFFFF7800u;
    c->r[7] = *B(ARG(0) + 11);
    c->r[5] = c->r[7] == 0 ? 0x48000u : 0xFFFB8000u;
    c->r[7] = *W(ARG(0) + 92);
    *W(ARG(0) + 96) = c->r[5];
    *B(c->r[7] + 568) = 1;
    *B(c->r[7] + 698) = 1;
    c->r[5] = 0x61; c->r[31] = 0x08945BE0u; f_0886B144(c);
    frame_out(c);
}

/* (fighter): step 1, +82 = 4, 0x0886D468, 0x088370D8, 0x0887D144, its four speeds (+96, +104, +100,
 * +108) from the 16-byte record for its +194 at 0x08A7E8B8 and 0x088616EC (fighter, 0x19 + +194) (s0
 * kept, 0x20 frame). */
SFA_FUNC(089514B0, start_d468_speeds_by_194_16ec_19_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    c->r[5] = 4;
    *B(c->r[16] + 7) = 1;
    *H(c->r[16] + 82) = 4;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089514D8u; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089514E0u; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089514E8u; f_0887D144(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = ARG(0) << 4;
    c->r[5] = c->r[6] + 0x08A7E8B8u;
    c->r[6] = *W(c->r[5]);
    *W(c->r[16] + 96) = c->r[6];
    c->r[6] = *W(c->r[5] + 4);
    *W(c->r[16] + 104) = c->r[6];
    c->r[6] = *W(c->r[5] + 8);
    *W(c->r[16] + 100) = c->r[6];
    c->r[6] = *W(c->r[5] + 12);
    ARG(0) += 0x19;
    c->r[5] = ARG(0) & 0xFFFF;
    *W(c->r[16] + 108) = c->r[6];
    ARG(0) = c->r[16]; c->r[31] = 0x08951530u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): v0 = 1 when its +386 is not below zero and check (fighter) says so; then steps 1, 0, 7, 0,
 * +236 = kind, +235 = 1, facing (+11) from +697 and then (fighter); else v0 = 0 (s0, s1 kept, 0x20
 * frame). Three copies. */
static void try_start_7_at(Cpu *c, void (*check)(Cpu *), uint32_t kind, void (*then)(Cpu *),
                           const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) { c->r[2] = 0; tail_s0_s1(c); return; }
    ARG(0) = c->r[16]; c->r[31] = b[0]; check(c);
    int no = c->r[2] == 0;
    ARG(0) = 1;
    if (no) { c->r[2] = 0; tail_s0_s1(c); return; }
    *B(c->r[16] + 4) = 1;
    ARG(0) = 7;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 7;
    ARG(0) = kind;
    *B(c->r[16] + 7) = 0;
    *B(c->r[16] + 236) = (uint8_t)kind;
    c->r[17] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = b[1]; then(c);
    c->r[2] = c->r[17];
    tail_s0_s1(c);
}
SFA_FUNC(089589A0, try_start_7_bf84_2_db94) {
    static const uint32_t b[2] = { 0x089589C4u, 0x08958A00u };
    try_start_7_at(c, f_0886BF84, 2, f_0886DB94, b);
}
SFA_FUNC(08958A30, try_start_7_bf84_3_dbe8) {
    static const uint32_t b[2] = { 0x08958A54u, 0x08958A90u };
    try_start_7_at(c, f_0886BF84, 3, f_0886DBE8, b);
}
SFA_FUNC(08958AC0, try_start_7_c8bc_4_db94) {
    static const uint32_t b[2] = { 0x08958AE4u, 0x08958B20u };
    try_start_7_at(c, f_0886C8BC, 4, f_0886DB94, b);
}

/* (fighter, kind): +0x3E0 = kind; v0 = 1 when 0x0886BF84 says so, with steps 1, 0, 7, 0, +236 = 5, +194
 * the kind, facing (+11) from +697 and +235 = 1; else v0 = 0 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08958B50, try_start_7_bf84_5_kind) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = c->r[16] + 0x3D8;
    *W(c->r[29] + 24) = c->r[31];
    *B(c->r[17] + 8) = (uint8_t)c->r[5]; c->r[31] = 0x08958B70u; f_0886BF84(c);
    int no = c->r[2] == 0;
    ARG(0) = 1;
    if (no) { c->r[2] = 0; tail_s0_s1(c); return; }
    *B(c->r[16] + 4) = 1;
    ARG(0) = 7;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 7;
    ARG(0) = 5;
    *B(c->r[16] + 7) = 0;
    *B(c->r[16] + 236) = 5;
    ARG(0) = (uint32_t)S8(c->r[17] + 8);
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 194) = (uint8_t)ARG(0);
    c->r[2] = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = 1;
    tail_s0_s1(c);
}

void f_0886B68C(Cpu *c); void f_0886E3CC(Cpu *c); void f_08978890(Cpu *c);

/* (fighter): 0x08861848; then unless its +77 is set, +196 one up, in the air (+73 = 1), its speeds set
 * (+96 0x40000, +100 0x48000, +104 -0x800, +108 -0x3800), 0x0886CA2C (fighter, 5) and 0x0886DDCC; else
 * 0x08861848 again and 0x0886DEC8 (s0 kept, 0x20 frame). */
SFA_FUNC(0895E174, f1848_unless_77_leap_ca2c_5) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0895E188u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0895E1F0u; f_08861848(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0895E1F8u; f_0886DEC8(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 196) + 1;
    c->r[5] = 1;
    *B(c->r[16] + 196) = (uint8_t)ARG(0);
    *B(c->r[16] + 73) = 1;
    *W(c->r[16] + 96) = 0x40000;
    ARG(0) = 0x48000;
    c->r[5] = 0xFFFFF800u;
    *W(c->r[16] + 100) = 0x48000;
    ARG(0) = 0xFFFFC800u;
    *W(c->r[16] + 104) = 0xFFFFF800u;
    *W(c->r[16] + 108) = 0xFFFFC800u;
    ARG(0) = c->r[16];
    c->r[5] = 5; c->r[31] = 0x0895E1D8u; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0895E1E0u; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (fighter): its step byte at +off one up, the byte at 0x092E124B = 0x16, +83 = 0x10, +698 = 1,
 * 0x0886B68C (fighter, kind), 0x0886E3CC (e1, e2) for the fighter and its owner (+92) and 0x0886DDCC
 * (s0, s1 kept, 0x20 frame). Two copies. */
static void hit_b68c_e3cc_both_at(Cpu *c, uint32_t off, uint32_t kind, uint32_t e1, uint32_t e2,
                                  const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = off == 196 ? (uint32_t)S8(c->r[16] + off) : *B(c->r[16] + off);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 92);
    ARG(0) += 1;
    *B(c->r[16] + off) = (uint8_t)ARG(0);
    c->r[5] = 0x092E1228u;
    ARG(0) = 0x16;
    *B(c->r[5] + 35) = 0x16;
    ARG(0) = 0x10;
    c->r[5] = c->r[16] + 0x52;
    *B(c->r[5] + 1) = 0x10;
    ARG(0) = 1;
    *B(c->r[16] + 698) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = kind; c->r[31] = b[0]; f_0886B68C(c);
    ARG(0) = c->r[16]; c->r[5] = e1; c->r[6] = e2; c->r[31] = b[1]; f_0886E3CC(c);
    ARG(0) = c->r[17]; c->r[5] = e1; c->r[6] = e2; c->r[31] = b[2]; f_0886E3CC(c);
    ARG(0) = c->r[16]; c->r[31] = b[3]; f_0886DDCC(c);
    tail_s0_s1(c);
}
SFA_FUNC(0895E29C, hit_b68c_5a_e3cc_9_10) {
    static const uint32_t b[4] = { 0x0895E2F0u, 0x0895E300u, 0x0895E310u, 0x0895E318u };
    hit_b68c_e3cc_both_at(c, 196, 0x5A, 9, 0x10, b);
}
SFA_FUNC(0895FA14, hit_b68c_8e_e3cc_a_18) {
    static const uint32_t b[4] = { 0x0895FA68u, 0x0895FA78u, 0x0895FA88u, 0x0895FA90u };
    hit_b68c_e3cc_both_at(c, 7, 0x8E, 0xA, 0x18, b);
}

/* (fighter): 0x08861848 while its +77 is set; else in the air (+73 = 1), y (+20) by +100 and +100 by
 * +108; once +100 runs below zero, +7 one up, +820 = 1 + 2 * +194 and 0x088616EC (fighter, 0x1D +
 * +194), until then 0x08861848 (0x20 frame). */
SFA_FUNC(08964704, rise_until_100_16ec_1d) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = 0x08964720u; f_08861848(c); frame_out(c); return; }
    c->r[5] = *W(ARG(0) + 20);
    c->r[6] = 1;
    c->r[7] = *W(ARG(0) + 100);
    *B(ARG(0) + 73) = 1;
    c->r[6] = *W(ARG(0) + 108);
    c->r[5] += c->r[7];
    *W(ARG(0) + 20) = c->r[5];
    c->r[5] = c->r[7] + c->r[6];
    *W(ARG(0) + 100) = c->r[5];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x08964758u; f_08861848(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 7);
    c->r[6] = (uint32_t)S8(ARG(0) + 194);
    c->r[5] += 1;
    c->r[7] = c->r[6] << 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = c->r[7] + 1;
    c->r[6] += 0x1D;
    *W(ARG(0) + 820) = c->r[5];
    c->r[5] = c->r[6] & 0xFFFF; c->r[31] = 0x0896478Cu; f_088616EC(c);
    frame_out(c);
}

/* (fighter): steps 1, 0, 7, 0, +236 = 10, +696 and +127 cleared, +235 = 1, facing (+11) from +697, its
 * owner's (+92) +127 = 0x16, +573 = 0x1A, 0x088616EC (fighter, 0x31) and +777 = 1 (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(0896CA44, start_16ec_31_777) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 4) = 1;
    ARG(0) = 7;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 7;
    ARG(0) = 0xA;
    *B(c->r[16] + 7) = 0;
    *B(c->r[16] + 236) = 0xA;
    *B(c->r[16] + 696) = 0;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 127) = 0;
    c->r[5] = *W(c->r[16] + 92);
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    ARG(0) = 0x16;
    *B(c->r[5] + 127) = 0x16;
    ARG(0) = 0x1A;
    *B(c->r[16] + 573) = 0x1A;
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0x31; c->r[31] = 0x0896CAB0u; f_088616EC(c);
    *B(c->r[16] + 777) = 1;
    tail_s0_s1(c);
}

/* (fighter): 0x08864740 when bit 7 of its +75 is set; else 0x08978890 until its +77 is set, then +77
 * cleared, 0x0886B144 (fighter, 0x29), 0x08861848, 0x0886DDCC and 0x0886E3CC (10, 0x14) for the fighter
 * and its owner (+92) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08977B58, by_75_4740_or_8890_or_b144_29) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] &= 0x80;
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08977B84u; f_08864740(c); tail_s0_s1(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08977BA0u; f_08978890(c); tail_s0_s1(c); return; }
    *B(c->r[16] + 77) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0x29; c->r[31] = 0x08977BB4u; f_0886B144(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08977BBCu; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08977BC4u; f_0886DDCC(c);
    ARG(0) = c->r[16]; c->r[5] = 0xA; c->r[6] = 0x14; c->r[31] = 0x08977BD4u; f_0886E3CC(c);
    ARG(0) = c->r[17]; c->r[5] = 0xA; c->r[6] = 0x14; c->r[31] = 0x08977BE4u; f_0886E3CC(c);
    tail_s0_s1(c);
}

void f_0886A6D4(Cpu *c); void f_0887C408(Cpu *c); void f_08822EAC(Cpu *c); void f_0882196C(Cpu *c);

/* (obj): the handler for its +78 at 0x08A903E4 called with it, its owner (+92) placed on it (x +18,
 * y +22, +11), 0x0882196C (owner, the script for its +77 at 0x08A8E9FC) and 0x08821424 (obj) (s0, s1
 * kept, 0x20 frame). */
SFA_FUNC(08979204, handler_by_78_owner_script_by_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    c->r[5] = 0x08A903E4u;
    ARG(0) <<= 2;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 92);
    ARG(0) += c->r[5];
    c->r[5] = *W(ARG(0));
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0897923Cu; rt_call_indirect(c, c->r[5]);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    *H(c->r[17] + 18) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 22);
    *H(c->r[17] + 22) = (uint16_t)ARG(0);
    ARG(0) = *B(c->r[16] + 11);
    *B(c->r[17] + 11) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 0x08A8E920u;
    ARG(0) <<= 2;
    ARG(0) += c->r[5];
    c->r[5] = *W(ARG(0) + 220);
    ARG(0) = c->r[17]; c->r[31] = 0x08979274u; f_0882196C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0897927Cu; f_08821424(c);
    tail_s0_s1(c);
}

/* (fighter): 0x08861848 and x (+16) by +96 while its +76 is set; then when its +77 is set, +77 cleared,
 * +7 one up, 0x0887C408 (fighter, +337, 0x209) and 0x0887DD30 (fighter, 0x28) when 0x0886A6D4 (fighter,
 * 0x24) says so, and 0x0886DEC8 (s0 kept, 0x20 frame). */
SFA_FUNC(0897D844, f1848_slide_76_if_77_a6d4_c408) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0897D858u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) != 0) {
        ARG(0) = *W(c->r[16] + 16);
        c->r[5] = *W(c->r[16] + 96);
        ARG(0) += c->r[5];
        *W(c->r[16] + 16) = ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x24; c->r[31] = 0x0897D89Cu; f_0886A6D4(c);
        if (c->r[2] != 0) {
            c->r[5] = (uint32_t)S8(c->r[16] + 337);
            ARG(0) = c->r[16];
            c->r[6] = 0x209; c->r[31] = 0x0897D8B4u; f_0887C408(c);
            ARG(0) = c->r[16]; c->r[5] = 0x28; c->r[31] = 0x0897D8C0u; f_0887DD30(c);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x0897D8C8u; f_0886DEC8(c);
    }
    frame_s0_out(c);
}

/* (fighter): +196 one up, all four speeds cleared, and a new object 0x08822EAC (0x1C, 0) with steps 1,
 * 0, 0x1C, 0, the fighter as its owner (+88), +86 its +337 and +164 its (s0 kept, 0x20 frame). */
SFA_FUNC(0897DFDC, stop_spawn_1c_owned) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 196);
    *W(c->r[16] + 96) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 196) = (uint8_t)ARG(0);
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 100) = 0;
    *W(c->r[16] + 108) = 0;
    ARG(0) = 0x1C;
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0; c->r[31] = 0x0897E014u; f_08822EAC(c);
    ARG(0) = c->r[2];
    c->r[5] = 1;
    if (ARG(0) != 0) {
        *B(ARG(0)) = 1;
        c->r[5] = 0x1C;
        *B(ARG(0) + 1) = 0;
        *B(ARG(0) + 2) = 0x1C;
        *B(ARG(0) + 3) = 0;
        *W(ARG(0) + 88) = c->r[16];
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        *H(ARG(0) + 86) = (uint16_t)c->r[5];
        c->r[5] = *W(c->r[16] + 164);
        *W(ARG(0) + 164) = c->r[5];
    }
    frame_s0_out(c);
}

/* (obj): +4 one up, it takes its owner's (+88) +24, +338 (as +3), +12, +13, +14, x (+18), y (+22),
 * +11, +86 and +164, then 0x0882196C (obj, the script word at 0x08A92D70) (0x20 frame). */
SFA_FUNC(08988B98, copy_owner_196c_2d70) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 4);
    c->r[6] = *W(ARG(0) + 88);
    c->r[5] += 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    c->r[5] = *H(c->r[6] + 24);
    *H(ARG(0) + 24) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S8(c->r[6] + 338);
    *B(ARG(0) + 3) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S8(c->r[6] + 12);
    *B(ARG(0) + 12) = (uint8_t)c->r[5];
    c->r[5] = *B(c->r[6] + 13);
    *B(ARG(0) + 13) = (uint8_t)c->r[5];
    c->r[5] = *B(c->r[6] + 14);
    *B(ARG(0) + 14) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[6] + 18);
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[6] + 22);
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    c->r[5] = *B(c->r[6] + 11);
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
    c->r[5] = *H(c->r[6] + 86);
    *H(ARG(0) + 86) = (uint16_t)c->r[5];
    c->r[5] = *W(c->r[6] + 164);
    c->r[6] = 0x08A90000u;
    *W(ARG(0) + 164) = c->r[5];
    c->r[5] = c->r[6] + 0x2D68;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(c->r[5] + 8); c->r[31] = 0x08988C10u; f_0882196C(c);
    frame_out(c);
}

/* (fighter): 0x08861848 until bit 7 of its +75 is set; then +7 one up, the byte at 0x092E124B = 0x1E,
 * and 0x0886B68C (fighter, 2) and 0x088616EC (fighter, 7) while its +820 is clear, else 0x0886B68C
 * (fighter, 0x1C) and 0x088616EC (fighter, 10) (s0 kept, 0x20 frame). */
SFA_FUNC(0898C988, by_75_b68c_16ec_by_820) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0898C9B0u; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 0x1E;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 0x092E1228u;
    *B(ARG(0) + 35) = 0x1E;
    ARG(0) = *W(c->r[16] + 820);
    int set = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!set) {
        c->r[5] = 2; c->r[31] = 0x0898C9E8u; f_0886B68C(c);
        ARG(0) = c->r[16]; c->r[5] = 7; c->r[31] = 0x0898C9F4u; f_088616EC(c);
    } else {
        c->r[5] = 0x1C; c->r[31] = 0x0898CA04u; f_0886B68C(c);
        ARG(0) = c->r[16]; c->r[5] = 0xA; c->r[31] = 0x0898CA10u; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* (obj): its count at +82 one down; once it runs below zero +5 one up, +82 = 0x30, a new object
 * 0x08822EAC (0x3E, 6) owned by it (+88) with its owner as +92, and 0x0882196C (obj, the script word at
 * 0x08A94BD4) (s0 kept, 0x20 frame). */
SFA_FUNC(0898E154, count_82_spawn_3e_196c) {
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
        ARG(0) = *B(c->r[16] + 5) + 1u;
        c->r[5] = 0x30;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        *H(c->r[16] + 82) = 0x30;
        ARG(0) = 0x3E;
        c->r[5] = 6; c->r[31] = 0x0898E1A0u; f_08822EAC(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            *W(ARG(0) + 88) = c->r[16];
            c->r[5] = *W(c->r[16] + 88);
            *W(ARG(0) + 92) = c->r[5];
        }
        ARG(0) = 0x08A94BB0u;
        c->r[5] = *W(ARG(0) + 36);
        ARG(0) = c->r[16]; c->r[31] = 0x0898E1CCu; f_0882196C(c);
    }
    frame_s0_out(c);
}

void f_0886B100(Cpu *c); void f_0886C5D0(Cpu *c); void f_088D3B88(Cpu *c);

/* The end of a routine with s0, s1 kept in a 0x20 frame (s0 a fighter, s1 the other): 0x08861848 unless
 * 0x0886B100 (s0, 0x4E) says so; then step 5 and 0x088616EC (s0, 0x19) when the other is in the air
 * (+73) or (with its +696 clear) s0 is less than s0's +820 above it, else step 4 and 0x088616EC (s0,
 * 0x18). */
SFA_FUNC(0899582C, tail_b100_4e_16ec_18_or_19) {
    ARG(0) = c->r[16];
    c->r[5] = 0x4E; c->r[31] = 0x08995838u; f_0886B100(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08995848u; f_08861848(c); tail_s0_s1(c); return; }
    ARG(0) = (uint32_t)S8(c->r[17] + 73);
    int high = ARG(0) != 0;
    ARG(0) = 5;
    if (!high) {
        ARG(0) = (uint32_t)S8(c->r[17] + 696);
        int set = ARG(0) != 0;
        ARG(0) = 4;
        if (!set) {
            ARG(0) = (uint32_t)S16(c->r[16] + 22);
            c->r[5] = (uint32_t)S16(c->r[17] + 22);
            c->r[6] = *W(c->r[16] + 820);
            ARG(0) -= c->r[5];
            ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[6];
            high = ARG(0) != 0;
            ARG(0) = high ? 5 : 4;
        }
    }
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    if (high) { c->r[5] = 0x19; c->r[31] = 0x089958ACu; f_088616EC(c); }
    else { c->r[5] = 0x18; c->r[31] = 0x08995894u; f_088616EC(c); }
    tail_s0_s1(c);
}

/* (fighter): +77 cleared, y (+20) by +100 and +100 by +108; once +100 runs below zero, +7 one up,
 * +108 = -0x4000 and 0x088616EC (fighter, 0x2A + +194); until then +74 = 1 when +760 & 0x3FF is set and
 * 0x08861848 (0x20 frame). */
SFA_FUNC(089A10E0, rise_until_100_16ec_2a) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) *B(ARG(0) + 77) = 0;
    c->r[5] = *W(ARG(0) + 20);
    c->r[6] = *W(ARG(0) + 100);
    c->r[7] = *W(ARG(0) + 108);
    c->r[5] += c->r[6];
    *W(ARG(0) + 20) = c->r[5];
    c->r[5] = c->r[6] + c->r[7];
    *W(ARG(0) + 100) = c->r[5];
    if ((int32_t)c->r[5] >= 0) {
        c->r[5] = *H(ARG(0) + 760) & 0x3FF;
        int none = c->r[5] == 0;
        c->r[5] = 1;
        if (!none) *B(ARG(0) + 74) = 1;
        c->r[31] = 0x089A1130u; f_08861848(c);
        frame_out(c);
        return;
    }
    c->r[5] = *B(ARG(0) + 7);
    c->r[6] = (uint32_t)S8(ARG(0) + 194);
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[7] = 0xFFFFC000u;
    c->r[5] = c->r[6] + 0x2A;
    *W(ARG(0) + 108) = 0xFFFFC000u;
    c->r[5] &= 0xFFFF; c->r[31] = 0x089A1160u; f_088616EC(c);
    frame_out(c);
}

/* (fighter): v0 = 1 when its +386 is not above zero, its +366 has reached 144 and 0x0886C5D0 says so;
 * then steps 1, 0, 8, 0, +236 = 0xB, facing (+11) from +697 and +194 and +552 = 2; else v0 = 0 (s0, s1
 * kept, 0x20 frame). */
SFA_FUNC(089AAABC, try_start_8_c5d0_by_366) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] <= 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 366);
        ARG(0) = (int32_t)ARG(0) < 144;
        if (ARG(0) == 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x089AAAF4u; f_0886C5D0(c);
            int no = c->r[2] == 0;
            ARG(0) = 1;
            if (!no) {
                *B(c->r[16] + 4) = 1;
                ARG(0) = 8;
                *B(c->r[16] + 5) = 0;
                *B(c->r[16] + 6) = 8;
                *B(c->r[16] + 7) = 0;
                ARG(0) = 0xB;
                c->r[5] = (uint32_t)S8(c->r[16] + 697);
                *B(c->r[16] + 236) = 0xB;
                ARG(0) = 2;
                *B(c->r[16] + 11) = (uint8_t)c->r[5];
                *B(c->r[16] + 194) = 2;
                c->r[17] = 1;
                *B(c->r[16] + 552) = 2;
            }
        }
    }
    c->r[2] = c->r[17];
    tail_s0_s1(c);
}

/* (fighter): y (+20) by +100 and +100 by +108; while it is above its floor (+132), x (+16) by +96 its
 * way (+11) and +96 by +104, step 3 once +96 runs below zero; then 0x08861848 (0x20 frame). */
SFA_FUNC(089AB5E8, fall_drift_until_96_step_3) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 20);
    c->r[6] = *W(ARG(0) + 100);
    c->r[7] = *W(ARG(0) + 108);
    c->r[5] += c->r[6];
    *W(ARG(0) + 20) = c->r[5];
    c->r[5] = c->r[6] + c->r[7];
    c->r[6] = (uint32_t)S16(ARG(0) + 132);
    c->r[7] = (uint32_t)S16(ARG(0) + 22);
    *W(ARG(0) + 100) = c->r[5];
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[7];
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 11);
        c->r[6] = *W(ARG(0) + 96);
        c->r[5] = c->r[5] != 0 ? c->r[6] : 0 - c->r[6];
        c->r[7] = *W(ARG(0) + 16);
        c->r[8] = *W(ARG(0) + 104);
        c->r[5] = c->r[7] + c->r[5];
        *W(ARG(0) + 16) = c->r[5];
        c->r[5] = c->r[6] + c->r[8];
        *W(ARG(0) + 96) = c->r[5];
        if ((int32_t)c->r[5] < 0) {
            c->r[5] = 3;
            *B(ARG(0) + 7) = 3;
        }
    }
    c->r[31] = 0x089AB664u; f_08861848(c);
    frame_out(c);
}

/* (fighter): 0x088D3EC0; then unless its +76 is set, +7 one up, in the air (+73 = 1), its speeds set
 * (+96 0x30000 its way, +11; +104 0, +100 0x40000, +108 -0x6000) and 0x0886DDCC; else 0x0886DEC8 (s0
 * kept, 0x20 frame). */
SFA_FUNC(089BA764, f3ec0_unless_76_leap_ddcc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089BA778u; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x089BA7E0u; f_0886DEC8(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 1;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 73) = 1;
    *W(c->r[16] + 96) = 0x30000;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 100) = 0x40000;
    c->r[5] = 0xFFFFA000u;
    ARG(0) = *B(c->r[16] + 11);
    *W(c->r[16] + 108) = 0xFFFFA000u;
    if (ARG(0) == 0) {
        ARG(0) = 0 - *W(c->r[16] + 96);
        *W(c->r[16] + 96) = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089BA7D0u; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (obj): at step 0, by its owner (+88): when the owner's +123 is set, step 1 and +1 = 1; else unless the
 * owner's +76 is 0x11, +1 cleared and +4 one up; later 0x088D3B88 and, once bit 7 of its +75 is set,
 * +1 cleared and +4 one up (s0 kept, 0x20 frame). */
SFA_FUNC(089C40F4, by_owner_123_76_or_3b88) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = *W(c->r[16] + 88);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089C4158u; f_088D3B88(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = *B(c->r[16] + 4);
            *B(c->r[16] + 1) = 0;
            ARG(0) += 1;
            *B(c->r[16] + 4) = (uint8_t)ARG(0);
        }
        frame_s0_out(c);
        return;
    }
    c->r[6] = (uint32_t)S8(c->r[5] + 123);
    ARG(0) += 1;
    if (c->r[6] != 0) {
        c->r[5] = 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 1) = 1;
        frame_s0_out(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[5] + 76);
    c->r[5] = 0x11;
    if (ARG(0) != c->r[5]) {
        ARG(0) = *B(c->r[16] + 4);
        *B(c->r[16] + 1) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    frame_s0_out(c);
}

void f_089D8C40(Cpu *c); void f_08821AA8(Cpu *c);

/* (fighter): 0x088D3EC0; then once its linked obj (+228) reaches step 4 (+5), +7 up by two when the obj
 * is in the air (+73 is 1), else the obj's step 6, +7 one up and 0x0886163C (fighter, 0x32) (s0, s1
 * kept, 0x20 frame). */
SFA_FUNC(089C6604, f3ec0_by_link_5_163c_32) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 228); c->r[31] = 0x089C6620u; f_088D3EC0(c);
    ARG(0) = *B(c->r[17] + 5);
    ARG(0) = (int32_t)ARG(0) < 4;
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[17] + 73);
        c->r[5] = 1;
        int air = ARG(0) == c->r[5];
        ARG(0) = 6;
        if (air) {
            ARG(0) = *B(c->r[16] + 7) + 2u;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
        } else {
            *B(c->r[17] + 5) = 6;
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 0x32; c->r[31] = 0x089C665Cu; f_0886163C(c);
        }
    }
    tail_s0_s1(c);
}

/* (obj, rec): once the rec's +2 reaches the obj's +120, +5 one up, it turns round (+11; +96 negated when
 * it now faces left) and 0x089D8C40 (obj, +138); before that 0x08821AA8 (0x20 frame). */
SFA_FUNC(089CFCE4, by_120_turn_8c40_138) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 120) & 0xFF;
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] <<= 16;
    c->r[6] = (uint32_t)((int32_t)c->r[6] >> 16);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = 0x089CFD64u; f_08821AA8(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 5);
    c->r[6] = *B(ARG(0) + 11);
    c->r[5] += 1;
    c->r[6] ^= 1;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    *B(ARG(0) + 11) = (uint8_t)c->r[6];
    c->r[5] = *B(ARG(0) + 11);
    if (c->r[5] == 0) {
        c->r[5] = 0 - *W(ARG(0) + 96);
        *W(ARG(0) + 96) = c->r[5];
    }
    c->r[5] = (uint32_t)S8(ARG(0) + 138);
    c->r[5] <<= 24;
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> 24);
    c->r[5] &= 0xFFFF; c->r[31] = 0x089CFD50u; f_089D8C40(c);
    frame_out(c);
}

/* (obj): its count at +82 one down; once it runs below zero +5 one up, its floor (+132) its y (+22),
 * +11 cleared and 0x089D8C40 (obj, 0x29, or 0x24 when its +73 is 0x1E); before that 0x08821AA8; then
 * 0x088215C4 (s0 kept, 0x20 frame). */
SFA_FUNC(089D0B44, count_82_floor_8c40_29_or_24) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] -= 1;
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(0) >= 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089D0BB8u; f_08821AA8(c);
    } else {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        *H(c->r[16] + 132) = (uint16_t)c->r[5];
        *B(c->r[16] + 11) = 0;
        c->r[5] = (uint32_t)S8(c->r[16] + 73);
        ARG(0) = 0x29;
        c->r[6] = 0x1E;
        if (c->r[5] == c->r[6]) ARG(0) = 0x24;
        c->r[5] = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x089D0BA8u; f_089D8C40(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089D0BC0u; f_088215C4(c);
    frame_s0_out(c);
}

/* (obj, rec): once the rec's +2 reaches the obj's +119, +4 one up; before that the handler for its +5 at
 * table called with (obj, rec) and 0x08821424 (obj, rec) (s0, s1 kept, 0x20 frame). Two copies. */
static void by_119_handler_1424_at(Cpu *c, uint32_t table, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119) & 0xFF;
    c->r[7] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] <<= 16;
    c->r[6] = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[17];
    c->r[6] = (int32_t)c->r[7] < (int32_t)c->r[6];
    c->r[17] = ARG(0);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = c->r[5];
    if (c->r[6] == 0) {
        ARG(0) = *B(c->r[17] + 4) + 1u;
        *B(c->r[17] + 4) = (uint8_t)ARG(0);
        tail_s0_s1(c);
        return;
    }
    ARG(0) = *B(c->r[17] + 5);
    c->r[5] = table;
    ARG(0) <<= 2;
    ARG(0) += c->r[5];
    c->r[6] = *W(ARG(0));
    ARG(0) = c->r[17];
    c->r[5] = c->r[16]; c->r[31] = b[0]; rt_call_indirect(c, c->r[6]);
    ARG(0) = c->r[17]; c->r[5] = c->r[16]; c->r[31] = b[1]; f_08821424(c);
    tail_s0_s1(c);
}
SFA_FUNC(089DAB14, by_119_handler_6b24_1424) {
    static const uint32_t b[2] = { 0x089DAB7Cu, 0x089DAB88u };
    by_119_handler_1424_at(c, 0x08AB6B24u, b);
}
SFA_FUNC(089DB10C, by_119_handler_6c54_1424) {
    static const uint32_t b[2] = { 0x089DB174u, 0x089DB180u };
    by_119_handler_1424_at(c, 0x08AB6C54u, b);
}

/* (obj, rec): once the rec's +2 reaches the obj's +119, +4 one up; before that, at step 0 (+4), y (+22)
 * up by 6 and, below 128, the rec's +160 down by 4, else +5 one up; then 0x08821424 (0x20 frame). */
SFA_FUNC(089DB688, by_119_rise_6_160_1424) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119) & 0xFF;
    c->r[7] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] <<= 16;
    c->r[6] = (uint32_t)((int32_t)c->r[6] >> 16);
    c->r[7] = (int32_t)c->r[7] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] = *B(ARG(0) + 4);
    if (c->r[7] == 0) {
        c->r[5] = c->r[6] + 1;
        *B(ARG(0) + 4) = (uint8_t)c->r[5];
        frame_out(c);
        return;
    }
    if (c->r[6] == 0) {
        c->r[6] = (uint32_t)S16(ARG(0) + 22) + 6;
        *H(ARG(0) + 22) = (uint16_t)c->r[6];
        c->r[6] = (uint32_t)S16(ARG(0) + 22);
        c->r[6] = (int32_t)c->r[6] < 128;
        if (c->r[6] == 0) {
            c->r[5] = *B(ARG(0) + 5) + 1u;
            *B(ARG(0) + 5) = (uint8_t)c->r[5];
        } else {
            c->r[6] = (uint32_t)S16(c->r[5] + 160) - 4;
            *H(c->r[5] + 160) = (uint16_t)c->r[6];
        }
    }
    c->r[31] = 0x089DB708u; f_08821424(c);
    frame_out(c);
}

void f_088D5E7C(Cpu *c); void f_08823338(Cpu *c); void f_0880A6CC(Cpu *c); void f_08837690(Cpu *c);
void f_08887AFC(Cpu *c);

/* (): flags cleared: 0x092E29F8..FA, 0x092E2898..99, 0x092E2488..8B, 0x092E22F8..F9, 0x095177C0..C1
 * and the eight at 0x092E29A8 (leaf). */
SFA_FUNC(08822568, clear_flag_blocks) {
    ARG(0) = 0x092E0000u;
    c->r[5] = ARG(0) + 0x29F8;
    *B(c->r[5] + 2) = 0;
    *B(c->r[5] + 1) = 0;
    *B(ARG(0) + 10744) = 0;
    c->r[5] = ARG(0) + 0x2898;
    *B(c->r[5] + 1) = 0;
    *B(ARG(0) + 10392) = 0;
    c->r[5] = ARG(0) + 0x2488;
    *B(c->r[5] + 3) = 0;
    *B(c->r[5] + 2) = 0;
    *B(c->r[5] + 1) = 0;
    *B(ARG(0) + 9352) = 0;
    c->r[5] = ARG(0) + 0x22F8;
    *B(c->r[5] + 1) = 0;
    *B(ARG(0) + 8952) = 0;
    ARG(0) = 0x09510000u;
    *B(ARG(0) + 30657) = 0;
    *B(ARG(0) + 30656) = 0;
    ARG(0) = 0x092E29B0u;
    c->r[5] = 8;
    int more;
    do {
        ARG(0) -= 1;
        c->r[5] -= 1;
        more = c->r[5] != 0;
        *B(ARG(0)) = 0;
    } while (more);
}

/* The end of a routine with s0..s2 kept in a 0x30 frame (s2 a rec): its +4 one up and +6 cleared; then
 * +4 one up more when s0's +472 is set, else unless 0x088D5E7C says so 0x08823338 (0x10, 0) and (0x10,
 * 1); then 0x0880A6CC (0x089FE0D0, 2, 0x58, 5, 0xB), 0x08837690 and 0x08887AFC (the same end as
 * 0x08830BE0). */
SFA_FUNC(08830B48, tail_rec_4_5e7c_a6cc_7690_7afc_b) {
    ARG(0) = *H(c->r[18] + 4);
    *H(c->r[18] + 6) = 0;
    ARG(0) += 1;
    *H(c->r[18] + 4) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 472);
    if (ARG(0) != 0) {
        ARG(0) = *H(c->r[18] + 4) + 1u;
        *H(c->r[18] + 4) = (uint16_t)ARG(0);
    } else {
        c->r[31] = 0x08830B7Cu; f_088D5E7C(c);
        if (c->r[2] == 0) {
            ARG(0) = 0x10; c->r[5] = 0; c->r[31] = 0x08830B90u; f_08823338(c);
            ARG(0) = 0x10; c->r[5] = 1; c->r[31] = 0x08830B9Cu; f_08823338(c);
        }
    }
    c->r[5] = 2;
    c->r[6] = 0x58;
    c->r[7] = 5;
    c->r[8] = 0xB;
    ARG(0) = 0x089FE0D0u; c->r[31] = 0x08830C50u; f_0880A6CC(c);
    c->r[31] = 0x08830C58u; f_08837690(c);
    c->r[31] = 0x08830C60u; f_08887AFC(c);
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

/* (side, view, rec): the view's +46 the rec's +909 & 0x1F, the side's +73 = 3, the fighter for the side
 * (0x092E3EA0, or 0x092E4338 by bit 0 of its +53) +432 set by bit 7 of the rec's +909, and the screen
 * words at 0x09524A68 set to (+46 * 8, 0x280, 0) (leaf). */
SFA_FUNC(08839014, set_view_by_909) {
    c->r[7] = (uint32_t)S8(ARG(0) + 53) & 1;
    c->r[7] = c->r[7] != 0 ? 0x092E4338u : 0x092E3EA0u;
    c->r[8] = (uint32_t)S8(c->r[6] + 909);
    c->r[9] = ARG(0);
    ARG(0) = c->r[8] & 0x1F;
    *H(c->r[5] + 46) = (uint16_t)ARG(0);
    c->r[8] = 3;
    *B(c->r[9] + 73) = 3;
    c->r[6] = (uint32_t)S8(c->r[6] + 909) & 0x80;
    ARG(0) = c->r[7];
    if (c->r[6] != 0) {
        c->r[6] = 1;
        *B(ARG(0) + 432) = 1;
    } else {
        *B(ARG(0) + 432) = 0;
    }
    ARG(0) = (uint32_t)S16(c->r[5] + 46) << 3;
    c->r[5] = 0x09520000u;
    *H(c->r[5] + 19048) = (uint16_t)ARG(0);
    c->r[6] = 0x280;
    ARG(0) = c->r[5] + 0x4A68;
    *H(ARG(0) + 2) = 0x280;
    *H(ARG(0) + 4) = 0;
}

/* (menu): +93 = 1 and the three 4-byte rows at 0x08B0263C, 0x08B02640, 0x08B02644 copied to +36, +42,
 * +48 (leaf). */
SFA_FUNC(08843034, copy_three_rows_263c) {
    c->r[5] = 1;
    *B(ARG(0) + 93) = 1;
    c->r[5] = 0x08B00000u;
    c->r[6] = *B(c->r[5] + 9788);
    c->r[7] = 0x08B00000u;
    *B(ARG(0) + 36) = (uint8_t)c->r[6];
    c->r[6] = *B(c->r[7] + 9792);
    c->r[8] = 0x08B00000u;
    *B(ARG(0) + 42) = (uint8_t)c->r[6];
    c->r[6] = *B(c->r[8] + 9796);
    c->r[5] += 0x263C;
    *B(ARG(0) + 48) = (uint8_t)c->r[6];
    c->r[7] += 0x2640;
    c->r[8] += 0x2644;
    for (int k = 1; k < 4; k++) {
        c->r[6] = *B(c->r[5] + k);
        *B(ARG(0) + 36 + k) = (uint8_t)c->r[6];
        c->r[6] = *B(c->r[7] + k);
        *B(ARG(0) + 42 + k) = (uint8_t)c->r[6];
        c->r[6] = *B(c->r[8] + k);
        *B(ARG(0) + 48 + k) = (uint8_t)c->r[6];
    }
    c->r[6] = *B(c->r[8] + 2);
    c->r[5] = *B(c->r[8] + 3);
}

/* (menu): +128 one up, +93 = 1, +55 = mode, +56, +1, +3, +12, +24 and the rows at +36, +42, +48 cleared,
 * +98 = 0xFF, +136 = 0x80, +14 = 0x60 and +26 = 0x10 (leaf). Two copies. */
static void menu_reset_rows_at(Cpu *c, uint32_t mode) {
    c->r[5] = *B(ARG(0) + 128) + 1u;
    c->r[6] = 1;
    *B(ARG(0) + 128) = (uint8_t)c->r[5];
    c->r[5] = mode;
    *B(ARG(0) + 93) = 1;
    *B(ARG(0) + 55) = (uint8_t)mode;
    *B(ARG(0) + 56) = 0;
    *B(ARG(0) + 1) = 0;
    *B(ARG(0) + 3) = 0;
    *H(ARG(0) + 12) = 0;
    *H(ARG(0) + 24) = 0;
    for (int k = 0; k < 4; k++) {
        *B(ARG(0) + 36 + k) = 0;
        *B(ARG(0) + 42 + k) = 0;
        *B(ARG(0) + 48 + k) = 0;
    }
    c->r[5] = 0xFF;
    c->r[6] = 0x80;
    *H(ARG(0) + 98) = 0xFF;
    c->r[5] = 0x60;
    *B(ARG(0) + 136) = 0x80;
    c->r[6] = 0x10;
    *H(ARG(0) + 14) = 0x60;
    *H(ARG(0) + 26) = 0x10;
}
SFA_FUNC(088458B0, menu_reset_rows_6) { menu_reset_rows_at(c, 6); }
SFA_FUNC(08845BEC, menu_reset_rows_5) { menu_reset_rows_at(c, 5); }

void f_08862F28(Cpu *c); void f_0887B6B8(Cpu *c); void f_0887B7CC(Cpu *c); void f_0887B1A8(Cpu *c);
void f_08823304(Cpu *c); void f_0880AEA8(Cpu *c); void f_0880A39C(Cpu *c); void f_08821F9C(Cpu *c);
void f_0880ABD4(Cpu *c);

/* (obj): +4 one up, +14, +9, +1, +11 cleared, +12 = 1, +13 = 0x11, +24 = 7, +86 = 0x1C, +148 = 3, +164
 * cleared, and placed at (0xC0, 0x38) with +84 = 0x27, or (0xC0, 0x2C) with +84 = 8 when its +76 is set
 * (leaf). */
SFA_FUNC(088465E0, place_menu_obj_by_76) {
    c->r[5] = *B(ARG(0) + 4);
    *B(ARG(0) + 14) = 0;
    c->r[5] += 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    *B(ARG(0) + 9) = 0;
    c->r[5] = 1;
    *B(ARG(0) + 1) = 0;
    c->r[6] = 0x11;
    *B(ARG(0) + 12) = 1;
    *B(ARG(0) + 13) = 0x11;
    c->r[5] = 7;
    *B(ARG(0) + 11) = 0;
    c->r[6] = 0x1C;
    *H(ARG(0) + 24) = 7;
    c->r[5] = 3;
    *H(ARG(0) + 86) = 0x1C;
    *W(ARG(0) + 148) = 3;
    c->r[6] = (uint32_t)S8(ARG(0) + 76);
    *W(ARG(0) + 164) = 0;
    int set = c->r[6] != 0;
    c->r[5] = 0xC0;
    *H(ARG(0) + 18) = 0xC0;
    if (set) {
        c->r[6] = 0x2C;
        c->r[5] = 8;
        *H(ARG(0) + 22) = 0x2C;
        *H(ARG(0) + 84) = 8;
    } else {
        c->r[6] = 0x38;
        c->r[5] = 0x27;
        *H(ARG(0) + 22) = 0x38;
        *H(ARG(0) + 84) = 0x27;
    }
}

/* The end of a routine with s0..s2 kept in a 0x20 frame (s0 a fighter, s1 the other, s2 a width): the
 * overlap a0 + 2 * (a1 + s2) - 0x180; when it is not below zero, x (+18) = a2 - it, +238 = 2 and
 * 0x08862F28 (s0, s1, it); then when +238 is set, bit 7 of its +73 is set and +592 is clear, +592 = 1. */
SFA_FUNC(08862E98, tail_push_apart_2f28_592) {
    c->r[5] <<= 1;
    c->r[7] = c->r[18] << 1;
    c->r[5] += c->r[7];
    ARG(0) = c->r[5] + ARG(0);
    ARG(0) = (uint32_t)(int32_t)(int16_t)ARG(0);
    ARG(0) -= 0x180;
    ARG(0) = (uint32_t)(int32_t)(int16_t)ARG(0);
    c->r[7] = ARG(0);
    if ((int32_t)ARG(0) >= 0) {
        ARG(0) = c->r[6] - c->r[7];
        c->r[5] = 2;
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        *B(c->r[16] + 238) = 2;
        ARG(0) = c->r[16];
        c->r[5] = c->r[17];
        c->r[6] = c->r[7]; c->r[31] = 0x08862EE4u; f_08862F28(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 238);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 73) & 0x80;
        if (ARG(0) != 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 592);
            int set = ARG(0) != 0;
            ARG(0) = 1;
            if (!set) *B(c->r[16] + 592) = 1;
        }
    }
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): 0x0887B7CC when 0x0887B6B8 says so; else 0x0887B1A8 when its +6 or +506 is clear, when
 * (+506 one down) its +490 is below its +508, or when its +78 and +238 are both set (s0 kept, 0x20
 * frame). */
SFA_FUNC(0887ADAC, b6b8_b7cc_or_b1a8_by_506) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0887ADC0u; f_0887B6B8(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0887ADD0u; f_0887B7CC(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 6);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0887ADE8u; f_0887B1A8(c); frame_s0_out(c); return; }
    ARG(0) = (uint32_t)S16(c->r[16] + 506);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0887AE00u; f_0887B1A8(c); frame_s0_out(c); return; }
    c->r[5] = (uint32_t)S16(c->r[16] + 490);
    ARG(0) -= 1;
    c->r[6] = (uint32_t)S16(c->r[16] + 508);
    *H(c->r[16] + 506) = (uint16_t)ARG(0);
    ARG(0) = (int32_t)c->r[5] < (int32_t)c->r[6];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0887AE28u; f_0887B1A8(c); frame_s0_out(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 238);
        if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0887AE4Cu; f_0887B1A8(c); }
    }
    frame_s0_out(c);
}

/* (obj): 0x0880A6CC (the word for its +3 at 0x08A2522C, 3, x +18, y +22, 3), then (0x089FEF28, 2, 0x60,
 * 0x20, 0xB), (0x089FEF38, 3, 0x60, 0x3C, 6) and (0x089FEF3C, 3, 0x108, 0x3C, 1) (0x30 frame). */
SFA_FUNC(08884098, draw_by_3_and_three_a6cc) {
    c->r[29] -= 0x30;
    c->r[5] = *B(ARG(0) + 3);
    c->r[6] = 0x08A25238u;
    c->r[5] <<= 2;
    c->r[5] += c->r[6];
    c->r[6] = (uint32_t)S16(ARG(0) + 18);
    c->r[7] = (uint32_t)S16(ARG(0) + 22);
    ARG(0) = *W(c->r[5] - 12);
    c->r[5] = 3;
    *W(c->r[29] + 32) = c->r[31];
    c->r[8] = 3; c->r[31] = 0x088840CCu; f_0880A6CC(c);
    c->r[5] = 2; c->r[6] = 0x60; c->r[7] = 0x20; c->r[8] = 0xB;
    ARG(0) = 0x089FEF28u; c->r[31] = 0x088840E8u; f_0880A6CC(c);
    c->r[5] = 3; c->r[6] = 0x60; c->r[7] = 0x3C; c->r[8] = 6;
    ARG(0) = 0x089FEF38u; c->r[31] = 0x08884104u; f_0880A6CC(c);
    c->r[5] = 3; c->r[6] = 0x108; c->r[7] = 0x3C; c->r[8] = 1;
    ARG(0) = 0x089FEF3Cu; c->r[31] = 0x08884120u; f_0880A6CC(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (): 0x08823304, 0x08823338 (0xF, k) for each of the four whose byte at 0x095176F9 is 4 or more, then
 * 0x08823338 (6, k) for k 0x10..0x14 and 0x19 while each answers (s0, s1 kept, 0x20 frame). */
SFA_FUNC(088BF854, objects_by_76f9_and_6_run) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[31] = 0x088BF86Cu; f_08823304(c);
    c->r[17] = 0;
    c->r[16] = 0x09510000u;
    int more;
    do {
        ARG(0) = (uint32_t)S8(c->r[16] + 30457);
        ARG(0) = (int32_t)ARG(0) < 4;
        int low = ARG(0) != 0;
        c->r[5] = c->r[17] & 0xFF;
        if (!low) { ARG(0) = 0xF; c->r[31] = 0x088BF88Cu; f_08823338(c); }
        c->r[17] += 1;
        ARG(0) = (int32_t)c->r[17] < 4;
        more = ARG(0) != 0;
        ARG(0) = 6;
    } while (more);
    static const uint32_t kinds[6] = { 0x10, 0x11, 0x12, 0x13, 0x14, 0x19 };
    static const uint32_t backs[6] = { 0x088BF8A4u, 0x088BF8B4u, 0x088BF8C4u, 0x088BF8D4u,
                                       0x088BF8E4u, 0x088BF8F4u };
    for (int k = 0; k < 6; k++) {
        c->r[5] = kinds[k]; c->r[31] = backs[k]; f_08823338(c);
        if (k == 5) break;
        int no = c->r[2] == 0;
        ARG(0) = 6;
        if (no) break;
    }
    tail_s0_s1(c);
}

/* The end of a routine with s0..s4 kept in a 0x40 frame (s1, s3 the two fighters, s0 a flag): 0x0880AEA8
 * (0, a2 + a1 * 0xA0, 0, s4, 3), both fighters' +373 = s0 and +424, +336, +1 cleared, the bytes at
 * 0x092E4C69 and 0x092E47D1 cleared, then 0x0880A39C, 0x08821F9C and 0x0880ABD4. */
SFA_FUNC(088D2358, tail_aea8_reset_pair_a39c) {
    ARG(0) = c->r[5] << 7;
    c->r[5] <<= 5;
    c->r[5] = ARG(0) + c->r[5];
    c->r[5] = c->r[6] + c->r[5];
    ARG(0) = 0;
    c->r[6] = 0;
    c->r[7] = c->r[20];
    c->r[8] = 3; c->r[31] = 0x088D237Cu; f_0880AEA8(c);
    *B(c->r[17] + 373) = (uint8_t)c->r[16];
    *B(c->r[19] + 373) = (uint8_t)c->r[16];
    *H(c->r[19] + 424) = 0;
    *H(c->r[17] + 424) = 0;
    *B(c->r[19] + 336) = 0;
    *B(c->r[17] + 336) = 0;
    ARG(0) = 0x092E4C68u;
    *B(ARG(0) + 1) = 0;
    ARG(0) = 0x092E47D0u;
    *B(ARG(0) + 1) = 0;
    *B(c->r[19] + 1) = 0;
    *B(c->r[17] + 1) = 0; c->r[31] = 0x088D24A0u; f_0880A39C(c);
    c->r[31] = 0x088D24A8u; f_08821F9C(c);
    c->r[31] = 0x088D24B0u; f_0880ABD4(c);
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 52);
    c->r[29] += 0x40;
}

void f_088DD114(Cpu *c);

/* (rec): v0 = 1 when each of the flags at +254 up to a limit is set: 8 of them, or for modes 2 and 3
 * (+43) 4, 6 or 8 by 0x088DD114's answer (below 4, below 6, else) (s0, s1 kept, 0x10 frame). */
SFA_FUNC(088E54AC, all_flags_254_by_mode) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 43);
    *W(c->r[29] + 4) = c->r[17];
    c->r[17] = 1;
    c->r[6] = 2;
    *W(c->r[29] + 8) = c->r[31];
    int two = c->r[5] == c->r[6];
    ARG(0) = 7;
    int ask = two;
    if (!two) {
        c->r[6] = 3;
        ask = c->r[5] == c->r[6];
    }
    if (ask) {
        c->r[31] = 0x088E54E8u; f_088DD114(c);
        c->r[5] = c->r[2];
        c->r[6] = (int32_t)c->r[5] < 4;
        ARG(0) = 3;
        if (c->r[6] == 0) {
            ARG(0) = 7;
            c->r[5] = (int32_t)c->r[5] < 6;
            if (c->r[5] != 0) ARG(0) = 5;
        }
    }
    if ((int32_t)ARG(0) >= 0) {
        int more;
        do {
            c->r[5] = ARG(0) + c->r[16];
            c->r[5] = (uint32_t)S8(c->r[5] + 254);
            ARG(0) -= 1;
            more = (int32_t)ARG(0) >= 0;
            c->r[17] &= c->r[5];
        } while (more);
    }
    c->r[2] = c->r[17];
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[31] = *W(c->r[29] + 8);
    c->r[29] += 0x10;
}

/* (fighter): x (+16) by +96 and +96 by +104; once it passes its target x (+100, by the sign of +96), step
 * 6 (+6), x the target, +82 = 0x3E and its x, y (+18, +22) kept at +0x334; else 0x08861848 (0x20
 * frame). */
SFA_FUNC(088F6820, slide_to_100_mark_334) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = *W(ARG(0) + 104);
    c->r[5] += c->r[6];
    *W(ARG(0) + 16) = c->r[5];
    c->r[7] = c->r[6] + c->r[7];
    *W(ARG(0) + 96) = c->r[7];
    c->r[6] = 1;
    c->r[5] = *W(ARG(0) + 100);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[7] < 0) c->r[6] = 0xFFFFFFFFu;
    c->r[7] = *W(ARG(0) + 16);
    c->r[7] = c->r[5] - c->r[7];
    c->r[6] ^= c->r[7];
    int before = (int32_t)c->r[6] >= 0;
    c->r[6] = 6;
    if (before) { c->r[31] = 0x088F68A0u; f_08861848(c); frame_out(c); return; }
    *B(ARG(0) + 6) = 6;
    c->r[7] = 0x3E;
    *W(ARG(0) + 16) = c->r[5];
    *H(ARG(0) + 82) = 0x3E;
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    c->r[6] = ARG(0) + 0x334;
    *H(c->r[6]) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)S16(ARG(0) + 22);
    *H(c->r[6] + 2) = (uint16_t)ARG(0);
    frame_out(c);
}

/* (fighter): at step 0, +262 and +7 = 1, +254 one down unless its +80 is set, +235 = 1, +696 cleared and
 * 0x088616EC (fighter, 2); later 0x0886469C once bit 7 of its +75 is set, else when its +77 is set +77
 * cleared and the byte at 0x092E124B = 0x18, and 0x08861848 (0x20 frame). */
SFA_FUNC(088FA348, start_16ec_2_or_469c_or_1848) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    int later = c->r[5] != 0;
    c->r[5] = 1;
    if (!later) {
        *B(ARG(0) + 262) = 1;
        c->r[6] = (uint32_t)S8(ARG(0) + 80);
        *B(ARG(0) + 7) = 1;
        if (c->r[6] == 0) {
            c->r[6] = (uint32_t)S8(ARG(0) + 254) - 1;
            *B(ARG(0) + 254) = (uint8_t)c->r[6];
        }
        *B(ARG(0) + 235) = 1;
        *B(ARG(0) + 696) = 0;
        c->r[5] = 2; c->r[31] = 0x088FA388u; f_088616EC(c);
        frame_out(c);
        return;
    }
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    if ((int32_t)c->r[5] < 0) { c->r[31] = 0x088FA3A8u; f_0886469C(c); frame_out(c); return; }
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 0x092E0000u;
    if (c->r[5] != 0) {
        *B(ARG(0) + 77) = 0;
        c->r[5] = 0x18;
        c->r[6] += 0x1228;
        *B(c->r[6] + 35) = 0x18;
    }
    c->r[31] = 0x088FA3D4u; f_08861848(c);
    frame_out(c);
}

/* (fighter): step 0xB and 0x088616EC (fighter, 0x1A) when bit 7 of its +75 is set or (with +76 and +77
 * clear) its +194 is below 2; with +76 or +77 set 0x08861848; else by bits 4..6 of +760, +7 one up and
 * 0x088616EC (fighter, 0x17), or 0x08861848 (0x20 frame). */
SFA_FUNC(088FEAD8, by_75_76_77_194_760_16ec_b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int go_b = (int32_t)c->r[5] < 0;
    c->r[5] = 0xB;
    if (!go_b) {
        c->r[5] = (uint32_t)S8(ARG(0) + 76);
        c->r[6] = (uint32_t)S8(ARG(0) + 77);
        c->r[5] |= c->r[6];
        if (c->r[5] != 0) { c->r[31] = 0x088FEB54u; f_08861848(c); frame_out(c); return; }
        c->r[5] = (uint32_t)S8(ARG(0) + 194);
        c->r[5] = (int32_t)c->r[5] < 2;
        go_b = c->r[5] != 0;
        c->r[5] = 0xB;
        if (!go_b) {
            c->r[5] = *H(ARG(0) + 760) & 0x70;
            if (c->r[5] == 0) { c->r[31] = 0x088FEB28u; f_08861848(c); frame_out(c); return; }
            c->r[6] = *B(ARG(0) + 7);
            c->r[5] = 0x17;
            c->r[6] += 1;
            *B(ARG(0) + 7) = (uint8_t)c->r[6]; c->r[31] = 0x088FEB70u; f_088616EC(c);
            frame_out(c);
            return;
        }
    }
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x1A; c->r[31] = 0x088FEB40u; f_088616EC(c);
    frame_out(c);
}

/* (fighter): step 0xB and 0x088616EC (fighter, 0x19) when bit 7 of its +75 is set, (with +76 and +77
 * clear) its +194 is clear, or (+290 one down) bit 7 of +290 is clear; with +76 or +77 set 0x08861848;
 * else +7 one up and 0x088616EC (fighter, 0x16) (0x20 frame). */
SFA_FUNC(088FEC84, by_75_76_77_194_290_16ec) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int go_b = (int32_t)c->r[5] < 0;
    c->r[5] = 0xB;
    if (!go_b) {
        c->r[5] = (uint32_t)S8(ARG(0) + 76);
        c->r[6] = (uint32_t)S8(ARG(0) + 77);
        c->r[5] |= c->r[6];
        if (c->r[5] != 0) { c->r[31] = 0x088FECF8u; f_08861848(c); frame_out(c); return; }
        c->r[5] = (uint32_t)S8(ARG(0) + 194);
        go_b = c->r[5] == 0;
        c->r[5] = 0xB;
        if (!go_b) {
            c->r[5] = *H(ARG(0) + 290) - 1u;
            *H(ARG(0) + 290) = (uint16_t)c->r[5];
            c->r[5] = *H(ARG(0) + 290) & 0x80;
            if (c->r[5] != 0) {
                c->r[6] = *B(ARG(0) + 7);
                c->r[5] = 0x16;
                c->r[6] += 1;
                *B(ARG(0) + 7) = (uint8_t)c->r[6]; c->r[31] = 0x088FED14u; f_088616EC(c);
                frame_out(c);
                return;
            }
            c->r[5] = 0xB;
        }
    }
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x19; c->r[31] = 0x088FECE4u; f_088616EC(c);
    frame_out(c);
}

/* (fighter): at step 0, step 1, +262 = 1, +254 one down unless its +80 is set, +696 and +235 cleared and
 * 0x088616EC (fighter, 0x25, 0x26 with bit 1 of +290); later 0x0886469C when bit 7 of its +75 is set,
 * else 0x08861848 (0x20 frame). */
SFA_FUNC(088FEEB8, start_16ec_25_by_290_or_469c) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    int later = c->r[5] != 0;
    c->r[5] += 1;
    if (later) {
        c->r[5] = (uint32_t)S8(ARG(0) + 75);
        if ((int32_t)c->r[5] < 0) { c->r[31] = 0x088FEF30u; f_0886469C(c); }
        else { c->r[31] = 0x088FEF44u; f_08861848(c); }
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
    c->r[6] = *H(ARG(0) + 290);
    *B(ARG(0) + 235) = 0;
    c->r[5] = 0x25;
    c->r[6] &= 2;
    if (c->r[6] != 0) c->r[5] = 0x26;
    c->r[31] = 0x088FEF10u; f_088616EC(c);
    frame_out(c);
}

void f_0891E914(Cpu *c);

/* (fighter): +82 kept to its low byte with 0x3C00 set, +6 one up, +692 picked from 0x08A4BBF4 by
 * 0x08821368 & 0xF when it is clear, then 0x0886163C (fighter, the byte for +692 at 0x08A4BC04) (s0
 * kept, 0x20 frame). */
SFA_FUNC(08900090, pick_692_by_bbf4_163c_by_bc04) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    c->r[6] = *B(ARG(0) + 6);
    c->r[5] &= 0xFF;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = c->r[6] + 1;
    c->r[6] = (uint32_t)S16(ARG(0) + 82);
    *B(ARG(0) + 6) = (uint8_t)c->r[5];
    c->r[5] = c->r[6] | 0x3C00;
    c->r[6] = (uint32_t)S8(ARG(0) + 692);
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[6] == 0) {
        c->r[31] = 0x089000D4u; f_08821368(c);
        c->r[5] = 0x08A4BBF4u;
        ARG(0) = (c->r[2] & 0xF) + c->r[5];
        ARG(0) = *B(ARG(0));
        *B(c->r[16] + 692) = (uint8_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 692) & 0xFF;
    c->r[5] = 0x08A4BC04u;
    ARG(0) += c->r[5];
    c->r[5] = *B(ARG(0));
    ARG(0) = c->r[16]; c->r[31] = 0x0890010Cu; f_0886163C(c);
    frame_s0_out(c);
}

/* (fighter): +696 cleared and 0x08861848; then by its +77: above zero, in the air (+73 = 1); zero, step
 * 3, in the air, +696 cleared and its speeds set (+96 0x18000 when its +11 is clear, else -0x18000;
 * +100 0x78000, +104 0, +108 -0x6800) (s0 kept, 0x20 frame). */
SFA_FUNC(08901524, f1848_by_77_hop_18000) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    *B(c->r[16] + 696) = 0; c->r[31] = 0x0890153Cu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) > 0) {
        ARG(0) = 1;
        *B(c->r[16] + 73) = 1;
        frame_s0_out(c);
        return;
    }
    int neg = ARG(0) != 0;
    ARG(0) = 3;
    if (neg) { frame_s0_out(c); return; }
    c->r[5] = 1;
    *B(c->r[16] + 7) = 3;
    *B(c->r[16] + 73) = 1;
    *B(c->r[16] + 696) = 0;
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0x78000;
    c->r[5] = 0xFFFF9800u;
    *W(c->r[16] + 100) = 0x78000;
    *W(c->r[16] + 108) = 0xFFFF9800u;
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = c->r[5] == 0 ? 0x18000u : 0xFFFE8000u;
    *W(c->r[16] + 96) = ARG(0);
    frame_s0_out(c);
}

/* (fighter): its count at +0x336 one down; once it runs below zero +7 one up, +100 = -0x100000, +104 and
 * +96 cleared and 0x088616EC (fighter, 0xB); until then x (+16) 0x4000 its way (+11), y (+20) up by
 * 0x4000 and 0x08861848 (0x20 frame). */
SFA_FUNC(0890B174, count_336_drift_or_16ec_b) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x334;
    c->r[6] = (uint32_t)S8(c->r[5] + 2) - 1;
    c->r[7] = c->r[6] << 24;
    *B(c->r[5] + 2) = (uint8_t)c->r[6];
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 24);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(ARG(0) + 7);
        c->r[6] = 0xFFF00000u;
        c->r[5] += 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        *W(ARG(0) + 100) = 0xFFF00000u;
        *W(ARG(0) + 104) = 0;
        *W(ARG(0) + 96) = 0;
        c->r[5] = 0xB; c->r[31] = 0x0890B1C0u; f_088616EC(c);
        frame_out(c);
        return;
    }
    c->r[6] = *B(ARG(0) + 11);
    c->r[5] = *W(ARG(0) + 16);
    c->r[5] += c->r[6] != 0 ? 0x4000u : 0xFFFFC000u;
    *W(ARG(0) + 16) = c->r[5];
    c->r[6] = *W(ARG(0) + 20) + 0x4000;
    *W(ARG(0) + 20) = c->r[6]; c->r[31] = 0x0890B1F8u; f_08861848(c);
    frame_out(c);
}

/* (fighter): 0x08861848 until bit 7 of its +75 is set and its count at +82 runs below zero; then +7 one
 * up, +96 = 0x28000 (-0x28000 when its +337 is set) and 0x0886163C (fighter, 2) (0x20 frame). */
SFA_FUNC(0890EA90, by_75_count_82_push_163c_2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 0x80;
    if (c->r[5] == 0) { c->r[31] = 0x0890EB1Cu; f_08861848(c); frame_out(c); return; }
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x0890EB08u; f_08861848(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 7);
    c->r[6] = (uint32_t)S8(ARG(0) + 337);
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = c->r[6] == 0 ? 0x28000u : 0xFFFD8000u;
    *W(ARG(0) + 96) = c->r[5];
    c->r[5] = 2; c->r[31] = 0x0890EAF4u; f_0886163C(c);
    frame_out(c);
}

/* (obj): +9 = 1, it sits on its owner (+88: x +18, y +22, +11), then 7 forward and 5 down, +78 = 10 +
 * 0x08821368 & 0x1F and 0x0891E914 (obj, 3) (s0 kept, 0x20 frame). */
SFA_FUNC(0891E108, on_owner_78_by_1368_e914_3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    c->r[5] = *W(c->r[16] + 88);
    *B(c->r[16] + 9) = 1;
    ARG(0) = (uint32_t)S16(c->r[5] + 18);
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[5] + 22);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    c->r[5] = *B(c->r[5] + 11);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    c->r[5] = *B(c->r[16] + 11);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) += c->r[5] != 0 ? 0xFFFFFFF9u : 7u;
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 22) - 5;
    *H(c->r[16] + 22) = (uint16_t)ARG(0); c->r[31] = 0x0891E16Cu; f_08821368(c);
    ARG(0) = (c->r[2] & 0x1F) + 0xA;
    *B(c->r[16] + 78) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 3; c->r[31] = 0x0891E184u; f_0891E914(c);
    frame_s0_out(c);
}

/* (fighter): a pending +77 cleared with +656 = 0x1F; then when bit 7 of its +75 is set, +7 one up, it
 * takes its owner's (+92) x (+18) and facing (+11), steps 0x70 back from it and 0x088616EC (fighter,
 * 0x1C); else 0x08861848 (0x20 frame). */
SFA_FUNC(08922E08, by_75_behind_owner_16ec_1c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    int none = c->r[5] == 0;
    c->r[5] = 0x1F;
    if (!none) {
        *B(ARG(0) + 77) = 0;
        *B(ARG(0) + 656) = 0x1F;
    }
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x08922E8Cu; f_08861848(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 7);
    c->r[6] = *W(ARG(0) + 92);
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[6] + 18);
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[6] = *B(c->r[6] + 11);
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    *B(ARG(0) + 11) = (uint8_t)c->r[6];
    c->r[6] = *B(ARG(0) + 11);
    c->r[5] += c->r[6] != 0 ? 0xFFFFFF90u : 0x70u;
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = 0x1C; c->r[31] = 0x08922E78u; f_088616EC(c);
    frame_out(c);
}

void f_08837098(Cpu *c); void f_08821A64(Cpu *c); void f_08931038(Cpu *c); void f_08867708(Cpu *c);
void f_08939A98(Cpu *c); void f_0886E17C(Cpu *c);

/* (fighter): +7 one up, +262 = 1, 0x0886CA2C (fighter, 7), 0x08837098, +104 = -0x8000, +108 = -0x6000,
 * +96 and +100 from the pair of words for its +194 at 0x08A6A43C and 0x088616EC (fighter, 0x2F + +194)
 * (s0 kept, 0x20 frame). */
SFA_FUNC(0892694C, start_ca2c_7_leap_by_194_16ec_2f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 262) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 7; c->r[31] = 0x0892697Cu; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08926984u; f_08837098(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0xFFFF8000u;
    c->r[6] = 0xFFFFA000u;
    *W(c->r[16] + 104) = 0xFFFF8000u;
    *W(c->r[16] + 108) = 0xFFFFA000u;
    c->r[5] = ARG(0) << 3;
    c->r[6] = 0x08A6A43Cu;
    c->r[5] += c->r[6];
    c->r[6] = *W(c->r[5]);
    *W(c->r[16] + 96) = c->r[6];
    c->r[6] = *W(c->r[5] + 4);
    ARG(0) += 0x2F;
    c->r[5] = ARG(0) & 0xFFFF;
    *W(c->r[16] + 100) = c->r[6];
    ARG(0) = c->r[16]; c->r[31] = 0x089269CCu; f_088616EC(c);
    frame_s0_out(c);
}

/* (obj): at its first step (+5), step 1, it sits on its owner (+88: x +18, y +22) and 0x08821A64 (obj,
 * the owner's script word at +416 -> +196), then 0x08821424; later, once bit 0 of the owner's +77 is
 * set, +5 cleared and +4 one up, else 0x08821424 (s0 kept, 0x20 frame). */
SFA_FUNC(08928CFC, on_owner_1a64_by_owner_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = *W(c->r[16] + 88);
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S8(ARG(0) + 77) & 1;
        if (ARG(0) != 0) {
            ARG(0) = *B(c->r[16] + 4);
            *B(c->r[16] + 5) = 0;
            ARG(0) += 1;
            *B(c->r[16] + 4) = (uint8_t)ARG(0);
            frame_s0_out(c);
            return;
        }
    } else {
        c->r[5] = 1;
        *B(c->r[16] + 5) = 1;
        c->r[5] = (uint32_t)S16(ARG(0) + 18);
        *H(c->r[16] + 18) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)S16(ARG(0) + 22);
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        c->r[5] = *W(ARG(0) + 416);
        ARG(0) = c->r[16];
        c->r[5] = *W(c->r[5]);
        c->r[5] = *W(c->r[5] + 196); c->r[31] = 0x08928D44u; f_08821A64(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08928D4Cu; f_08821424(c);
    frame_s0_out(c);
}

/* (fighter): 0x08931038; once it is down to its floor (+132), +7 one up, it stands on it, +73 cleared,
 * 0x0887C614 and 0x088616EC (fighter, 0xD); before that x (+16) by +96 its way (+11) and 0x08861848 (s0
 * kept, 0x20 frame). */
SFA_FUNC(08930C90, f1038_land_c614_16ec_d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08930CA4u; f_08931038(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] != 0) {
        c->r[6] = *B(c->r[16] + 11);
        c->r[5] = *W(c->r[16] + 16);
        ARG(0) = *W(c->r[16] + 96);
        if (c->r[6] == 0) ARG(0) = 0 - ARG(0);
        ARG(0) = c->r[5] + ARG(0);
        *W(c->r[16] + 16) = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x08930D14u; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = *B(c->r[16] + 7);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[5] + 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *H(c->r[16] + 20) = 0;
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x08930CD8u; f_0887C614(c);
    ARG(0) = c->r[16]; c->r[5] = 0xD; c->r[31] = 0x08930CE4u; f_088616EC(c);
    frame_s0_out(c);
}

/* (obj): while its count at +83 is set, one down; when it runs out, bit +337 set in the byte at
 * 0x092E1233; then the handler for its +78 at 0x08A7067C called with it (0x20 frame). */
SFA_FUNC(08933E88, count_83_mark_handler_by_78) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x52;
    c->r[6] = *B(c->r[5] + 1);
    c->r[6] <<= 24;
    c->r[6] = (uint32_t)((int32_t)c->r[6] >> 24);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] += 1;
    if (c->r[6] != 0) {
        c->r[6] = (uint32_t)S8(c->r[5]) - 1;
        c->r[7] = c->r[6] << 24;
        *B(c->r[5]) = (uint8_t)c->r[6];
        c->r[5] = (uint32_t)((int32_t)c->r[7] >> 24);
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
    c->r[6] = 0x08A7067Cu;
    c->r[5] <<= 2;
    c->r[5] += c->r[6];
    c->r[5] = *W(c->r[5]);
    c->r[31] = 0x08933F04u; rt_call_indirect(c, c->r[5]);
    frame_out(c);
}

/* (fighter): when 0x08939A98 (with +373 set) or 0x08867708 (fighter, +0x390, 1; +919 = 1 first) says
 * so, +0x3C0 = -1, +912..+918 cleared and +919 = 1 (s0 kept, 0x20 frame). */
SFA_FUNC(08937D14, check_reset_912_block) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08937D5Cu; f_08939A98(c);
    } else {
        ARG(0) = 1;
        *B(c->r[16] + 919) = 1;
        c->r[5] = c->r[16] + 0x390;
        ARG(0) = c->r[16];
        c->r[6] = 1; c->r[31] = 0x08937D44u; f_08867708(c);
    }
    if (c->r[2] == 0) { frame_s0_out(c); return; }
    ARG(0) = 0xFFFFFFFFu;
    c->r[5] = c->r[16] + 0x3A0;
    *B(c->r[5] + 32) = 0xFF;
    for (int k = 918; k >= 913; k--) *B(c->r[16] + k) = 0;
    ARG(0) = 1;
    *B(c->r[16] + 912) = 0;
    *B(c->r[16] + 919) = 1;
    frame_s0_out(c);
}

/* (fighter): 0x08861848; then when its +77 is set, +7 one up, in the air (+73 = 1), +77 cleared and its
 * speeds set (+100 0x28000, +108 -0x4000, +96 0xA0000 with +104 -0x2000 its way, +11); then 0x0886E17C
 * (s0 kept, 0x20 frame). */
SFA_FUNC(08939528, f1848_if_77_leap_a0000_e17c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0893953Cu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
        *B(c->r[16] + 77) = 0;
        ARG(0) = 0x28000;
        *W(c->r[16] + 100) = 0x28000;
        c->r[5] = 0xFFFFC000u;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 108) = 0xFFFFC000u;
        if (ARG(0) != 0) {
            ARG(0) = 0xA0000;
            c->r[5] = 0xFFFFE000u;
        } else {
            ARG(0) = 0xFFF60000u;
            c->r[5] = 0x2000;
        }
        *W(c->r[16] + 96) = ARG(0);
        *W(c->r[16] + 104) = c->r[5];
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089395A8u; f_0886E17C(c);
    frame_s0_out(c);
}

void f_0887684C(Cpu *c); void f_088768F0(Cpu *c); void f_0894CBCC(Cpu *c);

/* (obj): its count at +82 one down; at zero +0 = 1, steps 1, 0, 0, 0, its speeds +96, +104 and +100
 * negated and 0x0887684C (obj, +344); otherwise 0x088768F0 (0x20 frame). */
SFA_FUNC(08940C50, count_82_bounce_684c_or_68f0) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if (c->r[5] != 0) { c->r[31] = 0x08940CD4u; f_088768F0(c); frame_out(c); return; }
    c->r[5] = 1;
    *B(ARG(0)) = 1;
    c->r[6] = *W(ARG(0) + 96);
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 0;
    c->r[5] = *W(ARG(0) + 104);
    *B(ARG(0) + 7) = 0;
    c->r[6] = 0 - c->r[6];
    c->r[7] = *W(ARG(0) + 100);
    *W(ARG(0) + 96) = c->r[6];
    c->r[5] = 0 - c->r[5];
    c->r[6] = (uint32_t)S8(ARG(0) + 344);
    *W(ARG(0) + 104) = c->r[5];
    c->r[5] = 0 - c->r[7];
    c->r[6] <<= 24;
    *W(ARG(0) + 100) = c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 24) & 0xFFFF; c->r[31] = 0x08940CC0u; f_0887684C(c);
    frame_out(c);
}

/* (fighter): 0x08862004; when it says so, step 4, it lands (y +20 its floor +132, +73 cleared),
 * 0x0886B68C (fighter, 0x3B), 0x0886E3CC (8, 0x10) for the fighter and its owner (+92), 0x0887C408
 * (fighter, +337, the half at 0x08A749FE) and 0x088616EC (fighter, 0x1D); otherwise 0x08861848 (s0 kept,
 * 0x20 frame). */
SFA_FUNC(089470C0, f2004_land_b68c_e3cc_c408_16ec_1d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089470D4u; f_08862004(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089470E4u; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = 4;
    *B(c->r[16] + 7) = 4;
    ARG(0) <<= 16;
    *W(c->r[16] + 20) = ARG(0);
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16]; c->r[5] = 0x3B; c->r[31] = 0x0894710Cu; f_0886B68C(c);
    ARG(0) = c->r[16]; c->r[5] = 8; c->r[6] = 0x10; c->r[31] = 0x0894711Cu; f_0886E3CC(c);
    ARG(0) = *W(c->r[16] + 92); c->r[5] = 8; c->r[6] = 0x10; c->r[31] = 0x0894712Cu; f_0886E3CC(c);
    ARG(0) = 0x08A749E4u;
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    c->r[6] = *H(ARG(0) + 26);
    ARG(0) = c->r[16]; c->r[31] = 0x08947144u; f_0887C408(c);
    ARG(0) = c->r[16]; c->r[5] = 0x1D; c->r[31] = 0x08947150u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848; then unless its +77 is set, +7 one up, 0x0886E294, +237 and +573 cleared, its
 * four speeds (+96, +104, +100, +108) from the 16-byte record for its +194 at 0x08A79170 and in the air
 * (+73 = 1) (s0 kept, 0x20 frame). */
SFA_FUNC(0894B3D0, f1848_unless_77_e294_speeds_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0894B3E4u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5]; c->r[31] = 0x0894B404u; f_0886E294(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 0x08A79170u;
        ARG(0) <<= 4;
        *B(c->r[16] + 237) = 0;
        *B(c->r[16] + 573) = 0;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        *W(c->r[16] + 96) = c->r[5];
        c->r[5] = *W(ARG(0) + 4);
        c->r[6] = 1;
        *W(c->r[16] + 104) = c->r[5];
        c->r[5] = *W(ARG(0) + 8);
        *W(c->r[16] + 100) = c->r[5];
        ARG(0) = *W(ARG(0) + 12);
        *B(c->r[16] + 73) = 1;
        *W(c->r[16] + 108) = ARG(0);
    }
    frame_s0_out(c);
}

/* (fighter): at step 0, step 1, +262 = 1, +254 one down unless its +80 is set and 0x088616EC (fighter,
 * 0xD when its +338 is 0x11, else 0xE); later 0x0894CBCC when bit 7 of its +75 is set, else 0x08861848
 * (0x20 frame). */
SFA_FUNC(0894C29C, start_16ec_d_or_e_by_338) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    int later = c->r[5] != 0;
    c->r[5] += 1;
    if (later) {
        c->r[5] = (uint32_t)S8(ARG(0) + 75);
        if ((int32_t)c->r[5] < 0) { c->r[31] = 0x0894C31Cu; f_0894CBCC(c); }
        else { c->r[31] = 0x0894C330u; f_08861848(c); }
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
    c->r[5] = (uint32_t)S8(ARG(0) + 338);
    c->r[6] = 0x11;
    if (c->r[5] != c->r[6]) { c->r[5] = 0xE; c->r[31] = 0x0894C2FCu; f_088616EC(c); }
    else { c->r[5] = 0xD; c->r[31] = 0x0894C2E8u; f_088616EC(c); }
    frame_out(c);
}

/* (fighter): +696 cleared and 0x08861848; then by its +77: above zero, in the air (+73 = 1); zero, step
 * 3, in the air, +696 cleared and its speeds set (+96 0x18000 when its +11 is clear, else -0x18000;
 * +100 0x78000, +104 0, +108 -0x6800) (s0 kept, 0x20 frame). The same as 0x08901524. */
SFA_FUNC(0894EFEC, f1848_by_77_hop_18000_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    *B(c->r[16] + 696) = 0; c->r[31] = 0x0894F004u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) > 0) {
        ARG(0) = 1;
        *B(c->r[16] + 73) = 1;
        frame_s0_out(c);
        return;
    }
    int neg = ARG(0) != 0;
    ARG(0) = 3;
    if (neg) { frame_s0_out(c); return; }
    c->r[5] = 1;
    *B(c->r[16] + 7) = 3;
    *B(c->r[16] + 73) = 1;
    *B(c->r[16] + 696) = 0;
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0x78000;
    c->r[5] = 0xFFFF9800u;
    *W(c->r[16] + 100) = 0x78000;
    *W(c->r[16] + 108) = 0xFFFF9800u;
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = c->r[5] == 0 ? 0x18000u : 0xFFFE8000u;
    *W(c->r[16] + 96) = ARG(0);
    frame_s0_out(c);
}

/* (fighter): when its +77 is set, +7 one up, +73 cleared and 0x0887C614; else x (+16) by +96 its way
 * (+11; +96 and +104 cleared first once +96 is below zero) and +96 by +104; then 0x08861848 (s0 kept,
 * 0x20 frame). */
SFA_FUNC(089505D4, by_77_c614_or_slide_slow) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x08950604u; f_0887C614(c);
    } else {
        ARG(0) = *W(c->r[16] + 96);
        if ((int32_t)ARG(0) < 0) {
            *W(c->r[16] + 104) = 0;
            *W(c->r[16] + 96) = 0;
        }
        c->r[5] = *B(c->r[16] + 11);
        if (c->r[5] == 0) ARG(0) = 0 - ARG(0);
        c->r[5] = *W(c->r[16] + 16);
        c->r[6] = *W(c->r[16] + 96);
        ARG(0) = c->r[5] + ARG(0);
        c->r[5] = *W(c->r[16] + 104);
        *W(c->r[16] + 16) = ARG(0);
        ARG(0) = c->r[6] + c->r[5];
        *W(c->r[16] + 96) = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08950650u; f_08861848(c);
    frame_s0_out(c);
}
