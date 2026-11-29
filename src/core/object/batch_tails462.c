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


void f_0886E3CC(Cpu *c); void f_0895D3E0(Cpu *c); void f_08961448(Cpu *c); void f_08876998(Cpu *c);
void f_0887684C(Cpu *c); void f_0896F658(Cpu *c); void f_0896F568(Cpu *c); void f_0887C408(Cpu *c);
void f_0896F62C(Cpu *c); void f_0887DD30(Cpu *c); void f_0886B68C(Cpu *c);

/* (fighter): with its +123 set, 0x0886E3CC (fighter, 9, 0x10) and 0x0895D3E0; else 0x08961448 (below
 * zero: +96 and +104 cleared) and once it is falling (+100 below zero) +7 one up, +96 = 0x8000, +104
 * cleared and 0x088616EC (fighter, 6), until then 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(08960460, by_123_d3e0_or_1448_fall_16ec_6) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 123);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 0x10; c->r[31] = 0x08960488u; f_0886E3CC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08960490u; f_0895D3E0(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089604A0u; f_08961448(c);
    if ((int32_t)c->r[2] < 0) {
        *W(c->r[16] + 96) = 0;
        *W(c->r[16] + 104) = 0;
    }
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x089604F0u; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 0x8000;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[16] + 96) = 0x8000;
    *W(c->r[16] + 104) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 6; c->r[31] = 0x089604E0u; f_088616EC(c);
    frame_s0_out(c);
}

/* (obj): +4 one up, +9 cleared, +344 = -1, +24 its owner's (+88), its scripts set (+352 0x08A8AB6C, +356
 * 0x08A8AB70, +128 0x08A8B678, +200 0x08A8B640), 0x08876998, +73 and +112 cleared and 0x0887684C (obj,
 * 0) (s0 kept, 0x20 frame). */
SFA_FUNC(0896A568, start_scripts_6998_684c_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    c->r[5] = *W(c->r[16] + 88);
    ARG(0) += 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = 0xFFFFFFFFu;
    *B(c->r[16] + 9) = 0;
    *B(c->r[16] + 344) = 0xFF;
    ARG(0) = *H(c->r[5] + 24);
    c->r[5] = 0x08A90000u;
    *H(c->r[16] + 24) = (uint16_t)ARG(0);
    *W(c->r[16] + 352) = 0x08A8AB6Cu;
    *W(c->r[16] + 356) = 0x08A8AB70u;
    *W(c->r[16] + 128) = 0x08A8B678u;
    ARG(0) = 0x08A8B640u;
    *W(c->r[16] + 200) = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0896A5D4u; f_08876998(c);
    *B(c->r[16] + 73) = 0;
    *H(c->r[16] + 112) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0; c->r[31] = 0x0896A5E8u; f_0887684C(c);
    frame_s0_out(c);
}

/* (fighter): 0x0896F658; once y (+22) is down to its floor (+132, as unsigned halves), 0x0886E3CC
 * (fighter, 8, 0xC), +7 one up, +96 = (+104 - x) >> 4, +100 = 0x40000, 0x0896F568 and 0x0887C408
 * (fighter, +337, 0x27); before that 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0896B354, f658_land_hop_to_104_c408_27) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0896B368u; f_0896F658(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132) & 0xFFFF;
    c->r[5] = (uint32_t)S16(c->r[16] + 22) & 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    int above = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (above) { c->r[31] = 0x0896B3E0u; f_08861848(c); frame_s0_out(c); return; }
    c->r[5] = 8;
    c->r[6] = 0xC; c->r[31] = 0x0896B390u; f_0886E3CC(c);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = *W(c->r[16] + 104);
    c->r[6] = *W(c->r[16] + 16);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] - c->r[6];
    ARG(0) = (uint32_t)((int32_t)ARG(0) >> 4);
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = 0x40000;
    *W(c->r[16] + 100) = 0x40000;
    ARG(0) = c->r[16]; c->r[31] = 0x0896B3C0u; f_0896F568(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    ARG(0) = c->r[16];
    c->r[6] = 0x27; c->r[31] = 0x0896B3D0u; f_0887C408(c);
    frame_s0_out(c);
}

/* (fighter): 0x0896F62C; once it is past its owner (+92, x +18, the way it faces +11), +7 one up,
 * 0x0887DD30 (fighter, 0x39) and its speeds set (+96 0x2A000, +100 0x60000, +108 -0x3000); then
 * 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0896B94C, f62c_past_owner_dd30_39_hop) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0896B960u; f_0896F62C(c);
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    ARG(0) = (uint32_t)S16(ARG(0) + 18);
    c->r[6] = *B(c->r[16] + 11);
    c->r[5] = ARG(0) - c->r[5];
    c->r[5] &= 0xFFFF;
    ARG(0) = c->r[6] == 0 ? 0xFFFF : 0;
    ARG(0) = c->r[5] ^ ARG(0);
    ARG(0) &= 0x8000;
    if (ARG(0) != 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x39; c->r[31] = 0x0896B9ACu; f_0887DD30(c);
        ARG(0) = 0x2A000;
        *W(c->r[16] + 96) = 0x2A000;
        ARG(0) = 0x60000;
        c->r[5] = 0xFFFFD000u;
        *W(c->r[16] + 100) = 0x60000;
        *W(c->r[16] + 108) = 0xFFFFD000u;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0896B9D0u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): when its +77 is set, +77 cleared, +7 one up, 0x0886B68C (fighter, 0x54), 0x0886B144
 * (fighter, 0x27), 0x0886E3CC (8, 8) for it and its owner (+92) and its speeds set (+96 -0x18000, +104
 * 0, +100 0x60000, +108 -0xA000); then 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0896F07C, if_77_b68c_b144_e3cc_both_leap) {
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
        ARG(0) = c->r[16]; c->r[5] = 0x54; c->r[31] = 0x0896F0B0u; f_0886B68C(c);
        ARG(0) = c->r[16]; c->r[5] = 0x27; c->r[31] = 0x0896F0BCu; f_0886B144(c);
        ARG(0) = c->r[16]; c->r[5] = 8; c->r[6] = 8; c->r[31] = 0x0896F0CCu; f_0886E3CC(c);
        ARG(0) = *W(c->r[16] + 92); c->r[5] = 8; c->r[6] = 8; c->r[31] = 0x0896F0DCu; f_0886E3CC(c);
        ARG(0) = 0xFFFE8000u;
        *W(c->r[16] + 96) = 0xFFFE8000u;
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0x60000;
        *W(c->r[16] + 100) = 0x60000;
        ARG(0) = 0xFFFF6000u;
        *W(c->r[16] + 108) = 0xFFFF6000u;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0896F108u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): 0x0886469C when bit 7 of its +75 is set; else 0x08861848 and, when bits 0..2 of its +76 are
 * set, +76 cleared and x (+18) moved by the half for them at 0x08A8FF9E its way (+11) (s0 kept, 0x20
 * frame). */
SFA_FUNC(08972A14, by_75_469c_or_nudge_by_76) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08972A3Cu; f_0886469C(c); frame_s0_out(c); return; }
    ARG(0) = c->r[16]; c->r[31] = 0x08972A4Cu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76) & 7;
    c->r[5] = ARG(0) << 24;
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> 24);
    if (c->r[5] != 0) {
        *B(c->r[16] + 76) = 0;
        c->r[7] = 0x08A8FF9Eu;
        c->r[6] = *B(c->r[16] + 11);
        ARG(0) += ARG(0);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) += c->r[7];
        ARG(0) = (uint32_t)S16(ARG(0));
        ARG(0) = c->r[6] != 0 ? c->r[5] + ARG(0) : c->r[5] - ARG(0);
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
    }
    frame_s0_out(c);
}

void f_08863114(Cpu *c); void f_08978890(Cpu *c); void f_0882196C(Cpu *c); void f_08979D40(Cpu *c);
void f_08881F70(Cpu *c);

/* (fighter): +7 one up, +235 = 1, facing (+11) from +697, 0x08863114, 0x0886CA2C (fighter, +194) twice
 * (for +194 2, step 2 and +96 0x90000, +104 -0x8000 between) and 0x08861674 (fighter, 0xF + +194) (s0
 * kept, 0x20 frame). */
SFA_FUNC(089730C4, start_3114_ca2c_by_194_1674_f) {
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
    ARG(0) = c->r[16]; c->r[31] = 0x089730F8u; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x08973104u; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 2;
    int other = ARG(0) != c->r[5];
    c->r[5] = ARG(0);
    if (!other) {
        c->r[5] = 2;
        *B(c->r[16] + 7) = 2;
        c->r[5] = 0x90000;
        c->r[6] = 0xFFFF8000u;
        *W(c->r[16] + 96) = 0x90000;
        *W(c->r[16] + 104) = 0xFFFF8000u;
        c->r[5] = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08973138u; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0xF) & 0xFFFF; c->r[31] = 0x0897314Cu; f_08861674(c);
    frame_s0_out(c);
}

/* (fighter): x (+16) by +96; 0x08978890 until its +77 is set, then +7 one up, +77 cleared, in the air
 * (+73 = 1), its speeds set (+100 0x70000, +108 -0x8000, +96 0x30000, -0x30000 when its +11 is set),
 * 0x08861848 and 0x0886DDCC (s0 kept, 0x20 frame). */
SFA_FUNC(08975C68, slide_8890_or_leap_ddcc) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = (uint32_t)S8(ARG(0) + 77);
    c->r[5] += c->r[6];
    *W(ARG(0) + 16) = c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[7] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08975C98u; f_08978890(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 1;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 77) = 0;
    *B(c->r[16] + 73) = 1;
    ARG(0) = 0x70000;
    c->r[5] = 0xFFFF8000u;
    *W(c->r[16] + 100) = 0x70000;
    *W(c->r[16] + 108) = 0xFFFF8000u;
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = c->r[5] != 0 ? 0xFFFD0000u : 0x30000u;
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x08975CE4u; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08975CECu; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (obj): at step 0, step 1, +86, +164 and +148 its owner's (+88), +9 = 3 and 0x0882196C (obj, the script
 * word at 0x08A8E9FC); at step 1 0x088219B0 and 0x08821424; later 0x08979D40 (s0 kept, 0x20 frame). */
SFA_FUNC(0897979C, start_from_owner_196c_e9fc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = *W(c->r[16] + 88);
    if (ARG(0) == 0) {
        ARG(0) += 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        ARG(0) = *H(c->r[5] + 86);
        c->r[6] = 3;
        *H(c->r[16] + 86) = (uint16_t)ARG(0);
        ARG(0) = *W(c->r[5] + 164);
        *W(c->r[16] + 164) = ARG(0);
        ARG(0) = *W(c->r[5] + 148);
        *B(c->r[16] + 9) = 3;
        *W(c->r[16] + 148) = ARG(0);
        ARG(0) = 0x08A8E920u;
        c->r[5] = *W(ARG(0) + 220);
        ARG(0) = c->r[16]; c->r[31] = 0x089797F4u; f_0882196C(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = 1;
    if (ARG(0) != c->r[5]) { ARG(0) = c->r[16]; c->r[31] = 0x08979828u; f_08979D40(c); frame_s0_out(c); return; }
    ARG(0) = c->r[16]; c->r[31] = 0x08979810u; f_088219B0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08979818u; f_08821424(c);
    frame_s0_out(c);
}

/* (obj): x (+16) by +96, +96 by +104 and its count at +82 one down (below zero +7 one up and +74 = 1);
 * then 0x08881F70 when bits 0..1 of the byte at 0x08E7594B are set, and 0x08861848 (s0 kept, 0x20
 * frame). */
SFA_FUNC(0897B8DC, slide_count_82_1f70_1848) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 16);
    c->r[5] = *W(c->r[16] + 96);
    c->r[6] = *W(c->r[16] + 104);
    ARG(0) += c->r[5];
    c->r[7] = (uint32_t)S16(c->r[16] + 82);
    *W(c->r[16] + 16) = ARG(0);
    ARG(0) = c->r[5] + c->r[6];
    c->r[5] = c->r[7] - 1;
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = c->r[5] << 16;
    *H(c->r[16] + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)ARG(0) >> 16);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 0x08E75910u;
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(c->r[16] + 7);
        c->r[6] = 1;
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *B(c->r[16] + 74) = 1;
    }
    ARG(0) = (uint32_t)S8(ARG(0) + 59) & 3;
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0897B954u; f_08881F70(c); }
    ARG(0) = c->r[16]; c->r[31] = 0x0897B95Cu; f_08861848(c);
    frame_s0_out(c);
}

