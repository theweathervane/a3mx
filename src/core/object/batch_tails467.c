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

void f_08831924(Cpu *c); void f_08862484(Cpu *c); void f_088628EC(Cpu *c); void f_0887CF24(Cpu *c);
void f_08862004(Cpu *c); void f_088616EC(Cpu *c); void f_0886163C(Cpu *c); void f_08861848(Cpu *c);
void f_0887C614(Cpu *c); void f_0889693C(Cpu *c);

/* (pick, -, fighter, list): the list's index (+1) one up and the fighter's +338, +386, +376 and +439
 * from the entry bytes 3, 6, 9 and 12 past it, +420, +114 and +112 = 0x90; with +441 clear +422 its
 * +366, else +366 and +422 = 0x90 when the pick's +119 or +137 is set (+366 cleared alone with +313 set,
 * both cleared otherwise); then +357 cleared and 0x08831924 (0x20 frame). */
SFA_FUNC(08827668, next_pick_setup_1924) {
    c->r[29] -= 0x20;
    c->r[5] = c->r[7];
    c->r[7] = (uint32_t)S8(c->r[5] + 1) + 1;
    c->r[8] = (uint32_t)((int32_t)(c->r[7] << 24) >> 24);
    *B(c->r[5] + 1) = (uint8_t)c->r[7];
    c->r[8] += c->r[5];
    c->r[7] = (uint32_t)S8(c->r[8] + 3);
    *B(c->r[6] + 338) = (uint8_t)c->r[7];
    c->r[7] = (uint32_t)S8(c->r[8] + 6);
    *B(c->r[6] + 386) = (uint8_t)c->r[7];
    c->r[9] = (uint32_t)S8(c->r[8] + 9);
    *B(c->r[6] + 376) = (uint8_t)c->r[9];
    c->r[7] = 0x90;
    c->r[8] = (uint32_t)S8(c->r[8] + 12);
    *H(c->r[6] + 420) = 0x90;
    *B(c->r[6] + 439) = (uint8_t)c->r[8];
    *H(c->r[6] + 114) = 0x90;
    c->r[8] = (uint32_t)S8(c->r[6] + 441);
    *W(c->r[29] + 16) = c->r[31];
    *H(c->r[6] + 112) = 0x90;
    if (c->r[8] == 0) {
        ARG(0) = (uint32_t)S16(c->r[6] + 366);
        *H(c->r[6] + 422) = (uint16_t)ARG(0);
    } else {
        c->r[8] = (uint32_t)S8(c->r[6] + 313);
        if (c->r[8] != 0) {
            *H(c->r[6] + 366) = 0;
        } else {
            c->r[8] = (uint32_t)S8(ARG(0) + 119);
            int on = c->r[8] != 0;
            if (!on) {
                ARG(0) = (uint32_t)S8(ARG(0) + 137);
                on = ARG(0) != 0;
            }
            *H(c->r[6] + 366) = on ? 0x90 : 0;
            *H(c->r[6] + 422) = on ? 0x90 : 0;
        }
    }
    *B(c->r[6] + 357) = 0;
    ARG(0) = c->r[6]; c->r[31] = 0x08827714u; f_08831924(c);
    frame_out(c);
}

/* (obj): for the fighter on the round's side (bit 0 of the byte at 0x08E75945: 0x092E3EA0 set, else
 * 0x092E4338), +148 = 3, +86 = 0x1D, +84 the half at 0x08ACC9C0 for its +338 (0x25 as 0x15, 0x13 as 0x11),
 * at (0x32, 0xD8), +13 = 0x18 and 0x0889693C (that, 0, its +376, 0x18) (0x20 frame). */
SFA_FUNC(0884048C, setup_by_side_fighter_c9c0_693c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(0x08E75945u);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 1;
    c->r[6] = c->r[5] != 0 ? 0x092E3EA0u : 0x092E4338u;
    c->r[5] = (uint32_t)S8(c->r[6] + 338);
    c->r[7] = 0x25;
    if (c->r[5] == c->r[7]) c->r[5] = 0x15;
    c->r[7] = 0x13;
    if (c->r[5] == c->r[7]) c->r[5] = 0x11;
    c->r[7] = 3;
    c->r[8] = 0x1D;
    *W(ARG(0) + 148) = 3;
    *H(ARG(0) + 86) = 0x1D;
    c->r[8] = 0x08ACC9C0u;
    c->r[7] = *H(c->r[5] + c->r[5] + c->r[8]);
    c->r[8] = 0x32;
    *H(ARG(0) + 84) = (uint16_t)c->r[7];
    c->r[7] = 0xD8;
    *H(ARG(0) + 18) = 0x32;
    c->r[8] = 0x18;
    *H(ARG(0) + 22) = 0xD8;
    *B(ARG(0) + 13) = 0x18;
    ARG(0) = c->r[5];
    c->r[6] = (uint32_t)S8(c->r[6] + 376);
    c->r[5] = 0;
    c->r[7] = 0x18; c->r[31] = 0x0884052Cu; f_0889693C(c);
    frame_out(c);
}

/* (fighter): when 0x08862004 answers while falling (+100 negative) it lands (+73 cleared, y on its
 * floor, +235, +768, +773 cleared), 0x0887C614, and then 0x088628EC when (with +373 clear) 0x08862484
 * answers, else +7 = 2 and 0x0886163C (fighter, 0x11); otherwise +7 = 1 and +235 cleared once bit 7 of
 * +75 is set, and 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0885B29C, by_2004_land_2484_28ec_or_163c_11) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x0885B2B0u; f_08862004(c);
    int land = c->r[2] != 0;
    if (land) {
        ARG(0) = *W(c->r[16] + 100);
        land = (int32_t)ARG(0) < 0;
    }
    if (!land) {
        ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
        int none = ARG(0) == 0;
        ARG(0) = 1;
        if (!none) {
            *B(c->r[16] + 7) = 1;
            *B(c->r[16] + 235) = 0;
        }
        ARG(0) = c->r[16]; c->r[31] = 0x0885B354u; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    *B(c->r[16] + 73) = 0;
    ARG(0) <<= 16;
    *W(c->r[16] + 20) = ARG(0);
    *B(c->r[16] + 235) = 0;
    *B(c->r[16] + 768) = 0;
    *B(c->r[16] + 773) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x0885B2E8u; f_0887C614(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    int set = ARG(0) != 0;
    ARG(0) = 2;
    if (!set) {
        ARG(0) = c->r[16]; c->r[31] = 0x0885B2FCu; f_08862484(c);
        if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0885B328u; f_088628EC(c); frame_s0_out(c); return; }
        ARG(0) = 2;
    }
    *B(c->r[16] + 7) = 2;
    ARG(0) = c->r[16];
    c->r[5] = 0x11; c->r[31] = 0x0885B318u; f_0886163C(c);
    frame_s0_out(c);
}

/* (fighter): once bit 7 of its +75 is set, +7 one up, its speeds set (+96 -0x20000, +104 0x800, +108
 * -0x8200), +834 one down and while it lasts +7 = 2, +100 = 0x49800 and 0x088616EC (fighter, 0x23), then
 * +100 = 0x93000, +108 = -0x4100 and 0x088616EC (fighter, 0x24); until then 0x08861848 (0x20 frame). */
SFA_FUNC(089861A8, by_75_leap_by_342_16ec) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x089861C4u; f_08861848(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 7);
    c->r[6] = 0xFFFE0000u;
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x800;
    *W(ARG(0) + 96) = 0xFFFE0000u;
    *W(ARG(0) + 104) = 0x800;
    c->r[5] = 0xFFFF7E00u;
    *W(ARG(0) + 108) = 0xFFFF7E00u;
    c->r[5] = ARG(0) + 0x33C;
    c->r[6] = (uint32_t)S8(c->r[5] + 6) - 1;
    c->r[7] = c->r[6] << 24;
    *B(c->r[5] + 6) = (uint8_t)c->r[6];
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 24);
    int out = (int32_t)c->r[5] < 0;
    c->r[5] = 0x90000;
    if (out) {
        c->r[5] = 0x93000;
        c->r[6] = 0xFFFFBF00u;
        *W(ARG(0) + 100) = 0x93000;
        *W(ARG(0) + 108) = 0xFFFFBF00u;
        c->r[5] = 0x24; c->r[31] = 0x08986254u; f_088616EC(c);
    } else {
        c->r[5] = 2;
        *B(ARG(0) + 7) = 2;
        c->r[5] = 0x49800;
        *W(ARG(0) + 100) = 0x49800;
        c->r[5] = 0x23; c->r[31] = 0x08986230u; f_088616EC(c);
    }
    frame_out(c);
}

/* The same as 0x088F6604 (0x20 frame). */
SFA_FUNC(089A9A14, launch_from_88a0_cf24_c408_221_b) {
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
    ARG(0) = c->r[16]; c->r[31] = 0x089A9A98u; f_0887CF24(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    ARG(0) = c->r[16];
    c->r[6] = 0x221; c->r[31] = 0x089A9AA8u; f_0887C408(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x29; c->r[31] = 0x089A9AB4u; f_088616EC(c);
    frame_s0_out(c);
}

/* The same as 0x088FB2EC (s0 kept, 0x20 frame). */
SFA_FUNC(089AE674, arc_land_c614_469c_b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x089AE694u; f_08861848(c); frame_s0_out(c); return; }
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
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x089AE71Cu; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = c->r[16]; c->r[31] = 0x089AE6F8u; f_0887C614(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    *B(c->r[16] + 73) = 0;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x089AE70Cu; f_0886469C(c);
    frame_s0_out(c);
}

void f_088768F0(Cpu *c); void f_08861A14(Cpu *c); void f_08821368(Cpu *c);

/* (fighter): when 0x08862004 answers while falling (+100 negative), step 1, 0, 3, 2 (+4..+7), y on its
 * floor, +73 and +235 cleared, +573 = 1, 0x0887C614 and 0x0886163C (fighter, 0x11); otherwise once bit 7
 * of +75 is set step 1, 0, 3, 1 and +235 cleared, and 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0885D7D8, by_2004_land_step_1032_163c_11) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x0885D7ECu; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = *W(c->r[16] + 100);
        int rising = (int32_t)ARG(0) >= 0;
        ARG(0) = 1;
        if (!rising) {
            *B(c->r[16] + 4) = 1;
            *B(c->r[16] + 5) = 0;
            ARG(0) = 3;
            c->r[5] = (uint32_t)S16(c->r[16] + 132);
            c->r[6] = 2;
            *B(c->r[16] + 6) = 3;
            *B(c->r[16] + 7) = 2;
            ARG(0) = c->r[5] << 16;
            *W(c->r[16] + 20) = ARG(0);
            *B(c->r[16] + 73) = 0;
            ARG(0) = 1;
            *B(c->r[16] + 235) = 0;
            *B(c->r[16] + 573) = 1;
            ARG(0) = c->r[16]; c->r[31] = 0x0885D83Cu; f_0887C614(c);
            ARG(0) = c->r[16];
            c->r[5] = 0x11; c->r[31] = 0x0885D848u; f_0886163C(c);
            frame_s0_out(c);
            return;
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
    int none = ARG(0) == 0;
    ARG(0) = 1;
    if (!none) {
        *B(c->r[16] + 4) = 1;
        c->r[5] = 3;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 3;
        *B(c->r[16] + 7) = 1;
        *B(c->r[16] + 235) = 0;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0885D880u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): +573 = 2; at its first step (+7 clear) +7 = 1, +82 = 0x78 and the round's byte at 0x092E1294
 * one up with bit 1 of its +337 set; at step 1 +82 one down (at zero +7 = 0xFF) and it blinks (+1 set on
 * odd counts unless the round's byte at 0x092E124C is -1); else +1 cleared; then 0x08861848 (0x20
 * frame). */
SFA_FUNC(0885F6DC, blink_by_82_573_2) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 573) = 2;
    if (c->r[5] == 0) {
        c->r[5] += 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)S8(ARG(0) + 337);
        c->r[6] = 0x78;
        c->r[5] &= 2;
        *H(ARG(0) + 82) = 0x78;
        if (c->r[5] != 0) {
            c->r[5] = 0x092E1228u;
            c->r[6] = (uint32_t)S8(c->r[5] + 108) + 1;
            *B(c->r[5] + 108) = (uint8_t)c->r[6];
        }
    } else {
        c->r[6] = 1;
        if (c->r[5] != c->r[6]) {
            *B(ARG(0) + 1) = 0;
        } else {
            c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1;
            c->r[6] = c->r[5] << 16;
            *H(ARG(0) + 82) = (uint16_t)c->r[5];
            c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
            int left = c->r[5] != 0;
            c->r[5] = 0xFF;
            if (!left) *B(ARG(0) + 7) = 0xFF;
            c->r[5] = (uint32_t)S16(ARG(0) + 82) & 1;
            c->r[6] = 0x092E0000u;
            if (c->r[5] != 0) {
                c->r[6] = (uint32_t)S8(0x092E124Cu);
                c->r[5] = 0xFFFFFFFFu;
                int neg = c->r[6] == c->r[5];
                c->r[5] = 1;
                if (!neg) *B(ARG(0) + 1) = 1;
            } else {
                *B(ARG(0) + 1) = 0;
            }
        }
    }
    c->r[31] = 0x0885F790u; f_08861848(c);
    frame_out(c);
}

/* (obj): with the round's bytes at 0x092E124D and 0x092E1276 clear, at its first sub-step (+6) +6 = 1
 * and +82 = 0x18, then +82 one down to step 3, 0, 0, 0 (+4..+7), and 0x088768F0; then 0x08821424 on the
 * counts in the mask 0x02482482 (+82) (s0 kept, 0x20 frame). */
SFA_FUNC(088765C0, count_82_68f0_1424_by_mask) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x092E1228u;
    c->r[5] = (uint32_t)S8(ARG(0) + 37);
    *W(c->r[29] + 20) = c->r[31];
    int idle = c->r[5] != 0;
    if (!idle) {
        ARG(0) = (uint32_t)S8(ARG(0) + 78);
        idle = ARG(0) != 0;
    }
    if (!idle) {
        ARG(0) = *B(c->r[16] + 6);
        int later = ARG(0) != 0;
        ARG(0) += 1;
        if (!later) {
            c->r[5] = 0x18;
            *B(c->r[16] + 6) = (uint8_t)ARG(0);
            *H(c->r[16] + 82) = 0x18;
        } else {
            ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
            c->r[5] = ARG(0) << 16;
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
            int left = ARG(0) != 0;
            ARG(0) = 3;
            if (!left) {
                *B(c->r[16] + 4) = 3;
                *B(c->r[16] + 5) = 0;
                *B(c->r[16] + 6) = 0;
                *B(c->r[16] + 7) = 0;
            }
        }
        ARG(0) = c->r[16]; c->r[31] = 0x08876640u; f_088768F0(c);
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    c->r[5] = 1;
    ARG(0) = c->r[5] << (ARG(0) & 31);
    c->r[5] = 0x02482482u;
    ARG(0) &= c->r[5];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08876668u; f_08821424(c); }
    frame_s0_out(c);
}

