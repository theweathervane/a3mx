/* A fighter's special-move commands: checking one, and the computer's way of entering them.
 *
 * A move's command is checked once a frame for every move the fighter could start (0x08867708, about
 * 1.5 million calls in a test run): first the fighter's button layout picks the command's entry, then
 * any newly pressed button that is bound to one of the fighter's move slots counts as the move itself,
 * and otherwise the command's own checker (by its kind) looks at the motion entered so far.
 *
 * A computer fighter enters commands through an input timer: it holds each direction of the command
 * for a random wait, the wait's length drawn from the difficulty the fight uses.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../guest_mem.h"

void rt_call_indirect(Cpu *c, uint32_t addr);

void f_088D7C1C(Cpu *c);   /* (): a continuing match (a network battle or session) */
void f_08867794(Cpu *c);   /* (fighter): its newly pressed buttons, a bit each */
void f_08867A60(Cpu *c);   /* (fighter, n, presses): the move slot among `presses` that holds command n */
void f_08821368(Cpu *c);   /* (): a random number */
void f_088681F8(Cpu *c);   /* (timer): clears it; 0 */
void f_08868208(Cpu *c);   /* (timer): moves it on; 0 */
void f_08868878(Cpu *c);   /* (fighter, timer, step): the timer's next step */
void f_08867EA8(Cpu *c);   /* (fighter, timer, table): the same against the buttons held */
void f_088674D4(Cpu *c); void f_08867538(Cpu *c); void f_08867608(Cpu *c); void f_0886766C(Cpu *c);
void f_08867BB0(Cpu *c); void f_08867C30(Cpu *c); void f_0886806C(Cpu *c); void f_08868100(Cpu *c);
void f_0886892C(Cpu *c);

#define GAME              0x08E75910u
#define G_PLAYER_SLOTS    53            /* a bit for each fighter a person plays */
#define G_INPUT_MODE      114           /* 2: computer fighters use their own settings */
#define CPU_OWN_SETTINGS  0x0950FF64u   /* set: a computer fighter has settings of its own */
#define CPU_SETTINGS      0x09525D98u   /* its two settings */

#define SLOT_DEFAULTS     0x08A058A0u   /* 20 bytes a player slot */
#define SLOT_SAVED        0x09523438u   /* 208 bytes a player slot: the settings in use in a continuing match */
#define SETTING_ALTERNATE 16            /* in both: directions also match their neighbours */
#define SETTING_LAYOUT    17            /* in both: which of the two command tables */

#define COMMANDS_LAYOUT_0 0x08A1B8C8u   /* a word for each command */
#define COMMANDS_LAYOUT_1 0x08A1BC1Cu
#define COMMAND_CHECKERS  0x08A1BD24u   /* a function for each kind of command (the command's first byte) */

#define F_STATE           4             /* three bytes: 1, 0, then 7 or 8 while a move takes its own input */
#define F_ID              337
#define F_CPU_DIRECTION   362           /* u16: the direction the computer holds */
#define F_CHOICE          386           /* s8: picks the row of INPUT_WAITS */
#define F_HELD            752           /* u16 */
#define F_PRESSED         760           /* u16 */
#define F_DIRECTION       764           /* u16 */
#define F_SLOT            775           /* s8: the player slot */
#define DIRECTIONS        0xF

#define INPUT_WAITS       0x08A1B5F0u   /* 32 random waits for each choice */
#define SETTING_WAITS     0x08A1B670u   /* added to them, by the alternate setting */
#define ROTATION          0x08A1B674u   /* the four directions of a full turn, a halfword each */

/* The computer's input timer. */
#define T_STEPS           0             /* steps entered */
#define T_AT              1             /* the step it is on */
#define T_LEFT            2
#define T_TURNING         3             /* a rotation's way: 1 or -1 */
#define T_WAIT            4             /* frames left for this step */
#define T_USE_HELD        7             /* reads F_HELD in place of F_DIRECTION */

