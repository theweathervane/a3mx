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


void f_0887DF88(Cpu *c); void f_0897B4FC(Cpu *c);

/* (fighter): its count at +0x336 one down; once it runs below zero +7 one up, +100 = -0x100000, +104 and
 * +96 cleared and 0x088616EC (fighter, 0xB); until then x (+16) 0x4000 its way (+11), y (+20) up by
 * 0x4000 and 0x08861848 (0x20 frame). The same as 0x0890B174. */
SFA_FUNC(08954DB0, count_336_drift_or_16ec_b_2) {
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
        c->r[5] = 0xB; c->r[31] = 0x08954DFCu; f_088616EC(c);
        frame_out(c);
        return;
    }
    c->r[6] = *B(ARG(0) + 11);
    c->r[5] = *W(ARG(0) + 16);
    c->r[5] += c->r[6] != 0 ? 0x4000u : 0xFFFFC000u;
    *W(ARG(0) + 16) = c->r[5];
    c->r[6] = *W(ARG(0) + 20) + 0x4000;
    *W(ARG(0) + 20) = c->r[6]; c->r[31] = 0x08954E34u; f_08861848(c);
    frame_out(c);
}

/* (obj): +4 one up, +9 = 1, +14 and +24 its owner's (+88), +12 cleared, placed 0x30 ahead of the owner
 * (x +18, its way +11) on the owner's floor (+132), +100 cleared, +108 = 0x3000, +86 = 5 and 0x0887DF88
 * (obj, 0x15) (0x20 frame). */
SFA_FUNC(0895B184, ahead_of_owner_df88_15) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 4);
    c->r[6] = *W(ARG(0) + 88);
    c->r[5] += 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    c->r[5] = 1;
    *B(ARG(0) + 9) = 1;
    c->r[5] = *B(c->r[6] + 14);
    *B(ARG(0) + 14) = (uint8_t)c->r[5];
    c->r[5] = *H(c->r[6] + 24);
    *B(ARG(0) + 12) = 0;
    *H(ARG(0) + 24) = (uint16_t)c->r[5];
    c->r[7] = *B(c->r[6] + 11);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (uint32_t)S16(c->r[6] + 18);
    c->r[5] += c->r[7] != 0 ? 0xFFFFFFD0u : 0x30u;
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[6] = (uint32_t)S16(c->r[6] + 132);
    *H(ARG(0) + 22) = (uint16_t)c->r[6];
    c->r[5] = 0x3000;
    *W(ARG(0) + 100) = 0;
    c->r[6] = 5;
    *W(ARG(0) + 108) = 0x3000;
    *H(ARG(0) + 86) = 5;
    c->r[5] = 0x15; c->r[31] = 0x0895B200u; f_0887DF88(c);
    frame_out(c);
}

/* (fighter): its count at +83 one down; at zero +196 one up, its owner's (+92) +698 = 1, 0x0886B144
 * (fighter, 0x61) and its speeds set (+96 -0x20000, +100 0x50000, +104 0, +108 -0x3C00); otherwise
 * 0x0886DDCC (s0 kept, 0x20 frame). */
SFA_FUNC(0895E32C, count_83_b144_61_leap_or_ddcc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = c->r[16] + 0x52;
    ARG(0) = *W(c->r[16] + 92);
    c->r[6] = (uint32_t)S8(c->r[5] + 1) - 1;
    c->r[7] = c->r[6] << 24;
    *B(c->r[5] + 1) = (uint8_t)c->r[6];
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 24);
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0895E368u; f_0886DDCC(c); frame_s0_out(c); return; }
    c->r[5] = (uint32_t)S8(c->r[16] + 196);
    c->r[6] = 1;
    c->r[5] += 1;
    *B(c->r[16] + 196) = (uint8_t)c->r[5];
    *B(ARG(0) + 698) = 1;
    ARG(0) = c->r[16];
    c->r[5] = 0x61; c->r[31] = 0x0895E38Cu; f_0886B144(c);
    *W(c->r[16] + 96) = 0xFFFE0000u;
    *W(c->r[16] + 100) = 0x50000;
    ARG(0) = 0xFFFFC400u;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 108) = 0xFFFFC400u;
    frame_s0_out(c);
}

/* (fighter): when its +77 is set, +77 cleared, the words at 0x08B03FB4 set to (0x11, 0x55, 0) and
 * 0x0897B4FC (fighter, 0x11, 0x55, 0); then when bit 7 of its +75 is set, facing (+11) from +697 and
 * 0x0886469C, else 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0897B9AC, if_77_b4fc_by_75_469c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = 0x11;
        c->r[5] = 0x08B00000u;
        *W(c->r[5] + 16308) = 0x11;
        c->r[6] = 0x55;
        ARG(0) = 0x08B00000u;
        *W(ARG(0) + 16312) = 0x55;
        *W(ARG(0) + 16316) = 0;
        c->r[5] = 0x11;
        c->r[6] = 0x55;
        ARG(0) = c->r[16];
        c->r[7] = 0; c->r[31] = 0x0897B9FCu; f_0897B4FC(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
    if (ARG(0) != 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        ARG(0) = c->r[16];
        *B(c->r[16] + 11) = (uint8_t)c->r[5]; c->r[31] = 0x0897BA1Cu; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x0897BA2Cu; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): 0x08861848; then when its +77 is set, +77 cleared and, unless its +373 is set, +7 one up and
 * 0x088616EC (fighter, 0x30) at once, or with bit 15 of +362 once its count at +82 runs out (s0 kept,
 * 0x20 frame). */
SFA_FUNC(0897E634, f1848_if_77_16ec_30_by_362) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0897E648u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { frame_s0_out(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 77) = 0;
    if (ARG(0) != 0) { frame_s0_out(c); return; }
    ARG(0) = *H(c->r[16] + 362) & 0x8000;
    if (ARG(0) == 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x30; c->r[31] = 0x0897E688u; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if (ARG(0) == 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x30; c->r[31] = 0x0897E6C0u; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* (fighter): its count at +82 one down (at zero +0x345 = -1); while its +10 is set the count at +0x344
 * one down, at zero +10 and +123 cleared; then the handler for its +196 at 0x08A92734 called with it
 * (0x20 frame). */
SFA_FUNC(0897E75C, counts_82_344_handler_by_196) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if (c->r[5] == 0) {
        c->r[5] = 0xFFFFFFFFu;
        c->r[6] = ARG(0) + 0x334;
        *B(c->r[6] + 17) = 0xFF;
    }
    c->r[5] = *B(ARG(0) + 10);
    int clear = c->r[5] == 0;
    c->r[5] = ARG(0) + 0x334;
    if (!clear) {
        c->r[6] = (uint32_t)S8(c->r[5] + 16) - 1;
        c->r[7] = c->r[6] << 24;
        *B(c->r[5] + 16) = (uint8_t)c->r[6];
        c->r[5] = (uint32_t)((int32_t)c->r[7] >> 24);
        if (c->r[5] == 0) {
            *B(ARG(0) + 10) = 0;
            *B(ARG(0) + 123) = 0;
        }
    }
    c->r[5] = (uint32_t)S8(ARG(0) + 196);
    c->r[6] = 0x08A92734u;
    c->r[5] <<= 2;
    c->r[5] += c->r[6];
    c->r[5] = *W(c->r[5]);
    c->r[31] = 0x0897E7D8u; rt_call_indirect(c, c->r[5]);
    frame_out(c);
}

void f_08863114(Cpu *c); void f_0882196C(Cpu *c);

/* (fighter): 0x08861848; then when its +77 is set, +77 cleared, +7 one up, x (+18) 0x18 its way (+11),
 * in the air (+73 = 1) and its speeds set (+96 0x50000, +104 -0x1000, +100 0x2E000, +108 -0x5400) (s0
 * kept, 0x20 frame). */
SFA_FUNC(0898392C, f1848_if_77_step_18_leap) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08983940u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = c->r[5] != 0 ? 0x18u : 0xFFFFFFE8u;
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        c->r[6] = 1;
        ARG(0) = c->r[5] + ARG(0);
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        *B(c->r[16] + 73) = 1;
        *W(c->r[16] + 96) = 0x50000;
        c->r[5] = 0xFFFFF000u;
        *W(c->r[16] + 104) = 0xFFFFF000u;
        ARG(0) = 0x2E000;
        c->r[5] = 0xFFFFAC00u;
        *W(c->r[16] + 100) = 0x2E000;
        *W(c->r[16] + 108) = 0xFFFFAC00u;
    }
    frame_s0_out(c);
}

/* (fighter): +6 one up, +82 = 0x3C, +692 one down (below zero: picked again from 0x08A955B8 by
 * 0x08821368 & 0xF), then 0x0886163C (fighter, the half for +692 at 0x08A955C8) (s0 kept, 0x20
 * frame). */
SFA_FUNC(08989330, count_692_by_55b8_163c_by_55c8) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 6);
    c->r[6] = (uint32_t)S8(ARG(0) + 692);
    c->r[5] += 1;
    c->r[7] = 0x3C;
    *B(ARG(0) + 6) = (uint8_t)c->r[5];
    c->r[5] = c->r[6] - 1;
    *H(ARG(0) + 82) = 0x3C;
    c->r[6] = c->r[5] << 24;
    *B(ARG(0) + 692) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 24);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        c->r[31] = 0x08989374u; f_08821368(c);
        c->r[5] = 0x08A955B8u;
        ARG(0) = (c->r[2] & 0xF) + c->r[5];
        ARG(0) = *B(ARG(0));
        *B(c->r[16] + 692) = (uint8_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 692);
    c->r[5] = 0x08A955C8u;
    ARG(0) += ARG(0);
    ARG(0) += c->r[5];
    c->r[5] = *H(ARG(0));
    ARG(0) = c->r[16]; c->r[31] = 0x089893ACu; f_0886163C(c);
    frame_s0_out(c);
}

/* (fighter): +7 one up, facing (+11) from +697, +235 = 1, 0x08863114, 0x0886CA2C (fighter, +194) and
 * 0x08861674 (fighter, 2 * +194, one more once its +508 passes the half for +194 at 0x08A95638) (s0
 * kept, 0x20 frame). */
SFA_FUNC(08989AF0, start_3114_ca2c_1674_by_508) {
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
    ARG(0) = c->r[16]; c->r[31] = 0x08989B24u; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x08989B30u; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0x08A95638u;
    c->r[6] = ARG(0) + ARG(0);
    c->r[5] = c->r[6] + c->r[5];
    c->r[5] = (uint32_t)S16(c->r[5]);
    c->r[6] = (uint32_t)S16(c->r[16] + 508);
    ARG(0) <<= 1;
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    ARG(0) &= 0xFFFF;
    if (c->r[5] != 0) ARG(0) = (ARG(0) + 1) & 0xFFFF;
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x08989B70u; f_08861674(c);
    frame_s0_out(c);
}

/* (obj): +9 = 1, +82 = 0x40, +100 = 0x30000, +108 = -0x2000, +96 = 0x80000 its way (+11) with +104
 * cleared, x (+18) 0x160 back from the way it faces, y (+22) up by 0x38 and 0x0882196C (obj, the script
 * word at 0x08A94BDC) (0x20 frame). */
