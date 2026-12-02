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

/* (fighter, script): the state word from the script; while the opponent is in the air above that
   height over its floor, or rising, routine 1 with script step 0.4 (gives the script after the word);
   else the script read on. */
SFA_FUNC(0887773C, script_wait_opponent_height) {
    gaddr fighter = ARG(0), script = ARG(1), opponent = *W(fighter + F_OPPONENT);
    int16_t height = S16(script);
    *H(fighter + F_STATE_WORD) = (uint16_t)height;
    int wait = 0;
    if (S8(opponent + F_AIR_CS) == 1) {
        int16_t at = (int16_t)(height + S16(opponent + 132));
        wait = at < S16(opponent + 22) || (int32_t)*W(opponent + F_SPEED_Y_CS) >= 0;
    }
    if (!wait) { ARG(1) = script + 2; f_0887A10C(c); return; }
    *B(fighter + F_SCRIPT_STEP) = 0; *B(fighter + F_SCRIPT_483) = 4;
    *B(fighter + 4) = 1; *B(fighter + 7) = 0; *B(fighter + 6) = 0; *B(fighter + 5) = 0;
    RETURN(script + 2);
}

/* ---- a script's special by ISM ---- */

#define F_SCRIPT_FROM_S 488          /* s8 */
#define F_693          693

void f_08877F44(Cpu *c);   /* (fighter, script): back to routine 1 */

/* The script's special: routine 1 part 8, script step `kind`.`second`, facing the opponent, +235 set. */
static void script_special(gaddr fighter, uint8_t kind, uint8_t second) {
    *B(fighter + F_SCRIPT_STEP) = kind; *B(fighter + F_SCRIPT_483) = second;
    *B(fighter + 4) = 1; *B(fighter + 6) = 8; *B(fighter + 7) = 0; *B(fighter + 5) = 0;
    *B(fighter + 235) = 1;
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
}

/* (fighter, script): the state word from the script. Without +488: the CPU's state from it; V-ISM back
   to routine 1 with script step 0.8; with 48 of gauge (exactly 0x90 unless A-ISM, which also takes
   heavy strength) and its own routine, a super (the pair's +356 = 2 from 1.1.2.0). With +488: V-ISM
   with 72 of gauge, no frozen screen and its own routine starts its activation by +491. Else the
   script read on. Gives the script after the word. */
SFA_FUNC(0887BED0, script_special_by_ism) {
    gaddr fighter = ARG(0), script = ARG(1), after = script + 2;
    *H(fighter + F_STATE_WORD) = (uint16_t)S16(script);
    if (S8(fighter + F_SCRIPT_FROM_S) == 0) {
        ARG(0) = fighter; ARG(1) = *H(fighter + F_STATE_WORD); f_0887B528(c);
        int32_t ism = S8(fighter + F_ISM_CS);
        if (ism == 1) {
            *H(fighter + F_LEVEL_CS) = 1;
            *B(fighter + F_SCRIPT_STEP) = 0; *B(fighter + F_SCRIPT_483) = 8;
            ARG(0) = fighter; ARG(1) = after; f_08877F44(c);
            return;
        }
        int16_t gauge = S16(fighter + 366);
        int read = gauge < 48;
        if (!read && ism != 0) { if (gauge != 0x90) read = 1; else *B(fighter + 194) = 2; }
        if (!read) {
            ARG(0) = fighter; f_0887B504(c);
            if (c->r[2] != 0) {
                if (in_state(fighter, 1, 1) && *B(fighter + 6) == 2 && *B(fighter + 7) == 0) {
                    ARG(0) = fighter; f_0886B468(c);
                    *B(c->r[2] + 356) = 2;
                }
                script_special(fighter, 5, 0);
                *B(fighter + 696) = 0; *B(fighter + 123) = 0;
                ARG(0) = fighter; f_0886DC3C(c);
                RETURN(after);
                return;
            }
        }
    } else if (S8(fighter + F_ISM_CS) == 1 && S16(fighter + 366) >= 72 && S8(fighter + 251) == 0) {
        ARG(0) = fighter; f_0887B504(c);
        if (c->r[2] != 0) {
            script_special(fighter, 5, 1);
            *B(fighter + F_693) = 0; *B(fighter + 696) = 0; *B(fighter + 123) = 0;
            *B(fighter + 236) = (uint8_t)S8(fighter + F_STATE_WORD);
            int32_t k = S8(fighter + F_STATE_WORD + 1);
            *B(fighter + F_STATE_492) = 0;
            static const uint8_t T548[3] = { 0, 0, 4 }, T662[3] = { 0xF, 0x30, 0x51 }, T664[3] = { 5, 0x10, 0x1B };
            if (k >= 0 && k < 3) { *B(fighter + 548) = T548[k]; *H(fighter + 662) = T662[k]; *H(fighter + 664) = T664[k]; }
            *B(fighter + 270) = 1;
            RETURN(after);
            return;
        }
    }
    ARG(0) = fighter; ARG(1) = after; f_0887A10C(c);
}

/* ---- the fight's own routine by matchup (+772) ---- */

#define GAME_CS        0x08E75910u
#define F_IS_CPU_CS    373           /* s8 */
#define F_CHARACTER_CS 338           /* s8 */
#define F_ID_CS        337
#define MATCHUP_LISTS  0x08A21778u   /* by character: (opponent, value) pairs, ended by bit 7 */
#define MATCHUP_PERSON 0x08A1988Au   /* s8 by value */
#define MATCHUP_CPU    0x08A19890u
#define NET_ROUTINE_ON 0x09517E2Au   /* s16 */

void f_088D5E44(Cpu *c);   /* (): 1 in a network battle */
void f_0887A10C(Cpu *c);   /* (fighter, script, count): the script read */

/* Whether this fight leaves the matchup table out: GAME +74 or +137, line-up 3, BATTLE +79 or +159, no
   BATTLE +5, or modes 1, 6, 0xD, 0x11, 0x12 and 0x13. */
static int matchups_left_out(void) {
    int32_t mode = S8(GAME_CS + 114);
    return S8(GAME_CS + 74) != 0 || S16(BATTLE_CS + 56) == 3 || S8(BATTLE_CS + 79) != 0 || S8(BATTLE_CS + 5) == 0
        || S8(GAME_CS + 137) != 0 || mode == 1 || mode == 0xD || mode == 0x13 || mode == 6 || S8(BATTLE_CS + 159) != 0
        || mode == 0x11 || mode == 0x12;
}

/* (fighter): its +772 by matchup. A person in routine 1 / 4 against a CPU, or a CPU in routine 1 / 5 or
   1 / 6 against a person, takes the value its pair has in the attacker's list (through the person's or
   the CPU's table). Where the table is left out: in a network battle without GAME +146 0, or 3 when
   0x09517E2A is 0; with BATTLE +79 at 7 or 0xA, side 2 in routine 1 / 6 gets 8 (the others 0). */
SFA_FUNC(08867060, fighter_flag_772) {
    gaddr f = ARG(0);
    gaddr opp = *W(f + F_OPPONENT);
    if (!matchups_left_out()) {
        gaddr list; int32_t want; int cpu;
        if (S8(f + F_IS_CPU_CS) == 0) {
            if (*B(f + 4) != 1 || *B(f + 5) != 4 || S8(opp + F_IS_CPU_CS) == 0) return;
            list = *W(MATCHUP_LISTS + (uint32_t)(int32_t)S8(f + F_CHARACTER_CS) * 4);
            want = S8(opp + F_CHARACTER_CS); cpu = 0;
        } else {
            if (S8(opp + F_IS_CPU_CS) != 0 || *B(f + 4) != 1) return;
            if (*B(f + 5) != 6 && *B(f + 5) != 5) return;
            list = *W(MATCHUP_LISTS + (uint32_t)(int32_t)S8(opp + F_CHARACTER_CS) * 4);
            want = S8(f + F_CHARACTER_CS); cpu = 1;
        }
        for (gaddr p = list; !(S8(p) & 0x80); p += 2) {
            if (S8(p) != want) continue;
            *B(f + F_OWN_ROUTINE) = (uint8_t)S8((cpu ? MATCHUP_CPU : MATCHUP_PERSON) + (uint32_t)(int32_t)S8(p + 1));
            break;
        }
        return;
    }
    f_088D5E44(c);
    int32_t kind = S8(BATTLE_CS + 79);
    int side_2_kind = (kind == 7 || kind == 0xA) && (S8(f + F_ID_CS) & 2);
    if (c->r[2] != 0 && S8(GAME_CS + 146) == 0) {
        *B(f + F_OWN_ROUTINE) = 0;
        if (S16(NET_ROUTINE_ON) == 0) { *B(f + F_OWN_ROUTINE) = 3; return; }
        if (side_2_kind && *B(f + 4) == 1 && *B(f + 5) == 6) *B(f + F_OWN_ROUTINE) = 8;
    } else if (side_2_kind) {
        *B(f + F_OWN_ROUTINE) = 0;
        if (*B(f + 4) == 1 && *B(f + 5) == 6) *B(f + F_OWN_ROUTINE) = 8;
    }
}

