/* Move steps that end in a landing: a flight or fall checked against the floor each frame, and the
 * move, sound and stance a fighter lands into.
 *
 * Calls set only the arguments the PSP code sets; the rest are left as they are.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../guest_mem.h"

void f_08861848(Cpu *c);   /* (fighter): its animation ticked */
void f_0886163C(Cpu *c);   /* (fighter, n): its animation n */
void f_088616EC(Cpu *c);   /* (fighter, n): its animation n of the second list */
void f_0887C614(Cpu *c);   /* (fighter): the landing's sound */
void f_08862004(Cpu *c);   /* (fighter): 1 when it lands */
void f_0886E3CC(Cpu *c);   /* (fighter, a, b): the shake */
void f_08821330(Cpu *c);   /* (fighter): the screen's object */
void f_08931038(Cpu *c); void f_08993064(Cpu *c); void f_08904A20(Cpu *c); void f_08929118(Cpu *c);
void f_089376A8(Cpu *c); void f_08936178(Cpu *c); void f_0896F62C(Cpu *c);

#define F_STEP         7
#define F_FACING       11
#define F_X            16            /* a word, 16.16; the whole pixels at +18 */
#define F_Y            20            /* a word, 16.16; the whole pixels at +22 */
#define F_AIRBORNE     73
#define F_GAUGE_74     74
#define F_ANIM_ENDED   75            /* s8: below zero, the animation is over */
#define F_CUE          77            /* s8: a frame's cue */
#define F_SPEED_X      96
#define F_SPEED_Y      100
#define F_BRAKE_X      104
#define F_BRAKE_Y      108
#define F_FLOOR        132           /* s16 */
#define F_STRENGTH     194
#define F_TURN_BITS    238           /* s8 */
#define F_262          262
#define F_SIDE         337
#define F_CHOICE       386
#define F_DIVE_696     696
#define F_ONCE_828     828           /* a word */

static void tick(Cpu *c, gaddr fighter) { ARG(0) = fighter; f_08861848(c); }
static void step_on(gaddr fighter) { *B(fighter + F_STEP) = (uint8_t)(*B(fighter + F_STEP) + 1); }
static void call_on(Cpu *c, gaddr fighter, GuestFunc f) { ARG(0) = fighter; f(c); }
static void animation(Cpu *c, gaddr fighter, GuestFunc list, uint32_t n) { ARG(0) = fighter; ARG(1) = n; list(c); }
static int above_floor(gaddr f) { return S16(f + F_FLOOR) < S16(f + F_Y + 2); }
static void at_floor(gaddr f) { *H(f + F_Y + 2) = (uint16_t)S16(f + F_FLOOR); }

/* (fighter): flies (x and y by their speeds and slowings); down, step 3 at the floor, +262 cleared,
   the landing's sound, crouching and animation 0x10; else ticked. */
SFA_FUNC(0892B5C0, move_fly_land_crouch_10) {
    gaddr fighter = ARG(0);
    uint32_t vx = *W(fighter + F_SPEED_X), vy = *W(fighter + F_SPEED_Y);
    *W(fighter + F_X) = *W(fighter + F_X) + vx;
    *W(fighter + F_Y) = *W(fighter + F_Y) + vy;
    *W(fighter + F_SPEED_X) = vx + *W(fighter + F_BRAKE_X);
    *W(fighter + F_SPEED_Y) = vy + *W(fighter + F_BRAKE_Y);
    if (above_floor(fighter)) { tick(c, fighter); return; }
    *B(fighter + F_STEP) = 3; at_floor(fighter); *B(fighter + F_262) = 0; *B(fighter + F_AIRBORNE) = 0;
    call_on(c, fighter, f_0887C614);
    *B(fighter + F_DIVE_696) = 1;
    animation(c, fighter, f_088616EC, 0x10);
}

/* (fighter): 0x08931038; in the air it slides toward its facing and ticks; down, the next step at the
   floor, +262 cleared, the landing's sound and animation 0xD. */
SFA_FUNC(08930F38, move_air_slide_land_d) {
    gaddr fighter = ARG(0);
    call_on(c, fighter, f_08931038);
    if (above_floor(fighter)) {
        uint32_t speed = *W(fighter + F_SPEED_X);
        *W(fighter + F_X) = *W(fighter + F_X) + (*B(fighter + F_FACING) != 0 ? speed : 0u - speed);
        *W(fighter + F_SPEED_X) = speed + *W(fighter + F_BRAKE_X);
        tick(c, fighter);
        return;
    }
    at_floor(fighter);
    step_on(fighter);
    *B(fighter + F_262) = 0; *B(fighter + F_AIRBORNE) = 0; *H(fighter + F_Y) = 0;
    call_on(c, fighter, f_0887C614);
    animation(c, fighter, f_088616EC, 0xD);
}

/* (fighter): ticked until a cue; once 0x08993064 says so at the floor, the next step there with no
   speeds, 24 on toward its facing, +74 set and ticked. */
SFA_FUNC(0898FB48, move_creep_land_step) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) == 0) tick(c, fighter);
    call_on(c, fighter, f_08993064);
    if (c->r[2] == 0 || above_floor(fighter)) return;
    step_on(fighter);
    *W(fighter + F_Y) = (uint32_t)S16(fighter + F_FLOOR) << 16;
    *B(fighter + F_AIRBORNE) = 0;
    *W(fighter + F_SPEED_X) = 0; *W(fighter + F_BRAKE_X) = 0; *W(fighter + F_SPEED_Y) = 0; *W(fighter + F_BRAKE_Y) = 0;
    int32_t x = S16(fighter + F_X + 2);
    *H(fighter + F_X + 2) = (uint16_t)(*B(fighter + F_FACING) != 0 ? x + 0x18 : x - 0x18);
    *B(fighter + F_GAUGE_74) = 1;
    tick(c, fighter);
}

/* (fighter): when 0x08904A20 is negative and the animation has ended it falls at -0.375, and down
   lands (step 5 at the floor, +235 cleared, the landing's sound) into animation 0x1D + 2 x strength;
   ticked otherwise. */
SFA_FUNC(08903DA0, move_end_fall_land_1d) {
    gaddr fighter = ARG(0);
    call_on(c, fighter, f_08904A20);
    if (!((int32_t)c->r[2] < 0 && S8(fighter + F_ANIM_ENDED) < 0)) { tick(c, fighter); return; }
    *W(fighter + F_BRAKE_Y) = 0xFFFFA000u;
    if (above_floor(fighter)) { tick(c, fighter); return; }
    *B(fighter + F_STEP) = 5; at_floor(fighter);
    *B(fighter + 235) = 0; *B(fighter + F_AIRBORNE) = 0; *H(fighter + F_Y) = 0;
    call_on(c, fighter, f_0887C614);
    animation(c, fighter, f_088616EC, (uint32_t)((S8(fighter + F_STRENGTH) << 1) + 0x1D) & 0xFFFF);
}

/* (fighter): 0x08929118; in the air ticked; landed at strength 2 the first time, step 6 into
   animation 0x35 (no choice made) or 0x29; else the next step at the floor, the landing's sound and
   animation 0x12. */
SFA_FUNC(089277F0, move_land_once_or_12) {
    gaddr fighter = ARG(0);
    call_on(c, fighter, f_08929118);
    if (c->r[2] != 0) { tick(c, fighter); return; }
    if (S8(fighter + F_STRENGTH) == 2 && *W(fighter + F_ONCE_828) == 0) {
        *B(fighter + F_STEP) = 6; *W(fighter + F_ONCE_828) = 1;
        animation(c, fighter, f_088616EC, S8(fighter + F_CHOICE) < 0 ? 0x35 : 0x29);
        return;
    }
    step_on(fighter);
    at_floor(fighter); *B(fighter + F_AIRBORNE) = 0;
    call_on(c, fighter, f_0887C614);
    animation(c, fighter, f_088616EC, 0x12);
}

/* (fighter): 0x089376A8; below the floor 0x08936178; 48 or more above it and facing the way +238 asks
   (2 facing left, 1 right) the next step with no y speed, animation 0x29 and the landing's sound;
   else ticked. */
SFA_FUNC(089360BC, move_air_turn_29) {
    gaddr fighter = ARG(0);
    call_on(c, fighter, f_089376A8);
    int32_t floor = S16(fighter + F_FLOOR), y = S16(fighter + F_Y + 2);
    if (y < floor) { call_on(c, fighter, f_08936178); return; }
    int high = !((uint16_t)y < (uint16_t)(floor + 0x30));
    if (!(high && S8(fighter + F_TURN_BITS) == (*B(fighter + F_FACING) == 0 ? 2 : 1))) { tick(c, fighter); return; }
    *W(fighter + F_BRAKE_Y) = 0; step_on(fighter); *W(fighter + F_SPEED_Y) = 0;
    animation(c, fighter, f_088616EC, 0x29);
    call_on(c, fighter, f_0887C614);
}

/* (fighter): 0x0896F62C; falling at the floor, the next step there, set beside the screen's object
   (96 or 288 in by its side) and animation 4; else ticked. */
SFA_FUNC(0896B634, move_land_beside_4) {
    gaddr fighter = ARG(0);
    call_on(c, fighter, f_0896F62C);
    if (!((int32_t)*W(fighter + F_SPEED_Y) < 0 && !(*H(fighter + F_FLOOR) < *H(fighter + F_Y + 2)))) { tick(c, fighter); return; }
    at_floor(fighter);
    step_on(fighter);
    *H(fighter + F_Y) = 0; *B(fighter + F_AIRBORNE) = 0;
    call_on(c, fighter, f_08821330);
    *W(fighter + F_X) = *W(c->r[2] + F_X) + (S8(fighter + F_SIDE) != 0 ? 0x1200000u : 0x600000u);
    animation(c, fighter, f_0886163C, 4);
}

/* (fighter): ticked on a cue; else in the air until 0x08862004 lands it: the next step at the floor,
   +262 cleared, the landing's sound, a shake (10, 10), animation 0x33 + strength and +74 raised by
   strength - 1. */
SFA_FUNC(089766FC, move_air_land_33) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) != 0) { tick(c, fighter); return; }
    *B(fighter + F_AIRBORNE) = 1;
    call_on(c, fighter, f_08862004);
    if (c->r[2] == 0) { tick(c, fighter); return; }
    step_on(fighter);
    *B(fighter + F_AIRBORNE) = 0; at_floor(fighter); *H(fighter + F_Y) = 0; *B(fighter + F_262) = 0;
    call_on(c, fighter, f_0887C614);
    ARG(0) = fighter; ARG(1) = 0xA; ARG(2) = 0xA; f_0886E3CC(c);
    animation(c, fighter, f_088616EC, (uint32_t)(S8(fighter + F_STRENGTH) + 0x33) & 0xFFFF);
    *B(fighter + F_GAUGE_74) = (uint8_t)(S8(fighter + F_GAUGE_74) + S8(fighter + F_STRENGTH) - 1);
}

/* ---- more landings: into a count, after a cue, into a move with the landing's sound -------------- */

void f_08937744(Cpu *c); void f_089376E4(Cpu *c); void f_0896A34C(Cpu *c); void f_08999370(Cpu *c);
void f_088EFBF4(Cpu *c); void f_088F3FA4(Cpu *c); void f_088F8AF8(Cpu *c); void f_08908BD8(Cpu *c);
void f_08908B7C(Cpu *c); void f_089930D8(Cpu *c); void f_0899CF6C(Cpu *c);

#define F_FIRST        196           /* s8: the special's own step */

static int below_floor(gaddr f) { return S16(f + F_Y + 2) < S16(f + F_FLOOR); }
/* Down at the floor: whole pixels and fraction, out of the air. */
static void down(gaddr f) { at_floor(f); *B(f + F_AIRBORNE) = 0; *H(f + F_Y) = 0; }

/* (fighter): 0x08937744, 0x089376E4; below the floor it lands (+196 counted, +74 set); ticked. */
SFA_FUNC(089374B0, move_air_land_196) {
    gaddr fighter = ARG(0);
    call_on(c, fighter, f_08937744);
    call_on(c, fighter, f_089376E4);
    if (below_floor(fighter)) {
        *B(fighter + F_FIRST) = (uint8_t)(S8(fighter + F_FIRST) + 1);
        down(fighter); *B(fighter + F_GAUGE_74) = 1;
    }
    tick(c, fighter);
}

/* (fighter): 0x0896A34C; below the floor the next step down there (+262 cleared); ticked while no
   cue. */
SFA_FUNC(08968C18, move_air_land_flag) {
    gaddr fighter = ARG(0);
    call_on(c, fighter, f_0896A34C);
    if (below_floor(fighter)) { step_on(fighter); down(fighter); *B(fighter + F_262) = 0; }
    if (S8(fighter + F_CUE) == 0) tick(c, fighter);
}

/* (fighter): 0x08999370; in the air ticked; down, step 4 at the floor, +262 cleared and animation
   0x2C. */
SFA_FUNC(08996BA0, move_land_2c) {
    gaddr fighter = ARG(0);
    call_on(c, fighter, f_08999370);
    if (above_floor(fighter)) { tick(c, fighter); return; }
    *B(fighter + F_STEP) = 4;
    *W(fighter + F_Y) = (uint32_t)S16(fighter + F_FLOOR) << 16;
    *B(fighter + F_AIRBORNE) = 0; *B(fighter + F_262) = 0;
    animation(c, fighter, f_088616EC, 0x2C);
}

/* (fighter): once 0x08862004 lands it the next step down there and ticked; else ticked while no cue
   (or, `while_not_negative`, while the cue is not negative). */
static void rise_land(Cpu *c, int while_not_negative, int clear_262) {
    gaddr fighter = ARG(0);
    call_on(c, fighter, f_08862004);
    if (c->r[2] != 0) {
        step_on(fighter); down(fighter);
        if (clear_262) *B(fighter + F_262) = 0;
        tick(c, fighter);
        return;
    }
    int32_t cue = S8(fighter + F_CUE);
    if (while_not_negative ? cue >= 0 : cue == 0) tick(c, fighter);
}
SFA_FUNC(089A7E60, move_rise_land_flag) { rise_land(c, 0, 0); }
SFA_FUNC(089A6974, move_rise_land_a) { rise_land(c, 0, 1); }
SFA_FUNC(089A720C, move_rise_land_b) { rise_land(c, 1, 1); }

/* (fighter): when 0x088EFBF4 lands it, the landing's sound, the next step down there and animation
   0x11; else ticked. */
SFA_FUNC(088EFB40, move_land_11_b) {
    gaddr fighter = ARG(0);
    call_on(c, fighter, f_088EFBF4);
    if (c->r[2] == 0) { tick(c, fighter); return; }
    call_on(c, fighter, f_0887C614);
    *W(fighter + F_Y) = (uint32_t)S16(fighter + F_FLOOR) << 16; *B(fighter + F_AIRBORNE) = 0;
    step_on(fighter);
    animation(c, fighter, f_0886163C, 0x11);
}

/* (fighter): when `landed` gives below 0, step `step` down at the floor with the landing's sound and
   `move` of `list`; else ticked. */
static void land_into(Cpu *c, GuestFunc landed, uint8_t step, GuestFunc list, uint32_t move) {
    gaddr fighter = ARG(0);
    call_on(c, fighter, landed);
    if ((int32_t)c->r[2] >= 0) { tick(c, fighter); return; }
    if (step == 8) call_on(c, fighter, f_0887C614);
    *B(fighter + F_STEP) = step; down(fighter);
    if (step != 8) call_on(c, fighter, f_0887C614);
    animation(c, fighter, list, move);
}
SFA_FUNC(088F3B88, move_land_4_11) { land_into(c, f_088F3FA4, 4, f_0886163C, 0x11); }
SFA_FUNC(088F877C, move_land_4_11_b) { land_into(c, f_088F8AF8, 4, f_0886163C, 0x11); }
SFA_FUNC(088F4F64, move_land_13) { land_into(c, f_088F3FA4, 8, f_088616EC, 0x13); }

/* (fighter): 0x08908BD8; above the floor 0x08908B7C; else the next step down there with the landing's
   sound. */
SFA_FUNC(08907778, move_air_or_land_cue) {
    gaddr fighter = ARG(0);
    call_on(c, fighter, f_08908BD8);
    if (above_floor(fighter)) { call_on(c, fighter, f_08908B7C); return; }
    step_on(fighter); down(fighter);
    call_on(c, fighter, f_0887C614);
}

/* (fighter): `landed` first; in the air ticked; down, the next step at the floor (its fraction kept
   with `keep_fraction`), `clear` cleared, the landing's sound and animation `move` + strength (x
   `times`). */
static void land_by_strength(Cpu *c, GuestFunc landed, uint16_t clear, uint32_t move, int times, int keep_fraction) {
    gaddr fighter = ARG(0);
    call_on(c, fighter, landed);
    if (above_floor(fighter)) { tick(c, fighter); return; }
    step_on(fighter);
    at_floor(fighter); *B(fighter + F_AIRBORNE) = 0;
    if (!keep_fraction) *H(fighter + F_Y) = 0;
    *B(fighter + clear) = 0;
    call_on(c, fighter, f_0887C614);
    animation(c, fighter, f_088616EC, (uint32_t)(S8(fighter + F_STRENGTH) * times + (int32_t)move) & 0xFFFF);
}
SFA_FUNC(0898B304, move_land_24) { land_by_strength(c, f_08862004, F_262, 0x24, 1, 0); }
SFA_FUNC(08991674, move_land_75) { land_by_strength(c, f_089930D8, 235, 0x75, 1, 0); }
SFA_FUNC(0899BBC0, move_land_c2) { land_by_strength(c, f_0899CF6C, F_262, 0xC, 2, 1); }

/* (fighter): 0x08862004; on landing the next step at the floor, +262 cleared and animation 0x5D +
   strength; else ticked. */
SFA_FUNC(089909D8, move_land_5d) {
    gaddr fighter = ARG(0);
    call_on(c, fighter, f_08862004);
    if (c->r[2] == 0) { tick(c, fighter); return; }
    step_on(fighter);
    *W(fighter + F_Y) = (uint32_t)S16(fighter + F_FLOOR) << 16;
    *B(fighter + F_AIRBORNE) = 0; *B(fighter + F_262) = 0;
    animation(c, fighter, f_088616EC, (uint32_t)(S8(fighter + F_STRENGTH) + 0x5D) & 0xFFFF);
}

/* ---- landings into a move by strength, with a pause, or from a hop ------------------------------ */

void f_0894CAF4(Cpu *c); void f_08961428(Cpu *c); void f_08961448(Cpu *c);

#define LAND_10_SPEEDS 0x08A90070u   /* (x, y) by strength */

/* (fighter): 0x0894CAF4; down, the next step at the floor, +262 cleared, the landing's sound and
   animation 0x2B + strength; else ticked. */
SFA_FUNC(0894A288, move_land_2b_b) {
    gaddr fighter = ARG(0);
    call_on(c, fighter, f_0894CAF4);
    if (above_floor(fighter)) { tick(c, fighter); return; }
    step_on(fighter);
    *W(fighter + F_Y) = (uint32_t)S16(fighter + F_FLOOR) << 16;
    *B(fighter + F_AIRBORNE) = 0; *B(fighter + F_262) = 0;
    call_on(c, fighter, f_0887C614);
    animation(c, fighter, f_088616EC, (uint32_t)(S8(fighter + F_STRENGTH) + 0x2B) & 0xFFFF);
}

/* (fighter): 0x08961448; in the air ticked; down, the next step there, +235 / +262 cleared, animation
   0xC and a pause of 2 x strength + 1 (+74). */
SFA_FUNC(0895D2A4, move_land_c_pause) {
    gaddr fighter = ARG(0);
    call_on(c, fighter, f_08961448);
    if (above_floor(fighter)) { tick(c, fighter); return; }
    step_on(fighter); down(fighter); *B(fighter + 235) = 0; *B(fighter + F_262) = 0;
    animation(c, fighter, f_088616EC, 0xC);
    *B(fighter + F_GAUGE_74) = (uint8_t)((S8(fighter + F_STRENGTH) << 1) + 1);
}

/* (fighter): 0x08961428; down, the next step there, +235 cleared, the landing's sound and animation
   0x63 + strength; else ticked. */
SFA_FUNC(0895EF7C, move_land_63) {
    gaddr fighter = ARG(0);
    call_on(c, fighter, f_08961428);
    if (above_floor(fighter)) { tick(c, fighter); return; }
    step_on(fighter); down(fighter); *B(fighter + 235) = 0;
    call_on(c, fighter, f_0887C614);
    animation(c, fighter, f_088616EC, (uint32_t)(S8(fighter + F_STRENGTH) + 0x63) & 0xFFFF);
}

/* (fighter): ticked on a cue; else in the air until 0x08862004 lands it: the next step, the landing's
   sound, a hop by strength (x along its facing) and animation 0x10 + strength. */
SFA_FUNC(08973E74, move_air_land_10) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) != 0) { tick(c, fighter); return; }
    *B(fighter + F_AIRBORNE) = 1;
    call_on(c, fighter, f_08862004);
    if (c->r[2] == 0) { tick(c, fighter); return; }
    *B(fighter + F_AIRBORNE) = 0; step_on(fighter);
    call_on(c, fighter, f_0887C614);
    int32_t strength = S8(fighter + F_STRENGTH);
    gaddr speeds = LAND_10_SPEEDS + ((uint32_t)strength << 3);
    *W(fighter + F_SPEED_X) = *B(fighter + F_FACING) != 0 ? *W(speeds) : 0u - *W(speeds);
    *W(fighter + F_SPEED_Y) = *W(speeds + 4);
    animation(c, fighter, f_088616EC, (uint32_t)(strength + 0x10) & 0xFFFF);
}

/* (fighter): a negative hit-stop starts a hop (put on the floor if below it; step 3, x -0.5, y 8.0
   falling -0.5) into animation 9 + strength; else once 0x08862004 lands it step 4 at the floor, +262
   cleared, animation 0x2C; otherwise ticked. */
SFA_FUNC(08996AE0, move_hop_or_land_2c) {
    gaddr fighter = ARG(0);
    if (S8(fighter + 123) < 0) {
        if (above_floor(fighter)) *W(fighter + F_Y) = (uint32_t)S16(fighter + F_FLOOR) << 16;
        *B(fighter + F_STEP) = 3;
        *W(fighter + F_SPEED_X) = 0xFFFF8000u; *W(fighter + F_BRAKE_X) = 0;
        *W(fighter + F_SPEED_Y) = 0x80000; *W(fighter + F_BRAKE_Y) = 0xFFFF8000u;
        animation(c, fighter, f_088616EC, (uint32_t)(S8(fighter + F_STRENGTH) + 9) & 0xFFFF);
        return;
    }
    call_on(c, fighter, f_08862004);
    if (c->r[2] == 0) { tick(c, fighter); return; }
    *B(fighter + F_STEP) = 4;
    *W(fighter + F_Y) = (uint32_t)S16(fighter + F_FLOOR) << 16;
    *B(fighter + F_AIRBORNE) = 0; *B(fighter + F_262) = 0;
    animation(c, fighter, f_088616EC, 0x2C);
}

/* ---- landings into 0x17 and 0x11 ---------------------------------------------------------------- */

/* (fighter): once 0x08862004 lands it, step 9 (or the next step) at the floor with the landing's sound
   and animation `move`; else ticked. */
static void land_17_11(Cpu *c, int step_9, GuestFunc list, uint32_t move) {
    gaddr fighter = ARG(0);
    call_on(c, fighter, f_08862004);
    if (c->r[2] == 0) { tick(c, fighter); return; }
    if (step_9) *B(fighter + F_STEP) = 9; else step_on(fighter);
    *W(fighter + F_Y) = (uint32_t)S16(fighter + F_FLOOR) << 16;
    *B(fighter + F_AIRBORNE) = 0;
    call_on(c, fighter, f_0887C614);
    animation(c, fighter, list, move);
}
SFA_FUNC(089462B0, move_land_17) { land_17_11(c, 1, f_088616EC, 0x17); }
SFA_FUNC(089162F0, move_land_11) { land_17_11(c, 0, f_0886163C, 0x11); }

/* ---- falls checked with 0x08912FEC -------------------------------------------------------------- */

void f_08912FEC(Cpu *c); void f_08861674(Cpu *c);

static int falling(gaddr f) { return (*W(f + F_SPEED_Y) & 0x80000000u) != 0; }

/* (fighter): 0x08912FEC; falling below the floor step 1 down there and move 0x20; else ticked. */
SFA_FUNC(0890F9D0, move_fall_land_20) {
    gaddr fighter = ARG(0);
    call_on(c, fighter, f_08912FEC);
    if (!falling(fighter) || !below_floor(fighter)) { tick(c, fighter); return; }
    *B(fighter + F_STEP) = 1;
    *W(fighter + F_Y) = (uint32_t)S16(fighter + F_FLOOR) << 16;
    *B(fighter + F_AIRBORNE) = 0;
    animation(c, fighter, f_08861674, 0x20);
}

/* (fighter): 0x08912FEC; falling, a cue makes the next step with no x speed into animation 0x14 +
   strength; else ticked. */
SFA_FUNC(089116A0, move_fall_flag_14) {
    gaddr fighter = ARG(0);
    call_on(c, fighter, f_08912FEC);
    if (!falling(fighter) || S8(fighter + F_CUE) == 0) { tick(c, fighter); return; }
    step_on(fighter);
    *W(fighter + F_SPEED_X) = 0; *W(fighter + F_BRAKE_X) = 0;
    animation(c, fighter, f_088616EC, (uint32_t)(S8(fighter + F_STRENGTH) + 0x14) & 0xFFFF);
}

/* ---- landings after a rise, a fall into step 4, into 0x1C ---------------------------------------- */

void f_0899FC90(Cpu *c); void f_089A2620(Cpu *c);

/* (fighter): 0x0899FC90; below the floor the next step down there (+235 / +262 cleared) into animation 6
   + strength; else a cue (taken) runs 0x089A2620, and ticked. */
SFA_FUNC(0899FBA8, move_land_6_or_flag) {
    gaddr fighter = ARG(0);
    call_on(c, fighter, f_0899FC90);
    if (below_floor(fighter)) {
        step_on(fighter); *B(fighter + F_AIRBORNE) = 0;
        *W(fighter + F_Y) = (uint32_t)S16(fighter + F_FLOOR) << 16;
        *B(fighter + 235) = 0; *B(fighter + F_262) = 0;
        animation(c, fighter, f_088616EC, (uint32_t)(S8(fighter + F_STRENGTH) + 6) & 0xFFFF);
        return;
    }
    if (S8(fighter + F_CUE) != 0) { *B(fighter + F_CUE) = 0; call_on(c, fighter, f_089A2620); }
    tick(c, fighter);
}

/* (fighter): it falls; down, step 4 with the landing's sound, +262 / +235 cleared, at the floor and
   ticked; in the air ticked while no cue. */
SFA_FUNC(088F81E0, move_fall_land_4) {
    gaddr fighter = ARG(0);
    uint32_t speed = *W(fighter + F_SPEED_Y);
    *W(fighter + F_Y) += speed;
    *W(fighter + F_SPEED_Y) = speed + *W(fighter + F_BRAKE_Y);
    if (above_floor(fighter)) { if (S8(fighter + F_CUE) == 0) tick(c, fighter); return; }
    *B(fighter + F_STEP) = 4;
    call_on(c, fighter, f_0887C614);
    *B(fighter + F_AIRBORNE) = 0; *B(fighter + F_262) = 0; *B(fighter + 235) = 0;
    at_floor(fighter);
    tick(c, fighter);
}

/* (fighter): 0x08912FEC; falling below the floor step 5 down there into animation 0x1C + 2 x strength;
   else ticked. */
SFA_FUNC(08911418, move_fall_land_1c) {
    gaddr fighter = ARG(0);
    call_on(c, fighter, f_08912FEC);
    if (!falling(fighter) || !below_floor(fighter)) { tick(c, fighter); return; }
    *W(fighter + F_Y) = (uint32_t)S16(fighter + F_FLOOR) << 16;
    *B(fighter + F_AIRBORNE) = 0; *B(fighter + F_STEP) = 5;
    animation(c, fighter, f_088616EC, (uint32_t)((S8(fighter + F_STRENGTH) << 1) + 0x1C) & 0xFFFF);
}

/* (fighter): 0x08912FEC; below the floor the next step down there (+262 cleared), the landing's sound
   and animation 0x17 + strength; else ticked. */
SFA_FUNC(08911728, move_land_17_b) {
    gaddr fighter = ARG(0);
    call_on(c, fighter, f_08912FEC);
    if (!below_floor(fighter)) { tick(c, fighter); return; }
    step_on(fighter);
    *W(fighter + F_Y) = (uint32_t)S16(fighter + F_FLOOR) << 16;
    *B(fighter + F_AIRBORNE) = 0; *B(fighter + F_262) = 0;
    call_on(c, fighter, f_0887C614);
    animation(c, fighter, f_088616EC, (uint32_t)(S8(fighter + F_STRENGTH) + 0x17) & 0xFFFF);
}

/* (fighter): 0x08912FEC; falling below the floor the next step down there (its x fraction cleared,
   +262 cleared) placed beside the screen's object (96 / 288 in by its side); ticked while no cue. */
SFA_FUNC(0890E2E0, move_fall_land_beside) {
    gaddr fighter = ARG(0);
    call_on(c, fighter, f_08912FEC);
    if (falling(fighter) && below_floor(fighter)) {
        step_on(fighter);
        *W(fighter + F_Y) = (uint32_t)S16(fighter + F_FLOOR) << 16;
        *W(fighter + F_X) &= 0xFFFF0000u;
        *B(fighter + F_AIRBORNE) = 0; *B(fighter + F_262) = 0;
        call_on(c, fighter, f_08821330);
        *H(fighter + F_X + 2) = (uint16_t)(S16(c->r[2] + F_X + 2) + (S8(fighter + F_SIDE) != 0 ? 0x120 : 0x60));
    }
    if (S8(fighter + F_CUE) == 0) tick(c, fighter);
}


void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_08864740(Cpu *c);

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

SFA_FUNC(089A7F78, set_7_then_616ec_c) {
    c->r[29] -= 0x20;
    ARG(1) = 1;
    *B(ARG(0) + 7) = 1;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0;
    f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089472B0, step_6_is_1_then_6163c_c) { step_1_then(c, 6, f_0886163C, 0x089472D0u); }

SFA_FUNC(08991DCC, count_196_mark_73_a) { count_196_mark_73(c); }

SFA_FUNC(08997F50, count_196_mark_73_b) { count_196_mark_73(c); }

