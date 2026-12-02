/* A fighter's steps while it is free to act: jumping, falling, landing, recovering, ending a move,
 * and holding a block.
 *
 * Nearly all of them end the same way, by trying the ways out in turn: is the fighter taunting, is
 * a special or an attack due, should it stand up; the first that says yes takes the frame, and
 * otherwise the animation just goes on. Each way out is a pair of functions, a question and what to
 * do on yes (try_then). A player's fighter and a computer's take different ways out.
 *
 * Several of these answer nothing of their own: what the PSP code leaves as the result is whatever
 * the last function called answered, kept here by calling the same functions in the same order.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../frames.h"
#include "../guest_mem.h"

void rt_call_indirect(Cpu *c, uint32_t addr);

void f_08863D24(Cpu *c); void f_08863D4C(Cpu *c); void f_08863B40(Cpu *c); void f_0887BE00(Cpu *c);
void f_08861F68(Cpu *c);
/* the ways out: (fighter) each */
void f_088639C0(Cpu *c); void f_088639CC(Cpu *c);   /* attack buttons pressed? / the special or move they start */
void f_08862484(Cpu *c); void f_088628EC(Cpu *c);   /* an attack due? / it starts */
void f_088622CC(Cpu *c); void f_088622E8(Cpu *c);   /* should it stand up? / the stand-up choice (fighter/guard.c) */
void f_088623BC(Cpu *c); void f_088623E4(Cpu *c);   /* holding down? / it crouches */
void f_088632C4(Cpu *c); void f_08863504(Cpu *c);   /* both leaders ready for a win pose? / the pose */
void f_08862B84(Cpu *c); void f_08862C48(Cpu *c);   /* its partner waits? / up from the stun */
void f_08861E94(Cpu *c); void f_08861EDC(Cpu *c);   /* a jump asked for? / it jumps */
void f_08864140(Cpu *c); void f_08864204(Cpu *c);   /* in the air: a second way out, a player's ... */
void f_08877148(Cpu *c);                            /* ... and the computer's question for it */
void f_0886425C(Cpu *c);                            /* an attack in the air starts */
void f_08876AA8(Cpu *c);                            /* the computer: jump again? */
void f_088771DC(Cpu *c);                            /* the computer: attack in the air? */
void f_08876BE4(Cpu *c); void f_0887709C(Cpu *c);   /* the computer: something to block? / it blocks */
void f_0886BB1C(Cpu *c);                            /* may it jump again out of a fall? */
void f_08862430(Cpu *c);                            /* holding down (for the block)? */
/* and the rest */
void f_088629CC(Cpu *c);   /* (fighter): up at the round's end */
void f_08861848(Cpu *c);   /* (fighter): its animation ticked */
void f_0886163C(Cpu *c);   /* (fighter, n): animation n */
void f_0886469C(Cpu *c);   /* (fighter): it stands */
void f_08864740(Cpu *c);   /* (fighter): it crouches */
void f_08862004(Cpu *c);   /* (fighter): moved through the air; whether it reached the ground */
void f_0887C614(Cpu *c);   /* (fighter): the landing's sound */
void f_08863114(Cpu *c); void f_0887A300(Cpu *c); void f_0886D29C(Cpu *c); void f_08864494(Cpu *c);
void f_0886731C(Cpu *c);

#define GAME           0x08E75910u
#define BATTLE         0x092E1228u
#define B_ROUND_OVER   13

#define F_STATE        4             /* four bytes; the last is the step within these routines */
#define F_STEP         7
#define F_FACING       11
#define F_Y            20            /* a word: 16.16 */
#define F_SPEED_Y      100           /* a word */
#define F_AIRBORNE     73
#define F_ANIM_ENDED   75            /* bit 7 */
#define F_OPPONENT     92
#define F_FLOOR        132           /* s16 */
#define F_STANCE       192           /* 0 standing, 1 crouching, 2 in the air */
#define F_KICK         193
#define F_SPECIAL_FLAG 235
#define F_SPECIAL      236
#define F_CHARACTER    338
#define F_IS_CPU       373
#define F_CHOICE       386
#define F_DATA         416           /* the character's data: +68 its jump, +140 its own routines */
#define F_CROUCHING    696
#define F_TOWARDS      697           /* the facing that looks at the opponent */
#define F_HELD         752           /* u16: 3 sideways, 4 down */
#define F_PRESSED      760           /* u16: 0x70 the punches, 0x380 the kicks */