/* (obj): +4 one up when its +127 is not its owner's (+88) +338 or bit 7 of its +75 is set; else unless
 * the bytes at 0x092E124D or 0x092E1276 are set 0x088219B0; then 0x08821424 (s0 kept, 0x20 frame). */
SFA_FUNC(08981028, by_owner_338_19b0_1424_b) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = (uint32_t)S8(ARG(0) + 127);
    c->r[5] = (uint32_t)S8(c->r[5] + 338);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != c->r[6]) {
        ARG(0) = *B(c->r[16] + 4) + 1u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        frame_s0_out(c);
        return;
    }
    ARG(0) = 0x092E1228u;
    c->r[5] = (uint32_t)S8(ARG(0) + 37);
    ARG(0) = (uint32_t)S8(ARG(0) + 78);
    ARG(0) = c->r[5] | ARG(0);
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
        if (ARG(0) != 0) {
            ARG(0) = *B(c->r[16] + 4) + 1u;
            *B(c->r[16] + 4) = (uint8_t)ARG(0);
            frame_s0_out(c);
            return;
        }
        ARG(0) = c->r[16]; c->r[31] = 0x0898109Cu; f_088219B0(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089810A4u; f_08821424(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089810B4u; f_08821424(c);
    frame_s0_out(c);
}

/* (fighter): +0x342 its +194, +96 = -0x20000, +104 = 0x800, step 3; when y (+22) is below 64, step 1,
 * it stands on its floor (+132), +73 cleared, +100 = 0x49800, +108 = -0x8200 and +82 = 8; then
 * 0x088616EC (fighter, 0x23) (0x20 frame). */
SFA_FUNC(08985F84, push_back_by_22_16ec_23) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 194);
    c->r[6] = ARG(0) + 0x33C;
    *B(c->r[6] + 6) = (uint8_t)c->r[5];
    c->r[5] = 0xFFFE0000u;
    c->r[6] = 0x800;
    *W(ARG(0) + 96) = 0xFFFE0000u;
    *W(ARG(0) + 104) = 0x800;
    c->r[5] = 3;
    c->r[6] = (uint32_t)S16(ARG(0) + 22);
    *B(ARG(0) + 7) = 3;
    c->r[5] = (int32_t)c->r[6] < 64;
    *W(c->r[29] + 16) = c->r[31];
    int low = c->r[5] != 0;
    c->r[5] = 1;
    if (low) {
        c->r[6] = (uint32_t)S16(ARG(0) + 132);
        *B(ARG(0) + 7) = 1;
        c->r[5] = 0;
        *H(ARG(0) + 22) = (uint16_t)c->r[6];
        *B(ARG(0) + 73) = 0;
        *H(ARG(0) + 20) = 0;
        c->r[5] = 0x49800;
        *W(ARG(0) + 100) = 0x49800;
        c->r[5] = 0xFFFF7E00u;
        c->r[6] = 8;
        *W(ARG(0) + 108) = 0xFFFF7E00u;
        *H(ARG(0) + 82) = 8;
    }
    c->r[5] = 0x23; c->r[31] = 0x08986004u; f_088616EC(c);
    frame_out(c);
}

void f_08837098(Cpu *c); void f_0886C6EC(Cpu *c); void f_0886D2EC(Cpu *c);

/* (fighter): +7 one up, +262 = 1, +696 and +196..+199 cleared, +656 = 0x23, 0x0886CA2C (fighter, 6),
 * 0x08837098, +78 cleared, +82 = 0x50, +820 = 5, +96 = 0, +100 = 1 and 0x088616EC (fighter, 0x51) (s0,
 * s1 kept, 0x20 frame). */
SFA_FUNC(089901FC, start_ca2c_6_7098_16ec_51) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[17];
    ARG(0) += 1;
    c->r[17] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 696) = 0;
    *B(c->r[16] + 199) = 0;
    *B(c->r[16] + 198) = 0;
    *B(c->r[16] + 197) = 0;
    ARG(0) = 0x23;
    *B(c->r[16] + 196) = 0;
    *B(c->r[16] + 656) = 0x23;
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 6; c->r[31] = 0x0899024Cu; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08990254u; f_08837098(c);
    ARG(0) = 0x50;
    *B(c->r[16] + 78) = 0;
    c->r[5] = 5;
    *H(c->r[16] + 82) = 0x50;
    *W(c->r[16] + 820) = 5;
    *W(c->r[16] + 96) = 0;
    *W(c->r[16] + 100) = c->r[17];
    ARG(0) = c->r[16];
    c->r[5] = 0x51; c->r[31] = 0x0899027Cu; f_088616EC(c);
    tail_s0_s1(c);
}

/* (fighter): +7 one up, +262 = 1, 0x0886CA2C (fighter, 4 + +194), 0x08837098, its four speeds (+96,
 * +100, +104, +108) from the 16-byte record for its +194 at 0x08A9BFF0 and 0x088616EC (fighter, 9 +
 * +194) (s0 kept, 0x20 frame). */
SFA_FUNC(0899FD20, start_ca2c_by_194_speeds_16ec_9) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[5] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 262) = 1;
    c->r[5] = ARG(0) + 4;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0899FD54u; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0899FD5Cu; f_08837098(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = ARG(0) << 4;
    c->r[5] = c->r[6] + 0x08A9BFF0u;
    c->r[6] = *W(c->r[5]);
    *W(c->r[16] + 96) = c->r[6];
    c->r[6] = *W(c->r[5] + 4);
    *W(c->r[16] + 100) = c->r[6];
    c->r[6] = *W(c->r[5] + 8);
    *W(c->r[16] + 104) = c->r[6];
    c->r[6] = *W(c->r[5] + 12);
    ARG(0) += 9;
    c->r[5] = ARG(0) & 0xFFFF;
    *W(c->r[16] + 108) = c->r[6];
    ARG(0) = c->r[16]; c->r[31] = 0x0899FDA4u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): y (+20) by +100 and +100 by +108; once y (+22) is below its floor (+132), +7 one up, +73
 * cleared, y the floor, +235 cleared, 0x0887C614 and 0x088616EC (fighter, 0x2D + +194); before that
 * 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(089A116C, fall_below_floor_c614_16ec_2d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 20);
    c->r[5] = *W(c->r[16] + 100);
    c->r[6] = *W(c->r[16] + 108);
    ARG(0) += c->r[5];
    *W(c->r[16] + 20) = ARG(0);
    c->r[5] += c->r[6];
    c->r[6] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    *W(c->r[16] + 100) = c->r[5];
    c->r[5] = (int32_t)c->r[6] < (int32_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089A11B4u; f_08861848(c); frame_s0_out(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) <<= 16;
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *B(c->r[16] + 73) = 0;
    *W(c->r[16] + 20) = ARG(0);
    *B(c->r[16] + 235) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x089A11DCu; f_0887C614(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x2D) & 0xFFFF; c->r[31] = 0x089A11F0u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): at step 0, step 1, +262 = 1, +254 one down unless its +80 is set, +235 and +696 cleared,
 * +82 = 0x4F and 0x088616EC (fighter, 0x20); later its count at +82 one down and 0x0886469C once it runs
 * below zero, else 0x08861848 (0x20 frame). */
SFA_FUNC(089A39C4, start_16ec_20_count_82_469c) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    int later = c->r[5] != 0;
    c->r[5] += 1;
    if (later) {
        c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1;
        c->r[6] = c->r[5] << 16;
        *H(ARG(0) + 82) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
        if ((int32_t)c->r[5] < 0) { c->r[31] = 0x089A3A40u; f_0886469C(c); }
        else { c->r[31] = 0x089A3A54u; f_08861848(c); }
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
    *B(ARG(0) + 235) = 0;
    c->r[5] = 0x4F;
    *B(ARG(0) + 696) = 0;
    *H(ARG(0) + 82) = 0x4F;
    c->r[5] = 0x20; c->r[31] = 0x089A3A10u; f_088616EC(c);
    frame_out(c);
}

/* (fighter): v0 = 1 when its +386 is clear, its +366 has reached 48, its +536 is clear and 0x0886C6EC
 * says so; then steps 1, 0, 8, 0, +235 = 1, +236 = 5, facing (+11) from +697 and 0x0886D2EC; else v0 = 0
 * (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089AAFCC, try_start_8_c6ec_by_366_536) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 366);
        ARG(0) = (int32_t)ARG(0) < 48;
        if (ARG(0) == 0) {
            ARG(0) = *B(c->r[16] + 536);
            if (ARG(0) == 0) {
                ARG(0) = c->r[16]; c->r[31] = 0x089AB010u; f_0886C6EC(c);
                int no = c->r[2] == 0;
                ARG(0) = 1;
                if (!no) {
                    *B(c->r[16] + 4) = 1;
                    ARG(0) = 8;
                    *B(c->r[16] + 5) = 0;
                    *B(c->r[16] + 6) = 8;
                    ARG(0) = 1;
                    *B(c->r[16] + 7) = 0;
                    *B(c->r[16] + 235) = 1;
                    c->r[5] = 5;
                    ARG(0) = (uint32_t)S8(c->r[16] + 697);
                    *B(c->r[16] + 236) = 5;
                    *B(c->r[16] + 11) = (uint8_t)ARG(0);
                    c->r[17] = 1;
                    ARG(0) = c->r[16]; c->r[31] = 0x089AB050u; f_0886D2EC(c);
                }
            }
        }
    }
    c->r[2] = c->r[17];
    tail_s0_s1(c);
}

/* (fighter): 0x08861848; then unless its +77 is set, y (+20) by +100, x (+16) by +96 and +100 by +108,
 * and once it is down to its floor (+132) +73 cleared, +7 one up, y (+22) the floor and 0x088616EC
 * (fighter, 0x30); then 0x0886DDCC (s0 kept, 0x20 frame). The same as 0x088FACEC. */
