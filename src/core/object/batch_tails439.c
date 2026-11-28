/* Small routines no scenario reaches, and the ends of a few routines (entered by a jump from the
 * routine before them, inside its frame), written by reading the translations. Checked with the
 * snapshot test (snaptest.c) from a fight's state.
 */
#include "step.h"
#include "../guest_mem.h"

void f_089E0A74(Cpu *c); void f_0884FACC(Cpu *c); void f_08864740(Cpu *c); void f_0887A10C(Cpu *c);

/* (buttons): whether button 0x4000 is held, kept in the byte at 0x08AD8FE4. */
SFA_FUNC(08805180, buttons_note_4000) {
    uint32_t held = (ARG(0) & 0x4000u) != 0;
    c->r[5] = 0x08AE0000u;
    ARG(0) = held;
    *B(0x08AD8FE4u) = (uint8_t)held;
}

/* (n): n rounded up to a multiple of 2048 (2048 * ((n + 2047) / 2048), the division signed). */
SFA_FUNC(088098AC, round_up_2048) {
    int32_t n = (int32_t)(ARG(0) + 0x7FFu);
    c->r[5] = (uint32_t)(n >> 11) >> 21;           /* the sign's correction */
    int32_t q = (int32_t)((uint32_t)n + c->r[5]) >> 11;
    ARG(0) = (uint32_t)q;
    c->r[2] = (uint32_t)q << 11;
}

