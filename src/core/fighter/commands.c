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

#define F_HELD_DIRS       764           /* u16: the directions held, low four bits */

/* (fighter, timer, input): one step of a direction input: the input's four direction bits (its +2)
   against those the fighter holds, any of them with bit 0x2000, else exactly them. A match counts the
   timer's +4 down, and at 0 one more is done (+0 on, +1 = 1); the timer moves on. Otherwise it is
   cleared. */
SFA_FUNC(088690EC, input_direction_step) {
    gaddr fighter = ARG(0), timer = ARG(1), input = ARG(2);
    uint32_t want = *H(input + 2);
    uint32_t dirs = want & 0xF, held = *H(fighter + F_HELD_DIRS) & 0xF;
    ARG(0) = timer;
    int match = (want & 0x2000) ? (held & dirs) != 0 : held == dirs;
    if (!match) { f_088681F8(c); return; }
    uint32_t left = ((uint32_t)*B(timer + 4) - 1u) & 0xFF;
    *B(timer + 4) = (uint8_t)left;
    if (left == 0) {
        *B(timer) = (uint8_t)(*B(timer) + 1);
        *B(timer + 1) = 1;
    }
    f_08868208(c);
}

/* (fighter, timer, input): a direction input's step starts: one more done, its count the input's first
   byte (6 for a fighter with +251 set), then the direction step. */
SFA_FUNC(08869094, input_step_start) {
    gaddr fighter = ARG(0), timer = ARG(1), input = ARG(2);
    *B(timer) = (uint8_t)(*B(timer) + 1);
    *B(timer + 4) = S8(fighter + 251) == 0 ? (uint8_t)*H(input) : 6;
    ARG(0) = fighter; ARG(1) = timer; ARG(2) = input; f_088690EC(c);
}

/* (fighter, n): whether any move slot among its buttons holds command n. */
SFA_FUNC(08867C84, command_in_buttons) { f_08867BF0(c); RETURN(c->r[2] != 0); }

void f_08868214(Cpu *c);   /* (timer) */
void f_088688EC(Cpu *c);   /* (fighter, timer): whether to take 0x08868214 */

/* (fighter, timer): the timer's count (+4) runs down: at 0 it is cleared; else it moves on, by
   0x08868214 when 0x088688EC says so. */
SFA_FUNC(08868878, timer_step) {
    gaddr timer = ARG(1);
    uint8_t left = (uint8_t)(*B(timer + 4) - 1);
    *B(timer + 4) = left;
    if (left == 0) { ARG(0) = timer; f_088681F8(c); return; }
    f_088688EC(c);
    uint32_t take = c->r[2];
    ARG(0) = timer;
    if (take != 0) f_08868214(c);
    else f_08868208(c);
}

void f_08877258(Cpu *c);   /* (fighter, pattern): whether the computer goes for it */

#define F_IS_CPU          373
#define F_HELD_BEFORE     754           /* u16: the buttons held the frame before */
#define CPU_INPUT_PATTERN 0x08A22BA0u

/* (fighter): how many of its two kinds of input are in: for a person a change of direction (the low
   four bits of the held buttons against the frame before) and a button pressed (bits 4 - 9); for the
   computer two checks against CPU_INPUT_PATTERN. */
SFA_FUNC(08863D70, inputs_in) {
    gaddr fighter = ARG(0);
    uint32_t n = 0;
    if (S8(fighter + F_IS_CPU) == 0) {
        if (((*H(fighter + F_HELD) ^ *H(fighter + F_HELD_BEFORE)) & 0xF) != 0) n = 1;
        if (*H(fighter + F_PRESSED) & 0x3F0) n = (n + 1) & 0xFFFF;
    } else {
        ARG(0) = fighter; ARG(1) = CPU_INPUT_PATTERN; f_08877258(c);
        if (c->r[2] != 0) n = 1;
        ARG(0) = fighter; ARG(1) = CPU_INPUT_PATTERN; f_08877258(c);
        if (c->r[2] != 0) n = (n + 1) & 0xFFFF;
    }
    RETURN(n);
}

#define F_BUTTON_COMMANDS 1150          /* s16 x 8: the command each button stands for */

/* (fighter): 1 when one of its new presses is the button for command 0x36, 2 for 0x37, 0 for neither;
   the first pressed of the eight that is either decides. */
SFA_FUNC(088679BC, new_press_36_or_37) {
    gaddr fighter = ARG(0);
    ARG(0) = fighter; ARG(1) = 0; f_08867794(c);
    uint32_t pressed = c->r[2];
    uint32_t found = 0;
    for (uint32_t i = 0; i < 8; i++) {
        if (!(pressed & (1u << i))) continue;
        int32_t command = S16(fighter + 2 * i + F_BUTTON_COMMANDS);
        if (command == 0x36) { found = 1; break; }
        if (command == 0x37) { found = 2; break; }
    }
    RETURN(found);
}

/* ---- a command's elements: held buttons, directions, releases, buttons ------------------------- */
/* (fighter, state, table): the command's state is +0 its step, +1 its element, +2 / +4 two timers; the
   table holds a word for each element (the low four bits a direction, bits 4 .. 9 buttons, bit 10 hold,
   bit 13 any of them). The argument registers the PSP code leaves are left the same (ARG(n)). */

#define S_STEP         0
#define S_ELEMENT      1
#define S_HOLD         2
#define S_TIMER        4
#define E_HOLD         0x400
#define E_ANY          0x2000

static void on_state(Cpu *c, gaddr state, GuestFunc fn) { ARG(0) = state; fn(c); }

/* (fighter, state, table): a held-button element's timer: +4 counts down, and each time it runs out +2
   drops by 2 (0 ends it, else +4 = 2). With no buttons, or none the element names, the command fails;
   the light / medium / heavy pairs need +2 under 2 / 4 / 6 to fail, else it holds. */