#define ANIM_LAND      0x11

static int is_cpu(gaddr fighter) { return S8(fighter + F_IS_CPU) != 0; }
static int anim_ended(gaddr fighter) { return (S8(fighter + F_ANIM_ENDED) & 0x80) != 0; }
static void face_opponent(gaddr fighter) { *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS); }

static void set_state(gaddr fighter, int a, int b, int d, int e) {
    *B(fighter + F_STATE) = (uint8_t)a; *B(fighter + F_STATE + 1) = (uint8_t)b;
    *B(fighter + F_STATE + 2) = (uint8_t)d; *B(fighter + F_STATE + 3) = (uint8_t)e;
}

/* A way out: the question, and on yes what follows. 1 when it took the frame. */
static int try_then(Cpu *c, gaddr fighter, GuestFunc question, GuestFunc then) {
    if (CALL1(question, fighter) == 0) return 0;
    CALL1(then, fighter);
    return 1;
}

static int try_taunt(Cpu *c, gaddr f)    { return try_then(c, f, f_08863B40, f_08863D4C); }
static int try_buttons(Cpu *c, gaddr f)  { return try_then(c, f, f_088639C0, f_088639CC); }
static int try_attack(Cpu *c, gaddr f)   { return try_then(c, f, f_08862484, f_088628EC); }
static int try_stand_up(Cpu *c, gaddr f) { return try_then(c, f, f_088622CC, f_088622E8); }

/* The ways out a player's fighter has from most steps. */
static int player_acts(Cpu *c, gaddr fighter) {
    return try_taunt(c, fighter) || try_buttons(c, fighter) || try_attack(c, fighter);
}

/* One of the character's own routines (the list at its data's +140), given the fighter. */
static uint32_t character_routine(Cpu *c, gaddr fighter, int n, uint32_t a1) {
    gaddr routine = *W(*W(*W(fighter + F_DATA) + 140) + 4 * (uint32_t)n);
    ARG(0) = fighter; ARG(1) = a1; ARG(2) = routine;
    rt_call_indirect(c, routine);
    return RESULT;
}

/* ---- taunts ------------------------------------------------------------------------------- */

/* (n, bits): whether bit n (its low byte) is set in a table of bits. */
SFA_FUNC(08863D24, bit_in_table) {
    uint32_t n = ARG(0) & 0xFF;
    RETURN((*B(ARG(1) + (n >> 3)) & (1u << (n & 7))) != 0);
}

/* (fighter): the taunt starts: state 1 / 2 / 0 / 0, facing the opponent. */
SFA_FUNC(08863D4C, taunt_start) {
    gaddr fighter = ARG(0);
    set_state(fighter, 1, 2, 0, 0);
    face_opponent(fighter);
}

/* Which characters have each taunt, a bit a character. */
#define TAUNT_STAND_KICK    0x08A17F68u
#define TAUNT_CROUCH_PUNCH  0x08A17F6Eu
#define TAUNT_CROUCH_KICK   0x08A17F74u
#define TAUNT_AIR_PUNCH     0x08A17F7Au
#define TAUNT_AIR_KICK      0x08A17F80u

/* (fighter): whether a player's fighter taunts now: with the stick held sideways, on two or three
   punches or kicks pressed together, when its character has that taunt where it is (in the air only
   32 or more above the floor; every character has the standing punch one). The stance and the kind
   are left for the taunt. Never while the fight is held, or for the computer. */
