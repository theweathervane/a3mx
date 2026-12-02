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

void f_08881F94(Cpu *c);   /* (fighter): a dust puff */

#define GAME           0x08E75910u
#define G_FRAME        59            /* s8: counts the frames */

/* (fighter): slides by its x step, slowed until it would turn back (then both cleared); while still
   sliding a dust puff every 8th frame. */
SFA_FUNC(0898B0F0, slide_slowing) {
    gaddr fighter = ARG(0);
    uint32_t v = *W(fighter + F_SPEED_X);
    if (v == 0) return;
    *W(fighter + 16) = *W(fighter + 16) + v;
    uint32_t slow = *W(fighter + F_BRAKE_X);
    v += slow;
    *W(fighter + F_SPEED_X) = v;
    if ((int32_t)(v ^ slow) >= 0) { *W(fighter + F_BRAKE_X) = 0; *W(fighter + F_SPEED_X) = 0; return; }
    if ((S8(GAME + G_FRAME) & 7) == 0) f_08881F94(c);
}

void f_088D3EC0(Cpu *c);   /* (part): an ending step ends the animation */
void f_088D3140(Cpu *c);   /* (part) */

#define F_FLIES        76            /* s8: a frame's flag */

/* (character): the part's step: a frame flag (+76, taken) sets the x step to 6.0 (flag 1) or 26.0 and
   runs 0x088D3140; once it stands still the next step in the air with a hop by strength (5.0 / 7.0 /
   9.0 along, 2.0 up, falling by 0x3000 / 0x2800 / 0x2400), along its facing. */
SFA_FUNC(089C14D0, part_flag_dash_hop) {
    gaddr part = ARG(0);
    static const uint32_t along[3] = { 0x50000, 0x70000, 0x90000 };
    static const uint32_t fall[3] = { 0xFFFFD000u, 0xFFFFD800u, 0xFFFFDC00u };
    f_088D3EC0(c);
    int32_t flag = S8(part + F_FLIES);
    if (flag != 0) {
        *W(part + F_SPEED_X) = flag == 1 ? 0x60000u : 0x1A0000u;
        *B(part + F_FLIES) = 0;
        ARG(0) = part; f_088D3140(c);
    }
    if (S8(part + F_MOVING) != 0) return;
    *B(part + F_STEP) = (uint8_t)(*B(part + F_STEP) + 1);
    *B(part + F_AIRBORNE) = 1;
    int32_t strength = S8(part + 194);
    *W(part + F_BRAKE_X) = 0;
    if (strength >= 0 && strength <= 2) {
        *W(part + F_SPEED_X) = along[strength]; *W(part + F_SPEED_Y) = 0x20000; *W(part + F_BRAKE_Y) = fall[strength];
    }
    if (*B(part + F_FACING) == 0) *W(part + F_SPEED_X) = 0u - *W(part + F_SPEED_X);
}

/* ---- a held charge let go into a rush, a charge that makes two sparks ---------------------------- */

void f_0886E3CC(Cpu *c);   /* (fighter, a, b): the shake */
void f_08822EAC(Cpu *c);   /* (list, kind): an object made */
void f_08822D2C(Cpu *c);   /* (fighter, list, n): an object made for it */
void f_08861900(Cpu *c);   /* (fighter): its frame shown */
void f_0887C408(Cpu *c);   /* (fighter, side, n): a voice */
void f_0896E990(Cpu *c);

#define BATTLE_AT      0x092E1228u
#define B_ROUND_OVER   7             /* s8 */
#define B_SLOWED       35
#define F_FRAME        28
#define F_GAUGE_74     74
#define F_FRAME_NO     76            /* s8 */
#define F_WAIT_52      0x52          /* s8 */
#define F_CHARGE       0x53          /* s8 */
#define F_MOVE_CHOICE  386
#define F_ANIMS        416
#define F_STOP_648     648
#define F_HELD_752     752           /* u16 */
#define F_PRESSED_760  760           /* u16 */
#define F_CHARGE_KEPT  0x390         /* +1 the gauge kept, +2 sparks made, +4 (u16) the button held */
#define F_TOWARDS      697
#define F_SIDE         337
#define SPARK_WAITS    0x08A8DFC8u   /* s8 by charge left, 8 by strength */

