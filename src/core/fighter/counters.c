/* The counter out of a block and the moves out of a guard: the shared checks every character's command
 * list ends with, each character's counter (the same few lines around its own start), and the
 * strength and meter such a move starts with.
 *
 * A fighter here: +4 - +7 its state, +73 in the air, +81 a strength asked for, +117 its reaction (0xFF
 * a block), +194 / +552 its strength, +251 a frozen screen, +366 its gauge (s16), +386 its choice, +556
 * / +557 / +646 the guard limit, its lowest and the old one, +584 the counters so far, +816 a push.
 *
 * No test scenario plays the counters (they need a choice other than the default, or a blocked attack
 * to counter): they are checked by the snapshot test alone.
 */
#include "../decomp.h"
#include "../guest_mem.h"

#define GAME           0x08E75910u
#define G_PLAYERS      57            /* s8: 3 both players fight */
#define G_HOLD_38      38
#define BATTLE         0x092E1228u
#define B_HOLD_13      13            /* two bytes */

#define F_AIR          73
#define F_ASKED        81            /* s8 */
#define F_REACTION     117
#define F_STRENGTH     194
#define F_FREEZE       251
#define F_SETTLED      270
#define F_GAUGE        366           /* s16 */
#define F_IS_CPU       373
#define F_CHOICE       386           /* s8 */
#define F_STRENGTH_NOW 552
#define F_GUARD_LIMIT  556           /* s8 */
#define F_GUARD_LOWEST 557           /* s8 */
#define F_564          564
#define F_COUNTERS     584           /* s16 */
#define F_GUARD_OLD    646
#define F_COUNTERED    695
#define F_CROUCHING    696
#define F_PUSH         816           /* a word */
#define F_PRESSED      760           /* u16 */
#define F_RELEASED     762           /* u16 */
#define F_TIMING_548   548
#define F_TIMING_662   662           /* s16 */
#define F_TIMING_664   664           /* s16 */
#define BATTLE_WORD_356 356
#define COUNTER_COST   0x48          /* half the gauge */
#define COUNTER_COST_0 0x30          /* with choice 0 */
#define GAINS_BY_STRENGTH 0x08A1BDF8u   /* s16 by strength */

void f_0886CA2C(Cpu *c);   /* (fighter, n): the gauge by n */
void f_08836E60(Cpu *c);   /* (n): a player's mark */
void f_088632C4(Cpu *c);   /* (fighter): both leaders are winning poses away */
void f_0886B468(Cpu *c);   /* (fighter): its pair's record */
void f_08864D40(Cpu *c);   /* (fighter): its slot set */
void f_0886DC3C(Cpu *c);   /* (fighter, n): +644 cleared */
void f_0886C164(Cpu *c);   /* (fighter, a, b): a move may start */
void f_0886C08C(Cpu *c);   /* (fighter, a, b): the guard move */
void f_0886D34C(Cpu *c);   /* (fighter, which, -1): the strength picked */

static int in_state(gaddr fighter, int a, int b) { return *B(fighter + 4) == a && *B(fighter + 5) == b; }

/* (fighter): strength 2; the gauge's gain at it when the gauge is past its cost, else the strength by
   the gauge (0 under 96, 1 under 144, else 2) and its gain. */
SFA_FUNC(0886D5D0, meter_by_distance_2) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STRENGTH_NOW) = 2;
    int32_t strength = S8(fighter + F_STRENGTH_NOW);
    *B(fighter + F_STRENGTH) = 2;
    int32_t cost = (int16_t)(-S16(GAINS_BY_STRENGTH + (uint32_t)(strength * 2)));
    int32_t gauge = S16(fighter + F_GAUGE);
    if (cost < gauge) {
        *B(fighter + F_STRENGTH_NOW) = (uint8_t)S8(fighter + F_STRENGTH);
        ARG(0) = fighter; ARG(1) = 0u - (uint32_t)cost; f_0886CA2C(c);
        return;
    }
    int32_t by = gauge >= 144 ? 2 : gauge >= 96 ? 1 : 0;
    *B(fighter + F_STRENGTH) = (uint8_t)by; *B(fighter + F_STRENGTH_NOW) = (uint8_t)by;
    ARG(0) = fighter; ARG(1) = (uint32_t)S16(GAINS_BY_STRENGTH + (uint32_t)(by * 2)); f_0886CA2C(c);
}

