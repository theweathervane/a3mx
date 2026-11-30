/* Move steps that end in standing again: each frame they tick the animation (or run a helper), and once
 * the animation is over (+75 below zero) or a wait runs out the fighter stands (0x0886469C), often after
 * 0x0886A530 or a turn to face the opponent. Before that most run 0x0886DB2C, and a cue may clear +262
 * (the move's hold on the fighter) or move it a little.
 *
 * Calls set only the arguments the PSP code sets; the rest are left as they are.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../guest_mem.h"

void f_08861848(Cpu *c);   /* (fighter): its animation ticked */
void f_0886469C(Cpu *c);   /* (fighter): standing again */
void f_0886A530(Cpu *c);   /* (fighter): before standing again after some moves */
void f_0886DB2C(Cpu *c);   /* (fighter): while the move lasts */
void f_0886163C(Cpu *c);   /* (fighter, n): its animation n */
void f_0887C614(Cpu *c);   /* (fighter): the landing's sound */
void f_088D3EC0(Cpu *c);   /* (part): its animation ticked */
void f_088D3A80(Cpu *c); void f_088D3140(Cpu *c); void f_088D2E04(Cpu *c);
void f_0890CC04(Cpu *c); void f_0890CC44(Cpu *c); void f_08917840(Cpu *c); void f_089120F0(Cpu *c);
void f_0891DE70(Cpu *c); void f_08911550(Cpu *c); void f_08916A60(Cpu *c); void f_08944018(Cpu *c);
void f_08999408(Cpu *c); void f_089A04D8(Cpu *c); void f_089B7598(Cpu *c);

#define F_STEP         7
#define F_FACING       11
#define F_X            16            /* a word, 16.16; the whole pixels at +18 */
#define F_Y            20            /* a word, 16.16; the whole pixels at +22 */
#define F_AIRBORNE     73
#define F_ANIM_ENDED   75            /* s8: below zero, the animation is over */
#define F_CUE_76       76            /* s8: a second cue */
#define F_CUE          77            /* s8: a frame's cue */
#define F_TIMER        82            /* s16 */
#define F_OPPONENT     92
#define F_SPEED_X      96
#define F_SPEED_Y      100
#define F_BRAKE_X      104
#define F_BRAKE_Y      108
#define F_FLOOR        132           /* s16 */
#define F_STRENGTH     194
#define F_262          262
#define F_IS_CPU       373
#define F_543          543
#define F_GAUGE_656    656
#define F_TOWARDS      697
#define F_MARK         0x334         /* +8 a count */

static void on(Cpu *c, GuestFunc f, gaddr fighter) { ARG(0) = fighter; f(c); }
static void tick(Cpu *c, gaddr fighter) { on(c, f_08861848, fighter); }
static void stand(Cpu *c, gaddr fighter) { on(c, f_0886469C, fighter); }
static int ended(gaddr fighter) { return S8(fighter + F_ANIM_ENDED) < 0; }
static void step_on(gaddr fighter) { *B(fighter + F_STEP) = (uint8_t)(*B(fighter + F_STEP) + 1); }
static void face_opponent(gaddr fighter) { *B(fighter + F_FACING) = *B(fighter + F_TOWARDS); }
/* 0x0886DB2C and ticked: what most of these do until they end. */
static void lasting(Cpu *c, gaddr fighter) { on(c, f_0886DB2C, fighter); tick(c, fighter); }
/* 0x0886A530 and standing. */
static void a530_stand(Cpu *c, gaddr fighter) { on(c, f_0886A530, fighter); stand(c, fighter); }

/* ---- from batch_round160 ---------------------------------------------------------------------------- */

/* (fighter): 0x0890CC44; in the air 0x0890CC04; down, at the floor with the landing's sound, +262
   cleared and standing. */
