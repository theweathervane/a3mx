/* A few characters' moving moves: dashes that throw sparks, back-steps, a rush that stops at a wall,
 * and a charge that is held and then released, with the computer's random timings for them.
 *
 * Calls here set only the arguments the PSP code sets and leave the other argument registers as they
 * are (`on`, `on2`): some of the callees pass them on further.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../guest_mem.h"

void f_08968A1C(Cpu *c); void f_089687E8(Cpu *c); void f_0898C268(Cpu *c); void f_08943F04(Cpu *c);
void f_0898C1B4(Cpu *c); void f_0898ACA8(Cpu *c);
void f_088F3720(Cpu *c);   /* (fighter): moved along its facing, then up or down */
void f_088F5DBC(Cpu *c);   /* (fighter, kind): a spark on it */
void f_08861848(Cpu *c);   /* (fighter): its animation ticked */
void f_0887C614(Cpu *c);   /* (fighter): the landing's sound */
void f_08821368(Cpu *c);   /* (): a random number */
void f_0886CA2C(Cpu *c);   /* (fighter, amount): the meter */
void f_08837098(Cpu *c);   /* (fighter): counts the move */
void f_088616EC(Cpu *c);   /* (fighter, n): its animation n */
void f_0896A34C(Cpu *c);   /* (fighter): moved up or down, then along its facing */
void f_08877258(Cpu *c);   /* (fighter, pattern): whether the computer goes for it, by its level */
void f_0898A874(Cpu *c);   /* (fighter): +824 from +76 */
void f_0886DB94(Cpu *c);   /* (fighter): the strength from the punches */
void f_0886DBE8(Cpu *c);   /* (fighter): the strength from the kicks */
void f_0886469C(Cpu *c);   /* (fighter): it stands */
void f_0898AE0C(Cpu *c);   /* (fighter): the routine its charge choice (+840) names */
void f_0898B0C8(Cpu *c); void f_0898B0F0(Cpu *c);   /* (fighter): sliding */
void f_0898C640(Cpu *c);   /* (fighter): its speeds by strength */

#define F_STEP         7
#define F_FACING       11
#define F_Y            22            /* s16 */
#define F_AIRBORNE     73
#define F_ANIM_ENDED   75            /* bit 7 */
#define F_MOVING       77            /* s8 */
#define F_TIMER        82            /* s16 */
#define F_RUSH_TIME    83            /* s8 */
#define F_OPPONENT     92
#define F_SPEED_X      96            /* a word, 16.16 */
#define F_SPEED_Y      100
#define F_BRAKE_X      104
#define F_BRAKE_Y      108
#define F_HIT_STOPPED  123
#define F_FLOOR        132           /* s16 */
#define F_STRENGTH     194
#define F_SPECIAL_FLAG 235
#define F_WALL         238           /* bit 0 / 1: a wall on that side */
#define F_262          262
#define F_CPU_BUTTONS  290           /* u16 */
#define F_IS_CPU       373
#define F_SHOTS_OUT    536
#define F_640          640
#define F_648          648
#define F_PRESSED      760           /* u16 */
#define F_CHARGE_OK    824           /* a word */
#define F_CHARGED      828           /* a word */
#define F_832          832
#define F_836          836
#define F_CHOICE       840           /* a word: which charged move */
#define F_REACH        508           /* s16 */

#define RANDOM_STRENGTHS 0x08A957F0u  /* four strengths to pick from */
#define CPU_PATTERN    0x08A952D4u
#define CPU_CHOICES    0x08A956C8u    /* 32 charged moves to pick from */
#define RUSH_SPEEDS    0x08A8B8BCu    /* a word by strength */
#define CPU_TIMINGS_A  0x08A762B8u    /* s8 by a random 0..3, into +828 */
#define CPU_TIMINGS_B  0x08A762BCu    /* into +832 */
#define CPU_TIMINGS_C  0x08A762C0u    /* into +836 */