/* (the tail of a voice pick; a0 a level, s0 the fighter, s1 the list pairs, s2 flags): the pair by the
 * level (below 3: 2 with flag bit 1, else 0; 3: 3 with flag bit 2, else 0; else 0) kept at +511, then
 * from its byte list (0x08821368 & 0x1F) and word list the half there as +486 and the address after it
 * as +516, +565 and +501 cleared; then the caller's s0..s2 and ra back and its 0x10 frame gone. */
SFA_FUNC(0887C2D4, voice_pick_tail) {
    int32_t n = (int32_t)ARG(0);
    c->r[5] = n < 3;
    ARG(0) = n < 4;
    if (c->r[5] != 0) {
        ARG(0) = 0;
        c->r[5] = c->r[18] & 2;
        if (c->r[5] != 0) ARG(0) = 2;
        c->r[5] = (ARG(0) << 1) << 2;
        c->r[17] += c->r[5];
    } else if (ARG(0) != 0) {
        ARG(0) = 0;
        c->r[5] = c->r[18] & 4;
        if (c->r[5] != 0) ARG(0) = 3;
        c->r[5] = (ARG(0) << 1) << 2;
        c->r[17] += c->r[5];
    } else {
        ARG(0) = 0;
    }
    *B(c->r[16] + 511) = (uint8_t)ARG(0);
    c->r[18] = *W(c->r[17]);
    c->r[17] = *W(c->r[17] + 4); c->r[31] = 0x0887C35Cu; f_08821368(c);
    ARG(0) = c->r[2] & 0x1F;
    ARG(0) = c->r[18] + ARG(0);
    ARG(0) = (uint32_t)S8(ARG(0)) << 2;
    ARG(0) = c->r[17] + ARG(0);
    ARG(0) = *W(ARG(0));
    c->r[2] = ARG(0) + 2;
    ARG(0) = (uint32_t)S16(ARG(0));
    *W(c->r[16] + 516) = c->r[2];
    *H(c->r[16] + 486) = (uint16_t)ARG(0);
    *B(c->r[16] + 565) = 0;
    *B(c->r[16] + 501) = 0;
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[18] = *W(c->r[29] + 8);
    c->r[31] = *W(c->r[29] + 12);
    c->r[29] += 0x10;
}

/* (the tail of an object step; a0 an index, a1 its half list, s0 the obj): for indexes 9..15 (list +2
 * from +0x14) and 17..23 (from +0x28), a list half below 15 runs 0x0882196C (obj, the script for it at
 * 0x08A3CC78); then +82, +1 and +5 cleared and the caller's s0 and ra back with its 0x20 frame gone. */
SFA_FUNC(088D0AE4, step_tail_by_index_cc78) {
    int32_t n = (int32_t)ARG(0);
    c->r[6] = n < 9;
    int low = c->r[6] != 0;
    c->r[6] = n < 17;
    int group = 0;
    if (!low) {
        c->r[6] = n < 16;
        if (c->r[6] != 0) group = 1;
        else c->r[6] = n < 17;
    }
    if (group == 0) {
        int below17 = c->r[6] != 0;
        c->r[6] = n < 24;
        if (!below17) {
            int top = c->r[6] == 0;
            c->r[5] += 0x28;
            if (!top) group = 2;
        }
    }
    if (group == 1) c->r[5] += 0x14;
    if (group != 0) {
        ARG(0) = ARG(0) + ARG(0);
        ARG(0) = c->r[5] + ARG(0);
        ARG(0) = *H(ARG(0) + (group == 1 ? 0xFFFFFFEEu : 0xFFFFFFDEu));
        c->r[5] = (uint32_t)((int32_t)(ARG(0) << 16) >> 16);
        ARG(0) = (int32_t)c->r[5] < 15;
        int ok = ARG(0) != 0;
        ARG(0) = c->r[5] << 2;
        if (ok) {
            c->r[5] = 0x08A3CC78u;
            ARG(0) += c->r[5];
            c->r[5] = *W(ARG(0));
            ARG(0) = c->r[16];
            c->r[31] = group == 1 ? 0x088D0B38u : 0x088D0B8Cu; f_0882196C(c);
        }
    }
    *H(c->r[16] + 82) = 0;
    *B(c->r[16] + 1) = 0;
    *B(c->r[16] + 5) = 0;
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): within 0x51 of its opponent's (+92) x, it is put 0x50 to the opponent's side it faces
 * (+11), +7 one up, 0x0886163C (fighter, 0x31) and 0x08861A14 (fighter, 0x32, 0); else x (+16) by +96
 * and 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(088EDABC, dash_to_opponent_163c_31) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 92);
    c->r[6] = (uint32_t)S16(c->r[16] + 18);
    c->r[5] = (uint32_t)S16(c->r[5] + 18);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[6] - c->r[5];
    if ((int32_t)ARG(0) < 0) ARG(0) = c->r[5] - c->r[6];
    c->r[6] = ARG(0) + 0x50;
    c->r[6] = (int32_t)c->r[6] < 161;
    if (c->r[6] == 0) {
        c->r[5] = *W(c->r[16] + 16);
        c->r[6] = *W(c->r[16] + 96);
        ARG(0) = c->r[16];
        c->r[5] += c->r[6];
        *W(c->r[16] + 16) = c->r[5]; c->r[31] = 0x088EDB60u; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = *B(c->r[16] + 11);
    ARG(0) = ARG(0) != 0 ? c->r[5] - 0x50 : c->r[5] + 0x50;
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) = c->r[16];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x31; c->r[31] = 0x088EDB34u; f_0886163C(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x32;
    c->r[6] = 0; c->r[31] = 0x088EDB44u; f_08861A14(c);
    frame_s0_out(c);
}

void f_0882E1A0(Cpu *c); void f_0886A530(Cpu *c); void f_08864740(Cpu *c); void f_0891B994(Cpu *c);
void f_0891DD70(Cpu *c); void f_08837098(Cpu *c); void f_0886B144(Cpu *c);

/* (fighter, held): every fourth frame (+825) 0x0887DD30 (fighter, 0x68) and 0x0886E3CC (held, 9, 4) and
 * (fighter, 9, 4); +82 one down and below zero +7 = 4, 0x0882E1A0, +82 = 0x40 and 0x0886163C (fighter,
 * 0) (s0, s1 kept, 0x20 frame). Two copies. */
static void hold_tick_dd30_68_count_82_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[6] = ARG(0) + 0x334;
    c->r[7] = (uint32_t)S8(c->r[6] + 5) + 1;
    *B(c->r[6] + 5) = (uint8_t)c->r[7];
    c->r[7] = (uint32_t)S8(c->r[6] + 5);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    ARG(0) = c->r[7] & 3;
    c->r[7] = ARG(0) << 24;
    *B(c->r[6] + 5) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[7] >> 24);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = c->r[5];
    if (ARG(0) == 0) {
        ARG(0) = c->r[17];
        c->r[5] = 0x68; c->r[31] = b[0]; f_0887DD30(c);
        ARG(0) = c->r[16];
        c->r[5] = 9;
        c->r[6] = 4; c->r[31] = b[1]; f_0886E3CC(c);
        ARG(0) = c->r[17];
        c->r[5] = 9;
        c->r[6] = 4; c->r[31] = b[2]; f_0886E3CC(c);
    }
    ARG(0) = (uint32_t)S16(c->r[17] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[17] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    int keep = (int32_t)ARG(0) >= 0;
    ARG(0) = 4;
    if (!keep) {
        *B(c->r[17] + 7) = 4;
        ARG(0) = c->r[17]; c->r[31] = b[3]; f_0882E1A0(c);
        ARG(0) = 0x40;
        *H(c->r[17] + 82) = 0x40;
        ARG(0) = c->r[17];
        c->r[5] = 0; c->r[31] = b[4]; f_0886163C(c);
    }
    tail_s0_s1(c);
}
SFA_FUNC(088F639C, hold_tick_dd30_68_count_82) {
    static const uint32_t b[5] = { 0x088F63E8u, 0x088F63F8u, 0x088F6408u, 0x088F6430u, 0x088F6444u };
    hold_tick_dd30_68_count_82_at(c, b);
}
SFA_FUNC(089A97AC, hold_tick_dd30_68_count_82_b) {
    static const uint32_t b[5] = { 0x089A97F8u, 0x089A9808u, 0x089A9818u, 0x089A9840u, 0x089A9854u };
    hold_tick_dd30_68_count_82_at(c, b);
}

/* (fighter): at its first step (+7 clear) +262 and +7 = 1, +644 = 2, +235 and +73 cleared, 0x08837098,
 * +96 0x40000 facing right (else -0x40000) and 0x088616EC (fighter, +194 + 0x2B); later once bit 7 of
 * its +75 is set 0x0886A530 and 0x08864740, until then x (+16) by +96 while +77 is clear and 0x08861848
 * (s0 kept, 0x20 frame). Two copies. */
static void start_slide_16ec_2b_or_a530_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = 1;
        *B(c->r[16] + 262) = 1;
        c->r[5] = 2;
        *B(c->r[16] + 7) = 1;
        *B(c->r[16] + 644) = 2;
        *B(c->r[16] + 235) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[31] = b[0]; f_08837098(c);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = c->r[5] != 0 ? 0x40000u : 0xFFFC0000u;
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        *W(c->r[16] + 96) = ARG(0);
        c->r[5] = (c->r[5] + 0x2B) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = b[1]; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = c->r[16]; c->r[31] = b[2]; f_0886A530(c);
        ARG(0) = c->r[16]; c->r[31] = b[3]; f_08864740(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *W(c->r[16] + 16);
        c->r[5] = *W(c->r[16] + 96);
        ARG(0) += c->r[5];
        *W(c->r[16] + 16) = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = b[4]; f_08861848(c);
    frame_s0_out(c);
}
SFA_FUNC(088FA3E0, start_slide_16ec_2b_or_a530) {
    static const uint32_t b[5] = { 0x088FA41Cu, 0x088FA444u, 0x088FA460u, 0x088FA468u, 0x088FA490u };
    start_slide_16ec_2b_or_a530_at(c, b);
}
SFA_FUNC(089AD774, start_slide_16ec_2b_or_a530_b) {
    static const uint32_t b[5] = { 0x089AD7B0u, 0x089AD7D8u, 0x089AD7F4u, 0x089AD7FCu, 0x089AD824u };
    start_slide_16ec_2b_or_a530_at(c, b);
}

/* (fighter): +82 one down; once below zero +7 one up, in the air (+73 = 1), 0x0886B144 (fighter, 0x52),
 * its speeds set (+96 0x20000, +104 -0x500, +100 0x40000, +108 -0x5000, +96 and +104 turned the other
 * way facing right) and 0x0886163C (fighter, 0x14); until then 0x08861848 (s0 kept, 0x20 frame).
 * Two copies. */
static void count_82_leap_b144_52_163c_14_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; c->r[31] = b[0]; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 1;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 73) = 1;
    ARG(0) = c->r[16];
    c->r[5] = 0x52; c->r[31] = b[1]; f_0886B144(c);
    *W(c->r[16] + 96) = 0x20000;
    c->r[5] = 0xFFFFFB00u;
    *W(c->r[16] + 104) = 0xFFFFFB00u;
    ARG(0) = 0x40000;
    *W(c->r[16] + 100) = 0x40000;
    c->r[5] = 0xFFFFB000u;
    ARG(0) = *B(c->r[16] + 11);
    *W(c->r[16] + 108) = 0xFFFFB000u;
    if (ARG(0) != 0) {
        ARG(0) = *W(c->r[16] + 96);
        c->r[5] = *W(c->r[16] + 104);
        ARG(0) = 0 - ARG(0);
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = 0 - c->r[5];
        *W(c->r[16] + 104) = ARG(0);
    }
    ARG(0) = c->r[16];
    c->r[5] = 0x14; c->r[31] = b[2]; f_0886163C(c);
    frame_s0_out(c);
}
SFA_FUNC(0890CAEC, count_82_leap_b144_52_163c_14) {
    static const uint32_t b[3] = { 0x0890CB20u, 0x0890CB44u, 0x0890CB90u };
    count_82_leap_b144_52_163c_14_at(c, b);
}
SFA_FUNC(08956728, count_82_leap_b144_52_163c_14_b) {
    static const uint32_t b[3] = { 0x0895675Cu, 0x08956780u, 0x089567CCu };
    count_82_leap_b144_52_163c_14_at(c, b);
}

/* (fighter): 0x08861848; when its +77 is clear, +7 one up, in the air (+73 = 1), its speeds set (+96
 * 0xA0000, +104 -0x6000, +100 0x90000, +108 -0xA000), +237 and +123 cleared, 0x0886E294, +573 = 4 with
 * +81 set (else the byte for +194 at 0x08A5AE7C) and 0x088616EC (fighter, +194 + 0x25) (s0 kept, 0x20
 * frame). */