SFA_FUNC(08863B40, taunt_check) {
    gaddr fighter = ARG(0);
    uint32_t stick = *H(fighter + F_HELD);
    if ((S8(BATTLE + 14) | S8(BATTLE + B_ROUND_OVER) | ((stick & 3) == 0) | S8(GAME + 38) | S8(fighter + F_IS_CPU)) != 0) {
        RETURN(0);
        return;
    }
    uint32_t buttons = *H(fighter + F_PRESSED) & 0x3F0;
    int kick;
    if (buttons == 0x50 || buttons == 0x70 || buttons == 0x30 || buttons == 0x60) kick = 0;
    else if (buttons == 0x280 || buttons == 0x380 || buttons == 0x180 || buttons == 0x300) kick = 1;
    else { RETURN(0); return; }

    int stance; gaddr who_can;
    if (S8(fighter + F_AIRBORNE) != 0) {
        if (S16(fighter + F_Y + 2) - S16(fighter + F_FLOOR) < 32) { RETURN(0); return; }
        stance = 2; who_can = kick ? TAUNT_AIR_KICK : TAUNT_AIR_PUNCH;
    } else if (stick & 4) {
        stance = 1; who_can = kick ? TAUNT_CROUCH_KICK : TAUNT_CROUCH_PUNCH;
    } else {
        stance = 0; who_can = kick ? TAUNT_STAND_KICK : 0;
    }
    if (who_can != 0 && CALL2(f_08863D24, (uint32_t)S8(fighter + F_CHARACTER) & 0xFF, who_can) == 0) { RETURN(0); return; }
    *B(fighter + F_KICK) = (uint8_t)kick;
    *B(fighter + F_STANCE) = (uint8_t)stance;
    RETURN(1);
}

/* ---- jumping and falling ------------------------------------------------------------------ */

/* (fighter): the computer's planned counter (+490, at strength +491) starts: state 1 / 0 / 8 / 0,
   facing the opponent, with the timings for its strength. */
SFA_FUNC(0887BE00, cpu_counter_start) {
    gaddr fighter = ARG(0);
    *B(fighter + 482) = 5; *B(fighter + 483) = 1;
    set_state(fighter, 1, 0, 8, 0);
    face_opponent(fighter);
    *B(fighter + 693) = 0; *B(fighter + F_CROUCHING) = 0; *B(fighter + 123) = 0;
    *B(fighter + F_SPECIAL) = (uint8_t)S8(fighter + 490);
    int strength = S8(fighter + 491);
    *B(fighter + 492) = 0;
    if (strength == 0)      { *B(fighter + 548) = 0; *H(fighter + 662) = 0xF;  *H(fighter + 664) = 5; }
    else if (strength == 1) { *B(fighter + 548) = 0; *H(fighter + 662) = 0x30; *H(fighter + 664) = 0x10; }
    else if (strength == 2) { *B(fighter + 548) = 4; *H(fighter + 662) = 0x51; *H(fighter + 664) = 0x1B; }
    *B(fighter + 270) = 1;
}

/* (fighter): out of the air into another jump: a player's by its character; the computer's
   counter when it has one planned (+693), its taunt when it has that (+688), else the same jump. */
SFA_FUNC(08861F68, jump_again) {
    gaddr fighter = ARG(0);
    *B(fighter + 266) = 0;
    *B(fighter + F_STANCE) = 2;
    CALL1(f_08863114, fighter);
    if (is_cpu(fighter) && S8(fighter + 693) != 0) CALL1(f_0887BE00, fighter);
    else if (is_cpu(fighter) && S8(fighter + 688) != 0) CALL1(f_08863D4C, fighter);
    else {
        gaddr jump = *W(*W(fighter + F_DATA) + 68);
        ARG(0) = fighter; ARG(1) = jump;
        rt_call_indirect(c, jump);
    }
    *B(fighter + F_STANCE) = 2;
}

/* A fighter that came down this frame: on its floor, out of the air. */
static int landed(Cpu *c, gaddr fighter) {
    if (CALL1(f_08862004, fighter) == 0 || (int32_t)*W(fighter + F_SPEED_Y) >= 0) return 0;
    int floor = S16(fighter + F_FLOOR);
    *B(fighter + F_AIRBORNE) = 0;
    *W(fighter + F_Y) = (uint32_t)floor << 16;
    *B(fighter + F_SPECIAL_FLAG) = 0;
    return 1;
}

/* The landing's own animation, on the next step. */
static void land(Cpu *c, gaddr fighter) {
    *B(fighter + 768) = 0;
    *B(fighter + F_STEP) = (uint8_t)(*B(fighter + F_STEP) + 1);
    CALL2(f_0886163C, fighter, ANIM_LAND);
}

/* (fighter): a jump's frame. On landing the computer just lands; a player may go straight into
   something else (character 14 into its own landing, when its first routine says so), else lands.
   In the air a player taunts, jumps again on the attack buttons, takes its second way out, or
   attacks; the computer jumps again, takes its second way out, or (unless its choice is -1) attacks. */
