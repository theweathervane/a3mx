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
#include "frames.h"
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

/* ---- the guard a fighter chooses, and what a guard takes off the damage ---- */

#define GAME_G         0x08E75910u
#define G_MODE_G       114           /* s8: 2 the mode with marked guard sides */
#define MARKED_SIDES   0x0950FF6Bu   /* a bit for each side that guards by itself */
#define MARKED_HOW     0x0950FF6Au   /* 2: only in half the cases */
#define CUT_SIDES      0x0950FF6Fu   /* a bit for each side; bit 7: only in half the cases */
#define HIT_RECORD     0x09358410u   /* +24 the attacker, +44 set when this hit cannot be cut */
#define F_GUARD_COUNT  82            /* s16 */
#define F_PRESSED_G    760           /* u16: the buttons pressed now */
#define F_HELD_754     754           /* u16: the directions held two frames back */
#define F_HELD_756     756           /* u16: last frame */
#define F_HELD_758     758
#define F_CUT_ROW      647           /* s8 */
#define F_GUARDS       651
#define F_698          698
#define F_669          669
#define F_670          670
#define GUARD_CHANCES  0x08A22AA0u
#define CUT_ROWS       0x08A21EACu   /* s8 by row + kind: 0 by half, 1 - 4 by 1/4 - 1/32 */

void f_08877258(Cpu *c);   /* (fighter, chances): whether it happens, by the CPU's level */
void f_08821368(Cpu *c);   /* (): a random number */

static void guards(gaddr fighter) { *B(fighter + F_698) = 0; *B(fighter + F_GUARDS) = 1; }
static int one_of_guard_pairs(uint32_t pressed) {
    static const uint16_t PAIRS[8] = { 0x280, 0x380, 0x60, 0x70, 0x300, 0x180, 0x30, 0x50 };
    for (int i = 0; i < 8; i++) if (pressed == PAIRS[i]) return 1;
    return 0;
}

/* (fighter): while it has health, its guard count runs down. At 0 the CPU guards by a chance by its
   level. Before 0 a person guards holding back with one of eight button pairs pressed; in mode 2 at
   count 6 a marked side guards as well (in half the cases when so marked). */
SFA_FUNC(0885ECE8, fighter_guard_choice) {
    gaddr fighter = ARG(0);
    if (S16(fighter + F_HEALTH) < 0) return;
    int32_t count = S16(fighter + F_GUARD_COUNT);
    if (count == 0) return;
    int16_t left = (int16_t)(count - 1);
    *H(fighter + F_GUARD_COUNT) = (uint16_t)left;
    int cpu = S8(fighter + F_IS_CPU) != 0;
    if (left == 0) {
        if (!cpu) return;
        ARG(0) = fighter; ARG(1) = GUARD_CHANCES; f_08877258(c);
        if (RESULT != 0) guards(fighter);
        return;
    }
    if (cpu) return;
    if (S8(GAME_G + G_MODE_G) == 2 && left == 6 && (*B(MARKED_SIDES) & (1u << (S8(fighter + F_ID) & 31)))) {
        if (*B(MARKED_HOW) != 2) { guards(fighter); return; }
        f_08821368(c);
        if ((RESULT & 1) == 0) guards(fighter);
        return;
    }
    if ((*H(fighter + F_HELD) & 3) != 0 && one_of_guard_pairs(*H(fighter + F_PRESSED_G) & 0x3F0)) guards(fighter);
}

/* (fighter, damage): the damage after a guard's cut. A person's guard (against a person pressing
   nothing, a hit that can be cut, buttons pressed or back held now but not before) or a marked side in
   mode 2 sets +669 = 4 and +670 = 11, and the damage is cut by its row's entry (from row 16 by 1/32). */
