/* More step routines no scenario reaches (character steps, object steps, small searches), each
 * written by hand from its translation, the registers each leaves set kept as the PSP code leaves
 * them. Checked with the snapshot test (snaptest.c) where it can run them.
 */
#include "step.h"
#include "../guest_mem.h"

void f_0880A6CC(Cpu *c); void f_08847FE4(Cpu *c); void f_08848050(Cpu *c); void f_088215C4(Cpu *c);
void f_0884E5A0(Cpu *c); void f_0884E518(Cpu *c); void f_088214E8(Cpu *c); void f_0880AEA8(Cpu *c);
void f_08861848(Cpu *c); void f_0886163C(Cpu *c); void f_0882324C(Cpu *c); void f_0886469C(Cpu *c);

static void frame_out(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }
static void frame_s0_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (n, x, y): 0x0880A6CC (the n-th half-word of the table at 0x08A03CDC, 6, x, y, 0) (0x30 frame). */
SFA_FUNC(0880A838, a6cc_from_table) {
    c->r[29] -= 0x30;
    c->r[7] = ARG(2) << 16;
    c->r[6] = (uint32_t)((int32_t)(ARG(1) << 16) >> 16);
    ARG(0) = ((ARG(0) & 0xFF) << 1) + 0x08A03CDCu;
    c->r[7] = (uint32_t)((int32_t)c->r[7] >> 16);
    c->r[5] = 6;
    *W(c->r[29] + 32) = c->r[31];
    c->r[8] = 0;
    c->r[31] = 0x0880A870u; f_0880A6CC(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (obj): when any of buttons 0x8180 is held (the word at 0x08B014D8): at step 15, +2 = 5, +9 = 1 and
 * step 1; at any other step, +2 cleared. */
SFA_FUNC(08818A50, obj_on_buttons_8180) {
    c->r[5] = *W(0x08B014D8u) & 0x8180u;
    if (c->r[5] == 0) return;
    c->r[5] = (uint32_t)S8(ARG(0) + 4);
    c->r[6] = 0xF;
    int other = c->r[5] != c->r[6];
    c->r[5] = 5;
    if (other) { *B(ARG(0) + 2) = 0; return; }
    c->r[6] = 1;
    *B(ARG(0) + 2) = 5;
    *B(ARG(0) + 9) = 1;
    *B(ARG(0) + 4) = 1;
}

/* (obj): its +84 = 2 x +3 - 16, plus 0x1D when that is the byte at 0x09523C63 (its low bit left
 * out), else plus 0x1E. */
SFA_FUNC(08818E78, obj_84_from_3) {
    c->r[6] = 0x09523C60u;
    c->r[5] = (uint32_t)*B(ARG(0) + 3) * 2 - 16;
    c->r[6] = (uint32_t)S8(0x09523C63u);
    c->r[5] = (uint32_t)(int32_t)(int8_t)c->r[5];
    c->r[6] &= 0xFE;
    c->r[5] += c->r[6] != c->r[5] ? 0x1E : 0x1D;
    *H(ARG(0) + 84) = (uint16_t)c->r[5];
}

/* (obj, rec): the rec's +12 = 1 when the fighter of the obj's side (+53 bit 0) has +337 set, else 2. */
SFA_FUNC(08838264, rec_12_by_side) {
    ARG(0) = (uint32_t)S8(ARG(0) + 53) & 1u;
    ARG(0) = ARG(0) == 0 ? 0x092E4338u : 0x092E3EA0u;
    ARG(0) = (uint32_t)S8(ARG(0) + 337);
    ARG(0) = ARG(0) != 0 ? 1 : 2;
    *B(ARG(1) + 12) = (uint8_t)ARG(0);
}

/* (obj): its +128 one up and +3 cleared, then the routine for its kind (+92) from the table (0x20 frame). */
static void count_128_then_kind(Cpu *c, uint32_t table, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 128) + 1u;
    c->r[6] = *B(ARG(0) + 92);
    *B(ARG(0) + 128) = (uint8_t)c->r[5];
    c->r[5] = c->r[6] << 2;
    c->r[6] = table;
    *B(ARG(0) + 3) = 0;
    c->r[5] = *W(c->r[5] + c->r[6]);
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = back; rt_call_indirect(c, c->r[5]);
    frame_out(c);
}
SFA_FUNC(088426C4, count_128_kind_a) { count_128_then_kind(c, 0x08A12CC0u, 0x088426FCu); }
SFA_FUNC(088EA008, count_128_kind_b) { count_128_then_kind(c, 0x08A3F358u, 0x088EA040u); }

/* The end of a routine with the object in s0 (0x20 frame): by a0, 3 runs 0x08847FE4 and 4 runs
 * 0x08848050 on it; then 0x088215C4 on it when its +1 is set. */
SFA_FUNC(08847E2C, tail_by_3_or_4) {
    c->r[5] = 3;
    if (ARG(0) == c->r[5]) {
        c->r[5] = 4;
        ARG(0) = c->r[16]; c->r[31] = 0x08847E40u; f_08847FE4(c);
        ARG(0) = *B(c->r[16] + 1);
    } else {
        c->r[5] = 4;
        if (ARG(0) != c->r[5]) ARG(0) = *B(c->r[16] + 1);
        else {
            ARG(0) = c->r[16]; c->r[31] = 0x08847E5Cu; f_08848050(c);
            ARG(0) = *B(c->r[16] + 1);
        }
    }
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08847E70u; f_088215C4(c); }
    frame_s0_out(c);
}

/* The end of a routine with the object in s0 (0x20 frame): its count at +74 one down, or when it is
 * out, 0x0884E518 when 0x0884E5A0 says so; then 0x088214E8 (s0, 0x20). */
SFA_FUNC(0884E494, tail_count_74) {
    ARG(0) = (uint32_t)S8(c->r[16] + 74);
    int running = ARG(0) != 0;
    ARG(0) -= 1;
    if (running) *B(c->r[16] + 74) = (uint8_t)ARG(0);
    else {
        ARG(0) = c->r[16]; c->r[31] = 0x0884E4A8u; f_0884E5A0(c);
        ARG(0) = c->r[16];
        if (c->r[2] != 0) { c->r[31] = 0x0884E4B8u; f_0884E518(c); }
    }
    ARG(0) = c->r[16];
    c->r[5] = 0x20;
    c->r[31] = 0x0884E508u; f_088214E8(c);
    frame_s0_out(c);
}

/* (fighter, side): unless its +657 is that side, 0x0880AEA8 (0, its record's +132, 0, +13 + 1, 1) (0x30 frame). */
static void aea8_unless_side(Cpu *c, uint32_t back) {
    c->r[29] -= 0x30;
    c->r[6] = *W(ARG(0) + 416);
    c->r[8] = (uint32_t)S8(ARG(0) + 657);
    c->r[7] = (uint32_t)((int32_t)(ARG(1) << 24) >> 24);
    *W(c->r[29] + 32) = c->r[31];
    c->r[5] = *W(c->r[6] + 132);
    if (c->r[8] != c->r[7]) {
        c->r[7] = *B(ARG(0) + 13) + 1u;
        ARG(0) = 0; c->r[6] = 0; c->r[8] = 1;
        c->r[31] = back; f_0880AEA8(c);
    }
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}
SFA_FUNC(0886F734, aea8_unless_side_a) { aea8_unless_side(c, 0x0886F76Cu); }
SFA_FUNC(0886F9F8, aea8_unless_side_b) { aea8_unless_side(c, 0x0886FA30u); }

/* (obj): its +18 moved by the owner's (+88) amount from the table at 0x08A24C80 (by the owner's
 * +338), forward or back by the owner's facing (+11). */
SFA_FUNC(0888239C, obj_x_by_owner_table) {
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = (uint32_t)S16(ARG(0) + 18);
    c->r[7] = (uint32_t)S8(c->r[5] + 338);
    c->r[8] = *B(c->r[5] + 11);
    c->r[5] = c->r[7] + c->r[7];
    c->r[7] = 0x08A24C80u;
    c->r[5] = (uint32_t)S16(c->r[5] + c->r[7]);
    c->r[5] = c->r[8] == 0 ? c->r[6] + c->r[5] : c->r[6] - c->r[5];
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
}

/* (obj): its angle at +10 turned by its +108 (the other way when +104 is below zero), kept in 0..0x3FF. */
SFA_FUNC(0888845C, obj_turn_10) {
    c->r[6] = *W(ARG(0) + 104);
    c->r[5] = *W(ARG(0) + 108);
    if ((int32_t)c->r[6] < 0) c->r[5] = 0 - c->r[5];
    c->r[5] = (uint32_t)(int32_t)(int16_t)c->r[5];
    c->r[6] = (uint32_t)S16(ARG(0) + 10);
    c->r[5] = (uint32_t)(int32_t)(int16_t)(c->r[5] + c->r[6]) & 0x3FFu;
    *H(ARG(0) + 10) = (uint16_t)c->r[5];
}

/* (obj): its count at +82 one down; when it runs out, the next step (+4, +5 cleared) and bit 4 of +424 set. */
SFA_FUNC(088A419C, count_82_then_424) {
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    if (c->r[5] != 0) return;
    c->r[5] = *B(ARG(0) + 4) + 1u;
    c->r[6] = (uint32_t)S16(ARG(0) + 424);
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    *B(ARG(0) + 5) = 0;
    c->r[5] = c->r[6] | 0x10;
    *H(ARG(0) + 424) = (uint16_t)c->r[5];
}

/* (obj): 0x088215C4 on it, then its step one up unless the half-word at 0x08E75910 is 1 (0x20 frame). */
static void c4_then_step_unless_5910(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = back; f_088215C4(c);
    c->r[5] = *H(0x08E75910u);
    ARG(0) = 1;
    if (c->r[5] != ARG(0)) {
        ARG(0) = *B(c->r[16] + 4) + 1u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    frame_s0_out(c);
}
SFA_FUNC(088A8AE8, c4_step_unless_5910_a) { c4_then_step_unless_5910(c, 0x088A8AFCu); }
SFA_FUNC(088A8BD4, c4_step_unless_5910_b) { c4_then_step_unless_5910(c, 0x088A8BE8u); }

/* (fighter): when bit 7 of its +75 is set, its +7 one up and 0x0886163C (fighter, 0); else
 * 0x08861848 (0x20 frame). */
SFA_FUNC(08860D28, step_by_75_high) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 0x80;
    if (c->r[5] == 0) { c->r[31] = 0x08860D68u; f_08861848(c); frame_out(c); return; }
    c->r[6] = *B(ARG(0) + 7) + 1u;
    c->r[5] = 0;
    *B(ARG(0) + 7) = (uint8_t)c->r[6];
    c->r[31] = 0x08860D54u; f_0886163C(c);
    frame_out(c);
}

/* (obj): its record's (+88) first of four slots (0xC0 apart, the owner at +40) that holds it let go. As
 * the PSP code has it, only the first slot is looked at. Then 0x0882324C (0x20 frame). */
SFA_FUNC(088B1E8C, let_go_of_slot) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = 3;
    *W(c->r[29] + 16) = c->r[31];
    for (;;) {
        c->r[7] = *W(c->r[5] + 40);
        int found = c->r[7] == ARG(0);
        c->r[6] -= 1;
        if (found) { *W(c->r[5] + 40) = 0; break; }
        int again = (int32_t)c->r[6] < 0;
        c->r[5] += 0xC0;
        if (!again) break;
    }
    c->r[31] = 0x088B1EC4u; f_0882324C(c);
    frame_out(c);
}

/* (byte): where it is in a zero-ended byte list, or -1. Three lists. */
static void find_in_list(Cpu *c, uint32_t list) {
    c->r[5] = list;
    c->r[6] = ARG(0) & 0xFF;
    ARG(0) = *B(list);
    c->r[2] = 0;
    while (ARG(0) != 0) {
        if (ARG(0) == c->r[6]) return;
        c->r[2] += 1;
        ARG(0) = *B(c->r[2] + list);
    }
    c->r[2] = 0xFFFFFFFFu;
}
SFA_FUNC(088C02F8, find_in_b39c) { find_in_list(c, 0x08A3B39Cu); }
SFA_FUNC(088C170C, find_in_b64c) { find_in_list(c, 0x08A3B64Cu); }
SFA_FUNC(088C34E0, find_in_c0a4) { find_in_list(c, 0x08A3C0A4u); }

/* (fighter): when bit 7 of its +75 is set, +828 = 1 if its owner's (+92) +112 is below zero, then
 * 0x0886469C; else 0x08861848 (0x20 frame). */
SFA_FUNC(088F0DD0, fighter_828_by_owner) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(ARG(0) + 92);
    if ((int32_t)c->r[6] >= 0) { c->r[31] = 0x088F0E10u; f_08861848(c); frame_out(c); return; }
    c->r[5] = (uint32_t)S16(c->r[5] + 112);
    int ahead = (int32_t)c->r[5] >= 0;
    c->r[5] = 1;
    if (!ahead) *W(ARG(0) + 828) = 1;
    c->r[31] = 0x088F0DFCu; f_0886469C(c);
    frame_out(c);
}

/* (fighter): +20 moved by +100, +100 sped by +108; step 5 when that is below zero; then 0x08861848 (0x20 frame). */
static void fall_then_5(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 20);
    c->r[6] = *W(ARG(0) + 100);
    c->r[7] = *W(ARG(0) + 108);
    *W(ARG(0) + 20) = c->r[5] + c->r[6];
    c->r[5] = c->r[6] + c->r[7];
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 100) = c->r[5];
    if ((int32_t)c->r[5] < 0) { c->r[5] = 5; *B(ARG(0) + 7) = 5; }
    c->r[31] = back; f_08861848(c);
    frame_out(c);
}
SFA_FUNC(088F462C, fall_then_5_a) { fall_then_5(c, 0x088F4664u); }
SFA_FUNC(088F941C, fall_then_5_b) { fall_then_5(c, 0x088F9454u); }

/* (fighter): when +75 is below zero, the steps restarted at 1 (+5..+7 cleared) and 0x0886163C
 * (fighter, 0); else 0x08861848 (0x20 frame). */
SFA_FUNC(088F6568, restart_by_75) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int ahead = (int32_t)c->r[5] >= 0;
    c->r[5] = 1;
    if (ahead) { c->r[31] = 0x088F65A8u; f_08861848(c); frame_out(c); return; }
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 5) = 0; *B(ARG(0) + 6) = 0; *B(ARG(0) + 7) = 0;
    c->r[5] = 0;
    c->r[31] = 0x088F6594u; f_0886163C(c);
    frame_out(c);
}