/* The library routine 0x089E0A74 on the record at 0x08A054C8, with 1. */
SFA_FUNC(0881584C, record_54c8_on) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = 0x08A054C8u; ARG(1) = 1;
    c->r[31] = 0x08815864u; f_089E0A74(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (i, a signed byte): the signed byte i of the table at 0x09523C70. */
SFA_FUNC(088179FC, table_3c70_byte) {
    c->r[5] = 0x09523C70u;
    ARG(0) = 0x09523C70u + (uint32_t)(int32_t)(int8_t)ARG(0);
    c->r[2] = (uint32_t)S8(ARG(0));
}

/* The end of a routine with a 0x30 frame (s0 the object, s1 a value): the object's +2 becomes s1
   and its +4 0x13; s0, s1 and the return address are given back. */
SFA_FUNC(088189C4, tail_set_2_and_13_frame30) {
    ARG(0) = 0x13;
    *B(c->r[16] + 2) = (uint8_t)c->r[17];
    *B(c->r[16] + 4) = 0x13;
    c->r[16] = *W(c->r[29] + 32); c->r[17] = *W(c->r[29] + 36); c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* The same in a 0x20 frame. */
SFA_FUNC(08818B20, tail_set_2_and_13_frame20) {
    ARG(0) = 0x13;
    *B(c->r[16] + 2) = (uint8_t)c->r[17];
    *B(c->r[16] + 4) = 0x13;
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): the round state at 0x092E1228 gets -1 at +36 and 11 at +43; the object's +1 is cleared. */
SFA_FUNC(0882E208, round_state_reset_36_43) {
    c->r[6] = 0x092E1228u; c->r[5] = 0xFFFFFFFFu; c->r[7] = 11;
    *B(0x092E1228u + 36) = 0xFF;
    *B(0x092E1228u + 43) = 11;
    *B(ARG(0) + 1) = 0;
}

/* The end of a routine with the object in s0 and a count in a0: the count, one down, goes to the
   object's +82 (or, below, to +34 of the record in a1); then 0x0884FACC on the object with 14, and
   s0 and the return address are given back from the 0x20 frame. */
static void tail_count_down_then_e(Cpu *c, gaddr at, uint32_t back) {
    ARG(0) -= 1;
    *H(at) = (uint16_t)ARG(0);
    ARG(0) = c->r[16]; ARG(1) = 14;
    c->r[31] = back; f_0884FACC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
SFA_FUNC(0884F958, tail_count_down_82) { tail_count_down_then_e(c, c->r[16] + 82, 0x0884F96Cu); }
SFA_FUNC(0884F9EC, tail_count_down_34) { tail_count_down_then_e(c, ARG(1) + 34, 0x0884FA00u); }

/* The end of a routine (its return address at +16 of a 0x20 frame): the fighter's +698, +541 and
   +239 cleared, its +11 set from +697 (left in a1), then 0x08864740 on it. */
SFA_FUNC(08861138, tail_fighter_clear_then_08864740) {
    gaddr f = ARG(0);
    *B(f + 698) = 0;
    c->r[5] = (uint32_t)S8(f + 697);
    *B(f + 541) = 0;
    *B(f + 239) = 0;
    *B(f + 11) = (uint8_t)c->r[5];
    c->r[31] = 0x08861150u; f_08864740(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): +117 becomes 0x20 and +698 1, +73 is cleared, +22 takes +132. */
SFA_FUNC(08871A10, fighter_set_117_698) {
    gaddr f = ARG(0);
    c->r[6] = (uint32_t)S16(f + 132);
    *B(f + 117) = 0x20;
    *B(f + 73) = 0;
    c->r[5] = 1;
    *H(f + 22) = (uint16_t)c->r[6];
    *B(f + 698) = 1;
}

/* The end of a routine with s0..s2 kept in a 0x20 frame: 0x0887A10C on (s1, s0), then s0..s2 and
   the return address are given back. */
SFA_FUNC(088784FC, tail_0887A10C_s1_s0) {
    ARG(0) = c->r[17]; ARG(1) = c->r[16];
    c->r[31] = 0x08878508u; f_0887A10C(c);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

void f_0887E6EC(Cpu *c); void f_0887C408(Cpu *c); void f_088E4044(Cpu *c); void f_088616EC(Cpu *c);

/* The end of a routine with s0..s2 kept in a 0x20 frame: the object's +510 cleared, 1 returned. */
SFA_FUNC(0887B858, tail_clear_510_yes) {
    *B(c->r[16] + 510) = 0;
    c->r[2] = 1;
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* 0x0887E6EC on (a0, 0, 1, which), in a 0x20 frame: seven fixed choices of `which`. */
static void e6ec_with(Cpu *c, uint32_t which, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) = 0; ARG(2) = 1;
    *W(c->r[29] + 16) = c->r[31];
    ARG(3) = which;
    c->r[31] = back; f_0887E6EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(0887E29C, e6ec_0b) { e6ec_with(c, 0x0B, 0x0887E2B4u); }
SFA_FUNC(0887E2C0, e6ec_0c) { e6ec_with(c, 0x0C, 0x0887E2D8u); }
SFA_FUNC(0887E2E4, e6ec_0d) { e6ec_with(c, 0x0D, 0x0887E2FCu); }
SFA_FUNC(0887E308, e6ec_0e) { e6ec_with(c, 0x0E, 0x0887E320u); }
SFA_FUNC(0887E32C, e6ec_20) { e6ec_with(c, 0x20, 0x0887E344u); }
SFA_FUNC(0887E350, e6ec_21) { e6ec_with(c, 0x21, 0x0887E368u); }
SFA_FUNC(0887E374, e6ec_22) { e6ec_with(c, 0x22, 0x0887E38Cu); }

/* (obj): its velocity added in: +20 += +100, then +100 += +108 (the new +100 left in v0). */
SFA_FUNC(088839C8, obj_move_and_accelerate) {
    gaddr o = ARG(0);
    c->r[2] = *W(o + 100);
    c->r[6] = *W(o + 108);
    c->r[5] = *W(o + 20) + c->r[2];
    *W(o + 20) = c->r[5];
    c->r[2] += c->r[6];
    *W(o + 100) = c->r[2];
}

/* (obj): its step one up, +22 = 0x90 and +18 = 0x78. */
SFA_FUNC(08884078, obj_next_step_90_78) {
    gaddr o = ARG(0);
    c->r[6] = 0x90;
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1u);
    c->r[5] = 0x78;
    *H(o + 22) = 0x90;
    *H(o + 18) = 0x78;
}

/* (obj): its +5 one up, +12 = -1 and +13 = 1. */
SFA_FUNC(08886780, obj_next_5_with_flags) {
    gaddr o = ARG(0);
    c->r[6] = 0xFFFFFFFFu;
    *B(o + 5) = (uint8_t)(*B(o + 5) + 1u);
    c->r[5] = 1;
    *B(o + 12) = 0xFF;
    *B(o + 13) = 1;
}

/* (fighter, n): 0x0887C408 on (fighter, its side byte +337, n | 0x200), in a 0x20 frame. */
SFA_FUNC(088D2E28, c408_with_side) {
    c->r[29] -= 0x20;
    c->r[6] = (ARG(1) & 0xFF) | 0x200u;
    ARG(1) = (uint32_t)S8(ARG(0) + 337);
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = 0x088D2E40u; f_0887C408(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (rec): set up: +20 points at 0x08A3EB2C, +0, +2, +24 and +47 cleared. */
SFA_FUNC(088D56E4, rec_reset_eb2c) {
    gaddr r = ARG(0);
    c->r[5] = 0x08A3EB2Cu;
    *W(r + 20) = 0x08A3EB2Cu;
    *H(r + 24) = 0; *H(r + 2) = 0; *H(r) = 0;
    *B(r + 47) = 0;
}

/* (n): 0x088E4044 on (n as a byte, 8, 100), in a 0x20 frame. */
SFA_FUNC(088E60A8, e4044_8_100) {
    c->r[29] -= 0x20;
    ARG(0) &= 0xFF; ARG(1) = 8;
    *W(c->r[29] + 16) = c->r[31];
    ARG(2) = 100;
    c->r[31] = 0x088E60C0u; f_088E4044(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 1 when its +386 is not below zero and its +536 is clear, else 0. Two copies. */
SFA_FUNC(08902400, fighter_free_a) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    c->r[2] = 0;
    if ((int32_t)c->r[5] < 0) return;
    ARG(0) = *B(f + 536);
    if (ARG(0) != 0) return;
    c->r[2] = 1;
}
SFA_FUNC(08920F64, fighter_free_b) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = *B(f + 536);
        if (ARG(0) == 0) { c->r[2] = 1; return; }
    }
    c->r[2] = 0;
}

/* (obj): +7 becomes 1, then 0x088616EC on (obj, 0), in a 0x20 frame. */
SFA_FUNC(08904568, set_7_then_616ec) {
    c->r[29] -= 0x20;
    c->r[5] = 1;
    *B(ARG(0) + 7) = 1;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0;
    c->r[31] = 0x08904580u; f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): +193 takes +194, +196..+199 cleared; 1 returned. */
SFA_FUNC(089152F4, obj_take_194) {
    gaddr o = ARG(0);
    c->r[5] = (uint32_t)S8(o + 194);
    *B(o + 196) = 0;
    *B(o + 193) = (uint8_t)c->r[5];
    *B(o + 197) = 0; *B(o + 198) = 0; *B(o + 199) = 0;
    c->r[2] = 1;
}

void f_0886469C(Cpu *c); void f_0894CC44(Cpu *c); void f_0894D408(Cpu *c); void f_0882196C(Cpu *c);

/* (fighter): 1 when its +386 is clear and its +366 is at least 48, else 0. */
SFA_FUNC(0892AEC0, fighter_ready_48_a) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    if (c->r[5] != 0) { c->r[2] = 0; return; }
    ARG(0) = (uint32_t)S16(f + 366);
    c->r[2] = (int32_t)ARG(0) >= 48;
}
SFA_FUNC(08973BB0, fighter_ready_48_b) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    c->r[2] = 0;
    if (c->r[5] != 0) return;
    ARG(0) = (uint32_t)S16(f + 366);
    c->r[2] = (int32_t)ARG(0) >= 48;
}

/* (obj): the count at +0x3A0 + 28 one down; whether it went below zero. */
SFA_FUNC(08939AD0, count_3bc_down) {
    ARG(0) += 0x3A0;
    c->r[5] = (uint32_t)S16(ARG(0) + 28) - 1u;
    c->r[6] = c->r[5] << 16;
    c->r[2] = (uint32_t)((int32_t)c->r[6] >> 16);
    *H(ARG(0) + 28) = (uint16_t)c->r[5];
    c->r[2] = (int32_t)c->r[2] < 0;
}

/* (fighter): 1 when its +386 is not below zero and its +254 is set, else 0. */
SFA_FUNC(0893DD08, fighter_free_254) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = (uint32_t)S8(f + 254);
        if (ARG(0) != 0) { c->r[2] = 1; return; }
    }
    c->r[2] = 0;
}

/* The end of a routine with the object in s0 (0x20 frame): its owner's (+92) +543 becomes 5, then
   0x0886469C on the object. */
SFA_FUNC(08943CC0, tail_owner_543_5) {
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = 5;
    *B(ARG(0) + 543) = 5;
    ARG(0) = c->r[16];
    c->r[31] = 0x08943CD4u; f_0886469C(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* The end of a routine with s0, s1 kept (0x20 frame): 0x0894CC44 on (s0, 0x13), then 0x0894D408
   on s0. */
SFA_FUNC(0894D13C, tail_cc44_13_then_d408) {
    ARG(0) = c->r[16]; ARG(1) = 0x13;
    c->r[31] = 0x0894D148u; f_0894CC44(c);
    ARG(0) = c->r[16];
    c->r[31] = 0x0894D150u; f_0894D408(c);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

SFA_FUNC(0894FEC8, fighter_free_c) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    c->r[2] = 0;
    if ((int32_t)c->r[5] < 0) return;
    ARG(0) = *B(f + 536);
    if (ARG(0) != 0) return;
    c->r[2] = 1;
}

SFA_FUNC(08952048, set_7_then_616ec_b) {
    c->r[29] -= 0x20;
    c->r[5] = 1;
    *B(ARG(0) + 7) = 1;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0;
    c->r[31] = 0x08952060u; f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(089A7F78, set_7_then_616ec_c) {
    c->r[29] -= 0x20;
    c->r[5] = 1;
    *B(ARG(0) + 7) = 1;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0;
    c->r[31] = 0x089A7F90u; f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): +96 becomes the word its +194 picks from the table at 0x08A8314C. */
SFA_FUNC(08954750, obj_96_from_314c) {
    c->r[6] = 0x08A8314Cu;
    c->r[5] = *W(0x08A8314Cu + ((uint32_t)S8(ARG(0) + 194) << 2));
    *W(ARG(0) + 96) = c->r[5];
}

/* (obj): moved by its speed and the speed by its acceleration: +pos += +speed, +speed += +accel
   (the fields at +20/+100/+108, or +16/+96/+104). */
static void move_by(Cpu *c, uint32_t pos, uint32_t speed, uint32_t accel) {
    gaddr o = ARG(0);
    c->r[6] = *W(o + speed); c->r[7] = *W(o + accel);
    c->r[5] = *W(o + pos) + c->r[6];
    *W(o + pos) = c->r[5];
    c->r[5] = c->r[6] + c->r[7];
    *W(o + speed) = c->r[5];
}
SFA_FUNC(08956880, obj_move_y_a) { move_by(c, 20, 100, 108); }
SFA_FUNC(0895A6B0, obj_move_y_b) { move_by(c, 20, 100, 108); }
SFA_FUNC(08982400, obj_move_y_c) { move_by(c, 20, 100, 108); }
SFA_FUNC(089930FC, obj_move_x) { move_by(c, 16, 96, 104); }

/* (fighter): 1 when its +366, as an unsigned half-word, is at least 48. Two copies. */
SFA_FUNC(08958E48, fighter_at_least_48_u_a) {
    ARG(0) = (uint32_t)(uint16_t)S16(ARG(0) + 366);
    ARG(0) = (int32_t)ARG(0) < 48;
    c->r[2] = ARG(0) == 0;
}
SFA_FUNC(089B119C, fighter_at_least_48_u_b) {
    ARG(0) = (uint32_t)(uint16_t)S16(ARG(0) + 366);
    ARG(0) = (int32_t)ARG(0) < 48;
    c->r[2] = ARG(0) == 0;
}

/* (fighter): when its +366 is at least 48, its +836 is cleared and 1 returned, else 0. */
SFA_FUNC(0898A964, fighter_clear_836_at_48) {
    c->r[5] = (int32_t)S16(ARG(0) + 366) < 48;
    if (c->r[5] != 0) { c->r[2] = 0; return; }
    *W(ARG(0) + 836) = 0;
    c->r[2] = 1;
}

/* (obj): 0x0882196C on (obj, the word at 0x08A90F9C), in a 0x20 frame. */
SFA_FUNC(08980D78, call_1196c_with_word) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(0x08A90CF0u + 684);
    c->r[31] = 0x08980D90u; f_0882196C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

void f_088214E8(Cpu *c); void f_0887DD30(Cpu *c); void f_088D3A64(Cpu *c); void f_088D2E04(Cpu *c);
void f_08821AA8(Cpu *c); void f_089DA5DC(Cpu *c);

/* (p): 19 bytes from p cleared (left: a0 = 19, a1 past them, a2 = 0). */
SFA_FUNC(0883D44C, clear_19_bytes) {
    gaddr p = ARG(0);
    for (uint32_t i = 0; i < 19; i++) *B(p + i) = 0;
    ARG(0) = 19; ARG(1) = p + 19; ARG(2) = 0;
}

/* The bytes at 0x0950FF61..63 cleared and the one at 0x0950FF40 set to 1. */
SFA_FUNC(08848630, flags_ff60_reset) {
    *B(0x0950FF61u) = 0; *B(0x0950FF62u) = 0; *B(0x0950FF63u) = 0;
    ARG(0) = 1; ARG(1) = 0x09510000u;
    *B(0x0950FF40u) = 1;
}

/* The end of a routine with the object in s0 (0x20 frame): +74 takes a0 - 1, then 0x088214E8 on
   (the object, 0x20). */
SFA_FUNC(0884E4C0, tail_74_down_then_214e8) {
    *B(c->r[16] + 74) = (uint8_t)(ARG(0) - 1u);
    ARG(0) = c->r[16]; ARG(1) = 0x20;
    c->r[31] = 0x0884E508u; f_088214E8(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* Ends of routines with the object in s0 (0x20 frame; s1 kept too where named). */
SFA_FUNC(089B7238, tail_dd30_67_clear_77) {
    ARG(0) = c->r[16]; ARG(1) = 0x67;
    c->r[31] = 0x089B7244u; f_0887DD30(c);
    *B(c->r[16] + 77) = 0;
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}
static void tail_3a64_1c(Cpu *c, uint32_t back) {
    ARG(0) = c->r[16]; ARG(1) = 0x1C;
    c->r[31] = back; f_088D3A64(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
SFA_FUNC(089B7884, tail_3a64_1c_a) { tail_3a64_1c(c, 0x089B7890u); }
SFA_FUNC(089BE10C, tail_3a64_1c_b) { tail_3a64_1c(c, 0x089BE118u); }
SFA_FUNC(089C3910, tail_3a64_1c_c) { tail_3a64_1c(c, 0x089C391Cu); }
SFA_FUNC(089C2390, tail_2e04_2c_then_616ec) {
    ARG(0) = c->r[16]; ARG(1) = 0x2C;
    c->r[31] = 0x089C239Cu; f_088D2E04(c);
    ARG(0) = c->r[16]; ARG(1) = 0;
    c->r[31] = 0x089C23A8u; f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
SFA_FUNC(089C465C, tail_next_step_clear_1) {
    ARG(0) = *B(c->r[16] + 4) + 1u;
    *B(c->r[16] + 1) = 0;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
SFA_FUNC(089C8F2C, tail_828_down) {
    ARG(0) -= 1;
    *W(c->r[16] + 828) = ARG(0);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (obj): its +7 one up unless its +228 is set. */
SFA_FUNC(089C24E4, obj_7_up_unless_228) {
    c->r[5] = *W(ARG(0) + 228);
    if (c->r[5] != 0) return;
    c->r[5] = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
}

/* (obj): its +5 (or +4, left in a2) one up, then f on it, in a 0x20 frame. */
SFA_FUNC(089D2454, obj_5_up_then_21aa8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *B(ARG(0) + 5) + 1u;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[31] = 0x089D246Cu; f_08821AA8(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(089D9F20, obj_4_up_then_da5dc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] = *B(ARG(0) + 4) + 1u;
    *B(ARG(0) + 4) = (uint8_t)c->r[6];
    c->r[31] = 0x089D9F38u; f_089DA5DC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its +5 one up and +92 (+88 + 4) set to minus its +96 (a0 left at obj + 0x58). */
SFA_FUNC(089D60B4, obj_5_up_negate_96) {
    gaddr o = ARG(0);
    c->r[6] = *W(o + 96);
    *B(o + 5) = (uint8_t)(*B(o + 5) + 1u);
    c->r[5] = 0u - c->r[6];
    ARG(0) = o + 0x58;
    *W(o + 92) = c->r[5];
}

/* (obj): its +5 one up, +123 and +135 cleared, +132 takes +22. */
SFA_FUNC(089D8A78, obj_5_up_keep_22) {
    gaddr o = ARG(0);
    c->r[6] = (uint32_t)S16(o + 22);
    c->r[5] = *B(o + 5) + 1u;
    *B(o + 5) = (uint8_t)c->r[5];
    *B(o + 123) = 0; *B(o + 135) = 0;
    *H(o + 132) = (uint16_t)c->r[6];
}

/* (obj): the half-word at 0x0951F9F2 becomes 0x200 and the object's step one up. */
SFA_FUNC(089DBE48, obj_next_step_f9f2) {
    c->r[6] = 0x0951F950u;
    *H(0x0951F950u + 162) = 0x200;
    c->r[5] = *B(ARG(0) + 4) + 1u;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
}

void f_0886DC3C(Cpu *c); void f_0886D944(Cpu *c); void f_08877F44(Cpu *c); void f_0887B1A8(Cpu *c);
void f_088231C8(Cpu *c); void f_08823338(Cpu *c); void f_0882324C(Cpu *c); void f_0880A6CC(Cpu *c);

/* The end of a routine with s0, s1 kept (0x20 frame): s1's +34 takes a0 - 1, then 0x0884FACC on
   (s0, 13). */
SFA_FUNC(0884FAA4, tail_count_down_34_d) {
    ARG(0) -= 1;
    *H(c->r[17] + 34) = (uint16_t)ARG(0);
    ARG(0) = c->r[16]; ARG(1) = 13;
    c->r[31] = 0x0884FAB8u; f_0884FACC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter, other): the fighter's +240 one up when the other's +760 has any of bits 4..9. */
SFA_FUNC(0886BAF8, count_240_by_760) {
    c->r[5] = *H(ARG(1) + 760) & 0x3F0u;
    if (c->r[5] == 0) return;
    c->r[5] = (uint32_t)S16(ARG(0) + 240) + 1u;
    *H(ARG(0) + 240) = (uint16_t)c->r[5];
}

/* (fighter): +641 = 1, +656 = 5, then 0x0886DC3C on it (0x20 frame). */
SFA_FUNC(0886D440, fighter_641_656_then_dc3c) {
    c->r[29] -= 0x20;
    c->r[5] = 1; c->r[6] = 5;
    *B(ARG(0) + 641) = 1;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 656) = 5;
    c->r[31] = 0x0886D45Cu; f_0886DC3C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* The end of a routine (0x20 frame): 0x0886D944 on the three records at 0x092E3EA0, 0x092E47D0
   and 0x092E4C68. */
SFA_FUNC(0886D8D0, tail_d944_three) {
    ARG(0) = 0x092E3EA0u; ARG(1) = 0x092E47D0u; ARG(2) = 0x092E4C68u;
    c->r[31] = 0x0886D8ECu; f_0886D944(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): +123 and +482 cleared, +483 = 5, then 0x08877F44 on it (0x20 frame). */
SFA_FUNC(08877E64, fighter_482_483_then_7f44) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 123) = 0;
    c->r[6] = 5;
    *B(ARG(0) + 482) = 0;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 483) = 5;
    c->r[31] = 0x08877E80u; f_08877F44(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* Ends of routines with s0..s3 kept in a 0x30 frame: 0x0887A10C on (s1, s0) or (s0, s3). */
static void tail_a10c_frame30(Cpu *c, uint32_t a0, uint32_t a1, uint32_t back) {
    ARG(0) = a0; ARG(1) = a1;
    c->r[31] = back; f_0887A10C(c);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28); c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}
SFA_FUNC(08878930, tail_a10c_s1_s0_frame30) { tail_a10c_frame30(c, c->r[17], c->r[16], 0x0887893Cu); }
SFA_FUNC(0887BFC4, tail_a10c_s0_s3_frame30) { tail_a10c_frame30(c, c->r[16], c->r[19], 0x0887BFD0u); }

/* (obj): 0x0887B1A8 on it unless its +6 is set (0x20 frame). */
SFA_FUNC(0887B0B4, b1a8_unless_6) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 6);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) { c->r[31] = 0x0887B0D0u; f_0887B1A8(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (a0, fighter): the fighter's +656 and the round state's (0x092E1228) +151 cleared, then
   0x088231C8 (0x20 frame). */
SFA_FUNC(08882B54, clear_656_151_then_231c8) {
    c->r[29] -= 0x20;
    *B(ARG(1) + 656) = 0;
    ARG(1) = 0x092E1228u;
    *W(c->r[29] + 16) = c->r[31];
    *B(0x092E1228u + 151) = 0;
    c->r[31] = 0x08882B70u; f_088231C8(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* The end of a routine (0x20 frame): 0x0882196C on (a0, the word at 0x08A2ED04 + a1), then
   0x08823338 on (7, 15). */
SFA_FUNC(088AF72C, tail_1196c_table_then_23338) {
    c->r[6] = 0x08A2ED04u;
    ARG(1) = *W(ARG(1) + 0x08A2ED04u);
    c->r[31] = 0x088AF740u; f_0882196C(c);
    ARG(0) = 7; ARG(1) = 15;
    c->r[31] = 0x088AF74Cu; f_08823338(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its +96 and +74 swapped (+96 takes the signed byte, +74 the word cut to a byte), and its
   +100 and +28 swapped. Two copies. */
static void swap_96_74_100_28(Cpu *c) {
    gaddr o = ARG(0);
    c->r[5] = *W(o + 96);
    c->r[6] = (uint32_t)S8(o + 74);
    c->r[7] = *W(o + 100);
    *W(o + 96) = c->r[6];
    c->r[6] = *W(o + 28);
    *B(o + 74) = (uint8_t)c->r[5];
    *W(o + 100) = c->r[6];
    *W(o + 28) = c->r[7];
}
SFA_FUNC(088B07E8, obj_swap_a) { swap_96_74_100_28(c); }
SFA_FUNC(088B4A90, obj_swap_b) { swap_96_74_100_28(c); }

/* (a0, rec): the rec's +48 cleared when it is a0, then 0x0882324C (0x20 frame). */
SFA_FUNC(088BEF48, forget_48_then_2324c) {
    c->r[29] -= 0x20;
    c->r[6] = *W(ARG(1) + 48);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == ARG(0)) *W(ARG(1) + 48) = 0;
    c->r[31] = 0x088BEF64u; f_0882324C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* The end of a routine with s0, s1 kept (0x20 frame): s0's +93 cleared when a0 is below 3. */
SFA_FUNC(088CF9E0, tail_clear_93_below_3) {
    ARG(0) = (int32_t)ARG(0) < 3;
    if (ARG(0) != 0) *B(c->r[16] + 93) = 0;
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): its side's bit (1 << +337) set in the round state's (0x092E1228) +11. */
SFA_FUNC(088D3B2C, round_mark_side) {
    ARG(0) = 1u << ((uint32_t)S8(ARG(0) + 337) & 31);
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(0x092E1228u + 11);
    ARG(0) |= c->r[6];
    *B(0x092E1228u + 11) = (uint8_t)ARG(0);
}

/* Ends of routines (0x30 frame): the text 0x0880A6CC of the string at 0x08A015A8 (or 0x08A015B8)
   with (1, 0xC0, a1, 11). */
static void tail_text(Cpu *c, gaddr text, uint32_t back) {
    ARG(3) = ARG(1);
    ARG(0) = text; ARG(1) = 1; ARG(2) = 0xC0; c->r[8] = 11;
    c->r[31] = back; f_0880A6CC(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}
SFA_FUNC(088EC86C, tail_text_15a8) { tail_text(c, 0x08A015A8u, 0x088EC888u); }
SFA_FUNC(088EC96C, tail_text_15b8) { tail_text(c, 0x08A015B8u, 0x088EC988u); }

/* (fighter): 1 when its +366 is at least 48 and its +536 is clear, else 0. */
SFA_FUNC(088EF434, fighter_ready_536) {
    gaddr f = ARG(0);
    c->r[5] = (int32_t)S16(f + 366) < 48;
    c->r[2] = 0;
    if (c->r[5] != 0) return;
    ARG(0) = *B(f + 536);
    if (ARG(0) != 0) return;
    c->r[2] = 1;
}

/* (a0, rec): the rec's +40 cleared when it holds a0, then 0x0882324C (0x20 frame). Seven copies. */
static void forget_40_then_2324c(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[6] = *W(ARG(1) + 40);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == ARG(0)) *W(ARG(1) + 40) = 0;
    c->r[31] = back; f_0882324C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(088F1A64, forget_40_a) { forget_40_then_2324c(c, 0x088F1A80u); }
SFA_FUNC(088F5C68, forget_40_b) { forget_40_then_2324c(c, 0x088F5C84u); }
SFA_FUNC(088FC5F4, forget_40_c) { forget_40_then_2324c(c, 0x088FC610u); }
SFA_FUNC(089005A0, forget_40_d) { forget_40_then_2324c(c, 0x089005BCu); }
SFA_FUNC(08908D98, forget_40_e) { forget_40_then_2324c(c, 0x08908DB4u); }
SFA_FUNC(089131BC, forget_40_f) { forget_40_then_2324c(c, 0x089131D8u); }
SFA_FUNC(08928BCC, forget_40_g) { forget_40_then_2324c(c, 0x08928BE8u); }

/* (fighter): 1 when its +386 passes (`any_set`: is clear; otherwise: is not above zero) and its
   +366 is at least `least`, else 0 (a1 and a0 left as the original leaves them). */
static void fighter_ready(Cpu *c, int any_set, int32_t least) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    if (any_set ? c->r[5] != 0 : (int32_t)c->r[5] > 0) { c->r[2] = 0; return; }
    ARG(0) = (int32_t)S16(f + 366) < least;
    c->r[2] = ARG(0) == 0;
}
SFA_FUNC(088F7F04, fighter_ready_48_c) { fighter_ready(c, 1, 48); }
SFA_FUNC(089024AC, fighter_ready_48_d) { fighter_ready(c, 1, 48); }
SFA_FUNC(089024D8, fighter_ready_48_e) { fighter_ready(c, 1, 48); }
SFA_FUNC(08909FF0, fighter_ready_48_f) { fighter_ready(c, 1, 48); }
SFA_FUNC(088F7F74, fighter_ready_144_up) { fighter_ready(c, 0, 144); }
SFA_FUNC(08902480, fighter_ready_48_up) { fighter_ready(c, 0, 48); }

/* The end of a routine with the object in s0 (0x20 frame): its +7 one up, then 0x088616EC on
   (it, 0x28). */
SFA_FUNC(088FF78C, tail_7_up_then_616ec_28) {
    c->r[5] = *B(c->r[16] + 7) + 1u;
    ARG(0) = c->r[16];
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    ARG(1) = 0x28;
    c->r[31] = 0x088FF7A4u; f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): when its +366 is at least 48, its +193 takes the low byte of +290 and 1 is returned;
   else 0. */
SFA_FUNC(08906898, fighter_take_290_at_48) {
    c->r[5] = (int32_t)S16(ARG(0) + 366) < 48;
    if (c->r[5] != 0) { c->r[2] = 0; return; }
    c->r[5] = *H(ARG(0) + 290);
    c->r[2] = 1;
    *B(ARG(0) + 193) = (uint8_t)c->r[5];
}

/* The end of a routine with s0..s2 kept (0x20 frame): s0's step one up. */
SFA_FUNC(0891F364, tail_next_step_s0_s2) {
    ARG(0) = *B(c->r[16] + 4) + 1u;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (obj): the 20 words from +0x350 cleared (left: a0 = 20, a1 past them, a2 = 0). */
SFA_FUNC(089238A8, clear_20_words_350) {
    gaddr p = ARG(0) + 0x350;
    for (int i = 0; i < 20; i++, p += 4) *W(p) = 0;
    ARG(0) = 20; ARG(1) = p; ARG(2) = 0;
}

/* (obj): moved as move_by (+20 by +100, +100 by +108); whether the new speed is below zero. */
SFA_FUNC(0892919C, obj_move_y_falling) {
    gaddr o = ARG(0);
    c->r[6] = *W(o + 100); c->r[7] = *W(o + 108);
    c->r[5] = *W(o + 20) + c->r[6];
    *W(o + 20) = c->r[5];
    c->r[2] = c->r[6] + c->r[7];
    *W(o + 100) = c->r[2];
    c->r[2] = (int32_t)c->r[2] < 0;
}

void f_0894D0EC(Cpu *c);

SFA_FUNC(0892F0E8, forget_40_h) { forget_40_then_2324c(c, 0x0892F104u); }
SFA_FUNC(089334EC, forget_40_i) { forget_40_then_2324c(c, 0x08933508u); }
SFA_FUNC(08947D54, forget_40_j) { forget_40_then_2324c(c, 0x08947D70u); }
SFA_FUNC(08966300, forget_40_k) { forget_40_then_2324c(c, 0x0896631Cu); }
SFA_FUNC(08930564, fighter_ready_48_g) { fighter_ready(c, 1, 48); }
SFA_FUNC(0894FF74, fighter_ready_48_h) { fighter_ready(c, 1, 48); }
SFA_FUNC(0894FFA0, fighter_ready_48_i) { fighter_ready(c, 1, 48); }
SFA_FUNC(08953C2C, fighter_ready_48_j) { fighter_ready(c, 1, 48); }
SFA_FUNC(0894FF48, fighter_ready_48_up_b) { fighter_ready(c, 0, 48); }

/* (obj): its +7 one up (left in a2), then 0x088616EC on (obj, 0) (0x20 frame). */
static void up_7_then_616ec(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 7) + 1u;
    ARG(1) = 0;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 7) = (uint8_t)c->r[6];
    c->r[31] = back; f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(0893FE04, up_7_then_616ec_a) { up_7_then_616ec(c, 0x0893FE20u); }
SFA_FUNC(0895A1DC, up_7_then_616ec_b) { up_7_then_616ec(c, 0x0895A1F8u); }

/* (obj): its +9 cleared, then 0x0882196C on (obj, the word at 0x08A749A4) (0x20 frame). */
SFA_FUNC(08948278, clear_9_then_1196c) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 9) = 0;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(0x08A74988u + 28);
    c->r[31] = 0x08948294u; f_0882196C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* The end of a routine with s0..s2 kept (0x20 frame): 0x0894CC44 on (s0, 0x11), then 0x0894D0EC
   on s0. */
SFA_FUNC(0894D44C, tail_cc44_11_then_d0ec) {
    ARG(0) = c->r[16]; ARG(1) = 0x11;
    c->r[31] = 0x0894D458u; f_0894CC44(c);
    ARG(0) = c->r[16];
    c->r[31] = 0x0894D460u; f_0894D0EC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (obj): the 34 words from +0x350 cleared (left: a0 = 34, a1 past them, a2 = 0). */
SFA_FUNC(0895A798, clear_34_words_350) {
    gaddr p = ARG(0) + 0x350;
    for (int i = 0; i < 34; i++, p += 4) *W(p) = 0;
    ARG(0) = 34; ARG(1) = p; ARG(2) = 0;
}

/* (fighter): 1 when its +251 is set or its +254 is; else 0. */
SFA_FUNC(0895CD58, fighter_251_or_254) {
    c->r[5] = (uint32_t)S8(ARG(0) + 251);
    c->r[2] = 0;
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(ARG(0) + 254);
        if (ARG(0) == 0) return;
    }
    c->r[2] = 1;
}

/* (obj): 1 unless its +73 is set and its +100 is below zero. */
SFA_FUNC(0895CDBC, obj_not_rising_73) {
    c->r[5] = (uint32_t)S8(ARG(0) + 73);
    c->r[2] = 0;
    if (c->r[5] != 0) {
        ARG(0) = *W(ARG(0) + 100);
        if ((int32_t)ARG(0) < 0) return;
    }
    c->r[2] = 1;
}

/* (fighter): 1 when its +386 is not below zero and its +366 is at least 144, else 0. */
SFA_FUNC(089635D4, fighter_ready_144_free) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    c->r[2] = 0;
    if ((int32_t)c->r[5] < 0) return;
    ARG(0) = (int32_t)S16(f + 366) < 144;
    if (ARG(0) != 0) return;
    c->r[2] = 1;
}

/* (fighter): 1 when its +386 is clear and its +366 is exactly 0x90, else 0. */
SFA_FUNC(089679C0, fighter_at_90) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    c->r[2] = 0;
    if (c->r[5] != 0) return;
    ARG(0) = (uint32_t)S16(f + 366);
    c->r[5] = 0x90;
    if (ARG(0) != 0x90) return;
    c->r[2] = 1;
}

SFA_FUNC(089A21C0, forget_40_l) { forget_40_then_2324c(c, 0x089A21DCu); }
SFA_FUNC(089AFA2C, forget_40_m) { forget_40_then_2324c(c, 0x089AFA48u); }
SFA_FUNC(0899F2FC, fighter_ready_48_k) { fighter_ready(c, 1, 48); }
SFA_FUNC(089AB394, fighter_ready_48_l) { fighter_ready(c, 1, 48); }
SFA_FUNC(0899F328, fighter_ready_144) { fighter_ready(c, 1, 144); }
SFA_FUNC(089AB404, fighter_ready_144_up_b) { fighter_ready(c, 0, 144); }
SFA_FUNC(08977DD8, up_7_then_616ec_c) { up_7_then_616ec(c, 0x08977DF4u); }
SFA_FUNC(08977F98, up_7_then_616ec_d) { up_7_then_616ec(c, 0x08977FB4u); }
SFA_FUNC(08978144, up_7_then_616ec_e) { up_7_then_616ec(c, 0x08978160u); }
SFA_FUNC(0897FDF4, up_7_then_616ec_f) { up_7_then_616ec(c, 0x0897FE10u); }
SFA_FUNC(089A4FF0, up_7_then_616ec_g) { up_7_then_616ec(c, 0x089A500Cu); }

/* The end of a routine with the object in s0 (0x20 frame): its +7 one up, then 0x088616EC on
   (it, 4). */
SFA_FUNC(08969E4C, tail_7_up_then_616ec_4) {
    c->r[5] = *B(c->r[16] + 7) + 1u;
    ARG(0) = c->r[16];
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    ARG(1) = 4;
    c->r[31] = 0x08969E64u; f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 1 when its +251 is set or its +542 is clear; else 0. */
SFA_FUNC(0896CB6C, fighter_251_or_not_542) {
    c->r[5] = (uint32_t)S8(ARG(0) + 251);
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(ARG(0) + 542);
        if (ARG(0) != 0) { c->r[2] = 0; return; }
    }
    c->r[2] = 1;
}

/* (obj): the 16 words from +0x350 cleared (left: a0 = 16, a1 past them, a2 = 0). */
SFA_FUNC(0896F6A8, clear_16_words_350) {
    gaddr p = ARG(0) + 0x350;
    for (int i = 0; i < 16; i++, p += 4) *W(p) = 0;
    ARG(0) = 16; ARG(1) = p; ARG(2) = 0;
}

/* (obj): its +5 one up when its owner's (+88) +77 is set. */
SFA_FUNC(08971428, obj_5_up_with_owner_77) {
    c->r[5] = (uint32_t)S8(*W(ARG(0) + 88) + 77);
    if (c->r[5] == 0) return;
    c->r[5] = *B(ARG(0) + 5) + 1u;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
}

/* (fighter): 1 when its +386 has no bit 7 and its +366 is at least 144, else 0. */
SFA_FUNC(0897C5BC, fighter_ready_144_bit7) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386) & 0x80u;
    if (c->r[5] != 0) { c->r[2] = 0; return; }
    ARG(0) = (uint32_t)S16(f + 366);
    c->r[2] = (int32_t)ARG(0) >= 144;
}

/* (obj): when its owner's (+92) +592 is set, that becomes 2; otherwise the object's +551 becomes
   1. 1 is returned either way. */
SFA_FUNC(0897F97C, obj_owner_592_or_551) {
    c->r[5] = *W(ARG(0) + 92);
    c->r[6] = (uint32_t)S8(c->r[5] + 592);
    c->r[2] = 1;
    if (c->r[6] != 0) { ARG(0) = 2; *B(c->r[5] + 592) = 2; return; }
    *B(ARG(0) + 551) = 1;
}

/* (obj, target): the target's +20 moved by the object's +100, which then grows by its +108. */
SFA_FUNC(089A4D58, move_other_by_speed) {
    c->r[7] = *W(ARG(0) + 100);
    c->r[6] = *W(ARG(1) + 20) + c->r[7];
    *W(ARG(1) + 20) = c->r[6];
    c->r[5] = *W(ARG(0) + 100);
    c->r[6] = *W(ARG(0) + 108);
    c->r[5] += c->r[6];
    *W(ARG(0) + 100) = c->r[5];
}

void f_08855BD8(Cpu *c); void f_0882B578(Cpu *c); void f_08821F9C(Cpu *c); void f_088D2E54(Cpu *c);
void f_0886DDCC(Cpu *c); void f_088D3D94(Cpu *c); void f_089CEF04(Cpu *c);

/* (i): bit 0x80 set in the half-word of entry i (12 bytes each) of the table at 0x08AD8FE8. */
SFA_FUNC(08805654, table_8fe8_mark) {
    c->r[5] = 0x08AD8FE8u;
    ARG(0) = ARG(0) * 12u + 0x08AD8FE8u;
    c->r[5] = *H(ARG(0)) | 0x80u;
    *H(ARG(0)) = (uint16_t)c->r[5];
}

/* (obj): its step (+8, a half-word) one up and +20 = 180, then 0x08855BD8 on it (0x10 frame, the
   return address at +0). */
SFA_FUNC(08826B54, obj_next_step_b4_then_55bd8) {
    c->r[29] -= 0x10;
    c->r[5] = *H(ARG(0) + 8) + 1u;
    c->r[6] = 0xB4;
    *H(ARG(0) + 8) = (uint16_t)c->r[5];
    *W(c->r[29]) = c->r[31];
    *H(ARG(0) + 20) = 0xB4;
    c->r[31] = 0x08826B74u; f_08855BD8(c);
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* The end of a routine with s0..s3 kept (0x30 frame): s1's +6 = 4 and +18 cleared. */
SFA_FUNC(08827CEC, tail_s1_6_is_4) {
    ARG(0) = 4;
    *H(c->r[17] + 6) = 4;
    *H(c->r[17] + 18) = 0;
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28); c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (a0, obj): 0x0882B578 (a0, obj), then obj's +4 = -1 and 0x08821F9C on (-1, obj) (0x20 frame, the
   object kept in s0). */
SFA_FUNC(0882B5CC, b578_then_end) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(1);
    c->r[31] = 0x0882B5E0u; f_0882B578(c);
    ARG(0) = 0xFFFFFFFFu;
    *B(c->r[16] + 4) = 0xFF;
    c->r[31] = 0x0882B5ECu; f_08821F9C(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, a1, fighter): with the object's +69 set, the fighter's +412 is cleared; otherwise its
   +341 and +342 and +340 are cleared and +343 takes +341 (that is, 0). */
SFA_FUNC(088345D8, fighter_clear_340s) {
    gaddr f = ARG(2);
    ARG(0) = (uint32_t)S8(ARG(0) + 69);
    if (ARG(0) != 0) { *B(f + 412) = 0; return; }
    *B(f + 341) = 0;
    *B(f + 342) = 0;
    ARG(0) = (uint32_t)S8(f + 341);
    *B(f + 340) = 0;
    *B(f + 343) = (uint8_t)ARG(0);
}

/* (p): 19 bytes from p cleared, then its +9 set to 1 (left: a1 = 1, a2 past them, a3 = 0). */
SFA_FUNC(0883E04C, clear_19_bytes_set_9) {
    gaddr p = ARG(0);
    for (uint32_t i = 0; i < 19; i++) *B(p + i) = 0;
    ARG(2) = p + 19; ARG(3) = 0; ARG(1) = 1;
    *B(p + 9) = 1;
}

SFA_FUNC(089B2524, up_7_then_616ec_h) { up_7_then_616ec(c, 0x089B2540u); }
SFA_FUNC(089B2AE0, clear_34_words_350_b) {
    gaddr p = ARG(0) + 0x350;
    for (int i = 0; i < 34; i++, p += 4) *W(p) = 0;
    ARG(0) = 34; ARG(1) = p; ARG(2) = 0;
}

/* The end of a routine with the object in s0 (0x20 frame): a0 + 1 goes to its +3 when the byte
   +1 of its +296 record is set. */
SFA_FUNC(089B4A98, tail_3_from_296) {
    c->r[5] = *B(*W(c->r[16] + 296) + 1);
    ARG(0) += 1;
    if (c->r[5] != 0) *B(c->r[16] + 3) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* The end of a routine with the object in s0 (0x20 frame): 0x088D2E04 (it, 0x12), 0x088D2E54 (it,
   0x54), 0x0886DDCC (it). */
SFA_FUNC(089BC250, tail_2e04_2e54_ddcc) {
    ARG(0) = c->r[16]; ARG(1) = 0x12;
    c->r[31] = 0x089BC25Cu; f_088D2E04(c);
    ARG(0) = c->r[16]; ARG(1) = 0x54;
    c->r[31] = 0x089BC268u; f_088D2E54(c);
    ARG(0) = c->r[16];
    c->r[31] = 0x089BC270u; f_0886DDCC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (a0, a1): 0x088D3D94 on (a0, the table at 0x08AAE05C, a1) (0x20 frame). */
SFA_FUNC(089C5B08, d3d94_with_e05c) {
    c->r[29] -= 0x20;
    ARG(2) = ARG(1);
    ARG(1) = 0x08AAE05Cu;
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = 0x089C5B24u; f_088D3D94(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* The end of a routine with s0, s1 kept (0x20 frame): 0x088D3A64 (s0, 0x20), then s0's +7 = 3. */
SFA_FUNC(089CA38C, tail_3a64_20_set_7) {
    ARG(1) = 0x20; ARG(0) = c->r[16];
    c->r[31] = 0x089CA398u; f_088D3A64(c);
    ARG(0) = 3;
    *B(c->r[16] + 7) = 3;
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): +160 = 0x80, then 0x089CEF04 on (obj, its +116) (0x20 frame). */
SFA_FUNC(089CD510, set_160_then_cef04) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 116);
    *B(ARG(0) + 160) = 0x80;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = c->r[6];
    c->r[31] = 0x089CD52Cu; f_089CEF04(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its +5 one up when its owner's (+88) +135 is set. */
SFA_FUNC(089D5164, obj_5_up_with_owner_135) {
    c->r[5] = (uint32_t)S8(*W(ARG(0) + 88) + 135);
    if (c->r[5] == 0) return;
    c->r[5] = *B(ARG(0) + 5) + 1u;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
}

/* (obj): its +5 one up, +34 takes +22, +32 takes +100 / 256. */
SFA_FUNC(089D7674, obj_5_up_keep_22_speed) {
    gaddr o = ARG(0);
    c->r[6] = (uint32_t)S16(o + 22);
    c->r[7] = *W(o + 100);
    *B(o + 5) = (uint8_t)(*B(o + 5) + 1u);
    *H(o + 34) = (uint16_t)c->r[6];
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 8);
    *H(o + 32) = (uint16_t)c->r[5];
}

/* (obj): while its +82 count runs, it goes one down and +1 blinks (the count's low bit); at zero
   +1 is cleared. */
SFA_FUNC(089D7754, obj_blink_count) {
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    c->r[6] = c->r[5] & 1;
    if (c->r[5] == 0) { *B(ARG(0) + 1) = 0; return; }
    c->r[5] -= 1;
    *B(ARG(0) + 1) = (uint8_t)c->r[6];
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
}

/* (obj): +16 moved by +96, then 0x08821AA8 on it (0x20 frame). */
SFA_FUNC(089DB2CC, move_x_then_21aa8) {
    c->r[29] -= 0x20;
    c->r[6] = *W(ARG(0) + 96);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(ARG(0) + 16) + c->r[6];
    *W(ARG(0) + 16) = c->r[5];
    c->r[31] = 0x089DB2E8u; f_08821AA8(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): +107 = 1 and +144/+146/+148 take +68/+70/+72. */
SFA_FUNC(089DFCE0, obj_keep_68_72) {
    gaddr o = ARG(0);
    c->r[6] = (uint32_t)S16(o + 68);
    *B(o + 107) = 1;
    c->r[5] = (uint32_t)S16(o + 70);
    *H(o + 144) = (uint16_t)c->r[6];
    c->r[6] = (uint32_t)S16(o + 72);
    *H(o + 146) = (uint16_t)c->r[5];
    *H(o + 148) = (uint16_t)c->r[6];
}

void f_08821424(Cpu *c); void f_08821368(Cpu *c); void f_0887BBC8(Cpu *c); void f_0887D9D0(Cpu *c);
void f_0887D990(Cpu *c); void f_0889B3B4(Cpu *c); void f_08861674(Cpu *c); void f_0886163C(Cpu *c);

/* (obj): 0x08821424 on it unless its +3 is 0x10 (0x20 frame). */
SFA_FUNC(08841BB0, end_unless_3_is_10) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 3); c->r[6] = 0x10;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0x10) { c->r[31] = 0x08841BD0u; f_08821424(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its +93 is 1 when its +98 differs from the signed byte at 0x0951CE40, else 0. */
SFA_FUNC(08842E08, obj_93_differs) {
    c->r[5] = *H(ARG(0) + 98);
    c->r[6] = (uint32_t)S8(0x0951CE28u + 24);
    int differs = c->r[5] != c->r[6];
    c->r[5] = 1;
    *B(ARG(0) + 93) = differs ? 1 : 0;
}

/* (obj): its +78 becomes the low four bits of 0x08821368's answer (0x10 frame, s0 at +0 and the
   return address at +4). */
SFA_FUNC(0884F738, obj_78_from_21368) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0884F74Cu; f_08821368(c);
    ARG(0) = c->r[2] & 0xF;
    *B(c->r[16] + 78) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29]); c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

/* (obj): the routine its owner (+88) names through +416, +140 and its first word, called on the
   object (0x20 frame; the routine left in a1). */
SFA_FUNC(088769D8, owner_routine_call) {
    c->r[29] -= 0x20;
    c->r[5] = *W(*W(*W(*W(ARG(0) + 88) + 416) + 140));
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = 0x088769F8u; rt_call_indirect(c, c->r[5]);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 0x0887BBC8's answer, or 0 when its owner's (+92) +543 is set (0x20 frame). */
SFA_FUNC(0887BB9C, bbc8_unless_owner_543) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(*W(ARG(0) + 92) + 543);
    *W(c->r[29] + 16) = c->r[31];
    c->r[2] = 0;
    if (c->r[5] == 0) { c->r[31] = 0x0887BBBCu; f_0887BBC8(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its +9 cleared, then 0x0887D9D0 and 0x0887D990 on it (0x20 frame, s0 the object). */
SFA_FUNC(0887D870, clear_9_then_d9d0_d990) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    *B(c->r[16] + 9) = 0;
    c->r[31] = 0x0887D888u; f_0887D9D0(c);
    ARG(0) = c->r[16];
    c->r[31] = 0x0887D890u; f_0887D990(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* The end of a routine with s0, s1 kept (0x20 frame): s1's +6 one up, then 0x0889B3B4 on (s1, s0). */
SFA_FUNC(0889B388, tail_6_up_then_9b3b4) {
    ARG(0) = *B(c->r[17] + 6) + 1u;
    *B(c->r[17] + 6) = (uint8_t)ARG(0);
    ARG(0) = c->r[17]; ARG(1) = c->r[16];
    c->r[31] = 0x0889B3A0u; f_0889B3B4(c);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* The end of a routine with s0..s3 kept at +0..+12 and the return address at +16 (0x20 frame):
   s0's +386 takes a1's, and a1's +338 is returned. */
SFA_FUNC(088A2BB4, tail_copy_386_return_338) {
    ARG(0) = (uint32_t)S8(ARG(1) + 386);
    *B(c->r[16] + 386) = (uint8_t)ARG(0);
    c->r[2] = (uint32_t)S8(ARG(1) + 338);
    c->r[16] = *W(c->r[29]); c->r[17] = *W(c->r[29] + 4); c->r[18] = *W(c->r[29] + 8);
    c->r[19] = *W(c->r[29] + 12); c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (rec): 1 when its +42 is 2 or 3, else 0. */
SFA_FUNC(088D58F4, rec_42_is_2_or_3) {
    ARG(0) = *B(ARG(0) + 42);
    c->r[5] = 3; c->r[2] = 0;
    if (ARG(0) != 3) {
        c->r[5] = 2;
        if (ARG(0) != 2) return;
    }
    c->r[2] = 1;
}

/* (fighter): 0 when its +386 is below zero; otherwise 1 when its +251 is set or its +542 is clear. */
SFA_FUNC(088F333C, fighter_free_251_or_not_542) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    c->r[2] = 0;
    if ((int32_t)c->r[5] < 0) return;
    c->r[5] = (uint32_t)S8(f + 251);
    if (c->r[5] != 0) { c->r[2] = 1; return; }
    ARG(0) = (uint32_t)S8(f + 542);
    if (ARG(0) != 0) return;
    c->r[2] = 1;
}

/* (fighter): the byte at +step becomes 1 and +11 takes +697, then f on (fighter, 0) (0x20 frame). */
static void step_1_then(Cpu *c, uint32_t step, GuestFn f, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = 1;
    c->r[6] = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + step) = 1;
    *B(ARG(0) + 11) = (uint8_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0;
    c->r[31] = back; f(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(088FB6CC, step_7_is_1_then_616ec) { step_1_then(c, 7, f_088616EC, 0x088FB6ECu); }
SFA_FUNC(08901068, step_6_is_1_then_6163c) { step_1_then(c, 6, f_0886163C, 0x08901088u); }

/* (fighter): +7 = 2, +82 = -1, then 0x08861674 on (fighter, 0x1F) (0x20 frame). */
SFA_FUNC(088FCDD8, step_7_is_2_then_61674) {
    c->r[29] -= 0x20;
    c->r[5] = 2; c->r[6] = 0xFFFFFFFFu;
    *B(ARG(0) + 7) = 2;
    *H(ARG(0) + 82) = 0xFFFF;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x1F;
    c->r[31] = 0x088FCDF8u; f_08861674(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +82 count one down; at zero its +7 becomes 2 (a1 left 2 either way). */
SFA_FUNC(08904848, count_82_down_then_7) {
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1u;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    int left = c->r[5] != 0;
    c->r[5] = 2;
    if (!left) *B(ARG(0) + 7) = 2;
}

/* (fighter): 1 when its +386 is not 1 and its +366 is at least 48 (72 below), else 0; and 0x0890A094:
   1 when +386 is 1 and +366 is at least 72. */
SFA_FUNC(08909FA8, fighter_not_1_at_48) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    c->r[2] = 1;
    if (c->r[5] != 1) {
        ARG(0) = (int32_t)S16(f + 366) < 48;
        if (ARG(0) == 0) return;
    }
    c->r[2] = 0;
}
SFA_FUNC(0890A094, fighter_is_1_at_72) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    c->r[2] = 1;
    if (c->r[5] == 1) {
        ARG(0) = (int32_t)S16(f + 366) < 72;
        if (ARG(0) == 0) return;
    }
    c->r[2] = 0;
}

/* (obj): its owner's (+88) +40 cleared when it holds the object, then 0x0882324C (0x20 frame). */
SFA_FUNC(0890D3C8, owner_forget_40) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = *W(c->r[5] + 40);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(0) == c->r[6]) *W(c->r[5] + 40) = 0;
    c->r[31] = 0x0890D3E8u; f_0882324C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 1 when its +386 is not 1 and its +366 is at least 144, else 0. */
SFA_FUNC(08910550, fighter_not_1_at_144) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    c->r[6] = 1; c->r[2] = 0;
    if (c->r[5] == 1) return;
    ARG(0) = (int32_t)S16(f + 366) < 144;
    if (ARG(0) != 0) return;
    c->r[2] = 1;
}

/* (fighter): when its +386 is not below zero, +196..+199 are cleared and 1 returned; else 0. */
SFA_FUNC(0891538C, fighter_clear_196s) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    if ((int32_t)c->r[5] < 0) { c->r[2] = 0; return; }
    *B(f + 196) = 0; *B(f + 197) = 0; *B(f + 198) = 0; *B(f + 199) = 0;
    c->r[2] = 1;
}

/* (obj): +7 = 6 and its owner's (+92) +127 cleared, then 0x088616EC on (obj, 0x19) (0x20 frame). */
SFA_FUNC(08919F84, step_7_is_6_then_616ec) {
    c->r[29] -= 0x20;
    c->r[5] = 6;
    c->r[6] = *W(ARG(0) + 92);
    *B(ARG(0) + 7) = 6;
    *B(c->r[6] + 127) = 0;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x19;
    c->r[31] = 0x08919FA4u; f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* The end of a routine with the object in s0 (0x20 frame): 0x0887C408 (it, a1, 0x211), then
   0x088616EC (it, 0x16). */
SFA_FUNC(0891B4E8, tail_c408_211_then_616ec) {
    ARG(0) = c->r[16]; ARG(2) = 0x211;
    c->r[31] = 0x0891B4F4u; f_0887C408(c);
    ARG(0) = c->r[16]; ARG(1) = 0x16;
    c->r[31] = 0x0891B500u; f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): +9 = 2, then 0x0882196C on (obj, the word at 0x08A60574) (0x20 frame). */
SFA_FUNC(0891E094, set_9_then_1196c) {
    c->r[29] -= 0x20;
    c->r[5] = 2;
    *B(ARG(0) + 9) = 2;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(0x08A60564u + 16);
    c->r[31] = 0x0891E0B4u; f_0882196C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): when its owner's (+88) +40 is the object, the object's own +40 is cleared (as the original
   has it), then 0x0882324C (0x20 frame). */
SFA_FUNC(08924708, owner_40_clears_own) {
    c->r[29] -= 0x20;
    c->r[5] = *W(*W(ARG(0) + 88) + 40);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == ARG(0)) *W(ARG(0) + 40) = 0;
    c->r[31] = 0x08924728u; f_0882324C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 1 when its +386 and +536 are clear and its +366 is at least 48, else 0. */
SFA_FUNC(0892AE80, fighter_ready_536_48) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    if (c->r[5] != 0) { c->r[2] = 0; return; }
    c->r[5] = *B(f + 536);
    if (c->r[5] != 0) { c->r[2] = 0; return; }
    ARG(0) = (uint32_t)S16(f + 366);
    c->r[2] = (int32_t)ARG(0) >= 48;
}

/* (obj): +7 = 3, +622 = 60, then 0x088616EC on (obj, 0x20) (0x20 frame). */
SFA_FUNC(0892E46C, step_7_is_3_then_616ec) {
    c->r[29] -= 0x20;
    c->r[5] = 3; c->r[6] = 0x3C;
    *B(ARG(0) + 7) = 3;
    *B(ARG(0) + 622) = 0x3C;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x20;
    c->r[31] = 0x0892E48Cu; f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(0892E864, step_6_is_1_then_6163c_b) { step_1_then(c, 6, f_0886163C, 0x0892E884u); }
SFA_FUNC(089472B0, step_6_is_1_then_6163c_c) { step_1_then(c, 6, f_0886163C, 0x089472D0u); }
SFA_FUNC(0894EB30, step_6_is_1_then_6163c_d) { step_1_then(c, 6, f_0886163C, 0x0894EB50u); }
SFA_FUNC(0893231C, step_7_is_1_then_616ec_b) { step_1_then(c, 7, f_088616EC, 0x0893233Cu); }
SFA_FUNC(08932780, step_7_is_1_then_616ec_c) { step_1_then(c, 7, f_088616EC, 0x089327A0u); }
SFA_FUNC(08952328, count_82_down_then_7_b) {
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1u;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    int left = c->r[5] != 0;
    c->r[5] = 2;
    if (!left) *B(ARG(0) + 7) = 2;
}

/* (obj): its owner's (+92) +20 moved by the object's +100, which then grows by its +108. */
SFA_FUNC(0893432C, move_owner_by_speed) {
    c->r[5] = *W(ARG(0) + 92);
    c->r[6] = *W(ARG(0) + 100);
    c->r[7] = *W(c->r[5] + 20);
    c->r[6] = c->r[7] + c->r[6];
    *W(c->r[5] + 20) = c->r[6];
    c->r[5] = *W(ARG(0) + 100);
    c->r[6] = *W(ARG(0) + 108);
    c->r[5] += c->r[6];
    *W(ARG(0) + 100) = c->r[5];
}

/* (fighter): 1 when its +386 is clear and its +366, as an unsigned half-word, is at least 48. */
static void fighter_ready_u48(Cpu *c) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    if (c->r[5] != 0) { c->r[2] = 0; return; }
    ARG(0) = (int32_t)(uint32_t)*H(f + 366) < 48;
    c->r[2] = ARG(0) == 0;
}
SFA_FUNC(0893597C, fighter_ready_u48_a) { fighter_ready_u48(c); }
SFA_FUNC(0893DCD8, fighter_ready_u48_b) { fighter_ready_u48(c); }

/* (obj): its owner's (+88) +44 cleared when it holds the object, then 0x0882324C (0x20 frame). */
SFA_FUNC(0893B5D8, owner_forget_44) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = *W(c->r[5] + 44);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(0) == c->r[6]) *W(c->r[5] + 44) = 0;
    c->r[31] = 0x0893B5F8u; f_0882324C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 1 when its +366 (unsigned) is at least 48 and its +536 is clear, else 0. */
SFA_FUNC(0893DC80, fighter_u48_and_not_536) {
    c->r[5] = (int32_t)(uint32_t)*H(ARG(0) + 366) < 48;
    if (c->r[5] != 0) { c->r[2] = 0; return; }
    ARG(0) = *B(ARG(0) + 536);
    c->r[2] = ARG(0) == 0;
}

/* (obj): its owner's (+88) +off cleared when it holds the object, then 0x0882324C (0x20 frame). */
static void owner_forget(Cpu *c, uint32_t off, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = *W(c->r[5] + off);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(0) == c->r[6]) *W(c->r[5] + off) = 0;
    c->r[31] = back; f_0882324C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(08957004, owner_forget_40_b) { owner_forget(c, 40, 0x08957024u); }
SFA_FUNC(08987D3C, owner_forget_40_c) { owner_forget(c, 40, 0x08987D5Cu); }
SFA_FUNC(089880B8, owner_forget_44_b) { owner_forget(c, 44, 0x089880D8u); }

SFA_FUNC(08953BE4, fighter_not_1_at_48_b) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    c->r[2] = 1;
    if (c->r[5] != 1) {
        ARG(0) = (int32_t)S16(f + 366) < 48;
        if (ARG(0) == 0) return;
    }
    c->r[2] = 0;
}
SFA_FUNC(08953CD0, fighter_is_1_at_72_b) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    c->r[2] = 1;
    if (c->r[5] == 1) {
        ARG(0) = (int32_t)S16(f + 366) < 72;
        if (ARG(0) == 0) return;
    }
    c->r[2] = 0;
}
SFA_FUNC(089846A0, fighter_not_1_at_48_c) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    c->r[6] = 1; c->r[2] = 0;
    if (c->r[5] == 1) return;
    ARG(0) = (int32_t)S16(f + 366) < 48;
    if (ARG(0) != 0) return;
    c->r[2] = 1;
}

/* (obj, i): 0x0882196C on (obj, word i of the table at 0x08A7EDCC) (0x20 frame). */
SFA_FUNC(08957704, call_1196c_from_edcc) {
    c->r[29] -= 0x20;
    c->r[6] = 0x08A7EDCCu;
    ARG(1) = (ARG(1) << 2) + 0x08A7EDCCu;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(1));
    c->r[31] = 0x08957724u; f_0882196C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 1 when its +386 is clear and its +366 (unsigned) is at least 144 or 48. */
static void fighter_ready_u(Cpu *c, int32_t least) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    if (c->r[5] != 0) { c->r[2] = 0; return; }
    ARG(0) = (int32_t)(uint32_t)*H(f + 366) < least;
    c->r[2] = ARG(0) == 0;
}
SFA_FUNC(08958E18, fighter_ready_u144) { fighter_ready_u(c, 144); }
SFA_FUNC(0896CBB0, fighter_ready_u48_c) { fighter_ready_u(c, 48); }

/* (obj): +7 = 0x11, +1 = 1, then 0x088616EC on (obj, 0x32) (0x20 frame). */
SFA_FUNC(0896B788, step_7_is_11_then_616ec) {
    c->r[29] -= 0x20;
    c->r[5] = 0x11; c->r[6] = 1;
    *B(ARG(0) + 7) = 0x11;
    *B(ARG(0) + 1) = 1;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x32;
    c->r[31] = 0x0896B7A8u; f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 1 when its +386 has no bit 7 and its +366 is at least 48, else 0. */
SFA_FUNC(0897C568, fighter_ready_48_bit7) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386) & 0x80u;
    c->r[2] = 0;
    if (c->r[5] != 0) return;
    ARG(0) = (int32_t)S16(f + 366) < 48;
    if (ARG(0) != 0) return;
    c->r[2] = 1;
}

/* (fighter): +7 and +696 cleared, +196 = 1, then 0x0886163C on (fighter, 4) (0x20 frame). */
SFA_FUNC(0897EA98, restart_then_6163c_4) {
    c->r[29] -= 0x20;
    c->r[5] = 1;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 196) = 1;
    *B(ARG(0) + 696) = 0;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 4;
    c->r[31] = 0x0897EAB8u; f_0886163C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): whether its +362 has any bit of the mask its +11 picks from the half-words at
   0x08A9276C. */
SFA_FUNC(0897EE1C, fighter_362_has_mask) {
    c->r[6] = 0x08A9276Cu;
    c->r[5] = *B(ARG(0) + 11) * 2u + 0x08A9276Cu;
    ARG(0) = *H(ARG(0) + 362);
    c->r[5] = *H(c->r[5]);
    c->r[2] = (ARG(0) & c->r[5]) != 0;
}

/* (obj): +192 = 1; then as 0x0897F97C (owner's +592 to 2, or the object's +551 to 1); 1 returned. */
SFA_FUNC(0897F9A4, obj_192_owner_592_or_551) {
    c->r[5] = *W(ARG(0) + 92);
    c->r[2] = 1;
    *B(ARG(0) + 192) = 1;
    c->r[6] = (uint32_t)S8(c->r[5] + 592);
    if (c->r[6] != 0) { ARG(0) = 2; *B(c->r[5] + 592) = 2; return; }
    *B(ARG(0) + 551) = 1;
}

/* The round's flags: any of the round state's (0x092E1228) +13 and +14 and the byte 0x08E75936. */
SFA_FUNC(089870B0, round_any_pause) {
    c->r[5] = (uint32_t)S8(0x092E1228u + 13);
    ARG(0) = (uint32_t)S8(0x092E1228u + 14);
    c->r[6] = 0x08E75910u;
    c->r[2] = c->r[5] | ARG(0);
    ARG(0) = (uint32_t)S8(0x08E75910u + 38);
    c->r[2] |= ARG(0);
}

/* (fighter): 1 when its +251 is set; otherwise when its +254 is set, its +836 becomes 1 and 1 is
   returned; else 0. */
SFA_FUNC(0898A8C8, fighter_251_or_254_mark) {
    c->r[5] = (uint32_t)S8(ARG(0) + 251);
    if (c->r[5] != 0) { c->r[2] = 1; return; }
    c->r[5] = (uint32_t)S8(ARG(0) + 254);
    c->r[2] = 1;
    if (c->r[5] == 0) { c->r[2] = 0; return; }
    *W(ARG(0) + 836) = 1;
}

void f_088D3180(Cpu *c); void f_089D8C40(Cpu *c); void f_089CF674(Cpu *c);

/* (fighter): 1 when its +386 is 1 and its +366 is at least 48, then its +836 is cleared; else 0. */
SFA_FUNC(0898A904, fighter_is_1_at_48_clear_836) {
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    c->r[2] = 1;
    if (c->r[5] == 1) {
        c->r[5] = (int32_t)S16(ARG(0) + 366) < 48;
        if (c->r[5] == 0) { *W(ARG(0) + 836) = 0; return; }
    }
    c->r[2] = 0;
}

/* (fighter): 1 when its +386 is clear and its +366 is at least 48, then its +836 is cleared; else 0. */
SFA_FUNC(0898A934, fighter_ready_clear_836) {
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    if (c->r[5] == 0) {
        c->r[5] = (int32_t)S16(ARG(0) + 366) < 48;
        if (c->r[5] == 0) { *W(ARG(0) + 836) = 0; c->r[2] = 1; return; }
    }
    c->r[2] = 0;
}

static void fighter_not_1_at(Cpu *c, int32_t least) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    c->r[6] = 1; c->r[2] = 0;
    if (c->r[5] == 1) return;
    ARG(0) = (int32_t)S16(f + 366) < least;
    if (ARG(0) != 0) return;
    c->r[2] = 1;
}
SFA_FUNC(0898F280, fighter_not_1_at_48_d) { fighter_not_1_at(c, 48); }
SFA_FUNC(08994BFC, fighter_not_1_at_48_e) { fighter_not_1_at(c, 48); }
SFA_FUNC(089A37BC, fighter_not_1_at_48_f) { fighter_not_1_at(c, 48); }

/* (fighter, other): unless the fighter's +237 is set, its +196 goes one up and the other's +73
   becomes 1. Two copies. */
static void count_196_mark_73(Cpu *c) {
    c->r[6] = (uint32_t)S8(ARG(0) + 237);
    if (c->r[6] != 0) return;
    c->r[6] = (uint32_t)S8(ARG(0) + 196) + 1u;
    c->r[7] = 1;
    *B(ARG(0) + 196) = (uint8_t)c->r[6];
    *B(ARG(1) + 73) = 1;
}
SFA_FUNC(08991DCC, count_196_mark_73_a) { count_196_mark_73(c); }
SFA_FUNC(08997F50, count_196_mark_73_b) { count_196_mark_73(c); }

/* (obj): its +18 moved by its +76: down when its +11 is clear, up otherwise. */
SFA_FUNC(089A1658, obj_18_by_76) {
    c->r[7] = *B(ARG(0) + 11);
    c->r[6] = (uint32_t)S16(ARG(0) + 18);
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    c->r[5] = c->r[7] != 0 ? c->r[6] + c->r[5] : c->r[6] - c->r[5];
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
}

SFA_FUNC(089AEAE8, step_7_is_1_then_616ec_d) { step_1_then(c, 7, f_088616EC, 0x089AEB08u); }
SFA_FUNC(089B116C, fighter_ready_u144_b) { fighter_ready_u(c, 144); }

/* The end of a routine with the object in s0 (0x20 frame): +4 = 1, +5 = 0, +6 = 3, +7 = 1. */
SFA_FUNC(089BB698, tail_steps_1_0_3_1) {
    ARG(0) = 1;
    *B(c->r[16] + 4) = 1;
    ARG(1) = 3;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 3;
    *B(c->r[16] + 7) = 1;
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its +7 one up when its +228 record's +22 equals its own +132. */
SFA_FUNC(089C28DC, obj_7_up_when_22_is_132) {
    c->r[5] = *W(ARG(0) + 228);
    c->r[6] = (uint32_t)S16(ARG(0) + 132);
    c->r[5] = (uint32_t)S16(c->r[5] + 22);
    if (c->r[5] != c->r[6]) return;
    c->r[5] = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
}

/* The end of a routine with the object in s0 (0x20 frame): +96 = 0x40000, then 0x088D3180 (it) and
   0x088D3A64 (it, 0x1F). */
SFA_FUNC(089C374C, tail_96_then_3180_3a64) {
    ARG(0) = 0x40000;
    *W(c->r[16] + 96) = 0x40000;
    ARG(0) = c->r[16];
    c->r[31] = 0x089C3764u; f_088D3180(c);
    ARG(0) = c->r[16]; ARG(1) = 0x1F;
    c->r[31] = 0x089C3770u; f_088D3A64(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089CB0A4, owner_forget_40_d) { owner_forget(c, 40, 0x089CB0C4u); }

/* The end of a routine with s0, s1 kept (0x20 frame): 0x089D8C40 on (s1, a0), then 0x089CF674 on
   (s1, s0). */
SFA_FUNC(089CF634, tail_d8c40_then_cf674) {
    ARG(1) = ARG(0); ARG(0) = c->r[17];
    c->r[31] = 0x089CF640u; f_089D8C40(c);
    ARG(0) = c->r[17]; ARG(1) = c->r[16];
    c->r[31] = 0x089CF660u; f_089CF674(c);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): when its +77 is set, its +5 goes one up and +135 becomes -1. */
SFA_FUNC(089D5078, obj_5_up_with_77) {
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    if (c->r[5] == 0) return;
    c->r[6] = 0xFFFFFFFFu;
    c->r[5] = *B(ARG(0) + 5) + 1u;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    *B(ARG(0) + 135) = 0xFF;
}

/* The start-up's optional hook: the routine whose address is kept at 0x089FD06C is called (the
   original first tests the address of that word, which is never zero); 0 returned. 0x10 frame,
   the return address at +0. */
SFA_FUNC(08804360, startup_hook) {
    c->r[3] = 0x08A00000u;
    c->r[29] -= 0x10;
    ARG(0) = 0x089FD06Cu;
    *W(c->r[29]) = c->r[31];
    ARG(0) = *W(0x089FD06Cu);
    c->r[31] = 0x08804380u; rt_call_indirect(c, ARG(0));
    c->r[31] = *W(c->r[29]);
    c->r[2] = 0;
    c->r[29] += 0x10;
}

/* (i): bit 0x80 cleared in the half-word of entry i of the table at 0x08AD8FE8 (as 08805654). */
SFA_FUNC(0880567C, table_8fe8_unmark) {
    c->r[5] = 0x08AD8FE8u;
    ARG(0) = ARG(0) * 12u + 0x08AD8FE8u;
    c->r[6] = 0xFFFFFF7Fu;
    c->r[5] = *H(ARG(0)) & c->r[6];
    *H(ARG(0)) = (uint16_t)c->r[5];
}

/* Two ways out of a routine with s0..s5 kept in a 0x30 frame. */
static void tail_s0_s5_frame30(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28); c->r[20] = *W(c->r[29] + 32); c->r[21] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}
SFA_FUNC(08805AFC, tail_s0_s5_a) { tail_s0_s5_frame30(c); }
SFA_FUNC(08805B14, tail_s0_s5_b) { tail_s0_s5_frame30(c); }

/* The end of a routine with s0..s4 kept at +24 on (0x30 frame): s0's +172 = 8, 0 returned. */
SFA_FUNC(088095A8, tail_172_is_8) {
    ARG(0) = 8;
    *W(c->r[16] + 172) = 8;
    c->r[2] = 0;
    c->r[16] = *W(c->r[29] + 24); c->r[17] = *W(c->r[29] + 28); c->r[18] = *W(c->r[29] + 32);
    c->r[19] = *W(c->r[29] + 36); c->r[20] = *W(c->r[29] + 40); c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

/* (obj): with its +7 clear, +4 = 0x13 and +2 = 6; otherwise +2 = 2 and +9 = -1. */
SFA_FUNC(08817A1C, obj_finish_or_hold) {
    c->r[5] = (uint32_t)S8(ARG(0) + 7);
    if (c->r[5] != 0) {
        c->r[5] = 2; c->r[6] = 0xFFFFFFFFu;
        *B(ARG(0) + 2) = 2;
        *B(ARG(0) + 9) = 0xFF;
        return;
    }
    c->r[5] = 0x13; c->r[6] = 6;
    *B(ARG(0) + 4) = 0x13;
    *B(ARG(0) + 2) = 6;
}

/* (obj): its +1 becomes 3 when the byte at 0x09523C64 is 0x11, else 5. */
SFA_FUNC(0883D534, obj_1_by_3c64) {
    c->r[6] = (uint32_t)S8(0x09523C60u + 4);
    c->r[5] = c->r[6] == 0x11 ? 3 : 5;
    *B(ARG(0) + 1) = (uint8_t)c->r[5];
}

/* (obj): set up: +148 = 3, +86 = 0x1D, +84 = 8, +18 = 0xD0, +22 = 0xD8. */
SFA_FUNC(088405B0, obj_setup_d0_d8) {
    gaddr o = ARG(0);
    *W(o + 148) = 3;
    *H(o + 86) = 0x1D;
    *H(o + 84) = 8;
    *H(o + 18) = 0xD0;
    *H(o + 22) = 0xD8;
    c->r[6] = 0xD0; c->r[5] = 0xD8;
}

/* (bits): how many bits are set (a0 left shifted down 32 times, a1 = 32, a2 = 0). Two copies. */
static void count_bits(Cpu *c) {
    uint32_t n = 0;
    for (int i = 0; i < 32; i++) { n += ARG(0) & 1; ARG(0) = (uint32_t)((int32_t)ARG(0) >> 1); }
    c->r[2] = n; ARG(1) = 32; ARG(2) = 0;
}
SFA_FUNC(08844C74, count_bits_a) { count_bits(c); }
SFA_FUNC(08846714, count_bits_b) { count_bits(c); }

/* (byte, bit): 0 when the bit is clear, otherwise 2 when the byte's top bit is set, else 1. */
SFA_FUNC(088483BC, bit_with_top) {
    ARG(0) &= 0xFF;
    ARG(1) = ((uint32_t)((int32_t)ARG(0) >> ((ARG(1) & 0xFF) & 31))) & 1;
    c->r[2] = 0;
    if (ARG(1) == 0) return;
    c->r[2] = 1;
    ARG(0) &= 0x80;
    if (ARG(0) != 0) c->r[2] = 2;
}

/* (obj): its +82 becomes 0x7F + the low byte of 0x08821368's answer (0x10 frame, s0 at +0). */
SFA_FUNC(0884F708, obj_82_from_21368) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0884F71Cu; f_08821368(c);
    ARG(0) = (c->r[2] & 0xFF) + 0x7Fu;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    c->r[16] = *W(c->r[29]); c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

/* (fighter, list): +506 takes the list's first half-word (a1 left past it), +482 cleared, +483 = 8,
   then 0x08877F44 (0x20 frame). */
SFA_FUNC(08877C5C, fighter_506_from_list_then_7f44) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(1));
    *H(ARG(0) + 506) = (uint16_t)c->r[6];
    ARG(1) += 2;
    c->r[6] = 8;
    *B(ARG(0) + 482) = 0;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 483) = 8;
    c->r[31] = 0x08877C80u; f_08877F44(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its +112 timer one down; while it has not reached zero, its +129 goes one up and the
   timer is set back to 2 (as the original has it). */
SFA_FUNC(08888310, obj_timer_112) {
    c->r[5] = *W(ARG(0) + 112) - 1u;
    *W(ARG(0) + 112) = c->r[5];
    if (c->r[5] == 0) return;
    c->r[6] = 2;
    c->r[5] = *B(ARG(0) + 129) + 1u;
    *B(ARG(0) + 129) = (uint8_t)c->r[5];
    *W(ARG(0) + 112) = 2;
}

/* (obj): its +5 one up, +82 takes +138 (signed), +14 = 2. */
SFA_FUNC(089D6420, obj_5_up_82_from_138) {
    c->r[6] = (uint32_t)S8(ARG(0) + 138);
    c->r[5] = *B(ARG(0) + 5) + 1u;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[5] = c->r[6];
    c->r[6] = 2;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    *B(ARG(0) + 14) = 2;
}

/* (obj): its +5 one up, +12 and +141 taken from its owner's (+88) +12 and +13, +142 cleared. */
SFA_FUNC(089D72FC, obj_5_up_from_owner) {
    c->r[6] = *W(ARG(0) + 88);
    c->r[5] = *B(ARG(0) + 5) + 1u;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S8(c->r[6] + 12);
    *B(ARG(0) + 12) = (uint8_t)c->r[5];
    c->r[5] = *B(c->r[6] + 13);
    *B(ARG(0) + 142) = 0;
    *B(ARG(0) + 141) = (uint8_t)c->r[5];
}

void f_0880AA74(Cpu *c); void f_08819CFC(Cpu *c); void f_0886CA2C(Cpu *c);

/* (obj): its +112 timer one down; once it goes below zero, its +129 goes one up and the timer
   restarts at 0x20. */
SFA_FUNC(08888414, obj_timer_112_wrap) {
    c->r[5] = *W(ARG(0) + 112) - 1u;
    *W(ARG(0) + 112) = c->r[5];
    if ((int32_t)c->r[5] >= 0) return;
    c->r[6] = 0x20;
    c->r[5] = *B(ARG(0) + 129) + 1u;
    *B(ARG(0) + 129) = (uint8_t)c->r[5];
    *W(ARG(0) + 112) = 0x20;
}

/* (obj): its +128 one up unless the byte at 0x0950FF4A is 3. */
SFA_FUNC(08888B0C, obj_128_up_unless_ff4a) {
    c->r[6] = *B(0x0950FF40u + 10);
    c->r[5] = 3;
    if (c->r[6] == 3) return;
    c->r[5] = *B(ARG(0) + 128) + 1u;
    *B(ARG(0) + 128) = (uint8_t)c->r[5];
}

/* (fighter): unless the mode byte at 0x08E75982 is 3 or 14, its +439 becomes 1 and +386 is
   cleared. */
SFA_FUNC(088A2D18, fighter_439_unless_mode) {
    c->r[5] = (uint32_t)S8(0x08E75910u + 114);
    if (c->r[5] == 3) { c->r[6] = 14; return; }
    c->r[6] = 14;
    int skip = c->r[5] == 14;
    c->r[5] = 1;
    if (skip) return;
    *B(ARG(0) + 439) = 1;
    *B(ARG(0) + 386) = 0;
}

/* Unless the byte at 0x08E7596D is set, the half-word at 0x08E75914 goes one up and 0x08E7591E is
   cleared. */
SFA_FUNC(088B3C08, count_5914_unless_596d) {
    ARG(0) = 0x08E75910u;
    c->r[5] = (uint32_t)S8(0x08E75910u + 93);
    if (c->r[5] != 0) return;
    c->r[5] = *H(0x08E75910u + 4);
    *H(0x08E75910u + 14) = 0;
    c->r[5] += 1;
    *H(0x08E75910u + 4) = (uint16_t)c->r[5];
}

/* (obj): when either pad word at 0x08E75BAC / 0x08E75BD8 has 0x100, the object's byte at `at`
   becomes 2 (a1 left 2 either way). */
static void on_button_100(Cpu *c, uint32_t at) {
    c->r[6] = *W(0x08E75BA0u + 12);
    c->r[5] = (c->r[6] | *W(0x08E75BA0u + 56)) & 0x100u;
    int pressed = c->r[5] != 0;
    c->r[5] = 2;
    if (pressed) *B(ARG(0) + at) = 2;
}
SFA_FUNC(088C0730, on_button_100_a) { on_button_100(c, 4); }
SFA_FUNC(088C1B4C, on_button_100_b) { on_button_100(c, 4); }
SFA_FUNC(088C39F0, on_button_100_c) { on_button_100(c, 4); }
SFA_FUNC(088CBA6C, on_button_100_d) { on_button_100(c, 128); }

/* (obj): its +18 moves 4 on until it reaches 0x40, then 0x08821424 on it (0x20 frame). */
SFA_FUNC(088CBC84, obj_18_to_40_then_end) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    c->r[6] = 0x40;
    *W(c->r[29] + 16) = c->r[31];
    int there = c->r[5] == 0x40;
    c->r[5] += 4;
    if (!there) *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[31] = 0x088CBCA8u; f_08821424(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 0x0880AA74, its +4 (a half-word) one up, then 0x08819CFC (0x10 frame, s0 at +0). */
SFA_FUNC(088CBF98, fade_then_next_then_19cfc) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x088CBFACu; f_0880AA74(c);
    ARG(0) = *H(c->r[16] + 4) + 1u;
    *H(c->r[16] + 4) = (uint16_t)ARG(0);
    c->r[31] = 0x088CBFBCu; f_08819CFC(c);
    c->r[16] = *W(c->r[29]); c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

SFA_FUNC(088CE5F0, count_bits_c) { count_bits(c); }

/* The end of a routine with s0, s1 kept (0x20 frame): s0's +93 is 1 when s1's +12 is set, else 0. */
SFA_FUNC(088CF9F4, tail_93_from_12) {
    ARG(0) = (uint32_t)S8(c->r[17] + 12);
    int set = ARG(0) != 0;
    ARG(0) = 1;
    *B(c->r[16] + 93) = set ? 1 : 0;
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* Ends of routines with s0, s1 kept (0x20 frame): s0's +7 = step, then 0x0886CA2C (s0, n) and
   0x08861674 (s0, m). */
static void tail_step_ca2c_61674(Cpu *c, uint32_t step, uint32_t n, uint32_t m, uint32_t back) {
    ARG(0) = step;
    *B(c->r[16] + 7) = (uint8_t)step;
    ARG(0) = c->r[16]; ARG(1) = n;
    c->r[31] = back; f_0886CA2C(c);
    ARG(0) = c->r[16]; ARG(1) = m;
    c->r[31] = back + 12; f_08861674(c);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}
SFA_FUNC(088EE3D0, tail_step_2_ca2c) { tail_step_ca2c_61674(c, 2, 1, 0x1E, 0x088EE3E4u); }
SFA_FUNC(088EE438, tail_step_3_ca2c) { tail_step_ca2c_61674(c, 3, 2, 0x21, 0x088EE44Cu); }

/* (fighter): 1 when its +386 is clear, its +366 is at least 48 and its +536 is clear, else 0. */
SFA_FUNC(088F7ECC, fighter_ready_48_536) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    if (c->r[5] != 0) { c->r[2] = 0; return; }
    c->r[5] = (int32_t)S16(f + 366) < 48;
    if (c->r[5] != 0) { c->r[2] = 0; return; }
    ARG(0) = *B(f + 536);
    c->r[2] = ARG(0) == 0;
}

/* (fighter): 0 when its +386 is below zero; else 1 when its +251 is set or its +542 is clear. */
SFA_FUNC(088F7FD8, fighter_free_251_or_not_542_b) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    if ((int32_t)c->r[5] < 0) { c->r[2] = 0; return; }
    c->r[5] = (uint32_t)S8(f + 251);
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(f + 542);
        if (ARG(0) != 0) { c->r[2] = 0; return; }
    }
    c->r[2] = 1;
}

void f_08861848(Cpu *c);

SFA_FUNC(088FDB78, fighter_ready_536_48_b) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    if (c->r[5] != 0) { c->r[2] = 0; return; }
    c->r[5] = *B(f + 536);
    if (c->r[5] != 0) { c->r[2] = 0; return; }
    ARG(0) = (int32_t)S16(f + 366) < 48;
    c->r[2] = ARG(0) == 0;
}

/* (obj): its +7 one up and +82 = 12, then 0x088616EC on (obj, 1) (0x20 frame). */
SFA_FUNC(088FFD00, step_7_up_82_then_616ec) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1u;
    c->r[6] = 12;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *H(ARG(0) + 82) = 12;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 1;
    c->r[31] = 0x088FFD24u; f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* Ends of routines with the object in s0 (0x20 frame): its +7 one up, +73 cleared, +22 takes
   +132, then 0x08861848 on it. */
static void tail_7_up_keep_132(Cpu *c, uint32_t back) {
    ARG(0) = *B(c->r[16] + 7) + 1u;
    ARG(1) = (uint32_t)S16(c->r[16] + 132);
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 73) = 0;
    *H(c->r[16] + 22) = (uint16_t)ARG(1);
    ARG(0) = c->r[16];
    c->r[31] = back; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
SFA_FUNC(0890B9FC, tail_7_up_keep_132_a) { tail_7_up_keep_132(c, 0x0890BA1Cu); }
SFA_FUNC(08955638, tail_7_up_keep_132_b) { tail_7_up_keep_132(c, 0x08955658u); }

/* (obj): its owner's (+92) +656 cleared, then set to 11 when bit 0 of the byte at 0x08E7594B is
   set (a1 left 11 either way). */
SFA_FUNC(0891A234, owner_656_by_594b) {
    ARG(0) = *W(ARG(0) + 92);
    *B(ARG(0) + 656) = 0;
    c->r[5] = (uint32_t)S8(0x08E75910u + 59) & 1;
    int set = c->r[5] != 0;
    c->r[5] = 11;
    if (set) *B(ARG(0) + 656) = 11;
}

SFA_FUNC(08926618, fighter_ready_48_536_c) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    c->r[2] = 0;
    if (c->r[5] != 0) return;
    c->r[5] = (int32_t)S16(f + 366) < 48;
    if (c->r[5] != 0) return;
    ARG(0) = *B(f + 536);
    if (ARG(0) != 0) return;
    c->r[2] = 1;
}

/* (obj): its +7 becomes 8 when its owner's (+92) +100 is above zero; then 0x08861848 (0x20 frame). */
SFA_FUNC(08929FA4, step_8_if_owner_rising) {
    c->r[29] -= 0x20;
    c->r[5] = *W(*W(ARG(0) + 92) + 100);
    *W(c->r[29] + 16) = c->r[31];
    int up = (int32_t)c->r[5] > 0;
    c->r[5] = 8;
    if (up) *B(ARG(0) + 7) = 8;
    c->r[31] = 0x08929FC8u; f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): +7, +696 and +197 cleared, +196 = 1, then 0x0886163C on (fighter, 7) (0x20 frame). */
SFA_FUNC(0892E1F0, restart_then_6163c_7) {
    c->r[29] -= 0x20;
    c->r[5] = 1;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 196) = 1;
    *B(ARG(0) + 696) = 0;
    *B(ARG(0) + 197) = 0;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 7;
    c->r[31] = 0x0892E214u; f_0886163C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): +18 moves 26 the way its +11 faces (-26 when clear), +22 moves 34 on. */
SFA_FUNC(0892F2EC, obj_step_18_22) {
    c->r[6] = *B(ARG(0) + 11);
    c->r[5] = c->r[6] != 0 ? 0x1Au : 0xFFFFFFE6u;
    c->r[6] = (uint32_t)S16(ARG(0) + 18);
    c->r[7] = (uint32_t)S16(ARG(0) + 22);
    c->r[5] = c->r[6] + c->r[5];
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = c->r[7] + 0x22;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
}

/* (fighter): 1 when its +386 is not 1 and its +366 (unsigned) is at least 48, else 0. */
SFA_FUNC(089359AC, fighter_not_1_at_u48) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    c->r[2] = 1;
    if (c->r[5] != 1) {
        ARG(0) = (int32_t)(uint32_t)*H(f + 366) < 48;
        if (ARG(0) == 0) return;
    }
    c->r[2] = 0;
}

/* (fighter): 0 when its +386 is below zero; else 1 when its +251 is set, or whether its +254 is
   above zero. */
SFA_FUNC(089359E0, fighter_251_or_254_up) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    c->r[2] = 0;
    if ((int32_t)c->r[5] < 0) return;
    c->r[6] = (uint32_t)S8(f + 251);
    c->r[5] = 1;
    if (c->r[6] == 0) c->r[5] = (int32_t)S8(f + 254) > 0;
    c->r[2] = c->r[5];
}

/* (fighter): unless its +373 or +824 is set, +824 takes bits 7..9 of its +760 when any of bits
   4..9 is set. */
SFA_FUNC(0894C1E4, fighter_824_from_760) {
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    if (c->r[5] != 0) return;
    c->r[5] = *W(ARG(0) + 824);
    if (c->r[5] != 0) return;
    c->r[5] = *H(ARG(0) + 760);
    c->r[6] = c->r[5] & 0x3F0u;
    c->r[5] &= 0x380u;
    if (c->r[6] == 0) return;
    *W(ARG(0) + 824) = c->r[5];
}

/* (obj): its +7 one up and +1 = 1, then 0x088616EC on (obj, 0x32) (0x20 frame). */
SFA_FUNC(08957F94, step_7_up_1_then_616ec) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1u;
    c->r[6] = 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *B(ARG(0) + 1) = 1;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x32;
    c->r[31] = 0x08957FB8u; f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its +692 becomes 1 or 2, by bit 0 of 0x08821368's answer (0x10 frame, s0 at +0). */
SFA_FUNC(08957FF8, obj_692_from_21368) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0895800Cu; f_08821368(c);
    ARG(0) = (c->r[2] & 1) + 1u;
    *B(c->r[16] + 692) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29]); c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

SFA_FUNC(0896239C, tail_step_2_ca2c_b) { tail_step_ca2c_61674(c, 2, 1, 0x1E, 0x089623B0u); }
SFA_FUNC(08962404, tail_step_3_ca2c_b) { tail_step_ca2c_61674(c, 3, 2, 0x21, 0x08962418u); }

void f_0887684C(Cpu *c);

/* (fighter): 1 when its +386 is not below zero, its +366 is at least 48 and its +536 is clear. */
SFA_FUNC(08963564, fighter_free_48_536) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    c->r[2] = 0;
    if ((int32_t)c->r[5] < 0) return;
    c->r[5] = (int32_t)S16(f + 366) < 48;
    if (c->r[5] != 0) return;
    ARG(0) = *B(f + 536);
    if (ARG(0) != 0) return;
    c->r[2] = 1;
}

/* (fighter): its +7 one up and +696 = 1, then 0x088616EC on (fighter, 5) (0x20 frame). */
SFA_FUNC(0897C714, step_7_up_696_then_616ec) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1u;
    c->r[6] = 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *B(ARG(0) + 696) = 1;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 5;
    c->r[31] = 0x0897C738u; f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): when its +75 has bit 7, +11 takes +697 and 0x0886469C runs on it (0x20 frame). Two
   copies. */
static void turn_back_if_75(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 0x80;
    if (c->r[5] != 0) {
        c->r[6] = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 11) = (uint8_t)c->r[6];
        c->r[31] = back; f_0886469C(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(0897E108, turn_back_if_75_a) { turn_back_if_75(c, 0x0897E12Cu); }
SFA_FUNC(0897E354, turn_back_if_75_b) { turn_back_if_75(c, 0x0897E378u); }

SFA_FUNC(0897EDEC, restart_then_6163c_7_b) {
    c->r[29] -= 0x20;
    c->r[5] = 1;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 196) = 1;
    *B(ARG(0) + 197) = 0;
    *B(ARG(0) + 696) = 0;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 7;
    c->r[31] = 0x0897EE10u; f_0886163C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its +5 one up and its owner's (+88) +228 cleared, then 0x0887684C on (obj, 7) (0x20 frame). */
SFA_FUNC(08980814, obj_5_up_owner_228_then_684c) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = *W(ARG(0) + 88);
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    *W(c->r[6] + 228) = 0;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 7;
    c->r[31] = 0x08980838u; f_0887684C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): +4 cleared, +10 takes the signed byte its +3 (low five bits) picks at 0x08A929AC, +3 = 11. */
SFA_FUNC(08982494, obj_10_from_29ac) {
    c->r[5] = *B(ARG(0) + 3) & 0x1Fu;
    c->r[6] = 0x08A929ACu;
    *B(ARG(0) + 4) = 0;
    c->r[5] = (uint32_t)S8(c->r[5] + 0x08A929ACu);
    c->r[6] = 11;
    *B(ARG(0) + 10) = (uint8_t)c->r[5];
    *B(ARG(0) + 3) = 11;
}

/* (fighter): 1 when its +386 is clear, its +366 is at least 144 and its +0x33D is set, else 0 (a0
   left at +0x33C when it gets that far). */
SFA_FUNC(08984704, fighter_ready_144_33d) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    c->r[2] = 0;
    if (c->r[5] != 0) return;
    c->r[5] = (int32_t)S16(f + 366) < 144;
    ARG(0) = f + 0x33C;
    if (c->r[5] != 0) return;
    ARG(0) = (uint32_t)S8(f + 0x33D);
    if (ARG(0) == 0) return;
    c->r[2] = 1;
}

/* (obj): steps +4..+7 set to (1, 0, 7, 0), +236 = n, +235 = 1. Four copies with their own n. */
static void obj_steps_with(Cpu *c, uint32_t n) {
    gaddr o = ARG(0);
    *B(o + 4) = 1; *B(o + 5) = 0; *B(o + 6) = 7; *B(o + 7) = 0;
    c->r[5] = n; c->r[6] = 1;
    *B(o + 236) = (uint8_t)n;
    *B(o + 235) = 1;
}
SFA_FUNC(0898AEEC, obj_steps_with_4) { obj_steps_with(c, 4); }
SFA_FUNC(0898AF70, obj_steps_with_a) { obj_steps_with(c, 0xA); }
SFA_FUNC(0898AF9C, obj_steps_with_2) { obj_steps_with(c, 2); }
SFA_FUNC(0898AFC8, obj_steps_with_b) { obj_steps_with(c, 0xB); }

/* (fighter): 1 when its +600 is set, +386 is clear and +366 is at least 144, else 0. Two copies. */
static void fighter_600_ready_144(Cpu *c) {
    gaddr f = ARG(0);
    c->r[5] = *W(f + 600);
    c->r[2] = 0;
    if (c->r[5] == 0) return;
    c->r[5] = (uint32_t)S8(f + 386);
    if (c->r[5] != 0) return;
    ARG(0) = (int32_t)S16(f + 366) < 144;
    if (ARG(0) != 0) return;
    c->r[2] = 1;
}
SFA_FUNC(0898F24C, fighter_600_ready_144_a) { fighter_600_ready_144(c); }
SFA_FUNC(08994B54, fighter_600_ready_144_b) { fighter_600_ready_144(c); }

/* (obj): +9 = n, +12 cleared, then 0x0882196C on (obj, the word at 0x08A95D58 + off) (0x20 frame). */
static void set_9_then_1196c_from_5d58(Cpu *c, uint32_t n, uint32_t off, uint32_t back) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 9) = (uint8_t)n;
    *B(ARG(0) + 12) = 0;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(0x08A95D58u + off);
    c->r[31] = back; f_0882196C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(089932E0, set_9_1_then_1196c) { set_9_then_1196c_from_5d58(c, 1, 64, 0x08993304u); }
