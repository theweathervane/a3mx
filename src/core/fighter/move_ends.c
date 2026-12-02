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


void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_08864740(Cpu *c);
void f_0887DD30(Cpu *c);
void f_088D2E04(Cpu *c);
void f_088D3EC0(Cpu *c);

/* (obj): 0x088D3EC0, then 0x0886469C once landed (+75 below zero) (0x20 frame, s0 the object). */
static void d3ec0_then_if_landed(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = back; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = back + 20; f_0886469C(c); }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with bit 7 of its +75 (landed), `landed`; otherwise 0x08861848 (0x20 frame). */
static void landed_or_go(Cpu *c, GuestFn landed, uint32_t back_go, uint32_t back_land) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75) & 0x80u;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) { c->r[31] = back_go; f_08861848(c); }
    else { c->r[31] = back_land; landed(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* Ends of routines with the object in s0 (0x20 frame; s1 kept too where named). */
SFA_FUNC(089B7238, tail_dd30_67_clear_77) {
    ARG(0) = c->r[16]; ARG(1) = 0x67;
    f_0887DD30(c);
    *B(c->r[16] + 77) = 0;
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

SFA_FUNC(089C2390, tail_2e04_2c_then_616ec) {
    ARG(0) = c->r[16]; ARG(1) = 0x2C;
    f_088D2E04(c);
    ARG(0) = c->r[16]; ARG(1) = 0;
    f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its +7 one up unless its +228 is set. */
SFA_FUNC(089C24E4, obj_7_up_unless_228) {
    ARG(1) = *W(ARG(0) + 228);
    if (ARG(1) != 0) return;
    ARG(1) = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
}

/* (obj): its +7 one up when its +228 record's +22 equals its own +132. */
SFA_FUNC(089C28DC, obj_7_up_when_22_is_132) {
    ARG(1) = *W(ARG(0) + 228);
    ARG(2) = (uint32_t)S16(ARG(0) + 132);
    ARG(1) = (uint32_t)S16(ARG(1) + 22);
    if (ARG(1) != ARG(2)) return;
    ARG(1) = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
}

SFA_FUNC(089B71D8, tail_2e04_twice_clear_77_b) {
    ARG(0) = c->r[16]; ARG(1) = 0x15;
    f_088D2E04(c);
    ARG(0) = c->r[16]; ARG(1) = 0x1E;
    f_088D2E04(c);
    *B(c->r[16] + 77) = 0;
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

SFA_FUNC(089C28A4, d3ec0_then_469c_b) { d3ec0_then_if_landed(c, 0x089C28B8u); }

/* (fighter): +7 = 5, speeds cleared but +108 = -0x5600, then 0x0886163C (fighter, 0x21) (0x20 frame). */
SFA_FUNC(08911C30, step_5_fall_then_6163c) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 7) = 5;
    *W(ARG(0) + 96) = 0;
    *W(ARG(0) + 104) = 0;
    ARG(1) = 0xFFFFAA00u;
    *W(ARG(0) + 100) = 0;
    *W(ARG(0) + 108) = 0xFFFFAA00u;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x21;
    f_0886163C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(08972EF0, landed_4740_or_go_a) { landed_or_go(c, f_08864740, 0x08972F10u, 0x08972F24u); }

SFA_FUNC(08972FF4, landed_4740_or_go_b) { landed_or_go(c, f_08864740, 0x08973014u, 0x08973028u); }

SFA_FUNC(089731FC, landed_4740_or_go_c) { landed_or_go(c, f_08864740, 0x0897321Cu, 0x08973230u); }

/* (fighter): with bit 7 of its +75 (landed), +11 takes +697 and 0x0886469C; otherwise 0x08861848
   (0x20 frame). */
SFA_FUNC(08911D80, landed_face_697_or_go) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75) & 0x80u;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) {
        ARG(2) = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 11) = (uint8_t)ARG(2);
        f_0886469C(c);
    } else {
        f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_088370D8(Cpu *c);
void f_088616EC(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886D468(Cpu *c);
void f_0886DB2C(Cpu *c);
void f_088D3EC0(Cpu *c);

/* (fighter): its +7 one up, then f1, f2 and 0x088616EC (fighter, n) (0x20 frame, s0). Two orders. */
static void step_up_two_then_616ec(Cpu *c, GuestFn f1, GuestFn f2, uint32_t n, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[31] = back; f1(c);
    ARG(0) = c->r[16]; c->r[31] = back + 8; f2(c);
    ARG(0) = c->r[16]; ARG(1) = n;
    c->r[31] = back + 20; f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): landed (+75 below zero), 0x0886469C; otherwise 0x0886DB2C and 0x088D3EC0 (0x20 frame, s0).
   Four copies. */
static void landed_469c_or_db2c_d3ec0(Cpu *c, uint32_t back_land, uint32_t back_air) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) { c->r[31] = back_land; f_0886469C(c); }
    else {
        c->r[31] = back_air; f_0886DB2C(c);
        ARG(0) = c->r[16]; c->r[31] = back_air + 8; f_088D3EC0(c);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089C23EC, step_up_d468_70d8_then_616ec) { step_up_two_then_616ec(c, f_0886D468, f_088370D8, 0x1F, 0x089C240Cu); }

SFA_FUNC(089C2CF0, landed_469c_or_db2c_d3ec0_b) { landed_469c_or_db2c_d3ec0(c, 0x089C2D10u, 0x089C2D20u); }



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_08864740(Cpu *c);
void f_0886A530(Cpu *c);
void f_0886DB2C(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_08917870(Cpu *c);

static void frame_out(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }
static void frame_s0_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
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
        f_08917870(c);
    }
    ARG(0) = c->r[16];
    f_08861848(c);
    frame_s0_out(c);
}

SFA_FUNC(0899FEC4, by_75_two_calls_c) { by_75_two_calls(c, 0x0899FEE4u, 0x0899FEFCu); }

/* (fighter): its count at +828 one down; while running, 0x088D3EC0; when out, +7 one up and
 * 0x088616EC (fighter, 0x19) (0x20 frame). */
SFA_FUNC(089B6BB0, count_828_then_up) {
    c->r[29] -= 0x20;
    ARG(2) = *W(ARG(0) + 828);
    *W(c->r[29] + 16) = c->r[31];
    ARG(2) -= 1;
    *W(ARG(0) + 828) = ARG(2);
    if (ARG(2) != 0) { f_088D3EC0(c); frame_out(c); return; }
    ARG(2) = *B(ARG(0) + 7) + 1u;
    ARG(1) = 0x19;
    *B(ARG(0) + 7) = (uint8_t)ARG(2);
    f_088616EC(c);
    frame_out(c);
}

/* (fighter): 0x088D3EC0, then when +75 is below zero, +7 one up and 0x088616EC (fighter, 0x2B) (0x20 frame). */
SFA_FUNC(089B7298, d3ec0_then_up_2b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x2B;
        f_088616EC(c);
    }
    frame_s0_out(c);
}

SFA_FUNC(08911008, a530_4740_by_75_a) { a530_4740_by_75_high(c, 0x08911030u, 0x08911048u); }

SFA_FUNC(08911BE0, a530_4740_by_75_b) { a530_4740_by_75_high(c, 0x08911C08u, 0x08911C20u); }

/* (fighter): 0x08861848, then when +77 is set, +7 one up, +77 cleared and +73 = 1 (0x20 frame). */
SFA_FUNC(0899FDB4, f61848_if_77_up_73) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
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



void f_088370D8(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886D468(Cpu *c);
void f_0887D144(Cpu *c);
void f_088D31AC(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_088D4094(Cpu *c);
void f_089C4CFC(Cpu *c);

static void frame_out_tails444(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails444(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): when 0x08862004 says so, +73 cleared, y (+20) its floor (+132) and 0x0886469C; else
 * 0x08861848 (0x20 frame). */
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

/* (fighter): +7 one up, +262 = 1, its count at +254 one down unless +80 is set, +696 and +235 cleared,
 * then 0x088616EC (fighter, k) (0x20 frame). Two copies. */
static void up_count_254_then(Cpu *c, uint32_t k, uint32_t back) {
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
    *B(ARG(0) + 696) = 0;
    *B(ARG(0) + 235) = 0;
    c->r[5] = k;
    c->r[31] = back; f_088616EC(c);
    frame_out_tails444(c);
}

SFA_FUNC(089B7540, land_if_62004_g) { land_if_62004_at(c, 0x089B7554u, 0x089B7564u, 0x089B7580u); }

/* (fighter): +7 one up, +194 = 2, 0x0886D468, 0x088370D8, then 0x088616EC (fighter, 0x20) (0x20 frame). */
SFA_FUNC(089C2538, up_kind_2_three_calls) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = 2;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 194) = 2;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[5] = 0x20; f_088616EC(c);
    frame_s0_out_tails444(c);
}

/* (fighter): 0x088D3EC0; then 0x088D31AC when its +77 is 1, else +7 one up (0x20 frame). */
SFA_FUNC(089C2988, d3ec0_then_31ac_or_up) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 1;
    if (ARG(0) != c->r[5]) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    } else {
        ARG(0) = c->r[16]; f_088D31AC(c);
    }
    frame_s0_out_tails444(c);
}

SFA_FUNC(088F97D4, step_1_502_four_calls) { step_1_502_four_calls_at(c, 0x088F97F8u); }

SFA_FUNC(08911D34, up_count_254_1a) { up_count_254_then(c, 0x1A, 0x08911D74u); }

/* (fighter): when bit 7 of its +75 is set 0x0886469C; else +7 one up when +123 is set, then
 * 0x08861848 (0x20 frame). */
SFA_FUNC(08972C74, up_by_123_or_469c) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) &= 0x80;
    if (ARG(1) != 0) { f_0886469C(c); frame_out_tails444(c); return; }
    ARG(1) = (uint32_t)S8(ARG(0) + 123);
    if (ARG(1) != 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
    }
    f_08861848(c);
    frame_out_tails444(c);
}

/* (fighter): 0x088D3EC0; unless its +77 is set, +237 cleared, +7 one up, 0x088D4094 and 0x089C4CFC (fighter, 0) (0x20 frame). */
SFA_FUNC(089C2490, d3ec0_unless_77_4cfc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 237) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; f_088D4094(c);
        ARG(0) = c->r[16]; c->r[5] = 0; f_089C4CFC(c);
    }
    frame_s0_out_tails444(c);
}

SFA_FUNC(089C32CC, land_if_62004_j) { land_if_62004_at(c, 0x089C32E0u, 0x089C3310u, 0x089C3300u); }



void f_088370D8(Cpu *c);
void f_088616EC(Cpu *c);
void f_08862004(Cpu *c);
void f_0886D468(Cpu *c);
void f_0887D144(Cpu *c);
void f_088D3558(Cpu *c);
void f_088D3EC0(Cpu *c);

static void frame_s0_out_tails445(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): (0x088D3EC0 first when `first`); when its byte +o is set, +7 one up, +237 = -1 and
 * 0x088D3558 (fighter, k5, k6); (0x088D3EC0 last otherwise) (0x20 frame). */
static void flag_up_237_3558(Cpu *c, int first, int o, uint32_t k5, uint32_t k6, uint32_t b_d3558, uint32_t b_d3ec0) {
    c->r[29] -= 0x20;
    if (!first) c->r[5] = (uint32_t)S8(ARG(0) + o);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    int set;
    if (first) {
        c->r[31] = b_d3ec0; f_088D3EC0(c);
        ARG(0) = (uint32_t)S8(c->r[16] + o);
        set = ARG(0) != 0;
    } else set = c->r[5] != 0;
    if (set) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 0xFFFFFFFFu;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 237) = 0xFF;
        ARG(0) = c->r[16]; c->r[5] = k5; c->r[6] = k6;
        c->r[31] = b_d3558; f_088D3558(c);
    }
    if (!first) { ARG(0) = c->r[16]; c->r[31] = b_d3ec0; f_088D3EC0(c); }
    frame_s0_out_tails445(c);
}

/* (fighter): +7 one up, +0x335 and +0x336 cleared, 0x0887D144, 0x0886D468, 0x088370D8, then
 * 0x088616EC (fighter, 0x24) (0x20 frame). */
SFA_FUNC(089118CC, up_clear_335_four_calls) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = c->r[16] + 0x334;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[5] + 1) = 0;
    *B(c->r[5] + 2) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0887D144(c);
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[5] = 0x24; f_088616EC(c);
    frame_s0_out_tails445(c);
}

SFA_FUNC(089C2588, if_77_d3558_then_d3ec0) { flag_up_237_3558(c, 0, 77, 0xFFFFFFECu, 0x2C, 0x089C25C4u, 0x089C25CCu); }

/* (fighter): 0x08862004; while its +100 is below zero, +7 one up and 0x088616EC (fighter, 0x25); else
 * 0x088D3EC0 (0x20 frame). */
SFA_FUNC(089C2C14, f2004_up_25_or_d3ec0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x25;
        f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; f_088D3EC0(c);
    }
    frame_s0_out_tails445(c);
}



void f_088616EC(Cpu *c);
void f_08862004(Cpu *c);
void f_0886AE04(Cpu *c);
void f_0886B144(Cpu *c);
void f_088D2E04(Cpu *c);
void f_088D3558(Cpu *c);
void f_088D3EC0(Cpu *c);

static void frame_out_tails446(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails446(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): when 0x0886AE04 (fighter, k) says so, +7 one up and 0x088616EC (fighter, kUp); else +7 = 2
 * and 0x088616EC (fighter, k2) (0x20 frame). */
static void ae04_up_or_step_2_at(Cpu *c, uint32_t k, uint32_t kUp, uint32_t k2, uint32_t b1, uint32_t bUp, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = k; c->r[31] = b1; f_0886AE04(c);
    int yes = c->r[2] != 0;
    ARG(0) = 2;
    if (yes) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = kUp; c->r[31] = bUp; f_088616EC(c);
    } else {
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16]; c->r[5] = k2; c->r[31] = b2; f_088616EC(c);
    }
    frame_s0_out_tails446(c);
}

/* (obj): one step of its flight, x (+16) by +96 its way (+11), y (+20) by +100, the speeds sped by
 * +104 and +108. */
SFA_FUNC(0899FF14, obj_fly_step_way) {
    ARG(3) = *B(ARG(0) + 11);
    ARG(2) = *W(ARG(0) + 16);
    ARG(1) = *W(ARG(0) + 96);
    ARG(2) = ARG(3) != 0 ? ARG(2) + ARG(1) : ARG(2) - ARG(1);
    *W(ARG(0) + 16) = ARG(2);
    ARG(2) = *W(ARG(0) + 104);
    ARG(3) = *W(ARG(0) + 20);
    ARG(1) += ARG(2);
    ARG(2) = *W(ARG(0) + 100);
    *W(ARG(0) + 96) = ARG(1);
    ARG(1) = *W(ARG(0) + 108);
    ARG(3) += ARG(2);
    *W(ARG(0) + 20) = ARG(3);
    ARG(1) = ARG(2) + ARG(1);
    *W(ARG(0) + 100) = ARG(1);
}

/* The end of a routine with the fighter in s0 (s0, s1 kept, 0x20 frame): 0x088D2E04 (s0, 0x15) and
 * (s0, 0x1E), +77 cleared; then when +73 is set and 0x08862004 says so, it lands (+73 cleared, y
 * +20 its floor +132). */
