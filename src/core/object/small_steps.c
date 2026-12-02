/* Small steps of objects and records (0.83.0): counters, swaps and one-call wrappers that many
 * screens' objects share. Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"

#define GAME    0x08E75910u
#define BATTLE  0x092E1228u

#include "../guest_mem.h"

void f_08881FB8(Cpu *c);   /* make_beside_jittered (screen_steps.c) */
void f_088232B0(Cpu *c);   /* record_reset (misc.c) */
void f_0882324C(Cpu *c);   /* object_free_42 (pool.c) */
void f_088219B0(Cpu *c);   /* animate */
void f_088215C4(Cpu *c);   /* object_draw */
void f_0880ABD4(Cpu *c);   /* game_start_fade_in (task/fade.c) */
void f_08821368(Cpu *c);   /* a random number */
void f_0882196C(Cpu *c);   /* set_animation */

static void step_on_5(gaddr o) { *B(o + 5) = (uint8_t)(*B(o + 5) + 1); }

/* (object): a kind-15 object of type 0 made beside it, shown, +78 = 0x15. */
SFA_FUNC(08881F70, make_beside_15) {
    ARG(1) = 0; ARG(2) = 1; ARG(3) = 0x15;
    f_08881FB8(c);
}

/* (object): +96 / +74 and +100 / +28 swapped (+96 takes +74 sign-extended, +74 the low byte of +96). */
static void swap_96_74_100_28(gaddr o) {
    uint32_t w96 = *W(o + 96), w100 = *W(o + 100);
    int8_t b74 = S8(o + 74);
    *W(o + 96) = (uint32_t)(int32_t)b74;
    uint32_t w28 = *W(o + 28);
    *B(o + 74) = (uint8_t)w96;
    *W(o + 100) = w28;
    *W(o + 28) = w100;
}
SFA_FUNC(088B098C, swap_96_74_100_28_a) { swap_96_74_100_28(ARG(0)); }
SFA_FUNC(088B48F0, swap_96_74_100_28_b) { swap_96_74_100_28(ARG(0)); }

/* (object, owner): at the owner's place (x + its +268) and facing. */
SFA_FUNC(08987D68, place_at_owner_268) {
    gaddr o = ARG(0), w = ARG(1);
    *H(o + 18) = (uint16_t)(S16(w + 18) + S16(w + 268));
    *H(o + 22) = (uint16_t)S16(w + 22);
    *B(o + 11) = *B(w + 11);
}

/* (object): y (+20) moves by +100, which changes by +108; 1 while +100 is negative. */
SFA_FUNC(089993E4, fall_by_100) {
    gaddr o = ARG(0);
    uint32_t speed = *W(o + 100);
    *W(o + 20) += speed;
    uint32_t next = speed + *W(o + 108);
    *W(o + 100) = next;
    RETURN((int32_t)next < 0);
}

/* (object): +105 = 1, +138 / +140 / +142 = +68 / +70 / +72. */
SFA_FUNC(089DFCA4, copy_68_to_138) {
    gaddr o = ARG(0);
    int16_t a = S16(o + 68), b = S16(o + 70), d = S16(o + 72);
    *B(o + 105) = 1;
    *H(o + 138) = (uint16_t)a; *H(o + 140) = (uint16_t)b; *H(o + 142) = (uint16_t)d;
}

/* (?, record): the s16 at 0x08A0F396 by the record's +55 (8 at most). */
SFA_FUNC(088301F4, value_by_55) {
    int32_t k = S8(ARG(1) + 55);
    if (k >= 8) k = 8;
    RETURN((uint32_t)(int32_t)S16(0x08A0F396u + (uint32_t)(k * 2)));
}

/* (object): +82 counts down (to -1 from 0), and the substep's count (+5) moves on when it was 0. */
SFA_FUNC(08856D30, count_down_82_then_5) {
    gaddr o = ARG(0);
    uint16_t t = *H(o + 82);
    *H(o + 82) = (uint16_t)(t - 1);
    if (t == 0) step_on_5(o);
}

/* (object): the substep's count (+5) on once BATTLE + 44 is 2 or more. */
SFA_FUNC(08856E18, step_5_after_battle_44) { if (S8(BATTLE + 44) >= 2) step_on_5(ARG(0)); }

/* (object): +9 on, +13 = 2, GAME + 20 bit 12 set. */
SFA_FUNC(088AA23C, step_9_report_1000) {
    gaddr o = ARG(0);
    *B(o + 9) = (uint8_t)(*B(o + 9) + 1);
    *B(o + 13) = 2;
    *H(GAME + 20) = (uint16_t)(S16(GAME + 20) | 0x1000);
}

/* Unless GAME + 93: GAME + 14 cleared and GAME + 4 on. */
static void game_step_unless_93(void) {
    if (S8(GAME + 93) != 0) return;
    uint16_t n = *H(GAME + 4);
    *H(GAME + 14) = 0;
    *H(GAME + 4) = (uint16_t)(n + 1);
}
SFA_FUNC(088AC334, game_step_unless_93_a) { game_step_unless_93(); }
SFA_FUNC(088B366C, game_step_unless_93_b) { game_step_unless_93(); }

/* (object): +88 counts to 21, then starts again and the answer is 0; otherwise 1. */
SFA_FUNC(088AC37C, count_88_to_21) {
    gaddr o = ARG(0);
    int32_t n = (int32_t)(*W(o + 88) + 1);
    *W(o + 88) = (uint32_t)n;
    if (n >= 21) { *W(o + 88) = 0; RETURN(0); return; }
    RETURN(1);
}

/* (object): freed into pool 6 (0x0882324C), its owner's (+88) pointer to it (+40 / +48) cleared. */
static void free_from_owner(Cpu *c, uint32_t at) {
    gaddr o = ARG(0), w = *W(o + 88);
    c->r[29] -= 0x20;
    if (*W(w + at) == o) *W(w + at) = 0;
    c->r[4] = o; c->r[5] = w;
    f_0882324C(c);
    c->r[29] += 0x20;
}
SFA_FUNC(088BDA60, free_from_owner_40) { free_from_owner(c, 40); }
SFA_FUNC(088BDA8C, free_from_owner_48) { free_from_owner(c, 48); }

/* (object): animated, then drawn. */
SFA_FUNC(089CD7D4, animate_then_draw) {
    gaddr o = ARG(0), saved = c->r[16];
    c->r[16] = o;
    ARG(0) = o; f_088219B0(c);
    ARG(0) = o; f_088215C4(c);
    c->r[16] = saved;
}

/* (object): +4 on, x 0x12C, and the fade in started. */
SFA_FUNC(089DEC5C, start_fade_in_at_12c) {
    gaddr o = ARG(0);
    *H(o + 4) = (uint16_t)(*H(o + 4) + 1);
    *H(o + 18) = 0x12C;
    ARG(0) = o; f_0880ABD4(c);
}

/* (object): +82 counts down; the substep's count (+5) moves on once it goes below 0. */
SFA_FUNC(088815A4, count_down_82_below_0) {
    gaddr o = ARG(0);
    int16_t v = (int16_t)(S16(o + 82) - 1);
    *H(o + 82) = (uint16_t)v;
    if (v < 0) step_on_5(o);
}

/* (object): +82 counts down; at 0 it stays 0 and the substep's count (+5) moves on. */
SFA_FUNC(088B51D8, count_down_82_to_0) {
    gaddr o = ARG(0);
    int16_t v = (int16_t)(S16(o + 82) - 1);
    *H(o + 82) = (uint16_t)v;
    if (v == 0) { *H(o + 82) = 0; step_on_5(o); }
}

/* One of the eight s8 at 0x08A3B01C at random. */
SFA_FUNC(088BE36C, random_of_eight) {
    f_08821368(c);
    RETURN((uint32_t)(int32_t)S8(0x08A3B01Cu + (c->r[2] & 7)));
}

/* (object): +1 (or +93) set while GAME + 4 is set and GAME + 6 is not. */
static void flag_by_game_4_6(gaddr flag) {
    *B(flag) = 0;
    if (*H(GAME + 4) != 0 && *H(GAME + 6) == 0) *B(flag) = 1;
}
SFA_FUNC(088CEDA0, flag_1_by_game_4_6)  { flag_by_game_4_6(ARG(0) + 1); }
SFA_FUNC(088CFC70, flag_93_by_game_4_6) { flag_by_game_4_6(ARG(0) + 93); }

/* (object): x (+16) moved by the speed +96 (by its complement while +11 is 0, or its negative for
   0x08987474), the speed changed by +104. */
SFA_FUNC(08912FBC, move_x_by_speed_complement) {
    gaddr o = ARG(0);
    uint32_t speed = *W(o + 96);
    *W(o + 16) += *B(o + 11) == 0 ? ~speed : speed;
    *W(o + 96) = speed + *W(o + 104);
}
SFA_FUNC(08987474, move_x_by_speed_signed) {
    gaddr o = ARG(0);
    uint32_t speed = *W(o + 96);
    *W(o + 16) += *B(o + 11) == 0 ? 0u - speed : speed;
    *W(o + 96) = speed + *W(o + 104);
}

/* (object, n): animation 0x08A17E58[n]. */
SFA_FUNC(08858D04, set_animation_from_17e58) {
    gaddr o = ARG(0);
    int32_t n = (int16_t)ARG(1);
    ARG(0) = o; ARG(1) = *W(0x08A17E58u + (uint32_t)(n << 2));
    f_0882196C(c);
}

/* ---- 0.87.0 ---- */

void f_0880A39C(Cpu *c);   /* fill_092DCA40 */
void f_08822934(Cpu *c);   /* pool_4_reset (pool.c) */
void f_08823304(Cpu *c);   /* game_objects_3_clear (pool.c) */
void f_088AD60C(Cpu *c);   /* record_bob_22 */
void f_08821330(Cpu *c);   /* the camera object */
void f_089DE650(Cpu *c);
void f_089DE6BC(Cpu *c);
void f_089DE754(Cpu *c);
void f_08836E60(Cpu *c);   /* add_to_09524A68 (reset.c) */

#define TASK_DATA 0x09358BE0u   /* the second argument of the 0x08AB6xxx step tables */
#define DIRECTOR  0x08B0274Cu

/* (object): placed by its owner (+88): x - 0xA0, y + 8, the owner's +12 and +13 - 2. */
SFA_FUNC(088BCD70, place_by_owner_left) {
    gaddr o = ARG(0), w = *W(o + 88);
    *H(o + 18) = (uint16_t)(S16(w + 18) - 0xA0);
    *H(o + 22) = (uint16_t)(S16(w + 22) + 8);
    *B(o + 12) = *B(w + 12);
    *B(o + 13) = (uint8_t)(*B(w + 13) - 2);
}

/* (object): +1 set while GAME + 4 is 0 and GAME + 6 is 2. */
SFA_FUNC(088CEE80, flag_1_by_game_4_6_is_2) {
    gaddr o = ARG(0);
    *B(o + 1) = 0;
    if (*H(GAME + 4) == 0 && *H(GAME + 6) == 2) *B(o + 1) = 1;
}

/* (fighter): while +375 is below 16 and BATTLE is 0x1C, +833 = 0 and +236 = 0xF. Answers 1. */
SFA_FUNC(08984604, set_236_on_battle_1c) {
    gaddr f = ARG(0);
    if (S8(f + 375) < 16 && S16(BATTLE) == 0x1C) {
        *B(f + 833) = 0;
        *B(f + 236) = 0xF;
    }
    RETURN(1);
}

/* (object): y (+20) moved by +100, which changes by +108, then x as 0x08987474. */
SFA_FUNC(08987440, move_y_then_x_signed) {
    gaddr o = ARG(0);
    uint32_t speed = *W(o + 100);
    *W(o + 20) += speed;
    *W(o + 100) = speed + *W(o + 108);
    ARG(0) = o; f_08987474(c);
}

/* (object, n): animation n of the list at TASK_DATA + 280. */
SFA_FUNC(089CEF04, set_animation_from_task_list) {
    gaddr o = ARG(0);
    uint32_t n = ARG(1) & 0xFFFF;
    ARG(0) = o; ARG(1) = *W(*W(TASK_DATA + 280) + n * 4);
    f_0882196C(c);
}

/* (object): +96, +100, +104 and +108 times 256. */
static void speeds_times_256(gaddr o) {
    for (int k = 0; k < 4; k++) *W(o + 96 + k * 4) <<= 8;
}
SFA_FUNC(089CEF38, speeds_times_256_a) { speeds_times_256(ARG(0)); }
SFA_FUNC(089D7808, speeds_times_256_b) { speeds_times_256(ARG(0)); }

/* (object): 0x089DE6BC, 0x089DE650 and 0x089DE754 on it. */
SFA_FUNC(089DE61C, steps_6bc_650_754) {
    gaddr o = ARG(0), saved = c->r[16];
    c->r[16] = o;
    ARG(0) = o; f_089DE6BC(c);
    ARG(0) = o; f_089DE650(c);
    ARG(0) = o; f_089DE754(c);
    c->r[16] = saved;
}

/* (object): 0x092DCA40 filled, pool 4 reset, game objects 3 cleared, +2 = 0. */
SFA_FUNC(08817C94, reset_pools_clear_2) {
    gaddr o = ARG(0), saved = c->r[16];
    c->r[16] = o;
    f_0880A39C(c);
    f_08822934(c);
    f_08823304(c);
    *B(o + 2) = 0;
    c->r[16] = saved;
}

/* (object, x): +20 counts down; below 0, +8 moves on and x's +7 = 0xFF. */
SFA_FUNC(08826844, count_down_20_then_8) {
    gaddr o = ARG(0), x = ARG(1);
    int16_t v = (int16_t)(S16(o + 20) - 1);
    *H(o + 20) = (uint16_t)v;
    if (v < 0) {
        *H(o + 8) = (uint16_t)(*H(o + 8) + 1);
        *B(x + 7) = 0xFF;
    }
}

/* (object): +82 counts down; when it was 0, BATTLE + 44 = 7 and +4 moves on. */
SFA_FUNC(08855550, count_down_82_battle_44_7) {
    gaddr o = ARG(0);
    int16_t t = S16(o + 82);
    *H(o + 82) = (uint16_t)(t - 1);
    if (t == 0) {
        *B(BATTLE + 44) = 7;
        *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    }
}

/* (fighter): the first time (+660 = 1), BATTLE + 28 / 29 / 30 = 0xF / 8 / 2. */
SFA_FUNC(088748FC, set_battle_28_once) {
    gaddr f = ARG(0);
    if (S8(f + 660) != 0) return;
    *B(f + 660) = 1;
    *B(BATTLE + 28) = 0xF;
    *B(BATTLE + 29) = 8;
    *B(BATTLE + 30) = 2;
}

/* (object): the substep's count (+5) on when 0x088AD60C answers non-zero. */
SFA_FUNC(088AD250, step_5_after_ad60c) {
    gaddr o = ARG(0), saved = c->r[16];
    c->r[16] = o;
    f_088AD60C(c);
    if (c->r[2] != 0) step_on_5(o);
    c->r[16] = saved;
}

/* (object): y (+22) moves 8 toward the middle: up from 191 or more while +78 is 0, down from below
   65 otherwise. */
SFA_FUNC(088AE200, nudge_y_by_78) {
    gaddr o = ARG(0);
    int32_t y = S16(o + 22);
    if (S8(o + 78) == 0) { if (y >= 191) *H(o + 22) = (uint16_t)(y - 8); }
    else if (y < 65)     *H(o + 22) = (uint16_t)(y + 8);
}

/* (object): when GAME + 10 has any of bits 5..10, it is cleared, +3 moves on and +5 = 0xC. */
SFA_FUNC(088B38C0, step_3_on_game_10) {
    gaddr o = ARG(0);
    if ((*H(GAME + 10) & 0x7E0) == 0) return;
    *H(GAME + 10) = 0;
    *B(o + 3) = (uint8_t)(*B(o + 3) + 1);
    *B(o + 5) = 0xC;
}

/* Pool 4 reset, game objects 3 cleared, 0x08B0284C + 10 / 9 / 8 = 0. */
SFA_FUNC(088B3D94, reset_pools_clear_2854) {
    f_08822934(c);
    f_08823304(c);
    *B(0x08B0284Cu + 10) = 0;
    *B(0x08B0284Cu + 9) = 0;
    *B(0x08B0284Cu + 8) = 0;
}

/* (object): the 7 pairs at +0x70 = its place (x +18, y +22). */
SFA_FUNC(088B4578, fill_trail_with_place) {
    gaddr o = ARG(0);
    for (int k = 0; k < 7; k++) {
        *H(o + 0x70 + k * 4) = (uint16_t)S16(o + 18);
        *H(o + 0x72 + k * 4) = (uint16_t)S16(o + 22);
    }
}

/* One of the 36 s8 at 0x08A3AFF8 at random. */
SFA_FUNC(088BE334, random_of_36) {
    f_08821368(c);
    DIV(c, c->r[2], 0x24);
    RETURN((uint32_t)(int32_t)S8(0x08A3AFF8u + c->hi));
}

/* (object): +11 = 0; 1 when it is right of the camera's x + 0xC0. */
SFA_FUNC(0892EB34, right_of_camera) {
    gaddr o = ARG(0), saved = c->r[16];
    c->r[16] = o;
    f_08821330(c);
    gaddr cam = c->r[2];
    *B(o + 11) = 0;
    RETURN(S16(cam + 18) + 0xC0 < S16(o + 18));
    c->r[16] = saved;
}

/* (object): the step of the table by +4, given (object, TASK_DATA). */
static void step_by_4(Cpu *c, gaddr table) {
    gaddr o = ARG(0);
    uint32_t fn = *W(table + (uint32_t)*B(o + 4) * 4);
    c->r[29] -= 0x20;
    c->r[6] = fn; c->r[5] = TASK_DATA;
    rt_call_indirect(c, fn);
    c->r[29] += 0x20;
}
SFA_FUNC(089CD248, step_by_4_6148) { step_by_4(c, 0x08AB6148u); }
SFA_FUNC(089CF574, step_by_4_6348) { step_by_4(c, 0x08AB6348u); }
SFA_FUNC(089D9994, step_by_4_69f0) { step_by_4(c, 0x08AB69F0u); }

/* The step 0x08A05864[BATTLE + 56]. */
SFA_FUNC(08812F90, step_by_battle_56) {
    uint32_t fn = *W(0x08A05864u + (uint32_t)((int32_t)S16(BATTLE + 56) << 2));
    ARG(0) = fn; ARG(1) = 0x08A05864u;
    rt_call_indirect(c, fn);
}

/* (n): n in binary-coded decimal, a digit to each 4 bits. */
SFA_FUNC(088212F4, to_bcd) {
    uint32_t n = ARG(0), out = 0, shift = 0;
    do {
        DIV(c, n, 10);
        out += c->hi << (shift & 31);
        n = c->lo;
        shift += 4;
    } while (n != 0);
    ARG(0) = n; ARG(1) = 10; ARG(2) = shift;
    RETURN(out);
}

/* (record, k): bit k set (bits 0..31 in +400, the ones after in +404). */
SFA_FUNC(08830348, set_bit_400) {
    gaddr r = ARG(0);
    int32_t k = (int32_t)ARG(1);
    if (k < 32) *W(r + 400) |= 1u << (k & 31);
    else        *H(r + 404) = (uint16_t)(*H(r + 404) | (1u << ((k - 32) & 31)));
}

/* (object): x (+16) moved by +96; +4 moves on once x + 0x200000 is past 0x1C00000. */
SFA_FUNC(08856E44, move_x_until_1c00000) {
    gaddr o = ARG(0);
    uint32_t x = *W(o + 16) + *W(o + 96);
    *W(o + 16) = x;
    if ((int32_t)0x1C00000 < (int32_t)(x + 0x200000)) *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
}

/* (object, ?, x): +82 counts down; when it was 0: +4 on, +5 = 0, +424 bit 5 set, x's +1 = 0. */
SFA_FUNC(088A27CC, count_down_82_set_424) {
    gaddr o = ARG(0), x = ARG(2);
    int16_t t = S16(o + 82);
    *H(o + 82) = (uint16_t)(t - 1);
    if (t != 0) return;
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *B(o + 5) = 0;
    *H(o + 424) = (uint16_t)(*H(o + 424) | 0x20);
    *B(x + 1) = 0;
}

/* The director's step from a table by one of its fields. */
static void director_step(Cpu *c, gaddr table, uint32_t k) {
    uint32_t fn = *W(table + k * 4);
    c->r[29] -= 0x20;
    c->r[4] = DIRECTOR; c->r[5] = fn; c->r[6] = table;
    rt_call_indirect(c, fn);
    c->r[29] += 0x20;
}
SFA_FUNC(088A9F54, director_step_by_8_c608)  { director_step(c, 0x08A2C608u, *B(DIRECTOR + 8)); }
SFA_FUNC(088AAA28, director_step_by_2_c69c)  { director_step(c, 0x08A2C69Cu, *H(DIRECTOR + 2)); }
SFA_FUNC(088AB438, director_step_by_16_c720) { director_step(c, 0x08A2C720u, *B(DIRECTOR + 16)); }
SFA_FUNC(088AC020, director_step_by_8_c780)  { director_step(c, 0x08A2C780u, *B(DIRECTOR + 8)); }

/* The step 0x08A36EF0[GAME + 4]. */
SFA_FUNC(088B2E2C, step_by_game_4) {
    uint32_t fn = *W(0x08A36EF0u + (uint32_t)*H(GAME + 4) * 4);
    ARG(0) = fn; ARG(1) = 0x08A36EF0u;
    rt_call_indirect(c, fn);
}

/* (object): +7 on, speeds +96 / +100 / +104 / +108 = 0x40000 / 0x28000 / 0 / -0xA000, +73 = 1. */
SFA_FUNC(0890A19C, start_jump_speeds) {
    gaddr o = ARG(0);
    *B(o + 7) = (uint8_t)(*B(o + 7) + 1);
    *W(o + 96) = 0x40000;
    *W(o + 100) = 0x28000;
    *W(o + 104) = 0;
    *W(o + 108) = 0xFFFF6000u;
    *B(o + 73) = 1;
}

/* (object, owner): +4 on, +24 / +12 / +13 / +14 from the owner, +3 = the owner's +338, +127 = 0. */
SFA_FUNC(08913098, copy_from_owner_24) {
    gaddr o = ARG(0), w = ARG(1);
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *H(o + 24) = *H(w + 24);
    *B(o + 3) = *B(w + 338);
    *B(o + 12) = *B(w + 12);
    *B(o + 13) = *B(w + 13);
    *B(o + 127) = 0;
    *B(o + 14) = *B(w + 14);
}

/* (object): y (+20) by +100 (changed by +108), x (+16) by +96 (changed by +104). */
SFA_FUNC(08987404, move_x_y_by_speeds) {
    gaddr o = ARG(0);
    uint32_t vy = *W(o + 100), vx = *W(o + 96);
    *W(o + 20) += vy; *W(o + 100) = vy + *W(o + 108);
    *W(o + 16) += vx; *W(o + 96) = vx + *W(o + 104);
}