/* A step of a command: a direction (its low four bits), and flags. */
#define STEP_COUNT_TWICE  0x400
#define STEP_BITS         0x3FF

static int8_t slot_default(gaddr fighter, int setting) {
    return S8(SLOT_DEFAULTS + (uint32_t)(S8(fighter + F_SLOT) * 20) + (uint32_t)setting);
}

/* A computer fighter's setting: its slot's, unless nobody plays it and it has settings of its own. */
static int8_t cpu_setting(gaddr fighter, int setting) {
    int played = (S8(GAME + G_PLAYER_SLOTS) & (1 << (S8(fighter + F_ID) & 31))) != 0;
    if (!played && *B(CPU_OWN_SETTINGS) != 0) return S8(CPU_SETTINGS + (uint32_t)(setting - SETTING_ALTERNATE));
    return slot_default(fighter, setting);
}

/* The setting a fighter plays with: the saved one in a continuing match (always the layout byte, as
   the PSP code has it), the computer's in input mode 2, else the slot's default. */
static int32_t fighter_setting(Cpu *c, gaddr fighter, int setting, GuestFunc cpu) {
    if (CALL1(f_088D7C1C, fighter) != 0)
        return S8(SLOT_SAVED + (uint32_t)(S8(fighter + F_SLOT) * 208) + SETTING_LAYOUT);
    if (S8(GAME + G_INPUT_MODE) == 2) return (int32_t)CALL1(cpu, fighter);
    return slot_default(fighter, setting);
}

SFA_FUNC(088674D4, cpu_layout)      { RETURN((int32_t)cpu_setting(ARG(0), SETTING_LAYOUT)); }
SFA_FUNC(08867608, cpu_alt_setting) { RETURN((int32_t)cpu_setting(ARG(0), SETTING_ALTERNATE)); }
SFA_FUNC(0886766C, alt_setting)     { RETURN(fighter_setting(c, ARG(0), SETTING_ALTERNATE, f_08867608)); }

/* (fighter, n): command n's entry in the table of the fighter's layout. */
SFA_FUNC(08867538, command_table_entry) {
    gaddr fighter = ARG(0); uint32_t n = ARG(1);
    int32_t layout = fighter_setting(c, fighter, SETTING_LAYOUT, f_088674D4);
    RETURN(*W((layout != 0 ? COMMANDS_LAYOUT_1 : COMMANDS_LAYOUT_0) + (n << 2)));
}

/* (fighter, n): the newly pressed buttons whose move slot holds command n. */
SFA_FUNC(08867BB0, new_presses) {
    gaddr fighter = ARG(0); uint32_t n = ARG(1);
    uint32_t presses = CALL2(f_08867794, fighter, n);
    RETURN(CALL3(f_08867A60, fighter, n, presses));
}

/* (fighter, n): 1 with those presses added to the fighter's, 0 without any. */
SFA_FUNC(08867C30, merge_presses) {
    gaddr fighter = ARG(0);
    uint32_t presses = CALL2(f_08867BB0, fighter, ARG(1));
    if (presses != 0) *H(fighter + F_PRESSED) = (uint16_t)(*H(fighter + F_PRESSED) | presses);
    RETURN(presses != 0);
}

/* Whether command n is entered: by a button bound to it, or as the checker for its kind (from `table`)
   says. The checker answers for the caller. */
static void check_with(Cpu *c, gaddr table, gaddr fighter, gaddr command, uint32_t n) {
    uint32_t entry = CALL2(f_08867538, fighter, n);
    if (CALL2(f_08867C30, fighter, n) != 0) { RETURN(1); return; }
    gaddr checker = *W(table + ((uint32_t)*B(command) << 2));
    ARG(0) = fighter; ARG(1) = command; ARG(2) = entry; ARG(3) = checker;
    rt_call_indirect(c, checker);
}

/* (fighter, command, n) */
SFA_FUNC_WRAPPED(08867708, command_check, anthology_command) { check_with(c, COMMAND_CHECKERS, ARG(0), ARG(1), ARG(2)); }

