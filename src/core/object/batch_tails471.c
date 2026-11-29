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

void f_0880A6CC(Cpu *c); void f_08873BF0(Cpu *c); void f_0890DA50(Cpu *c); void f_0890DAC8(Cpu *c);
void f_088219B0(Cpu *c); void f_08821424(Cpu *c); void f_0886AAE8(Cpu *c); void f_08861848(Cpu *c);
void f_0886A6D4(Cpu *c);

static void a6cc_at(Cpu *c, uint32_t s, uint32_t a1, uint32_t x, uint32_t y, uint32_t layer, uint32_t ra) {
    ARG(0) = s;
    c->r[5] = a1;
    c->r[6] = x;
    c->r[7] = y;
    c->r[8] = layer;
    c->r[31] = ra; f_0880A6CC(c);
}

/* (tail, s5 and s6 two texts, s2 the cursor, s0 a row offset, fp the half list): s5 at (0x68, 0xB8),
 * s6 at (0x68, 0xC8) lit (layer 0xB) with the cursor at 0xB, then for each of seven halves from fp + s0
 * of at least 15 its text from 0x08A37B44 at (0xB0, 0x18 + 0x10 a row), all by 0x0880A6CC; then the
 * caller's s0..s7, fp and ra back and its 0x50 frame gone. */
SFA_FUNC(088B77F8, draw_list_7b44_tail) {
    a6cc_at(c, c->r[21], 1, 0x68, 0xB8, 0xA, 0x088B7810u);
    ARG(0) = 0xB;
    int lit = c->r[18] == ARG(0);
    a6cc_at(c, c->r[22], 1, 0x68, 0xC8, lit ? 0xB : 0xA, lit ? 0x088B7834u : 0x088B7854u);
    c->r[30] += c->r[16];
    c->r[17] = 0x08A37B44u;
    c->r[16] = 0;
    ARG(0) = *H(c->r[30]);
    for (;;) {
        c->r[5] = (int32_t)ARG(0) < 15;
        c->r[30] += 2;
        if (c->r[5] == 0) {
            c->r[7] = (c->r[16] << 4) + 0x18;
            a6cc_at(c, *W((ARG(0) << 2) + c->r[17]), 1, 0xB0, c->r[7], 0xB, 0x088B7898u);
        }
        c->r[16] = (c->r[16] + 1) & 0xFF;
        ARG(0) = (int32_t)c->r[16] < 7;
        if (ARG(0) == 0) break;
        ARG(0) = *H(c->r[30]);
    }
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 36 + 4 * k);
    c->r[30] = *W(c->r[29] + 68);
    c->r[31] = *W(c->r[29] + 72);
    c->r[29] += 0x50;
}

/* (tail, s0 the menu, s1 the cursor, s5 and s6 two texts, s7 a word list): s5 at (0x6C, 0x70), s6 at
 * (0x6C, 0x88) lit (layer 0xB) with the cursor at 3, the menu's +88 entry of s7 at (0xDC, 0x40) and its
 * +510 entry of 0x08A37A80 at (0xDC, 0x58), all by 0x0880A6CC; then the caller's s0..s7 and ra back and
 * its 0x50 frame gone. */
SFA_FUNC(088B7A04, draw_menu_values_7a80_tail) {
    a6cc_at(c, c->r[21], 1, 0x6C, 0x70, 0xA, 0x088B7A1Cu);
    ARG(0) = 3;
    int lit = c->r[17] == ARG(0);
    a6cc_at(c, c->r[22], 1, 0x6C, 0x88, lit ? 0xB : 0xA, lit ? 0x088B7A40u : 0x088B7A68u);
    ARG(0) = (uint32_t)S16(c->r[16] + 88) << 2;
    c->r[22] = *W(ARG(0) + c->r[23]);
    a6cc_at(c, c->r[22], 1, 0xDC, 0x40, 0xB, 0x088B7A90u);
    ARG(0) = *W(((uint32_t)*B(c->r[16] + 510) << 2) + 0x08A37A80u);
    c->r[5] = 0x08A37A80u;
    a6cc_at(c, ARG(0), 1, 0xDC, 0x58, 0xB, 0x088B7ABCu);
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 64);
    c->r[29] += 0x50;
}

/* (fighter, target, slot): with the target on the ground (+73), not busy (+135) and no pause (+14 of
 * 0x092E1228), and its +256 entry with any of its first three bytes set and a fourth (n), the hit check
 * 0x08873BF0 (fighter, target, the fighter's +224 row for the slot (0x20 bytes), the target's +220 box n
 * (8 bytes)) and on a hit 0x0886AAE8 (fighter, target, that row) with r2 = 1; else r2 = 0 (s0..s2 kept,
 * 0x20 frame). */
SFA_FUNC(088D32F4, grab_check_3bf0_aae8) {
    c->r[29] -= 0x20;
    c->r[7] = (uint32_t)S8(c->r[5] + 73);
    c->r[8] = (uint32_t)S8(0x092E1228u + 14);
    c->r[9] = (uint32_t)S8(c->r[5] + 135);
    c->r[7] = c->r[8] | c->r[7];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[7] |= c->r[9];
    c->r[17] = ARG(0);
    c->r[16] = c->r[5];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[18] = c->r[6];
    int ok = c->r[7] == 0;
    if (ok) {
        ARG(0) = *W(c->r[16] + 256);
        c->r[5] = *B(ARG(0));
        if (c->r[5] == 0) c->r[5] = *B(ARG(0) + 1);
        if (c->r[5] == 0) c->r[5] = *B(ARG(0) + 2);
        ok = c->r[5] != 0;
        if (ok) { ARG(0) = *B(ARG(0) + 3); ok = ARG(0) != 0; }
    }
    if (ok) {
        c->r[5] = *W(c->r[17] + 224);
        c->r[7] = *W(c->r[16] + 220);
        ARG(0) <<= 2;
        c->r[18] <<= 5;
        ARG(0) += ARG(0);
        c->r[18] = c->r[5] + c->r[18];
        c->r[7] += ARG(0);
        ARG(0) = c->r[17];
        c->r[5] = c->r[16];
        c->r[6] = c->r[18]; c->r[31] = 0x088D3394u; f_08873BF0(c);
        int hit = c->r[2] != 0;
        ARG(0) = c->r[17];
        if (hit) {
            c->r[5] = c->r[16];
            c->r[6] = c->r[18]; c->r[31] = 0x088D33A8u; f_0886AAE8(c);
            c->r[2] = 1;
        } else {
            c->r[2] = 0;
        }
    } else {
        c->r[2] = 0;
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* Two copies: the fighter (a0): until bit 7 of +75 is set 0x08861848; then with 0x0886A6D4 (fighter, 0x5A, or 0x5C with
 * +193 set) failing +7 = 2 and the move 1; else +7 = 3, it faces right and turns when +373 is set and it
 * is left of the layer 0x092E88A0's x + 0xC0, or by bit 1 of +364, and the move +193 + 4 (s0 kept, 0x20
 * frame). */
static void special_5a_5c_turn_364_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; c->r[31] = b[0]; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = S8(c->r[16] + 193) != 0 ? 0x5C : 0x5A;
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886A6D4(c);
    if (c->r[2] == 0) {
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16];
        c->r[5] = 1; c->r[31] = b[2]; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    *B(c->r[16] + 7) = 3;
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 11) = 0;
    int turn;
    if (ARG(0) != 0) {
        c->r[5] = (uint32_t)S16(0x092E88A0u + 18) + 0xC0;
        turn = (int32_t)S16(c->r[16] + 18) < (int32_t)c->r[5];
    } else {
        turn = (*H(c->r[16] + 364) & 2) != 0;
    }
    if (turn) *B(c->r[16] + 11) = (uint8_t)(*B(c->r[16] + 11) ^ 1);
    c->r[5] = ((uint32_t)S8(c->r[16] + 193) + 4) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = b[3]; f_088616EC(c);
    frame_s0_out(c);
}

/* (obj): at its first step (+5) once 0x0890DA50 holds it bounces off the floor (+5 one up, y the floor
 * +132, side speed 0x2000 its way by bit 0 of +3 against +11, up 0x1C000 with -0x1800 pull) and runs
 * 0x088219B0; at step 1 once 0x0890DA50 holds +5 one up, y the floor and 0x0890DAC8 (obj, bit 0 of +3 +
 * 0x18), and 0x088219B0; then 0x08821424 (s0 kept, 0x20 frame). */
SFA_FUNC(0890D7DC, bounce_floor_da50) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1;
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0890D800u; f_0890DA50(c);
        if (c->r[2] != 0) {
            ARG(0) = *B(c->r[16] + 3) & 1;
            *W(c->r[16] + 96) = 0x2000;
            c->r[5] = ARG(0) ^ *B(c->r[16] + 11);
            ARG(0) = *B(c->r[16] + 5);
            if (c->r[5] != 0) {
                c->r[5] = 0 - *W(c->r[16] + 96);
                *W(c->r[16] + 96) = c->r[5];
            }
            ARG(0) += 1;
            c->r[5] = (uint32_t)S16(c->r[16] + 132);
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
            ARG(0) = 0x1C000;
            c->r[5] = 0xFFFFE800u;
            *W(c->r[16] + 100) = 0x1C000;
            *W(c->r[16] + 108) = 0xFFFFE800u;
        }
        ARG(0) = c->r[16]; c->r[31] = 0x0890D860u; f_088219B0(c);
    } else if (ARG(0) == c->r[5]) {
        ARG(0) = c->r[16]; c->r[31] = 0x0890D878u; f_0890DA50(c);
        if (c->r[2] != 0) {
            ARG(0) = *B(c->r[16] + 5) + 1;
            c->r[5] = (uint32_t)S16(c->r[16] + 132);
            c->r[6] = *B(c->r[16] + 3);
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
            c->r[5] = (c->r[6] & 1) + 0x18;
            ARG(0) = c->r[16]; c->r[31] = 0x0890D8A8u; f_0890DAC8(c);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x0890D8B0u; f_088219B0(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0890D8B8u; f_08821424(c);
    frame_s0_out(c);
}

/* |a| < lim on halves, the way the code does it (the negation also kept to a half). */
static uint32_t half_abs_below(uint32_t d, int32_t lim) {
    d = (uint32_t)(int32_t)(int16_t)d;
    if ((int32_t)d < 0) d = (uint32_t)(int32_t)(int16_t)(0 - d);
    return (int32_t)d < lim;
}

/* (fighter): until bit 7 of +75 is set 0x08861848; then with the opponent (+92) within 160 across and
 * 96 up and +537 clear +7 one up and the move 0x1B; else +7 = 3, +656 = 0x1F, +573 = 8 and the move
 * 0x1C (0x20 frame). */
SFA_FUNC(08922D20, grab_if_near_1b_1c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] >= 0) {
        c->r[31] = 0x08922DFCu; f_08861848(c);
        frame_out(c);
        return;
    }
    c->r[6] = *W(ARG(0) + 92);
    c->r[7] = (uint32_t)S16(c->r[6] + 18);
    c->r[5] = half_abs_below((uint32_t)S16(ARG(0) + 18) - c->r[7], 161);
    int near = 0;
    if (c->r[5] != 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 537);
        if (c->r[5] == 0) {
            c->r[6] = (uint32_t)S16(c->r[6] + 22);
            c->r[5] = half_abs_below((uint32_t)S16(ARG(0) + 22) - c->r[6], 97);
            near = c->r[5] != 0;
        }
    }
    if (near) {
        c->r[6] = *B(ARG(0) + 7) + 1;
        c->r[5] = 0x1B;
        *B(ARG(0) + 7) = (uint8_t)c->r[6];
        c->r[31] = 0x08922DE8u; f_088616EC(c);
        frame_out(c);
        return;
    }
    c->r[6] = 0x1F;
    *B(ARG(0) + 7) = 3;
    c->r[5] = 8;
    *B(ARG(0) + 656) = 0x1F;
    *B(ARG(0) + 573) = 8;
    c->r[5] = 0x1C; c->r[31] = 0x08922DCCu; f_088616EC(c);
    frame_out(c);
}

void f_0886D678(Cpu *c); void f_0886B6A8(Cpu *c); void f_0886E294(Cpu *c); void f_08961448(Cpu *c);
void f_08863114(Cpu *c); void f_0886CA2C(Cpu *c); void f_08861674(Cpu *c); void f_0887E560(Cpu *c);
void f_0886B68C(Cpu *c); void f_0886B144(Cpu *c); void f_0887C408(Cpu *c); void f_08822EAC(Cpu *c);
void f_0886E3CC(Cpu *c); void f_0887DD30(Cpu *c); void f_0886DDCC(Cpu *c);

/* (fighter): on the ground (+192 clear, +696 cleared) the step +7 handler from 0x08A6DA6C (0x08A6DA7C
 * with +193 set); in the air +696 = 1 and at step 0 +235 and +7 = 1, 0x08863114, 0x0886CA2C (fighter,
 * +194) and the move +194 + 0xC (3 more with +193 set) by 0x08861674, later 0x0886D678 (s0 kept, 0x20
 * frame). */
SFA_FUNC(0892F898, step_by_192_da6c_or_air) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 192);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = *B(c->r[16] + 7);
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
        *B(c->r[16] + 696) = 0;
        ARG(0) <<= 2;
        uint32_t list = c->r[5] != 0 ? 0x08A6DA7Cu : 0x08A6DA6Cu;
        c->r[5] = *W(ARG(0) + list);
        ARG(0) = c->r[16];
        c->r[31] = list == 0x08A6DA7Cu ? 0x0892F8FCu : 0x0892F8DCu; rt_call_indirect(c, c->r[5]);
        frame_s0_out(c);
        return;
    }
    c->r[5] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 696) = 1;
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0892F978u; f_0886D678(c);
        frame_s0_out(c);
        return;
    }
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 7) = 1;
    ARG(0) = c->r[16]; c->r[31] = 0x0892F924u; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x0892F930u; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    if (c->r[5] != 0) ARG(0) = (uint32_t)(int32_t)(int16_t)(ARG(0) + 3);
    c->r[5] = (uint32_t)(int32_t)(int16_t)(ARG(0) + 0xC) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x0892F968u; f_08861674(c);
    frame_s0_out(c);
}

/* (fighter): while +77 is clear 0x08861848; at 0xF (cleared) the shake (+35 of 0x092E1228 = +194 * 8 +
 * 0x3C), 0x0887E560, 0x08861848, 0x0886B6A8 (fighter, 0x5C) and 0x0886B68C (fighter, 0x5E); else +7 =
 * 0xC, +73 = 1, +77 cleared, the opponent's (+92) +568 and +698 = 1, 0x0886B144 (fighter, 0x5F) and the
 * jump (0x48000 its way, up 0x90000 with -0x8800 pull) (s0 kept, 0x20 frame). */