SFA_FUNC(089AE080, f1848_arc_land_16ec_30_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089AE094u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *W(c->r[16] + 20);
        c->r[5] = *W(c->r[16] + 16);
        c->r[6] = *W(c->r[16] + 100);
        c->r[7] = *W(c->r[16] + 96);
        ARG(0) += c->r[6];
        c->r[5] += c->r[7];
        *W(c->r[16] + 20) = ARG(0);
        *W(c->r[16] + 16) = c->r[5];
        c->r[5] = *W(c->r[16] + 108);
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = c->r[6] + c->r[5];
        c->r[6] = (uint32_t)S16(c->r[16] + 22);
        *W(c->r[16] + 100) = c->r[5];
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[6];
        if (c->r[5] == 0) {
            c->r[5] = *B(c->r[16] + 7);
            *B(c->r[16] + 73) = 0;
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x30; c->r[31] = 0x089AE100u; f_088616EC(c);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089AE108u; f_0886DDCC(c);
    frame_s0_out(c);
}

void f_088D3A64(Cpu *c);

/* (fighter): +7 one up, +235 = 1, facing (+11) from +697, 0x08863114, 0x0886CA2C (fighter, +194) and
 * 0x088D3A64 (fighter, k + +194) for +194 0..2 (s0 kept, 0x20 frame). Four copies. */
static void start_3114_ca2c_3a64_by_194_at(Cpu *c, uint32_t k, const uint32_t *b) {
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
    int pos = (int32_t)ARG(0) > 0;
    c->r[5] = (int32_t)ARG(0) < 2;
    if (!pos) {
        int neg = (int32_t)ARG(0) < 0;
        ARG(0) = c->r[16];
        if (!neg) { c->r[5] = k; c->r[31] = b[2]; f_088D3A64(c); }
        frame_s0_out(c);
        return;
    }
    int one = c->r[5] != 0;
    ARG(0) = (int32_t)ARG(0) < 3;
    if (one) {
        ARG(0) = c->r[16];
        c->r[5] = k + 1; c->r[31] = b[3]; f_088D3A64(c);
        frame_s0_out(c);
        return;
    }
    int two = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (two) { c->r[5] = k + 2; c->r[31] = b[4]; f_088D3A64(c); }
    frame_s0_out(c);
}
SFA_FUNC(089B4EC8, start_3114_ca2c_3a64_c) {
    static const uint32_t b[5] = { 0x089B4EFCu, 0x089B4F08u, 0x089B4F24u, 0x089B4F50u, 0x089B4F60u };
    start_3114_ca2c_3a64_by_194_at(c, 0xC, b);
}
SFA_FUNC(089B4F8C, start_3114_ca2c_3a64_f) {
    static const uint32_t b[5] = { 0x089B4FC0u, 0x089B4FCCu, 0x089B4FE8u, 0x089B5014u, 0x089B5024u };
    start_3114_ca2c_3a64_by_194_at(c, 0xF, b);
}
SFA_FUNC(089B8F8C, start_3114_ca2c_3a64_c_b) {
    static const uint32_t b[5] = { 0x089B8FC0u, 0x089B8FCCu, 0x089B8FE8u, 0x089B9014u, 0x089B9024u };
    start_3114_ca2c_3a64_by_194_at(c, 0xC, b);
}
SFA_FUNC(089B9050, start_3114_ca2c_3a64_f_b) {
    static const uint32_t b[5] = { 0x089B9084u, 0x089B9090u, 0x089B90ACu, 0x089B90D8u, 0x089B90E8u };
    start_3114_ca2c_3a64_by_194_at(c, 0xF, b);
}

/* (fighter): 0x088D3EC0; then unless its +77 is set, +7 one up and its speeds set (+96 0x40000 for +194
 * 1, else 0x80000, its way +11; +104 and +100 0, +108 -0x6000) (s0 kept, 0x20 frame). */
SFA_FUNC(089BB478, f3ec0_unless_77_dash_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089BB48Cu; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[6] = 1;
        int one = c->r[5] == c->r[6];
        ARG(0) = 0xFFFFA000u;
        c->r[5] = one ? 0x40000u : 0x80000u;
        *W(c->r[16] + 96) = c->r[5];
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 100) = 0;
        *W(c->r[16] + 108) = 0xFFFFA000u;
        ARG(0) = *B(c->r[16] + 11);
        if (ARG(0) == 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
    }
    frame_s0_out(c);
}

/* (fighter): the handler for its step (+7) from 0x08AAA22C when its +192 is 2, else from 0x08AAA214
 * (its +193 set) or 0x08AAA204, called with it; then 0x0886DDCC (s0 kept, 0x20 frame). */
SFA_FUNC(089BD63C, handler_by_7_192_193_ddcc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 192);
    ARG(0) = *B(c->r[16] + 7);
    c->r[6] = 2;
    *W(c->r[29] + 20) = c->r[31];
    int two = c->r[5] == c->r[6];
    ARG(0) <<= 2;
    uint32_t back;
    if (two) {
        c->r[5] = 0x08AAA22Cu;
        back = 0x089BD6C0u;
    } else {
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
        int set = c->r[5] != 0;
        c->r[5] = 0x08AB0000u;
        if (set) { c->r[5] -= 0x5DEC; back = 0x089BD6A0u; }
        else { c->r[5] -= 0x5DFC; back = 0x089BD684u; }
    }
    ARG(0) += c->r[5];
    c->r[5] = *W(ARG(0));
    ARG(0) = c->r[16]; c->r[31] = back; rt_call_indirect(c, c->r[5]);
    ARG(0) = c->r[16]; c->r[31] = 0x089BD6C8u; f_0886DDCC(c);
    frame_s0_out(c);
}

void f_088D2C8C(Cpu *c); void f_088D34F4(Cpu *c); void f_089C47B0(Cpu *c); void f_088D36D0(Cpu *c);
void f_088D2DBC(Cpu *c); void f_088D3960(Cpu *c);

/* (fighter): while its +824 is clear, 0x088D3EC0 and, when its +77 is 1, +824 one up and +820 the half
 * 0x088D2C8C (fighter, 1) answers; once set, its count at +820 one down: at zero +7 one up and 0x0886163C
 * (fighter, 0x33), else 0x088D3EC0 (s0 kept, 0x20 frame). */
SFA_FUNC(089BF3D8, by_824_2c8c_count_820_163c_33) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 824);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *W(c->r[16] + 820) - 1;
        *W(c->r[16] + 820) = ARG(0);
        if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x089BF468u; f_088D3EC0(c); frame_s0_out(c); return; }
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x33; c->r[31] = 0x089BF458u; f_0886163C(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089BF3F8u; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 1;
    if (ARG(0) == c->r[5]) {
        c->r[5] = *W(c->r[16] + 824);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *W(c->r[16] + 824) = c->r[5];
        c->r[5] = 1; c->r[31] = 0x089BF420u; f_088D2C8C(c);
        ARG(0) = c->r[2] << 16;
        ARG(0) = (uint32_t)((int32_t)ARG(0) >> 16);
        *W(c->r[16] + 820) = ARG(0);
    }
    frame_s0_out(c);
}

/* (fighter): 0x08861848; then when its +77 is set, +7 one up, its speeds set (+96 0xC0000 and +104 0 its
 * way, +11; +100 0x60000, +108 -0x4000), y (+22) up by 0x18 and in the air (+73 = 1) (s0 kept, 0x20
 * frame). */
SFA_FUNC(089BF654, f1848_if_77_leap_c0000_rise_18) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089BF668u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xC0000;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 96) = 0xC0000;
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0x60000;
        *W(c->r[16] + 100) = 0x60000;
        c->r[5] = 0xFFFFC000u;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 108) = 0xFFFFC000u;
        if (ARG(0) == 0) {
            ARG(0) = *W(c->r[16] + 96);
            c->r[5] = *W(c->r[16] + 104);
            ARG(0) = 0 - ARG(0);
            *W(c->r[16] + 96) = ARG(0);
            ARG(0) = 0 - c->r[5];
            *W(c->r[16] + 104) = ARG(0);
        }
        ARG(0) = (uint32_t)S16(c->r[16] + 22) - 0x18;
        c->r[5] = 1;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *B(c->r[16] + 73) = 1;
    }
    frame_s0_out(c);
}

SFA_FUNC(089C0394, start_3114_ca2c_3a64_c_c) {
    static const uint32_t b[5] = { 0x089C03C8u, 0x089C03D4u, 0x089C03F0u, 0x089C041Cu, 0x089C042Cu };
    start_3114_ca2c_3a64_by_194_at(c, 0xC, b);
}

/* (fighter): by its +194: 0 sets step 4, 1 and 2 add one to +7; then 0x088D34F4 (fighter, 4),
 * 0x08837098, 0x088616EC (fighter, 6 + +194) and +262 = 1 (s0 kept, 0x20 frame). */
SFA_FUNC(089C16E0, step_by_194_34f4_16ec_6) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    *W(c->r[29] + 20) = c->r[31];
    int pos = (int32_t)ARG(0) > 0;
    c->r[5] = (int32_t)ARG(0) < 2;
    if (!pos) {
        int neg = (int32_t)ARG(0) < 0;
        ARG(0) = c->r[16];
        if (!neg) {
            ARG(0) = 4;
            *B(c->r[16] + 7) = 4;
            ARG(0) = c->r[16];
        }
    } else {
        int one = c->r[5] != 0;
        ARG(0) = (int32_t)ARG(0) < 3;
        if (one || ARG(0) != 0) {
            ARG(0) = *B(c->r[16] + 7) + 1u;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
        }
        ARG(0) = c->r[16];
    }
    c->r[5] = 4; c->r[31] = 0x089C174Cu; f_088D34F4(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089C1754u; f_08837098(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] += 6; c->r[31] = 0x089C1764u; f_088616EC(c);
    ARG(0) = 1;
    *B(c->r[16] + 262) = 1;
    frame_s0_out(c);
}

/* (obj): +4 one up, +5 and +1 cleared, 0x089C47B0 (obj, 8), +24 its owner's (+88), +140 = 1, +13, +12,
 * +11 the owner's, +86 the owner's +337 and +164 the owner's (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089C4580, start_47b0_8_from_owner) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    ARG(0) += 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 1) = 0;
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 8; c->r[31] = 0x089C45B8u; f_089C47B0(c);
    ARG(0) = *H(c->r[17] + 24);
    c->r[5] = 1;
    *H(c->r[16] + 24) = (uint16_t)ARG(0);
    *B(c->r[16] + 140) = 1;
    ARG(0) = *B(c->r[17] + 13);
    *B(c->r[16] + 13) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[17] + 12);
    *B(c->r[16] + 12) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[17] + 11);
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[17] + 337);
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    ARG(0) = *W(c->r[17] + 164);
    *W(c->r[16] + 164) = ARG(0);
    tail_s0_s1(c);
}

/* (fighter): step 4, 0x088D36D0, 0x088D2DBC, 0x088D3960 (fighter, 0, 0), +73 and +235 cleared,
 * 0x088616EC (fighter, 0x18, 0x22 or 0x23 for +194 0, 1, 2) and +262 cleared (s0 kept, 0x20 frame). */
SFA_FUNC(089C8764, land_36d0_16ec_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 4;
    *B(c->r[16] + 7) = 4;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089C8784u; f_088D36D0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089C878Cu; f_088D2DBC(c);
    ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0; c->r[31] = 0x089C879Cu; f_088D3960(c);
    *B(c->r[16] + 73) = 0;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 235) = 0;
    if ((int32_t)ARG(0) <= 0) {
        int neg = (int32_t)ARG(0) < 0;
        ARG(0) = c->r[16];
        if (!neg) { c->r[5] = 0x18; c->r[31] = 0x089C87BCu; f_088616EC(c); }
    } else {
        c->r[5] = (int32_t)ARG(0) < 2;
        int one = c->r[5] != 0;
        ARG(0) = (int32_t)ARG(0) < 3;
        if (one) {
            ARG(0) = c->r[16];
            c->r[5] = 0x22; c->r[31] = 0x089C87ECu; f_088616EC(c);
        } else {
            int two = ARG(0) != 0;
            ARG(0) = c->r[16];
            if (two) { c->r[5] = 0x23; c->r[31] = 0x089C87FCu; f_088616EC(c); }
        }
    }
    *B(c->r[16] + 262) = 0;
    frame_s0_out(c);
}

void f_089D8C40(Cpu *c); void f_08821AA8(Cpu *c);

/* (obj, rec): at its first step (+5), once the rec's +2 reaches its +120, step 1, +82 its +13 and +13
 * its +138; at its second, once the rec's +2 reaches its +80, step 2 and +13 its +82; then 0x088215C4
 * (0x20 frame). */
SFA_FUNC(089CDD88, by_120_80_swap_13_82) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 5);
    *W(c->r[29] + 16) = c->r[31];
    int later = c->r[6] != 0;
    c->r[7] = 1;
    if (!later) {
        c->r[7] = *B(ARG(0) + 120) & 0xFF;
        c->r[5] = (uint32_t)S16(c->r[5] + 2);
        c->r[7] <<= 16;
        c->r[7] = (uint32_t)((int32_t)c->r[7] >> 16);
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[7];
        if (c->r[5] == 0) {
            c->r[5] = *B(ARG(0) + 13);
            c->r[6] += 1;
            *B(ARG(0) + 5) = (uint8_t)c->r[6];
            c->r[5] &= 0xFF;
            c->r[6] = (uint32_t)S8(ARG(0) + 138);
            *H(ARG(0) + 82) = (uint16_t)c->r[5];
            *B(ARG(0) + 13) = (uint8_t)c->r[6];
        }
    } else if (c->r[6] == c->r[7]) {
        c->r[7] = (uint32_t)S8(ARG(0) + 80);
        c->r[5] = (uint32_t)S16(c->r[5] + 2);
        c->r[7] <<= 24;
        c->r[7] = (uint32_t)((int32_t)c->r[7] >> 24);
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[7];
        int before = c->r[5] != 0;
        c->r[5] = c->r[6] + 1;
        if (!before) {
            c->r[6] = (uint32_t)S16(ARG(0) + 82);
            *B(ARG(0) + 5) = (uint8_t)c->r[5];
            *B(ARG(0) + 13) = (uint8_t)c->r[6];
        }
    }
    c->r[31] = 0x089CDE14u; f_088215C4(c);
    frame_out(c);
}