SFA_FUNC(08871ED0, guard_damage_cut) {
    gaddr fighter = ARG(0);
    uint32_t damage = ARG(1);
    gaddr attacker = *W(HIT_RECORD + 24);
    uint32_t kind = 0;
    int guard = 0;
    if (S8(GAME_G + G_MODE_G) == 2) {
        uint32_t marks = *B(CUT_SIDES);
        if (marks & (1u << (S8(fighter + F_ID) & 31))) {
            if ((marks & 0x80) == 0) guard = 1;
            else { f_08821368(c); if (RESULT & 0x80) guard = 1; }
        }
    }
    if (!guard && S8(fighter + F_IS_CPU) == 0 && *B(HIT_RECORD + 44) == 0
        && !(S8(attacker + F_IS_CPU) == 0 && *H(attacker + F_PRESSED_G) != 0)) {
        if (*H(fighter + F_PRESSED_G) != 0) guard = 1;
        else {
            uint32_t now = *H(fighter + F_HELD_756);
            kind = (*H(fighter + F_HELD_754) & ~now) == 0 ? 2 : 1;
            if ((now & ~(uint32_t)*H(fighter + F_HELD_758)) != 0) guard = 1;
        }
    }
    if (guard) {
        *B(fighter + F_669) = 4;
        *B(fighter + F_670) = 0xB;
        int32_t row = S8(fighter + F_CUT_ROW);
        uint32_t cut = row < 16 ? (uint32_t)(int32_t)S8(CUT_ROWS + (uint32_t)row + kind) : 4;
        if (cut == 0) damage >>= 1;
        else if (cut < 5) damage -= damage >> (cut + 1);
    }
    RETURN(damage);
}

/* ---- a round's next part for a fighter ---- */

#include "../select/slot_tables.h"

#define B_FIRST_HIT_G  53            /* s8: -1 once the round's first part has passed */
#define F_SETTLED_G    270
#define F_KEEPS_656    572           /* s8 */
#define F_656          656
#define F_502_G        502
#define BATTLE_WORD_356 356

void f_0886B4D4(Cpu *c);   /* (fighter): its battle word's record */
void f_0885ECE8(Cpu *c);   /* fighter_guard_choice */

/* The stun gauge down by 0x48, not under 0. */
static void stun_gauge_down(gaddr fighter) {
    int16_t left = (int16_t)(S16(fighter + F_STUN_GAUGE) - 0x48);
    *H(fighter + F_STUN_GAUGE) = (uint16_t)(left < 0 ? 0 : left);
}

/* (fighter): the round's next part, some flags cleared (+656 unless +572); a stun ends (+251 / +502
   cleared) and takes 0x48 off the stun gauge (its own with no partners, else both of its side's); the
   first part of the round marks the battle word's +356 = 8; a guard count of 8, then the guard choice. */
SFA_FUNC(0885EB74, fighter_round_part_reset) {
    gaddr fighter = ARG(0);
    *B(fighter + F_SETTLED_G) = 0;
    *B(fighter + 7) = (uint8_t)(*B(fighter + 7) + 1);
    *B(fighter + 573) = 0; *B(fighter + 560) = 0; *B(fighter + 561) = 0; *B(fighter + 562) = 0;
    if (S8(fighter + F_KEEPS_656) == 0) *B(fighter + F_656) = 0;
    if (S16(fighter + F_STUNNED) != 0) {
        *H(fighter + F_STUNNED) = 0;
        *B(fighter + F_SUPER_FREEZE) = 0;
        *B(fighter + F_502_G) = 0;
        if (S16(BATTLE + B_LAYOUT) == 0) stun_gauge_down(fighter);
        else {
            uint32_t first = (S8(fighter + F_ID) & 2) ? 2 : 0;
            stun_gauge_down(fighter_at(first)); stun_gauge_down(fighter_at(first + 1));
        }
    }
    if (S8(BATTLE + B_FIRST_HIT_G) == 0) {
        *B(BATTLE + B_FIRST_HIT_G) = 0xFF;
        ARG(0) = fighter; ARG(1) = 0xFFFFFFFFu; f_0886B4D4(c);
        *B(RESULT + BATTLE_WORD_356) = 8;
    }
    *H(fighter + F_GUARD_COUNT) = 8;
    ARG(0) = fighter; ARG(1) = 0xFFFFFFFFu; f_0885ECE8(c);
}

void f_08862FF0(Cpu *c);   /* (fighter): the fighters pushed apart */

/* (fighter): at the round part's start its reset, later its guard choice (each given the step); then
   the fighters pushed apart. */
SFA_FUNC(0885EB2C, fighter_round_step) {
    gaddr fighter = ARG(0);
    uint32_t step = *B(fighter + 7);
    ARG(0) = fighter; ARG(1) = step;
    if (step == 0) f_0885EB74(c); else f_0885ECE8(c);
    ARG(0) = fighter; f_08862FF0(c);
}

/* ---- a block landing ---- */