/* (fighter): when its +77 is set, +7 = 5 and +73 = 1; then 0x08861848 (0x20 frame). */
SFA_FUNC(08946D84, step_5_if_77_then_61848) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    int set = ARG(1) != 0;
    ARG(1) = 5;
    if (set) {
        ARG(2) = 1;
        *B(ARG(0) + 7) = 5;
        *B(ARG(0) + 73) = 1;
    }
    f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): landed (+75 below zero), its +7 becomes 3; otherwise 0x08861848 (0x20 frame). */
SFA_FUNC(08947088, landed_step_3_or_go) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int air = (int32_t)ARG(1) >= 0;
    ARG(1) = 3;
    if (air) { f_08861848(c); }
    else *B(ARG(0) + 7) = 3;
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089A6ADC, step_7_up_unless_77_then_61848_c) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
    }
    f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its +7 one up, then speeds: +96 = 0x98000, +104 = -0x8000, +100 = 0x90000, +108 = -0x6000. */
SFA_FUNC(08927C04, obj_launch_c) {
    gaddr o = ARG(0);
    *B(o + 7) = (uint8_t)(*B(o + 7) + 1u);
    *W(o + 96) = 0x98000;
    *W(o + 104) = 0xFFFF8000u;
    *W(o + 100) = 0x90000;
    *W(o + 108) = 0xFFFFA000u;
}

SFA_FUNC(0899102C, step_196_with_600_67c0) { step_196_with_600(c, 0x08A967C0u, 0x08991058u); }

SFA_FUNC(08997584, step_196_with_600_89dc) { step_196_with_600(c, 0x08A989DCu, 0x089975B0u); }

/* (fighter): landed (+75 below zero), its owner's (+92) +543 = 5 and 0x0886469C; otherwise
   0x08861848 (0x20 frame; the owner left in a1). */
SFA_FUNC(08991BE4, landed_owner_543_469c_or_go) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(0) + 92);
    if ((int32_t)ARG(2) < 0) {
        ARG(2) = 5;
        *B(ARG(1) + 543) = 5;
        f_0886469C(c);
    } else {
        f_08861848(c);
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
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80u;
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_0886469C(c); }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): its +6 one up, +11 takes +697, +197 and +196 cleared, then 0x0886163C (fighter, 0)
   (0x20 frame). */
SFA_FUNC(08992AE0, up_6_turn_then_6163c) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 6) = (uint8_t)(*B(ARG(0) + 6) + 1u);
    *B(ARG(0) + 11) = (uint8_t)ARG(2);
    *B(ARG(0) + 197) = 0;
    *B(ARG(0) + 196) = 0;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0;
    f_0886163C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(08997D68, landed_owner_543_469c_or_go_b) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(0) + 92);
    if ((int32_t)ARG(2) < 0) {
        ARG(2) = 5;
        *B(ARG(1) + 543) = 5;
        f_0886469C(c);
    } else {
        f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): with its +77 set, its +7 one up and +82 = 30; then 0x08861848 (0x20 frame). */
SFA_FUNC(089077E4, step_up_30_if_77_then_61848) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        ARG(2) = 0x1E;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        *H(ARG(0) + 82) = 0x1E;
    }
    f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(08927B8C, landed7_owner_543_469c) { landed7_owner_543(c, f_0886469C, 0x08927BB0u, 0x08927BC4u); }

SFA_FUNC(08927D6C, landed7_owner_543_4740) { landed7_owner_543(c, f_08864740, 0x08927D90u, 0x08927DA4u); }



void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_08864740(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886D468(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886DEC8(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887D144(Cpu *c);
void f_0892B188(Cpu *c);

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

/* How many of the two fighters (0x092E3EA0, 0x092E4338) have 10 at +338 (v0 left as it was when the
   first has not). Two copies. */
static void count_338_is_10_of(Cpu *c) {
    c->r[5] = (uint32_t)S8(0x092E3EA0u + 338);
    ARG(0) = 10;
    if (c->r[5] == 10) c->r[2] = 1;
    c->r[5] = (uint32_t)S8(0x092E4338u + 338);
    if (c->r[5] == 10) c->r[2] += 1;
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

SFA_FUNC(08947238, landed_turn_4740) { landed_turn_then(c, f_08864740, 0x0894725Cu, 0x08947270u); }

SFA_FUNC(089464FC, step_1_ca2c_then_616ec_3a_a) { step_1_ca2c_3_then_616ec(c, 0x3A, 0x08946520u); }

SFA_FUNC(08946740, step_1_ca2c_then_616ec_3a_b) { step_1_ca2c_3_then_616ec(c, 0x3A, 0x08946764u); }

SFA_FUNC(089469C4, step_1_ca2c_then_616ec_3e) { step_1_ca2c_3_then_616ec(c, 0x3E, 0x089469E8u); }

/* (fighter): its +6 becomes 2 unless the round state's (0x092E1228) +36 or +28 is set; then
   0x08861848 (0x20 frame). */
SFA_FUNC(089472DC, step_6_is_2_unless_round_c) {
    c->r[29] -= 0x20;
    ARG(1) = 0x092E1228u;
    ARG(2) = (uint32_t)S8(0x092E1228u + 36);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) == 0) {
        ARG(1) = (uint32_t)S8(0x092E1228u + 28);
        int set = ARG(1) != 0;
        ARG(1) = 2;
        if (!set) *B(ARG(0) + 6) = 2;
    }
    f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): +7 = 11, speeds cleared but +108 = -0x5800, +591 cleared, then 0x0886163C (fighter,
   0x21) (0x20 frame). */
SFA_FUNC(0895FBF8, step_11_fall_then_6163c) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 7) = 11;
    *W(ARG(0) + 96) = 0;
    *W(ARG(0) + 104) = 0;
    ARG(1) = 0xFFFFA800u;
    *W(ARG(0) + 100) = 0;
    *W(ARG(0) + 108) = 0xFFFFA800u;
    *B(ARG(0) + 591) = 0;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x21;
    f_0886163C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): the handler bits 4..5 of its +78 pick from the table at 0x08A85C5C (0x20 frame). */
SFA_FUNC(0895FCC4, step_by_78_5c5c) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)((int32_t)((uint32_t)S8(ARG(0) + 78) & 0x30u) >> 4) << 2;
    ARG(2) = 0x08A85C5Cu;
    ARG(1) = *W(ARG(1) + 0x08A85C5Cu);
    *W(c->r[29] + 16) = c->r[31];
    rt_call_indirect(c, ARG(1));
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(08992B18, up_6_unless_round_28_d) { up_6_unless_round_28(c, 0x08992B48u); }

SFA_FUNC(08992DA0, count_338_is_10_b) { count_338_is_10_of(c); }

SFA_FUNC(089A827C, by_62004_k) { by_62004_yes_first(c, 0x089A8290u); }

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
    f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    ARG(0) = c->r[16]; f_0887D144(c);
    ARG(0) = c->r[16]; ARG(1) = 0x14;
    f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089284FC, if_77_step_2_b144_87) { if_77_step_b144_then_go(c, 2, 0x87, 0x08928528u); }

SFA_FUNC(089285F0, if_77_step_1_b144_88) { if_77_step_b144_then_go(c, 1, 0x88, 0x0892861Cu); }

/* (fighter): +7 = 1, then 0x0892B188, 0x0886D468, 0x088370D8 and 0x088616EC (fighter, 0x11) (0x20
   frame, s0). */
SFA_FUNC(0892B6E8, step_1_three_then_616ec) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 7) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0892B188(c);
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    ARG(0) = c->r[16]; ARG(1) = 0x11;
    f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(08946920, go_then_if_77_is_1_47) { go_then_if_77_is_1(c, 0x47, 0x08946934u); }

SFA_FUNC(08946C58, go_then_if_77_is_1_48) { go_then_if_77_is_1(c, 0x48, 0x08946C6Cu); }

SFA_FUNC(089925D8, by_62004_c614_e) { by_62004_c614(c, 0x089925ECu); }

SFA_FUNC(0899814C, count_82_469c_or_go_j) {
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

/* (fighter): +7 = 1, then 0x0887D144, 0x0886D468, 0x088370D8 and 0x088616EC (fighter, 0x13) (0x20
   frame, s0). */
SFA_FUNC(089A72F4, step_1_d144_d468_70d8_then_616ec) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 7) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0887D144(c);
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    ARG(0) = c->r[16]; ARG(1) = 0x13;
    f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848, then 0x0886DEC8 when its +76 is set, else 0x0886DDCC (0x20 frame, s0). */
SFA_FUNC(089A84DC, go_then_by_76) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    int set = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (set) { f_0886DEC8(c); }
    else { f_0886DDCC(c); }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08861A38(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886DEC8(Cpu *c);

static void frame_out(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }
static void frame_s0_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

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
        f_0886B144(c);
    }
    ARG(0) = c->r[16];
    f_08861848(c);
    frame_s0_out(c);
}

SFA_FUNC(08992624, count_82_below_ddcc_a) { count_82_below_up_then(c, f_0886DDCC, 0x0899265Cu); }

SFA_FUNC(08992874, count_82_below_dec8_a) { count_82_below_up_then(c, f_0886DEC8, 0x089928ACu); }

/* (fighter): +76 cleared; unless +77 is set, +7 one up and +73 = 1; then 0x08861848 (0x20 frame). */
SFA_FUNC(08927C38, clear_76_unless_77_up) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) *B(ARG(0) + 76) = 0;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        ARG(2) = 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        *B(ARG(0) + 73) = 1;
    }
    f_08861848(c);
    frame_out(c);
}

/* As 0x088F124C. */
SFA_FUNC(089285A0, land_if_62004_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 73) = 0;
        ARG(0) <<= 16;
        *W(c->r[16] + 20) = ARG(0);
        ARG(0) = c->r[16];
        f_0886469C(c);
    } else {
        ARG(0) = c->r[16];
        f_08861848(c);
    }
    frame_s0_out(c);
}

SFA_FUNC(08946EFC, land_if_62004_c) { land_if_62004_at(c, 0x08946F10u, 0x08946F20u, 0x08946F3Cu); }

SFA_FUNC(08947038, land_if_62004_d) { land_if_62004_at(c, 0x0894704Cu, 0x0894705Cu, 0x08947078u); }

/* (fighter): 0x08861848, then when its +77 is set, +7 one up and y (+22) 40 down (0x20 frame). */
SFA_FUNC(0895F418, f61848_if_77_up_y40) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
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

SFA_FUNC(08992FC0, count_82_below_mark_a) { count_82_below_mark(c); }

SFA_FUNC(08991064, hit_58_a) { hit_58(c, 0x089910A0u); }

SFA_FUNC(08991CA4, hit_58_b) { hit_58(c, 0x08991CE0u); }

SFA_FUNC(089975BC, hit_58_c) { hit_58(c, 0x089975F8u); }

SFA_FUNC(08997E28, hit_58_d) { hit_58(c, 0x08997E64u); }

SFA_FUNC(08991B94, up_c_if_62004_a) { up_c_if_62004(c, 0x08991BA8u, 0x08991BB8u, 0x08991BD4u); }

SFA_FUNC(08997D18, up_c_if_62004_b) { up_c_if_62004(c, 0x08997D2Cu, 0x08997D3Cu, 0x08997D58u); }



void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08861A38(Cpu *c);
void f_08861BE8(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886DEC8(Cpu *c);
void f_0887C614(Cpu *c);

static void frame_out_tails444(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails444(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +7 one up, +262 = 1, its count at +254 one down unless +80 is set, +235 and +696
 * cleared, then 0x088616EC (fighter, k) (0x20 frame). */
static void up_count_254_235_then(Cpu *c, uint32_t k, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S8(ARG(0) + 80);
    c->r[6] = 1;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 262) = 1;
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)c->r[5];
    }
    *B(ARG(0) + 235) = 0;
    *B(ARG(0) + 696) = 0;
    c->r[5] = k;
    c->r[31] = back; f_088616EC(c);
    frame_out_tails444(c);
}

/* (obj, fighter): when the byte (+o of the obj, or of the fighter) is below zero, the obj's count at
 * +196 one up and 0x08861A38 (fighter, k, 1); else 0x08861BE8 (fighter) (0x20 frame). */
static void hit_or_61be8(Cpu *c, int of_fighter, int o, uint32_t k, uint32_t b_hit, uint32_t b_else) {
    c->r[29] -= 0x20;
    c->r[6] = ARG(1);
    c->r[7] = (uint32_t)S8((of_fighter ? c->r[6] : ARG(0)) + o);
    c->r[5] = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[6];
    if ((int32_t)c->r[7] >= 0) { c->r[31] = b_else; f_08861BE8(c); frame_out_tails444(c); return; }
    c->r[6] = (uint32_t)S8(c->r[5] + 196) + 1;
    *B(c->r[5] + 196) = (uint8_t)c->r[6];
    c->r[5] = k;
    c->r[6] = 1;
    c->r[31] = b_hit; f_08861A38(c);
    frame_out_tails444(c);
}

/* (obj, fighter): unless the obj's +78 is set, the fighter placed on it (x +18, y +22) and 0x08861A38
 * (fighter, 0x6C + the obj's +77, 1) (0x20 frame). */
static void place_and_hit_6c_at(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[6] = ARG(1);
    c->r[7] = (uint32_t)S8(ARG(0) + 78);
    c->r[5] = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[6];
    if (c->r[7] == 0) {
        c->r[6] = (uint32_t)S16(c->r[5] + 18); *H(ARG(0) + 18) = (uint16_t)c->r[6];
        c->r[6] = (uint32_t)S16(c->r[5] + 22); *H(ARG(0) + 22) = (uint16_t)c->r[6];
        c->r[5] = (uint32_t)S8(c->r[5] + 77);
        c->r[6] = 1;
        c->r[5] = (c->r[5] + 0x6C) & 0xFFFF;
        c->r[31] = back; f_08861A38(c);
    }
    frame_out_tails444(c);
}

/* (obj): one step of its flight (x only while +96 is set); whether +100 is now below zero. */
static void obj_fly_step_x(Cpu *c) {
    c->r[5] = *W(ARG(0) + 96);
    if (c->r[5] != 0) {
        c->r[6] = *W(ARG(0) + 16);
        c->r[7] = *W(ARG(0) + 104);
        c->r[6] += c->r[5];
        *W(ARG(0) + 16) = c->r[6];
        c->r[5] += c->r[7];
        *W(ARG(0) + 96) = c->r[5];
    }
    c->r[5] = *W(ARG(0) + 20);
    c->r[6] = *W(ARG(0) + 100);
    c->r[7] = *W(ARG(0) + 108);
    c->r[5] += c->r[6];
    *W(ARG(0) + 20) = c->r[5];
    c->r[2] = c->r[6] + c->r[7];
    *W(ARG(0) + 100) = c->r[2];
    c->r[2] = (int32_t)c->r[2] < 0;
}

/* (fighter): step 4 on its floor (y +20 from +132), +73 and +235 cleared, 0x0887C614, then 0x0886163C
 * (fighter, 0x11) (0x20 frame). */
SFA_FUNC(088EFEF0, land_step_4_then_163c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = 4;
    *B(c->r[16] + 7) = 4;
    ARG(0) <<= 16;
    *W(c->r[16] + 20) = ARG(0);
    *B(c->r[16] + 73) = 0;
    *B(c->r[16] + 235) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0887C614(c);
    ARG(0) = c->r[16]; c->r[5] = 0x11; f_0886163C(c);
    frame_s0_out_tails444(c);
}

SFA_FUNC(08927DE4, up_count_254_19) { up_count_254_235_then(c, 0x19, 0x08927E24u); }

/* (fighter): step 4, 0x0886CA2C (fighter, 3), +240 = 100, +824 and +82 cleared, then 0x088616EC (fighter, 0) (0x20 frame). */
SFA_FUNC(0894679C, step_4_240_100) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 4;
    *B(c->r[16] + 7) = 4;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 3;
    f_0886CA2C(c);
    ARG(0) = 0x64;
    *H(c->r[16] + 240) = 0x64;
    *W(c->r[16] + 824) = 0;
    *H(c->r[16] + 82) = 0;
    ARG(0) = c->r[16]; c->r[5] = 0; f_088616EC(c);
    frame_s0_out_tails444(c);
}

SFA_FUNC(08991D78, hit_6c_by_75_a) { hit_or_61be8(c, 1, 75, 0x6C, 0x08991DC0u, 0x08991D9Cu); }

SFA_FUNC(08997EFC, hit_6c_by_75_b) { hit_or_61be8(c, 1, 75, 0x6C, 0x08997F44u, 0x08997F20u); }

SFA_FUNC(08991DF4, place_and_hit_6c) { place_and_hit_6c_at(c, 0x08991E34u); }

/* (fighter): 0x08861848; then when +77 is set: 0x0886DEC8 when its bit 7 is, else +77 cleared and +7
 * one up (0x20 frame). */
SFA_FUNC(08992098, f61848_then_by_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    int clear = ARG(0) == 0;
    ARG(0) &= 0x80;
    if (!clear) {
        if (ARG(0) == 0) {
            ARG(0) = *B(c->r[16] + 7);
            *B(c->r[16] + 77) = 0;
            ARG(0) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
        } else {
            ARG(0) = c->r[16]; f_0886DEC8(c);
        }
    }
    frame_s0_out_tails444(c);
}

/* (fighter): 0x08861848 and 0x0886DDCC; then when bit 7 of its +77 is set, +7 one up and 0x0886B144
 * (fighter, 0x4A) (0x20 frame). */
SFA_FUNC(0899216C, two_then_b144_4a) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = c->r[16]; f_0886DDCC(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77) & 0x80;
    if (ARG(0) != 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x4A;
        f_0886B144(c);
    }
    frame_s0_out_tails444(c);
}

SFA_FUNC(08992668, obj_fly_step_b) { obj_fly_step_x(c); }

SFA_FUNC(08997F78, place_and_hit_6c_b) { place_and_hit_6c_at(c, 0x08997FB8u); }

/* (fighter): when its +77 is set, +7 one up, +100 cleared and +108 = -0x8000; then 0x08861848 and
 * 0x0886DDCC (0x20 frame). */
SFA_FUNC(089A82C0, if_77_up_drop_then_two) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 0xFFFF8000u;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 100) = 0;
        *W(c->r[16] + 108) = 0xFFFF8000u;
    }
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails444(c);
}



void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_08864740(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887D144(Cpu *c);
void f_0887FD2C(Cpu *c);
void f_08961448(Cpu *c);

static void frame_out_tails445(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails445(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; y (+20) its floor (+132) when its +77 is set; then 0x08864740 when bit 7 of
 * its +75 is set (0x20 frame). Two copies. */
static void f61848_floor_then_4740(Cpu *c, uint32_t b0, uint32_t b1) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b0; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132) << 16;
        *W(c->r[16] + 20) = ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = b1; f_08864740(c); }
    frame_s0_out_tails445(c);
}

/* (fighter): when its +77 is set, +7 one up, +237 = -1 and 0x0887FD2C (fighter, -15, 0x62); then
 * 0x08861848 (0x20 frame). */
SFA_FUNC(08928084, if_77_up_fd2c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 0xFFFFFFFFu;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 237) = 0xFF;
        ARG(0) = c->r[16]; c->r[5] = 0xFFFFFFF1u; c->r[6] = 0x62;
        f_0887FD2C(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails445(c);
}

/* (fighter): when +75 is below zero, its count at +0x52 (a byte) one down and 0x0886469C once it is
 * below zero; otherwise 0x08861848 (0x20 frame). */
SFA_FUNC(0895F86C, count_52_by_75_then_469c) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int ahead = (int32_t)ARG(1) >= 0;
    ARG(1) = ARG(0) + 0x52;
    if (!ahead) {
        ARG(2) = (uint32_t)S8(ARG(1)) - 1;
        ARG(3) = ARG(2) << 24;
        *B(ARG(1)) = (uint8_t)ARG(2);
        ARG(1) = (uint32_t)((int32_t)ARG(3) >> 24);
        if ((int32_t)ARG(1) < 0) { f_0886469C(c); frame_out_tails445(c); return; }
    }
    f_08861848(c);
    frame_out_tails445(c);
}

/* (fighter): +7 one up and 0x088616EC (fighter, 0x4E) when 0x08961448 answers below zero, else
 * 0x08861848; then 0x0886DDCC (0x20 frame). */
SFA_FUNC(0895F934, f1448_up_4e_then_ddcc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08961448(c);
    if ((int32_t)c->r[2] < 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x4E;
        f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; f_08861848(c);
    }
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails445(c);
}

/* (fighter): step 11, thrown back (speeds -0xC000, 0x80000, 0, -0x6000), +591 cleared, then
 * 0x088616EC (fighter, 9 + +194) (0x20 frame). */
SFA_FUNC(0895FBA8, step_11_thrown) {
    c->r[29] -= 0x20;
    ARG(1) = 0xB;
    *B(ARG(0) + 7) = 0xB;
    ARG(1) = 0xFFFF4000u;
    *W(ARG(0) + 96) = 0xFFFF4000u;
    *W(ARG(0) + 104) = 0;
    *W(ARG(0) + 100) = 0x80000;
    ARG(1) = (uint32_t)S8(ARG(0) + 194);
    ARG(2) = 0xFFFFA000u;
    *W(ARG(0) + 108) = 0xFFFFA000u;
    ARG(1) += 9;
    *B(ARG(0) + 591) = 0;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) &= 0xFFFF;
    f_088616EC(c);
    frame_out_tails445(c);
}

SFA_FUNC(08992820, f61848_floor_4740_a) { f61848_floor_then_4740(c, 0x08992834u, 0x08992864u); }

/* (fighter): +7 one up, +262 = 1, +696 cleared, 0x0886CA2C (fighter, 6), 0x08837098, then 0x088616EC
 * (fighter, 0x2D) (0x20 frame). */
SFA_FUNC(08996C78, up_ca2c_6_2d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 696) = 0;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 6;
    f_0886CA2C(c);
    ARG(0) = c->r[16]; f_08837098(c);
    ARG(0) = c->r[16]; c->r[5] = 0x2D; f_088616EC(c);
    frame_s0_out_tails445(c);
}

/* As 0x0896A284 (landing with 0x0887C614 when 0x08862004 says so). */
SFA_FUNC(089A6C68, land_two_if_62004_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *H(c->r[16] + 20) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; f_0887C614(c);
        ARG(0) = c->r[16]; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out_tails445(c);
}

/* (fighter): when its +76 is set, +7 one up, +237 = -1 and 0x0887FD2C (fighter, -28, 0x7F); then
 * 0x08861848 (0x20 frame). */
SFA_FUNC(089A7340, if_76_up_fd2c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 0xFFFFFFFFu;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 237) = 0xFF;
        ARG(0) = c->r[16]; c->r[5] = 0xFFFFFFE4u; c->r[6] = 0x7F;
        f_0887FD2C(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails445(c);
}

/* (fighter): +7 one up, 0x0887D144, 0x0886CA2C (fighter, -0x30), 0x08837098, +235, +696, +552, +194
 * cleared, then 0x088616EC (fighter, 0x2A) (0x20 frame). */
SFA_FUNC(08928024, up_ca2c_m30_2a) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7) + 1u;
    *W(c->r[29] + 20) = c->r[31];
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    f_0887D144(c);
    ARG(0) = c->r[16]; c->r[5] = 0xFFFFFFD0u; f_0886CA2C(c);
    ARG(0) = c->r[16]; f_08837098(c);
    *B(c->r[16] + 235) = 0;
    *B(c->r[16] + 696) = 0;
    *B(c->r[16] + 552) = 0;
    *B(c->r[16] + 194) = 0;
    ARG(0) = c->r[16]; c->r[5] = 0x2A; f_088616EC(c);
    frame_s0_out_tails445(c);
}

/* (fighter): when 0x08862004 says so, step 6 on its floor (y +20 from +132), +73 cleared and
 * 0x088616EC (fighter, 0x1E); else 0x08861848 (0x20 frame). */
SFA_FUNC(089471DC, land_step_6_if_62004) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = 6;
        *B(c->r[16] + 7) = 6;
        ARG(0) <<= 16;
        *W(c->r[16] + 20) = ARG(0);
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x1E; f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out_tails445(c);
}

/* (fighter): +7 one up, +696 and +123 cleared, +836 and +840 cleared, +0x53 = +194 + 1, then
 * 0x088616EC (fighter, 0x3C + 4 x +194) (0x20 frame). */
SFA_FUNC(0895F31C, up_reset_16ec_by_kind) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7);
    *B(ARG(0) + 696) = 0;
    ARG(1) += 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    *B(ARG(0) + 123) = 0;
    ARG(1) = (uint32_t)S8(ARG(0) + 194);
    *W(ARG(0) + 836) = 0;
    *W(ARG(0) + 840) = 0;
    ARG(1) += 1;
    ARG(2) = ARG(0) + 0x52;
    *B(ARG(2) + 1) = (uint8_t)ARG(1);
    ARG(1) = ((uint32_t)S8(ARG(0) + 194) << 2) + 0x3C;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) &= 0xFFFF;
    f_088616EC(c);
    frame_out_tails445(c);
}



void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_0886AE04(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886D468(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887CD7C(Cpu *c);
void f_0887D144(Cpu *c);
void f_0887FD2C(Cpu *c);

static void frame_s0_out_tails446(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; unless its +77 is set, +7 one up, y (+22) 8 above its floor (+132), +20
 * cleared and 0x0886B144 (fighter, 0x4C) (0x20 frame). */
static void f61848_unless_77_b144_4c_at(Cpu *c, uint32_t b0, uint32_t b1) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b0; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] - 8;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x4C; c->r[31] = b1; f_0886B144(c);
    }
    frame_s0_out_tails446(c);
}

/* (fighter): +7 one up, landed (y +22 its floor +132, +20, +235 and +73 cleared), 0x0887C614, then
 * 0x0886163C (fighter, 0x11) (0x20 frame). Two copies. */
static void up_land_c614_163c_at(Cpu *c, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    ARG(0) = 0;
    *B(c->r[16] + 235) = 0;
    *B(c->r[16] + 73) = 0;
    *H(c->r[16] + 20) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b1; f_0887C614(c);
    ARG(0) = c->r[16]; c->r[5] = 0x11; c->r[31] = b2; f_0886163C(c);
    frame_s0_out_tails446(c);
}

/* (fighter): when 0x0886AE04 (fighter, k) says so, +7 = 2 and 0x088616EC (fighter, kB); else +7 one
 * up and 0x088616EC (fighter, kA) (0x20 frame). */
static void ae04_step_2_or_up_at(Cpu *c, uint32_t k, uint32_t kA, uint32_t kB, uint32_t b1, uint32_t bA, uint32_t bB) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = k; c->r[31] = b1; f_0886AE04(c);
    int yes = c->r[2] != 0;
    ARG(0) = 2;
    if (yes) {
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16]; c->r[5] = kB; c->r[31] = bB; f_088616EC(c);
    } else {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = kA; c->r[31] = bA; f_088616EC(c);
    }
    frame_s0_out_tails446(c);
}

/* (fighter): when its flag byte is set, +7 = 2, +237 = 1 when +81 is set (else -1) and 0x0887FD2C
 * (fighter, a, b); then 0x08861848 (0x20 frame). */
static void flag_fd2c_by_81_at(Cpu *c, int flag, uint32_t a, uint32_t b, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + flag);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = 2;
        *B(c->r[16] + 7) = 2;
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = c->r[5] != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = a;
        c->r[6] = b;
        c->r[31] = b1; f_0887FD2C(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b2; f_08861848(c);
    frame_s0_out_tails446(c);
}

/* (fighter): +696, +78 and +123 cleared, +7 one up, +543 = 2, 0x0887D144, 0x0886D468, 0x088370D8,
 * then 0x088616EC (fighter, 0x61) (0x20 frame). Two copies. */
static void up_543_2_four_calls_61_at(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3, uint32_t b4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 696) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 78) = 0;
    ARG(0) = 2;
    *B(c->r[16] + 123) = 0;
    *B(c->r[16] + 543) = 2;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b1; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = b3; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[5] = 0x61; c->r[31] = b4; f_088616EC(c);
    frame_s0_out_tails446(c);
}

/* (fighter): 0x08861848; when bit 7 of its +77 is set, +77 cleared, +7 one up and 0x0886B144 (fighter,
 * 0x4D); else 0x0886DDCC (0x20 frame). Two copies. */
static void f61848_by_77_neg_b144_4d_at(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77) & 0x80;
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[5] = 0x4D; c->r[31] = b2; f_0886B144(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = b3; f_0886DDCC(c);
    }
    frame_s0_out_tails446(c);
}

SFA_FUNC(089927C8, f61848_unless_77_b144_4c) { f61848_unless_77_b144_4c_at(c, 0x089927DCu, 0x08992810u); }

/* (fighter): +7 one up, +543 = 2, +696 cleared, +656 = 0x22, 0x0886D468, 0x088370D8, then 0x088616EC
 * (fighter, 0x30) (0x20 frame). */
SFA_FUNC(08997FF8, up_543_2_656_22) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = 2;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 543) = 2;
    ARG(0) = 0x22;
    *B(c->r[16] + 696) = 0;
    *B(c->r[16] + 656) = 0x22;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[5] = 0x30; f_088616EC(c);
    frame_s0_out_tails446(c);
}

SFA_FUNC(088F3F48, up_land_c614_163c) { up_land_c614_163c_at(c, 0x088F3F88u, 0x088F3F94u); }

SFA_FUNC(088F8A9C, up_land_c614_163c_b) { up_land_c614_163c_at(c, 0x088F8ADCu, 0x088F8AE8u); }

SFA_FUNC(08928540, ae04_88_step_2_or_up) { ae04_step_2_or_up_at(c, 0x88, 0x1E, 0x33, 0x08928558u, 0x08928578u, 0x08928590u); }

SFA_FUNC(0892B734, if_76_fd2c_by_81) { flag_fd2c_by_81_at(c, 76, 0x1E, 0x57, 0x0892B778u, 0x0892B780u); }

/* (fighter): 0x08862004; when it says so, step 6, it lands (y +20 its floor +132, +235 and +73
 * cleared) and 0x088616EC (fighter, 6); else 0x08861848 (0x20 frame). */
SFA_FUNC(08946DB8, f2004_land_step_6) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    if (c->r[2] == 0) {
        ARG(0) = c->r[16]; f_08861848(c);
    } else {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = 6;
        *B(c->r[16] + 7) = 6;
        ARG(0) <<= 16;
        *W(c->r[16] + 20) = ARG(0);
        *B(c->r[16] + 235) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[5] = 6; f_088616EC(c);
    }
    frame_s0_out_tails446(c);
}