/* ---- scripts started and read ---- */

/* (fighter, script): the CPU's script count +550 on, then the script read. */
SFA_FUNC(0887A094, fighter_script_550_read) {
    gaddr f = ARG(0);
    ARG(2) = (uint32_t)(S8(f + 550) + 1);
    *B(f + 550) = (uint8_t)ARG(2);
    f_0887A10C(c);
}

/* (fighter, script): its script started at the script's word (+506), routine 1 / 0 / 0 / 0; returns the
   script after the word. */
SFA_FUNC(08877610, fighter_script_begin) {
    gaddr f = ARG(0), p = ARG(1);
    *B(f + 483) = 0;
    *B(f + 482) = 0;
    *H(f + 506) = (uint16_t)S16(p);
    *B(f + 4) = 1;
    *B(f + 7) = 0;
    *B(f + 6) = 0;
    *B(f + 5) = 0;
    RETURN(p + 2);
}

/* (fighter, script): its script started at the script's word (+506), routine 1 / 0 / 2 / 0, +482 = 1,
   +483 = 3; returns the script after the word. */
SFA_FUNC(08878148, fighter_script_begin_3) {
    gaddr f = ARG(0), p = ARG(1);
    *H(f + 506) = (uint16_t)S16(p);
    *B(f + 482) = 1;
    *B(f + 483) = 3;
    *B(f + 4) = 1; *B(f + 6) = 2; *B(f + 7) = 0; *B(f + 5) = 0;
    *B(f + 78) = 0;
    *B(f + 497) = 0;
    RETURN(p + 2);
}

/* The same with +483 = 4, and +78 / +497 set. */
SFA_FUNC(08878184, fighter_script_begin_4) {
    gaddr f = ARG(0), p = ARG(1);
    *H(f + 506) = (uint16_t)S16(p);
    *B(f + 482) = 1;
    *B(f + 483) = 4;
    *B(f + 4) = 1; *B(f + 6) = 2; *B(f + 7) = 0; *B(f + 5) = 0;
    *B(f + 78) = 1;
    *B(f + 497) = 1;
    RETURN(p + 2);
}

#define SCRIPTS_BY_HEALTH 0x08A43C44u   /* by type (from 3): a table by health */

void f_08876998(Cpu *c);   /* (fighter): five copied on from +128 */
void f_08879C8C(Cpu *c);   /* (fighter, script): the block left */

/* (fighter): the script's entry for its type (+346) and health (+112) into +128, then copied on
   (copy_five_from_128). */
SFA_FUNC(088F16D4, script_by_health) {
    gaddr f = ARG(0);
    gaddr t = *W(SCRIPTS_BY_HEALTH + (uint32_t)(int32_t)S8(f + 346) * 4 - 12);
    ARG(3) = SCRIPTS_BY_HEALTH;   /* the registers as the PSP code leaves them for the copy */
    ARG(2) = (uint32_t)((int32_t)S16(f + 112) << 2);
    ARG(1) = *W(t + ARG(2));
    *W(f + 128) = ARG(1);
    f_08876998(c);
}

/* A script command that reads on (fighter_script_read) or leaves its block (fighter_script_leave_block),
   with the fighter and the script as given; `t7` is what the original leaves in t3. */
static void script_read_or_leave(Cpu *c, int leave, uint32_t t7) {
    gaddr f = ARG(0), p = ARG(1);
    ARG(3) = t7;
    ARG(0) = f; ARG(1) = p; ARG(2) = p;
    if (leave) f_08879C8C(c); else f_0887A10C(c);
}

/* (fighter, script): leaves the block when the fighter's ISM (+386) is X (0), else reads on. */
SFA_FUNC(088798BC, script_if_not_x) {
    int32_t ism = S8(ARG(0) + 386);
    script_read_or_leave(c, ism == 0, (uint32_t)ism);
}

/* (fighter, script): leaves the block when the opponent's (+92) +696 is clear, else reads on. */
SFA_FUNC(08878C80, script_if_opponent_696) {
    script_read_or_leave(c, S8(*W(ARG(0) + 92) + 696) == 0, ARG(1));
}

/* (fighter, script): leaves the block when the ISM (+386) is V (1), else reads on. */
SFA_FUNC(08879A18, script_if_not_v) {
    int32_t ism = S8(ARG(0) + 386);
    c->r[8] = 1;
    script_read_or_leave(c, ism == 1, (uint32_t)ism);
}

/* (fighter, script): reads on when the opponent's (+92) health (+112) is below its own, else leaves the
   block. */
SFA_FUNC(088792C4, script_if_ahead_on_health) {
    gaddr f = ARG(0), p = ARG(1);
    int32_t mine = *H(f + 112), theirs = S16(*W(f + 92) + 112);
    ARG(3) = (uint32_t)theirs; c->r[8] = p;
    ARG(0) = f; ARG(1) = p; ARG(2) = p;
    if (theirs < mine) f_0887A10C(c); else f_08879C8C(c);
}

/* ---- CPU script commands: counts, the opponent's state, a special opponent ---- */

#include "../select/slot_tables.h"
#define GAME_CS2       0x08E75910u
#define BATTLE_CS2     0x092E1228u
void f_0887A10C(Cpu *c);   /* fighter_script_read */
void f_08877F44(Cpu *c);   /* fighter_to_routine_1 */
void f_08879C8C(Cpu *c);   /* fighter_script_leave_block */

/* (fighter, script): +490 = the script's count; below +508 it reads on, else its script ends there
   (routine 1 / 0 / 2 / 0, +482 / +483 = 1, +78 / +497 = 1). Returns the script after the count. */
SFA_FUNC(0887802C, script_count_to_508) {
    gaddr f = ARG(0), p = ARG(1);
    int16_t v = S16(p);
    *H(f + 490) = (uint16_t)v;
    int16_t d = (int16_t)(v - S16(f + 508));
    ARG(2) = (uint32_t)(int32_t)d;
    ARG(3) = (uint32_t)(int32_t)(v - S16(f + 508));
    RETURN(p + 2);
    if (d < 0) {
        ARG(1) = p + 2;
        f_0887A10C(c);
    } else {
        *B(f + 483) = 1; *B(f + 482) = 1;
        *B(f + 4) = 1; *B(f + 6) = 2; *B(f + 7) = 0; *B(f + 5) = 0;
        *B(f + 78) = 1; *B(f + 497) = 1;
    }
}

/* (fighter, default): 2 for the CPU (+373) outside mode 0 against character 40 in a layout (BATTLE_CS2 +56)
   other than 0, or against character 41 with BATTLE_CS2 +66 = 1; else the default. */
SFA_FUNC(088983D0, cpu_special_opponent) {
    gaddr f = ARG(0), opp = *W(f + 92);
    RETURN(ARG(1));
    if (S8(f + 373) == 0) return;
    if (S8(GAME_CS2 + 114) != 0) return;
    int32_t ch = S8(opp + 338);
    if (ch == 40) {
        if (S16(BATTLE_CS2 + 56) != 0) { RETURN(2); return; }
        return;
    }
    if (ch != 41) return;
    if (S8(BATTLE_CS2 + 66) == 1) RETURN(2);
}