/* (fighter): its count at +82 one down; when out, +7 one up (and nothing called), else 0x08861848 (0x20 frame). */
SFA_FUNC(088FFD30, count_82_or_61848) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        frame_out(c);
        return;
    }
    c->r[31] = 0x088FFD58u; f_08861848(c);
    frame_out(c);
}

/* (fighter): when +75 is below zero, +6 = 1, its facing (+11) turned and 0x0886163C (fighter, 0x31);
 * else 0x08861848 (0x20 frame). */
SFA_FUNC(089003BC, turn_by_75) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x089003D8u; f_08861848(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 11);
    c->r[6] = 1;
    *B(ARG(0) + 6) = 1;
    c->r[5] ^= 1;
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
    c->r[5] = 0x31;
    c->r[31] = 0x089003FCu; f_0886163C(c);
    frame_out(c);
}

/* (obj): +5 one up, placed at y 0x100 and x 0x2E0 (or 0x220 when +139 is clear), +3 = 3. */
SFA_FUNC(089006B4, obj_place_by_139) {
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = 0x100;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S8(ARG(0) + 139);
    *H(ARG(0) + 22) = 0x100;
    *H(ARG(0) + 18) = c->r[5] == 0 ? 0x220 : 0x2E0;
    c->r[5] = 3;
    *B(ARG(0) + 3) = 3;
}

void f_0882196C(Cpu *c); void f_0886B144(Cpu *c); void f_088616EC(Cpu *c); void f_08821424(Cpu *c);
void f_08917870(Cpu *c); void f_0891B9E0(Cpu *c); void f_0891CDFC(Cpu *c); void f_08862004(Cpu *c);
void f_0886CA2C(Cpu *c); void f_08861674(Cpu *c);

/* The end of a routine with the object in s0 (0x20 frame): when the record in a2 has its +1 clear, the
 * object's +1 = 1, 0x0882196C (obj, the word at 0x08A3C8C4) and it placed at (0xA8, 0x58). */
SFA_FUNC(088CF4AC, tail_place_a8_58) {
    ARG(0) = (uint32_t)S8(ARG(2) + 1);
    int set = ARG(0) != 0;
    ARG(0) = 1;
    if (!set) {
        *B(c->r[16] + 1) = 1;
        ARG(0) = 0x08A3C87Cu;
        c->r[5] = *W(0x08A3C87Cu + 72);
        ARG(0) = c->r[16];
        c->r[31] = 0x088CF4D0u; f_0882196C(c);
        ARG(0) = 0xA8; c->r[5] = 0x58;
        *H(c->r[16] + 18) = 0xA8;
        *H(c->r[16] + 22) = 0x58;
    }
    frame_s0_out(c);
}

/* (fighter): when its +77 is below zero, +7 one up and 0x0886B144 (fighter, 0x58); then 0x08861848 (0x20 frame). */
SFA_FUNC(088FFB58, if_77_negative_up_58) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x58;
        c->r[31] = 0x088FFB88u; f_0886B144(c);
    }
    ARG(0) = c->r[16];
    c->r[31] = 0x088FFB90u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): its count at +234 one down if running; when +123 is above zero it is cleared and +234
 * set from the table at 0x08A51575 by +194. */
SFA_FUNC(089033D4, fighter_count_234) {
    c->r[5] = (uint32_t)S8(ARG(0) + 234);
    int idle = c->r[5] == 0;
    c->r[5] -= 1;
    if (!idle) *B(ARG(0) + 234) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S8(ARG(0) + 123);
    if ((int32_t)c->r[5] <= 0) return;
    c->r[5] = (uint32_t)S8(ARG(0) + 194);
    c->r[6] = 0x08A51575u;
    *B(ARG(0) + 123) = 0;
    c->r[5] = (uint32_t)S8(c->r[5] + c->r[6]);
    *B(ARG(0) + 234) = (uint8_t)c->r[5];
}

/* (fighter): when +75 is below zero, the steps restarted at 1 and 0x0886163C (fighter, 0); else
 * 0x08861848 (0x20 frame). */
SFA_FUNC(08905B44, restart_by_75_b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int below = (int32_t)c->r[5] < 0;
    c->r[5] = 1;
    if (!below) { c->r[31] = 0x08905B60u; f_08861848(c); frame_out(c); return; }
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 5) = 0; *B(ARG(0) + 6) = 0; *B(ARG(0) + 7) = 0;
    c->r[5] = 0;
    c->r[31] = 0x08905B84u; f_0886163C(c);
    frame_out(c);
}

/* (fighter): when its +77 is set, +7 one up, +73 = 1 and +0x33C cleared; then 0x08861848 (0x20 frame). */
SFA_FUNC(0890AFFC, if_77_up_73) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        c->r[6] = 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        *B(ARG(0) + 73) = 1;
        c->r[5] = ARG(0) + 0x334;
        *B(c->r[5] + 8) = 0;
    }
    c->r[31] = 0x0890B034u; f_08861848(c);
    frame_out(c);
}

/* (fighter): step 4; the half-word at 0x08B03F9A = 0xF (0x35 when bit 7 of +386 is set), then
 * 0x088616EC (fighter, it) (0x20 frame). */
SFA_FUNC(08911178, step_4_with_3f9a) {
    c->r[29] -= 0x20;
    c->r[5] = 4;
    *B(ARG(0) + 7) = 4;
    c->r[6] = 0xF;
    c->r[5] = 0x08B00000u;
    *H(0x08B03F9Au) = 0xF;
    c->r[6] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] &= 0x80;
    int clear = c->r[6] == 0;
    c->r[6] = 0x35;
    if (!clear) *H(0x08B03F9Au) = 0x35;
    c->r[5] = *H(0x08B03F9Au);
    c->r[31] = 0x089111B0u; f_088616EC(c);
    frame_out(c);
}

/* (obj): its count at +82 one down; while it is not below zero, 0x08821424; else step 2 (0x20 frame). */
SFA_FUNC(08913648, count_82_or_step_2) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x08913684u; f_08821424(c); frame_out(c); return; }
    c->r[5] = 2;
    *B(ARG(0) + 4) = 2;
    frame_out(c);
}

/* (fighter): when its +77 is set, +82 cleared, +7 one up and 0x08917870; then 0x08861848 (0x20 frame). */
SFA_FUNC(08915894, if_77_up_then_17870) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *H(c->r[16] + 82) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[31] = 0x089158C4u; f_08917870(c);
    }
    ARG(0) = c->r[16];
    c->r[31] = 0x089158CCu; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): 0x0891B9E0, then when its +77 is set, +77 cleared and +7 one up; then 0x08861848 (0x20 frame). */
SFA_FUNC(0891B150, b9e0_then_if_77_up) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0891B164u; f_0891B9E0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16];
    c->r[31] = 0x0891B188u; f_08861848(c);
    frame_s0_out(c);
}
/* (fighter): 0x0891B9E0, then when its +77 is set, +7 one up and 0x0891CDFC; then 0x08861848 (0x20 frame). */
SFA_FUNC(0891B198, b9e0_then_if_77_cdfc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0891B1ACu; f_0891B9E0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[31] = 0x0891B1CCu; f_0891CDFC(c);
    }
    ARG(0) = c->r[16];
    c->r[31] = 0x0891B1D4u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): when +75 is below zero, +7 one up, +82 = 0x45 and 0x0886163C (fighter, 0x23); else
 * 0x08861848 (0x20 frame). */
SFA_FUNC(08925058, up_45_by_75) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x08925074u; f_08861848(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 7) + 1u;
    c->r[6] = 0x45;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *H(ARG(0) + 82) = 0x45;
    c->r[5] = 0x23;
    c->r[31] = 0x08925098u; f_0886163C(c);
    frame_out(c);
}

/* (fighter): when its +77 is 1, step 2 at +7 and 0x0886B144 (fighter, 0x83); then 0x08861848 (0x20 frame). */
SFA_FUNC(089284B4, if_77_one_step_2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == c->r[6]) {
        ARG(0) = 2;
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16];
        c->r[5] = 0x83;
        c->r[31] = 0x089284E4u; f_0886B144(c);
    }
    ARG(0) = c->r[16];
    c->r[31] = 0x089284ECu; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): when 0x08862004 says so, it turns round (+11) and 0x0886469C; else 0x08861848 (0x20 frame). */
SFA_FUNC(0892E7E4, turn_if_62004) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0892E7F8u; f_08862004(c);
    if (c->r[2] != 0) {
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = c->r[16];
        c->r[5] ^= 1;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        c->r[31] = 0x0892E820u; f_0886469C(c);
    } else {
        ARG(0) = c->r[16];
        c->r[31] = 0x0892E808u; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (obj): its count at +82 one down; when it runs out, +5 one up and the speeds set (+100 0x10000,
 * +108 -0x2000). */
SFA_FUNC(089336B0, count_82_then_rise) {
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    if (c->r[5] != 0) return;
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = 0x10000;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[5] = 0xFFFFE000u;
    *W(ARG(0) + 100) = 0x10000;
    *W(ARG(0) + 108) = 0xFFFFE000u;
}

/* The end of a routine with the fighter in s0 (0x20 frame): steps 1, 0, 5, 0, 0x0886CA2C (s0, 2),
 * then 0x08861674 (s0, 0x31 + its +194). */
SFA_FUNC(0893CC40, tail_steps_1_0_5) {
    ARG(0) = 1;
    *B(c->r[16] + 4) = 1;
    ARG(0) = 5;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 5;
    *B(c->r[16] + 7) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 2;
    c->r[31] = 0x0893CC64u; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x31) & 0xFFFF;
    c->r[31] = 0x0893CC78u; f_08861674(c);
    frame_s0_out(c);
}

/* (obj): where it will land: its flight (x +16, y +20, speeds +96 / +100, accelerations +104 / +108)
 * run on until y reaches its floor (+132); that x kept at +0x3C0. 1 returned. */
SFA_FUNC(0893EC18, obj_landing_x) {
    c->r[11] = *W(ARG(0) + 16);
    c->r[10] = *W(ARG(0) + 96);
    c->r[9] = *W(ARG(0) + 20);
    c->r[8] = *W(ARG(0) + 100);
    c->r[7] = *W(ARG(0) + 104);
    c->r[6] = *W(ARG(0) + 108);
    c->r[5] = (uint32_t)S16(ARG(0) + 132);
    do {
        c->r[11] += c->r[10];
        c->r[9] += c->r[8];
        c->r[10] += c->r[7];
        c->r[2] = (int32_t)c->r[9] < (int32_t)c->r[5];
        c->r[8] += c->r[6];
    } while (c->r[2] == 0);
    ARG(0) += 0x3B8;
    *W(ARG(0) + 8) = c->r[11];
}

void f_0894CAF4(Cpu *c); void f_0886A530(Cpu *c); void f_0886DB2C(Cpu *c); void f_0887C614(Cpu *c);

/* (fighter): the word for its move (+338) from the table at 0x08A2002C, 12 on when +192 is set and
 * 6 on when +193 is, plus twice +194. */
SFA_FUNC(089408D0, fighter_move_entry) {
    c->r[6] = 0x08A2002Cu;
    c->r[5] = *W(((uint32_t)S8(ARG(0) + 338) << 2) + c->r[6]);
    c->r[6] = (uint32_t)S8(ARG(0) + 192);
    if (c->r[6] != 0) c->r[5] += 0xC;
    c->r[6] = (uint32_t)S8(ARG(0) + 193);
    if (c->r[6] != 0) c->r[5] += 6;
    ARG(0) = (uint32_t)S8(ARG(0) + 194);
    c->r[2] = c->r[5] + ARG(0) + ARG(0);
}

/* The end of a routine with the fighter in s0 (0x20 frame): its x speed (+96) turned back at a quarter,
 * +82 = 20 and +824 = a0 + 1. */
SFA_FUNC(089479C8, tail_bounce_quarter) {
    c->r[5] = *W(c->r[16] + 96);
    ARG(0) += 1;
    c->r[6] = (uint32_t)((int32_t)c->r[5] >> 2) >> 30;
    c->r[5] = (uint32_t)((int32_t)(c->r[5] + c->r[6]) >> 2);
    c->r[5] = 0 - c->r[5];
    c->r[6] = 0x14;
    *W(c->r[16] + 96) = c->r[5];
    *H(c->r[16] + 82) = 0x14;
    *W(c->r[16] + 824) = ARG(0);
    frame_s0_out(c);
}

/* (obj): moved: x (+18) by the low half of +96 (the other way when facing, +11) and y (+22) by +100. */
SFA_FUNC(08948328, obj_move_halves) {
    c->r[5] = *W(ARG(0) + 96);
    c->r[6] = *B(ARG(0) + 11);
    c->r[5] = (uint32_t)(int32_t)(int16_t)c->r[5];
    if (c->r[6] != 0) c->r[5] = (uint32_t)(int32_t)(int16_t)(0 - c->r[5]);
    c->r[6] = (uint32_t)S16(ARG(0) + 18);
    c->r[7] = (uint32_t)S16(ARG(0) + 22);
    c->r[5] += c->r[6];
    c->r[6] = *W(ARG(0) + 100);
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = c->r[7] + c->r[6];
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
}

/* (fighter): when 0x0894CAF4 says so, +7 one up and its +108 = -0x7000; then 0x08861848 (0x20 frame). */
SFA_FUNC(0894A240, if_caf4_up_drop) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0894A254u; f_0894CAF4(c);
    if (c->r[2] != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 0xFFFF9000u;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 108) = 0xFFFF9000u;
    }
    ARG(0) = c->r[16];
    c->r[31] = 0x0894A278u; f_08861848(c);
    frame_s0_out(c);
}

/* (obj): one step of its flight (x +16 by +96, +96 by +104, y +20 by +100, +100 by +108); whether
 * +100 is now below zero. */
SFA_FUNC(0894CAB4, obj_fly_step) {
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = *W(ARG(0) + 104);
    c->r[8] = *W(ARG(0) + 20);
    *W(ARG(0) + 16) = c->r[5] + c->r[6];
    c->r[5] = c->r[6] + c->r[7];
    c->r[6] = *W(ARG(0) + 100);
    *W(ARG(0) + 96) = c->r[5];
    c->r[5] = *W(ARG(0) + 108);
    c->r[7] = c->r[8] + c->r[6];
    *W(ARG(0) + 20) = c->r[7];
    c->r[2] = c->r[6] + c->r[5];
    *W(ARG(0) + 100) = c->r[2];
    c->r[2] = (int32_t)c->r[2] < 0;
}