SFA_FUNC(08993310, set_9_2_then_1196c) { set_9_then_1196c_from_5d58(c, 2, 68, 0x08993334u); }

void f_08816FBC(Cpu *c);

/* (a, b): the pointer pair kept at 0x08AD9284 / 0x08AD928C and its copies at 0x08AD9288 /
   0x08AD9290 set to a and b, the half-word at 0x08AD9294 cleared; 0 returned. */
SFA_FUNC(08805FF8, pointers_9284_set) {
    c->r[6] = 0x08AE0000u;
    *W(0x08AD9284u) = ARG(0);
    *W(0x08AD928Cu) = ARG(1);
    *W(0x08AD9288u) = ARG(0);
    ARG(0) = 0x08AE0000u;
    *W(0x08AD9290u) = ARG(1);
    *H(0x08AD9294u) = 0;
    c->r[2] = 0;
}

/* (float *x, float *y): the record at 0x08AD9284's +2 and +4 (signed half-words) as floats; 0
   returned (f12, f13 left holding them). */
SFA_FUNC(088061A0, pointer_9284_xy) {
    c->r[6] = *W(0x08AD9284u);
    c->r[7] = (uint32_t)S16(c->r[6] + 2);
    c->r[6] = (uint32_t)S16(c->r[6] + 4);
    c->r[2] = 0;
    FSET(c, 12, (float)(int32_t)c->r[7]);
    FSET(c, 13, (float)(int32_t)c->r[6]);
    *W(ARG(0)) = c->f[12];
    *W(ARG(1)) = c->f[13];
}