SFA_FUNC(0898DD98, start_back_160_196c_4bdc) {
    c->r[29] -= 0x20;
    c->r[5] = 1;
    c->r[6] = 0x40;
    *B(ARG(0) + 9) = 1;
    *H(ARG(0) + 82) = 0x40;
    c->r[5] = 0x30000;
    *W(ARG(0) + 100) = 0x30000;
    c->r[6] = 0xFFFFE000u;
    c->r[7] = *B(ARG(0) + 11);
    *W(ARG(0) + 108) = 0xFFFFE000u;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    if (c->r[7] != 0) {
        c->r[6] = 0x80000;
        c->r[5] -= 0x160;
    } else {
        c->r[6] = 0xFFF80000u;
        c->r[5] += 0x160;
    }
    *W(ARG(0) + 96) = c->r[6];
    *W(ARG(0) + 104) = 0;
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 22) + 0x38;
    c->r[6] = 0x08A90000u;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    c->r[5] = c->r[6] + 0x4BB0;
    c->r[5] = *W(c->r[5] + 44); c->r[31] = 0x0898DE14u; f_0882196C(c);
    frame_out(c);
}

/* (obj, owner): while the owner is at steps 1, 0, 7 (+4..+6), its count at +82 one down and 0x088219B0
 * and 0x088215C4; once the count runs below zero or the owner moves on, +4 one up (s0 kept, 0x20 frame).
 * Two copies. */
static void count_82_while_owner_107_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[6] = *B(c->r[5] + 4);
    c->r[7] = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    int on = c->r[6] == c->r[7];
    if (on) {
        ARG(0) = *B(c->r[5] + 5);
        on = ARG(0) == 0;
        if (on) {
            ARG(0) = *B(c->r[5] + 6);
            c->r[5] = 7;
            on = ARG(0) == c->r[5];
        }
    }
    if (on) {
        ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        if ((int32_t)ARG(0) >= 0) {
            ARG(0) = c->r[16]; c->r[31] = b[0]; f_088219B0(c);
            ARG(0) = c->r[16]; c->r[31] = b[1]; f_088215C4(c);
            frame_s0_out(c);
            return;
        }
    }
    ARG(0) = *B(c->r[16] + 4) + 1u;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    frame_s0_out(c);
}
SFA_FUNC(08993740, count_82_while_owner_107_a) {
    static const uint32_t b[2] = { 0x089937B8u, 0x089937C0u };
    count_82_while_owner_107_at(c, b);
}
SFA_FUNC(08999A5C, count_82_while_owner_107_b) {
    static const uint32_t b[2] = { 0x08999AD4u, 0x08999ADCu };
    count_82_while_owner_107_at(c, b);
}

void f_08863A50(Cpu *c); void f_0886B68C(Cpu *c); void f_0886E3CC(Cpu *c); void f_0886C6EC(Cpu *c);
void f_0886D2EC(Cpu *c); void f_08837098(Cpu *c);

/* (fighter): step 3, +235 = 1, 0x08863A50, 0x0886CA2C (fighter, +194) and 0x08861674 (fighter, 0x18
 * (0x12 when its +78 is clear), 3 more when its +193 is set, plus +194; 0x1D becomes 0x21 unless its
 * +386 is set) (s0 kept, 0x20 frame). */
SFA_FUNC(0899E9FC, step_3_3a50_ca2c_1674_by_78) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 3;
    c->r[5] = 1;
    *B(c->r[16] + 7) = 3;
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0899EA24u; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x0899EA30u; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = c->r[5] == 0 ? 0x12 : 0x18;
    c->r[6] = (uint32_t)S8(c->r[16] + 193);
    c->r[5] = ARG(0);
    if (c->r[6] != 0) c->r[5] = (ARG(0) + 3) & 0xFFFF;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = (uint32_t)S8(c->r[16] + 386);
    c->r[5] += ARG(0);
    c->r[5] &= 0xFFFF;
    if (c->r[6] == 0) {
        ARG(0) = 0x1D;
        if (c->r[5] == ARG(0)) c->r[5] = 0x21;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0899EA80u; f_08861674(c);
    frame_s0_out(c);
}

/* (fighter): 0x08862004; when it says so, +7 one up, it lands (y +22 its floor +132, +20 and +73
 * cleared), the byte at 0x092E124B = 0x1E, 0x0886B68C (fighter, 0x3B), 0x088616EC (fighter, 0x21) and
 * 0x0886E3CC (9, 8) for its owner (+92) and itself; then 0x08861848 and 0x0886DDCC (s0 kept, 0x20
 * frame). */
SFA_FUNC(089A8310, f2004_land_b68c_16ec_21_e3cc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089A8324u; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        c->r[5] = 0x092E1228u;
        ARG(0) = 0x1E;
        *B(c->r[5] + 35) = 0x1E;
        ARG(0) = c->r[16]; c->r[5] = 0x3B; c->r[31] = 0x089A8364u; f_0886B68C(c);
        ARG(0) = c->r[16]; c->r[5] = 0x21; c->r[31] = 0x089A8370u; f_088616EC(c);
        ARG(0) = *W(c->r[16] + 92); c->r[5] = 9; c->r[6] = 8; c->r[31] = 0x089A8380u; f_0886E3CC(c);
        ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 8; c->r[31] = 0x089A8390u; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089A8398u; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089A83A0u; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (fighter): x (+16) by +96 and +96 by +104; once it passes its target x (+100, by the sign of +96), step
 * 6 (+6), x the target, +82 = 0x3E and its x, y (+18, +22) kept at +0x334; else 0x08861848 (0x20 frame).
 * The same as 0x088F6820. */
SFA_FUNC(089A9C30, slide_to_100_mark_334_b) {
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
    if (before) { c->r[31] = 0x089A9CB0u; f_08861848(c); frame_out(c); return; }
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

/* (fighter): v0 = 1 when its +386 is clear, its +366 has reached 48 and 0x0886C6EC says so; then steps
 * 1, 0, 8, 0, +236 = 7, facing (+11) and +78 from +697, +235 = 1 and 0x0886D2EC; else v0 = 0 (s0, s1
 * kept, 0x20 frame). */
SFA_FUNC(089AADF8, try_start_8_c6ec_by_366) {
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
            ARG(0) = c->r[16]; c->r[31] = 0x089AAE30u; f_0886C6EC(c);
            int no = c->r[2] == 0;
            ARG(0) = 1;
            if (!no) {
                *B(c->r[16] + 4) = 1;
                ARG(0) = 8;
                *B(c->r[16] + 5) = 0;
                *B(c->r[16] + 6) = 8;
                *B(c->r[16] + 7) = 0;
                ARG(0) = 7;
                c->r[5] = (uint32_t)S8(c->r[16] + 697);
                *B(c->r[16] + 236) = 7;
                *B(c->r[16] + 11) = (uint8_t)c->r[5];
                ARG(0) = 1;
                *B(c->r[16] + 78) = (uint8_t)c->r[5];
                *B(c->r[16] + 235) = 1;
                c->r[17] = 1;
                ARG(0) = c->r[16]; c->r[31] = 0x089AAE74u; f_0886D2EC(c);
            }
        }
    }
    c->r[2] = c->r[17];
    tail_s0_s1(c);
}

/* (fighter): step 1, +196 cleared, +262 = 1, 0x0886CA2C (fighter, 9), 0x08837098, +96 and +100 from the
 * pair of words for its +194 at 0x08AA2ABC, +104 = -0x8000, +108 = -0x6000 and 0x088616EC (fighter, 7 +
 * +194) (s0 kept, 0x20 frame). */
SFA_FUNC(089AB524, start_ca2c_9_leap_by_194_16ec_7) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 7) = 1;
    *B(c->r[16] + 196) = 0;
    *B(c->r[16] + 262) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 9; c->r[31] = 0x089AB554u; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089AB55Cu; f_08837098(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = ARG(0) << 3;
    c->r[5] = c->r[6] + 0x08AA2ABCu;
    c->r[6] = *W(c->r[5]);
    *W(c->r[16] + 96) = c->r[6];
    c->r[5] = *W(c->r[5] + 4);
    c->r[7] = 0xFFFF8000u;
    *W(c->r[16] + 100) = c->r[5];
    c->r[6] = 0xFFFFA000u;
    *W(c->r[16] + 104) = 0xFFFF8000u;
    c->r[5] = ARG(0) + 7;
    *W(c->r[16] + 108) = 0xFFFFA000u;
    c->r[5] &= 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x089AB5A4u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): +262, +73 and +7 = 1, 0x0886CA2C (fighter, 6), 0x08837098, +20 cleared, +96 the word for
 * its +194 at 0x08AA2AF0 its way (+11), +100 = 0x40000, +108 = -0x6000 and 0x088616EC (fighter, 10 +
 * +194) (s0 kept, 0x20 frame). */
SFA_FUNC(089ABA20, start_ca2c_6_leap_by_194_16ec_a) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 73) = 1;
    *B(c->r[16] + 7) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 6; c->r[31] = 0x089ABA4Cu; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089ABA54u; f_08837098(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = 0x08AA2AF0u;
    ARG(0) = c->r[5] << 2;
    *H(c->r[16] + 20) = 0;
    ARG(0) += c->r[6];
    ARG(0) = *W(ARG(0));
    c->r[6] = *B(c->r[16] + 11);
    if (c->r[6] == 0) ARG(0) = 0 - ARG(0);
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = 0x40000;
    c->r[6] = 0xFFFFA000u;
    *W(c->r[16] + 100) = 0x40000;
    c->r[5] += 0xA;
    *W(c->r[16] + 108) = 0xFFFFA000u;
    c->r[5] &= 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x089ABAA0u; f_088616EC(c);
    frame_s0_out(c);
}

void f_0887FD2C(Cpu *c); void f_0887684C(Cpu *c); void f_088768F0(Cpu *c); void f_088D39D0(Cpu *c);
void f_088D2E54(Cpu *c); void f_088D2D74(Cpu *c); void f_088D35D0(Cpu *c); void f_088D36D0(Cpu *c);
void f_088D2DBC(Cpu *c); void f_088D3960(Cpu *c); void f_088D3968(Cpu *c); void f_088D2D54(Cpu *c);

/* (fighter): +82 one down; when its +77 is set, +7 one up, +237 = 1 (-1 unless its +81 is set), +0x339
 * = 0x30, +96 = 0x80000 its way (+11) and 0x0887FD2C (fighter, -0x10, 0x58); then 0x08861848 (s0 kept,
 * 0x20 frame). */
SFA_FUNC(089AD2C4, if_77_dash_80000_fd2c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    c->r[6] = (uint32_t)S8(ARG(0) + 77);
    c->r[5] -= 1;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[6] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] != 0 ? 1u : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = 0x30;
        c->r[5] = c->r[16] + 0x334;
        *B(c->r[5] + 5) = 0x30;
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = c->r[5] != 0 ? 0x80000u : 0xFFF80000u;
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0xFFFFFFF0u;
        c->r[6] = 0x58; c->r[31] = 0x089AD338u; f_0887FD2C(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089AD340u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): at step 0, +262 and +7 = 1, +254 one down unless its +80 is set, +235 = 1, +696 cleared and
 * 0x088616EC (fighter, 2); later 0x0886469C once bit 7 of its +75 is set, else when its +77 is set +77
 * cleared and the byte at 0x092E124B = 0x18, and 0x08861848 (0x20 frame). The same as 0x088FA348. */