/* (object, n): +100 = n; below the table's size, +84 = table[n] and +148 = 3; +74 = 0xFF. */
static void set_100_from_table(gaddr o, int32_t n, int32_t size, gaddr table) {
    *H(o + 100) = (uint16_t)n;
    if (n < size) {
        *H(o + 84) = *H(table + (uint32_t)(n * 2));
        *W(o + 148) = 3;
    }
    *B(o + 74) = 0xFF;
}
SFA_FUNC(08987D8C, set_100_from_2e30) { set_100_from_table(ARG(0), (int32_t)ARG(1), 345, 0x08A92E30u); }
SFA_FUNC(089880E4, set_100_from_30e2) { set_100_from_table(ARG(0), (int32_t)ARG(1), 346, 0x08A930E2u); }

/* (object, x): +16 counts down; below 0, +4 moves on, x's +81 = 0 and +16 = 0x78. */
SFA_FUNC(089DF0BC, count_down_16_then_4) {
    gaddr o = ARG(0), x = ARG(1);
    int16_t v = (int16_t)(S16(o + 16) - 1);
    *H(o + 16) = (uint16_t)v;
    if (v < 0) {
        *H(o + 4) = (uint16_t)(*H(o + 4) + 1);
        *B(x + 81) = 0;
        *H(o + 16) = 0x78;
    }
}

/* (object): 1 when the pad word (0x08E75BA0 + 12 when +53 is 1, + 56 otherwise) has a mask bit. */
static void pad_has(Cpu *c, uint32_t mask) {
    gaddr pad = 0x08E75BA0u + (S8(ARG(0) + 53) == 1 ? 12 : 56);
    uint32_t v = *W(pad) & 0xFFFF;
    c->r[4] = v;
    RETURN((v & mask) != 0);
}
SFA_FUNC(089DF1E0, pad_has_83f0) { pad_has(c, 0x83F0); }
SFA_FUNC(089E04B0, pad_has_8000) { pad_has(c, 0x8000); }

/* (?, object): the step 0x08AB79F0[bits 8..11 of +66] on the object. */
SFA_FUNC(089DFA0C, step_by_66) {
    gaddr o = ARG(1);
    uint32_t fn = *W(0x08AB79F0u + (uint32_t)((S16(o + 66) >> 8) & 0xF) * 4);
    ARG(0) = o; ARG(2) = fn;
    rt_call_indirect(c, fn);
}

/* (object): +100 = 1, +156 / +150 / +152 / +154 = +68 / +70 / +72 / +74, +103 = the top 4 bits of +66. */
SFA_FUNC(089DFD04, copy_68_to_150) {
    gaddr o = ARG(0);
    *B(o + 100) = 1;
    *H(o + 156) = *H(o + 68);
    *H(o + 150) = *H(o + 70);
    *H(o + 152) = *H(o + 72);
    *H(o + 154) = *H(o + 74);
    *B(o + 103) = (uint8_t)((*H(o + 66) & 0xF000) >> 12);
}

/* The first free of the 8 slots of 20 at 0x095177C8, marked used (or 0 when none is free). */
SFA_FUNC(088230B4, slot_7c8_take) {
    for (int k = 0; k < 8; k++) {
        gaddr s = 0x095177C8u + (uint32_t)k * 20;
        if (S8(s) == 0) { *B(s) = 1; ARG(0) = 1; RETURN(s); return; }
    }
    RETURN(0);
}

/* (fighter): unless GAME + 57 is 3 or the fighter's +373 is set, 1 added by 0x08836E60. */
SFA_FUNC(08837058, add_one_unless_373) {
    gaddr f = ARG(0);
    if (S8(GAME + 57) != 3 && S8(f + 373) == 0) { ARG(0) = 1; f_08836E60(c); }
}

/* (object): +74 counts down; at 0 the substep's count (+5) moves on; then drawn. */
SFA_FUNC(088569B0, count_down_74_then_draw) {
    gaddr o = ARG(0);
    int8_t v = (int8_t)(S8(o + 74) - 1);
    *B(o + 74) = (uint8_t)v;
    if (v == 0) step_on_5(o);
    ARG(0) = o; f_088215C4(c);
}

/* ---- 0.88.0 ---- */

void f_0880A6CC(Cpu *c);   /* game_text (text/queue.c) */
void f_0880AA74(Cpu *c);   /* game_start_fade_out (task/fade.c) */
void f_08887AFC(Cpu *c);   /* game_objects_3 (lists.c) */
void f_0880B6CC(Cpu *c);   /* game_end_of_frame (lists.c) */
void f_08821424(Cpu *c);   /* object_draw_if_on_screen (frame.c) */
void f_0887D990(Cpu *c);   /* object_set_animation_by_type (motion.c) */
void f_0887DAC8(Cpu *c);   /* steps.c */
void f_088B1D10(Cpu *c);   /* draw_by_game_16 (screen_steps.c) */
void f_088B4AB4(Cpu *c);   /* empty */
void f_08821080(Cpu *c);   /* game_add_score_team (task/fight.c) */
void f_0887A10C(Cpu *c);   /* fighter_script_read */

#define FIGHTER_1 0x092E3EA0u
#define FIGHTER_2 0x092E4338u

/* The first fighter, or the second in layout 3 when GAME + 57's bit 0 is clear; also BATTLE + 112. */
SFA_FUNC(08857678, fighter_by_layout_3) {
    uint32_t r = *W(BATTLE + 112);
    if (S16(BATTLE + 56) == 3 && (S8(GAME + 57) & 1) == 0) r = FIGHTER_2;
    RETURN(r);
}

/* (fighter): +208 .. +224 = the five words at its +128. */
SFA_FUNC(08876998, copy_five_from_128) {
    gaddr f = ARG(0), w = *W(f + 128);
    for (int k = 0; k < 5; k++) *W(f + 208 + k * 4) = *W(w + k * 4);
}

/* 0 only when the s8 at 0x08A058A0 + 60 / 62 / 64 are 3 / 1 / 1; otherwise 1. */
SFA_FUNC(08892A58, check_058a0) {
    gaddr t = 0x08A058A0u;
    RETURN(!(S8(t + 60) == 3 && S8(t + 62) == 1 && S8(t + 64) == 1));
}

/* (a, b): 0x09517A50 / 0x09517A28 into *a / *b when GAME + 53 is 2, the other way round otherwise. */
SFA_FUNC(088A1750, pick_7a50_7a28) {
    gaddr a = ARG(0), b = ARG(1);
    int two = S8(GAME + 53) == 2;
    *W(a) = two ? 0x09517A50u : 0x09517A28u;
    *W(b) = two ? 0x09517A28u : 0x09517A50u;
}

/* (object): a flag byte set, then the step table[+3] on the object. */
static void flag_then_step_by_3(Cpu *c, gaddr flag, gaddr table) {
    gaddr o = ARG(0);
    *B(flag) = 1;
    uint32_t fn = *W(table + (uint32_t)*B(o + 3) * 4);
    c->r[29] -= 0x20;
    c->r[5] = fn; c->r[6] = table;
    rt_call_indirect(c, fn);
    c->r[29] += 0x20;
}
SFA_FUNC(088B0248, step_by_3_f21c) { flag_then_step_by_3(c, 0x08B02848u, 0x08A2F21Cu); }
SFA_FUNC(088B3DDC, step_by_3_731c) { flag_then_step_by_3(c, 0x08B02E08u, 0x08A3731Cu); }

/* (object): drawn while GAME + 10 has bit 8 and not bit 9. */
SFA_FUNC(088B0434, draw_on_game_10_100) {
    uint32_t h = *H(GAME + 10) & 0xFF00;
    if (!(h & 0x200) && (h & 0x100)) f_088215C4(c);
}

/* (object): +8 grows by 0x18000; +128 on when GAME + 16's high byte is set. */
SFA_FUNC(088B2838, grow_8_step_128) {
    gaddr o = ARG(0);
    *W(o + 8) += 0x18000;
    if (S16(GAME + 16) & 0xFF00) *B(o + 128) = (uint8_t)(*B(o + 128) + 1);
}

/* The step 0x08A3AFE8[GAME + 4], given (GAME, BATTLE). */
SFA_FUNC(088BDDA8, step_by_game_4_afe8) {
    uint32_t fn = *W(0x08A3AFE8u + (uint32_t)*H(GAME + 4) * 4);
    ARG(0) = GAME; ARG(1) = BATTLE; ARG(2) = fn;
    rt_call_indirect(c, fn);
}

/* (object): x (+16) moved by the speed +96 (backwards while +11 is 0), the speed changed by +104;
   the new speed. */
static uint32_t move_x_by_facing(gaddr o) {
    uint32_t speed = *W(o + 96);
    *W(o + 16) += *B(o + 11) == 0 ? 0u - speed : speed;
    uint32_t next = speed + *W(o + 104);
    *W(o + 96) = next;
    return next;
}
SFA_FUNC(0890CC04, move_x_by_facing_a) { move_x_by_facing(ARG(0)); }
/* ... and 1 while the new speed is negative. */
SFA_FUNC(0899939C, move_x_by_facing_b) { RETURN((int32_t)move_x_by_facing(ARG(0)) < 0); }

/* (object): +38 from its owner's (+88), then the step table[+4] on it. */
static void step_by_4_after_owner_38(Cpu *c, gaddr table) {
    gaddr o = ARG(0);
    *H(o + 38) = *H(*W(o + 88) + 38);
    uint32_t fn = *W(table + (uint32_t)*B(o + 4) * 4);
    c->r[29] -= 0x20;
    c->r[5] = fn; c->r[6] = (uint32_t)*B(o + 4) << 2;
    rt_call_indirect(c, fn);
    c->r[29] += 0x20;
}
SFA_FUNC(089879F0, step_by_4_477c) { step_by_4_after_owner_38(c, 0x08A9477Cu); }
SFA_FUNC(08987DC8, step_by_4_47c4) { step_by_4_after_owner_38(c, 0x08A947C4u); }

/* (object): the step 0x08AB79CC[GAME + 6], given (GAME, object). */
SFA_FUNC(089DF82C, step_by_game_6) {
    gaddr o = ARG(0);
    uint32_t fn = *W(0x08AB79CCu + (uint32_t)*H(GAME + 6) * 4);
    ARG(0) = GAME; ARG(1) = o; ARG(2) = fn; ARG(3) = 0x08AB79CCu;
    rt_call_indirect(c, fn);
}

/* (n, x, y): text n of a list (0x08A03CC0 kind 5, or 0x08A03CD4 kind 6) at (x, y). */
static void text_from_list(Cpu *c, gaddr list, uint32_t kind) {
    uint32_t n = ARG(0) & 0xFF;
    int32_t x = (int16_t)ARG(1), y = (int16_t)ARG(2);
    c->r[29] -= 0x30;
    c->r[4] = list + n * 2; c->r[5] = kind;
    c->r[6] = (uint32_t)x; c->r[7] = (uint32_t)y; c->r[8] = 0;
    f_0880A6CC(c);
    c->r[29] += 0x30;
}
SFA_FUNC(0880A7B0, text_from_list_3cc0) { text_from_list(c, 0x08A03CC0u, 5); }
SFA_FUNC(0880A7F4, text_from_list_3cd4) { text_from_list(c, 0x08A03CD4u, 6); }

/* (object, p): +28 = p, +74 .. +77 = p's first four bytes, +152 = 0. */
SFA_FUNC(08821A64, set_28_from_record) {
    gaddr o = ARG(0), p = ARG(1);
    *W(o + 28) = p;
    for (int k = 0; k < 4; k++) *B(o + 74 + k) = *B(p + k);
    *W(o + 152) = 0;
    ARG(1) = 1; ARG(2) = (uint32_t)(int32_t)S8(p + 3);
}

/* (game, x, fighter): unless x's +61 or the fighter's +373, its +452 = +352; in mode 0x12 also
   +478 and +451 = +426. */
SFA_FUNC(08827A94, keep_352_in_452) {
    gaddr g = ARG(0), x = ARG(1), f = ARG(2);
    if (S8(x + 61) != 0 || S8(f + 373) != 0) return;
    *W(f + 452) = *W(f + 352);
    if (S8(g + 114) != 0x12) return;
    int16_t v = S16(f + 426);
    *H(f + 478) = (uint16_t)v;
    *B(f + 451) = (uint8_t)v;
}

/* (object): the step 0x08A12230[+6], then game objects 3 and the end of the frame. */
SFA_FUNC(0883A388, step_by_6_then_frame_end) {
    gaddr o = ARG(0);
    uint32_t fn = *W(0x08A12230u + (uint32_t)*H(o + 6) * 4);
    ARG(2) = fn; ARG(3) = 0x08A12230u;
    rt_call_indirect(c, fn);
    f_08887AFC(c);
    f_0880B6CC(c);
}

/* (?, n): four u16 from 0x08A2C6F8 + n * 2 into 0x08B027B0 / B4 and 0x08B02810 / 14. */
SFA_FUNC(088AB1D8, set_27b0_2810) {
    gaddr p = 0x08A2C6F8u + ARG(1) * 2;
    *W(0x08B027B0u) = *H(p);
    *W(0x08B027B4u) = *H(p + 2);
    *W(0x08B02810u) = *H(p + 4);
    *W(0x08B02814u) = *H(p + 6);
}

/* (object): a word counts down; at 0 the fade out starts and a byte moves on. */
static void count_down_then_fade_out(Cpu *c, uint32_t count, uint32_t step) {
    gaddr o = ARG(0), saved = c->r[16];
    uint32_t n = *W(o + count) - 1;
    *W(o + count) = n;
    if (n != 0) return;
    c->r[29] -= 0x10;
    c->r[16] = o; c->r[5] = 0;
    f_0880AA74(c);
    *B(o + step) = (uint8_t)(*B(o + step) + 1);
    c->r[29] += 0x10;
    c->r[16] = saved;
}
SFA_FUNC(088AC2F0, count_84_then_fade_out)   { count_down_then_fade_out(c, 84, 9); }
SFA_FUNC(088B3628, count_12_then_fade_out_a) { count_down_then_fade_out(c, 12, 3); }
SFA_FUNC(088B3BC4, count_12_then_fade_out_b) { count_down_then_fade_out(c, 12, 3); }

/* (k): where k is in the zero-ended bytes at 0x08A3AF8C, or -1. */
SFA_FUNC(088BD2F0, index_in_3af8c) {
    uint32_t k = ARG(0) & 0xFF;
    for (uint32_t i = 0; *B(0x08A3AF8Cu + i) != 0; i++)
        if (*B(0x08A3AF8Cu + i) == k) { RETURN(i); return; }
    RETURN(-1);
}

/* (object, p): +12 / +24 = 0; +14, +26, +60 (word), +64, +76, +66, +78 from p's 16 bytes. */
SFA_FUNC(088EAC84, set_from_16_bytes) {
    gaddr o = ARG(0), p = ARG(1);
    *H(o + 12) = 0; *H(o + 24) = 0;
    *H(o + 14) = *H(p);
    *H(o + 26) = *H(p + 2);
    *W(o + 60) = *W(p + 4);
    *H(o + 64) = *H(p + 8);
    *H(o + 76) = *H(p + 10);
    *H(o + 66) = *H(p + 12);
    *H(o + 78) = *H(p + 14);
}

/* (object): +4 on while +75 is negative; animated, then drawn if on the screen. */
SFA_FUNC(0896A4D4, step_4_on_75_animate_draw) {
    gaddr o = ARG(0), saved = c->r[16];
    if (S8(o + 75) < 0) *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    c->r[16] = o;
    ARG(0) = o; f_088219B0(c);
    ARG(0) = o; f_08821424(c);
    c->r[16] = saved;
}

/* (object): x (+16) by +96, which drops by 0x10000; once x is -0x680000 or less, +5 on and +82 = 10. */
SFA_FUNC(08855508, move_x_left_until) {
    gaddr o = ARG(0);
    uint32_t speed = *W(o + 96), x = speed + *W(o + 16);
    *W(o + 16) = x;
    *W(o + 96) = speed - 0x10000;
    if (!((int32_t)0xFF980000u < (int32_t)x)) {
        step_on_5(o);
        *H(o + 82) = 10;
    }
}

/* (object): +9 = 2, its animation by type, then 0x0887DAC8 when it is below its +92 pointer. */
SFA_FUNC(0887D900, animation_by_type_9_2) {
    gaddr o = ARG(0), saved = c->r[16];
    c->r[16] = o;
    *B(o + 9) = 2;
    ARG(0) = o; f_0887D990(c);
    if (o < *W(o + 92)) { ARG(0) = o; f_0887DAC8(c); }
    c->r[16] = saved;
}

/* (object): drawn while GAME + 10 has no bit 9 and +3 is 4. */
SFA_FUNC(088B0608, draw_on_3_is_4) {
    gaddr o = ARG(0);
    if (!(*H(GAME + 10) & 0x200) && *B(o + 3) == 4) f_088215C4(c);
}

/* (object): +100 cleared (set first while GAME + 16's high byte is 0), then 0x088B1D10. */
SFA_FUNC(088B1578, clear_100_then_draw_by_16) {
    gaddr o = ARG(0);
    if (((S16(GAME + 16) & 0xFF00) >> 8) == 0) *W(o + 100) = 1;
    ARG(1) = *W(o + 100);
    *W(o + 100) = 0;
    f_088B1D10(c);
}

/* (object): +93 = 1 when GAME + 10's low byte is 2; +128 on while GAME + 16's low byte is not +94. */
SFA_FUNC(088B2930, watch_game_10_16) {
    gaddr o = ARG(0);
    if ((*H(GAME + 10) & 0xFF) == 2) *B(o + 93) = 1;
    if ((S16(GAME + 16) & 0xFF) != S16(o + 94)) *B(o + 128) = (uint8_t)(*B(o + 128) + 1);
}

/* (object): GAME + 22's low byte: bit 1 without bit 2 flips +93; 7 clears it. */
SFA_FUNC(088B2978, flip_93_by_game_22) {
    gaddr o = ARG(0);
    uint32_t v = S16(GAME + 22) & 0xFF;
    if (!(v & 4) && (v & 2)) { *B(o + 93) ^= 1; return; }
    if (v == 7) *B(o + 93) = 0;
}

/* (object): +79 counts; from 2, +4 moves on while GAME + 10's high byte is 0. */
SFA_FUNC(088B4E74, count_79_then_4) {
    gaddr o = ARG(0);
    uint8_t n = (uint8_t)(*B(o + 79) + 1);
    *B(o + 79) = n;
    if (n >= 2 && ((*H(GAME + 10) & 0xFF00) >> 8) == 0) *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
}

/* (object): +4 = 2 unless the camera's y + 4 is below its y (both as u16). */
SFA_FUNC(088BD0C8, step_4_by_camera_y) {
    gaddr o = ARG(0), saved = c->r[16];
    c->r[16] = o;
    f_08821330(c);
    gaddr cam = c->r[2];
    int32_t a = (S16(cam + 22) + 4) & 0xFFFF, b = S16(o + 22) & 0xFFFF;
    if (!(a < b)) *B(o + 4) = 2;
    c->r[16] = saved;
}

/* (object): y (+20) by +100; once y is within 0x740000 .. 0x8C0000, +5 on, +22 = +112, +82 = 0x10. */
SFA_FUNC(08856D58, move_y_until_band) {
    gaddr o = ARG(0);
    uint32_t y = *W(o + 20) + *W(o + 100);
    *W(o + 20) = y;
    if (!(0x180000u < y - 0x740000u)) {
        step_on_5(o);
        *H(o + 22) = *H(o + 112);
        *H(o + 82) = 0x10;
    }
}

/* (object): +128 on, +93 = 1, +3 = 0, then the step 0x08A26B3C[+92]. */
SFA_FUNC(0888AAFC, step_by_92) {
    gaddr o = ARG(0);
    *B(o + 128) = (uint8_t)(*B(o + 128) + 1);
    *B(o + 93) = 1;
    *B(o + 3) = 0;
    uint32_t fn = *W(0x08A26B3Cu + (uint32_t)*B(o + 92) * 4);
    ARG(1) = fn; ARG(2) = 0x08A26B3Cu;
    rt_call_indirect(c, fn);
}

/* (object): once GAME + 16's low byte is 24 or more: +80 / +78 = 0, +17 on, GAME + 20 bit 15, +75 = 0x2D. */
SFA_FUNC(088ABACC, step_17_at_game_16_24) {
    gaddr o = ARG(0);
    if ((S16(GAME + 16) & 0xFF) < 24) return;
    *B(o + 80) = 0;
    *B(o + 78) = 0;
    *B(o + 17) = (uint8_t)(*B(o + 17) + 1);
    *H(GAME + 20) = (uint16_t)(S16(GAME + 20) | 0x8000);
    *B(o + 75) = 0x2D;
}

/* (object): +5 on, +96 = +74 (signed), +100 = +28, then 0x088B4AB4 and the swap 0x088B48F0. */
SFA_FUNC(088B4878, step_5_then_swap) {
    gaddr o = ARG(0), saved = c->r[16];
    c->r[16] = o;
    step_on_5(o);
    *W(o + 96) = (uint32_t)(int32_t)S8(o + 74);
    *W(o + 100) = *W(o + 28);
    ARG(0) = o; f_088B4AB4(c);
    ARG(0) = o; f_088B48F0(c);
    c->r[16] = saved;
}

/* (record, x): +6 on; +22 / +20 / +18 / +10 / +8 = 0; then +8 = 1 when +137 is 0 and x's +79 or
   +155 is set. */
SFA_FUNC(08826A14, next_6_clear) {
    gaddr r = ARG(0), x = ARG(1);
    *H(r + 6) = (uint16_t)(*H(r + 6) + 1);
    *H(r + 22) = 0; *H(r + 20) = 0; *H(r + 18) = 0; *H(r + 10) = 0; *H(r + 8) = 0;
    if (S8(r + 137) == 0 && (S8(x + 79) != 0 || S8(x + 155) != 0)) *H(r + 8) = 1;
}

/* (object): x (+16) moves left by 0x100000 down to 0x700000 (there +5 on, +82 = 0x12C); drawn if on the screen. */
SFA_FUNC(08855420, move_left_to_700000) {
    gaddr o = ARG(0);
    int32_t x = (int32_t)(*W(o + 16) - 0x100000);
    if (x < 0x700000) {
        step_on_5(o);
        *H(o + 82) = 0x12C;
        x = 0x700000;
    }
    *W(o + 16) = (uint32_t)x;
    f_08821424(c);
}

/* (object): unless BATTLE + 78, x (+16) by +96 and, while x is not negative, +18 - 0x60; drawn. */
SFA_FUNC(08855934, move_x_unless_battle_78) {
    gaddr o = ARG(0);
    if (S8(BATTLE + 78) == 0) {
        uint32_t x = *W(o + 16) + *W(o + 96);
        *W(o + 16) = x;
        if ((int32_t)x >= 0) *H(o + 18) = (uint16_t)(S16(o + 18) - 0x60);
    }
    f_088215C4(c);
}

/* (object): x (+16) moves right by 0x100000; from 0xF00000, +5 on and +74 = 4; drawn. */
SFA_FUNC(08856960, move_right_to_f00000) {
    gaddr o = ARG(0);
    int32_t x = (int32_t)(*W(o + 16) + 0x100000);
    *W(o + 16) = (uint32_t)x;
    if (x >= 0xF00000) {
        step_on_5(o);
        *B(o + 74) = 4;
    }
    c->r[29] -= 0x20;
    f_088215C4(c);
    c->r[29] += 0x20;
}

/* (fighter): the opponent (+92), unless it is the computer, scores 0x08A1BE04[+126] (99 at most;
   nothing for 0), as a team score. */