SFA_FUNC(088693B0, cmd_hold_buttons) {
    gaddr fighter = ARG(0), state = ARG(1), table = ARG(2);
    uint32_t t4 = (uint32_t)(*B(state + S_TIMER) - 1);
    ARG(3) = t4 & 0xFF; ARG(4) = t4;
    *B(state + S_TIMER) = (uint8_t)t4;
    if ((t4 & 0xFF) == 0) {
        uint32_t hold = (uint32_t)(*B(state + S_HOLD) - 2) & 0xFF;
        *B(state + S_HOLD) = (uint8_t)hold;
        if (hold == 0) { on_state(c, state, f_088681F8); return; }
        *B(state + S_TIMER) = 2;
    }
    uint32_t element = *H(table + *B(state + S_ELEMENT) * 2);
    uint32_t buttons = (*H(fighter + F_PRESSED) | *H(fighter + 762)) & 0x3F0;
    ARG(2) = element;
    GuestFunc next = f_08868208;
    if (buttons != 0) {
        uint32_t m = buttons & element & 0xFFFF;
        ARG(2) = m;
        if (m != 0) {
            int limit = (m & 0x90) ? 2 : (m & 0x120) ? 4 : (m & 0x240) ? 6 : 0;
            if (limit != 0 && *B(state + S_HOLD) >= (uint32_t)limit) next = f_08868214;
        }
    }
    on_state(c, state, next);
}

/* (fighter, state, table): a command element: with bit 13 the stick must share a direction with it,
   without it match exactly (an empty element is the wait 0x0886806C); a mismatch fails. A matched
   element with bit 10 moves on (the next step and element, +4 = 0xA, +2 = 6) into the held-button
   timer, otherwise the wait. */
SFA_FUNC(088692C4, cmd_element) {
    gaddr fighter = ARG(0), state = ARG(1), table = ARG(2);
    uint32_t index = *B(state + S_ELEMENT);
    uint32_t element = *H(table + index * 2);
    uint32_t stick = *H(fighter + F_HELD_DIRS) & 0xF, dir = element & 0xF;
    RETURN(element & E_ANY);
    if (element & E_ANY) {
        if ((stick & dir) == 0) { on_state(c, state, f_08868208); return; }
    } else if (element == 0) {
        ARG(0) = fighter; ARG(1) = state; ARG(2) = fighter; f_0886806C(c);
        return;
    } else if (stick != dir) { on_state(c, state, f_08868208); return; }
    ARG(3) = table;
    if (element & E_HOLD) {
        *B(state + S_STEP) = (uint8_t)(*B(state + S_STEP) + 1);
        *B(state + S_ELEMENT) = (uint8_t)(index + 1);
        *B(state + S_TIMER) = 0xA; *B(state + S_HOLD) = 6;
        ARG(4) = 6;
        ARG(0) = fighter; ARG(1) = state; ARG(2) = table; f_088693B0(c);
    } else { ARG(0) = fighter; ARG(1) = state; ARG(2) = fighter; f_0886806C(c); }
}

/* (fighter, state, table): the element's timer +4 counts down: out of time it ends, else the element
   check. */
SFA_FUNC(0886926C, cmd_element_timed) {
    gaddr fighter = ARG(0), state = ARG(1), table = ARG(2);
    uint32_t t4 = (uint32_t)(*B(state + S_TIMER) - 1);
    ARG(4) = table;
    *B(state + S_TIMER) = (uint8_t)t4;
    ARG(3) = t4 & 0xFF; ARG(2) = fighter;
    if ((t4 & 0xFF) == 0) { on_state(c, state, f_088681F8); return; }
    ARG(3) = table; ARG(0) = fighter; ARG(1) = state; ARG(2) = table; f_088692C4(c);
}

/* (fighter, state, table): a release element: the stick must leave the first entry's direction (with
   bit 13 share none of it, else differ), or the command fails; then the next step, the wait and the
   element check. */
SFA_FUNC(088691A0, cmd_release) {
    gaddr fighter = ARG(0), state = ARG(1), table = ARG(2);
    uint32_t element = *H(table + 2);
    uint32_t stick = *H(fighter + F_HELD_DIRS) & 0xF, dir = element & 0xF;
    int fail = (element & E_ANY) ? ((stick & dir) & 0xFFFF) != 0 : stick == dir;
    if (fail) { on_state(c, state, f_08868208); return; }
    *B(state + S_STEP) = (uint8_t)(*B(state + S_STEP) + 1);
    ARG(0) = fighter; ARG(1) = state; f_0886806C(c);
    ARG(0) = fighter; ARG(1) = state; ARG(2) = table; f_088692C4(c);
}

void f_0886766C(Cpu *c);   /* (fighter): the alternate setting */

#define RANDOM_DELAYS  0x08A1B650u   /* by a random 0 .. 31 */
#define SETTING_DELAYS 0x08A1B670u   /* by the alternate setting */

/* (fighter, state): +1 on, and +4 a random delay plus the alternate setting's; then the step
   0x08868208. */
SFA_FUNC(08868184, cmd_random_wait) {
    gaddr state = ARG(1);
    f_0886766C(c);
    uint32_t setting = c->r[2];
    ARG(0) = (uint32_t)*B(state + S_ELEMENT) + 1;
    *B(state + S_ELEMENT) = (uint8_t)ARG(0);
    f_08821368(c);
    uint32_t delay = *B(RANDOM_DELAYS + (c->r[2] & 0x1F));
    ARG(2) = delay;
    *B(state + S_TIMER) = (uint8_t)(delay + *B(SETTING_DELAYS + setting));
    on_state(c, state, f_08868208);
}

/* (fighter, state, table): a button element: +1 cleared; with none of the element's buttons pressed it
   ends, else the next step and, with bit 10, it holds, otherwise a random wait. */
SFA_FUNC(08868514, cmd_button) {
    gaddr fighter = ARG(0), state = ARG(1), table = ARG(2);
    *B(state + S_ELEMENT) = 0;
    uint32_t element = *H(table);
    uint32_t m = *H(fighter + F_PRESSED) & (element & 0x3FF) & 0xFFFF;
    ARG(2) = element; ARG(3) = state; ARG(4) = m; ARG(1) = fighter; ARG(0) = state;
    if (m == 0) { f_088681F8(c); return; }
    ARG(3) = (uint32_t)*B(state + S_STEP) + 1;
    ARG(2) = element & E_HOLD;
    *B(state + S_STEP) = (uint8_t)ARG(3);
    if (element & E_HOLD) { f_08868214(c); return; }
    ARG(2) = state; ARG(0) = fighter; ARG(1) = state; f_08868184(c);
}

