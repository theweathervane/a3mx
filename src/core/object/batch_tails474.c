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

void f_08821330(Cpu *c); void f_0882196C(Cpu *c); void f_08821424(Cpu *c); void f_08861BE8(Cpu *c);
void f_08861A38(Cpu *c); void f_0886DDCC(Cpu *c); void f_08822EAC(Cpu *c); void f_0880A6CC(Cpu *c);
void f_08822F1C(Cpu *c);

/* (object, its +88 the partner): the next step at +4, +86/+164/+148 from the partner, shown (+9 2) 16
 * higher; placed 0x1E0 behind (or 0x60 ahead, facing right, when the partner faces left) the
 * 0x08821330 fighter, the partner 34 further in and 0x39 lower; +96 0x40000, 30 at +82, 0x0882196C with
 * +76 of 0x08A8E920 and 0x08821424. */
SFA_FUNC(0897986C, place_pair_by_fighter) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    *H(c->r[16] + 86) = *H(c->r[17] + 86);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    *W(c->r[16] + 164) = *W(c->r[17] + 164);
    *W(c->r[16] + 148) = *W(c->r[17] + 148);
    c->r[6] = 2;
    *B(c->r[16] + 9) = 2;
    *H(c->r[16] + 22) = (uint16_t)(c->r[5] - 16);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089798C4u; f_08821330(c);
    if (*B(c->r[17] + 11) != 0) {
        *B(c->r[16] + 11) = 0;
        c->r[6] = 0x1E0; c->r[5] = 0xFFFFFFDEu;
    } else {
        *B(c->r[16] + 11) = 1;
        c->r[6] = 0xFFFFFFA0u; c->r[5] = 0x22;
    }
    *H(c->r[16] + 18) = (uint16_t)S16(c->r[2] + 18);
    *H(c->r[16] + 18) = (uint16_t)(S16(c->r[16] + 18) + c->r[6]);
    *H(c->r[17] + 18) = (uint16_t)S16(c->r[16] + 18);
    *H(c->r[17] + 18) = (uint16_t)(S16(c->r[17] + 18) + c->r[5]);
    *H(c->r[17] + 22) = (uint16_t)S16(c->r[16] + 22);
    *H(c->r[17] + 22) = (uint16_t)(S16(c->r[17] + 22) + 0x39);
    c->r[5] = 0x40000;
    *W(c->r[16] + 96) = c->r[5];
    *H(c->r[16] + 82) = 0x1E;
    c->r[5] = *W(0x08A8E920u + 76);
    ARG(0) = c->r[16]; c->r[31] = 0x08979954u; f_0882196C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0897995Cu; f_08821424(c);
    tail_s0_s1(c);
}

/* Two copies: (thrower, victim): unless the victim's +75 bit 0x80 is clear (then 0x08861BE8 for it) the
 * thrower's +196 steps on, the victim gets +573 0x1A, +579 clear, its floor at +20, the turned facing and
 * the thrower's +92 partner's x mirrored about the thrower; the thrower is pushed back when the victim
 * ends past the 0x08821330 fighter (+232 its reach, 0x180 slack); then 0x08861A38 (victim, 0x59, 1) and
 * 0x0886DDCC. */
static void throw_turn_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    ARG(0) = *W(c->r[17] + 92);
    c->r[6] = (uint32_t)S8(c->r[5] + 75) & 0x80;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = c->r[5];
    if (c->r[6] == 0) {
        ARG(0) = c->r[16]; c->r[31] = b[3]; f_08861BE8(c);
        tail_s0_s1(c);
        return;
    }
    *B(c->r[17] + 196) = (uint8_t)((uint32_t)S8(c->r[17] + 196) + 1);
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    c->r[6] = 0x1A;
    *B(c->r[16] + 573) = 0x1A;
    *B(c->r[16] + 579) = 0;
    *W(c->r[16] + 20) = c->r[5] << 16;
    *B(c->r[16] + 11) = (uint8_t)(*B(c->r[17] + 11) ^ 1);
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    c->r[6] = c->r[5] - (uint32_t)S16(c->r[17] + 18);
    c->r[5] = c->r[6] + c->r[5];
    *H(c->r[16] + 18) = (uint16_t)c->r[5];
    ARG(0) = c->r[17]; c->r[31] = b[0]; f_08821330(c);
    c->r[5] = (uint32_t)S16(c->r[17] + 232);
    c->r[6] = (uint32_t)S16(c->r[2] + 18);
    ARG(0) = (uint32_t)(int32_t)(int16_t)((uint32_t)S16(c->r[16] + 18) - c->r[5] - c->r[6]);
    c->r[5] <<= 1;
    if ((int32_t)ARG(0) <= 0) {
        c->r[5] = (uint32_t)S16(c->r[17] + 18);
        *H(c->r[17] + 18) = (uint16_t)(c->r[5] - ARG(0));
    } else {
        ARG(0) = ARG(0) + c->r[5] - 0x180;
        c->r[5] = (uint32_t)(int32_t)(int16_t)ARG(0);
        if ((int32_t)c->r[5] >= 0) *H(c->r[17] + 18) = (uint16_t)((uint32_t)S16(c->r[17] + 18) - c->r[5]);
    }
    ARG(0) = c->r[16]; c->r[5] = 0x59; c->r[6] = 1;
    c->r[31] = b[1]; f_08861A38(c);
    ARG(0) = c->r[17]; c->r[31] = b[2]; f_0886DDCC(c);
    tail_s0_s1(c);
}

/* (thrower, victim): the throw turn. */
SFA_FUNC(089910AC, throw_turn) {
    static const uint32_t b[4] = { 0x08991120u, 0x08991188u, 0x08991190u, 0x089911A0u };
    throw_turn_at(c, b);
}

/* (thrower, victim): the same as 0x089910AC. */
SFA_FUNC(08997604, throw_turn_b) {
    static const uint32_t b[4] = { 0x08997678u, 0x089976E0u, 0x089976E8u, 0x089976F8u };
    throw_turn_at(c, b);
}

/* (owner, x, y, look): three 0x50 objects of kind 0x17 (+78 2, 1, 0) copied from the owner (+14, +24,
 * +148, +86 5, +12 1, +13 the look & 31, +88 the owner) with offsets (+112, +114) of x and y; r2 is 1,
 * or 0 when one could not be made (s0..s6 and ra kept at +16, 0x30 frame). */
SFA_FUNC(089D903C, spawn_three_17) {
    c->r[29] -= 0x30;
    for (int k = 0; k < 7; k++) *W(c->r[29] + 16 + 4 * k) = c->r[16 + k];
    *W(c->r[29] + 44) = c->r[31];
    c->r[22] = (uint32_t)(int32_t)(int16_t)c->r[5];
    c->r[21] = (uint32_t)(int32_t)(int16_t)c->r[6];
    c->r[17] = c->r[7] & 0x1F;
    c->r[20] = 2;
    c->r[19] = 5;
    c->r[18] = 1;
    c->r[16] = ARG(0);
    c->r[2] = 1;
    do {
        ARG(0) = 0x50; c->r[5] = 0x17;
        c->r[31] = 0x089D9094u; f_08822EAC(c);
        ARG(0) = c->r[2];
        if (ARG(0) == 0) { c->r[2] = 0; break; }
        *B(ARG(0) + 9) = 0;
        *B(ARG(0) + 73) = 0;
        *B(ARG(0) + 78) = (uint8_t)c->r[20];
        *B(ARG(0) + 14) = *B(c->r[16] + 14);
        c->r[5] = *H(c->r[16] + 24);
        *H(ARG(0) + 86) = (uint16_t)c->r[19];
        *H(ARG(0) + 24) = (uint16_t)c->r[5];
        c->r[5] = *W(c->r[16] + 148);
        *B(ARG(0) + 12) = (uint8_t)c->r[18];
        *W(ARG(0) + 148) = c->r[5];
        *B(ARG(0) + 13) = (uint8_t)c->r[17];
        *W(ARG(0) + 88) = c->r[16];
        *H(ARG(0) + 112) = (uint16_t)c->r[22];
        *H(ARG(0) + 114) = (uint16_t)c->r[21];
        c->r[20] -= 1;
        c->r[2] = c->r[18];
    } while ((int32_t)c->r[20] >= 0);
    for (int k = 0; k < 7; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

/* (player, pad): unless +89 or the pad's +36, the name of the 0x08A12090 entry for 0x09517A78's +901
 * drawn by 0x0880A6CC from 0x08A120AC at (0x18, or the 0x08A120CC half with +57 bit 1; 0xB8) while +32
 * bit 0x20 is set, with the 0x08A120DC suffix for +338 of 0x092E47D0 0x38 further on for entry 7
 * (s0..s2 and ra kept at +32, 0x30 frame). */
SFA_FUNC(088391D0, draw_mode_name) {
    c->r[29] -= 0x30;
    c->r[6] = (uint32_t)S8(ARG(0) + 89);
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 36) = c->r[17];
    *W(c->r[29] + 40) = c->r[18];
    *W(c->r[29] + 44) = c->r[31];
    c->r[16] = 0x09517A78u;
    if (c->r[6] == 0 && S8(c->r[5] + 36) == 0) {
        c->r[16] = (uint32_t)S8((uint32_t)S8(c->r[16] + 901) + 0x08A12090u);
        if ((int16_t)c->r[16] >= 0) {
            c->r[18] = 0x18;
            if (S8(ARG(0) + 57) & 1) c->r[18] = (uint32_t)S16(c->r[16] + c->r[16] + 0x08A120CCu);
            c->r[17] = 0xB8;
            if (*B(ARG(0) + 32) & 0x20) {
                ARG(0) = *W((c->r[16] << 2) + 0x08A120ACu);
                c->r[5] = 1; c->r[6] = c->r[18]; c->r[7] = c->r[17]; c->r[8] = 3;
                c->r[31] = 0x08839288u; f_0880A6CC(c);
                if (c->r[16] == 7) {
                    c->r[6] = (uint32_t)(int32_t)(int16_t)(c->r[18] + 0x38);
                    ARG(0) = *W(((uint32_t)S8(0x092E47D0u + 338) << 2) + 0x08A120DCu);
                    c->r[5] = 1; c->r[7] = c->r[17]; c->r[8] = 3;
                    c->r[31] = 0x088392CCu; f_0880A6CC(c);
                }
            }
        }
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

/* (object): a 0x45 child (0x08822F1C) placed by the object's +76 (1..5, else 6) at +114 + 0x30 down to
 * - 0x20 across and 0x3E down to 0x16 up, with +78 1, +14 2, look 7, +86 0xF and +164 1. */
SFA_FUNC(08852CA0, spawn_45_by_76) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 0x45; c->r[5] = 0;
    c->r[31] = 0x08852CBCu; f_08822F1C(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) {
        c->r[6] = (uint32_t)S8(c->r[16] + 76);
        c->r[5] = 1;
        c->r[16] = (uint32_t)S16(c->r[16] + 114);
        uint32_t k = c->r[6] >= 1 && c->r[6] <= 5 ? c->r[6] : 6;
        *H(ARG(0) + 18) = (uint16_t)(c->r[16] + 0x40 - 0x10 * k);
        *H(ARG(0) + 22) = (uint16_t)(0x46 - 8 * k);
        *B(ARG(0) + 9) = 0;
        *B(ARG(0) + 78) = 1;
        *B(ARG(0) + 11) = 0;
        *B(ARG(0) + 14) = 2;
        *H(ARG(0) + 26) = 0;
        *H(ARG(0) + 24) = 7;
        *H(ARG(0) + 38) = 0;
        *H(ARG(0) + 86) = 0xF;
        *W(ARG(0) + 148) = 0;
        c->r[5] = 1;
        *W(ARG(0) + 164) = 1;
    }
    frame_s0_out(c);
}

void f_0887C408(Cpu *c); void f_0886CA2C(Cpu *c); void f_08837098(Cpu *c); void f_088616EC(Cpu *c);
void f_0887C614(Cpu *c); void f_0886469C(Cpu *c); void f_08861848(Cpu *c);

/* (attacker, target, pad): r2 1 when the target's +416 table (+140) handler takes the hit (with +45 of
 * 0x09358410 set): the attacker active (+8 clear), facing the other way and either on the ground with
 * +195 bit 2 and the pad's +21 bit 2, or in the air (+73) with +195 bit 1, not in phases 7 or 8, coming
 * down at least 64 above and within 80 across. */
SFA_FUNC(08870B30, air_or_ground_hit_check) {
    c->r[29] -= 0x20;
    c->r[7] = c->r[5];
    c->r[8] = *B(ARG(0) + 8);
    c->r[5] = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[7];
    int hit = 0;
    if (c->r[8] == 0 && *B(c->r[5] + 11) != *B(ARG(0) + 11)) {
        c->r[8] = (uint32_t)S8(c->r[5] + 73);
        c->r[7] = *B(c->r[5] + 195);
        if (c->r[8] == 0) {
            hit = (c->r[7] & 2) && (*B(c->r[6] + 21) & 2);
        } else if (c->r[7] & 1) {
            c->r[6] = *B(c->r[5] + 6);
            if (c->r[6] != 8 && c->r[6] != 7 && (int32_t)*W(c->r[5] + 100) < 0
                && (int32_t)(((uint32_t)S16(c->r[5] + 22) - (uint32_t)S16(ARG(0) + 22)) & 0xFFFF) >= 64) {
                int32_t dx = (int16_t)((uint32_t)S16(c->r[5] + 18) - (uint32_t)S16(ARG(0) + 18));
                if (dx < 0) dx = (int16_t)(0 - (uint32_t)dx);
                hit = dx < 80;
            }
        }
    }
    if (hit) {
        c->r[6] = ARG(0);
        *B(0x09358410u + 45) = 1;
        c->r[7] = *W(*W(c->r[6] + 416) + 140);
        ARG(0) = c->r[5];
        c->r[5] = c->r[6];
        c->r[6] = *W(c->r[7]);
        c->r[31] = 0x08870BB4u; rt_call_indirect(c, c->r[6]);
        c->r[2] = 1;
    } else {
        c->r[2] = 0;
    }
    frame_out(c);
}

/* (object): its look +13 from 0x08A2BC50 by 0x092E1228's +154 and its +10 nibble (+112 the same, +12 -1
 * when it is set, +78 -1), +18 from the 0x08A2BC70 halves by +56; then 0x0882196C with +20 of
 * 0x08A29FC4 + 8 * +112 + 0x20, or (+10 bit 0x10) +56 of it + 8 * (+82 >> 8, 0 when the nibble's bit of
 * 0x08E75910's +196 is set). */
SFA_FUNC(088A8540, look_by_nibble) {
    c->r[29] -= 0x20;
    c->r[9] = 0x092E1228u;
    c->r[8] = *B(ARG(0) + 10);
    c->r[6] = c->r[8] & 0xF;
    c->r[5] = (uint32_t)S8(((uint32_t)S8(c->r[9] + 154) << 2) + c->r[6] + 0x08A2BC50u);
    *B(ARG(0) + 13) = (uint8_t)c->r[5];
    *H(ARG(0) + 112) = (uint16_t)(c->r[5] & 0xFF);
    c->r[10] = *B(ARG(0) + 13);
    c->r[5] = 0x08A29FC4u;
    c->r[7] = c->r[10] != 0 ? 0xFFFFFFFFu : 0;
    *W(c->r[29] + 16) = c->r[31];
    c->r[10] = 0xFFFFFFFFu;
    *B(ARG(0) + 12) = (uint8_t)c->r[7];
    *B(ARG(0) + 78) = 0xFF;
    c->r[7] = (uint32_t)S16(c->r[9] + 56);
    c->r[7] = (uint32_t)S16((c->r[7] * 3 + c->r[6]) * 2 + 0x08A2BC70u - 6);
    *H(ARG(0) + 18) = (uint16_t)c->r[7];
    c->r[8] &= 0x10;
    if (c->r[8] == 0) {
        c->r[5] = *W(c->r[5] + 20) + ((uint32_t)S16(ARG(0) + 112) << 3) + 0x20;
        c->r[31] = 0x088A85ECu; f_0882196C(c);
    } else {
        c->r[8] = 1u << (c->r[6] & 31);
        c->r[6] = (uint32_t)(int32_t)(int16_t)((int32_t)S16(ARG(0) + 82) >> 8);
        c->r[7] = (uint32_t)S8(0x08E75910u + 196) & c->r[8];
        c->r[9] = 1;
        if (c->r[7] != 0) c->r[6] = 0;
        c->r[5] = *W(c->r[5] + 56) + (c->r[6] << 3);
        c->r[31] = 0x088A863Cu; f_0882196C(c);
    }
    frame_out(c);
}

/* A speed push: +add on top of v the way it runs (the facing +11 when it is still). */
static uint32_t push_along(Cpu *c, uint32_t v, uint32_t add) {
    if (v == 0) return *B(c->r[16] + 11) != 0 ? v + add : v - add;
    return (int32_t)v >= 0 ? v + add : v - add;
}

/* Two copies: (fighter): the next step at +7, +824 clear, +262 set, 0x0887C408 (+337, 0x209; +824 set first when
 * coming down from 48 or more up), 0x0886CA2C (6), 0x08837098, the +194 pair of the given table (push into +96,
 * halved first with +78 negative; +108), +820 2 and step 0xD. */
static void knockback_step_at(Cpu *c, uint32_t table, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *W(c->r[16] + 824) = 0;
    c->r[5] = 1;
    c->r[6] = *W(c->r[16] + 100);
    *B(c->r[16] + 262) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = (uint32_t)S8(c->r[16] + 337);
    if ((int32_t)c->r[6] >= 0) {
        c->r[5] = ARG(0); ARG(0) = c->r[16]; c->r[6] = 0x209;
        c->r[31] = b[0]; f_0887C408(c);
    } else {
        if (!((int32_t)((uint32_t)S16(c->r[16] + 22) - (uint32_t)S16(c->r[16] + 132)) < 48))
            *W(c->r[16] + 824) = c->r[5];
        c->r[5] = ARG(0); ARG(0) = c->r[16]; c->r[6] = 0x209;
        c->r[31] = b[1]; f_0887C408(c);
    }
    ARG(0) = c->r[16]; c->r[5] = 6;
    c->r[31] = b[2]; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = b[3]; f_08837098(c);
    ARG(0) = ((uint32_t)S8(c->r[16] + 194) << 3) + table;
    c->r[5] = *W(ARG(0));
    *W(c->r[16] + 108) = *W(ARG(0) + 4);
    ARG(0) = *W(c->r[16] + 96);
    if (S8(c->r[16] + 78) < 0) { ARG(0) = (uint32_t)((int32_t)ARG(0) >> 1); *W(c->r[16] + 96) = ARG(0); }
    *W(c->r[16] + 96) = push_along(c, ARG(0), c->r[5]);
    *W(c->r[16] + 820) = 2;
    ARG(0) = c->r[16]; c->r[5] = 0xD;
    c->r[31] = b[4]; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): the knockback with its pairs at 0x08A43B08. */
SFA_FUNC(088EFCA8, knockback_step_3b08) {
    static const uint32_t b[5] = { 0x088EFCECu, 0x088EFD1Cu, 0x088EFD28u, 0x088EFD30u, 0x088EFDACu };
    knockback_step_at(c, 0x08A43B08u, b);
}

/* (fighter): +262 set, step 1 at +7, +0x335 clear, 0x0887C408 (+337, 0x209) unless coming down under 48
 * up (+0x335 set when it is from higher), 0x0886CA2C (6), 0x08837098, the +194 pair of 0x08A454F4 (push
 * into +96, halved first with +78 negative; +108), +0x334 3 and step 0xE. */
SFA_FUNC(088F3CB4, knockback_step_54f4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 262) = 1;
    *W(c->r[29] + 20) = c->r[17];
    *B(c->r[16] + 7) = 1;
    c->r[17] = c->r[16] + 0x334;
    *B(c->r[17] + 1) = 0;
    c->r[5] = *W(c->r[16] + 100);
    *W(c->r[29] + 24) = c->r[31];
    if ((int32_t)c->r[5] >= 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        ARG(0) = c->r[16]; c->r[6] = 0x209;
        c->r[31] = 0x088F3D2Cu; f_0887C408(c);
    } else {
        c->r[5] = (int32_t)((uint32_t)S16(c->r[16] + 22) - (uint32_t)S16(c->r[16] + 132)) < 48;
        if (c->r[5] == 0) {
            *B(c->r[17] + 1) = (uint8_t)ARG(0);
            c->r[5] = (uint32_t)S8(c->r[16] + 337);
            ARG(0) = c->r[16]; c->r[6] = 0x209;
            c->r[31] = 0x088F3D14u; f_0887C408(c);
        }
    }
    ARG(0) = c->r[16]; c->r[5] = 6;
    c->r[31] = 0x088F3D38u; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x088F3D40u; f_08837098(c);
    ARG(0) = ((uint32_t)S8(c->r[16] + 194) << 3) + 0x08A454F4u;
    *W(c->r[16] + 108) = *W(ARG(0) + 4);
    c->r[5] = *W(ARG(0));
    ARG(0) = *W(c->r[16] + 96);
    if (S8(c->r[16] + 78) < 0) { ARG(0) = (uint32_t)((int32_t)ARG(0) >> 1); *W(c->r[16] + 96) = ARG(0); }
    *W(c->r[16] + 96) = push_along(c, ARG(0), c->r[5]);
    *B(c->r[17]) = 3;
    ARG(0) = c->r[16]; c->r[5] = 0xE;
    c->r[31] = 0x088F3DBCu; f_088616EC(c);
    tail_s0_s1(c);
}

/* (object, its +88 the owner): the next step at +4, copied from the owner (facing xor, +14, +38, +12,
 * +13, +24, floor +132, +337 into +121, x), high up (+20 0x1000000) falling (+108 -0x5800); its +3 look
 * picks +82, the x offset (flipped with +337) and the floor offset from the halves at 0x08A5B0E8,
 * 0x08A5B0F8 and 0x08A5B108; then 0x0882196C with +12 of 0x08A58688. */
SFA_FUNC(089136C4, drop_from_owner) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 4) = (uint8_t)(*B(ARG(0) + 4) + 1);
    c->r[7] = *W(ARG(0) + 88);
    *B(ARG(0) + 11) = (uint8_t)(*B(ARG(0) + 11) ^ *B(c->r[7] + 11));
    *B(ARG(0) + 14) = *B(c->r[7] + 14);
    *H(ARG(0) + 38) = (uint16_t)S16(c->r[7] + 38);
    *B(ARG(0) + 12) = (uint8_t)S8(c->r[7] + 12);
    *B(ARG(0) + 13) = *B(c->r[7] + 13);
    *H(ARG(0) + 24) = *H(c->r[7] + 24);
    *H(ARG(0) + 132) = (uint16_t)S16(c->r[7] + 132);
    *B(ARG(0) + 121) = (uint8_t)S8(c->r[7] + 337);
    c->r[8] = *B(ARG(0) + 3);
    *W(ARG(0) + 16) = *W(c->r[7] + 16);
    *W(ARG(0) + 20) = 0x1000000;
    *W(ARG(0) + 100) = 0;
    *W(ARG(0) + 108) = 0xFFFFA800u;
    c->r[6] = c->r[8] + c->r[8];
    *H(ARG(0) + 82) = (uint16_t)S16(c->r[6] + 0x08A5B0E8u);
    c->r[5] = (uint32_t)S16(c->r[6] + 0x08A5B0F8u);
    c->r[7] = (uint32_t)S8(c->r[7] + 337);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[7] != 0) c->r[5] = (uint32_t)(int32_t)(int16_t)~c->r[5];
    *H(ARG(0) + 18) = (uint16_t)(S16(ARG(0) + 18) + c->r[5]);
    c->r[7] = (uint32_t)S16(ARG(0) + 132);
    c->r[5] = c->r[7] + (uint32_t)S16(c->r[6] + 0x08A5B108u);
    *H(ARG(0) + 132) = (uint16_t)c->r[5];
    c->r[6] = 0x08A60000u;
    c->r[8] = 0x08A60000u;
    c->r[5] = *W(0x08A58688u + 12);
    c->r[31] = 0x089137B8u; f_0882196C(c);
    frame_out(c);
}