#define F_BLOCKS       649           /* s8 */
#define F_GUARD_LEFT   556           /* s8 */
#define F_GUARD_KEPT   646
#define F_LAST_PUSH    650           /* s8 */
#define F_PUSH_TIME    816           /* a word */
#define F_790_G        790
#define BLOCK_CLASSES  0x08A213F4u   /* s8 by character */
#define BLOCK_BASES    0x08A191F0u   /* s8 by class */
#define BLOCK_BY_PUSH  0x08A191F6u   /* s8 by +650, to 16 */
#define BLOCK_CHANCES  0x08A19206u   /* s8 [32] */

void f_08861724(Cpu *c);   /* (fighter, n): animation n of its third list */

/* (fighter): a block lands: its guard kept, the counts cleared and its blocks counted. A score from its
   character's class, its last push (8 from 16), less 1, 2 or 4 for being one, two or more blocks ahead
   of the opponent, and a random term, sets how long the push lasts (0x3C - 0x54; twice against an
   opponent in state 3) and, outside mode 2, how much guard it costs (4 - 0x14, keeping at least 16).
   Then the block's animation: 0x12 in the air, 0xF crouching, 0xC standing. */
SFA_FUNC(0885CA48, block_lands) {
    gaddr fighter = ARG(0), opponent = *W(fighter + F_OPPONENT);
    *B(fighter + F_GUARD_KEPT) = (uint8_t)S8(fighter + F_GUARD_LEFT);
    int32_t blocks = S8(fighter + F_BLOCKS);
    *B(fighter + 699) = 0; *B(fighter + 700) = 0; *B(fighter + 555) = 0; *B(fighter + 557) = 0;
    *B(fighter + F_BLOCKS) = (uint8_t)(blocks + 1);
    int32_t score = S8(BLOCK_BASES + (uint32_t)(int32_t)S8(BLOCK_CLASSES + (uint32_t)(int32_t)S8(fighter + 338)));
    int32_t push = S8(fighter + F_LAST_PUSH);
    score += push < 16 ? S8(BLOCK_BY_PUSH + (uint32_t)push) : 8;
    int32_t ahead = S8(fighter + F_BLOCKS) - S8(opponent + F_BLOCKS);
    int32_t less = ahead <= 0 ? 0 : (uint32_t)ahead >= 3u ? -4 : (uint32_t)ahead < 2u ? -1 : -2;
    ARG(0) = (uint32_t)score;
    f_08821368(c);
    int32_t v = score + less + S8(BLOCK_CHANCES + (RESULT & 0x1F));
    int32_t cost; uint32_t time;
    if (v < 0 || v >= 8) { cost = 0x14; time = 0x54; }
    else if (v >= 7) { cost = 0x10; time = 0x4E; }
    else if (v >= 4) { cost = 0xC; time = 0x48; }
    else if (v >= 3) { cost = 8; time = 0x42; }
    else { cost = 4; time = 0x3C; }
    *W(fighter + F_PUSH_TIME) = time;
    if (S8(opponent + F_790_G) == 3) *W(fighter + F_PUSH_TIME) = *W(fighter + F_PUSH_TIME) << 1;
    if (S8(GAME_G + G_MODE_G) != 2) {
        *B(fighter + F_GUARD_LEFT) = (uint8_t)(S8(fighter + F_GUARD_LEFT) - cost);
        if (S8(fighter + F_GUARD_LEFT) < 16) *B(fighter + F_GUARD_LEFT) = 0x10;
    }
    ARG(0) = fighter;
    ARG(1) = S8(fighter + F_AIRBORNE) != 0 ? 0x12 : S8(fighter + F_CROUCHING) == 0 ? 0xC : 0xF;
    f_08861724(c);
}


