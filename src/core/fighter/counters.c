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
    ARG(2) = *W(o + speed); ARG(3) = *W(o + accel);
    ARG(1) = *W(o + pos) + ARG(2);
    *W(o + pos) = ARG(1);
    ARG(1) = ARG(2) + ARG(3);
    *W(o + speed) = ARG(1);
}

/* (a0, rec): the rec's +40 cleared when it holds a0, then 0x0882324C (0x20 frame). Seven copies. */
static void forget_40_then_2324c(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(2) = *W(ARG(1) + 40);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) == ARG(0)) *W(ARG(1) + 40) = 0;
    c->r[31] = back; f_0882324C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 1 when its +386 passes (`any_set`: is clear; otherwise: is not above zero) and its
   +366 is at least `least`, else 0 (a1 and a0 left as the original leaves them). */
static void fighter_ready(Cpu *c, int any_set, int32_t least) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386);
    if (any_set ? ARG(1) != 0 : (int32_t)ARG(1) > 0) { c->r[2] = 0; return; }
    ARG(0) = (int32_t)S16(f + 366) < least;
    c->r[2] = ARG(0) == 0;
}

/* (obj): its +7 one up (left in a2), then 0x088616EC on (obj, 0) (0x20 frame). */
static void up_7_then_616ec(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 7) + 1u;
    ARG(1) = 0;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 7) = (uint8_t)ARG(2);
    c->r[31] = back; f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): the byte at +step becomes 1 and +11 takes +697, then f on (fighter, 0) (0x20 frame). */
static void step_1_then(Cpu *c, uint32_t step, GuestFn f, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) = 1;
    ARG(2) = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + step) = 1;
    *B(ARG(0) + 11) = (uint8_t)ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0;
    c->r[31] = back; f(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its owner's (+88) +off cleared when it holds the object, then 0x0882324C (0x20 frame). */
static void owner_forget(Cpu *c, uint32_t off, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 88);
    ARG(2) = *W(ARG(1) + off);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(0) == ARG(2)) *W(ARG(1) + off) = 0;
    c->r[31] = back; f_0882324C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 1 when its +386 is clear and its +366 (unsigned) is at least 144 or 48. */
static void fighter_ready_u(Cpu *c, int32_t least) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386);
    if (ARG(1) != 0) { c->r[2] = 0; return; }
    ARG(0) = (int32_t)(uint32_t)*H(f + 366) < least;
    c->r[2] = ARG(0) == 0;
}

static void fighter_not_1_at(Cpu *c, int32_t least) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386);
    c->r[2] = 0;
    if (ARG(1) == 1) return;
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
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 1 when its +600 is set, +386 is clear and +366 is at least 144, else 0. Two copies. */
static void fighter_600_ready_144(Cpu *c) {
    gaddr f = ARG(0);
    ARG(1) = *W(f + 600);
    c->r[2] = 0;
    if (ARG(1) == 0) return;
    ARG(1) = (uint32_t)S8(f + 386);
    if (ARG(1) != 0) return;
    ARG(0) = (int32_t)S16(f + 366) < 144;
    if (ARG(0) != 0) return;
    c->r[2] = 1;
}

/* (fighter): +7 = step, +235 = 1, then 0x088616EC on (fighter, its +194 + base) (0x20 frame). */
static void step_then_616ec_by_194(Cpu *c, uint32_t step, uint32_t base, uint32_t back) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 7) = (uint8_t)step;
    ARG(1) = (uint32_t)S8(ARG(0) + 194) + base;
    ARG(2) = 1;
    *B(ARG(0) + 235) = 1;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = ARG(1) & 0xFFFF;
    c->r[31] = back; f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): the handler its byte at `at` picks from `table`, called with (obj, its owner +88) (0x20
   frame; a2 the owner, a3 the handler). Two kinds. */