SFA_FUNC(089AD6DC, start_16ec_2_or_469c_or_1848_b) {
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
        c->r[5] = 2; c->r[31] = 0x089AD71Cu; f_088616EC(c);
        frame_out(c);
        return;
    }
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    if ((int32_t)c->r[5] < 0) { c->r[31] = 0x089AD73Cu; f_0886469C(c); frame_out(c); return; }
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 0x092E0000u;
    if (c->r[5] != 0) {
        *B(ARG(0) + 77) = 0;
        c->r[5] = 0x18;
        c->r[6] += 0x1228;
        *B(c->r[6] + 35) = 0x18;
    }
    c->r[31] = 0x089AD768u; f_08861848(c);
    frame_out(c);
}

/* (obj): at its first step (+5), step 1 and 0x0887684C (obj, 0x10 for kinds 1 and 4 at +3, else 0xF);
 * later steps 3, 0, 0, 0 once bit 7 of its +75 is set and 0x088768F0; then 0x08821424 (s0 kept, 0x20
 * frame). */
SFA_FUNC(089AF7B4, start_684c_by_3_or_68f0) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 5);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = 1;
        *B(c->r[16] + 5) = 1;
        ARG(0) = *B(c->r[16] + 3);
        c->r[6] = 1;
        c->r[5] = 0xF;
        int ten = ARG(0) == c->r[6];
        if (!ten) {
            c->r[6] = 4;
            c->r[5] &= 0xFFFF;
            ten = ARG(0) == c->r[6];
        }
        if (ten) c->r[5] = 0x10;
        ARG(0) = c->r[16]; c->r[31] = 0x089AF800u; f_0887684C(c);
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        int clear = (int32_t)ARG(0) >= 0;
        ARG(0) = 3;
        if (!clear) {
            *B(c->r[16] + 4) = 3;
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = 0;
            *B(c->r[16] + 7) = 0;
        }
        ARG(0) = c->r[16]; c->r[31] = 0x089AF82Cu; f_088768F0(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089AF834u; f_08821424(c);
    frame_s0_out(c);
}

/* (fighter): unless its owner (+92) has a linked obj (+228): while its count at +82 is above zero, one
 * down and at zero 0x0886163C (fighter, 4); once it is down, when bit 7 of its +75 is set, +7 one up,
 * 0x088D2E04 (fighter, 0x2D), +82 = 0x54 and 0x088616EC (fighter, 0); then 0x088D3EC0 (s0 kept, 0x20
 * frame). */
SFA_FUNC(089B8648, count_82_163c_4_or_2e04_2d) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 92);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[5] + 228);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 82);
        int down = (int32_t)ARG(0) <= 0;
        ARG(0) -= 1;
        if (!down) {
            c->r[5] = ARG(0) << 16;
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
            int run = ARG(0) != 0;
            ARG(0) = c->r[16];
            if (!run) { c->r[5] = 4; c->r[31] = 0x089B8690u; f_0886163C(c); }
        } else {
            ARG(0) = (uint32_t)S8(c->r[16] + 75);
            if ((int32_t)ARG(0) < 0) {
                c->r[5] = *B(c->r[16] + 7);
                ARG(0) = c->r[16];
                c->r[5] += 1;
                *B(c->r[16] + 7) = (uint8_t)c->r[5];
                c->r[5] = 0x2D; c->r[31] = 0x089B86BCu; f_088D2E04(c);
                ARG(0) = 0x54;
                *H(c->r[16] + 82) = 0x54;
                ARG(0) = c->r[16];
                c->r[5] = 0; c->r[31] = 0x089B86D0u; f_088616EC(c);
            }
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089B86D8u; f_088D3EC0(c);
    frame_s0_out(c);
}

/* (fighter): 0x088D3EC0 unless its +77 is set, then 0x08862004; when its +238 is one more than its +11,
 * +7 one up, 0x0886B68C (fighter, 0x47 + +194), 0x088D39D0 (fighter, -0x20, 0x3E), 0x088D2E54 (fighter,
 * 0x34) and 0x088D2D74 (owner +92); then 0x0886DDCC (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089BADAC, f2004_by_238_b68c_39d0_2e54) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089BADD4u; f_088D3EC0(c); }
    ARG(0) = c->r[16]; c->r[31] = 0x089BADDCu; f_08862004(c);
    ARG(0) = *B(c->r[16] + 11) + 1u;
    c->r[5] = (uint32_t)S8(c->r[16] + 238);
    if (c->r[5] == ARG(0)) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] += 0x47;
        ARG(0) = c->r[16]; c->r[31] = 0x089BAE0Cu; f_0886B68C(c);
        ARG(0) = c->r[16]; c->r[5] = 0xFFFFFFE0u; c->r[6] = 0x3E; c->r[31] = 0x089BAE1Cu; f_088D39D0(c);
        ARG(0) = c->r[16]; c->r[5] = 0x34; c->r[31] = 0x089BAE28u; f_088D2E54(c);
        ARG(0) = c->r[17]; c->r[31] = 0x089BAE30u; f_088D2D74(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089BAE38u; f_0886DDCC(c);
    tail_s0_s1(c);
}

/* (fighter): 0x088D3EC0, 0x08862004 and 0x088D35D0; when that answers 1, +7 one up, 0x088D36D0,
 * 0x088D2DBC, 0x088D3960 (fighter, 0, 0), 0x088616EC (fighter, 0x4A), 0x0886B68C (fighter, 0x69),
 * 0x088D3968 (fighter, -0x18, 0), 0x088D2D54 and 0x088D2D74 (owner +92) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089BDB44, f35d0_land_36d0_16ec_4a_b68c_69) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); c->r[31] = 0x089BDB60u; f_088D3EC0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089BDB68u; f_08862004(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089BDB70u; f_088D35D0(c);
    ARG(0) = 1;
    if (c->r[2] == ARG(0)) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5]; c->r[31] = 0x089BDB90u; f_088D36D0(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089BDB98u; f_088D2DBC(c);
        ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0; c->r[31] = 0x089BDBA8u; f_088D3960(c);
        ARG(0) = c->r[16]; c->r[5] = 0x4A; c->r[31] = 0x089BDBB4u; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[5] = 0x69; c->r[31] = 0x089BDBC0u; f_0886B68C(c);
        ARG(0) = c->r[16]; c->r[5] = 0xFFFFFFE8u; c->r[6] = 0; c->r[31] = 0x089BDBD0u; f_088D3968(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089BDBD8u; f_088D2D54(c);
        ARG(0) = c->r[17]; c->r[31] = 0x089BDBE0u; f_088D2D74(c);
    }
    tail_s0_s1(c);
}

void f_088D31AC(Cpu *c); void f_0886BB1C(Cpu *c); void f_0887DD30(Cpu *c); void f_089CEFC8(Cpu *c);
void f_089D8C40(Cpu *c); void f_08821AA8(Cpu *c); void f_08821044(Cpu *c);

/* (fighter): 0x088D3EC0; 0x08864740 when bit 7 of its +75 is set; else +96 the word for its +76 at
 * 0x08AB1544 its way (+11), +76 cleared and 0x088D31AC, then unless its +373 is set, when 0x0886BB1C
 * says so +7 cleared and +567 = -1 (s0 kept, 0x20 frame). */