/* The end of a routine with s0..s5 kept (0x30 frame): 0x08816FBC on (3, s1's +6), then 0xFFFFFF41
   (an error number) returned. */
SFA_FUNC(088170A8, tail_6fbc_error) {
    ARG(1) = (uint32_t)S8(c->r[17] + 6);
    ARG(0) = 3;
    c->r[31] = 0x088170B4u; f_08816FBC(c);
    c->r[2] = 0xFFFFFF41u;
    tail_s0_s5_frame30(c);
}

SFA_FUNC(0899B69C, fighter_ready_536_48_c) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    if (c->r[5] != 0) { c->r[2] = 0; return; }
    c->r[5] = *B(f + 536);
    if (c->r[5] != 0) { c->r[2] = 0; return; }
    ARG(0) = (int32_t)S16(f + 366) < 48;
    c->r[2] = ARG(0) == 0;
}
SFA_FUNC(089AB35C, fighter_ready_48_536_d) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    if (c->r[5] != 0) { c->r[2] = 0; return; }
    c->r[5] = (int32_t)S16(f + 366) < 48;
    if (c->r[5] != 0) { c->r[2] = 0; return; }
    ARG(0) = *B(f + 536);
    c->r[2] = ARG(0) == 0;
}
SFA_FUNC(089AB468, fighter_free_251_or_not_542_c) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    if ((int32_t)c->r[5] < 0) { c->r[2] = 0; return; }
    c->r[5] = (uint32_t)S8(f + 251);
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(f + 542);
        if (ARG(0) != 0) { c->r[2] = 0; return; }
    }
    c->r[2] = 1;
}

/* The end of a routine with s0, s1 kept (0x20 frame): s0's +7 = 7, then 0x08861674 (s0, 0x20). */
SFA_FUNC(0899E5F4, tail_step_7_then_61674) {
    *B(c->r[16] + 7) = 7;
    ARG(1) = 0x20; ARG(0) = c->r[16];
    c->r[31] = 0x0899E6A4u; f_08861674(c);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

SFA_FUNC(089B02A8, obj_692_from_21368_b) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089B02BCu; f_08821368(c);
    ARG(0) = (c->r[2] & 1) + 1u;
    *B(c->r[16] + 692) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29]); c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

/* Ends of routines with the object in s0 (0x20 frame; s1 kept too in the second): 0x088D2E04 twice,
   then its +77 cleared. */
SFA_FUNC(089B5F64, tail_2e04_twice_clear_77) {
    ARG(0) = c->r[16]; ARG(1) = 9;
    c->r[31] = 0x089B5F70u; f_088D2E04(c);
    ARG(0) = c->r[16]; ARG(1) = 0x13;
    c->r[31] = 0x089B5F7Cu; f_088D2E04(c);
    *B(c->r[16] + 77) = 0;
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
SFA_FUNC(089B71D8, tail_2e04_twice_clear_77_b) {
    ARG(0) = c->r[16]; ARG(1) = 0x15;
    c->r[31] = 0x089B71E4u; f_088D2E04(c);
    ARG(0) = c->r[16]; ARG(1) = 0x1E;
    c->r[31] = 0x089B71F0u; f_088D2E04(c);
    *B(c->r[16] + 77) = 0;
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* The end of a routine with the object in s0 (0x20 frame): +100 = -0x30000, then 0x088616EC (it,
   a0 + 0x15) and +262 = 1. */
SFA_FUNC(089C8344, tail_drop_then_616ec) {
    c->r[5] = 0xFFFD0000u;
    *W(c->r[16] + 100) = 0xFFFD0000u;
    ARG(1) = ARG(0) + 0x15; ARG(0) = c->r[16];
    c->r[31] = 0x089C8360u; f_088616EC(c);
    ARG(0) = 1;
    *B(c->r[16] + 262) = 1;
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its +5 one up, +121 cleared, +132 takes +22, then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D2A08, obj_5_up_keep_22_then_21aa8) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = (uint32_t)S16(ARG(0) + 22);
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    *B(ARG(0) + 121) = 0;
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 132) = (uint16_t)c->r[6];
    c->r[31] = 0x089D2A2Cu; f_08821AA8(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its +82 count one down; below zero, +5 and +22 are cleared. */
SFA_FUNC(089D49D8, count_82_down_reset) {
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1u;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    if ((int32_t)c->r[5] >= 0) return;
    *B(ARG(0) + 5) = 0;
    *H(ARG(0) + 22) = 0;
}

/* (obj): its step one up and +82 = its +73 - 1, then 0x089DA5DC (0x20 frame). */
SFA_FUNC(089D9E50, obj_next_step_82_from_73) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 4) + 1u;
    c->r[7] = (uint32_t)S8(ARG(0) + 73);
    *B(ARG(0) + 4) = (uint8_t)c->r[6];
    c->r[6] = c->r[7] - 1u;
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    c->r[31] = 0x089D9E74u; f_089DA5DC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj, out): out gets 1, the top four bits of the object's +66, and its +68 and +70. */
SFA_FUNC(089DFDC4, obj_pack_66_70) {
    gaddr o = ARG(0), out = ARG(1);
    c->r[6] = 1;
    *B(out) = 1;
    c->r[6] = (uint32_t)((int32_t)((uint32_t)S16(o + 66) & 0xF000u) >> 12);
    *B(out + 1) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)S16(o + 68);
    *H(out + 2) = (uint16_t)c->r[6];
    ARG(0) = (uint32_t)S16(o + 70);
    *H(out + 4) = (uint16_t)ARG(0);
}

/* A library routine that takes its arguments and does nothing with them: they are put in its 0x20
   frame (the first as a byte) and 0 is returned. */
SFA_FUNC(089E2794, lib_ignore_args) {
    gaddr sp = c->r[29] - 0x20;
    *B(sp + 4) = (uint8_t)ARG(1);
    *W(sp + 8) = ARG(2); *W(sp + 12) = ARG(3);
    *W(sp + 16) = c->r[8]; *W(sp + 20) = c->r[9]; *W(sp + 24) = c->r[10]; *W(sp + 28) = c->r[11];
    c->r[2] = 0;
}

void f_0881EBCC(Cpu *c); void f_0882D794(Cpu *c); void f_0882D82C(Cpu *c); void f_0882D8C4(Cpu *c);
void f_08848050(Cpu *c); void f_088215C4(Cpu *c); void f_0884D0B4(Cpu *c); void f_08863E1C(Cpu *c);

/* (n): 0x0881EBCC on (record, the records at 0x092E47D0 and 0x092E4C68, n) for the record at
   0x092E3EA0 (or 0x092E4338) (0x20 frame). */
static void ebcc_with(Cpu *c, gaddr first, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(3) = ARG(0);
    ARG(0) = first; ARG(1) = 0x092E47D0u;
    *W(c->r[29] + 16) = c->r[31];
    ARG(2) = 0x092E4C68u;
    c->r[31] = back; f_0881EBCC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(0881EA78, ebcc_3ea0) { ebcc_with(c, 0x092E3EA0u, 0x0881EAA0u); }
SFA_FUNC(0881EAAC, ebcc_4338) { ebcc_with(c, 0x092E4338u, 0x0881EAD4u); }

/* (obj): its +20 count one down; below zero its step (+8, a half-word) goes one up. */
SFA_FUNC(08827080, count_20_then_next_step) {
    c->r[5] = (uint32_t)S16(ARG(0) + 20) - 1u;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 20) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    if ((int32_t)c->r[5] >= 0) return;
    c->r[5] = *H(ARG(0) + 8) + 1u;
    *H(ARG(0) + 8) = (uint16_t)c->r[5];
}

/* The three lists at 0x09523CA8, +0x480 and +0x900 each set up by its own routine (0x20 frame, s0
   the first). */
