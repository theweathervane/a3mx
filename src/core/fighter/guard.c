/* Blocking, being knocked up, and getting back up.
 *
 * While a fighter blocks, a counter (+127) runs: each frame it is pushed back a little, may switch
 * between a standing and a crouching guard, and shakes while the opponent's super freezes the
 * screen. A guard that breaks is a guard crush. The file ends with the ways a fighter stands up
 * again: after a stun, at the end of a round, or just after lying down.
 *
 * Several of these answer nothing of their own: what the PSP code leaves as the result is whatever
 * the last function called answered, kept here by calling the same functions in the same order.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../guest_mem.h"

void f_08864044(Cpu *c); void f_08863F80(Cpu *c); void f_0885CD4C(Cpu *c); void f_08862C48(Cpu *c);
void f_088629CC(Cpu *c);

void f_08861848(Cpu *c);   /* (fighter): its animation ticked */
void f_0886163C(Cpu *c);   /* (fighter, n): animation n of its first list */
void f_08861724(Cpu *c);   /* (fighter, n): animation n of its third list */
void f_088619EC(Cpu *c);   /* (fighter): ticked while it moves */
void f_08881F70(Cpu *c);   /* (fighter): a guard spark beside it */
void f_0885CE18(Cpu *c);   /* (fighter): the animation for its reaction */
void f_0885D164(Cpu *c);   /* (fighter): the reaction's own step */
void f_0885D080(Cpu *c);   /* (fighter): one of its two hit voices */
void f_0885D0F0(Cpu *c);   /* (fighter): its knocked-up voice */
void f_08863850(Cpu *c); void f_08863130(Cpu *c);
void f_08880C38(Cpu *c); void f_08880C54(Cpu *c);   /* (fighter): the two guard crush effects */
void f_0887C408(Cpu *c);   /* (object, side, cue): a sound from where it stands */
void f_08880568(Cpu *c);   /* (fighter): the stun's flash */
void f_0885DB78(Cpu *c); void f_0885E6B0(Cpu *c);   /* (fighter): the fall after a knock-up, two kinds */
void f_088728B0(Cpu *c);   /* (fighter, input): its team's input */
void f_08863600(Cpu *c); void f_08867060(Cpu *c);
void f_088632C4(Cpu *c);   /* (): whether both leading fighters are winning poses away */
void f_08863504(Cpu *c);   /* (fighter): picks its win pose */
void f_08862B84(Cpu *c);   /* (fighter): whether its partner waits for it */

#define BATTLE          0x092E1228u
#define B_WINNERS       12            /* a bit for each side */
#define B_ROUND_OVER    13
#define B_LAYOUT        56            /* s16: 0 one against one */
#define B_76            76
#define FIGHTER(n)      (0x092E3EA0u + (uint32_t)(n) * 0x498u)

#define F_STATE         4             /* four bytes */
#define F_FACING        11
#define F_X             18            /* s16 */
#define F_AIRBORNE      73
#define F_OPPONENT      92
#define F_HEALTH        112           /* s16 */
#define F_BLOCKING      116           /* 1 while a guard is held */
#define F_REACTION      117
#define F_SIDE          121
#define F_GUARD_TIME    127           /* s8: frames of guard stun left */
#define F_FALL_SIDE     134
#define F_SUPER_FREEZE  251           /* its super has frozen the screen */
#define F_STUNNED       252           /* s16 */
#define F_PUSH          268           /* s16: this frame's push-back */
#define F_FRAME         296           /* the animation frame's data: +5 its reaction */
#define F_ID            337
#define F_STUN_GAUGE    366           /* s16 */
#define F_IS_CPU        373
#define F_CROUCHING     696
#define F_TOWARDS       697           /* the facing that looks at the opponent */
#define F_HELD          752           /* u16: 1 right (back or towards by side), 4 down */

#define GUARD_PUSH      0x08A17FC8u   /* s16 by the guard time left */
#define REACTION_ANIMS  0x08A18F3Cu   /* a byte by reaction */
#define ANIM_STAND_GUARD  0xC
#define ANIM_CROUCH_GUARD 0xF
#define CUE_GUARD_CRUSH   0x2C

static void set_state(gaddr fighter, int a, int b, int d, int e) {
    *B(fighter + F_STATE) = (uint8_t)a; *B(fighter + F_STATE + 1) = (uint8_t)b;
    *B(fighter + F_STATE + 2) = (uint8_t)d; *B(fighter + F_STATE + 3) = (uint8_t)e;
}

static void face_opponent(gaddr fighter) { *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS); }

/* ---- while blocking ----------------------------------------------------------------------- */

/* (fighter): while a guard is held, stand or crouch: a player by the stick (not held back: the
   guard animation just goes on), the computer by its opponent (crouching for one with +310 or
   crouching itself, standing for one in the air). */