SFA_FUNC(0890A740, move_air_or_stand) {
    gaddr fighter = ARG(0);
    on(c, f_0890CC44, fighter);
    if (S16(fighter + F_FLOOR) < S16(fighter + F_Y + 2)) { on(c, f_0890CC04, fighter); return; }
    *B(fighter + F_AIRBORNE) = 0;
    on(c, f_0887C614, fighter);
    *B(fighter + F_262) = 0; *H(fighter + F_Y + 2) = (uint16_t)S16(fighter + F_FLOOR);
    stand(c, fighter);
}

/* (fighter): its mark's count runs down (+262 cleared as it passes 0); standing once the animation
   ends; then 0x0886DB2C and 0x08917840. */
SFA_FUNC(08915728, move_mark8_end) {
    gaddr fighter = ARG(0);
    int32_t left = S8(fighter + F_MARK + 8);
    *B(fighter + F_MARK + 8) = (uint8_t)(left - 1);
    if (left == 0) *B(fighter + F_262) = 0;
    if (ended(fighter)) stand(c, fighter);
    on(c, f_0886DB2C, fighter);
    on(c, f_08917840, fighter);
}

/* (part character): ticked; once the animation ends the opponent's +125 cleared and standing; else a
   cue (taken) runs 0x088D3140. */
SFA_FUNC(089C2288, part_end_or_flag_3140) {
    gaddr part = ARG(0), other = *W(part + F_OPPONENT);
    on(c, f_088D3EC0, part);
    if (ended(part)) { *B(other + 125) = 0; stand(c, part); }
    else if (S8(part + F_CUE) != 0) { *B(part + F_CUE) = 0; on(c, f_088D3140, part); }
}

/* (fighter): standing once the animation ends; else a cue moves it 2.0 along its facing, and ticked. */
SFA_FUNC(088EE514, move_end_or_step2) {
    gaddr fighter = ARG(0);
    if (ended(fighter)) { stand(c, fighter); return; }
    if (S8(fighter + F_CUE) != 0)
        *W(fighter + F_X) = *B(fighter + F_FACING) != 0 ? *W(fighter + F_X) + 0x20000 : *W(fighter + F_X) - 0x20000;
    tick(c, fighter);
}

/* (fighter): ticked; the +76 cue 1 (taken) turns it to the opponent, a cue (taken) clears +656;
   standing once the animation ends. */
SFA_FUNC(08921DB8, move_tick_turn_end) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE_76) == 1) { *B(fighter + F_CUE_76) = 0; face_opponent(fighter); }
    if (S8(fighter + F_CUE) != 0) { *B(fighter + F_CUE) = 0; *B(fighter + F_GAUGE_656) = 0; }
    if (ended(fighter)) stand(c, fighter);
}

/* (fighter): the wait runs down; at its end facing the opponent, 0x0886A530 and standing; else
   lasting. */
static void wait_face_end(Cpu *c) {
    gaddr fighter = ARG(0);
    int16_t left = (int16_t)(S16(fighter + F_TIMER) - 1);
    *H(fighter + F_TIMER) = (uint16_t)left;
    if (left == 0) { face_opponent(fighter); a530_stand(c, fighter); }
    else lasting(c, fighter);
}
SFA_FUNC(088F971C, move_timer_face_end) { wait_face_end(c); }
SFA_FUNC(08964EAC, move_timer_face_end_b) { wait_face_end(c); }

/* (fighter): 0x0890CC44; in the air 0x0890CC04; down, at the floor (+262 cleared) with the landing's
   sound and standing. */
SFA_FUNC(0890BD08, move_air_or_land_stand) {
    gaddr fighter = ARG(0);
    on(c, f_0890CC44, fighter);
    if (S16(fighter + F_FLOOR) < S16(fighter + F_Y + 2)) { on(c, f_0890CC04, fighter); return; }
    *H(fighter + F_Y + 2) = (uint16_t)S16(fighter + F_FLOOR);
    *B(fighter + F_262) = 0; *B(fighter + F_AIRBORNE) = 0; *H(fighter + F_Y) = 0;
    on(c, f_0887C614, fighter);
    stand(c, fighter);
}