SFA_FUNC(0886D29C, opponent_score_by_126) {
    gaddr f = ARG(0), opp = *W(f + 92);
    if (S8(opp + 373) != 0) return;
    int32_t k = S8(f + 126);
    if (k == 0) return;
    if (k >= 99) k = 99;
    ARG(0) = *W(0x08A1BE04u + (uint32_t)(k * 4)); ARG(1) = opp; ARG(2) = 0x08A1BE04u;
    f_08821080(c);
}

/* (fighter, x): the script read with x when +696 is set; otherwise routine 1 started afresh
   (+482 = 0, +483 / +6 / +4 = 1, +7 / +5 = 0) and the answer is x. */
SFA_FUNC(0887763C, script_read_or_restart) {
    gaddr f = ARG(0);
    uint32_t x = ARG(1);
    if (S8(f + 696) != 0) {
        c->r[29] -= 0x20;
        c->r[2] = x;
        f_0887A10C(c);
        c->r[29] += 0x20;
        return;
    }
    RETURN(x);
    c->r[5] = 1;
    *B(f + 482) = 0; *B(f + 483) = 1;
    *B(f + 6) = 1; *B(f + 4) = 1;
    *B(f + 7) = 0; *B(f + 5) = 0;
}

/* (record, ?, fighter): the fighter's +340 on, +341 .. +343 / +346 / +348 / +361 / +412 cleared,
   and its side's bit (+337) cleared in the record's +42. */
SFA_FUNC(08834318, clear_side_bit_42) {
    gaddr r = ARG(0), f = ARG(2);
    *B(f + 340) = (uint8_t)(*B(f + 340) + 1);
    *B(f + 361) = 0;
    *H(f + 348) = 0; *H(f + 346) = 0;
    *B(f + 343) = 0; *B(f + 342) = 0; *B(f + 341) = 0;
    uint32_t bit = 1u << (S8(f + 337) & 31);
    *B(r + 42) = (uint8_t)((uint32_t)(int32_t)S8(r + 42) & (0xFFFFu - bit));
    *B(f + 412) = 0;
}


void f_0886DDCC(Cpu *c);
void f_0886DEC8(Cpu *c);
void f_089DA5DC(Cpu *c);

/* (obj): its +96 and +74 swapped (+96 takes the signed byte, +74 the word cut to a byte), and its
   +100 and +28 swapped. Two copies. */
static void swap_96_74_100_28_tails439(Cpu *c) {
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

/* (obj): its +5 one up, +123 and +135 cleared, +132 takes +22. */
SFA_FUNC(089D8A78, obj_5_up_keep_22) {
    gaddr o = ARG(0);
    ARG(2) = (uint32_t)S16(o + 22);
    ARG(1) = *B(o + 5) + 1u;
    *B(o + 5) = (uint8_t)ARG(1);
    *B(o + 123) = 0; *B(o + 135) = 0;
    *H(o + 132) = (uint16_t)ARG(2);
}

SFA_FUNC(088B4A90, obj_swap_b) { swap_96_74_100_28_tails439(c); }

/* (obj): +107 = 1 and +144/+146/+148 take +68/+70/+72. */
SFA_FUNC(089DFCE0, obj_keep_68_72) {
    gaddr o = ARG(0);
    ARG(2) = (uint32_t)S16(o + 68);
    *B(o + 107) = 1;
    ARG(1) = (uint32_t)S16(o + 70);
    *H(o + 144) = (uint16_t)ARG(2);
    ARG(2) = (uint32_t)S16(o + 72);
    *H(o + 146) = (uint16_t)ARG(1);
    *H(o + 148) = (uint16_t)ARG(2);
}

/* (obj): the routine its owner (+88) names through +416, +140 and its first word, called on the
   object (0x20 frame; the routine left in a1). */
SFA_FUNC(088769D8, owner_routine_call) {
    c->r[29] -= 0x20;
    ARG(1) = *W(*W(*W(*W(ARG(0) + 88) + 416) + 140));
    *W(c->r[29] + 16) = c->r[31];
    rt_call_indirect(c, ARG(1));
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089846A0, fighter_not_1_at_48_c) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386);
    c->r[2] = 0;
    if (ARG(1) == 1) return;
    ARG(0) = (int32_t)S16(f + 366) < 48;
    if (ARG(0) != 0) return;
    c->r[2] = 1;
}

/* Unless the byte at 0x08E7596D is set, the half-word at 0x08E75914 goes one up and 0x08E7591E is
   cleared. */
SFA_FUNC(088B3C08, count_5914_unless_596d) {
    ARG(1) = (uint32_t)S8(0x08E75910u + 93);
    if (ARG(1) != 0) return;
    ARG(1) = *H(0x08E75910u + 4);
    *H(0x08E75910u + 14) = 0;
    ARG(1) += 1;
    *H(0x08E75910u + 4) = (uint16_t)ARG(1);
}

/* (fighter): 1 when its +386 is clear, its +366 is at least 144 and its +0x33D is set, else 0 (a0
   left at +0x33C when it gets that far). */
SFA_FUNC(08984704, fighter_ready_144_33d) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386);
    c->r[2] = 0;
    if (ARG(1) != 0) return;
    ARG(1) = (int32_t)S16(f + 366) < 144;
    ARG(0) = f + 0x33C;
    if (ARG(1) != 0) return;
    ARG(0) = (uint32_t)S8(f + 0x33D);
    if (ARG(0) == 0) return;
    c->r[2] = 1;
}

/* (obj, out): out gets 1, the top four bits of the object's +66, and its +68 and +70. */
SFA_FUNC(089DFDC4, obj_pack_66_70) {
    gaddr o = ARG(0), out = ARG(1);
    ARG(2) = 1;
    *B(out) = 1;
    ARG(2) = (uint32_t)((int32_t)((uint32_t)S16(o + 66) & 0xF000u) >> 12);
    *B(out + 1) = (uint8_t)ARG(2);
    ARG(2) = (uint32_t)S16(o + 68);
    *H(out + 2) = (uint16_t)ARG(2);
    ARG(0) = (uint32_t)S16(o + 70);
    *H(out + 4) = (uint16_t)ARG(0);
}

SFA_FUNC(089874A4, by_76_a) { by_76(c, 0x089874C0u, 0x089874D4u); }

/* (obj): its step one up, +82 cleared and +83 = 0x60, then 0x089DA5DC (0x20 frame; a3 left at
   obj + 0x52). */
SFA_FUNC(089D9A4C, obj_next_step_83_then_da5dc) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 4) + 1u;
    ARG(3) = ARG(0) + 0x52;
    *B(ARG(0) + 4) = (uint8_t)ARG(2);
    ARG(2) = 0x60;
    *B(ARG(3)) = 0;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(3) + 1) = 0x60;
    f_089DA5DC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_089D8C40(Cpu *c);

/* (obj): landed (+75 below zero), its +5 one up and 0x089D8C40 (obj, its +138 as a half-word)
   (0x20 frame). */
SFA_FUNC(089D8328, landed_up_5_d8c40_138) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = *B(ARG(0) + 5) + 1u;
        ARG(2) = (uint32_t)S8(ARG(0) + 138) << 24;
        *B(ARG(0) + 5) = (uint8_t)ARG(1);
        ARG(1) = (uint32_t)((int32_t)ARG(2) >> 24) & 0xFFFF;
        f_089D8C40(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}


void f_0880A6CC(Cpu *c);
void f_0882196C(Cpu *c);

static void frame_s0_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (n, x, y): 0x0880A6CC (the n-th half-word of the table at 0x08A03CDC, 6, x, y, 0) (0x30 frame). */
SFA_FUNC(0880A838, a6cc_from_table) {
    c->r[29] -= 0x30;
    ARG(3) = ARG(2) << 16;
    ARG(2) = (uint32_t)((int32_t)(ARG(1) << 16) >> 16);
    ARG(0) = ((ARG(0) & 0xFF) << 1) + 0x08A03CDCu;
    ARG(3) = (uint32_t)((int32_t)ARG(3) >> 16);
    ARG(1) = 6;
    *W(c->r[29] + 32) = c->r[31];
    c->r[8] = 0;
    f_0880A6CC(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* The end of a routine with the object in s0 (0x20 frame): when the record in a2 has its +1 clear, the
 * object's +1 = 1, 0x0882196C (obj, the word at 0x08A3C8C4) and it placed at (0xA8, 0x58). */
SFA_FUNC(088CF4AC, tail_place_a8_58) {
    ARG(0) = (uint32_t)S8(ARG(2) + 1);
    int set = ARG(0) != 0;
    ARG(0) = 1;
    if (!set) {
        *B(c->r[16] + 1) = 1;
        ARG(0) = 0x08A3C87Cu;
        ARG(1) = *W(0x08A3C87Cu + 72);
        ARG(0) = c->r[16];
        f_0882196C(c);
        ARG(0) = 0xA8; ARG(1) = 0x58;
        *H(c->r[16] + 18) = 0xA8;
        *H(c->r[16] + 22) = 0x58;
    }
    frame_s0_out(c);
}

/* (obj): unless its +77 is set, +5 one up and x (+16) moved 0x200000 its way (+11). */
SFA_FUNC(089D7EE0, obj_step_x_200000) {
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    if (ARG(1) != 0) return;
    ARG(1) = *B(ARG(0) + 5) + 1u;
    ARG(3) = *B(ARG(0) + 11);
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    ARG(2) = *W(ARG(0) + 16);
    ARG(1) = 0x200000;
    ARG(1) = ARG(3) == 0 ? ARG(2) - ARG(1) : ARG(2) + ARG(1);
    *W(ARG(0) + 16) = ARG(1);
}

/* (obj): +5 one up, its floor (+132) its y (+22), and thrown (speeds 0x25600, 0x38000, -0x4A00, -0x1400). */
SFA_FUNC(089D80F0, obj_thrown_25600) {
    ARG(1) = *B(ARG(0) + 5) + 1u;
    ARG(2) = (uint32_t)S16(ARG(0) + 22);
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    *H(ARG(0) + 132) = (uint16_t)ARG(2);
    *W(ARG(0) + 96) = 0x25600;
    *W(ARG(0) + 104) = 0xFFFFB600u;

    *W(ARG(0) + 100) = 0x38000;
    *W(ARG(0) + 108) = 0xFFFFEC00u;
}



void f_088215C4(Cpu *c);
void f_0887A10C(Cpu *c);

static void frame_out(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (obj): thrown its way (+11): x speed 0x28000 (-0x28000 facing), +104 cleared, y speed 0x28000,
 * +108 = -0x4800. */
SFA_FUNC(089D8BF8, obj_thrown_28000) {
    ARG(2) = *B(ARG(0) + 11);
    if (ARG(2) != 0) {
        *W(ARG(0) + 96) = 0xFFFD8000u;
    } else {
        *W(ARG(0) + 96) = 0x28000;
    }
    *W(ARG(0) + 104) = 0;
    *W(ARG(0) + 100) = 0x28000;
    *W(ARG(0) + 108) = 0xFFFFB800u;
}

/* (obj): its count at +0x52 one down; when it was out, its step one up and the round's +44 = 4; then
 * 0x088215C4 (0x20 frame). */
SFA_FUNC(08855984, count_52_then_round_44) {
    c->r[29] -= 0x20;
    ARG(1) = ARG(0) + 0x52;
    ARG(2) = (uint32_t)S16(ARG(1));
    *W(c->r[29] + 16) = c->r[31];
    ARG(3) = ARG(2) - 1;
    *H(ARG(1)) = (uint16_t)ARG(3);
    if (ARG(2) == 0) {
        ARG(1) = *B(ARG(0) + 4) + 1u;
        ARG(2) = 4;
        *B(ARG(0) + 4) = (uint8_t)ARG(1);
        ARG(1) = 0x092E1228u;
        *B(0x092E1228u + 44) = 4;
    }
    f_088215C4(c);
    frame_out(c);
}

/* (fighter, x): 0x0887A10C (fighter, x) unless its +696 is set; then instead it is set to steps
 * 1, 0, 1, 2 with +482 cleared and +483 = 2 (0x20 frame). */
SFA_FUNC(0887768C, a10c_or_steps_by_696) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S8(ARG(0) + 696);
    *W(c->r[29] + 16) = c->r[31];
    c->r[2] = ARG(1);
    if (ARG(2) == 0) {
        ARG(1) = c->r[2];
        f_0887A10C(c);
        frame_out(c);
        return;
    }
    ARG(1) = 2;
    *B(ARG(0) + 482) = 0;
    ARG(2) = 1;
    *B(ARG(0) + 483) = 2;
    *B(ARG(0) + 6) = 1;
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 7) = 2;
    frame_out(c);
}



void f_0887A10C(Cpu *c);

static void frame_out_tails446(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (obj, x): unless its owner (+92) has +73 = 1, 0x0887A10C (obj, x); else +482 cleared, +483 = 3 and
 * steps 1, 0, 0, 0 (v0 = x) (0x20 frame). */
SFA_FUNC(088776E0, a10c_unless_owner_73) {
    c->r[29] -= 0x20;
    ARG(2) = *W(ARG(0) + 92);
    ARG(2) = (uint32_t)S8(ARG(2) + 73);
    ARG(3) = 1;
    *W(c->r[29] + 16) = c->r[31];
    c->r[2] = ARG(1);
    if (ARG(2) != 1) { ARG(1) = c->r[2]; f_0887A10C(c); frame_out_tails446(c); return; }
    ARG(1) = 3;
    *B(ARG(0) + 482) = 0;
    ARG(2) = 1;
    *B(ARG(0) + 483) = 3;
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 6) = 0;
    *B(ARG(0) + 5) = 0;
    frame_out_tails446(c);
}

/* (obj): while its owner (+88) is at step +6 = 8, in use (+0 = 1, one more unless the owner's +76 is
 * set) at the owner's place; else +4 one up. */
SFA_FUNC(0896A640, follow_owner_at_8) {
    ARG(1) = *W(ARG(0) + 88);
    ARG(2) = 8;
    ARG(3) = *B(ARG(1) + 6);
    ARG(2) = 1;
    if (ARG(3) != 8) {
        ARG(1) = *B(ARG(0) + 4) + 1u;
        *B(ARG(0) + 4) = (uint8_t)ARG(1);
        return;
    }
    *B(ARG(0)) = 1;
    ARG(2) = (uint32_t)S8(ARG(1) + 76);
    if (ARG(2) == 0) {
        ARG(2) = *B(ARG(0)) + 1u;
        *B(ARG(0)) = (uint8_t)ARG(2);
    }
    ARG(2) = (uint32_t)S16(ARG(1) + 18);
    *H(ARG(0) + 18) = (uint16_t)ARG(2);
    ARG(1) = (uint32_t)S16(ARG(1) + 22);
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
}



void f_08821044(Cpu *c);
void f_089D8C40(Cpu *c);

static void frame_s0_out_tails447(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x08821044; once y (+22) is above its floor (+132), +5 one up, y the floor and 0x089D8C40
 * (obj, the signed byte at +o) (0x20 frame). Two copies. */
static void f1044_land_8c40_at(Cpu *c, int o, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f_08821044(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 5);
        c->r[6] = (uint32_t)S8(c->r[16] + o);
        c->r[5] += 1;
        *B(c->r[16] + 5) = (uint8_t)c->r[5];
        c->r[5] = c->r[6] << 24;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        c->r[5] = (uint32_t)((int32_t)c->r[5] >> 24) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = b2; f_089D8C40(c);
    }
    frame_s0_out_tails447(c);
}

/* (obj): +2 = 7 while its +7 is set; else, when any of the buttons 0x8180 in the word at 0x08B014D8 is
 * held, step 0x49 (0x4A when its +8 is clear), +2 = 8 and +9 = -1. */
SFA_FUNC(08817CCC, by_7_or_buttons_8180_b) {
    ARG(1) = (uint32_t)S8(ARG(0) + 7);
    int set = ARG(1) != 0;
    ARG(1) = 7;
    if (set) { *B(ARG(0) + 2) = 7; return; }
    ARG(1) = *W(0x08B014D8u) & 0x8180;
    if (ARG(1) == 0) return;
    ARG(1) = (uint32_t)S8(ARG(0) + 8);
    ARG(1) = ARG(1) == 0 ? 0x4A : 0x49;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);

    *B(ARG(0) + 2) = 8;
    *B(ARG(0) + 9) = 0xFF;
}

/* (obj): +5 one up, +132 from y (+22), its speeds set (+96 0x1000, +104 0, +100 0x40000, +108 -0x1800),
 * +96 and +104 turned round when it faces left (+11 clear). */
SFA_FUNC(089D7E88, next_hop_by_facing) {
    ARG(1) = *B(ARG(0) + 5);
    ARG(2) = (uint32_t)S16(ARG(0) + 22);
    ARG(1) += 1;
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    ARG(1) = 0x1000;
    *H(ARG(0) + 132) = (uint16_t)ARG(2);
    *W(ARG(0) + 96) = 0x1000;
    *W(ARG(0) + 104) = 0;
    ARG(1) = 0x40000;
    *W(ARG(0) + 100) = 0x40000;
    ARG(2) = 0xFFFFE800u;
    ARG(1) = *B(ARG(0) + 11);
    *W(ARG(0) + 108) = 0xFFFFE800u;
    if (ARG(1) != 0) return;
    ARG(1) = *W(ARG(0) + 96);
    ARG(2) = *W(ARG(0) + 104);
    ARG(1) = 0 - ARG(1);
    *W(ARG(0) + 96) = ARG(1);
    ARG(1) = 0 - ARG(2);
    *W(ARG(0) + 104) = ARG(1);
}

SFA_FUNC(089D7FA0, f1044_land_8c40_138) { f1044_land_8c40_at(c, 138, 0x089D7FB4u, 0x089D7FF0u); }

SFA_FUNC(089D82C8, f1044_land_8c40_137) { f1044_land_8c40_at(c, 137, 0x089D82DCu, 0x089D8318u); }



void f_08821AA8(Cpu *c);
void f_089D8C40(Cpu *c);

static void tail_s0_s1(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): v0 = 0 when its +386 is 1 or its +366 is below 48; else v0 = 1, and while +375 is below 16
 * and the half-word at 0x092E1228 is 0x1C, the byte at +0x341 = -1 and +236 = 15. */
SFA_FUNC(08984638, check_366_set_341) {
    ARG(1) = (uint32_t)S8(ARG(0) + 386);
    c->r[2] = 1;
    if (ARG(1) == 1) { c->r[2] = 0; return; }
    ARG(1) = (uint32_t)S16(ARG(0) + 366);
    ARG(1) = (int32_t)ARG(1) < 48;
    if (ARG(1) != 0) { c->r[2] = 0; return; }
    ARG(1) = (uint32_t)S8(ARG(0) + 375);
    ARG(1) = (int32_t)ARG(1) < 16;
    ARG(2) = 0x092E0000u;
    if (ARG(1) == 0) return;
    ARG(2) = (uint32_t)S16(0x092E1228u);
    int match = ARG(2) == 0x1C;
    if (!match) return;
    ARG(2) = ARG(0) + 0x33C;
    *B(ARG(2) + 5) = 0xFF;
    *B(ARG(0) + 236) = 0xF;
}

/* (obj): x (+16) by +96, +96 sped by +104; once +96 passes the limit +92 (either way), it is set there,
 * the pull +104 turned round and the limit turned round. */
SFA_FUNC(089CEF6C, slide_bounce_92) {
    ARG(1) = *W(ARG(0) + 16);
    c->r[8] = *W(ARG(0) + 96);
    c->r[9] = *W(ARG(0) + 104);
    ARG(1) += c->r[8];
    *W(ARG(0) + 16) = ARG(1);
    c->r[8] += c->r[9];
    *W(ARG(0) + 96) = c->r[8];
    ARG(3) = ARG(0) + 0x58;
    ARG(2) = *W(ARG(3) + 4);
    ARG(1) = ARG(2);
    if ((int32_t)c->r[9] < 0) { c->r[8] = 0 - c->r[8]; ARG(1) = 0 - ARG(2); }
    ARG(1) = (int32_t)c->r[8] < (int32_t)ARG(1);
    int below = ARG(1) != 0;
    ARG(1) = 0 - c->r[9];
    if (below) return;
    *W(ARG(0) + 96) = ARG(2);
    *W(ARG(0) + 104) = ARG(1);
    ARG(0) = 0 - *W(ARG(3) + 4);
    *W(ARG(3) + 4) = ARG(0);
}

/* (obj): one step of its flight: x (+16) by +96 its way (+11), +96 slowed by +104 and both cleared
 * below zero; y (+20) by +100, +100 sped by +108. */
SFA_FUNC(089D8094, fly_step_slowing_c) {
    ARG(3) = *B(ARG(0) + 11);
    ARG(2) = *W(ARG(0) + 16);
    ARG(1) = *W(ARG(0) + 96);
    ARG(2) = ARG(3) != 0 ? ARG(2) + ARG(1) : ARG(2) - ARG(1);
    *W(ARG(0) + 16) = ARG(2);
    ARG(2) = *W(ARG(0) + 104);
    ARG(1) += ARG(2);
    *W(ARG(0) + 96) = ARG(1);
    if ((int32_t)ARG(1) < 0) { *W(ARG(0) + 96) = 0; *W(ARG(0) + 104) = 0; }
    ARG(1) = *W(ARG(0) + 20);
    ARG(2) = *W(ARG(0) + 100);
    ARG(3) = *W(ARG(0) + 108);
    ARG(1) += ARG(2);
    *W(ARG(0) + 20) = ARG(1);
    ARG(1) = ARG(2) + ARG(3);
    *W(ARG(0) + 100) = ARG(1);
}

/* (obj, t): one fine step of its flight (x +16 and y +20 by +96 and +100 >> 6); every 64th t (t & 0x3F
 * zero) the speeds sped by +104 and +108 and v0 = 1, else v0 = 0. */
SFA_FUNC(089D84D8, fine_fly_step) {
    ARG(2) = *W(ARG(0) + 96);
    ARG(3) = *W(ARG(0) + 16);
    c->r[8] = ARG(1) & 0xFFFF;
    c->r[9] = (uint32_t)((int32_t)ARG(2) >> 6);
    ARG(1) = *W(ARG(0) + 100);
    c->r[10] = *W(ARG(0) + 20);
    ARG(3) += c->r[9];
    *W(ARG(0) + 16) = ARG(3);
    ARG(3) = (uint32_t)((int32_t)ARG(1) >> 6);
    ARG(3) = c->r[10] + ARG(3);
    *W(ARG(0) + 20) = ARG(3);
    ARG(3) = c->r[8] & 0x3F;
    if (ARG(3) != 0) { c->r[2] = 0; return; }
    ARG(3) = *W(ARG(0) + 104);
    c->r[8] = *W(ARG(0) + 108);
    ARG(2) += ARG(3);
    *W(ARG(0) + 96) = ARG(2);
    ARG(1) += c->r[8];
    *W(ARG(0) + 100) = ARG(1);
    c->r[2] = 1;
}

/* (obj, rec): 0x08821AA8; once its +140 is below the rec's +2, +5 one up and 0x089D8C40 (obj, +80 + 1)
 * (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089D8674, f1aa8_past_140_8c40) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = ARG(1);
    f_08821AA8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 140);
    ARG(1) = (uint32_t)S16(c->r[17] + 2);
    ARG(0) = (int32_t)ARG(0) < (int32_t)ARG(1);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 5);
        ARG(1) = (uint32_t)S8(c->r[16] + 80);
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(1) = (ARG(1) + 1) & 0xFFFF;
        ARG(0) = c->r[16]; f_089D8C40(c);
    }
    tail_s0_s1(c);
}

/* (obj, out): out +0 = 1, +1 = the top four bits of the obj's +66, and the eight half-words +68..+82
 * copied to out +2..+16. */