SFA_FUNC(089B748C, tail_2e04_twice_land) {
    ARG(0) = c->r[16]; c->r[5] = 0x15; f_088D2E04(c);
    ARG(0) = c->r[16]; c->r[5] = 0x1E; f_088D2E04(c);
    *B(c->r[16] + 77) = 0;
    ARG(0) = (uint32_t)S8(c->r[16] + 73);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; f_08862004(c);
        if (c->r[2] != 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            *B(c->r[16] + 73) = 0;
            ARG(0) <<= 16;
            *W(c->r[16] + 20) = ARG(0);
        }
    }
    tail_s0_s1(c);
}

/* (fighter): when its +77 is set, +7 one up and 0x0886B144 (fighter, 0x30 when +193 is set, else
 * 0x31); else 0x088D3EC0 (0x20 frame). */
SFA_FUNC(089C3184, if_77_up_b144_by_193) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) { f_088D3EC0(c); frame_out_tails446(c); return; }
    ARG(1) = *B(ARG(0) + 7);
    ARG(2) = (uint32_t)S8(ARG(0) + 193);
    ARG(1) += 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    if (ARG(2) != 0) { ARG(1) = 0x30; }
    else { ARG(1) = 0x31; }
    f_0886B144(c);
    frame_out_tails446(c);
}

SFA_FUNC(089C3224, ae04_5b_up_or_step_2) { ae04_up_or_step_2_at(c, 0x5B, 0x80, 0x2B, 0x089C323Cu, 0x089C3274u, 0x089C3254u); }

/* (fighter): when its +77 is set, +7 one up, +237 = -1, 0x088D3558 (fighter, 0x20, 0x60) and 0x088D2E04
 * (fighter, 0x10); then 0x088D3EC0 (0x20 frame). */
SFA_FUNC(089C2430, if_77_3558_2e04_d3ec0) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xFFFFFFFFu;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 237) = 0xFF;
        ARG(0) = c->r[16]; c->r[5] = 0x20; c->r[6] = 0x60; f_088D3558(c);
        ARG(0) = c->r[16]; c->r[5] = 0x10; f_088D2E04(c);
    }
    ARG(0) = c->r[16]; f_088D3EC0(c);
    frame_s0_out_tails446(c);
}



void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);

static void frame_out_tails447(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter): unless its +77 is set, +7 one up, in the air (+73 = 1) and its speeds set (+96 0x70000,
 * +104 -0x1000, +100 0x50000, +108 -0x8000); then 0x08861848 (0x20 frame). */
SFA_FUNC(08910EDC, unless_77_jump_70000) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        ARG(2) = 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        *B(ARG(0) + 73) = 1;
        ARG(1) = 0x70000;
        ARG(2) = 0xFFFFF000u;
        *W(ARG(0) + 96) = 0x70000;
        *W(ARG(0) + 104) = 0xFFFFF000u;
        ARG(1) = 0x50000;
        ARG(2) = 0xFFFF8000u;
        *W(ARG(0) + 100) = 0x50000;
        *W(ARG(0) + 108) = 0xFFFF8000u;
    }
    f_08861848(c);
    frame_out_tails447(c);
}

/* (fighter): 0x0886469C when bit 7 of its +75 is set; else, unless its +76 is set, x (+16) 0x30000
 * back from its way (+11), then 0x08861848 (0x20 frame). */
SFA_FUNC(08972CC8, by_75_469c_or_back_30000) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) &= 0x80;
    if (ARG(1) != 0) { f_0886469C(c); frame_out_tails447(c); return; }
    ARG(1) = (uint32_t)S8(ARG(0) + 76);
    if (ARG(1) == 0) {
        ARG(2) = *W(ARG(0) + 16);
        ARG(3) = *B(ARG(0) + 11);
        ARG(1) = ARG(3) != 0 ? 0xFFFD0000u : 0x30000u;
        ARG(1) = ARG(2) + ARG(1);
        *W(ARG(0) + 16) = ARG(1);
    }
    f_08861848(c);
    frame_out_tails447(c);
}

/* (fighter): 0x0886469C when bit 7 of its +75 is set; else, when its +77 is set, x (+16) 0x38000 its way
 * (+11), then 0x08861848 (0x20 frame). */
SFA_FUNC(088EE57C, by_75_469c_or_step_x_38000) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) { f_0886469C(c); frame_out_tails447(c); return; }
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    if (ARG(1) != 0) {
        ARG(3) = *B(ARG(0) + 11);
        ARG(2) = *W(ARG(0) + 16);
        ARG(1) = 0x38000;
        ARG(1) = ARG(3) != 0 ? ARG(2) + ARG(1) : ARG(2) - ARG(1);
        *W(ARG(0) + 16) = ARG(1);
    }
    f_08861848(c);
    frame_out_tails447(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886DB2C(Cpu *c);
void f_088D2DBC(Cpu *c);
void f_088D35D0(Cpu *c);
void f_088D36D0(Cpu *c);
void f_088D3960(Cpu *c);
void f_088D3EC0(Cpu *c);

static void frame_s0_out_tails450(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x088D3EC0; x (+18) moved by +76 its way (+11) once (+76 cleared); then 0x0886469C when
 * bit 7 of its +75 is set (0x20 frame). */
SFA_FUNC(089B72E0, d3ec0_x_by_76_469c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) != 0) {
        c->r[6] = *B(c->r[16] + 11);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = c->r[6] != 0 ? c->r[5] + ARG(0) : c->r[5] - ARG(0);
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        *B(c->r[16] + 76) = 0;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; f_0886469C(c); }
    frame_s0_out_tails450(c);
}

/* (fighter): 0x088D3EC0, 0x08862004 and 0x088D35D0; when that answers 1, +73 cleared, +7 one up,
 * 0x088D36D0, 0x088616EC (fighter, 0x22), 0x088D2DBC and 0x088D3960 (fighter, 0, 0) (0x20 frame). */
SFA_FUNC(089C2828, d35d0_1_up_landing_22) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = c->r[16]; f_08862004(c);
    ARG(0) = c->r[16]; f_088D35D0(c);
    ARG(0) = 1;
    if (c->r[2] == 1) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; f_088D36D0(c);
        ARG(0) = c->r[16]; c->r[5] = 0x22; f_088616EC(c);
        ARG(0) = c->r[16]; f_088D2DBC(c);
        ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0; f_088D3960(c);
    }
    frame_s0_out_tails450(c);
}

/* (fighter): its count at +0x33C one down (+262 cleared when it runs out); then 0x0886469C when bit 7
 * of its +75 is set, else 0x0886DB2C and 0x08861848 (0x20 frame). */
SFA_FUNC(08915A40, count_33c_by_75_469c) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x334;
    c->r[6] = (uint32_t)S8(c->r[5] + 8);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] - 1;
    c->r[6] = ARG(0) << 24;
    *B(c->r[5] + 8) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) *B(c->r[16] + 262) = 0;
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_0886469C(c); }
    else {
        ARG(0) = c->r[16]; f_0886DB2C(c);
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out_tails450(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);

static void frame_s0_out_tails452(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08862004; when it says so, +7 one up, it lands (y +22 its floor +132, +73 cleared) and
 * 0x088616EC (fighter, 0x24 when its +78 is 1, else 0x25); otherwise 0x08861848 (0x20 frame). */
SFA_FUNC(088F9B30, f2004_land_16ec_24_25) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails452(c); return; }
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    *B(c->r[16] + 73) = 0;
    c->r[5] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = 0x25;
    c->r[6] = 1;
    if (c->r[5] == 1) ARG(0) = 0x24;
    c->r[5] = ARG(0) & 0xFFFF;
    ARG(0) = c->r[16]; f_088616EC(c);
    frame_s0_out_tails452(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887FD2C(Cpu *c);
void f_088D2DBC(Cpu *c);
void f_088D35D0(Cpu *c);
void f_088D36D0(Cpu *c);
void f_088D3960(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_08913018(Cpu *c);

static void frame_s0_out_tails453(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08862004 and 0x088D35D0; when that answers 1, +73 cleared, +7 one up, 0x088D36D0,
 * 0x088D2DBC, 0x088D3960 (fighter, 0, 0) and 0x088616EC (fighter, k), +262 cleared after it when
 * asked; else 0x088D3EC0 (0x20 frame). Two copies. */
static void f35d0_land_up_16ec_at(Cpu *c, uint32_t k, int clear262, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b[0]; f_08862004(c);
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_088D35D0(c);
    ARG(0) = 1;
    if (c->r[2] != 1) { ARG(0) = c->r[16]; c->r[31] = b[6]; f_088D3EC0(c); frame_s0_out_tails453(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 73) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = b[2]; f_088D36D0(c);
    ARG(0) = c->r[16]; c->r[31] = b[3]; f_088D2DBC(c);
    ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0; c->r[31] = b[4]; f_088D3960(c);
    ARG(0) = c->r[16]; c->r[5] = k; c->r[31] = b[5]; f_088616EC(c);
    if (clear262) *B(c->r[16] + 262) = 0;
    frame_s0_out_tails453(c);
}

SFA_FUNC(089C2C6C, f35d0_land_up_16ec_26) {
    static const uint32_t b[7] = { 0x089C2C80u, 0x089C2C88u, 0x089C2CACu, 0x089C2CB4u, 0x089C2CC4u, 0x089C2CD0u, 0x089C2CE0u };
    f35d0_land_up_16ec_at(c, 0x26, 0, b);
}

/* (fighter): when its +77 is set, +7 one up, +237 = 1 when +81 is set (else -1) and 0x0887FD2C
 * (fighter, 0, 0x5C); then 0x08861848 (0x20 frame). */
SFA_FUNC(08911928, if_77_up_fd2c_5c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails453(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S8(c->r[16] + 81);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] != 0 ? 1 : 0xFFFFFFFFu;
    *B(c->r[16] + 237) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0;
    c->r[6] = 0x5C; f_0887FD2C(c);
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails453(c);
}

/* (fighter): 0x08913018; once y (+22) is below its floor (+132), +7 one up, it lands (y +20 the floor,
 * +73 cleared), 0x0887C614 and 0x088616EC (fighter, 0x37 + +194); else 0x08861848 (0x20 frame). */
SFA_FUNC(08911B64, f3018_land_c614_16ec_37) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08913018(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails453(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) <<= 16;
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *W(c->r[16] + 20) = ARG(0);
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16]; f_0887C614(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x37) & 0xFFFF; f_088616EC(c);
    frame_s0_out_tails453(c);
}



void f_088616EC(Cpu *c);
void f_0886AE04(Cpu *c);

static void frame_s0_out_tails454(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): when 0x0886AE04 (fighter, 0x66) says so, +7 one up, its speeds set (+104 0, +96 0, +100
 * 0x10000, +108 -0x6000) and 0x088616EC (fighter, 0x1A); else +7 = 2 and 0x088616EC (fighter, 0x2F)
 * (0x20 frame). */
SFA_FUNC(089B7348, ae04_hop_or_16ec_2f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0x66; f_0886AE04(c);
    int yes = c->r[2] != 0;
    ARG(0) = 2;
    if (!yes) {
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16]; c->r[5] = 0x2F; f_088616EC(c);
        frame_s0_out_tails454(c);
        return;
    }
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[16] + 104) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[16] + 96) = 0;
    ARG(0) = 0x10000;
    c->r[5] = 0xFFFFA000u;
    *W(c->r[16] + 100) = 0x10000;
    *W(c->r[16] + 108) = 0xFFFFA000u;
    ARG(0) = c->r[16]; c->r[5] = 0x1A; f_088616EC(c);
    frame_s0_out_tails454(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_0890C634(Cpu *c);

static void frame_out_tails456(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails456(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x088D3EC0; then when its +77 is 1, in the air (+73 = 1), +7 one up, its speeds set (+96
 * 0x80000 its way (+11), +104 0, +100 0x80000, +108 -0x6000) and +282 cleared (0x20 frame). */
SFA_FUNC(089C29D4, f3ec0_if_77_1_leap) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 77);
    ARG(0) = 1;
    if (c->r[5] == 1) {
        c->r[5] = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 1;
        ARG(0) = c->r[5] + 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x80000;
        *W(c->r[16] + 96) = 0x80000;
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 100) = 0x80000;
        c->r[5] = 0xFFFFA000u;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 108) = 0xFFFFA000u;
        if (ARG(0) == 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
        *B(c->r[16] + 282) = 0;
    }
    frame_s0_out_tails456(c);
}

/* (fighter): at step 0, +7 = 1, +262 = 1, +254 one down unless its +80 is set, +696 cleared and
 * 0x088616EC (fighter, 0x21); at step 1, 0x0890C634 when bit 7 of its +75 is set, else 0x08861848
 * (0x20 frame). */
SFA_FUNC(0890BF58, start_262_16ec_21_or_c634) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    int later = ARG(2) != 0;
    ARG(1) = 1;
    if (later) {
        if (ARG(2) == 1) {
            ARG(1) = (uint32_t)S8(ARG(0) + 75);
            if ((int32_t)ARG(1) < 0) { f_0890C634(c); }
            else { f_08861848(c); }
        }
        frame_out_tails456(c);
        return;
    }
    ARG(2) += 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(2);
    ARG(2) = (uint32_t)S8(ARG(0) + 80);
    *B(ARG(0) + 262) = 1;
    if (ARG(2) == 0) {
        ARG(1) = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)ARG(1);
    }
    *B(ARG(0) + 696) = 0;
    ARG(1) = 0x21; f_088616EC(c);
    frame_out_tails456(c);
}



void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_088D2DBC(Cpu *c);
void f_088D35D0(Cpu *c);
void f_088D36D0(Cpu *c);
void f_088D3960(Cpu *c);
void f_088D3EC0(Cpu *c);

static void frame_out_tails457(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails457(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848 while its +77 is set; else x (+16) by +96 its way (+11) and +96 by +104, and
 * once +96 is below zero +7 one up, else 0x08861848 (0x20 frame). Two copies. */
static void slow_slide_until_back_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = b[0]; f_08861848(c); frame_out_tails457(c); return; }
    c->r[7] = *B(ARG(0) + 11);
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    if (c->r[7] != 0) c->r[5] += c->r[6];
    else { c->r[7] = 0 - c->r[6]; c->r[5] += c->r[7]; }
    c->r[7] = *W(ARG(0) + 104);
    *W(ARG(0) + 16) = c->r[5];
    c->r[5] = c->r[6] + c->r[7];
    *W(ARG(0) + 96) = c->r[5];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = b[1]; f_08861848(c); frame_out_tails457(c); return; }
    c->r[5] = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    frame_out_tails457(c);
}

SFA_FUNC(08973178, slow_slide_until_back) {
    static const uint32_t b[2] = { 0x08973194u, 0x089731D8u };
    slow_slide_until_back_at(c, b);
}

/* (fighter): 0x088D3EC0 when its +77 is set; then 0x08862004 and 0x088D35D0, and when that answers 1,
 * +73 cleared, +7 one up, 0x088D36D0, 0x088D2DBC, 0x088D3960 (fighter, 0, 0) and all four speeds
 * cleared (0x20 frame). */
SFA_FUNC(089C2A48, if_77_3ec0_land_stop) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) { ARG(0) = c->r[16]; f_088D3EC0(c); }
    ARG(0) = c->r[16]; f_08862004(c);
    ARG(0) = c->r[16]; f_088D35D0(c);
    ARG(0) = 1;
    if (c->r[2] == 1) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; f_088D36D0(c);
        ARG(0) = c->r[16]; f_088D2DBC(c);
        ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0; f_088D3960(c);
        *W(c->r[16] + 108) = 0;
        *W(c->r[16] + 100) = 0;
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 96) = 0;
    }
    frame_s0_out_tails457(c);
}