/* (fighter): 0x089120F0; once the animation ends 0x0886A530 and standing; else lasting, with a cue
   clearing +262. */
SFA_FUNC(08912084, move_helper_end_or_flag) {
    gaddr fighter = ARG(0);
    on(c, f_089120F0, fighter);
    if (ended(fighter)) { a530_stand(c, fighter); return; }
    lasting(c, fighter);
    if (S8(fighter + F_CUE) != 0) *B(fighter + F_262) = 0;
}

/* (fighter): once the animation ends its x fraction cleared and standing; else a cue clears +262 with
   0x0886DB2C (without one 0x0891DE70), and ticked. */
SFA_FUNC(0891B928, move_end_or_flag_de70) {
    gaddr fighter = ARG(0);
    if (ended(fighter)) { *H(fighter + F_X) = 0; stand(c, fighter); return; }
    if (S8(fighter + F_CUE) != 0) { *B(fighter + F_262) = 0; on(c, f_0886DB2C, fighter); }
    else on(c, f_0891DE70, fighter);
    tick(c, fighter);
}

/* (fighter): landed: at the floor, +262 / +235 cleared, the landing's sound; the computer stands, a
   person steps on and ticks. */
SFA_FUNC(08963840, move_land_lock) {
    gaddr fighter = ARG(0);
    *B(fighter + F_262) = 0; *H(fighter + F_Y + 2) = (uint16_t)S16(fighter + F_FLOOR);
    *B(fighter + 235) = 0; *B(fighter + F_AIRBORNE) = 0;
    on(c, f_0887C614, fighter);
    if (S8(fighter + F_IS_CPU) != 0) { stand(c, fighter); return; }
    step_on(fighter);
    tick(c, fighter);
}

/* (fighter): once the animation ends 0x0886A530 and standing; else 0x08911550 while no cue, and
   ticked. */
SFA_FUNC(08910E6C, move_end_a530_or_1550) {
    gaddr fighter = ARG(0);
    if (ended(fighter)) { a530_stand(c, fighter); return; }
    if (S8(fighter + F_CUE) == 0) on(c, f_08911550, fighter);
    tick(c, fighter);
}

/* (fighter): the wait runs down; past it +262 cleared and 0x0886DB2C; standing once the animation
   ends, else ticked. */
SFA_FUNC(08926CA4, move_timer_db2c_end) {
    gaddr fighter = ARG(0);
    int16_t left = (int16_t)(S16(fighter + F_TIMER) - 1);
    *H(fighter + F_TIMER) = (uint16_t)left;
    if (left < 0) { *B(fighter + F_262) = 0; on(c, f_0886DB2C, fighter); }
    if (ended(fighter)) stand(c, fighter);
    else tick(c, fighter);
}

/* (fighter): ticked; standing once the animation ends; else without the +76 cue it walks along its
   facing. */
SFA_FUNC(08972C04, move_tick_end_or_walk) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (ended(fighter)) { stand(c, fighter); return; }
    if (S8(fighter + F_CUE_76) != 0) return;
    uint32_t speed = *W(fighter + F_SPEED_X);
    *W(fighter + F_X) += *B(fighter + F_FACING) != 0 ? speed : 0u - speed;
}

/* (part character): 0x088D3A80; cue 1 (taken) gives bank voice 0x15 (and 0x22 without +824), the
   next step, +820 / +824 cleared and a wait of 3. */
SFA_FUNC(089B6360, part_flag_voices) {
    gaddr part = ARG(0);
    on(c, f_088D3A80, part);
    if (S8(part + F_CUE) != 1) return;
    ARG(0) = part; ARG(1) = 0x15; f_088D2E04(c);
    if (*W(part + 824) == 0) { ARG(0) = part; ARG(1) = 0x22; f_088D2E04(c); }
    *B(part + F_CUE) = 0; *W(part + 820) = 0; *W(part + 824) = 0;
    step_on(part);
    *H(part + F_TIMER) = 3;
}

