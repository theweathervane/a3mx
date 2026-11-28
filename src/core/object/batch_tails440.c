/* More small routines no scenario reaches, and ends of routines (entered by a jump from the routine
 * before them, inside its frame), written by reading the translations; most are fighters' and
 * objects' steps (batch_tails439.c has the first part). Checked with the snapshot test
 * (snaptest.c) from a fight's state.
 */
#include "step.h"
#include "../guest_mem.h"

void f_08862004(Cpu *c); void f_0886469C(Cpu *c); void f_08861848(Cpu *c); void f_08864740(Cpu *c);
void f_08821368(Cpu *c); void f_088616EC(Cpu *c); void f_0886CA2C(Cpu *c); void f_08861674(Cpu *c);
void f_0887684C(Cpu *c);

/* (fighter): 0x0886469C when 0x08862004 answers yes, else 0x08861848 (0x20 frame, s0). */
SFA_FUNC(08932A54, by_62004_f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08932A68u; f_08862004(c);
    ARG(0) = c->r[16];
    if (c->r[2] != 0) { c->r[31] = 0x08932A78u; f_0886469C(c); }
    else { c->r[31] = 0x08932A88u; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): its +692 becomes the signed byte the low four bits of 0x08821368's answer pick at
   0x08A6DCA4 (0x10 frame, s0 at +0). */
SFA_FUNC(08932B88, fighter_692_from_dca4) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08932B9Cu; f_08821368(c);
    c->r[5] = 0x08A6DCA4u;
    ARG(0) = (uint32_t)S8((c->r[2] & 0xF) + 0x08A6DCA4u);
    *B(c->r[16] + 692) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29]); c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

/* (fighter): its +6 one up unless the round state's (0x092E1228) +28 is set, then 0x08861848 (0x20
   frame). */
SFA_FUNC(08934388, up_6_unless_round_28_c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(0x092E1228u + 28);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 6) + 1u;
        *B(ARG(0) + 6) = (uint8_t)c->r[5];
    }
    c->r[31] = 0x089343B8u; f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): +696 = 1, then the handler its +7 picks from the table at 0x08A70728 (0x20 frame). */
SFA_FUNC(08934AC8, mark_696_then_step_0728) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *B(ARG(0) + 696) = 1;
    c->r[6] = 0x08A70728u;
    c->r[5] = *W((c->r[5] << 2) + 0x08A70728u);
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = 0x08934AF8u; rt_call_indirect(c, c->r[5]);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): +7 = 7, +73, +262, +16 and +20 cleared, +22 takes +132, then 0x088616EC (fighter,
   0x26) (0x20 frame). */
SFA_FUNC(08938C40, step_7_ground_then_616ec) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 7) = 7;
    *B(ARG(0) + 73) = 0;
    c->r[5] = (uint32_t)S16(ARG(0) + 132);
    *H(ARG(0) + 20) = 0;
    *H(ARG(0) + 16) = 0;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    *B(ARG(0) + 262) = 0;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x26;
    c->r[31] = 0x08938C70u; f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): landed (+75 below zero), it turns round (+11 flips) and `landed`; otherwise 0x08861848
   (0x20 frame). */
static void landed_turn_then(Cpu *c, GuestFn landed, uint32_t back_land, uint32_t back_go) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[6] = *B(ARG(0) + 11) ^ 1u;
        *B(ARG(0) + 11) = (uint8_t)c->r[6];
        c->r[31] = back_land; landed(c);
    } else {
        c->r[31] = back_go; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(08939390, landed_turn_j) { landed_turn_then(c, f_0886469C, 0x089393B4u, 0x089393C8u); }
SFA_FUNC(08940270, landed_turn_k) { landed_turn_then(c, f_0886469C, 0x08940294u, 0x089402A8u); }
SFA_FUNC(08947238, landed_turn_4740) { landed_turn_then(c, f_08864740, 0x0894725Cu, 0x08947270u); }

/* The end of a routine with the object in s0 (0x20 frame): steps (1, 0, 5, 0), then 0x0886CA2C (s0,
   2) and 0x08861674 (s0, 0x30). */
SFA_FUNC(0893CA14, tail_steps_105_ca2c_61674) {
    gaddr o = c->r[16];
    *B(o + 4) = 1; *B(o + 5) = 0;
    ARG(0) = 5;
    *B(o + 6) = 5; *B(o + 7) = 0;
    ARG(0) = o; ARG(1) = 2;
    c->r[31] = 0x0893CA38u; f_0886CA2C(c);
    ARG(0) = c->r[16]; ARG(1) = 0x30;
    c->r[31] = 0x0893CA44u; f_08861674(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its +82 count one down; at zero its +0 and step are 1 and +5..+7 cleared (a1 left 1). */
SFA_FUNC(0894192C, count_82_then_restart) {
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1u;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    int left = c->r[5] != 0;
    c->r[5] = 1;
    if (left) return;
    *B(ARG(0)) = 1;
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 5) = 0; *B(ARG(0) + 6) = 0; *B(ARG(0) + 7) = 0;
}

/* (obj): its +5 one up, then 0x0887684C (obj, 0x1F, or 0x18 when its +3 is clear) (0x20 frame). */
SFA_FUNC(089419AC, up_5_then_7684c_by_3) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = *B(ARG(0) + 3);
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    if (c->r[6] != 0) { ARG(1) = 0x1F; c->r[31] = 0x089419D0u; f_0887684C(c); }
    else { ARG(1) = 0x18; c->r[31] = 0x089419E4u; f_0887684C(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): unless its +77 is set, its +7 one up and +73 = 1; then 0x08861848 (0x20 frame). */
SFA_FUNC(08942B24, step_up_73_unless_77_b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        c->r[6] = 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        *B(ARG(0) + 73) = 1;
    }
    c->r[31] = 0x08942B54u; f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): landed (+75 below zero), its owner's (+92) +543 = 5 and 0x0886469C; otherwise
   0x08861848 (0x20 frame). */
SFA_FUNC(08945680, landed_owner_543_469c_d) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *W(ARG(0) + 92);
        c->r[6] = 5;
        *B(c->r[5] + 543) = 5;
        c->r[31] = 0x089456A4u; f_0886469C(c);
    } else {
        c->r[31] = 0x089456B8u; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): +7 = 1, then 0x0886CA2C (fighter, 3) and 0x088616EC (fighter, n) (0x20 frame, s0).
   Three copies. */
static void step_1_ca2c_3_then_616ec(Cpu *c, uint32_t n, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 7) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = 3;
    c->r[31] = back; f_0886CA2C(c);
    ARG(0) = c->r[16]; ARG(1) = n;
    c->r[31] = back + 12; f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
SFA_FUNC(089464FC, step_1_ca2c_then_616ec_3a_a) { step_1_ca2c_3_then_616ec(c, 0x3A, 0x08946520u); }
SFA_FUNC(08946740, step_1_ca2c_then_616ec_3a_b) { step_1_ca2c_3_then_616ec(c, 0x3A, 0x08946764u); }
SFA_FUNC(089469C4, step_1_ca2c_then_616ec_3e) { step_1_ca2c_3_then_616ec(c, 0x3E, 0x089469E8u); }

/* (fighter): its +6 becomes 2 unless the round state's (0x092E1228) +36 or +28 is set; then
   0x08861848 (0x20 frame). */
SFA_FUNC(089472DC, step_6_is_2_unless_round_c) {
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
    c->r[31] = 0x08947310u; f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj, other): placed at the other's (+18, +22); with its +3 set, 12 back and 6 down from there. */
SFA_FUNC(0894CFA0, obj_at_other) {
    c->r[6] = (uint32_t)S16(ARG(1) + 18);
    c->r[7] = *B(ARG(0) + 3);
    *H(ARG(0) + 18) = (uint16_t)c->r[6];
    c->r[5] = (uint32_t)S16(ARG(1) + 22);
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    if (c->r[7] == 0) return;
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    c->r[6] = (uint32_t)S16(ARG(0) + 22);
    c->r[5] -= 12;
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = c->r[6] + 6;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
}

void f_0882196C(Cpu *c); void f_08821330(Cpu *c); void f_0886163C(Cpu *c);

/* (obj, n): its +78 = 5, then 0x0882196C on (obj, the 8-byte entry n of the list the word at
   0x08A768D4 points to) (0x20 frame). */
SFA_FUNC(0894D034, set_78_then_1196c_entry) {
    c->r[29] -= 0x20;
    c->r[6] = 5;
    *B(ARG(0) + 78) = 5;
    c->r[6] = *W(0x08A768A8u + 44);
    ARG(1) = (uint32_t)(int32_t)(int16_t)ARG(1) << 3;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = c->r[6] + ARG(1);
    c->r[31] = 0x0894D064u; f_0882196C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +6 becomes 2 unless the round state's (0x092E1228) +36 or +28 is set; then
   0x08861848 (0x20 frame). */
SFA_FUNC(0894EB5C, step_6_is_2_unless_round_d) {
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
    c->r[31] = 0x0894EB90u; f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848, then its +7 one up unless its +77 is set (0x20 frame, s0). */
SFA_FUNC(08959D8C, go_then_step_up_unless_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08959DA0u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848 twice when its +373 is clear and its +760 has any bit (0x20 frame, s0). */
SFA_FUNC(0895A754, go_twice_on_760) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = *H(c->r[16] + 760);
        if (ARG(0) != 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x0895A780u; f_08861848(c);
            ARG(0) = c->r[16]; c->r[31] = 0x0895A788u; f_08861848(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): steps (1, 0, 7, 3), +236 = 12, +656 cleared, its owner's (+92) +235 = 1. */
SFA_FUNC(0895C9D0, obj_steps_1073_12) {
    c->r[5] = *W(ARG(0) + 92);
    *B(ARG(0) + 4) = 1; *B(ARG(0) + 5) = 0;
    c->r[7] = 3;
    *B(ARG(0) + 6) = 7;
    c->r[6] = 12;
    *B(ARG(0) + 7) = 3;
    *B(ARG(0) + 236) = 12;
    *B(ARG(0) + 656) = 0;
    ARG(0) = 1;
    *B(c->r[5] + 235) = 1;
}

/* (fighter): +7 = 11, speeds cleared but +108 = -0x5800, +591 cleared, then 0x0886163C (fighter,
   0x21) (0x20 frame). */
SFA_FUNC(0895FBF8, step_11_fall_then_6163c) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 7) = 11;
    *W(ARG(0) + 96) = 0;
    *W(ARG(0) + 104) = 0;
    c->r[5] = 0xFFFFA800u;
    *W(ARG(0) + 100) = 0;
    *W(ARG(0) + 108) = 0xFFFFA800u;
    *B(ARG(0) + 591) = 0;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x21;
    c->r[31] = 0x0895FC28u; f_0886163C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): the handler bits 4..5 of its +78 pick from the table at 0x08A85C5C (0x20 frame). */
SFA_FUNC(0895FCC4, step_by_78_5c5c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)((int32_t)((uint32_t)S8(ARG(0) + 78) & 0x30u) >> 4) << 2;
    c->r[6] = 0x08A85C5Cu;
    c->r[5] = *W(c->r[5] + 0x08A85C5Cu);
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = 0x0895FCF4u; rt_call_indirect(c, c->r[5]);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its +18 less 384 and less the +18 of what 0x08821330 answers, as a signed half-word (0x20
   frame, s0). */
SFA_FUNC(0895FE94, x_distance_to_21330_less_180) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0895FEA8u; f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    ARG(1) = (uint32_t)S16(c->r[2] + 18);
    ARG(0) = ARG(0) - ARG(1) + 0xFFFFFE80u;
    c->r[2] = (uint32_t)(int32_t)(int16_t)ARG(0);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): unless its +77 is set, its +7 one up and +73 = 1; then 0x08861848 (0x20 frame). */
static void step_up_73_unless_77(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        c->r[6] = 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        *B(ARG(0) + 73) = 1;
    }
    c->r[31] = back; f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(08960424, step_up_73_unless_77_c) { step_up_73_unless_77(c, 0x08960454u); }
SFA_FUNC(089684A8, step_up_73_unless_77_d) { step_up_73_unless_77(c, 0x089684D8u); }

SFA_FUNC(08960D24, by_62004_g) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08960D38u; f_08862004(c);
    ARG(0) = c->r[16];
    if (c->r[2] != 0) { c->r[31] = 0x08960D48u; f_0886469C(c); }
    else { c->r[31] = 0x08960D58u; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* How many of the two fighters (0x092E3EA0, 0x092E4338) have 10 at +338: the first sets v0 to 1 (v0
   is left as it was when it does not), the second adds one. */
SFA_FUNC(08961384, count_338_is_10) {
    c->r[5] = (uint32_t)S8(0x092E3EA0u + 338);
    ARG(0) = 10;
    if (c->r[5] == 10) c->r[2] = 1;
    c->r[5] = (uint32_t)S8(0x092E4338u + 338);
    if (c->r[5] == 10) c->r[2] += 1;
}

/* (obj): its step one up, +9, +72 and +15 = 1, +24 from its owner's (+88) +24, +86 = 5. */
SFA_FUNC(08966414, obj_next_step_from_owner) {
    gaddr o = ARG(0);
    c->r[6] = *W(o + 88);
    c->r[5] = *B(o + 4) + 1u;
    c->r[7] = 1;
    *B(o + 4) = (uint8_t)c->r[5];
    *B(o + 9) = 1; *B(o + 72) = 1; *B(o + 15) = 1;
    c->r[5] = *H(c->r[6] + 24);
    c->r[6] = 5;
    *H(o + 24) = (uint16_t)c->r[5];
    *H(o + 86) = 5;
}

/* (obj): 0x08861848, then 0x0886469C when bit 7 of the byte +1 of its +28 record is set (0x20
   frame, s0). */
SFA_FUNC(0896BD68, go_then_469c_by_28) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0896BD7Cu; f_08861848(c);
    ARG(0) = (uint32_t)S8(*W(c->r[16] + 28) + 1) & 0x80u;
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0896BD98u; f_0886469C(c); }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(0896C17C, mark_696_then_step_dda4) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *B(ARG(0) + 696) = 1;
    c->r[6] = 0x08A8DDA4u;
    c->r[5] = *W((c->r[5] << 2) + 0x08A8DDA4u);
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = 0x0896C1ACu; rt_call_indirect(c, c->r[5]);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its +82 count one down; below zero its step becomes 2, otherwise +16 moves by +96. */
SFA_FUNC(0897079C, count_82_move_or_step_2) {
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1u;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    int over = (int32_t)c->r[5] < 0;
    c->r[5] = 2;
    if (over) { *B(ARG(0) + 4) = 2; return; }
    c->r[6] = *W(ARG(0) + 96);
    c->r[5] = *W(ARG(0) + 16) + c->r[6];
    *W(ARG(0) + 16) = c->r[5];
}

/* (fighter): its +692 becomes the byte the low four bits of 0x08821368's answer pick at 0x08A8FF3C
   (0x10 frame, s0 at +0). */
SFA_FUNC(089720F0, fighter_692_from_ff3c) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08972104u; f_08821368(c);
    c->r[5] = 0x08A8FF3Cu;
    ARG(0) = *B((c->r[2] & 0xF) + 0x08A8FF3Cu);
    *B(c->r[16] + 692) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29]); c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