static void step_with_owner(Cpu *c, uint32_t at, gaddr table, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(2) = *W(ARG(0) + 88);
    ARG(3) = *W((*B(ARG(0) + at) << 2) + table);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = ARG(2);
    c->r[31] = back; rt_call_indirect(c, ARG(3));
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +7 = step, then f1 (fighter, arg) and f2 (fighter) (0x20 frame, s0 the fighter). */
static void set_step_then_two(Cpu *c, uint32_t step, GuestFn f1, uint32_t arg, GuestFn f2, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    ARG(0) = step;
    *B(c->r[16] + 7) = (uint8_t)step;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = arg;
    c->r[31] = back; f1(c);
    ARG(0) = c->r[16];
    c->r[31] = back + 8; f2(c);
    c->r[31] = *W(c->r[29] + 20);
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
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
        ARG(2) = *B(ARG(0) + 11) ^ 1u;
        *B(ARG(0) + 11) = (uint8_t)ARG(2);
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
    ARG(1) = (uint32_t)S8(0x092E1228u + 28);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 6) + 1u;
        *B(ARG(0) + 6) = (uint8_t)ARG(1);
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
    c->r[31] = back; f_08862004(c);
    ARG(0) = c->r[16];
    if (c->r[2] != 0) { c->r[31] = back + 16; f_0886469C(c); }
    else { c->r[31] = back + 32; f_08861848(c); }
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with its +77 set, +7 = step and 0x0886B144 (fighter, n); then 0x08861848 (0x20 frame,
   s0). Two copies. */
static void if_77_step_b144_then_go(Cpu *c, uint32_t step, uint32_t n, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(1) != 0) {
        ARG(0) = step;
        *B(c->r[16] + 7) = (uint8_t)step;
        ARG(0) = c->r[16]; ARG(1) = n;
        c->r[31] = back; f_0886B144(c);
    }
    ARG(0) = c->r[16];
    c->r[31] = back + 8; f_08861848(c);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): landed (+75 below zero), 0x08864740; otherwise 0x0886DB2C and 0x08861848 (0x20 frame,
   s0). Two copies. */
static void landed_4740_or_db2c_go(Cpu *c, uint32_t back_land, uint32_t back_air) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(1) < 0) { c->r[31] = back_land; f_08864740(c); }
    else {
        c->r[31] = back_air; f_0886DB2C(c);
        ARG(0) = c->r[16]; c->r[31] = back_air + 8; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0887C614 and 0x0886469C when 0x08862004 answers yes, else 0x08861848 (0x20 frame,
   s0). Three copies. */
static void by_62004_c614(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = back; f_08862004(c);
    ARG(0) = c->r[16];
    if (c->r[2] == 0) { c->r[31] = back + 16; f_08861848(c); }
    else {
        c->r[31] = back + 32; f_0887C614(c);
        ARG(0) = c->r[16]; c->r[31] = back + 40; f_0886469C(c);
    }
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0887C614 and 0x0886469C when 0x08862004 answers yes, else 0x08861848 (0x20 frame, s0). */
static void by_62004_yes_c614(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = back; f_08862004(c);
    ARG(0) = c->r[16];
    if (c->r[2] != 0) {
        c->r[31] = back + 16; f_0887C614(c);
        ARG(0) = c->r[16]; c->r[31] = back + 24; f_0886469C(c);
    } else {
        c->r[31] = back + 40; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): +16 moved by +96 the way its +11 faces (back when clear), then +96 grows by +104. Two
   copies. */
static void move_x_facing_accel(Cpu *c) {
    ARG(3) = *B(ARG(0) + 11);
    ARG(2) = *W(ARG(0) + 16);
    ARG(1) = *W(ARG(0) + 96);
    ARG(2) = ARG(3) != 0 ? ARG(2) + ARG(1) : ARG(2) - ARG(1);
    *W(ARG(0) + 16) = ARG(2);
    ARG(2) = *W(ARG(0) + 104);
    ARG(1) += ARG(2);
    *W(ARG(0) + 96) = ARG(1);
}

/* (fighter): its +7 one up, +83 = 60, +11 takes +697, then 0x0886163C (fighter, 0) (0x20 frame;
   a2 left holding the +697). Two copies. */
static void step_up_83_turn_then_6163c(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7) + 1u;
    ARG(2) = ARG(0) + 0x52;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = 0x3C;
    ARG(2) += 1;
    *B(ARG(2)) = 0x3C;
    ARG(2) = (uint32_t)S8(ARG(0) + 697);
    ARG(1) = 0;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 11) = (uint8_t)ARG(2);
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
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +20 moved by +100, +100 sped by +108; step 5 when that is below zero; then 0x08861848 (0x20 frame). */
static void fall_then_5(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 20);
    ARG(2) = *W(ARG(0) + 100);
    ARG(3) = *W(ARG(0) + 108);
    *W(ARG(0) + 20) = ARG(1) + ARG(2);
    ARG(1) = ARG(2) + ARG(3);
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 100) = ARG(1);
    if ((int32_t)ARG(1) < 0) { ARG(1) = 5; *B(ARG(0) + 7) = 5; }
    c->r[31] = back; f_08861848(c);
    frame_out(c);
}

/* (fighter): when +75 is below zero, 0x0886A530 then 0x0886469C; else 0x0886DB2C then 0x08861848
 * (0x20 frame). Two copies. */
static void by_75_two_calls(Cpu *c, uint32_t neg, uint32_t pos) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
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
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        ARG(2) = 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        *B(ARG(0) + 73) = 1;
        ARG(1) = ARG(0) + 0x334;
        *B(ARG(1) + 8) = 0;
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
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +262 = 1, step 1, 0x0886CA2C (fighter, 3), 0x08837098, +644 = 2, then 0x088616EC
 * (fighter, 0x1C) (0x20 frame). */