/* (fighter): 0x08861848; unless its +77 is set, +7 one up, and its speeds +96 and +104 turned round
 * when it faces left (+11 clear) (0x20 frame). */
SFA_FUNC(0895F10C, f61848_up_turn_speeds) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        if (c->r[5] == 0) {
            ARG(0) = *W(c->r[16] + 96);
            c->r[5] = *W(c->r[16] + 104);
            ARG(0) = 0 - ARG(0);
            *W(c->r[16] + 96) = ARG(0);
            ARG(0) = 0 - c->r[5];
            *W(c->r[16] + 104) = ARG(0);
        }
    }
    frame_s0_out_tails446(c);
}

/* (fighter): 0x08861848; y (+22) moved by +76 once (+76 cleared); +7 one up when its +77 is set (0x20
 * frame). */
SFA_FUNC(0895F5EC, f61848_y_by_76_up_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) != 0) {
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        *B(c->r[16] + 76) = 0;
        ARG(0) = c->r[5] + ARG(0);
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    }
    frame_s0_out_tails446(c);
}

SFA_FUNC(08990AD0, up_543_2_four_calls_61) { up_543_2_four_calls_61_at(c, 0x08990B08u, 0x08990B10u, 0x08990B18u, 0x08990B24u); }

SFA_FUNC(08997028, up_543_2_four_calls_61_b) { up_543_2_four_calls_61_at(c, 0x08997060u, 0x08997068u, 0x08997070u, 0x0899707Cu); }

SFA_FUNC(0899299C, f61848_by_77_neg_b144_4d) { f61848_by_77_neg_b144_4d_at(c, 0x089929B0u, 0x089929DCu, 0x089929ECu); }

/* (fighter): when 0x0886A6D4 (fighter, 0x46) says so, step 5, 0x0887CD7C and 0x0886DDCC; else +7 one
 * up and 0x088616EC (fighter, 1) (0x20 frame). */
SFA_FUNC(089A73F0, a6d4_46_step_5_or_up) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0x46; f_0886A6D4(c);
    int yes = c->r[2] != 0;
    ARG(0) = 5;
    if (yes) {
        *B(c->r[16] + 7) = 5;
        ARG(0) = c->r[16]; f_0887CD7C(c);
        ARG(0) = c->r[16]; f_0886DDCC(c);
    } else {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 1; f_088616EC(c);
    }
    frame_s0_out_tails446(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886AE04(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0887C614(Cpu *c);
void f_08929118(Cpu *c);

static void frame_out_tails447(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails447(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the handler for its +7 from table A (table B when its +192 is 2), called (0x20 frame).
 * Three copies. */
static void step_7_by_192_at(Cpu *c, uint32_t tA, uint32_t tB, uint32_t bA, uint32_t bB) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 192);
    c->r[5] = *B(ARG(0) + 7);
    c->r[7] = 2;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] <<= 2;
    if (c->r[6] == 2) { c->r[6] = tB; c->r[31] = bB; }
    else { c->r[6] = tA; c->r[31] = bA; }
    c->r[5] = *W(c->r[5] + c->r[6]);
    rt_call_indirect(c, c->r[5]);
    frame_out_tails447(c);
}

/* (fighter): 0x08862004; when it says so, +7 one up, it lands (y +22 its floor +132; +20 and +73
 * cleared) and 0x088616EC (fighter, k); else 0x08861848 (0x20 frame). Three copies. */
static void f2004_up_land_16ec_at(Cpu *c, uint32_t k, uint32_t b1, uint32_t b_else, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f_08862004(c);
    if (c->r[2] == 0) {
        ARG(0) = c->r[16]; c->r[31] = b_else; f_08861848(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        ARG(0) = c->r[16]; c->r[5] = k; c->r[31] = b2; f_088616EC(c);
    }
    frame_s0_out_tails447(c);
}

/* (fighter): 0x08929118; when it answers no, +7 one up, it lands (y +22 its floor +132; +73, +20
 * cleared), 0x0887C614 and 0x088616EC (fighter, 0x12); else 0x08861848 (0x20 frame). */
SFA_FUNC(08927D04, f9118_no_land_16ec_12) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08929118(c);
    if (c->r[2] != 0) {
        ARG(0) = c->r[16]; f_08861848(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 20) = 0;
        ARG(0) = c->r[16]; f_0887C614(c);
        ARG(0) = c->r[16]; c->r[5] = 0x12; f_088616EC(c);
    }
    frame_s0_out_tails447(c);
}

/* (fighter): 0x08861848; unless its +76 is set, step 3, +237 cleared and +573 the byte at 0x08A6BB1C
 * for its +194 (or for 3 when its +81 is set) (0x20 frame). */
SFA_FUNC(0892B790, f61848_step_3_573_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    int set = ARG(0) != 0;
    ARG(0) = 3;
    if (!set) {
        *B(c->r[16] + 7) = 3;
        *B(c->r[16] + 237) = 0;
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = 3;
        if (c->r[5] == 0) ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 0x08A6BB1Cu;
        ARG(0) += c->r[5];
        ARG(0) = (uint32_t)S8(ARG(0));
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
    }
    frame_s0_out_tails447(c);
}

SFA_FUNC(08991EC4, step_7_by_192_6874) { step_7_by_192_at(c, 0x08A96874u, 0x08A968A8u, 0x08991F1Cu, 0x08991EF8u); }

SFA_FUNC(089A7894, f2004_up_land_16ec_18) { f2004_up_land_16ec_at(c, 0x18, 0x089A78A8u, 0x089A78E8u, 0x089A78D8u); }

SFA_FUNC(089A843C, f2004_up_land_16ec_7_b) { f2004_up_land_16ec_at(c, 7, 0x089A8450u, 0x089A8490u, 0x089A8480u); }

/* (fighter): 0x08861848; unless its +76 is set, +7 one up, +237 cleared and +573 the half-word at
 * 0x08A9E868 for its +194 (0x20 frame). */
SFA_FUNC(089A7394, f61848_up_573_by_194_e868) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] + c->r[5];
        c->r[5] = 0x08A9E868u;
        *B(c->r[16] + 237) = 0;
        ARG(0) += c->r[5];
        ARG(0) = (uint32_t)S16(ARG(0));
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
    }
    frame_s0_out_tails447(c);
}

/* (fighter): when 0x0886AE04 (fighter, 0x3A) says so, +7 = 2, 0x088616EC (fighter, 0x20) and
 * 0x0886DDCC; else +7 one up and 0x088616EC (fighter, 0x1F) (0x20 frame). */
SFA_FUNC(089A8214, ae04_3a_step_2_ddcc_or_up) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0x3A; f_0886AE04(c);
    int yes = c->r[2] != 0;
    ARG(0) = 2;
    if (yes) {
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16]; c->r[5] = 0x20; f_088616EC(c);
        ARG(0) = c->r[16]; f_0886DDCC(c);
    } else {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x1F; f_088616EC(c);
    }
    frame_s0_out_tails447(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_08961448(Cpu *c);

static void frame_out_tails448(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails448(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08961448; once y (+22) is not past its floor (+132), step 4, it lands there (+20, +73
 * and +262 cleared) and 0x088616EC (fighter, 0x2C); else 0x08861848 (0x20 frame). */
SFA_FUNC(0895F1E4, f1448_land_step_4_2c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08961448(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    int past = c->r[5] != 0;
    c->r[5] = 4;
    if (past) {
        ARG(0) = c->r[16]; f_08861848(c);
    } else {
        *B(c->r[16] + 7) = 4;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        *B(c->r[16] + 73) = 0;
        *B(c->r[16] + 262) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x2C; f_088616EC(c);
    }
    frame_s0_out_tails448(c);
}

/* (fighter): y (+22) to its floor (+132) unless past it (+20 cleared), step 3, its speeds set (+96
 * -0x8000, +104 0, +100 0x80000, +108 -0x8000), then 0x088616EC (fighter, 9 + +194) (0x20 frame). */
SFA_FUNC(0895F288, land_step_3_jump_16ec_9) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S16(ARG(0) + 132);
    ARG(2) = (uint32_t)S16(ARG(0) + 22);
    *W(c->r[29] + 16) = c->r[31];
    ARG(2) = (int32_t)ARG(1) < (int32_t)ARG(2);
    if (ARG(2) == 0) {
        *H(ARG(0) + 22) = (uint16_t)ARG(1);
        *H(ARG(0) + 20) = 0;
    }
    ARG(1) = 3;
    ARG(2) = 0xFFFF8000u;
    *B(ARG(0) + 7) = 3;
    *W(ARG(0) + 96) = 0xFFFF8000u;
    ARG(1) = (uint32_t)S8(ARG(0) + 194);
    *W(ARG(0) + 104) = 0;
    ARG(3) = 0x80000;
    *W(ARG(0) + 100) = 0x80000;
    ARG(1) += 9;
    *W(ARG(0) + 108) = 0xFFFF8000u;
    ARG(1) &= 0xFFFF;
    f_088616EC(c);
    frame_out_tails448(c);
}

/* (fighter): 0x08862004; when it says so, +7 one up, it lands (y +20 its floor +132; +73, +262, +282
 * cleared) and 0x088616EC (fighter, 0x57); else 0x08861848 (0x20 frame). */
SFA_FUNC(08996F8C, f2004_up_land_16ec_57) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    if (c->r[2] == 0) {
        ARG(0) = c->r[16]; f_08861848(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] << 16;
        *W(c->r[16] + 20) = ARG(0);
        *B(c->r[16] + 73) = 0;
        *B(c->r[16] + 262) = 0;
        *B(c->r[16] + 282) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x57; f_088616EC(c);
    }
    frame_s0_out_tails448(c);
}



void f_08861848(Cpu *c);
void f_08864740(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886DEC8(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_08880034(Cpu *c);

static void frame_out_tails449(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails449(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): when its +76 is set, +7 one up, +237 = 1 when +81 is set (else -1) and fn (fighter, a, b);
 * then 0x08861848 (0x20 frame). Two copies. */
static void if_76_up_237_call_at(Cpu *c, void (*fn)(Cpu *), uint32_t a, uint32_t b, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = a;
        c->r[6] = b; c->r[31] = b1; fn(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b2; f_08861848(c);
    frame_s0_out_tails449(c);
}

/* (fighter): +197 = -1; unless its partner (+600) is at steps 1, 0, 8, it lands (+573, +579, +73
 * cleared, y +20 its floor +132) and 0x08864740 (0x20 frame). Two copies. */
static void land_unless_partner_1_0_8_at(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 600);
    c->r[6] = 0xFFFFFFFFu;
    *B(ARG(0) + 197) = 0xFF;
    c->r[6] = *B(c->r[5] + 4);
    c->r[7] = 1;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == 1) {
        c->r[6] = *B(c->r[5] + 5);
        if (c->r[6] == 0) {
            c->r[5] = *B(c->r[5] + 6);
            c->r[6] = 8;
            if (c->r[5] == 8) { frame_out_tails449(c); return; }
        }
    }
    c->r[5] = (uint32_t)S16(ARG(0) + 132);
    *B(ARG(0) + 573) = 0;
    *B(ARG(0) + 579) = 0;
    *B(ARG(0) + 73) = 0;
    c->r[5] <<= 16;
    *W(ARG(0) + 20) = c->r[5];
    c->r[31] = back; f_08864740(c);
    frame_out_tails449(c);
}

/* (fighter): 0x08861848; when its +77 is set, +7 one up, its speeds set (+96 -0x10000, +100 0x40000,
 * +104 0, +108 -0x7000) and 0x0886DDCC; else 0x0886DEC8 (0x20 frame). */
static void f61848_if_77_jump_ddcc_or_dec8_at(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = b2; f_0886DEC8(c); frame_s0_out_tails449(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 0xFFFF0000u;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[16] + 96) = 0xFFFF0000u;
    ARG(0) = 0x40000;
    *W(c->r[16] + 100) = 0x40000;
    ARG(0) = 0xFFFF9000u;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 108) = 0xFFFF9000u;
    ARG(0) = c->r[16]; c->r[31] = b3; f_0886DDCC(c);
    frame_s0_out_tails449(c);
}

/* (fighter): +7 one up, the round's +35 = 0x30, 0x0886B68C (fighter, 0x52), 0x0886DDCC, then 0x0886E3CC
 * (fighter, 9, 5) and (its owner +92, 9, 5) (0x20 frame). */
static void up_round_35_b68c_52_two_e3cc_at(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3, uint32_t b4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 0x092E0000u;
    c->r[5] = 0x30;
    ARG(0) = 0x092E1228u;
    *B(ARG(0) + 35) = 0x30;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0x52; c->r[31] = b1; f_0886B68C(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f_0886DDCC(c);
    ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 5; c->r[31] = b3; f_0886E3CC(c);
    ARG(0) = *W(c->r[16] + 92); c->r[5] = 9; c->r[6] = 5; c->r[31] = b4; f_0886E3CC(c);
    frame_s0_out_tails449(c);
}

/* v0 from the round's +56: 1 for 1..3, 0 for 4 on or below zero; at zero, how many of the fighter
 * records at 0x092E3EA0 and 0x092E4338 have +338 = 10. */
static void count_by_round_56_at(Cpu *c) {
    ARG(0) = (uint32_t)S16(0x092E1228u + 56);
    c->r[2] = 0;
    if ((int32_t)ARG(0) > 0) {
        ARG(0) = (int32_t)ARG(0) < 4;
        if (ARG(0) != 0) c->r[2] = 1;
        return;
    }
    if ((int32_t)ARG(0) < 0) return;
    c->r[5] = 0x092E3EA0u;
    c->r[5] = (uint32_t)S8(c->r[5] + 338);
    ARG(0) = 0xA;
    if (c->r[5] == 0xA) c->r[2] = 1;
    c->r[5] = 0x092E4338u;
    c->r[5] = (uint32_t)S8(c->r[5] + 338);
    if (c->r[5] == 0xA) c->r[2] += 1;
}

SFA_FUNC(08927970, if_76_up_0034_47) { if_76_up_237_call_at(c, f_08880034, 0x10, 0x47, 0x089279C0u, 0x089279C8u); }

SFA_FUNC(08990FC4, land_unless_partner_1_0_8) { land_unless_partner_1_0_8_at(c, 0x08991020u); }

SFA_FUNC(0899751C, land_unless_partner_1_0_8_b) { land_unless_partner_1_0_8_at(c, 0x08997578u); }

SFA_FUNC(08992200, f61848_if_77_jump_ddcc_or_dec8) { f61848_if_77_jump_ddcc_or_dec8_at(c, 0x08992214u, 0x08992228u, 0x0899225Cu); }

SFA_FUNC(089922F0, up_round_35_b68c_52_two_e3cc) { up_round_35_b68c_52_two_e3cc_at(c, 0x08992328u, 0x08992330u, 0x08992340u, 0x08992350u); }

SFA_FUNC(08992D68, count_by_round_56) { count_by_round_56_at(c); }



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886E294(Cpu *c);

static void frame_s0_out_tails450(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): when bit 7 of its +75 is set, +7 one up, +820 one up, +237 cleared, +573 = 16, 0x0886E294
 * and 0x088616EC (fighter, 0x2B); else 0x08861848 (0x20 frame). */
SFA_FUNC(089280D8, by_75_up_820_e294_16ec_2b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails450(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = *W(c->r[16] + 820);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] + 1;
    *W(c->r[16] + 820) = ARG(0);
    ARG(0) = 0x10;
    *B(c->r[16] + 237) = 0;
    *B(c->r[16] + 573) = 0x10;
    ARG(0) = c->r[16]; f_0886E294(c);
    ARG(0) = c->r[16]; c->r[5] = 0x2B; f_088616EC(c);
    frame_s0_out_tails450(c);
}


void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0887C614(Cpu *c);
void f_08961448(Cpu *c);
void f_08993064(Cpu *c);

static void frame_out_tails451(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails451(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): step 5, +78 = -1, +96 = 0x10000 (-0x10000 facing right), +104 = 0, +100 = 0xA0000, +108 =
 * -0x8000, then 0x088616EC (fighter, 9 + +194) (0x20 frame). Two copies. */
static void step_5_jump_a0000_at(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = 5;
    *B(ARG(0) + 7) = 5;
    c->r[5] = *B(ARG(0) + 11);
    c->r[6] = 0xFFFFFFFFu;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 78) = 0xFF;
    c->r[5] = c->r[5] != 0 ? 0xFFFF0000u : 0x10000u;
    *W(ARG(0) + 96) = c->r[5];
    *W(ARG(0) + 104) = 0;
    c->r[5] = 0xA0000;
    c->r[6] = (uint32_t)S8(ARG(0) + 194);
    *W(ARG(0) + 100) = 0xA0000;
    c->r[7] = 0xFFFF8000u;
    c->r[5] = c->r[6] + 9;
    *W(ARG(0) + 108) = 0xFFFF8000u;
    c->r[5] &= 0xFFFF;
    c->r[31] = back; f_088616EC(c);
    frame_out_tails451(c);
}

/* (fighter): 0x08861848 unless its +77 is set; then, when fn says so and y (+22) is not past its floor
 * (+132), +7 one up, it lands (y +20 the floor, +73 cleared) and 0x0887C614 (0x20 frame). Two copies. */
static void land_after_check_at(Cpu *c, void (*fn)(Cpu *), uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = b1; f_08861848(c); }
    ARG(0) = c->r[16]; c->r[31] = b2; fn(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] == 0) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) <<= 16;
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            *W(c->r[16] + 20) = ARG(0);
            *B(c->r[16] + 73) = 0;
            ARG(0) = c->r[16]; c->r[31] = b3; f_0887C614(c);
        }
    }
    frame_s0_out_tails451(c);
}

/* (fighter): +74 = 1 and 0x08861848 when its +77 is set; then 0x08961448, and 0x0886469C when that
 * answers below zero and y (+22) is not past its floor (+132), else 0x08861848 (0x20 frame). */
SFA_FUNC(0895FB34, if_77_74_then_1448_469c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = 1;
        *B(c->r[16] + 74) = 1;
        ARG(0) = c->r[16]; f_08861848(c);
    }
    ARG(0) = c->r[16]; f_08961448(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (ARG(0) == 0) { ARG(0) = c->r[16]; f_0886469C(c); frame_s0_out_tails451(c); return; }
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails451(c);
}

SFA_FUNC(08991B2C, step_5_jump_a0000) { step_5_jump_a0000_at(c, 0x08991B88u); }

SFA_FUNC(08997CB0, step_5_jump_a0000_b) { step_5_jump_a0000_at(c, 0x08997D0Cu); }

SFA_FUNC(089929FC, land_after_3064) { land_after_check_at(c, f_08993064, 0x08992A1Cu, 0x08992A24u, 0x08992A60u); }



void f_088370D8(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886D468(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0887D144(Cpu *c);
void f_0887FD2C(Cpu *c);

static void frame_s0_out_tails452(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the handler a table holds for its +7, called; then +824 cleared when it
 * is set, the fighter is falling (+100 below zero) and y (+22) is less than 16 above its floor (+132)
 * (0x20 frame). Two copies. */
static void step_7_then_clear_824_at(Cpu *c, uint32_t table, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = table;
    ARG(0) = (ARG(0) << 2) + c->r[5];
    c->r[5] = *W(ARG(0));
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = back; rt_call_indirect(c, c->r[5]);
    ARG(0) = *W(c->r[16] + 824);
    if (ARG(0) != 0) {
        ARG(0) = *W(c->r[16] + 100);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 22);
            c->r[5] = (uint32_t)S16(c->r[16] + 132);
            ARG(0) = (int32_t)(ARG(0) - c->r[5]) < 16;
            if (ARG(0) != 0) *W(c->r[16] + 824) = 0;
        }
    }
    frame_s0_out_tails452(c);
}

/* (fighter): +7 one up, +696 = 1, +543 = 2, +123, +78, +196..+199 cleared, 0x0887D144, 0x0886D468,
 * 0x088370D8, then 0x088616EC (fighter, 0x67) (0x20 frame). Two copies. */
static void up_543_three_calls_16ec_67_at(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3, uint32_t b4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 2;
    *B(c->r[16] + 696) = 1;
    *B(c->r[16] + 543) = 2;
    *B(c->r[16] + 123) = 0;
    *B(c->r[16] + 78) = 0;
    for (int k = 199; k >= 196; k--) *B(c->r[16] + k) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b1; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = b3; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[5] = 0x67; c->r[31] = b4; f_088616EC(c);
    frame_s0_out_tails452(c);
}

/* (fighter): 0x08861848; then when bit 7 of its +77 is set, +7 one up, +82 = 0x31, +237 = 1 when +81 is
 * set (else -1) and 0x0887FD2C (fighter, -2, 0x1E) (0x20 frame). Two copies. */
static void f61848_by_77_neg_fd2c_1e_at(Cpu *c, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 0x31;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[16] + 81);
        *H(c->r[16] + 82) = 0x31;
        ARG(0) = ARG(0) != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0xFFFFFFFEu;
        c->r[6] = 0x1E; c->r[31] = b2; f_0887FD2C(c);
    }
    frame_s0_out_tails452(c);
}

/* (fighter): 0x08861848; then unless its +76 is set, +237 cleared, +7 one up and +573 the byte at
 * 0x08A6A520 for 3 (when +81 is set) or for its +194 (0x20 frame). */
SFA_FUNC(089279D8, f61848_unless_76_573_by_a520) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 237) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = 3;
        if (c->r[5] == 0) ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 0x08A6A520u;
        ARG(0) += c->r[5];
        ARG(0) = (uint32_t)S8(ARG(0));
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
    }
    frame_s0_out_tails452(c);
}

SFA_FUNC(088EFC34, step_7_then_clear_824_near_floor) { step_7_then_clear_824_at(c, 0x08A43AF4u, 0x088EFC64u); }

/* (fighter): 0x08861848; then unless its +77 is set, +7 one up, in the air (+73 = 1) and its speeds set
 * (+96 0x40000, +104 -0x800, +100 0x88000, +108 -0x5800); then 0x0886DDCC (0x20 frame). */
SFA_FUNC(0895F8C4, f61848_unless_77_jump_ddcc) {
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
        ARG(0) = 0x40000;
        *W(c->r[16] + 96) = 0x40000;
        c->r[5] = 0xFFFFF800u;
        ARG(0) = 0x90000;
        *W(c->r[16] + 104) = 0xFFFFF800u;
        ARG(0) = 0x88000;
        c->r[5] = 0xFFFFA800u;
        *W(c->r[16] + 100) = 0x88000;
        *W(c->r[16] + 108) = 0xFFFFA800u;
    }
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails452(c);
}

SFA_FUNC(089917B0, up_543_three_calls_16ec_67) { up_543_three_calls_16ec_67_at(c, 0x089917FCu, 0x08991804u, 0x0899180Cu, 0x08991818u); }

SFA_FUNC(08997934, up_543_three_calls_16ec_67_b) { up_543_three_calls_16ec_67_at(c, 0x08997980u, 0x08997988u, 0x08997990u, 0x0899799Cu); }

SFA_FUNC(08991828, f61848_by_77_neg_fd2c_1e) { f61848_by_77_neg_fd2c_1e_at(c, 0x0899183Cu, 0x08991888u); }

SFA_FUNC(089979AC, f61848_by_77_neg_fd2c_1e_b) { f61848_by_77_neg_fd2c_1e_at(c, 0x089979C0u, 0x08997A0Cu); }

/* (fighter): the handler for its +7 called, from the table at 0x08A9E8F8 when its +192 is 2, else from
 * the one at 0x08A9E8E0 and then 0x0886DDCC (0x20 frame). */
SFA_FUNC(089A7F04, step_7_by_192_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 192);
    ARG(0) = *B(c->r[16] + 7);
    c->r[6] = 2;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) <<= 2;
    if (c->r[5] == 2) {
        c->r[5] = 0x08A9E8F8u;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        ARG(0) = c->r[16]; rt_call_indirect(c, c->r[5]);
    } else {
        c->r[5] = 0x08A9E8E0u;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        ARG(0) = c->r[16]; rt_call_indirect(c, c->r[5]);
        ARG(0) = c->r[16]; f_0886DDCC(c);
    }
    frame_s0_out_tails452(c);
}



static void frame_s0_out_tails453(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the handler the table at 0x08A454E0 holds for its +7, called; then +821 cleared when it is
 * set, the fighter is falling (+100 below zero) and y (+22) is less than 32 above its floor (+132)
 * (0x20 frame). */
SFA_FUNC(088F3C3C, step_7_then_clear_821_near_floor) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 0x08A454E0u;
    ARG(0) = (ARG(0) << 2) + c->r[5];
    c->r[5] = *W(ARG(0));
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; rt_call_indirect(c, c->r[5]);
    ARG(0) = c->r[16] + 0x334;
    c->r[5] = (uint32_t)S8(ARG(0) + 1);
    if (c->r[5] != 0) {
        c->r[5] = *W(c->r[16] + 100);
        if ((int32_t)c->r[5] < 0) {
            c->r[5] = (uint32_t)S16(c->r[16] + 22);
            c->r[6] = (uint32_t)S16(c->r[16] + 132);
            c->r[5] = (int32_t)(c->r[5] - c->r[6]) < 32;
            if (c->r[5] != 0) *B(ARG(0) + 1) = 0;
        }
    }
    frame_s0_out_tails453(c);
}



void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08861A38(Cpu *c);
void f_08861BE8(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_08961448(Cpu *c);

static void frame_out_tails454(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails454(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): at step 0, +7 = 1, +262 = 1, +254 one down unless its +80 is set, +696 cleared and
 * 0x088616EC (fighter, k); later 0x0886469C when bit 7 of its +75 is set, else 0x08861848 (0x20
 * frame). Two copies. */
static void start_262_254_16ec_or_by_75_at(Cpu *c, uint32_t k, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    int later = c->r[5] != 0;
    c->r[5] += 1;
    if (later) {
        c->r[5] = (uint32_t)S8(ARG(0) + 75);
        if ((int32_t)c->r[5] < 0) { c->r[31] = b[1]; f_0886469C(c); }
        else { c->r[31] = b[2]; f_08861848(c); }
        frame_out_tails454(c);
        return;
    }
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[6] = 1;
    c->r[5] = (uint32_t)S8(ARG(0) + 80);
    *B(ARG(0) + 262) = 1;
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)c->r[5];
    }
    *B(ARG(0) + 696) = 0;
    c->r[5] = k; c->r[31] = b[0]; f_088616EC(c);
    frame_out_tails454(c);
}

/* (rec, fighter): 0x08861BE8 (fighter); then when its +76 is set and 0x08862004 says so, the rec's +196
 * one up, it lands (y +20 its floor +132, +73 cleared) and 0x08861A38 (fighter, 0x5D, 1) (s0, s1 kept,
 * 0x20 frame). Two copies. */
static void f1be8_if_76_land_1a38_5d_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[16] = c->r[5];
    c->r[17] = ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_08861BE8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = b[1]; f_08862004(c);
        if (c->r[2] != 0) {
            ARG(0) = (uint32_t)S8(c->r[17] + 196) + 1;
            c->r[5] = 0x5D;
            *B(c->r[17] + 196) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            *B(c->r[16] + 73) = 0;
            ARG(0) <<= 16;
            *W(c->r[16] + 20) = ARG(0);
            ARG(0) = c->r[16];
            c->r[6] = 1; c->r[31] = b[2]; f_08861A38(c);
        }
    }
    tail_s0_s1(c);
}

/* (fighter): 0x08961448; when it answers below zero and y (+22) is not past its floor (+132), y set
 * to it, +7 one up, +73 cleared, +82 = 16 and 0x0886163C (fighter, 0x11); else 0x08861848 (0x20
 * frame). */
SFA_FUNC(0895F7F0, f1448_land_82_163c_11) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08961448(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] == 0) {
            c->r[5] = *B(c->r[16] + 7);
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            ARG(0) = c->r[5] + 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *B(c->r[16] + 73) = 0;
            ARG(0) = 0x10;
            c->r[5] = c->r[16] + 0x52;
            *B(c->r[5]) = 0x10;
            ARG(0) = c->r[16]; c->r[5] = 0x11; f_0886163C(c);
            frame_s0_out_tails454(c);
            return;
        }
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails454(c);
}

SFA_FUNC(089912C8, f1be8_if_76_land_1a38_5d) {
    static const uint32_t b[3] = { 0x089912E8u, 0x089912FCu, 0x08991330u };
    f1be8_if_76_land_1a38_5d_at(c, b);
}

SFA_FUNC(08997820, f1be8_if_76_land_1a38_5d_b) {
    static const uint32_t b[3] = { 0x08997840u, 0x08997854u, 0x08997888u };
    f1be8_if_76_land_1a38_5d_at(c, b);
}

SFA_FUNC(08998194, start_262_254_16ec_4d_or_by_75) {
    static const uint32_t b[3] = { 0x089981D4u, 0x089981F4u, 0x08998208u };
    start_262_254_16ec_or_by_75_at(c, 0x4D, b);
}

/* (fighter): when its +77 is set, +7 one up, the byte at 0x092E124B = 0x30, 0x0886B68C (fighter, 0x51),
 * 0x0886E3CC (fighter, 9, 5) and (its owner (+92), 9, 5); then 0x08861848 and 0x0886DDCC (0x20
 * frame). */