/* A call that sets only the arguments given. */
static uint32_t on(Cpu *c, GuestFunc fn, gaddr a0) { ARG(0) = a0; fn(c); return c->r[2]; }
static uint32_t on2(Cpu *c, GuestFunc fn, gaddr a0, uint32_t a1) { ARG(0) = a0; ARG(1) = a1; fn(c); return c->r[2]; }

static void next_step(gaddr fighter, int by) { *B(fighter + F_STEP) = (uint8_t)(*B(fighter + F_STEP) + by); }
static int anim_ended(gaddr fighter) { return (S8(fighter + F_ANIM_ENDED) & 0x80) != 0; }

/* ---- dashes ------------------------------------------------------------------------------- */

/* (fighter): a dash: it moves; going backwards stops it (step 3); a heavy one throws a spark. */
SFA_FUNC(088F3548, dash_spark) {
    gaddr fighter = ARG(0);
    on(c, f_088F3720, fighter);
    if ((int32_t)*W(fighter + F_SPEED_X) < 0) {
        *B(fighter + F_STEP) = 3;
        *W(fighter + F_BRAKE_X) = 0;
        *W(fighter + F_SPEED_X) = 0;
    }
    if (S8(fighter + F_STRENGTH) == 2) on2(c, f_088F5DBC, fighter, 7);
    on(c, f_08861848, fighter);
}

/* (fighter): an air dash: a heavy one throws a spark (kind 7 rising, 8 falling); it moves, and lands
   on its floor (step 4), or goes on in the air while it is not moving on its own. */
SFA_FUNC(088F35A4, air_dash_spark) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_STRENGTH) == 2) on2(c, f_088F5DBC, fighter, (int32_t)*W(fighter + F_SPEED_Y) >= 0 ? 7 : 8);
    on(c, f_088F3720, fighter);
    int16_t floor = S16(fighter + F_FLOOR);
    if (floor >= S16(fighter + F_Y)) {
        *B(fighter + F_STEP) = 4;
        *B(fighter + F_AIRBORNE) = 0; *B(fighter + F_262) = 0; *B(fighter + F_SPECIAL_FLAG) = 0;
        *H(fighter + F_Y) = (uint16_t)floor;
        on(c, f_0887C614, fighter);
        on(c, f_08861848, fighter);
    } else if (S8(fighter + F_MOVING) == 0) {
        on(c, f_08861848, fighter);
    }
}

/* ---- back-steps and the rush -------------------------------------------------------------- */

/* (fighter): step 4, sliding back (4.0, slowing by 0.125). */
SFA_FUNC(08968A1C, slide_back_4) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = 4;
    *W(fighter + F_SPEED_X) = 0xFFFC0000u;
    *W(fighter + F_BRAKE_X) = 0x2000;
    *W(fighter + F_SPEED_Y) = 0;
    *W(fighter + F_BRAKE_Y) = 0;
}

/* (fighter): a random strength from the four. */
SFA_FUNC(0898C268, random_strength) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STRENGTH) = *B(RANDOM_STRENGTHS + (CALL0(f_08821368) & 3));
}

/* (fighter, distance): the computer's timings for its back-step: cleared; then on three rolls in four
   either fixed (when the opponent has a projectile out, or stands at least `distance` off) or three
   random picks. */
SFA_FUNC(08943F04, cpu_random_timing) {
    gaddr fighter = ARG(0);
    int distance = (int16_t)ARG(1);
    *W(fighter + F_836) = 0;
    *W(fighter + F_832) = 0;
    *W(fighter + F_CHARGED) = 0;
    if ((CALL0(f_08821368) & 3) == 0) return;
    if (*B(*W(fighter + F_OPPONENT) + F_SHOTS_OUT) != 0 || distance >= S16(fighter + F_REACH)) {
        *W(fighter + F_CHARGED) = 1;
        *W(fighter + F_836) = 0x46;
        return;
    }
    *W(fighter + F_836) = (uint32_t)(int32_t)S8(CPU_TIMINGS_C + (CALL0(f_08821368) & 3));
    *W(fighter + F_CHARGED) = (uint32_t)(int32_t)S8(CPU_TIMINGS_A + (CALL0(f_08821368) & 3));
    *W(fighter + F_832) = (uint32_t)(int32_t)S8(CPU_TIMINGS_B + (CALL0(f_08821368) & 3));
}