SFA_FUNC(089DFDF0, copy_66_to_82) {
    ARG(2) = 1;
    *B(ARG(1)) = 1;
    ARG(2) = (uint32_t)S16(ARG(0) + 66) & 0xF000;
    ARG(2) = (uint32_t)((int32_t)ARG(2) >> 12);
    *B(ARG(1) + 1) = (uint8_t)ARG(2);
    for (int i = 0; i < 7; i++) {
        ARG(2) = (uint32_t)S16(ARG(0) + 68 + 2 * i);
        *H(ARG(1) + 2 + 2 * i) = (uint16_t)ARG(2);
    }
    ARG(0) = (uint32_t)S16(ARG(0) + 82);
    *H(ARG(1) + 16) = (uint16_t)ARG(0);
}



/* (obj, rec): +5 one up, +132 from y (+22), +34 from x (+18), +32 = +100 >> 8, +82 cleared; +5 one more
 * up when the rec's +2 has reached its +120. */
SFA_FUNC(089D7C54, keep_place_next_by_120) {
    ARG(2) = *B(ARG(0) + 5);
    ARG(3) = (uint32_t)S16(ARG(0) + 22);
    ARG(2) += 1;
    *B(ARG(0) + 5) = (uint8_t)ARG(2);
    ARG(2) = (uint32_t)S16(ARG(0) + 18);
    c->r[8] = *W(ARG(0) + 100);
    *H(ARG(0) + 132) = (uint16_t)ARG(3);
    *H(ARG(0) + 34) = (uint16_t)ARG(2);
    ARG(2) = (uint32_t)((int32_t)c->r[8] >> 8);
    *H(ARG(0) + 32) = (uint16_t)ARG(2);
    ARG(2) = *B(ARG(0) + 120);
    *H(ARG(0) + 82) = 0;
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    if (ARG(1) != 0) return;
    ARG(1) = *B(ARG(0) + 5) + 1u;
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
}

/* (obj, rec): until the rec's +2 reaches its +120, x (+18) jitters one either side of +34 (by +82's
 * bit 0, +82 counting up); then x back to +34 and +5 one up. */
SFA_FUNC(089D7CB4, jitter_until_120) {
    ARG(2) = *B(ARG(0) + 120);
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(2) = (int32_t)ARG(1) < (int32_t)ARG(2);
    ARG(1) = (uint32_t)S16(ARG(0) + 34);
    if (ARG(2) == 0) {
        ARG(2) = *B(ARG(0) + 5);
        *H(ARG(0) + 18) = (uint16_t)ARG(1);
        ARG(1) = ARG(2) + 1;
        *B(ARG(0) + 5) = (uint8_t)ARG(1);
        return;
    }
    ARG(2) = (uint32_t)S16(ARG(0) + 82);
    ARG(3) = ARG(2) & 1;
    ARG(1) = ARG(3) != 0 ? ARG(1) - 1 : ARG(1) + 1;
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    ARG(1) = ARG(2) + 1;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
}



void f_08821044(Cpu *c);
void f_08821330(Cpu *c);
void f_089D8C40(Cpu *c);

static void frame_out_tails451(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails451(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): its facing (+11): when its +373 is set, 1 once its x (+18) is more than 0xC0 past what
 * 0x08821330 answers, else 0; otherwise by its buttons +362 (bit 1 set: 1, bit 0 alone: 0, none: kept)
 * (0x20 frame). */
SFA_FUNC(089874E0, face_by_373_or_362) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 373);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (ARG(1) != 0) {
        ARG(0) = c->r[16]; f_08821330(c);
        *B(c->r[16] + 11) = 0;
        ARG(0) = (uint32_t)S16(c->r[2] + 18);
        ARG(1) = (uint32_t)S16(c->r[16] + 18);
        ARG(0) += 0xC0;
        ARG(0) = (int32_t)ARG(0) < (int32_t)ARG(1);
        int past = ARG(0) != 0;
        ARG(0) = 1;
        if (past) *B(c->r[16] + 11) = 1;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        ARG(1) = ARG(0) & 3;
        ARG(0) &= 2;
        if (ARG(1) != 0) {
            *B(c->r[16] + 11) = 0;
            if (ARG(0) != 0) { ARG(0) = 1; *B(c->r[16] + 11) = 1; }
        }
    }
    frame_s0_out_tails451(c);
}

/* (obj): when its +77 is set, +77 cleared and its count at +82 one down; at zero, +5 one up, its child's
 * (+88) step (+4) = 2, +88 cleared and 0x089D8C40 (obj, +116 + 1) (0x20 frame). */
SFA_FUNC(089D79E4, if_77_count_82_drop_child_8c40) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) {
        ARG(1) = (uint32_t)S16(ARG(0) + 82);
        *B(ARG(0) + 77) = 0;
        ARG(1) -= 1;
        ARG(2) = ARG(1) << 16;
        *H(ARG(0) + 82) = (uint16_t)ARG(1);
        ARG(1) = (uint32_t)((int32_t)ARG(2) >> 16);
        if (ARG(1) == 0) {
            ARG(1) = *B(ARG(0) + 5) + 1u;
            ARG(2) = *W(ARG(0) + 88);
            *B(ARG(0) + 5) = (uint8_t)ARG(1);
            ARG(1) = 2;
            *B(ARG(2) + 4) = 2;
            ARG(1) = *B(ARG(0) + 116);
            *W(ARG(0) + 88) = 0;
            ARG(1) = (ARG(1) + 1) & 0xFFFF;
            f_089D8C40(c);
        }
    }
    frame_out_tails451(c);
}

/* (obj): 0x08821044; once y (+22) is above its floor (+132), +5 one up, y set to the floor, +100 = +32
 * << 7 and 0x089D8C40 (obj, its +137) (0x20 frame). */
SFA_FUNC(089D7D18, f1044_to_floor_8c40_137) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08821044(c);
    ARG(1) = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(0);
    if (ARG(1) != 0) {
        ARG(1) = *B(c->r[16] + 5) + 1u;
        ARG(2) = (uint32_t)S16(c->r[16] + 32);
        ARG(3) = (uint32_t)S8(c->r[16] + 137);
        *B(c->r[16] + 5) = (uint8_t)ARG(1);
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = ARG(2) << 7;
        ARG(1) = ARG(3) << 24;
        *W(c->r[16] + 100) = ARG(0);
        ARG(1) = (uint32_t)((int32_t)ARG(1) >> 24) & 0xFFFF;
        ARG(0) = c->r[16]; f_089D8C40(c);
    }
    frame_s0_out_tails451(c);
}



void f_08821044(Cpu *c);
void f_089D8C40(Cpu *c);

static void frame_s0_out_tails453(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x08821044; once y (+22) is above its floor (+132), +5 one up, y set to the floor, all four
 * speeds cleared and 0x089D8C40 (obj, its +138) (0x20 frame). */
SFA_FUNC(089D7D84, f1044_to_floor_stop_8c40_138) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08821044(c);
    ARG(1) = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(0);
    if (ARG(1) != 0) {
        ARG(1) = *B(c->r[16] + 5) + 1u;
        ARG(2) = (uint32_t)S8(c->r[16] + 138);
        *B(c->r[16] + 5) = (uint8_t)ARG(1);
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *W(c->r[16] + 108) = 0;
        *W(c->r[16] + 100) = 0;
        ARG(0) = ARG(2) << 24;
        *W(c->r[16] + 104) = 0;
        ARG(1) = (uint32_t)((int32_t)ARG(0) >> 24);
        *W(c->r[16] + 96) = 0;
        ARG(1) &= 0xFFFF;
        ARG(0) = c->r[16]; f_089D8C40(c);
    }
    frame_s0_out_tails453(c);
}



void f_08821044(Cpu *c);
void f_08821AA8(Cpu *c);
void f_089D8C40(Cpu *c);

static void tail_s0_s1_tails454(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): its child (+88) 0x08821044 and 0x08821AA8; once the child's y (+22) is above this object's
 * floor (+132), +5 one up, +135 cleared, the child set on the floor and 0x089D8C40 (child, 6 + +80)
 * (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089D87D4, child_1044_to_floor_8c40) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[17]; f_08821044(c);
    ARG(0) = c->r[17]; f_08821AA8(c);
    ARG(1) = (uint32_t)S16(c->r[17] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(0);
    if (ARG(1) != 0) {
        ARG(1) = *B(c->r[16] + 5);
        *B(c->r[16] + 135) = 0;
        ARG(1) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(1);
        *H(c->r[17] + 22) = (uint16_t)ARG(0);
        ARG(1) = (uint32_t)S8(c->r[16] + 80);
        ARG(0) = c->r[17];
        ARG(1) = (ARG(1) + 6) & 0xFFFF; f_089D8C40(c);
    }
    tail_s0_s1_tails454(c);
}



void f_08821044(Cpu *c);
void f_08821AA8(Cpu *c);
void f_08822EAC(Cpu *c);
void f_08861848(Cpu *c);
void f_089D8C40(Cpu *c);

static void frame_s0_out_tails456(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): its side's bit (1 << +337) set in the byte at 0x092E1233 when bit 7 of its +75 is set;
 * when its +77 is set, +77 cleared and a new hidden object 0x08822EAC (0x3A, k) it owns; then
 * 0x08861848 (0x20 frame). Two copies. */
static void mark_side_spawn_3a_at(Cpu *c, uint32_t k, const uint32_t *b) {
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
        c->r[5] = k; c->r[31] = b[0]; f_08822EAC(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            *B(ARG(0) + 1) = 0;
            *W(ARG(0) + 88) = c->r[16];
        }
    }
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_08861848(c);
    frame_s0_out_tails456(c);
}

/* (obj): 0x08821044 and 0x08821AA8; once y (+22) reaches its floor (+132) + 0x50, +5 one up,
 * 0x089D8C40 (obj, 3 + +80) and its speeds set (+96 0x40000, +100 and +104 0, +108 -0x8000) (0x20
 * frame). */
SFA_FUNC(089D8758, f1044_aa8_past_floor_8c40) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08821044(c);
    ARG(0) = c->r[16]; f_08821AA8(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    ARG(1) = (uint32_t)S16(c->r[16] + 22);
    ARG(0) += 0x50;
    ARG(0) = (int32_t)ARG(1) < (int32_t)ARG(0);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5);
        ARG(1) = (uint32_t)S8(c->r[16] + 80);
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(1) = (ARG(1) + 3) & 0xFFFF;
        ARG(0) = c->r[16]; f_089D8C40(c);
        ARG(0) = 0x40000;
        *W(c->r[16] + 96) = 0x40000;
        *W(c->r[16] + 100) = 0;
        ARG(0) = 0xFFFF8000u;
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 108) = 0xFFFF8000u;
    }
    frame_s0_out_tails456(c);
}

SFA_FUNC(0890CE24, mark_side_spawn_3a_6) {
    static const uint32_t b[2] = { 0x0890CE78u, 0x0890CE94u };
    mark_side_spawn_3a_at(c, 6, b);
}

SFA_FUNC(0890D06C, mark_side_spawn_3a_8) {
    static const uint32_t b[2] = { 0x0890D0C0u, 0x0890D0DCu };
    mark_side_spawn_3a_at(c, 8, b);
}



void f_08821044(Cpu *c);
void f_088B53F4(Cpu *c);
void f_088B544C(Cpu *c);
void f_089D8C40(Cpu *c);

static void frame_s0_out_tails457(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails457(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): 0x08821044; +100 = 0x2000 and +108 = -0x200 while +100 is no more than 0x2000; then once +100
 * is below zero, +5 one up, +96 cleared, +108 = -0x2000 and 0x089D8C40 (obj, its +137) (0x20 frame). */
SFA_FUNC(089D7F24, f1044_rise_then_8c40_137) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08821044(c);
    ARG(0) = *W(c->r[16] + 100);
    ARG(0) = (int32_t)ARG(0) < 8193;
    int high = ARG(0) == 0;
    ARG(0) = 0x2000;
    if (!high) {
        ARG(1) = 0xFFFFFE00u;
        *W(c->r[16] + 100) = 0x2000;
        *W(c->r[16] + 108) = 0xFFFFFE00u;
    }
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 5);
        ARG(1) = (uint32_t)S8(c->r[16] + 137);
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = 0xFFFFE000u;
        *W(c->r[16] + 96) = 0;
        *W(c->r[16] + 108) = 0xFFFFE000u;
        ARG(1) &= 0xFFFF;
        ARG(0) = c->r[16]; f_089D8C40(c);
    }
    frame_s0_out_tails457(c);
}

/* (obj): when bit 7 of its +75 is set and its +135 is clear, 0x089D8C40 (obj, its +120), +135 = -1 and
 * x (+18) its owner's (+88) +112; then once the owner's +135 is clear, its +135 cleared and +5 one up
 * (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089D8AD0, by_75_8c40_120_follow_owner_135) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 88);
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)ARG(1) < 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 135);
        if (ARG(0) == 0) {
            ARG(1) = *B(c->r[16] + 120);
            ARG(0) = c->r[16]; f_089D8C40(c);
            ARG(0) = 0xFFFFFFFFu;
            *B(c->r[16] + 135) = 0xFF;
            ARG(0) = (uint32_t)S16(c->r[17] + 112);
            *H(c->r[16] + 18) = (uint16_t)ARG(0);
        }
    }
    ARG(0) = (uint32_t)S8(c->r[17] + 135);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5);
        *B(c->r[16] + 135) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
    tail_s0_s1_tails457(c);
}

/* (obj): step (+4) one up and its picture set (+148 cleared, +86 = 10, +9 = 3, +38 and +11..+15
 * cleared, +24 = 7), 0x088B53F4 and 0x088B544C, then +82, +34 and +32 cleared (0x20 frame). */
SFA_FUNC(088B4948, set_picture_a_53f4_544c_clear) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4) + 1u;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = 0xA;
    *W(c->r[16] + 148) = 0;
    ARG(2) = 3;
    *H(c->r[16] + 86) = 0xA;
    ARG(1) = 0;
    *B(c->r[16] + 9) = 3;
    *H(c->r[16] + 38) = 0;
    for (int k = 15; k >= 12; k--) *B(c->r[16] + k) = 0;
    ARG(0) = 7;
    *B(c->r[16] + 11) = 0;
    *H(c->r[16] + 24) = 7;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_088B53F4(c);
    ARG(0) = c->r[16]; f_088B544C(c);
    *H(c->r[16] + 82) = 0;
    *H(c->r[16] + 34) = 0;
    *H(c->r[16] + 32) = 0;
    frame_s0_out_tails457(c);
}



void f_08821AA8(Cpu *c);
void f_089D8C40(Cpu *c);

static void frame_s0_out_tails458(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x08821AA8; then when bit 7 of its +75 is set, +5 one up, its floor (+132) its y (+22), +139,
 * +121, +127 cleared, 0x089D8C40 (obj, 2 + +80) and its speeds set (+96 0, +100 0x78000, +104 0, +108
 * -0x5000) (0x20 frame). */
SFA_FUNC(089D86D8, aa8_by_75_8c40_leap) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08821AA8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 5);
        ARG(1) = (uint32_t)S16(c->r[16] + 22);
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[16] + 80);
        *H(c->r[16] + 132) = (uint16_t)ARG(1);
        *B(c->r[16] + 139) = 0;
        *B(c->r[16] + 121) = 0;
        ARG(1) = ARG(0) + 2;
        *B(c->r[16] + 127) = 0;
        ARG(1) &= 0xFFFF;
        ARG(0) = c->r[16]; f_089D8C40(c);
        ARG(0) = 0x80000;
        *W(c->r[16] + 96) = 0;
        ARG(0) = 0x78000;
        *W(c->r[16] + 100) = 0x78000;
        ARG(0) = 0xFFFFB000u;
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 108) = 0xFFFFB000u;
    }
    frame_s0_out_tails458(c);
}



void f_08821AA8(Cpu *c);
void f_089D8C40(Cpu *c);

static void tail_s0_s1_tails459(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): while bit 0 of its +78 is set and it moves (+96 or +104 set), x (+18) steps toward +112 (by the
 * sign of +96); v0 = 0 until it gets there, then x = +112 and the bit cleared (also when it does not
 * move); v0 = 1 (leaf). */
SFA_FUNC(089CF024, move_x_to_112_bit78) {
    c->r[8] = (uint32_t)S8(ARG(0) + 78);
    ARG(1) = c->r[8] & 1;
    if (ARG(1) == 0) { c->r[2] = 1; return; }
    ARG(1) = *W(ARG(0) + 96);
    ARG(2) = *W(ARG(0) + 104);
    ARG(2) = ARG(1) | ARG(2);
    if (ARG(2) != 0) {
        ARG(3) = (uint32_t)S16(ARG(0) + 18);
        ARG(2) = (uint32_t)S16(ARG(0) + 112);
        c->r[9] = ARG(1);
        ARG(1) = ARG(2);
        if ((int32_t)c->r[9] < 0) {
            ARG(1) = 0 - ARG(3);
            ARG(3) = ARG(1) << 16;
            ARG(1) = 0 - ARG(2);
            ARG(1) <<= 16;
            ARG(3) = (uint32_t)((int32_t)ARG(3) >> 16);
            ARG(1) = (uint32_t)((int32_t)ARG(1) >> 16);
        }
        ARG(1) = (int32_t)ARG(3) < (int32_t)ARG(1);
        if (ARG(1) != 0) { c->r[2] = 0; return; }
        *H(ARG(0) + 18) = (uint16_t)ARG(2);
    }
    ARG(1) = 0xFFFFFFFEu;
    ARG(1) = c->r[8] & ARG(1);
    *B(ARG(0) + 78) = (uint8_t)ARG(1);
    c->r[2] = 1;
}

/* (obj, rec): 0x08821AA8; once the rec's +2 reaches the obj's +120, +5 one up, its floor (+132) its y
 * (+22), +140 the rec's +2 and 0x089D8C40 (obj, +80) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089D85F0, aa8_by_120_floor_8c40_80) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(1);
    f_08821AA8(c);
    ARG(0) = *B(c->r[17] + 120) & 0xFF;
    ARG(1) = (uint32_t)S16(c->r[16] + 2);
    ARG(0) <<= 16;
    ARG(0) = (uint32_t)((int32_t)ARG(0) >> 16);
    ARG(0) = (int32_t)ARG(1) < (int32_t)ARG(0);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[17] + 5);
        ARG(1) = (uint32_t)S16(c->r[17] + 22);
        ARG(0) += 1;
        *B(c->r[17] + 5) = (uint8_t)ARG(0);
        *H(c->r[17] + 132) = (uint16_t)ARG(1);
        ARG(0) = (uint32_t)S8(c->r[17] + 80);
        ARG(1) = (uint32_t)S16(c->r[16] + 2);
        ARG(0) <<= 24;
        *B(c->r[17] + 140) = (uint8_t)ARG(1);
        ARG(1) = (uint32_t)((int32_t)ARG(0) >> 24) & 0xFFFF;
        ARG(0) = c->r[17]; f_089D8C40(c);
    }
    tail_s0_s1_tails459(c);
}



void f_088215C4(Cpu *c);
void f_0882196C(Cpu *c);
void f_08821AA8(Cpu *c);

static void frame_s0_out_tails461(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails461(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj, rec): once the rec's +2 reaches the obj's +119, +4 = 2; before that 0x088215C4, 0x08821AA8 and,
 * for its first four steps (+5), the handler for it at 0x08AB68F0 called with (obj, rec) (s0, s1 kept,
 * 0x20 frame). */
SFA_FUNC(089D7DF4, by_119_15c4_1aa8_handler_68f0) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 119) & 0xFF;
    ARG(3) = (uint32_t)S16(ARG(1) + 2);
    ARG(2) <<= 16;
    ARG(2) = (uint32_t)((int32_t)ARG(2) >> 16);
    *W(c->r[29] + 20) = c->r[17];
    ARG(2) = (int32_t)ARG(3) < (int32_t)ARG(2);
    c->r[17] = ARG(0);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(1);
    if (ARG(2) == 0) {
        ARG(0) = 2;
        *B(c->r[17] + 4) = 2;
        tail_s0_s1_tails461(c);
        return;
    }
    ARG(0) = c->r[17]; f_088215C4(c);
    ARG(0) = c->r[17]; f_08821AA8(c);
    ARG(0) = *B(c->r[17] + 5);
    ARG(1) = (int32_t)ARG(0) < 4;
    int low = ARG(1) != 0;
    ARG(1) = 0x08AB0000u;
    if (low) {
        ARG(0) <<= 2;
        ARG(1) += 0x68F0;
        ARG(0) += ARG(1);
        ARG(2) = *W(ARG(0));
        ARG(0) = c->r[17];
        ARG(1) = c->r[16]; rt_call_indirect(c, ARG(2));
    }
    tail_s0_s1_tails461(c);
}

/* (a, b): who gets +824 (1, the other 0): outside modes 4 and 5 (the byte at 0x092E1277) a; else b when
 * bit a's +337 of the half at 0x08E7591A is set; else a when bit 0 of b's +424 is set, b when bit 0 of
 * a's +424 is, and otherwise a with the byte at 0x08E759D5 = 0x80 (leaf). */
SFA_FUNC(088A1790, pick_824_by_mode_424) {
    ARG(2) = 0x092E0000u;
    ARG(3) = ARG(2) + 0x1228;
    ARG(3) = (uint32_t)S8(ARG(3) + 79);
    c->r[8] = 4;
    int mode = ARG(3) == c->r[8];
    ARG(2) = 1;
    if (!mode) {
        c->r[8] = 5;
        if (ARG(3) != c->r[8]) { *W(ARG(0) + 824) = 1; return; }
    }
    ARG(3) = 0x08E75910u;
    c->r[8] = (uint32_t)S8(ARG(0) + 337);
    c->r[9] = *H(ARG(3) + 10);
    c->r[8] = ARG(2) << (c->r[8] & 31);
    c->r[8] = c->r[9] & c->r[8];
    if (c->r[8] != 0) { *W(ARG(1) + 824) = 1; *W(ARG(0) + 824) = 0; return; }
    c->r[8] = (uint32_t)S16(ARG(1) + 424) & 1;
    if (c->r[8] != 0) { *W(ARG(1) + 824) = 0; *W(ARG(0) + 824) = 1; return; }
    c->r[8] = (uint32_t)S16(ARG(0) + 424) & 1;
    int set = c->r[8] != 0;
    if (set) { *W(ARG(1) + 824) = 1; *W(ARG(0) + 824) = 0; return; }
    *B(ARG(3) + 197) = 0x80;
    *W(ARG(1) + 824) = 0;
    *W(ARG(0) + 824) = 1;
}

/* The end of a routine with s0 kept in a 0x20 frame (s0 an obj, a0 a kind, a2 a rec): kinds below 3,
 * when the rec's +2 is 1, +1 = 1, 0x0882196C (obj, the script word at 0x08A3C8C0) and placed at (0xB0,
 * 0x71); kind 3, when the rec's +1 is 1, the same with 0x08A3C8BC and (0xA8, 0x71). */