static void step_1_ca2c_3_644_at(Cpu *c, uint32_t b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    ARG(0) = 1;
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 7) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = 3;
    c->r[31] = b; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = b + 8; f_08837098(c);
    ARG(0) = 2;
    *B(c->r[16] + 644) = 2;
    ARG(0) = c->r[16]; ARG(1) = 0x1C; c->r[31] = b + 0x1C; f_088616EC(c);
    frame_s0_out_tails444(c);
}

/* (fighter): +502 = 1, step 1, 0x0887D144, 0x0886D468, 0x088370D8, then 0x088616EC (fighter, 0x21 + +194) (0x20 frame). */
static void step_1_502_four_calls_at(Cpu *c, uint32_t b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    ARG(0) = 1;
    *B(c->r[16] + 502) = 1;
    *B(c->r[16] + 7) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[31] = b + 8; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = b + 0x10; f_088370D8(c);
    ARG(1) = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    ARG(1) = (ARG(1) + 0x21) & 0xFFFF;
    c->r[31] = b + 0x24; f_088616EC(c);
    frame_s0_out_tails444(c);
}

/* (fighter): step 2 when 0x0886AE04 (fighter, 0x5C) says so, else step 1 and 0x088616EC (fighter, 3) (0x20 frame). */
static void ae04_step_2_or_1_at(Cpu *c, uint32_t b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = 0x5C;
    c->r[31] = b; f_0886AE04(c);
    int yes = c->r[2] != 0;
    ARG(0) = 2;
    if (yes) *B(c->r[16] + 7) = 2;
    else {
        ARG(0) = 1;
        *B(c->r[16] + 7) = 1;
        ARG(0) = c->r[16]; ARG(1) = 3; c->r[31] = b + 0x1C; f_088616EC(c);
    }
    frame_s0_out_tails444(c);
}

/* (obj): when its owner's (+88) +77 is below zero and the owner is within 0xB0 behind to 0xB0 ahead
 * of it in x (+18), +5 one up. */
static void up_if_owner_near_leaf(Cpu *c) {
    ARG(1) = *W(ARG(0) + 88);
    ARG(2) = (uint32_t)S8(ARG(1) + 77);
    if ((int32_t)ARG(2) >= 0) return;
    ARG(1) = (uint32_t)S16(ARG(1) + 18);
    ARG(2) = (uint32_t)S16(ARG(0) + 18);
    ARG(1) = (uint32_t)(int32_t)(int16_t)(ARG(1) - ARG(2) + 0xB0) & 0xFFFF;
    ARG(1) = (int32_t)ARG(1) < 353;
    if (ARG(1) == 0) return;
    ARG(1) = *B(ARG(0) + 5) + 1u;
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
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
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): x (+16) moved by +96; when its +77 is set, step 6 and 0x0886B144 (fighter, k); then
 * 0x08861848 (0x20 frame). Two copies. */
static void move_x_if_77_step_6(Cpu *c, uint32_t k, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 16);
    ARG(2) = *W(ARG(0) + 96);
    ARG(3) = (uint32_t)S8(ARG(0) + 77);
    ARG(1) += ARG(2);
    *W(ARG(0) + 16) = ARG(1);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(3) != 0) {
        ARG(0) = 6;
        *B(c->r[16] + 7) = 6;
        ARG(0) = c->r[16]; ARG(1) = k; c->r[31] = b1; f_0886B144(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b2; f_08861848(c);
    frame_s0_out_tails445(c);
}

/* (fighter): 1 when its +386 is not below zero; else whether its steps are 1, 1, 2, 0. */
static void steps_1_1_2_0_leaf(Cpu *c) {
    ARG(2) = (uint32_t)S8(ARG(0) + 386);
    ARG(1) = 1;
    if ((int32_t)ARG(2) >= 0) { c->r[2] = 1; return; }
    ARG(2) = *B(ARG(0) + 4);
    c->r[2] = 0;
    if (ARG(2) != ARG(1)) return;
    ARG(2) = *B(ARG(0) + 5);
    if (ARG(2) != ARG(1)) return;
    ARG(1) = *B(ARG(0) + 6);
    ARG(2) = 2;
    if (ARG(1) != ARG(2)) return;
    ARG(0) = *B(ARG(0) + 7);
    if (ARG(0) != 0) return;
    c->r[2] = 1;
}

/* (a, b): b's steps set to 1, 0, 7, 0 with +236 = 11, +645 = 1, +127 = 12; +502 and +235 of both
 * cleared, a's +127 = 16. */
static void throw_steps_b_leaf(Cpu *c) {
    *B(ARG(1) + 4) = 1;
    *B(ARG(1) + 5) = 0;
    *B(ARG(1) + 6) = 7;
    *B(ARG(1) + 7) = 0;
    *B(ARG(1) + 236) = 0xB;
    *B(ARG(1) + 645) = 1;
    *B(ARG(1) + 502) = 0;
    *B(ARG(1) + 235) = 0;
    *B(ARG(0) + 502) = 0;
    *B(ARG(0) + 235) = 0;
    *B(ARG(0) + 127) = 0x10;
    *B(ARG(1) + 127) = 0xC;
}

/* (fighter): its count at +0x336 (a byte) one down; when below zero +7 one up (nothing called), else
 * 0x08861848 (0x20 frame). */
static void count_336_or_61848_at(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) = ARG(0) + 0x334;
    ARG(2) = (uint32_t)S8(ARG(1) + 2) - 1;
    ARG(3) = ARG(2) << 24;
    *B(ARG(1) + 2) = (uint8_t)ARG(2);
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 24);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) >= 0) { c->r[31] = back; f_08861848(c); frame_out_tails445(c); return; }
    ARG(1) = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    frame_out_tails445(c);
}