/* A back-step starts: the meter by 6, backwards at `speed`, its animation, and for the computer its
   timings with the distance. */
static void back_step(Cpu *c, gaddr fighter, uint32_t speed, uint32_t anim, uint32_t distance) {
    *B(fighter + F_640) = 1; *B(fighter + F_262) = 1; *B(fighter + F_STEP) = 1;
    on2(c, f_0886CA2C, fighter, 6);
    on(c, f_08837098, fighter);
    *W(fighter + F_SPEED_X) = speed;
    on2(c, f_088616EC, fighter, anim);
    if (S8(fighter + F_IS_CPU) != 0) on2(c, f_08943F04, fighter, distance);
}
SFA_FUNC(08943DF4, back_step_2f) { back_step(c, ARG(0), 0xFFFE8000u, 0x2F, 0x68); }
SFA_FUNC(08943E98, back_step_30) { back_step(c, ARG(0), 0xFFFF0000u, 0x30, 0x98); }

/* (fighter): a rush's hop: stopped by a hit it slides back; otherwise once it moves the hop ends (the
   next step, the rush's 10 frames, on the ground at the floor's height). */
SFA_FUNC(089687E8, hop_or_slide) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_HIT_STOPPED) != 0) { on(c, f_08968A1C, fighter); return; }
    if (S8(fighter + F_MOVING) != 0) {
        next_step(fighter, 1);
        *B(fighter + F_RUSH_TIME) = 0xA;
        *W(fighter + F_SPEED_Y) = 0;
        *B(fighter + F_AIRBORNE) = 1;
    }
    on(c, f_08861848, fighter);
}

/* (fighter): the rush: stopped by a hit, or with +648, it slides back; meeting a wall on its facing
   side it skips two steps; otherwise it runs for its time and then skips two steps. It moves. */
SFA_FUNC(089688CC, rush_wall) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_HIT_STOPPED) != 0) { on(c, f_08968A1C, fighter); return; }
    if (S8(fighter + F_WALL) & (int32_t)(*B(fighter + F_FACING) + 1)) {
        next_step(fighter, 2);
        on(c, f_0896A34C, fighter);
        return;
    }
    if (S8(fighter + F_648) != 0) { on(c, f_08968A1C, fighter); return; }
    int8_t left = (int8_t)(S8(fighter + F_RUSH_TIME) - 1);
    *B(fighter + F_RUSH_TIME) = (uint8_t)left;
    if (left == 0) next_step(fighter, 2);
    on(c, f_0896A34C, fighter);
}

/* (fighter): the rush starts: the meter by 6, its speed and animation by strength, then the hop. */
SFA_FUNC(08968758, rush_start) {
    gaddr fighter = ARG(0);
    next_step(fighter, 1);
    *B(fighter + F_262) = 1;
    on2(c, f_0886CA2C, fighter, 6);
    on(c, f_08837098, fighter);
    *B(fighter + F_HIT_STOPPED) = 0;
    int strength = S8(fighter + F_STRENGTH);
    *H(fighter + 20) = 0;
    *W(fighter + F_SPEED_Y) = 0; *W(fighter + F_BRAKE_X) = 0; *W(fighter + F_BRAKE_Y) = 0;
    *W(fighter + F_SPEED_X) = *W(RUSH_SPEEDS + ((uint32_t)strength << 2));
    on2(c, f_088616EC, fighter, (uint32_t)(strength + 8) & 0xFFFF);
    on(c, f_089687E8, fighter);
}

/* ---- the charge --------------------------------------------------------------------------- */

/* The computer's try, every so many frames (a random 0..15 between tries): 1 when it goes for it. */
static int cpu_tries(Cpu *c, gaddr fighter) {
    int16_t left = (int16_t)(S16(fighter + F_TIMER) - 1);
    *H(fighter + F_TIMER) = (uint16_t)left;
    if (left != 0) return 0;
    *H(fighter + F_TIMER) = (uint16_t)(CALL0(f_08821368) & 0xF);
    return on2(c, f_08877258, fighter, CPU_PATTERN) != 0;
}