SFA_FUNC(089458CC, hit_77_f_or_jump_5f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0xF;
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089458F0u; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    int f = ARG(0) == c->r[5];
    ARG(0) = 0xC;
    if (f) {
        ARG(0) = ((uint32_t)S8(c->r[16] + 194) << 3) + 0x3C;
        c->r[5] = 0x092E1228u;
        *B(c->r[16] + 77) = 0;
        *B(c->r[5] + 35) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x08945924u; f_0887E560(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0894592Cu; f_08861848(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x5C; c->r[31] = 0x08945938u; f_0886B6A8(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x5E; c->r[31] = 0x08945944u; f_0886B68C(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = 1;
    *B(c->r[16] + 7) = 0xC;
    *B(c->r[16] + 73) = 1;
    ARG(0) = *W(c->r[16] + 92);
    *B(c->r[16] + 77) = 0;
    *B(ARG(0) + 568) = 1;
    *B(ARG(0) + 698) = 1;
    ARG(0) = c->r[16];
    c->r[5] = 0x5F; c->r[31] = 0x08945974u; f_0886B144(c);
    *W(c->r[16] + 100) = 0x90000;
    *W(c->r[16] + 108) = 0xFFFF7800u;
    c->r[5] = *B(c->r[16] + 11);
    *W(c->r[16] + 104) = 0;
    ARG(0) = c->r[5] != 0 ? 0x48000 : 0xFFFB8000u;
    *W(c->r[16] + 96) = ARG(0);
    frame_s0_out(c);
}

/* (fighter, target): 0x0887C408 (fighter, +337, 0x20D); the target's +630 and +632 from the side's
 * (+194) byte pair at 0x08A7910C; with the fighter's +828 clear the target gets +628 = 9, +629 and +639
 * = 0x3C and a new object 0x08822EAC (0x17, 0) for both (+92 the target, +88 the fighter, which sets
 * +828 = 1); else the target's +639 drops by 10 to no less than 9 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0894AE00, mark_target_910c_spawn_17) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    c->r[16] = c->r[5];
    c->r[5] = (uint32_t)S8(c->r[17] + 337);
    *W(c->r[29] + 24) = c->r[31];
    c->r[6] = 0x20D; c->r[31] = 0x0894AE24u; f_0887C408(c);
    *H(c->r[16] + 632) = 0;
    c->r[5] = 0x08A7910Cu;
    ARG(0) = ((uint32_t)S8(c->r[17] + 194) << 1) + c->r[5];
    *B(c->r[16] + 630) = *B(ARG(0));
    ARG(0) = ((uint32_t)S8(c->r[17] + 194) << 1) + c->r[5];
    ARG(0) = (uint32_t)S8(ARG(0) + 1);
    *H(c->r[16] + 632) = (uint16_t)ARG(0);
    ARG(0) = *W(c->r[17] + 828);
    int held = ARG(0) != 0;
    ARG(0) = 9;
    if (!held) {
        c->r[5] = 0x3C;
        *B(c->r[16] + 628) = 9;
        *B(c->r[16] + 629) = 0x3C;
        *B(c->r[16] + 639) = 0x3C;
        ARG(0) = 0x17;
        c->r[5] = 0; c->r[31] = 0x0894AE88u; f_08822EAC(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            *W(ARG(0) + 92) = c->r[16];
            *W(ARG(0) + 88) = c->r[17];
            ARG(0) = 1;
            *W(c->r[17] + 828) = 1;
        }
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 639) - 10;
        c->r[5] = ARG(0) << 24;
        *B(c->r[16] + 639) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 24);
        ARG(0) = (int32_t)ARG(0) < 9;
        int low = ARG(0) != 0;
        ARG(0) = 9;
        if (low) *B(c->r[16] + 639) = 9;
    }
    tail_s0_s1(c);
}

/* (fighter): 0x08861848; with +77 clear +198 and +237 cleared, +7 one up and the row picked by
 * 0x0886E294 (or by the side +194 * 2 with +81 clear): +199 and +573 its two bytes at 0x08A791CC and the
 * speeds +96 / +104 (turned when facing left), +100 and +108 its four words at 0x08A791D4, with +824
 * cleared (s0 kept, 0x20 frame). */
SFA_FUNC(0894B898, launch_by_row_91d4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x0894B8ACu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) { frame_s0_out(c); return; }
    *B(c->r[16] + 198) = 0;
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *B(c->r[16] + 237) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x0894B8D4u; f_0886E294(c);
    c->r[6] = (uint32_t)S8(c->r[16] + 81);
    c->r[5] = 0x08A791D4u;
    ARG(0) = c->r[2];
    if (c->r[6] == 0) ARG(0) = (uint32_t)S8(c->r[16] + 194) << 1;
    c->r[6] = ARG(0) + 0x08A791CCu;
    c->r[7] = (uint32_t)S8(c->r[6]);
    ARG(0) <<= 1;
    *B(c->r[16] + 199) = (uint8_t)c->r[7];
    c->r[6] = (uint32_t)S8(c->r[6] + 1);
    ARG(0) <<= 2;
    *B(c->r[16] + 573) = (uint8_t)c->r[6];
    c->r[6] = *B(c->r[16] + 11);
    c->r[5] = ARG(0) + c->r[5];
    if (c->r[6] == 0) {
        *W(c->r[16] + 96) = 0 - *W(c->r[5]);
        ARG(0) = 0 - *W(c->r[5] + 4);
        *W(c->r[16] + 104) = ARG(0);
    } else {
        *W(c->r[16] + 96) = *W(c->r[5]);
        *W(c->r[16] + 104) = *W(c->r[5] + 4);
    }
    *W(c->r[16] + 100) = *W(c->r[5] + 8);
    ARG(0) = *W(c->r[5] + 12);
    *W(c->r[16] + 824) = 0;
    *W(c->r[16] + 108) = ARG(0);
    frame_s0_out(c);
}

/* (fighter): 0x08861848 while +77 is clear, then 0x08961448; above the floor +132 0x0886DDCC only; on it
 * y set to the floor (+20 and +73 cleared) and, with +77 set, the bounce: +7 one up, speed (0x20000, 0)
 * with up 0x80000 and -0x6000 pull, the shake (+35 of 0x092E1228 = 0x30), 0x0886B68C (fighter, 0x5E) and
 * 0x0886E3CC (9, 0x18) for it and its opponent (+92); then 0x0886DDCC (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08960EB4, land_bounce_1448_5e) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08960EDCu; f_08861848(c); }
    ARG(0) = c->r[16]; c->r[31] = 0x08960EE4u; f_08961448(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08960F00u; f_0886DDCC(c);
        tail_s0_s1(c);
        return;
    }
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *H(c->r[16] + 20) = 0;
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    *B(c->r[16] + 73) = 0;
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08960F20u; f_0886DDCC(c);
        tail_s0_s1(c);
        return;
    }
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *W(c->r[16] + 96) = 0x20000;
    *W(c->r[16] + 100) = 0x80000;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 108) = 0xFFFFA000u;
    *B(0x092E1228u + 35) = 0x30;
    ARG(0) = c->r[16];
    c->r[5] = 0x5E; c->r[31] = 0x08960F6Cu; f_0886B68C(c);
    ARG(0) = c->r[16];
    c->r[5] = 9;
    c->r[6] = 0x18; c->r[31] = 0x08960F7Cu; f_0886E3CC(c);
    ARG(0) = c->r[17];
    c->r[5] = 9;
    c->r[6] = 0x18; c->r[31] = 0x08960F8Cu; f_0886E3CC(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08960F94u; f_0886DDCC(c);
    tail_s0_s1(c);
}

/* (fighter): with +77 set (cleared) +82 counts down and at zero +7 one up, +82 = 0x10, 0x0886E3CC (0xA,
 * 0x14) for it and its opponent (+92), the shake (+35 of 0x092E1228 = 0x2D), 0x0887DD30 (fighter, 0x36),
 * +260 the side's byte at 0x08A90115 and 0x0886B144 (fighter, 0x2D); then x by +96, 0x08861848 and
 * 0x0886DDCC (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0897519C, count_82_shake_2d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
        *B(c->r[16] + 77) = 0;
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        if (ARG(0) == 0) {
            *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
            *H(c->r[16] + 82) = 0x10;
            ARG(0) = c->r[16];
            c->r[5] = 0xA;
            c->r[6] = 0x14; c->r[31] = 0x08975200u; f_0886E3CC(c);
            ARG(0) = c->r[17];
            c->r[5] = 0xA;
            c->r[6] = 0x14; c->r[31] = 0x08975210u; f_0886E3CC(c);
            *B(0x092E1228u + 35) = 0x2D;
            ARG(0) = c->r[16];
            c->r[5] = 0x36; c->r[31] = 0x0897522Cu; f_0887DD30(c);
            c->r[5] = (uint32_t)S8((uint32_t)S8(c->r[16] + 194) + 0x08A90115u);
            ARG(0) = c->r[16];
            *B(c->r[16] + 260) = (uint8_t)c->r[5];
            c->r[5] = 0x2D; c->r[31] = 0x08975250u; f_0886B144(c);
        }
    }
    c->r[5] = *W(c->r[16] + 16);
    c->r[6] = *W(c->r[16] + 96);
    ARG(0) = c->r[16];
    c->r[5] += c->r[6];
    *W(c->r[16] + 16) = c->r[5];
    c->r[31] = 0x08975268u; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08975270u; f_0886DDCC(c);
    tail_s0_s1(c);
}

void f_0886BB1C(Cpu *c); void f_088D3A64(Cpu *c); void f_088D3EC0(Cpu *c); void f_0886469C(Cpu *c);
void f_0886163C(Cpu *c); void f_08821330(Cpu *c); void f_08862004(Cpu *c);

/* (fighter): the special 0x5A / 0x5C with the turn by +364. */
SFA_FUNC(088FB6F8, special_5a_5c_turn_364) {
    static const uint32_t b[4] = { 0x088FB7D0u, 0x088FB72Cu, 0x088FB748u, 0x088FB7C0u };
    special_5a_5c_turn_364_at(c, b);
}

/* (fighter): the same as 0x088FB6F8. */
SFA_FUNC(089AEB14, special_5a_5c_turn_364_b) {
    static const uint32_t b[4] = { 0x089AEBECu, 0x089AEB48u, 0x089AEB64u, 0x089AEBDCu };
    special_5a_5c_turn_364_at(c, b);
}

/* (tail, 0x10 frame): the team key of the three slots' +775 (0x092E3EA0, then 0x092E47D0 and 0x092E4C68,
 * the two swapped when one is 2) in the first three bytes on the stack, looked up among the fourteen
 * four-byte rows at 0x08A0E024; r2 = the matching row, else 0; then the caller's ra (+4) back and the
 * frame gone. */
SFA_FUNC(08820F20, team_key_rows_e024) {
    ARG(0) = (uint32_t)S8(0x092E3EA0u + 775);
    c->r[5] = 0x092E0000u;
    *B(c->r[29]) = (uint8_t)ARG(0);
    c->r[6] = (uint32_t)S8(0x092E47D0u + 775);
    ARG(0) = (uint32_t)S8(0x092E4C68u + 775);
    c->r[5] = 2;
    *B(c->r[29] + 1) = (uint8_t)(c->r[6] == c->r[5] ? ARG(0) : c->r[6]);
    *B(c->r[29] + 2) = (uint8_t)(ARG(0) == c->r[5] ? c->r[6] : ARG(0));
    ARG(0) = 0x08A0E024u;
    c->r[2] = 0;
    c->r[7] = 0;
    for (;;) {
        c->r[6] = 0;
        c->r[5] = c->r[2] << 2;
        c->r[8] = c->r[5] + c->r[6];
        for (;;) {
            c->r[8] += ARG(0);
            c->r[9] = c->r[29] + c->r[6];
            c->r[8] = (uint32_t)S8(c->r[8]);
            c->r[9] = (uint32_t)S8(c->r[9]);
            int same = c->r[8] == c->r[9];
            c->r[6] += 1;
            if (!same) { c->r[7] = 1; break; }
            c->r[6] = (uint32_t)(int32_t)(int8_t)c->r[6];
            c->r[8] = (int32_t)c->r[6] < 4;
            int more = c->r[8] != 0;
            c->r[8] = c->r[5] + c->r[6];
            if (!more) break;
        }
        int found = c->r[7] == 0;
        c->r[5] = c->r[2] + 1;
        if (found) break;
        c->r[2] = (uint32_t)(int32_t)(int8_t)c->r[5];
        c->r[5] = c->r[2] < 0xEu;
        c->r[7] = 0;
        if (c->r[5] == 0) { c->r[2] = 0; break; }
    }
    c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

/* (obj): one step on (+4) with +72 = 1 and its owner's (+88) +86, +164, +148, +24, +12, +13, +14, +11,
 * +38 and +121 (the owner's +127 set to its +338), x the owner's 0x08821330 object's +18 + 0xC0 and y
 * the owner's floor (+132 and +22); then the handler for +3 from the list at 0x08A958DC (s0, s1 kept,
 * 0x20 frame). */
SFA_FUNC(0898DC68, place_by_owner_58dc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    *H(c->r[16] + 86) = *H(c->r[17] + 86);
    *W(c->r[16] + 164) = *W(c->r[17] + 164);
    c->r[5] = 1;
    ARG(0) = *W(c->r[17] + 148);
    *B(c->r[16] + 72) = 1;
    *W(c->r[16] + 148) = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[17] + 338);
    c->r[5] = *H(c->r[17] + 24);
    *B(c->r[17] + 127) = (uint8_t)ARG(0);
    *H(c->r[16] + 24) = (uint16_t)c->r[5];
    *B(c->r[16] + 12) = *B(c->r[17] + 12);
    *B(c->r[16] + 13) = *B(c->r[17] + 13);
    *B(c->r[16] + 14) = *B(c->r[17] + 14);
    *B(c->r[16] + 11) = *B(c->r[17] + 11);
    *H(c->r[16] + 38) = *H(c->r[17] + 38);
    ARG(0) = c->r[16];
    c->r[5] = (uint32_t)S8(c->r[17] + 121);
    *W(c->r[29] + 24) = c->r[31];
    *B(c->r[16] + 121) = (uint8_t)c->r[5];
    c->r[31] = 0x0898DCF4u; f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[2] + 18) + 0xC0;
    c->r[5] = *B(c->r[16] + 3);
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[17] + 132);
    *H(c->r[16] + 132) = (uint16_t)ARG(0);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = (c->r[5] << 2) + 0x08A958DCu;
    c->r[5] = *W(ARG(0));
    ARG(0) = c->r[16];
    c->r[31] = 0x0898DD2Cu; rt_call_indirect(c, c->r[5]);
    tail_s0_s1(c);
}

/* (fighter): with +123 set +7 = 4 and the hop (0x20000 its way, up 0x5C000 with -0x4800 pull) and the
 * move 0x12; else its up speed held to at least -0x40000 (with no pull) and with 0x08862004 holding it
 * lands: +7 one up, y the floor +132 (+20 and +73 cleared), speed (0x30000, -0x2000) and the move 0x11;
 * else 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(089A6B10, hop_or_land_11_12) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 123);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        *B(c->r[16] + 7) = 4;
        *W(c->r[16] + 100) = 0x5C000;
        c->r[5] = 0xFFFFB800u;
        *W(c->r[16] + 108) = 0xFFFFB800u;
        *W(c->r[16] + 104) = 0;
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = c->r[5] != 0 ? 0xFFFE0000u : 0x20000;
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x12; c->r[31] = 0x089A6BE4u; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = *W(c->r[16] + 100);
    ARG(0) = 0xFFFC0000u;
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] == 0) {
        *W(c->r[16] + 100) = ARG(0);
        *W(c->r[16] + 108) = 0;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089A6B4Cu; f_08862004(c);
    if (c->r[2] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089A6B9Cu; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    *H(c->r[16] + 20) = 0;
    *B(c->r[16] + 73) = 0;
    *W(c->r[16] + 96) = 0x30000;
    c->r[5] = 0xFFFFE000u;
    *W(c->r[16] + 104) = 0xFFFFE000u;
    ARG(0) = c->r[16];
    c->r[5] = 0x11; c->r[31] = 0x089A6B8Cu; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): +82 counts down and at zero +7 one up, the up speed (no more than 0) run with its pull until
 * the height over the floor + 0x18 is used up, the side speed +96 the gap to the side's mark at
 * 0x08AB147C over those steps (0 when none), 0x0886163C (fighter, 0x37) and +82 = 0x18 (s0 kept, 0x20
 * frame). */
SFA_FUNC(089BF788, arc_to_mark_147c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] -= 1;
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) { frame_s0_out(c); return; }
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    c->r[7] = *W(c->r[16] + 20);
    ARG(0) = (c->r[5] - 0x18) << 16;
    c->r[5] = *W(c->r[16] + 100);
    c->r[7] -= ARG(0);
    if ((int32_t)c->r[5] > 0) *W(c->r[16] + 100) = 0;
    c->r[5] = *W(c->r[16] + 100);
    c->r[6] = 0;
    ARG(0) = *W(c->r[16] + 108);
    while ((int32_t)c->r[7] > 0) {
        int done = (int32_t)ARG(0) >= 0;
        c->r[7] += c->r[5];
        if (done) break;
        c->r[5] += ARG(0);
        c->r[6] += 1;
    }
    if (c->r[6] == 0) {
        *W(c->r[16] + 96) = 0;
    } else {
        ARG(0) = *W(((uint32_t)S8(c->r[16] + 337) << 2) + 0x08AB147Cu);
        c->r[5] = *W(c->r[16] + 16);
        ARG(0) -= c->r[5];
        DIV(c, ARG(0), c->r[6]);
        ARG(0) = c->lo;
        *W(c->r[16] + 96) = ARG(0);
    }
    ARG(0) = c->r[16];
    c->r[5] = 0x37; c->r[31] = 0x089BF84Cu; f_0886163C(c);
    ARG(0) = 0x18;
    *H(c->r[16] + 82) = 0x18;
    frame_s0_out(c);
}

/* (fighter): 0x088D3EC0; with bit 7 of +75 set 0x0886469C; else with +373 clear, at +123 (with the
 * pressed bit 5, from +832 when set (cleared) or +760, and no direction in +752) +7 = 4, +123 cleared,
 * +194 and +235 = 1, +11 = +697, 0x08863114, 0x0886CA2C (fighter, +194) and 0x088D3A64 (fighter, 0x23);
 * otherwise with 0x0886BB1C holding +7 cleared and +567 = -1 (s0 kept, 0x20 frame). */