/* (fighter): moves (+20 by +100, +16 by +96, +100 by +108); still above the floor (+132) 0x08861848
 * unless +77; landed: the next step at +7 on the floor, +73 clear, 0x0887C614 and, unless paused (+13, +14
 * of 0x092E1228, +38 of 0x08E75910: 0x0886469C), +82 marked 0x7000, +11 from +697, +644 2 and step
 * 0x20. */
SFA_FUNC(0892C98C, fall_land_20) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = *W(c->r[16] + 100);
    *W(c->r[16] + 20) += c->r[6];
    *W(c->r[16] + 16) += *W(c->r[16] + 96);
    *W(c->r[16] + 100) = c->r[6] + *W(c->r[16] + 108);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[6] = (uint32_t)S16(c->r[16] + 22);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(0) < (int32_t)c->r[6]) {
        if (S8(c->r[16] + 77) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0892C9F4u; f_08861848(c); }
        frame_s0_out(c);
        return;
    }
    c->r[5] = *B(c->r[16] + 7) + 1;
    *B(c->r[16] + 73) = 0;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x0892CA14u; f_0887C614(c);
    c->r[5] = (uint32_t)S8(0x08E75910u + 38);
    ARG(0) = (uint32_t)(int32_t)(int16_t)((uint32_t)S8(0x092E1228u + 13) | (uint32_t)S8(0x092E1228u + 14));
    ARG(0) = (uint32_t)(int32_t)(int16_t)(ARG(0) | c->r[5]);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0892CA60u; f_0886469C(c);
    } else {
        ARG(0) = (uint32_t)S16(c->r[16] + 82);
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        *H(c->r[16] + 82) = (uint16_t)((ARG(0) & 0xFF) | 0x7000);
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        *B(c->r[16] + 644) = 2;
        ARG(0) = c->r[16]; c->r[5] = 0x20;
        c->r[31] = 0x0892CA90u; f_088616EC(c);
    }
    frame_s0_out(c);
}

void f_0880AEA8(Cpu *c); void f_08863114(Cpu *c); void f_08861674(Cpu *c); void f_0893BE84(Cpu *c);
void f_08971DA8(Cpu *c); void f_08821368(Cpu *c); void f_0886A6D4(Cpu *c); void f_089A0308(Cpu *c);
void f_089A0194(Cpu *c); void f_089A0454(Cpu *c); void f_089A04A4(Cpu *c); void f_08863A50(Cpu *c);
void f_089A648C(Cpu *c);

/* (object): the same as 0x088C062C (batch 473): the cursor marker by its look +3, 0xB9 at (0x94, -)
 * set first and kept for look 4. */
SFA_FUNC(088C1A40, cursor_marker_setup_b9) {
    c->r[29] -= 0x30;
    c->r[5] = *B(ARG(0) + 4) + 1;
    *H(ARG(0) + 38) = 0;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    *B(ARG(0) + 11) = 0;
    *B(ARG(0) + 15) = 0;
    *B(ARG(0) + 14) = 0;
    *B(ARG(0) + 9) = 0;
    c->r[7] = 1;
    *B(ARG(0) + 12) = 0xFF;
    *B(ARG(0) + 13) = 1;
    *H(ARG(0) + 24) = 7;
    *H(ARG(0) + 84) = 0xB9;
    *H(ARG(0) + 18) = 0x94;
    c->r[6] = *B(ARG(0) + 3);
    c->r[5] = 3;
    *W(c->r[29] + 32) = c->r[31];
    if (c->r[6] == 3) {
        *H(ARG(0) + 84) = 0xB8; *H(ARG(0) + 18) = 0xA0; *H(ARG(0) + 22) = 0xD0;
    } else if (c->r[6] == 4) {
        *H(ARG(0) + 18) = 0xA0; *H(ARG(0) + 22) = 0x40;
    } else if (c->r[6] == 0x15) {
        *H(ARG(0) + 84) = 0xB7; *H(ARG(0) + 22) = 0xCC; *H(ARG(0) + 18) = 2;
    } else {
        *H(ARG(0) + 84) = 0xB7; *H(ARG(0) + 22) = 0xCC; *H(ARG(0) + 18) = 0x174;
        *B(ARG(0) + 11) = (uint8_t)c->r[7];
    }
    *H(ARG(0) + 86) = 0x12;
    *W(ARG(0) + 148) = c->r[5];
    *W(ARG(0) + 164) = 0;
    c->r[5] = *W(0x092D9E00u + 72);
    ARG(0) = 0; c->r[6] = 0; c->r[7] = 0; c->r[8] = 0x10;
    c->r[31] = 0x088C1B40u; f_0880AEA8(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (fighter): faces +697, +235 set, 0x08863114; with +373 or +386 at -1 0x0893BE84; otherwise the next
 * step at +7 with +0x3BB clear: pad +290 bit 2 is 0x0886CA2C (+194) and step +194 + 0x3A; bit 1 with
 * +752 bit 0x10 and +386 not 1 is step 3 (+0x3B9 0x20, step 0x37); anything else the step after with
 * +0x3BB -1 and step 0x18. */
SFA_FUNC(0893BD60, guard_step_by_pad) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0893BD8Cu; f_08863114(c);
    c->r[6] = 0xFFFFFFFFu;
    if (S8(c->r[16] + 373) != 0 || (uint32_t)S8(c->r[16] + 386) == c->r[6]) {
        ARG(0) = c->r[16]; c->r[31] = 0x0893BE70u; f_0893BE84(c);
        tail_s0_s1(c);
        return;
    }
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    c->r[5] = c->r[16] + 0x3B8;
    *B(c->r[5] + 3) = 0;
    ARG(0) = *H(c->r[16] + 290);
    if (ARG(0) & 2) {
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16]; c->r[31] = 0x0893BDD8u; f_0886CA2C(c);
        c->r[5] = ((uint32_t)S8(c->r[16] + 194) + 0x3A) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x0893BDECu; f_08861674(c);
    } else if ((ARG(0) & 1) && (*H(c->r[16] + 752) & 0x10) && (uint32_t)S8(c->r[16] + 386) != c->r[17]) {
        *B(c->r[16] + 7) = 3;
        *B(c->r[5] + 1) = 0x20;
        ARG(0) = c->r[16]; c->r[5] = 0x37;
        c->r[31] = 0x0893BE54u; f_08861674(c);
    } else {
        c->r[7] = *B(c->r[16] + 7) + 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[7];
        *B(c->r[5] + 3) = (uint8_t)c->r[6];
        ARG(0) = c->r[16]; c->r[5] = 0x18;
        c->r[31] = 0x0893BE34u; f_08861674(c);
    }
    tail_s0_s1(c);
}

/* (object, its +88 the owner): the next step at +4, 0x08971DA8, shown, +82 120, floor +132 40, 40 in
 * front of the owner (the x speed turned when facing left), 0x60 up plus a roll & 63 (its low bits into
 * +83), falling (+108 -0x4000), +86 from +78, +164 from the owner; then 0x0882196C with the entry of
 * 0x08A8C90C at +123 plus a roll & 7 (s0..s2 and ra kept at +16). */
SFA_FUNC(08970A20, spark_from_owner) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = *W(c->r[16] + 88);
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08970A50u; f_08971DA8(c);
    *B(c->r[16] + 9) = 1;
    c->r[17] = c->r[16] + 0x52;
    *B(c->r[17]) = 0x78;
    *H(c->r[16] + 132) = 0x28;
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = (uint32_t)S16(c->r[18] + 18);
    if (c->r[5] == 0) {
        c->r[5] = *W(c->r[16] + 96);
        *H(c->r[16] + 18) = (uint16_t)(ARG(0) - 40);
        ARG(0) = 0 - c->r[5];
        *W(c->r[16] + 96) = ARG(0);
    } else {
        ARG(0) += 0x28;
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
    }
    c->r[31] = 0x08970AA0u; f_08821368(c);
    *H(c->r[16] + 22) = (uint16_t)((c->r[2] & 0x3F) + 0x60);
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 108) = 0xFFFFC000u;
    *B(c->r[17] + 1) = (uint8_t)((uint32_t)S16(c->r[16] + 22) & 3);
    c->r[5] = (uint32_t)S8(c->r[16] + 123);
    *H(c->r[16] + 86) = (uint16_t)S8(c->r[16] + 78);
    ARG(0) = *W(c->r[18] + 164);
    c->r[17] = c->r[5] & 0xFF;
    *W(c->r[16] + 164) = ARG(0);
    c->r[31] = 0x08970AF0u; f_08821368(c);
    c->r[5] = *W((((c->r[2] & 7) + c->r[17]) << 2) + 0x08A8C90Cu);
    ARG(0) = c->r[16]; c->r[31] = 0x08970B14u; f_0882196C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; at a +77 hit 0x0886A6D4 with 0x50 (0x51 with +193): when it fails the next
 * step at +7; otherwise the facing +11 set (away from the layer 0x092E88A0 past 0xC0 with +373, else from
 * the +362 pad bit 1) and step 5 with 1 (with +193), or step 3 turned round with 0. */
SFA_FUNC(0899C614, hit_turn_50) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0899C628u; f_08861848(c);
    if (S8(c->r[16] + 77) == 0) { frame_s0_out(c); return; }
    c->r[5] = S8(c->r[16] + 193) != 0 ? 0x51 : 0x50;
    ARG(0) = c->r[16]; c->r[31] = 0x0899C650u; f_0886A6D4(c);
    if (c->r[2] == 0) {
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        frame_s0_out(c);
        return;
    }
    if (S8(c->r[16] + 373) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0899C690u; f_08821330(c);
        *B(c->r[16] + 11) = 0;
        ARG(0) = ((uint32_t)S16(0x092E88A0u + 18) + 0xC0) & 0xFFFF;
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        *B(c->r[16] + 11) = (int32_t)ARG(0) < (int32_t)c->r[5] ? 0 : 1;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        if (ARG(0) & 3) *B(c->r[16] + 11) = (ARG(0) & 1) ? 1 : 0;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    *B(c->r[16] + 7) = 5;
    if (c->r[5] != 0) {
        c->r[5] = 1;
    } else {
        c->r[5] = *B(c->r[16] + 11) ^ 1;
        *B(c->r[16] + 7) = 3;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        c->r[5] = 0;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0899C724u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): by +77: a negative one with +75 set and a +0x338 hold is the next step at +7 (0x0886CA2C
 * with +194 + 7, 0x08837098, the hold cleared, the 8 bytes at +0x388 copied to +0x378, +895 set,
 * 0x089A0454, 0x089A04A4 and step +194 + 0x15), with no hold 0x089A0194, with +75 clear 0x089A0308;
 * otherwise 0x089A0194 (positive) or 0x089A0308 (0). */
SFA_FUNC(089A01C0, hold_release_step) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    if ((int32_t)ARG(0) >= 0) {
        if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089A02D8u; f_089A0308(c); }
        else { ARG(0) = c->r[16]; c->r[31] = 0x089A02C8u; f_089A0194(c); }
        tail_s0_s1(c);
        return;
    }
    c->r[17] = c->r[16] + 0x334;
    if (S8(c->r[16] + 75) < 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089A01F4u; f_089A0308(c);
    } else if (S8(c->r[17] + 4) == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089A0210u; f_089A0194(c);
    } else {
        c->r[5] = (uint32_t)S8(c->r[16] + 194) + 7;
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        ARG(0) = c->r[16]; c->r[31] = 0x089A0230u; f_0886CA2C(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089A0238u; f_08837098(c);
        *B(c->r[17] + 4) = 0;
        for (int k = 0; k < 8; k++) *B(c->r[16] + 0x378 + k) = *B(c->r[16] + 0x388 + k);
        *B(c->r[16] + 895) = 1;
        ARG(0) = c->r[16]; c->r[31] = 0x089A0294u; f_089A0454(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089A029Cu; f_089A04A4(c);
        c->r[5] = ((uint32_t)S8(c->r[16] + 194) + 0x15) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x089A02B0u; f_088616EC(c);
    }
    tail_s0_s1(c);
}

/* (fighter): with +373 and +491 bit 8 the reset (+4 1, +5 0, +6 7, +7 0, +236 5, +235 1, +196 0) and
 * 0x089A648C; otherwise step 3 with +235 set, 0x08863A50, 0x0886CA2C (+194) and 0x08861674 with +194 plus
 * 0x12 (0x18 in the air, +78; 3 more with +193), or 0x1E for +194 2 in the air without +193 with pad +290
 * bit 4. */
SFA_FUNC(089A5B9C, crouch_or_reset) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 1;
    if (c->r[5] != 0 && (S8(c->r[16] + 491) & 8)) {
        c->r[5] = 1;
        *B(c->r[16] + 4) = 1;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 7;
        *B(c->r[16] + 7) = 0;
        *B(c->r[16] + 236) = 5;
        *B(c->r[16] + 235) = 1;
        *B(c->r[16] + 196) = 0;
        c->r[5] = 5;
        ARG(0) = c->r[16]; c->r[31] = 0x089A5C30u; f_089A648C(c);
        frame_s0_out(c);
        return;
    }
    *B(c->r[16] + 7) = 3;
    *B(c->r[16] + 235) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x089A5BDCu; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x089A5BE8u; f_0886CA2C(c);
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    c->r[7] = c->r[6];
    if (c->r[6] != 0 && c->r[5] == 0 && (*H(c->r[16] + 290) & 4) && ARG(0) == 2) {
        ARG(0) = 0x1E;
    } else {
        c->r[6] = c->r[7] != 0 ? 0x18 : 0x12;
        c->r[7] = c->r[5];
        c->r[5] = c->r[7] != 0 ? (uint32_t)(int32_t)(int16_t)(c->r[6] + 3) : c->r[6];
        ARG(0) = (uint32_t)(uint16_t)(c->r[5] + ARG(0));
    }
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x089A5CACu; f_08861674(c);
    frame_s0_out(c);
}

void f_08822D2C(Cpu *c); void f_088632C4(Cpu *c); void f_0886DC3C(Cpu *c); void f_08877258(Cpu *c);
void f_088219B0(Cpu *c);

/* Two copies: (fighter): step 1 at +7, faces +697, +235 set and 0x08863114; by +194 with pad +290 bit 2:
 * 2 is a hop (step 3, airborne, +696 clear, 0x0886CA2C (2), speeds +96 0x18000 the facing way, +100
 * 0x78000, +104 0, +108 -0x5000, 16 up, step 0x1F), others step 2 (+696 clear, 0x0886CA2C (1), step
 * 0x1E); otherwise 0x0886CA2C (+194) and step +194 + 0xF. */