/* A script command that reads on or leaves its block, as the originals set the registers. */
static void leave_or_read(Cpu *c, int leave, gaddr f, gaddr p) {
    ARG(0) = f; ARG(1) = p; ARG(2) = p;
    if (leave) f_08879C8C(c); else f_0887A10C(c);
}

/* (fighter, script): reads on when the opponent (+92) has +73 = 1 and +78 clear, else leaves the block. */
SFA_FUNC(08878FC0, script_if_opponent_73) {
    gaddr f = ARG(0), p = ARG(1), opp = *W(f + 92);
    ARG(3) = p; c->r[9] = 1;
    c->r[8] = (uint32_t)(int32_t)S8(opp + 73);
    leave_or_read(c, !(S8(opp + 73) == 1 && S8(opp + 78) == 0), f, p);
}

/* (fighter, script): with objects out (+536) and one at +228, its script part 9 (+482 cleared, +483 = 9)
   back to routine 1 (fighter_to_routine_1); else it reads on. */
SFA_FUNC(08877AD4, script_if_object_out) {
    gaddr f = ARG(0), p = ARG(1);
    ARG(3) = *B(f + 536);
    if (ARG(3) != 0 && *W(f + 228) != 0) {
        ARG(2) = p;
        *B(f + 482) = 0;
        *B(f + 483) = 9;
        ARG(0) = f; ARG(1) = p;
        f_08877F44(c);
    } else {
        ARG(2) = p;
        ARG(0) = f; ARG(1) = p;
        f_0887A10C(c);
    }
}

/* (fighter, script): +490 = the script's count and +506 its next word; below +508 it reads on, else its
   script ends there (routine 1 / 0 / 2 / 0, +482 = 1, +483 = 6, +78 / +497 = 1). Returns the script
   after both. */
SFA_FUNC(08878244, script_count_to_508_6) {
    gaddr f = ARG(0), p = ARG(1);
    int16_t v = S16(p);
    *H(f + 506) = (uint16_t)S16(p + 2);
    int16_t d = (int16_t)(v - S16(f + 508));
    *H(f + 490) = (uint16_t)v;
    ARG(2) = (uint32_t)(int32_t)d; c->r[8] = (uint32_t)(int32_t)S16(f + 508);
    RETURN(p + 4);
    if (d < 0) {
        ARG(1) = p + 4;
        f_0887A10C(c);
    } else {
        *B(f + 482) = 1; *B(f + 483) = 6;
        *B(f + 4) = 1; *B(f + 6) = 2; *B(f + 7) = 0; *B(f + 5) = 0;
        *B(f + 78) = 1; *B(f + 497) = 1;
    }
}

/* ---- a script count near +508 ---- */

void f_0887B6B8(Cpu *c);   /* (fighter): the script's end reached */
void f_0887B7CC(Cpu *c);   /* (fighter): the next script */
void f_0887B1A8(Cpu *c);   /* (fighter): the script read on */

/* (fighter): as 0x0887ABC4 with the count +506 counted down first: at the script's end the next one;
   reading on outside routine 6, at a count of 0, at a wall, or within 3 of the reach; else +497 says
   whether it is still short of the reach. */
SFA_FUNC(0887AE5C, cpu_script_count_near_508) {
    gaddr f = ARG(0);
    ARG(0) = f; f_0887B6B8(c);
    if (c->r[2] != 0) { ARG(0) = f; f_0887B7CC(c); return; }
    int read_on = *B(f + 6) == 0;
    if (!read_on) {
        int16_t v = S16(f + 506);
        if (v == 0) read_on = 1;
        else {
            *H(f + 506) = (uint16_t)(v - 1);
            if (S8(f + 238) != 0) read_on = 1;
            else {
                int32_t a = S16(f + 490), b = S16(f + 508);
                if ((int32_t)(((uint32_t)(a - b) + 3) & 0xFFFF) < 6) read_on = 1;
                else { *B(f + 497) = 0; if (a >= b) *B(f + 497) = (uint8_t)(S8(f + 497) + 1); }
            }
        }
    }
    if (read_on) { ARG(0) = f; f_0887B1A8(c); }
}

/* ---- script commands near +508 ---- */

/* (fighter): at the script's end the next one; reading on outside routine 6, at a wall, or within 3
   of the reach; else +497 says whether it has reached it. */
SFA_FUNC(0887ABC4, cpu_script_near_508) {
    gaddr f = ARG(0);
    ARG(0) = f; f_0887B6B8(c);
    if (c->r[2] != 0) { ARG(0) = f; f_0887B7CC(c); return; }
    int read_on = *B(f + 6) == 0 || S8(f + 238) != 0;
    if (!read_on) {
        int32_t a = S16(f + 490), b = S16(f + 508);
        if ((int32_t)(((uint32_t)(a - b) + 3) & 0xFFFF) < 6) read_on = 1;
        else { *B(f + 497) = 0; if (a >= b) *B(f + 497) = (uint8_t)(S8(f + 497) + 1); }
    }
    if (read_on) { ARG(0) = f; f_0887B1A8(c); }
}

/* (fighter): as 0x0887AAA4 with the count +506 counted down first: at the script's end the next one;
   reading on outside routine 6, at a count of 0, once +490 reaches +508, or with +78 at a wall. */
SFA_FUNC(0887ACFC, cpu_script_count_490) {
    gaddr f = ARG(0);
    ARG(0) = f; f_0887B6B8(c);
    if (c->r[2] != 0) { ARG(0) = f; f_0887B7CC(c); return; }
    int read_on = *B(f + 6) == 0;
    if (!read_on) {
        int16_t v = S16(f + 506);
        if (v == 0) read_on = 1;
        else {
            *H(f + 506) = (uint16_t)(v - 1);
            read_on = S16(f + 490) >= S16(f + 508) || (S8(f + 78) != 0 && S8(f + 238) != 0);
        }
    }
    if (read_on) { ARG(0) = f; f_0887B1A8(c); }
}

/* ---- the script checks ---- */

void f_0887B1A8(Cpu *c);   /* (fighter): its first script and command cleared */
void f_0887BD00(Cpu *c); void f_0887BD60(Cpu *c);

/* (fighter): the CPU's script checks: its first script and command cleared when +6 is 0, or when +123
   is set and 0x0887BD00 says so; with +483 set, also when +542 and +498 are set (+498 cleared) and
   0x0887BD60 says so. */
SFA_FUNC(0887AF50, cpu_script_checks) {
    gaddr f = ARG(0);
    if (*B(f + 6) == 0) { ARG(0) = f; f_0887B1A8(c); return; }
    if (S8(f + 123) == 0) return;
    uint8_t b483 = *B(f + 483);
    ARG(0) = f; f_0887BD00(c);
    if (c->r[2] != 0) { ARG(0) = f; f_0887B1A8(c); }
    else if (b483 != 0 && S8(f + 542) != 0 && S8(f + 498) != 0) {
        *B(f + 498) = 0;
        ARG(0) = f; f_0887BD60(c);
        if (c->r[2] != 0) { ARG(0) = f; f_0887B1A8(c); }
    }
}

void f_0887B6B8(Cpu *c);   /* (fighter): a new script wanted */
void f_0887B7CC(Cpu *c);   /* (fighter): the new script taken */

/* (fighter): a new script when 0x0887B6B8 says so; else its first script and command cleared when +6 is
   0, when its count +506 has run out (else counted down), or while +78 and +238 are both set. */
SFA_FUNC(0887AC70, cpu_script_count_78) {
    gaddr f = ARG(0);
    f_0887B6B8(c);
    if (c->r[2] != 0) { ARG(0) = f; f_0887B7CC(c); return; }
    int16_t left = S16(f + 506);
    ARG(0) = f;
    if (*B(f + 6) == 0 || left == 0) { f_0887B1A8(c); return; }
    *H(f + 506) = (uint16_t)(left - 1);
    if (S8(f + 78) != 0 && S8(f + 238) != 0) f_0887B1A8(c);
}