/* (fighter, state, table): a button element that must match exactly (bit 13: any of them): +1 cleared;
   no button, or (without bit 13) not exactly the held buttons, ends it; else the next step and, with
   bit 10, it holds, otherwise a random wait. */
SFA_FUNC(088682AC, cmd_button_exact) {
    gaddr fighter = ARG(0), state = ARG(1), table = ARG(2);
    *B(state + S_ELEMENT) = 0;
    uint32_t element = *H(table);
    uint32_t want = element & 0x3FF;
    uint32_t m = *H(fighter + F_PRESSED) & want & 0xFFFF;
    ARG(4) = state; ARG(3) = element; ARG(2) = want; ARG(5) = m; ARG(1) = fighter; ARG(0) = state;
    int ok = m != 0;
    if (ok && !(element & E_ANY)) {
        ARG(4) = *H(fighter + F_HELD) & 0x3FF;
        if (want != ARG(4)) ok = 0;
    }
    if (!ok) { f_088681F8(c); return; }
    ARG(2) = (uint32_t)*B(state + S_STEP) + 1;
    ARG(3) = element & E_HOLD;
    *B(state + S_STEP) = (uint8_t)ARG(2);
    if (element & E_HOLD) { f_08868214(c); return; }
    ARG(2) = state; ARG(0) = fighter; ARG(1) = state; f_08868184(c);
}

void f_08867C84(Cpu *c);   /* (fighter, n): whether its buttons hold command n */
/* ---- direction elements and the buttons as a byte ----------------------------------------------- */

#define G_MODE_AT        114                 /* GAME + 114, s8 */
#define PAD_WORDS        0x08E75BA0u         /* the pads' held words at +4, +48, +92 */
#define F_OWN_BUTTONS    362                 /* u16: its own buttons in mode 2 */
#define F_PAD            775                 /* s8: which pad */

/* Whether the directions the element wants are all held, else whether its buttons hold command `n`. */
static int dir_held(Cpu *c, gaddr fighter, gaddr element, uint32_t n) {
    uint32_t want = *H(element);
    if (((*H(fighter + F_HELD_DIRS) & 0x3F0 & want) & 0xFFFF) == want) return 1;
    ARG(0) = fighter; ARG(1) = n; f_08867C84(c);
    return c->r[2] != 0;
}

/* (fighter, timer, element, n): held, the timer's next step with a 0x20-frame window and +2 cleared
   (it moves on); else it lapses. */
SFA_FUNC(0886954C, command_dir_step) {
    gaddr fighter = ARG(0), timer = ARG(1), element = ARG(2);
    uint32_t n = ARG(3);
    if (!dir_held(c, fighter, element, n)) { on_state(c, timer, f_088681F8); return; }
    *B(timer + S_STEP) = (uint8_t)(*B(timer + S_STEP) + 1);
    *B(timer + S_TIMER) = 0x20;
    *H(timer + S_HOLD) = 0;
    on_state(c, timer, f_08868208);
}

/* (fighter, timer, element, n): held, +2 counts up and +4 down, the next step at 0 (it moves on either
   way); else it lapses. */
SFA_FUNC(088695E0, command_dir_hold) {
    gaddr fighter = ARG(0), timer = ARG(1), element = ARG(2);
    uint32_t n = ARG(3);
    if (!dir_held(c, fighter, element, n)) { on_state(c, timer, f_088681F8); return; }
    *H(timer + S_HOLD) = (uint16_t)(*H(timer + S_HOLD) + 1);
    uint32_t left = (uint32_t)*B(timer + S_TIMER) - 1;
    *B(timer + S_TIMER) = (uint8_t)left;
    if ((left & 0xFF) == 0) *B(timer + S_STEP) = (uint8_t)(*B(timer + S_STEP) + 1);
    on_state(c, timer, f_08868208);
}

/* (fighter): its buttons as a byte (0x10, 0x20, 0x40, 0x80, 0x100, 0x200, 0x4000, 0x8000 into bits
   0 - 7): its own +362 in mode 2, else the pad its +775 names (0, 1, 2; none above 2). a0 and a1 are left
   with bits 15 and 14, as the PSP code leaves them. */
SFA_FUNC(088678B0, fighter_buttons_byte) {
    gaddr fighter = ARG(0);
    uint32_t v;
    ARG(2) = (uint32_t)S8(0x08E75910u + G_MODE_AT);
    if (S8(0x08E75910u + G_MODE_AT) == 2) v = *H(fighter + F_OWN_BUTTONS);
    else {
        int32_t pad = S8(fighter + F_PAD);
        if (pad < 0) v = (uint32_t)pad;
        else if (pad <= 2) v = *W(PAD_WORDS + 4 + 44 * (uint32_t)pad) & 0xFFFF;
        else v = 0;
    }
    static const uint32_t bit[8] = { 0x10, 0x20, 0x40, 0x80, 0x100, 0x200, 0x4000, 0x8000 };
    uint32_t r = 0;
    for (int i = 0; i < 8; i++) if (v & bit[i]) r |= 1u << i;
    ARG(1) = v & 0x4000;
    ARG(0) = v & 0x8000;
    RETURN(r);
}

/* ---- a command step against the buttons held ------------------------------------------------------- */

void f_08868214(Cpu *c);   /* (state): the command's step taken */
void f_08869FEC(Cpu *c);   /* (fighter): 1 when all three punches count as pressed */
void f_0886A048(Cpu *c);   /* (fighter): the same for the kicks */

/* (fighter, state, table): the state's timer (+4) counts down (at 0 it lapses); else the table's
   element for its place (+1) against the buttons held: 0x1800 always moves on; with 0x1000 one of its
   buttons held, and for 0x4000 / 0x8000 all three punches / kicks (or their press), takes the step,
   else it moves on; without 0x1000 any of its buttons held takes the step, none moves on. */