SFA_FUNC(089BFF28, press_32_or_bb1c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x089BFF3Cu; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089BFF50u; f_0886469C(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    if (ARG(0) != 0) { frame_s0_out(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 123);
    if (ARG(0) != 0) {
        ARG(0) = *W(c->r[16] + 832);
        if (ARG(0) != 0) {
            *W(c->r[16] + 832) = 0;
            ARG(0) = (ARG(0) & 0xFFFF) & 0x20;
        } else {
            ARG(0) = *H(c->r[16] + 760) & 0x20;
        }
        if (ARG(0) != 0) {
            ARG(0) = *H(c->r[16] + 752) & 0xF;
            int still = ARG(0) == 0;
            ARG(0) = 4;
            if (still) {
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
                ARG(0) = c->r[16];
                c->r[5] = 0x23; c->r[31] = 0x089BFFFCu; f_088D3A64(c);
                frame_s0_out(c);
                return;
            }
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089BFFACu; f_0886BB1C(c);
    ARG(0) = 0xFFFFFFFFu;
    if (c->r[2] != 0) {
        *B(c->r[16] + 7) = 0;
        *B(c->r[16] + 567) = 0xFF;
    }
    frame_s0_out(c);
}

void f_0882196C(Cpu *c); void f_0887C4CC(Cpu *c); void f_08848654(Cpu *c); void f_08822EAC(Cpu *c);

/* (obj): +148 = 6, +86 = 0x1D and the sprite list at 0x08B023CC (+156) built from the half list at
 * 0x09524A98 until -1: each six-byte entry flags 0x4000 and the offset pair for the half's low 7 bits
 * from the table of the current set (+856 of 0x09517A78) in 0x08A126B0, the last one flagged 0x8000 too;
 * +112 cleared, +82 = 3, +14 = 2 and 0x0882196C (obj, 0x08A126C8) (0x20 frame). */
SFA_FUNC(088406F8, build_sprite_list_23cc) {
    c->r[29] -= 0x20;
    *W(ARG(0) + 148) = 6;
    c->r[6] = 0x1D;
    c->r[5] = 0x08B023CCu;
    *H(ARG(0) + 86) = 0x1D;
    *W(ARG(0) + 156) = c->r[5];
    c->r[9] = 0x4000;
    c->r[7] = 0xFFFFFFFFu;
    c->r[10] = c->r[5];
    c->r[8] = 0x09524A98u - 2;
    c->r[6] = 0x09517A78u;
    c->r[5] = 0x08A126B0u;
    *W(c->r[29] + 16) = c->r[31];
    for (;;) {
        c->r[11] = c->r[10];
        c->r[8] += 2;
        *H(c->r[11] + 4) = (uint16_t)c->r[9];
        c->r[10] = (uint32_t)S16(c->r[8]);
        if (c->r[10] == c->r[7]) { c->r[5] = *H(c->r[11] + 4); break; }
        c->r[2] = *W(((uint32_t)S8(c->r[6] + 856) << 2) + c->r[5]);
        c->r[10] = c->r[2] + ((c->r[10] & 0x7F) << 2);
        *H(c->r[11]) = *H(c->r[10]);
        c->r[10] += 2;
        c->r[2] = (uint32_t)S16(c->r[10]);
        c->r[10] = c->r[11] + 6;
        *H(c->r[11] + 2) = (uint16_t)c->r[2];
    }
    c->r[6] = 3;
    c->r[5] |= 0x8000;
    *H(c->r[11] + 4) = (uint16_t)c->r[5];
    *H(ARG(0) + 112) = 0;
    *H(ARG(0) + 82) = 3;
    *B(ARG(0) + 14) = 2;
    c->r[5] = 0x08A126C8u; c->r[31] = 0x088407C4u; f_0882196C(c);
    frame_out(c);
}

/* (obj): the first time (+128 = 0) +128 and +93 = 1, +2, +56, +3, +12 and +24 cleared, +55 = 7, +136 =
 * 0x80 and its fade bytes from the three words of the row (12 bytes, 0x08A12DF8) for the level (+2 + 1)
 * of the +784 entry of the side picked by bit 0 of +53 of 0x08E75910 (0x092E3EA0, else 0x092E4338). */
SFA_FUNC(088436D4, fade_by_side_level_2df8) {
    c->r[5] = *B(ARG(0) + 128);
    int done = c->r[5] != 0;
    c->r[5] += 1;
    if (done) return;
    c->r[6] = 1;
    *B(ARG(0) + 128) = (uint8_t)c->r[5];
    *B(ARG(0) + 93) = 1;
    *B(ARG(0) + 2) = 0;
    *B(ARG(0) + 55) = 7;
    *B(ARG(0) + 56) = 0;
    *B(ARG(0) + 136) = 0x80;
    *B(ARG(0) + 3) = 0;
    *H(ARG(0) + 12) = 0;
    *H(ARG(0) + 24) = 0;
    c->r[5] = ((uint32_t)S8(0x08E75910u + 53) & 1) != 0 ? 0x092E3EA0u : 0x092E4338u;
    c->r[5] = *W(c->r[5] + 784);
    c->r[5] = (uint32_t)(int32_t)(int16_t)((uint32_t)S8(c->r[5] + 2) + 1);
    c->r[5] = c->r[5] * 12 + 0x08A12DF8u;
    c->r[6] = *W(c->r[5]);
    for (int k = 0; k < 4; k++) *B(ARG(0) + 36 + k) = (uint8_t)c->r[6];
    c->r[6] = *W(c->r[5] + 4);
    for (int k = 0; k < 4; k++) *B(ARG(0) + 42 + k) = (uint8_t)c->r[6];
    c->r[5] = *W(c->r[5] + 8);
    for (int k = 0; k < 4; k++) *B(ARG(0) + 48 + k) = (uint8_t)c->r[5];
}

/* (obj, buttons): left / right (0xC) flip +3 with the sound 0x38; 0x100 resets the look (+1..+3) with
 * the sound 0x2F; 0x80 or 0x8000 picks (look 4.0.0 from +3 = 0, else 0.0.0) with the sound 0x39, all by
 * 0x0887C4CC (6, _, 0xC0); then 0x08848654 (0x08A13570, 3) and +13 of 0x08A13560 = 0x9C (s0, s1 kept,
 * 0x20 frame). */
SFA_FUNC(0884850C, toggle_by_buttons_c4cc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = c->r[5] & 0xFFFF;
    c->r[5] = c->r[17] & 0xC;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 3) ^ 1;
        ARG(0) = 6;
        *B(c->r[16] + 3) = (uint8_t)c->r[5];
        c->r[5] = 0x38;
        c->r[6] = 0xC0; c->r[31] = 0x08848548u; f_0887C4CC(c);
    }
    ARG(0) = c->r[17] & 0x100;
    if (ARG(0) != 0) {
        *B(c->r[16] + 1) = 0;
        *B(c->r[16] + 2) = 0;
        *B(c->r[16] + 3) = 0;
        ARG(0) = 6;
        c->r[5] = 0x2F;
        c->r[6] = 0xC0; c->r[31] = 0x08848570u; f_0887C4CC(c);
    } else {
        ARG(0) = c->r[17] & 0x80;
        int pick = ARG(0) != 0;
        ARG(0) = c->r[17] & 0x8000;
        if (!pick) pick = ARG(0) != 0;
        if (pick) {
            ARG(0) = *B(c->r[16] + 3);
            int zero = ARG(0) == 0;
            ARG(0) = 4;
            *B(c->r[16] + 1) = zero ? 4 : 0;
            *B(c->r[16] + 2) = 0;
            *B(c->r[16] + 3) = 0;
            ARG(0) = 6;
            c->r[5] = 0x39;
            c->r[6] = 0xC0; c->r[31] = 0x088485C4u; f_0887C4CC(c);
        }
    }
    ARG(0) = 0x08A13570u;
    c->r[5] = 3; c->r[31] = 0x088485D4u; f_08848654(c);
    c->r[5] = 0x08A13560u;
    ARG(0) = 0x9C;
    *B(c->r[5] + 13) = 0x9C;
    tail_s0_s1(c);
}

/* (owner, x, y): three objects 0x08822EAC (7, 2) owned by it (+88) with +9 and +73 cleared, +78 = 2, 1,
 * 0 in turn, its +12, +13, +14 and +24, +86 = 5 and the target (x, y) in +112 / +114; r2 = 1, or 0 when
 * one cannot be had (s0..s4 kept, 0x30 frame). */
SFA_FUNC(0887FF58, spawn_three_7_targets) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[20];
    c->r[20] = (uint32_t)(int32_t)(int16_t)c->r[5];
    c->r[19] = (uint32_t)(int32_t)(int16_t)c->r[6];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = 2;
    c->r[17] = 5;
    c->r[16] = ARG(0);
    *W(c->r[29] + 36) = c->r[31];
    c->r[2] = 1;
    do {
        ARG(0) = 7;
        c->r[5] = 2; c->r[31] = 0x0887FF9Cu; f_08822EAC(c);
        ARG(0) = c->r[2];
        if (ARG(0) == 0) { c->r[2] = 0; break; }
        *B(ARG(0) + 9) = 0;
        *B(ARG(0) + 12) = *B(c->r[16] + 12);
        c->r[5] = *B(c->r[16] + 13);
        *B(ARG(0) + 73) = 0;
        *B(ARG(0) + 13) = (uint8_t)c->r[5];
        *B(ARG(0) + 78) = (uint8_t)c->r[18];
        *B(ARG(0) + 14) = *B(c->r[16] + 14);
        c->r[18] -= 1;
        c->r[5] = *H(c->r[16] + 24);
        *H(ARG(0) + 86) = (uint16_t)c->r[17];
        *H(ARG(0) + 24) = (uint16_t)c->r[5];
        *W(ARG(0) + 88) = c->r[16];
        *H(ARG(0) + 112) = (uint16_t)c->r[20];
        *H(ARG(0) + 114) = (uint16_t)c->r[19];
        c->r[2] = 1;
    } while ((int32_t)c->r[18] >= 0);
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (have, want): r2 = 1 when what is had covers what is wanted: with +472 set a clear +11 of the want is
 * enough; else its +12 must not be above +478, and when equal the three bytes +13..+15 against +469..+471
 * must come out higher. */
SFA_FUNC(088937D4, version_covers_478) {
    uint32_t have = ARG(0), want = c->r[5];
    c->r[6] = (uint32_t)S8(have + 472);
    if (c->r[6] != 0) {
        c->r[6] = (uint32_t)S8(want + 11);
        if (c->r[6] == 0) { c->r[2] = 1; return; }
    }
    c->r[7] = *H(have + 478);
    c->r[6] = (uint32_t)S8(want + 12);
    c->r[8] = (int32_t)c->r[7] < (int32_t)c->r[6];
    c->r[6] = (int32_t)c->r[6] < (int32_t)c->r[7];
    if (c->r[8] != 0) { c->r[2] = 0; return; }
    int newer = c->r[6] != 0;
    c->r[6] = want;
    if (newer) { c->r[2] = 1; return; }
    c->r[5] = (uint32_t)S8(have + 469) << 16;
    c->r[7] = (uint32_t)S8(have + 470) << 8;
    c->r[8] = (uint32_t)S8(c->r[6] + 13);
    ARG(0) = (uint32_t)S8(have + 471);
    c->r[5] |= c->r[7];
    c->r[7] = (uint32_t)S8(c->r[6] + 14);
    c->r[5] |= ARG(0);
    c->r[8] <<= 16;
    ARG(0) = c->r[7] << 8;
    c->r[6] = (uint32_t)S8(c->r[6] + 15);
    ARG(0) = c->r[8] | ARG(0) | c->r[6];
    c->r[6] = (int32_t)ARG(0) < (int32_t)c->r[5];
    int older = c->r[6] != 0;
    ARG(0) = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (older) { c->r[2] = 0; return; }
    c->r[2] = ARG(0) != 0 ? 1 : 0;
}

/* (fighter): with bit 7 of +75 set 0x0886469C; with +123 clear 0x08861848; else +123 cleared and +82 one
 * up, and at 2 with +386 = -1, +373 clear and bit 3 of +752 the jump (+7 one up, +73 = 1, 0x20000 its way,
 * up 0x80000 with -0xC000 pull) and the move 0x20 by 0x08861674; else 0x08861848 (0x20 frame). */
SFA_FUNC(089147F4, count_82_then_jump_20) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 0x80;
    if (c->r[5] != 0) { c->r[31] = 0x08914814u; f_0886469C(c); frame_out(c); return; }
    c->r[5] = (uint32_t)S8(ARG(0) + 123);
    if (c->r[5] == 0) { c->r[31] = 0x08914830u; f_08861848(c); frame_out(c); return; }
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *B(ARG(0) + 123) = 0;
    c->r[5] += 1;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    c->r[6] = 2;
    int go = c->r[5] == c->r[6];
    if (go) { c->r[5] = (uint32_t)S8(ARG(0) + 386); c->r[6] = 0xFFFFFFFFu; go = c->r[5] == c->r[6]; }
    if (go) { c->r[5] = (uint32_t)S8(ARG(0) + 373); go = c->r[5] == 0; }
    if (go) { c->r[5] = *H(ARG(0) + 752) & 8; go = c->r[5] != 0; }
    if (!go) { c->r[31] = 0x08914890u; f_08861848(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 7) + 1;
    c->r[6] = 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *B(ARG(0) + 73) = 1;
    c->r[6] = *B(ARG(0) + 11);
    *W(ARG(0) + 96) = c->r[6] != 0 ? 0x20000 : 0xFFFE0000u;
    *W(ARG(0) + 104) = 0;
    *W(ARG(0) + 100) = 0x80000;
    *W(ARG(0) + 108) = 0xFFFF4000u;
    c->r[5] = 0x20; c->r[31] = 0x089148E0u; f_08861674(c);
    frame_out(c);
}

void f_08917870(Cpu *c); void f_0892EA9C(Cpu *c); void f_0886DEC8(Cpu *c);

/* (fighter): its beat +82 (mod 8) one on, 0x08917870 at 0; x by +96 its way; within 0x10 of the mark
 * +0x334 (or on the beats +238 picks with the facing + 1, or with +508 below 49) +7 one up, +0x33C = 8 and
 * the move +194 + 0x11; else 0x08861848 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089158DC, run_to_mark_334_11) {
    c->r[29] -= 0x20;
    c->r[5] = ((uint32_t)S16(ARG(0) + 82) + 1) & 7;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0) + 0x334;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08915914u; f_08917870(c); }
    c->r[5] = *B(c->r[16] + 11);
    c->r[6] = *W(c->r[16] + 16);
    ARG(0) = *W(c->r[16] + 96);
    ARG(0) = c->r[5] != 0 ? c->r[6] + ARG(0) : c->r[6] - ARG(0);
    *W(c->r[16] + 16) = ARG(0);
    c->r[6] = (uint32_t)S16(c->r[17]);
    ARG(0) = (((uint32_t)S16(c->r[16] + 18) - c->r[6] + 0x10) & 0xFFFF) < 32;
    int go = ARG(0) != 0;
    if (!go) {
        c->r[5] += 1;
        ARG(0) = (uint32_t)S8(c->r[16] + 238) & c->r[5];
        go = ARG(0) != 0;
    }
    if (!go) {
        ARG(0) = (int32_t)S16(c->r[16] + 508) < 49;
        go = ARG(0) != 0;
    }
    if (!go) {
        ARG(0) = c->r[16]; c->r[31] = 0x08915984u; f_08861848(c);
        tail_s0_s1(c);
        return;
    }
    c->r[5] = 8;
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *B(c->r[17] + 8) = 8;
    c->r[5] = ((uint32_t)S8(c->r[16] + 194) + 0x11) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x089159B0u; f_088616EC(c);
    tail_s0_s1(c);
}

/* Two copies: the fighter (a0): +7 one up, +11 = +697, +235 = 1, 0x08863114 and 0x0886CA2C (fighter, +194);
 * then the move +194 * 2 + base by 0x08861674, one more when +373 is set or +386 is not 1 and the side's half in the table is
 * below +508, else when bit 0 of +290 is clear, and 0x1E more with +430 set (s0, s1 kept, 0x20 frame). */
static void start_move_by_290_508_430_at(Cpu *c, uint32_t base, uint32_t table, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    uint32_t move = ((c->r[5] << 1) + base) & 0xFFFF;
    int strong;
    if (S8(c->r[16] + 373) != 0 || (uint32_t)S8(c->r[16] + 386) != c->r[17]) {
        c->r[5] = *H(c->r[5] * 2 + table);
        c->r[6] = (uint32_t)S16(c->r[16] + 508) & 0xFFFF;
        strong = (int32_t)c->r[5] < (int32_t)c->r[6];
    } else {
        c->r[6] = 0x08A60000u;
        strong = (*H(c->r[16] + 290) & 1) == 0;
    }
    if (strong) move = (move + 1) & 0xFFFF;
    c->r[5] = (uint32_t)S8(c->r[16] + 430);
    if (c->r[5] != 0) move = (move + 0x1E) & 0xFFFF;
    c->r[5] = move;
    ARG(0) = c->r[16]; c->r[31] = b[2]; f_08861674(c);
    tail_s0_s1(c);
}

/* (fighter): 0x0892EA9C; until bit 7 of +75 is set 0x08861848; then +197 one up, +622 = 0x3C, +73
 * cleared, the sound 0x0887C408 (fighter, +2, the half at 0x08A6AAC8 for the entry at 0x08A6BB80 by the
 * side * 2, 6 more with +193 set and one more while moving back), the move +194 * 2 + 0x2B and 0x0886E3CC
 * (fighter, 6, 0x2C) (s0 kept, 0x20 frame). */
SFA_FUNC(0892D9B0, sound_by_side_bb80_2b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x0892D9C4u; f_0892EA9C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) >= 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0892DA88u; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 197) = (uint8_t)((uint32_t)S8(c->r[16] + 197) + 1);
    c->r[6] = 0x3C;
    *B(c->r[16] + 622) = 0x3C;
    *B(c->r[16] + 73) = 0;
    ARG(0) = (uint32_t)(int32_t)(int8_t)(c->r[5] << 1);
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    if (c->r[5] != 0) ARG(0) = (uint32_t)(int32_t)(int8_t)(ARG(0) + 6);
    c->r[5] = *W(c->r[16] + 96);
    if ((int32_t)c->r[5] < 0) ARG(0) = (uint32_t)(int32_t)(int8_t)(ARG(0) + 1);
    c->r[5] = 0x08A6BB80u;
    ARG(0) = (uint32_t)S8(ARG(0) + c->r[5]);
    c->r[5] = *B(c->r[16] + 2);
    c->r[6] = *H((ARG(0) << 1) + 0x08A6AAC8u);
    ARG(0) = c->r[16]; c->r[31] = 0x0892DA50u; f_0887C408(c);
    c->r[5] = (((uint32_t)S8(c->r[16] + 194) << 1) + 0x2B) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x0892DA68u; f_088616EC(c);
    ARG(0) = c->r[16];
    c->r[5] = 6;
    c->r[6] = 0x2C; c->r[31] = 0x0892DA78u; f_0886E3CC(c);
    frame_s0_out(c);
}