static void tick(Cpu *c, gaddr fighter) { ARG(0) = fighter; f_08861848(c); }

/* (fighter): ticked; while the round runs and its button is held (a person, no +648) the charge runs
   down with a shake and a spark (0x27 / 0xC) every 16 frames. Let go, run out or otherwise: the next
   step (facing the opponent with no choice made), +123 and the y speeds cleared, its strength's
   frame (+416's table +208) shown with the gauge kept, +0x52 = strength + 1, a rush (9.0 / 8.0 / 7.0
   by how soon it let go, plus 2.0 a strength, slowing 1/16), the charge 30 and voice 0x20C. */
SFA_FUNC(0896DB0C, move_charge_release_rush) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(BATTLE_AT + B_ROUND_OVER) == 0 && S8(fighter + F_STOP_648) == 0 && S8(fighter + F_IS_CPU) == 0
        && (*H(fighter + F_HELD_752) & *H(fighter + F_CHARGE_KEPT + 4)) != 0) {
        int8_t left = (int8_t)(S8(fighter + F_CHARGE) - 1);
        *B(fighter + F_CHARGE) = (uint8_t)left;
        if (left != 0) {
            ARG(0) = fighter; ARG(1) = 7; ARG(2) = 4; f_0886E3CC(c);
            if ((*B(fighter + F_CHARGE) & 0xF) == 0) {
                ARG(0) = 0x27; ARG(1) = 0xC; f_08822EAC(c);
                if (c->r[2] != 0) *W(c->r[2] + 88) = fighter;
            }
            return;
        }
    }
    *B(fighter + F_STEP) = (uint8_t)(*B(fighter + F_STEP) + 1);
    if (S8(fighter + F_MOVE_CHOICE) < 0) *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    *B(fighter + F_HIT_STOPPED) = 0; *W(fighter + F_BRAKE_Y) = 0; *W(fighter + F_SPEED_Y) = 0;
    *B(fighter + F_CHARGE_KEPT + 1) = (uint8_t)S8(fighter + F_GAUGE_74);
    gaddr frames = *W(*W(fighter + F_ANIMS) + 4) + ((uint32_t)S8(fighter + F_STRENGTH) << 3);
    *W(fighter + F_FRAME) = *W(frames + 208) + (uint32_t)(S8(fighter + F_FRAME_NO) * 10);
    ARG(0) = fighter; f_08861900(c);
    *B(fighter + F_GAUGE_74) = (uint8_t)S8(fighter + F_CHARGE_KEPT + 1);
    uint32_t left = *B(fighter + F_CHARGE);
    uint32_t speed = left < 30 ? 0x90000u : left < 60 ? 0x80000u : 0x70000u;
    *B(fighter + F_WAIT_52) = (uint8_t)(S8(fighter + F_STRENGTH) + 1);
    *W(fighter + F_SPEED_X) = speed + ((uint32_t)S8(fighter + F_STRENGTH) << 17);
    *W(fighter + F_BRAKE_X) = 0xFFFFF000u;
    *B(fighter + F_CHARGE) = 0x1E;
    ARG(0) = fighter; ARG(1) = (uint32_t)S8(fighter + F_SIDE); ARG(2) = 0x20C; f_0887C408(c);
}

/* (fighter): a person pressing anything takes one off the +0x52 wait. Once the animation ends the match
   is slowed 24 frames and two sparks (list 0x20: its strength, +255 = 5, +73 their number, +347 set,
   tied to it; the last with +3 = 1); then, while the round runs and 0x0896E990 agrees, the charge runs
   down and while it lasts a new wait by charge and strength and ticked; else the next step and
   animation 0x25. Ticked before the animation ends. */