/* (fighter): at strength 2 in step 6 0x08916A60; else standing once the animation ends, else
   ticked. */
SFA_FUNC(089169EC, move_step6_or_end) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_STRENGTH) == 2 && *B(fighter + F_STEP) == 6) on(c, f_08916A60, fighter);
    else if (ended(fighter)) stand(c, fighter);
    else tick(c, fighter);
}

/* ---- from batch_round159 ---------------------------------------------------------------------------- */

/* (fighter): a cue (taken) starts the hold: step 2 and 0x08944018; else ticked. */
SFA_FUNC(08943FD8, move_flag_hold) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) == 0) { tick(c, fighter); return; }
    *B(fighter + F_STEP) = 2; *B(fighter + F_CUE) = 0;
    on(c, f_08944018, fighter);
}

/* (fighter): once the animation ends the opponent let go (+543 = 5; +262 cleared too with
   `clear_262`) and standing; else lasting. */
static void end_letting_go(Cpu *c, int clear_262) {
    gaddr fighter = ARG(0);
    if (!ended(fighter)) { lasting(c, fighter); return; }
    if (clear_262) *B(fighter + F_262) = 0;
    *B(*W(fighter + F_OPPONENT) + F_543) = 5;
    stand(c, fighter);
}
SFA_FUNC(0895E518, move_end_release_db2c_c) { end_letting_go(c, 0); }
SFA_FUNC(0896D540, move_end_release_db2c_d) { end_letting_go(c, 0); }
SFA_FUNC(08944870, move_end_release_262) { end_letting_go(c, 1); }
SFA_FUNC(08945264, move_end_release_262_b) { end_letting_go(c, 1); }

/* (fighter): a cue runs 0x08999408; then standing once the animation ends, else ticked. */
SFA_FUNC(089968F4, move_flag_helper_end) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) != 0) on(c, f_08999408, fighter);
    if (ended(fighter)) stand(c, fighter);
    else tick(c, fighter);
}

/* (fighter): the +76 cue 1 (taken) clears +262; standing once the animation ends, else ticked. */
SFA_FUNC(089A3B84, move_76_end_round) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE_76) == 1) { *B(fighter + F_CUE_76) = 0; *B(fighter + F_262) = 0; }
    if (ended(fighter)) stand(c, fighter);
    else tick(c, fighter);
}

/* (fighter): standing once the animation ends; else a negative cue clears +262, lasting, then
   `after`. */
static void end_or_cue_262(Cpu *c, GuestFunc after) {
    gaddr fighter = ARG(0);
    if (ended(fighter)) { stand(c, fighter); return; }
    if (S8(fighter + F_CUE) < 0) *B(fighter + F_262) = 0;
    lasting(c, fighter);
    if (after) on(c, after, fighter);
}
SFA_FUNC(089A3DD4, move_end_or_flag262_b) { end_or_cue_262(c, 0); }
SFA_FUNC(089A0350, move_end_or_flag262_mark) { end_or_cue_262(c, f_089A04D8); }
SFA_FUNC(0898FBF4, move_end80_or_flag262) { end_or_cue_262(c, 0); }

/* (part character): ticked; standing once the animation ends. The +76 cue 1 / 2 (taken) stops it with
   0x088D3140 (2 jumping it 41.0 back first); then a cue makes the next step a jump (6.0 along its
   facing and up, falling -0.25). */
SFA_FUNC(089C1FDC, part_dash_steps) {
    gaddr part = ARG(0);
    on(c, f_088D3EC0, part);
    if (ended(part)) { stand(c, part); return; }
    int32_t cue_76 = S8(part + F_CUE_76);
    if (cue_76 == 1) { *B(part + F_CUE_76) = 0; on(c, f_088D3140, part); }
    else if (cue_76 == 2) {
        *B(part + F_CUE_76) = 0; *W(part + F_SPEED_X) = 0xFFD70000u; *W(part + F_BRAKE_X) = 0;
        on(c, f_088D3140, part);
    }
    if (S8(part + F_CUE) == 0) return;
    *B(part + F_AIRBORNE) = 1;
    step_on(part);
    *W(part + F_SPEED_X) = *B(part + F_FACING) != 0 ? 0x60000u : 0u - 0x60000u;
    *W(part + F_BRAKE_X) = 0; *W(part + F_SPEED_Y) = 0x60000; *W(part + F_BRAKE_Y) = 0xFFFFC000u;
}