/* (fighter): with a strength asked for, the gain at strength 2; with no choice strength 2 and +644
   cleared; with a choice the strength picked (`which`). */
static void start_by_asked(Cpu *c, uint32_t which) {
    gaddr fighter = ARG(0);
    int32_t asked = S8(fighter + F_ASKED);
    if (asked != 0) { ARG(1) = (uint32_t)asked; f_0886D5D0(c); return; }
    if (S8(fighter + F_CHOICE) == -1) {
        *B(fighter + F_STRENGTH) = 2; *B(fighter + F_STRENGTH_NOW) = 2;
        ARG(1) = 2; ARG(2) = 0xFFFFFFFFu; f_0886DC3C(c);
        return;
    }
    ARG(1) = which; ARG(2) = 0xFFFFFFFFu; f_0886D34C(c);
}
SFA_FUNC(0886D2EC, start_81_0) { start_by_asked(c, 0); }
SFA_FUNC(0886D3E0, start_81_1) { start_by_asked(c, 1); }

/* (fighter): a player's mark 3 for a person's fighter, unless both players fight. */
SFA_FUNC(08837130, player_mark_3) {
    if (S8(GAME + G_PLAYERS) != 3 && S8(ARG(0) + F_IS_CPU) == 0) { ARG(0) = 3; f_08836E60(c); }
}

/* (fighter): 1 when the counter out of a block can be paid for and is: not with choice -1; the gauge
   holds 72 (48 with choice 0); no push; blocking (1.1, reaction 0xFF) on the ground with the fight
   running and fewer than 8 counters. Then the gauge pays, the pair's +356 = 10, the player's mark and
   its slot, the guard limit 16 less (16 at least; the old one and the lowest kept), +695 set, the
   strength asked for from +564, +696 / +270 cleared and +644 cleared. */
SFA_FUNC(0886C380, counter_pay) {
    gaddr fighter = ARG(0);
    int32_t choice = S8(fighter + F_CHOICE);
    int32_t cost = choice == 0 ? COUNTER_COST_0 : COUNTER_COST;
    RETURN(0);
    if (choice == -1 || S16(fighter + F_GAUGE) < cost || *W(fighter + F_PUSH) != 0 || !in_state(fighter, 1, 1)
        || *B(fighter + F_REACTION) != 0xFF || S8(fighter + F_AIR) != 0
        || (S8(BATTLE + B_HOLD_13) | S8(BATTLE + B_HOLD_13 + 1) | S8(GAME + G_HOLD_38)) != 0) return;
    ARG(0) = fighter; f_088632C4(c);
    if (c->r[2] != 0 || S16(fighter + F_COUNTERS) >= 8) { RETURN(0); return; }
    ARG(0) = fighter; ARG(1) = (uint32_t)-cost; f_0886CA2C(c);
    ARG(0) = fighter; f_0886B468(c);
    *B(c->r[2] + BATTLE_WORD_356) = 10;
    ARG(0) = fighter; f_08837130(c);
    ARG(0) = fighter; f_08864D40(c);
    int32_t limit = S8(fighter + F_GUARD_LIMIT);
    *B(fighter + F_GUARD_LIMIT) = (uint8_t)(limit - 16);
    *B(fighter + F_GUARD_OLD) = (uint8_t)limit;
    *B(fighter + F_COUNTERED) = 1;
    if (S8(fighter + F_GUARD_LIMIT) < 16) *B(fighter + F_GUARD_LIMIT) = 0x10;
    limit = S8(fighter + F_GUARD_LIMIT);
    if (limit < S8(fighter + F_GUARD_LOWEST)) *B(fighter + F_GUARD_LOWEST) = (uint8_t)limit;
    int8_t asked = S8(fighter + F_564);
    *B(fighter + F_CROUCHING) = 0; *B(fighter + F_ASKED) = (uint8_t)asked; *B(fighter + F_SETTLED) = 0;
    ARG(0) = fighter; f_0886DC3C(c);
    RETURN(1);
}

/* (fighter): the move out of a guard when the gauge holds 72 and the screen isn't frozen: straight
   from 1.1.2.0 (the guard move with 1, 0); else on the ground when a move may start (1, 1), the guard
   move with 1, 1. Gives its result, or 0. */