static void hop_or_step_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 7) = 1;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_08863114(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = ARG(0);
    if (ARG(0) == 0 || (*H(c->r[16] + 290) & 2) == 0) {
        c->r[5] = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886CA2C(c);
        c->r[5] = ((uint32_t)S8(c->r[16] + 194) + 0xF) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = b[2]; f_08861674(c);
    } else if (ARG(0) == 2) {
        *B(c->r[16] + 7) = 3;
        *B(c->r[16] + 73) = (uint8_t)c->r[17];
        *B(c->r[16] + 696) = 0;
        ARG(0) = c->r[16]; c->r[5] = 2;
        c->r[31] = b[3]; f_0886CA2C(c);
        *W(c->r[16] + 100) = 0x78000;
        *W(c->r[16] + 108) = 0xFFFFB000u;
        c->r[17] = *B(c->r[16] + 11) != 0 ? 0x18000 : 0xFFFE8000u;
        ARG(0) = (uint32_t)S16(c->r[16] + 22);
        *W(c->r[16] + 96) = c->r[17];
        *W(c->r[16] + 104) = 0;
        *H(c->r[16] + 22) = (uint16_t)(ARG(0) + 0x10);
        ARG(0) = c->r[16]; c->r[5] = 0x1F;
        c->r[31] = b[4]; f_08861674(c);
    } else {
        *B(c->r[16] + 7) = 2;
        *B(c->r[16] + 696) = 0;
        ARG(0) = c->r[16]; c->r[5] = 1;
        c->r[31] = b[5]; f_0886CA2C(c);
        ARG(0) = c->r[16]; c->r[5] = 0x1E;
        c->r[31] = b[6]; f_08861674(c);
    }
    tail_s0_s1(c);
}

/* (fighter): the hop or step. */
SFA_FUNC(089013E4, hop_or_step) {
    static const uint32_t b[7] = { 0x08901418u, 0x089014E0u, 0x089014F4u, 0x08901484u, 0x089014D0u,
                                   0x08901458u, 0x08901464u };
    hop_or_step_at(c, b);
}

/* (fighter): the same as 0x089013E4. */
SFA_FUNC(0894EEAC, hop_or_step_b) {
    static const uint32_t b[7] = { 0x0894EEE0u, 0x0894EFA8u, 0x0894EFBCu, 0x0894EF4Cu, 0x0894EF98u,
                                   0x0894EF20u, 0x0894EF2Cu };
    hop_or_step_at(c, b);
}

/* (fighter): the next step at +7, faces +697, +235 set, 0x08863114; at +194 2 with pad +290 bit 2
 * 0x0886CA2C (1) and step 0x1F; otherwise (step 2 for +194 2) 0x0886CA2C (+194) and 0x08861674 with
 * +194 * 2 + 6, one on (with +373, or +386 not 1) when the +194 half of 0x08A5FEDA is under +508, (with
 * +386 at 1) when +290 bit 1 is clear. */
SFA_FUNC(0891494C, step_by_194_and_508_b) {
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
    ARG(0) = c->r[16]; c->r[31] = 0x08914984u; f_08863114(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = ARG(0);
    if (ARG(0) == 2) {
        if (*H(c->r[16] + 290) & 2) {
            ARG(0) = c->r[16]; c->r[5] = 1;
            c->r[31] = 0x089149B8u; f_0886CA2C(c);
            ARG(0) = c->r[16]; c->r[5] = 0x1F;
            c->r[31] = 0x089149C4u; f_08861674(c);
            tail_s0_s1(c);
            return;
        }
        *B(c->r[16] + 7) = 2;
        c->r[5] = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089149E4u; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = (uint32_t)S8(c->r[16] + 373);
    c->r[5] = ((ARG(0) << 1) + 6) & 0xFFFF;
    int by_508 = c->r[6] != 0;
    if (!by_508) {
        c->r[6] = (uint32_t)S8(c->r[16] + 386);
        by_508 = c->r[6] != c->r[17];
    }
    c->r[6] = 0x08A60000u;
    if (by_508) {
        ARG(0) = (uint32_t)S16(ARG(0) + ARG(0) + 0x08A5FEDAu);
        c->r[6] = (uint32_t)S16(c->r[16] + 508);
        if ((int32_t)ARG(0) < (int32_t)c->r[6]) c->r[5] = (c->r[5] + 1) & 0xFFFF;
    } else {
        ARG(0) = *H(c->r[16] + 290) & 1;
        if (ARG(0) == 0) c->r[5] = (c->r[5] + 1) & 0xFFFF;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08914A58u; f_08861674(c);
    tail_s0_s1(c);
}

/* (fighter): 0x08861848; with +75 negative 0x0886469C; otherwise at a +77 hit (cleared, not with +76)
 * a 0x08822D2C child of kind 0xC (2) copied from it (+122, +81, +121, +194 + 3 into +346 and + 2 into
 * +112, +347 and +255 clear, +14, the facing, +12, +13, +38, the place, +311 8, +260 from 0x08A6BB20)
 * linked both ways (+88, +228) and +536 on. */
SFA_FUNC(0892B7EC, spawn_child_c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0892B800u; f_08861848(c);
    if (S8(c->r[16] + 75) < 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0892B814u; f_0886469C(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) == 0 && S8(c->r[16] + 77) != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0xC; c->r[6] = 2;
        c->r[31] = 0x0892B844u; f_08822D2C(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            uint32_t o = ARG(0), s = c->r[16];
            *B(o + 122) = (uint8_t)S8(s + 122);
            *B(o + 81) = (uint8_t)S8(s + 81);
            *B(o + 121) = (uint8_t)S8(s + 121);
            *B(o + 346) = (uint8_t)((uint32_t)S8(s + 194) + 3);
            *B(o + 347) = 0;
            *H(o + 112) = (uint16_t)((uint32_t)S8(s + 194) + 2);
            *B(o + 255) = 0;
            *B(o + 14) = *B(s + 14);
            *B(o + 11) = *B(s + 11);
            *B(o + 12) = (uint8_t)S8(s + 12);
            *B(o + 13) = *B(s + 13);
            *H(o + 38) = (uint16_t)S16(s + 38);
            *H(o + 18) = (uint16_t)S16(s + 18);
            *W(o + 88) = s;
            *H(o + 22) = (uint16_t)S16(s + 22);
            *W(s + 228) = o;
            *B(s + 536) = (uint8_t)(*B(s + 536) + 1);
            *B(o + 311) = 8;
            c->r[6] = 0x08A6BB20u;
            c->r[5] = (uint32_t)S8((uint32_t)S8(s + 194) + c->r[6]);
            *B(o + 260) = (uint8_t)c->r[5];
        }
    }
    frame_s0_out(c);
}

/* (fighter): unless paused (+13, +14 of 0x092E1228, +38 of 0x08E75910: go on at once) 0x088632C4 and,
 * when that does not take, its +92 partner's +592 moved into +270; a +76 hold with +74 at 1 is cleared
 * (0x0886DC3C, 0x08837098, +551 -1 when clear) and goes on once the +82 count (with +193) runs out or
 * 0x08877258 (0x08A7E5C0) takes; otherwise 0x08861848; going on is the next step at +7 with +262 clear
 * and step +194 * 2 + 0xA. */
SFA_FUNC(08950374, hold_76_release) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(0x092E1228u + 13) | (uint32_t)S8(0x092E1228u + 14);
    c->r[7] = 0x08E75910u;
    c->r[6] = (uint32_t)S8(c->r[7] + 38);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] | c->r[6];
    *W(c->r[29] + 20) = c->r[31];
    int go = ARG(0) != 0;
    if (!go) {
        ARG(0) = c->r[16]; c->r[31] = 0x089503B8u; f_088632C4(c);
        if (c->r[2] != 0) { frame_s0_out(c); return; }
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = (uint32_t)S8(ARG(0) + 592);
        if (c->r[5] != 0) { *B(ARG(0) + 270) = 1; *B(ARG(0) + 592) = 0; }
        c->r[5] = 1;
        if (S8(c->r[16] + 76) != 0 && (uint32_t)S8(c->r[16] + 74) == c->r[5]) {
            *B(c->r[16] + 76) = 0;
            ARG(0) = c->r[16]; c->r[31] = 0x08950400u; f_0886DC3C(c);
            ARG(0) = c->r[16]; c->r[31] = 0x08950408u; f_08837098(c);
            if (S8(c->r[16] + 551) == 0) *B(c->r[16] + 551) = 0xFF;
            ARG(0) = 0xFFFFFFFFu;
            c->r[5] = 0x08A80000u;
            if (S8(c->r[16] + 193) != 0) {
                ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
                *H(c->r[16] + 82) = (uint16_t)ARG(0);
                go = (int16_t)ARG(0) == 0;
            } else {
                ARG(0) = c->r[16]; c->r[5] = 0x08A7E5C0u;
                c->r[31] = 0x08950458u; f_08877258(c);
                go = c->r[2] != 0;
            }
        }
        if (!go) {
            ARG(0) = c->r[16]; c->r[31] = 0x08950468u; f_08861848(c);
            frame_s0_out(c);
            return;
        }
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *B(c->r[16] + 262) = 0;
    c->r[5] = ((c->r[5] << 1) + 0xA) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x08950494u; f_088616EC(c);
    frame_s0_out(c);
}

/* (object, fighter): in the fighter's +338 phase (its own +7) it follows the fighter (+18, +22, facing,
 * shown) with the look from its +296 block (+10, or +11 with +3); a new look goes into +78 and starts
 * 0x0882196C from 0x08A7983C (with +3), 0x08A79930 (+386 negative) or 0x08A79630; the same look runs
 * 0x088219B0; no look clears +78; outside the phase +4 steps on. */
SFA_FUNC(08952604, follow_fighter_look) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 1) = 0;
    c->r[6] = (uint32_t)S8(c->r[5] + 338);
    c->r[7] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] != c->r[7]) {
        c->r[5] = *B(ARG(0) + 4) + 1;
        *B(ARG(0) + 4) = (uint8_t)c->r[5];
        frame_out(c);
        return;
    }
    c->r[7] = *B(ARG(0) + 3);
    c->r[6] = (uint32_t)S8(*W(c->r[5] + 296) + (c->r[7] != 0 ? 11 : 10));
    c->r[8] = c->r[6];
    if (c->r[8] == 0) {
        *B(ARG(0) + 78) = 0;
        frame_out(c);
        return;
    }
    *H(ARG(0) + 18) = (uint16_t)S16(c->r[5] + 18);
    *H(ARG(0) + 22) = (uint16_t)S16(c->r[5] + 22);
    c->r[9] = *B(c->r[5] + 11);
    c->r[10] = 1;
    c->r[11] = (uint32_t)S8(ARG(0) + 78);
    *B(ARG(0) + 11) = (uint8_t)c->r[9];
    *B(ARG(0) + 1) = 1;
    if (c->r[6] == c->r[11]) {
        c->r[31] = 0x08952684u; f_088219B0(c);
        frame_out(c);
        return;
    }
    *B(ARG(0) + 78) = (uint8_t)c->r[8];
    c->r[6] <<= 2;
    if (c->r[7] != 0) {
        c->r[5] = *W(c->r[6] + 0x08A7983Cu);
        c->r[31] = 0x089526F8u; f_0882196C(c);
    } else if (S8(c->r[5] + 386) < 0) {
        c->r[5] = *W(c->r[6] + 0x08A79930u);
        c->r[31] = 0x089526D8u; f_0882196C(c);
    } else {
        c->r[5] = *W(c->r[6] + 0x08A79630u);
        c->r[31] = 0x089526BCu; f_0882196C(c);
    }
    frame_out(c);
}

void f_08821B6C(Cpu *c); void f_08828C04(Cpu *c); void f_08849F44(Cpu *c); void f_088487E8(Cpu *c);

/* (fighter): the knockback with its pairs at 0x08A8A928. */
SFA_FUNC(08963FE8, knockback_step_a928) {
    static const uint32_t b[5] = { 0x0896402Cu, 0x0896405Cu, 0x08964068u, 0x08964070u, 0x089640F0u };
    knockback_step_at(c, 0x08A8A928u, b);
}

/* Two copies: (fighter): paused (+13, +7, +14 of 0x092E1228) or let go of (+373, or pad +362 bit
 * 0x8000 clear, while +75 is negative) it is step 3 with 0x37; the +0x53 charge runs down while +760
 * (without +373); once it is negative it is set to 31 and +0x6E taken from the table at its old value,
 * then step +0x6E + 0x32; otherwise 0x08861848. */
static void charge_release_at(Cpu *c, uint32_t table, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(0x092E1228u + 13) | (uint32_t)S8(0x092E1228u + 7);
    c->r[5] = (uint32_t)(int32_t)(int8_t)(c->r[6] | (uint32_t)S8(0x092E1228u + 14));
    *W(c->r[29] + 16) = c->r[31];
    int out = c->r[5] != 0;
    if (!out) {
        if (S8(ARG(0) + 373) == 0 && *H(ARG(0) + 760) != 0)
            *B(ARG(0) + 0x53) = (uint8_t)((uint32_t)S8(ARG(0) + 0x53) - 1);
        if (S8(ARG(0) + 75) >= 0) {
            c->r[31] = b[2]; f_08861848(c);
            frame_out(c);
            return;
        }
        out = S8(ARG(0) + 373) != 0 || (*H(ARG(0) + 362) & 0x8000) == 0;
    }
    if (out) {
        *B(ARG(0) + 7) = 3;
        c->r[5] = 0x37;
        c->r[31] = b[3]; f_088616EC(c);
        frame_out(c);
        return;
    }
    c->r[5] = ARG(0) + 0x52;
    c->r[6] = (uint32_t)S8(c->r[5] + 1);
    if ((int32_t)c->r[6] >= 0) {
        c->r[6] = 0x1F;
        c->r[31] = b[1]; f_08861848(c);
    } else {
        *B(c->r[5] + 1) = 0x1F;
        c->r[5] = ARG(0) + 0x6C;
        c->r[7] = table;
        c->r[6] = (uint32_t)S8((uint32_t)S16(c->r[5] + 2) + c->r[7]);
        *H(c->r[5] + 2) = (uint16_t)c->r[6];
        c->r[5] = ((uint32_t)S16(c->r[5] + 2) + 0x32) & 0xFFFF;
        c->r[31] = b[0]; f_088616EC(c);
    }
    frame_out(c);
}

/* (fighter): the charge release with its table at 0x08A842F0. */
SFA_FUNC(08959730, charge_release_42f0) {
    static const uint32_t b[4] = { 0x08959808u, 0x0895981Cu, 0x08959830u, 0x08959848u };
    charge_release_at(c, 0x08A842F0u, b);
}

/* (fighter): the same with its table at 0x08AA3CDC. */
SFA_FUNC(089B1A84, charge_release_3cdc) {
    static const uint32_t b[4] = { 0x089B1B5Cu, 0x089B1B70u, 0x089B1B84u, 0x089B1B9Cu };
    charge_release_at(c, 0x08AA3CDCu, b);
}

/* (object, +88 the owner, +92 the partner): on the first visit (+5) 120 at +82, placed 0x60 behind (or
 * 0x240 ahead) of the 0x08821330 fighter running at 0x50000 the owner's way, facing back, and
 * 0x0882196C with +192 of 0x08A8E920; then it runs (+16 by +96, 0x088219B0) until +82 is out, when it and
 * its partner move on (+4 on, +5 clear). */
SFA_FUNC(08979290, run_across_pair) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = *W(c->r[16] + 92);
    if (ARG(0) == 0) {
        *B(c->r[16] + 5) = 1;
        *H(c->r[16] + 82) = 0x78;
        ARG(0) = c->r[16]; c->r[31] = 0x089792CCu; f_08821330(c);
        *H(c->r[16] + 18) = (uint16_t)S16(c->r[2] + 18);
        c->r[5] = *B(c->r[17] + 11);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        if (c->r[5] == 0) {
            *H(c->r[16] + 18) = (uint16_t)(ARG(0) - 0x60);
            *W(c->r[16] + 96) = 0x50000;
        } else {
            *H(c->r[16] + 18) = (uint16_t)(ARG(0) + 0x240);
            *W(c->r[16] + 96) = 0xFFFB0000u;
        }
        c->r[17] = *B(c->r[17] + 11) ^ 1;
        *B(c->r[16] + 11) = (uint8_t)c->r[17];
        c->r[5] = *W(0x08A8E920u + 192);
        ARG(0) = c->r[16]; c->r[31] = 0x0897932Cu; f_0882196C(c);
    } else {
        ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        if ((int16_t)ARG(0) == 0) {
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
            *B(c->r[5] + 5) = 0;
            *B(c->r[5] + 4) = (uint8_t)(*B(c->r[5] + 4) + 1);
        }
        c->r[5] = *W(c->r[16] + 16) + *W(c->r[16] + 96);
        *W(c->r[16] + 16) = c->r[5];
        ARG(0) = c->r[16]; c->r[31] = 0x08979388u; f_088219B0(c);
    }
    tail_s0_s1(c);
}

/* (object): the 11-word block of 0x08E75BA0 (0x08E75BCC without bit 1 of +53 of 0x08E75910) kept on the
 * stack; in modes 2 and 6 (+6) with +8 at 1 0x08821B6C (0x09524AE8, the block) and +16 from its second
 * byte; then the +129 handler of 0x08A12D70 (s0..s2 and ra kept at +60, 0x50 frame). */
SFA_FUNC(088430B8, mode_block_then_handler) {
    c->r[29] -= 0x50;
    *W(c->r[29] + 64) = c->r[17];
    c->r[17] = 0x08E75910u;
    *W(c->r[29] + 60) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[17] + 53);
    c->r[5] = 0x08E75BA0u;
    c->r[6] = ARG(0) & 1;
    *W(c->r[29] + 68) = c->r[18];
    *W(c->r[29] + 72) = c->r[31];
    ARG(0) = *H(c->r[17] + 6);
    if (c->r[6] == 0) c->r[5] += 0x2C;
    for (int k = 0; k < 11; k++) *W(c->r[29] + 16 + 4 * k) = *W(c->r[5] + 4 * k);
    if (ARG(0) == 2 || ARG(0) == 6) {
        c->r[5] = 6;
        if (*H(c->r[17] + 8) == 1) {
            c->r[18] = 0x09524AE8u;
            c->r[5] = c->r[29] + 0x10;
            ARG(0) = c->r[18]; c->r[31] = 0x08843184u; f_08821B6C(c);
            *H(c->r[17] + 16) = (uint16_t)(*B(c->r[18] + 1) & 0xFF);
        }
    }
    c->r[5] = *W(((uint32_t)*B(c->r[16] + 129) << 2) + 0x08A12D70u);
    ARG(0) = c->r[16]; c->r[31] = 0x088431B0u; rt_call_indirect(c, c->r[5]);
    c->r[16] = *W(c->r[29] + 60);
    c->r[17] = *W(c->r[29] + 64);
    c->r[18] = *W(c->r[29] + 68);
    c->r[31] = *W(c->r[29] + 72);
    c->r[29] += 0x50;
}