/* (fighter): its count at +828 one down (+262 cleared at zero); x (+16) by +96 its way (+11) and +96 by
 * +104, +7 one up once that is below zero; then 0x08861848 (0x20 frame). */
SFA_FUNC(089159C4, count_828_slow_slide) {
    c->r[29] -= 0x20;
    ARG(2) = ARG(0) + 0x334;
    ARG(3) = (uint32_t)S8(ARG(2) + 8) - 1;
    *B(ARG(2) + 8) = (uint8_t)ARG(3);
    ARG(2) = ARG(3) << 24;
    ARG(3) = (uint32_t)((int32_t)ARG(2) >> 24);
    ARG(2) = *W(ARG(0) + 16);
    ARG(1) = *W(ARG(0) + 96);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(3) == 0) *B(ARG(0) + 262) = 0;
    ARG(3) = *B(ARG(0) + 11);
    int right = ARG(3) != 0;
    ARG(3) = 0 - ARG(1);
    ARG(2) += right ? ARG(1) : ARG(3);
    ARG(3) = *W(ARG(0) + 104);
    *W(ARG(0) + 16) = ARG(2);
    ARG(1) += ARG(3);
    *W(ARG(0) + 96) = ARG(1);
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
    }
    f_08861848(c);
    frame_out_tails457(c);
}



void f_0886B144(Cpu *c);
void f_088D2E04(Cpu *c);
void f_088D3140(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_088D4094(Cpu *c);

static void frame_s0_out_tails458(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails458(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* The end of a routine with s0, s1 kept in a 0x20 frame (s0 a fighter, a0 a kind): for kind 2, +76
 * cleared, +96 = -0x290000, +104 = 0 and 0x088D3140; then when its +77 is set, +7 one up, +73 = s1 and
 * its speeds set (+96 0x60000 its way, +104 0, +100 0x60000, +108 -0x4000). */
SFA_FUNC(089C2030, tail_by_2_3140_if_77_leap) {
    c->r[5] = 2;
    if (ARG(0) == 2) {
        *B(c->r[16] + 76) = 0;
        ARG(0) = 0xFFD70000u;
        *W(c->r[16] + 96) = 0xFFD70000u;
        *W(c->r[16] + 104) = 0;
        ARG(0) = c->r[16]; f_088D3140(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = (uint8_t)c->r[17];
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x60000;
        *W(c->r[16] + 96) = 0x60000;
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 100) = 0x60000;
        c->r[5] = 0xFFFFC000u;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 108) = 0xFFFFC000u;
        if (ARG(0) == 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
    }
    tail_s0_s1_tails458(c);
}

/* (fighter): 0x088D3EC0; then unless its +77 is set, +237 cleared, +7 one up, 0x088D4094, its speeds
 * set (+104, +100 0, +108 -0x8000, +96 0x40000 its way), 0x088D2E04 (fighter, 0x26) and +594 cleared
 * (0x20 frame). */
SFA_FUNC(089C25DC, f3ec0_unless_77_4094_slide_2e04) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 237) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; f_088D4094(c);
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0xFFFF8000u;
        *W(c->r[16] + 100) = 0;
        *W(c->r[16] + 108) = 0xFFFF8000u;
        ARG(0) = 0x40000;
        c->r[5] = *B(c->r[16] + 11);
        *W(c->r[16] + 96) = 0x40000;
        if (c->r[5] == 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
        ARG(0) = c->r[16]; c->r[5] = 0x26; f_088D2E04(c);
        *B(c->r[16] + 594) = 0;
    }
    frame_s0_out_tails458(c);
}

/* (fighter): 0x088D3EC0; when its +75 is 1, +75 cleared and 0x0886B144 (fighter, 0x4B); then when its
 * +77 is 1, +7 one up, +96 = -0x30000 (its way, +11) and +104 = 0 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089C2904, f3ec0_75_b144_77_back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    c->r[17] = 1;
    if (ARG(0) == 1) {
        *B(c->r[16] + 75) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x4B; f_0886B144(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == c->r[17]) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xFFFD0000u;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 96) = 0xFFFD0000u;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 104) = 0;
        if (ARG(0) == 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
    }
    tail_s0_s1_tails458(c);
}



void f_08861674(Cpu *c);
void f_08861848(Cpu *c);
void f_08864740(Cpu *c);

static void frame_out_tails459(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter): x (+16) by +96 unless its +77 is set; when its +123 is set, step 5, it stands on its floor
 * (+132), +73 cleared and 0x08861674 (fighter, 0x1F); else 0x08864740 when bit 7 of its +75 is set,
 * otherwise 0x08861848 (0x20 frame). */
SFA_FUNC(08973034, slide_unless_77_by_123_1674_1f) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = *W(ARG(0) + 16);
        ARG(2) = *W(ARG(0) + 96);
        ARG(1) += ARG(2);
        *W(ARG(0) + 16) = ARG(1);
    }
    ARG(1) = (uint32_t)S8(ARG(0) + 123);
    int clear = ARG(1) == 0;
    ARG(1) = 5;
    if (!clear) {
        ARG(2) = (uint32_t)S16(ARG(0) + 132);
        *B(ARG(0) + 7) = 5;
        *B(ARG(0) + 73) = 0;
        *H(ARG(0) + 22) = (uint16_t)ARG(2);
        *H(ARG(0) + 20) = 0;
        ARG(1) = 0x1F; f_08861674(c);
        frame_out_tails459(c);
        return;
    }
    ARG(1) = (uint32_t)S8(ARG(0) + 75) & 0x80;
    if (ARG(1) == 0) { f_08861848(c); }
    else { f_08864740(c); }
    frame_out_tails459(c);
}



void f_08837098(Cpu *c);
void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08863114(Cpu *c);
void f_0886CA2C(Cpu *c);

static void frame_s0_out_tails462(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +7 one up, +235 = 1, facing (+11) from +697, 0x08863114, 0x0886CA2C (fighter, +194) twice
 * (for +194 2, step 2 and +96 0x90000, +104 -0x8000 between) and 0x08861674 (fighter, 0xF + +194) (s0
 * kept, 0x20 frame). */
SFA_FUNC(089730C4, start_3114_ca2c_by_194_1674_f) {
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
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 2;
    int other = ARG(0) != c->r[5];
    c->r[5] = ARG(0);
    if (!other) {
        c->r[5] = 2;
        *B(c->r[16] + 7) = 2;
        c->r[5] = 0x90000;
        c->r[6] = 0xFFFF8000u;
        *W(c->r[16] + 96) = 0x90000;
        *W(c->r[16] + 104) = 0xFFFF8000u;
        c->r[5] = ARG(0);
    }
    ARG(0) = c->r[16]; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0xF) & 0xFFFF; f_08861674(c);
    frame_s0_out_tails462(c);
}

/* (fighter): +7 one up, +262 = 1, 0x0886CA2C (fighter, 4 + +194), 0x08837098, its four speeds (+96,
 * +100, +104, +108) from the 16-byte record for its +194 at 0x08A9BFF0 and 0x088616EC (fighter, 9 +
 * +194) (s0 kept, 0x20 frame). */
SFA_FUNC(0899FD20, start_ca2c_by_194_speeds_16ec_9) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[5] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 262) = 1;
    c->r[5] = ARG(0) + 4;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0886CA2C(c);
    ARG(0) = c->r[16]; f_08837098(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = ARG(0) << 4;
    c->r[5] = c->r[6] + 0x08A9BFF0u;
    c->r[6] = *W(c->r[5]);
    *W(c->r[16] + 96) = c->r[6];
    c->r[6] = *W(c->r[5] + 4);
    *W(c->r[16] + 100) = c->r[6];
    c->r[6] = *W(c->r[5] + 8);
    *W(c->r[16] + 104) = c->r[6];
    c->r[6] = *W(c->r[5] + 12);
    ARG(0) += 9;
    c->r[5] = ARG(0) & 0xFFFF;
    *W(c->r[16] + 108) = c->r[6];
    ARG(0) = c->r[16]; f_088616EC(c);
    frame_s0_out_tails462(c);
}



void f_088616EC(Cpu *c);
void f_08862004(Cpu *c);
void f_088D2DBC(Cpu *c);
void f_088D35D0(Cpu *c);
void f_088D36D0(Cpu *c);
void f_088D3960(Cpu *c);
void f_088D3EC0(Cpu *c);

static void frame_s0_out_tails463(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08862004; when 0x088D35D0 answers 1, +73 cleared, +7 one up, 0x088D36D0, 0x088616EC
 * (fighter, 0x19 + +194), 0x088D2DBC and 0x088D3960 (fighter, 0, 0); else, once bit 7 of its +75 is
 * set, +96 = 0x40000 its way (+11) and +104 cleared, and 0x088D3EC0 (s0 kept, 0x20 frame). */
SFA_FUNC(089C20B0, f35d0_land_16ec_19_or_slide) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    ARG(0) = c->r[16]; f_088D35D0(c);
    ARG(0) = 1;
    if (c->r[2] == ARG(0)) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; f_088D36D0(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] += 0x19; f_088616EC(c);
        ARG(0) = c->r[16]; f_088D2DBC(c);
        ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0; f_088D3960(c);
        frame_s0_out_tails463(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    int clear = (int32_t)ARG(0) >= 0;
    ARG(0) = 0x40000;
    if (!clear) {
        *W(c->r[16] + 96) = 0x40000;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 104) = 0;
        if (ARG(0) == 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
    }
    ARG(0) = c->r[16]; f_088D3EC0(c);
    frame_s0_out_tails463(c);
}



void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08864740(Cpu *c);
void f_0886DB2C(Cpu *c);
void f_08961448(Cpu *c);

static void frame_out_tails464(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails464(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with its +196 clear, 0x08961448 and once it is down to its floor (+132) it stands on it,
 * +196 one up, +73 cleared and 0x088616EC (fighter, 0x1C), else 0x08861848; with +196 set, its owner's
 * (+92) +543 = 5 and 0x08864740 when bit 7 of its +75 is set, else 0x0886DB2C and 0x08861848 (s0 kept,
 * 0x20 frame). */
SFA_FUNC(0895E56C, by_196_1448_land_16ec_1c_or_4740) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 196);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = *W(c->r[16] + 92);
    if (c->r[5] != 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 75);
        int clear = (int32_t)c->r[5] >= 0;
        c->r[5] = 5;
        if (!clear) {
            *B(ARG(0) + 543) = 5;
            ARG(0) = c->r[16]; f_08864740(c);
        } else {
            ARG(0) = c->r[16]; f_0886DB2C(c);
            ARG(0) = c->r[16]; f_08861848(c);
        }
        frame_s0_out_tails464(c);
        return;
    }
    ARG(0) = c->r[16]; f_08961448(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] != 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails464(c); return; }
    c->r[5] = (uint32_t)S8(c->r[16] + 196);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[5] + 1;
    *B(c->r[16] + 196) = (uint8_t)ARG(0);
    *H(c->r[16] + 20) = 0;
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0x1C; f_088616EC(c);
    frame_s0_out_tails464(c);
}

/* (fighter): 0x08861848 while its +77 is set; else in the air (+73 = 1), x (+16) by +96, y (+20) by +100
 * and +100 by +108, and once y (+22) is below its floor (+132), +73 cleared, +7 one up, it stands on it
 * and 0x08861674 (fighter, 0x1E); until then 0x08861848 (0x20 frame). */
SFA_FUNC(08972E48, arc_below_floor_1674_1e) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) { f_08861848(c); frame_out_tails464(c); return; }
    ARG(1) = *W(ARG(0) + 100);
    ARG(2) = *W(ARG(0) + 108);
    ARG(3) = *W(ARG(0) + 16);
    c->r[8] = 1;
    c->r[9] = *W(ARG(0) + 96);
    ARG(1) += ARG(2);
    *B(ARG(0) + 73) = 1;
    ARG(2) = *W(ARG(0) + 20);
    ARG(3) += c->r[9];
    *W(ARG(0) + 16) = ARG(3);
    ARG(2) += ARG(1);
    *W(ARG(0) + 20) = ARG(2);
    *W(ARG(0) + 100) = ARG(1);
    ARG(2) = (uint32_t)S16(ARG(0) + 22);
    ARG(1) = (uint32_t)S16(ARG(0) + 132);
    ARG(2) = (int32_t)ARG(2) < (int32_t)ARG(1);
    if (ARG(2) == 0) { f_08861848(c); frame_out_tails464(c); return; }
    ARG(2) = *B(ARG(0) + 7);
    *B(ARG(0) + 73) = 0;
    ARG(2) += 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(2);
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
    *H(ARG(0) + 20) = 0;
    ARG(1) = 0x1E; f_08861674(c);
    frame_out_tails464(c);
}



void f_088D31AC(Cpu *c);
void f_088D3EC0(Cpu *c);

static void frame_s0_out_tails465(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x088D3EC0; when its +77 is clear, +7 one up, in the air (+73 = 1), +96 = 0x200000 its way
 * and +104 0 for 0x088D31AC, then its speeds set (+108 -0x6000, +96 0x10000, +100 0x70000, +96 and +104
 * turned the other way when it faces left (+11 clear)) (s0 kept, 0x20 frame). */
SFA_FUNC(089C2B70, d3ec0_by_77_leap_31ac) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
        *W(c->r[16] + 96) = 0x200000;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 104) = 0;
        if (ARG(0) == 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
        ARG(0) = c->r[16]; f_088D31AC(c);
        *W(c->r[16] + 108) = 0xFFFFA000u;
        *W(c->r[16] + 96) = 0x10000;
        ARG(0) = 0x70000;
        c->r[5] = *B(c->r[16] + 11);
        *W(c->r[16] + 100) = 0x70000;
        if (c->r[5] == 0) {
            ARG(0) = *W(c->r[16] + 96);
            c->r[5] = *W(c->r[16] + 104);
            ARG(0) = 0 - ARG(0);
            *W(c->r[16] + 96) = ARG(0);
            ARG(0) = 0 - c->r[5];
            *W(c->r[16] + 104) = ARG(0);
        }
    }
    frame_s0_out_tails465(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886E294(Cpu *c);

static void frame_s0_out_tails467(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; when its +77 is clear, +7 one up, in the air (+73 = 1), its speeds set (+96
 * 0xA0000, +104 -0x6000, +100 0x90000, +108 -0xA000), +237 and +123 cleared, 0x0886E294, +573 = 4 with
 * +81 set (else the byte for +194 at 0x08A5AE7C) and 0x088616EC (fighter, +194 + 0x25) (s0 kept, 0x20
 * frame). */
SFA_FUNC(089119A0, after_1848_leap_e294_573_16ec) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
        ARG(0) = 0xA0000;
        c->r[5] = 0xFFFFA000u;
        *W(c->r[16] + 96) = 0xA0000;
        *W(c->r[16] + 104) = 0xFFFFA000u;
        *W(c->r[16] + 100) = 0x90000;
        ARG(0) = 0xFFFF6000u;
        *W(c->r[16] + 108) = 0xFFFF6000u;
        *B(c->r[16] + 237) = 0;
        *B(c->r[16] + 123) = 0;
        ARG(0) = c->r[16]; f_0886E294(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        if (c->r[5] != 0) {
            c->r[5] = 4;
        } else {
            c->r[5] = 0x08A5AE7Cu;
            c->r[5] = (uint32_t)S8(ARG(0) + c->r[5]);
        }
        *B(c->r[16] + 573) = (uint8_t)c->r[5];
        c->r[5] = (ARG(0) + 0x25) & 0xFFFF;
        ARG(0) = c->r[16]; f_088616EC(c);
    }
    frame_s0_out_tails467(c);
}



void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0887C614(Cpu *c);
void f_08911550(Cpu *c);
void f_08913018(Cpu *c);

static void frame_out_tails468(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails468(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08911550 and 0x08913018; falling (+100 negative) to below its floor (+132), +7 one up, y on
 * the floor, +73 cleared, 0x0887C614, x (+18) 0x18 its way (-0x19 facing left, as the original's 0xFFE7
 * half) and 0x088616EC (fighter, 0x10, or 0x36 with bit 7 of +386 set); else 0x08861848 (s0 kept, 0x20
 * frame). */
SFA_FUNC(08910F38, after_1550_3018_land_16ec) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_08911550(c);
    ARG(0) = c->r[16]; f_08913018(c);
    ARG(0) = *W(c->r[16] + 100);
    c->r[5] = 0x80000000u;
    ARG(0) &= c->r[5];
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails468(c); return; }
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails468(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) <<= 16;
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *W(c->r[16] + 20) = ARG(0);
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16]; f_0887C614(c);
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = c->r[5] == 0 ? 0xFFE7u : 0x18u;
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    c->r[6] = (uint32_t)S8(c->r[16] + 386);
    ARG(0) = c->r[5] + ARG(0);
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = 0x10;
    c->r[5] = c->r[6] & 0x80;
    if (c->r[5] != 0) ARG(0) = 0x36;
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; f_088616EC(c);
    frame_s0_out_tails468(c);
}