/* (obj, rec): once the rec's +2 reaches the obj's +119, +4 = 2; before that the handler for its +5 at
 * 0x08AB64DC called with (obj, rec), +13 up by its +76 (+76 cleared) and 0x088215C4 (s0 kept, 0x20
 * frame). */
SFA_FUNC(089CFDC8, by_119_handler_64dc_13_by_76) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119) & 0xFF;
    c->r[7] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] <<= 16;
    c->r[6] = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = (int32_t)c->r[7] < (int32_t)c->r[6];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[5];
    if (c->r[6] == 0) {
        ARG(0) = 2;
        *B(c->r[16] + 4) = 2;
        frame_s0_out(c);
        return;
    }
    c->r[5] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    c->r[6] = 0x08AB64DCu;
    ARG(0) <<= 2;
    ARG(0) += c->r[6];
    c->r[6] = *W(ARG(0));
    ARG(0) = c->r[16]; c->r[31] = 0x089CFE1Cu; rt_call_indirect(c, c->r[6]);
    ARG(0) = *B(c->r[16] + 13);
    c->r[5] = (uint32_t)S8(c->r[16] + 76);
    *B(c->r[16] + 76) = 0;
    ARG(0) += c->r[5];
    *B(c->r[16] + 13) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x089CFE38u; f_088215C4(c);
    frame_s0_out(c);
}

/* (obj, rec): once the rec's +2 reaches the obj's +120, +5 one up and 0x089D8C40 (obj, 2), or with the
 * byte at 0x092E1235 set +5 up by two and 0x089D8C40 (obj, +138); then 0x08821AA8 (s0 kept, 0x20
 * frame). */
SFA_FUNC(089D1458, by_120_8c40_by_1235) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 120) & 0xFF;
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] <<= 16;
    c->r[6] = (uint32_t)((int32_t)c->r[6] >> 16);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = 0x092E0000u;
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] + 0x1228;
        ARG(0) = (uint32_t)S8(ARG(0) + 13);
        int set = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!set) {
            c->r[5] = 2; c->r[31] = 0x089D14ACu; f_089D8C40(c);
        } else {
            ARG(0) = *B(c->r[16] + 5);
            c->r[5] = (uint32_t)S8(c->r[16] + 138);
            ARG(0) += 1;
            c->r[5] <<= 24;
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            c->r[5] = (uint32_t)((int32_t)c->r[5] >> 24) & 0xFFFF;
            ARG(0) = c->r[16]; c->r[31] = 0x089D14D8u; f_089D8C40(c);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089D14E0u; f_08821AA8(c);
    frame_s0_out(c);
}

/* (obj, rec): once the rec's +2 reaches the obj's +119, +4 = 2; before that first (obj), for its first
 * five steps (+5) the handler for it at table called with (obj, rec), and second (obj) (s0, s1 kept,
 * 0x20 frame). Two copies. */
static void by_119_two_calls_handler_at(Cpu *c, void (*first)(Cpu *), void (*second)(Cpu *),
                                        uint32_t table_lo, const uint32_t *b) {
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
        ARG(0) = 2;
        *B(c->r[17] + 4) = 2;
        tail_s0_s1(c);
        return;
    }
    ARG(0) = c->r[17]; c->r[31] = b[0]; first(c);
    ARG(0) = *B(c->r[17] + 5);
    c->r[5] = (int32_t)ARG(0) < 5;
    int low = c->r[5] != 0;
    c->r[5] = 0x08AB0000u;
    if (low) {
        ARG(0) <<= 2;
        c->r[5] += table_lo;
        ARG(0) += c->r[5];
        c->r[6] = *W(ARG(0));
        ARG(0) = c->r[17];
        c->r[5] = c->r[16]; c->r[31] = b[1]; rt_call_indirect(c, c->r[6]);
    }
    ARG(0) = c->r[17]; c->r[31] = b[2]; second(c);
    tail_s0_s1(c);
}
SFA_FUNC(089D783C, by_119_1aa8_handler_68cc_15c4) {
    static const uint32_t b[3] = { 0x089D7878u, 0x089D78A4u, 0x089D78ACu };
    by_119_two_calls_handler_at(c, f_08821AA8, f_088215C4, 0x68CC, b);
}
SFA_FUNC(089D8000, by_119_15c4_handler_6900_1aa8) {
    static const uint32_t b[3] = { 0x089D803Cu, 0x089D8068u, 0x089D8070u };
    by_119_two_calls_handler_at(c, f_088215C4, f_08821AA8, 0x6900, b);
}

/* (obj, rec): +4 one up once the rec's +2 reaches its +119; before that y (+20) by +100 and +100 by
 * +108, and +4 one up while y (+22) is below 96, else 0x08821424 (0x20 frame). */
SFA_FUNC(089DBC4C, by_119_rise_to_96_1424) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119) & 0xFF;
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] <<= 16;
    c->r[6] = (uint32_t)((int32_t)c->r[6] >> 16);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 4) + 1u;
        *B(ARG(0) + 4) = (uint8_t)c->r[5];
        frame_out(c);
        return;
    }
    c->r[5] = *W(ARG(0) + 100);
    c->r[6] = *W(ARG(0) + 108);
    c->r[7] = *W(ARG(0) + 20);
    c->r[5] += c->r[6];
    c->r[6] = c->r[7] + c->r[5];
    *W(ARG(0) + 20) = c->r[6];
    *W(ARG(0) + 100) = c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 22);
    c->r[5] = (int32_t)c->r[5] < 96;
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 4) + 1u;
        *B(ARG(0) + 4) = (uint8_t)c->r[5];
        frame_out(c);
        return;
    }
    c->r[31] = 0x089DBCD4u; f_08821424(c);
    frame_out(c);
}

void f_0880AA74(Cpu *c); void f_0880A6CC(Cpu *c); void f_08828C04(Cpu *c); void f_08849F44(Cpu *c);
void f_088487E8(Cpu *c);

/* (rec): its count at +18 one down (at zero +4 one up and 0x0880AA74), its frame at +20 one up (8 wraps to
 * 1), then 0x0880A6CC (0x08A01CF8, 2, 0x18, 0x70, the frame) (s0 kept, 0x30 frame). The same as
 * 0x088CC420 with another sheet. */
SFA_FUNC(089DED90, count_18_frame_20_a6cc_1cf8) {
    c->r[29] -= 0x30;
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    *W(c->r[29] + 32) = c->r[16];
    c->r[5] -= 1;
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 36) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = *H(c->r[16] + 4) + 1u;
        *H(c->r[16] + 4) = (uint16_t)ARG(0); c->r[31] = 0x089DEDCCu; f_0880AA74(c);
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 20);
    c->r[5] = 8;
    ARG(0) += 1;
    c->r[6] = ARG(0) << 16;
    *H(c->r[16] + 20) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    if (ARG(0) == c->r[5]) {
        ARG(0) = 1;
        *H(c->r[16] + 20) = 1;
    }
    ARG(0) = 0x08A00000u;
    c->r[8] = (uint32_t)S16(c->r[16] + 20);
    c->r[5] = 2;
    c->r[6] = 0x18;
    c->r[7] = 0x70;
    ARG(0) += 0x1CF8; c->r[31] = 0x089DEE10u; f_0880A6CC(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (mask): the word blocks at 0x092E8A00 cleared by mask bits: bit 0 the first 0x800 words, bit 1 the
 * next 0x800, bit 2 the 0x200 after (leaf). */
SFA_FUNC(088198F8, clear_word_blocks_by_mask) {
    c->r[5] = ARG(0) & 1;
    c->r[7] = 0;
    if (c->r[5] != 0) {
        c->r[6] = 0x092E8A00u;
        c->r[5] = 0;
        int more;
        do {
            *W(c->r[6]) = c->r[7];
            c->r[5] += 1;
            c->r[8] = (int32_t)c->r[5] < 2048;
            more = c->r[8] != 0;
            c->r[6] += 4;
        } while (more);
    }
    c->r[5] = ARG(0) & 2;
    int b1 = c->r[5] != 0;
    c->r[6] = 0x092F0000u;
    if (b1) {
        c->r[6] = 0x092E8A00u + 0x2000;
        c->r[5] = 0;
        int more;
        do {
            *W(c->r[6]) = c->r[7];
            c->r[5] += 1;
            c->r[8] = (int32_t)c->r[5] < 2048;
            more = c->r[8] != 0;
            c->r[6] += 4;
        } while (more);
    }
    ARG(0) &= 4;
    int b2 = ARG(0) != 0;
    ARG(0) = 0x092F0000u;
    if (b2) {
        c->r[6] = 0x092E8A00u + 0x4000;
        c->r[5] = 0;
        int more;
        do {
            *W(c->r[6]) = c->r[7];
            c->r[5] += 1;
            ARG(0) = (int32_t)c->r[5] < 512;
            more = ARG(0) != 0;
            c->r[6] += 4;
        } while (more);
    }
}

/* (rec): bit +907 set in its +898; when bit +908 is then set too, bit +892 set in the word for its +856
 * at +868, +900 = 1, +898 cleared, and when its +860 record's +8 and +12 are both below zero, +857 = 1
 * and bit +856 set in +858 (leaf). */
SFA_FUNC(08839098, mark_898_by_907_908) {
    c->r[5] = (uint32_t)S8(ARG(0) + 907);
    c->r[6] = (uint32_t)S8(ARG(0) + 898);
    c->r[7] = 1;
    c->r[5] = c->r[7] << (c->r[5] & 31);
    c->r[8] = *W(ARG(0) + 860);
    c->r[5] = c->r[6] | c->r[5];
    *B(ARG(0) + 898) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S8(ARG(0) + 908);
    c->r[6] = (uint32_t)S8(ARG(0) + 898);
    c->r[5] = c->r[7] << (c->r[5] & 31);
    c->r[5] = c->r[6] & c->r[5];
    if (c->r[5] == 0) return;
    c->r[6] = (uint32_t)S8(ARG(0) + 856);
    c->r[5] = (uint32_t)S16(ARG(0) + 892);
    c->r[9] = c->r[6] << 2;
    c->r[9] = ARG(0) + c->r[9];
    c->r[10] = *W(c->r[9] + 868);
    c->r[5] = c->r[7] << (c->r[5] & 31);
    c->r[5] = c->r[10] | c->r[5];
    *W(c->r[9] + 868) = c->r[5];
    *B(ARG(0) + 900) = 1;
    *B(ARG(0) + 898) = 0;
    c->r[5] = *W(c->r[8] + 8);
    if ((int32_t)c->r[5] >= 0) return;
    c->r[8] = *W(c->r[8] + 12);
    int pos = (int32_t)c->r[8] >= 0;
    c->r[5] = (int32_t)c->r[5] < 2;
    if (pos) return;
    if (c->r[5] == 0) return;
    c->r[5] = (uint32_t)S8(ARG(0) + 858);
    c->r[6] = c->r[7] << (c->r[6] & 31);
    *B(ARG(0) + 857) = 1;
    c->r[5] |= c->r[6];
    *B(ARG(0) + 858) = (uint8_t)c->r[5];
}

/* (menu): +128 one up, +93 = 1, +55 = 5, +56, +1, +3 cleared, +136 = 0x80, the rows at +36 and +48 set to
 * 0x80 and at +42 cleared, +12 and +24 cleared and +14, +26, +6, +10 set (leaf). Two copies. */
static void menu_rows_80_at(Cpu *c, uint32_t v14, uint32_t v26, uint32_t v6, uint32_t v10) {
    c->r[5] = *B(ARG(0) + 128) + 1u;
    c->r[6] = 1;
    *B(ARG(0) + 128) = (uint8_t)c->r[5];
    c->r[5] = 5;
    *B(ARG(0) + 93) = 1;
    *B(ARG(0) + 55) = 5;
    *B(ARG(0) + 56) = 0;
    *B(ARG(0) + 1) = 0;
    c->r[5] = 0x80;
    *B(ARG(0) + 3) = 0;
    *B(ARG(0) + 136) = 0x80;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 36 + k) = 0x80;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 42 + k) = 0;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 48 + k) = 0x80;
    *H(ARG(0) + 12) = 0;
    c->r[5] = v14;
    *H(ARG(0) + 24) = 0;
    c->r[6] = v26;
    *H(ARG(0) + 14) = (uint16_t)v14;
    c->r[5] = v6;
    *H(ARG(0) + 26) = (uint16_t)v26;
    c->r[6] = v10;
    *H(ARG(0) + 6) = (uint16_t)v6;
    *H(ARG(0) + 10) = (uint16_t)v10;
}
SFA_FUNC(08845F44, menu_rows_80_a) { menu_rows_80_at(c, 0x128, 0x28, 0x2C, 0x54); }
SFA_FUNC(0884600C, menu_rows_80_b) { menu_rows_80_at(c, 0x170, 0x40, 0x8, 0x50); }