SFA_FUNC(0886C7E4, guard_move_try) {
    gaddr fighter = ARG(0);
    if (S16(fighter + F_GAUGE) < 72 || S8(fighter + F_FREEZE) != 0) { RETURN(0); return; }
    uint32_t second = 0;
    if (!(in_state(fighter, 1, 1) && *B(fighter + 6) == 2 && *B(fighter + 7) == 0)) {
        second = 1;
        if (S8(fighter + F_AIR) != 0) { RETURN(0); return; }
        ARG(0) = fighter; ARG(1) = 1; ARG(2) = 1; f_0886C164(c);
        if (c->r[2] == 0) { RETURN(0); return; }
    }
    ARG(0) = fighter; ARG(1) = 1; ARG(2) = second; f_0886C08C(c);
}

/* (fighter): 0 in state 1.0.5, else 1. */
SFA_FUNC(0886C9F0, not_in_state_5) {
    gaddr fighter = ARG(0);
    RETURN(!(in_state(fighter, 1, 0) && *B(fighter + 6) == 5));
}

/* (fighter): a move's timings by the buttons pressed or held: the two light ones 0 / 15 / 5, the two
   middle ones 0 / 48 / 16, else 4 / 81 / 27; +270 set. */
SFA_FUNC(0886DD68, timings_by_buttons) {
    gaddr fighter = ARG(0);
    uint32_t buttons = (*H(fighter + F_PRESSED) | *H(fighter + F_RELEASED)) & 0x3F0;
    uint32_t kind = buttons == 0x90 ? 0 : buttons == 0x120 ? 1 : 2;
    static const uint8_t TIMINGS[3][3] = { { 0, 0xF, 5 }, { 0, 0x30, 0x10 }, { 4, 0x51, 0x1B } };
    *B(fighter + F_TIMING_548) = TIMINGS[kind][0];
    *H(fighter + F_TIMING_662) = TIMINGS[kind][1];
    *H(fighter + F_TIMING_664) = TIMINGS[kind][2];
    *B(fighter + F_SETTLED) = 1;
}

/* A character's counter: 1 when it can be paid for (counter_pay) and its own start runs; else 0. */
static void counter_try(Cpu *c, GuestFunc start) {
    gaddr fighter = ARG(0);
    f_0886C380(c);
    if (c->r[2] == 0) { RETURN(0); return; }
    ARG(0) = fighter; start(c);
    RETURN(1);
}

void f_088EEDE8(Cpu *c); void f_088F2E60(Cpu *c); void f_088F7AA0(Cpu *c); void f_08902134(Cpu *c);
void f_089066E0(Cpu *c); void f_08909A6C(Cpu *c); void f_08918F74(Cpu *c); void f_08920DB0(Cpu *c);
void f_08925FB8(Cpu *c); void f_0892ABD8(Cpu *c); void f_0892FFD0(Cpu *c); void f_0893D604(Cpu *c);
void f_08943830(Cpu *c); void f_08949A88(Cpu *c); void f_0894FBFC(Cpu *c); void f_089536AC(Cpu *c);
void f_08958768(Cpu *c); void f_0895CC20(Cpu *c); void f_08962DAC(Cpu *c); void f_089675B8(Cpu *c);
void f_0896C9A4(Cpu *c); void f_089736F4(Cpu *c); void f_0898A6E8(Cpu *c); void f_0898F078(Cpu *c);
void f_08994988(Cpu *c); void f_089A5FA0(Cpu *c); void f_089AAED8(Cpu *c); void f_089B0A9C(Cpu *c);