SFA_FUNC(08867EA8, fighter_command_step) {
    gaddr fighter = ARG(0), state = ARG(1), table = ARG(2);
    uint32_t left = (uint32_t)*B(state + 4) - 1;
    *B(state + 4) = (uint8_t)left;
    if ((left & 0xFF) == 0) { on_state(c, state, f_088681F8); return; }
    uint32_t element = *H(table + 2u * *B(state + 1));
    uint32_t held = (*H(fighter + 760) | *H(fighter + 762)) & 0xFFFF;
    uint32_t buttons = element & 0x3F0;
    if ((element & 0x1800) == 0x1800) { on_state(c, state, f_08868208); return; }
    if (!(element & 0x1000)) { on_state(c, state, (buttons & held) ? f_08868214 : f_08868208); return; }
    held &= buttons;
    if (element & 0x4000) {
        if ((held & 0x70) == 0x70) { on_state(c, state, f_08868214); return; }
        ARG(0) = fighter; f_08869FEC(c);
        if (c->r[2] != 0) { on_state(c, state, f_08868214); return; }
    }
    int ok = 0;
    if (element & 0x8000) {
        if ((held & 0x380) == 0x380) ok = 1;
        else { ARG(0) = fighter; f_0886A048(c); ok = c->r[2] != 0; }
    }
    on_state(c, state, ok ? f_08868214 : f_08868208);
}

/* ---- characters' move inputs tried in order ---------------------------------------------------- */

void f_089B5168(Cpu *c); void f_089B5238(Cpu *c); void f_089B52EC(Cpu *c); void f_089B543C(Cpu *c);
void f_089B54E8(Cpu *c); void f_089B53A0(Cpu *c); void f_089B5594(Cpu *c); void f_089B563C(Cpu *c);
void f_089B56DC(Cpu *c); void f_089B577C(Cpu *c);
void f_089B92E0(Cpu *c); void f_089B9500(Cpu *c); void f_089B93A8(Cpu *c); void f_089B9454(Cpu *c);
void f_089B9614(Cpu *c); void f_089B9734(Cpu *c); void f_089B9A10(Cpu *c); void f_089B97DC(Cpu *c);
void f_089B9880(Cpu *c); void f_089B9AC4(Cpu *c); void f_089B9B50(Cpu *c); void f_089B9BF0(Cpu *c);
void f_089C0980(Cpu *c); void f_089C09B8(Cpu *c); void f_089C0AA8(Cpu *c); void f_089C0B54(Cpu *c);
void f_089C0C08(Cpu *c); void f_089C0D20(Cpu *c); void f_089C0DC0(Cpu *c); void f_089C0E68(Cpu *c);
void f_089C0F04(Cpu *c); void f_089C0FB0(Cpu *c); void f_089C1104(Cpu *c); void f_089C1064(Cpu *c);
void f_089C6E10(Cpu *c); void f_089C77A0(Cpu *c); void f_089C7594(Cpu *c); void f_089C7640(Cpu *c);
void f_089C7220(Cpu *c); void f_089C76FC(Cpu *c); void f_089C7360(Cpu *c); void f_089C7474(Cpu *c);
void f_089C72C0(Cpu *c); void f_089C785C(Cpu *c); void f_089C6F74(Cpu *c); void f_089C6ED8(Cpu *c);

/* Each input in turn with the fighter until one answers; whether one did. */
static int inputs_tried(Cpu *c, gaddr fighter, const GuestFunc *inputs, int n) {
    for (int i = 0; i < n; i++) { ARG(0) = fighter; inputs[i](c); if (c->r[2] != 0) return 1; }
    return 0;
}

/* (fighter): a character's move inputs, ten in the game's order (the throw last). */
SFA_FUNC(089B5050, move_tries_b5050) {
    static const GuestFunc inputs[10] = { f_089B5168, f_089B5238, f_089B52EC, f_089B543C, f_089B54E8,
                                          f_089B53A0, f_089B5594, f_089B563C, f_089B56DC, f_089B577C };
    inputs_tried(c, ARG(0), inputs, 10);
}

/* (fighter): another character's twelve. */
SFA_FUNC(089B920C, move_tries_b920c) {
    static const GuestFunc inputs[12] = { f_089B92E0, f_089B9500, f_089B93A8, f_089B9454, f_089B9614, f_089B9734,
                                          f_089B9A10, f_089B97DC, f_089B9880, f_089B9AC4, f_089B9B50, f_089B9BF0 };
    inputs_tried(c, ARG(0), inputs, 12);
}

/* (fighter): another character: 0x089C0980 first whatever it says, then eleven. */
SFA_FUNC(089C08B4, move_tries_c08b4) {
    static const GuestFunc inputs[11] = { f_089C09B8, f_089C0AA8, f_089C0B54, f_089C0C08, f_089C0D20, f_089C0DC0,
                                          f_089C0E68, f_089C0F04, f_089C0FB0, f_089C1104, f_089C1064 };
    gaddr fighter = ARG(0);
    f_089C0980(c);
    inputs_tried(c, fighter, inputs, 11);
}

/* (fighter): another character: one, then six with GAME + 74 set or eight without (in another order),
   then three more, the throw among them. */
SFA_FUNC(089C6CC4, move_tries_c6cc4) {
    static const GuestFunc first[1] = { f_089C6E10 };
    static const GuestFunc flagged[6] = { f_089C77A0, f_089C7594, f_089C7640, f_089C7220, f_089C76FC, f_089C7360 };
    static const GuestFunc plain[8] = { f_089C7474, f_089C77A0, f_089C7594, f_089C72C0,
                                        f_089C7640, f_089C7220, f_089C76FC, f_089C7360 };
    static const GuestFunc last[3] = { f_089C785C, f_089C6F74, f_089C6ED8 };
    gaddr fighter = ARG(0);
    if (inputs_tried(c, fighter, first, 1)) return;
    int took = S8(GAME + 74) != 0 ? inputs_tried(c, fighter, flagged, 6) : inputs_tried(c, fighter, plain, 8);
    if (!took) inputs_tried(c, fighter, last, 3);
}

/* ---- two-button presses ----------------------------------------------------------------------- */