SFA_FUNC(088CF490, tail_place_by_kind_rec) {
    ARG(1) = (int32_t)ARG(0) < 3;
    int low = ARG(1) != 0;
    ARG(0) = (int32_t)ARG(0) < 4;
    if (low) {
        ARG(0) = (uint32_t)S8(ARG(2) + 2);
        ARG(1) = 1;
        int other = ARG(0) != ARG(1);
        ARG(0) = 1;
        if (!other) {
            *B(c->r[16] + 1) = 1;
            ARG(0) = 0x08A3C87Cu;
            ARG(1) = *W(ARG(0) + 68);
            ARG(0) = c->r[16]; f_0882196C(c);
            ARG(0) = 0xB0;
            ARG(1) = 0x71;
            *H(c->r[16] + 18) = 0xB0;
            *H(c->r[16] + 22) = 0x71;
        }
    } else if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(ARG(2) + 1);
        ARG(1) = 1;
        int other = ARG(0) != ARG(1);
        ARG(0) = 1;
        if (!other) {
            *B(c->r[16] + 1) = 1;
            ARG(0) = 0x08A3C87Cu;
            ARG(1) = *W(ARG(0) + 64);
            ARG(0) = c->r[16]; f_0882196C(c);
            ARG(0) = 0xA8;
            ARG(1) = 0x71;
            *H(c->r[16] + 18) = 0xA8;
            *H(c->r[16] + 22) = 0x71;
        }
    }
    frame_s0_out_tails461(c);
}



void f_088215C4(Cpu *c);
void f_08821AA8(Cpu *c);
void f_08822EAC(Cpu *c);
void f_08861848(Cpu *c);
void f_0887684C(Cpu *c);
void f_08876998(Cpu *c);

static void frame_s0_out_tails462(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails462(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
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
        tail_s0_s1_tails462(c);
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
    tail_s0_s1_tails462(c);
}

/* (obj): +4 one up, +9 cleared, +344 = -1, +24 its owner's (+88), its scripts set (+352 0x08A8AB6C, +356
 * 0x08A8AB70, +128 0x08A8B678, +200 0x08A8B640), 0x08876998, +73 and +112 cleared and 0x0887684C (obj,
 * 0) (s0 kept, 0x20 frame). */
SFA_FUNC(0896A568, start_scripts_6998_684c_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    ARG(1) = *W(c->r[16] + 88);
    ARG(0) += 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = 0xFFFFFFFFu;
    *B(c->r[16] + 9) = 0;
    *B(c->r[16] + 344) = 0xFF;
    ARG(0) = *H(ARG(1) + 24);
    ARG(1) = 0x08A90000u;
    *H(c->r[16] + 24) = (uint16_t)ARG(0);
    *W(c->r[16] + 352) = 0x08A8AB6Cu;
    *W(c->r[16] + 356) = 0x08A8AB70u;
    *W(c->r[16] + 128) = 0x08A8B678u;
    ARG(0) = 0x08A8B640u;
    *W(c->r[16] + 200) = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_08876998(c);
    *B(c->r[16] + 73) = 0;
    *H(c->r[16] + 112) = 0;
    ARG(0) = c->r[16];
    ARG(1) = 0; f_0887684C(c);
    frame_s0_out_tails462(c);
}

SFA_FUNC(089D783C, by_119_1aa8_handler_68cc_15c4) {
    static const uint32_t b[3] = { 0x089D7878u, 0x089D78A4u, 0x089D78ACu };
    by_119_two_calls_handler_at(c, f_08821AA8, f_088215C4, 0x68CC, b);
}

SFA_FUNC(089D8000, by_119_15c4_handler_6900_1aa8) {
    static const uint32_t b[3] = { 0x089D803Cu, 0x089D8068u, 0x089D8070u };
    by_119_two_calls_handler_at(c, f_088215C4, f_08821AA8, 0x6900, b);
}

/* (fighter): bit +337 set in the byte at 0x092E1233 when bit 7 of its +75 is set; a pending +77 cleared
 * with new objects 0x08822EAC (0x3A, 0) and (0x3A, 1) owned by it (+88, +1 cleared); then 0x08861848 (s0
 * kept, 0x20 frame). */
SFA_FUNC(0890CEA4, by_75_mark_if_77_spawn_3a_pair) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)ARG(1) < 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 337);
        ARG(1) = 1;
        ARG(0) = ARG(1) << (ARG(0) & 31);
        ARG(1) = 0x092E1228u;
        ARG(2) = (uint32_t)S8(ARG(1) + 11);
        ARG(0) = ARG(2) | ARG(0);
        *B(ARG(1) + 11) = (uint8_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = 0x3A;
        ARG(1) = 0; f_08822EAC(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            *B(ARG(0) + 1) = 0;
            *W(ARG(0) + 88) = c->r[16];
            ARG(0) = 0x3A;
            ARG(1) = 1; f_08822EAC(c);
            ARG(0) = c->r[2];
            if (ARG(0) != 0) {
                *B(ARG(0) + 1) = 0;
                *W(ARG(0) + 88) = c->r[16];
            }
        }
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails462(c);
}



void f_088215C4(Cpu *c);
void f_08821AA8(Cpu *c);

static void tail_s0_s1_tails464(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj, timer): step 2 (+4) once the timer's count (+2) reaches the obj's +119; before that 0x088215C4,
 * the handler for its +5 (below 4) at 0x08AB68E0 called with (obj, timer), and 0x08821AA8 from +5 = 2
 * (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089D7BB0, by_count_119_15c4_handler_68e0) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 119);
    ARG(3) = (uint32_t)S16(ARG(1) + 2);
    ARG(2) = (uint32_t)((int32_t)((ARG(2) & 0xFF) << 16) >> 16);
    *W(c->r[29] + 20) = c->r[17];
    ARG(2) = (int32_t)ARG(3) < (int32_t)ARG(2);
    c->r[17] = ARG(0);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(1);
    if (ARG(2) == 0) {
        ARG(0) = 2;
        *B(c->r[17] + 4) = 2;
        tail_s0_s1_tails464(c);
        return;
    }
    ARG(0) = c->r[17]; f_088215C4(c);
    ARG(0) = *B(c->r[17] + 5);
    ARG(1) = (int32_t)ARG(0) < 4;
    int in = ARG(1) != 0;
    ARG(1) = 0x08AB0000u;
    if (in) {
        ARG(0) <<= 2;
        ARG(1) += 0x68E0;
        ARG(0) += ARG(1);
        ARG(2) = *W(ARG(0));
        ARG(0) = c->r[17];
        ARG(1) = c->r[16]; rt_call_indirect(c, ARG(2));
        ARG(0) = *B(c->r[17] + 5);
    }
    ARG(0) = (int32_t)ARG(0) < 2;
    if (ARG(0) == 0) { ARG(0) = c->r[17]; f_08821AA8(c); }
    tail_s0_s1_tails464(c);
}



void f_08822EAC(Cpu *c);
void f_08861848(Cpu *c);

/* The tail of a fighter's input check (s0 the fighter): the first of four moves that 0x08867708 finds
 * (fighter, its input slot, kind) and whose own check answers; then a fifth check after 0x0886A264 and
 * a sixth after 0x0886A2D8; then the caller's s0 and ra back and its 0x20 frame gone. Two copies. */
typedef struct {
    uint32_t off[4], kind[4];
    void (*try_[6])(Cpu *);
    uint32_t ra[12];
} InputTail;

static void frame_s0_out_tails466(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +82 one down and as it reaches zero the round's byte at 0x092E1233 gets the bit for its
 * +337; when its +77 is set, +77 cleared and two objects 0x08822EAC (kind, 2) and (kind, 3) owned by it
 * (+88) with +1 cleared; then 0x08861848 (s0 kept, 0x20 frame). Two copies. */
static void count_82_flag_spawn_pair_at(Cpu *c, uint32_t kind, const uint32_t *b) {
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
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = kind;
        c->r[5] = 2; c->r[31] = b[0]; f_08822EAC(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            *B(ARG(0) + 1) = 0;
            *W(ARG(0) + 88) = c->r[16];
            ARG(0) = kind;
            c->r[5] = 3; c->r[31] = b[1]; f_08822EAC(c);
            ARG(0) = c->r[2];
            if (ARG(0) != 0) {
                *B(ARG(0) + 1) = 0;
                *W(ARG(0) + 88) = c->r[16];
            }
        }
    }
    ARG(0) = c->r[16]; c->r[31] = b[2]; f_08861848(c);
    frame_s0_out_tails466(c);
}

SFA_FUNC(0890CFB4, count_82_flag_spawn_3a_pair) {
    static const uint32_t b[3] = { 0x0890D020u, 0x0890D040u, 0x0890D05Cu };
    count_82_flag_spawn_pair_at(c, 0x3A, b);
}


void f_088215C4(Cpu *c);

static void tail_s0_s1_tails468(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj, timer): step 2 (+4) once the timer's count (+2) reaches its +119; before that 0x088215C4, then
 * (unless a delay +127 is counting down at +5 set) +82 one up and the handler for its +5 at 0x08AB6914
 * called with (obj, timer) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089D8368, by_count_119_15c4_delay_handler_6914) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 119);
    ARG(2) &= 0xFF;
    ARG(3) = (uint32_t)S16(ARG(1) + 2);
    ARG(2) = (uint32_t)((int32_t)(ARG(2) << 16) >> 16);
    *W(c->r[29] + 20) = c->r[17];
    ARG(2) = (int32_t)ARG(3) < (int32_t)ARG(2);
    c->r[17] = ARG(0);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(1);
    if (ARG(2) == 0) {
        ARG(0) = 2;
        *B(c->r[17] + 4) = 2;
        tail_s0_s1_tails468(c);
        return;
    }
    ARG(0) = c->r[17]; f_088215C4(c);
    ARG(1) = *B(c->r[17] + 5);
    if (ARG(1) != 0) {
        ARG(0) = (uint32_t)S8(c->r[17] + 127);
        int counting = ARG(0) != 0;
        ARG(0) -= 1;
        if (counting) { *B(c->r[17] + 127) = (uint8_t)ARG(0); tail_s0_s1_tails468(c); return; }
    }
    ARG(0) = (uint32_t)S16(c->r[17] + 82);
    ARG(1) <<= 2;
    ARG(0) += 1;
    *H(c->r[17] + 82) = (uint16_t)ARG(0);
    ARG(0) = 0x08AB6914u;
    ARG(0) = ARG(1) + ARG(0);
    ARG(2) = *W(ARG(0));
    ARG(0) = c->r[17];
    ARG(1) = c->r[16]; rt_call_indirect(c, ARG(2));
    tail_s0_s1_tails468(c);
}



void f_088215C4(Cpu *c);
void f_089D8C40(Cpu *c);

static void frame_out_tails470(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (obj, table holder): r2 = 1 when the owner's (+88) +121 is set and new to +123, which takes it; then
 * by the +13 kind of that row (32 bytes) of the holder's +300 table: 0x22 pops it up (speed 0, up 0x3C000
 * with -0x1E00 pull) with +137, 0x10 uses +80 and else +136, for 0x089D8C40 (obj, that), with +127 the
 * owner's; else r2 = 0 (0x20 frame). */
SFA_FUNC(089D89A4, take_owner_121_kind) {
    c->r[29] -= 0x20;
    ARG(2) = *W(ARG(0) + 88);
    ARG(3) = (uint32_t)S8(ARG(2) + 121);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(3) == 0) { c->r[2] = 0; frame_out_tails470(c); return; }
    c->r[8] = (uint32_t)S8(ARG(0) + 123);
    if (ARG(3) == c->r[8]) { c->r[2] = 0; frame_out_tails470(c); return; }
    *B(ARG(0) + 123) = (uint8_t)ARG(3);
    ARG(3) = (uint32_t)S8(ARG(0) + 123) << 5;
    ARG(1) = *B(*W(ARG(1) + 300) + ARG(3) + 13) & 0xFF;
    ARG(3) = 0x22;
    int pop = ARG(1) == ARG(3);
    ARG(3) = 0x10;
    if (pop) {
        ARG(1) = (uint32_t)S8(ARG(0) + 137);
        *W(ARG(0) + 96) = 0;
        *W(ARG(0) + 100) = 0x3C000;
        *W(ARG(0) + 104) = 0;
        ARG(3) = 0xFFFFE200u;
        *W(ARG(0) + 108) = 0xFFFFE200u;
        ARG(1) &= 0xFFFF;
    } else if (ARG(1) == ARG(3)) {
        ARG(1) = (uint32_t)S8(ARG(0) + 80) & 0xFFFF;
    } else {
        ARG(1) = (uint32_t)S8(ARG(0) + 136) & 0xFFFF;
    }
    ARG(2) = (uint32_t)S8(ARG(2) + 127);
    *B(ARG(0) + 127) = (uint8_t)ARG(2);
    f_089D8C40(c);
    c->r[2] = 1;
    frame_out_tails470(c);
}

/* (obj): at its first step (+6) the wait +0x52 runs out and +6 goes one up with the round's (0x092E1228)
 * +44 = 2; then with +76 and +83 of the round clear +44 = 4 and +4 one up, else (with +83 set) +82 =
 * 0x3C, +7 = 0xF and +79 = 5 and it stops there; 0x088215C4 otherwise. Later +82 counts down and below
 * zero the round's +44 = 4 and +4 one up (0x20 frame). */
SFA_FUNC(088559D0, round_wait_52_then_44) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 6);
    ARG(1) = 0x092E1228u;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) != 0) {
        ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1;
        ARG(3) = ARG(2) << 16;
        *H(ARG(0) + 82) = (uint16_t)ARG(2);
        ARG(2) = (uint32_t)((int32_t)ARG(3) >> 16);
        int left = (int32_t)ARG(2) >= 0;
        ARG(2) = 4;
        if (!left) {
            *B(ARG(1) + 44) = 4;
            ARG(1) = *B(ARG(0) + 4) + 1;
            *B(ARG(0) + 4) = (uint8_t)ARG(1);
        }
        frame_out_tails470(c);
        return;
    }
    ARG(2) = ARG(0) + 0x52;
    ARG(3) = (uint32_t)S16(ARG(2));
    c->r[8] = ARG(3) - 1;
    *H(ARG(2)) = (uint16_t)c->r[8];
    if (ARG(3) == 0) {
        *B(ARG(0) + 6) = (uint8_t)(*B(ARG(0) + 6) + 1);
        ARG(3) = 2;
        ARG(2) = (uint32_t)S8(ARG(1) + 76);
        *B(ARG(1) + 44) = 2;
        if (ARG(2) == 0) {
            ARG(2) = (uint32_t)S8(ARG(1) + 83);
            if (ARG(2) != 0) {
                ARG(1) = 0x3C;
                ARG(2) = 0xF;
                *H(ARG(0) + 82) = 0x3C;
                ARG(1) = 5;
                *B(ARG(0) + 7) = 0xF;
                *B(ARG(0) + 79) = 5;
                frame_out_tails470(c);
                return;
            }
        }
        ARG(2) = 4;
        *B(ARG(1) + 44) = 4;
        ARG(1) = *B(ARG(0) + 4) + 1;
        *B(ARG(0) + 4) = (uint8_t)ARG(1);
    }
    f_088215C4(c);
    frame_out_tails470(c);
}



void f_08822EAC(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886AE04(Cpu *c);
void f_0886B144(Cpu *c);
void f_089E0324(Cpu *c);

static void frame_s0_out_tails472(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): at step 0 +7 = 1 and the special 0x0886AE04 (fighter, 0x2F, or 0x40 with +193 set), with
 * +7 = 2 and the move 6 (5 with +193 set) when it holds, else the move 3; at steps 1 and 3 0x0886469C when
 * 0x08862004 holds, else 0x08861848; at step 2 with +77 set +7 = 3 and 0x0886B144 (fighter, 0x2F or 0x40),
 * then 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(08987728, special_2f_40_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = 1;
    if (ARG(0) == 0) {
        *B(c->r[16] + 7) = 1;
        ARG(1) = S8(c->r[16] + 193) != 0 ? 0x40 : 0x2F;
        ARG(0) = c->r[16]; f_0886AE04(c);
        int ok = c->r[2] != 0;
        ARG(0) = c->r[16];
        if (ok) {
            *B(c->r[16] + 7) = 2;
            ARG(1) = S8(c->r[16] + 193) != 0 ? 5 : 6;
            ARG(0) = c->r[16]; f_088616EC(c);
        } else {
            ARG(1) = 3; f_088616EC(c);
        }
        frame_s0_out_tails472(c);
        return;
    }
    int one = ARG(0) == ARG(1);
    ARG(1) = 3;
    int three = !one && ARG(0) == ARG(1);
    if (!one && !three) ARG(1) = 2;
    else if (three) ARG(1) = 2;
    if (one || three) {
        ARG(0) = c->r[16]; f_08862004(c);
        if (c->r[2] != 0) { ARG(0) = c->r[16]; f_0886469C(c); }
        else { ARG(0) = c->r[16]; f_08861848(c); }
        frame_s0_out_tails472(c);
        return;
    }
    if (ARG(0) != ARG(1)) { frame_s0_out_tails472(c); return; }
    ARG(1) = (uint32_t)S8(c->r[16] + 77);
    ARG(0) += 1;
    if (ARG(1) != 0) {
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(1) = S8(c->r[16] + 193) != 0 ? 0x40 : 0x2F;
        ARG(0) = c->r[16]; f_0886B144(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails472(c);
}

/* (obj): its wait +82 one down; when out 0x089E0324 (6) and a new object 0x08822EAC (0x49, 1) set up at
 * (0xC0, 0x68) heading for (0xC0, 0xF8) with up speed 0x4000, look 3, +116 = 0x68, +13 its +80, +118 and
 * +119, +86 = 0x19, +12 = -1 and the rest cleared; and +5 one up (s0 kept, 0x20 frame). */
SFA_FUNC(089D7AC0, spawn_49_drop) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S16(ARG(0) + 82) - 1;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(0) = (uint32_t)((int32_t)ARG(2) >> 16);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(0) > 0) { frame_s0_out_tails472(c); return; }
    ARG(0) = 6; f_089E0324(c);
    ARG(0) = 0x49;
    ARG(1) = 1; f_08822EAC(c);
    uint32_t o = c->r[2];
    *B(o + 11) = 0;
    *B(o + 116) = 0x68;
    *H(o + 24) = 3;
    *B(o + 9) = 3;
    *B(o + 13) = *B(c->r[16] + 80);
    *B(o + 117) = 0;
    *H(o + 18) = 0xC0;
    *H(o + 22) = 0x68;
    *H(o + 112) = 0xC0;
    *H(o + 114) = 0xF8;
    *W(o + 96) = 0;
    *W(o + 100) = 0x4000;
    *W(o + 104) = 0;
    *W(o + 108) = 0;
    *B(o + 118) = *B(c->r[16] + 118);
    *B(o + 120) = 0;
    *B(o + 119) = *B(c->r[16] + 119);
    *B(o + 80) = 0;
    *B(o + 136) = 0;
    *B(o + 137) = 0;
    *B(o + 138) = 0;
    *B(o + 73) = 0;
    *B(o + 12) = 0xFF;
    *H(o + 86) = 0x19;
    *W(o + 148) = 0;
    *W(o + 88) = 0;
    ARG(1) = 0x19;
    ARG(0) = *B(c->r[16] + 5) + 1;
    *B(c->r[16] + 5) = (uint8_t)ARG(0);
    frame_s0_out_tails472(c);
}



void f_08822EAC(Cpu *c);

static void frame_s0_out_tails473(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): on +76 (cleared) a new object 0x08822EAC (0x4B, 0) it holds (+88) at its position with look 7,
 * +9 = 1, its +11, +120 (+116), +80 (+13), +118, +119, +12, +86 and +148 and the rest cleared; on +77
 * (cleared) +5 one up (s0 kept, 0x20 frame). */
SFA_FUNC(089D8130, spawn_4b_held) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (ARG(1) != 0) {
        *B(c->r[16] + 76) = 0;
        ARG(0) = 0x4B;
        ARG(1) = 0; f_08822EAC(c);
        uint32_t o = c->r[2];
        *B(o + 11) = *B(c->r[16] + 11);
        ARG(1) = 7;
        *B(o + 116) = *B(c->r[16] + 120);
        ARG(2) = 1;
        *H(o + 24) = 7;
        *B(o + 9) = 1;
        ARG(0) = (uint32_t)S8(c->r[16] + 80);
        *B(o + 117) = 0;
        *B(o + 13) = (uint8_t)ARG(0);
        *W(o + 16) = *W(c->r[16] + 16);
        *H(o + 112) = 0;
        *W(o + 20) = *W(c->r[16] + 20);
        *H(o + 114) = 0;
        *W(o + 96) = 0;
        *W(o + 100) = 0;
        *W(o + 104) = 0;
        *W(o + 108) = 0;
        *B(o + 118) = *B(c->r[16] + 118);
        *B(o + 120) = 0;
        *B(o + 119) = *B(c->r[16] + 119);
        *B(o + 80) = 0;
        *B(o + 136) = 0;
        *B(o + 137) = 0;
        *B(o + 138) = 0;
        *B(o + 73) = 0;
        *B(o + 12) = *B(c->r[16] + 12);
        *H(o + 86) = *H(c->r[16] + 86);
        ARG(0) = *W(c->r[16] + 148);
        *W(o + 88) = 0;
        *W(o + 148) = ARG(0);
        *W(c->r[16] + 88) = o;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 5);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
    frame_s0_out_tails473(c);
}

/* (object): with +76 the next step at +5 and a 0x4B object copied from it (facing, +116 + 2, look 7,
 * +9 set, +137 into +13, the place, no speeds, +118/+119, +73, +12, +86, +148 and +170 set) and kept at
 * +88, with +74 one less. */
SFA_FUNC(089D78EC, spawn_4b_copy) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (ARG(1) != 0) {
        *B(c->r[16] + 5) = (uint8_t)(*B(c->r[16] + 5) + 1);
        ARG(0) = 0x4B; ARG(1) = 0;
        f_08822EAC(c);
        uint32_t o = c->r[2], s = c->r[16];
        *B(o + 11) = *B(s + 11);
        *B(o + 116) = (uint8_t)(*B(s + 116) + 2);
        *H(o + 24) = 7;
        *B(o + 9) = 1;
        *B(o + 117) = 0;
        *B(o + 13) = (uint8_t)S8(s + 137);
        *H(o + 18) = (uint16_t)S16(s + 18);
        *W(o + 108) = 0;
        *H(o + 22) = (uint16_t)S16(s + 22);
        *W(o + 104) = 0;
        *W(o + 100) = 0;
        *W(o + 96) = 0;
        *H(o + 114) = 0;
        *H(o + 112) = 0;
        *B(o + 118) = *B(s + 118);
        *B(o + 120) = 0;
        *B(o + 119) = *B(s + 119);
        *B(o + 80) = 0;
        *B(o + 136) = 0;
        *B(o + 137) = 0;
        *B(o + 138) = 0;
        *B(o + 73) = (uint8_t)S8(s + 73);
        *B(o + 12) = (uint8_t)S8(s + 12);
        *H(o + 86) = *H(s + 86);
        *B(o + 170) = 1;
        *W(o + 148) = *W(s + 148);
        *W(o + 88) = 0;
        ARG(0) = (uint32_t)S8(s + 74);
        *W(s + 88) = o;
        ARG(0) -= 1;
        *B(s + 74) = (uint8_t)ARG(0);
        ARG(1) = 1; ARG(2) = 1;
    }
    frame_s0_out_tails473(c);
}



void f_08822EAC(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);