/* (fighter): a new script when 0x0887B6B8 says so; else its first script and command cleared when +6 is
   0, when +490 has reached +508, or while +78 and +238 are both set. */
SFA_FUNC(0887AAA4, cpu_script_490_508) {
    gaddr f = ARG(0);
    f_0887B6B8(c);
    ARG(0) = f;
    if (c->r[2] != 0) f_0887B7CC(c);
    else if (*B(f + 6) == 0 || S16(f + 490) >= S16(f + 508) || (S8(f + 78) != 0 && S8(f + 238) != 0)) f_0887B1A8(c);
}

/* (fighter): a new script when 0x0887B6B8 says so; else its count +506 down, its first script and
   command cleared when it was or becomes 0. */
SFA_FUNC(0887A468, cpu_script_count) {
    gaddr f = ARG(0);
    f_0887B6B8(c);
    ARG(0) = f;
    if (c->r[2] != 0) { f_0887B7CC(c); return; }
    int16_t left = S16(f + 506);
    if (left != 0) { *H(f + 506) = (uint16_t)(left - 1); if (S16(f + 506) != 0) return; }
    f_0887B1A8(c);
}


void f_0885F050(Cpu *c);
void f_08861848(Cpu *c);
void f_0887A10C(Cpu *c);

/* Ends of routines with s0..s3 kept in a 0x30 frame: 0x0887A10C on (s1, s0) or (s0, s3). */
static void tail_a10c_frame30(Cpu *c, uint32_t a0, uint32_t a1, uint32_t back) {
    ARG(0) = a0; ARG(1) = a1;
    c->r[31] = back; f_0887A10C(c);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28); c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* The end of a routine with s0..s2 kept in a 0x20 frame: 0x0887A10C on (s1, s0), then s0..s2 and
   the return address are given back. */
SFA_FUNC(088784FC, tail_0887A10C_s1_s0) {
    ARG(0) = c->r[17]; ARG(1) = c->r[16];
    f_0887A10C(c);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* The end of a routine with s0..s2 kept in a 0x20 frame: the object's +510 cleared, 1 returned. */
SFA_FUNC(0887B858, tail_clear_510_yes) {
    *B(c->r[16] + 510) = 0;
    c->r[2] = 1;
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

SFA_FUNC(08878930, tail_a10c_s1_s0_frame30) { tail_a10c_frame30(c, c->r[17], c->r[16], 0x0887893Cu); }

SFA_FUNC(0887BFC4, tail_a10c_s0_s3_frame30) { tail_a10c_frame30(c, c->r[16], c->r[19], 0x0887BFD0u); }

/* (fighter): with its +772 clear, the routine its +416 record names at +124; otherwise 0x0885F050
   (0x20 frame). */
SFA_FUNC(0885EEB8, by_772) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 772);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = *W(*W(ARG(0) + 416) + 124);
        rt_call_indirect(c, ARG(1));
    } else {
        f_0885F050(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +6 one up unless the round state's (0x092E1228) +28 is set, then 0x08861848 (0x20
   frame). */
SFA_FUNC(0885EF60, up_6_unless_round_28) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(0x092E1228u + 28);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 6) + 1u;
        *B(ARG(0) + 6) = (uint8_t)ARG(1);
    }
    f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_08821368(Cpu *c);
void f_0886163C(Cpu *c);
void f_08879C8C(Cpu *c);
void f_0887A10C(Cpu *c);

static void frame_out(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void tail_s0_s1(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter, x): 0x08879C8C or 0x0887A10C (fighter, x) by its byte +o (0x20 frame). Three copies. */
static void a10c_or_c8c(Cpu *c, int o, int c8c_when_set, uint32_t b_a10c, uint32_t b_c8c) {
    c->r[29] -= 0x20;
    c->r[6] = ARG(1);
    c->r[7] = (uint32_t)S8(ARG(0) + o);
    c->r[5] = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[6];
    int c8c = (c->r[7] != 0) == c8c_when_set;
    c->r[6] = ARG(0);
    ARG(0) = c->r[5];
    c->r[5] = c->r[6];
    if (c8c) { c->r[31] = b_c8c; f_08879C8C(c); }
    else { c->r[31] = b_a10c; f_0887A10C(c); }
    frame_out(c);
}

SFA_FUNC(08879814, a10c_or_c8c_by_123) { a10c_or_c8c(c, 123, 0, 0x08879840u, 0x0887985Cu); }

SFA_FUNC(08879868, a10c_or_c8c_by_386) { a10c_or_c8c(c, 386, 1, 0x08879894u, 0x088798B0u); }

SFA_FUNC(08879AC8, a10c_or_c8c_by_251) { a10c_or_c8c(c, 251, 0, 0x08879AF4u, 0x08879B10u); }

/* The end of a routine with the fighter in s0 (s0..s2 kept, 0x20 frame): +270, +244, +778, +125,
 * +126 cleared, +543 = 5, facing (+11) from +697, +510 = v0. */
SFA_FUNC(0887B8E4, tail_reset_543) {
    ARG(0) = 0;
    *B(c->r[16] + 270) = 0;
    *W(c->r[16] + 244) = 0;
    *H(c->r[16] + 778) = 0;
    *B(c->r[16] + 126) = 0;
    *B(c->r[16] + 125) = 0;
    ARG(0) = 5;
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 543) = 5;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 510) = (uint8_t)c->r[2];
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): +6 one up, +82 = 120, then 0x0886163C (fighter, 0x29 when the round's +76 is set, else 0x28) (0x20 frame). */
SFA_FUNC(0885EF9C, up_6_163c_by_round_76) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 6) + 1u;
    *B(ARG(0) + 6) = (uint8_t)ARG(1);
    ARG(2) = 0x78;
    *H(ARG(0) + 82) = 0x78;
    ARG(1) = (uint32_t)S8(0x092E1228u + 76);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) { ARG(1) = 0x29; }
    else { ARG(1) = 0x28; }
    f_0886163C(c);
    frame_out(c);
}

/* (fighter, x): 0x08879C8C (fighter, x) when 0x08821368's low two bits are set, else 0x0887A10C (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08879708, a10c_or_c8c_by_random) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(1);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = ARG(0);
    f_08821368(c);
    ARG(0) = c->r[2] & 3;
    int zero = ARG(0) == 0;
    ARG(0) = c->r[17];
    c->r[5] = c->r[16];
    if (zero) { f_0887A10C(c); }
    else { f_08879C8C(c); }
    tail_s0_s1(c);
}



void f_08879C8C(Cpu *c);
void f_0887A10C(Cpu *c);

static void frame_out_tails445(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter, x): 0x08879C8C (fighter, x) when its byte +o is (or is not) k, else 0x0887A10C (0x20 frame). */
static void a10c_or_c8c_by(Cpu *c, int o, uint32_t k, int c8c_if_other, uint32_t b_a10c, uint32_t b_c8c) {
    c->r[29] -= 0x20;
    c->r[6] = ARG(1);
    c->r[7] = (uint32_t)S8(ARG(0) + o);
    c->r[5] = ARG(0);
    c->r[8] = k;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[6];
    int c8c = (c->r[7] != c->r[8]) == c8c_if_other;
    c->r[6] = ARG(0);
    ARG(0) = c->r[5];
    c->r[5] = c->r[6];
    if (c8c) { c->r[31] = b_c8c; f_08879C8C(c); }
    else { c->r[31] = b_a10c; f_0887A10C(c); }
    frame_out_tails445(c);
}

SFA_FUNC(08879910, c8c_unless_386_minus1) { a10c_or_c8c_by(c, 386, 0xFFFFFFFFu, 1, 0x08879940u, 0x0887995Cu); }

SFA_FUNC(08879968, c8c_if_386_minus1) { a10c_or_c8c_by(c, 386, 0xFFFFFFFFu, 0, 0x08879998u, 0x088799B4u); }

SFA_FUNC(088799C0, c8c_unless_386_one) { a10c_or_c8c_by(c, 386, 1, 1, 0x088799F0u, 0x08879A0Cu); }