/* (fighter, a, b): whether direction a counts as b: when they are the same, or, for b up (8) with the
   alternate setting on, when they share a bit. */
SFA_FUNC(0886892C, buttons_match) {
    gaddr fighter = ARG(0);
    uint32_t a = ARG(1) & 0xFFFF, b = ARG(2) & 0xFFFF;
    if (a == b) { RETURN(1); return; }
    if (b != 8) { RETURN(0); return; }
    int32_t alternate = fighter_setting(c, fighter, SETTING_ALTERNATE, f_088674D4);
    RETURN(alternate != 0 && (a & b) != 0);
}

/* A new random wait for the timer's step, then the timer moves on. */
static uint32_t draw_wait(Cpu *c, gaddr fighter, gaddr timer) {
    uint32_t setting = CALL1(f_0886766C, fighter);
    uint32_t random = CALL0(f_08821368);
    uint32_t row = (uint32_t)((S8(fighter + F_CHOICE) + 1) << 5);
    uint32_t wait = *B(INPUT_WAITS + row + (random & 0x1F)) + *B(SETTING_WAITS + setting);
    *B(timer + T_WAIT) = (uint8_t)wait;
    return CALL2(f_08868208, timer, wait);
}

/* (fighter, timer): the next step, with a new wait. */
SFA_FUNC(0886806C, input_wait) {
    gaddr fighter = ARG(0), timer = ARG(1);
    *B(timer + T_AT) = (uint8_t)(*B(timer + T_AT) + 1);
    RETURN(draw_wait(c, fighter, timer));
}

/* (fighter, timer): a new wait for the same step. */
SFA_FUNC(08868100, input_wait_b) { RETURN(draw_wait(c, ARG(0), ARG(1))); }

/* A command's first step: while the fighter's direction is the step's, the timer starts counting (a
   step counted twice goes straight on to `second`); any other direction clears the timer. The caller
   has put the timer on its first step (T_AT) before reading the direction, as the PSP code does. */
static uint32_t first_step(Cpu *c, gaddr fighter, gaddr timer, gaddr step, uint32_t direction, GuestFunc second) {
    uint32_t wanted = *H(step);
    if ((direction & DIRECTIONS) != (wanted & DIRECTIONS)) return CALL1(f_088681F8, timer);
    *B(timer + T_STEPS) = (uint8_t)(*B(timer + T_STEPS) + 1);
    if ((wanted & STEP_COUNT_TWICE) == 0) return CALL2(f_0886806C, fighter, timer);
    *B(timer + T_STEPS) = (uint8_t)(*B(timer + T_STEPS) + 1);
    CALL2(f_0886806C, fighter, timer);
    return CALL3(second, fighter, timer, step);
}

/* (fighter, timer, step) */
SFA_FUNC(088686CC, cpu_dir_step) {
    gaddr fighter = ARG(0), timer = ARG(1);
    *B(timer + T_AT) = 0;
    RETURN(first_step(c, fighter, timer, ARG(2), *H(fighter + F_DIRECTION), f_08868878));
}

/* (fighter, timer, step): the same, reading the held buttons when the timer asks for them and the
   fighter's move is taking its own input. */
SFA_FUNC(08867CBC, cpu_dir_step_b) {
    gaddr fighter = ARG(0), timer = ARG(1);
    *B(timer + T_AT) = 0;
    uint32_t direction = *H(fighter + F_DIRECTION);
    if (*B(timer + T_USE_HELD) != 0 && *B(fighter + F_STATE) == 1 && *B(fighter + F_STATE + 1) == 0
        && (*B(fighter + F_STATE + 2) == 7 || *B(fighter + F_STATE + 2) == 8))
        direction = *H(fighter + F_HELD);
    RETURN(first_step(c, fighter, timer, ARG(2), direction, f_08867EA8));
}

/* (fighter, timer, step): the direction the computer holds, as the turn's first: the timer starts on
   it (up, left, down or right: places 0 to 3 of ROTATION) with the step's count; none, or two at once,
   clears the timer. */