/* The end of a routine with s0..s4 kept in a 0x40 frame (s0, s1 the two players, s2 the menu): both
 * players' +362, +752, +764 cleared, 0x0880A6CC (0x089FEDF8, 0, 0x78, 0x5A, 9) with bit 3 of the word at
 * 0x08E75C58, 0x08828C04 (s1) while the menu's +40 is below 2, then 0x08849F44 (s2, s0, s1) and
 * 0x088487E8 (s2, s0, s1). */
SFA_FUNC(0884A908, tail_menu_clear_players_calls) {
    *H(c->r[17] + 362) = 0;
    *H(c->r[17] + 752) = 0;
    *H(c->r[17] + 764) = 0;
    *H(c->r[16] + 362) = 0;
    *H(c->r[16] + 752) = 0;
    *H(c->r[16] + 764) = 0;
    ARG(0) = 0x08E70000u;
    ARG(0) = *W(ARG(0) + 23640);
    ARG(0) &= 8;
    int set = ARG(0) != 0;
    ARG(0) = 0x08A00000u;
    if (set) {
        c->r[5] = 0;
        c->r[6] = 0x78;
        c->r[7] = 0x5A;
        c->r[8] = 9;
        ARG(0) -= 0x1208; c->r[31] = 0x0884A94Cu; f_0880A6CC(c);
    }
    ARG(0) = (uint32_t)S8(c->r[18] + 40);
    ARG(0) = (int32_t)ARG(0) < 2;
    int low = ARG(0) != 0;
    ARG(0) = c->r[18];
    if (low) {
        ARG(0) = c->r[17]; c->r[31] = 0x0884A964u; f_08828C04(c);
        ARG(0) = c->r[18];
    }
    c->r[5] = c->r[16];
    c->r[6] = c->r[17]; c->r[31] = 0x0884AB28u; f_08849F44(c);
    ARG(0) = c->r[18]; c->r[5] = c->r[16]; c->r[6] = c->r[17]; c->r[31] = 0x0884AB38u; f_088487E8(c);
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 52);
    c->r[29] += 0x40;
}

void f_0880AEA8(Cpu *c);

/* (fighter, look): unless its +657 is look, 0x0880AEA8 (0, its sheet (+416 +132) + off, 0, +13 + d, 1)
 * and 0x0880AEA8 (0, the record for its +376 in the table for its +337 at 0x092D9E00, 0, +13, n) (s0
 * kept, 0x30 frame). Four copies. */
static void draw_two_aea8_at(Cpu *c, uint32_t off, uint32_t d, uint32_t n, const uint32_t *b) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 416);
    c->r[5] <<= 24;
    c->r[6] = (uint32_t)S8(c->r[16] + 657);
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> 24);
    *W(c->r[29] + 36) = c->r[31];
    int same = c->r[6] == c->r[5];
    ARG(0) = *W(ARG(0) + 132);
    if (!same) {
        c->r[7] = *B(c->r[16] + 13);
        c->r[5] = ARG(0) + off;
        c->r[7] += d;
        ARG(0) = 0;
        c->r[6] = 0;
        c->r[8] = 1; c->r[31] = b[0]; f_0880AEA8(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 337);
        c->r[5] = 0x092D9E00u;
        ARG(0) <<= 2;
        ARG(0) += c->r[5];
        c->r[5] = (uint32_t)S8(c->r[16] + 376);
        ARG(0) = *W(ARG(0));
        c->r[6] = c->r[5] << 7;
        c->r[5] <<= 5;
        c->r[5] = c->r[6] + c->r[5];
        c->r[5] = ARG(0) + c->r[5];
        c->r[7] = *B(c->r[16] + 13);
        ARG(0) = 0;
        c->r[6] = 0;
        c->r[8] = n; c->r[31] = b[1]; f_0880AEA8(c);
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}
SFA_FUNC(0886F778, draw_two_aea8_20_2) {
    static const uint32_t b[2] = { 0x0886F7BCu, 0x0886F7FCu };
    draw_two_aea8_at(c, 0x20, 2, 1, b);
}
SFA_FUNC(0886F80C, draw_two_aea8_20_1) {
    static const uint32_t b[2] = { 0x0886F850u, 0x0886F890u };
    draw_two_aea8_at(c, 0x20, 1, 1, b);
}
SFA_FUNC(0886FB34, draw_two_aea8_0_2_n2) {
    static const uint32_t b[2] = { 0x0886FB78u, 0x0886FBB8u };
    draw_two_aea8_at(c, 0, 2, 2, b);
}
SFA_FUNC(0886FD90, draw_two_aea8_0_3) {
    static const uint32_t b[2] = { 0x0886FDD4u, 0x0886FE14u };
    draw_two_aea8_at(c, 0, 3, 1, b);
}

/* (other, fighter, rec): v0 = the distance in x from the other to the fighter's box for the rec's +1
 * (the 32-byte box at its +224: +0 and +4 against its way, +11) (leaf). */
SFA_FUNC(08879C00, dist_to_box_by_rec) {
    c->r[6] = *B(c->r[6] + 1);
    c->r[7] = *W(c->r[5] + 224);
    c->r[6] <<= 5;
    c->r[6] = c->r[7] + c->r[6];
    c->r[8] = *B(c->r[5] + 11);
    c->r[7] = (uint32_t)S16(c->r[6] + 4);
    c->r[6] = (uint32_t)S16(c->r[6]);
    if (c->r[8] != 0) {
        c->r[6] = (uint32_t)(int32_t)(int16_t)(0 - c->r[6]);
        c->r[6] = (uint32_t)(int32_t)(int16_t)(c->r[6] + c->r[7]);
    } else {
        c->r[7] = (uint32_t)(int32_t)(int16_t)(0 - c->r[7]);
        c->r[6] = (uint32_t)(int32_t)(int16_t)(c->r[6] + c->r[7]);
    }
    c->r[5] = (uint32_t)S16(c->r[5] + 18);
    ARG(0) = (uint32_t)S16(ARG(0) + 18);
    c->r[5] = (uint32_t)(int32_t)(int16_t)(c->r[6] + c->r[5]);
    ARG(0) -= c->r[5];
    c->r[2] = (uint32_t)(int32_t)(int16_t)ARG(0);
    ARG(0) = 0 - c->r[2];
    if ((int32_t)c->r[2] < 0) c->r[2] = (uint32_t)(int32_t)(int16_t)ARG(0);
}

/* (): five 0x0880A6CC lines: (0x089FEEE8, 0, 0xA8, 0x78, 10), (0x089FEEF4, 0, 0xA8, 0x90, 10),
 * (0x089FEEFC, 0, 0x148, 0x90, 10), (0x08A251A0, 1, 0x100, 0x70, 10), (0x08A251AB, 1, 0x108, 0x88, 10)
 * (0x30 frame). */
SFA_FUNC(08883E10, draw_five_a6cc_lines) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[31];
    static const uint32_t s[5] = { 0x089FEEE8u, 0x089FEEF4u, 0x089FEEFCu, 0x08A251A0u, 0x08A251ABu };
    static const uint32_t m[5] = { 0, 0, 0, 1, 1 };
    static const uint32_t x[5] = { 0xA8, 0xA8, 0x148, 0x100, 0x108 };
    static const uint32_t y[5] = { 0x78, 0x90, 0x90, 0x70, 0x88 };
    static const uint32_t b[5] = { 0x08883E34u, 0x08883E50u, 0x08883E6Cu, 0x08883E88u, 0x08883EA4u };
    for (int k = 0; k < 5; k++) {
        c->r[5] = m[k];
        c->r[6] = x[k];
        c->r[7] = y[k];
        c->r[8] = 0xA;
        ARG(0) = s[k]; c->r[31] = b[k]; f_0880A6CC(c);
    }
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

void f_088B0A50(Cpu *c); void f_088B0AA8(Cpu *c); void f_088231C8(Cpu *c);

/* (obj): +4 one up, +148, +164 cleared, +86 = 12, +9 its +78, +38 and +14..+11 cleared, +24 = 5, bit 0
 * set in the half at 0x08E75926, then 0x088B0A50 and 0x088B0AA8 (s0 kept, 0x20 frame). */
SFA_FUNC(088B02F0, reset_obj_mark_5926_a50_aa8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4) + 1u;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *W(c->r[16] + 148) = 0;
    ARG(0) = 0xC;
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    *H(c->r[16] + 86) = 0xC;
    *W(c->r[16] + 164) = 0;
    c->r[5] = 0;
    *B(c->r[16] + 9) = (uint8_t)c->r[6];
    *H(c->r[16] + 38) = 0;
    *B(c->r[16] + 14) = 0;
    *B(c->r[16] + 13) = 0;
    *B(c->r[16] + 12) = 0;
    *B(c->r[16] + 11) = 0;
    ARG(0) = 5;
    c->r[5] = 0x08E75910u;
    *H(c->r[16] + 24) = 5;
    ARG(0) = (uint32_t)S16(c->r[5] + 22);
    c->r[6] = ARG(0) & 0xFF & 1;
    *W(c->r[29] + 20) = c->r[31];
    int set = c->r[6] != 0;
    ARG(0) |= 1;
    if (!set) *H(c->r[5] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x088B036Cu; f_088B0A50(c);
    ARG(0) = c->r[16]; c->r[31] = 0x088B0374u; f_088B0AA8(c);
    frame_s0_out(c);
}

/* (obj): +1 cleared; in mode 2 (the half at 0x08E75916) with the half at 0x08E75914 set and the record
 * for its +78 at 0x09524AF0 (0x354 apart) set, +1 = 1 and placed 0x120 right of and 0x1F above its owner
 * (+88); 0x088231C8 (obj) when the half at 0x08E75914 is clear (0x20 frame). */