SFA_FUNC(08864044, guard_stance) {
    gaddr fighter = ARG(0);
    if (*B(fighter + F_BLOCKING) != 1 || S8(fighter + F_GUARD_TIME) == 0 || *B(*W(fighter + F_FRAME) + 5) == 0) return;
    int crouch;
    if (S8(fighter + F_IS_CPU) == 0) {
        uint32_t held = *H(fighter + F_HELD);
        if ((held & 1) == 0) { CALL1(f_08861848, fighter); return; }
        crouch = (held & 4) != 0;
    } else {
        gaddr opponent = *W(fighter + F_OPPONENT);
        if (S8(opponent + 310) != 0) crouch = 1;
        else if (S8(opponent + F_AIRBORNE) != 0) crouch = 0;
        else crouch = S8(opponent + F_CROUCHING) != 0;
    }
    *B(fighter + F_CROUCHING) = (uint8_t)crouch;
    CALL2(f_08861724, fighter, crouch ? ANIM_CROUCH_GUARD : ANIM_STAND_GUARD);
}

/* (fighter): a guard held through the opponent's super: the stance, a spark on odd frames (on the
   ground, unless +238), and a shake: one pixel away from the hit (two once its health is gone), and
   three back and forth by the guard time. */
SFA_FUNC(08863F80, guard_shake) {
    gaddr fighter = ARG(0);
    CALL1(f_08864044, fighter);
    *B(fighter + 541) = 0;
    if ((S16(fighter + 82) & 1) && S8(fighter + 238) == 0 && S8(fighter + F_AIRBORNE) == 0) CALL1(f_08881F70, fighter);
    *B(fighter + 541) = 1;
    int away = S8(fighter + F_FALL_SIDE) != 0 ? 1 : -1;
    if (S16(fighter + F_HEALTH) < 0) away *= 2;
    *H(fighter + F_X) = (uint16_t)(S16(fighter + F_X) + away);
    int shake = *B(fighter + F_FACING) != 0 ? 3 : -3;
    if (S8(fighter + F_GUARD_TIME) & 1) shake = -shake;
    *H(fighter + F_X) = (uint16_t)(S16(fighter + F_X) + shake);
}

/* (fighter): a frame of guard stun. While it lasts: the shake during the opponent's super, and the
   push-back for the time left, away from the hit. When it runs out the fighter goes to its next
   step: the reaction's animation for reaction 0x21, else the reaction's own step. */
SFA_FUNC(0885CD4C, guard_stun) {
    gaddr fighter = ARG(0);
    int8_t left = (int8_t)(S8(fighter + F_GUARD_TIME) - 1);
    *B(fighter + F_GUARD_TIME) = (uint8_t)left;
    if (left < 0) {
        *B(fighter + F_STATE + 3) = 0;
        *B(fighter + F_STATE + 2) = (uint8_t)(*B(fighter + F_STATE + 2) + 1);
        *B(fighter + F_GUARD_TIME) = 0;
        CALL1(*B(fighter + F_REACTION) == 0x21 ? f_0885CE18 : f_0885D164, fighter);
        return;
    }
    if (S8(*W(fighter + F_OPPONENT) + F_SUPER_FREEZE) != 0) CALL1(f_08863F80, fighter);
    int push = S16(GUARD_PUSH + (uint32_t)(S8(fighter + F_GUARD_TIME) * 2));
    *H(fighter + F_PUSH) = (uint16_t)(S8(fighter + F_FALL_SIDE) != 0 ? -push : push);
    CALL1(f_088619EC, fighter);
}

/* What every guard reaction starts with. */
static void guard_begins(Cpu *c, gaddr fighter) {
    *B(fighter + F_BLOCKING) = 0; *B(fighter + 631) = 0; *B(fighter + 587) = 0;
}

/* (fighter): a guard reaction starts: it faces the opponent, with its voice and the animation for
   its reaction (the next one with +588), and the guard stun's first frame when there is none. */
SFA_FUNC(0885C2C4, guard_react) {
    gaddr fighter = ARG(0);
    guard_begins(c, fighter);
    face_opponent(fighter);
    CALL1(f_0885D080, fighter);
    uint32_t anim = *B(REACTION_ANIMS + *B(fighter + F_REACTION));
    if (S8(fighter + 588) != 0) anim = (anim + 1) & 0xFFFF;
    CALL2(f_08861724, fighter, anim);
    CALL1(f_08863850, fighter);
    if (S8(fighter + F_GUARD_TIME) == 0) CALL1(f_0885CD4C, fighter);
}

/* A guard crush starts (+656 its kind): voice, the reaction's animation, its effect the first time
   (`shown` is the fighter's flag for that), and its sound. */