/* (fighter): each character's counter, with its own start. */
SFA_FUNC(088EED9C, counter_try_eed9c) { counter_try(c, f_088EEDE8); }
SFA_FUNC(088F2E14, counter_try_f2e14) { counter_try(c, f_088F2E60); }
SFA_FUNC(088F7A54, counter_try_f7a54) { counter_try(c, f_088F7AA0); }
SFA_FUNC(089020E8, counter_try_020e8) { counter_try(c, f_08902134); }
SFA_FUNC(08906694, counter_try_06694) { counter_try(c, f_089066E0); }
SFA_FUNC(08909A20, counter_try_09a20) { counter_try(c, f_08909A6C); }
SFA_FUNC(08918F28, counter_try_18f28) { counter_try(c, f_08918F74); }
SFA_FUNC(08920D64, counter_try_20d64) { counter_try(c, f_08920DB0); }
SFA_FUNC(08925F6C, counter_try_25f6c) { counter_try(c, f_08925FB8); }
SFA_FUNC(0892AB8C, counter_try_2ab8c) { counter_try(c, f_0892ABD8); }
SFA_FUNC(0892FF84, counter_try_2ff84) { counter_try(c, f_0892FFD0); }
SFA_FUNC(0893D5B8, counter_try_3d5b8) { counter_try(c, f_0893D604); }
SFA_FUNC(089437E4, counter_try_437e4) { counter_try(c, f_08943830); }
SFA_FUNC(08949980, counter_try_49980) { counter_try(c, f_08949A88); }
SFA_FUNC(0894FBB0, counter_try_4fbb0) { counter_try(c, f_0894FBFC); }
SFA_FUNC(08953660, counter_try_53660) { counter_try(c, f_089536AC); }
SFA_FUNC(0895871C, counter_try_5871c) { counter_try(c, f_08958768); }
SFA_FUNC(0895CBD4, counter_try_5cbd4) { counter_try(c, f_0895CC20); }
SFA_FUNC(08962D60, counter_try_62d60) { counter_try(c, f_08962DAC); }
SFA_FUNC(0896756C, counter_try_6756c) { counter_try(c, f_089675B8); }
SFA_FUNC(0896C958, counter_try_6c958) { counter_try(c, f_0896C9A4); }
SFA_FUNC(089736A8, counter_try_736a8) { counter_try(c, f_089736F4); }
SFA_FUNC(0898A69C, counter_try_8a69c) { counter_try(c, f_0898A6E8); }
SFA_FUNC(0898F02C, counter_try_8f02c) { counter_try(c, f_0898F078); }
SFA_FUNC(0899493C, counter_try_9493c) { counter_try(c, f_08994988); }
SFA_FUNC(089A5F54, counter_try_a5f54) { counter_try(c, f_089A5FA0); }
SFA_FUNC(089AAE8C, counter_try_aae8c) { counter_try(c, f_089AAED8); }
SFA_FUNC(089B0A50, counter_try_b0a50) { counter_try(c, f_089B0A9C); }

/* ---- each character's counter start ---- */

#define F_FACING       11
#define F_OPPONENT     92
#define F_REACTION_127 127
#define F_JUMP_FLAG    193
#define F_SPECIAL_FLAG 235
#define F_PART_STANCE  236
#define F_WAIT_573     573
#define F_TOWARDS      697
#define F_777          777

void f_088616EC(Cpu *c);   /* (fighter, n): animation n of its second list */

typedef struct { uint8_t move, mark, wait, animation; int8_t jump_flag; uint8_t set_777; } CounterStart;

/* A counter's start: 1.0.7.0 with its move, facing the opponent, +235 set, +696 / +127 cleared, the
   opponent's +127 marked, the wait +573, maybe +193 and +777, and its animation. */
static void counter_start(Cpu *c, const CounterStart *k) {
    gaddr fighter = ARG(0), opponent = *W(fighter + F_OPPONENT);
    *B(fighter + 4) = 1; *B(fighter + 5) = 0; *B(fighter + 6) = 7; *B(fighter + 7) = 0;
    *B(fighter + F_PART_STANCE) = k->move;
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    *B(fighter + F_SPECIAL_FLAG) = 1; *B(fighter + F_CROUCHING) = 0; *B(fighter + F_REACTION_127) = 0;
    *B(opponent + F_REACTION_127) = k->mark;
    *B(fighter + F_WAIT_573) = k->wait;
    if (k->jump_flag >= 0) *B(fighter + F_JUMP_FLAG) = (uint8_t)k->jump_flag;
    if (k->set_777) *B(fighter + F_777) = 1;
    ARG(1) = k->animation; f_088616EC(c);
}
SFA_FUNC(0899B32C, counter_start_9b32c) { static const CounterStart k = { 3, 0x18, 0x1C, 5, -1, 0 }; counter_start(c, &k); }
SFA_FUNC(089151D0, counter_start_151d0) { static const CounterStart k = { 7, 0x16, 0x1A, 4, -1, 1 }; counter_start(c, &k); }
SFA_FUNC(0891523C, counter_start_1523c) { static const CounterStart k = { 5, 0x15, 0x19, 3, -1, 1 }; counter_start(c, &k); }
SFA_FUNC(089844E0, counter_start_844e0) { static const CounterStart k = { 7, 0x15, 0x19, 7, -1, 1 }; counter_start(c, &k); }
SFA_FUNC(0899EE54, counter_start_9ee54) { static const CounterStart k = { 3, 0x18, 0x1C, 0x36, 0, 1 }; counter_start(c, &k); }
SFA_FUNC(089A36EC, counter_start_a36ec) { static const CounterStart k = { 3, 0x18, 0x1C, 0x1F, 1, 1 }; counter_start(c, &k); }