/* (rec, fighter): rec +12 = 1 and +13 = 0x17 when the fighter's +112 is below +632 x +628, else 0x15. */
SFA_FUNC(0894D0A0, rec_by_fighter_reach) {
    c->r[6] = (uint32_t)S16(ARG(1) + 632);
    c->r[7] = (uint32_t)S8(ARG(1) + 628);
    c->r[8] = (uint32_t)S16(ARG(1) + 112);
    int64_t m = (int64_t)(int32_t)c->r[6] * (int32_t)c->r[7];
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    c->r[6] = (int32_t)c->r[8] < (int32_t)c->lo;
    c->r[5] = 1;
    c->r[6] = c->r[6] != 0 ? 0x17 : 0x15;
    *B(ARG(0) + 12) = 1;
    *B(ARG(0) + 13) = (uint8_t)c->r[6];
}

/* (fighter): when +75 is below zero, 0x0886A530 then 0x0886469C; else 0x0886DB2C then 0x08861848
 * (0x20 frame). Two copies. */
static void by_75_two_calls(Cpu *c, uint32_t neg, uint32_t pos) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = c->r[16]; c->r[31] = neg; f_0886A530(c);
        ARG(0) = c->r[16]; c->r[31] = neg + 8; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = pos; f_0886DB2C(c);
        ARG(0) = c->r[16]; c->r[31] = pos + 8; f_08861848(c);
    }
    frame_s0_out(c);
}
SFA_FUNC(089504A4, by_75_two_calls_a) { by_75_two_calls(c, 0x089504C4u, 0x089504DCu); }
SFA_FUNC(089513F4, by_75_two_calls_b) { by_75_two_calls(c, 0x08951414u, 0x0895142Cu); }

/* (fighter): unless its +77 is set, step 3, +73 = 1 and the speeds (+96, +104) taken from +100, +108;
 * then 0x08861848 (0x20 frame). */
SFA_FUNC(08950660, unless_77_step_3) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    int set = c->r[5] != 0;
    c->r[5] = 3;
    if (!set) {
        *B(ARG(0) + 7) = 3;
        c->r[6] = 1;
        c->r[5] = *W(ARG(0) + 100);
        *B(ARG(0) + 73) = 1;
        c->r[6] = *W(ARG(0) + 108);
        *W(ARG(0) + 96) = c->r[5];
        *W(ARG(0) + 104) = c->r[6];
    }
    c->r[31] = 0x08950698u; f_08861848(c);
    frame_out(c);
}

/* (fighter): as 0x089033D4, with the table at 0x08A7E84D. */
SFA_FUNC(08950EC4, fighter_count_234_b) {
    c->r[5] = (uint32_t)S8(ARG(0) + 234);
    int idle = c->r[5] == 0;
    c->r[5] -= 1;
    if (!idle) *B(ARG(0) + 234) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S8(ARG(0) + 123);
    if ((int32_t)c->r[5] <= 0) return;
    c->r[5] = (uint32_t)S8(ARG(0) + 194);
    c->r[6] = 0x08A7E84Du;
    *B(ARG(0) + 123) = 0;
    c->r[5] = (uint32_t)S8(c->r[5] + c->r[6]);
    *B(ARG(0) + 234) = (uint8_t)c->r[5];
}

/* (fighter): +7 one up, +73 cleared, +543 = 5, 0x0887C614, then 0x08861848 (0x20 frame). */
SFA_FUNC(08953F34, up_543_5_then_c614) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[5] = 5;
    *B(c->r[16] + 73) = 0;
    *B(c->r[16] + 543) = 5;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08953F64u; f_0887C614(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08953F6Cu; f_08861848(c);
    frame_s0_out(c);
}

/* As 0x0890AFFC: when +77 is set, +7 one up, +73 = 1 and +0x33C cleared; then 0x08861848. */
static void if_77_up_73_at(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        c->r[6] = 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        *B(ARG(0) + 73) = 1;
        c->r[5] = ARG(0) + 0x334;
        *B(c->r[5] + 8) = 0;
    }
    c->r[31] = back; f_08861848(c);
    frame_out(c);
}
SFA_FUNC(0895409C, if_77_up_73_b) { if_77_up_73_at(c, 0x089540D4u); }
SFA_FUNC(08954C38, if_77_up_73_c) { if_77_up_73_at(c, 0x08954C70u); }

/* (fighter): when its +77 is set, +7 one up and +0x337 = 10 (nothing called); else 0x08861848 (0x20 frame). */
SFA_FUNC(08955594, if_77_up_337) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) { c->r[31] = 0x089555B0u; f_08861848(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 7) + 1u;
    c->r[6] = 0xA;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    ARG(0) += 0x334;
    *B(ARG(0) + 3) = 0xA;
    frame_out(c);
}

/* (fighter): as 0x088F6568 (the steps restarted at 1 by +75). */
SFA_FUNC(08957F0C, restart_by_75_c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int ahead = (int32_t)c->r[5] >= 0;
    c->r[5] = 1;
    if (ahead) { c->r[31] = 0x08957F4Cu; f_08861848(c); frame_out(c); return; }
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 5) = 0; *B(ARG(0) + 6) = 0; *B(ARG(0) + 7) = 0;
    c->r[5] = 0;
    c->r[31] = 0x08957F38u; f_0886163C(c);
    frame_out(c);
}

/* (fighter): 0x08861848, then unless its +77 is set, +7 one up and +73 = 1 (0x20 frame). */
SFA_FUNC(08959254, f61848_then_unless_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08959268u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
    }
    frame_s0_out(c);
}

void f_0886B68C(Cpu *c); void f_088219B0(Cpu *c); void f_088616EC(Cpu *c); void f_0886DEC8(Cpu *c);
void f_08876998(Cpu *c); void f_0887C408(Cpu *c);

/* (fighter): when its +77 is below zero, +7 one up and 0x0886B68C (fighter, 0x2C); then 0x08861848 (0x20 frame). */
SFA_FUNC(0895A594, if_77_negative_up_b68c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x2C;
        c->r[31] = 0x0895A5C4u; f_0886B68C(c);
    }
    ARG(0) = c->r[16];
    c->r[31] = 0x0895A5CCu; f_08861848(c);
    frame_s0_out(c);
}

/* (obj): +5 one up, x speed (+96) 0xC0000 and +104 cleared, then 0x088219B0 and 0x08821424 (0x20 frame). */
SFA_FUNC(0895AE28, up_5_speed_c0000) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5) + 1u;
    c->r[5] = 0xC0000;
    *B(c->r[16] + 5) = (uint8_t)ARG(0);
    *W(c->r[16] + 96) = 0xC0000;
    *W(c->r[16] + 104) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0895AE58u; f_088219B0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0895AE60u; f_08821424(c);
    frame_s0_out(c);
}

/* (obj): its record (+88) let go of in the record's slot at +40 (+44 when the obj's +78 is set) when
 * the slot holds the record itself; then 0x0882324C (0x20 frame). */
SFA_FUNC(0895B96C, rec_slot_let_go) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 78);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(ARG(0) + 88);
    uint32_t slot = c->r[6] != 0 ? 44 : 40;
    c->r[6] = *W(c->r[5] + slot);
    if (c->r[6] == c->r[5]) *W(c->r[5] + slot) = 0;
    c->r[31] = 0x0895B9ACu; f_0882324C(c);
    frame_out(c);
}

/* (fighter): +7 one up, 0x0886B144 (fighter, 0x4D), +282 = 1, then 0x088616EC (fighter, 2) (0x20 frame). */
SFA_FUNC(0896A1A0, up_4d_then_282) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0x4D;
    c->r[31] = 0x0896A1C4u; f_0886B144(c);
    ARG(0) = 1;
    *B(c->r[16] + 282) = 1;
    ARG(0) = c->r[16];
    c->r[5] = 2;
    c->r[31] = 0x0896A1D8u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): as 0x088F6568 (the steps restarted at 1 by +75). */
SFA_FUNC(0896B7B4, restart_by_75_d) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int ahead = (int32_t)c->r[5] >= 0;
    c->r[5] = 1;
    if (ahead) { c->r[31] = 0x0896B7F4u; f_08861848(c); frame_out(c); return; }
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 5) = 0; *B(ARG(0) + 6) = 0; *B(ARG(0) + 7) = 0;
    c->r[5] = 0;
    c->r[31] = 0x0896B7E0u; f_0886163C(c);
    frame_out(c);
}

/* (fighter): 0x08861674 (fighter, twice its +194), or 0x1F for the second kind (+194 = 1) when the
 * low bits of +290 are set (0x20 frame). */
SFA_FUNC(0896BFF8, f61674_by_194) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 194);
    c->r[6] = 1;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == c->r[6]) {
        c->r[6] = *H(ARG(0) + 290) & 3u;
        c->r[5] += c->r[5];
        if (c->r[6] != 0) {
            c->r[5] = 0x1F;
            c->r[31] = 0x0896C028u; f_08861674(c);
            frame_out(c);
            return;
        }
    } else c->r[5] += c->r[5];
    c->r[5] &= 0xFFFF;
    c->r[31] = 0x0896C03Cu; f_08861674(c);
    frame_out(c);
}

/* (fighter): 0x08861848, then when its +77 is set, +77 cleared and +7 one up; then 0x0886DEC8 (0x20 frame). */
SFA_FUNC(08974F0C, f61848_if_77_up_dec8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08974F20u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16];
    c->r[31] = 0x08974F44u; f_0886DEC8(c);
    frame_s0_out(c);
}

/* (fighter): when bit 7 of its byte +o is set, +7 one up and 0x0886163C (fighter, k); else 0x08861848
 * (0x20 frame). */
static void up_by_bit7(Cpu *c, int o, int s8, uint32_t k, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = s8 ? (uint32_t)S8(ARG(0) + o) : *B(ARG(0) + o);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 0x80;
    if (c->r[5] == 0) { c->r[31] = b2; f_08861848(c); frame_out(c); return; }
    c->r[6] = *B(ARG(0) + 7) + 1u;
    c->r[5] = k;
    *B(ARG(0) + 7) = (uint8_t)c->r[6];
    c->r[31] = b1; f_0886163C(c);
    frame_out(c);
}
SFA_FUNC(0897A8F4, up_by_75_high_26) { up_by_bit7(c, 75, 1, 0x26, 0x0897A920u, 0x0897A934u); }
SFA_FUNC(0897AD44, up_by_75_high_2) { up_by_bit7(c, 75, 1, 2, 0x0897AD70u, 0x0897AD84u); }
SFA_FUNC(08989720, up_by_10_high_42) { up_by_bit7(c, 10, 0, 0x42, 0x0898974Cu, 0x08989760u); }

/* (fighter): 0x08861848, then when its +75 is set: step 2 at +7, +77 cleared and turned round (+11) (0x20 frame). */
SFA_FUNC(08980050, f61848_then_turn_by_75) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08980064u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    int clear = ARG(0) == 0;
    ARG(0) = 2;
    if (!clear) {
        c->r[5] = *B(c->r[16] + 11);
        *B(c->r[16] + 7) = 2;
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[5] ^ 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
    }
    frame_s0_out(c);
}

/* (fighter): its +128 = the word for its +112 in the list for its +346 (table at 0x08A92868), then
 * 0x08876998 (0x20 frame). */
SFA_FUNC(089808B8, fighter_128_from_lists) {
    c->r[29] -= 0x20;
    c->r[7] = 0x08A92868u;
    c->r[6] = (uint32_t)S16(ARG(0) + 112) << 2;
    c->r[5] = *W(((uint32_t)S8(ARG(0) + 346) << 2) + c->r[7]);
    c->r[5] = *W(c->r[5] + c->r[6]);
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 128) = c->r[5];
    c->r[31] = 0x089808F0u; f_08876998(c);
    frame_out(c);
}

/* (obj): when its +77 is set, +77 cleared and 0x0887C408 (its owner (+88), the owner's +337, 0x222);
 * then 0x088219B0 and 0x088215C4 (0x20 frame). */
SFA_FUNC(08982098, if_77_c408_222) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 77);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = *W(c->r[16] + 88);
    if (c->r[5] != 0) {
        *B(c->r[16] + 77) = 0;
        c->r[5] = (uint32_t)S8(ARG(0) + 337);
        c->r[6] = 0x222;
        c->r[31] = 0x089820C4u; f_0887C408(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089820CCu; f_088219B0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089820D4u; f_088215C4(c);
    frame_s0_out(c);
}

/* (obj): x (+16) moved by +96 (by its complement when not facing, +11; the amount kept in the word at
 * 0x08B04000), and +96 sped by +104. */
SFA_FUNC(08982394, obj_move_x_by_facing) {
    c->r[5] = *W(ARG(0) + 96);
    c->r[6] = 0x08B00000u;
    *W(0x08B04000u) = c->r[5];
    c->r[7] = *B(ARG(0) + 11);
    if (c->r[7] == 0) {
        c->r[5] = ~c->r[5];
        *W(0x08B04000u) = c->r[5];
    }
    c->r[6] = *W(ARG(0) + 16);
    c->r[7] = *W(ARG(0) + 96);
    c->r[5] = c->r[6] + c->r[5];
    c->r[6] = *W(ARG(0) + 104);
    *W(ARG(0) + 16) = c->r[5];
    c->r[5] = c->r[7] + c->r[6];
    *W(ARG(0) + 96) = c->r[5];
}

/* (fighter): +7 one up, thrown back (speeds -0x10000, 0x60000, 0, -0x4800), then 0x088616EC (fighter, 0x1F) (0x20 frame). */
SFA_FUNC(08985550, up_thrown_back) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1u;
    c->r[6] = 0xFFFF0000u;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *W(ARG(0) + 96) = 0xFFFF0000u;
    *W(ARG(0) + 100) = 0x60000;
    c->r[5] = 0xFFFFB800u;
    *W(ARG(0) + 104) = 0;
    *W(ARG(0) + 108) = 0xFFFFB800u;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = 0x1F;
    c->r[31] = 0x08985588u; f_088616EC(c);
    frame_out(c);
}

/* (fighter): 0x08861848, then unless its +77 is set, +7 one up and +591, +237 cleared (0x20 frame). */
SFA_FUNC(08985A90, f61848_unless_77_clear) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08985AA4u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 591) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 237) = 0;
    }
    frame_s0_out(c);
}

void f_08821044(Cpu *c); void f_0886DDCC(Cpu *c);