SFA_FUNC(089C050C, f3ec0_dash_by_76_31ac_bb1c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089C0520u; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = 0x089C0534u; f_08864740(c); frame_s0_out(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    c->r[5] = 0x08AB1544u;
    ARG(0) <<= 2;
    ARG(0) += c->r[5];
    ARG(0) = *W(ARG(0));
    c->r[5] = *B(c->r[16] + 11);
    *W(c->r[16] + 96) = ARG(0);
    *B(c->r[16] + 76) = 0;
    if (c->r[5] == 0) {
        ARG(0) = 0 - *W(c->r[16] + 96);
        *W(c->r[16] + 96) = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089C0574u; f_088D31AC(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089C0588u; f_0886BB1C(c);
        int no = c->r[2] == 0;
        ARG(0) = 0xFFFFFFFFu;
        if (!no) {
            *B(c->r[16] + 7) = 0;
            *B(c->r[16] + 567) = 0xFF;
        }
    }
    frame_s0_out(c);
}

/* (fighter): 0x088D3EC0 until its +77 is set; then +7 one up, its speeds set (+96 0x36000, negated when
 * its +11 is set; +100 0x40000, +104 0, +108 -0x6000), 0x0886B144 (fighter, 0x55) and 0x0887DD30
 * (fighter, 0x56) (s0 kept, 0x20 frame). */
SFA_FUNC(089C9F78, by_77_leap_b144_55_dd30_56) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089C9FF8u; f_088D3EC0(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 0x30000;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 0x36000;
    *W(c->r[16] + 96) = 0x36000;
    ARG(0) = 0x40000;
    *W(c->r[16] + 100) = 0x40000;
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0xFFFFA000u;
    c->r[5] = *B(c->r[16] + 11);
    *W(c->r[16] + 108) = 0xFFFFA000u;
    if (c->r[5] != 0) {
        ARG(0) = 0 - *W(c->r[16] + 96);
        *W(c->r[16] + 96) = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[5] = 0x55; c->r[31] = 0x089C9FDCu; f_0886B144(c);
    ARG(0) = c->r[16]; c->r[5] = 0x56; c->r[31] = 0x089C9FE8u; f_0887DD30(c);
    frame_s0_out(c);
}

/* (obj, rec): at its first step (+5) and once the rec's +2 reaches its +120, step 1, +88 = -+100 and
 * 0x089CEFC8; later 0x089CEFC8 each time; then 0x088219B0 and 0x088215C4 (s0 kept, 0x20 frame). */
SFA_FUNC(089CE5AC, by_120_start_efc8_19b0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089CE62Cu; f_089CEFC8(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089CE634u; f_088219B0(c);
    } else {
        c->r[6] = *B(c->r[16] + 120) & 0xFF;
        c->r[5] = (uint32_t)S16(c->r[5] + 2);
        c->r[6] <<= 16;
        c->r[6] = (uint32_t)((int32_t)c->r[6] >> 16);
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
        ARG(0) += 1;
        if (c->r[5] != 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x089CE61Cu; f_088219B0(c);
        } else {
            c->r[5] = *W(c->r[16] + 100);
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            ARG(0) = 0 - c->r[5];
            c->r[5] = c->r[16] + 0x58;
            *W(c->r[5]) = ARG(0);
            ARG(0) = c->r[16]; c->r[31] = 0x089CE604u; f_089CEFC8(c);
            ARG(0) = c->r[16]; c->r[31] = 0x089CE60Cu; f_088219B0(c);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089CE63Cu; f_088215C4(c);
    frame_s0_out(c);
}

/* (obj): once it is within 48 of its owner (+88, x +18), +5 one up, the owner's +123 = -1, 0x089D8C40
 * (obj, 0) and +82 cleared; before that 0x08821AA8 (s0 kept, 0x20 frame). */
SFA_FUNC(089D2478, near_owner_8c40_0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 88);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    c->r[6] = (uint32_t)S16(c->r[5] + 18);
    ARG(0) -= c->r[6];
    ARG(0) <<= 16;
    ARG(0) = (uint32_t)((int32_t)ARG(0) >> 16);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = 0 - ARG(0);
        ARG(0) <<= 16;
        ARG(0) = (uint32_t)((int32_t)ARG(0) >> 16);
    }
    ARG(0) &= 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < 49;
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089D24F4u; f_08821AA8(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 5);
    c->r[6] = 0xFFFFFFFFu;
    ARG(0) += 1;
    *B(c->r[16] + 5) = (uint8_t)ARG(0);
    *B(c->r[5] + 123) = 0xFF;
    ARG(0) = c->r[16];
    c->r[5] = 0; c->r[31] = 0x089D24E4u; f_089D8C40(c);
    *H(c->r[16] + 82) = 0;
    frame_s0_out(c);
}

/* (obj, rec): once the rec's +2 reaches the obj's +119, +4 = 2; before that 0x088215C4, 0x08821AA8 and,
 * for its first four steps (+5), the handler for it at 0x08AB68F0 called with (obj, rec) (s0, s1 kept,
 * 0x20 frame). */
SFA_FUNC(089D7DF4, by_119_15c4_1aa8_handler_68f0) {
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
    ARG(0) = c->r[17]; c->r[31] = 0x089D7E30u; f_088215C4(c);
    ARG(0) = c->r[17]; c->r[31] = 0x089D7E38u; f_08821AA8(c);
    ARG(0) = *B(c->r[17] + 5);
    c->r[5] = (int32_t)ARG(0) < 4;
    int low = c->r[5] != 0;
    c->r[5] = 0x08AB0000u;
    if (low) {
        ARG(0) <<= 2;
        c->r[5] += 0x68F0;
        ARG(0) += c->r[5];
        c->r[6] = *W(ARG(0));
        ARG(0) = c->r[17];
        c->r[5] = c->r[16]; c->r[31] = 0x089D7E64u; rt_call_indirect(c, c->r[6]);
    }
    tail_s0_s1(c);
}

/* (obj, rec): once the rec's +2 reaches the obj's +119, +4 = 2; before that +5 one up at its first step,
 * at its second 0x08821044 and +4 = 2 once y (+22) is below 97, and 0x088219B0 and 0x088215C4 (s0
 * kept, 0x20 frame). */
SFA_FUNC(089DCFAC, by_119_step_1044_or_4_2) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119) & 0xFF;
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] <<= 16;
    c->r[6] = (uint32_t)((int32_t)c->r[6] >> 16);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = 2;
        *B(c->r[16] + 4) = 2;
        frame_s0_out(c);
        return;
    }
    ARG(0) = *B(c->r[16] + 5);
    c->r[5] = 1;
    if (ARG(0) == 0) {
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    } else if (ARG(0) == c->r[5]) {
        ARG(0) = c->r[16]; c->r[31] = 0x089DD000u; f_08821044(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = (int32_t)ARG(0) < 97;
        int high = ARG(0) == 0;
        ARG(0) = 2;
        if (!high) *B(c->r[16] + 4) = 2;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089DD01Cu; f_088219B0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089DD024u; f_088215C4(c);
    frame_s0_out(c);
}

void f_088214E8(Cpu *c); void f_08823220(Cpu *c); void f_08868214(Cpu *c); void f_08868208(Cpu *c);
void f_088681F8(Cpu *c); void f_08868184(Cpu *c); void f_0886AFB0(Cpu *c); void f_089F3470(Cpu *c);
void f_089EE594(Cpu *c);

/* (entry, info): +9, +12, +13 cleared, +24 = 5, +148 = 3; placed at (0x38, 0x2F) with +84 the half for
 * the byte at 0x08E75940 at 0x08A12B54, or with the byte at 0x08E75986 set at (0x10, 0x2F) with +84 =
 * 0x63 (it is 1) or 0x5C (leaf). */
SFA_FUNC(08841954, place_entry_by_5986) {
    c->r[5] = 5;
    *B(ARG(0) + 9) = 0;
    *H(ARG(0) + 24) = 5;
    *B(ARG(0) + 12) = 0;
    c->r[5] = 3;
    *B(ARG(0) + 13) = 0;
    c->r[6] = 0x08E75910u;
    *W(ARG(0) + 148) = 3;
    c->r[7] = (uint32_t)S8(c->r[6] + 118);
    c->r[5] = 0x2F;
    if (c->r[7] != 0) {
        c->r[7] = 0x10;
        *H(ARG(0) + 18) = 0x10;
        *H(ARG(0) + 22) = 0x2F;
        c->r[5] = (uint32_t)S8(c->r[6] + 118);
        c->r[6] = 1;
        int other = c->r[5] != c->r[6];
        c->r[5] = other ? 0x5C : 0x63;
        *H(ARG(0) + 84) = (uint16_t)c->r[5];
        return;
    }
    c->r[7] = 0x38;
    *H(ARG(0) + 18) = 0x38;
    *H(ARG(0) + 22) = 0x2F;
    c->r[5] = (uint32_t)S8(c->r[6] + 48);
    c->r[6] = 0x08A12B54u;
    c->r[5] += c->r[5];
    c->r[5] += c->r[6];
    c->r[5] = *H(c->r[5]);
    *H(ARG(0) + 84) = (uint16_t)c->r[5];
}

/* The end of a routine with s0 kept in a 0x20 frame (s0 an obj, a0 a kind): for kind 1, x (+18) its
 * +104, or its +120 once the x at 0x092E88B2 has reached +104 + 0x40, then unless the bytes at
 * 0x092E124D or 0x092E125C are set 0x088219B0, and 0x088214E8 (obj, 0x3F); else 0x08823220. Two
 * copies. */
static void tail_kind1_x_by_88b2_14e8_at(Cpu *c, const uint32_t *b) {
    c->r[5] = 1;
    int other = ARG(0) != c->r[5];
    c->r[6] = c->r[16] + 0x60;
    if (other) { ARG(0) = c->r[16]; c->r[31] = b[3]; f_08823220(c); frame_s0_out(c); return; }
    ARG(0) = 0x092E88A0u;
    c->r[5] = (uint32_t)S16(c->r[6] + 8);
    ARG(0) = (uint32_t)S16(ARG(0) + 18);
    c->r[7] = c->r[5] + 0x40;
    c->r[7] = (int32_t)ARG(0) < (int32_t)c->r[7];
    ARG(0) = 0x092E1228u;
    if (c->r[7] == 0) c->r[5] = (uint32_t)S16(c->r[6] + 24);
    *H(c->r[16] + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S8(ARG(0) + 37);
    ARG(0) = (uint32_t)S8(ARG(0) + 52);
    ARG(0) = c->r[5] | ARG(0);
    int set = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!set) { c->r[31] = b[0]; f_088219B0(c); ARG(0) = c->r[16]; }
    c->r[5] = 0x3F; c->r[31] = b[1]; f_088214E8(c);
    frame_s0_out(c);
}
SFA_FUNC(0884D340, tail_kind1_x_by_88b2_14e8_a) {
    static const uint32_t b[4] = { 0x0884D3A8u, 0x0884D3B4u, 0, 0x0884D3C4u };
    tail_kind1_x_by_88b2_14e8_at(c, b);
}
SFA_FUNC(08852140, tail_kind1_x_by_88b2_14e8_b) {
    static const uint32_t b[4] = { 0x088521A8u, 0x088521B4u, 0, 0x088521C4u };
    tail_kind1_x_by_88b2_14e8_at(c, b);
}

/* (fighter, rec, table): the rec's +4 one down; at zero 0x088681F8 (rec); else by the half for the rec's
 * +1 in the table: when its low ten bits are not the fighter's +760 0x08868208 (rec, ...), else with bit
 * 10 0x08868214 (rec, ...) and without it 0x08868184 (fighter, rec) (0x20 frame). */
SFA_FUNC(0886859C, rec_count_4_by_760_table) {
    c->r[29] -= 0x20;
    c->r[7] = c->r[5];
    c->r[8] = *B(c->r[7] + 4);
    c->r[5] = ARG(0);
    ARG(0) = c->r[8] - 1;
    *B(c->r[7] + 4) = (uint8_t)ARG(0);
    c->r[8] = ARG(0) & 0xFF;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[7];
    if (c->r[8] == 0) { c->r[31] = 0x0886861Cu; f_088681F8(c); frame_out(c); return; }
    c->r[7] = *B(ARG(0) + 1);
    c->r[8] = *H(c->r[5] + 760);
    c->r[7] += c->r[7];
    c->r[6] += c->r[7];
    c->r[6] = *H(c->r[6]);
    c->r[7] = c->r[6] & 0x3FF;
    int other = c->r[7] != c->r[8];
    c->r[6] &= 0x400;
    if (other) { c->r[31] = 0x08868608u; f_08868208(c); frame_out(c); return; }
    int clear = c->r[6] == 0;
    c->r[6] = ARG(0);
    if (!clear) { c->r[31] = 0x088685F4u; f_08868214(c); frame_out(c); return; }
    ARG(0) = c->r[5];
    c->r[5] = c->r[6]; c->r[31] = 0x08868634u; f_08868184(c);
    frame_out(c);
}

/* (x, y): v0 = 0 unless x's owner (+92) is in the air (+73), its +573 and +702 are clear and one of the
 * first three bytes of its script (+256) is set; then 0x0886AFB0 (x, owner, y) (0x20 frame). */
SFA_FUNC(0886AD68, owner_script_afb0) {
    c->r[29] -= 0x20;
    c->r[6] = *W(ARG(0) + 92);
    c->r[7] = c->r[5];
    c->r[5] = (uint32_t)S8(c->r[6] + 73);
    c->r[8] = (uint32_t)S8(c->r[6] + 573);
    c->r[5] = c->r[5] < 1u;
    c->r[9] = (uint32_t)S8(c->r[6] + 702);
    c->r[5] = c->r[8] | c->r[5];
    c->r[8] = c->r[5] | c->r[9];
    c->r[5] = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[7];
    if (c->r[8] != 0) { c->r[2] = 0; frame_out(c); return; }
    c->r[7] = *W(c->r[6] + 256);
    c->r[8] = *B(c->r[7]);
    int any = c->r[8] != 0;
    if (!any) {
        c->r[8] = *B(c->r[7] + 1);
        any = c->r[8] != 0;
        if (!any) {
            c->r[7] = *B(c->r[7] + 2);
            any = c->r[7] != 0;
        }
    }
    c->r[7] = ARG(0);
    if (!any) { c->r[2] = 0; frame_out(c); return; }
    ARG(0) = c->r[5];
    c->r[5] = c->r[6];
    c->r[6] = c->r[7]; c->r[31] = 0x0886ADF8u; f_0886AFB0(c);
    frame_out(c);
}

/* (entry, out): 0x089F3470 (out, 0, 0x1C); when the entry is one of the eight 0x18-byte slots at
 * 0x08AD3C38, out's +24 = 1 if 0x089EE594 (the slot's +16) answers 1; v0 = 0 (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(089E20DC, slot_check_ee594) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[16] = c->r[5];
    c->r[17] = ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0;
    *W(c->r[29] + 24) = c->r[31];
    c->r[6] = 0x1C; c->r[31] = 0x089E2104u; f_089F3470(c);
    c->r[6] = 0x08AD3C38u;
    ARG(0) = 0;
    c->r[5] = 0;
    ARG(0) += c->r[6];
    for (;;) {
        int found = ARG(0) == c->r[17];
        c->r[6] = 8;
        if (found) break;
        c->r[5] += 1;
        c->r[6] = (int32_t)c->r[5] < 8;
        int more = c->r[6] != 0;
        ARG(0) += 0x18;
        if (!more) { c->r[6] = 8; break; }
    }
    if (c->r[5] != c->r[6]) {
        ARG(0) = *W(ARG(0) + 16); c->r[31] = 0x089E2144u; f_089EE594(c);
        ARG(0) = 1;
        if (c->r[2] == ARG(0)) *W(c->r[16] + 24) = 1;
    }
    c->r[2] = 0;
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

void f_0880AA74(Cpu *c); void f_0882324C(Cpu *c); void f_0880A6CC(Cpu *c);

/* (obj): it rides its owner (+88): facing (+11) the owner's, x (+16) the owner's + +96 with +112 its way
 * on +18, y (+20) the owner's + +100, +22 by +114, and +96, +100 by +104, +108 (leaf). */
SFA_FUNC(0887FB60, ride_owner_offsets) {
    c->r[9] = *W(ARG(0) + 88);
    c->r[10] = *B(c->r[9] + 11);
    c->r[8] = *W(ARG(0) + 96);
    *B(ARG(0) + 11) = (uint8_t)c->r[10];
    c->r[7] = *W(c->r[9] + 16);
    c->r[5] = (uint32_t)S16(ARG(0) + 112);
    c->r[7] += c->r[8];
    c->r[6] = *W(ARG(0) + 100);
    *W(ARG(0) + 16) = c->r[7];
    c->r[7] = (uint32_t)S16(ARG(0) + 18);
    c->r[5] = c->r[10] != 0 ? c->r[7] - c->r[5] : c->r[7] + c->r[5];
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = *W(c->r[9] + 20) + c->r[6];
    *W(ARG(0) + 20) = c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 22);
    c->r[7] = (uint32_t)S16(ARG(0) + 114);
    c->r[9] = *W(ARG(0) + 104);
    c->r[5] += c->r[7];
    c->r[7] = *W(ARG(0) + 108);
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    c->r[5] = c->r[8] + c->r[9];
    *W(ARG(0) + 96) = c->r[5];
    c->r[5] = c->r[6] + c->r[7];
    *W(ARG(0) + 100) = c->r[5];
}