SFA_FUNC(088CEC00, by_mode_place_120_or_31c8) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 78);
    c->r[6] = 0x354;
    { int64_t m = (int64_t)(int32_t)c->r[5] * (int32_t)c->r[6]; c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
    c->r[5] = 0x09520000u;
    c->r[8] = *W(ARG(0) + 88);
    c->r[6] = 0x08E70000u;
    c->r[7] = c->r[5] + 0x4AF0;
    *B(ARG(0) + 1) = 0;
    c->r[6] += 0x5910;
    c->r[5] = c->lo;
    c->r[9] = *H(c->r[6] + 6);
    c->r[7] = c->r[5] + c->r[7];
    c->r[10] = 2;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *H(c->r[6] + 4);
    if (c->r[9] == c->r[10] && c->r[5] != 0) {
        c->r[7] = (uint32_t)S8(c->r[7]);
        if (c->r[7] != 0) {
            c->r[5] = 1;
            *B(ARG(0) + 1) = 1;
            c->r[5] = (uint32_t)S16(c->r[8] + 18) + 0x120;
            *H(ARG(0) + 18) = (uint16_t)c->r[5];
            c->r[5] = (uint32_t)S16(c->r[8] + 22) - 0x1F;
            *H(ARG(0) + 22) = (uint16_t)c->r[5];
            c->r[5] = *H(c->r[6] + 4);
        }
    }
    if (c->r[5] == 0) { c->r[31] = 0x088CEC8Cu; f_088231C8(c); }
    frame_out(c);
}

/* (obj): +4 one up, +1 = 1, +14 = 2, +9 and +11 cleared, +24 = 6, +12 = 1, +13 = 3, +86 = 0x12, +84 =
 * 0x51 + the byte at 0x08ACCB10 for +1 of its owner's (+88) record for +78 at 0x09524AF0 (0x354 apart),
 * +148 = 3 (leaf). */
SFA_FUNC(088D053C, start_label_by_owner_record) {
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = 0x354;
    c->r[5] = (uint32_t)S8(c->r[5] + 78);
    c->r[7] = *B(ARG(0) + 4);
    { int64_t m = (int64_t)(int32_t)c->r[5] * (int32_t)c->r[6]; c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
    c->r[5] = c->r[7] + 1;
    c->r[6] = 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    c->r[5] = 2;
    *B(ARG(0) + 1) = 1;
    *B(ARG(0) + 14) = 2;
    c->r[5] = 6;
    *B(ARG(0) + 9) = 0;
    *H(ARG(0) + 24) = 6;
    c->r[5] = 1;
    *B(ARG(0) + 11) = 0;
    c->r[6] = 3;
    *B(ARG(0) + 12) = 1;
    c->r[5] = 0x12;
    *B(ARG(0) + 13) = 3;
    *H(ARG(0) + 86) = 0x12;
    c->r[5] = 0x09524AF0u;
    c->r[6] = c->lo;
    c->r[5] = c->r[6] + c->r[5];
    c->r[5] = (uint32_t)S8(c->r[5] + 1);
    c->r[6] = 0x08ACCB10u;
    c->r[5] += c->r[6];
    c->r[5] = *B(c->r[5]);
    c->r[6] = 3;
    c->r[5] += 0x51;
    *H(ARG(0) + 84) = (uint16_t)c->r[5];
    *W(ARG(0) + 148) = 3;
}

/* (fighter, dy): v0 = 1 when y (+22) + dy (+ the box height byte for its frame, unless at steps 1, 0, 5)
 * is below its floor (+132), else 0 (leaf). */
SFA_FUNC(088D363C, below_floor_by_frame) {
    c->r[8] = *B(ARG(0) + 4);
    c->r[7] = c->r[5] << 16;
    c->r[6] = (uint32_t)S16(ARG(0) + 22);
    c->r[7] = (uint32_t)((int32_t)c->r[7] >> 16);
    c->r[2] = 1;
    c->r[5] = (uint32_t)S16(ARG(0) + 132);
    int box = c->r[8] != c->r[2];
    if (!box) {
        c->r[8] = *B(ARG(0) + 5);
        box = c->r[8] != 0;
        if (!box) {
            c->r[8] = *B(ARG(0) + 6);
            c->r[9] = 5;
            box = c->r[8] != c->r[9];
        }
    }
    if (!box) {
        c->r[7] = c->r[6] + c->r[7];
        c->r[7] = (int32_t)c->r[7] < (int32_t)c->r[5];
    } else {
        c->r[8] = *W(ARG(0) + 28);
        ARG(0) = *W(ARG(0) + 416);
        c->r[8] = *H(c->r[8] + 8);
        ARG(0) = *W(ARG(0) + 16);
        c->r[9] = c->r[8] + c->r[8];
        c->r[8] = c->r[8] + c->r[9];
        c->r[8] <<= 2;
        ARG(0) += c->r[8];
        ARG(0) = *B(ARG(0) + 3);
        ARG(0) += c->r[7];
        ARG(0) = (uint32_t)(int32_t)(int16_t)ARG(0);
        c->r[7] = c->r[6] + ARG(0);
        c->r[7] = (int32_t)c->r[7] < (int32_t)c->r[5];
    }
    if (c->r[7] == 0) c->r[2] = 0;
}

/* (menu): +88 = 4, +136 = 0xFF, +55 = 7, +6 = 0x20, +10 = 0x74, +12, +24 cleared, +14 = 0x42, +26 = 0x10,
 * +56 = 1, the rows at +36, +42, +48 set to 0xFC, +112 = 0x10 and +116 = 8 (leaf). */
SFA_FUNC(088EA2CC, menu_set_rows_fc) {
    c->r[5] = 4;
    c->r[6] = 0xFF;
    *B(ARG(0) + 88) = 4;
    c->r[5] = 7;
    *B(ARG(0) + 136) = 0xFF;
    c->r[6] = 0x20;
    *B(ARG(0) + 55) = 7;
    c->r[5] = 0x74;
    *H(ARG(0) + 6) = 0x20;
    *H(ARG(0) + 10) = 0x74;
    *H(ARG(0) + 12) = 0;
    c->r[5] = 0x42;
    *H(ARG(0) + 24) = 0;
    c->r[6] = 0x10;
    *H(ARG(0) + 14) = 0x42;
    c->r[5] = 1;
    *H(ARG(0) + 26) = 0x10;
    c->r[7] = 0xFC;
    *B(ARG(0) + 56) = 1;
    for (int k = 3; k >= 0; k--) {
        *B(ARG(0) + 48 + k) = 0xFC;
        *B(ARG(0) + 42 + k) = 0xFC;
        *B(ARG(0) + 36 + k) = 0xFC;
    }
    c->r[5] = 8;
    *W(ARG(0) + 112) = 0x10;
    *W(ARG(0) + 116) = 8;
}

/* (fighter): +543 = 2; once +96 is below zero, step 4; until then (in the air, +73 = 1, y +20 by +100
 * and +100 by +108 while its +77 is clear) x (+16) by +96 its way (+11) and +96 by +104; then 0x08861848
 * (0x20 frame). */
SFA_FUNC(088F459C, drift_until_96_step_4) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 96);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 543) = 2;
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = 4;
        *B(ARG(0) + 7) = 4;
    } else {
        c->r[7] = (uint32_t)S8(ARG(0) + 77);
        c->r[6] = *W(ARG(0) + 16);
        if (c->r[7] == 0) {
            c->r[7] = *W(ARG(0) + 20);
            c->r[8] = 1;
            c->r[9] = *W(ARG(0) + 100);
            *B(ARG(0) + 73) = 1;
            c->r[8] = *W(ARG(0) + 108);
            c->r[7] += c->r[9];
            *W(ARG(0) + 20) = c->r[7];
            c->r[7] = c->r[9] + c->r[8];
            *W(ARG(0) + 100) = c->r[7];
        }
        c->r[7] = *B(ARG(0) + 11);
        c->r[6] = c->r[7] == 0 ? c->r[6] - c->r[5] : c->r[6] + c->r[5];
        *W(ARG(0) + 16) = c->r[6];
        c->r[6] = *W(ARG(0) + 104);
        c->r[5] += c->r[6];
        *W(ARG(0) + 96) = c->r[5];
    }
    c->r[31] = 0x088F4620u; f_08861848(c);
    frame_out(c);
}

void f_0886AE04(Cpu *c); void f_08821330(Cpu *c); void f_0890CC44(Cpu *c); void f_0890CC04(Cpu *c);

/* (fighter): +543 = 2; once +96 is below zero, step 4; until then (in the air, +73 = 1, y +20 by +100
 * and +100 by +108 while its +77 is clear) x (+16) by +96 its way (+11) and +96 by +104; then 0x08861848
 * (0x20 frame). The same as 0x088F459C. */
SFA_FUNC(088F938C, drift_until_96_step_4_b) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 96);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 543) = 2;
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = 4;
        *B(ARG(0) + 7) = 4;
    } else {
        c->r[7] = (uint32_t)S8(ARG(0) + 77);
        c->r[6] = *W(ARG(0) + 16);
        if (c->r[7] == 0) {
            c->r[7] = *W(ARG(0) + 20);
            c->r[8] = 1;
            c->r[9] = *W(ARG(0) + 100);
            *B(ARG(0) + 73) = 1;
            c->r[8] = *W(ARG(0) + 108);
            c->r[7] += c->r[9];
            *W(ARG(0) + 20) = c->r[7];
            c->r[7] = c->r[9] + c->r[8];
            *W(ARG(0) + 100) = c->r[7];
        }
        c->r[7] = *B(ARG(0) + 11);
        c->r[6] = c->r[7] == 0 ? c->r[6] - c->r[5] : c->r[6] + c->r[5];
        *W(ARG(0) + 16) = c->r[6];
        c->r[6] = *W(ARG(0) + 104);
        c->r[5] += c->r[6];
        *W(ARG(0) + 96) = c->r[5];
    }
    c->r[31] = 0x088F9410u; f_08861848(c);
    frame_out(c);
}

/* (fighter): x (+16) by +96, y (+20) by +100 and +100 by +108; once +100 runs below zero, +7 one up,
 * +100, +104, +96 cleared, +108 = -0x9000 and 0x088616EC (fighter, 0x3D); until then 0x08861848; then
 * 0x0886DDCC (s0 kept, 0x20 frame). */
SFA_FUNC(088FB0E0, arc_until_100_16ec_3d_ddcc) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = *W(ARG(0) + 20);
    c->r[5] += c->r[6];
    c->r[6] = *W(ARG(0) + 100);
    *W(ARG(0) + 16) = c->r[5];
    c->r[5] = *W(ARG(0) + 108);
    c->r[7] += c->r[6];
    *W(ARG(0) + 20) = c->r[7];
    c->r[5] = c->r[6] + c->r[5];
    *W(ARG(0) + 100) = c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x088FB160u; f_08861848(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        *W(c->r[16] + 100) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 96) = 0;
        ARG(0) = 0xFFFF7000u;
        *W(c->r[16] + 108) = 0xFFFF7000u;
        ARG(0) = c->r[16];
        c->r[5] = 0x3D; c->r[31] = 0x088FB150u; f_088616EC(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x088FB168u; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (fighter): y (+20) by +100, x (+16) by +96 and +100 by +108; once y (+22) is below its floor (+132),
 * it stands on it, the byte at 0x092E124B = 0x18, step 5 and +96 = 0x60000 (negated when its +11 is
 * set); then 0x08861848 (0x20 frame). */
SFA_FUNC(088FBA00, arc_below_floor_step_5_slide) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 20);
    c->r[6] = *W(ARG(0) + 16);
    c->r[7] = *W(ARG(0) + 100);
    c->r[8] = *W(ARG(0) + 96);
    c->r[5] += c->r[7];
    c->r[6] += c->r[8];
    *W(ARG(0) + 20) = c->r[5];
    *W(ARG(0) + 16) = c->r[6];
    c->r[5] = *W(ARG(0) + 108);
    c->r[6] = (uint32_t)S16(ARG(0) + 22);
    c->r[7] += c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 132);
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] = (int32_t)c->r[6] < (int32_t)c->r[5];
    *W(ARG(0) + 100) = c->r[7];
    if (c->r[6] != 0) {
        *H(ARG(0) + 22) = (uint16_t)c->r[5];
        c->r[6] = 0x092E0000u;
        *H(ARG(0) + 20) = 0;
        c->r[5] = 0x18;
        c->r[6] += 0x1228;
        *B(c->r[6] + 35) = 0x18;
        c->r[5] = 5;
        *B(ARG(0) + 7) = 5;
        c->r[5] = 0x60000;
        c->r[6] = *B(ARG(0) + 11);
        *W(ARG(0) + 96) = 0x60000;
        if (c->r[6] != 0) {
            c->r[5] = 0 - *W(ARG(0) + 96);
            *W(ARG(0) + 96) = c->r[5];
        }
    }
    c->r[31] = 0x088FBA88u; f_08861848(c);
    frame_out(c);
}