SFA_FUNC(089119A0, after_1848_leap_e294_573_16ec) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x089119B4u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
        ARG(0) = 0xA0000;
        c->r[5] = 0xFFFFA000u;
        *W(c->r[16] + 96) = 0xA0000;
        *W(c->r[16] + 104) = 0xFFFFA000u;
        *W(c->r[16] + 100) = 0x90000;
        ARG(0) = 0xFFFF6000u;
        *W(c->r[16] + 108) = 0xFFFF6000u;
        *B(c->r[16] + 237) = 0;
        *B(c->r[16] + 123) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x08911A08u; f_0886E294(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        if (c->r[5] != 0) {
            c->r[5] = 4;
        } else {
            c->r[5] = 0x08A5AE7Cu;
            c->r[5] = (uint32_t)S8(ARG(0) + c->r[5]);
        }
        *B(c->r[16] + 573) = (uint8_t)c->r[5];
        c->r[5] = (ARG(0) + 0x25) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x08911A44u; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* (obj): its speeds (+96, +104, +100, +108) the four words for its +10 in one table (kind +3 = 0x13) or
 * the other, with +96 and +104 inverted when its owner's (+88) +337 is set (leaf). Two copies. */
static void speeds_by_10_at(Cpu *c, uint32_t t13, uint32_t tother) {
    c->r[6] = *W(ARG(0) + 88);
    c->r[5] = *B(ARG(0) + 10);
    c->r[7] = *B(ARG(0) + 3);
    c->r[5] <<= 2;
    c->r[8] = 0x13;
    int k13 = c->r[7] == c->r[8];
    c->r[5] <<= 2;
    c->r[7] = k13 ? t13 : tother;
    c->r[5] += c->r[7];
    c->r[7] = *W(c->r[5]);
    *W(ARG(0) + 96) = c->r[7];
    c->r[7] = *W(c->r[5] + 4);
    *W(ARG(0) + 104) = c->r[7];
    c->r[7] = *W(c->r[5] + 8);
    *W(ARG(0) + 100) = c->r[7];
    c->r[5] = *W(c->r[5] + 12);
    *W(ARG(0) + 108) = c->r[5];
    c->r[5] = (uint32_t)S8(c->r[6] + 337);
    if (c->r[5] != 0) {
        c->r[5] = *W(ARG(0) + 96);
        c->r[6] = *W(ARG(0) + 104);
        c->r[5] = ~c->r[5];
        *W(ARG(0) + 96) = c->r[5];
        c->r[5] = ~c->r[6];
        *W(ARG(0) + 104) = c->r[5];
    }
}
SFA_FUNC(08913C8C, speeds_by_10_b218_b158) { speeds_by_10_at(c, 0x08A5B218u, 0x08A5B158u); }
SFA_FUNC(0898270C, speeds_by_10_2a94_29d4) { speeds_by_10_at(c, 0x08A92A94u, 0x08A929D4u); }

/* (fighter): 0x0891B994 and 0x0891DD70; while its +77 is clear 0x08861848; then +7 one up, +77 cleared,
 * its opponent's (+92) +568 and +698 = 1, 0x0886B144 (fighter, +194 + 0x37) and its speeds the four words
 * at 0x08A643D8 (+96 and +104 turned round facing left) (s0 kept, 0x20 frame). */
SFA_FUNC(08919BF0, b994_dd70_by_77_b144_leap) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x08919C04u; f_0891B994(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08919C0Cu; f_0891DD70(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08919C20u; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = *W(c->r[16] + 92);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 77) = 0;
    ARG(0) = 1;
    *B(c->r[5] + 568) = 1;
    *B(c->r[5] + 698) = 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] += 0x37; c->r[31] = 0x08919C54u; f_0886B144(c);
    ARG(0) = 0x08A60000u;
    c->r[5] = 0x08A643D8u;
    c->r[6] = *W(c->r[5] + 4);
    c->r[7] = *B(c->r[16] + 11);
    *W(c->r[16] + 100) = c->r[6];
    c->r[6] = *W(c->r[5] + 12);
    *W(c->r[16] + 108) = c->r[6];
    ARG(0) = *W(0x08A643D8u);
    if (c->r[7] != 0) {
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = *W(c->r[5] + 8);
        *W(c->r[16] + 104) = ARG(0);
    } else {
        ARG(0) = 0 - ARG(0);
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = 0 - *W(c->r[5] + 8);
        *W(c->r[16] + 104) = ARG(0);
    }
    frame_s0_out(c);
}

void f_0891E940(Cpu *c); void f_0893B604(Cpu *c); void f_08881F94(Cpu *c); void f_088219B0(Cpu *c);

/* (obj): at its first sub-step (+6) 0x0891E940, and once y (+22) is down to its owner's (+88) floor
 * (+132) +6 one up, +82 = 0x17 and on that floor; then 0x088219B0; at +6 = 1 +82 counts down to step 2
 * (+4), with +123 the round's frame bit (bit 0 of the byte at 0x08E7594B) meanwhile (s0 kept, 0x20
 * frame). */
SFA_FUNC(0891E85C, drop_to_owner_floor_blink) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 6);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1;
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0891E880u; f_0891E940(c);
        ARG(0) = *W(c->r[16] + 88);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[6] = (uint32_t)S16(ARG(0) + 132);
        c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
        if (c->r[5] == 0) {
            c->r[5] = *B(c->r[16] + 6) + 1u;
            c->r[6] = 0x17;
            *B(c->r[16] + 6) = (uint8_t)c->r[5];
            ARG(0) = (uint32_t)S16(ARG(0) + 132);
            *H(c->r[16] + 82) = 0x17;
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x0891E8BCu; f_088219B0(c);
    } else if (ARG(0) == c->r[5]) {
        ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        int keep = (int32_t)ARG(0) >= 0;
        ARG(0) = 0x08E70000u;
        if (!keep) {
            ARG(0) = 2;
            *B(c->r[16] + 4) = 2;
        } else {
            ARG(0) = (uint32_t)S8(0x08E7594Bu) & 1;
            *B(c->r[16] + 123) = (uint8_t)ARG(0);
        }
    }
    frame_s0_out(c);
}

/* (fighter, n): a new object 0x08822D2C (fighter, 0xE, the byte for n at 0x08A7086C) set up by
 * 0x0893B604 (it, fighter), with the fighter's +194 (+346), +255 = 5, +347 = 1, +112 cleared and +96,
 * +100 the pair for n at 0x08A70824; the fighter holds it (+228) and its +536 goes one up (s0..s2 kept,
 * 0x20 frame). */
SFA_FUNC(08936AD8, spawn_held_by_n_086c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = c->r[5];
    c->r[5] = 0x08A7086Cu;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    ARG(0) = c->r[16] + c->r[5];
    c->r[6] = *B(ARG(0));
    ARG(0) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[5] = 0xE; c->r[31] = 0x08936B10u; f_08822D2C(c);
    c->r[18] = c->r[2];
    ARG(0) = c->r[18];
    if (c->r[18] != 0) {
        c->r[5] = c->r[17]; c->r[31] = 0x08936B24u; f_0893B604(c);
        ARG(0) = (uint32_t)S8(c->r[17] + 194);
        c->r[5] = 5;
        *B(c->r[18] + 346) = (uint8_t)ARG(0);
        ARG(0) = 1;
        *B(c->r[18] + 255) = 5;
        *B(c->r[18] + 347) = 1;
        c->r[5] = 0x08A70824u;
        ARG(0) = c->r[16] << 3;
        *H(c->r[18] + 112) = 0;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        *W(c->r[18] + 96) = c->r[5];
        ARG(0) = *W(ARG(0) + 4);
        *W(c->r[18] + 100) = ARG(0);
        ARG(0) = *B(c->r[17] + 536);
        *W(c->r[17] + 228) = c->r[18];
        ARG(0) += 1;
        *B(c->r[17] + 536) = (uint8_t)ARG(0);
    }
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (obj): with its +77 set: positive, x (+18) moved by it its way (+11), +77 cleared and 0x08881F94;
 * then while +96 is set x (+16) by +96 and +96 by +104 (both cleared once +96 changes sign against
 * +104), and 0x08881F94 every fourth round frame (the byte at 0x08E7594B) (s0 kept, 0x20 frame). */
SFA_FUNC(08937DF0, by_77_nudge_glide_1f94) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) { frame_s0_out(c); return; }
    if ((int32_t)ARG(0) >= 0) {
        c->r[6] = *B(c->r[16] + 11);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = c->r[6] != 0 ? c->r[5] + ARG(0) : c->r[5] - ARG(0);
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x08937E40u; f_08881F94(c);
    }
    ARG(0) = *W(c->r[16] + 96);
    if (ARG(0) != 0) {
        c->r[5] = *W(c->r[16] + 16);
        c->r[6] = *W(c->r[16] + 104);
        c->r[5] += ARG(0);
        *W(c->r[16] + 16) = c->r[5];
        ARG(0) += c->r[6];
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) ^= c->r[6];
        if ((int32_t)ARG(0) >= 0) {
            *W(c->r[16] + 104) = 0;
            *W(c->r[16] + 96) = 0;
        }
    }
    ARG(0) = (uint32_t)S8(0x08E7594Bu) & 3;
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08937E98u; f_08881F94(c); }
    frame_s0_out(c);
}

/* (fighter): 0x08861848; at +77 = 1, +7 = 7, in the air (+73 = 1), +77 cleared, its opponent's (+92)
 * +698 = 1, 0x0886B144 (fighter, 0x50) and its speeds by +194 (+96 0x40000 + +194 << 14, the other way
 * facing left, +100 0x70000 + +194 << 16, +104 0, +108 -0x8000 - +194 << 10); then 0x0886DDCC (s0 kept,
 * 0x20 frame). */