static void tail_s0_s1_tails475(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* Two copies: (fighter): the round intro by +6: 0 faces +697 and starts 0; 1 moves on unless +28 of 0x092E1228,
 * with 0x08861848; 2 sets 120 at +82 and starts 0x28 (0x29 with +76 of 0x092E1228); 3 makes an object
 * (the given kind, type 5) for a +77 hit (cleared) and runs +82 down, its end setting the bit of +337 in +11 of
 * 0x092E1228, with 0x08861848. */
static void intro_spawn_at(Cpu *c, uint32_t kind, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 6);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 1;
    if (ARG(0) == 0) {
        *B(c->r[16] + 6) = 1;
        *B(c->r[16] + 11) = (uint8_t)S8(c->r[16] + 697);
        ARG(0) = c->r[16]; c->r[5] = 0;
        c->r[31] = b[0]; f_0886163C(c);
    } else if (ARG(0) == c->r[17]) {
        c->r[5] = (uint32_t)S8(0x092E1228u + 28);
        ARG(0) += 1;
        if (c->r[5] == 0) *B(c->r[16] + 6) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = b[1]; f_08861848(c);
    } else if (ARG(0) == 2) {
        *B(c->r[16] + 6) = 3;
        *H(c->r[16] + 82) = 0x78;
        c->r[5] = (uint32_t)S8(0x092E1228u + 76);
        c->r[5] = c->r[5] != 0 ? 0x29 : 0x28;
        ARG(0) = c->r[16]; c->r[31] = b[2]; f_0886163C(c);
    } else if (ARG(0) == 3) {
        if (S8(c->r[16] + 77) != 0) {
            *B(c->r[16] + 77) = 0;
            ARG(0) = kind; c->r[5] = 5;
            c->r[31] = b[3]; f_08822EAC(c);
            if (c->r[2] != 0) {
                *B(c->r[2] + 1) = 0;
                *W(c->r[2] + 88) = c->r[16];
            }
        }
        ARG(0) = (uint32_t)S16(c->r[16] + 82);
        if (ARG(0) != 0) {
            ARG(0) -= 1;
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            if ((int16_t)ARG(0) == 0) {
                c->r[5] = 0x092E1228u;
                ARG(0) = c->r[17] << ((uint32_t)S8(c->r[16] + 337) & 31);
                *B(c->r[5] + 11) = (uint8_t)((uint32_t)S8(c->r[5] + 11) | ARG(0));
            }
        }
        ARG(0) = c->r[16]; c->r[31] = b[4]; f_08861848(c);
    } else {
        c->r[5] = 3;
    }
    tail_s0_s1_tails475(c);
}

/* (fighter): the round intro making 0x3A objects. */
SFA_FUNC(0890D0EC, intro_phases_c) {
    static const uint32_t b[5] = { 0x0890D128u, 0x0890D158u, 0x0890D19Cu, 0x0890D1C8u, 0x0890D21Cu };
    intro_spawn_at(c, 0x3A, b);
}



void f_08821368(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);

/* A CPU fighter's intro (+6 the step; s0 and ra kept at +16, 0x20 frame): 0 faces +697 (action 0);
 * 1 waits for the round (+36 / +28 of 0x092E1228); 2 picks its move (+692 - 1, or rolled with 0x3F ->
 * 4, through pick; a +386 side keeps it under 3, else 5) into +0x334 and its action from act; 3 runs the
 * move's function of fn; 4 counts +82 down and then sets its side's bit in +11 of 0x092E1228; the
 * waits with 0x08861848. ra the six call returns. */
static void cpu_intro_steps(Cpu *c, gaddr pick, gaddr act, gaddr fn, const uint32_t ra[6]) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 6);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1;
    if (ARG(0) == 0) {
        ARG(0) += 1;
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 6) = (uint8_t)ARG(0);
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        ARG(0) = c->r[16]; c->r[5] = 0;
        c->r[31] = ra[0]; f_0886163C(c);
    } else if (ARG(0) == 1) {
        c->r[6] = 2;
        c->r[5] = 0x092E1228u;
        c->r[6] = (uint32_t)S8(c->r[5] + 36);
        if (c->r[6] == 0) {
            c->r[5] = (uint32_t)S8(c->r[5] + 28);
            ARG(0) += 1;
            if (c->r[5] == 0) *B(c->r[16] + 6) = (uint8_t)ARG(0);
        }
        ARG(0) = c->r[16]; c->r[31] = ra[1]; f_08861848(c);
    } else if (ARG(0) == 2) {
        c->r[6] = 3;
        ARG(0) += 1;
        *B(c->r[16] + 6) = (uint8_t)ARG(0);
        c->r[5] = 0x3C;
        ARG(0) = (uint32_t)S8(c->r[16] + 697);
        *H(c->r[16] + 82) = 0x3C;
        c->r[5] = (uint32_t)S8(c->r[16] + 692);
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] - 1;
        c->r[5] = (pick + 0x8000) & 0xFFFF0000u;
        if ((int32_t)ARG(0) < 0) {
            c->r[31] = ra[2]; f_08821368(c);
            ARG(0) = c->r[2] & 0x3F;
            c->r[5] = (pick + 0x8000) & 0xFFFF0000u;
            if (ARG(0) == 0) ARG(0) = 4;
        }
        ARG(0) = (ARG(0) & 0xF) + pick;
        c->r[5] = (uint32_t)S8(c->r[16] + 386);
        ARG(0) = (uint32_t)S8(ARG(0));
        if ((int32_t)c->r[5] < 0) {
            c->r[5] = (int32_t)ARG(0) < 3;
            if (c->r[5] == 0) ARG(0) = 5;
        }
        *B(c->r[16] + 692) = (uint8_t)ARG(0);
        c->r[5] = c->r[16] + 0x334;
        c->r[6] = ARG(0) + ARG(0);
        *H(c->r[5]) = (uint16_t)ARG(0);
        c->r[5] = (uint32_t)S16(c->r[6] + act) & 0xFFFF;
        ARG(0) = c->r[16];
        c->r[31] = ra[3]; f_0886163C(c);
    } else if (ARG(0) == 3) {
        c->r[6] = 4;
        ARG(0) = (uint32_t)S16(c->r[16] + 0x334);
        c->r[5] = *W((ARG(0) << 2) + fn);
        uint32_t t = c->r[5];
        ARG(0) = c->r[16];
        c->r[31] = ra[4]; rt_call_indirect(c, t);
    } else if (ARG(0) == 4) {
        c->r[6] = 4;
        ARG(0) = (uint32_t)S16(c->r[16] + 82);
        int idle = ARG(0) == 0;
        ARG(0) -= 1;
        if (!idle) {
            c->r[6] = ARG(0) << 16;
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
            c->r[6] = 0x092E0000u;
            if (ARG(0) == 0) {
                ARG(0) = (uint32_t)S8(c->r[16] + 337);
                c->r[6] = 0x092E1228u;
                c->r[7] = (uint32_t)S8(c->r[6] + 11);
                ARG(0) = c->r[5] << (ARG(0) & 31);
                ARG(0) = c->r[7] | ARG(0);
                *B(c->r[6] + 11) = (uint8_t)ARG(0);
            }
        }
        ARG(0) = c->r[16]; c->r[31] = ra[5]; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the CPU intro with the 0x08A5847C picks, 0x08A5848C actions and 0x08A58498 moves. */
SFA_FUNC(0890CC64, cpu_intro_a) {
    static const uint32_t ra[6] = { 0x0890CC9Cu, 0x0890CCD8u, 0x0890CD18u, 0x0890CD80u, 0x0890CDB4u, 0x0890CE04u };
    cpu_intro_steps(c, 0x08A5847Cu, 0x08A5848Cu, 0x08A58498u, ra);
}



void f_088B4A90(Cpu *c);
void f_088B4ABC(Cpu *c);

/* Two steps on the same object (s0 kept at +16, ra at +20, 0x20 frame). */
static void two_steps(Cpu *c, void (*f1)(Cpu *), uint32_t b1, void (*f2)(Cpu *), uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f1(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f2(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): swapped, then its +32 / +34 ticked (the second kind). */
SFA_FUNC(088B4A64, obj_swap_tick_b) { two_steps(c, f_088B4A90, 0x088B4A78u, f_088B4ABC, 0x088B4A80u); }



void f_089D89A4(Cpu *c);

/* (obj): its state (+5) on when 0x089D89A4 says so. */
SFA_FUNC(089D8A98, step_if_89a4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_089D89A4(c);
    if (c->r[2] != 0) {
        ARG(0) = *B(c->r[16] + 5) + 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}


void f_089D89A4(Cpu *c);
void f_089D8C40(Cpu *c);

/* (obj): 0x089D89A4; once below its floor (+22 < +132) it lands there with its motion cleared and
 * 0x089D8C40 (obj, +116). */
SFA_FUNC(089D8BA0, land_on_floor) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_089D89A4(c);
    ARG(1) = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(0);
    if (ARG(1) != 0) {
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *W(c->r[16] + 108) = 0;
        *W(c->r[16] + 104) = 0;
        ARG(1) = *B(c->r[16] + 116);
        *W(c->r[16] + 100) = 0;
        *W(c->r[16] + 96) = 0;
        ARG(0) = c->r[16]; f_089D8C40(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_089D89A4(Cpu *c);

/* (obj, arg): +123 cleared once the owner is gone, 0x089D89A4 (obj, arg), and the state (+5) on at
 * +123 5. */
SFA_FUNC(089D8B48, step5_at_123_5) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    ARG(2) = (uint32_t)S8(ARG(0) + 75);
    c->r[16] = ARG(0);
    ARG(0) = ARG(1);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(2) < 0) *B(c->r[16] + 123) = 0;
    ARG(1) = ARG(0);
    ARG(0) = c->r[16]; f_089D89A4(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 123);
    ARG(1) = 5;
    if (ARG(0) == ARG(1)) {
        ARG(0) = *B(c->r[16] + 5) + 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_088B4A90(Cpu *c);
void f_088B4AB4(Cpu *c);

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
        ARG(0) = c->r[16]; f_088B4AB4(c);
        ARG(0) = c->r[16]; f_088B4A90(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08861848(Cpu *c);
void f_0887E520(Cpu *c);

/* (fighter): once the owner is gone its character's bit (+337) set in 0x092E1233; with +77 it is
 * cleared and 0x0887E520 (fighter, 7, 0x47); then 0x08861848. */
SFA_FUNC(0890CF44, gone_mark_e520) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)ARG(1) < 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 337);
        ARG(1) = 1;
        ARG(0) = ARG(1) << (ARG(0) & 31);
        ARG(1) = 0x092E1228u;
        ARG(2) = (uint32_t)S8(ARG(1) + 11);
        ARG(0) = ARG(2) | ARG(0);
        *B(ARG(1) + 11) = (uint8_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16]; ARG(1) = 7;
        ARG(2) = 0x47; f_0887E520(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_089D903C(Cpu *c);
void f_089E0324(Cpu *c);

/* (obj): at +76 2: 0x089E0324 (0x11), 0x089D903C (obj, -24, 0x60, +136), +82 its animation's first
 * byte - 6 and the state (+5) on. */
SFA_FUNC(089D7A50, at_76_d903c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == c->r[6]) {
        ARG(0) = 0x11; f_089E0324(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 136);
        ARG(0) = c->r[16];
        c->r[5] <<= 24;
        c->r[7] = (uint32_t)((int32_t)c->r[5] >> 24) & 0xFFFF;
        c->r[5] = 0xFFFFFFE8u;
        c->r[6] = 0x60; f_089D903C(c);
        ARG(0) = *W(c->r[16] + 28);
        c->r[5] = *B(c->r[16] + 5);
        ARG(0) = *B(ARG(0));
        c->r[5] += 1;
        ARG(0) -= 6;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        *B(c->r[16] + 5) = (uint8_t)c->r[5];
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_089D8094(Cpu *c);
void f_089D8C40(Cpu *c);

/* (obj): 0x089D8094; its rise held at least 1/8 (with y step -1/128), and once falling the step (+5)
 * on, the parent's state (+4) 2, stopped with y step -0x700 and 0x089D8C40 (+136); while rising the
 * parent follows its position. */
SFA_FUNC(089D8220, rise_carry_parent) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 88);
    f_089D8094(c);
    ARG(0) = *W(c->r[16] + 100);
    ARG(0) = (int32_t)ARG(0) < 8193;
    int low = ARG(0) != 0;
    ARG(0) = 0x2000;
    if (low) {
        ARG(1) = 0xFFFFFE00u;
        *W(c->r[16] + 100) = ARG(0);
        *W(c->r[16] + 108) = ARG(1);
    }
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) >= 0) {
        ARG(0) = *W(c->r[16] + 16);
        *W(c->r[17] + 16) = ARG(0);
        ARG(0) = *W(c->r[16] + 20);
        *W(c->r[17] + 20) = ARG(0);
    } else {
        ARG(0) = *B(c->r[16] + 5);
        ARG(1) = 2;
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        *B(c->r[17] + 4) = (uint8_t)ARG(1);
        ARG(0) = (uint32_t)S8(c->r[16] + 136);
        *W(c->r[16] + 96) = 0;
        ARG(1) = 0xFFFFF900u;
        *W(c->r[16] + 100) = 0;
        ARG(0) <<= 24;
        *W(c->r[16] + 104) = ARG(1);
        ARG(1) = (uint32_t)((int32_t)ARG(0) >> 24) & 0xFFFF;
        ARG(0) = c->r[16]; f_089D8C40(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_089D9864(Cpu *c);

/* (obj): 1 when its animation frame entry (0x09358BE0 +276 table) gives a new non-zero +121:
 * 0x089D9864 (+121, +138) and +127 from the +300 table; else 0. */
SFA_FUNC(089D8424, frame_pick_9864) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 28);
    *W(c->r[29] + 20) = c->r[17];
    ARG(0) = *H(ARG(0) + 8);
    c->r[17] = 0x09358BE0u;
    ARG(2) = ARG(0) + ARG(0);
    ARG(1) = *W(c->r[17] + 276);
    ARG(0) += ARG(2);
    ARG(0) <<= 2;
    ARG(0) = ARG(1) + ARG(0);
    ARG(1) = (uint32_t)S8(c->r[16] + 121) & 0xFF;
    ARG(0) = *B(ARG(0) + 1);
    *W(c->r[29] + 24) = c->r[31];
    int same = ARG(0) == ARG(1);
    ARG(1) = ARG(0) << 24;
    c->r[2] = 0;
    if (!same) {
        *B(c->r[16] + 121) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)ARG(1) >> 24);
        if (ARG(0) != 0) {
            ARG(1) = (uint32_t)S8(c->r[16] + 121);
            ARG(2) = (uint32_t)S8(c->r[16] + 138);
            ARG(0) = c->r[16]; f_089D9864(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 121);
            ARG(1) = *W(c->r[17] + 300);
            ARG(0) <<= 5;
            ARG(0) = ARG(1) + ARG(0);
            ARG(0) = *B(ARG(0) + 16);
            c->r[2] = 1;
            *B(c->r[16] + 127) = (uint8_t)ARG(0);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_08821044(Cpu *c);
void f_088215C4(Cpu *c);
void f_08821AA8(Cpu *c);
void f_089D84D8(Cpu *c);

/* (obj, ref): once ref's +2 reaches +119 step 2; else 0x088215C4 and (after the +127 wait when the
 * step +5 is set) the 0x08AB6934 handler by step (obj, ref), then with the parent's (+88) +139 set
 * 0x089D84D8 (parent's +82) choosing 0x08821AA8, else 0x08821044 and 0x08821AA8. */
SFA_FUNC(089D88A4, step_handler_6934) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 119);
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = *W(ARG(0) + 88);
    ARG(2) &= 0xFF;
    ARG(3) = (uint32_t)S16(ARG(1) + 2);
    ARG(2) = (uint32_t)((int32_t)(ARG(2) << 16) >> 16);
    *W(c->r[29] + 20) = c->r[17];
    ARG(2) = (int32_t)ARG(3) < (int32_t)ARG(2);
    c->r[17] = ARG(0);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 28) = c->r[31];
    c->r[16] = ARG(1);
    if (ARG(2) == 0) {
        ARG(0) = 2;
        *B(c->r[17] + 4) = (uint8_t)ARG(0);
        goto done;
    }
    ARG(0) = c->r[17]; f_088215C4(c);
    ARG(1) = *B(c->r[17] + 5);
    ARG(0) = ARG(1) << 2;
    if (ARG(1) != 0) {
        ARG(0) = (uint32_t)S8(c->r[17] + 127);
        int wait = ARG(0) != 0;
        ARG(0) -= 1;
        if (wait) { *B(c->r[17] + 127) = (uint8_t)ARG(0); goto done; }
        ARG(0) = ARG(1) << 2;
    }
    ARG(1) = 0x08AB6934u;
    ARG(0) += ARG(1);
    ARG(2) = *W(ARG(0));
    ARG(0) = c->r[17];
    ARG(1) = c->r[16]; rt_call_indirect(c, ARG(2));
    ARG(0) = (uint32_t)S8(c->r[18] + 139);
    if (ARG(0) != 0) {
        ARG(1) = (uint32_t)S16(c->r[18] + 82);
        ARG(0) = c->r[17];
        ARG(1) &= 0xFFFF; f_089D84D8(c);
        if (c->r[2] != 0) { ARG(0) = c->r[17]; f_08821AA8(c); }
    } else {
        ARG(0) = c->r[17]; f_08821044(c);
        ARG(0) = c->r[17]; f_08821AA8(c);
    }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}


void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887DD30(Cpu *c);
void f_089874A4(Cpu *c);
void f_089874E0(Cpu *c);
void f_08987728(Cpu *c);

/* (a): with +192 2 0x08987728; else by step +7: 0 on (+11 from +697, 0x088616EC 0); 1 0x08861848
 * unless +75 is negative, then 0x0886A6D4 (0x2D) to step 3 (0x089874E0, 0x088616EC 4) or on
 * (0x088616EC 1); 2 0x08861848 or 0x0886469C by +75; 3 with +77 the step on, 0x0887DD30 (0x5F),
 * 0x0886E3CC for a and its +92 (0x08A93D88 +1/+3, 4) and 0x0886B144 (0x2D), then 0x08861848;
 * 4 0x08861848 then 0x0886469C or the +77 flip of +11; always 0x089874A4. */
SFA_FUNC(08987554, guard_cycle_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(1) = (uint32_t)S8(c->r[16] + 192);
    ARG(0) = 2;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    if (ARG(1) == ARG(0)) {
        ARG(0) = c->r[16]; f_08987728(c);
        goto tail;
    }
    ARG(1) = *B(c->r[16] + 7);
    ARG(2) = 1;
    switch (ARG(1)) {
    case 0:
        ARG(0) = ARG(1) + 1;
        ARG(1) = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 11) = (uint8_t)ARG(1);
        ARG(0) = c->r[16];
        ARG(1) = 0; f_088616EC(c);
        break;
    case 1:
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        {
            int neg = (int32_t)ARG(0) < 0;
            ARG(0) = c->r[16];
            if (!neg) { f_08861848(c); break; }
        }
        ARG(1) = 0x2D; f_0886A6D4(c);
        ARG(0) = 3;
        if (c->r[2] != 0) {
            *B(c->r[16] + 7) = 3;
            ARG(0) = c->r[16]; f_089874E0(c);
            ARG(0) = c->r[16];
            ARG(1) = 4; f_088616EC(c);
        } else {
            ARG(1) = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            ARG(1) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(1);
            ARG(1) = 1; f_088616EC(c);
        }
        break;
    case 2:
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; f_08861848(c); }
        else { ARG(0) = c->r[16]; f_0886469C(c); }
        break;
    case 3:
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        {
            int clear = ARG(0) == 0;
            ARG(0) = ARG(1) + 1;
            if (!clear) {
                *B(c->r[16] + 7) = (uint8_t)ARG(0);
                *B(c->r[16] + 77) = 0;
                ARG(0) = c->r[16];
                ARG(1) = 0x5F; f_0887DD30(c);
                c->r[17] = 0x08A93D88u;
                ARG(1) = *B(c->r[17] + 1);
                ARG(0) = c->r[16];
                ARG(2) = 4; f_0886E3CC(c);
                ARG(0) = *W(c->r[16] + 92);
                ARG(1) = *B(c->r[17] + 3);
                ARG(2) = 4; f_0886E3CC(c);
                ARG(0) = c->r[16];
                ARG(1) = 0x2D; f_0886B144(c);
            }
        }
        ARG(0) = c->r[16]; f_08861848(c);
        break;
    case 4:
        ARG(0) = c->r[16]; f_08861848(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = c->r[16]; f_0886469C(c);
            break;
        }
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) {
            ARG(0) = *B(c->r[16] + 11);
            *B(c->r[16] + 77) = 0;
            ARG(0) ^= 1;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
        }
        break;
    default:
        break;
    }
tail:
    ARG(0) = c->r[16]; f_089874A4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_0880A6CC(Cpu *c);
void f_088212F4(Cpu *c);
void f_088231C8(Cpu *c);
void f_088CE5F0(Cpu *c);

/* The 088CEEEC BCD digits: the value r[rv] shifted by s0 (r16) written to the pointer r[rp] as
 * leading blanks (0x08A3C7D0, s1 = r17 still set) or digits (0x08A3C7C6), one per 4 bits until
 * s0 runs out; registers as the original loop leaves them. */
static void row_bcd_digits(Cpu *c, int rp, int rv, int rsh, int rd, int rnext, int rf) {
    do {
        c->r[rd] = (c->r[rsh] & 0xFF) & 0xF;
        c->r[rf] = c->r[rd] & 0xFF;
        c->r[rnext] = c->r[rp] + 1;
        if (c->r[rf] != 0) c->r[17] = 0;
        c->r[rd] = (uint32_t)S8(c->r[rd] + (c->r[17] == 0 ? c->r[18] : c->r[19]));
        *B(c->r[rp]) = (uint8_t)c->r[rd];
        c->r[rp] = c->r[rnext];
        c->r[16] = (c->r[16] - 4) & 0xFFFF;
        c->r[rsh] = c->r[rv] >> (c->r[16] & 31);
    } while (c->r[16] != 0);
}

/* (a, with owner +88 o): one line of the record list (a's +78 the row, its 0x354-byte record at
 * 0x09524AF0): unless 0x09525881 or the page (0x08E75914/6) is not 2 with a list open, the line's
 * marker (0x08A000C8, colour 0xB on row 1), the character name number (0x08A3CA44/0x08A3CA51 by
 * 0x08A05898, o's +9) at x + 0xD0, and for a used record its level (+4 + 1) at x + 0x178 and
 * the 0x088CE5F0 value of +24 at x + 0x1E8; an empty one 0x08A000C0. Without a list open
 * 0x088231C8. */
