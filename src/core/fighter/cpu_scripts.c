/* The computer's scripts: the first script and command picked, the commands that hand over to its own
 * routine or set its state from a word, and the script's asks for an attack on the opponent.
 *
 * A fighter here: +480 / +481 whether the first script / command ran, +482 / +483 the script's step,
 * +484 its nesting, +490 the state word, +508 the distance to the opponent, +510 the attack asked,
 * +524 / +528 the command, +544 the script's ask bits.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../guest_mem.h"

#define F_FACING       11
#define F_OPPONENT     92
#define F_TOWARDS      697
#define F_ROUTINES     416           /* its routine table: +72 its own routine */
#define F_OWN_ROUTINE  772           /* s8: run the fight's own routine instead */
#define F_FIRST_SCRIPT 480
#define F_FIRST_CMD    481
#define F_SCRIPT_STEP  482
#define F_SCRIPT_483   483
#define F_NESTING      484
#define F_DISTANCE     508           /* s16 */
#define F_STATE_WORD   490           /* s16 */
#define F_ATTACK_ASKED 510
#define F_COMMAND      524
#define F_COMMAND_NOW  528
#define F_ASKS         544           /* s16: bit 0 a throw, 1 a dash in, 2 at the opponent, 3 after a plain step */
#define DEEPEST        3

void f_0885F050(Cpu *c);   /* (fighter): the fight's own routine */
void f_0887BBC8(Cpu *c);   /* (fighter, script): free to act */
void f_0887A10C(Cpu *c);   /* (fighter, script): the script read on */
void f_08879C8C(Cpu *c);   /* (fighter, script): its block left */
void f_0887B528(Cpu *c);   /* (fighter, word): the CPU's state from a word */
void f_0887B504(Cpu *c);   /* (fighter): whether it runs its own routine */
void f_0886B468(Cpu *c);   /* (fighter): its pair's record */
void f_0886DC3C(Cpu *c);   /* (fighter, n): +644 cleared */
void f_0887B9EC(Cpu *c);   /* (fighter): a throw it can make */
void f_0887BAD8(Cpu *c);   /* (fighter): what it asks of its opponent */
void f_0887BA84(Cpu *c);   /* (fighter): in a plain step */
void f_0887B418(Cpu *c);   /* (fighter): the first script picked */
void f_088774A8(Cpu *c);   /* (fighter, command): the command run */
void f_0887A400(Cpu *c);   /* (fighter): its step by +482 */

static int in_state(gaddr fighter, int a, int b) { return *B(fighter + 4) == a && *B(fighter + 5) == b; }

/* (fighter): with +772 the fight's own routine; otherwise its character's (given in a1). */
SFA_FUNC(0885EE74, fighter_routine_or_72) {
    gaddr fighter = ARG(0);
    ARG(1) = (uint32_t)(int32_t)S8(fighter + F_OWN_ROUTINE);
    if (ARG(1) != 0) { f_0885F050(c); return; }
    gaddr routine = *W(*W(fighter + F_ROUTINES) + 72);
    ARG(1) = routine;
    rt_call_indirect(c, routine);
}

/* (fighter, script): free to act, the script is read on; otherwise its block is left. */
SFA_FUNC(088790C4, fighter_script_read_if_free) {
    gaddr fighter = ARG(0), script = ARG(1);
    f_0887BBC8(c);
    int free = c->r[2] != 0;
    ARG(0) = fighter; ARG(1) = script;
    if (free) f_0887A10C(c); else f_08879C8C(c);
}

/* (fighter, script): the script's word sets the CPU's state; a fighter not running its own routine
   reads the script on. Otherwise its routine goes back to 1 / 0 / 7 / 0 with script step 4 (from
   1 / 1 / 2 / 0 its pair record's +356 = 2 first), facing the opponent, +644 cleared; gives the script
   after the word. */
SFA_FUNC(088788D4, fighter_script_cpu_word) {
    gaddr fighter = ARG(0), after = ARG(1) + 2;
    ARG(2) = (uint32_t)(int32_t)S16(ARG(1));
    *H(fighter + F_STATE_WORD) = (uint16_t)ARG(2);
    ARG(1) = (uint32_t)(int32_t)S16(fighter + F_STATE_WORD) & 0xFFFF;
    f_0887B528(c);
    ARG(0) = fighter; f_0887B504(c);
    if (c->r[2] == 0) { ARG(0) = fighter; ARG(1) = after; f_0887A10C(c); return; }
    if (in_state(fighter, 1, 1) && *B(fighter + 6) == 2 && *B(fighter + 7) == 0) {
        ARG(0) = fighter; f_0886B468(c);
        *B(c->r[2] + 356) = 2;
    }
    *B(fighter + F_SCRIPT_STEP) = 4; *B(fighter + F_SCRIPT_483) = 0;
    *B(fighter + 4) = 1; *B(fighter + 6) = 7; *B(fighter + 7) = 0; *B(fighter + 5) = 0;
    uint8_t towards = *B(fighter + F_TOWARDS);
    *B(fighter + 262) = 1; *B(fighter + 235) = 1;
    *B(fighter + F_FACING) = towards;
    *B(fighter + 696) = 0; *B(fighter + 123) = 0;
    ARG(0) = fighter; ARG(1) = 7; f_0886DC3C(c);
    RETURN(after);
}