/* (tail, a0 the phase, s0 and s1 the players, s2 the state): phases 0..3 clear both players' pads (+362,
 * +752, +764), phases 0..2 also running the state's +52 count down (its end moving +40 on); both show 0x089FEDF8 with bit 8 of 0x08E75C58; then 0x08828C04 (s1) while +40 is under 2,
 * 0x08849F44 and 0x088487E8 (state, s0, s1); then s0..s4 and ra back from +32 and the 0x40 frame gone. */
SFA_FUNC(0884A674, round_intro_tail) {
    c->r[5] = (int32_t)ARG(0) < 3;
    ARG(0) = (int32_t)ARG(0) < 4;
    if (c->r[5] != 0 || ARG(0) != 0) {
        *H(c->r[17] + 362) = 0;
        *H(c->r[17] + 752) = 0;
        *H(c->r[17] + 764) = 0;
        *H(c->r[16] + 362) = 0;
        *H(c->r[16] + 752) = 0;
        *H(c->r[16] + 764) = 0;
        uint32_t ra = 0x0884A94Cu;
        if (c->r[5] != 0) {
            ra = 0x0884A900u;
            ARG(0) = *W(c->r[18] + 52) - 1;
            *W(c->r[18] + 52) = ARG(0);
            if ((int32_t)ARG(0) < 0) {
                *W(c->r[18] + 52) = 0;
                *B(c->r[18] + 40) = (uint8_t)((uint32_t)S8(c->r[18] + 40) + 1);
            }
        }
        if (*W(0x08E75C58u) & 8) {
            ARG(0) = 0x089FEDF8u; c->r[5] = 0; c->r[6] = 0x78; c->r[7] = 0x5A; c->r[8] = 9;
            c->r[31] = ra; f_0880A6CC(c);
        }
    }
    if (S8(c->r[18] + 40) < 2) {
        ARG(0) = c->r[17]; c->r[31] = 0x0884A964u; f_08828C04(c);
    }
    ARG(0) = c->r[18]; c->r[5] = c->r[16]; c->r[6] = c->r[17];
    c->r[31] = 0x0884AB28u; f_08849F44(c);
    ARG(0) = c->r[18]; c->r[5] = c->r[16]; c->r[6] = c->r[17];
    c->r[31] = 0x0884AB38u; f_088487E8(c);
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 52);
    c->r[29] += 0x40;
}

void f_088214E8(Cpu *c); void f_08823220(Cpu *c); void f_088233BC(Cpu *c); void f_0891B9E0(Cpu *c);
void f_0893B604(Cpu *c);

/* a * b into lo/hi, the low word back. */
static uint32_t mul_lo(Cpu *c, uint32_t a, uint32_t b) {
    int64_t m = (int64_t)(int32_t)a * (int32_t)b;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    return c->lo;
}

/* (tail, a0 the state, s0 the object): at state 1, once the round is on (+7 of 0x092E1228, not +28) the
 * first time (+5) four pairs of 0x87 objects (kinds 2k, 2k + 1 for a roll & 3, 3 read as 0); unless
 * paused (+37, +52, +15) it bobs (+20 by +100, the speed turned at 241 going up and under 208 coming
 * down) with 0x088219B0; then 0x088214E8 (+96 as a half); other states 0x08823220; then s0..s4 and ra
 * back from +16 and the 0x30 frame gone. */
SFA_FUNC(088502FC, bob_with_pairs_tail) {
    if (ARG(0) != 1) {
        c->r[5] = 1;
        ARG(0) = c->r[16]; c->r[31] = 0x08850404u; f_08823220(c);
    } else {
        c->r[19] = 0x092E1228u;
        if (*B(c->r[16] + 5) == 0 && S8(c->r[19] + 7) != 0 && S8(c->r[19] + 28) == 0) {
            *B(c->r[16] + 5) = 1;
            c->r[18] = 0;
            c->r[17] = 3;
            do {
                c->r[31] = 0x08850344u; f_08821368(c);
                ARG(0) = c->r[2] & 3;
                if (ARG(0) == c->r[17]) ARG(0) = 0;
                c->r[20] = ARG(0) + ARG(0);
                ARG(0) = 0x87; c->r[5] = c->r[20];
                c->r[31] = 0x08850360u; f_08822EAC(c);
                c->r[5] = c->r[20] + 1;
                ARG(0) = 0x87;
                c->r[31] = 0x0885036Cu; f_08822EAC(c);
                c->r[18] = (c->r[18] + 1) & 0xFFFF;
            } while ((int32_t)c->r[18] < 4);
        }
        ARG(0) = (uint32_t)S8(c->r[19] + 37) | (uint32_t)S8(c->r[19] + 52) | (uint32_t)S8(c->r[19] + 15);
        if (ARG(0) == 0) {
            c->r[5] = *W(c->r[16] + 100);
            *W(c->r[16] + 20) += c->r[5];
            ARG(0) = (uint32_t)S16(c->r[16] + 22);
            if ((int32_t)c->r[5] >= 0 ? !((int32_t)ARG(0) < 241) : (int32_t)ARG(0) < 208)
                *W(c->r[16] + 100) = 0 - c->r[5];
            ARG(0) = c->r[16]; c->r[31] = 0x088503E0u; f_088219B0(c);
        }
        c->r[5] = (uint32_t)(int32_t)(int16_t)*W(c->r[16] + 96);
        ARG(0) = c->r[16]; c->r[31] = 0x088503F4u; f_088214E8(c);
    }
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (bar): +93 clear; in mode 2 of 0x08E75910 (+6) its colours by the slot +94 (1: white over 0x40 on
 * black, others black over 0x20 on white) and +93 set while the game runs (+4) with the slot's flag in
 * 0x09524AF0; +93 cleared again by +22657 of 0x09520000; 0x088233BC while it does not run. */
SFA_FUNC(088CF630, bar_colours_by_slot) {
    c->r[29] -= 0x20;
    c->r[7] = (uint32_t)S16(ARG(0) + 94);
    c->r[10] = mul_lo(c, c->r[7], 0x354);
    c->r[5] = 0x08E75910u;
    *B(ARG(0) + 93) = 0;
    c->r[9] = *H(c->r[5] + 6);
    c->r[8] = 2;
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] = c->r[10] + 0x09524AF0u;
    if (c->r[9] == c->r[8]) {
        uint32_t top = c->r[7] == 1 ? 0xFF : 0, mid = c->r[7] == 1 ? 0x40 : 0x20, low = c->r[7] == 1 ? 0 : 0xFF;
        for (int k = 0; k < 4; k++) {
            *B(ARG(0) + 36 + k) = (uint8_t)top;
            *B(ARG(0) + 42 + k) = (uint8_t)mid;
            *B(ARG(0) + 48 + k) = (uint8_t)low;
        }
        c->r[8] = mid;
        c->r[7] = *H(c->r[5] + 4);
        if (c->r[7] != 0 && S8(c->r[6]) != 0) *B(ARG(0) + 93) = 1;
    }
    c->r[6] = (uint32_t)S8(0x09520000u + 22657);
    if (c->r[6] != 0) *B(ARG(0) + 93) = 0;
    c->r[5] = *H(c->r[5] + 4);
    if (c->r[5] == 0) { c->r[31] = 0x088CF730u; f_088233BC(c); }
    frame_out(c);
}

/* (fighter): 0x08861848 until +75 bit 0x80; then 0x0886A6D4 with 0x5B (0x5C with +193): when it fails
 * the next step and 0x2E; otherwise step 3 with the facing +11 set (towards the 0x08821330 partner past
 * 0xC0 with +373, else from the +362 pad bit 2) and step 0, or with +193 step 5 turned round with 192 at
 * +240, +0x342 clear and step 1. */