/* (a, b): who gets +824 (1, the other 0): outside modes 4 and 5 (the byte at 0x092E1277) a; else b when
 * bit a's +337 of the half at 0x08E7591A is set; else a when bit 0 of b's +424 is set, b when bit 0 of
 * a's +424 is, and otherwise a with the byte at 0x08E759D5 = 0x80 (leaf). */
SFA_FUNC(088A1790, pick_824_by_mode_424) {
    c->r[6] = 0x092E0000u;
    c->r[7] = c->r[6] + 0x1228;
    c->r[7] = (uint32_t)S8(c->r[7] + 79);
    c->r[8] = 4;
    int mode = c->r[7] == c->r[8];
    c->r[6] = 1;
    if (!mode) {
        c->r[8] = 5;
        if (c->r[7] != c->r[8]) { *W(ARG(0) + 824) = 1; return; }
    }
    c->r[7] = 0x08E75910u;
    c->r[8] = (uint32_t)S8(ARG(0) + 337);
    c->r[9] = *H(c->r[7] + 10);
    c->r[8] = c->r[6] << (c->r[8] & 31);
    c->r[8] = c->r[9] & c->r[8];
    if (c->r[8] != 0) { *W(c->r[5] + 824) = 1; *W(ARG(0) + 824) = 0; return; }
    c->r[8] = (uint32_t)S16(c->r[5] + 424) & 1;
    if (c->r[8] != 0) { *W(c->r[5] + 824) = 0; *W(ARG(0) + 824) = 1; return; }
    c->r[8] = (uint32_t)S16(ARG(0) + 424) & 1;
    int set = c->r[8] != 0;
    c->r[8] = 0xFFFFFF80u;
    if (set) { *W(c->r[5] + 824) = 1; *W(ARG(0) + 824) = 0; return; }
    *B(c->r[7] + 197) = 0x80;
    *W(c->r[5] + 824) = 0;
    *W(ARG(0) + 824) = 1;
}

/* (rec): its count at +18 one down (at zero +4 one up and 0x0880AA74), its frame at +20 one up (8 wraps to
 * 1), then 0x0880A6CC (0x08A00060, 2, 0x18, 0x70, the frame) (s0 kept, 0x30 frame). */
SFA_FUNC(088CC420, count_18_frame_20_a6cc) {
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
        *H(c->r[16] + 4) = (uint16_t)ARG(0); c->r[31] = 0x088CC45Cu; f_0880AA74(c);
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
    ARG(0) += 0x60; c->r[31] = 0x088CC4A0u; f_0880A6CC(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* The end of a routine with s0 kept in a 0x20 frame (s0 an obj, a0 a kind, a2 a rec): kinds below 3,
 * when the rec's +2 is 1, +1 = 1, 0x0882196C (obj, the script word at 0x08A3C8C0) and placed at (0xB0,
 * 0x71); kind 3, when the rec's +1 is 1, the same with 0x08A3C8BC and (0xA8, 0x71). */
SFA_FUNC(088CF490, tail_place_by_kind_rec) {
    c->r[5] = (int32_t)ARG(0) < 3;
    int low = c->r[5] != 0;
    ARG(0) = (int32_t)ARG(0) < 4;
    if (low) {
        ARG(0) = (uint32_t)S8(c->r[6] + 2);
        c->r[5] = 1;
        int other = ARG(0) != c->r[5];
        ARG(0) = 1;
        if (!other) {
            *B(c->r[16] + 1) = 1;
            ARG(0) = 0x08A3C87Cu;
            c->r[5] = *W(ARG(0) + 68);
            ARG(0) = c->r[16]; c->r[31] = 0x088CF50Cu; f_0882196C(c);
            ARG(0) = 0xB0;
            c->r[5] = 0x71;
            *H(c->r[16] + 18) = 0xB0;
            *H(c->r[16] + 22) = 0x71;
        }
    } else if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(c->r[6] + 1);
        c->r[5] = 1;
        int other = ARG(0) != c->r[5];
        ARG(0) = 1;
        if (!other) {
            *B(c->r[16] + 1) = 1;
            ARG(0) = 0x08A3C87Cu;
            c->r[5] = *W(ARG(0) + 64);
            ARG(0) = c->r[16]; c->r[31] = 0x088CF544u; f_0882196C(c);
            ARG(0) = 0xA8;
            c->r[5] = 0x71;
            *H(c->r[16] + 18) = 0xA8;
            *H(c->r[16] + 22) = 0x71;
        }
    }
    frame_s0_out(c);
}

/* (entry): +6 and +10 from the pair of halves for its +94 at 0x08A3CADA, +93 = 1 when the record for +94
 * at 0x09519588 (0x354 apart) is set and its +58 is clear, and +93 cleared again when its info's (+124)
 * +13 is 1 and +12 set (leaf). */
SFA_FUNC(088CFAA4, entry_by_94_93) {
    c->r[5] = (uint32_t)S16(ARG(0) + 94);
    c->r[6] = 0x08A40000u;
    c->r[7] = c->r[5] << 1;
    c->r[7] += c->r[7];
    c->r[6] -= 0x3526;
    c->r[7] += c->r[6];
    c->r[6] = *W(ARG(0) + 124);
    c->r[8] = *H(c->r[7]);
    c->r[9] = 0x354;
    *H(ARG(0) + 6) = (uint16_t)c->r[8];
    { int64_t m = (int64_t)(int32_t)c->r[5] * (int32_t)c->r[9]; c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
    c->r[5] = *H(c->r[7] + 2);
    *B(ARG(0) + 93) = 0;
    *H(ARG(0) + 10) = (uint16_t)c->r[5];
    c->r[5] = 0x09519588u;
    c->r[7] = c->lo;
    c->r[5] = c->r[7] + c->r[5];
    c->r[7] = (uint32_t)S8(c->r[5]);
    if (c->r[7] != 0) {
        c->r[5] = (uint32_t)S8(c->r[5] + 58);
        int set = c->r[5] != 0;
        c->r[5] = 1;
        if (!set) *B(ARG(0) + 93) = 1;
    }
    c->r[5] = (uint32_t)S8(c->r[6] + 13);
    c->r[7] = 1;
    if (c->r[5] != c->r[7]) return;
    c->r[5] = (uint32_t)S8(c->r[6] + 12);
    if (c->r[5] == 0) return;
    *B(ARG(0) + 93) = 0;
}

/* (obj): +1 cleared; in mode 2 (the half at 0x08E75916) with the half at 0x08E75914 set and the record
 * for its +78 at 0x09524AF0 (0x354 apart) set, +1 = 1 and placed 0x58 right of its owner (+88);
 * 0x0882324C (obj) when the half at 0x08E75914 is clear (0x20 frame). */
SFA_FUNC(088D0854, by_mode_place_or_324c) {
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
            c->r[5] = (uint32_t)S16(c->r[8] + 18) + 0x58;
            *H(ARG(0) + 18) = (uint16_t)c->r[5];
            c->r[5] = (uint32_t)S16(c->r[8] + 22);
            *H(ARG(0) + 22) = (uint16_t)c->r[5];
            c->r[5] = *H(c->r[6] + 4);
        }
    }
    if (c->r[5] == 0) { c->r[31] = 0x088D08DCu; f_0882324C(c); }
    frame_out(c);
}

void f_089049E4(Cpu *c);

/* (rec): its count at +18 one down (at zero +4 one up and 0x0880AA74), its frame at +20 one up (8 wraps to
 * 1), then 0x0880A6CC (0x08A001A4, 2, 0x18, 0x70, the frame's low byte) (s0 kept, 0x30 frame). */