SFA_FUNC(0885AAC4, jump_step) {
    gaddr fighter = ARG(0);
    if (landed(c, fighter)) {
        *B(fighter + 768) = 0; *B(fighter + 773) = 0; *B(fighter + 270) = 0;
        CALL1(f_0887C614, fighter);
        if (is_cpu(fighter)) { land(c, fighter); return; }
        if (S8(fighter + F_CHARACTER) == 0xE && character_routine(c, fighter, 0, *W(*W(*W(fighter + F_DATA) + 140))) != 0) {
            character_routine(c, fighter, 1, *W(*W(*W(fighter + F_DATA) + 140) + 4));
            return;
        }
        if (!player_acts(c, fighter) && !try_stand_up(c, fighter)) land(c, fighter);
        return;
    }
    if (!is_cpu(fighter)) {
        if (try_taunt(c, fighter)) return;
        if (try_then(c, fighter, f_088639C0, f_08861F68)) return;
        if (try_then(c, fighter, f_08864140, f_08864204)) return;
        if (try_then(c, fighter, f_08862484, f_0886425C)) return;
    } else {
        if (try_then(c, fighter, f_08876AA8, f_08861F68)) return;
        if (try_then(c, fighter, f_08877148, f_08864204)) return;
        if (S8(fighter + F_CHOICE) != -1 && try_then(c, fighter, f_088771DC, f_0886425C)) return;
    }
    CALL1(f_08861848, fighter);
}

/* (fighter): a jump's first part. On landing a player with an attack due starts it, anyone else
   goes to step 2 with the landing animation. In the air a player taunts or jumps again, and without
   an attack due moves on to step 1 (forgetting +266 / +267 if it does not face the opponent); the
   computer jumps again, or moves on to step 1 when there is nothing to block. */
SFA_FUNC(0885B02C, jump_rise_step) {
    gaddr fighter = ARG(0);
    if (landed(c, fighter)) {
        *B(fighter + 773) = 0;
        CALL1(f_0887C614, fighter);
        if (!is_cpu(fighter) && CALL1(f_08862484, fighter) != 0) {
            *B(fighter + 270) = 0;
            CALL1(f_088628EC, fighter);
        } else {
            *B(fighter + F_STEP) = 2;
            CALL2(f_0886163C, fighter, ANIM_LAND);
        }
        return;
    }
    if (!is_cpu(fighter)) {
        if (try_taunt(c, fighter)) return;
        if (try_then(c, fighter, f_088639C0, f_08861F68)) return;
        if (CALL1(f_08862484, fighter) == 0) {
            if ((uint32_t)(int32_t)S8(fighter + F_TOWARDS) != *B(fighter + F_FACING)) { *B(fighter + 266) = 0; *B(fighter + 267) = 0; }
            *B(fighter + F_STEP) = 1;
        }
    } else {
        if (try_then(c, fighter, f_08876AA8, f_08861F68)) return;
        if (CALL1(f_08876BE4, fighter) == 0) *B(fighter + F_STEP) = 1;
    }
    CALL1(f_08861848, fighter);
}

/* (fighter): a fall's frame. On landing a player with an attack due starts it; anyone else goes to
   step 2 with the landing animation. In the air: its animation over with +251 set, step 1; with
   +327 a player may jump again; character 11's +77 is cleared. */
SFA_FUNC_WRAPPED(0885AF00, fall_step, anthology_fall_frame) {
    gaddr fighter = ARG(0);
    if (landed(c, fighter)) {
        *B(fighter + 773) = 0;
        CALL1(f_0887C614, fighter);
        if (is_cpu(fighter) || !try_attack(c, fighter)) {
            *B(fighter + F_STEP) = 2;
            CALL2(f_0886163C, fighter, ANIM_LAND);
        }
        return;
    }
    if (anim_ended(fighter) && S8(fighter + 251) != 0) { *B(fighter + F_STEP) = 1; *B(fighter + F_SPECIAL_FLAG) = 0; }
    if (S8(fighter + 327) != 0 && !is_cpu(fighter) && CALL1(f_0886BB1C, fighter) != 0) {
        CALL1(f_08861F68, fighter);
        *B(fighter + 567) = 0xFF;
    }
    CALL1(f_08861848, fighter);
    if (S8(fighter + F_CHARACTER) == 0xB && S8(fighter + 77) != 0) *B(fighter + 77) = 0;
}