/* A counter's start for move 2: 1.0.7.`step` facing the opponent, +235 and +777 set, +696 / +127 /
   +193 cleared, maybe heavy strength, the opponent's +127 marked, the wait +573 and its animation. */
static void counter_2_start(Cpu *c, uint8_t step, int heavy, uint8_t mark, uint8_t wait, uint32_t animation) {
    gaddr fighter = ARG(0), opponent = *W(fighter + F_OPPONENT);
    *B(fighter + 4) = 1; *B(fighter + 5) = 0; *B(fighter + 6) = 7; *B(fighter + 7) = step;
    *B(fighter + F_PART_STANCE) = 2; *B(fighter + F_CROUCHING) = 0; *B(fighter + F_SPECIAL_FLAG) = 1;
    int8_t facing = S8(fighter + F_TOWARDS);
    if (heavy) *B(fighter + F_STRENGTH) = 2;
    *B(fighter + F_REACTION_127) = 0; *B(fighter + F_FACING) = (uint8_t)facing;
    *B(opponent + F_REACTION_127) = mark;
    *B(fighter + F_WAIT_573) = wait; *B(fighter + F_JUMP_FLAG) = 0; *B(fighter + F_777) = 1;
    ARG(1) = animation; f_088616EC(c);
}
SFA_FUNC(0899EDE0, counter_2_start_9ede0) { counter_2_start(c, 0, 1, 0x21, 0x25, 0x36); }
SFA_FUNC(089A3678, counter_2_start_a3678) { counter_2_start(c, 4, 0, 0x1C, 0x20, 0x1E); }

/* ---- move 11's counter, and the paid escape ---- */

#define F_ROUTINES_C   416           /* its routine table: +104 / +108 the escape starts */
#define F_ESCAPED      553
#define F_ESCAPES_LEFT 554           /* s8 */
#define F_266          266
#define ESCAPE_COST    72

/* (fighter): move 11's counter: 1.0.7.0 facing the opponent, +235 and +777 set, +696 / +127 cleared,
   the opponent's +127 = 0x1A, a wait of 0x1E, animation 0x19; gives 1. */
SFA_FUNC(0897C42C, move_11_counter_start) {
    static const CounterStart k = { 0xB, 0x1A, 0x1E, 0x19, -1, 1 };
    counter_start(c, &k);
    RETURN(1);
}

/* (fighter): the paid escape: the pair's +356 = 10, +553 set, an escape fewer, +266 cleared, the gauge
   pays 72, and the character's own start for an opponent on the ground or in the air. The start may
   read the fighter from s0. */
SFA_FUNC(08863940, escape_paid_start) {
    gaddr fighter = ARG(0);
    uint32_t s0 = c->r[16];
    c->r[16] = fighter;
    f_0886B468(c);
    *B(c->r[2] + BATTLE_WORD_356) = 10;
    int32_t left = S8(fighter + F_ESCAPES_LEFT);
    *B(fighter + F_ESCAPED) = 1;
    *B(fighter + F_ESCAPES_LEFT) = (uint8_t)(left - 1);
    *B(fighter + F_266) = 0;
    ARG(0) = fighter; ARG(1) = (uint32_t)-ESCAPE_COST; f_0886CA2C(c);
    int air = S8(*W(fighter + F_OPPONENT) + F_AIR) != 0;
    gaddr start = *W(*W(fighter + F_ROUTINES_C) + (air ? 108u : 104u));
    ARG(1) = start; ARG(0) = fighter;
    rt_call_indirect(c, start);
    c->r[16] = s0;
}

/* ---- whether a fighter may start a move ---- */

#define F_HELD_135     135
#define F_STATUS       792           /* a word */
#define F_542          542
#define F_643          643
#define F_80           80
#define F_702          702
#define F_262          262

/* (fighter, taking): 1 when it may start a move: in 1.0 (with a frozen screen, neither +262 nor the
   fight held); not in part 8 or 9; part 7 only with a frozen screen, or when taking with +792's
   0x600004 (then not held); part 5 when not held and with +792's 0x500002, +643 (taking), +542 or +80;
   and +702 clear. Else 0. */