/* (fighter): its +82 count one down; at zero +7 = 5 and 0x088616EC (fighter, 0x1D) (0x20 frame). */
SFA_FUNC(08975284, count_82_then_step_5_616ec) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1u;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if (c->r[5] == 0) {
        *B(ARG(0) + 7) = 5;
        ARG(1) = 0x1D;
        c->r[31] = 0x089752B4u; f_088616EC(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

void f_0886DB2C(Cpu *c);

SFA_FUNC(08975EE8, by_62004_h) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08975EFCu; f_08862004(c);
    ARG(0) = c->r[16];
    if (c->r[2] != 0) { c->r[31] = 0x08975F0Cu; f_0886469C(c); }
    else { c->r[31] = 0x08975F1Cu; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +236 = 4, +7 = 3, +96 = 0x60000, +104 = -0x8000, then 0x088616EC (fighter, 2) (0x20
   frame). */
SFA_FUNC(08977BF8, step_3_dash_then_616ec) {
    c->r[29] -= 0x20;
    c->r[5] = 4; c->r[6] = 3;
    *B(ARG(0) + 236) = 4;
    *B(ARG(0) + 7) = 3;
    c->r[5] = 0x60000; c->r[6] = 0xFFFF8000u;
    *W(ARG(0) + 96) = 0x60000;
    *W(ARG(0) + 104) = 0xFFFF8000u;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 2;
    c->r[31] = 0x08977C28u; f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): with bit 7 of its +75 (landed), +7 = 2 and 0x088616EC (fighter, 0x1D); otherwise
   0x08861848 (0x20 frame). */
SFA_FUNC(0897843C, landed7_step_2_then_616ec) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75) & 0x80u;
    *W(c->r[29] + 16) = c->r[31];
    int landed = c->r[5] != 0;
    c->r[5] = 2;
    if (landed) {
        *B(ARG(0) + 7) = 2;
        ARG(1) = 0x1D;
        c->r[31] = 0x08978474u; f_088616EC(c);
    } else {
        c->r[31] = 0x0897845Cu; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its +82 count one down; at zero its +5 goes one up and the count restarts at 16. */
SFA_FUNC(08979A50, count_82_then_up_5) {
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1u;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    if (c->r[5] != 0) return;
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = 0x10;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    *H(ARG(0) + 82) = 0x10;
}

/* (fighter): its +692 becomes the byte the low four bits of 0x08821368's answer pick at 0x08A92438
   (0x10 frame, s0 at +0). */
SFA_FUNC(0897A298, fighter_692_from_2438) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0897A2ACu; f_08821368(c);
    c->r[5] = 0x08A92438u;
    ARG(0) = *B((c->r[2] & 0xF) + 0x08A92438u);
    *B(c->r[16] + 692) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29]); c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

/* (fighter): with bit 7 of its +75 (landed), +11 takes +697 and `landed`; otherwise 0x08861848 (0x20
   frame). */
static void landed7_face(Cpu *c, GuestFn landed, uint32_t back_land, uint32_t back_go) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75) & 0x80u;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[6] = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 11) = (uint8_t)c->r[6];
        c->r[31] = back_land; landed(c);
    } else {
        c->r[31] = back_go; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(0897B3B0, landed7_face_469c_a) { landed7_face(c, f_0886469C, 0x0897B3D4u, 0x0897B3E8u); }
SFA_FUNC(0897C69C, landed7_face_469c_b) { landed7_face(c, f_0886469C, 0x0897C6C0u, 0x0897C6D4u); }
SFA_FUNC(0897C744, landed7_face_4740_a) { landed7_face(c, f_08864740, 0x0897C768u, 0x0897C77Cu); }
SFA_FUNC(0897C80C, landed7_face_469c_c) { landed7_face(c, f_0886469C, 0x0897C830u, 0x0897C844u); }
SFA_FUNC(0897C8DC, landed7_face_4740_b) { landed7_face(c, f_08864740, 0x0897C900u, 0x0897C914u); }
SFA_FUNC(0897CD74, landed7_face_4740_c) { landed7_face(c, f_08864740, 0x0897CD98u, 0x0897CDACu); }
SFA_FUNC(0897D54C, landed7_face_469c_d) { landed7_face(c, f_0886469C, 0x0897D570u, 0x0897D584u); }
SFA_FUNC(0897D960, landed7_face_469c_e) { landed7_face(c, f_0886469C, 0x0897D984u, 0x0897D998u); }
SFA_FUNC(0897DDA4, landed7_face_469c_f) { landed7_face(c, f_0886469C, 0x0897DDC8u, 0x0897DDDCu); }
SFA_FUNC(0897FFB0, landed7_face_469c_g) { landed7_face(c, f_0886469C, 0x0897FFD4u, 0x0897FFE8u); }

/* (fighter): 0x0886CA2C (fighter, 2), +7 = 2 and +235 cleared, then 0x08861674 (fighter, 0x22)
   (0x20 frame, s0). */
SFA_FUNC(0897B6EC, ca2c_step_2_then_61674) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = 2;
    c->r[31] = 0x0897B704u; f_0886CA2C(c);
    ARG(0) = 2;
    *B(c->r[16] + 7) = 2;
    *B(c->r[16] + 235) = 0;
    ARG(0) = c->r[16]; ARG(1) = 0x22;
    c->r[31] = 0x0897B71Cu; f_08861674(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): its +7 one up, then 0x088616EC (fighter, 0x1B), 0x0886DB2C and 0x08861848 (0x20 frame,
   s0). */
SFA_FUNC(0897CBBC, step_up_616ec_db2c_61848) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = 0x1B;
    c->r[31] = 0x0897CBE0u; f_088616EC(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0897CBE8u; f_0886DB2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0897CBF0u; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +7, +197, +696 and +573 cleared, +196 = 3, +543 = 5, then 0x0886163C (fighter, 16)
   (0x20 frame). */
SFA_FUNC(0897EDA0, restart_3_then_6163c_10) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 196) = 3;
    *B(ARG(0) + 197) = 0;
    *B(ARG(0) + 696) = 0;
    c->r[5] = 5;
    *B(ARG(0) + 573) = 0;
    *B(ARG(0) + 543) = 5;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x10;
    c->r[31] = 0x0897EDD0u; f_0886163C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

void f_088768F0(Cpu *c); void f_08821424(Cpu *c); void f_08994C34(Cpu *c);

/* (obj): its +82 count one down; at zero its +0 and step are 1 and +5..+7 cleared (a1 left 1). */
SFA_FUNC(08980794, count_82_then_restart_b) {
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1u;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    int left = c->r[5] != 0;
    c->r[5] = 1;
    if (left) return;
    *B(ARG(0)) = 1;
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 5) = 0; *B(ARG(0) + 6) = 0; *B(ARG(0) + 7) = 0;
}

/* (obj): with bit 7 of its +75 (landed), its steps become (3, 0, 0, 0); then 0x088768F0 (0x20
   frame). */
SFA_FUNC(08980844, landed7_steps_3_then_768f0) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75) & 0x80u;
    *W(c->r[29] + 16) = c->r[31];
    int landed = c->r[5] != 0;
    c->r[5] = 3;
    if (landed) {
        *B(ARG(0) + 4) = 3;
        *B(ARG(0) + 5) = 0; *B(ARG(0) + 6) = 0; *B(ARG(0) + 7) = 0;
    }
    c->r[31] = 0x08980874u; f_088768F0(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 0x08821424 when the bytes at 0x08E75930 and 0x08E75952 add up odd (0x20 frame). */
SFA_FUNC(089826D0, end_if_5930_odd_b) {
    c->r[29] -= 0x20;
    c->r[6] = *B(0x08E75910u + 32);
    c->r[5] = (c->r[6] + (uint32_t)S8(0x08E75910u + 66)) & 1;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = 0x08982700u; f_08821424(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +7 one up, speeds cleared but +108 = -0x4800, then 0x088616EC (fighter, 0x20)
   (0x20 frame). */
SFA_FUNC(08985514, step_up_fall_then_616ec) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *W(ARG(0) + 104) = 0;
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *W(ARG(0) + 100) = 0;
    c->r[5] = 0xFFFFB800u;
    *W(ARG(0) + 96) = 0;
    *W(ARG(0) + 108) = 0xFFFFB800u;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x20;
    c->r[31] = 0x08985544u; f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848, then its +7 one up when its +77 is set (0x20 frame, s0). */
SFA_FUNC(08986090, go_then_step_up_if_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089860A4u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): a pending push at +76 is applied to +18 the way +11 faces (back when clear), then cleared. */
SFA_FUNC(08989CF4, obj_apply_push_76_b) {
    c->r[6] = (uint32_t)S8(ARG(0) + 76);
    if (c->r[6] == 0) return;
    c->r[7] = *B(ARG(0) + 11);
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    c->r[5] = c->r[7] != 0 ? c->r[5] + c->r[6] : c->r[5] - c->r[6];
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    *B(ARG(0) + 76) = 0;
}

/* (obj): knocked back away from where it faces: +96 = 0x38000 and +104 = -0x1800 when its +11 is
   set, else +96 = -0x38000 and +104 = 0x1800. */
SFA_FUNC(0898BCDC, obj_knock_back) {
    c->r[5] = *B(ARG(0) + 11);
    if (c->r[5] == 0) {
        c->r[5] = 0xFFFC8000u; c->r[6] = 0x1800;
    } else {
        c->r[5] = 0x38000; c->r[6] = 0xFFFFE800u;
    }
    *W(ARG(0) + 96) = c->r[5];
    *W(ARG(0) + 104) = c->r[6];
}

/* (fighter): `yes` when 0x08862004 answers yes, else 0x08861848 (0x20 frame, s0). */
static void by_62004_then(Cpu *c, GuestFn yes, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = back; f_08862004(c);
    ARG(0) = c->r[16];
    if (c->r[2] == 0) { c->r[31] = back + 16; f_08861848(c); }
    else { c->r[31] = back + 32; yes(c); }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
SFA_FUNC(0898CF04, by_62004_i) { by_62004_then(c, f_0886469C, 0x0898CF18u); }
SFA_FUNC(0899CA38, by_62004_j) { by_62004_then(c, f_0886469C, 0x0899CA4Cu); }
SFA_FUNC(0899CC48, by_62004_4740) { by_62004_then(c, f_08864740, 0x0899CC5Cu); }

/* (obj): its +83 count one down; at zero its +108 turns round and the count restarts at 0x20 (a1
   left at obj + 0x52). */
SFA_FUNC(0898D548, obj_bob_83) {
    c->r[5] = ARG(0) + 0x52;
    c->r[6] = *B(c->r[5] + 1) - 1u;
    *B(c->r[5] + 1) = (uint8_t)c->r[6];
    c->r[6] &= 0xFF;
    if (c->r[6] != 0) return;
    c->r[7] = 0x20;
    c->r[6] = 0u - *W(ARG(0) + 108);
    *W(ARG(0) + 108) = c->r[6];
    *B(c->r[5] + 1) = 0x20;
}

/* (obj): moved by +96; its +82 count one down, and below zero its step becomes 2. */
SFA_FUNC(0898E250, move_x_count_82_then_step_2) {
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = (uint32_t)S16(ARG(0) + 82);
    c->r[5] = *W(ARG(0) + 16) + c->r[6];
    c->r[6] = c->r[7] - 1u;
    *W(ARG(0) + 16) = c->r[5];
    c->r[5] = (uint32_t)(int32_t)(int16_t)c->r[6];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if ((int32_t)c->r[5] >= 0) return;
    c->r[5] = 2;
    *B(ARG(0) + 4) = 2;
}

/* (obj): its +82 count one down; below zero its +5 goes one up and the count restarts at 31. */
SFA_FUNC(0898E2BC, count_82_then_up_5_31) {
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1u;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    if ((int32_t)c->r[5] >= 0) return;
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = 0x1F;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    *H(ARG(0) + 82) = 0x1F;
}

/* (fighter): its +6 one up unless the round state's (0x092E1228) +28 is set, then 0x08861848 (0x20
   frame). Two copies. */
static void up_6_unless_round_28(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(0x092E1228u + 28);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 6) + 1u;
        *B(ARG(0) + 6) = (uint8_t)c->r[5];
    }
    c->r[31] = back; f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(08992B18, up_6_unless_round_28_d) { up_6_unless_round_28(c, 0x08992B48u); }
SFA_FUNC(08998E68, up_6_unless_round_28_e) { up_6_unless_round_28(c, 0x08998E98u); }

/* How many of the two fighters (0x092E3EA0, 0x092E4338) have 10 at +338 (v0 left as it was when the
   first has not). Two copies. */
static void count_338_is_10_of(Cpu *c) {
    c->r[5] = (uint32_t)S8(0x092E3EA0u + 338);
    ARG(0) = 10;
    if (c->r[5] == 10) c->r[2] = 1;
    c->r[5] = (uint32_t)S8(0x092E4338u + 338);
    if (c->r[5] == 10) c->r[2] += 1;
}
SFA_FUNC(08992DA0, count_338_is_10_b) { count_338_is_10_of(c); }
SFA_FUNC(089990A8, count_338_is_10_c) { count_338_is_10_of(c); }

/* The end of a routine with the object in s0 (0x20 frame): steps (1, 0, 7, 0), +236 = 9, +235 = a0,
   then 0x08994C34 on it. */
SFA_FUNC(08993ED0, tail_steps_9_then_94c34) {
    gaddr o = c->r[16];
    *B(o + 4) = 1; *B(o + 5) = 0; *B(o + 6) = 7; *B(o + 7) = 0;
    c->r[5] = 9;
    *B(o + 236) = 9;
    *B(o + 235) = (uint8_t)ARG(0);
    ARG(0) = o;
    c->r[31] = 0x08993EFCu; f_08994C34(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

void f_0887C614(Cpu *c); void f_0882324C(Cpu *c);

/* (fighter): its +7 one up, bits 10..13 set in its +82, +11 takes +697, then 0x0886163C (fighter,
   0) (0x20 frame). */
SFA_FUNC(0899CD2C, step_up_82_3c00_then_6163c) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1u;
    c->r[6] = (uint32_t)S16(ARG(0) + 82);
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = c->r[6] | 0x3C00u;
    c->r[6] = (uint32_t)S8(ARG(0) + 697);
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    *B(ARG(0) + 11) = (uint8_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0;
    c->r[31] = 0x0899CD5Cu; f_0886163C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +692 becomes the signed byte the low four bits of 0x08821368's answer pick in
   `table` (0x10 frame, s0 at +0). Several tables. */
static void fighter_692_from_s8(Cpu *c, gaddr table, uint32_t back) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = back; f_08821368(c);
    c->r[5] = table;
    ARG(0) = (uint32_t)S8((c->r[2] & 0xF) + table);
    *B(c->r[16] + 692) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29]); c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}
SFA_FUNC(0899DC1C, fighter_692_from_be54) { fighter_692_from_s8(c, 0x08A9BE54u, 0x0899DC30u); }
SFA_FUNC(089A2824, fighter_692_from_d488) { fighter_692_from_s8(c, 0x08A9D488u, 0x089A2838u); }
SFA_FUNC(089A8684, fighter_692_from_e93c) { fighter_692_from_s8(c, 0x08A9E93Cu, 0x089A8698u); }

SFA_FUNC(0899E9C4, obj_apply_push_76_c) {
    c->r[6] = (uint32_t)S8(ARG(0) + 76);
    if (c->r[6] == 0) return;
    c->r[7] = *B(ARG(0) + 11);
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    c->r[5] = c->r[7] != 0 ? c->r[5] + c->r[6] : c->r[5] - c->r[6];
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    *B(ARG(0) + 76) = 0;
}

/* (fighter): with its +77 set, it and +123 are cleared and +7 goes one up; then 0x08861848 (0x20
   frame). */
SFA_FUNC(089A13A4, done_77_step_up_clear_123) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 7);
        *B(ARG(0) + 77) = 0;
        c->r[5] += 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        *B(ARG(0) + 123) = 0;
    }
    c->r[31] = 0x089A13D4u; f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089A51C0, landed_turn_l) { landed_turn_then(c, f_0886469C, 0x089A51E4u, 0x089A51F8u); }
