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
void f_088054F0(Cpu *c); void f_0880A6CC(Cpu *c); void f_0880ABD4(Cpu *c); void f_0880B6CC(Cpu *c);
void f_08813770(Cpu *c); void f_08814384(Cpu *c); void f_08818CB8(Cpu *c); void f_08818CD8(Cpu *c);
void f_08819CFC(Cpu *c); void f_08821330(Cpu *c); void f_0882134C(Cpu *c); void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c); void f_08821AA8(Cpu *c); void f_08821F9C(Cpu *c); void f_088370D8(Cpu *c);
void f_08837690(Cpu *c); void f_088379B8(Cpu *c); void f_0886163C(Cpu *c); void f_088616EC(Cpu *c);
void f_08861848(Cpu *c); void f_08862004(Cpu *c); void f_0886469C(Cpu *c); void f_0886D468(Cpu *c);
void f_0886DDCC(Cpu *c); void f_0886E3CC(Cpu *c); void f_0887C408(Cpu *c); void f_0887C614(Cpu *c);
void f_0887D144(Cpu *c); void f_08887AFC(Cpu *c); void f_088B4A90(Cpu *c); void f_088B4AB4(Cpu *c);
void f_088D2B5C(Cpu *c); void f_088D2E54(Cpu *c); void f_088D3850(Cpu *c); void f_088D5664(Cpu *c);
void f_088D6688(Cpu *c); void f_088D67C4(Cpu *c); void f_088D68C8(Cpu *c); void f_088F4140(Cpu *c);
void f_0891A8BC(Cpu *c); void f_0891B0B4(Cpu *c); void f_0891D8D8(Cpu *c); void f_0892E3FC(Cpu *c);
void f_08932B24(Cpu *c); void f_089455BC(Cpu *c); void f_0894CAB4(Cpu *c); void f_08954750(Cpu *c);
void f_08956840(Cpu *c); void f_08956880(Cpu *c); void f_0897FD20(Cpu *c); void f_08982494(Cpu *c);
void f_0898DA68(Cpu *c); void f_0898DBB8(Cpu *c); void f_089A105C(Cpu *c); void f_089A254C(Cpu *c);
void f_089A2938(Cpu *c); void f_089A84DC(Cpu *c); void f_089B29CC(Cpu *c); void f_089B7E18(Cpu *c);
void f_089C5B90(Cpu *c); void f_089CF024(Cpu *c); void f_089D8C40(Cpu *c); void f_089D97C0(Cpu *c);
void f_089DA5DC(Cpu *c); void f_089DBF60(Cpu *c); void f_089DC0A8(Cpu *c); void f_089F3470(Cpu *c);

/* (fighter): 0x08861848; once the owner is gone the state (+7) on, +73 set and move 0x22 + +194
 * (0x088616EC), else 0x088F4140. */