SFA_FUNC(08868AC0, cpu_dir_count) {
    gaddr fighter = ARG(0), timer = ARG(1), step = ARG(2);
    uint32_t direction = *H(fighter + F_CPU_DIRECTION) & DIRECTIONS;
    int place = direction == 8 ? 0 : direction == 2 ? 1 : direction == 4 ? 2 : direction == 1 ? 3 : -1;
    if (place < 0) { RETURN(CALL1(f_088681F8, timer)); return; }
    *B(timer + T_STEPS) = (uint8_t)(*B(timer + T_STEPS) + 1);
    *B(timer + T_AT) = (uint8_t)place;
    *B(timer + T_LEFT) = (uint8_t)*H(step);
    RETURN(CALL2(f_08868100, fighter, timer));
}

/* A later step: the wait runs down (the timer is cleared when it runs out); meanwhile no step left
   draws a new wait, a direction that is not the step's moves the timer on, and the step's direction
   goes to the next step (counted twice with its flag). `may_use_held` lets the timer ask for the held
   buttons; without it all of the step's bits are compared. */
static uint32_t later_step(Cpu *c, gaddr fighter, gaddr timer, gaddr steps, int may_use_held) {
    uint8_t wait = (uint8_t)(*B(timer + T_WAIT) - 1);
    *B(timer + T_WAIT) = wait;
    if (wait == 0) return CALL2(f_088681F8, timer, fighter);
    uint32_t step = *H(steps + (uint32_t)*B(timer + T_AT) * 2);
    int whole_step = !may_use_held;
    uint32_t direction = may_use_held && *B(timer + T_USE_HELD) != 0 ? *H(fighter + F_HELD) : *H(fighter + F_DIRECTION);
    if (step == 0) return CALL2(f_0886806C, fighter, timer);
    if ((direction & DIRECTIONS) != (step & (whole_step ? STEP_BITS : DIRECTIONS)))
        return CALL3(f_08868208, timer, fighter, step & STEP_COUNT_TWICE);
    if (step & STEP_COUNT_TWICE) *B(timer + T_STEPS) = (uint8_t)(*B(timer + T_STEPS) + 1);
    return CALL2(f_0886806C, fighter, timer);
}

/* (fighter, timer, steps) */
SFA_FUNC(08867DD0, cpu_step_wait) {
    RETURN(later_step(c, ARG(0), ARG(1), ARG(2), 1));
}

/* (fighter, timer, steps) */
SFA_FUNC(0886879C, cpu_step_wait_b) {
    RETURN(later_step(c, ARG(0), ARG(1), ARG(2), 0));
}

/* (fighter, timer): a rotation's next step. The wait runs down as above; the direction the computer
   holds must be the next of the turn, or the one before (the turn then goes the other way), for the
   timer to turn with it and draw a new wait. No direction, or any other, moves the timer on. */
SFA_FUNC(08868B90, cpu_rotation) {
    gaddr fighter = ARG(0), timer = ARG(1);
    uint8_t wait = (uint8_t)(*B(timer + T_WAIT) - 1);
    *B(timer + T_WAIT) = wait;
    if (wait == 0) { RETURN(CALL1(f_088681F8, timer)); return; }
    uint32_t direction = *H(fighter + F_CPU_DIRECTION) & DIRECTIONS;
    if (direction == 0) { RETURN(CALL1(f_08868208, timer)); return; }
    uint32_t at = *B(timer + T_AT);
    uint32_t next = *H(ROTATION + (((at + 1) & 3) << 1)), before = *H(ROTATION + (((at - 1) & 3) << 1));
    int way;
    if (CALL3(f_0886892C, fighter, direction, next) != 0) way = 1;
    else if (CALL3(f_0886892C, fighter, direction, before) != 0) way = -1;
    else { RETURN(CALL1(f_08868208, timer)); return; }
    *B(timer + T_TURNING) = (uint8_t)way;
    *B(timer + T_AT) = (uint8_t)((at + (uint32_t)way) & 3);
    *B(timer + T_STEPS) = (uint8_t)(*B(timer + T_STEPS) + 1);
    *B(timer + T_LEFT) = (uint8_t)(*B(timer + T_LEFT) - 1);
    RETURN(CALL2(f_08868100, fighter, timer));
}