/* (fighter): waiting to be charged: the computer charges when its try comes up (with a random
   strength); a player on a punch. */
SFA_FUNC(0898C1B4, charge_wait) {
    gaddr fighter = ARG(0);
    if (*W(fighter + F_CHARGED) != 0) return;
    if (S8(fighter + F_IS_CPU) != 0) {
        if (!cpu_tries(c, fighter)) return;
        *W(fighter + F_CHARGED) = 2;
        on(c, f_0898C268, fighter);
        on(c, f_0898A874, fighter);
    } else {
        if (*H(fighter + F_PRESSED) & 0x70) *W(fighter + F_CHARGED) = 2;
        on(c, f_0898A874, fighter);
        on(c, f_0886DB94, fighter);
    }
}

/* (fighter): which charged move: the computer picks one at random when its try comes up; a player by
   the button and the stick: a punch gives 4 (stick 1), 6 (6), 2 (2) or 1; a kick 5 (1), 7 (bit 3),
   8 (bit 2) or 3. */
SFA_FUNC(0898ACA8, charge_choice) {
    gaddr fighter = ARG(0);
    if (*W(fighter + F_CHOICE) != 0) return;
    if (S8(fighter + F_IS_CPU) != 0) {
        if (!cpu_tries(c, fighter)) return;
        *W(fighter + F_CHOICE) = *B(CPU_CHOICES + (CALL0(f_08821368) & 0x1F));
        on(c, f_0898C268, fighter);
        on(c, f_0898A874, fighter);
        return;
    }
    uint32_t buttons = *H(fighter + F_PRESSED);
    if ((buttons & 0x3F0) == 0) return;
    uint32_t stick = *H(fighter + F_CPU_BUTTONS), direction = stick & 0xF;
    if (buttons & 0x70) {
        *W(fighter + F_CHOICE) = direction == 1 ? 4 : direction == 6 ? 6 : direction == 2 ? 2 : 1;
        on(c, f_0898A874, fighter);
        on(c, f_0886DB94, fighter);
    } else {
        *W(fighter + F_CHOICE) = direction == 1 ? 5 : (stick & 8) ? 7 : (stick & 4) ? 8 : 3;
        on(c, f_0886DBE8, fighter);
    }
}

/* (fighter): a frame of the charge: the choice, the animation; at its end it stands, else the chosen
   routine once it moves, and the slide. */
SFA_FUNC(0898ABF4, charge_step) {
    gaddr fighter = ARG(0);
    on(c, f_0898ACA8, fighter);
    on(c, f_08861848, fighter);
    if (anim_ended(fighter)) { on(c, f_0886469C, fighter); return; }
    if (S8(fighter + F_MOVING) != 0) on(c, f_0898AE0C, fighter);
    on(c, f_0898B0C8, fighter);
}

/* (fighter): the charge held: once charged and moving (a move with bit 7 only when +824 allows it)
   it is released: the next step, its speeds and animation 0x2D on by strength; otherwise it stands at
   the animation's end, or the animation goes on. */
SFA_FUNC(0898C098, charge_release) {
    gaddr fighter = ARG(0);
    on(c, f_0898C1B4, fighter);
    on(c, f_0898B0F0, fighter);
    int release = 0;
    if (*W(fighter + F_CHARGED) != 0) {
        int moving = S8(fighter + F_MOVING);
        if (moving != 0) release = !(moving & 0x80) || *W(fighter + F_CHARGE_OK) != 0;
    }
    if (release) {
        next_step(fighter, 1);
        *B(fighter + F_262) = 1;
        on(c, f_0898C640, fighter);
        int strength = S8(fighter + F_STRENGTH);
        *W(fighter + F_CHARGED) = 0;
        on2(c, f_088616EC, fighter, (uint32_t)(strength + 0x2D) & 0xFFFF);
    } else if (anim_ended(fighter)) {
        on(c, f_0886469C, fighter);
    } else {
        on(c, f_08861848, fighter);
    }
}