/* (fighter): with +77 set (cleared) the shake (+35 of 0x092E1228 = 0x20), 0x0886B68C (fighter, +77 +
 * 0xC4) and 0x0886E3CC (9, 0xA) for it and its opponent (+92); with +76 set +7 one up, the opponent's +698
 * = 1, 0x0886B144 (fighter, +194 + 0xC4), the hop back (0x40000 away, up 0x60000 with -0x6000 pull) and
 * +78 cleared; else 0x08861848 and 0x0886DEC8 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0894B5C8, hit_77_76_hop_c4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92);
    if (ARG(0) != 0) {
        *B(c->r[16] + 77) = 0;
        *B(0x092E1228u + 35) = 0x20;
        c->r[5] = ARG(0) + 0xC4;
        ARG(0) = c->r[16]; c->r[31] = 0x0894B608u; f_0886B68C(c);
        ARG(0) = c->r[16];
        c->r[5] = 9;
        c->r[6] = 0xA; c->r[31] = 0x0894B618u; f_0886E3CC(c);
        ARG(0) = c->r[17];
        c->r[5] = 9;
        c->r[6] = 0xA; c->r[31] = 0x0894B628u; f_0886E3CC(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0894B63Cu; f_08861848(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0894B644u; f_0886DEC8(c);
        tail_s0_s1(c);
        return;
    }
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *B(c->r[17] + 698) = 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 194) + 0xC4;
    ARG(0) = c->r[16]; c->r[31] = 0x0894B66Cu; f_0886B144(c);
    ARG(0) = *B(c->r[16] + 11) != 0 ? 0xFFFC0000u : 0x40000;
    *W(c->r[16] + 96) = ARG(0);
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0x60000;
    c->r[5] = 0xFFFFA000u;
    *W(c->r[16] + 100) = 0x60000;
    *W(c->r[16] + 108) = 0xFFFFA000u;
    *B(c->r[16] + 78) = 0;
    tail_s0_s1(c);
}

/* (fighter): 0x08861848; a negative +76 (cleared) gives 0x0886B68C (fighter, 0x47), the shake (+35 of
 * 0x092E1228 = 0x18), 0x0886DDCC and 0x0886E3CC (9, 8) for it and its opponent (+92); a positive one +7
 * one up, +76 cleared, +73 = 1, speed (0x10000, 0) with the side's up speed and pull from 0x08A8B9A4 and
 * 0x0886DDCC; with +76 clear 0x0886DDCC (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089698F8, hit_76_shake_or_rise_b9a4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); c->r[31] = 0x08969914u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08969928u; f_0886DDCC(c);
        tail_s0_s1(c);
        return;
    }
    if ((int32_t)ARG(0) < 0) {
        *B(c->r[16] + 76) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0x47; c->r[31] = 0x08969948u; f_0886B68C(c);
        *B(0x092E1228u + 35) = 0x18;
        ARG(0) = c->r[16]; c->r[31] = 0x08969960u; f_0886DDCC(c);
        ARG(0) = c->r[16];
        c->r[5] = 9;
        c->r[6] = 8; c->r[31] = 0x08969970u; f_0886E3CC(c);
        ARG(0) = c->r[17];
        c->r[5] = 9;
        c->r[6] = 8; c->r[31] = 0x08969980u; f_0886E3CC(c);
        tail_s0_s1(c);
        return;
    }
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *B(c->r[16] + 76) = 0;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 73) = 1;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 96) = 0x10000;
    c->r[5] = (ARG(0) << 3) + 0x08A8B9A4u;
    c->r[6] = *W(c->r[5]);
    ARG(0) = c->r[16];
    *W(c->r[16] + 100) = c->r[6];
    c->r[5] = *W(c->r[5] + 4);
    *W(c->r[16] + 108) = c->r[5];
    c->r[31] = 0x089699D8u; f_0886DDCC(c);
    tail_s0_s1(c);
}

/* (fighter): a positive +77 (cleared) gives +7 one up and the rise (0x20000 forward, up 0xC0000 with
 * -0xC000 pull); a negative one (cleared) 0x0886B68C (fighter, 0x47), the shake (+35 of 0x092E1228 =
 * 0x18) and 0x0886E3CC (9, 8) for it and its opponent (+92); else and after that the opponent is thrown
 * (0x40000 with -0x6000 drag, up 0x20000 with -0xC000 pull), 0x08861848 and 0x0886DDCC (s0..s3 kept,
 * 0x30 frame). */
SFA_FUNC(08969A8C, throw_opp_by_77) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 28) = c->r[19];
    c->r[19] = *W(c->r[16] + 92);
    *W(c->r[29] + 20) = c->r[17];
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[17] = 0xFFFF4000u;
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 32) = c->r[31];
    c->r[18] = 0x20000;
    if ((int32_t)ARG(0) > 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = *B(c->r[16] + 7) + 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 96) = c->r[18];
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0xC0000;
        *W(c->r[16] + 100) = 0xC0000;
        *W(c->r[16] + 108) = c->r[17];
    } else {
        int neg = (int32_t)ARG(0) < 0;
        ARG(0) = 0x40000;
        if (neg) {
            *B(c->r[16] + 77) = 0;
            ARG(0) = c->r[16];
            c->r[5] = 0x47; c->r[31] = 0x08969B00u; f_0886B68C(c);
            *B(0x092E1228u + 35) = 0x18;
            ARG(0) = c->r[16];
            c->r[5] = 9;
            c->r[6] = 8; c->r[31] = 0x08969B20u; f_0886E3CC(c);
            ARG(0) = c->r[19];
            c->r[5] = 9;
            c->r[6] = 8; c->r[31] = 0x08969B30u; f_0886E3CC(c);
            ARG(0) = 0x40000;
        }
        c->r[5] = 0xFFFFA000u;
        *W(c->r[19] + 96) = ARG(0);
        *W(c->r[19] + 104) = c->r[5];
        *W(c->r[19] + 100) = c->r[18];
        *W(c->r[19] + 108) = c->r[17];
        ARG(0) = c->r[16]; c->r[31] = 0x08969B50u; f_08861848(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08969B58u; f_0886DDCC(c);
    }
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

void f_0886EB48(Cpu *c); void f_08822F54(Cpu *c); void f_0887C614(Cpu *c); void f_08864740(Cpu *c);
void f_088D3140(Cpu *c);

/* (fighter): on the floor (+22 = +132, +73 cleared), 0x08861848, a nudge of 0x20 its way when +76 is set
 * (cleared) and 0x0886DDCC; with +77 set +7 one up, the shake (+35 of 0x092E1228 = 0x28), 0x0886E3CC (0xA,
 * 0x14) for it and its opponent (+92), 0x0887DD30 (fighter, 0x36), +260 the side's byte at 0x08A90112
 * and 0x0886B144 (fighter, 0x2C) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08974F54, ground_hit_shake_2c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 92);
    *H(c->r[16] + 22) = *H(c->r[16] + 132);
    *B(c->r[16] + 73) = 0;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08974F80u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) != 0) {
        *B(c->r[16] + 76) = 0;
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        c->r[6] = *B(c->r[16] + 11);
        ARG(0) = c->r[6] != 0 ? 0x20 : 0xFFFFFFE0u;
        ARG(0) += c->r[5];
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08974FB4u; f_0886DDCC(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        *B(0x092E1228u + 35) = 0x28;
        ARG(0) = c->r[16];
        c->r[5] = 0xA;
        c->r[6] = 0x14; c->r[31] = 0x08974FECu; f_0886E3CC(c);
        ARG(0) = c->r[17];
        c->r[5] = 0xA;
        c->r[6] = 0x14; c->r[31] = 0x08974FFCu; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x36; c->r[31] = 0x08975008u; f_0887DD30(c);
        c->r[5] = (uint32_t)S8((uint32_t)S8(c->r[16] + 194) + 0x08A90112u);
        ARG(0) = c->r[16];
        *B(c->r[16] + 260) = (uint8_t)c->r[5];
        c->r[5] = 0x2C; c->r[31] = 0x0897502Cu; f_0886B144(c);
    }
    tail_s0_s1(c);
}

/* (fighter): at step 0 +7 = 1, +262 and +235 = 1 (on the ground +254 one down), +696 cleared and, unless
 * +0x33C is set, a new object 0x08822EAC (0x20, +338) it owns and holds (+88 both ways) with +1 = 1 and
 * its +12..+14, the move 0x2A (0x29 without one) by 0x088616EC; at step 1 0x0886469C once bit 7 of +75
 * is set, else 0x08861848 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08986420, start_spawn_20_move_2a) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 1;
    if (ARG(0) != 0) {
        if (ARG(0) == c->r[17]) {
            ARG(0) = (uint32_t)S8(c->r[16] + 75);
            if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = 0x089864ECu; f_0886469C(c); }
            else { ARG(0) = c->r[16]; c->r[31] = 0x089864FCu; f_08861848(c); }
        }
        tail_s0_s1(c);
        return;
    }
    *B(c->r[16] + 7) = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 80);
    *B(c->r[16] + 262) = 1;
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 254) - 1;
        *B(c->r[16] + 254) = (uint8_t)ARG(0);
    }
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 696) = 0;
    ARG(0) = (uint32_t)S8(c->r[16] + 0x33C);
    c->r[17] = 0x29;
    if (ARG(0) == 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 338) & 0xFF;
        ARG(0) = 0x20; c->r[31] = 0x08986488u; f_08822EAC(c);
        ARG(0) = c->r[2];
        c->r[5] = 1;
        if (ARG(0) != 0) {
            *B(ARG(0) + 1) = 1;
            *W(ARG(0) + 88) = c->r[16];
            *B(ARG(0) + 12) = *B(c->r[16] + 12);
            c->r[17] = 0x2A;
            *B(ARG(0) + 13) = *B(c->r[16] + 13);
            c->r[5] = *B(c->r[16] + 14);
            *B(ARG(0) + 14) = (uint8_t)c->r[5];
            *W(c->r[16] + 88) = ARG(0);
        }
    }
    ARG(0) = c->r[16];
    c->r[5] = c->r[17]; c->r[31] = 0x089864C8u; f_088616EC(c);
    tail_s0_s1(c);
}

/* (fighter): while +77 is clear 0x08861848; then with 0x0886A6D4 (fighter, +194 * 2 + 0x7F) failing +7
 * one up and 0x08861848; else +7 = 3, +73 = 1, the speeds from the side's row of four words at
 * 0x08A98984 (the first two turned when facing left), the move 0x55 and 0x0886DDCC (s0 kept, 0x20
 * frame). */
SFA_FUNC(08996CD0, special_7f_launch_8984) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08996CF0u; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = ((uint32_t)S8(c->r[16] + 194) << 1) + 0x7F;
    ARG(0) = c->r[16]; c->r[31] = 0x08996D0Cu; f_0886A6D4(c);
    if (c->r[2] == 0) {
        c->r[5] = *B(c->r[16] + 7) + 1;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[31] = 0x08996D28u; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 7) = 3;
    c->r[5] = (c->r[5] << 4) + 0x08A98984u;
    *B(c->r[16] + 73) = 1;
    c->r[6] = *B(c->r[16] + 11);
    if (c->r[6] == 0) {
        *W(c->r[16] + 96) = 0 - *W(c->r[5]);
        *W(c->r[16] + 104) = 0 - *W(c->r[5] + 4);
    } else {
        *W(c->r[16] + 96) = *W(c->r[5]);
        *W(c->r[16] + 104) = *W(c->r[5] + 4);
    }
    *W(c->r[16] + 100) = *W(c->r[5] + 8);
    c->r[5] = *W(c->r[5] + 12);
    ARG(0) = c->r[16];
    *W(c->r[16] + 108) = c->r[5];
    c->r[5] = 0x55; c->r[31] = 0x08996DA4u; f_088616EC(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08996DACu; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (fighter): +171 cleared, +12 = -1, the 39 words of 0x08AA28E0 into its +416 buffer, 0x0886EB48
 * (fighter, 0x24, 0x08AA297C), +549 cleared, +86 = +337, +164 = 1 and a new object 0x08822F54 (2, 0) it
 * owns and holds (+88, +40) with its +86, +164, +12, +13 and +14 (s0 kept, 0x20 frame). */
SFA_FUNC(089A9430, init_buffer_28e0_spawn_2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 171) = 0;
    *B(c->r[16] + 12) = 0xFF;
    c->r[5] = *W(c->r[16] + 416);
    ARG(0) = c->r[5];
    c->r[5] = 0x08AA28E0u;
    c->r[6] = 0;
    *W(c->r[29] + 20) = c->r[31];
    do {
        c->r[7] = *W(c->r[5]);
        c->r[6] += 1;
        *W(ARG(0)) = c->r[7];
        c->r[5] += 4;
        c->r[7] = c->r[6] < 0x27u;
        ARG(0) += 4;
    } while (c->r[7] != 0);
    ARG(0) = c->r[16];
    c->r[5] = 0x24;
    c->r[6] = 0x08AA297Cu; c->r[31] = 0x089A9490u; f_0886EB48(c);
    *B(c->r[16] + 549) = 0;
    *H(c->r[16] + 86) = (uint16_t)S8(c->r[16] + 337);
    c->r[5] = 1;
    *W(c->r[16] + 164) = 1;
    ARG(0) = 2;
    c->r[5] = 0; c->r[31] = 0x089A94B8u; f_08822F54(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) {
        *W(ARG(0) + 88) = c->r[16];
        *H(ARG(0) + 86) = (uint16_t)S8(c->r[16] + 337);
        *W(ARG(0) + 164) = *W(c->r[16] + 164);
        *W(c->r[16] + 40) = ARG(0);
        *B(ARG(0) + 12) = *B(c->r[16] + 12);
        *B(ARG(0) + 13) = *B(c->r[16] + 13);
        c->r[5] = *B(c->r[16] + 14);
        *B(ARG(0) + 14) = (uint8_t)c->r[5];
    }
    frame_s0_out(c);
}

/* (fighter): while the wait +82 runs it counts down, and at its end the hop (0x10000 its way with -0x280
 * drag, up 0x74000 with -0x5000 pull), with 0x08861848; after, with 0x08862004 holding it lands (+73
 * cleared, y the floor) with 0x0887C614 and 0x08864740; else once bit 7 of +75 is set +235 cleared, +7
 * one up and 0x0886163C (fighter, 0x21), before that 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(089ACE24, wait_hop_then_land_4740) {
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
        int left = ARG(0) != 0;
        ARG(0) = 0x70000;
        if (!left) {
            ARG(0) += 0x4000;
            c->r[5] = 0xFFFFB000u;
            *W(c->r[16] + 100) = ARG(0);
            *W(c->r[16] + 108) = 0xFFFFB000u;
            *W(c->r[16] + 96) = 0x10000;
            c->r[5] = 0xFFFFFD80u;
            ARG(0) = *B(c->r[16] + 11);
            *W(c->r[16] + 104) = c->r[5];
            if (ARG(0) != 0) {
                c->r[5] = *W(c->r[16] + 104);
                *W(c->r[16] + 96) = 0 - *W(c->r[16] + 96);
                ARG(0) = 0 - c->r[5];
                *W(c->r[16] + 104) = ARG(0);
            }
        }
        ARG(0) = c->r[16]; c->r[31] = 0x089ACE9Cu; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089ACEACu; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x089ACF04u; f_0887C614(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089ACF0Cu; f_08864740(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) >= 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089ACEECu; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    *B(c->r[16] + 235) = 0;
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    ARG(0) = c->r[16];
    c->r[5] = 0x21; c->r[31] = 0x089ACEDCu; f_0886163C(c);
    frame_s0_out(c);
}

/* (fighter): 0x088D3EC0; with bit 7 of +75 set 0x0886469C; else with +373 clear, +123 set, the press
 * 0x40 alone in bits 4..6 of +760 and no direction in +752 +7 one up, +123 cleared, +194 = 2, +235 = 1,
 * +11 = +697, 0x08863114, 0x0886CA2C (fighter, +194), +96 = 0x100000 (no drag), 0x088D3140 and the move
 * 0x20 by 0x08861674; otherwise with 0x0886BB1C holding +7 cleared and +567 = -1 (s0 kept, 0x20 frame). */
SFA_FUNC(089B8A30, press_40_dash_or_bb1c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x089B8A44u; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089B8A58u; f_0886469C(c);
        frame_s0_out(c);
        return;
    }
    int go = S8(c->r[16] + 373) == 0 && S8(c->r[16] + 123) != 0;
    if (go) {
        ARG(0) = *H(c->r[16] + 760) & 0x70;
        c->r[5] = 0x40;
        go = ARG(0) == c->r[5];
    }
    if (go) { ARG(0) = *H(c->r[16] + 752) & 0xF; go = ARG(0) == 0; }
    if (!go) {
        ARG(0) = c->r[16]; c->r[31] = 0x089B8AA0u; f_0886BB1C(c);
        ARG(0) = 0xFFFFFFFFu;
        if (c->r[2] != 0) {
            *B(c->r[16] + 7) = 0;
            *B(c->r[16] + 567) = 0xFF;
        }
        frame_s0_out(c);
        return;
    }
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *B(c->r[16] + 123) = 0;
    *B(c->r[16] + 194) = 2;
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    ARG(0) = c->r[16]; c->r[31] = 0x089B8AE0u; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x089B8AECu; f_0886CA2C(c);
    *W(c->r[16] + 96) = 0x100000;
    *W(c->r[16] + 104) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x089B8B00u; f_088D3140(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x20; c->r[31] = 0x089B8B0Cu; f_08861674(c);
    frame_s0_out(c);
}

void f_088D3B64(Cpu *c);

/* (fighter, panel): the panel's five halves +38..+46 from the fighter's +386 row of five bytes at
 * 0x08A12179 and five halves +48..+56 from its row of five halves at 0x08A1218E. */
SFA_FUNC(08839308, panel_rows_by_386) {
    c->r[6] = (uint32_t)S8(ARG(0) + 386);
    c->r[8] = c->r[6] << 2;
    c->r[6] = c->r[6] + c->r[8] + 0x08A12179u;
    for (int k = 0; k < 5; k++) {
        c->r[7] = (uint32_t)S8(c->r[6] + k);
        *H(c->r[5] + 38 + 2 * k) = (uint16_t)c->r[7];
    }
    c->r[6] = c->r[7];
    ARG(0) = (uint32_t)S8(ARG(0) + 386);
    c->r[7] = ARG(0) << 3;
    c->r[7] = ARG(0) + c->r[7];
    ARG(0) = ARG(0) + c->r[7] + 0x08A1218Eu;
    for (int k = 0; k < 4; k++) {
        c->r[6] = (uint32_t)S16(ARG(0) + 2 * k);
        *H(c->r[5] + 48 + 2 * k) = (uint16_t)c->r[6];
    }
    ARG(0) = (uint32_t)S16(ARG(0) + 8);
    *H(c->r[5] + 56) = (uint16_t)ARG(0);
}

/* (obj): +148 = 6, +86 = 0x1D and the sprite list at 0x08B023E4 (+156) built in twelve-byte pairs from
 * the half list at 0x09524AA0 until a negative one: each the second half of its entry in the table of the
 * current set (+856 of 0x09517A78) in 0x08A126B0 at (it, 0) and (it, 0), flagged 0x4000, the last flag
 * 0x8000 too; +112, +18 and +22 cleared, +82 = 3, +14 = 2 and 0x0882196C (obj, 0x08A126C8) (0x20
 * frame). */
SFA_FUNC(088407D0, build_sprite_pairs_23e4) {
    c->r[29] -= 0x20;
    c->r[5] = 6;
    c->r[6] = 0x1D;
    *W(ARG(0) + 148) = 6;
    *H(ARG(0) + 86) = 0x1D;
    c->r[10] = 0x08B023E4u;
    *W(ARG(0) + 156) = c->r[10];
    c->r[9] = 0x4000;
    *H(c->r[10] + 4) = 0x4000;
    *H(c->r[10] + 10) = 0x4000;
    c->r[8] = 0x09524AA0u;
    c->r[7] = (uint32_t)S16(c->r[8]);
    c->r[6] = 0x09517A78u;
    c->r[5] = 0x08A126B0u;
    *W(c->r[29] + 16) = c->r[31];
    while ((int32_t)c->r[7] >= 0) {
        c->r[11] = *W(((uint32_t)S8(c->r[6] + 856) << 2) + c->r[5]);
        c->r[7] = (uint32_t)S16(c->r[11] + (c->r[7] << 2) + 2);
        *H(c->r[10] + 2) = 0;
        *H(c->r[10]) = (uint16_t)c->r[7];
        *H(c->r[10] + 4) = (uint16_t)c->r[9];
        *H(c->r[10] + 6) = (uint16_t)c->r[7];
        *H(c->r[10] + 8) = 0;
        *H(c->r[10] + 10) = (uint16_t)c->r[9];
        c->r[8] += 2;
        c->r[10] += 0xC;
        c->r[7] = (uint32_t)S16(c->r[8]);
    }
    c->r[5] = *H(c->r[10] + 10);
    c->r[6] = 3;
    c->r[5] |= 0x8000;
    *H(c->r[10] + 10) = (uint16_t)c->r[5];
    *H(ARG(0) + 112) = 0;
    *H(ARG(0) + 82) = 3;
    *B(ARG(0) + 14) = 2;
    *H(ARG(0) + 18) = 0;
    *H(ARG(0) + 22) = 0;
    c->r[5] = 0x08A126C8u; c->r[31] = 0x088408A0u; f_0882196C(c);
    frame_out(c);
}

/* Two copies: the object (a0): +93 cleared; with its target's (+124) +1 set +93 = 1, the box at the target plus (dx, dy)
 * and the fades 0xFF / 0xFF / 0 with the first two rows 0x40 and none (+94 = 0) or 0, 0x20 and 0xFF. */
static void highlight_target_124_at(Cpu *c, uint32_t dx, uint32_t dy) {
    c->r[6] = *W(ARG(0) + 124);
    *B(ARG(0) + 93) = 0;
    c->r[5] = *B(c->r[6] + 1);
    c->r[7] = 1;
    if (c->r[5] == 0) return;
    c->r[5] = 0xFF;
    *B(ARG(0) + 93) = 1;
    for (int k = 0; k < 4; k++) {
        *B(ARG(0) + 36 + k) = 0xFF;
        *B(ARG(0) + 42 + k) = 0xFF;
        *B(ARG(0) + 48 + k) = 0;
    }
    c->r[7] = (uint32_t)S16(ARG(0) + 94);
    if (c->r[7] == 0) {
        for (int k = 0; k < 4; k++) {
            *B(ARG(0) + 42 + k) = 0x40;
            *B(ARG(0) + 48 + k) = 0;
        }
    } else {
        c->r[7] = 0x20;
        for (int k = 0; k < 4; k++) {
            *B(ARG(0) + 36 + k) = 0;
            *B(ARG(0) + 42 + k) = 0x20;
            *B(ARG(0) + 48 + k) = 0xFF;
        }
    }
    c->r[5] = (uint32_t)S16(c->r[6] + 18) + dx;
    *H(ARG(0) + 6) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[6] + 22) + dy;
    *H(ARG(0) + 10) = (uint16_t)c->r[5];
}