SFA_FUNC(08944C74, after_1848_by_77_leap_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x08944C88u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = ARG(0);
    if (ARG(0) != 0) {
        ARG(0) = 1;
        int one = c->r[5] == ARG(0);
        c->r[5] = 7;
        if (one) {
            *B(c->r[16] + 7) = 7;
            *B(c->r[16] + 73) = 1;
            c->r[5] = *W(c->r[16] + 92);
            *B(c->r[16] + 77) = 0;
            *B(c->r[5] + 698) = 1;
            ARG(0) = c->r[16];
            c->r[5] = 0x50; c->r[31] = 0x08944CC0u; f_0886B144(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 194);
            c->r[6] = ARG(0) << 14;
            c->r[5] = c->r[6] + 0x40000;
            c->r[7] = ARG(0) << 16;
            *W(c->r[16] + 96) = c->r[5];
            c->r[6] = c->r[7];
            c->r[5] = c->r[6] + 0x70000;
            ARG(0) <<= 10;
            *W(c->r[16] + 100) = c->r[5];
            c->r[5] = 0xFFFF8000u;
            *W(c->r[16] + 104) = 0;
            ARG(0) = c->r[5] - ARG(0);
            c->r[5] = *B(c->r[16] + 11);
            *W(c->r[16] + 108) = ARG(0);
            if (c->r[5] == 0) {
                ARG(0) = 0 - *W(c->r[16] + 96);
                *W(c->r[16] + 96) = ARG(0);
            }
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08944D20u; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (fighter): when 0x0886AE04 (fighter, kind) answers, it faces right (+11) when (with +373 set) it is
 * past 0xC0 right of 0x08821330's answer (as unsigned halves), or (with +373 clear) bit 0 of +362 alone
 * is set, left when bit 1 is set, and +7 = 2 and 0x088616EC (fighter, 2); else +7 one up and 0x088616EC
 * (fighter, 8) (s0 kept, 0x20 frame). Two copies. */
static void by_ae04_face_16ec_2_or_8_at(Cpu *c, uint32_t kind, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = kind; c->r[31] = b[0]; f_0886AE04(c);
    if (c->r[2] == 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 8; c->r[31] = b[1]; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = b[2]; f_08821330(c);
        ARG(0) = (uint32_t)S16(c->r[2] + 18);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = (ARG(0) + 0xC0) & 0xFFFF;
        c->r[5] &= 0xFFFF;
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        int past = ARG(0) != 0;
        ARG(0) = 1;
        *B(c->r[16] + 11) = past ? 1 : 0;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        c->r[5] = ARG(0) & 3;
        ARG(0) &= 2;
        if (c->r[5] != 0) {
            int left = ARG(0) != 0;
            ARG(0) = 1;
            *B(c->r[16] + 11) = left ? 0 : 1;
        }
    }
    ARG(0) = 2;
    *B(c->r[16] + 7) = 2;
    ARG(0) = c->r[16];
    c->r[5] = 2; c->r[31] = b[3]; f_088616EC(c);
    frame_s0_out(c);
}
SFA_FUNC(0895A484, by_ae04_face_16ec_2_or_8) {
    static const uint32_t b[4] = { 0x0895A49Cu, 0x0895A538u, 0x0895A4B8u, 0x0895A51Cu };
    by_ae04_face_16ec_2_or_8_at(c, 0x2B, b);
}
SFA_FUNC(089B27CC, by_ae04_face_16ec_2_or_8_b) {
    static const uint32_t b[4] = { 0x089B27E4u, 0x089B2880u, 0x089B2800u, 0x089B2864u };
    by_ae04_face_16ec_2_or_8_at(c, 0x5E, b);
}

void f_08978890(Cpu *c);

/* (fighter): 0x0886469C once bit 7 of its +75 is set; else with +77 clear 0x08978890; with +77 positive
 * +77 cleared, 0x0886B144 (fighter, 0x2A) and 0x08861848; with bit 7 of +77 set +77 cleared, the round's
 * byte at 0x092E124B = 0x1E, 0x0886E3CC (fighter, 0xA, 0x14) and (its opponent (+92), 0xA, 0x14),
 * 0x0886B68C (fighter, 0x33) and 0x08978890 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08975FEC, by_75_77_469c_8890_b144_b68c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] &= 0x80;
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08976018u; f_0886469C(c); tail_s0_s1(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    int set = ARG(0) != 0;
    ARG(0) &= 0x80;
    if (!set) { ARG(0) = c->r[16]; c->r[31] = 0x08976034u; f_08978890(c); tail_s0_s1(c); return; }
    c->r[5] = 0x092E0000u;
    if (ARG(0) == 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0x2A; c->r[31] = 0x08976054u; f_0886B144(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0897605Cu; f_08861848(c);
        tail_s0_s1(c);
        return;
    }
    *B(c->r[16] + 77) = 0;
    ARG(0) = 0x1E;
    c->r[5] = 0x092E1228u;
    *B(c->r[5] + 35) = 0x1E;
    ARG(0) = c->r[16];
    c->r[5] = 0xA;
    c->r[6] = 0x14; c->r[31] = 0x08976084u; f_0886E3CC(c);
    ARG(0) = c->r[17];
    c->r[5] = 0xA;
    c->r[6] = 0x14; c->r[31] = 0x08976094u; f_0886E3CC(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x33; c->r[31] = 0x089760A0u; f_0886B68C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089760A8u; f_08978890(c);
    tail_s0_s1(c);
}

/* (fighter): x (+16) by +96 its way (+11), y (+20) by +100 and +100 by +108; once y (+22) is down to its
 * floor (+132) +7 one up, it stands on it, +73 cleared, 0x0887C614 and 0x0886163C (fighter, the step);
 * until then 0x08861848 (s0 kept, 0x20 frame). Two copies. */
static void arc_land_c614_163c_at(Cpu *c, uint32_t step, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[7] = *B(c->r[16] + 11);
    c->r[6] = *W(c->r[16] + 16);
    c->r[5] = *W(c->r[16] + 96);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = c->r[7] != 0 ? c->r[6] + c->r[5] : c->r[6] - c->r[5];
    *W(c->r[16] + 16) = c->r[5];
    c->r[5] = *W(c->r[16] + 20);
    c->r[6] = *W(c->r[16] + 100);
    c->r[7] = *W(c->r[16] + 108);
    c->r[5] += c->r[6];
    *W(c->r[16] + 20) = c->r[5];
    c->r[5] = c->r[6] + c->r[7];
    c->r[6] = (uint32_t)S16(c->r[16] + 22);
    *W(c->r[16] + 100) = c->r[5];
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[6];
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = b[0]; f_08861848(c); frame_s0_out(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    c->r[6] = 0;
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *B(c->r[16] + 73) = 0;
    ARG(0) = 0;
    *H(c->r[16] + 20) = 0;
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0887C614(c);
    ARG(0) = c->r[16];
    c->r[5] = step; c->r[31] = b[2]; f_0886163C(c);
    frame_s0_out(c);
}
SFA_FUNC(0898966C, arc_land_c614_163c_41) {
    static const uint32_t b[3] = { 0x089896D8u, 0x08989704u, 0x08989710u };
    arc_land_c614_163c_at(c, 0x41, b);
}
SFA_FUNC(0898998C, arc_land_c614_163c_11) {
    static const uint32_t b[3] = { 0x089899F8u, 0x08989A24u, 0x08989A30u };
    arc_land_c614_163c_at(c, 0x11, b);
}

void f_08823220(Cpu *c); void f_088679BC(Cpu *c);

/* (round side): the fighter for its +53 (1: 0x092E3EA0, 2: 0x092E4338; any other value is used as the
 * address itself, as the original does) reset for a new round: +356, +451, +374, +373, +424, +412,
 * +336 and +341 cleared, +426, +404 halves and +400, +352 words cleared, +338 its +448, +386 its +450,
 * +420 = 0x90, +340 = 2, and +373 = -1 when its +438 is 4 (leaf). */
SFA_FUNC(0882C6FC, reset_side_fighter) {
    c->r[5] = (uint32_t)S8(ARG(0) + 53);
    c->r[6] = 1;
    ARG(0) = 2;
    if (c->r[5] == c->r[6]) c->r[5] = 0x092E3EA0u;
    else if (c->r[5] == ARG(0)) c->r[5] = 0x092E4338u;
    c->r[6] = 0;
    *B(c->r[5] + 356) = 0;
    *B(c->r[5] + 451) = 0;
    *H(c->r[5] + 426) = 0;
    c->r[7] = 0;
    *B(c->r[5] + 374) = 0;
    *B(c->r[5] + 373) = 0;
    *H(c->r[5] + 404) = 0;
    c->r[7] = (uint32_t)S8(c->r[5] + 448);
    *W(c->r[5] + 400) = 0;
    *W(c->r[5] + 352) = 0;
    c->r[6] = (uint32_t)S8(c->r[5] + 450);
    *B(c->r[5] + 338) = (uint8_t)c->r[7];
    c->r[7] = 0x90;
    *B(c->r[5] + 386) = (uint8_t)c->r[6];
    *H(c->r[5] + 420) = 0x90;
    *H(c->r[5] + 424) = 0;
    *B(c->r[5] + 412) = 0;
    *B(c->r[5] + 336) = 0;
    *B(c->r[5] + 340) = 2;
    ARG(0) = (uint32_t)S8(c->r[5] + 438);
    c->r[6] = 4;
    *B(c->r[5] + 341) = 0;
    if (ARG(0) == c->r[6]) {
        ARG(0) = 0xFFFFFFFFu;
        *B(c->r[5] + 373) = 0xFF;
    }
}

/* (obj): at its first step (+4 clear) +15 and +4 = 1, +12 = -1, +13 = 0x29, +86 = 0xF, +148 cleared and
 * 0x0882196C (obj, the script at 0x08A15F20); at step 1 0x088219B0 while the round's bytes at
 * 0x092E124D and 0x092E125C are clear, 0x08821424 and step 2 once its +75 is set; at step 2 0x08823220
 * (s0 kept, 0x20 frame). */
SFA_FUNC(08852838, steps_5f20_19b0_3220) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1;
    if (ARG(0) == 0) {
        ARG(0) = 1;
        *B(c->r[16] + 15) = 1;
        c->r[5] = 0xFFFFFFFFu;
        *B(c->r[16] + 4) = 1;
        ARG(0) = 0x29;
        *B(c->r[16] + 12) = 0xFF;
        c->r[5] = 0xF;
        *B(c->r[16] + 13) = 0x29;
        *H(c->r[16] + 86) = 0xF;
        *W(c->r[16] + 148) = 0;
        c->r[5] = *W(0x08A15F20u);
        ARG(0) = c->r[16]; c->r[31] = 0x08852890u; f_0882196C(c);
        frame_s0_out(c);
        return;
    }
    int one = ARG(0) == c->r[5];
    c->r[5] = 2;
    if (one) {
        ARG(0) = 0x092E1228u;
        c->r[5] = (uint32_t)S8(ARG(0) + 37);
        ARG(0) = (uint32_t)S8(ARG(0) + 52);
        ARG(0) = c->r[5] | ARG(0);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x088528C4u; f_088219B0(c); }
        ARG(0) = c->r[16]; c->r[31] = 0x088528CCu; f_08821424(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        int none = ARG(0) == 0;
        ARG(0) = 2;
        if (!none) *B(c->r[16] + 4) = 2;
    } else if (ARG(0) == c->r[5]) {
        ARG(0) = c->r[16]; c->r[31] = 0x088528F0u; f_08823220(c);
    }
    frame_s0_out(c);
}

/* (fighter): knocked away: +282, +579, +270 and +373 = 1, +497 = -1, +266, +696, +251 and +252
 * cleared, +543 = 5, its speeds set (+96 0x80000, +100 0x60000, +104 -0x500, +108 -0x4000, +96 and +104
 * turned the other way facing right), +78 = -1, 0x0886163C (fighter, 0x14) and +6 one up (s0 kept, 0x20
 * frame). */
SFA_FUNC(088611D4, knock_away_163c_14) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = 1;
    *B(c->r[16] + 282) = 1;
    *B(c->r[16] + 579) = 1;
    *B(c->r[16] + 270) = 1;
    ARG(0) = 0xFFFFFFFFu;
    *B(c->r[16] + 373) = 1;
    *B(c->r[16] + 497) = 0xFF;
    *B(c->r[16] + 266) = 0;
    c->r[5] = 5;
    *B(c->r[16] + 696) = 0;
    *B(c->r[16] + 543) = 5;
    *B(c->r[16] + 251) = 0;
    *H(c->r[16] + 252) = 0;
    *W(c->r[16] + 96) = 0x80000;
    c->r[5] = 0x60000;
    c->r[6] = 0xFFFFFB00u;
    *W(c->r[16] + 100) = 0x60000;
    *W(c->r[16] + 104) = 0xFFFFFB00u;
    c->r[6] = *B(c->r[16] + 11);
    c->r[5] = 0xFFFFC000u;
    *W(c->r[29] + 20) = c->r[31];
    *W(c->r[16] + 108) = 0xFFFFC000u;
    if (c->r[6] != 0) {
        c->r[5] = *W(c->r[16] + 96);
        c->r[6] = *W(c->r[16] + 104);
        c->r[5] = 0 - c->r[5];
        *W(c->r[16] + 96) = c->r[5];
        c->r[5] = 0 - c->r[6];
        *W(c->r[16] + 104) = c->r[5];
    }
    *B(c->r[16] + 78) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0x14; c->r[31] = 0x08861268u; f_0886163C(c);
    ARG(0) = *B(c->r[16] + 6) + 1u;
    *B(c->r[16] + 6) = (uint8_t)ARG(0);
    frame_s0_out(c);
}

/* (fighter): its partner (+1168) gets +270 = 1 and step 1, 9, 0, 0 (+4..+7), it takes the partner's
 * facing (+11), and goes to step 1, 9, 3, 0 when bits 4..9 of its +760 are 0x110 or 0x088679BC answers
 * 1, else to step 1, 9, 3, 1 (s0..s4 kept, 0x30 frame). */
SFA_FUNC(08862210, partner_step_1_9_by_79bc) {
    c->r[29] -= 0x30;
    c->r[5] = *W(ARG(0) + 1168);
    *W(c->r[29] + 32) = c->r[20];
    c->r[20] = 1;
    *W(c->r[29] + 28) = c->r[19];
    c->r[19] = 1;
    *B(c->r[5] + 270) = 1;
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = 9;
    *B(c->r[5] + 4) = 1;
    *B(c->r[5] + 5) = 9;
    *B(c->r[5] + 6) = 0;
    *B(c->r[5] + 7) = 0;
    c->r[6] = *H(ARG(0) + 760);
    c->r[5] = *B(c->r[5] + 11);
    *W(c->r[29] + 20) = c->r[17];
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
    c->r[6] &= 0x3F0;
    c->r[5] = 0x110;
    c->r[17] = 3;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 36) = c->r[31];
    c->r[16] = ARG(0);
    int last = 1;
    if (c->r[6] != c->r[5]) {
        ARG(0) = c->r[16]; c->r[31] = 0x08862278u; f_088679BC(c);
        last = c->r[2] == c->r[20];
    }
    *B(c->r[16] + 4) = 1;
    *B(c->r[16] + 5) = 9;
    *B(c->r[16] + 6) = 3;
    *B(c->r[16] + 7) = last ? 0 : 1;
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (fighter): +7 one up, +282 and +591 = 1, placed by its side (+337: at 0x160 moving 0x60000 facing
 * right, else at 0x3A0 moving -0x60000 facing left), +104 0, +100 0x3C000, +108 -0x4000, 0x0886163C
 * (fighter, 0x31) and a new object 0x08822EAC (0x27, 0x10) owned by it (+88) and held at +228 (s0 kept,
 * 0x20 frame). */
SFA_FUNC(089C6314, enter_by_side_spawn_27) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1u;
    c->r[6] = 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *B(ARG(0) + 282) = 1;
    c->r[5] = (uint32_t)S8(ARG(0) + 337);
    *B(ARG(0) + 591) = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = 0x3A0;
        *H(c->r[16] + 18) = 0x3A0;
        ARG(0) = 0xFFFA0000u;
        *W(c->r[16] + 96) = 0xFFFA0000u;
        *B(c->r[16] + 11) = 0;
    } else {
        ARG(0) = 0x160;
        *H(c->r[16] + 18) = 0x160;
        ARG(0) = 0x60000;
        c->r[5] = 1;
        *W(c->r[16] + 96) = 0x60000;
        *B(c->r[16] + 11) = 1;
    }
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0x3C000;
    c->r[5] = 0xFFFFC000u;
    *W(c->r[16] + 100) = 0x3C000;
    *W(c->r[16] + 108) = 0xFFFFC000u;
    ARG(0) = c->r[16];
    c->r[5] = 0x31; c->r[31] = 0x089C6398u; f_0886163C(c);
    ARG(0) = 0x27;
    c->r[5] = 0x10; c->r[31] = 0x089C63A4u; f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) *W(ARG(0) + 88) = c->r[16];
    *W(c->r[16] + 228) = ARG(0);
    frame_s0_out(c);
}

void f_0882324C(Cpu *c); void f_088215C4(Cpu *c);

/* (fighter, side): unless its +657 is that side, 0x0880AEA8 (0, the 0xA0 bytes for its +376 at the list
 * for its +337 at 0x092D9E00, 0, +13, 2) and (0, the 0x20 bytes for +376 * 3 + 0x2B in its block's
 * (+416) +132 list, 0, +13 + 2, 3) (s0, s1 kept, 0x30 frame). */
SFA_FUNC(0886FC38, by_657_palettes_aea8_2_3) {
    c->r[29] -= 0x30;
    c->r[6] = *W(ARG(0) + 416);
    *W(c->r[29] + 36) = c->r[17];
    c->r[17] = *W(c->r[6] + 132);
    c->r[5] = (uint32_t)((int32_t)(c->r[5] << 24) >> 24);
    c->r[6] = (uint32_t)S8(ARG(0) + 657);
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 40) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[6] != c->r[5]) {
        ARG(0) = (uint32_t)S8(c->r[16] + 337);
        c->r[6] = 0x092D9E00u;
        c->r[5] = (uint32_t)S8(c->r[16] + 376);
        ARG(0) = (ARG(0) << 2) + c->r[6];
        c->r[6] = c->r[5] << 7;
        ARG(0) = *W(ARG(0));
        c->r[5] = c->r[6] + (c->r[5] << 5);
        c->r[5] = ARG(0) + c->r[5];
        c->r[7] = *B(c->r[16] + 13);
        ARG(0) = 0;
        c->r[6] = 0;
        c->r[8] = 2; c->r[31] = 0x0886FCA4u; f_0880AEA8(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 376);
        c->r[7] = *B(c->r[16] + 13);
        c->r[5] = ARG(0) + ARG(0);
        ARG(0) = (ARG(0) + c->r[5] + 0x2B) & 0xFFFF;
        c->r[5] = c->r[17] + (ARG(0) << 5);
        c->r[7] += 2;
        ARG(0) = 0;
        c->r[6] = 0;
        c->r[8] = 3; c->r[31] = 0x0886FCD8u; f_0880AEA8(c);
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* The grabber (register g) takes the held object (register h): both one up (+0) at step 1, 2 + the
 * grabber's +346, 0, 0 (+4..+7), the grabber's +340 the held one, the held one's +121 flipped, its old
 * owner's (+88) +536 one down (its +228 cleared at zero) and the grabber's owner its new owner, holding
 * it (+228) and +536 one up; the g register ends as that owner (leaf). Two copies. */
static void take_held_at(Cpu *c, int g, int h) {
    c->r[6] = *B(c->r[g]) + 1u;
    c->r[7] = 2;
    *B(c->r[g] + 5) = 2;
    c->r[8] = 1;
    *B(c->r[g]) = (uint8_t)c->r[6];
    *B(c->r[g] + 4) = 1;
    c->r[6] = *B(c->r[g] + 5);
    c->r[9] = (uint32_t)S8(c->r[g] + 346);
    *B(c->r[g] + 6) = 0;
    *B(c->r[g] + 7) = 0;
    c->r[6] += c->r[9];
    *B(c->r[g] + 5) = (uint8_t)c->r[6];
    *W(c->r[g] + 340) = c->r[h];
    c->r[6] = *B(c->r[h]);
    *B(c->r[h] + 4) = 1;
    c->r[6] += 1;
    *B(c->r[h]) = (uint8_t)c->r[6];
    *B(c->r[h] + 5) = 2;
    *B(c->r[h] + 6) = 0;
    *B(c->r[h] + 7) = 0;
    c->r[6] = *B(c->r[h] + 5);
    c->r[7] = (uint32_t)S8(c->r[g] + 346);
    c->r[8] = (uint32_t)S8(c->r[h] + 121);
    c->r[6] += c->r[7];
    *B(c->r[h] + 5) = (uint8_t)c->r[6];
    c->r[6] = c->r[8] ^ 1;
    c->r[7] = *W(c->r[h] + 88);
    *B(c->r[h] + 121) = (uint8_t)c->r[6];
    c->r[6] = c->r[7];
    c->r[7] = *B(c->r[6] + 536) - 1u;
    *B(c->r[6] + 536) = (uint8_t)c->r[7];
    c->r[7] &= 0xFF;
    if (c->r[7] == 0) *W(c->r[6] + 228) = 0;
    c->r[g] = *W(c->r[g] + 88);
    c->r[6] = *B(c->r[g] + 536);
    *W(c->r[g] + 228) = c->r[h];
    c->r[6] += 1;
    *B(c->r[g] + 536) = (uint8_t)c->r[6];
    *W(c->r[h] + 88) = c->r[g];
}
/* (held, grabber). */
SFA_FUNC(08874640, take_held_ba) { take_held_at(c, 5, 4); }
/* (grabber, held). */
SFA_FUNC(088746EC, take_held_ab) { take_held_at(c, 4, 5); }

/* (obj): at step 0 +72 and +4 = 1 and +9 = 3; at step 1, once its owner (+88) has +127 set it takes the
 * owner's look (+28), position (+16, +20), facing (+11), +86, +164 and +148 and 0x088215C4, else step 2;
 * from step 2 0x088231C8 (0x20 frame). */
SFA_FUNC(08882570, follow_owner_127_15c4_31c8) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 4);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] <= 0) {
        int neg = (int32_t)c->r[5] < 0;
        c->r[5] = 1;
        if (neg) { c->r[31] = 0x08882628u; f_088231C8(c); frame_out(c); return; }
        *B(ARG(0) + 72) = 1;
        c->r[6] = 3;
        *B(ARG(0) + 4) = 1;
        *B(ARG(0) + 9) = 3;
        frame_out(c);
        return;
    }
    c->r[5] = (int32_t)c->r[5] < 2;
    if (c->r[5] == 0) { c->r[31] = 0x08882628u; f_088231C8(c); frame_out(c); return; }
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = (uint32_t)S8(c->r[5] + 127);
    int none = c->r[6] == 0;
    c->r[6] = ARG(0);
    if (none) {
        c->r[5] = 2;
        *B(ARG(0) + 4) = 2;
        frame_out(c);
        return;
    }
    *W(c->r[6] + 28) = *W(c->r[5] + 28);
    *W(c->r[6] + 16) = *W(c->r[5] + 16);
    *W(c->r[6] + 20) = *W(c->r[5] + 20);
    *B(c->r[6] + 11) = *B(c->r[5] + 11);
    ARG(0) = *H(c->r[5] + 86);
    *H(c->r[6] + 86) = (uint16_t)ARG(0);
    c->r[7] = *W(c->r[5] + 164);
    ARG(0) = c->r[6];
    *W(c->r[6] + 164) = c->r[7];
    c->r[5] = *W(c->r[5] + 148);
    *W(c->r[6] + 148) = c->r[5]; c->r[31] = 0x08882600u; f_088215C4(c);
    frame_out(c);
}