SFA_FUNC(089920EC, if_77_b68c_51_two_e3cc_ddcc) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 0x30;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x092E1228u;
        *B(ARG(0) + 35) = 0x30;
        ARG(0) = c->r[16]; c->r[5] = 0x51; f_0886B68C(c);
        ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 5; f_0886E3CC(c);
        ARG(0) = *W(c->r[16] + 92); c->r[5] = 9; c->r[6] = 5; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails454(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0887FD2C(Cpu *c);
void f_08961448(Cpu *c);
void f_08993064(Cpu *c);

static void frame_out_tails455(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails455(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; then its count at the byte +82 one down; once below zero, step 9, +237 and
 * +573 cleared, +671 = 1, facing (+11) from +697, y (+22) 0x20 more and 0x088616EC (fighter, 0x4F)
 * (0x20 frame). */
SFA_FUNC(0895F574, f61848_count_82b_16ec_4f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = c->r[16] + 0x52;
    c->r[5] = (uint32_t)S8(ARG(0)) - 1;
    c->r[6] = c->r[5] << 24;
    *B(ARG(0)) = (uint8_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
    int run = (int32_t)ARG(0) >= 0;
    ARG(0) = 9;
    if (!run) {
        *B(c->r[16] + 7) = 9;
        *B(c->r[16] + 237) = 0;
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        ARG(0) = 1;
        c->r[6] = (uint32_t)S16(c->r[16] + 22);
        *B(c->r[16] + 671) = 1;
        *B(c->r[16] + 573) = 0;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        ARG(0) = c->r[6] + 0x20;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[16]; c->r[5] = 0x4F; f_088616EC(c);
    }
    frame_s0_out_tails455(c);
}

/* (fighter): 0x08961448; once y (+22) is not past its floor (+132), it lands there (+20, +73, +77
 * cleared), +7 one up and 0x08861848; otherwise 0x08861848 unless its +77 is set; then 0x0886DDCC (0x20
 * frame). */
SFA_FUNC(0895F990, f1448_land_or_77_ddcc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08961448(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08861848(c); }
        ARG(0) = c->r[16]; f_0886DDCC(c);
        frame_s0_out_tails455(c);
        return;
    }
    c->r[5] = *B(c->r[16] + 7);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[5] + 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *H(c->r[16] + 20) = 0;
    *B(c->r[16] + 73) = 0;
    *B(c->r[16] + 77) = 0;
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails455(c);
}

/* (fighter): +543 = 2; when bit 7 of its +77 is set, +7 one up, +82 = 0x31, +237 = 1 when +81 is set
 * (else -1) and 0x0887FD2C (fighter, 11, 0x58); then 0x08861848 (0x20 frame). */
SFA_FUNC(08990B34, by_77_neg_82_fd2c_58) {
    c->r[29] -= 0x20;
    c->r[5] = 2;
    c->r[6] = (uint32_t)S8(ARG(0) + 77);
    *B(ARG(0) + 543) = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[6] < 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 0x31;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[16] + 81);
        *H(c->r[16] + 82) = 0x31;
        ARG(0) = ARG(0) != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0xB;
        c->r[6] = 0x58; f_0887FD2C(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails455(c);
}

/* (fighter): at step 0, +7 and +262 = 1, +254 one down unless its +80 is set, +696 cleared and
 * 0x088616EC (fighter, 0x4D); later 0x0886469C when bit 7 of its +75 is set, else 0x08861848 (0x20
 * frame). */
SFA_FUNC(08991E40, start_262_254_16ec_4d_or_by_75_b) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    int later = ARG(1) != 0;
    ARG(1) += 1;
    if (later) {
        ARG(1) = (uint32_t)S8(ARG(0) + 75) & 0x80;
        if (ARG(1) != 0) { f_0886469C(c); }
        else { f_08861848(c); }
        frame_out_tails455(c);
        return;
    }
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(2) = 1;
    ARG(1) = (uint32_t)S8(ARG(0) + 80);
    *B(ARG(0) + 262) = 1;
    if (ARG(1) == 0) {
        ARG(1) = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)ARG(1);
    }
    *B(ARG(0) + 696) = 0;
    ARG(1) = 0x4D; f_088616EC(c);
    frame_out_tails455(c);
}

/* (fighter): 0x08861848 unless its +77 is 2; then 0x08993064, and when it says so and y (+22) is not
 * past its floor (+132), +7 one up, y +20 the floor, +74 = 1 and 0x08861848; then 0x0886DDCC (0x20
 * frame). */
SFA_FUNC(0899226C, unless_77_2_then_3064_land_ddcc) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 2) { ARG(0) = c->r[16]; f_08861848(c); }
    ARG(0) = c->r[16]; f_08993064(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] == 0) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) <<= 16;
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 1;
            *W(c->r[16] + 20) = ARG(0);
            *B(c->r[16] + 74) = 1;
            ARG(0) = c->r[16]; f_08861848(c);
        }
    }
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails455(c);
}



void f_08861848(Cpu *c);
void f_0886B144(Cpu *c);
void f_0887FD2C(Cpu *c);
void f_08993064(Cpu *c);

static void frame_s0_out_tails456(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails456(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): unless its +77 is set, +74 = 1 and 0x08861848; then fn, and when it says so and y (+22)
 * is not past its floor (+132), +7 one up, y +20 the floor, +74 = 1 and 0x08861848 (0x20 frame). Two
 * copies. */
static void unless_77_74_fn_land_at(Cpu *c, void (*fn)(Cpu *), const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = 1;
        *B(c->r[16] + 74) = 1;
        ARG(0) = c->r[16]; c->r[31] = b[0]; f_08861848(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b[1]; fn(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] == 0) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) <<= 16;
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 1;
            *W(c->r[16] + 20) = ARG(0);
            *B(c->r[16] + 74) = 1;
            ARG(0) = c->r[16]; c->r[31] = b[2]; f_08861848(c);
        }
    }
    frame_s0_out_tails456(c);
}

SFA_FUNC(089923EC, unless_77_74_3064_land) {
    static const uint32_t b[3] = { 0x08992414u, 0x0899241Cu, 0x0899245Cu };
    unless_77_74_fn_land_at(c, f_08993064, b);
}

/* (fighter): +543 = 2; when bit 7 of its +77 is set, +7 one up, +82 = 0x31, +237 = 1 when +81 is set
 * (else -1) and 0x0887FD2C (fighter, 11, 0x58); then 0x08861848 (0x20 frame). (A copy of
 * 0x08990B34.) */
SFA_FUNC(0899708C, by_77_neg_82_fd2c_58_b) {
    c->r[29] -= 0x20;
    c->r[5] = 2;
    c->r[6] = (uint32_t)S8(ARG(0) + 77);
    *B(ARG(0) + 543) = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[6] < 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 0x31;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[16] + 81);
        *H(c->r[16] + 82) = 0x31;
        ARG(0) = ARG(0) != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0xB;
        c->r[6] = 0x58; f_0887FD2C(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails456(c);
}

/* (fighter): when its +77 is 1, step 5, 0x0886B144 (fighter, 0x3A), in the air (+73 = 1) and its
 * speeds set (+100 0x60000, +108 -0x8800, +96 0x20000 its way); then 0x08861848 (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(08947160, if_77_1_b144_3a_leap) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 1) {
        ARG(0) = 5;
        *B(c->r[16] + 7) = 5;
        ARG(0) = c->r[16]; c->r[5] = 0x3A; f_0886B144(c);
        *B(c->r[16] + 73) = 1;
        ARG(0) = 0x60000;
        *W(c->r[16] + 100) = 0x60000;
        ARG(0) = 0xFFFF7800u;
        c->r[5] = *B(c->r[16] + 11);
        *W(c->r[16] + 108) = 0xFFFF7800u;
        c->r[17] = 0x20000;
        if (c->r[5] == 0) c->r[17] = 0xFFFE0000u;
        *W(c->r[16] + 96) = c->r[17];
    }
    ARG(0) = c->r[16]; f_08861848(c);
    tail_s0_s1_tails456(c);
}



void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0887FD2C(Cpu *c);

static void frame_s0_out_tails457(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails457(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): the handler a table holds for its +7, called; then, while its +197 is clear, the one a
 * second table holds for its +196, called with (fighter, its +600 as it was) (s0, s1 kept, 0x20
 * frame). Two copies. */
static void step_7_then_196_by_197_at(Cpu *c, uint32_t t7, uint32_t t196, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = t7;
    ARG(0) <<= 2;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 600);
    ARG(0) += c->r[5];
    c->r[5] = *W(ARG(0));
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b1; rt_call_indirect(c, c->r[5]);
    ARG(0) = (uint32_t)S8(c->r[16] + 197);
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 196);
        c->r[5] = t196;
        ARG(0) = (ARG(0) << 2) + c->r[5];
        c->r[6] = *W(ARG(0));
        ARG(0) = c->r[16]; c->r[5] = c->r[17]; c->r[31] = b2; rt_call_indirect(c, c->r[6]);
    }
    tail_s0_s1_tails457(c);
}

/* (fighter): 0x08861848; then when bit 7 of its +77 is set, +7 one up, +237 = 1 when +81 is set (else
 * -1), 0x0887FD2C (fighter, 9, 0x4C), the byte +82 = 0x38 and 0x088616EC (fighter, 0x5B) (0x20
 * frame). */
SFA_FUNC(0895F4F4, f61848_by_77_neg_fd2c_16ec_5b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 9;
        c->r[6] = 0x4C; f_0887FD2C(c);
        ARG(0) = 0x38;
        c->r[5] = c->r[16] + 0x52;
        *B(c->r[5]) = 0x38;
        ARG(0) = c->r[16]; c->r[5] = 0x5B; f_088616EC(c);
    }
    frame_s0_out_tails457(c);
}

SFA_FUNC(08991734, step_7_then_196_by_197) { step_7_then_196_by_197_at(c, 0x08A96808u, 0x08A96828u, 0x0899176Cu, 0x0899179Cu); }

SFA_FUNC(089978B8, step_7_then_196_by_197_b) { step_7_then_196_by_197_at(c, 0x08A989F4u, 0x08A98A14u, 0x089978F0u, 0x08997920u); }

/* (fighter): +262 and +7 = 1, 0x0886CA2C (fighter, 4), 0x08837098, its speeds set (+100 -0x30000, +108
 * -0x800, +104 0, +96 0xB0000 its way), +123 cleared and 0x088616EC (fighter, 0x10) (0x20 frame). */
SFA_FUNC(089A6A5C, start_ca2c_7098_dash_16ec_10) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 7) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 4; f_0886CA2C(c);
    ARG(0) = c->r[16]; f_08837098(c);
    ARG(0) = 0xFFFD0000u;
    c->r[5] = 0xFFFFF800u;
    *W(c->r[16] + 100) = 0xFFFD0000u;
    *W(c->r[16] + 108) = 0xFFFFF800u;
    ARG(0) = *B(c->r[16] + 11);
    *W(c->r[16] + 104) = 0;
    ARG(0) = ARG(0) != 0 ? 0xB0000u : 0xFFF50000u;
    *W(c->r[16] + 96) = ARG(0);
    *B(c->r[16] + 123) = 0;
    ARG(0) = c->r[16]; c->r[5] = 0x10; f_088616EC(c);
    frame_s0_out_tails457(c);
}



void f_08861848(Cpu *c);

static void frame_s0_out_tails458(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +543 = 2, 0x08861848; then unless bit 7 of its +77 is set, +7 one up, +82 = 0x5A, +237
 * cleared and +573 = 3 when its +81 is set, else the byte for its +194 at 0x08A98A70 (0x20 frame). */
SFA_FUNC(089980CC, f61848_82_5a_573_by_8a70) {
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
        c->r[5] = 0x5A;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 82) = 0x5A;
        ARG(0) = (uint32_t)S8(c->r[16] + 81);
        *B(c->r[16] + 237) = 0;
        if (ARG(0) != 0) { ARG(0) = 3; *B(c->r[16] + 573) = 3; }
        else {
            ARG(0) = (uint32_t)S8(c->r[16] + 194);
            c->r[5] = 0x08A98A70u;
            ARG(0) += c->r[5];
            ARG(0) = (uint32_t)S8(ARG(0));
            *B(c->r[16] + 573) = (uint8_t)ARG(0);
        }
    }
    frame_s0_out_tails458(c);
}



void f_088370D8(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886D468(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0887D144(Cpu *c);

static void frame_out_tails459(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails459(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; then when bit 7 of its +77 is set, +77 cleared, +7 one up, its speeds set
 * (+96 0x13000, +100 0x80000, +104 0, +108 -0xB000), 0x0886DDCC and 0x0886B144 (fighter, 0x4B); else
 * 0x0886DDCC (s0 kept, 0x20 frame). Two copies. */
static void f1848_by_77_hop_ddcc_b144_4b_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b[0]; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77) & 0x80;
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = b[3]; f_0886DDCC(c); frame_s0_out_tails459(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 77) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[16] + 96) = 0x13000;
    *W(c->r[16] + 100) = 0x80000;
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0xFFFF5000u;
    *W(c->r[16] + 108) = 0xFFFF5000u;
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886DDCC(c);
    ARG(0) = c->r[16]; c->r[5] = 0x4B; c->r[31] = b[2]; f_0886B144(c);
    frame_s0_out_tails459(c);
}

/* (fighter): 0x08862004; once y (+22) is more than 0xB8 above its floor (+132), +7 one up, +543 = 2, y
 * set to the floor + 0x84, 0x0887D144, 0x0886D468, 0x088370D8 and 0x088616EC (fighter, 0x3D + 4 *
 * +194); before that 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0895F460, f2004_high_d144_16ec_3d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) += 0xB8;
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] == 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails459(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    c->r[6] = 2;
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    ARG(0) -= 0x34;
    *B(c->r[16] + 543) = 2;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[16]; f_0887D144(c);
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = ((c->r[5] << 2) + 0x3D) & 0xFFFF; f_088616EC(c);
    frame_s0_out_tails459(c);
}

SFA_FUNC(08992360, f1848_by_77_hop_ddcc_b144_4b_a) {
    static const uint32_t b[4] = { 0x08992374u, 0x089923C0u, 0x089923CCu, 0x089923DCu };
    f1848_by_77_hop_ddcc_b144_4b_at(c, b);
}

/* (fighter): once +96 is below zero, +104 and +96 cleared and +7 one up; until then y (+20) by +100,
 * +100 by +108, x (+16) by +96 its way (+11) and +96 by +104; then 0x08861848 (0x20 frame). */
SFA_FUNC(08927C80, drift_until_96_1848) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 96);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) >= 0) {
        ARG(2) = *W(ARG(0) + 20);
        ARG(3) = *W(ARG(0) + 100);
        c->r[8] = *W(ARG(0) + 108);
        ARG(2) += ARG(3);
        *W(ARG(0) + 20) = ARG(2);
        ARG(2) = ARG(3) + c->r[8];
        ARG(3) = *B(ARG(0) + 11);
        *W(ARG(0) + 100) = ARG(2);
        ARG(2) = *W(ARG(0) + 16);
        ARG(2) = ARG(3) != 0 ? ARG(2) + ARG(1) : ARG(2) - ARG(1);
        *W(ARG(0) + 16) = ARG(2);
        ARG(2) = *W(ARG(0) + 104);
        ARG(1) += ARG(2);
        *W(ARG(0) + 96) = ARG(1);
    } else {
        ARG(1) = *B(ARG(0) + 7);
        *W(ARG(0) + 104) = 0;
        ARG(1) += 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        *W(ARG(0) + 96) = 0;
    }
    f_08861848(c);
    frame_out_tails459(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887C408(Cpu *c);

static void frame_s0_out_tails460(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails460(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): its step byte at +off one up, the byte at 0x092E124B = 0x16, +83 = 0x10, +698 = 1,
 * 0x0886B68C (fighter, kind), 0x0886E3CC (e1, e2) for the fighter and its owner (+92) and 0x0886DDCC
 * (s0, s1 kept, 0x20 frame). Two copies. */
static void hit_b68c_e3cc_both_at(Cpu *c, uint32_t off, uint32_t kind, uint32_t e1, uint32_t e2,
                                  const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = off == 196 ? (uint32_t)S8(c->r[16] + off) : *B(c->r[16] + off);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 92);
    ARG(0) += 1;
    *B(c->r[16] + off) = (uint8_t)ARG(0);
    c->r[5] = 0x092E1228u;
    ARG(0) = 0x16;
    *B(c->r[5] + 35) = 0x16;
    ARG(0) = 0x10;
    c->r[5] = c->r[16] + 0x52;
    *B(c->r[5] + 1) = 0x10;
    ARG(0) = 1;
    *B(c->r[16] + 698) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = kind; c->r[31] = b[0]; f_0886B68C(c);
    ARG(0) = c->r[16]; c->r[5] = e1; c->r[6] = e2; c->r[31] = b[1]; f_0886E3CC(c);
    ARG(0) = c->r[17]; c->r[5] = e1; c->r[6] = e2; c->r[31] = b[2]; f_0886E3CC(c);
    ARG(0) = c->r[16]; c->r[31] = b[3]; f_0886DDCC(c);
    tail_s0_s1_tails460(c);
}

SFA_FUNC(0895FA14, hit_b68c_8e_e3cc_a_18) {
    static const uint32_t b[4] = { 0x0895FA68u, 0x0895FA78u, 0x0895FA88u, 0x0895FA90u };
    hit_b68c_e3cc_both_at(c, 7, 0x8E, 0xA, 0x18, b);
}

/* (fighter): 0x08862004; when it says so, step 4, it lands (y +20 its floor +132, +73 cleared),
 * 0x0886B68C (fighter, 0x3B), 0x0886E3CC (8, 0x10) for the fighter and its owner (+92), 0x0887C408
 * (fighter, +337, the half at 0x08A749FE) and 0x088616EC (fighter, 0x1D); otherwise 0x08861848 (s0 kept,
 * 0x20 frame). */
SFA_FUNC(089470C0, f2004_land_b68c_e3cc_c408_16ec_1d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails460(c); return; }
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = 4;
    *B(c->r[16] + 7) = 4;
    ARG(0) <<= 16;
    *W(c->r[16] + 20) = ARG(0);
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16]; c->r[5] = 0x3B; f_0886B68C(c);
    ARG(0) = c->r[16]; c->r[5] = 8; c->r[6] = 0x10; f_0886E3CC(c);
    ARG(0) = *W(c->r[16] + 92); c->r[5] = 8; c->r[6] = 0x10; f_0886E3CC(c);
    ARG(0) = 0x08A749E4u;
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    c->r[6] = *H(ARG(0) + 26);
    ARG(0) = c->r[16]; f_0887C408(c);
    ARG(0) = c->r[16]; c->r[5] = 0x1D; f_088616EC(c);
    frame_s0_out_tails460(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c);

static void frame_s0_out_tails461(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08862004; when it says so, +7 one up, it lands (y +22 its floor +132, +20 and +73
 * cleared), the byte at 0x092E124B = 0x1E, 0x0886B68C (fighter, 0x3B), 0x088616EC (fighter, 0x21) and
 * 0x0886E3CC (9, 8) for its owner (+92) and itself; then 0x08861848 and 0x0886DDCC (s0 kept, 0x20
 * frame). */
SFA_FUNC(089A8310, f2004_land_b68c_16ec_21_e3cc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        c->r[5] = 0x092E1228u;
        ARG(0) = 0x1E;
        *B(c->r[5] + 35) = 0x1E;
        ARG(0) = c->r[16]; c->r[5] = 0x3B; f_0886B68C(c);
        ARG(0) = c->r[16]; c->r[5] = 0x21; f_088616EC(c);
        ARG(0) = *W(c->r[16] + 92); c->r[5] = 9; c->r[6] = 8; f_0886E3CC(c);
        ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 8; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails461(c);
}

/* (fighter): its count at +83 one down; at zero +7 one up, its owner's (+92) +698 = 1 and +127 cleared,
 * 0x0886B144 (fighter, 0x8D) and its speeds set (+96 -0x20000, +104 0, +100 0x50000, +108 -0x3C00);
 * otherwise 0x0886DDCC (s0 kept, 0x20 frame). */
SFA_FUNC(0895FAA4, count_83_b144_8d_leap_or_ddcc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = c->r[16] + 0x52;
    ARG(0) = *W(c->r[16] + 92);
    c->r[6] = (uint32_t)S8(c->r[5] + 1) - 1;
    c->r[7] = c->r[6] << 24;
    *B(c->r[5] + 1) = (uint8_t)c->r[6];
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 24);
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] != 0) { ARG(0) = c->r[16]; f_0886DDCC(c); frame_s0_out_tails461(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    c->r[6] = 1;
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *B(ARG(0) + 698) = 1;
    *B(ARG(0) + 127) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0x8D; f_0886B144(c);
    ARG(0) = 0xFFFE0000u;
    *W(c->r[16] + 96) = 0xFFFE0000u;
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0x50000;
    c->r[5] = 0xFFFFC400u;
    *W(c->r[16] + 100) = 0x50000;
    *W(c->r[16] + 108) = 0xFFFFC400u;
    frame_s0_out_tails461(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886AE04(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887C408(Cpu *c);
void f_0887E560(Cpu *c);

static void frame_s0_out_tails462(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with its +77 at 2, +77 cleared, the byte at 0x092E124B = 0x3C, 0x0887E560, 0x0886E3CC (8,
 * 0x10) for it and its owner (+92), 0x08861848 and 0x0886B68C (fighter, 0x6C); at 1, step 2 and
 * 0x0886B144 (fighter, 0x46); otherwise (and after that) 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(08946664, by_77_e560_e3cc_b68c_or_b144_46) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 2;
    *W(c->r[29] + 20) = c->r[31];
    int two = ARG(0) == c->r[5];
    c->r[5] = 1;
    if (two) {
        c->r[5] = 0x092E1228u;
        *B(c->r[16] + 77) = 0;
        ARG(0) = 0x3C;
        *B(c->r[5] + 35) = 0x3C;
        ARG(0) = c->r[16]; f_0887E560(c);
        ARG(0) = c->r[16]; c->r[5] = 8; c->r[6] = 0x10; f_0886E3CC(c);
        ARG(0) = *W(c->r[16] + 92); c->r[5] = 8; c->r[6] = 0x10; f_0886E3CC(c);
        ARG(0) = c->r[16]; f_08861848(c);
        ARG(0) = c->r[16]; c->r[5] = 0x6C; f_0886B68C(c);
        frame_s0_out_tails462(c);
        return;
    }
    int one = ARG(0) == c->r[5];
    ARG(0) = 2;
    if (one) {
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16];
        c->r[5] = 0x46; f_0886B144(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails462(c);
}

/* (fighter): step 4, 0x0886CA2C (fighter, 3), +104 cleared, +100 = 0x20000, +108 = -0x4000, +96 =
 * 0x28000 its way (+11; -0x28000 when set), cleared when (with +373 clear) bit +11 of +752 is set, then
 * 0x088616EC (fighter, 0x39) (s0 kept, 0x20 frame). */
SFA_FUNC(08946CEC, ca2c_3_hop_by_752_16ec_39) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 4;
    *B(c->r[16] + 7) = 4;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 3; f_0886CA2C(c);
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0x20000;
    *W(c->r[16] + 100) = 0x20000;
    c->r[5] = 0xFFFFC000u;
    ARG(0) = *B(c->r[16] + 11);
    *W(c->r[16] + 108) = 0xFFFFC000u;
    c->r[5] = ARG(0) != 0 ? 0xFFFD8000u : 0x28000u;
    c->r[6] = (uint32_t)S8(c->r[16] + 373);
    if (c->r[6] == 0) {
        c->r[6] = *H(c->r[16] + 752);
        c->r[7] = 1;
        ARG(0) = c->r[7] << (ARG(0) & 31);
        ARG(0) = c->r[6] & ARG(0);
        if (ARG(0) != 0) c->r[5] = 0;
    }
    *W(c->r[16] + 96) = c->r[5];
    ARG(0) = c->r[16];
    c->r[5] = 0x39; f_088616EC(c);
    frame_s0_out_tails462(c);
}

/* (fighter): 0x0886CA2C (fighter, 1); when 0x0886AE04 (fighter, 0x3A) says so, step 2, 0x0886CA2C
 * (fighter, 3), +104 and +96 cleared, +100 = 0x10000, +108 = -0x6000, 0x0887C408 (fighter, +337, the
 * half at 0x08A749FA) and 0x088616EC (fighter, 0x1C); else step 1 and 0x088616EC (fighter, 0x3D) (s0
 * kept, 0x20 frame). */
SFA_FUNC(08946F94, ca2c_ae04_3a_hop_c408_16ec_1c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[5] = 0x3A; f_0886AE04(c);
    int no = c->r[2] == 0;
    ARG(0) = 1;
    if (no) {
        *B(c->r[16] + 7) = 1;
        ARG(0) = c->r[16];
        c->r[5] = 0x3D; f_088616EC(c);
        frame_s0_out_tails462(c);
        return;
    }
    ARG(0) = 2;
    *B(c->r[16] + 7) = 2;
    ARG(0) = c->r[16];
    c->r[5] = 3; f_0886CA2C(c);
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 96) = 0;
    ARG(0) = 0x10000;
    c->r[5] = 0xFFFFA000u;
    *W(c->r[16] + 100) = 0x10000;
    *W(c->r[16] + 108) = 0xFFFFA000u;
    ARG(0) = 0x08A749E4u;
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    c->r[6] = *H(ARG(0) + 22);
    ARG(0) = c->r[16]; f_0887C408(c);
    ARG(0) = c->r[16]; c->r[5] = 0x1C; f_088616EC(c);
    frame_s0_out_tails462(c);
}



void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886CA2C(Cpu *c);

static void frame_out_tails463(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails463(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +7 one up, in the air (+73 = 1), +262 = 1, +123 cleared, +96 and +104 the pair of words for
 * its +194 at 0x08A85BF8, +100 = -0x40000, +108 = -0x8000, 0x0886CA2C (fighter, 6), 0x08837098 and
 * 0x088616EC (fighter, 0x29 + +194) (s0 kept, 0x20 frame). */
SFA_FUNC(0895F070, dive_by_194_ca2c_6_16ec_29) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[6] = 1;
    ARG(0) = c->r[5] << 3;
    *B(c->r[16] + 73) = 1;
    c->r[5] = 0x08A85BF8u;
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 123) = 0;
    ARG(0) += c->r[5];
    c->r[5] = *W(ARG(0));
    *W(c->r[16] + 96) = c->r[5];
    ARG(0) = *W(ARG(0) + 4);
    c->r[6] = 0xFFFC0000u;
    *W(c->r[16] + 104) = ARG(0);
    c->r[5] = 0xFFFF8000u;
    *W(c->r[16] + 100) = 0xFFFC0000u;
    *W(c->r[16] + 108) = 0xFFFF8000u;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 6; f_0886CA2C(c);
    ARG(0) = c->r[16]; f_08837098(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x29) & 0xFFFF; f_088616EC(c);
    frame_s0_out_tails463(c);
}

/* (obj): its count at +96 one down; once it runs below zero +196 cleared and +6 one up; while its link
 * (+600) +112 is below zero +6 one up; when the link is at steps 1, 4 with its +197 set, the link's +196
 * its +196, the link's step 4 (+6) and +6 one up; then 0x08861848 (0x20 frame). */
SFA_FUNC(08992BF0, count_96_hand_196_to_link) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 600);
    ARG(2) = *W(ARG(0) + 96);
    *W(c->r[29] + 16) = c->r[31];
    ARG(2) -= 1;
    *W(ARG(0) + 96) = ARG(2);
    if ((int32_t)ARG(2) < 0) {
        ARG(1) = *B(ARG(0) + 6);
        *B(ARG(0) + 196) = 0;
        ARG(1) += 1;
        *B(ARG(0) + 6) = (uint8_t)ARG(1);
    } else {
        ARG(2) = (uint32_t)S16(ARG(1) + 112);
        if ((int32_t)ARG(2) < 0) {
            ARG(1) = *B(ARG(0) + 6) + 1u;
            *B(ARG(0) + 6) = (uint8_t)ARG(1);
        } else {
            ARG(2) = *B(ARG(1) + 4);
            ARG(3) = 1;
            if (ARG(2) == ARG(3)) {
                ARG(2) = *B(ARG(1) + 5);
                ARG(3) = 4;
                if (ARG(2) == ARG(3)) {
                    ARG(2) = (uint32_t)S8(ARG(1) + 197);
                    if (ARG(2) != 0) {
                        ARG(2) = (uint32_t)S8(ARG(0) + 196);
                        ARG(3) = 4;
                        *B(ARG(1) + 196) = (uint8_t)ARG(2);
                        *B(ARG(1) + 6) = 4;
                        ARG(1) = *B(ARG(0) + 6) + 1u;
                        *B(ARG(0) + 6) = (uint8_t)ARG(1);
                    }
                }
            }
        }
    }
    f_08861848(c);
    frame_out_tails463(c);
}



void f_08821368(Cpu *c);
void f_08861848(Cpu *c);

static void tail_s0_s1_tails464(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): step 4 (+6; 3 when it has a link +600), +82 = 0x3C, +197 = -1, +96 = 0x258, +196 the byte at
 * 0x08A968EC (+0x10 with a link) for +692 less one (for 0x08821368 & 0xF when +692 is clear) and
 * 0x08861848 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08992B54, step_4_196_by_692_68ec) {
    c->r[29] -= 0x20;
    c->r[5] = 4;
    c->r[6] = 0x3C;
    *B(ARG(0) + 6) = 4;
    c->r[5] = 0xFFFFFFFFu;
    *H(ARG(0) + 82) = 0x3C;
    *B(ARG(0) + 197) = 0xFF;
    c->r[6] = 0x258;
    c->r[5] = *W(ARG(0) + 600);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0;
    *W(ARG(0) + 96) = 0x258;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = 3;
        *B(c->r[16] + 6) = 3;
        c->r[17] = 0x10;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 692) - 1;
    int set = (int32_t)ARG(0) >= 0;
    c->r[5] = 0x08A90000u;
    if (!set) {
        f_08821368(c);
        ARG(0) = c->r[2] & 0xF;
        c->r[5] = 0x08A90000u;
    }
    ARG(0) = c->r[17] + ARG(0);
    c->r[5] += 0x68EC;
    ARG(0) += c->r[5];
    c->r[5] = (uint32_t)S8(ARG(0));
    ARG(0) = c->r[16];
    *B(c->r[16] + 196) = (uint8_t)c->r[5]; f_08861848(c);
    tail_s0_s1_tails464(c);
}



void f_08821330(Cpu *c);
void f_08821368(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);

static void frame_s0_out_tails465(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails465(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): +6 = 3, +82 = 0x3C, +692 = +692 less one (or, when that is below zero, the byte for
 * 0x08821368 & 0xF at 0x08A76378; 0 when its opponent's (+92) +338 is 0x19) and 0x0886163C (fighter,
 * the byte for that at 0x08A763B8) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0894731C, step_3_by_692_6378_163c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 3;
    c->r[5] = (uint32_t)S8(c->r[16] + 692);
    *B(c->r[16] + 6) = 3;
    ARG(0) = c->r[5] - 1;
    ARG(0) <<= 24;
    *W(c->r[29] + 20) = c->r[17];
    c->r[6] = 0x3C;
    c->r[17] = *W(c->r[16] + 92);
    ARG(0) = (uint32_t)((int32_t)ARG(0) >> 24);
    *W(c->r[29] + 24) = c->r[31];
    *H(c->r[16] + 82) = 0x3C;
    if ((int32_t)ARG(0) < 0) {
        f_08821368(c);
        c->r[5] = 0x08A76378u;
        ARG(0) = (c->r[2] & 0xF) + c->r[5];
        ARG(0) = (uint32_t)S8(ARG(0));
    }
    c->r[5] = (uint32_t)S8(c->r[17] + 338);
    c->r[6] = 0x19;
    if (c->r[5] == c->r[6]) ARG(0) = 0;
    c->r[5] = 0x08A763B8u;
    *B(c->r[16] + 692) = (uint8_t)ARG(0);
    ARG(0) += c->r[5];
    c->r[5] = (uint32_t)S8(ARG(0));
    ARG(0) = c->r[16];
    c->r[5] = (uint32_t)((int32_t)(c->r[5] << 24) >> 24) & 0xFFFF;
    f_0886163C(c);
    tail_s0_s1_tails465(c);
}