SFA_FUNC(0896E7E0, move_charge_sparks_25) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_IS_CPU) == 0 && (*H(fighter + F_PRESSED_760) & 0x3FF) != 0)
        *B(fighter + F_WAIT_52) = (uint8_t)(S8(fighter + F_WAIT_52) - 1);
    if (S8(fighter + F_ANIM_ENDED) >= 0) { tick(c, fighter); return; }
    *B(BATTLE_AT + B_SLOWED) = 0x18;
    gaddr spark = 0;
    for (uint32_t i = 0; i < 2; i++) {
        ARG(0) = fighter; ARG(1) = 0x20; ARG(2) = 0; f_08822D2C(c);
        spark = c->r[2];
        if (spark == 0) continue;
        *B(spark + 346) = *B(fighter + F_STRENGTH);
        *B(spark + 255) = 5; *B(spark + F_AIRBORNE) = (uint8_t)S8(fighter + F_CHARGE_KEPT + 2); *B(spark + 347) = 1;
        *W(spark + 88) = fighter;
        *B(fighter + F_CHARGE_KEPT + 2) = (uint8_t)(S8(fighter + F_CHARGE_KEPT + 2) + 1);
    }
    if (spark != 0) *B(spark + 3) = 1;
    if (S8(BATTLE_AT + B_ROUND_OVER) == 0) {
        ARG(0) = fighter; f_0896E990(c);
        if (c->r[2] != 0) {
            int8_t left = (int8_t)(S8(fighter + F_CHARGE) - 1);
            *B(fighter + F_CHARGE) = (uint8_t)left;
            if (left != 0) {
                *B(fighter + F_WAIT_52) = (uint8_t)S8(SPARK_WAITS + (uint32_t)(int32_t)left + ((uint32_t)S8(fighter + F_STRENGTH) << 3));
                tick(c, fighter);
                return;
            }
        }
    }
    *B(fighter + F_STEP) = (uint8_t)(*B(fighter + F_STEP) + 1);
    ARG(0) = fighter; ARG(1) = 0x25; f_088616EC(c);
}


void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0898B0C8(Cpu *c);

static void frame_s0_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): when bit 7 of its +75 is set, 0x0886469C; else 0x08861848 then 0x0898B0C8 (0x20 frame). */
SFA_FUNC(0898AC58, land_by_75_high_b0c8) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; f_08861848(c);
        ARG(0) = c->r[16]; f_0898B0C8(c);
    }
    frame_s0_out(c);
}


void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_0886CA2C(Cpu *c);

static void frame_s0_out_tails444(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +7 one up, +262 = 1, 0x0886CA2C (fighter, 1), 0x08837098, then 0x088616EC (fighter, 0) (0x20 frame). */
SFA_FUNC(0898C3A4, up_262_ca2c_1_7098) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 262) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1;
    f_0886CA2C(c);
    ARG(0) = c->r[16]; f_08837098(c);
    ARG(0) = c->r[16]; c->r[5] = 0; f_088616EC(c);
    frame_s0_out_tails444(c);
}



void f_08861848(Cpu *c);
void f_0886B144(Cpu *c);
void f_0896A34C(Cpu *c);

static void frame_s0_out_tails445(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): when its +77 is set, step 2, 0x0886B144 (fighter, 0x65 + +194) and +262 cleared; else
 * 0x08861848 (0x20 frame). */
SFA_FUNC(0898C588, if_77_step_2_65) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; f_08861848(c);
    } else {
        ARG(0) = 2;
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        *B(c->r[16] + 7) = 2;
        c->r[5] += 0x65;
        ARG(0) = c->r[16];
        f_0886B144(c);
        *B(c->r[16] + 262) = 0;
    }
    frame_s0_out_tails445(c);
}