SFA_FUNC(089126E8, start_turn_5b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    if ((c->r[5] & 0x80) == 0) {
        c->r[31] = 0x08912710u; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = S8(c->r[16] + 193) != 0 ? 0x5C : 0x5B;
    ARG(0) = c->r[16]; c->r[31] = 0x08912730u; f_0886A6D4(c);
    if (c->r[2] == 0) {
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        ARG(0) = c->r[16]; c->r[5] = 0x2E;
        c->r[31] = 0x08912750u; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    *B(c->r[16] + 7) = 3;
    if (S8(c->r[16] + 373) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0891276Cu; f_08821330(c);
        ARG(0) = (uint32_t)S16(c->r[2] + 18) + 0xC0;
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        *B(c->r[16] + 11) = (int32_t)ARG(0) < (int32_t)c->r[5] ? 1 : 0;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        if (ARG(0) & 3) *B(c->r[16] + 11) = (ARG(0) & 2) ? 1 : 0;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; c->r[5] = 0;
        c->r[31] = 0x089127D4u; f_088616EC(c);
    } else {
        *H(c->r[16] + 240) = 0xC0;
        *H(c->r[16] + 0x342) = 0;
        *B(c->r[16] + 7) = 5;
        *B(c->r[16] + 11) = (uint8_t)(*B(c->r[16] + 11) ^ 1);
        ARG(0) = c->r[16]; c->r[5] = 1;
        c->r[31] = 0x08912808u; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* (fighter): 0x08861848 until +75 bit 0x80; then 0x0886A6D4 with 0x41 (0x43 with +193): when it fails
 * the next step and 0x44; otherwise the facing +11 set (towards the 0x08821330 partner past 0xC0 with
 * +373, else from the +362 pad bits, swapped with +193) and step 3 with 1, or with +193 step 5 with 0. */
SFA_FUNC(08917228, start_turn_41) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    if ((c->r[5] & 0x80) == 0) {
        c->r[31] = 0x08917250u; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = S8(c->r[16] + 193) != 0 ? 0x43 : 0x41;
    ARG(0) = c->r[16]; c->r[31] = 0x08917270u; f_0886A6D4(c);
    if (c->r[2] == 0) {
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        ARG(0) = c->r[16]; c->r[5] = 0x44;
        c->r[31] = 0x08917290u; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    if (S8(c->r[16] + 373) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089172A8u; f_08821330(c);
        ARG(0) = (uint32_t)S16(c->r[2] + 18) + 0xC0;
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        *B(c->r[16] + 11) = (int32_t)ARG(0) < (int32_t)c->r[5] ? 1 : 0;
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
    } else {
        ARG(0) = *H(c->r[16] + 362) & 3;
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
        if (ARG(0) != 0) {
            ARG(0) = c->r[5] != 0 ? (ARG(0) ^ 3) & 2 : ARG(0) & 2;
            *B(c->r[16] + 11) = ARG(0) != 0 ? 0 : 1;
        }
    }
    if (c->r[5] != 0) {
        *B(c->r[16] + 7) = 5;
        ARG(0) = c->r[16]; c->r[5] = 0;
        c->r[31] = 0x08917348u; f_088616EC(c);
    } else {
        *B(c->r[16] + 7) = 3;
        ARG(0) = c->r[16]; c->r[5] = 1;
        c->r[31] = 0x08917330u; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* (fighter, +92 the target): 0x0891B9E0; with +75 negative the next step in the air (+100 0x90000, +108
 * -0x6000) towards the target (+96 the gap << 12 with +0x33D, else 0xE0000 / -0x8000 turned for the
 * facing) and step 0x23; otherwise a +123 hit on a live target (+117 not 0xFF) sets +0x33D to 0xFF, the
 * x speeds stop within 36 of it, and 0x08861848. */
SFA_FUNC(0891AA00, leap_at_target) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0891AA14u; f_0891B9E0(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 75);
    ARG(0) = *W(c->r[16] + 92);
    if ((int32_t)c->r[5] < 0) {
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        *B(c->r[16] + 73) = 1;
        *W(c->r[16] + 100) = 0x90000;
        *W(c->r[16] + 108) = 0xFFFFA000u;
        if (*B(c->r[16] + 0x33D) != 0) {
            ARG(0) = (uint32_t)S16(ARG(0) + 18);
            c->r[5] = (uint32_t)S16(c->r[16] + 18);
            *W(c->r[16] + 104) = 0;
            *W(c->r[16] + 96) = (ARG(0) - c->r[5]) << 12;
        } else {
            *W(c->r[16] + 96) = 0xE0000;
            *W(c->r[16] + 104) = 0xFFFF8000u;
            if (*B(c->r[16] + 11) == 0) {
                *W(c->r[16] + 96) = 0 - *W(c->r[16] + 96);
                *W(c->r[16] + 104) = 0 - *W(c->r[16] + 104);
            }
        }
        ARG(0) = c->r[16]; c->r[5] = 0x23;
        c->r[31] = 0x0891AAA8u; f_088616EC(c);
    } else {
        if (S8(c->r[16] + 123) != 0 && *B(ARG(0) + 117) != 0xFF) {
            *B(c->r[16] + 0x33D) = 0xFF;
            *B(c->r[16] + 123) = 0;
        }
        ARG(0) = (uint32_t)S16(ARG(0) + 18);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        if (ARG(0) - c->r[5] + 0x24 < 0x49u) {
            *W(c->r[16] + 104) = 0;
            *W(c->r[16] + 96) = 0;
        }
        ARG(0) = c->r[16]; c->r[31] = 0x0891AB04u; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): at a +77 of 1 (cleared) the next step at +7 and a 0x3B object of kind 6 (shown, +88 the
 * fighter, its facing, 0x33 in front and 0x3B over the floor, +86 from +337, +164) kept at +96, then a
 * 0x08822D2C child of kind 0x1F set up by 0x0893B604 (+255 and +347 clear, +346 from +78, +112 0xFFF,
 * +96 the object) and linked (+228, +536 on); then 0x08861848. */
SFA_FUNC(08937F24, spawn_3b_and_child) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == c->r[6]) {
        *B(c->r[16] + 77) = 0;
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        ARG(0) = 0x3B; c->r[5] = 6;
        c->r[31] = 0x08937F60u; f_08822EAC(c);
        ARG(0) = c->r[2];
        c->r[5] = 1;
        if (ARG(0) != 0) {
            *B(ARG(0) + 9) = 1;
            *W(ARG(0) + 88) = c->r[16];
            *B(ARG(0) + 11) = *B(c->r[16] + 11);
            c->r[17] = (uint32_t)S16(c->r[16] + 18);
            *H(ARG(0) + 18) = (uint16_t)(c->r[17] + (*B(c->r[16] + 11) != 0 ? 0x33 : 0xFFFFFFCDu));
            c->r[17] = (uint32_t)S16(c->r[16] + 132) + 0x3B;
            c->r[5] = ARG(0);
            *H(c->r[5] + 22) = (uint16_t)c->r[17];
            *H(c->r[5] + 86) = (uint16_t)S8(c->r[16] + 337);
            *W(c->r[5] + 164) = *W(c->r[16] + 164);
            *W(c->r[16] + 96) = c->r[5];
            ARG(0) = c->r[16]; c->r[5] = 0x1F; c->r[6] = 0;
            c->r[31] = 0x08937FE0u; f_08822D2C(c);
            c->r[17] = c->r[2];
            if (c->r[17] != 0) {
                ARG(0) = c->r[17]; c->r[5] = c->r[16];
                c->r[31] = 0x08937FF4u; f_0893B604(c);
                *B(c->r[17] + 255) = 0;
                *B(c->r[17] + 346) = (uint8_t)S8(c->r[16] + 78);
                *B(c->r[17] + 347) = 0;
                *H(c->r[17] + 112) = 0xFFF;
                *W(c->r[17] + 96) = *W(c->r[16] + 96);
                *W(c->r[16] + 228) = c->r[17];
                *B(c->r[16] + 536) = (uint8_t)(*B(c->r[16] + 536) + 1);
            }
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0893802Cu; f_08861848(c);
    tail_s0_s1(c);
}

void f_0897CAD4(Cpu *c); void f_0886E3CC(Cpu *c); void f_0886DEC8(Cpu *c); void f_0886AE04(Cpu *c);
void f_0886BE50(Cpu *c); void f_0886BB1C(Cpu *c); void f_088D3140(Cpu *c); void f_088D3EC0(Cpu *c);

/* (player): the 0x09517A78 settings (+858 into +37, six words from +868 into +60) copied into its
 * 0x354-byte block (the +784 pointer of 0x092E3EA0 / 0x092E4338 for side 0, else 0x09358528 /
 * 0x0935887C, by bit 1 of +53 of 0x08E75910), then that block copied into slot +5 (row of 0x08A123D8)
 * of 0x09517E38. */
SFA_FUNC(0883E530, store_player_block) {
    c->r[6] = 0x08E75910u;
    c->r[9] = (uint32_t)S8(ARG(0) + 11);
    c->r[8] = (uint32_t)S8(c->r[6] + 53) & 1;
    c->r[7] = 0x09517A78u;
    c->r[5] = 0x08A123D8u;
    if (c->r[9] == 0) {
        c->r[8] = c->r[8] != 0 ? 0x092E3EA0u : 0x092E4338u;
        c->r[9] = *W(c->r[8] + 784);
    } else {
        c->r[9] = c->r[8] != 0 ? 0x09358528u : 0x0935887Cu;
    }
    c->r[10] = c->r[7];
    c->r[11] = (uint32_t)S8(c->r[10] + 858);
    *B(c->r[9] + 37) = (uint8_t)c->r[11];
    for (c->r[7] = 0; (int32_t)c->r[7] < 6; c->r[7]++) {
        c->r[11] = *W(c->r[10] + 868);
        *W(c->r[9] + 60) = c->r[11];
        c->r[10] += 4;
        c->r[9] += 4;
    }
    c->r[7] = (uint32_t)S8(ARG(0) + 5);
    ARG(0) = (uint32_t)S8(ARG(0) + 11);
    c->r[5] = (uint32_t)S8(c->r[7] * 3 + c->r[5]);
    if (ARG(0) == 0) c->r[8] = *W(c->r[8] + 784);
    else c->r[8] = (S8(c->r[6] + 53) & 1) ? 0x09358528u : 0x0935887Cu;
    c->r[5] = mul_lo(c, c->r[5], 0x354) + 0x09517E38u;
    for (c->r[7] = 0; c->r[7] < 0x354u; c->r[7]++) {
        *B(c->r[5]) = *B(c->r[8]);
        c->r[8] += 1;
        c->r[5] += 1;
    }
    ARG(0) = 0;
}

/* (fighter, +92 the owner): three 0x08822EAC objects of kind 9 (2) for the owner (+14, +82 from its
 * +338, +88 the owner, +78 0x10 / 0x24 / 0x34, +73 2 / 1 / 2); once the third is made the owner's +702
 * and +703 are set and 0x0887C408 (+337, 0x2D). */
SFA_FUNC(08978BEC, spawn_three_9) {
    static const uint32_t ra[3] = { 0x08978C10u, 0x08978C54u, 0x08978C98u };
    static const uint8_t look[3] = { 0x10, 0x24, 0x34 }, air[3] = { 2, 1, 2 };
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 92);
    *W(c->r[29] + 24) = c->r[31];
    for (int k = 0; k < 3; k++) {
        ARG(0) = 9; c->r[5] = 2;
        c->r[31] = ra[k]; f_08822EAC(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            *B(ARG(0) + 14) = *B(c->r[17] + 14);
            c->r[6] = look[k];
            *H(ARG(0) + 82) = (uint16_t)S8(c->r[17] + 338);
            *W(ARG(0) + 88) = c->r[17];
            c->r[5] = air[k];
            *B(ARG(0) + 78) = look[k];
            *B(ARG(0) + 73) = air[k];
            if (k == 2) {
                *B(c->r[17] + 703) = 1;
                *B(c->r[17] + 702) = 1;
                c->r[5] = (uint32_t)S8(c->r[16] + 337);
                ARG(0) = c->r[16]; c->r[6] = 0x2D;
                c->r[31] = 0x08978CECu; f_0887C408(c);
            }
        }
    }
    tail_s0_s1(c);
}

/* (fighter): at a +77 hit the next step at +7 with 3 at +82 and a 0x08822D2C child of kind 0x24 (0x24)
 * (0x0886E3CC (0xA, 0x14) for the fighter, +255 6, +346 and +112 from +194, +80, +347 clear,
 * 0x0897CAD4, +311 2, +312 8, +260 from 0x08A925EC) linked (+228, +536 on); then 0x08861848 and a +76
 * nudge (cleared) of +18 the facing way. */
SFA_FUNC(0897C9B8, spawn_child_24) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        *H(c->r[16] + 82) = 3;
        ARG(0) = c->r[16]; c->r[5] = 0x24; c->r[6] = 0x24;
        c->r[31] = 0x0897C9F8u; f_08822D2C(c);
        c->r[17] = c->r[2];
        if (c->r[17] != 0) {
            ARG(0) = c->r[16]; c->r[5] = 0xA; c->r[6] = 0x14;
            c->r[31] = 0x0897CA10u; f_0886E3CC(c);
            *B(c->r[17] + 346) = (uint8_t)S8(c->r[16] + 194);
            *H(c->r[17] + 112) = (uint16_t)((uint32_t)S8(c->r[16] + 194) + 2);
            *B(c->r[17] + 255) = 6;
            *B(c->r[17] + 80) = (uint8_t)S8(c->r[16] + 80);
            *B(c->r[17] + 347) = 0;
            ARG(0) = c->r[16]; c->r[5] = c->r[17];
            c->r[31] = 0x0897CA48u; f_0897CAD4(c);
            *W(c->r[16] + 228) = c->r[17];
            *B(c->r[16] + 536) = (uint8_t)(*B(c->r[16] + 536) + 1);
            *B(c->r[17] + 311) = 2;
            *B(c->r[17] + 312) = 8;
            c->r[5] = 0x08A925ECu;
            *B(c->r[17] + 260) = (uint8_t)S8((uint32_t)S8(c->r[16] + 194) + c->r[5]);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0897CA88u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) != 0) {
        c->r[5] = ARG(0);
        *B(c->r[16] + 76) = 0;
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        *H(c->r[16] + 18) = (uint16_t)(ARG(0) + (*B(c->r[16] + 11) != 0 ? c->r[5] : ~c->r[5]));
    }
    tail_s0_s1(c);
}

/* Two copies: (fighter): 0x0886AE04 with 0x5B (0x5C with +193): when it fails the next step and 0x2E;
 * otherwise the facing set (towards the 0x08821330 partner past 0xC0 with +373, else turned by pad +752
 * bit 1), 12 at +82 and step 2 with 0x20 and 0x0886DDCC, or with +193 step 7 turned round and dropping
 * (-0x4000) with 0x1F and 0x0886DEC8. */
static void start_turn_5b_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = S8(c->r[16] + 193) != 0 ? 0x5C : 0x5B;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_0886AE04(c);
    if (c->r[2] == 0) {
        c->r[5] = *B(c->r[16] + 7) + 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        ARG(0) = c->r[16]; c->r[5] = 0x2E;
        c->r[31] = b[6]; f_088616EC(c);
        tail_s0_s1(c);
        return;
    }
    c->r[17] = 0xC;
    if (S8(c->r[16] + 373) != 0) {
        *B(c->r[16] + 11) = 0;
        ARG(0) = c->r[16]; c->r[31] = b[1]; f_08821330(c);
        ARG(0) = (uint32_t)S16(c->r[2] + 18) + 0xC0;
        c->r[5] = (int32_t)ARG(0) < (int32_t)(uint32_t)S16(c->r[16] + 18);
        if (c->r[5] == 0) { c->r[5] = 1; *B(c->r[16] + 11) = 1; }
    } else {
        c->r[5] = *H(c->r[16] + 752) & 1;
        if (c->r[5] != 0) { c->r[5] = *B(c->r[16] + 11) ^ 1; *B(c->r[16] + 11) = (uint8_t)c->r[5]; }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    if (ARG(0) == 0) {
        *B(c->r[16] + 7) = 2;
        *H(c->r[16] + 82) = (uint16_t)c->r[17];
        ARG(0) = c->r[16]; c->r[5] = 0x20;
        c->r[31] = b[2]; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[31] = b[3]; f_0886DDCC(c);
    } else {
        *B(c->r[16] + 7) = 7;
        *B(c->r[16] + 11) = (uint8_t)(*B(c->r[16] + 11) ^ 1);
        *W(c->r[16] + 96) = 0;
        *W(c->r[16] + 100) = 0;
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 108) = 0xFFFFC000u;
        *H(c->r[16] + 82) = (uint16_t)c->r[17];
        ARG(0) = c->r[16]; c->r[5] = 0x1F;
        c->r[31] = b[4]; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[31] = b[5]; f_0886DEC8(c);
    }
    tail_s0_s1(c);
}

/* (fighter): the turning start. */
SFA_FUNC(089924AC, start_turn_5b_c) {
    static const uint32_t b[7] = { 0x089924DCu, 0x089924FCu, 0x08992558u, 0x08992560u, 0x089925A0u,
                                   0x089925A8u, 0x089925C4u };
    start_turn_5b_at(c, b);
}

/* (fighter): the same as 0x089924AC. */
SFA_FUNC(089987FC, start_turn_5b_d) {
    static const uint32_t b[7] = { 0x0899882Cu, 0x0899884Cu, 0x089988A8u, 0x089988B0u, 0x089988F0u,
                                   0x089988F8u, 0x08998914u };
    start_turn_5b_at(c, b);
}

/* (fighter): with +75 negative 0x0886469C and 0x088D3EC0; a negative +77 asks 0x0886BE50 (1: back to step 0 with +567
 * clear); without +373 a +123 hit with pad +760 at 0x20 (& 0x70) and no +752 direction starts the dash
 * (the next step, +123 clear, +194 1, +235 set, faces +697, 0x08863114, 0x0886CA2C (+194), +96 0x100000,
 * 0x088D3140, step 0x1F); otherwise 0x0886BB1C (taken: step 0 with +567 -1) and 0x088D3EC0. */
SFA_FUNC(089B88F0, dash_or_guard) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        c->r[31] = 0x089B8910u; f_0886469C(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089B8A20u; f_088D3EC0(c);
        frame_s0_out(c);
        return;
    }
    if (S8(c->r[16] + 77) < 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089B892Cu; f_0886BE50(c);
        ARG(0) = 1;
        if (c->r[2] == ARG(0)) {
            *B(c->r[16] + 7) = 0;
            *B(c->r[16] + 567) = 0;
            frame_s0_out(c);
            return;
        }
    }
    int dash = 0;
    if (S8(c->r[16] + 373) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 123);
        if (ARG(0) != 0) {
            c->r[5] = 0x20;
            dash = (*H(c->r[16] + 760) & 0x70) == c->r[5] && (*H(c->r[16] + 752) & 0xF) == 0;
        }
    }
    if (dash) {
        c->r[5] = 1;
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        *B(c->r[16] + 123) = 0;
        ARG(0) = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 194) = 1;
        *B(c->r[16] + 235) = 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x089B89D4u; f_08863114(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16]; c->r[31] = 0x089B89E0u; f_0886CA2C(c);
        *W(c->r[16] + 96) = 0x100000;
        *W(c->r[16] + 104) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x089B89F4u; f_088D3140(c);
        ARG(0) = c->r[16]; c->r[5] = 0x1F;
        c->r[31] = 0x089B8A00u; f_08861674(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089B8998u; f_0886BB1C(c);
    ARG(0) = 0xFFFFFFFFu;
    if (c->r[2] != 0) {
        *B(c->r[16] + 7) = 0;
        *B(c->r[16] + 567) = 0xFF;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089B8A20u; f_088D3EC0(c);
    frame_s0_out(c);
}

void f_08822F54(Cpu *c); void f_08923864(Cpu *c); void f_0886163C(Cpu *c);

/* (tail, a0 the other, a1 the fighter, a2 the pad, a3 the amount, t0, t1 the kind): whether a hit of
 * this kind counts for the stun meter (kind 3 by the +791/+816 counters and +126, kind 4 by the pad's
 * +19 against t0, kind 5 by the other's +135; +810 at 4 never); then +778 takes the amount (one eighth
 * more with +588) and +112 loses it (kept from going negative in mode 2, or with the pad's +8 bit 0x80),
 * +782 the amount and +780 the most so far. */
SFA_FUNC(08872A1C, stun_meter_add) {
    c->r[10] = 3;
    if (c->r[9] == c->r[10]) {
        c->r[10] = 4;
        c->r[8] = (uint32_t)S8(c->r[5] + 791);
        ARG(0) = *W(c->r[5] + 816);
        if (c->r[8] == 0) {
            int none = ARG(0) == 0;
            ARG(0) = c->r[8] + 1;
            if (none) return;
            *B(c->r[5] + 791) = (uint8_t)ARG(0);
        } else if (ARG(0) == 0) {
            ARG(0) = (int32_t)S8(c->r[5] + 126) < 2;
            if (ARG(0) != 0) { *B(c->r[5] + 791) = 0; return; }
        }
    } else {
        c->r[10] = 4;
        if (c->r[9] == c->r[10]) {
            ARG(0) = *B(c->r[6] + 19);
            if (ARG(0) != c->r[8]) return;
        } else {
            c->r[8] = 5;
            if (c->r[9] == c->r[8]) {
                ARG(0) = (uint32_t)S8(ARG(0) + 135);
                if (ARG(0) == 0) return;
            }
        }
    }
    ARG(0) = (uint32_t)S8(c->r[5] + 810);
    c->r[8] = 4;
    if (ARG(0) == c->r[8]) return;
    c->r[9] = (uint32_t)S8(c->r[5] + 588);
    c->r[8] = 2;
    ARG(0) = (uint32_t)S16(c->r[5] + 778);
    if (c->r[9] != 0) {
        c->r[9] = (uint32_t)((int32_t)c->r[7] >> 3);
        c->r[7] = (uint32_t)(int32_t)(int16_t)(c->r[7] + c->r[9]);
    }
    c->r[9] = (uint32_t)S16(c->r[5] + 112) - c->r[7];
    *H(c->r[5] + 112) = (uint16_t)c->r[9];
    c->r[10] = 0x08E70000u;
    c->r[9] = (uint32_t)S8(0x08E75910u + 114);
    int keep;
    if (c->r[9] == c->r[8]) {
        keep = 1;
    } else {
        c->r[6] = *B(c->r[6] + 8) & 0x80;
        keep = c->r[6] != 0;
    }
    if (keep) {
        c->r[6] = (uint32_t)S16(c->r[5] + 112);
        if ((int32_t)c->r[6] < 0) *H(c->r[5] + 112) = 0;
    }
    ARG(0) += c->r[7];
    *H(c->r[5] + 778) = (uint16_t)ARG(0);
    *H(c->r[5] + 782) = (uint16_t)c->r[7];
    c->r[6] = (uint32_t)S16(c->r[5] + 780);
    ARG(0) = (uint32_t)S16(c->r[5] + 778);
    c->r[6] = (int32_t)c->r[6] < (int32_t)ARG(0);
    if (c->r[6] != 0) *H(c->r[5] + 780) = (uint16_t)ARG(0);
}

/* (fighter): 0x08861848 until +75 goes negative; then 0x0886A6D4 with 0x58 (0x59 with +193): when it
 * fails the next step and 0x28; otherwise the facing set (away from the layer 0x092E88A0 past 0xC0 with
 * +373, else from the +362 pad bit 1) and step 6 with 0, or with +193 step 3 with 180 at +240, +82 clear
 * and 3. */
SFA_FUNC(088FF72C, start_turn_58) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        c->r[31] = 0x088FF74Cu; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = S8(c->r[16] + 193) != 0 ? 0x59 : 0x58;
    ARG(0) = c->r[16]; c->r[31] = 0x088FF770u; f_0886A6D4(c);
    if (c->r[2] == 0) {
        c->r[5] = *B(c->r[16] + 7) + 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        ARG(0) = c->r[16]; c->r[5] = 0x28;
        c->r[31] = 0x088FF7A4u; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    if (S8(c->r[16] + 373) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x088FF7BCu; f_08821330(c);
        ARG(0) = ((uint32_t)S16(0x092E88A0u + 18) + 0xC0) & 0xFFFF;
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        *B(c->r[16] + 11) = (int32_t)ARG(0) < (int32_t)c->r[5] ? 0 : 1;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        if (ARG(0) & 3) *B(c->r[16] + 11) = (ARG(0) & 1) ? 1 : 0;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    if (c->r[5] != 0) {
        *B(c->r[16] + 7) = 3;
        *H(c->r[16] + 240) = 0xB4;
        *H(c->r[16] + 82) = 0;
        c->r[5] = 3;
    } else {
        *B(c->r[16] + 7) = 6;
        c->r[5] = 0;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x088FF84Cu; f_088616EC(c);
    frame_s0_out(c);
}

/* Two 0x20 objects for a pair spark: copied from the fighter (+14, +12, +13, +38, facing, +78 0x30, +88
 * the fighter, +86 from +337, +164) with its speeds; kept at the fighter's slot. */
static void pair_spark_child(Cpu *c, uint32_t o, uint32_t slot, uint32_t vx, uint32_t vz) {
    *B(o + 14) = *B(c->r[16] + 14);
    *B(o + 12) = (uint8_t)S8(c->r[16] + 12);
    *B(o + 13) = *B(c->r[16] + 13);
    *H(o + 38) = (uint16_t)S16(c->r[16] + 38);
    *B(o + 78) = (uint8_t)c->r[17];
    *B(o + 11) = *B(c->r[16] + 11);
    *W(o + 88) = c->r[16];
    *W(c->r[16] + slot) = o;
    *W(o + 96) = vx;
    *W(o + 104) = vz;
    *H(o + 86) = (uint16_t)S8(c->r[16] + 337);
    *W(o + 164) = *W(c->r[16] + 164);
}

/* (fighter): two 0x20 sparks (0x08822F54 kinds 0 and 1), kept at +48 and +52, one running out each way
 * (+96 0x50000 / -0x50000, +104 -0x5000 / 0x5000). */
SFA_FUNC(0891D7C4, spawn_pair_sparks) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = 0x20; c->r[5] = 0;
    c->r[31] = 0x0891D7E4u; f_08822F54(c);
    ARG(0) = c->r[2];
    c->r[5] = ARG(0);
    if (ARG(0) != 0) {
        c->r[17] = 0x30;
        pair_spark_child(c, c->r[5], 48, 0x50000, 0xFFFFB000u);
        ARG(0) = 0x20; c->r[5] = 1;
        c->r[31] = 0x0891D85Cu; f_08822F54(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            pair_spark_child(c, ARG(0), 52, 0xFFFB0000u, 0x5000);
            c->r[5] = *W(c->r[16] + 164);
            c->r[6] = 0x5000;
        }
    }
    tail_s0_s1(c);
}

/* (fighter): 0x08861848 and +237 1 (-1 without +81); a +77 of 2 clears it and sets +573 from 0x08A66E00
 * by the 0x0886E294 pick (+81) or +194; without +77 (and +76 not 1, +237 cleared either way)
 * 0x08923864 and, landed, the next step, 0x0887C614, the bounce (+100 0x28000, +108 -0x3000, +96/+104
 * 0xA0000 / -0x1000 the facing way) and step +194 + 0x20. */
SFA_FUNC(089224F0, land_bounce_by_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08922504u; f_08861848(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 81);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = c->r[5] != 0 ? 1 : 0xFFFFFFFFu;
    *B(c->r[16] + 237) = (uint8_t)c->r[5];
    if (ARG(0) != 0) {
        c->r[5] = 2;
        if (ARG(0) == c->r[5]) {
            *B(c->r[16] + 237) = 0;
            ARG(0) = c->r[16]; c->r[31] = 0x089225E4u; f_0886E294(c);
            c->r[5] = (uint32_t)S8(c->r[16] + 81);
            ARG(0) = c->r[5] != 0 ? c->r[2] : (uint32_t)S8(c->r[16] + 194);
            c->r[5] = 0x08A66E00u;
            *B(c->r[16] + 573) = (uint8_t)S8(ARG(0) + c->r[5]);
        }
        frame_s0_out(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    c->r[5] = 1;
    *B(c->r[16] + 237) = 0;
    if (ARG(0) != c->r[5]) {
        ARG(0) = c->r[16]; c->r[31] = 0x08922544u; f_08923864(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 132) & 0xFFFF;
        c->r[5] = (uint32_t)S16(c->r[16] + 22) & 0xFFFF;
        if (!((int32_t)ARG(0) < (int32_t)c->r[5])) {
            c->r[5] = *B(c->r[16] + 7) + 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            ARG(0) = c->r[16]; c->r[31] = 0x08922574u; f_0887C614(c);
            *W(c->r[16] + 100) = 0x28000;
            *W(c->r[16] + 108) = 0xFFFFD000u;
            if (*B(c->r[16] + 11) != 0) {
                *W(c->r[16] + 96) = 0xA0000;
                *W(c->r[16] + 104) = 0xFFFFF000u;
            } else {
                *W(c->r[16] + 96) = 0xFFF60000u;
                *W(c->r[16] + 104) = 0x1000;
            }
            c->r[5] = ((uint32_t)S8(c->r[16] + 194) + 0x20) & 0xFFFF;
            ARG(0) = c->r[16]; c->r[31] = 0x089225C8u; f_088616EC(c);
        }
    }
    frame_s0_out(c);
}

/* (fighter, +92 the partner): at step 0 (shown) a team-up start when the partner is in its phase 10
 * with +373 (and neither +79 of 0x092E1228 nor this one's +373; +415 not set unless in mode 9): a 0x19
 * object of kind 2 for it (+656 0x20), +372 clear and 0x0886163C (0x31); otherwise step 2, or at step 1
 * step 2 in mode 2 of 0x08E75910; steps 2 and on wait for +75 to go negative to restart (0x0886163C 0),
 * else 0x08861848. */
SFA_FUNC(0894E9C4, team_up_start) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = *W(c->r[16] + 92);
    if (ARG(0) == 0) {
        *B(c->r[16] + 7) = 1;
        *B(c->r[16] + 1) = 1;
        int start = S8(0x092E1228u + 79) == 0;
        if (start && S8(c->r[16] + 415) >= 0) start = S8(0x08E75910u + 114) == 9;
        if (start) start = S8(c->r[16] + 373) == 0 && S8(c->r[5] + 373) != 0 && S8(c->r[5] + 338) == 0xA;
        if (start) {
            ARG(0) = 0x19; c->r[5] = 2;
            c->r[31] = 0x0894EA54u; f_08822EAC(c);
            ARG(0) = c->r[2];
            if (ARG(0) != 0) {
                *W(ARG(0) + 88) = c->r[16];
                *B(c->r[16] + 656) = 0x20;
            }
            *B(c->r[16] + 372) = 0;
            ARG(0) = c->r[16]; c->r[5] = 0x31;
            c->r[31] = 0x0894EA7Cu; f_0886163C(c);
            frame_s0_out(c);
            return;
        }
        *B(c->r[16] + 7) = 2;
    } else if (ARG(0) == 1) {
        c->r[5] = *H(0x08E75910u + 6);
        ARG(0) = 2;
        if (c->r[5] == ARG(0)) *B(c->r[16] + 7) = 2;
        frame_s0_out(c);
        return;
    }
    ARG(0) = 1;
    if (S8(c->r[16] + 75) < 0) {
        *B(c->r[16] + 4) = 1;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 0;
        *B(c->r[16] + 7) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0;
        c->r[31] = 0x0894EADCu; f_0886163C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x0894EAECu; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): 0x08861848; with +75 negative 0x0886469C; at a +77 hit (cleared) a 0x08822D2C child of
 * kind 0x25 (3) copied from it (+122, +121, +81, +194 + 9 into +346 and * 2 + 3 into +112, +255 3, +347
 * 1, +14, facing, +12, +13, +38, the place, +88 the fighter, +260 from 0x08AA2B4C, +311 2, +312 8) and
 * +536 on. */
SFA_FUNC(089AC46C, spawn_child_25) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089AC480u; f_08861848(c);
    if (S8(c->r[16] + 75) < 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089AC494u; f_0886469C(c);
        frame_s0_out(c);
        return;
    }
    if (S8(c->r[16] + 77) != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x25; c->r[6] = 3;
        c->r[31] = 0x089AC4B8u; f_08822D2C(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            uint32_t o = ARG(0), s = c->r[16];
            *B(o + 122) = (uint8_t)S8(s + 122);
            *B(o + 121) = (uint8_t)S8(s + 121);
            *B(o + 81) = (uint8_t)S8(s + 81);
            *B(o + 346) = (uint8_t)((uint32_t)S8(s + 194) + 9);
            *H(o + 112) = (uint16_t)(((uint32_t)S8(s + 194) << 1) + 3);
            *B(o + 255) = 3;
            *B(o + 347) = 1;
            *B(o + 14) = *B(s + 14);
            *B(o + 11) = *B(s + 11);
            *B(o + 12) = (uint8_t)S8(s + 12);
            *B(o + 13) = *B(s + 13);
            *H(o + 38) = (uint16_t)S16(s + 38);
            *W(o + 16) = *W(s + 16);
            *W(o + 88) = s;
            *W(o + 20) = *W(s + 20);
            *B(s + 536) = (uint8_t)(*B(s + 536) + 1);
            *B(o + 260) = (uint8_t)S8((uint32_t)S8(s + 194) + 0x08AA2B4Cu);
            *B(o + 311) = 2;
            *B(o + 312) = 8;
            c->r[5] = 8; c->r[6] = 2;
        }
    }
    frame_s0_out(c);
}

void f_088D5E44(Cpu *c); void f_0887C4CC(Cpu *c); void f_08848654(Cpu *c); void f_089C47B0(Cpu *c);

/* (window): set up on the first visit (+128; not while +98): shown, layer 7, the 0x12 frame at
 * (0x64, or 0x4C when 0x088D5E44 says so; 0x54), size 0x10 and its colours (+36.. 0, +42.. 0xFF 0xC0
 * 0x80 0xA0, +48.. 0); afterwards its 0x08A12DF0 text by 0x0880A6CC at (0x10, 0x7C, or 0x94) (s0, s1 and
 * ra kept at +32, 0x30 frame). */
SFA_FUNC(088435B0, window_setup_or_text) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 36) = c->r[17];
    c->r[17] = *B(ARG(0) + 128);
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 40) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[17] != 0) {
        c->r[31] = 0x08843684u; f_088D5E44(c);
        int low = c->r[2] != 0;
        ARG(0) = 0x08A12DF0u; c->r[5] = 1; c->r[6] = 0x10; c->r[8] = 9;
        c->r[7] = low ? 0x94 : 0x7C;
        c->r[31] = low ? 0x088436C0u : 0x088436A4u; f_0880A6CC(c);
    } else if (*H(c->r[16] + 98) == 0) {
        *B(c->r[16] + 128) = 1;
        *B(c->r[16] + 93) = 1;
        *B(c->r[16] + 2) = 0;
        *B(c->r[16] + 55) = 7;
        c->r[17] = 0xFF;
        *B(c->r[16] + 56) = 0;
        *B(c->r[16] + 136) = 0xFF;
        *B(c->r[16] + 3) = 0;
        ARG(0) = 0x12;
        *H(c->r[16] + 6) = 0x12;
        c->r[5] = 1;
        c->r[31] = 0x0884360Cu; f_088D5E44(c);
        *H(c->r[16] + 10) = c->r[2] != 0 ? 0x4C : 0x64;
        *H(c->r[16] + 12) = 0;
        *H(c->r[16] + 24) = 0;
        *H(c->r[16] + 14) = 0x54;
        *H(c->r[16] + 26) = 0x10;
        for (int k = 0; k < 4; k++) { *B(c->r[16] + 36 + k) = 0; *B(c->r[16] + 48 + k) = 0; }
        *B(c->r[16] + 42) = 0xFF;
        *B(c->r[16] + 43) = 0xC0;
        *B(c->r[16] + 44) = 0x80;
        *B(c->r[16] + 45) = 0xA0;
        ARG(0) = 0xA0; c->r[5] = 0x80;
    } else {
        ARG(0) = c->r[17] + 1;
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* (tail, a0 a choice, a1 the picked item, s0 the menu): the menu's next page (+1) for items 4 (2, +22
 * clear, +27 from +48 of 0x08E75910), 1 (5, +23 set), a0 (3), 7 (6, +3 set) and 3 (9, +22 clear), each
 * with sound 0x39 (0x0887C4CC); then 0x08848654 (0x08A134E8, 9) and s0, s1 and ra back from +16 and the
 * 0x20 frame gone. */
SFA_FUNC(08848AC4, menu_pick_tail) {
    static const uint32_t ra[5] = { 0x08848B04u, 0x08848B40u, 0x08848B70u, 0x08848BA8u, 0x08848BE0u };
    int k = -1;
    if (c->r[5] == 4) k = 0;
    else if (c->r[5] == 1) k = 1;
    else if (c->r[5] == ARG(0)) k = 2;
    else if (c->r[5] == 7) k = 3;
    else if (c->r[5] == 3) k = 4;
    c->r[6] = 1;
    if (k >= 0) {
        static const uint8_t page[5] = { 2, 5, 3, 6, 9 };
        *B(c->r[16] + 1) = page[k];
        *B(c->r[16] + 2) = 0;
        *B(c->r[16] + 3) = k == 3 ? 1 : 0;
        if (k == 0 || k == 4) *B(c->r[16] + 22) = 0;
        if (k == 0) *B(c->r[16] + 27) = (uint8_t)S8(0x08E75910u + 48);
        if (k == 1) *B(c->r[16] + 23) = 1;
        ARG(0) = 6; c->r[5] = 0x39; c->r[6] = 0xC0;
        c->r[31] = ra[k]; f_0887C4CC(c);
    }
    ARG(0) = 0x08A134E8u; c->r[5] = 9;
    c->r[31] = 0x08848BF0u; f_08848654(c);
    tail_s0_s1(c);
}

/* (fighter): 0x08861848; at a +77 of 1 the next step with 8 at +82 and a 0x08822D2C child of kind 2 (4)
 * copied from it (+122, +121, +81, +194 + 12 into +346 and * 2 + 3 into +112, +255 3, +347 1, +14,
 * facing, +12, +38, the place, +88 the fighter, +260 from 0x08A497E0, +311 2, +312 8) and +536 on (s0..s2
 * and ra kept at +16). */
SFA_FUNC(088F9900, spawn_child_2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x088F991Cu; f_08861848(c);
    c->r[18] = 1;
    if ((uint32_t)S8(c->r[16] + 77) == c->r[18]) {
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        c->r[17] = 8;
        *H(c->r[16] + 82) = 8;
        ARG(0) = c->r[16]; c->r[5] = 2; c->r[6] = 4;
        c->r[31] = 0x088F9950u; f_08822D2C(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            uint32_t o = ARG(0), s = c->r[16];
            *B(o + 122) = (uint8_t)S8(s + 122);
            *B(o + 121) = (uint8_t)S8(s + 121);
            *B(o + 81) = (uint8_t)S8(s + 81);
            *B(o + 346) = (uint8_t)((uint32_t)S8(s + 194) + 0xC);
            *H(o + 112) = (uint16_t)(((uint32_t)S8(s + 194) << 1) + 3);
            *B(o + 255) = 3;
            *B(o + 347) = 1;
            *B(o + 14) = *B(s + 14);
            *B(o + 11) = *B(s + 11);
            *B(o + 12) = (uint8_t)S8(s + 12);
            *H(o + 38) = (uint16_t)S16(s + 38);
            *W(o + 16) = *W(s + 16);
            *W(o + 88) = s;
            *W(o + 20) = *W(s + 20);
            *B(s + 536) = (uint8_t)(*B(s + 536) + 1);
            *B(o + 260) = (uint8_t)S8((uint32_t)S8(s + 194) + 0x08A497E0u);
            *B(o + 311) = 2;
            *B(o + 312) = 8;
            c->r[5] = *B(o + 260); c->r[6] = 2;
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): with pad +290 bit 4 at +194 2 from at least 48 up the air restart (+4 1, +6 5, 0x0886CA2C
 * (2), step 0x30); otherwise 0x0886CA2C (+194) and 0x08861674 with +194 plus 0x24 (0x2A in the air)
 * when the +194 half of 0x08A743C8 is not under +508, else plus 0xC (0x12) with +386 at -1, else 0x40
 * (0x43). */
SFA_FUNC(0893C9A4, attack_by_508) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *H(c->r[16] + 290) & 4;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    if (c->r[5] != 0 && ARG(0) == 2
        && !((int32_t)((uint32_t)S16(c->r[16] + 22) & 0xFFFF) < (int32_t)(((uint32_t)S16(c->r[16] + 132) + 0x30) & 0xFFFF))) {
        *B(c->r[16] + 4) = 1;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 5;
        *B(c->r[16] + 7) = 0;
        ARG(0) = c->r[16]; c->r[5] = 2;
        c->r[31] = 0x0893CA38u; f_0886CA2C(c);
        ARG(0) = c->r[16]; c->r[5] = 0x30;
        c->r[31] = 0x0893CA44u; f_08861674(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x0893C9FCu; f_0886CA2C(c);
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    c->r[7] = c->r[6] != 0 ? 0x12 : 0xC;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[8] = *H(ARG(0) + ARG(0) + 0x08A743C8u);
    c->r[9] = (uint32_t)S16(c->r[16] + 508) & 0xFFFF;
    if (!((int32_t)c->r[8] < (int32_t)c->r[9])) {
        c->r[5] = (uint32_t)(int32_t)(int16_t)(c->r[7] + 0x18) + ARG(0);
    } else if ((uint32_t)S8(c->r[16] + 386) == 0xFFFFFFFFu) {
        c->r[5] = c->r[7] + ARG(0);
    } else {
        c->r[5] = (c->r[6] != 0 ? 0x43 : 0x40) + ARG(0);
    }
    c->r[5] &= 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x0893CABCu; f_08861674(c);
    frame_s0_out(c);
}

/* (fighter): without +373 a +123 hit with pad +760 bit 0x80 (or the +832 press, used up) and no +752
 * direction starts the dash (the next step, +123 and +194 clear, +235 set, faces +697, 0x08863114,
 * 0x0886CA2C (+194), step 0x25); a negative +77 asks 0x0886BE50 (1: back to step 0); otherwise
 * 0x0886BB1C (taken: step 0 with +567 -1); then 0x088D3EC0 and 0x0886469C with +75 negative. */
SFA_FUNC(089BFDF4, dash_or_guard_b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        int dash = 0;
        if (S8(c->r[16] + 123) != 0) {
            ARG(0) = *W(c->r[16] + 832);
            if (ARG(0) != 0) { *W(c->r[16] + 832) = 0; ARG(0) &= 0x80; }
            else ARG(0) = *H(c->r[16] + 760) & 0x80;
            dash = ARG(0) != 0 && (*H(c->r[16] + 752) & 0xF) == 0;
        }
        if (dash) {
            ARG(0) = *B(c->r[16] + 7);
            *B(c->r[16] + 123) = 0;
            *B(c->r[16] + 7) = (uint8_t)(ARG(0) + 1);
            *B(c->r[16] + 194) = 0;
            c->r[5] = (uint32_t)S8(c->r[16] + 697);
            *B(c->r[16] + 235) = 1;
            *B(c->r[16] + 11) = (uint8_t)c->r[5];
            ARG(0) = c->r[16]; c->r[31] = 0x089BFE8Cu; f_08863114(c);
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            ARG(0) = c->r[16]; c->r[31] = 0x089BFE98u; f_0886CA2C(c);
            ARG(0) = c->r[16]; c->r[5] = 0x25;
            c->r[31] = 0x089BFEA4u; f_08861674(c);
            frame_s0_out(c);
            return;
        }
        if (S8(c->r[16] + 77) < 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x089BFEBCu; f_0886BE50(c);
            ARG(0) = 1;
            if (c->r[2] == ARG(0)) {
                *B(c->r[16] + 7) = 0;
                frame_s0_out(c);
                return;
            }
        }
        ARG(0) = c->r[16]; c->r[31] = 0x089BFED0u; f_0886BB1C(c);
        ARG(0) = 0xFFFFFFFFu;
        if (c->r[2] != 0) {
            *B(c->r[16] + 7) = 0;
            *B(c->r[16] + 567) = 0xFF;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089BFF04u; f_088D3EC0(c);
    if (S8(c->r[16] + 75) < 0) { ARG(0) = c->r[16]; c->r[31] = 0x089BFF18u; f_0886469C(c); }
    frame_s0_out(c);
}

/* (object, its +88 the owner): the next step at +4, shown, 0x089C47B0 (6), copied from the owner
 * (+24, +140 + 1, +13, +12, facing, place) and thrown 0x68 back (+96 0x40000 the facing way) from 0xD0
 * up falling at -0x80000, +86 from the owner's +337, +164 and +171 set. */
SFA_FUNC(089C3E24, throw_back_from_owner) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 1) = 1;
    c->r[5] = 6;
    *B(c->r[16] + 78) = 0;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089C3E64u; f_089C47B0(c);
    *H(c->r[16] + 24) = *H(c->r[17] + 24);
    *B(c->r[16] + 140) = (uint8_t)((uint32_t)S8(c->r[17] + 140) + 1);
    *B(c->r[16] + 13) = *B(c->r[17] + 13);
    *B(c->r[16] + 12) = (uint8_t)S8(c->r[17] + 12);
    *B(c->r[16] + 11) = *B(c->r[17] + 11);
    *W(c->r[16] + 16) = *W(c->r[17] + 16);
    *W(c->r[16] + 20) = *W(c->r[17] + 20);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    if (*B(c->r[17] + 11) == 0) {
        *H(c->r[16] + 18) = (uint16_t)(ARG(0) + 0x68);
        *W(c->r[16] + 96) = 0xFFFC0000u;
    } else {
        *H(c->r[16] + 18) = (uint16_t)(ARG(0) - 0x68);
        *W(c->r[16] + 96) = 0x40000;
    }
    *W(c->r[16] + 104) = 0;
    *H(c->r[16] + 22) = (uint16_t)(S16(c->r[16] + 22) + 0xD0);
    *W(c->r[16] + 100) = 0xFFF80000u;
    *W(c->r[16] + 108) = 0;
    *H(c->r[16] + 86) = (uint16_t)S8(c->r[17] + 337);
    *W(c->r[16] + 164) = *W(c->r[17] + 164);
    c->r[5] = 1;
    *B(c->r[16] + 171) = 1;
    tail_s0_s1(c);
}

void f_0881A8E0(Cpu *c); void f_0881B7C8(Cpu *c); void f_0881AB28(Cpu *c); void f_0889693C(Cpu *c);
void f_0894CAF4(Cpu *c); void f_0894CBCC(Cpu *c);

/* (tail, s0 the player, s1 and s3 the two objects): s1 shown (+3 0xFF) and started by 0x0881A8E0 with
 * the player's +308 row of 0x08A07918; then, the same as 0x0881A510 (batch 473), s3 at step 0 to state
 * 6 and step 1, otherwise (with 0x0951F950's +304) by that row's +8: 2 is 0x0881B7C8 with +3 0xFF,
 * others 0x0881AB28 with +3 0xDA (row 0) or 0xFF; then s0..s4 and ra back from +16 and the 0x30 frame
 * gone. */
SFA_FUNC(0881A4D8, pair_start_tail) {
    *B(c->r[17] + 3) = 0xFF;
    c->r[5] = *W(*W(c->r[16] + 308) * 12 + 0x08A07918u);
    ARG(0) = c->r[17];
    c->r[31] = 0x0881A508u; f_0881A8E0(c);
    ARG(0) = *B(c->r[19] + 7);
    c->r[5] = 6;
    if (ARG(0) == 0) {
        *W(c->r[19] + 60) = c->r[5];
        *B(c->r[19] + 131) = 0;
        *B(c->r[19] + 7) = (uint8_t)(ARG(0) + 1);
    } else if (*B(0x0951F950u + 304) != 0) {
        ARG(0) = *W(c->r[16] + 308);
        c->r[5] = 0x08A07918u;
        if (ARG(0) == 2) {
            *B(c->r[19] + 3) = 0xFF;
            c->r[5] = *W(*W(c->r[16] + 308) * 12 + c->r[5] + 8);
            ARG(0) = c->r[19];
            c->r[31] = 0x0881A580u; f_0881B7C8(c);
        } else {
            *B(c->r[19] + 3) = ARG(0) == 0 ? 0xDA : 0xFF;
            c->r[16] = *W(*W(c->r[16] + 308) * 12 + c->r[5] + 8);
            ARG(0) = c->r[19]; c->r[5] = c->r[16];
            c->r[31] = 0x0881A5DCu; f_0881AB28(c);
        }
    }
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (fighter, character, colour, mode): the pick stored (+338, +386, +376; +430, +439, +440 clear); colour
 * 2 is 0 with +440 set (and +439 for character 10); colour 3 and mode 6 are rolled from 0x08A12000 and
 * 0x08A12008; then the shadow characters swapped (4 <-> 0x12, 6 <-> 0x14) by whether the colour is -1
 * (s0, s1 and ra kept at +0, 0x10 frame). */
SFA_FUNC(08838D74, store_pick) {
    c->r[29] -= 0x10;
    *B(ARG(0) + 430) = 0;
    *B(ARG(0) + 439) = 0;
    *B(ARG(0) + 386) = (uint8_t)c->r[6];
    *B(ARG(0) + 440) = 0;
    *B(ARG(0) + 338) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 4) = c->r[17];
    *B(ARG(0) + 376) = (uint8_t)c->r[7];
    c->r[6] = 2;
    c->r[17] = 6;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 8) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == c->r[6]) {
        *B(c->r[16] + 386) = 0;
        ARG(0) = 1;
        c->r[5] = (uint32_t)S8(c->r[16] + 338);
        c->r[6] = 0xA;
        *B(c->r[16] + 440) = 1;
        if (c->r[5] == c->r[6]) *B(c->r[16] + 439) = 1;
    }
    if (S8(c->r[16] + 386) == 3) {
        c->r[31] = 0x08838DE4u; f_08821368(c);
        c->r[5] = 0x08A12000u;
        *B(c->r[16] + 386) = (uint8_t)S8((c->r[2] & 7) + c->r[5]);
    }
    if ((uint32_t)S8(c->r[16] + 376) == c->r[17]) {
        c->r[31] = 0x08838E10u; f_08821368(c);
        c->r[5] = 0x08A12008u;
        *B(c->r[16] + 376) = (uint8_t)S8((c->r[2] & 7) + c->r[5]);
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 386);
    c->r[6] = 0xFFFFFFFFu;
    ARG(0) = (uint32_t)S8(c->r[16] + 338);
    if (c->r[5] == c->r[6]) {
        c->r[5] = 4;
        if (ARG(0) == c->r[5]) { *B(c->r[16] + 338) = 0x12; ARG(0) = (uint32_t)S8(c->r[16] + 338); }
        int six = ARG(0) == c->r[17];
        ARG(0) = 0x14;
        if (six) *B(c->r[16] + 338) = 0x14;
    } else {
        c->r[5] = 0x12;
        if (ARG(0) == c->r[5]) { *B(c->r[16] + 338) = 4; ARG(0) = (uint32_t)S8(c->r[16] + 338); }
        c->r[5] = 0x14;
        if (ARG(0) == c->r[5]) *B(c->r[16] + 338) = (uint8_t)c->r[17];
    }
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[31] = *W(c->r[29] + 8);
    c->r[29] += 0x10;
}

/* (obj): for the looks +3 of 5..12 the jump table at 0x089FFDF8 gives +13 and +84 = the half +4 / +6 (by
 * the side +8) of 0x08B02E2C + the look less 5 or 9, wrapped by 38, + 0xC6; other looks and sides are
 * just the look + 0xC6. */
SFA_FUNC(088C08D4, label_by_look_2e2c) {
    c->r[6] = *B(ARG(0) + 3);
    c->r[5] = c->r[6] - 5;
    c->r[7] = c->r[5] < 8u;
    c->r[8] = c->r[5];
    if (c->r[7] != 0) {
        c->r[5] = 0x08B02E2Cu;
        c->r[8] <<= 2;
        c->r[1] = *W(0x08A00000u + c->r[8] - 520);
        c->r[7] = (uint32_t)S16(c->r[5] + 8);
        uint32_t less;
        switch (c->r[1]) {
        case 0x088C0908u: less = 5; break;
        case 0x088C0984u: less = 9; break;
        default:
            rt_bad_jump(c, c->r[1], 0x088C0900u);
            return;
        }
        c->r[8] = 1;
        if (c->r[7] == 0 || c->r[7] == c->r[8]) {
            int second = c->r[7] != 0;
            c->r[7] = less == 5 ? (second ? 2 : 5) : (second ? 7 : 1);
            *B(ARG(0) + 13) = (uint8_t)c->r[7];
            c->r[5] = (uint32_t)S16(c->r[5] + (second ? 6 : 4)) + c->r[6];
            c->r[6] = (c->r[5] - less) & 0xFF;
            c->r[5] = (int32_t)c->r[6] < 38;
            if (c->r[5] == 0) c->r[6] = (c->r[6] - 38) & 0xFF;
        } else {
            c->r[7] = less == 5 ? 2 : 7;
        }
    }
    c->r[5] = c->r[6] + 0xC6;
    *H(ARG(0) + 84) = (uint16_t)c->r[5];
}

/* (object): set up the pick portrait (+86 0xB, +164 1, look 7 at (-0xC0, 0x70) facing right, +82 8,
 * +12 -1, +13 0x18), 0x0889693C (character from +338 of the side's block 0x092E3EA0 / 0x092E4338, 0x15
 * for 0x25; its +386, +376) and 0x0882196C from the +386 table of 0x08A27A4C (+4) at 8 * the character
 * (s0..s2 and ra kept at +16). */
SFA_FUNC(088CBB2C, pick_portrait_setup) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(0x08E75910u + 53);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[18] = (c->r[5] & 1) ? 0x092E3EA0u : 0x092E4338u;
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    ARG(0) = (uint32_t)S8(c->r[18] + 376);
    *H(c->r[16] + 86) = 0xB;
    *W(c->r[16] + 148) = 0;
    *W(c->r[16] + 164) = 1;
    *H(c->r[16] + 38) = 0;
    *B(c->r[16] + 15) = 0;
    *B(c->r[16] + 14) = 0;
    *B(c->r[16] + 9) = 0;
    *H(c->r[16] + 18) = 0xFF40;
    *H(c->r[16] + 22) = 0x70;
    *H(c->r[16] + 82) = 8;
    *H(c->r[16] + 24) = 7;
    *B(c->r[16] + 12) = 0xFF;
    *B(c->r[16] + 11) = 1;
    *B(c->r[16] + 13) = 0x18;
    ARG(0) &= 0xFFFF;
    c->r[17] = (uint32_t)S8(c->r[18] + 338);
    if (c->r[17] == 0x25) c->r[17] = 0x15;
    c->r[6] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[18] + 386);
    c->r[7] = *B(c->r[16] + 13);
    ARG(0) = c->r[17];
    c->r[31] = 0x088CBC04u; f_0889693C(c);
    c->r[5] = *W(((uint32_t)S8(c->r[18] + 386) << 2) + 0x08A27A4Cu + 4) + (c->r[17] << 3);
    ARG(0) = c->r[16]; c->r[31] = 0x088CBC2Cu; f_0882196C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter, +92 the partner): step 0 takes its speeds from the first (second for character 0x13) row
 * of 0x08A79394, airborne, then 0x08861848; step 1 waits for 0x0894CAF4 (not while +77) and lands on
 * the floor (+132) with the next step, 0x0887C614 and 0x0886163C (0x11); step 2 sets the partner's +543
 * to 5 and 0x0894CBCC once +75 goes negative; otherwise 0x08861848. */