static void guard_crush(Cpu *c, gaddr fighter, int kind, uint32_t shown, GuestFunc effect) {
    guard_begins(c, fighter);
    *B(fighter + 656) = (uint8_t)kind;
    CALL1(f_0885D080, fighter);
    CALL1(f_0885CE18, fighter);
    if (S8(fighter + shown) == 0) {
        *B(fighter + shown) = 1;
        CALL1(effect, fighter);
    }
    CALL3(f_0887C408, fighter, (uint32_t)S8(fighter + F_ID), CUE_GUARD_CRUSH);
    if (S8(fighter + F_GUARD_TIME) == 0) CALL1(f_0885CD4C, fighter);
}
SFA_FUNC(0885C5E0, guard_crush_1) { guard_crush(c, ARG(0), 1, 561, f_08880C38); }
SFA_FUNC(0885C6C4, guard_crush_2) { guard_crush(c, ARG(0), 2, 560, f_08880C54); }

/* ---- knocked up --------------------------------------------------------------------------- */

/* A hit sends the fighter into the air: its move's flags are cleared, it is airborne (-1), with its
   voice, the stun's flash if that stunned it, and the first frame of its fall. */
static void knock_up(Cpu *c, gaddr fighter, GuestFunc fall) {
    *B(fighter + 235) = 0;
    *B(fighter + F_STATE + 3) = (uint8_t)(*B(fighter + F_STATE + 3) + 1);
    *B(fighter + F_CROUCHING) = 0; *B(fighter + 541) = 0; *B(fighter + 604) = 0;
    if (S8(fighter + 313) != 0) *B(fighter + 770) = 1;
    CALL1(f_08863130, fighter);
    CALL1(f_0885D0F0, fighter);
    *B(fighter + F_AIRBORNE) = 0xFF;
    if (S8(fighter + 702) != 0) CALL1(f_08880568, fighter);
    CALL1(fall, fighter);
}
SFA_FUNC(0885DAFC, knock_up_a) { knock_up(c, ARG(0), f_0885DB78); }
SFA_FUNC(0885E634, knock_up_b) { knock_up(c, ARG(0), f_0885E6B0); }

/* ---- getting up --------------------------------------------------------------------------- */

/* The stun is over: the stun gauge drops by 0x48 (not below 0), the fighter's own in one against
   one, else both of its team's. */
static void stun_ends(gaddr fighter) {
    if (S16(fighter + F_STUNNED) == 0) return;
    *H(fighter + F_STUNNED) = 0;
    *B(fighter + F_SUPER_FREEZE) = 0;
    gaddr team[2] = { fighter, 0 };
    if (S16(BATTLE + B_LAYOUT) != 0) {
        int first = (S8(fighter + F_ID) & 2) ? 2 : 0;
        team[0] = FIGHTER(first); team[1] = FIGHTER(first + 1);
    }
    for (int i = 0; i < 2 && team[i] != 0; i++) {
        int16_t gauge = (int16_t)(S16(team[i] + F_STUN_GAUGE) - 0x48);
        *H(team[i] + F_STUN_GAUGE) = (uint16_t)(gauge < 0 ? 0 : gauge);
    }
}

/* (fighter): up from a stun: state 1 / 5 / 0 / 0, facing the opponent, its standing animation. */
SFA_FUNC(08862C48, stun_recover) {
    gaddr fighter = ARG(0);
    stun_ends(fighter);
    set_state(fighter, 1, 5, 0, 0);
    *B(fighter + F_SUPER_FREEZE) = 0;
    face_opponent(fighter);
    CALL2(f_0886163C, fighter, 0);
    *B(fighter + 772) = 0;
}

/* (fighter): up at the end of a round: as above, but a fighter of the winning side (unless the
   battle's +76) goes to state 1 / 4 with its team's input 3 recorded. */
SFA_FUNC(088629CC, stun_recover_end) {
    gaddr fighter = ARG(0);
    stun_ends(fighter);
    int step = 5;
    if (S8(BATTLE + B_76) == 0 && (S8(BATTLE + B_WINNERS) & (1 << ((uint32_t)S8(fighter + F_SIDE) & 31)))) {
        CALL2(f_088728B0, fighter, 3);
        CALL1(f_08863600, fighter);
        step = 4;
    }
    set_state(fighter, 1, step, 0, 0);
    *B(fighter + F_SUPER_FREEZE) = 0;
    face_opponent(fighter);
    CALL2(f_0886163C, fighter, 0);
    CALL1(f_08867060, fighter);
}

/* (fighter): which way it gets up: the round's end; a win pose when both leaders are ready for
   theirs; the stun recovery when its partner waits; otherwise it stands (or stays crouched), facing
   the opponent. */
SFA_FUNC(088622E8, stand_up) {
    gaddr fighter = ARG(0);
    if (S8(BATTLE + B_ROUND_OVER) != 0) { CALL1(f_088629CC, fighter); return; }
    if (CALL1(f_088632C4, fighter) != 0) { CALL1(f_08863504, fighter); return; }
    if (CALL1(f_08862B84, fighter) != 0) { CALL1(f_08862C48, fighter); return; }
    int crouching = S8(fighter + F_CROUCHING) != 0;
    face_opponent(fighter);
    set_state(fighter, 1, 0, 4, crouching);
    CALL2(f_0886163C, fighter, crouching ? 0xD : 0xA);
}