/* (effect): +1 cleared; while the round (0x08E75910) is at +6 = 2 with +4 set, +1 = 1, +84 the byte at
 * 0x08ACCB10 for the second byte of its owner's (+88) side block (+78, 0x354 bytes at 0x09524AF0) + 0x51
 * when the block's first byte is set, and placed 0x2C right of and 0x14 above the owner; then 0x0882324C
 * once the round's +4 is clear (0x20 frame). */
SFA_FUNC(088D05C8, effect_by_round_side_cb10) {
    c->r[29] -= 0x20;
    c->r[6] = *W(ARG(0) + 88);
    c->r[5] = 0x08E75910u;
    *B(ARG(0) + 1) = 0;
    c->r[9] = *H(c->r[5] + 6);
    c->r[8] = 2;
    *W(c->r[29] + 16) = c->r[31];
    c->r[7] = *H(c->r[5] + 4);
    if (c->r[9] == c->r[8] && c->r[7] != 0) {
        c->r[7] = 1;
        *B(ARG(0) + 1) = 1;
        c->r[7] = (uint32_t)S8(c->r[6] + 78);
        c->r[8] = 0x354;
        { int64_t m = (int64_t)(int32_t)c->r[7] * (int32_t)c->r[8]; c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
        c->r[7] = 0x09524AF0u;
        c->r[8] = c->lo;
        c->r[7] = c->r[8] + c->r[7];
        c->r[8] = (uint32_t)S8(c->r[7]);
        if (c->r[8] != 0) {
            c->r[7] = (uint32_t)S8(c->r[7] + 1);
            c->r[8] = 0x08ACCB10u;
            c->r[7] = *B(c->r[7] + c->r[8]) + 0x51u;
            *H(ARG(0) + 84) = (uint16_t)c->r[7];
        }
        c->r[7] = (uint32_t)S16(c->r[6] + 18) + 0x2C;
        *H(ARG(0) + 18) = (uint16_t)c->r[7];
        c->r[6] = (uint32_t)S16(c->r[6] + 22) - 0x14;
        *H(ARG(0) + 22) = (uint16_t)c->r[6];
        c->r[7] = *H(c->r[5] + 4);
    }
    if (c->r[7] == 0) { c->r[31] = 0x088D0670u; f_0882324C(c); }
    frame_out(c);
}

/* (effect): +4 one up, +1, +9, +72 and +168 = 1, +148 = 0xA, +164, +13, +12, +38, +14 and +82 cleared,
 * +24 = 7, +84 the half for its +78 at 0x08A3CD50, +11 = 2 for +78 = 1 (else 0), at the point pair for
 * +78 at 0x08A3D270 (leaf). */
SFA_FUNC(088D0F88, effect_setup_by_78_cd50) {
    c->r[5] = *B(ARG(0) + 4) + 1u;
    c->r[7] = 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    c->r[5] = 0xA;
    *B(ARG(0) + 1) = 1;
    *W(ARG(0) + 148) = 0xA;
    *W(ARG(0) + 164) = 0;
    c->r[6] = 0;
    *B(ARG(0) + 9) = 1;
    *B(ARG(0) + 13) = 0;
    c->r[5] = 0;
    *B(ARG(0) + 12) = 0;
    *H(ARG(0) + 38) = 0;
    *B(ARG(0) + 14) = 0;
    *B(ARG(0) + 11) = 0;
    c->r[6] = 7;
    c->r[5] = (uint32_t)S8(ARG(0) + 78);
    c->r[7] = 1;
    *H(ARG(0) + 24) = 7;
    c->r[8] = 0x08A3CD50u;
    *B(ARG(0) + 72) = 1;
    c->r[6] = c->r[5] + c->r[5];
    *B(ARG(0) + 168) = 1;
    c->r[6] = (uint32_t)S16(c->r[6] + c->r[8]);
    *B(ARG(0) + 11) = 0;
    *H(ARG(0) + 84) = (uint16_t)c->r[6];
    if (c->r[5] == c->r[7]) {
        c->r[6] = 2;
        *B(ARG(0) + 11) = 2;
    }
    c->r[5] <<= 1;
    c->r[6] = 0x08A3D270u;
    c->r[5] += c->r[5];
    c->r[5] += c->r[6];
    c->r[6] = *H(c->r[5]);
    *H(ARG(0) + 18) = (uint16_t)c->r[6];
    c->r[5] = *H(c->r[5] + 2);
    *H(ARG(0) + 82) = 0;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
}

/* (effect): it animates (+84) every fourth frame (+82): with +76 = 0 through 6..11 (back to 6), with
 * +76 = 1 through 12..17 (back to 12); then 0x088215C4 (0x20 frame). */
SFA_FUNC(088D1468, animate_84_by_76) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] = 1;
    uint32_t top = 0, back = 0;
    if (c->r[5] == 0) { top = 12; back = 6; }
    else if (c->r[5] == c->r[6]) { top = 18; back = 0xC; }
    if (top != 0) {
        c->r[5] = (uint32_t)S16(ARG(0) + 82) + 1;
        c->r[6] = 4;
        c->r[7] = c->r[5] << 16;
        *H(ARG(0) + 82) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
        if (c->r[5] == c->r[6]) {
            c->r[5] = *H(ARG(0) + 84) + 1u;
            c->r[6] = c->r[5] & 0xFFFF;
            *H(ARG(0) + 84) = (uint16_t)c->r[5];
            c->r[5] = (int32_t)c->r[6] < (int32_t)top;
            int under = c->r[5] != 0;
            c->r[5] = back;
            if (!under) *H(ARG(0) + 84) = (uint16_t)back;
            *H(ARG(0) + 82) = 0;
        }
    }
    c->r[31] = 0x088D1518u; f_088215C4(c);
    frame_out(c);
}

/* (fighter): at its first step (+7 clear) +262, +73 and +7 = 1, +644 and +543 = 2, +235 cleared,
 * 0x08837098, +96 0x40000 facing right (else -0x40000) and 0x088616EC (fighter, +194 + 0x1C); later once
 * bit 7 of its +75 is set 0x0886A530 and 0x08864740, until then x (+16) by +96 while +77 is clear and
 * 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(088F4744, start_slide_16ec_1c_or_a530) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = 1;
        *B(c->r[16] + 262) = 1;
        *B(c->r[16] + 73) = 1;
        c->r[5] = 2;
        *B(c->r[16] + 7) = 1;
        *B(c->r[16] + 644) = 2;
        *B(c->r[16] + 543) = 2;
        *B(c->r[16] + 235) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x088F4784u; f_08837098(c);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = c->r[5] != 0 ? 0x40000u : 0xFFFC0000u;
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        *W(c->r[16] + 96) = ARG(0);
        c->r[5] = (c->r[5] + 0x1C) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x088F47ACu; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x088F47C8u; f_0886A530(c);
        ARG(0) = c->r[16]; c->r[31] = 0x088F47D0u; f_08864740(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *W(c->r[16] + 16);
        c->r[5] = *W(c->r[16] + 96);
        ARG(0) += c->r[5];
        *W(c->r[16] + 16) = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x088F47F8u; f_08861848(c);
    frame_s0_out(c);
}

/* (obj): step 2 (+4) once bit 7 of its +75 is set; x (+18) 0x14 (-0x18 for kind +3 = 7) from its
 * owner's (+88) the way it faces (+11), 0x088219B0, and 0x088215C4 on frames where the round's byte at
 * 0x08E7594B + the owner's +337 + its kind is odd, else +1 cleared (s0, s1 kept, 0x20 frame). */
SFA_FUNC(088F5D04, by_owner_x_19b0_blink) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 88);
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = 2;
        *B(c->r[16] + 4) = 2;
    }
    ARG(0) = *B(c->r[16] + 3);
    c->r[5] = 0x14;
    c->r[6] = 7;
    if (ARG(0) == c->r[6]) c->r[5] = 0xFFFFFFE8u;
    c->r[6] = *B(c->r[16] + 11);
    ARG(0) = c->r[5];
    if (c->r[6] != 0) ARG(0) = (uint32_t)((int32_t)((0 - c->r[5]) << 16) >> 16);
    c->r[6] = (uint32_t)S16(c->r[17] + 18);
    c->r[5] = ARG(0);
    c->r[5] = c->r[6] + c->r[5];
    ARG(0) = c->r[16];
    *H(c->r[16] + 18) = (uint16_t)c->r[5]; c->r[31] = 0x088F5D70u; f_088219B0(c);
    c->r[5] = 0x08E70000u;
    ARG(0) = (uint32_t)S8(c->r[17] + 337);
    c->r[5] = (uint32_t)S8(0x08E7594Bu);
    c->r[6] = *B(c->r[16] + 3);
    ARG(0) = c->r[5] + ARG(0);
    ARG(0) = (ARG(0) + c->r[6]) & 1;
    if (ARG(0) == 0) *B(c->r[16] + 1) = 0;
    else { ARG(0) = c->r[16]; c->r[31] = 0x088F5DA0u; f_088215C4(c); }
    tail_s0_s1(c);
}

/* (fighter): 0x08861848; +77 cleared; x (+16) by +96 its way (+11), y (+20) by +100, +96 by +104 and +100
 * by +108, and once y (+22) is down to its floor (+132) +73 cleared, +7 one up, +262 cleared, on the
 * floor and 0x088616EC (fighter, 0x42) (s0 kept, 0x20 frame). Two copies. */
static void after_1848_arc_land_16ec_42_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = b[0]; f_08861848(c);
    c->r[7] = (uint32_t)S8(c->r[16] + 77);
    c->r[6] = *W(c->r[16] + 16);
    c->r[5] = *W(c->r[16] + 96);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    if (c->r[7] != 0) *B(c->r[16] + 77) = 0;
    c->r[7] = *B(c->r[16] + 11);
    c->r[6] = c->r[7] != 0 ? c->r[6] + c->r[5] : c->r[6] - c->r[5];
    *W(c->r[16] + 16) = c->r[6];
    c->r[6] = *W(c->r[16] + 20);
    c->r[7] = *W(c->r[16] + 100);
    c->r[8] = *W(c->r[16] + 104);
    c->r[6] += c->r[7];
    c->r[5] += c->r[8];
    *W(c->r[16] + 20) = c->r[6];
    *W(c->r[16] + 96) = c->r[5];
    c->r[5] = *W(c->r[16] + 108);
    c->r[6] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = c->r[7] + c->r[5];
    *W(c->r[16] + 100) = c->r[5];
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[6];
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *B(c->r[16] + 262) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x42; c->r[31] = b[1]; f_088616EC(c);
    }
    frame_s0_out(c);
}
SFA_FUNC(088FB3A4, after_1848_arc_land_16ec_42) {
    static const uint32_t b[2] = { 0x088FB3B8u, 0x088FB448u };
    after_1848_arc_land_16ec_42_at(c, b);
}
SFA_FUNC(089AE72C, after_1848_arc_land_16ec_42_b) {
    static const uint32_t b[2] = { 0x089AE740u, 0x089AE7D0u };
    after_1848_arc_land_16ec_42_at(c, b);
}