/* (fighter): 0x0896A34C; when its +77 is 2, +73, +262, +77 cleared and +7 one up; else 0x08861848 (0x20 frame). */
SFA_FUNC(0896897C, a34c_if_77_2_up) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0896A34C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 2;
    if (ARG(0) == c->r[5]) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 262) = 0;
        *B(c->r[16] + 77) = 0;
    } else {
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out_tails445(c);
}



void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0898B0F0(Cpu *c);

static void frame_s0_out_tails446(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +262 cleared when its +77 is set; 0x0898B0F0; then 0x0886469C when bit 7 of its +75 is
 * set, else 0x08861848 (0x20 frame). */
SFA_FUNC(0898C158, b0f0_then_by_75_high) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] != 0) *B(c->r[16] + 262) = 0;
    ARG(0) = c->r[16]; f_0898B0F0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_0886469C(c); }
    else { ARG(0) = c->r[16]; f_08861848(c); }
    frame_s0_out_tails446(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886A6D4(Cpu *c);

static void frame_s0_out_tails458(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848 unless bit 7 of its +75 is set; then when 0x0886A6D4 (fighter, 0x65 + +194) says
 * so, step 3, +82 = 2 and 0x088616EC (fighter, 0x27), else +7 one up and 0x088616EC (fighter, 1) (0x20
 * frame). */
SFA_FUNC(0898C3F8, by_75_a6d4_by_194_16ec_27_or_1) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails458(c); return; }
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] += 0x65; f_0886A6D4(c);
    int yes = c->r[2] != 0;
    ARG(0) = 3;
    if (yes) {
        c->r[5] = 2;
        *B(c->r[16] + 7) = 3;
        *H(c->r[16] + 82) = 2;
        ARG(0) = c->r[16]; c->r[5] = 0x27; f_088616EC(c);
    } else {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 1; f_088616EC(c);
    }
    frame_s0_out_tails458(c);
}



void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08864740(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0898B0C8(Cpu *c);
void f_0898C640(Cpu *c);

static void frame_s0_out_tails465(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): at its first step (+7 clear) 0x0898C640, +7 one up, +262 and +696 = 1, 0x0886CA2C
 * (fighter, 1), 0x08837098, +840 cleared and 0x088616EC (fighter, +194 + 0x3C); after that +262 cleared
 * when its +77 is set, 0x0898B0C8 and 0x08864740 once bit 7 of its +75 is set, else 0x08861848 (s0 kept,
 * 0x20 frame). */
SFA_FUNC(0898C2A4, first_c640_ca2c_or_b0c8_4740) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; f_0898C640(c);
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 262) = 1;
        *B(c->r[16] + 696) = 1;
        ARG(0) = c->r[16];
        c->r[5] = 1; f_0886CA2C(c);
        ARG(0) = c->r[16]; f_08837098(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        *W(c->r[16] + 840) = 0;
        c->r[5] = (ARG(0) + 0x3C) & 0xFFFF;
        ARG(0) = c->r[16]; f_088616EC(c);
        frame_s0_out_tails465(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) *B(c->r[16] + 262) = 0;
    ARG(0) = c->r[16]; f_0898B0C8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_08864740(c); }
    else { ARG(0) = c->r[16]; f_08861848(c); }
    frame_s0_out_tails465(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886E3CC(Cpu *c);

static void tail_s0_s1(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848 while its +77 is clear; with +77 positive +77 cleared, +82 one down,
 * 0x0886E3CC (fighter, 9, 6) and (its opponent (+92), 9, 6), 0x0886B68C (fighter, 0x64) and 0x08861848;
 * with bit 7 of +77 set, once +82 is zero +7 one up and 0x088616EC (fighter, 0x28), else 0x08861848 (s0,
 * s1 kept, 0x20 frame). */
SFA_FUNC(0898C4C4, by_77_e3cc_pair_b68c_64) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08861848(c); tail_s0_s1(c); return; }
    c->r[5] = ARG(0) & 0x80;
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    if (c->r[5] == 0) {
        ARG(0) -= 1;
        *B(c->r[16] + 77) = 0;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 9;
        c->r[6] = 6; f_0886E3CC(c);
        ARG(0) = c->r[17];
        c->r[5] = 9;
        c->r[6] = 6; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x64; f_0886B68C(c);
        ARG(0) = c->r[16]; f_08861848(c);
    } else if (ARG(0) != 0) {
        ARG(0) = c->r[16]; f_08861848(c);
    } else {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x28; f_088616EC(c);
    }
    tail_s0_s1(c);
}