SFA_FUNC(0882D684, lists_3ca8_reset) {
    c->r[29] -= 0x20;
    ARG(0) = 0x09520000u;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = 0x09523CA8u;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16];
    c->r[31] = 0x0882D6A0u; f_0882D794(c);
    ARG(0) = c->r[16] + 0x480;
    c->r[31] = 0x0882D6A8u; f_0882D82C(c);
    ARG(0) = c->r[16] + 0x900;
    c->r[31] = 0x0882D6B0u; f_0882D8C4(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (a0, a1, rec): the handler the table at 0x08A0F99C holds for the rec's +1, called (0x20 frame). */
SFA_FUNC(08835210, step_by_rec_1_f99c) {
    c->r[29] -= 0x20;
    c->r[8] = 0x08A0F99Cu;
    c->r[7] = *W(0x08A0F99Cu + *B(ARG(2) + 1) * 4u);
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = 0x08835238u; rt_call_indirect(c, c->r[7]);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* The end of a routine with the object in s0 (0x20 frame): when a0 is 4, 0x08848050 on it; then
   0x088215C4 on it when its +1 is set. */
SFA_FUNC(08847E48, tail_8050_then_end) {
    c->r[5] = 4;
    if (ARG(0) == 4) {
        ARG(0) = c->r[16];
        c->r[31] = 0x08847E5Cu; f_08848050(c);
    }
    ARG(0) = *B(c->r[16] + 1);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16];
        c->r[31] = 0x08847E70u; f_088215C4(c);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* Ends of routines with the object in s0 (0x20 frame): its +5 = 1 and 0x0884D0B4 (or +5 cleared and
   0x0882196C with the word at 0x08A14C30), then 0x088214E8 (it, 0x60). */
SFA_FUNC(0884CF60, tail_5_set_d0b4_then_214e8) {
    ARG(0) = 1;
    *B(c->r[16] + 5) = 1;
    ARG(0) = c->r[16];
    c->r[31] = 0x0884CF70u; f_0884D0B4(c);
    ARG(0) = c->r[16]; ARG(1) = 0x60;
    c->r[31] = 0x0884CFE0u; f_088214E8(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
SFA_FUNC(0884CFC0, tail_5_clear_1196c_then_214e8) {
    *B(c->r[16] + 5) = 0;
    ARG(1) = *W(0x08A14C30u);
    ARG(0) = c->r[16];
    c->r[31] = 0x0884CFD4u; f_0882196C(c);
    ARG(0) = c->r[16]; ARG(1) = 0x60;
    c->r[31] = 0x0884CFE0u; f_088214E8(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): when 0x08863E1C (fighter, 0) answers yes, its +7 becomes 2 (0x20 frame, s0 the fighter). */
SFA_FUNC(0885D304, step_2_if_63e1c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = 0;
    c->r[31] = 0x0885D31Cu; f_08863E1C(c);
    ARG(0) = 2;
    if (c->r[2] != 0) *B(c->r[16] + 7) = 2;
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (a0, fighter): the handler for the fighter's +255 (signed) from one of six tables at 0x08A22028 +
   0x1C n, called (0x20 frame; the handler left in a2, the table in a3). */
static void step_by_255(Cpu *c, gaddr table, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[7] = table;
    c->r[6] = *W(((uint32_t)S8(ARG(1) + 255) << 2) + table);
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = back; rt_call_indirect(c, c->r[6]);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(08874434, step_by_255_2028) { step_by_255(c, 0x08A22028u, 0x0887445Cu); }
SFA_FUNC(08874468, step_by_255_2044) { step_by_255(c, 0x08A22044u, 0x08874490u); }
SFA_FUNC(0887449C, step_by_255_2060) { step_by_255(c, 0x08A22060u, 0x088744C4u); }
SFA_FUNC(088744D0, step_by_255_207c) { step_by_255(c, 0x08A2207Cu, 0x088744F8u); }
SFA_FUNC(08874504, step_by_255_2098) { step_by_255(c, 0x08A22098u, 0x0887452Cu); }
SFA_FUNC(08874538, step_by_255_20b4) { step_by_255(c, 0x08A220B4u, 0x08874560u); }

/* (obj): its +9 cleared, 0x0887D9D0, its +96 takes +16, then 0x0887D990 (0x20 frame, s0 the object). */
SFA_FUNC(0887D7C0, clear_9_d9d0_keep_16_d990) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    *B(c->r[16] + 9) = 0;
    c->r[31] = 0x0887D7D8u; f_0887D9D0(c);
    c->r[5] = *W(c->r[16] + 16);
    ARG(0) = c->r[16];
    *W(c->r[16] + 96) = c->r[5];
    c->r[31] = 0x0887D7E8u; f_0887D990(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

void f_088219B0(Cpu *c); void f_0882EACC(Cpu *c); void f_08823BEC(Cpu *c); void f_0880A39C(Cpu *c);
void f_088D3724(Cpu *c); void f_088EB790(Cpu *c);

/* (obj): its step one up when its +75 is below zero, then 0x088219B0 (0x20 frame). */
SFA_FUNC(08882358, next_step_if_75_then_219b0) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(ARG(0) + 4) + 1u;
        *B(ARG(0) + 4) = (uint8_t)c->r[5];
    }
    c->r[31] = 0x08882380u; f_088219B0(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* The end of a routine with s0..s2 kept (0x20 frame): 0x0882EACC (s0, s1), s0's +41 cleared,
   0x08823BEC (s0, s1), then 0x08821F9C. */
SFA_FUNC(088A20F8, tail_eacc_3bec_1f9c) {
    ARG(0) = c->r[16]; ARG(1) = c->r[17];
    c->r[31] = 0x088A2104u; f_0882EACC(c);
    *B(c->r[16] + 41) = 0;
    ARG(0) = c->r[16]; ARG(1) = c->r[17];
    c->r[31] = 0x088A2114u; f_08823BEC(c);
    c->r[31] = 0x088A211Cu; f_08821F9C(c);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (rec): the choice kept at 0x08A05894 is forgotten (-1) when it is the rec's +7 + 2 * its +8. */
SFA_FUNC(088CCEBC, forget_choice_5894) {
    c->r[6] = 0x08A00000u;
    c->r[5] = *W(0x08A05894u);
    if ((int32_t)c->r[5] < 0) return;
    c->r[7] = (uint32_t)S8(ARG(0) + 8) << 1;
    ARG(0) = (uint32_t)S8(ARG(0) + 7) + c->r[7];
    int same = c->r[5] == ARG(0);
    ARG(0) = 0xFFFFFFFFu;
    if (same) *W(0x08A05894u) = 0xFFFFFFFFu;
}

/* 0x0880AA74 and 0x0880A39C, then the half-word at 0x08E75912 one up (0x10 frame, the return
   address at +0). */
SFA_FUNC(088CD0E8, fade_fill_then_count_5912) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[31];
    c->r[31] = 0x088CD0F8u; f_0880AA74(c);
    c->r[31] = 0x088CD100u; f_0880A39C(c);
    ARG(0) = 0x08E75910u;
    c->r[5] = *H(0x08E75910u + 2) + 1u;
    *H(0x08E75910u + 2) = (uint16_t)c->r[5];
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (a0, x, y): 0x088D3724 on (a0, x and y as signed half-words, kind, alpha, 0) (0x30 frame). */
static void d3724_with(Cpu *c, uint32_t kind, uint32_t alpha, uint32_t back) {
    c->r[29] -= 0x30;
    ARG(1) = (uint32_t)(int16_t)ARG(1);
    ARG(2) = (uint32_t)(int16_t)ARG(2);
    ARG(3) = kind; c->r[8] = alpha;
    *W(c->r[29] + 32) = c->r[31];
    c->r[9] = 0;
    c->r[31] = back; f_088D3724(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}
SFA_FUNC(088D38C4, d3724_2_ff) { d3724_with(c, 2, 0xFF, 0x088D38ECu); }
SFA_FUNC(088D38F8, d3724_6_ff) { d3724_with(c, 6, 0xFF, 0x088D3920u); }
SFA_FUNC(088D392C, d3724_b_ff) { d3724_with(c, 0xB, 0xFF, 0x088D3954u); }
SFA_FUNC(088D399C, d3724_6_0) { d3724_with(c, 6, 0, 0x088D39C4u); }
SFA_FUNC(088D3A30, d3724_e_0) { d3724_with(c, 0xE, 0, 0x088D3A58u); }

/* Whether the byte at 0x095239AB is 2 or 4. Two copies. */
static void state_39ab_2_or_4(Cpu *c) {
    ARG(0) = *B(0x09523980u + 43);
    c->r[5] = 2; c->r[2] = 0;
    if (ARG(0) != 2) {
        c->r[5] = 4;
        if (ARG(0) != 4) return;
    }
    c->r[2] = 1;
}
SFA_FUNC(088D59F4, state_39ab_2_or_4_a) { state_39ab_2_or_4(c); }
SFA_FUNC(088D5A24, state_39ab_2_or_4_b) { state_39ab_2_or_4(c); }

/* (obj): its +129 becomes 1 when 0x088EB790 (0) answers no (0x20 frame, s0 the object). */
SFA_FUNC(088EB898, mark_129_unless_eb790) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 0;
    c->r[31] = 0x088EB8B0u; f_088EB790(c);
    ARG(0) = 1;
    if (c->r[2] == 0) *B(c->r[16] + 129) = 1;
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): unless its +77 is set, +7 = 3 and +73 = 1; then 0x08861848 (0x20 frame). */
SFA_FUNC(088F525C, step_3_unless_77_then_61848) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    int held = c->r[5] != 0;
    c->r[5] = 3;
    if (!held) {
        c->r[6] = 1;
        *B(ARG(0) + 7) = 3;
        *B(ARG(0) + 73) = 1;
    }
    c->r[31] = 0x088F5284u; f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): moved on both axes, x by +96 and y by +100, which then grows by +108 (the new +100 left in
   v0). */
SFA_FUNC(088F58B4, obj_move_xy_fall) {
    gaddr o = ARG(0);
    c->r[6] = *W(o + 96);
    c->r[7] = *W(o + 20);
    c->r[5] = *W(o + 16) + c->r[6];
    c->r[2] = *W(o + 100);
    *W(o + 16) = c->r[5];
    c->r[5] = *W(o + 108);
    c->r[6] = c->r[7] + c->r[2];
    *W(o + 20) = c->r[6];
    c->r[2] += c->r[5];
    *W(o + 100) = c->r[2];
}

/* (fighter): its +7 one up unless its +77 is set; then 0x08861848 (0x20 frame). */
SFA_FUNC(088FCEE8, step_7_up_unless_77_then_61848) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
    }
    c->r[31] = 0x088FCF10u; f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848 when its +373 is clear and its +760 has any of bits 4..6 (0x20 frame). */
SFA_FUNC(08908B44, call_61848_on_760_70) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = *H(ARG(0) + 760) & 0x70u;
        if (c->r[5] != 0) { c->r[31] = 0x08908B70u; f_08861848(c); }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

void f_0891B994(Cpu *c); void f_08876998(Cpu *c); void f_0893B460(Cpu *c);

/* (obj): its +7 one up, then speeds: +96 = 0x20000, +100 = 0x78000, +104 = 0, +108 = -0x6000. */
SFA_FUNC(0890AD18, obj_launch) {
    gaddr o = ARG(0);
    c->r[6] = 0x20000;
    *B(o + 7) = (uint8_t)(*B(o + 7) + 1u);
    *W(o + 96) = 0x20000;
    *W(o + 100) = 0x78000;
    c->r[5] = 0xFFFFA000u;
    *W(o + 104) = 0;
    *W(o + 108) = 0xFFFFA000u;
}

/* (fighter): by its +75: below zero (landed), the bytes at `a` and `b` (when given) cleared and
   0x0886469C; otherwise 0x08861848 (0x20 frame). */
static void land_or_go(Cpu *c, uint32_t a, uint32_t b, uint32_t back_land, uint32_t back_go) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        if (a) *B(ARG(0) + a) = 0;
        if (b) *B(ARG(0) + b) = 0;
        c->r[31] = back_land; f_0886469C(c);
    } else {
        c->r[31] = back_go; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(0891A1F8, land_or_go_235_7) { land_or_go(c, 235, 7, 0x0891A228u, 0x0891A214u); }
SFA_FUNC(08922CB0, land_or_go_235) { land_or_go(c, 235, 0, 0x08922CCCu, 0x08922CE0u); }
SFA_FUNC(08934A8C, land_or_go_73) { land_or_go(c, 73, 0, 0x08934ABCu, 0x08934AA8u); }
SFA_FUNC(08938040, land_or_go_262) { land_or_go(c, 262, 0, 0x0893805Cu, 0x08938070u); }

/* (fighter): its +7 one up, then 0x0891B994 and 0x08861848 on it (0x20 frame, s0 the fighter). */
SFA_FUNC(0891A470, step_up_b994_61848) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7) + 1u;
    *W(c->r[29] + 20) = c->r[31];
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[31] = 0x0891A490u; f_0891B994(c);
    ARG(0) = c->r[16];
    c->r[31] = 0x0891A498u; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its step one up when its +75 is below zero, then 0x08821AA8 (0x20 frame). */
SFA_FUNC(0891E600, next_step_if_75_then_21aa8) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(ARG(0) + 4) + 1u;
        *B(ARG(0) + 4) = (uint8_t)c->r[5];
    }
    c->r[31] = 0x0891E628u; f_08821AA8(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +128 takes the word its +346 picks from the table at 0x08A66EE0, then 0x08876998
   (0x20 frame). */
SFA_FUNC(08923F3C, fighter_128_from_6ee0) {
    c->r[29] -= 0x20;
    c->r[6] = 0x08A66EE0u;
    c->r[5] = *W(((uint32_t)S8(ARG(0) + 346) << 2) + 0x08A66EE0u);
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 128) = c->r[5];
    c->r[31] = 0x08923F64u; f_08876998(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): anything holding it: the round state's (0x092E1228) +13 and +7, the byte 0x08E75936 and
   its own +824, or-ed together. */
SFA_FUNC(0892CD1C, fighter_any_hold) {
    c->r[6] = (uint32_t)S8(0x092E1228u + 13);
    c->r[7] = (uint32_t)S8(0x08E75910u + 38);
    c->r[5] = (uint32_t)S8(0x092E1228u + 7);
    c->r[6] |= c->r[7];
    c->r[2] = *W(ARG(0) + 824);
    ARG(0) = c->r[6] | c->r[5];
    c->r[2] |= ARG(0);
}

/* (fighter): +7 and +696 cleared, +196 = 1, +197 = 2, then 0x0886163C on (fighter, 4) (0x20 frame). */
SFA_FUNC(0892E220, restart_2_then_6163c_4) {
    c->r[29] -= 0x20;
    c->r[5] = 1;
    *B(ARG(0) + 7) = 0;
    c->r[6] = 2;
    *B(ARG(0) + 196) = 1;
    *B(ARG(0) + 197) = 2;
    *B(ARG(0) + 696) = 0;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 4;
    c->r[31] = 0x0892E248u; f_0886163C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): moved on both axes (x by +96, y by +100), +100 then grows by +108. */
SFA_FUNC(08932B24, obj_move_xy) {
    gaddr o = ARG(0);
    c->r[6] = *W(o + 96);
    c->r[7] = *W(o + 20);
    c->r[5] = *W(o + 16) + c->r[6];
    c->r[6] = *W(o + 100);
    *W(o + 16) = c->r[5];
    c->r[5] = *W(o + 108);
    c->r[7] += c->r[6];
    *W(o + 20) = c->r[7];
    c->r[5] = c->r[6] + c->r[5];
    *W(o + 100) = c->r[5];
}

/* (fighter): when its +77 is 2: its +7 one up, +77 cleared, +656 = 0x17. */
SFA_FUNC(089340D8, fighter_77_done) {
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 2;
    if (c->r[5] != 2) return;
    c->r[5] = *B(ARG(0) + 7) + 1u;
    c->r[6] = 0x17;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *B(ARG(0) + 77) = 0;
    *B(ARG(0) + 656) = 0x17;
}

SFA_FUNC(08935940, fighter_free_251_or_not_542_d) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    if ((int32_t)c->r[5] < 0) { c->r[2] = 0; return; }
    c->r[5] = (uint32_t)S8(f + 251);
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(f + 542);
        if (ARG(0) != 0) { c->r[2] = 0; return; }
    }
    c->r[2] = 1;
}

/* (obj): +14 from its owner's (+88) +14, +83 = 0x28, then 0x0893B460 (0x20 frame; a2 left at
   obj + 0x52). */
SFA_FUNC(0893AB54, obj_14_from_owner_then_b460) {
    c->r[29] -= 0x20;
    c->r[5] = *B(*W(ARG(0) + 88) + 14);
    c->r[6] = ARG(0) + 0x52;
    *B(ARG(0) + 14) = (uint8_t)c->r[5];
    c->r[7] = 0x28;
    c->r[5] = c->r[6] + 1;
    *W(c->r[29] + 16) = c->r[31];
    *B(c->r[5]) = 0x28;
    c->r[31] = 0x0893AB7Cu; f_0893B460(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +7 one up when its +77 is set, then 0x08861848 (0x20 frame). */
SFA_FUNC(0893C748, step_7_up_if_77_then_61848) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
    }
    c->r[31] = 0x0893C770u; f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 1 when its +386 is clear, its +366 (unsigned) at least 48 and its +536 clear. */
SFA_FUNC(0893DC44, fighter_ready_u48_536) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    if (c->r[5] != 0) { c->r[2] = 0; return; }
    c->r[5] = (int32_t)(uint32_t)*H(f + 366) < 48;
    if (c->r[5] != 0) { c->r[2] = 0; return; }
    ARG(0) = *B(f + 536);
    c->r[2] = ARG(0) == 0;
}

void f_0887DF88(Cpu *c); void f_08970B68(Cpu *c); void f_08970C08(Cpu *c);

/* (obj): the 16 words from +0x350 and the two at +0x3B0 cleared (a0 left at +0x3B4, a1 = 16, a2 past
   the 16, a3 = 0). */
SFA_FUNC(089406EC, clear_16_words_and_3b0) {
    gaddr o = ARG(0), p = o + 0x350;
    for (int i = 0; i < 16; i++, p += 4) *W(p) = 0;
    ARG(1) = 16; ARG(2) = p; ARG(3) = 0;
    *W(o + 0x3B0) = 0;
    *W(o + 0x3B4) = 0;
    ARG(0) = o + 0x3B4;
}

/* (fighter): when its +77 is set, +7 = 5 and +73 = 1; then 0x08861848 (0x20 frame). */
SFA_FUNC(08946D84, step_5_if_77_then_61848) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    int set = c->r[5] != 0;
    c->r[5] = 5;
    if (set) {
        c->r[6] = 1;
        *B(ARG(0) + 7) = 5;
        *B(ARG(0) + 73) = 1;
    }
    c->r[31] = 0x08946DACu; f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): landed (+75 below zero), its +7 becomes 3; otherwise 0x08861848 (0x20 frame). */
SFA_FUNC(08947088, landed_step_3_or_go) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int air = (int32_t)c->r[5] >= 0;
    c->r[5] = 3;
    if (air) { c->r[31] = 0x089470B4u; f_08861848(c); }
    else *B(ARG(0) + 7) = 3;
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848, then, once landed (+75 below zero), 0x0886469C or 0x08864740 (0x20 frame,
   s0 the fighter). */
static void go_then_if_landed(Cpu *c, GuestFn landed, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = back; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = back + 20; landed(c); }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
SFA_FUNC(08947B70, go_then_469c_a) { go_then_if_landed(c, f_0886469C, 0x08947B84u); }
SFA_FUNC(0896BE28, go_then_469c_b) { go_then_if_landed(c, f_0886469C, 0x0896BE3Cu); }
SFA_FUNC(08961078, go_then_4740) { go_then_if_landed(c, f_08864740, 0x0896108Cu); }

/* (obj): +13 and +12 cleared, +9 = 1, +86 = 5, then 0x0887DF88 on (obj, 0x15) (0x20 frame). */
SFA_FUNC(089482F4, obj_reset_then_df88_15) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 13) = 0;
    c->r[5] = 1;
    *B(ARG(0) + 12) = 0;
    c->r[6] = 5;
    *B(ARG(0) + 9) = 1;
    *H(ARG(0) + 86) = 5;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x15;
    c->r[31] = 0x0894831Cu; f_0887DF88(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj, n): its +78 = n, then 0x0882196C on (obj, word n of the table at 0x08A74988) (0x20 frame). */
SFA_FUNC(08948690, obj_78_then_1196c) {
    c->r[29] -= 0x20;
    c->r[6] = (ARG(1) & 0xFF) << 2;
    *B(ARG(0) + 78) = (uint8_t)ARG(1);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(c->r[6] + 0x08A74988u);
    c->r[31] = 0x089486B8u; f_0882196C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* The half-word that the low four bits of 0x08821368's answer pick at 0x08A79374 (0x10 frame). */
SFA_FUNC(0894C268, pick_9374) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[31];
    c->r[31] = 0x0894C278u; f_08821368(c);
    c->r[5] = 0x08A79374u;
    ARG(0) = (c->r[2] & 0xF) * 2u + 0x08A79374u;
    c->r[2] = *H(ARG(0));
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (fighter): 0x0886469C when its +696 is clear, else 0x08864740 (0x20 frame). */
SFA_FUNC(0894CC08, by_696) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 696);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) { c->r[31] = 0x0894CC24u; f_0886469C(c); }
    else { c->r[31] = 0x0894CC38u; f_08864740(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj, fighter): placed on the fighter: +18 its +18, +22 its +22 plus the height its +338 picks at
   0x08A793DC. */
SFA_FUNC(0894D070, obj_on_fighter_93dc) {
    c->r[6] = (uint32_t)S16(ARG(1) + 18);
    c->r[7] = 0x08A793DCu;
    *H(ARG(0) + 18) = (uint16_t)c->r[6];
    c->r[6] = (uint32_t)S8(ARG(1) + 338) * 2u + 0x08A793DCu;
    ARG(1) = (uint32_t)S16(ARG(1) + 22);
    c->r[6] = (uint32_t)S16(c->r[6]);
    ARG(1) += c->r[6];
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
}

SFA_FUNC(08954954, obj_launch_b) {
    gaddr o = ARG(0);
    c->r[6] = 0x20000;
    *B(o + 7) = (uint8_t)(*B(o + 7) + 1u);
    *W(o + 96) = 0x20000;
    *W(o + 100) = 0x78000;
    c->r[5] = 0xFFFFA000u;
    *W(o + 104) = 0;
    *W(o + 108) = 0xFFFFA000u;
}

/* (fighter): its +7 one up unless its +77 is below zero, then 0x08861848 (0x20 frame). */
SFA_FUNC(08968558, step_7_up_unless_77_neg) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] >= 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
    }
    c->r[31] = 0x08968580u; f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(0896A1E8, land_or_go_282) { land_or_go(c, 282, 0, 0x0896A218u, 0x0896A204u); }

/* (obj): 0x08970B68 while its +5 is clear, else 0x08970C08 (0x20 frame). */
SFA_FUNC(08970B2C, by_5) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 5);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) { c->r[31] = 0x08970B48u; f_08970B68(c); }
    else { c->r[31] = 0x08970B5Cu; f_08970C08(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): unless its +373 is set, when its +760 has any of bits 4..9, +193 becomes 1 if any of
   bits 7..9 is among them, else 0. */
SFA_FUNC(0897536C, fighter_193_from_760) {
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    if (c->r[5] != 0) return;
    c->r[5] = *H(ARG(0) + 760);
    c->r[6] = c->r[5] & 0x3F0u;
    c->r[5] &= 0x380u;
    if (c->r[6] == 0) return;
    int high = c->r[5] != 0;
    c->r[5] = 1;
    *B(ARG(0) + 193) = high ? 1 : 0;
}

void f_0886DEC8(Cpu *c);

/* (obj): +16 moved by +96 the way its +11 faces (by ~+96, that is -1 - +96, when clear), then +96
   grows by +104. */
SFA_FUNC(0897FD20, obj_move_x_facing) {
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = *B(ARG(0) + 11);
    c->r[5] = c->r[7] == 0 ? ~c->r[6] : c->r[6];
    c->r[7] = *W(ARG(0) + 16);
    c->r[8] = *W(ARG(0) + 104);
    c->r[5] = c->r[7] + c->r[5];
    *W(ARG(0) + 16) = c->r[5];
    c->r[5] = c->r[6] + c->r[8];
    *W(ARG(0) + 96) = c->r[5];
}

/* (a0, rec): the rec's +44 and +48 cleared where they hold a0, then 0x0882324C (0x20 frame). */
SFA_FUNC(08981D60, forget_44_48) {
    c->r[29] -= 0x20;
    c->r[6] = *W(ARG(1) + 44);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == ARG(0)) *W(ARG(1) + 44) = 0;
    c->r[6] = *W(ARG(1) + 48);
    if (c->r[6] == ARG(0)) *W(ARG(1) + 48) = 0;
    c->r[31] = 0x08981D88u; f_0882324C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(08985D98, step_7_up_unless_77_then_61848_b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
    }
    c->r[31] = 0x08985DC0u; f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(089A6ADC, step_7_up_unless_77_then_61848_c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
    }
    c->r[31] = 0x089A6B04u; f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): landed (+75 below zero), its +237 and +7 cleared; otherwise 0x08861848 (0x20 frame). */
SFA_FUNC(08985F4C, landed_clear_237_7_or_go) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        *B(ARG(0) + 237) = 0;
        *B(ARG(0) + 7) = 0;
    } else {
        c->r[31] = 0x08985F68u; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +7 one up, +235 cleared, +262 = 1, then 0x088616EC on (fighter, 0x39) (0x20 frame). */
SFA_FUNC(08986BD0, step_up_262_then_616ec) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[6] = 1;
    *B(ARG(0) + 235) = 0;
    *B(ARG(0) + 262) = 1;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x39;
    c->r[31] = 0x08986BF8u; f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x0886DEC8 when its +76 is set, else 0x0886DDCC (0x20 frame). Two copies. */
static void by_76(Cpu *c, uint32_t back_set, uint32_t back_clear) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = back_set; f_0886DEC8(c); }
    else { c->r[31] = back_clear; f_0886DDCC(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(089874A4, by_76_a) { by_76(c, 0x089874C0u, 0x089874D4u); }
SFA_FUNC(0898C690, by_76_b) { by_76(c, 0x0898C6ACu, 0x0898C6C0u); }

/* (obj): +9 = 1, +82 = 0x40, then 0x0882196C on (obj, the word at `word`) (0x20 frame). */
static void set_9_82_then_1196c(Cpu *c, gaddr word, uint32_t back) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 9) = 1;
    c->r[6] = 0x40;
    *H(ARG(0) + 82) = 0x40;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(word);
    c->r[31] = back; f_0882196C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(089933D4, set_9_82_then_1196c_a) { set_9_82_then_1196c(c, 0x08A95D60u, 0x089933FCu); }
SFA_FUNC(08999698, set_9_82_then_1196c_b) { set_9_82_then_1196c(c, 0x08A96FA0u, 0x089996C0u); }

/* The end of a routine (0x20 frame): a1's +78 = a2, then 0x0882196C on (a1, the word its +78 picks
   at 0x08A98E78). */
SFA_FUNC(0899D104, tail_78_then_1196c) {
    *B(ARG(1) + 78) = (uint8_t)ARG(2);
    ARG(0) = ((uint32_t)S8(ARG(1) + 78) << 2) + 0x08A98E78u;
    c->r[6] = *W(ARG(0));
    ARG(0) = ARG(1); ARG(1) = c->r[6];
    c->r[31] = 0x0899D12Cu; f_0882196C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* The end of a routine with the object in s0 (0x20 frame): its +7 one up, then 0x088616EC on (it,
   4 * its +96 + 0x15, as a half-word). */
SFA_FUNC(089A3FD0, tail_step_up_616ec_by_96) {
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = *W(c->r[16] + 96) << 2;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(1) = (c->r[5] + 0x15) & 0xFFFF;
    ARG(0) = c->r[16];
    c->r[31] = 0x089A3FF4u; f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): unless its +77 is set, +7 = 2 and +73 = 1; then 0x08861848 (0x20 frame). */
SFA_FUNC(089AB5B4, step_2_unless_77_then_61848) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    int held = c->r[5] != 0;
    c->r[5] = 2;
    if (!held) {
        c->r[6] = 1;
        *B(ARG(0) + 7) = 2;
        *B(ARG(0) + 73) = 1;
    }
    c->r[31] = 0x089AB5DCu; f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): +7 = step, +235 = 1, then 0x088616EC on (fighter, its +194 + base) (0x20 frame). */
static void step_then_616ec_by_194(Cpu *c, uint32_t step, uint32_t base, uint32_t back) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 7) = (uint8_t)step;
    c->r[5] = (uint32_t)S8(ARG(0) + 194) + base;
    c->r[6] = 1;
    *B(ARG(0) + 235) = 1;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = c->r[5] & 0xFFFF;
    c->r[31] = back; f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(089ADC84, step_11_then_616ec_194) { step_then_616ec_by_194(c, 0x11, 0x3F, 0x089ADCACu); }
SFA_FUNC(089ADE7C, step_9_then_616ec_194) { step_then_616ec_by_194(c, 9, 0x37, 0x089ADEA4u); }

/* The end of a routine with s0, s1 kept (0x20 frame): 0x088D3A64 on (s0, 4 when its +508 is below
   66, else 5). */
SFA_FUNC(089B4D44, tail_3a64_by_508) {
    c->r[5] = (int32_t)S16(c->r[16] + 508) < 66;
    ARG(1) = c->r[5] != 0 ? 4 : 5;
    ARG(0) = c->r[16];
    c->r[31] = 0x089B4D64u; f_088D3A64(c);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

void f_088D36D0(Cpu *c); void f_088D2DBC(Cpu *c); void f_088D3960(Cpu *c); void f_088D3EC0(Cpu *c);
void f_089CAC7C(Cpu *c);

/* Ends of routines with s0, s1 kept (0x20 frame): 0x088D3A64 on (s0, near or far by its +508). */
static void tail_3a64_by_508_below(Cpu *c, int32_t below, uint32_t near, uint32_t far, uint32_t back) {
    c->r[5] = (int32_t)S16(c->r[16] + 508) < below;
    ARG(1) = c->r[5] != 0 ? near : far;
    ARG(0) = c->r[16];
    c->r[31] = back; f_088D3A64(c);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}
SFA_FUNC(089B4E78, tail_3a64_by_508_70) { tail_3a64_by_508_below(c, 70, 0xA, 0xB, 0x089B4E98u); }
SFA_FUNC(089B88A0, tail_3a64_by_508_58a) { tail_3a64_by_508_below(c, 58, 4, 5, 0x089B88C0u); }
SFA_FUNC(089BFB48, tail_3a64_by_508_58b) { tail_3a64_by_508_below(c, 58, 4, 5, 0x089BFB68u); }

/* Ends of routines with s0, s1 kept (0x20 frame): s0's +73 cleared, 0x088D36D0 and 0x088D2DBC (in
   either order), 0x088D3960 (s0, 0, 0), then 0x0886469C. */
static void tail_land_reset(Cpu *c, GuestFn first, GuestFn second, uint32_t back) {
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16]; c->r[31] = back; first(c);
    ARG(0) = c->r[16]; c->r[31] = back + 8; second(c);
    ARG(0) = c->r[16]; ARG(1) = 0; ARG(2) = 0;
    c->r[31] = back + 24; f_088D3960(c);
    ARG(0) = c->r[16]; c->r[31] = back + 32; f_0886469C(c);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}