/* (fighter): 0x08911550; once the animation ends on the ground, 0x0886A530 and standing; else
   ticked. */
SFA_FUNC(089114F8, move_helper_end_a530) {
    gaddr fighter = ARG(0);
    on(c, f_08911550, fighter);
    if (!ended(fighter)) { tick(c, fighter); return; }
    *B(fighter + F_AIRBORNE) = 0;
    a530_stand(c, fighter);
}

/* (fighter): once the animation ends 0x0886A530 and standing; else lasting. */
SFA_FUNC(089117A8, move_end_a530_or_db2c_b) {
    gaddr fighter = ARG(0);
    if (ended(fighter)) a530_stand(c, fighter);
    else lasting(c, fighter);
}

/* (fighter): once the animation ends the wait runs down, then standing; ticked until then. */
SFA_FUNC(0896E1A4, move_end_wait_round) {
    gaddr fighter = ARG(0);
    int up = 0;
    if (ended(fighter)) {
        int16_t left = (int16_t)(S16(fighter + F_TIMER) - 1);
        *H(fighter + F_TIMER) = (uint16_t)left;
        up = left < 0;
    }
    if (up) stand(c, fighter);
    else tick(c, fighter);
}

/* (fighter): once the animation ends facing the opponent and standing; else lasting. */
SFA_FUNC(0897D2B8, move_end_face_round) {
    gaddr fighter = ARG(0);
    if (ended(fighter)) { face_opponent(fighter); stand(c, fighter); }
    else lasting(c, fighter);
}

/* (fighter): once the animation ends the landing's sound, 0x0886A530 and standing; else lasting. */
SFA_FUNC(0899FC38, move_end_cue_a530) {
    gaddr fighter = ARG(0);
    if (!ended(fighter)) { lasting(c, fighter); return; }
    on(c, f_0887C614, fighter);
    a530_stand(c, fighter);
}

/* (part character): 0x088D3A80; a cue (taken) moves it that many pixels along its facing; then
   0x089B7598. */
SFA_FUNC(089B6AB4, part_step_forward) {
    gaddr part = ARG(0);
    on(c, f_088D3A80, part);
    int32_t by = S8(part + F_CUE);
    if (by != 0) {
        int32_t x = S16(part + F_X + 2);
        *H(part + F_X + 2) = (uint16_t)(*B(part + F_FACING) != 0 ? x + by : x - by);
        *B(part + F_CUE) = 0;
    }
    on(c, f_089B7598, part);
}

/* (fighter): the +76 cue 1 (taken) clears +262; standing once the animation ends, else lasting. */
SFA_FUNC(088FDE94, move_76_end_or_db2c) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE_76) == 1) { *B(fighter + F_262) = 0; *B(fighter + F_CUE_76) = 0; }
    if (ended(fighter)) stand(c, fighter);
    else lasting(c, fighter);
}

/* (fighter): standing once the animation ends. Else the wait, when set, runs down: while it lasts
   only ticked; at its end (+262 cleared) or when never set, lasting. */
SFA_FUNC(0892B3B0, move_recover_timer_d) {
    gaddr fighter = ARG(0);
    if (ended(fighter)) { stand(c, fighter); return; }
    int32_t wait = S16(fighter + F_TIMER);
    if (wait != 0) {
        *H(fighter + F_TIMER) = (uint16_t)(wait - 1);
        if ((int16_t)(wait - 1) != 0) { tick(c, fighter); return; }
        *B(fighter + F_262) = 0;
    }
    lasting(c, fighter);
}