SFA_FUNC(0894C434, leap_land_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[7] = *W(c->r[16] + 92);
    c->r[5] = *B(c->r[16] + 7);
    c->r[6] = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 1;
    if (c->r[5] == 0) {
        c->r[5] = 1;
        c->r[7] = (uint32_t)S8(c->r[16] + 338);
        *B(c->r[16] + 7) = 1;
        if (c->r[7] == 0x13) c->r[6] = 4;
        c->r[5] = ARG(0);
        c->r[6] = (c->r[6] << 2) + 0x08A79394u;
        *W(c->r[16] + 96) = *W(c->r[6]);
        *W(c->r[16] + 104) = *W(c->r[6] + 4);
        c->r[7] = *W(c->r[6] + 8);
        *W(c->r[16] + 100) = c->r[7];
        *B(c->r[16] + 73) = (uint8_t)c->r[5];
        c->r[6] = *W(c->r[6] + 12);
        *W(c->r[16] + 108) = c->r[6];
        ARG(0) = c->r[16]; c->r[31] = 0x0894C4B0u; f_08861848(c);
    } else if (c->r[5] == ARG(0)) {
        int fall = 1;
        if (S8(c->r[16] + 77) == 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x0894C4D4u; f_0894CAF4(c);
            fall = c->r[2] == 0;
        }
        if (fall) {
            ARG(0) = c->r[16]; c->r[31] = 0x0894C4E4u; f_08861848(c);
        } else {
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            c->r[5] = (int32_t)ARG(0) < (int32_t)(uint32_t)S16(c->r[16] + 22);
            if (c->r[5] == 0) {
                *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
                *W(c->r[16] + 20) = ARG(0) << 16;
                *B(c->r[16] + 73) = 0;
                ARG(0) = c->r[16]; c->r[31] = 0x0894C51Cu; f_0887C614(c);
                ARG(0) = c->r[16]; c->r[5] = 0x11;
                c->r[31] = 0x0894C528u; f_0886163C(c);
            }
        }
    } else if (c->r[5] == 2) {
        if (S8(c->r[16] + 75) < 0) {
            *B(c->r[7] + 543) = 5;
            ARG(0) = c->r[16]; c->r[31] = 0x0894C550u; f_0894CBCC(c);
        } else {
            ARG(0) = c->r[16]; c->r[31] = 0x0894C560u; f_08861848(c);
        }
    } else {
        ARG(0) = 2;
    }
    frame_s0_out(c);
}