SFA_FUNC(088D1CB8, count_18_frame_20_a6cc_1a4) {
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
        *H(c->r[16] + 4) = (uint16_t)ARG(0); c->r[31] = 0x088D1CF4u; f_0880AA74(c);
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 20);
    c->r[5] = 8;
    ARG(0) += 1;
    c->r[6] = ARG(0) << 16;
    *H(c->r[16] + 20) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    int wrap = ARG(0) == c->r[5];
    ARG(0) = 1;
    if (wrap) *H(c->r[16] + 20) = 1;
    c->r[8] = (uint32_t)S16(c->r[16] + 20);
    ARG(0) = 0x08A00000u;
    c->r[5] = 2;
    c->r[8] &= 0xFF;
    c->r[6] = 0x18;
    c->r[7] = 0x70;
    ARG(0) += 0x1A4; c->r[31] = 0x088D1D38u; f_0880A6CC(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (): 0x0880A6CC (0x08A0161C, or 0x08A01620 when the byte at 0x08B03F8E is clear, 1, 0xC0, the first
 * byte of the 11-byte record for 0x095239AF at 0x08A3EA34, 0xB) (0x30 frame). */
SFA_FUNC(088ECF24, draw_label_by_3f8e) {
    c->r[29] -= 0x30;
    ARG(0) = 0x09523980u;
    ARG(0) = (uint32_t)S8(ARG(0) + 47);
    c->r[5] = ARG(0) << 3;
    c->r[5] = ARG(0) + c->r[5];
    c->r[5] = ARG(0) + c->r[5];
    ARG(0) += c->r[5];
    c->r[5] = 0x08A3EA34u;
    ARG(0) += c->r[5];
    c->r[5] = 0x08B03F8Au;
    c->r[5] = *B(c->r[5] + 4);
    *W(c->r[29] + 32) = c->r[31];
    ARG(0) = *B(ARG(0));
    c->r[7] = ARG(0);
    int clear = c->r[5] == 0;
    c->r[5] = 1;
    c->r[6] = 0xC0;
    c->r[8] = 0xB;
    ARG(0) = clear ? 0x08A01620u : 0x08A0161Cu;
    c->r[31] = clear ? 0x088ECFACu : 0x088ECF84u; f_0880A6CC(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (fighter): at step 0, +262 and +7 = 1, +254 one down unless its +80 is set, +696 and +235 cleared and
 * 0x088616EC (fighter, 0x25, 0x26 with bit 1 of +290); later 0x0886469C when bit 7 of its +75 is set,
 * else +77 cleared and 0x08861848 (0x20 frame). */
SFA_FUNC(088F4808, start_16ec_25_by_290_or_469c_b) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    int later = c->r[5] != 0;
    c->r[5] = 1;
    if (later) {
        c->r[5] = (uint32_t)S8(ARG(0) + 75);
        if ((int32_t)c->r[5] < 0) { c->r[31] = 0x088F487Cu; f_0886469C(c); frame_out(c); return; }
        c->r[5] = (uint32_t)S8(ARG(0) + 77);
        if (c->r[5] != 0) *B(ARG(0) + 77) = 0;
        c->r[31] = 0x088F4898u; f_08861848(c);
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
    c->r[6] = *H(ARG(0) + 290);
    *B(ARG(0) + 235) = 0;
    c->r[5] = 0x25;
    c->r[6] &= 2;
    if (c->r[6] != 0) c->r[5] = 0x26;
    c->r[5] &= 0xFFFF; c->r[31] = 0x088F485Cu; f_088616EC(c);
    frame_out(c);
}

/* (fighter): 0x08861848; then unless its +77 is set, y (+20) by +100, x (+16) by +96 and +100 by +108,
 * and once it is down to its floor (+132) +73 cleared, +7 one up, y (+22) the floor and 0x088616EC
 * (fighter, 0x30); then 0x0886DDCC (s0 kept, 0x20 frame). */
SFA_FUNC(088FACEC, f1848_arc_land_16ec_30) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x088FAD00u; f_08861848(c);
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
            c->r[5] = 0x30; c->r[31] = 0x088FAD6Cu; f_088616EC(c);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x088FAD74u; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (fighter): step 0xB and 0x088616EC (fighter, 0x1A) when bit 7 of its +75 is set, (with +76 and +77
 * clear) its +194 is below 2, or (+290 one down) bit 7 of +290 is clear; with +76 or +77 set 0x08861848;
 * else +7 one up and 0x088616EC (fighter, 0x17) (0x20 frame). */
SFA_FUNC(088FED20, by_75_76_77_194_290_16ec_b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int go_b = (int32_t)c->r[5] < 0;
    c->r[5] = 0xB;
    if (!go_b) {
        c->r[5] = (uint32_t)S8(ARG(0) + 76);
        c->r[6] = (uint32_t)S8(ARG(0) + 77);
        c->r[5] |= c->r[6];
        if (c->r[5] != 0) { c->r[31] = 0x088FED98u; f_08861848(c); frame_out(c); return; }
        c->r[5] = (uint32_t)S8(ARG(0) + 194);
        c->r[5] = (int32_t)c->r[5] < 2;
        go_b = c->r[5] != 0;
        c->r[5] = 0xB;
        if (!go_b) {
            c->r[5] = *H(ARG(0) + 290) - 1u;
            *H(ARG(0) + 290) = (uint16_t)c->r[5];
            c->r[5] = *H(ARG(0) + 290) & 0x80;
            if (c->r[5] != 0) {
                c->r[6] = *B(ARG(0) + 7);
                c->r[5] = 0x17;
                c->r[6] += 1;
                *B(ARG(0) + 7) = (uint8_t)c->r[6]; c->r[31] = 0x088FEDB4u; f_088616EC(c);
                frame_out(c);
                return;
            }
            c->r[5] = 0xB;
        }
    }
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x1A; c->r[31] = 0x088FED84u; f_088616EC(c);
    frame_out(c);
}

/* (fighter): 0x089049E4; when it answers below zero and the fighter is down to its floor (+132), step 4,
 * 0x0887C614, it stands on the floor, +73 cleared and 0x088616EC (fighter, 5); otherwise, when its +77
 * is set, step 3 and 0x0886B144 (fighter, 0x92), and 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(08904870, f49e4_land_16ec_5_or_b144_92) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08904884u; f_089049E4(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        int above = ARG(0) != 0;
        ARG(0) = 4;
        if (!above) {
            *B(c->r[16] + 7) = 4;
            ARG(0) = c->r[16]; c->r[31] = 0x089048ACu; f_0887C614(c);
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            c->r[5] = 0;
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            *B(c->r[16] + 73) = 0;
            ARG(0) = 0;
            *H(c->r[16] + 20) = 0;
            ARG(0) = c->r[16];
            c->r[5] = 5; c->r[31] = 0x089048D0u; f_088616EC(c);
            frame_s0_out(c);
            return;
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    int none = ARG(0) == 0;
    ARG(0) = 3;
    if (!none) {
        *B(c->r[16] + 7) = 3;
        ARG(0) = c->r[16];
        c->r[5] = 0x92; c->r[31] = 0x089048F4u; f_0886B144(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089048FCu; f_08861848(c);
    frame_s0_out(c);
}

void f_0890DA50(Cpu *c); void f_08912FBC(Cpu *c); void f_0887C408(Cpu *c);

/* (fighter): its count at +0x336 one down; once it runs below zero +7 one up, its speeds set (+96
 * 0x18000, +100 0x8A000, +104 0, +108 -0x6000), 0x0886B68C (fighter, 0x45) and 0x088616EC (fighter,
 * 0xA); until then 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0890AF68, count_336_leap_b68c_45_16ec_a) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x334;
    c->r[6] = (uint32_t)S8(c->r[5] + 2);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] - 1;
    c->r[6] = ARG(0) << 24;
    *B(c->r[5] + 2) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x0890AFA0u; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 0x20000;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[16] + 96) = 0x18000;
    *W(c->r[16] + 100) = 0x8A000;
    ARG(0) = 0xFFFFA000u;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 108) = 0xFFFFA000u;
    ARG(0) = c->r[16]; c->r[5] = 0x45; c->r[31] = 0x0890AFE0u; f_0886B68C(c);
    ARG(0) = c->r[16]; c->r[5] = 0xA; c->r[31] = 0x0890AFECu; f_088616EC(c);
    frame_s0_out(c);
}

/* (obj): at its first step (+5), when 0x0890DA50 says so, +5 one up, it stands on its floor (+132), +82
 * = 8, +74 = 1 and 0x088219B0; at its second its count at +82 one down and +4 = 2 once it runs below
 * zero; then 0x08821424 (s0 kept, 0x20 frame). */
SFA_FUNC(0890D94C, da50_land_or_count_82) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    int later = ARG(0) != 0;
    c->r[5] = 1;
    if (!later) {
        ARG(0) = c->r[16]; c->r[31] = 0x0890D970u; f_0890DA50(c);
        if (c->r[2] != 0) {
            ARG(0) = *B(c->r[16] + 5);
            c->r[5] = (uint32_t)S16(c->r[16] + 132);
            ARG(0) += 1;
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            ARG(0) = 8;
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
            c->r[5] = 1;
            *H(c->r[16] + 82) = 8;
            *B(c->r[16] + 74) = 1;
            ARG(0) = c->r[16]; c->r[31] = 0x0890D9A4u; f_088219B0(c);
        }
    } else if (ARG(0) == c->r[5]) {
        ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        int left = (int32_t)ARG(0) >= 0;
        ARG(0) = 2;
        if (!left) *B(c->r[16] + 4) = 2;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0890D9DCu; f_08821424(c);
    frame_s0_out(c);
}

/* (fighter): 0x08912FBC; once x (+18) is within 0x60..0x120 of its mark (+108), +7 one up, +1 = 1, x
 * the mark + 0x60 (0x120 when its +337 is set), 0x0887C408 (fighter, +337, 0x20E) and 0x0886163C
 * (fighter, 0x3A); else 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0890E480, f2fbc_by_mark_c408_163c_3a) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0890E494u; f_08912FBC(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    ARG(0) = *W(c->r[16] + 108);
    c->r[5] -= ARG(0);
    c->r[5] &= 0xFFFF;
    c->r[5] -= 0x60;
    c->r[5] &= 0xFFFF;
    c->r[5] = (int32_t)c->r[5] < 193;
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0890E4C0u; f_08861848(c); frame_s0_out(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    c->r[6] = 1;
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *B(c->r[16] + 1) = 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    c->r[6] = c->r[5] != 0 ? 0x120 : 0x60;
    ARG(0) += c->r[6];
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[6] = 0x20E; c->r[31] = 0x0890E4FCu; f_0887C408(c);
    ARG(0) = c->r[16]; c->r[5] = 0x3A; c->r[31] = 0x0890E508u; f_0886163C(c);
    frame_s0_out(c);
}

/* (fighter): +6 one up, +82 = 0x3C, then 0x0886163C (fighter, the half for its +692 at 0x08A5FEA8; for
 * 0x08821368 & 0xF's byte at 0x08A5FE98 when +692 is clear) (s0 kept, 0x20 frame). */
SFA_FUNC(089144A0, f163c_by_692_or_fe98) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 6);
    c->r[5] = (uint32_t)S8(c->r[16] + 692);
    ARG(0) += 1;
    c->r[5] <<= 24;
    *B(c->r[16] + 6) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 24);
    c->r[5] = ARG(0) << 16;
    c->r[6] = 0x3C;
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    *H(c->r[16] + 82) = 0x3C;
    if (c->r[5] == 0) {
        c->r[31] = 0x089144E4u; f_08821368(c);
        c->r[5] = 0x08A5FE98u;
        ARG(0) = (c->r[2] & 0xF) + c->r[5];
        ARG(0) = *B(ARG(0)) & 0xFF;
        ARG(0) <<= 16;
        ARG(0) = (uint32_t)((int32_t)ARG(0) >> 16);
    }
    c->r[5] = 0x08A5FEA8u;
    ARG(0) += ARG(0);
    ARG(0) += c->r[5];
    c->r[5] = *H(ARG(0));
    ARG(0) = c->r[16]; c->r[31] = 0x08914520u; f_0886163C(c);
    frame_s0_out(c);
}