SFA_FUNC(08879A70, c8c_unless_123_one) { a10c_or_c8c_by(c, 123, 1, 1, 0x08879AA0u, 0x08879ABCu); }

/* (fighter, list): 0x08879C8C (fighter, list + 2) unless its move (+338) is the list's first half-word,
 * else 0x0887A10C (0x20 frame). */
SFA_FUNC(088797BC, c8c_unless_move_listed) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(1));
    ARG(3) = ARG(1) + 2;
    c->r[8] = (uint32_t)S8(ARG(0) + 338);
    ARG(1) = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = ARG(3);
    int c8c = c->r[8] != ARG(2);
    ARG(2) = ARG(0);
    ARG(0) = ARG(1);
    ARG(1) = ARG(2);
    if (c8c) { f_08879C8C(c); }
    else { f_0887A10C(c); }
    frame_out_tails445(c);
}

/* (obj, list): 0x08879C8C (obj, list + 2) unless its owner's (+92) move (+338) is the list's first
 * half-word, else 0x0887A10C (0x20 frame). */
SFA_FUNC(08879760, c8c_unless_owner_move_listed) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(1));
    ARG(3) = *W(ARG(0) + 92);
    c->r[8] = ARG(1) + 2;
    ARG(3) = (uint32_t)S8(ARG(3) + 338);
    ARG(1) = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[8];
    int c8c = ARG(3) != ARG(2);
    ARG(2) = ARG(0);
    ARG(0) = ARG(1);
    ARG(1) = ARG(2);
    if (c8c) { f_08879C8C(c); }
    else { f_0887A10C(c); }
    frame_out_tails445(c);
}



void f_08879C8C(Cpu *c);
void f_0887A10C(Cpu *c);

static void frame_out_tails446(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (obj, rec): 0x0887A10C (obj, rec + 2) while its +112 is below the rec's half-word, else 0x08879C8C
 * (obj, rec + 2) (0x20 frame). */
SFA_FUNC(088796A8, a10c_or_9c8c_by_112) {
    c->r[29] -= 0x20;
    ARG(2) = *H(ARG(1));
    ARG(3) = ARG(1) + 2;
    ARG(1) = (uint32_t)S16(ARG(0) + 112);
    ARG(2) = (int32_t)ARG(1) < (int32_t)ARG(2);
    ARG(1) = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    int below = ARG(2) != 0;
    ARG(0) = ARG(3);
    ARG(2) = ARG(0);
    ARG(0) = ARG(1);
    ARG(1) = ARG(2);
    if (below) { f_0887A10C(c); }
    else { f_08879C8C(c); }
    frame_out_tails446(c);
}



void f_08879C8C(Cpu *c);
void f_0887A10C(Cpu *c);

static void frame_out_tails447(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter, rec): +492 from the rec's half-word; 0x08879C8C (fighter, rec + 2) when its low five bits
 * are below +375 (above it when `above`), else 0x0887A10C (fighter, rec + 2) (0x20 frame). Two copies. */
static void by_492_vs_375_at(Cpu *c, int above, uint32_t b_a10c, uint32_t b_9c8c) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(c->r[5]);
    c->r[7] = c->r[5] + 2;
    *H(ARG(0) + 492) = (uint16_t)c->r[6];
    c->r[5] = (uint32_t)S16(ARG(0) + 492) & 0x1F;
    c->r[6] = (uint32_t)S8(ARG(0) + 375);
    c->r[6] = above ? (int32_t)c->r[6] < (int32_t)c->r[5] : (int32_t)c->r[5] < (int32_t)c->r[6];
    c->r[5] = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    int yes = c->r[6] != 0;
    ARG(0) = c->r[7];
    c->r[6] = ARG(0);
    ARG(0) = c->r[5];
    c->r[5] = c->r[6];
    if (yes) { c->r[31] = b_9c8c; f_08879C8C(c); }
    else { c->r[31] = b_a10c; f_0887A10C(c); }
    frame_out_tails447(c);
}

/* (fighter, rec): 0x0887A10C (fighter, rec + 2) while its owner's (+92) +112 is below the rec's
 * half-word, else 0x08879C8C (fighter, rec + 2) (0x20 frame). */
SFA_FUNC(08879260, a10c_or_9c8c_by_owner_112) {
    c->r[29] -= 0x20;
    ARG(2) = *H(ARG(1));
    ARG(3) = *W(ARG(0) + 92);
    ARG(3) = (uint32_t)S16(ARG(3) + 112);
    c->r[8] = ARG(1) + 2;
    ARG(1) = ARG(0);
    ARG(2) = (int32_t)ARG(3) < (int32_t)ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    int below = ARG(2) != 0;
    ARG(0) = c->r[8];
    ARG(2) = ARG(0);
    ARG(0) = ARG(1);
    ARG(1) = ARG(2);
    if (below) { f_0887A10C(c); }
    else { f_08879C8C(c); }
    frame_out_tails447(c);
}

SFA_FUNC(08879118, by_492_below_375) { by_492_vs_375_at(c, 0, 0x08879158u, 0x08879174u); }

SFA_FUNC(08879180, by_492_above_375) { by_492_vs_375_at(c, 1, 0x088791C0u, 0x088791DCu); }



void f_08821368(Cpu *c);
void f_08879C8C(Cpu *c);
void f_0887A10C(Cpu *c);

/* (fighter, rec): 0x08879C8C (fighter, rec + 2) when the rec's half-word is below 0x08821368's answer &
 * 0x1F, else 0x0887A10C (fighter, rec + 2) (s0..s2 kept, 0x20 frame). */