/* (obj): takes its owner's (+88) facing (+11), +24, +12..+14 and +38; +72 = 1. */
SFA_FUNC(0898DBF4, obj_from_owner) {
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = 1;
    c->r[7] = *B(c->r[5] + 11);
    *B(ARG(0) + 72) = 1;
    *B(ARG(0) + 11) = (uint8_t)c->r[7];
    c->r[6] = *H(c->r[5] + 24);
    *H(ARG(0) + 24) = (uint16_t)c->r[6];
    c->r[6] = (uint32_t)S8(c->r[5] + 12);
    *B(ARG(0) + 12) = (uint8_t)c->r[6];
    c->r[6] = *B(c->r[5] + 13);
    *B(ARG(0) + 13) = (uint8_t)c->r[6];
    c->r[6] = *B(c->r[5] + 14);
    *B(ARG(0) + 14) = (uint8_t)c->r[6];
    c->r[5] = (uint32_t)S16(c->r[5] + 38);
    *H(ARG(0) + 38) = (uint16_t)c->r[5];
}

/* (obj): its count at +82 one down; while not below zero, f; else step 2 (0x20 frame). */
static void count_82_or_step_2_with(Cpu *c, GuestFn f, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = back; f(c); frame_out(c); return; }
    c->r[5] = 2;
    *B(ARG(0) + 4) = 2;
    frame_out(c);
}
SFA_FUNC(0898E36C, count_82_or_step_2_b) { count_82_or_step_2_with(c, f_08821044, 0x0898E3A8u); }

/* (fighter): its count at +82 one down; when below zero, it is cleared and +7 moves on. Then f (0x20 frame). */
static void count_82_below_up_then(Cpu *c, GuestFn f, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(ARG(0) + 7);
        *H(ARG(0) + 82) = 0;
        c->r[5] += 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
    }
    c->r[31] = back; f(c);
    frame_out(c);
}
SFA_FUNC(08992624, count_82_below_ddcc_a) { count_82_below_up_then(c, f_0886DDCC, 0x0899265Cu); }
SFA_FUNC(08992874, count_82_below_dec8_a) { count_82_below_up_then(c, f_0886DEC8, 0x089928ACu); }
SFA_FUNC(08998974, count_82_below_ddcc_b) { count_82_below_up_then(c, f_0886DDCC, 0x089989ACu); }
SFA_FUNC(08998BC4, count_82_below_dec8_b) { count_82_below_up_then(c, f_0886DEC8, 0x08998BFCu); }

/* (obj, owner): +9 = 1, placed at its owner's (+92) x and 0x40 below its y, then 0x0882196C (obj,
 * the word at `pic`) (0x20 frame). */
static void place_on_owner(Cpu *c, uint32_t pic, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(1) + 92);
    c->r[6] = 1;
    *B(ARG(0) + 9) = 1;
    c->r[6] = (uint32_t)S16(c->r[5] + 18);
    *H(ARG(0) + 18) = (uint16_t)c->r[6];
    c->r[5] = (uint32_t)S16(c->r[5] + 22) + 0x40;
    c->r[6] = 0x08A90000u;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(pic);
    c->r[31] = back; f_0882196C(c);
    frame_out(c);
}
SFA_FUNC(08993408, place_on_owner_a) { place_on_owner(c, 0x08A95D64u, 0x08993440u); }
SFA_FUNC(0899344C, place_on_owner_b) { place_on_owner(c, 0x08A95D68u, 0x08993484u); }
SFA_FUNC(089996CC, place_on_owner_c) { place_on_owner(c, 0x08A96FA4u, 0x08999704u); }
SFA_FUNC(08999710, place_on_owner_d) { place_on_owner(c, 0x08A96FA8u, 0x08999748u); }

/* (obj): when +75 is below zero, its step one up; else 0x088219B0 and 0x088215C4 (0x20 frame). */
static void step_by_75_or_two(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = *B(c->r[16] + 4) + 1u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    } else {
        ARG(0) = c->r[16]; c->r[31] = back; f_088219B0(c);
        ARG(0) = c->r[16]; c->r[31] = back + 8; f_088215C4(c);
    }
    frame_s0_out(c);
}
SFA_FUNC(089937D0, step_by_75_or_two_a) { step_by_75_or_two(c, 0x08993800u); }
SFA_FUNC(08999AEC, step_by_75_or_two_b) { step_by_75_or_two(c, 0x08999B1Cu); }

/* (fighter): as 0x089808B8, with the table at 0x08A98C54. */
SFA_FUNC(0899A324, fighter_128_from_lists_b) {
    c->r[29] -= 0x20;
    c->r[7] = 0x08A98C54u;
    c->r[6] = (uint32_t)S16(ARG(0) + 112) << 2;
    c->r[5] = *W(((uint32_t)S8(ARG(0) + 346) << 2) + c->r[7]);
    c->r[5] = *W(c->r[5] + c->r[6]);
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 128) = c->r[5];
    c->r[31] = 0x0899A35Cu; f_08876998(c);
    frame_out(c);
}

/* (fighter): as 0x088FFB58, with 0x51. */
SFA_FUNC(0899C870, if_77_negative_up_51) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x51;
        c->r[31] = 0x0899C8A0u; f_0886B144(c);
    }
    ARG(0) = c->r[16];
    c->r[31] = 0x0899C8A8u; f_08861848(c);
    frame_s0_out(c);
}

SFA_FUNC(0899FEC4, by_75_two_calls_c) { by_75_two_calls(c, 0x0899FEE4u, 0x0899FEFCu); }

/* (fighter): as 0x088F6568 (the steps restarted at 1 by +75). */
SFA_FUNC(089A9978, restart_by_75_e) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int ahead = (int32_t)c->r[5] >= 0;
    c->r[5] = 1;
    if (ahead) { c->r[31] = 0x089A99B8u; f_08861848(c); frame_out(c); return; }
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 5) = 0; *B(ARG(0) + 6) = 0; *B(ARG(0) + 7) = 0;
    c->r[5] = 0;
    c->r[31] = 0x089A99A4u; f_0886163C(c);
    frame_out(c);
}

static void tail_s0_s1(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

void f_08837098(Cpu *c); void f_088D3EC0(Cpu *c); void f_088D4094(Cpu *c); void f_088D407C(Cpu *c);
void f_088D31AC(Cpu *c); void f_088D3A64(Cpu *c); void f_088D3DD8(Cpu *c);

SFA_FUNC(089AC8A0, fall_then_5_c) { fall_then_5(c, 0x089AC8D8u); }

/* (fighter): +262 = 1, step 1 at +7, 0x0886CA2C (fighter, 4), 0x08837098, then 0x088616EC (fighter, 0x18) (0x20 frame). */
SFA_FUNC(089ACFA0, step_1_ca2c_7098) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 7) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 4;
    c->r[31] = 0x089ACFC8u; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089ACFD0u; f_08837098(c);
    ARG(0) = c->r[16]; c->r[5] = 0x18; c->r[31] = 0x089ACFDCu; f_088616EC(c);
    frame_s0_out(c);
}

/* As 0x08959254: 0x08861848, then unless +77 is set, +7 one up and +73 = 1. */
SFA_FUNC(089B15A8, f61848_then_unless_77_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089B15BCu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
    }
    frame_s0_out(c);
}

/* As 0x0895A594, with 0x5F. */
SFA_FUNC(089B28DC, if_77_negative_up_b68c_5f) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x5F;
        c->r[31] = 0x089B290Cu; f_0886B68C(c);
    }
    ARG(0) = c->r[16];
    c->r[31] = 0x089B2914u; f_08861848(c);
    frame_s0_out(c);
}

/* As 0x0895AE28. */
SFA_FUNC(089B3170, up_5_speed_c0000_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5) + 1u;
    c->r[5] = 0xC0000;
    *B(c->r[16] + 5) = (uint8_t)ARG(0);
    *W(c->r[16] + 96) = 0xC0000;
    *W(c->r[16] + 104) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089B31A0u; f_088219B0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089B31A8u; f_08821424(c);
    frame_s0_out(c);
}

/* As 0x0895B96C. */
SFA_FUNC(089B3CB0, rec_slot_let_go_b) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 78);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(ARG(0) + 88);
    uint32_t slot = c->r[6] != 0 ? 44 : 40;
    c->r[6] = *W(c->r[5] + slot);
    if (c->r[6] == c->r[5]) *W(c->r[5] + slot) = 0;
    c->r[31] = 0x089B3CF0u; f_0882324C(c);
    frame_out(c);
}

/* The end of a routine with the fighter in s0 (0x20 frame): its x speed (+96) turned back at a quarter,
 * +828 = 20 and +832 = a0 + 1. */
SFA_FUNC(089B45D8, tail_bounce_quarter_b) {
    c->r[5] = *W(c->r[16] + 96);
    ARG(0) += 1;
    c->r[6] = (uint32_t)((int32_t)c->r[5] >> 2) >> 30;
    c->r[5] = (uint32_t)((int32_t)(c->r[5] + c->r[6]) >> 2);
    c->r[5] = 0 - c->r[5];
    c->r[6] = 0x14;
    *W(c->r[16] + 96) = c->r[5];
    *W(c->r[16] + 828) = 0x14;
    *W(c->r[16] + 832) = ARG(0);
    frame_s0_out(c);
}

/* (fighter): 0x088D3EC0, then unless its +76 is set, +237 cleared, +7 one up and f (0x20 frame). */
static void d3ec0_unless_76_up(Cpu *c, uint32_t back, GuestFn f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = back; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 237) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[31] = back + 0x24; f(c);
    }
    frame_s0_out(c);
}
SFA_FUNC(089B6600, d3ec0_unless_76_a) { d3ec0_unless_76_up(c, 0x089B6614u, f_088D4094); }
SFA_FUNC(089BC7D0, d3ec0_unless_76_b) { d3ec0_unless_76_up(c, 0x089BC7E4u, f_088D4094); }
SFA_FUNC(089C852C, d3ec0_unless_76_c) { d3ec0_unless_76_up(c, 0x089C8540u, f_088D407C); }

/* (fighter): its count at +828 one down; while running, 0x088D3EC0; when out, +7 one up and
 * 0x088616EC (fighter, 0x19) (0x20 frame). */
SFA_FUNC(089B6BB0, count_828_then_up) {
    c->r[29] -= 0x20;
    c->r[6] = *W(ARG(0) + 828);
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] -= 1;
    *W(ARG(0) + 828) = c->r[6];
    if (c->r[6] != 0) { c->r[31] = 0x089B6BF0u; f_088D3EC0(c); frame_out(c); return; }
    c->r[6] = *B(ARG(0) + 7) + 1u;
    c->r[5] = 0x19;
    *B(ARG(0) + 7) = (uint8_t)c->r[6];
    c->r[31] = 0x089B6BDCu; f_088616EC(c);
    frame_out(c);
}

/* (fighter): 0x088D3EC0, then when +75 is below zero, +7 one up and 0x088616EC (fighter, 0x2B) (0x20 frame). */
SFA_FUNC(089B7298, d3ec0_then_up_2b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089B72ACu; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x2B;
        c->r[31] = 0x089B72D0u; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* (fighter): 0x088D3EC0; 0x088D31AC when its +77 is set; then 0x0886469C when +75 is below zero (0x20 frame). */
SFA_FUNC(089BB608, d3ec0_31ac_then_469c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089BB61Cu; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x089BB630u; f_088D31AC(c); }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = 0x089BB644u; f_0886469C(c); }
    frame_s0_out(c);
}

/* The end of a routine with the fighter in s0 (s0, s1 kept, 0x20 frame): step 5, then 0x088D3A64
 * (s0, whether its +508 is at least 32). */
SFA_FUNC(089BFB00, tail_step_5_by_508) {
    c->r[5] = (int32_t)S16(c->r[16] + 508) < 32;
    ARG(0) = 5;
    *B(c->r[16] + 7) = 5;
    ARG(0) = c->r[5] == 0 ? 1 : 0;
    c->r[5] = ARG(0);
    ARG(0) = c->r[16];
    c->r[31] = 0x089BFB68u; f_088D3A64(c);
    tail_s0_s1(c);
}

/* (obj): 0x088D3DD8, then when +75 is below zero, the next step (+4; +7 and +1 cleared) (0x20 frame). */
SFA_FUNC(089C5274, d3dd8_then_next) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089C5288u; f_088D3DD8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 4);
        *B(c->r[16] + 7) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        *B(c->r[16] + 1) = 0;
    }
    frame_s0_out(c);
}

/* (fighter): when its +77 is set, +77 cleared, +7 one up and 0x0886B144 (fighter, 0x20); else
 * 0x088D3EC0 (0x20 frame). */
SFA_FUNC(089C9E90, if_77_up_b144_20) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) { c->r[31] = 0x089C9ED0u; f_088D3EC0(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 7);
    *B(ARG(0) + 77) = 0;
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x20;
    c->r[31] = 0x089C9EBCu; f_0886B144(c);
    frame_out(c);
}

void f_08823338(Cpu *c); void f_08821AA8(Cpu *c); void f_089D8C40(Cpu *c); void f_089E0324(Cpu *c);

/* (obj): its +84 = 0x1C when the byte at 0x09523C70 + its +3 is clear; else 0x1A when the byte at
 * 0x09523C63 is its +3, 0x1B when not. */
SFA_FUNC(08818E08, obj_84_by_3c70) {
    c->r[6] = 0x09523C60u;
    c->r[5] = *B(ARG(0) + 3);
    c->r[7] = (uint32_t)S8(c->r[6] + 0x10 + c->r[5]);
    if (c->r[7] == 0) { c->r[5] = 0x1C; *H(ARG(0) + 84) = 0x1C; return; }
    c->r[6] = (uint32_t)S8(0x09523C63u);
    c->r[5] = c->r[6] != c->r[5] ? 0x1B : 0x1A;
    *H(ARG(0) + 84) = (uint16_t)c->r[5];
}

/* (obj): the next step (+4), its fields reset (+9, +11, +14..+16, +20, +38 cleared, +12 = -1,
 * +13 = 6, +24 = 7). */
SFA_FUNC(0883F67C, obj_next_reset) {
    c->r[5] = *B(ARG(0) + 4) + 1u;
    *H(ARG(0) + 20) = 0;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    *H(ARG(0) + 16) = 0;
    *H(ARG(0) + 38) = 0;
    *B(ARG(0) + 15) = 0;
    *B(ARG(0) + 14) = 0;
    *B(ARG(0) + 11) = 0;
    *H(ARG(0) + 24) = 7;
    *B(ARG(0) + 9) = 0;
    c->r[5] = 0xFFFFFFFFu;
    c->r[6] = 6;
    *B(ARG(0) + 12) = 0xFF;
    *B(ARG(0) + 13) = 6;
}