/* (fighter): 0x08861848; when its +77 is clear, +7 one up, in the air (+73 = 1) and, by bits 0..1 of
 * its +362, +96 a 32nd of the way from its x (+16) to the x of 0x08821330's answer (+0xC0 units more
 * with bit 0 set) or 0, +104 0, +100 0xB0000 and +108 -0x5800 (s0 kept, 0x20 frame). */
SFA_FUNC(0895F370, after_1848_leap_to_1330) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
        ARG(0) = c->r[16]; f_08821330(c);
        ARG(0) = *H(c->r[16] + 362);
        c->r[6] = ARG(0) & 3;
        c->r[5] = c->r[2];
        if (c->r[6] == 0) {
            *W(c->r[16] + 96) = 0;
        } else {
            c->r[5] = *W(c->r[5] + 16);
            c->r[6] = ARG(0) & 1;
            ARG(0) = *W(c->r[16] + 16);
            ARG(0) = c->r[5] - ARG(0);
            if (c->r[6] != 0) {
                c->r[5] = 0x1800000;
                ARG(0) += c->r[5];
            }
            ARG(0) = (uint32_t)((int32_t)ARG(0) >> 5);
            *W(c->r[16] + 96) = ARG(0);
        }
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0xB0000;
        c->r[5] = 0xFFFFA800u;
        *W(c->r[16] + 100) = 0xB0000;
        *W(c->r[16] + 108) = 0xFFFFA800u;
    }
    frame_s0_out_tails465(c);
}



void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861A38(Cpu *c);
void f_08861BE8(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0887C408(Cpu *c);

static void frame_out_tails466(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void tail_s0_s1_tails466(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (attacker, fighter): once bit 7 of the fighter's +75 is set and the attacker's +78 with bit 1 set has
 * bit 7 set, the attacker's +196 one up, the fighter in the air (+73 = 1), its speeds set (+96 0x70000
 * and +104 0x1000 away from the attacker's facing (+11), +100 0x40000, +108 -0x6000) and 0x08861A38
 * (fighter, 0x64, 1); else 0x08861BE8 (fighter) (0x20 frame). Two copies. */
static void throw_by_78_1a38_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(c->r[5] + 75);
    *W(c->r[29] + 16) = c->r[31];
    int go = 0;
    if ((int32_t)c->r[6] < 0) {
        c->r[6] = (uint32_t)S8(ARG(0) + 78) | 2;
        c->r[7] = c->r[6] << 24;
        *B(ARG(0) + 78) = (uint8_t)c->r[6];
        c->r[6] = (uint32_t)((int32_t)c->r[7] >> 24);
        go = (int32_t)c->r[6] < 0;
    }
    if (!go) { ARG(0) = c->r[5]; c->r[31] = b[1]; f_08861BE8(c); frame_out_tails466(c); return; }
    c->r[6] = (uint32_t)S8(ARG(0) + 196) + 1;
    c->r[7] = 1;
    *B(ARG(0) + 196) = (uint8_t)c->r[6];
    *B(c->r[5] + 73) = 1;
    ARG(0) = *B(ARG(0) + 11);
    if (ARG(0) != 0) {
        ARG(0) = 0xFFF90000u;
        c->r[6] = 0xFFFFF000u;
    } else {
        ARG(0) = 0x70000;
        c->r[6] = 0x1000;
    }
    *W(c->r[5] + 96) = ARG(0);
    *W(c->r[5] + 104) = c->r[6];
    ARG(0) = 0x40000;
    c->r[6] = 0xFFFFA000u;
    *W(c->r[5] + 100) = 0x40000;
    *W(c->r[5] + 108) = 0xFFFFA000u;
    ARG(0) = c->r[5];
    c->r[5] = 0x64;
    c->r[6] = 1; c->r[31] = b[0]; f_08861A38(c);
    frame_out_tails466(c);
}

/* (the tail of a fighter step; s0 the fighter, s1 a step byte): 0x0887C408 (fighter, +337, 0x209),
 * 0x0886CA2C (fighter, 6), 0x08837098, +108 and a push from the pair for its +194 at 0x08A454F4, +96
 * (halved when bit 7 of +78 is set) pushed further its way (by facing when still), the step byte = 3
 * and 0x088616EC (fighter, 0xE); then the caller's s0, s1 and ra back and its 0x20 frame gone. */
SFA_FUNC(088F3D1C, step_tail_c408_209_push) {
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    ARG(0) = c->r[16];
    c->r[6] = 0x209; f_0887C408(c);
    ARG(0) = c->r[16];
    c->r[5] = 6; f_0886CA2C(c);
    ARG(0) = c->r[16]; f_08837098(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194) << 3;
    c->r[5] = 0x08A454F4u;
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
    *B(c->r[17]) = 3;
    ARG(0) = c->r[16];
    c->r[5] = 0xE; f_088616EC(c);
    tail_s0_s1_tails466(c);
}

SFA_FUNC(08991218, throw_by_78_1a38) {
    static const uint32_t b[2] = { 0x089912A8u, 0x089912BCu };
    throw_by_78_1a38_at(c, b);
}

SFA_FUNC(08997770, throw_by_78_1a38_b) {
    static const uint32_t b[2] = { 0x08997800u, 0x08997814u };
    throw_by_78_1a38_at(c, b);
}



void f_08837098(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08861BCC(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886CA2C(Cpu *c);

static void frame_s0_out_tails467(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +82 one down; once below zero +7 one up, in the air (+73 = 1), +282 = 1, 0x0886B144
 * (fighter, +194 * 2 + 0x7F), its speeds set (+96 0x20000, -0x20000 facing right, +104 0, +100 0x60000,
 * +108 -0x5800) and 0x0886163C (fighter, 0x14); until then 0x08861848 and 0x08861BCC (s0 kept, 0x20
 * frame). */
SFA_FUNC(08996ED0, count_82_leap_b144_by_194) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(0) >= 0) {
        ARG(0) = c->r[16]; f_08861848(c);
        ARG(0) = c->r[16]; f_08861BCC(c);
        frame_s0_out_tails467(c);
        return;
    }
    ARG(0) = *B(c->r[16] + 7);
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) += 1;
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 73) = 1;
    *B(c->r[16] + 282) = 1;
    c->r[5] = (c->r[6] << 1) + 0x7F;
    ARG(0) = c->r[16]; f_0886B144(c);
    ARG(0) = *B(c->r[16] + 11);
    ARG(0) = ARG(0) != 0 ? 0xFFFE0000u : 0x20000u;
    *W(c->r[16] + 96) = ARG(0);
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0x60000;
    c->r[5] = 0xFFFFA800u;
    *W(c->r[16] + 100) = 0x60000;
    *W(c->r[16] + 108) = 0xFFFFA800u;
    ARG(0) = c->r[16];
    c->r[5] = 0x14; f_0886163C(c);
    frame_s0_out_tails467(c);
}

/* (fighter): +262 and +7 = 1, 0x0886CA2C (fighter, 6), 0x08837098, +108 and a push from the pair for its
 * +194 at 0x08A49730, +96 (halved when bit 7 of +78 is set) pushed further its way (by facing when
 * still), +824 = 3 and 0x088616EC (fighter, 0x12) (s0 kept, 0x20 frame). */
SFA_FUNC(088F8864, start_push_by_194_9730_16ec_12) {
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
    c->r[5] = 0x08A49730u;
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
    frame_s0_out_tails467(c);
}



void f_08821330(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_0886E294(Cpu *c);

static void frame_s0_out_tails468(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +543 = 2, 0x08861848, +82 one down and below zero +237 cleared, +7 one up, 0x0886E294,
 * +573 the byte in the table for its answer (for +194 with +81 clear), its push (+96 0x90000 and +104
 * -0x8000 facing right, else -0x90000 and 0x8000) and 0x088616EC (fighter, 0x62) (s0 kept, 0x20 frame).
 * Two copies. */
static void count_82_e294_push_16ec_62_at(Cpu *c, uint32_t table, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 2;
    *B(c->r[16] + 543) = 2;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_08861848(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if ((int32_t)ARG(0) >= 0) { frame_s0_out_tails468(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 237) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886E294(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 81);
    ARG(0) = c->r[2];
    if (c->r[5] == 0) ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = table;
    ARG(0) = (uint32_t)S8(ARG(0) + c->r[5]);
    c->r[5] = *B(c->r[16] + 11);
    *B(c->r[16] + 573) = (uint8_t)ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = 0x90000;
        c->r[5] = 0xFFFF8000u;
    } else {
        ARG(0) = 0xFFF70000u;
        c->r[5] = 0x8000;
    }
    *W(c->r[16] + 96) = ARG(0);
    *W(c->r[16] + 104) = c->r[5];
    ARG(0) = c->r[16];
    c->r[5] = 0x62; c->r[31] = b[2]; f_088616EC(c);
    frame_s0_out_tails468(c);
}

/* (fighter, step): 0x08861848 until bit 7 of its +75 is set; then when 0x0886A6D4 (fighter, step)
 * answers, +7 = 3, it faces left (+11 cleared) unless (with +373 set) it is past 0xC0 right of
 * 0x08821330's answer or (with +373 clear) bit 1 of +362 is clear, and 0x088616EC (fighter, 4); else +7
 * = 2 and 0x088616EC (fighter, 0x3B) (s0 kept, 0x20 frame). */
SFA_FUNC(08946558, by_75_a6d4_step_face_16ec_4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] << 24;
    c->r[5] = (uint32_t)S8(c->r[16] + 75);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = (uint32_t)((int32_t)ARG(0) >> 24);
    if ((int32_t)c->r[5] >= 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails468(c); return; }
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; f_0886A6D4(c);
    int got = c->r[2] != 0;
    ARG(0) = 3;
    if (!got) {
        ARG(0) = 2;
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16];
        c->r[5] = 0x3B; f_088616EC(c);
        frame_s0_out_tails468(c);
        return;
    }
    *B(c->r[16] + 7) = 3;
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 11) = 0;
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; f_08821330(c);
        ARG(0) = (uint32_t)S16(c->r[2] + 18);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) += 0xC0;
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        int past = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (past) { ARG(0) = 1; *B(c->r[16] + 11) = 1; ARG(0) = c->r[16]; }
    } else {
        ARG(0) = *H(c->r[16] + 362) & 2;
        int set = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!set) { ARG(0) = 1; *B(c->r[16] + 11) = 1; ARG(0) = c->r[16]; }
    }
    c->r[5] = 4; f_088616EC(c);
    frame_s0_out_tails468(c);
}

SFA_FUNC(08990BAC, count_82_e294_push_16ec_62) {
    static const uint32_t b[3] = { 0x08990BCCu, 0x08990C00u, 0x08990C5Cu };
    count_82_e294_push_16ec_62_at(c, 0x08A967BCu, b);
}

SFA_FUNC(08997104, count_82_e294_push_16ec_62_b) {
    static const uint32_t b[3] = { 0x08997124u, 0x08997158u, 0x089971B4u };
    count_82_e294_push_16ec_62_at(c, 0x08A989D8u, b);
}



void f_08821330(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_08993064(Cpu *c);

static void frame_s0_out_tails469(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* Two copies: the fighter (a0) +82 one down and 0x08861848; with +76 set it falls (the first time, +76
 * negative, 0x28 lower with up speed 0x40000 and -0x6000 pull) until y reaches the floor +132, then +7
 * one up, +73 = 1, the speed cleared, y the floor and 0x088616EC (fighter, +194 + 0x68) (s0 kept, 0x20
 * frame). */
static void fall_to_floor_132_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S16(c->r[16] + 82) - 1;
    *W(c->r[29] + 20) = c->r[31];
    *H(c->r[16] + 82) = (uint16_t)c->r[5];
    c->r[31] = b[0]; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    c->r[5] = ARG(0);
    if (ARG(0) == 0) { frame_s0_out_tails469(c); return; }
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = (uint32_t)S16(c->r[16] + 22) + 0x28;
        *B(c->r[16] + 76) = 1;
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        *W(c->r[16] + 100) = 0x40000;
        *W(c->r[16] + 108) = 0xFFFFA000u;
    }
    c->r[6] = *W(c->r[16] + 100);
    c->r[7] = *W(c->r[16] + 108);
    *W(c->r[16] + 20) = *W(c->r[16] + 20) + c->r[6];
    c->r[5] = c->r[6] + c->r[7];
    c->r[6] = (uint32_t)S16(c->r[16] + 22);
    *W(c->r[16] + 100) = c->r[5];
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[6];
    if (c->r[5] != 0) { frame_s0_out_tails469(c); return; }
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    c->r[6] = 1;
    *B(c->r[16] + 73) = 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    *W(c->r[16] + 100) = 0;
    ARG(0) <<= 16;
    *W(c->r[16] + 108) = 0;
    *W(c->r[16] + 20) = ARG(0);
    c->r[5] = (c->r[5] + 0x68) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_088616EC(c);
    frame_s0_out_tails469(c);
}

/* Two copies: the fighter (a0): 0x08861848 while +77 is clear, then its step; above the floor +132
 * 0x0886DDCC only; on it y set to the floor and, with +77 set, the bounce: +7 one up, speed (0x20000, 0)
 * with up 0x80000 and -0x6000 pull, the shake +35 of 0x092E1228 = 0x30, 0x0886B68C (fighter, 0x53),
 * 0x0886DDCC and 0x0886E3CC (9, 8) for it and its opponent (+92); else 0x0886DDCC (s0 kept, 0x20
 * frame). */
static void land_bounce_at(Cpu *c, void (*step)(Cpu *), const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = b[0]; f_08861848(c); }
    ARG(0) = c->r[16]; c->r[31] = b[1]; step(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    ARG(0) <<= 16;
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[31] = b[2]; f_0886DDCC(c);
        frame_s0_out_tails469(c);
        return;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 77);
    *W(c->r[16] + 20) = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; c->r[31] = b[3]; f_0886DDCC(c);
        frame_s0_out_tails469(c);
        return;
    }
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *W(c->r[16] + 96) = 0x20000;
    *W(c->r[16] + 100) = 0x80000;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 108) = 0xFFFFA000u;
    *B(0x092E1228u + 35) = 0x30;
    ARG(0) = c->r[16];
    c->r[5] = 0x53; c->r[31] = b[4]; f_0886B68C(c);
    ARG(0) = c->r[16]; c->r[31] = b[5]; f_0886DDCC(c);
    ARG(0) = c->r[16];
    c->r[5] = 9;
    c->r[6] = 8; c->r[31] = b[6]; f_0886E3CC(c);
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = 9;
    c->r[6] = 8; c->r[31] = b[7]; f_0886E3CC(c);
    frame_s0_out_tails469(c);
}

/* (fighter): falls to the floor +132, then the landing move +194 + 0x68. */
SFA_FUNC(08991898, fall_to_floor_132_68) {
    static const uint32_t b[2] = { 0x089918B8u, 0x08991954u };
    fall_to_floor_132_at(c, b);
}

/* (fighter): the same fall as 0x08991898. */
SFA_FUNC(08997A1C, fall_to_floor_132_68_b) {
    static const uint32_t b[2] = { 0x08997A3Cu, 0x08997AD8u };
    fall_to_floor_132_at(c, b);
}

/* (fighter): the landing bounce with the step 0x08993064. */
SFA_FUNC(089928B8, land_bounce_3064) {
    static const uint32_t b[8] = { 0x089928D8u, 0x089928E0u, 0x089928FCu, 0x08992918u,
                                   0x08992964u, 0x0899296Cu, 0x0899297Cu, 0x0899298Cu };
    land_bounce_at(c, f_08993064, b);
}

/* (fighter): until bit 7 of +75 is set 0x08861848; then with 0x0886A6D4 (fighter, 0x48) failing +7 = 2
 * and the move 0x3F; else +7 = 3, 0x0886CA2C (fighter, 3), +240 = 0x64, +824 cleared and it faces
 * (+11) away from the 0x08821330 object when beyond its x + 0xC0 (with +373 set) or by bit 1 of +362
 * clear, then the move 2 (s0 kept, 0x20 frame). */
SFA_FUNC(08946A04, special_48_face_2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; f_08861848(c);
        frame_s0_out_tails469(c);
        return;
    }
    ARG(0) = c->r[16];
    c->r[5] = 0x48; f_0886A6D4(c);
    if (c->r[2] == 0) {
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16];
        c->r[5] = 0x3F; f_088616EC(c);
        frame_s0_out_tails469(c);
        return;
    }
    *B(c->r[16] + 7) = 3;
    ARG(0) = c->r[16];
    c->r[5] = 3; f_0886CA2C(c);
    *H(c->r[16] + 240) = 0x64;
    *B(c->r[16] + 11) = 0;
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    *W(c->r[16] + 824) = 0;
    int face;
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; f_08821330(c);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        face = (int32_t)((uint32_t)S16(c->r[2] + 18) + 0xC0) < (int32_t)c->r[5];
    } else {
        face = (*H(c->r[16] + 362) & 2) == 0;
    }
    if (face) *B(c->r[16] + 11) = 1;
    ARG(0) = c->r[16];
    c->r[5] = 2; f_088616EC(c);
    frame_s0_out_tails469(c);
}



void f_08821330(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887E560(Cpu *c);

static void frame_s0_out_tails470(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails470(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): at +77 = 0xF (cleared) the shake (+35 of 0x092E1228 = 0x3C), 0x0887E560, 0x0886E3CC (8,
 * 0x10) for it and its opponent (+92), 0x08861848 and 0x0886B68C (fighter, 0x72); at +77 = 1 +7 = 7,
 * 0x0886B144 (fighter, 0x71), +73 = 1 and the jump back (0x28000 its way, up 0x40000 with -0x4000 pull),
 * then 0x08861848; else 0x08861848 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08946E18, hit_77_f_shake_or_jump_back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 0xF;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 1;
    if (ARG(0) == c->r[5]) {
        *B(c->r[16] + 77) = 0;
        *B(0x092E1228u + 35) = 0x3C;
        ARG(0) = c->r[16]; f_0887E560(c);
        ARG(0) = c->r[16];
        c->r[5] = 8;
        c->r[6] = 0x10; f_0886E3CC(c);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 8;
        c->r[6] = 0x10; f_0886E3CC(c);
        ARG(0) = c->r[16]; f_08861848(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x72; f_0886B68C(c);
        tail_s0_s1_tails470(c);
        return;
    }
    int one = ARG(0) == c->r[17];
    ARG(0) = 7;
    if (one) {
        *B(c->r[16] + 7) = 7;
        ARG(0) = c->r[16];
        c->r[5] = 0x71; f_0886B144(c);
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 100) = 0x40000;
        c->r[5] = 0xFFFFC000u;
        *W(c->r[16] + 108) = 0xFFFFC000u;
        c->r[5] = *B(c->r[16] + 11);
        *B(c->r[16] + 73) = (uint8_t)c->r[17];
        ARG(0) = c->r[5] != 0 ? 0xFFFD8000u : 0x28000;
        *W(c->r[16] + 96) = ARG(0);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    tail_s0_s1_tails470(c);
}

/* (fighter): until bit 7 of +75 is set 0x08861848; then with 0x0886A6D4 (fighter, 0x40) failing +7 one
 * up and the move 1; else +7 = 3, it faces right unless beyond its opponent's (+92) x + 0xC0 (with +373
 * set, after 0x08821330) or by bits 0..1 of +362 (bit 1 clear faces right), +240 = 0x78 and the move 2
 * (s0 kept, 0x20 frame). */
SFA_FUNC(089A7F9C, special_40_face_2) {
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
    c->r[5] = 0x40; f_0886A6D4(c);
    if (c->r[2] == 0) {
        c->r[5] = *B(c->r[16] + 7) + 1;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 1; f_088616EC(c);
        frame_s0_out_tails470(c);
        return;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 7) = 3;
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; f_08821330(c);
        ARG(0) = *W(c->r[16] + 92);
        *B(c->r[16] + 11) = 0;
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        int beyond = (int32_t)((uint32_t)S16(ARG(0) + 18) + 0xC0) < (int32_t)c->r[5];
        if (!beyond) *B(c->r[16] + 11) = (uint8_t)(*B(c->r[16] + 11) + 1);
    } else {
        ARG(0) = *H(c->r[16] + 362);
        c->r[5] = ARG(0) & 3;
        ARG(0) &= 2;
        if (c->r[5] != 0) {
            *B(c->r[16] + 11) = 0;
            if (ARG(0) == 0) *B(c->r[16] + 11) = (uint8_t)(*B(c->r[16] + 11) + 1);
        }
    }
    *H(c->r[16] + 240) = 0x78;
    ARG(0) = c->r[16];
    c->r[5] = 2; f_088616EC(c);
    frame_s0_out_tails470(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_0886DDCC(Cpu *c);

static void frame_s0_out_tails471(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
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
        c->r[5] = 0x12; f_088616EC(c);
        frame_s0_out_tails471(c);
        return;
    }
    c->r[5] = *W(c->r[16] + 100);
    ARG(0) = 0xFFFC0000u;
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] == 0) {
        *W(c->r[16] + 100) = ARG(0);
        *W(c->r[16] + 108) = 0;
    }
    ARG(0) = c->r[16]; f_08862004(c);
    if (c->r[2] == 0) {
        ARG(0) = c->r[16]; f_08861848(c);
        frame_s0_out_tails471(c);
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
    c->r[5] = 0x11; f_088616EC(c);
    frame_s0_out_tails471(c);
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
        ARG(0) = c->r[16]; f_08861848(c);
        frame_s0_out_tails471(c);
        return;
    }
    c->r[5] = ((uint32_t)S8(c->r[16] + 194) << 1) + 0x7F;
    ARG(0) = c->r[16]; f_0886A6D4(c);
    if (c->r[2] == 0) {
        c->r[5] = *B(c->r[16] + 7) + 1;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        f_08861848(c);
        frame_s0_out_tails471(c);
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
    c->r[5] = 0x55; f_088616EC(c);
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails471(c);
}



void f_08821330(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_0886DEC8(Cpu *c);

static void frame_s0_out_tails472(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): while +77 is clear 0x08861848; then with 0x0886A6D4 (fighter, 0x4A, or 0x4B with +193 set)
 * failing +7 one up and 0x08861848; else it faces right unless beyond the 0x08821330 object's x + 0xC0
 * (with +373 set) or turns by bit 0 of +752, then +7 = 7, turned once more and the move 0x1D with +193
 * set, else +7 = 3 and the move 0x1E, and 0x0886DEC8 (s0 kept, 0x20 frame). */
SFA_FUNC(08991F50, special_4a_4b_turn_1d_1e) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; f_08861848(c);
        frame_s0_out_tails472(c);
        return;
    }
    c->r[5] = S8(c->r[16] + 193) != 0 ? 0x4B : 0x4A;
    ARG(0) = c->r[16]; f_0886A6D4(c);
    if (c->r[2] == 0) {
        c->r[5] = *B(c->r[16] + 7) + 1;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        f_08861848(c);
        frame_s0_out_tails472(c);
        return;
    }
    if (S8(c->r[16] + 373) != 0) {
        *B(c->r[16] + 11) = 0;
        ARG(0) = c->r[16]; f_08821330(c);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        c->r[5] = (int32_t)((uint32_t)S16(c->r[2] + 18) + 0xC0) < (int32_t)c->r[5];
        ARG(0) = (uint32_t)S8(c->r[16] + 193);
        if (c->r[5] == 0) { c->r[5] = 1; *B(c->r[16] + 11) = 1; }
    } else {
        c->r[5] = *H(c->r[16] + 752) & 1;
        ARG(0) = (uint32_t)S8(c->r[16] + 193);
        if (c->r[5] != 0) {
            c->r[5] = *B(c->r[16] + 11) ^ 1;
            *B(c->r[16] + 11) = (uint8_t)c->r[5];
        }
    }
    int b193 = ARG(0) != 0;
    ARG(0) = 3;
    if (b193) {
        ARG(0) = *B(c->r[16] + 11);
        c->r[5] = 7;
        *B(c->r[16] + 7) = 7;
        ARG(0) ^= 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        ARG(0) = 0x1D;
    } else {
        *B(c->r[16] + 7) = 3;
        ARG(0) = 0x1E;
    }
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; f_088616EC(c);
    ARG(0) = c->r[16]; f_0886DEC8(c);
    frame_s0_out_tails472(c);
}

/* (fighter): until bit 7 of +75 is set 0x08861848; then with 0x0886A6D4 (fighter, 0x87, or 0x83 with
 * +193 set) failing +7 one up and the move 0x1C; else it faces away from the 0x08821330 object when beyond
 * its x + 0xC0 (with +373 set) or by bits 0..1 of +362 (bit 1 clear faces right), +240 = 0x64, +824
 * cleared, and +7 = 3 with the move 0 (+193 set), else +7 = 6 with the move 0x32 (s0 kept, 0x20 frame). */
SFA_FUNC(08928224, special_83_87_face_0_32) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; f_08861848(c);
        frame_s0_out_tails472(c);
        return;
    }
    c->r[5] = S8(c->r[16] + 193) == 0 ? 0x87 : 0x83;
    ARG(0) = c->r[16]; f_0886A6D4(c);
    if (c->r[2] == 0) {
        c->r[5] = *B(c->r[16] + 7) + 1;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x1C; f_088616EC(c);
        frame_s0_out_tails472(c);
        return;
    }
    if (S8(c->r[16] + 373) != 0) {
        ARG(0) = c->r[16]; f_08821330(c);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = (int32_t)((uint32_t)S16(c->r[2] + 18) + 0xC0) < (int32_t)c->r[5];
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
        if (ARG(0) != 0) { ARG(0) = 1; *B(c->r[16] + 11) = 1; }
        else *B(c->r[16] + 11) = 0;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        c->r[6] = ARG(0) & 3;
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
        if (c->r[6] != 0) {
            ARG(0) = (ARG(0) & 2) < 1u;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
        }
    }
    *H(c->r[16] + 240) = 0x64;
    *W(c->r[16] + 824) = 0;
    int b193 = c->r[5] != 0;
    ARG(0) = c->r[16];
    if (b193) {
        *B(c->r[16] + 7) = 3;
        c->r[5] = 0; f_088616EC(c);
    } else {
        *B(c->r[16] + 7) = 6;
        c->r[5] = 0x32; f_088616EC(c);
    }
    frame_s0_out_tails472(c);
}



void f_08822D2C(Cpu *c);
void f_08861848(Cpu *c);
void f_0886E294(Cpu *c);
void f_089291EC(Cpu *c);