/* (fighter): +7 = 3, +235 = 1, +192 = 2, 0x08863A50, 0x0886CA2C (fighter, +194), then 0x08861674
 * (fighter, +194 + 0x12 (0x18 with +78 set), + 3 more with +193 set), or at +194 = 2 with bit 2 of +290
 * set 0x0886CA2C (fighter, 2) and 0x08861674 (fighter, 0x1E) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08914BF4, step_3_ca2c_1674_by_290_4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 3;
    c->r[5] = 1;
    *B(c->r[16] + 7) = 3;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 2;
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 192) = 2;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08914C28u; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x08914C34u; f_0886CA2C(c);
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = c->r[6] != 0 ? 0x18u : 0x12u;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    c->r[7] = (uint32_t)S8(c->r[16] + 193);
    c->r[6] = ARG(0);
    if (c->r[7] != 0) {
        c->r[6] = (ARG(0) + 3) & 0xFFFF;
        c->r[5] = c->r[6] + c->r[5];
    } else if (c->r[5] != c->r[17]) {
        c->r[5] = c->r[6] + c->r[5];
    } else {
        ARG(0) = *H(c->r[16] + 290) & 4;
        c->r[5] = c->r[6] + c->r[5];
        if (ARG(0) != 0) {
            ARG(0) = c->r[16];
            c->r[5] = 2; c->r[31] = 0x08914C78u; f_0886CA2C(c);
            ARG(0) = c->r[16];
            c->r[5] = 0x1E; c->r[31] = 0x08914C84u; f_08861674(c);
            tail_s0_s1(c);
            return;
        }
    }
    c->r[5] &= 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x08914CA4u; f_08861674(c);
    tail_s0_s1(c);
}

/* (fighter): at its first step (+7 clear) +7 = 1, +696 cleared, +262 = 1, +254 one down with +80 clear,
 * 0x0887C408 (fighter, +337, 0x213 with bit 0 of the byte at 0x08E75930 set, else 0x211) and
 * 0x088616EC (fighter, 0x16); at step 1 once bit 7 of +75 is set +262 cleared and 0x0886469C, until
 * then 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0891B478, start_c408_by_frame_16ec_16) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 1;
    if (c->r[5] == 0) {
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *B(c->r[16] + 696) = 0;
        c->r[6] = (uint32_t)S8(c->r[16] + 80);
        *B(c->r[16] + 262) = 1;
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        if (c->r[6] == 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 254) - 1;
            *B(c->r[16] + 254) = (uint8_t)ARG(0);
        }
        ARG(0) = *B(0x08E75930u) & 1;
        int odd = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (odd) { c->r[6] = 0x213; c->r[31] = 0x0891B4E0u; f_0887C408(c); }
        else { c->r[6] = 0x211; c->r[31] = 0x0891B4F4u; f_0887C408(c); }
        ARG(0) = c->r[16];
        c->r[5] = 0x16; c->r[31] = 0x0891B500u; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    if (c->r[5] == ARG(0)) {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) < 0) {
            *B(c->r[16] + 262) = 0;
            ARG(0) = c->r[16]; c->r[31] = 0x0891B534u; f_0886469C(c);
        } else {
            ARG(0) = c->r[16]; c->r[31] = 0x0891B524u; f_08861848(c);
        }
    }
    frame_s0_out(c);
}

void f_0886D468(Cpu *c); void f_088370D8(Cpu *c); void f_0887D144(Cpu *c); void f_0897B4FC(Cpu *c);

/* (fighter): +656 cleared, +7 one up, +502 = 1, 0x0886D468, 0x088370D8, in the air (+73 = 1), +237
 * cleared, +100 = 0x28000, +108 = -0x4000, its push (+96 0x80000 and +104 -0x4000 facing right, else
 * -0x80000 and 0x4000), 0x0887FD2C (fighter, -0x19, 0x44), 0x0887D144 and 0x088616EC (fighter, +194 +
 * 0x1D) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08922430, leap_fd2c_d144_16ec_1d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 656) = 0;
    ARG(0) += 1;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 502) = 1;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08922464u; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0892246Cu; f_088370D8(c);
    *B(c->r[16] + 73) = 1;
    ARG(0) = 0x30000;
    *B(c->r[16] + 237) = 0;
    c->r[5] = 0x28000;
    *W(c->r[16] + 100) = 0x28000;
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = 0xFFFFC000u;
    *W(c->r[16] + 108) = 0xFFFFC000u;
    if (c->r[5] != 0) {
        c->r[5] = 0x80000;
        *W(c->r[16] + 96) = 0x80000;
        *W(c->r[16] + 104) = 0xFFFFC000u;
    } else {
        ARG(0) = 0xFFF80000u;
        c->r[5] = 0x4000;
        *W(c->r[16] + 96) = 0xFFF80000u;
        *W(c->r[16] + 104) = 0x4000;
    }
    ARG(0) = c->r[16];
    c->r[5] = 0xFFFFFFE7u;
    c->r[6] = 0x44; c->r[31] = 0x089224C0u; f_0887FD2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089224C8u; f_0887D144(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x1D) & 0xFFFF; c->r[31] = 0x089224DCu; f_088616EC(c);
    tail_s0_s1(c);
}

/* (fighter): at +77 = 1, a new object 0x08822EAC (0x3B, 7) with +9 = 3, owned by it (+88, +92), its
 * facing (+11), 0x33 ahead of it and 0x3B above its floor (+132), its +337 (+86) and +164; then +77
 * cleared and +7 one up (s0 kept, 0x20 frame). */
SFA_FUNC(089344C0, by_77_spawn_3b_ahead) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != c->r[6]) { frame_s0_out(c); return; }
    ARG(0) = 0x3B;
    c->r[5] = 7; c->r[31] = 0x089344E8u; f_08822EAC(c);
    c->r[5] = c->r[2];
    ARG(0) = 3;
    if (c->r[5] == 0) { frame_s0_out(c); return; }
    *B(c->r[5] + 9) = 3;
    *W(c->r[5] + 88) = c->r[16];
    *W(c->r[5] + 92) = c->r[16];
    ARG(0) = *B(c->r[16] + 11);
    *B(c->r[5] + 11) = (uint8_t)ARG(0);
    c->r[6] = *B(c->r[16] + 11);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    ARG(0) += c->r[6] != 0 ? 0x33u : 0xFFFFFFCDu;
    *H(c->r[5] + 18) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 132) + 0x3B;
    *H(c->r[5] + 22) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 337);
    *H(c->r[5] + 86) = (uint16_t)ARG(0);
    ARG(0) = *W(c->r[16] + 164);
    *W(c->r[5] + 164) = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 77) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    frame_s0_out(c);
}

/* (obj): two new objects 0x08822EAC (8, 0) owned by it (+88) with its +12 and +14 at its y (+22), one
 * 0x20 right facing 0 (+11, +78 = 0) and one 0x20 left facing 1 (+78 = 1) (s0 kept, 0x20 frame). */
SFA_FUNC(08966658, spawn_8_pair_sides) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 8;
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0; c->r[31] = 0x08966674u; f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) == 0) { frame_s0_out(c); return; }
    c->r[5] = (uint32_t)S8(c->r[16] + 12);
    *B(ARG(0) + 12) = (uint8_t)c->r[5];
    c->r[5] = *B(c->r[16] + 14);
    *B(ARG(0) + 11) = 0;
    *B(ARG(0) + 14) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[16] + 18) + 0x20;
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    *B(ARG(0) + 78) = 0;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    *W(ARG(0) + 88) = c->r[16];
    ARG(0) = 8;
    c->r[5] = 0; c->r[31] = 0x089666BCu; f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) == 0) { frame_s0_out(c); return; }
    c->r[5] = (uint32_t)S8(c->r[16] + 12);
    c->r[6] = 1;
    *B(ARG(0) + 12) = (uint8_t)c->r[5];
    c->r[5] = *B(c->r[16] + 14);
    *B(ARG(0) + 11) = 1;
    *B(ARG(0) + 14) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[16] + 18) - 0x20;
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    *B(ARG(0) + 78) = 1;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    *W(ARG(0) + 88) = c->r[16];
    frame_s0_out(c);
}

/* (fighter): +6 one up, +82 = 0x3C and 0x0886163C (fighter, the step for its +692 from the halves at
 * 0x08A8B762 (0x08A8B76E with bit 7 of +386 set), or with +692 clear for the byte for 0x08821368 & 0xF
 * at 0x08A8B754) (s0 kept, 0x20 frame). */
SFA_FUNC(08966998, step_by_692_b754_163c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 6) + 1u;
    *B(c->r[16] + 6) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 692);
    c->r[5] = 0x3C;
    *W(c->r[29] + 20) = c->r[31];
    *H(c->r[16] + 82) = 0x3C;
    uint32_t ra;
    if (ARG(0) == 0) {
        c->r[31] = 0x089669CCu; f_08821368(c);
        c->r[5] = 0x08A8B754u;
        ARG(0) = (c->r[2] & 0xF) + c->r[5];
        ARG(0) = *B(ARG(0));
        c->r[5] = 0x08A8B764u;
        ARG(0) = ARG(0) + ARG(0) + c->r[5];
        ra = 0x089669FCu;
    } else {
        c->r[5] = (uint32_t)S8(c->r[16] + 386);
        int pos = (int32_t)c->r[5] >= 0;
        ARG(0) += ARG(0);
        c->r[5] = pos ? 0x08A8B764u : 0x08A8B770u;
        ARG(0) += c->r[5];
        ra = pos ? 0x08966A48u : 0x08966A28u;
    }
    c->r[5] = *H(ARG(0) - 2);
    ARG(0) = c->r[16]; c->r[31] = ra; f_0886163C(c);
    frame_s0_out(c);
}

/* (fighter): with bit 7 of its +824 set, +7 = 2, +262 = 1, +696 cleared, the words at 0x08B03FEC..
 * 0x08B03FF4 = 0x11, 0x55, 8, 0x0897B4FC (fighter, 0x11, 0x55, 8) and 0x088616EC (fighter, 0x31); else
 * +262 = 1, +7 one up, +696 cleared, +82 = 4 and 0x088616EC (fighter, 0x15) (s0 kept, 0x20 frame). */
SFA_FUNC(0897E57C, by_338_b4fc_16ec_31_or_15) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[16] + 0x334;
    c->r[5] = (uint32_t)S8(ARG(0) + 4);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] &= 0x80;
    ARG(0) = 1;
    if (c->r[5] != 0) {
        c->r[5] = 2;
        *B(c->r[16] + 7) = 2;
        *B(c->r[16] + 262) = 1;
        *B(c->r[16] + 696) = 0;
        *W(0x08B03FECu) = 0x11;
        *W(0x08B03FF0u) = 0x55;
        *W(0x08B03FF4u) = 8;
        ARG(0) = c->r[16];
        c->r[5] = 0x11;
        c->r[6] = 0x55;
        c->r[7] = 8; c->r[31] = 0x0897E5E8u; f_0897B4FC(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x31; c->r[31] = 0x0897E5F4u; f_088616EC(c);
    } else {
        c->r[5] = *B(c->r[16] + 7);
        *B(c->r[16] + 262) = 1;
        ARG(0) = c->r[5] + 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 4;
        *B(c->r[16] + 696) = 0;
        *H(c->r[16] + 82) = 4;
        ARG(0) = c->r[16];
        c->r[5] = 0x15; c->r[31] = 0x0897E624u; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* (fighter): when 0x08862004 answers, +7 one up, on its floor, +73 cleared, the round's byte at
 * 0x092E124B = 0x1E, 0x0886E3CC (fighter, 0xA, 0x19) and (its opponent (+92), 0xA, 0x19), then with +193
 * clear 0x0886B68C (fighter, 0x1E) and 0x088616EC (fighter, 7), else (0x20) and (0xA); otherwise
 * 0x08861848 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0898D010, by_2004_land_e3cc_b68c_16ec) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); c->r[31] = 0x0898D02Cu; f_08862004(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0898D03Cu; f_08861848(c); tail_s0_s1(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    *H(c->r[16] + 20) = 0;
    c->r[5] = 0x092E1228u;
    *B(c->r[16] + 73) = 0;
    ARG(0) = 0x1E;
    *B(c->r[5] + 35) = 0x1E;
    ARG(0) = c->r[16];
    c->r[5] = 0xA;
    c->r[6] = 0x19; c->r[31] = 0x0898D07Cu; f_0886E3CC(c);
    ARG(0) = c->r[17];
    c->r[5] = 0xA;
    c->r[6] = 0x19; c->r[31] = 0x0898D08Cu; f_0886E3CC(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    int set = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!set) {
        c->r[5] = 0x1E; c->r[31] = 0x0898D0A4u; f_0886B68C(c);
        ARG(0) = c->r[16];
        c->r[5] = 7; c->r[31] = 0x0898D0B0u; f_088616EC(c);
    } else {
        c->r[5] = 0x20; c->r[31] = 0x0898D0C0u; f_0886B68C(c);
        ARG(0) = c->r[16];
        c->r[5] = 0xA; c->r[31] = 0x0898D0CCu; f_088616EC(c);
    }
    tail_s0_s1(c);
}

void f_08861BCC(Cpu *c);

/* (obj): at sub-step 0 (+5) x (+16) by +96 and once within 0x50 either side of its owner's (+88) x
 * (as an unsigned half) +5 = 1, +82 = 8 and 0x0882196C (obj, the script at 0x08A94BB4); at sub-step 1
 * +82 counts down and below zero +5 = 2 and 0x0882196C (obj, the script at 0x08A94BB8) (0x20 frame). */
SFA_FUNC(0898E3B4, approach_owner_scripts_4bb4) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 5);
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] = *W(ARG(0) + 88);
    if ((int32_t)c->r[5] > 0) {
        c->r[6] = (int32_t)c->r[5] < 2;
        if (c->r[6] == 0) { frame_out(c); return; }
        c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
        c->r[7] = c->r[6] << 16;
        *H(ARG(0) + 82) = (uint16_t)c->r[6];
        c->r[6] = (uint32_t)((int32_t)c->r[7] >> 16);
        int keep = (int32_t)c->r[6] >= 0;
        c->r[5] += 1;
        if (keep) { frame_out(c); return; }
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
        c->r[5] = *W(0x08A94BB8u); c->r[31] = 0x0898E470u; f_0882196C(c);
        frame_out(c);
        return;
    }
    c->r[7] = *W(ARG(0) + 16);
    c->r[8] = *W(ARG(0) + 96);
    c->r[7] += c->r[8];
    *W(ARG(0) + 16) = c->r[7];
    c->r[7] = (uint32_t)S16(ARG(0) + 18);
    c->r[6] = (uint32_t)S16(c->r[6] + 18);
    c->r[6] = ((c->r[7] - c->r[6]) + 0x50) & 0xFFFF;
    c->r[6] = (int32_t)c->r[6] < 161;
    int near = c->r[6] != 0;
    c->r[5] += 1;
    if (!near) { frame_out(c); return; }
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[6] = 8;
    *H(ARG(0) + 82) = 8;
    c->r[5] = *W(0x08A94BB4u); c->r[31] = 0x0898E438u; f_0882196C(c);
    frame_out(c);
}

/* (fighter): +82 one down; once below zero +7 one up, in the air (+73 = 1), +282 = 1, 0x0886B144
 * (fighter, +194 * 2 + 0x7F), its speeds set (+96 0x20000, -0x20000 facing right, +104 0, +100 0x60000,
 * +108 -0x5800) and 0x0886163C (fighter, 0x14); until then 0x08861848 and 0x08861BCC (s0 kept, 0x20
 * frame). */
SFA_FUNC(08996ED0, count_82_leap_b144_by_194) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(0) >= 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08996F74u; f_08861848(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08996F7Cu; f_08861BCC(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = *B(c->r[16] + 7);
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) += 1;
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 73) = 1;
    *B(c->r[16] + 282) = 1;
    c->r[5] = (c->r[6] << 1) + 0x7F;
    ARG(0) = c->r[16]; c->r[31] = 0x08996F28u; f_0886B144(c);
    ARG(0) = *B(c->r[16] + 11);
    ARG(0) = ARG(0) != 0 ? 0xFFFE0000u : 0x20000u;
    *W(c->r[16] + 96) = ARG(0);
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0x60000;
    c->r[5] = 0xFFFFA800u;
    *W(c->r[16] + 100) = 0x60000;
    *W(c->r[16] + 108) = 0xFFFFA800u;
    ARG(0) = c->r[16];
    c->r[5] = 0x14; c->r[31] = 0x08996F64u; f_0886163C(c);
    frame_s0_out(c);
}