/* (fighter): step 2 (7 with +193 set); when 0x0886AE04 (fighter, 0x52, or 0x53 with +193) says so,
 * 0x08821330 when its +373 is set and +82 kept to its low byte with 0xC00 set; else step 1 and
 * 0x088616EC (fighter, 0x2A) (s0 kept, 0x20 frame). */
SFA_FUNC(088FFC24, ae04_by_193_82_c00_or_16ec_2a) {
    c->r[29] -= 0x20;
    c->r[5] = 2;
    c->r[6] = (uint32_t)S8(ARG(0) + 193);
    *B(ARG(0) + 7) = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[6] != 0) {
        ARG(0) = 7;
        *B(c->r[16] + 7) = 7;
        ARG(0) = 0x53;
    } else {
        ARG(0) = 0x52;
    }
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x088FFC64u; f_0886AE04(c);
    int no = c->r[2] == 0;
    ARG(0) = 1;
    if (no) {
        *B(c->r[16] + 7) = 1;
        ARG(0) = c->r[16];
        c->r[5] = 0x2A; c->r[31] = 0x088FFCACu; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x088FFC80u; f_08821330(c); }
    ARG(0) = (uint32_t)S16(c->r[16] + 82) & 0xFF;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 82) | 0xC00;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    frame_s0_out(c);
}

/* (fighter): +6 = 3, +82 = 0x3C, then 0x0886163C (fighter, 0x23 at +112 0x90 or +692 6, else 0x23 + the
 * byte at 0x08A51448 for +692 less one, or for the low four bits of the byte at 0x08E75930 when +692 is
 * clear) (0x20 frame). */
SFA_FUNC(089010D4, f163c_23_by_692_1448) {
    c->r[29] -= 0x20;
    c->r[5] = 3;
    c->r[6] = 0x3C;
    *B(ARG(0) + 6) = 3;
    *H(ARG(0) + 82) = 0x3C;
    c->r[6] = (uint32_t)S16(ARG(0) + 112);
    c->r[7] = 0x90;
    *W(c->r[29] + 16) = c->r[31];
    int full = c->r[6] == c->r[7];
    c->r[5] = 0;
    if (!full) {
        c->r[6] = (uint32_t)S8(ARG(0) + 692);
        c->r[7] = 6;
        int six = c->r[6] == c->r[7];
        c->r[5] += 0x23;
        if (six) {
            c->r[5] &= 0xFFFF; c->r[31] = 0x08901158u; f_0886163C(c);
            frame_out(c);
            return;
        }
        c->r[5] = (uint32_t)(int32_t)(int8_t)c->r[6] & 0xFFFF;
        int zero = c->r[5] == 0;
        c->r[5] -= 1;
        if (zero) {
            c->r[5] = 0x08E75910u;
            c->r[5] = *B(c->r[5] + 32) & 0xF;
        } else {
            c->r[5] &= 0xFFFF;
        }
        c->r[6] = 0x08A51448u;
        c->r[5] += c->r[6];
        c->r[5] = *B(c->r[5]) & 0xFF;
    }
    c->r[5] += 0x23;
    c->r[5] &= 0xFFFF; c->r[31] = 0x08901158u; f_0886163C(c);
    frame_out(c);
}

/* (fighter): 0x0890CC44; once it is down to its floor (+132), +73 cleared, it stands on it, 0x0887C614
 * and 0x0886469C; before that 0x0890CC04 and 0x0886E3CC (the pair of bytes for its +194 at 0x08A58184,
 * 4) for it and its owner (+92) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0890B4E0, cc44_land_469c_or_cc04_e3cc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0890B4F8u; f_0890CC44(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x0890B568u; f_0887C614(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0890B570u; f_0886469C(c);
        tail_s0_s1(c);
        return;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0890B514u; f_0890CC04(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0x08A60000u;
    c->r[17] = c->r[5] - 0x7E7C;
    ARG(0) += c->r[17];
    c->r[5] = *B(ARG(0));
    ARG(0) = c->r[16];
    c->r[6] = 4; c->r[31] = 0x0890B534u; f_0886E3CC(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = *W(c->r[16] + 92);
    ARG(0) += c->r[17];
    c->r[6] = *B(ARG(0) + 1);
    ARG(0) = c->r[5];
    c->r[5] = c->r[6];
    c->r[6] = 4; c->r[31] = 0x0890B554u; f_0886E3CC(c);
    tail_s0_s1(c);
}

void f_0886B144(Cpu *c); void f_08822EAC(Cpu *c); void f_0882196C(Cpu *c); void f_0891E914(Cpu *c);
void f_088768F0(Cpu *c);

/* (fighter): 0x08861848 until bit 7 of its +75 is set; then its owner's (+92) +568 and +698 = 1,
 * 0x0886B144 (fighter, 0x49), +7 one up, its speeds set (+96 -0x20000, +100 0x44000, +104 0, +108
 * -0x4800), in the air (+73 = 1) and 0x088616EC (fighter, 0xD) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0890B634, by_75_owner_b144_49_leap_16ec_d) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x0890B658u; f_08861848(c); tail_s0_s1(c); return; }
    ARG(0) = *W(c->r[16] + 92);
    c->r[17] = 1;
    *B(ARG(0) + 568) = 1;
    *B(ARG(0) + 698) = 1;
    ARG(0) = c->r[16];
    c->r[5] = 0x49; c->r[31] = 0x0890B67Cu; f_0886B144(c);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 0xFFFE0000u;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[16] + 96) = 0xFFFE0000u;
    ARG(0) = 0x44000;
    *W(c->r[16] + 100) = 0x44000;
    ARG(0) = 0xFFFFB800u;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 108) = 0xFFFFB800u;
    *B(c->r[16] + 73) = 1;
    ARG(0) = c->r[16];
    c->r[5] = 0xD; c->r[31] = 0x0890B6B8u; f_088616EC(c);
    tail_s0_s1(c);
}

/* (fighter): bit +337 set in the byte at 0x092E1233 when bit 7 of its +75 is set; a pending +77 cleared
 * with new objects 0x08822EAC (0x3A, 0) and (0x3A, 1) owned by it (+88, +1 cleared); then 0x08861848 (s0
 * kept, 0x20 frame). */
SFA_FUNC(0890CEA4, by_75_mark_if_77_spawn_3a_pair) {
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
        c->r[5] = 0; c->r[31] = 0x0890CEF8u; f_08822EAC(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            *B(ARG(0) + 1) = 0;
            *W(ARG(0) + 88) = c->r[16];
            ARG(0) = 0x3A;
            c->r[5] = 1; c->r[31] = 0x0890CF18u; f_08822EAC(c);
            ARG(0) = c->r[2];
            if (ARG(0) != 0) {
                *B(ARG(0) + 1) = 0;
                *W(ARG(0) + 88) = c->r[16];
            }
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0890CF34u; f_08861848(c);
    frame_s0_out(c);
}

/* (obj): +4 one up, +9 and +14 cleared, +38 its owner's (+88), +12 = 1, +13 the owner's + 2, placed at
 * the pair of halves for the owner's +337 at 0x08A5B308, then 0x0882196C (obj, the script word at
 * 0x08A586B0) (0x20 frame). */
SFA_FUNC(08913FCC, start_at_owner_side_196c_86b0) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 4);
    c->r[6] = *W(ARG(0) + 88);
    c->r[5] += 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    *B(ARG(0) + 9) = 0;
    *B(ARG(0) + 14) = 0;
    c->r[5] = (uint32_t)S16(c->r[6] + 38);
    c->r[7] = 1;
    *H(ARG(0) + 38) = (uint16_t)c->r[5];
    *B(ARG(0) + 12) = 1;
    c->r[5] = *B(c->r[6] + 13) + 2u;
    *B(ARG(0) + 13) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S8(c->r[6] + 337);
    c->r[7] = 0x08A5B308u;
    c->r[5] <<= 1;
    c->r[5] += c->r[5];
    c->r[5] += c->r[7];
    c->r[5] = *H(c->r[5]);
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S8(c->r[6] + 337);
    c->r[5] <<= 1;
    c->r[5] += c->r[5];
    c->r[5] += c->r[7];
    c->r[5] = *H(c->r[5] + 2);
    c->r[6] = 0x08A60000u;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    c->r[5] = c->r[6] - 0x7978;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(c->r[5] + 40); c->r[31] = 0x08914050u; f_0882196C(c);
    frame_out(c);
}

/* (obj): +9 = 1, it sits 0x40 ahead of its owner's owner (+88, +92: x +18 on its floor +132, its way
 * +11) with +96 0x20000 that way and +104 cleared, y (+22) up by 0x40, +100 = 0x80000, +108 = -0x8000
 * and 0x0891E914 (obj, 0xC) (0x20 frame). */
SFA_FUNC(0891E2F0, ahead_of_owner_owner_e914_c) {
    c->r[29] -= 0x20;
    c->r[5] = 1;
    c->r[6] = *W(ARG(0) + 88);
    *B(ARG(0) + 9) = 1;
    c->r[6] = *W(c->r[6] + 92);
    c->r[5] = (uint32_t)S16(c->r[6] + 18);
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[7] = (uint32_t)S16(c->r[6] + 132);
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    *H(ARG(0) + 22) = (uint16_t)c->r[7];
    c->r[6] = *B(c->r[6] + 11);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] != 0) {
        c->r[5] += 0x40;
        *H(ARG(0) + 18) = (uint16_t)c->r[5];
        c->r[5] = 0x20000;
        *W(ARG(0) + 96) = 0x20000;
    } else {
        c->r[5] -= 0x40;
        *H(ARG(0) + 18) = (uint16_t)c->r[5];
        c->r[5] = 0xFFFE0000u;
        *W(ARG(0) + 96) = 0xFFFE0000u;
    }
    *W(ARG(0) + 104) = 0;
    c->r[5] = (uint32_t)S16(ARG(0) + 22) + 0x40;
    c->r[6] = 0x80000;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    c->r[5] = 0xFFFF8000u;
    *W(ARG(0) + 100) = 0x80000;
    *W(ARG(0) + 108) = 0xFFFF8000u;
    c->r[5] = 0xC; c->r[31] = 0x0891E374u; f_0891E914(c);
    frame_out(c);
}

/* (obj): a new object 0x08822EAC (0x29, 5) owned by it (+88) with its +14, +38, +24, +11, x (+18), y
 * (+22) and its own owner's +12, +13, +86 and +164 (s0 kept, 0x20 frame). */
SFA_FUNC(0891EE04, spawn_29_5_copy_owner) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x29;
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 5; c->r[31] = 0x0891EE20u; f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) {
        c->r[5] = *B(c->r[16] + 14);
        *B(ARG(0) + 14) = (uint8_t)c->r[5];
        c->r[5] = *W(c->r[16] + 88);
        *W(ARG(0) + 88) = c->r[16];
        c->r[6] = (uint32_t)S8(c->r[5] + 12);
        *B(ARG(0) + 12) = (uint8_t)c->r[6];
        c->r[6] = *B(c->r[5] + 13);
        *B(ARG(0) + 13) = (uint8_t)c->r[6];
        c->r[6] = (uint32_t)S16(c->r[16] + 38);
        *H(ARG(0) + 38) = (uint16_t)c->r[6];
        c->r[6] = *H(c->r[16] + 24);
        *H(ARG(0) + 24) = (uint16_t)c->r[6];
        c->r[6] = *B(c->r[16] + 11);
        *B(ARG(0) + 11) = (uint8_t)c->r[6];
        c->r[6] = (uint32_t)S16(c->r[16] + 18);
        *H(ARG(0) + 18) = (uint16_t)c->r[6];
        c->r[6] = (uint32_t)S16(c->r[16] + 22);
        *H(ARG(0) + 22) = (uint16_t)c->r[6];
        c->r[6] = *H(c->r[5] + 86);
        *H(ARG(0) + 86) = (uint16_t)c->r[6];
        c->r[5] = *W(c->r[5] + 164);
        *W(ARG(0) + 164) = c->r[5];
    }
    frame_s0_out(c);
}