/* (kind, n): the bit 1 << n for kind 1, with 0x80 for kind 2; 0 for any other kind. */
SFA_FUNC(088483EC, kind_bit) {
    c->r[6] = ARG(1);
    c->r[5] = ARG(0) & 0xFF;
    ARG(0) = c->r[6] & 0xFF;
    c->r[2] = 0;
    if ((int32_t)c->r[5] <= 0) return;
    c->r[6] = (int32_t)c->r[5] < 2;
    c->r[5] = (int32_t)c->r[5] < 3;
    if (c->r[6] != 0) {
        c->r[5] = 1;
        c->r[2] = (1u << (ARG(0) & 31)) & 0xFF;
        return;
    }
    int none = c->r[5] == 0;
    c->r[5] = 1;
    if (none) return;
    ARG(0) = 1u << (ARG(0) & 31);
    c->r[2] = (ARG(0) | 0x80) & 0xFF;
}

/* (fighter): its facing (+11) from +697; at step 0, step 1, +656 = 0x2B and 0x0886163C (fighter, 0);
 * else 0x08861848 (0x20 frame). */
SFA_FUNC(0885F68C, face_697_or_start) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (uint32_t)S8(ARG(0) + 697);
    if (c->r[6] != 0) {
        *B(ARG(0) + 11) = (uint8_t)c->r[5];
        c->r[31] = 0x0885F6D0u; f_08861848(c);
        frame_out(c);
        return;
    }
    c->r[6] += 1;
    c->r[7] = 0x2B;
    *B(ARG(0) + 7) = (uint8_t)c->r[6];
    *B(ARG(0) + 656) = 0x2B;
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
    c->r[5] = 0;
    c->r[31] = 0x0885F6BCu; f_0886163C(c);
    frame_out(c);
}

/* The y of six screen records set to 0x180. Two copies. */
static void six_y_180(Cpu *c) {
    ARG(0) = 0x180;
    *H(0x0951FA8Au) = 0x180;
    *H(0x0951F9F2u) = 0x180;
    *H(0x0951F95Au) = 0x180;
    *H(0x092E8940u + 18) = 0x180;
    *H(0x092E88A0u + 18) = 0x180;
    c->r[5] = 0x092E8800u;
    *H(0x092E8800u + 18) = 0x180;
}
SFA_FUNC(089CD66C, six_y_180_a) { six_y_180(c); }
SFA_FUNC(089CEB80, six_y_180_b) { six_y_180(c); }

/* The end of a routine with the object in s0 (0x20 frame): unless the record in a1 has its +2 below
 * the object's +120, +5 = a0 + 1 and +112 = -0x1000; then 0x088215C4. */
SFA_FUNC(089CE48C, tail_reached_120) {
    c->r[6] = *B(c->r[16] + 120);
    c->r[5] = (uint32_t)S16(ARG(1) + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    ARG(0) += 1;
    if (c->r[5] == 0) {
        c->r[5] = 0xFFFFF000u;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        *H(c->r[16] + 112) = 0xF000;
    }
    ARG(0) = c->r[16];
    c->r[31] = 0x089CE4C8u; f_088215C4(c);
    frame_s0_out(c);
}

/* (obj): at its first step (+5 clear), a new object (kind 0xD, 0x23) with it as owner (+124), and +5 one up (0x20 frame). */
SFA_FUNC(089CEBC0, first_spawn_d_23) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 5);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = 0xD;
        c->r[5] = 0x23;
        c->r[31] = 0x089CEBE4u; f_08823338(c);
        *W(c->r[2] + 124) = c->r[16];
        ARG(0) = *B(c->r[16] + 5) + 1u;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
    frame_s0_out(c);
}

/* (obj): when +75 is below zero, +5 one up and +88 = -(+100); then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089CFE8C, next_and_88_from_100) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(ARG(0) + 5) + 1u;
        c->r[6] = *W(ARG(0) + 100);
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
        c->r[5] = 0 - c->r[6];
        c->r[6] = ARG(0) + 0x58;
        *W(c->r[6]) = c->r[5];
    }
    c->r[31] = 0x089CFEC4u; f_08821AA8(c);
    frame_out(c);
}

/* (obj): 0x08821044, then 0x08821AA8 while its y (+22) is below 256, else step 2 (0x20 frame). */
SFA_FUNC(089D0528, f1044_then_aa8_or_2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089D053Cu; f_08821044(c);
    ARG(0) = (int32_t)S16(c->r[16] + 22) < 256;
    int low = ARG(0) != 0;
    ARG(0) = 2;
    if (low) { ARG(0) = c->r[16]; c->r[31] = 0x089D0554u; f_08821AA8(c); }
    else *B(c->r[16] + 4) = 2;
    frame_s0_out(c);
}

/* (obj): its count at +82 one down; when below zero, +5 = 3, +78 = 1 and 0x089D8C40 (obj, 0) (0x20 frame). */
SFA_FUNC(089D54E4, count_82_then_8c40) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = 3; c->r[6] = 1;
        *B(ARG(0) + 5) = 3;
        *B(ARG(0) + 78) = 1;
        c->r[5] = 0;
        c->r[31] = 0x089D551Cu; f_089D8C40(c);
    }
    frame_out(c);
}

/* (obj): its trail (32 records of 12 bytes at +128) all set to where it is: +28, facing +11, x +18, y +22. */
SFA_FUNC(089D6800, obj_trail_fill) {
    c->r[6] = *W(ARG(0) + 128);
    c->r[5] = 0;
    do {
        c->r[7] = *W(ARG(0) + 28);
        *W(c->r[6]) = c->r[7];
        c->r[7] = *B(ARG(0) + 11);
        c->r[5] += 1;
        *B(c->r[6] + 8) = (uint8_t)c->r[7];
        c->r[7] = (uint32_t)S16(ARG(0) + 18);
        c->r[8] = (int32_t)c->r[5] < 32;
        *H(c->r[6] + 4) = (uint16_t)c->r[7];
        c->r[7] = (uint32_t)S16(ARG(0) + 22);
        *H(c->r[6] + 6) = (uint16_t)c->r[7];
        c->r[6] += 0xC;
    } while (c->r[8] != 0);
}

/* (obj): its count at +82 one down if running; then 0x089E0324 (0x10) when its +77 is set, else the
 * byte at 0x09525E00 cleared (0x20 frame). */
SFA_FUNC(089D6EA4, count_82_then_e0324) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[31];
    int idle = c->r[5] == 0;
    c->r[5] -= 1;
    if (!idle) *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)S8(ARG(0) + 77);
    int clear = ARG(0) == 0;
    ARG(0) = 0x09520000u;
    if (clear) { *B(0x09525E00u) = 0; frame_out(c); return; }
    ARG(0) = 0x10;
    c->r[31] = 0x089D6ED0u; f_089E0324(c);
    frame_out(c);
}

/* (obj): unless its +77 is set, +5 one up and x (+16) moved 0x200000 its way (+11). */
SFA_FUNC(089D7EE0, obj_step_x_200000) {
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    if (c->r[5] != 0) return;
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[7] = *B(ARG(0) + 11);
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[6] = *W(ARG(0) + 16);
    c->r[5] = 0x200000;
    c->r[5] = c->r[7] == 0 ? c->r[6] - c->r[5] : c->r[6] + c->r[5];
    *W(ARG(0) + 16) = c->r[5];
}

/* (obj): +5 one up, its floor (+132) its y (+22), and thrown (speeds 0x25600, 0x38000, -0x4A00, -0x1400). */
SFA_FUNC(089D80F0, obj_thrown_25600) {
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = (uint32_t)S16(ARG(0) + 22);
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    *H(ARG(0) + 132) = (uint16_t)c->r[6];
    *W(ARG(0) + 96) = 0x25600;
    *W(ARG(0) + 104) = 0xFFFFB600u;
    c->r[5] = 0x38000;
    c->r[6] = 0xFFFFEC00u;
    *W(ARG(0) + 100) = 0x38000;
    *W(ARG(0) + 108) = 0xFFFFEC00u;
}

/* (obj): the routine for its +5 from the table at 0x08AB6E0C, then 0x088215C4 (0x20 frame). */
SFA_FUNC(089DD1E4, steps_6e0c_then_15c4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = 0x08AB6E0Cu;
    ARG(0) = ((uint32_t)*B(c->r[16] + 5) << 2) + c->r[6];
    c->r[6] = *W(ARG(0));
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16];
    c->r[31] = 0x089DD214u; rt_call_indirect(c, c->r[6]);
    ARG(0) = c->r[16];
    c->r[31] = 0x089DD21Cu; f_088215C4(c);
    frame_s0_out(c);
}

void f_08861724(Cpu *c); void f_0887B6B8(Cpu *c); void f_0887B7CC(Cpu *c); void f_0887B1A8(Cpu *c);

/* (fighter): when bit 7 of its +75 is set, +372 cleared, +7 one up and f (fighter, k); else 0x08861848 (0x20 frame). */
static void up_372_by_bit7(Cpu *c, uint32_t k, GuestFn f, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 0x80;
    if (c->r[5] == 0) { c->r[31] = b2; f_08861848(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 7);
    *B(ARG(0) + 372) = 0;
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = k;
    c->r[31] = b1; f(c);
    frame_out(c);
}
SFA_FUNC(0885FA14, up_372_by_bit7_a) { up_372_by_bit7(c, 0, f_0886163C, 0x0885FA44u, 0x0885FA58u); }
SFA_FUNC(0885FBA8, up_372_by_bit7_b) { up_372_by_bit7(c, 0, f_0886163C, 0x0885FBD8u, 0x0885FBECu); }
SFA_FUNC(0885FE1C, up_372_by_bit7_c) { up_372_by_bit7(c, 0x1A, f_08861724, 0x0885FE4Cu, 0x0885FE60u); }

/* (fighter): when the half-word at 0x08E75916 is 2, +7 one up and 0x08861724 (fighter, 0x19); else
 * 0x08861848 (0x20 frame). */
SFA_FUNC(0885FFE0, up_19_if_5916_is_2) {
    c->r[29] -= 0x20;
    c->r[6] = *H(0x08E75916u);
    c->r[5] = 2;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] != c->r[5]) { c->r[31] = 0x08860008u; f_08861848(c); frame_out(c); return; }
    c->r[6] = *B(ARG(0) + 7) + 1u;
    c->r[5] = 0x19;
    *B(ARG(0) + 7) = (uint8_t)c->r[6];
    c->r[31] = 0x08860024u; f_08861724(c);
    frame_out(c);
}

/* (fighter): when the half-word at 0x08E75916 is 2, +7 one up and +82 = 60; then 0x08861848 (0x20 frame). */
static void up_60_if_5916_is_2(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[6] = *H(0x08E75916u);
    c->r[5] = 2;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == c->r[5]) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        c->r[6] = 0x3C;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        *H(ARG(0) + 82) = 0x3C;
    }
    c->r[31] = back; f_08861848(c);
    frame_out(c);
}
SFA_FUNC(08860144, up_60_if_5916_a) { up_60_if_5916_is_2(c, 0x08860180u); }
SFA_FUNC(088602A8, up_60_if_5916_b) { up_60_if_5916_is_2(c, 0x088602E4u); }
SFA_FUNC(0886040C, up_60_if_5916_c) { up_60_if_5916_is_2(c, 0x08860448u); }
SFA_FUNC(08860690, up_60_if_5916_d) { up_60_if_5916_is_2(c, 0x088606CCu); }
SFA_FUNC(08860A38, up_60_if_5916_e) { up_60_if_5916_is_2(c, 0x08860A74u); }
SFA_FUNC(08860E88, up_60_if_5916_f) { up_60_if_5916_is_2(c, 0x08860EC4u); }

/* (fighter): its count at +82 one down; when out, +6, +7 and +771 cleared (nothing called), else
 * 0x08861848 (0x20 frame). */
SFA_FUNC(088606D8, count_82_then_restart) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if (c->r[5] != 0) { c->r[31] = 0x08860700u; f_08861848(c); frame_out(c); return; }
    *B(ARG(0) + 6) = 0;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 771) = 0;
    frame_out(c);
}

/* (fighter): +82 one down; when its low byte runs out, +6 = 1 and the low byte set to 1; then
 * 0x08861848 (0x20 frame). */
SFA_FUNC(0886118C, count_82_low_byte) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] = c->r[5] & 0xFF;
    int running = c->r[6] != 0;
    c->r[6] = 1;
    if (!running) {
        c->r[5] = (c->r[5] & 0xFF00) | 1;
        *B(ARG(0) + 6) = 1;
        *H(ARG(0) + 82) = (uint16_t)c->r[5];
    }
    c->r[31] = 0x088611C8u; f_08861848(c);
    frame_out(c);
}

/* (fighter, side): unless its +657 is that side, 0x0880AEA8 (0, its record's +136 + n, 0, +13 + 1, 1) (0x30 frame). */
static void aea8_136_unless_side(Cpu *c, uint32_t n, uint32_t back) {
    c->r[29] -= 0x30;
    c->r[6] = *W(ARG(0) + 416);
    c->r[8] = (uint32_t)S8(ARG(0) + 657);
    c->r[7] = (uint32_t)((int32_t)(ARG(1) << 24) >> 24);
    *W(c->r[29] + 32) = c->r[31];
    c->r[5] = *W(c->r[6] + 136);
    if (c->r[8] != c->r[7]) {
        c->r[7] = *B(ARG(0) + 13) + 1u;
        c->r[5] += n;
        ARG(0) = 0; c->r[6] = 0; c->r[8] = 1;
        c->r[31] = back; f_0880AEA8(c);
    }
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}
SFA_FUNC(0886FE80, aea8_136_140) { aea8_136_unless_side(c, 0x140, 0x0886FEBCu); }
SFA_FUNC(0886FF80, aea8_136_160) { aea8_136_unless_side(c, 0x160, 0x0886FFBCu); }

/* (obj): 0x0887B7CC when 0x0887B6B8 says so; else 0x0887B1A8 unless its owner's (+92) +73 is 1 (0x20 frame). */
SFA_FUNC(0887A59C, b6b8_b7cc_or_b1a8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0887A5B0u; f_0887B6B8(c);
    if (c->r[2] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0887A5C0u; f_0887B7CC(c);
    } else {
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 1;
        ARG(0) = (uint32_t)S8(ARG(0) + 73);
        if (ARG(0) != c->r[5]) { ARG(0) = c->r[16]; c->r[31] = 0x0887A5E0u; f_0887B1A8(c); }
    }
    frame_s0_out(c);
}

/* (obj): step one up, +72 = 1, then the routine for its kind (+3) from the table at 0x08A24C68 (0x20 frame). */
SFA_FUNC(088821F4, up_then_kind_4c68) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 4) + 1u;
    c->r[6] = *B(ARG(0) + 3);
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    c->r[5] = c->r[6] << 2;
    c->r[6] = 0x08A24C68u;
    c->r[7] = 1;
    *B(ARG(0) + 72) = 1;
    c->r[5] = *W(c->r[5] + c->r[6]);
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = 0x08882230u; rt_call_indirect(c, c->r[5]);
    frame_out(c);
}