/* (fighter): when its +77 is set, +77 cleared, +7 one up, the byte at 0x092E124B = 0x18, 0x0886B68C
 * (fighter, 0x5C + +194), 0x0886E3CC (9, 8) for it and its owner (+92) and +82 = 0x18; then 0x08861848
 * (s0..s2 kept, 0x20 frame). */
SFA_FUNC(08915CE4, if_77_b68c_5c_e3cc_both_82) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x092E1228u;
        c->r[18] = 0x18;
        *B(ARG(0) + 35) = 0x18;
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] += 0x5C; c->r[31] = 0x08915D38u; f_0886B68C(c);
        ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 8; c->r[31] = 0x08915D48u; f_0886E3CC(c);
        ARG(0) = c->r[17]; c->r[5] = 9; c->r[6] = 8; c->r[31] = 0x08915D58u; f_0886E3CC(c);
        *H(c->r[16] + 82) = (uint16_t)c->r[18];
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08915D64u; f_08861848(c);
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): unless its +77 is set, when 0x08862004 says so, +7 one up, it lands (y +20 its floor +132,
 * +73 and +77 cleared), 0x0886E3CC (9, 8) for it and its owner (+92) and 0x088616EC (fighter, 0x48);
 * otherwise 0x08861848 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08917678, f2004_land_e3cc_both_16ec_48) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    int land = 0;
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089176A0u; f_08862004(c);
        land = c->r[2] != 0;
    }
    if (!land) { ARG(0) = c->r[16]; c->r[31] = 0x089176B0u; f_08861848(c); tail_s0_s1(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] << 16;
    *W(c->r[16] + 20) = ARG(0);
    *B(c->r[16] + 73) = 0;
    *B(c->r[16] + 77) = 0;
    ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 8; c->r[31] = 0x089176E4u; f_0886E3CC(c);
    ARG(0) = c->r[17]; c->r[5] = 9; c->r[6] = 8; c->r[31] = 0x089176F4u; f_0886E3CC(c);
    ARG(0) = c->r[16]; c->r[5] = 0x48; c->r[31] = 0x08917700u; f_088616EC(c);
    tail_s0_s1(c);
}

void f_0886E294(Cpu *c); void f_0891B9E0(Cpu *c); void f_08822EAC(Cpu *c);

/* (fighter): 0x08861848; with its +77 clear, +573 cleared, +7 one up, 0x0886E294, +573 = 8 when its
 * +237 is below zero and +237 cleared; with +77 set and not 2, +77 = 2, +237 = 1 (-1 unless its +81 is
 * set) and 0x0887FD2C (fighter, -0x19, 0x31) (s0 kept, 0x20 frame). */
SFA_FUNC(0891A588, f1848_by_77_e294_or_fd2c_19) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0891A59Cu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = ARG(0);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 573) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x0891A5C0u; f_0886E294(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 237);
        int neg = (int32_t)ARG(0) < 0;
        ARG(0) = 8;
        if (neg) *B(c->r[16] + 573) = 8;
        *B(c->r[16] + 237) = 0;
        frame_s0_out(c);
        return;
    }
    ARG(0) = 2;
    if (c->r[5] == ARG(0)) { frame_s0_out(c); return; }
    *B(c->r[16] + 77) = 2;
    c->r[5] = 0xFFFFFFFFu;
    ARG(0) = (uint32_t)S8(c->r[16] + 81);
    *B(c->r[16] + 237) = 0xFF;
    if (ARG(0) != 0) {
        ARG(0) = 1;
        *B(c->r[16] + 237) = 1;
    }
    ARG(0) = c->r[16];
    c->r[5] = 0xFFFFFFE7u;
    c->r[6] = 0x31; c->r[31] = 0x0891A610u; f_0887FD2C(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848; with its +77 clear, +573 cleared, +7 one up, +237 and +77 cleared, 0x0886E294
 * and +573 = v573 unless its +81 is set; with +77 set and not 2, +77 = 2, +237 = 1 (-1 unless its +81 is
 * set) and 0x0887FD2C (fighter, dx, k) (s0 kept, 0x20 frame). Two copies. */
static void f1848_by_77_e294_or_fd2c_at(Cpu *c, uint32_t v573, uint32_t dx, uint32_t k,
                                        const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b[0]; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = ARG(0);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 573) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 237) = 0;
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886E294(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 81);
        int set = ARG(0) != 0;
        ARG(0) = v573;
        if (!set) *B(c->r[16] + 573) = (uint8_t)v573;
        frame_s0_out(c);
        return;
    }
    ARG(0) = 2;
    if (c->r[5] == ARG(0)) { frame_s0_out(c); return; }
    *B(c->r[16] + 77) = 2;
    c->r[5] = 0xFFFFFFFFu;
    ARG(0) = (uint32_t)S8(c->r[16] + 81);
    *B(c->r[16] + 237) = 0xFF;
    if (ARG(0) != 0) {
        ARG(0) = 1;
        *B(c->r[16] + 237) = 1;
    }
    ARG(0) = c->r[16];
    c->r[5] = dx;
    c->r[6] = k; c->r[31] = b[2]; f_0887FD2C(c);
    frame_s0_out(c);
}
SFA_FUNC(0891A8BC, f1848_by_77_e294_c_or_fd2c_2c) {
    static const uint32_t b[3] = { 0x0891A8D0u, 0x0891A8FCu, 0x0891A948u };
    f1848_by_77_e294_or_fd2c_at(c, 0xC, 0xFFFFFFD4u, 0x40, b);
}
SFA_FUNC(0891B0B4, f1848_by_77_e294_8_or_fd2c_c) {
    static const uint32_t b[3] = { 0x0891B0C8u, 0x0891B0F4u, 0x0891B140u };
    f1848_by_77_e294_or_fd2c_at(c, 8, 0xFFFFFFF4u, 0x3F, b);
}

/* (fighter): a pending +0x33C cleared with the byte at 0x092E124B = 0x18 once its owner (+92) is on the
 * ground (+73 clear); 0x0891B9E0; then once it is falling (+100 below zero) +7 one up, turned round (+11)
 * and 0x088616EC (fighter, 0xB) (s0 kept, 0x20 frame). */
SFA_FUNC(0891ACDC, by_33c_b9e0_fall_turn_16ec_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[16] + 0x334;
    c->r[5] = *B(ARG(0) + 8);
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] != 0) {
        c->r[5] = *W(c->r[16] + 92);
        c->r[5] = (uint32_t)S8(c->r[5] + 73);
        if (c->r[5] == 0) {
            *B(ARG(0) + 8) = 0;
            c->r[5] = 0x092E1228u;
            ARG(0) = 0x18;
            *B(c->r[5] + 35) = 0x18;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0891AD28u; f_0891B9E0(c);
    ARG(0) = *W(c->r[16] + 100);
    c->r[5] = 0x80000000u;
    ARG(0) &= c->r[5];
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] ^ 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0xB; c->r[31] = 0x0891AD60u; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* (obj): a new object 0x08822EAC (0x29, kind) owned by it (+88) with its +14, +12, +13, +38, +24, +11,
 * x (+18), y (+22), +86 and +164 (s0 kept, 0x20 frame). Two copies. */
static void spawn_29_copy_at(Cpu *c, uint32_t kind, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x29;
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = kind; c->r[31] = back; f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) {
        c->r[5] = *B(c->r[16] + 14);
        *B(ARG(0) + 14) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)S8(c->r[16] + 12);
        *B(ARG(0) + 12) = (uint8_t)c->r[5];
        c->r[5] = *B(c->r[16] + 13);
        *B(ARG(0) + 13) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)S16(c->r[16] + 38);
        *H(ARG(0) + 38) = (uint16_t)c->r[5];
        c->r[5] = *H(c->r[16] + 24);
        *W(ARG(0) + 88) = c->r[16];
        *H(ARG(0) + 24) = (uint16_t)c->r[5];
        c->r[5] = *B(c->r[16] + 11);
        *B(ARG(0) + 11) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        *H(ARG(0) + 18) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        *H(ARG(0) + 22) = (uint16_t)c->r[5];
        c->r[5] = *H(c->r[16] + 86);
        *H(ARG(0) + 86) = (uint16_t)c->r[5];
        c->r[5] = *W(c->r[16] + 164);
        *W(ARG(0) + 164) = c->r[5];
    }
    frame_s0_out(c);
}
SFA_FUNC(0891EC9C, spawn_29_7_copy) { spawn_29_copy_at(c, 7, 0x0891ECB8u); }
SFA_FUNC(0891EF20, spawn_29_9_copy) { spawn_29_copy_at(c, 9, 0x0891EF3Cu); }

void f_08821330(Cpu *c); void f_0887DF88(Cpu *c);

SFA_FUNC(0891EFAC, spawn_29_a_copy) { spawn_29_copy_at(c, 0xA, 0x0891EFC8u); }

/* (fighter): its count at +82 one down; once it runs below zero steps 1, 0, 0, 0, x (+18) 0x60 past the
 * x of 0x08821330's answer (0x120 when its +337 is set), +16 cleared and 0x0886163C (fighter, 0); until
 * then 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(089250A4, count_82_place_by_1330_163c_0) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] -= 1;
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    int out = (int32_t)ARG(0) < 0;
    ARG(0) = 1;
    if (!out) { ARG(0) = c->r[16]; c->r[31] = 0x089250D8u; f_08861848(c); frame_s0_out(c); return; }
    *B(c->r[16] + 4) = 1;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 0;
    *B(c->r[16] + 7) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x089250F8u; f_08821330(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    ARG(0) = (uint32_t)S16(c->r[2] + 18);
    ARG(0) += c->r[5] != 0 ? 0x120 : 0x60;
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    *H(c->r[16] + 16) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0; c->r[31] = 0x08925128u; f_0886163C(c);
    frame_s0_out(c);
}

/* (fighter): while its count at +82 is set, one down, and when it runs out bit +337 set in the byte at
 * 0x092E1233; once it is clear, its step (+7) one down and at zero 0x0887C408 (fighter, +2, the half at
 * 0x08A6AAF8); then 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0892EA00, count_82_mark_or_count_7_c408) {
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
    } else {
        ARG(0) = *B(c->r[16] + 7);
        int none = ARG(0) == 0;
        ARG(0) -= 1;
        if (!none) {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) &= 0xFF;
            int left = ARG(0) != 0;
            ARG(0) = 0x08A70000u;
            if (!left) {
                c->r[5] = *B(c->r[16] + 2);
                ARG(0) -= 0x5538;
                c->r[6] = *H(ARG(0) + 48);
                ARG(0) = c->r[16]; c->r[31] = 0x0892EA84u; f_0887C408(c);
            }
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0892EA8Cu; f_08861848(c);
    frame_s0_out(c);
}

/* (owner, kind, vx, vy): a new object 0x08822EAC (0x3B, 5) with +9 = 1, the owner (+88), +78 the kind,
 * +96 vx, +100 vy, +86 the owner's +337 and +164 the owner's (s0..s3 kept, 0x30 frame). */