/* One of the pair of 0x16 objects: on the owner's floor with its look and layer, linked to the other. */
static void twin_16_setup(Cpu *c, uint32_t o, uint32_t other, uint32_t air) {
    *B(o + 3) = (uint8_t)S8(c->r[16] + 338);
    *B(o + 73) = (uint8_t)air;
    *W(o + 88) = c->r[16];
    *W(o + 92) = other;
    *B(o + 12) = (uint8_t)S8(c->r[16] + 12);
    *B(o + 13) = *B(c->r[16] + 13);
    *B(o + 14) = *B(c->r[16] + 14);
    *B(o + 72) = 1;
    *H(o + 24) = *H(c->r[16] + 24);
    *H(o + 38) = (uint16_t)S16(c->r[16] + 38);
    *B(o + 15) = *B(c->r[16] + 15);
    *H(o + 22) = (uint16_t)S16(c->r[16] + 132);
}

/* (owner, look): with +30451 of 0x09510000 at 2 or more a linked pair of 0x16 objects (+73 3 and 4, the
 * first with +78 the look) set up on the owner (s0..s2 and ra kept at +16). */
SFA_FUNC(08978AD8, spawn_twin_16) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = (uint32_t)(int32_t)(int8_t)c->r[5];
    c->r[5] = (uint32_t)S8(0x09510000u + 30451);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    if (!((int32_t)c->r[5] < 2)) {
        ARG(0) = 0x16; c->r[5] = 0;
        c->r[31] = 0x08978B14u; f_08822EAC(c);
        c->r[18] = c->r[2];
        ARG(0) = 0x16; c->r[5] = 0;
        c->r[31] = 0x08978B24u; f_08822EAC(c);
        twin_16_setup(c, c->r[18], c->r[2], 3);
        *B(c->r[18] + 78) = (uint8_t)c->r[17];
        twin_16_setup(c, c->r[2], c->r[18], 4);
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = 1; c->r[6] = 4;
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

void f_088386B0(Cpu *c); void f_08822AEC(Cpu *c); void f_0882F9D0(Cpu *c);

/* (mode, pad): 0x088386B0, then the side (+53) noted in +41 and +57 and its block (0x092E3EA0 /
 * 0x092E4338) reset (+407 1, +336 2, flags clear, 0x08822AEC, +388 0); the mode's +58 and +43 set, the
 * pad's flags clear, pages +2 2 and +4 5 and the halves +6..+22 cleared (s0..s3 and ra kept at +16,
 * 0x30 frame). */
SFA_FUNC(08837CC4, mode_side_reset) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = c->r[5];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[31];
    c->r[17] = ARG(0);
    c->r[31] = 0x08837CE8u; f_088386B0(c);
    ARG(0) = (uint32_t)S8(c->r[17] + 53);
    c->r[5] = ARG(0) & 1;
    c->r[18] = c->r[5] ? 0x092E3EA0u : 0x092E4338u;
    *B(c->r[17] + 41) = (uint8_t)ARG(0);
    *B(c->r[17] + 57) = (uint8_t)ARG(0);
    c->r[19] = 1;
    static const uint16_t clear[] = { 412, 432, 413, 431, 428, 385, 430, 356, 451, 374, 373 };
    for (unsigned k = 0; k < sizeof clear / sizeof clear[0]; k++) *B(c->r[18] + clear[k]) = 0;
    *B(c->r[18] + 407) = 1;
    *H(c->r[18] + 426) = 0;
    *B(c->r[18] + 336) = 2;
    ARG(0) = c->r[18]; c->r[31] = 0x08837D60u; f_08822AEC(c);
    *W(c->r[18] + 388) = 0;
    *B(c->r[17] + 58) = 1;
    *B(c->r[16] + 67) = 0;
    *B(c->r[17] + 43) = 1;
    *B(c->r[17] + 38) = 0;
    *B(c->r[16] + 59) = 0;
    *B(c->r[16] + 45) = 0;
    *B(c->r[16] + 36) = 0;
    *B(c->r[17] + 72) = 0;
    *B(c->r[16] + 81) = 0;
    *B(c->r[17] + 69) = 0;
    *B(c->r[17] + 43) = 1;
    *H(c->r[17] + 2) = 2;
    *H(c->r[17] + 4) = 5;
    for (int k = 6; k <= 22; k += 2) *H(c->r[17] + k) = 0;
    ARG(0) = 2; c->r[5] = 5;
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (state, slot): the slot's 24-byte row marked (+63 2, +85 1) and its three picks (+64, +65, +66) rolled
 * by 0x0882F9D0 into +67.. against +62 and the state's +84: the second re-rolled until it differs from the
 * first and the third until it differs from both, up to 16 tries each (s0..s5 and ra kept at +16, 0x30
 * frame). */
SFA_FUNC(088E553C, roll_three_picks) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 28) = c->r[19];
    c->r[19] = ARG(0) + c->r[5] * 24;
    *B(c->r[19] + 63) = 2;
    *B(c->r[19] + 85) = 1;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    c->r[17] = ARG(0) + 0x54;
    c->r[18] = c->r[19] + 0x3E;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 32) = c->r[20];
    *W(c->r[29] + 36) = c->r[21];
    *W(c->r[29] + 40) = c->r[31];
    ARG(0) = c->r[19] + 0x40; c->r[5] = c->r[19] + 0x43; c->r[6] = c->r[18]; c->r[7] = c->r[17];
    c->r[8] = ARG(0);
    c->r[31] = 0x088E55ACu; f_0882F9D0(c);
    c->r[16] = 0x10;
    c->r[21] = c->r[19] + 0x41;
    c->r[20] = c->r[19] + 0x44;
    for (;;) {
        ARG(0) = c->r[21]; c->r[5] = c->r[20]; c->r[6] = c->r[18]; c->r[7] = c->r[17];
        c->r[31] = 0x088E55CCu; f_0882F9D0(c);
        c->r[16] = (c->r[16] - 1) & 0xFF;
        if (c->r[16] == 0) { c->r[16] = 0x10; break; }
        if (*B(c->r[19] + 65) != *B(c->r[19] + 64)) { c->r[16] = 0x10; break; }
    }
    c->r[21] = c->r[19] + 0x42;
    c->r[20] = c->r[19] + 0x45;
    for (;;) {
        ARG(0) = c->r[21]; c->r[5] = c->r[20]; c->r[6] = c->r[18]; c->r[7] = c->r[17];
        c->r[31] = 0x088E560Cu; f_0882F9D0(c);
        c->r[16] = (c->r[16] - 1) & 0xFF;
        if (c->r[16] == 0) break;
        if (*B(c->r[19] + 65) == *B(c->r[19] + 64)) continue;
        if (*B(c->r[19] + 66) == *B(c->r[19] + 64)) continue;
        break;
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[20] = *W(c->r[29] + 32);
    c->r[21] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* (fighter, +92 the opponent): phase 3 with 60 at +82 and the CPU's next move: the +692 pick of
 * 0x08A6BC00, or against characters 0xB and 0x19 3 (a roll of 0x08A6BC08 with +61 of 0x092E1228), or
 * by the distance +112 (from 144 a 1 in 64 chance of 2) a roll & 31 of 0x08A6BBC0 (under 128) or
 * 0x08A6BBE0; then 0x0886163C with the move + 0x23 and step 60 for move 3. */
SFA_FUNC(0892E8D0, cpu_pick_move) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 6) = 3;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = (uint32_t)S8(ARG(0) + 692) - 1;
    *H(ARG(0) + 82) = 0x3C;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[17] >= 0) {
        c->r[17] = (uint32_t)S8(c->r[17] + 0x08A6BC00u);
    } else {
        ARG(0) = (uint32_t)S8(*W(c->r[16] + 92) + 338);
        c->r[5] = 0x19;
        if (ARG(0) == 0xB || ARG(0) == c->r[5]) {
            c->r[17] = 3;
            if (S8(0x092E1228u + 61) != 0) {
                c->r[31] = 0x0892E94Cu; f_08821368(c);
                c->r[5] = 0x08A6BC08u;
                c->r[17] = (uint32_t)S8((c->r[2] & 0x1F) + c->r[5]);
            }
        } else {
            int two = 0;
            if (!((int32_t)S16(c->r[16] + 112) < 144)) {
                c->r[31] = 0x0892E978u; f_08821368(c);
                c->r[17] = 2;
                two = (c->r[2] & 0x3F) == 0;
            }
            if (!two) {
                c->r[31] = 0x0892E98Cu; f_08821368(c);
                c->r[17] = c->r[2] & 0x1F;
                c->r[17] = (uint32_t)S8(c->r[17] + ((int32_t)S16(c->r[16] + 112) < 128 ? 0x08A6BBC0u : 0x08A6BBE0u));
            }
        }
    }
    c->r[5] = (c->r[17] + 0x23) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x0892E9DCu; f_0886163C(c);
    ARG(0) = 0x3C;
    if (c->r[17] == 3) *B(c->r[16] + 7) = 0x3C;
    tail_s0_s1(c);
}

/* A 0x3D shard for the fighter: its +73 and speeds (+96, +100). */
static void shard_3d_setup(Cpu *c, uint32_t o, uint32_t air, uint32_t vx, uint32_t vy) {
    *B(o + 73) = (uint8_t)air;
    *W(o + 96) = vx;
    *W(o + 100) = vy;
    *W(o + 88) = c->r[16];
}

/* (fighter, kind): a +76 of 1 (cleared, +656 0x28) throws three 0x3D shards (kinds 0, kind and kind + 1:
 * +73 0xF / 0x19 / 0x19, speeds (-0x78, 0x5E) / (-0x80, 0xE0) twice), a +76 of 2 (cleared) one of kind 5
 * (+73 0x10, (-0x10, 0x60)) (s0..s3 and ra kept at +16, 0x30 frame). */