/* (obj): its count at +0x52 (a byte) one down; when below zero, +7 one up, +0x53 = -1 and x speed
 * (+96) 0xA0000, +104 cleared. */
static void count_52_then_dash_leaf(Cpu *c) {
    ARG(1) = ARG(0) + 0x52;
    ARG(2) = (uint32_t)S8(ARG(1)) - 1;
    ARG(3) = ARG(2) << 24;
    *B(ARG(1)) = (uint8_t)ARG(2);
    ARG(2) = (uint32_t)((int32_t)ARG(3) >> 24);
    if ((int32_t)ARG(2) >= 0) return;
    ARG(2) = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)ARG(2);
    ARG(1) += 1;
    *B(ARG(1)) = 0xFF;
    *W(ARG(0) + 96) = 0xA0000;
    *W(ARG(0) + 104) = 0;
}

/* (obj): when +75 is below zero, +5 one up and +0x53 = 0x20; then 0x088219B0 and 0x088215C4 (0x20 frame). */
static void up_53_20_by_75_at(Cpu *c, uint32_t b) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
        ARG(0) = *B(c->r[16] + 5) + 1u;
        ARG(1) = c->r[16] + 0x52;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = 0x20;
        ARG(1) += 1;
        *B(ARG(1)) = 0x20;
    }
    ARG(0) = c->r[16]; c->r[31] = b; f_088219B0(c);
    ARG(0) = c->r[16]; c->r[31] = b + 8; f_088215C4(c);
    frame_s0_out_tails445(c);
}

/* The end of a routine with the fighter in s0 (0x20 frame): when 0x08877258 (s0, list) says so,
 * +7 one up, +262 cleared and 0x088616EC (s0, 0xA + twice +194); else 0x08861848. */
static void tail_7258_up_16ec_at(Cpu *c, uint32_t list, uint32_t b0, uint32_t b_up, uint32_t b_else) {
    ARG(1) = list;
    ARG(0) = c->r[16];
    c->r[31] = b0; f_08877258(c);
    if (c->r[2] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        ARG(1) = (uint32_t)S8(c->r[16] + 194);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = ARG(1) << 1;
        ARG(1) = ARG(0) + 0xA;
        *B(c->r[16] + 262) = 0;
        ARG(1) &= 0xFFFF;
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
    c->r[31] = b0; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + o);
    int clear = ARG(0) == 0;
    ARG(0) = 2;
    if (!clear) {
        *B(c->r[16] + 7) = 2;
        ARG(1) = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = ARG(1) != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; ARG(1) = k5; ARG(2) = k6;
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
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): when its +77 is set, +77 and +73 cleared and 0x0887C614; then 0x0886A530 and 0x0886469C
 * when bit 7 of its +75 is set, else 0x08861848 (0x20 frame). Two copies. */
static void if_77_c614_by_75_a530_at(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3, uint32_t b_else) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(1) != 0) {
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
        ARG(1) = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 236) = 0x10;
        *B(c->r[16] + 11) = (uint8_t)ARG(1);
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
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): while the count at +0x337 is set, one down; else, when its +77 is set, +7 one up, in the
 * air (+73 = 1) and +0x33C cleared, then 0x08861848 (0x20 frame). */
static void count_337_or_jump_at(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(2) = ARG(0) + 0x334;
    ARG(1) = (uint32_t)S8(ARG(2) + 3);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) {
        ARG(0) = ARG(1) - 1;
        *B(ARG(2) + 3) = (uint8_t)ARG(0);
        frame_out_tails447(c);
        return;
    }
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    if (ARG(1) != 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        ARG(3) = 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        *B(ARG(0) + 73) = 1;
        *B(ARG(2) + 8) = 0;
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
    c->r[31] = b1; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = c->r[16]; c->r[31] = b_else; f_08861848(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        ARG(1) = (uint32_t)S16(c->r[16] + 132);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 22) = (uint16_t)ARG(1);
        *H(c->r[16] + 20) = 0;
        *H(c->r[16] + 16) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; ARG(1) = 0x11; c->r[31] = b2; f_0886163C(c);
    }
    frame_s0_out_tails447(c);
}