SFA_FUNC(089BAC38, tail_land_reset_a) { tail_land_reset(c, f_088D36D0, f_088D2DBC, 0x089BAC44u); }
SFA_FUNC(089BBEC0, tail_land_reset_b) { tail_land_reset(c, f_088D2DBC, f_088D36D0, 0x089BBECCu); }

/* (obj): 0x088D3EC0, then 0x0886469C once landed (+75 below zero) (0x20 frame, s0 the object). */
static void d3ec0_then_if_landed(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = back; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = back + 20; f_0886469C(c); }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
SFA_FUNC(089BB334, d3ec0_then_469c_a) { d3ec0_then_if_landed(c, 0x089BB348u); }
SFA_FUNC(089C28A4, d3ec0_then_469c_b) { d3ec0_then_if_landed(c, 0x089C28B8u); }
SFA_FUNC(089C92F0, d3ec0_then_469c_c) { d3ec0_then_if_landed(c, 0x089C9304u); }

/* The end of a routine with the object in s0 (0x20 frame): 0x088616EC (it, 0x15), then +644 = 2,
   +262 = 1, +82 = -1. */
SFA_FUNC(089C1B74, tail_616ec_15_flags) {
    ARG(0) = c->r[16]; ARG(1) = 0x15;
    c->r[31] = 0x089C1B80u; f_088616EC(c);
    *B(c->r[16] + 644) = 2;
    ARG(0) = 1; ARG(1) = 0xFFFFFFFFu;
    *B(c->r[16] + 262) = 1;
    *H(c->r[16] + 82) = 0xFFFF;
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* Ends of routines with the object in s0 (0x20 frame): 0x088D3A64 (it, a), then, when the low bits
   (mask) of 0x08821368's answer are all clear, 0x088D2E04 (it, b). */
static void tail_3a64_maybe_2e04(Cpu *c, uint32_t a, uint32_t mask, uint32_t b, uint32_t back) {
    ARG(0) = c->r[16]; ARG(1) = a;
    c->r[31] = back; f_088D3A64(c);
    c->r[31] = back + 8; f_08821368(c);
    ARG(0) = c->r[2] & mask;
    int skip = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!skip) { ARG(1) = b; c->r[31] = back + 28; f_088D2E04(c); }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
SFA_FUNC(089C6A04, tail_3a64_c_maybe_2e04) { tail_3a64_maybe_2e04(c, 0xC, 3, 0xA, 0x089C6A10u); }
SFA_FUNC(089C6B10, tail_3a64_f_maybe_2e04) { tail_3a64_maybe_2e04(c, 0xF, 1, 0x18, 0x089C6B1Cu); }
SFA_FUNC(089CA820, tail_3a64_12_maybe_2e04) { tail_3a64_maybe_2e04(c, 0x12, 3, 0xA, 0x089CA82Cu); }
SFA_FUNC(089CA8E0, tail_3a64_15_maybe_2e04) { tail_3a64_maybe_2e04(c, 0x15, 3, 0x18, 0x089CA8ECu); }
SFA_FUNC(089CA9A8, tail_3a64_18_maybe_2e04) { tail_3a64_maybe_2e04(c, 0x18, 3, 0x8, 0x089CA9B4u); }
SFA_FUNC(089CAA68, tail_3a64_1b_maybe_2e04) { tail_3a64_maybe_2e04(c, 0x1B, 3, 0x18, 0x089CAA74u); }

/* (obj): its +824 count one down; when it runs out, it starts again at 6 and 0x089CAC7C runs on
   (obj, 1) (0x20 frame). */
SFA_FUNC(089CA098, count_824_then_cac7c) {
    c->r[29] -= 0x20;
    c->r[6] = *W(ARG(0) + 824) - 1u;
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 824) = c->r[6];
    if ((int32_t)c->r[6] <= 0) {
        c->r[5] = 6;
        *W(ARG(0) + 824) = 6;
        ARG(1) = 1;
        c->r[31] = 0x089CA0C0u; f_089CAC7C(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

void f_0881E8B0(Cpu *c); void f_08821F58(Cpu *c);

/* (float *x, float *y): the record at 0x08AD928C gets them, cut to whole numbers, at +2 and +4; 0
   returned (as 088061A0 the other way). */
SFA_FUNC(088061D0, pointer_928c_set_xy) {
    c->f[12] = *W(ARG(0));
    ARG(0) = 0x08AE0000u;
    c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 12));
    c->r[6] = *W(0x08AD928Cu);
    c->r[2] = 0;
    c->r[7] = c->f[12];
    *H(c->r[6] + 2) = (uint16_t)c->r[7];
    c->f[13] = *W(ARG(1));
    ARG(0) = *W(0x08AD928Cu);
    c->f[13] = (uint32_t)CVT_TRUNC(c, FS(c, 13));
    ARG(1) = c->f[13];
    *H(ARG(0) + 4) = (uint16_t)ARG(1);
}

/* (a, b): 0x0881E8B0 on (record, the records at 0x092E47D0 and 0x092E4C68, a, b) for the record at
   0x092E3EA0 (or 0x092E4338) (0x30 frame). */
static void e8b0_with(Cpu *c, gaddr first, uint32_t back) {
    c->r[29] -= 0x30;
    c->r[8] = ARG(1); ARG(3) = ARG(0);
    ARG(0) = first; ARG(1) = 0x092E47D0u;
    *W(c->r[29] + 32) = c->r[31];
    ARG(2) = 0x092E4C68u;
    c->r[31] = back; f_0881E8B0(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}
SFA_FUNC(0881E6B8, e8b0_3ea0) { e8b0_with(c, 0x092E3EA0u, 0x0881E6E4u); }
SFA_FUNC(0881E6F0, e8b0_4338) { e8b0_with(c, 0x092E4338u, 0x0881E71Cu); }

/* The end of a routine with s0..s3 kept at +24 on (0x30 frame): s1's +38 and +72 and s0's +14 set
   to -1, s0's +15 and +45 cleared, then 0x08821F58. */
SFA_FUNC(08829AE0, tail_reset_then_21f58) {
    ARG(0) = 0xFFFFFFFFu;
    *B(c->r[17] + 38) = 0xFF;
    *B(c->r[16] + 14) = 0xFF;
    *B(c->r[17] + 72) = 0xFF;
    *B(c->r[16] + 15) = 0;
    *B(c->r[16] + 45) = 0;
    c->r[31] = 0x08829AFCu; f_08821F58(c);
    c->r[16] = *W(c->r[29] + 24); c->r[17] = *W(c->r[29] + 28); c->r[18] = *W(c->r[29] + 32);
    c->r[19] = *W(c->r[29] + 36); c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* The end of a routine with s0, s1 kept (0x20 frame): s0's +828 = 2, 0x088616EC (s0, 0x1C), then
   its +262 takes s1. */
SFA_FUNC(089CAC38, tail_828_then_616ec_262) {
    ARG(0) = 2;
    *W(c->r[16] + 828) = 2;
    ARG(0) = c->r[16]; ARG(1) = 0x1C;
    c->r[31] = 0x089CAC4Cu; f_088616EC(c);
    *B(c->r[16] + 262) = (uint8_t)c->r[17];
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): its +5 one up when the test passes, then 0x08821AA8 (0x20 frame): landed (+75 below
   zero), +77 clear, or +77 set. */
static void up_5_then_21aa8(Cpu *c, int pass, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    if (pass) {
        c->r[5] = *B(ARG(0) + 5) + 1u;
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
    }
    c->r[31] = back; f_08821AA8(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(089CFF3C, up_5_if_landed_then_21aa8) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    up_5_then_21aa8(c, (int32_t)c->r[5] < 0, 0x089CFF64u);
}
SFA_FUNC(089D188C, up_5_unless_77_then_21aa8_a) {
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    up_5_then_21aa8(c, c->r[5] == 0, 0x089D18B4u);
}
SFA_FUNC(089D5044, up_5_unless_77_then_21aa8_b) {
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    up_5_then_21aa8(c, c->r[5] == 0, 0x089D506Cu);
}
SFA_FUNC(089D3418, up_5_if_77_then_21aa8) {
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    up_5_then_21aa8(c, c->r[5] != 0, 0x089D3440u);
}

/* (obj): its +5 one up and +88 set to minus its +100, then 0x08821AA8 (0x20 frame; a2 left at
   obj + 0x58). */
SFA_FUNC(089D0478, obj_5_up_negate_100_then_21aa8) {
    c->r[29] -= 0x20;
    c->r[6] = *W(ARG(0) + 100);
    *B(ARG(0) + 5) = (uint8_t)(*B(ARG(0) + 5) + 1u);
    c->r[5] = 0u - c->r[6];
    c->r[6] = ARG(0) + 0x58;
    *W(c->r[29] + 16) = c->r[31];
    *W(c->r[6]) = c->r[5];
    c->r[31] = 0x089D04A0u; f_08821AA8(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): +5 = 5, +13 takes +137, +135 cleared, +132 takes +22, then 0x088215C4 (0x20 frame). */
SFA_FUNC(089D6D00, obj_5_is_5_then_215c4) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 137);
    *B(ARG(0) + 5) = 5;
    c->r[5] = (uint32_t)S16(ARG(0) + 22);
    *B(ARG(0) + 13) = (uint8_t)c->r[6];
    *B(ARG(0) + 135) = 0;
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 132) = (uint16_t)c->r[5];
    c->r[31] = 0x089D6D28u; f_088215C4(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): landed (+75 below zero), its +5 one up and 0x089D8C40 on (obj, 0x18) (0x20 frame). */
SFA_FUNC(089D6E70, landed_up_5_then_d8c40) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[6] = *B(ARG(0) + 5) + 1u;
        ARG(1) = 0x18;
        *B(ARG(0) + 5) = (uint8_t)c->r[6];
        c->r[31] = 0x089D6E98u; f_089D8C40(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj, n): 0x0882196C on (obj, word n of the table the word at 0x09358CF8 points to) (0x20
   frame). Two copies. */
static void call_1196c_from_8cf8(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) &= 0xFFFF;
    c->r[6] = *W(0x09358BE0u + 280);
    ARG(1) = c->r[6] + (ARG(1) << 2);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(1));
    c->r[31] = back; f_0882196C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(089D978C, call_1196c_from_8cf8_a) { call_1196c_from_8cf8(c, 0x089D97B4u); }
SFA_FUNC(089DD414, call_1196c_from_8cf8_b) { call_1196c_from_8cf8(c, 0x089DD43Cu); }

/* (obj): its step one up, +82 cleared and +83 = 0x60, then 0x089DA5DC (0x20 frame; a3 left at
   obj + 0x52). */
SFA_FUNC(089D9A4C, obj_next_step_83_then_da5dc) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 4) + 1u;
    c->r[7] = ARG(0) + 0x52;
    *B(ARG(0) + 4) = (uint8_t)c->r[6];
    c->r[6] = 0x60;
    *B(c->r[7]) = 0;
    *W(c->r[29] + 16) = c->r[31];
    *B(c->r[7] + 1) = 0x60;
    c->r[31] = 0x089D9A74u; f_089DA5DC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its +22 moves 2 down when bit 1 of the byte at 0x08E75930 is set, else 2 up. */
SFA_FUNC(089DCE18, obj_22_by_5930) {
    c->r[6] = *B(0x08E75910u + 32) & 2u;
    c->r[5] = (uint32_t)S16(ARG(0) + 22);
    c->r[5] += c->r[6] != 0 ? 0xFFFFFFFEu : 2u;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
}

void f_088D2B5C(Cpu *c); void f_08880568(Cpu *c); void f_08861724(Cpu *c); void f_088A4E90(Cpu *c);
void f_0886A530(Cpu *c);

/* (obj): the handler its +6 (a half-word) picks from the table at 0x08A12348, then 0x088D2B5C (0x20
   frame; the handler left in a2, the table in a3). */
SFA_FUNC(0883BC3C, step_by_6_then_d2b5c) {
    c->r[29] -= 0x20;
    c->r[7] = 0x08A12348u;
    c->r[6] = *W((*H(ARG(0) + 6) << 2) + 0x08A12348u);
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = 0x0883BC64u; rt_call_indirect(c, c->r[6]);
    c->r[31] = 0x0883BC6Cu; f_088D2B5C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +7 one up and +82 = 30, then 0x08880568 when its +702 is set (0x20 frame). */
SFA_FUNC(0885E518, step_up_82_then_80568) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S8(ARG(0) + 702);
    c->r[6] = 0x1E;
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = 0x1E;
    if (c->r[5] != 0) { c->r[31] = 0x0885E544u; f_08880568(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +7 one up, +82 = time and +1 = 1, then f on (fighter, arg) (0x20 frame); `a2` is
   what the original leaves in a2 for the call (the time, or the 1). */
static void step_up_timed_then(Cpu *c, uint32_t time, uint32_t a2, GuestFn f, uint32_t arg, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *H(ARG(0) + 82) = (uint16_t)time;
    *B(ARG(0) + 1) = 1;
    c->r[6] = a2;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = arg;
    c->r[31] = back; f(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(0885F890, step_up_60_then_6163c) { step_up_timed_then(c, 0x3C, 0x3C, f_0886163C, 0, 0x0885F8BCu); }
SFA_FUNC(0885F988, step_up_30_then_61724_1b) { step_up_timed_then(c, 0x1E, 0x1E, f_08861724, 0x1B, 0x0885F9B4u); }
SFA_FUNC(0885FC74, step_up_30_then_61724_1a) { step_up_timed_then(c, 0x1E, 1, f_08861724, 0x1A, 0x0885FCA0u); }

/* (obj): its step one up unless its owner's (+88) +237 is set, then 0x088219B0 (0x20 frame). */
SFA_FUNC(08882320, next_step_unless_owner_237) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(*W(ARG(0) + 88) + 237);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 4) + 1u;
        *B(ARG(0) + 4) = (uint8_t)c->r[5];
    }
    c->r[31] = 0x0888234Cu; f_088219B0(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): the handler its byte at `at` picks from `table`, called with (obj, its owner +88) (0x20
   frame; a2 the owner, a3 the handler). Two kinds. */
static void step_with_owner(Cpu *c, uint32_t at, gaddr table, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[6] = *W(ARG(0) + 88);
    c->r[7] = *W((*B(ARG(0) + at) << 2) + table);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = c->r[6];
    c->r[31] = back; rt_call_indirect(c, c->r[7]);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(088828FC, step_3_with_owner_50e8) { step_with_owner(c, 3, 0x08A250E8u, 0x08882928u); }
SFA_FUNC(088FC61C, step_4_with_owner_995c) { step_with_owner(c, 4, 0x08A4995Cu, 0x088FC648u); }

/* (obj): +16 moved by +96 the way bit 0 of its +11 faces (minus when clear), then +96 grows by
   +104 (left in v0). */
SFA_FUNC(08883994, obj_move_x_facing_b) {
    c->r[2] = *W(ARG(0) + 96);
    c->r[6] = *B(ARG(0) + 11) & 1;
    c->r[5] = c->r[6] == 0 ? 0u - c->r[2] : c->r[2];
    c->r[6] = *W(ARG(0) + 16);
    c->r[7] = *W(ARG(0) + 104);
    c->r[5] = c->r[6] + c->r[5];
    *W(ARG(0) + 16) = c->r[5];
    c->r[2] += c->r[7];
    *W(ARG(0) + 96) = c->r[2];
}

/* (rec): its four words cleared and its +8 = 8; the byte at 0x08E75938 cleared. */
SFA_FUNC(08886DE4, rec_reset_8) {
    *W(ARG(0)) = 0; *W(ARG(0) + 4) = 0; *W(ARG(0) + 8) = 0; *W(ARG(0) + 12) = 0;
    c->r[5] = 8;
    *B(ARG(0) + 8) = 8;
    ARG(0) = 0x08E75910u;
    *B(0x08E75910u + 40) = 0;
}

/* (obj): its +5 one up, bit 3 set in its +78, +82 = 8, then 0x088A4E90 (0x10 frame, the return
   address at +0). */
SFA_FUNC(088A4164, obj_5_up_78_then_a4e90) {
    c->r[29] -= 0x10;
    c->r[6] = (uint32_t)S8(ARG(0) + 78);
    *B(ARG(0) + 5) = (uint8_t)(*B(ARG(0) + 5) + 1u);
    c->r[5] = c->r[6] | 8;
    c->r[6] = 8;
    *B(ARG(0) + 78) = (uint8_t)c->r[5];
    *W(c->r[29]) = c->r[31];
    *H(ARG(0) + 82) = 8;
    c->r[31] = 0x088A4190u; f_088A4E90(c);
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (obj): swapped as 088B07E8 (+96 with +74, +100 with +28), then 0x088215C4 (0x20 frame). */
SFA_FUNC(088A8D8C, obj_swap_then_215c4) {
    c->r[29] -= 0x20;
    gaddr o = ARG(0);
    c->r[5] = *W(o + 96);
    c->r[6] = (uint32_t)S8(o + 74);
    c->r[7] = *W(o + 100);
    *W(o + 96) = c->r[6];
    c->r[6] = *W(o + 28);
    *B(o + 74) = (uint8_t)c->r[5];
    *W(o + 100) = c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    *W(o + 28) = c->r[7];
    c->r[31] = 0x088A8DB8u; f_088215C4(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* The end of a routine (0x20 frame; a1 a flag, a2 an index): the object's +18 cleared and +22 =
   0x96; with the flag clear, 0x0882196C on (obj, word a2 - 3 of the table at 0x08A2EA90). */
SFA_FUNC(088AF28C, tail_place_then_1196c) {
    c->r[7] = 0x96;
    *H(ARG(0) + 18) = 0;
    *H(ARG(0) + 22) = 0x96;
    int flag = ARG(1) != 0;
    ARG(1) = ARG(2) << 2;
    if (!flag) {
        c->r[6] = 0x08A2EA90u;
        ARG(1) = *W(ARG(1) + 0x08A2EA90u - 12);
        c->r[31] = 0x088AF2C4u; f_0882196C(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 1 when its +536 is clear, its +73 set and its +22 above its +132 + 48, else 0. */
SFA_FUNC(088F7E8C, fighter_high_above_132) {
    gaddr f = ARG(0);
    c->r[5] = *B(f + 536);
    if (c->r[5] != 0) { c->r[2] = 0; return; }
    c->r[5] = (uint32_t)S8(f + 73);
    if (c->r[5] == 0) { c->r[2] = 0; return; }
    c->r[5] = (uint32_t)S16(f + 132) + 0x30;
    ARG(0) = (int32_t)c->r[5] < (int32_t)S16(f + 22);
    c->r[2] = ARG(0) != 0;
}

/* (fighter): 1 when its +386 is clear, its +366 at least 48, its +73 set and its +536 clear. */
SFA_FUNC(088F7F30, fighter_ready_73_536) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    if (c->r[5] != 0) { c->r[2] = 0; return; }
    c->r[5] = (int32_t)S16(f + 366) < 48;
    if (c->r[5] != 0) { c->r[2] = 0; return; }
    c->r[5] = (uint32_t)S8(f + 73);
    if (c->r[5] == 0) { c->r[2] = 0; return; }
    ARG(0) = *B(f + 536);
    c->r[2] = ARG(0) == 0;
}

/* (fighter): 0x08864740 when landed (+75 below zero), then 0x0886A530 and 0x08861848 (0x20 frame,
   s0 the fighter). */
SFA_FUNC(088FD0AC, maybe_4740_then_a530_61848) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) { ARG(0) = c->r[16]; c->r[31] = 0x088FD0CCu; f_08864740(c); }
    ARG(0) = c->r[16]; c->r[31] = 0x088FD0D4u; f_0886A530(c);
    ARG(0) = c->r[16]; c->r[31] = 0x088FD0DCu; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): when its +386 is clear and its +366 at least 48, +196..+199 cleared and 1 returned;
   else 0. */
SFA_FUNC(088FDB2C, fighter_ready_clear_196s) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    if (c->r[5] != 0) { c->r[2] = 0; return; }
    c->r[5] = (int32_t)S16(f + 366) < 48;
    if (c->r[5] != 0) { c->r[2] = 0; return; }
    *B(f + 199) = 0; *B(f + 198) = 0; *B(f + 197) = 0; *B(f + 196) = 0;
    c->r[2] = 1;
}

/* (fighter): its +193 from the low two bits of +290: left cleared when both are set, 2 when bit 1
   is, 1 otherwise; 1 returned. */
SFA_FUNC(08902398, fighter_193_from_290) {
    c->r[5] = *H(ARG(0) + 290);
    *B(ARG(0) + 193) = 0;
    c->r[6] = c->r[5] & 3; c->r[7] = 3;
    c->r[2] = 1;
    if (c->r[6] == 3) return;
    c->r[5] &= 2;
    int bit1 = c->r[5] != 0;
    c->r[5] = 2;
    *B(ARG(0) + 193) = bit1 ? 2 : 1;
}

void f_0886B144(Cpu *c); void f_0891E914(Cpu *c); void f_088230F4(Cpu *c);

/* (fighter): its +7 = step, then f1 (fighter, arg) and f2 (fighter) (0x20 frame, s0 the fighter). */
static void set_step_then_two(Cpu *c, uint32_t step, GuestFn f1, uint32_t arg, GuestFn f2, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = step;
    *B(c->r[16] + 7) = (uint8_t)step;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = arg;
    c->r[31] = back; f1(c);
    ARG(0) = c->r[16];
    c->r[31] = back + 8; f2(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
SFA_FUNC(0890496C, step_5_b144_93_then_61848) { set_step_then_two(c, 5, f_0886B144, 0x93, f_08861848, 0x08904990u); }
SFA_FUNC(08907EBC, step_3_616ec_1c_then_dec8) { set_step_then_two(c, 3, f_088616EC, 0x1C, f_0886DEC8, 0x08907EE0u); }
SFA_FUNC(08907EF8, step_6_616ec_1d_then_ddcc) { set_step_then_two(c, 6, f_088616EC, 0x1D, f_0886DDCC, 0x08907F1Cu); }

/* (fighter): its +7 one up, +82 = 60, +11 takes +697, then 0x0886163C on (fighter, 0) (0x20 frame). */
SFA_FUNC(0890E03C, step_up_60_turn_then_6163c) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[6] = 0x3C;
    c->r[5] = (uint32_t)S8(ARG(0) + 697);
    *H(ARG(0) + 82) = 0x3C;
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0;
    c->r[31] = 0x0890E068u; f_0886163C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): with bit 7 of its +75 (landed), +108 cleared and 0x0886469C; otherwise 0x08861848
   (0x20 frame). */
SFA_FUNC(0890E518, landed_clear_108_or_go) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 0x80;
    if (c->r[5] != 0) {
        *W(ARG(0) + 108) = 0;
        c->r[31] = 0x0890E538u; f_0886469C(c);
    } else {
        c->r[31] = 0x0890E54Cu; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): +7 = 5, speeds cleared but +108 = -0x5600, then 0x0886163C (fighter, 0x21) (0x20 frame). */
SFA_FUNC(08911C30, step_5_fall_then_6163c) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 7) = 5;
    *W(ARG(0) + 96) = 0;
    *W(ARG(0) + 104) = 0;
    c->r[5] = 0xFFFFAA00u;
    *W(ARG(0) + 100) = 0;
    *W(ARG(0) + 108) = 0xFFFFAA00u;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x21;
    c->r[31] = 0x08911C5Cu; f_0886163C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +7 one up, then 0x0886B144 (fighter, 0x5D) and 0x08861848 (0x20 frame, s0). */
SFA_FUNC(08912C48, step_up_b144_5d_then_61848) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = 0x5D;
    c->r[31] = 0x08912C6Cu; f_0886B144(c);
    ARG(0) = c->r[16];
    c->r[31] = 0x08912C74u; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): when its +386 is clear (or, below, not 1) and its +366 at least 49, +196..+199 are
   cleared and 1 returned; else 0. */
SFA_FUNC(08915314, fighter_ready_49_clear_196s) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    if (c->r[5] != 0) { c->r[2] = 0; return; }
    c->r[5] = (int32_t)S16(f + 366) < 49;
    if (c->r[5] != 0) { c->r[2] = 0; return; }
    *B(f + 196) = 0; *B(f + 197) = 0; *B(f + 198) = 0; *B(f + 199) = 0;
    c->r[2] = 1;
}
SFA_FUNC(08915350, fighter_not_1_49_clear_196s) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    c->r[2] = 1;
    if (c->r[5] == 1) { c->r[2] = 0; return; }
    c->r[5] = (int32_t)S16(f + 366) < 49;
    if (c->r[5] != 0) { c->r[2] = 0; return; }
    *B(f + 196) = 0; *B(f + 197) = 0; *B(f + 198) = 0; *B(f + 199) = 0;
}

/* (fighter): 0x0886469C with bit 7 of its +75 (landed), else 0x08861848 (0x20 frame). */
SFA_FUNC(08915E8C, landed_469c_or_go) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75) & 0x80u;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) { c->r[31] = 0x08915EACu; f_08861848(c); }
    else { c->r[31] = 0x08915EC0u; f_0886469C(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): with its +77 set, +7 = 2 and 0x0886B144 (fighter, 0x43); otherwise 0x08861848 (0x20
   frame). */
SFA_FUNC(089174D4, step_2_b144_or_go) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    int set = c->r[5] != 0;
    c->r[5] = 2;
    if (set) {
        *B(ARG(0) + 7) = 2;
        ARG(1) = 0x43;
        c->r[31] = 0x08917508u; f_0886B144(c);
    } else {
        c->r[31] = 0x089174F0u; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): +9 = 1, then 0x0891E914 on (obj, 4 + the low two bits of 0x08821368's answer) (0x20 frame,
   s0 the object). */
SFA_FUNC(0891E194, set_9_then_e914_random) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *W(c->r[29] + 20) = c->r[31];
    *B(c->r[16] + 9) = 1;
    c->r[31] = 0x0891E1B0u; f_08821368(c);
    ARG(1) = (c->r[2] & 3) + 4;
    ARG(0) = c->r[16];
    c->r[31] = 0x0891E1C0u; f_0891E914(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its owner's (+88) +536 one down, and at zero the owner's +228 cleared; then 0x088230F4
   (0x20 frame). */
SFA_FUNC(08923EA8, owner_536_down_then_230f4) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = *B(c->r[5] + 536) - 1u;
    *B(c->r[5] + 536) = (uint8_t)c->r[6];
    c->r[6] &= 0xFF;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == 0) *W(c->r[5] + 228) = 0;
    c->r[31] = 0x08923ED4u; f_088230F4(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): landed (+75 below zero), +7 = 4 and 0x0886163C (fighter, 0x32); otherwise 0x08861848
   (0x20 frame). */
SFA_FUNC(089253A8, landed_step_4_or_go) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int landed = (int32_t)c->r[5] < 0;
    c->r[5] = 4;
    if (landed) {
        *B(ARG(0) + 7) = 4;
        ARG(1) = 0x32;
        c->r[31] = 0x089253DCu; f_0886163C(c);
    } else {
        c->r[31] = 0x089253C4u; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): landed (+75 below zero), its owner's (+92) +543 = 5 and 0x08864740; otherwise
   0x08861848 (0x20 frame; the owner left in a1). */
SFA_FUNC(0892738C, landed_owner_543_or_go) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(ARG(0) + 92);
    if ((int32_t)c->r[6] < 0) {
        c->r[6] = 5;
        *B(c->r[5] + 543) = 5;
        c->r[31] = 0x089273ACu; f_08864740(c);
    } else {
        c->r[31] = 0x089273C0u; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its +7 one up, then speeds: +96 = 0x98000, +104 = -0x8000, +100 = 0x90000, +108 = -0x6000. */
SFA_FUNC(08927C04, obj_launch_c) {
    gaddr o = ARG(0);
    c->r[6] = 0xA0000;
    *B(o + 7) = (uint8_t)(*B(o + 7) + 1u);
    *W(o + 96) = 0x98000;
    *W(o + 104) = 0xFFFF8000u;
    c->r[5] = 0x90000; c->r[6] = 0xFFFFA000u;
    *W(o + 100) = 0x90000;
    *W(o + 108) = 0xFFFFA000u;
}

/* (fighter): with its +77 set, +16 moved by +96; then 0x08861848 (0x20 frame). */
SFA_FUNC(0892CB00, move_x_if_77_then_61848) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[6] = *W(ARG(0) + 96);
        c->r[5] = *W(ARG(0) + 16) + c->r[6];
        *W(ARG(0) + 16) = c->r[5];
    }
    c->r[31] = 0x0892CB2Cu; f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): by bit 1 of its +752: +78 = 0 and speed -0x30000, or +78 = 2 and speed 0x20000; the
   speed turned round when its +11 is set, then stored at +96. */
SFA_FUNC(0892DFA8, fighter_78_and_speed_by_752) {
    c->r[6] = *H(ARG(0) + 752);
    c->r[7] = c->r[6] & 2;
    if (c->r[7] != 0) { c->r[5] = 0; c->r[6] = 0xFFFD0000u; }
    else { c->r[5] = 2; c->r[6] = 0x20000; }
    c->r[7] = *B(ARG(0) + 11);
    *B(ARG(0) + 78) = (uint8_t)c->r[5];
    if (c->r[7] != 0) c->r[6] = 0u - c->r[6];
    *W(ARG(0) + 96) = c->r[6];
}

void f_0887C614(Cpu *c); void f_0894CBCC(Cpu *c); void f_08822EAC(Cpu *c); void f_08821330(Cpu *c);

/* The end of a routine with s0, s1 kept (0x20 frame): s1 = 2, 0x0886163C on (s0, s1 + 0x23); s0's
   +7 would become 60 if s1 were 3 (it never is here). */
SFA_FUNC(0892E9C8, tail_6163c_25) {
    c->r[17] = 2;
    ARG(1) = (c->r[17] + 0x23) & 0xFFFF;
    ARG(0) = c->r[16];
    c->r[31] = 0x0892E9DCu; f_0886163C(c);
    int three = c->r[17] == 3;
    ARG(0) = 0x3C;
    if (three) *B(c->r[16] + 7) = 0x3C;
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

SFA_FUNC(08932E10, step_up_60_turn_then_6163c_b) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[6] = 0x3C;
    c->r[5] = (uint32_t)S8(ARG(0) + 697);
    *H(ARG(0) + 82) = 0x3C;
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0;
    c->r[31] = 0x08932E3Cu; f_0886163C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(08933514, step_4_with_owner_dd3c) { step_with_owner(c, 4, 0x08A6DD3Cu, 0x08933540u); }
SFA_FUNC(08948180, step_4_with_owner_6718) { step_with_owner(c, 4, 0x08A76718u, 0x089481ACu); }
SFA_FUNC(08952580, step_4_with_owner_e988) { step_with_owner(c, 4, 0x08A7E988u, 0x089525ACu); }

SFA_FUNC(0893A390, owner_536_down_then_230f4_b) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = *B(c->r[5] + 536) - 1u;
    *B(c->r[5] + 536) = (uint8_t)c->r[6];
    c->r[6] &= 0xFF;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == 0) *W(c->r[5] + 228) = 0;
    c->r[31] = 0x0893A3BCu; f_088230F4(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): landed (+75 below zero), its step one up; otherwise 0x088219B0 (0x20 frame). */
SFA_FUNC(0893B104, landed_next_step_or_219b0) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(ARG(0) + 4) + 1u;
        *B(ARG(0) + 4) = (uint8_t)c->r[5];
    } else {
        c->r[31] = 0x0893B120u; f_088219B0(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* The end of a routine with s0..s2 kept (0x20 frame): 0x0886B144 (s0, 1), its +7 one up, then
   0x088616EC (s0, 5). */
SFA_FUNC(08940068, tail_b144_step_up_616ec) {
    ARG(0) = c->r[16]; ARG(1) = 1;
    c->r[31] = 0x08940074u; f_0886B144(c);
    c->r[5] = *B(c->r[16] + 7) + 1u;
    ARG(0) = c->r[16];
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    ARG(1) = 5;
    c->r[31] = 0x0894008Cu; f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): landed (+75 below zero), +6 = 4 and 0x0886163C (fighter, 0x30); otherwise 0x08861848
   (0x20 frame). */
SFA_FUNC(08947824, landed_6_is_4_or_go) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int air = (int32_t)c->r[5] >= 0;
    c->r[5] = 4;
    if (!air) {
        *B(ARG(0) + 6) = 4;
        ARG(1) = 0x30;
        c->r[31] = 0x08947844u; f_0886163C(c);
    } else {
        c->r[31] = 0x08947858u; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* The end of a routine with the object in s0 (0x20 frame): its +7 one up, +20 = a0 << 16, +73
   cleared, then 0x0887C614 and 0x088616EC (s0, 0x55). */
SFA_FUNC(0894B720, tail_step_up_place_then_c614) {
    c->r[5] = *B(c->r[16] + 7) + 1u;
    ARG(0) <<= 16;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *W(c->r[16] + 20) = ARG(0);
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16];
    c->r[31] = 0x0894B740u; f_0887C614(c);
    ARG(0) = c->r[16]; ARG(1) = 0x55;
    c->r[31] = 0x0894B74Cu; f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): landed (+75 below zero), its owner's (+92) +543 = 5 and 0x0894CBCC; otherwise
   0x08861848 (0x20 frame). Two copies. */
static void landed_owner_543_cbcc(Cpu *c, uint32_t back_land, uint32_t back_go) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(ARG(0) + 92);
    if ((int32_t)c->r[6] < 0) {
        c->r[6] = 5;
        *B(c->r[5] + 543) = 5;
        c->r[31] = back_land; f_0894CBCC(c);
    } else {
        c->r[31] = back_go; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(0894B75C, landed_owner_543_cbcc_a) { landed_owner_543_cbcc(c, 0x0894B77Cu, 0x0894B790u); }
SFA_FUNC(0894C1A4, landed_owner_543_cbcc_b) { landed_owner_543_cbcc(c, 0x0894C1C4u, 0x0894C1D8u); }

SFA_FUNC(0894FE60, fighter_193_from_290_b) {
    c->r[5] = *H(ARG(0) + 290);
    *B(ARG(0) + 193) = 0;
    c->r[6] = c->r[5] & 3; c->r[7] = 3;
    c->r[2] = 1;
    if (c->r[6] == 3) return;
    c->r[5] &= 2;
    int bit1 = c->r[5] != 0;
    c->r[5] = 2;
    *B(ARG(0) + 193) = bit1 ? 2 : 1;
}

/* (fighter): when its +123 is set, it is cleared and the +82 count goes one down; at zero its +234
   becomes 1. */
SFA_FUNC(08951444, fighter_count_82_on_123) {
    c->r[5] = (uint32_t)S8(ARG(0) + 123);
    if (c->r[5] == 0) return;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *B(ARG(0) + 123) = 0;
    c->r[5] -= 1;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    int left = c->r[5] != 0;
    c->r[5] = 1;
    if (!left) *B(ARG(0) + 234) = 1;
}

SFA_FUNC(0895244C, step_5_b144_93_then_61848_b) { set_step_then_two(c, 5, f_0886B144, 0x93, f_08861848, 0x08952470u); }

/* (obj, n): a new object of kind 0x24 from 0x08822EAC (with n as a byte); its +88 is the caller
   (0x20 frame, s0 the caller). */
SFA_FUNC(0895A71C, spawn_24_owned) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(1) &= 0xFF;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 0x24;
    c->r[31] = 0x0895A738u; f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) *W(ARG(0) + 88) = c->r[16];
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its +18 less the +18 of what 0x08821330 answers, as a signed half-word (0x20 frame, s0). */
SFA_FUNC(0895FED0, x_distance_to_21330) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0895FEE4u; f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    ARG(1) = (uint32_t)S16(c->r[2] + 18);
    ARG(0) -= ARG(1);
    c->r[2] = (uint32_t)(int32_t)(int16_t)ARG(0);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): its +7 one up, +262 = 1, +644 = 2, then 0x088616EC (fighter, 0x26) (0x20 frame). */
SFA_FUNC(08964C54, step_up_262_644_then_616ec) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1u;
    c->r[6] = 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = 2;
    *B(ARG(0) + 262) = 1;
    *B(ARG(0) + 644) = 2;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x26;
    c->r[31] = 0x08964C80u; f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): when its owner's (+88) +73 is set, its +5 one up and 0x0887DF88 (obj, 15) (0x20 frame). */
SFA_FUNC(089664AC, up_5_then_df88_if_owner_73) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(*W(ARG(0) + 88) + 73);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[6] = *B(ARG(0) + 5) + 1u;
        ARG(1) = 15;
        *B(ARG(0) + 5) = (uint8_t)c->r[6];
        c->r[31] = 0x089664D8u; f_0887DF88(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* The end of a routine with the object in s0 (0x20 frame): +7 = 2, +96 = 0x90000, +104 = -0x9000,
   then 0x08861674 (s0, 0x1E). */
SFA_FUNC(0896C238, tail_step_2_launch_then_61674) {
    *B(c->r[16] + 7) = 2;
    *W(c->r[16] + 96) = 0x90000;
    *W(c->r[16] + 104) = 0xFFFF7000u;
    ARG(0) = c->r[16]; ARG(1) = 0x1E;
    c->r[31] = 0x0896C260u; f_08861674(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with bit 7 of its +75 (landed), `landed`; otherwise 0x08861848 (0x20 frame). */
static void landed_or_go(Cpu *c, GuestFn landed, uint32_t back_go, uint32_t back_land) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75) & 0x80u;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) { c->r[31] = back_go; f_08861848(c); }
    else { c->r[31] = back_land; landed(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(08972EF0, landed_4740_or_go_a) { landed_or_go(c, f_08864740, 0x08972F10u, 0x08972F24u); }
SFA_FUNC(08972FF4, landed_4740_or_go_b) { landed_or_go(c, f_08864740, 0x08973014u, 0x08973028u); }
SFA_FUNC(089731FC, landed_4740_or_go_c) { landed_or_go(c, f_08864740, 0x0897321Cu, 0x08973230u); }
SFA_FUNC(089778B4, landed_469c_or_go_b) { landed_or_go(c, f_0886469C, 0x089778D4u, 0x089778E8u); }

SFA_FUNC(0897A308, step_up_60_turn_then_6163c_c) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[6] = 0x3C;
    c->r[5] = (uint32_t)S8(ARG(0) + 697);
    *H(ARG(0) + 82) = 0x3C;
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0;
    c->r[31] = 0x0897A334u; f_0886163C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +7 one up, +11 takes +697, +591 = -1, then 0x0886163C (fighter, 0x23) (0x20 frame). */
SFA_FUNC(0897A42C, step_up_turn_591_then_6163c) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 7) = (uint8_t)(*B(ARG(0) + 7) + 1u);
    c->r[5] = 0xFFFFFFFFu;
    *B(ARG(0) + 11) = (uint8_t)c->r[6];
    *B(ARG(0) + 591) = 0xFF;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x23;
    c->r[31] = 0x0897A458u; f_0886163C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +196 one up, then 0x088616EC (fighter, 0x1D) and 0x0886DDCC (0x20 frame, s0). */
SFA_FUNC(0897FA34, up_196_616ec_then_ddcc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 196) + 1u;
    *B(c->r[16] + 196) = (uint8_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = 0x1D;
    c->r[31] = 0x0897FA58u; f_088616EC(c);
    ARG(0) = c->r[16];
    c->r[31] = 0x0897FA60u; f_0886DDCC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its owner's (+88) +536 one down, and while it is not yet zero the owner's +228 cleared
   (as the original has it); then 0x088230F4 (0x20 frame). */
SFA_FUNC(08980880, owner_536_down_then_230f4_c) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = *B(c->r[5] + 536) - 1u;
    *B(c->r[5] + 536) = (uint8_t)c->r[6];
    c->r[6] &= 0xFF;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] != 0) *W(c->r[5] + 228) = 0;
    c->r[31] = 0x089808ACu; f_088230F4(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +73 cleared, and its +7 one up when its +77 has bit 7; then 0x08861848 (0x20
   frame). */
SFA_FUNC(08989C7C, clear_73_step_up_if_77_then_61848) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 0x80;
    *B(ARG(0) + 73) = 0;
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
    }
    c->r[31] = 0x08989CA8u; f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): steps +4..+7 set to (1, 0, 7, 3), +236 = 5, +836 cleared, +235 = 1. */
SFA_FUNC(0898A310, fighter_steps_1073_5) {
    gaddr f = ARG(0);
    *B(f + 4) = 1; *B(f + 5) = 0; *B(f + 6) = 7;
    c->r[6] = 3;
    *B(f + 7) = 3;
    *B(f + 236) = 5;
    c->r[5] = 1;
    *W(f + 836) = 0;
    *B(f + 235) = 1;
}

/* (fighter): the handler its +196 (signed) picks from `table`, called with (fighter, its +600)
   (0x20 frame; a2 the +600, a3 the handler). Two copies. */
static void step_196_with_600(Cpu *c, gaddr table, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[6] = *W(ARG(0) + 600);
    c->r[7] = *W(((uint32_t)S8(ARG(0) + 196) << 2) + table);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = c->r[6];
    c->r[31] = back; rt_call_indirect(c, c->r[7]);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(0899102C, step_196_with_600_67c0) { step_196_with_600(c, 0x08A967C0u, 0x08991058u); }
SFA_FUNC(08997584, step_196_with_600_89dc) { step_196_with_600(c, 0x08A989DCu, 0x089975B0u); }

/* (fighter): landed (+75 below zero), its owner's (+92) +543 = 5 and 0x0886469C; otherwise
   0x08861848 (0x20 frame; the owner left in a1). */
SFA_FUNC(08991BE4, landed_owner_543_469c_or_go) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(ARG(0) + 92);
    if ((int32_t)c->r[6] < 0) {
        c->r[6] = 5;
        *B(c->r[5] + 543) = 5;
        c->r[31] = 0x08991C18u; f_0886469C(c);
    } else {
        c->r[31] = 0x08991C00u; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848, then 0x0886469C when bit 7 of its +75 is set (0x20 frame, s0). */
SFA_FUNC(08992A70, go_then_469c_bit7) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08992A84u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80u;
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08992A9Cu; f_0886469C(c); }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): its +6 one up, +11 takes +697, +197 and +196 cleared, then 0x0886163C (fighter, 0)
   (0x20 frame). */
SFA_FUNC(08992AE0, up_6_turn_then_6163c) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 6) = (uint8_t)(*B(ARG(0) + 6) + 1u);
    *B(ARG(0) + 11) = (uint8_t)c->r[6];
    *B(ARG(0) + 197) = 0;
    *B(ARG(0) + 196) = 0;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0;
    c->r[31] = 0x08992B0Cu; f_0886163C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(0899316C, step_4_with_owner_6928) { step_with_owner(c, 4, 0x08A96928u, 0x08993198u); }