/* (fighter): 0x08861848 while its +77 is set; else in the air (+73 = 1), x (+16) by +96, +96 by +104,
 * +100 by +108 and y (+20) by the new +100; with +123 set +7 = 5, it stands on its floor (+132), +73
 * cleared and 0x08861674 (fighter, 0x1F); else once y (+22) is below the floor +7 = 6 and on the floor
 * (0x20 frame). */
SFA_FUNC(08972F30, arc_land_by_123_1674_1f) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) { f_08861848(c); frame_out_tails468(c); return; }
    ARG(1) = *W(ARG(0) + 16);
    ARG(2) = 1;
    ARG(3) = *W(ARG(0) + 96);
    *B(ARG(0) + 73) = 1;
    ARG(2) = *W(ARG(0) + 104);
    c->r[8] = *W(ARG(0) + 100);
    ARG(1) += ARG(3);
    c->r[9] = *W(ARG(0) + 108);
    *W(ARG(0) + 16) = ARG(1);
    ARG(1) = ARG(3) + ARG(2);
    *W(ARG(0) + 96) = ARG(1);
    ARG(1) = c->r[8] + c->r[9];
    ARG(2) = *W(ARG(0) + 20);
    *W(ARG(0) + 100) = ARG(1);
    ARG(1) = ARG(2) + ARG(1);
    ARG(2) = (uint32_t)S8(ARG(0) + 123);
    *W(ARG(0) + 20) = ARG(1);
    ARG(1) = (uint32_t)S16(ARG(0) + 132);
    if (ARG(2) != 0) {
        ARG(2) = 5;
        *B(ARG(0) + 7) = 5;
        *B(ARG(0) + 73) = 0;
        *H(ARG(0) + 22) = (uint16_t)ARG(1);
        *H(ARG(0) + 20) = 0;
        ARG(1) = 0x1F; f_08861674(c);
        frame_out_tails468(c);
        return;
    }
    ARG(2) = (uint32_t)S16(ARG(0) + 22);
    ARG(2) = (int32_t)ARG(2) < (int32_t)ARG(1);
    int below = ARG(2) != 0;
    ARG(2) = 6;
    if (below) {
        *B(ARG(0) + 7) = 6;
        *B(ARG(0) + 73) = 0;
        *H(ARG(0) + 22) = (uint16_t)ARG(1);
        *H(ARG(0) + 20) = 0;
    }
    frame_out_tails468(c);
}



void f_08861848(Cpu *c);
void f_0887C65C(Cpu *c);
void f_0887FC70(Cpu *c);

static void frame_s0_out_tails469(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; a negative +77 gives +7 = 2, +237 cleared and +573 from the byte list at
 * 0x08A497D4 by its side (+194, or 3 with +81 set); a positive one, after +237 is set to 1 or -1 by +81
 * the first time (with 0x0887C65C), the offset pair for +77 - 1 at 0x08A497D8 by 0x0887FC70 and +77
 * cleared (s0 kept, 0x20 frame). */
SFA_FUNC(088F982C, step_77_offset_97d8) {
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
        c->r[5] = 0x08A497D4u;
        *B(c->r[16] + 573) = (uint8_t)S8(ARG(0) + c->r[5]);
        frame_s0_out_tails469(c);
        return;
    }
    if ((int32_t)ARG(0) <= 0) { frame_s0_out_tails469(c); return; }
    c->r[5] = (uint32_t)S8(c->r[16] + 237);
    ARG(0) -= 1;
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        *B(c->r[16] + 237) = c->r[5] != 0 ? 1 : 0xFF;
        ARG(0) = c->r[16]; f_0887C65C(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 77) - 1;
    }
    uint32_t p = (ARG(0) << 2) + 0x08A497D8u;
    c->r[5] = (uint32_t)S16(p);
    c->r[6] = (uint32_t)S16(p + 2);
    *B(c->r[16] + 77) = 0;
    ARG(0) = c->r[16]; f_0887FC70(c);
    frame_s0_out_tails469(c);
}


void f_08822D2C(Cpu *c);
void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0897CAD4(Cpu *c);
void f_0897D3E8(Cpu *c);

static void frame_s0_out_tails470(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails470(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; at +77 +7 = 3, +262 cleared and a new object 0x08822D2C (fighter, 0x21, 3) set
 * to 1 and set up by 0x0897CAD4 (fighter, it) with its +80, +255 = 5, +346 the side, +347 and +112
 * cleared, the floor +132, +10 = 4, +260 = 0xE, +311 = 2 and +312 = 8; the fighter holds it (+228), its
 * +536 one up, +0x338 = 1 and 0x0897D3E8 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0897D310, spawn_21_held_cad4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0); f_08861848(c);
    int set = S8(c->r[16] + 77) != 0;
    ARG(0) = 3;
    if (!set) { tail_s0_s1_tails470(c); return; }
    *B(c->r[16] + 7) = 3;
    *B(c->r[16] + 262) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0x21;
    c->r[6] = 3; f_08822D2C(c);
    c->r[17] = c->r[2];
    ARG(0) = 1;
    if (c->r[17] == 0) { tail_s0_s1_tails470(c); return; }
    *B(c->r[17]) = 1;
    ARG(0) = c->r[16];
    c->r[5] = c->r[17]; f_0897CAD4(c);
    *B(c->r[17] + 80) = *B(c->r[16] + 80);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[17] + 255) = 5;
    *B(c->r[17] + 346) = (uint8_t)ARG(0);
    *B(c->r[17] + 347) = 0;
    *H(c->r[17] + 112) = 0;
    *H(c->r[17] + 132) = *H(c->r[16] + 132);
    *B(c->r[17] + 10) = 4;
    *W(c->r[16] + 228) = c->r[17];
    *B(c->r[16] + 536) = (uint8_t)(*B(c->r[16] + 536) + 1);
    *B(c->r[17] + 260) = 0xE;
    *B(c->r[17] + 311) = 2;
    *B(c->r[17] + 312) = 8;
    c->r[5] = c->r[16] + 0x334;
    *B(c->r[5] + 4) = 1;
    ARG(0) = c->r[16]; f_0897D3E8(c);
    tail_s0_s1_tails470(c);
}

/* (fighter): +7 one up, +262 = 1, 0x0886CA2C (fighter, 2) and 0x08837098; speed (0x80000, -0xC000) and
 * the mark +0x334 = x plus the offset (from 0x08A5FF6C by +290 with +373 set, else by +193) its way;
 * then 0x088616EC (fighter, +194 + 0xB) (s0 kept, 0x20 frame). */
SFA_FUNC(089157C0, start_mark_334_ff6c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *B(c->r[16] + 262) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 2; f_0886CA2C(c);
    ARG(0) = c->r[16]; f_08837098(c);
    *W(c->r[16] + 96) = 0x80000;
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    *W(c->r[16] + 104) = 0xFFFF4000u;
    c->r[5] = c->r[5] != 0 ? (uint32_t)*H(c->r[16] + 290) * 2 : (uint32_t)S8(c->r[16] + 193) * 2;
    ARG(0) = (uint32_t)S16(c->r[5] + 0x08A5FF6Cu);
    c->r[5] = *B(c->r[16] + 11);
    if (c->r[5] == 0) ARG(0) = 0 - ARG(0);
    ARG(0) = (uint32_t)(int32_t)(int16_t)ARG(0);
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    c->r[6] = c->r[16] + 0x334;
    *H(c->r[6]) = (uint16_t)(c->r[5] + ARG(0));
    c->r[5] = ((uint32_t)S8(c->r[16] + 194) + 0xB) & 0xFFFF;
    ARG(0) = c->r[16]; f_088616EC(c);
    frame_s0_out_tails470(c);
}



void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08863A50(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_08917870(Cpu *c);

static void frame_s0_out_tails471(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails471(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): its beat +82 (mod 8) one on, 0x08917870 at 0; x by +96 its way; within 0x10 of the mark
 * +0x334 (or on the beats +238 picks with the facing + 1, or with +508 below 49) +7 one up, +0x33C = 8 and
 * the move +194 + 0x11; else 0x08861848 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089158DC, run_to_mark_334_11) {
    c->r[29] -= 0x20;
    c->r[5] = ((uint32_t)S16(ARG(0) + 82) + 1) & 7;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0) + 0x334;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; f_08917870(c); }
    c->r[5] = *B(c->r[16] + 11);
    c->r[6] = *W(c->r[16] + 16);
    ARG(0) = *W(c->r[16] + 96);
    ARG(0) = c->r[5] != 0 ? c->r[6] + ARG(0) : c->r[6] - ARG(0);
    *W(c->r[16] + 16) = ARG(0);
    c->r[6] = (uint32_t)S16(c->r[17]);
    ARG(0) = (((uint32_t)S16(c->r[16] + 18) - c->r[6] + 0x10) & 0xFFFF) < 32;
    int go = ARG(0) != 0;
    if (!go) {
        c->r[5] += 1;
        ARG(0) = (uint32_t)S8(c->r[16] + 238) & c->r[5];
        go = ARG(0) != 0;
    }
    if (!go) {
        ARG(0) = (int32_t)S16(c->r[16] + 508) < 49;
        go = ARG(0) != 0;
    }
    if (!go) {
        ARG(0) = c->r[16]; f_08861848(c);
        tail_s0_s1_tails471(c);
        return;
    }
    c->r[5] = 8;
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *B(c->r[17] + 8) = 8;
    c->r[5] = ((uint32_t)S8(c->r[16] + 194) + 0x11) & 0xFFFF;
    ARG(0) = c->r[16]; f_088616EC(c);
    tail_s0_s1_tails471(c);
}

/* (fighter): +7 = 3, +235 = 1, 0x08863A50 and 0x0886CA2C (fighter, +194); in the air (+78) with bit 2 of
 * +290 the move 0x21 for side 0 with +193 set or 0x20 for side 2 without; else the move side + 0x12
 * (0x18 in the air), 3 more with +193 set, by 0x08861674 (s0 kept, 0x20 frame). */
SFA_FUNC(0897323C, start_move_12_18_or_20_21) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 3;
    c->r[5] = 1;
    *B(c->r[16] + 7) = 3;
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    if (c->r[6] != 0) {
        c->r[7] = 2;
        uint32_t special = 0;
        if (ARG(0) != 0) {
            if (c->r[5] == 0 && (*H(c->r[16] + 290) & 4) != 0) special = 0x21;
        } else {
            if (c->r[5] == c->r[7] && (*H(c->r[16] + 290) & 4) != 0) special = 0x20;
        }
        if (special) {
            c->r[7] = *H(c->r[16] + 290) & 4;
            ARG(0) = c->r[16];
            c->r[5] = special; c->r[31] = special == 0x21 ? 0x089732F4u : 0x089732C0u; f_08861674(c);
            frame_s0_out_tails471(c);
            return;
        }
    }
    c->r[7] = c->r[6];
    c->r[6] = c->r[7] != 0 ? 0x18 : 0x12;
    c->r[7] = ARG(0);
    ARG(0) = c->r[7] != 0 ? (c->r[6] + 3) & 0xFFFF : c->r[6];
    c->r[5] = (c->r[5] + ARG(0)) & 0xFFFF;
    ARG(0) = c->r[16]; f_08861674(c);
    frame_s0_out_tails471(c);
}



void f_08821330(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886A6D4(Cpu *c);

static void frame_s0_out_tails472(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): until bit 7 of +75 is set 0x08861848; then with 0x0886A6D4 (fighter, 0x34, or 0x35 with
 * +193 set) failing +7 = 3 and the move 0x2E; else +7 one up, it faces away from the 0x08821330 object
 * when beyond its x + 0xC0 (with +373 set) or by bits 0..1 of +362 (bit 1 clear faces right), and the
 * move 0x1A (0x1B with +193 set) (s0 kept, 0x20 frame). */
SFA_FUNC(089B6FE0, special_34_35_face_1a_1b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; f_08861848(c);
        frame_s0_out_tails472(c);
        return;
    }
    c->r[5] = S8(c->r[16] + 193) != 0 ? 0x35 : 0x34;
    ARG(0) = c->r[16]; f_0886A6D4(c);
    if (c->r[2] == 0) {
        *B(c->r[16] + 7) = 3;
        ARG(0) = c->r[16];
        c->r[5] = 0x2E; f_088616EC(c);
        frame_s0_out_tails472(c);
        return;
    }
    ARG(0) = *B(c->r[16] + 7) + 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    if (c->r[5] != 0) {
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
            int right = (ARG(0) & 2) == 0;
            ARG(0) = 1;
            *B(c->r[16] + 11) = right ? 1 : 0;
        }
    }
    int air = c->r[5] != 0;
    ARG(0) = c->r[16];
    c->r[5] = air ? 0x1B : 0x1A; c->r[31] = air ? 0x089B70D8u : 0x089B70C8u; f_088616EC(c);
    frame_s0_out_tails472(c);
}

/* (fighter): until bit 7 of +75 is set 0x08861848; then with 0x0886A6D4 (fighter, 0x31, or 0x30 with
 * +193 set) failing +7 = 3 and the move 0x2A; else +7 one up, it faces away from the 0x08821330 object
 * when beyond its x + 0xC0 (with +373 set) or by bits 0..1 of +362 (bit 1 clear faces right), and the
 * move 2, or turned again and the move 1 with +193 set (s0 kept, 0x20 frame). */