void f_08821F9C(Cpu *c); void f_0880ABD4(Cpu *c); void f_08822F8C(Cpu *c); void f_08821368(Cpu *c);
void f_088DD1AC(Cpu *c); void f_088E1094(Cpu *c);

/* (obj): 0x08821424 when the game's +6 (0x08E75916) is set, its +8 is 2 and the byte at 0x09525DCF
 * is above zero (0x20 frame). */
SFA_FUNC(0888516C, f1424_if_round_2) {
    c->r[29] -= 0x20;
    c->r[5] = 0x08E75910u;
    c->r[6] = *H(0x08E75916u);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] != 0) {
        c->r[5] = *H(0x08E75918u);
        c->r[6] = 2;
        int other = c->r[5] != c->r[6];
        c->r[5] = 0x09520000u;
        if (!other) {
            c->r[5] = (uint32_t)S8(0x09525DCFu);
            if ((int32_t)c->r[5] > 0) { c->r[31] = 0x088851B0u; f_08821424(c); }
        }
    }
    frame_out(c);
}

/* (obj, src): +12 and +24 cleared; +14, +26, +60, +64, +76, +66, +78 from the src's eight fields. */
SFA_FUNC(0888A8DC, obj_from_src) {
    *H(ARG(0) + 12) = 0;
    *H(ARG(0) + 24) = 0;
    c->r[6] = *H(ARG(1));      *H(ARG(0) + 14) = (uint16_t)c->r[6];
    c->r[6] = *H(ARG(1) + 2);  *H(ARG(0) + 26) = (uint16_t)c->r[6];
    c->r[6] = *W(ARG(1) + 4);  *W(ARG(0) + 60) = c->r[6];
    c->r[6] = *H(ARG(1) + 8);  *H(ARG(0) + 64) = (uint16_t)c->r[6];
    c->r[6] = *H(ARG(1) + 10); *H(ARG(0) + 76) = (uint16_t)c->r[6];
    c->r[6] = *H(ARG(1) + 12); *H(ARG(0) + 66) = (uint16_t)c->r[6];
    c->r[5] = *H(ARG(1) + 14); *H(ARG(0) + 78) = (uint16_t)c->r[5];
}

/* (obj, rec): the rec's +150 cleared; the obj's step 3 and +6..+22 cleared, then 0x08821F9C (0x10 frame). */
SFA_FUNC(088CC55C, step_3_clear_then_1f9c) {
    c->r[29] -= 0x10;
    *B(ARG(1) + 150) = 0;
    c->r[5] = 3;
    *H(ARG(0) + 4) = 3;
    for (int o = 22; o >= 8; o -= 2) *H(ARG(0) + o) = 0;
    *W(c->r[29]) = c->r[31];
    *H(ARG(0) + 6) = 0;
    c->r[31] = 0x088CC598u; f_08821F9C(c);
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (obj): its three colours (+36..+39, +42..+45, +48..+51) 0xC0, +136 = 0x80 and +56 cleared. */
SFA_FUNC(088CFB30, obj_colours_c0) {
    c->r[5] = 0xC0;
    static const uint8_t at[] = { 39, 38, 37, 36, 45, 44, 43, 42, 51, 50, 49, 48 };
    for (unsigned k = 0; k < sizeof at; k++) *B(ARG(0) + at[k]) = 0xC0;
    c->r[6] = 0x80;
    *B(ARG(0) + 136) = 0x80;
    *B(ARG(0) + 56) = 0;
}

/* (obj): its count at +18 one down; when below zero, step 7 when +146 is set, else the next step (+6 cleared). */
SFA_FUNC(088D1960, count_18_then_step) {
    c->r[5] = (uint32_t)S16(ARG(0) + 18) - 1;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    if ((int32_t)c->r[5] >= 0) return;
    c->r[5] = (uint32_t)S8(ARG(0) + 146);
    int set = c->r[5] != 0;
    c->r[5] = 7;
    if (set) { *H(ARG(0) + 4) = 7; return; }
    c->r[5] = *H(ARG(0) + 4) + 1u;
    *H(ARG(0) + 6) = 0;
    *H(ARG(0) + 4) = (uint16_t)c->r[5];
}

/* (obj, rec): unless the obj's +93 is set, the rec's +84 cleared, the obj's next step with +18 = 0xB4,
 * then 0x08821F9C (step, obj) and 0x0880ABD4 (0x10 frame). */
SFA_FUNC(088D1C6C, next_b4_then_1f9c_abd4) {
    c->r[29] -= 0x10;
    c->r[6] = ARG(1);
    c->r[7] = (uint32_t)S8(ARG(0) + 93);
    c->r[5] = ARG(0);
    *W(c->r[29]) = c->r[31];
    ARG(0) = c->r[6];
    if (c->r[7] == 0) {
        *B(ARG(0) + 84) = 0;
        ARG(0) = *H(c->r[5] + 4) + 1u;
        c->r[6] = 0xB4;
        *H(c->r[5] + 4) = (uint16_t)ARG(0);
        *H(c->r[5] + 18) = 0xB4;
        c->r[31] = 0x088D1CA4u; f_08821F9C(c);
        c->r[31] = 0x088D1CACu; f_0880ABD4(c);
    }
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* A new object (0x08822F8C (5, 0)) set up: +26 = 0x80, +30 cleared, +20 = 0x10000, its +7 the low two
 * bits of 0x08821368's answer (0x20 frame). */
SFA_FUNC(088D2AC0, new_obj_5) {
    c->r[29] -= 0x20;
    ARG(0) = 5;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0;
    c->r[31] = 0x088D2AD8u; f_08822F8C(c);
    c->r[16] = c->r[2];
    ARG(0) = 0x80;
    *H(c->r[16] + 26) = 0x80;
    *H(c->r[16] + 30) = 0;
    ARG(0) = 0x10000;
    *W(c->r[16] + 20) = 0x10000;
    c->r[31] = 0x088D2AF4u; f_08821368(c);
    ARG(0) = c->r[2] & 3;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    frame_s0_out(c);
}

/* Whether the byte at 0x095239AA is 3, looked at when the game's +114 (0x08E75982) is 12 or the
 * byte at 0x095239A2 is set; else 0. */
SFA_FUNC(088D7D28, mode_3980_is_3) {
    c->r[6] = (uint32_t)S8(0x08E75982u);
    c->r[2] = 0;
    c->r[5] = 0xC;
    ARG(0) = 0x09523980u;
    if (c->r[6] != c->r[5]) {
        c->r[5] = *B(0x095239A2u);
        if (c->r[5] == 0) return;
    }
    ARG(0) = *B(0x095239AAu);
    c->r[5] = 3;
    if (ARG(0) == c->r[5]) c->r[2] = 1;
}

/* (a0, x): 0x088E1094 (the +228 of what 0x088DD1AC answers, x), or 0x81001000 when it answers none (0x20 frame). */
SFA_FUNC(088E10FC, e1094_of_dd1ac) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(1);
    c->r[31] = 0x088E1110u; f_088DD1AC(c);
    ARG(0) = c->r[2];
    c->r[2] = 0x81000000u;
    if (ARG(0) == 0) { c->r[2] += 0x1000; frame_s0_out(c); return; }
    ARG(0) = *W(ARG(0) + 228);
    c->r[5] = c->r[16];
    c->r[31] = 0x088E1128u; f_088E1094(c);
    frame_s0_out(c);
}

/* (fighter): when 0x08862004 says so, +73 cleared, y (+20) its floor (+132) and 0x0886469C; else
 * 0x08861848 (0x20 frame). */
SFA_FUNC(088F124C, land_if_62004) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x088F1260u; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 73) = 0;
        ARG(0) <<= 16;
        *W(c->r[16] + 20) = ARG(0);
        ARG(0) = c->r[16];
        c->r[31] = 0x088F128Cu; f_0886469C(c);
    } else {
        ARG(0) = c->r[16];
        c->r[31] = 0x088F1270u; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): when +75 is below zero, +696 and +73 cleared and 0x0886469C; else 0x0886DB2C then
 * 0x08861848 (0x20 frame). */
SFA_FUNC(088FB010, land_by_75) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        *B(c->r[16] + 696) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x088FB038u; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x088FB048u; f_0886DB2C(c);
        ARG(0) = c->r[16]; c->r[31] = 0x088FB050u; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): step 4, x (+18) 20 on (-20 for player 2, +337), +1 = 1, then 0x0886163C (fighter, 0x38) (0x20 frame). */
SFA_FUNC(089057D4, step_4_shift_20) {
    c->r[29] -= 0x20;
    c->r[5] = 4;
    *B(ARG(0) + 7) = 4;
    c->r[6] = (uint32_t)S8(ARG(0) + 337);
    c->r[5] = 0x14;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] != 0) c->r[5] = 0xFFFFFFECu;
    c->r[6] = (uint32_t)S16(ARG(0) + 18);
    c->r[7] = 1;
    c->r[5] = c->r[6] + c->r[5];
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    *B(ARG(0) + 1) = 1;
    c->r[5] = 0x38;
    c->r[31] = 0x08905810u; f_0886163C(c);
    frame_out(c);
}

/* (fighter): 0x08861848; then when its +77 is set, +7 one up and +100 cleared if above zero; then
 * 0x0886DDCC (0x20 frame). */
SFA_FUNC(089084A4, f61848_if_77_up_stop) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089084B8u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = *W(c->r[16] + 100);
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        if ((int32_t)c->r[5] > 0) *W(c->r[16] + 100) = 0;
    }
    ARG(0) = c->r[16];
    c->r[31] = 0x089084E4u; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (fighter): when its +77 is set, +7 one up and 0x0886B144 (fighter, 0x64); then 0x08861848 and
 * 0x0886DDCC (0x20 frame). */
SFA_FUNC(0890F404, if_77_up_64_then_two) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x64;
        c->r[31] = 0x0890F434u; f_0886B144(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0890F43Cu; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0890F444u; f_0886DDCC(c);
    frame_s0_out(c);
}

void f_08864740(Cpu *c);

/* (fighter): when bit 7 of its +75 is set, it turns round (+11), +0x334 cleared and 0x0886469C; else
 * 0x08861848 (0x20 frame). */
SFA_FUNC(0890F454, turn_by_75_high) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 0x80;
    if (c->r[5] == 0) { c->r[31] = 0x0890F498u; f_08861848(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 11) ^ 1u;
    c->r[6] = ARG(0) + 0x334;
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
    *B(c->r[6]) = 0;
    c->r[31] = 0x0890F484u; f_0886469C(c);
    frame_out(c);
}

/* (fighter): when bit 7 of its +75 is set, 0x0886469C; else 0x0886DB2C then 0x08861848 (0x20 frame). */
SFA_FUNC(08910AC8, land_by_75_high) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08910AF0u; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x08910B00u; f_0886DB2C(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08910B08u; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): when bit 7 of its +75 is set, 0x0886A530 then 0x08864740; else 0x08861848 (0x20 frame). */
static void a530_4740_by_75_high(Cpu *c, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = b1; f_0886A530(c);
        ARG(0) = c->r[16]; c->r[31] = b1 + 8; f_08864740(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = b2; f_08861848(c);
    }
    frame_s0_out(c);
}
SFA_FUNC(08911008, a530_4740_by_75_a) { a530_4740_by_75_high(c, 0x08911030u, 0x08911048u); }
SFA_FUNC(08911BE0, a530_4740_by_75_b) { a530_4740_by_75_high(c, 0x08911C08u, 0x08911C20u); }

/* (fighter): step 3, +104 = -0x8000, +82 = 8, then 0x088616EC (fighter, 0xD, or 0x33 when bit 7 of
 * +386 is set) (0x20 frame). */
SFA_FUNC(089110E4, step_3_fall_8) {
    c->r[29] -= 0x20;
    c->r[5] = 3;
    c->r[6] = 0xFFFF8000u;
    *B(ARG(0) + 7) = 3;
    *W(ARG(0) + 104) = 0xFFFF8000u;
    c->r[5] = 8;
    c->r[6] = (uint32_t)S8(ARG(0) + 386);
    *H(ARG(0) + 82) = 8;
    c->r[5] = 0xD;
    c->r[6] &= 0x80;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] != 0) c->r[5] = 0x33;
    c->r[31] = 0x08911120u; f_088616EC(c);
    frame_out(c);
}

/* (obj): its count at +82 one down; when below zero, step 2 with +5..+7 cleared; then 0x088215C4 (0x20 frame). */
static void count_82_then_step_2_c4(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = 2;
        *B(ARG(0) + 4) = 2;
        *B(ARG(0) + 5) = 0; *B(ARG(0) + 6) = 0; *B(ARG(0) + 7) = 0;
    }
    c->r[31] = back; f_088215C4(c);
    frame_out(c);
}
SFA_FUNC(08913F50, count_82_step_2_c4_a) { count_82_then_step_2_c4(c, 0x08913F8Cu); }
SFA_FUNC(0891405C, count_82_step_2_c4_b) { count_82_then_step_2_c4(c, 0x08914098u); }

/* (fighter): 0 when its +386 is below zero; else +0x3A6 = 2 when +497 is set (cleared when not), one
 * more when +193 is set; 1 returned. */
SFA_FUNC(08920F8C, fighter_3a6_level) {
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    int negative = (int32_t)c->r[5] < 0;
    c->r[5] = ARG(0) + 0x3A0;
    if (negative) { c->r[2] = 0; return; }
    *B(c->r[5] + 6) = 0;
    c->r[6] = (uint32_t)S8(ARG(0) + 497);
    int clear = c->r[6] == 0;
    c->r[6] = 2;
    if (!clear) *B(c->r[5] + 6) = 2;
    ARG(0) = (uint32_t)S8(ARG(0) + 193);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(c->r[5] + 6) + 1;
        *B(c->r[5] + 6) = (uint8_t)ARG(0);
    }
    c->r[2] = 1;
}

/* (fighter): whether its +366 (unsigned) is at least 144 when +430 is set; else 0 when +386 is set,
 * otherwise whether +366 is at least 48. */
SFA_FUNC(08920FD4, fighter_366_by_430) {
    c->r[5] = (uint32_t)S8(ARG(0) + 430);
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S16(ARG(0) + 366) & 0xFFFF;
        ARG(0) = (int32_t)ARG(0) < 144;
        c->r[2] = ARG(0) != 0 ? 0 : 1;
        return;
    }
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    if (c->r[5] != 0) { c->r[2] = 0; return; }
    ARG(0) = (uint32_t)S16(ARG(0) + 366) & 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < 48;
    c->r[2] = ARG(0) != 0 ? 0 : 1;
}