/* (obj): one step of its flight (x +16 by +96, y +20 by +100, sped by +104 and +108); v0 = 1 once y
 * (+22) is not past its floor (+132), else 0. */
static void fly_step_until_floor_at(Cpu *c) {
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
    ARG(1) = *W(ARG(0) + 108);
    ARG(2) = (uint32_t)S16(ARG(0) + 132);
    ARG(1) = c->r[8] + ARG(1);
    ARG(3) = (uint32_t)S16(ARG(0) + 22);
    *W(ARG(0) + 100) = ARG(1);
    c->r[2] = 0;
    ARG(0) = (int32_t)ARG(2) < (int32_t)ARG(3);
    if (ARG(0) == 0) c->r[2] = 1;
}

/* (fighter): its count at +82 one down; when it runs out, +7 = 2, +82 = 0x35, +237 = 1 when +81 is set
 * (else -1) and 0x0887FD2C (fighter, -6, 0x4A) (0x20 frame). Two copies. */
static void count_82_fd2c_4a_at(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if (ARG(1) == 0) {
        ARG(1) = 2;
        ARG(2) = 0x35;
        *B(ARG(0) + 7) = 2;
        *H(ARG(0) + 82) = 0x35;
        ARG(2) = (uint32_t)S8(ARG(0) + 81);
        ARG(1) = ARG(2) != 0 ? 1 : 0xFFFFFFFFu;
        *B(ARG(0) + 237) = (uint8_t)ARG(1);
        ARG(1) = 0xFFFFFFFAu;
        ARG(2) = 0x4A; c->r[31] = back; f_0887FD2C(c);
    }
    frame_out_tails447(c);
}

/* (fighter): when bit 7 of its +75 is set, +7 = 1, its speeds set (+96 0xA8000, +100 0xC0000, +104 0,
 * +108 -0x12000) and 0x088616EC (fighter, k); else 0x08861848 (0x20 frame). Two copies. */
static void by_75_jump_a8000_at(Cpu *c, uint32_t k, uint32_t b_16ec, uint32_t b_else) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int high = (int32_t)ARG(1) < 0;
    ARG(1) = 1;
    if (!high) { c->r[31] = b_else; f_08861848(c); frame_out_tails447(c); return; }
    *B(ARG(0) + 7) = 1;
    ARG(1) = 0xA8000;
    *W(ARG(0) + 96) = 0xA8000;
    ARG(1) = 0xC0000;
    *W(ARG(0) + 100) = 0xC0000;
    *W(ARG(0) + 104) = 0;
    ARG(1) = 0xFFFEE000u;
    *W(ARG(0) + 108) = 0xFFFEE000u;
    ARG(1) = k;
    c->r[31] = b_16ec; f_088616EC(c);
    frame_out_tails447(c);
}

/* (fighter): when its +77 is above zero, +7 one up, 0x0886B144 (fighter, k), 0x0886E3CC (fighter, 8, 8)
 * and (its owner +92, 8, 8); then 0x08861848 (0x20 frame). Two copies. */
static void if_77_b144_two_e3cc_at(Cpu *c, uint32_t k, uint32_t b1, uint32_t b2, uint32_t b3, uint32_t b4) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(1) > 0) {
        ARG(1) = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        ARG(1) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(1);
        ARG(1) = k; c->r[31] = b1; f_0886B144(c);
        ARG(0) = c->r[16]; ARG(1) = 8; ARG(2) = 8; c->r[31] = b2; f_0886E3CC(c);
        ARG(0) = *W(c->r[16] + 92); ARG(1) = 8; ARG(2) = 8; c->r[31] = b3; f_0886E3CC(c);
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
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): v0 = 1 after act when it has a partner (+600), its +386 is clear, its +366 is 144 or more
 * and chk says so; else v0 = 0 (0x20 frame). Two copies. */