/* (fighter): 0x088D3EC0; at +77 (cleared) its held object (+228) goes one step on and is thrown (0x28000
 * forward with -0x2000 pull, up 0x40000) from 0x28 ahead (by +337) and 0x70 below; once bit 7 of +75 is
 * set +7 one up and 0x0886163C (fighter, 0) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089C6528, throw_held_228) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 228); c->r[31] = 0x089C6544u; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        *B(c->r[17] + 5) = (uint8_t)(*B(c->r[17] + 5) + 1);
        c->r[5] = 0x30000;
        *W(c->r[17] + 96) = 0x28000;
        *W(c->r[17] + 100) = 0x40000;
        *W(c->r[17] + 104) = 0;
        *W(c->r[17] + 108) = 0xFFFFE000u;
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        if (c->r[5] == 0) {
            *H(c->r[17] + 18) = (uint16_t)(ARG(0) + 0x28);
        } else {
            c->r[5] = *W(c->r[17] + 96);
            c->r[6] = *W(c->r[17] + 104);
            *H(c->r[17] + 18) = (uint16_t)(ARG(0) - 0x28);
            *W(c->r[17] + 96) = 0 - c->r[5];
            *W(c->r[17] + 104) = 0 - c->r[6];
        }
        ARG(0) = (uint32_t)S16(c->r[16] + 22) + 0x70;
        *H(c->r[17] + 22) = (uint16_t)ARG(0);
        *B(c->r[16] + 77) = 0;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *B(c->r[16] + 7) + 1;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0; c->r[31] = 0x089C65F0u; f_0886163C(c);
    }
    tail_s0_s1(c);
}

/* (obj): one step on (+4) with +78 = +3, 0x088D3B64 (obj, 0x08AB26B8, 0x14), its owner's (+88)
 * position, +13 (also into +12) and +11, +140 = 0x3C, +142 = -0x30, +143 = 7, +1 and +170 = 1, and the
 * owner's owner's +337 (+86) and +164 (s0..s2 kept, 0x20 frame). */
SFA_FUNC(089CAED0, start_26b8_by_owner) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = *W(c->r[17] + 88);
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    *B(c->r[16] + 78) = *B(c->r[16] + 3);
    ARG(0) = c->r[16];
    c->r[6] = 0x14;
    *W(c->r[29] + 28) = c->r[31];
    c->r[5] = 0x08AB26B8u; c->r[31] = 0x089CAF18u; f_088D3B64(c);
    *W(c->r[16] + 16) = *W(c->r[17] + 16);
    c->r[6] = c->r[17] + 0x14;
    c->r[5] = *W(c->r[6]);
    *W(c->r[16] + 20) = c->r[5];
    *B(c->r[16] + 12) = *B(c->r[17] + 13);
    *B(c->r[16] + 13) = *B(c->r[17] + 13);
    *B(c->r[16] + 11) = *B(c->r[17] + 11);
    *B(c->r[16] + 140) = 0x3C;
    c->r[6] = 0xFFFFFFD0u;
    *B(c->r[16] + 142) = 0xD0;
    *B(c->r[16] + 143) = 7;
    c->r[5] = 1;
    *B(c->r[16] + 1) = 1;
    *B(c->r[16] + 170) = 1;
    *H(c->r[16] + 86) = (uint16_t)S8(c->r[18] + 337);
    ARG(0) = *W(c->r[18] + 164);
    *W(c->r[16] + 164) = ARG(0);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (obj, area): a new object 0x08822EAC (0x4D, 2) owned by it (+88) facing the other way with +86 = 5,
 * its +148, +116 and +13 and +12 = -1, placed at random in the area's box (32-byte row of the +300
 * table of 0x09358BE0: centre +0 / +2, spread +4 / +6) by two draws of 0x08821368 (s0..s3 kept, 0x30
 * frame). */
SFA_FUNC(089DBF94, spawn_4d_random_in_area) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = c->r[5] & 0xFFFF;
    ARG(0) = 0x4D;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[31];
    c->r[5] = 2; c->r[31] = 0x089DBFC0u; f_08822EAC(c);
    c->r[17] = c->r[2];
    if (c->r[17] != 0) {
        *W(c->r[17] + 88) = c->r[16];
        ARG(0) = *B(c->r[16] + 11) ^ 1;
        c->r[5] = 5;
        *B(c->r[17] + 11) = (uint8_t)ARG(0);
        *H(c->r[17] + 86) = 5;
        *W(c->r[17] + 148) = *W(c->r[16] + 148);
        c->r[5] = 0x09360000u;
        ARG(0) = *W(0x09358BE0u + 300);
        c->r[5] = c->r[18] << 5;
        c->r[18] = ARG(0) + c->r[5]; c->r[31] = 0x089DC004u; f_08821368(c);
        ARG(0) = (uint32_t)S16(c->r[18] + 6);
        c->r[6] = (uint32_t)S16(c->r[18] + 2);
        c->r[5] = c->r[2] & ARG(0);
        ARG(0) = (uint32_t)((int32_t)ARG(0) >> 1);
        ARG(0) = c->r[5] - ARG(0);
        c->r[19] = ARG(0) + c->r[6]; c->r[31] = 0x089DC020u; f_08821368(c);
        ARG(0) = (uint32_t)S16(c->r[18] + 4);
        c->r[5] = (uint32_t)S16(c->r[18]);
        c->r[6] = c->r[2] & ARG(0);
        ARG(0) = (uint32_t)((int32_t)ARG(0) >> 1);
        ARG(0) = c->r[6] - ARG(0) + c->r[5];
        *H(c->r[17] + 18) = (uint16_t)ARG(0);
        *H(c->r[17] + 22) = (uint16_t)c->r[19];
        *B(c->r[17] + 116) = *B(c->r[16] + 116);
        c->r[5] = 0xFFFFFFFFu;
        *B(c->r[17] + 12) = 0xFF;
        ARG(0) = *B(c->r[16] + 13);
        *B(c->r[17] + 13) = (uint8_t)ARG(0);
    }
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

void f_0886B100(Cpu *c); void f_0887FD2C(Cpu *c); void f_0886E294(Cpu *c);

/* (obj): its target highlighted with the box at (0xA1, 0x3C) from it. */
SFA_FUNC(0884629C, highlight_target_124) {
    highlight_target_124_at(c, 0xA1, 0x3C);
}

/* (obj): its target highlighted with the box at (0xA0, 0x10) from it. */
SFA_FUNC(08846374, highlight_target_124_b) {
    highlight_target_124_at(c, 0xA0, 0x10);
}

/* (fighter): the move from +194 * 2 with the halves at 0x08A66CE8. */
SFA_FUNC(089201AC, start_move_by_290_508_430) {
    static const uint32_t b[3] = { 0x089201E4u, 0x089201F0u, 0x0892027Cu };
    start_move_by_290_508_430_at(c, 0, 0x08A66CE8u, b);
}

/* (fighter): the move from +194 * 2 + 6 with the halves at 0x08A66CEE. */
SFA_FUNC(089202CC, start_move_by_290_508_430_b) {
    static const uint32_t b[3] = { 0x08920304u, 0x08920310u, 0x089203A0u };
    start_move_by_290_508_430_at(c, 6, 0x08A66CEEu, b);
}

/* (obj): its y +10 = 0x79 with +1 of 0x09524A28 set (else 0x89); the fade bytes +48..+51 glow up by 2 to
 * 0xE0 and back down to 0x80, +131 the way. */
SFA_FUNC(0888A9E4, glow_48_80_e0) {
    c->r[7] = *B(0x09524A28u + 1);
    c->r[6] = *B(ARG(0) + 131);
    c->r[5] = *B(ARG(0) + 48);
    c->r[7] = c->r[7] != 0 ? 0x79 : 0x89;
    *H(ARG(0) + 10) = (uint16_t)c->r[7];
    if (c->r[6] != 0) {
        c->r[5] += 2;
        c->r[7] = (int32_t)c->r[5] < 225;
        if (c->r[7] == 0) {
            c->r[5] = c->r[6] ^ 1;
            c->r[6] = 0xE0;
            *B(ARG(0) + 131) = (uint8_t)c->r[5];
            for (int k = 0; k < 4; k++) *B(ARG(0) + 48 + k) = 0xE0;
            return;
        }
        c->r[6] = *B(ARG(0) + 49);
        c->r[7] = *B(ARG(0) + 50);
        *B(ARG(0) + 48) = (uint8_t)c->r[5];
        c->r[5] = c->r[6] + 2;
        c->r[6] = *B(ARG(0) + 51);
        *B(ARG(0) + 49) = (uint8_t)c->r[5];
        c->r[5] = c->r[7] + 2;
        *B(ARG(0) + 50) = (uint8_t)c->r[5];
        c->r[5] = c->r[6] + 2;
        *B(ARG(0) + 51) = (uint8_t)c->r[5];
        return;
    }
    c->r[5] -= 2;
    c->r[7] = (int32_t)c->r[5] < 128;
    if (c->r[7] != 0) {
        c->r[5] = c->r[6] ^ 1;
        c->r[6] = 0x80;
        *B(ARG(0) + 131) = (uint8_t)c->r[5];
        for (int k = 0; k < 4; k++) *B(ARG(0) + 48 + k) = 0x80;
        return;
    }
    c->r[6] = *B(ARG(0) + 49);
    c->r[7] = *B(ARG(0) + 50);
    *B(ARG(0) + 48) = (uint8_t)c->r[5];
    c->r[5] = c->r[6] - 2;
    c->r[6] = *B(ARG(0) + 51);
    *B(ARG(0) + 49) = (uint8_t)c->r[5];
    c->r[5] = c->r[7] - 2;
    *B(ARG(0) + 50) = (uint8_t)c->r[5];
    c->r[5] = c->r[6] - 2;
    *B(ARG(0) + 51) = (uint8_t)c->r[5];
}

/* Two copies: the fighter (a0): +235 and +7 = 1, +11 = +697 and 0x08863114; side 1 with bit 1 of +290 dashes (+7 = 2,
 * 0x0886CA2C (fighter, 1), the move 0x1E); else 0x0886CA2C (fighter, +194) and the move +194 * 2, one
 * more when the side's half in the table is below +508 (with +373 set or +386 not positive), else when
 * bit 0 of +290 is clear, by 0x08861674 (s0, s1 kept, 0x20 frame). */