/* (obj, frames): 1 when its opponent's (+92) script (+296) has +1 set; else walking the opponent's look
 * (+28) the given frames ahead (less its +74, 10-byte frames by their +6 counts, while their +1 has
 * neither bit 6 nor 7 set) to the script entry (+8, 12 bytes each in the opponent's block's (+416) +16
 * list) there, 1 when that has +1 set, else 0 (leaf). */
SFA_FUNC(089B47B4, script_flag_ahead) {
    c->r[6] = (uint32_t)((int32_t)(c->r[5] << 16) >> 16);
    c->r[5] = *W(ARG(0) + 92);
    ARG(0) = *W(c->r[5] + 296);
    c->r[7] = *B(ARG(0) + 1);
    c->r[2] = 1;
    if (c->r[7] != 0) return;
    c->r[9] = c->r[5];
    c->r[7] = *W(c->r[9] + 28);
    c->r[8] = (uint32_t)S8(c->r[9] + 74);
    c->r[5] = ARG(0);
    ARG(0) = c->r[6] - c->r[8];
    c->r[8] = (uint32_t)((int32_t)(ARG(0) << 16) >> 16);
    ARG(0) = (uint32_t)S8(c->r[7] + 1);
    c->r[6] = *W(c->r[9] + 416);
    ARG(0) &= 0xC0;
    for (;;) {
        if (ARG(0) != 0) c->r[8] = 0;
        if ((int32_t)c->r[8] <= 0) break;
        ARG(0) = (uint32_t)S16(c->r[7] + 6);
        c->r[5] = ARG(0) << 3;
        c->r[5] = ARG(0) + c->r[5];
        ARG(0) += c->r[5];
        c->r[7] += ARG(0);
        ARG(0) = *H(c->r[7] + 8);
        c->r[5] = *W(c->r[6] + 16);
        c->r[9] = ARG(0) + ARG(0);
        ARG(0) += c->r[9];
        c->r[9] = *B(c->r[7]);
        ARG(0) <<= 2;
        c->r[5] += ARG(0);
        c->r[8] -= c->r[9];
        ARG(0) = (uint32_t)S8(c->r[7] + 1);
        c->r[8] = (uint32_t)((int32_t)(c->r[8] << 16) >> 16);
        ARG(0) &= 0xC0;
    }
    ARG(0) = *B(c->r[5] + 1);
    if (ARG(0) != 0) return;
    c->r[2] = 0;
}

/* (the tail of a fighter step; a1 the level, s0 the fighter): by the level, 0x088D3A64 (fighter, the
 * step): below 2, with bit 1 of +290 set +7 = 2, +100 0x40000, +108 -0x8000 and 0x1E, else +7 = 6, +828
 * cleared and 8 (9 from a +508 of 48); at 2, +7 = 4 and 0xA (+7 = 3 and 0xB from a +508 of 48); above,
 * 0; then the caller's s0, s1 and ra back and its 0x20 frame gone. */
SFA_FUNC(089C3560, step_tail_by_level_3a64) {
    int32_t n = (int32_t)c->r[5];
    ARG(0) = n < 2;
    int low = ARG(0) != 0;
    ARG(0) = n < 3;
    if (low) {
        ARG(0) = *H(c->r[16] + 290) & 2;
        int set = ARG(0) != 0;
        ARG(0) = 2;
        if (set) {
            *B(c->r[16] + 7) = 2;
            ARG(0) = 0x40000;
            c->r[5] = 0xFFFF8000u;
            *W(c->r[16] + 100) = 0x40000;
            *W(c->r[16] + 108) = 0xFFFF8000u;
            ARG(0) = 0x1E;
        } else {
            c->r[5] = (uint32_t)S16(c->r[16] + 508);
            c->r[5] = (int32_t)c->r[5] < 48;
            int under = c->r[5] != 0;
            ARG(0) = 6;
            *B(c->r[16] + 7) = 6;
            ARG(0) = under ? 8 : 9;
            *W(c->r[16] + 828) = 0;
        }
        c->r[5] = ARG(0);
    } else if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 508);
        ARG(0) = (int32_t)ARG(0) < 48;
        int under = ARG(0) != 0;
        ARG(0) = 3;
        if (under) {
            ARG(0) = 4;
            *B(c->r[16] + 7) = 4;
            ARG(0) = 0xA;
        } else {
            *B(c->r[16] + 7) = 3;
            ARG(0) = 0xB;
        }
        c->r[5] = ARG(0);
    } else {
        c->r[5] = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089C3620u; f_088D3A64(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): +4 one up once bit 7 of its +75 is set; else +82 one up, it rides its owner (+88) at the byte
 * pair (x its way (+11), y) in its +128 list for the owner's look's (+28) +8 entry, 0x088219B0, and
 * 0x088215C4 when +82's low bit matches its +120 (s0 kept, 0x20 frame). */
SFA_FUNC(089CEAC0, ride_owner_by_look_blink) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = *B(c->r[16] + 4) + 1u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        frame_s0_out(c);
        return;
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 82) + 1;
    c->r[6] = *W(c->r[16] + 88);
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = *W(c->r[6] + 28);
    c->r[5] = *W(c->r[16] + 128);
    ARG(0) = *H(ARG(0) + 8);
    c->r[7] = *B(c->r[16] + 11);
    ARG(0) <<= 3;
    c->r[5] += ARG(0);
    ARG(0) = (uint32_t)S8(c->r[5]);
    c->r[5] += 1;
    if (c->r[7] != 0) ARG(0) = (uint32_t)((int32_t)((0 - ARG(0)) << 24) >> 24);
    c->r[7] = (uint32_t)S16(c->r[6] + 18);
    ARG(0) = c->r[7] + ARG(0);
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    c->r[6] = (uint32_t)S16(c->r[6] + 22);
    c->r[5] = (uint32_t)S8(c->r[5]);
    ARG(0) = c->r[16];
    c->r[5] = c->r[6] + c->r[5];
    *H(c->r[16] + 22) = (uint16_t)c->r[5]; c->r[31] = 0x089CEB4Cu; f_088219B0(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82) & 1;
    c->r[5] = *B(c->r[16] + 120);
    if (ARG(0) == c->r[5]) { ARG(0) = c->r[16]; c->r[31] = 0x089CEB68u; f_088215C4(c); }
    frame_s0_out(c);
}

void f_0881A8E0(Cpu *c); void f_0881AB28(Cpu *c); void f_0884AB58(Cpu *c); void f_08849E9C(Cpu *c);
void f_08849F44(Cpu *c); void f_088487E8(Cpu *c); void f_08877258(Cpu *c); void f_088888B4(Cpu *c);

/* One side of the tail below: a fighter at step 0 (+7) goes to 1; else, with the round's flag bit set,
 * 0x0881A8E0 (fighter, slot) when its +155 is set, else 0x0881AB28 (fighter, slot). */
static void round_tail_side(Cpu *c, uint32_t f, uint32_t bit, uint32_t slot, const uint32_t *ra) {
    ARG(0) = *B(f + 7);
    int first = ARG(0) == 0;
    ARG(0) += 1;
    if (first) { *B(f + 7) = (uint8_t)ARG(0); return; }
    ARG(0) = *B(c->r[17] + 123) & bit;
    if (ARG(0) == 0) return;
    c->r[5] = (uint32_t)S8(f + 155);
    ARG(0) = slot;
    int none = c->r[5] == 0;
    c->r[5] = ARG(0);
    ARG(0) = f;
    if (none) { c->r[31] = ra[1]; f_0881AB28(c); }
    else { c->r[31] = ra[0]; f_0881A8E0(c); }
}

/* (the tail of a round step; a0 a count, s0 and s2 the two fighters, s1 the round): the round's +7 the
 * count + 1, then each fighter (s2 by bit 0 of the round's +123 with slot 0x092E8A00, then s0 by bit 2
 * with slot 0x092ECA00) by round_tail_side; then the caller's s0..s2 and ra back and its 0x20 frame
 * gone. */
SFA_FUNC(0881A1F4, round_tail_sides_a8e0_ab28) {
    static const uint32_t ra2[2] = { 0x0881A234u, 0x0881A248u };
    static const uint32_t ra0[2] = { 0x0881A290u, 0x0881A2A4u };
    ARG(0) += 1;
    *B(c->r[17] + 7) = (uint8_t)ARG(0);
    round_tail_side(c, c->r[18], 1, 0x092E8A00u, ra2);
    ARG(0) = *B(c->r[16] + 7);
    int first = ARG(0) == 0;
    ARG(0) += 1;
    if (first) {
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    } else {
        ARG(0) = *B(c->r[17] + 123) & 4;
        int none = ARG(0) == 0;
        ARG(0) = 0x092F0000u;
        if (!none) {
            c->r[5] = (uint32_t)S8(c->r[16] + 155);
            ARG(0) = 0x092ECA00u;
            int off = c->r[5] == 0;
            c->r[5] = ARG(0);
            ARG(0) = c->r[16];
            if (off) { c->r[31] = ra0[1]; f_0881AB28(c); }
            else { c->r[31] = ra0[0]; f_0881A8E0(c); }
        }
    }
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (data, fighter, mode): the round side's 0x354-byte block (bit 0 of the byte at 0x08E75945: 0x09358528
 * set, else 0x0935887C) copied to the data (mode 0, the fighter's +352 taken from its +784 entry's +8) or
 * filled from it (mode 1, the fighter's +338, +386 and +376 from data bytes 1..3); other modes copy the
 * data to the mode value as an address, as the original does (leaf). */
SFA_FUNC(088389A0, side_block_copy_by_mode) {
    c->r[7] = 1;
    if (c->r[6] == 0) {
        c->r[6] = ARG(0);
        ARG(0) = (uint32_t)S8(0x08E75945u) & 1;
        c->r[7] = 0x09358410u;
        ARG(0) = ARG(0) != 0 ? c->r[7] + 0x118 : c->r[7] + 0x46C;
        c->r[7] = *W(c->r[5] + 784);
        c->r[7] = *W(c->r[7] + 8);
        *W(c->r[5] + 352) = c->r[7];
        c->r[5] = 0;
    } else if (c->r[6] != c->r[7]) {
        c->r[5] = 0;
    } else {
        c->r[6] = (uint32_t)S8(0x08E75945u) & 1;
        c->r[7] = 0x09358410u;
        c->r[6] = c->r[6] != 0 ? c->r[7] + 0x118 : c->r[7] + 0x46C;
        c->r[7] = (uint32_t)S8(ARG(0) + 1);
        *B(c->r[5] + 338) = (uint8_t)c->r[7];
        c->r[7] = (uint32_t)S8(ARG(0) + 2);
        *B(c->r[5] + 386) = (uint8_t)c->r[7];
        c->r[7] = (uint32_t)S8(ARG(0) + 3);
        *B(c->r[5] + 376) = (uint8_t)c->r[7];
        c->r[5] = 0;
    }
    do {
        c->r[7] = *B(ARG(0));
        c->r[5] += 1;
        *B(c->r[6]) = (uint8_t)c->r[7];
        ARG(0) += 1;
        c->r[7] = c->r[5] < 0x354u;
        c->r[6] += 1;
    } while (c->r[7] != 0);
}

/* (obj): the five 0x20-byte palettes at 0x08A12E80 loaded by 0x0880AEA8 (2, palette, 0, 0, 1, 2, 0xD and
 * 0xE, 1), then the handler for its +3 at 0x08A12FD4 (s0, s1 kept, 0x30 frame). */
SFA_FUNC(08844A24, palettes_2e80_handler_by_3) {
    static const uint32_t slot[5] = { 0, 1, 2, 0xD, 0xE };
    static const uint32_t ra[5] = { 0x08844A58u, 0x08844A70u, 0x08844A88u, 0x08844AA0u, 0x08844AB8u };
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 36) = c->r[17];
    c->r[17] = 0x08A12E80u;
    *W(c->r[29] + 40) = c->r[31];
    for (int k = 0; k < 5; k++) {
        c->r[5] = c->r[17] + 0x20 * k;
        ARG(0) = 2;
        c->r[6] = 0;
        c->r[7] = slot[k];
        c->r[8] = 1; c->r[31] = ra[k]; f_0880AEA8(c);
    }
    ARG(0) = *B(c->r[16] + 3);
    c->r[5] = 0x08A12FD4u;
    ARG(0) = (ARG(0) << 2) + c->r[5];
    c->r[5] = *W(ARG(0));
    ARG(0) = c->r[16]; c->r[31] = 0x08844AD8u; rt_call_indirect(c, c->r[5]);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* (the tail of a menu step; s0 and s1 two pads, s2 the menu): with the round's byte at 0x092E1254 at 6,
 * the menu's +40 one up, its pending half (+46) written as 0x2000 at 0x09525888 + its +44 * 2 and
 * cleared, +42 and +44 cleared; then 0x0884AB58 (menu, s0, s1, 1), 0x08849E9C (menu, s1) and (menu,
 * s0), 0x08849F44 (menu, s0, s1) and 0x088487E8 (menu, s0, s1); then the caller's s0..s4 and ra back and
 * its 0x40 frame gone. */
SFA_FUNC(0884A9A4, menu_tail_ab58_9e9c_9f44_87e8) {
    c->r[5] = (uint32_t)S8(0x092E1254u);
    ARG(0) = 6;
    int six = c->r[5] == ARG(0);
    ARG(0) = c->r[18];
    if (six) {
        ARG(0) = (uint32_t)S8(c->r[18] + 40) + 1;
        c->r[5] = (uint32_t)S16(c->r[18] + 46);
        *B(c->r[18] + 40) = (uint8_t)ARG(0);
        if (c->r[5] != 0) {
            ARG(0) = (uint32_t)S16(c->r[18] + 44);
            c->r[6] = 0x09525888u;
            ARG(0) = ARG(0) + ARG(0) + c->r[6];
            c->r[5] = 0x2000;
            *H(ARG(0)) = 0x2000;
            *H(c->r[18] + 46) = 0;
        }
        *H(c->r[18] + 42) = 0;
        *H(c->r[18] + 44) = 0;
        ARG(0) = c->r[18];
    }
    c->r[5] = c->r[16];
    c->r[6] = c->r[17];
    c->r[7] = 1; c->r[31] = 0x0884AB00u; f_0884AB58(c);
    ARG(0) = c->r[18];
    c->r[5] = c->r[17]; c->r[31] = 0x0884AB0Cu; f_08849E9C(c);
    ARG(0) = c->r[18];
    c->r[5] = c->r[16]; c->r[31] = 0x0884AB18u; f_08849E9C(c);
    ARG(0) = c->r[18];
    c->r[5] = c->r[16];
    c->r[6] = c->r[17]; c->r[31] = 0x0884AB28u; f_08849F44(c);
    ARG(0) = c->r[18];
    c->r[5] = c->r[16];
    c->r[6] = c->r[17]; c->r[31] = 0x0884AB38u; f_088487E8(c);
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 52);
    c->r[29] += 0x40;
}