static void act_if_partner_ready_at(Cpu *c, void (*chk)(Cpu *), void (*act)(Cpu *), uint32_t b_chk, uint32_t b_act) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 600);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(1) != 0) {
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
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; unless its flag byte is set, step 3, +237 cleared and +573 the byte in the
 * table given for its +194 (or for what 0x0886E294 answers when its +81 is set) (0x20 frame). Two
 * copies. */
static void f61848_step_3_573_at(Cpu *c, int flag, uint32_t table, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = b1; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + flag);
    int set = ARG(0) != 0;
    ARG(0) = 3;
    if (!set) {
        ARG(1) = (uint32_t)S8(c->r[16] + 81);
        *B(c->r[16] + 7) = 3;
        if (ARG(1) != 0) { ARG(0) = c->r[16]; c->r[31] = b2; f_0886E294(c); ARG(0) = c->r[2]; }
        else ARG(0) = (uint32_t)S8(c->r[16] + 194);
        ARG(1) = table;
        ARG(0) += ARG(1);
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
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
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
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails451(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): +235 and +696 cleared, +7 one up, +262 = 1, +83 = 0x1F, its count at +254 one down unless
 * +80 is set, +110 cleared, then 0x088616EC (fighter, 0x32) (0x20 frame). */
static void up_83_1f_count_254_16ec_32_at(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7);
    *B(ARG(0) + 235) = 0;
    ARG(1) += 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = 1;
    *B(ARG(0) + 696) = 0;
    *B(ARG(0) + 262) = 1;
    ARG(1) = ARG(0) + 0x53;
    ARG(2) = 0x1F;
    *B(ARG(1)) = 0x1F;
    ARG(1) = (uint32_t)S8(ARG(0) + 80);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)ARG(1);
    }
    ARG(1) = ARG(0) + 0x6C;
    *H(ARG(1) + 2) = 0;
    ARG(1) = 0x32; c->r[31] = back; f_088616EC(c);
    frame_out_tails451(c);
}

/* (fighter): +543 = 2; when its +77 is below zero, +7 one up, +237 = 0 when +81 is set (else -1) and
 * 0x0887FD2C (fighter, a, b); then 0x08861848 (0x20 frame). Two copies. */
static void set_543_2_by_77_neg_fd2c_at(Cpu *c, uint32_t a, uint32_t b, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    ARG(1) = 2;
    ARG(2) = (uint32_t)S8(ARG(0) + 77);
    *B(ARG(0) + 543) = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(2) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        ARG(1) = (uint32_t)S8(c->r[16] + 81);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        if (ARG(1) != 0) *B(c->r[16] + 237) = 0;
        else { ARG(0) = 0xFFFFFFFFu; *B(c->r[16] + 237) = 0xFF; }
        ARG(0) = c->r[16];
        ARG(1) = a;
        ARG(2) = b; c->r[31] = b1; f_0887FD2C(c);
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
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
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
        ARG(1) = 1;
        *B(c->r[16] + 236) = 0xC;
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
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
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
        ARG(1) = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 236) = 0xA;
        *B(c->r[16] + 11) = (uint8_t)ARG(1);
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
    ARG(1) = (uint32_t)S8(ARG(0) + 251);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(1) == 0) {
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
        ARG(1) = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 236) = 6;
        *B(c->r[16] + 11) = (uint8_t)ARG(1);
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
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails452(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): steps 1, 0, 7, 0, +236 = 7, +696 and +127 cleared, +235 = 1, facing (+11) from +697, its
 * owner's (+92) +127 = 0x16, +573 = 0x1A, +777 = 1, then 0x088616EC (fighter, 0x16) (0x20 frame). Two
 * copies. */
static void steps_1_0_7_0_owner_16_at(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 92);
    ARG(2) = 1;
    *B(ARG(0) + 4) = 1;
    ARG(2) = 7;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 7;
    ARG(2) = 7;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 236) = 7;
    *B(ARG(0) + 696) = 0;
    ARG(2) = 1;
    ARG(3) = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 235) = 1;
    *B(ARG(0) + 127) = 0;
    *B(ARG(0) + 11) = (uint8_t)ARG(3);
    ARG(3) = 0x16;
    *B(ARG(1) + 127) = 0x16;
    ARG(1) = 0x1A;
    *B(ARG(0) + 573) = 0x1A;
    *B(ARG(0) + 777) = 1;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x16; c->r[31] = back; f_088616EC(c);
    frame_out_tails452(c);
}

/* (fighter): 0x0886469C when bit 7 of its +75 is set; else its count at +82, when set, one down (+262
 * cleared when it reaches zero), 0x0886DB2C unless the count is still running, and 0x08861848 (0x20
 * frame). Two copies. */
static void count_82_db2c_or_469c_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(1) < 0) { ARG(0) = c->r[16]; c->r[31] = b[3]; f_0886469C(c); frame_s0_out_tails452(c); return; }
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    int none = ARG(0) == 0;
    ARG(0) -= 1;
    if (none) { ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886DB2C(c); }
    else {
        ARG(1) = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)ARG(1) >> 16);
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
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    f_0886BF84(c);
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
        ARG(1) = 1;
        ARG(0) = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 235) = 1;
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
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails453(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): +820 the high byte of +822, 0x088616EC (fighter, 0x1D + +78), +28 by ten times +821, then
 * 0x0886175C (s0, s1 kept, 0x20 frame). Two copies. */