SFA_FUNC(089AEC80, landed_turn_m) { landed_turn_then(c, f_0886469C, 0x089AECA4u, 0x089AECB8u); }
SFA_FUNC(089AEF04, landed_turn_n) { landed_turn_then(c, f_0886469C, 0x089AEF28u, 0x089AEF3Cu); }

/* (fighter): 0x0886469C when 0x08862004 answers yes, else 0x08861848 (0x20 frame, s0). */
static void by_62004_yes_first(Cpu *c, uint32_t back) {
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
SFA_FUNC(089A827C, by_62004_k) { by_62004_yes_first(c, 0x089A8290u); }
SFA_FUNC(089AED5C, by_62004_l) { by_62004_yes_first(c, 0x089AED70u); }

/* (fighter): +573 = 2, then the handler its +692 picks from the table at 0x08A9E920 (0x20 frame). */
SFA_FUNC(089A8648, mark_573_then_step_e920) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 692);
    *B(ARG(0) + 573) = 2;
    c->r[6] = 0x08A9E920u;
    c->r[5] = *W((c->r[5] << 2) + 0x08A9E920u);
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = 0x089A8678u; rt_call_indirect(c, c->r[5]);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +7 one up, +820 and +82 = 60, +11 takes +697, then 0x0886163C (fighter, 0) (0x20
   frame). */
SFA_FUNC(089A88DC, step_up_820_60_then_6163c) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[6] = 0x3C;
    c->r[5] = (uint32_t)S8(ARG(0) + 697);
    *W(ARG(0) + 820) = 0x3C;
    *H(ARG(0) + 82) = 0x3C;
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0;
    c->r[31] = 0x089A890Cu; f_0886163C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): on the ground: +235 and +73 cleared, +22 takes +132, then 0x0887C614 and 0x08864740
   (0x20 frame, s0). */
SFA_FUNC(089AC1FC, ground_then_c614_4740) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    *B(c->r[16] + 235) = 0;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *B(c->r[16] + 73) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089AC224u; f_0887C614(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089AC22Cu; f_08864740(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): its +82 count one down; at zero its +7 becomes 4; then 0x08861848 (0x20 frame). */
SFA_FUNC(089AEDE0, count_82_then_step_4_c) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1u;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if (c->r[5] == 0) { c->r[5] = 4; *B(ARG(0) + 7) = 4; }
    c->r[31] = 0x089AEE10u; f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089AF120, up_6_unless_round_28_f) { up_6_unless_round_28(c, 0x089AF150u); }

/* (fighter): 0x08861848 twice when its +373 is clear and its +760 has any bit (0x20 frame, s0). */
SFA_FUNC(089B2A9C, go_twice_on_760_b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = *H(c->r[16] + 760);
        if (ARG(0) != 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x089B2AC8u; f_08861848(c);
            ARG(0) = c->r[16]; c->r[31] = 0x089B2AD0u; f_08861848(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its owner's (+88) +40, or else +44, cleared where it holds the object, then 0x0882324C
   (0x20 frame). */
SFA_FUNC(089B7AD4, owner_forget_40_or_44) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = *W(c->r[5] + 40);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == ARG(0)) *W(c->r[5] + 40) = 0;
    else {
        c->r[6] = *W(c->r[5] + 44);
        if (c->r[6] == ARG(0)) *W(c->r[5] + 44) = 0;
    }
    c->r[31] = 0x089B7B08u; f_0882324C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

void f_0886D468(Cpu *c); void f_088370D8(Cpu *c); void f_088D31AC(Cpu *c); void f_088D3EC0(Cpu *c);
void f_089D8C40(Cpu *c); void f_08821AA8(Cpu *c); void f_088215C4(Cpu *c);

/* The loop and end of a routine that turns a string round in place (s1 the string, s0 counting
   up from the front, a3 down from the back; 0x20 frame, s0, s1 and the return address kept): the
   two ends swapped until they meet; the string returned. */
SFA_FUNC(0880A68C, tail_string_reverse_loop) {
    do {
        ARG(0) = c->r[16] + c->r[17];
        ARG(1) = ARG(3) + c->r[17];
        ARG(2) = (uint32_t)S8(ARG(0));
        c->r[8] = (uint32_t)S8(ARG(1));
        c->r[16] += 1;
        *B(ARG(0)) = (uint8_t)c->r[8];
        ARG(3) -= 1;
        ARG(0) = (int32_t)c->r[16] < (int32_t)ARG(3);
        *B(ARG(1)) = (uint8_t)ARG(2);
    } while (ARG(0) != 0);
    c->r[2] = c->r[17];
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (rec, mask): 0 when the rec's kind (+0) is 0; otherwise its +12 masked by mask | 0x80 (mask |
   0x280 for kind 2), as a half-word. */
SFA_FUNC(088331E4, rec_bits_by_kind) {
    c->r[6] = *H(ARG(0));
    ARG(1) &= 0xFFFF;
    c->r[2] = 0;
    if (c->r[6] == 0) return;
    c->r[7] = 2;
    ARG(1) = (c->r[6] == 2 ? ARG(1) | 0x280u : ARG(1) | 0x80u) & 0xFFFF;
    c->r[2] = *W(ARG(0) + 12) & ARG(1);
}

/* (fighter): its +7 one up, 0x088616EC (fighter, 4), then +262 = 1 (0x20 frame, s0). */
SFA_FUNC(089BABB4, step_up_616ec_4_then_262) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = 4;
    c->r[31] = 0x089BABD8u; f_088616EC(c);
    ARG(0) = 1;
    *B(c->r[16] + 262) = 1;
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): its +7 one up, then f1, f2 and 0x088616EC (fighter, n) (0x20 frame, s0). Two orders. */
static void step_up_two_then_616ec(Cpu *c, GuestFn f1, GuestFn f2, uint32_t n, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[31] = back; f1(c);
    ARG(0) = c->r[16]; c->r[31] = back + 8; f2(c);
    ARG(0) = c->r[16]; ARG(1) = n;
    c->r[31] = back + 20; f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
SFA_FUNC(089C23EC, step_up_d468_70d8_then_616ec) { step_up_two_then_616ec(c, f_0886D468, f_088370D8, 0x1F, 0x089C240Cu); }
SFA_FUNC(089C8494, step_up_70d8_d468_then_616ec) { step_up_two_then_616ec(c, f_088370D8, f_0886D468, 7, 0x089C84B4u); }

/* (obj): its owner's (+88) +44, or else +48, cleared where it holds the object, then 0x0882324C
   (0x20 frame). */
SFA_FUNC(089C4BC4, owner_forget_44_or_48) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = *W(c->r[5] + 44);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == ARG(0)) *W(c->r[5] + 44) = 0;
    else {
        c->r[6] = *W(c->r[5] + 48);
        if (c->r[6] == ARG(0)) *W(c->r[5] + 48) = 0;
    }
    c->r[31] = 0x089C4BF8u; f_0882324C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 0x088D31AC, then once its +96 speed is spent, +7 = 1 and +104 cleared; then 0x088D3EC0
   (0x20 frame, s0). */
SFA_FUNC(089C6C24, d31ac_stop_then_d3ec0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089C6C38u; f_088D31AC(c);
    ARG(0) = *W(c->r[16] + 96);
    int moving = ARG(0) != 0;
    ARG(0) = 1;
    if (!moving) {
        *B(c->r[16] + 7) = 1;
        *W(c->r[16] + 104) = 0;
    }
    ARG(0) = c->r[16];
    c->r[31] = 0x089C6C54u; f_088D3EC0(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): +6 = 8, then the handler its +7 picks from the table at 0x08AB5DC4 (0x20 frame). */
SFA_FUNC(089C8458, set_6_then_step_5dc4) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *B(ARG(0) + 6) = 8;
    c->r[6] = 0x08AB5DC4u;
    c->r[5] = *W((c->r[5] << 2) + 0x08AB5DC4u);
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = 0x089C8488u; rt_call_indirect(c, c->r[5]);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 0x088D3EC0, then its +7 one up unless its +77 is set (0x20 frame, s0). */
SFA_FUNC(089C8618, d3ec0_then_step_up_unless_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089C862Cu; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its owner's (+88) +40 cleared where it holds the object; otherwise the owner's +48 when it
   does, and when it does not, the +48 of whatever the owner's +48 points at (as the original has
   it); then 0x0882324C (0x20 frame). */
SFA_FUNC(089CCCD8, owner_forget_40_or_48) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = *W(c->r[5] + 40);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == ARG(0)) *W(c->r[5] + 40) = 0;
    else {
        c->r[6] = *W(c->r[5] + 48);
        if (c->r[6] != ARG(0)) *W(c->r[6] + 48) = 0;
        else *W(c->r[5] + 48) = 0;
    }
    c->r[31] = 0x089CCD10u; f_0882324C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): +86 = 5, then 0x0882196C on (obj, word +116 of the table the word at 0x09358CF8 points to)
   (0x20 frame). */
SFA_FUNC(089CD3C4, set_86_then_1196c_from_8cf8) {
    c->r[29] -= 0x20;
    c->r[5] = 5;
    *H(ARG(0) + 86) = 5;
    c->r[5] = *B(ARG(0) + 116);
    c->r[6] = *W(0x09358BE0u + 280);
    ARG(1) = c->r[6] + (c->r[5] << 2);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(1));
    c->r[31] = 0x089CD3F4u; f_0882196C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj, other): its +5 one up unless the other's +2 is below the object's +80; then `f` (0x20
   frame). */
static void up_5_unless_below_80_then(Cpu *c, GuestFn f, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(1) + 2);
    c->r[6] = (uint32_t)S8(ARG(0) + 80);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 5) + 1u;
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
    }
    c->r[31] = back; f(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(089D12DC, up_5_unless_below_80_then_21aa8) { up_5_unless_below_80_then(c, f_08821AA8, 0x089D130Cu); }
SFA_FUNC(089D6D34, up_5_unless_below_80_then_215c4) { up_5_unless_below_80_then(c, f_088215C4, 0x089D6D64u); }

/* (obj): speeds +96 = 0x40000, +104 = 0, +100 = 0x5C000, +108 = -0x5800, then 0x089D8C40 (obj,
   0x13) (0x20 frame). */
SFA_FUNC(089D2D18, launch_then_d8c40) {
    c->r[29] -= 0x20;
    *W(ARG(0) + 96) = 0x40000;
    *W(ARG(0) + 104) = 0;
    c->r[5] = 0x5C000; c->r[6] = 0xFFFFA800u;
    *W(ARG(0) + 100) = 0x5C000;
    *W(ARG(0) + 108) = 0xFFFFA800u;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x13;
    c->r[31] = 0x089D2D48u; f_089D8C40(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): with its +77 set, its +5 one up and +78 = 1; then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D3740, up_5_mark_78_if_77) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 5) + 1u;
        c->r[6] = 1;
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
        *B(ARG(0) + 78) = 1;
    }
    c->r[31] = 0x089D3770u; f_08821AA8(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its +127 count one down; below zero its +5 goes one up and +132 takes +22. */
SFA_FUNC(089D3948, count_127_then_up_5) {
    c->r[5] = (uint32_t)S8(ARG(0) + 127) - 1u;
    c->r[6] = c->r[5] << 24;
    *B(ARG(0) + 127) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 24);
    if ((int32_t)c->r[5] >= 0) return;
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = (uint32_t)S16(ARG(0) + 22);
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    *H(ARG(0) + 132) = (uint16_t)c->r[6];
}

/* (obj): with its +77 set, its +5 one up and +100 = 0x10000; then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D4224, up_5_rise_if_77) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 5) + 1u;
        c->r[6] = 0x10000;
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
        *W(ARG(0) + 100) = 0x10000;
    }
    c->r[31] = 0x089D4254u; f_08821AA8(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj, other): unless the other's +2 is below the object's +80, its +5 one up and 0x089D8C40
   (obj, 0x19) (0x20 frame). */