/* (fighter): onto the ground: state 1 / 0 / 3 / 2; a player's ways out, the stand-up choice, or
   the landing animation. */
SFA_FUNC(08864888, ground_start) {
    gaddr fighter = ARG(0);
    CALL1(f_08864494, fighter);
    set_state(fighter, 1, 0, 3, 2);
    CALL1(f_0886731C, fighter);
    CALL1(f_0887C614, fighter);
    if (!is_cpu(fighter) && player_acts(c, fighter)) return;
    if (!try_stand_up(c, fighter)) CALL2(f_0886163C, fighter, ANIM_LAND);
}

/* ---- recovering, and the end of a move ---------------------------------------------------- */

/* The round is over, or a win pose or a waiting partner calls: up at once. (The first takes the
   frame's turn without ending it for the callers that go on to the ways out.) */
static void round_calls(Cpu *c, gaddr fighter) {
    if (S8(BATTLE + B_ROUND_OVER) != 0) { CALL1(f_088629CC, fighter); return; }
    if (!try_then(c, fighter, f_088632C4, f_08863504)) try_then(c, fighter, f_08862B84, f_08862C48);
}

/* (fighter): a recovery's frame. The computer waits for its animation to end, then stands (its
   plan dropped first when +689). A player: whatever the round calls for, then the ways out and the
   stand-up choice; at the animation's end it crouches if down is held, else stands. */
SFA_FUNC(0885AD6C, recover_step) {
    gaddr fighter = ARG(0);
    if (is_cpu(fighter)) {
        if (!anim_ended(fighter)) { CALL1(f_08861848, fighter); return; }
        if (S8(fighter + 689) != 0) {
            *B(fighter + 482) = 0; *B(fighter + 481) = 0;
            CALL1(f_0887A300, fighter);
        }
        CALL1(f_0886469C, fighter);
        return;
    }
    round_calls(c, fighter);
    if (try_taunt(c, fighter) || try_buttons(c, fighter) || try_stand_up(c, fighter) || try_attack(c, fighter)) return;
    if (!anim_ended(fighter)) { CALL1(f_08861848, fighter); return; }
    if (!try_then(c, fighter, f_088623BC, f_088623E4)) CALL1(f_0886469C, fighter);
}

/* (fighter): a move ends: its flags and counters are cleared and it faces the opponent. A player
   then takes a way out, or crouches or stands by the stick; the computer (its plan dropped) blocks
   if there is something to block, else stands or crouches as it was. */
SFA_FUNC(0885E7FC, move_end) {
    gaddr fighter = ARG(0);
    CALL1(f_0886D29C, fighter);
    *B(fighter + 543) = S8(fighter + 595) != 0 ? 2 : 5;
    static const uint16_t CLEARED[] = { 539, 538, 595, 588, 575, 625, 624, 626, 127 };
    for (unsigned i = 0; i < sizeof CLEARED / sizeof CLEARED[0]; i++) *B(fighter + CLEARED[i]) = 0;
    *W(fighter + 244) = 0;
    *H(fighter + 778) = 0;
    *B(fighter + 126) = 0; *B(fighter + 125) = 0;
    face_opponent(fighter);
    *B(fighter + 656) = 0;
    CALL1(f_08864494, fighter);
    CALL1(f_0886731C, fighter);
    *B(fighter + 773) = 0; *B(fighter + 270) = 0; *B(fighter + 770) = 0; *B(fighter + 592) = 0;
    if (!is_cpu(fighter)) {
        *B(fighter + 566) = 2;
        if (player_acts(c, fighter)) return;
        CALL1((*H(fighter + F_HELD) & 4) ? f_08864740 : f_0886469C, fighter);
        return;
    }
    *B(fighter + 539) = 0; *B(fighter + 483) = 0; *B(fighter + 482) = 0; *B(fighter + 481) = 0;
    *B(fighter + 270) = 0;
    if (S16(fighter + 486) != 0) CALL1(f_0887A300, fighter);
    if (try_then(c, fighter, f_08876BE4, f_0887709C)) return;
    CALL1(S8(fighter + F_CROUCHING) == 0 ? f_0886469C : f_08864740, fighter);
}