/* (fighter): light kick with heavy punch, or light punch with heavy kick, just pressed. */
SFA_FUNC(0886A0A4, pressed_lk_hp_or_lp_hk) {
    uint32_t pressed = *H(ARG(0) + F_PRESSED);
    RETURN(((pressed & 0x80) && (pressed & 0x40)) || ((pressed & 0x10) && (pressed & 0x200)));
}
/* (fighter): middle kick with heavy punch, or middle punch with heavy kick, just pressed. */
SFA_FUNC(0886A0F4, pressed_mk_hp_or_mp_hk) {
    uint32_t pressed = *H(ARG(0) + F_PRESSED);
    RETURN(((pressed & 0x100) && (pressed & 0x40)) || ((pressed & 0x20) && (pressed & 0x200)));
}


/* (fighter): from its buttons (+752): 1 when `held` and 0x40 are set, or when `dir` and 0x200 are; else 0. */
static void buttons_752(Cpu *c, uint32_t held, uint32_t dir) {
    ARG(0) = *H(ARG(0) + 752);
    c->r[5] = ARG(0) & held;
    if (c->r[5] != 0) {
        c->r[5] = ARG(0) & 0x40;
        if (c->r[5] != 0) { c->r[2] = 1; return; }
    }
    c->r[5] = ARG(0) & dir;
    c->r[2] = 0;
    if (c->r[5] == 0) return;
    ARG(0) &= 0x200;
    if (ARG(0) != 0) c->r[2] = 1;
}

SFA_FUNC(0886A144, buttons_80_10) { buttons_752(c, 0x80, 0x10); }

SFA_FUNC(0886A194, buttons_100_20) { buttons_752(c, 0x100, 0x20); }



void f_088681F8(Cpu *c);
void f_08868208(Cpu *c);
void f_08868214(Cpu *c);

static void frame_out(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter, rec, keys): the rec's count at +4 one down; at zero 0x088681F8 (rec); else 0x08868214 (rec)
 * when any of the keys' +2 directions (0x3F0) is in the fighter's +760 | +762, otherwise 0x08868208
 * (rec) (0x20 frame). */
SFA_FUNC(08868F8C, count_4_by_keys_760) {
    c->r[29] -= 0x20;
    c->r[8] = *B(ARG(1) + 4) - 1u;
    ARG(3) = c->r[8] & 0xFF;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(1) + 4) = (uint8_t)c->r[8];
    if (ARG(3) == 0) { ARG(0) = ARG(1); f_088681F8(c); frame_out(c); return; }
    ARG(2) = *H(ARG(2) + 2);
    ARG(3) = *H(ARG(0) + 760);
    ARG(0) = *H(ARG(0) + 762);
    ARG(2) &= 0x3F0;
    ARG(0) = (ARG(3) | ARG(0)) & 0xFFFF;
    ARG(0) &= ARG(2);
    if (ARG(0) == 0) { ARG(0) = ARG(1); f_08868208(c); }
    else { ARG(0) = ARG(1); f_08868214(c); }
    frame_out(c);
}



void f_088681F8(Cpu *c);
void f_08868208(Cpu *c);
void f_08868214(Cpu *c);

static void frame_out_tails453(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter, rec, keys): the rec's count at +4 one down; at zero 0x088681F8 (rec); else, by the
 * fighter's directions (+760 & 0xF): none, 0x08868208 (rec); some of the keys, 0x08868214 (rec);
 * others, 0x088681F8 (rec) (0x20 frame). */
SFA_FUNC(08869950, count_4_by_dirs_760) {
    c->r[29] -= 0x20;
    ARG(3) = *B(ARG(1) + 4) - 1u;
    *B(ARG(1) + 4) = (uint8_t)ARG(3);
    ARG(3) &= 0xFF;
    *W(c->r[29] + 16) = c->r[31];
    ARG(2) &= 0xFFFF;
    if (ARG(3) == 0) { ARG(0) = ARG(1); f_088681F8(c); frame_out_tails453(c); return; }
    ARG(0) = *H(ARG(0) + 760) & 0xF;
    int none = ARG(0) == 0;
    ARG(0) &= ARG(2);
    if (none) { ARG(0) = ARG(1); f_08868208(c); }
    else if (ARG(0) == 0) { ARG(0) = ARG(1); f_088681F8(c); }
    else { ARG(0) = ARG(1); f_08868214(c); }
    frame_out_tails453(c);
}



/* (x, rec): v0 = the rank of the rec's count at +2 (1 below 121, then 2..9 below 241, 481, 961, 1441,
 * 1921, 2401, 2881, 3361, else 10); the rec's +0, +2 and +7 cleared. */
SFA_FUNC(08869734, rank_of_count_2) {
    ARG(0) = ARG(1) + 2;
    ARG(0) = (uint32_t)S16(ARG(0));
    ARG(2) = (int32_t)ARG(0) < 121;
    int done = ARG(2) != 0;
    c->r[2] = 1;
    if (!done) {
        static const uint16_t th[7] = { 241, 481, 961, 1441, 1921, 2401, 2881 };
        int k;
        for (k = 0; k < 7; k++) {
            ARG(3) = (int32_t)ARG(0) < (int32_t)th[k];
            ARG(2) = (uint32_t)(k + 2);
            if (ARG(3) != 0) break;
        }
        if (k == 7) {
            ARG(2) = 0xA;
            ARG(0) = (int32_t)ARG(0) < 3361;
            if (ARG(0) != 0) ARG(2) = 9;
        }
        c->r[2] = ARG(2);
    }
    *B(ARG(1)) = 0;
    *B(ARG(1) + 2) = 0;
    *B(ARG(1) + 7) = 0;
}



void f_088681F8(Cpu *c);
void f_08868208(Cpu *c);
void f_088699D8(Cpu *c);

static void frame_out_tails459(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter, rec, mask): the rec's +4 one down; at zero 0x088681F8 (rec); else when the fighter's +752 &
 * 0xF is clear 0x088699D8 (fighter, rec), when it shares bits with mask 0x08868208 (rec, them), and
 * otherwise 0x088681F8 (rec) (0x20 frame). */