/* (fighter): 1 when the script's ask bits ask for an attack it can make (not at the deepest nesting):
   bit 0 a throw (+510 = 0); bit 1 from 1 / 1 / 2 / 0 within 64 of an opponent with a frame (+510 = 1:
   its speeds and recoveries cleared, +543 = 5, facing the opponent); bit 2 within 96 what it asks of
   the opponent (+510 = 2); bit 3 from a plain step against an opponent guarding (1 / 1, +116 = 6;
   +510 = 3). */
SFA_FUNC(0887B7FC, fighter_cpu_attack_asked) {
    gaddr fighter = ARG(0);
    uint32_t asks = (uint32_t)(int32_t)S16(fighter + F_ASKS);
    RETURN(0);
    if (asks == 0 || *B(fighter + F_NESTING) == DEEPEST) return;
    if (asks & 1) {
        ARG(0) = fighter; f_0887B9EC(c);
        if (c->r[2] != 0) { *B(fighter + F_ATTACK_ASKED) = 0; RETURN(1); return; }
    }
    if ((asks & 2) && in_state(fighter, 1, 1)) {
        ARG(1) = 2;
        if (*B(fighter + 6) == 2 && *B(fighter + 7) == 0 && S16(fighter + F_DISTANCE) < 64
            && *B(*W(*W(fighter + F_OPPONENT) + 296)) != 0) {
            *B(fighter + 270) = 0; *W(fighter + 244) = 0; *H(fighter + 778) = 0;
            *B(fighter + 126) = 0; *B(fighter + 125) = 0;
            *B(fighter + 543) = 5;
            *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
            *B(fighter + F_ATTACK_ASKED) = 1;
            RETURN(1);
            return;
        }
    }
    if ((asks & 4) && S16(fighter + F_DISTANCE) < 96) {
        ARG(0) = fighter; f_0887BAD8(c);
        if (c->r[2] != 0) { *B(fighter + F_ATTACK_ASKED) = 2; RETURN(1); return; }
    }
    if (asks & 8) {
        ARG(0) = fighter; f_0887BA84(c);
        if (c->r[2] != 0) {
            gaddr opponent = *W(fighter + F_OPPONENT);
            if (in_state(opponent, 1, 1) && *B(opponent + 116) == 6) { *B(fighter + F_ATTACK_ASKED) = 3; RETURN(1); return; }
        }
    }
    RETURN(0);
}

/* (fighter): the first script picked and the first command run, once each; then its step. */
SFA_FUNC(08877448, fighter_script_first_then_step) {
    gaddr fighter = ARG(0);
    if (*B(fighter + F_FIRST_SCRIPT) == 0) {
        *B(fighter + F_FIRST_SCRIPT) = 1;
        ARG(0) = fighter; f_0887B418(c);
    }
    if (*B(fighter + F_FIRST_CMD) == 0) {
        ARG(1) = *W(fighter + F_COMMAND);
        *B(fighter + F_FIRST_CMD) = 1;
        *W(fighter + F_COMMAND_NOW) = ARG(1);
        ARG(0) = fighter; f_088774A8(c);
    }
    ARG(0) = fighter; f_0887A400(c);
}

/* ---- more script commands, and the fight's own routine ---- */

#define F_SHOTS_LEFT   536
#define F_SHOT         228
#define F_SCRIPT_NOW   510           /* s8: the script number */
#define F_SCRIPT_WAS   511
#define F_FIRST_WORD   486           /* s16 */
#define F_NET_SCRIPTS  815           /* s8: the network's own scripts */
#define F_550          550
#define F_565          565
#define F_501          501
#define F_SIDE_CS      337
#define B_SIDES_OWN    11            /* s8: a bit for each side running the fight's own routine */
#define OWN_ROUTINES   0x08A19344u   /* by +772 */
#define BATTLE_CS      0x092E1228u