SFA_FUNC(089D4FA4, up_5_then_d8c40_unless_below_80) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(1) + 2);
    c->r[6] = (uint32_t)S8(ARG(0) + 80);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    if (c->r[5] == 0) {
        c->r[6] = *B(ARG(0) + 5) + 1u;
        ARG(1) = 0x19;
        *B(ARG(0) + 5) = (uint8_t)c->r[6];
        c->r[31] = 0x089D4FD4u; f_089D8C40(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

void f_0880AEA8(Cpu *c); void f_0885CE18(Cpu *c);

/* (rec): +6 = 2, +8 and +10 = 1, and the +128 of the three objects at 0x08B01F84..8C set to 2. */
SFA_FUNC(0883C328, rec_and_three_to_2) {
    ARG(1) = 2; ARG(2) = 1;
    *H(ARG(0) + 6) = 2;
    *H(ARG(0) + 8) = 1;
    *H(ARG(0) + 10) = 1;
    ARG(0) = *W(0x08B01F84u);
    c->r[6] = 0x08B00000u;
    *B(ARG(0) + 128) = 2;
    ARG(0) = *W(0x08B01F88u);
    *B(ARG(0) + 128) = 2;
    ARG(0) = *W(0x08B01F8Cu);
    *B(ARG(0) + 128) = 2;
}

/* (obj): set up as a picture as obj_picture in batch_tails439.c, but with +9 = 2. */
static void obj_picture_9(Cpu *c, uint32_t kind, uint32_t x, uint32_t y, uint32_t v) {
    gaddr o = ARG(0);
    *B(o + 9) = 2;
    *H(o + 24) = (uint16_t)kind;
    *B(o + 12) = 0;
    *B(o + 13) = 0;
    *W(o + 148) = 3;
    *H(o + 18) = (uint16_t)x;
    *H(o + 22) = (uint16_t)y;
    *H(o + 84) = (uint16_t)v;
    c->r[5] = y; c->r[6] = v;
}
SFA_FUNC(0884179C, obj_picture_9_a) { obj_picture_9(c, 5, 0x64, 0x2F, 0x21); }
SFA_FUNC(088417D8, obj_picture_9_b) { obj_picture_9(c, 5, 0x11C, 0xB0, 0x22); }
SFA_FUNC(08841814, obj_picture_9_c) { obj_picture_9(c, 5, 0x11C, 0x50, 0x26); }

/* (obj): 0x0880AEA8 (2, 0x08A12F20, 0, 15, 1), then 0x08821424 on it (0x30 frame, s0 at +32). */
SFA_FUNC(08844B88, aea8_then_end) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 2; ARG(1) = 0x08A12F20u; ARG(2) = 0; ARG(3) = 15; c->r[8] = 1;
    *W(c->r[29] + 36) = c->r[31];
    c->r[31] = 0x08844BB4u; f_0880AEA8(c);
    ARG(0) = c->r[16];
    c->r[31] = 0x08844BBCu; f_08821424(c);
    c->r[16] = *W(c->r[29] + 32); c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (fighter): +116 = 7, +631, +587 and +73 cleared, +599 = 1 unless its +112 is below zero, then
   0x0885CE18 (0x20 frame). */
SFA_FUNC(0885CD0C, fighter_reset_116_then_5ce18) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 116) = 7;
    *B(ARG(0) + 631) = 0;
    *B(ARG(0) + 587) = 0;
    c->r[5] = (uint32_t)S16(ARG(0) + 112);
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 73) = 0;
    if ((int32_t)c->r[5] >= 0) { c->r[5] = 1; *B(ARG(0) + 599) = 1; }
    c->r[31] = 0x0885CD40u; f_0885CE18(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x0886469C when the half-word at 0x08E75916 is 2, else 0x08861848 (0x20 frame). */
static void by_5916_is_2(Cpu *c, uint32_t back_go, uint32_t back_469c) {
    c->r[29] -= 0x20;
    c->r[6] = *H(0x08E75910u + 6);
    c->r[5] = 2;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] != 2) { c->r[31] = back_go; f_08861848(c); }
    else { c->r[31] = back_469c; f_0886469C(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(0885F90C, by_5916_is_2_a) { by_5916_is_2(c, 0x0885F934u, 0x0885F948u); }
SFA_FUNC(0885FA64, by_5916_is_2_b) { by_5916_is_2(c, 0x0885FA8Cu, 0x0885FAA0u); }
SFA_FUNC(0885FBF8, by_5916_is_2_c) { by_5916_is_2(c, 0x0885FC20u, 0x0885FC34u); }
SFA_FUNC(0885FCF0, by_5916_is_2_d) { by_5916_is_2(c, 0x0885FD18u, 0x0885FD2Cu); }
SFA_FUNC(0886056C, by_5916_is_2_e) { by_5916_is_2(c, 0x08860594u, 0x088605A8u); }
SFA_FUNC(08860C08, by_5916_is_2_f) { by_5916_is_2(c, 0x08860C30u, 0x08860C44u); }
SFA_FUNC(08860D74, by_5916_is_2_g) { by_5916_is_2(c, 0x08860D9Cu, 0x08860DB0u); }

/* (fighter): its +82 count one down: 0x0886469C when it reaches zero, else 0x08861848 (0x20 frame). */
static void count_82_469c_or_go(Cpu *c, uint32_t back_go, uint32_t back_469c) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1u;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if (c->r[5] != 0) { c->r[31] = back_go; f_08861848(c); }
    else { c->r[31] = back_469c; f_0886469C(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(0885FEC4, count_82_469c_or_go_a) { count_82_469c_or_go(c, 0x0885FEECu, 0x0885FF00u); }
SFA_FUNC(0886018C, count_82_469c_or_go_b) { count_82_469c_or_go(c, 0x088601B4u, 0x088601C8u); }
SFA_FUNC(088602F0, count_82_469c_or_go_c) { count_82_469c_or_go(c, 0x08860318u, 0x0886032Cu); }
SFA_FUNC(08860454, count_82_469c_or_go_d) { count_82_469c_or_go(c, 0x0886047Cu, 0x08860490u); }
SFA_FUNC(08860A80, count_82_469c_or_go_e) { count_82_469c_or_go(c, 0x08860AA8u, 0x08860ABCu); }

void f_0887C408(Cpu *c); void f_0887E7AC(Cpu *c); void f_08822EAC(Cpu *c); void f_0888BA08(Cpu *c);
void f_0880AA74(Cpu *c); void f_08891FE8(Cpu *c); void f_08823338(Cpu *c);

SFA_FUNC(08860ED0, count_82_469c_or_go_f) { count_82_469c_or_go(c, 0x08860EF8u, 0x08860F0Cu); }

/* (fighter, n): unless its +657 is n already, 0x0880AEA8 (0, the word at +132 of its +416 record,
   0, its +13, 1) (0x30 frame, the return address at +32). */
SFA_FUNC(08870100, aea8_unless_657) {
    c->r[29] -= 0x30;
    c->r[6] = *W(ARG(0) + 416);
    c->r[7] = (uint32_t)(int32_t)(int8_t)ARG(1);
    c->r[8] = (uint32_t)S8(ARG(0) + 657);
    *W(c->r[29] + 32) = c->r[31];
    ARG(1) = *W(c->r[6] + 132);
    if (c->r[8] != c->r[7]) {
        ARG(3) = *B(ARG(0) + 13);
        ARG(0) = 0; ARG(2) = 0; c->r[8] = 1;
        c->r[31] = 0x08870134u; f_0880AEA8(c);
    }
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* The end of a routine (0x20 frame; a0 an object, a1 a fighter, a2 an index): 0x0887C408 on (the
   fighter, its side +337, the half-word the object's +139 and the index pick at 0x08A2436C). */
SFA_FUNC(0887E020, tail_c408_from_436c) {
    ARG(0) = ((ARG(2) << 2) + (uint32_t)S8(ARG(0) + 139)) * 2u;
    c->r[6] = 0x08A2436Cu;
    ARG(0) = (uint32_t)S16(ARG(0) + 0x08A2436Cu);
    c->r[7] = (uint32_t)S8(ARG(1) + 337);
    ARG(2) = ARG(0);
    ARG(0) = ARG(1);
    ARG(1) = c->r[7];
    c->r[31] = 0x0887E054u; f_0887C408(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (a0, x, y): the request at `rec` filled in (+0 cleared, +1 = 1, +2 = kind, +4 = x, +6 = y), then
   0x0887E7AC (a0, rec) (0x20 frame). Two requests. */
static void request_e7ac(Cpu *c, gaddr rec, uint32_t kind, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[7] = 0x08B00000u;
    c->r[8] = rec;
    c->r[9] = 1;
    *B(rec) = 0;
    *B(rec + 1) = 1;
    c->r[7] = kind;
    *H(rec + 4) = (uint16_t)ARG(1);
    *B(rec + 2) = (uint8_t)kind;
    *H(rec + 6) = (uint16_t)ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = rec;
    c->r[31] = back; f_0887E7AC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(0887E3E0, request_e7ac_269c) { request_e7ac(c, 0x08B0269Cu, 10, 0x0887E414u); }
SFA_FUNC(0887E520, request_e7ac_26c4) { request_e7ac(c, 0x08B026C4u, 13, 0x0887E554u); }

/* (obj): a new object of kind 0x41 (0x08822EAC with 0); if there is one, its +86 = 5 and its +88
   the caller (0x20 frame, s0). */
SFA_FUNC(0888288C, spawn_41_owned) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x41;
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = 0;
    c->r[31] = 0x088828A8u; f_08822EAC(c);
    ARG(0) = c->r[2];
    ARG(1) = 5;
    if (ARG(0) != 0) {
        *H(ARG(0) + 86) = 5;
        *W(ARG(0) + 88) = c->r[16];
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, n): a new object of kind 0x42 (with n as a byte); if there is one, its +1 cleared and its +88
   the caller (0x20 frame, s0). */
SFA_FUNC(08883818, spawn_42_owned) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(1) &= 0xFF;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 0x42;
    c->r[31] = 0x08883834u; f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) {
        *B(ARG(0) + 1) = 0;
        *W(ARG(0) + 88) = c->r[16];
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(08884960, obj_picture_9_d) { obj_picture_9(c, 5, 0x11C, 0x88, 0x6A); }
SFA_FUNC(0888499C, obj_picture_9_e) { obj_picture_9(c, 5, 0x60, 0x48, 0x26); }

/* (obj): its +18 count (a signed byte) one down; at zero its +5 goes one up and the count restarts
   at 16 (a1 left at obj + 18). */
SFA_FUNC(08886B38, count_18_then_up_5) {
    c->r[5] = ARG(0) + 0x12;
    c->r[6] = (uint32_t)S8(c->r[5]) - 1u;
    c->r[7] = c->r[6] << 24;
    *B(c->r[5]) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)((int32_t)c->r[7] >> 24);
    if (c->r[6] != 0) return;
    c->r[6] = *B(ARG(0) + 5) + 1u;
    c->r[7] = 0x10;
    *B(ARG(0) + 5) = (uint8_t)c->r[6];
    *B(c->r[5]) = 0x10;
}

/* The end of a routine with the object in s0 (0x20 frame): 0x0888BA08 (s0, a0) unless its +93 is
   set; then, when its +53 is set, its +8 (a half-word) one up and 0x0880AA74. */
SFA_FUNC(0888B990, tail_ba08_then_count_8) {
    c->r[5] = (uint32_t)S8(c->r[16] + 93);
    int skip = c->r[5] != 0;
    c->r[5] = ARG(0);
    if (!skip) { ARG(0) = c->r[16]; c->r[31] = 0x0888B9A4u; f_0888BA08(c); }
    ARG(0) = (uint32_t)S8(c->r[16] + 53);
    if (ARG(0) != 0) {
        ARG(0) = *H(c->r[16] + 8) + 1u;
        *H(c->r[16] + 8) = (uint16_t)ARG(0);
        c->r[31] = 0x0888B9C0u; f_0880AA74(c);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (rec): 0x08891FE8 on both fighters (0x092E3EA0, 0x092E4338), then the rec's +10 one up (0x20
   frame, s0). */
SFA_FUNC(08892A14, both_fighters_91fe8_then_count) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x092E3EA0u;
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = 0x08892A30u; f_08891FE8(c);
    ARG(0) = 0x092E4338u;
    c->r[31] = 0x08892A3Cu; f_08891FE8(c);
    ARG(0) = *H(c->r[16] + 10) + 1u;
    *H(c->r[16] + 10) = (uint16_t)ARG(0);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (n): where n (as a byte) is in the list at 0x08A2B594 (each entry's low seven bits), as a signed
   byte; the list is assumed to hold it. */
SFA_FUNC(088A0E6C, index_in_b594) {
    c->r[5] = 0x08A2B594u;
    c->r[7] = ARG(0) & 0xFF;
    ARG(0) = (uint32_t)S8(c->r[5]) & 0x7F;
    c->r[6] = 0;
    for (;;) {
        c->r[2] = c->r[6] << 24;
        if (ARG(0) == c->r[7]) break;
        c->r[5] += 1;
        ARG(0) = (uint32_t)S8(c->r[5]);
        c->r[6] += 1;
        ARG(0) &= 0x7F;
    }
    c->r[2] = (uint32_t)((int32_t)c->r[2] >> 24);
}

/* (rec): its +16 count one down; at zero its step (+4, a half-word) goes one up and +18, +16 and +6
   are cleared. */
SFA_FUNC(088A13BC, count_16_then_next_step) {
    c->r[5] = (uint32_t)S16(ARG(0) + 16) - 1u;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 16) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    if (c->r[5] != 0) return;
    c->r[5] = *H(ARG(0) + 4);
    *H(ARG(0) + 18) = 0;
    c->r[5] += 1;
    *H(ARG(0) + 4) = (uint16_t)c->r[5];
    *H(ARG(0) + 16) = 0;
    *H(ARG(0) + 6) = 0;
}

/* (obj): the byte at 0x08B02748 set to 1, then the handler its +3 picks from the table at 0x08A2BE68
   (0x20 frame). */
SFA_FUNC(088A89E4, mark_2748_then_step_be68) {
    c->r[29] -= 0x20;
    c->r[5] = 1;
    *B(0x08B02748u) = 1;
    c->r[6] = 0x08A2BE68u;
    c->r[5] = *W((*B(ARG(0) + 3) << 2) + 0x08A2BE68u);
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = 0x088A8A18u; rt_call_indirect(c, c->r[5]);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* The end of a routine with s0 kept (0x20 frame): 0x08823338 (12, 10) when a0 is below 3, (12, 20)
   when it is 3. */
SFA_FUNC(088B80B0, tail_23338_by_a0) {
    c->r[5] = (int32_t)ARG(0) < 3;
    int below3 = c->r[5] != 0;
    ARG(0) = (int32_t)ARG(0) < 4;
    if (below3) {
        ARG(0) = 12; ARG(1) = 10;
        c->r[31] = 0x088B8168u; f_08823338(c);
    } else {
        int below4 = ARG(0) != 0;
        ARG(0) = 12;
        if (below4) { ARG(1) = 0x14; c->r[31] = 0x088B8178u; f_08823338(c); }
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (rec): bytes +36..+39 = 0x50, +42..+45 = 0xE0, +48..+51 cleared. */
SFA_FUNC(088BDD30, rec_fill_50_e0_0) {
    gaddr r = ARG(0);
    c->r[5] = 0x50; c->r[6] = 0xE0;
    for (int i = 3; i >= 0; i--) *B(r + 36 + (uint32_t)i) = 0x50;
    for (int i = 3; i >= 0; i--) *B(r + 42 + (uint32_t)i) = 0xE0;
    for (int i = 3; i >= 0; i--) *B(r + 48 + (uint32_t)i) = 0;
}

/* (obj): its +82 count one down; below zero its step goes one up; then 0x08821424 (0x20 frame). */
SFA_FUNC(088CBC44, count_82_next_step_then_end) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1u;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(ARG(0) + 4) + 1u;
        *B(ARG(0) + 4) = (uint8_t)c->r[5];
    }
    c->r[31] = 0x088CBC78u; f_08821424(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

void f_088219B0(Cpu *c); void f_0886B144(Cpu *c); void f_088E3FD0(Cpu *c); void f_088F33FC(Cpu *c); void f_0886A530(Cpu *c); void f_0886DDCC(Cpu *c);

SFA_FUNC(088CBEA8, count_82_next_step_then_end_b) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1u;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(ARG(0) + 4) + 1u;
        *B(ARG(0) + 4) = (uint8_t)c->r[5];
    }
    c->r[31] = 0x088CBEDCu; f_08821424(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its +18 moves 4 back until it reaches 0x114, then its step goes one up; then 0x08821424
   (0x20 frame). */
SFA_FUNC(088CBEE8, obj_slide_to_114) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    c->r[6] = 0x114;
    *W(c->r[29] + 16) = c->r[31];
    int there = c->r[5] == 0x114;
    c->r[5] -= 4;
    if (!there) *H(ARG(0) + 18) = (uint16_t)c->r[5];
    else {
        c->r[5] = *B(ARG(0) + 4) + 1u;
        *B(ARG(0) + 4) = (uint8_t)c->r[5];
    }
    c->r[31] = 0x088CBF1Cu; f_08821424(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 0x08821424 when 0x088E3FD0 answers 1 and the half-word at 0x08E75916 is 1 (0x20 frame,
   s0). */
SFA_FUNC(088ED6D4, end_if_e3fd0_and_5916) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x088ED6E8u; f_088E3FD0(c);
    ARG(0) = 1;
    c->r[5] = 0x08E70000u;
    if (c->r[2] == 1) {
        c->r[5] = *H(0x08E75910u + 6);
        if (c->r[5] == 1) { ARG(0) = c->r[16]; c->r[31] = 0x088ED70Cu; f_08821424(c); }
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with its +77 set, +7 = step and 0x0886B144 (fighter, n); then 0x08861848 (0x20 frame,
   s0). Two copies. */
static void if_77_step_b144_then_go(Cpu *c, uint32_t step, uint32_t n, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = step;
        *B(c->r[16] + 7) = (uint8_t)step;
        ARG(0) = c->r[16]; ARG(1) = n;
        c->r[31] = back; f_0886B144(c);
    }
    ARG(0) = c->r[16];
    c->r[31] = back + 8; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
SFA_FUNC(088F129C, if_77_step_1_b144_50) { if_77_step_b144_then_go(c, 1, 0x50, 0x088F12C8u); }
SFA_FUNC(0890467C, if_77_step_3_b144_91) { if_77_step_b144_then_go(c, 3, 0x91, 0x089046A8u); }

/* (obj, rec): the rec's +44 (when the object's +10 is set) or +48 cleared where it holds the
   object, then 0x0882324C (0x20 frame). */
SFA_FUNC(088F1A8C, forget_44_or_48_by_10) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 10);
    *W(c->r[29] + 16) = c->r[31];
    uint32_t at = c->r[6] != 0 ? 44 : 48;
    c->r[6] = *W(ARG(1) + at);
    if (c->r[6] == ARG(0)) *W(ARG(1) + at) = 0;
    c->r[31] = 0x088F1AC8u; f_0882324C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): steps (1, 0, 7, 0), +236 = 3, +235 = 1, then the step dispatcher 0x088F33FC (0x20
   frame). */
SFA_FUNC(088F29A0, steps_3_then_f33fc) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 4) = 1; *B(ARG(0) + 5) = 0; *B(ARG(0) + 6) = 7; *B(ARG(0) + 7) = 0;
    c->r[5] = 3; c->r[6] = 1;
    *B(ARG(0) + 236) = 3;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 235) = 1;
    c->r[31] = 0x088F29D4u; f_088F33FC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): step 1, +72 = 1, then 0x0882196C on (obj, the word its +3 picks at 0x08A43F8C) (0x20
   frame). */
SFA_FUNC(088F5CC4, step_1_then_1196c_3f8c) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 3);
    *B(ARG(0) + 4) = 1;
    c->r[5] = c->r[6] << 2;
    c->r[6] = 0x08A43F8Cu;
    c->r[7] = 1;
    *B(ARG(0) + 72) = 1;
    ARG(1) = c->r[5] + 0x08A43F8Cu;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(1));
    c->r[31] = 0x088F5CF8u; f_0882196C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +82 count one down; at zero its +7 goes one up; then 0x08861848 (0x20 frame). */
SFA_FUNC(088FA018, count_82_then_step_up) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1u;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
    }
    c->r[31] = 0x088FA04Cu; f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +82 count one down: 0x0886469C when it reaches zero, else 0x08861848. */
SFA_FUNC(088FA300, count_82_469c_or_go_g) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1u;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if (c->r[5] == 0) { c->r[31] = 0x088FA328u; f_0886469C(c); }
    else { c->r[31] = 0x088FA33Cu; f_08861848(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): landed (+75 below zero), 0x08864740; otherwise 0x0886DB2C and 0x08861848 (0x20 frame,
   s0). Two copies. */
static void landed_4740_or_db2c_go(Cpu *c, uint32_t back_land, uint32_t back_air) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) { c->r[31] = back_land; f_08864740(c); }
    else {
        c->r[31] = back_air; f_0886DB2C(c);
        ARG(0) = c->r[16]; c->r[31] = back_air + 8; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
SFA_FUNC(088FAE60, landed_4740_or_db2c_go_a) { landed_4740_or_db2c_go(c, 0x088FAE80u, 0x088FAE90u); }
SFA_FUNC(088FB458, landed_4740_or_db2c_go_b) { landed_4740_or_db2c_go(c, 0x088FB478u, 0x088FB488u); }

/* (fighter): its +7 one up, +82 = 10, it faces the way its +96 runs (when it runs), then
   0x088616EC (fighter, 6) (0x20 frame). */
SFA_FUNC(088FB984, step_up_face_speed_then_616ec) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = *W(ARG(0) + 96);
    c->r[6] = 10;
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = 10;
    if (c->r[5] != 0) {
        c->r[5] = (int32_t)c->r[5] < 0;
        *B(ARG(0) + 11) = (uint8_t)c->r[5];
    }
    ARG(1) = 6;
    c->r[31] = 0x088FB9B8u; f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): moved on both axes, each speed growing by its acceleration (+16 by +96 by +104, +20 by
   +100 by +108). */
SFA_FUNC(08900408, obj_move_xy_accel) {
    gaddr o = ARG(0);
    c->r[6] = *W(o + 96); c->r[7] = *W(o + 104);
    c->r[5] = *W(o + 16) + c->r[6];
    c->r[8] = *W(o + 20);
    *W(o + 16) = c->r[5];
    c->r[5] = c->r[6] + c->r[7];
    c->r[6] = *W(o + 100);
    *W(o + 96) = c->r[5];
    c->r[5] = *W(o + 108);
    c->r[7] = c->r[8] + c->r[6];
    *W(o + 20) = c->r[7];
    c->r[5] = c->r[6] + c->r[5];
    *W(o + 100) = c->r[5];
}

/* (fighter): landed (+75 below zero), 0x08864740; otherwise 0x0886A530 and 0x08861848 (0x20 frame,
   s0). */
SFA_FUNC(08901640, landed_4740_or_a530_go) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) { c->r[31] = 0x08901678u; f_08864740(c); }
    else {
        c->r[31] = 0x08901660u; f_0886A530(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08901668u; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08862004, then its +7 one up while its +100 is below zero, then 0x08861848 (0x20
   frame, s0). */
SFA_FUNC(08906088, step_up_if_falling_then_go) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0890609Cu; f_08862004(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16];
    c->r[31] = 0x089060BCu; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848, its +7 one up when its +77 is set, then 0x0886DDCC (0x20 frame, s0). */
SFA_FUNC(089080AC, go_step_up_if_77_then_ddcc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089080C0u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16];
    c->r[31] = 0x089080E0u; f_0886DDCC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0887C614 and 0x0886469C when 0x08862004 answers yes, else 0x08861848 (0x20 frame,
   s0). */
SFA_FUNC(08908458, by_62004_c614_469c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0890846Cu; f_08862004(c);
    ARG(0) = c->r[16];
    if (c->r[2] == 0) { c->r[31] = 0x0890847Cu; f_08861848(c); }
    else {
        c->r[31] = 0x0890848Cu; f_0887C614(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08908494u; f_0886469C(c);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

void f_0887D144(Cpu *c); void f_0892B188(Cpu *c); void f_0892EA9C(Cpu *c);

/* (fighter): 0x0887C614 and 0x0886469C when 0x08862004 answers yes, else 0x08861848 (0x20 frame,
   s0). Three copies. */
static void by_62004_c614(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = back; f_08862004(c);
    ARG(0) = c->r[16];
    if (c->r[2] == 0) { c->r[31] = back + 16; f_08861848(c); }
    else {
        c->r[31] = back + 32; f_0887C614(c);
        ARG(0) = c->r[16]; c->r[31] = back + 40; f_0886469C(c);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
SFA_FUNC(0890C9AC, by_62004_c614_a) { by_62004_c614(c, 0x0890C9C0u); }
SFA_FUNC(0891762C, by_62004_c614_b) { by_62004_c614(c, 0x08917640u); }
SFA_FUNC(0891C120, by_62004_c614_c) { by_62004_c614(c, 0x0891C134u); }

/* (fighter): its +82 count one down; below zero its +7 one up and 0x088616EC (fighter, 0x13) (0x20
   frame). */
SFA_FUNC(0890E888, count_82_then_step_up_616ec) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1u;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if ((int32_t)c->r[5] < 0) {
        c->r[6] = *B(ARG(0) + 7) + 1u;
        ARG(1) = 0x13;
        *B(ARG(0) + 7) = (uint8_t)c->r[6];
        c->r[31] = 0x0890E8BCu; f_088616EC(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): with bit 7 of its +75 (landed), it turns round (+11 flips) and 0x0886469C; otherwise
   0x08861848 (0x20 frame). */
SFA_FUNC(089128A0, landed7_turn_or_go) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75) & 0x80u;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[6] = *B(ARG(0) + 11) ^ 1u;
        *B(ARG(0) + 11) = (uint8_t)c->r[6];
        c->r[31] = 0x089128C8u; f_0886469C(c);
    } else {
        c->r[31] = 0x089128DCu; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): moved on both axes, then each speed grows by its acceleration (+96 by +104, +100 by +108). */
SFA_FUNC(08913C14, obj_move_xy_accel_b) {
    gaddr o = ARG(0);
    c->r[6] = *W(o + 96);
    c->r[7] = *W(o + 20);
    c->r[5] = *W(o + 16) + c->r[6];
    c->r[8] = *W(o + 100);
    *W(o + 16) = c->r[5];
    c->r[5] = *W(o + 104);
    c->r[7] += c->r[8];
    c->r[9] = *W(o + 108);
    *W(o + 20) = c->r[7];
    c->r[5] = c->r[6] + c->r[5];
    *W(o + 96) = c->r[5];
    c->r[5] = c->r[8] + c->r[9];
    *W(o + 100) = c->r[5];
}

/* (fighter): landed (+75 below zero), its +6 one up and 0x0886163C (fighter, n); otherwise 0x08861848
   (0x20 frame). Two copies. */
static void landed_up_6_then_6163c(Cpu *c, uint32_t n, uint32_t back_land, uint32_t back_go) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[6] = *B(ARG(0) + 6) + 1u;
        ARG(1) = n;
        *B(ARG(0) + 6) = (uint8_t)c->r[6];
        c->r[31] = back_land; f_0886163C(c);
    } else {
        c->r[31] = back_go; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(0891FBB8, landed_up_6_then_6163c_35) { landed_up_6_then_6163c(c, 0x35, 0x0891FBE0u, 0x0891FBF4u); }
SFA_FUNC(0891FC00, landed_up_6_then_6163c_36) { landed_up_6_then_6163c(c, 0x36, 0x0891FC28u, 0x0891FC3Cu); }

/* (fighter): landed (+75 below zero), its +7 one up and 0x088616EC (fighter, 0x1A); otherwise
   0x08861848 (0x20 frame). */
SFA_FUNC(08922C68, landed_step_up_616ec_1a) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[6] = *B(ARG(0) + 7) + 1u;
        ARG(1) = 0x1A;
        *B(ARG(0) + 7) = (uint8_t)c->r[6];
        c->r[31] = 0x08922C90u; f_088616EC(c);
    } else {
        c->r[31] = 0x08922CA4u; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +7 one up, then 0x0886D468, 0x088370D8, 0x0887D144 and 0x088616EC (fighter, 0x14)
   (0x20 frame, s0). */
SFA_FUNC(08927924, step_up_three_then_616ec) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[31] = 0x08927944u; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0892794Cu; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08927954u; f_0887D144(c);
    ARG(0) = c->r[16]; ARG(1) = 0x14;
    c->r[31] = 0x08927960u; f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089284FC, if_77_step_2_b144_87) { if_77_step_b144_then_go(c, 2, 0x87, 0x08928528u); }
SFA_FUNC(089285F0, if_77_step_1_b144_88) { if_77_step_b144_then_go(c, 1, 0x88, 0x0892861Cu); }
SFA_FUNC(0892E7A0, if_77_step_3_b144_58) { if_77_step_b144_then_go(c, 3, 0x58, 0x0892E7CCu); }

/* (fighter): +7 = 1, then 0x0892B188, 0x0886D468, 0x088370D8 and 0x088616EC (fighter, 0x11) (0x20
   frame, s0). */
SFA_FUNC(0892B6E8, step_1_three_then_616ec) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 7) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0892B708u; f_0892B188(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0892B710u; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0892B718u; f_088370D8(c);
    ARG(0) = c->r[16]; ARG(1) = 0x11;
    c->r[31] = 0x0892B724u; f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(0892C190, count_82_469c_or_go_h) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1u;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if (c->r[5] != 0) { c->r[31] = 0x0892C1B8u; f_08861848(c); }
    else { c->r[31] = 0x0892C1CCu; f_0886469C(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +197 one up, then 0x0886163C (fighter, 0); or, with its +696 set, +197 = 2 and
   0x0886163C (fighter, 1) (0x20 frame). */
SFA_FUNC(0892CDE8, up_197_then_6163c_by_696) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 197) + 1u;
    c->r[6] = (uint32_t)S8(ARG(0) + 696);
    *B(ARG(0) + 197) = (uint8_t)c->r[5];
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = 0;
    if (c->r[6] != 0) {
        *B(ARG(0) + 197) = 2;
        c->r[5] = 1;
    }
    ARG(1) &= 0xFFFF;
    c->r[31] = 0x0892CE1Cu; f_0886163C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): which of bits 4..8 of its +752 comes first: 0, 1, 2, 0x100, 0x101, or 0x102 for none. */
SFA_FUNC(0892E30C, fighter_752_first_bit) {
    ARG(0) = *H(ARG(0) + 752);
    static const uint32_t answer[4] = { 0, 1, 2, 0x100 };
    for (int i = 0; i < 4; i++) {
        c->r[5] = ARG(0) & (0x10u << i);
        c->r[2] = answer[i];
        if (c->r[5] != 0) return;
    }
    ARG(0) &= 0x100;
    c->r[2] = 0x101;
    if (ARG(0) != 0) return;
    c->r[2] = 0x102;
}

/* (obj): 0x0892EA9C, then +20 moved by +100, which grows by +108 (0x20 frame, s0). */
SFA_FUNC(0892EACC, ea9c_then_move_y) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0892EAE0u; f_0892EA9C(c);
    ARG(1) = *W(c->r[16] + 100);
    ARG(2) = *W(c->r[16] + 108);
    ARG(0) = *W(c->r[16] + 20) + ARG(1);
    *W(c->r[16] + 20) = ARG(0);
    ARG(0) = ARG(1) + ARG(2);
    *W(c->r[16] + 100) = ARG(0);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848, then once landed (+75 below zero) its owner's (+92) +543 = 5 and 0x0886469C
   (0x20 frame, s0). */
SFA_FUNC(08931DAC, go_then_landed_owner_543) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08931DC0u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *W(c->r[16] + 92);
        ARG(1) = 5;
        *B(ARG(0) + 543) = 5;
        ARG(0) = c->r[16]; c->r[31] = 0x08931DE0u; f_0886469C(c);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): its +7 one up, then 0x0886D468, 0x088370D8, 0x0887D144 and 0x088616EC (fighter, n)
   (0x20 frame, s0). */
static void step_up_three_then(Cpu *c, uint32_t n, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[31] = back; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = back + 8; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[31] = back + 16; f_0887D144(c);
    ARG(0) = c->r[16]; ARG(1) = n;
    c->r[31] = back + 28; f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
SFA_FUNC(08936924, step_up_three_then_3e) { step_up_three_then(c, 0x3E, 0x08936944u); }
SFA_FUNC(0894B310, step_up_three_then_53) { step_up_three_then(c, 0x53, 0x0894B330u); }

/* (fighter): 0x0887C614 and 0x0886469C when 0x08862004 answers yes, else 0x08861848 (0x20 frame, s0). */
static void by_62004_yes_c614(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = back; f_08862004(c);
    ARG(0) = c->r[16];
    if (c->r[2] != 0) {
        c->r[31] = back + 16; f_0887C614(c);
        ARG(0) = c->r[16]; c->r[31] = back + 24; f_0886469C(c);
    } else {
        c->r[31] = back + 40; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
SFA_FUNC(089398B0, by_62004_yes_c614_a) { by_62004_yes_c614(c, 0x089398C4u); }
SFA_FUNC(08940368, by_62004_yes_c614_b) { by_62004_yes_c614(c, 0x0894037Cu); }
SFA_FUNC(089565E8, by_62004_c614_d) { by_62004_c614(c, 0x089565FCu); }

SFA_FUNC(0893E988, landed_step_up_616ec_17) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[6] = *B(ARG(0) + 7) + 1u;
        ARG(1) = 0x17;
        *B(ARG(0) + 7) = (uint8_t)c->r[6];
        c->r[31] = 0x0893E9B0u; f_088616EC(c);
    } else {
        c->r[31] = 0x0893E9C4u; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): landed (+75 below zero), its owner's (+92) +543 = 5 and 0x0886469C; then 0x08861848
   either way (0x20 frame, s0). */
SFA_FUNC(089457C0, landed_owner_543_469c_then_go) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = *W(c->r[16] + 92);
        ARG(1) = 5;
        *B(ARG(0) + 543) = 5;
        ARG(0) = c->r[16]; c->r[31] = 0x089457ECu; f_0886469C(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089457F4u; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848, then when its +77 is 1, 0x0886B144 (fighter, n) and +7 = 2 (0x20 frame,
   s0). Two copies. */
static void go_then_if_77_is_1(Cpu *c, uint32_t n, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = back; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    ARG(1) = 1;
    int one = ARG(0) == 1;
    ARG(0) = c->r[16];
    if (one) {
        ARG(1) = n;
        c->r[31] = back + 0x18; f_0886B144(c);
        ARG(0) = 2;
        *B(c->r[16] + 7) = 2;
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
SFA_FUNC(08946920, go_then_if_77_is_1_47) { go_then_if_77_is_1(c, 0x47, 0x08946934u); }
SFA_FUNC(08946C58, go_then_if_77_is_1_48) { go_then_if_77_is_1(c, 0x48, 0x08946C6Cu); }

/* (obj): landed (+75 below zero), its steps become (1, 0, 0, 0); otherwise 0x08861848 (0x20 frame). */
SFA_FUNC(08947864, landed_steps_1_or_go) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int air = (int32_t)c->r[5] >= 0;
    c->r[5] = 1;
    if (air) { c->r[31] = 0x0894789Cu; f_08861848(c); }
    else { *B(ARG(0) + 4) = 1; *B(ARG(0) + 5) = 0; *B(ARG(0) + 6) = 0; *B(ARG(0) + 7) = 0; }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): landed (+75 below zero), its step becomes 2; otherwise 0x088219B0 and 0x088215C4 (0x20
   frame, s0). */
SFA_FUNC(089484E0, landed_step_2_or_b0_c4) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) { ARG(0) = 2; *B(c->r[16] + 4) = 2; }
    else {
        c->r[31] = 0x0894850Cu; f_088219B0(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08948514u; f_088215C4(c);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): landed (+75 below zero), 0x08864740; otherwise 0x0886A530 and 0x08861848 (0x20 frame,
   s0). */
SFA_FUNC(0894F108, landed_4740_or_a530_go_b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) { c->r[31] = 0x0894F140u; f_08864740(c); }
    else {
        c->r[31] = 0x0894F128u; f_0886A530(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0894F130u; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +7 = 1, then 0x0886D468, 0x088370D8, 0x0887D144 and 0x088616EC (fighter, 0x22) (0x20
   frame, s0). */
SFA_FUNC(089519BC, step_1_three_then_616ec_22) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 7) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089519DCu; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089519E4u; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089519ECu; f_0887D144(c);
    ARG(0) = c->r[16]; ARG(1) = 0x22;
    c->r[31] = 0x089519F8u; f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(0895215C, if_77_step_3_b144_91_b) { if_77_step_b144_then_go(c, 3, 0x91, 0x08952188u); }

/* (obj): moved on both axes, each speed growing by its acceleration; the new y speed left in v0. */
SFA_FUNC(089524C4, obj_move_xy_accel_c) {
    gaddr o = ARG(0);
    c->r[6] = *W(o + 96); c->r[7] = *W(o + 104);
    c->r[5] = *W(o + 16) + c->r[6];
    c->r[8] = *W(o + 20);
    *W(o + 16) = c->r[5];
    c->r[5] = c->r[6] + c->r[7];
    c->r[2] = *W(o + 100);
    *W(o + 96) = c->r[5];
    c->r[5] = *W(o + 108);
    c->r[6] = c->r[8] + c->r[2];
    *W(o + 20) = c->r[6];
    c->r[2] += c->r[5];
    *W(o + 100) = c->r[2];
}

/* (obj): its +7 one up, speeds +96 = 0x40000, +100 = 0x28000, +104 = 0, +108 = -0xA000, +73 = 1. */
SFA_FUNC(08953DD8, obj_launch_d) {
    gaddr o = ARG(0);
    c->r[6] = 0x40000;
    *B(o + 7) = (uint8_t)(*B(o + 7) + 1u);
    *W(o + 96) = 0x40000;
    *W(o + 100) = 0x28000;
    *W(o + 104) = 0;
    c->r[5] = 0xFFFF6000u; c->r[6] = 1;
    *W(o + 108) = 0xFFFF6000u;
    *B(o + 73) = 1;
}

/* (fighter): landed (+75 below zero), 0x0886A530 and 0x0886469C; otherwise 0x08861848 (0x20 frame,
   s0). */
SFA_FUNC(08956270, landed_a530_469c_or_go) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        c->r[31] = 0x089562A0u; f_0886A530(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089562A8u; f_0886469C(c);
    } else {
        c->r[31] = 0x08956290u; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

void f_08963624(Cpu *c);

/* (obj): +16 moved by +96 the way its +11 faces (back when clear), then +96 grows by +104. Two
   copies. */
static void move_x_facing_accel(Cpu *c) {
    c->r[7] = *B(ARG(0) + 11);
    c->r[6] = *W(ARG(0) + 16);
    c->r[5] = *W(ARG(0) + 96);
    c->r[6] = c->r[7] != 0 ? c->r[6] + c->r[5] : c->r[6] - c->r[5];
    *W(ARG(0) + 16) = c->r[6];
    c->r[6] = *W(ARG(0) + 104);
    c->r[5] += c->r[6];
    *W(ARG(0) + 96) = c->r[5];
}
SFA_FUNC(08956840, move_x_facing_accel_a) { move_x_facing_accel(c); }
SFA_FUNC(0895A644, move_x_facing_accel_b) { move_x_facing_accel(c); }

/* (fighter): its +7 one up, +83 = 60, +11 takes +697, then 0x0886163C (fighter, 0) (0x20 frame;
   a2 left holding the +697). Two copies. */
static void step_up_83_turn_then_6163c(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1u;
    c->r[6] = ARG(0) + 0x52;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x3C;
    c->r[6] += 1;
    *B(c->r[6]) = 0x3C;
    c->r[6] = (uint32_t)S8(ARG(0) + 697);
    ARG(1) = 0;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 11) = (uint8_t)c->r[6];
    c->r[31] = back; f_0886163C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(0895805C, step_up_83_turn_then_6163c_a) { step_up_83_turn_then_6163c(c, 0x08958090u); }
SFA_FUNC(0896AAFC, step_up_83_turn_then_6163c_b) { step_up_83_turn_then_6163c(c, 0x0896AB30u); }

SFA_FUNC(0895A548, by_62004_yes_c614_c) { by_62004_yes_c614(c, 0x0895A55Cu); }
SFA_FUNC(0896F2EC, by_62004_yes_c614_d) { by_62004_yes_c614(c, 0x0896F300u); }

/* (fighter): steps (1, 0, 7, 0), +236 = 3, +235 = 1, then 0x08963624 (0x20 frame). */
SFA_FUNC(08962950, steps_3_then_63624) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 4) = 1; *B(ARG(0) + 5) = 0; *B(ARG(0) + 6) = 7; *B(ARG(0) + 7) = 0;
    c->r[5] = 3; c->r[6] = 1;
    *B(ARG(0) + 236) = 3;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 235) = 1;
    c->r[31] = 0x08962984u; f_08963624(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(08965394, count_82_469c_or_go_i) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1u;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if (c->r[5] == 0) { c->r[31] = 0x089653BCu; f_0886469C(c); }
    else { c->r[31] = 0x089653D0u; f_08861848(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(08965A24, landed7_turn_or_go_b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75) & 0x80u;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[6] = *B(ARG(0) + 11) ^ 1u;
        *B(ARG(0) + 11) = (uint8_t)c->r[6];
        c->r[31] = 0x08965A4Cu; f_0886469C(c);
    } else {
        c->r[31] = 0x08965A60u; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(08965B1C, if_77_step_1_b144_50_b) { if_77_step_b144_then_go(c, 1, 0x50, 0x08965B48u); }
SFA_FUNC(0896A2E0, if_77_step_1_b144_60) { if_77_step_b144_then_go(c, 1, 0x60, 0x0896A30Cu); }

SFA_FUNC(08966328, forget_44_or_48_by_10_b) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 10);
    *W(c->r[29] + 16) = c->r[31];
    uint32_t at = c->r[6] != 0 ? 44 : 48;
    c->r[6] = *W(ARG(1) + at);
    if (c->r[6] == ARG(0)) *W(ARG(1) + at) = 0;
    c->r[31] = 0x08966364u; f_0882324C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): with its +77 set, its +7 one up and +83 = 0x38; then 0x08861848 (0x20 frame). */
SFA_FUNC(08967F5C, step_up_83_if_77_then_go) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        c->r[6] = 0x38;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        c->r[5] = ARG(0) + 0x52;
        *B(c->r[5] + 1) = 0x38;
    }
    c->r[31] = 0x08967F90u; f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): landed (+75 below zero), 0x08864740; otherwise 0x0886DB2C and 0x08861848 (0x20 frame,
   s0). */
SFA_FUNC(089685F0, landed_4740_or_db2c_go_c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) { c->r[31] = 0x08968628u; f_08864740(c); }
    else {
        c->r[31] = 0x08968610u; f_0886DB2C(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08968618u; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): its +692 becomes the word (cut to a byte) the low four bits of 0x08821368's answer pick
   at 0x08A8DC48 (0x10 frame, s0 at +0). */
SFA_FUNC(0896AA88, fighter_692_from_dc48) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0896AA9Cu; f_08821368(c);
    c->r[5] = 0x08A8DC48u;
    ARG(0) = *W(((c->r[2] & 0xF) << 2) + 0x08A8DC48u);
    *B(c->r[16] + 692) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29]); c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

/* (obj): its +82 count one down; below zero its +5 goes one up; then 0x088215C4 (0x20 frame). */
SFA_FUNC(08970604, count_82_up_5_then_215c4) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1u;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(ARG(0) + 5) + 1u;
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
    }
    c->r[31] = 0x08970638u; f_088215C4(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): with bit 7 of its +75 (landed), +7 = 3, +282 cleared and 0x088616EC (fighter, 2);
   otherwise 0x08861848 (0x20 frame). */
SFA_FUNC(089747D4, landed7_step_3_then_616ec) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75) & 0x80u;
    *W(c->r[29] + 16) = c->r[31];
    int landed = c->r[5] != 0;
    c->r[5] = 3;
    if (landed) {
        *B(ARG(0) + 7) = 3;
        *B(ARG(0) + 282) = 0;
        ARG(1) = 2;
        c->r[31] = 0x08974810u; f_088616EC(c);
    } else {
        c->r[31] = 0x089747F4u; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): the high byte of its +82 counts down 0x100 at a time; once it is spent its +7 goes one
   up; then 0x0886DDCC (0x20 frame). */
SFA_FUNC(08976418, count_82_high_then_step_up) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] = c->r[5] & 0xFF00u;
    c->r[5] -= 0x100;
    if (c->r[6] != 0) {
        *H(ARG(0) + 82) = (uint16_t)c->r[5];
        c->r[31] = 0x08976438u; f_0886DDCC(c);
    } else {
        c->r[6] = *B(ARG(0) + 7) + 1u;
        *B(ARG(0) + 7) = (uint8_t)c->r[6];
        c->r[31] = 0x08976454u; f_0886DDCC(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

void f_08987440(Cpu *c); void f_08861BE8(Cpu *c);

/* (fighter): when bit 7 of its +74 is set, its +7 goes one up and +74 becomes 1; then 0x08861848
   (0x20 frame). */
SFA_FUNC(0897A8B4, step_up_on_74) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 74) & 0x80u;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        c->r[6] = 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        *B(ARG(0) + 74) = 1;
    }
    c->r[31] = 0x0897A8E8u; f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848, then with bit 7 of its +75 (landed) 0x088616EC (fighter, 0x15) and +7 =
   12 (0x20 frame, s0). */
SFA_FUNC(0897AE10, go_then_landed7_616ec_step_12) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0897AE24u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80u;
    int landed = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (landed) {
        ARG(1) = 0x15;
        c->r[31] = 0x0897AE3Cu; f_088616EC(c);
        ARG(0) = 12;
        *B(c->r[16] + 7) = 12;
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848, then with bit 7 of its +75 (landed) +7 = 13 and +82 = 31 (0x20 frame, s0). */
SFA_FUNC(0897AE54, go_then_landed7_step_13) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0897AE68u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80u;
    int landed = ARG(0) != 0;
    ARG(0) = 13;
    if (landed) {
        ARG(1) = 0x1F;
        *B(c->r[16] + 7) = 13;
        *H(c->r[16] + 82) = 0x1F;
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): unless its +77 is set (then 0x08861848), its +7 goes one up and +73 becomes 1 (0x20
   frame). */
SFA_FUNC(0897B300, step_up_73_or_go_if_77) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 7);
        c->r[6] = 1;
        c->r[5] += 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        *B(ARG(0) + 73) = 1;
    } else {
        c->r[31] = 0x0897B31Cu; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848, then the handler its +194 picks from the table at 0x08A926D0 (0x20 frame,
   s0). */
SFA_FUNC(0897DF64, go_then_step_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0897DF78u; f_08861848(c);
    ARG(0) = ((uint32_t)S8(c->r[16] + 194) << 2) + 0x08A926D0u;
    ARG(1) = *W(ARG(0));
    ARG(0) = c->r[16];
    c->r[31] = 0x0897DF98u; rt_call_indirect(c, ARG(1));
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): its +197 one up, then 0x0886163C (fighter, 0); or, with its +696 set, +197 = 2 and
   0x0886163C (fighter, 1) (0x20 frame). */
SFA_FUNC(0897E818, up_197_then_6163c_by_696_b) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 197) + 1u;
    c->r[7] = (uint32_t)S8(ARG(0) + 696);
    c->r[5] = 0;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 197) = (uint8_t)c->r[6];
    if (c->r[7] != 0) {
        *B(ARG(0) + 197) = 2;
        c->r[5] = 1;
    }
    c->r[31] = 0x0897E84Cu; f_0886163C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): when 0x08862004 answers yes, +11 takes +697 and 0x0886469C; otherwise 0x08861848 (0x20
   frame, s0). */
SFA_FUNC(08980454, by_62004_face_469c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08980468u; f_08862004(c);
    if (c->r[2] != 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        ARG(0) = c->r[16];
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        c->r[31] = 0x0898048Cu; f_0886469C(c);
    } else {
        ARG(0) = c->r[16];
        c->r[31] = 0x08980478u; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x088219B0, its +5 one up when its +77 is set, then 0x088215C4 (0x20 frame, s0). */
SFA_FUNC(08981FE8, b0_up_5_if_77_then_215c4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08981FFCu; f_088219B0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 5) + 1u;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16];
    c->r[31] = 0x0898201Cu; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): moved on both axes, then each speed grows by its acceleration (as 0x08913C14). */
static void move_xy_then_accel(Cpu *c) {
    gaddr o = ARG(0);
    c->r[6] = *W(o + 96);
    c->r[7] = *W(o + 20);
    c->r[5] = *W(o + 16) + c->r[6];
    c->r[8] = *W(o + 100);
    *W(o + 16) = c->r[5];
    c->r[5] = *W(o + 104);
    c->r[7] += c->r[8];
    c->r[9] = *W(o + 108);
    *W(o + 20) = c->r[7];
    c->r[5] = c->r[6] + c->r[5];
    *W(o + 96) = c->r[5];
    c->r[5] = c->r[8] + c->r[9];
    *W(o + 100) = c->r[5];
}
SFA_FUNC(08982694, obj_move_xy_accel_d) { move_xy_then_accel(c); }

/* (obj): moved on both axes, each speed growing by its acceleration (as 0x08900408). */
static void move_xy_accel_each(Cpu *c) {
    gaddr o = ARG(0);
    c->r[6] = *W(o + 96); c->r[7] = *W(o + 104);
    c->r[5] = *W(o + 16) + c->r[6];
    c->r[8] = *W(o + 20);
    *W(o + 16) = c->r[5];
    c->r[5] = c->r[6] + c->r[7];
    c->r[6] = *W(o + 100);
    *W(o + 96) = c->r[5];
    c->r[5] = *W(o + 108);
    c->r[7] = c->r[8] + c->r[6];
    *W(o + 20) = c->r[7];
    c->r[5] = c->r[6] + c->r[5];
    *W(o + 100) = c->r[5];
}
SFA_FUNC(0898DBB8, obj_move_xy_accel_e) { move_xy_accel_each(c); }
SFA_FUNC(08999D18, obj_move_xy_accel_f) { move_xy_accel_each(c); }

/* (obj): when its +10 matches its owner's (+88), its +5 one up, +74 = 1 and 0x088219B0 (0x20 frame). */
SFA_FUNC(0898294C, up_5_if_10_matches_owner) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = *B(ARG(0) + 10);
    c->r[5] = *B(c->r[5] + 10);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == c->r[5]) {
        c->r[5] = *B(ARG(0) + 5) + 1u;
        c->r[6] = 1;
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
        *B(ARG(0) + 74) = 1;
        c->r[31] = 0x08982980u; f_088219B0(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x08987440, its +7 one up while its +100 is below zero, then 0x08861848 (0x20 frame,
   s0). */
SFA_FUNC(08985070, f7440_step_up_if_falling) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08985084u; f_08987440(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16];
    c->r[31] = 0x089850A4u; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): its +7 one up, speeds +96 = 0x30000, +100 and +104 = 0, +108 = -0x4800, then 0x088616EC
   (fighter, 0x1F) (0x20 frame). */
SFA_FUNC(08985594, step_up_hop_then_616ec) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1u;
    c->r[6] = 0x30000;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *W(ARG(0) + 96) = 0x30000;
    *W(ARG(0) + 100) = 0;
    c->r[5] = 0xFFFFB800u;
    *W(ARG(0) + 104) = 0;
    *W(ARG(0) + 108) = 0xFFFFB800u;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x1F;
    c->r[31] = 0x089855C8u; f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): +7 = 7, speeds cleared but +108 = -0xB000, +38 cleared, then 0x0886163C (fighter, 0x21)
   (0x20 frame). */
SFA_FUNC(089870D8, step_7_fall_then_6163c) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 7) = 7;
    *W(ARG(0) + 104) = 0;
    *W(ARG(0) + 100) = 0;
    *W(ARG(0) + 96) = 0;
    *H(ARG(0) + 38) = 0;
    c->r[5] = 0xFFFF5000u;
    *W(ARG(0) + 108) = 0xFFFF5000u;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x21;
    c->r[31] = 0x0898710Cu; f_0886163C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its two followers (+0x70, +0x74) put at its +18 (the second at its +22 too), where they
   exist. */
SFA_FUNC(0898D50C, followers_to_obj) {
    gaddr o = ARG(0);
    c->r[6] = *W(o + 0x70);
    c->r[5] = *W(o + 0x74);
    if (c->r[6] != 0) {
        c->r[7] = (uint32_t)S16(o + 18);
        *H(c->r[6] + 18) = (uint16_t)c->r[7];
    }
    if (c->r[5] == 0) return;
    c->r[6] = (uint32_t)S16(o + 18);
    *H(c->r[5] + 18) = (uint16_t)c->r[6];
    ARG(0) = (uint32_t)S16(o + 22);
    *H(c->r[5] + 22) = (uint16_t)ARG(0);
}

/* (obj, fighter): unless the fighter's +77 is set, the object's +196 one up, +78 and +74 = 1; then
   0x08861BE8 on the fighter (0x20 frame). */
SFA_FUNC(08990544, mark_hit_then_61be8) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(1) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == 0) {
        c->r[6] = (uint32_t)S8(ARG(0) + 196) + 1u;
        c->r[7] = 1;
        *B(ARG(0) + 196) = (uint8_t)c->r[6];
        *B(ARG(0) + 78) = 1;
        *B(ARG(0) + 74) = 1;
    }
    ARG(0) = ARG(1);
    c->r[31] = 0x08990578u; f_08861BE8(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089925D8, by_62004_c614_e) { by_62004_c614(c, 0x089925ECu); }
SFA_FUNC(08998928, by_62004_c614_f) { by_62004_c614(c, 0x0899893Cu); }

SFA_FUNC(0899814C, count_82_469c_or_go_j) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1u;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if (c->r[5] == 0) { c->r[31] = 0x08998174u; f_0886469C(c); }
    else { c->r[31] = 0x08998188u; f_08861848(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

void f_089A648C(Cpu *c); void f_088D3A64(Cpu *c); void f_0886DEC8(Cpu *c);

/* (fighter): landed (+75 below zero), 0x0886A530 and 0x08864740; otherwise 0x08861848 (0x20 frame,
   s0). */
SFA_FUNC(0899ADDC, landed_a530_4740_or_go) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        c->r[31] = 0x0899AE0Cu; f_0886A530(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0899AE14u; f_08864740(c);
    } else {
        c->r[31] = 0x0899ADFCu; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): unless its +77 is set, its +7 one up and its x and y speeds stopped (+96, +100, +104);
   then 0x08861848 (0x20 frame). */
SFA_FUNC(0899CA7C, step_up_stop_unless_77) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 7);
        *W(ARG(0) + 100) = 0;
        c->r[5] += 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        *W(ARG(0) + 104) = 0;
        *W(ARG(0) + 96) = 0;
    }
    c->r[31] = 0x0899CAB0u; f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): with its +77 set, its +7 one up, +77 cleared and +73 = 1; then 0x08861848 (0x20 frame). */
SFA_FUNC(0899F6B0, done_77_step_up_73) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        c->r[6] = 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        *B(ARG(0) + 77) = 0;
        *B(ARG(0) + 73) = 1;
    }
    c->r[31] = 0x0899F6E4u; f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): unless its +77 is set, its +7 one up, +237 cleared and +573 = 4; then 0x08861848 (0x20
   frame). */