SFA_FUNC(088698B4, rec_count_4_by_752_mask) {
    c->r[29] -= 0x20;
    ARG(3) = ARG(1);
    ARG(1) = *B(ARG(3) + 4) - 1u;
    *B(ARG(3) + 4) = (uint8_t)ARG(1);
    c->r[8] = ARG(1) & 0xFF;
    ARG(2) &= 0xFFFF;
    ARG(1) = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = ARG(3);
    if (c->r[8] == 0) { f_088681F8(c); frame_out_tails459(c); return; }
    ARG(3) = *H(ARG(1) + 752) & 0xF;
    if (ARG(3) == 0) {
        ARG(2) = ARG(0);
        ARG(0) = ARG(1);
        ARG(1) = ARG(2); f_088699D8(c);
        frame_out_tails459(c);
        return;
    }
    ARG(1) = ARG(3) & ARG(2);
    if (ARG(1) == 0) { f_088681F8(c); frame_out_tails459(c); return; }
    f_08868208(c);
    frame_out_tails459(c);
}



void f_08868184(Cpu *c);
void f_088681F8(Cpu *c);
void f_08868208(Cpu *c);
void f_08868214(Cpu *c);

static void frame_out_tails461(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter, rec, table): the rec's +4 one down; at zero 0x088681F8 (rec); else by the half for the rec's
 * +1 in the table: when its low ten bits are not the fighter's +760 0x08868208 (rec, ...), else with bit
 * 10 0x08868214 (rec, ...) and without it 0x08868184 (fighter, rec) (0x20 frame). */
SFA_FUNC(0886859C, rec_count_4_by_760_table) {
    c->r[29] -= 0x20;
    ARG(3) = ARG(1);
    c->r[8] = *B(ARG(3) + 4);
    ARG(1) = ARG(0);
    ARG(0) = c->r[8] - 1;
    *B(ARG(3) + 4) = (uint8_t)ARG(0);
    c->r[8] = ARG(0) & 0xFF;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = ARG(3);
    if (c->r[8] == 0) { f_088681F8(c); frame_out_tails461(c); return; }
    ARG(3) = *B(ARG(0) + 1);
    c->r[8] = *H(ARG(1) + 760);
    ARG(3) += ARG(3);
    ARG(2) += ARG(3);
    ARG(2) = *H(ARG(2));
    ARG(3) = ARG(2) & 0x3FF;
    int other = ARG(3) != c->r[8];
    ARG(2) &= 0x400;
    if (other) { f_08868208(c); frame_out_tails461(c); return; }
    int clear = ARG(2) == 0;
    ARG(2) = ARG(0);
    if (!clear) { f_08868214(c); frame_out_tails461(c); return; }
    ARG(0) = ARG(1);
    ARG(1) = ARG(2); f_08868184(c);
    frame_out_tails461(c);
}



void f_08868184(Cpu *c);
void f_088681F8(Cpu *c);
void f_08868208(Cpu *c);
void f_08868214(Cpu *c);

static void frame_out_tails472(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter, script, table): the script's count +4 one down, at 0 0x088681F8 (script); else its step +1's
 * half of the table checked against the held buttons +760: none held 0x08868208, a 0x2000 step needs any
 * of its buttons (0x08868208 when not), else the new buttons +752 must be exactly its buttons
 * (0x088681F8 when not); a met step with 0x400 runs 0x08868214, else 0x08868184 (fighter, script) (0x20
 * frame). */
SFA_FUNC(08868368, script_input_step) {
    c->r[29] -= 0x20;
    ARG(3) = ARG(1);
    c->r[8] = *B(ARG(3) + 4);
    ARG(1) = ARG(0);
    ARG(0) = c->r[8] - 1;
    *B(ARG(3) + 4) = (uint8_t)ARG(0);
    c->r[8] = ARG(0) & 0xFF;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = ARG(3);
    if (c->r[8] == 0) { f_088681F8(c); frame_out_tails472(c); return; }
    ARG(3) = (uint32_t)*B(ARG(0) + 1) * 2;
    c->r[9] = *H(ARG(1) + 760);
    c->r[8] = *H(ARG(2) + ARG(3));
    ARG(2) = c->r[9] & 0x3FF;
    c->r[9] = ARG(2) & 0xFFFF;
    ARG(3) = c->r[8] & 0x3FF;
    if (c->r[9] == 0) { f_08868208(c); frame_out_tails472(c); return; }
    ARG(2) &= ARG(3);
    c->r[9] = c->r[8] & 0x2000;
    ARG(2) &= 0xFFFF;
    if (c->r[9] != 0) {
        if (ARG(2) == 0) { f_08868208(c); frame_out_tails472(c); return; }
        ARG(2) = c->r[8] & 0x400;
    } else {
        if (ARG(2) == 0) { f_088681F8(c); frame_out_tails472(c); return; }
        ARG(2) = *H(ARG(1) + 752) & 0x3FF;
        int exact = ARG(3) == ARG(2);
        ARG(2) = c->r[8] & 0x400;
        if (!exact) { f_088681F8(c); frame_out_tails472(c); return; }
    }
    int plain = ARG(2) == 0;
    ARG(2) = ARG(0);
    if (plain) {
        ARG(0) = ARG(1);
        ARG(1) = ARG(2); f_08868184(c);
    } else {
        f_08868214(c);
    }
    frame_out_tails472(c);
}


void f_08868100(Cpu *c);
void f_088681F8(Cpu *c);
void f_08868208(Cpu *c);
void f_0886892C(Cpu *c);

static void tail_s0_s1(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (player, menu): the menu's +4 wait run down (0x088681F8 at its end); with no pad direction (+362 &
 * 15) 0x08868208; otherwise 0x0886892C (player, direction, the next or last (+3 at 1) of the four halves
 * of 0x08A1B674 by +1) and, when it takes, +0 on and 0x08868100, else 0x08868208. */
