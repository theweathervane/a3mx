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


void f_08821368(Cpu *c);
void f_0882196C(Cpu *c);
void f_08822EAC(Cpu *c);
void f_088230F4(Cpu *c);
void f_0882324C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886DC3C(Cpu *c);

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

/* (fighter): 1 when its +386 passes (`any_set`: is clear; otherwise: is not above zero) and its
   +366 is at least `least`, else 0 (a1 and a0 left as the original leaves them). */
static void fighter_ready(Cpu *c, int any_set, int32_t least) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    if (any_set ? c->r[5] != 0 : (int32_t)c->r[5] > 0) { c->r[2] = 0; return; }
    ARG(0) = (int32_t)S16(f + 366) < least;
    c->r[2] = ARG(0) == 0;
}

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

/* (fighter): 1 when its +386 is clear and its +366 (unsigned) is at least 144 or 48. */
static void fighter_ready_u(Cpu *c, int32_t least) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    if (c->r[5] != 0) { c->r[2] = 0; return; }
    ARG(0) = (int32_t)(uint32_t)*H(f + 366) < least;
    c->r[2] = ARG(0) == 0;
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

/* (obj): +193 takes +194, +196..+199 cleared; 1 returned. */
SFA_FUNC(089152F4, obj_take_194) {
    gaddr o = ARG(0);
    ARG(1) = (uint32_t)S8(o + 194);
    *B(o + 196) = 0;
    *B(o + 193) = (uint8_t)ARG(1);
    *B(o + 197) = 0; *B(o + 198) = 0; *B(o + 199) = 0;
    c->r[2] = 1;
}

SFA_FUNC(0894FEC8, fighter_free_c) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386);
    c->r[2] = 0;
    if ((int32_t)ARG(1) < 0) return;
    ARG(0) = *B(f + 536);
    if (ARG(0) != 0) return;
    c->r[2] = 1;
}

SFA_FUNC(08952048, set_7_then_616ec_b) {
    c->r[29] -= 0x20;
    ARG(1) = 1;
    *B(ARG(0) + 7) = 1;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0;
    f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): +96 becomes the word its +194 picks from the table at 0x08A8314C. */
SFA_FUNC(08954750, obj_96_from_314c) {
    ARG(1) = *W(0x08A8314Cu + ((uint32_t)S8(ARG(0) + 194) << 2));
    *W(ARG(0) + 96) = ARG(1);
}

SFA_FUNC(08956880, obj_move_y_a) { move_by(c, 20, 100, 108); }

SFA_FUNC(0895A6B0, obj_move_y_b) { move_by(c, 20, 100, 108); }

/* (fighter): 1 when its +366, as an unsigned half-word, is at least 48. Two copies. */
SFA_FUNC(08958E48, fighter_at_least_48_u_a) {
    ARG(0) = (uint32_t)(uint16_t)S16(ARG(0) + 366);
    ARG(0) = (int32_t)ARG(0) < 48;
    c->r[2] = ARG(0) == 0;
}

/* (fighter): +641 = 1, +656 = 5, then 0x0886DC3C on it (0x20 frame). */
SFA_FUNC(0886D440, fighter_641_656_then_dc3c) {
    c->r[29] -= 0x20;
    ARG(1) = 1; ARG(2) = 5;
    *B(ARG(0) + 641) = 1;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 656) = 5;
    f_0886DC3C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(0894FF74, fighter_ready_48_h) { fighter_ready(c, 1, 48); }

SFA_FUNC(0894FFA0, fighter_ready_48_i) { fighter_ready(c, 1, 48); }

SFA_FUNC(08953C2C, fighter_ready_48_j) { fighter_ready(c, 1, 48); }

SFA_FUNC(0894FF48, fighter_ready_48_up_b) { fighter_ready(c, 0, 48); }

SFA_FUNC(0895A1DC, up_7_then_616ec_b) { up_7_then_616ec(c, 0x0895A1F8u); }

/* (obj): the 34 words from +0x350 cleared (left: a0 = 34, a1 past them, a2 = 0). */
SFA_FUNC(0895A798, clear_34_words_350) {
    gaddr p = ARG(0) + 0x350;
    for (int i = 0; i < 34; i++, p += 4) *W(p) = 0;
    ARG(0) = 34; ARG(1) = p; ARG(2) = 0;
}

SFA_FUNC(089AFA2C, forget_40_m) { forget_40_then_2324c(c, 0x089AFA48u); }

SFA_FUNC(089AB394, fighter_ready_48_l) { fighter_ready(c, 1, 48); }

SFA_FUNC(089AB404, fighter_ready_144_up_b) { fighter_ready(c, 0, 144); }

/* (fighter): 1 when its +386 has no bit 7 and its +366 is at least 144, else 0. */
SFA_FUNC(0897C5BC, fighter_ready_144_bit7) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386) & 0x80u;
    if (ARG(1) != 0) { c->r[2] = 0; return; }
    ARG(0) = (uint32_t)S16(f + 366);
    c->r[2] = (int32_t)ARG(0) >= 144;
}

/* (fighter): when its +386 is not below zero, +196..+199 are cleared and 1 returned; else 0. */
SFA_FUNC(0891538C, fighter_clear_196s) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386);
    if ((int32_t)ARG(1) < 0) { c->r[2] = 0; return; }
    *B(f + 196) = 0; *B(f + 197) = 0; *B(f + 198) = 0; *B(f + 199) = 0;
    c->r[2] = 1;
}

SFA_FUNC(08952328, count_82_down_then_7_b) {
    ARG(1) = (uint32_t)S16(ARG(0) + 82) - 1u;
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 16);
    int left = ARG(1) != 0;
    if (!left) *B(ARG(0) + 7) = 2;
}

SFA_FUNC(08957004, owner_forget_40_b) { owner_forget(c, 40, 0x08957024u); }

SFA_FUNC(08953BE4, fighter_not_1_at_48_b) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386);
    c->r[2] = 1;
    if (ARG(1) != 1) {
        ARG(0) = (int32_t)S16(f + 366) < 48;
        if (ARG(0) == 0) return;
    }
    c->r[2] = 0;
}

SFA_FUNC(08953CD0, fighter_is_1_at_72_b) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386);
    c->r[2] = 1;
    if (ARG(1) == 1) {
        ARG(0) = (int32_t)S16(f + 366) < 72;
        if (ARG(0) == 0) return;
    }
    c->r[2] = 0;
}

/* (obj, i): 0x0882196C on (obj, word i of the table at 0x08A7EDCC) (0x20 frame). */
SFA_FUNC(08957704, call_1196c_from_edcc) {
    c->r[29] -= 0x20;
    ARG(2) = 0x08A7EDCCu;
    ARG(1) = (ARG(1) << 2) + 0x08A7EDCCu;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(1));
    f_0882196C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(08958E18, fighter_ready_u144) { fighter_ready_u(c, 144); }

/* (fighter): 1 when its +386 has no bit 7 and its +366 is at least 48, else 0. */
SFA_FUNC(0897C568, fighter_ready_48_bit7) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386) & 0x80u;
    c->r[2] = 0;
    if (ARG(1) != 0) return;
    ARG(0) = (int32_t)S16(f + 366) < 48;
    if (ARG(0) != 0) return;
    c->r[2] = 1;
}

SFA_FUNC(0898F280, fighter_not_1_at_48_d) { fighter_not_1_at(c, 48); }

SFA_FUNC(089AEAE8, step_7_is_1_then_616ec_d) { step_1_then(c, 7, f_088616EC, 0x089AEB08u); }

SFA_FUNC(08955638, tail_7_up_keep_132_b) { tail_7_up_keep_132(c, 0x08955658u); }

/* (obj): its +7 one up and +1 = 1, then 0x088616EC on (obj, 0x32) (0x20 frame). */
SFA_FUNC(08957F94, step_7_up_1_then_616ec) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7) + 1u;
    ARG(2) = 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    *B(ARG(0) + 1) = 1;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x32;
    f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its +692 becomes 1 or 2, by bit 0 of 0x08821368's answer (0x10 frame, s0 at +0). */
SFA_FUNC(08957FF8, obj_692_from_21368) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[31];
    c->r[16] = ARG(0);
    f_08821368(c);
    ARG(0) = (c->r[2] & 1) + 1u;
    *B(c->r[16] + 692) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29]); c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

SFA_FUNC(0898F24C, fighter_600_ready_144_a) { fighter_600_ready_144(c); }

SFA_FUNC(089AB35C, fighter_ready_48_536_d) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386);
    if (ARG(1) != 0) { c->r[2] = 0; return; }
    ARG(1) = (int32_t)S16(f + 366) < 48;
    if (ARG(1) != 0) { c->r[2] = 0; return; }
    ARG(0) = *B(f + 536);
    c->r[2] = ARG(0) == 0;
}

SFA_FUNC(089AB468, fighter_free_251_or_not_542_c) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386);
    if ((int32_t)ARG(1) < 0) { c->r[2] = 0; return; }
    ARG(1) = (uint32_t)S8(f + 251);
    if (ARG(1) == 0) {
        ARG(0) = (uint32_t)S8(f + 542);
        if (ARG(0) != 0) { c->r[2] = 0; return; }
    }
    c->r[2] = 1;
}

SFA_FUNC(08954954, obj_launch_b) {
    gaddr o = ARG(0);
    *B(o + 7) = (uint8_t)(*B(o + 7) + 1u);
    *W(o + 96) = 0x20000;
    *W(o + 100) = 0x78000;
    *W(o + 104) = 0;
    *W(o + 108) = 0xFFFFA000u;
}

/* (fighter): unless its +77 is set, +7 = 2 and +73 = 1; then 0x08861848 (0x20 frame). */
SFA_FUNC(089AB5B4, step_2_unless_77_then_61848) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    int held = ARG(1) != 0;
    ARG(1) = 2;
    if (!held) {
        ARG(2) = 1;
        *B(ARG(0) + 7) = 2;
        *B(ARG(0) + 73) = 1;
    }
    f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089ADC84, step_11_then_616ec_194) { step_then_616ec_by_194(c, 0x11, 0x3F, 0x089ADCACu); }

SFA_FUNC(089ADE7C, step_9_then_616ec_194) { step_then_616ec_by_194(c, 9, 0x37, 0x089ADEA4u); }

/* (fighter): when its +386 is clear (or, below, not 1) and its +366 at least 49, +196..+199 are
   cleared and 1 returned; else 0. */
SFA_FUNC(08915314, fighter_ready_49_clear_196s) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386);
    if (ARG(1) != 0) { c->r[2] = 0; return; }
    ARG(1) = (int32_t)S16(f + 366) < 49;
    if (ARG(1) != 0) { c->r[2] = 0; return; }
    *B(f + 196) = 0; *B(f + 197) = 0; *B(f + 198) = 0; *B(f + 199) = 0;
    c->r[2] = 1;
}

SFA_FUNC(08915350, fighter_not_1_49_clear_196s) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386);
    c->r[2] = 1;
    if (ARG(1) == 1) { c->r[2] = 0; return; }
    ARG(1) = (int32_t)S16(f + 366) < 49;
    if (ARG(1) != 0) { c->r[2] = 0; return; }
    *B(f + 196) = 0; *B(f + 197) = 0; *B(f + 198) = 0; *B(f + 199) = 0;
}

SFA_FUNC(08952580, step_4_with_owner_e988) { step_with_owner(c, 4, 0x08A7E988u, 0x089525ACu); }

SFA_FUNC(0894FE60, fighter_193_from_290_b) {
    ARG(1) = *H(ARG(0) + 290);
    *B(ARG(0) + 193) = 0;
    ARG(2) = ARG(1) & 3;
    c->r[2] = 1;
    if (ARG(2) == 3) return;
    ARG(1) &= 2;
    int bit1 = ARG(1) != 0;
    *B(ARG(0) + 193) = bit1 ? 2 : 1;
}

/* (fighter): when its +123 is set, it is cleared and the +82 count goes one down; at zero its +234
   becomes 1. */
SFA_FUNC(08951444, fighter_count_82_on_123) {
    ARG(1) = (uint32_t)S8(ARG(0) + 123);
    if (ARG(1) == 0) return;
    ARG(1) = (uint32_t)S16(ARG(0) + 82);
    *B(ARG(0) + 123) = 0;
    ARG(1) -= 1;
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 16);
    int left = ARG(1) != 0;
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
    f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) *W(ARG(0) + 88) = c->r[16];
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089AF8C8, step_4_with_owner_2d30) { step_with_owner(c, 4, 0x08AA2D30u, 0x089AF8F4u); }

SFA_FUNC(089AFA54, step_4_with_owner_2d40) { step_with_owner(c, 4, 0x08AA2D40u, 0x089AFA80u); }

SFA_FUNC(089AF844, owner_536_down_then_230f4_e) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 88);
    ARG(2) = *B(ARG(1) + 536) - 1u;
    *B(ARG(1) + 536) = (uint8_t)ARG(2);
    ARG(2) &= 0xFF;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) == 0) *W(ARG(1) + 228) = 0;
    f_088230F4(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089AB31C, fighter_high_above_132_b) {
    gaddr f = ARG(0);
    ARG(1) = *B(f + 536);
    if (ARG(1) != 0) { c->r[2] = 0; return; }
    ARG(1) = (uint32_t)S8(f + 73);
    if (ARG(1) == 0) { c->r[2] = 0; return; }
    ARG(1) = (uint32_t)S16(f + 132) + 0x30;
    ARG(0) = (int32_t)ARG(1) < (int32_t)S16(f + 22);
    c->r[2] = ARG(0) != 0;
}

SFA_FUNC(089AB3C0, fighter_ready_73_536_b) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386);
    if (ARG(1) != 0) { c->r[2] = 0; return; }
    ARG(1) = (int32_t)S16(f + 366) < 48;
    if (ARG(1) != 0) { c->r[2] = 0; return; }
    ARG(1) = (uint32_t)S8(f + 73);
    if (ARG(1) == 0) { c->r[2] = 0; return; }
    ARG(0) = *B(f + 536);
    c->r[2] = ARG(0) == 0;
}



void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_08864740(Cpu *c);
void f_0886A530(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886D468(Cpu *c);
void f_0886DB2C(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887D144(Cpu *c);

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

/* (fighter): 0x08861848, then its +7 one up unless its +77 is set (0x20 frame, s0). */
SFA_FUNC(08959D8C, go_then_step_up_unless_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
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
            ARG(0) = c->r[16]; f_08861848(c);
            ARG(0) = c->r[16]; f_08861848(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089AEC80, landed_turn_m) { landed_turn_then(c, f_0886469C, 0x089AECA4u, 0x089AECB8u); }

SFA_FUNC(089AEF04, landed_turn_n) { landed_turn_then(c, f_0886469C, 0x089AEF28u, 0x089AEF3Cu); }

SFA_FUNC(089AED5C, by_62004_l) { by_62004_yes_first(c, 0x089AED70u); }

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
    ARG(0) = c->r[16]; f_0887C614(c);
    ARG(0) = c->r[16]; f_08864740(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): its +82 count one down; at zero its +7 becomes 4; then 0x08861848 (0x20 frame). */
SFA_FUNC(089AEDE0, count_82_then_step_4_c) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1u;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if (ARG(1) == 0) { ARG(1) = 4; *B(ARG(0) + 7) = 4; }
    f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089AF120, up_6_unless_round_28_f) { up_6_unless_round_28(c, 0x089AF150u); }

SFA_FUNC(089565E8, by_62004_c614_d) { by_62004_c614(c, 0x089565FCu); }

/* (fighter): +7 = 1, then 0x0886D468, 0x088370D8, 0x0887D144 and 0x088616EC (fighter, 0x22) (0x20
   frame, s0). */
SFA_FUNC(089519BC, step_1_three_then_616ec_22) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 7) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    ARG(0) = c->r[16]; f_0887D144(c);
    ARG(0) = c->r[16]; ARG(1) = 0x22;
    f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(0895215C, if_77_step_3_b144_91_b) { if_77_step_b144_then_go(c, 3, 0x91, 0x08952188u); }

/* (obj): moved on both axes, each speed growing by its acceleration; the new y speed left in v0. */
SFA_FUNC(089524C4, obj_move_xy_accel_c) {
    gaddr o = ARG(0);
    ARG(2) = *W(o + 96); ARG(3) = *W(o + 104);
    ARG(1) = *W(o + 16) + ARG(2);
    c->r[8] = *W(o + 20);
    *W(o + 16) = ARG(1);
    ARG(1) = ARG(2) + ARG(3);
    c->r[2] = *W(o + 100);
    *W(o + 96) = ARG(1);
    ARG(1) = *W(o + 108);
    ARG(2) = c->r[8] + c->r[2];
    *W(o + 20) = ARG(2);
    c->r[2] += ARG(1);
    *W(o + 100) = c->r[2];
}

/* (obj): its +7 one up, speeds +96 = 0x40000, +100 = 0x28000, +104 = 0, +108 = -0xA000, +73 = 1. */
SFA_FUNC(08953DD8, obj_launch_d) {
    gaddr o = ARG(0);
    *B(o + 7) = (uint8_t)(*B(o + 7) + 1u);
    *W(o + 96) = 0x40000;
    *W(o + 100) = 0x28000;
    *W(o + 104) = 0;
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
        f_0886A530(c);
        ARG(0) = c->r[16]; f_0886469C(c);
    } else {
        f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(08956840, move_x_facing_accel_a) { move_x_facing_accel(c); }

SFA_FUNC(0895A644, move_x_facing_accel_b) { move_x_facing_accel(c); }

SFA_FUNC(0895805C, step_up_83_turn_then_6163c_a) { step_up_83_turn_then_6163c(c, 0x08958090u); }

SFA_FUNC(0895A548, by_62004_yes_c614_c) { by_62004_yes_c614(c, 0x0895A55Cu); }

/* (obj): moved on both axes, its y speed grows by +108; how high it is above its +132 (+22 - +132)
   returned. */
SFA_FUNC(089ABE88, obj_move_height) {
    gaddr o = ARG(0);
    ARG(3) = *W(o + 100); c->r[8] = *W(o + 96);
    ARG(1) = *W(o + 20) + ARG(3);
    ARG(2) = *W(o + 16) + c->r[8];
    *W(o + 20) = ARG(1);
    *W(o + 16) = ARG(2);
    ARG(1) = *W(o + 108);
    c->r[2] = (uint32_t)S16(o + 22);
    ARG(2) = (uint32_t)S16(o + 132);
    ARG(1) = ARG(3) + ARG(1);
    *W(o + 100) = ARG(1);
    c->r[2] -= ARG(2);
}

/* (fighter): its +82 count one down; at zero its +7 one up; then 0x08861848 (0x20 frame). */
SFA_FUNC(089AD39C, count_82_then_step_up_b) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1u;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
    }
    f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089AD694, count_82_469c_or_go_k) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1u;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if (ARG(1) == 0) { f_0886469C(c); }
    else { f_08861848(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089AE038, landed_4740_or_db2c_go_d) { landed_4740_or_db2c_go(c, 0x089AE058u, 0x089AE068u); }

SFA_FUNC(089AE1E8, landed_4740_or_db2c_go_e) { landed_4740_or_db2c_go(c, 0x089AE208u, 0x089AE218u); }

SFA_FUNC(089AE7E0, landed_4740_or_db2c_go_f) { landed_4740_or_db2c_go(c, 0x089AE800u, 0x089AE810u); }

SFA_FUNC(089AEDA0, step_up_face_speed_then_616ec_b) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = *W(ARG(0) + 96);
    ARG(2) = 10;
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = 10;
    if (ARG(1) != 0) {
        ARG(1) = (int32_t)ARG(1) < 0;
        *B(ARG(0) + 11) = (uint8_t)ARG(1);
    }
    ARG(1) = 6;
    f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_08821424(Cpu *c);
void f_088219B0(Cpu *c);
void f_0882324C(Cpu *c);
void f_08837098(Cpu *c);
void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_08864740(Cpu *c);
void f_0886A530(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886D468(Cpu *c);
void f_0886DB2C(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887D144(Cpu *c);

static void frame_out(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }
static void frame_s0_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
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

SFA_FUNC(089504A4, by_75_two_calls_a) { by_75_two_calls(c, 0x089504C4u, 0x089504DCu); }

SFA_FUNC(089513F4, by_75_two_calls_b) { by_75_two_calls(c, 0x08951414u, 0x0895142Cu); }

/* (fighter): unless its +77 is set, step 3, +73 = 1 and the speeds (+96, +104) taken from +100, +108;
 * then 0x08861848 (0x20 frame). */
SFA_FUNC(08950660, unless_77_step_3) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    int set = ARG(1) != 0;
    ARG(1) = 3;
    if (!set) {
        *B(ARG(0) + 7) = 3;
        ARG(2) = 1;
        ARG(1) = *W(ARG(0) + 100);
        *B(ARG(0) + 73) = 1;
        ARG(2) = *W(ARG(0) + 108);
        *W(ARG(0) + 96) = ARG(1);
        *W(ARG(0) + 104) = ARG(2);
    }
    f_08861848(c);
    frame_out(c);
}

/* (fighter): as 0x089033D4, with the table at 0x08A7E84D. */
SFA_FUNC(08950EC4, fighter_count_234_b) {
    ARG(1) = (uint32_t)S8(ARG(0) + 234);
    int idle = ARG(1) == 0;
    ARG(1) -= 1;
    if (!idle) *B(ARG(0) + 234) = (uint8_t)ARG(1);
    ARG(1) = (uint32_t)S8(ARG(0) + 123);
    if ((int32_t)ARG(1) <= 0) return;
    ARG(1) = (uint32_t)S8(ARG(0) + 194);
    ARG(2) = 0x08A7E84Du;
    *B(ARG(0) + 123) = 0;
    ARG(1) = (uint32_t)S8(ARG(1) + ARG(2));
    *B(ARG(0) + 234) = (uint8_t)ARG(1);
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
    ARG(0) = c->r[16]; f_0887C614(c);
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out(c);
}

SFA_FUNC(0895409C, if_77_up_73_b) { if_77_up_73_at(c, 0x089540D4u); }

SFA_FUNC(08954C38, if_77_up_73_c) { if_77_up_73_at(c, 0x08954C70u); }

/* (fighter): when its +77 is set, +7 one up and +0x337 = 10 (nothing called); else 0x08861848 (0x20 frame). */
SFA_FUNC(08955594, if_77_up_337) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) { f_08861848(c); frame_out(c); return; }
    ARG(1) = *B(ARG(0) + 7) + 1u;
    ARG(2) = 0xA;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(0) += 0x334;
    *B(ARG(0) + 3) = 0xA;
    frame_out(c);
}

/* (fighter): as 0x088F6568 (the steps restarted at 1 by +75). */
SFA_FUNC(08957F0C, restart_by_75_c) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int ahead = (int32_t)ARG(1) >= 0;
    ARG(1) = 1;
    if (ahead) { f_08861848(c); frame_out(c); return; }
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 5) = 0; *B(ARG(0) + 6) = 0; *B(ARG(0) + 7) = 0;
    ARG(1) = 0;
    f_0886163C(c);
    frame_out(c);
}

/* (fighter): 0x08861848, then unless its +77 is set, +7 one up and +73 = 1 (0x20 frame). */
SFA_FUNC(08959254, f61848_then_unless_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
    }
    frame_s0_out(c);
}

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
        f_0886B68C(c);
    }
    ARG(0) = c->r[16];
    f_08861848(c);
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
    ARG(0) = c->r[16]; f_088219B0(c);
    ARG(0) = c->r[16]; f_08821424(c);
    frame_s0_out(c);
}

/* (obj): its record (+88) let go of in the record's slot at +40 (+44 when the obj's +78 is set) when
 * the slot holds the record itself; then 0x0882324C (0x20 frame). */
SFA_FUNC(0895B96C, rec_slot_let_go) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S8(ARG(0) + 78);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(0) + 88);
    uint32_t slot = ARG(2) != 0 ? 44 : 40;
    ARG(2) = *W(ARG(1) + slot);
    if (ARG(2) == ARG(1)) *W(ARG(1) + slot) = 0;
    f_0882324C(c);
    frame_out(c);
}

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
    f_0886CA2C(c);
    ARG(0) = c->r[16]; f_08837098(c);
    ARG(0) = c->r[16]; c->r[5] = 0x18; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): its count at +0x336 (a byte) one down; when below zero, +7 one up; then 0x08861848 (0x20 frame). */
SFA_FUNC(0895429C, count_336_then_up) {
    c->r[29] -= 0x20;
    ARG(1) = ARG(0) + 0x334;
    ARG(2) = (uint32_t)S8(ARG(1) + 2) - 1;
    ARG(3) = ARG(2) << 24;
    *B(ARG(1) + 2) = (uint8_t)ARG(2);
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 24);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
    }
    f_08861848(c);
    frame_out(c);
}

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
    ARG(0) = c->r[16]; f_0887C614(c);
    ARG(0) = c->r[16]; f_0886469C(c);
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
    ARG(0) = c->r[16]; f_0887D144(c);
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[5] = 0x1F; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): when 0x08862004 says so, +73 cleared, y (+22) its floor (+132) and 0x08864740; else
 * 0x08861848 (0x20 frame). */
SFA_FUNC(089ACF1C, land_4740_if_62004) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[16]; f_08864740(c);
    } else {
        ARG(0) = c->r[16]; f_08861848(c);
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
        f_088616EC(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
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
    f_0886CA2C(c);
    ARG(0) = c->r[16]; f_08837098(c);
    ARG(0) = c->r[16]; c->r[5] = 0x2E; f_088616EC(c);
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
        ARG(0) = c->r[16]; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; f_0886DB2C(c);
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out(c);
}



void f_0882324C(Cpu *c);
void f_08837098(Cpu *c);
void f_088370D8(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886AE04(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886D468(Cpu *c);
void f_08876998(Cpu *c);
void f_0887D144(Cpu *c);

static void frame_out_tails444(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails444(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +262 = 1, step 1, 0x0886CA2C (fighter, 3), 0x08837098, +644 = 2, then 0x088616EC
 * (fighter, 0x1C) (0x20 frame). */
static void step_1_ca2c_3_644_at(Cpu *c, uint32_t b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 7) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 3;
    c->r[31] = b; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = b + 8; f_08837098(c);
    ARG(0) = 2;
    *B(c->r[16] + 644) = 2;
    ARG(0) = c->r[16]; c->r[5] = 0x1C; c->r[31] = b + 0x1C; f_088616EC(c);
    frame_s0_out_tails444(c);
}

/* (fighter): +502 = 1, step 1, 0x0887D144, 0x0886D468, 0x088370D8, then 0x088616EC (fighter, 0x21 + +194) (0x20 frame). */
static void step_1_502_four_calls_at(Cpu *c, uint32_t b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 502) = 1;
    *B(c->r[16] + 7) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[31] = b + 8; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = b + 0x10; f_088370D8(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x21) & 0xFFFF;
    c->r[31] = b + 0x24; f_088616EC(c);
    frame_s0_out_tails444(c);
}

/* (fighter): step 2 when 0x0886AE04 (fighter, 0x5C) says so, else step 1 and 0x088616EC (fighter, 3) (0x20 frame). */
static void ae04_step_2_or_1_at(Cpu *c, uint32_t b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0x5C;
    c->r[31] = b; f_0886AE04(c);
    int yes = c->r[2] != 0;
    ARG(0) = 2;
    if (yes) *B(c->r[16] + 7) = 2;
    else {
        ARG(0) = 1;
        *B(c->r[16] + 7) = 1;
        ARG(0) = c->r[16]; c->r[5] = 3; c->r[31] = b + 0x1C; f_088616EC(c);
    }
    frame_s0_out_tails444(c);
}

/* (obj): when its owner's (+88) +77 is below zero and the owner is within 0xB0 behind to 0xB0 ahead
 * of it in x (+18), +5 one up. */
static void up_if_owner_near_leaf(Cpu *c) {
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = (uint32_t)S8(c->r[5] + 77);
    if ((int32_t)c->r[6] >= 0) return;
    c->r[5] = (uint32_t)S16(c->r[5] + 18);
    c->r[6] = (uint32_t)S16(ARG(0) + 18);
    c->r[5] = (uint32_t)(int32_t)(int16_t)(c->r[5] - c->r[6] + 0xB0) & 0xFFFF;
    c->r[5] = (int32_t)c->r[5] < 353;
    if (c->r[5] == 0) return;
    c->r[5] = *B(ARG(0) + 5) + 1u;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
}

/* (obj, rec): the obj let go of in the rec's four slots (+40..+52), then 0x0882324C (0x20 frame). */
SFA_FUNC(08952738, let_go_of_four_slots_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    for (int o = 40; o <= 52; o += 4) {
        ARG(2) = *W(ARG(1) + o);
        if (ARG(2) == ARG(0)) *W(ARG(1) + o) = 0;
    }
    f_0882324C(c);
    frame_out_tails444(c);
}

/* (fighter): with +373 set, its +100 to a whole pixel and whether its owner's (+92) +73 is set; else
 * whether its buttons (+752) have one of 0x380 and none of 0x70. */
SFA_FUNC(08959E34, fighter_ready_by_373) {
    ARG(1) = (uint32_t)S8(ARG(0) + 373);
    if (ARG(1) != 0) {
        ARG(1) = *W(ARG(0) + 100);
        ARG(2) = 0xFFFFFF00u;
        ARG(1) &= ARG(2);
        ARG(2) = *W(ARG(0) + 92);
        *W(ARG(0) + 100) = ARG(1);
        ARG(0) = (uint32_t)S8(ARG(2) + 73);
        c->r[2] = ARG(0) != 0;
        return;
    }
    ARG(0) = *H(ARG(0) + 752);
    ARG(1) = ARG(0) & 0x70;
    ARG(0) &= 0x380;
    if (ARG(1) != 0 || ARG(0) == 0) { c->r[2] = 0; return; }
    c->r[2] = 1;
}

SFA_FUNC(0895ADDC, up_if_owner_near) { up_if_owner_near_leaf(c); }

/* (fighter): +262 = 1, step 1, 0x0886CA2C (fighter, 4), 0x08837098, then 0x088616EC (fighter, 0x15 + +194) (0x20 frame). */
SFA_FUNC(089AB7B4, step_1_ca2c_4_15) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 7) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 4;
    f_0886CA2C(c);
    ARG(0) = c->r[16]; f_08837098(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x15) & 0xFFFF;
    f_088616EC(c);
    frame_s0_out_tails444(c);
}

SFA_FUNC(089ABEF8, step_1_ca2c_3_644_b) { step_1_ca2c_3_644_at(c, 0x089ABF20u); }

SFA_FUNC(089ACBD8, step_1_502_four_calls_b) { step_1_502_four_calls_at(c, 0x089ACBFCu); }

/* (fighter): its count at +82 one down; when out, +7 two up, +237 cleared and the count back to 4;
 * then 0x08861848 (0x20 frame). */
SFA_FUNC(089AD350, count_82_skip_step) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 7) + 2u;
        ARG(2) = 4;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        *B(ARG(0) + 237) = 0;
        *H(ARG(0) + 82) = 4;
    }
    f_08861848(c);
    frame_out_tails444(c);
}

SFA_FUNC(089AED0C, ae04_step_2_or_1_b) { ae04_step_2_or_1_at(c, 0x089AED24u); }

/* (fighter): its +128 = the word for (the byte for +346 in 0x08AA2D18) + its +112 in the table at
 * 0x08AA06B4, then 0x08876998 (0x20 frame). */
SFA_FUNC(089AF87C, fighter_128_from_2d18) {
    c->r[29] -= 0x20;
    ARG(2) = 0x08AA2D1Bu;
    ARG(1) = *B((uint32_t)S8(ARG(0) + 346) + ARG(2) - 3);
    ARG(2) = (uint32_t)S16(ARG(0) + 112);
    ARG(3) = 0x08AA0000u;
    ARG(1) = (ARG(1) + ARG(2)) << 2;
    ARG(2) = 0x08AA06B4u;
    ARG(1) = *W(ARG(1) + ARG(2));
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 128) = ARG(1);
    f_08876998(c);
    frame_out_tails444(c);
}



void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c);
void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_08864740(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_08877258(Cpu *c);
void f_0887FD2C(Cpu *c);

static void frame_out_tails445(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails445(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): x (+16) moved by +96; when its +77 is set, step 6 and 0x0886B144 (fighter, k); then
 * 0x08861848 (0x20 frame). Two copies. */
static void move_x_if_77_step_6(Cpu *c, uint32_t k, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = (uint32_t)S8(ARG(0) + 77);
    c->r[5] += c->r[6];
    *W(ARG(0) + 16) = c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[7] != 0) {
        ARG(0) = 6;
        *B(c->r[16] + 7) = 6;
        ARG(0) = c->r[16]; c->r[5] = k; c->r[31] = b1; f_0886B144(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b2; f_08861848(c);
    frame_s0_out_tails445(c);
}

/* (fighter): 1 when its +386 is not below zero; else whether its steps are 1, 1, 2, 0. */
static void steps_1_1_2_0_leaf(Cpu *c) {
    c->r[6] = (uint32_t)S8(ARG(0) + 386);
    c->r[5] = 1;
    if ((int32_t)c->r[6] >= 0) { c->r[2] = 1; return; }
    c->r[6] = *B(ARG(0) + 4);
    c->r[2] = 0;
    if (c->r[6] != c->r[5]) return;
    c->r[6] = *B(ARG(0) + 5);
    if (c->r[6] != c->r[5]) return;
    c->r[5] = *B(ARG(0) + 6);
    c->r[6] = 2;
    if (c->r[5] != c->r[6]) return;
    ARG(0) = *B(ARG(0) + 7);
    if (ARG(0) != 0) return;
    c->r[2] = 1;
}

/* (a, b): b's steps set to 1, 0, 7, 0 with +236 = 11, +645 = 1, +127 = 12; +502 and +235 of both
 * cleared, a's +127 = 16. */
static void throw_steps_b_leaf(Cpu *c) {
    c->r[6] = 1;
    *B(ARG(1) + 4) = 1;
    c->r[6] = 7;
    *B(ARG(1) + 5) = 0;
    *B(ARG(1) + 6) = 7;
    c->r[6] = 0xB;
    *B(ARG(1) + 7) = 0;
    c->r[7] = 1;
    *B(ARG(1) + 236) = 0xB;
    *B(ARG(1) + 645) = 1;
    *B(ARG(1) + 502) = 0;
    *B(ARG(1) + 235) = 0;
    *B(ARG(0) + 502) = 0;
    c->r[6] = 0x10;
    *B(ARG(0) + 235) = 0;
    *B(ARG(0) + 127) = 0x10;
    ARG(0) = 0xC;
    *B(ARG(1) + 127) = 0xC;
}

/* (fighter): its count at +0x336 (a byte) one down; when below zero +7 one up (nothing called), else
 * 0x08861848 (0x20 frame). */
static void count_336_or_61848_at(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x334;
    c->r[6] = (uint32_t)S8(c->r[5] + 2) - 1;
    c->r[7] = c->r[6] << 24;
    *B(c->r[5] + 2) = (uint8_t)c->r[6];
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 24);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = back; f_08861848(c); frame_out_tails445(c); return; }
    c->r[5] = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    frame_out_tails445(c);
}

/* (obj): its count at +0x52 (a byte) one down; when below zero, +7 one up, +0x53 = -1 and x speed
 * (+96) 0xA0000, +104 cleared. */
static void count_52_then_dash_leaf(Cpu *c) {
    c->r[5] = ARG(0) + 0x52;
    c->r[6] = (uint32_t)S8(c->r[5]) - 1;
    c->r[7] = c->r[6] << 24;
    *B(c->r[5]) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)((int32_t)c->r[7] >> 24);
    if ((int32_t)c->r[6] >= 0) return;
    c->r[6] = *B(ARG(0) + 7) + 1u;
    c->r[7] = 0xFFFFFFFFu;
    *B(ARG(0) + 7) = (uint8_t)c->r[6];
    c->r[5] += 1;
    *B(c->r[5]) = 0xFF;
    c->r[5] = 0xA0000;
    *W(ARG(0) + 96) = 0xA0000;
    *W(ARG(0) + 104) = 0;
}

/* (obj): when +75 is below zero, +5 one up and +0x53 = 0x20; then 0x088219B0 and 0x088215C4 (0x20 frame). */
static void up_53_20_by_75_at(Cpu *c, uint32_t b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = *B(c->r[16] + 5) + 1u;
        c->r[5] = c->r[16] + 0x52;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = 0x20;
        c->r[5] += 1;
        *B(c->r[5]) = 0x20;
    }
    ARG(0) = c->r[16]; c->r[31] = b; f_088219B0(c);
    ARG(0) = c->r[16]; c->r[31] = b + 8; f_088215C4(c);
    frame_s0_out_tails445(c);
}

/* The end of a routine with the fighter in s0 (0x20 frame): when 0x08877258 (s0, list) says so,
 * +7 one up, +262 cleared and 0x088616EC (s0, 0xA + twice +194); else 0x08861848. */
static void tail_7258_up_16ec_at(Cpu *c, uint32_t list, uint32_t b0, uint32_t b_up, uint32_t b_else) {
    c->r[5] = list;
    ARG(0) = c->r[16];
    c->r[31] = b0; f_08877258(c);
    if (c->r[2] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] << 1;
        c->r[5] = ARG(0) + 0xA;
        *B(c->r[16] + 262) = 0;
        c->r[5] &= 0xFFFF;
        ARG(0) = c->r[16];
        c->r[31] = b_up; f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = b_else; f_08861848(c);
    }
    frame_s0_out_tails445(c);
}

/* (fighter): 0x08861848; when its byte +o is set, step 2, +237 = 1 (when +81 is set) or -1, and
 * 0x0887FD2C (fighter, k5, k6) (0x20 frame). Two copies. */
static void f61848_step_2_fd2c(Cpu *c, int o, uint32_t k5, uint32_t k6, uint32_t b0, uint32_t b1) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b0; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + o);
    int clear = ARG(0) == 0;
    ARG(0) = 2;
    if (!clear) {
        *B(c->r[16] + 7) = 2;
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = c->r[5] != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[5] = k5; c->r[6] = k6;
        c->r[31] = b1; f_0887FD2C(c);
    }
    frame_s0_out_tails445(c);
}

SFA_FUNC(0894FEEC, fighter_steps_1_1_2_0_b) { steps_1_1_2_0_leaf(c); }

/* (fighter): +262 = 1, step 1, 0x0886CA2C (fighter, 3 + +194), 0x08837098, then 0x088616EC (fighter,
 * 0x10 + +194) (0x20 frame). */
SFA_FUNC(08951008, step_1_ca2c_by_kind_10) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 7) = 1;
    c->r[5] += 3;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0886CA2C(c);
    ARG(0) = c->r[16]; f_08837098(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x10) & 0xFFFF;
    f_088616EC(c);
    frame_s0_out_tails445(c);
}

SFA_FUNC(08953B58, throw_steps_b_2) { throw_steps_b_leaf(c); }

SFA_FUNC(08954FB8, count_336_or_61848_b) { count_336_or_61848_at(c, 0x08955000u); }

/* (fighter): when its +77 is set, step 2 and 0x0886B144 (fighter, 0x40 when +193 is set, else 0x3F);
 * then 0x08861848 (0x20 frame). */
SFA_FUNC(08956478, if_77_step_2_3f_40) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = 2;
        *B(c->r[16] + 7) = 2;
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
        ARG(0) = c->r[5] != 0 ? 0x40 : 0x3F;
        c->r[5] = ARG(0);
        ARG(0) = c->r[16];
        f_0886B144(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails445(c);
}

SFA_FUNC(08957DA4, count_52_then_dash) { count_52_then_dash_leaf(c); }

SFA_FUNC(0895B088, up_53_20_by_75) { up_53_20_by_75_at(c, 0x0895B0C4u); }

SFA_FUNC(089AEEB0, move_x_if_77_step_6_5c_b) { move_x_if_77_step_6(c, 0x5C, 0x089AEEECu, 0x089AEEF4u); }

/* (fighter): the two words at +0x380 cleared, and the two at +0x358 unless its move (+338) is 4. */
SFA_FUNC(0894FDDC, clear_380_358) {
    ARG(3) = 0;
    ARG(2) = ARG(0) + 0x380;
    ARG(1) = 0;
    do {
        *W(ARG(2)) = 0;
        ARG(1) += 1;
        c->r[8] = ARG(1) < 2u;
        ARG(2) += 4;
    } while (c->r[8] != 0);
    ARG(1) = (uint32_t)S8(ARG(0) + 338);
    ARG(2) = 4;
    int four = ARG(1) == ARG(2);
    ARG(2) = ARG(0) + 0x358;
    if (four) return;
    ARG(1) = 0;
    do {
        *W(ARG(2)) = 0;
        ARG(1) += 1;
        ARG(0) = ARG(1) < 2u;
        ARG(2) += 4;
    } while (ARG(0) != 0);
}

SFA_FUNC(08950448, tail_7258_up_16ec_b) { tail_7258_up_16ec_at(c, 0x08A7E5C0u, 0x08950458u, 0x08950494u, 0x08950468u); }

SFA_FUNC(08951760, f61848_step_2_fd2c_76) { f61848_step_2_fd2c(c, 76, 0x32, 0x2F, 0x08951774u, 0x089517A8u); }

SFA_FUNC(08951A08, f61848_step_2_fd2c_77) { f61848_step_2_fd2c(c, 77, 0xFFFFFFE6u, 0x33, 0x08951A1Cu, 0x08951A50u); }

/* (fighter): +7 one up, +0x337 cleared, +262 = 1, 0x0886CA2C (fighter, 5), 0x08837098, then
 * 0x088616EC (fighter, 5) (0x20 frame). */
SFA_FUNC(08953D7C, up_337_ca2c_5_16ec_5) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = c->r[16] + 0x334;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[5] + 3) = 0;
    ARG(0) = 1;
    *B(c->r[16] + 262) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 5;
    f_0886CA2C(c);
    ARG(0) = c->r[16]; f_08837098(c);
    ARG(0) = c->r[16]; c->r[5] = 5; f_088616EC(c);
    frame_s0_out_tails445(c);
}

/* (obj): step 2 when the round's +42 is set; else the routine for its kind (+3) from the table at
 * 0x08A832C4 (0x20 frame). */
SFA_FUNC(08957354, step_2_or_kind_32c4) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(0x092E1228u + 42);
    *W(c->r[29] + 16) = c->r[31];
    int clear = ARG(1) == 0;
    ARG(1) = 2;
    if (!clear) { *B(ARG(0) + 4) = 2; frame_out_tails445(c); return; }
    ARG(2) = 0x08A832C4u;
    ARG(1) = *W(((uint32_t)*B(ARG(0) + 3) << 2) + ARG(2));
    rt_call_indirect(c, ARG(1));
    frame_out_tails445(c);
}

/* (obj): moved by the x / y pair for its kind (+3) at 0x08A832E8 (x the other way when facing, +11). */
SFA_FUNC(08957730, obj_move_by_kind) {
    ARG(2) = 0x08A832E8u;
    ARG(1) = ((uint32_t)*B(ARG(0) + 3) << 2) + ARG(2);
    ARG(2) = (uint32_t)S16(ARG(1));
    ARG(3) = *B(ARG(0) + 11);
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    if (ARG(3) != 0) ARG(2) = (uint32_t)(int32_t)(int16_t)(0 - ARG(2));
    ARG(3) = (uint32_t)S16(ARG(0) + 18);
    c->r[8] = (uint32_t)S16(ARG(0) + 22);
    ARG(2) = ARG(3) + ARG(2);
    *H(ARG(0) + 18) = (uint16_t)ARG(2);
    ARG(1) = c->r[8] + ARG(1);
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
}

/* (fighter): when +75 is below zero, 0x0886469C for +236 below 2, else 0x08864740; otherwise
 * 0x08861848 (0x20 frame). */
SFA_FUNC(089590F8, by_75_and_236) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) >= 0) { f_08861848(c); frame_out_tails445(c); return; }
    ARG(1) = ((uint32_t)S8(ARG(0) + 236) & 0xFF);
    ARG(1) = (int32_t)ARG(1) < 2;
    if (ARG(1) != 0) { f_0886469C(c); }
    else { f_08864740(c); }
    frame_out_tails445(c);
}

/* (fighter): whether its owner (+92) is less than its +108 (unsigned) ahead of it in x (+18), the way it faces (+11). */
SFA_FUNC(0895915C, owner_within_108) {
    ARG(1) = *W(ARG(0) + 92);
    ARG(3) = *B(ARG(0) + 11);
    ARG(2) = (uint32_t)S16(ARG(0) + 18);
    ARG(1) = (uint32_t)S16(ARG(1) + 18);
    ARG(1) = ARG(3) != 0 ? ARG(1) - ARG(2) : ARG(2) - ARG(1);
    ARG(1) = (uint32_t)(int32_t)(int16_t)ARG(1);
    ARG(0) += 0x6C;
    ARG(0) = *H(ARG(0));
    c->r[2] = ARG(1) & 0xFFFF;
    c->r[2] = (int32_t)c->r[2] < (int32_t)ARG(0);
}

/* (fighter): unless its +77 is set, +7 one up and pushed (+96 0x70000 + +194 x 0x10000, +104 -0x6000);
 * then 0x08861848 (0x20 frame). */
SFA_FUNC(089594DC, unless_77_push) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        ARG(2) = (uint32_t)S8(ARG(0) + 194) << 16;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        ARG(1) = ARG(2) + 0x70000;
        ARG(2) = 0xFFFFA000u;
        *W(ARG(0) + 96) = ARG(1);
        *W(ARG(0) + 104) = 0xFFFFA000u;
    }
    f_08861848(c);
    frame_out_tails445(c);
}



void f_08828C04(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886A530(Cpu *c);
void f_0886BF84(Cpu *c);
void f_0887C614(Cpu *c);

static void frame_out_tails446(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails446(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): when its +77 is set, +77 and +73 cleared and 0x0887C614; then 0x0886A530 and 0x0886469C
 * when bit 7 of its +75 is set, else 0x08861848 (0x20 frame). Two copies. */
static void if_77_c614_by_75_a530_at(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3, uint32_t b_else) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        *B(c->r[16] + 77) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[31] = b1; f_0887C614(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = c->r[16]; c->r[31] = b2; f_0886A530(c);
        ARG(0) = c->r[16]; c->r[31] = b3; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = b_else; f_08861848(c);
    }
    frame_s0_out_tails446(c);
}

/* (fighter): when 0x0886BF84 says so, steps 1, 0, 7, 0 with +236 = 16, facing (+11) from +697 and
 * 0x08828C04 (0x20 frame). */
SFA_FUNC(089AB1FC, bf84_then_steps_8c04) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0886BF84(c);
    int no = c->r[2] == 0;
    ARG(0) = 1;
    if (!no) {
        *B(c->r[16] + 4) = 1;
        ARG(0) = 7;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 7;
        *B(c->r[16] + 7) = 0;
        ARG(0) = 0x10;
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 236) = 0x10;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        ARG(0) = c->r[16]; f_08828C04(c);
    }
    frame_s0_out_tails446(c);
}

/* (fighter): as 0x088FBD40 (+6 one up, facing from its owner, +82 = 120, 0x0886163C by the round's +76). */
SFA_FUNC(089AF15C, face_owner_163c_by_76_b) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 6) + 1u;
    ARG(2) = *W(ARG(0) + 92);
    *B(ARG(0) + 6) = (uint8_t)ARG(1);
    ARG(1) = *B(ARG(2) + 11);
    ARG(2) = 0x78;
    *B(ARG(0) + 11) = (uint8_t)ARG(1);
    *H(ARG(0) + 82) = 0x78;
    ARG(2) = (uint32_t)S8(0x092E1228u + 76);
    ARG(1) = 0x28;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) != 0) ARG(1) = 0x29;
    ARG(1) &= 0xFFFF;
    f_0886163C(c);
    frame_out_tails446(c);
}

SFA_FUNC(08950B14, if_77_c614_by_75_a530_b) { if_77_c614_by_75_a530_at(c, 0x08950B3Cu, 0x08950B50u, 0x08950B58u, 0x08950B68u); }



void f_08837098(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887FD2C(Cpu *c);

static void frame_out_tails447(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails447(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): while the count at +0x337 is set, one down; else, when its +77 is set, +7 one up, in the
 * air (+73 = 1) and +0x33C cleared, then 0x08861848 (0x20 frame). */
static void count_337_or_jump_at(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[6] = ARG(0) + 0x334;
    c->r[5] = (uint32_t)S8(c->r[6] + 3);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        ARG(0) = c->r[5] - 1;
        *B(c->r[6] + 3) = (uint8_t)ARG(0);
        frame_out_tails447(c);
        return;
    }
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        c->r[7] = 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        *B(ARG(0) + 73) = 1;
        *B(c->r[6] + 8) = 0;
    }
    c->r[31] = back; f_08861848(c);
    frame_out_tails447(c);
}

/* (fighter): 0x08862004; when it answers no, +7 one up, it lands (y +22 its floor +132; +20, +16 and
 * +73 cleared) and 0x0886163C (fighter, 0x11); else 0x08861848 (0x20 frame). */
static void f2004_no_land_163c_at(Cpu *c, uint32_t b1, uint32_t b_else, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = c->r[16]; c->r[31] = b_else; f_08861848(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        *H(c->r[16] + 20) = 0;
        *H(c->r[16] + 16) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x11; c->r[31] = b2; f_0886163C(c);
    }
    frame_s0_out_tails447(c);
}

/* (obj): one step of its flight (x +16 by +96, y +20 by +100, sped by +104 and +108); v0 = 1 once y
 * (+22) is not past its floor (+132), else 0. */
static void fly_step_until_floor_at(Cpu *c) {
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = *W(ARG(0) + 20);
    c->r[8] = *W(ARG(0) + 100);
    c->r[9] = *W(ARG(0) + 104);
    c->r[5] += c->r[6];
    *W(ARG(0) + 16) = c->r[5];
    c->r[5] = c->r[7] + c->r[8];
    c->r[6] += c->r[9];
    *W(ARG(0) + 20) = c->r[5];
    *W(ARG(0) + 96) = c->r[6];
    c->r[5] = *W(ARG(0) + 108);
    c->r[6] = (uint32_t)S16(ARG(0) + 132);
    c->r[5] = c->r[8] + c->r[5];
    c->r[7] = (uint32_t)S16(ARG(0) + 22);
    *W(ARG(0) + 100) = c->r[5];
    c->r[2] = 0;
    ARG(0) = (int32_t)c->r[6] < (int32_t)c->r[7];
    if (ARG(0) == 0) c->r[2] = 1;
}

/* (fighter): its count at +82 one down; when it runs out, +7 = 2, +82 = 0x35, +237 = 1 when +81 is set
 * (else -1) and 0x0887FD2C (fighter, -6, 0x4A) (0x20 frame). Two copies. */
static void count_82_fd2c_4a_at(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if (c->r[5] == 0) {
        c->r[5] = 2;
        c->r[6] = 0x35;
        *B(ARG(0) + 7) = 2;
        *H(ARG(0) + 82) = 0x35;
        c->r[6] = (uint32_t)S8(ARG(0) + 81);
        c->r[5] = c->r[6] != 0 ? 1 : 0xFFFFFFFFu;
        *B(ARG(0) + 237) = (uint8_t)c->r[5];
        c->r[5] = 0xFFFFFFFAu;
        c->r[6] = 0x4A; c->r[31] = back; f_0887FD2C(c);
    }
    frame_out_tails447(c);
}

/* (fighter): when bit 7 of its +75 is set, +7 = 1, its speeds set (+96 0xA8000, +100 0xC0000, +104 0,
 * +108 -0x12000) and 0x088616EC (fighter, k); else 0x08861848 (0x20 frame). Two copies. */
static void by_75_jump_a8000_at(Cpu *c, uint32_t k, uint32_t b_16ec, uint32_t b_else) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int high = (int32_t)c->r[5] < 0;
    c->r[5] = 1;
    if (!high) { c->r[31] = b_else; f_08861848(c); frame_out_tails447(c); return; }
    *B(ARG(0) + 7) = 1;
    c->r[5] = 0xA8000;
    *W(ARG(0) + 96) = 0xA8000;
    c->r[5] = 0xC0000;
    *W(ARG(0) + 100) = 0xC0000;
    *W(ARG(0) + 104) = 0;
    c->r[5] = 0xFFFEE000u;
    *W(ARG(0) + 108) = 0xFFFEE000u;
    c->r[5] = k;
    c->r[31] = b_16ec; f_088616EC(c);
    frame_out_tails447(c);
}

/* (fighter): when its +77 is above zero, +7 one up, 0x0886B144 (fighter, k), 0x0886E3CC (fighter, 8, 8)
 * and (its owner +92, 8, 8); then 0x08861848 (0x20 frame). Two copies. */
static void if_77_b144_two_e3cc_at(Cpu *c, uint32_t k, uint32_t b1, uint32_t b2, uint32_t b3, uint32_t b4) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] > 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = k; c->r[31] = b1; f_0886B144(c);
        ARG(0) = c->r[16]; c->r[5] = 8; c->r[6] = 8; c->r[31] = b2; f_0886E3CC(c);
        ARG(0) = *W(c->r[16] + 92); c->r[5] = 8; c->r[6] = 8; c->r[31] = b3; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b4; f_08861848(c);
    frame_s0_out_tails447(c);
}

SFA_FUNC(08951540, count_82_fd2c_4a_b) { count_82_fd2c_4a_at(c, 0x08951590u); }

/* (fighter): +7 = 1, +262 = 1, 0x0886CA2C (fighter, 3 + +194), 0x08837098, +551 cleared, then
 * 0x088616EC (fighter, 9 + 2 x +194) (0x20 frame). */
SFA_FUNC(08950058, ca2c_7098_16ec_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 7) = 1;
    c->r[5] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 262) = 1;
    c->r[5] = ARG(0) + 3;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0886CA2C(c);
    ARG(0) = c->r[16]; f_08837098(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194) << 1;
    c->r[5] = ARG(0) + 9;
    *B(c->r[16] + 551) = 0;
    c->r[5] &= 0xFFFF;
    ARG(0) = c->r[16]; f_088616EC(c);
    frame_s0_out_tails447(c);
}

/* (obj): one step of its flight: x (+16) by +96 its way (+11), +96 slowed by +104 and both cleared
 * below zero; y (+20) by +100, +100 sped by +108 (v0 the new +100). */
SFA_FUNC(08952500, fly_step_slowing) {
    ARG(2) = *W(ARG(0) + 96);
    ARG(3) = *B(ARG(0) + 11);
    ARG(1) = ARG(3) == 0 ? 0 - ARG(2) : ARG(2);
    ARG(3) = *W(ARG(0) + 16);
    c->r[8] = *W(ARG(0) + 104);
    ARG(1) = ARG(3) + ARG(1);
    *W(ARG(0) + 16) = ARG(1);
    ARG(1) = ARG(2) + c->r[8];
    *W(ARG(0) + 96) = ARG(1);
    if ((int32_t)ARG(1) < 0) { *W(ARG(0) + 104) = 0; *W(ARG(0) + 96) = 0; }
    ARG(1) = *W(ARG(0) + 20);
    c->r[2] = *W(ARG(0) + 100);
    ARG(2) = *W(ARG(0) + 108);
    ARG(1) += c->r[2];
    *W(ARG(0) + 20) = ARG(1);
    c->r[2] += ARG(2);
    *W(ARG(0) + 100) = c->r[2];
}

SFA_FUNC(08954984, count_337_or_jump_b) { count_337_or_jump_at(c, 0x089549D8u); }

SFA_FUNC(089567DC, f2004_no_land_163c_b) { f2004_no_land_163c_at(c, 0x089567F0u, 0x08956800u, 0x08956830u); }

SFA_FUNC(0895768C, fly_step_until_floor_b) { fly_step_until_floor_at(c); }

/* (fighter): when bit 7 of its +75 is set, its count at +0x338 one down, and at zero step 3 and
 * 0x088616EC (fighter, 0xD); otherwise x (+16) by +96 and 0x08861848 (0x20 frame). */
SFA_FUNC(089ABB4C, by_75_count_338_or_slide) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int high = (int32_t)ARG(1) < 0;
    ARG(1) = ARG(0) + 0x334;
    if (high) {
        ARG(2) = (uint32_t)S8(ARG(1) + 4) - 1;
        ARG(3) = ARG(2) << 24;
        *B(ARG(1) + 4) = (uint8_t)ARG(2);
        ARG(1) = (uint32_t)((int32_t)ARG(3) >> 24);
        int left = ARG(1) != 0;
        ARG(1) = 3;
        if (!left) {
            *B(ARG(0) + 7) = 3;
            ARG(1) = 0xD; f_088616EC(c);
            frame_out_tails447(c);
            return;
        }
    }
    ARG(2) = *W(ARG(0) + 16);
    ARG(3) = *W(ARG(0) + 96);
    ARG(2) += ARG(3);
    *W(ARG(0) + 16) = ARG(2);
    f_08861848(c);
    frame_out_tails447(c);
}

SFA_FUNC(089593A8, by_75_jump_a8000_16ec_22) { by_75_jump_a8000_at(c, 0x22, 0x089593ECu, 0x08959400u); }

SFA_FUNC(0895A5DC, if_77_b144_2b_two_e3cc) { if_77_b144_two_e3cc_at(c, 0x2B, 0x0895A60Cu, 0x0895A61Cu, 0x0895A62Cu, 0x0895A634u); }



void f_0882E138(Cpu *c);
void f_088370D8(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886D468(Cpu *c);
void f_0887D144(Cpu *c);
void f_0887FD2C(Cpu *c);
void f_0898EFC4(Cpu *c);
void f_0899311C(Cpu *c);

static void frame_out_tails448(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails448(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): v0 = 1 after act when it has a partner (+600), its +386 is clear, its +366 is 144 or more
 * and chk says so; else v0 = 0 (0x20 frame). Two copies. */
static void act_if_partner_ready_at(Cpu *c, void (*chk)(Cpu *), void (*act)(Cpu *), uint32_t b_chk, uint32_t b_act) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 600);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 386);
        if (ARG(0) == 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 366);
            ARG(0) = (int32_t)ARG(0) < 144;
            if (ARG(0) == 0) {
                ARG(0) = c->r[16]; c->r[31] = b_chk; chk(c);
                if (c->r[2] != 0) {
                    ARG(0) = c->r[16]; c->r[31] = b_act; act(c);
                    c->r[2] = 1;
                    frame_s0_out_tails448(c);
                    return;
                }
            }
        }
    }
    c->r[2] = 0;
    frame_s0_out_tails448(c);
}

/* (fighter): v0 = 1 when it is at steps 1, 1, 1, 1 with +73 and +702 clear and +112 not below zero,
 * else 0. */
SFA_FUNC(08953C58, at_steps_1111_free_b) {
    ARG(1) = *B(ARG(0) + 6);
    ARG(2) = *B(ARG(0) + 7);
    ARG(1) <<= 8;
    ARG(3) = *B(ARG(0) + 4);
    c->r[8] = *B(ARG(0) + 5);
    ARG(1) |= ARG(2);
    ARG(2) = ARG(3) << 24;
    ARG(3) = c->r[8] << 16;
    ARG(2) |= ARG(3);
    ARG(1) |= ARG(2);
    c->r[2] = 0;
    if (ARG(1) != 0x01010101u) return;
    ARG(1) = (uint32_t)S8(ARG(0) + 73);
    if (ARG(1) != 0) return;
    ARG(1) = (uint32_t)S8(ARG(0) + 702);
    if (ARG(1) != 0) return;
    ARG(0) = (uint32_t)S16(ARG(0) + 112);
    if ((int32_t)ARG(0) < 0) return;
    c->r[2] = 1;
}

SFA_FUNC(0898F2AC, efc4_if_partner_ready) { act_if_partner_ready_at(c, f_0899311C, f_0898EFC4, 0x0898F2E8u, 0x0898F2F8u); }

/* (fighter): +7 = 1, +543 = 2, pushed (+96 0x80000, +104 -0x8000), 0x0887D144, 0x0886D468, 0x088370D8,
 * then 0x088616EC (fighter, 0x26 + +194) (0x20 frame). */
SFA_FUNC(089AC614, push_80000_543_four_calls_26_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    c->r[5] = 2;
    *B(c->r[16] + 7) = 1;
    *B(c->r[16] + 543) = 2;
    ARG(0) = 0x80000;
    c->r[5] = 0xFFFF8000u;
    *W(c->r[16] + 96) = 0x80000;
    *W(c->r[16] + 104) = 0xFFFF8000u;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0887D144(c);
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x26) & 0xFFFF;
    f_088616EC(c);
    frame_s0_out_tails448(c);
}

/* (fighter): +543 = 2; when its +77 is set, +7 = 2, +237 = 1 when +81 is set (else -1) and 0x0887FD2C
 * (fighter, -18, 0x30); then 0x08861848 (0x20 frame). */
SFA_FUNC(089AC680, set_543_if_77_fd2c_30_b) {
    c->r[29] -= 0x20;
    c->r[5] = 2;
    c->r[6] = (uint32_t)S8(ARG(0) + 77);
    *B(ARG(0) + 543) = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[6] != 0) {
        ARG(0) = 2;
        *B(c->r[16] + 7) = 2;
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = c->r[5] != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0xFFFFFFEEu;
        c->r[6] = 0x30; f_0887FD2C(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails448(c);
}

/* (fighter): its count at +0x339 one down; when it runs out, +7 one up, the count back to 60,
 * 0x0882E138 and 0x08861848 (0x20 frame). */
SFA_FUNC(089AD4E4, count_339_e138_61848) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[16] + 0x334;
    c->r[5] = (uint32_t)S8(ARG(0) + 5) - 1;
    c->r[6] = c->r[5] << 24;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 24);
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        c->r[6] = 0x3C;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *B(ARG(0) + 5) = 0x3C;
        ARG(0) = c->r[16]; f_0882E138(c);
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out_tails448(c);
}

/* (obj): from its +3 of 3 on, +349 flipped and +13 = +349 + +350; then the handler the table at
 * 0x08AA2CF8 holds for its +5, called (0x20 frame). */
SFA_FUNC(089AF40C, blink_349_step_5_2cf8) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 3);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = (int32_t)ARG(1) < 3;
    if (ARG(1) == 0) {
        ARG(1) = (uint32_t)S8(ARG(0) + 349);
        ARG(2) = (uint32_t)S8(ARG(0) + 350);
        ARG(1) ^= 1;
        *B(ARG(0) + 349) = (uint8_t)ARG(1);
        ARG(1) = (uint32_t)S8(ARG(0) + 349) + ARG(2);
        *B(ARG(0) + 13) = (uint8_t)ARG(1);
    }
    ARG(1) = *B(ARG(0) + 5);
    ARG(2) = 0x08AA2CF8u;
    ARG(1) = *W((ARG(1) << 2) + ARG(2));
    rt_call_indirect(c, ARG(1));
    frame_out_tails448(c);
}



void f_0886175C(Cpu *c);
void f_08861848(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886BF84(Cpu *c);
void f_0886DB94(Cpu *c);
void f_0886E294(Cpu *c);
void f_0886E3CC(Cpu *c);

static void frame_out_tails449(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails449(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; unless its flag byte is set, step 3, +237 cleared and +573 the byte in the
 * table given for its +194 (or for what 0x0886E294 answers when its +81 is set) (0x20 frame). Two
 * copies. */
static void f61848_step_3_573_at(Cpu *c, int flag, uint32_t table, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + flag);
    int set = ARG(0) != 0;
    ARG(0) = 3;
    if (!set) {
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        *B(c->r[16] + 7) = 3;
        if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = b2; f_0886E294(c); ARG(0) = c->r[2]; }
        else ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = table;
        ARG(0) += c->r[5];
        ARG(0) = (uint32_t)S8(ARG(0));
        *B(c->r[16] + 237) = 0;
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
    }
    frame_s0_out_tails449(c);
}

SFA_FUNC(089517B8, f61848_step_3_573_e904) { f61848_step_3_573_at(c, 76, 0x08A7E904u, 0x089517CCu, 0x089517ECu); }

SFA_FUNC(08951A60, f61848_step_3_573_e950) { f61848_step_3_573_at(c, 77, 0x08A7E950u, 0x08951A74u, 0x08951A94u); }

/* (fighter): its script (+28): at an entry with bit 6 of +1 set, +75 = -1; else the script moves on by
 * 10 x the entry's +6 and 0x0886175C (0x20 frame). */
SFA_FUNC(08951D28, script_next_175c) {
    c->r[29] -= 0x20;
    ARG(2) = *W(ARG(0) + 28);
    ARG(1) = (uint32_t)S8(ARG(2) + 1);
    *W(c->r[29] + 16) = c->r[31];
    ARG(3) = ARG(1) & 0x40;
    if (ARG(3) != 0) { ARG(1) = 0xFFFFFFFFu; *B(ARG(0) + 75) = 0xFF; frame_out_tails449(c); return; }
    ARG(3) = (uint32_t)S16(ARG(2) + 6);
    ARG(1) &= 0x80;
    c->r[8] = ARG(3) << 3;
    c->r[8] = ARG(3) + c->r[8];
    ARG(3) = ARG(3) + c->r[8];
    ARG(2) += ARG(3);
    *W(ARG(0) + 28) = ARG(2);
    c->r[31] = ARG(1) == 0 ? 0x08951D8Cu : 0x08951D78u; f_0886175C(c);
    frame_out_tails449(c);
}

/* (fighter): v0 = 1 after steps 1, 0, 7, 0, +236 cleared, facing (+11) from +697 and 0x0886DB94 when
 * 0x0886BF84 says so; else v0 = 0 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08953460, bf84_steps_1_0_7_db94) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 0;
    f_0886BF84(c);
    int yes = c->r[2] != 0;
    ARG(0) = 1;
    if (yes) {
        *B(c->r[16] + 4) = 1;
        ARG(0) = 7;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 7;
        ARG(0) = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 7) = 0;
        *B(c->r[16] + 236) = 0;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        c->r[17] = 1;
        ARG(0) = c->r[16]; f_0886DB94(c);
    }
    c->r[2] = c->r[17];
    tail_s0_s1(c);
}

/* (obj): its four speeds (+96, +104, +100, +108) from the 16-byte entry for its +3 at 0x08A8330C, +96
 * and +104 turned round when it faces right (+11 set). */
SFA_FUNC(08957780, speeds_by_3_330c) {
    ARG(1) = *B(ARG(0) + 3);
    ARG(2) = 0x08A80000u;
    ARG(1) <<= 4;
    ARG(2) = 0x08A8330Cu;
    ARG(1) += ARG(2);
    ARG(2) = *W(ARG(1));      *W(ARG(0) + 96) = ARG(2);
    ARG(2) = *W(ARG(1) + 4);  *W(ARG(0) + 104) = ARG(2);
    ARG(2) = *W(ARG(1) + 8);
    ARG(3) = *B(ARG(0) + 11);
    *W(ARG(0) + 100) = ARG(2);
    ARG(1) = *W(ARG(1) + 12);
    *W(ARG(0) + 108) = ARG(1);
    if (ARG(3) == 0) return;
    ARG(1) = *W(ARG(0) + 96);
    ARG(2) = *W(ARG(0) + 104);
    ARG(1) = 0 - ARG(1);
    *W(ARG(0) + 96) = ARG(1);
    ARG(1) = 0 - ARG(2);
    *W(ARG(0) + 104) = ARG(1);
}

/* (fighter): when its +77 is set, 0x0886E3CC (fighter, 8, 8) and (its owner +92, 8, 8), +7 one up,
 * 0x0886B68C (fighter, 0x2A) and 0x0886B144 (fighter, 0x29); then 0x08861848 (0x20 frame). */
SFA_FUNC(0895A3C8, if_77_two_e3cc_b68c_b144) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[5] = 8; c->r[6] = 8; f_0886E3CC(c);
        ARG(0) = *W(c->r[16] + 92); c->r[5] = 8; c->r[6] = 8; f_0886E3CC(c);
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x2A; f_0886B68C(c);
        ARG(0) = c->r[16]; c->r[5] = 0x29; f_0886B144(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails449(c);
}



void f_088616EC(Cpu *c);

static void frame_out_tails450(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter): steps 1, 0, 7, 0, +236 = 6, +127 and +696 cleared, facing (+11) from +697, +573 = 30, its
 * owner's (+92) +127 = 0x1A, +777 = 1, then 0x088616EC (fighter, 0x43) (0x20 frame). */
SFA_FUNC(088F7B2C, steps_1_0_7_0_573_owner_127) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 92);
    ARG(2) = 1;
    *B(ARG(0) + 4) = 1;
    ARG(2) = 7;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 7;
    ARG(2) = 6;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 236) = 6;
    ARG(2) = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 127) = 0;
    *B(ARG(0) + 696) = 0;
    ARG(3) = 0x1E;
    *B(ARG(0) + 11) = (uint8_t)ARG(2);
    *B(ARG(0) + 573) = 0x1E;
    ARG(2) = 0x1A;
    *B(ARG(1) + 127) = 0x1A;
    ARG(1) = 1;
    *B(ARG(0) + 777) = 1;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x43; f_088616EC(c);
    frame_out_tails450(c);
}

/* (fighter): steps 1, 0, 7, 0, +236 = 8, +127 cleared and its owner's (+92) +127 = 0x11, +573 = 0x15,
 * facing (+11) from +697, +194 and +196..+199 cleared, +777 = 1, +235 = 1. */
SFA_FUNC(08919004, steps_1_0_7_0_owner_127_11) {
    ARG(1) = 1;
    *B(ARG(0) + 4) = 1;
    ARG(1) = 7;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 7;
    ARG(1) = 8;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 236) = 8;
    ARG(1) = *W(ARG(0) + 92);
    *B(ARG(0) + 127) = 0;
    ARG(2) = 0x11;
    *B(ARG(1) + 127) = 0x11;
    ARG(2) = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 573) = 0x15;
    *B(ARG(0) + 11) = (uint8_t)ARG(2);
    *B(ARG(0) + 194) = 0;
    *B(ARG(0) + 199) = 0;
    *B(ARG(0) + 198) = 0;
    *B(ARG(0) + 197) = 0;
    *B(ARG(0) + 196) = 0;
    *B(ARG(0) + 777) = 1;
    *B(ARG(0) + 235) = 1;
}



void f_08821424(Cpu *c);
void f_088219B0(Cpu *c);
void f_08828C04(Cpu *c);
void f_088370D8(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886BF84(Cpu *c);
void f_0886C8BC(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886D468(Cpu *c);
void f_0886D560(Cpu *c);
void f_0886DBE8(Cpu *c);
void f_0886DEC8(Cpu *c);
void f_0887CC68(Cpu *c);
void f_0887D144(Cpu *c);
void f_0887FD2C(Cpu *c);

static void frame_out_tails451(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails451(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails451(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): +235 and +696 cleared, +7 one up, +262 = 1, +83 = 0x1F, its count at +254 one down unless
 * +80 is set, +110 cleared, then 0x088616EC (fighter, 0x32) (0x20 frame). */
static void up_83_1f_count_254_16ec_32_at(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *B(ARG(0) + 235) = 0;
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = 1;
    *B(ARG(0) + 696) = 0;
    *B(ARG(0) + 262) = 1;
    c->r[5] = ARG(0) + 0x53;
    c->r[6] = 0x1F;
    *B(c->r[5]) = 0x1F;
    c->r[5] = (uint32_t)S8(ARG(0) + 80);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)c->r[5];
    }
    c->r[5] = ARG(0) + 0x6C;
    *H(c->r[5] + 2) = 0;
    c->r[5] = 0x32; c->r[31] = back; f_088616EC(c);
    frame_out_tails451(c);
}

/* (fighter): +543 = 2; when its +77 is below zero, +7 one up, +237 = 0 when +81 is set (else -1) and
 * 0x0887FD2C (fighter, a, b); then 0x08861848 (0x20 frame). Two copies. */
static void set_543_2_by_77_neg_fd2c_at(Cpu *c, uint32_t a, uint32_t b, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = 2;
    c->r[6] = (uint32_t)S8(ARG(0) + 77);
    *B(ARG(0) + 543) = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[6] < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        if (c->r[5] != 0) *B(c->r[16] + 237) = 0;
        else { ARG(0) = 0xFFFFFFFFu; *B(c->r[16] + 237) = 0xFF; }
        ARG(0) = c->r[16];
        c->r[5] = a;
        c->r[6] = b; c->r[31] = b1; f_0887FD2C(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b2; f_08861848(c);
    frame_s0_out_tails451(c);
}

/* (fighter): +7 = 1, 0x0886D468, 0x088370D8, 0x0887D144, x (+18) 24 its way (+11), then 0x088616EC
 * (fighter, 0x1C + 2 x +194) (0x20 frame). */
SFA_FUNC(089516EC, three_calls_x_24_16ec_1c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 7) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    ARG(0) = c->r[16]; f_0887D144(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    c->r[6] = *B(c->r[16] + 11);
    ARG(0) = c->r[6] != 0 ? 0x18 : 0xFFFFFFE8u;
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[5] + ARG(0);
    c->r[5] = c->r[6] << 1;
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    c->r[5] = (c->r[5] + 0x1C) & 0xFFFF;
    ARG(0) = c->r[16]; f_088616EC(c);
    frame_s0_out_tails451(c);
}

/* (fighter): at +7 = 0, +262 and +7 = 1, its count at +254 one down unless +80 is set, and 0x088616EC
 * (fighter, 8); else 0x0886469C when bit 7 of its +75 is set, or 0x08861848 (0x20 frame). */
SFA_FUNC(08951D98, start_count_254_or_by_75_b) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    int started = ARG(1) != 0;
    ARG(1) = 1;
    if (!started) {
        *B(ARG(0) + 262) = 1;
        ARG(2) = (uint32_t)S8(ARG(0) + 80);
        *B(ARG(0) + 7) = 1;
        if (ARG(2) == 0) {
            ARG(1) = (uint32_t)S8(ARG(0) + 254) - 1;
            *B(ARG(0) + 254) = (uint8_t)ARG(1);
        }
        ARG(1) = 8; f_088616EC(c);
        frame_out_tails451(c);
        return;
    }
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    if ((int32_t)ARG(1) < 0) { f_0886469C(c); }
    else { f_08861848(c); }
    frame_out_tails451(c);
}

/* (fighter): v0 = 1 after steps 1, 0, 7, 0, +236 = 0xC, +235 = 1 and 0x0886DBE8 when 0x0886C8BC says so;
 * else v0 = 0 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08953890, c8bc_steps_1_0_7_dbe8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 0;
    f_0886C8BC(c);
    int yes = c->r[2] != 0;
    ARG(0) = 1;
    if (yes) {
        *B(c->r[16] + 4) = 1;
        ARG(0) = 7;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 7;
        ARG(0) = 0xC;
        *B(c->r[16] + 7) = 0;
        c->r[5] = 1;
        *B(c->r[16] + 236) = 0xC;
        c->r[17] = 1;
        *B(c->r[16] + 235) = 1;
        ARG(0) = c->r[16]; f_0886DBE8(c);
    }
    c->r[2] = c->r[17];
    tail_s0_s1_tails451(c);
}

/* (fighter): v0 = 1 after steps 1, 0, 7, 0, +236 = 0xA, facing (+11) from +697 and 0x0886DBE8 when
 * 0x0886BF84 says so; else v0 = 0 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08953AEC, bf84_steps_1_0_7_dbe8_a) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 0;
    f_0886BF84(c);
    int yes = c->r[2] != 0;
    ARG(0) = 1;
    if (yes) {
        *B(c->r[16] + 4) = 1;
        ARG(0) = 7;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 7;
        *B(c->r[16] + 7) = 0;
        ARG(0) = 0xA;
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 236) = 0xA;
        c->r[17] = 1;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        ARG(0) = c->r[16]; f_0886DBE8(c);
    }
    c->r[2] = c->r[17];
    tail_s0_s1_tails451(c);
}

/* (obj): its +78 goes round 0..31 and y (+22) bobs one up for the first half, one down for the second;
 * then 0x088219B0 and 0x08821424 (0x20 frame). */
SFA_FUNC(089573AC, bob_by_78_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 78) + 1;
    *B(c->r[16] + 78) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S8(c->r[16] + 78) & 0x1F;
    *B(c->r[16] + 78) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = 1;
    c->r[5] &= 0x10;
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] != 0) ARG(0) = 0xFFFFFFFFu;
    c->r[6] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = ARG(0);
    c->r[5] = c->r[6] + c->r[5];
    ARG(0) = c->r[16];
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    f_088219B0(c);
    ARG(0) = c->r[16]; f_08821424(c);
    frame_s0_out_tails451(c);
}

/* (fighter): when its +251 or +254 is set and 0x0886BF84 says so, steps 1, 0, 7, 0, +236 = 6, facing
 * (+11) from +697 and 0x08828C04 (0x20 frame). */
SFA_FUNC(089586AC, by_251_254_bf84_8c04) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 251);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 254);
        if (ARG(0) == 0) { frame_s0_out_tails451(c); return; }
    }
    ARG(0) = c->r[16]; f_0886BF84(c);
    int yes = c->r[2] != 0;
    ARG(0) = 1;
    if (yes) {
        *B(c->r[16] + 4) = 1;
        ARG(0) = 7;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 7;
        *B(c->r[16] + 7) = 0;
        ARG(0) = 6;
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 236) = 6;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        ARG(0) = c->r[16]; f_08828C04(c);
    }
    frame_s0_out_tails451(c);
}

SFA_FUNC(08959B1C, set_543_2_by_77_neg_fd2c_58) { set_543_2_by_77_neg_fd2c_at(c, 0xFFFFFFEBu, 0x58, 0x08959B70u, 0x08959B78u); }

SFA_FUNC(08959F4C, set_543_2_by_77_neg_fd2c_44) { set_543_2_by_77_neg_fd2c_at(c, 0x23, 0x44, 0x08959FA0u, 0x08959FA8u); }

/* (fighter): v0 = 0. (Reads its steps +4..+7 one after another, stopping at the first that is not 1;
 * the check of +73, +702 and +112 after them can never be reached.) */
SFA_FUNC(0897C4E8, steps_check_always_0) {
    ARG(2) = *B(ARG(0) + 4);
    ARG(1) = 1;
    c->r[2] = 0;
    if (ARG(2) != 1) return;
    static const uint8_t more[3] = { 5, 6, 7 };
    for (int i = 0; i < 3; i++) {
        ARG(3) = *B(ARG(0) + more[i]);
        if (ARG(3) != 1) return;
    }
}

SFA_FUNC(08959614, up_83_1f_count_254_16ec_32) { up_83_1f_count_254_16ec_32_at(c, 0x08959670u); }

/* (fighter): steps 1, 0, 7, 0, +236 = 6, +127 and +696 cleared, facing (+11) from +697, +573 = 30, its
 * owner's (+92) +127 = 0x1A, +777 = 1, then 0x088616EC (fighter, 0x43) (0x20 frame). */
SFA_FUNC(089AAF64, steps_1_0_7_0_573_owner_127_b) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 92);
    ARG(2) = 1;
    *B(ARG(0) + 4) = 1;
    ARG(2) = 7;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 7;
    ARG(2) = 6;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 236) = 6;
    ARG(2) = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 127) = 0;
    *B(ARG(0) + 696) = 0;
    ARG(3) = 0x1E;
    *B(ARG(0) + 11) = (uint8_t)ARG(2);
    *B(ARG(0) + 573) = 0x1E;
    ARG(2) = 0x1A;
    *B(ARG(1) + 127) = 0x1A;
    ARG(1) = 1;
    *B(ARG(0) + 777) = 1;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x43; f_088616EC(c);
    frame_out_tails451(c);
}

/* (fighter): +7 one up, +194 and +552 = 2, +82 = 50, +78 from its facing (+11), +235 cleared,
 * 0x0887CC68, 0x0886D560 (fighter, -0x90), 0x088370D8, then 0x088616EC (fighter, 0x29) (0x20 frame). */
SFA_FUNC(089AD250, up_cc68_d560_16ec_29) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = 2;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 194) = 2;
    *B(c->r[16] + 552) = 2;
    ARG(0) = 0x32;
    c->r[5] = *B(c->r[16] + 11);
    *H(c->r[16] + 82) = 0x32;
    *B(c->r[16] + 78) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0887CC68(c);
    ARG(0) = c->r[16]; c->r[5] = 0xFFFFFF70u; f_0886D560(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[5] = 0x29; f_088616EC(c);
    frame_s0_out_tails451(c);
}

/* (fighter): step 6, its speeds set (+100 0x40000, +108 -0x5800, +104 0, +96 0x20000 its way),
 * 0x0886CA2C (fighter, 8), 0x088616EC (fighter, 0x2F) and 0x0886DEC8 (0x20 frame). */
SFA_FUNC(089ADC14, step_6_jump_ca2c_16ec_2f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 6;
    *B(c->r[16] + 7) = 6;
    ARG(0) = 0x40000;
    c->r[5] = 0xFFFFA800u;
    *W(c->r[16] + 100) = 0x40000;
    *W(c->r[16] + 108) = 0xFFFFA800u;
    *W(c->r[16] + 104) = 0;
    c->r[5] = *B(c->r[16] + 11);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[5] != 0 ? 0x20000u : 0xFFFE0000u;
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = c->r[16]; c->r[5] = 8; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[5] = 0x2F; f_088616EC(c);
    ARG(0) = c->r[16]; f_0886DEC8(c);
    frame_s0_out_tails451(c);
}



void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c);
void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886A530(Cpu *c);
void f_0886BF84(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886D468(Cpu *c);
void f_0886DB2C(Cpu *c);
void f_0887D144(Cpu *c);

static void frame_out_tails452(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails452(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails452(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): steps 1, 0, 7, 0, +236 = 7, +696 and +127 cleared, +235 = 1, facing (+11) from +697, its
 * owner's (+92) +127 = 0x16, +573 = 0x1A, +777 = 1, then 0x088616EC (fighter, 0x16) (0x20 frame). Two
 * copies. */
static void steps_1_0_7_0_owner_16_at(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 92);
    c->r[6] = 1;
    *B(ARG(0) + 4) = 1;
    c->r[6] = 7;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 7;
    c->r[6] = 7;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 236) = 7;
    *B(ARG(0) + 696) = 0;
    c->r[6] = 1;
    c->r[7] = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 235) = 1;
    *B(ARG(0) + 127) = 0;
    *B(ARG(0) + 11) = (uint8_t)c->r[7];
    c->r[7] = 0x16;
    *B(c->r[5] + 127) = 0x16;
    c->r[5] = 0x1A;
    *B(ARG(0) + 573) = 0x1A;
    *B(ARG(0) + 777) = 1;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = 0x16; c->r[31] = back; f_088616EC(c);
    frame_out_tails452(c);
}

/* (fighter): 0x0886469C when bit 7 of its +75 is set; else its count at +82, when set, one down (+262
 * cleared when it reaches zero), 0x0886DB2C unless the count is still running, and 0x08861848 (0x20
 * frame). Two copies. */
static void count_82_db2c_or_469c_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) { ARG(0) = c->r[16]; c->r[31] = b[3]; f_0886469C(c); frame_s0_out_tails452(c); return; }
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    int none = ARG(0) == 0;
    ARG(0) -= 1;
    if (none) { ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886DB2C(c); }
    else {
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        if (ARG(0) == 0) { *B(c->r[16] + 262) = 0; ARG(0) = c->r[16]; c->r[31] = b[0]; f_0886DB2C(c); }
    }
    ARG(0) = c->r[16]; c->r[31] = b[2]; f_08861848(c);
    frame_s0_out_tails452(c);
}

/* (fighter): steps 1, 0, 7, 0, +236 = 8, +235 = 1, +127 and +696 cleared, facing (+11) from +697, +573
 * = 0x1D, its owner's (+92) +127 = 0x19, +777 = 1, then 0x088616EC (fighter, 0x28) (0x20 frame). */
SFA_FUNC(088F2EF4, steps_1_0_7_0_owner_19) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 92);
    ARG(2) = 1;
    *B(ARG(0) + 4) = 1;
    ARG(2) = 7;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 7;
    ARG(2) = 8;
    *B(ARG(0) + 7) = 0;
    ARG(3) = 1;
    *B(ARG(0) + 236) = 8;
    *B(ARG(0) + 235) = 1;
    ARG(2) = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 127) = 0;
    *B(ARG(0) + 696) = 0;
    c->r[8] = 0x1D;
    *B(ARG(0) + 11) = (uint8_t)ARG(2);
    *B(ARG(0) + 573) = 0x1D;
    ARG(2) = 0x19;
    *B(ARG(1) + 127) = 0x19;
    *B(ARG(0) + 777) = 1;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x28; f_088616EC(c);
    frame_out_tails452(c);
}

/* (fighter): steps 1, 0, 7, 0, +236 = 3, +235 = 1, +127 and +696 cleared, facing (+11) from +697, +573
 * = 0x20, its owner's (+92) +127 = 0x1C, +777 = 1, then 0x088616EC (fighter, 0x19) (0x20 frame). */
SFA_FUNC(0893005C, steps_1_0_7_0_owner_1c) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 92);
    ARG(2) = 1;
    *B(ARG(0) + 4) = 1;
    ARG(2) = 7;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 7;
    ARG(2) = 3;
    *B(ARG(0) + 7) = 0;
    ARG(3) = 1;
    *B(ARG(0) + 236) = 3;
    *B(ARG(0) + 235) = 1;
    ARG(2) = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 127) = 0;
    *B(ARG(0) + 696) = 0;
    c->r[8] = 0x20;
    *B(ARG(0) + 11) = (uint8_t)ARG(2);
    *B(ARG(0) + 573) = 0x20;
    ARG(2) = 0x1C;
    *B(ARG(1) + 127) = 0x1C;
    *B(ARG(0) + 777) = 1;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x19; f_088616EC(c);
    frame_out_tails452(c);
}

/* (fighter): its count at +82, when set, one down (+262 cleared when it reaches zero); then 0x0886A530
 * and 0x0886469C when bit 7 of its +75 is set, else 0x0886DB2C and 0x08861848 (0x20 frame). */
SFA_FUNC(089511A0, count_82_262_by_75) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    *W(c->r[29] + 20) = c->r[31];
    int none = ARG(0) == 0;
    ARG(0) -= 1;
    if (!none) {
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        if (ARG(0) == 0) *B(c->r[16] + 262) = 0;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = c->r[16]; f_0886A530(c);
        ARG(0) = c->r[16]; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; f_0886DB2C(c);
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out_tails452(c);
}

/* (fighter): v0 = whether 0x0886BF84 says so; when it does, steps 1, 0, 7, 0, +236 = 13, +235 = 1 and
 * facing (+11) from +697 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089538FC, if_bf84_steps_1_0_7_0_236_d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 0; f_0886BF84(c);
    int yes = c->r[2] != 0;
    ARG(0) = 1;
    if (yes) {
        *B(c->r[16] + 4) = 1;
        ARG(0) = 7;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 7;
        ARG(0) = 0xD;
        *B(c->r[16] + 7) = 0;
        *B(c->r[16] + 236) = 0xD;
        c->r[5] = 1;
        ARG(0) = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 235) = 1;
        c->r[17] = 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
    }
    c->r[2] = c->r[17];
    tail_s0_s1_tails452(c);
}

/* (fighter): +7 one up, 0x0886CA2C (fighter, 15), then its four speeds (+96..+108) from the 16 bytes
 * for its +194 at 0x08A830F8 (0x20 frame). */
SFA_FUNC(08954030, up_ca2c_speeds_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0xF; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0x08A830F8u;
    ARG(0) = (ARG(0) << 4) + c->r[5];
    c->r[5] = *W(ARG(0));
    *W(c->r[16] + 96) = c->r[5];
    c->r[5] = *W(ARG(0) + 4);
    *W(c->r[16] + 100) = c->r[5];
    c->r[5] = *W(ARG(0) + 8);
    *W(c->r[16] + 104) = c->r[5];
    ARG(0) = *W(ARG(0) + 12);
    *W(c->r[16] + 108) = ARG(0);
    frame_s0_out_tails452(c);
}

/* (fighter): +7 one up, +237 = 1 when +81 is set (else -1), +823 = 0x32, 0x0887D144, 0x0886D468,
 * 0x088370D8, then 0x088616EC (fighter, 9) (0x20 frame). */
SFA_FUNC(089548DC, up_237_823_three_calls_16ec_9) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    c->r[6] = (uint32_t)S8(ARG(0) + 81);
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] != 0 ? 1 : 0xFFFFFFFFu;
    *B(c->r[16] + 237) = (uint8_t)ARG(0);
    ARG(0) = 0x32;
    c->r[5] = c->r[16] + 0x334;
    *B(c->r[5] + 3) = 0x32;
    ARG(0) = c->r[16]; f_0887D144(c);
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[5] = 9; f_088616EC(c);
    frame_s0_out_tails452(c);
}

SFA_FUNC(088EEE78, steps_1_0_7_0_owner_16) { steps_1_0_7_0_owner_16_at(c, 0x088EEED8u); }

SFA_FUNC(08962E3C, steps_1_0_7_0_owner_16_b) { steps_1_0_7_0_owner_16_at(c, 0x08962E9Cu); }

/* (fighter): 0x08861848 while the byte at 0x092E124C or 0x092E1244 is set; else +7 one up and 0x0886163C
 * (fighter, 0x23 when its +692 is 6, else 0x24) (0x20 frame). */
SFA_FUNC(0895809C, unless_round_flags_163c_by_692) {
    c->r[29] -= 0x20;
    ARG(1) = 0x092E1228u;
    ARG(2) = (uint32_t)S8(ARG(1) + 36);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) == 0) {
        ARG(1) = (uint32_t)S8(ARG(1) + 28);
        if (ARG(1) == 0) {
            ARG(1) = *B(ARG(0) + 7);
            ARG(2) = (uint32_t)S8(ARG(0) + 692);
            ARG(1) += 1;
            *B(ARG(0) + 7) = (uint8_t)ARG(1);
            ARG(1) = 6;
            if (ARG(2) == 6) { ARG(1) = 0x23; f_0886163C(c); }
            else { ARG(1) = 0x24; f_0886163C(c); }
            frame_out_tails452(c);
            return;
        }
    }
    f_08861848(c);
    frame_out_tails452(c);
}

/* (obj): while its owner's (+88) +77 is below zero and the owner is within 0x70 to its left or 0x70 to
 * its right (x +18), +5 one up and 0x088219B0; then 0x088215C4 (0x20 frame). */
SFA_FUNC(0895B014, near_owner_up_5_19b0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 88);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = (uint32_t)S16(ARG(0) + 18);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = ARG(0) - c->r[5] + 0x70;
        ARG(0) = (uint32_t)(int32_t)(int16_t)ARG(0) & 0xFFFF;
        ARG(0) = (int32_t)ARG(0) < 225;
        if (ARG(0) != 0) {
            c->r[5] = *B(c->r[16] + 5) + 1u;
            ARG(0) = c->r[16];
            *B(c->r[16] + 5) = (uint8_t)c->r[5];
            f_088219B0(c);
        }
    }
    ARG(0) = c->r[16]; f_088215C4(c);
    frame_s0_out_tails452(c);
}

SFA_FUNC(089AB970, count_82_db2c_or_469c) {
    static const uint32_t b[4] = { 0x089AB9B4u, 0x089AB9C4u, 0x089AB9CCu, 0x089AB9DCu };
    count_82_db2c_or_469c_at(c, b);
}

SFA_FUNC(089AD18C, count_82_db2c_or_469c_b) {
    static const uint32_t b[4] = { 0x089AD1D0u, 0x089AD1E0u, 0x089AD1E8u, 0x089AD1F8u };
    count_82_db2c_or_469c_at(c, b);
}



void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_0886175C(Cpu *c);
void f_08861848(Cpu *c);
void f_08863114(Cpu *c);
void f_0886BF84(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886D678(Cpu *c);
void f_0886DB94(Cpu *c);
void f_0886DBE8(Cpu *c);
void f_0886DEC8(Cpu *c);

static void frame_out_tails453(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails453(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails453(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): +820 the high byte of +822, 0x088616EC (fighter, 0x1D + +78), +28 by ten times +821, then
 * 0x0886175C (s0, s1 kept, 0x20 frame). Two copies. */
static void set_820_16ec_skip_28_at(Cpu *c, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = c->r[16] + 0x334;
    ARG(0) = (uint32_t)S16(c->r[17] + 2) & 0xFF00;
    ARG(0) = (uint32_t)((int32_t)ARG(0) >> 8);
    *B(c->r[17]) = (uint8_t)ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = c->r[16];
    c->r[5] += 0x1D;
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] &= 0xFFFF; c->r[31] = b1; f_088616EC(c);
    ARG(0) = *B(c->r[17] + 1);
    c->r[6] = ARG(0) << 3;
    c->r[5] = *W(c->r[16] + 28);
    c->r[6] = ARG(0) + c->r[6];
    ARG(0) += c->r[6];
    ARG(0) = c->r[5] + ARG(0);
    *W(c->r[16] + 28) = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = b2; f_0886175C(c);
    tail_s0_s1_tails453(c);
}

/* (fighter): steps 1, 0, 7, 0, +236 = 8, facing (+11) from +697, +235 = 1, +127, +194, +696 cleared,
 * its owner's (+92) +127 = 0x1B, +573 = 0x1F, +777 = 1, then 0x088616EC (fighter, 0x1A) (0x20 frame).
 * Two copies. */
static void steps_1_0_7_0_owner_1b_at(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = 1;
    *B(ARG(0) + 4) = 1;
    c->r[5] = 7;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 7;
    *B(ARG(0) + 7) = 0;
    c->r[5] = 8;
    c->r[6] = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 236) = 8;
    c->r[5] = 1;
    *B(ARG(0) + 11) = (uint8_t)c->r[6];
    *B(ARG(0) + 235) = 1;
    *B(ARG(0) + 127) = 0;
    *B(ARG(0) + 194) = 0;
    c->r[6] = *W(ARG(0) + 92);
    *B(ARG(0) + 696) = 0;
    c->r[7] = 0x1B;
    *B(c->r[6] + 127) = 0x1B;
    c->r[6] = 0x1F;
    *B(ARG(0) + 573) = 0x1F;
    *B(ARG(0) + 777) = 1;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = 0x1A; c->r[31] = back; f_088616EC(c);
    frame_out_tails453(c);
}

/* (fighter): v0 = whether 0x0886BF84 says so; when it does, steps 1, 0, 7, 0, +236 = n, +235 = 1,
 * facing (+11) from +697 and fn (s0, s1 kept, 0x20 frame). Two copies. */
static void if_bf84_steps_236_at(Cpu *c, uint32_t n, void (*fn)(Cpu *), uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 0; c->r[31] = b1; f_0886BF84(c);
    int yes = c->r[2] != 0;
    ARG(0) = 1;
    if (yes) {
        *B(c->r[16] + 4) = 1;
        ARG(0) = 7;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 7;
        ARG(0) = n;
        *B(c->r[16] + 7) = 0;
        *B(c->r[16] + 236) = (uint8_t)n;
        c->r[5] = 1;
        ARG(0) = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 235) = 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        c->r[17] = 1;
        ARG(0) = c->r[16]; c->r[31] = b2; fn(c);
    }
    c->r[2] = c->r[17];
    tail_s0_s1_tails453(c);
}

/* (fighter): step 12, its speeds set (+100 0x58000, +108 -0x1800, +104 0, +96 0x20000 its way),
 * 0x0886CA2C (fighter, 8), 0x088616EC (fighter, 0x3C) and 0x0886DEC8 (0x20 frame). */
SFA_FUNC(089ADE08, step_c_jump_ca2c_16ec_3c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0xC;
    *B(c->r[16] + 7) = 0xC;
    ARG(0) = 0x58000;
    c->r[5] = 0xFFFFE800u;
    *W(c->r[16] + 100) = 0x58000;
    *W(c->r[16] + 108) = 0xFFFFE800u;
    *W(c->r[16] + 104) = 0;
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = 0xFFFE0000u;
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] != 0) ARG(0) = 0x20000;
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = c->r[16]; c->r[5] = 8; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[5] = 0x3C; f_088616EC(c);
    ARG(0) = c->r[16]; f_0886DEC8(c);
    frame_s0_out_tails453(c);
}

SFA_FUNC(08950E50, set_820_16ec_skip_28_b) { set_820_16ec_skip_28_at(c, 0x08950E8Cu, 0x08950EB0u); }

SFA_FUNC(08909AF8, steps_1_0_7_0_owner_1b) { steps_1_0_7_0_owner_1b_at(c, 0x08909B5Cu); }

SFA_FUNC(08953738, steps_1_0_7_0_owner_1b_b) { steps_1_0_7_0_owner_1b_at(c, 0x0895379Cu); }

/* (fighter): unless its +77 is set, step 4, in the air (+73 = 1) and its speeds (+96, +104, +100, +108)
 * from the 16 bytes for its +194 at 0x08A7E908; then 0x08861848 (0x20 frame). */
SFA_FUNC(08951820, unless_77_jump_by_194_e908) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = (uint32_t)S8(ARG(0) + 194);
        ARG(2) = 4;
        *B(ARG(0) + 7) = 4;
        ARG(2) = 0x08A7E908u;
        ARG(3) = 1;
        ARG(1) <<= 4;
        *B(ARG(0) + 73) = 1;
        ARG(1) += ARG(2);
        ARG(2) = *W(ARG(1));
        *W(ARG(0) + 96) = ARG(2);
        ARG(2) = *W(ARG(1) + 4);
        *W(ARG(0) + 104) = ARG(2);
        ARG(2) = *W(ARG(1) + 8);
        *W(ARG(0) + 100) = ARG(2);
        ARG(1) = *W(ARG(1) + 12);
        *W(ARG(0) + 108) = ARG(1);
    }
    f_08861848(c);
    frame_out_tails453(c);
}

/* (fighter): at step 0, +7 one up, facing (+11) from +697, +235 = 1, 0x08863114, 0x0886CA2C (fighter,
 * +194) and 0x08861674 (fighter, 0xC + +194); at step 1, 0x0886D678 (0x20 frame). */
SFA_FUNC(0895303C, start_3114_ca2c_1674_or_d678) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    int later = c->r[5] != 0;
    ARG(0) = 1;
    if (later) {
        if (c->r[5] == 1) { ARG(0) = c->r[16]; f_0886D678(c); }
        frame_s0_out_tails453(c);
        return;
    }
    c->r[5] += 1;
    c->r[6] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *B(c->r[16] + 11) = (uint8_t)c->r[6];
    *B(c->r[16] + 235) = 1;
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0xC) & 0xFFFF; f_08861674(c);
    frame_s0_out_tails453(c);
}

SFA_FUNC(08953564, if_bf84_steps_236_2_db94) { if_bf84_steps_236_at(c, 2, f_0886DB94, 0x08953580u, 0x089535C0u); }

SFA_FUNC(089537A8, if_bf84_steps_236_5_dbe8) { if_bf84_steps_236_at(c, 5, f_0886DBE8, 0x089537C4u, 0x08953804u); }



void f_088215C4(Cpu *c);
void f_08836E60(Cpu *c);
void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08863114(Cpu *c);
void f_0886BF84(Cpu *c);
void f_0886C508(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886DB94(Cpu *c);
void f_0887DF88(Cpu *c);
void f_0887E420(Cpu *c);
void f_0887FC70(Cpu *c);
void f_0887FD2C(Cpu *c);

static void frame_out_tails454(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails454(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails454(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): +7 one up, +235 = 1, facing (+11) from +697, 0x08863114, 0x0886CA2C (fighter, +194) and
 * 0x08861674 (fighter, 0xC + +194, 3 more when its +193 is set) (0x20 frame). Four copies. */
static void up_3114_ca2c_1674_by_193_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[5] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    ARG(0) = (ARG(0) + 0xC) & 0xFFFF;
    if (c->r[5] != 0) ARG(0) = (ARG(0) + 3) & 0xFFFF;
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = b[2]; f_08861674(c);
    frame_s0_out_tails454(c);
}

/* (fighter): +7 one up, +262 = 1, its speeds (+96, +104, +108 from the 12 bytes for its +194 at
 * a table, +100 = 0xC0000), then 0x088616EC (fighter, 0x22 + +194) (0x20 frame). Two copies. */
static void up_262_leap_by_194_16ec_22_at(Cpu *c, uint32_t table, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    c->r[6] = (uint32_t)S8(ARG(0) + 194);
    c->r[5] += 1;
    c->r[7] = 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[8] = c->r[6] + c->r[6];
    *B(ARG(0) + 262) = 1;
    c->r[5] = c->r[6] + c->r[8];
    c->r[7] = table;
    c->r[5] <<= 2;
    c->r[5] += c->r[7];
    c->r[7] = *W(c->r[5]);
    c->r[8] = 0xC0000;
    *W(ARG(0) + 96) = c->r[7];
    *W(ARG(0) + 100) = 0xC0000;
    c->r[7] = *W(c->r[5] + 4);
    *W(ARG(0) + 104) = c->r[7];
    c->r[6] += 0x22;
    c->r[7] = *W(c->r[5] + 8);
    c->r[5] = c->r[6] & 0xFFFF;
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 108) = c->r[7]; c->r[31] = back; f_088616EC(c);
    frame_out_tails454(c);
}

/* (obj): its count at +83 one down; once below zero its step (+4) one up; else 0x088215C4 when the
 * bytes at 0x08E7594B and 0x08E75952 add up odd (0x20 frame). Two copies. */
static void count_83_next_or_blink_at(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x53;
    c->r[6] = (uint32_t)S8(c->r[5]) - 1;
    c->r[7] = c->r[6] << 24;
    *B(c->r[5]) = (uint8_t)c->r[6];
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 24);
    *W(c->r[29] + 16) = c->r[31];
    int done = (int32_t)c->r[5] < 0;
    c->r[5] = 0x08E70000u;
    if (done) {
        c->r[5] = *B(ARG(0) + 4) + 1u;
        *B(ARG(0) + 4) = (uint8_t)c->r[5];
        frame_out_tails454(c);
        return;
    }
    c->r[5] += 0x5910;
    c->r[6] = (uint32_t)S8(c->r[5] + 59);
    c->r[5] = (uint32_t)S8(c->r[5] + 66);
    c->r[5] = (c->r[6] + c->r[5]) & 1;
    if (c->r[5] != 0) { c->r[31] = back; f_088215C4(c); }
    frame_out_tails454(c);
}

/* (obj): step (+4) one up, its picture from its owner's (+88) (+14, +24, at its x +18 and y +22), +12
 * cleared, +86 = 5, then 0x0887DF88 (obj, 0x48 when its +3 is 5, else 0x49) (0x20 frame). Two
 * copies. */
static void copy_owner_picture_df88_at(Cpu *c, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 4);
    c->r[6] = *W(ARG(0) + 88);
    c->r[5] += 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    c->r[5] = *B(c->r[6] + 14);
    *B(ARG(0) + 14) = (uint8_t)c->r[5];
    c->r[5] = *H(c->r[6] + 24);
    *B(ARG(0) + 12) = 0;
    *H(ARG(0) + 24) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[6] + 18);
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[6] + 22);
    c->r[6] = *B(ARG(0) + 3);
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    c->r[7] = 5;
    c->r[5] = 5;
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 86) = 5;
    if (c->r[6] == 5) { c->r[5] = 0x48; c->r[31] = b1; f_0887DF88(c); }
    else { c->r[5] = 0x49; c->r[31] = b2; f_0887DF88(c); }
    frame_out_tails454(c);
}

/* (fighter): v0 = 1 when its +568 is clear and 0x0886C508 says so; then steps 1, 0, 7, 0, +236 = 6,
 * +235 = 1 and +194 = 1 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0895381C, unless_568_if_c508_steps) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 568);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; f_0886C508(c);
        int yes = c->r[2] != 0;
        ARG(0) = 1;
        if (yes) {
            *B(c->r[16] + 4) = 1;
            ARG(0) = 7;
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = 7;
            ARG(0) = 6;
            *B(c->r[16] + 7) = 0;
            c->r[5] = 1;
            *B(c->r[16] + 236) = 6;
            *B(c->r[16] + 235) = 1;
            c->r[17] = 1;
            *B(c->r[16] + 194) = 1;
        }
    }
    c->r[2] = c->r[17];
    tail_s0_s1_tails454(c);
}

/* (fighter): +123 cleared, +7 one up, 0x0887E420 (fighter, -0x1B, 0), +96 and +104 from the 8 bytes for
 * its +194 at 0x08A831FC, then 0x088616EC (fighter, 0x12) (0x20 frame). */
SFA_FUNC(08955690, up_e420_speeds_by_194_16ec_12) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 123) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0xFFFFFFE5u;
    *W(c->r[29] + 20) = c->r[31];
    c->r[6] = 0; f_0887E420(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194) << 3;
    c->r[5] = 0x08A831FCu;
    c->r[5] = ARG(0) + c->r[5];
    c->r[6] = *W(c->r[5]);
    *W(c->r[16] + 96) = c->r[6];
    c->r[6] = *W(c->r[5] + 4);
    ARG(0) = c->r[16];
    c->r[5] = 0x12;
    *W(c->r[16] + 104) = c->r[6]; f_088616EC(c);
    frame_s0_out_tails454(c);
}

/* (fighter): +543 = 2, 0x08861848; then unless bit 7 of its +77 is set, +237 cleared, +7 one up and
 * +573 the byte at 0x08A8433C for 3 (when +81 is set) or for its +194 (0x20 frame). */
SFA_FUNC(08959FB8, f61848_573_by_433c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 2;
    *B(c->r[16] + 543) = 2;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) >= 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 237) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = 3;
        if (c->r[5] == 0) ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 0x08A8433Cu;
        ARG(0) += c->r[5];
        ARG(0) = (uint32_t)S8(ARG(0));
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
    }
    frame_s0_out_tails454(c);
}

SFA_FUNC(08958360, up_3114_ca2c_1674_by_193) {
    static const uint32_t b[3] = { 0x08958394u, 0x089583A0u, 0x089583C8u };
    up_3114_ca2c_1674_by_193_at(c, b);
}

/* (fighter): steps 1, 0, 7, 0, +236 = 3, +696 and +127 cleared, +235 = 1, facing (+11) from +697, its
 * owner's (+92) +127 = 0x18, +573 = 0x1C, +193 and +777 = 1, then 0x088616EC (fighter, 0x1E) (0x20
 * frame). */
SFA_FUNC(08973780, steps_1_0_7_0_owner_18) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 92);
    ARG(2) = 1;
    *B(ARG(0) + 4) = 1;
    ARG(2) = 7;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 7;
    ARG(2) = 3;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 236) = 3;
    *B(ARG(0) + 696) = 0;
    ARG(2) = 1;
    ARG(3) = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 235) = 1;
    *B(ARG(0) + 127) = 0;
    *B(ARG(0) + 11) = (uint8_t)ARG(3);
    ARG(3) = 0x18;
    *B(ARG(1) + 127) = 0x18;
    ARG(1) = 0x1C;
    *B(ARG(0) + 573) = 0x1C;
    *B(ARG(0) + 193) = 1;
    *B(ARG(0) + 777) = 1;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x1E; f_088616EC(c);
    frame_out_tails454(c);
}

/* (fighter): steps 1, 0, 7, 0, +236 = 7, +696 = 1, +235 = 1, +127 cleared, facing (+11) from +697, its
 * owner's (+92) +127 = 0x17, +573 = 0x1B, +193 and +777 = 1, then 0x088616EC (fighter, 12) (0x20
 * frame). */
SFA_FUNC(0898A77C, steps_1_0_7_0_owner_17_c) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 92);
    ARG(2) = 1;
    *B(ARG(0) + 4) = 1;
    ARG(2) = 7;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 7;
    ARG(2) = 7;
    *B(ARG(0) + 7) = 0;
    ARG(3) = 1;
    *B(ARG(0) + 236) = 7;
    *B(ARG(0) + 696) = 1;
    ARG(2) = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 235) = 1;
    *B(ARG(0) + 127) = 0;
    *B(ARG(0) + 11) = (uint8_t)ARG(2);
    ARG(2) = 0x17;
    *B(ARG(1) + 127) = 0x17;
    ARG(1) = 0x1B;
    *B(ARG(0) + 573) = 0x1B;
    *B(ARG(0) + 193) = 1;
    *B(ARG(0) + 777) = 1;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0xC; f_088616EC(c);
    frame_out_tails454(c);
}

SFA_FUNC(089591E4, up_262_leap_by_194_16ec_22) { up_262_leap_by_194_16ec_22_at(c, 0x08A842A0u, 0x08959248u); }

/* (fighter): v0 = whether 0x0886BF84 says so; when it does, steps 1, 0, 7, 0, +236 cleared, +235 = 1,
 * facing (+11) and +78 from +697 and 0x0886DB94 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089AB254, if_bf84_steps_face_78_db94) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 0; f_0886BF84(c);
    int yes = c->r[2] != 0;
    ARG(0) = 1;
    if (yes) {
        *B(c->r[16] + 4) = 1;
        ARG(0) = 7;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 7;
        *B(c->r[16] + 7) = 0;
        *B(c->r[16] + 236) = 0;
        ARG(0) = 1;
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 235) = 1;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        c->r[17] = 1;
        *B(c->r[16] + 78) = (uint8_t)c->r[5];
        ARG(0) = c->r[16]; f_0886DB94(c);
    }
    c->r[2] = c->r[17];
    tail_s0_s1_tails454(c);
}

/* (fighter): its count at +82 one down; when its +77 is set, step 2, +237 = 1 when +81 is set (else -1),
 * 0x0887FD2C (fighter, 0x1E, 0x30) and 0x0887FC70 (fighter, -0x2C, 0x30); then 0x08861848 (0x20 frame). */
SFA_FUNC(089AC374, count_82_if_77_fd2c_fc70) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    c->r[6] = (uint32_t)S8(ARG(0) + 77);
    c->r[5] -= 1;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[6] != 0) {
        ARG(0) = 2;
        *B(c->r[16] + 7) = 2;
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = 0xFFFFFFFFu;
        if (c->r[5] != 0) ARG(0) = 1;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[5] = 0x1E; c->r[6] = 0x30; f_0887FD2C(c);
        ARG(0) = c->r[16]; c->r[5] = 0xFFFFFFD4u; c->r[6] = 0x30; f_0887FC70(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails454(c);
}

/* (fighter): 0x08861848; then when its +77 is set, step 2, +77 cleared, in the air (+73 = 1) and its
 * speeds set (+104 0, +96 the word for its +194 at 0x08AA2C3C, +100 0x70000, +108 -0x5800) (0x20
 * frame). */
SFA_FUNC(089AD8B8, f61848_if_77_leap_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    int set = ARG(0) != 0;
    ARG(0) = 2;
    if (set) {
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        *B(c->r[16] + 7) = 2;
        ARG(0) = 1;
        *B(c->r[16] + 77) = 0;
        *B(c->r[16] + 73) = 1;
        ARG(0) = c->r[5] << 2;
        c->r[5] = 0x08AA2C3Cu;
        ARG(0) += c->r[5];
        ARG(0) = *W(ARG(0));
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = 0x70000;
        c->r[5] = 0xFFFFA800u;
        *W(c->r[16] + 100) = 0x70000;
        *W(c->r[16] + 108) = 0xFFFFA800u;
    }
    frame_s0_out_tails454(c);
}

/* (fighter): when its +77 is 1, +77 cleared and the byte at 0x092E124B = 0x18; its count at +82, when
 * set, one down, and at zero its side's bit (1 << +337) set in the byte at 0x092E1233; then 0x08861848
 * (0x20 frame). (A copy of 0x088FBC5C.) */
SFA_FUNC(089AF078, by_77_1_count_82_mark_side_b) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S8(ARG(0) + 77);
    ARG(1) = 1;
    *W(c->r[29] + 16) = c->r[31];
    int other = ARG(2) != 1;
    ARG(3) = 0x092E0000u;
    if (!other) {
        *B(ARG(0) + 77) = 0;
        ARG(2) = 0x18;
        ARG(3) += 0x1228;
        *B(ARG(3) + 35) = 0x18;
    }
    ARG(2) = (uint32_t)S16(ARG(0) + 82);
    int none = ARG(2) == 0;
    ARG(2) -= 1;
    if (!none) {
        ARG(3) = ARG(2) << 16;
        *H(ARG(0) + 82) = (uint16_t)ARG(2);
        ARG(2) = (uint32_t)((int32_t)ARG(3) >> 16);
        int run = ARG(2) != 0;
        ARG(3) = 0x092E0000u;
        if (!run) {
            ARG(2) = (uint32_t)S8(ARG(0) + 337);
            ARG(3) += 0x1228;
            c->r[8] = (uint32_t)S8(ARG(3) + 11);
            ARG(1) <<= (ARG(2) & 31);
            ARG(1) = c->r[8] | ARG(1);
            *B(ARG(3) + 11) = (uint8_t)ARG(1);
        }
    }
    f_08861848(c);
    frame_out_tails454(c);
}

SFA_FUNC(0895B0DC, count_83_next_or_blink) { count_83_next_or_blink_at(c, 0x0895B12Cu); }

SFA_FUNC(0895B2BC, copy_owner_picture_df88) { copy_owner_picture_df88_at(c, 0x0895B314u, 0x0895B328u); }

/* (fighter): 0x08836E60 (1) unless the byte at 0x08E75949 is 3, when its +373 is set, its +126 is at
 * least 2 and its owner's (+92) steps are 1, 0, 6 or 5 (0x20 frame). */
SFA_FUNC(08837170, by_owner_steps_6e60) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S8(0x08E75910u + 57);
    ARG(1) = 3;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) == 3) { frame_out_tails454(c); return; }
    ARG(1) = (uint32_t)S8(ARG(0) + 373);
    if (ARG(1) == 0) { frame_out_tails454(c); return; }
    ARG(1) = (uint32_t)S8(ARG(0) + 126);
    ARG(1) = (int32_t)ARG(1) < 2;
    if (ARG(1) != 0) { frame_out_tails454(c); return; }
    ARG(0) = *W(ARG(0) + 92);
    ARG(1) = 1;
    ARG(2) = *B(ARG(0) + 4);
    if (ARG(2) != 1) { frame_out_tails454(c); return; }
    ARG(1) = *B(ARG(0) + 5);
    if (ARG(1) != 0) { frame_out_tails454(c); return; }
    ARG(0) = *B(ARG(0) + 6);
    ARG(1) = 6;
    int six = ARG(0) == 6;
    ARG(1) = 5;
    if (!six && ARG(0) != 5) { frame_out_tails454(c); return; }
    ARG(0) = 1; f_08836E60(c);
    frame_out_tails454(c);
}



void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08863114(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886E294(Cpu *c);
void f_0887DF88(Cpu *c);
void f_089238A0(Cpu *c);

static void frame_out_tails455(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails455(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): its count at +82 one down; at zero, step 3, +237 cleared and +573 the byte of a table
 * for 0x0886E294's answer (when +81 is set) or for its +194 (0x20 frame). Two copies. */
static void count_82_573_by_table_at(Cpu *c, uint32_t table, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] -= 1;
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    int run = ARG(0) != 0;
    ARG(0) = 3;
    if (!run) {
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        *B(c->r[16] + 7) = 3;
        if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = back; f_0886E294(c); ARG(0) = c->r[2]; }
        else ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = table;
        ARG(0) += c->r[5];
        ARG(0) = (uint32_t)S8(ARG(0));
        *B(c->r[16] + 237) = 0;
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
    }
    frame_s0_out_tails455(c);
}

/* (fighter): steps 1, 0, 7, 6, +236 = 2, +696 and +127 cleared, +235 = 1, +194 = 2, facing (+11) from
 * +697, its owner's (+92) +127 = 0x15, +573 = 0x19, +777 = 1, then 0x088616EC (fighter, 0x28) (0x20
 * frame). Two copies. */
static void steps_1_0_7_6_owner_15_at(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 92);
    c->r[6] = 1;
    *B(ARG(0) + 4) = 1;
    c->r[6] = 7;
    *B(ARG(0) + 5) = 0;
    c->r[7] = 6;
    *B(ARG(0) + 6) = 7;
    c->r[6] = 2;
    *B(ARG(0) + 7) = 6;
    *B(ARG(0) + 236) = 2;
    c->r[7] = 1;
    *B(ARG(0) + 696) = 0;
    *B(ARG(0) + 235) = 1;
    c->r[8] = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 194) = 2;
    *B(ARG(0) + 127) = 0;
    *B(ARG(0) + 11) = (uint8_t)c->r[8];
    c->r[6] = 0x15;
    *B(c->r[5] + 127) = 0x15;
    c->r[5] = 0x19;
    *B(ARG(0) + 573) = 0x19;
    *B(ARG(0) + 777) = 1;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = 0x28; c->r[31] = back; f_088616EC(c);
    frame_out_tails455(c);
}

/* (fighter): steps 1, 0, 7, 0, +236 = 9, +696 and +127 cleared, its owner's (+92) +127 = 0x1C, +573 =
 * 0x24, 0x089238A0, 0x088616EC (fighter, 0x19) and +777 = 1 (0x20 frame). */
SFA_FUNC(08920E3C, steps_1_0_7_0_38a0_16ec_19) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 4) = 1;
    ARG(0) = 7;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 7;
    ARG(0) = 9;
    *B(c->r[16] + 7) = 0;
    *B(c->r[16] + 236) = 9;
    *B(c->r[16] + 696) = 0;
    ARG(0) = *W(c->r[16] + 92);
    *B(c->r[16] + 127) = 0;
    c->r[5] = 0x1C;
    *B(ARG(0) + 127) = 0x1C;
    ARG(0) = 0x24;
    *B(c->r[16] + 573) = 0x24;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_089238A0(c);
    ARG(0) = c->r[16]; c->r[5] = 0x19; f_088616EC(c);
    ARG(0) = 1;
    *B(c->r[16] + 777) = 1;
    frame_s0_out_tails455(c);
}

SFA_FUNC(0895159C, count_82_573_by_e8e8) { count_82_573_by_table_at(c, 0x08A7E8E8u, 0x089515DCu); }

/* (fighter): +7 one up, facing (+11) from +697, +235 = 1, 0x08863114, 0x0886CA2C (fighter, +194) and
 * 0x08861674 (fighter, 2 * +194, 6 more when its +193 is set) (0x20 frame). */
SFA_FUNC(089582A4, up_3114_ca2c_1674_by_2x194) {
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
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    ARG(0) = 0;
    if (c->r[5] != 0) ARG(0) = 6;
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = ARG(0);
    c->r[6] += c->r[6];
    c->r[5] += c->r[6];
    ARG(0) = c->r[16];
    c->r[5] &= 0xFFFF; f_08861674(c);
    frame_s0_out_tails455(c);
}

/* (obj): step (+4) one up, +9 and +12 cleared, its picture and place from its owner's (+88) (+14, +24,
 * facing +11, x +18 also kept at +98, y +22), +82 cleared, +86 = 5, then 0x0887DF88 (obj, 15) (0x20
 * frame). */
SFA_FUNC(0895B534, copy_owner_place_df88_f) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 4);
    ARG(2) = *W(ARG(0) + 88);
    ARG(1) += 1;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    *B(ARG(0) + 9) = 0;
    ARG(1) = *B(ARG(2) + 14);
    *B(ARG(0) + 14) = (uint8_t)ARG(1);
    ARG(1) = *H(ARG(2) + 24);
    *H(ARG(0) + 24) = (uint16_t)ARG(1);
    ARG(1) = *B(ARG(2) + 11);
    *B(ARG(0) + 12) = 0;
    *B(ARG(0) + 11) = (uint8_t)ARG(1);
    ARG(1) = (uint32_t)S16(ARG(2) + 18);
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)S16(ARG(2) + 22);
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)S16(ARG(2) + 18);
    ARG(3) = ARG(0) + 0x60;
    *H(ARG(3) + 2) = (uint16_t)ARG(1);
    ARG(2) = 5;
    *H(ARG(0) + 82) = 0;
    *H(ARG(0) + 86) = 5;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0xF; f_0887DF88(c);
    frame_out_tails455(c);
}

/* (fighter): +236 = 3, steps 1, 0, 7, 0, +696 and +127 cleared, +235 = 1, facing (+11) from +697, +193
 * = 2, its owner's (+92) +127 = 0x17, +573 = 0x1B, +777 = 1, then 0x088616EC (fighter, 11) (0x20
 * frame). */
SFA_FUNC(08967648, steps_1_0_7_0_owner_17_d) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 92);
    ARG(2) = 3;
    ARG(3) = 1;
    *B(ARG(0) + 236) = 3;
    *B(ARG(0) + 4) = 1;
    ARG(2) = 7;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 7;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 696) = 0;
    ARG(2) = 1;
    ARG(3) = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 235) = 1;
    *B(ARG(0) + 127) = 0;
    c->r[8] = 2;
    *B(ARG(0) + 11) = (uint8_t)ARG(3);
    *B(ARG(0) + 193) = 2;
    ARG(3) = 0x17;
    *B(ARG(1) + 127) = 0x17;
    ARG(1) = 0x1B;
    *B(ARG(0) + 573) = 0x1B;
    *B(ARG(0) + 777) = 1;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0xB; f_088616EC(c);
    frame_out_tails455(c);
}

SFA_FUNC(0895CCB0, steps_1_0_7_6_owner_15) { steps_1_0_7_6_owner_15_at(c, 0x0895CD18u); }

SFA_FUNC(0898F10C, steps_1_0_7_6_owner_15_b) { steps_1_0_7_6_owner_15_at(c, 0x0898F174u); }



void f_088616EC(Cpu *c);

static void frame_out_tails456(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter): steps 1, 0, 7, 6, +236 = 2, +696 and +127 cleared, +235 = 1, +194 = 2, facing (+11) from
 * +697, its owner's (+92) +127 = 0x15, +573 = 0x19, +777 = 1, then 0x088616EC (fighter, 0x28) (0x20
 * frame). (A copy of 0x0895CCB0.) */
SFA_FUNC(08994A1C, steps_1_0_7_6_owner_15_c) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 92);
    ARG(2) = 1;
    *B(ARG(0) + 4) = 1;
    ARG(2) = 7;
    *B(ARG(0) + 5) = 0;
    ARG(3) = 6;
    *B(ARG(0) + 6) = 7;
    ARG(2) = 2;
    *B(ARG(0) + 7) = 6;
    *B(ARG(0) + 236) = 2;
    ARG(3) = 1;
    *B(ARG(0) + 696) = 0;
    *B(ARG(0) + 235) = 1;
    c->r[8] = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 194) = 2;
    *B(ARG(0) + 127) = 0;
    *B(ARG(0) + 11) = (uint8_t)c->r[8];
    ARG(2) = 0x15;
    *B(ARG(1) + 127) = 0x15;
    ARG(1) = 0x19;
    *B(ARG(0) + 573) = 0x19;
    *B(ARG(0) + 777) = 1;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x28; f_088616EC(c);
    frame_out_tails456(c);
}

/* (fighter): steps 1, 0, 7, 0, +236 = 3, +235 = 1, +127 and +696 cleared, facing (+11) from +697, +573
 * = 0x1E, +193 = 2, its owner's (+92) +127 = 0x18, +777 = 1, then 0x088616EC (fighter, 0x22) (0x20
 * frame). */
SFA_FUNC(089A6030, steps_1_0_7_0_owner_18_b) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 92);
    ARG(2) = 1;
    *B(ARG(0) + 4) = 1;
    ARG(2) = 7;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 7;
    ARG(2) = 3;
    *B(ARG(0) + 7) = 0;
    ARG(3) = 1;
    *B(ARG(0) + 236) = 3;
    *B(ARG(0) + 235) = 1;
    ARG(2) = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 127) = 0;
    *B(ARG(0) + 696) = 0;
    c->r[8] = 0x1E;
    *B(ARG(0) + 11) = (uint8_t)ARG(2);
    ARG(2) = 2;
    *B(ARG(0) + 573) = 0x1E;
    *B(ARG(0) + 193) = 2;
    ARG(2) = 0x18;
    *B(ARG(1) + 127) = 0x18;
    *B(ARG(0) + 777) = 1;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x22; f_088616EC(c);
    frame_out_tails456(c);
}



void f_0882196C(Cpu *c);
void f_08822EAC(Cpu *c);
void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08863A50(Cpu *c);
void f_0886BF84(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886DB94(Cpu *c);
void f_0886DBE8(Cpu *c);
void f_0886DDCC(Cpu *c);

static void frame_out_tails457(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails457(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails457(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): its side's bit (1 << +337) set in the byte at 0x092E1233 when bit 7 of its +75 is set;
 * when its +77 is set, +77 cleared and a new hidden object 0x08822EAC (0x73, k) it owns; then
 * 0x08861848 (0x20 frame). Two copies. */
static void mark_side_spawn_73_at(Cpu *c, uint32_t k, const uint32_t *b) {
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
        ARG(0) = 0x73;
        c->r[5] = k; c->r[31] = b[0]; f_08822EAC(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            *B(ARG(0) + 1) = 0;
            *W(ARG(0) + 88) = c->r[16];
        }
    }
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_08861848(c);
    frame_s0_out_tails457(c);
}

/* (fighter): v0 = whether 0x0886BF84 says so; when it does, steps 1, 0, 7, 0, +236 = n, +235 = 1,
 * facing (+11) from +697 and fn (s0, s1 kept, 0x20 frame). Two copies. */
static void if_bf84_steps_v0_at(Cpu *c, uint32_t n, void (*fn)(Cpu *), uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f_0886BF84(c);
    int yes = c->r[2] != 0;
    ARG(0) = 1;
    if (!yes) { c->r[2] = 0; tail_s0_s1_tails457(c); return; }
    *B(c->r[16] + 4) = 1;
    ARG(0) = 7;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 7;
    *B(c->r[16] + 7) = 0;
    *B(c->r[16] + 236) = (uint8_t)n;
    c->r[17] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = b2; fn(c);
    c->r[2] = c->r[17];
    tail_s0_s1_tails457(c);
}

/* (obj): step (+4) one up, +24 from its owner's (+88), +3 the owner's +338, +12 = 1, +13 = 0x15 + its
 * +78, +14 cleared, x (+18) the half-word for the owner's +337 in a table (0x10 more when its +78 is
 * set) and y (+22) 0xD2. Two copies. */
static void picture_by_owner_side_at(Cpu *c, uint32_t table) {
    c->r[5] = *B(ARG(0) + 4);
    c->r[6] = *W(ARG(0) + 88);
    c->r[5] += 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    c->r[5] = *H(c->r[6] + 24);
    c->r[7] = (uint32_t)S8(ARG(0) + 78);
    *H(ARG(0) + 24) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S8(c->r[6] + 338);
    c->r[8] = 1;
    *B(ARG(0) + 3) = (uint8_t)c->r[5];
    *B(ARG(0) + 12) = 1;
    c->r[5] = c->r[7] + 0x15;
    *B(ARG(0) + 13) = (uint8_t)c->r[5];
    *B(ARG(0) + 14) = 0;
    c->r[5] = (uint32_t)S8(c->r[6] + 337);
    c->r[6] = table;
    c->r[5] += c->r[5];
    c->r[5] += c->r[6];
    c->r[5] = (uint32_t)S16(c->r[5]);
    if (c->r[7] != 0) c->r[5] += 0x10;
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = 0xD2;
    *H(ARG(0) + 22) = 0xD2;
}

/* (fighter): step 3, +192 = 2, +235 = 1, 0x08863A50, 0x0886CA2C (fighter, +194) and 0x08861674
 * (fighter, +194 + 0x18 when its +78 is set or 0x12, 3 more when its +193 is set) (0x20 frame). */
SFA_FUNC(08953204, step_3_192_3a50_ca2c_1674) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 3;
    c->r[5] = 2;
    *B(c->r[16] + 7) = 3;
    ARG(0) = 1;
    *B(c->r[16] + 192) = 2;
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = 0x12;
    if (c->r[5] != 0) ARG(0) = 0x18;
    c->r[6] = (uint32_t)S8(c->r[16] + 193);
    c->r[5] = ARG(0);
    if (c->r[6] != 0) c->r[5] = ARG(0) + 3;
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + c->r[6]) & 0xFFFF; f_08861674(c);
    frame_s0_out_tails457(c);
}

SFA_FUNC(08956A60, mark_side_spawn_73_6) {
    static const uint32_t b[2] = { 0x08956AB4u, 0x08956AD0u };
    mark_side_spawn_73_at(c, 6, b);
}

SFA_FUNC(08956CA8, mark_side_spawn_73_8) {
    static const uint32_t b[2] = { 0x08956CFCu, 0x08956D18u };
    mark_side_spawn_73_at(c, 8, b);
}

SFA_FUNC(089588A0, if_bf84_steps_db94_v0) { if_bf84_steps_v0_at(c, 0, f_0886DB94, 0x089588B8u, 0x089588F0u); }

SFA_FUNC(08958920, if_bf84_steps_dbe8_v0) { if_bf84_steps_v0_at(c, 1, f_0886DBE8, 0x08958938u, 0x08958970u); }

/* (obj): step (+4) one up, its picture and place from its owner's (+88) (+14, +24, facing +11, x +18,
 * y +22), +12 cleared, +86 the owner's +337, +164 the owner's, then 0x0882196C (obj, the +16 word of
 * the owner's +988 record) (0x20 frame). */
SFA_FUNC(0895B6C0, copy_owner_picture_196c) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 4);
    ARG(2) = *W(ARG(0) + 88);
    ARG(1) += 1;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    ARG(1) = *B(ARG(2) + 14);
    *B(ARG(0) + 14) = (uint8_t)ARG(1);
    ARG(1) = *H(ARG(2) + 24);
    *B(ARG(0) + 12) = 0;
    *H(ARG(0) + 24) = (uint16_t)ARG(1);
    ARG(1) = *B(ARG(2) + 11);
    *B(ARG(0) + 11) = (uint8_t)ARG(1);
    ARG(1) = (uint32_t)S16(ARG(2) + 18);
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)S16(ARG(2) + 22);
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)S8(ARG(2) + 337);
    *H(ARG(0) + 86) = (uint16_t)ARG(1);
    ARG(1) = *W(ARG(2) + 164);
    ARG(2) += 0x3D8;
    *W(ARG(0) + 164) = ARG(1);
    ARG(1) = *W(ARG(2) + 4);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(1) + 16); f_0882196C(c);
    frame_out_tails457(c);
}

SFA_FUNC(0895B8E4, picture_by_owner_side) { picture_by_owner_side_at(c, 0x08A84470u); }

/* (fighter): its count at +82 one down; once below zero, step 3, +237 cleared, +573 the byte at
 * 0x08AA2B48 for 3 (when +81 is set) or for its +194 and 0x088616EC (fighter, 0x46 + +194); else
 * 0x08861848 (0x20 frame). */
SFA_FUNC(089AC3EC, count_82_573_16ec_46) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if ((int32_t)ARG(1) >= 0) { f_08861848(c); frame_out_tails457(c); return; }
    ARG(1) = 3;
    *B(ARG(0) + 7) = 3;
    *B(ARG(0) + 237) = 0;
    ARG(3) = (uint32_t)S8(ARG(0) + 81);
    ARG(2) = 3;
    ARG(1) = (uint32_t)S8(ARG(0) + 194);
    if (ARG(3) == 0) ARG(2) = ARG(1);
    ARG(3) = 0x08AA2B48u;
    ARG(2) += ARG(3);
    ARG(2) = (uint32_t)S8(ARG(2));
    ARG(1) += 0x46;
    *B(ARG(0) + 573) = (uint8_t)ARG(2);
    ARG(1) &= 0xFFFF; f_088616EC(c);
    frame_out_tails457(c);
}

/* (fighter): 0x08861848; when its +77 is set, +7 one up, +77 cleared, it turns round (+11 flipped), y
 * (+22) 0x27 less and x (+18) 0x11 forward its new way; then 0x0886DDCC (0x20 frame). (A copy of
 * 0x088FB060.) */
SFA_FUNC(089AE3E8, f61848_if_77_turn_step_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 22);
        c->r[5] ^= 1;
        *B(c->r[16] + 77) = 0;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        ARG(0) -= 0x27;
        c->r[5] = *B(c->r[16] + 11);
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        ARG(0) += c->r[5] != 0 ? 0xFFFFFFEFu : 0x11u;
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
    }
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails457(c);
}



void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886C6EC(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886D2EC(Cpu *c);
void f_089439DC(Cpu *c);

static void frame_out_tails458(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails458(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails458(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): steps 1, 0, 7, 0, +194 = 2, +127 and +696 cleared, +262 = 1, +573 = 0x1A, +777 = 1,
 * 0x089439DC (fighter, 3), its owner's (+92) +127 = 0x16 and 0x088616EC (fighter, 0x2E) (0x20 frame). */
SFA_FUNC(089438C8, steps_1_0_7_0_39dc_owner_16) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 4) = 1;
    ARG(0) = 7;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 7;
    ARG(0) = 2;
    *B(c->r[16] + 7) = 0;
    *B(c->r[16] + 194) = 2;
    *B(c->r[16] + 127) = 0;
    ARG(0) = 1;
    *B(c->r[16] + 696) = 0;
    c->r[5] = 0x1A;
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 573) = 0x1A;
    *B(c->r[16] + 777) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 3; f_089439DC(c);
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = 0x16;
    *B(ARG(0) + 127) = 0x16;
    ARG(0) = c->r[16]; c->r[5] = 0x2E; f_088616EC(c);
    frame_s0_out_tails458(c);
}

/* (fighter): v0 = 1 when its +386 is clear, its +366 is at least 48 and 0x0886C6EC says so; then steps
 * 1, 0, 8, 0, +236 = 3, facing (+11) from +697 and 0x0886D2EC (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089535D8, by_386_366_if_c6ec_steps_d2ec) {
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
            ARG(0) = c->r[16]; f_0886C6EC(c);
            int yes = c->r[2] != 0;
            ARG(0) = 1;
            if (yes) {
                *B(c->r[16] + 4) = 1;
                ARG(0) = 8;
                *B(c->r[16] + 5) = 0;
                *B(c->r[16] + 6) = 8;
                *B(c->r[16] + 7) = 0;
                ARG(0) = 3;
                c->r[5] = (uint32_t)S8(c->r[16] + 697);
                *B(c->r[16] + 236) = 3;
                c->r[17] = 1;
                *B(c->r[16] + 11) = (uint8_t)c->r[5];
                ARG(0) = c->r[16]; f_0886D2EC(c);
            }
        }
    }
    c->r[2] = c->r[17];
    tail_s0_s1_tails458(c);
}

/* (fighter): while its +82 is clear and it is falling (+100 below zero), +82 = 1, +127 = 10, +100 = 0,
 * +108 = -0x6000 and, when its owner's (+92) steps are 1, 1, the owner's +100 0x30000 more, then
 * 0x08861848; while +82 is set, 0x08861848 alone; while rising, nothing (0x20 frame). */
SFA_FUNC(08954694, first_fall_owner_boost) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(2) = *W(ARG(0) + 100);
        int rising = (int32_t)ARG(2) >= 0;
        ARG(1) += 1;
        if (rising) { frame_out_tails458(c); return; }
        ARG(2) = 0xA;
        *H(ARG(0) + 82) = (uint16_t)ARG(1);
        *B(ARG(0) + 127) = 0xA;
        *W(ARG(0) + 100) = 0;
        ARG(1) = 0xFFFFA000u;
        ARG(2) = *W(ARG(0) + 92);
        *W(ARG(0) + 108) = 0xFFFFA000u;
        ARG(1) = ARG(2);
        ARG(2) = *B(ARG(1) + 4);
        ARG(3) = *B(ARG(1) + 5);
        ARG(2) <<= 8;
        ARG(2) |= ARG(3);
        ARG(3) = 0x101;
        if (ARG(2) == 0x101) {
            ARG(2) = *W(ARG(1) + 100);
            ARG(3) = 0x30000;
            ARG(2) += 0x30000;
            *W(ARG(1) + 100) = ARG(2);
        }
    }
    f_08861848(c);
    frame_out_tails458(c);
}

/* (fighter): its count at +822 one down (once below zero, +7 one up and it restarts at 0x28); x (+16)
 * 0x4000 on its way (+11), y (+20) 0x10000 more, then 0x08861848 (0x20 frame). (A copy of
 * 0x0890B0F8.) */
SFA_FUNC(08954D34, count_822_drift_b) {
    c->r[29] -= 0x20;
    ARG(1) = ARG(0) + 0x334;
    ARG(2) = (uint32_t)S8(ARG(1) + 2) - 1;
    ARG(3) = ARG(2) << 24;
    *B(ARG(1) + 2) = (uint8_t)ARG(2);
    ARG(2) = (uint32_t)((int32_t)ARG(3) >> 24);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(2) < 0) {
        ARG(2) = *B(ARG(0) + 7) + 1u;
        ARG(3) = 0x28;
        *B(ARG(0) + 7) = (uint8_t)ARG(2);
        *B(ARG(1) + 2) = 0x28;
    }
    ARG(2) = *B(ARG(0) + 11);
    ARG(1) = *W(ARG(0) + 16);
    ARG(1) += ARG(2) != 0 ? 0x4000 : 0xFFFFC000u;
    *W(ARG(0) + 16) = ARG(1);
    ARG(1) = *W(ARG(0) + 20);
    ARG(2) = 0x10000;
    ARG(1) += 0x10000;
    *W(ARG(0) + 20) = ARG(1); f_08861848(c);
    frame_out_tails458(c);
}

/* (fighter): at step 0, +7 = 1, +262 = 1, facing (+11) from +697, 0x0886CA2C (fighter, 1), 0x08837098
 * and 0x088616EC (fighter, 0x36); at step 1, 0x0886469C when bit 7 of its +75 is set, else 0x08861848
 * (0x20 frame). */
SFA_FUNC(089561DC, start_ca2c_7098_16ec_36_or_by_75) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    int later = c->r[5] != 0;
    ARG(0) = 1;
    if (later) {
        if (c->r[5] == 1) {
            ARG(0) = (uint32_t)S8(c->r[16] + 75);
            if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; f_0886469C(c); }
            else { ARG(0) = c->r[16]; f_08861848(c); }
        }
        frame_s0_out_tails458(c);
        return;
    }
    c->r[5] += 1;
    c->r[6] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[6];
    ARG(0) = c->r[16]; c->r[5] = 1; f_0886CA2C(c);
    ARG(0) = c->r[16]; f_08837098(c);
    ARG(0) = c->r[16]; c->r[5] = 0x36; f_088616EC(c);
    frame_s0_out_tails458(c);
}



void f_08821368(Cpu *c);
void f_08822EAC(Cpu *c);
void f_08837098(Cpu *c);
void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886D468(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0887684C(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887D144(Cpu *c);

static void frame_out_tails459(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails459(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails459(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): when bit 7 of its +75 is set, steps 1, 0, 0, 0, +1 = 1 and 0x0886163C (fighter, 0); else
 * when its +77 is set, +77 cleared and a new object 0x08822EAC (0x73, 4) with +1 cleared and the
 * fighter as its owner (+88), then 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(08952C68, by_75_reset_or_spawn_73) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = 1;
        *B(c->r[16] + 4) = 1;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 0;
        *B(c->r[16] + 7) = 0;
        *B(c->r[16] + 1) = 1;
        ARG(0) = c->r[16];
        c->r[5] = 0; f_0886163C(c);
        frame_s0_out_tails459(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = 0x73;
        c->r[5] = 4; f_08822EAC(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            *B(ARG(0) + 1) = 0;
            *W(ARG(0) + 88) = c->r[16];
        }
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails459(c);
}

/* (fighter): +7 one up, +262 = 1, 0x0886CA2C (fighter, 8), 0x08837098, its speeds set (+96 0x40000,
 * +100 0x28000, +104 0, +108 -0xA000), +235 and +73 = 1 and 0x088616EC (fighter, 0x11) (s0, s1 kept,
 * 0x20 frame). */
SFA_FUNC(0895550C, start_ca2c_8_7098_leap_16ec_11) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[17];
    ARG(0) += 1;
    c->r[17] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 262) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 8; f_0886CA2C(c);
    ARG(0) = c->r[16]; f_08837098(c);
    *W(c->r[16] + 96) = 0x40000;
    *W(c->r[16] + 100) = 0x28000;
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0xFFFF6000u;
    *W(c->r[16] + 108) = 0xFFFF6000u;
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 73) = 1;
    ARG(0) = c->r[16];
    c->r[5] = 0x11; f_088616EC(c);
    tail_s0_s1_tails459(c);
}

/* (fighter): +7 one up, +696 and +260 cleared, +543 = 2, +83 = 12, 0x0887D144, 0x0886D468, 0x088370D8,
 * +100 (half) = (1 + +194) << 8 and 0x088616EC (fighter, 0x25 + +194) (s0 kept, 0x20 frame). */
SFA_FUNC(08959A90, start_d144_d468_70d8_16ec_25) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[5] = 2;
    *B(c->r[16] + 696) = 0;
    *B(c->r[16] + 543) = 2;
    ARG(0) = c->r[16] + 0x52;
    *B(c->r[16] + 260) = 0;
    c->r[5] = 0xC;
    ARG(0) += 1;
    *B(ARG(0)) = 0xC;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0887D144(c);
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194) + 1;
    c->r[5] = c->r[16] + 0x64;
    ARG(0) <<= 8;
    *H(c->r[5]) = (uint16_t)ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x25) & 0xFFFF; f_088616EC(c);
    frame_s0_out_tails459(c);
}

/* (obj): while its owner (+88) is at step 8 (+6), it sits on the owner (x +18, y +22), +0 = 1 (2 when
 * the byte at the owner's script +296 +10 is clear) and 0x0887684C (obj, that byte); else +4 one up
 * (0x20 frame). */
SFA_FUNC(0895A8C8, follow_owner_684c_by_script) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 88);
    ARG(3) = *B(ARG(1) + 6);
    ARG(2) = 8;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(3) != ARG(2)) {
        ARG(1) = *B(ARG(0) + 4) + 1u;
        *B(ARG(0) + 4) = (uint8_t)ARG(1);
        frame_out_tails459(c);
        return;
    }
    ARG(2) = (uint32_t)S16(ARG(1) + 18);
    *H(ARG(0) + 18) = (uint16_t)ARG(2);
    ARG(2) = (uint32_t)S16(ARG(1) + 22);
    *H(ARG(0) + 22) = (uint16_t)ARG(2);
    ARG(2) = *W(ARG(1) + 296);
    ARG(2) = *B(ARG(2) + 10);
    ARG(2) = ARG(2) != 0 ? 1 : 2;
    *B(ARG(0)) = (uint8_t)ARG(2);
    ARG(1) = *W(ARG(1) + 296);
    ARG(1) = *B(ARG(1) + 10);
    f_0887684C(c);
    frame_out_tails459(c);
}

/* (fighter): y (+20) by +100 and +100 by +108; once it is down to its floor (+132), 0x0887C614, +73,
 * +262, +235 cleared, y (+22) the floor and 0x0886469C; before that 0x08861848 while its +77 is clear
 * (s0 kept, 0x20 frame). */
SFA_FUNC(089AB670, fall_land_c614_469c) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 20);
    c->r[6] = *W(ARG(0) + 100);
    c->r[7] = *W(ARG(0) + 108);
    c->r[5] += c->r[6];
    *W(ARG(0) + 20) = c->r[5];
    c->r[5] = c->r[6] + c->r[7];
    c->r[6] = (uint32_t)S16(ARG(0) + 132);
    c->r[7] = (uint32_t)S16(ARG(0) + 22);
    *W(ARG(0) + 100) = c->r[5];
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[7];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08861848(c); }
        frame_s0_out_tails459(c);
        return;
    }
    ARG(0) = c->r[16]; f_0887C614(c);
    *B(c->r[16] + 73) = 0;
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    *B(c->r[16] + 262) = 0;
    *B(c->r[16] + 235) = 0;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[16]; f_0886469C(c);
    frame_s0_out_tails459(c);
}

/* (owner, obj): the obj takes the owner's +122, +121, +80, +14, +11, +12, +13, +38, x (+16) and y
 * (+20), +346 its +194, +347, +255 and +112 cleared and the owner as its own (+88); the owner's +228 the
 * obj and its +536 one up (leaf). */
SFA_FUNC(089AB8F4, link_obj_to_owner_228) {
    ARG(2) = (uint32_t)S8(ARG(0) + 122);
    *B(ARG(1) + 122) = (uint8_t)ARG(2);
    ARG(2) = (uint32_t)S8(ARG(0) + 121);
    *B(ARG(1) + 121) = (uint8_t)ARG(2);
    ARG(2) = (uint32_t)S8(ARG(0) + 194);
    *B(ARG(1) + 346) = (uint8_t)ARG(2);
    ARG(2) = (uint32_t)S8(ARG(0) + 80);
    *B(ARG(1) + 347) = 0;
    *B(ARG(1) + 80) = (uint8_t)ARG(2);
    *B(ARG(1) + 255) = 0;
    ARG(2) = *B(ARG(0) + 14);
    *B(ARG(1) + 14) = (uint8_t)ARG(2);
    ARG(2) = *B(ARG(0) + 11);
    *B(ARG(1) + 11) = (uint8_t)ARG(2);
    ARG(2) = (uint32_t)S8(ARG(0) + 12);
    *B(ARG(1) + 12) = (uint8_t)ARG(2);
    ARG(2) = *B(ARG(0) + 13);
    *B(ARG(1) + 13) = (uint8_t)ARG(2);
    ARG(2) = (uint32_t)S16(ARG(0) + 38);
    *H(ARG(1) + 38) = (uint16_t)ARG(2);
    ARG(2) = *W(ARG(0) + 16);
    *W(ARG(1) + 16) = ARG(2);
    ARG(2) = *W(ARG(0) + 20);
    *H(ARG(1) + 112) = 0;
    *W(ARG(1) + 20) = ARG(2);
    *W(ARG(1) + 88) = ARG(0);
    ARG(2) = *B(ARG(0) + 536);
    *W(ARG(0) + 228) = ARG(1);
    ARG(1) = ARG(2) + 1;
    *B(ARG(0) + 536) = (uint8_t)ARG(1);
}

/* (fighter): y (+20) by +100 and +100 by +108; once it is down to its floor (+132), step 6, y (+22) the
 * floor, +235 and +73 cleared, 0x0887C614 and 0x08861848; before that 0x08861848 only while its +77 is
 * clear (s0 kept, 0x20 frame). The same as 0x088F4670. */
SFA_FUNC(089AC8E4, fall_land_c614_c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 20);
    c->r[5] = *W(c->r[16] + 100);
    c->r[6] = *W(c->r[16] + 108);
    ARG(0) += c->r[5];
    *W(c->r[16] + 20) = ARG(0);
    c->r[5] += c->r[6];
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[6] = (uint32_t)S16(c->r[16] + 22);
    *W(c->r[16] + 100) = c->r[5];
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[6];
    *W(c->r[29] + 20) = c->r[31];
    int above = c->r[5] != 0;
    c->r[5] = 6;
    if (above) {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08861848(c); }
        frame_s0_out_tails459(c);
        return;
    }
    *B(c->r[16] + 7) = 6;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *B(c->r[16] + 235) = 0;
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16]; f_0887C614(c);
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails459(c);
}

/* (fighter): 0x08861848; then when its +77 is set, +7 one up, its owner's (+92) +698 = 1, 0x0886B144
 * (fighter, 0x5F), its speeds set (+96 0x28000, +104 0, +100 0x70000, +108 -0x5400) and in the air
 * (+73 = 1); then 0x0886DDCC (s0, s1 kept, 0x20 frame). The same as 0x088FB264. */
SFA_FUNC(089AE5EC, f1848_if_77_b144_5f_leap_ddcc_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = *W(c->r[16] + 92);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[17] = 1;
        *B(c->r[5] + 698) = 1;
        ARG(0) = c->r[16];
        c->r[5] = 0x5F; f_0886B144(c);
        ARG(0) = 0x28000;
        *W(c->r[16] + 96) = 0x28000;
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0x70000;
        c->r[5] = 0xFFFFAC00u;
        *W(c->r[16] + 100) = 0x70000;
        *W(c->r[16] + 108) = 0xFFFFAC00u;
        *B(c->r[16] + 73) = (uint8_t)c->r[17];
    }
    ARG(0) = c->r[16]; f_0886DDCC(c);
    tail_s0_s1_tails459(c);
}

/* (fighter): +6 one up, +82 = 0x3C, +692 picked from 0x08AA2CC0 by 0x08821368 & 0xF when it is clear,
 * then 0x0886163C (fighter, the byte for +692 at 0x08AA2CD0) (s0 kept, 0x20 frame). */
SFA_FUNC(089AEFF4, pick_692_by_2cc0_163c_by_2cd0) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 6) + 1u;
    *B(ARG(0) + 6) = (uint8_t)c->r[5];
    c->r[6] = 0x3C;
    c->r[5] = (uint32_t)S8(ARG(0) + 692);
    *H(ARG(0) + 82) = 0x3C;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        f_08821368(c);
        c->r[5] = 0x08AA2CC0u;
        ARG(0) = (c->r[2] & 0xF) + c->r[5];
        ARG(0) = (uint32_t)S8(ARG(0));
        *B(c->r[16] + 692) = (uint8_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 692) + 0x08AA2CD0u;
    c->r[5] = (uint32_t)S8(ARG(0));
    ARG(0) = c->r[16];
    c->r[5] &= 0xFFFF; f_0886163C(c);
    frame_s0_out_tails459(c);
}



void f_088370D8(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886BF84(Cpu *c);
void f_0886C8BC(Cpu *c);
void f_0886D468(Cpu *c);
void f_0886DB94(Cpu *c);
void f_0886DBE8(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887D144(Cpu *c);

static void frame_out_tails460(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails460(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails460(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): v0 = 1 when its +386 is not below zero and check (fighter) says so; then steps 1, 0, 7, 0,
 * +236 = kind, +235 = 1, facing (+11) from +697 and then (fighter); else v0 = 0 (s0, s1 kept, 0x20
 * frame). Three copies. */
static void try_start_7_at(Cpu *c, void (*check)(Cpu *), uint32_t kind, void (*then)(Cpu *),
                           const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) { c->r[2] = 0; tail_s0_s1_tails460(c); return; }
    ARG(0) = c->r[16]; c->r[31] = b[0]; check(c);
    int no = c->r[2] == 0;
    ARG(0) = 1;
    if (no) { c->r[2] = 0; tail_s0_s1_tails460(c); return; }
    *B(c->r[16] + 4) = 1;
    ARG(0) = 7;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 7;
    ARG(0) = kind;
    *B(c->r[16] + 7) = 0;
    *B(c->r[16] + 236) = (uint8_t)kind;
    c->r[17] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = b[1]; then(c);
    c->r[2] = c->r[17];
    tail_s0_s1_tails460(c);
}

/* (fighter): steps 1, 0, 7, 0, +236 = 9, facing (+11) from +697, +235 = 1, +696 and +127 cleared, +573
 * = 0x1E, its owner's (+92) +127 = 0x1A, 0x088616EC (fighter, 0x16) and +777 = 1 (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(0893D69C, start_16ec_16_777) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 4) = 1;
    ARG(0) = 7;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 7;
    *B(c->r[16] + 7) = 0;
    ARG(0) = 9;
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 236) = 9;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 696) = 0;
    *B(c->r[16] + 127) = 0;
    ARG(0) = 0x1E;
    c->r[5] = *W(c->r[16] + 92);
    *B(c->r[16] + 573) = 0x1E;
    ARG(0) = 0x1A;
    *B(c->r[5] + 127) = 0x1A;
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0x16; f_088616EC(c);
    *B(c->r[16] + 777) = 1;
    tail_s0_s1_tails460(c);
}

/* (fighter): step 1, +82 = 4, 0x0886D468, 0x088370D8, 0x0887D144, its four speeds (+96, +104, +100,
 * +108) from the 16-byte record for its +194 at 0x08A7E8B8 and 0x088616EC (fighter, 0x19 + +194) (s0
 * kept, 0x20 frame). */
SFA_FUNC(089514B0, start_d468_speeds_by_194_16ec_19_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    c->r[5] = 4;
    *B(c->r[16] + 7) = 1;
    *H(c->r[16] + 82) = 4;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    ARG(0) = c->r[16]; f_0887D144(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = ARG(0) << 4;
    c->r[5] = c->r[6] + 0x08A7E8B8u;
    c->r[6] = *W(c->r[5]);
    *W(c->r[16] + 96) = c->r[6];
    c->r[6] = *W(c->r[5] + 4);
    *W(c->r[16] + 104) = c->r[6];
    c->r[6] = *W(c->r[5] + 8);
    *W(c->r[16] + 100) = c->r[6];
    c->r[6] = *W(c->r[5] + 12);
    ARG(0) += 0x19;
    c->r[5] = ARG(0) & 0xFFFF;
    *W(c->r[16] + 108) = c->r[6];
    ARG(0) = c->r[16]; f_088616EC(c);
    frame_s0_out_tails460(c);
}

SFA_FUNC(089589A0, try_start_7_bf84_2_db94) {
    static const uint32_t b[2] = { 0x089589C4u, 0x08958A00u };
    try_start_7_at(c, f_0886BF84, 2, f_0886DB94, b);
}

SFA_FUNC(08958A30, try_start_7_bf84_3_dbe8) {
    static const uint32_t b[2] = { 0x08958A54u, 0x08958A90u };
    try_start_7_at(c, f_0886BF84, 3, f_0886DBE8, b);
}

SFA_FUNC(08958AC0, try_start_7_c8bc_4_db94) {
    static const uint32_t b[2] = { 0x08958AE4u, 0x08958B20u };
    try_start_7_at(c, f_0886C8BC, 4, f_0886DB94, b);
}

/* (fighter, kind): +0x3E0 = kind; v0 = 1 when 0x0886BF84 says so, with steps 1, 0, 7, 0, +236 = 5, +194
 * the kind, facing (+11) from +697 and +235 = 1; else v0 = 0 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08958B50, try_start_7_bf84_5_kind) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = c->r[16] + 0x3D8;
    *W(c->r[29] + 24) = c->r[31];
    *B(c->r[17] + 8) = (uint8_t)c->r[5]; f_0886BF84(c);
    int no = c->r[2] == 0;
    ARG(0) = 1;
    if (no) { c->r[2] = 0; tail_s0_s1_tails460(c); return; }
    *B(c->r[16] + 4) = 1;
    ARG(0) = 7;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 7;
    ARG(0) = 5;
    *B(c->r[16] + 7) = 0;
    *B(c->r[16] + 236) = 5;
    ARG(0) = (uint32_t)S8(c->r[17] + 8);
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 194) = (uint8_t)ARG(0);
    c->r[2] = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = 1;
    tail_s0_s1_tails460(c);
}

/* (fighter): steps 1, 0, 7, 0, +236 = 10, +696 and +127 cleared, +235 = 1, facing (+11) from +697, its
 * owner's (+92) +127 = 0x16, +573 = 0x1A, 0x088616EC (fighter, 0x31) and +777 = 1 (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(0896CA44, start_16ec_31_777) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 4) = 1;
    ARG(0) = 7;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 7;
    ARG(0) = 0xA;
    *B(c->r[16] + 7) = 0;
    *B(c->r[16] + 236) = 0xA;
    *B(c->r[16] + 696) = 0;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 127) = 0;
    c->r[5] = *W(c->r[16] + 92);
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    ARG(0) = 0x16;
    *B(c->r[5] + 127) = 0x16;
    ARG(0) = 0x1A;
    *B(c->r[16] + 573) = 0x1A;
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0x31; f_088616EC(c);
    *B(c->r[16] + 777) = 1;
    tail_s0_s1_tails460(c);
}

/* (fighter): y (+20) by +100 and +100 by +108; while it is above its floor (+132), x (+16) by +96 its
 * way (+11) and +96 by +104, step 3 once +96 runs below zero; then 0x08861848 (0x20 frame). */
SFA_FUNC(089AB5E8, fall_drift_until_96_step_3) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 20);
    ARG(2) = *W(ARG(0) + 100);
    ARG(3) = *W(ARG(0) + 108);
    ARG(1) += ARG(2);
    *W(ARG(0) + 20) = ARG(1);
    ARG(1) = ARG(2) + ARG(3);
    ARG(2) = (uint32_t)S16(ARG(0) + 132);
    ARG(3) = (uint32_t)S16(ARG(0) + 22);
    *W(ARG(0) + 100) = ARG(1);
    ARG(1) = (int32_t)ARG(2) < (int32_t)ARG(3);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) {
        ARG(1) = *B(ARG(0) + 11);
        ARG(2) = *W(ARG(0) + 96);
        ARG(1) = ARG(1) != 0 ? ARG(2) : 0 - ARG(2);
        ARG(3) = *W(ARG(0) + 16);
        c->r[8] = *W(ARG(0) + 104);
        ARG(1) = ARG(3) + ARG(1);
        *W(ARG(0) + 16) = ARG(1);
        ARG(1) = ARG(2) + c->r[8];
        *W(ARG(0) + 96) = ARG(1);
        if ((int32_t)ARG(1) < 0) {
            ARG(1) = 3;
            *B(ARG(0) + 7) = 3;
        }
    }
    f_08861848(c);
    frame_out_tails460(c);
}

/* (fighter): when its +77 is set, +7 one up, +73 cleared and 0x0887C614; else x (+16) by +96 its way
 * (+11; +96 and +104 cleared first once +96 is below zero) and +96 by +104; then 0x08861848 (s0 kept,
 * 0x20 frame). */
SFA_FUNC(089505D4, by_77_c614_or_slide_slow) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; f_0887C614(c);
    } else {
        ARG(0) = *W(c->r[16] + 96);
        if ((int32_t)ARG(0) < 0) {
            *W(c->r[16] + 104) = 0;
            *W(c->r[16] + 96) = 0;
        }
        c->r[5] = *B(c->r[16] + 11);
        if (c->r[5] == 0) ARG(0) = 0 - ARG(0);
        c->r[5] = *W(c->r[16] + 16);
        c->r[6] = *W(c->r[16] + 96);
        ARG(0) = c->r[5] + ARG(0);
        c->r[5] = *W(c->r[16] + 104);
        *W(c->r[16] + 16) = ARG(0);
        ARG(0) = c->r[6] + c->r[5];
        *W(c->r[16] + 96) = ARG(0);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails460(c);
}



void f_08821424(Cpu *c);
void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886A66C(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886C6EC(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0887684C(Cpu *c);
void f_088768F0(Cpu *c);
void f_08876998(Cpu *c);
void f_0887DF88(Cpu *c);
void f_0887FD2C(Cpu *c);

static void frame_out_tails461(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails461(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): its count at +0x336 one down; once it runs below zero +7 one up, +100 = -0x100000, +104 and
 * +96 cleared and 0x088616EC (fighter, 0xB); until then x (+16) 0x4000 its way (+11), y (+20) up by
 * 0x4000 and 0x08861848 (0x20 frame). The same as 0x0890B174. */
SFA_FUNC(08954DB0, count_336_drift_or_16ec_b_2) {
    c->r[29] -= 0x20;
    ARG(1) = ARG(0) + 0x334;
    ARG(2) = (uint32_t)S8(ARG(1) + 2) - 1;
    ARG(3) = ARG(2) << 24;
    *B(ARG(1) + 2) = (uint8_t)ARG(2);
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 24);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = *B(ARG(0) + 7);
        ARG(2) = 0xFFF00000u;
        ARG(1) += 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        *W(ARG(0) + 100) = 0xFFF00000u;
        *W(ARG(0) + 104) = 0;
        *W(ARG(0) + 96) = 0;
        ARG(1) = 0xB; f_088616EC(c);
        frame_out_tails461(c);
        return;
    }
    ARG(2) = *B(ARG(0) + 11);
    ARG(1) = *W(ARG(0) + 16);
    ARG(1) += ARG(2) != 0 ? 0x4000u : 0xFFFFC000u;
    *W(ARG(0) + 16) = ARG(1);
    ARG(2) = *W(ARG(0) + 20) + 0x4000;
    *W(ARG(0) + 20) = ARG(2); f_08861848(c);
    frame_out_tails461(c);
}

/* (obj): +4 one up, +9 = 1, +14 and +24 its owner's (+88), +12 cleared, placed 0x30 ahead of the owner
 * (x +18, its way +11) on the owner's floor (+132), +100 cleared, +108 = 0x3000, +86 = 5 and 0x0887DF88
 * (obj, 0x15) (0x20 frame). */
SFA_FUNC(0895B184, ahead_of_owner_df88_15) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 4);
    ARG(2) = *W(ARG(0) + 88);
    ARG(1) += 1;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    ARG(1) = 1;
    *B(ARG(0) + 9) = 1;
    ARG(1) = *B(ARG(2) + 14);
    *B(ARG(0) + 14) = (uint8_t)ARG(1);
    ARG(1) = *H(ARG(2) + 24);
    *B(ARG(0) + 12) = 0;
    *H(ARG(0) + 24) = (uint16_t)ARG(1);
    ARG(3) = *B(ARG(2) + 11);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = (uint32_t)S16(ARG(2) + 18);
    ARG(1) += ARG(3) != 0 ? 0xFFFFFFD0u : 0x30u;
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    ARG(2) = (uint32_t)S16(ARG(2) + 132);
    *H(ARG(0) + 22) = (uint16_t)ARG(2);
    ARG(1) = 0x3000;
    *W(ARG(0) + 100) = 0;
    ARG(2) = 5;
    *W(ARG(0) + 108) = 0x3000;
    *H(ARG(0) + 86) = 5;
    ARG(1) = 0x15; f_0887DF88(c);
    frame_out_tails461(c);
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
    c->r[5] = 9; f_0886CA2C(c);
    ARG(0) = c->r[16]; f_08837098(c);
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
    ARG(0) = c->r[16]; f_088616EC(c);
    frame_s0_out_tails461(c);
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
    c->r[5] = 6; f_0886CA2C(c);
    ARG(0) = c->r[16]; f_08837098(c);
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
    ARG(0) = c->r[16]; f_088616EC(c);
    frame_s0_out_tails461(c);
}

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
        c->r[6] = 0x58; f_0887FD2C(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails461(c);
}

/* (fighter): at step 0, +262 and +7 = 1, +254 one down unless its +80 is set, +235 = 1, +696 cleared and
 * 0x088616EC (fighter, 2); later 0x0886469C once bit 7 of its +75 is set, else when its +77 is set +77
 * cleared and the byte at 0x092E124B = 0x18, and 0x08861848 (0x20 frame). The same as 0x088FA348. */
SFA_FUNC(089AD6DC, start_16ec_2_or_469c_or_1848_b) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    int later = ARG(1) != 0;
    ARG(1) = 1;
    if (!later) {
        *B(ARG(0) + 262) = 1;
        ARG(2) = (uint32_t)S8(ARG(0) + 80);
        *B(ARG(0) + 7) = 1;
        if (ARG(2) == 0) {
            ARG(2) = (uint32_t)S8(ARG(0) + 254) - 1;
            *B(ARG(0) + 254) = (uint8_t)ARG(2);
        }
        *B(ARG(0) + 235) = 1;
        *B(ARG(0) + 696) = 0;
        ARG(1) = 2; f_088616EC(c);
        frame_out_tails461(c);
        return;
    }
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    if ((int32_t)ARG(1) < 0) { f_0886469C(c); frame_out_tails461(c); return; }
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    ARG(2) = 0x092E0000u;
    if (ARG(1) != 0) {
        *B(ARG(0) + 77) = 0;
        ARG(1) = 0x18;
        ARG(2) += 0x1228;
        *B(ARG(2) + 35) = 0x18;
    }
    f_08861848(c);
    frame_out_tails461(c);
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
        ARG(0) = c->r[16]; f_0887684C(c);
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
        ARG(0) = c->r[16]; f_088768F0(c);
    }
    ARG(0) = c->r[16]; f_08821424(c);
    frame_s0_out_tails461(c);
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
    if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails461(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 0x20000;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[16] + 96) = 0x18000;
    *W(c->r[16] + 100) = 0x8A000;
    ARG(0) = 0xFFFFA000u;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 108) = 0xFFFFA000u;
    ARG(0) = c->r[16]; c->r[5] = 0x45; f_0886B68C(c);
    ARG(0) = c->r[16]; c->r[5] = 0xA; f_088616EC(c);
    frame_s0_out_tails461(c);
}

/* (fighter): when 0x0886A66C (fighter, 0x4B) says so, +7 one up, +96 = 0xA0000, +104 = -0xE000, +0x339
 * the byte for its +194 at 0x08A83214 and 0x088616EC (fighter, 0x13); else step 6 and 0x088616EC
 * (fighter, 0x17 + +194) (s0 kept, 0x20 frame). */
SFA_FUNC(08955810, a66c_dash_by_194_or_16ec_17) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0x4B; f_0886A66C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    if (c->r[2] == 0) {
        c->r[5] = 6;
        ARG(0) += 0x17;
        *B(c->r[16] + 7) = 6;
        c->r[5] = ARG(0) & 0xFFFF;
        ARG(0) = c->r[16]; f_088616EC(c);
        frame_s0_out_tails461(c);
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
    c->r[5] = 0x13; f_088616EC(c);
    frame_s0_out_tails461(c);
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
            ARG(0) = c->r[16]; f_0886C6EC(c);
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
                frame_s0_out_tails461(c);
                return;
            }
        }
    }
    c->r[2] = 0;
    frame_s0_out_tails461(c);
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
    ARG(0) = c->r[16]; f_08876998(c);
    *B(c->r[16] + 73) = 0;
    *H(c->r[16] + 112) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0; f_0887684C(c);
    frame_s0_out_tails461(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886C6EC(Cpu *c);
void f_0886D2EC(Cpu *c);
void f_0886DDCC(Cpu *c);

static void frame_s0_out_tails462(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails462(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): v0 = 1 when its +386 is clear, its +366 has reached 48, its +536 is clear and 0x0886C6EC
 * says so; then steps 1, 0, 8, 0, +235 = 1, +236 = 5, facing (+11) from +697 and 0x0886D2EC; else v0 = 0
 * (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089AAFCC, try_start_8_c6ec_by_366_536) {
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
            ARG(0) = *B(c->r[16] + 536);
            if (ARG(0) == 0) {
                ARG(0) = c->r[16]; f_0886C6EC(c);
                int no = c->r[2] == 0;
                ARG(0) = 1;
                if (!no) {
                    *B(c->r[16] + 4) = 1;
                    ARG(0) = 8;
                    *B(c->r[16] + 5) = 0;
                    *B(c->r[16] + 6) = 8;
                    ARG(0) = 1;
                    *B(c->r[16] + 7) = 0;
                    *B(c->r[16] + 235) = 1;
                    c->r[5] = 5;
                    ARG(0) = (uint32_t)S8(c->r[16] + 697);
                    *B(c->r[16] + 236) = 5;
                    *B(c->r[16] + 11) = (uint8_t)ARG(0);
                    c->r[17] = 1;
                    ARG(0) = c->r[16]; f_0886D2EC(c);
                }
            }
        }
    }
    c->r[2] = c->r[17];
    tail_s0_s1_tails462(c);
}

/* (fighter): 0x08861848; then unless its +77 is set, y (+20) by +100, x (+16) by +96 and +100 by +108,
 * and once it is down to its floor (+132) +73 cleared, +7 one up, y (+22) the floor and 0x088616EC
 * (fighter, 0x30); then 0x0886DDCC (s0 kept, 0x20 frame). The same as 0x088FACEC. */
SFA_FUNC(089AE080, f1848_arc_land_16ec_30_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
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
            c->r[5] = 0x30; f_088616EC(c);
        }
    }
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails462(c);
}

/* (fighter): v0 = 1 when its +386 is not 1, its +366 has reached 48 and 0x0886C6EC says so; then steps
 * 1, 0, 8, 0, +236 and +235 = 1, facing (+11) from +697, +194 = 2 and 0x0886D2EC; else v0 = 0 (s0..s2
 * kept, 0x20 frame). */
SFA_FUNC(089534C8, try_start_8_c6ec_236_1) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = 0;
    c->r[17] = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 28) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != c->r[17]) {
        ARG(0) = (uint32_t)S16(c->r[16] + 366);
        ARG(0) = (int32_t)ARG(0) < 48;
        if (ARG(0) == 0) {
            ARG(0) = c->r[16]; f_0886C6EC(c);
            int no = c->r[2] == 0;
            ARG(0) = 1;
            if (!no) {
                *B(c->r[16] + 4) = 1;
                ARG(0) = 8;
                *B(c->r[16] + 5) = 0;
                *B(c->r[16] + 6) = 8;
                *B(c->r[16] + 7) = 0;
                ARG(0) = (uint32_t)S8(c->r[16] + 697);
                *B(c->r[16] + 236) = 1;
                *B(c->r[16] + 235) = 1;
                c->r[5] = 2;
                *B(c->r[16] + 11) = (uint8_t)ARG(0);
                c->r[18] = c->r[17];
                *B(c->r[16] + 194) = 2;
                ARG(0) = c->r[16]; f_0886D2EC(c);
            }
        }
    }
    c->r[2] = c->r[18];
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}



void f_08821424(Cpu *c);
void f_088219B0(Cpu *c);
void f_08822EAC(Cpu *c);
void f_088231C8(Cpu *c);
void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886BF84(Cpu *c);
void f_0886C2B4(Cpu *c);
void f_0886C6EC(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886D2EC(Cpu *c);
void f_0886DBE8(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0887C408(Cpu *c);
void f_0887DF88(Cpu *c);

static void frame_out_tails463(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails463(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails463(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): +543 = 2; once +96 is below zero, step 4; until then (in the air, +73 = 1, y +20 by +100
 * and +100 by +108 while its +77 is clear) x (+16) by +96 its way (+11) and +96 by +104; then 0x08861848
 * (0x20 frame). As 0x088F459C. */
static void drift_until_96_step_4_at(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 96);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 543) = 2;
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = 4;
        *B(ARG(0) + 7) = 4;
    } else {
        c->r[7] = (uint32_t)S8(ARG(0) + 77);
        c->r[6] = *W(ARG(0) + 16);
        if (c->r[7] == 0) {
            c->r[7] = *W(ARG(0) + 20);
            c->r[8] = 1;
            c->r[9] = *W(ARG(0) + 100);
            *B(ARG(0) + 73) = 1;
            c->r[8] = *W(ARG(0) + 108);
            c->r[7] += c->r[9];
            *W(ARG(0) + 20) = c->r[7];
            c->r[7] = c->r[9] + c->r[8];
            *W(ARG(0) + 100) = c->r[7];
        }
        c->r[7] = *B(ARG(0) + 11);
        c->r[6] = c->r[7] == 0 ? c->r[6] - c->r[5] : c->r[6] + c->r[5];
        *W(ARG(0) + 16) = c->r[6];
        c->r[6] = *W(ARG(0) + 104);
        c->r[5] += c->r[6];
        *W(ARG(0) + 96) = c->r[5];
    }
    c->r[31] = back; f_08861848(c);
    frame_out_tails463(c);
}

/* (fighter): x (+16) by +96, y (+20) by +100 and +100 by +108; once +100 runs below zero, +7 one up,
 * +100, +104, +96 cleared, +108 = -0x9000 and 0x088616EC (fighter, 0x3D); until then 0x08861848; then
 * 0x0886DDCC (s0 kept, 0x20 frame). As 0x088FB0E0. */
static void arc_until_100_16ec_3d_ddcc_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = *W(ARG(0) + 20);
    c->r[5] += c->r[6];
    c->r[6] = *W(ARG(0) + 100);
    *W(ARG(0) + 16) = c->r[5];
    c->r[5] = *W(ARG(0) + 108);
    c->r[7] += c->r[6];
    *W(ARG(0) + 20) = c->r[7];
    c->r[5] = c->r[6] + c->r[5];
    *W(ARG(0) + 100) = c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; c->r[31] = b[1]; f_08861848(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        *W(c->r[16] + 100) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 96) = 0;
        ARG(0) = 0xFFFF7000u;
        *W(c->r[16] + 108) = 0xFFFF7000u;
        ARG(0) = c->r[16];
        c->r[5] = 0x3D; c->r[31] = b[0]; f_088616EC(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b[2]; f_0886DDCC(c);
    frame_s0_out_tails463(c);
}

/* (fighter): y (+20) by +100, x (+16) by +96 and +100 by +108; once y (+22) is below its floor (+132),
 * it stands on it, the byte at 0x092E124B = 0x18, step 5 and +96 = 0x60000 (negated when its +11 is
 * set); then 0x08861848 (0x20 frame). As 0x088FBA00. */
static void arc_below_floor_step_5_slide_at(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 20);
    c->r[6] = *W(ARG(0) + 16);
    c->r[7] = *W(ARG(0) + 100);
    c->r[8] = *W(ARG(0) + 96);
    c->r[5] += c->r[7];
    c->r[6] += c->r[8];
    *W(ARG(0) + 20) = c->r[5];
    *W(ARG(0) + 16) = c->r[6];
    c->r[5] = *W(ARG(0) + 108);
    c->r[6] = (uint32_t)S16(ARG(0) + 22);
    c->r[7] += c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 132);
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] = (int32_t)c->r[6] < (int32_t)c->r[5];
    *W(ARG(0) + 100) = c->r[7];
    if (c->r[6] != 0) {
        *H(ARG(0) + 22) = (uint16_t)c->r[5];
        c->r[6] = 0x092E0000u;
        *H(ARG(0) + 20) = 0;
        c->r[5] = 0x18;
        c->r[6] += 0x1228;
        *B(c->r[6] + 35) = 0x18;
        c->r[5] = 5;
        *B(ARG(0) + 7) = 5;
        c->r[5] = 0x60000;
        c->r[6] = *B(ARG(0) + 11);
        *W(ARG(0) + 96) = 0x60000;
        if (c->r[6] != 0) {
            c->r[5] = 0 - *W(ARG(0) + 96);
            *W(ARG(0) + 96) = c->r[5];
        }
    }
    c->r[31] = back; f_08861848(c);
    frame_out_tails463(c);
}

/* (fighter): 0x08861848 until bit 7 of its +75 is set; then 0x0886B144 (fighter, the half for its +194
 * at 0x08A83132), +7 one up, its speeds set (+96 -0x20000, +100 0x44000, +104 0, +108 -0x4800), in the
 * air (+73 = 1) and 0x088616EC (fighter, 0xD) (s0 kept, 0x20 frame). */
SFA_FUNC(089542E4, by_75_b144_by_194_leap_16ec_d) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails463(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0x08A83132u;
    ARG(0) += ARG(0);
    ARG(0) += c->r[5];
    c->r[5] = *H(ARG(0));
    ARG(0) = c->r[16]; f_0886B144(c);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 0xFFFE0000u;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[16] + 96) = 0xFFFE0000u;
    ARG(0) = 0x44000;
    *W(c->r[16] + 100) = 0x44000;
    ARG(0) = 0xFFFFB800u;
    *W(c->r[16] + 104) = 0;
    c->r[5] = 1;
    *W(c->r[16] + 108) = 0xFFFFB800u;
    *B(c->r[16] + 73) = 1;
    ARG(0) = c->r[16];
    c->r[5] = 0xD; f_088616EC(c);
    frame_s0_out_tails463(c);
}

/* (fighter): 0x08861848 until bit 7 of its +75 is set; then its owner's (+92) +568 and +698 = 1,
 * 0x0886B144 (fighter, 0x49), +7 one up, its speeds set (+96 -0x20000, +100 0x44000, +104 0, +108
 * -0x4800), in the air (+73 = 1) and 0x088616EC (fighter, 0xD) (s0, s1 kept, 0x20 frame). The same as
 * 0x0890B634. */
SFA_FUNC(08955270, by_75_owner_b144_49_leap_16ec_d_b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) { ARG(0) = c->r[16]; f_08861848(c); tail_s0_s1_tails463(c); return; }
    ARG(0) = *W(c->r[16] + 92);
    c->r[17] = 1;
    *B(ARG(0) + 568) = 1;
    *B(ARG(0) + 698) = 1;
    ARG(0) = c->r[16];
    c->r[5] = 0x49; f_0886B144(c);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 0xFFFE0000u;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[16] + 96) = 0xFFFE0000u;
    ARG(0) = 0x44000;
    *W(c->r[16] + 100) = 0x44000;
    ARG(0) = 0xFFFFB800u;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 108) = 0xFFFFB800u;
    *B(c->r[16] + 73) = 1;
    ARG(0) = c->r[16];
    c->r[5] = 0xD; f_088616EC(c);
    tail_s0_s1_tails463(c);
}

/* (fighter): bit +337 set in the byte at 0x092E1233 when bit 7 of its +75 is set; a pending +77 cleared
 * with new objects 0x08822EAC (0x73, 0) and (0x73, 1) owned by it (+88, +1 cleared); then 0x08861848 (s0
 * kept, 0x20 frame). */
SFA_FUNC(08956AE0, by_75_mark_if_77_spawn_73_pair) {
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
        ARG(0) = 0x73;
        c->r[5] = 0; f_08822EAC(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            *B(ARG(0) + 1) = 0;
            *W(ARG(0) + 88) = c->r[16];
            ARG(0) = 0x73;
            c->r[5] = 1; f_08822EAC(c);
            ARG(0) = c->r[2];
            if (ARG(0) != 0) {
                *B(ARG(0) + 1) = 0;
                *W(ARG(0) + 88) = c->r[16];
            }
        }
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails463(c);
}

/* (fighter): +7 one up, +123 and +10 cleared, +260 the byte for its +194 at 0x08A842D4, 0x0887C408
 * (fighter, +337, 0x208 + +194), 0x0886CA2C (fighter, 2), 0x08837098, +262 = 1, +83 = 0x18 and
 * 0x088616EC (fighter, 0x17 + +194) (s0 kept, 0x20 frame). */
SFA_FUNC(08959440, start_260_by_194_c408_ca2c_16ec_17) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 0x08A80000u;
    *B(c->r[16] + 123) = 0;
    ARG(0) += 0x42D4;
    *B(c->r[16] + 10) = 0;
    ARG(0) = c->r[6] + ARG(0);
    ARG(0) = (uint32_t)S8(ARG(0));
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    *B(c->r[16] + 260) = (uint8_t)ARG(0);
    c->r[6] += 0x208;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0887C408(c);
    ARG(0) = c->r[16]; c->r[5] = 2; f_0886CA2C(c);
    ARG(0) = c->r[16]; f_08837098(c);
    ARG(0) = 1;
    *B(c->r[16] + 262) = 1;
    ARG(0) = c->r[16] + 0x53;
    c->r[5] = 0x18;
    *B(ARG(0)) = 0x18;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x17) & 0xFFFF; f_088616EC(c);
    frame_s0_out_tails463(c);
}

/* (fighter): v0 = 1 when 0x0886C2B4 (in the air, +73 set; +236 = 3) or 0x0886BF84 (on the ground; +236 =
 * 2 and facing (+11) from +697) says so; then steps 1, 0, 7, 0, +235 = 1 and 0x0886DBE8 (s0, s1 kept,
 * 0x20 frame). */
SFA_FUNC(089AB068, try_start_7_by_air_dbe8) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 73);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; f_0886C2B4(c);
        int no = c->r[2] == 0;
        ARG(0) = 3;
        if (!no) {
            c->r[17] = 1;
            *B(c->r[16] + 236) = 3;
        }
    } else {
        ARG(0) = c->r[16]; f_0886BF84(c);
        int no = c->r[2] == 0;
        ARG(0) = 2;
        if (!no) {
            c->r[5] = (uint32_t)S8(c->r[16] + 697);
            *B(c->r[16] + 236) = 2;
            c->r[17] = 1;
            *B(c->r[16] + 11) = (uint8_t)c->r[5];
        }
    }
    int none = c->r[17] == 0;
    ARG(0) = 1;
    if (!none) {
        *B(c->r[16] + 4) = 1;
        ARG(0) = 7;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 7;
        ARG(0) = 1;
        *B(c->r[16] + 7) = 0;
        *B(c->r[16] + 235) = 1;
        ARG(0) = c->r[16]; f_0886DBE8(c);
    }
    c->r[2] = c->r[17];
    tail_s0_s1_tails463(c);
}

SFA_FUNC(089AC810, drift_until_96_step_4_c) { drift_until_96_step_4_at(c, 0x089AC894u); }

SFA_FUNC(089AE468, arc_until_100_16ec_3d_ddcc_b) {
    static const uint32_t b[3] = { 0x089AE4D8u, 0x089AE4E8u, 0x089AE4F0u };
    arc_until_100_16ec_3d_ddcc_at(c, b);
}

SFA_FUNC(089AEE1C, arc_below_floor_step_5_slide_b) { arc_below_floor_step_5_slide_at(c, 0x089AEEA4u); }

/* (owner, obj): the obj takes the owner's +122, +121, +80, +14, +11, +12, +13, +38, x (+16) and y (+20),
 * +346 its +194, +347, +255 and +112 cleared and the owner as its own (+88); the owner's +228 the obj and
 * its +536 one up; then the obj's +260 = 10 and +311, +312 = 2 (leaf). */
SFA_FUNC(08951110, link_obj_to_owner_228_260) {
    ARG(2) = (uint32_t)S8(ARG(0) + 122);
    *B(ARG(1) + 122) = (uint8_t)ARG(2);
    ARG(2) = (uint32_t)S8(ARG(0) + 121);
    *B(ARG(1) + 121) = (uint8_t)ARG(2);
    ARG(2) = (uint32_t)S8(ARG(0) + 194);
    *B(ARG(1) + 346) = (uint8_t)ARG(2);
    ARG(2) = (uint32_t)S8(ARG(0) + 80);
    *B(ARG(1) + 347) = 0;
    *B(ARG(1) + 80) = (uint8_t)ARG(2);
    *B(ARG(1) + 255) = 0;
    ARG(2) = *B(ARG(0) + 14);
    *B(ARG(1) + 14) = (uint8_t)ARG(2);
    ARG(2) = *B(ARG(0) + 11);
    *B(ARG(1) + 11) = (uint8_t)ARG(2);
    ARG(2) = (uint32_t)S8(ARG(0) + 12);
    *B(ARG(1) + 12) = (uint8_t)ARG(2);
    ARG(2) = *B(ARG(0) + 13);
    *B(ARG(1) + 13) = (uint8_t)ARG(2);
    ARG(2) = (uint32_t)S16(ARG(0) + 38);
    *H(ARG(1) + 38) = (uint16_t)ARG(2);
    ARG(2) = *W(ARG(0) + 16);
    *W(ARG(1) + 16) = ARG(2);
    ARG(2) = *W(ARG(0) + 20);
    *H(ARG(1) + 112) = 0;
    *W(ARG(1) + 20) = ARG(2);
    *W(ARG(1) + 88) = ARG(0);
    ARG(2) = *B(ARG(0) + 536);
    *W(ARG(0) + 228) = ARG(1);
    ARG(2) += 1;
    *B(ARG(0) + 536) = (uint8_t)ARG(2);

    *B(ARG(1) + 260) = 0xA;
    *B(ARG(1) + 311) = 2;
    *B(ARG(1) + 312) = 2;
}

/* (obj): at step 0, step 1, +13 and +12 cleared, +72 = 1, +100 = 0x40000 and 0x0887DF88 (obj, 0x23); at
 * step 1 y (+20) by +100, step 2 once bit 7 of its +75 is set, 0x088219B0 and 0x08821424; later
 * 0x088231C8 (s0 kept, 0x20 frame). */
SFA_FUNC(08957030, start_df88_23_rise_or_31c8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[31];
    int later = c->r[5] != 0;
    ARG(0) = 1;
    if (!later) {
        c->r[5] += 1;
        *B(c->r[16] + 4) = (uint8_t)c->r[5];
        *B(c->r[16] + 13) = 0;
        *B(c->r[16] + 12) = 0;
        *B(c->r[16] + 72) = 1;
        ARG(0) = 0x40000;
        *W(c->r[16] + 100) = 0x40000;
        ARG(0) = c->r[16];
        c->r[5] = 0x23; f_0887DF88(c);
        frame_s0_out_tails463(c);
        return;
    }
    if (c->r[5] != ARG(0)) { ARG(0) = c->r[16]; f_088231C8(c); frame_s0_out_tails463(c); return; }
    ARG(0) = *W(c->r[16] + 20);
    c->r[6] = *W(c->r[16] + 100);
    c->r[7] = (uint32_t)S8(c->r[16] + 75);
    ARG(0) += c->r[6];
    *W(c->r[16] + 20) = ARG(0);
    if ((int32_t)c->r[7] < 0) {
        ARG(0) = c->r[5] + 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; f_088219B0(c);
    ARG(0) = c->r[16]; f_08821424(c);
    frame_s0_out_tails463(c);
}

/* (fighter): v0 = 1 when its +386 is clear, its +366 has reached 48 and 0x0886C6EC says so; then steps
 * 1, 0, 8, 0, +236 = 9, facing (+11) from +697, +235 = 1 and 0x0886D2EC; else v0 = 0 (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(08958D38, try_start_8_c6ec_236_9) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 366) & 0xFFFF;
        ARG(0) = (int32_t)ARG(0) < 48;
        if (ARG(0) == 0) {
            ARG(0) = c->r[16]; f_0886C6EC(c);
            int no = c->r[2] == 0;
            ARG(0) = 1;
            if (!no) {
                *B(c->r[16] + 4) = 1;
                ARG(0) = 8;
                *B(c->r[16] + 5) = 0;
                *B(c->r[16] + 6) = 8;
                *B(c->r[16] + 7) = 0;
                ARG(0) = 9;
                c->r[5] = (uint32_t)S8(c->r[16] + 697);
                *B(c->r[16] + 236) = 9;
                c->r[17] = 1;
                *B(c->r[16] + 11) = (uint8_t)c->r[5];
                *B(c->r[16] + 235) = 1;
                ARG(0) = c->r[16]; f_0886D2EC(c);
                c->r[2] = c->r[17];
                tail_s0_s1_tails463(c);
                return;
            }
        }
    }
    c->r[2] = 0;
    tail_s0_s1_tails463(c);
}

/* (fighter): x (+16) by +96, y (+20) by +100 and +100 by +108; once +100 runs below zero, step 2, +0x338
 * = 2 * +194 (one more when that is zero) and 0x088616EC (fighter, 0xE + +194); until then 0x08861848
 * (0x20 frame). */
SFA_FUNC(089ABAB0, arc_until_100_338_16ec_e) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 16);
    ARG(2) = *W(ARG(0) + 96);
    ARG(3) = *W(ARG(0) + 20);
    ARG(1) += ARG(2);
    ARG(2) = *W(ARG(0) + 100);
    *W(ARG(0) + 16) = ARG(1);
    ARG(1) = *W(ARG(0) + 108);
    ARG(3) += ARG(2);
    *W(ARG(0) + 20) = ARG(3);
    ARG(1) = ARG(2) + ARG(1);
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 100) = ARG(1);
    if ((int32_t)ARG(1) >= 0) { f_08861848(c); frame_out_tails463(c); return; }
    ARG(1) = (uint32_t)S8(ARG(0) + 194);
    ARG(2) = 2;
    *B(ARG(0) + 7) = 2;
    ARG(2) = ARG(1) << 1;
    ARG(1) = ARG(0) + 0x334;
    ARG(3) = ARG(2) << 24;
    *B(ARG(1) + 4) = (uint8_t)ARG(2);
    ARG(2) = (uint32_t)((int32_t)ARG(3) >> 24);
    if (ARG(2) == 0) {
        ARG(2) = (uint32_t)S8(ARG(1) + 4) + 1;
        *B(ARG(1) + 4) = (uint8_t)ARG(2);
    }
    ARG(1) = (uint32_t)S8(ARG(0) + 194);
    ARG(1) = (ARG(1) + 0xE) & 0xFFFF; f_088616EC(c);
    frame_out_tails463(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886C2B4(Cpu *c);
void f_0886C7E4(Cpu *c);
void f_0886C9F0(Cpu *c);
void f_0886DD68(Cpu *c);

static void frame_s0_out_tails464(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): v0 = 1 when its +634 is clear and either (on the ground) 0x0886C9F0 and 0x0886C7E4 say so
 * (facing (+11) from +697) or (in the air, with +251 clear) 0x0886C2B4 does; then steps 1, 0, 8, 0,
 * +236 = 0xC and 0x0886DD68; else v0 = 0 (s0 kept, 0x20 frame). */
SFA_FUNC(0894FD28, try_start_8_c9f0_c7e4_or_c2b4) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 634);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    int ok = 0;
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 73);
        if (ARG(0) != 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 251);
            if (ARG(0) == 0) {
                ARG(0) = c->r[16]; f_0886C2B4(c);
                ok = c->r[2] != 0;
                ARG(0) = 1;
            }
        } else {
            ARG(0) = c->r[16]; f_0886C9F0(c);
            if (c->r[2] != 0) {
                ARG(0) = c->r[16]; f_0886C7E4(c);
                if (c->r[2] != 0) {
                    ARG(0) = (uint32_t)S8(c->r[16] + 697);
                    *B(c->r[16] + 11) = (uint8_t)ARG(0);
                    ARG(0) = 1;
                    ok = 1;
                }
            }
        }
    }
    if (!ok) { c->r[2] = 0; frame_s0_out_tails464(c); return; }
    *B(c->r[16] + 4) = 1;
    ARG(0) = 8;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 8;
    ARG(0) = 0xC;
    *B(c->r[16] + 7) = 0;
    *B(c->r[16] + 236) = 0xC;
    ARG(0) = c->r[16]; f_0886DD68(c);
    c->r[2] = 1;
    frame_s0_out_tails464(c);
}

/* (fighter): 0x08861848 until bit 7 of its +75 is set; then +7 one up, its owner's (+92) +698 = 1,
 * 0x0886B144 (fighter, 0x4C), the owner's +541 cleared, its speeds set (+96 -0x20000, +100 0x44000, +104
 * 0, +108 -0x4800), in the air (+73 = 1) and 0x088616EC (fighter, 0xD) (s0..s2 kept, 0x20 frame). */
SFA_FUNC(089558A4, by_75_owner_698_b144_4c_leap_16ec_d) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; f_08861848(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[17] = *W(c->r[16] + 92);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[18] = 1;
        *B(c->r[17] + 698) = 1;
        ARG(0) = c->r[16];
        c->r[5] = 0x4C; f_0886B144(c);
        *B(c->r[17] + 541) = 0;
        *W(c->r[16] + 96) = 0xFFFE0000u;
        ARG(0) = 0x44000;
        *W(c->r[16] + 100) = 0x44000;
        ARG(0) = 0xFFFFB800u;
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 108) = 0xFFFFB800u;
        *B(c->r[16] + 73) = (uint8_t)c->r[18];
        ARG(0) = c->r[16];
        c->r[5] = 0xD; f_088616EC(c);
    }
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (obj): 0x08861848; when its +77 is set, +7 = 3, y (+22) 0x28 up, +77 cleared and +82 = 0xA; then x
 * (+16) by +96 its way (+11), +96 by +104, y (+20) by +100 and +100 by +108 (s0 kept, 0x20 frame). */
SFA_FUNC(089AD928, after_1848_by_77_rise_then_move) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_08861848(c);
    c->r[6] = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = *W(c->r[16] + 16);
    ARG(0) = *W(c->r[16] + 96);
    if (c->r[6] != 0) {
        c->r[6] = (uint32_t)S16(c->r[16] + 22);
        c->r[7] = 3;
        *B(c->r[16] + 7) = 3;
        c->r[6] += 0x28;
        *H(c->r[16] + 22) = (uint16_t)c->r[6];
        c->r[6] = 0xA;
        *B(c->r[16] + 77) = 0;
        *H(c->r[16] + 82) = 0xA;
    }
    c->r[6] = *B(c->r[16] + 11);
    if (c->r[6] != 0) {
        c->r[5] += ARG(0);
    } else {
        c->r[6] = 0 - ARG(0);
        c->r[5] += c->r[6];
    }
    c->r[6] = *W(c->r[16] + 104);
    c->r[7] = *W(c->r[16] + 20);
    *W(c->r[16] + 16) = c->r[5];
    ARG(0) += c->r[6];
    c->r[5] = *W(c->r[16] + 100);
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = *W(c->r[16] + 108);
    c->r[6] = c->r[7] + c->r[5];
    *W(c->r[16] + 20) = c->r[6];
    ARG(0) = c->r[5] + ARG(0);
    *W(c->r[16] + 100) = ARG(0);
    frame_s0_out_tails464(c);
}



void f_0882196C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886A530(Cpu *c);
void f_0886E294(Cpu *c);
void f_0887FD2C(Cpu *c);

static void frame_out_tails465(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails465(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails465(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): +7 = 3 and 0x088616EC (fighter, 0x37) when any of the bytes +7, +13, +14 at 0x092E1228 is
 * set, or bit 7 of its +75 is set with its +373 set or bit 15 of +362 clear; with +75 and +362's bit 15
 * set (+373 clear), +7 one up, +110 = 1 and 0x088616EC (fighter, 0x33); until bit 7 of +75 is set
 * 0x08861848 (0x20 frame). Two copies. */
static void by_round_flags_75_16ec_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[5] + 13);
    c->r[7] = (uint32_t)S8(c->r[5] + 7);
    c->r[5] = (uint32_t)S8(c->r[5] + 14);
    c->r[6] |= c->r[7];
    c->r[5] = c->r[6] | c->r[5];
    c->r[5] = (uint32_t)((int32_t)(c->r[5] << 24) >> 24);
    *W(c->r[29] + 16) = c->r[31];
    int end = c->r[5] != 0;
    c->r[5] = 3;
    if (!end) {
        c->r[5] = (uint32_t)S8(ARG(0) + 75);
        if ((int32_t)c->r[5] >= 0) { c->r[31] = b[1]; f_08861848(c); frame_out_tails465(c); return; }
        c->r[5] = (uint32_t)S8(ARG(0) + 373);
        end = c->r[5] != 0;
        c->r[5] = 3;
        if (!end) {
            c->r[5] = *H(ARG(0) + 362) & 0x8000;
            end = c->r[5] == 0;
            c->r[5] = 3;
        }
        if (!end) {
            c->r[5] = *B(ARG(0) + 7) + 1u;
            c->r[6] = 1;
            *B(ARG(0) + 7) = (uint8_t)c->r[5];
            c->r[5] = ARG(0) + 0x6C;
            *H(c->r[5] + 2) = 1;
            c->r[5] = 0x33; c->r[31] = b[0]; f_088616EC(c);
            frame_out_tails465(c);
            return;
        }
    }
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x37; c->r[31] = b[2]; f_088616EC(c);
    frame_out_tails465(c);
}

/* (obj, timer): from a count (+2) of 32 on, +1 = 1 and 0x0882196C (obj, the script for the count's
 * level (0 below 121, then 241, 481, 961, 1441, 1921, 2401, 2881, 3361, else 9) in its owner's (+88)
 * +0x3D8 list) (0x20 frame). Two copies. */
static void by_count_level_196c_at(Cpu *c, uint32_t ra) {
    static const uint16_t lim[9] = { 121, 241, 481, 961, 1441, 1921, 2401, 2881, 3361 };
    c->r[29] -= 0x20;
    c->r[5] += 2;
    c->r[6] = *H(c->r[5]);
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] = (int32_t)c->r[6] < 32;
    int early = c->r[6] != 0;
    c->r[6] = 1;
    if (!early) {
        *B(ARG(0) + 1) = 1;
        c->r[6] = *H(c->r[5]);
        uint32_t lvl = 9;
        for (uint32_t k = 0; k < 9; k++) {
            c->r[7] = (int32_t)c->r[6] < lim[k];
            if (c->r[7] != 0) { lvl = k; break; }
        }
        c->r[5] = lvl << 2;
        c->r[6] = *W(*W(ARG(0) + 88) + 0x3D8);
        c->r[5] = c->r[6] + c->r[5];
        c->r[5] = *W(c->r[5]); c->r[31] = ra; f_0882196C(c);
    }
    frame_out_tails465(c);
}

/* (fighter): while +96 is set x (+16) by it its way (+11) and +96 down by +104 to no lower than 0; when
 * its +77 is set, +77 cleared, +96 its +100 and +104 its +108; then once bit 7 of +75 is set 0x0886A530
 * and 0x0886469C, else 0x08861848 (s0 kept, 0x20 frame). Two copies. */
static void slide_slow_reload_a530_469c_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 96);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[5];
    if (ARG(0) != 0) {
        c->r[6] = *B(c->r[16] + 11);
        if (c->r[6] == 0) ARG(0) = 0 - c->r[5];
        c->r[6] = *W(c->r[16] + 16);
        c->r[7] = *W(c->r[16] + 104);
        ARG(0) = c->r[6] + ARG(0);
        *W(c->r[16] + 16) = ARG(0);
        ARG(0) = c->r[5] - c->r[7];
        *W(c->r[16] + 96) = ARG(0);
        if ((int32_t)ARG(0) < 0) *W(c->r[16] + 96) = 0;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *W(c->r[16] + 100);
        *B(c->r[16] + 77) = 0;
        c->r[5] = *W(c->r[16] + 108);
        *W(c->r[16] + 96) = ARG(0);
        *W(c->r[16] + 104) = c->r[5];
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = c->r[16]; c->r[31] = b[0]; f_0886A530(c);
        ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = b[2]; f_08861848(c);
    }
    frame_s0_out_tails465(c);
}

/* (fighter): with its +823 set it counts down (0x0887FD2C (fighter, -0x26, 0x62) at 0x31) and at zero
 * +237 cleared, 0x0886E294 and +573 cleared; with +823 clear, once its +77 is set +7 one up and +823 =
 * 0xA, until then 0x08861848 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08953E14, count_337_fd2c_e294) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = c->r[16] + 0x334;
    ARG(0) = (uint32_t)S8(c->r[17] + 3);
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0x31;
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) {
            ARG(0) = *B(c->r[16] + 7);
            c->r[5] = 0xA;
            ARG(0) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *B(c->r[17] + 3) = 0xA;
        } else {
            ARG(0) = c->r[16]; f_08861848(c);
        }
        tail_s0_s1_tails465(c);
        return;
    }
    int at31 = ARG(0) == c->r[5];
    ARG(0) -= 1;
    if (at31) {
        ARG(0) = c->r[16];
        c->r[5] = 0xFFFFFFDAu;
        c->r[6] = 0x62; f_0887FD2C(c);
        ARG(0) = (uint32_t)S8(c->r[17] + 3) - 1;
    }
    c->r[5] = ARG(0) << 24;
    *B(c->r[17] + 3) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 24);
    if (ARG(0) == 0) {
        *B(c->r[16] + 237) = 0;
        ARG(0) = c->r[16]; f_0886E294(c);
        *B(c->r[16] + 573) = 0;
    }
    tail_s0_s1_tails465(c);
}

SFA_FUNC(0895967C, by_round_flags_75_16ec_37_33) {
    static const uint32_t b[3] = { 0x089596F8u, 0x0895970Cu, 0x08959724u };
    by_round_flags_75_16ec_at(c, b);
}

SFA_FUNC(0895B9B8, by_count_level_196c) { by_count_level_196c_at(c, 0x0895BA68u); }

SFA_FUNC(08951610, slide_slow_reload_a530_469c_b) {
    static const uint32_t b[3] = { 0x08951690u, 0x08951698u, 0x089516A8u };
    slide_slow_reload_a530_469c_at(c, b);
}

/* (fighter): x (+16) by +96 (the other way with +78 clear), +96 by +104, it faces its +697 (+11); with
 * the bit for its +78 set in +238, +653 = -1 and 0x0886469C; else 0x08861848 while +96 is above 0x24000
 * (0x30000 with +193 set), then 0x0886469C (0x20 frame). */
SFA_FUNC(089ACAE0, glide_by_96_until_slow_469c) {
    c->r[29] -= 0x20;
    ARG(3) = (uint32_t)S8(ARG(0) + 78);
    ARG(2) = *W(ARG(0) + 16);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(0) + 96);
    ARG(2) = ARG(3) != 0 ? ARG(2) + ARG(1) : ARG(2) - ARG(1);
    *W(ARG(0) + 16) = ARG(2);
    ARG(2) = *W(ARG(0) + 104);
    c->r[8] = (uint32_t)S8(ARG(0) + 697);
    ARG(1) += ARG(2);
    *W(ARG(0) + 96) = ARG(1);
    ARG(1) = (uint32_t)S8(ARG(0) + 238);
    ARG(2) = 1u << (ARG(3) & 31);
    ARG(1) &= ARG(2);
    *B(ARG(0) + 11) = (uint8_t)c->r[8];
    if (ARG(1) != 0) {
        ARG(1) = 0xFFFFFFFFu;
        *B(ARG(0) + 653) = 0xFF;
    } else {
        ARG(3) = (uint32_t)S8(ARG(0) + 193);
        ARG(2) = 0x24000;
        ARG(1) = *W(ARG(0) + 96);
        if (ARG(3) != 0) ARG(2) = 0x30000;
        ARG(1) = (int32_t)ARG(2) < (int32_t)ARG(1);
        if (ARG(1) != 0) { f_08861848(c); frame_out_tails465(c); return; }
    }
    f_0886469C(c);
    frame_out_tails465(c);
}



void f_08821368(Cpu *c);
void f_08822EAC(Cpu *c);
void f_08828C04(Cpu *c);
void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_0886BF84(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0887CD7C(Cpu *c);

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

static void tail_s0_s1_tails466(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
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

/* (fighter): +7 = 1, +262 = 1, 0x0886CA2C (fighter, +194 + 5), 0x08837098, its speeds the four words
 * for +194 at 0x08A7E7E0 (+96, +104, +100, +108), in the air (+73 = 1) and 0x088616EC (fighter, +194 *
 * 2 + 0x29) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08950528, start_leap_by_194_e7e0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 7) = 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 262) = 1;
    c->r[5] += 5;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; f_0886CA2C(c);
    ARG(0) = c->r[16]; f_08837098(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = ARG(0) << 4;
    c->r[5] = c->r[6] + 0x08A7E7E0u;
    *W(c->r[16] + 96) = *W(c->r[5]);
    *W(c->r[16] + 104) = *W(c->r[5] + 4);
    c->r[6] = *W(c->r[5] + 8);
    c->r[5] += 12;
    *W(c->r[16] + 100) = c->r[6];
    c->r[5] = *W(c->r[5]);
    ARG(0) <<= 1;
    *W(c->r[16] + 108) = c->r[5];
    c->r[5] = ARG(0) + 0x29;
    *B(c->r[16] + 73) = 1;
    c->r[5] &= 0xFFFF;
    ARG(0) = c->r[16]; f_088616EC(c);
    tail_s0_s1_tails466(c);
}

/* The same as 0x089AAA18 with +236 = 7 and +235 = 1 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08953968, try_bf84_step_1_0_7_8c04_c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 251);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 254);
        if (ARG(0) == 0) { c->r[2] = 0; tail_s0_s1_tails466(c); return; }
    }
    ARG(0) = c->r[16]; f_0886BF84(c);
    int go = c->r[2] != 0;
    ARG(0) = 1;
    if (go) {
        *B(c->r[16] + 4) = 1;
        ARG(0) = 7;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 7;
        *B(c->r[16] + 7) = 0;
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 236) = 7;
        ARG(0) = 1;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        *B(c->r[16] + 235) = 1;
        c->r[17] = 1;
        ARG(0) = c->r[16]; f_08828C04(c);
    }
    c->r[2] = c->r[17];
    tail_s0_s1_tails466(c);
}

SFA_FUNC(08956BF0, count_82_flag_spawn_73_pair) {
    static const uint32_t b[3] = { 0x08956C5Cu, 0x08956C7Cu, 0x08956C98u };
    count_82_flag_spawn_pair_at(c, 0x73, b);
}

/* (fighter): when 0x0886A6D4 (fighter, the half for +194 at 0x08A830F0, 0x44 at step +6 = 0x10) answers,
 * +7 two up, on its floor (+132), +235 = 1, 0x0887CD7C at +6 = 8 and 0x088616EC (fighter, 6); else +7
 * one up and 0x088616EC (fighter, 0xE) (s0 kept, 0x20 frame). */
SFA_FUNC(08953F7C, by_a6d4_land_cd7c_16ec_6) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0x08A830F0u;
    ARG(0) = *H(ARG(0) + ARG(0) + c->r[5]);
    c->r[5] = *B(c->r[16] + 6);
    c->r[6] = 0x10;
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] == c->r[6]) ARG(0) = 0x44;
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; f_0886A6D4(c);
    ARG(0) = *B(c->r[16] + 7);
    if (c->r[2] == 0) {
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0xE; f_088616EC(c);
        frame_s0_out_tails466(c);
        return;
    }
    ARG(0) += 2;
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    ARG(0) = 1;
    c->r[5] = *B(c->r[16] + 6);
    *B(c->r[16] + 235) = 1;
    ARG(0) = 8;
    int eight = c->r[5] == ARG(0);
    ARG(0) = c->r[16];
    if (eight) { f_0887CD7C(c); ARG(0) = c->r[16]; }
    c->r[5] = 6; f_088616EC(c);
    frame_s0_out_tails466(c);
}

/* (obj): a new object 0x08822EAC (0x1D, 0) with +1 cleared, its +14, +24, +9, spot (+18, +22) and facing
 * (+11), moved 0x5C plus 0x08821368 & 0xF its way and down by another 0x08821368 & 0xF, +86 = 5 (s0, s1
 * kept, 0x20 frame). */
SFA_FUNC(089570D4, spawn_1d_scatter) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x1D;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0; f_08822EAC(c);
    c->r[17] = c->r[2];
    if (c->r[17] != 0) {
        *B(c->r[17] + 1) = 0;
        *B(c->r[17] + 14) = *B(c->r[16] + 14);
        *H(c->r[17] + 24) = *H(c->r[16] + 24);
        *B(c->r[17] + 9) = *B(c->r[16] + 9);
        *H(c->r[17] + 18) = *H(c->r[16] + 18);
        ARG(0) = (uint32_t)S16(c->r[16] + 22);
        *H(c->r[17] + 22) = (uint16_t)ARG(0); f_08821368(c);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = (c->r[2] & 0xF) + 0x5C;
        *B(c->r[17] + 11) = (uint8_t)c->r[5];
        if (c->r[5] == 0) ARG(0) = 0 - ARG(0);
        c->r[5] = (uint32_t)S16(c->r[17] + 18);
        c->r[16] = (uint32_t)S16(c->r[17] + 22);
        ARG(0) = c->r[5] + ARG(0);
        *H(c->r[17] + 18) = (uint16_t)ARG(0); f_08821368(c);
        ARG(0) = c->r[16] + (c->r[2] & 0xF);
        c->r[5] = 5;
        *H(c->r[17] + 22) = (uint16_t)ARG(0);
        *H(c->r[17] + 86) = 5;
    }
    tail_s0_s1_tails466(c);
}



void f_08821330(Cpu *c);
void f_08837098(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_08864740(Cpu *c);
void f_0886A530(Cpu *c);
void f_0886AE04(Cpu *c);
void f_0886B144(Cpu *c);
void f_0887C614(Cpu *c);

static void frame_s0_out_tails467(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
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
        frame_s0_out_tails467(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = c->r[16]; c->r[31] = b[2]; f_0886A530(c);
        ARG(0) = c->r[16]; c->r[31] = b[3]; f_08864740(c);
        frame_s0_out_tails467(c);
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
    frame_s0_out_tails467(c);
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
    if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; c->r[31] = b[0]; f_08861848(c); frame_s0_out_tails467(c); return; }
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
    frame_s0_out_tails467(c);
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
        frame_s0_out_tails467(c);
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
    frame_s0_out_tails467(c);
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
    frame_s0_out_tails467(c);
}

/* The same as 0x088FB2EC (s0 kept, 0x20 frame). */
SFA_FUNC(089AE674, arc_land_c614_469c_b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails467(c); return; }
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
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails467(c); return; }
    ARG(0) = c->r[16]; f_0887C614(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    *B(c->r[16] + 73) = 0;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[16]; f_0886469C(c);
    frame_s0_out_tails467(c);
}

SFA_FUNC(089AD774, start_slide_16ec_2b_or_a530_b) {
    static const uint32_t b[5] = { 0x089AD7B0u, 0x089AD7D8u, 0x089AD7F4u, 0x089AD7FCu, 0x089AD824u };
    start_slide_16ec_2b_or_a530_at(c, b);
}

SFA_FUNC(08956728, count_82_leap_b144_52_163c_14_b) {
    static const uint32_t b[3] = { 0x0895675Cu, 0x08956780u, 0x089567CCu };
    count_82_leap_b144_52_163c_14_at(c, b);
}

SFA_FUNC(0895A484, by_ae04_face_16ec_2_or_8) {
    static const uint32_t b[4] = { 0x0895A49Cu, 0x0895A538u, 0x0895A4B8u, 0x0895A51Cu };
    by_ae04_face_16ec_2_or_8_at(c, 0x2B, b);
}

SFA_FUNC(089AE72C, after_1848_arc_land_16ec_42_b) {
    static const uint32_t b[2] = { 0x089AE740u, 0x089AE7D0u };
    after_1848_arc_land_16ec_42_at(c, b);
}



void f_08822F54(Cpu *c);
void f_08837098(Cpu *c);
void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08863114(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886C2B4(Cpu *c);
void f_0886C6EC(Cpu *c);
void f_0886C7E4(Cpu *c);
void f_0886C9F0(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886D2EC(Cpu *c);
void f_0886D3E0(Cpu *c);
void f_0886D678(Cpu *c);
void f_0886DD68(Cpu *c);
void f_0886EB48(Cpu *c);

static void frame_s0_out_tails468(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails468(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): at step 0 (+7) +7 = 1, it faces its +697 (+11), +235 = 1, 0x08863114, 0x0886CA2C
 * (fighter, 2) and 0x08861674 (fighter, 0xA); at step 1 with its +77 set +7 = 2 and x (+18) 0x10 its way,
 * then 0x08861848; at step 2 0x0886469C once bit 7 of +75 is set, else 0x08861848 (s0 kept, 0x20
 * frame). Two copies. */
static void steps_ca2c_2_1674_a_nudge_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1;
    if (ARG(0) == 0) {
        ARG(0) += 1;
        c->r[6] = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 11) = (uint8_t)c->r[6];
        *B(c->r[16] + 235) = 1;
        ARG(0) = c->r[16]; c->r[31] = b[0]; f_08863114(c);
        ARG(0) = c->r[16];
        c->r[5] = 2; c->r[31] = b[1]; f_0886CA2C(c);
        ARG(0) = c->r[16];
        c->r[5] = 0xA; c->r[31] = b[2]; f_08861674(c);
        frame_s0_out_tails468(c);
        return;
    }
    int one = ARG(0) == c->r[5];
    c->r[5] = 2;
    if (one) {
        c->r[5] = (uint32_t)S8(c->r[16] + 77);
        int none = c->r[5] == 0;
        ARG(0) += 1;
        if (!none) {
            c->r[5] = *B(c->r[16] + 11);
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)S16(c->r[16] + 18);
            ARG(0) += c->r[5] != 0 ? 0x10u : 0xFFFFFFF0u;
            *H(c->r[16] + 18) = (uint16_t)ARG(0);
        }
        ARG(0) = c->r[16]; c->r[31] = b[3]; f_08861848(c);
    } else if (ARG(0) == c->r[5]) {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = b[4]; f_0886469C(c); }
        else { ARG(0) = c->r[16]; c->r[31] = b[5]; f_08861848(c); }
    }
    frame_s0_out_tails468(c);
}

/* (fighter): after its first step 0x0886D678; at it +7 = 1, it faces its +697 (+11), +235 = 1,
 * 0x08863114, 0x0886CA2C (fighter, +194) and 0x08861674 (fighter, +194 * 2, one more when (with +373 set
 * or +386 not above zero) the half for +194 in the table is below its +508, or (+373 clear, +386 above
 * zero) bit 0 of +290 is clear) (s0 kept, 0x20 frame). Two copies. */
static void first_ca2c_1674_by_508_290_at(Cpu *c, uint32_t table, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    int later = ARG(0) != 0;
    ARG(0) += 1;
    if (later) { ARG(0) = c->r[16]; c->r[31] = b[0]; f_0886D678(c); frame_s0_out_tails468(c); return; }
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = 1;
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = b[2]; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = (uint32_t)S8(c->r[16] + 373);
    ARG(0) = c->r[5] << 1;
    int by290 = 0;
    if (c->r[6] == 0) {
        c->r[6] = (uint32_t)S8(c->r[16] + 386);
        by290 = (int32_t)c->r[6] > 0;
    }
    int more;
    if (by290) {
        c->r[5] = *H(c->r[16] + 290) & 1;
        more = c->r[5] == 0;
    } else {
        c->r[6] = table;
        c->r[5] = *H(c->r[5] + c->r[5] + c->r[6]);
        c->r[6] = (uint32_t)S16(c->r[16] + 508);
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
        more = c->r[5] != 0;
    }
    if (more) ARG(0) += 1;
    c->r[5] = ARG(0) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = b[3]; f_08861674(c);
    frame_s0_out_tails468(c);
}

/* (fighter): at its first step (+7 clear) +262 and +7 = 1, +96 the word for +194 in the table (turned
 * round facing left), 0x0886CA2C (fighter, +194 + 5), 0x08837098 and 0x088616EC (fighter, +194 + 0x30);
 * later 0x0886469C once bit 7 of +75 is set, until then x (+16) by +96 while +77 is set and 0x08861848
 * (s0 kept, 0x20 frame). Two copies. */
static void start_slide_or_469c_at(Cpu *c, uint32_t table, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        c->r[5] = 1;
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        *B(c->r[16] + 262) = 1;
        *B(c->r[16] + 7) = 1;
        c->r[6] = table;
        c->r[5] = *W((ARG(0) << 2) + c->r[6]);
        c->r[6] = *B(c->r[16] + 11);
        *W(c->r[16] + 96) = c->r[5];
        if (c->r[6] == 0) {
            c->r[5] = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = c->r[5];
        }
        c->r[5] = ARG(0) + 5;
        ARG(0) = c->r[16]; c->r[31] = b[0]; f_0886CA2C(c);
        ARG(0) = c->r[16]; c->r[31] = b[1]; f_08837098(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] = (c->r[5] + 0x30) & 0xFFFF; c->r[31] = b[2]; f_088616EC(c);
        frame_s0_out_tails468(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = b[3]; f_0886469C(c); frame_s0_out_tails468(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *W(c->r[16] + 16);
        c->r[5] = *W(c->r[16] + 96);
        ARG(0) += c->r[5];
        *W(c->r[16] + 16) = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = b[4]; f_08861848(c);
    frame_s0_out_tails468(c);
}

/* (fighter): 0 when its +634 is set; on the ground (+73 clear) once 0x0886C9F0 and 0x0886C7E4 both
 * answer, step 1, 0, 8, 0 (+4..+7), +236 = 9, it faces its +697 (+11), 0x0886DD68 and 1; in the air
 * with +251 clear once 0x0886C2B4 answers the same step and 0x0886DD68 but answering 0, as the original
 * does (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08953A14, try_step_1_0_8_dd68_b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 634);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 73);
        if (ARG(0) == 0) {
            ARG(0) = c->r[16]; f_0886C9F0(c);
            if (c->r[2] != 0) {
                ARG(0) = c->r[16]; f_0886C7E4(c);
                int none = c->r[2] == 0;
                ARG(0) = 1;
                if (!none) {
                    *B(c->r[16] + 4) = 1;
                    ARG(0) = 8;
                    *B(c->r[16] + 5) = 0;
                    *B(c->r[16] + 6) = 8;
                    *B(c->r[16] + 7) = 0;
                    ARG(0) = 9;
                    c->r[5] = (uint32_t)S8(c->r[16] + 697);
                    *B(c->r[16] + 236) = 9;
                    c->r[17] = 1;
                    *B(c->r[16] + 11) = (uint8_t)c->r[5];
                    ARG(0) = c->r[16]; f_0886DD68(c);
                }
            }
        } else {
            ARG(0) = (uint32_t)S8(c->r[16] + 251);
            if (ARG(0) == 0) {
                ARG(0) = c->r[16]; f_0886C2B4(c);
                int none = c->r[2] == 0;
                ARG(0) = 1;
                if (!none) {
                    *B(c->r[16] + 4) = 1;
                    ARG(0) = 8;
                    *B(c->r[16] + 5) = 0;
                    *B(c->r[16] + 6) = 8;
                    ARG(0) = 9;
                    *B(c->r[16] + 7) = 0;
                    *B(c->r[16] + 236) = 9;
                    ARG(0) = c->r[16]; f_0886DD68(c);
                }
            }
        }
    }
    c->r[2] = c->r[17];
    tail_s0_s1_tails468(c);
}

/* (fighter): with bit 7 of its +386 set, a +366 (as unsigned) of 48 or more and 0x0886C6EC answering,
 * step 1, 0, 8, 0 (+4..+7), it faces its +697 (+11), +235 = 1 and with bits 7..9 of its +760 set +236 =
 * 0xB and 0x0886D3E0, else +236 = 9 and 0x0886D2EC, and 1; otherwise 0 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08958BD8, try_c6ec_step_1_0_8_by_760) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) { c->r[2] = 0; tail_s0_s1_tails468(c); return; }
    ARG(0) = (uint32_t)S16(c->r[16] + 366) & 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < 48;
    if (ARG(0) != 0) { c->r[2] = 0; tail_s0_s1_tails468(c); return; }
    ARG(0) = c->r[16]; f_0886C6EC(c);
    int none = c->r[2] == 0;
    ARG(0) = 1;
    if (none) { c->r[2] = 0; tail_s0_s1_tails468(c); return; }
    *B(c->r[16] + 4) = 1;
    *B(c->r[16] + 5) = 0;
    ARG(0) = 8;
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 6) = 8;
    *B(c->r[16] + 7) = 0;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    ARG(0) = *H(c->r[16] + 760);
    c->r[17] = 1;
    ARG(0) &= 0x380;
    *B(c->r[16] + 235) = 1;
    if (ARG(0) != 0) {
        ARG(0) = 0xB;
        *B(c->r[16] + 236) = 0xB;
        ARG(0) = c->r[16]; f_0886D3E0(c);
    } else {
        ARG(0) = 9;
        *B(c->r[16] + 236) = 9;
        ARG(0) = c->r[16]; f_0886D2EC(c);
    }
    c->r[2] = c->r[17];
    tail_s0_s1_tails468(c);
}

/* The same as 0x088F8864 with its pairs at 0x08AA2B0C (s0 kept, 0x20 frame). */
SFA_FUNC(089ABC4C, start_push_by_194_2b0c_16ec_12) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 7) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 6; f_0886CA2C(c);
    ARG(0) = c->r[16]; f_08837098(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194) << 3;
    c->r[5] = 0x08AA2B0Cu;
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
    c->r[5] = 0x12; f_088616EC(c);
    frame_s0_out_tails468(c);
}

SFA_FUNC(08952F20, steps_ca2c_2_1674_a_nudge_b) {
    static const uint32_t b[6] = { 0x08952F58u, 0x08952F64u, 0x08952F70u, 0x08952FB8u, 0x08952FECu, 0x08952FDCu };
    steps_ca2c_2_1674_a_nudge_at(c, b);
}

SFA_FUNC(08952D50, first_ca2c_1674_by_508_290_b) {
    static const uint32_t b[4] = { 0x08952E08u, 0x08952D88u, 0x08952D94u, 0x08952DF8u };
    first_ca2c_1674_by_508_290_at(c, 0x08A83032u, b);
}

/* (fighter): +262 and +7 = 1, 0x0886CA2C (fighter, +194 + 7), 0x08837098, x (+18) 0x18 its way, +123
 * cleared, its speeds the four words for +194 at 0x08A7E878 (+96, +104, +100, +108), +82 = +194 + 1 and
 * 0x088616EC (fighter, +194 * 2 + 0x13) (s0 kept, 0x20 frame). */
SFA_FUNC(0895124C, start_leap_by_194_e878) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 7) = 1;
    c->r[5] += 7;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0886CA2C(c);
    ARG(0) = c->r[16]; f_08837098(c);
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = c->r[5] != 0 ? 0x18u : 0xFFFFFFE8u;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = (uint32_t)S16(c->r[16] + 18);
    c->r[7] = c->r[5] << 2;
    ARG(0) = c->r[6] + ARG(0);
    c->r[6] = c->r[7] << 16;
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16) << 2;
    c->r[6] = 0x08A7E878u;
    *B(c->r[16] + 123) = 0;
    ARG(0) += c->r[6];
    *W(c->r[16] + 96) = *W(ARG(0));
    c->r[6] = *W(ARG(0) + 4);
    c->r[7] = c->r[5] + 1;
    *W(c->r[16] + 104) = c->r[6];
    c->r[6] = *W(ARG(0) + 8);
    c->r[5] <<= 1;
    *W(c->r[16] + 100) = c->r[6];
    ARG(0) = *W(ARG(0) + 12);
    c->r[5] += 0x13;
    *W(c->r[16] + 108) = ARG(0);
    *H(c->r[16] + 82) = (uint16_t)c->r[7];
    c->r[5] &= 0xFFFF;
    ARG(0) = c->r[16]; f_088616EC(c);
    frame_s0_out_tails468(c);
}

SFA_FUNC(08950F04, start_slide_e850_or_469c) {
    static const uint32_t b[5] = { 0x08950F64u, 0x08950F6Cu, 0x08950F80u, 0x08950F9Cu, 0x08950FC4u };
    start_slide_or_469c_at(c, 0x08A7E850u, b);
}

/* (fighter): +171 cleared, +12 = -1, the 39 words at 0x08A82F80 copied to its block (+416), 0x0886EB48
 * (fighter, 0x14, 0x08A8301C), +86 its +337, +164 = 1, and a new object 0x08822F54 (6, 0) kept at its +40,
 * owned by it (+88) with its +86 and +164, the fighter taking its facing (+11) (s0 kept, 0x20 frame). */
SFA_FUNC(08952BA8, setup_block_2f80_spawn_6) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 171) = 0;
    ARG(0) = 0xFFFFFFFFu;
    c->r[5] = *W(c->r[16] + 416);
    *B(c->r[16] + 12) = 0xFF;
    ARG(0) = c->r[5];
    c->r[5] = 0x08A82F80u;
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
    c->r[5] = 0x14;
    c->r[6] = 0x08A8301Cu; f_0886EB48(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 337);
    c->r[5] = 1;
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    *W(c->r[16] + 164) = 1;
    ARG(0) = 6;
    c->r[5] = 0; f_08822F54(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) {
        *W(c->r[16] + 40) = ARG(0);
        c->r[5] = *B(ARG(0) + 11);
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        *W(ARG(0) + 88) = c->r[16];
        c->r[5] = *H(c->r[16] + 86);
        *H(ARG(0) + 86) = (uint16_t)c->r[5];
        c->r[5] = *W(c->r[16] + 164);
        *W(ARG(0) + 164) = c->r[5];
    }
    frame_s0_out_tails468(c);
}



void f_08821330(Cpu *c);
void f_08821424(Cpu *c);
void f_0882196C(Cpu *c);
void f_088219B0(Cpu *c);
void f_08861674(Cpu *c);
void f_08861848(Cpu *c);
void f_08863114(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886D678(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887DD30(Cpu *c);

static void frame_out_tails469(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails469(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails469(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (the tail of an object step; a0 its owner, s0 the obj): x (+16) by +96, y (+20) by +100, +96 by +104
 * and +100 by +108, and falling below its floor (+132) it lands on it (+20 cleared): the first time
 * (+134 clear) it bounces at half speed and +134 = 1, the next +4 one up and the owner's +656 cleared;
 * then +82 one down, 0x088219B0 and on even counts 0x08821424; then the caller's s0 and ra back and its
 * 0x20 frame gone. Two copies. */
static void step_tail_bounce_once_1424_at(Cpu *c, const uint32_t *b) {
    c->r[5] = *W(c->r[16] + 16);
    c->r[6] = *W(c->r[16] + 96);
    c->r[7] = *W(c->r[16] + 20);
    c->r[5] += c->r[6];
    c->r[8] = *W(c->r[16] + 100);
    *W(c->r[16] + 16) = c->r[5];
    c->r[5] = *W(c->r[16] + 104);
    c->r[7] += c->r[8];
    c->r[9] = *W(c->r[16] + 108);
    *W(c->r[16] + 20) = c->r[7];
    c->r[5] = c->r[6] + c->r[5];
    *W(c->r[16] + 96) = c->r[5];
    c->r[6] = c->r[8] + c->r[9];
    *W(c->r[16] + 100) = c->r[6];
    if ((int32_t)c->r[6] < 0) {
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        c->r[7] = (uint32_t)S16(c->r[16] + 22);
        c->r[7] = (int32_t)c->r[5] < (int32_t)c->r[7];
        if (c->r[7] == 0) {
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
            c->r[5] = (uint32_t)S8(c->r[16] + 134);
            *H(c->r[16] + 20) = 0;
            if (c->r[5] != 0) {
                c->r[5] = *B(c->r[16] + 4) + 1u;
                *B(c->r[16] + 4) = (uint8_t)c->r[5];
                *B(ARG(0) + 656) = 0;
            } else {
                ARG(0) = (uint32_t)((int32_t)(0 - c->r[6]) >> 1);
                c->r[5] += 1;
                *W(c->r[16] + 100) = ARG(0);
                *B(c->r[16] + 134) = (uint8_t)c->r[5];
            }
        }
    }
    c->r[5] = (uint32_t)S16(c->r[16] + 82);
    ARG(0) = c->r[16];
    c->r[5] -= 1;
    *H(c->r[16] + 82) = (uint16_t)c->r[5]; c->r[31] = b[0]; f_088219B0(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82) & 1;
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = b[1]; f_08821424(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* Two copies: the object (a0) one step on (+4) with +9 = 2 and its owner's (+88) +14, +24, +12, +13 and
 * +11, x the owner's 0x08821330 object's +18 plus the set or clear amount by +11, y the owner's +22,
 * +337 (+86) and +164; then 0x0882196C (obj, the word) (s0, s1 kept, 0x20 frame). */
static void place_by_owner_1330_at(Cpu *c, uint32_t dx_set, uint32_t dx_clear, uint32_t word,
                                   const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    *B(c->r[16] + 9) = 2;
    *B(c->r[16] + 14) = *B(c->r[17] + 14);
    *H(c->r[16] + 24) = *H(c->r[17] + 24);
    *B(c->r[16] + 12) = *B(c->r[17] + 12);
    ARG(0) = c->r[17];
    c->r[5] = *B(c->r[17] + 13);
    *W(c->r[29] + 24) = c->r[31];
    *B(c->r[16] + 13) = (uint8_t)c->r[5];
    c->r[31] = b[0]; f_08821330(c);
    *B(c->r[16] + 11) = *B(c->r[17] + 11);
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = (uint32_t)S16(c->r[2] + 18) + (c->r[5] != 0 ? dx_set : dx_clear);
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    *H(c->r[16] + 22) = *H(c->r[17] + 22);
    *H(c->r[16] + 86) = (uint16_t)S8(c->r[17] + 337);
    *W(c->r[16] + 164) = *W(c->r[17] + 164);
    c->r[5] = *W(word);
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0882196C(c);
    tail_s0_s1_tails469(c);
}

/* (fighter): 0x08861848; once bit 7 of its +75 is set +7 one up, +262 cleared, its opponent's (+92)
 * +698 = 1 and 0x0886B144 (fighter, 0x5E); with +77 set 0x0886E3CC (opponent, 9, 8) and (fighter, 9, 8),
 * +77 cleared, 0x0887DD30 (fighter, 0x61), the round's +28..+30 = 0xA, 2, 2 when +28 is clear and its +35
 * = +194 * 2 + 0x14; then 0x0886DDCC (s0 kept, 0x20 frame). */
SFA_FUNC(089AE118, after_1848_b144_5e_by_77_dd30_61) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = *W(c->r[16] + 92);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 262) = 0;
        ARG(0) = 1;
        *B(c->r[5] + 698) = 1;
        ARG(0) = c->r[16];
        c->r[5] = 0x5E; f_0886B144(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 9;
        c->r[6] = 8; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 9;
        c->r[6] = 8; f_0886E3CC(c);
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0x61; f_0887DD30(c);
        ARG(0) = 0x092E1228u;
        c->r[5] = (uint32_t)S8(ARG(0) + 28);
        int set = c->r[5] != 0;
        c->r[5] = 0xA;
        if (!set) {
            c->r[6] = 2;
            *B(ARG(0) + 28) = 0xA;
            *B(ARG(0) + 29) = 2;
            *B(ARG(0) + 30) = 2;
        }
        c->r[5] = ((uint32_t)S8(c->r[16] + 194) << 1) + 0x14;
        *B(ARG(0) + 35) = (uint8_t)c->r[5];
    }
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails469(c);
}

SFA_FUNC(08952AD4, step_tail_bounce_once_1424_b) {
    static const uint32_t b[2] = { 0x08952B70u, 0x08952B88u };
    step_tail_bounce_once_1424_at(c, b);
}

/* (fighter): at step 0 (+7) +7 = 1, it faces its +697 (+11), +235 = 1, 0x08863114, 0x0886CA2C (fighter,
 * +194) and 0x08861674 (fighter, +194 * 2 + 6, one more when (with +373 set or +386 not above zero) the
 * half for +194 at 0x08A83044 is below its +508, or (+373 clear, +386 above zero) bit 0 of +290 is
 * clear); at step 1 0x0886D678 (s0 kept, 0x20 frame). */
SFA_FUNC(08952E4C, first_ca2c_1674_6_by_508_290) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 1;
    if (c->r[5] != 0) {
        if (c->r[5] == ARG(0)) { ARG(0) = c->r[16]; f_0886D678(c); }
        frame_s0_out_tails469(c);
        return;
    }
    c->r[5] += 1;
    c->r[6] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *B(c->r[16] + 11) = (uint8_t)c->r[6];
    *B(c->r[16] + 235) = 1;
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = (uint32_t)S8(c->r[16] + 373);
    c->r[5] = (ARG(0) << 1) + 6;
    int by290 = 0;
    if (c->r[6] == 0) {
        c->r[6] = (uint32_t)S8(c->r[16] + 386);
        by290 = (int32_t)c->r[6] > 0;
    }
    int more;
    if (by290) {
        ARG(0) = *H(c->r[16] + 290) & 1;
        more = ARG(0) == 0;
    } else {
        c->r[6] = 0x08A83044u;
        ARG(0) = *H(ARG(0) + ARG(0) + c->r[6]);
        c->r[6] = (uint32_t)S16(c->r[16] + 508);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[6];
        more = ARG(0) != 0;
    }
    if (more) c->r[5] += 1;
    c->r[5] &= 0xFFFF;
    ARG(0) = c->r[16]; f_08861674(c);
    frame_s0_out_tails469(c);
}

/* (obj, fighter): +1 cleared; with its kind (+3) the fighter's +338 it rides the fighter by its script's
 * (+296) +10: zero clears its +78; else at the fighter's spot (+18, +22; 5 left when the fighter faces
 * right), facing 0, +1 = 1, and 0x088219B0 while +78 matches, else +78 takes it and 0x0882196C (obj, the
 * script for it at 0x08A9EA88); with another kind +4 one up (0x20 frame). */
SFA_FUNC(089AF94C, ride_fighter_by_script_10_ea88) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 1) = 0;
    ARG(2) = (uint32_t)S8(ARG(1) + 338);
    ARG(3) = *B(ARG(0) + 3);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) != ARG(3)) {
        ARG(1) = *B(ARG(0) + 4) + 1u;
        *B(ARG(0) + 4) = (uint8_t)ARG(1);
        frame_out_tails469(c);
        return;
    }
    ARG(3) = *W(ARG(1) + 296);
    ARG(3) = *B(ARG(3) + 10);
    ARG(2) = (uint32_t)((int32_t)(ARG(3) << 24) >> 24);
    if (ARG(2) == 0) { *B(ARG(0) + 78) = 0; frame_out_tails469(c); return; }
    c->r[8] = (uint32_t)S16(ARG(1) + 18);
    *H(ARG(0) + 18) = (uint16_t)c->r[8];
    c->r[8] = (uint32_t)S16(ARG(1) + 22);
    *B(ARG(0) + 11) = 0;
    *H(ARG(0) + 22) = (uint16_t)c->r[8];
    ARG(1) = *B(ARG(1) + 11);
    int right = ARG(1) != 0;
    ARG(1) = 1;
    if (right) {
        ARG(1) = (uint32_t)S16(ARG(0) + 18) - 5;
        *H(ARG(0) + 18) = (uint16_t)ARG(1);
        ARG(1) = 1;
    }
    c->r[8] = (uint32_t)S8(ARG(0) + 78);
    *B(ARG(0) + 1) = 1;
    if (ARG(2) == c->r[8]) { f_088219B0(c); frame_out_tails469(c); return; }
    ARG(1) = ARG(2) << 2;
    ARG(2) = 0x08A9EA88u;
    *B(ARG(0) + 78) = (uint8_t)ARG(3);
    ARG(1) += ARG(2);
    ARG(1) = *W(ARG(1)); f_0882196C(c);
    frame_out_tails469(c);
}

/* (obj): placed by its owner 0xC8 ahead (0xB8 facing left) with the word +8 of 0x08A8353C. */
SFA_FUNC(0895ACE0, place_by_owner_c8_b8) {
    static const uint32_t b[2] = { 0x0895AD34u, 0x0895AD94u };
    place_by_owner_1330_at(c, 0xC8, 0xB8, 0x08A8353Cu + 8, b);
}

/* (obj): placed by its owner 0x80 ahead (0x100 facing left) with the word +12 of 0x08A8353C. */
SFA_FUNC(0895AF18, place_by_owner_80_100) {
    static const uint32_t b[2] = { 0x0895AF6Cu, 0x0895AFCCu };
    place_by_owner_1330_at(c, 0x80, 0x100, 0x08A8353Cu + 12, b);
}



void f_08821330(Cpu *c);
void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c);
void f_08822D2C(Cpu *c);
void f_08837098(Cpu *c);
void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_08863A50(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_0886AE04(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887C65C(Cpu *c);
void f_0887E560(Cpu *c);
void f_0887FC70(Cpu *c);

static void frame_s0_out_tails470(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails470(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* The fighter (s0) faces (+11) away from the 0x08821330 object when beyond its x + 0xC0 (with +373 set),
 * or by bits 0..1 of +362 (bit 1 clear faces right, neither left as it is). */
static void face_by_1330_or_362_at(Cpu *c, uint32_t ra) {
    if (S8(c->r[16] + 373) != 0) {
        ARG(0) = c->r[16]; c->r[31] = ra; f_08821330(c);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        int beyond = (int32_t)((uint32_t)S16(c->r[2] + 18) + 0xC0) < (int32_t)c->r[5];
        *B(c->r[16] + 11) = beyond ? 1 : 0;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        c->r[5] = ARG(0) & 3;
        if (c->r[5] != 0) *B(c->r[16] + 11) = (ARG(0) & 2) == 0 ? 1 : 0;
    }
}

/* Two copies: the fighter (a0): +7 = 3, +192 = 2, +235 = 1, 0x08863A50 and 0x0886CA2C (fighter, +194); the move 0x12 (0x18
 * in the air, +78), 3 more with +193 set, plus the side +194, by 0x08861674; on the ground with +386
 * negative, +193 clear and side 2 it restarts at step 1.0.5.0 with +96 = 0x18000 (s0, s1 kept, 0x20
 * frame). */
static void start_move_12_18_side_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 2;
    *B(c->r[16] + 7) = 3;
    ARG(0) = 1;
    *B(c->r[16] + 192) = 2;
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = c->r[5] == 0 ? 0x12 : 0x18;
    c->r[6] = (uint32_t)S8(c->r[16] + 193);
    c->r[5] = ARG(0);
    if (c->r[6] != 0) c->r[5] = (ARG(0) + 3) & 0xFFFF;
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + c->r[6]) & 0xFFFF; c->r[31] = b[2]; f_08861674(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    if (ARG(0) != 0) { tail_s0_s1_tails470(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 386);
    if ((int32_t)ARG(0) >= 0) { tail_s0_s1_tails470(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    if (ARG(0) != 0) { tail_s0_s1_tails470(c); return; }
    int two = (uint32_t)S8(c->r[16] + 194) == c->r[17];
    ARG(0) = 1;
    if (!two) { tail_s0_s1_tails470(c); return; }
    *B(c->r[16] + 4) = 1;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 5;
    *B(c->r[16] + 7) = 0;
    ARG(0) = 0x18000;
    *W(c->r[16] + 96) = 0x18000;
    tail_s0_s1_tails470(c);
}

/* Two copies: the fighter (a0): with +77 set and 0x0886A6D4 (fighter, n) holding it faces away from the 0x08821330
 * object when beyond its x + 0xC0 (as halves, with +373 set) or by bits 0..1 of +362, +240 = 0x3C, +7 =
 * 3 and the move 1; failing, +7 one up and 0x08861848, which also runs while +77 is clear (s0, s1 kept,
 * 0x20 frame). */
static void special_a6d4_face_1_at(Cpu *c, uint32_t n, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16];
        c->r[5] = n; c->r[31] = b[0]; f_0886A6D4(c);
        if (c->r[2] == 0) {
            ARG(0) = *B(c->r[16] + 7) + 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
        } else {
            ARG(0) = (uint32_t)S8(c->r[16] + 373);
            c->r[17] = 1;
            if (ARG(0) != 0) {
                ARG(0) = c->r[16]; c->r[31] = b[1]; f_08821330(c);
                c->r[5] = (uint32_t)S16(c->r[16] + 18) & 0xFFFF;
                ARG(0) = ((uint32_t)S16(c->r[2] + 18) + 0xC0) & 0xFFFF;
                ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
                *B(c->r[16] + 11) = ARG(0) != 0 ? 1 : 0;
            } else {
                ARG(0) = *H(c->r[16] + 362);
                c->r[5] = ARG(0) & 3;
                ARG(0) &= 2;
                if (c->r[5] != 0) *B(c->r[16] + 11) = ARG(0) != 0 ? 0 : 1;
            }
            *H(c->r[16] + 240) = 0x3C;
            c->r[5] = 3;
            *B(c->r[16] + 7) = 3;
            ARG(0) = c->r[16];
            c->r[5] = 1; c->r[31] = b[2]; f_088616EC(c);
            tail_s0_s1_tails470(c);
            return;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = b[3]; f_08861848(c);
    tail_s0_s1_tails470(c);
}

/* Two copies: the fighter (a0): 0x08861848 and the flight (x by +96 its way, the speeds by their pulls)
 * until y reaches the floor +132; then +7 one up (with +80 set +262 and +73 cleared), y the floor, speed
 * 0x20000 with the side's pull from the list and 0x088616EC (fighter, 0x3A) (s0 kept, 0x20 frame). */
static void fly_land_pull_at(Cpu *c, uint32_t pulls, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = b[0]; f_08861848(c);
    c->r[7] = *B(c->r[16] + 11);
    c->r[6] = *W(c->r[16] + 16);
    c->r[5] = *W(c->r[16] + 96);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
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
    if (c->r[5] != 0) { frame_s0_out_tails470(c); return; }
    c->r[5] = *B(c->r[16] + 7) + 1;
    c->r[6] = (uint32_t)S8(c->r[16] + 80);
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    if (c->r[6] != 0) {
        *B(c->r[16] + 262) = 0;
        *B(c->r[16] + 73) = 0;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *W(c->r[16] + 96) = 0x20000;
    c->r[5] = *W((c->r[5] << 2) + pulls);
    *W(c->r[16] + 104) = c->r[5];
    ARG(0) = c->r[16];
    c->r[5] = 0x3A; c->r[31] = b[1]; f_088616EC(c);
    frame_s0_out_tails470(c);
}

/* Two copies: the fighter (a0) moves by its speed; falling (up speed negative) onto the floor +132 it lands: 0x0886E3CC
 * (9, 8) for the opponent (+92) and itself, +7 one up, +73 cleared, y the floor, 0x0887E560, the shake
 * (+35 of 0x092E1228 = +194 * 2 + 0x14), 0x0886B68C (fighter, 0x62) and 0x088616EC (fighter, 0x3E);
 * else 0x08861848; then 0x0886DDCC (s0 kept, 0x20 frame). */
static void fall_land_shake_62_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16) + *W(ARG(0) + 96);
    c->r[7] = *W(ARG(0) + 20);
    c->r[6] = *W(ARG(0) + 100);
    *W(ARG(0) + 16) = c->r[5];
    c->r[5] = *W(ARG(0) + 108);
    c->r[7] += c->r[6];
    *W(ARG(0) + 20) = c->r[7];
    c->r[5] = c->r[6] + c->r[5];
    *W(ARG(0) + 100) = c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    int land = 0;
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        land = ARG(0) == 0;
    }
    if (land) {
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 9;
        c->r[6] = 8; c->r[31] = b[0]; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 9;
        c->r[6] = 8; c->r[31] = b[1]; f_0886E3CC(c);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        ARG(0) = c->r[16]; c->r[31] = b[2]; f_0887E560(c);
        c->r[5] = ((uint32_t)S8(c->r[16] + 194) << 1) + 0x14;
        c->r[6] = 0x092E1228u;
        *B(c->r[6] + 35) = (uint8_t)c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = 0x62; c->r[31] = b[3]; f_0886B68C(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x3E; c->r[31] = b[4]; f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = b[5]; f_08861848(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b[6]; f_0886DDCC(c);
    frame_s0_out_tails470(c);
}

/* Two copies: the fighter (a0): +262 = 1 and 0x0886CA2C (fighter, +194 + 5) with 0x08837098; on the ground (+192 clear)
 * +7 = 1, +123 cleared, +78 = +194 * 3 and the move +78 + 0x1C; in the air +7 = 6, the up speed +100
 * raised by 0x8000 (0x20000 while not above 0x60000) and the move +194 * 2 + 0x25 (s0 kept, 0x20
 * frame). */
static void start_by_192_ground_air_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = (uint32_t)S8(c->r[16] + 192);
    ARG(0) = (uint32_t)S8(c->r[16] + 194) + 5;
    c->r[5] = 1;
    *W(c->r[29] + 20) = c->r[31];
    int air = c->r[6] != 0;
    c->r[6] = ARG(0);
    *B(c->r[16] + 7) = air ? 6 : 1;
    *B(c->r[16] + 262) = 1;
    ARG(0) = c->r[16];
    c->r[5] = c->r[6];
    if (!air) {
        c->r[31] = b[0]; f_0886CA2C(c);
        ARG(0) = c->r[16]; c->r[31] = b[1]; f_08837098(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        *B(c->r[16] + 123) = 0;
        c->r[5] = ARG(0) + ARG(0);
        ARG(0) += c->r[5];
        *B(c->r[16] + 78) = (uint8_t)ARG(0);
        c->r[5] = ((uint32_t)S8(c->r[16] + 78) + 0x1C) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = b[2]; f_088616EC(c);
        frame_s0_out_tails470(c);
        return;
    }
    c->r[31] = b[3]; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = b[4]; f_08837098(c);
    c->r[5] = *W(c->r[16] + 100);
    c->r[7] = (int32_t)0x60000 < (int32_t)c->r[5];
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[7] == 0 ? 0x20000 : 0x8000;
    ARG(0) += c->r[5];
    c->r[5] = c->r[6] << 1;
    *W(c->r[16] + 100) = ARG(0);
    c->r[5] = (c->r[5] + 0x25) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = b[5]; f_088616EC(c);
    frame_s0_out_tails470(c);
}

/* Two copies: the fighter (a0): until bit 7 of +75 is set 0x08861848; then +7 = 2 and with 0x0886A6D4 (fighter, 0x91)
 * failing +7 = 3 and the move 1; else it turns (+11) when +373 is set and it is left of the layer
 * 0x092E88A0's x + 0xC0 (from facing right), or by bit 0 of +754, and the move 3 (s0 kept, 0x20 frame). */
static void special_91_turn_754_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; c->r[31] = b[0]; f_08861848(c);
        frame_s0_out_tails470(c);
        return;
    }
    *B(c->r[16] + 7) = 2;
    ARG(0) = c->r[16];
    c->r[5] = 0x91; c->r[31] = b[1]; f_0886A6D4(c);
    if (c->r[2] == 0) {
        *B(c->r[16] + 7) = 3;
        ARG(0) = c->r[16];
        c->r[5] = 1; c->r[31] = b[2]; f_088616EC(c);
        frame_s0_out_tails470(c);
        return;
    }
    uint32_t ra;
    if (S8(c->r[16] + 373) != 0) {
        *B(c->r[16] + 11) = 0;
        c->r[5] = (uint32_t)S16(0x092E88A0u + 18) + 0xC0;
        int left = (int32_t)S16(c->r[16] + 18) < (int32_t)c->r[5];
        if (left) { *B(c->r[16] + 11) = (uint8_t)(*B(c->r[16] + 11) ^ 1); ra = b[3]; }
        else ra = b[4];
    } else {
        if (*H(c->r[16] + 754) & 1) *B(c->r[16] + 11) = (uint8_t)(*B(c->r[16] + 11) ^ 1);
        ra = b[5];
    }
    ARG(0) = c->r[16];
    c->r[5] = 3; c->r[31] = ra; f_088616EC(c);
    frame_s0_out_tails470(c);
}

/* Two copies: the fighter (a0): while +77 is set 0x08861848; else, falling with +82 clear to within 0x10 of the floor
 * +132, +82 = -1 and the move 0x34; then with 0x08862004 holding it lands: +7 one up, +82 = 0x17, the
 * shake (+35 of 0x092E1228 = 0x18), y the floor (+20, +73 and +77 cleared), the move 0x35, 0x0886DDCC and
 * 0x0886B68C (fighter, 0x55); else 0x08861848 (s0 kept, 0x20 frame). */
static void fall_then_land_35_shake_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[31] = b[0]; f_08861848(c);
        frame_s0_out_tails470(c);
        return;
    }
    if (S16(c->r[16] + 82) == 0 && (int32_t)*W(c->r[16] + 100) < 0) {
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = (int32_t)((uint32_t)S16(c->r[16] + 132) + 0x10) < (int32_t)c->r[5];
        int far = ARG(0) != 0;
        ARG(0) = 0xFFFFFFFFu;
        if (!far) {
            *H(c->r[16] + 82) = 0xFFFF;
            ARG(0) = c->r[16];
            c->r[5] = 0x34; c->r[31] = b[1]; f_088616EC(c);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = b[2]; f_08862004(c);
    if (c->r[2] == 0) {
        ARG(0) = c->r[16]; c->r[31] = b[3]; f_08861848(c);
        frame_s0_out_tails470(c);
        return;
    }
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *H(c->r[16] + 82) = 0x17;
    *B(0x092E1228u + 35) = 0x18;
    *H(c->r[16] + 22) = *H(c->r[16] + 132);
    *B(c->r[16] + 73) = 0;
    *H(c->r[16] + 20) = 0;
    *B(c->r[16] + 77) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0x35; c->r[31] = b[4]; f_088616EC(c);
    ARG(0) = c->r[16]; c->r[31] = b[5]; f_0886DDCC(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x55; c->r[31] = b[6]; f_0886B68C(c);
    frame_s0_out_tails470(c);
}

/* (fighter): until bit 7 of +75 is set 0x08861848; then with 0x0886A6D4 (fighter, 0x3F, or 0x40 with
 * +193 set) failing +7 one up and the move 0x30; else it faces by 0x08821330 or +362, +7 = 3 and the
 * move 0 (s0 kept, 0x20 frame). */
SFA_FUNC(08956354, special_3f_40_face_0) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; f_08861848(c);
        frame_s0_out_tails470(c);
        return;
    }
    c->r[5] = S8(c->r[16] + 193) != 0 ? 0x40 : 0x3F;
    ARG(0) = c->r[16]; f_0886A6D4(c);
    if (c->r[2] == 0) {
        c->r[5] = *B(c->r[16] + 7) + 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = 0x30; f_088616EC(c);
        frame_s0_out_tails470(c);
        return;
    }
    face_by_1330_or_362_at(c, 0x089563D0u);
    *B(c->r[16] + 7) = 3;
    ARG(0) = c->r[16];
    c->r[5] = 0; f_088616EC(c);
    frame_s0_out_tails470(c);
}

/* (fighter): the same as 0x0890C8B8: 0x0886469C when 0x08862004 holds; until bit 7 of +75 is set
 * 0x08861848; then the special 0x0886AE04 (fighter, 0x52), failing with +7 one up, +82 cleared and the
 * move 0x32; else it faces by 0x08821330 or +362, +7 = 3 and the move 0x33 (s0 kept, 0x20 frame). */
SFA_FUNC(089564F4, special_52_face_33_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = c->r[16]; f_0886469C(c);
        frame_s0_out_tails470(c);
        return;
    }
    int go = S8(c->r[16] + 75) < 0;
    ARG(0) = c->r[16];
    if (!go) { f_08861848(c); frame_s0_out_tails470(c); return; }
    c->r[5] = 0x52; f_0886AE04(c);
    if (c->r[2] == 0) {
        *H(c->r[16] + 82) = 0;
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        ARG(0) = c->r[16];
        c->r[5] = 0x32; f_088616EC(c);
        frame_s0_out_tails470(c);
        return;
    }
    face_by_1330_or_362_at(c, 0x0895657Cu);
    *B(c->r[16] + 7) = 3;
    ARG(0) = c->r[16];
    c->r[5] = 0x33; f_088616EC(c);
    frame_s0_out_tails470(c);
}

/* (obj): with no shake (+37 and +78 of 0x092E1228 clear) it follows its owner (+88) at step 1.0.8 with
 * speed +96 not negative, 0x50 ahead of its x (+18), then 0x088219B0, and 0x088215C4 when +59 and +66 of
 * 0x08E75910 add up odd; else +4 one up; with a shake 0x088215C4 (s0 kept, 0x20 frame). */
SFA_FUNC(0895B5A8, follow_owner_step_108) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(0x092E1228u + 37);
    c->r[5] = (uint32_t)S8(0x092E1228u + 78);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] | c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; f_088215C4(c);
        frame_s0_out_tails470(c);
        return;
    }
    ARG(0) = *W(c->r[16] + 88);
    int follow = 0;
    c->r[5] = *W(ARG(0) + 96);
    if ((int32_t)c->r[5] >= 0) {
        c->r[5] = *B(ARG(0) + 4);
        c->r[6] = 1;
        if (c->r[5] == c->r[6]) {
            c->r[5] = *B(ARG(0) + 5);
            if (c->r[5] == 0) {
                c->r[5] = *B(ARG(0) + 6);
                c->r[6] = 8;
                follow = c->r[5] == c->r[6];
            }
        }
    }
    if (!follow) {
        *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
        frame_s0_out_tails470(c);
        return;
    }
    c->r[5] = *B(ARG(0) + 11);
    ARG(0) = (uint32_t)S16(ARG(0) + 18) + (c->r[5] != 0 ? 0xFFFFFFB0u : 0x50);
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = c->r[16]; f_088219B0(c);
    c->r[5] = (uint32_t)S8(0x08E75910u + 59);
    ARG(0) = (c->r[5] + (uint32_t)S8(0x08E75910u + 66)) & 1;
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_088215C4(c); }
    frame_s0_out_tails470(c);
}

/* (fighter): the move 0x12 / 0x18 by side. */
SFA_FUNC(089584C8, start_move_12_18_side) {
    static const uint32_t b[3] = { 0x089584FCu, 0x08958508u, 0x08958540u };
    start_move_12_18_side_at(c, b);
}

/* (fighter): the special 0x29, facing, then the move 1. */
SFA_FUNC(0895A204, special_29_face_1) {
    static const uint32_t b[4] = { 0x0895A22Cu, 0x0895A248u, 0x0895A2B4u, 0x0895A2D8u };
    special_a6d4_face_1_at(c, 0x29, b);
}

/* (fighter): the same as 0x088F982C with the byte list at 0x08AA2BA8 and the offset pairs at
 * 0x08AA2BAC. */
SFA_FUNC(089ACC30, step_77_offset_2bac) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) < 0) {
        *B(c->r[16] + 7) = 2;
        *B(c->r[16] + 237) = 0;
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = c->r[5] == 0 ? (uint32_t)S8(c->r[16] + 194) : 3;
        c->r[5] = 0x08AA2BA8u;
        *B(c->r[16] + 573) = (uint8_t)S8(ARG(0) + c->r[5]);
        frame_s0_out_tails470(c);
        return;
    }
    if ((int32_t)ARG(0) <= 0) { frame_s0_out_tails470(c); return; }
    c->r[5] = (uint32_t)S8(c->r[16] + 237);
    ARG(0) -= 1;
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        *B(c->r[16] + 237) = c->r[5] != 0 ? 1 : 0xFF;
        ARG(0) = c->r[16]; f_0887C65C(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 77) - 1;
    }
    uint32_t p = (ARG(0) << 2) + 0x08AA2BACu;
    c->r[5] = (uint32_t)S16(p);
    c->r[6] = (uint32_t)S16(p + 2);
    *B(c->r[16] + 77) = 0;
    ARG(0) = c->r[16]; f_0887FC70(c);
    frame_s0_out_tails470(c);
}

/* (fighter): until bit 7 of +75 is set 0x08861848; then a new object 0x08822D2C (fighter, 0x15, 0)
 * owned by it (+88, with +7 = 4) with +255 = 3, +347 = 1, its +14, +11, +122, +121, +38, +12, +13,
 * position and floor +132; then the move +194 * 2 + 0x23 (s0 kept, 0x20 frame). */
SFA_FUNC(08951AC8, spawn_15_move_23) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; f_08861848(c);
        frame_s0_out_tails470(c);
        return;
    }
    ARG(0) = c->r[16];
    c->r[5] = 0x15;
    c->r[6] = 0; f_08822D2C(c);
    ARG(0) = c->r[2];
    c->r[5] = 4;
    if (ARG(0) != 0) {
        *B(c->r[16] + 7) = 4;
        c->r[6] = 1;
        *B(ARG(0) + 255) = 3;
        *B(ARG(0) + 347) = 1;
        *B(ARG(0) + 14) = *B(c->r[16] + 14);
        *B(ARG(0) + 11) = *B(c->r[16] + 11);
        *B(ARG(0) + 122) = *B(c->r[16] + 122);
        *B(ARG(0) + 121) = *B(c->r[16] + 121);
        *H(ARG(0) + 38) = *H(c->r[16] + 38);
        *B(ARG(0) + 12) = *B(c->r[16] + 12);
        *B(ARG(0) + 13) = *B(c->r[16] + 13);
        *W(ARG(0) + 16) = *W(c->r[16] + 16);
        *W(ARG(0) + 20) = *W(c->r[16] + 20);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        *W(ARG(0) + 88) = c->r[16];
        *H(ARG(0) + 132) = (uint16_t)c->r[5];
    }
    c->r[5] = (((uint32_t)S8(c->r[16] + 194) << 1) + 0x23) & 0xFFFF;
    ARG(0) = c->r[16]; f_088616EC(c);
    frame_s0_out_tails470(c);
}

/* (fighter): the same start as 0x08902C58. */
SFA_FUNC(08950720, start_by_192_ground_air_b) {
    static const uint32_t b[6] = { 0x08950760u, 0x08950768u, 0x08950790u, 0x089507B4u, 0x089507BCu, 0x089507F4u };
    start_by_192_ground_air_at(c, b);
}

/* (fighter): the same as 0x0890458C. */
SFA_FUNC(0895206C, special_91_turn_754_b) {
    static const uint32_t b[6] = { 0x0895214Cu, 0x08952098u, 0x089520B0u, 0x08952110u, 0x089520F0u, 0x0895213Cu };
    special_91_turn_754_at(c, b);
}

/* (fighter): the same as 0x0890C9F8. */
SFA_FUNC(08956634, fall_then_land_35_shake_b) {
    static const uint32_t b[7] = { 0x08956654u, 0x0895669Cu, 0x089566A4u, 0x089566B4u, 0x08956704u, 0x0895670Cu, 0x08956718u };
    fall_then_land_35_shake_at(c, b);
}

/* (fighter): the flight and landing with the pulls at 0x08AA2C60. */
SFA_FUNC(089AE230, fly_land_pull_2c60) {
    static const uint32_t b[2] = { 0x089AE244u, 0x089AE2F4u };
    fly_land_pull_at(c, 0x08AA2C60u, b);
}

/* (fighter): the same as 0x088FB178. */
SFA_FUNC(089AE500, fall_land_shake_62_b) {
    static const uint32_t b[7] = { 0x089AE564u, 0x089AE574u, 0x089AE594u, 0x089AE5B8u, 0x089AE5C4u, 0x089AE5D4u, 0x089AE5DCu };
    fall_land_shake_62_at(c, b);
}



void f_08821384(Cpu *c);
void f_08821424(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_08864740(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_0886B100(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886BF84(Cpu *c);
void f_0886C2B4(Cpu *c);
void f_0886C7E4(Cpu *c);
void f_0886C9F0(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886DB94(Cpu *c);
void f_0886DD68(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887684C(Cpu *c);
void f_088768F0(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887DD30(Cpu *c);
void f_08881F70(Cpu *c);

static void frame_s0_out_tails471(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails471(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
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
        frame_s0_out_tails471(c);
        return;
    }
    c->r[5] = S8(c->r[16] + 193) != 0 ? 0x5C : 0x5A;
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886A6D4(c);
    if (c->r[2] == 0) {
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16];
        c->r[5] = 1; c->r[31] = b[2]; f_088616EC(c);
        frame_s0_out_tails471(c);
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
    frame_s0_out_tails471(c);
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
    frame_s0_out_tails471(c);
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

/* (fighter): the same as 0x088FB6F8. */
SFA_FUNC(089AEB14, special_5a_5c_turn_364_b) {
    static const uint32_t b[4] = { 0x089AEBECu, 0x089AEB48u, 0x089AEB64u, 0x089AEBDCu };
    special_5a_5c_turn_364_at(c, b);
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
        ARG(0) = c->r[16]; f_08861848(c);
        frame_s0_out_tails471(c);
        return;
    }
    ARG(0) = c->r[16]; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[16]; f_0887C614(c);
        ARG(0) = c->r[16]; f_08864740(c);
        frame_s0_out_tails471(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) >= 0) {
        ARG(0) = c->r[16]; f_08861848(c);
        frame_s0_out_tails471(c);
        return;
    }
    *B(c->r[16] + 235) = 0;
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    ARG(0) = c->r[16];
    c->r[5] = 0x21; f_0886163C(c);
    frame_s0_out_tails471(c);
}

/* (fighter): the same as 0x0890C314. */
SFA_FUNC(08955F50, hit_steps_56_ddcc_b) {
    static const uint32_t b[11] = { 0x08955F84u, 0x08955F90u, 0x08955FA0u, 0x08955FCCu, 0x08955FBCu, 0x08955FF0u,
                                    0x08956014u, 0x0895601Cu, 0x08956050u, 0x08956040u, 0x08956058u };
    hit_steps_56_ddcc_at(c, b);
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
                    ARG(0) = c->r[16]; f_0886C2B4(c);
                    int ok = c->r[2] != 0;
                    ARG(0) = 1;
                    c->r[2] = 0;
                    if (ok) start_dd68_step_180_at(c, 0x08958624u);
                }
            } else {
                ARG(0) = c->r[16]; f_0886C9F0(c);
                if (c->r[2] != 0) {
                    ARG(0) = c->r[16]; f_0886C7E4(c);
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
    frame_s0_out_tails471(c);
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
    if (!ok) { c->r[2] = 0; tail_s0_s1_tails471(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 73);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; f_0886C2B4(c);
        if (c->r[2] == 0) { c->r[2] = 0; tail_s0_s1_tails471(c); return; }
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = (int32_t)((uint32_t)S16(c->r[16] + 132) + 0x30) < (int32_t)c->r[5];
        int high = ARG(0) != 0;
        ARG(0) = 4;
        if (!high) { c->r[2] = 0; tail_s0_s1_tails471(c); return; }
        *B(c->r[16] + 236) = 4;
    } else {
        ARG(0) = c->r[16]; f_0886BF84(c);
        ARG(0) = 1;
        if (c->r[2] == 0) { c->r[2] = 0; tail_s0_s1_tails471(c); return; }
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
    ARG(0) = c->r[16]; f_0886DB94(c);
    c->r[2] = c->r[17];
    tail_s0_s1_tails471(c);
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
        c->r[6] = 4; f_0886E3CC(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        c->r[18] = ARG(0) != 0 ? 2 : 1;
        c->r[19] = c->r[18];
        c->r[17] = c->r[18] + c->r[18];
        if ((int32_t)c->r[19] >= 0) {
            c->r[18] = c->r[17] + 0x08AA2C58u;
            c->r[17] = c->r[17] + 0x08AA2C54u;
            do {
                ARG(0) = c->r[16]; f_08881F70(c);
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
            c->r[5] = 0x10; f_0887684C(c);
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
        ARG(0) = c->r[16]; f_088768F0(c);
        ARG(0) = c->r[16]; f_08821384(c);
    }
    ARG(0) = c->r[16]; f_08821424(c);
    frame_s0_out_tails471(c);
}



void f_08821368(Cpu *c);
void f_08821424(Cpu *c);
void f_088215C4(Cpu *c);
void f_0882196C(Cpu *c);
void f_088219B0(Cpu *c);
void f_0882E1A0(Cpu *c);
void f_08837098(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886A66C(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_0886B164(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886E3CC(Cpu *c);

static void frame_s0_out_tails472(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails472(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* Two copies: the object (a0): one step on (+4) with +9 = 1 and its owner's (+88) +14, +24, floor +132, +12, +13 and +11, at
 * its x dx ahead and 0x57 below, speed (vx, 0) with up 0x10000 and -0x4000 pull, +337 (+86) and
 * +164; then 0x0882196C (obj, the word) and 0x08821424 (s0 kept, 0x20 frame). */
static void place_by_owner_46_57_at(Cpu *c, uint32_t dx, uint32_t vx, uint32_t word, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 88);
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    *B(c->r[16] + 9) = 1;
    *B(c->r[16] + 14) = *B(c->r[5] + 14);
    *H(c->r[16] + 24) = *H(c->r[5] + 24);
    *H(c->r[16] + 132) = *H(c->r[5] + 132);
    *B(c->r[16] + 12) = *B(c->r[5] + 12);
    *B(c->r[16] + 13) = *B(c->r[5] + 13);
    *B(c->r[16] + 11) = *B(c->r[5] + 11);
    c->r[6] = *B(c->r[16] + 11);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = (uint32_t)S16(c->r[5] + 18);
    *H(c->r[16] + 18) = (uint16_t)(c->r[6] != 0 ? ARG(0) + dx : ARG(0) - dx);
    *H(c->r[16] + 22) = (uint16_t)((uint32_t)S16(c->r[5] + 22) + 0x57);
    *W(c->r[16] + 96) = vx;
    *W(c->r[16] + 104) = 0;
    c->r[6] = 0xFFFFC000u;
    *W(c->r[16] + 100) = 0x10000;
    *W(c->r[16] + 108) = 0xFFFFC000u;
    *H(c->r[16] + 86) = (uint16_t)S8(c->r[5] + 337);
    ARG(0) = *W(c->r[5] + 164);
    *W(c->r[16] + 164) = ARG(0);
    c->r[5] = *W(word);
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_0882196C(c);
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_08821424(c);
    frame_s0_out_tails472(c);
}

/* (fighter): +7 one up, 0x0886CA2C (fighter, 9) and 0x08837098; +262 = 1, the up speed half +100 the
 * side's half at 0x08A84270 and +108 = 0x40, +96 = 0x80000 (no drag), +0x53 = -1 and +696 cleared; then
 * the move for +236 from the halves at 0x08A84276 (0x08A8427E with +386 negative) plus the side (s0
 * kept, 0x20 frame). */
SFA_FUNC(08958EF0, start_by_236_4276) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 9; f_0886CA2C(c);
    ARG(0) = c->r[16]; f_08837098(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 262) = 1;
    ARG(0) = (uint32_t)S16(ARG(0) * 2 + 0x08A84270u);
    c->r[5] = c->r[16] + 0x64;
    *H(c->r[5]) = (uint16_t)ARG(0);
    ARG(0) = 0x40;
    c->r[5] = c->r[16] + 0x6C;
    *H(c->r[5]) = 0x40;
    *W(c->r[16] + 96) = 0x80000;
    *W(c->r[16] + 104) = 0;
    c->r[5] = 0xFFFFFFFFu;
    *B(c->r[16] + 0x53) = 0xFF;
    c->r[6] = (uint32_t)S8(c->r[16] + 386);
    *B(c->r[16] + 696) = 0;
    ARG(0) = (uint32_t)S8(c->r[16] + 236) * 2;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    uint32_t list = (int32_t)c->r[6] < 0 ? 0x08A8427Eu : 0x08A84276u;
    c->r[6] = *H(ARG(0) + list);
    c->r[5] = (c->r[6] + c->r[5]) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = list == 0x08A8427Eu ? 0x08958FA4u : 0x08958FCCu; f_088616EC(c);
    frame_s0_out_tails472(c);
}

/* (obj): placed by its owner with the word at 0x08A8353C. */
SFA_FUNC(0895A9C4, place_by_owner_46_57) {
    static const uint32_t b[2] = { 0x0895AA90u, 0x0895AA98u };
    place_by_owner_46_57_at(c, 0x46, 0x10000, 0x08A8353Cu, b);
}

/* (obj): placed by its owner 0x46 behind, moving back (-0x10000), with the word +4 of 0x08A8353C. */
SFA_FUNC(0895ABC0, place_by_owner_46_57_back) {
    static const uint32_t b[2] = { 0x0895AC94u, 0x0895AC9Cu };
    place_by_owner_46_57_at(c, 0xFFFFFFBAu, 0xFFFF0000u, 0x08A8353Cu + 4, b);
}

/* (obj): with a shake (+37 or +78 of 0x092E1228) +9 = +77 / 2 and 0x088215C4; else while its owner (+88)
 * is at step 1.0.8 with +76 not negative it counts +0x52 down and follows (0x088219B0, the owner's
 * position, +9 = +77 / 2, 0x088215C4); otherwise +4 one up (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0895B7B4, follow_owner_count_52) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(0x092E1228u + 37);
    c->r[5] = (uint32_t)S8(0x092E1228u + 78);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] | c->r[5];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    if (ARG(0) != 0) {
        c->r[5] = (uint32_t)((int32_t)S8(c->r[16] + 77) >> 1);
        ARG(0) = c->r[16];
        *B(c->r[16] + 9) = (uint8_t)c->r[5];
        f_088215C4(c);
        tail_s0_s1_tails472(c);
        return;
    }
    c->r[17] = *W(c->r[16] + 88);
    int follow = 0;
    ARG(0) = (uint32_t)S8(c->r[17] + 76);
    if ((int32_t)ARG(0) >= 0) {
        ARG(0) = *B(c->r[17] + 4);
        c->r[5] = 1;
        if (ARG(0) == c->r[5]) {
            ARG(0) = *B(c->r[17] + 5);
            if (ARG(0) == 0) {
                ARG(0) = *B(c->r[17] + 6);
                c->r[5] = 8;
                int at8 = ARG(0) == c->r[5];
                ARG(0) = c->r[16] + 0x52;
                if (at8) {
                    c->r[5] = (uint32_t)S8(ARG(0)) - 1;
                    c->r[6] = c->r[5] << 24;
                    *B(ARG(0)) = (uint8_t)c->r[5];
                    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
                    follow = (int32_t)ARG(0) >= 0;
                }
            }
        }
    }
    if (!follow) {
        ARG(0) = *B(c->r[16] + 4) + 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        tail_s0_s1_tails472(c);
        return;
    }
    ARG(0) = c->r[16]; f_088219B0(c);
    *H(c->r[16] + 18) = *H(c->r[17] + 18);
    c->r[5] = (uint32_t)S8(c->r[16] + 77);
    ARG(0) = (uint32_t)S16(c->r[17] + 22);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> 1);
    *B(c->r[16] + 9) = (uint8_t)c->r[5];
    ARG(0) = c->r[16]; f_088215C4(c);
    tail_s0_s1_tails472(c);
}

/* (fighter): the count +0x339 one down; on 0 0x0886E3CC (9, 4) for its opponent (+92) and itself, +7 one
 * up, 0x0886B68C (fighter, 0x66), 0x0882E1A0, 0x08861848, the opponent's +698 = 1 and 0x0886B164
 * (fighter, 0x5D); else every fourth frame (+82) 0x0886B68C (fighter, 0x69 or 0x6A by chance) and the same
 * 0x0886E3CC pair (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089AD548, count_339_hits_66) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x334;
    c->r[6] = (uint32_t)S8(c->r[5] + 5);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] - 1;
    c->r[6] = ARG(0) << 24;
    *B(c->r[5] + 5) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 82) + 1;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 82) & 3;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 82);
        if (ARG(0) == 0) {
            c->r[17] = 0x6A; f_08821368(c);
            ARG(0) = c->r[2] & 1;
            if (ARG(0) != 0) c->r[17] = 0x69;
            ARG(0) = c->r[16];
            c->r[5] = c->r[17]; f_0886B68C(c);
            ARG(0) = *W(c->r[16] + 92);
            c->r[5] = 9;
            c->r[6] = 4; f_0886E3CC(c);
            ARG(0) = c->r[16];
            c->r[5] = 9;
            c->r[6] = 4; f_0886E3CC(c);
        }
        tail_s0_s1_tails472(c);
        return;
    }
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = 9;
    c->r[6] = 4; f_0886E3CC(c);
    ARG(0) = c->r[16];
    c->r[5] = 9;
    c->r[6] = 4; f_0886E3CC(c);
    c->r[5] = *B(c->r[16] + 7) + 1;
    ARG(0) = c->r[16];
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x66; f_0886B68C(c);
    ARG(0) = c->r[16]; f_0882E1A0(c);
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = 1;
    *B(ARG(0) + 698) = 1;
    ARG(0) = c->r[16];
    c->r[5] = 0x5D; f_0886B164(c);
    tail_s0_s1_tails472(c);
}

/* (fighter): the count +0x339 one down; on 0, or on the beat bit +78 of +238, +7 = 8, +82 = 8 and
 * 0x0886163C (fighter, 0); else x by +96 and with 0x0886A66C or 0x0886A6D4 (fighter, 0x5D) holding +7 one
 * up, +0x339 = 0x10 and the move 0x2A, otherwise 0x08861848 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089AD3DC, count_339_special_5d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0) + 0x334;
    c->r[5] = (uint32_t)S8(c->r[17] + 5);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] - 1;
    c->r[5] = ARG(0) << 24;
    *B(c->r[17] + 5) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 24);
    *W(c->r[29] + 24) = c->r[31];
    uint32_t ra = 0;
    if (ARG(0) == 0) {
        ra = 0x089AD428u;
    } else {
        ARG(0) = *W(c->r[16] + 16);
        c->r[5] = *W(c->r[16] + 96);
        c->r[6] = (uint32_t)S8(c->r[16] + 78);
        ARG(0) += c->r[5];
        c->r[5] = (uint32_t)S8(c->r[16] + 238);
        *W(c->r[16] + 16) = ARG(0);
        ARG(0) = 1u << (c->r[6] & 31);
        ARG(0) = c->r[5] & ARG(0);
        int beat = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (beat) ra = 0x089AD478u;
    }
    if (ra) {
        *B(c->r[16] + 7) = 8;
        *H(c->r[16] + 82) = 8;
        ARG(0) = c->r[16];
        c->r[5] = 0; c->r[31] = ra; f_0886163C(c);
        tail_s0_s1_tails472(c);
        return;
    }
    c->r[5] = 0x5D; f_0886A66C(c);
    int ok = c->r[2] != 0;
    ARG(0) = c->r[16];
    if (!ok) {
        c->r[5] = 0x5D; f_0886A6D4(c);
        ok = c->r[2] != 0;
    }
    if (!ok) {
        ARG(0) = c->r[16]; f_08861848(c);
        tail_s0_s1_tails472(c);
        return;
    }
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *B(c->r[17] + 5) = 0x10;
    ARG(0) = c->r[16];
    c->r[5] = 0x2A; f_088616EC(c);
    tail_s0_s1_tails472(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887C408(Cpu *c);

static void frame_s0_out_tails473(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* Two copies: (fighter): with +75 not negative just 0x08861848; at +194 = 2 the 0x13 step (+96 0x80000,
 * +104 0, 0x0887C408 with +337 and 0x225, the two bytes of the given table at +194 by 0x0886E3CC for the
 * fighter and its +92, then step 0x2E), otherwise 0x0886B144 (0x44), the next step at +7 with speeds
 * (-0x20000, 0x44000, 0, -0x4800), +73 set and step 0xD (s0, s1 and ra kept at +16, 0x20 frame). */
static void thrown_step_at(Cpu *c, uint32_t table, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        c->r[31] = b[0]; f_08861848(c);
    } else if ((uint32_t)S8(c->r[16] + 194) == 2) {
        *B(c->r[16] + 7) = 0x13;
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        *W(c->r[16] + 96) = 0x80000;
        *W(c->r[16] + 104) = 0;
        ARG(0) = c->r[16]; c->r[6] = 0x225;
        c->r[31] = b[1]; f_0887C408(c);
        c->r[17] = table;
        ARG(0) = (uint32_t)S8(c->r[16] + 194) + c->r[17];
        c->r[5] = *B(ARG(0));
        ARG(0) = c->r[16]; c->r[6] = 4;
        c->r[31] = b[2]; f_0886E3CC(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194) + c->r[17];
        c->r[6] = *B(ARG(0) + 1);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = c->r[6]; c->r[6] = 4;
        c->r[31] = b[3]; f_0886E3CC(c);
        ARG(0) = c->r[16]; c->r[5] = 0x2E;
        c->r[31] = b[4]; f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; c->r[5] = 0x44;
        c->r[31] = b[5]; f_0886B144(c);
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        *W(c->r[16] + 96) = 0xFFFE0000u;
        *W(c->r[16] + 100) = 0x44000;
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 108) = 0xFFFFB800u;
        *B(c->r[16] + 73) = 1;
        ARG(0) = c->r[16]; c->r[5] = 0xD;
        c->r[31] = b[6]; f_088616EC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): at step 0 +7 = 1, +696 and +235 cleared, +262 = 1, +644 = 3, 0x0886CA2C (fighter, 4), the
 * move 0x1D and +74 the side's byte at 0x08A83218; at step 1 +77 (cleared) gives +74 the side's byte at
 * 0x08A8321C, and once bit 7 of +75 is set +7 = 2 and the move +194 + 0x1E, else 0x08861848; at step 2
 * once bit 7 of +75 is set +262 cleared and 0x0886469C, else 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(08955E3C, steps_1d_1e_by_3218) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 1;
    if (c->r[5] == 0) {
        *B(c->r[16] + 7) = 1;
        *B(c->r[16] + 696) = 0;
        *B(c->r[16] + 235) = 0;
        c->r[5] = 3;
        *B(c->r[16] + 262) = 1;
        *B(c->r[16] + 644) = 3;
        ARG(0) = c->r[16];
        c->r[5] = 4; f_0886CA2C(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x1D; f_088616EC(c);
        c->r[5] = 0x08A83218u;
        ARG(0) = *B((uint32_t)S8(c->r[16] + 194) + c->r[5]);
        *B(c->r[16] + 74) = (uint8_t)ARG(0);
        frame_s0_out_tails473(c);
        return;
    }
    int one = c->r[5] == ARG(0);
    ARG(0) = 2;
    if (one) {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) {
            c->r[6] = 0x08A8321Cu;
            *B(c->r[16] + 77) = 0;
            ARG(0) = *B((uint32_t)S8(c->r[16] + 194) + c->r[6]);
            *B(c->r[16] + 74) = (uint8_t)ARG(0);
        }
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 194);
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = (ARG(0) + 0x1E) & 0xFFFF;
            ARG(0) = c->r[16]; f_088616EC(c);
        } else {
            ARG(0) = c->r[16]; f_08861848(c);
        }
        frame_s0_out_tails473(c);
        return;
    }
    if (c->r[5] != ARG(0)) { frame_s0_out_tails473(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        *B(c->r[16] + 262) = 0;
        ARG(0) = c->r[16]; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out_tails473(c);
}

/* (fighter): the same with its table at 0x08AA2F54. */
SFA_FUNC(0895500C, thrown_step_2f54) {
    static const uint32_t b[7] = { 0x08955030u, 0x0895506Cu, 0x0895508Cu, 0x089550ACu, 0x089550B8u,
                                   0x089550C8u, 0x08955108u };
    thrown_step_at(c, 0x08AA2F54u, b);
}



void f_0882196C(Cpu *c);
void f_088219B0(Cpu *c);
void f_08822D2C(Cpu *c);
void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_088632C4(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886DC3C(Cpu *c);
void f_08877258(Cpu *c);

static void frame_out_tails474(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails474(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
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
            frame_out_tails474(c);
            return;
        }
        out = S8(ARG(0) + 373) != 0 || (*H(ARG(0) + 362) & 0x8000) == 0;
    }
    if (out) {
        *B(ARG(0) + 7) = 3;
        c->r[5] = 0x37;
        c->r[31] = b[3]; f_088616EC(c);
        frame_out_tails474(c);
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
    frame_out_tails474(c);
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
        ARG(0) = c->r[16]; f_088632C4(c);
        if (c->r[2] != 0) { frame_s0_out_tails474(c); return; }
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = (uint32_t)S8(ARG(0) + 592);
        if (c->r[5] != 0) { *B(ARG(0) + 270) = 1; *B(ARG(0) + 592) = 0; }
        c->r[5] = 1;
        if (S8(c->r[16] + 76) != 0 && (uint32_t)S8(c->r[16] + 74) == c->r[5]) {
            *B(c->r[16] + 76) = 0;
            ARG(0) = c->r[16]; f_0886DC3C(c);
            ARG(0) = c->r[16]; f_08837098(c);
            if (S8(c->r[16] + 551) == 0) *B(c->r[16] + 551) = 0xFF;
            ARG(0) = 0xFFFFFFFFu;
            c->r[5] = 0x08A80000u;
            if (S8(c->r[16] + 193) != 0) {
                ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
                *H(c->r[16] + 82) = (uint16_t)ARG(0);
                go = (int16_t)ARG(0) == 0;
            } else {
                ARG(0) = c->r[16]; c->r[5] = 0x08A7E5C0u;
                f_08877258(c);
                go = c->r[2] != 0;
            }
        }
        if (!go) {
            ARG(0) = c->r[16]; f_08861848(c);
            frame_s0_out_tails474(c);
            return;
        }
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *B(c->r[16] + 262) = 0;
    c->r[5] = ((c->r[5] << 1) + 0xA) & 0xFFFF;
    ARG(0) = c->r[16]; f_088616EC(c);
    frame_s0_out_tails474(c);
}

/* (object, fighter): in the fighter's +338 phase (its own +7) it follows the fighter (+18, +22, facing,
 * shown) with the look from its +296 block (+10, or +11 with +3); a new look goes into +78 and starts
 * 0x0882196C from 0x08A7983C (with +3), 0x08A79930 (+386 negative) or 0x08A79630; the same look runs
 * 0x088219B0; no look clears +78; outside the phase +4 steps on. */
SFA_FUNC(08952604, follow_fighter_look) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 1) = 0;
    ARG(2) = (uint32_t)S8(ARG(1) + 338);
    ARG(3) = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) != ARG(3)) {
        ARG(1) = *B(ARG(0) + 4) + 1;
        *B(ARG(0) + 4) = (uint8_t)ARG(1);
        frame_out_tails474(c);
        return;
    }
    ARG(3) = *B(ARG(0) + 3);
    ARG(2) = (uint32_t)S8(*W(ARG(1) + 296) + (ARG(3) != 0 ? 11 : 10));
    c->r[8] = ARG(2);
    if (c->r[8] == 0) {
        *B(ARG(0) + 78) = 0;
        frame_out_tails474(c);
        return;
    }
    *H(ARG(0) + 18) = (uint16_t)S16(ARG(1) + 18);
    *H(ARG(0) + 22) = (uint16_t)S16(ARG(1) + 22);
    c->r[9] = *B(ARG(1) + 11);
    c->r[10] = 1;
    c->r[11] = (uint32_t)S8(ARG(0) + 78);
    *B(ARG(0) + 11) = (uint8_t)c->r[9];
    *B(ARG(0) + 1) = 1;
    if (ARG(2) == c->r[11]) {
        f_088219B0(c);
        frame_out_tails474(c);
        return;
    }
    *B(ARG(0) + 78) = (uint8_t)c->r[8];
    ARG(2) <<= 2;
    if (ARG(3) != 0) {
        ARG(1) = *W(ARG(2) + 0x08A7983Cu);
        f_0882196C(c);
    } else if (S8(ARG(1) + 386) < 0) {
        ARG(1) = *W(ARG(2) + 0x08A79930u);
        f_0882196C(c);
    } else {
        ARG(1) = *W(ARG(2) + 0x08A79630u);
        f_0882196C(c);
    }
    frame_out_tails474(c);
}

/* (fighter): the charge release with its table at 0x08A842F0. */
SFA_FUNC(08959730, charge_release_42f0) {
    static const uint32_t b[4] = { 0x08959808u, 0x0895981Cu, 0x08959830u, 0x08959848u };
    charge_release_at(c, 0x08A842F0u, b);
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
    f_08861848(c);
    if (S8(c->r[16] + 75) < 0) {
        ARG(0) = c->r[16]; f_0886469C(c);
        frame_s0_out_tails474(c);
        return;
    }
    if (S8(c->r[16] + 77) != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x25; c->r[6] = 3;
        f_08822D2C(c);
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
    frame_s0_out_tails474(c);
}



void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c);
void f_08822D2C(Cpu *c);
void f_08822EAC(Cpu *c);
void f_08822F54(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_0886E294(Cpu *c);
void f_0886EB48(Cpu *c);

static void tail_s0_s1_tails475(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* Two copies: (fighter): +543 2 and 0x08861848; a negative +77 is step 3 in the air (+96/+100 from the +194 rows of
 * the table and 12 bytes on, +104 -0x8000, +108 -0x6000); a +77 of 2 (cleared) a slide (+96 0x80000, +104
 * -0x8000); without +77 a +237 hit (cleared) sets +573 from 24 bytes on (by the 0x0886E294 pick with
 * +81, else +194), else the slide runs (+16 by +96 the facing way, slowed by +104 until it stops). */
static void slide_by_77_at(Cpu *c, uint32_t rows, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[16] = ARG(0);
    c->r[17] = 2;
    *W(c->r[29] + 24) = c->r[31];
    *B(c->r[16] + 543) = 2;
    c->r[31] = b[0]; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) < 0) {
        *B(c->r[16] + 7) = 3;
        *W(c->r[16] + 104) = 0xFFFF8000u;
        *W(c->r[16] + 108) = 0xFFFFA000u;
        ARG(0) = (uint32_t)S8(c->r[16] + 194) << 2;
        *W(c->r[16] + 96) = *W(ARG(0) + rows);
        *W(c->r[16] + 100) = *W(ARG(0) + rows + 0xC);
        tail_s0_s1_tails475(c);
        return;
    }
    if (ARG(0) == c->r[17]) {
        *B(c->r[16] + 77) = 0;
        *W(c->r[16] + 96) = 0x80000;
        *W(c->r[16] + 104) = 0xFFFF8000u;
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
    }
    if (ARG(0) == 0) {
        if (S8(c->r[16] + 237) != 0) {
            *B(c->r[16] + 237) = 0;
            ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886E294(c);
            c->r[5] = (uint32_t)S8(c->r[16] + 81);
            ARG(0) = c->r[5] != 0 ? c->r[2] : (uint32_t)S8(c->r[16] + 194);
            c->r[5] = rows + 0x18;
            *B(c->r[16] + 573) = (uint8_t)S8(ARG(0) + c->r[5]);
        } else {
            c->r[6] = *B(c->r[16] + 11);
            c->r[5] = *W(c->r[16] + 96);
            ARG(0) = *W(c->r[16] + 16);
            *W(c->r[16] + 16) = c->r[6] != 0 ? ARG(0) + c->r[5] : ARG(0) - c->r[5];
            ARG(0) = c->r[5] + *W(c->r[16] + 104);
            *W(c->r[16] + 96) = ARG(0);
            if ((int32_t)ARG(0) < 0) {
                *W(c->r[16] + 104) = 0;
                *W(c->r[16] + 96) = 0;
            }
        }
    }
    tail_s0_s1_tails475(c);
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

/* Two copies: (object, +88 the owner): unless paused (+37, +78 of 0x092E1228: 0x088215C4) it rides the
 * owner while the owner is in state 1/0/8 (else the next step at +4), its +0x52 count running down (its
 * end too): 0x088219B0, then placed at the owner plus the pair for +77 / 2 of the table (x turned, facing
 * from +76, flipped when the owner faces left) and 0x088215C4. */
static void ride_owner_at(Cpu *c, uint32_t table, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(0x092E1228u + 37);
    c->r[5] = (uint32_t)S8(0x092E1228u + 78);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] | c->r[5];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = b[2]; f_088215C4(c);
        tail_s0_s1_tails475(c);
        return;
    }
    c->r[17] = *W(c->r[16] + 88);
    int ride = S8(c->r[17] + 76) >= 0 && *B(c->r[17] + 4) == 1 && *B(c->r[17] + 5) == 0 && *B(c->r[17] + 6) == 8;
    if (ride) {
        ARG(0) = c->r[16] + 0x52;
        c->r[5] = (uint32_t)S8(ARG(0)) - 1;
        *B(ARG(0)) = (uint8_t)c->r[5];
        ride = (int8_t)c->r[5] >= 0;
    }
    if (!ride) {
        *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
        tail_s0_s1_tails475(c);
        return;
    }
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_088219B0(c);
    ARG(0) = (uint32_t)(int32_t)(int8_t)((int32_t)S8(c->r[16] + 77) >> 1);
    c->r[7] = table;
    c->r[6] = *B(c->r[17] + 11);
    ARG(0) = ARG(0) + ARG(0) + c->r[7];
    c->r[5] = (uint32_t)S8(c->r[16] + 76);
    if (c->r[6] != 0) {
        *B(c->r[16] + 11) = (uint8_t)(c->r[5] ^ 1);
        *H(c->r[16] + 18) = (uint16_t)((uint32_t)S16(c->r[17] + 18) - (uint32_t)S16(ARG(0)));
    } else {
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        *H(c->r[16] + 18) = (uint16_t)((uint32_t)S16(c->r[17] + 18) + (uint32_t)S16(ARG(0)));
    }
    c->r[17] = (uint32_t)S16(c->r[17] + 22) + (uint32_t)S16(ARG(0) + 2);
    *H(c->r[16] + 22) = (uint16_t)c->r[17];
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_088215C4(c);
    tail_s0_s1_tails475(c);
}

/* (fighter): the same as 0x088F9900 (batch 474) with a child of kind 0x25, +13 copied and +260 from
 * 0x08AA2BB4. */
SFA_FUNC(089ACD04, spawn_child_25_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    c->r[18] = 1;
    if ((uint32_t)S8(c->r[16] + 77) == c->r[18]) {
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        c->r[17] = 8;
        *H(c->r[16] + 82) = 8;
        ARG(0) = c->r[16]; c->r[5] = 0x25; c->r[6] = 4;
        f_08822D2C(c);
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
            *B(o + 13) = *B(s + 13);
            *H(o + 38) = (uint16_t)S16(s + 38);
            *W(o + 16) = *W(s + 16);
            *W(o + 88) = s;
            *W(o + 20) = *W(s + 20);
            *B(s + 536) = (uint8_t)(*B(s + 536) + 1);
            *B(o + 260) = (uint8_t)S8((uint32_t)S8(s + 194) + 0x08AA2BB4u);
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

/* (fighter): the same with its rows at 0x08AA2B6C. */
SFA_FUNC(089AC6E4, slide_by_77_b) {
    static const uint32_t b[2] = { 0x089AC704u, 0x089AC79Cu };
    slide_by_77_at(c, 0x08AA2B6Cu, b);
}

/* (fighter): the same making 0x73 objects. */
SFA_FUNC(08956D28, intro_phases_d) {
    static const uint32_t b[5] = { 0x08956D64u, 0x08956D94u, 0x08956DD8u, 0x08956E04u, 0x08956E58u };
    intro_spawn_at(c, 0x73, b);
}

/* (object): the ride with its pairs at 0x08A8442C. */
SFA_FUNC(0895B3B0, ride_owner_442c) {
    static const uint32_t b[3] = { 0x0895B440u, 0x0895B4C0u, 0x0895B4ECu };
    ride_owner_at(c, 0x08A8442Cu, b);
}

/* (fighter): +171 clear, +12 -1, the 39-word table of 0x08A840F0 copied to its +416 block, 0x0886EB48
 * (0x15, 0x08A8418C), +86 from +337 and +164 1; in mode 0 (+56 of 0x092E1228) without +373 and with both
 * buttons 0xC0 held it takes the 0x08A8359C move (+0x3D8) and two 0x15 children (+78 0 / 1, kept at +40
 * / +44); then +0x3DC 0x08A8353C. */
SFA_FUNC(08957B00, setup_two_kind15) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 171) = 0;
    *B(c->r[16] + 12) = 0xFF;
    ARG(0) = *W(c->r[16] + 416);
    c->r[5] = 0x08A840F0u;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = c->r[16] + 0x3D8;
    *W(c->r[29] + 24) = c->r[31];
    for (c->r[6] = 0; c->r[6] < 0x27; c->r[6]++) {
        c->r[7] = *W(c->r[5]);
        *W(ARG(0)) = c->r[7];
        c->r[5] += 4;
        ARG(0) += 4;
    }
    ARG(0) = c->r[16]; c->r[5] = 0x15; c->r[6] = 0x08A8418Cu;
    f_0886EB48(c);
    *H(c->r[16] + 86) = (uint16_t)S8(c->r[16] + 337);
    c->r[5] = 1;
    *W(c->r[16] + 164) = 1;
    if (S8(c->r[16] + 373) == 0 && S16(0x092E1228u + 56) == 0 && (*H(c->r[16] + 362) & 0xC0) == 0xC0) {
        *W(c->r[17]) = 0x08A8359Cu;
        ARG(0) = 0x15; c->r[5] = 0;
        f_08822F54(c);
        ARG(0) = c->r[2];
        c->r[5] = ARG(0);
        if (ARG(0) != 0) {
            *B(c->r[5] + 78) = 0;
            *W(c->r[5] + 88) = c->r[16];
            *W(c->r[16] + 40) = c->r[5];
            *H(c->r[5] + 86) = (uint16_t)S8(c->r[16] + 337);
            *W(c->r[5] + 164) = *W(c->r[16] + 164);
            ARG(0) = 0x15; c->r[5] = 0;
            f_08822F54(c);
            ARG(0) = c->r[2];
            c->r[5] = 1;
            if (ARG(0) != 0) {
                *B(ARG(0) + 78) = 1;
                *W(ARG(0) + 88) = c->r[16];
                *W(c->r[16] + 44) = ARG(0);
                *H(ARG(0) + 86) = (uint16_t)S8(c->r[16] + 337);
                c->r[5] = *W(c->r[16] + 164);
                *W(ARG(0) + 164) = c->r[5];
            }
        }
    }
    ARG(0) = 0x08A8353Cu;
    *W(c->r[17] + 4) = ARG(0);
    tail_s0_s1_tails475(c);
}



void f_088215C4(Cpu *c);
void f_088231C8(Cpu *c);
void f_0887CA88(Cpu *c);
void f_0887CAF4(Cpu *c);

static void tail_s0_s1_tails476(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (sprite, +88 its owner): set up from the owner's look (+24), shown on layer 2, with 0x0887CA88 /
 * 0x0887CAF4; then (unless paused by +37 of 0x092E1228) each time its +82 wait runs out it restarts
 * (+32 back to +34) and, while its script (+100 bit 0x80 for look 2, else the owner's +4 word being a
 * 0x0107.. / 0x01000700 command) runs, 0x0887CA88 / 0x0887CAF4 again, else step 2; otherwise +32 on; drawn
 * by 0x088215C4 while the owner's +1 is set; later steps 0x088231C8. */
SFA_FUNC(089AFC34, script_sprite_step) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 88);
    if (ARG(0) == 0) {
        *B(c->r[16] + 4) = 1;
        *B(c->r[16] + 9) = 2;
        *B(c->r[16] + 12) = 0xFF;
        c->r[5] = *H(c->r[17] + 24);
        *H(c->r[16] + 24) = (uint16_t)c->r[5];
        ARG(0) = c->r[16]; f_0887CA88(c);
        ARG(0) = c->r[16]; c->r[5] = c->r[2];
        f_0887CAF4(c);
        tail_s0_s1_tails476(c);
        return;
    }
    if (ARG(0) != 1) {
        ARG(0) = c->r[16]; f_088231C8(c);
        tail_s0_s1_tails476(c);
        return;
    }
    int restart = 0;
    if (S8(0x092E1228u + 37) == 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        restart = (int16_t)ARG(0) < 0;
    }
    if (restart) {
        ARG(0) = (uint32_t)S16(c->r[16] + 34);
        *H(c->r[16] + 82) = 0;
        c->r[5] = *B(c->r[16] + 3);
        *H(c->r[16] + 32) = (uint16_t)ARG(0);
        int run;
        if (c->r[5] == 2) {
            run = (*B(*W(c->r[16] + 100)) & 0x80) == 0;
        } else {
            ARG(0) = *W(c->r[17] + 4);
            run = (ARG(0) & 0xFFFFFF00u) == 0x01000700u || (ARG(0) & 0xFFFF0000u) == 0x01070000u;
        }
        if (!run) {
            ARG(0) = 2;
            *B(c->r[16] + 4) = 2;
            tail_s0_s1_tails476(c);
            return;
        }
        ARG(0) = c->r[16]; f_0887CA88(c);
        ARG(0) = c->r[16]; c->r[5] = c->r[2];
        f_0887CAF4(c);
    } else {
        ARG(0) = (uint32_t)S16(c->r[16] + 32) + 1;
        *H(c->r[16] + 32) = (uint16_t)ARG(0);
    }
    c->r[17] = *B(c->r[17] + 1);
    if (c->r[17] != 0) { ARG(0) = c->r[16]; f_088215C4(c); }
    tail_s0_s1_tails476(c);
}



void f_08821368(Cpu *c);
void f_08821424(Cpu *c);
void f_0882196C(Cpu *c);
void f_088219B0(Cpu *c);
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

/* (fighter): the CPU intro with the 0x08A8324C picks, 0x08A8325C actions and 0x08A83268 moves. */
SFA_FUNC(089568A0, cpu_intro_b) {
    static const uint32_t ra[6] = { 0x089568D8u, 0x08956914u, 0x08956954u, 0x089569BCu, 0x089569F0u, 0x08956A40u };
    cpu_intro_steps(c, 0x08A8324Cu, 0x08A8325Cu, 0x08A83268u, ra);
}

/* (piece, +88 its owner): while the owner's +338 is its +7 kind: at rest it follows the owner's +77
 * frame (offsets from 0x08A7E9A8, its look from 0x08A7983C on a change) or, when +77 clears, is thrown
 * (+5 1, 4 across by the facing, 1 up, -0x6000, +132 the owner's floor); thrown it flies, bouncing once
 * at the floor (half back up, +134), then lands (+4 on, the owner's +656 clear), +82 down with
 * 0x088219B0; drawn by 0x08821424 on even +82; another kind moves +4 on (s0 and ra kept at +16). */
SFA_FUNC(089529CC, owner_piece_throw) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 88);
    c->r[5] = *B(c->r[16] + 7);
    c->r[6] = (uint32_t)S8(ARG(0) + 338);
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[6] != c->r[5]) {
        ARG(0) = *B(c->r[16] + 4) + 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        goto out;
    }
    c->r[6] = *B(c->r[16] + 5);
    if (c->r[6] != 0) {
        c->r[5] = *W(c->r[16] + 16);
        c->r[6] = *W(c->r[16] + 96);
        c->r[7] = *W(c->r[16] + 20);
        c->r[5] += c->r[6];
        c->r[8] = *W(c->r[16] + 100);
        *W(c->r[16] + 16) = c->r[5];
        c->r[5] = *W(c->r[16] + 104);
        c->r[7] += c->r[8];
        c->r[9] = *W(c->r[16] + 108);
        *W(c->r[16] + 20) = c->r[7];
        c->r[5] = c->r[6] + c->r[5];
        *W(c->r[16] + 96) = c->r[5];
        c->r[6] = c->r[8] + c->r[9];
        *W(c->r[16] + 100) = c->r[6];
        if ((int32_t)c->r[6] < 0) {
            c->r[5] = (uint32_t)S16(c->r[16] + 132);
            c->r[7] = (uint32_t)S16(c->r[16] + 22);
            c->r[7] = (int32_t)c->r[5] < (int32_t)c->r[7];
            if (c->r[7] == 0) {
                *H(c->r[16] + 22) = (uint16_t)c->r[5];
                c->r[5] = (uint32_t)S8(c->r[16] + 134);
                *H(c->r[16] + 20) = 0;
                if (c->r[5] == 0) {
                    ARG(0) = (uint32_t)((int32_t)(0 - c->r[6]) >> 1);
                    c->r[5] += 1;
                    *W(c->r[16] + 100) = ARG(0);
                    *B(c->r[16] + 134) = (uint8_t)c->r[5];
                } else {
                    c->r[5] = *B(c->r[16] + 4) + 1;
                    *B(c->r[16] + 4) = (uint8_t)c->r[5];
                    *B(ARG(0) + 656) = 0;
                }
            }
        }
        c->r[5] = (uint32_t)S16(c->r[16] + 82) - 1;
        ARG(0) = c->r[16];
        *H(c->r[16] + 82) = (uint16_t)c->r[5];
        f_088219B0(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 82);
    } else {
        c->r[5] = (uint32_t)S8(ARG(0) + 77);
        if (c->r[5] == 0) {
            c->r[5] = c->r[6] + 1;
            *B(c->r[16] + 5) = (uint8_t)c->r[5];
            *B(c->r[16] + 134) = 0;
            c->r[5] = *B(c->r[16] + 11);
            c->r[6] = c->r[5] != 0 ? 0xFFFC0000u : 0x40000;
            *W(c->r[16] + 96) = c->r[6];
            *W(c->r[16] + 104) = 0;
            c->r[5] = 0x10000;
            c->r[6] = 0xFFFFA000u;
            *W(c->r[16] + 100) = c->r[5];
            *W(c->r[16] + 108) = c->r[6];
            ARG(0) = (uint32_t)S16(ARG(0) + 132);
            *H(c->r[16] + 132) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)S16(c->r[16] + 82);
        } else {
            c->r[5] = (c->r[5] - 13) << 2;
            c->r[6] = c->r[5] + 0x08A7E9A8u;
            c->r[7] = (uint32_t)S16(ARG(0) + 22);
            c->r[5] = (uint32_t)S16(c->r[6] + 2);
            *H(c->r[16] + 22) = (uint16_t)(c->r[7] + c->r[5]);
            c->r[7] = *B(ARG(0) + 11);
            *B(c->r[16] + 11) = (uint8_t)c->r[7];
            c->r[5] = (uint32_t)S16(ARG(0) + 18);
            c->r[6] = (uint32_t)S16(c->r[6]);
            c->r[5] = c->r[7] != 0 ? c->r[5] - c->r[6] : c->r[5] + c->r[6];
            *H(c->r[16] + 18) = (uint16_t)c->r[5];
            ARG(0) = (uint32_t)S8(ARG(0) + 77);
            c->r[5] = (uint32_t)S8(c->r[16] + 78);
            if (ARG(0) != c->r[5]) {
                *B(c->r[16] + 78) = (uint8_t)ARG(0);
                ARG(0) = (uint32_t)S8(c->r[16] + 78);
                c->r[5] = *W((ARG(0) << 2) + 0x08A7983Cu);
                ARG(0) = c->r[16]; f_0882196C(c);
            }
            ARG(0) = (uint32_t)S16(c->r[16] + 82);
        }
    }
    ARG(0) &= 1;
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08821424(c); }
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08957704(Cpu *c);

/* A fighter step with a fixed move: fn (fighter, move) from a 0x20 frame. */
static void move_call(Cpu *c, uint32_t move, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = move; c->r[31] = back; fn(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 0x08957704 with 0x16. */
SFA_FUNC(08957314, edcc_call_16) { move_call(c, 0x16, f_08957704, 0x08957324u); }

/* (obj): 0x08957704 with the object's +3 + 0x11. */
SFA_FUNC(089576E4, edcc_call_by_kind) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 3);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) += 0x11; f_08957704(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): kind 1 (+9) and 0x08957704 with 0x1A. */
SFA_FUNC(08957330, kind1_then_7704) {
    c->r[29] -= 0x20;
    ARG(1) = 1;
    *B(ARG(0) + 9) = (uint8_t)ARG(1);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x1A; f_08957704(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_08864740(Cpu *c);
void f_0886D678(Cpu *c);
void f_08876520(Cpu *c);
void f_08952000(Cpu *c);
void f_089521DC(Cpu *c);
void f_08954694(Cpu *c);
void f_08957628(Cpu *c);
void f_08957F0C(Cpu *c);
void f_08957F94(Cpu *c);
void f_089582A4(Cpu *c);
void f_08958360(Cpu *c);
void f_0895A644(Cpu *c);
void f_0895A6B0(Cpu *c);
void f_089AB468(Cpu *c);
void f_089AEAA0(Cpu *c);
void f_089AECC4(Cpu *c);
void f_089AF87C(Cpu *c);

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

/* By the object's state byte (+at, read signed or not into a1): zero runs first, else next (from a
 * 0x20 frame). */
static void by_state(Cpu *c, uint32_t at, int sgn, void (*first)(Cpu *), uint32_t b1,
                     void (*next)(Cpu *), uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = sgn ? (uint32_t)S8(ARG(0) + at) : *B(ARG(0) + at);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) { c->r[31] = b1; first(c); }
    else { c->r[31] = b2; next(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* By the object's +75 sign: negative sets its step (+4) to 2, otherwise fn runs. */
static void by_75_or_step2(Cpu *c, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int live = (int32_t)c->r[5] >= 0;
    c->r[5] = 2;
    if (live) { c->r[31] = back; fn(c); }
    else *B(ARG(0) + 4) = (uint8_t)c->r[5];
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* By the fighter's +254: 0 when clear, else fn's result. */
static void if_254(Cpu *c, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 254);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) c->r[2] = 0;
    else { c->r[31] = back; fn(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* By the fighter's +192: 2 runs on2, anything else other (a2 left 2). */
static void by_192_is_2(Cpu *c, void (*on2)(Cpu *), uint32_t b1, void (*other)(Cpu *), uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 192);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == c->r[6]) { c->r[31] = b1; on2(c); }
    else { c->r[31] = b2; other(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* +696 set to 1, then by the state byte (+at, a2): zero runs first, else next. */
static void mark_696_by(Cpu *c, uint32_t at, int sgn, void (*first)(Cpu *), uint32_t b1,
                        void (*next)(Cpu *), uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[6] = sgn ? (uint32_t)S8(ARG(0) + at) : *B(ARG(0) + at);
    c->r[5] = 1;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 696) = (uint8_t)c->r[5];
    if (c->r[6] == 0) { c->r[31] = b1; first(c); }
    else { c->r[31] = b2; next(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 0x0895A644 then 0x0895A6B0. */
SFA_FUNC(0895A684, steps_a644_a6b0) { two_steps(c, f_0895A644, 0x0895A698u, f_0895A6B0, 0x0895A6A0u); }

/* (obj): 0x08954694, or 0x08864740 once its owner is gone (+75 negative). */
SFA_FUNC(08954714, by_75_4694_or_4740) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) { f_08864740(c); }
    else { f_08954694(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 0x08957628, or step 2 once its owner is gone (+75 negative). */
SFA_FUNC(08957654, d7628_or_step2) { by_75_or_step2(c, f_08957628, 0x08957680u); }

/* (obj): first 0x08957F94, then 0x08957F0C. */
SFA_FUNC(08957F58, state7_7f94_7f0c) { by_state(c, 7, 0, f_08957F94, 0x08957F74u, f_08957F0C, 0x08957F88u); }

/* (obj): +696 cleared, then first 0x089582A4, then 0x0886D678. */
SFA_FUNC(08958268, state7_82a4_d678) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 696) = 0;
    if (ARG(1) == 0) { f_089582A4(c); }
    else { f_0886D678(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x089521DC when +192 is 2, else 0x08952000. */
SFA_FUNC(08951FC0, by_192_21dc_2000) { by_192_is_2(c, f_089521DC, 0x08951FE0u, f_08952000, 0x08951FF4u); }

/* (obj): +696 set, then first 0x08958360, then 0x0886D678. */
SFA_FUNC(08958320, mark_state7_8360_d678) { mark_696_by(c, 7, 0, f_08958360, 0x08958340u, f_0886D678, 0x08958354u); }

/* (fighter): 0x089AB468 when +254 is set, else 0. */
SFA_FUNC(089AB430, if_254_b468) { if_254(c, f_089AB468, 0x089AB44Cu); }

/* (fighter): 0x089AECC4 when +192 is 2, else 0x089AEAA0. */
SFA_FUNC(089AEA60, by_192_ecc4_eaa0) { by_192_is_2(c, f_089AECC4, 0x089AEA80u, f_089AEAA0, 0x089AEA94u); }

/* (obj): 0x089AF87C when +3 is set, then 0x08876520. */
SFA_FUNC(089AF558, kind_f87c_then_6520) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 3);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) { ARG(0) = c->r[16]; f_089AF87C(c); }
    ARG(0) = c->r[16]; f_08876520(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_08951444(Cpu *c);
void f_0895A644(Cpu *c);
void f_0895A71C(Cpu *c);
void f_0895B3B0(Cpu *c);
void f_0895B7B4(Cpu *c);
void f_089ABE3C(Cpu *c);
void f_089ABE88(Cpu *c);
void f_089AC1FC(Cpu *c);
void f_089ACAE0(Cpu *c);

/* check (obj); a non-zero result runs yes (obj), zero runs no (obj) (s0 at +16, ra at +20). */
static void check_then(Cpu *c, void (*check)(Cpu *), uint32_t b0, void (*yes)(Cpu *), uint32_t b1,
                       void (*no)(Cpu *), uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b0; check(c);
    ARG(0) = c->r[16];
    if (c->r[2] != 0) { c->r[31] = b1; yes(c); }
    else { c->r[31] = b2; no(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* check (obj); a negative result runs neg (obj), otherwise the fighter's 0x08861848. */
static void sign_then(Cpu *c, void (*check)(Cpu *), uint32_t b0, void (*neg)(Cpu *), uint32_t b1,
                      uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b0; check(c);
    ARG(0) = c->r[16];
    if ((int32_t)c->r[2] < 0) { c->r[31] = b1; neg(c); }
    else { c->r[31] = b2; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* When the parent's (+88) +76 is set: the state (+5) on, +82 the time and fn. */
static void on_parent_76(Cpu *c, uint32_t time, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    c->r[5] = (uint32_t)S8(c->r[5] + 76);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 5) + 1;
        c->r[6] = time;
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
        c->r[5] = ARG(0) + 0x52;
        *B(c->r[5]) = (uint8_t)c->r[6];
        c->r[31] = back; fn(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 0x0895A644; once its +96 goes negative the state (+7) steps on; then 0x08861848. */
SFA_FUNC(089590B4, a644_then_step7) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0895A644(c);
    ARG(0) = *W(c->r[16] + 96);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7) + 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): on the parent's +76, 60 frames of 0x0895B3B0. */
SFA_FUNC(0895B370, on_parent_60) { on_parent_76(c, 0x3C, f_0895B3B0, 0x0895B3A4u); }

/* (obj): on the parent's +76, 120 frames of 0x0895B7B4. */
SFA_FUNC(0895B774, on_parent_120) { on_parent_76(c, 0x78, f_0895B7B4, 0x0895B7A8u); }

/* (obj): 0x089ABE3C when 0x089ABE88 is negative, else 0x08861848. */
SFA_FUNC(089ABDF8, sign_be88) { sign_then(c, f_089ABE88, 0x089ABE0Cu, f_089ABE3C, 0x089ABE2Cu, 0x089ABE1Cu); }

/* (obj): 0x089AC1FC when 0x08862004 says so, else 0x08861848. */
SFA_FUNC(089AC2A8, check_62004_c1fc) { check_then(c, f_08862004, 0x089AC2BCu, f_089AC1FC, 0x089AC2CCu, f_08861848, 0x089AC2DCu); }

/* (fighter): with +77 clear, state 2 (+7) and +73 set; then 0x08951444 and 0x08861848. */
SFA_FUNC(0895130C, state2_if_77) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = 2; c->r[5] = 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = (uint8_t)c->r[5];
    }
    ARG(0) = c->r[16]; f_08951444(c);
    ARG(0) = c->r[16]; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): state 1 (+7) and 0x089ACAE0 once the owner is gone (+75 negative), else x (+18) moved by
 * +77 and 0x08861848. */
SFA_FUNC(089ACA98, gone_or_drift) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int live = (int32_t)ARG(1) >= 0;
    ARG(1) = 1;
    if (!live) {
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        f_089ACAE0(c);
    } else {
        ARG(2) = (uint32_t)S16(ARG(0) + 18);
        ARG(3) = (uint32_t)S8(ARG(0) + 77);
        ARG(2) += ARG(3);
        *H(ARG(0) + 18) = (uint16_t)ARG(2);
        f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its +83 counter, when set, counted down; every fourth step 0x0895A71C with 4. */
SFA_FUNC(0895A6D0, counter_83_every_4) {
    c->r[29] -= 0x20;
    ARG(1) = ARG(0) + 0x52;
    ARG(2) = (uint32_t)(int32_t)(int8_t)*B(ARG(1) + 1);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) += 1;
    if (ARG(2) != 0) {
        ARG(2) = (uint32_t)S8(ARG(1)) - 1;
        *B(ARG(1)) = (uint8_t)ARG(2);
        ARG(1) = ARG(2) & 3;
        if (ARG(1) == 0) { ARG(1) = 4; f_0895A71C(c); }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_08864888(Cpu *c);
void f_0886D440(Cpu *c);
void f_0887C614(Cpu *c);
void f_089524C4(Cpu *c);
void f_08952604(Cpu *c);
void f_08956840(Cpu *c);
void f_08956880(Cpu *c);
void f_089AF94C(Cpu *c);

/* A fighter's step that runs 0x0886D440 and 0x088370D8 and then move 0x2B (0x2F with +73). */
static void move_2b_or_2f(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3, int mask) {
    c->r[31] = b1; f_0886D440(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f_088370D8(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 73);
    ARG(0) = c->r[5] != 0 ? 0x2F : 0x2B;
    c->r[5] = mask ? ARG(0) & 0xFFFF : ARG(0);
    ARG(0) = c->r[16]; c->r[31] = b3; f_0886163C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* State 1 (+7), then move 0x2B / 0x2F. */
static void state1_move_2b(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16];
    move_2b_or_2f(c, b1, b2, b3, 1);
}

/* An effect started from its owner: +4 1, +24 from the owner's, the character byte (+338) at +ch,
 * +12..+14 copied, +78 cleared, then fn. */
static void effect_from_owner(Cpu *c, uint32_t ch, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= 0x20;
    c->r[6] = 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[6];
    c->r[6] = *H(c->r[5] + 24);
    *H(ARG(0) + 24) = (uint16_t)c->r[6];
    c->r[6] = (uint32_t)S8(c->r[5] + 338);
    *B(ARG(0) + ch) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)S8(c->r[5] + 12);
    *B(ARG(0) + 12) = (uint8_t)c->r[6];
    c->r[6] = *B(c->r[5] + 13);
    *B(ARG(0) + 13) = (uint8_t)c->r[6];
    c->r[6] = *B(c->r[5] + 14);
    *B(ARG(0) + 78) = 0;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 14) = (uint8_t)c->r[6];
    c->r[31] = back; fn(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): state 1, then move 0x2B / 0x2F. */
SFA_FUNC(08951E8C, state1_move_2b_f) { state1_move_2b(c, 0x08951EACu, 0x08951EB4u, 0x08951ED0u); }

/* (effect, owner): started from the owner (character at +7), then 0x08952604. */
SFA_FUNC(089525B8, effect_from_owner_a) { effect_from_owner(c, 7, f_08952604, 0x089525F8u); }

/* (effect, owner): started from the owner (character at +3), then 0x089AF94C. */
SFA_FUNC(089AF900, effect_from_owner_b) { effect_from_owner(c, 3, f_089AF94C, 0x089AF940u); }

/* (obj): 0x08864888 when 0x089524C4 is negative and the object is at or below its floor (+132 >=
 * +22), else 0x08861848. */
SFA_FUNC(089523EC, land_or_61848) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_089524C4(c);
    int land = 0;
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        land = ARG(0) == 0;
    }
    ARG(0) = c->r[16];
    if (land) { f_08864888(c); }
    else { f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x08956880; above its floor (+132 < +22) 0x08956840, else +73 cleared, y set to the floor,
 * 0x0887C614 and 0x0886469C. */
SFA_FUNC(08955308, fall_to_floor) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08956880(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] != 0) { ARG(0) = c->r[16]; f_08956840(c); }
    else {
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[16]; f_0887C614(c);
        ARG(0) = c->r[16]; f_0886469C(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886D440(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887C614(Cpu *c);
void f_08956840(Cpu *c);
void f_08956880(Cpu *c);
void f_0895A644(Cpu *c);
void f_0898EC4C(Cpu *c);
void f_0899311C(Cpu *c);

/* The state (+7) on, 0x0886D440 and 0x088370D8, then move 0x2B, or 0x2F with +73 (each call from
 * its own return address). */
static void step7_2b_2f(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b2b, uint32_t b2f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[31] = b1; f_0886D440(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f_088370D8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 73);
    int alt = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (alt) { c->r[5] = 0x2F; c->r[31] = b2f; f_0886163C(c); }
    else { c->r[5] = 0x2B; c->r[31] = b2b; f_0886163C(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with +96 negative state 6 (+7) and move 0x17 + +194 (0x088616EC); else 0x08956840 and
 * 0x08861848. */
SFA_FUNC(089557B4, by_96_move17) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 96);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 6;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = (ARG(0) + 0x17) & 0xFFFF;
        ARG(0) = c->r[16]; f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; f_08956840(c);
        ARG(0) = c->r[16]; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the state on, then move 0x2B / 0x2F. */
SFA_FUNC(089598FC, step7_2b_2f_f) { step7_2b_2f(c, 0x0895991Cu, 0x08959924u, 0x0895993Cu, 0x0895994Cu); }

/* (obj): 1 after 0x0898EC4C when 0x0899311C is set and 0x092E1228's +56 is 3, else 0. */
SFA_FUNC(0898F1EC, check_311c_ec4c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0899311C(c);
    int go = 0;
    c->r[5] = 0x092E0000u;
    if (c->r[2] != 0) {
        c->r[5] = (uint32_t)S16(0x092E1228u + 56);
        ARG(0) = 3;
        go = c->r[5] == ARG(0);
    }
    if (go) {
        ARG(0) = c->r[16]; f_0898EC4C(c);
        c->r[2] = 1;
    } else c->r[2] = 0;
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x08956880; above its floor 0x08956840, else +73 / +262 cleared, 0x0887C614, y at the
 * floor and 0x0886469C. */
SFA_FUNC(0895437C, fall_to_floor_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08956880(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_08956840(c); }
    else {
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; f_0887C614(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 262) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[16]; f_0886469C(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x0895A644; once +96 turns negative the state (+7) on; 0x08861848 while +77 is clear;
 * then 0x0886E3CC (obj, 9, 4). */
SFA_FUNC(0895A118, a644_step7_e3cc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0895A644(c);
    ARG(0) = *W(c->r[16] + 96);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7) + 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    int set = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!set) { f_08861848(c); ARG(0) = c->r[16]; }
    c->r[5] = 9;
    c->r[6] = 4; f_0886E3CC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0887C614(Cpu *c);
void f_0895A43C(Cpu *c);
void f_089ABE3C(Cpu *c);
void f_089ABE88(Cpu *c);
void f_089AC1FC(Cpu *c);

/* check (obj) negative runs neg; otherwise once the owner is gone state 3 (+7) and move 0x21, else
 * 0x08861848. */
static void sign_gone_move21(Cpu *c, void (*check)(Cpu *), uint32_t b0, void (*neg)(Cpu *), uint32_t b1,
                             uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b0; check(c);
    if ((int32_t)c->r[2] < 0) { ARG(0) = c->r[16]; c->r[31] = b1; neg(c); }
    else {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        int live = (int32_t)ARG(0) >= 0;
        ARG(0) = 3;
        if (!live) {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x21; c->r[31] = b2; f_0886163C(c);
        } else { ARG(0) = c->r[16]; c->r[31] = b3; f_08861848(c); }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* By +192 2 fn2, else the state handler (+7, table at tab) and after. */
static void by_192_table(Cpu *c, void (*fn2)(Cpu *), uint32_t b2, uint32_t tab, uint32_t b1,
                         void (*after)(Cpu *), uint32_t b3) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 192);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == c->r[6]) { ARG(0) = c->r[16]; c->r[31] = b2; fn2(c); }
    else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = tab;
        ARG(0) <<= 2;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        ARG(0) = c->r[16];
        c->r[31] = b1; rt_call_indirect(c, c->r[5]);
        ARG(0) = c->r[16]; c->r[31] = b3; after(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): with 0x089ABE88 negative it lands: y at the floor, +73 cleared, +20 cleared, 0x0887C614
 * and 0x0886469C; else 0x08861848. */
SFA_FUNC(089ABBB4, land_and_free) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_089ABE88(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *B(c->r[16] + 73) = 0;
        ARG(0) = 0;
        *H(c->r[16] + 20) = (uint16_t)ARG(0);
        ARG(0) = c->r[16]; f_0887C614(c);
        ARG(0) = c->r[16]; f_0886469C(c);
    } else { ARG(0) = c->r[16]; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x089ABE3C when 0x089ABE88 is negative, else gone / 0x08861848. */
SFA_FUNC(089ABD90, sign_be88_gone) { sign_gone_move21(c, f_089ABE88, 0x089ABDA4u, f_089ABE3C, 0x089ABDE8u, 0x089ABDC8u, 0x089ABDD8u); }

/* (fighter): 0x0895A43C at +192 2, else its state handler (0x08A84340) and 0x0886DDCC. */
SFA_FUNC(0895A178, by_192_table_4340) { by_192_table(c, f_0895A43C, 0x0895A1CCu, 0x08A84340u, 0x0895A1B4u, f_0886DDCC, 0x0895A1BCu); }

/* (obj): 0x089AC1FC on 0x08862004; else once the owner is gone state 4 (+7), +235 cleared and move
 * 0x21, or 0x08861848. */
SFA_FUNC(089AC23C, land_or_gone_move21_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; f_089AC1FC(c); }
    else {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        int live = (int32_t)ARG(0) >= 0;
        ARG(0) = 4;
        if (!live) {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *B(c->r[16] + 235) = 0;
            ARG(0) = c->r[16];
            c->r[5] = 0x21; f_0886163C(c);
        } else { ARG(0) = c->r[16]; f_08861848(c); }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_088370D8(Cpu *c);
void f_088616EC(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886D468(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887D144(Cpu *c);
void f_08954750(Cpu *c);
void f_08956840(Cpu *c);
void f_08956880(Cpu *c);

/* (obj): 0x08956880; above its floor 0x08956840, else y at the floor, +262 / +73 / +20 cleared,
 * 0x0887C614 and 0x0886469C. */
SFA_FUNC(08955944, fall_to_floor_c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08956880(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] != 0) { ARG(0) = c->r[16]; f_08956840(c); }
    else {
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = 0;
        *B(c->r[16] + 262) = 0;
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 20) = (uint16_t)ARG(0);
        ARG(0) = c->r[16]; f_0887C614(c);
        ARG(0) = c->r[16]; f_0886469C(c);
    }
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
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    ARG(0) = c->r[16]; f_0887D144(c);
    ARG(0) = 0xFFFFA000u;
    *W(c->r[16] + 104) = ARG(0);
    ARG(0) = c->r[16]; f_08954750(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x29) & 0xFFFF;
    f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08821330(Cpu *c);
void f_08821424(Cpu *c);
void f_088219B0(Cpu *c);
void f_08861848(Cpu *c);
void f_08864888(Cpu *c);
void f_08953F34(Cpu *c);
void f_08956840(Cpu *c);
void f_08956880(Cpu *c);
void f_0895A644(Cpu *c);
void f_0895A6B0(Cpu *c);

/* (obj): 0x08956840 and 0x08956880; its +0x337 timer down to 0 runs 0x08953F34, as does reaching
 * the floor. */
SFA_FUNC(08953EC0, timer_337_3f34) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08956840(c);
    ARG(0) = c->r[16]; f_08956880(c);
    c->r[5] = c->r[16] + 0x334;
    ARG(0) = (uint32_t)S8(c->r[5] + 3);
    int zero = ARG(0) == 0;
    ARG(0) -= 1;
    if (!zero) {
        c->r[6] = ARG(0) << 24;
        *B(c->r[5] + 3) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08953F34(c); }
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08953F34(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x0895A6B0; falling at or below the floor it lands (y at the floor, +20 / +73 cleared)
 * into 0x08864888, else 0x08861848. */
SFA_FUNC(08958450, a6b0_land_4888) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0895A6B0(c);
    ARG(0) = *W(c->r[16] + 100);
    int land = 0;
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[6] = ARG(0) & 0xFFFF;
        c->r[5] &= 0xFFFF;
        c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
        land = c->r[5] == 0;
    }
    if (land) {
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; f_08864888(c);
    } else { ARG(0) = c->r[16]; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x0895A644; within -64..448 of the nearest it is moved and freed, else the state (+4)
 * steps on. */
SFA_FUNC(0895AE70, near_move_free) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0895A644(c);
    ARG(0) = c->r[16]; f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    c->r[5] = (uint32_t)S16(c->r[2] + 18);
    ARG(0) = ARG(0) - c->r[5] + 0x40;
    ARG(0) = (uint32_t)(int32_t)(int16_t)ARG(0) & 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < 513;
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; f_088219B0(c);
        ARG(0) = c->r[16]; f_08821424(c);
    } else {
        ARG(0) = *B(c->r[16] + 4) + 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c);
void f_08861848(Cpu *c);
void f_0886B058(Cpu *c);
void f_0887E520(Cpu *c);
void f_088823E0(Cpu *c);
void f_08952558(Cpu *c);
void f_0895A6B0(Cpu *c);
void f_089ADC14(Cpu *c);
void f_089ADC84(Cpu *c);
void f_089ADE08(Cpu *c);
void f_089ADE7C(Cpu *c);

/* Falling with any of the buttons mask held (+760 | +762): with +290 bits 0..1, the partner (+92)
 * out of play and 0x0886B058 (fighter, move) the special (fn_yes), otherwise fn_no. */
static void fall_special(Cpu *c, uint32_t mask, uint32_t move, void (*fn_yes)(Cpu *), uint32_t b1,
                         void (*fn_no)(Cpu *), uint32_t b2, uint32_t b0) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 100);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = *H(c->r[16] + 760);
        c->r[5] = *H(c->r[16] + 762);
        ARG(0) = (ARG(0) | c->r[5]) & mask;
        if (ARG(0) != 0) {
            c->r[5] = *H(c->r[16] + 290) & 3;
            ARG(0) = *W(c->r[16] + 92);
            int yes = 0;
            if (c->r[5] != 0) {
                ARG(0) = (uint32_t)S8(ARG(0) + 238);
                int busy = ARG(0) != 0;
                ARG(0) = c->r[16];
                if (!busy) {
                    c->r[5] = move; c->r[31] = b0; f_0886B058(c);
                    yes = c->r[2] != 0;
                }
            }
            ARG(0) = c->r[16];
            if (yes) { c->r[31] = b1; fn_yes(c); }
            else { c->r[31] = b2; fn_no(c); }
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* With +76 set: state 2 (+7), out of play (+237 -1), +82 30, 0x088823E0 (fighter, dx, look) by +73
 * (clear / set pairs) and fn; then 0x08861848. */
static void out_by_76(Cpu *c, uint32_t dx0, uint32_t lk0, uint32_t dx1, uint32_t lk1,
                      void (*fn)(Cpu *), uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = 2; c->r[5] = 0xFFFFFFFFu;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 237) = (uint8_t)c->r[5];
        ARG(0) = 0x1E;
        c->r[5] = (uint32_t)S8(c->r[16] + 73);
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        if (c->r[5] != 0) { c->r[5] = dx1; ARG(0) = lk1; }
        else { c->r[5] = dx0; ARG(0) = lk0; }
        c->r[6] = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = b1; f_088823E0(c);
        ARG(0) = c->r[16]; c->r[31] = b2; fn(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b3; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): once the owner is gone its character's bit set in 0x092E1233; with +77 it is cleared
 * and 0x0887E520 (fighter, 7, 0x47); then 0x08861848 (a second kind). */
SFA_FUNC(08956B80, gone_mark_e520_b) {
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
        ARG(0) = c->r[16]; c->r[5] = 7;
        c->r[6] = 0x47; f_0887E520(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): drawn only while 0x092E1228's +37 / +78 are set; else 0x0895A6B0, then moved and drawn,
 * or the state (+4) on once the owner is gone. */
SFA_FUNC(0895B20C, pause_or_step) {
    c->r[29] -= 0x20;
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[5] + 37);
    c->r[5] = (uint32_t)S8(c->r[5] + 78);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] | c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_088215C4(c); }
    else {
        ARG(0) = c->r[16]; f_0895A6B0(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = *B(c->r[16] + 4) + 1;
            *B(c->r[16] + 4) = (uint8_t)ARG(0);
        } else {
            ARG(0) = c->r[16]; f_088219B0(c);
            ARG(0) = c->r[16]; f_088215C4(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): punch buttons (0x70) while falling: 0x089ADC14 on move 0x5E, else 0x089ADC84. */
SFA_FUNC(089ADB90, fall_punch_5e) { fall_special(c, 0x70, 0x5E, f_089ADC14, 0x089ADBF4u, f_089ADC84, 0x089ADC04u, 0x089ADBE4u); }

/* (fighter): kick buttons (0x380) while falling: 0x089ADE08 on move 0x5F, else 0x089ADE7C. */
SFA_FUNC(089ADD84, fall_kick_5f) { fall_special(c, 0x380, 0x5F, f_089ADE08, 0x089ADDE8u, f_089ADE7C, 0x089ADDF8u, 0x089ADDD8u); }

/* (fighter): out on +76, then 0x08952558. */
SFA_FUNC(08951EE0, out_by_76_2558) { out_by_76(c, 0xFFFFFFF9u, 0x47, 0xFFFFFFFDu, 0x50, f_08952558, 0x08951F38u, 0x08951F40u, 0x08951F48u); }



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_088823E0(Cpu *c);
void f_089ABE3C(Cpu *c);
void f_089ABE88(Cpu *c);
void f_089AF20C(Cpu *c);

/* With +76 set: state 2 (+7), out of play (+237 -1), +82 30, 0x088823E0 (fighter, dx, look) by +73
 * (clear / set pairs) and fn; then 0x08861848. */
static void out_by_76_tails489(Cpu *c, uint32_t dx0, uint32_t lk0, uint32_t dx1, uint32_t lk1,
                      void (*fn)(Cpu *), uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = 2; c->r[5] = 0xFFFFFFFFu;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 237) = (uint8_t)c->r[5];
        ARG(0) = 0x1E;
        c->r[5] = (uint32_t)S8(c->r[16] + 73);
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        if (c->r[5] != 0) { c->r[5] = dx1; ARG(0) = lk1; }
        else { c->r[5] = dx0; ARG(0) = lk0; }
        c->r[6] = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = b1; f_088823E0(c);
        ARG(0) = c->r[16]; c->r[31] = b2; fn(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b3; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* check negative runs neg; otherwise once the owner is gone a timer byte (+0x334 + at) counts down
 * and at 0 state 2 (+7) and the move; else 0x08861848. */
static void sign_gone_timer(Cpu *c, void (*check)(Cpu *), uint32_t b0, void (*neg)(Cpu *), uint32_t b1,
                            uint32_t at, uint32_t move, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b0; check(c);
    if ((int32_t)c->r[2] < 0) { ARG(0) = c->r[16]; c->r[31] = b1; neg(c); }
    else {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        int live = (int32_t)ARG(0) >= 0;
        ARG(0) = c->r[16] + 0x334;
        int fire = 0;
        if (!live) {
            c->r[5] = (uint32_t)S8(ARG(0) + at) - 1;
            c->r[6] = c->r[5] << 24;
            *B(ARG(0) + at) = (uint8_t)c->r[5];
            ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
            fire = ARG(0) == 0;
            ARG(0) = 2;
        }
        if (fire) {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = move; c->r[31] = b2; f_088616EC(c);
        } else { ARG(0) = c->r[16]; c->r[31] = b3; f_08861848(c); }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x089ABE3C when 0x089ABE88 is negative, else the gone timer (+0x338) into move 0xD. */
SFA_FUNC(089ABD0C, sign_be88_timer) { sign_gone_timer(c, f_089ABE88, 0x089ABD20u, f_089ABE3C, 0x089ABD80u, 4, 0xD, 0x089ABD60u, 0x089ABD70u); }

/* (fighter): out on +76, then 0x089AF20C. */
SFA_FUNC(089AE8EC, out_by_76_f20c) { out_by_76_tails489(c, 0xD, 0x39, 1, 0x47, f_089AF20C, 0x089AE944u, 0x089AE94Cu, 0x089AE954u); }



void f_08821424(Cpu *c);
void f_088370D8(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0887D144(Cpu *c);
void f_08956270(Cpu *c);
void f_0895768C(Cpu *c);
void f_0895A71C(Cpu *c);
void f_0895A754(Cpu *c);

/* (fighter): first (+7 clear) the state on, +262 set, +254 down without +80, +696 cleared and move
 * 0x21; at state 1 0x08956270 once the owner is gone, else 0x08861848. */
SFA_FUNC(08955B94, first_move21_or) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 1;
    if (ARG(2) == 0) {
        ARG(2) += 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(2);
        ARG(2) = (uint32_t)S8(ARG(0) + 80);
        *B(ARG(0) + 262) = (uint8_t)ARG(1);
        if (ARG(2) == 0) {
            ARG(1) = (uint32_t)S8(ARG(0) + 254) - 1;
            *B(ARG(0) + 254) = (uint8_t)ARG(1);
        }
        *B(ARG(0) + 696) = 0;
        ARG(1) = 0x21; f_088616EC(c);
    } else if (ARG(2) == ARG(1)) {
        ARG(1) = (uint32_t)S8(ARG(0) + 75);
        if ((int32_t)ARG(1) < 0) { f_08956270(c); }
        else { f_08861848(c); }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 0x0895768C set steps it on (+4); its countdown (+82): while it lasts freed, at the end
 * held at 0 and freed on odd frames (0x08E75910's +59). */
SFA_FUNC(08957504, countdown_free) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0895768C(c);
    if (c->r[2] != 0) {
        ARG(0) = *B(c->r[16] + 4) + 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    int wait = (int32_t)ARG(0) >= 0;
    ARG(0) = 0x08E70000u;
    if (wait) { ARG(0) = c->r[16]; f_08821424(c); }
    else {
        *H(c->r[16] + 82) = 0;
        ARG(0) += 0x5910;
        ARG(0) = (uint32_t)S8(ARG(0) + 59) & 1;
        if (ARG(0) != 0) { ARG(0) = c->r[16]; f_08821424(c); }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0895A754 with +77 negative; its +83 timer down; when it runs out its character's bit
 * set in 0x092E1233; then 0x08861848. */
SFA_FUNC(089581B8, timer83_mark) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) { ARG(0) = c->r[16]; f_0895A754(c); }
    ARG(0) = c->r[16] + 0x53;
    c->r[5] = (uint32_t)S8(ARG(0)) - 1;
    c->r[6] = c->r[5] << 24;
    *B(ARG(0)) = (uint8_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 337);
        c->r[5] = 1;
        ARG(0) = c->r[5] << (ARG(0) & 31);
        c->r[5] = 0x092E1228u;
        c->r[6] = (uint32_t)S8(c->r[5] + 11);
        ARG(0) = c->r[6] | ARG(0);
        *B(c->r[5] + 11) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the state (+7) on, +696 / +260 cleared, +543 2, +83 -1; 0x0887D144, 0x0886CA2C
 * (-0x90), 0x088370D8, 0x0895A71C 5 and 6, move 0x31. */
SFA_FUNC(08959EC0, setup_move31) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[5] = 2;
    *B(c->r[16] + 696) = 0;
    *B(c->r[16] + 543) = (uint8_t)c->r[5];
    ARG(0) = c->r[16] + 0x52;
    *B(c->r[16] + 260) = 0;
    c->r[5] = 0xFFFFFFFFu;
    ARG(0) += 1;
    *B(ARG(0)) = (uint8_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[5] = 0xFFFFFF70u; f_0886CA2C(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[5] = 5; f_0895A71C(c);
    ARG(0) = c->r[16]; c->r[5] = 6; f_0895A71C(c);
    ARG(0) = c->r[16]; c->r[5] = 0x31; f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_088616EC(Cpu *c);
void f_0892AB20(Cpu *c);

/* (fighter): with +386 set 0x0892AB20; else reset to state 1/0/7/0 (+236 5, +235 / +777 set,
 * facing from +697, +573 0x18, the owner's +127 20) and move 1. */
SFA_FUNC(0892ABD8, reset_move1) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    int set = ARG(1) != 0;
    ARG(1) = 1;
    if (set) { f_0892AB20(c); }
    else {
        *B(ARG(0) + 4) = (uint8_t)ARG(1);
        ARG(1) = 7;
        *B(ARG(0) + 5) = 0;
        *B(ARG(0) + 6) = (uint8_t)ARG(1);
        ARG(1) = 5;
        *B(ARG(0) + 7) = 0;
        ARG(2) = 1;
        *B(ARG(0) + 236) = (uint8_t)ARG(1);
        *B(ARG(0) + 235) = (uint8_t)ARG(2);
        ARG(1) = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 127) = 0;
        *B(ARG(0) + 696) = 0;
        ARG(3) = 0x18;
        *B(ARG(0) + 11) = (uint8_t)ARG(1);
        *B(ARG(0) + 573) = (uint8_t)ARG(3);
        ARG(1) = *W(ARG(0) + 92);
        *B(ARG(0) + 777) = (uint8_t)ARG(2);
        ARG(2) = 0x14;
        *B(ARG(1) + 127) = (uint8_t)ARG(2);
        ARG(1) = 1; f_088616EC(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0887C614(Cpu *c);
void f_088823E0(Cpu *c);
void f_088F7B2C(Cpu *c);
void f_08909AF8(Cpu *c);
void f_08920E3C(Cpu *c);
void f_089238A0(Cpu *c);
void f_0893005C(Cpu *c);
void f_089524C4(Cpu *c);
void f_08953738(Cpu *c);
void f_0895A798(Cpu *c);
void f_08973780(Cpu *c);
void f_089AAF64(Cpu *c);

static void out76_b83(Cpu *c, uint32_t gdx, uint32_t glk, uint32_t gb, uint32_t adx, uint32_t alk,
                      uint32_t ab, void (*fn)(Cpu *), uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xFFFFFFFFu;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 237) = (uint8_t)c->r[5];
        ARG(0) = c->r[16] + 0x53;
        c->r[5] = 0x1E;
        *B(ARG(0)) = (uint8_t)c->r[5];
        ARG(0) = (uint32_t)S8(c->r[16] + 73);
        int ground = ARG(0) == 0;
        ARG(0) = c->r[16];
        if (ground) { c->r[5] = gdx; c->r[6] = glk; c->r[31] = gb; f_088823E0(c); }
        else { c->r[5] = adx; c->r[6] = alk; c->r[31] = ab; f_088823E0(c); }
        ARG(0) = c->r[16]; c->r[31] = b2; fn(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b3; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with +386 set fn; else reset to state 1/0/7/5 (+235 / +777 set, +236 cleared, facing
 * from +697, +573 0x19, the owner's +127 0x15) and move 0x44. */
static void reset_7_5_m44(Cpu *c, void (*fn)(Cpu *), uint32_t bf, uint32_t bm) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = bf; fn(c); }
    else {
        c->r[5] = *W(ARG(0) + 92);
        c->r[6] = 1;
        *B(ARG(0) + 4) = (uint8_t)c->r[6];
        c->r[6] = 7;
        *B(ARG(0) + 5) = 0;
        c->r[7] = 5;
        *B(ARG(0) + 6) = (uint8_t)c->r[6];
        c->r[6] = 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[7];
        *B(ARG(0) + 235) = (uint8_t)c->r[6];
        *B(ARG(0) + 127) = 0;
        c->r[7] = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 696) = 0;
        *B(ARG(0) + 236) = 0;
        c->r[8] = 0x19;
        *B(ARG(0) + 11) = (uint8_t)c->r[7];
        *B(ARG(0) + 573) = (uint8_t)c->r[8];
        c->r[7] = 0x15;
        *B(c->r[5] + 127) = (uint8_t)c->r[7];
        *B(ARG(0) + 777) = (uint8_t)c->r[6];
        c->r[5] = 0x44; c->r[31] = bm; f_088616EC(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): with +386 set fn; else reset to state 1/0/7/0 (+236 4, +235 / +777 set, +194 cleared,
 * facing from +697, +573 30, the owner's +127 0x1A) and move 0x1A. */
static void reset_7_0_m1a(Cpu *c, void (*fn)(Cpu *), uint32_t bf, uint32_t bm) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    int set = c->r[5] != 0;
    c->r[5] = 1;
    if (set) { c->r[31] = bf; fn(c); }
    else {
        *B(ARG(0) + 4) = (uint8_t)c->r[5];
        c->r[5] = 7;
        *B(ARG(0) + 5) = 0;
        *B(ARG(0) + 6) = (uint8_t)c->r[5];
        *B(ARG(0) + 7) = 0;
        c->r[5] = 4;
        c->r[6] = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 236) = (uint8_t)c->r[5];
        c->r[5] = 1;
        *B(ARG(0) + 11) = (uint8_t)c->r[6];
        *B(ARG(0) + 235) = (uint8_t)c->r[5];
        *B(ARG(0) + 127) = 0;
        *B(ARG(0) + 194) = 0;
        *B(ARG(0) + 696) = 0;
        c->r[6] = 0x1E;
        c->r[7] = *W(ARG(0) + 92);
        *B(ARG(0) + 573) = (uint8_t)c->r[6];
        c->r[6] = 0x1A;
        *B(c->r[7] + 127) = (uint8_t)c->r[6];
        *B(ARG(0) + 777) = (uint8_t)c->r[5];
        c->r[5] = 0x1A; c->r[31] = bm; f_088616EC(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(0895995C, out76_a798) { out76_b83(c, 0x13, 0x33, 0x089599B4u, 0xFFFFFFFDu, 0x41, 0x089599C8u, f_0895A798, 0x089599D0u, 0x089599D8u); }

SFA_FUNC(088F7AA0, reset_m44_7b2c) { reset_7_5_m44(c, f_088F7B2C, 0x088F7B20u, 0x088F7B0Cu); }

SFA_FUNC(08909A6C, reset_m1a_9af8) { reset_7_0_m1a(c, f_08909AF8, 0x08909AECu, 0x08909AD8u); }

/* (fighter): with +386 clear 0x08920E3C; else reset to state 1/0/7/0 (+236 7, +573 0x1A, the owner's
 * +127 0x16), 0x089238A0, move 0x19 and +777 set. */
SFA_FUNC(08920DB0, reset_m19_38a0) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; f_08920E3C(c); }
    else {
        ARG(0) = 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        ARG(0) = 7;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = (uint8_t)ARG(0);
        *B(c->r[16] + 7) = 0;
        *B(c->r[16] + 236) = (uint8_t)ARG(0);
        *B(c->r[16] + 696) = 0;
        ARG(0) = *W(c->r[16] + 92);
        *B(c->r[16] + 127) = 0;
        c->r[5] = 0x16;
        *B(ARG(0) + 127) = (uint8_t)c->r[5];
        ARG(0) = 0x1A;
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; f_089238A0(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x19; f_088616EC(c);
        ARG(0) = 1;
        *B(c->r[16] + 777) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with +386 set 0x0893005C; else reset to state 1/0/7/0 (+236 2, +235 / +777 set, facing
 * from +697, +573 0x1C, the owner's +127 0x18) and move 0x19. */
SFA_FUNC(0892FFD0, reset_m19_005c) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) { f_0893005C(c); }
    else {
        ARG(1) = *W(ARG(0) + 92);
        ARG(2) = 1;
        *B(ARG(0) + 4) = (uint8_t)ARG(2);
        ARG(2) = 7;
        *B(ARG(0) + 5) = 0;
        *B(ARG(0) + 6) = (uint8_t)ARG(2);
        ARG(2) = 2;
        *B(ARG(0) + 7) = 0;
        ARG(3) = 1;
        *B(ARG(0) + 236) = (uint8_t)ARG(2);
        *B(ARG(0) + 235) = (uint8_t)ARG(3);
        ARG(2) = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 127) = 0;
        *B(ARG(0) + 696) = 0;
        c->r[8] = 0x1C;
        *B(ARG(0) + 11) = (uint8_t)ARG(2);
        *B(ARG(0) + 573) = (uint8_t)c->r[8];
        ARG(2) = 0x18;
        *B(ARG(1) + 127) = (uint8_t)ARG(2);
        *B(ARG(0) + 777) = (uint8_t)ARG(3);
        ARG(1) = 0x19; f_088616EC(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): landing (0x089524C4 negative, y at the floor) the state (+7) on, 0x0887C614, facing
 * flipped, grounded at the floor and move 0x2D; else 0x08861848. */
SFA_FUNC(08950D74, land_flip_2d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_089524C4(c);
    int land = 0;
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        land = ARG(0) == 0;
    }
    if (land) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        f_0887C614(c);
        ARG(0) = *B(c->r[16] + 11);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) ^= 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        *B(c->r[16] + 73) = 0;
        ARG(0) = 0;
        *H(c->r[16] + 20) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0x2D; f_088616EC(c);
    } else { ARG(0) = c->r[16]; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089536AC, reset_m1a_3738) { reset_7_0_m1a(c, f_08953738, 0x0895372Cu, 0x08953718u); }

/* (fighter): with +386 set 0x08973780; else reset to state 1/0/7/0 (+236 3, +235 / +777 set, +193
 * cleared, facing from +697, +573 0x20, the owner's +127 0x1C) and move 0x1E. */
SFA_FUNC(089736F4, reset_m1e_3780) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(0) + 92);
    if (ARG(2) != 0) { f_08973780(c); }
    else {
        ARG(2) = 1;
        *B(ARG(0) + 4) = (uint8_t)ARG(2);
        ARG(2) = 7;
        *B(ARG(0) + 5) = 0;
        *B(ARG(0) + 6) = (uint8_t)ARG(2);
        ARG(2) = 3;
        *B(ARG(0) + 7) = 0;
        *B(ARG(0) + 236) = (uint8_t)ARG(2);
        *B(ARG(0) + 696) = 0;
        ARG(2) = 1;
        ARG(3) = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 235) = (uint8_t)ARG(2);
        *B(ARG(0) + 127) = 0;
        *B(ARG(0) + 11) = (uint8_t)ARG(3);
        ARG(3) = 0x1C;
        *B(ARG(1) + 127) = (uint8_t)ARG(3);
        ARG(1) = 0x20;
        *B(ARG(0) + 573) = (uint8_t)ARG(1);
        *B(ARG(0) + 193) = 0;
        *B(ARG(0) + 777) = (uint8_t)ARG(2);
        ARG(1) = 0x1E; f_088616EC(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089AAED8, reset_m44_af64) { reset_7_5_m44(c, f_089AAF64, 0x089AAF58u, 0x089AAF44u); }



void f_08822EAC(Cpu *c);
void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886D440(Cpu *c);
void f_0886DB2C(Cpu *c);
void f_0887C614(Cpu *c);
void f_088EEE78(Cpu *c);
void f_088F2EF4(Cpu *c);
void f_08906620(Cpu *c);
void f_08919004(Cpu *c);
void f_08951444(Cpu *c);
void f_08952500(Cpu *c);
void f_08954694(Cpu *c);
void f_0895CCB0(Cpu *c);
void f_08962E3C(Cpu *c);
void f_08967648(Cpu *c);
void f_089A6030(Cpu *c);
void f_089ADF4C(Cpu *c);

/* (fighter): with +386 clear reset to state 1/0/7/5 (+236 cleared, +235 / +777 set, +194 2, facing
 * from +697, the owner's +127 0x15, +573 0x19) and move 0x16; else fn. */
static void reset_7_5_m16(Cpu *c, void (*fn)(Cpu *), uint32_t bf, uint32_t bm) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(ARG(0) + 92);
    if (c->r[6] != 0) { c->r[31] = bf; fn(c); }
    else {
        c->r[6] = 1;
        *B(ARG(0) + 4) = (uint8_t)c->r[6];
        c->r[6] = 7;
        *B(ARG(0) + 5) = 0;
        c->r[7] = 5;
        *B(ARG(0) + 6) = (uint8_t)c->r[6];
        *B(ARG(0) + 7) = (uint8_t)c->r[7];
        *B(ARG(0) + 236) = 0;
        c->r[6] = 1;
        *B(ARG(0) + 696) = 0;
        *B(ARG(0) + 235) = (uint8_t)c->r[6];
        c->r[7] = 2;
        c->r[8] = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 194) = (uint8_t)c->r[7];
        *B(ARG(0) + 127) = 0;
        *B(ARG(0) + 11) = (uint8_t)c->r[8];
        c->r[7] = 0x15;
        *B(c->r[5] + 127) = (uint8_t)c->r[7];
        c->r[5] = 0x19;
        *B(ARG(0) + 573) = (uint8_t)c->r[5];
        *B(ARG(0) + 777) = (uint8_t)c->r[6];
        c->r[5] = 0x16; c->r[31] = bm; f_088616EC(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): with +386 set 0x088EEE78; else reset to state 1/0/7/5 (+236 cleared, +235 / +777 set,
 * +194 2, facing from +697, the owner's +127 0x15, +573 0x19) and move 0x16. */
SFA_FUNC(088EEDE8, reset_m16_ee78) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(0) + 92);
    if (ARG(2) != 0) { f_088EEE78(c); }
    else {
        ARG(2) = 1;
        *B(ARG(0) + 4) = (uint8_t)ARG(2);
        ARG(2) = 7;
        *B(ARG(0) + 5) = 0;
        ARG(3) = 5;
        *B(ARG(0) + 6) = (uint8_t)ARG(2);
        *B(ARG(0) + 7) = (uint8_t)ARG(3);
        *B(ARG(0) + 236) = 0;
        ARG(2) = 1;
        *B(ARG(0) + 696) = 0;
        *B(ARG(0) + 235) = (uint8_t)ARG(2);
        ARG(3) = 2;
        c->r[8] = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 194) = (uint8_t)ARG(3);
        *B(ARG(0) + 127) = 0;
        *B(ARG(0) + 11) = (uint8_t)c->r[8];
        ARG(3) = 0x15;
        *B(ARG(1) + 127) = (uint8_t)ARG(3);
        ARG(1) = 0x19;
        *B(ARG(0) + 573) = (uint8_t)ARG(1);
        *B(ARG(0) + 777) = (uint8_t)ARG(2);
        ARG(1) = 0x16; f_088616EC(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): with +386 clear 0x08906620; else reset to state 1/0/7/0 (+236 8, +235 / +777 set, +194
 * 2, facing from +697, the owner's +127 0x11, +573 0x15) and move 0. */
SFA_FUNC(089066E0, reset_m0_6620) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(0) + 92);
    if (ARG(2) == 0) { f_08906620(c); }
    else {
        ARG(2) = 1;
        *B(ARG(0) + 4) = (uint8_t)ARG(2);
        ARG(2) = 7;
        *B(ARG(0) + 5) = 0;
        *B(ARG(0) + 6) = (uint8_t)ARG(2);
        ARG(2) = 8;
        *B(ARG(0) + 7) = 0;
        ARG(3) = 1;
        *B(ARG(0) + 236) = (uint8_t)ARG(2);
        *B(ARG(0) + 235) = (uint8_t)ARG(3);
        ARG(2) = 2;
        c->r[8] = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 194) = (uint8_t)ARG(2);
        *B(ARG(0) + 11) = (uint8_t)c->r[8];
        *B(ARG(0) + 696) = 0;
        *B(ARG(0) + 127) = 0;
        ARG(2) = 0x11;
        *B(ARG(1) + 127) = (uint8_t)ARG(2);
        ARG(1) = 0x15;
        *B(ARG(0) + 573) = (uint8_t)ARG(1);
        *B(ARG(0) + 777) = (uint8_t)ARG(3);
        ARG(1) = 0; f_088616EC(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): x moved by its speed (backwards when facing 0), the speed by +104; once it turns negative
 * the state (+7) on, move 0x3B and 0x0886DB2C; else 0x0886DB2C, 0x08861848 and 0x089ADF4C. */
SFA_FUNC(089AE304, slide_until_stop) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = *B(c->r[16] + 11);
    c->r[5] = *W(c->r[16] + 16);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = *W(c->r[16] + 96);
    if (c->r[6] == 0) c->r[5] -= ARG(0);
    else c->r[5] += ARG(0);
    *W(c->r[16] + 16) = c->r[5];
    c->r[5] = *W(c->r[16] + 104);
    ARG(0) += c->r[5];
    *W(c->r[16] + 96) = ARG(0);
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x3B; f_088616EC(c);
        ARG(0) = c->r[16]; f_0886DB2C(c);
    } else {
        ARG(0) = c->r[16]; f_0886DB2C(c);
        ARG(0) = c->r[16]; f_08861848(c);
        ARG(0) = c->r[16]; f_089ADF4C(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): state 1 (+7), 0x0886D440, 0x088370D8, the 0x08822EAC (0x3F, 0) effect tied to it
 * (owner and colours) and 0x0886163C (0x2B, or 0x2F airborne). */
SFA_FUNC(089AE85C, effect_3f_move_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; f_0886D440(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 73);
    c->r[17] = 0x2B;
    if (ARG(0) != 0) c->r[17] = 0x2F;
    ARG(0) = 0x3F;
    c->r[5] = 0; f_08822EAC(c);
    ARG(0) = c->r[2];
    c->r[5] = c->r[17] & 0xFFFF;
    if (ARG(0) != 0) {
        *W(ARG(0) + 88) = c->r[16];
        c->r[5] = (uint32_t)S8(c->r[16] + 12); *B(ARG(0) + 12) = (uint8_t)c->r[5];
        c->r[5] = *B(c->r[16] + 13); *B(ARG(0) + 13) = (uint8_t)c->r[5];
        c->r[5] = *B(c->r[16] + 14); *B(ARG(0) + 14) = (uint8_t)c->r[5];
        c->r[5] = c->r[17] & 0xFFFF;
    }
    ARG(0) = c->r[16]; f_0886163C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): with +386 set 0x088F2EF4; else reset to state 1/0/7/5 (+194 2, +235 / +777 set, +236
 * cleared, facing from +697, +573 0x19, the owner's +127 0x15) and move 3. */
SFA_FUNC(088F2E60, reset_m3_2ef4) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) { f_088F2EF4(c); }
    else {
        ARG(1) = *W(ARG(0) + 92);
        ARG(2) = 1;
        *B(ARG(0) + 4) = (uint8_t)ARG(2);
        ARG(2) = 7;
        *B(ARG(0) + 5) = 0;
        ARG(3) = 5;
        *B(ARG(0) + 6) = (uint8_t)ARG(2);
        ARG(2) = 2;
        *B(ARG(0) + 7) = (uint8_t)ARG(3);
        ARG(3) = 1;
        *B(ARG(0) + 194) = (uint8_t)ARG(2);
        *B(ARG(0) + 235) = (uint8_t)ARG(3);
        *B(ARG(0) + 127) = 0;
        ARG(2) = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 696) = 0;
        *B(ARG(0) + 236) = 0;
        c->r[8] = 0x19;
        *B(ARG(0) + 11) = (uint8_t)ARG(2);
        *B(ARG(0) + 573) = (uint8_t)c->r[8];
        ARG(2) = 0x15;
        *B(ARG(1) + 127) = (uint8_t)ARG(2);
        *B(ARG(0) + 777) = (uint8_t)ARG(3);
        ARG(1) = 3; f_088616EC(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): with +386 set 0x08919004; else reset to state 1/0/7/0 (+236 3, +573 12, the owner's
 * +127 8, facing from +697, +194..+199 cleared, +777 / +235 set). */
SFA_FUNC(08918F74, reset_no_move) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    int set = ARG(1) != 0;
    ARG(1) = 1;
    if (set) { f_08919004(c); }
    else {
        *B(ARG(0) + 4) = (uint8_t)ARG(1);
        ARG(1) = 7;
        *B(ARG(0) + 5) = 0;
        *B(ARG(0) + 6) = (uint8_t)ARG(1);
        ARG(1) = 3;
        *B(ARG(0) + 7) = 0;
        *B(ARG(0) + 236) = (uint8_t)ARG(1);
        ARG(1) = *W(ARG(0) + 92);
        *B(ARG(0) + 127) = 0;
        ARG(2) = 8;
        *B(ARG(1) + 127) = (uint8_t)ARG(2);
        ARG(1) = 0xC;
        ARG(2) = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 573) = (uint8_t)ARG(1);
        *B(ARG(0) + 11) = (uint8_t)ARG(2);
        *B(ARG(0) + 194) = 0;
        *B(ARG(0) + 199) = 0;
        *B(ARG(0) + 198) = 0;
        *B(ARG(0) + 197) = 0;
        ARG(1) = 1;
        *B(ARG(0) + 196) = 0;
        *B(ARG(0) + 777) = (uint8_t)ARG(1);
        *B(ARG(0) + 235) = (uint8_t)ARG(1);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): landing (0x08952500 negative, y -0x4800, at the floor) state 3 (+7), grounded at the
 * floor with +262 / +235 cleared, 0x0887C614 and move +194 * 2 + 0x14; else 0x08951444 and
 * 0x08861848. */
SFA_FUNC(08951354, land_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08952500(c);
    int land = 0;
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = 0xFFFFB800u;
        c->r[6] = (uint32_t)S16(c->r[16] + 22);
        *W(c->r[16] + 108) = c->r[5];
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[6];
        land = c->r[5] == 0;
        c->r[5] = 3;
    }
    if (land) {
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        *B(c->r[16] + 262) = 0;
        *B(c->r[16] + 235) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; f_0887C614(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] = ((c->r[5] << 1) + 0x14) & 0xFFFF;
        f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; f_08951444(c);
        ARG(0) = c->r[16]; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): moved by its speeds and steps; landing (y at the floor) the state (+7) on, grounded
 * and move 0x2D; else 0x08954694. */
SFA_FUNC(08954604, fall_land_2d) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 16);
    ARG(2) = *W(ARG(0) + 96);
    ARG(3) = *W(ARG(0) + 20);
    c->r[8] = *W(ARG(0) + 100);
    c->r[9] = *W(ARG(0) + 104);
    ARG(1) += ARG(2);
    *W(ARG(0) + 16) = ARG(1);
    ARG(1) = ARG(3) + c->r[8];
    ARG(2) += c->r[9];
    *W(ARG(0) + 20) = ARG(1);
    *W(ARG(0) + 96) = ARG(2);
    ARG(2) = *W(ARG(0) + 108);
    ARG(1) = (uint32_t)S16(ARG(0) + 132);
    ARG(2) = c->r[8] + ARG(2);
    ARG(3) = (uint32_t)S16(ARG(0) + 22);
    *W(ARG(0) + 100) = ARG(2);
    ARG(2) = (int32_t)ARG(1) < (int32_t)ARG(3);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) != 0) { f_08954694(c); }
    else {
        ARG(2) = *B(ARG(0) + 7);
        *H(ARG(0) + 22) = (uint16_t)ARG(1);
        ARG(1) = ARG(2) + 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        *B(ARG(0) + 73) = 0;
        ARG(1) = 0x2D; f_088616EC(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): with +386 clear reset to state 1/0/7/0 (+236 7, +235 / +777 set, +194 2, facing from
 * +697, the owner's +127 0x14, +573 0x18) and move 0x28; else 0x0895CCB0. */
SFA_FUNC(0895CC20, reset_m28_ccb0) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(0) + 92);
    if (ARG(2) != 0) { f_0895CCB0(c); }
    else {
        ARG(2) = 1;
        *B(ARG(0) + 4) = (uint8_t)ARG(2);
        ARG(2) = 7;
        *B(ARG(0) + 5) = 0;
        *B(ARG(0) + 6) = (uint8_t)ARG(2);
        ARG(2) = 7;
        *B(ARG(0) + 7) = 0;
        *B(ARG(0) + 236) = (uint8_t)ARG(2);
        ARG(2) = 1;
        *B(ARG(0) + 696) = 0;
        *B(ARG(0) + 235) = (uint8_t)ARG(2);
        ARG(3) = 2;
        c->r[8] = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 194) = (uint8_t)ARG(3);
        *B(ARG(0) + 127) = 0;
        *B(ARG(0) + 11) = (uint8_t)c->r[8];
        ARG(3) = 0x14;
        *B(ARG(1) + 127) = (uint8_t)ARG(3);
        ARG(1) = 0x18;
        *B(ARG(0) + 573) = (uint8_t)ARG(1);
        *B(ARG(0) + 777) = (uint8_t)ARG(2);
        ARG(1) = 0x28; f_088616EC(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(08962DAC, reset_m16_2e3c) { reset_7_5_m16(c, f_08962E3C, 0x08962DC8u, 0x08962E30u); }

/* (fighter): with +386 clear reset to state 1/0/7/0 (+236 3, +235 / +777 set, +194 / +193 cleared,
 * facing from +697, the owner's +127 0x16, +573 0x1A) and move 0xB; else 0x08967648. */
SFA_FUNC(089675B8, reset_mb_7648) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(0) + 92);
    if (ARG(2) != 0) { f_08967648(c); }
    else {
        ARG(2) = 3;
        ARG(3) = 1;
        *B(ARG(0) + 236) = (uint8_t)ARG(2);
        *B(ARG(0) + 4) = (uint8_t)ARG(3);
        ARG(2) = 7;
        *B(ARG(0) + 5) = 0;
        *B(ARG(0) + 6) = (uint8_t)ARG(2);
        *B(ARG(0) + 7) = 0;
        ARG(2) = 1;
        *B(ARG(0) + 696) = 0;
        *B(ARG(0) + 235) = (uint8_t)ARG(2);
        ARG(3) = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 194) = 0;
        *B(ARG(0) + 127) = 0;
        *B(ARG(0) + 11) = (uint8_t)ARG(3);
        *B(ARG(0) + 193) = 0;
        ARG(3) = 0x16;
        *B(ARG(1) + 127) = (uint8_t)ARG(3);
        ARG(1) = 0x1A;
        *B(ARG(0) + 573) = (uint8_t)ARG(1);
        *B(ARG(0) + 777) = (uint8_t)ARG(2);
        ARG(1) = 0xB; f_088616EC(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): with +386 set 0x089A6030; else reset to state 1/0/7/0 (+236 2, +235 / +777 set, +193
 * cleared, facing from +697, +573 0x1D, the owner's +127 0x1C) and move 0x22. */
SFA_FUNC(089A5FA0, reset_m22_6030) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) { f_089A6030(c); }
    else {
        ARG(1) = *W(ARG(0) + 92);
        ARG(2) = 1;
        *B(ARG(0) + 4) = (uint8_t)ARG(2);
        ARG(2) = 7;
        *B(ARG(0) + 5) = 0;
        *B(ARG(0) + 6) = (uint8_t)ARG(2);
        ARG(2) = 2;
        *B(ARG(0) + 7) = 0;
        ARG(3) = 1;
        *B(ARG(0) + 236) = (uint8_t)ARG(2);
        *B(ARG(0) + 235) = (uint8_t)ARG(3);
        ARG(2) = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 127) = 0;
        *B(ARG(0) + 696) = 0;
        c->r[8] = 0x1D;
        *B(ARG(0) + 11) = (uint8_t)ARG(2);
        *B(ARG(0) + 573) = (uint8_t)c->r[8];
        *B(ARG(0) + 193) = 0;
        ARG(2) = 0x1C;
        *B(ARG(1) + 127) = (uint8_t)ARG(2);
        *B(ARG(0) + 777) = (uint8_t)ARG(3);
        ARG(1) = 0x22; f_088616EC(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_08821424(Cpu *c);
void f_088219B0(Cpu *c);
void f_08822D2C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887C614(Cpu *c);
void f_089438C8(Cpu *c);
void f_089439DC(Cpu *c);
void f_08950E50(Cpu *c);
void f_08950EC4(Cpu *c);
void f_08951110(Cpu *c);
void f_089524C4(Cpu *c);
void f_08956840(Cpu *c);
void f_08956880(Cpu *c);
void f_0895768C(Cpu *c);
void f_0898A77C(Cpu *c);
void f_0898F10C(Cpu *c);
void f_08994A1C(Cpu *c);
void f_089ADF4C(Cpu *c);

/* (fighter): with +386 set fn; else reset to state 1/0/7/3 (+236 8, +235 / +777 set, +194 2, facing
 * from +697, the owner's +127 0x14, +573 0x18) and move 0x28. */
static void reset_7_3_m28(Cpu *c, void (*fn)(Cpu *), uint32_t bf, uint32_t bm) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(ARG(0) + 92);
    if (c->r[6] != 0) { c->r[31] = bf; fn(c); }
    else {
        c->r[6] = 1;
        *B(ARG(0) + 4) = (uint8_t)c->r[6];
        c->r[6] = 7;
        *B(ARG(0) + 5) = 0;
        c->r[7] = 3;
        *B(ARG(0) + 6) = (uint8_t)c->r[6];
        c->r[6] = 8;
        *B(ARG(0) + 7) = (uint8_t)c->r[7];
        *B(ARG(0) + 236) = (uint8_t)c->r[6];
        c->r[6] = 1;
        *B(ARG(0) + 696) = 0;
        *B(ARG(0) + 235) = (uint8_t)c->r[6];
        c->r[7] = 2;
        c->r[8] = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 194) = (uint8_t)c->r[7];
        *B(ARG(0) + 127) = 0;
        *B(ARG(0) + 11) = (uint8_t)c->r[8];
        c->r[7] = 0x14;
        *B(c->r[5] + 127) = (uint8_t)c->r[7];
        c->r[5] = 0x18;
        *B(ARG(0) + 573) = (uint8_t)c->r[5];
        *B(ARG(0) + 777) = (uint8_t)c->r[6];
        c->r[5] = 0x28; c->r[31] = bm; f_088616EC(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): landing (0x089524C4 negative, y at the floor) state 4, 0x0887C614, grounded and move 5;
 * else with +77 set state 3 and 0x0886B144 (0x92), then 0x08861848. */
SFA_FUNC(08952350, land_m5_b144) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_089524C4(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        int above = ARG(0) != 0;
        ARG(0) = 4;
        if (!above) {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[16]; f_0887C614(c);
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            c->r[5] = 0;
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            *B(c->r[16] + 73) = 0;
            ARG(0) = 0;
            *H(c->r[16] + 20) = 0;
            ARG(0) = c->r[16];
            c->r[5] = 5; f_088616EC(c);
            goto done;
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    {
        int go = ARG(0) != 0;
        ARG(0) = 3;
        if (go) {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x92; f_0886B144(c);
        }
    }
    ARG(0) = c->r[16]; f_08861848(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): step 0: once 0x0895768C is set, step 1 at the floor with +82 8, +74 set and 0x088219B0;
 * step 1: the +82 timer, at its end the state (+4) 2; then 0x08821424. */
SFA_FUNC(08957588, wait_land_free) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1;
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; f_0895768C(c);
        if (c->r[2] != 0) {
            ARG(0) = *B(c->r[16] + 5);
            c->r[5] = (uint32_t)S16(c->r[16] + 132);
            ARG(0) += 1;
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            ARG(0) = 8;
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
            c->r[5] = 1;
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            *B(c->r[16] + 74) = (uint8_t)c->r[5];
            ARG(0) = c->r[16]; f_088219B0(c);
        }
    } else if (ARG(0) == c->r[5]) {
        ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        int wait = (int32_t)ARG(0) >= 0;
        ARG(0) = 2;
        if (!wait) *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; f_08821424(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with +386 clear reset to state 1/0/7/0 (+236 7, +235 / +777 set, +194 2, +193 cleared,
 * facing from +697, the owner's +127 0x18, +573 0x1C) and move 0xC; else 0x0898A77C. */
SFA_FUNC(0898A6E8, reset_mc_a77c) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(0) + 92);
    if (ARG(2) != 0) { f_0898A77C(c); }
    else {
        ARG(2) = 1;
        *B(ARG(0) + 4) = (uint8_t)ARG(2);
        ARG(2) = 7;
        *B(ARG(0) + 5) = 0;
        *B(ARG(0) + 6) = (uint8_t)ARG(2);
        ARG(2) = 7;
        *B(ARG(0) + 7) = 0;
        *B(ARG(0) + 236) = (uint8_t)ARG(2);
        ARG(2) = 1;
        *B(ARG(0) + 696) = 0;
        *B(ARG(0) + 235) = (uint8_t)ARG(2);
        ARG(3) = 2;
        c->r[8] = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 194) = (uint8_t)ARG(3);
        *B(ARG(0) + 127) = 0;
        *B(ARG(0) + 11) = (uint8_t)c->r[8];
        ARG(3) = 0x18;
        *B(ARG(1) + 127) = (uint8_t)ARG(3);
        ARG(1) = 0x1C;
        *B(ARG(0) + 573) = (uint8_t)ARG(1);
        *B(ARG(0) + 193) = 0;
        *B(ARG(0) + 777) = (uint8_t)ARG(2);
        ARG(1) = 0xC; f_088616EC(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(0898F078, reset_m28_f10c) { reset_7_3_m28(c, f_0898F10C, 0x0898F100u, 0x0898F0ECu); }

SFA_FUNC(08994988, reset_m28_4a1c) { reset_7_3_m28(c, f_08994A1C, 0x08994A10u, 0x089949FCu); }

/* (obj): x moved by its speed (backwards when facing 0), the speed by +104; once it turns negative
 * the state (+7) on, +262 cleared, +74 set and move 0x35; else 0x089ADF4C with +77 set, or
 * 0x08861848. */
SFA_FUNC(089ADEB0, slide_stop_35) {
    c->r[29] -= 0x20;
    ARG(3) = *B(ARG(0) + 11);
    ARG(2) = *W(ARG(0) + 16);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(0) + 96);
    if (ARG(3) == 0) ARG(2) -= ARG(1);
    else ARG(2) += ARG(1);
    *W(ARG(0) + 16) = ARG(2);
    ARG(2) = *W(ARG(0) + 104);
    ARG(1) += ARG(2);
    *W(ARG(0) + 96) = ARG(1);
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = *B(ARG(0) + 7);
        ARG(2) = 1;
        ARG(1) += 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        *B(ARG(0) + 262) = 0;
        *B(ARG(0) + 74) = (uint8_t)ARG(2);
        ARG(1) = 0x35; f_088616EC(c);
    } else {
        ARG(1) = (uint32_t)S8(ARG(0) + 77);
        if (ARG(1) != 0) { f_089ADF4C(c); }
        else { f_08861848(c); }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): with +386 clear 0x089438C8; else reset to state 1/0/7/0 (+194 2, +262 / +777 set, +573
 * 0x24), 0x089439DC (2), the owner's +127 0x20 and move 8. */
SFA_FUNC(08943830, reset_m8_39dc) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; f_089438C8(c); }
    else {
        ARG(0) = 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        ARG(0) = 7;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = (uint8_t)ARG(0);
        ARG(0) = 2;
        *B(c->r[16] + 7) = 0;
        *B(c->r[16] + 194) = (uint8_t)ARG(0);
        *B(c->r[16] + 127) = 0;
        ARG(0) = 1;
        *B(c->r[16] + 696) = 0;
        c->r[5] = 0x24;
        *B(c->r[16] + 262) = (uint8_t)ARG(0);
        *B(c->r[16] + 573) = (uint8_t)c->r[5];
        *B(c->r[16] + 777) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 2; f_089439DC(c);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 0x20;
        *B(ARG(0) + 127) = (uint8_t)c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = 8; f_088616EC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08950EC4, 0x089524C4; the +828 timer (at 0 the state (+7) on, +82 12); the +820 frame
 * count: at 0 the +821 step on (mod 8) and 0x08950E50. */
SFA_FUNC(0895096C, timer_step_0e50) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08950EC4(c);
    ARG(0) = c->r[16]; f_089524C4(c);
    ARG(0) = c->r[16] + 0x334;
    c->r[5] = (uint32_t)S16(ARG(0) + 8) - 1;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 8) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 7);
        c->r[6] = 0xC;
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *H(c->r[16] + 82) = (uint16_t)c->r[6];
    }
    c->r[5] = *B(ARG(0)) - 1;
    *B(ARG(0)) = (uint8_t)c->r[5];
    c->r[5] &= 0xFF;
    int left = c->r[5] != 0;
    c->r[5] = ARG(0);
    if (!left) {
        ARG(0) = *B(c->r[5] + 1) + 1;
        *B(c->r[5] + 1) = (uint8_t)ARG(0);
        c->r[6] = *B(c->r[5] + 1);
        ARG(0) = c->r[16];
        c->r[6] &= 7;
        *B(c->r[5] + 1) = (uint8_t)c->r[6];
        f_08950E50(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; with +77 set state 2 and +82 5, a 0x08822D2C (4, 0) piece set up by
 * 0x08951110, and with +251 set and +286 not below +662 a second one with +280 from +662. */
SFA_FUNC(08951060, pieces_1110) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    int go = ARG(0) != 0;
    ARG(0) = 2;
    if (go) {
        c->r[5] = 5;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 82) = (uint16_t)c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = 4; c->r[6] = 0; f_08822D2C(c);
        c->r[17] = c->r[2];
        ARG(0) = c->r[16];
        if (c->r[17] != 0) {
            c->r[5] = c->r[17]; f_08951110(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 251);
            if (ARG(0) != 0) {
                ARG(0) = (uint32_t)S16(c->r[16] + 286);
                c->r[5] = (uint32_t)S16(c->r[16] + 662);
                ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
                int low = ARG(0) != 0;
                ARG(0) = c->r[16];
                if (!low) {
                    c->r[5] = 4; c->r[6] = 0; f_08822D2C(c);
                    c->r[17] = c->r[2];
                    ARG(0) = c->r[16];
                    if (c->r[17] != 0) {
                        c->r[5] = c->r[17]; f_08951110(c);
                        ARG(0) = (uint32_t)S16(c->r[16] + 662);
                        *B(c->r[17] + 280) = (uint8_t)ARG(0);
                    }
                }
            }
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x08956880; above the floor 0x08956840 and 0x0886E3CC (…, 4) for itself and its owner
 * from the 0x08A82F54 pair by +194; at the floor grounded, 0x0887C614 and 0x0886469C. */
SFA_FUNC(0895511C, air_e3cc_or_land) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    f_08956880(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[16]; f_0887C614(c);
        ARG(0) = c->r[16]; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; f_08956840(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[17] = 0x08A82F54u;
        ARG(0) += c->r[17];
        c->r[5] = *B(ARG(0));
        ARG(0) = c->r[16];
        c->r[6] = 4; f_0886E3CC(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = *W(c->r[16] + 92);
        ARG(0) += c->r[17];
        c->r[6] = *B(ARG(0) + 1);
        ARG(0) = c->r[5];
        c->r[5] = c->r[6];
        c->r[6] = 4; f_0886E3CC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_08821330(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0887C408(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887DD30(Cpu *c);
void f_0893D69C(Cpu *c);
void f_08952500(Cpu *c);
void f_08956840(Cpu *c);
void f_08956880(Cpu *c);
void f_0895A644(Cpu *c);
void f_0895A71C(Cpu *c);

/* (fighter): with +386 set 0x0893D69C; else reset to state 1/0/7/0 (+236 5, +235 set, facing from
 * +697, +573 0x19, the owner's +127 0x15), move 0x16 and +777 set. */
SFA_FUNC(0893D604, reset_m16_d69c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) { ARG(0) = c->r[16]; f_0893D69C(c); }
    else {
        ARG(0) = 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        ARG(0) = 7;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = (uint8_t)ARG(0);
        *B(c->r[16] + 7) = 0;
        ARG(0) = 5;
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 236) = (uint8_t)ARG(0);
        c->r[17] = 1;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        *B(c->r[16] + 235) = (uint8_t)c->r[17];
        *B(c->r[16] + 696) = 0;
        *B(c->r[16] + 127) = 0;
        ARG(0) = 0x19;
        c->r[5] = *W(c->r[16] + 92);
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
        ARG(0) = 0x15;
        *B(c->r[5] + 127) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x16; f_088616EC(c);
        *B(c->r[16] + 777) = (uint8_t)c->r[17];
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; with +76 negative cleared, 0x0887DD30 (0x40, 0x41) and sound 0x220; then
 * 0x0895A644 and the state (+7) on once x is within 0x60..0x120 of +108. */
SFA_FUNC(08957E68, near_x_step) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if ((int32_t)ARG(0) < 0) {
        *B(c->r[16] + 76) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0x40; f_0887DD30(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x41; f_0887DD30(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        ARG(0) = c->r[16];
        c->r[6] = 0x220; f_0887C408(c);
    }
    ARG(0) = c->r[16]; f_0895A644(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    ARG(0) = *H(c->r[16] + 0x6C);
    ARG(0) = (uint32_t)(int32_t)(int16_t)(c->r[5] - ARG(0));
    ARG(0) = (uint32_t)(int32_t)(int16_t)(ARG(0) - 0x60);
    ARG(0) &= 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < 193;
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; with +77 set cleared, the state (+7) on and 0x0895A71C 0 and 1; then its
 * +83 timer down, marking its character's bit in 0x092E1233 when out. */
SFA_FUNC(0895811C, pieces_timer83) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    int go = ARG(0) != 0;
    ARG(0) = c->r[16] + 0x52;
    if (go) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0; f_0895A71C(c);
        ARG(0) = c->r[16];
        c->r[5] = 1; f_0895A71C(c);
        ARG(0) = c->r[16] + 0x52;
    }
    ARG(0) += 1;
    c->r[5] = (uint32_t)S8(ARG(0)) - 1;
    c->r[6] = c->r[5] << 24;
    *B(ARG(0)) = (uint8_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 337);
        c->r[5] = 1;
        ARG(0) = c->r[5] << (ARG(0) & 31);
        c->r[5] = 0x092E1228u;
        c->r[6] = (uint32_t)S8(c->r[5] + 11);
        ARG(0) = c->r[6] | ARG(0);
        *B(c->r[5] + 11) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): landing (0x08952500 negative, +75 negative, y -0x6000, at the floor) state 5,
 * grounded with +235 cleared, 0x0887C614 and move +194 * 2 + 0x1D; else 0x08861848. */
SFA_FUNC(08951890, land_by_194_1d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08952500(c);
    int land = 0, mid = 0;
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            c->r[5] = 0xFFFFA000u;
            c->r[6] = (uint32_t)S16(c->r[16] + 22);
            *W(c->r[16] + 108) = c->r[5];
            c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[6];
            land = c->r[5] == 0;
            mid = !land;
            c->r[5] = 5;
        }
    }
    if (land) {
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = 0;
        *B(c->r[16] + 235) = 0;
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 20) = 0;
        ARG(0) = c->r[16]; f_0887C614(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] = ((c->r[5] << 1) + 0x1D) & 0xFFFF;
        f_088616EC(c);
    } else if (mid) { ARG(0) = c->r[16]; f_08861848(c); }
    else { ARG(0) = c->r[16]; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08956880; rising slower than 2 the first time (+828's +8) move 0xF; falling the state
 * (+7) on, thrown (x 1.5, +100 -8), sound 0x207 and move 7; else 0x08956840 and 0x08861848. */
SFA_FUNC(089540E0, apex_move_f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08956880(c);
    ARG(0) = *W(c->r[16] + 100);
    c->r[5] = 0x20000;
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    int slow = c->r[5] != 0;
    c->r[5] = c->r[16] + 0x334;
    if (slow) {
        c->r[6] = (uint32_t)S8(c->r[5] + 8);
        if (c->r[6] == 0) {
            ARG(0) = 1;
            *B(c->r[5] + 8) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0xF; f_088616EC(c);
            goto done;
        }
    }
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0x20000;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] + 0xFFFF8000u;
        *W(c->r[16] + 96) = ARG(0);
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        ARG(0) = 0xFFF80000u;
        *W(c->r[16] + 100) = ARG(0);
        ARG(0) = c->r[16];
        c->r[6] = 0x207; f_0887C408(c);
        ARG(0) = c->r[16];
        c->r[5] = 7; f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; f_08956840(c);
        ARG(0) = c->r[16]; f_08861848(c);
    }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08956880; rising slower than 2 the first time (+828's +8) move 0x10; falling the state
 * (+7) on with +830 10, and for +194 0 state 15 stopped with move 0xB; else 0x08956840 and
 * 0x08861848. */
SFA_FUNC(08954C7C, apex_move_10) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08956880(c);
    ARG(0) = *W(c->r[16] + 100);
    c->r[5] = 0x20000;
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    int slow = c->r[5] != 0;
    c->r[5] = c->r[16] + 0x334;
    if (slow) {
        c->r[6] = (uint32_t)S8(c->r[5] + 8);
        if (c->r[6] == 0) {
            ARG(0) = 1;
            *B(c->r[5] + 8) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x10; f_088616EC(c);
            goto done;
        }
    }
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xA;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16] + 0x334;
        *B(ARG(0) + 2) = (uint8_t)c->r[5];
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        int other = ARG(0) != 0;
        ARG(0) = 0xF;
        if (!other) {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *W(c->r[16] + 104) = 0;
            *W(c->r[16] + 96) = 0;
            ARG(0) = c->r[16];
            c->r[5] = 0xB; f_088616EC(c);
        }
    } else {
        ARG(0) = c->r[16]; f_08956840(c);
        ARG(0) = c->r[16]; f_08861848(c);
    }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the state (+7) on, x 160 toward its side, 0x0895A71C 2 and 3, the +82 timer 32, +108
 * at 0x08821330's x, sound 0x207, +1 set and 0x0886163C (0x40). */
SFA_FUNC(08957CFC, warp_move40) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    if (c->r[5] == 0) ARG(0) += 0xFFFFFF60u;
    else ARG(0) += 0xA0;
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 2; f_0895A71C(c);
    ARG(0) = c->r[16];
    c->r[5] = 3; f_0895A71C(c);
    ARG(0) = 0x20;
    c->r[5] = c->r[16] + 0x52;
    *B(c->r[5]) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[2] + 18);
    c->r[5] = c->r[16] + 0x6C;
    *H(c->r[5]) = (uint16_t)ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    ARG(0) = c->r[16];
    c->r[6] = 0x207; f_0887C408(c);
    ARG(0) = 1;
    *B(c->r[16] + 1) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0x40; f_0886163C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887C408(Cpu *c);
void f_0887CE20(Cpu *c);
void f_08950E50(Cpu *c);
void f_08950EC4(Cpu *c);
void f_089524C4(Cpu *c);
void f_08956840(Cpu *c);
void f_08956880(Cpu *c);
void f_0896CA44(Cpu *c);
void f_089ACB8C(Cpu *c);

/* (fighter): fn1, fn2; landing (negative) stops the climb; its +820 frame count: at 0 the +821 step
 * on (mod 8) with +822 lowered by +824, and at 256 or below the state (+7) on with +822 256; then
 * fn3. */
static void sink_steps(Cpu *c, void (*fn1)(Cpu *), uint32_t b1, void (*fn2)(Cpu *), uint32_t b2,
                       void (*fn3)(Cpu *), uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; fn1(c);
    ARG(0) = c->r[16]; c->r[31] = b2; fn2(c);
    int neg = (int32_t)c->r[2] < 0;
    ARG(0) = c->r[16] + 0x334;
    if (neg) { *W(c->r[16] + 108) = 0; *W(c->r[16] + 100) = 0; }
    c->r[5] = *B(ARG(0)) - 1;
    *B(ARG(0)) = (uint8_t)c->r[5];
    c->r[5] &= 0xFF;
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 1);
        c->r[6] = (uint32_t)S16(ARG(0) + 2);
        c->r[5] += 1;
        *B(ARG(0) + 1) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)S16(ARG(0) + 4);
        c->r[7] = *B(ARG(0) + 1);
        c->r[5] = c->r[6] - c->r[5];
        c->r[6] = c->r[7] & 7;
        *H(ARG(0) + 2) = (uint16_t)c->r[5];
        *B(ARG(0) + 1) = (uint8_t)c->r[6];
        c->r[5] = (uint32_t)S16(ARG(0) + 2);
        c->r[5] = (int32_t)c->r[5] < 257;
        if (c->r[5] != 0) {
            c->r[5] = *B(c->r[16] + 7);
            c->r[6] = 0x100;
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            *H(ARG(0) + 2) = (uint16_t)c->r[6];
        }
        ARG(0) = c->r[16]; c->r[31] = b3; fn3(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089508C4, sink_steps_0e50) { sink_steps(c, f_08950EC4, 0x089508D8u, f_089524C4, 0x089508E0u, f_08950E50, 0x0895095Cu); }

/* (fighter): with +75 negative the state (+7) on, sound 0x225 and move 0x14; else 0x0886E3CC (…, 4)
 * for itself and its owner from the 0x08A82F54 pair by +194, 0x08956840 and 0x08861848. */
SFA_FUNC(089551C0, hit_or_e3cc) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[6] = 0x225; f_0887C408(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x14; f_088616EC(c);
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[17] = 0x08A82F54u;
        ARG(0) += c->r[17];
        c->r[5] = *B(ARG(0));
        ARG(0) = c->r[16];
        c->r[6] = 4; f_0886E3CC(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = *W(c->r[16] + 92);
        ARG(0) += c->r[17];
        c->r[6] = *B(ARG(0) + 1);
        ARG(0) = c->r[5];
        c->r[5] = c->r[6];
        c->r[6] = 4; f_0886E3CC(c);
        ARG(0) = c->r[16]; f_08956840(c);
        ARG(0) = c->r[16]; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x08956840, 0x08956880; its +831 count down (at 0 the state (+7) on, grounded at the
 * floor); else landing at the floor does the same; then 0x08861848. */
SFA_FUNC(089555DC, count_or_land) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08956840(c);
    ARG(0) = c->r[16]; f_08956880(c);
    c->r[5] = c->r[16] + 0x334;
    ARG(0) = (uint32_t)S8(c->r[5] + 3);
    int zero = ARG(0) == 0;
    ARG(0) -= 1;
    if (!zero) {
        c->r[6] = ARG(0) << 24;
        *B(c->r[5] + 3) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
        if (ARG(0) == 0) {
            ARG(0) = *B(c->r[16] + 7);
            c->r[5] = (uint32_t)S16(c->r[16] + 132);
            ARG(0) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *B(c->r[16] + 73) = 0;
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
            ARG(0) = c->r[16]; f_08861848(c);
            goto done;
        }
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[16]; f_08861848(c);
    }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): moving back the state (+7) on with step -0x6000; else 0x08956840 and on +123 (cleared),
 * with its owner grounded and +117 not 0xFF: +112 negative the same, else state 7 with +235 set;
 * then 0x08861848. */
SFA_FUNC(08955704, owner_check_step) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 96);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xFFFFA000u;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 104) = c->r[5];
    } else {
        ARG(0) = c->r[16]; f_08956840(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 123);
        if (ARG(0) != 0) {
            ARG(0) = *W(c->r[16] + 92);
            *B(c->r[16] + 123) = 0;
            c->r[5] = (uint32_t)S8(ARG(0) + 73);
            if (c->r[5] == 0) {
                c->r[5] = *B(ARG(0) + 117);
                c->r[6] = 0xFF;
                if (c->r[5] != c->r[6]) {
                    ARG(0) = (uint32_t)S16(ARG(0) + 112);
                    int pos = (int32_t)ARG(0) >= 0;
                    ARG(0) = 7;
                    if (!pos) {
                        ARG(0) = *B(c->r[16] + 7);
                        c->r[5] = 0xFFFFA000u;
                        ARG(0) += 1;
                        *B(c->r[16] + 7) = (uint8_t)ARG(0);
                        *W(c->r[16] + 104) = c->r[5];
                    } else {
                        c->r[5] = 1;
                        *B(c->r[16] + 7) = (uint8_t)ARG(0);
                        *B(c->r[16] + 235) = (uint8_t)c->r[5];
                    }
                }
            }
        }
    }
    ARG(0) = c->r[16]; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with +386 set 0x0896CA44; else reset to state 1/0/7/0 (+236 11, +235 set, +194 2,
 * facing from +697, the owner's +127 0x15, +573 0x19), move 0x31 and +777 set. */
SFA_FUNC(0896C9A4, reset_m31_ca44) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) { ARG(0) = c->r[16]; f_0896CA44(c); }
    else {
        ARG(0) = 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        ARG(0) = 7;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = (uint8_t)ARG(0);
        ARG(0) = 0xB;
        *B(c->r[16] + 7) = 0;
        *B(c->r[16] + 236) = (uint8_t)ARG(0);
        c->r[17] = 1;
        *B(c->r[16] + 696) = 0;
        *B(c->r[16] + 235) = (uint8_t)c->r[17];
        ARG(0) = 2;
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 194) = (uint8_t)ARG(0);
        *B(c->r[16] + 127) = 0;
        ARG(0) = *W(c->r[16] + 92);
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        c->r[5] = 0x15;
        *B(ARG(0) + 127) = (uint8_t)c->r[5];
        ARG(0) = 0x19;
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x31; f_088616EC(c);
        *B(c->r[16] + 777) = (uint8_t)c->r[17];
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): state 1, +262 set; with +373 +235 cleared and +78 from facing ^ +497, else +644 2;
 * 0x08837098, a dash (x 11.5, or 8 with +193; step -0x3000), +549 -1 (0 with +80), move 0x14,
 * 0x0887CE20 and 0x089ACB8C. */
SFA_FUNC(089AC9EC, dash_m14) {
    c->r[29] -= 0x20;
    c->r[5] = 1;
    *B(ARG(0) + 262) = (uint8_t)c->r[5];
    c->r[6] = (uint32_t)S8(ARG(0) + 373);
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[6] != 0) {
        ARG(0) = *B(c->r[16] + 11);
        c->r[5] = (uint32_t)S8(c->r[16] + 497);
        *B(c->r[16] + 235) = 0;
        ARG(0) ^= c->r[5];
        *B(c->r[16] + 78) = (uint8_t)ARG(0);
    } else {
        ARG(0) = 2;
        *B(c->r[16] + 644) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; f_08837098(c);
    ARG(0) = 0xFFFFD000u;
    *W(c->r[16] + 104) = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    ARG(0) = 0xB8000;
    if (c->r[5] != 0) ARG(0) = 0x80000;
    *W(c->r[16] + 96) = ARG(0);
    c->r[5] = 0xFFFFFFFFu;
    ARG(0) = (uint32_t)S8(c->r[16] + 80);
    *B(c->r[16] + 549) = (uint8_t)c->r[5];
    if (ARG(0) != 0) *B(c->r[16] + 549) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0x14; f_088616EC(c);
    ARG(0) = c->r[16]; f_0887CE20(c);
    ARG(0) = c->r[16]; f_089ACB8C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08821384(Cpu *c);
void f_08821424(Cpu *c);
void f_088219B0(Cpu *c);
void f_089529CC(Cpu *c);
void f_08957730(Cpu *c);

/* (obj): at +3 2 0x089529CC; else unless the round is stopped it moves (x by its speed) and steps
 * on (+4) once 32 or more past its +112 mark; then 0x088219B0, 0x08821384 and 0x08821424. */
SFA_FUNC(08952910, move_past_mark) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 3);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == c->r[6]) { ARG(0) = c->r[16]; f_089529CC(c); }
    else {
        ARG(0) = (uint32_t)S8(0x092E124Du);
        if (ARG(0) == 0) {
            ARG(0) = *W(c->r[16] + 16);
            c->r[5] = *W(c->r[16] + 96);
            c->r[6] = (uint32_t)S16(c->r[16] + 112);
            ARG(0) += c->r[5];
            *W(c->r[16] + 16) = ARG(0);
            ARG(0) = (uint32_t)S16(c->r[16] + 18);
            c->r[5] = *B(c->r[16] + 11);
            ARG(0) = (ARG(0) - c->r[6]) << 16;
            ARG(0) = (uint32_t)((int32_t)ARG(0) >> 16);
            if (c->r[5] == 0) ARG(0) = (uint32_t)((int32_t)((0 - ARG(0)) << 16) >> 16);
            ARG(0) += 0x20;
            ARG(0) = (int32_t)ARG(0) < 64;
            if (ARG(0) == 0) {
                ARG(0) = *B(c->r[16] + 4) + 1;
                *B(c->r[16] + 4) = (uint8_t)ARG(0);
            }
        }
        ARG(0) = c->r[16]; f_088219B0(c);
        ARG(0) = c->r[16]; f_08821384(c);
        ARG(0) = c->r[16]; f_08821424(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): started from its parent (+88): the state (+4) on, layer 3, colours / position / look /
 * facing / floor / character / +164 copied, 0x08957730 and the +3 handler from 0x08A832A0. */
SFA_FUNC(089571B8, copy_parent_by_3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    c->r[5] = *W(c->r[16] + 88);
    ARG(0) += 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[5] + 12); *B(c->r[16] + 12) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[5] + 13); *B(c->r[16] + 13) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[5] + 18); *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[5] + 22); *H(c->r[16] + 22) = (uint16_t)ARG(0);
    c->r[6] = 3;
    ARG(0) = *B(c->r[5] + 14);
    *B(c->r[16] + 9) = (uint8_t)c->r[6];
    *B(c->r[16] + 14) = (uint8_t)ARG(0);
    ARG(0) = *H(c->r[5] + 24); *H(c->r[16] + 24) = (uint16_t)ARG(0);
    ARG(0) = *B(c->r[5] + 11); *B(c->r[16] + 11) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[5] + 132); *H(c->r[16] + 132) = (uint16_t)ARG(0);
    c->r[6] = *H(c->r[5] + 86); *H(c->r[16] + 86) = (uint16_t)c->r[6];
    ARG(0) = c->r[16];
    c->r[5] = *W(c->r[5] + 164);
    *W(c->r[29] + 20) = c->r[31];
    *W(c->r[16] + 164) = c->r[5];
    f_08957730(c);
    ARG(0) = *B(c->r[16] + 3);
    c->r[5] = 0x08A832A0u;
    ARG(0) <<= 2;
    ARG(0) += c->r[5];
    c->r[5] = *W(ARG(0));
    ARG(0) = c->r[16]; rt_call_indirect(c, c->r[5]);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}


void f_0886B058(Cpu *c);
void f_089ADC14(Cpu *c);
void f_089ADC84(Cpu *c);
void f_089ADE08(Cpu *c);
void f_089ADE7C(Cpu *c);

/* (obj): falling (+100 negative) with +193 matching want and its owner within 24 on x (or the
 * owner's +238 set) 0x0886B058 (snd) set goes to fn1; else the +82 count down and at 0 fn2. */
static void near_owner_count(Cpu *c, int want193, uint32_t snd, uint32_t bs, void (*fn1)(Cpu *),
                             uint32_t b1, void (*fn2)(Cpu *), uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 100);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) goto done;
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    if ((ARG(0) != 0) != want193) goto done;
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 238);
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = (uint32_t)S16(ARG(0) + 18);
        ARG(0) = (uint32_t)((int32_t)((c->r[5] - ARG(0)) << 16) >> 16);
        if ((int32_t)ARG(0) >= 0) ARG(0) = (int32_t)ARG(0) < 25;
        else {
            ARG(0) = (uint32_t)((int32_t)((0 - ARG(0)) << 16) >> 16);
            ARG(0) = (int32_t)ARG(0) < 25;
        }
        int near = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!near) goto done;
        c->r[5] = snd; c->r[31] = bs; f_0886B058(c);
        if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = b1; fn1(c); goto done; }
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = b2; fn2(c); }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089ADAC4, near_owner_5e) { near_owner_count(c, 0, 0x5E, 0x089ADB34u, f_089ADC14, 0x089ADB68u, f_089ADC84, 0x089ADB80u); }

SFA_FUNC(089ADCB8, near_owner_5f) { near_owner_count(c, 1, 0x5F, 0x089ADD28u, f_089ADE08, 0x089ADD5Cu, f_089ADE7C, 0x089ADD74u); }


void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886B880(Cpu *c);
void f_0886B954(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_08950E50(Cpu *c);

/* (fighter): with +75 negative the state (+7) on, airborne, its +828 block set from the table entry
 * by +194 (+829 cleared), thrown (x 3.5 by facing, +100 4, y -0x6000) and fn; else 0x08861848. */
static void hit_throw_table(Cpu *c, uint32_t table, void (*fn)(Cpu *), uint32_t bf, uint32_t b18) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = b18; f_08861848(c); }
    else {
        c->r[5] = *B(ARG(0) + 7);
        c->r[6] = 1;
        c->r[5] += 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        *B(ARG(0) + 73) = (uint8_t)c->r[6];
        c->r[5] = ARG(0) + 0x334;
        *B(c->r[5] + 1) = 0;
        c->r[6] = (uint32_t)S8(ARG(0) + 194);
        c->r[7] = table;
        c->r[8] = c->r[6] + c->r[6];
        c->r[6] += c->r[8];
        c->r[6] += c->r[6];
        c->r[6] += c->r[7];
        c->r[7] = (uint32_t)S16(c->r[6] + 2);
        *H(c->r[5] + 4) = (uint16_t)c->r[7];
        c->r[7] = (uint32_t)S16(c->r[6] + 4);
        *H(c->r[5] + 8) = (uint16_t)c->r[7];
        c->r[6] = (uint32_t)S16(c->r[6]);
        c->r[7] = 0x40000;
        *H(c->r[5] + 2) = (uint16_t)c->r[6];
        *H(c->r[5] + 6) = (uint16_t)c->r[6];
        c->r[5] = c->r[7] + 0xFFFF8000u;
        c->r[6] = *B(ARG(0) + 11);
        *W(ARG(0) + 96) = c->r[5];
        if (c->r[6] == 0) {
            c->r[5] = 0 - *W(ARG(0) + 96);
            *W(ARG(0) + 96) = c->r[5];
        }
        *W(ARG(0) + 104) = 0;
        c->r[5] = 0x40000;
        c->r[6] = 0xFFFFA000u;
        *W(ARG(0) + 100) = c->r[5];
        *W(ARG(0) + 108) = c->r[6];
        c->r[31] = bf; fn(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(08950804, hit_throw_0e50) { hit_throw_table(c, 0x08A7E838u, f_08950E50, 0x089508A4u, 0x089508B8u); }

/* (obj): with +77 set 0x0886E3CC (8, 8) for itself and its owner, +77 cleared and 0x0886B68C (0x2A):
 * set gives the state (+7) on and move 5; else with the owner's +698 clear, or 0x0886B954 after
 * 0x0886B880, the same; otherwise 0x08861848. */
SFA_FUNC(0895A2EC, hit_move5) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16];
        c->r[5] = 8; c->r[6] = 8; f_0886E3CC(c);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 8; c->r[6] = 8; f_0886E3CC(c);
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0x2A; f_0886B68C(c);
        if (c->r[2] != 0) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 5; f_088616EC(c);
            goto done;
        }
    }
    ARG(0) = *W(c->r[16] + 92);
    ARG(0) = (uint32_t)S8(ARG(0) + 698);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; f_0886B880(c);
        ARG(0) = c->r[16]; f_0886B954(c);
        if (c->r[2] == 0) { ARG(0) = c->r[16]; f_08861848(c); goto done; }
    }
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) = c->r[16];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = 5; f_088616EC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_0882196C(Cpu *c);
void f_088219B0(Cpu *c);
void f_088616EC(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887DD30(Cpu *c);
void f_08956840(Cpu *c);
void f_08956880(Cpu *c);
void f_08956FF4(Cpu *c);

/* (obj): +1 cleared; for another character than its parent's 0x08956FF4; while the parent's move
 * (+296) shows piece +10 it sits on the parent (+1 set) and on a new piece 0x0882196C from the
 * 0x08A7EBC0 table (0x08A7EDCC with +386 negative), else 0x088219B0; without a piece +78 cleared. */
SFA_FUNC(08956F1C, follow_parent_piece) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 88);
    *B(ARG(0) + 1) = 0;
    ARG(2) = *B(ARG(0) + 3);
    ARG(3) = (uint32_t)S8(ARG(1) + 338);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) != ARG(3)) { f_08956FF4(c); goto done; }
    ARG(2) = *W(ARG(1) + 296);
    ARG(2) = *B(ARG(2) + 10);
    if (ARG(2) == 0) { *B(ARG(0) + 78) = 0; goto done; }
    ARG(3) = (uint32_t)S16(ARG(1) + 18);
    c->r[8] = 1;
    *H(ARG(0) + 18) = (uint16_t)ARG(3);
    ARG(3) = (uint32_t)S16(ARG(1) + 22);
    *H(ARG(0) + 22) = (uint16_t)ARG(3);
    ARG(3) = *B(ARG(1) + 11);
    c->r[9] = (uint32_t)S8(ARG(0) + 78);
    *B(ARG(0) + 11) = (uint8_t)ARG(3);
    *B(ARG(0) + 1) = (uint8_t)c->r[8];
    if (ARG(2) == c->r[9]) { f_088219B0(c); goto done; }
    *B(ARG(0) + 78) = (uint8_t)ARG(2);
    ARG(3) = (uint32_t)S8(ARG(1) + 386);
    ARG(1) = ARG(2) << 2;
    if ((int32_t)ARG(3) >= 0) {
        ARG(2) = 0x08A7EBC0u;
        ARG(1) += ARG(2);
        ARG(1) = *W(ARG(1));
        f_0882196C(c);
    } else {
        ARG(2) = 0x08A7EDCCu;
        ARG(1) += ARG(2);
        ARG(1) = *W(ARG(1));
        f_0882196C(c);
    }
done:
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x08956880; landing (at the floor) the state (+7) on, 0x0887DD30 (0x46), 0x0886E3CC
 * (…, 4) for itself and its owner from the 0x08A82F54 pair by +194, grounded, 0x092E124B and +830
 * 10 and move 8; else 0x08956840. */
SFA_FUNC(08954AD0, land_e3cc_8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    f_08956880(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_08956840(c); }
    else {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x46; f_0887DD30(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[17] = 0x08A82F54u;
        ARG(0) += c->r[17];
        c->r[5] = *B(ARG(0));
        ARG(0) = c->r[16];
        c->r[6] = 4; f_0886E3CC(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = *W(c->r[16] + 92);
        ARG(0) += c->r[17];
        c->r[6] = *B(ARG(0) + 1);
        ARG(0) = c->r[5];
        c->r[5] = c->r[6];
        c->r[6] = 4; f_0886E3CC(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        c->r[5] = 0x092E1228u;
        ARG(0) = 0xA;
        c->r[6] = c->r[16] + 0x334;
        *B(c->r[5] + 35) = (uint8_t)ARG(0);
        *B(c->r[6] + 2) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 8; f_088616EC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_08822D2C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0887C614(Cpu *c);
void f_089524C4(Cpu *c);
void f_089AB8F4(Cpu *c);

/* (fighter): with 0x089524C4 negative and at or below its floor: state 9, turned round, grounded
 * (+22 at the floor, +20 0), 0x0887C614 and move 0x2C; else with +75 negative the +820 count down:
 * at 0 the state (+7) on and move 0x2B, else move +194 * 2 + 0x26; with +75 not negative 0x08861848. */
SFA_FUNC(08950C8C, land_turn_or_count) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_089524C4(c);
    int land = 0;
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        land = c->r[5] == 0;
    }
    if (land) {
        c->r[5] = *B(c->r[16] + 11);
        c->r[6] = 9;
        *B(c->r[16] + 7) = (uint8_t)c->r[6];
        c->r[5] ^= 1;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        c->r[5] = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *B(c->r[16] + 73) = 0;
        ARG(0) = 0;
        *H(c->r[16] + 20) = 0;
        ARG(0) = c->r[16]; f_0887C614(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x2C; f_088616EC(c);
        goto done;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    {
        int pos = (int32_t)ARG(0) >= 0;
        ARG(0) = c->r[16] + 0x334;
        if (pos) { ARG(0) = c->r[16]; f_08861848(c); goto done; }
    }
    c->r[5] = *B(ARG(0)) - 1;
    *B(ARG(0)) = (uint8_t)c->r[5];
    ARG(0) = c->r[5] & 0xFF;
    if (ARG(0) != 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] = ((c->r[5] << 1) + 0x26) & 0xFFFF; f_088616EC(c);
    } else {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x2B; f_088616EC(c);
    }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; with +77 set state 2, +82 4 and an 0x08822D2C (0x25, 0) child set up by
 * 0x089AB8F4 (+260 11, +311 2, +312 8); with +251 set and +286 not below +662 a second one with +280
 * from +662. */
SFA_FUNC(089AB808, spawn_ab8f4) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[20];
    *W(c->r[29] + 36) = c->r[31];
    c->r[16] = ARG(0); f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    {
        int clear = ARG(0) == 0;
        ARG(0) = 2;
        if (clear) goto done;
    }
    c->r[5] = 4;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *H(c->r[16] + 82) = (uint16_t)c->r[5];
    ARG(0) = c->r[16];
    c->r[5] = 0x25; c->r[6] = 0; f_08822D2C(c);
    c->r[20] = c->r[2];
    ARG(0) = c->r[16];
    if (c->r[20] == 0) goto done;
    c->r[5] = c->r[20]; f_089AB8F4(c);
    c->r[19] = 0xB;
    c->r[18] = 2;
    *B(c->r[20] + 260) = (uint8_t)c->r[19];
    c->r[17] = 8;
    *B(c->r[20] + 311) = (uint8_t)c->r[18];
    *B(c->r[20] + 312) = (uint8_t)c->r[17];
    ARG(0) = (uint32_t)S8(c->r[16] + 251);
    if (ARG(0) == 0) goto done;
    ARG(0) = (uint32_t)S16(c->r[16] + 286);
    c->r[5] = (uint32_t)S16(c->r[16] + 662);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    {
        int below = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (below) goto done;
    }
    c->r[5] = 0x25; c->r[6] = 0; f_08822D2C(c);
    c->r[20] = c->r[2];
    ARG(0) = c->r[16];
    if (c->r[20] == 0) goto done;
    c->r[5] = c->r[20]; f_089AB8F4(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 662);
    *B(c->r[20] + 260) = (uint8_t)c->r[19];
    *B(c->r[20] + 280) = (uint8_t)ARG(0);
    *B(c->r[20] + 311) = (uint8_t)c->r[18];
    *B(c->r[20] + 312) = (uint8_t)c->r[17];
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[20] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}



void f_08821424(Cpu *c);
void f_088219B0(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887C408(Cpu *c);
void f_08956840(Cpu *c);
void f_08956880(Cpu *c);
void f_0895768C(Cpu *c);
void f_08957704(Cpu *c);

/* (fighter): 0x08956880; rising slowly (y below 2) with +838 clear it is set and move 0xF; else
 * falling (y negative) the state (+7) on, y -8, 0x0887C408 (+337, 0x20A), 0x0886E3CC (.., 4) for
 * itself and its owner from the 0x08A82F54 pair by +194 and move 7; then 0x08956840 and 0x08861848. */
SFA_FUNC(089549E4, fall_e3cc_7) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0); f_08956880(c);
    ARG(0) = *W(c->r[16] + 100);
    c->r[5] = 0x20000;
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    {
        int slow = c->r[5] != 0;
        c->r[5] = c->r[16] + 0x334;
        if (slow) {
            c->r[6] = (uint32_t)S8(c->r[5] + 8);
            if (c->r[6] == 0) {
                ARG(0) = 1;
                *B(c->r[5] + 8) = (uint8_t)ARG(0);
                ARG(0) = c->r[16];
                c->r[5] = 0xF; f_088616EC(c);
                goto done;
            }
        }
    }
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0xFFF80000u;
        *W(c->r[16] + 100) = ARG(0);
        ARG(0) = c->r[16];
        c->r[6] = 0x20A; f_0887C408(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 0x08A80000u;
        c->r[17] = 0x08A82F54u;
        ARG(0) += c->r[17];
        c->r[5] = *B(ARG(0));
        ARG(0) = c->r[16];
        c->r[6] = 4; f_0886E3CC(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = *W(c->r[16] + 92);
        ARG(0) += c->r[17];
        c->r[6] = *B(ARG(0) + 1);
        ARG(0) = c->r[5];
        c->r[5] = c->r[6];
        c->r[6] = 4; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 7; f_088616EC(c);
    }
    ARG(0) = c->r[16]; f_08956840(c);
    ARG(0) = c->r[16]; f_08861848(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): step 0: on 0x0895768C a hop (x 0x2000, mirrored when +3 bit 0 differs from the facing;
 * y 0x1C000 falling 0x1800) from the floor and the step on, then 0x088219B0; step 1: on 0x0895768C
 * the step on at the floor and 0x08957704 (0x18 + +3 bit 0), then 0x088219B0; always 0x08821424. */
SFA_FUNC(08957418, hop_then_7704) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1;
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; f_0895768C(c);
        if (c->r[2] != 0) {
            ARG(0) = *B(c->r[16] + 3);
            c->r[5] = 0x2000;
            *W(c->r[16] + 96) = c->r[5];
            c->r[5] = *B(c->r[16] + 11);
            ARG(0) &= 1;
            c->r[5] = ARG(0) ^ c->r[5];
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
            *W(c->r[16] + 100) = ARG(0);
            *W(c->r[16] + 108) = c->r[5];
        }
        ARG(0) = c->r[16]; f_088219B0(c);
    } else if (ARG(0) == c->r[5]) {
        ARG(0) = c->r[16]; f_0895768C(c);
        if (c->r[2] != 0) {
            ARG(0) = *B(c->r[16] + 5);
            c->r[5] = (uint32_t)S16(c->r[16] + 132);
            ARG(0) += 1;
            c->r[6] = *B(c->r[16] + 3);
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
            c->r[5] = (c->r[6] & 1) + 0x18;
            ARG(0) = c->r[16]; f_08957704(c);
        }
        ARG(0) = c->r[16]; f_088219B0(c);
    }
    ARG(0) = c->r[16]; f_08821424(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08822D2C(Cpu *c);
void f_08861848(Cpu *c);
void f_0895A71C(Cpu *c);

/* (fighter): unless +77 is set: the state (+7) on, 0x0895A71C (7), an 0x08822D2C (0x1D, 0) child
 * copying its settings (+121/+122, +194 into +346, +14, +11, +38, +18, +22, +86 from +337, +164,
 * parent +88, +255 5); then x speed (+194 << 16) + 0xD0000, y step -0x6000; always 0x08861848. */
SFA_FUNC(0895A028, spawn_copy_speed) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 7; f_0895A71C(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x1D; c->r[6] = 0; f_08822D2C(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            c->r[5] = (uint32_t)S8(c->r[16] + 122);
            c->r[6] = 5;
            *B(ARG(0) + 122) = (uint8_t)c->r[5];
            c->r[5] = (uint32_t)S8(c->r[16] + 121);
            *B(ARG(0) + 121) = (uint8_t)c->r[5];
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            *B(ARG(0) + 255) = (uint8_t)c->r[6];
            *B(ARG(0) + 346) = (uint8_t)c->r[5];
            *B(ARG(0) + 347) = 0;
            c->r[5] = *B(c->r[16] + 14);
            *B(ARG(0) + 14) = (uint8_t)c->r[5];
            c->r[5] = *B(c->r[16] + 11);
            *B(ARG(0) + 11) = (uint8_t)c->r[5];
            c->r[5] = (uint32_t)S16(c->r[16] + 38);
            *H(ARG(0) + 38) = (uint16_t)c->r[5];
            c->r[5] = (uint32_t)S16(c->r[16] + 18);
            *H(ARG(0) + 18) = (uint16_t)c->r[5];
            c->r[5] = (uint32_t)S16(c->r[16] + 22);
            *H(ARG(0) + 112) = 0;
            *H(ARG(0) + 22) = (uint16_t)c->r[5];
            *W(ARG(0) + 88) = c->r[16];
            c->r[5] = (uint32_t)S8(c->r[16] + 337);
            *H(ARG(0) + 86) = (uint16_t)c->r[5];
            c->r[5] = *W(c->r[16] + 164);
            *W(ARG(0) + 164) = c->r[5];
        }
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 0xD0000;
        ARG(0) = (ARG(0) << 16) + c->r[5];
        c->r[5] = 0xFFFFA000u;
        *W(c->r[16] + 96) = ARG(0);
        *W(c->r[16] + 104) = c->r[5];
    }
    ARG(0) = c->r[16]; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08821424(Cpu *c);
void f_0882196C(Cpu *c);
void f_088219B0(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08864888(Cpu *c);
void f_0886AE04(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_089524C4(Cpu *c);
void f_08956840(Cpu *c);
void f_08956880(Cpu *c);
void f_089AFC08(Cpu *c);

/* (obj, owner): while the owner's +338 matches +3 and the +82 wait lasts: with the owner's +77 clear
 * +78 cleared; positive it follows the owner (24 back when facing), and when +78 changes 0x0882196C
 * with the table entry before +78, else 0x088219B0 and 0x08821424; otherwise 0x088FC7C8 (obj, owner). */
static void follow_owner_frame(Cpu *c, uint32_t base, void (*fn)(Cpu *), uint32_t tab) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(c->r[5] + 338);
    c->r[7] = *B(ARG(0) + 3);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[5];
    if (c->r[6] != c->r[7]) {
        c->r[5] = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = base + 0x100; fn(c);
        goto done;
    }
    c->r[5] = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[6] = c->r[5] << 16;
    *H(c->r[16] + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    {
        int out = (int32_t)c->r[5] < 0;
        c->r[5] = ARG(0);
        if (out) { ARG(0) = c->r[16]; c->r[31] = base + 0xEC; fn(c); goto done; }
    }
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    if (c->r[5] == 0) { *B(c->r[16] + 78) = 0; goto done; }
    {
        int pos = (int32_t)c->r[5] >= 0;
        c->r[5] = ARG(0);
        if (!pos) { ARG(0) = c->r[16]; c->r[31] = base + 0x60; fn(c); goto done; }
    }
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    *H(c->r[16] + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 22);
    *B(c->r[16] + 11) = 0;
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    c->r[5] = *B(ARG(0) + 11);
    if (c->r[5] != 0) {
        c->r[5] = (uint32_t)S16(c->r[16] + 18) - 24;
        *H(c->r[16] + 18) = (uint16_t)c->r[5];
    }
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    if (c->r[6] != c->r[5]) {
        *B(c->r[16] + 78) = (uint8_t)c->r[5];
        ARG(0) = (uint32_t)S8(c->r[16] + 78);
        c->r[5] = tab;
        ARG(0) = (ARG(0) << 2) + c->r[5];
        c->r[5] = *W(ARG(0) - 4);
        ARG(0) = c->r[16]; c->r[31] = base + 0xDC; f_0882196C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = base + 0xAC; f_088219B0(c);
        ARG(0) = c->r[16]; c->r[31] = base + 0xB4; f_08821424(c);
    }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089AFAF8, follow_owner_frame_b) { follow_owner_frame(c, 0x089AFAF8u, f_089AFC08, 0x08A9EB2Cu); }

/* (fighter): state 1; on 0x0886AE04 (0x92) +82 12 and move 4 (facing flipped toward 0x092E88B2
 * with +373 set, or by +754 bit 0); else on 0x089524C4 (or once below its floor) the state up 2 and
 * move 2, otherwise 0x08864888. */
SFA_FUNC(08952224, catch_or_land) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0x92; f_0886AE04(c);
    if (c->r[2] == 0) {
        ARG(0) = c->r[16]; f_089524C4(c);
        if ((int32_t)c->r[2] < 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            c->r[5] = (uint32_t)S16(c->r[16] + 22);
            ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
            if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08864888(c); goto done; }
        }
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 2;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 2; f_088616EC(c);
        goto done;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    ARG(0) = 0xC;
    if (c->r[5] != 0) {
        *B(c->r[16] + 11) = 0;
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        c->r[6] = (uint32_t)S16(0x092E88A0u + 18) + 0xC0;
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
        if (c->r[5] != 0) {
            c->r[5] = *B(c->r[16] + 11) ^ 1;
            *B(c->r[16] + 11) = (uint8_t)c->r[5];
        }
    } else {
        c->r[5] = *H(c->r[16] + 754) & 1;
        if (c->r[5] != 0) {
            c->r[5] = *B(c->r[16] + 11) ^ 1;
            *B(c->r[16] + 11) = (uint8_t)c->r[5];
        }
    }
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 4; f_088616EC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08956880; above its floor 0x08956840 and 0x08861848; landing the state (+7) on,
 * 0x0886B68C (0x08A8312C entry by +194), grounded, +822 16, 0x092E124B from the 0x08A83128 table,
 * 0x0886E3CC (.., 4) for itself and its owner from the 0x08A82F54 pair and move 8. */
SFA_FUNC(08954198, land_b68c_8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0); f_08956880(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; f_08956840(c);
        ARG(0) = c->r[16]; f_08861848(c);
        goto done;
    }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] + c->r[5];
    c->r[5] = 0x08A8312Cu;
    ARG(0) += c->r[5];
    c->r[5] = *H(ARG(0));
    ARG(0) = c->r[16]; f_0886B68C(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    *B(c->r[16] + 73) = 0;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = 0x10;
    c->r[5] = c->r[16] + 0x334;
    *B(c->r[5] + 2) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0x08A83128u;
    ARG(0) += c->r[5];
    ARG(0) = *B(ARG(0));
    c->r[5] = 0x092E1228u;
    *B(c->r[5] + 35) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[17] = 0x08A82F54u;
    ARG(0) += c->r[17];
    c->r[5] = *B(ARG(0));
    ARG(0) = c->r[16];
    c->r[6] = 4; f_0886E3CC(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = *W(c->r[16] + 92);
    ARG(0) += c->r[17];
    c->r[6] = *B(ARG(0) + 1);
    ARG(0) = c->r[5];
    c->r[5] = c->r[6];
    c->r[6] = 4; f_0886E3CC(c);
    ARG(0) = c->r[16];
    c->r[5] = 8; f_088616EC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_08821424(Cpu *c);
void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886A530(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886DB2C(Cpu *c);
void f_0886E294(Cpu *c);
void f_0887684C(Cpu *c);
void f_088768F0(Cpu *c);
void f_088769D8(Cpu *c);
void f_0887C614(Cpu *c);
void f_08950E50(Cpu *c);
void f_08950EC4(Cpu *c);
void f_089524C4(Cpu *c);
void f_08956840(Cpu *c);
void f_08959E34(Cpu *c);

/* The 088FC158/089AF590 step (obj): unless the round is stopped or paused: first (+6 set) turned
 * round, +82 2, 0x088769D8 and by kind (+3) 0x0887684C (+346 + 0xE for 1, + 0xB for 4) or 0x088768F0; later the +82 count and at
 * its end reset to state 1/1/0/0/0 with x reversed and y stopped, then 0x088768F0; always
 * 0x08821424. */
static void turn_then_reset_e(Cpu *c, uint32_t base) {
    c->r[29] -= 0x20;
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[5] + 37);
    c->r[5] = (uint32_t)S8(c->r[5] + 78);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] | c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 6);
        if (ARG(0) == 0) {
            ARG(0) = *B(c->r[16] + 11);
            c->r[5] = 1;
            *B(c->r[16] + 6) = (uint8_t)c->r[5];
            ARG(0) ^= 1;
            c->r[5] = 2;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
            *H(c->r[16] + 82) = (uint16_t)c->r[5];
            ARG(0) = c->r[16]; c->r[31] = base + 0x5C; f_088769D8(c);
            ARG(0) = *B(c->r[16] + 3);
            c->r[5] = 1;
            int one = ARG(0) == c->r[5];
            c->r[5] = 4;
            if (one) {
                c->r[5] = (uint32_t)S8(c->r[16] + 346);
                ARG(0) = c->r[16];
                c->r[5] = (c->r[5] + 0xE) & 0xFFFF; c->r[31] = base + 0x80; f_0887684C(c);
            } else if (ARG(0) == c->r[5]) {
                c->r[5] = (uint32_t)S8(c->r[16] + 346);
                ARG(0) = c->r[16];
                c->r[5] = (c->r[5] + 0xB) & 0xFFFF; c->r[31] = base + 0xA4; f_0887684C(c);
            } else { ARG(0) = c->r[16]; c->r[31] = base + 0xB4; f_088768F0(c); }
        } else {
            ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
            c->r[5] = ARG(0) << 16;
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
            int wait = ARG(0) != 0;
            ARG(0) = 1;
            if (!wait) {
                *B(c->r[16]) = (uint8_t)ARG(0);
                c->r[5] = *W(c->r[16] + 96);
                *B(c->r[16] + 4) = (uint8_t)ARG(0);
                *B(c->r[16] + 5) = 0;
                *B(c->r[16] + 6) = 0;
                *B(c->r[16] + 7) = 0;
                ARG(0) = 0 - c->r[5];
                *W(c->r[16] + 96) = ARG(0);
                *W(c->r[16] + 100) = 0;
            }
            ARG(0) = c->r[16]; c->r[31] = base + 0x100; f_088768F0(c);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = base + 0x108; f_08821424(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* The 08902F3C/08950A04 bounce: f1, f2; when the +82 wait runs out it falls (y -4 .., or landing the
 * state (+7) on, 0x0887C614, at the floor and move +78 + 0x1E); while waiting the +820 frame
 * counter steps the +821 phase (0..7) adding +824 to +822 up to +826, then fnext. */
static void bounce_frames(Cpu *c, uint32_t base, void (*f1)(Cpu *), void (*f2)(Cpu *), void (*fnext)(Cpu *)) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = base + 0x14; f1(c);
    ARG(0) = c->r[16]; c->r[31] = base + 0x1C; f2(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    {
        int wait = (int32_t)ARG(0) >= 0;
        c->r[5] = c->r[16] + 0x334;
        if (!wait) {
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            c->r[5] = (uint32_t)S16(c->r[16] + 22);
            ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
            int above = ARG(0) != 0;
            ARG(0) = 0xFFFC0000u;
            if (!above) {
                c->r[5] = *B(c->r[16] + 7);
                ARG(0) = c->r[16];
                c->r[5] += 1;
                *B(c->r[16] + 7) = (uint8_t)c->r[5]; c->r[31] = base + 0x70; f_0887C614(c);
                ARG(0) = (uint32_t)S16(c->r[16] + 132);
                c->r[5] = (uint32_t)S8(c->r[16] + 78);
                *H(c->r[16] + 22) = (uint16_t)ARG(0);
                c->r[5] += 0x1E;
                *H(c->r[16] + 20) = 0;
                c->r[5] &= 0xFFFF;
                ARG(0) = c->r[16]; c->r[31] = base + 0x90; f_088616EC(c);
                goto done;
            }
            c->r[5] = 0xFFFFA000u;
            *W(c->r[16] + 100) = ARG(0);
            *W(c->r[16] + 108) = c->r[5];
            c->r[5] = c->r[16] + 0x334;
        }
    }
    ARG(0) = *B(c->r[5]) - 1;
    *B(c->r[5]) = (uint8_t)ARG(0);
    ARG(0) &= 0xFF;
    if (ARG(0) != 0) goto done;
    ARG(0) = *B(c->r[5] + 1);
    c->r[6] = (uint32_t)S16(c->r[5] + 2);
    ARG(0) += 1;
    *B(c->r[5] + 1) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[5] + 4);
    c->r[7] = *B(c->r[5] + 1);
    ARG(0) = c->r[6] + ARG(0);
    c->r[6] = c->r[7] & 7;
    *H(c->r[5] + 2) = (uint16_t)ARG(0);
    *B(c->r[5] + 1) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)S16(c->r[5] + 2);
    ARG(0) = (uint32_t)S16(c->r[5] + 6);
    c->r[6] = (int32_t)c->r[6] < (int32_t)ARG(0);
    if (c->r[6] == 0) *H(c->r[5] + 2) = (uint16_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = base + 0x100; fnext(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089AF590, turn_then_reset_e2) { turn_then_reset_e(c, 0x089AF590u); }

SFA_FUNC(08950A04, bounce_frames_b) { bounce_frames(c, 0x08950A04u, f_08950EC4, f_089524C4, f_08950E50); }

/* (fighter): with +75 negative the state (+7) on, +820 from the 0x08A7E84A table by +194, x
 * speed slowed (moving: 3.5 the same way, else 1.5 away from its facing) and move +194 * 2 + 0x26;
 * else on 0x089524C4 negative at or below its floor state 9, turned round, grounded, 0x0887C614
 * and move 0x2C; then 0x08861848. */
SFA_FUNC(08950B78, slow_or_land_turn) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] + 0x08A7E84Au;
        ARG(0) = (uint32_t)S8(ARG(0));
        c->r[5] = c->r[16] + 0x334;
        *B(c->r[5]) = (uint8_t)ARG(0);
        ARG(0) = *W(c->r[16] + 96);
        c->r[5] = 0x38000;
        if (ARG(0) != 0) {
            if ((int32_t)ARG(0) <= 0) c->r[5] = 0 - c->r[5];
        } else {
            ARG(0) = *B(c->r[16] + 11);
            c->r[5] = 0x18000;
            if (ARG(0) == 0) c->r[5] = 0 - c->r[5];
        }
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        *W(c->r[16] + 96) = c->r[5];
        ARG(0) <<= 1;
        c->r[5] = ARG(0) + 0x26;
        *W(c->r[16] + 104) = 0;
        c->r[5] &= 0xFFFF;
        ARG(0) = c->r[16]; f_088616EC(c);
        goto done;
    }
    ARG(0) = c->r[16]; f_089524C4(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] == 0) {
            c->r[5] = *B(c->r[16] + 11);
            c->r[6] = 9;
            *B(c->r[16] + 7) = (uint8_t)c->r[6];
            c->r[5] ^= 1;
            *B(c->r[16] + 11) = (uint8_t)c->r[5];
            c->r[5] = 0;
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            *B(c->r[16] + 73) = 0;
            ARG(0) = 0;
            *H(c->r[16] + 20) = 0;
            ARG(0) = c->r[16]; f_0887C614(c);
            ARG(0) = c->r[16];
            c->r[5] = 0x2C; f_088616EC(c);
        }
    }
    ARG(0) = c->r[16]; f_08861848(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): state 0: on, +262/+502 set, 0x0886CA2C (7), 0x08837098, speeds from the 0x08A83158
 * pair by +194 and move +194 + 2; state 1: once +77 is taken the state on, then 0x08861848; state 2:
 * with +75 negative 0x0886A530 and 0x0886469C, else (+262 cleared on +77) 0x08956840 unless rising,
 * 0x0886DB2C and 0x08861848. */
SFA_FUNC(08954770, dash_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 1;
    if (ARG(0) == 0) {
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 262) = (uint8_t)c->r[17];
        ARG(0) = c->r[16];
        c->r[5] = 7; f_0886CA2C(c);
        ARG(0) = c->r[16]; f_08837098(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = ARG(0) << 3;
        c->r[6] = 0x08A83158u;
        *B(c->r[16] + 502) = (uint8_t)c->r[17];
        c->r[5] += c->r[6];
        c->r[6] = *W(c->r[5]);
        ARG(0) += 2;
        *W(c->r[16] + 96) = c->r[6];
        c->r[6] = *W(c->r[5] + 4);
        c->r[5] = ARG(0) & 0xFFFF;
        *W(c->r[16] + 104) = c->r[6];
        ARG(0) = c->r[16]; f_088616EC(c);
        goto done;
    }
    {
        int one = ARG(0) == c->r[17];
        c->r[5] = 2;
        if (one) {
            c->r[5] = (uint32_t)S8(c->r[16] + 77);
            ARG(0) += 1;
            if (c->r[5] != 0) {
                *B(c->r[16] + 77) = 0;
                *B(c->r[16] + 7) = (uint8_t)ARG(0);
            }
            ARG(0) = c->r[16]; f_08861848(c);
            goto done;
        }
    }
    if (ARG(0) != c->r[5]) goto done;
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = c->r[16]; f_0886A530(c);
        ARG(0) = c->r[16]; f_0886469C(c);
        goto done;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        *B(c->r[16] + 262) = 0;
        *B(c->r[16] + 77) = 0;
    }
    ARG(0) = *W(c->r[16] + 96);
    if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; f_08956840(c); }
    ARG(0) = c->r[16]; f_0886DB2C(c);
    ARG(0) = c->r[16]; f_08861848(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): +543 2, 0x08861848; unless +77 is negative the state (+7) on, +237 cleared, +573 from
 * the 0x08A84320 table (by 0x0886E294, or +194 with +81 clear), +108 0x40, x 8 .., y step -0xA000,
 * +83 12 and move 0x2B (or 0x28 when 0x08959E34 is clear, or +236 is not 11 for +386 negative)
 * + +194. */
SFA_FUNC(08959B88, knock_back_pick) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 2;
    *B(c->r[16] + 543) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) < 0) goto done;
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 237) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; f_0886E294(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 81);
    ARG(0) = c->r[2];
    if (c->r[5] == 0) ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0x08A84320u;
    ARG(0) += c->r[5];
    ARG(0) = (uint32_t)S8(ARG(0));
    c->r[5] = 0x40;
    *B(c->r[16] + 573) = (uint8_t)ARG(0);
    ARG(0) = c->r[16] + 0x6C;
    *H(ARG(0)) = (uint16_t)c->r[5];
    ARG(0) = 0x80000;
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = 0xFFFF6000u;
    *W(c->r[16] + 104) = ARG(0);
    ARG(0) = c->r[16] + 0x52 + 1;
    c->r[5] = 0xC;
    *B(ARG(0)) = (uint8_t)c->r[5];
    ARG(0) = (uint32_t)S8(c->r[16] + 386);
    c->r[17] = 0x2B;
    if ((int32_t)ARG(0) >= 0) {
        ARG(0) = c->r[16]; f_08959E34(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        if (c->r[2] == 0) c->r[17] = 0x28;
    } else {
        c->r[5] = (uint32_t)S8(c->r[16] + 236);
        c->r[6] = 0xB;
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        if (c->r[5] != c->r[6]) c->r[17] = 0x28;
    }
    c->r[5] = (c->r[17] + ARG(0)) & 0xFFFF;
    ARG(0) = c->r[16]; f_088616EC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): unless the round is stopped or paused: first (+6 set) turned round, +82 2, 0x088769D8 and
 * 0x0887684C with the 0x08AA2D0C move by +346 (or 0x088768F0 for none); later the +82 count and at
 * its end reset to state 1/1/0/0/0 with x reversed and +100 from the 0x08AA2878 table by +346, then
 * 0x088768F0; always 0x08821424. */
SFA_FUNC(089AF6A8, turn_then_reset_g) {
    c->r[29] -= 0x20;
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[5] + 37);
    c->r[5] = (uint32_t)S8(c->r[5] + 78);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] | c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 6);
        if (ARG(0) == 0) {
            ARG(0) = *B(c->r[16] + 11);
            c->r[5] = 1;
            *B(c->r[16] + 6) = (uint8_t)c->r[5];
            ARG(0) ^= 1;
            c->r[5] = 2;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
            *H(c->r[16] + 82) = (uint16_t)c->r[5];
            ARG(0) = c->r[16]; f_088769D8(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 346);
            c->r[5] = 0x08AA2D0Cu;
            ARG(0) += c->r[5];
            ARG(0) = (uint32_t)S8(ARG(0));
            c->r[5] = ARG(0) & 0xFFFF;
            if (ARG(0) != 0) { ARG(0) = c->r[16]; f_0887684C(c); }
            else { ARG(0) = c->r[16]; f_088768F0(c); }
        } else {
            ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
            c->r[5] = ARG(0) << 16;
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
            int wait = ARG(0) != 0;
            ARG(0) = 1;
            if (!wait) {
                *B(c->r[16]) = (uint8_t)ARG(0);
                c->r[5] = *W(c->r[16] + 96);
                *B(c->r[16] + 4) = (uint8_t)ARG(0);
                *B(c->r[16] + 5) = 0;
                *B(c->r[16] + 6) = 0;
                ARG(0) = (uint32_t)S8(c->r[16] + 346);
                *B(c->r[16] + 7) = 0;
                c->r[5] = 0 - c->r[5];
                *W(c->r[16] + 96) = c->r[5];
                c->r[5] = 0x08AA2878u;
                ARG(0) = (ARG(0) << 2) + c->r[5];
                ARG(0) = *W(ARG(0));
                *W(c->r[16] + 100) = ARG(0);
            }
            ARG(0) = c->r[16]; f_088768F0(c);
        }
    }
    ARG(0) = c->r[16]; f_08821424(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08861674(Cpu *c);
void f_08861848(Cpu *c);
void f_08863114(Cpu *c);
void f_08864740(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886D678(Cpu *c);
void f_08956840(Cpu *c);

/* (fighter): by +194: 0/1 state 0 a jump-in (on, facing from +697, +235 set, 0x08863114,
 * 0x0886CA2C (+194), move +194 + 0xF), state 1 0x0886D678; 2 state 0 a dash (x 10, y step -0xC000,
 * 0x08863114, 0x0886CA2C (2), move 0x11), state 1 with +75 negative 0x08864740, else (with +77 set
 * and moving forward 0x08956840) 0x08861848. */
SFA_FUNC(089530BC, entry_by_level) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 1;
    int low = c->r[5] == 0;
    if (!low) {
        low = c->r[5] == ARG(0);
        c->r[6] = 2;
    }
    if (low) {
        c->r[5] = *B(c->r[16] + 7);
        if (c->r[5] == 0) {
            c->r[5] += 1;
            c->r[6] = (uint32_t)S8(c->r[16] + 697);
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            *B(c->r[16] + 11) = (uint8_t)c->r[6];
            *B(c->r[16] + 235) = (uint8_t)ARG(0);
            ARG(0) = c->r[16]; f_08863114(c);
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            ARG(0) = c->r[16]; f_0886CA2C(c);
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            ARG(0) = c->r[16];
            c->r[5] = (c->r[5] + 0xF) & 0xFFFF; f_08861674(c);
        } else if (c->r[5] == ARG(0)) {
            ARG(0) = c->r[16]; f_0886D678(c);
        }
        goto done;
    }
    if (c->r[5] != c->r[6]) goto done;
    c->r[5] = *B(c->r[16] + 7);
    if (c->r[5] == 0) {
        c->r[5] += 1;
        c->r[6] = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *B(c->r[16] + 11) = (uint8_t)c->r[6];
        *B(c->r[16] + 235) = (uint8_t)ARG(0);
        ARG(0) = 0xA0000;
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = 0xFFFF4000u;
        *W(c->r[16] + 104) = ARG(0);
        ARG(0) = c->r[16]; f_08863114(c);
        ARG(0) = c->r[16];
        c->r[5] = 2; f_0886CA2C(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x11; f_08861674(c);
        goto done;
    }
    if (c->r[5] != ARG(0)) goto done;
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; f_08864740(c); goto done; }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *W(c->r[16] + 96);
        if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; f_08956840(c); }
    }
    ARG(0) = c->r[16]; f_08861848(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08822D2C(Cpu *c);
void f_08822EAC(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_08951D28(Cpu *c);
void f_089AB8F4(Cpu *c);

/* The 089ABF4C/089AC0A4 strike: landing (0x08862004) state 1/0/3/2 and 0x0886163C (0x11); else
 * 0x08861848 and on +77 1 state st with an 0x08822D2C (0x25, kind) child set up by 0x089AB8F4
 * (+346 + add, at its floor, +260 8, +311 2, +312 8), and with +251 set and +286 not below +662 a
 * second one with +280 from +662. */
static void strike_spawn(Cpu *c, uint32_t base, uint32_t st, uint32_t kind, uint32_t add) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = base + 0x20; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 235) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = 1;
        *B(c->r[16] + 73) = 0;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        ARG(0) = 3;
        *B(c->r[16] + 5) = 0;
        c->r[5] = 2;
        *B(c->r[16] + 6) = (uint8_t)ARG(0);
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = 0x11; c->r[31] = base + 0x60; f_0886163C(c);
        goto done;
    }
    ARG(0) = c->r[16]; c->r[31] = base + 0x70; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 1;
    {
        int no = ARG(0) != c->r[5];
        ARG(0) = st;
        if (no) goto done;
    }
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 77) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0x25; c->r[6] = kind; c->r[31] = base + 0x98; f_08822D2C(c);
    c->r[19] = c->r[2];
    ARG(0) = c->r[16];
    if (c->r[19] == 0) goto done;
    c->r[5] = c->r[19]; c->r[31] = base + 0xAC; f_089AB8F4(c);
    ARG(0) = (uint32_t)S8(c->r[19] + 346);
    c->r[18] = 8;
    ARG(0) += add;
    *B(c->r[19] + 346) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[17] = 2;
    *H(c->r[19] + 132) = (uint16_t)ARG(0);
    *B(c->r[19] + 260) = (uint8_t)c->r[18];
    *B(c->r[19] + 311) = (uint8_t)c->r[17];
    *B(c->r[19] + 312) = (uint8_t)c->r[18];
    ARG(0) = (uint32_t)S8(c->r[16] + 251);
    if (ARG(0) == 0) goto done;
    ARG(0) = (uint32_t)S16(c->r[16] + 286);
    c->r[5] = (uint32_t)S16(c->r[16] + 662);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    {
        int below = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (below) goto done;
    }
    c->r[5] = 0x25; c->r[6] = kind; c->r[31] = base + 0x100; f_08822D2C(c);
    c->r[19] = c->r[2];
    ARG(0) = c->r[16];
    if (c->r[19] == 0) goto done;
    c->r[5] = c->r[19]; c->r[31] = base + 0x114; f_089AB8F4(c);
    ARG(0) = (uint32_t)S8(c->r[19] + 346) + add;
    *B(c->r[19] + 346) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    *H(c->r[19] + 132) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 662);
    *B(c->r[19] + 260) = (uint8_t)c->r[18];
    *B(c->r[19] + 280) = (uint8_t)ARG(0);
    *B(c->r[19] + 311) = (uint8_t)c->r[17];
    *B(c->r[19] + 312) = (uint8_t)c->r[18];
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (obj): while its +40 owner has +75 negative: with its own +75 negative state 5 and move +194 *
 * 2 + 0x24; else on +77 (cleared) two 0x08822EAC (0x19, 1/0) children copying its position and
 * look (+9 1 / 0), then 0x08951D28. */
SFA_FUNC(08951B9C, spawn_pair_1d28) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 40);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[5] + 75);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(0) >= 0) goto done;
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 5;
        ARG(0) <<= 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = (ARG(0) + 0x24) & 0xFFFF;
        ARG(0) = c->r[16]; f_088616EC(c);
        goto done;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = 0x19;
        c->r[5] = 1; f_08822EAC(c);
        ARG(0) = c->r[2];
        c->r[6] = ARG(0);
        if (ARG(0) != 0) {
            ARG(0) = 1;
            *B(c->r[6] + 9) = (uint8_t)ARG(0);
            ARG(0) = *B(c->r[16] + 14);
            *B(c->r[6] + 14) = (uint8_t)ARG(0);
            ARG(0) = *B(c->r[16] + 11);
            *B(c->r[6] + 11) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)S16(c->r[16] + 38);
            *H(c->r[6] + 38) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)S8(c->r[16] + 12);
            *B(c->r[6] + 12) = (uint8_t)ARG(0);
            ARG(0) = *B(c->r[16] + 13);
            *B(c->r[6] + 13) = (uint8_t)ARG(0);
            ARG(0) = *W(c->r[16] + 16);
            *W(c->r[6] + 16) = ARG(0);
            ARG(0) = *W(c->r[16] + 20);
            *W(c->r[6] + 20) = ARG(0);
            c->r[5] = (uint32_t)S16(c->r[16] + 132);
            ARG(0) = 0x19;
            *H(c->r[6] + 132) = (uint16_t)c->r[5];
            c->r[7] = *H(c->r[16] + 24);
            c->r[5] = 0;
            *H(c->r[6] + 24) = (uint16_t)c->r[7]; f_08822EAC(c);
            ARG(0) = c->r[2];
            if (ARG(0) != 0) {
                *B(ARG(0) + 9) = 0;
                c->r[5] = *B(c->r[16] + 14);
                *B(ARG(0) + 14) = (uint8_t)c->r[5];
                c->r[5] = *B(c->r[16] + 11);
                *B(ARG(0) + 11) = (uint8_t)c->r[5];
                c->r[5] = (uint32_t)S16(c->r[16] + 38);
                *H(ARG(0) + 38) = (uint16_t)c->r[5];
                c->r[5] = (uint32_t)S8(c->r[16] + 12);
                *B(ARG(0) + 12) = (uint8_t)c->r[5];
                c->r[5] = *B(c->r[16] + 13);
                *B(ARG(0) + 13) = (uint8_t)c->r[5];
                c->r[5] = *W(c->r[16] + 16);
                *W(ARG(0) + 16) = c->r[5];
                c->r[5] = *W(c->r[16] + 20);
                *W(ARG(0) + 20) = c->r[5];
                c->r[5] = (uint32_t)S16(c->r[16] + 132);
                *H(ARG(0) + 132) = (uint16_t)c->r[5];
                c->r[5] = *H(c->r[16] + 24);
                *H(ARG(0) + 24) = (uint16_t)c->r[5];
            }
        }
    }
    ARG(0) = c->r[16]; f_08951D28(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089ABF4C, strike_spawn_a) { strike_spawn(c, 0x089ABF4Cu, 2, 5, 0xF); }

SFA_FUNC(089AC0A4, strike_spawn_b) { strike_spawn(c, 0x089AC0A4u, 3, 1, 3); }



void f_0882196C(Cpu *c);
void f_08822D2C(Cpu *c);
void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0887DF88(Cpu *c);
void f_089529CC(Cpu *c);
void f_08956270(Cpu *c);
void f_089AB8F4(Cpu *c);

/* (obj): the step (+4) on; kind 2 copies its parent's (+88) look (+86, +164, +7 from +338, +12..+14,
 * +24; +9 2, +13 down 2) and 0x089529CC; else grounded and live, kind 0 0x0887DF88 (0xF) with +86 5
 * and 128 ahead, other kinds +86/+164 from the parent and 0x0882196C (0x08A79630 word); x 1 (mirrored
 * when facing 0) and +112 its x. */
SFA_FUNC(089527C8, child_kind_setup) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    c->r[6] = *W(c->r[16] + 88);
    ARG(0) += 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    c->r[5] = *B(c->r[16] + 3);
    ARG(0) = c->r[6];
    c->r[6] = 2;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    {
        int two = c->r[5] == c->r[6];
        c->r[6] = 1;
        if (two) {
            c->r[5] = *H(ARG(0) + 86);
            c->r[6] = 2;
            *H(c->r[16] + 86) = (uint16_t)c->r[5];
            c->r[5] = *W(ARG(0) + 164);
            *W(c->r[16] + 164) = c->r[5];
            c->r[5] = (uint32_t)S8(ARG(0) + 338);
            *B(c->r[16] + 9) = (uint8_t)c->r[6];
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = (uint32_t)S8(ARG(0) + 12);
            *B(c->r[16] + 12) = (uint8_t)c->r[5];
            c->r[5] = *B(ARG(0) + 13);
            *B(c->r[16] + 13) = (uint8_t)c->r[5];
            c->r[5] = *B(ARG(0) + 14);
            *B(c->r[16] + 15) = 0;
            *B(c->r[16] + 14) = (uint8_t)c->r[5];
            ARG(0) = *H(ARG(0) + 24);
            c->r[5] = *B(c->r[16] + 13);
            *H(c->r[16] + 24) = (uint16_t)ARG(0);
            *H(c->r[16] + 38) = 0;
            *H(c->r[16] + 82) = 0;
            ARG(0) = c->r[5] - 2;
            *B(c->r[16] + 13) = (uint8_t)ARG(0);
            *B(c->r[16] + 78) = 0;
            ARG(0) = c->r[16]; f_089529CC(c);
            goto done;
        }
    }
    *B(c->r[16] + 73) = 0;
    *B(c->r[16] + 72) = (uint8_t)c->r[6];
    if (c->r[5] == 0) {
        ARG(0) = 5;
        *W(c->r[16] + 148) = 0;
        *H(c->r[16] + 86) = (uint16_t)ARG(0);
        c->r[17] = 0x80;
        ARG(0) = c->r[16];
        c->r[5] = 0xF; f_0887DF88(c);
    } else {
        c->r[5] = *H(ARG(0) + 86);
        c->r[17] = 0;
        *H(c->r[16] + 86) = (uint16_t)c->r[5];
        ARG(0) = *W(ARG(0) + 164);
        *W(c->r[16] + 164) = ARG(0);
        c->r[5] = *W(0x08A80000u - 27088);
        ARG(0) = c->r[16]; f_0882196C(c);
    }
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    c->r[6] = 0x10000;
    *W(c->r[16] + 96) = c->r[6];
    if (c->r[5] == 0) {
        c->r[5] = 0 - c->r[17];
        c->r[6] = *W(c->r[16] + 96);
        c->r[17] = (uint32_t)((int32_t)(c->r[5] << 16) >> 16);
        c->r[5] = 0 - c->r[6];
        *W(c->r[16] + 96) = c->r[5];
    }
    ARG(0) += c->r[17];
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    *H(c->r[16] + 112) = (uint16_t)ARG(0);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): state 0 at its floor, 0x092E124B and +822 10, 0x0886CA2C (7), 0x08837098, facing from
 * +697 and move 0x25; 1 once +75 is negative +826 +194 + 1, +235 set and move 0x26, else 0x08861848;
 * 2 the +826 count of hits (+77) then move 0x24, sliding 8 by facing meanwhile; 3 0x08956270. */
SFA_FUNC(08956068, slide_hits_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1;
    if (ARG(0) == 0) {
        ARG(0) += 1;
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        c->r[5] = 0x092E1228u;
        ARG(0) = 0xA;
        c->r[6] = c->r[16] + 0x334;
        *B(c->r[5] + 35) = (uint8_t)ARG(0);
        *B(c->r[6] + 2) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 7; f_0886CA2C(c);
        ARG(0) = c->r[16]; f_08837098(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        ARG(0) = c->r[16];
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        c->r[5] = 0x25; f_088616EC(c);
        goto done;
    }
    if (ARG(0) == c->r[5]) {
        c->r[6] = (uint32_t)S8(c->r[16] + 75);
        int neg = (int32_t)c->r[6] < 0;
        ARG(0) += 1;
        if (!neg) { ARG(0) = c->r[16]; f_08861848(c); goto done; }
        c->r[6] = (uint32_t)S8(c->r[16] + 194);
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[6] + 1;
        c->r[6] = c->r[16] + 0x334;
        *B(c->r[6] + 6) = (uint8_t)ARG(0);
        *B(c->r[16] + 235) = (uint8_t)c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = 0x26; f_088616EC(c);
        goto done;
    }
    c->r[5] = 2;
    {
        int other = ARG(0) != c->r[5];
        c->r[5] = 3;
        if (other) {
            if (ARG(0) == c->r[5]) { ARG(0) = c->r[16]; f_08956270(c); }
            goto done;
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16] + 0x334;
        c->r[5] = (uint32_t)S8(ARG(0) + 6) - 1;
        c->r[6] = c->r[5] << 24;
        *B(ARG(0) + 6) = (uint8_t)c->r[5];
        ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
        if ((int32_t)ARG(0) < 0) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 0x24; f_088616EC(c);
            goto done;
        }
    }
    c->r[6] = *B(c->r[16] + 11);
    c->r[5] = *W(c->r[16] + 16);
    ARG(0) = 0x80000;
    ARG(0) = c->r[6] != 0 ? c->r[5] + ARG(0) : c->r[5] - ARG(0);
    *W(c->r[16] + 16) = ARG(0);
    ARG(0) = c->r[16]; f_08861848(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x08861848; on +77 state 3, +82 6 and an 0x08822D2C (0x25, 2) child set up by 0x089AB8F4
 * (+346 + 6, +255 1, +112 +194, +260 from the 0x08AA2BC8 table, +311 2, +312 8); with +251 set and
 * +286 not below +662 a second one with +280 from +662. */
SFA_FUNC(089AD038, strike_spawn_c) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[20];
    *W(c->r[29] + 36) = c->r[21];
    *W(c->r[29] + 40) = c->r[31];
    c->r[16] = ARG(0); f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    {
        int clear = ARG(0) == 0;
        ARG(0) = 3;
        if (clear) goto done;
    }
    c->r[5] = 6;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *H(c->r[16] + 82) = (uint16_t)c->r[5];
    ARG(0) = c->r[16];
    c->r[5] = 0x25; c->r[6] = 2; f_08822D2C(c);
    c->r[21] = c->r[2];
    ARG(0) = c->r[16];
    if (c->r[21] == 0) goto done;
    c->r[5] = c->r[21]; f_089AB8F4(c);
    ARG(0) = (uint32_t)S8(c->r[21] + 346);
    c->r[20] = 1;
    ARG(0) += 6;
    *B(c->r[21] + 346) = (uint8_t)ARG(0);
    *B(c->r[21] + 255) = (uint8_t)c->r[20];
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    *H(c->r[21] + 112) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[19] = 0x08AA2BC8u;
    ARG(0) += c->r[19];
    ARG(0) = (uint32_t)S8(ARG(0));
    c->r[18] = 2;
    *B(c->r[21] + 260) = (uint8_t)ARG(0);
    c->r[17] = 8;
    *B(c->r[21] + 311) = (uint8_t)c->r[18];
    *B(c->r[21] + 312) = (uint8_t)c->r[17];
    ARG(0) = (uint32_t)S8(c->r[16] + 251);
    if (ARG(0) == 0) goto done;
    ARG(0) = (uint32_t)S16(c->r[16] + 286);
    c->r[5] = (uint32_t)S16(c->r[16] + 662);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    {
        int below = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (below) goto done;
    }
    c->r[5] = 0x25; c->r[6] = 2; f_08822D2C(c);
    c->r[21] = c->r[2];
    ARG(0) = c->r[16];
    if (c->r[21] == 0) goto done;
    c->r[5] = c->r[21]; f_089AB8F4(c);
    ARG(0) = (uint32_t)S8(c->r[21] + 346);
    *B(c->r[21] + 255) = (uint8_t)c->r[20];
    ARG(0) += 6;
    *B(c->r[21] + 346) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    *H(c->r[21] + 112) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 662);
    *B(c->r[21] + 280) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 194) + c->r[19];
    ARG(0) = (uint32_t)S8(ARG(0));
    *B(c->r[21] + 311) = (uint8_t)c->r[18];
    *B(c->r[21] + 260) = (uint8_t)ARG(0);
    *B(c->r[21] + 312) = (uint8_t)c->r[17];
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[20] = *W(c->r[29] + 32);
    c->r[21] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}


void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_08867708(Cpu *c);
void f_08868A34(Cpu *c);
void f_0886A1E4(Cpu *c);
void f_0886A264(Cpu *c);
void f_0886A2D8(Cpu *c);
void f_0886E294(Cpu *c);
void f_0887FD2C(Cpu *c);
void f_08953460(Cpu *c);
void f_089534C8(Cpu *c);
void f_08953564(Cpu *c);
void f_089535D8(Cpu *c);
void f_08953660(Cpu *c);
void f_089537A8(Cpu *c);
void f_0895381C(Cpu *c);
void f_08953890(Cpu *c);
void f_089538FC(Cpu *c);
void f_08953968(Cpu *c);
void f_08953A14(Cpu *c);
void f_08953AEC(Cpu *c);
void f_08954750(Cpu *c);
void f_08956840(Cpu *c);

/* (fighter): the command checks in order, each handler ending the frame when it takes it:
 * 0x0886A1E4 / 0x08953A14, then the input slots (+848..+912) with 0x08868A34 / 0x08867708 and their
 * handlers, then 0x0886A264 / 0x08953660 and 0x0886A2D8 / 0x08953968. */
SFA_FUNC(08953284, command_checks) {
    static void (*const chk[10])(Cpu *) = {
        f_0886A1E4, f_08868A34, f_08867708, f_08868A34, f_08868A34,
        f_08867708, f_08867708, f_08867708, f_08867708, f_08867708 };
    static void (*const hdl[10])(Cpu *) = {
        f_08953A14, f_089535D8, f_089534C8, f_08953460, f_089537A8,
        f_08953564, f_08953AEC, f_08953890, f_0895381C, f_089538FC };
    static const uint16_t arg6[10] = { 0, 0x27, 0x1C, 0x26, 0x28, 1, 6, 0xB, 0xB, 8 };
    static const uint16_t next[10] = { 0x360, 0x368, 0x350, 0x370, 0x358, 0x380, 0x388, 0x378, 0x390, 0 };
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    for (uint32_t i = 0; i < 10; i++) {
        uint32_t ra = 0x08953298u + 0x28 * i;
        if (i) { ARG(0) = c->r[16]; c->r[6] = arg6[i]; }
        c->r[31] = ra; chk[i](c);
        int hit = c->r[2] != 0;
        if (next[i]) c->r[5] = c->r[16] + next[i];
        if (hit) {
            ARG(0) = c->r[16]; c->r[31] = ra + 0x10; hdl[i](c);
            if (c->r[2] != 0) goto done;
            if (next[i]) c->r[5] = c->r[16] + next[i];
        }
    }
    ARG(0) = c->r[16]; f_0886A264(c);
    if (c->r[2] != 0) {
        ARG(0) = c->r[16]; f_08953660(c);
        if (c->r[2] != 0) goto done;
    }
    ARG(0) = c->r[16]; f_0886A2D8(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; f_08953968(c); }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): at +823 0x2F +237 from +81 (1, or -1 clear) and 0x0887FD2C (-2, 0x5C); the +823 count
 * and at its end +237 cleared and +573 from the 0x08A83148 table (by +194, or 3 with +81 set after
 * 0x0886E294); then with +75 negative: +194 2 a hop (state on, airborne, y 11 falling 0xE000, x 4
 * back by facing stepping 0x500, move 0x2C), else 0x0886469C; with +75 not negative 0x08954750 on
 * +77, 0x08956840 unless rising, and 0x08861848. */
SFA_FUNC(08954488, recover_or_hop) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = c->r[16] + 0x334;
    ARG(0) = (uint32_t)S8(c->r[17] + 3);
    c->r[5] = 0x2F;
    *W(c->r[29] + 24) = c->r[31];
    if (ARG(0) == c->r[5]) {
        ARG(0) = (uint32_t)S8(c->r[16] + 81);
        int clear = ARG(0) == 0;
        ARG(0) = 0xFFFFFFFFu;
        if (clear) *B(c->r[16] + 237) = (uint8_t)ARG(0);
        else { ARG(0) = 1; *B(c->r[16] + 237) = (uint8_t)ARG(0); }
        ARG(0) = c->r[16];
        c->r[5] = 0xFFFFFFFEu; c->r[6] = 0x5C; f_0887FD2C(c);
        ARG(0) = (uint32_t)S8(c->r[17] + 3);
    }
    {
        int zero = ARG(0) == 0;
        ARG(0) -= 1;
        if (!zero) {
            c->r[5] = ARG(0) << 24;
            *B(c->r[17] + 3) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)c->r[5] >> 24);
            if (ARG(0) != 0) goto done;
            *B(c->r[16] + 237) = 0;
            ARG(0) = c->r[16]; f_0886E294(c);
            c->r[5] = (uint32_t)S8(c->r[16] + 81);
            ARG(0) = 3;
            if (c->r[5] == 0) ARG(0) = (uint32_t)S8(c->r[16] + 194);
            c->r[5] = 0x08A83148u;
            ARG(0) += c->r[5];
            ARG(0) = *B(ARG(0));
            *B(c->r[16] + 573) = (uint8_t)ARG(0);
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) >= 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) {
            *B(c->r[16] + 77) = 0;
            ARG(0) = c->r[16]; f_08954750(c);
        }
        ARG(0) = *W(c->r[16] + 96);
        if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; f_08956840(c); }
        ARG(0) = c->r[16]; f_08861848(c);
        goto done;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 2;
    if (ARG(0) != c->r[5]) { ARG(0) = c->r[16]; f_0886469C(c); goto done; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 1;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 73) = (uint8_t)c->r[5];
    ARG(0) = 0xB0000;
    *W(c->r[16] + 100) = ARG(0);
    ARG(0) = 0xFFFF2000u;
    c->r[5] = *B(c->r[16] + 11);
    *W(c->r[16] + 108) = ARG(0);
    if (c->r[5] != 0) { ARG(0) = 0x40000; c->r[5] = 0xFFFFFB00u; }
    else { ARG(0) = 0xFFFC0000u; c->r[5] = 0x500; }
    *W(c->r[16] + 96) = ARG(0);
    *W(c->r[16] + 104) = c->r[5];
    *H(c->r[16] + 82) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0x2C; f_088616EC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}


void f_088616EC(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887E3E0(Cpu *c);
void f_08956840(Cpu *c);
void f_08956880(Cpu *c);

/* (fighter): as 0x0890B204 with 0x08956880/0x08956840, the 0x08A82F54 pair and the 0x08A831C8
 * moves. */
SFA_FUNC(08954E40, land_dust_shake_b) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[31];
    c->r[16] = ARG(0); f_08956880(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_08956840(c); goto done; }
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) = c->r[16];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x60; c->r[6] = 0x24; f_0887E3E0(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x80; c->r[6] = 0x10; f_0887E3E0(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x40; c->r[6] = 0x10; f_0887E3E0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0x08A80000u;
    c->r[17] = 0x08A82F54u;
    ARG(0) += c->r[17];
    c->r[5] = *B(ARG(0));
    ARG(0) = c->r[16];
    c->r[6] = 0x10; f_0886E3CC(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = *W(c->r[16] + 92);
    ARG(0) += c->r[17];
    c->r[6] = *B(ARG(0) + 1);
    ARG(0) = c->r[5];
    c->r[5] = c->r[6];
    c->r[6] = 0x10; f_0886E3CC(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    *B(c->r[16] + 73) = 0;
    c->r[19] = 0x092E1228u;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    c->r[5] = 0x1C;
    *B(c->r[19] + 35) = (uint8_t)c->r[5];
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    c->r[18] = 2;
    c->r[17] = c->r[16] + 0x334;
    ARG(0) = 0x08A831C8u;
    if (c->r[6] == c->r[18]) c->r[5] = 0xC;
    *B(c->r[17] + 2) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    c->r[5] += c->r[5];
    ARG(0) = c->r[5] + ARG(0);
    ARG(0) = *H(ARG(0));
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; f_0886B68C(c);
    {
        int no = c->r[2] == 0;
        ARG(0) = c->r[16];
        if (!no) {
            ARG(0) = (uint32_t)S8(c->r[16] + 194);
            int two = ARG(0) == c->r[18];
            ARG(0) = c->r[16];
            if (!two) {
                ARG(0) = 0x30;
                *B(c->r[17] + 2) = (uint8_t)ARG(0);
                ARG(0) = 0x20;
                *B(c->r[19] + 35) = (uint8_t)ARG(0);
                ARG(0) = c->r[16];
            }
        }
    }
    c->r[5] = 0xC; f_088616EC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}



void f_0895B9B8(Cpu *c);

/* One 0895BD3C slot: with its first byte (t0) set it is taken over the best (a3, its byte a2)
 * when there is none or the best's +2 half is below its own. */
static void best_slot(Cpu *c, uint32_t p) {
    if (c->r[8] == 0) return;
    int none = c->r[6] == 0;
    c->r[8] = c->r[7] + 2;
    if (!none) {
        c->r[9] = p + 2;
        c->r[8] = *H(c->r[8]);
        c->r[9] = *H(c->r[9]);
        c->r[8] = (int32_t)c->r[8] < (int32_t)c->r[9];
        if (c->r[8] == 0) return;
    }
    c->r[7] = p;
    c->r[6] = *B(c->r[7]);
}

/* (a, with owner +88 o): +1 cleared; unless a's +3 is o's +338 (then +4 on), and with 0x092E1228's
 * +36 clear, the best of o's four slots (from 0x378 then 0x3A0/0x3A8/0x3B0, or with +78 from
 * 0x380 then 0x3B8/0x3C0/0x3C8) to 0x0895B9B8 (a, slot). */
SFA_FUNC(0895BD3C, best_slot_pick) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 88);
    *B(ARG(0) + 1) = 0;
    ARG(2) = *B(ARG(0) + 3);
    ARG(3) = (uint32_t)S8(ARG(1) + 338);
    *W(c->r[29] + 16) = c->r[31];
    {
        int other = ARG(2) != ARG(3);
        ARG(2) = 0x092E0000u;
        if (other) {
            ARG(1) = *B(ARG(0) + 4) + 1;
            *B(ARG(0) + 4) = (uint8_t)ARG(1);
            goto out;
        }
    }
    ARG(2) = (uint32_t)S8(0x092E1228u + 36);
    if (ARG(2) != 0) goto out;
    ARG(2) = (uint32_t)S8(ARG(0) + 78);
    {
        static const uint16_t slots[2][4] = { { 0x378, 0x3A0, 0x3A8, 0x3B0 }, { 0x380, 0x3B8, 0x3C0, 0x3C8 } };
        const uint16_t *s = slots[ARG(2) != 0];
        ARG(3) = ARG(1) + s[0];
        for (int i = 1; i < 4; i++) {
            c->r[8] = *B(ARG(1) + s[i]);
            if (i == 1) ARG(2) = *B(ARG(3));
            best_slot(c, ARG(1) + s[i]);
        }
    }
    if (ARG(2) == 0) goto out;
    ARG(1) = ARG(3); f_0895B9B8(c);
out:
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0887684C(Cpu *c);
void f_08876998(Cpu *c);
void f_0887C408(Cpu *c);
void f_08956270(Cpu *c);
void f_08956880(Cpu *c);
void f_089AF40C(Cpu *c);
void f_089AF87C(Cpu *c);

/* (a): by step +7: 0 0x08956880, then the drop (+16 by +96, +96 by +104) until +22 reaches +132,
 * there the landing (+22 to +132, the hit flags cleared, 0x092E1228's +35 and +0x336 0xA,
 * 0x0887C408 (+337, 0x20B)); 1 0x0886CA2C (7), 0x08837098, +11 from +697 and 0x088616EC (0x22);
 * 2 on the ground 0x08861848, in the air the +0x33A 0x1E wait and 0x088616EC (0x23); 3 the wait
 * down (+16 0x80000 back) and 0x08861848, then 0x088616EC (0x24); 4 0x08956270. */
SFA_FUNC(089559B0, throw_drop_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1;
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; f_08956880(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] != 0) {
            ARG(0) = *W(c->r[16] + 16);
            c->r[5] = *W(c->r[16] + 96);
            c->r[6] = *W(c->r[16] + 104);
            *W(c->r[16] + 16) = ARG(0) + c->r[5];
            ARG(0) = c->r[5] + c->r[6];
            *W(c->r[16] + 96) = ARG(0);
            goto out;
        }
        c->r[5] = *B(c->r[16] + 7);
        *B(c->r[16] + 270) = 0;
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *B(c->r[16] + 562) = 0;
        *B(c->r[16] + 560) = 0;
        *B(c->r[16] + 561) = 0;
        c->r[5] = 0;
        *B(c->r[16] + 73) = 0;
        *B(c->r[16] + 125) = 0;
        *H(c->r[16] + 778) = 0;
        *B(c->r[16] + 126) = 0;
        *B(c->r[16] + 656) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        c->r[5] = 0x092E1228u;
        ARG(0) = 0xA;
        c->r[6] = c->r[16] + 0x334;
        *B(c->r[5] + 35) = 0xA;
        *B(c->r[6] + 2) = 0xA;
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        ARG(0) = c->r[16];
        c->r[6] = 0x20B; f_0887C408(c);
        goto out;
    }
    c->r[6] = 2;
    if (ARG(0) == c->r[5]) {
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 7; f_0886CA2C(c);
        ARG(0) = c->r[16]; f_08837098(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        ARG(0) = c->r[16];
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        c->r[5] = 0x22; f_088616EC(c);
        goto out;
    }
    if (ARG(0) == c->r[6]) {
        c->r[6] = (uint32_t)S8(c->r[16] + 75);
        int air = (int32_t)c->r[6] < 0;
        ARG(0) += 1;
        if (!air) { ARG(0) = c->r[16]; f_08861848(c); goto out; }
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x1E;
        c->r[6] = c->r[16] + 0x334;
        *B(c->r[6] + 6) = 0x1E;
        *B(c->r[16] + 235) = (uint8_t)c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = 0x23; f_088616EC(c);
        goto out;
    }
    c->r[5] = 3;
    {
        int other = ARG(0) != c->r[5];
        c->r[5] = 4;
        if (other) {
            if (ARG(0) == c->r[5]) { ARG(0) = c->r[16]; f_08956270(c); }
            goto out;
        }
    }
    ARG(0) = c->r[16] + 0x334;
    c->r[5] = (uint32_t)S8(ARG(0) + 6) - 1;
    c->r[6] = c->r[5] << 24;
    *B(ARG(0) + 6) = (uint8_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x24; f_088616EC(c);
        goto out;
    }
    c->r[6] = *B(c->r[16] + 11);
    c->r[5] = *W(c->r[16] + 16);
    ARG(0) = 0x80000;
    ARG(0) = c->r[6] != 0 ? c->r[5] + ARG(0) : c->r[5] - ARG(0);
    *W(c->r[16] + 16) = ARG(0);
    ARG(0) = c->r[16]; f_08861848(c);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (a, with owner +88 o): the start (+4 1, +9 0, +350 from +13, the 0x08A9F4DC/0x08A9F3D4 move
 * tables), 0x08876998, o's +24/+86/+164 copied, 0x089AF87C for a kind +3; the 0x08AA27A8 rise to
 * +22, the 0x08AA2818/0x08AA27B8 speeds by +346 to +100/+96 and the 0x08AA2798 offset to +18
 * (negated unless +11), kind 5 back to 1 with +346 less 12, the 0x08A9F2D8/0x08A9F358 tables,
 * 0x0887684C (+346), the kind 1 push (+96 by 0x10000 against +11) on o's +78 -1 and 0x089AF40C. */
SFA_FUNC(089AF268, child_launch_start) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = 1;
    ARG(0) = *B(c->r[16] + 13);
    *B(c->r[16] + 4) = 1;
    *B(c->r[16] + 9) = 0;
    *B(c->r[16] + 350) = (uint8_t)ARG(0);
    *W(c->r[16] + 128) = 0x08A9F4DCu;
    ARG(0) = 0x08A9F3D4u;
    *W(c->r[16] + 200) = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = c->r[16]; f_08876998(c);
    c->r[17] = *W(c->r[16] + 88);
    ARG(0) = *H(c->r[17] + 24);
    *H(c->r[16] + 24) = (uint16_t)ARG(0);
    ARG(0) = *H(c->r[17] + 86);
    c->r[5] = *B(c->r[16] + 3);
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    ARG(0) = *W(c->r[17] + 164);
    *W(c->r[16] + 164) = ARG(0);
    if (c->r[5] != 0) { ARG(0) = c->r[16]; f_089AF87C(c); }
    c->r[7] = *B(c->r[16] + 3);
    c->r[6] = c->r[7] + c->r[7];
    c->r[5] = (uint32_t)S16(c->r[6] + 0x08AA27A8u);
    ARG(0) = (uint32_t)S16(c->r[16] + 22) + c->r[5];
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 346);
    c->r[6] = (uint32_t)S16(c->r[6] + 0x08AA2798u);
    c->r[8] = c->r[5] << 2;
    ARG(0) = *W(c->r[8] + 0x08AA2818u);
    *W(c->r[16] + 100) = ARG(0);
    ARG(0) = *W(c->r[8] + 0x08AA27B8u);
    c->r[8] = 5;
    if (c->r[7] == c->r[8]) {
        c->r[5] += 0xFFFFFFF4u;
        *B(c->r[16] + 3) = (uint8_t)c->r[18];
        *B(c->r[16] + 346) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)S8(c->r[16] + 346);
    }
    c->r[7] = *B(c->r[16] + 11);
    if (c->r[7] == 0) {
        c->r[6] = (uint32_t)(int32_t)(int16_t)(0 - c->r[6]);
        ARG(0) = 0 - ARG(0);
    }
    c->r[7] = (uint32_t)S16(c->r[16] + 18);
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = c->r[7] + c->r[6];
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    *W(c->r[16] + 352) = 0x08A9F2D8u;
    ARG(0) = 0x08A9F358u;
    *W(c->r[16] + 356) = ARG(0);
    c->r[5] = (uint32_t)((int32_t)(c->r[5] << 24) >> 24) & 0xFFFF;
    ARG(0) = c->r[16]; f_0887684C(c);
    ARG(0) = *B(c->r[16] + 3);
    c->r[5] = 1;
    if (ARG(0) == c->r[5]) {
        ARG(0) = (uint32_t)S8(c->r[17] + 78);
        c->r[5] = 0xFFFFFFFFu;
        if (ARG(0) == c->r[5]) {
            c->r[5] = *B(c->r[16] + 11);
            ARG(0) = c->r[5] != 0 ? 0xFFFF0000u : 0x10000u;
            c->r[5] = *W(c->r[16] + 96);
            ARG(0) = c->r[5] + ARG(0);
            *W(c->r[16] + 96) = ARG(0);
        }
    }
    ARG(0) = c->r[16]; f_089AF40C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}



void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_0886175C(Cpu *c);
void f_08861848(Cpu *c);
void f_088632C4(Cpu *c);
void f_0886DC3C(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_08950374(Cpu *c);

/* The 08950160 step on: +7 on, +262 cleared and 0x088616EC (2 +194 + 0xA). */
static void dizzy_step_on(Cpu *c) {
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] << 1;
    c->r[5] = ARG(0) + 0xA;
    *B(c->r[16] + 262) = 0;
    c->r[5] &= 0xFFFF;
    ARG(0) = c->r[16]; f_088616EC(c);
}

/* (a): in the air 0x08950374; with a pause flag (0x092E1235/6, 0x08E75936) or 0x088632C4 the
 * step on; else o's (+92) +592 to its +270, a +76 cue on +74 1 cleared (0x0886DC3C, 0x08837098,
 * +551 -1 when clear), and with a +760 button (bits 7/8/9 the kind) under the 0x08A7E5B8 limit
 * of +82 the mash: +82 0xF, 0x0886E3CC (0x08A7E5B4 kind, 8), 0x08861848 for the same +194, else
 * +194 the kind, 0x088616EC (2 +194 + 9), +28 by 10 +77 and 0x0886175C; else +82 counts down to
 * the step on or 0x08861848. */
SFA_FUNC(08950160, dizzy_mash_steps) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) { ARG(0) = c->r[16]; f_08950374(c); goto out; }
    c->r[5] = (uint32_t)S8(0x092E1228u + 13);
    ARG(0) = (uint32_t)S8(0x092E1228u + 14);
    c->r[6] = 0x08E75910u;
    ARG(0) |= c->r[5];
    c->r[5] = (uint32_t)S8(c->r[6] + 38);
    ARG(0) |= c->r[5];
    if (ARG(0) != 0) { ARG(0) = *B(c->r[16] + 7); dizzy_step_on(c); goto out; }
    ARG(0) = c->r[16]; f_088632C4(c);
    if (c->r[2] != 0) { ARG(0) = *B(c->r[16] + 7); dizzy_step_on(c); goto out; }
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 592);
    {
        int set = c->r[5] != 0;
        c->r[5] = 1;
        if (set) {
            *B(ARG(0) + 270) = 1;
            *B(ARG(0) + 592) = 0;
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 74);
        c->r[5] = 1;
        if (ARG(0) == c->r[5]) {
            *B(c->r[16] + 76) = 0;
            ARG(0) = c->r[16]; f_0886DC3C(c);
            ARG(0) = c->r[16]; f_08837098(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 551);
            int set = ARG(0) != 0;
            ARG(0) = 0xFFFFFFFFu;
            if (!set) *B(c->r[16] + 551) = 0xFF;
        }
    }
    c->r[5] = *H(c->r[16] + 760) & 0x380;
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    if (c->r[5] != 0) {
        c->r[6] = c->r[5] & 0x80;
        c->r[17] = 0;
        if (c->r[6] == 0) {
            c->r[17] = 2;
            c->r[5] &= 0x100;
            if (c->r[5] != 0) c->r[17] = 1;
        }
        c->r[18] = c->r[17];
        c->r[6] = 0x08A7E5B8u;
        c->r[5] = (uint32_t)S16(c->r[18] + c->r[18] + c->r[6]);
        c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
        if (c->r[5] != 0) {
            ARG(0) = 0xF;
            *H(c->r[16] + 82) = 0xF;
            ARG(0) = c->r[17] + 0x08A7E5B4u;
            c->r[5] = *B(ARG(0));
            ARG(0) = c->r[16];
            c->r[6] = 8; f_0886E3CC(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 194);
            if (c->r[17] == ARG(0)) {
                ARG(0) = c->r[16]; f_08861848(c);
                goto out;
            }
            *B(c->r[16] + 194) = (uint8_t)c->r[18];
            ARG(0) = (uint32_t)S8(c->r[16] + 194);
            c->r[5] = (uint32_t)S8(c->r[16] + 77);
            ARG(0) <<= 1;
            c->r[17] = c->r[5] & 0xFF;
            c->r[5] = (ARG(0) + 0x9) & 0xFFFF;
            ARG(0) = c->r[16]; f_088616EC(c);
            ARG(0) = c->r[17] << 3;
            c->r[5] = *W(c->r[16] + 28);
            ARG(0) = c->r[17] + c->r[17] + ARG(0);
            ARG(0) += c->r[5];
            *W(c->r[16] + 28) = ARG(0);
            ARG(0) = c->r[16]; f_0886175C(c);
            goto out;
        }
    }
    ARG(0) -= 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_08861848(c); goto out; }
    ARG(0) = *B(c->r[16] + 7);
    dizzy_step_on(c);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}



void f_08869008(Cpu *c);
void f_088694E0(Cpu *c);
void f_0886A1E4(Cpu *c);
void f_0886A264(Cpu *c);
void f_0886A2D8(Cpu *c);
void f_089585A4(Cpu *c);
void f_089586AC(Cpu *c);
void f_0895871C(Cpu *c);
void f_089588A0(Cpu *c);
void f_08958920(Cpu *c);
void f_089589A0(Cpu *c);
void f_08958A30(Cpu *c);
void f_08958AC0(Cpu *c);
void f_08958B50(Cpu *c);
void f_08958BD8(Cpu *c);
void f_08958CA0(Cpu *c);
void f_08958D38(Cpu *c);

/* (a): the special moves' input checks in order: 0x0886A1E4 then 0x089585A4; for the eight
 * command buffers (+0x388.. with their codes) 0x08869008 then its move; the longest charge of
 * the seven 0x088694E0 buffers (from +0x378) to 0x08958B50; 0x0886A264 then 0x0895871C;
 * 0x0886A2D8 then 0x089586AC. Each move that starts ends the checks. */
SFA_FUNC(0895BA74, special_input_checks) {
    static const struct { uint16_t off, code; uint32_t ra; void (*move)(Cpu *); } cmds[8] = {
        { 0x388, 0x33, 0x0895BAB4u, f_08958BD8 }, { 0x390, 0x32, 0x0895BADCu, f_08958CA0 },
        { 0x398, 0x31, 0x0895BB04u, f_08958D38 }, { 0x370, 0x2A, 0x0895BB2Cu, f_08958AC0 },
        { 0x350, 0x2C, 0x0895BB54u, f_089588A0 }, { 0x358, 0x2D, 0x0895BB7Cu, f_08958920 },
        { 0x360, 0x2E, 0x0895BBA4u, f_089589A0 }, { 0x368, 0x2F, 0x0895BBCCu, f_08958A30 },
    };
    static const struct { uint16_t off, code; } charges[7] = {
        { 0x3A0, 0x36 }, { 0x3A8, 0x37 }, { 0x3B0, 0x38 }, { 0x380, 0x3D },
        { 0x3B8, 0x3A }, { 0x3C0, 0x3B }, { 0x3C8, 0x3C },
    };
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0); f_0886A1E4(c);
    c->r[5] = c->r[16] + 0x388;
    if (c->r[2] != 0) {
        ARG(0) = c->r[16]; f_089585A4(c);
        if (c->r[2] != 0) goto out;
        c->r[5] = c->r[16] + 0x388;
    }
    for (int i = 0; i < 8; i++) {
        uint32_t next = c->r[16] + (i < 7 ? cmds[i + 1].off : 0x378);
        ARG(0) = c->r[16];
        c->r[6] = cmds[i].code; c->r[31] = cmds[i].ra; f_08869008(c);
        c->r[5] = next;
        if (c->r[2] != 0) {
            ARG(0) = c->r[16]; c->r[31] = cmds[i].ra + 0x10; cmds[i].move(c);
            if (c->r[2] != 0) goto out;
            c->r[5] = next;
        }
    }
    ARG(0) = c->r[16];
    c->r[6] = 0x39; f_088694E0(c);
    c->r[17] = c->r[2];
    for (int i = 0; i < 7; i++) {
        c->r[5] = c->r[16] + charges[i].off;
        ARG(0) = c->r[16];
        c->r[6] = charges[i].code; c->r[31] = 0x0895BC08u + 0x20 * i; f_088694E0(c);
        ARG(0) = c->r[2];
        c->r[5] = (int32_t)c->r[17] < (int32_t)ARG(0);
        if (c->r[5] != 0) c->r[17] = ARG(0);
    }
    {
        int none = c->r[17] == 0;
        c->r[5] = c->r[17] - 1;
        if (!none) {
            ARG(0) = c->r[16]; f_08958B50(c);
            if (c->r[2] != 0) goto out;
        }
    }
    ARG(0) = c->r[16]; f_0886A264(c);
    if (c->r[2] != 0) {
        ARG(0) = c->r[16]; f_0895871C(c);
        if (c->r[2] != 0) goto out;
    }
    ARG(0) = c->r[16]; f_0886A2D8(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; f_089586AC(c); }
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_08821368(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887C408(Cpu *c);
void f_0887E460(Cpu *c);
void f_0887E4A0(Cpu *c);
void f_0887E4E0(Cpu *c);
void f_08956840(Cpu *c);
void f_089570D4(Cpu *c);

/* (a, with the +92 target t): by +77: 0 0x08861848; 2 the walk turn at the screen edges (+11
 * from x 513/640/769) and 0x08861848; else falling (+96 below 0) the bounce count +0x339 (at 0
 * on with 0x088616EC 0x14, else 0x0886B68C 0x4A, the 0xA0000 / -0xE000 bounce, 0x092E124B 8,
 * 0x0887C408 0x225 and the 0x08A8339C pose); rising 0x08956840, 0x089570D4 when +194 + 3 is
 * below the count (unless 0x08E75930 bit 0), and every fourth frame a random hit spark
 * (0x0887E460, or 0x0887E4A0 / 0x0887E4E0 by a coin) with 0x0886E3CC for a and t, then
 * 0x08861848. */
SFA_FUNC(089577E0, bounce_spark_steps) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 2;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[20];
    *W(c->r[29] + 36) = c->r[31];
    c->r[17] = *W(c->r[16] + 92);
    if (ARG(0) == c->r[5]) {
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        c->r[5] = (int32_t)ARG(0) < 513;
        if (c->r[5] != 0) {
            ARG(0) = (int32_t)ARG(0) < 640;
            *B(c->r[16] + 11) = 0;
            if (ARG(0) != 0) {
                ARG(0) = *B(c->r[16] + 11) + 1;
                *B(c->r[16] + 11) = (uint8_t)ARG(0);
            }
        } else {
            c->r[5] = (int32_t)ARG(0) < 769;
            ARG(0) = (int32_t)ARG(0) < 640;
            if (c->r[5] == 0) {
                *B(c->r[16] + 11) = 0;
                if (ARG(0) != 0) {
                    ARG(0) = *B(c->r[16] + 11) + 1;
                    *B(c->r[16] + 11) = (uint8_t)ARG(0);
                }
            }
        }
        ARG(0) = c->r[16]; f_08861848(c);
        goto out;
    }
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08861848(c); goto out; }
    c->r[5] = 0x092E0000u;
    ARG(0) = *W(c->r[16] + 96);
    if ((int32_t)ARG(0) < 0) {
        c->r[17] = c->r[16] + 0x334;
        ARG(0) = (uint32_t)S8(c->r[17] + 5) - 1;
        c->r[5] = ARG(0) << 24;
        *B(c->r[17] + 5) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 24);
        int left = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!left) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 0x14; f_088616EC(c);
            goto out;
        }
        c->r[5] = 0x4A; f_0886B68C(c);
        ARG(0) = 0xA0000;
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = 0xFFFF2000u;
        *W(c->r[16] + 104) = ARG(0);
        c->r[5] = 0x092E1228u;
        ARG(0) = 8;
        *B(c->r[5] + 35) = 8;
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        ARG(0) = c->r[16];
        c->r[6] = 0x225; f_0887C408(c);
        ARG(0) = (uint32_t)S8(c->r[17] + 5);
        c->r[5] = 0x08A8339Cu;
        ARG(0) = ARG(0) + ARG(0) + c->r[5];
        c->r[5] = *H(ARG(0));
        ARG(0) = c->r[16]; f_088616EC(c);
        goto out;
    }
    ARG(0) = c->r[16]; f_08956840(c);
    c->r[18] = 0x08E75910u;
    ARG(0) = *B(c->r[18] + 32) & 0x1;
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = c->r[16] + 0x334;
        c->r[5] = (uint32_t)S8(c->r[5] + 5);
        ARG(0) += 3;
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (ARG(0) != 0) { ARG(0) = c->r[16]; f_089570D4(c); }
    }
    ARG(0) = *B(c->r[18] + 32) & 0x3;
    if (ARG(0) == 0) {
        f_08821368(c);
        ARG(0) = c->r[2] & 0xF;
        c->r[18] = ARG(0) + 0x68; f_08821368(c);
        ARG(0) = c->r[2] & 0xF;
        c->r[5] = c->r[16] + 0x334;
        c->r[19] = c->r[18] << 16;
        c->r[5] = (uint32_t)S8(c->r[5] + 5);
        c->r[20] = ARG(0) << 16;
        c->r[6] = 1;
        c->r[19] = (uint32_t)((int32_t)c->r[19] >> 16);
        c->r[18] = 0x08A82F54u;
        c->r[20] = (uint32_t)((int32_t)c->r[20] >> 16);
        if (c->r[5] == c->r[6]) {
            ARG(0) = c->r[16];
            c->r[5] = c->r[19];
            c->r[6] = c->r[20]; f_0887E460(c);
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            ARG(0) = c->r[16];
            c->r[5] = *B(c->r[5] + c->r[18]);
            c->r[6] = 4; f_0886E3CC(c);
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            ARG(0) = c->r[17];
            c->r[5] = *B(c->r[5] + c->r[18] + 1);
            c->r[6] = 4; f_0886E3CC(c);
        } else {
            f_08821368(c);
            ARG(0) = c->r[2] & 0xF;
            int odd = ARG(0) != 0;
            ARG(0) = c->r[16];
            c->r[5] = c->r[19];
            c->r[6] = c->r[20];
            if (!odd) { f_0887E4A0(c); }
            else { f_0887E4E0(c); }
            ARG(0) = (uint32_t)S8(c->r[16] + 194);
            c->r[19] = *B(ARG(0) + c->r[18]);
            ARG(0) = c->r[16];
            c->r[5] = c->r[19];
            c->r[6] = 4; f_0886E3CC(c);
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            ARG(0) = c->r[17];
            c->r[5] = *B(c->r[5] + c->r[18] + 1);
            c->r[6] = 4; f_0886E3CC(c);
        }
    }
    ARG(0) = c->r[16]; f_08861848(c);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[20] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}



void f_089576E4(Cpu *c);

/* (x): x's +78 cleared / set to 0x10, then 0x089576E4. */
SFA_FUNC(08957268, mode78_clear_run) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 78) = 0;
    f_089576E4(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(08957284, mode78_set10_run) {
    c->r[29] -= 0x20;
    ARG(1) = 0x10;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 78) = 0x10;
    f_089576E4(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_089576E4(Cpu *c);
void f_08957780(Cpu *c);

/* A call to fn(a0) in a fresh 0x20 frame keeping s0 (= x) at +16 and ra at +20, then the
 * follow-up `then`(x). */
static void keep_x_call2(Cpu *c, void (*fn)(Cpu *), uint32_t back, void (*then)(Cpu *), uint32_t back2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = back; fn(c);
    ARG(0) = c->r[16];
    c->r[31] = back2; then(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089572A4, d7780_then_576e4) { keep_x_call2(c, f_08957780, 0x089572B8u, f_089576E4, 0x089572C0u); }



void f_0887E14C(Cpu *c);
void f_0895303C(Cpu *c);
void f_089530BC(Cpu *c);
void f_08957CC8(Cpu *c);
void f_08957F58(Cpu *c);
void f_089595A4(Cpu *c);
void f_0895B370(Cpu *c);
void f_0895B3B0(Cpu *c);
void f_0895B774(Cpu *c);
void f_0895B7B4(Cpu *c);

/* One of two routines on x (a0) in a fresh 0x20 frame with ra at +16: `b` when take_b, else
 * `a`. */
static void ra20_pick(Cpu *c, int take_b, void (*a)(Cpu *), uint32_t ra_a, void (*b)(Cpu *), uint32_t ra_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    if (take_b) { c->r[31] = ra_b; b(c); }
    else { c->r[31] = ra_a; a(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (x): the step on, 0x0887E14C, then 0x089595A4 / 0x089B18F8. */
static void step_on_7e14c_then(Cpu *c, void (*then)(Cpu *), uint32_t back, uint32_t back2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[31] = back; f_0887E14C(c);
    ARG(0) = c->r[16];
    c->r[31] = back2; then(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(08952FFC, pick_193_5303c) {
    ARG(2) = (uint32_t)S8(ARG(0) + 193);
    ARG(1) = 1;
    *B(ARG(0) + 696) = 1;
    ra20_pick(c, ARG(2) != 0, f_0895303C, 0x0895301Cu, f_089530BC, 0x08953030u);
}

SFA_FUNC(0895B334, pick_5_5b370) {
    ARG(1) = *B(ARG(0) + 5);
    ra20_pick(c, ARG(1) != 0, f_0895B370, 0x0895B350u, f_0895B3B0, 0x0895B364u);
}

SFA_FUNC(0895B738, pick_5_5b774) {
    ARG(1) = *B(ARG(0) + 5);
    ra20_pick(c, ARG(1) != 0, f_0895B774, 0x0895B754u, f_0895B7B4, 0x0895B768u);
}

/* (x): by x's +373 its +6 is 1 (0x08957CC8) or 2 (0x08957F58). */
SFA_FUNC(08957C88, side_mode_pick) {
    ARG(1) = (uint32_t)S8(ARG(0) + 373);
    int one = ARG(1) != 0;
    ARG(1) = one ? 1 : 2;
    *B(ARG(0) + 6) = (uint8_t)ARG(1);
    ra20_pick(c, one, f_08957F58, 0x08957CA8u, f_08957CC8, 0x08957CBCu);
}

SFA_FUNC(08959890, step_on_then_595a4) { step_on_7e14c_then(c, f_089595A4, 0x089598B0u, 0x089598B8u); }



void f_089576E4(Cpu *c);
void f_08957780(Cpu *c);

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

static void call_x(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): +132 up 0x10, the timer +82 0x18, then 0x08957780 and 0x089576E4. */
SFA_FUNC(089572D0, rise_then_57780) {
    uint32_t x = frame_x_in(c);
    *H(x + 132) = (uint16_t)(S16(x + 132) + 0x10);
    c->r[5] = 0x18;
    *H(x + 82) = 0x18;
    call_x(c, x, f_08957780, 0x089572FCu);
    call_x(c, x, f_089576E4, 0x08957304u);
    frame_x_out(c);
}



void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886DC78(Cpu *c);
void f_0887E14C(Cpu *c);
void f_08956F1C(Cpu *c);
void f_0895A684(Cpu *c);

/* One of two routines on x (a0) in a fresh 0x20 frame with ra at +16: `b` when take_b. */
static void ra20_pick_tails540(Cpu *c, int take_b, void (*a)(Cpu *), uint32_t ra_a, void (*b)(Cpu *), uint32_t ra_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    if (take_b) { c->r[31] = ra_b; b(c); }
    else { c->r[31] = ra_a; a(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in_tails540(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out_tails540(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x_tails540(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* The landing step: with +73 set the step bytes +4..+7 become 1, 0, 3, 1. */
static void land_steps(uint32_t x) {
    if (S8(x + 73) == 0) return;
    *B(x + 4) = 1;
    *B(x + 5) = 0;
    *B(x + 6) = 3;
    *B(x + 7) = 1;
}

/* (x): the +82 timer down; at 0 the landing steps and 0x0886DC78, else 0x08861848. */
static void timer82_land(Cpu *c, uint32_t ra_land, uint32_t ra_run) {
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    int done = c->r[5] == 0;
    if (done) {
        c->r[5] = (uint32_t)S8(ARG(0) + 73);
        land_steps(ARG(0));
        if (c->r[5] != 0) { c->r[5] = 1; c->r[6] = 3; } else c->r[5] = 1;
    }
    ra20_pick_tails540(c, done, f_08861848, ra_run, f_0886DC78, ra_land);
}

SFA_FUNC(08951F58, timer82_land_k) { timer82_land(c, 0x08951FA0u, 0x08951FB4u); }

/* (x): a child's next part: +4 on, the owner's (+88) +24, side +338 (into +3), +12, +13, +14
 * copied, +78 cleared, then 0x08956F1C. */
SFA_FUNC(08956EC8, child_next_copy) {
    uint32_t x = ARG(0);
    c->r[29] -= 0x20;
    ARG(2) = *W(x + 88);
    uint32_t o = ARG(2);
    *B(x + 4) = (uint8_t)(*B(x + 4) + 1);
    *H(x + 24) = *H(o + 24);
    *B(x + 3) = (uint8_t)S8(o + 338);
    *B(x + 12) = (uint8_t)S8(o + 12);
    *B(x + 13) = *B(o + 13);
    ARG(1) = *B(o + 14);
    *B(x + 78) = 0;
    *W(c->r[29] + 16) = c->r[31];
    *B(x + 14) = (uint8_t)ARG(1);
    f_08956F1C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (x): 0x0895A684; a rise that turned (+100 negative) steps on with the speeds 0 / 0 / 0 /
 * -0x7000; without a +77 then 0x08861848. */
SFA_FUNC(08959298, rise_top_step) {
    uint32_t x = frame_x_in_tails540(c);
    call_x_tails540(c, x, f_0895A684, 0x089592ACu);
    if ((int32_t)*W(x + 100) < 0) {
        uint32_t s = *B(x + 7);
        *W(x + 100) = 0;
        *B(x + 7) = (uint8_t)(s + 1);
        *W(x + 104) = 0;
        *W(x + 96) = 0;
        *W(x + 108) = 0xFFFF9000u;
    }
    if (S8(x + 77) == 0) call_x_tails540(c, x, f_08861848, 0x089592ECu);
    frame_x_out_tails540(c);
}

/* (x): a hit (+75) runs 0x0886469C; else the +77 clear and 0x08861848. */
SFA_FUNC(089AC588, hit_6469c_b) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in_tails540(c);
    if ((int32_t)c->r[5] < 0) call_x_tails540(c, x, f_0886469C, 0x089AC5A8u);
    else {
        if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x_tails540(c, x, f_0887E14C, 0x089AC5C8u); }
        call_x_tails540(c, x, f_08861848, 0x089AC5D0u);
    }
    frame_x_out_tails540(c);
}

SFA_FUNC(089AE964, timer82_land_t) { timer82_land(c, 0x089AE9ACu, 0x089AE9C0u); }



void f_08952D50(Cpu *c);
void f_08952E18(Cpu *c);
void f_08952FFC(Cpu *c);
void f_089595A4(Cpu *c);
void f_08959890(Cpu *c);

/* One of two routines on x (a0) in a fresh 0x20 frame with ra at +16: `b` when take_b. */
static void ra20_pick_tails541(Cpu *c, int take_b, void (*a)(Cpu *), uint32_t ra_a, void (*b)(Cpu *), uint32_t ra_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    if (take_b) { c->r[31] = ra_b; b(c); }
    else { c->r[31] = ra_a; a(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(08959854, pick_7_59890) {
    ARG(1) = *B(ARG(0) + 7);
    ra20_pick_tails541(c, ARG(1) != 0, f_08959890, 0x08959870u, f_089595A4, 0x08959884u);
}

/* (x): +192 set: 0x08952FFC; else by +193 (+696 cleared) 0x08952E18 or 0x08952D50. */
SFA_FUNC(08952CF4, pick_192_193_52d50) {
    ARG(1) = (uint32_t)S8(ARG(0) + 192);
    if (ARG(1) != 0) { ra20_pick_tails541(c, 1, f_08952FFC, 0x08952D44u, f_08952FFC, 0x08952D44u); return; }
    ARG(1) = (uint32_t)S8(ARG(0) + 193);
    *B(ARG(0) + 696) = 0;
    ra20_pick_tails541(c, ARG(1) != 0, f_08952D50, 0x08952D1Cu, f_08952E18, 0x08952D30u);
}



void f_08861848(Cpu *c);
void f_0895A644(Cpu *c);
void f_0895A6D0(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in_tails542(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out_tails542(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x_tails542(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): 0x0895A6D0, 0x0895A644; a turned x speed (+96 negative) or a +77 steps on; then
 * 0x08861848. */
SFA_FUNC(08959DC8, turn_or_flag_step) {
    uint32_t x = frame_x_in_tails542(c);
    call_x_tails542(c, x, f_0895A6D0, 0x08959DDCu);
    call_x_tails542(c, x, f_0895A644, 0x08959DE4u);
    if ((int32_t)*W(x + 96) < 0 || S8(x + 77) != 0) {
        c->r[5] = *B(x + 7) + 1;
        *B(x + 7) = (uint8_t)c->r[5];
        call_x_tails542(c, x, f_08861848, 0x08959E24u);
    } else call_x_tails542(c, x, f_08861848, 0x08959E04u);
    frame_x_out_tails542(c);
}



void f_08861848(Cpu *c);
void f_0886DC78(Cpu *c);
void f_0886E2C8(Cpu *c);
void f_08958450(Cpu *c);
void f_0895A644(Cpu *c);
void f_0895A684(Cpu *c);
void f_0895A6D0(Cpu *c);

/* One of two routines on x (a0) in a fresh 0x20 frame with ra at +16: `b` when take_b. */
static void ra20_pick_tails543(Cpu *c, int take_b, void (*a)(Cpu *), uint32_t ra_a, void (*b)(Cpu *), uint32_t ra_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    if (take_b) { c->r[31] = ra_b; b(c); }
    else { c->r[31] = ra_a; a(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in_tails543(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out_tails543(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x_tails543(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): the byte timer +83 down; at 0 the landing (+73) and 0x0886DC78, else 0x08861848. */
static void timer83_land(Cpu *c, uint32_t ra_land, uint32_t ra_run) {
    c->r[5] = ARG(0) + 0x53;
    c->r[6] = (uint32_t)S8(c->r[5]) - 1;
    *B(c->r[5]) = (uint8_t)c->r[6];
    int done = (int8_t)c->r[6] == 0;
    if (done) {
        c->r[5] = (uint32_t)S8(ARG(0) + 73);
        if (c->r[5] != 0) {
            *B(ARG(0) + 4) = 1;
            *B(ARG(0) + 5) = 0;
            *B(ARG(0) + 6) = 3;
            *B(ARG(0) + 7) = 1;
            c->r[6] = 3;
        }
        c->r[5] = 1;
    }
    ra20_pick_tails543(c, done, f_08861848, ra_run, f_0886DC78, ra_land);
}

/* (x): on the 1P side (+373 clear) x drifts: +16 by the speed +96 when +752 has 0x2, or by
 * -+96 with 0x1 (each mirrored when the facing +11 is clear); then 0x08958450. */
SFA_FUNC(089583D8, drift_by_752) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    uint32_t x = ARG(0);
    if (S8(x + 373) == 0) {
        uint32_t h = *H(x + 752);
        ARG(1) = h;
        ARG(3) = h & 2;
        ARG(2) = *W(x + 96);
        int move = 1;
        if (ARG(3) == 0) {
            ARG(1) = h & 1;
            if (ARG(1) == 0) move = 0;
            else ARG(2) = 0 - ARG(2);
        }
        if (move) {
            ARG(1) = *B(x + 11);
            if (ARG(1) == 0) ARG(2) = 0 - ARG(2);
            ARG(1) = *W(x + 16) + ARG(2);
            *W(x + 16) = ARG(1);
        } else {
            f_08958450(c);
            c->r[31] = *W(c->r[29] + 16);
            c->r[29] += 0x20;
            return;
        }
    }
    f_08958450(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (x): 0x0895A684; on reaching the floor (+132 at +22 or below) the step on with +22 kept, +20,
 * +73 and +262 cleared; without a +77 then 0x08861848. */
SFA_FUNC(089592FC, land_on_floor) {
    uint32_t x = frame_x_in_tails543(c);
    call_x_tails543(c, x, f_0895A684, 0x08959310u);
    uint32_t y = (uint32_t)S16(x + 132);
    if (!((int32_t)(y & 0xFFFF) < (int32_t)(*H(x + 22)))) {
        uint32_t s = *B(x + 7);
        *H(x + 22) = (uint16_t)y;
        *B(x + 7) = (uint8_t)(s + 1);
        *H(x + 20) = 0;
        *B(x + 73) = 0;
        *B(x + 262) = 0;
    }
    if (S8(x + 77) == 0) call_x_tails543(c, x, f_08861848, 0x0895935Cu);
    frame_x_out_tails543(c);
}

/* (x): 0x0886E2C8 for a +123 count, 0x0895A6D0, 0x0895A644; a turned x speed (+96 negative)
 * steps on with +260 and +262 cleared; without a +77 then 0x08861848. */
SFA_FUNC(08959530, count123_turn_step) {
    c->r[5] = (uint32_t)S8(ARG(0) + 123);
    uint32_t x = frame_x_in_tails543(c);
    if ((int32_t)c->r[5] > 0) call_x_tails543(c, x, f_0886E2C8, 0x08959550u);
    call_x_tails543(c, x, f_0895A6D0, 0x08959558u);
    call_x_tails543(c, x, f_0895A644, 0x08959560u);
    if ((int32_t)*W(x + 96) < 0) {
        uint32_t s = *B(x + 7);
        *B(x + 260) = 0;
        *B(x + 7) = (uint8_t)(s + 1);
        *B(x + 262) = 0;
    }
    if (S8(x + 77) == 0) call_x_tails543(c, x, f_08861848, 0x08959594u);
    frame_x_out_tails543(c);
}

SFA_FUNC(089599E8, timer83_land_d) { timer83_land(c, 0x08959A3Cu, 0x08959A50u); }



void f_08821424(Cpu *c);
void f_088219B0(Cpu *c);
void f_0895A644(Cpu *c);
void f_0895A684(Cpu *c);
void f_0895A6D0(Cpu *c);
void f_089AFAF8(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in_tails544(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out_tails544(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x_tails544(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): 0x0895A6D0, 0x0895A644; near the mark +108 (x +18 - +108 - 0x30, as 16 bits, under 289)
 * the step on and the fall -0xA000. */
SFA_FUNC(08957DF0, near_mark_fall) {
    uint32_t x = frame_x_in_tails544(c);
    call_x_tails544(c, x, f_0895A6D0, 0x08957E04u);
    call_x_tails544(c, x, f_0895A644, 0x08957E0Cu);
    int32_t d = (int16_t)(S16(x + 18) - *H(x + 108));
    uint32_t u = (uint32_t)(int32_t)(int16_t)(d - 0x30) & 0xFFFF;
    if ((int32_t)u < 289) {
        *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
        c->r[5] = 0xFFFF0000u;
        *W(x + 104) = 0xFFFF6000u;
    }
    frame_x_out_tails544(c);
}

/* (x): 0x0895A684; on reaching the floor the part +5 on with +22 kept and the +83 timer 0x10;
 * without a +77 then 0x088219B0; then 0x08821424. */
SFA_FUNC(0895AAE4, land_part_on) {
    uint32_t x = frame_x_in_tails544(c);
    call_x_tails544(c, x, f_0895A684, 0x0895AAF8u);
    uint32_t y = (uint32_t)S16(x + 132);
    if (!((int32_t)(y & 0xFFFF) < (int32_t)*H(x + 22))) {
        uint32_t p = *B(x + 5);
        *H(x + 22) = (uint16_t)y;
        *B(x + 5) = (uint8_t)(p + 1);
        c->r[5] = 0x10;
        *B(x + 0x53) = 0x10;
    }
    if (S8(x + 77) == 0) call_x_tails544(c, x, f_088219B0, 0x0895AB48u);
    call_x_tails544(c, x, f_08821424, 0x0895AB50u);
    frame_x_out_tails544(c);
}

/* (x, owner): a child's start: +4 1, +86 the owner's side +337, the owner's +164, +24, side +338
 * (into +3), +12, +13, +14 copied, +78 cleared and +82 0x22, then 0x089AFAF8. */
SFA_FUNC(089AFA8C, child_start_side) {
    uint32_t x = ARG(0), o = ARG(1);
    c->r[29] -= 0x20;
    *B(x + 4) = 1;
    *H(x + 86) = (uint16_t)S8(o + 337);
    *W(x + 164) = *W(o + 164);
    *H(x + 24) = *H(o + 24);
    *B(x + 3) = (uint8_t)S8(o + 338);
    *B(x + 12) = (uint8_t)S8(o + 12);
    *B(x + 13) = *B(o + 13);
    ARG(2) = *B(o + 14);
    *B(x + 78) = 0;
    ARG(3) = 0x22;
    *B(x + 14) = (uint8_t)ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    *H(x + 82) = 0x22;
    f_089AFAF8(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0887E14C(Cpu *c);
void f_0895AAE4(Cpu *c);
void f_0895AB60(Cpu *c);

/* One of two routines on x (a0) in a fresh 0x20 frame with ra at +16: `b` when take_b. */
static void ra20_pick_tails545(Cpu *c, int take_b, void (*a)(Cpu *), uint32_t ra_a, void (*b)(Cpu *), uint32_t ra_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    if (take_b) { c->r[31] = ra_b; b(c); }
    else { c->r[31] = ra_a; a(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in_tails545(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out_tails545(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x_tails545(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): a hit (+75) sets the step 1 with the speeds (vx, vy, ax -0x8000, ay -0x6000) and action
 * `act`; else the +77 clear and 0x08861848. */
static void hit_launch(Cpu *c, uint32_t vx, uint32_t vy, uint32_t act, uint32_t ra_act, uint32_t ra_flag, uint32_t ra_run) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in_tails545(c);
    if ((int32_t)c->r[5] < 0) {
        *B(x + 7) = 1;
        *W(x + 96) = vx;
        *W(x + 104) = 0xFFFF8000u;
        *W(x + 100) = vy;
        *W(x + 108) = 0xFFFFA000u;
        c->r[5] = act;
        call_x_tails545(c, x, f_088616EC, ra_act);
    } else {
        if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x_tails545(c, x, f_0887E14C, ra_flag); }
        call_x_tails545(c, x, f_08861848, ra_run);
    }
    frame_x_out_tails545(c);
}

/* (x): by the part +5, 0x0895AB60 (set) or 0x0895AAE4. */
SFA_FUNC(0895AAA8, pick_5_5aae4) {
    c->r[5] = *B(ARG(0) + 5);
    ra20_pick_tails545(c, c->r[5] != 0, f_0895AAE4, 0x0895AAC4u, f_0895AB60, 0x0895AAD8u);
}

SFA_FUNC(089AB6FC, hit_launch_45_b) { hit_launch(c, 0x80000, 0x90000, 0x45, 0x089AB748u, 0x089AB768u, 0x089AB770u); }



void f_088616EC(Cpu *c);
void f_0887E14C(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in_tails546(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out_tails546(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x_tails546(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): a thrown start: steps 1, 0, 7, 0, +236 0xB, facing +697, +696 0, +235 1, +194 2, +127 0,
 * the thrower's (+92) +127 0x14, +573 0x18, +777 1, 0x0887E14C and action 6. */
SFA_FUNC(089021D4, thrown_start) {
    uint32_t x = frame_x_in_tails546(c);
    uint32_t t = *W(x + 92);
    *B(x + 4) = 1;
    *B(x + 5) = 0;
    *B(x + 6) = 7;
    *B(x + 7) = 0;
    c->r[6] = (uint32_t)S8(x + 697);
    *B(x + 236) = 0xB;
    *B(x + 11) = (uint8_t)c->r[6];
    *B(x + 696) = 0;
    *B(x + 235) = 1;
    *B(x + 194) = 2;
    *B(x + 127) = 0;
    *B(t + 127) = 0x14;
    *B(x + 573) = 0x18;
    *B(x + 777) = 1;
    call_x_tails546(c, x, f_0887E14C, 0x08902244u);
    c->r[5] = 6;
    call_x_tails546(c, x, f_088616EC, 0x08902250u);
    frame_x_out_tails546(c);
}



void f_088616EC(Cpu *c);
void f_0887E14C(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in_tails547(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out_tails547(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x_tails547(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): a thrown start (steps 1, 0, 7, 0, +236 7, +696 0, +235 1, +127 0, facing +697, the
 * thrower's +127 0x15, +573 0x19), 0x0887E14C, action 4, +777 1. */
static void thrown_start_4(Cpu *c, uint32_t ra) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    uint32_t x = c->r[16];
    *B(x + 4) = 1;
    *B(x + 5) = 0;
    *B(x + 6) = 7;
    *B(x + 7) = 0;
    *B(x + 236) = 7;
    *B(x + 696) = 0;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    c->r[4] = (uint32_t)S8(x + 697);
    *B(x + 235) = 1;
    *B(x + 127) = 0;
    c->r[5] = *W(x + 92);
    *B(x + 11) = (uint8_t)c->r[4];
    *B(c->r[5] + 127) = 0x15;
    *B(x + 573) = 0x19;
    *W(c->r[29] + 24) = c->r[31];
    call_x_tails547(c, x, f_0887E14C, ra);
    c->r[5] = 4;
    call_x_tails547(c, x, f_088616EC, ra + 0xC);
    *B(x + 777) = 1;
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (x): a thrown start: steps 1, 0, 7, 0, +236 7, facing +697, +235 1, +194 2, +262 1, +696 0,
 * +127 0, +573 0x17, the thrower's (+92) +127 0x13; 0x0887E14C, +777 1 and action 0x13. */
SFA_FUNC(08926068, thrown_start_13) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    uint32_t x = c->r[16];
    uint32_t t = *W(x + 92);
    *B(x + 4) = 1;
    *B(x + 5) = 0;
    *B(x + 6) = 7;
    *B(x + 7) = 0;
    c->r[6] = (uint32_t)S8(x + 697);
    *B(x + 236) = 7;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(x + 11) = (uint8_t)c->r[6];
    *B(x + 235) = 1;
    *B(x + 194) = 2;
    *B(x + 262) = 1;
    *B(x + 696) = 0;
    *B(x + 127) = 0;
    *B(x + 573) = 0x17;
    *B(t + 127) = 0x13;
    *W(c->r[29] + 24) = c->r[31];
    call_x_tails547(c, x, f_0887E14C, 0x089260DCu);
    *B(x + 777) = 1;
    c->r[5] = 0x13;
    call_x_tails547(c, x, f_088616EC, 0x089260ECu);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (x): a thrown start (steps 1, 0, 7, 0, +236 0xB, facing +697, +696 0, +235 1, +194 2, +127 0,
 * the thrower's +127 0x14, +573 0x18, +777 1), 0x0887E14C and action 6. */
SFA_FUNC(0894FC9C, thrown_start_b) {
    uint32_t x = frame_x_in_tails547(c);
    uint32_t t = *W(x + 92);
    *B(x + 4) = 1;
    *B(x + 5) = 0;
    *B(x + 6) = 7;
    *B(x + 7) = 0;
    c->r[6] = (uint32_t)S8(x + 697);
    *B(x + 236) = 0xB;
    *B(x + 11) = (uint8_t)c->r[6];
    *B(x + 696) = 0;
    *B(x + 235) = 1;
    *B(x + 194) = 2;
    *B(x + 127) = 0;
    *B(t + 127) = 0x14;
    *B(x + 573) = 0x18;
    *B(x + 777) = 1;
    call_x_tails547(c, x, f_0887E14C, 0x0894FD0Cu);
    c->r[5] = 6;
    call_x_tails547(c, x, f_088616EC, 0x0894FD18u);
    frame_x_out_tails547(c);
}

SFA_FUNC(08958814, thrown_start_4a) { thrown_start_4(c, 0x0895887Cu); }

SFA_FUNC(089B0B48, thrown_start_4b) { thrown_start_4(c, 0x089B0BB0u); }



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887E14C(Cpu *c);
void f_089021D4(Cpu *c);
void f_0894FC9C(Cpu *c);
void f_08950160(Cpu *c);
void f_08950374(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in_tails548(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out_tails548(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x_tails548(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): with +386 set the next routine; else a thrown start (steps 1, 0, 7, 0, +236 0xA, facing
 * +697, +696 0, +235 1, +194 1, +127 0, the thrower's +127 0x14, +573 0x18, +777 1), 0x0887E14C
 * and action 7. */
static void thrown_start_7(Cpu *c, void (*alt)(Cpu *), uint32_t ra_alt, uint32_t ra) {
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    uint32_t x = frame_x_in_tails548(c);
    if (c->r[5] != 0) { call_x_tails548(c, x, alt, ra_alt); frame_x_out_tails548(c); return; }
    uint32_t t = *W(x + 92);
    *B(x + 4) = 1;
    *B(x + 5) = 0;
    *B(x + 6) = 7;
    *B(x + 7) = 0;
    c->r[6] = (uint32_t)S8(x + 697);
    *B(x + 236) = 0xA;
    *B(x + 11) = (uint8_t)c->r[6];
    *B(x + 696) = 0;
    *B(x + 235) = 1;
    *B(x + 194) = 1;
    *B(x + 127) = 0;
    *B(t + 127) = 0x14;
    *B(x + 573) = 0x18;
    *B(x + 777) = 1;
    call_x_tails548(c, x, f_0887E14C, ra);
    c->r[5] = 7;
    call_x_tails548(c, x, f_088616EC, ra + 0xC);
    frame_x_out_tails548(c);
}

SFA_FUNC(08902134, thrown_start_7a) { thrown_start_7(c, f_089021D4, 0x089021C4u, 0x089021A8u); }

SFA_FUNC(0894FBFC, thrown_start_7b) { thrown_start_7(c, f_0894FC9C, 0x0894FC8Cu, 0x0894FC70u); }

/* (x): with a +77 the step 2 and the +82 timer: on the 2P side +373 from the 0x08A7E7C4 table by
 * +193 with 0x08950374, else 0xF with 0x0886E3CC (the 0x08A7E5B4 byte by +194, 8) and
 * 0x08950160; without, 0x08861848. */
SFA_FUNC(089500BC, flag77_timer_pick) {
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    uint32_t x = frame_x_in_tails548(c);
    if (c->r[5] == 0) { call_x_tails548(c, x, f_08861848, 0x08950150u); frame_x_out_tails548(c); return; }
    *B(x + 7) = 2;
    c->r[5] = 0xF;
    *H(x + 82) = 0xF;
    if (S8(x + 373) != 0) {
        c->r[5] = (uint32_t)S16(0x08A7E7C4u + 2 * (uint32_t)S8(x + 193));
        *H(x + 82) = (uint16_t)c->r[5];
        call_x_tails548(c, x, f_08950374, 0x08950110u);
    } else {
        c->r[5] = *B(0x08A7E5B4u + (uint32_t)S8(x + 194));
        c->r[6] = 8;
        call_x_tails548(c, x, f_0886E3CC, 0x08950138u);
        call_x_tails548(c, x, f_08950160, 0x08950140u);
    }
    frame_x_out_tails548(c);
}



void f_088616EC(Cpu *c);
void f_0887E14C(Cpu *c);
void f_08926068(Cpu *c);
void f_08958814(Cpu *c);
void f_089B0B48(Cpu *c);

static void call_x_tails549(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): with +386 the next routine; else a thrown start (steps 1, 0, 7, 5, +236 4, +696 0, +235
 * 1, +194 2, +127 0, facing +697, the thrower's +127 0x15, +573 0x19), 0x0887E14C, action 3,
 * +777 1. */
static void thrown_start_3(Cpu *c, void (*alt)(Cpu *), uint32_t ra_alt, uint32_t ra) {
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    uint32_t x = c->r[16];
    if (c->r[5] != 0) call_x_tails549(c, x, alt, ra_alt);
    else {
        *B(x + 4) = 1;
        *B(x + 5) = 0;
        *B(x + 6) = 7;
        *B(x + 7) = 5;
        *B(x + 236) = 4;
        c->r[17] = 1;
        *B(x + 696) = 0;
        *B(x + 235) = 1;
        c->r[5] = (uint32_t)S8(x + 697);
        *B(x + 194) = 2;
        *B(x + 127) = 0;
        uint32_t t = *W(x + 92);
        *B(x + 11) = (uint8_t)c->r[5];
        *B(t + 127) = 0x15;
        *B(x + 573) = 0x19;
        call_x_tails549(c, x, f_0887E14C, ra);
        c->r[5] = 3;
        call_x_tails549(c, x, f_088616EC, ra + 0xC);
        *B(x + 777) = 1;
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (x): without +386 0x08926068; with it a thrown start (steps 1, 0, 7, 0, +236 8, facing +697,
 * +235 1, +194 2, +262 1, +696 0, +127 0, +573 0x11, the thrower's +127 0xD), 0x0887E14C, +777 1
 * and action 0x1A. */
SFA_FUNC(08925FB8, thrown_start_1a) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    uint32_t x = c->r[16];
    c->r[5] = (uint32_t)S8(x + 386);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    uint32_t t = *W(x + 92);
    if (c->r[5] == 0) call_x_tails549(c, x, f_08926068, 0x08925FE0u);
    else {
        *B(x + 4) = 1;
        *B(x + 5) = 0;
        *B(x + 6) = 7;
        *B(x + 7) = 0;
        c->r[6] = (uint32_t)S8(x + 697);
        *B(x + 236) = 8;
        c->r[17] = 1;
        *B(x + 11) = (uint8_t)c->r[6];
        *B(x + 235) = 1;
        *B(x + 194) = 2;
        *B(x + 262) = 1;
        *B(x + 696) = 0;
        *B(x + 127) = 0;
        *B(x + 573) = 0x11;
        *B(t + 127) = 0xD;
        call_x_tails549(c, x, f_0887E14C, 0x08926044u);
        *B(x + 777) = 1;
        c->r[5] = 0x1A;
        call_x_tails549(c, x, f_088616EC, 0x08926054u);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

SFA_FUNC(08958768, thrown_start_3a) { thrown_start_3(c, f_08958814, 0x08958800u, 0x089587E4u); }

SFA_FUNC(089B0A9C, thrown_start_3b) { thrown_start_3(c, f_089B0B48, 0x089B0B34u, 0x089B0B18u); }



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0887E14C(Cpu *c);
void f_0895915C(Cpu *c);
void f_0895A644(Cpu *c);
void f_0895A6D0(Cpu *c);

static void call_x_tails551(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): a thrown start (steps 1, 0, 7, 0, +236 0xB, facing +697, +235 1, +696 0, +194 2, +127 0,
 * +777 1), 0x0887E14C, then by the thrower's kind +338 (0x11: the thrower's +127 0x13, +573 0x17,
 * action 8; else 0x18, 0x1C, action 0xA). */
SFA_FUNC(089499CC, thrown_start_by_kind) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    uint32_t x = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(x + 92);
    *B(x + 4) = 1;
    *B(x + 5) = 0;
    *B(x + 6) = 7;
    *B(x + 7) = 0;
    c->r[5] = (uint32_t)S8(x + 697);
    *B(x + 236) = 0xB;
    *B(x + 11) = (uint8_t)c->r[5];
    *B(x + 235) = 1;
    c->r[5] = 2;
    *B(x + 696) = 0;
    *B(x + 194) = 2;
    *B(x + 127) = 0;
    *B(x + 777) = 1;
    *W(c->r[29] + 24) = c->r[31];
    call_x_tails551(c, x, f_0887E14C, 0x08949A30u);
    c->r[5] = 0x11;
    if (S8(x + 338) == 0x11) {
        *B(c->r[17] + 127) = 0x13;
        *B(x + 573) = 0x17;
        c->r[17] = 8;
    } else {
        *B(c->r[17] + 127) = 0x18;
        *B(x + 573) = 0x1C;
        c->r[17] = 0xA;
    }
    c->r[5] = c->r[17];
    call_x_tails551(c, x, f_088616EC, 0x08949A74u);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (x): the rise speed +100 eased by +98; once it turns, with +648, with 0x0895915C or with the
 * +238 bit of the facing +11 the step on with +74 1 and the fall -0xA000; else 0x0895A6D0 and
 * 0x0895A644 (0x08861848 without a +77). Then 0x08861848 after a step. */
SFA_FUNC(08958FDC, rise_ease_step) {
    c->r[29] -= 0x20;
    uint32_t x = ARG(0);
    *H(x + 100) = (uint16_t)(*H(x + 100) - S16(x + 98));
    int32_t v = S16(x + 100);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = x;
    int step = v < 0 || S8(x + 648) != 0;
    if (!step) {
        call_x_tails551(c, x, f_0895915C, 0x08959030u);
        step = c->r[2] != 0;
    }
    if (!step) step = (S8(x + 238) & (1u << (*B(x + 11) & 31))) != 0;
    if (step) {
        uint32_t s = *B(x + 7);
        *B(x + 74) = 1;
        *B(x + 7) = (uint8_t)(s + 1);
        *W(x + 104) = 0xFFFF6000u;
        call_x_tails551(c, x, f_08861848, 0x089590A0u);
    } else {
        call_x_tails551(c, x, f_0895A6D0, 0x08959058u);
        call_x_tails551(c, x, f_0895A644, 0x08959060u);
        if (S8(x + 77) == 0) call_x_tails551(c, x, f_08861848, 0x08959074u);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08864740(Cpu *c);
void f_0887E14C(Cpu *c);
void f_08956840(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in_tails552(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out_tails552(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x_tails552(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): step 0 waits for a +77 (step on, 0x0887E14C) with 0x08861848; step 1 a hit (+75) steps on
 * with the speeds 0xA0000 / -0xC000 and action 0x1C, else 0x08861848; step 2 a hit runs
 * 0x08864740, else a +77 with the x speed not negative runs 0x08956840, then 0x08861848. */
SFA_FUNC(08955C1C, steps_hit_1c_b) {
    uint32_t x = frame_x_in_tails552(c);
    uint32_t s = *B(x + 7);
    c->r[5] = 1;
    if (s == 0) {
        c->r[5] = (uint32_t)S8(x + 77);
        if (c->r[5] != 0) { *B(x + 7) = 1; call_x_tails552(c, x, f_0887E14C, 0x08955C50u); }
        call_x_tails552(c, x, f_08861848, 0x08955C58u);
    } else if (s == 1) {
        c->r[5] = (uint32_t)S8(x + 75);
        if ((int32_t)c->r[5] < 0) {
            *B(x + 7) = 2;
            *W(x + 96) = 0xA0000;
            *W(x + 104) = 0xFFFF4000u;
            c->r[5] = 0x1C;
            call_x_tails552(c, x, f_088616EC, 0x08955CA8u);
        } else call_x_tails552(c, x, f_08861848, 0x08955C7Cu);
    } else if (s == 2) {
        c->r[5] = 2;
        if (S8(x + 75) < 0) call_x_tails552(c, x, f_08864740, 0x08955CCCu);
        else {
            if (S8(x + 77) != 0 && (int32_t)*W(x + 96) >= 0) call_x_tails552(c, x, f_08956840, 0x08955CF0u);
            call_x_tails552(c, x, f_08861848, 0x08955CF8u);
        }
    }
    frame_x_out_tails552(c);
}



void f_088616EC(Cpu *c);
void f_0887E14C(Cpu *c);
void f_089499CC(Cpu *c);

static void call_x_tails553(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): without +386 0x089499CC; else a thrown start (steps 1, 0, 7, 0, +236 0xA, facing +697,
 * +235 1, +696 0, +194 2, +127 0, +777 1), 0x0887E14C, then by the thrower's kind +338 (0x11: its
 * +127 0x10, +573 0x14, action 7; else 0x13, 0x17, action 9). */
SFA_FUNC(08949A88, thrown_start_by_kind_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    uint32_t x = c->r[16];
    if (c->r[5] == 0) call_x_tails553(c, x, f_089499CC, 0x08949AB0u);
    else {
        *B(x + 4) = 1;
        *B(x + 5) = 0;
        *B(x + 6) = 7;
        *B(x + 7) = 0;
        c->r[5] = (uint32_t)S8(x + 697);
        *B(x + 236) = 0xA;
        *B(x + 11) = (uint8_t)c->r[5];
        *B(x + 235) = 1;
        c->r[5] = 2;
        *B(x + 696) = 0;
        *B(x + 194) = 2;
        *B(x + 127) = 0;
        *B(x + 777) = 1;
        call_x_tails553(c, x, f_0887E14C, 0x08949B04u);
        c->r[5] = 0x11;
        if (S8(x + 338) == 0x11) {
            *B(c->r[17] + 127) = 0x10;
            *B(x + 573) = 0x14;
            c->r[17] = 7;
        } else {
            *B(c->r[17] + 127) = 0x13;
            *B(x + 573) = 0x17;
            c->r[17] = 9;
        }
        c->r[5] = c->r[17];
        call_x_tails553(c, x, f_088616EC, 0x08949B48u);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08959E34(Cpu *c);
void f_0895A644(Cpu *c);
void f_0895A6D0(Cpu *c);

static void call_x_tails554(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): without a +77, an air step (0x0895A6D0, 0x0895A644 with the x speed kept up while +98
 * is set) and on a hit (+75) the bounce (speeds 0x80000 / -0xA000, +83 0xC) taking action 0x2B
 * (0x28 unless 0x08959E34) + +194, or 0x2E + +194 and the step on once the +100 rise runs out;
 * else 0x08861848. */
SFA_FUNC(08959C88, air_hit_bounce) {
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    uint32_t x = c->r[16];
    int hit = 0;
    if (c->r[5] == 0) {
        if (S16(x + 98) != 0) {
            call_x_tails554(c, x, f_0895A6D0, 0x08959CBCu);
            call_x_tails554(c, x, f_0895A644, 0x08959CC4u);
            if ((int32_t)*W(x + 96) < 0) *W(x + 96) = 0;
        }
        hit = S8(x + 75) < 0;
    }
    if (!hit) {
        call_x_tails554(c, x, f_08861848, 0x08959D78u);
    } else {
        *W(x + 96) = 0x80000;
        *W(x + 104) = 0xFFFF6000u;
        c->r[5] = 0xC;
        *B(x + 0x53) = 0xC;
        c->r[17] = 0x2B;
        call_x_tails554(c, x, f_08959E34, 0x08959D0Cu);
        if (c->r[2] == 0) c->r[17] = 0x28;
        uint32_t r = x + 0x64;
        *H(r) = (uint16_t)(*H(r) - 0x100);
        if ((int16_t)*H(r) < 0) {
            *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
            c->r[17] = 0x2E;
        }
        c->r[5] = (c->r[17] + (uint32_t)S8(x + 194)) & 0xFFFF;
        call_x_tails554(c, x, f_088616EC, 0x08959D5Cu);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_089ADAC4(Cpu *c);
void f_089ADB90(Cpu *c);
void f_089ADCB8(Cpu *c);
void f_089ADD84(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in_tails555(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out_tails555(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x_tails555(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): 0x08861848 and a fall (x by +96 toward the facing +11, +20 by +100, the speeds by
 * +104 / +108); above the floor +132 the 1P side runs 0x089ADB90 and 0x089ADD84, the 2P side
 * 0x089ADAC4 and 0x089ADCB8; landing sets the step 4 on the floor (+73 0, +696 / +235 1, +104
 * from the 0x08AA2C48 table by +194) with action +194 + 0x32. */
SFA_FUNC(089AD9C0, fall_land_32) {
    uint32_t x = frame_x_in_tails555(c);
    call_x_tails555(c, x, f_08861848, 0x089AD9D4u);
    uint32_t vx = *W(x + 96), px = *W(x + 16);
    int32_t floor = S16(x + 132);
    px = *B(x + 11) != 0 ? px + vx : px + (0 - vx);
    uint32_t y = *W(x + 20), vy = *W(x + 100), ax = *W(x + 104);
    *W(x + 16) = px;
    *W(x + 20) = y + vy;
    *W(x + 96) = vx + ax;
    uint32_t ay = *W(x + 108);
    int32_t y16 = S16(x + 22);
    *W(x + 100) = vy + ay;
    if (floor < y16) {
        if (S8(x + 373) == 0) {
            call_x_tails555(c, x, f_089ADB90, 0x089ADA94u);
            call_x_tails555(c, x, f_089ADD84, 0x089ADA9Cu);
        } else {
            call_x_tails555(c, x, f_089ADAC4, 0x089ADAACu);
            call_x_tails555(c, x, f_089ADCB8, 0x089ADAB4u);
        }
    } else {
        *B(x + 7) = 4;
        int32_t k = S8(x + 194);
        *B(x + 73) = 0;
        *H(x + 22) = (uint16_t)floor;
        *B(x + 696) = 1;
        *W(x + 104) = *W(0x08AA2C48u + ((uint32_t)k << 2));
        *B(x + 235) = 1;
        c->r[5] = ((uint32_t)k + 0x32) & 0xFFFF;
        call_x_tails555(c, x, f_088616EC, 0x089ADA78u);
    }
    frame_x_out_tails555(c);
}



void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_0886D440(Cpu *c);
void f_0886DC78(Cpu *c);
void f_088823E0(Cpu *c);
void f_08956E6C(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in_tails556(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out_tails556(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x_tails556(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): a jump attack's steps: 0 starts (step 1, 0x0886D440, 0x088370D8, action 0x2F in the air
 * +73 else 0x2B); 1 waits for a +76 hit to step on (+237 -1, +82 0x1E, the 0x088823E0 push (dx,
 * dy) by the air state, then `after`), with 0x08861848; 2 the +82 timer, at 0 the landing (+73)
 * and 0x0886DC78, else 0x08861848. */
static void jump_attack_steps(Cpu *c, uint32_t dx_air, uint32_t dy_air, uint32_t dx_gnd, uint32_t dy_gnd,
                              void (*after)(Cpu *), uint32_t base, uint32_t adj) {
    uint32_t x = frame_x_in_tails556(c);
    uint32_t s = *B(x + 7);
    c->r[5] = 1;
    if (s == 0) {
        *B(x + 7) = 1;
        call_x_tails556(c, x, f_0886D440, base + 0x2C);
        call_x_tails556(c, x, f_088370D8, base + 0x34);
        if (S8(x + 73) != 0) { c->r[5] = 0x2F; call_x_tails556(c, x, f_0886163C, base + 0x4C); }
        else { c->r[5] = 0x2B; call_x_tails556(c, x, f_0886163C, base + 0x5C); }
    } else if (s == 1) {
        c->r[5] = (uint32_t)S8(x + 76);
        if (c->r[5] != 0) {
            *B(x + 7) = 2;
            *B(x + 237) = 0xFF;
            *H(x + 82) = 0x1E;
            int air = S8(x + 73) != 0;
            c->r[5] = air ? dx_air : dx_gnd;
            c->r[6] = air ? dy_air : dy_gnd;
            call_x_tails556(c, x, f_088823E0, base + 0xB4 - adj);
            call_x_tails556(c, x, after, base + 0xBC - adj);
        }
        call_x_tails556(c, x, f_08861848, base + 0xC4 - adj);
    } else if (s == 2) {
        int32_t t = S16(x + 82) - 1;
        c->r[5] = (uint32_t)t << 16;
        *H(x + 82) = (uint16_t)t;
        if ((int16_t)t != 0) call_x_tails556(c, x, f_08861848, base + 0xF8 - adj);
        else {
            if (S8(x + 73) != 0) {
                *B(x + 4) = 1;
                c->r[5] = 3;
                *B(x + 5) = 0;
                *B(x + 6) = 3;
                *B(x + 7) = 1;
            }
            call_x_tails556(c, x, f_0886DC78, base + 0x124 - adj);
        }
    }
    frame_x_out_tails556(c);
}

SFA_FUNC(08955D08, jump_attack_steps_c) {
    jump_attack_steps(c, 0xFFFFFFF6u, 0x6A, 0xFFFFFFF8u, 0x51, f_08956E6C, 0x08955D08u, 0);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0887E14C(Cpu *c);
void f_08956840(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in_tails557(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out_tails557(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x_tails557(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): a five-step move by +7: 0 waits for +77 (0x0887E14C, step on); 1 for +75 to go negative
 * (step 2, speeds +96 0xC0000 / +104 -0x10000, action 0x1B); 2 by +77 (2, or +96 negative: step
 * 3 with +104 -0x6000; else `check`); 3 for +96 negative (step 4, else `check`); 4 for +75
 * negative to 0x0886469C. Each waiting step runs 0x08861848. */
static void five_step_run(Cpu *c, uint32_t base, void (*check)(Cpu *)) {
    uint32_t x = frame_x_in_tails557(c);
    uint32_t s = *B(x + 7);
    c->r[5] = 1;
    if (s == 0) {
        if (S8(x + 77) != 0) {
            call_x_tails557(c, x, f_0887E14C, base + 0x30);
            *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
        }
        call_x_tails557(c, x, f_08861848, base + 0x44);
    } else if (s == 1) {
        c->r[5] = (uint32_t)S8(x + 75);
        if ((int32_t)c->r[5] < 0) {
            *B(x + 7) = 2;
            *W(x + 96) = 0xC0000u;
            *W(x + 104) = 0xFFFF0000u;
            c->r[5] = 0x1B;
            call_x_tails557(c, x, f_088616EC, base + 0x90);
        } else call_x_tails557(c, x, f_08861848, base + 0x68);
    } else if (s == 2) {
        c->r[5] = 2;
        c->r[6] = (uint32_t)S8(x + 77);
        if (c->r[6] != 0) {
            int next = c->r[6] == 2;
            if (!next) {
                c->r[5] = *W(x + 96);
                next = (int32_t)c->r[5] < 0;
                if (!next) call_x_tails557(c, x, check, base + 0xDC);
            }
            if (next) {
                c->r[5] = 0xFFFFA000u;
                *B(x + 7) = 3;
                *W(x + 104) = 0xFFFFA000u;
            }
        }
        call_x_tails557(c, x, f_08861848, base + 0xE4);
    } else if (s == 3) {
        c->r[5] = *W(x + 96);
        if ((int32_t)c->r[5] < 0) *B(x + 7) = 4;
        else call_x_tails557(c, x, check, base + 0x108);
        call_x_tails557(c, x, f_08861848, base + 0x11C);
    } else {
        c->r[5] = 4;
        if (s == 4) {
            if (S8(x + 75) < 0) call_x_tails557(c, x, f_0886469C, base + 0x150);
            else call_x_tails557(c, x, f_08861848, base + 0x140);
        }
    }
    frame_x_out_tails557(c);
}

SFA_FUNC(08955364, five_step_move_b) { five_step_run(c, 0x08955364u, f_08956840); }



/* (x, a1): a throw check's middle: no throw while +135 is set or +702 on (v0 0); the
 * +792 bits 0x500002, the a1 path's +643, +542 or +80 decide whether +702 is looked at; when
 * it passes, v0 is left as the caller's. */
SFA_FUNC(0886C210, throw_check_mid) {
    uint32_t x = ARG(0);
    ARG(2) = (uint32_t)S8(x + 135);
    if (ARG(2) != 0) { c->r[2] = 0; return; }
    ARG(2) = *W(x + 792);
    ARG(3) = 0x500002;
    ARG(2) &= ARG(3);
    int look = ARG(2) != 0;
    if (!look) {
        if (ARG(1) != 0) {
            ARG(1) = (uint32_t)S8(x + 643);
            look = ARG(1) != 0;
        }
        if (!look) {
            ARG(1) = (uint32_t)S8(x + 542);
            look = ARG(1) != 0;
            if (!look) {
                ARG(1) = (uint32_t)S8(x + 80);
                if (ARG(1) == 0) { c->r[2] = 0; return; }
                look = 1;
            }
        }
    }
    ARG(0) = (uint32_t)S8(x + 702);
    if (ARG(0) != 0) c->r[2] = 0;
}

/* (x, a1, a2, kind): the kind-7 throw check: with a1 set and the +792 bits 0x600004, +135
 * set refuses (v0 0); then +702 on refuses; when it passes, v0 is left as the caller's. */
SFA_FUNC(0886C268, throw_check_kind7) {
    uint32_t x = ARG(0);
    ARG(2) = 7;
    if (ARG(3) == ARG(2) && ARG(1) != 0) {
        ARG(1) = *W(x + 792);
        ARG(2) = 0x600004;
        ARG(1) &= ARG(2);
        if (ARG(1) != 0) {
            ARG(1) = (uint32_t)S8(x + 135);
            if (ARG(1) != 0) { c->r[2] = 0; return; }
        }
    }
    ARG(0) = (uint32_t)S8(x + 702);
    if (ARG(0) != 0) c->r[2] = 0;
}


#include "../object/step.h"

void f_08861848(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886DDCC(Cpu *c);

/* The 0x20 frame these routines keep (the return address at +16, s0 at +16 / ra at +20 when s0 is kept). */
static void frame_out_shapes442(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_shapes442(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): when the round's flags at +o1 and +o2 are both clear, the obj's +fld one up. Then f (obj). */
static void up_if_both_clear(Cpu *c, uint32_t round, int o1, int o2, int fld, GuestFn f, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = round;
    c->r[6] = (uint32_t)S8(round + o1);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == 0) {
        c->r[5] = (uint32_t)S8(round + o2);
        if (c->r[5] == 0) {
            c->r[5] = *B(ARG(0) + fld) + 1u;
            *B(ARG(0) + fld) = (uint8_t)c->r[5];
        }
    }
    c->r[31] = back; f(c);
    frame_out_shapes442(c);
}

/* (fighter): its count at +82, if running, one down; when it runs out, the fighter's bit (1 << +337)
 * is set in the round's byte at +o. Then f (fighter). */
static void count_82_then_mark(Cpu *c, uint32_t round, int o, GuestFn f, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[31];
    int idle = c->r[5] == 0;
    c->r[5] -= 1;
    if (!idle) {
        c->r[6] = c->r[5] << 16;
        *H(ARG(0) + 82) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
        if (c->r[5] == 0) {
            c->r[5] = (uint32_t)S8(ARG(0) + 337);
            c->r[6] = 1;
            c->r[5] = 1u << (c->r[5] & 31);
            c->r[6] = round;
            c->r[7] = (uint32_t)S8(round + o);
            c->r[5] |= c->r[7];
            *B(round + o) = (uint8_t)c->r[5];
        }
    }
    c->r[31] = back; f(c);
    frame_out_shapes442(c);
}

/* (obj): when its +o is set, its +fld one up and f1 (obj, k). Then f2 (obj). */
static void if_flag_up_call_then(Cpu *c, int o, int fld, uint32_t k, GuestFn f1, uint32_t b1, GuestFn f2, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + o);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + fld);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + fld) = (uint8_t)c->r[5];
        c->r[5] = k;
        c->r[31] = b1; f1(c);
    }
    ARG(0) = c->r[16];
    c->r[31] = b2; f2(c);
    frame_s0_out_shapes442(c);
}

/* (obj): the routine for its step (+st) from one table, or another when its +o is k. Then g (obj). */
static void two_tables_then(Cpu *c, int o, int st, uint32_t k, uint32_t t1, uint32_t b1,
                            uint32_t t2, uint32_t b2, GuestFn g, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + o);
    ARG(0) = *B(c->r[16] + st);
    c->r[6] = k;
    *W(c->r[29] + 20) = c->r[31];
    int other = c->r[5] == c->r[6];
    ARG(0) <<= 2;
    c->r[5] = other ? t2 : t1;
    ARG(0) += c->r[5];
    c->r[5] = *W(ARG(0));
    ARG(0) = c->r[16];
    c->r[31] = other ? b2 : b1; rt_call_indirect(c, c->r[5]);
    ARG(0) = c->r[16];
    c->r[31] = b3; g(c);
    frame_s0_out_shapes442(c);
}

SFA_FUNC(089AEFAC, quiet_up_089AEFAC) { up_if_both_clear(c, 0x092E1228u, 36, 28, 6, f_08861848, 0x089AEFE8u); }

SFA_FUNC(089AF1B0, count_82_mark_089AF1B0) { count_82_then_mark(c, 0x092E1228u, 11, f_08861848, 0x089AF200u); }

SFA_FUNC(089AEC38, flag_up_089AEC38) { if_flag_up_call_then(c, 77, 7, 0x5Bu, f_0886B144, 0x089AEC68u, f_08861848, 0x089AEC70u); }

SFA_FUNC(089562B8, two_tables_089562B8) { two_tables_then(c, 192, 7, 0x2u, 0x08A83220u, 0x089562F4u, 0x08A83230u, 0x08956314u, f_0886DDCC, 0x0895631Cu); }



SFA_FUNC(089152A8, step_089152A8) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A5FEE0u, 5, 0x089152D0u); }

SFA_FUNC(0894FE2C, step_0894FE2C) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A7E74Cu, 5, 0x0894FE54u); }

SFA_FUNC(0894FFF0, step_0894FFF0) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A7E780u, 5, 0x08950018u); }

SFA_FUNC(08950024, step_08950024) { run_step(c, *B(ARG(0) + 7), 0x08A7E7B4u, 5, 0x0895004Cu); }

SFA_FUNC(089504F4, step_089504F4) { run_step(c, *B(ARG(0) + 7), 0x08A7E7CCu, 5, 0x0895051Cu); }

SFA_FUNC(089506EC, step_089506EC) { run_step(c, *B(ARG(0) + 7), 0x08A7E810u, 5, 0x08950714u); }

SFA_FUNC(08950FD4, step_08950FD4) { run_step(c, *B(ARG(0) + 7), 0x08A7E85Cu, 5, 0x08950FFCu); }

SFA_FUNC(08951218, step_08951218) { run_step(c, *B(ARG(0) + 7), 0x08A7E868u, 5, 0x08951240u); }

SFA_FUNC(0895147C, step_0895147C) { run_step(c, *B(ARG(0) + 7), 0x08A7E8A8u, 5, 0x089514A4u); }

SFA_FUNC(089516B8, step_089516B8) { run_step(c, *B(ARG(0) + 7), 0x08A7E8ECu, 5, 0x089516E0u); }

SFA_FUNC(08951988, step_08951988) { run_step(c, *B(ARG(0) + 7), 0x08A7E938u, 5, 0x089519B0u); }

SFA_FUNC(08951E58, step_08951E58) { run_step(c, *B(ARG(0) + 7), 0x08A7E954u, 5, 0x08951E80u); }

SFA_FUNC(08952784, step_08952784) { run_step(c, *B(ARG(0) + 4), 0x08A7E998u, 5, 0x089527ACu); }

SFA_FUNC(08952E18, step_08952E18) { run_step(c, (uint32_t)S8(ARG(0) + 194), 0x08A83038u, 5, 0x08952E40u); }

SFA_FUNC(08953BA4, step_08953BA4) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A8304Cu, 5, 0x08953BCCu); }

SFA_FUNC(08953D00, step_08953D00) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A83084u, 5, 0x08953D28u); }

SFA_FUNC(089543E0, step_089543E0) { run_step(c, *B(ARG(0) + 7), 0x08A83138u, 5, 0x08954408u); }

SFA_FUNC(08956E94, step_08956E94) { run_step(c, *B(ARG(0) + 4), 0x08A83280u, 5, 0x08956EBCu); }

SFA_FUNC(08957184, step_08957184) { run_step(c, *B(ARG(0) + 4), 0x08A83290u, 5, 0x089571ACu); }

SFA_FUNC(08957C54, step_08957C54) { run_step(c, *B(ARG(0) + 6), 0x08A841A4u, 5, 0x08957C7Cu); }

SFA_FUNC(08957CC8, step_08957CC8) { run_step(c, *B(ARG(0) + 7), 0x08A841B0u, 5, 0x08957CF0u); }

SFA_FUNC(08957FC4, step_08957FC4) { run_step(c, (uint32_t)S8(ARG(0) + 692), 0x08A841C4u, 5, 0x08957FECu); }

SFA_FUNC(08958028, step_08958028) { run_step(c, *B(ARG(0) + 7), 0x08A841E0u, 5, 0x08958050u); }

SFA_FUNC(08958234, step_08958234) { run_step(c, (uint32_t)S8(ARG(0) + 192), 0x08A841F4u, 5, 0x0895825Cu); }

SFA_FUNC(08958DDC, step_08958DDC) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A84200u, 5, 0x08958E04u); }

SFA_FUNC(08958E88, step_08958E88) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A84230u, 5, 0x08958EB0u); }

SFA_FUNC(08958EBC, step_08958EBC) { run_step(c, *B(ARG(0) + 7), 0x08A84260u, 5, 0x08958EE4u); }

SFA_FUNC(089591B0, step_089591B0) { run_step(c, *B(ARG(0) + 7), 0x08A84288u, 5, 0x089591D8u); }

SFA_FUNC(0895940C, step_0895940C) { run_step(c, *B(ARG(0) + 7), 0x08A842C4u, 5, 0x08959434u); }

SFA_FUNC(089595E0, step_089595E0) { run_step(c, *B(ARG(0) + 7), 0x08A842E0u, 5, 0x08959608u); }

SFA_FUNC(089598C8, step_089598C8) { run_step(c, *B(ARG(0) + 7), 0x08A842F8u, 5, 0x089598F0u); }

SFA_FUNC(08959A5C, step_08959A5C) { run_step(c, *B(ARG(0) + 7), 0x08A84304u, 5, 0x08959A84u); }

SFA_FUNC(08959E8C, step_08959E8C) { run_step(c, *B(ARG(0) + 7), 0x08A84324u, 5, 0x08959EB4u); }

SFA_FUNC(0895A7BC, step_0895A7BC) { run_step(c, *B(ARG(0) + 4), 0x08A8436Cu, 5, 0x0895A7E4u); }

SFA_FUNC(0895A95C, step_0895A95C) { run_step(c, *B(ARG(0) + 3), 0x08A84390u, 5, 0x0895A984u); }

SFA_FUNC(0895A990, step_0895A990) { run_step(c, *B(ARG(0) + 4), 0x08A843B4u, 5, 0x0895A9B8u); }

SFA_FUNC(0895AB8C, step_0895AB8C) { run_step(c, *B(ARG(0) + 4), 0x08A843C4u, 5, 0x0895ABB4u); }

SFA_FUNC(0895ACAC, step_0895ACAC) { run_step(c, *B(ARG(0) + 4), 0x08A843D4u, 5, 0x0895ACD4u); }

SFA_FUNC(0895ADA8, step_0895ADA8) { run_step(c, *B(ARG(0) + 5), 0x08A843E4u, 5, 0x0895ADD0u); }

SFA_FUNC(0895AEE4, step_0895AEE4) { run_step(c, *B(ARG(0) + 4), 0x08A843F0u, 5, 0x0895AF0Cu); }

SFA_FUNC(0895AFE0, step_0895AFE0) { run_step(c, *B(ARG(0) + 5), 0x08A84400u, 5, 0x0895B008u); }

SFA_FUNC(0895B150, step_0895B150) { run_step(c, *B(ARG(0) + 4), 0x08A8440Cu, 5, 0x0895B178u); }

SFA_FUNC(0895B288, step_0895B288) { run_step(c, *B(ARG(0) + 4), 0x08A8441Cu, 5, 0x0895B2B0u); }

SFA_FUNC(0895B500, step_0895B500) { run_step(c, *B(ARG(0) + 4), 0x08A84440u, 5, 0x0895B528u); }

SFA_FUNC(0895B68C, step_0895B68C) { run_step(c, *B(ARG(0) + 4), 0x08A84450u, 5, 0x0895B6B4u); }

SFA_FUNC(0895B8B0, step_0895B8B0) { run_step(c, *B(ARG(0) + 4), 0x08A84460u, 5, 0x0895B8D8u); }

SFA_FUNC(0897C4A4, step_0897C4A4) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A9251Cu, 5, 0x0897C4CCu); }

SFA_FUNC(0898F180, step_0898F180) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A96558u, 5, 0x0898F1A8u); }

SFA_FUNC(089AB2C8, step_089AB2C8) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08AA2A1Cu, 5, 0x089AB2F0u); }

SFA_FUNC(089AB4BC, step_089AB4BC) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08AA2A60u, 5, 0x089AB4E4u); }

SFA_FUNC(089AB4F0, step_089AB4F0) { run_step(c, *B(ARG(0) + 7), 0x08AA2AA4u, 5, 0x089AB518u); }

SFA_FUNC(089AB780, step_089AB780) { run_step(c, *B(ARG(0) + 7), 0x08AA2AD4u, 5, 0x089AB7A8u); }

SFA_FUNC(089AB9EC, step_089AB9EC) { run_step(c, *B(ARG(0) + 7), 0x08AA2AE0u, 5, 0x089ABA14u); }

SFA_FUNC(089ABC18, step_089ABC18) { run_step(c, *B(ARG(0) + 7), 0x08AA2AFCu, 5, 0x089ABC40u); }

SFA_FUNC(089ABEC4, step_089ABEC4) { run_step(c, *B(ARG(0) + 7), 0x08AA2B24u, 5, 0x089ABEECu); }

SFA_FUNC(089AC2EC, step_089AC2EC) { run_step(c, *B(ARG(0) + 7), 0x08AA2B38u, 5, 0x089AC314u); }

SFA_FUNC(089AC5E0, step_089AC5E0) { run_step(c, *B(ARG(0) + 7), 0x08AA2B50u, 5, 0x089AC608u); }

SFA_FUNC(089AC9B8, step_089AC9B8) { run_step(c, *B(ARG(0) + 7), 0x08AA2B88u, 5, 0x089AC9E0u); }

SFA_FUNC(089ACBA4, step_089ACBA4) { run_step(c, *B(ARG(0) + 7), 0x08AA2B94u, 5, 0x089ACBCCu); }

SFA_FUNC(089ACF6C, step_089ACF6C) { run_step(c, *B(ARG(0) + 7), 0x08AA2BB8u, 5, 0x089ACF94u); }

SFA_FUNC(089AD834, step_089AD834) { run_step(c, *B(ARG(0) + 7), 0x08AA2BF0u, 5, 0x089AD85Cu); }

SFA_FUNC(089AE828, step_089AE828) { run_step(c, *B(ARG(0) + 7), 0x08AA2C6Cu, 5, 0x089AE850u); }

SFA_FUNC(089AE9CC, step_089AE9CC) { run_step(c, *B(ARG(0) + 7), 0x08AA2C78u, 5, 0x089AE9F4u); }

SFA_FUNC(089AEF48, step_089AEF48) { run_step(c, *B(ARG(0) + 6), 0x08AA2CB0u, 5, 0x089AEF70u); }

SFA_FUNC(089AF0EC, step_089AF0EC) { run_step(c, *B(ARG(0) + 6), 0x08AA2CD8u, 5, 0x089AF114u); }

SFA_FUNC(089AF234, step_089AF234) { run_step(c, *B(ARG(0) + 4), 0x08AA2CE8u, 5, 0x089AF25Cu); }