/* (fighter): characters 17 and 19 turn into each other: first the other's number, its own set-up
   and animation 0x30; then, until the animation ends and it stands, a player's ways out, the
   stand-up choice, or the animation goes on. */
SFA_FUNC(08864364, change_character_step) {
    gaddr fighter = ARG(0);
    int who = S8(fighter + F_CHARACTER);
    if (who != 0x11 && who != 0x13) return;
    if (*B(fighter + F_STEP) == 0) {
        *B(fighter + F_STEP) = 1;
        *B(fighter + 627) = 0;
        *B(fighter + F_CHARACTER) = (uint8_t)(who ^ 2);
        character_routine(c, fighter, 0, (uint32_t)S8(fighter + F_CHARACTER));
        CALL2(f_0886163C, fighter, 0x30);
        return;
    }
    if (anim_ended(fighter)) { CALL1(f_0886469C, fighter); return; }
    if (!is_cpu(fighter) && player_acts(c, fighter)) return;
    if (!try_stand_up(c, fighter)) CALL1(f_08861848, fighter);
}

/* ---- holding a block ---------------------------------------------------------------------- */

/* What both block holds start with: whatever the round calls for takes the frame; so do a player's
   taunt, attack buttons, and jump. */
static int block_interrupted(Cpu *c, gaddr fighter) {
    if (S8(BATTLE + B_ROUND_OVER) != 0) { CALL1(f_088629CC, fighter); return 1; }
    if (try_then(c, fighter, f_088632C4, f_08863504)) return 1;
    if (try_then(c, fighter, f_08862B84, f_08862C48)) return 1;
    if (is_cpu(fighter)) return 0;
    return try_taunt(c, fighter) || try_buttons(c, fighter) || try_then(c, fighter, f_08861E94, f_08861EDC);
}

/* A player lets the block go, no attack coming: the next step, turned to the opponent. */
static void block_ends(Cpu *c, gaddr fighter, int anim) {
    *B(fighter + F_STEP) = (uint8_t)(*B(fighter + F_STEP) + 1);
    if (*B(fighter + F_FACING) != (uint32_t)(int32_t)S8(fighter + F_TOWARDS)) {
        *B(fighter + 266) = 0; *B(fighter + 267) = 0;
        face_opponent(fighter);
    }
    CALL2(f_0886163C, fighter, (uint32_t)anim);
}

/* Whether the computer blocks low: its opponent has +310 set, or crouches on the ground. */
static int cpu_blocks_low(gaddr fighter) {
    gaddr opponent = *W(fighter + F_OPPONENT);
    return S8(opponent + 310) != 0 || (S8(opponent + F_AIRBORNE) == 0 && S8(opponent + F_CROUCHING) != 0);
}

/* (fighter): holding a standing block. A player with no attack coming lets go; the computer with
   nothing to block stands. Otherwise it goes down into the crouching block when down is held (the
   computer: when it blocks low), else stays, facing the opponent. */
SFA_FUNC(0885B85C, block_stand_hold) {
    gaddr fighter = ARG(0);
    if (block_interrupted(c, fighter)) return;
    int low;
    if (!is_cpu(fighter)) {
        if (CALL1(f_08862484, fighter) == 0) { block_ends(c, fighter, 0x17); return; }
        low = CALL1(f_08862430, fighter) != 0;
    } else {
        if (CALL1(f_08876BE4, fighter) == 0) { CALL1(f_0886469C, fighter); return; }
        low = cpu_blocks_low(fighter);
    }
    if (low) {
        *B(fighter + F_STEP) = 2;
        *B(fighter + F_CROUCHING) = 1;
        face_opponent(fighter);
        CALL2(f_0886163C, fighter, 0x19);
    } else {
        face_opponent(fighter);
        CALL1(f_08861848, fighter);
    }
}

/* (fighter): holding a crouching block, the other way round: it stays while down is held (the
   computer: while it blocks low), else goes up into the standing block. A player with no attack
   coming lets go; the computer with nothing to block crouches. */