SFA_FUNC(08868E74, menu_wait_or_move) {
    c->r[29] -= 0x20;
    c->r[6] = *B(c->r[5] + 4);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    ARG(0) = c->r[6] - 1;
    *B(c->r[5] + 4) = (uint8_t)ARG(0);
    ARG(0) &= 0xFF;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = c->r[5];
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; f_088681F8(c);
        tail_s0_s1(c);
        return;
    }
    c->r[6] = *H(c->r[17] + 362) & 0xF;
    ARG(0) = c->r[6];
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; f_08868208(c);
        tail_s0_s1(c);
        return;
    }
    c->r[7] = *B(c->r[16] + 3);
    c->r[8] = 1;
    c->r[5] = *B(c->r[16] + 1);
    c->r[5] = (c->r[7] == c->r[8] ? c->r[5] + 1 : c->r[5] - 1) & 3;
    c->r[5] += c->r[5];
    ARG(0) = *H(c->r[5] + 0x08A1B674u);
    c->r[5] = c->r[6];
    c->r[6] = ARG(0);
    ARG(0) = c->r[17]; f_0886892C(c);
    if (c->r[2] != 0) {
        c->r[5] = *B(c->r[16]) + 1;
        *B(c->r[16]) = (uint8_t)c->r[5];
        ARG(0) = c->r[17]; c->r[5] = c->r[16];
        f_08868100(c);
    } else {
        ARG(0) = c->r[16]; f_08868208(c);
    }
    tail_s0_s1(c);
}



void f_08868100(Cpu *c);
void f_088681F8(Cpu *c);
void f_08868208(Cpu *c);
void f_0886892C(Cpu *c);

/* (player, menu): the same as 0x08868E74 (batch 473) with a +2 count of moves: the menu's +4 wait run
 * down (0x088681F8 at its end); with no pad direction 0x08868208; otherwise 0x0886892C with the next or
 * last cursor (+1, by +3) of 0x08A1B674 and, when it takes, +2 counted down (its end moving +0 on), the
 * cursor stored and 0x08868100, else 0x08868208 (s0..s2 and ra kept at +16). */