void f_088D5E44(Cpu *c);   /* (): a network battle */
void f_08862DF8(Cpu *c);   /* (fighter, 9): kept on the screen */

/* (fighter, script): read on when the opponent has a shot left whose own step is 1; otherwise its
   block is left. */
SFA_FUNC(08878D30, fighter_script_cmd_536) {
    gaddr fighter = ARG(0), script = ARG(1), opponent = *W(fighter + F_OPPONENT);
    int read = 0;
    ARG(3) = script;
    if (*B(opponent + F_SHOTS_LEFT) != 0) {
        gaddr shot = *W(opponent + F_SHOT);
        if (shot != 0) { ARG(3) = 1; read = *B(shot + 4) == 1; }
    }
    ARG(0) = fighter; ARG(1) = script; ARG(2) = script;
    if (read) f_0887A10C(c); else f_08879C8C(c);
}

/* (fighter): its script by +510 from its routine table's list (+60, or +168 in a network battle with
   its own scripts), +486 its first word, +524 the rest; gives the rest. */
SFA_FUNC(0887B418, fighter_script_start_510) {
    gaddr fighter = ARG(0);
    *B(fighter + F_550) = 0;
    f_088D5E44(c);
    gaddr routines = *W(fighter + F_ROUTINES);
    gaddr list = *W(routines + (c->r[2] != 0 && S8(fighter + F_NET_SCRIPTS) != 0 ? 168 : 60));
    int32_t number = S8(fighter + F_SCRIPT_NOW);
    *B(fighter + F_SCRIPT_WAS) = (uint8_t)number;
    gaddr script = *W(list + (uint32_t)number * 4);
    *H(fighter + F_FIRST_WORD) = (uint16_t)S16(script);
    *W(fighter + F_COMMAND) = script + 2;
    *B(fighter + F_565) = 0;
    *B(fighter + F_501) = 0;
    ARG(0) = (uint32_t)(int32_t)S16(script); ARG(1) = (uint32_t)number; ARG(2) = (uint32_t)number * 4;
    RETURN(script + 2);
}

/* (fighter): its side marked in BATTLE + 11, the fight's own routine by +772, and kept on the screen
   unless +772 is 9. */
SFA_FUNC(0885F050, fighter_routine_772) {
    gaddr fighter = ARG(0);
    int32_t was = S8(BATTLE_CS + B_SIDES_OWN);
    *B(BATTLE_CS + B_SIDES_OWN) = (uint8_t)(was | (1 << (S8(fighter + F_SIDE_CS) & 31)));
    gaddr routine = *W(OWN_ROUTINES + (uint32_t)(int32_t)S8(fighter + F_OWN_ROUTINE) * 4);
    ARG(0) = fighter; ARG(1) = routine; ARG(2) = BATTLE_CS; ARG(3) = (uint32_t)was;
    rt_call_indirect(c, routine);
    if (S8(fighter + F_OWN_ROUTINE) != 9) { ARG(0) = fighter; ARG(1) = 9; f_08862DF8(c); }
}

/* (object): whether its fighter can act now: in 1.1 with +116 = 6, or in 1.0 on the ground, not
   recovering, with a frame. */
SFA_FUNC(0887BBC8, fighter_free_to_act) {
    gaddr fighter = *W(ARG(0) + F_OPPONENT);
    if (*B(fighter + 4) != 1) { RETURN(0); return; }
    if (*B(fighter + 5) == 1) { RETURN(*B(fighter + 116) == 6); return; }
    RETURN(*B(fighter + 5) == 0 && S8(fighter + 73) == 0 && S8(fighter + 573) == 0 && *B(*W(fighter + 296)) != 0);
}

/* ---- script commands that test the fighter or its opponent ---- */

#define F_LEVEL_CS     506           /* s16 */
#define F_GUARD_CS     78
#define F_497          497
#define F_AIR_CS       73
#define F_SPEED_Y_CS   100

void f_08877F44(Cpu *c);   /* (fighter, script): back to routine 1 */

/* (fighter, script): read on while the fighter is free to act; otherwise script step 0.10 and back to
   routine 1. */
SFA_FUNC(08877B58, fighter_script_cmd_free) {
    gaddr fighter = ARG(0), script = ARG(1);
    f_0887BBC8(c);
    int free = c->r[2] != 0;
    if (!free) { *B(fighter + F_SCRIPT_STEP) = 0; *B(fighter + F_SCRIPT_483) = 10; }
    ARG(0) = fighter; ARG(1) = script;
    if (free) f_0887A10C(c); else f_08877F44(c);
}

/* (fighter, script): the state word and +506 from the script; within the distance (+508 at most the
   word) read on, otherwise the script ends (state 1.0.2.0, script step 1.5). */