SFA_FUNC(089C3070, special_30_31_face_1_2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; f_08861848(c);
        frame_s0_out_tails472(c);
        return;
    }
    c->r[5] = S8(c->r[16] + 193) == 0 ? 0x31 : 0x30;
    ARG(0) = c->r[16]; f_0886A6D4(c);
    if (c->r[2] == 0) {
        *B(c->r[16] + 7) = 3;
        ARG(0) = c->r[16];
        c->r[5] = 0x2A; f_088616EC(c);
        frame_s0_out_tails472(c);
        return;
    }
    ARG(0) = *B(c->r[16] + 7) + 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    if (c->r[5] != 0) {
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
            int right = (ARG(0) & 2) == 0;
            ARG(0) = 1;
            *B(c->r[16] + 11) = right ? 1 : 0;
        }
    }
    int b193 = c->r[5] != 0;
    ARG(0) = c->r[16];
    if (b193) {
        c->r[5] = *B(c->r[16] + 11) ^ 1;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        c->r[5] = 1; f_088616EC(c);
    } else {
        c->r[5] = 2; f_088616EC(c);
    }
    frame_s0_out_tails472(c);
}



void f_0886163C(Cpu *c);
void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_08863114(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0887C614(Cpu *c);

static void frame_s0_out_tails473(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails473(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): the next step at +7, +235 set and +11 from +697, 0x08863114; by +194: 1 is step 2 with
 * speeds (+96 0x40000 with +11 else -0x40000, +100 0x40000 or 0x50000 when +386 is -1, +108 -0x8000),
 * others step 4 with +123 clear and speeds (+100 0x30000, +108 -0x8000, +96/+104 0x60000/-0x6000 with
 * +11 else -0x38000/0x1800); then 0x0886CA2C (+194) and 0x08861674 (+194 + 12). */
SFA_FUNC(08972D2C, knock_step_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16];
    f_08863114(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = ARG(0);
    if (ARG(0) != 0) {
        c->r[6] = *B(c->r[16] + 11);
        c->r[5] = 0xFFFF8000u;
        if (ARG(0) == c->r[17]) {
            *B(c->r[16] + 7) = 2;
            c->r[7] = (uint32_t)S8(c->r[16] + 386) != 0xFFFFFFFFu ? 0x40000 : 0x50000;
            *W(c->r[16] + 108) = c->r[5];
            *W(c->r[16] + 100) = c->r[7];
            *W(c->r[16] + 96) = c->r[6] != 0 ? 0x40000 : 0xFFFC0000u;
        } else {
            *B(c->r[16] + 7) = 4;
            *B(c->r[16] + 123) = 0;
            *W(c->r[16] + 100) = 0x30000;
            *W(c->r[16] + 108) = c->r[5];
            if (c->r[6] != 0) {
                *W(c->r[16] + 96) = 0x60000;
                *W(c->r[16] + 104) = 0xFFFFA000u;
            } else {
                *W(c->r[16] + 96) = 0xFFFC8000u;
                *W(c->r[16] + 104) = 0x1800;
            }
        }
        c->r[5] = ARG(0);
    }
    ARG(0) = c->r[16];
    f_0886CA2C(c);
    c->r[5] = ((uint32_t)S8(c->r[16] + 194) + 12) & 0xFFFF;
    ARG(0) = c->r[16];
    f_08861674(c);
    tail_s0_s1_tails473(c);
}

/* (fighter): the +82 timer run down, at its end the bounce speeds (+96 0x10000, +100 0x74000, +104
 * -0x280, +108 -0x5000, x ones flipped with +11), then 0x08861848; once it is out 0x08862004: a landing is
 * step 5 with +22 from +132, +73 clear, 0x0887C614 and step 0x24 (+78 at 1) or 0x25; otherwise with +75
 * negative +235 clear, the next step at +7 and 0x0886163C (0x21), else 0x08861848. */
SFA_FUNC(088F9A18, bounce_then_land) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) {
        ARG(0) -= 1;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        if ((int16_t)ARG(0) == 0) {
            *W(c->r[16] + 100) = 0x74000;
            *W(c->r[16] + 108) = 0xFFFFB000u;
            *W(c->r[16] + 96) = 0x10000;
            *W(c->r[16] + 104) = 0xFFFFFD80u;
            if (*B(c->r[16] + 11) != 0) {
                *W(c->r[16] + 96) = 0 - *W(c->r[16] + 96);
                *W(c->r[16] + 104) = 0 - *W(c->r[16] + 104);
            }
        }
        ARG(0) = c->r[16];
        f_08861848(c);
    } else {
        ARG(0) = c->r[16];
        f_08862004(c);
        if (c->r[2] != 0) {
            c->r[5] = (uint32_t)S16(c->r[16] + 132);
            *B(c->r[16] + 7) = 5;
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
            *B(c->r[16] + 73) = 0;
            ARG(0) = c->r[16];
            f_0887C614(c);
            c->r[5] = (uint32_t)S8(c->r[16] + 78) == 1 ? 0x24 : 0x25;
            ARG(0) = c->r[16];
            f_088616EC(c);
        } else if (S8(c->r[16] + 75) >= 0) {
            ARG(0) = c->r[16];
            f_08861848(c);
        } else {
            *B(c->r[16] + 235) = 0;
            *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
            ARG(0) = c->r[16]; c->r[5] = 0x21;
            f_0886163C(c);
        }
    }
    frame_s0_out_tails473(c);
}



void f_08822D2C(Cpu *c);
void f_08861848(Cpu *c);

/* (fighter): 0x08861848; at a +77 of 1 the next step with 8 at +82 and a 0x08822D2C child of kind 2 (4)
 * copied from it (+122, +121, +81, +194 + 12 into +346 and * 2 + 3 into +112, +255 3, +347 1, +14,
 * facing, +12, +38, the place, +88 the fighter, +260 from 0x08A497E0, +311 2, +312 8) and +536 on (s0..s2
 * and ra kept at +16). */
SFA_FUNC(088F9900, spawn_child_2) {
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
        ARG(0) = c->r[16]; c->r[5] = 2; c->r[6] = 4;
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
            *H(o + 38) = (uint16_t)S16(s + 38);
            *W(o + 16) = *W(s + 16);
            *W(o + 88) = s;
            *W(o + 20) = *W(s + 20);
            *B(s + 536) = (uint8_t)(*B(s + 536) + 1);
            *B(o + 260) = (uint8_t)S8((uint32_t)S8(s + 194) + 0x08A497E0u);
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



void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886AAE8(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0887C408(Cpu *c);
void f_088D2DBC(Cpu *c);
void f_088D2E04(Cpu *c);
void f_088D35D0(Cpu *c);
void f_088D36D0(Cpu *c);
void f_088D3960(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_088D4144(Cpu *c);
void f_0890C634(Cpu *c);
void f_0890CC44(Cpu *c);
void f_089C4CFC(Cpu *c);

/* (fighter): a grab try after 0x088D3EC0: +123 negative (or a missed / taken target by 0x088D4144,
 * then +123 -1) falls back (+7 on, -3 back by the facing, 6 up, -0x6000, action 0x21); +123 1 holds the
 * target (+92, +7 6, 0x0886AAE8 with +224 + 0x960, both freed, 0x089C4CFC 1, 0x088D2E04 0xF, action
 * 0x23, +282 set, the speeds cleared); otherwise lands by 0x088D35D0 (+7 5, action 0x22) (s0..s2 and
 * ra kept at +16). */
SFA_FUNC(089C2660, grab_try_or_fall_back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 123);
    c->r[17] = 1;
    int back = (int32_t)ARG(0) < 0;
    if (!back && ARG(0) == c->r[17]) {
        ARG(0) = c->r[16]; f_088D4144(c);
        c->r[18] = c->r[2];
        ARG(0) = 0xFFFFFFFFu;
        if (c->r[18] == 0 || S8(c->r[18] + 135) != 0) {
            ARG(0) = 0xFFFFFFFFu;
            *B(c->r[16] + 123) = 0xFF;
            back = 1;
        } else {
            *W(c->r[16] + 92) = c->r[18];
            ARG(0) = 6;
            c->r[6] = *W(c->r[16] + 224);
            *B(c->r[16] + 7) = 6;
            c->r[6] += 0x960;
            ARG(0) = c->r[16]; c->r[5] = c->r[18];
            f_0886AAE8(c);
            *B(c->r[16] + 73) = 0;
            ARG(0) = c->r[16]; f_088D36D0(c);
            ARG(0) = c->r[16]; f_088D2DBC(c);
            ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0;
            f_088D3960(c);
            *B(c->r[18] + 73) = 0;
            *B(c->r[18] + 698) = 0;
            *B(c->r[18] + 696) = 0;
            ARG(0) = c->r[16]; c->r[5] = 1;
            f_089C4CFC(c);
            ARG(0) = c->r[16]; c->r[5] = 0xF;
            f_088D2E04(c);
            ARG(0) = c->r[16]; c->r[5] = 0x23;
            f_088616EC(c);
            ARG(0) = c->r[16]; f_0886DDCC(c);
            *B(c->r[16] + 282) = (uint8_t)c->r[17];
            *W(c->r[16] + 108) = 0;
            *W(c->r[16] + 100) = 0;
            *W(c->r[16] + 104) = 0;
            *W(c->r[16] + 96) = 0;
        }
    } else if (!back) {
        ARG(0) = c->r[16]; f_08862004(c);
        ARG(0) = c->r[16]; f_088D35D0(c);
        if (c->r[2] == c->r[17]) {
            *B(c->r[16] + 73) = 0;
            ARG(0) = c->r[16]; f_088D36D0(c);
            ARG(0) = c->r[16]; f_088D2DBC(c);
            ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0;
            f_088D3960(c);
            ARG(0) = 5;
            *B(c->r[16] + 7) = 5;
            ARG(0) = c->r[16]; c->r[5] = 0x22;
            f_088616EC(c);
        }
    }
    if (back) {
        ARG(0) = *B(c->r[16] + 7) + 1;
        c->r[5] = 0xFFFD0000u;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 96) = c->r[5];
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0x60000;
        *W(c->r[16] + 100) = ARG(0);
        c->r[5] = 0xFFFFA000u;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 108) = c->r[5];
        if (ARG(0) == 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
        ARG(0) = c->r[16]; c->r[5] = 0x21;
        f_088616EC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): the drop-in entry: step 0 falls (+16 by +96, +96 by +104, 0x0890CC44) to its floor
 * (+132), then lands (the move state cleared, +35 of 0x092E1228 and +0x336 10, 0x0887C408 (+337,
 * 0x20B)); 1 the pose (look 7, 0x08837098, facing +697, action 0x22); 2 on a +75 hit the taunt (+0x33A
 * 0x1E, +235, action 0x23); 3 slides 8 forward until +0x33A runs out, then action 0x24; 4 0x0890C634
 * (s0 and ra kept at +16). */
SFA_FUNC(0890BD74, drop_in_entry) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1;
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; f_0890CC44(c);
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
        } else {
            c->r[5] = *B(c->r[16] + 7);
            *B(c->r[16] + 270) = 0;
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            *B(c->r[16] + 562) = 0;
            *B(c->r[16] + 560) = 0;
            c->r[5] = 0;
            *B(c->r[16] + 561) = 0;
            *B(c->r[16] + 73) = 0;
            *H(c->r[16] + 778) = 0;
            *B(c->r[16] + 125) = 0;
            *B(c->r[16] + 126) = 0;
            *B(c->r[16] + 656) = 0;
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            c->r[5] = 0x092E1228u;
            ARG(0) = 0xA;
            c->r[6] = c->r[16] + 0x334;
            *B(c->r[5] + 35) = 0xA;
            *B(c->r[6] + 2) = 0xA;
            c->r[5] = (uint32_t)S8(c->r[16] + 337);
            ARG(0) = c->r[16]; c->r[6] = 0x20B;
            f_0887C408(c);
        }
    } else if (ARG(0) == 1) {
        c->r[6] = 2;
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16]; c->r[5] = 7;
        f_0886CA2C(c);
        ARG(0) = c->r[16]; f_08837098(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        ARG(0) = c->r[16];
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        c->r[5] = 0x22;
        f_088616EC(c);
    } else if (ARG(0) == 2) {
        c->r[6] = (uint32_t)S8(c->r[16] + 75);
        ARG(0) += 1;
        if ((int32_t)c->r[6] >= 0) {
            ARG(0) = c->r[16]; f_08861848(c);
        } else {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = 0x1E;
            c->r[6] = c->r[16] + 0x334;
            *B(c->r[6] + 6) = 0x1E;
            *B(c->r[16] + 235) = (uint8_t)c->r[5];
            ARG(0) = c->r[16]; c->r[5] = 0x23;
            f_088616EC(c);
        }
    } else if (ARG(0) == 3) {
        ARG(0) = c->r[16] + 0x334;
        c->r[5] = (uint32_t)S8(ARG(0) + 6) - 1;
        c->r[6] = c->r[5] << 24;
        *B(ARG(0) + 6) = (uint8_t)c->r[5];
        ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
        if ((int32_t)ARG(0) < 0) {
            c->r[5] = *B(c->r[16] + 7) + 1;
            ARG(0) = c->r[16];
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 0x24;
            f_088616EC(c);
        } else {
            c->r[6] = *B(c->r[16] + 11);
            c->r[5] = *W(c->r[16] + 16);
            ARG(0) = 0x80000;
            ARG(0) = c->r[6] != 0 ? c->r[5] + ARG(0) : c->r[5] - ARG(0);
            *W(c->r[16] + 16) = ARG(0);
            ARG(0) = c->r[16]; f_08861848(c);
        }
    } else if (ARG(0) == 4) {
        c->r[5] = 4;
        ARG(0) = c->r[16]; f_0890C634(c);
    } else {
        c->r[5] = 4;
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_089B6F28(Cpu *c);
void f_089C2FB8(Cpu *c);

/* A call made inside a frame of its own: the frame (size bytes, ra kept at ra_at) opened, fn called
 * (returning to back) and the frame closed. */
static void framed_call(Cpu *c, uint32_t size, uint32_t ra_at, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= size;
    *W(c->r[29] + ra_at) = c->r[31];
    c->r[31] = back; fn(c);
    c->r[31] = *W(c->r[29] + ra_at);
    c->r[29] += size;
}

/* (obj): 0x089B6F28 (its two tables). */
SFA_FUNC(089B6F9C, two_tables_b6f28) { framed_call(c, 0x20, 16, f_089B6F28, 0x089B6FACu); }

/* (obj): 0x089C2FB8 (its two tables). */
SFA_FUNC(089C302C, two_tables_c2fb8) { framed_call(c, 0x20, 16, f_089C2FB8, 0x089C303Cu); }



void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_08862004(Cpu *c);
void f_0886D440(Cpu *c);
void f_088D38C4(Cpu *c);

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

/* The state (+7) stepped on, then move 0x2B / 0x2F. */
static void step7_move_2b(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3, int mask) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    move_2b_or_2f(c, b1, b2, b3, mask);
}

/* (fighter): the state on, then move 0x2B / 0x2F (the move not masked). */
SFA_FUNC(08911DF8, step7_move_2b_b) { step7_move_2b(c, 0x08911E18u, 0x08911E20u, 0x08911E3Cu, 0); }

/* (tail, s0 the object): 0x088D38C4 (obj, -16, 0x40), +77 cleared; with +73 set and 0x08862004 the
 * +73 is cleared and y (+20) set to +132 << 16; s0, s1 and ra restored from the 0x20 frame. */