static void set_820_16ec_skip_28_at(Cpu *c, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    ARG(0) = (uint32_t)S16(c->r[17] + 2) & 0xFF00;
    ARG(0) = (uint32_t)((int32_t)ARG(0) >> 8);
    *B(c->r[17]) = (uint8_t)ARG(0);
    ARG(1) = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = c->r[16];
    ARG(1) += 0x1D;
    *W(c->r[29] + 24) = c->r[31];
    ARG(1) &= 0xFFFF; c->r[31] = b1; f_088616EC(c);
    ARG(0) = *B(c->r[17] + 1);
    ARG(2) = ARG(0) << 3;
    ARG(1) = *W(c->r[16] + 28);
    ARG(2) = ARG(0) + ARG(2);
    ARG(0) += ARG(2);
    ARG(0) = ARG(1) + ARG(0);
    *W(c->r[16] + 28) = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = b2; f_0886175C(c);
    tail_s0_s1_tails453(c);
}

/* (fighter): steps 1, 0, 7, 0, +236 = 8, facing (+11) from +697, +235 = 1, +127, +194, +696 cleared,
 * its owner's (+92) +127 = 0x1B, +573 = 0x1F, +777 = 1, then 0x088616EC (fighter, 0x1A) (0x20 frame).
 * Two copies. */
static void steps_1_0_7_0_owner_1b_at(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) = 1;
    *B(ARG(0) + 4) = 1;
    ARG(1) = 7;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 7;
    *B(ARG(0) + 7) = 0;
    ARG(1) = 8;
    ARG(2) = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 236) = 8;
    ARG(1) = 1;
    *B(ARG(0) + 11) = (uint8_t)ARG(2);
    *B(ARG(0) + 235) = 1;
    *B(ARG(0) + 127) = 0;
    *B(ARG(0) + 194) = 0;
    ARG(2) = *W(ARG(0) + 92);
    *B(ARG(0) + 696) = 0;
    ARG(3) = 0x1B;
    *B(ARG(2) + 127) = 0x1B;
    ARG(2) = 0x1F;
    *B(ARG(0) + 573) = 0x1F;
    *B(ARG(0) + 777) = 1;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x1A; c->r[31] = back; f_088616EC(c);
    frame_out_tails453(c);
}

/* (fighter): v0 = whether 0x0886BF84 says so; when it does, steps 1, 0, 7, 0, +236 = n, +235 = 1,
 * facing (+11) from +697 and fn (s0, s1 kept, 0x20 frame). Two copies. */
static void if_bf84_steps_236_at(Cpu *c, uint32_t n, void (*fn)(Cpu *), uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[31] = b1; f_0886BF84(c);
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
        ARG(1) = 1;
        ARG(0) = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 235) = 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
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
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails454(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): +7 one up, +235 = 1, facing (+11) from +697, 0x08863114, 0x0886CA2C (fighter, +194) and
 * 0x08861674 (fighter, 0xC + +194, 3 more when its +193 is set) (0x20 frame). Four copies. */
static void up_3114_ca2c_1674_by_193_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    ARG(0) = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(1) = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_08863114(c);
    ARG(1) = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    ARG(1) = (uint32_t)S8(c->r[16] + 193);
    ARG(0) = (ARG(0) + 0xC) & 0xFFFF;
    if (ARG(1) != 0) ARG(0) = (ARG(0) + 3) & 0xFFFF;
    ARG(1) = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = b[2]; f_08861674(c);
    frame_s0_out_tails454(c);
}

/* (fighter): +7 one up, +262 = 1, its speeds (+96, +104, +108 from the 12 bytes for its +194 at
 * a table, +100 = 0xC0000), then 0x088616EC (fighter, 0x22 + +194) (0x20 frame). Two copies. */
static void up_262_leap_by_194_16ec_22_at(Cpu *c, uint32_t table, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7);
    ARG(2) = (uint32_t)S8(ARG(0) + 194);
    ARG(1) += 1;
    ARG(3) = 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    c->r[8] = ARG(2) + ARG(2);
    *B(ARG(0) + 262) = 1;
    ARG(1) = ARG(2) + c->r[8];
    ARG(3) = table;
    ARG(1) <<= 2;
    ARG(1) += ARG(3);
    ARG(3) = *W(ARG(1));
    c->r[8] = 0xC0000;
    *W(ARG(0) + 96) = ARG(3);
    *W(ARG(0) + 100) = 0xC0000;
    ARG(3) = *W(ARG(1) + 4);
    *W(ARG(0) + 104) = ARG(3);
    ARG(2) += 0x22;
    ARG(3) = *W(ARG(1) + 8);
    ARG(1) = ARG(2) & 0xFFFF;
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 108) = ARG(3); c->r[31] = back; f_088616EC(c);
    frame_out_tails454(c);
}

/* (obj): its count at +83 one down; once below zero its step (+4) one up; else 0x088215C4 when the
 * bytes at 0x08E7594B and 0x08E75952 add up odd (0x20 frame). Two copies. */