SFA_FUNC_WRAPPED(0886C164, fighter_may_start, anthology_may_start) {
    gaddr fighter = ARG(0);
    uint32_t taking = ARG(1);
    uint32_t part = *B(fighter + 6);
    int ok = 1;
    if (!in_state(fighter, 1, 0)) ok = 0;
    else if (S8(fighter + F_FREEZE) != 0 && (S8(fighter + F_262) | S8(BATTLE + B_HOLD_13)) != 0) ok = 0;
    else if (part == 8 || part == 9) ok = 0;
    else if (part == 7) {
        int status = taking != 0 && (*W(fighter + F_STATUS) & 0x600004u) != 0;
        if (S8(fighter + F_FREEZE) == 0 && !status) ok = 0;
        else if (status && S8(fighter + F_HELD_135) != 0) ok = 0;
    } else if (part == 5) {
        if (S8(fighter + F_HELD_135) != 0) ok = 0;
        else if (!(*W(fighter + F_STATUS) & 0x500002u) && !(taking != 0 && S8(fighter + F_643) != 0)
                 && S8(fighter + F_542) == 0 && S8(fighter + F_80) == 0) ok = 0;
    }
    if (ok && S8(fighter + F_702) != 0) ok = 0;
    RETURN(ok);
}

/* (fighter, -, n): its hits and +778 cleared; unless both leaders are winning poses away, it starts
   over (0x0886C040 with n) and gives 1 when the screen is frozen or the fight isn't held (BATTLE + 84
   without +36: only when not held). Else 0. */
void f_0886C040(Cpu *c);   /* (fighter, n): its +81 reset */
#define B_84           84
#define B_36           36
SFA_FUNC(0886C08C, fighter_try_reset) {
    gaddr fighter = ARG(0);
    uint32_t n = ARG(2);
    *B(fighter + 125) = 0; *B(fighter + 126) = 0; *H(fighter + 778) = 0;
    f_088632C4(c);
    int reset = 0;
    if (c->r[2] == 0) {
        int held = (S8(BATTLE + B_HOLD_13) | S8(BATTLE + B_HOLD_13 + 1) | S8(GAME + G_HOLD_38)) != 0;
        if (S8(BATTLE + B_84) != 0 && S8(BATTLE + B_36) == 0) reset = !held;
        else reset = S8(fighter + F_FREEZE) != 0 || !held;
    }
    if (!reset) { RETURN(0); return; }
    ARG(0) = fighter; ARG(1) = n; f_0886C040(c);
    RETURN(1);
}

/* ---- a reset when the fighter is free, or by the gauge ---- */

/* Straight from 1.1.2.0 to the reset (taking, 0); else on the ground only when a move may start
   (taking, 1), then the reset (taking, 1). 0 otherwise. */
static void reset_when_free(Cpu *c, gaddr fighter, uint32_t taking) {
    uint32_t second = 0;
    if (!(in_state(fighter, 1, 1) && *B(fighter + 6) == 2 && *B(fighter + 7) == 0)) {
        second = 1;
        if (S8(fighter + F_AIR) != 0) { RETURN(0); return; }
        ARG(0) = fighter; ARG(1) = taking; ARG(2) = 1; f_0886C164(c);
        if (c->r[2] == 0) { RETURN(0); return; }
    }
    ARG(0) = fighter; ARG(1) = taking; ARG(2) = second; f_0886C08C(c);
}

/* (fighter): the reset when it is free (not taking). */
SFA_FUNC(0886BF84, fighter_reset_when_free) { reset_when_free(c, ARG(0), 0); }

/* (fighter): with its gauge at 0x30 (choice 0), 0x90 (choice -1) or 0x48 and no frozen screen, the
   reset when it is free (taking); else 0. */
SFA_FUNC_WRAPPED(0886C6EC, fighter_reset_by_gauge, anthology_super_gauge) {
    gaddr fighter = ARG(0);
    int32_t choice = S8(fighter + F_CHOICE);
    int32_t need = choice == 0 ? 0x30 : choice == -1 ? 0x90 : 0x48;
    if (S16(fighter + F_GAUGE) < need || S8(fighter + F_FREEZE) != 0) { RETURN(0); return; }
    reset_when_free(c, fighter, 1);
}