SFA_FUNC(089A1364, step_up_573_unless_77) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        c->r[6] = 4;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        *B(ARG(0) + 237) = 0;
        *B(ARG(0) + 573) = 4;
    }
    c->r[31] = 0x089A1398u; f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089A1FD4, obj_move_xy_accel_g) { move_xy_accel_each(c); }

/* (obj): its step one up when landed (+75 below zero), then 0x088219B0 and 0x08821424 (0x20 frame,
   s0). */
SFA_FUNC(089A24EC, landed_next_step_b0_end) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = *B(c->r[16] + 4) + 1u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089A2518u; f_088219B0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089A2520u; f_08821424(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* The end of a routine with the object in s0 (0x20 frame): steps (1, 0, 7, 0), +236 = 5, +235 = a0,
   +196 cleared, then 0x089A648C on it. */
SFA_FUNC(089A5C00, tail_steps_5_then_a648c) {
    gaddr o = c->r[16];
    *B(o + 4) = 1; *B(o + 5) = 0; *B(o + 6) = 7; *B(o + 7) = 0;
    c->r[5] = 5;
    *B(o + 236) = 5;
    *B(o + 235) = (uint8_t)ARG(0);
    *B(o + 196) = 0;
    ARG(0) = o;
    c->r[31] = 0x089A5C30u; f_089A648C(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +7 = 1, then 0x0887D144, 0x0886D468, 0x088370D8 and 0x088616EC (fighter, 0x13) (0x20
   frame, s0). */
SFA_FUNC(089A72F4, step_1_d144_d468_70d8_then_616ec) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 7) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089A7314u; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089A731Cu; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089A7324u; f_088370D8(c);
    ARG(0) = c->r[16]; ARG(1) = 0x13;
    c->r[31] = 0x089A7330u; f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848, then 0x0886DEC8 when its +76 is set, else 0x0886DDCC (0x20 frame, s0). */
SFA_FUNC(089A84DC, go_then_by_76) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089A84F0u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    int set = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (set) { c->r[31] = 0x089A8504u; f_0886DEC8(c); }
    else { c->r[31] = 0x089A8514u; f_0886DDCC(c); }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): moved on both axes, its y speed grows by +108; how high it is above its +132 (+22 - +132)
   returned. */
SFA_FUNC(089ABE88, obj_move_height) {
    gaddr o = ARG(0);
    c->r[7] = *W(o + 100); c->r[8] = *W(o + 96);
    c->r[5] = *W(o + 20) + c->r[7];
    c->r[6] = *W(o + 16) + c->r[8];
    *W(o + 20) = c->r[5];
    *W(o + 16) = c->r[6];
    c->r[5] = *W(o + 108);
    c->r[2] = (uint32_t)S16(o + 22);
    c->r[6] = (uint32_t)S16(o + 132);
    c->r[5] = c->r[7] + c->r[5];
    *W(o + 100) = c->r[5];
    c->r[2] -= c->r[6];
}

/* (fighter): its +82 count one down; at zero its +7 one up; then 0x08861848 (0x20 frame). */
SFA_FUNC(089AD39C, count_82_then_step_up_b) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1u;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
    }
    c->r[31] = 0x089AD3D0u; f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089AD694, count_82_469c_or_go_k) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1u;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if (c->r[5] == 0) { c->r[31] = 0x089AD6BCu; f_0886469C(c); }
    else { c->r[31] = 0x089AD6D0u; f_08861848(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089AE038, landed_4740_or_db2c_go_d) { landed_4740_or_db2c_go(c, 0x089AE058u, 0x089AE068u); }
SFA_FUNC(089AE1E8, landed_4740_or_db2c_go_e) { landed_4740_or_db2c_go(c, 0x089AE208u, 0x089AE218u); }
SFA_FUNC(089AE7E0, landed_4740_or_db2c_go_f) { landed_4740_or_db2c_go(c, 0x089AE800u, 0x089AE810u); }

SFA_FUNC(089AEDA0, step_up_face_speed_then_616ec_b) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = *W(ARG(0) + 96);
    c->r[6] = 10;
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = 10;
    if (c->r[5] != 0) {
        c->r[5] = (int32_t)c->r[5] < 0;
        *B(ARG(0) + 11) = (uint8_t)c->r[5];
    }
    ARG(1) = 6;
    c->r[31] = 0x089AEDD4u; f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089B030C, step_up_83_turn_then_6163c_c) { step_up_83_turn_then_6163c(c, 0x089B0340u); }