/* (obj): its count at +82 one down; once it runs below zero +0 = 1, steps 1, 0, 0, 0, +96 negated (or
 * with its +347 set, +96 its +104 the way its owner (+88) faces), +100 = 0x40000 and +108 cleared; then
 * 0x088768F0 (0x20 frame). */
SFA_FUNC(0893A158, count_82_turn_rise_68f0) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = 1;
        *B(ARG(0)) = 1;
        c->r[6] = *W(ARG(0) + 96);
        *B(ARG(0) + 4) = 1;
        *B(ARG(0) + 5) = 0;
        *B(ARG(0) + 6) = 0;
        *B(ARG(0) + 7) = 0;
        c->r[5] = 0 - c->r[6];
        c->r[6] = (uint32_t)S8(ARG(0) + 347);
        *W(ARG(0) + 96) = c->r[5];
        if (c->r[6] != 0) {
            c->r[5] = *W(ARG(0) + 104);
            c->r[6] = *W(ARG(0) + 88);
            *W(ARG(0) + 96) = c->r[5];
            c->r[5] = *B(c->r[6] + 11);
            if (c->r[5] != 0) {
                c->r[5] = 0 - *W(ARG(0) + 96);
                *W(ARG(0) + 96) = c->r[5];
            }
        }
        c->r[5] = 0x40000;
        *W(ARG(0) + 100) = 0x40000;
        *W(ARG(0) + 108) = 0;
    }
    c->r[31] = 0x0893A1DCu; f_088768F0(c);
    frame_out(c);
}

void f_0887E560(Cpu *c); void f_0886AE04(Cpu *c); void f_0886C6EC(Cpu *c); void f_0886D2EC(Cpu *c);

/* (fighter): while it is rising (+100 not below zero), y (+20) by +100 and +100 by +108, and while above
 * its floor (+132, as unsigned halves) x (+16) by +96 and +96 by +104; then +560..+562 and +656 cleared,
 * +7 one up and 0x088616EC (fighter, 2) (0x20 frame). */
SFA_FUNC(0893EA40, rise_drift_then_16ec_2) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 100);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] >= 0) {
        c->r[6] = *W(ARG(0) + 20);
        c->r[7] = *W(ARG(0) + 108);
        c->r[6] += c->r[5];
        *W(ARG(0) + 20) = c->r[6];
        c->r[6] = (uint32_t)S16(ARG(0) + 132);
        c->r[5] += c->r[7];
        c->r[7] = (uint32_t)S16(ARG(0) + 22);
        *W(ARG(0) + 100) = c->r[5];
        c->r[5] = c->r[6] & 0xFFFF;
        c->r[6] = c->r[7] & 0xFFFF;
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
        if (c->r[5] != 0) {
            c->r[5] = *W(ARG(0) + 16);
            c->r[6] = *W(ARG(0) + 96);
            c->r[7] = *W(ARG(0) + 104);
            c->r[5] += c->r[6];
            *W(ARG(0) + 16) = c->r[5];
            c->r[5] = c->r[6] + c->r[7];
            *W(ARG(0) + 96) = c->r[5];
        }
    }
    c->r[5] = *B(ARG(0) + 7);
    *B(ARG(0) + 562) = 0;
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *B(ARG(0) + 560) = 0;
    *B(ARG(0) + 561) = 0;
    *B(ARG(0) + 656) = 0;
    c->r[5] = 2; c->r[31] = 0x0893EAC8u; f_088616EC(c);
    frame_out(c);
}

/* (fighter): with its +77 at 2, +77 cleared, the byte at 0x092E124B = 0x3C, 0x0887E560, 0x0886E3CC (8,
 * 0x10) for it and its owner (+92), 0x08861848 and 0x0886B68C (fighter, 0x6C); at 1, step 2 and
 * 0x0886B144 (fighter, 0x46); otherwise (and after that) 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(08946664, by_77_e560_e3cc_b68c_or_b144_46) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 2;
    *W(c->r[29] + 20) = c->r[31];
    int two = ARG(0) == c->r[5];
    c->r[5] = 1;
    if (two) {
        c->r[5] = 0x092E1228u;
        *B(c->r[16] + 77) = 0;
        ARG(0) = 0x3C;
        *B(c->r[5] + 35) = 0x3C;
        ARG(0) = c->r[16]; c->r[31] = 0x089466A0u; f_0887E560(c);
        ARG(0) = c->r[16]; c->r[5] = 8; c->r[6] = 0x10; c->r[31] = 0x089466B0u; f_0886E3CC(c);
        ARG(0) = *W(c->r[16] + 92); c->r[5] = 8; c->r[6] = 0x10; c->r[31] = 0x089466C0u; f_0886E3CC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089466C8u; f_08861848(c);
        ARG(0) = c->r[16]; c->r[5] = 0x6C; c->r[31] = 0x089466D4u; f_0886B68C(c);
        frame_s0_out(c);
        return;
    }
    int one = ARG(0) == c->r[5];
    ARG(0) = 2;
    if (one) {
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16];
        c->r[5] = 0x46; c->r[31] = 0x089466F4u; f_0886B144(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089466FCu; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): step 4, 0x0886CA2C (fighter, 3), +104 cleared, +100 = 0x20000, +108 = -0x4000, +96 =
 * 0x28000 its way (+11; -0x28000 when set), cleared when (with +373 clear) bit +11 of +752 is set, then
 * 0x088616EC (fighter, 0x39) (s0 kept, 0x20 frame). */
SFA_FUNC(08946CEC, ca2c_3_hop_by_752_16ec_39) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 4;
    *B(c->r[16] + 7) = 4;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 3; c->r[31] = 0x08946D10u; f_0886CA2C(c);
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0x20000;
    *W(c->r[16] + 100) = 0x20000;
    c->r[5] = 0xFFFFC000u;
    ARG(0) = *B(c->r[16] + 11);
    *W(c->r[16] + 108) = 0xFFFFC000u;
    c->r[5] = ARG(0) != 0 ? 0xFFFD8000u : 0x28000u;
    c->r[6] = (uint32_t)S8(c->r[16] + 373);
    if (c->r[6] == 0) {
        c->r[6] = *H(c->r[16] + 752);
        c->r[7] = 1;
        ARG(0) = c->r[7] << (ARG(0) & 31);
        ARG(0) = c->r[6] & ARG(0);
        if (ARG(0) != 0) c->r[5] = 0;
    }
    *W(c->r[16] + 96) = c->r[5];
    ARG(0) = c->r[16];
    c->r[5] = 0x39; c->r[31] = 0x08946D74u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): 0x0886CA2C (fighter, 1); when 0x0886AE04 (fighter, 0x3A) says so, step 2, 0x0886CA2C
 * (fighter, 3), +104 and +96 cleared, +100 = 0x10000, +108 = -0x6000, 0x0887C408 (fighter, +337, the
 * half at 0x08A749FA) and 0x088616EC (fighter, 0x1C); else step 1 and 0x088616EC (fighter, 0x3D) (s0
 * kept, 0x20 frame). */
SFA_FUNC(08946F94, ca2c_ae04_3a_hop_c408_16ec_1c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1; c->r[31] = 0x08946FACu; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[5] = 0x3A; c->r[31] = 0x08946FB8u; f_0886AE04(c);
    int no = c->r[2] == 0;
    ARG(0) = 1;
    if (no) {
        *B(c->r[16] + 7) = 1;
        ARG(0) = c->r[16];
        c->r[5] = 0x3D; c->r[31] = 0x08947028u; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = 2;
    *B(c->r[16] + 7) = 2;
    ARG(0) = c->r[16];
    c->r[5] = 3; c->r[31] = 0x08946FD4u; f_0886CA2C(c);
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 96) = 0;
    ARG(0) = 0x10000;
    c->r[5] = 0xFFFFA000u;
    *W(c->r[16] + 100) = 0x10000;
    *W(c->r[16] + 108) = 0xFFFFA000u;
    ARG(0) = 0x08A749E4u;
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    c->r[6] = *H(ARG(0) + 22);
    ARG(0) = c->r[16]; c->r[31] = 0x08947004u; f_0887C408(c);
    ARG(0) = c->r[16]; c->r[5] = 0x1C; c->r[31] = 0x08947010u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): +6 = 3, +82 = 0x3C, then 0x0886163C (fighter, 0x23 at +112 0x90 or +692 6, else 0x23 + the
 * byte at 0x08A7E720 for +692 less one, or for the low four bits of the byte at 0x08E75930 when +692 is
 * clear) (0x20 frame). The same as 0x089010D4 with another table. */
SFA_FUNC(0894EB9C, f163c_23_by_692_e720) {
    c->r[29] -= 0x20;
    c->r[5] = 3;
    c->r[6] = 0x3C;
    *B(ARG(0) + 6) = 3;
    *H(ARG(0) + 82) = 0x3C;
    c->r[6] = (uint32_t)S16(ARG(0) + 112);
    c->r[7] = 0x90;
    *W(c->r[29] + 16) = c->r[31];
    int full = c->r[6] == c->r[7];
    c->r[5] = 0;
    if (!full) {
        c->r[6] = (uint32_t)S8(ARG(0) + 692);
        c->r[7] = 6;
        int six = c->r[6] == c->r[7];
        c->r[5] += 0x23;
        if (six) {
            c->r[5] &= 0xFFFF; c->r[31] = 0x0894EC20u; f_0886163C(c);
            frame_out(c);
            return;
        }
        c->r[5] = (uint32_t)(int32_t)(int8_t)c->r[6] & 0xFFFF;
        int zero = c->r[5] == 0;
        c->r[5] -= 1;
        if (zero) {
            c->r[5] = 0x08E75910u;
            c->r[5] = *B(c->r[5] + 32) & 0xF;
        } else {
            c->r[5] &= 0xFFFF;
        }
        c->r[6] = 0x08A7E720u;
        c->r[5] += c->r[6];
        c->r[5] = *B(c->r[5]) & 0xFF;
    }
    c->r[5] += 0x23;
    c->r[5] &= 0xFFFF; c->r[31] = 0x0894EC20u; f_0886163C(c);
    frame_out(c);
}

/* (fighter): v0 = 1 when its +386 is not 1, its +366 has reached 48 and 0x0886C6EC says so; then steps
 * 1, 0, 8, 0, +236 and +235 = 1, facing (+11) from +697, +194 = 2 and 0x0886D2EC; else v0 = 0 (s0..s2
 * kept, 0x20 frame). */
SFA_FUNC(089534C8, try_start_8_c6ec_236_1) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = 0;
    c->r[17] = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 28) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != c->r[17]) {
        ARG(0) = (uint32_t)S16(c->r[16] + 366);
        ARG(0) = (int32_t)ARG(0) < 48;
        if (ARG(0) == 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x08953508u; f_0886C6EC(c);
            int no = c->r[2] == 0;
            ARG(0) = 1;
            if (!no) {
                *B(c->r[16] + 4) = 1;
                ARG(0) = 8;
                *B(c->r[16] + 5) = 0;
                *B(c->r[16] + 6) = 8;
                *B(c->r[16] + 7) = 0;
                ARG(0) = (uint32_t)S8(c->r[16] + 697);
                *B(c->r[16] + 236) = 1;
                *B(c->r[16] + 235) = 1;
                c->r[5] = 2;
                *B(c->r[16] + 11) = (uint8_t)ARG(0);
                c->r[18] = c->r[17];
                *B(c->r[16] + 194) = 2;
                ARG(0) = c->r[16]; c->r[31] = 0x08953548u; f_0886D2EC(c);
            }
        }
    }
    c->r[2] = c->r[18];
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}