static void frame_s0_out_tails473(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* Two copies: (fighter): the +82 wait run down; past it the next step at +7, +73 set, +237 clear and
 * 0x0886E294; then by +194 (or the 0x0886E294 pick with +81) +573 from the bytes at rows - 8, +82 from
 * rows - 4 and the speeds (+96, +104 turned for the facing, +100, +108) from the 16-byte +194 row. */
static void launch_row_at(Cpu *c, uint32_t rows, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    if ((int16_t)c->r[5] < 0) {
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        *B(c->r[16] + 73) = 1;
        *B(c->r[16] + 237) = 0;
        ARG(0) = c->r[16]; c->r[31] = b[0]; f_0886E294(c);
        c->r[6] = (uint32_t)S8(c->r[16] + 194);
        c->r[7] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = (c->r[6] << 4) + rows;
        c->r[5] = c->r[7] != 0 ? c->r[2] : c->r[6];
        *B(c->r[16] + 573) = (uint8_t)S8(c->r[5] + rows - 8);
        *H(c->r[16] + 82) = (uint16_t)S8(c->r[5] + rows - 4);
        if (*B(c->r[16] + 11) != 0) {
            *W(c->r[16] + 96) = *W(ARG(0));
            *W(c->r[16] + 104) = *W(ARG(0) + 4);
        } else {
            *W(c->r[16] + 96) = 0 - *W(ARG(0));
            *W(c->r[16] + 104) = 0 - *W(ARG(0) + 4);
        }
        *W(c->r[16] + 100) = *W(ARG(0) + 8);
        *W(c->r[16] + 108) = *W(ARG(0) + 12);
    }
    frame_s0_out_tails473(c);
}

/* (fighter): the launch with its rows at 0x08A96844. */
SFA_FUNC(08991964, launch_row_6844) {
    static const uint32_t b[1] = { 0x089919B0u };
    launch_row_at(c, 0x08A96844u, b);
}

/* (fighter): the same with its rows at 0x08A98A30. */
SFA_FUNC(08997AE8, launch_row_8a30) {
    static const uint32_t b[1] = { 0x08997B34u };
    launch_row_at(c, 0x08A98A30u, b);
}

/* (fighter): 0x08861848; at a +77 of 2 (cleared) the next step at +7 and a 0x08822D2C child of kind 0xB
 * copied from it (+122, +121, +81, +194 + 6 into +346, +255 3, +347 1, +14, +337 into +86, +164, the
 * facing, +12, +13, +38, the place, +139 clear) linked both ways (+88, +228), +536 on and 0x089291EC
 * (fighter, child, 1). */
SFA_FUNC(08927A44, spawn_child_on_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 2;
    if (ARG(0) == c->r[5]) {
        *B(c->r[16] + 77) = 0;
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        ARG(0) = c->r[16]; c->r[5] = 0xB; c->r[6] = 0;
        f_08822D2C(c);
        ARG(0) = c->r[2];
        c->r[5] = ARG(0);
        if (ARG(0) != 0) {
            uint32_t o = c->r[5], s = c->r[16];
            *B(o + 122) = (uint8_t)S8(s + 122);
            *B(o + 121) = (uint8_t)S8(s + 121);
            *B(o + 81) = (uint8_t)S8(s + 81);
            *B(o + 346) = (uint8_t)((uint32_t)S8(s + 194) + 6);
            *B(o + 255) = 3;
            *B(o + 347) = 1;
            *B(o + 14) = *B(s + 14);
            *H(o + 86) = (uint16_t)S8(s + 337);
            *W(o + 164) = *W(s + 164);
            *B(o + 11) = *B(s + 11);
            *B(o + 12) = (uint8_t)S8(s + 12);
            *B(o + 13) = *B(s + 13);
            *H(o + 38) = (uint16_t)S16(s + 38);
            *H(o + 18) = (uint16_t)S16(s + 18);
            *B(o + 139) = 0;
            *H(o + 22) = (uint16_t)S16(s + 22);
            *W(o + 88) = s;
            *W(s + 228) = o;
            *B(s + 536) = (uint8_t)(*B(s + 536) + 1);
            c->r[7] = 1;
            ARG(0) = s; c->r[6] = 1;
            f_089291EC(c);
        }
    }
    frame_s0_out_tails473(c);
}



void f_08821330(Cpu *c);
void f_08822D2C(Cpu *c);
void f_08822EAC(Cpu *c);
void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08861A38(Cpu *c);
void f_08861BE8(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886AE04(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886DEC8(Cpu *c);
void f_0887C408(Cpu *c);

static void frame_s0_out_tails474(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails474(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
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
        tail_s0_s1_tails474(c);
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
    tail_s0_s1_tails474(c);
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
    frame_s0_out_tails474(c);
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
        tail_s0_s1_tails474(c);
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
    tail_s0_s1_tails474(c);
}

/* A 0x3D shard for the fighter: its +73 and speeds (+96, +100). */
static void shard_3d_setup(Cpu *c, uint32_t o, uint32_t air, uint32_t vx, uint32_t vy) {
    *B(o + 73) = (uint8_t)air;
    *W(o + 96) = vx;
    *W(o + 100) = vy;
    *W(o + 88) = c->r[16];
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
        f_0887C408(c);
    } else {
        c->r[5] = (int32_t)((uint32_t)S16(c->r[16] + 22) - (uint32_t)S16(c->r[16] + 132)) < 48;
        if (c->r[5] == 0) {
            *B(c->r[17] + 1) = (uint8_t)ARG(0);
            c->r[5] = (uint32_t)S8(c->r[16] + 337);
            ARG(0) = c->r[16]; c->r[6] = 0x209;
            f_0887C408(c);
        }
    }
    ARG(0) = c->r[16]; c->r[5] = 6;
    f_0886CA2C(c);
    ARG(0) = c->r[16]; f_08837098(c);
    ARG(0) = ((uint32_t)S8(c->r[16] + 194) << 3) + 0x08A454F4u;
    *W(c->r[16] + 108) = *W(ARG(0) + 4);
    c->r[5] = *W(ARG(0));
    ARG(0) = *W(c->r[16] + 96);
    if (S8(c->r[16] + 78) < 0) { ARG(0) = (uint32_t)((int32_t)ARG(0) >> 1); *W(c->r[16] + 96) = ARG(0); }
    *W(c->r[16] + 96) = push_along(c, ARG(0), c->r[5]);
    *B(c->r[17]) = 3;
    ARG(0) = c->r[16]; c->r[5] = 0xE;
    f_088616EC(c);
    tail_s0_s1_tails474(c);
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
    f_08861848(c);
    if (S8(c->r[16] + 75) < 0) {
        ARG(0) = c->r[16]; f_0886469C(c);
        frame_s0_out_tails474(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) == 0 && S8(c->r[16] + 77) != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0xC; c->r[6] = 2;
        f_08822D2C(c);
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
    frame_s0_out_tails474(c);
}

/* (fighter): the turning start. */
SFA_FUNC(089924AC, start_turn_5b_c) {
    static const uint32_t b[7] = { 0x089924DCu, 0x089924FCu, 0x08992558u, 0x08992560u, 0x089925A0u,
                                   0x089925A8u, 0x089925C4u };
    start_turn_5b_at(c, b);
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
        f_08822EAC(c);
        c->r[5] = 0xF;
        if (c->r[2] != 0) {
            shard_3d_setup(c, c->r[2], 0xF, 0xFFFFFF88u, 0x5E);
            c->r[5] = c->r[17] & 0xFF;
            ARG(0) = 0x3D;
            f_08822EAC(c);
            c->r[19] = 0x19;
            if (c->r[2] != 0) {
                c->r[5] = c->r[17];
                c->r[18] = 0xFFFFFF80u;
                c->r[17] = 0xE0;
                shard_3d_setup(c, c->r[2], c->r[19], c->r[18], c->r[17]);
                c->r[5] = (c->r[5] + 1) & 0xFF;
                ARG(0) = 0x3D;
                f_08822EAC(c);
                if (c->r[2] != 0) shard_3d_setup(c, c->r[2], c->r[19], c->r[18], c->r[17]);
            }
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    c->r[5] = 2;
    if (ARG(0) == c->r[5]) {
        *B(c->r[16] + 76) = 0;
        ARG(0) = 0x3D; c->r[5] = 5;
        f_08822EAC(c);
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



void f_08946558(Cpu *c);
void f_08947458(Cpu *c);

/* A fighter step with a fixed move: fn (fighter, move) from a 0x20 frame. */
static void move_call(Cpu *c, uint32_t move, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = move; c->r[31] = back; fn(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x08946558 with move 0x46. */
SFA_FUNC(0894653C, face_step_46_a) { move_call(c, 0x46, f_08946558, 0x0894654Cu); }

/* (fighter): 0x08946558 with move 0x47. */
SFA_FUNC(08946780, face_step_47) { move_call(c, 0x47, f_08946558, 0x08946790u); }

/* (fighter): 0x08946558 with move 0x46 (a second caller). */
SFA_FUNC(08946CD0, face_step_46_b) { move_call(c, 0x46, f_08946558, 0x08946CE0u); }

/* (obj): one throw shard (0x08947458 kind 1). */
SFA_FUNC(08947420, throw_shards_1) { move_call(c, 1, f_08947458, 0x08947430u); }

/* (obj): three throw shards (0x08947458 kind 3). */
SFA_FUNC(0894743C, throw_shards_3) { move_call(c, 3, f_08947458, 0x0894744Cu); }



void f_08861848(Cpu *c);
void f_0886B144(Cpu *c);
void f_088EFBF4(Cpu *c);
void f_088EFEF0(Cpu *c);
void f_088F3F48(Cpu *c);
void f_088F3FA4(Cpu *c);
void f_088F8A9C(Cpu *c);
void f_088F8AF8(Cpu *c);
void f_0899102C(Cpu *c);
void f_08997584(Cpu *c);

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

/* With +78 set: it is cleared, the state (+7) steps on and move 0x6D (0x0886B144); else fn. */
static void on78_move6d(Cpu *c, void (*fn)(Cpu *), uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 78);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 7);
        *B(ARG(0) + 78) = 0;
        c->r[5] += 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x6D; c->r[31] = b2; f_0886B144(c);
    } else { c->r[31] = b1; fn(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 0x088EFEF0 when 0x088EFBF4 says so, else 0x08861848. */
SFA_FUNC(088EFEAC, check_fbf4) { check_then(c, f_088EFBF4, 0x088EFEC0u, f_088EFEF0, 0x088EFED0u, f_08861848, 0x088EFEE0u); }

/* (obj): 0x088F3F48 when 0x088F3FA4 is negative, else 0x08861848. */
SFA_FUNC(088F3EBC, sign_3fa4) { sign_then(c, f_088F3FA4, 0x088F3ED0u, f_088F3F48, 0x088F3EF0u, 0x088F3EE0u); }

/* (obj): 0x088F8A9C when 0x088F8AF8 is negative, else 0x08861848. */
SFA_FUNC(088F8A10, sign_8af8) { sign_then(c, f_088F8AF8, 0x088F8A24u, f_088F8A9C, 0x088F8A44u, 0x088F8A34u); }

/* (fighter): move 0x6D on +78, else 0x0899102C. */
SFA_FUNC(08990D90, on78_or_102c) { on78_move6d(c, f_0899102C, 0x08990DACu, 0x08990DCCu); }

/* (fighter): move 0x6D on +78, else 0x08997584. */
SFA_FUNC(089972E8, on78_or_7584) { on78_move6d(c, f_08997584, 0x08997304u, 0x08997324u); }



void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_0886B144(Cpu *c);
void f_08992FC0(Cpu *c);
void f_089A81D8(Cpu *c);
void f_089A84DC(Cpu *c);

/* First (+7 clear) the state on, +11 cleared and move 0x25; after, fn and 0x08861848. */
static void first_move25(Cpu *c, void (*fn)(Cpu *), uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    int started = ARG(0) != 0;
    ARG(0) += 1;
    if (!started) {
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 11) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0x25; c->r[31] = b1; f_0886163C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = b2; fn(c);
        ARG(0) = c->r[16]; c->r[31] = b3; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): move 0x25 first, then 0x08992FC0. */
SFA_FUNC(08992DDC, first_move25_2fc0) { first_move25(c, f_08992FC0, 0x08992E0Cu, 0x08992E1Cu, 0x08992E24u); }

/* (fighter): with +77 set the state (+7) on, move 0x40 (0x0886B144) and 0x089A81D8, else
 * 0x089A84DC. */
SFA_FUNC(089A8180, by_77_move40) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x40; f_0886B144(c);
        ARG(0) = c->r[16]; f_089A81D8(c);
    } else { ARG(0) = c->r[16]; f_089A84DC(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}


void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_0886D440(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_088EFBF4(Cpu *c);
void f_088EFEF0(Cpu *c);
void f_088F3F48(Cpu *c);
void f_088F3FA4(Cpu *c);
void f_088F8A9C(Cpu *c);
void f_088F8AF8(Cpu *c);
void f_0894670C(Cpu *c);
void f_08946C9C(Cpu *c);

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

/* With +193 set fn, else the state handler (+7, table at tab); then 0x0886DDCC. */
static void by_193_table(Cpu *c, void (*fn)(Cpu *), uint32_t b1, uint32_t tab, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 193);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = b1; fn(c); }
    else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = tab;
        ARG(0) <<= 2;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        ARG(0) = c->r[16];
        c->r[31] = b2; rt_call_indirect(c, c->r[5]);
    }
    ARG(0) = c->r[16]; c->r[31] = b3; f_0886DDCC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the state on, then move 0x2B / 0x2F. */
SFA_FUNC(08927EA4, step7_2b_2f_c) { step7_2b_2f(c, 0x08927EC4u, 0x08927ECCu, 0x08927EE4u, 0x08927EF4u); }

/* (obj): 0x088EFEF0 when 0x088EFBF4 is set; else once the owner is gone the state (+7) on and move
 * 0x21, or 0x08861848. */
SFA_FUNC(088EFE44, by_fbf4_or_move21) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088EFBF4(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; f_088EFEF0(c); }
    else {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) < 0) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 0x21; f_0886163C(c);
        } else { ARG(0) = c->r[16]; f_08861848(c); }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x088F3F48 when 0x088F3FA4 is negative, else gone / 0x08861848. */
SFA_FUNC(088F3E54, sign_3fa4_gone) { sign_gone_move21(c, f_088F3FA4, 0x088F3E68u, f_088F3F48, 0x088F3EACu, 0x088F3E8Cu, 0x088F3E9Cu); }

/* (obj): 0x088F8A9C when 0x088F8AF8 is negative, else gone / 0x08861848. */
SFA_FUNC(088F89A8, sign_8af8_gone) { sign_gone_move21(c, f_088F8AF8, 0x088F89BCu, f_088F8A9C, 0x088F8A00u, 0x088F89E0u, 0x088F89F0u); }

/* (fighter): 0x0894670C with +193, else its state handler (0x08A76620). */
SFA_FUNC(0894649C, by_193_670c) { by_193_table(c, f_0894670C, 0x089464BCu, 0x08A76620u, 0x089464E4u, 0x089464ECu); }

/* (fighter): 0x08946C9C with +193, else its state handler (0x08A76648). */
SFA_FUNC(08946964, by_193_6c9c) { by_193_table(c, f_08946C9C, 0x08946984u, 0x08A76648u, 0x089469ACu, 0x089469B4u); }



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08861A38(Cpu *c);
void f_08861BE8(Cpu *c);
void f_0886469C(Cpu *c);
void f_08864740(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887CDD0(Cpu *c);
void f_08908B44(Cpu *c);
void f_0899102C(Cpu *c);
void f_08992668(Cpu *c);
void f_08997584(Cpu *c);

/* Once the owner is gone a countdown (+82); when it runs out 0x08864740; otherwise 0x08861848 and
 * fn. */
static void gone_countdown_or(Cpu *c, void (*fn)(Cpu *), uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    int out = 0;
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        out = (int32_t)ARG(0) < 0;
    }
    if (out) { ARG(0) = c->r[16]; c->r[31] = b3; f_08864740(c); }
    else {
        ARG(0) = c->r[16]; c->r[31] = b1; f_08861848(c);
        ARG(0) = c->r[16]; c->r[31] = b2; fn(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* When the other is gone (+75 negative): +196 counted on, +78 -1, 0x08861A38 (other, 0x63, 1) and
 * 0x0887CDD0; else 0x08861BE8 (other). */
static void other_gone_hit(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(c->r[5] + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[5];
    if ((int32_t)c->r[6] < 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 196);
        c->r[6] = 0xFFFFFFFFu;
        c->r[5] += 1;
        *B(c->r[16] + 196) = (uint8_t)c->r[5];
        *B(c->r[16] + 78) = (uint8_t)c->r[6];
        c->r[5] = 0x63;
        c->r[6] = 1; c->r[31] = b1; f_08861A38(c);
        ARG(0) = c->r[16]; c->r[31] = b2; f_0887CDD0(c);
    } else { c->r[31] = b3; f_08861BE8(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* check (obj) set and at or below the floor: y at the floor, +73 cleared, 0x0887C614 and
 * 0x0886469C; else 0x08861848. */
static void check_land(Cpu *c, void (*check)(Cpu *), uint32_t b0, uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b0; check(c);
    int land = 0;
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        land = c->r[5] == 0;
        ARG(0) <<= 16;
    }
    if (land) {
        *W(c->r[16] + 20) = ARG(0);
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[31] = b2; f_0887C614(c);
        ARG(0) = c->r[16]; c->r[31] = b3; f_0886469C(c);
    } else { ARG(0) = c->r[16]; c->r[31] = b1; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08908B44 and the countdown (+82); at 0 the state (+7) on and move 0x19 (0x088616EC),
 * else 0x08861848. */
SFA_FUNC(08907820, countdown_move19) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08908B44(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if (ARG(0) == 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x19; f_088616EC(c);
    } else { ARG(0) = c->r[16]; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848 and 0x0899102C, or 0x08864740 when the gone countdown runs out. */
SFA_FUNC(08990F60, gone_countdown_102c) { gone_countdown_or(c, f_0899102C, 0x08990F9Cu, 0x08990FA4u, 0x08990FB4u); }

/* (fighter, other): hit when the other is gone, else 0x08861BE8. */
SFA_FUNC(089911B4, other_gone_hit_a) { other_gone_hit(c, 0x089911F0u, 0x089911F8u, 0x08991208u); }

/* (obj): lands by 0x08992668. */
SFA_FUNC(08992760, check_land_2668) { check_land(c, f_08992668, 0x08992774u, 0x08992798u, 0x089927B0u, 0x089927B8u); }

/* (fighter): 0x08861848 and 0x08997584, or 0x08864740 when the gone countdown runs out. */
SFA_FUNC(089974B8, gone_countdown_7584) { gone_countdown_or(c, f_08997584, 0x089974F4u, 0x089974FCu, 0x0899750Cu); }

/* (fighter, other): hit when the other is gone, else 0x08861BE8. */
SFA_FUNC(0899770C, other_gone_hit_b) { other_gone_hit(c, 0x08997748u, 0x08997750u, 0x08997760u); }



void f_088616EC(Cpu *c);
void f_08862004(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_089A84DC(Cpu *c);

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



void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_08864740(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0887FD2C(Cpu *c);
void f_088EFBF4(Cpu *c);
void f_088EFEF0(Cpu *c);
void f_088F3F48(Cpu *c);
void f_088F3FA4(Cpu *c);
void f_088F8A9C(Cpu *c);
void f_088F8AF8(Cpu *c);
void f_0895F288(Cpu *c);
void f_08992FC0(Cpu *c);
void f_0899A368(Cpu *c);
void f_089A84DC(Cpu *c);
void f_089A85AC(Cpu *c);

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

/* (fighter): 0x0895F288 with +123 negative; else on 0x08862004 state 4 (+7), y at the floor, +20 /
 * +73 / +262 cleared and move 0x2C, or 0x08861848. */
SFA_FUNC(0895F168, land_move2c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 123);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) { ARG(0) = c->r[16]; f_0895F288(c); }
    else {
        ARG(0) = c->r[16]; f_08862004(c);
        int land = c->r[2] != 0;
        ARG(0) = 4;
        if (land) {
            c->r[5] = (uint32_t)S16(c->r[16] + 132);
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
            *H(c->r[16] + 20) = 0;
            *B(c->r[16] + 73) = 0;
            *B(c->r[16] + 262) = 0;
            ARG(0) = c->r[16];
            c->r[5] = 0x2C; f_088616EC(c);
        } else { ARG(0) = c->r[16]; f_08861848(c); }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): x (+16) moved by its speed (+96) toward its facing, the speed by its pull (+104); once
 * it reverses 0x08864740, else 0x089A85AC and 0x08861848. */
SFA_FUNC(089A6BF4, slide_stop) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = *B(c->r[16] + 11);
    c->r[5] = *W(c->r[16] + 16);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = *W(c->r[16] + 96);
    if (c->r[6] != 0) c->r[5] += ARG(0);
    else { c->r[6] = 0 - ARG(0); c->r[5] += c->r[6]; }
    c->r[6] = *W(c->r[16] + 104);
    *W(c->r[16] + 16) = c->r[5];
    ARG(0) += c->r[6];
    *W(c->r[16] + 96) = ARG(0);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; f_08864740(c); }
    else {
        ARG(0) = c->r[16]; f_089A85AC(c);
        ARG(0) = c->r[16]; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08862004; once falling the state (+7) on, pull -0x9000, motion cleared, move 0x14 and
 * 0x0886DDCC; else 0x089A84DC. */
SFA_FUNC(089A7514, fall_move14_c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xFFFF0000u;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] + 0x7000;
        *W(c->r[16] + 108) = ARG(0);
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 100) = 0;
        *W(c->r[16] + 96) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0x14; f_088616EC(c);
        ARG(0) = c->r[16]; f_0886DDCC(c);
    } else { ARG(0) = c->r[16]; f_089A84DC(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x088EFEF0 when 0x088EFBF4 is set; else once the owner is gone its +820 timer counts down
 * (at 0 the state (+7) on and move 15), else 0x08861848. */
SFA_FUNC(088EFDBC, by_fbf4_timer820) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088EFBF4(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; f_088EFEF0(c); }
    else {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = *W(c->r[16] + 820) - 1;
            *W(c->r[16] + 820) = ARG(0);
            if (ARG(0) == 0) {
                c->r[5] = *B(c->r[16] + 7);
                ARG(0) = c->r[16];
                c->r[5] += 1;
                *B(c->r[16] + 7) = (uint8_t)c->r[5];
                c->r[5] = 0xF; f_088616EC(c);
            } else { ARG(0) = c->r[16]; f_08861848(c); }
        } else { ARG(0) = c->r[16]; f_08861848(c); }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x088F3F48 when 0x088F3FA4 is negative, else the gone timer (+0x334) into move 9. */
SFA_FUNC(088F3DD0, sign_3fa4_timer) { sign_gone_timer(c, f_088F3FA4, 0x088F3DE4u, f_088F3F48, 0x088F3E44u, 0, 9, 0x088F3E24u, 0x088F3E34u); }

/* (obj): 0x088F8A9C when 0x088F8AF8 is negative, else the gone timer (+0x338) into move 0xD. */
SFA_FUNC(088F8924, sign_8af8_timer) { sign_gone_timer(c, f_088F8AF8, 0x088F8938u, f_088F8A9C, 0x088F8998u, 4, 0xD, 0x088F8978u, 0x088F8988u); }

/* (fighter): first (+7 clear) the state on, +11 cleared and move 0x25 (0x26 when left of its
 * target, +600); after, 0x08992FC0 and 0x08861848. */
SFA_FUNC(08992E34, first_move25_26) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = *W(c->r[16] + 600);
    if (ARG(0) == 0) {
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 11) = 0;
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        c->r[5] = (uint32_t)S16(c->r[5] + 18);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        int left = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (left) { c->r[5] = 0x26; f_0886163C(c); }
        else { c->r[5] = 0x25; f_0886163C(c); }
    } else {
        ARG(0) = c->r[16]; f_08992FC0(c);
        ARG(0) = c->r[16]; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +543 2; with +77 negative the state (+7) on, +237 1 (-1 without +81), 0x0887FD2C
 * (fighter, 0, 0x5B) and 0x0899A368; then 0x08861848. */
SFA_FUNC(08998054, by_77_fd2c_5b) {
    c->r[29] -= 0x20;
    c->r[5] = 2;
    c->r[6] = (uint32_t)S8(ARG(0) + 77);
    *B(ARG(0) + 543) = (uint8_t)c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[6] < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[5] = 0;
        c->r[6] = 0x5B; f_0887FD2C(c);
        ARG(0) = c->r[16]; f_0899A368(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_088616EC(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_089A84DC(Cpu *c);

/* (fighter): once the owner is gone the state (+7) on with a jump (y 0x90000, pull -0x2800, +73
 * set), move 0x16 and 0x0886DDCC; else 0x089A84DC. */
SFA_FUNC(089A7934, gone_jump_move16) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0xFFFFD800u;
        *B(c->r[16] + 73) = (uint8_t)c->r[5];
        *W(c->r[16] + 108) = ARG(0);
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 96) = 0;
        ARG(0) = 0x90000u;
        *W(c->r[16] + 100) = ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x16; f_088616EC(c);
        ARG(0) = c->r[16]; f_0886DDCC(c);
    } else { ARG(0) = c->r[16]; f_089A84DC(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08861848(Cpu *c);
void f_088823E0(Cpu *c);
void f_08929244(Cpu *c);
void f_08991B2C(Cpu *c);
void f_08997CB0(Cpu *c);

/* With +76 set: the state (+7) on, out of play (+237 -1), +82 30, 0x088823E0 (fighter, dx, look) by
 * +73 (each from its own call) and fn; then 0x08861848. */
static void out76_step(Cpu *c, uint32_t dx0, uint32_t lk0, uint32_t b0, uint32_t dx1, uint32_t lk1,
                       uint32_t b1, void (*fn)(Cpu *), uint32_t b2, uint32_t b3) {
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
        ARG(0) = 0x1E;
        c->r[5] = (uint32_t)S8(c->r[16] + 73);
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = c->r[16];
        if (c->r[5] != 0) { c->r[5] = dx1; c->r[6] = lk1; c->r[31] = b1; f_088823E0(c); }
        else { c->r[5] = dx0; c->r[6] = lk0; c->r[31] = b0; f_088823E0(c); }
        ARG(0) = c->r[16]; c->r[31] = b2; fn(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b3; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +197 -1; unless its target (+600) is at state 1/0/8 with +78 clear, +573 / +579
 * cleared, fn and +96 doubled. */
static void target_check_double(Cpu *c, void (*fn)(Cpu *), uint32_t b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 600);
    c->r[5] = 0xFFFFFFFFu;
    *B(c->r[16] + 197) = (uint8_t)c->r[5];
    c->r[5] = *B(ARG(0) + 4);
    c->r[6] = 1;
    *W(c->r[29] + 20) = c->r[31];
    int skip = 0;
    if (c->r[5] == c->r[6]) {
        c->r[5] = *B(ARG(0) + 5);
        if (c->r[5] == 0) {
            c->r[5] = *B(ARG(0) + 6);
            c->r[6] = 8;
            if (c->r[5] == c->r[6]) {
                ARG(0) = (uint32_t)S8(ARG(0) + 78);
                skip = ARG(0) == 0;
            }
        }
    }
    if (!skip) {
        *B(c->r[16] + 573) = 0;
        *B(c->r[16] + 579) = 0;
        ARG(0) = c->r[16]; c->r[31] = b; fn(c);
        ARG(0) = *W(c->r[16] + 96) << 1;
        *W(c->r[16] + 96) = ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): out on +76 (-36 / -7, 0x64 / 0x5F), then 0x08929244. */
SFA_FUNC(08927F04, out76_9244) { out76_step(c, 0xFFFFFFDCu, 0x64, 0x08927F50u, 0xFFFFFFF9u, 0x5F, 0x08927F68u, f_08929244, 0x08927F70u, 0x08927F78u); }

SFA_FUNC(08991C24, target_check_1b2c) { target_check_double(c, f_08991B2C, 0x08991C88u); }

SFA_FUNC(08997DA8, target_check_7cb0) { target_check_double(c, f_08997CB0, 0x08997E0Cu); }



void f_08821330(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886AD68(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886DEC8(Cpu *c);
void f_0887CD7C(Cpu *c);
void f_0895FBF8(Cpu *c);
void f_089A84DC(Cpu *c);

/* (fighter): without 0x0886AD68 (0x8D) 0x0895FBF8; with it state 13 (+7), +591 cleared, facing
 * (+11) from whether 0x08821330 is more than 192 to the left, 0x0887CD7C, move 0x4D, 0x0886DEC8. */
SFA_FUNC(0895FC34, turn_move4d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0x8D; f_0886AD68(c);
    int got = c->r[2] != 0;
    ARG(0) = 0xD;
    if (!got) { ARG(0) = c->r[16]; f_0895FBF8(c); }
    else {
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 591) = 0;
        ARG(0) = c->r[16]; f_08821330(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        c->r[5] = (uint32_t)S16(c->r[2] + 18);
        ARG(0) = (int32_t)(ARG(0) - c->r[5]) < 193;
        int near = ARG(0) != 0;
        ARG(0) = 1;
        if (near) *B(c->r[16] + 11) = (uint8_t)ARG(0);
        else *B(c->r[16] + 11) = 0;
        ARG(0) = c->r[16]; f_0887CD7C(c);
        ARG(0) = c->r[16]; c->r[5] = 0x4D; f_088616EC(c);
        ARG(0) = c->r[16]; f_0886DEC8(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): with +77 clear the state (+7) on, airborne, speeds set (x +-1 by facing, +100 5, y
 * -0x2800), 0x08861848 and 0x0886DDCC; else 0x089A84DC. */
SFA_FUNC(089A7490, launch_5_dd) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = (uint8_t)c->r[5];
        ARG(0) = 0x50000;
        c->r[5] = 0xFFFFD800u;
        *W(c->r[16] + 100) = ARG(0);
        *W(c->r[16] + 108) = c->r[5];
        *W(c->r[16] + 104) = 0;
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = 0xFFFF0000u;
        if (c->r[5] != 0) ARG(0) = 0x10000;
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = c->r[16]; f_08861848(c);
        ARG(0) = c->r[16]; f_0886DDCC(c);
    } else { ARG(0) = c->r[16]; f_089A84DC(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): with +77 clear the state (+7) on, airborne, 0x0886B144 (0x46), speeds set (+100 5, y
 * -0x4800, x 3.5 or -3.5 by facing); else 0x089A84DC. */
SFA_FUNC(089A7814, launch_b144) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = (uint8_t)c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = 0x46; f_0886B144(c);
        ARG(0) = 0x50000;
        c->r[5] = 0xFFFFB800u;
        *W(c->r[16] + 100) = ARG(0);
        *W(c->r[16] + 108) = c->r[5];
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = 0x38000;
        if (c->r[5] != 0) ARG(0) = 0xFFFC8000u;
        *W(c->r[16] + 96) = ARG(0);
    } else { ARG(0) = c->r[16]; f_089A84DC(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08861848(Cpu *c);
void f_08861A38(Cpu *c);
void f_08861BE8(Cpu *c);
void f_0886B144(Cpu *c);
void f_0887CDD0(Cpu *c);
void f_089A84DC(Cpu *c);

/* (obj): with +77 clear the state (+7) on, airborne, 0x0886B144 (snd), speeds set (+100 5, y
 * -0x4800, x 3.5 or -3.5 by facing) and 0x08861848; else 0x089A84DC. */
static void launch_b144_1848(Cpu *c, uint32_t snd, uint32_t bs, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = (uint8_t)c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = snd; c->r[31] = bs; f_0886B144(c);
        ARG(0) = 0x50000;
        c->r[5] = 0xFFFFB800u;
        *W(c->r[16] + 100) = ARG(0);
        *W(c->r[16] + 108) = c->r[5];
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = 0x38000;
        if (c->r[5] != 0) ARG(0) = 0xFFFC8000u;
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = b1; f_08861848(c);
    } else { ARG(0) = c->r[16]; c->r[31] = b2; f_089A84DC(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter, target): with the target's +75 negative it is grabbed: the fighter's +196 on, the
 * target's +573 0x1A / +579 cleared, facing and x copied, y at the floor, 0x08861A38 (target, 0x6B,
 * 1) and 0x0887CDD0; else 0x08861BE8 (target). */
static void grab_target(Cpu *c, uint32_t b0, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(c->r[5] + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[5];
    if ((int32_t)c->r[6] >= 0) { c->r[31] = b0; f_08861BE8(c); }
    else {
        c->r[5] = ARG(0);
        ARG(0) = (uint32_t)S8(c->r[16] + 196);
        c->r[6] = 0x1A;
        ARG(0) += 1;
        *B(c->r[16] + 196) = (uint8_t)ARG(0);
        *B(c->r[5] + 573) = (uint8_t)c->r[6];
        *B(c->r[5] + 579) = 0;
        ARG(0) = *B(c->r[16] + 11);
        *B(c->r[5] + 11) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        *H(c->r[5] + 18) = (uint16_t)ARG(0);
        c->r[6] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) = c->r[5];
        c->r[6] <<= 16;
        *W(c->r[5] + 20) = c->r[6];
        c->r[5] = 0x6B;
        c->r[6] = 1; c->r[31] = b1; f_08861A38(c);
        ARG(0) = c->r[16]; c->r[31] = b2; f_0887CDD0(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(08991CEC, grab_target_1cec) { grab_target(c, 0x08991D10u, 0x08991D60u, 0x08991D68u); }

SFA_FUNC(08997E70, grab_target_7e70) { grab_target(c, 0x08997E94u, 0x08997EE4u, 0x08997EECu); }

SFA_FUNC(089A83B0, launch_b144_3a) { launch_b144_1848(c, 0x3A, 0x089A83E8u, 0x089A841Cu, 0x089A842Cu); }


void f_08822EAC(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_08992D68(Cpu *c);
void f_08992FC0(Cpu *c);
void f_089A84DC(Cpu *c);

/* (fighter): first (+7 clear) state 1 and 0x0886163C (+196 + 0x23); later, at +77 1, cleared and
 * unless check is set +656 0x22 and the 0x08822EAC (eff, 1) effect tied to it; then fin and
 * 0x08861848. */
static void effect_on_77(Cpu *c, void (*check)(Cpu *), uint32_t bc, uint32_t eff, uint32_t be,
                         void (*fin)(Cpu *), uint32_t bf, uint32_t b18, uint32_t bm) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 196);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] = (c->r[5] + 0x23) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = bm; f_0886163C(c);
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        c->r[5] = 1;
        if (ARG(0) == c->r[5]) {
            *B(c->r[16] + 77) = 0;
            ARG(0) = c->r[16]; c->r[31] = bc; check(c);
            int set = c->r[2] != 0;
            ARG(0) = 0x22;
            if (!set) {
                *B(c->r[16] + 656) = (uint8_t)ARG(0);
                ARG(0) = eff;
                c->r[5] = 1; c->r[31] = be; f_08822EAC(c);
                ARG(0) = c->r[2];
                if (ARG(0) != 0) *W(ARG(0) + 88) = c->r[16];
            }
        }
        ARG(0) = c->r[16]; c->r[31] = bf; fin(c);
        ARG(0) = c->r[16]; c->r[31] = b18; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(08992CC8, effect_77_39) { effect_on_77(c, f_08992D68, 0x08992D20u, 0x39, 0x08992D38u, f_08992FC0, 0x08992D50u, 0x08992D58u, 0x08992D00u); }

/* (fighter): landed (0x08862004 set): state 11 (+7), grounded at the floor, 0x092E124B 30, 0x0886E3CC
 * (9, 16) for the owner and itself, 0x0886B68C (0x4F), move 0x17 and 0x0886DDCC; else 0x089A84DC. */
SFA_FUNC(089A7A18, land_e3cc_17) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    int land = c->r[2] != 0;
    ARG(0) = 0xB;
    if (land) {
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *H(c->r[16] + 20) = 0;
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        c->r[5] = 0x092E1228u;
        ARG(0) = 0x1E;
        *B(c->r[5] + 35) = (uint8_t)ARG(0);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 9; c->r[6] = 0x10; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 9; c->r[6] = 0x10; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x4F; f_0886B68C(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x17; f_088616EC(c);
        ARG(0) = c->r[16]; f_0886DDCC(c);
    } else { ARG(0) = c->r[16]; f_089A84DC(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887C614(Cpu *c);
void f_08992668(Cpu *c);
void f_089A84DC(Cpu *c);

/* (obj): with check set and at the floor (+132 - 32), state 5, grounded, 0x0887C614 and move 0x2F;
 * else with +77 set the state (+7) on and 0x0886B144 (0x4C), or 0x08861848 and 0x0886DDCC. */
static void land_2f_or_4c(Cpu *c, void (*check)(Cpu *), uint32_t bc, uint32_t bs, uint32_t bl,
                          uint32_t bm, uint32_t b18, uint32_t bd) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = bc; check(c);
    int land = 0;
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) += 0xFFFFFFE0u;
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] == 0) { *H(c->r[16] + 22) = (uint16_t)ARG(0); land = 1; }
    }
    if (land) {
        ARG(0) = 5;
        *H(c->r[16] + 20) = 0;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = bl; f_0887C614(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x2F; c->r[31] = bm; f_088616EC(c);
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 0x4C; c->r[31] = bs; f_0886B144(c);
        } else {
            ARG(0) = c->r[16]; c->r[31] = b18; f_08861848(c);
            ARG(0) = c->r[16]; c->r[31] = bd; f_0886DDCC(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): landed (0x08862004 set): the state (+7) on, grounded at the floor, 0x092E124B 30,
 * 0x0886E3CC (9, 8) for the owner and itself, 0x0886B68C (+194 + 0x47), move 0x15 and 0x0886DDCC;
 * else 0x089A84DC. */
SFA_FUNC(089A758C, land_e3cc_15) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; f_089A84DC(c); }
    else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        c->r[5] = 0x092E1228u;
        ARG(0) = 0x1E;
        *B(c->r[5] + 35) = (uint8_t)ARG(0);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 9; c->r[6] = 8; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 9; c->r[6] = 8; f_0886E3CC(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] += 0x47; f_0886B68C(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x15; f_088616EC(c);
        ARG(0) = c->r[16]; f_0886DDCC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with +75 negative the state (+7) on, airborne, a hop (x 1 against facing, y -0x2800,
 * +100 from the 0x08A9E870 table by +194), move 0x16 and 0x0886DDCC; else 0x089A84DC. */
SFA_FUNC(089A7638, hop_by_194) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) { ARG(0) = c->r[16]; f_089A84DC(c); }
    else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0xFFFFD800u;
        *B(c->r[16] + 73) = (uint8_t)c->r[5];
        *W(c->r[16] + 108) = ARG(0);
        *W(c->r[16] + 104) = 0;
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = 0x10000;
        if (c->r[5] != 0) ARG(0) = 0xFFFF0000u;
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = c->r[5] << 2;
        c->r[5] = 0x08A9E870u;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        ARG(0) = c->r[16];
        *W(c->r[16] + 100) = c->r[5];
        c->r[5] = 0x16; f_088616EC(c);
        ARG(0) = c->r[16]; f_0886DDCC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089926B0, land_2f_2668) { land_2f_or_4c(c, f_08992668, 0x089926C4u, 0x08992708u, 0x08992724u, 0x08992730u, 0x08992748u, 0x08992750u); }



void f_08822EAC(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886B880(Cpu *c);
void f_0886B954(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0899102C(Cpu *c);
void f_08997584(Cpu *c);
void f_089A84DC(Cpu *c);

/* (fighter): 0x08861848 and fn; landing (with +76 and 0x08862004) the state (+7) on, +82 15, at the
 * floor and move 0x5D; else with +77 set cleared and two 0x08822EAC (eff, 6 / 7) effects tied to
 * it. */
static void land_or_effects(Cpu *c, void (*fn)(Cpu *), uint32_t b18, uint32_t bf, uint32_t bg,
                            uint32_t bm, uint32_t eff, uint32_t be1, uint32_t be2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b18; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = bf; fn(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = bg; f_08862004(c);
        if (c->r[2] != 0) {
            ARG(0) = *B(c->r[16] + 7);
            c->r[6] = (uint32_t)S16(c->r[16] + 132);
            ARG(0) += 1;
            c->r[5] = 0xF;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *H(c->r[16] + 82) = (uint16_t)c->r[5];
            *B(c->r[16] + 73) = 0;
            ARG(0) = c->r[6] << 16;
            *W(c->r[16] + 20) = ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x5D; c->r[31] = bm; f_088616EC(c);
            goto done;
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = eff;
        c->r[5] = 6; c->r[31] = be1; f_08822EAC(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            *W(ARG(0) + 88) = c->r[16];
            ARG(0) = eff;
            c->r[5] = 7; c->r[31] = be2; f_08822EAC(c);
            ARG(0) = c->r[2];
            if (ARG(0) != 0) *W(ARG(0) + 88) = c->r[16];
        }
    }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): with +77 set cleared and 0x0886B68C (0x41): set, or with the owner's +698 clear, or
 * 0x0886B954 after 0x0886B880, the state (+7) on and move 3 (0x0886E3CC (9, 8) for owner and
 * itself first when not set); else 0x089A84DC. */
SFA_FUNC(089A80C0, hit_move3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0x41; f_0886B68C(c);
        if (c->r[2] != 0) goto step;
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 9; c->r[6] = 8; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 9; c->r[6] = 8; f_0886E3CC(c);
    }
    ARG(0) = (uint32_t)S8(c->r[17] + 698);
    if (ARG(0) == 0) goto step;
    ARG(0) = c->r[16]; f_0886B880(c);
    ARG(0) = c->r[16]; f_0886B954(c);
    if (c->r[2] != 0) goto step;
    ARG(0) = c->r[16]; f_089A84DC(c);
    goto done;
step:
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) = c->r[16];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = 3; f_088616EC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

SFA_FUNC(08990E9C, land_or_fx_39) { land_or_effects(c, f_0899102C, 0x08990EB0u, 0x08990EB8u, 0x08990ECCu, 0x08990F04u, 0x39, 0x08990F24u, 0x08990F40u); }

SFA_FUNC(089973F4, land_or_fx_44) { land_or_effects(c, f_08997584, 0x08997408u, 0x08997410u, 0x08997424u, 0x0899745Cu, 0x44, 0x0899747Cu, 0x08997498u); }



void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_08991B2C(Cpu *c);
void f_08997CB0(Cpu *c);

/* (fighter): fn once 0x08862004 is set or its target (+600) is not at state 1/0/8; else with +123 set
 * it is cleared and the +82 count down: at 0 fn, otherwise (or without +123) 0x08861848. */
static void target_wait_fn(Cpu *c, void (*fn)(Cpu *), uint32_t b0, uint32_t b1, uint32_t b2, uint32_t b3,
                           uint32_t b4, uint32_t b5) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 600);
    c->r[31] = b0; f_08862004(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = b1; fn(c); goto done; }
    ARG(0) = *B(c->r[17] + 4);
    c->r[5] = 1;
    {
        int ok = ARG(0) == c->r[5];
        if (ok) { ARG(0) = *B(c->r[17] + 5); ok = ARG(0) == 0; }
        if (ok) {
            ARG(0) = *B(c->r[17] + 6);
            c->r[5] = 8;
            ok = ARG(0) == c->r[5];
        }
        if (!ok) { ARG(0) = c->r[16]; c->r[31] = b2; fn(c); goto done; }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 123);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = b5; f_08861848(c); goto done; }
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    *B(c->r[16] + 123) = 0;
    ARG(0) -= 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = b3; fn(c); }
    else { ARG(0) = c->r[16]; c->r[31] = b4; f_08861848(c); }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

SFA_FUNC(08991A5C, target_wait_1b2c) { target_wait_fn(c, f_08991B2C, 0x08991A78u, 0x08991A88u, 0x08991AC0u, 0x08991AF8u, 0x08991B08u, 0x08991B18u); }

SFA_FUNC(08997BE0, target_wait_7cb0) { target_wait_fn(c, f_08997CB0, 0x08997BFCu, 0x08997C0Cu, 0x08997C44u, 0x08997C7Cu, 0x08997C8Cu, 0x08997C9Cu); }



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08861A14(Cpu *c);
void f_08862004(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886DFC4(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0899102C(Cpu *c);
void f_08997584(Cpu *c);
void f_089A84DC(Cpu *c);

/* (fighter): with +75 negative and +78 reaching 3 the state (+7) on, airborne, +78 -1, thrown back
 * (x ±7 with step ∓1/16 by facing, +100 4, y -0x6000) and move 0x64; else 0x08861848; then fn. */
static void hit_throw_64(Cpu *c, uint32_t bm, uint32_t b18, void (*fn)(Cpu *), uint32_t bf) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    int go = 0;
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 78);
        c->r[5] = 3;
        ARG(0) |= 1;
        c->r[6] = ARG(0) << 24;
        *B(c->r[16] + 78) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
        go = ARG(0) == c->r[5];
    }
    if (go) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = (uint8_t)c->r[5];
        ARG(0) = 0xFFFFFFFFu;
        c->r[5] = *B(c->r[16] + 11);
        *B(c->r[16] + 78) = (uint8_t)ARG(0);
        if (c->r[5] == 0) {
            ARG(0) = 0xFFF90000u;
            c->r[5] = 0xFFFFF000u;
        } else {
            ARG(0) = 0x70000;
            c->r[5] = 0x1000;
        }
        *W(c->r[16] + 96) = ARG(0);
        *W(c->r[16] + 104) = c->r[5];
        ARG(0) = 0x40000;
        c->r[5] = 0xFFFFA000u;
        *W(c->r[16] + 100) = ARG(0);
        *W(c->r[16] + 108) = c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = 0x64; c->r[31] = bm; f_088616EC(c);
    } else { ARG(0) = c->r[16]; c->r[31] = b18; f_08861848(c); }
    ARG(0) = c->r[16]; c->r[31] = bf; fn(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(08990DD8, hit_throw_64_102c) { hit_throw_64(c, 0x08990E74u, 0x08990E84u, f_0899102C, 0x08990E8Cu); }

/* (fighter): unless +77 is set, landed (0x08862004 set): the state (+7) on, +82 24, 0x092E124B 0x30,
 * grounded at the floor, 0x0886B68C (+194 * 2 + 0x80), move 0x56, 0x0886DFC4, 0x08861A14 (0x2E, 2)
 * and 0x0886E3CC (9, 5) for itself and the owner; else 0x08861848 and 0x0886DDCC. */
SFA_FUNC(08996DF8, land_e3cc_56) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    int land = 0;
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; f_08862004(c);
        land = c->r[2] != 0;
    }
    if (land) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0x18;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 82) = (uint16_t)c->r[5];
        c->r[5] = 0x092E1228u;
        ARG(0) = 0x30;
        *B(c->r[5] + 35) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) <<= 16;
        *W(c->r[16] + 20) = ARG(0);
        c->r[5] <<= 1;
        *B(c->r[16] + 73) = 0;
        c->r[5] += 0x80;
        ARG(0) = c->r[16]; f_0886B68C(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x56; f_088616EC(c);
        ARG(0) = c->r[16]; f_0886DFC4(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x2E; c->r[6] = 2; f_08861A14(c);
        ARG(0) = c->r[16];
        c->r[5] = 9; c->r[6] = 5; f_0886E3CC(c);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 9; c->r[6] = 5; f_0886E3CC(c);
    } else {
        ARG(0) = c->r[16]; f_08861848(c);
        ARG(0) = c->r[16]; f_0886DDCC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(08997330, hit_throw_64_7584) { hit_throw_64(c, 0x089973CCu, 0x089973DCu, f_08997584, 0x089973E4u); }

/* (fighter): landed (0x08862004 set): the state (+7) on, grounded at the floor, 0x092E124B 30,
 * 0x0886E3CC (9, 8) for the owner and itself, 0x0886B68C (+194 + 0x4A), move 0x17 (state 14 and
 * 0x15 for +194 2) and 0x0886DDCC; else 0x089A84DC. */
SFA_FUNC(089A7740, land_e3cc_17_15) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; f_089A84DC(c); }
    else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        c->r[5] = 0x092E1228u;
        ARG(0) = 0x1E;
        *B(c->r[5] + 35) = (uint8_t)ARG(0);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 9; c->r[6] = 8; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 9; c->r[6] = 8; f_0886E3CC(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] += 0x4A; f_0886B68C(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 2;
        int two = ARG(0) == c->r[5];
        ARG(0) = c->r[16];
        if (two) {
            ARG(0) = 0xE;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x15; f_088616EC(c);
        } else { c->r[5] = 0x17; f_088616EC(c); }
        ARG(0) = c->r[16]; f_0886DDCC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886B880(Cpu *c);
void f_0886B954(Cpu *c);
void f_0886E3CC(Cpu *c);

/* (obj): with +77 set it is cleared, 0x0886E3CC (9, 4) for itself and its owner, and 0x0886B68C
 * (0x84 the first time, +824 on, else 0x85): set gives state 5 and move 1; then 0x0886B880 and with
 * +824 set state 5 and move 1 when the owner's +698 is clear or 0x0886B954 is set; else 0x08861848. */
SFA_FUNC(089283BC, hit_count_m1) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 9; c->r[6] = 4; f_0886E3CC(c);
        ARG(0) = c->r[17];
        c->r[5] = 9; c->r[6] = 4; f_0886E3CC(c);
        ARG(0) = *W(c->r[16] + 824);
        int again = ARG(0) != 0;
        ARG(0) += 1;
        if (!again) {
            *W(c->r[16] + 824) = ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x84; f_0886B68C(c);
        } else {
            ARG(0) = c->r[16];
            c->r[5] = 0x85; f_0886B68C(c);
        }
        int set = c->r[2] != 0;
        ARG(0) = 5;
        if (set) goto step;
    }
    ARG(0) = c->r[16]; f_0886B880(c);
    ARG(0) = *W(c->r[16] + 824);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08861848(c); goto done; }
    ARG(0) = (uint32_t)S8(c->r[17] + 698);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; f_0886B954(c);
        int set = c->r[2] != 0;
        ARG(0) = 5;
        if (!set) { ARG(0) = c->r[16]; f_08861848(c); goto done; }
    }
    ARG(0) = 5;
step:
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 1; f_088616EC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886B880(Cpu *c);
void f_0886B954(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_089468FC(Cpu *c);
void f_08946C34(Cpu *c);
void f_08992FC0(Cpu *c);

/* The 089467EC/08946B24 hit step: when +77 is taken it is cleared, 0x0886E3CC (8, 16) for itself
 * and its owner and 0x0886B68C (mv, or mv + 1 once +824 is set): set gives fn; then 0x0886B880 and
 * with +824 set fn when the owner's +698 is clear or 0x0886B954 is set; otherwise 0x08861848. */
static void hit_824_fn(Cpu *c, int one, uint32_t mv, void (*fn)(Cpu *), uint32_t base) {
    c->r[29] -= 0x20;
    int take;
    if (one) {
        *W(c->r[29] + 16) = c->r[16];
        c->r[16] = ARG(0);
        c->r[5] = (uint32_t)S8(c->r[16] + 77);
        ARG(0) = 1;
        *W(c->r[29] + 20) = c->r[17];
        *W(c->r[29] + 24) = c->r[18];
        *W(c->r[29] + 28) = c->r[31];
        c->r[18] = *W(c->r[16] + 92);
        take = c->r[5] == ARG(0);
    } else {
        *W(c->r[29] + 24) = c->r[18];
        c->r[18] = *W(ARG(0) + 92);
        c->r[5] = (uint32_t)S8(ARG(0) + 77);
        *W(c->r[29] + 16) = c->r[16];
        *W(c->r[29] + 20) = c->r[17];
        *W(c->r[29] + 28) = c->r[31];
        c->r[16] = ARG(0);
        take = c->r[5] != 0;
    }
    if (take) {
        *B(c->r[16] + 77) = 0;
        uint32_t v = *W(c->r[16] + 824);
        if (one) c->r[5] = v; else ARG(0) = v;
        c->r[17] = mv + 1;
        if (v == 0) {
            if (!one) ARG(0) = 1;
            *W(c->r[16] + 824) = 1;
            c->r[17] = mv;
        }
        ARG(0) = c->r[16];
        c->r[5] = 8; c->r[6] = 0x10; c->r[31] = base + 0x50; f_0886E3CC(c);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 8; c->r[6] = 0x10; c->r[31] = base + 0x60; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = c->r[17]; c->r[31] = base + 0x6C; f_0886B68C(c);
        if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = base + 0xA0; fn(c); goto done; }
    }
    ARG(0) = c->r[16]; c->r[31] = base + 0x7C; f_0886B880(c);
    ARG(0) = *W(c->r[16] + 824);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = base + 0x90; f_08861848(c); goto done; }
    ARG(0) = (uint32_t)S8(c->r[18] + 698);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = base + 0xC8; fn(c); goto done; }
    ARG(0) = c->r[16]; c->r[31] = base + 0xD8; f_0886B954(c);
    ARG(0) = c->r[16];
    if (c->r[2] != 0) { c->r[31] = base + 0xE8; fn(c); }
    else { c->r[31] = base + 0xF8; f_08861848(c); }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* The 08992EB4/089991BC entrance: state 0 on and move 0x58; state 1 once +75 bit 7 is set, state 2
 * placed from 0x092E88B2 (+x_norm, or +x_5 for +196 5) facing `face` and move 0x59; state 2 the same
 * wait, state 3 and 0x0886163C (0x27); state 3 fn; waiting 0x08861848. */
static void entrance_steps(Cpu *c, uint32_t base, uint32_t k, uint32_t x_norm, uint32_t x_5, int face,
                           void (*fn)(Cpu *)) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1;
    if (ARG(0) == 0) {
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x58; c->r[31] = base + 0x30; f_088616EC(c);
        goto done;
    }
    {
        int one = ARG(0) == c->r[5];
        c->r[5] = 2;
        if (one) {
            c->r[5] = (uint32_t)S8(c->r[16] + 75) & 0x80;
            ARG(0) += 1;
            if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = base + 0x9C + k; f_08861848(c); goto done; }
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            c->r[5] = (uint32_t)S8(c->r[16] + 196);
            ARG(0) = x_norm;
            c->r[6] = 5;
            if (c->r[5] == c->r[6]) ARG(0) = x_5;
            c->r[5] = (uint32_t)S16(0x092E88A0u + 18);
            if (face) c->r[6] = 1;
            ARG(0) = c->r[5] + ARG(0);
            *H(c->r[16] + 18) = (uint16_t)ARG(0);
            *B(c->r[16] + 11) = face ? (uint8_t)c->r[6] : 0;
            ARG(0) = c->r[16];
            c->r[5] = 0x59; c->r[31] = base + 0x8C + k; f_088616EC(c);
            goto done;
        }
    }
    {
        int two = ARG(0) == c->r[5];
        c->r[5] = 3;
        if (two) {
            c->r[5] = (uint32_t)S8(c->r[16] + 75) & 0x80;
            ARG(0) += 1;
            if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = base + 0xDC + k; f_08861848(c); goto done; }
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x27; c->r[31] = base + 0xCC + k; f_0886163C(c);
            goto done;
        }
    }
    if (ARG(0) == c->r[5]) {
        ARG(0) = c->r[16]; c->r[31] = base + 0xF4 + k; fn(c);
        ARG(0) = c->r[16]; c->r[31] = base + 0xFC + k; f_08861848(c);
    }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089467EC, hit_824_68fc) { hit_824_fn(c, 1, 0x6D, f_089468FC, 0x089467ECu); }

SFA_FUNC(08946B24, hit_824_6c34) { hit_824_fn(c, 0, 0x6F, f_08946C34, 0x08946B24u); }

SFA_FUNC(08992EB4, entrance_left) { entrance_steps(c, 0x08992EB4u, 0, 0xE8, 0xA0, 0, f_08992FC0); }



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886A66C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0899102C(Cpu *c);
void f_0899302C(Cpu *c);
void f_089930FC(Cpu *c);
void f_0899311C(Cpu *c);
void f_08997584(Cpu *c);
void f_08999338(Cpu *c);
void f_08999408(Cpu *c);
void f_08999428(Cpu *c);

/* The 08990C6C/089971C4 grab: f1 on +77; with +75 negative 0x0886469C; with +123 1, f2 and
 * 0x0886A66C (0x6D) the grab starts (its partner +600 put in state 1/0/8/8 with +236 14,
 * +552/+194 2, both cleared at +196..+199), f3 (0x500), move 0x63, 0x0886DDCC and f4; otherwise
 * +123 cleared; then 0x08861848. */
static void grab_start(Cpu *c, uint32_t base, void (*f1)(Cpu *), void (*f2)(Cpu *), void (*f3)(Cpu *),
                       void (*f4)(Cpu *)) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 600);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = base + 0x28; f1(c); }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = base + 0x3C; f_0886469C(c); goto done; }
    ARG(0) = (uint32_t)S8(c->r[16] + 123);
    c->r[5] = 1;
    if (ARG(0) != c->r[5]) { ARG(0) = c->r[16]; c->r[31] = base + 0x58; f_08861848(c); goto done; }
    ARG(0) = c->r[16]; c->r[31] = base + 0x68; f2(c);
    {
        int ok = c->r[2] != 0;
        ARG(0) = c->r[16];
        if (ok) {
            c->r[5] = 0x6D; c->r[31] = base + 0x78; f_0886A66C(c);
            ok = c->r[2] != 0;
        }
        if (!ok) {
            *B(c->r[16] + 123) = 0;
            ARG(0) = c->r[16]; c->r[31] = base + 0x8C; f_08861848(c);
            goto done;
        }
    }
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 199) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 198) = 0;
    *B(c->r[16] + 197) = 0;
    *B(c->r[16] + 196) = 0;
    ARG(0) = 1;
    *B(c->r[17] + 4) = (uint8_t)ARG(0);
    ARG(0) = 8;
    *B(c->r[17] + 5) = 0;
    *B(c->r[17] + 6) = (uint8_t)ARG(0);
    c->r[5] = 0xE;
    *B(c->r[17] + 7) = (uint8_t)ARG(0);
    ARG(0) = 2;
    *B(c->r[17] + 236) = (uint8_t)c->r[5];
    *B(c->r[17] + 552) = (uint8_t)ARG(0);
    *B(c->r[17] + 194) = (uint8_t)ARG(0);
    *B(c->r[17] + 199) = 0;
    *B(c->r[17] + 198) = 0;
    *B(c->r[17] + 197) = 0;
    *B(c->r[17] + 196) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0x500; c->r[31] = base + 0xF4; f3(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x63; c->r[31] = base + 0x100; f_088616EC(c);
    ARG(0) = c->r[16]; c->r[31] = base + 0x108; f_0886DDCC(c);
    ARG(0) = c->r[16]; c->r[31] = base + 0x110; f4(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

SFA_FUNC(08990C6C, grab_start_a) { grab_start(c, 0x08990C6Cu, f_089930FC, f_0899311C, f_0899302C, f_0899102C); }

SFA_FUNC(089971C4, grab_start_b) { grab_start(c, 0x089971C4u, f_08999408, f_08999428, f_08999338, f_08997584); }



void f_08861848(Cpu *c);
void f_089283BC(Cpu *c);

/* One of two routines on x (a0) in a fresh 0x20 frame with ra at +16: `b` when take_b. */
static void ra20_pick(Cpu *c, int take_b, void (*a)(Cpu *), uint32_t ra_a, void (*b)(Cpu *), uint32_t ra_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    if (take_b) { c->r[31] = ra_b; b(c); }
    else { c->r[31] = ra_a; a(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (x): with +77 2 the step on and 0x089283BC, else 0x08861848. */
SFA_FUNC(08928378, flag77_2_pick) {
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    ARG(2) = 2;
    int two = ARG(1) == 2;
    if (two) { ARG(2) = *B(ARG(0) + 7) + 1; *B(ARG(0) + 7) = (uint8_t)ARG(2); }
    ra20_pick(c, two, f_08861848, 0x08928398u, f_089283BC, 0x089283B0u);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886DC78(Cpu *c);
void f_0887E14C(Cpu *c);
void f_08947420(Cpu *c);
void f_0894743C(Cpu *c);
void f_08947584(Cpu *c);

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

SFA_FUNC(08927F88, timer82_land_h) { timer82_land(c, 0x08927FE4u, 0x08927FB0u); }

/* (x): by +692 (4: 0x08947420, 5: 0x0894743C), then 0x08947584 and 0x08861848. */
SFA_FUNC(089473C0, mode692_run) {
    uint32_t x = frame_x_in(c);
    int32_t m = S8(x + 692);
    c->r[5] = m == 4 ? 4 : 5;
    if (m == 4) call_x(c, x, f_08947420, 0x089473E8u);
    else if (m == 5) call_x(c, x, f_0894743C, 0x08947400u);
    call_x(c, x, f_08947584, 0x08947408u);
    call_x(c, x, f_08861848, 0x08947410u);
    frame_x_out(c);
}

/* (x): a hit (+75) sets the step 1, clears +123 and takes action 2; else the +77 clear and
 * 0x08861848. */
SFA_FUNC(0895D378, hit_action_2) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in(c);
    if ((int32_t)c->r[5] < 0) {
        *B(x + 7) = 1;
        *B(x + 123) = 0;
        c->r[5] = 2;
        call_x(c, x, f_088616EC, 0x0895D3A8u);
    } else {
        if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x(c, x, f_0887E14C, 0x0895D3C8u); }
        call_x(c, x, f_08861848, 0x0895D3D0u);
    }
    frame_x_out(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0887E14C(Cpu *c);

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

SFA_FUNC(088F82C4, hit_launch_45) { hit_launch(c, 0x80000, 0x90000, 0x45, 0x088F8310u, 0x088F8330u, 0x088F8338u); }



void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0887E14C(Cpu *c);
void f_0892B188(Cpu *c);
void f_0896006C(Cpu *c);

/* One of two routines on x (a0) in a fresh 0x20 frame with ra at +16: `b` when take_b. */
static void ra20_pick_tails546(Cpu *c, int take_b, void (*a)(Cpu *), uint32_t ra_a, void (*b)(Cpu *), uint32_t ra_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    if (take_b) { c->r[31] = ra_b; b(c); }
    else { c->r[31] = ra_a; a(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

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

/* (x): with the step set the +82 timer down (0x0886469C at 0, else 0x08861848); without, a +77
 * sets the step 1 (0x0887E14C, 0x0892B188, +82 0x40), then 0x08861848. */
SFA_FUNC(0892B904, timer82_hit_or_flag) {
    c->r[5] = *B(ARG(0) + 7);
    uint32_t x = frame_x_in_tails546(c);
    if (c->r[5] != 0) {
        int32_t t = S16(x + 82) - 1;
        *H(x + 82) = (uint16_t)t;
        if ((int16_t)t == 0) call_x_tails546(c, x, f_0886469C, 0x0892B940u);
        else call_x_tails546(c, x, f_08861848, 0x0892B950u);
    } else {
        if (S8(x + 77) != 0) {
            *B(x + 7) = 1;
            *B(x + 77) = 0;
            call_x_tails546(c, x, f_0887E14C, 0x0892B974u);
            call_x_tails546(c, x, f_0892B188, 0x0892B97Cu);
            *H(x + 82) = 0x40;
        }
        call_x_tails546(c, x, f_08861848, 0x0892B98Cu);
    }
    frame_x_out_tails546(c);
}

/* (x): a hit (+75) sets the step 6, +828 7, +836 0 and runs 0x0896006C; else 0x08861848. */
SFA_FUNC(0895F7A8, hit_step6_turn) {
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    int hit = (int32_t)ARG(1) < 0;
    ARG(1) = 6;
    if (hit) {
        ARG(2) = 7;
        *B(ARG(0) + 7) = 6;
        *W(ARG(0) + 828) = 7;
        *W(ARG(0) + 836) = 0;
    }
    ra20_pick_tails546(c, !hit, f_0896006C, 0x0895F7D0u, f_08861848, 0x0895F7E4u);
}



void f_08861848(Cpu *c);
void f_0895FBA8(Cpu *c);
void f_0895FC34(Cpu *c);
void f_0895FCC4(Cpu *c);
void f_089600F4(Cpu *c);
void f_08960130(Cpu *c);

/* (x): a thrown object tied to its owner +92. After 0x08861848, +123 picks: negative ends it
 * (0x0895FBA8); positive starts the bounce (+591 -1, +836 0xFF, +840 2, +123 0, the owner's +127
 * from the height over the floor / 16 + 16) and counts +83 down, ending at -1 by 0x0895FC34.
 * Without +836 the +828 timer runs and at 0 turns +78 one step toward 0x089600F4's pick (then
 * 0x08960130). Then x / y move by +96 / +100 and 0x0895FCC4 runs. A 0x20 frame keeping s0 / s1. */
SFA_FUNC(0895F644, thrown_by_owner) {
    c->r[29] -= 0x20;
    uint32_t sp = c->r[29];
    *W(sp + 16) = c->r[16];
    *W(sp + 20) = c->r[17];
    *W(sp + 24) = c->r[31];
    uint32_t x = ARG(0);
    c->r[16] = x;
    uint32_t owner = *W(x + 92);
    c->r[17] = owner;
    f_08861848(c);
    int32_t pick = S8(x + 123);
    if (pick < 0) {
        ARG(0) = x; f_0895FBA8(c);
        goto out;
    }
    if (pick != 0) {
        c->r[5] = 0xFF;
        *B(x + 591) = 0xFF;
        *W(x + 836) = 0xFF;
        *W(x + 840) = 2;
        *B(x + 123) = 0;
        c->r[5] = (uint32_t)S16(x + 132);
        *B(owner + 127) = (uint8_t)(((S16(owner + 22) - (int32_t)c->r[5]) >> 4) + 0x10);
        c->r[6] = x + 0x52;
        int32_t t = S8(x + 83) - 1;
        c->r[5] = (uint32_t)t << 24;
        *B(x + 83) = (uint8_t)t;
        if ((int8_t)t < 0) {
            ARG(0) = x; f_0895FC34(c);
            goto out;
        }
    }
    if (*W(x + 836) == 0) {
        uint32_t t = *W(x + 828) - 1;
        *W(x + 828) = t;
        if (t == 0) {
            c->r[17] = (uint32_t)S8(x + 78);
            ARG(0) = x; f_089600F4(c);
            uint32_t want = c->r[2];
            c->r[5] = want;
            if (c->r[17] != (want & 0xFF)) {
                int32_t cur = S8(x + 78);
                c->r[5] = (int32_t)want < cur;
                *B(x + 78) = (uint8_t)(c->r[5] != 0 ? cur - 1 : cur + 1);
                c->r[5] = (uint32_t)S8(x + 78);
                ARG(0) = x; f_08960130(c);
            }
        }
    }
    c->r[6] = *W(x + 20);
    c->r[5] = *W(x + 100);
    *W(x + 16) += *W(x + 96);
    *W(x + 20) = c->r[6] + c->r[5];
    ARG(0) = x; f_0895FCC4(c);
out:
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[31] = *W(sp + 24);
    c->r[29] += 0x20;
}



#define HIT_RES 0x092E1228u

void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886B6A8(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887DD30(Cpu *c);
void f_0887E560(Cpu *c);
void f_08937744(Cpu *c);
void f_08946074(Cpu *c);

/* (fighter): 0x08937744 and ticked; once its animation ends +196 on, the result's +35 = 0x18, +77
   cleared, the part at +0x3A0 set moving (y -8.0, brake -0.5), the hit 0x3E + strength checked quickly
   and in full, and move 0x34. */
SFA_FUNC(08937518, hold_3e_burst) {
    gaddr o = ARG(0);
    ARG(0) = o; f_08937744(c);
    ARG(0) = o; f_08861848(c);
    if (S8(o + 75) < 0) {
        *B(o + 196) = (uint8_t)(S8(o + 196) + 1);
        *B(HIT_RES + 35) = 0x18;
        *B(o + 77) = 0;
        gaddr q = o + 0x3A0;
        *W(q + 16) = 0; *W(q + 8) = 0; *W(q + 12) = 0xFFF80000u; *W(q + 20) = 0xFFFF8000u;
        ARG(2) = 0xFFFF8000u;
        ARG(0) = o; ARG(1) = (uint32_t)(S8(o + 194) + 0x3E); f_0886B6A8(c);
        ARG(0) = o; ARG(1) = (uint32_t)(S8(o + 194) + 0x3E); f_0886B68C(c);
        ARG(0) = o; ARG(1) = 0x34; f_088616EC(c);
    }
}

/* (fighter): once its animation ends step 5, +73 = 1, +640 cleared, +824 = 2, 0x08946074 and move 0x14;
   before that on +77 = 0xF the hit 0x6B, +77 cleared, the result's +35 = 8 x strength + 0x3C,
   0x0886E3CC (8, 0x10) on both sides and 0x0887E560, then ticked. */
SFA_FUNC(089463A4, hold_6b) {
    gaddr o = ARG(0);
    if (S8(o + 75) < 0) {
        *B(o + 7) = 5; *B(o + 73) = 1; *B(o + 640) = 0; *W(o + 824) = 2;
        ARG(0) = o; f_08946074(c);
        ARG(0) = o; ARG(1) = 0x14; f_088616EC(c);
    } else {
        if (S8(o + 77) == 0xF) {
            ARG(0) = o; ARG(1) = 0x6B; f_0886B68C(c);
            *B(o + 77) = 0;
            *B(HIT_RES + 35) = (uint8_t)((S8(o + 194) << 3) + 0x3C);
            ARG(0) = o; ARG(1) = 8; ARG(2) = 0x10; f_0886E3CC(c);
            ARG(0) = *W(o + 92); ARG(1) = 8; ARG(2) = 0x10; f_0886E3CC(c);
            ARG(0) = o; f_0887E560(c);
        }
        ARG(0) = o; f_08861848(c);
    }
}

/* (fighter): ticked, 0x0886E3CC (7, 4) on +76; without +77 0x08937744 and, once the opponent's +22 is
   below its +132, 0x0886E3CC (8, 8) on it, +7 on, the result's +35 = 0x18, +196 cleared, the opponent
   set down (+20 / +16 cleared, +22 = +132, +698 = 1), 0x0887DD30 (0x43), the throw lands (0x43) and the
   part at +0x3A4 gets +5 on and +78 = 0x57. A frame keeping s0, s1. */
SFA_FUNC(089375B8, hold_43_drop) {
    gaddr o = ARG(0);
    uint32_t s0 = c->r[16], s1 = c->r[17], ra = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = s0; *W(c->r[29] + 20) = s1; *W(c->r[29] + 24) = ra;
    c->r[16] = o;
    ARG(0) = o; f_08861848(c);
    if (S8(o + 76) != 0) { ARG(0) = o; ARG(1) = 7; ARG(2) = 4; f_0886E3CC(c); }
    if (S8(o + 77) == 0) {
        ARG(0) = o; f_08937744(c);
        gaddr p = *W(o + 92); c->r[17] = p;
        if (S16(p + 22) < S16(p + 132)) {
            ARG(0) = p; ARG(1) = 8; ARG(2) = 8; f_0886E3CC(c);
            *B(o + 7) = (uint8_t)(*B(o + 7) + 1);
            *B(HIT_RES + 35) = 0x18;
            *B(o + 196) = 0;
            int16_t y = S16(p + 132);
            *H(p + 20) = 0; *H(p + 22) = (uint16_t)y; *H(p + 16) = 0; *B(p + 698) = 1;
            ARG(0) = o; ARG(1) = 0x43; f_0887DD30(c);
            ARG(0) = o; ARG(1) = 0x43; f_0886B144(c);
            gaddr q = *W(o + 0x3A0 + 4); c->r[16] = q;
            if (q != 0) { *B(q + 5) = (uint8_t)(*B(q + 5) + 1); *B(q + 78) = 0x57; }
        }
    }
    c->r[16] = s0; c->r[17] = s1; c->r[31] = ra; c->r[29] += 0x20;
}


#include "../object/step.h"

void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_08864740(Cpu *c);
void f_0886DB2C(Cpu *c);

static void call1(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void frame_in(Cpu *c, uint32_t *ra) { *ra = c->r[31]; c->r[29] -= 0x20; *W(c->r[29] + 16) = *ra; }

static void frame_out_crouch166(Cpu *c, uint32_t ra) { c->r[31] = ra; c->r[29] += 0x20; }

static void enter(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static int ended(gaddr o) { return S8(o + 75) < 0; }

/* (fighter): ended: crouching; else 0x0886DB2C and ticked. */
static void crouch_or_db2c(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter(c, o, sv);
    if (ended(o)) call1(c, o, f_08864740, b1);
    else { call1(c, o, f_0886DB2C, b2); call1(c, o, f_08861848, b3); }
    leave(c, sv);
}

/* (fighter): ended: crouching; else ticked. */
static void crouch_or_tick(Cpu *c, uint32_t b1, uint32_t b2) {
    gaddr o = ARG(0); uint32_t ra;
    frame_in(c, &ra);
    if (ended(o)) call1(c, o, f_08864740, b1);
    else call1(c, o, f_08861848, b2);
    frame_out_crouch166(c, ra);
}

SFA_FUNC(0892B66C, move_crouch_or_db2c_b66c) { crouch_or_db2c(c, 0x0892B68Cu, 0x0892B69Cu, 0x0892B6A4u); }

SFA_FUNC(08968C80, move_crouch_or_db2c_8c80) { crouch_or_db2c(c, 0x08968CA0u, 0x08968CB0u, 0x08968CB8u); }

SFA_FUNC(089A69E0, move_crouch_or_db2c_69e0) { crouch_or_db2c(c, 0x089A6A00u, 0x089A6A10u, 0x089A6A18u); }

SFA_FUNC(089A7278, move_crouch_or_db2c_7278) { crouch_or_db2c(c, 0x089A7298u, 0x089A72A8u, 0x089A72B0u); }

SFA_FUNC(089A7EC8, move_crouch_or_tick_7ec8) { crouch_or_tick(c, 0x089A7EE4u, 0x089A7EF8u); }

SFA_FUNC(089767B8, move_crouch80_or_db2c_67b8) { crouch_or_db2c(c, 0x089767E0u, 0x089767F0u, 0x089767F8u); }

/* (fighter): ended: crouching; else standing. */
SFA_FUNC(08996C08, move_crouch_else_stand) {
    gaddr o = ARG(0); uint32_t ra;
    frame_in(c, &ra);
    if (ended(o)) call1(c, o, f_08864740, 0x08996C24u);
    else call1(c, o, f_0886469C, 0x08996C38u);
    frame_out_crouch166(c, ra);
}

/* (fighter): ended (bit 7): the opponent released and crouching; else ticked. */
SFA_FUNC(089278AC, move_crouch_release_tick) {
    gaddr o = ARG(0); uint32_t ra;
    frame_in(c, &ra);
    if (S8(o + 75) & 0x80) { *B(*W(o + 92) + 543) = 5; call1(c, o, f_08864740, 0x089278D0u); }
    else call1(c, o, f_08861848, 0x089278E4u);
    frame_out_crouch166(c, ra);
}



void f_08861848(Cpu *c);
void f_08864740(Cpu *c);
void f_0886DB2C(Cpu *c);
void f_0894CBCC(Cpu *c);

static void call1_crouch167(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void frame_in_crouch167(Cpu *c, uint32_t *ra) { *ra = c->r[31]; c->r[29] -= 0x20; *W(c->r[29] + 16) = *ra; }

static void frame_out_crouch167(Cpu *c, uint32_t ra) { c->r[31] = ra; c->r[29] += 0x20; }

static void enter_crouch167(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_crouch167(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static int ended_crouch167(gaddr o) { return S8(o + 75) < 0; }

static void release_opponent(gaddr o) { *B(*W(o + 92) + 543) = 5; }

/* (fighter): ended_crouch167: the opponent released, turned round and crouching; else ticked. */
SFA_FUNC(08946314, move_release_turn_crouch) {
    gaddr o = ARG(0); uint32_t ra;
    frame_in_crouch167(c, &ra);
    if (ended_crouch167(o)) {
        release_opponent(o);
        *B(o + 11) = (uint8_t)(*B(o + 11) ^ 1);
        call1_crouch167(c, o, f_08864740, 0x08946348u);
    } else call1_crouch167(c, o, f_08861848, 0x0894635Cu);
    frame_out_crouch167(c, ra);
}

/* (fighter): ended_crouch167: the opponent released and crouching or standing (0x0894CBCC); else 0x0886DB2C and
   ticked. */
SFA_FUNC(0894A308, move_release_crouch_or_stand) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_crouch167(c, o, sv);
    if (ended_crouch167(o)) { release_opponent(o); call1_crouch167(c, o, f_0894CBCC, 0x0894A334u); }
    else { call1_crouch167(c, o, f_0886DB2C, 0x0894A344u); call1_crouch167(c, o, f_08861848, 0x0894A34Cu); }
    leave_crouch167(c, sv);
}



/* A call through a table of steps indexed by a byte: a0 the object, a1 the step, a2 the table. */
static void table_step(Cpu *c, gaddr o, gaddr table, uint32_t i) {
    gaddr fn = *W(table + i * 4);
    c->r[4] = o; c->r[5] = fn; c->r[6] = table;
    rt_call_indirect(c, fn);
}

/* (object): its step (+7) from 0x08A98AA8 when +192 is 2, otherwise from 0x08A98A74. */
SFA_FUNC(08998214, step_by_192) {
    gaddr o = ARG(0);
    c->r[29] -= 0x20;
    c->r[7] = 2;
    table_step(c, o, S8(o + 192) == 2 ? 0x08A98AA8u : 0x08A98A74u, *B(o + 7));
    c->r[29] += 0x20;
}



void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0898B0C8(Cpu *c);

static void call1_moves230(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void enter_moves230(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves230(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static void step_on_moves230(gaddr o) { *B(o + 7) = (uint8_t)(*B(o + 7) + 1); }

/* (fighter): step 0: 0x0898B0C8, +7 on, +262 = 1, the meter by 3 (1 with +836), 0x08837098, +840 cleared
   and move 0x18 + strength (0x48 with +836); later a frame flag clears +262, 0x0898B0C8 and standing once
   ended, else ticked. */
SFA_FUNC(0898B3C0, special_two_step) {
    gaddr o = ARG(0); uint32_t sv[2];
    uint32_t st = *B(o + 7);
    enter_moves230(c, o, sv);
    if (st == 0) {
        call1_moves230(c, o, f_0898B0C8, 0x0898B3E0u);
        step_on_moves230(o);
        uint32_t k = *W(o + 836);
        *B(o + 262) = 1;
        if (k == 0) call2(c, o, 3, f_0886CA2C, 0x0898B408u);
        else call2(c, o, 1, f_0886CA2C, 0x0898B41Cu);
        call1_moves230(c, o, f_08837098, 0x0898B424u);
        uint32_t k2 = *W(o + 836);
        *W(o + 840) = 0;
        int32_t s = S8(o + 194);
        if (k2 != 0) call2(c, o, (uint32_t)(s + 0x48) & 0xFFFF, f_088616EC, 0x0898B444u);
        else call2(c, o, (uint32_t)(s + 0x18) & 0xFFFF, f_088616EC, 0x0898B45Cu);
    } else {
        if (S8(o + 77) != 0) *B(o + 262) = 0;
        call1_moves230(c, o, f_0898B0C8, 0x0898B478u);
        if (S8(o + 75) & 0x80) call1_moves230(c, o, f_0886469C, 0x0898B490u);
        else call1_moves230(c, o, f_08861848, 0x0898B4A0u);
    }
    leave_moves230(c, sv);
}


void f_088370D8(Cpu *c);
void f_088616EC(Cpu *c);
void f_0886D468(Cpu *c);
void f_0887D144(Cpu *c);

static void call1_moves235(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void enter_moves235(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves235(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static void move(Cpu *c, gaddr o, uint32_t n, uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; f_088616EC(c);
}

/* the handler for the current step from `tab` */
static void by_step(Cpu *c, gaddr o, gaddr tab, uint32_t back) {
    uint32_t fn = *W(tab + ((uint32_t)*B(o + 7) << 2));
    ARG(0) = o; ARG(1) = fn; c->r[31] = back; rt_call_indirect(c, fn);
}

/* (fighter): the first time (+196) 0x0887D144, +824 cleared, the gain, 0x088370D8 and move strength +
   0x2B; after that the step's handler from 0x08A5FFC0. */
SFA_FUNC(08916398, once_start_2b) {
    gaddr o = ARG(0); uint32_t sv[2]; enter_moves235(c, o, sv);
    if (S8(o + 196) == 0) {
        *B(o + 196) = 1;
        call1_moves235(c, o, f_0887D144, 0x089163C0u);
        *B(o + 0x334 + 4) = 0;
        call1_moves235(c, o, f_0886D468, 0x089163D0u);
        call1_moves235(c, o, f_088370D8, 0x089163D8u);
        move(c, o, (uint32_t)(S8(o + 194) + 0x2B) & 0xFFFF, 0x089163ECu);
    } else by_step(c, o, 0x08A5FFC0u, 0x08916414u);
    leave_moves235(c, sv);
}



void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0898B0F0(Cpu *c);
void f_0898C640(Cpu *c);

static void call1_moves238(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2_moves238(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void enter_moves238(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves238(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* (fighter): step 0: step 1, +262 / +73 = 1, 0x0898C640, the meter by 3 (1 with +836), 0x08837098, +840
   cleared and move strength + 0x1B; later 0x0898B0F0, stopped (+262 cleared) once x would run backward,
   +73 cleared on +76, +262 on a frame flag, standing once ended, else ticked. */
SFA_FUNC(0898B4B0, dash_until_reverse) {
    gaddr o = ARG(0); uint32_t sv[2]; enter_moves238(c, o, sv);
    if (*B(o + 7) == 0) {
        *B(o + 7) = 1; *B(o + 262) = 1; *B(o + 73) = 1;
        call1_moves238(c, o, f_0898C640, 0x0898B4E4u);
        if (*W(o + 836) != 0) call2_moves238(c, o, 1, f_0886CA2C, 0x0898B50Cu);
        else call2_moves238(c, o, 3, f_0886CA2C, 0x0898B4FCu);
        call1_moves238(c, o, f_08837098, 0x0898B514u);
        int32_t s = S8(o + 194);
        *W(o + 840) = 0;
        call2_moves238(c, o, (uint32_t)(s + 0x1B) & 0xFFFF, f_088616EC, 0x0898B52Cu);
    } else {
        call1_moves238(c, o, f_0898B0F0, 0x0898B53Cu);
        int32_t v = (int32_t)*W(o + 96);
        if (*B(o + 11) == 0) v = -v;
        if (v < 0) { *B(o + 262) = 0; *W(o + 104) = 0; *W(o + 96) = 0; }
        if (S8(o + 76) != 0) *B(o + 73) = 0;
        if (S8(o + 77) != 0) *B(o + 262) = 0;
        if (S8(o + 75) & 0x80) call1_moves238(c, o, f_0886469C, 0x0898B598u);
        else call1_moves238(c, o, f_08861848, 0x0898B5A8u);
    }
    leave_moves238(c, sv);
}



void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886A530(Cpu *c);
void f_0886DB2C(Cpu *c);

static void call1_round157(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void enter_round157(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_round157(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static int ended_round157(gaddr o) { return S8(o + 75) < 0; }

/* Ended: 0x0886A530 and standing; else ticked. */
static void end_a530(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_round157(c, o, sv);
    if (ended_round157(o)) { call1_round157(c, o, f_0886A530, b1); call1_round157(c, o, f_0886469C, b2); }
    else call1_round157(c, o, f_08861848, b3);
    leave_round157(c, sv);
}

/* Ended: 0x0886A530 and standing; else 0x0886DB2C and ticked. */
static void end_a530_db2c(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3, uint32_t b4) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_round157(c, o, sv);
    if (ended_round157(o)) { call1_round157(c, o, f_0886A530, b1); call1_round157(c, o, f_0886469C, b2); }
    else { call1_round157(c, o, f_0886DB2C, b3); call1_round157(c, o, f_08861848, b4); }
    leave_round157(c, sv);
}

/* Ended (bit 7): standing; else ticked (only the return address kept). */
static void end80_round(Cpu *c, uint32_t b1, uint32_t b2) {
    gaddr o = ARG(0);
    uint32_t ra = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = ra;
    if (S8(o + 75) & 0x80) { c->r[31] = b1; f_0886469C(c); }
    else { c->r[31] = b2; f_08861848(c); }
    c->r[31] = ra;
    c->r[29] += 0x20;
}

/* Ended (bit 7): the opponent's (+92) +543 = 5 and standing; else 0x0886DB2C and ticked. */
static void end80_543(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_round157(c, o, sv);
    if (S8(o + 75) & 0x80) { *B(*W(o + 92) + 543) = 5; call1_round157(c, o, f_0886469C, b1); }
    else { call1_round157(c, o, f_0886DB2C, b2); call1_round157(c, o, f_08861848, b3); }
    leave_round157(c, sv);
}

SFA_FUNC(088EFBAC, move_end_a530_round_fbac) { end_a530(c, 0x088EFBCCu, 0x088EFBD4u, 0x088EFBE4u); }

SFA_FUNC(088F3BF4, move_end_a530_round_3bf4) { end_a530(c, 0x088F3C14u, 0x088F3C1Cu, 0x088F3C2Cu); }

SFA_FUNC(088F4FD4, move_end_a530_round_4fd4) { end_a530(c, 0x088F4FF4u, 0x088F4FFCu, 0x088F500Cu); }

SFA_FUNC(088F87E8, move_end_a530_round_87e8) { end_a530(c, 0x088F8808u, 0x088F8810u, 0x088F8820u); }

SFA_FUNC(08903E50, move_end_a530_round_3e50) { end_a530(c, 0x08903E70u, 0x08903E78u, 0x08903E88u); }

SFA_FUNC(088F8274, move_end_a530_or_db2c_8274) { end_a530_db2c(c, 0x088F8294u, 0x088F829Cu, 0x088F82ACu, 0x088F82B4u); }

SFA_FUNC(0890E3C0, move_end80_round_e3c0) { end80_round(c, 0x0890E3E0u, 0x0890E3F4u); }

SFA_FUNC(08916358, move_end80_round_6358) { end80_round(c, 0x08916378u, 0x0891638Cu); }

SFA_FUNC(0898B380, move_end80_round_b380) { end80_round(c, 0x0898B3A0u, 0x0898B3B4u); }

SFA_FUNC(08990A44, move_end80_543_0a44) { end80_543(c, 0x08990A74u, 0x08990A84u, 0x08990A8Cu); }



void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886A530(Cpu *c);
void f_0886DB2C(Cpu *c);

static void call1_round158(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void frame_in_round158(Cpu *c, uint32_t *ra) { *ra = c->r[31]; c->r[29] -= 0x20; *W(c->r[29] + 16) = *ra; }

static void frame_out_round158(Cpu *c, uint32_t ra) { c->r[31] = ra; c->r[29] += 0x20; }

static void enter_round158(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_round158(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static int ended_round158(gaddr o) { return S8(o + 75) < 0; }

static void release_opponent_round158(gaddr o) { *B(*W(o + 92) + 543) = 5; }

/* (fighter): ended_round158: the opponent released and standing; else ticked. */
static void end_release(Cpu *c, uint32_t b_end, uint32_t b_tick) {
    gaddr o = ARG(0);
    uint32_t ra;
    frame_in_round158(c, &ra);
    if (ended_round158(o)) { release_opponent_round158(o); call1_round158(c, o, f_0886469C, b_end); }
    else call1_round158(c, o, f_08861848, b_tick);
    frame_out_round158(c, ra);
}

/* (fighter): 0x0886DB2C; not ended_round158: ticked; else 0x0886A530 and standing. */
static void db2c_then(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3, uint32_t b4) {
    gaddr o = ARG(0);
    uint32_t sv[2];
    enter_round158(c, o, sv);
    call1_round158(c, o, f_0886DB2C, b1);
    if (!ended_round158(o)) call1_round158(c, o, f_08861848, b2);
    else { call1_round158(c, o, f_0886A530, b3); call1_round158(c, o, f_0886469C, b4); }
    leave_round158(c, sv);
}

/* (fighter): ended_round158: the opponent released and standing; else 0x0886DB2C and ticked. */
static void end_release_db2c(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3) {
    gaddr o = ARG(0);
    uint32_t sv[2];
    enter_round158(c, o, sv);
    if (ended_round158(o)) { release_opponent_round158(o); call1_round158(c, o, f_0886469C, b1); }
    else { call1_round158(c, o, f_0886DB2C, b2); call1_round158(c, o, f_08861848, b3); }
    leave_round158(c, sv);
}

/* (fighter): standing again, releasing the opponent if the animation has ended_round158. */
SFA_FUNC(0895EFFC, move_round_release) {
    gaddr o = ARG(0);
    uint32_t ra;
    frame_in_round158(c, &ra);
    if (ended_round158(o)) { release_opponent_round158(o); call1_round158(c, o, f_0886469C, 0x0895F01Cu); }
    else call1_round158(c, o, f_0886469C, 0x0895F030u);
    frame_out_round158(c, ra);
}

SFA_FUNC(089916F0, move_end_release_b) { end_release(c, 0x08991714u, 0x08991728u); }

SFA_FUNC(0899BC3C, move_db2c_then_end_b) { db2c_then(c, 0x0899BC50u, 0x0899BC64u, 0x0899BC74u, 0x0899BC7Cu); }

SFA_FUNC(08930FE4, move_end_release_db2c) { end_release_db2c(c, 0x08931010u, 0x08931020u, 0x08931028u); }

SFA_FUNC(0895D324, move_end_release_db2c_b) { end_release_db2c(c, 0x0895D350u, 0x0895D360u, 0x0895D368u); }



void f_08861848(Cpu *c);
void f_0886DDCC(Cpu *c);

/* The 0x20 frame these routines keep (the return address at +16, s0 at +16 / ra at +20 when s0 is kept). */
static void frame_out_shapes442(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_shapes442(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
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

SFA_FUNC(08947584, count_82_mark_08947584) { count_82_then_mark(c, 0x092E1228u, 11, f_08861848, 0x089475D4u); }

SFA_FUNC(08928188, two_tables_08928188) { two_tables_then(c, 192, 7, 0x2u, 0x08A6A55Cu, 0x089281C4u, 0x08A6A578u, 0x089281E4u, f_0886DDCC, 0x089281ECu); }



SFA_FUNC(088F8830, step_088F8830) { run_step(c, *B(ARG(0) + 7), 0x08A4971Cu, 5, 0x088F8858u); }

SFA_FUNC(089278F0, step_089278F0) { run_step(c, *B(ARG(0) + 7), 0x08A6A50Cu, 5, 0x08927918u); }

SFA_FUNC(08927BD0, step_08927BD0) { run_step(c, *B(ARG(0) + 7), 0x08A6A524u, 5, 0x08927BF8u); }

SFA_FUNC(08927DB0, step_08927DB0) { run_step(c, *B(ARG(0) + 7), 0x08A6A538u, 5, 0x08927DD8u); }

SFA_FUNC(08927E70, step_08927E70) { run_step(c, *B(ARG(0) + 7), 0x08A6A540u, 5, 0x08927E98u); }

SFA_FUNC(08927FF0, step_08927FF0) { run_step(c, *B(ARG(0) + 7), 0x08A6A54Cu, 5, 0x08928018u); }

SFA_FUNC(0892B6B4, step_0892B6B4) { run_step(c, *B(ARG(0) + 7), 0x08A6BDE4u, 5, 0x0892B6DCu); }

SFA_FUNC(08946468, step_08946468) { run_step(c, (uint32_t)S8(ARG(0) + 192), 0x08A76614u, 5, 0x08946490u); }

SFA_FUNC(0894670C, step_0894670C) { run_step(c, *B(ARG(0) + 7), 0x08A76630u, 5, 0x08946734u); }

SFA_FUNC(08946C9C, step_08946C9C) { run_step(c, *B(ARG(0) + 7), 0x08A7665Cu, 5, 0x08946CC4u); }

SFA_FUNC(0894727C, step_0894727C) { run_step(c, *B(ARG(0) + 6), 0x08A76698u, 5, 0x089472A4u); }

SFA_FUNC(0895F03C, step_0895F03C) { run_step(c, *B(ARG(0) + 7), 0x08A85BE4u, 5, 0x0895F064u); }

SFA_FUNC(0895F2E8, step_0895F2E8) { run_step(c, *B(ARG(0) + 7), 0x08A85C10u, 5, 0x0895F310u); }

SFA_FUNC(08990A9C, step_08990A9C) { run_step(c, *B(ARG(0) + 7), 0x08A96798u, 5, 0x08990AC4u); }

SFA_FUNC(08992AAC, step_08992AAC) { run_step(c, *B(ARG(0) + 6), 0x08A968D8u, 5, 0x08992AD4u); }

SFA_FUNC(08992C94, step_08992C94) { run_step(c, (uint32_t)S8(ARG(0) + 196), 0x08A9690Cu, 5, 0x08992CBCu); }

SFA_FUNC(08996C44, step_08996C44) { run_step(c, *B(ARG(0) + 7), 0x08A98968u, 5, 0x08996C6Cu); }

SFA_FUNC(08996FF4, step_08996FF4) { run_step(c, *B(ARG(0) + 7), 0x08A989B4u, 5, 0x0899701Cu); }

SFA_FUNC(08997FC4, step_08997FC4) { run_step(c, *B(ARG(0) + 7), 0x08A98A60u, 5, 0x08997FECu); }

SFA_FUNC(089A6A28, step_089A6A28) { run_step(c, *B(ARG(0) + 7), 0x08A9E7A0u, 5, 0x089A6A50u); }

SFA_FUNC(089A72C0, step_089A72C0) { run_step(c, *B(ARG(0) + 7), 0x08A9E824u, 5, 0x089A72E8u); }



/* (object): y moved by its speed; while the speed is negative, its change +108 = pull first. */
static uint32_t fall_with_pull(gaddr o, uint32_t pull) {
    uint32_t speed = *W(o + 100);
    if ((int32_t)speed < 0) *W(o + 108) = pull;
    *W(o + 20) += speed;
    uint32_t next = speed + *W(o + 108);
    *W(o + 100) = next;
    return next;
}

SFA_FUNC(08931038, fall_pull_5000) { fall_with_pull(ARG(0), 0xFFFFB000u); }

/* (object): x (+18) moved by +76, away from facing (+11 clear: to the left). */
SFA_FUNC(088F501C, nudge_x_by_76) {
    gaddr o = ARG(0);
    int32_t d = S8(o + 76);
    if (*B(o + 11) == 0) d = (int16_t)(-d);
    *H(o + 18) = (uint16_t)(S16(o + 18) + d);
}


/* (object): x (+16) and y (+20) moved by their speeds (+96 / +100), which change by +104 / +108. */
static void move_xy(gaddr o) {
    uint32_t vx = *W(o + 96), vy = *W(o + 100), ax = *W(o + 104), ay = *W(o + 108);
    *W(o + 16) += vx; *W(o + 20) += vy;
    *W(o + 96) = vx + ax; *W(o + 100) = vy + ay;
}

SFA_FUNC(089376A8, move_xy_e) { move_xy(ARG(0)); }