SFA_FUNC(088F40D8, gone_move22) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x088F40ECu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) += 1;
        c->r[6] = 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] += 0x22;
        *B(c->r[16] + 73) = (uint8_t)c->r[6];
        c->r[5] &= 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x088F4120u; f_088616EC(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x088F4130u; f_088F4140(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): at +77 2 it is cleared and 0x0891D8D8; at +77 3 it is cleared and move 0x32, else
 * 0x08861848. */
SFA_FUNC(08918510, on77_d8d8_move32) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == c->r[6]) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x08918538u; f_0891D8D8(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 3;
    if (ARG(0) == c->r[5]) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0x32; c->r[31] = 0x08918558u; f_0886163C(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x08918568u; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* The state (+7) on with a launch (x speed sp, pull pl, y speed / +108 cleared; mirrored when
 * facing left, +11 clear), then fn. */
static void launch_by_facing(Cpu *c, uint32_t sp, uint32_t pl, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1;
    c->r[6] = sp;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = pl;
    *W(ARG(0) + 96) = c->r[6];
    *W(ARG(0) + 104) = c->r[5];
    *W(ARG(0) + 108) = 0;
    c->r[5] = *B(ARG(0) + 11);
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 100) = 0;
    if (c->r[5] == 0) {
        c->r[5] = *W(ARG(0) + 96);
        c->r[6] = *W(ARG(0) + 104);
        c->r[5] = 0 - c->r[5];
        *W(ARG(0) + 96) = c->r[5];
        c->r[5] = 0 - c->r[6];
        *W(ARG(0) + 104) = c->r[5];
    }
    c->r[31] = back; fn(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): launched at 0x40000 / 0xA000, then 0x0891A8BC. */
SFA_FUNC(0891A85C, launch_4_a) { launch_by_facing(c, 0x40000u, 0xA000, f_0891A8BC, 0x0891A8B0u); }

/* (obj): launched at 0x30000 / 0x2000, then 0x0891B0B4. */
SFA_FUNC(0891B054, launch_3_2) { launch_by_facing(c, 0x30000u, 0x2000, f_0891B0B4, 0x0891B0A8u); }

/* (obj): once the owner is gone state 10 (+7), pull -0xA000 and +104 / +96 cleared; else 0x089455BC
 * while rising (+100 >= 0) and 0x08861848. */
SFA_FUNC(08945804, gone_state10) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = 0xA;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0xFFFF6000u;
        *W(c->r[16] + 108) = ARG(0);
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 96) = 0;
    } else {
        ARG(0) = *W(c->r[16] + 100);
        if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x08945850u; f_089455BC(c); }
        ARG(0) = c->r[16]; c->r[31] = 0x08945858u; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x08956880; above its floor 0x08956840, else y at the floor, +262 / +73 / +20 cleared,
 * 0x0887C614 and 0x0886469C. */