SFA_FUNC(08868D28, menu_wait_or_move_b) {
    c->r[29] -= 0x20;
    c->r[6] = *B(c->r[5] + 4);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    ARG(0) = c->r[6] - 1;
    *B(c->r[5] + 4) = (uint8_t)ARG(0);
    ARG(0) &= 0xFF;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[16] = c->r[5];
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; f_088681F8(c);
    } else {
        c->r[5] = *H(c->r[17] + 362) & 0xF;
        ARG(0) = c->r[5];
        if (ARG(0) == 0) {
            ARG(0) = c->r[16]; f_08868208(c);
        } else {
            c->r[6] = *B(c->r[16] + 3);
            c->r[7] = 1;
            c->r[18] = *B(c->r[16] + 1);
            c->r[18] = (c->r[6] == c->r[7] ? c->r[18] + 1 : c->r[18] - 1) & 3;
            c->r[6] = c->r[18] + c->r[18];
            ARG(0) = *H(c->r[6] + 0x08A1B674u);
            c->r[6] = ARG(0);
            ARG(0) = c->r[17]; f_0886892C(c);
            if (c->r[2] == 0) {
                ARG(0) = c->r[16]; f_08868208(c);
            } else {
                ARG(0) = (*B(c->r[16] + 2) - 1);
                *B(c->r[16] + 2) = (uint8_t)ARG(0);
                if ((ARG(0) & 0xFF) == 0) *B(c->r[16]) = (uint8_t)(*B(c->r[16]) + 1);
                *B(c->r[16] + 1) = (uint8_t)c->r[18];
                ARG(0) = c->r[17]; c->r[5] = c->r[16];
                f_08868100(c);
            }
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}



void f_08869C88(Cpu *c);
void f_08869E20(Cpu *c);
void f_08869FC4(Cpu *c);

/* (fighter): 0x08869C88 set goes on to 0x08869FC4; else 1 when 0x08869E20 is set, 0 otherwise. */
SFA_FUNC(08869F90, check_9c88_9e20) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08869C88(c);
    ARG(0) = c->r[16];
    if (c->r[2] != 0) { f_08869FC4(c); return; }
    c->r[16] = 0;
    f_08869E20(c);
    if (c->r[2] != 0) c->r[16] = 1;
    c->r[2] = c->r[16];
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08869BE0(Cpu *c);
void f_08869C34(Cpu *c);

/* (fighter): 1 when 0x08869BE0 or 0x08869C34 is set, else 0. */
SFA_FUNC(08869F34, either_9be0_9c34) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08869BE0(c);
    ARG(0) = c->r[16];
    if (c->r[2] != 0) c->r[2] = 1;
    else {
        c->r[16] = 0;
        f_08869C34(c);
        if (c->r[2] != 0) c->r[16] = 1;
        c->r[2] = c->r[16];
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08867C84(Cpu *c);
void f_0886A144(Cpu *c);

/* (fighter): 1 when 0x08867C84 (fighter, 0x81) or 0x0886A144 is set, else whether all of +752's
 * punch bits (0x70) are held. */
SFA_FUNC(08869D18, check_7c84_a144_70) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *H(c->r[16] + 752);
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0x81; f_08867C84(c);
    if (c->r[2] != 0) c->r[2] = 1;
    else {
        ARG(0) = c->r[16]; f_0886A144(c);
        int set = c->r[2] != 0;
        ARG(0) = c->r[17] & 0x70;
        if (set) c->r[2] = 1;
        else { c->r[2] = ARG(0) ^ 0x70; c->r[2] = c->r[2] < 1u; }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_08867C84(Cpu *c);
void f_08868208(Cpu *c);
void f_08869734(Cpu *c);

/* (fighter, counter, keys, arg): when the held buttons (+764's 0x3F0) cover the keys, or
 * 0x08867C84 (fighter, arg) is set, the counter's +2 goes up and 0x08868208 (counter); else
 * 0x08869734 (fighter, counter). */
SFA_FUNC(088696A0, keys_or_7c84) {
    c->r[29] -= 0x20;
    c->r[8] = *H(ARG(0) + 764);
    c->r[6] = *H(c->r[6]);
    c->r[8] &= 0x3F0;
    c->r[8] &= c->r[6];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    c->r[8] &= 0xFFFF;
    c->r[16] = c->r[5];
    *W(c->r[29] + 24) = c->r[31];
    int held = c->r[8] == c->r[6];
    ARG(0) = c->r[7];
    if (held) c->r[5] = c->r[16] + 2;
    else {
        c->r[5] = ARG(0);
        ARG(0) = c->r[17]; f_08867C84(c);
        int got = c->r[2] != 0;
        c->r[5] = c->r[16] + 2;
        if (!got) {
            ARG(0) = c->r[17];
            c->r[5] = c->r[16]; f_08869734(c);
            goto done;
        }
    }
    c->r[6] = *H(c->r[5]) + 1;
    ARG(0) = c->r[16];
    *H(c->r[5]) = (uint16_t)c->r[6];
    f_08868208(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



/* (f): a fighter's newly pressed buttons, one bit each (0x10..0x200, 0x4000, 0x8000 -> bits 0..7):
 * in TRAINING (0x08E75982 2) its own +362 less +364, else its pad's (+775: 0..2) presses at
 * 0x08E75BAC / 0x08E75BD8 / 0x08E75C04; none for no pad. playercfg.c adds L2 / R2. */
SFA_FUNC_WRAPPED(08867794, fighter_new_presses, playercfg_new_presses) {
    uint32_t f = ARG(0);
    ARG(2) = (uint32_t)S8(0x08E75982u);
    ARG(1) = 2;
    c->r[2] = 0;
    if (ARG(2) == ARG(1)) {
        ARG(1) = *H(f + 364);
        ARG(0) = *H(f + 362);
        ARG(1) = ~ARG(1);
        ARG(0) = (ARG(0) & ARG(1)) & 0xFFFF;
        ARG(1) = ARG(0) & 0x10;
    } else {
        ARG(0) = (uint32_t)S8(f + 775);
        if ((int32_t)ARG(0) > 0) {
            int one = (int32_t)ARG(0) < 2;
            ARG(0) = (int32_t)ARG(0) < 3;
            if (one) ARG(0) = *W(0x08E75BD8u) & 0xFFFF;
            else if (ARG(0) != 0) ARG(0) = *W(0x08E75C04u) & 0xFFFF;
            else { ARG(1) = ARG(0) & 0x10; goto bits; }
            ARG(1) = ARG(0) & 0x10;
        } else if ((int32_t)ARG(0) < 0) {
            ARG(1) = ARG(0) & 0x10;
        } else {
            ARG(0) = *W(0x08E75BACu) & 0xFFFF;
            ARG(1) = ARG(0) & 0x10;
        }
    }
bits:
    /* one bit each, a1 the last button tested as the original leaves it */
    if (ARG(1) != 0) c->r[2] = 1;
    {
        static const uint32_t pad[6] = { 0x20, 0x40, 0x80, 0x100, 0x200, 0x4000 };
        for (int i = 0; i < 6; i++) {
            ARG(1) = ARG(0) & pad[i];
            if (ARG(1) != 0) c->r[2] = (c->r[2] | (2u << i)) & 0xFF;
        }
    }
    ARG(0) &= 0x8000;
    if (ARG(0) != 0) c->r[2] = (c->r[2] | 0x80) & 0xFF;
}


void f_08881F70(Cpu *c);

/* (fighter, k): a step of its walk: the step's move from the table by +119 and k (0x08A18D04), read at
   the count +584 from 0x08A18C8C (0x08A18EC4 with +588); a negative entry ends it (the answer 1).
   Otherwise the count moves on, +541 = 1, and x (+18) moves by it (backwards unless +134, doubled when
   +112 is negative); the answer 0. On odd counts, unless +238 or +73, a kind-15 object is made beside it. */
SFA_FUNC(08863E1C, fighter_walk_step) {
    gaddr f = ARG(0);
    uint32_t k = ARG(1);
    gaddr s[3] = { c->r[16], c->r[17], c->r[18] };
    c->r[29] -= 0x20;
    c->r[16] = f; c->r[17] = 1; c->r[18] = k;
    int32_t n = S16(f + 584);
    *B(f + 541) = 0;
    if ((n & 1) && S8(f + 238) == 0 && S8(f + 73) == 0) {
        c->r[4] = f;
        f_08881F70(c);
        n = S16(f + 584);
    }
    int32_t idx = S8(0x08A18D04u + (uint32_t)*B(f + 119) * 2 + k);
    c->r[18] = (uint32_t)idx << 2;
    gaddr tab = S8(f + 588) == 0 ? 0x08A18C8Cu : 0x08A18EC4u;
    int32_t v = S8(*W(tab + (uint32_t)(idx * 4)) + (uint32_t)n);
    if (v < 0) {
        RETURN(1);
    } else {
        *H(f + 584) = (uint16_t)(n + 1);
        *B(f + 541) = 1;
        int16_t move = S8(f + 134) == 0 ? (int16_t)-v : (int16_t)v;
        if (S16(f + 112) < 0) move = (int16_t)(move * 2);
        *H(f + 18) = (uint16_t)(S16(f + 18) + move);
        RETURN(0);
    }
    c->r[29] += 0x20;
    c->r[16] = s[0]; c->r[17] = s[1]; c->r[18] = s[2];
}


/* (object): +7 cleared, then 0 or 1 back. */
SFA_FUNC(08868208, clear_7_answer_0) { *B(ARG(0) + 7) = 0; RETURN(0); }

SFA_FUNC(08868214, clear_7_answer_1) { *B(ARG(0) + 7) = 0; RETURN(1); }

/* (object): +0 and +7 cleared, 0 back. */
SFA_FUNC(088681F8, clear_0_7) { gaddr o = ARG(0); *B(o) = 0; *B(o + 7) = 0; RETURN(0); }


#include "../object/step.h"

/* (fighter): pressed or released (+760 | +762): light kick with heavy punch, or light punch with heavy
   kick / medium kick with heavy punch, or medium punch with heavy kick. */
SFA_FUNC(08869FEC, pressed_or_released_lk_hp_or_lp_hk) {
    gaddr f = ARG(0);
    uint32_t k = (*H(f + 760) | *H(f + 762)) & 0xFFFF;
    RETURN(((k & 0x80) && (k & 0x40)) || ((k & 0x10) && (k & 0x200)));
}

SFA_FUNC(0886A048, pressed_or_released_mk_hp_or_mp_hk) {
    gaddr f = ARG(0);
    uint32_t k = (*H(f + 760) | *H(f + 762)) & 0xFFFF;
    RETURN(((k & 0x100) && (k & 0x40)) || ((k & 0x20) && (k & 0x200)));
}