SFA_FUNC(089B74EC, land_tail) {
    ARG(0) = c->r[16];
    c->r[5] = 0xFFFFFFF0u;
    c->r[6] = 0x40; f_088D38C4(c);
    *B(c->r[16] + 77) = 0;
    ARG(0) = (uint32_t)S8(c->r[16] + 73);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; f_08862004(c);
        if (c->r[2] != 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            *B(c->r[16] + 73) = 0;
            ARG(0) <<= 16;
            *W(c->r[16] + 20) = ARG(0);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_0886D440(Cpu *c);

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

/* (fighter): the state on, then move 0x2B / 0x2F. */
SFA_FUNC(089B6D00, step7_2b_2f_p) { step7_2b_2f(c, 0x089B6D20u, 0x089B6D28u, 0x089B6D40u, 0x089B6D50u); }

/* (fighter): the state on, then move 0x2B / 0x2F. */
SFA_FUNC(089C2D6C, step7_2b_2f_r) { step7_2b_2f(c, 0x089C2D8Cu, 0x089C2D94u, 0x089C2DACu, 0x089C2DBCu); }



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0887DD30(Cpu *c);
void f_088D2E54(Cpu *c);
void f_088D35B0(Cpu *c);
void f_088D38C4(Cpu *c);
void f_088D3968(Cpu *c);
void f_08911550(Cpu *c);
void f_08911C30(Cpu *c);
void f_08913018(Cpu *c);

/* (fighter): 0x08911C30 once the owner is gone; else without +77 0x08911550, 0x08913018 and
 * 0x08861848; with +77, 0x08911C30 while +123 is clear, otherwise +123 cleared and 0x08861848. */
SFA_FUNC(08911ADC, by_gone_77_123) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_08911C30(c); }
    else {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) == 0) {
            ARG(0) = c->r[16]; f_08911550(c);
            ARG(0) = c->r[16]; f_08913018(c);
            ARG(0) = c->r[16]; f_08861848(c);
        } else {
            ARG(0) = (uint32_t)S8(c->r[16] + 123);
            if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08911C30(c); }
            else {
                *B(c->r[16] + 123) = 0;
                ARG(0) = c->r[16]; f_08861848(c);
            }
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the state (+7) on, +235 / +696 cleared, +828 0x66, +262 set, +254 down by one without
 * +80, 0x088D35B0 and move 0x18. */
SFA_FUNC(089B6B44, step7_move18) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *B(ARG(0) + 235) = 0;
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x66;
    *B(ARG(0) + 696) = 0;
    *W(ARG(0) + 828) = c->r[5];
    c->r[6] = 1;
    c->r[5] = (uint32_t)S8(ARG(0) + 80);
    *B(ARG(0) + 262) = (uint8_t)c->r[6];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 254) - 1;
        *B(c->r[16] + 254) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; f_088D35B0(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x18; f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (tail, a0 the kind, s0 the fighter): below 19 the shot (0x088D2E54 (6), 0x088D38C4 (-32, 16),
 * move 0x52, 0x088D3968 (-32, 0)); 19 does 0x0887DD30 (0x67); others nothing; +77 cleared; s0, s1
 * and ra restored from the 0x20 frame. */
SFA_FUNC(089B71BC, shot_by_kind_tail) {
    c->r[5] = (int32_t)ARG(0) < 19;
    int low = c->r[5] != 0;
    ARG(0) = (int32_t)ARG(0) < 20;
    if (low) {
        ARG(0) = c->r[16];
        c->r[5] = 6; f_088D2E54(c);
        ARG(0) = c->r[16]; c->r[5] = 0xFFFFFFE0u;
        c->r[6] = 0x10; f_088D38C4(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x52; f_0886B68C(c);
        ARG(0) = c->r[16]; c->r[5] = 0xFFFFFFE0u;
        c->r[6] = 0; f_088D3968(c);
    } else {
        int nineteen = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (nineteen) { c->r[5] = 0x67; f_0887DD30(c); }
    }
    *B(c->r[16] + 77) = 0;
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_08861848(Cpu *c);
void f_08911550(Cpu *c);
void f_08911C30(Cpu *c);
void f_08913018(Cpu *c);

/* (fighter): 0x08911550 and 0x08913018; with +77: 0x08911C30 while +123 is clear, else the state
 * (+7) on, speeds 0x10000, pulls / +123 cleared; then 0x08861848 (also without +77). */
SFA_FUNC(08911A54, by_77_123_launch) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08911550(c);
    ARG(0) = c->r[16]; f_08913018(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08861848(c); }
    else {
        ARG(0) = (uint32_t)S8(c->r[16] + 123);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08911C30(c); }
        else {
            ARG(0) = *B(c->r[16] + 7);
            c->r[5] = 0x10000;
            ARG(0) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *W(c->r[16] + 96) = c->r[5];
            *W(c->r[16] + 100) = c->r[5];
            *W(c->r[16] + 104) = 0;
            *W(c->r[16] + 108) = 0;
            *B(c->r[16] + 123) = 0;
            ARG(0) = c->r[16]; f_08861848(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08861848(Cpu *c);
void f_088823E0(Cpu *c);
void f_089B6E4C(Cpu *c);
void f_089C2EB8(Cpu *c);

/* As out76_step, with the flag byte at +77. */
static void out77_step(Cpu *c, uint32_t dx0, uint32_t lk0, uint32_t b0, uint32_t dx1, uint32_t lk1,
                       uint32_t b1, void (*fn)(Cpu *), uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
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

SFA_FUNC(089B6D60, out77_6e4c) { out77_step(c, 0, 0x40, 0x089B6DACu, 0, 0x40, 0x089B6DC4u, f_089B6E4C, 0x089B6DCCu, 0x089B6DD4u); }

SFA_FUNC(089C2DCC, out77_2eb8) { out77_step(c, 0, 0x40, 0x089C2E18u, 0, 0x40, 0x089C2E30u, f_089C2EB8, 0x089C2E38u, 0x089C2E40u); }



void f_08861848(Cpu *c);
void f_088823E0(Cpu *c);
void f_08913038(Cpu *c);

/* (fighter): out on +76 (-27 / 0x69 airborne, -2 / 0x4A on the ground) then 0x08913038 and
 * 0x08861848; else 0x08861848. */
SFA_FUNC(08911E4C, out76_3038) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; f_08861848(c); }
    else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xFFFFFFFFu;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 237) = (uint8_t)c->r[5];
        ARG(0) = 0x1E;
        c->r[5] = (uint32_t)S8(c->r[16] + 73);
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = c->r[16];
        if (c->r[5] != 0) { c->r[5] = 0xFFFFFFE5u; c->r[6] = 0x69; f_088823E0(c); }
        else { c->r[5] = 0xFFFFFFFEu; c->r[6] = 0x4A; f_088823E0(c); }
        ARG(0) = c->r[16]; f_08913038(c);
        ARG(0) = c->r[16]; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08821368(Cpu *c);
void f_088616EC(Cpu *c);
void f_088D2E04(Cpu *c);
void f_088D35B0(Cpu *c);

/* (fighter): the state (+7) on, +235 / +696 cleared, +262 set, +254 down without +80, 0x088D35B0,
 * 0x088D2E04 (0x2B or 0x2C by 0x08821368's low bit) and move 0. */
SFA_FUNC(089C2320, random_2b_2c) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *B(ARG(0) + 235) = 0;
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *B(ARG(0) + 696) = 0;
    c->r[5] = 1;
    c->r[6] = (uint32_t)S8(ARG(0) + 80);
    *B(ARG(0) + 262) = (uint8_t)c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[6] == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 254) - 1;
        *B(c->r[16] + 254) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; f_088D35B0(c);
    f_08821368(c);
    ARG(0) = c->r[2] & 1;
    int odd = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (odd) { c->r[5] = 0x2C; f_088D2E04(c); }
    else { c->r[5] = 0x2B; f_088D2E04(c); }
    ARG(0) = c->r[16];
    c->r[5] = 0; f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08862004(Cpu *c);
void f_0886B68C(Cpu *c);
void f_088D2E54(Cpu *c);
void f_088D38C4(Cpu *c);
void f_088D3968(Cpu *c);

/* (tail, a0 the frame, s0 the obj): below 19 0x088D2E54 (6), 0x088D38C4 (-32, 16), 0x0886B68C (0x52)
 * and 0x088D3968 (-32, 0); at 19 0x088D38C4 (-16, 0x40); +77 cleared; then airborne objects land
 * once 0x08862004 is set; s0, s1 and ra restored from the 0x20 frame. */
SFA_FUNC(089B7470, frame_fx_tail) {
    c->r[5] = (int32_t)ARG(0) < 19;
    int low = c->r[5] != 0;
    ARG(0) = (int32_t)ARG(0) < 20;
    if (low) {
        ARG(0) = c->r[16];
        c->r[5] = 6; f_088D2E54(c);
        ARG(0) = c->r[16];
        c->r[5] = 0xFFFFFFE0u; c->r[6] = 0x10; f_088D38C4(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x52; f_0886B68C(c);
        ARG(0) = c->r[16];
        c->r[5] = 0xFFFFFFE0u; c->r[6] = 0; f_088D3968(c);
    } else {
        int at19 = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (at19) { c->r[5] = 0xFFFFFFF0u; c->r[6] = 0x40; f_088D38C4(c); }
    }
    *B(c->r[16] + 77) = 0;
    ARG(0) = (uint32_t)S8(c->r[16] + 73);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; f_08862004(c);
        if (c->r[2] != 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            *B(c->r[16] + 73) = 0;
            ARG(0) <<= 16;
            *W(c->r[16] + 20) = ARG(0);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0887C614(Cpu *c);
void f_0899FF14(Cpu *c);

/* (fighter): 0x08861848, 0x0899FF14; with +77 set (cleared) nudged 32 back; landing at the floor the
 * state (+7) on, grounded with +235 / +262 cleared, 0x0887C614, nudged 16 forward and move
 * +194 + 0xC. */
SFA_FUNC(0899FDFC, nudge_land) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = c->r[16]; f_0899FF14(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 77);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    if (c->r[5] != 0) {
        c->r[6] = *B(c->r[16] + 11);
        *B(c->r[16] + 77) = 0;
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        if (c->r[6] == 0) c->r[5] += 0xFFFFFFE0u;
        else c->r[5] += 0x20;
        *H(c->r[16] + 18) = (uint16_t)c->r[5];
    }
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) <<= 16;
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *B(c->r[16] + 73) = 0;
        *W(c->r[16] + 20) = ARG(0);
        *B(c->r[16] + 235) = 0;
        *B(c->r[16] + 262) = 0;
        ARG(0) = c->r[16]; f_0887C614(c);
        ARG(0) = *B(c->r[16] + 11);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        if (ARG(0) == 0) ARG(0) = c->r[5] + 0xFFFFFFF0u;
        else ARG(0) = c->r[5] + 0x10;
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] = (c->r[5] + 0xC) & 0xFFFF;
        f_088616EC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_0886B144(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0887DD30(Cpu *c);
void f_088D2E04(Cpu *c);
void f_088D2E54(Cpu *c);
void f_088D38C4(Cpu *c);
void f_088D392C(Cpu *c);
void f_088D3968(Cpu *c);
void f_088D3C80(Cpu *c);
void f_088D3EC0(Cpu *c);

/* (obj): with +77 1 the state (+7) on (by 2 with +836 -1 when +193 is clear) and 0x0886B144 (0x34,
 * or 0x35); else 0x088D3EC0 and the +77 command (16..19): 16 0x088D2E54 (0x32), 0x088D392C (-32,
 * 0) and 0x088D3C80 (owner's +337, 3); 17 0x088D2E04 (0x15, 0x1E); 18 0x088D2E54 (6), 0x088D38C4
 * (-32, 16), 0x0886B68C (0x52) and 0x088D3968 (-32, 0); 19 0x0887DD30 (0x67); each cleared. */
SFA_FUNC(089B70E8, command_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == c->r[6]) {
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
        ARG(0) = *B(c->r[16] + 7);
        if (c->r[5] == 0) {
            ARG(0) += 2;
            c->r[5] = 0xFFFFFFFFu;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *W(c->r[16] + 836) = c->r[5];
            ARG(0) = c->r[16];
            c->r[5] = 0x34; f_0886B144(c);
        } else {
            ARG(0) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x35; f_0886B144(c);
        }
        goto done;
    }
    ARG(0) = c->r[16]; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = ARG(0) & 0x10;
    {
        int none = c->r[5] == 0;
        c->r[5] = (int32_t)ARG(0) < 18;
        if (none) goto done;
    }
    if (c->r[5] != 0) {
        c->r[5] = (int32_t)ARG(0) < 19;
        c->r[5] = (int32_t)ARG(0) < 16;
        int low = c->r[5] != 0;
        ARG(0) = (int32_t)ARG(0) < 17;
        if (low) goto clear;
        int sixteen = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!sixteen) {
            c->r[5] = 0x15; f_088D2E04(c);
            ARG(0) = c->r[16];
            c->r[5] = 0x1E; f_088D2E04(c);
            goto clear;
        }
        ARG(0) = c->r[16];
        c->r[5] = 0x32; f_088D2E54(c);
        ARG(0) = c->r[16];
        c->r[5] = 0xFFFFFFE0u; c->r[6] = 0; f_088D392C(c);
        ARG(0) = (uint32_t)S8(c->r[17] + 337);
        c->r[5] = 3; f_088D3C80(c);
        goto clear;
    }
    c->r[5] = (int32_t)ARG(0) < 19;
    {
        int eighteen = c->r[5] != 0;
        ARG(0) = (int32_t)ARG(0) < 20;
        if (eighteen) {
            ARG(0) = c->r[16];
            c->r[5] = 6; f_088D2E54(c);
            ARG(0) = c->r[16];
            c->r[5] = 0xFFFFFFE0u; c->r[6] = 0x10; f_088D38C4(c);
            ARG(0) = c->r[16];
            c->r[5] = 0x52; f_0886B68C(c);
            ARG(0) = c->r[16];
            c->r[5] = 0xFFFFFFE0u; c->r[6] = 0; f_088D3968(c);
            goto clear;
        }
        int nineteen = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (nineteen) { c->r[5] = 0x67; f_0887DD30(c); }
    }
clear:
    *B(c->r[16] + 77) = 0;
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_08862004(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886B68C(Cpu *c);
void f_088D2E04(Cpu *c);
void f_088D2E54(Cpu *c);
void f_088D38C4(Cpu *c);
void f_088D392C(Cpu *c);
void f_088D3968(Cpu *c);
void f_088D3C80(Cpu *c);
void f_088D3EC0(Cpu *c);

/* (obj): with +77 1 the state (+7) up 2, +836 -1 and 0x0886B144 (0x66); else 0x088D3EC0 and the
 * +77 command (16..19) as in 0x089B70E8 but 19 being 0x088D38C4 (-16, 0x40); then airborne on
 * 0x08862004 it lands (+20 at the floor). */
SFA_FUNC(089B73C0, command_steps_land) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == c->r[6]) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xFFFFFFFFu;
        ARG(0) += 2;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 836) = c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = 0x66; f_0886B144(c);
        goto land;
    }
    ARG(0) = c->r[16]; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = ARG(0) & 0x10;
    {
        int none = c->r[5] == 0;
        c->r[5] = (int32_t)ARG(0) < 18;
        if (none) goto land;
    }
    if (c->r[5] != 0) {
        c->r[5] = (int32_t)ARG(0) < 16;
        int low = c->r[5] != 0;
        ARG(0) = (int32_t)ARG(0) < 17;
        if (low) goto clear;
        int sixteen = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!sixteen) {
            c->r[5] = 0x15; f_088D2E04(c);
            ARG(0) = c->r[16];
            c->r[5] = 0x1E; f_088D2E04(c);
            goto clear;
        }
        ARG(0) = c->r[16];
        c->r[5] = 0x32; f_088D2E54(c);
        ARG(0) = c->r[16];
        c->r[5] = 0xFFFFFFE0u; c->r[6] = 0; f_088D392C(c);
        ARG(0) = (uint32_t)S8(c->r[17] + 337);
        c->r[5] = 3; f_088D3C80(c);
        goto clear;
    }
    c->r[5] = (int32_t)ARG(0) < 19;
    {
        int eighteen = c->r[5] != 0;
        ARG(0) = (int32_t)ARG(0) < 20;
        if (eighteen) {
            ARG(0) = c->r[16];
            c->r[5] = 6; f_088D2E54(c);
            ARG(0) = c->r[16];
            c->r[5] = 0xFFFFFFE0u; c->r[6] = 0x10; f_088D38C4(c);
            ARG(0) = c->r[16];
            c->r[5] = 0x52; f_0886B68C(c);
            ARG(0) = c->r[16];
            c->r[5] = 0xFFFFFFE0u; c->r[6] = 0; f_088D3968(c);
            goto clear;
        }
        int nineteen = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (nineteen) { c->r[5] = 0xFFFFFFF0u; c->r[6] = 0x40; f_088D38C4(c); }
    }
clear:
    *B(c->r[16] + 77) = 0;
land:
    ARG(0) = (uint32_t)S8(c->r[16] + 73);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; f_08862004(c);
        if (c->r[2] != 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            *B(c->r[16] + 73) = 0;
            ARG(0) <<= 16;
            *W(c->r[16] + 20) = ARG(0);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_0887E14C(Cpu *c);

/* (x): x's step +7 on, then 0x0887E14C (the 656 flag cleared first in the third). */
static void step_on_then_7e14c(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[31] = back; f_0887E14C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(08911834, step_on_7e14c_a) { step_on_then_7e14c(c, 0x0891184Cu); }

SFA_FUNC(08911C9C, step_on_7e14c_b) { step_on_then_7e14c(c, 0x08911CB4u); }



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886DC78(Cpu *c);
void f_0887E14C(Cpu *c);
void f_0892B188(Cpu *c);

/* One of two routines on x (a0) in a fresh 0x20 frame with ra at +16: `b` when take_b. */
static void ra20_pick(Cpu *c, int take_b, void (*a)(Cpu *), uint32_t ra_a, void (*b)(Cpu *), uint32_t ra_b) {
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
    ra20_pick(c, done, f_08861848, ra_run, f_0886DC78, ra_land);
}

/* (x): a hit (+75) steps on with action `act`; else the +77 clear and 0x08861848. */
static void hit_action(Cpu *c, uint32_t act, uint32_t ra_act, uint32_t ra_flag, uint32_t ra_run) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in(c);
    if ((int32_t)c->r[5] < 0) {
        *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
        c->r[5] = act;
        call_x(c, x, f_088616EC, ra_act);
    } else {
        if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x(c, x, f_0887E14C, ra_flag); }
        call_x(c, x, f_08861848, ra_run);
    }
    frame_x_out(c);
}

SFA_FUNC(08911EE0, timer82_land_f) { timer82_land(c, 0x08911F3Cu, 0x08911F08u); }

/* (x): a hit (+75) runs 0x0886469C; else a +77 is cleared through 0x0887E14C and 0x0892B188,
 * then 0x08861848. */
SFA_FUNC(0892B438, hit_or_flag77_b188) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in(c);
    if ((int32_t)c->r[5] < 0) call_x(c, x, f_0886469C, 0x0892B458u);
    else {
        if (S8(x + 77) != 0) {
            *B(x + 77) = 0;
            call_x(c, x, f_0887E14C, 0x0892B478u);
            call_x(c, x, f_0892B188, 0x0892B480u);
        }
        call_x(c, x, f_08861848, 0x0892B488u);
    }
    frame_x_out(c);
}