static void start_move_by_table_290_at(Cpu *c, uint32_t table, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 7) = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_08863114(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = ARG(0);
    if (ARG(0) == c->r[17] && (*H(c->r[16] + 290) & 2) != 0) {
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16];
        c->r[5] = 1; c->r[31] = b[1]; f_0886CA2C(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x1E; c->r[31] = b[2]; f_08861674(c);
        tail_s0_s1(c);
        return;
    }
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = b[3]; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = (uint32_t)S8(c->r[16] + 373);
    c->r[5] = ARG(0) << 1;
    int strong;
    if (c->r[6] == 0 && (int32_t)S8(c->r[16] + 386) > 0) {
        c->r[6] = (uint32_t)S8(c->r[16] + 386);
        ARG(0) = *H(c->r[16] + 290) & 1;
        strong = ARG(0) == 0;
    } else {
        c->r[6] = (uint32_t)S16(c->r[16] + 508);
        ARG(0) = (int32_t)S16(ARG(0) * 2 + table) < (int32_t)c->r[6];
        strong = ARG(0) != 0;
    }
    if (strong) c->r[5] += 1;
    c->r[5] &= 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = b[4]; f_08861674(c);
    tail_s0_s1(c);
}

/* Two copies: the fighter (a0): at step 0 +7 = 1, +262 = 1, 0x0886CA2C (fighter, 6), 0x0887DD30 (fighter, 0x51) and with
 * 0x0886B100 (fighter, +194 + 0x56) the move 1, else +7 = 2 and the move 0x30; at step 1 with +77 set +7
 * = 2, the opponent's (+92) +698 = 1 and 0x0886B144 (fighter, +194 + 0x56), and 0x08861848; at step 2
 * once bit 7 of +75 is set +262 cleared and 0x0886469C, else 0x08861848; then 0x0886DDCC (s0 kept, 0x20
 * frame). */
static void hit_steps_56_ddcc_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 1;
    if (c->r[5] == 0) {
        *B(c->r[16] + 7) = 1;
        *B(c->r[16] + 262) = 1;
        ARG(0) = c->r[16];
        c->r[5] = 6; c->r[31] = b[0]; f_0886CA2C(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x51; c->r[31] = b[1]; f_0887DD30(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 194) + 0x56;
        ARG(0) = c->r[16]; c->r[31] = b[2]; f_0886B100(c);
        int ok = c->r[2] != 0;
        ARG(0) = c->r[16];
        if (ok) {
            c->r[5] = 1; c->r[31] = b[3]; f_088616EC(c);
        } else {
            *B(c->r[16] + 7) = 2;
            ARG(0) = c->r[16];
            c->r[5] = 0x30; c->r[31] = b[4]; f_088616EC(c);
        }
    } else if (c->r[5] == ARG(0)) {
        c->r[6] = (uint32_t)S8(c->r[16] + 77);
        c->r[5] += 1;
        if (c->r[6] == 0) {
            ARG(0) = c->r[16]; c->r[31] = b[5]; f_08861848(c);
        } else {
            c->r[6] = *W(c->r[16] + 92);
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            *B(c->r[6] + 698) = 1;
            c->r[5] = (uint32_t)S8(c->r[16] + 194) + 0x56;
            ARG(0) = c->r[16]; c->r[31] = b[6]; f_0886B144(c);
            ARG(0) = c->r[16]; c->r[31] = b[7]; f_08861848(c);
        }
    } else {
        ARG(0) = 2;
        if (c->r[5] == ARG(0)) {
            ARG(0) = (uint32_t)S8(c->r[16] + 75);
            if ((int32_t)ARG(0) < 0) {
                *B(c->r[16] + 262) = 0;
                ARG(0) = c->r[16]; c->r[31] = b[8]; f_0886469C(c);
            } else {
                ARG(0) = c->r[16]; c->r[31] = b[9]; f_08861848(c);
            }
        }
    }
    ARG(0) = c->r[16]; c->r[31] = b[10]; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848; with +77 clear +7 one up, +73 = 1, +573 cleared (4 with +237 negative after
 * 0x0886E294), +237 cleared, the jump (0x80000 its way with -0x8000 drag, up 0x80000 with -0x6000 pull)
 * and the move 0x23; with +77 set and not 2 it is 2, +237 = 1 or -1 by +81 and 0x0887FD2C (fighter,
 * -0x1F, 0x2E) (s0 kept, 0x20 frame). */
SFA_FUNC(0891A384, jump_23_or_fd2c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x0891A398u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = ARG(0);
    if (ARG(0) != 0) {
        ARG(0) = 2;
        if (c->r[5] == ARG(0)) { frame_s0_out(c); return; }
        *B(c->r[16] + 77) = 2;
        c->r[5] = 0xFFFFFFFFu;
        ARG(0) = (uint32_t)S8(c->r[16] + 81);
        *B(c->r[16] + 237) = 0xFF;
        if (ARG(0) != 0) { ARG(0) = 1; *B(c->r[16] + 237) = 1; }
        ARG(0) = c->r[16];
        c->r[5] = 0xFFFFFFE1u;
        c->r[6] = 0x2E; c->r[31] = 0x0891A460u; f_0887FD2C(c);
        frame_s0_out(c);
        return;
    }
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    c->r[5] = 1;
    *B(c->r[16] + 73) = 1;
    *B(c->r[16] + 573) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x0891A3C4u; f_0886E294(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 237);
    int neg = (int32_t)ARG(0) < 0;
    ARG(0) = 4;
    if (neg) *B(c->r[16] + 573) = 4;
    *B(c->r[16] + 237) = 0;
    *W(c->r[16] + 96) = 0x80000;
    *W(c->r[16] + 104) = 0xFFFF8000u;
    *W(c->r[16] + 100) = 0x80000;
    c->r[5] = 0xFFFFA000u;
    ARG(0) = *B(c->r[16] + 11);
    *W(c->r[16] + 108) = c->r[5];
    if (ARG(0) == 0) {
        c->r[5] = *W(c->r[16] + 104);
        *W(c->r[16] + 96) = 0 - *W(c->r[16] + 96);
        ARG(0) = 0 - c->r[5];
        *W(c->r[16] + 104) = ARG(0);
    }
    ARG(0) = c->r[16];
    c->r[5] = 0x23; c->r[31] = 0x0891A420u; f_088616EC(c);
    frame_s0_out(c);
}

void f_0894CBCC(Cpu *c); void f_0894CAF4(Cpu *c); void f_0886C2B4(Cpu *c); void f_0886DD68(Cpu *c);
void f_0886C9F0(Cpu *c); void f_0886C7E4(Cpu *c); void f_08821368(Cpu *c);

/* (fighter): the hit steps with the move set 0x56. */
SFA_FUNC(0890C314, hit_steps_56_ddcc) {
    static const uint32_t b[11] = { 0x0890C348u, 0x0890C354u, 0x0890C364u, 0x0890C390u, 0x0890C380u, 0x0890C3B4u,
                                    0x0890C3D8u, 0x0890C3E0u, 0x0890C414u, 0x0890C404u, 0x0890C41Cu };
    hit_steps_56_ddcc_at(c, b);
}

/* (fighter): the same as 0x0890C314. */
SFA_FUNC(08955F50, hit_steps_56_ddcc_b) {
    static const uint32_t b[11] = { 0x08955F84u, 0x08955F90u, 0x08955FA0u, 0x08955FCCu, 0x08955FBCu, 0x08955FF0u,
                                    0x08956014u, 0x0895601Cu, 0x08956050u, 0x08956040u, 0x08956058u };
    hit_steps_56_ddcc_at(c, b);
}

/* (fighter): 0x08861848; with +77 clear +78 and +123 cleared, +7 one up, +73 = 1, a turn (+11) by bit 1
 * of +752 (or by chance from 0x08821368 with +373 set), and the leap at the 0x08821330 object (0x180 to
 * its side when facing left) over (0x18 - +194 * 4) steps, up 0xA5000 with -0x8000 pull (s0 kept, 0x20
 * frame). */
SFA_FUNC(0894A600, leap_at_1330_by_side) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x0894A614u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) { frame_s0_out(c); return; }
    *B(c->r[16] + 78) = 0;
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *B(c->r[16] + 123) = 0;
    ARG(0) = 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 73) = 1;
    int turn;
    if (c->r[5] == 0) {
        ARG(0) = *H(c->r[16] + 752) & 2;
        turn = ARG(0) != 0;
    } else {
        c->r[31] = 0x0894A66Cu; f_08821368(c);
        ARG(0) = c->r[2] & 1;
        turn = ARG(0) != 0;
    }
    if (turn) *B(c->r[16] + 11) = (uint8_t)(*B(c->r[16] + 11) ^ 1);
    ARG(0) = c->r[16]; c->r[31] = 0x0894A68Cu; f_08821330(c);
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = *W(c->r[2] + 16);
    if (c->r[5] == 0) { c->r[5] = 0x1800000; ARG(0) += c->r[5]; }
    c->r[5] = *W(c->r[16] + 16);
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) -= c->r[5];
    c->r[5] = 0x18 - (c->r[6] << 2);
    c->r[6] = 0x18;
    DIV(c, ARG(0), c->r[5]);
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0xA5000;
    c->r[5] = 0xFFFF8000u;
    *W(c->r[16] + 100) = 0xA5000;
    *W(c->r[16] + 108) = 0xFFFF8000u;
    ARG(0) = c->lo;
    *W(c->r[16] + 96) = ARG(0);
    frame_s0_out(c);
}

/* (fighter): once bit 7 of +75 is set the opponent's (+92) +543 = 5 and 0x0894CBCC; before that (look
 * +338 not 0x11) at step 0 +7 = 1 and speed (0x50000, -0x3000), 0x08861848, 0x0894CAF4 with bit 7 of +77
 * clear, and the low bits of +77 nudge x its way (keeping bit 7); with look 0x11 just 0x08861848 (s0 kept,
 * 0x20 frame). */
SFA_FUNC(0894C33C, slide_by_77_or_cbcc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 92);
    c->r[6] = (uint32_t)S8(c->r[16] + 338);
    c->r[7] = 0x11;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if (c->r[6] == c->r[7]) {
        int go = (int32_t)ARG(0) < 0;
        ARG(0) = 5;
        if (go) {
            *B(c->r[5] + 543) = 5;
            ARG(0) = c->r[16]; c->r[31] = 0x0894C384u; f_0894CBCC(c);
        } else {
            ARG(0) = c->r[16]; c->r[31] = 0x0894C370u; f_08861848(c);
        }
        frame_s0_out(c);
        return;
    }
    c->r[6] = *B(c->r[16] + 7);
    int first = c->r[6] == 0;
    c->r[6] += 1;
    if (first) {
        *B(c->r[16] + 7) = (uint8_t)c->r[6];
        c->r[6] = 0x50000;
        c->r[7] = 0xFFFFD000u;
        *W(c->r[16] + 96) = 0x50000;
        *W(c->r[16] + 104) = 0xFFFFD000u;
        *W(c->r[16] + 100) = 0;
        *W(c->r[16] + 108) = 0;
    }
    int go = (int32_t)ARG(0) < 0;
    ARG(0) = 5;
    if (go) {
        *B(c->r[5] + 543) = 5;
        ARG(0) = c->r[16]; c->r[31] = 0x0894C3C8u; f_0894CBCC(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0894C3D8u; f_08861848(c);
    c->r[6] = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = c->r[6] & 0x7F;
    if ((int32_t)c->r[6] >= 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0894C3ECu; f_0894CAF4(c);
        c->r[6] = (uint32_t)S8(c->r[16] + 77);
        c->r[5] = c->r[6] & 0x7F;
    }
    if (c->r[5] != 0) {
        c->r[7] = *B(c->r[16] + 11);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = c->r[7] != 0 ? ARG(0) + c->r[5] : ARG(0) - c->r[5];
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        ARG(0) = c->r[6] & 0x80;
        *B(c->r[16] + 77) = (uint8_t)ARG(0);
    }
    frame_s0_out(c);
}

static void start_dd68_step_180_at(Cpu *c, uint32_t ra) {
    ARG(0) = 1;
    *B(c->r[16] + 4) = 1;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 8;
    *B(c->r[16] + 7) = 0;
    ARG(0) = 8;
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 236) = 8;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    ARG(0) = c->r[16]; c->r[31] = ra; f_0886DD68(c);
    c->r[2] = 1;
}

/* (fighter): r2 = 1 when, with +634 clear and +366 at least 72, the air check 0x0886C2B4 (with +251
 * clear) or the ground checks 0x0886C9F0 and 0x0886C7E4 hold: then step 1.0.8.0 with +236 = 8, +11 =
 * +697 and 0x0886DD68; else r2 = 0 (s0 kept, 0x20 frame). */
SFA_FUNC(089585A4, try_start_step_180) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 634);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[2] = 0;
    if (c->r[5] == 0) {
        ARG(0) = ((uint32_t)S16(c->r[16] + 366) & 0xFFFF) < 72;
        if (ARG(0) == 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 73);
            if (ARG(0) != 0) {
                ARG(0) = (uint32_t)S8(c->r[16] + 251);
                if (ARG(0) == 0) {
                    ARG(0) = c->r[16]; c->r[31] = 0x089585F0u; f_0886C2B4(c);
                    int ok = c->r[2] != 0;
                    ARG(0) = 1;
                    c->r[2] = 0;
                    if (ok) start_dd68_step_180_at(c, 0x08958624u);
                }
            } else {
                ARG(0) = c->r[16]; c->r[31] = 0x08958640u; f_0886C9F0(c);
                if (c->r[2] != 0) {
                    ARG(0) = c->r[16]; c->r[31] = 0x08958650u; f_0886C7E4(c);
                    int ok = c->r[2] != 0;
                    ARG(0) = 1;
                    c->r[2] = 0;
                    if (ok) start_dd68_step_180_at(c, 0x08958684u);
                } else {
                    c->r[2] = 0;
                }
            }
        }
    }
    frame_s0_out(c);
}

/* (fighter): with +77 set +7 one up and a new object 0x08822D2C (fighter, 5, 0) it owns (+88) with its
 * +122, +121, +255 = 5, +346 the side and +347 cleared, +14, +337 (+86), +164, +11, +38, position and +112
 * cleared; then +0x53 the side's byte at 0x08A8B82C; and 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(08967D40, spawn_5_count_b82c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 7) + 1;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 5;
        c->r[6] = 0; c->r[31] = 0x08967D74u; f_08822D2C(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            *B(ARG(0) + 122) = *B(c->r[16] + 122);
            c->r[6] = 5;
            *B(ARG(0) + 121) = *B(c->r[16] + 121);
            *B(ARG(0) + 255) = 5;
            *B(ARG(0) + 346) = *B(c->r[16] + 194);
            *B(ARG(0) + 347) = 0;
            *B(ARG(0) + 14) = *B(c->r[16] + 14);
            *H(ARG(0) + 86) = (uint16_t)S8(c->r[16] + 337);
            *W(ARG(0) + 164) = *W(c->r[16] + 164);
            *B(ARG(0) + 11) = *B(c->r[16] + 11);
            *H(ARG(0) + 38) = *H(c->r[16] + 38);
            *H(ARG(0) + 18) = *H(c->r[16] + 18);
            c->r[5] = (uint32_t)S16(c->r[16] + 22);
            *H(ARG(0) + 112) = 0;
            *H(ARG(0) + 22) = (uint16_t)c->r[5];
            *W(ARG(0) + 88) = c->r[16];
        }
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 0x08A8B82Cu;
        ARG(0) = (uint32_t)S8(ARG(0) + c->r[5]);
        c->r[5] = c->r[16] + 0x52;
        *B(c->r[5] + 1) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08967E10u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): +7 one up, +11 = +697, +235 = 1, 0x08863114 and 0x0886CA2C (fighter, +194); then the move
 * +194 * 2 + 6 by 0x08861674, one more when +373 is set or +386 is not 1 and the side's half at
 * 0x08A8DD9C is below +508, else when bit 0 of +290 is clear (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0896C084, start_move_6_by_dd9c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0896C0BCu; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x0896C0C8u; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194) << 1;
    uint32_t ra;
    int strong;
    if (S8(c->r[16] + 373) == 0 && (uint32_t)S8(c->r[16] + 386) == c->r[17]) {
        c->r[5] = *H(c->r[16] + 290) & 1;
        strong = c->r[5] == 0;
        ra = strong ? 0x0896C104u : 0x0896C118u;
    } else {
        c->r[6] = (uint32_t)S16(c->r[16] + 508) & 0xFFFF;
        c->r[5] = *H(ARG(0) + 0x08A8DD9Cu);
        strong = (int32_t)c->r[5] < (int32_t)c->r[6];
        ra = strong ? 0x0896C168u : 0x0896C154u;
    }
    c->r[5] = (ARG(0) + (strong ? 7 : 6)) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = ra; f_08861674(c);
    tail_s0_s1(c);
}

void f_08863A50(Cpu *c); void f_08837098(Cpu *c); void f_0886AE04(Cpu *c); void f_0886BF84(Cpu *c);
void f_0886DB94(Cpu *c); void f_08881F70(Cpu *c);

/* (fighter): the start with the halves at 0x08A49620. */
SFA_FUNC(088F6AF4, start_move_by_9620_290) {
    static const uint32_t b[5] = { 0x088F6B24u, 0x088F6B54u, 0x088F6B60u, 0x088F6B70u, 0x088F6BD4u };
    start_move_by_table_290_at(c, 0x08A49620u, b);
}