SFA_FUNC(08947458, throw_shards_3d) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = (uint32_t)(int32_t)(int8_t)c->r[5];
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    c->r[6] = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == c->r[6]) {
        *B(c->r[16] + 76) = 0;
        *B(c->r[16] + 656) = 0x28;
        ARG(0) = 0x3D; c->r[5] = 0;
        c->r[31] = 0x089474A0u; f_08822EAC(c);
        c->r[5] = 0xF;
        if (c->r[2] != 0) {
            shard_3d_setup(c, c->r[2], 0xF, 0xFFFFFF88u, 0x5E);
            c->r[5] = c->r[17] & 0xFF;
            ARG(0) = 0x3D;
            c->r[31] = 0x089474D0u; f_08822EAC(c);
            c->r[19] = 0x19;
            if (c->r[2] != 0) {
                c->r[5] = c->r[17];
                c->r[18] = 0xFFFFFF80u;
                c->r[17] = 0xE0;
                shard_3d_setup(c, c->r[2], c->r[19], c->r[18], c->r[17]);
                c->r[5] = (c->r[5] + 1) & 0xFF;
                ARG(0) = 0x3D;
                c->r[31] = 0x08947508u; f_08822EAC(c);
                if (c->r[2] != 0) shard_3d_setup(c, c->r[2], c->r[19], c->r[18], c->r[17]);
            }
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    c->r[5] = 2;
    if (ARG(0) == c->r[5]) {
        *B(c->r[16] + 76) = 0;
        ARG(0) = 0x3D; c->r[5] = 5;
        c->r[31] = 0x08947544u; f_08822EAC(c);
        c->r[5] = 0x10;
        if (c->r[2] != 0) shard_3d_setup(c, c->r[2], 0x10, 0xFFFFFFF0u, 0x60);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (fighter): the jump start (state 1/0/3/1, +235 clear, 0x0887C408 (+337, 0x20F), +100 0x60000, +108
 * -0x4800, +104 -0x500): across by the pad +290 (bit 2 -0x18000, bit 1 0x18000, turned for the facing)
 * plus a push of 0x40000 towards the layer 0x092E88A0 (held off past 0x120, or by the running speed
 * +96, with +104 0x500 when pushed back); +78 from the bit of the facing against the speed. */
SFA_FUNC(0894F150, jump_start_by_pad) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 4) = 1;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 3;
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    *B(c->r[16] + 7) = 1;
    *B(c->r[16] + 235) = 0;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[6] = 0x20F;
    c->r[31] = 0x0894F18Cu; f_0887C408(c);
    *W(c->r[16] + 100) = 0x60000;
    *W(c->r[16] + 108) = 0xFFFFB800u;
    c->r[8] = *H(c->r[16] + 290);
    c->r[5] = 0xFFFE8000u;
    c->r[6] = 0xFFFFFB00u;
    c->r[9] = c->r[8] & 2;
    ARG(0) = *B(c->r[16] + 11);
    c->r[7] = 0x40000;
    if (c->r[9] == 0) {
        c->r[5] = 0x18000;
        c->r[8] &= 1;
        if (c->r[8] == 0) c->r[5] = 0;
    }
    if (ARG(0) != 0) c->r[5] = 0 - c->r[5];
    c->r[8] = (uint32_t)(int32_t)(int16_t)((uint32_t)S16(c->r[16] + 18) - (uint32_t)S16(0x092E88A0u + 18));
    c->r[9] = 0x120;
    int back;
    if ((int32_t)c->r[8] < 96) back = 0;
    else if ((int32_t)c->r[9] < (int32_t)c->r[8]) back = 1;
    else {
        c->r[8] = *W(c->r[16] + 96);
        if ((int32_t)c->r[8] > 0) back = 0;
        else if ((int32_t)c->r[8] < 0) back = 1;
        else back = ARG(0) == 0;
    }
    if (back) { c->r[6] = 0x500; c->r[7] = 0xFFFC0000u; }
    c->r[5] += c->r[7];
    c->r[7] = (c->r[5] & 0x8000) != 0;
    c->r[8] = c->r[5] << 1;
    c->r[7] = c->r[8] | c->r[7];
    *W(c->r[16] + 96) = c->r[5];
    c->r[7] = ARG(0) ^ c->r[7];
    *W(c->r[16] + 104) = c->r[6];
    ARG(0) = c->r[7] & 1;
    if (ARG(0) == 0) c->r[7] = 0xFFFFFFFFu;
    *B(c->r[16] + 78) = (uint8_t)c->r[7];
    frame_s0_out(c);
}

/* (object, count): until the count's +2 reaches its +119 the next step at +4; then once (+5, with
 * +30451 of 0x09510000 at 6 or more) six 0x4D objects of kind 1 placed by the pairs of 0x08AB6C68 (+88
 * the object, +116 0x78, +12 -1, its +13, +119, +86 and +148) (s0..s5 and ra kept at +16, 0x30 frame). */
SFA_FUNC(089DB2F4, spawn_six_4d) {
    c->r[29] -= 0x30;
    c->r[6] = (uint32_t)(int32_t)(int16_t)(*B(ARG(0) + 119) & 0xFF);
    c->r[5] = (int32_t)(uint32_t)S16(c->r[5] + 2) < (int32_t)c->r[6];
    for (int k = 0; k < 6; k++) *W(c->r[29] + 16 + 4 * k) = c->r[16 + k];
    *W(c->r[29] + 40) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    } else {
        c->r[21] = *B(c->r[16] + 5);
        if (c->r[21] == 0 && !((int32_t)S8(0x09510000u + 30451) < 6)) {
            c->r[19] = 0x08AB6C68u;
            *B(c->r[16] + 5) = (uint8_t)(c->r[21] + 1);
            c->r[21] = 5;
            c->r[20] = 0;
            c->r[18] = 0x78;
            c->r[17] = 0xFFFFFFFFu;
            do {
                ARG(0) = 0x4D; c->r[5] = 1;
                c->r[31] = 0x089DB388u; f_08822EAC(c);
                ARG(0) = c->r[2];
                c->r[5] = c->r[20] + c->r[20];
                if (ARG(0) == 0) break;
                c->r[5] += c->r[19];
                *H(ARG(0) + 18) = (uint16_t)S16(c->r[5]);
                c->r[5] = (uint32_t)S16(c->r[5] + 2);
                *W(ARG(0) + 88) = c->r[16];
                *H(ARG(0) + 22) = (uint16_t)c->r[5];
                *B(ARG(0) + 116) = (uint8_t)c->r[18];
                *B(ARG(0) + 12) = (uint8_t)c->r[17];
                *B(ARG(0) + 13) = *B(c->r[16] + 13);
                *B(ARG(0) + 119) = *B(c->r[16] + 119);
                *H(ARG(0) + 86) = *H(c->r[16] + 86);
                c->r[5] = *W(c->r[16] + 148);
                *W(ARG(0) + 148) = c->r[5];
                c->r[20] = (uint32_t)(int32_t)(int16_t)(c->r[20] + 2);
                c->r[21] = (uint32_t)(int32_t)(int16_t)(c->r[21] - 1);
            } while ((int32_t)c->r[21] >= 0);
        }
    }
    for (int k = 0; k < 6; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

void f_0889229C(Cpu *c); void f_08892438(Cpu *c); void f_08892020(Cpu *c);

/* Window colours: the three channel rows (+36.., +42.., +48..) for its four corners. */
static void window_colours(Cpu *c, uint32_t w, const uint8_t *mid) {
    for (int k = 0; k < 4; k++) {
        *B(w + 36 + k) = 0;
        *B(w + 42 + k) = mid[k];
        *B(w + 48 + k) = 0;
    }
}

/* (window): shown (+93) while its row +98 is within the page of 6 of 0x0951CE28 (+26 * 3 + +27 against
 * the +28 count); in mode 2 (+2) the rows other than the pick (mod 6) get the dim colours
 * (0x80 0x40 0x20 0x30), the pick (and every row in other modes) the bright ones (0xFF 0x80 0x40 0x60). */
SFA_FUNC(08842CE4, menu_row_colours) {
    static const uint8_t bright[4] = { 0xFF, 0x80, 0x40, 0x60 }, dim[4] = { 0x80, 0x40, 0x20, 0x30 };
    c->r[9] = 0x0951CE28u;
    c->r[10] = (uint32_t)S8(c->r[9] + 28);
    c->r[7] = 6;
    DIV(c, c->r[10], c->r[7]);
    c->r[5] = (uint32_t)S8(c->r[9] + 26);
    c->r[8] = c->r[5] * 3 + (uint32_t)S8(c->r[9] + 27);
    c->r[6] = 0x80;
    c->r[11] = c->lo * 6;
    c->r[2] = c->lo * 2;
    c->r[5] = 0x40;
    if ((int32_t)c->r[8] < (int32_t)c->r[11]) {
        *B(ARG(0) + 93) = 1;
    } else {
        DIV(c, c->r[10], c->r[7]);
        c->r[10] = (int32_t)*H(ARG(0) + 98) < (int32_t)c->hi;
        *B(ARG(0) + 93) = c->r[10] != 0 ? 1 : 0;
    }
    c->r[10] = 2;
    c->r[9] = *H(c->r[9] + 2);
    int picked = 0;
    if (c->r[9] == 2) {
        DIV(c, c->r[8], c->r[7]);
        c->r[7] = *H(ARG(0) + 98);
        c->r[8] = c->hi;
        picked = c->r[8] != c->r[7];
    }
    if (picked) {
        window_colours(c, ARG(0), dim);
        c->r[5] = 0x30;
    } else {
        c->r[7] = 0xFF;
        window_colours(c, ARG(0), bright);
        c->r[5] = 0x60;
    }
}

/* (window): the title window (shown, layer 7, +56 8, +136 0x80, frame 0x78 at 0xA8) with its corner
 * colours (0xC0 0xC0 0x40 0x40 over 1s), also kept at 0x08B0263C.. 0x08B02647; with +131 (cleared) it
 * opens (+129, size 0x9A by 0x58), else +129 clear and no size. */
SFA_FUNC(08843464, title_window_setup) {
    static const uint8_t top[4] = { 0xC0, 0xC0, 0x40, 0x40 };
    *B(ARG(0) + 93) = 1;
    *B(ARG(0) + 55) = 7;
    *B(ARG(0) + 56) = 8;
    *B(ARG(0) + 136) = 0x80;
    *H(ARG(0) + 6) = 0x78;
    *H(ARG(0) + 10) = 0xA8;
    for (int k = 0; k < 4; k++) {
        *B(ARG(0) + 36 + k) = top[k];
        *B(0x08B0263Cu + k) = top[k];
        *B(ARG(0) + 42 + k) = 1;
        *B(0x08B02640u + k) = 1;
        *B(ARG(0) + 48 + k) = 1;
        *B(0x08B02644u + k) = 1;
    }
    c->r[6] = 0x08B0263Cu; c->r[7] = 0x08B02640u; c->r[8] = 0x08B02644u; c->r[9] = 0x40;
    c->r[5] = 1;
    c->r[6] = *B(ARG(0) + 131);
    int open = c->r[6] != 0;
    *B(ARG(0) + 129) = open ? 1 : 0;
    static const uint16_t sz[8] = { 12, 24, 14, 26, 16, 28, 18, 30 };
    for (int k = 0; k < 8; k++) *H(ARG(0) + sz[k]) = 0;
    if (open) {
        *H(ARG(0) + 14) = 0x9A;
        *H(ARG(0) + 26) = 0x58;
        *B(ARG(0) + 131) = 0;
        c->r[5] = 0x9A; c->r[6] = 0x58;
    }
}

/* (tail, a0 the step, s0 the menu, s1 the state, s2 the line): line 1 moves the +45 setting by the step
 * (wrapped to -7..7 after +8) with sound 0x38; then 0x08848654 (0x08A13690, 7) and the four values
 * 0x08A137CC (+20 bit 1), 0x08A137D4 (+45), 0x08A137F4 (+46) and 0x08A13804 (the menu's +27) drawn at
 * (0xB0, 0x40 / 0x60 / 0x70 / 0x80); then s0..s2 and ra back from +32 and the 0x30 frame gone. */
SFA_FUNC(08849624, options_values_tail) {
    if (c->r[18] == 1) {
        *B(c->r[17] + 45) = (uint8_t)((uint32_t)S8(c->r[17] + 45) + ARG(0));
        *B(c->r[17] + 45) = (uint8_t)((uint32_t)S8(c->r[17] + 45) + 8);
        ARG(0) = (uint32_t)S8(c->r[17] + 45);
        ARG(0) = (int32_t)ARG(0) >= 0 ? ARG(0) & 7 : 0 - ((0 - ARG(0)) & 7);
        *B(c->r[17] + 45) = (uint8_t)ARG(0);
        ARG(0) = 6; c->r[5] = 0x38; c->r[6] = 0xC0;
        c->r[31] = 0x08849678u; f_0887C4CC(c);
    }
    ARG(0) = 0x08A13690u; c->r[5] = 7;
    c->r[31] = 0x08849688u; f_08848654(c);
    static const uint32_t ra[4] = { 0x088496B8u, 0x088496E4u, 0x08849710u, 0x0884973Cu };
    static const uint32_t tab[4] = { 0x08A137CCu, 0x08A137D4u, 0x08A137F4u, 0x08A13804u };
    static const uint8_t row[4] = { 0x40, 0x60, 0x70, 0x80 };
    for (int k = 0; k < 4; k++) {
        uint32_t v = k == 0 ? (*B(c->r[16] + 20) & 1)
                   : k == 1 ? (uint32_t)S8(c->r[17] + 45)
                   : k == 2 ? (uint32_t)S8(c->r[17] + 46)
                   : (uint32_t)S8(c->r[16] + 27);
        ARG(0) = *W((v << 2) + tab[k]);
        c->r[5] = 3; c->r[6] = 0xB0; c->r[7] = row[k]; c->r[8] = 3;
        c->r[31] = ra[k]; f_0880A6CC(c);
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

/* (entry): 0x0889229C, +462 = +460 + 1; at +463 4 the name is entered (+341 on, +347 60, +459 45,
 * 0x08892438 on +0x1C8) and, under 10 entries, its three letters (+456..) written through 0x08A26DC0
 * into its 16-byte row of 0x08A07628 (0x08A076C8 outside mode 4 of +79 of 0x092E1228, 4 further on for
 * odd +337 outside mode 5); otherwise 0x08892020 (1) (s0..s3 and ra kept at +16, 0x30 frame). */
SFA_FUNC(0889280C, name_entry_store) {
    c->r[29] -= 0x30;
    for (int k = 0; k < 4; k++) *W(c->r[29] + 16 + 4 * k) = c->r[16 + k];
    *W(c->r[29] + 32) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0889282Cu; f_0889229C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 460);
    c->r[6] = (uint32_t)S8(c->r[16] + 463);
    *B(c->r[16] + 462) = (uint8_t)(ARG(0) + 1);
    c->r[5] = 4;
    if (c->r[6] != c->r[5]) {
        ARG(0) = c->r[16]; c->r[5] = 1;
        c->r[31] = 0x0889291Cu; f_08892020(c);
    } else {
        *B(c->r[16] + 341) = (uint8_t)((uint32_t)S8(c->r[16] + 341) + 1);
        *B(c->r[16] + 347) = 0x3C;
        c->r[17] = 0x092E1228u;
        *B(c->r[16] + 459) = 0x2D;
        c->r[6] = (uint32_t)S8(c->r[17] + 79);
        ARG(0) <<= 4;
        c->r[19] = 0x08A07628u + (c->r[6] != c->r[5] ? 0xA0 : 0) + ARG(0);
        c->r[18] = c->r[19];
        ARG(0) = c->r[16] + 0x1C8;
        c->r[31] = 0x0889289Cu; f_08892438(c);
        if ((int32_t)S8(c->r[16] + 460) < 10) {
            if (S8(c->r[17] + 79) != 5 && (S8(c->r[16] + 337) & 1)) c->r[19] = c->r[18] + 4;
            c->r[5] = 0x08A26DC0u;
            for (ARG(0) = 0; (int32_t)ARG(0) < 3; ) {
                c->r[6] = (uint32_t)S8(ARG(0) + c->r[16] + 456);
                ARG(0) += 1;
                c->r[6] = *B(c->r[6] + c->r[5]);
                c->r[7] = (int32_t)ARG(0) < 3;
                *B(c->r[19]) = (uint8_t)c->r[6];
                c->r[19] += 1;
            }
        }
    }
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (window): +93 shown; off its row (+98 against +8 of 0x08E75910) dark (+88 0, +136 0x80, colours 0);
 * on it lit (+88 4, +136 0xFF) and, while the game runs (+6), its colour +112 bounced between 8 and 248 by
 * the step +116, else 0xF8. */
SFA_FUNC(088EA9B8, row_highlight_pulse) {
    c->r[5] = 0x08E75910u;
    c->r[6] = *H(ARG(0) + 98);
    c->r[7] = *H(c->r[5] + 8);
    int on = c->r[6] == c->r[7];
    c->r[6] = 4;
    uint32_t v;
    if (!on) {
        *B(ARG(0) + 88) = 0;
        *B(ARG(0) + 136) = 0x80;
        v = 0;
    } else {
        c->r[7] = 0xFF;
        *B(ARG(0) + 88) = 4;
        *B(ARG(0) + 136) = 0xFF;
        c->r[5] = *H(c->r[5] + 6);
        if (c->r[5] == 0) {
            v = 0xF8;
        } else {
            c->r[6] = *W(ARG(0) + 112);
            v = c->r[6];
        }
    }
    for (int k = 0; k < 4; k++) {
        *B(ARG(0) + 36 + k) = (uint8_t)v;
        *B(ARG(0) + 42 + k) = (uint8_t)v;
        *B(ARG(0) + 48 + k) = (uint8_t)v;
    }
    if (on && c->r[5] != 0) {
        c->r[5] = *W(ARG(0) + 116);
        c->r[7] = (int32_t)c->r[6] < 8;
        if (c->r[7] != 0 || !((int32_t)c->r[6] < 248)) {
            c->r[7] = (int32_t)c->r[6] < 248;
            c->r[5] = 0 - c->r[5];
            *W(ARG(0) + 116) = c->r[5];
        }
        *W(ARG(0) + 112) = c->r[6] + c->r[5];
    }
    c->r[5] = 1;
    *B(ARG(0) + 93) = 1;
}

/* (fighter): step 1, +235 set, faces +697, 0x08863114, 0x0886CA2C (+194) and 0x08861674 with +194 * 2 +
 * 6: with pad +290 bit 2 it is 0x1F with a 16 step the facing way for +194 2 (step 3) or 0x1E (step 2);
 * otherwise one on (with +373 or +386 not above 0) when the +194 half of 0x08A45404 is under +508, or
 * (else) when +290 bit 1 is clear, the 16 step also for 0xB; +194 0 is just 6. */
SFA_FUNC(088F26E8, attack_step_by_pad) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 7) = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x088F2714u; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x088F2720u; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = (c->r[5] << 1) + 6;
    if (c->r[5] != 0) {
        c->r[6] = *H(c->r[16] + 290);
        if (c->r[6] & 2) {
            if (c->r[5] == 2) {
                *B(c->r[16] + 7) = 3;
                c->r[5] = (uint32_t)S16(c->r[16] + 18);
                ARG(0) = *B(c->r[16] + 11) != 0 ? 0x10 : 0xFFFFFFF0u;
                *H(c->r[16] + 18) = (uint16_t)(c->r[5] + ARG(0));
                ARG(0) = 0x1F;
            } else {
                *B(c->r[16] + 7) = 2;
                ARG(0) = 0x1E;
            }
        } else {
            c->r[7] = (uint32_t)S8(c->r[16] + 373);
            int by_508 = c->r[7] != 0;
            if (!by_508) {
                c->r[7] = (uint32_t)S8(c->r[16] + 386);
                by_508 = !((int32_t)c->r[7] > 0);
            }
            if (by_508) {
                c->r[6] = 0x08A40000u;
                c->r[5] = (uint32_t)S16(c->r[5] + c->r[5] + 0x08A45404u);
                c->r[6] = (uint32_t)S16(c->r[16] + 508);
                if ((int32_t)c->r[5] < (int32_t)c->r[6]) ARG(0) += 1;
            } else {
                c->r[5] = c->r[6] & 1;
                if (c->r[5] == 0) ARG(0) += 1;
            }
            c->r[5] = 0xB;
            if (ARG(0) == c->r[5]) {
                c->r[5] = (uint32_t)S16(c->r[16] + 18);
                c->r[6] = *B(c->r[16] + 11) != 0 ? 0x10 : 0xFFFFFFF0u;
                *H(c->r[16] + 18) = (uint16_t)(c->r[5] + c->r[6]);
            }
        }
    }
    c->r[5] = ARG(0) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x088F2804u; f_08861674(c);
    frame_s0_out(c);
}