SFA_FUNC(088781C4, fighter_script_cmd_490_506) {
    gaddr fighter = ARG(0), script = ARG(1);
    int32_t word = S16(script), level = S16(script + 2), distance = S16(fighter + F_DISTANCE);
    *H(fighter + F_LEVEL_CS) = (uint16_t)level;
    *H(fighter + F_STATE_WORD) = (uint16_t)word;
    int32_t past = (int16_t)(word - distance);
    c->r[2] = script + 4;
    if (past >= 0) {
        ARG(1) = script + 4; ARG(2) = (uint32_t)past; ARG(3) = (uint32_t)(word - distance); c->r[8] = (uint32_t)distance;
        f_0887A10C(c);
        return;
    }
    *B(fighter + F_SCRIPT_STEP) = 1; *B(fighter + F_SCRIPT_483) = 5;
    *B(fighter + 4) = 1; *B(fighter + 6) = 2; *B(fighter + 7) = 0; *B(fighter + 5) = 0;
    *B(fighter + F_GUARD_CS) = 0; *B(fighter + F_497) = 0;
    ARG(1) = 1; ARG(2) = 2;
}

/* Read on, or the block left. */
static void read_or_leave(Cpu *c, gaddr fighter, gaddr script, int read) {
    ARG(0) = fighter; ARG(1) = script; ARG(2) = script;
    if (read) f_0887A10C(c); else f_08879C8C(c);
}

/* (fighter, script): read on when the opponent is in the air guarding; otherwise the block is left. */
SFA_FUNC(08878F40, fighter_script_cmd_73_78) {
    gaddr opponent = *W(ARG(0) + F_OPPONENT);
    read_or_leave(c, ARG(0), ARG(1), S8(opponent + F_AIR_CS) == 1 && S8(opponent + F_GUARD_CS) == 1);
}

/* (fighter, script): the block is left when the opponent is in the air rising or still; otherwise read
   on. */
SFA_FUNC(088793A8, fighter_script_cmd_73_100) {
    gaddr opponent = *W(ARG(0) + F_OPPONENT);
    read_or_leave(c, ARG(0), ARG(1), !(S8(opponent + F_AIR_CS) == 1 && (int32_t)*W(opponent + F_SPEED_Y_CS) >= 0));
}

/* (fighter): close enough to throw: in a plain step with the opponent on the ground in 1.0 with a frame
   and +235, and within 48. */
SFA_FUNC(0887B9EC, fighter_can_throw) {
    gaddr fighter = ARG(0);
    f_0887BA84(c);
    uint32_t can = 0;
    if (c->r[2] != 0) {
        gaddr opponent = *W(fighter + F_OPPONENT);
        can = S8(opponent + F_AIR_CS) == 0 && S16(fighter + F_DISTANCE) < 48 && S8(opponent + 235) != 0
              && in_state(opponent, 1, 0) && *B(*W(opponent + 296)) != 0;
    }
    RETURN(can);
}

/* (fighter, script): with +371 or an ISM chosen, read on only at a full stun gauge (0x90); otherwise
   once the gauge reaches the script's value; else the block is left. */
#define F_STUN_GAUGE_CS 366          /* s16 */
#define F_371_CS       371
#define F_ISM_CS       386
SFA_FUNC(08878B88, fighter_script_cmd_366) {
    gaddr fighter = ARG(0), script = ARG(1);
    uint32_t value = (uint32_t)(int32_t)S16(script) & 0xFFFF;
    int32_t gauge = S16(fighter + F_STUN_GAUGE_CS);
    int read = S8(fighter + F_371_CS) != 0 || S8(fighter + F_ISM_CS) != 0 ? gauge == 0x90 : gauge >= (int32_t)value;
    read_or_leave(c, fighter, script + 2, read);
}

/* ---- the state word with a distance, and the state command ---- */

#define F_STATE_492    492           /* s16: +496 / +497 its bytes */
#define F_STATE_494    494
#define F_496          496
#define STATE_COMMANDS 0x08A2254Cu   /* by +492's low byte / 2 */

/* (fighter, script): the state word and +506 from the script; within 2 of the distance read on,
   otherwise the script ends (state 1.0.2.0, script step 1.7) with +78 / +497 set when the word is at
   or past the distance. */