void f_0885E9A4(Cpu *c);
void f_0885EA78(Cpu *c);
void f_08861724(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_088637CC(Cpu *c);
void f_08866A84(Cpu *c);
void f_08866D4C(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887C5CC(Cpu *c);

/* After landing from a hit (fighter): set down by 0x08861724 0x14, or a recovery (0x0885EA78 when
   0x0885E9A4 allows); the common part: +7 on, +73 cleared, +82 = 4, +20 = +132 (16.16), +560..+562 /
   +586 / +587 cleared, +656 = 4 for kind 9 with +540, else cleared; a free hit slot takes 0x32 off +699
   (cleared from 180) with +599 = 1 and +598 = 0x18; 0x0887C5CC and 0x088637CC; then 0x0886E3CC (9, 8)
   unless +702. */
static void land_from_hit(Cpu *c, gaddr o, const uint32_t back[6]) {
    *B(o + 7) = (uint8_t)(*B(o + 7) + 1);
    int32_t y = S16(o + 132);
    *B(o + 73) = 0; *H(o + 82) = 4;
    *W(o + 20) = (uint32_t)y << 16;
    *B(o + 560) = 0; *B(o + 561) = 0; *B(o + 562) = 0; *B(o + 586) = 0; *B(o + 587) = 0;
    int32_t k = S8(o + 338);
    *B(o + 656) = 0;
    if (k == 9 && S8(o + 540) != 0) *B(o + 656) = 4;
    if (S16(o + 112) >= 0) {
        uint8_t v = (uint8_t)(*B(o + 699) - 0x32);
        *B(o + 599) = 1; *B(o + 699) = v; *B(o + 598) = 0x18;
        if (!(*B(o + 699) < 180)) *B(o + 699) = 0;
    }
    ARG(0) = o; f_0887C5CC(c);
    ARG(0) = o; f_088637CC(c);
    ARG(0) = o; f_0885E9A4(c);
    if (RESULT != 0) { ARG(0) = o; f_0885EA78(c); }
    else { ARG(0) = o; ARG(1) = 0x14; f_08861724(c); }
    if (S8(o + 702) == 0) {
        ARG(0) = o; ARG(1) = 9; ARG(2) = 8; c->r[31] = back[5]; f_0886E3CC(c);
    }
}

/* (fighter): a knocked-up fall: 0x08866A84 passes to 0x08866D4C; else 0x08862004 and, falling on
   landing, the common landing from a hit; in the air ticked (unless the opponent's +251 while rising).
   A frame keeping s0, s1 (the opponent). */
SFA_FUNC(0885DB78, hit_fall_land) {
    gaddr o = ARG(0);
    uint32_t s0 = get_s(c, 0), s1 = get_s(c, 1), ra = return_address(c);
    frame_alloc(c, 0x20);
    *W(frame_at(c, 16)) = s0; set_s(c, 0, o);
    *W(frame_at(c, 20)) = s1; *W(frame_at(c, 24)) = ra;
    gaddr p = *W(o + 92); set_s(c, 1, p);
    ARG(0) = o; f_08866A84(c);
    if (RESULT != 0) { ARG(0) = o; f_08866D4C(c); }
    else {
        ARG(0) = o; f_08862004(c);
        if (RESULT == 0) {
            if (S8(p + 251) == 0 || (int32_t)*W(o + 100) < 0) { ARG(0) = o; f_08861848(c); }
        } else if ((int32_t)*W(o + 100) < 0) {
            static const uint32_t b[6] = { 0x0885DC64u, 0x0885DC6Cu, 0x0885DC74u, 0x0885DC84u, 0x0885DC94u, 0x0885DCACu };
            land_from_hit(c, o, b);
        }
    }
    set_s(c, 0, s0); set_s(c, 1, s1); set_return_address(c, ra); frame_free(c, 0x20);
}

/* (fighter): 0x08862004 and, falling on landing, the common landing from a hit; in the air ticked
   (unless the opponent's +251 while rising). A frame keeping s0, s1 (the opponent). */
SFA_FUNC(0885E6B0, hit_fall_land_b) {
    gaddr o = ARG(0);
    uint32_t s0 = get_s(c, 0), s1 = get_s(c, 1), ra = return_address(c);
    frame_alloc(c, 0x20);
    *W(frame_at(c, 16)) = s0; set_s(c, 0, o);
    *W(frame_at(c, 20)) = s1; *W(frame_at(c, 24)) = ra;
    gaddr p = *W(o + 92); set_s(c, 1, p);
    ARG(0) = o; f_08862004(c);
    if (RESULT == 0) {
        if (S8(p + 251) == 0 || (int32_t)*W(o + 100) < 0) { ARG(0) = o; f_08861848(c); }
    } else if ((int32_t)*W(o + 100) < 0) {
        static const uint32_t b[6] = { 0x0885E77Cu, 0x0885E784u, 0x0885E78Cu, 0x0885E79Cu, 0x0885E7ACu, 0x0885E7C4u };
        land_from_hit(c, o, b);
    }
    set_s(c, 0, s0); set_s(c, 1, s1); set_return_address(c, ra); frame_free(c, 0x20);
}