/* (fighter): the start with the halves at 0x08AA29FC. */
SFA_FUNC(089A9F04, start_move_by_29fc_290) {
    static const uint32_t b[5] = { 0x089A9F34u, 0x089A9F64u, 0x089A9F70u, 0x089A9F80u, 0x089A9FE4u };
    start_move_by_table_290_at(c, 0x08AA29FCu, b);
}

/* (fighter): +7 = 3, +235 = 1, 0x08863A50 and 0x0886CA2C (fighter, +194); in the air (+78) with bit 2 of
 * +290 the move 0x21 for side 0 with +193 set or 0x20 for side 2 without; else the move side + 0x12
 * (0x18 in the air), 3 more with +193 set, by 0x08861674 (s0 kept, 0x20 frame). */
SFA_FUNC(0897323C, start_move_12_18_or_20_21) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 3;
    c->r[5] = 1;
    *B(c->r[16] + 7) = 3;
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08973264u; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x08973270u; f_0886CA2C(c);
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    if (c->r[6] != 0) {
        c->r[7] = 2;
        uint32_t special = 0;
        if (ARG(0) != 0) {
            if (c->r[5] == 0 && (*H(c->r[16] + 290) & 4) != 0) special = 0x21;
        } else {
            if (c->r[5] == c->r[7] && (*H(c->r[16] + 290) & 4) != 0) special = 0x20;
        }
        if (special) {
            c->r[7] = *H(c->r[16] + 290) & 4;
            ARG(0) = c->r[16];
            c->r[5] = special; c->r[31] = special == 0x21 ? 0x089732F4u : 0x089732C0u; f_08861674(c);
            frame_s0_out(c);
            return;
        }
    }
    c->r[7] = c->r[6];
    c->r[6] = c->r[7] != 0 ? 0x18 : 0x12;
    c->r[7] = ARG(0);
    ARG(0) = c->r[7] != 0 ? (c->r[6] + 3) & 0xFFFF : c->r[6];
    c->r[5] = (c->r[5] + ARG(0)) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x0897332Cu; f_08861674(c);
    frame_s0_out(c);
}

/* (fighter): +7 one up, +262 = 1, turned (+11) and moved 0x50 its new way, +0x340 and +123 cleared,
 * +0x33E the side's half at 0x08A945F4, the speeds from the side's row of four words at 0x08A945C4,
 * 0x0886CA2C (fighter, 7), 0x08837098, 0x0887C408 (fighter, +337, 0x20E) and the move 0x1D (s0 kept,
 * 0x20 frame). */
SFA_FUNC(089852A4, turn_launch_45c4_1d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 11) ^ 1;
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    c->r[6] = 1;
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    c->r[5] = *B(c->r[16] + 11);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[5] != 0 ? 0x50 : 0xFFFFFFB0u;
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    c->r[6] = c->r[16] + 0x33C;
    *H(c->r[16] + 18) = (uint16_t)(c->r[5] + ARG(0));
    *B(c->r[6] + 4) = 0;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[7] = 0x08A945F4u;
    *B(c->r[16] + 123) = 0;
    c->r[5] = (uint32_t)S16(ARG(0) * 2 + c->r[7]);
    *H(c->r[6] + 2) = (uint16_t)c->r[5];
    c->r[5] = (ARG(0) << 4) + 0x08A945C4u;
    *W(c->r[16] + 96) = *W(c->r[5]);
    *W(c->r[16] + 100) = *W(c->r[5] + 4);
    *W(c->r[16] + 104) = *W(c->r[5] + 8);
    c->r[6] = *W(c->r[5] + 12);
    ARG(0) = c->r[16];
    c->r[5] = 7;
    *W(c->r[16] + 108) = c->r[6];
    c->r[31] = 0x08985358u; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08985360u; f_08837098(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    ARG(0) = c->r[16];
    c->r[6] = 0x20E; c->r[31] = 0x08985370u; f_0887C408(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x1D; c->r[31] = 0x0898537Cu; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): the special 0x0886AE04 (fighter, 0x53, or 0x54 with +193 set); failing +7 = 1 and the move
 * 0x13; else it faces away from the layer 0x092E88A0 when beyond its x + 0xC0 (as halves, with +373 set)
 * or by bits 0..1 of +362 (bit 0 set faces left), then +7 = 2 and the move 3 with +193 set, else +7 = 6
 * and the move 2 (s0 kept, 0x20 frame). */
SFA_FUNC(0899C93C, special_53_54_face_3_2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = S8(c->r[16] + 193) != 0 ? 0x54 : 0x53;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0899C968u; f_0886AE04(c);
    ARG(0) = 1;
    if (c->r[2] == 0) {
        *B(c->r[16] + 7) = 1;
        ARG(0) = c->r[16];
        c->r[5] = 0x13; c->r[31] = 0x0899CA28u; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    if (S8(c->r[16] + 373) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0899C984u; f_08821330(c);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = ((uint32_t)S16(0x092E88A0u + 18) + 0xC0) & 0xFFFF;
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
        if (ARG(0) != 0) *B(c->r[16] + 11) = 0;
        else { ARG(0) = 1; *B(c->r[16] + 11) = 1; }
    } else {
        ARG(0) = *H(c->r[16] + 362);
        c->r[6] = ARG(0) & 3;
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
        if (c->r[6] != 0) {
            ARG(0) &= 1;
            *B(c->r[16] + 11) = 0;
            if (ARG(0) != 0) { ARG(0) = 1; *B(c->r[16] + 11) = 1; }
        }
    }
    int air = c->r[5] != 0;
    ARG(0) = 6;
    if (air) {
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16];
        c->r[5] = 3; c->r[31] = 0x0899C9F8u; f_088616EC(c);
    } else {
        *B(c->r[16] + 7) = 6;
        ARG(0) = c->r[16];
        c->r[5] = 2; c->r[31] = 0x0899CA10u; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* (fighter): r2 = 1 when it can start step 1.0.7.0: with +251 set only while +536 is below 2 (else with
 * +536 clear), in the air (+73) by 0x0886C2B4 while over 0x30 above the floor +132 (+236 = 4), on the
 * ground by 0x0886BF84 (+236 = 1, +11 = +697); then +235 = 1 and 0x0886DB94; else r2 = 0 (s0, s1 kept,
 * 0x20 frame). */
SFA_FUNC(089AB108, try_start_step_170) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 251);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = *B(c->r[16] + 536);
    int ok = c->r[5] != 0 ? (int32_t)ARG(0) < 2 : ARG(0) == 0;
    if (c->r[5] != 0) ARG(0) = (int32_t)ARG(0) < 2;
    if (!ok) { c->r[2] = 0; tail_s0_s1(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 73);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089AB170u; f_0886C2B4(c);
        if (c->r[2] == 0) { c->r[2] = 0; tail_s0_s1(c); return; }
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = (int32_t)((uint32_t)S16(c->r[16] + 132) + 0x30) < (int32_t)c->r[5];
        int high = ARG(0) != 0;
        ARG(0) = 4;
        if (!high) { c->r[2] = 0; tail_s0_s1(c); return; }
        *B(c->r[16] + 236) = 4;
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x089AB1A8u; f_0886BF84(c);
        ARG(0) = 1;
        if (c->r[2] == 0) { c->r[2] = 0; tail_s0_s1(c); return; }
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 236) = 1;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
    }
    c->r[5] = 1;
    ARG(0) = 7;
    *B(c->r[16] + 4) = 1;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 7;
    c->r[17] = 1;
    *B(c->r[16] + 7) = 0;
    *B(c->r[16] + 235) = 1;
    ARG(0) = c->r[16]; c->r[31] = 0x089AB1E4u; f_0886DB94(c);
    c->r[2] = c->r[17];
    tail_s0_s1(c);
}

/* (fighter): unless bit 0..1 of +32 of 0x08E75910 is set, 0x0886E3CC (fighter, 7, 4) and the two (three
 * with +77 set) parts by 0x08881F70 nudged in x by the halves at 0x08AA2C54 (0x08AA2C58 with +77 set)
 * from the last, its way (s0..s3 kept, 0x30 frame). */