SFA_FUNC(08879B94, by_random_9c8c_or_a10c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[6] = (uint32_t)S16(c->r[5]);
    c->r[17] = ARG(0);
    c->r[16] = c->r[5] + 2;
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[18] = c->r[6] & 0xFFFF;
    f_08821368(c);
    ARG(0) = c->r[2] & 0x1F;
    ARG(0) = (int32_t)c->r[18] < (int32_t)ARG(0);
    int below = ARG(0) != 0;
    ARG(0) = c->r[17];
    c->r[5] = c->r[16];
    if (below) { f_08879C8C(c); }
    else { f_0887A10C(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}



void f_08879C8C(Cpu *c);
void f_0887A10C(Cpu *c);

static void frame_out_tails450(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter, rec): 0x08879C8C (fighter, rec + 2) when its owner's (+92) height (+22) is past (or, with
 * `above`, short of) the owner's floor (+132) raised by the rec's half-word, else 0x0887A10C (fighter,
 * rec + 2) (0x20 frame). Two copies. */
static void by_owner_height_at(Cpu *c, int above, uint32_t b_a10c, uint32_t b_9c8c) {
    c->r[29] -= 0x20;
    c->r[6] = *H(c->r[5]);
    c->r[7] = *W(ARG(0) + 92);
    c->r[8] = (uint32_t)S16(c->r[7] + 132);
    c->r[9] = c->r[5] + 2;
    c->r[5] = (c->r[6] + c->r[8]) & 0xFFFF;
    c->r[6] = (uint32_t)S16(c->r[7] + 22);
    c->r[6] = above ? (int32_t)c->r[6] < (int32_t)c->r[5] : (int32_t)c->r[5] < (int32_t)c->r[6];
    c->r[5] = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    int yes = c->r[6] != 0;
    ARG(0) = c->r[9];
    c->r[6] = ARG(0);
    ARG(0) = c->r[5];
    c->r[5] = c->r[6];
    if (yes) { c->r[31] = b_9c8c; f_08879C8C(c); }
    else { c->r[31] = b_a10c; f_0887A10C(c); }
    frame_out_tails450(c);
}

/* (fighter, rec): 0x08879C8C (fighter, rec) when its +536 or +228 is set, else 0x0887A10C (fighter,
 * rec) (0x20 frame). */
SFA_FUNC(088791E8, by_536_228_9c8c_or_a10c) {
    c->r[29] -= 0x20;
    ARG(2) = ARG(1);
    ARG(3) = *B(ARG(0) + 536);
    ARG(1) = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = ARG(2);
    if (ARG(3) != 0) {
        ARG(2) = ARG(0); ARG(0) = ARG(1); ARG(1) = ARG(2);
        f_08879C8C(c);
        frame_out_tails450(c);
        return;
    }
    ARG(2) = *W(ARG(1) + 228);
    int set = ARG(2) != 0;
    ARG(2) = ARG(0);
    ARG(0) = ARG(1);
    ARG(1) = ARG(2);
    if (set) { f_08879C8C(c); }
    else { f_0887A10C(c); }
    frame_out_tails450(c);
}

SFA_FUNC(08879428, by_owner_height_below) { by_owner_height_at(c, 0, 0x08879470u, 0x0887948Cu); }

SFA_FUNC(08879498, by_owner_height_above) { by_owner_height_at(c, 1, 0x088794E0u, 0x088794FCu); }



void f_08879C8C(Cpu *c);
void f_0887A10C(Cpu *c);

static void frame_out_tails452(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter, x): 0x0887A10C (fighter, x) when its owner's (+92) steps are 1, 0, 8; else 0x08879C8C
 * (fighter, x) (0x20 frame). */
SFA_FUNC(08879B1C, by_owner_steps_a10c_or_9c8c) {
    c->r[29] -= 0x20;
    ARG(2) = *W(ARG(0) + 92);
    ARG(3) = ARG(1);
    c->r[8] = *B(ARG(2) + 4);
    ARG(1) = ARG(0);
    c->r[9] = 1;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = ARG(3);
    if (c->r[8] == 1) {
        ARG(3) = *B(ARG(2) + 5);
        if (ARG(3) == 0) {
            ARG(2) = *B(ARG(2) + 6);
            ARG(3) = 8;
            int other = ARG(2) != 8;
            if (!other) {
                ARG(2) = ARG(0); ARG(0) = ARG(1); ARG(1) = ARG(2);
                f_0887A10C(c);
                frame_out_tails452(c);
                return;
            }
        }
    }
    ARG(2) = ARG(0);
    ARG(0) = ARG(1); ARG(1) = ARG(2); f_08879C8C(c);
    frame_out_tails452(c);
}



void f_08879C8C(Cpu *c);
void f_0887A10C(Cpu *c);

static void frame_out_tails453(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter, x): 0x0887A10C (fighter, x) when its owner (+92) is in the air (+73 is 1) and rising (+100
 * no less than zero); else 0x08879C8C (fighter, x) (0x20 frame). */
SFA_FUNC(08879328, by_owner_rising_a10c_or_9c8c) {
    c->r[29] -= 0x20;
    ARG(2) = *W(ARG(0) + 92);
    ARG(3) = ARG(1);
    c->r[8] = (uint32_t)S8(ARG(2) + 73);
    ARG(1) = ARG(0);
    c->r[9] = 1;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = ARG(3);
    uint32_t back = 0x08879384u;
    if (c->r[8] == 1) {
        ARG(2) = *W(ARG(2) + 100);
        int rising = (int32_t)ARG(2) >= 0;
        ARG(2) = ARG(0);
        if (rising) {
            ARG(0) = ARG(1); ARG(1) = ARG(2); f_0887A10C(c);
            frame_out_tails453(c);
            return;
        }
        back = 0x08879368u;
    }
    ARG(2) = ARG(0);
    ARG(0) = ARG(1); ARG(1) = ARG(2); c->r[31] = back; f_08879C8C(c);
    frame_out_tails453(c);
}



void f_08879C8C(Cpu *c);
void f_0887A10C(Cpu *c);

static void frame_out_tails455(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter, x): 0x0887A10C (fighter, x) when its owner (+92) is in the air (+73 is 1) with +78 = -1;
 * else 0x08879C8C (fighter, x) (0x20 frame). */
SFA_FUNC(08879040, by_owner_78_a10c_or_9c8c) {
    c->r[29] -= 0x20;
    ARG(2) = *W(ARG(0) + 92);
    ARG(3) = ARG(1);
    c->r[8] = (uint32_t)S8(ARG(2) + 73);
    ARG(1) = ARG(0);
    c->r[9] = 1;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = ARG(3);
    uint32_t back = 0x088790A0u;
    if (c->r[8] == 1) {
        ARG(2) = (uint32_t)S8(ARG(2) + 78);
        ARG(3) = 0xFFFFFFFFu;
        int other = ARG(2) != 0xFFFFFFFFu;
        ARG(2) = ARG(0);
        if (!other) {
            ARG(0) = ARG(1); ARG(1) = ARG(2); f_0887A10C(c);
            frame_out_tails455(c);
            return;
        }
        back = 0x088790B8u;
    }
    ARG(2) = ARG(0);
    ARG(0) = ARG(1); ARG(1) = ARG(2); c->r[31] = back; f_08879C8C(c);
    frame_out_tails455(c);
}



void f_0887B1A8(Cpu *c);
void f_0887B6B8(Cpu *c);
void f_0887B7CC(Cpu *c);

static void frame_s0_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0887B7CC when 0x0887B6B8 says so; else 0x0887B1A8 when its +6 or +506 is clear, when
 * (+506 one down) its +490 is below its +508, or when its +78 and +238 are both set (s0 kept, 0x20
 * frame). */
SFA_FUNC(0887ADAC, b6b8_b7cc_or_b1a8_by_506) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0887B6B8(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; f_0887B7CC(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 6);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_0887B1A8(c); frame_s0_out(c); return; }
    ARG(0) = (uint32_t)S16(c->r[16] + 506);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_0887B1A8(c); frame_s0_out(c); return; }
    c->r[5] = (uint32_t)S16(c->r[16] + 490);
    ARG(0) -= 1;
    c->r[6] = (uint32_t)S16(c->r[16] + 508);
    *H(c->r[16] + 506) = (uint16_t)ARG(0);
    ARG(0) = (int32_t)c->r[5] < (int32_t)c->r[6];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_0887B1A8(c); frame_s0_out(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 238);
        if (ARG(0) != 0) { ARG(0) = c->r[16]; f_0887B1A8(c); }
    }
    frame_s0_out(c);
}



/* (other, fighter, rec): v0 = the distance in x from the other to the fighter's box for the rec's +1
 * (the 32-byte box at its +224: +0 and +4 against its way, +11) (leaf). */
SFA_FUNC(08879C00, dist_to_box_by_rec) {
    ARG(2) = *B(ARG(2) + 1);
    ARG(3) = *W(ARG(1) + 224);
    ARG(2) <<= 5;
    ARG(2) = ARG(3) + ARG(2);
    c->r[8] = *B(ARG(1) + 11);
    ARG(3) = (uint32_t)S16(ARG(2) + 4);
    ARG(2) = (uint32_t)S16(ARG(2));
    if (c->r[8] != 0) {
        ARG(2) = (uint32_t)(int32_t)(int16_t)(0 - ARG(2));
        ARG(2) = (uint32_t)(int32_t)(int16_t)(ARG(2) + ARG(3));
    } else {
        ARG(3) = (uint32_t)(int32_t)(int16_t)(0 - ARG(3));
        ARG(2) = (uint32_t)(int32_t)(int16_t)(ARG(2) + ARG(3));
    }
    ARG(1) = (uint32_t)S16(ARG(1) + 18);
    ARG(0) = (uint32_t)S16(ARG(0) + 18);
    ARG(1) = (uint32_t)(int32_t)(int16_t)(ARG(2) + ARG(1));
    ARG(0) -= ARG(1);
    c->r[2] = (uint32_t)(int32_t)(int16_t)ARG(0);
    ARG(0) = 0 - c->r[2];
    if ((int32_t)c->r[2] < 0) c->r[2] = (uint32_t)(int32_t)(int16_t)ARG(0);
}



static void frame_out_tails465(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter, move data): +482 = 2, +483 cleared, step 1, 0, 3, 7 (+4..+7), +688 = 1, the data's three
 * halves kept at +490..+495 (their bytes also as +192, +193, +496, +497), then the handler for +496 / 2
 * at 0x08A2257C called with (fighter, the data + 6) (0x20 frame). */