/* (fighter): +77 and +656 cleared when +77 is set; then 0x0886469C when +75 is below zero, else
 * 0x08861848 (0x20 frame). */
SFA_FUNC(08922E98, clear_77_then_by_75) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { *B(ARG(0) + 77) = 0; *B(ARG(0) + 656) = 0; }
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    if ((int32_t)c->r[5] < 0) { c->r[31] = 0x08922EDCu; f_0886469C(c); }
    else { c->r[31] = 0x08922EC8u; f_08861848(c); }
    frame_out(c);
}

/* (fighter): as 0x088F6568, with +656 also cleared. */
SFA_FUNC(08924E08, restart_by_75_656) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int below = (int32_t)c->r[5] < 0;
    c->r[5] = 1;
    if (!below) { c->r[31] = 0x08924E24u; f_08861848(c); frame_out(c); return; }
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 5) = 0; *B(ARG(0) + 6) = 0; *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 656) = 0;
    c->r[5] = 0;
    c->r[31] = 0x08924E4Cu; f_0886163C(c);
    frame_out(c);
}

/* (fighter): +76 cleared; unless +77 is set, +7 one up and +73 = 1; then 0x08861848 (0x20 frame). */
SFA_FUNC(08927C38, clear_76_unless_77_up) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) *B(ARG(0) + 76) = 0;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        c->r[6] = 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        *B(ARG(0) + 73) = 1;
    }
    c->r[31] = 0x08927C74u; f_08861848(c);
    frame_out(c);
}

/* As 0x088F124C. */
SFA_FUNC(089285A0, land_if_62004_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089285B4u; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 73) = 0;
        ARG(0) <<= 16;
        *W(c->r[16] + 20) = ARG(0);
        ARG(0) = c->r[16];
        c->r[31] = 0x089285E0u; f_0886469C(c);
    } else {
        ARG(0) = c->r[16];
        c->r[31] = 0x089285C4u; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (obj): x (+16) moved by +96 its way (+11), +96 sped by +104; whether that is now below zero. */
SFA_FUNC(08929154, obj_move_x_way) {
    c->r[7] = *B(ARG(0) + 11);
    c->r[6] = *W(ARG(0) + 16);
    c->r[5] = *W(ARG(0) + 96);
    c->r[6] = c->r[7] != 0 ? c->r[6] + c->r[5] : c->r[6] - c->r[5];
    *W(ARG(0) + 16) = c->r[6];
    c->r[6] = *W(ARG(0) + 104);
    c->r[2] = c->r[5] + c->r[6];
    *W(ARG(0) + 96) = c->r[2];
    c->r[2] = (int32_t)c->r[2] < 0;
}

void f_08880568(Cpu *c); void f_089376A8(Cpu *c); void f_08935E6C(Cpu *c); void f_08949EB4(Cpu *c);

/* (fighter): step 9, 0x08880568, +702 = -1, +82 = 120, then 0x08861724 (fighter, 0x1A) (0x20 frame). */
SFA_FUNC(08929FD4, step_9_then_1724) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 9;
    *B(c->r[16] + 7) = 9;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08929FF4u; f_08880568(c);
    ARG(0) = 0xFFFFFFFFu;
    c->r[5] = 0x78;
    *B(c->r[16] + 702) = 0xFF;
    *H(c->r[16] + 82) = 0x78;
    ARG(0) = c->r[16];
    c->r[5] = 0x1A;
    c->r[31] = 0x0892A010u; f_08861724(c);
    frame_s0_out(c);
}

/* (fighter): when its +77 is set, step 3 and x (+18) 24 its way (+11); then 0x08861848 (0x20 frame). */
SFA_FUNC(0892F9F4, if_77_step_3_shift) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    int clear = c->r[5] == 0;
    c->r[5] = 3;
    if (!clear) {
        c->r[6] = *B(ARG(0) + 11);
        *B(ARG(0) + 7) = 3;
        c->r[5] = (uint32_t)S16(ARG(0) + 18);
        c->r[5] += c->r[6] != 0 ? 0x18 : 0xFFFFFFE8u;
        *H(ARG(0) + 18) = (uint16_t)c->r[5];
    }
    c->r[31] = 0x0892FA34u; f_08861848(c);
    frame_out(c);
}

/* (fighter): its count at +82, if running, one down; when it runs out, the fighter's bit (1 << +337)
 * set in the round's byte at 0x092E1233. */
SFA_FUNC(08932ED4, count_82_mark_leaf) {
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    int idle = c->r[5] == 0;
    c->r[5] -= 1;
    if (idle) return;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    if (c->r[5] != 0) return;
    ARG(0) = (uint32_t)S8(ARG(0) + 337);
    c->r[5] = 1;
    ARG(0) = 1u << (ARG(0) & 31);
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(0x092E1228u + 11);
    ARG(0) |= c->r[6];
    *B(0x092E1228u + 11) = (uint8_t)ARG(0);
}

/* (fighter): +6 one up, +7 cleared, y (+22) 0xF0 above its floor (+132), still (+100, +108 cleared),
 * +78 = 2, then 0x0886163C (fighter, 0x31) (0x20 frame). */
SFA_FUNC(08933AA0, rise_f0_then_163c) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 6) + 1u;
    c->r[6] = (uint32_t)S16(ARG(0) + 132);
    *B(ARG(0) + 6) = (uint8_t)c->r[5];
    *B(ARG(0) + 7) = 0;
    c->r[5] = c->r[6] + 0xF0;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    *W(ARG(0) + 108) = 0;
    c->r[5] = 2;
    *W(ARG(0) + 100) = 0;
    *B(ARG(0) + 78) = 2;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = 0x31;
    c->r[31] = 0x08933ADCu; f_0886163C(c);
    frame_out(c);
}

/* (fighter): 0x089376A8, then 0x08935E6C while its y (+22) is below its floor (+132), else 0x08861848 (0x20 frame). */
SFA_FUNC(08935E1C, f76a8_then_by_floor) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08935E30u; f_089376A8(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08935E4Cu; f_08935E6C(c); }
    else { ARG(0) = c->r[16]; c->r[31] = 0x08935E5Cu; f_08861848(c); }
    frame_s0_out(c);
}

/* (fighter): +7 one up, +696 cleared, +262 = 1, its count at +254 one down unless +80 is set, then
 * 0x088616EC (fighter, 0x2E) (0x20 frame). */
SFA_FUNC(08937EDC, up_count_254_then_16ec) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *B(ARG(0) + 696) = 0;
    c->r[5] = (uint32_t)S8(ARG(0) + 80);
    c->r[6] = 1;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 262) = 1;
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)c->r[5];
    }
    c->r[5] = 0x2E;
    c->r[31] = 0x08937F18u; f_088616EC(c);
    frame_out(c);
}

/* (fighter): when +75 is below zero, +7 one up, +73 = 1 and 0x088616EC (fighter, 0x25); else
 * 0x08861848 (0x20 frame). */
SFA_FUNC(08938C7C, up_73_by_75_then_16ec) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x08938CC0u; f_08861848(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 7) + 1u;
    c->r[6] = 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *B(ARG(0) + 73) = 1;
    c->r[5] = 0x25;
    c->r[31] = 0x08938CACu; f_088616EC(c);
    frame_out(c);
}

/* (fighter): 0x088616EC (fighter, 0), or (fighter, 1) then 0x0886DEC8 when its +193 is set (0x20 frame). */
SFA_FUNC(089392F8, f16ec_by_193) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 193);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; c->r[5] = 0; c->r[31] = 0x0893931Cu; f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; c->r[5] = 1; c->r[31] = 0x08939330u; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08939338u; f_0886DEC8(c);
    }
    frame_s0_out(c);
}

/* (fighter): its count at +0x52 (a byte) one down; when out 0x0886469C, else 0x08861848 (0x20 frame). */
SFA_FUNC(0893CE1C, count_52_then_469c) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x52;
    c->r[6] = (uint32_t)S8(c->r[5]) - 1;
    c->r[7] = c->r[6] << 24;
    *B(c->r[5]) = (uint8_t)c->r[6];
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 24);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = 0x0893CE60u; f_08861848(c); }
    else { c->r[31] = 0x0893CE4Cu; f_0886469C(c); }
    frame_out(c);
}

/* (obj): whether its owner's (+88) owner (+92) is at step 1 with +5 1 or 3. */
SFA_FUNC(089425C8, owner_step_1_1_or_3) {
    ARG(0) = *W(ARG(0) + 88);
    c->r[2] = 1;
    c->r[5] = *W(ARG(0) + 92);
    ARG(0) = *B(c->r[5] + 4);
    if (ARG(0) == c->r[2]) {
        c->r[6] = *B(c->r[5] + 5);
        if (c->r[6] == c->r[2]) return;
    }
    if (ARG(0) != c->r[2]) { c->r[2] = 0; return; }
    ARG(0) = *B(c->r[5] + 5);
    c->r[5] = 3;
    if (ARG(0) == c->r[5]) return;
    c->r[2] = 0;
}

/* As 0x088F124C (landing when 0x08862004 says so). */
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
SFA_FUNC(08946EFC, land_if_62004_c) { land_if_62004_at(c, 0x08946F10u, 0x08946F20u, 0x08946F3Cu); }
SFA_FUNC(08947038, land_if_62004_d) { land_if_62004_at(c, 0x0894704Cu, 0x0894705Cu, 0x08947078u); }

/* The end of a routine with the fighter in s0 (s0, s1 kept, 0x20 frame): steps 1, 0, 8, 0, +236 = 7,
 * facing (+11) from +697, +235 = a0, then 0x08949EB4. */
SFA_FUNC(08949070, tail_steps_1_0_8) {
    c->r[5] = 1;
    *B(c->r[16] + 4) = 1;
    c->r[5] = 8;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 8;
    *B(c->r[16] + 7) = 0;
    c->r[5] = 7;
    c->r[6] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 236) = 7;
    *B(c->r[16] + 11) = (uint8_t)c->r[6];
    *B(c->r[16] + 235) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[31] = 0x089490A4u; f_08949EB4(c);
    tail_s0_s1(c);
}

/* The end of a routine with the fighter in s0 (s0, s1 kept, 0x20 frame): turned round when bit 0 of
 * +752 is set, then 0x088616EC (s0, 3) and 0x0886DDCC. */
SFA_FUNC(0894C7F0, tail_turn_by_752) {
    ARG(0) = *H(c->r[16] + 752) & 1u;
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 11) ^ 1u;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16];
    c->r[5] = 3;
    c->r[31] = 0x0894C818u; f_088616EC(c);
    ARG(0) = c->r[16];
    c->r[31] = 0x0894C8F4u; f_0886DDCC(c);
    tail_s0_s1(c);
}

void f_089613E8(Cpu *c); void f_0887D144(Cpu *c); void f_0886D468(Cpu *c); void f_088370D8(Cpu *c);
void f_08821330(Cpu *c);

/* (fighter): its count at +0x336 (a byte) one down; when below zero, +7 one up; then 0x08861848 (0x20 frame). */
SFA_FUNC(0895429C, count_336_then_up) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x334;
    c->r[6] = (uint32_t)S8(c->r[5] + 2) - 1;
    c->r[7] = c->r[6] << 24;
    *B(c->r[5] + 2) = (uint8_t)c->r[6];
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 24);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
    }
    c->r[31] = 0x089542D8u; f_08861848(c);
    frame_out(c);
}

/* (fighter): 0x08861848, then when its +77 is set, +7 one up and y (+22) 40 down (0x20 frame). */
SFA_FUNC(0895F418, f61848_if_77_up_y40) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0895F42Cu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] + 0x28;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
    }
    frame_s0_out(c);
}

/* (fighter): 0x08861848; when +77 is set, it is cleared and 0x089613E8; then 0x0886469C when +75 is
 * below zero (0x20 frame). */
SFA_FUNC(089603D4, f61848_13e8_then_469c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089603E8u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x08960400u; f_089613E8(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = 0x08960414u; f_0886469C(c); }
    frame_s0_out(c);
}

/* As 0x0890F404, with 0x57. */
SFA_FUNC(08960DB4, if_77_up_57_then_two) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x57;
        c->r[31] = 0x08960DE4u; f_0886B144(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08960DECu; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08960DF4u; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (fighter): as 0x088F6568, with +234 also cleared. */
SFA_FUNC(08962248, restart_by_75_234) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int ahead = (int32_t)c->r[5] >= 0;
    c->r[5] = 1;
    if (ahead) { c->r[31] = 0x0896228Cu; f_08861848(c); frame_out(c); return; }
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 5) = 0; *B(ARG(0) + 6) = 0; *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 234) = 0;
    c->r[5] = 0;
    c->r[31] = 0x08962278u; f_0886163C(c);
    frame_out(c);
}

/* (fighter): when bit 7 of its +75 is set, 0x0886A530 then 0x0886469C; else 0x08861848 (0x20 frame). */
static void a530_469c_by_75_high(Cpu *c, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = b1; f_0886A530(c);
        ARG(0) = c->r[16]; c->r[31] = b1 + 8; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = b2; f_08861848(c);
    }
    frame_s0_out(c);
}
SFA_FUNC(089642AC, a530_469c_by_75_a) { a530_469c_by_75_high(c, 0x089642D4u, 0x089642ECu); }
SFA_FUNC(0896489C, a530_469c_by_75_b) { a530_469c_by_75_high(c, 0x089648C4u, 0x089648DCu); }

SFA_FUNC(08965ACC, land_if_62004_e) { land_if_62004_at(c, 0x08965AE0u, 0x08965AF0u, 0x08965B0Cu); }

/* (fighter): when bit 7 of its +75 is set, step 3, turned round (+11) and 0x088616EC (fighter, 2);
 * else 0x08861848 (0x20 frame). */
SFA_FUNC(08974708, turn_step_3_by_75_high) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 0x80;
    if (c->r[5] == 0) { c->r[31] = 0x08974728u; f_08861848(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 11);
    c->r[6] = 3;
    *B(ARG(0) + 7) = 3;
    c->r[5] ^= 1;
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
    c->r[5] = 2;
    c->r[31] = 0x0897474Cu; f_088616EC(c);
    frame_out(c);
}

/* (fighter): +7 one up, 0x0887D144, 0x0886D468, 0x088370D8, then 0x088616EC (fighter, 0x39 + its +194) (0x20 frame). */
SFA_FUNC(08976D2C, up_then_four_calls) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7) + 1u;
    *W(c->r[29] + 20) = c->r[31];
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[31] = 0x08976D4Cu; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08976D54u; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08976D5Cu; f_088370D8(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x39) & 0xFFFF;
    c->r[31] = 0x08976D70u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): +7 one up, +262 = 1, 0x0886CA2C (fighter, 3), then 0x088616EC (fighter, 0) (0x20 frame). */