/* (fighter): with +373 set, for each of two 0x08877258 (fighter, 0x08A229A0) answers +670 = 8, +669 = 1
 * and 0x08861848; with +373 clear and its +760 set, +670 = 8, +669 = 1 and 0x08861848 once for bits 0..3
 * and once for bits 4..9 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0886B880, by_373_7258_or_760_1848_twice) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        c->r[17] = 0x08A229A0u;
        ARG(0) = c->r[16];
        c->r[5] = c->r[17]; c->r[31] = 0x0886B8F8u; f_08877258(c);
        int none = c->r[2] == 0;
        ARG(0) = c->r[16];
        if (!none) {
            ARG(0) = 8;
            c->r[5] = 1;
            *B(c->r[16] + 670) = 8;
            *B(c->r[16] + 669) = 1;
            ARG(0) = c->r[16]; c->r[31] = 0x0886B918u; f_08861848(c);
            ARG(0) = c->r[16];
        }
        c->r[5] = c->r[17]; c->r[31] = 0x0886B924u; f_08877258(c);
        none = c->r[2] == 0;
        ARG(0) = 8;
        if (!none) {
            c->r[5] = 1;
            *B(c->r[16] + 670) = 8;
            *B(c->r[16] + 669) = 1;
            ARG(0) = c->r[16]; c->r[31] = 0x0886B940u; f_08861848(c);
        }
        tail_s0_s1(c);
        return;
    }
    ARG(0) = *H(c->r[16] + 760);
    c->r[5] = 8;
    if (ARG(0) != 0) {
        c->r[6] = 1;
        *B(c->r[16] + 670) = 8;
        c->r[5] = ARG(0) & 0xF;
        *B(c->r[16] + 669) = 1;
        if (c->r[5] != 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x0886B8C4u; f_08861848(c);
            ARG(0) = *H(c->r[16] + 760);
        }
        ARG(0) &= 0x3F0;
        if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0886B8DCu; f_08861848(c); }
    }
    tail_s0_s1(c);
}

/* (effect): kind 7 (+55), +56 = 0xA, +2 cleared, +136 = 0xD0, at x 0x70 (+6) and y (+10) the half for
 * its +100 at 0x08A2618C, +12 and +24 cleared, +14 = 0xA0 and +26 = 0x10, or with +102 set +14 and x from
 * the halves at 0x08A2619A and 0x08A26194, +26 = 0xF and y 0x38; then 0x088888B4 (0x20 frame). */
SFA_FUNC(088886F8, effect_7_by_100_618c) {
    c->r[29] -= 0x20;
    c->r[5] = 7;
    c->r[6] = 0xA;
    *B(ARG(0) + 55) = 7;
    *B(ARG(0) + 56) = 0xA;
    *B(ARG(0) + 2) = 0;
    c->r[5] = 0xD0;
    c->r[6] = (uint32_t)S16(ARG(0) + 100);
    *B(ARG(0) + 136) = 0xD0;
    c->r[5] = c->r[6] + c->r[6];
    c->r[6] = 0x08A2618Cu;
    c->r[7] = 0x70;
    *H(ARG(0) + 6) = 0x70;
    c->r[6] = (uint32_t)S16(c->r[5] + c->r[6]);
    *H(ARG(0) + 12) = 0;
    *H(ARG(0) + 10) = (uint16_t)c->r[6];
    c->r[6] = 0xA0;
    *H(ARG(0) + 24) = 0;
    *H(ARG(0) + 14) = 0xA0;
    c->r[6] = (uint32_t)S16(ARG(0) + 102);
    c->r[7] = 0x10;
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 26) = 0x10;
    if (c->r[6] != 0) {
        c->r[6] = (uint32_t)S16(c->r[5] + 0x08A2619Au);
        c->r[7] = 0xF;
        *H(ARG(0) + 14) = (uint16_t)c->r[6];
        c->r[6] = 0x08A26194u;
        *H(ARG(0) + 26) = 0xF;
        c->r[5] = (uint32_t)S16(c->r[5] + c->r[6]);
        c->r[6] = 0x38;
        *H(ARG(0) + 6) = (uint16_t)c->r[5];
        *H(ARG(0) + 10) = 0x38;
    }
    c->r[31] = 0x088887A0u; f_088888B4(c);
    frame_out(c);
}

void f_08821A64(Cpu *c); void f_089CCEC0(Cpu *c);

/* (obj): +9, +14 and +11 cleared, +4 one up, +12 = -1, +24 = 7, +13 = 0x11, at x 0x140 and y the half for
 * its kind (+3) at 0x08A3C472 (less 21 entries below kind 27, 27 from there), +86 = 0x12, +148 = 3, +164
 * cleared and 0x0880AEA8 (0, the word at 0x092D9E48 + 0x200, 0, 0x11, 0x14) (0x30 frame). */
SFA_FUNC(088C3E68, setup_by_kind_c472_aea8) {
    c->r[29] -= 0x30;
    c->r[5] = *B(ARG(0) + 4);
    *B(ARG(0) + 9) = 0;
    c->r[5] += 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    c->r[5] = 0xFFFFFFFFu;
    *B(ARG(0) + 14) = 0;
    c->r[6] = 7;
    *B(ARG(0) + 12) = 0xFF;
    *H(ARG(0) + 24) = 7;
    *B(ARG(0) + 11) = 0;
    c->r[5] = 0x11;
    c->r[6] = *B(ARG(0) + 3);
    c->r[7] = 0x140;
    *B(ARG(0) + 13) = 0x11;
    *H(ARG(0) + 18) = 0x140;
    c->r[7] = 0x08A3C472u;
    c->r[5] = c->r[6] + c->r[6];
    c->r[6] = (int32_t)c->r[6] < 27;
    *W(c->r[29] + 32) = c->r[31];
    c->r[5] += c->r[7];
    c->r[5] = (uint32_t)S16(c->r[5] + (c->r[6] != 0 ? 0xFFFFFFD6u : 0xFFFFFFCAu));
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    c->r[5] = 0x12;
    c->r[6] = 3;
    *H(ARG(0) + 86) = 0x12;
    *W(ARG(0) + 148) = 3;
    *W(ARG(0) + 164) = 0;
    ARG(0) = 0x092D9E00u;
    c->r[5] = *W(ARG(0) + 72) + 0x200;
    ARG(0) = 0;
    c->r[6] = 0;
    c->r[7] = 0x11;
    c->r[8] = 0x14; c->r[31] = 0x088C3F10u; f_0880AEA8(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (obj): +4 = 1, +38 and +15 cleared; with its +3 set, +121 cleared, +9 = 1, +24 = 7, +72 = 1, its owner's
 * (+88) +86, +164 = 1 and the owner's +148, 0x08821A64 (obj, the owner's block's (+416) script for the
 * byte at 0x08A3D348 for its +338), 0x088215C4 and with the owner's +338 at 0x29 0x089CCEC0 (s0, s1 kept,
 * 0x20 frame). */
SFA_FUNC(088D2758, setup_by_owner_338_1a64) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 4) = 1;
    *H(c->r[16] + 38) = 0;
    c->r[5] = *B(c->r[16] + 3);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    *B(c->r[16] + 15) = 0;
    if (c->r[5] == 0) { tail_s0_s1(c); return; }
    c->r[17] = *W(c->r[16] + 88);
    *B(c->r[16] + 121) = 0;
    c->r[5] = 7;
    *B(c->r[16] + 9) = 1;
    c->r[6] = 1;
    *H(c->r[16] + 24) = 7;
    *B(c->r[16] + 72) = 1;
    c->r[5] = *H(c->r[17] + 86);
    *H(c->r[16] + 86) = (uint16_t)c->r[5];
    c->r[5] = *W(c->r[17] + 148);
    *W(c->r[16] + 164) = ARG(0);
    *W(c->r[16] + 148) = c->r[5];
    ARG(0) = (uint32_t)S8(c->r[17] + 338);
    c->r[5] = 0x08A3D348u;
    ARG(0) += c->r[5];
    c->r[5] = *W(c->r[17] + 416);
    ARG(0) = *B(ARG(0));
    c->r[5] = *W(c->r[5]);
    ARG(0) <<= 2;
    ARG(0) = c->r[5] + ARG(0);
    c->r[5] = *W(ARG(0));
    ARG(0) = c->r[16]; c->r[31] = 0x088D27E4u; f_08821A64(c);
    ARG(0) = c->r[16]; c->r[31] = 0x088D27ECu; f_088215C4(c);
    ARG(0) = (uint32_t)S8(c->r[17] + 338);
    c->r[5] = 0x29;
    if (ARG(0) == c->r[5]) { ARG(0) = c->r[16]; c->r[31] = 0x088D2804u; f_089CCEC0(c); }
    tail_s0_s1(c);
}

/* (effect, index, halves): kind 5 (+55), at the halves index and index + 1 (+6, +10), +24 and +12 cleared,
 * +14 and +26 the next two halves, +56 = 1, +136 = 0xC0, the bytes +36..+39 and +48..+51 cleared and
 * +42..+45 = 0xFF, 0x80, 0x40, 0x60 (leaf). */
SFA_FUNC(088EA1CC, effect_5_by_halves) {
    c->r[7] = 5;
    c->r[8] = c->r[5] + c->r[5];
    *B(ARG(0) + 55) = 5;
    c->r[7] = *H(c->r[6] + c->r[8]);
    c->r[5] += 1;
    c->r[8] = c->r[5] + c->r[5];
    *H(ARG(0) + 6) = (uint16_t)c->r[7];
    c->r[7] = *H(c->r[6] + c->r[8]);
    *H(ARG(0) + 24) = 0;
    c->r[5] += 1;
    *H(ARG(0) + 10) = (uint16_t)c->r[7];
    c->r[7] = c->r[5] + c->r[5];
    *H(ARG(0) + 12) = 0;
    c->r[7] = c->r[6] + c->r[7];
    c->r[5] += 1;
    c->r[7] = *H(c->r[7]);
    c->r[5] += c->r[5];
    *H(ARG(0) + 14) = (uint16_t)c->r[7];
    c->r[5] = *H(c->r[6] + c->r[5]);
    c->r[6] = 1;
    *H(ARG(0) + 26) = (uint16_t)c->r[5];
    *B(ARG(0) + 56) = 1;
    *B(ARG(0) + 136) = 0xC0;
    static const uint8_t mid[4] = { 0xFF, 0x80, 0x40, 0x60 };
    for (int k = 0; k < 4; k++) {
        *B(ARG(0) + 36 + k) = 0;
        *B(ARG(0) + 42 + k) = mid[k];
        *B(ARG(0) + 48 + k) = 0;
    }
    c->r[5] = 0x60;
}

/* (fighter): it bobs on its floor (+132) by the half at 0x08A45530 for bits 1..3 of its +77; at +76 = 2
 * +237 and +76 cleared, 0x0886E294 and +573 the byte at 0x08A45538 for its answer (for +194 with +81
 * clear); at +76 = 1 +76 cleared and 0x0887FD2C (fighter, -0x18, 0x1C) (s0 kept, 0x20 frame). */
SFA_FUNC(088F4140, bob_by_77_e294_fd2c_by_76) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = (uint32_t)S16(ARG(0) + 132);
    c->r[5] &= 0xE;
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> 1);
    c->r[7] = 0x08A40000u;
    *H(ARG(0) + 22) = (uint16_t)c->r[6];
    c->r[5] += c->r[5];
    c->r[7] = 0x08A45530u;
    c->r[6] = (uint32_t)S16(ARG(0) + 22);
    c->r[5] = (uint32_t)S16(c->r[5] + c->r[7]);
    c->r[7] = (uint32_t)S8(ARG(0) + 76);
    c->r[5] = c->r[6] + c->r[5];
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    c->r[5] = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[7] == c->r[5]) {
        *B(c->r[16] + 237) = 0;
        *B(c->r[16] + 76) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x088F41A0u; f_0886E294(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = c->r[2];
        if (c->r[5] == 0) ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 0x08A45538u;
        ARG(0) = (uint32_t)S8(ARG(0) + c->r[5]);
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    c->r[5] = 1;
    if (ARG(0) == c->r[5]) {
        *B(c->r[16] + 76) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0xFFFFFFE8u;
        c->r[6] = 0x1C; c->r[31] = 0x088F41E8u; f_0887FD2C(c);
    }
    frame_s0_out(c);
}

/* (fighter): +262 and +7 = 1, 0x0886CA2C (fighter, 6), 0x08837098, +108 and a push from the pair for its
 * +194 at 0x08A49730, +96 (halved when bit 7 of +78 is set) pushed further its way (by facing when
 * still), +824 = 3 and 0x088616EC (fighter, 0x12) (s0 kept, 0x20 frame). */
SFA_FUNC(088F8864, start_push_by_194_9730_16ec_12) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 7) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 6; c->r[31] = 0x088F888Cu; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x088F8894u; f_08837098(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194) << 3;
    c->r[5] = 0x08A49730u;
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
    c->r[5] = c->r[16] + 0x334;
    *B(c->r[5] + 4) = 3;
    ARG(0) = c->r[16];
    c->r[5] = 0x12; c->r[31] = 0x088F8914u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): 0x0886CA2C (fighter, 3); when 0x0886AE04 (fighter, 0x5E) answers, it faces right (+11)
 * when (with +373 set) it is past 0xC0 right of 0x08821330's answer, or (with +373 clear and bits 0..1 of
 * +362 set) bit 1 is set, and +7 = 2, +82 = 0xC and 0x088616EC (fighter, 3); else +7 one up and
 * 0x088616EC (fighter, 0x30) (s0 kept, 0x20 frame). */
SFA_FUNC(08912CC4, ca2c_3_by_ae04_face_16ec_3_or_30) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 3; c->r[31] = 0x08912CDCu; f_0886CA2C(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x5E; c->r[31] = 0x08912CE8u; f_0886AE04(c);
    if (c->r[2] == 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x30; c->r[31] = 0x08912D08u; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08912D20u; f_08821330(c);
        ARG(0) = (uint32_t)S16(c->r[2] + 18);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) += 0xC0;
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        int past = ARG(0) != 0;
        ARG(0) = 1;
        *B(c->r[16] + 11) = past ? 1 : 0;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        c->r[5] = ARG(0) & 3;
        ARG(0) &= 2;
        if (c->r[5] != 0) {
            int clear = ARG(0) == 0;
            ARG(0) = 1;
            *B(c->r[16] + 11) = clear ? 0 : 1;
        }
    }
    ARG(0) = 2;
    c->r[5] = 0xC;
    *B(c->r[16] + 7) = 2;
    *H(c->r[16] + 82) = 0xC;
    ARG(0) = c->r[16];
    c->r[5] = 3; c->r[31] = 0x08912D84u; f_088616EC(c);
    frame_s0_out(c);
}