SFA_FUNC(088786DC, start_move_by_data_257c) {
    c->r[29] -= 0x20;
    ARG(2) = 2;
    *B(ARG(0) + 482) = 2;
    ARG(2) = 1;
    *B(ARG(0) + 483) = 0;
    *B(ARG(0) + 4) = 1;
    ARG(2) = 3;
    *B(ARG(0) + 5) = 0;
    ARG(3) = 7;
    *B(ARG(0) + 6) = 3;
    ARG(2) = 1;
    *B(ARG(0) + 7) = 7;
    *B(ARG(0) + 688) = 1;
    ARG(2) = (uint32_t)S16(ARG(1));
    ARG(1) += 2;
    *H(ARG(0) + 490) = (uint16_t)ARG(2);
    ARG(2) = (uint32_t)S16(ARG(1));
    ARG(1) += 2;
    *H(ARG(0) + 492) = (uint16_t)ARG(2);
    ARG(2) = (uint32_t)S16(ARG(1));
    ARG(3) = (uint32_t)S8(ARG(0) + 491);
    *H(ARG(0) + 494) = (uint16_t)ARG(2);
    ARG(2) = (uint32_t)S8(ARG(0) + 490);
    c->r[8] = (uint32_t)S8(ARG(0) + 492);
    *B(ARG(0) + 193) = (uint8_t)ARG(3);
    ARG(3) = (uint32_t)S8(ARG(0) + 493);
    *B(ARG(0) + 192) = (uint8_t)ARG(2);
    *B(ARG(0) + 497) = (uint8_t)ARG(3);
    ARG(2) = (uint32_t)((int32_t)c->r[8] >> 1) << 2;
    ARG(3) = 0x08A2257Cu;
    *B(ARG(0) + 496) = (uint8_t)c->r[8];
    ARG(2) = *W(ARG(2) + ARG(3));
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) += 2; rt_call_indirect(c, ARG(2));
    frame_out_tails465(c);
}


void f_08879C8C(Cpu *c);
void f_0887A10C(Cpu *c);

static void frame_out_tails466(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter, arg): 0x0887A10C (fighter, arg) when its opponent's (+92) +536 is set and its held one
 * (+228) has a byte of 3 or more for its +2 and +346 at 0x08A22198 (16 per row); otherwise 0x08879C8C
 * (fighter, arg) (0x20 frame). */
SFA_FUNC(088795E8, by_held_2198_a10c_or_9c8c) {
    c->r[29] -= 0x20;
    ARG(2) = *W(ARG(0) + 92);
    ARG(3) = ARG(1);
    ARG(2) = *B(ARG(2) + 536);
    ARG(1) = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = ARG(3);
    uint32_t ra = 0x08879684u;
    if (ARG(2) != 0) {
        ARG(2) = *W(ARG(1) + 228);
        if (ARG(2) == 0) {
            ARG(2) = ARG(0);
            ra = 0x08879668u;
        } else {
            ARG(3) = *B(ARG(2) + 2);
            ARG(2) = (uint32_t)S8(ARG(2) + 346);
            ARG(3) <<= 4;
            ARG(2) = ARG(3) + ARG(2);
            ARG(3) = 0x08A22198u;
            ARG(2) = *B(ARG(2) + ARG(3));
            ARG(2) = (int32_t)ARG(2) < 3;
            int low = ARG(2) != 0;
            ARG(2) = ARG(0);
            if (!low) {
                ARG(0) = ARG(1);
                ARG(1) = ARG(2); f_0887A10C(c);
                frame_out_tails466(c);
                return;
            }
            ra = 0x0887969Cu;
        }
    }
    ARG(2) = ARG(0);
    ARG(0) = ARG(1);
    ARG(1) = ARG(2); c->r[31] = ra; f_08879C8C(c);
    frame_out_tails466(c);
}



void f_08879C8C(Cpu *c);
void f_0887A10C(Cpu *c);

static void frame_out_tails469(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter, arg): 0x0887A10C (fighter, arg) unless its opponent's (+92) +536 is set and its held one
 * (+228) has a byte other than 0 or 4 for its +2 and +346 at 0x08A22198 (16 per row), then 0x08879C8C
 * (fighter, arg) (0x20 frame). */
SFA_FUNC(08879508, by_held_2198_0_4_a10c_or_9c8c) {
    c->r[29] -= 0x20;
    ARG(2) = *W(ARG(0) + 92);
    ARG(3) = ARG(1);
    ARG(2) = *B(ARG(2) + 536);
    ARG(1) = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = ARG(3);
    uint32_t ra;
    if (ARG(2) == 0) {
        ra = 0x088795C4u;
        ARG(2) = ARG(0);
    } else {
        ARG(2) = *W(ARG(1) + 228);
        if (ARG(2) == 0) {
            ARG(2) = ARG(0);
            ra = 0x088795A8u;
        } else {
            ARG(3) = *B(ARG(2) + 2);
            ARG(2) = (uint32_t)S8(ARG(2) + 346);
            ARG(3) <<= 4;
            ARG(2) = ARG(3) + ARG(2);
            ARG(3) = 0x08A22198u;
            ARG(2) = *B(ARG(2) + ARG(3));
            int zero = ARG(2) == 0;
            ARG(3) = 4;
            if (zero) {
                ARG(2) = ARG(0);
                ra = 0x08879590u;
            } else {
                int other = ARG(2) != ARG(3);
                ARG(2) = ARG(0);
                if (other) {
                    ARG(0) = ARG(1);
                    ARG(1) = ARG(2); f_08879C8C(c);
                    frame_out_tails469(c);
                    return;
                }
                ra = 0x08879574u;
            }
        }
    }
    ARG(0) = ARG(1);
    ARG(1) = ARG(2); c->r[31] = ra; f_0887A10C(c);
    frame_out_tails469(c);
}

/* (fighter, script): +482 and +483 = 2, step 1.0.3.7 (+4..+7), +490, +492 and +494 the script's three
 * halves; with +251 clear, +366 at least 72 and +386 = 1 the move +492 (+496, +497 its +493) runs from
 * the list at 0x08A2256C by half of it (fighter, the script's rest) with +693 = 1; else +492 and +693
 * cleared (0x20 frame). */
SFA_FUNC(088785F4, start_script_256c) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 483) = 2;
    *B(ARG(0) + 482) = 2;
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 3;
    *B(ARG(0) + 7) = 7;
    *H(ARG(0) + 490) = *H(ARG(1));
    *H(ARG(0) + 492) = *H(ARG(1) + 2);
    ARG(2) = (uint32_t)S16(ARG(1) + 4);
    ARG(1) += 4;
    ARG(3) = (uint32_t)S8(ARG(0) + 251);
    c->r[2] = ARG(1) + 2;
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 494) = (uint16_t)ARG(2);
    int go = 0;
    if (ARG(3) == 0) {
        ARG(1) = (int32_t)S16(ARG(0) + 366) < 72;
        if (ARG(1) == 0) {
            ARG(2) = (uint32_t)S8(ARG(0) + 386);
            ARG(1) = 1;
            go = ARG(2) == ARG(1);
        }
    }
    if (!go) {
        *B(ARG(0) + 492) = 0;
        *B(ARG(0) + 693) = 0;
        frame_out_tails469(c);
        return;
    }
    ARG(2) = (uint32_t)S8(ARG(0) + 492);
    ARG(3) = (uint32_t)S8(ARG(0) + 493);
    *B(ARG(0) + 693) = 1;
    *B(ARG(0) + 497) = (uint8_t)ARG(3);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 1);
    *B(ARG(0) + 496) = (uint8_t)ARG(2);
    ARG(2) = *W((ARG(1) << 2) + 0x08A2256Cu);
    ARG(1) = c->r[2];
    rt_call_indirect(c, ARG(2));
    frame_out_tails469(c);
}



void f_0886B468(Cpu *c);
void f_0886DC3C(Cpu *c);
void f_0887A10C(Cpu *c);
void f_0887B504(Cpu *c);
void f_0887B528(Cpu *c);