SFA_FUNC(089B6DE4, timer82_land_u) { timer82_land(c, 0x089B6E40u, 0x089B6E0Cu); }

SFA_FUNC(089C2B08, hit_action_24) { hit_action(c, 0x24, 0x089C2B38u, 0x089C2B58u, 0x089C2B60u); }

SFA_FUNC(089C2F14, hit_action_2c) { hit_action(c, 0x2C, 0x089C2F44u, 0x089C2F64u, 0x089C2F6Cu); }

SFA_FUNC(089C2E50, timer82_land_w) { timer82_land(c, 0x089C2EACu, 0x089C2E78u); }



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0887E14C(Cpu *c);
void f_089967C8(Cpu *c);
void f_089B7590(Cpu *c);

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

/* (x): a hit (+75) sets the step 1, +262 1, clears +696 and runs the next routine; else the
 * +77 clear and 0x08861848. */
static void hit_262_then(Cpu *c, void (*then)(Cpu *), uint32_t ra_hit, uint32_t ra_flag, uint32_t ra_run) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in_tails542(c);
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = 1;
        *B(x + 7) = 1;
        *B(x + 262) = 1;
        *B(x + 696) = 0;
        call_x_tails542(c, x, then, ra_hit);
    } else {
        if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x_tails542(c, x, f_0887E14C, ra_flag); }
        call_x_tails542(c, x, f_08861848, ra_run);
    }
    frame_x_out_tails542(c);
}

SFA_FUNC(089B6C30, hit_action_29) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in_tails542(c);
    if ((int32_t)c->r[5] < 0) {
        *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
        c->r[5] = 0x29;
        call_x_tails542(c, x, f_088616EC, 0x089B6C60u);
    } else {
        if (S8(x + 77) != 0) {
            *B(x + 77) = 0;
            call_x_tails542(c, x, f_0887E14C, 0x089B6C80u);
            call_x_tails542(c, x, f_089B7590, 0x089B6C88u);
        }
        call_x_tails542(c, x, f_08861848, 0x089B6C90u);
    }
    frame_x_out_tails542(c);
}

SFA_FUNC(08996948, hit_262_967c8) { hit_262_then(c, f_089967C8, 0x0899697Cu, 0x0899699Cu, 0x089969A4u); }



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0887E14C(Cpu *c);
void f_089B7590(Cpu *c);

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

/* (x): a hit (+75) steps on with +828 1, the x / y speeds 0 and action 0x30; else a +77 is
 * cleared through 0x0887E14C and 0x089B7590, then 0x08861848. */