SFA_FUNC(0885BB80, block_crouch_hold) {
    gaddr fighter = ARG(0);
    if (block_interrupted(c, fighter)) return;
    int low;
    if (!is_cpu(fighter)) {
        if (CALL1(f_08862484, fighter) == 0) { block_ends(c, fighter, 0x1A); return; }
        low = CALL1(f_088623BC, fighter) != 0;
    } else {
        if (CALL1(f_08876BE4, fighter) == 0) { CALL1(f_08864740, fighter); return; }
        low = cpu_blocks_low(fighter);
    }
    if (low) {
        face_opponent(fighter);
        CALL1(f_08861848, fighter);
    } else {
        *B(fighter + F_STEP) = 0;
        *B(fighter + F_CROUCHING) = 0;
        face_opponent(fighter);
        CALL2(f_0886163C, fighter, 0x16);
    }
}

/* ---- lying down --------------------------------------------------------------------------- */

/* Lying down: the stand-up choice once the fighter may get up; else at the end of the animation
   `then`, otherwise the animation goes on. */
static void lying_down(Cpu *c, gaddr fighter, GuestFunc then) {
    if (try_stand_up(c, fighter)) return;
    CALL1(anim_ended(fighter) ? then : f_08861848, fighter);
}

/* (fighter): lying down, then crouching. */
SFA_FUNC(0885A458, down_wait_crouch) { lying_down(c, ARG(0), f_08864740); }

/* (fighter): lying down, then standing. */
SFA_FUNC(0885A66C, down_wait_stand) { lying_down(c, ARG(0), f_0886469C); }


void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_08861D5C(Cpu *c);
void f_08861D78(Cpu *c);
void f_08861E94(Cpu *c);
void f_08861EDC(Cpu *c);
void f_08862484(Cpu *c);
void f_088639C0(Cpu *c);
void f_088639CC(Cpu *c);
void f_08863B40(Cpu *c);
void f_08863D4C(Cpu *c);
void f_0886469C(Cpu *c);
void f_08864740(Cpu *c);

/* (fighter): with +373 set 0x0886469C once bit 7 of +75 is set, else +11 = +697 and 0x08861848;
 * otherwise the first of these checks that holds runs its action: 0x08863B40 → 0x08863D4C, 0x088639C0 →
 * 0x088639CC, 0x08861E94 → 0x08861EDC, 0x08862484 → +7, +696 cleared, +11 = +697 and 0x0886163C (fighter,
 * 0x16), 0x08861D5C → 0x08861D78; failing all the same as with +373 set (s0 kept, 0x20 frame). */
SFA_FUNC(0885BA48, idle_checks_3b40_1d5c) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 373);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    uint32_t ra1, ra2;
    if (ARG(1) != 0) {
        ra1 = 0x0885BB5Cu; ra2 = 0x0885BB70u;
    } else {
        ARG(0) = c->r[16]; call(c, f_08863B40, 0x0885BA68u);
        if (RESULT != 0) { ARG(0) = c->r[16]; call(c, f_08863D4C, 0x0885BA78u); frame_s0_out(c); return; }
        ARG(0) = c->r[16]; call(c, f_088639C0, 0x0885BA88u);
        if (RESULT != 0) { ARG(0) = c->r[16]; call(c, f_088639CC, 0x0885BA98u); frame_s0_out(c); return; }
        ARG(0) = c->r[16]; call(c, f_08861E94, 0x0885BAA8u);
        if (RESULT != 0) { ARG(0) = c->r[16]; call(c, f_08861EDC, 0x0885BAB8u); frame_s0_out(c); return; }
        ARG(0) = c->r[16]; call(c, f_08862484, 0x0885BAC8u);
        if (RESULT != 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 697);
            *B(c->r[16] + 7) = 0;
            *B(c->r[16] + 696) = 0;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            ARG(1) = 0x16; call(c, f_0886163C, 0x0885BAECu);
            frame_s0_out(c); return;
        }
        ARG(0) = c->r[16]; call(c, f_08861D5C, 0x0885BAFCu);
        if (RESULT != 0) { ARG(0) = c->r[16]; call(c, f_08861D78, 0x0885BB0Cu); frame_s0_out(c); return; }
        ra1 = 0x0885BB28u; ra2 = 0x0885BB3Cu;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = ra1; f_0886469C(c);
    } else {
        ARG(1) = (uint32_t)S8(c->r[16] + 697);
        ARG(0) = c->r[16];
        *B(c->r[16] + 11) = (uint8_t)ARG(1);
        c->r[31] = ra2; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): with +373 set 0x08864740 once bit 7 of +75 is set, else +11 = +697 and 0x08861848;
 * otherwise the first of these checks that holds runs its action: 0x08863B40 → 0x08863D4C, 0x088639C0 →
 * 0x088639CC, 0x08861E94 → 0x08861EDC, 0x08862484 → +7 = 2, +696 = 1, +11 = +697 and 0x0886163C (fighter,
 * 0x19), 0x08861D5C → 0x08861D78; failing all the same as with +373 set (s0 kept, 0x20 frame). */