/* (fighter, script): the three halves of the script into +490..+494, 0x0887B528 (+490) and +236 3;
 * when 0x0887B504 does not take 0x0887A10C on the rest; otherwise (marking a partner of 0x0886B468 at
 * +356 when in state 1/1/2/0) the hit state (+482 2, +4 1, +6 7, others clear, faces +697),
 * 0x0886DC3C, +496/+497 from +492/+493 and the +492 / 2 handler of 0x08A2255C on the rest (s0..s2 and
 * ra kept at +16). */
SFA_FUNC(08878480, script_hit_start) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(c->r[5]);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    ARG(0) = c->r[5] + 2;
    *H(c->r[17] + 490) = (uint16_t)c->r[6];
    c->r[5] = (uint32_t)S16(ARG(0));
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0) + 2;
    *H(c->r[17] + 492) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)S16(c->r[16]);
    c->r[5] = (uint32_t)S16(c->r[17] + 490);
    *H(c->r[17] + 494) = (uint16_t)ARG(0);
    c->r[16] += 2;
    c->r[5] &= 0xFFFF;
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = c->r[17]; f_0887B528(c);
    *B(c->r[17] + 236) = 3;
    ARG(0) = c->r[17]; f_0887B504(c);
    ARG(0) = c->r[17];
    if (c->r[2] == 0) {
        c->r[5] = c->r[16];
        f_0887A10C(c);
    } else {
        if (*B(c->r[17] + 4) == 1 && *B(c->r[17] + 5) == 1 && *B(c->r[17] + 6) == 2 && *B(c->r[17] + 7) == 0) {
            c->r[18] = 2;
            ARG(0) = c->r[17]; f_0886B468(c);
            *B(c->r[2] + 356) = (uint8_t)c->r[18];
        }
        ARG(0) = 2;
        *B(c->r[17] + 482) = 2;
        *B(c->r[17] + 483) = 0;
        *B(c->r[17] + 4) = 1;
        *B(c->r[17] + 6) = 7;
        *B(c->r[17] + 7) = 0;
        ARG(0) = (uint32_t)S8(c->r[17] + 697);
        *B(c->r[17] + 5) = 0;
        *B(c->r[17] + 235) = 0;
        *B(c->r[17] + 11) = (uint8_t)ARG(0);
        *B(c->r[17] + 696) = 0;
        *B(c->r[17] + 123) = 0;
        ARG(0) = c->r[17]; f_0886DC3C(c);
        ARG(0) = (uint32_t)S8(c->r[17] + 492);
        c->r[5] = (uint32_t)S8(c->r[17] + 493);
        c->r[6] = (uint32_t)((int32_t)ARG(0) >> 1);
        *B(c->r[17] + 497) = (uint8_t)c->r[5];
        *B(c->r[17] + 496) = (uint8_t)ARG(0);
        c->r[6] = *W((c->r[6] << 2) + 0x08A2255Cu);
        ARG(0) = c->r[17]; c->r[5] = c->r[16];
        rt_call_indirect(c, c->r[6]);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}



void f_08879C00(Cpu *c);
void f_08879C8C(Cpu *c);
void f_0887A10C(Cpu *c);

/* (fighter, counter): +492 from the counter; when the owner (+92) has +536 and a live target (+228,
 * +4 set), 0x08879C00 (its +296) decides between 0x08879C8C and 0x0887A10C (fighter, counter + 2);
 * otherwise miss. */
static void target_range(Cpu *c, int above, void (*miss)(Cpu *), uint32_t bmiss, void (*hit)(Cpu *),
                         uint32_t bhit, uint32_t bc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[5]);
    c->r[6] = *W(c->r[17] + 92);
    *H(c->r[17] + 492) = (uint16_t)ARG(0);
    ARG(0) = c->r[6];
    c->r[6] = *B(ARG(0) + 536);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = c->r[5] + 2;
    int pick_hit = 0;
    if (c->r[6] != 0) {
        ARG(0) = *W(ARG(0) + 228);
        if (ARG(0) != 0) {
            c->r[5] = *B(ARG(0) + 4);
            int live = c->r[5] != 0;
            c->r[5] = ARG(0);
            if (live) {
                c->r[6] = *W(c->r[5] + 296);
                ARG(0) = c->r[17]; c->r[31] = bc; f_08879C00(c);
                ARG(0) = (uint32_t)S16(c->r[17] + 492);
                if (above) { ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[2]; pick_hit = ARG(0) == 0; }
                else { ARG(0) = (int32_t)c->r[2] < (int32_t)ARG(0); pick_hit = ARG(0) != 0; }
            }
        }
    }
    ARG(0) = c->r[17];
    c->r[5] = c->r[16];
    if (pick_hit) { c->r[31] = bhit; hit(c); }
    else { c->r[31] = bmiss; miss(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

SFA_FUNC(08878DA4, target_range_above) { target_range(c, 1, f_08879C8C, 0x08878E34u, f_0887A10C, 0x08878E14u, 0x08878DF8u); }

SFA_FUNC(08878E48, target_range_below) { target_range(c, 0, f_0887A10C, 0x08878ED8u, f_08879C8C, 0x08878EB8u, 0x08878E9Cu); }


#include "../object/step.h"

void f_08861848(Cpu *c);

/* The 0x20 frame these routines keep (the return address at +16, s0 at +16 / ra at +20 when s0 is kept). */
static void frame_out_shapes442(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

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

/* count82_mark_bit */
SFA_FUNC(0885EFF4, count_82_mark_0885EFF4) { count_82_then_mark(c, 0x092E1228u, 11, f_08861848, 0x0885F044u); }



/* (fighter, p): a script word at p: +490 takes it (and +192 / +193 its bytes), routine 1.2 starts
   (+4 = 1, +5 = 2, +6 / +7 = 0), +482 = 7, +483 / +123 / +696 = 0, +11 = +697 (the opponent's side). The
   answer is p + 2. */
SFA_FUNC(0887A0B8, fighter_routine_from_word) {
    gaddr f = ARG(0), p = ARG(1);
    *H(f + 490) = (uint16_t)S16(p);
    *B(f + 482) = 7;
    *B(f + 483) = 0;
    *B(f + 4) = 1;
    *B(f + 5) = 2;
    *B(f + 7) = 0;
    *B(f + 6) = 0;
    *B(f + 11) = (uint8_t)S8(f + 697);
    *B(f + 696) = 0;
    *B(f + 123) = 0;
    *B(f + 193) = (uint8_t)S8(f + 491);
    *B(f + 192) = (uint8_t)S8(f + 490);
    RETURN(p + 2);
}



SFA_FUNC(0885EEFC, step_0885EEFC) { run_step(c, *B(ARG(0) + 6), 0x08A19334u, 5, 0x0885EF24u); }



/* (a, b): b. */
SFA_FUNC(08878468, second_argument) { RETURN(ARG(1)); }

/* (fighter, v): +506 = +494, v back. */
SFA_FUNC(08878470, copy_494_to_506) { gaddr f = ARG(0); *H(f + 506) = (uint16_t)S16(f + 494); RETURN(ARG(1)); }



#define WRAP20(back, fn) wrap(c, 0x20, 16, back, fn)

void f_0887B1A8(Cpu *c);

/* One call inside a frame of `frame` bytes with the return address kept at `slot`, as the originals do;
   the callee gets the argument registers as they are, and `back` as its return address. */
static void wrap(Cpu *c, uint32_t frame, uint32_t slot, uint32_t back, void (*fn)(Cpu *)) {
    uint32_t ra = c->r[31];
    c->r[29] -= frame;
    *W(c->r[29] + slot) = ra;
    c->r[31] = back;
    fn(c);
    c->r[31] = ra;
    c->r[29] += frame;
}

/* (fighter): the CPU's first script and command cleared (0x0887B1A8) while +6 is 0. */
SFA_FUNC(0887AF28, clear_481_if_6_a) {
    ARG(1) = *B(ARG(0) + 6);
    if (ARG(1) == 0) WRAP20(0x0887AF44u, f_0887B1A8);
}