SFA_FUNC(08955944, fall_to_floor_c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08955958u; f_08956880(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08955974u; f_08956840(c); }
    else {
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = 0;
        *B(c->r[16] + 262) = 0;
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 20) = (uint16_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x08955998u; f_0887C614(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089559A0u; f_0886469C(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): when its +78 matches the parent's (+88) +10: the state (+5) on, unless kind (+3) 15
 * 0x0886E3CC (obj, 6, 4) and 0x08982494, then +9 cleared. */
SFA_FUNC(0898298C, match_parent_10) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 88);
    c->r[5] = (uint32_t)S8(c->r[16] + 78);
    c->r[6] = *B(ARG(0) + 10);
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] == c->r[6]) {
        c->r[5] = *B(c->r[16] + 5);
        c->r[6] = *B(c->r[16] + 3);
        c->r[5] += 1;
        *B(c->r[16] + 5) = (uint8_t)c->r[5];
        c->r[5] = 0xF;
        int k15 = c->r[6] == c->r[5];
        c->r[5] = 6;
        if (!k15) {
            c->r[6] = 4; c->r[31] = 0x089829D4u; f_0886E3CC(c);
            ARG(0) = c->r[16]; c->r[31] = 0x089829DCu; f_08982494(c);
        }
        *B(c->r[16] + 9) = 0;
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x0898DBB8; once the owner is gone 0x0898DA68, else moved and drawn on odd frames
 * (0x08E75910's +59 + +66). */
SFA_FUNC(0898D9F8, dbb8_odd_frames) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0898DA0Cu; f_0898DBB8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
    int gone = ARG(0) != 0;
    ARG(0) = 0x08E70000u;
    if (gone) { ARG(0) = c->r[16]; c->r[31] = 0x0898DA24u; f_0898DA68(c); }
    else {
        ARG(0) += 0x5910;
        c->r[5] = (uint32_t)S8(ARG(0) + 59);
        ARG(0) = (uint32_t)S8(ARG(0) + 66);
        ARG(0) = (c->r[5] + ARG(0)) & 1;
        if (ARG(0) != 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x0898DA50u; f_088219B0(c);
            ARG(0) = c->r[16]; c->r[31] = 0x0898DA58u; f_088215C4(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; once the owner is gone the state (+7) on, 0x089A254C, +73 set and move
 * 0x27 + +194; else 0x089A105C. */
SFA_FUNC(089A0FF0, gone_move27) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089A1004u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[31] = 0x089A1030u; f_089A254C(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 1;
        *B(c->r[16] + 73) = (uint8_t)c->r[5];
        c->r[5] = (ARG(0) + 0x27) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x089A104Cu; f_088616EC(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x089A1018u; f_089A105C(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x089A2938, or once the owner is gone state 2 (+7), +78 counted on to at most 3 and
 * move 0x25. */
SFA_FUNC(089A2A18, gone_count78_move25) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x089A2A74u; f_089A2938(c); }
    else {
        c->r[5] = (uint32_t)S8(ARG(0) + 78) + 1;
        c->r[6] = 2;
        *B(ARG(0) + 7) = (uint8_t)c->r[6];
        c->r[6] = c->r[5] << 24;
        *B(ARG(0) + 78) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[6] >> 24);
        c->r[5] = (int32_t)c->r[5] < 3;
        int under = c->r[5] != 0;
        c->r[5] = 3;
        if (!under) *B(ARG(0) + 78) = (uint8_t)c->r[5];
        c->r[5] = 0x25; c->r[31] = 0x089A2A60u; f_0886163C(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* 0x08862004, then once falling (+100 negative) the state (+7) on, +100 cleared, pull pl, move 0x14
 * and 0x0886DDCC; else 0x089A84DC. */
static void fall_move14(Cpu *c, uint32_t pl, int order, uint32_t b0, uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b0; f_08862004(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        if (order) {
            c->r[5] = pl;
            ARG(0) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *W(c->r[16] + 100) = 0;
            *W(c->r[16] + 108) = c->r[5];
        } else {
            *W(c->r[16] + 100) = 0;
            ARG(0) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = pl;
            *W(c->r[16] + 108) = ARG(0);
        }
        ARG(0) = c->r[16];
        c->r[5] = 0x14; c->r[31] = b1; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[31] = b2; f_0886DDCC(c);
    } else { ARG(0) = c->r[16]; c->r[31] = b3; f_089A84DC(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): falling turns to move 0x14 with pull -0x8000. */
SFA_FUNC(089A76D4, fall_move14_a) { fall_move14(c, 0xFFFF8000u, 1, 0x089A76E8u, 0x089A7718u, 0x089A7720u, 0x089A7730u); }

/* (fighter): falling turns to move 0x14 with pull -0x10000. */
SFA_FUNC(089A79AC, fall_move14_b) { fall_move14(c, 0xFFFF0000u, 0, 0x089A79C0u, 0x089A79F0u, 0x089A79F8u, 0x089A7A08u); }

/* (fighter): 0x089B29CC; once falling the state (+7) on, motion cleared and pull -0x7000; then
 * 0x08861848 while +77 is clear. */
SFA_FUNC(089B15EC, fall_step7_7000) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089B1600u; f_089B29CC(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        *W(c->r[16] + 100) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0xFFFF9000u;
        *W(c->r[16] + 96) = 0;
        *W(c->r[16] + 108) = ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089B1640u; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter, effect): +235 / +820 set, 0x088D2E54 (fighter, 0x2A), 0x089B7E18 (fighter, effect),
 * then the effect's +112 -1, step 2 (+4) and +5 cleared. */
SFA_FUNC(089B616C, effect_start_2a) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    ARG(0) = 1;
    *B(c->r[17] + 235) = (uint8_t)ARG(0);
    *W(c->r[17] + 820) = ARG(0);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = c->r[5];
    ARG(0) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0x2A; c->r[31] = 0x089B619Cu; f_088D2E54(c);
    ARG(0) = c->r[17];
    c->r[5] = c->r[16]; c->r[31] = 0x089B61A8u; f_089B7E18(c);
    ARG(0) = 0xFFFFFFFFu;
    c->r[5] = 2;
    *H(c->r[16] + 112) = (uint16_t)ARG(0);
    *B(c->r[16] + 4) = (uint8_t)c->r[5];
    *B(c->r[16] + 5) = 0;
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (_, fighter): the fighter's box (+714..720) from +728..734, 0x088D3850, +127 cleared, +123 -1 and
 * voice 0x20 (0x0887C408 by +337). */
SFA_FUNC(089B64A0, box_reset_voice20) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = c->r[5];
    ARG(0) = (uint32_t)S16(c->r[16] + 728);
    c->r[5] = (uint32_t)S16(c->r[16] + 730);
    *H(c->r[16] + 714) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 732);
    *H(c->r[16] + 716) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[16] + 734);
    *H(c->r[16] + 718) = (uint16_t)ARG(0);
    *H(c->r[16] + 720) = (uint16_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089B64D8u; f_088D3850(c);
    *B(c->r[16] + 127) = 0;
    ARG(0) = 0xFFFFFFFFu;
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    *B(c->r[16] + 123) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[6] = 0x20; c->r[31] = 0x089B64F4u; f_0887C408(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x089C5B90, then placed mirrored across its parent's (+88) partner (+92) x, at the
 * parent's y. */
SFA_FUNC(089C5B30, mirror_on_parent) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[18] = *W(c->r[17] + 92);
    c->r[31] = 0x089C5B54u; f_089C5B90(c);
    ARG(0) = (uint32_t)S16(c->r[17] + 18);
    c->r[5] = (uint32_t)S16(c->r[18] + 18);
    ARG(0) = (uint32_t)(int32_t)(int16_t)(ARG(0) - c->r[5]);
    ARG(0) = c->r[5] - ARG(0);
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[17] + 22);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* x (+16) moved by the speed (+96), 0x089CF024, then without +78 the state (+5) on and 0x089D8C40
 * (obj, look), else 0x08821AA8. */
static void move_cf024_look(Cpu *c, uint32_t look, uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 16);
    c->r[6] = *W(c->r[16] + 96);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += c->r[6];
    *W(c->r[16] + 16) = c->r[5];
    c->r[31] = b1; f_089CF024(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    if (ARG(0) == 0) {
        c->r[5] = *B(c->r[16] + 5);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 5) = (uint8_t)c->r[5];
        c->r[5] = look; c->r[31] = b2; f_089D8C40(c);
    } else { ARG(0) = c->r[16]; c->r[31] = b3; f_08821AA8(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): moved, then look 0x1A. */
SFA_FUNC(089CFB80, move_look_1a) { move_cf024_look(c, 0x1A, 0x089CFBA4u, 0x089CFBC8u, 0x089CFBD8u); }

/* (obj): moved, then look 0x18. */
SFA_FUNC(089D01F0, move_look_18_a) { move_cf024_look(c, 0x18, 0x089D0214u, 0x089D0238u, 0x089D0248u); }

/* (obj): moved, then look 0x1F. */
SFA_FUNC(089D0720, move_look_1f) { move_cf024_look(c, 0x1F, 0x089D0744u, 0x089D0768u, 0x089D0778u); }

/* (obj): moved, then look 0x18 (a second kind). */
SFA_FUNC(089D09AC, move_look_18_b) { move_cf024_look(c, 0x18, 0x089D09D0u, 0x089D09F4u, 0x089D0A04u); }

/* (): the save screen's endless loop on 0x09523C60 (+0 / +1 cleared first): 0x08818CB8, its page
 * handler (+0 into 0x08A077D0), the shared passes, 0x08818CD8, the end of frame and the wait for the
 * next frame. It never returns. */
SFA_FUNC(0881749C, save_screen_loop) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = 0x09523C60u;
    *B(c->r[16]) = 0;
    *B(c->r[16] + 1) = 0;
    *W(c->r[29] + 20) = c->r[31];
    for (;;) {
        c->r[31] = 0x088174C0u; f_08818CB8(c);
        ARG(0) = (uint32_t)S8(c->r[16]);
        c->r[5] = 0x08A077D0u;
        ARG(0) <<= 2;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        ARG(0) = c->r[16];
        c->r[31] = 0x088174E0u; rt_call_indirect(c, c->r[5]);
        c->r[31] = 0x088174E8u; f_08887AFC(c);
        c->r[31] = 0x088174F0u; f_08837690(c);
        c->r[31] = 0x088174F8u; f_088D2B5C(c);
        c->r[31] = 0x08817500u; f_08818CD8(c);
        c->r[31] = 0x08817508u; f_0880B6CC(c);
        ARG(0) = 1; c->r[31] = 0x08817510u; f_088054F0(c);
    }
}

/* (screen): its page handler (+6, table at 0x08A122C8); unless the page (+8) became 20, the shared
 * passes and the end of frame. */
SFA_FUNC(0883A754, screen_page_frame_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *H(c->r[16] + 6) << 2;
    c->r[6] = 0x08A122C8u;
    ARG(0) += c->r[6];
    c->r[6] = *W(ARG(0));
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16];
    c->r[31] = 0x0883A784u; rt_call_indirect(c, c->r[6]);
    ARG(0) = *H(c->r[16] + 8);
    c->r[5] = 0x14;
    if (ARG(0) != c->r[5]) {
        c->r[31] = 0x0883A79Cu; f_08837690(c);
        c->r[31] = 0x0883A7A4u; f_088379B8(c);
        c->r[31] = 0x0883A7ACu; f_08819CFC(c);
        c->r[31] = 0x0883A7B4u; f_08887AFC(c);
        c->r[31] = 0x0883A7BCu; f_0880B6CC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): on sub-page bit 0x200 (0x08E75910's +10) it starts (+5 on, +96 from +74, +100 from +28),
 * 0x088B4AB4 and 0x088B4A90. */
SFA_FUNC(088B49FC, start_on_200) {
    c->r[29] -= 0x20;
    c->r[5] = 0x08E75910u;
    c->r[5] = *H(c->r[5] + 10);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (c->r[5] & 0xFF00) & 0x200;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = (uint32_t)S8(c->r[16] + 74);
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = *W(c->r[16] + 28);
        *W(c->r[16] + 96) = c->r[5];
        *W(c->r[16] + 100) = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x088B4A4Cu; f_088B4AB4(c);
        ARG(0) = c->r[16]; c->r[31] = 0x088B4A54u; f_088B4A90(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (state, round): 0x08813770 and 0x08814384, the state at page 6 with its fields cleared, the
 * round's +55 / +56 cleared, 0x08821F9C and 0x0880ABD4. */
SFA_FUNC(088D1E08, state_page6) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    c->r[16] = c->r[5];
    *W(c->r[29] + 4) = c->r[17];
    *W(c->r[29] + 8) = c->r[31];
    c->r[17] = ARG(0);
    c->r[31] = 0x088D1E24u; f_08813770(c);
    c->r[31] = 0x088D1E2Cu; f_08814384(c);
    ARG(0) = 6;
    *H(c->r[17] + 4) = (uint16_t)ARG(0);
    *H(c->r[17] + 22) = 0;
    *H(c->r[17] + 20) = 0;
    *H(c->r[17] + 18) = 0;
    *H(c->r[17] + 16) = 0;
    *H(c->r[17] + 10) = 0;
    *H(c->r[17] + 8) = 0;
    *H(c->r[17] + 6) = 0;
    *B(c->r[16] + 55) = 0;
    *H(c->r[16] + 56) = 0;
    c->r[31] = 0x088D1E5Cu; f_08821F9C(c);
    c->r[31] = 0x088D1E64u; f_0880ABD4(c);
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[31] = *W(c->r[29] + 8);
    c->r[29] += 0x10;
}

/* (tail, s0 the link screen): its counter (+0) on, its message (0x08A3EA04 by +42 + +43, at 0x30, 4)
 * drawn and 0x088D68C8; s0..s3 and ra restored from the 0x40 frame. */
SFA_FUNC(088DA4EC, link_message_tail) {
    ARG(0) = *H(c->r[16]) + 1;
    *H(c->r[16]) = (uint16_t)ARG(0);
    ARG(0) = *B(c->r[16] + 42);
    c->r[5] = *B(c->r[16] + 43);
    c->r[6] = 0x08A40000u;
    ARG(0) = (ARG(0) + c->r[5]) << 2;
    c->r[5] = 0x08A3EA04u;
    ARG(0) = *W(ARG(0) + c->r[5]);
    c->r[5] = 2; c->r[6] = 0x30; c->r[7] = 4; c->r[8] = 9;
    c->r[31] = 0x088DA658u; f_0880A6CC(c);
    ARG(0) = c->r[16]; c->r[31] = 0x088DA660u; f_088D68C8(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[19] = *W(c->r[29] + 44);
    c->r[31] = *W(c->r[29] + 48);
    c->r[29] += 0x40;
}

/* (link): a 228-byte message cleared (0x089F3470) on the stack, filled (0x088D67C4) and sent
 * (0x088D6688 (0, msg)); 0x0882134C (+50 + +55) and 0x088D5664 three times. */
SFA_FUNC(088E57F0, link_send_message) {
    c->r[29] -= 0x100;
    *W(c->r[29] + 244) = c->r[16];
    *W(c->r[29] + 248) = c->r[17];
    c->r[16] = ARG(0);
    c->r[17] = c->r[29] + 0x10;
    ARG(0) = c->r[17];
    c->r[5] = 0;
    *W(c->r[29] + 252) = c->r[31];
    c->r[6] = 0xE4; c->r[31] = 0x088E5818u; f_089F3470(c);
    ARG(0) = c->r[16];
    c->r[5] = c->r[17]; c->r[31] = 0x088E5824u; f_088D67C4(c);
    ARG(0) = 0;
    c->r[5] = c->r[17]; c->r[31] = 0x088E5830u; f_088D6688(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 50);
    c->r[5] = *B(c->r[16] + 55);
    ARG(0) += c->r[5]; c->r[31] = 0x088E5840u; f_0882134C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x088E5848u; f_088D5664(c);
    ARG(0) = c->r[16]; c->r[31] = 0x088E5850u; f_088D5664(c);
    ARG(0) = c->r[16]; c->r[31] = 0x088E5858u; f_088D5664(c);
    c->r[16] = *W(c->r[29] + 244);
    c->r[17] = *W(c->r[29] + 248);
    c->r[31] = *W(c->r[29] + 252);
    c->r[29] += 0x100;
}

/* (fighter): the countdown (+82); at 0 +824 set to 0xFF; then 0x0892E3FC and its +196 handler
 * (table at 0x08A6BEB4). */
SFA_FUNC(0892CD4C, countdown_824_table) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    int zero = ARG(0) == 0;
    ARG(0) = 0xFF;
    if (zero) *W(c->r[16] + 824) = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x0892CD84u; f_0892E3FC(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 196);
    c->r[5] = 0x08A6BEB4u;
    ARG(0) <<= 2;
    ARG(0) += c->r[5];
    c->r[5] = *W(ARG(0));
    ARG(0) = c->r[16];
    c->r[31] = 0x0892CDA4u; rt_call_indirect(c, c->r[5]);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* 0x08932B24; at or below the floor the state (+7) on at the floor, +73 cleared, 0x0887C614 and
 * the move; else 0x08861848. */
static void b24_land_move(Cpu *c, uint32_t move, uint32_t b0, uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b0; f_08932B24(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 7);
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[5] + 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[31] = b1; f_0887C614(c);
        ARG(0) = c->r[16];
        c->r[5] = move; c->r[31] = b2; f_088616EC(c);
    } else { ARG(0) = c->r[16]; c->r[31] = b3; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): lands into move 5. */
SFA_FUNC(08932624, b24_land_move5) { b24_land_move(c, 5, 0x08932638u, 0x08932668u, 0x08932674u, 0x08932684u); }

/* (fighter): 0x08932B24; falling within 80 of the floor the state (+7) on and move 7, else
 * 0x08861848. */
SFA_FUNC(08932914, b24_near_move7) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08932928u; f_08932B24(c);
    ARG(0) = *W(c->r[16] + 100);
    int go = 0;
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) += 0x50;
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        go = ARG(0) == 0;
    }
    if (go) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 7; c->r[31] = 0x08932964u; f_088616EC(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x08932974u; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): lands into move 8. */
SFA_FUNC(08932984, b24_land_move8) { b24_land_move(c, 8, 0x08932998u, 0x089329C8u, 0x089329D4u, 0x089329E4u); }

/* (fighter): 0x0894CAB4; once y (+22) reaches 138 below the floor the state (+7) on, 0x0887C614
 * and move 0x3C, else 0x08861848. */
SFA_FUNC(0894A7C0, cab4_sink_move3c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0894A7D4u; f_0894CAB4(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (uint32_t)S16(c->r[16] + 132) + 0x8A;
    ARG(0) &= 0xFFFF;
    c->r[5] &= 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) == 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[31] = 0x0894A814u; f_0887C614(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x3C; c->r[31] = 0x0894A820u; f_088616EC(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x0894A7FCu; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the state (+7) on, +0x337 50, 0x0886D468, 0x088370D8, 0x0887D144, +104 -0x6000,
 * 0x08954750 and move 0x29 + +194. */
SFA_FUNC(08954414, step7_move29) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[5] = 0x32;
    ARG(0) = c->r[16] + 0x334;
    *B(ARG(0) + 3) = (uint8_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08954444u; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0895444Cu; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08954454u; f_0887D144(c);
    ARG(0) = 0xFFFFA000u;
    *W(c->r[16] + 104) = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x08954464u; f_08954750(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x29) & 0xFFFF;
    c->r[31] = 0x08954478u; f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0897FD20; within 16..368 right of the nearest (0x08821330) the state (+7) on and
 * move 0x40, else 0x08861848. */
SFA_FUNC(0897AB40, near_move40) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0897AB54u; f_0897FD20(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0897AB5Cu; f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    c->r[5] = (uint32_t)S16(c->r[2] + 18);
    ARG(0) = ((ARG(0) - c->r[5]) - 16) & 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < 353;
    if (ARG(0) != 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x40; c->r[31] = 0x0897ABA0u; f_0886163C(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x0897AB84u; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): moved, then look 0x18. */
SFA_FUNC(089D0F54, move_look_18_c) { move_cf024_look(c, 0x18, 0x089D0F78u, 0x089D0F9Cu, 0x089D0FACu); }

/* (obj): moved; without +78 the state (+5) on, +123 -1 and 0x089D97C0 (obj, 7, +138). */
SFA_FUNC(089D3B6C, move_step5_97c0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 16);
    c->r[6] = *W(c->r[16] + 96);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += c->r[6];
    *W(c->r[16] + 16) = c->r[5];
    c->r[31] = 0x089D3B90u; f_089CF024(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = 0xFFFFFFFFu;
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        c->r[6] = (uint32_t)S8(c->r[16] + 138);
        *B(c->r[16] + 123) = (uint8_t)c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = 7; c->r[31] = 0x089D3BC0u; f_089D97C0(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): moved, then look 0. */
SFA_FUNC(089D3D24, move_look_0_a) { move_cf024_look(c, 0, 0x089D3D48u, 0x089D3D6Cu, 0x089D3D7Cu); }

/* (obj): moved, then look 0. */
SFA_FUNC(089D3E6C, move_look_0_b) { move_cf024_look(c, 0, 0x089D3E90u, 0x089D3EB4u, 0x089D3EC4u); }

/* (obj): moved, then look 0. */
SFA_FUNC(089D5204, move_look_0_c) { move_cf024_look(c, 0, 0x089D5228u, 0x089D524Cu, 0x089D525Cu); }

/* (obj): moved, then look 0. */
SFA_FUNC(089D5B04, move_look_0_d) { move_cf024_look(c, 0, 0x089D5B28u, 0x089D5B4Cu, 0x089D5B5Cu); }

/* (obj, arg): the state (+4) on, 0x089DBF60, 0x089DC0A8 (obj, 0), +82 7 / +83 0 and 0x089DA5DC
 * (obj, arg). */
SFA_FUNC(089D9EB8, step4_bf60_a5dc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[17];
    ARG(0) += 1;
    c->r[17] = c->r[5];
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089D9EE4u; f_089DBF60(c);
    ARG(0) = c->r[16];
    c->r[5] = 0; c->r[31] = 0x089D9EF0u; f_089DC0A8(c);
    ARG(0) = 7;
    c->r[5] = c->r[16] + 0x52;
    *B(c->r[5]) = (uint8_t)ARG(0);
    *B(c->r[5] + 1) = 0;
    ARG(0) = c->r[16];
    c->r[5] = c->r[17]; c->r[31] = 0x089D9F0Cu; f_089DA5DC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}
