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