SFA_FUNC(089ADF4C, nudge_parts_2c54) {
    c->r[29] -= 0x30;
    c->r[5] = *B(0x08E75910u + 32);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 3;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[31];
    int skip = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!skip) {
        c->r[5] = 7;
        c->r[6] = 4; c->r[31] = 0x089ADF8Cu; f_0886E3CC(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        c->r[18] = ARG(0) != 0 ? 2 : 1;
        c->r[19] = c->r[18];
        c->r[17] = c->r[18] + c->r[18];
        if ((int32_t)c->r[19] >= 0) {
            c->r[18] = c->r[17] + 0x08AA2C58u;
            c->r[17] = c->r[17] + 0x08AA2C54u;
            do {
                ARG(0) = c->r[16]; c->r[31] = 0x089ADFC8u; f_08881F70(c);
                c->r[6] = c->r[2];
                if (c->r[6] == 0) break;
                ARG(0) = (uint32_t)S8(c->r[16] + 77);
                c->r[5] = ARG(0) == 0 ? (uint32_t)S16(c->r[17]) : (uint32_t)S16(c->r[18]);
                c->r[7] = *B(c->r[16] + 11);
                ARG(0) = c->r[7] != 0 ? (uint32_t)(int32_t)(int16_t)(0 - c->r[5]) : c->r[5];
                c->r[5] = (uint32_t)S16(c->r[6] + 18);
                c->r[19] -= 1;
                ARG(0) = c->r[5] + ARG(0);
                *H(c->r[6] + 18) = (uint16_t)ARG(0);
                c->r[18] -= 2;
                c->r[17] -= 2;
            } while ((int32_t)c->r[19] >= 0);
        }
    }
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

void f_0885B640(Cpu *c); void f_08866824(Cpu *c); void f_08862164(Cpu *c); void f_08863B40(Cpu *c);
void f_08863D4C(Cpu *c); void f_088639C0(Cpu *c); void f_088639CC(Cpu *c); void f_08861E94(Cpu *c);
void f_08861EDC(Cpu *c); void f_08862484(Cpu *c); void f_088628EC(Cpu *c); void f_088623BC(Cpu *c);
void f_0887684C(Cpu *c); void f_088768F0(Cpu *c); void f_08821384(Cpu *c);

/* (fighter): with +373 set 0x0885B640; else the first of these checks that holds runs its action:
 * 0x08866824 (fighter, 0) → 0x08862164, 0x08863B40 → 0x08863D4C, 0x088639C0 → 0x088639CC, 0x08861E94 →
 * 0x08861EDC, 0x08862484 → 0x088628EC; failing 0x088623BC too +7 cleared and 0x0886163C (fighter, +77 +
 * 0xA); else 0x08864740 with bit 7 of +75 set, or +11 = +697 and 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0885B6A0, idle_checks_6824_23bc) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0885B7C4u; f_0885B640(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = c->r[16];
    c->r[5] = 0; c->r[31] = 0x0885B6C4u; f_08866824(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0885B6D4u; f_08862164(c); frame_s0_out(c); return; }
    ARG(0) = c->r[16]; c->r[31] = 0x0885B6E4u; f_08863B40(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0885B6F4u; f_08863D4C(c); frame_s0_out(c); return; }
    ARG(0) = c->r[16]; c->r[31] = 0x0885B704u; f_088639C0(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0885B714u; f_088639CC(c); frame_s0_out(c); return; }
    ARG(0) = c->r[16]; c->r[31] = 0x0885B724u; f_08861E94(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0885B734u; f_08861EDC(c); frame_s0_out(c); return; }
    ARG(0) = c->r[16]; c->r[31] = 0x0885B744u; f_08862484(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0885B754u; f_088628EC(c); frame_s0_out(c); return; }
    ARG(0) = c->r[16]; c->r[31] = 0x0885B764u; f_088623BC(c);
    if (c->r[2] == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        *B(c->r[16] + 7) = 0;
        c->r[5] = (ARG(0) + 0xA) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x0885B784u; f_0886163C(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0885B7A0u; f_08864740(c);
    } else {
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        ARG(0) = c->r[16];
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        c->r[31] = 0x0885B7B4u; f_08861848(c);
    }
    frame_s0_out(c);
}

/* Two copies: the grab pose (fighter a0 holding its opponent +92 while that is grabbed, +135): the
 * offset (+0, +2) and flags (+4) of the hold entry for the step +8 of its +296 entry in the opponent's
 * +338 list of the +36 table of its +416 data; the held one (or, the other way, the fighter) placed at
 * the other's position plus the offset, the opponent's +261 = -1 for negative flags, and its facing +11
 * = ours with the low two flag bits. */
static void hold_by_entry_at(Cpu *c, int place_opp) {
    c->r[5] = (uint32_t)S8(ARG(0) + 135);
    c->r[6] = *W(ARG(0) + 92);
    if (c->r[5] == 0) return;
    c->r[5] = *W(ARG(0) + 296);
    c->r[7] = *W(ARG(0) + 416);
    c->r[5] = *B(c->r[5] + 8);
    c->r[8] = (uint32_t)S8(c->r[6] + 338) << 2;
    c->r[7] = *W(c->r[7] + 36);
    c->r[5] = (uint32_t)(int32_t)(int16_t)(c->r[5] << 2);
    c->r[7] = *W(c->r[7] + c->r[8]);
    c->r[5] += c->r[5];
    c->r[9] = c->r[7] + c->r[5];
    c->r[5] = c->r[9] + 2;
    c->r[8] = (uint32_t)S16(c->r[5]);
    c->r[9] = (uint32_t)S16(c->r[9]);
    c->r[10] = *B(ARG(0) + 11);
    c->r[5] += 2;
    if (place_opp) {
        c->r[7] = (uint32_t)S16(ARG(0) + 18);
        c->r[7] = c->r[10] != 0 ? c->r[7] - c->r[9] : c->r[7] + c->r[9];
        *H(c->r[6] + 18) = (uint16_t)c->r[7];
        c->r[7] = (uint32_t)S16(ARG(0) + 22) + c->r[8];
        *H(c->r[6] + 22) = (uint16_t)c->r[7];
    } else {
        c->r[7] = (uint32_t)S16(c->r[6] + 18);
        c->r[7] = c->r[10] != 0 ? c->r[7] + c->r[9] : c->r[7] - c->r[9];
        *H(ARG(0) + 18) = (uint16_t)c->r[7];
        c->r[7] = (uint32_t)S16(c->r[6] + 22) + c->r[8];
        *H(ARG(0) + 22) = (uint16_t)c->r[7];
    }
    c->r[7] = (uint32_t)S16(c->r[5]);
    int neg = (int32_t)c->r[7] < 0;
    c->r[7] = 0xFFFFFFFFu;
    *B(c->r[6] + 261) = neg ? 0xFF : 0;
    ARG(0) = *B(ARG(0) + 11);
    c->r[5] = (uint32_t)S16(c->r[5]);
    c->r[7] = ARG(0) & 0xFF;
    ARG(0) = c->r[5] & 3;
    c->r[5] = (uint32_t)((int32_t)(c->r[7] << 16) >> 16);
    ARG(0) = c->r[5] ^ ARG(0);
    *B(c->r[6] + 11) = (uint8_t)ARG(0);
}

/* (fighter): the held opponent placed by the hold entry. */
SFA_FUNC(0886DFC4, hold_place_opp_by_entry) {
    hold_by_entry_at(c, 1);
}

/* (fighter): the fighter placed by its hold entry against the opponent. */
SFA_FUNC(0886E0A0, hold_place_self_by_entry) {
    hold_by_entry_at(c, 0);
}

/* (obj): with no shake (+37 and +78 of 0x092E1228 clear) at look 4 or 1 it falls (by its speed) until
 * within 0x10 of the floor +132, then lands (step 2.0.0.0, y the floor) with 0x0887684C (obj, 0x10); other
 * looks just move; then 0x088768F0 and 0x08821384; and 0x08821424 (s0 kept, 0x20 frame). */
SFA_FUNC(089AF46C, fall_land_684c_by_look) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(0x092E1228u + 37);
    c->r[5] = (uint32_t)S8(0x092E1228u + 78);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] | c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 3);
        c->r[5] = 4;
        int fall = ARG(0) == c->r[5];
        c->r[5] = 1;
        if (!fall) fall = ARG(0) == c->r[5];
        int land = 0;
        if (fall) {
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            c->r[5] = (uint32_t)S16(c->r[16] + 22);
            c->r[6] = ARG(0) + 0x10;
            c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
            land = c->r[5] == 0;
            c->r[5] = 2;
        }
        if (land) {
            *B(c->r[16] + 4) = 2;
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = 0;
            *B(c->r[16] + 7) = 0;
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x10; c->r[31] = 0x089AF4E8u; f_0887684C(c);
        } else {
            ARG(0) = *W(c->r[16] + 16);
            c->r[5] = *W(c->r[16] + 96);
            c->r[6] = *W(c->r[16] + 20);
            ARG(0) += c->r[5];
            c->r[5] = *W(c->r[16] + 100);
            *W(c->r[16] + 16) = ARG(0);
            ARG(0) = c->r[6] + c->r[5];
            *W(c->r[16] + 20) = ARG(0);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x089AF538u; f_088768F0(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089AF540u; f_08821384(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089AF548u; f_08821424(c);
    frame_s0_out(c);
}

/* (fighter): 0x088D3EC0; with bit 7 of +75 set 0x0886469C; else with +373 clear, at +123 with the press
 * bit 6 (from +832 when set (cleared) or +760) and no direction in +752 +7 one up, +123 cleared, +194 =
 * 2, +235 = 1, +11 = +697, 0x08863114, 0x0886CA2C (fighter, +194) and the move 0x21 by 0x08861674;
 * otherwise with 0x0886BB1C holding +7 cleared and +567 = -1 (s0 kept, 0x20 frame). */
SFA_FUNC(089BFB7C, press_832_40_or_bb1c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x089BFB90u; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089BFBA4u; f_0886469C(c);
        frame_s0_out(c);
        return;
    }
    int go = S8(c->r[16] + 373) == 0 && S8(c->r[16] + 123) != 0;
    if (go) {
        ARG(0) = *W(c->r[16] + 832);
        if (ARG(0) != 0) {
            *W(c->r[16] + 832) = 0;
            ARG(0) = (ARG(0) & 0xFFFF) & 0x40;
        } else {
            ARG(0) = *H(c->r[16] + 760) & 0x40;
        }
        go = ARG(0) != 0;
    }
    if (go) { ARG(0) = *H(c->r[16] + 752) & 0xF; go = ARG(0) == 0; }
    if (!go) {
        ARG(0) = c->r[16]; c->r[31] = 0x089BFC00u; f_0886BB1C(c);
        ARG(0) = 0xFFFFFFFFu;
        if (c->r[2] != 0) {
            *B(c->r[16] + 7) = 0;
            *B(c->r[16] + 567) = 0xFF;
        }
        frame_s0_out(c);
        return;
    }
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *B(c->r[16] + 123) = 0;
    *B(c->r[16] + 194) = 2;
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    ARG(0) = c->r[16]; c->r[31] = 0x089BFC40u; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x089BFC4Cu; f_0886CA2C(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x21; c->r[31] = 0x089BFC58u; f_08861674(c);
    frame_s0_out(c);
}

/* (fighter): unless +671 is set, it is kept clear of the 0x08821330 object: the gap from its x less the
 * reach +232 (and 0x18 more with 0x08A0588A set) is taken back when negative, or the overshoot past twice
 * the reach + 0x180 when positive, moving its opponent (+92) along while that is grabbed (+135) (s0..s2
 * kept, 0x20 frame). */
SFA_FUNC(089C1DCC, keep_clear_of_1330) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(0x08A0588Au);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = c->r[5] != 0 ? 0x18 : 0;
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = (uint32_t)S8(c->r[16] + 671);
    if (ARG(0) == 0) {
        c->r[17] = *W(c->r[16] + 92);
        ARG(0) = c->r[16]; c->r[31] = 0x089C1E10u; f_08821330(c);
        c->r[6] = (uint32_t)S16(c->r[16] + 18);
        c->r[5] = (uint32_t)S16(c->r[16] + 232);
        ARG(0) = (uint32_t)S16(c->r[2] + 18);
        c->r[7] = (uint32_t)(int32_t)(int16_t)(c->r[6] - c->r[5] - c->r[18]);
        ARG(0) = (uint32_t)(int32_t)(int16_t)(c->r[7] - ARG(0));
        int pos = (int32_t)ARG(0) > 0;
        c->r[5] <<= 1;
        if (!pos) {
            c->r[5] = c->r[6] - ARG(0);
            c->r[6] = (uint32_t)S8(c->r[16] + 135);
            *H(c->r[16] + 18) = (uint16_t)c->r[5];
            if (c->r[6] != 0) {
                c->r[5] = (uint32_t)S16(c->r[17] + 18);
                ARG(0) = c->r[5] - ARG(0);
                *H(c->r[17] + 18) = (uint16_t)ARG(0);
            }
        } else {
            c->r[7] = c->r[18] << 1;
            c->r[5] += c->r[7];
            ARG(0) = (uint32_t)(int32_t)(int16_t)(c->r[5] + ARG(0)) - 0x180;
            c->r[18] = (uint32_t)(int32_t)(int16_t)ARG(0);
            int neg = (int32_t)c->r[18] < 0;
            ARG(0) = c->r[6] - c->r[18];
            if (!neg) {
                c->r[5] = (uint32_t)S8(c->r[16] + 135);
                *H(c->r[16] + 18) = (uint16_t)ARG(0);
                if (c->r[5] != 0) {
                    ARG(0) = (uint32_t)S16(c->r[17] + 18) - c->r[18];
                    *H(c->r[17] + 18) = (uint16_t)ARG(0);
                }
            }
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

void f_088728B0(Cpu *c); void f_08912FEC(Cpu *c); void f_0886D678(Cpu *c);

/* (tail, s0 the panel, s1 the flags, a0 the count, a1 the fighter): with fewer than 4 the flags get bit
 * 6 when the fighter (by bit 1 of its +337: itself, or both other-side slots 0x092E47D0 / 0x092E4C68 for
 * 3 or fewer, both own-side slots 0x092E3EA0 / 0x092E4338 at 3) is at +112 = 0x90; then 0x088728B0
 * (fighter, flags), the panel's +68 half the flags' byte at 0x08A21F4E, and the caller's s0, s1 and ra
 * back and its 0x20 frame gone. */
SFA_FUNC(08872794, flags_by_slots_90_tail) {
    uint32_t n = ARG(0), p = c->r[5];
    c->r[6] = (int32_t)n < 3;
    ARG(0) = (int32_t)n < 4;
    int mark = 0;
    if (c->r[6] != 0 || ARG(0) != 0) {
        int three = c->r[6] == 0;
        c->r[6] = (uint32_t)S8(p + 337) & 2;
        ARG(0) = 0x90;
        int bit = c->r[6] != 0;
        if (bit != three) {
            uint32_t a = three ? 0x092E3EA0u : 0x092E47D0u, b = three ? 0x092E4338u : 0x092E4C68u;
            c->r[6] = (uint32_t)S16(a + 112);
            int ok = c->r[6] == ARG(0);
            c->r[6] = 0x092E0000u;
            if (ok) {
                c->r[6] = (uint32_t)S16(b + 112);
                mark = c->r[6] == ARG(0);
            }
        } else {
            c->r[6] = (uint32_t)S16(p + 112);
            mark = c->r[6] == ARG(0);
        }
    }
    if (mark) c->r[17] = (c->r[17] | 0x40) & 0xFF;
    ARG(0) = p;
    c->r[5] = c->r[17]; c->r[31] = 0x08872880u; f_088728B0(c);
    c->r[5] = 0x08A21F4Eu;
    ARG(0) = *B((c->r[17] & 0xF) + c->r[5]);
    ARG(0) = (uint32_t)((int32_t)ARG(0) >> 1);
    *B(c->r[16] + 68) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): x by +96 its way and the speed slowed by +104 to a stop; the wait +82 one down and below
 * zero +6 one up, +82 = 0x23, the push back (0xC0000 away with 0x9000 drag) and 0x0886E3CC (9, 0xA) for it
 * and its opponent (+92); else 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(088EE054, slide_stop_then_push_back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 11);
    c->r[6] = *W(c->r[16] + 16);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = *W(c->r[16] + 96);
    if (c->r[5] != 0) c->r[6] += ARG(0);
    else { c->r[7] = 0 - ARG(0); c->r[6] += c->r[7]; }
    c->r[7] = *W(c->r[16] + 104);
    *W(c->r[16] + 16) = c->r[6];
    ARG(0) += c->r[7];
    *W(c->r[16] + 96) = ARG(0);
    if ((int32_t)ARG(0) < 0) {
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 96) = 0;
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[6] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    if ((int32_t)ARG(0) >= 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x088EE12Cu; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    *B(c->r[16] + 6) = (uint8_t)(*B(c->r[16] + 6) + 1);
    c->r[6] = 0x23;
    *H(c->r[16] + 82) = 0x23;
    *W(c->r[16] + 96) = 0xFFF40000u;
    c->r[6] = 0x9000;
    *W(c->r[16] + 104) = 0x9000;
    if (c->r[5] == 0) {
        c->r[5] = *W(c->r[16] + 104);
        *W(c->r[16] + 96) = 0 - *W(c->r[16] + 96);
        ARG(0) = 0 - c->r[5];
        *W(c->r[16] + 104) = ARG(0);
    }
    ARG(0) = c->r[16];
    c->r[5] = 9;
    c->r[6] = 0xA; c->r[31] = 0x088EE10Cu; f_0886E3CC(c);
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = 9;
    c->r[6] = 0xA; c->r[31] = 0x088EE11Cu; f_0886E3CC(c);
    frame_s0_out(c);
}

/* (fighter): +192 = 2, +7 = 3, +235 = 1, 0x08863A50 and 0x0886CA2C (fighter, +194); over 0x50 above the
 * floor, rising (+78 positive), +193 set, side 1 and bit 2 of +290 restart at step 1.0.5.0 with the move
 * 0x21; else the move side + 0x12 (0x18 with +78 set), 3 more with +193 set, by 0x08861674 (s0, s1 kept,
 * 0x20 frame). */
SFA_FUNC(088F6F9C, start_air_12_18_or_21) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 2;
    c->r[5] = 3;
    *B(c->r[16] + 192) = 2;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 7) = 3;
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x088F6FD0u; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x088F6FDCu; f_0886CA2C(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132) + 0x50;
    c->r[7] = (int32_t)ARG(0) < (int32_t)c->r[5];
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    int special = c->r[7] != 0 && (int32_t)c->r[6] > 0 && ARG(0) != 0 && c->r[5] == c->r[17];
    if (special) { c->r[7] = *H(c->r[16] + 290) & 4; special = c->r[7] != 0; }
    if (special) {
        *B(c->r[16] + 4) = 1;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 5;
        *B(c->r[16] + 7) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0x21; c->r[31] = 0x088F7048u; f_08861674(c);
        tail_s0_s1(c);
        return;
    }
    c->r[7] = c->r[6];
    c->r[6] = c->r[7] != 0 ? 0x18 : 0x12;
    c->r[7] = ARG(0);
    ARG(0) = c->r[7] != 0 ? c->r[6] + 3 : c->r[6];
    c->r[5] = (ARG(0) + c->r[5]) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x088F7080u; f_08861674(c);
    tail_s0_s1(c);
}

/* (fighter): at step 0 +7 = 1, +11 = +697, +235 = 1, 0x08863114, 0x0886CA2C (fighter, +194) and the move
 * +194 * 2 by 0x08861674, one more when +373 is set or +386 is not 1 and the side's half at 0x08A4B93E is
 * below +508, else when bit 0 of +290 is clear; later 0x0886D678 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(088FCAC0, start_move_by_b93e_or_d678) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[17] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x088FCBA8u; f_0886D678(c);
        tail_s0_s1(c);
        return;
    }
    ARG(0) = c->r[17] + 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[17] = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = 1;
    ARG(0) = c->r[16]; c->r[31] = 0x088FCAFCu; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x088FCB08u; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = (uint32_t)S8(c->r[16] + 373);
    uint32_t move = (c->r[5] << 1) & 0xFFFF;
    uint32_t ra;
    if (c->r[6] != 0 || (uint32_t)S8(c->r[16] + 386) != c->r[17]) {
        c->r[5] = (uint32_t)S16(c->r[5] * 2 + 0x08A4B93Eu);
        c->r[6] = (uint32_t)S16(c->r[16] + 508);
        if ((int32_t)c->r[5] < (int32_t)c->r[6]) move = (move + 1) & 0xFFFF;
        ra = 0x088FCB98u;
    } else {
        c->r[6] = 0x08A50000u;
        if ((*H(c->r[16] + 290) & 1) == 0) { move = (move + 1) & 0xFFFF; ra = 0x088FCB58u; }
        else ra = 0x088FCB44u;
    }
    c->r[5] = move;
    ARG(0) = c->r[16]; c->r[31] = ra; f_08861674(c);
    tail_s0_s1(c);
}

/* (fighter): while +77 is set 0x08861848 and 0x0886DDCC; else 0x08912FEC, and falling with y below the
 * floor +132 it lands: +7 one up, y the floor (+73 cleared), 0x0886E3CC (0xA, 0x14) for it and (9, 0xA)
 * for its opponent (+92), the shake (+35 of 0x092E1228 = 0x40), 0x0886B68C (fighter, 0x61), the move 9
 * and 0x0886DDCC; else 0x08861848 and 0x0886DDCC (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0891093C, fall_land_shake_40) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    uint32_t ra1 = 0x08910964u, ra2 = 0x0891096Cu;
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0891097Cu; f_08912FEC(c);
        ARG(0) = *W(c->r[16] + 100) & 0x80000000u;
        c->r[5] = 0x80000000u;
        ra1 = 0x08910A34u; ra2 = 0x08910A3Cu;
        if (ARG(0) != 0) {
            c->r[5] = (uint32_t)S16(c->r[16] + 22);
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
            ra1 = 0x08910A1Cu; ra2 = 0x08910A24u;
            if (c->r[5] != 0) {
                c->r[5] = *B(c->r[16] + 7) + 1;
                ARG(0) <<= 16;
                *B(c->r[16] + 7) = (uint8_t)c->r[5];
                *W(c->r[16] + 20) = ARG(0);
                *B(c->r[16] + 73) = 0;
                ARG(0) = c->r[16];
                c->r[5] = 0xA;
                c->r[6] = 0x14; c->r[31] = 0x089109CCu; f_0886E3CC(c);
                ARG(0) = c->r[17];
                c->r[5] = 9;
                c->r[6] = 0xA; c->r[31] = 0x089109DCu; f_0886E3CC(c);
                *B(0x092E1228u + 35) = 0x40;
                ARG(0) = c->r[16];
                c->r[5] = 0x61; c->r[31] = 0x089109F8u; f_0886B68C(c);
                ARG(0) = c->r[16];
                c->r[5] = 9; c->r[31] = 0x08910A04u; f_088616EC(c);
                ARG(0) = c->r[16]; c->r[31] = 0x08910A0Cu; f_0886DDCC(c);
                tail_s0_s1(c);
                return;
            }
        }
    }
    ARG(0) = c->r[16]; c->r[31] = ra1; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = ra2; f_0886DDCC(c);
    tail_s0_s1(c);
}

/* (obj): one step on (+4) with +72 and +9 = 1, +12 = 1 and +13 = 0x19, its owner's (+88) +338 (+78),
 * +24, +14, +11, +38, position, +86 and +164; the up speed's half +100 (turned with facing) in the scratch
 * half 0x08B03F9E is added to x and the word +108 to y; then 0x0882196C (obj, the word +72 of 0x08A679B8)
 * (0x20 frame). */
SFA_FUNC(08928FAC, place_by_owner_3f9e) {
    c->r[29] -= 0x20;
    c->r[7] = *W(ARG(0) + 88);
    c->r[6] = 1;
    *B(ARG(0) + 4) = (uint8_t)(*B(ARG(0) + 4) + 1);
    *B(ARG(0) + 72) = 1;
    *B(ARG(0) + 9) = 1;
    *B(ARG(0) + 78) = *B(c->r[7] + 338);
    *H(ARG(0) + 24) = *H(c->r[7] + 24);
    *B(ARG(0) + 12) = *B(c->r[7] + 12);
    *B(ARG(0) + 14) = *B(c->r[7] + 14);
    *B(ARG(0) + 11) = *B(c->r[7] + 11);
    *H(ARG(0) + 38) = *H(c->r[7] + 38);
    *H(ARG(0) + 18) = *H(c->r[7] + 18);
    c->r[5] = (uint32_t)S16(c->r[7] + 22);
    *B(ARG(0) + 12) = 1;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    c->r[8] = 0x19;
    c->r[5] = *W(ARG(0) + 100);
    *B(ARG(0) + 13) = 0x19;
    c->r[6] = 0x08B00000u;
    *H(c->r[6] + 16286) = (uint16_t)c->r[5];
    c->r[8] = *B(ARG(0) + 11);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (uint32_t)S16(c->r[6] + 16286);
    if (c->r[8] != 0) {
        *H(c->r[6] + 16286) = (uint16_t)(0 - c->r[5]);
        c->r[5] = (uint32_t)S16(c->r[6] + 16286);
    }
    c->r[6] = (uint32_t)S16(ARG(0) + 18);
    c->r[8] = (uint32_t)S16(ARG(0) + 22);
    *H(ARG(0) + 18) = (uint16_t)(c->r[6] + c->r[5]);
    c->r[6] = *W(ARG(0) + 108);
    *H(ARG(0) + 22) = (uint16_t)(c->r[8] + c->r[6]);
    *H(ARG(0) + 86) = *H(c->r[7] + 86);
    c->r[6] = 0x08A60000u;
    c->r[5] = *W(c->r[7] + 164);
    *W(ARG(0) + 164) = c->r[5];
    c->r[5] = *W(0x08A679B8u + 72);
    c->r[31] = 0x08929080u; f_0882196C(c);
    frame_out(c);
}