/* ---- the command check's other forms ------------------------------------------------------ */

void f_0886A0A4(Cpu *c); void f_0886A0F4(Cpu *c);   /* (fighter): a punch and a kick pressed together (two pairings) */
void f_08869FEC(Cpu *c); void f_0886A048(Cpu *c);   /* (fighter): the same, pressed or released */
void f_0886C508(Cpu *c);                            /* (fighter): whether it may start a move now */
void f_0886DB94(Cpu *c);                            /* (fighter): the strength of the punch pressed */
void f_08867708(Cpu *c); void f_0885E16C(Cpu *c);

#define F_Y               22            /* s16 */
#define F_FLOOR           132           /* s16 */
#define F_CHARACTER       338
#define F_MOVE_FLAG       563
#define F_ESCAPE_TRIED    568
#define F_BLOCKSTUN       586           /* two bytes */
#define F_RELEASED        762           /* u16: the buttons let go this frame */
#define F_COMMANDS        0x468         /* the commands of the fighter itself */
#define BTN_PUNCHES       0x70
#define BTN_KICKS         0x380
#define CPU_LEVEL         0x0950FF68u

#define COMMAND_ALL_PUNCHES 0x81
#define COMMAND_ALL_KICKS   0x82

/* The checker tables the other forms use, each indexed by the kind of command as COMMAND_CHECKERS is. */
#define CHECKERS_WITH_N   0x08A1BD74u
#define CHECKERS_BY_FLAG  0x08A1BD80u

/* (fighter, command, n): command_check with another table of checkers. */
SFA_FUNC_WRAPPED(08868220, command_check_bd30, anthology_command) { check_with(c, 0x08A1BD30u, ARG(0), ARG(1), ARG(2)); }
SFA_FUNC_WRAPPED(08868488, command_check_bd38, anthology_command) { check_with(c, 0x08A1BD38u, ARG(0), ARG(1), ARG(2)); }
SFA_FUNC_WRAPPED(08868640, command_check_bd40, anthology_command) { check_with(c, 0x08A1BD40u, ARG(0), ARG(1), ARG(2)); }
SFA_FUNC_WRAPPED(08868A34, command_check_bd4c, anthology_command) { check_with(c, 0x08A1BD4Cu, ARG(0), ARG(1), ARG(2)); }
SFA_FUNC_WRAPPED(08869008, command_check_bd60, anthology_command) { check_with(c, 0x08A1BD60u, ARG(0), ARG(1), ARG(2)); }
SFA_FUNC_WRAPPED(088699FC, command_check_bd8c, anthology_command) { check_with(c, 0x08A1BD8Cu, ARG(0), ARG(1), ARG(2)); }

/* (fighter, command): command_check for one command number. */
SFA_FUNC(088D2F18, command_5)  { RETURN(CALL3(f_08867708, ARG(0), ARG(1), 0x05)); }
SFA_FUNC(088D2F34, command_6)  { RETURN(CALL3(f_08867708, ARG(0), ARG(1), 0x06)); }
SFA_FUNC(088D2F50, command_17) { RETURN(CALL3(f_08867708, ARG(0), ARG(1), 0x17)); }
SFA_FUNC(088D2F6C, command_12) { RETURN(CALL3(f_08867708, ARG(0), ARG(1), 0x12)); }
SFA_FUNC(088D2F88, command_18) { RETURN(CALL3(f_08867708, ARG(0), ARG(1), 0x18)); }
SFA_FUNC(088D2FA4, command_1)  { RETURN(CALL3(f_08867708, ARG(0), ARG(1), 0x01)); }
SFA_FUNC(088D2FC0, command_11) { RETURN(CALL3(f_08867708, ARG(0), ARG(1), 0x11)); }
SFA_FUNC(088D2FDC, command_4)  { RETURN(CALL3(f_08867708, ARG(0), ARG(1), 0x04)); }
SFA_FUNC(088D2FF8, command_3)  { RETURN(CALL3(f_08867708, ARG(0), ARG(1), 0x03)); }
SFA_FUNC(088D3014, command_2)  { RETURN(CALL3(f_08867708, ARG(0), ARG(1), 0x02)); }
SFA_FUNC(088D3030, command_1a) { RETURN(CALL3(f_08867708, ARG(0), ARG(1), 0x1A)); }
SFA_FUNC(088D304C, command_1b) { RETURN(CALL3(f_08867708, ARG(0), ARG(1), 0x1B)); }
SFA_FUNC(088D3068, command_14) { RETURN(CALL3(f_08867708, ARG(0), ARG(1), 0x14)); }