void f_089A04D8(Cpu *c);

SFA_FUNC(08997D68, landed_owner_543_469c_or_go_b) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(ARG(0) + 92);
    if ((int32_t)c->r[6] < 0) {
        c->r[6] = 5;
        *B(c->r[5] + 543) = 5;
        c->r[31] = 0x08997D9Cu; f_0886469C(c);
    } else {
        c->r[31] = 0x08997D84u; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(08998DC0, go_then_469c_bit7_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08998DD4u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80u;
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08998DECu; f_0886469C(c); }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(08998E30, up_6_turn_then_6163c_b) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 6) = (uint8_t)(*B(ARG(0) + 6) + 1u);
    *B(ARG(0) + 11) = (uint8_t)c->r[6];
    *B(ARG(0) + 197) = 0;
    *B(ARG(0) + 196) = 0;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0;
    c->r[31] = 0x08998E5Cu; f_0886163C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(08999478, step_4_with_owner_8b28) { step_with_owner(c, 4, 0x08A98B28u, 0x089994A4u); }
SFA_FUNC(089AF8C8, step_4_with_owner_2d30) { step_with_owner(c, 4, 0x08AA2D30u, 0x089AF8F4u); }
SFA_FUNC(089AFA54, step_4_with_owner_2d40) { step_with_owner(c, 4, 0x08AA2D40u, 0x089AFA80u); }

SFA_FUNC(0899A2EC, owner_536_down_then_230f4_d) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = *B(c->r[5] + 536) - 1u;
    *B(c->r[5] + 536) = (uint8_t)c->r[6];
    c->r[6] &= 0xFF;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == 0) *W(c->r[5] + 228) = 0;
    c->r[31] = 0x0899A318u; f_088230F4(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(089AF844, owner_536_down_then_230f4_e) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = *B(c->r[5] + 536) - 1u;
    *B(c->r[5] + 536) = (uint8_t)c->r[6];
    c->r[6] &= 0xFF;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == 0) *W(c->r[5] + 228) = 0;
    c->r[31] = 0x089AF870u; f_088230F4(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): landed (+75 below zero), it turns round (+11 flips) and 0x0886469C; otherwise
   0x08861848 (0x20 frame). */
SFA_FUNC(0899C7B8, landed_turn_or_go) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[6] = *B(ARG(0) + 11) ^ 1u;
        *B(ARG(0) + 11) = (uint8_t)c->r[6];
        c->r[31] = 0x0899C7ECu; f_0886469C(c);
    } else {
        c->r[31] = 0x0899C7D4u; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +692 becomes 1 + 0x08821368's answer modulo 6 (signed) (0x10 frame, s0 at +0). */
SFA_FUNC(0899CCC0, fighter_692_random_6) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0899CCD4u; f_08821368(c);
    ARG(0) = 6;
    DIV(c, c->r[2], ARG(0));
    ARG(0) = c->hi + 1u;
    *B(c->r[16] + 692) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29]); c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

/* (fighter): 0x08861848, then once landed (+75 below zero) its +591 cleared and 0x0886469C (0x20
   frame, s0). */
SFA_FUNC(0899E350, go_then_clear_591_469c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0899E364u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        *B(c->r[16] + 591) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x0899E37Cu; f_0886469C(c);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with its +77 set, it is cleared and +7 goes one up; then 0x08861848 (0x20 frame). */
SFA_FUNC(0899F678, done_77_step_up_then_61848) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 7);
        *B(ARG(0) + 77) = 0;
        c->r[5] += 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
    }
    c->r[31] = 0x0899F6A4u; f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): +7 = 4, then 0x089A04D8, 0x08861848 and 0x089A04D8 again (0x20 frame, s0). */