SFA_FUNC(0885BD70, idle_air_checks_3b40_1d5c) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 373);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    uint32_t ra1, ra2;
    if (ARG(1) != 0) {
        ra1 = 0x0885BE88u; ra2 = 0x0885BE9Cu;
    } else {
        ARG(0) = c->r[16]; call(c, f_08863B40, 0x0885BD90u);
        if (RESULT != 0) { ARG(0) = c->r[16]; call(c, f_08863D4C, 0x0885BDA0u); frame_s0_out(c); return; }
        ARG(0) = c->r[16]; call(c, f_088639C0, 0x0885BDB0u);
        if (RESULT != 0) { ARG(0) = c->r[16]; call(c, f_088639CC, 0x0885BDC0u); frame_s0_out(c); return; }
        ARG(0) = c->r[16]; call(c, f_08861E94, 0x0885BDD0u);
        if (RESULT != 0) { ARG(0) = c->r[16]; call(c, f_08861EDC, 0x0885BDE0u); frame_s0_out(c); return; }
        ARG(0) = c->r[16]; call(c, f_08862484, 0x0885BDF0u);
        int hit = RESULT != 0;
        ARG(0) = 2;
        if (hit) {
            *B(c->r[16] + 7) = 2;
            ARG(1) = 1;
            ARG(0) = (uint32_t)S8(c->r[16] + 697);
            *B(c->r[16] + 696) = 1;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            ARG(1) = 0x19; call(c, f_0886163C, 0x0885BE18u);
            frame_s0_out(c); return;
        }
        ARG(0) = c->r[16]; call(c, f_08861D5C, 0x0885BE28u);
        if (RESULT != 0) { ARG(0) = c->r[16]; call(c, f_08861D78, 0x0885BE38u); frame_s0_out(c); return; }
        ra1 = 0x0885BE54u; ra2 = 0x0885BE68u;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = ra1; f_08864740(c);
    } else {
        ARG(1) = (uint32_t)S8(c->r[16] + 697);
        ARG(0) = c->r[16];
        *B(c->r[16] + 11) = (uint8_t)ARG(1);
        c->r[31] = ra2; f_08861848(c);
    }
    frame_s0_out(c);
}



void f_08863D24(Cpu *c);

/* A move check's last part in its parent's 0x20 frame (s0 the fighter, s1 the crouch, a0 the
 * input bits): with bit 4 the +338 motion must match the 0x08A17F74 (crouching) or 0x08A17F6E
 * table by 0x08863D24 (+192 1); without, a crouch takes it at once (+192 0) and a stand needs
 * the 0x08A17F68 table. Taken: +193 the crouch, +192, 1; else 0. */
SFA_FUNC(08863C90, move_check_motion) {
    uint32_t x = c->r[16];
    int ok;
    ARG(0) &= 4;
    if (ARG(0) != 0) {
        c->r[18] = 1;
        ARG(0) = (uint32_t)S8(x + 338) & 0xFF;
        ARG(1) = c->r[17] != 0 ? 0x08A17F74u : 0x08A17F6Eu;
        c->r[31] = c->r[17] != 0 ? 0x08863CD4u : 0x08863CB8u; f_08863D24(c);
        ok = RESULT != 0;
    } else {
        c->r[18] = 0;
        if (c->r[17] == 0) ok = 1;
        else {
            ARG(0) = (uint32_t)S8(x + 338) & 0xFF;
            ARG(1) = 0x08A17F68u;
            f_08863D24(c);
            ok = RESULT != 0;
        }
    }
    if (ok) {
        *B(x + 193) = (uint8_t)c->r[17];
        *B(x + 192) = (uint8_t)c->r[18];
        c->r[2] = 1;
    } else c->r[2] = 0;
    uint32_t sp = c->r[29];
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[18] = *W(sp + 24);
    c->r[31] = *W(sp + 28);
    c->r[29] += 0x20;
}