void f_0898C690(Cpu *c);

/* An object's state handler (the table at tab by its +at, signed or not) called, then after. */
static void state_table(Cpu *c, uint32_t at, int sgn, uint32_t tab, uint32_t back,
                        void (*after)(Cpu *), uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = sgn ? (uint32_t)S8(c->r[16] + at) : *B(c->r[16] + at);
    c->r[5] = tab;
    ARG(0) <<= 2;
    ARG(0) += c->r[5];
    c->r[5] = *W(ARG(0));
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16];
    c->r[31] = back; rt_call_indirect(c, c->r[5]);
    ARG(0) = c->r[16]; c->r[31] = b2; after(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its state handler (0x08A957F4), then 0x0898C690. */
SFA_FUNC(0898C35C, state_table_57f4) { state_table(c, 7, 0, 0x08A957F4u, 0x0898C38Cu, f_0898C690, 0x0898C394u); }


void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0887E14C(Cpu *c);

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

/* (x): a hit (+75) sets the step 1 with the speeds (vx, vy, ax -0x8000, ay -0x6000) and action
 * `act`; else the +77 clear and 0x08861848. */
static void hit_launch(Cpu *c, uint32_t vx, uint32_t vy, uint32_t act, uint32_t ra_act, uint32_t ra_flag, uint32_t ra_run) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in(c);
    if ((int32_t)c->r[5] < 0) {
        *B(x + 7) = 1;
        *W(x + 96) = vx;
        *W(x + 104) = 0xFFFF8000u;
        *W(x + 100) = vy;
        *W(x + 108) = 0xFFFFA000u;
        c->r[5] = act;
        call_x(c, x, f_088616EC, ra_act);
    } else {
        if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x(c, x, f_0887E14C, ra_flag); }
        call_x(c, x, f_08861848, ra_run);
    }
    frame_x_out(c);
}

SFA_FUNC(088F369C, hit_launch_18) { hit_launch(c, 0xB0000, 0xA0000, 0x18, 0x088F36E8u, 0x088F3708u, 0x088F3710u); }


#include "../object/step.h"

void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886A530(Cpu *c);
void f_0886DB2C(Cpu *c);

static void call1(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void enter(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static int ended(gaddr o) { return S8(o + 75) < 0; }

/* Ended: 0x0886A530 and standing; else 0x0886DB2C and ticked. */
static void end_a530_db2c(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3, uint32_t b4) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter(c, o, sv);
    if (ended(o)) { call1(c, o, f_0886A530, b1); call1(c, o, f_0886469C, b2); }
    else { call1(c, o, f_0886DB2C, b3); call1(c, o, f_08861848, b4); }
    leave(c, sv);
}

/* Ended: standing; else 0x0886DB2C and ticked. */
static void end_db2c(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter(c, o, sv);
    if (ended(o)) call1(c, o, f_0886469C, b1);
    else { call1(c, o, f_0886DB2C, b2); call1(c, o, f_08861848, b3); }
    leave(c, sv);
}

SFA_FUNC(088F364C, move_end_a530_or_db2c_364c) { end_a530_db2c(c, 0x088F366Cu, 0x088F3674u, 0x088F3684u, 0x088F368Cu); }

SFA_FUNC(089689D4, move_end_or_db2c_89d4) { end_db2c(c, 0x089689F4u, 0x08968A04u, 0x08968A0Cu); }