/* (fighter, command, n): the checker alone (no bound buttons), which is also given n. */
SFA_FUNC(088694E0, command_check_b) {
    gaddr fighter = ARG(0), command = ARG(1); uint32_t n = ARG(2);
    uint32_t entry = CALL2(f_08867538, fighter, n);
    gaddr checker = *W(CHECKERS_WITH_N + ((uint32_t)*B(command) << 2));
    ARG(0) = fighter; ARG(1) = command; ARG(2) = entry; ARG(3) = n; ARG(4) = checker;
    rt_call_indirect(c, checker);
}

/* (fighter, command, flag): a button bound to command 0x80, else the checker, given 1 with the flag
   and 2 without. */
SFA_FUNC(088697C0, command_check_80) {
    gaddr fighter = ARG(0), command = ARG(1); uint32_t flag = ARG(2);
    if (CALL2(f_08867C30, fighter, 0x80) != 0) { RETURN(1); return; }
    gaddr checker = *W(CHECKERS_BY_FLAG + ((uint32_t)*B(command) << 2));
    ARG(0) = fighter; ARG(1) = command; ARG(2) = flag == 0 ? 2 : 1; ARG(3) = checker;
    rt_call_indirect(c, checker);
}

/* All three punches (or kicks) at once: a button bound to that, the pair check, or all of `buttons`
   among `before`, the buttons as they were before the bound ones were added. */
static uint32_t all_at_once(Cpu *c, gaddr fighter, uint32_t before, uint32_t command, GuestFunc pair, uint32_t buttons) {
    if (CALL2(f_08867C30, fighter, command) != 0) return 1;
    if (CALL1(pair, fighter) != 0) return 1;
    return (before & buttons) == buttons;
}
static uint32_t pressed(gaddr fighter)             { return *H(fighter + F_PRESSED); }
static uint32_t pressed_or_released(gaddr fighter) { return *H(fighter + F_PRESSED) | *H(fighter + F_RELEASED); }

SFA_FUNC(08869D9C, held_all_punches)  { gaddr f = ARG(0); RETURN(all_at_once(c, f, pressed(f), COMMAND_ALL_PUNCHES, f_0886A0A4, BTN_PUNCHES)); }
SFA_FUNC(08869EB0, held_all_kicks)    { gaddr f = ARG(0); RETURN(all_at_once(c, f, pressed(f), COMMAND_ALL_KICKS, f_0886A0F4, BTN_KICKS)); }
SFA_FUNC(08869C88, held_all_punches2) { gaddr f = ARG(0); RETURN(all_at_once(c, f, pressed_or_released(f), COMMAND_ALL_PUNCHES, f_08869FEC, BTN_PUNCHES)); }
SFA_FUNC(08869E20, held_all_kicks2)   { gaddr f = ARG(0); RETURN(all_at_once(c, f, pressed_or_released(f), COMMAND_ALL_KICKS, f_0886A048, BTN_KICKS)); }