SFA_FUNC(089777C4, up_262_ca2c_3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 262) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 3;
    c->r[31] = 0x089777F4u; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[5] = 0; c->r[31] = 0x08977800u; f_088616EC(c);
    frame_s0_out(c);
}

/* (obj): x (+18) set from what 0x08821330 answers: its x + 0x1C0 when facing (+11), else - 0x40;
 * then 0x08861848 (0x20 frame). */
SFA_FUNC(0897A5EC, x_from_1330) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0897A600u; f_08821330(c);
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = (uint32_t)S16(c->r[2] + 18);
    ARG(0) += c->r[5] != 0 ? 0x1C0 : 0xFFFFFFC0u;
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[31] = 0x0897A628u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): when bit 7 of its +75 is set, +10 cleared, +7 one up and 0x08861674 (fighter, 0x1F);
 * else 0x08861848 (0x20 frame). */
SFA_FUNC(0897A7C8, up_1f_by_75_high) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 0x80;
    if (c->r[5] == 0) { c->r[31] = 0x0897A80Cu; f_08861848(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 7);
    *B(ARG(0) + 10) = 0;
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x1F;
    c->r[31] = 0x0897A7F8u; f_08861674(c);
    frame_out(c);
}

/* (fighter): when bit 7 of its +75 is set, +7 one up and +82 = 0x1F (nothing called); else
 * 0x08861848 (0x20 frame). */
SFA_FUNC(0897D590, up_82_1f_by_75_high) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 0x80;
    if (c->r[5] == 0) { c->r[31] = 0x0897D5D0u; f_08861848(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 7) + 1u;
    c->r[6] = 0x1F;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *H(ARG(0) + 82) = 0x1F;
    frame_out(c);
}

void f_0898B0C8(Cpu *c); void f_08861A38(Cpu *c);

/* (fighter): on its floor (y +20 from +132, x +16 to a whole pixel), +73 cleared and still (speeds
 * cleared), then 0x0887C614 (0x20 frame). */
SFA_FUNC(0897E384, land_still_then_c614) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 132) << 16;
    c->r[6] = *W(ARG(0) + 16);
    *W(ARG(0) + 20) = c->r[5];
    c->r[5] = 0xFFFF0000u;
    *B(ARG(0) + 73) = 0;
    c->r[5] = c->r[6] & 0xFFFF0000u;
    *W(ARG(0) + 16) = c->r[5];
    *W(ARG(0) + 96) = 0;
    *W(ARG(0) + 104) = 0;
    *W(ARG(0) + 100) = 0;
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 108) = 0;
    c->r[31] = 0x0897E3C0u; f_0887C614(c);
    frame_out(c);
}

/* (obj): +72 cleared, moved (x +18 by +96, y +22 by +100), then 0x0882196C (obj, the word at 0x08A90F98) (0x20 frame). */
SFA_FUNC(08980EE0, move_then_picture_0f98) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    c->r[6] = *W(ARG(0) + 96);
    *B(ARG(0) + 72) = 0;
    c->r[7] = (uint32_t)S16(ARG(0) + 22);
    c->r[5] += c->r[6];
    c->r[6] = *W(ARG(0) + 100);
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = c->r[7] + c->r[6];
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(0x08A90F98u);
    c->r[31] = 0x08980F1Cu; f_0882196C(c);
    frame_out(c);
}

/* (fighter): its count at +82, if running, one down; when it runs out, its bit (1 << +337) set in the
 * round's byte at 0x092E1233. Two more copies of 0x08932ED4. */
static void count_82_mark(Cpu *c) {
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    int idle = c->r[5] == 0;
    c->r[5] -= 1;
    if (idle) return;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    if (c->r[5] != 0) return;
    ARG(0) = (uint32_t)S8(ARG(0) + 337);
    c->r[5] = 1;
    ARG(0) = 1u << (ARG(0) & 31);
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(0x092E1228u + 11);
    ARG(0) |= c->r[6];
    *B(0x092E1228u + 11) = (uint8_t)ARG(0);
}
SFA_FUNC(0898333C, count_82_mark_b) { count_82_mark(c); }
SFA_FUNC(0898947C, count_82_mark_c) { count_82_mark(c); }

/* (fighter): its count at +82 one down; when below zero, its bit (1 << +337) set in the round's byte
 * at 0x092E1233. Two copies. */
static void count_82_below_mark(Cpu *c) {
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    if ((int32_t)c->r[5] >= 0) return;
    ARG(0) = (uint32_t)S8(ARG(0) + 337);
    c->r[5] = 1;
    ARG(0) = 1u << (ARG(0) & 31);
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(0x092E1228u + 11);
    ARG(0) |= c->r[6];
    *B(0x092E1228u + 11) = (uint8_t)ARG(0);
}
SFA_FUNC(08992FC0, count_82_below_mark_a) { count_82_below_mark(c); }
SFA_FUNC(089992CC, count_82_below_mark_b) { count_82_below_mark(c); }

/* (fighter): when bit 7 of its +75 is set, 0x0886469C; else 0x08861848 then 0x0898B0C8 (0x20 frame). */
SFA_FUNC(0898AC58, land_by_75_high_b0c8) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0898AC80u; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x0898AC90u; f_08861848(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0898AC98u; f_0898B0C8(c);
    }
    frame_s0_out(c);
}

/* (obj, fighter): the obj's count at +196 one up; the fighter hit (+262 = 1, +696 cleared, +573 = 0x7F,
 * +579 = 1) and 0x08861A38 (fighter, 0x58, 1) (0x20 frame). Four copies. */
static void hit_58(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 196) + 1;
    c->r[7] = 1;
    *B(ARG(0) + 196) = (uint8_t)c->r[6];
    *B(ARG(1) + 262) = 1;
    ARG(0) = 0x7F;
    *B(ARG(1) + 696) = 0;
    *B(ARG(1) + 573) = 0x7F;
    *B(ARG(1) + 579) = 1;
    ARG(0) = ARG(1);
    c->r[5] = 0x58;
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] = 1;
    c->r[31] = back; f_08861A38(c);
    frame_out(c);
}
SFA_FUNC(08991064, hit_58_a) { hit_58(c, 0x089910A0u); }
SFA_FUNC(08991CA4, hit_58_b) { hit_58(c, 0x08991CE0u); }
SFA_FUNC(089975BC, hit_58_c) { hit_58(c, 0x089975F8u); }
SFA_FUNC(08997E28, hit_58_d) { hit_58(c, 0x08997E64u); }

/* (fighter): when 0x08862004 says so, +7 one up and 0x088616EC (fighter, 0xC); else 0x08861848 (0x20 frame). */
static void up_c_if_62004(Cpu *c, uint32_t b0, uint32_t b_else, uint32_t b_up) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b0; f_08862004(c);
    if (c->r[2] != 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0xC;
        c->r[31] = b_up; f_088616EC(c);
    } else {
        ARG(0) = c->r[16];
        c->r[31] = b_else; f_08861848(c);
    }
    frame_s0_out(c);
}
SFA_FUNC(08991B94, up_c_if_62004_a) { up_c_if_62004(c, 0x08991BA8u, 0x08991BB8u, 0x08991BD4u); }
SFA_FUNC(08997D18, up_c_if_62004_b) { up_c_if_62004(c, 0x08997D2Cu, 0x08997D3Cu, 0x08997D58u); }

/* (fighter): 0 unless +73 is set and +78 above zero; then whether its floor (+132) plus 0x40 (0x58
 * while rising, +100 below zero) is below its y (+22). */
SFA_FUNC(08994B08, above_floor_by) {
    c->r[5] = (uint32_t)S8(ARG(0) + 73);
    if (c->r[5] == 0) { c->r[2] = 0; return; }
    c->r[5] = (uint32_t)S8(ARG(0) + 78);
    if ((int32_t)c->r[5] <= 0) { c->r[2] = 0; return; }
    c->r[6] = *W(ARG(0) + 100);
    c->r[5] = (int32_t)c->r[6] >= 0 ? 0x40 : 0x58;
    c->r[6] = (uint32_t)S16(ARG(0) + 132);
    c->r[2] = (uint32_t)S16(ARG(0) + 22);
    ARG(0) = c->r[6] + c->r[5];
    c->r[2] = (int32_t)ARG(0) < (int32_t)c->r[2];
}

/* (fighter): step 5, thrown (speeds 0x40000, 0x30000, 0, -0x4000), +73 = 1, then 0x08861674 (fighter, 0x21) (0x20 frame). */
SFA_FUNC(0899AB40, step_5_thrown_21) {
    c->r[29] -= 0x20;
    c->r[5] = 5;
    *B(ARG(0) + 7) = 5;
    *W(ARG(0) + 96) = 0x40000;
    *W(ARG(0) + 104) = 0;
    c->r[6] = 0xFFFFC000u;
    *W(ARG(0) + 100) = 0x30000;
    c->r[5] = 1;
    *W(ARG(0) + 108) = 0xFFFFC000u;
    *B(ARG(0) + 73) = 1;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = 0x21;
    c->r[31] = 0x0899AB7Cu; f_08861674(c);
    frame_out(c);
}

/* (fighter): when +75 is below zero, 0x0887C614, 0x0886A530 and 0x0886469C; else 0x0886DB2C then
 * 0x08861848 (0x20 frame). */
SFA_FUNC(0899F824, land_three_by_75) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0899F844u; f_0887C614(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0899F84Cu; f_0886A530(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0899F854u; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x0899F864u; f_0886DB2C(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0899F86Cu; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): 0x08861848, then when +77 is set, +7 one up, +77 cleared and +73 = 1 (0x20 frame). */
SFA_FUNC(0899FDB4, f61848_if_77_up_73) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0899FDC8u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 77) = 0;
        *B(c->r[16] + 73) = 1;
    }
    frame_s0_out(c);
}

/* (fighter): its x speed and acceleration (+96, +104) set by facing (+11): 0x38000 / -0x1800, or
 * -0x38000 / 0x1800; +0x334 cleared. */
SFA_FUNC(089A0E3C, fighter_push_by_facing) {
    c->r[5] = *B(ARG(0) + 11);
    if (c->r[5] != 0) { c->r[5] = 0x38000; c->r[6] = 0xFFFFE800u; }
    else { c->r[5] = 0xFFFC8000u; c->r[6] = 0x1800; }
    *W(ARG(0) + 96) = c->r[5];
    *W(ARG(0) + 104) = c->r[6];
    ARG(0) += 0x334;
    *H(ARG(0)) = 0;
}

SFA_FUNC(089A1D2C, land_if_62004_f) { land_if_62004_at(c, 0x089A1D40u, 0x089A1D50u, 0x089A1D6Cu); }

/* (obj): y (+22) = 40; when +75 is below zero, its step one up; then 0x088219B0 and 0x08821424 (0x20 frame). */
SFA_FUNC(089A22EC, y40_step_by_75) {
    c->r[29] -= 0x20;
    c->r[5] = 0x28;
    c->r[6] = (uint32_t)S8(ARG(0) + 75);
    *H(ARG(0) + 22) = 0x28;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[6] < 0) {
        ARG(0) = *B(c->r[16] + 4) + 1u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089A2320u; f_088219B0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089A2328u; f_08821424(c);
    frame_s0_out(c);
}

/* (fighter): when its +77 is set, step 1, +100 = 0x20000 and 0x0886B144 (fighter, 0x28); then
 * 0x08861848 (0x20 frame). */
SFA_FUNC(089A52B8, if_77_step_1_rise) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = 1;
        *B(c->r[16] + 7) = 1;
        ARG(0) = 0x20000;
        *W(c->r[16] + 100) = 0x20000;
        ARG(0) = c->r[16];
        c->r[5] = 0x28;
        c->r[31] = 0x089A52ECu; f_0886B144(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089A52F4u; f_08861848(c);
    frame_s0_out(c);
}

SFA_FUNC(089A8944, count_82_mark_d) { count_82_mark(c); }

/* (fighter): on its floor (y +22 from +132, +20 cleared), +235 and +73 cleared, then 0x0887C614 and
 * 0x0886469C (0x20 frame). */
SFA_FUNC(089ABE3C, land_floor_then_two) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    c->r[5] = 0;
    *B(c->r[16] + 235) = 0;
    *B(c->r[16] + 73) = 0;
    ARG(0) = 0;
    *H(c->r[16] + 20) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089ABE70u; f_0887C614(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089ABE78u; f_0886469C(c);
    frame_s0_out(c);
}

/* (fighter): step 1, +82 = 0x36, 0x0887D144, 0x0886D468, 0x088370D8, then 0x088616EC (fighter, 0x1F) (0x20 frame). */
SFA_FUNC(089AC320, step_1_36_four_calls) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    c->r[5] = 0x36;
    *B(c->r[16] + 7) = 1;
    *H(c->r[16] + 82) = 0x36;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089AC348u; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089AC350u; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089AC358u; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[5] = 0x1F; c->r[31] = 0x089AC364u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): when 0x08862004 says so, +73 cleared, y (+22) its floor (+132) and 0x08864740; else
 * 0x08861848 (0x20 frame). */
SFA_FUNC(089ACF1C, land_4740_if_62004) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089ACF30u; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x089ACF4Cu; f_08864740(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x089ACF5Cu; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): when +75 is below zero, step 2 and 0x088616EC (fighter, 0x19 + its +194); then 0x08861848 (0x20 frame). */
SFA_FUNC(089ACFEC, step_2_by_75_19) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 2;
        *B(c->r[16] + 7) = 2;
        c->r[5] = (ARG(0) + 0x19) & 0xFFFF;
        ARG(0) = c->r[16];
        c->r[31] = 0x089AD020u; f_088616EC(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089AD028u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): +262 = 1, step 1, +696 cleared, 0x0886CA2C (fighter, 1), 0x08837098, then 0x088616EC
 * (fighter, 0x2E) (0x20 frame). */
SFA_FUNC(089AD868, step_1_ca2c_1_7098) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 7) = 1;
    *B(c->r[16] + 696) = 0;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1;
    c->r[31] = 0x089AD894u; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089AD89Cu; f_08837098(c);
    ARG(0) = c->r[16]; c->r[5] = 0x2E; c->r[31] = 0x089AD8A8u; f_088616EC(c);
    frame_s0_out(c);
}

/* As 0x088FB010. */
SFA_FUNC(089AE398, land_by_75_b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        *B(c->r[16] + 696) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x089AE3C0u; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x089AE3D0u; f_0886DB2C(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089AE3D8u; f_08861848(c);
    }
    frame_s0_out(c);
}