static void count_83_next_or_blink_at(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) = ARG(0) + 0x53;
    ARG(2) = (uint32_t)S8(ARG(1)) - 1;
    ARG(3) = ARG(2) << 24;
    *B(ARG(1)) = (uint8_t)ARG(2);
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 24);
    *W(c->r[29] + 16) = c->r[31];
    int done = (int32_t)ARG(1) < 0;
    ARG(1) = 0x08E70000u;
    if (done) {
        ARG(1) = *B(ARG(0) + 4) + 1u;
        *B(ARG(0) + 4) = (uint8_t)ARG(1);
        frame_out_tails454(c);
        return;
    }
    ARG(1) += 0x5910;
    ARG(2) = (uint32_t)S8(ARG(1) + 59);
    ARG(1) = (uint32_t)S8(ARG(1) + 66);
    ARG(1) = (ARG(2) + ARG(1)) & 1;
    if (ARG(1) != 0) { c->r[31] = back; f_088215C4(c); }
    frame_out_tails454(c);
}

/* (obj): step (+4) one up, its picture from its owner's (+88) (+14, +24, at its x +18 and y +22), +12
 * cleared, +86 = 5, then 0x0887DF88 (obj, 0x48 when its +3 is 5, else 0x49) (0x20 frame). Two
 * copies. */
static void copy_owner_picture_df88_at(Cpu *c, uint32_t b1, uint32_t b2) {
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
    ARG(1) = (uint32_t)S16(ARG(2) + 18);
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)S16(ARG(2) + 22);
    ARG(2) = *B(ARG(0) + 3);
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
    ARG(3) = 5;
    ARG(1) = 5;
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 86) = 5;
    if (ARG(2) == 5) { ARG(1) = 0x48; c->r[31] = b1; f_0887DF88(c); }
    else { ARG(1) = 0x49; c->r[31] = b2; f_0887DF88(c); }
    frame_out_tails454(c);
}

/* (fighter): v0 = 1 when its +568 is clear and 0x0886C508 says so; then steps 1, 0, 7, 0, +236 = 6,
 * +235 = 1 and +194 = 1 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0895381C, unless_568_if_c508_steps) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 568);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    if (ARG(1) == 0) {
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
            ARG(1) = 1;
            *B(c->r[16] + 236) = 6;
            *B(c->r[16] + 235) = 1;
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
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    f_0886BF84(c);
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
        ARG(1) = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 235) = 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(1);
        *B(c->r[16] + 78) = (uint8_t)ARG(1);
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
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): its count at +82 one down; at zero, step 3, +237 cleared and +573 the byte of a table
 * for 0x0886E294's answer (when +81 is set) or for its +194 (0x20 frame). Two copies. */
static void count_82_573_by_table_at(Cpu *c, uint32_t table, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[16];
    ARG(1) -= 1;
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(0) = (uint32_t)((int32_t)ARG(2) >> 16);
    *W(c->r[29] + 20) = c->r[31];
    int run = ARG(0) != 0;
    ARG(0) = 3;
    if (!run) {
        ARG(1) = (uint32_t)S8(c->r[16] + 81);
        *B(c->r[16] + 7) = 3;
        if (ARG(1) != 0) { ARG(0) = c->r[16]; c->r[31] = back; f_0886E294(c); ARG(0) = c->r[2]; }
        else ARG(0) = (uint32_t)S8(c->r[16] + 194);
        ARG(1) = table;
        ARG(0) += ARG(1);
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
    ARG(1) = 0x28; c->r[31] = back; f_088616EC(c);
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
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails457(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): its side's bit (1 << +337) set in the byte at 0x092E1233 when bit 7 of its +75 is set;
 * when its +77 is set, +77 cleared and a new hidden object 0x08822EAC (0x73, k) it owns; then
 * 0x08861848 (0x20 frame). Two copies. */
static void mark_side_spawn_73_at(Cpu *c, uint32_t k, const uint32_t *b) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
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
        ARG(0) = 0x73;
        ARG(1) = k; c->r[31] = b[0]; f_08822EAC(c);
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
    ARG(1) = *B(ARG(0) + 4);
    ARG(2) = *W(ARG(0) + 88);
    ARG(1) += 1;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    ARG(1) = *H(ARG(2) + 24);
    ARG(3) = (uint32_t)S8(ARG(0) + 78);
    *H(ARG(0) + 24) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)S8(ARG(2) + 338);
    *B(ARG(0) + 3) = (uint8_t)ARG(1);
    *B(ARG(0) + 12) = 1;
    ARG(1) = ARG(3) + 0x15;
    *B(ARG(0) + 13) = (uint8_t)ARG(1);
    *B(ARG(0) + 14) = 0;
    ARG(1) = (uint32_t)S8(ARG(2) + 337);
    ARG(2) = table;
    ARG(1) += ARG(1);
    ARG(1) += ARG(2);
    ARG(1) = (uint32_t)S16(ARG(1));
    if (ARG(3) != 0) ARG(1) += 0x10;
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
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