/* The state a fighter takes for the moves below: 1 / 8 / 0 / 0. */
static void enter_move_state(gaddr fighter, int flag) {
    *B(fighter + F_STATE) = 1; *B(fighter + F_STATE + 1) = 8;
    *B(fighter + F_STATE + 2) = 0; *B(fighter + F_STATE + 3) = 0;
    *B(fighter + F_MOVE_FLAG) = (uint8_t)flag;
}

/* (fighter): characters 6 and 0x14 start their command 9 when it is entered and they may start a move.
   Answers whatever the last function it called did. */
SFA_FUNC(0885E16C, command9_state) {
    gaddr fighter = ARG(0);
    int character = S8(fighter + F_CHARACTER);
    if (character != 6 && character != 0x14) return;
    if (CALL3(f_08867708, fighter, fighter + F_COMMANDS, 9) == 0) return;
    if (CALL1(f_0886C508, fighter) == 0) return;
    enter_move_state(fighter, 1);
    CALL1(f_0886DB94, fighter);
}

/* (fighter): the escape (two or three kicks while within 80 above the floor), once a try: the kicks
   start it when the fighter may start a move. A computer fighter in input mode 2 that nobody plays
   starts it by its level: always at 4, at 5 one time in 8 (one in 4 in blockstun), and a miss there
   marks the try as used. Everything else goes on to command9_state. */
SFA_FUNC(0885DFB0, escape_check) {
    gaddr fighter = ARG(0);
    int height = (int16_t)(S16(fighter + F_Y) - S16(fighter + F_FLOOR));
    if (height < 0 || height >= 80 || S8(fighter + F_ESCAPE_TRIED) != 0 || S8(fighter + F_CHOICE) == -1) {
        CALL1(f_0885E16C, fighter);
        return;
    }
    uint32_t kicks = pressed_or_released(fighter) & BTN_KICKS;
    if (kicks == 0x380 || kicks == 0x180 || kicks == 0x280 || kicks == 0x300) {
        if (CALL1(f_0886C508, fighter) != 0) enter_move_state(fighter, 0);
        return;
    }
    int played = (S8(GAME + G_PLAYER_SLOTS) & (1 << (S8(fighter + F_ID) & 31))) != 0;
    if (S8(GAME + G_INPUT_MODE) == 2 && !played && CALL1(f_0886C508, fighter) != 0) {
        uint32_t level = *B(CPU_LEVEL);
        if (level == 4) { enter_move_state(fighter, 0); return; }
        if (level == 5) {
            int blockstun = S8(fighter + F_BLOCKSTUN) != 0 || S8(fighter + F_BLOCKSTUN + 1) != 0;
            int32_t random = (int32_t)CALL0(f_08821368), mask = blockstun ? 3 : 7;
            if ((random >= 0 ? random & mask : -(-random & mask)) == 0) { enter_move_state(fighter, 0); return; }
            *B(fighter + F_ESCAPE_TRIED) = 1;
        }
    }
    CALL1(f_0885E16C, fighter);
}

void f_088678B0(Cpu *c);   /* (fighter): its buttons as a byte */

/* (fighter, n): the move slot among the fighter's buttons that holds command n. */
SFA_FUNC(08867BF0, command_slot_in_buttons) {
    gaddr fighter = ARG(0);
    uint32_t n = ARG(1);
    uint32_t buttons = CALL2(f_088678B0, fighter, n);
    CALL3(f_08867A60, fighter, n, buttons);
}

void f_088699D8(Cpu *c);   /* (fighter, count) */

/* (fighter, count, buttons): with one of the buttons pressed the count moves on (0x088699D8); else it
   is cleared (0x088681F8, count first). The arguments the PSP code leaves in a2, a3 are kept. */
SFA_FUNC(08869860, input_count_or_reset) {
    gaddr fighter = ARG(0);
    uint32_t count = ARG(1);
    uint32_t hit = (ARG(2) & 0xFFFF) & *H(fighter + F_PRESSED);
    ARG(3) = count;
    if (hit != 0) { ARG(2) = count; f_088699D8(c); }
    else { ARG(2) = 0; ARG(0) = count; ARG(1) = fighter; f_088681F8(c); }
}