SFA_FUNC(088CEEEC, record_list_line) {
    c->r[29] -= 0x60;
    ARG(2) = (uint32_t)S8(ARG(0) + 78);
    ARG(1) = 0x354;
    {
        int64_t m = (int64_t)(int32_t)ARG(2) * (int32_t)ARG(1);
        c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    }
    ARG(1) = 0x09524AF0u;
    *W(c->r[29] + 64) = c->r[21];
    ARG(3) = c->lo;
    c->r[21] = *W(ARG(0) + 88);
    ARG(1) = ARG(3) + ARG(1);
    *W(c->r[29] + 36) = ARG(1);
    *W(c->r[29] + 60) = c->r[20];
    *W(c->r[29] + 72) = c->r[23];
    c->r[23] = 0xA;
    ARG(3) = 1;
    ARG(1) = 0x08E75910u;
    c->r[20] = ARG(0);
    *W(c->r[29] + 44) = c->r[16];
    *W(c->r[29] + 48) = c->r[17];
    *W(c->r[29] + 52) = c->r[18];
    *W(c->r[29] + 56) = c->r[19];
    *W(c->r[29] + 68) = c->r[22];
    *W(c->r[29] + 76) = c->r[30];
    *W(c->r[29] + 80) = c->r[31];
    if (ARG(2) == ARG(3)) c->r[23] = 0xB;
    ARG(0) = 0x092E88A0u;
    ARG(2) = (uint32_t)S16(ARG(0) + 18) & 0xFFFF;
    c->r[30] = (uint32_t)S16(ARG(0) + 22) & 0xFFFF;
    *B(c->r[20] + 1) = 0;
    ARG(0) = 0x09520000u;
    ARG(3) = (uint32_t)S8(0x09525881u);
    ARG(0) = *H(ARG(1) + 4);
    if (ARG(3) != 0) goto check;
    ARG(3) = *H(ARG(1) + 6);
    *W(c->r[29] + 40) = ARG(1);
    ARG(1) = 2;
    if (ARG(3) != ARG(1) || ARG(0) == 0) goto check;
    *W(c->r[29] + 32) = ARG(2);
    ARG(0) = 1;
    ARG(1) = (uint32_t)S16(c->r[20] + 22);
    *B(c->r[20] + 1) = 1;
    ARG(0) = ARG(2) + 0xB8;
    ARG(2) = ARG(0) << 16;
    ARG(0) = c->r[30] - ARG(1) + 0xE8;
    ARG(3) = ARG(0) << 16;
    c->r[23] &= 0xFF;
    ARG(2) = (uint32_t)((int32_t)ARG(2) >> 16);
    ARG(3) = (uint32_t)((int32_t)ARG(3) >> 16);
    ARG(1) = 1;
    c->r[8] = c->r[23];
    ARG(0) = 0x08A000C8u; f_0880A6CC(c);
    c->r[22] = 6;
    *B(c->r[2] + 3) = 6;
    ARG(0) = (uint32_t)S8(c->r[20] + 78);
    ARG(1) = (uint32_t)S8(c->r[21] + 9);
    ARG(2) = *W(0x08A05898u);
    c->r[21] = 0x08A3C748u;
    c->r[19] = 0x08A3C7D0u;
    c->r[17] = 1;
    c->r[16] = 4;
    ARG(0) = ARG(1) + ARG(0);
    c->r[18] = 0x08A3C7C6u;
    ARG(1) = ARG(2) != 0 ? 0x08A3CA51u : 0x08A3CA44u;
    ARG(0) = (uint32_t)S8(ARG(0) + ARG(1)); c->r[31] = ARG(2) != 0 ? 0x088CF068u : 0x088CF038u; f_088212F4(c);
    ARG(1) = (uint32_t)S8(c->r[20] + 78);
    ARG(0) = c->r[2];
    ARG(2) = ARG(1) + (ARG(1) << 4);
    c->r[8] = ARG(1) + ARG(2) + c->r[21];
    ARG(1) = (ARG(0) & 0xF) + c->r[18];
    ARG(2) = ARG(0) >> (c->r[16] & 31);
    row_bcd_digits(c, 8, 4, 6, 7, 6, 9);
    ARG(0) = (uint32_t)S8(ARG(1));
    c->r[16] = *W(c->r[29] + 32);
    *B(c->r[8]) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[20] + 78);
    ARG(1) = (uint32_t)S16(c->r[20] + 22);
    ARG(2) = ARG(0) + (ARG(0) << 4);
    ARG(0) += ARG(2);
    ARG(1) = c->r[30] - ARG(1);
    ARG(2) = c->r[16] + 0xD0;
    ARG(1) += 0xE8;
    ARG(2) <<= 16;
    ARG(3) = ARG(1) << 16;
    ARG(0) += c->r[21];
    ARG(2) = (uint32_t)((int32_t)ARG(2) >> 16);
    ARG(3) = (uint32_t)((int32_t)ARG(3) >> 16);
    ARG(1) = 1;
    c->r[8] = c->r[23]; f_0880A6CC(c);
    c->r[9] = *W(c->r[29] + 36);
    *B(c->r[2] + 3) = (uint8_t)c->r[22];
    ARG(0) = (uint32_t)S8(c->r[9]);
    ARG(2) = c->r[16];
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S16(c->r[20] + 22);
        ARG(1) = ARG(2) + 0xF8;
        ARG(0) = c->r[30] - ARG(0) + 0xEA;
        ARG(3) = ARG(0) << 16;
        ARG(2) = ARG(1) << 16;
        ARG(2) = (uint32_t)((int32_t)ARG(2) >> 16);
        ARG(3) = (uint32_t)((int32_t)ARG(3) >> 16);
        ARG(1) = 2;
        c->r[8] = c->r[23];
        ARG(0) = 0x08A000C0u; f_0880A6CC(c);
        ARG(0) = *W(c->r[29] + 40);
        *B(c->r[2] + 3) = (uint8_t)c->r[22];
        ARG(0) = *H(ARG(0) + 4);
        goto check;
    }
    ARG(0) = *B(c->r[9] + 4);
    c->r[17] = 1;
    c->r[16] = 4;
    ARG(0) += 1; f_088212F4(c);
    ARG(0) = (uint32_t)S8(c->r[20] + 78);
    ARG(3) = c->r[2];
    ARG(1) = ARG(0) + (ARG(0) << 4);
    ARG(0) += ARG(1);
    ARG(2) = c->r[21] + 3;
    ARG(1) = ARG(3) & 0xF;
    ARG(0) += ARG(2);
    ARG(1) += c->r[18];
    c->r[21] += 6;
    c->r[8] = ARG(3) >> (c->r[16] & 31);
    row_bcd_digits(c, 4, 7, 8, 9, 8, 10);
    ARG(1) = (uint32_t)S8(ARG(1));
    ARG(3) = *W(c->r[29] + 32);
    *B(ARG(0)) = (uint8_t)ARG(1);
    ARG(0) = (uint32_t)S8(c->r[20] + 78);
    ARG(1) = (uint32_t)S16(c->r[20] + 22);
    c->r[8] = ARG(0) + (ARG(0) << 4);
    ARG(0) += c->r[8];
    ARG(3) += 0x178;
    ARG(0) += ARG(2);
    ARG(1) = c->r[30] - ARG(1);
    ARG(2) = ARG(3) << 16;
    ARG(1) += 0xEA;
    ARG(3) = ARG(1) << 16;
    ARG(2) = (uint32_t)((int32_t)ARG(2) >> 16);
    ARG(3) = (uint32_t)((int32_t)ARG(3) >> 16);
    ARG(1) = 2;
    c->r[8] = c->r[23]; f_0880A6CC(c);
    *B(c->r[2] + 3) = (uint8_t)c->r[22];
    ARG(0) = *W(c->r[29] + 36);
    c->r[17] = 1;
    ARG(0) = *W(ARG(0) + 24);
    c->r[16] = 4; f_088CE5F0(c);
    ARG(0) = c->r[2]; f_088212F4(c);
    ARG(0) = (uint32_t)S8(c->r[20] + 78);
    ARG(2) = c->r[2];
    ARG(1) = ARG(0) + (ARG(0) << 4);
    ARG(0) += ARG(1);
    ARG(1) = ARG(2) & 0xF;
    ARG(0) += c->r[21];
    ARG(1) += c->r[18];
    ARG(3) = ARG(2) >> (c->r[16] & 31);
    row_bcd_digits(c, 4, 6, 7, 7, 8, 9);
    ARG(1) = (uint32_t)S8(ARG(1));
    ARG(2) = *W(c->r[29] + 32);
    *B(ARG(0)) = (uint8_t)ARG(1);
    ARG(0) = (uint32_t)S8(c->r[20] + 78);
    ARG(1) = (uint32_t)S16(c->r[20] + 22);
    ARG(3) = ARG(0) + (ARG(0) << 4);
    ARG(1) = c->r[30] - ARG(1);
    ARG(0) += ARG(3);
    ARG(2) += 0x1E8;
    ARG(1) += 0xEA;
    ARG(2) <<= 16;
    ARG(3) = ARG(1) << 16;
    ARG(0) += c->r[21];
    ARG(2) = (uint32_t)((int32_t)ARG(2) >> 16);
    ARG(3) = (uint32_t)((int32_t)ARG(3) >> 16);
    ARG(1) = 2;
    c->r[8] = c->r[23]; f_0880A6CC(c);
    ARG(0) = *W(c->r[29] + 40);
    *B(c->r[2] + 3) = (uint8_t)c->r[22];
    ARG(0) = *H(ARG(0) + 4);
check:
    if (ARG(0) == 0) { ARG(0) = c->r[20]; f_088231C8(c); }
    c->r[16] = *W(c->r[29] + 44);
    c->r[17] = *W(c->r[29] + 48);
    c->r[18] = *W(c->r[29] + 52);
    c->r[19] = *W(c->r[29] + 56);
    c->r[20] = *W(c->r[29] + 60);
    c->r[21] = *W(c->r[29] + 64);
    c->r[22] = *W(c->r[29] + 68);
    c->r[23] = *W(c->r[29] + 72);
    c->r[30] = *W(c->r[29] + 76);
    c->r[31] = *W(c->r[29] + 80);
    c->r[29] += 0x60;
}


void f_08821044(Cpu *c);
void f_08821AA8(Cpu *c);
void f_089D8424(Cpu *c);
void f_089D84D8(Cpu *c);

static void call_x(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): a held pair's step: with +139 0x089D84D8 (x, +82) decides, else 0x08821044; when it
 * holds both run 0x08821AA8; both 0x089D8424 (the owner (+88) turned and back to x's facing);
 * the owner placed mirrored about x's +112 mark and at x's height +20. */
SFA_FUNC(089D8538, held_pair_step) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = *W(ARG(0) + 88);
    ARG(1) = (uint32_t)S8(ARG(0) + 139);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 28) = c->r[31];
    c->r[16] = ARG(0);
    uint32_t x = c->r[16], o = c->r[18];
    if (ARG(1) != 0) {
        ARG(1) = (uint32_t)S16(x + 82) & 0xFFFF;
        call_x(c, x, f_089D84D8, 0x089D8570u);
        c->r[17] = c->r[2] & 0xFF;
    } else call_x(c, x, f_08821044, 0x089D8580u);
    if (c->r[17] != 0) {
        call_x(c, x, f_08821AA8, 0x089D8590u);
        call_x(c, o, f_08821AA8, 0x089D8598u);
    }
    call_x(c, x, f_089D8424, 0x089D85A0u);
    *B(o + 11) = (uint8_t)(*B(o + 11) ^ 1);
    call_x(c, o, f_089D8424, 0x089D85B4u);
    *B(o + 11) = *B(x + 11);
    int32_t mark = S16(x + 112);
    *H(o + 18) = (uint16_t)(mark + (mark - S16(x + 18)));
    *W(o + 20) = *W(x + 20);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}



void f_089D8538(Cpu *c);
void f_089D8C40(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x_tails550(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): the held pair's step 0x089D8538; on reaching the floor +132 x stops there (speeds
 * cleared) and runs 0x089D8C40 (x, +116). */
SFA_FUNC(089D884C, held_pair_land) {
    uint32_t x = frame_x_in(c);
    call_x_tails550(c, x, f_089D8538, 0x089D8860u);
    int32_t floor = S16(x + 132);
    if (S16(x + 22) < floor) {
        *H(x + 22) = (uint16_t)floor;
        *W(x + 108) = 0;
        *W(x + 100) = 0;
        ARG(1) = *B(x + 116);
        *W(x + 104) = 0;
        *W(x + 96) = 0;
        call_x_tails550(c, x, f_089D8C40, 0x089D8894u);
    }
    frame_x_out(c);
}



void f_0882196C(Cpu *c);
void f_08822EAC(Cpu *c);

static void set_anim(Cpu *c, gaddr o, uint32_t anim) { c->r[4] = o; c->r[5] = anim; f_0882196C(c); }

/* (): when pool 4 has 5 or more free, five kind-0x23 objects (types 3, 4, 6, 7, 10) with their places and
   speeds; the last follows the camera layer 0x092E8800. */
SFA_FUNC(088BD334, make_five_23) {
    if (S8(0x095176F3u) < 5) return;
    gaddr s16 = c->r[16];
    gaddr x;
    ARG(0) = 0x23; ARG(1) = 3; f_08822EAC(c); x = c->r[2];
    *W(x + 16) = 0xFFC00000u; *W(x + 20) = 0x800000u; *W(x + 96) = 0x40000u; *W(x + 104) = 0xFFFFF000u; *H(x + 132) = 0x30;
    c->r[16] = 0x800000u;
    ARG(0) = 0x23; ARG(1) = 4; f_08822EAC(c); x = c->r[2];
    *W(x + 16) = 0x1B00000u; *W(x + 20) = 0x800000u; *W(x + 96) = 0xFFFC0000u; *W(x + 104) = 0x1000; *H(x + 132) = 0x140;
    ARG(0) = 0x23; ARG(1) = 6; f_08822EAC(c); x = c->r[2];
    *H(x + 18) = 0; *H(x + 22) = 0x18; *W(x + 96) = 0x20000u;
    ARG(0) = 0x23; ARG(1) = 7; f_08822EAC(c); x = c->r[2];
    *H(x + 18) = S8(*W(0x09525DE8u) + 14) < 3 ? 0x1A0 : 0x160;
    *H(x + 22) = 0xE8; *W(x + 96) = 0xFFFE0000u;
    ARG(0) = 0x23; ARG(1) = 0xA; f_08822EAC(c); x = c->r[2];
    *B(x + 10) = 0x25; *W(x + 88) = 0x092E8800u;
    c->r[16] = s16;
}

/* (object): its place by GAME + 6 (0 - 4) and, by GAME + 4 and GAME + 6, shown (+1) with an animation from
   0x08A3C87C and a place, as the owner's (+88) +1 / +2 say. */
SFA_FUNC(088CF388, setup_by_screen_6) {
    gaddr o = ARG(0), s16 = c->r[16];
    uint32_t s6 = *H(GAME + 6);
    gaddr w = *W(o + 88);
    static const uint16_t XY[5][2] = { { 0xD8, 0x71 }, { 0xB0, 0x6A }, { 0xB0, 0x70 }, { 0xCE, 0x71 }, { 0xC0, 0x6A } };
    if (s6 < 5) { *H(o + 18) = XY[s6][0]; *H(o + 22) = XY[s6][1]; }
    c->r[16] = o;
    *B(o + 1) = 0;
    const gaddr T = 0x08A3C87Cu;
    if (*H(GAME + 4) == 0) {
        *B(o + 1) = 1;
        set_anim(c, o, *W(T + (uint32_t)*H(GAME + 6) * 4 + 36));
    } else {
        int32_t s = (int32_t)*H(GAME + 6);
        if (s == 0) {
            if (S8(w + 1) == 0) { *B(o + 1) = 1; set_anim(c, o, *W(T + 72)); *H(o + 18) = 0xA8; *H(o + 22) = 0x58; }
        } else if (s == 2) {
            if (S8(w + 2) == 1) { *B(o + 1) = 1; set_anim(c, o, *W(T + 68)); *H(o + 18) = 0xB0; *H(o + 22) = 0x71; }
        } else if (s == 3) {
            if (S8(w + 1) == 1) { *B(o + 1) = 1; set_anim(c, o, *W(T + 64)); *H(o + 18) = 0xA8; *H(o + 22) = 0x71; }
        }
    }
    c->r[16] = s16;
}

/* (object): shown (+93) on the first screen, or on screen 2 / 3 when the record (+124) says so; place,
   size and colours (0x80, 0, 0x80); +26 = 0x56 on the first screen's state 2, else 0x28. The answer is 1. */
SFA_FUNC(088D0354, setup_panel_by_screen) {
    gaddr o = ARG(0), r = *W(o + 124);
    RETURN(1);
    uint8_t shown = *H(GAME + 4) == 0;
    uint32_t s6 = *H(GAME + 6);
    if (s6 == 2 && S8(r + 2) == 1) shown = 1;
    else if (s6 == 3 && S8(r + 1) == 1) shown = 1;
    *B(o + 93) = shown;
    int first = *H(GAME + 4) == 0 && *H(GAME + 6) == 2;
    *B(o + 136) = 0x80;
    *H(o + 6) = 0x2C; *H(o + 10) = 0x86;
    for (int k = 36; k <= 39; k++) *B(o + k) = 0x80;
    for (int k = 42; k <= 45; k++) *B(o + k) = 0;
    for (int k = 48; k <= 51; k++) *B(o + k) = 0x80;
    *H(o + 14) = 0x128;
    *H(o + 26) = first ? 0x56 : 0x28;
}

/* (object): +128 on, shown (+93), colours by +92 (0xB: 0x1D / 0x11 / 0xF7 and +55 = 1; 0xC: 0xFA / 0x20 /
   0x0E; 0xD: white), +94 = GAME + 16's low byte, size 0x180 x 0xF0. */
SFA_FUNC(088B2A5C, setup_band_by_92) {
    gaddr o = ARG(0);
    *H(o + 94) = (uint16_t)(S16(GAME + 16) & 0xFF);
    *B(o + 128) = (uint8_t)(*B(o + 128) + 1);
    *B(o + 93) = 1;
    *B(o + 55) = 0; *B(o + 56) = 0; *B(o + 1) = 0; *B(o + 3) = 0;
    *W(o + 4) = 0;
    *W(o + 8) = 0xFF0000u;
    *B(o + 136) = 0xFF;
    uint32_t k = *B(o + 92), a = 0, b = 0, d = 0;
    if (k == 0xB) { *B(o + 55) = 1; a = 0x1D; b = 0x11; d = 0xF7; }
    else if (k == 0xC) { a = 0xFA; b = 0x20; d = 0x0E; }
    else if (k == 0xD) { a = b = d = 0xFF; }
    if (k >= 0xB && k <= 0xD) {
        for (int i = 36; i <= 39; i++) *B(o + i) = (uint8_t)a;
        for (int i = 42; i <= 45; i++) *B(o + i) = (uint8_t)b;
        for (int i = 48; i <= 51; i++) *B(o + i) = (uint8_t)d;
    }
    *H(o + 12) = 0;
    *H(o + 24) = 0;
    *H(o + 14) = 0x180;
    *H(o + 26) = 0xF0;
}

/* (object): 66 particles (16-byte records at 0x08B0285C) move by their speeds, which move by their
   accelerations, and carry their places (0x08A3709E, 6 bytes each) by 1/256 of that; after 8 frames
   (+82) +4 moves on, GAME + 10's high byte is set and the places are put back from 0x08B02C7C. */
SFA_FUNC(088B520C, particles_66) {
    gaddr o = ARG(0);
    for (uint32_t k = 0; k < 66; k++) {
        gaddr r = 0x08B0285Cu + k * 16, p = 0x08A3709Eu + k * 6;
        int16_t s4 = S16(r + 4), s12 = S16(r + 12);
        *W(r) += (uint32_t)(int32_t)s4;
        *H(r + 4) = (uint16_t)(s4 + S16(r + 6));
        *W(r + 8) += (uint32_t)(int32_t)s12;
        *H(r + 12) = (uint16_t)(s12 + S16(r + 14));
        *H(p) = (uint16_t)(S16(p) + ((int32_t)*W(r) >> 8));
        *H(p + 2) = (uint16_t)(S16(p + 2) + ((int32_t)*W(r + 8) >> 8));
    }
    *H(o + 82) = (uint16_t)(S16(o + 82) + 1);
    if (S16(o + 82) < 8) return;
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *H(GAME + 10) = (uint16_t)(*H(GAME + 10) | 0xFF00);
    for (uint32_t k = 0; k < 66; k++) {
        gaddr from = 0x08B02C7Cu + k * 6, to = 0x08A3709Eu + k * 6;
        *H(to) = (uint16_t)S16(from);
        *H(to + 2) = (uint16_t)S16(from + 2);
        *H(to + 4) = *H(from + 4);
    }
}

/* (record): +66 - +84 unpacked (+99 = 1, +103 the top four bits of +66, +112 - +132, +120 the flags of
   +74, +308); three slots at 0x0951F950 (0x98 apart) take a value from 0x08AB7A20 by two bits each
   (+120 bits 4 - 5, 2 - 3, 0 - 1) and are on unless +120 bits 10 / 9 / 8 are set. */
SFA_FUNC(089DFA54, unpack_record_66) {
    gaddr r = ARG(0);
    *B(r + 99) = 1;
    *B(r + 103) = (uint8_t)((S16(r + 66) >> 12) & 0xF);
    *H(r + 112) = (uint16_t)S16(r + 68);
    *H(r + 114) = (uint16_t)S16(r + 70);
    *H(r + 116) = (uint16_t)S16(r + 72);
    *H(r + 126) = (uint16_t)S16(r + 76);
    *H(r + 128) = (uint16_t)S16(r + 78);
    *H(r + 130) = (uint16_t)S16(r + 80);
    *H(r + 132) = (uint16_t)S16(r + 82);
    *W(r + 120) = (uint32_t)(int32_t)S16(r + 74);
    *W(r + 308) = (uint32_t)(int32_t)S16(r + 84);
    const gaddr T = 0x08AB7A20u, S = 0x0951F950u;
    uint32_t f = *W(r + 120);
    *B(S + 28) = (uint8_t)*H(T + (uint32_t)(((int32_t)(f & 0x30) >> 4) * 2));
    *B(S) = (*W(r + 120) & 0x400) ? 0 : 1;
    *B(S + 0x98 + 28) = (uint8_t)*H(T + (uint32_t)(((int32_t)(*W(r + 120) & 0xC) >> 2) * 2));
    *B(S + 0x98) = (*W(r + 120) & 0x200) ? 0 : 1;
    *B(S + 0x130 + 28) = (uint8_t)*H(T + (*W(r + 120) & 3) * 2);
    *B(S + 0x130) = (*W(r + 120) & 0x100) ? 0 : 1;
}

/* (record): the objects of its list (+268's entry for +4, 32 bytes each, the last with bit 7 of its
   first byte): each made (kind = byte 0 & 0x7F, type byte 1) with its facing, place, speeds and fields
   from the entry, kind 0x19, +12 = 0xFF, and +88 the one made before (the first: what s0 held). */