SFA_FUNC(089B2890, by_62004_yes_c614_e) { by_62004_yes_c614(c, 0x089B28A4u); }

/* (obj): 0x088D3EC0, then with its +77 set, +828 takes it and +7 goes one up (0x20 frame, s0). */
SFA_FUNC(089B4348, d3ec0_then_note_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089B435Cu; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        c->r[5] = *B(c->r[16] + 7);
        *W(c->r[16] + 828) = ARG(0);
        ARG(0) = c->r[5] + 1u;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* The end of a routine with s0, s1 kept (0x20 frame): s0's +7 = 2, then 0x088D3A64 (s0, 0 when its
   +508 is below 32, else 1). */
SFA_FUNC(089B8860, tail_step_2_3a64_by_508) {
    ARG(0) = 2;
    c->r[5] = (uint32_t)S16(c->r[16] + 508);
    *B(c->r[16] + 7) = 2;
    c->r[5] = (int32_t)c->r[5] < 32;
    ARG(1) = c->r[5] != 0 ? 0 : 1;
    ARG(0) = c->r[16];
    c->r[31] = 0x089B88C0u; f_088D3A64(c);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): 0x088D3EC0, then once landed (+75 below zero) it turns round and 0x0886469C (0x20 frame,
   s0). */
SFA_FUNC(089BB0AC, d3ec0_then_landed_turn) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089BB0C0u; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *B(c->r[16] + 11) ^ 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        c->r[31] = 0x089BB0E0u; f_0886469C(c);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): its +7 one up, 0x0886D468, 0x088370D8, then 0x088616EC (fighter, its +194 + 0x28)
   (0x20 frame, s0). */