SFA_FUNC(0893949C, spawn_3b_with_speed) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    c->r[18] = ARG(0);
    c->r[19] = c->r[5] << 24;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[16] = c->r[7];
    c->r[17] = c->r[6];
    c->r[19] = (uint32_t)((int32_t)c->r[19] >> 24);
    ARG(0) = 0x3B;
    *W(c->r[29] + 32) = c->r[31];
    c->r[5] = 5; c->r[31] = 0x089394D4u; f_08822EAC(c);
    ARG(0) = c->r[2];
    c->r[5] = 1;
    if (ARG(0) != 0) {
        *B(ARG(0) + 9) = 1;
        *W(ARG(0) + 88) = c->r[18];
        *B(ARG(0) + 78) = (uint8_t)c->r[19];
        *W(ARG(0) + 96) = c->r[17];
        *W(ARG(0) + 100) = c->r[16];
        c->r[5] = (uint32_t)S8(c->r[18] + 337);
        *H(ARG(0) + 86) = (uint16_t)c->r[5];
        c->r[5] = *W(c->r[18] + 164);
        *W(ARG(0) + 164) = c->r[5];
    }
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (obj): its count at +82 one down; at zero +0 = 1, steps 1, 0, 0, 0, +96 negated (or with its +347
 * set, +96 its +104 the way its owner (+88) faces), +108 and +100 cleared; then 0x088768F0 (0x20
 * frame). */
SFA_FUNC(08939FEC, count_82_turn_or_104_68f0) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if (c->r[5] == 0) {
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
        *W(ARG(0) + 108) = 0;
        *W(ARG(0) + 100) = 0;
    }
    c->r[31] = 0x0893A06Cu; f_088768F0(c);
    frame_out(c);
}

/* (obj): 0x08821044; then once it is above its owner's (+88) floor (+132), +5 one up, it stands on that
 * floor, +12 and +13 cleared, +86 = 5, 0x0887DF88 (obj, 0x16) and 0x0887C408 (obj, the owner's +337,
 * 0x220); else 0x088219B0 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0893B3C8, f1044_on_owner_floor_df88_c408) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0893B3E0u; f_08821044(c);
    c->r[17] = *W(c->r[16] + 88);
    ARG(0) = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (uint32_t)S16(c->r[17] + 132);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0893B44Cu; f_088219B0(c); tail_s0_s1(c); return; }
    ARG(0) = *B(c->r[16] + 5) + 1u;
    *B(c->r[16] + 5) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[17] + 132);
    *H(c->r[16] + 20) = 0;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *B(c->r[16] + 12) = 0;
    ARG(0) = 5;
    *B(c->r[16] + 13) = 0;
    *H(c->r[16] + 86) = 5;
    ARG(0) = c->r[16];
    c->r[5] = 0x16; c->r[31] = 0x0893B42Cu; f_0887DF88(c);
    c->r[5] = (uint32_t)S8(c->r[17] + 337);
    ARG(0) = c->r[16];
    c->r[6] = 0x220; c->r[31] = 0x0893B43Cu; f_0887C408(c);
    tail_s0_s1(c);
}

void f_0886A66C(Cpu *c); void f_08876998(Cpu *c);

/* (fighter): x (+16) by +96 its way (+11) toward the target x (+100) and +96 down by +104; once it passes
 * the target, +7 one up, x the target, +82 = 0x28 and +96 cleared (leaf). */
SFA_FUNC(08948AD8, slide_to_100_stop_82_28) {
    c->r[8] = *B(ARG(0) + 11);
    c->r[5] = *W(ARG(0) + 16);
    c->r[7] = *W(ARG(0) + 96);
    c->r[6] = *W(ARG(0) + 100);
    if (c->r[8] != 0) {
        c->r[5] += c->r[7];
        c->r[8] = c->r[6] - c->r[5];
        c->r[8] = (uint32_t)((int32_t)c->r[8] >> 16);
        *W(ARG(0) + 16) = c->r[5];
        c->r[5] = (uint32_t)(int32_t)(int16_t)c->r[8];
    } else {
        c->r[5] -= c->r[7];
        c->r[8] = c->r[6] - c->r[5];
        c->r[8] = (uint32_t)((int32_t)c->r[8] >> 16);
        c->r[8] = (uint32_t)(int32_t)(int16_t)c->r[8];
        *W(ARG(0) + 16) = c->r[5];
        c->r[5] = c->r[8] ^ 0xFFFF;
        c->r[5] = (uint32_t)(int32_t)(int16_t)c->r[5];
    }
    c->r[8] = *W(ARG(0) + 104);
    c->r[7] -= c->r[8];
    *W(ARG(0) + 96) = c->r[7];
    if ((int32_t)c->r[5] >= 0) return;
    c->r[5] = *B(ARG(0) + 7);
    c->r[7] = 0x28;
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *W(ARG(0) + 16) = c->r[6];
    *H(ARG(0) + 82) = 0x28;
    *W(ARG(0) + 96) = 0;
}

/* (fighter): its count at +0x336 one down; once it runs below zero +7 one up, its speeds set (+96
 * 0x18000, +100 0x8A000, +104 0, +108 -0x6000), 0x0886B68C (fighter, 0x45) and 0x088616EC (fighter,
 * 0xA); until then 0x08861848 (s0 kept, 0x20 frame). The same as 0x0890AF68. */
SFA_FUNC(08954BA4, count_336_leap_b68c_45_16ec_a_b) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x334;
    c->r[6] = (uint32_t)S8(c->r[5] + 2);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] - 1;
    c->r[6] = ARG(0) << 24;
    *B(c->r[5] + 2) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x08954BDCu; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 0x20000;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[16] + 96) = 0x18000;
    *W(c->r[16] + 100) = 0x8A000;
    ARG(0) = 0xFFFFA000u;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 108) = 0xFFFFA000u;
    ARG(0) = c->r[16]; c->r[5] = 0x45; c->r[31] = 0x08954C1Cu; f_0886B68C(c);
    ARG(0) = c->r[16]; c->r[5] = 0xA; c->r[31] = 0x08954C28u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): when 0x0886A66C (fighter, 0x4B) says so, +7 one up, +96 = 0xA0000, +104 = -0xE000, +0x339
 * the byte for its +194 at 0x08A83214 and 0x088616EC (fighter, 0x13); else step 6 and 0x088616EC
 * (fighter, 0x17 + +194) (s0 kept, 0x20 frame). */
SFA_FUNC(08955810, a66c_dash_by_194_or_16ec_17) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0x4B; c->r[31] = 0x08955828u; f_0886A66C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    if (c->r[2] == 0) {
        c->r[5] = 6;
        ARG(0) += 0x17;
        *B(c->r[16] + 7) = 6;
        c->r[5] = ARG(0) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x08955848u; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = *B(c->r[16] + 7);
    c->r[6] = 0xA0000;
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *W(c->r[16] + 96) = 0xA0000;
    c->r[5] = 0xFFFF2000u;
    *W(c->r[16] + 104) = 0xFFFF2000u;
    c->r[5] = 0x08A83214u;
    ARG(0) += c->r[5];
    ARG(0) = (uint32_t)S8(ARG(0));
    c->r[5] = c->r[16] + 0x334;
    *B(c->r[5] + 5) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0x13; c->r[31] = 0x08955894u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): v0 = 1 when its +386 is clear, its +366 has reached 144 and 0x0886C6EC says so; then steps
 * 1, 0, 8, 0, +236 = 10, facing (+11) from +697, +235 = 1 and +552, +194 = 2; else v0 = 0 (s0 kept, 0x20
 * frame). */
SFA_FUNC(08958CA0, try_start_8_c6ec_by_366_144) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 366) & 0xFFFF;
        ARG(0) = (int32_t)ARG(0) < 144;
        if (ARG(0) == 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x08958CD4u; f_0886C6EC(c);
            int no = c->r[2] == 0;
            ARG(0) = 1;
            if (!no) {
                *B(c->r[16] + 4) = 1;
                ARG(0) = 8;
                *B(c->r[16] + 5) = 0;
                *B(c->r[16] + 6) = 8;
                *B(c->r[16] + 7) = 0;
                ARG(0) = 0xA;
                c->r[5] = (uint32_t)S8(c->r[16] + 697);
                *B(c->r[16] + 236) = 0xA;
                c->r[2] = 1;
                *B(c->r[16] + 11) = (uint8_t)c->r[5];
                ARG(0) = 2;
                *B(c->r[16] + 235) = 1;
                *B(c->r[16] + 552) = 2;
                *B(c->r[16] + 194) = 2;
                frame_s0_out(c);
                return;
            }
        }
    }
    c->r[2] = 0;
    frame_s0_out(c);
}

/* (obj): +4 one up, +9 cleared, +344 = -1, +24 its owner's (+88), its scripts set (+352 0x08A8344C, +356
 * 0x08A83458, +128 0x08A833EC, +200 0x08A833A8), 0x08876998, +73 and +112 cleared and 0x0887684C (obj,
 * 0) (s0 kept, 0x20 frame). */
SFA_FUNC(0895A7F0, start_scripts_6998_684c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4) + 1u;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *B(c->r[16] + 9) = 0;
    c->r[5] = 0xFFFFFFFFu;
    ARG(0) = *W(c->r[16] + 88);
    *B(c->r[16] + 344) = 0xFF;
    ARG(0) = *H(ARG(0) + 24);
    c->r[5] = 0x08A80000u;
    *H(c->r[16] + 24) = (uint16_t)ARG(0);
    *W(c->r[16] + 352) = 0x08A8344Cu;
    *W(c->r[16] + 356) = 0x08A83458u;
    *W(c->r[16] + 128) = 0x08A833ECu;
    ARG(0) = 0x08A833A8u;
    *W(c->r[16] + 200) = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0895A85Cu; f_08876998(c);
    *B(c->r[16] + 73) = 0;
    *H(c->r[16] + 112) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0; c->r[31] = 0x0895A870u; f_0887684C(c);
    frame_s0_out(c);
}

/* (fighter): its count at +83 one down; at zero +7 one up, its owner's (+92) +698 = 1 and +127 cleared,
 * 0x0886B144 (fighter, 0x8D) and its speeds set (+96 -0x20000, +104 0, +100 0x50000, +108 -0x3C00);
 * otherwise 0x0886DDCC (s0 kept, 0x20 frame). */
SFA_FUNC(0895FAA4, count_83_b144_8d_leap_or_ddcc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = c->r[16] + 0x52;
    ARG(0) = *W(c->r[16] + 92);
    c->r[6] = (uint32_t)S8(c->r[5] + 1) - 1;
    c->r[7] = c->r[6] << 24;
    *B(c->r[5] + 1) = (uint8_t)c->r[6];
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 24);
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0895FAE0u; f_0886DDCC(c); frame_s0_out(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    c->r[6] = 1;
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *B(ARG(0) + 698) = 1;
    *B(ARG(0) + 127) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0x8D; c->r[31] = 0x0895FB08u; f_0886B144(c);
    ARG(0) = 0xFFFE0000u;
    *W(c->r[16] + 96) = 0xFFFE0000u;
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0x50000;
    c->r[5] = 0xFFFFC400u;
    *W(c->r[16] + 100) = 0x50000;
    *W(c->r[16] + 108) = 0xFFFFC400u;
    frame_s0_out(c);
}