SFA_FUNC(089DFED4, make_objects_from_list) {
    gaddr r = ARG(0);
    gaddr s[4] = { c->r[16], c->r[17], c->r[18], c->r[19] };
    gaddr e = *W(*W(r + 268) + (uint32_t)(S16(r + 4) * 4) - 4);
    gaddr prev = c->r[16];
    c->r[17] = 0x19; c->r[18] = 0xFFFFFFFFu;
    for (;;) {
        c->r[19] = e;
        uint32_t kind = (uint32_t)S8(e) & 0x7F, type = *B(e + 1);
        ARG(0) = kind; ARG(1) = type; ARG(2) = type;
        f_08822EAC(c);
        gaddr x = c->r[2];
        *B(x + 11) = (uint8_t)S8(e + 2);
        *B(x + 116) = *B(e + 3);
        *H(x + 24) = (uint16_t)S8(e + 4);
        *B(x + 9) = (uint8_t)(S8(e + 5) >> 1);
        *B(x + 13) = (uint8_t)S8(e + 6);
        *B(x + 117) = (uint8_t)S8(e + 7);
        *H(x + 18) = (uint16_t)S16(e + 8);
        *H(x + 22) = (uint16_t)S16(e + 10);
        *H(x + 112) = (uint16_t)S16(e + 12);
        *H(x + 114) = (uint16_t)S16(e + 14);
        *W(x + 96) = (uint32_t)(int32_t)S16(e + 16);
        *W(x + 100) = (uint32_t)(int32_t)S16(e + 18);
        *W(x + 104) = (uint32_t)(int32_t)S16(e + 20);
        *W(x + 108) = (uint32_t)(int32_t)S16(e + 22);
        *B(x + 118) = (uint8_t)S8(e + 24);
        *B(x + 119) = (uint8_t)S8(e + 25);
        *B(x + 120) = (uint8_t)S8(e + 26);
        *B(x + 80) = (uint8_t)S8(e + 27);
        *B(x + 136) = (uint8_t)S8(e + 28);
        *B(x + 137) = (uint8_t)S8(e + 29);
        *B(x + 138) = (uint8_t)S8(e + 30);
        *B(x + 12) = 0xFF;
        *B(x + 73) = (uint8_t)S8(e + 31);
        *H(x + 86) = 0x19;
        *W(x + 148) = 0;
        *W(x + 88) = prev;
        prev = x;
        c->r[16] = x;
        if (S8(e) & 0x80) break;
        e += 0x20;
    }
    c->r[16] = s[0]; c->r[17] = s[1]; c->r[18] = s[2]; c->r[19] = s[3];
}



void f_08821424(Cpu *c);
void f_088215C4(Cpu *c);
void f_0882196C(Cpu *c);

/* (object, entry): unless the entry's +2 is under the object's +118, its step (+3) from 0x08AB6A00
   with (object, entry). */
SFA_FUNC(089D99E8, step_unless_under_118) {
    gaddr o = ARG(0), e = ARG(1);
    if (S16(e + 2) < (int32_t)*B(o + 118)) {
        ARG(0) = e; ARG(1) = o;
    } else {
        gaddr fn = *W(0x08AB6A00u + (uint32_t)*B(o + 3) * 4);
        ARG(0) = o; ARG(1) = e; ARG(2) = o; ARG(3) = fn;
        rt_call_indirect(c, fn);
    }
}

/* (object): +20 moves by +100; on reaching 0x800000 +5 moves on, +22 = 0x80 and +82 = 16. Drawn. */
SFA_FUNC(088815D4, move_20_to_800000) {
    gaddr o = ARG(0);
    uint32_t v = *W(o + 100), y = *W(o + 20) + v;
    *W(o + 20) = y;
    uint32_t d = y - 0x800000u;
    if (d == 0 || (int32_t)(v ^ d) >= 0) {
        *B(o + 5) = (uint8_t)(*B(o + 5) + 1);
        *H(o + 22) = 0x80;
        *H(o + 82) = 0x10;
        ARG(1) = 0x10; ARG(2) = 0x80;
    } else {
        ARG(1) = v ^ d; ARG(2) = v; ARG(3) = 0x800000u;
    }
    f_088215C4(c);
}

/* (object): hidden; drawn if on screen while GAME +16's high byte is 0; +4 moves on once its low byte
   is no longer +32. */
SFA_FUNC(088AE240, draw_until_16_changes) {
    gaddr o = ARG(0), s16 = c->r[16], s17 = c->r[17];
    c->r[16] = o; c->r[17] = GAME;
    *B(o + 1) = 0;
    if ((S16(GAME + 16) & 0xFF00) == 0) { ARG(0) = o; ARG(1) = (uint32_t)(int32_t)S16(GAME + 16); f_08821424(c); }
    uint32_t lo = (uint32_t)(int32_t)S16(GAME + 16) & 0xFF;
    int32_t want = S16(o + 32);
    if ((int32_t)lo != want) *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    c->r[16] = s16; c->r[17] = s17;
}

/* (object): kind 11 (+92) moves +128 on while GAME +16's high byte is set, kind 13 while it is clear. */
SFA_FUNC(088B29C0, step_128_by_16_high) {
    gaddr o = ARG(0);
    uint32_t k = *B(o + 92), high = *H(GAME + 16) & 0xFF00;
    if ((k == 11 && high != 0) || (k == 13 && high == 0)) *B(o + 128) = (uint8_t)(*B(o + 128) + 1);
}

/* (object): the top half of +108 split by 39: the remainder plus 0x100 to +22, the quotient picks the
   animation from the list at 0x08A37314. */
SFA_FUNC(088B4EBC, anim_by_108_over_39) {
    gaddr o = ARG(0);
    uint32_t v = *W(o + 108) >> 16, q = v / 39, r = v % 39;
    c->lo = q; c->hi = r;
    *H(o + 22) = (uint16_t)((int16_t)r + 0x100);
    uint32_t off = (uint32_t)(int32_t)(int16_t)q << 3;
    ARG(0) = o; ARG(1) = *W(0x08A37314u) + off; ARG(2) = off; ARG(3) = 0x08A37310u; c->r[8] = r;
    f_0882196C(c);
}



void f_0882196C(Cpu *c);

/* (object): every fourth frame (+82), the counters +34 and +32 move on, each kept under 14. */
static void tick_32_34(gaddr o) {
    int16_t t = S16(o + 82);
    if ((t & 3) == 0) {
        *H(o + 34) = (uint16_t)(S16(o + 34) + 1);
        if (S16(o + 34) >= 14) *H(o + 34) = 0;
        *H(o + 32) = (uint16_t)(S16(o + 32) + 1);
        if (S16(o + 32) >= 14) *H(o + 32) = 0;
    }
    *H(o + 82) = (uint16_t)(t + 1);
}

/* (object, n): animation 0x08A396A8[n] started, +86 = 0x16, +164 = 1, +156 = 0x08A392CC, +148 = 6. */
SFA_FUNC(088BD44C, start_anim_96a8) {
    gaddr o = ARG(0);
    uint32_t n = ARG(1) & 0xFFFF;
    *H(o + 86) = 0x16;
    *W(o + 164) = 1;
    *W(o + 156) = 0x08A392CCu;
    *W(o + 148) = 6;
    ARG(1) = *W(0x08A396A8u + n * 4); ARG(2) = 0x08A396A8u; ARG(3) = 6;
    f_0882196C(c);
}

/* (?, record): the routine 0x08AB7A28[bits 8 - 11 of +66], given the record and its entry
   (+170 + 18 * bits 12 - 15). */
SFA_FUNC(089DFD68, routine_by_66) {
    gaddr p = ARG(1);
    int32_t v = S16(p + 66);
    uint32_t k = (uint32_t)((v & 0xF000) >> 12), i = (uint32_t)((v & 0xF00) >> 8);
    uint32_t fn = *W(0x08AB7A28u + i * 4);
    gaddr entry = p + k * 18 + 0xAA;
    ARG(0) = p; ARG(1) = entry; ARG(2) = fn; ARG(3) = entry; c->r[8] = k * 17;
    rt_call_indirect(c, fn);
}

/* (object): +13 counts down; at 0, +9 moves on, +13 = 4 and GAME + 10's low byte = 1. */
SFA_FUNC(088AA268, count_13_then_game_10) {
    gaddr o = ARG(0);
    uint8_t t = (uint8_t)(*B(o + 13) - 1);
    *B(o + 13) = t;
    if (t != 0) return;
    *B(o + 9) = (uint8_t)(*B(o + 9) + 1);
    *B(o + 13) = 4;
    *H(GAME + 10) = (uint16_t)(*H(GAME + 10) & 0xFF00);
    *H(GAME + 10) = (uint16_t)(*H(GAME + 10) | 1);
}

/* (object): its place from the table at 0x08A2F2CC by +3 and the byte at 0x08B02848. */
SFA_FUNC(088B0A50, place_from_f2cc) {
    gaddr o = ARG(0);
    int16_t i = (int16_t)((int16_t)(*B(o + 3) * 4) + (int32_t)*B(0x08B02848u) * 2);
    gaddr p = 0x08A2F2CCu + (uint32_t)((int32_t)i * 2);
    *H(o + 18) = (uint16_t)S16(p);
    *H(o + 22) = (uint16_t)S16(p + 2);
}

/* (object): +36 - +39 / +42 - +45 / +48 - +51 and +136 = 0xFF; +93 / +89 / +137 / +138 = 1, +3 = 0. */
SFA_FUNC(088EACC8, setup_white_ff) {
    gaddr o = ARG(0);
    *B(o + 93) = 1;
    *B(o + 3) = 0;
    *B(o + 89) = 1;
    *B(o + 137) = 1;
    *B(o + 136) = 0xFF;
    for (int k = 36; k <= 39; k++) *B(o + k) = 0xFF;
    for (int k = 42; k <= 45; k++) *B(o + k) = 0xFF;
    for (int k = 48; k <= 51; k++) *B(o + k) = 0xFF;
    *B(o + 138) = 1;
}

/* (object): y (+20) moves by +100, which moves by +108; at the limit +88 the speed takes the limit's
   value, and the acceleration and the limit turn round (a bounce). */
SFA_FUNC(089CEFC8, bounce_by_88) {
    gaddr o = ARG(0);
    uint32_t speed = *W(o + 100), acc = *W(o + 108);
    *W(o + 20) += speed;
    uint32_t next = speed + acc;
    *W(o + 100) = next;
    uint32_t lim = *W(o + 88), a = next, b = lim;
    if ((int32_t)acc < 0) { a = 0u - next; b = 0u - lim; }
    if ((int32_t)a < (int32_t)b) return;
    *W(o + 100) = lim;
    *W(o + 108) = 0u - acc;
    *W(o + 88) = 0u - lim;
}

/* (?, record): a new entry at +224 + 10 * the count (+264, which moves on, kept 0 - 3): 1, then +72 /
   +74 / +68 / +70. */
SFA_FUNC(089DFE78, add_entry_264) {
    gaddr p = ARG(1);
    int32_t n = S16(p + 264);
    *H(p + 264) = (uint16_t)(n + 1);
    *H(p + 264) = (uint16_t)(S16(p + 264) & 3);
    gaddr e = p + (uint32_t)(n * 10) + 0xE0;
    *H(e) = 1;
    *H(e + 6) = (uint16_t)S16(p + 68);
    *H(e + 8) = (uint16_t)S16(p + 70);
    *H(e + 2) = (uint16_t)S16(p + 72);
    *H(e + 4) = (uint16_t)S16(p + 74);
}

SFA_FUNC(088B09B8, tick_32_34_a) { tick_32_34(ARG(0)); }

SFA_FUNC(088B4ABC, tick_32_34_b) { tick_32_34(ARG(0)); }


#include "step.h"

#define ROW_X     0x08A3CA60u   /* kind 1's x by the game's +6 */

/* The three shade quads: +36 - +39, +42 - +45, +48 - +51. */
static void shades(gaddr o, uint8_t a, uint8_t b, uint8_t c) {
    for (int i = 0; i < 4; i++) {
        *B(o + 36 + i) = a;
        *B(o + 42 + i) = b;
        *B(o + 48 + i) = c;
    }
}

static void place(gaddr o, uint16_t x, uint16_t y, uint16_t w, uint16_t h) {
    *H(o + 6) = x; *H(o + 10) = y; *H(o + 14) = w; *H(o + 26) = h;
}

/* (row object): +128 counts up; +93 = 1, +55 = 6, +56 / +1 / +3 / +12 / +24 and the shades cleared,
   +136 = 0xFF, +98 = 0xFF, and +94 cleared unless the kind is 0, 0xB or 0xE; then kinds 0 - 16 (the
   table at 0x08A000D0) each set their own. */
SFA_FUNC(088CFCCC, row_object_setup) {
    gaddr o = ARG(0);
    *B(o + 128) = (uint8_t)(*B(o + 128) + 1);
    *B(o + 93) = 1; *B(o + 55) = 6; *B(o + 56) = 0; *B(o + 1) = 0; *B(o + 3) = 0;
    *B(o + 136) = 0xFF;
    *H(o + 12) = 0; *H(o + 24) = 0;
    shades(o, 0, 0, 0);
    uint32_t k = *B(o + 92);
    *H(o + 98) = 0xFF;
    if (k != 0 && k != 0xB && k != 0xE) *H(o + 94) = 0;

    switch (k) {
    case 0: case 7:   /* 0 also sets +3 = 2 */
        *B(o + 56) = 0; *B(o + 136) = 0x80;
        if (k == 0) *B(o + 3) = 2;
        *H(o + 12) = 0; *H(o + 24) = 0;
        *H(o + 14) = 0x60; *H(o + 26) = 0x10;
        return;
    case 1: case 9:   /* 1 then takes x from 0x08A3CA60 by the game's +6 */
        place(o, 0x10, 0x20, 0x40, 0x10);
        shades(o, 0xFF, 0, 0xFF);
        if (k == 1) *H(o + 6) = *H(ROW_X + (uint32_t)*H(GAME + 6) * 2);
        return;
    case 2: case 8:
        *B(o + 56) = 1; *B(o + 136) = 0x80;
        place(o, 0x16, 0xCE, 0xA6, 0x10);
        return;
    case 3: case 10:
        *B(o + 136) = 0x80;
        place(o, 0x2C, 0x86, 0x128, 0x28);
        shades(o, 0x80, 0, 0x80);
        return;
    case 4: case 6:
        *B(o + 55) = 7; *B(o + 56) = 7; *B(o + 136) = 0x80;
        place(o, 0x10, k == 4 ? 0x89 : 0x49, 0x160, 0x1B);
        return;
    case 5:
        *B(o + 56) = 1;
        place(o, 0x10, 0x69, 0x160, 0x1B);
        return;
    case 11:
        *B(o + 55) = 7; *B(o + 56) = 7; *B(o + 136) = 0x80;
        place(o, 0x16, 0xCE, 0xA6, 0x10);
        return;
    case 12:          /* y moves up 32 a step by +96 */
        *B(o + 56) = 0; *B(o + 1) = 0; *B(o + 3) = 0; *B(o + 136) = 0x80;
        place(o, 0x10, (uint16_t)(0xBA - S16(o + 96) * 32), 0x9C, 0x18);
        *H(o + 12) = 0; *H(o + 24) = 0;
        *B(o + 131) = 0;
        shades(o, 0xC0, 0xC0, 0xC0);
        return;
    case 13:
        *B(o + 136) = 0x80;
        place(o, 0xD0, 0x54, 0x94, 0x36);
        shades(o, 0x80, 0, 0x80);
        return;
    case 14:          /* two looks by +94 */
        *B(o + 93) = 0; *B(o + 56) = 0; *B(o + 1) = 0; *B(o + 3) = 0; *B(o + 136) = 0x80;
        *H(o + 12) = 0; *H(o + 24) = 0;
        if (S16(o + 94) == 0) {
            shades(o, 0x76, 0x76, 0xBC);
            place(o, 0xA8, 0x8C, 0x30, 0x10);
        } else {
            shades(o, 0x80, 0, 0x80);
            place(o, 0x98, 0x58, 0x50, 0x38);
        }
        return;
    case 15:
        *B(o + 93) = 0;
        place(o, 0x6A, 0x62, 0xAD, 0x10);
        shades(o, 0x80, 0, 0x80);
        return;
    case 16:          /* two looks by +96 */
        *B(o + 93) = 0; *B(o + 136) = 0x7F;
        if (S16(o + 96) == 0) {
            place(o, 0x66, 0x77, 0xB4, 0xC);
            shades(o, 0, 0, 0xFF);
        } else {
            place(o, 0x66, 0x80, 0xB4, 0x50);
            shades(o, 0, 0, 0);
        }
        return;
    default:
        return;
    }
}


SFA_FUNC(088B4914, step_088B4914) { run_step(c, *B(ARG(0) + 4), 0x08A37518u, 5, 0x088B493Cu); }

SFA_FUNC(088B49C8, step_088B49C8) { run_step(c, *B(ARG(0) + 5), 0x08A37528u, 5, 0x088B49F0u); }

SFA_FUNC(0896A534, step_0896A534) { run_step(c, *B(ARG(0) + 4), 0x08A8B9F4u, 5, 0x0896A55Cu); }



/* ---------------------------------------------------------------- counters */
static void inc8(gaddr a) { *B(a) = (uint8_t)(*B(a) + 1); }

static void inc16(gaddr a, int by) { *H(a) = (uint16_t)(*H(a) + by); }

/* (object): +20 or +16 (16.16 places) moved by -0.5, or +20 by +1.5. */
static void add32(gaddr a, uint32_t v) { *W(a) += v; }

SFA_FUNC(08984738, answer_1_08984738) { RETURN(1); }

SFA_FUNC(088B2A30, count_128_b) { inc8(ARG(0) + 128); }

/* (record): the half-word +6 counted on by 1 or 2; +18 by 2. */
SFA_FUNC(089DF86C, count16_6) { inc16(ARG(0) + 6, 1); }

SFA_FUNC(088AD288, down_1_5_20) { add32(ARG(0) + 20, 0x18000u); }

SFA_FUNC(088BD110, step_on_4_clear_92) { gaddr o = ARG(0); *W(o + 92) = 0; inc8(o + 4); }

/* The camera's record (0x092E88A0) +123 cleared. */
SFA_FUNC(088B3DCC, clear_092E891B) { *B(0x092E88A0u + 123) = 0; }

/* (record): +33, +37, +41 = 1. */
SFA_FUNC(089DFE4C, set_33_37_41) { gaddr r = ARG(0); *B(r + 41) = 1; *B(r + 37) = 1; *B(r + 33) = 1; }

/* (record): +106 = the top four bits of +66, plus 1. */
SFA_FUNC(089DFCC8, top_bits_66_to_106) {
    gaddr r = ARG(0);
    *B(r + 106) = (uint8_t)((((int32_t)S16(r + 66) & 0xF000) >> 12) + 1);
}



#define WRAP20(back, fn) wrap(c, 0x20, 16, back, fn)
#define WRAP10(back, fn) wrap(c, 0x10, 0, back, fn)

void f_088219B0(Cpu *c);
void f_088231C8(Cpu *c);
void f_088233BC(Cpu *c);
void f_089E0054(Cpu *c);

/* One call inside a frame of `frame` bytes with the return address kept at `slot` (+16 in a 0x20
   frame, +0 in a 0x10 one), as the original wrappers do; the callee gets every argument register as
   it came in, and `back` as its return address. */
static void wrap(Cpu *c, uint32_t frame, uint32_t slot, uint32_t back, void (*fn)(Cpu *)) {
    uint32_t ra = c->r[31];
    c->r[29] -= frame;
    *W(c->r[29] + slot) = ra;
    c->r[31] = back;
    fn(c);
    c->r[31] = ra;
    c->r[29] += frame;
}

/* (object): x (+16) moved by its speed (+96), which changes by +104. */
static void move_x(gaddr o) {
    uint32_t speed = *W(o + 96), accel = *W(o + 104);
    *W(o + 16) += speed;
    *W(o + 96) = speed + accel;
}

/* (object): y (+20) moved by its speed (+100), which changes by +108; the new speed back. */
static uint32_t move_y(gaddr o) {
    uint32_t speed = *W(o + 100), accel = *W(o + 108);
    *W(o + 20) += speed;
    *W(o + 100) = speed + accel;
    return speed + accel;
}

SFA_FUNC(088AD2A0, call_088231C8_e) { WRAP20(0x088AD2B0u, f_088231C8); }

SFA_FUNC(088AE2B0, call_088231C8_g) { WRAP20(0x088AE2C0u, f_088231C8); }

SFA_FUNC(0896A518, call_088231C8_r) { WRAP20(0x0896A528u, f_088231C8); }

SFA_FUNC(089CD280, call_088231C8_x) { WRAP20(0x089CD290u, f_088231C8); }

SFA_FUNC(089D99CC, call_088231C8_z) { WRAP20(0x089D99DCu, f_088231C8); }

SFA_FUNC(088B2A40, call_088233BC_d) { WRAP20(0x088B2A50u, f_088233BC); }

SFA_FUNC(08858D38, animate_c) { WRAP20(0x08858D48u, f_088219B0); }

SFA_FUNC(089E0038, call_089E0054) { WRAP10(0x089E0048u, f_089E0054); }

SFA_FUNC(08999408, move_x_b) { move_x(ARG(0)); }

SFA_FUNC(0890CC44, move_y_c) { move_y(ARG(0)); }

SFA_FUNC(08913018, move_y_d) { move_y(ARG(0)); }

/* (record): +108 = 1, +158 / +160 = +68 / +70. */
SFA_FUNC(089DFD40, copy_68_70_to_158) {
    gaddr r = ARG(0);
    int16_t a = S16(r + 68), b = S16(r + 70);
    *B(r + 108) = 1;
    *H(r + 158) = (uint16_t)a;
    *H(r + 160) = (uint16_t)b;
}

/* (object): +64 counted on; 1 once it reaches 13. */
SFA_FUNC(088AC360, count_64_to_13) {
    gaddr o = ARG(0);
    uint16_t n = (uint16_t)(*H(o + 64) + 1);
    *H(o + 64) = n;
    RETURN(n >= 13);
}



void f_08881FB8(Cpu *c);
void f_08912FBC(Cpu *c);
void f_08913018(Cpu *c);

/* Two calls on the same object, kept in s0 (saved at +16 of a 0x20 frame, the return address at +20). */
static void both(Cpu *c, uint32_t back, void (*first)(Cpu *), void (*second)(Cpu *)) {
    gaddr o = ARG(0);
    uint32_t ra = c->r[31], s0 = c->r[16];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = s0; *W(c->r[29] + 20) = ra;
    c->r[16] = o;
    c->r[31] = back; first(c);
    ARG(0) = o; c->r[31] = back + 8; second(c);
    c->r[16] = s0; c->r[31] = ra;
    c->r[29] += 0x20;
}

/* (object): a kind-0x16 object of type 0 made beside it, shown (0x08881FB8 (object, 0, 1, 0x16)). */
SFA_FUNC(08881F94, make_beside_16) { ARG(1) = 0; ARG(2) = 1; ARG(3) = 0x16; WRAP20(0x08881FACu, f_08881FB8); }

SFA_FUNC(08912FEC, both_08912FBC_08913018) { both(c, 0x08913000u, f_08912FBC, f_08913018); }



#define WITH_S0(o) \
    uint32_t ra_ = c->r[31], s0_ = c->r[16]; \
    c->r[29] -= 0x20; *W(c->r[29] + 16) = s0_; *W(c->r[29] + 20) = ra_; c->r[16] = (o)
#define END_S0() do { c->r[16] = s0_; c->r[31] = ra_; c->r[29] += 0x20; } while (0)

void f_0887D990(Cpu *c);
void f_0887D9D0(Cpu *c);

static void call_on(Cpu *c, gaddr o, uint32_t back, void (*fn)(Cpu *)) { ARG(0) = o; c->r[31] = back; fn(c); }

/* (fighter): +9 cleared, 0x0887D9D0; +12 = -1 and +13 = 2 unless +121 is set; then 0x0887D990. */
SFA_FUNC(0887D948, reset_12_13_unless_121) {
    gaddr f = ARG(0); WITH_S0(f);
    *B(f + 9) = 0;
    call_on(c, f, 0x0887D960u, f_0887D9D0);
    if (S8(f + 121) == 0) { ARG(1) = 2; *B(f + 12) = 0xFF; *B(f + 13) = 2; }
    call_on(c, f, 0x0887D980u, f_0887D990);
    END_S0();
}