SFA_FUNC(089BC734, step_up_d468_70d8_then_616ec_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[31] = 0x089BC754u; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089BC75Cu; f_088370D8(c);
    ARG(1) = (uint32_t)S8(c->r[16] + 194) + 0x28;
    ARG(0) = c->r[16];
    c->r[31] = 0x089BC76Cu; f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

void f_08821044(Cpu *c); void f_089E0324(Cpu *c); void f_089E11C8(Cpu *c);

/* (fighter): with its +77 set, its +7 one up and 0x0886B144 (fighter, 0x27); otherwise 0x088D3EC0
   (0x20 frame). */
SFA_FUNC(089BD7F4, step_up_b144_or_d3ec0) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[6] = *B(ARG(0) + 7) + 1u;
        ARG(1) = 0x27;
        *B(ARG(0) + 7) = (uint8_t)c->r[6];
        c->r[31] = 0x089BD81Cu; f_0886B144(c);
    } else {
        c->r[31] = 0x089BD830u; f_088D3EC0(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): unless its +76 is set, its +7 one up and 0x088616EC (fighter, 0x36); otherwise
   0x088D3EC0 (0x20 frame). */
SFA_FUNC(089BDA08, step_up_616ec_or_d3ec0) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[6] = *B(ARG(0) + 7) + 1u;
        ARG(1) = 0x36;
        *B(ARG(0) + 7) = (uint8_t)c->r[6];
        c->r[31] = 0x089BDA30u; f_088616EC(c);
    } else {
        c->r[31] = 0x089BDA44u; f_088D3EC0(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089BDD08, d3ec0_then_landed_turn_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089BDD1Cu; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *B(c->r[16] + 11) ^ 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        c->r[31] = 0x089BDD3Cu; f_0886469C(c);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x088D3EC0, then 0x08864740 once landed (+75 below zero), else 0x0886DB2C (0x20 frame, s0). */
SFA_FUNC(089C1A54, d3ec0_then_4740_or_db2c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089C1A68u; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    int landed = (int32_t)ARG(0) < 0;
    ARG(0) = c->r[16];
    if (landed) { c->r[31] = 0x089C1A7Cu; f_08864740(c); }
    else { c->r[31] = 0x089C1A8Cu; f_0886DB2C(c); }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): landed (+75 below zero), 0x0886469C; otherwise 0x0886DB2C and 0x088D3EC0 (0x20 frame, s0).
   Four copies. */
static void landed_469c_or_db2c_d3ec0(Cpu *c, uint32_t back_land, uint32_t back_air) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) { c->r[31] = back_land; f_0886469C(c); }
    else {
        c->r[31] = back_air; f_0886DB2C(c);
        ARG(0) = c->r[16]; c->r[31] = back_air + 8; f_088D3EC0(c);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
SFA_FUNC(089C1A9C, landed_469c_or_db2c_d3ec0_a) { landed_469c_or_db2c_d3ec0(c, 0x089C1ABCu, 0x089C1ACCu); }
SFA_FUNC(089C2CF0, landed_469c_or_db2c_d3ec0_b) { landed_469c_or_db2c_d3ec0(c, 0x089C2D10u, 0x089C2D20u); }
SFA_FUNC(089C8410, landed_469c_or_db2c_d3ec0_c) { landed_469c_or_db2c_d3ec0(c, 0x089C8430u, 0x089C8440u); }
SFA_FUNC(089C8810, landed_469c_or_db2c_d3ec0_d) { landed_469c_or_db2c_d3ec0(c, 0x089C8830u, 0x089C8840u); }

/* (obj): its owner's (+92) +653 = 1, then the handler its +7 picks from the table at 0x08AB5E70
   (0x20 frame). */
SFA_FUNC(089C9964, owner_653_then_step_5e70) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 92);
    c->r[6] = 1;
    *B(c->r[5] + 653) = 1;
    c->r[6] = 0x08AB5E70u;
    c->r[5] = *W((*B(ARG(0) + 7) << 2) + 0x08AB5E70u);
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = 0x089C9998u; rt_call_indirect(c, c->r[5]);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089CE4D8, landed_step_2_or_b0_c4_b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) { ARG(0) = 2; *B(c->r[16] + 4) = 2; }
    else {
        c->r[31] = 0x089CE504u; f_088219B0(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089CE50Cu; f_088215C4(c);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): landed (+75 below zero), its +5 one up and 0x089D8C40 (obj, n); otherwise 0x08821AA8 (0x20
   frame). */
static void landed_up_5_then_d8c40(Cpu *c, uint32_t n, uint32_t back_land, uint32_t back_air) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[6] = *B(ARG(0) + 5) + 1u;
        ARG(1) = n;
        *B(ARG(0) + 5) = (uint8_t)c->r[6];
        c->r[31] = back_land; f_089D8C40(c);
    } else {
        c->r[31] = back_air; f_08821AA8(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(089CF9D0, landed_up_5_d8c40_18_a) { landed_up_5_then_d8c40(c, 0x18, 0x089CF9F8u, 0x089CFA0Cu); }
SFA_FUNC(089D0914, landed_up_5_d8c40_19) { landed_up_5_then_d8c40(c, 0x19, 0x089D093Cu, 0x089D0950u); }
SFA_FUNC(089D0E34, landed_up_5_d8c40_1f) { landed_up_5_then_d8c40(c, 0x1F, 0x089D0E5Cu, 0x089D0E70u); }
SFA_FUNC(089D1EAC, landed_up_5_d8c40_18_b) { landed_up_5_then_d8c40(c, 0x18, 0x089D1ED4u, 0x089D1EE8u); }
SFA_FUNC(089D1FCC, landed_up_5_d8c40_1d) { landed_up_5_then_d8c40(c, 0x1D, 0x089D1FF4u, 0x089D2008u); }
SFA_FUNC(089D286C, landed_up_5_d8c40_18_c) { landed_up_5_then_d8c40(c, 0x18, 0x089D2894u, 0x089D28A8u); }
SFA_FUNC(089D3FE8, landed_up_5_d8c40_0_a) { landed_up_5_then_d8c40(c, 0, 0x089D4010u, 0x089D4024u); }
SFA_FUNC(089D4410, landed_up_5_d8c40_0_b) { landed_up_5_then_d8c40(c, 0, 0x089D4438u, 0x089D444Cu); }
SFA_FUNC(089D4AE8, landed_up_5_d8c40_b) { landed_up_5_then_d8c40(c, 0xB, 0x089D4B10u, 0x089D4B24u); }
SFA_FUNC(089D5578, landed_up_5_d8c40_0_c) { landed_up_5_then_d8c40(c, 0, 0x089D55A0u, 0x089D55B4u); }

/* (obj, other): unless the other's +2 is below the object's +120, its +5 one up and +78 = mark. */
static void up_5_mark_78_unless_below_120(Cpu *c, uint32_t mark) {
    c->r[6] = *B(ARG(0) + 120);
    c->r[5] = (int32_t)S16(ARG(1) + 2) < (int32_t)c->r[6];
    if (c->r[5] != 0) return;
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = mark;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    *B(ARG(0) + 78) = (uint8_t)mark;
}
SFA_FUNC(089CFB44, up_5_mark_78_1) { up_5_mark_78_unless_below_120(c, 1); }
SFA_FUNC(089D05EC, up_5_mark_78_2_a) { up_5_mark_78_unless_below_120(c, 2); }
SFA_FUNC(089D1B48, up_5_mark_78_2_b) { up_5_mark_78_unless_below_120(c, 2); }
SFA_FUNC(089DBD5C, up_5_mark_78_2_c) { up_5_mark_78_unless_below_120(c, 2); }

/* (obj): with its +77 set, its +5 one up, +77 cleared and +74 = 4; then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D265C, done_77_up_5_74) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 5) + 1u;
        c->r[6] = 4;
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
        *B(ARG(0) + 77) = 0;
        *B(ARG(0) + 74) = 4;
    }
    c->r[31] = 0x089D2690u; f_08821AA8(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 0x08821044, its +5 one up while its +100 is below zero, then 0x08821AA8 (0x20 frame, s0).
   Two copies. */
static void f1044_up_5_if_falling(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = back; f_08821044(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 5) + 1u;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16];
    c->r[31] = back + 32; f_08821AA8(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
SFA_FUNC(089D5C2C, f1044_up_5_if_falling_a) { f1044_up_5_if_falling(c, 0x089D5C40u); }
SFA_FUNC(089D5E18, f1044_up_5_if_falling_b) { f1044_up_5_if_falling(c, 0x089D5E2Cu); }

/* (obj): unless its +77 is set, its +5 one up and the library routine 0x089E0324 (6); then
   0x08821AA8 (0x20 frame, s0). */
SFA_FUNC(089D632C, up_5_e0324_unless_77) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 5) + 1u;
        ARG(0) = 6;
        *B(c->r[16] + 5) = (uint8_t)c->r[5];
        c->r[31] = 0x089D6358u; f_089E0324(c);
    }
    ARG(0) = c->r[16];
    c->r[31] = 0x089D6360u; f_08821AA8(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): landed (+75 below zero), its +5 one up and 0x089D8C40 (obj, its +138 as a half-word)
   (0x20 frame). */
SFA_FUNC(089D8328, landed_up_5_d8c40_138) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(ARG(0) + 5) + 1u;
        c->r[6] = (uint32_t)S8(ARG(0) + 138) << 24;
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[6] >> 24) & 0xFFFF;
        c->r[31] = 0x089D835Cu; f_089D8C40(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* The end of a routine with s0, s1 kept (0x20 frame): when s1 is 0x29, 0x089E11C8 (s0 + 0x20,
   0x08ACC460, 16); then the word at 0x092E0980 set to 1. */
SFA_FUNC(089DA29C, tail_e11c8_29_then_0980) {
    int copy = c->r[17] == 0x29;
    ARG(0) = 1;
    if (copy) {
        ARG(1) = 0x08ACC460u;
        ARG(0) = c->r[16] + 0x20;
        ARG(2) = 0x10;
        c->r[31] = 0x089DA2BCu; f_089E11C8(c);
        ARG(0) = 1;
    }
    ARG(1) = 0x092E0000u;
    *W(0x092E0980u) = ARG(0);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}