SFA_FUNC(088782C8, fighter_script_cmd_near) {
    gaddr fighter = ARG(0), script = ARG(1);
    int32_t word = S16(script), level = S16(script + 2), distance = S16(fighter + F_DISTANCE);
    uint32_t off = ((uint32_t)word & 0xFFFF) - (uint32_t)distance;
    c->r[2] = script + 4;
    *H(fighter + F_LEVEL_CS) = (uint16_t)level;
    *H(fighter + F_STATE_WORD) = (uint16_t)word;
    if ((int32_t)(((off & 0xFFFF) + 3) & 0xFFFF) < 6) { ARG(1) = script + 4; ARG(2) = 1; f_0887A10C(c); return; }
    *B(fighter + F_SCRIPT_STEP) = 1; *B(fighter + F_SCRIPT_483) = 7;
    *B(fighter + 4) = 1; *B(fighter + 6) = 2; *B(fighter + 7) = 0; *B(fighter + 5) = 0;
    uint8_t past = (int32_t)((uint32_t)S16(fighter + F_STATE_WORD) & 0xFFFF) >= distance;
    *B(fighter + F_GUARD_CS) = past; *B(fighter + F_497) = past;
    ARG(1) = past; ARG(2) = (uint32_t)S16(fighter + F_STATE_WORD) & 0xFFFF; ARG(3) = 2;
}

/* (fighter, script): state 1.0.3.7 with the state word, +492 and +494 from the script, the CPU's
   state from the word, +496 / +497 from +492's bytes, then the command by +492's low byte. */
SFA_FUNC(088783B0, fighter_script_cmd_state) {
    gaddr fighter = ARG(0), script = ARG(1);
    *B(fighter + F_SCRIPT_STEP) = 2; *B(fighter + F_SCRIPT_483) = 0;
    *B(fighter + 4) = 1; *B(fighter + 5) = 0; *B(fighter + 6) = 3; *B(fighter + 7) = 7;
    *H(fighter + F_STATE_WORD) = (uint16_t)S16(script);
    *H(fighter + F_STATE_492) = (uint16_t)S16(script + 2);
    *H(fighter + F_STATE_494) = (uint16_t)S16(script + 4);
    ARG(0) = fighter; ARG(1) = (uint32_t)S16(fighter + F_STATE_WORD) & 0xFFFF; ARG(2) = (uint32_t)(int32_t)S16(fighter + F_STATE_WORD);
    f_0887B528(c);
    int32_t low = S8(fighter + F_STATE_492), high = S8(fighter + F_STATE_492 + 1);
    *B(fighter + F_497) = (uint8_t)high;
    *B(fighter + F_496) = (uint8_t)low;
    gaddr command = *W(STATE_COMMANDS + (uint32_t)(low >> 1) * 4);
    ARG(0) = fighter; ARG(1) = script + 6; ARG(2) = command;
    rt_call_indirect(c, command);
}

/* ---- the computer's first script at random ---- */

#define F_SCRIPT_FROM_CS 488
#define FIRST_SCRIPTS  0x08A2277Cu   /* 8 bytes each: +488 - +494 */
#define FIRST_PICKS    0x08A2275Cu   /* u8 [32] */

void f_08821368(Cpu *c);   /* (): a random number */

/* (fighter): the first script and command marked run, script step 2, a random first script into
   +488 - +494, the CPU's state from its word and +496 / +497 from +492; command 2 keeps +494 in +506. */
SFA_FUNC(0887BC44, fighter_cpu_random_start) {
    gaddr fighter = ARG(0);
    *B(fighter + F_FIRST_CMD) = 1; *B(fighter + F_FIRST_SCRIPT) = 1;
    *B(fighter + F_SCRIPT_STEP) = 2; *B(fighter + F_SCRIPT_483) = 0;
    f_08821368(c);
    gaddr first = FIRST_SCRIPTS + (uint32_t)*B(FIRST_PICKS + (c->r[2] & 0x1F)) * 8;
    *H(fighter + F_SCRIPT_FROM_CS) = (uint16_t)S16(first);
    *H(fighter + F_STATE_WORD) = (uint16_t)S16(first + 2);
    *H(fighter + F_STATE_492) = (uint16_t)S16(first + 4);
    *H(fighter + F_STATE_494) = (uint16_t)S16(first + 6);
    ARG(0) = fighter; ARG(1) = (uint32_t)S16(fighter + F_STATE_WORD) & 0xFFFF; ARG(2) = (uint32_t)(int32_t)S16(fighter + F_STATE_WORD);
    f_0887B528(c);
    int32_t high = S8(fighter + F_STATE_492 + 1), low = S8(fighter + F_STATE_492);
    *B(fighter + F_497) = (uint8_t)high;
    *B(fighter + F_496) = (uint8_t)low;
    if ((low >> 1) == 2) *H(fighter + F_LEVEL_CS) = (uint16_t)S16(fighter + F_STATE_494);
}