SFA_FUNC(089A080C, step_4_a04d8_twice) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 4;
    *B(c->r[16] + 7) = 4;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089A082Cu; f_089A04D8(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089A0834u; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089A083Cu; f_089A04D8(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): its +7 one up, then 0x088616EC (fighter, 0x30) and 0x0886DEC8 (0x20 frame, s0). */
SFA_FUNC(089A1A24, step_up_616ec_30_then_dec8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = 0x30;
    c->r[31] = 0x089A1A48u; f_088616EC(c);
    ARG(0) = c->r[16];
    c->r[31] = 0x089A1A50u; f_0886DEC8(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0886DEC8 when its +76 is set; otherwise its +20 takes +132 << 16 and 0x0886DDCC
   (0x20 frame). */
SFA_FUNC(089A5304, by_76_place_132) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[6] = (uint32_t)S16(ARG(0) + 132) << 16;
        *W(ARG(0) + 20) = c->r[6];
        c->r[31] = 0x089A5338u; f_0886DDCC(c);
    } else {
        c->r[31] = 0x089A5320u; f_0886DEC8(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089AB31C, fighter_high_above_132_b) {
    gaddr f = ARG(0);
    c->r[5] = *B(f + 536);
    if (c->r[5] != 0) { c->r[2] = 0; return; }
    c->r[5] = (uint32_t)S8(f + 73);
    if (c->r[5] == 0) { c->r[2] = 0; return; }
    c->r[5] = (uint32_t)S16(f + 132) + 0x30;
    ARG(0) = (int32_t)c->r[5] < (int32_t)S16(f + 22);
    c->r[2] = ARG(0) != 0;
}
SFA_FUNC(089AB3C0, fighter_ready_73_536_b) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    if (c->r[5] != 0) { c->r[2] = 0; return; }
    c->r[5] = (int32_t)S16(f + 366) < 48;
    if (c->r[5] != 0) { c->r[2] = 0; return; }
    c->r[5] = (uint32_t)S8(f + 73);
    if (c->r[5] == 0) { c->r[2] = 0; return; }
    ARG(0) = *B(f + 536);
    c->r[2] = ARG(0) == 0;
}

SFA_FUNC(089B4D0C, tail_3a64_by_508_32) { tail_3a64_by_508_below(c, 32, 0, 1, 0x089B4D64u); }

void f_088D3DD8(Cpu *c); void f_089DBEC0(Cpu *c);

SFA_FUNC(089B4E40, tail_3a64_by_508_48a) { tail_3a64_by_508_below(c, 48, 6, 7, 0x089B4E98u); }
SFA_FUNC(089B8E68, tail_3a64_by_508_48b) { tail_3a64_by_508_below(c, 48, 6, 7, 0x089B8EECu); }
SFA_FUNC(089C357C, tail_3a64_by_508_48c) { tail_3a64_by_508_below(c, 48, 6, 7, 0x089C3620u); }

SFA_FUNC(089BF900, go_then_clear_591_469c_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089BF914u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        *B(c->r[16] + 591) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x089BF92Cu; f_0886469C(c);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its byte at `step` one up; its owner's (+88) +536 one down, and the owner's +228 cleared
   when it holds the object. Three copies. */
static void obj_done_with_owner(Cpu *c, uint32_t step) {
    gaddr o = ARG(0);
    c->r[5] = o;
    ARG(0) = *W(o + 88);
    c->r[6] = *B(o + step) + 1u;
    *B(o + step) = (uint8_t)c->r[6];
    c->r[6] = *B(ARG(0) + 536);
    c->r[7] = *W(ARG(0) + 228);
    c->r[6] -= 1;
    *B(ARG(0) + 536) = (uint8_t)c->r[6];
    if (c->r[7] == o) *W(ARG(0) + 228) = 0;
}
SFA_FUNC(089C5320, obj_done_with_owner_a) { obj_done_with_owner(c, 5); }
SFA_FUNC(089C57E0, obj_done_with_owner_b) { obj_done_with_owner(c, 5); }
SFA_FUNC(089CBFDC, obj_done_with_owner_c) { obj_done_with_owner(c, 4); }

/* (obj): landed (+75 below zero), its step one up and +5 cleared; then 0x088D3DD8 (0x20 frame). */
static void landed_next_step_then_d3dd8(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(ARG(0) + 4);
        *B(ARG(0) + 5) = 0;
        c->r[5] += 1;
        *B(ARG(0) + 4) = (uint8_t)c->r[5];
    }
    c->r[31] = back; f_088D3DD8(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(089C5354, landed_next_step_then_d3dd8_a) { landed_next_step_then_d3dd8(c, 0x089C5380u); }
SFA_FUNC(089C5814, landed_next_step_then_d3dd8_b) { landed_next_step_then_d3dd8(c, 0x089C5840u); }

/* (obj): the handler its step picks from `table`, called with (obj, 0x09358BE0) (0x20 frame; the
   handler left in a2). Two copies. */
static void step_with_8be0(Cpu *c, gaddr table, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[6] = *W((*B(ARG(0) + 4) << 2) + table);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x09358BE0u;
    c->r[31] = back; rt_call_indirect(c, c->r[6]);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(089CF124, step_with_8be0_6310) { step_with_8be0(c, 0x08AB6310u, 0x089CF150u); }
SFA_FUNC(089DC1A8, step_with_8be0_6d30) { step_with_8be0(c, 0x08AB6D30u, 0x089DC1D4u); }

/* (obj, other): its +5 one up unless the other's +2 is below the object's +120. Two copies. */
static void up_5_unless_below_120(Cpu *c) {
    c->r[6] = *B(ARG(0) + 120);
    c->r[5] = (int32_t)S16(ARG(1) + 2) < (int32_t)c->r[6];
    if (c->r[5] != 0) return;
    c->r[5] = *B(ARG(0) + 5) + 1u;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
}
SFA_FUNC(089CFE58, up_5_unless_below_120_a) { up_5_unless_below_120(c); }
SFA_FUNC(089DC544, up_5_unless_below_120_b) { up_5_unless_below_120(c); }

/* (obj): landed (+75 below zero), its +82 cleared and +5 one up; then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D4B30, landed_up_5_then_21aa8) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(ARG(0) + 5);
        *H(ARG(0) + 82) = 0;
        c->r[5] += 1;
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
    }
    c->r[31] = 0x089D4B5Cu; f_08821AA8(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): moved by +96; once its +18 + 0x70 (as a half-word) reaches 609, its step becomes 2. */
SFA_FUNC(089D6370, obj_move_until_609) {
    c->r[6] = *W(ARG(0) + 96);
    c->r[5] = *W(ARG(0) + 16) + c->r[6];
    *W(ARG(0) + 16) = c->r[5];
    c->r[5] = ((uint32_t)S16(ARG(0) + 18) + 0x70) & 0xFFFF;
    c->r[5] = (int32_t)c->r[5] < 609;
    int inside = c->r[5] != 0;
    c->r[5] = 2;
    if (!inside) *B(ARG(0) + 4) = 2;
}

/* (obj): its step one up, +82 = its +73 - 1, +83 cleared, then 0x089DA5DC (0x20 frame; a3 left at
   obj + 0x52). */
SFA_FUNC(089D9E80, obj_next_step_82_from_73_b) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 4) + 1u;
    c->r[7] = (uint32_t)S8(ARG(0) + 73);
    *B(ARG(0) + 4) = (uint8_t)c->r[6];
    c->r[6] = c->r[7] - 1u;
    c->r[7] = ARG(0) + 0x52;
    *B(c->r[7]) = (uint8_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    *B(c->r[7] + 1) = 0;
    c->r[31] = 0x089D9EACu; f_089DA5DC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): +20 moved by +100, then 0x089DBEC0 and 0x08821AA8 (0x20 frame, s0). */
SFA_FUNC(089DBE0C, move_y_dbec0_then_21aa8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = *W(c->r[16] + 100);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = *W(c->r[16] + 20) + c->r[6];
    *W(c->r[16] + 20) = c->r[5];
    c->r[31] = 0x089DBE30u; f_089DBEC0(c);
    ARG(0) = c->r[16];
    c->r[31] = 0x089DBE38u; f_08821AA8(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its four speeds (+96..+108) scaled up by 256. */
SFA_FUNC(089DD3E0, obj_speeds_x256) {
    gaddr o = ARG(0);
    c->r[6] = *W(o + 100);
    c->r[7] = *W(o + 104);
    *W(o + 96) = *W(o + 96) << 8;
    *W(o + 100) = c->r[6] << 8;
    c->r[6] = *W(o + 108);
    *W(o + 104) = c->r[7] << 8;
    c->r[5] = c->r[6] << 8;
    *W(o + 108) = c->r[5];
}

void f_088054C8(Cpu *c); void f_0882E264(Cpu *c); void f_0885F050(Cpu *c);

/* Unless the byte at 0x08E7596D is set, it becomes -1 and task 3 starts at `routine` (0x088054C8)
   (0x20 frame). Two routines. */
static void start_task_3_once(Cpu *c, gaddr routine, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(0) = 0x08E75910u;
    c->r[5] = (uint32_t)S8(0x08E75910u + 93);
    *W(c->r[29] + 16) = c->r[31];
    int busy = c->r[5] != 0;
    c->r[5] = 0xFFFFFFFFu;
    if (!busy) {
        *B(0x08E75910u + 93) = 0xFF;
        ARG(0) = 3; ARG(1) = routine;
        c->r[31] = back; f_088054C8(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(0880ACE8, start_task_3_ad60) { start_task_3_once(c, 0x0880AD60u, 0x0880AD18u); }
SFA_FUNC(0880AD24, start_task_3_adf0) { start_task_3_once(c, 0x0880ADF0u, 0x0880AD54u); }

/* (obj): the round state's (0x092E1228) +36 cleared when it is -1, the object's +1 = 1, then
   0x0882E264 (0) (0x20 frame). */
SFA_FUNC(0882E228, round_36_reset_then_2e264) {
    c->r[29] -= 0x20;
    c->r[5] = 0x092E1228u;
    c->r[7] = (uint32_t)S8(0x092E1228u + 36);
    c->r[6] = 0xFFFFFFFFu;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[7] == 0xFFFFFFFFu) *B(0x092E1228u + 36) = 0;
    c->r[5] = 1;
    *B(ARG(0) + 1) = 1;
    ARG(0) = 0;
    c->r[31] = 0x0882E258u; f_0882E264(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): moved by +96 until its +18 is 0x100, then 0x088215C4 (0x20 frame). */
SFA_FUNC(0883F60C, move_x_to_100_then_215c4) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    c->r[6] = 0x100;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0x100) {
        c->r[6] = *W(ARG(0) + 96);
        c->r[5] = *W(ARG(0) + 16) + c->r[6];
        *W(ARG(0) + 16) = c->r[5];
    }
    c->r[31] = 0x0883F63Cu; f_088215C4(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): set up as a picture: +9, +12, +13 cleared, +24 = kind, +148 = 3, at (x, y) = (+18, +22),
   +84 = v. Seven copies. */
static void obj_picture(Cpu *c, uint32_t kind, uint32_t x, uint32_t y, uint32_t v) {
    gaddr o = ARG(0);
    *B(o + 9) = 0;
    *H(o + 24) = (uint16_t)kind;
    *B(o + 12) = 0;
    *B(o + 13) = 0;
    *W(o + 148) = 3;
    *H(o + 18) = (uint16_t)x;
    *H(o + 22) = (uint16_t)y;
    *H(o + 84) = (uint16_t)v;
    c->r[5] = y; c->r[6] = v;
}
SFA_FUNC(088418AC, obj_picture_a) { obj_picture(c, 5, 0x2C, 0x71, 0x1E); }
SFA_FUNC(088418E4, obj_picture_b) { obj_picture(c, 7, 0xC5, 0x8A, 0x24); }
SFA_FUNC(0884191C, obj_picture_c) { obj_picture(c, 7, 0x173, 0x8A, 0x25); }
SFA_FUNC(08841A40, obj_picture_d) { obj_picture(c, 5, 0x11C, 0x94, 0x42); }
SFA_FUNC(08841AD4, obj_picture_e) { obj_picture(c, 7, 0x11C, 0x50, 0x27); }
SFA_FUNC(08841B0C, obj_picture_f) { obj_picture(c, 7, 0x82, 0xB4, 0x67); }
SFA_FUNC(08841B44, obj_picture_g) { obj_picture(c, 7, 0x92, 0xB4, 0x8000); }

/* (obj): its +22 takes the half-word the byte at 0x0951CE40 picks at 0x08A12BC4, then 0x08821424
   (0x20 frame). */
SFA_FUNC(08841BDC, obj_22_from_2bc4_then_end) {
    c->r[29] -= 0x20;
    c->r[6] = 0x08A12BC4u;
    c->r[5] = (uint32_t)S16((uint32_t)S8(0x0951CE28u + 24) * 2u + 0x08A12BC4u);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    c->r[31] = 0x08841C0Cu; f_08821424(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): with its +772 clear, the routine its +416 record names at +124; otherwise 0x0885F050
   (0x20 frame). */
SFA_FUNC(0885EEB8, by_772) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 772);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = *W(*W(ARG(0) + 416) + 124);
        c->r[31] = 0x0885EEDCu; rt_call_indirect(c, c->r[5]);
    } else {
        c->r[31] = 0x0885EEF0u; f_0885F050(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +6 one up unless the round state's (0x092E1228) +28 is set, then 0x08861848 (0x20
   frame). */
SFA_FUNC(0885EF60, up_6_unless_round_28) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(0x092E1228u + 28);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 6) + 1u;
        *B(ARG(0) + 6) = (uint8_t)c->r[5];
    }
    c->r[31] = 0x0885EF90u; f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its owner (+92) restarted: steps (1, 1, 1, 0), +116 = 6, +135 (and the object's) and +579
   cleared, +82 = 100. */
SFA_FUNC(0886B2A4, owner_restart) {
    c->r[5] = *W(ARG(0) + 92);
    *B(c->r[5] + 4) = 1; *B(c->r[5] + 5) = 1; *B(c->r[5] + 6) = 1;
    c->r[6] = 6;
    *B(c->r[5] + 7) = 0;
    *B(c->r[5] + 116) = 6;
    *B(ARG(0) + 135) = 0;
    *B(c->r[5] + 135) = 0;
    ARG(0) = 0x64;
    *B(c->r[5] + 579) = 0;
    *H(c->r[5] + 82) = 0x64;
}

/* (fighter, n): unless its owner's (+92) +599 is set, 0x0887A10C (fighter, n) (0x20 frame; n left in
   v0 and a0). */
SFA_FUNC(08877F08, a10c_unless_owner_599) {
    c->r[29] -= 0x20;
    c->r[6] = *W(ARG(0) + 92);
    c->r[2] = ARG(1);
    c->r[6] = (uint32_t)S8(c->r[6] + 599);
    ARG(1) = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[2];
    if (c->r[6] == 0) {
        c->r[6] = ARG(0);
        ARG(0) = ARG(1);
        ARG(1) = c->r[6];
        c->r[31] = 0x08877F38u; f_0887A10C(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* Two ways out of a library routine with s0..s7, fp kept in a 0xD0 frame: -1 returned. */
static void lib_fail_frame_d0(Cpu *c) {
    c->r[2] = 0xFFFFFFFFu;
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 168 + 4u * (uint32_t)k);
    c->r[30] = *W(c->r[29] + 200);
    c->r[31] = *W(c->r[29] + 204);
    c->r[29] += 0xD0;
}
SFA_FUNC(089E298C, lib_fail_frame_d0_a) { lib_fail_frame_d0(c); }
SFA_FUNC(089E29C0, lib_fail_frame_d0_b) { lib_fail_frame_d0(c); }

void f_088A3AE0(Cpu *c); void f_0880ABD4(Cpu *c); void f_0887335C(Cpu *c); void f_0886B6A8(Cpu *c);
void f_088E0C6C(Cpu *c);

/* (obj): 0x088219B0, its step becomes 2 when bit 7 of its +75 is set, then 0x088215C4 (0x20 frame,
   s0). */
SFA_FUNC(0887FA0C, b0_step_2_if_75_then_215c4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0887FA20u; f_088219B0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80u;
    int set = ARG(0) != 0;
    ARG(0) = 2;
    if (set) *B(c->r[16] + 4) = 2;
    ARG(0) = c->r[16];
    c->r[31] = 0x0887FA3Cu; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its +82 count one down; at zero its +108 turns round and the count restarts at 0x40. */
SFA_FUNC(088839E8, obj_bob_108) {
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1u;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    if (c->r[5] != 0) return;
    c->r[6] = 0x40;
    c->r[5] = 0u - *W(ARG(0) + 108);
    *W(ARG(0) + 108) = c->r[5];
    *H(ARG(0) + 82) = 0x40;
}

SFA_FUNC(08884A30, obj_picture_h) { obj_picture(c, 7, 0xC5, 0xC4, 0x24); }
SFA_FUNC(08884A68, obj_picture_i) { obj_picture(c, 7, 0x173, 0xC4, 0x25); }
SFA_FUNC(08884AA0, obj_picture_j) { obj_picture(c, 5, 0x11C, 0x9C, 0x42); }
SFA_FUNC(08884B34, obj_picture_k) { obj_picture(c, 5, 0x60, 0x48, 0x6D); }
SFA_FUNC(08884C20, obj_picture_l) { obj_picture(c, 7, 0xC5, 0x44, 0x24); }
SFA_FUNC(08884C58, obj_picture_m) { obj_picture(c, 7, 0x173, 0x44, 0x25); }

/* The end of a routine with s0..s2 kept (0x20 frame; s0 a record, s2 a fighter): with bits 2..3 of
   a0, 0x088A3AE0 (s2, a0 as a half-word); then the record's byte at +6 + its +1 takes the fighter's
   +386. */
SFA_FUNC(088A3990, tail_a3ae0_note_386) {
    c->r[5] = ARG(0) & 0xC;
    int any = c->r[5] != 0;
    c->r[5] = ARG(0) & 0xFFFF;
    if (any) { ARG(0) = c->r[18]; c->r[31] = 0x088A39A4u; f_088A3AE0(c); }
    ARG(0) = c->r[16] + (uint32_t)S8(c->r[16] + 1);
    c->r[5] = (uint32_t)S8(c->r[18] + 386);
    *B(ARG(0) + 6) = (uint8_t)c->r[5];
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (obj, other): placed beside the other: facing as it faces (+11), at its +18 plus the offset the
   object's +78 picks at 0x08A3B0F8 (turned round when facing). */
SFA_FUNC(088BEF10, obj_beside_other) {
    c->r[7] = 0x08A3B0F8u;
    c->r[6] = (uint32_t)S8((uint32_t)S8(ARG(0) + 78) + 0x08A3B0F8u);
    c->r[7] = *B(ARG(1) + 11);
    *B(ARG(0) + 11) = (uint8_t)c->r[7];
    c->r[7] = *B(ARG(0) + 11);
    if (c->r[7] != 0) c->r[6] = 0u - c->r[6];
    ARG(1) = (uint32_t)S16(ARG(1) + 18) + c->r[6];
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
}

/* (obj): its +84 from the byte pair at `pair`: the first when its +3 is 1; otherwise the second,
   and +18 = 0x138. Two copies. */
static void obj_84_by_3(Cpu *c, gaddr pair) {
    c->r[6] = *B(ARG(0) + 3);
    c->r[7] = 1;
    c->r[5] = pair;
    if (c->r[6] == 1) {
        c->r[5] = *B(pair + 1);
        *H(ARG(0) + 84) = (uint16_t)c->r[5];
        return;
    }
    c->r[5] = *B(pair + 2);
    c->r[6] = 0x138;
    *H(ARG(0) + 84) = (uint16_t)c->r[5];
    *H(ARG(0) + 18) = 0x138;
}
SFA_FUNC(088C055C, obj_84_by_3_b47e) { obj_84_by_3(c, 0x08A3B47Eu); }
SFA_FUNC(088C1970, obj_84_by_3_b862) { obj_84_by_3(c, 0x08A3B862u); }

/* (obj): its step one up and the eight half-words at 0x08B02E3C cleared. */
SFA_FUNC(088C13D8, obj_next_step_clear_2e3c) {
    c->r[6] = 0x08B00000u;
    c->r[5] = *B(ARG(0) + 4) + 1u;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    ARG(0) = 0x08B02E3Cu;
    for (int i = 7; i >= 0; i--) *H(0x08B02E3Cu + 2u * (uint32_t)i) = 0;
}

/* (rec): +0 = 1, +2 = 2, +4 = 4, +6..+10 cleared, then 0x0880ABD4 (0x10 frame). */
SFA_FUNC(088D218C, rec_124_then_abd4) {
    c->r[29] -= 0x10;
    c->r[6] = 2;
    *H(ARG(0)) = 1;
    c->r[5] = 4;
    *H(ARG(0) + 2) = 2;
    *H(ARG(0) + 4) = 4;
    *H(ARG(0) + 6) = 0;
    *H(ARG(0) + 8) = 0;
    *W(c->r[29]) = c->r[31];
    *H(ARG(0) + 10) = 0;
    c->r[31] = 0x088D21BCu; f_0880ABD4(c);
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (fighter, n): 0x0887335C on its owner (+92), then 0x0886B6A8 (fighter, n) (0x20 frame, s0, s1). */
SFA_FUNC(088D2ED8, owner_7335c_then_b6a8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 92);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = ARG(1);
    c->r[31] = 0x088D2EF8u; f_0887335C(c);
    ARG(0) = c->r[16]; ARG(1) = c->r[17];
    c->r[31] = 0x088D2F04u; f_0886B6A8(c);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): a pending push at +76 is applied to +18 the way +11 faces (back when clear), then cleared. */
SFA_FUNC(088D3F24, obj_apply_push_76) {
    c->r[6] = (uint32_t)S8(ARG(0) + 76);
    if (c->r[6] == 0) return;
    c->r[7] = *B(ARG(0) + 11);
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    c->r[5] = c->r[7] != 0 ? c->r[5] + c->r[6] : c->r[5] - c->r[6];
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    *B(ARG(0) + 76) = 0;
}

/* The end of a routine with s0, s1 kept (0x20 frame): s0's +8 one up, s1's +46 cleared, 0x088E0C6C
   (0), s1's +28 one up; 0 returned. */
SFA_FUNC(088E288C, tail_counts_then_e0c6c) {
    c->r[5] = (uint32_t)S16(c->r[16] + 8) + 1u;
    ARG(0) = 0;
    *H(c->r[16] + 8) = (uint16_t)c->r[5];
    *B(c->r[17] + 46) = 0;
    c->r[31] = 0x088E28A4u; f_088E0C6C(c);
    ARG(0) = *H(c->r[17] + 28) + 1u;
    c->r[2] = 0;
    *H(c->r[17] + 28) = (uint16_t)ARG(0);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

SFA_FUNC(088F11A8, landed_turn_or_go_b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[6] = *B(ARG(0) + 11) ^ 1u;
        *B(ARG(0) + 11) = (uint8_t)c->r[6];
        c->r[31] = 0x088F11CCu; f_0886469C(c);
    } else {
        c->r[31] = 0x088F11E0u; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

void f_08862004(Cpu *c); void f_08902528(Cpu *c);

/* (fighter): landed (+75 below zero), it turns round (+11 flips) and 0x0886469C; otherwise
   0x08861848 (0x20 frame). */
static void landed_turn(Cpu *c, uint32_t back_land, uint32_t back_go) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[6] = *B(ARG(0) + 11) ^ 1u;
        *B(ARG(0) + 11) = (uint8_t)c->r[6];
        c->r[31] = back_land; f_0886469C(c);
    } else {
        c->r[31] = back_go; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(088F531C, landed_turn_c) { landed_turn(c, 0x088F5340u, 0x088F5354u); }
SFA_FUNC(088F5870, landed_turn_d) { landed_turn(c, 0x088F5894u, 0x088F58A8u); }
SFA_FUNC(088FB864, landed_turn_e) { landed_turn(c, 0x088FB888u, 0x088FB89Cu); }
SFA_FUNC(088FBAE8, landed_turn_f) { landed_turn(c, 0x088FBB0Cu, 0x088FBB20u); }
SFA_FUNC(0890823C, landed_turn_g) { landed_turn(c, 0x08908260u, 0x08908274u); }

/* (fighter): 0x0886469C when 0x08862004 answers yes, else 0x08861848 (0x20 frame, s0). */
static void by_62004(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = back; f_08862004(c);
    ARG(0) = c->r[16];
    if (c->r[2] != 0) { c->r[31] = back + 16; f_0886469C(c); }
    else { c->r[31] = back + 32; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
SFA_FUNC(088F56F0, by_62004_a) { by_62004(c, 0x088F5704u); }
SFA_FUNC(088FB940, by_62004_b) { by_62004(c, 0x088FB954u); }
SFA_FUNC(088FFCBC, by_62004_c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x088FFCD0u; f_08862004(c);
    ARG(0) = c->r[16];
    if (c->r[2] == 0) { c->r[31] = 0x088FFCE0u; f_08861848(c); }
    else { c->r[31] = 0x088FFCF0u; f_0886469C(c); }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +7 = 3, +82 = 10, it faces the way its +96 runs (when it runs), then 0x088616EC
   (fighter, 2) (0x20 frame). */
SFA_FUNC(088F5734, step_3_face_speed_then_616ec) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 7) = 3;
    c->r[5] = *W(ARG(0) + 96);
    c->r[6] = 10;
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = 10;
    if (c->r[5] != 0) {
        c->r[5] = (int32_t)c->r[5] < 0;
        *B(ARG(0) + 11) = (uint8_t)c->r[5];
    }
    ARG(1) = 2;
    c->r[31] = 0x088F5764u; f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +82 count one down; at zero its +7 becomes 4; then 0x08861848 (0x20 frame). Two
   copies. */
static void count_82_then_step_4(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1u;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if (c->r[5] == 0) { c->r[5] = 4; *B(ARG(0) + 7) = 4; }
    c->r[31] = back; f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(088F5770, count_82_then_step_4_a) { count_82_then_step_4(c, 0x088F57A0u); }
SFA_FUNC(088FB9C4, count_82_then_step_4_b) { count_82_then_step_4(c, 0x088FB9F4u); }

SFA_FUNC(088FBD04, up_6_unless_round_28_b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(0x092E1228u + 28);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 6) + 1u;
        *B(ARG(0) + 6) = (uint8_t)c->r[5];
    }
    c->r[31] = 0x088FBD34u; f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): landed (+75 below zero), its +7 one up and 0x088616EC (fighter, n); otherwise
   0x08861848 (0x20 frame). Two copies. */
static void landed_step_up_then_616ec(Cpu *c, uint32_t n, uint32_t back_land, uint32_t back_go) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[6] = *B(ARG(0) + 7) + 1u;
        ARG(1) = n;
        *B(ARG(0) + 7) = (uint8_t)c->r[6];
        c->r[31] = back_land; f_088616EC(c);
    } else {
        c->r[31] = back_go; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(088FEE38, landed_step_up_616ec_6) { landed_step_up_then_616ec(c, 6, 0x088FEE70u, 0x088FEE54u); }
SFA_FUNC(088FEFC8, landed_step_up_616ec_7) { landed_step_up_then_616ec(c, 7, 0x088FF000u, 0x088FEFE4u); }

/* (fighter): its +6 becomes 2 unless the round state's (0x092E1228) +36 or +28 is set; then
   0x08861848 (0x20 frame). */
SFA_FUNC(08901094, step_6_is_2_unless_round) {
    c->r[29] -= 0x20;
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(0x092E1228u + 36);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == 0) {
        c->r[5] = (uint32_t)S8(0x092E1228u + 28);
        int set = c->r[5] != 0;
        c->r[5] = 2;
        if (!set) *B(ARG(0) + 6) = 2;
    }
    c->r[31] = 0x089010C8u; f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* The end of a routine with s0, s1 kept (0x20 frame): s0's steps (1, 0, 7, 0), +236 = a0, +235 =
   s1, then 0x08902528 on it. */
SFA_FUNC(08901814, tail_steps_then_02528) {
    gaddr o = c->r[16];
    *B(o + 4) = 1; *B(o + 5) = 0;
    c->r[5] = 7;
    *B(o + 6) = 7; *B(o + 7) = 0;
    *B(o + 236) = (uint8_t)ARG(0);
    *B(o + 235) = (uint8_t)c->r[17];
    ARG(0) = o;
    c->r[31] = 0x0890183Cu; f_08902528(c);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): with its +77 set, its +7 one up and +82 = 30; then 0x08861848 (0x20 frame). */
SFA_FUNC(089077E4, step_up_30_if_77_then_61848) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        c->r[6] = 0x1E;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        *H(ARG(0) + 82) = 0x1E;
    }
    c->r[31] = 0x08907814u; f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +692 becomes the byte the low four bits of 0x08821368's answer pick at 0x08A5AC70
   (0x10 frame, s0 at +0). */
SFA_FUNC(0890DFCC, fighter_692_from_ac70) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0890DFE0u; f_08821368(c);
    c->r[5] = 0x08A5AC70u;
    ARG(0) = *B((c->r[2] & 0xF) + 0x08A5AC70u);
    *B(c->r[16] + 692) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29]); c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

/* (fighter): with bit 7 of its +75 (landed), +11 takes +697 and 0x0886469C; otherwise 0x08861848
   (0x20 frame). */
SFA_FUNC(08911D80, landed_face_697_or_go) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75) & 0x80u;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[6] = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 11) = (uint8_t)c->r[6];
        c->r[31] = 0x08911DA4u; f_0886469C(c);
    } else {
        c->r[31] = 0x08911DB8u; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(08912D94, by_62004_d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08912DA8u; f_08862004(c);
    ARG(0) = c->r[16];
    if (c->r[2] == 0) { c->r[31] = 0x08912DB8u; f_08861848(c); }
    else { c->r[31] = 0x08912DC8u; f_0886469C(c); }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
SFA_FUNC(0892E75C, by_62004_e) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0892E770u; f_08862004(c);
    ARG(0) = c->r[16];
    if (c->r[2] == 0) { c->r[31] = 0x0892E780u; f_08861848(c); }
    else { c->r[31] = 0x0892E790u; f_0886469C(c); }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): its +82 count one down; at zero its +7 goes one up and its x speeds (+96, +104) stop. */
SFA_FUNC(08912DD8, count_82_then_stop) {
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1u;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    if (c->r[5] != 0) return;
    c->r[5] = *B(ARG(0) + 7);
    *W(ARG(0) + 96) = 0;
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *W(ARG(0) + 104) = 0;
}

/* (obj): 0x08821424 when the bytes at 0x08E75930 and 0x08E75952 add up odd (0x20 frame). */
SFA_FUNC(08913C50, end_if_5930_odd) {
    c->r[29] -= 0x20;
    c->r[6] = *B(0x08E75910u + 32);
    c->r[5] = (c->r[6] + (uint32_t)S8(0x08E75910u + 66)) & 1;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = 0x08913C80u; f_08821424(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (a0, rec): a search of up to four steps from the rec's +40 (2 apart) for a0, as the original
   has it (it finds nothing it uses), then 0x0882324C (0x20 frame). */
SFA_FUNC(08917AD4, look_40_then_2324c) {
    c->r[29] -= 0x20;
    c->r[6] = *W(ARG(1) + 40);
    c->r[5] = 0;
    *W(c->r[29] + 16) = c->r[31];
    for (;;) {
        int found = c->r[6] == ARG(0);
        c->r[5] += 1;
        if (found) break;
        c->r[5] &= 0xFFFF;
        c->r[7] = (int32_t)c->r[5] < 4;
        c->r[6] += 2;
        if (c->r[7] == 0) break;
    }
    c->r[31] = 0x08917B04u; f_0882324C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): landed (+75 below zero), its owner's (+92) +656 and its own +235 and +7 cleared, then
   0x0886469C; otherwise 0x08861848 (0x20 frame). */
SFA_FUNC(0891A1B4, landed_reset_owner_656) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[6] = *W(ARG(0) + 92);
        *B(c->r[6] + 656) = 0;
        *B(ARG(0) + 235) = 0;
        *B(ARG(0) + 7) = 0;
        c->r[31] = 0x0891A1ECu; f_0886469C(c);
    } else {
        c->r[31] = 0x0891A1D0u; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): landed (+75 below zero), +0x33C, +7 and +235 cleared and 0x08864740; otherwise
   0x08861848 (0x20 frame; a1 left at fighter + 0x334). */
SFA_FUNC(0891AE20, landed_reset_33c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int landed = (int32_t)c->r[5] < 0;
    c->r[5] = ARG(0) + 0x334;
    if (landed) {
        *B(c->r[5] + 8) = 0;
        *B(ARG(0) + 7) = 0;
        *B(ARG(0) + 235) = 0;
        c->r[31] = 0x0891AE58u; f_08864740(c);
    } else {
        c->r[31] = 0x0891AE3Cu; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): landed (+75 below zero), +135 cleared and it turns round, then 0x0886469C; otherwise
   0x08861848 (0x20 frame). */
SFA_FUNC(0891BFA0, landed_turn_clear_135) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(ARG(0) + 11);
        *B(ARG(0) + 135) = 0;
        c->r[5] ^= 1;
        *B(ARG(0) + 11) = (uint8_t)c->r[5];
        c->r[31] = 0x0891BFD8u; f_0886469C(c);
    } else {
        c->r[31] = 0x0891BFBCu; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +7 one up, its owner's (+92) +656 cleared, +82 = 4, then 0x088616EC (fighter, 0x2A)
   (0x20 frame; a2 left at fighter + 0x52). */
SFA_FUNC(0891C350, step_up_owner_656_then_616ec) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1u;
    c->r[6] = *W(ARG(0) + 92);
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *B(c->r[6] + 656) = 0;
    c->r[5] = 4;
    c->r[6] = ARG(0) + 0x52;
    *B(c->r[6]) = 4;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x2A;
    c->r[31] = 0x0891C380u; f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): +696 = 1, then the handler its +7 picks from the table at 0x08A66CF4 (0x20 frame). */
SFA_FUNC(089203B4, mark_696_then_step_6cf4) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    c->r[6] = 1;
    *B(ARG(0) + 696) = 1;
    c->r[6] = 0x08A66CF4u;
    c->r[5] = *W((c->r[5] << 2) + 0x08A66CF4u);
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = 0x089203E4u; rt_call_indirect(c, c->r[5]);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(08923570, landed_turn_h) { landed_turn(c, 0x08923594u, 0x089235A8u); }
SFA_FUNC(08932694, landed_turn_i) { landed_turn(c, 0x089326B8u, 0x089326CCu); }

/* (fighter): unless its +77 is set, its +7 one up and +73 = 1; then 0x08861848 (0x20 frame). */
SFA_FUNC(08926A40, step_up_73_unless_77) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        c->r[6] = 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        *B(ARG(0) + 73) = 1;
    }
    c->r[31] = 0x08926A70u; f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): with bit 7 of its +75 (landed), its owner's (+92) +543 = 5 and `landed`; otherwise
   0x08861848 (0x20 frame; the owner left in a1). */
static void landed7_owner_543(Cpu *c, GuestFn landed, uint32_t back_land, uint32_t back_go) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 75) & 0x80u;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(ARG(0) + 92);
    if (c->r[6] != 0) {
        c->r[6] = 5;
        *B(c->r[5] + 543) = 5;
        c->r[31] = back_land; landed(c);
    } else {
        c->r[31] = back_go; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(08927B8C, landed7_owner_543_469c) { landed7_owner_543(c, f_0886469C, 0x08927BB0u, 0x08927BC4u); }
SFA_FUNC(08927D6C, landed7_owner_543_4740) { landed7_owner_543(c, f_08864740, 0x08927D90u, 0x08927DA4u); }

SFA_FUNC(0892E890, step_6_is_2_unless_round_b) {
    c->r[29] -= 0x20;
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(0x092E1228u + 36);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == 0) {
        c->r[5] = (uint32_t)S8(0x092E1228u + 28);
        int set = c->r[5] != 0;
        c->r[5] = 2;
        if (!set) *B(ARG(0) + 6) = 2;
    }
    c->r[31] = 0x0892E8C4u; f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): landed (+75 below zero), its owner's (+92) +543 = 5 and 0x0886469C; otherwise
   0x08861848 (0x20 frame). */
SFA_FUNC(08930D24, landed_owner_543_469c_c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *W(ARG(0) + 92);
        c->r[6] = 5;
        *B(c->r[5] + 543) = 5;
        c->r[31] = 0x08930D48u; f_0886469C(c);
    } else {
        c->r[31] = 0x08930D5Cu; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