SFA_FUNC(089B6EA8, hit_action_30) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in_tails544(c);
    if ((int32_t)c->r[5] < 0) {
        *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
        c->r[5] = 1;
        *W(x + 828) = 1;
        *W(x + 96) = 0;
        *W(x + 104) = 0;
        c->r[5] = 0x30;
        call_x_tails544(c, x, f_088616EC, 0x089B6EE8u);
    } else {
        if (S8(x + 77) != 0) {
            *B(x + 77) = 0;
            call_x_tails544(c, x, f_0887E14C, 0x089B6F08u);
            call_x_tails544(c, x, f_089B7590, 0x089B6F10u);
        }
        call_x_tails544(c, x, f_08861848, 0x089B6F18u);
    }
    frame_x_out_tails544(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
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

/* (x): a hit (+75) sets the step 1 with the speeds 0x80000 / 0x90000 and action 0x17; else the
 * +77 clear and 0x08861848. */
SFA_FUNC(089638FC, hit_launch_17_b) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in_tails546(c);
    if (c->r[5] & 0x80) {
        *B(x + 7) = 1;
        *W(x + 96) = 0x80000;
        *W(x + 104) = 0xFFFF8000u;
        *W(x + 100) = 0x90000;
        *W(x + 108) = 0xFFFFA000u;
        c->r[5] = 0x17;
        call_x_tails546(c, x, f_088616EC, 0x0896394Cu);
    } else {
        if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x_tails546(c, x, f_0887E14C, 0x0896396Cu); }
        call_x_tails546(c, x, f_08861848, 0x08963974u);
    }
    frame_x_out_tails546(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0887E14C(Cpu *c);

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

/* (x): a hit (+75) steps on with +262 and +73 1, +551 / +123 / +20 cleared, the speeds 0xA0000 /
 * -0x7000 / 0xE0000 / -0xC000 and action 0x3C; else the +77 clear and 0x08861848. */
SFA_FUNC(0896E230, hit_launch_3c) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in_tails548(c);
    if ((int32_t)c->r[5] < 0) {
        *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
        *B(x + 262) = 1;
        *B(x + 73) = 1;
        *B(x + 551) = 0;
        *B(x + 123) = 0;
        *H(x + 20) = 0;
        *W(x + 96) = 0xA0000;
        *W(x + 104) = 0xFFFF9000u;
        *W(x + 100) = 0xE0000;
        *W(x + 108) = 0xFFFF4000u;
        c->r[5] = 0x3C;
        call_x_tails548(c, x, f_088616EC, 0x0896E29Cu);
    } else {
        if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x_tails548(c, x, f_0887E14C, 0x0896E2BCu); }
        call_x_tails548(c, x, f_08861848, 0x0896E2C4u);
    }
    frame_x_out_tails548(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08864740(Cpu *c);
void f_0887E14C(Cpu *c);
void f_0890CC04(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in_tails551(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out_tails551(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x_tails551(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): step 0 waits for a +77 (step on, 0x0887E14C) with 0x08861848; step 1 a hit (+75) steps on
 * with the speeds 0xA0000 / -0xC000 and action 0x1C, else 0x08861848; step 2 a hit runs
 * 0x08864740, else a +77 with the x speed not negative runs 0x0890CC04, then 0x08861848. */
SFA_FUNC(0890BFE0, steps_hit_1c) {
    uint32_t x = frame_x_in_tails551(c);
    uint32_t s = *B(x + 7);
    c->r[5] = 1;
    if (s == 0) {
        c->r[5] = (uint32_t)S8(x + 77);
        if (c->r[5] != 0) { *B(x + 7) = 1; call_x_tails551(c, x, f_0887E14C, 0x0890C014u); }
        call_x_tails551(c, x, f_08861848, 0x0890C01Cu);
    } else if (s == 1) {
        c->r[5] = (uint32_t)S8(x + 75);
        if ((int32_t)c->r[5] < 0) {
            *B(x + 7) = 2;
            *W(x + 96) = 0xA0000;
            *W(x + 104) = 0xFFFF4000u;
            c->r[5] = 0x1C;
            call_x_tails551(c, x, f_088616EC, 0x0890C06Cu);
        } else call_x_tails551(c, x, f_08861848, 0x0890C040u);
    } else if (s == 2) {
        c->r[5] = 2;
        if (S8(x + 75) < 0) call_x_tails551(c, x, f_08864740, 0x0890C090u);
        else {
            if (S8(x + 77) != 0 && (int32_t)*W(x + 96) >= 0) call_x_tails551(c, x, f_0890CC04, 0x0890C0B4u);
            call_x_tails551(c, x, f_08861848, 0x0890C0BCu);
        }
    }
    frame_x_out_tails551(c);
}



void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_0886D440(Cpu *c);
void f_0886DC78(Cpu *c);
void f_088823E0(Cpu *c);
void f_0890D230(Cpu *c);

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

SFA_FUNC(0890C0CC, jump_attack_steps_a) {
    jump_attack_steps(c, 0xFFFFFFF6u, 0x6A, 0xFFFFFFF8u, 0x51, f_0890D230, 0x0890C0CCu, 0);
}


#include "../object/step.h"

#define NONE 0xFFFFFFFFu

void f_08867708(Cpu *c);
void f_08868A34(Cpu *c);
void f_0886A1E4(Cpu *c);
void f_0886A264(Cpu *c);
void f_0886A2D8(Cpu *c);
void f_089734F0(Cpu *c);
void f_089735A0(Cpu *c);
void f_08973620(Cpu *c);
void f_089736A8(Cpu *c);
void f_089737F0(Cpu *c);
void f_08973880(Cpu *c);
void f_08973910(Cpu *c);
void f_08973984(Cpu *c);
void f_089739F8(Cpu *c);
void f_08973A78(Cpu *c);
void f_08973AF8(Cpu *c);

/* One step: `check` (fighter, fighter + off, code), where NONE leaves that argument as it was, and
   the move's `start` (fighter) when it passes. */
typedef struct {
    void (*check)(Cpu *);
    uint32_t off, code, back_check;
    void (*start)(Cpu *);
    uint32_t back_start;
} Check;

/* (fighter): the steps in order; a start that returns nonzero ends them. The last start's answer
   is not looked at. A 0x20 frame keeping s0. */
static void run_checks(Cpu *c, const Check *t, int n) {
    gaddr o = ARG(0);
    uint32_t s0 = c->r[16], ra = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = s0; *W(c->r[29] + 20) = ra;
    c->r[16] = o;
    for (int i = 0; i < n; i++) {
        if (t[i].off != NONE) ARG(1) = o + t[i].off;
        ARG(0) = o;
        if (t[i].code != NONE) ARG(2) = t[i].code;
        c->r[31] = t[i].back_check;
        t[i].check(c);
        if (c->r[2] == 0) continue;
        ARG(0) = o;
        c->r[31] = t[i].back_start;
        t[i].start(c);
        if (c->r[2] != 0) break;
    }
    c->r[16] = s0; c->r[31] = ra; c->r[29] += 0x20;
}

SFA_FUNC(0897333C, move_inputs_7333c) {
    static const Check t[11] = {
        { f_0886A1E4, NONE, NONE, 0x08973350u, f_089734F0, 0x08973360u },
        { f_08868A34, 0x388, 0x27, 0x08973378u, f_08973A78, 0x08973388u },
        { f_08868A34, 0x378, 0x26, 0x089733A0u, f_08973984, 0x089733B0u },
        { f_08868A34, 0x360, 0x28, 0x089733C8u, f_08973AF8, 0x089733D8u },
        { f_08867708, 0x380, 0x17, 0x089733F0u, f_089739F8, 0x08973400u },
        { f_08867708, 0x350, 0x18, 0x08973418u, f_089737F0, 0x08973428u },
        { f_08867708, 0x358, 0x3, 0x08973440u, f_089735A0, 0x08973450u },
        { f_08867708, 0x370, 0x4, 0x08973468u, f_08973910, 0x08973478u },
        { f_08867708, 0x368, 0x14, 0x08973490u, f_08973880, 0x089734A0u },
        { f_0886A264, NONE, NONE, 0x089734B0u, f_089736A8, 0x089734C0u },
        { f_0886A2D8, NONE, NONE, 0x089734D0u, f_08973620, 0x089734E0u },
    };
    run_checks(c, t, 11);
}


void f_0886DDCC(Cpu *c);

static void call1(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void enter(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* The step `tab` [index] with ARG0 = o (ARG1 holds the step's address, as the original leaves it). */
static void table_step(Cpu *c, gaddr o, gaddr tab, uint32_t index, uint32_t back) {
    uint32_t fn = *W(tab + (index << 2));
    ARG(0) = o; ARG(1) = fn;
    c->r[31] = back; rt_call_indirect(c, fn);
}

/* (fighter): the throw's step from `tab` by +7, then the opponent placed and posed (0x0886DDCC). */
static void throw_step(Cpu *c, gaddr tab, uint32_t b0, uint32_t b1) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter(c, o, sv);
    table_step(c, o, tab, *B(o + 7), b0);
    call1(c, o, f_0886DDCC, b1);
    leave(c, sv);
}

SFA_FUNC(08915AB0, throw_step_c) { throw_step(c, 0x08A5FF74u, 0x08915AE0u, 0x08915AE8u); }

SFA_FUNC(08964F30, throw_step_g) { throw_step(c, 0x08A8A9ACu, 0x08964F60u, 0x08964F68u); }



void f_088370D8(Cpu *c);
void f_088616EC(Cpu *c);
void f_0886D560(Cpu *c);
void f_0887CC68(Cpu *c);

static void call1_moves221(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void enter_moves221(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves221(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static void step_on_moves221(gaddr o) { *B(o + 7) = (uint8_t)(*B(o + 7) + 1); }

/* The super's tail: 0x0887CC68, 144 meter spent at the rate, 0x088370D8 and move `mv`. */
static void super_tail(Cpu *c, gaddr o, uint32_t mv, const uint32_t b[4]) {
    call1_moves221(c, o, f_0887CC68, b[0]);
    call2(c, o, 0xFFFFFF70u, f_0886D560, b[1]);
    call1_moves221(c, o, f_088370D8, b[2]);
    call2(c, o, mv, f_088616EC, b[3]);
}

/* (fighter): a super: +7 on, strength 2 (+194 / +552), +82 = 50, +235 cleared, then move 0x32. */
SFA_FUNC(08964F78, super_start_32) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves221(c, o, sv);
    step_on_moves221(o);
    *B(o + 194) = 2; *B(o + 552) = 2; *H(o + 82) = 0x32; *B(o + 235) = 0;
    static const uint32_t b[4] = { 0x08964FB4u, 0x08964FC0u, 0x08964FC8u, 0x08964FD4u };
    super_tail(c, o, 0x32, b);
    leave_moves221(c, sv);
}



void f_08861674(Cpu *c);
void f_08863114(Cpu *c);
void f_0886CA2C(Cpu *c);

static void call1_moves240(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2_moves240(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

/* 0x20 frame with s0..s2 at 16..24 and ra at 28 */
static void enter4(Cpu *c, gaddr o, uint32_t sv[4]) {
    sv[0] = c->r[16]; sv[1] = c->r[17]; sv[2] = c->r[18]; sv[3] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1]; *W(c->r[29] + 24) = sv[2]; *W(c->r[29] + 28) = sv[3];
    c->r[16] = o;
}

static void leave4(Cpu *c, const uint32_t sv[4]) {
    c->r[16] = sv[0]; c->r[17] = sv[1]; c->r[18] = sv[2]; c->r[31] = sv[3]; c->r[29] += 0x20;
}

/* (fighter): +7 on, facing the opponent, +235 = 1, 0x08863114; at strength 1 with +290 bit 1 and a choice
   made step 2, the meter by 1, a hop (x 3.375 toward its facing, y 4.0, fall -0.375), +123 cleared and
   move 0x1F; otherwise the meter by strength and move 2 x strength + 6 (+1 unlocked with no choice made
   without +290 bit 0, else beyond the distance from 0x08A43A32; 0xA becomes 0x24 with no choice made). */
SFA_FUNC(088EE5E8, special_by_button_hop) {
    gaddr o = ARG(0); uint32_t sv[4];
    enter4(c, o, sv);
    uint32_t st = *B(o + 7);
    int32_t face = S8(o + 697);
    *B(o + 7) = (uint8_t)(st + 1);
    c->r[18] = 1;
    *B(o + 11) = (uint8_t)face; *B(o + 235) = 1;
    call1_moves240(c, o, f_08863114, 0x088EE624u);
    c->r[17] = 0xFFFFFFFFu;
    int32_t k = S8(o + 386), s = S8(o + 194);
    if (k != -1 && s == 1 && (*H(o + 290) & 2)) {
        *B(o + 7) = 2;
        call2_moves240(c, o, 1, f_0886CA2C, 0x088EE660u);
        *W(o + 96) = *B(o + 11) != 0 ? 0x36000u : 0xFFFCA000u;
        *W(o + 100) = 0x40000; *W(o + 108) = 0xFFFFA000u; *B(o + 123) = 0;
        call2_moves240(c, o, 0x1F, f_08861674, 0x088EE6A4u);
        leave4(c, sv); return;
    }
    call2_moves240(c, o, (uint32_t)s, f_0886CA2C, 0x088EE6B8u);
    s = S8(o + 194);
    k = S8(o + 386);
    uint32_t n = (uint32_t)((s << 1) + 6) & 0xFFFF;
    if (S8(o + 373) == 0 && k == 1) { if ((*H(o + 290) & 1) == 0) n = (n + 1) & 0xFFFF; }
    else if (S16(0x08A43A32u + (uint32_t)(s + s)) < S16(o + 508)) n = (n + 1) & 0xFFFF;
    if (k == -1 && n == 0xA) n = 0x24;
    call2_moves240(c, o, n, f_08861674, 0x088EE740u);
    leave4(c, sv);
}


void f_08861848(Cpu *c);
void f_0887FD2C(Cpu *c);

static void call1_moves246(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void fx(Cpu *c, void (*fn)(Cpu *), gaddr o, int32_t a, int32_t b, uint32_t back) {
    ARG(0) = o; ARG(1) = (uint32_t)a; ARG(2) = (uint32_t)b; c->r[31] = back; fn(c);
}

static void enter_moves246(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves246(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static void step_on_moves246(gaddr o) { *B(o + 7) = (uint8_t)(*B(o + 7) + 1); }

static void face81(gaddr o) { *B(o + 237) = S8(o + 81) != 0 ? 1 : 0xFF; }

/* (fighter): +82 down; on +77 +7 on, +237 toward +81, x 4.5 toward its facing (`pre` first sets +821 =
   0x30) and the effect at (-0x10, 0x58); ticked. */
static void fx_push(Cpu *c, int pre, uint32_t bc, uint32_t bt) {
    gaddr o = ARG(0); uint32_t sv[2];
    *H(o + 82) = (uint16_t)(S16(o + 82) - 1);
    int32_t f = S8(o + 77);
    enter_moves246(c, o, sv);
    if (f != 0) {
        step_on_moves246(o); face81(o);
        if (pre) *B(o + 0x334 + 5) = 0x30;
        *W(o + 96) = *B(o + 11) != 0 ? 0x48000u : 0xFFFB8000u;
        fx(c, f_0887FD2C, o, -0x10, 0x58, bc);
    }
    call1_moves246(c, o, f_08861848, bt);
    leave_moves246(c, sv);
}

SFA_FUNC(08964FE4, fx_push_m10) { fx_push(c, 0, 0x08965054u, 0x0896505Cu); }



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

/* Ended: 0x0886A530 and standing; else 0x0886DB2C and ticked. */
static void end_a530_db2c(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3, uint32_t b4) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_round157(c, o, sv);
    if (ended_round157(o)) { call1_round157(c, o, f_0886A530, b1); call1_round157(c, o, f_0886469C, b2); }
    else { call1_round157(c, o, f_0886DB2C, b3); call1_round157(c, o, f_08861848, b4); }
    leave_round157(c, sv);
}

/* Ended: standing; else 0x0886DB2C and ticked. */
static void end_db2c(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_round157(c, o, sv);
    if (ended_round157(o)) call1_round157(c, o, f_0886469C, b1);
    else { call1_round157(c, o, f_0886DB2C, b2); call1_round157(c, o, f_08861848, b3); }
    leave_round157(c, sv);
}

SFA_FUNC(089638AC, move_end_a530_or_db2c_38ac) { end_a530_db2c(c, 0x089638CCu, 0x089638D4u, 0x089638E4u, 0x089638ECu); }

SFA_FUNC(0894410C, move_end_or_db2c_410c) { end_db2c(c, 0x0894412Cu, 0x0894413Cu, 0x08944144u); }



void f_08861848(Cpu *c);
void f_0894410C(Cpu *c);

static void call1_round158(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void frame_in(Cpu *c, uint32_t *ra) { *ra = c->r[31]; c->r[29] -= 0x20; *W(c->r[29] + 16) = *ra; }

static void frame_out_round158(Cpu *c, uint32_t ra) { c->r[31] = ra; c->r[29] += 0x20; }

/* (fighter): a hold. A frame flag ends it (step 3, +262 cleared, 0x0894410C). Otherwise the opponent's
   +592 hand-off is taken (+270 = 1), and the fighter drifts by +96: unlocked (+373 clear) with the held
   direction (+362 bit 1 forward, bit 0 back); locked, after the +832 wait, for +836 frames, away from the
   facing and against +828's sign. Ticked. */
SFA_FUNC(08944018, move_hold_drift) {
    gaddr o = ARG(0);
    uint32_t ra;
    frame_in(c, &ra);
    if (S8(o + 77) != 0) {
        *B(o + 7) = 3; *B(o + 262) = 0;
        call1_round158(c, o, f_0894410C, 0x08944054u);
        frame_out_round158(c, ra);
        return;
    }
    gaddr opp = *W(o + 92);
    if (S8(opp + 592) != 0) { *B(opp + 270) = 1; *B(opp + 592) = 0; }
    if (S8(o + 373) == 0) {
        uint32_t held = *H(o + 362), v = *W(o + 96);
        uint32_t d = (held & 2) ? v : (held & 1) ? 0u - v : 0;
        *W(o + 16) = *W(o + 16) + d;
    } else {
        uint32_t dir = *W(o + 828);
        if (dir != 0) {
            uint32_t wait = *W(o + 832);
            if (wait != 0) *W(o + 832) = wait - 1;
            else {
                uint32_t n = *W(o + 836);
                if (n != 0) {
                    *W(o + 836) = n - 1;
                    uint32_t v = *W(o + 96);
                    if ((int32_t)dir < 0) v = 0u - v;
                    if (*B(o + 11) != 0) v = 0u - v;
                    *W(o + 16) = *W(o + 16) + v;
                }
            }
        }
    }
    call1_round158(c, o, f_08861848, 0x08944100u);
    frame_out_round158(c, ra);
}



void f_0886B144(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_088D3EC0(Cpu *c);

static void frame_s0_out_shapes442(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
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

SFA_FUNC(089C3284, flag_up_089C3284) { if_flag_up_call_then(c, 77, 7, 0x5Bu, f_0886B144, 0x089C32B4u, f_088D3EC0, 0x089C32BCu); }

SFA_FUNC(089B6F28, two_tables_089B6F28) { two_tables_then(c, 192, 7, 0x2u, 0x08AA7148u, 0x089B6F64u, 0x08AA7160u, 0x089B6F84u, f_0886DDCC, 0x089B6F8Cu); }

SFA_FUNC(089C2FB8, two_tables_089C2FB8) { two_tables_then(c, 192, 7, 0x2u, 0x08AB1694u, 0x089C2FF4u, 0x08AB16A4u, 0x089C3014u, f_0886DDCC, 0x089C301Cu); }



SFA_FUNC(088F97A0, step_088F97A0) { run_step(c, *B(ARG(0) + 7), 0x08A497BCu, 5, 0x088F97C8u); }

SFA_FUNC(08911800, step_08911800) { run_step(c, *B(ARG(0) + 7), 0x08A5AE58u, 5, 0x08911828u); }

SFA_FUNC(08911898, step_08911898) { run_step(c, *B(ARG(0) + 7), 0x08A5AE60u, 5, 0x089118C0u); }

SFA_FUNC(08911C68, step_08911C68) { run_step(c, *B(ARG(0) + 7), 0x08A5AE80u, 5, 0x08911C90u); }

SFA_FUNC(08911D00, step_08911D00) { run_step(c, *B(ARG(0) + 7), 0x08A5AE88u, 5, 0x08911D28u); }

SFA_FUNC(08911DC4, step_08911DC4) { run_step(c, *B(ARG(0) + 7), 0x08A5AE90u, 5, 0x08911DECu); }

SFA_FUNC(0891578C, step_0891578C) { run_step(c, *B(ARG(0) + 7), 0x08A5FF58u, 5, 0x089157B4u); }

SFA_FUNC(0896E1FC, step_0896E1FC) { run_step(c, *B(ARG(0) + 7), 0x08A8DF1Cu, 5, 0x0896E224u); }

SFA_FUNC(0899FCEC, step_0899FCEC) { run_step(c, *B(ARG(0) + 7), 0x08A9BFE0u, 5, 0x0899FD14u); }

SFA_FUNC(089B6B10, step_089B6B10) { run_step(c, *B(ARG(0) + 7), 0x08AA711Cu, 5, 0x089B6B38u); }

SFA_FUNC(089B6BFC, step_089B6BFC) { run_step(c, *B(ARG(0) + 7), 0x08AA7128u, 5, 0x089B6C24u); }

SFA_FUNC(089B6CCC, step_089B6CCC) { run_step(c, *B(ARG(0) + 7), 0x08AA7130u, 5, 0x089B6CF4u); }

SFA_FUNC(089B6E74, step_089B6E74) { run_step(c, *B(ARG(0) + 7), 0x08AA713Cu, 5, 0x089B6E9Cu); }

SFA_FUNC(089C22EC, step_089C22EC) { run_step(c, *B(ARG(0) + 7), 0x08AB1620u, 5, 0x089C2314u); }

SFA_FUNC(089C23B8, step_089C23B8) { run_step(c, *B(ARG(0) + 7), 0x08AB1628u, 5, 0x089C23E0u); }

SFA_FUNC(089C2504, step_089C2504) { run_step(c, *B(ARG(0) + 7), 0x08AB163Cu, 5, 0x089C252Cu); }

SFA_FUNC(089C2AD4, step_089C2AD4) { run_step(c, *B(ARG(0) + 7), 0x08AB166Cu, 5, 0x089C2AFCu); }

SFA_FUNC(089C2D38, step_089C2D38) { run_step(c, *B(ARG(0) + 7), 0x08AB1680u, 5, 0x089C2D60u); }

SFA_FUNC(089C2EE0, step_089C2EE0) { run_step(c, *B(ARG(0) + 7), 0x08AB168Cu, 5, 0x089C2F08u); }



/* (fighter): move number (+656) 0x11 unless +80 is set. */
static void move_11_unless_80(gaddr f) { if (S8(f + 80) == 0) *B(f + 656) = 0x11; }

SFA_FUNC(089B7590, nothing_089B7590) { (void)c; }

SFA_FUNC(089B7598, nothing_089B7598) { (void)c; }

SFA_FUNC(088F9788, move_11_unless_80_a) { move_11_unless_80(ARG(0)); }

SFA_FUNC(08964F18, move_11_unless_80_b) { move_11_unless_80(ARG(0)); }



/* (object): x moved by its speed (+11 set: back, clear: forward / the other way round), changed by
   +104; y before or after. */
static void move_x(gaddr o, int plus_when_facing) {
    uint32_t v = *W(o + 96);
    int plus = (*B(o + 11) != 0) == plus_when_facing;
    *W(o + 16) += plus ? v : 0u - v;
    *W(o + 96) = v + *W(o + 104);
}

static void move_y(gaddr o) {
    uint32_t vy = *W(o + 100);
    *W(o + 20) += vy;
    *W(o + 100) = vy + *W(o + 108);
}

/* (object): x the way it faces, stopped once the speed goes negative; then y. */
SFA_FUNC(0899FC90, move_x_stop_then_y_b) {
    gaddr o = ARG(0);
    move_x(o, 1);
    if ((int32_t)*W(o + 96) < 0) { *W(o + 96) = 0; *W(o + 104) = 0; }
    move_y(o);
}



/* (object): y (+20) moved by its speed (+100), which changes by +108; the new speed back. */
static uint32_t move_y_tiny2(gaddr o) {
    uint32_t speed = *W(o + 100), accel = *W(o + 108);
    *W(o + 20) += speed;
    *W(o + 100) = speed + accel;
    return speed + accel;
}

SFA_FUNC(08963984, move_y_f) { move_y_tiny2(ARG(0)); }

