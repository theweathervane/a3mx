/* Starting a special or super move from its command.
 *
 * Every character's list of moves ends in small functions of one shape: is the move's command entered
 * (fighter/commands.c), is there some reason it cannot come out now, may the fighter start a move at
 * all, and if so: prepare, set the special's number, face the opponent and start it. Each answers 1
 * when the move started and 0 when it did not. Most are one row of a table below; the ones with a rule
 * of their own follow.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../guest_mem.h"

/* what a move needs before it may start */
void f_0886BF84(Cpu *c);   /* (fighter): 1 when a special may start on the ground */
void f_0886C2B4(Cpu *c);   /* (fighter): the same in the air */
void f_0886C6EC(Cpu *c);   /* (fighter): 1 when a super may start (the gauge) */
void f_088D32C8(Cpu *c);   /* (fighter): a further condition two supers have */
void f_088D30A0(Cpu *c);   /* (fighter) */
/* getting ready, and the start itself */
void f_088D3488(Cpu *c);   /* (fighter): prepares a special */
void f_088D3278(Cpu *c);   /* (fighter): prepares a super */
void f_089B5104(Cpu *c);   /* (fighter) */
void f_0886DB94(Cpu *c);   /* (fighter, command): starts with the punch's strength */
void f_0886DBE8(Cpu *c);   /* (fighter, command): starts with the kick's strength */
void f_0886D2EC(Cpu *c);   /* (fighter, command): starts a super */
void f_0886D3E0(Cpu *c);   /* (fighter): starts a super, another way */
void f_088D35B8(Cpu *c);   /* (fighter, side) */
/* the command checks (fighter/commands.c) */
void f_08867708(Cpu *c); void f_08868220(Cpu *c); void f_08868A34(Cpu *c);
void f_08869C88(Cpu *c); void f_08869E20(Cpu *c);
void f_088D2F18(Cpu *c); void f_088D2F34(Cpu *c); void f_088D2F50(Cpu *c); void f_088D2F6C(Cpu *c);
void f_088D2F88(Cpu *c); void f_088D2FA4(Cpu *c); void f_088D2FC0(Cpu *c); void f_088D2FDC(Cpu *c);
void f_088D2FF8(Cpu *c); void f_088D3014(Cpu *c); void f_088D3030(Cpu *c); void f_088D304C(Cpu *c);
void f_088D3068(Cpu *c); void f_088D3084(Cpu *c);

#define F_STATE        4       /* four bytes: 1 / 0 / 7 for a special, 1 / 0 / 8 for a super */
#define F_FACING       11
#define F_Y            22      /* s16 */
#define F_AIRBORNE     73
#define F_FOLLOW_UP    78
#define F_112          112     /* s16 */
#define F_FLOOR        132     /* s16 */
#define F_193          193
#define F_STRENGTH     194
#define F_SPECIAL_FLAG 235
#define F_SPECIAL      236     /* the number of the special being done */
#define F_238          238
#define F_251          251
#define F_CHARACTER    338
#define F_CHOICE       386     /* s8 */
#define F_SHOTS_OUT    536     /* how many of its projectiles are out */
#define F_542          542
#define F_552          552
#define F_627          627
#define F_TOWARDS      697     /* the facing that looks at the opponent */
#define F_PRESSED      760     /* u16 */
#define F_RELEASED     762     /* u16 */
#define F_820          820     /* word */
#define F_828          828     /* word */
#define F_833          833
#define F_895          895
#define BTN_MP         0x20
#define BTN_HP         0x40
#define ROUND_STATE    0x092E1228u   /* s16; 0x1C lets the two moves below become special 0xF */

/* ---- the common shape --------------------------------------------------------------------- */

/* a reason for the move not to come out, from one of the fighter's bytes */
enum { ALWAYS, NOT_BELOW_ZERO, NOT_WHEN_SET, NOT_ABOVE_ZERO, NOT_WHEN_CLEAR };

typedef struct {
    uint16_t  command;         /* where the command is, from the fighter */
    GuestFunc entered;         /* its check */
    uint16_t  test_at;         /* the byte tested */
    uint8_t   test;
    GuestFunc may_start, prepare;
    uint8_t   special;
    GuestFunc start;
    uint8_t   keep_facing;     /* an air special does not turn */
} CommandSpecial;

static void face_opponent(gaddr fighter) { *B(fighter + F_FACING) = *B(fighter + F_TOWARDS); }

static int in_special_state(gaddr fighter, int step) {
    return *B(fighter + F_STATE) == 1 && *B(fighter + F_STATE + 1) == 0 && *B(fighter + F_STATE + 2) == 7
        && *B(fighter + F_STATE + 3) == step;
}

static void enter_state(gaddr fighter, int kind) {
    *B(fighter + F_STATE) = 1; *B(fighter + F_STATE + 1) = 0;
    *B(fighter + F_STATE + 2) = (uint8_t)kind; *B(fighter + F_STATE + 3) = 0;
}

static uint32_t command_special(Cpu *c, gaddr fighter, const CommandSpecial *k) {
    gaddr command = fighter + k->command;
    if (CALL2(k->entered, fighter, command) != 1) return 0;
    if (k->test != ALWAYS) {
        int value = k->test_at == F_SHOTS_OUT ? *B(fighter + k->test_at) : S8(fighter + k->test_at);
        if (k->test == NOT_BELOW_ZERO && value < 0) return 0;
        if (k->test == NOT_WHEN_SET && value != 0) return 0;
        if (k->test == NOT_ABOVE_ZERO && value > 0) return 0;
        if (k->test == NOT_WHEN_CLEAR && value == 0) return 0;
    }
    if (CALL1(k->may_start, fighter) != 1) return 0;
    CALL1(k->prepare, fighter);
    *B(fighter + F_SPECIAL) = k->special;
    if (!k->keep_facing) face_opponent(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    CALL2(k->start, fighter, command);
    return 1;
}

#define SPECIAL  f_0886BF84, f_088D3488   /* a ground special's condition and preparation */
#define SUPER    f_0886C6EC, f_088D3278   /* a super's */

/* Each is: SFA_FUNC(address, name) { one CommandSpecial row; }  (written out: the build finds
   decompiled functions by their SFA_FUNC lines) */
SFA_FUNC(089B53A0, cmd_special_53a0) {
    static const CommandSpecial k = { 0x350, f_088D2FF8, 0, ALWAYS, SPECIAL, 0, f_0886DB94, 0 };
    RETURN(command_special(c, ARG(0), &k));
}
SFA_FUNC(089C0E68, cmd_special_0e68) {
    static const CommandSpecial k = { 0x358, f_088D2FA4, 0, ALWAYS, SPECIAL, 1, f_0886DB94, 0 };
    RETURN(command_special(c, ARG(0), &k));
}
SFA_FUNC(089B563C, cmd_special_563c) {
    static const CommandSpecial k = { 0x360, f_088D2F6C, 0, ALWAYS, SPECIAL, 2, f_0886DBE8, 0 };
    RETURN(command_special(c, ARG(0), &k));
}
SFA_FUNC(089C0D20, cmd_special_0d20) {
    static const CommandSpecial k = { 0x370, f_088D3068, 0, ALWAYS, SPECIAL, 4, f_0886DBE8, 0 };
    RETURN(command_special(c, ARG(0), &k));
}
SFA_FUNC(089C7220, cmd_special_7220) {
    static const CommandSpecial k = { 0x370, f_088D3014, 0, ALWAYS, SPECIAL, 4, f_0886DBE8, 0 };
    RETURN(command_special(c, ARG(0), &k));
}
SFA_FUNC(089C72C0, cmd_special_72c0) {
    static const CommandSpecial k = { 0x3A0, f_088D2F34, 0, ALWAYS, SPECIAL, 10, f_0886DBE8, 0 };
    RETURN(command_special(c, ARG(0), &k));
}
/* not while a projectile is out */
SFA_FUNC(089B5594, cmd_special_5594) {
    static const CommandSpecial k = { 0x358, f_088D2FDC, F_SHOTS_OUT, NOT_WHEN_SET, SPECIAL, 1, f_0886DBE8, 0 };
    RETURN(command_special(c, ARG(0), &k));
}
SFA_FUNC(089B9734, cmd_special_9734) {
    static const CommandSpecial k = { 0x350, f_088D2FA4, F_SHOTS_OUT, NOT_WHEN_SET, SPECIAL, 0, f_0886DB94, 0 };
    RETURN(command_special(c, ARG(0), &k));
}
/* by the fighter's choice */
SFA_FUNC(089C0DC0, cmd_special_0dc0) {
    static const CommandSpecial k = { 0x350, f_088D2F18, F_CHOICE, NOT_BELOW_ZERO, SPECIAL, 0, f_0886DB94, 0 };
    RETURN(command_special(c, ARG(0), &k));
}
SFA_FUNC(089B543C, cmd_special_543c) {
    static const CommandSpecial k = { 0x368, f_088D2F18, F_CHOICE, NOT_BELOW_ZERO, SPECIAL, 3, f_0886DB94, 0 };
    RETURN(command_special(c, ARG(0), &k));
}
SFA_FUNC(089B54E8, cmd_special_54e8) {
    static const CommandSpecial k = { 0x370, f_088D2FA4, F_CHOICE, NOT_BELOW_ZERO, SPECIAL, 4, f_0886DB94, 0 };
    RETURN(command_special(c, ARG(0), &k));
}
SFA_FUNC(089C0F04, cmd_special_0f04) {
    static const CommandSpecial k = { 0x360, f_088D3014, F_CHOICE, NOT_WHEN_CLEAR, SPECIAL, 2, f_0886DBE8, 0 };
    RETURN(command_special(c, ARG(0), &k));
}
SFA_FUNC(089B93A8, cmd_special_93a8) {
    static const CommandSpecial k = { 0x378, f_088D2F50, F_CHOICE, NOT_ABOVE_ZERO, SUPER, 5, f_0886D2EC, 0 };
    RETURN(command_special(c, ARG(0), &k));
}
SFA_FUNC(089B9454, cmd_special_9454) {
    static const CommandSpecial k = { 0x388, f_088D2F88, F_CHOICE, NOT_WHEN_SET, SUPER, 7, f_0886D3E0, 0 };
    RETURN(command_special(c, ARG(0), &k));
}
SFA_FUNC(089C0AA8, cmd_special_0aa8) {
    static const CommandSpecial k = { 0x378, f_088D2F50, F_CHOICE, NOT_WHEN_SET, SUPER, 5, f_0886D2EC, 0 };
    RETURN(command_special(c, ARG(0), &k));
}
SFA_FUNC(089C7594, cmd_special_7594) {
    static const CommandSpecial k = { 0x390, f_088D304C, F_CHOICE, NOT_WHEN_SET, SUPER, 8, f_0886D3E0, 0 };
    RETURN(command_special(c, ARG(0), &k));
}
/* in the air only */
SFA_FUNC(089B97DC, cmd_special_97dc) {
    static const CommandSpecial k = { 0x360, f_088D2FC0, F_AIRBORNE, NOT_WHEN_CLEAR, f_0886C2B4, f_088D3488, 2, f_0886DB94, 1 };
    RETURN(command_special(c, ARG(0), &k));
}

/* ---- command checks these moves use ------------------------------------------------------- */

/* (fighter, command): command 0x27, with the checkers at 0x08A1BD4C. */
SFA_FUNC(088D34D8, command_27) { RETURN(CALL3(f_08868A34, ARG(0), ARG(1), 0x27)); }

/* (fighter, a1): all three kicks at once, pressed or released. */
SFA_FUNC(088D3084, held_kicks_both) { RETURN(CALL2(f_08869E20, ARG(0), ARG(1))); }

/* (fighter): notes (+828) that command 0x20 of the list at +952 came in. Answers the check. */
SFA_FUNC(089C0980, command_20_flag) {
    gaddr fighter = ARG(0);
    uint32_t entered = CALL3(f_08868220, fighter, fighter + 0x3B8, 0x20);
    if (entered != 0) *W(fighter + F_828) = 1;
    RETURN(entered);
}

/* (fighter): all three punches, or with +627 set all three kicks; character 0x11 has them the other
   way round. The PSP code leaves the answer in a0 as well, except for that character. */
SFA_FUNC(0894CB54, held_by_627) {
    gaddr fighter = ARG(0);
    int flag = S8(fighter + F_627);
    int swapped = S8(fighter + F_CHARACTER) == 0x11;
    uint32_t held = CALL2((flag != 0) == swapped ? f_08869C88 : f_08869E20, fighter, (uint32_t)flag);
    if (!swapped) ARG(0) = held;
    RETURN(held);
}

/* ---- moves with a rule of their own ------------------------------------------------------- */

/* (fighter, a1): all three kicks, with +112 above zero: special 4, without a start function. */
SFA_FUNC(089B9AC4, held_special_4) {
    gaddr fighter = ARG(0);
    if (CALL2(f_088D3084, fighter, ARG(1)) != 1 || S16(fighter + F_112) <= 0) { RETURN(0); return; }
    if (CALL1(f_0886BF84, fighter) != 1) { RETURN(0); return; }
    CALL1(f_088D3488, fighter);
    *B(fighter + F_SPECIAL) = 4;
    face_opponent(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    RETURN(1);
}

/* (fighter, a1): all three kicks, with a choice made (and +542 clear unless +251 is set): special 0xE,
   without a start function. */
SFA_FUNC(089C785C, held_special_e) {
    gaddr fighter = ARG(0);
    if (CALL2(f_088D3084, fighter, ARG(1)) != 1 || S8(fighter + F_CHOICE) == 0) { RETURN(0); return; }
    if (CALL1(f_0886BF84, fighter) == 0) { RETURN(0); return; }
    if (S8(fighter + F_251) == 0 && S8(fighter + F_542) != 0) { RETURN(0); return; }
    CALL1(f_088D3488, fighter);
    *B(fighter + F_SPECIAL) = 0xE;
    face_opponent(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 0;
    RETURN(1);
}

/* (fighter): command 1 of the list at +888 starts the move over: the list is put back from its copy at
   +904 and the start is given three of the copy's bytes. Answers the check, or the start. */
SFA_FUNC(089A03AC, command1_restart) {
    gaddr fighter = ARG(0), list = fighter + 0x378, copy = fighter + 0x388;
    *B(fighter + F_895) = 1;
    uint32_t entered = CALL3(f_08867708, fighter, list, 1);
    if (entered == 0) { RETURN(entered); return; }
    *B(fighter + 0x338) = 0xFF;
    for (int i = 0; i < 8; i++) *B(list + i) = *B(copy + i);
    *B(fighter + F_895) = 1;
    RETURN(CALL4(f_0886DB94, fighter, *B(copy + 6), *B(copy + 4), *B(copy + 5)));
}

/* (fighter): command 3 at +864: special 2, its two flags cleared. */
SFA_FUNC(089C76FC, cmd_special_76fc) {
    gaddr fighter = ARG(0), command = fighter + 0x360;
    if (CALL2(f_088D2FF8, fighter, command) != 1 || CALL1(f_0886BF84, fighter) != 1) { RETURN(0); return; }
    CALL1(f_088D3488, fighter);
    *B(fighter + F_SPECIAL) = 2;
    face_opponent(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 0;
    *B(fighter + F_193) = 0;
    CALL2(f_0886DB94, fighter, command);
    RETURN(1);
}

/* A super with 0x089B5104 before its preparation; `choice_below` also lets a choice below zero do it. */
static uint32_t command_super(Cpu *c, gaddr fighter, uint32_t at, GuestFunc entered, int choice_below, int super) {
    gaddr command = fighter + at;
    if (CALL2(entered, fighter, command) != 1) return 0;
    int choice = S8(fighter + F_CHOICE);
    if (choice_below ? choice > 0 : choice != 0) return 0;
    if (CALL1(f_0886C6EC, fighter) != 1) return 0;
    CALL1(f_089B5104, fighter);
    CALL1(f_088D3278, fighter);
    *B(fighter + F_SPECIAL) = (uint8_t)super;
    face_opponent(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    CALL2(f_0886D2EC, fighter, command);
    return 1;
}
SFA_FUNC(089B5238, cmd_super_6) { RETURN(command_super(c, ARG(0), 0x380, f_088D2F50, 0, 6)); }
SFA_FUNC(089B52EC, cmd_super_5) { RETURN(command_super(c, ARG(0), 0x378, f_088D3030, 1, 5)); }

/* (fighter): command 3 at +936, in the air with +238 set: special 3, without turning. */
SFA_FUNC(089B9A10, cmd_air_special_3) {
    gaddr fighter = ARG(0), command = fighter + 0x3A8;
    if (CALL2(f_088D2FF8, fighter, command) != 1) { RETURN(0); return; }
    if (S8(fighter + F_AIRBORNE) == 0 || S8(fighter + F_238) == 0) { RETURN(0); return; }
    if (CALL1(f_0886C2B4, fighter) != 1) { RETURN(0); return; }
    CALL1(f_088D3488, fighter);
    *B(fighter + F_SPECIAL) = 3;
    *B(fighter + F_SPECIAL_FLAG) = 1;
    *B(fighter + F_193) = 0;
    CALL2(f_0886DB94, fighter, command);
    RETURN(1);
}

/* (fighter): command 0x1A at +896, no choice above zero: super 6 at strength 2, started with the side
   it faces. */
SFA_FUNC(089C0B54, cmd_super_6_35b8) {
    gaddr fighter = ARG(0);
    if (CALL2(f_088D3030, fighter, fighter + 0x380) != 1 || S8(fighter + F_CHOICE) > 0) { RETURN(0); return; }
    if (CALL1(f_088D32C8, fighter) != 1 || CALL1(f_0886C6EC, fighter) != 1) { RETURN(0); return; }
    CALL1(f_088D3278, fighter);
    *B(fighter + F_SPECIAL) = 6;
    face_opponent(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    *B(fighter + F_STRENGTH) = 2;
    *B(fighter + F_552) = 2;
    CALL2(f_088D35B8, fighter, (uint32_t)S8(fighter + F_TOWARDS));
    RETURN(1);
}

/* (fighter): command 3 at +872: special 3, with +820 set only if 0x088D30A0 says so. */
SFA_FUNC(089C0FB0, cmd_special_820) {
    gaddr fighter = ARG(0), command = fighter + 0x368;
    if (CALL2(f_088D2FF8, fighter, command) != 1 || CALL1(f_0886BF84, fighter) != 1) { RETURN(0); return; }
    CALL1(f_088D3488, fighter);
    *B(fighter + F_SPECIAL) = 3;
    face_opponent(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    *W(fighter + F_820) = 1;
    if (CALL1(f_088D30A0, fighter) == 0) *W(fighter + F_820) = 0;
    CALL2(f_0886DB94, fighter, command);
    RETURN(1);
}

/* All three kicks at the right moment of the round turn the two moves below into special 0xF. */
static int becomes_special_f(Cpu *c, gaddr fighter, uint32_t a1) {
    return CALL2(f_08869E20, fighter, a1) != 0 && S16(ROUND_STATE) == 0x1C;
}

/* (fighter): unless the choice is 1, with the gauge: super 9, or special 0xF (see above). */
SFA_FUNC(08983FFC, super_9_or_f) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CHOICE) == 1 || CALL1(f_0886C6EC, fighter) == 0) { RETURN(0); return; }
    *B(fighter + F_833) = 0;
    *B(fighter + F_SPECIAL) = 9;
    enter_state(fighter, 8);
    face_opponent(fighter);
    if (becomes_special_f(c, fighter, (uint32_t)S8(fighter + F_TOWARDS))) {
        *B(fighter + F_SPECIAL) = 0xF;
        *B(fighter + F_833) = 0xFF;
    }
    CALL1(f_0886D3E0, fighter);
    RETURN(1);
}

/* (fighter): when a special may start: special 3, or special 0xF at strength 2 (see above), which has
   no start function. */
SFA_FUNC(08984194, special_3_or_f) {
    gaddr fighter = ARG(0);
    if (CALL1(f_0886BF84, fighter) == 0) { RETURN(0); return; }
    enter_state(fighter, 7);
    face_opponent(fighter);
    *B(fighter + F_833) = 0;
    if (becomes_special_f(c, fighter, 0)) {
        *B(fighter + F_SPECIAL) = 0xF;
        *B(fighter + F_STRENGTH) = 2;
    } else {
        *B(fighter + F_SPECIAL) = 3;
        CALL1(f_0886DBE8, fighter);
    }
    RETURN(1);
}

/* (fighter): command 1 at +848, with none of its projectiles out (one allowed with +251): special 0. */
SFA_FUNC(089C7640, cmd_special_shots) {
    gaddr fighter = ARG(0), command = fighter + 0x350;
    if (CALL2(f_088D2FA4, fighter, command) != 1) { RETURN(0); return; }
    uint32_t out = *B(fighter + F_SHOTS_OUT);
    if (S8(fighter + F_251) != 0 ? out >= 2 : out != 0) { RETURN(0); return; }
    if (CALL1(f_0886BF84, fighter) != 1) { RETURN(0); return; }
    CALL1(f_088D3488, fighter);
    *B(fighter + F_SPECIAL) = 0;
    face_opponent(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    CALL2(f_0886DB94, fighter, command);
    RETURN(1);
}

/* (fighter): command 0x1C of the list at +896, no choice made and no projectile out: super 6. */
SFA_FUNC(089C77A0, cmd_super_6_1c) {
    gaddr fighter = ARG(0), command = fighter + 0x380;
    if (CALL3(f_08867708, fighter, command, 0x1C) == 0) { RETURN(0); return; }
    if (S8(fighter + F_CHOICE) != 0 || *B(fighter + F_SHOTS_OUT) != 0) { RETURN(0); return; }
    if (CALL1(f_0886C6EC, fighter) != 1) { RETURN(0); return; }
    CALL1(f_088D3278, fighter);
    *B(fighter + F_SPECIAL) = 6;
    face_opponent(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    CALL2(f_0886D2EC, fighter, command);
    RETURN(1);
}

/* (fighter): command 1 at +904: in the air, 64 or more above the floor, special 7; on the ground
   special 3. */
SFA_FUNC(089C7360, cmd_special_air_or_ground) {
    gaddr fighter = ARG(0), command = fighter + 0x388;
    if (CALL2(f_088D2FDC, fighter, command) != 1) { RETURN(0); return; }
    if (S8(fighter + F_AIRBORNE) != 0) {
        if (S16(fighter + F_Y) < S16(fighter + F_FLOOR) + 0x40) { RETURN(0); return; }
        if (CALL1(f_0886C2B4, fighter) != 1) { RETURN(0); return; }
        CALL1(f_088D3488, fighter);
        *B(fighter + F_SPECIAL) = 7;
        *B(fighter + F_SPECIAL_FLAG) = 1;
    } else {
        if (CALL1(f_0886BF84, fighter) != 1) { RETURN(0); return; }
        CALL1(f_088D3488, fighter);
        *B(fighter + F_SPECIAL) = 3;
        face_opponent(fighter);
        *B(fighter + F_SPECIAL_FLAG) = 0;
        *B(fighter + F_193) = 1;
    }
    CALL2(f_0886DBE8, fighter, command);
    RETURN(1);
}

/* (fighter): command 2 at +856: special 1. Straight after special 0xA it follows on, with no
   condition and without turning. */
SFA_FUNC(089B9614, cmd_special_chain_1) {
    gaddr fighter = ARG(0), command = fighter + 0x358;
    if (CALL2(f_088D3014, fighter, command) != 1) { RETURN(0); return; }
    if (in_special_state(fighter, 1) && S8(fighter + F_SPECIAL) == 0xA) {
        CALL1(f_088D3488, fighter);
        *B(fighter + F_SPECIAL) = 1;
        *B(fighter + F_SPECIAL_FLAG) = 1;
        *B(fighter + F_FOLLOW_UP) = 1;
    } else {
        if (CALL1(f_0886BF84, fighter) != 1) { RETURN(0); return; }
        CALL1(f_088D3488, fighter);
        *B(fighter + F_SPECIAL) = 1;
        face_opponent(fighter);
        *B(fighter + F_SPECIAL_FLAG) = 1;
        *B(fighter + F_FOLLOW_UP) = 0;
    }
    CALL2(f_0886DBE8, fighter, command);
    RETURN(1);
}

/* (fighter): command 0x1D of the list at +920, no choice above zero and no projectile out: super 9.
   With a choice below zero its strength is the punch pressed or released (heavy 2, medium 1). */
SFA_FUNC(089C7474, cmd_super_9_1d) {
    gaddr fighter = ARG(0), command = fighter + 0x398;
    if (CALL3(f_08867708, fighter, command, 0x1D) == 0) { RETURN(0); return; }
    if (S8(fighter + F_CHOICE) > 0 || *B(fighter + F_SHOTS_OUT) != 0) { RETURN(0); return; }
    if (CALL1(f_088D32C8, fighter) != 1 || CALL1(f_0886C6EC, fighter) != 1) { RETURN(0); return; }
    CALL1(f_088D3278, fighter);
    *B(fighter + F_SPECIAL) = 9;
    face_opponent(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 0;
    *B(fighter + F_552) = 2;
    CALL2(f_0886D2EC, fighter, command);
    if (S8(fighter + F_CHOICE) < 0) {
        uint32_t punches = *H(fighter + F_PRESSED) | *H(fighter + F_RELEASED);
        *B(fighter + F_STRENGTH) = (punches & BTN_HP) ? 2 : (punches & BTN_MP) ? 1 : 0;
    }
    RETURN(1);
}

/* (fighter): command 4 at +872: special 0xA. Straight after special 1 it follows on (no condition, no
   turning); in the air with +238 set it is special 3 instead when an air special may start. */
SFA_FUNC(089B9880, cmd_special_chain_a) {
    gaddr fighter = ARG(0), command = fighter + 0x368;
    if (CALL2(f_088D2FDC, fighter, command) != 1) { RETURN(0); return; }
    if (in_special_state(fighter, 1) && S8(fighter + F_SPECIAL) == 1) {
        CALL1(f_088D3488, fighter);
        *B(fighter + F_SPECIAL) = 0xA;
        *B(fighter + F_SPECIAL_FLAG) = 0;
        *B(fighter + F_FOLLOW_UP) = 1;
    } else if (S8(fighter + F_238) != 0 && S8(fighter + F_AIRBORNE) != 0 && CALL1(f_0886C2B4, fighter) == 1) {
        CALL1(f_088D3488, fighter);
        *B(fighter + F_SPECIAL) = 3;
        *B(fighter + F_SPECIAL_FLAG) = 1;
        *B(fighter + F_193) = 1;
    } else {
        if (CALL1(f_0886BF84, fighter) != 1) { RETURN(0); return; }
        CALL1(f_088D3488, fighter);
        *B(fighter + F_SPECIAL) = 0xA;
        face_opponent(fighter);
        *B(fighter + F_SPECIAL_FLAG) = 0;
        *B(fighter + F_FOLLOW_UP) = 0;
    }
    CALL2(f_0886DBE8, fighter, command);
    RETURN(1);
}

/* ---- in the air --------------------------------------------------------------------------- */

void f_0886C8F4(Cpu *c);   /* (fighter): the input check of a special (fighter/cancels.c) */

#define F_81           81
#define F_STUN_GAUGE   366           /* s16 */
#define F_564          564
#define F_STICK        764           /* u16 */

/* (fighter): a special started in the air (special 9): with no choice made, 48 or more stun gauge,
   no projectile out, and its input check passing. 1 when it starts. */
SFA_FUNC(088F77C4, air_special_start) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CHOICE) != 0 || S16(fighter + F_STUN_GAUGE) < 48 || *B(fighter + F_SHOTS_OUT) != 0
        || S8(fighter + F_AIRBORNE) == 0) { RETURN(0); return; }
    if (CALL1(f_0886C8F4, fighter) == 0) { RETURN(0); return; }
    *B(fighter + F_81) = (uint8_t)S8(fighter + F_564);
    enter_state(fighter, 8);
    *B(fighter + F_SPECIAL) = 9;
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter;   /* the start reads further argument registers as the input check left them */
    f_0886D2EC(c);
    RETURN(1);
}

/* (fighter): a super started in the air (super 9 at strength 2): command 0x1B of the list at +920,
   in the air, no choice made, not out of a light standing attack, no projectile out, its further
   condition and its input check passing. Its follow-up (+78) comes from the stick held (bit 8: 1,
   bit 9: 2). 1 when it starts. */
SFA_FUNC(089C0C08, air_super_start) {
    gaddr fighter = ARG(0);
    if (CALL2(f_088D304C, fighter, fighter + 0x398) != 1) { RETURN(0); return; }
    if (S8(fighter + F_AIRBORNE) == 0 || S8(fighter + F_CHOICE) != 0) { RETURN(0); return; }
    if (*B(fighter + F_STATE + 2) == 5 && S8(fighter + F_193) == 0 && S8(fighter + F_STRENGTH) == 0) { RETURN(0); return; }
    if (*B(fighter + F_SHOTS_OUT) != 0) { RETURN(0); return; }
    if (CALL1(f_088D32C8, fighter) != 1 || CALL1(f_0886C8F4, fighter) != 1) { RETURN(0); return; }
    CALL1(f_088D3278, fighter);
    *B(fighter + F_SPECIAL) = 9;
    *B(fighter + F_SPECIAL_FLAG) = 1;
    *B(fighter + F_552) = 2;
    *B(fighter + F_STRENGTH) = 2;
    ARG(0) = fighter;
    f_088D35B8(c);
    uint32_t stick = *H(fighter + F_STICK);
    *B(fighter + F_FOLLOW_UP) = 0;
    if (stick & 0x100) *B(fighter + F_FOLLOW_UP) = 1;
    if (stick & 0x200) *B(fighter + F_FOLLOW_UP) = 2;
    RETURN(1);
}

/* ---- specials started without a command (a1, the command, is left as the condition leaves it) --- */

void f_089439DC(Cpu *c);   /* (fighter, 7) */

/* (fighter): whether a ground special may start, the other argument registers left as they are. */
static int special_may_start(Cpu *c) { f_0886BF84(c); return c->r[2] != 0; }

/* The state of a special that starts at once: 1 / 0 / 7 / 0. */
static void special_state(gaddr fighter) {
    *B(fighter + F_STATE) = 1; *B(fighter + F_STATE + 1) = 0;
    *B(fighter + F_STATE + 2) = 7; *B(fighter + F_STATE + 3) = 0;
}

/* (fighter): when a special may start, special 0xA facing the opponent, with the kick's strength;
   1 then, else 0. */
SFA_FUNC(08909EB0, special_a_kick) {
    gaddr fighter = ARG(0);
    if (!special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL) = 0xA;
    face_opponent(fighter);
    ARG(0) = fighter; f_0886DBE8(c);
    RETURN(1);
}

/* (fighter): when a special may start, special 0 facing the opponent, with the punch's strength;
   1 then, else 0. */
SFA_FUNC(089100E8, special_0_punch) {
    gaddr fighter = ARG(0);
    if (!special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL) = 0;
    face_opponent(fighter);
    ARG(0) = fighter; f_0886DB94(c);
    RETURN(1);
}

/* (fighter): when a special may start, 0x089439DC (7) and the punch's strength; 1 then, else 0. */
SFA_FUNC(089435D8, special_39dc_punch) {
    gaddr fighter = ARG(0);
    if (!special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    ARG(0) = fighter; ARG(1) = 7; f_089439DC(c);
    ARG(0) = fighter; f_0886DB94(c);
    RETURN(1);
}

void f_08918D20(Cpu *c);   /* (fighter, shots): its start */

/* (fighter): its start (0x08918D20) when none of its shots is out, or fewer than two with +251 set;
   else 0. */
SFA_FUNC(08918CCC, start_if_shots_few) {
    gaddr fighter = ARG(0);
    uint32_t shots = *B(fighter + F_SHOTS_OUT);
    RETURN(0);
    ARG(1) = shots;
    if (S8(fighter + F_251) == 0 ? shots == 0 : (int32_t)shots < 2) f_08918D20(c);
}

/* (fighter): with the choice at 1 and a special allowed, special 0xC facing the opponent, flagged, with
   the kick's strength; 1 then, else 0. */
SFA_FUNC(08983F74, special_c_choice_1) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CHOICE) != 1 || !special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    face_opponent(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    *B(fighter + F_SPECIAL) = 0xC;
    ARG(0) = fighter; f_0886DBE8(c);
    RETURN(1);
}

/* (fighter): with a choice made (not negative) and a special allowed, special 0 facing the opponent,
   flagged, with the kick's strength; 1 then, else 0. */
SFA_FUNC(089063D0, special_0_kick_flagged) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CHOICE) < 0 || !special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL) = 0;
    *B(fighter + F_SPECIAL_FLAG) = 1;
    face_opponent(fighter);
    ARG(0) = fighter; f_0886DBE8(c);
    RETURN(1);
}

/* (fighter): unless it is already in state 1 / 0 / 5, when a special may start, special 8 facing the
   opponent and 1; otherwise +627 counts up and 0. */
SFA_FUNC(0894984C, special_8_or_count) {
    gaddr fighter = ARG(0);
    int already = *B(fighter + F_STATE) == 1 && *B(fighter + F_STATE + 1) == 0 && *B(fighter + F_STATE + 2) == 5;
    if (!already && special_may_start(c)) {
        special_state(fighter);
        *B(fighter + F_SPECIAL) = 8;
        face_opponent(fighter);
        RETURN(1);
        return;
    }
    *B(fighter + F_627) = (uint8_t)(S8(fighter + F_627) + 1);
    RETURN(0);
}

/* (fighter): with a choice made (not negative), few shots out (none, or fewer than two with +251) and
   a special allowed, special 4 facing the opponent, flagged, with the punch's strength; 1 then, else 0. */
SFA_FUNC(08901D44, special_4_few_shots) {
    gaddr fighter = ARG(0);
    uint32_t shots = *B(fighter + F_SHOTS_OUT);
    int few = S8(fighter + F_251) != 0 ? (int32_t)shots < 2 : shots == 0;
    if (S8(fighter + F_CHOICE) < 0 || !few || !special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL) = 4;
    *B(fighter + F_SPECIAL_FLAG) = 1;
    face_opponent(fighter);
    ARG(0) = fighter; f_0886DB94(c);
    RETURN(1);
}

#define F_GAUGE        366           /* s16: the super gauge */

/* (fighter): with the choice not at 1, a full first level of gauge (144) and a super allowed, super 0xA
   at level 2 facing the opponent; 1 then, else 0. */
SFA_FUNC(0890FDF0, super_a_level_2) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CHOICE) == 1 || S16(fighter + F_GAUGE) < 144) { RETURN(0); return; }
    f_0886C6EC(c);
    if (c->r[2] == 0) { RETURN(0); return; }
    *B(fighter + F_STATE) = 1; *B(fighter + F_STATE + 1) = 0;
    *B(fighter + F_STATE + 2) = 8; *B(fighter + F_STATE + 3) = 0;
    *B(fighter + F_SPECIAL) = 0xA;
    face_opponent(fighter);
    *B(fighter + F_552) = 2; *B(fighter + F_STRENGTH) = 2;
    RETURN(1);
}

void f_0893D900(Cpu *c);   /* (fighter, 7, part) */

#define F_PART_3B8     0x3B8         /* a part of the fighter's own; +4 its state */

/* (fighter): special 0 at once, facing the opponent (also as +78), its part at +0x3B8 off, then
   0x0893D900 (7, the part). */
SFA_FUNC(0893D7C0, special_0_with_part) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STATE) = 1; *B(fighter + F_STATE + 1) = 0;
    face_opponent(fighter);
    *B(fighter + F_STATE + 2) = 7; *B(fighter + F_STATE + 3) = 0; *B(fighter + F_SPECIAL) = 0;
    *B(fighter + F_FOLLOW_UP) = *B(fighter + F_FACING);
    *B(fighter + F_PART_3B8 + 4) = 0;
    ARG(1) = 7; ARG(2) = fighter + F_PART_3B8; f_0893D900(c);
}

/* (fighter, k): when a special may start, special k facing the opponent, flagged, with the kick's
   strength; 1 then, else 0. */
SFA_FUNC(0896C58C, special_k_kick) {
    gaddr fighter = ARG(0);
    uint32_t k = (uint32_t)(int32_t)(int8_t)ARG(1);
    if (!special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    face_opponent(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    *B(fighter + F_SPECIAL) = (uint8_t)k;
    ARG(0) = fighter; f_0886DBE8(c);
    RETURN(1);
}

/* (fighter): with no choice made, a full first level of gauge (144) and a super allowed, super 9 at
   level 2, flagged and facing the opponent; the gauge check's answer then, else 0. */
SFA_FUNC(0899EEC4, super_9_level_2) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CHOICE) != 0 || S16(fighter + F_GAUGE) < 144) { RETURN(0); return; }
    f_0886C6EC(c);
    if (c->r[2] == 0) { RETURN(0); return; }
    *B(fighter + F_STATE) = 1; *B(fighter + F_STATE + 1) = 0;
    *B(fighter + F_STATE + 2) = 8; *B(fighter + F_STATE + 3) = 0;
    *B(fighter + F_SPECIAL) = 9;
    face_opponent(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 1; *B(fighter + F_STRENGTH) = 2; *B(fighter + F_552) = 2;
}

#define F_196          196

/* (fighter): with a choice made (not negative) and a special allowed, special 7 flagged and facing the
   opponent, +196 cleared, with the punch's strength; 1 then, else 0. */
SFA_FUNC(089A60A4, special_7_punch) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CHOICE) < 0 || !special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL) = 7;
    *B(fighter + F_SPECIAL_FLAG) = 1;
    face_opponent(fighter);
    *B(fighter + F_196) = 0;
    ARG(0) = fighter; f_0886DB94(c);
    RETURN(1);
}

/* (fighter): when a special may start, facing the opponent: with a punch down special 2 and the punch's
   strength, else special 9 and the kick's; that start's answer, else 0. */
SFA_FUNC(08914DEC, special_2_or_9) {
    gaddr fighter = ARG(0);
    if (!special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    face_opponent(fighter);
    ARG(0) = fighter;
    if (((*H(fighter + F_PRESSED) | *H(fighter + F_RELEASED)) & 0x70) != 0) { *B(fighter + F_SPECIAL) = 2; f_0886DB94(c); }
    else { *B(fighter + F_SPECIAL) = 9; f_0886DBE8(c); }
}

/* (fighter): when a special may start, special 0xC (with no choice made, i.e. negative) or 0, flagged
   and facing the opponent, with the punch's strength; 1 then, else 0. */
SFA_FUNC(08926100, special_c_or_0_punch) {
    gaddr fighter = ARG(0);
    if (!special_may_start(c)) { RETURN(0); return; }
    *B(fighter + F_SPECIAL) = S8(fighter + F_CHOICE) < 0 ? 0xC : 0;
    special_state(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    face_opponent(fighter);
    ARG(0) = fighter; f_0886DB94(c);
    RETURN(1);
}

void f_088D3BEC(Cpu *c);   /* (fighter): the other fighter in range, 0 for none */

/* (fighter): the other fighter in range (0x088D3BEC), 0 for none. */
SFA_FUNC(088D4110, other_in_range_2) { f_088D3BEC(c); }

/* A super's state at level 2: 1 / 0 / 8 / 0, super n, facing the opponent, flagged. */
static void super_at_level_2(gaddr fighter, uint32_t n) {
    *B(fighter + F_STATE) = 1; *B(fighter + F_STATE + 1) = 0;
    *B(fighter + F_STATE + 2) = 8; *B(fighter + F_STATE + 3) = 0;
    *B(fighter + F_SPECIAL) = (uint8_t)n;
    face_opponent(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    *B(fighter + F_STRENGTH) = 2; *B(fighter + F_552) = 2;
}

/* With no choice made and the gauge as `full` says, whether a super may start (the other argument
   registers left as they are). */
static int super_may_start(Cpu *c, gaddr fighter, int full) {
    if (S8(fighter + F_CHOICE) != 0 || !full) return 0;
    f_0886C6EC(c);
    return c->r[2] != 0;
}

/* (fighter): with no choice made, a full first level of gauge (144) and a super allowed, super 0xB at
   level 2; the gauge check's answer then, else 0. */
SFA_FUNC(088EF33C, super_b) {
    gaddr fighter = ARG(0);
    if (!super_may_start(c, fighter, S16(fighter + F_GAUGE) >= 144)) { RETURN(0); return; }
    super_at_level_2(fighter, 0xB);
}

/* The same, answering 1 / 0. */
SFA_FUNC(088F3194, super_b_1) {
    gaddr fighter = ARG(0);
    if (!super_may_start(c, fighter, S16(fighter + F_GAUGE) >= 144)) { RETURN(0); return; }
    super_at_level_2(fighter, 0xB);
    RETURN(1);
}

/* (fighter): with no choice made, the gauge at exactly 144 and a super allowed, super 9 at level 2;
   1 then, else 0. */
SFA_FUNC(089674D8, super_9_exact) {
    gaddr fighter = ARG(0);
    if (!super_may_start(c, fighter, S16(fighter + F_GAUGE) == 0x90)) { RETURN(0); return; }
    super_at_level_2(fighter, 9);
    RETURN(1);
}

/* (fighter): for character 0x13 when a special may start, special 3 facing the opponent, flagged, with
   the kick's strength; 1 then, else 0. */
SFA_FUNC(089494D4, special_3_char13) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CHARACTER) != 0x13 || !special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL) = 3;
    face_opponent(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_0886DBE8(c);
    RETURN(1);
}

/* (fighter, k): when a special may start, special k facing the opponent, flagged, with the punch's
   strength; 1 then, else 0. */
SFA_FUNC(0896C4F8, special_k_punch) {
    gaddr fighter = ARG(0);
    uint32_t k = (uint32_t)(int32_t)(int8_t)ARG(1);
    if (!special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    face_opponent(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    *B(fighter + F_SPECIAL) = (uint8_t)k;
    ARG(0) = fighter; f_0886DB94(c);
    RETURN(1);
}

void f_08934FCC(Cpu *c);   /* (fighter, 0): its start */

/* (fighter): its start (0x08934FCC, 0) when none of its shots is out, or fewer than two with +251 set. */
SFA_FUNC(08934F70, start_if_shots_few_0) {
    gaddr fighter = ARG(0);
    uint32_t shots = *B(fighter + F_SHOTS_OUT);
    int few = S8(fighter + F_251) != 0 ? (int32_t)shots < 2 : shots == 0;
    if (few) { ARG(1) = 0; f_08934FCC(c); }
    else if (S8(fighter + F_251) == 0) ARG(1) = shots;
}

/* (fighter): with a choice made (not negative), +542 clear and a special allowed, special 9 flagged and
   facing the opponent, with the kick's strength; 1 then, else 0. */
SFA_FUNC(088FD578, special_9_kick) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CHOICE) < 0 || S8(fighter + F_542) != 0 || !special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL) = 9;
    *B(fighter + F_SPECIAL_FLAG) = 1;
    face_opponent(fighter);
    ARG(0) = fighter; f_0886DBE8(c);
    RETURN(1);
}

/* (fighter): when a special may start, special 2 facing the opponent, flagged, with the punch's
   strength; 1 then, else 0. */
SFA_FUNC(089840B4, special_2_punch) {
    gaddr fighter = ARG(0);
    if (!special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL) = 2;
    face_opponent(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_0886DB94(c);
    RETURN(1);
}

/* (fighter): when a special may start, special 4 facing the opponent, flagged, with the kick's
   strength, whose answer it gives; else 0. */
SFA_FUNC(0899F084, special_4_kick) {
    gaddr fighter = ARG(0);
    if (!special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL) = 4;
    face_opponent(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_0886DBE8(c);
}

/* (fighter): with a choice made (not negative) and a special allowed, special 0xE facing the opponent,
   with the punch's strength; 1 then, else 0. */
SFA_FUNC(088F74B8, special_e_punch) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CHOICE) < 0 || !special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL) = 0xE;
    face_opponent(fighter);
    ARG(0) = fighter; f_0886DB94(c);
    RETURN(1);
}

/* ---- four characters' throws: the command, then the throw's own check ------------------------- */

void f_0886A264(Cpu *c);   /* (fighter): the throw's command entered (fighter/state.c wraps it) */
void f_0886C380(Cpu *c);   /* (fighter): a throw may start */
void f_089B75A0(Cpu *c); void f_089BDD9C(Cpu *c); void f_089C3320(Cpu *c); void f_089CA0CC(Cpu *c);

/* (fighter): when the command and the check both say 1, the character's own throw starts; whether. */
static void throw_input(Cpu *c, GuestFunc start) {
    gaddr fighter = ARG(0);
    f_0886A264(c);
    int ok = c->r[2] == 1;
    if (ok) { ARG(0) = fighter; f_0886C380(c); ok = c->r[2] == 1; }
    if (ok) { ARG(0) = fighter; start(c); }
    RETURN(ok);
}
SFA_FUNC(089B577C, throw_input_b577c) { throw_input(c, f_089B75A0); }
SFA_FUNC(089B9BF0, throw_input_b9bf0) { throw_input(c, f_089BDD9C); }
SFA_FUNC(089C1104, throw_input_c1104) { throw_input(c, f_089C3320); }
SFA_FUNC(089C6F74, throw_input_c6f74) { throw_input(c, f_089CA0CC); }

void f_0886C8BC(Cpu *c);   /* (fighter): a special may start, for the choice 0 */

/* (fighter): with the choice above 0 and a special allowed, or at 0 and 0x0886C8BC allowing it,
   special 4 facing the opponent, flagged, with the punch's strength; 1 then, else 0. */
SFA_FUNC(089B0DF4, special_4_by_choice) {
    gaddr fighter = ARG(0);
    int32_t choice = S8(fighter + F_CHOICE);
    int ok = 0;
    if (choice > 0) ok = special_may_start(c);
    else if (choice == 0) { f_0886C8BC(c); ok = c->r[2] != 0; }
    if (!ok) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL) = 4;
    *B(fighter + F_SPECIAL_FLAG) = 1;
    face_opponent(fighter);
    ARG(0) = fighter; f_0886DB94(c);
    RETURN(1);
}

/* (fighter): with few shots out (none, or fewer than two with +251) and a special allowed, special 0xA
   facing the opponent, flagged, with the punch's strength; 1 then, else 0. */
SFA_FUNC(088F7710, special_a_few_shots) {
    gaddr fighter = ARG(0);
    uint32_t shots = *B(fighter + F_SHOTS_OUT);
    int few = S8(fighter + F_251) != 0 ? (int32_t)shots < 2 : shots == 0;
    if (!few || !special_may_start(c)) { RETURN(0); return; }
    *B(fighter + F_SPECIAL) = 0xA;
    face_opponent(fighter);
    special_state(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_0886DB94(c);
    RETURN(1);
}

/* (fighter): with few shots out (none, or fewer than two with +251) and a special allowed, special 1
   facing the opponent, flagged, with the punch's strength; 1 then, else 0. */
SFA_FUNC(088EEF64, special_1_few_shots) {
    gaddr fighter = ARG(0);
    uint32_t shots = *B(fighter + F_SHOTS_OUT);
    int few = S8(fighter + F_251) != 0 ? (int32_t)shots < 2 : shots == 0;
    if (!few || !special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL) = 1;
    face_opponent(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_0886DB94(c);
    RETURN(1);
}

/* (fighter): with few shots out (none, or fewer than two with +251) and a special allowed, special 5
   flagged and facing the opponent, with the punch's strength; 1 then, else 0. */
SFA_FUNC(0899B424, special_5_few_shots) {
    gaddr fighter = ARG(0);
    uint32_t shots = *B(fighter + F_SHOTS_OUT);
    int few = S8(fighter + F_251) != 0 ? (int32_t)shots < 2 : shots == 0;
    if (!few || !special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL) = 5;
    face_opponent(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_0886DB94(c);
    RETURN(1);
}

/* (fighter): with few shots out (none, or fewer than two with +251) and a special allowed, special 0xA
   facing the opponent, flagged, with the punch's strength; 1 then, else 0 (a second copy of
   0x088F7710). */
SFA_FUNC(088EF01C, special_a_few_shots_2) {
    gaddr fighter = ARG(0);
    uint32_t shots = *B(fighter + F_SHOTS_OUT);
    int few = S8(fighter + F_251) != 0 ? (int32_t)shots < 2 : shots == 0;
    if (!few || !special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL) = 0xA;
    face_opponent(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_0886DB94(c);
    RETURN(1);
}

void f_088FDA68(Cpu *c);   /* (fighter) */
void f_0898C5DC(Cpu *c);   /* (fighter) */

/* (fighter): when a special may start, 0x088FDA68, then special 0 flagged and facing the opponent,
   with the kick's strength; 1 then, else 0. */
SFA_FUNC(088FD448, special_0_kick_da68) {
    gaddr fighter = ARG(0);
    if (!special_may_start(c)) { RETURN(0); return; }
    ARG(0) = fighter; f_088FDA68(c);
    special_state(fighter);
    *B(fighter + F_SPECIAL) = 0;
    face_opponent(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_0886DBE8(c);
    RETURN(1);
}

/* (fighter): when a special may start, special 1 facing the opponent (also as +78), +193 cleared,
   flagged, with the punch's strength; 1 then, else 0. */
SFA_FUNC(0893D9C4, special_1_punch_78) {
    gaddr fighter = ARG(0);
    if (!special_may_start(c)) { RETURN(0); return; }
    *B(fighter + F_STATE) = 1; *B(fighter + F_STATE + 1) = 0; *B(fighter + F_STATE + 2) = 7;
    face_opponent(fighter);
    *B(fighter + F_STATE + 3) = 0; *B(fighter + F_SPECIAL) = 1;
    *B(fighter + F_193) = 0;
    *B(fighter + F_FOLLOW_UP) = *B(fighter + F_FACING);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_0886DB94(c);
    RETURN(1);
}

/* (fighter): with no choice made, a full first level of gauge (144) and a super allowed, super 0xA at
   level 2, flagged (the fighter keeps its facing); 1 then, else 0. */
SFA_FUNC(0895CB48, super_a_full_gauge) {
    gaddr fighter = ARG(0);
    if (!super_may_start(c, fighter, S16(fighter + F_GAUGE) >= 144)) { RETURN(0); return; }
    *B(fighter + F_STATE) = 1; *B(fighter + F_STATE + 1) = 0;
    *B(fighter + F_STATE + 2) = 8; *B(fighter + F_STATE + 3) = 0;
    *B(fighter + F_SPECIAL) = 0xA; *B(fighter + F_SPECIAL_FLAG) = 1;
    *B(fighter + F_552) = 2; *B(fighter + F_STRENGTH) = 2;
    RETURN(1);
}

/* (fighter): when a special may start, +836 = 1, special 1, 0x0898C5DC, then flagged and facing the
   opponent, with the punch's strength; 1 then, else 0. */
SFA_FUNC(0898A4DC, special_1_c5dc) {
    gaddr fighter = ARG(0);
    if (!special_may_start(c)) { RETURN(0); return; }
    *W(fighter + 836) = 1;
    special_state(fighter);
    *B(fighter + F_SPECIAL) = 1;
    ARG(0) = fighter; f_0898C5DC(c);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    face_opponent(fighter);
    ARG(0) = fighter; f_0886DB94(c);
    RETURN(1);
}

/* ---- specials on the ground or in the air ----------------------------------------------------- */

#define F_STANCE       192           /* 0 on the ground, 2 in the air, for the special's start */
#define F_SPEED_Y      100           /* a word: below 0 while it falls */

/* (fighter): whether a special may start in the air, the other argument registers left as they are. */
static int air_special_may_start(Cpu *c) { f_0886C2B4(c); return c->r[2] != 0; }

/* The height it needs over its floor: 0x40, or 0x58 while it falls. */
static int32_t air_margin(gaddr fighter) { return (int32_t)*W(fighter + F_SPEED_Y) < 0 ? 0x58 : 0x40; }

/* (fighter): with no choice made (negative): in the air once a special may start there (stance 2), on
   the ground once one may (stance 0, facing the opponent); then special 2, flagged, with the kick's
   strength; 1 then, else 0. */
SFA_FUNC(08901BFC, special_2_ground_or_air) {
    gaddr fighter = ARG(0);
    int ok = 0;
    if (S8(fighter + F_CHOICE) < 0) {
        if (S8(fighter + F_AIRBORNE) != 0) { if ((ok = air_special_may_start(c))) *B(fighter + F_STANCE) = 2; }
        else if ((ok = special_may_start(c))) { *B(fighter + F_STANCE) = 0; face_opponent(fighter); }
    }
    if (!ok) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL) = 2;
    *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_0886DBE8(c);
    RETURN(1);
}

/* (fighter): in the air with a follow-up (+78 above 0) and the choice at 1, high enough over its floor
   and a special allowed there: special 9, flagged and facing the opponent, with the kick's strength;
   1 then, else 0. */
SFA_FUNC(0895C6D8, special_9_air) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_AIRBORNE) == 0 || S8(fighter + F_FOLLOW_UP) <= 0 || S8(fighter + F_CHOICE) != 1) { RETURN(0); return; }
    if (S16(fighter + F_Y) < S16(fighter + F_FLOOR) + air_margin(fighter)) { RETURN(0); return; }
    if (!air_special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL) = 9;
    *B(fighter + F_SPECIAL_FLAG) = 1;
    face_opponent(fighter);
    ARG(0) = fighter; f_0886DBE8(c);
    RETURN(1);
}

/* (fighter): on the ground once a special may start (special 8), in the air with a follow-up and high
   enough once one may there (special 9): flagged and facing the opponent, with the kick's strength;
   1 then, else 0. */
SFA_FUNC(089944C0, special_8_or_9) {
    gaddr fighter = ARG(0);
    int ok = 0;
    if (S8(fighter + F_AIRBORNE) == 0) { if ((ok = special_may_start(c))) *B(fighter + F_SPECIAL) = 8; }
    else if (S8(fighter + F_FOLLOW_UP) > 0) {
        int32_t margin = (int32_t)*W(fighter + F_SPEED_Y) >= 0 ? 0x40 : 0x58;
        if (S16(fighter + F_FLOOR) + margin < S16(fighter + F_Y) && (ok = air_special_may_start(c)))
            *B(fighter + F_SPECIAL) = 9;
    }
    if (!ok) { RETURN(0); return; }
    uint8_t towards = (uint8_t)S8(fighter + F_TOWARDS);
    special_state(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    *B(fighter + F_FACING) = towards;
    ARG(0) = fighter; f_0886DBE8(c);
    RETURN(1);
}

/* (fighter): with few shots out (none, or fewer than two with +251): in the air more than 0x30 over its
   floor once a special may start there (special 4), on the ground once one may (special 1, facing the
   opponent); then flagged, with the punch's strength; 1 then, else 0. */
SFA_FUNC(088F7CD0, special_4_or_1_few_shots) {
    gaddr fighter = ARG(0);
    uint32_t shots = *B(fighter + F_SHOTS_OUT);
    int few = S8(fighter + F_251) != 0 ? (int32_t)shots < 2 : shots == 0;
    int ok = 0;
    if (few) {
        if (S8(fighter + F_AIRBORNE) != 0) {
            if (air_special_may_start(c) && S16(fighter + F_FLOOR) + 0x30 < S16(fighter + F_Y)) { ok = 1; *B(fighter + F_SPECIAL) = 4; }
        } else if (special_may_start(c)) { ok = 1; *B(fighter + F_SPECIAL) = 1; face_opponent(fighter); }
    }
    if (!ok) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_0886DB94(c);
    RETURN(1);
}

/* ---- more specials on the ground or in the air ------------------------------------------------ */

/* (fighter): on the ground once a special may start, in the air while rising once one may there:
   special 3 facing the opponent, flagged, with the kick's strength; 1 then, else 0. */
SFA_FUNC(08994314, special_3_rising) {
    gaddr fighter = ARG(0);
    int ok = 0;
    if (S8(fighter + F_AIRBORNE) == 0) ok = special_may_start(c);
    else if ((int32_t)*W(fighter + F_SPEED_Y) >= 0) ok = air_special_may_start(c);
    if (!ok) { RETURN(0); return; }
    *B(fighter + F_SPECIAL) = 3;
    face_opponent(fighter);
    special_state(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_0886DBE8(c);
    RETURN(1);
}

/* (fighter): in the air once a special may start there (special 3), on the ground once one may
   (special 2, facing the opponent): flagged, with the kick's strength; 1 then, else 0. */
static void special_3_or_2(Cpu *c) {
    gaddr fighter = ARG(0);
    int ok;
    if (S8(fighter + F_AIRBORNE) != 0) { if ((ok = air_special_may_start(c))) *B(fighter + F_SPECIAL) = 3; }
    else if ((ok = special_may_start(c))) { *B(fighter + F_SPECIAL) = 2; face_opponent(fighter); }
    if (!ok) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_0886DBE8(c);
    RETURN(1);
}
SFA_FUNC(088EF288, special_3_or_2_a) { special_3_or_2(c); }
SFA_FUNC(089631C8, special_3_or_2_b) { special_3_or_2(c); }

/* (fighter): in the air with a choice made (not negative) once a special may start there (special 0xD),
   on the ground once one may (special 3, facing the opponent): flagged, with the kick's strength,
   whose answer it gives; else 0. */
SFA_FUNC(0892AD84, special_d_or_3) {
    gaddr fighter = ARG(0);
    int ok = 0;
    if (S8(fighter + F_AIRBORNE) != 0) {
        if (S8(fighter + F_CHOICE) >= 0 && (ok = air_special_may_start(c))) *B(fighter + F_SPECIAL) = 0xD;
    } else if ((ok = special_may_start(c))) { face_opponent(fighter); *B(fighter + F_SPECIAL) = 3; }
    if (!ok) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_0886DBE8(c);
}

/* (fighter): in the air more than 0x28 over its floor once a special may start there (special 0xB), on
   the ground once one may (special 5, facing the opponent): flagged, with the kick's strength; 1 then,
   else 0. */
SFA_FUNC(0893014C, special_b_or_5) {
    gaddr fighter = ARG(0);
    int ok = 0;
    if (S8(fighter + F_AIRBORNE) != 0) {
        if (S16(fighter + F_FLOOR) + 0x28 < S16(fighter + F_Y) && (ok = air_special_may_start(c))) *B(fighter + F_SPECIAL) = 0xB;
    } else if ((ok = special_may_start(c))) { *B(fighter + F_SPECIAL) = 5; face_opponent(fighter); }
    if (!ok) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_0886DBE8(c);
    RETURN(1);
}

void f_0899B624(Cpu *c);   /* (fighter) */

/* (fighter): for character 0x11 when a special may start, special 1 facing the opponent, flagged, with
   the kick's strength; 1 then, else 0. */
SFA_FUNC(089493A0, special_1_char11) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CHARACTER) != 0x11 || !special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL) = 1;
    face_opponent(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_0886DBE8(c);
    RETURN(1);
}

/* (fighter): with the choice at 1 (`want_1`) or not, when a special may start: special n facing the
   opponent, +235 = flag, with the punch's strength; 1 then, else 0. */
static void special_by_choice_1(Cpu *c, int want_1, uint32_t n, uint32_t flag) {
    gaddr fighter = ARG(0);
    if ((S8(fighter + F_CHOICE) == 1) != want_1 || !special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL) = (uint8_t)n;
    *B(fighter + F_SPECIAL_FLAG) = (uint8_t)flag;
    face_opponent(fighter);
    ARG(0) = fighter; f_0886DB94(c);
    RETURN(1);
}
SFA_FUNC(0895C82C, special_4_choice_not_1) { special_by_choice_1(c, 0, 4, 1); }
SFA_FUNC(0895C940, special_c_choice_1_punch){ special_by_choice_1(c, 1, 0xC, 0); }

/* (fighter): when a special may start, special 0xA with +836 cleared, 0x0898C5DC, then flagged and
   facing the opponent, with the punch's strength; 1 then, else 0. */
SFA_FUNC(0898A040, special_a_c5dc) {
    gaddr fighter = ARG(0);
    if (!special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL) = 0xA;
    *W(fighter + 836) = 0;
    ARG(0) = fighter; f_0898C5DC(c);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    face_opponent(fighter);
    ARG(0) = fighter; f_0886DB94(c);
    RETURN(1);
}

/* (fighter): when a special may start, 0x0899B624, then special 4 facing the opponent, flagged, with the
   kick's strength; 1 then, else 0. */
SFA_FUNC(0899B394, special_4_b624) {
    gaddr fighter = ARG(0);
    if (!special_may_start(c)) { RETURN(0); return; }
    ARG(0) = fighter; f_0899B624(c);
    special_state(fighter);
    *B(fighter + F_SPECIAL) = 4;
    face_opponent(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_0886DBE8(c);
    RETURN(1);
}

/* (fighter, n, kick, clear_193): when a special may start, special n with +836 cleared (and +193 with
   clear_193), flagged and facing the opponent, with the kick's strength or the punch's; 1 then,
   else 0. */
static void special_836(Cpu *c, uint32_t n, int kick, int clear_193) {
    gaddr fighter = ARG(0);
    if (!special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL) = (uint8_t)n;
    *W(fighter + 836) = 0;
    if (clear_193) *B(fighter + F_193) = 0;
    *B(fighter + F_SPECIAL_FLAG) = 1;
    face_opponent(fighter);
    ARG(0) = fighter;
    if (kick) f_0886DBE8(c); else f_0886DB94(c);
    RETURN(1);
}
SFA_FUNC(0898A344, special_4_836) { special_836(c, 4, 1, 0); }
SFA_FUNC(0898A3CC, special_3_836) { special_836(c, 3, 0, 0); }
SFA_FUNC(0898A454, special_2_836) { special_836(c, 2, 1, 0); }
SFA_FUNC(0898A1F8, special_5_836) { special_836(c, 5, 0, 1); }

/* (fighter): with few shots out (none, or fewer than two with +251) and a special allowed, special n
   facing the opponent, flagged, with the punch's strength; 1 then, else 0. */
static void special_few_shots_punch(Cpu *c, uint32_t n) {
    gaddr fighter = ARG(0);
    uint32_t shots = *B(fighter + F_SHOTS_OUT);
    int few = S8(fighter + F_251) != 0 ? (int32_t)shots < 2 : shots == 0;
    if (!few || !special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL) = (uint8_t)n;
    face_opponent(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_0886DB94(c);
    RETURN(1);
}
SFA_FUNC(0892AC60, special_1_few_shots_b) { special_few_shots_punch(c, 1); }
SFA_FUNC(0892FE1C, special_0_few_shots)   { special_few_shots_punch(c, 0); }

/* (fighter): with no choice made (-1) or as character 0x13, when a special may start: special 2
   facing the opponent, flagged, with the punch's strength; 1 then, else 0. */
SFA_FUNC(08949430, special_2_char13) {
    gaddr fighter = ARG(0);
    if ((S8(fighter + F_CHOICE) != -1 && S8(fighter + F_CHARACTER) != 0x13) || !special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL) = 2;
    face_opponent(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_0886DB94(c);
    RETURN(1);
}

void f_0893D9C4(Cpu *c);   /* (fighter, shots): its start */
void f_089209A8(Cpu *c);   /* (fighter, n): its start */

/* (fighter): its start (0x0893D9C4) when none of its shots is out, or fewer than two with +251 set;
   else 0. */
SFA_FUNC(0893D964, start_if_shots_few_2) {
    gaddr fighter = ARG(0);
    uint32_t shots = *B(fighter + F_SHOTS_OUT);
    ARG(1) = shots;
    int few = S8(fighter + F_251) == 0 ? shots == 0 : (int32_t)shots < 2;
    if (few) f_0893D9C4(c);
    else RETURN(0);
}

/* (fighter): 0x089209A8 (0xB) with no choice made (negative); else (2) when none of its shots is out,
   or fewer than two with +251 set; else 0. */
SFA_FUNC(08920AB0, start_by_shots) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CHOICE) < 0) { ARG(1) = 0xB; f_089209A8(c); return; }
    uint32_t shots = *B(fighter + F_SHOTS_OUT);
    int few = S8(fighter + F_251) == 0 ? shots == 0 : (int32_t)shots < 2;
    if (few) { ARG(1) = 2; f_089209A8(c); }
    else RETURN(0);
}

/* (fighter): for character 0x11 when a special may start, special 0 facing the opponent, flagged, with
   the punch's strength; 1 then, else 0. */
SFA_FUNC(08949310, special_0_char11) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CHARACTER) != 0x11 || !special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL) = 0;
    face_opponent(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_0886DB94(c);
    RETURN(1);
}

/* ---- what a move needs before it may start ---------------------------------------------------- */

void f_088632C4(Cpu *c);   /* (fighter): whether it is held back */
void f_0886C08C(Cpu *c);   /* (fighter, 0, 1) */
void f_0886C164(Cpu *c);   /* (fighter, 0, 1): anthology_may_start wraps it */

#define GAME_HELD      (0x08E75910u + 38)   /* s8 */
#define BATTLE_HELD_1  (0x092E1228u + 13)   /* s8 */
#define BATTLE_HELD_2  (0x092E1228u + 14)   /* s8 */

/* (fighter): 1 when it may: in state 1 / 1 / 1 / 1, in the air, +702 clear, alive, nothing held (the
   battle's +13 / +14, GAME + 38) and 0x088632C4 not holding it back; else 0. */
SFA_FUNC(0886C508, fighter_may_start) {
    gaddr fighter = ARG(0);
    if (!(*B(fighter + 4) == 1 && *B(fighter + 5) == 1 && *B(fighter + 6) == 1 && *B(fighter + 7) == 1 &&
          S8(fighter + F_AIRBORNE) != 0 && S8(fighter + 702) == 0 && S16(fighter + 112) >= 0)) { RETURN(0); return; }
    if ((S8(BATTLE_HELD_1) | S8(BATTLE_HELD_2) | S8(GAME_HELD)) != 0) { RETURN(0); return; }
    ARG(1) = 0; ARG(2) = (uint32_t)S8(GAME_HELD); ARG(3) = 0x08E75910u;
    f_088632C4(c);
    RETURN(c->r[2] == 0);
}

/* (fighter): whether a special may start in the air: 0 in state 1 / 0 / 3 / 3; else 0x0886C08C's answer
   once 0x0886C164 allows it (both (fighter, 0, 1)), 0 otherwise. */
SFA_FUNC(0886C2B4, air_special_condition) {
    gaddr fighter = ARG(0);
    if (*B(fighter + 4) == 1 && *B(fighter + 5) == 0 && *B(fighter + 6) == 3 && *B(fighter + 7) == 3) { RETURN(0); return; }
    ARG(0) = fighter; ARG(1) = 0; ARG(2) = 1; f_0886C164(c);
    if (c->r[2] == 0) { RETURN(0); return; }
    ARG(0) = fighter; ARG(1) = 0; ARG(2) = 1; f_0886C08C(c);
}

void f_0886C508(Cpu *c);   /* (fighter): fighter_may_start */
void f_0893D7C0(Cpu *c);   /* (fighter): special 0 with its part */
void f_0886C5D0(Cpu *c);   /* (fighter): a super may start */

#define F_568          568

/* (fighter): with a choice made (not negative) and +568 clear, once fighter_may_start allows it:
   special 5 flagged, facing the opponent, +196 cleared and strength 1; 1 then, else 0. */
SFA_FUNC(0897C088, special_5_may_start) {
    gaddr fighter = ARG(0);
    if ((S8(fighter + F_CHOICE) & 0x80) != 0 || S8(fighter + F_568) != 0) { RETURN(0); return; }
    ARG(0) = fighter; f_0886C508(c);
    if (c->r[2] == 0) { RETURN(0); return; }
    *B(fighter + F_SPECIAL) = 5; *B(fighter + F_SPECIAL_FLAG) = 1;
    special_state(fighter);
    face_opponent(fighter);
    *B(fighter + F_196) = 0;
    *B(fighter + F_STRENGTH) = 1;
    RETURN(1);
}

/* (fighter): in the air once a special may start there (special 3), on the ground once one may
   (special 2, facing the opponent): flagged, with the kick's strength; 1 then, else 0 (as 0x088EF288). */
SFA_FUNC(088F3228, special_3_or_2_c) { special_3_or_2(c); }
SFA_FUNC(088F7C30, special_3_or_2_d) { special_3_or_2(c); }

/* (fighter): in the air (with a choice other than -1 and +0x3B8 clear) once a special may start there,
   on the ground once one may: special 0 with its part (0x0893D7C0); 1 then, else 0. */
SFA_FUNC(0893D720, special_0_part_ground_or_air) {
    gaddr fighter = ARG(0);
    int ok = 0;
    if (S8(fighter + F_AIRBORNE) != 0) {
        if (S8(fighter + F_CHOICE) != -1 && S8(fighter + 0x3B8) == 0) ok = air_special_may_start(c);
    } else ok = special_may_start(c);
    if (!ok) { RETURN(0); return; }
    ARG(0) = fighter; f_0893D7C0(c);
    RETURN(1);
}

/* (fighter): with the choice not at 1 and a full first level of gauge, once 0x0886C5D0 allows it: super
   0xD at level 2 facing the opponent (not flagged); 1 then, else 0. */
SFA_FUNC(0896327C, super_d_c5d0) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CHOICE) == 1 || S16(fighter + F_GAUGE) < 144) { RETURN(0); return; }
    ARG(0) = fighter; f_0886C5D0(c);
    if (c->r[2] == 0) { RETURN(0); return; }
    *B(fighter + F_STATE) = 1; *B(fighter + F_STATE + 1) = 0;
    *B(fighter + F_STATE + 2) = 8; *B(fighter + F_STATE + 3) = 0;
    *B(fighter + F_SPECIAL) = 0xD;
    face_opponent(fighter);
    *B(fighter + F_STRENGTH) = 2; *B(fighter + F_552) = 2;
    RETURN(1);
}

/* (fighter): with no choice above 0 and a full first level of gauge, once 0x0886C5D0 allows it: super
   0xB at level 2 facing the opponent (not flagged); 1 then, else 0. */
SFA_FUNC(088F7684, super_b_c5d0) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CHOICE) > 0 || S16(fighter + F_GAUGE) < 144) { RETURN(0); return; }
    ARG(0) = fighter; f_0886C5D0(c);
    if (c->r[2] == 0) { RETURN(0); return; }
    *B(fighter + F_STATE) = 1; *B(fighter + F_STATE + 1) = 0;
    *B(fighter + F_STATE + 2) = 8; *B(fighter + F_STATE + 3) = 0;
    *B(fighter + F_SPECIAL) = 0xB;
    face_opponent(fighter);
    *B(fighter + F_STRENGTH) = 2; *B(fighter + F_552) = 2;
    RETURN(1);
}

/* (fighter): in the air, once a special may start there and more than 0x10 over its floor: special 5
   flagged (the fighter keeps its facing), +196 cleared; 1 then, else 0. */
SFA_FUNC(089A6138, special_5_air) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_AIRBORNE) == 0) { RETURN(0); return; }
    if (!air_special_may_start(c) || S16(fighter + F_FLOOR) + 0x10 >= S16(fighter + F_Y)) { RETURN(0); return; }
    *B(fighter + F_SPECIAL) = 5;
    *B(fighter + F_SPECIAL_FLAG) = 1;
    special_state(fighter);
    *B(fighter + F_196) = 0;
    RETURN(1);
}

/* (fighter): 32 or more over its floor, once a special may start in the air: special 0xA, standing (+696
   cleared), facing the opponent, with the kick's strength; 1 then, else 0. */
SFA_FUNC(08973880, special_a_high) {
    gaddr fighter = ARG(0);
    if (S16(fighter + F_Y) - S16(fighter + F_FLOOR) < 32 || !air_special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL) = 0xA;
    *B(fighter + 696) = 0;
    face_opponent(fighter);
    ARG(0) = fighter; f_0886DBE8(c);
    RETURN(1);
}

void f_08902314(Cpu *c);   /* (fighter) */

/* (fighter): with no choice made (negative) once 0x0886C8BC allows it, else once a special may start:
   0x08902314, then special 5 flagged and facing the opponent, with the kick's strength; 1 then, else
   0. */
SFA_FUNC(08901DF4, special_5_2314) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CHOICE) >= 0) f_0886BF84(c);
    else f_0886C8BC(c);
    if (c->r[2] == 0) { RETURN(0); return; }
    ARG(0) = fighter; f_08902314(c);
    special_state(fighter);
    *B(fighter + F_SPECIAL) = 5;
    *B(fighter + F_SPECIAL_FLAG) = 1;
    face_opponent(fighter);
    ARG(0) = fighter; f_0886DBE8(c);
    RETURN(1);
}

/* (fighter, n, start): with few shots out (none, or fewer than two with +251) and a special allowed,
   special n facing the opponent, flagged, and its start; 1 then, else 0. */
static void special_few_shots(Cpu *c, uint8_t n, GuestFunc start) {
    gaddr fighter = ARG(0);
    uint32_t shots = *B(fighter + F_SHOTS_OUT);
    int few = S8(fighter + F_251) != 0 ? (int32_t)shots < 2 : shots == 0;
    if (!few || !special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL) = n;
    face_opponent(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; start(c);
    RETURN(1);
}
SFA_FUNC(08926250, special_2_few_kick)  { special_few_shots(c, 2, f_0886DBE8); }
SFA_FUNC(08962FE0, special_a_few_punch) { special_few_shots(c, 0xA, f_0886DB94); }

void f_089A536C(Cpu *c);   /* (fighter) */
void f_089238A0(Cpu *c);   /* (fighter) */

/* (fighter): with a choice made and a special allowed: 0x089A536C, then special 7 flagged and facing
   the opponent, with the kick's strength, whose answer it gives; else 0. */
SFA_FUNC(089A33D8, special_7_536c) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CHOICE) == 0 || !special_may_start(c)) { RETURN(0); return; }
    ARG(0) = fighter; f_089A536C(c);
    special_state(fighter);
    *B(fighter + F_SPECIAL) = 7;
    *B(fighter + F_SPECIAL_FLAG) = 1;
    face_opponent(fighter);
    ARG(0) = fighter; f_0886DBE8(c);
}

/* (fighter, k, start): when a special may start, special k, 0x089238A0, then flagged and facing the
   opponent, and its start; 1 then, else 0. */
static void special_k_38a0(Cpu *c, GuestFunc start) {
    gaddr fighter = ARG(0);
    uint32_t k = (uint32_t)(int32_t)(int8_t)ARG(1);
    if (!special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL) = (uint8_t)k;
    ARG(0) = fighter; f_089238A0(c);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    face_opponent(fighter);
    ARG(0) = fighter; start(c);
    RETURN(1);
}
SFA_FUNC(08920918, special_k_38a0_kick)  { special_k_38a0(c, f_0886DBE8); }
SFA_FUNC(089209A8, special_k_38a0_punch) { special_k_38a0(c, f_0886DB94); }

/* (fighter): with a choice made (not negative) and a special allowed, special 0xA facing the opponent,
   flagged, with the kick's strength; 1 then, else 0. */
SFA_FUNC(0893048C, special_a_choice) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CHOICE) < 0 || !special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL) = 0xA;
    face_opponent(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_0886DBE8(c);
    RETURN(1);
}

SFA_FUNC(08926198, special_1_few_shots_c) { special_few_shots(c, 1, f_0886DB94); }
SFA_FUNC(08962F28, special_1_few_shots_d) { special_few_shots(c, 1, f_0886DB94); }

/* (fighter, kind, start): when a special may start, the special state, 0x089439DC (kind) and its start;
   1 then, else 0. */
static void special_39dc(Cpu *c, uint32_t kind, GuestFunc start) {
    gaddr fighter = ARG(0);
    if (!special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    ARG(0) = fighter; ARG(1) = kind; f_089439DC(c);
    ARG(0) = fighter; start(c);
    RETURN(1);
}
SFA_FUNC(08943644, special_39dc_8_kick)  { special_39dc(c, 8, f_0886DBE8); }
SFA_FUNC(089436B0, special_39dc_6_punch) { special_39dc(c, 6, f_0886DB94); }

/* (fighter): when a special may start, special 5 facing the opponent (not flagged), with the punch's
   strength; 1 then, else 0. */
SFA_FUNC(08984128, special_5_punch) {
    gaddr fighter = ARG(0);
    if (!special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    face_opponent(fighter);
    *B(fighter + F_SPECIAL) = 5;
    ARG(0) = fighter; f_0886DB94(c);
    RETURN(1);
}

/* (fighter): when a special may start, special 0 facing the opponent, flagged, with the punch's
   strength; 1 then, else 0. */
SFA_FUNC(088EEEE4, special_0_punch_flagged) {
    gaddr fighter = ARG(0);
    if (!special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL) = 0;
    *B(fighter + F_SPECIAL_FLAG) = 1;
    face_opponent(fighter);
    ARG(0) = fighter; f_0886DB94(c);
    RETURN(1);
}

/* (fighter): with few shots out and a special allowed: 0x089A536C, then special 4 flagged and facing the
   opponent, with the punch's strength, whose answer it gives; else 0. */
SFA_FUNC(089A3234, special_4_536c) {
    gaddr fighter = ARG(0);
    uint32_t shots = *B(fighter + F_SHOTS_OUT);
    int few = S8(fighter + F_251) != 0 ? (int32_t)shots < 2 : shots == 0;
    if (!few || !special_may_start(c)) { RETURN(0); return; }
    ARG(0) = fighter; f_089A536C(c);
    special_state(fighter);
    *B(fighter + F_SPECIAL) = 4;
    *B(fighter + F_SPECIAL_FLAG) = 1;
    face_opponent(fighter);
    ARG(0) = fighter; f_0886DB94(c);
}

/* (fighter, n, start): with +251 set or no shot out and a special allowed: special n facing the
   opponent (also as +78), +193 cleared, flagged, and its start; 1 then, else 0. */
static void special_78(Cpu *c, uint32_t n, GuestFunc start) {
    gaddr fighter = ARG(0);
    if ((S8(fighter + F_251) == 0 && *B(fighter + F_SHOTS_OUT) != 0) || !special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    face_opponent(fighter);
    *B(fighter + F_SPECIAL) = (uint8_t)n;
    *B(fighter + F_FOLLOW_UP) = *B(fighter + F_FACING);
    *B(fighter + F_193) = 0;
    *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; start(c);
    RETURN(1);
}
SFA_FUNC(0893DA50, special_2_78) { special_78(c, 2, f_0886DB94); }
SFA_FUNC(0893DAF8, special_3_78) { special_78(c, 3, f_0886DBE8); }

/* (fighter): with few shots out and a special allowed, special 4 flagged and facing the opponent, with
   the punch's strength; 1 then, else 0. */
SFA_FUNC(0897C2EC, special_4_few_shots_b) { special_few_shots(c, 4, f_0886DB94); }

/* (fighter): when a special may start, special 6 flagged and facing the opponent, +0x338 cleared, its
   eight bytes at +0x388 copied to +0x378 and +0x380, then the punch's strength, whose answer it gives;
   else 0. */
SFA_FUNC(0899F178, special_6_keep_inputs) {
    gaddr fighter = ARG(0);
    if (!special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL) = 6;
    *B(fighter + F_SPECIAL_FLAG) = 1;
    face_opponent(fighter);
    *B(fighter + 0x338) = 0;
    for (int i = 0; i < 8; i++) *B(fighter + 0x378 + i) = *B(fighter + 0x388 + i);
    for (int i = 0; i < 8; i++) *B(fighter + 0x380 + i) = *B(fighter + 0x388 + i);
    ARG(0) = fighter; f_0886DB94(c);
}

void f_0886DC3C(Cpu *c);   /* (fighter) */

/* (fighter): 0x0886DC3C, then the move's strength (+194): 0 light, 1 medium, 2 heavy, by the buttons
   pressed or let go (+760 | +762). */
static void strength_from(Cpu *c, uint32_t light, uint32_t medium) {
    gaddr fighter = ARG(0);
    f_0886DC3C(c);
    uint32_t keys = *H(fighter + 760) | *H(fighter + 762);
    *B(fighter + 194) = (keys & light) ? 0 : (keys & medium) ? 1 : 2;
}
SFA_FUNC(0886DB94, punch_strength) { strength_from(c, 0x10, 0x20); }
SFA_FUNC(0886DBE8, kick_strength) { strength_from(c, 0x80, 0x100); }

SFA_FUNC(088F3060, special_1_few_shots_e) { special_few_shots_punch(c, 1); }
SFA_FUNC(088FD4D4, special_1_few_shots_f) { special_few_shots_punch(c, 1); }

/* ---- a super started from the ground or the air ---------------------------------------------------- */

void f_088D34D8(Cpu *c);   /* (fighter, inputs): 1 on its command */
void f_088D3218(Cpu *c);   /* (fighter): 1 when the meter holds its cost */
void f_0886C8F4(Cpu *c);   /* (fighter): 1 when it may start in the air */
void f_088D3278(Cpu *c);   /* (fighter): the cost paid */
void f_0886C6EC(Cpu *c);   /* (fighter): 1 when it may start on the ground */
void f_0886D2EC(Cpu *c);   /* (fighter, inputs) */

#define F_SUPER_INPUTS 0x380

/* fn (fighter), the other argument registers left as they are; its answer. */
static uint32_t ask(Cpu *c, GuestFunc fn, gaddr fighter) { ARG(0) = fighter; fn(c); return c->r[2]; }

/* (fighter): with no choice made (0), on its command: in the air when the meter holds the cost and it
   may start there, on the ground when it may start there (facing the opponent); the cost paid, special
   6 flagged and 0x0886D2EC: 1. Else 0. */
SFA_FUNC(089B9500, super_6_start) {
    gaddr fighter = ARG(0), inputs = fighter + F_SUPER_INPUTS;
    ARG(1) = inputs; f_088D34D8(c);
    if (c->r[2] != 1 || S8(fighter + F_CHOICE) != 0) { RETURN(0); return; }
    if (S8(fighter + F_AIRBORNE) == 1) {
        if (ask(c, f_088D3218, fighter) != 1 || ask(c, f_0886C8F4, fighter) != 1) { RETURN(0); return; }
        ask(c, f_088D3278, fighter);
    } else {
        if (ask(c, f_0886C6EC, fighter) != 1) { RETURN(0); return; }
        ask(c, f_088D3278, fighter);
        face_opponent(fighter);
    }
    *B(fighter + F_SPECIAL) = 6;
    *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; ARG(1) = inputs; f_0886D2EC(c);
    RETURN(1);
}

/* ---- specials that start without the flag ---------------------------------------------------------- */

void f_089633BC(Cpu *c);   /* (fighter) */
void f_0886DBE8(Cpu *c);   /* (fighter): the kick's strength */
void f_08869FEC(Cpu *c);   /* (fighter): 1 when its command is in */

#define F_STRENGTH_194 194
#define F_PUNCH_MISSES 0x3A6        /* s8: counted when the punches are not all held */

/* (fighter): special state with +194 cleared; unless all three punches are pressed (+760 | +762), its
   +0x3A6 counted when its command is not in. */
SFA_FUNC(08920EB4, object_start_760) {
    gaddr fighter = ARG(0);
    special_state(fighter);
    *B(fighter + F_STRENGTH_194) = 0;
    if (((*H(fighter + F_PRESSED) | *H(fighter + 762)) & 0x70) == 0x70) return;
    ARG(0) = fighter; f_08869FEC(c);
    if (c->r[2] == 0) *B(fighter + F_PUNCH_MISSES) = (uint8_t)(S8(fighter + F_PUNCH_MISSES) + 1);
}

/* (fighter): when a special may start: special n facing the opponent (also as +78 with `also_78`,
   standing with `standing`), then `then`; 1 then, else 0. */
static void special_start_unflagged(Cpu *c, uint8_t n, int also_78, int standing, GuestFunc then) {
    gaddr fighter = ARG(0);
    if (!special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL) = n;
    if (standing) *B(fighter + 696) = 0;
    face_opponent(fighter);
    if (also_78) *B(fighter + 78) = *B(fighter + F_TOWARDS);
    ARG(0) = fighter; then(c);
    RETURN(1);
}
SFA_FUNC(0896341C, object_start_c_78)   { special_start_unflagged(c, 0xC, 1, 0, f_089633BC); }
SFA_FUNC(08973910, object_start_c_696)  { special_start_unflagged(c, 0xC, 0, 1, f_0886DBE8); }
SFA_FUNC(08973984, object_start_d_696)  { special_start_unflagged(c, 0xD, 0, 1, f_0886DB94); }
SFA_FUNC(08973AF8, object_start_10_696) { special_start_unflagged(c, 0x10, 0, 1, f_0886DBE8); }

/* (fighter): when a special may start: special n flagged and facing the opponent (also as +78 with
   `also_78`), then `then`; 1 then, else 0. */
static void special_start_then(Cpu *c, uint8_t n, int also_78, GuestFunc then) {
    gaddr fighter = ARG(0);
    if (!special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL) = n;
    *B(fighter + F_SPECIAL_FLAG) = 1;
    face_opponent(fighter);
    if (also_78) *B(fighter + 78) = *B(fighter + F_TOWARDS);
    ARG(0) = fighter; then(c);
    RETURN(1);
}
SFA_FUNC(088F7DC4, object_start_235_78) { special_start_then(c, 0, 1, f_0886DB94); }
SFA_FUNC(08909924, object_start_235_2)  { special_start_then(c, 2, 0, f_0886DB94); }
SFA_FUNC(08909B68, object_start_235_5)  { special_start_then(c, 5, 0, f_0886DBE8); }

SFA_FUNC(08962EA8, object_start_0_db94c) { special_start_then(c, 0, 0, f_0886DB94); }
SFA_FUNC(089735A0, object_start_1_696)   { special_start_unflagged(c, 1, 0, 1, f_0886DB94); }

/* (fighter): with a 0x1F partner (+600), +251 clear and a special allowed: special 0 unflagged, facing
   the opponent; 1 then, else 0. */
SFA_FUNC(0898EAC4, object_start_600) {
    gaddr fighter = ARG(0);
    if (*W(fighter + 600) == 0 || S8(fighter + F_251) != 0 || !special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    face_opponent(fighter);
    *B(fighter + F_SPECIAL) = 0; *B(fighter + F_SPECIAL_FLAG) = 0;
    RETURN(1);
}

/* (fighter): with a choice made (+386) and a special allowed: special 5 flagged, facing the opponent,
   and the kick's strength, whose answer it gives; else 0. */
SFA_FUNC(0899F0F8, object_start_386_5) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CHOICE) == 0 || !special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    face_opponent(fighter);
    *B(fighter + F_SPECIAL) = 5; *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_0886DBE8(c);
}

/* ---- specials that answer 0 when they start; supers from a full gauge ------------------------------ */

#define F_GAUGE_366    366           /* s16: the super gauge, full from 144 */
#define F_SUPER_LEVEL  552

/* (fighter, n): when a special may start: special n flagged, facing the opponent, +196 .. +199 cleared,
   then `then`, answering 0; 1 when it may not start. */
static void special_start_answer_0(Cpu *c, GuestFunc then) {
    gaddr fighter = ARG(0);
    uint8_t n = (uint8_t)ARG(1);
    if (!special_may_start(c)) { RETURN(1); return; }
    *B(fighter + F_SPECIAL) = n;
    special_state(fighter);
    face_opponent(fighter);
    for (int i = 0; i < 4; i++) *B(fighter + 196 + i) = 0;
    *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; then(c);
    RETURN(0);
}
SFA_FUNC(08934FCC, object_start_inv_dbe8) { special_start_answer_0(c, f_0886DBE8); }
SFA_FUNC(08935598, object_start_inv_db94) { special_start_answer_0(c, f_0886DB94); }

/* A super on the ground: state 1 / 0 / 8 / 0, move n facing the opponent, strength 2 and level 2. */
static void super_state(gaddr fighter, uint8_t n) {
    *B(fighter + F_STATE) = 1; *B(fighter + F_STATE + 1) = 0;
    *B(fighter + F_STATE + 2) = 8; *B(fighter + F_STATE + 3) = 0;
    *B(fighter + F_SPECIAL) = n;
    face_opponent(fighter);
    *B(fighter + 194) = 2;
    *B(fighter + F_SUPER_LEVEL) = 2;
}

/* (fighter): with no choice made, a full gauge, +0x33D set and a start allowed on the ground: super
   0xE (not flagged); 1 then, else 0. */
SFA_FUNC(08983E64, object_super_e) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CHOICE) != 0 || S16(fighter + F_GAUGE_366) < 144 || S8(fighter + 0x33D) == 0) { RETURN(0); return; }
    ARG(0) = fighter; f_0886C6EC(c);
    if (c->r[2] == 0) { RETURN(0); return; }
    super_state(fighter, 0xE);
    RETURN(1);
}

/* (fighter): with no choice made, a full gauge (as unsigned) and a start allowed on the ground: super
   0xA flagged; 1 then, else 0. */
SFA_FUNC(089B0FF4, object_super_a) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CHOICE) != 0 || (int32_t)*H(fighter + F_GAUGE_366) < 144) { RETURN(0); return; }
    ARG(0) = fighter; f_0886C6EC(c);
    if (c->r[2] == 0) { RETURN(0); return; }
    super_state(fighter, 0xA);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    RETURN(1);
}

void f_089238A0(Cpu *c);   /* (fighter) */

/* Special n flagged, facing the opponent, +196 .. +199 cleared. */
static void special_start_clear_196(gaddr fighter, uint8_t n) {
    special_state(fighter);
    *B(fighter + F_SPECIAL) = n;
    *B(fighter + F_SPECIAL_FLAG) = 1;
    face_opponent(fighter);
    for (int i = 0; i < 4; i++) *B(fighter + 196 + i) = 0;
}

/* (fighter): when a special may start: special 1 (as above) and the punch's strength; 1 then, else 0. */
SFA_FUNC(08918DA0, object_start_1_196) {
    gaddr fighter = ARG(0);
    if (!special_may_start(c)) { RETURN(0); return; }
    special_start_clear_196(fighter, 1);
    ARG(0) = fighter; f_0886DB94(c);
    RETURN(1);
}

/* (fighter, n): with a choice not below 0 and a special allowed: special 3, +0x3A6 = n, 0x089238A0 and
   the start that keeps the strength clear (0x08920EB4); 1 then, else 0. */
SFA_FUNC(08920B34, object_start_3a6) {
    gaddr fighter = ARG(0);
    uint8_t n = (uint8_t)ARG(1);
    if (S8(fighter + F_CHOICE) < 0 || !special_may_start(c)) { RETURN(0); return; }
    *B(fighter + F_SPECIAL) = 3;
    *B(fighter + F_PUNCH_MISSES) = n;
    ARG(0) = fighter; f_089238A0(c);
    ARG(0) = fighter; f_08920EB4(c);
    RETURN(1);
}

SFA_FUNC(0892AD04, object_start_0_db94b) { special_start_then(c, 0, 0, f_0886DB94); }

/* (fighter): when a special may start: special 0xD (as above), answering 0; 1 when it may not. */
SFA_FUNC(08935064, object_start_d_inv) {
    gaddr fighter = ARG(0);
    if (!special_may_start(c)) { RETURN(1); return; }
    special_start_clear_196(fighter, 0xD);
    RETURN(0);
}

/* (fighter): when a special may start: special 0xD flagged, facing the opponent; 1 then, else 0. */
SFA_FUNC(08909CBC, object_start_bf84) {
    gaddr fighter = ARG(0);
    if (!special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL) = 0xD;
    *B(fighter + F_SPECIAL_FLAG) = 1;
    face_opponent(fighter);
    RETURN(1);
}

/* (fighter): with a choice not below 0 and a special allowed: special n flagged, facing the opponent,
   then `then`; 1 then, else 0. */
static void special_by_choice(Cpu *c, uint8_t n, GuestFunc then) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CHOICE) < 0 || !special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL) = n;
    *B(fighter + F_SPECIAL_FLAG) = 1;
    face_opponent(fighter);
    ARG(0) = fighter; then(c);
    RETURN(1);
}
SFA_FUNC(089B0CD4, object_start_386_2) { special_by_choice(c, 2, f_0886DB94); }
SFA_FUNC(089B0D64, object_start_386_3) { special_by_choice(c, 3, f_0886DBE8); }

/* ---- specials started without their flag; the inputs kept for a command ---------------------------- */

void f_089439DC(Cpu *c);   /* (fighter, kind) */

/* (fighter, kind): when a special may start: special state and 0x089439DC (fighter, kind); 1 then. */
static void special_state_then_439dc(Cpu *c, uint32_t kind) {
    gaddr fighter = ARG(0);
    if (!special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    ARG(0) = fighter; ARG(1) = kind; f_089439DC(c);
    RETURN(1);
}
SFA_FUNC(0894371C, start_7_kind_4) { special_state_then_439dc(c, 4); }
SFA_FUNC(08943780, start_7_kind_5) { special_state_then_439dc(c, 5); }

/* (fighter): when a special may start: special 0 unflagged, facing the opponent; 1 then, else 0. */
SFA_FUNC(089842B8, start_7_facing) {
    gaddr fighter = ARG(0);
    if (!special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    face_opponent(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 0; *B(fighter + F_SPECIAL) = 0;
    RETURN(1);
}

/* (fighter): when a special may start: special 0 facing the opponent (its flag left as it is) and the
   punch's strength; 1 then, else 0. */
SFA_FUNC(08909820, start_7_punch) {
    gaddr fighter = ARG(0);
    if (!special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL) = 0;
    face_opponent(fighter);
    ARG(0) = fighter; f_0886DB94(c);
    RETURN(1);
}

#define F_PUNCH_MISSES_3BC 0x3BC    /* s8 */

/* (fighter): strength and flag cleared; unless all three punches are pressed, its +0x3BC counted when
   its command is not in. */
SFA_FUNC(0893D900, punch_reset_3BC) {
    gaddr fighter = ARG(0);
    uint32_t keys = (uint32_t)(int32_t)(int16_t)(*H(fighter + F_PRESSED) | *H(fighter + 762)) & 0x70;
    *B(fighter + F_STRENGTH_194) = 0; *B(fighter + F_SPECIAL_FLAG) = 0;
    if (keys == 0x70) return;
    ARG(0) = fighter; f_08869FEC(c);
    ARG(0) = fighter + 0x3B8;
    if (c->r[2] == 0) *B(fighter + F_PUNCH_MISSES_3BC) = (uint8_t)(S8(fighter + F_PUNCH_MISSES_3BC) + 1);
}

/* (fighter): the words +0x350 .. +0x35C, +0x368 .. +0x37C and +0x388 .. +0x38C cleared. */
SFA_FUNC(0898C5DC, clear_350_to_38C) {
    gaddr fighter = ARG(0);
    static const uint16_t at[12] = { 0x350, 0x354, 0x368, 0x36C, 0x358, 0x35C, 0x370, 0x374, 0x378, 0x37C, 0x388, 0x38C };
    for (int i = 0; i < 12; i++) *W(fighter + at[i]) = 0;
}

/* (fighter): with few shots out (none, or under two with +251) and a special allowed: special 7
   flagged, facing the opponent, +196 cleared, and the punch's strength; 1 then, else 0. */
SFA_FUNC(0897C11C, object_start_few_7) {
    gaddr fighter = ARG(0);
    uint32_t shots = *B(fighter + F_SHOTS_OUT);
    int few = S8(fighter + F_251) != 0 ? (int32_t)shots < 2 : shots == 0;
    if (!few || !special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL) = 7; *B(fighter + F_SPECIAL_FLAG) = 1;
    face_opponent(fighter);
    *B(fighter + 196) = 0;
    ARG(0) = fighter; f_0886DB94(c);
    RETURN(1);
}

#define F_REACH_508    508           /* s16 */
#define F_HEAVY_282    282

/* (fighter, out): the strength it attacks with (5, 6, 7 into out; 7 also sets +282): a person's by the
   punches pressed (0x10, 0x20, else 0x40); the computer's, against an opponent on the ground nearer
   than 0x70, by the opponent crouching (6 nearer than 0x50) or not (5, or 7 at an odd distance); 1 with
   one picked, else 0. a3 is left as the opponent. */
SFA_FUNC(08974620, fighter_pick_strength) {
    gaddr fighter = ARG(0), out = ARG(1), other = *W(fighter + 92);
    ARG(3) = other;
    if (S8(fighter + 373) == 0) {
        uint32_t keys = *H(fighter + F_PRESSED);
        if (!(keys & 0x70)) { RETURN(0); return; }
        if (keys & 0x10) *B(out) = 5;
        else if (keys & 0x20) *B(out) = 6;
        else { *B(out) = 7; *B(fighter + F_HEAVY_282) = 1; }
        RETURN(1);
        return;
    }
    int32_t reach = S16(fighter + F_REACH_508);
    if (S8(other + 73) != 0 || reach >= 112) { RETURN(0); return; }
    if (S8(other + 696) == 0) {
        if (reach & 1) { *B(out) = 7; *B(fighter + F_HEAVY_282) = 1; }
        else *B(out) = 5;
        RETURN(1);
    } else if (reach < 80) { *B(out) = 6; RETURN(1); }
    else RETURN(0);
}

SFA_FUNC(0890FF18, object_start_s1_3) { special_start_then(c, 3, 0, f_0886DBE8); }
SFA_FUNC(089101D4, object_start_s1_9) { special_start_then(c, 9, 0, f_0886DB94); }

/* (fighter): when a special may start: special n (+196 .. +199 cleared) and `then`; 1 then, else 0. */
static void special_clear_196_then(Cpu *c, uint8_t n, GuestFunc then) {
    gaddr fighter = ARG(0);
    if (!special_may_start(c)) { RETURN(0); return; }
    special_start_clear_196(fighter, n);
    ARG(0) = fighter; then(c);
    RETURN(1);
}
SFA_FUNC(08918E20, object_start_196_2) { special_clear_196_then(c, 2, f_0886DB94); }
SFA_FUNC(08918EA4, object_start_196_a) { special_clear_196_then(c, 0xA, f_0886DBE8); }

/* (fighter): strength and +193 cleared; unless all three punches are pressed, +193 counted when its
   command is not in. */
SFA_FUNC(089633BC, punch_strength_reset) {
    gaddr fighter = ARG(0);
    uint32_t keys = (*H(fighter + F_PRESSED) | *H(fighter + 762)) & 0xFFFF & 0x70;
    *B(fighter + 193) = 0; *B(fighter + F_STRENGTH_194) = 0;
    if (keys == 0x70) return;
    ARG(0) = fighter; f_08869FEC(c);
    if (c->r[2] == 0) *B(fighter + 193) = (uint8_t)(S8(fighter + 193) + 1);
}

/* ---- supers that throw from a third of the meter --------------------------------------------------- */

void f_0899311C(Cpu *c); void f_0898EFC4(Cpu *c); void f_08999428(Cpu *c); void f_08994834(Cpu *c);

/* (fighter): with no choice made and a third of the gauge (0x30), when `near` and a start on the ground
   allow it: super 0x11 flagged, facing the opponent, +196 .. +199 cleared, 0x0886D2EC and `thrown`;
   whether it started. */
static void super_throw(Cpu *c, GuestFunc near, GuestFunc thrown) {
    gaddr fighter = ARG(0);
    int ok = S8(fighter + F_CHOICE) == 0 && S16(fighter + F_GAUGE_366) >= 48
             && ask(c, near, fighter) != 0 && ask(c, f_0886C6EC, fighter) != 0;
    if (ok) {
        *B(fighter + F_STATE) = 1; *B(fighter + F_STATE + 1) = 0; *B(fighter + F_STATE + 2) = 8; *B(fighter + F_STATE + 3) = 0;
        *B(fighter + F_SPECIAL) = 0x11;
        *B(fighter + F_SPECIAL_FLAG) = 1;
        face_opponent(fighter);
        for (int i = 0; i < 4; i++) *B(fighter + 196 + i) = 0;
        ask(c, f_0886D2EC, fighter);
        ask(c, thrown, fighter);
    }
    RETURN((uint32_t)ok);
}
SFA_FUNC(0898EEFC, super_throw_8eefc) { super_throw(c, f_0899311C, f_0898EFC4); }
SFA_FUNC(0899476C, super_throw_9476c) { super_throw(c, f_08999428, f_08994834); }

/* ---- special 8 facing either way, starts by choice, the partner thrown ----------------------------- */

void f_088F78F0(Cpu *c);
void f_0886C380(Cpu *c);   /* (fighter): 1 when it may start */
void f_0891523C(Cpu *c); void f_089151D0(Cpu *c); void f_0899EDE0(Cpu *c); void f_0899EE54(Cpu *c);
void f_089A3678(Cpu *c); void f_089A36EC(Cpu *c); void f_0899302C(Cpu *c); void f_08999338(Cpu *c);

/* (fighter): when a special may start: special 8 unflagged, facing the opponent, +78 the other way (or
   the same way), and 0x088F78F0; 1 then, else 0. */
static void special_8_facing(Cpu *c, int same) {
    gaddr fighter = ARG(0);
    if (!special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    face_opponent(fighter);
    *B(fighter + F_SPECIAL) = 8;
    *B(fighter + 78) = same ? *B(fighter + F_FACING) : (uint8_t)(*B(fighter + F_FACING) ^ 1);
    ARG(0) = fighter; f_088F78F0(c);
    RETURN(1);
}
SFA_FUNC(088F7878, move8_away)   { special_8_facing(c, 0); }
SFA_FUNC(088F7950, move8_toward) { special_8_facing(c, 1); }

/* (fighter): when 0x0886C380 lets it, `plain` with no choice made (0), else `other`; 0 when not let,
   else 1 (with `one`) or what the start gives. */
static void start_by_choice(Cpu *c, GuestFunc plain, GuestFunc other, int one) {
    gaddr fighter = ARG(0);
    f_0886C380(c);
    if (c->r[2] == 0) { RETURN(0); return; }
    int32_t choice = S8(fighter + F_CHOICE);
    ARG(0) = fighter; (choice != 0 ? other : plain)(c);
    if (one) RETURN(1);
}
SFA_FUNC(08915168, start_by_choice_15168) { start_by_choice(c, f_0891523C, f_089151D0, 1); }
SFA_FUNC(0899ED7C, start_by_choice_9ed7c) { start_by_choice(c, f_0899EDE0, f_0899EE54, 0); }
SFA_FUNC(089A3614, start_by_choice_a3614) { start_by_choice(c, f_089A3678, f_089A36EC, 0); }

/* (object): its 0x1F partner (+600) thrown into state 1 / 0 / 8 / 7 with special 0x11 flagged, facing the
   opponent, +196 .. +199 = 0, -1, 0, 0; then `then` (object, 0x500). */
static void throw_partner(Cpu *c, GuestFunc then) {
    gaddr object = ARG(0), partner = *W(object + 600);
    *B(partner + F_STATE) = 1; *B(partner + F_STATE + 1) = 0; *B(partner + F_STATE + 2) = 8; *B(partner + F_STATE + 3) = 7;
    *B(partner + F_SPECIAL) = 0x11;
    *B(partner + F_SPECIAL_FLAG) = 1;
    face_opponent(partner);
    *B(partner + 196) = 0; *B(partner + 197) = 0xFF; *B(partner + 198) = 0; *B(partner + 199) = 0;
    ARG(2) = 0xFFFFFFFFu; ARG(3) = 1;
    ARG(0) = object; ARG(1) = 0x500; then(c);
}
SFA_FUNC(0898EFC4, throw_owner_8efc4) { throw_partner(c, f_0899302C); }
SFA_FUNC(08994834, throw_owner_94834) { throw_partner(c, f_08999338); }

SFA_FUNC(088F2FF0, object_start_235_db94) { special_start_then(c, 0, 0, f_0886DB94); }
SFA_FUNC(08901B0C, object_start_235_dbe8) { special_start_then(c, 0, 0, f_0886DBE8); }

void f_089A536C(Cpu *c);   /* (fighter) */

/* (fighter): when a special may start: 0x089A536C, special n flagged facing the opponent, then `then`,
   whose answer it gives; else 0. */
static void special_536c_then(Cpu *c, uint8_t n, GuestFunc then) {
    gaddr fighter = ARG(0);
    if (!special_may_start(c)) { RETURN(0); return; }
    ask(c, f_089A536C, fighter);
    special_state(fighter);
    *B(fighter + F_SPECIAL) = n; *B(fighter + F_SPECIAL_FLAG) = 1;
    face_opponent(fighter);
    ask(c, then, fighter);
}
SFA_FUNC(089A32D8, object_start_536c_5) { special_536c_then(c, 5, f_0886DBE8); }
SFA_FUNC(089A3358, object_start_536c_6) { special_536c_then(c, 6, f_0886DB94); }

SFA_FUNC(089B0BD4, object_start_s1_0) { special_start_then(c, 0, 0, f_0886DB94); }
SFA_FUNC(089B0C54, object_start_s1_1) { special_start_then(c, 1, 0, f_0886DBE8); }
SFA_FUNC(0890645C, object_start_s1_2) { special_start_then(c, 2, 0, f_0886DBE8); }

/* ---- specials that start in one shape: special n flagged, facing the opponent, then `then` --------- */

/* As special_start_then, with +196 cleared. */
static void special_start_then_196(Cpu *c, uint8_t n, GuestFunc then) {
    gaddr fighter = ARG(0);
    if (!special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL) = n; *B(fighter + F_SPECIAL_FLAG) = 1;
    *B(fighter + 196) = 0;
    face_opponent(fighter);
    ARG(0) = fighter; then(c);
    RETURN(1);
}
SFA_FUNC(0892630C, object_start_0892630c) { special_start_then(c, 3, 0, f_0886DBE8); }
SFA_FUNC(089300C8, object_start_089300c8) { special_start_then(c, 4, 0, f_0886DB94); }
SFA_FUNC(0895C654, object_start_0895c654) { special_start_then(c, 2, 0, f_0886DBE8); }
SFA_FUNC(0895C7A8, object_start_0895c7a8) { special_start_then(c, 3, 0, f_0886DBE8); }
SFA_FUNC(0895C8BC, object_start_0895c8bc) { special_start_then(c, 5, 0, f_0886DB94); }
SFA_FUNC(089676BC, object_start_089676bc) { special_start_then(c, 4, 0, f_0886DB94); }
SFA_FUNC(08967740, object_start_08967740) { special_start_then(c, 5, 0, f_0886DBE8); }
SFA_FUNC(089677C4, object_start_089677c4) { special_start_then(c, 6, 0, f_0886DB94); }
SFA_FUNC(089678D0, object_start_089678d0) { special_start_then(c, 8, 0, f_0886DB94); }
SFA_FUNC(0898EB44, object_start_0898eb44) { special_start_then(c, 2, 0, f_0886DBE8); }
SFA_FUNC(0898EBC8, object_start_0898ebc8) { special_start_then(c, 4, 0, f_0886DB94); }
SFA_FUNC(0898EC9C, object_start_0898ec9c) { special_start_then(c, 12, 0, f_0886DBE8); }
SFA_FUNC(08994290, object_start_08994290) { special_start_then(c, 2, 0, f_0886DBE8); }
SFA_FUNC(089943C4, object_start_089943c4) { special_start_then(c, 5, 0, f_0886DB94); }
SFA_FUNC(0897C1DC, object_start_0897c1dc) { special_start_then_196(c, 6, f_0886DBE8); }
SFA_FUNC(089A5E18, object_start_089a5e18) { special_start_then_196(c, 4, f_0886DB94); }
SFA_FUNC(089A61C4, object_start_089a61c4) { special_start_then_196(c, 6, f_0886DB94); }

/* ---- specials that start when allowed, by the sign of the choice -------------------------------- */

void f_0886DB94(Cpu *c);   /* (fighter): the strength from the punches */
void f_0886DBE8(Cpu *c);   /* (fighter): the strength from the kicks */

enum { ANY_CHOICE, CHOICE_MADE, NO_CHOICE };

/* (fighter): when its choice allows it and a special may start, special `special` at once facing the
   opponent (hit-stop or +196 .. +199 cleared as asked) and `strength_from`; 1 then, else 0. */
static void special_when_allowed(Cpu *c, int need, uint32_t special, int clear_123, int clear_196, GuestFunc strength_from) {
    gaddr fighter = ARG(0);
    int allowed = need == ANY_CHOICE || (need == CHOICE_MADE ? S8(fighter + F_CHOICE) >= 0 : S8(fighter + F_CHOICE) < 0);
    if (!allowed || !special_may_start(c)) { RETURN(0); return; }
    special_state(fighter);
    *B(fighter + F_SPECIAL) = (uint8_t)special;
    *B(fighter + F_SPECIAL_FLAG) = 1;
    face_opponent(fighter);
    if (clear_123) *B(fighter + 123) = 0;
    if (clear_196) { *B(fighter + 199) = 0; *B(fighter + 198) = 0; *B(fighter + 197) = 0; *B(fighter + 196) = 0; }
    ARG(0) = fighter; strength_from(c);
    RETURN(1);
}
SFA_FUNC(08901B7C, object_start_386_set_1) { special_when_allowed(c, CHOICE_MADE, 1, 1, 0, f_0886DBE8); }
SFA_FUNC(08901CC4, object_start_386_neg_3) { special_when_allowed(c, NO_CHOICE, 3, 0, 0, f_0886DB94); }
SFA_FUNC(08906350, object_start_1_dbe8)    { special_when_allowed(c, ANY_CHOICE, 1, 0, 0, f_0886DBE8); }
SFA_FUNC(08910154, object_start_1_dbe8b)   { special_when_allowed(c, ANY_CHOICE, 1, 0, 0, f_0886DBE8); }
SFA_FUNC(08914CB8, object_start_0_db94)    { special_when_allowed(c, ANY_CHOICE, 0, 0, 0, f_0886DB94); }
SFA_FUNC(08918D20, object_start_0_196)     { special_when_allowed(c, ANY_CHOICE, 0, 0, 1, f_0886DB94); }


void f_0886469C(Cpu *c);
void f_08864740(Cpu *c);

/* (fighter): 1 when its +386 passes (`any_set`: is clear; otherwise: is not above zero) and its
   +366 is at least `least`, else 0 (a1 and a0 left as the original leaves them). */
static void fighter_ready(Cpu *c, int any_set, int32_t least) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    if (any_set ? c->r[5] != 0 : (int32_t)c->r[5] > 0) { c->r[2] = 0; return; }
    ARG(0) = (int32_t)S16(f + 366) < least;
    c->r[2] = ARG(0) == 0;
}

/* (fighter): 1 when its +386 is clear and its +366, as an unsigned half-word, is at least 48. */
static void fighter_ready_u48(Cpu *c) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    if (c->r[5] != 0) { c->r[2] = 0; return; }
    ARG(0) = (int32_t)(uint32_t)*H(f + 366) < 48;
    c->r[2] = ARG(0) == 0;
}

SFA_FUNC(08920F64, fighter_free_b) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386);
    if ((int32_t)ARG(1) >= 0) {
        ARG(0) = *B(f + 536);
        if (ARG(0) == 0) { c->r[2] = 1; return; }
    }
    c->r[2] = 0;
}

SFA_FUNC(08973BB0, fighter_ready_48_b) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386);
    c->r[2] = 0;
    if (ARG(1) != 0) return;
    ARG(0) = (uint32_t)S16(f + 366);
    c->r[2] = (int32_t)ARG(0) >= 48;
}

/* (fighter): 1 when its +386 is not below zero and its +254 is set, else 0. */
SFA_FUNC(0893DD08, fighter_free_254) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386);
    if ((int32_t)ARG(1) >= 0) {
        ARG(0) = (uint32_t)S8(f + 254);
        if (ARG(0) != 0) { c->r[2] = 1; return; }
    }
    c->r[2] = 0;
}

SFA_FUNC(08930564, fighter_ready_48_g) { fighter_ready(c, 1, 48); }

/* (fighter): 1 when its +386 is clear and its +366 is exactly 0x90, else 0. */
SFA_FUNC(089679C0, fighter_at_90) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386);
    c->r[2] = 0;
    if (ARG(1) != 0) return;
    ARG(0) = (uint32_t)S16(f + 366);
    if (ARG(0) != 0x90) return;
    c->r[2] = 1;
}

SFA_FUNC(0899F2FC, fighter_ready_48_k) { fighter_ready(c, 1, 48); }

SFA_FUNC(0899F328, fighter_ready_144) { fighter_ready(c, 1, 144); }

/* (fighter): 0 when its +386 is below zero; otherwise 1 when its +251 is set or its +542 is clear. */
SFA_FUNC(088F333C, fighter_free_251_or_not_542) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386);
    c->r[2] = 0;
    if ((int32_t)ARG(1) < 0) return;
    ARG(1) = (uint32_t)S8(f + 251);
    if (ARG(1) != 0) { c->r[2] = 1; return; }
    ARG(0) = (uint32_t)S8(f + 542);
    if (ARG(0) != 0) return;
    c->r[2] = 1;
}

SFA_FUNC(0893DCD8, fighter_ready_u48_b) { fighter_ready_u48(c); }

/* (fighter): 1 when its +366 (unsigned) is at least 48 and its +536 is clear, else 0. */
SFA_FUNC(0893DC80, fighter_u48_and_not_536) {
    ARG(1) = (int32_t)(uint32_t)*H(ARG(0) + 366) < 48;
    if (ARG(1) != 0) { c->r[2] = 0; return; }
    ARG(0) = *B(ARG(0) + 536);
    c->r[2] = ARG(0) == 0;
}

/* (fighter): 1 when its +386 is clear, its +366 (unsigned) at least 48 and its +536 clear. */
SFA_FUNC(0893DC44, fighter_ready_u48_536) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386);
    if (ARG(1) != 0) { c->r[2] = 0; return; }
    ARG(1) = (int32_t)(uint32_t)*H(f + 366) < 48;
    if (ARG(1) != 0) { c->r[2] = 0; return; }
    ARG(0) = *B(f + 536);
    c->r[2] = ARG(0) == 0;
}

/* (fighter): 0x0886469C when its +696 is clear, else 0x08864740 (0x20 frame). */
SFA_FUNC(0894CC08, by_696) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 696);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) { f_0886469C(c); }
    else { f_08864740(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): unless its +373 is set, when its +760 has any of bits 4..9, +193 becomes 1 if any of
   bits 7..9 is among them, else 0. */
SFA_FUNC(0897536C, fighter_193_from_760) {
    ARG(1) = (uint32_t)S8(ARG(0) + 373);
    if (ARG(1) != 0) return;
    ARG(1) = *H(ARG(0) + 760);
    ARG(2) = ARG(1) & 0x3F0u;
    ARG(1) &= 0x380u;
    if (ARG(2) == 0) return;
    int high = ARG(1) != 0;
    *B(ARG(0) + 193) = high ? 1 : 0;
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886DDCC(Cpu *c);

/* (obj): steps (1, 0, 7, 3), +236 = 12, +656 cleared, its owner's (+92) +235 = 1. */
SFA_FUNC(0895C9D0, obj_steps_1073_12) {
    ARG(1) = *W(ARG(0) + 92);
    *B(ARG(0) + 4) = 1; *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 7;
    *B(ARG(0) + 7) = 3;
    *B(ARG(0) + 236) = 12;
    *B(ARG(0) + 656) = 0;
    *B(ARG(1) + 235) = 1;
}

/* (fighter): its +82 count one down; at zero +7 = 5 and 0x088616EC (fighter, 0x1D) (0x20 frame). */
SFA_FUNC(08975284, count_82_then_step_5_616ec) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1u;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if (ARG(1) == 0) {
        *B(ARG(0) + 7) = 5;
        ARG(1) = 0x1D;
        f_088616EC(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(08975EE8, by_62004_h) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    ARG(0) = c->r[16];
    if (c->r[2] != 0) { f_0886469C(c); }
    else { f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with bit 7 of its +75 (landed), +7 = 3, +282 cleared and 0x088616EC (fighter, 2);
   otherwise 0x08861848 (0x20 frame). */
SFA_FUNC(089747D4, landed7_step_3_then_616ec) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75) & 0x80u;
    *W(c->r[29] + 16) = c->r[31];
    int landed = ARG(1) != 0;
    ARG(1) = 3;
    if (landed) {
        *B(ARG(0) + 7) = 3;
        *B(ARG(0) + 282) = 0;
        ARG(1) = 2;
        f_088616EC(c);
    } else {
        f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): the high byte of its +82 counts down 0x100 at a time; once it is spent its +7 goes one
   up; then 0x0886DDCC (0x20 frame). */
SFA_FUNC(08976418, count_82_high_then_step_up) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[31];
    ARG(2) = ARG(1) & 0xFF00u;
    ARG(1) -= 0x100;
    if (ARG(2) != 0) {
        *H(ARG(0) + 82) = (uint16_t)ARG(1);
        f_0886DDCC(c);
    } else {
        ARG(2) = *B(ARG(0) + 7) + 1u;
        *B(ARG(0) + 7) = (uint8_t)ARG(2);
        f_0886DDCC(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886DEC8(Cpu *c);

static void frame_out(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }
static void frame_s0_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848, then when its +77 is set, +77 cleared and +7 one up; then 0x0886DEC8 (0x20 frame). */
SFA_FUNC(08974F0C, f61848_if_77_up_dec8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16];
    f_0886DEC8(c);
    frame_s0_out(c);
}

/* (fighter): 0 when its +386 is below zero; else +0x3A6 = 2 when +497 is set (cleared when not), one
 * more when +193 is set; 1 returned. */
SFA_FUNC(08920F8C, fighter_3a6_level) {
    ARG(1) = (uint32_t)S8(ARG(0) + 386);
    int negative = (int32_t)ARG(1) < 0;
    ARG(1) = ARG(0) + 0x3A0;
    if (negative) { c->r[2] = 0; return; }
    *B(ARG(1) + 6) = 0;
    ARG(2) = (uint32_t)S8(ARG(0) + 497);
    int clear = ARG(2) == 0;
    if (!clear) *B(ARG(1) + 6) = 2;
    ARG(0) = (uint32_t)S8(ARG(0) + 193);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(ARG(1) + 6) + 1;
        *B(ARG(1) + 6) = (uint8_t)ARG(0);
    }
    c->r[2] = 1;
}

/* (fighter): whether its +366 (unsigned) is at least 144 when +430 is set; else 0 when +386 is set,
 * otherwise whether +366 is at least 48. */
SFA_FUNC(08920FD4, fighter_366_by_430) {
    ARG(1) = (uint32_t)S8(ARG(0) + 430);
    if (ARG(1) != 0) {
        ARG(0) = (uint32_t)S16(ARG(0) + 366) & 0xFFFF;
        ARG(0) = (int32_t)ARG(0) < 144;
        c->r[2] = ARG(0) != 0 ? 0 : 1;
        return;
    }
    ARG(1) = (uint32_t)S8(ARG(0) + 386);
    if (ARG(1) != 0) { c->r[2] = 0; return; }
    ARG(0) = (uint32_t)S16(ARG(0) + 366) & 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < 48;
    c->r[2] = ARG(0) != 0 ? 0 : 1;
}

/* (fighter): when bit 7 of its +75 is set, step 3, turned round (+11) and 0x088616EC (fighter, 2);
 * else 0x08861848 (0x20 frame). */
SFA_FUNC(08974708, turn_step_3_by_75_high) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) &= 0x80;
    if (ARG(1) == 0) { f_08861848(c); frame_out(c); return; }
    ARG(1) = *B(ARG(0) + 11);
    ARG(2) = 3;
    *B(ARG(0) + 7) = 3;
    ARG(1) ^= 1;
    *B(ARG(0) + 11) = (uint8_t)ARG(1);
    ARG(1) = 2;
    f_088616EC(c);
    frame_out(c);
}



void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_08978890(Cpu *c);
void f_0899302C(Cpu *c);

static void frame_out_tails445(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails445(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (a, b): b's steps set to 1, 0, 7, 0 with +236 = 11, +645 = 1, +127 = 12; +502 and +235 of both
 * cleared, a's +127 = 16. */
static void throw_steps_b_leaf(Cpu *c) {
    c->r[6] = 1;
    *B(ARG(1) + 4) = 1;
    c->r[6] = 7;
    *B(ARG(1) + 5) = 0;
    *B(ARG(1) + 6) = 7;
    c->r[6] = 0xB;
    *B(ARG(1) + 7) = 0;
    c->r[7] = 1;
    *B(ARG(1) + 236) = 0xB;
    *B(ARG(1) + 645) = 1;
    *B(ARG(1) + 502) = 0;
    *B(ARG(1) + 235) = 0;
    *B(ARG(0) + 502) = 0;
    c->r[6] = 0x10;
    *B(ARG(0) + 235) = 0;
    *B(ARG(0) + 127) = 0x10;
    ARG(0) = 0xC;
    *B(ARG(1) + 127) = 0xC;
}

SFA_FUNC(08909F1C, throw_steps_b) { throw_steps_b_leaf(c); }

/* (fighter): with +430 set, whether +366 (unsigned) is at least 144; else 0 when +386 is 1, otherwise
 * whether +366 is at least 48. */
SFA_FUNC(08921028, fighter_366_by_430_b) {
    ARG(1) = (uint32_t)S8(ARG(0) + 430);
    if (ARG(1) != 0) {
        ARG(0) = (uint32_t)S16(ARG(0) + 366) & 0xFFFF;
        ARG(0) = (int32_t)ARG(0) < 144;
        c->r[2] = ARG(0) != 0 ? 0 : 1;
        return;
    }
    ARG(1) = (uint32_t)S8(ARG(0) + 386);
    c->r[2] = 1;
    if (ARG(1) == c->r[2]) { c->r[2] = 0; return; }
    ARG(0) = (uint32_t)S16(ARG(0) + 366) & 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < 48;
    if (ARG(0) != 0) c->r[2] = 0;
}

/* (fighter): when 0x08862004 says so, step 4 on its floor (y +22 from +132, +20 cleared) and
 * 0x088616EC (fighter, 6); else 0x08861848 (0x20 frame). */
SFA_FUNC(08975510, land_step_4_6_if_62004) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    int yes = c->r[2] != 0;
    ARG(0) = 4;
    if (yes) {
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 7) = 4;
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        *H(c->r[16] + 20) = 0;
        ARG(0) = c->r[16]; c->r[5] = 6; f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out_tails445(c);
}

/* (fighter): when its +77 is set, +7 one up, 0x088616EC (fighter, 0x19) and 0x0886DDCC; else 0x08978890 (0x20 frame). */
SFA_FUNC(089760F0, if_77_up_19_or_8890) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; f_08978890(c);
    } else {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x19;
        f_088616EC(c);
        ARG(0) = c->r[16]; f_0886DDCC(c);
    }
    frame_s0_out_tails445(c);
}

/* (fighter): its partner (+600) set to steps 1, 0, 7, 3 with +236 = 7, +235 cleared and facing (+11)
 * from its +697; then 0x0899302C (fighter, 0x400) (0x20 frame). */
SFA_FUNC(0898EC4C, partner_steps_then_302c) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 600);
    ARG(2) = 1;
    *B(ARG(1) + 4) = 1;
    *B(ARG(1) + 5) = 0;
    ARG(3) = 3;
    *B(ARG(1) + 6) = 7;
    *B(ARG(1) + 7) = 3;
    ARG(2) = 7;
    ARG(3) = (uint32_t)S8(ARG(1) + 697);
    *B(ARG(1) + 236) = 7;
    *B(ARG(1) + 235) = 0;
    *B(ARG(1) + 11) = (uint8_t)ARG(3);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x400;
    f_0899302C(c);
    frame_out_tails445(c);
}

/* (fighter): when bit 7 of its +75 is set, +7 one up, turned round (+11), +82 = 30 and 0x0886163C
 * (fighter, 0); else 0x08861848 (0x20 frame). */
SFA_FUNC(08975744, turn_up_82_30_by_75_high) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) &= 0x80;
    if (ARG(1) == 0) { f_08861848(c); frame_out_tails445(c); return; }
    ARG(1) = *B(ARG(0) + 7);
    ARG(2) = *B(ARG(0) + 11);
    ARG(1) += 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = ARG(2) ^ 1;
    ARG(2) = 0x1E;
    *B(ARG(0) + 11) = (uint8_t)ARG(1);
    *H(ARG(0) + 82) = 0x1E;
    ARG(1) = 0;
    f_0886163C(c);
    frame_out_tails445(c);
}

/* (fighter): step 9, pushed (+96 0x80000, +104 -0x8000), +282 = 1, +260 the byte for its +194 at
 * 0x08A9015C, then 0x088616EC (fighter, 0x25) (0x20 frame). */
SFA_FUNC(089758A4, step_9_push_260) {
    c->r[29] -= 0x20;
    ARG(1) = 9;
    *B(ARG(0) + 7) = 9;
    ARG(1) = 0x80000;
    ARG(2) = 0xFFFF8000u;
    *W(ARG(0) + 96) = 0x80000;
    *W(ARG(0) + 104) = 0xFFFF8000u;
    ARG(1) = 1;
    ARG(2) = (uint32_t)S8(ARG(0) + 194);
    *B(ARG(0) + 282) = 1;
    ARG(1) = ARG(2) + 0x08A9015Cu;
    ARG(2) = (uint32_t)S8(ARG(1));
    ARG(1) = 0x25;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 260) = (uint8_t)ARG(2);
    f_088616EC(c);
    frame_out_tails445(c);
}

/* (fighter): step 10, +73 = 1, thrown up (+100 0x40000, +104 and +96 cleared), +260 the byte for its
 * +194 at 0x08A9015F, then 0x088616EC (fighter, 0x26) (0x20 frame). */
SFA_FUNC(089758F8, step_10_rise_260) {
    c->r[29] -= 0x20;
    ARG(1) = 0xA;
    ARG(2) = 1;
    *B(ARG(0) + 7) = 0xA;
    *B(ARG(0) + 73) = 1;
    ARG(1) = 0x40000;
    *W(ARG(0) + 100) = 0x40000;
    ARG(1) = (uint32_t)S8(ARG(0) + 194);
    *W(ARG(0) + 104) = 0;
    ARG(2) = 0x08A9015Fu;
    *W(ARG(0) + 96) = 0;
    ARG(1) += ARG(2);
    ARG(2) = (uint32_t)S8(ARG(1));
    ARG(1) = 0x26;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 260) = (uint8_t)ARG(2);
    f_088616EC(c);
    frame_out_tails445(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886DDCC(Cpu *c);

static void frame_s0_out_tails446(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08862004; when it says so, +7 one up, it lands (y +22 its floor +132, +20 and +73
 * cleared) and 0x088616EC (fighter, k); else 0x08861848 (0x20 frame). Two copies. */
static void f2004_up_land_16ec_at(Cpu *c, uint32_t k, uint32_t b1, uint32_t b_else, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f_08862004(c);
    if (c->r[2] == 0) {
        ARG(0) = c->r[16]; c->r[31] = b_else; f_08861848(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        *H(c->r[16] + 20) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[5] = k; c->r[31] = b2; f_088616EC(c);
    }
    frame_s0_out_tails446(c);
}

/* (fighter): v0 = 1 when it stands free: +386 not below zero, steps 1, 1, 1, 1, +73 and +702 clear and
 * +112 not below zero; else v0 = 0. */
SFA_FUNC(0893DD30, stands_free) {
    ARG(1) = (uint32_t)S8(ARG(0) + 386);
    if ((int32_t)ARG(1) < 0) { c->r[2] = 0; return; }
    c->r[2] = 1;
    static const uint8_t steps[4] = { 4, 5, 6, 7 };
    for (int i = 0; i < 4; i++) {
        ARG(1) = *B(ARG(0) + steps[i]);
        if (ARG(1) != 1) { c->r[2] = 0; return; }
    }
    ARG(1) = (uint32_t)S8(ARG(0) + 73);
    if (ARG(1) != 0) { c->r[2] = 0; return; }
    ARG(1) = (uint32_t)S8(ARG(0) + 702);
    if (ARG(1) != 0) { c->r[2] = 0; return; }
    ARG(0) = (uint32_t)S16(ARG(0) + 112);
    if ((int32_t)ARG(0) < 0) c->r[2] = 0;
}

SFA_FUNC(089756E4, f2004_up_land_16ec_8) { f2004_up_land_16ec_at(c, 8, 0x089756F8u, 0x08975708u, 0x08975734u); }

/* (fighter): when its +76 is set, +7 one up and its speeds set (+100 -0x10000, +108 -0x8000, +104 and
 * +96 0); then 0x08861848 and 0x0886DDCC (0x20 frame). */
SFA_FUNC(08975F2C, if_76_up_speeds_ddcc) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xFFFF0000u;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0xFFFF8000u;
        *W(c->r[16] + 100) = 0xFFFF0000u;
        *W(c->r[16] + 108) = 0xFFFF8000u;
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 96) = 0;
    }
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails446(c);
}

/* (fighter): 0x08862004; when it says so, +7 one up, it lands (y +22 its floor +132, +20 and +73
 * cleared) and 0x08861848; then 0x0886DDCC (0x20 frame). */
SFA_FUNC(08975F88, f2004_up_land_ddcc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    if (c->r[2] == 0) {
        ARG(0) = c->r[16]; f_0886DDCC(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        *H(c->r[16] + 20) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; f_08861848(c);
        ARG(0) = c->r[16]; f_0886DDCC(c);
    }
    frame_s0_out_tails446(c);
}



void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0887C614(Cpu *c);

static void frame_s0_out_tails447(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08862004; when it says so, +7 one up, it lands (y +22 its floor +132; +20, +73 cleared)
 * and 0x0887C614; then 0x08861848 unless its +77 is set (0x20 frame). */
SFA_FUNC(08975AA4, f2004_land_unless_77_61848) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        *H(c->r[16] + 20) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; f_0887C614(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08861848(c); }
    frame_s0_out_tails447(c);
}

/* (fighter): 0x0886469C when bit 7 of its +75 is set; else, when its +77 is set, +77 cleared and
 * 0x0886B144 (fighter, 0x31), then 0x08861848 and 0x0886DDCC (0x20 frame). */
SFA_FUNC(089765AC, by_75_469c_or_b144_31) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; f_0886469C(c);
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) {
            *B(c->r[16] + 77) = 0;
            ARG(0) = c->r[16]; c->r[5] = 0x31; f_0886B144(c);
        }
        ARG(0) = c->r[16]; f_08861848(c);
        ARG(0) = c->r[16]; f_0886DDCC(c);
    }
    frame_s0_out_tails447(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_0886DDCC(Cpu *c);

static void frame_s0_out_tails449(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): when 0x0886A6D4 (fighter, k) says so, step s, turned round (+11), 0x088616EC (fighter, m)
 * and 0x0886DDCC; else step 0xB and 0x088616EC (fighter, 1) (0x20 frame). Two copies. */
static void a6d4_turn_or_step_b_at(Cpu *c, uint32_t k, uint32_t s, uint32_t m, uint32_t b1, uint32_t b_no, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = k; c->r[31] = b1; f_0886A6D4(c);
    int yes = c->r[2] != 0;
    ARG(0) = 0xB;
    if (!yes) {
        *B(c->r[16] + 7) = 0xB;
        ARG(0) = c->r[16]; c->r[5] = 1; c->r[31] = b_no; f_088616EC(c);
    } else {
        ARG(0) = *B(c->r[16] + 11);
        c->r[5] = s;
        *B(c->r[16] + 7) = (uint8_t)s;
        ARG(0) ^= 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[5] = m; c->r[31] = b2; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[31] = b3; f_0886DDCC(c);
    }
    frame_s0_out_tails449(c);
}

/* (fighter): unless its +77 is set, 0x08862004, and when that says so +7 one up, it lands (+73 cleared,
 * y +22 its floor +132, +20 cleared) and 0x088616EC (fighter, 0x48); else 0x08861848 (0x20 frame). */
SFA_FUNC(089752C0, unless_77_f2004_land_16ec_48) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; f_08862004(c);
        if (c->r[2] != 0) {
            ARG(0) = *B(c->r[16] + 7);
            c->r[5] = (uint32_t)S16(c->r[16] + 132);
            ARG(0) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *B(c->r[16] + 73) = 0;
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
            *H(c->r[16] + 20) = 0;
            ARG(0) = c->r[16]; c->r[5] = 0x48; f_088616EC(c);
            frame_s0_out_tails449(c);
            return;
        }
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails449(c);
}

SFA_FUNC(0897594C, a6d4_2f_turn_or_step_b) { a6d4_turn_or_step_b_at(c, 0x2F, 0xC, 0x27, 0x08975964u, 0x0897597Cu, 0x089759A4u, 0x089759ACu); }

SFA_FUNC(089759BC, a6d4_30_turn_or_step_b) { a6d4_turn_or_step_b_at(c, 0x30, 0xD, 0x19, 0x089759D4u, 0x089759ECu, 0x08975A14u, 0x08975A1Cu); }


void f_08861848(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_08978890(Cpu *c);

static void frame_out_tails451(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails451(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): when its +77 is set, +77 cleared, +7 one up, +104 = 0, +96 = 0x40000 against its way
 * (+11), 0x08861848 and 0x0886DDCC; else 0x08978890 (0x20 frame). Two copies. */
static void if_77_push_back_40000_at(Cpu *c, uint32_t b_else, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = b_else; f_08978890(c); frame_s0_out_tails451(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 77) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[16] + 104) = 0;
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = c->r[5] != 0 ? 0xFFFC0000u : 0x40000u;
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = b1; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f_0886DDCC(c);
    frame_s0_out_tails451(c);
}

/* (fighter): when its +77 is set, +7 one up, in the air (+73 = 1) and its speeds set (+100 0x50000,
 * +108 -0x6000, +104 0, +96 0x30000 its way); then 0x08861848 (0x20 frame). */
SFA_FUNC(089754A0, if_77_jump_50000_way) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) {
        ARG(1) = *B(ARG(0) + 7);
        ARG(2) = 0x50000;
        ARG(1) += 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        ARG(1) = 0xFFFFA000u;
        *W(ARG(0) + 100) = 0x50000;
        *W(ARG(0) + 108) = 0xFFFFA000u;
        ARG(1) = 1;
        *W(ARG(0) + 104) = 0;
        *B(ARG(0) + 73) = 1;
        ARG(2) = *B(ARG(0) + 11);
        ARG(1) = ARG(2) != 0 ? 0x30000u : 0xFFFD0000u;
        *W(ARG(0) + 96) = ARG(1);
        f_08861848(c);
    } else {
        f_08861848(c);
    }
    frame_out_tails451(c);
}

SFA_FUNC(08975BF8, if_77_push_back_40000) { if_77_push_back_40000_at(c, 0x08975C18u, 0x08975C50u, 0x08975C58u); }

SFA_FUNC(08976148, if_77_push_back_40000_b) { if_77_push_back_40000_at(c, 0x08976168u, 0x089761A0u, 0x089761A8u); }



void f_088616EC(Cpu *c);
void f_0886AE04(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886DEC8(Cpu *c);

static void frame_s0_out_tails452(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0886CA2C (fighter, 3), +262 = 1; then when 0x0886AE04 (fighter, 0x2A) says so, +7 = 2,
 * 0x088616EC (fighter, 0x2A) and 0x0886DEC8; else +7 one up and 0x088616EC (fighter, 0x2C) (0x20
 * frame). */
SFA_FUNC(08975E6C, ca2c_by_ae04_16ec_2a_2c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 3; f_0886CA2C(c);
    ARG(0) = 1;
    *B(c->r[16] + 262) = 1;
    ARG(0) = c->r[16]; c->r[5] = 0x2A; f_0886AE04(c);
    int no = c->r[2] == 0;
    ARG(0) = 2;
    if (!no) {
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16]; c->r[5] = 0x2A; f_088616EC(c);
        ARG(0) = c->r[16]; f_0886DEC8(c);
    } else {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x2C; f_088616EC(c);
    }
    frame_s0_out_tails452(c);
}



/* (fighter): v0 = 0 when it is in the air (+73) with bit 7 of its +386 set; else 1, with facing (+11)
 * and +78 from +697, +956 = 2 when its +497 is set (else 0) and one more when its +193 is set. */
SFA_FUNC(0893DBD4, face_697_set_956) {
    ARG(1) = (uint32_t)S8(ARG(0) + 73);
    if (ARG(1) != 0) {
        ARG(1) = (uint32_t)S8(ARG(0) + 386);
        if ((int32_t)ARG(1) < 0) { c->r[2] = 0; return; }
    }
    ARG(1) = (uint32_t)S8(ARG(0) + 697);
    ARG(2) = (uint32_t)S8(ARG(0) + 497);
    *B(ARG(0) + 11) = (uint8_t)ARG(1);
    ARG(3) = *B(ARG(0) + 11);
    ARG(1) = ARG(0) + 0x3B8;
    *B(ARG(0) + 78) = (uint8_t)ARG(3);
    if (ARG(2) != 0) { *B(ARG(1) + 4) = 2; }
    else *B(ARG(1) + 4) = 0;
    ARG(0) = (uint32_t)S8(ARG(0) + 193);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(ARG(1) + 4) + 1;
        *B(ARG(1) + 4) = (uint8_t)ARG(0);
    }
    c->r[2] = 1;
}


void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);

static void frame_out_tails454(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter): 0x0886469C when bit 7 of its +75 is set; else x (+16) by +96 its way (+11) and +96 by
 * +104 (both cleared once it is below zero), then 0x08861848 (0x20 frame). */
SFA_FUNC(08975A2C, by_75_469c_or_slow_slide_b) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) &= 0x80;
    if (ARG(1) != 0) { f_0886469C(c); frame_out_tails454(c); return; }
    ARG(3) = *B(ARG(0) + 11);
    ARG(1) = *W(ARG(0) + 16);
    ARG(2) = *W(ARG(0) + 96);
    if (ARG(3) != 0) ARG(1) += ARG(2);
    else { ARG(3) = 0 - ARG(2); ARG(1) += ARG(3); }
    ARG(3) = *W(ARG(0) + 104);
    *W(ARG(0) + 16) = ARG(1);
    ARG(1) = ARG(2) + ARG(3);
    *W(ARG(0) + 96) = ARG(1);
    if ((int32_t)ARG(1) < 0) {
        *W(ARG(0) + 104) = 0;
        *W(ARG(0) + 96) = 0;
    }
    f_08861848(c);
    frame_out_tails454(c);
}



void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);

static void frame_out_tails455(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter): x (+16) by +96 its way (+11) and +96 by +104 (both cleared once it is below zero); then
 * 0x0886469C when bit 7 of its +75 is set, else 0x08861848 (0x20 frame). */
SFA_FUNC(08974758, slow_slide_by_75_469c) {
    c->r[29] -= 0x20;
    ARG(3) = *B(ARG(0) + 11);
    ARG(2) = *W(ARG(0) + 16);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(0) + 96);
    if (ARG(3) != 0) ARG(2) += ARG(1);
    else { ARG(3) = 0 - ARG(1); ARG(2) += ARG(3); }
    ARG(3) = *W(ARG(0) + 104);
    *W(ARG(0) + 16) = ARG(2);
    ARG(1) += ARG(3);
    *W(ARG(0) + 96) = ARG(1);
    if ((int32_t)ARG(1) < 0) {
        *W(ARG(0) + 104) = 0;
        *W(ARG(0) + 96) = 0;
    }
    ARG(1) = (uint32_t)S8(ARG(0) + 75) & 0x80;
    if (ARG(1) != 0) { f_0886469C(c); }
    else { f_08861848(c); }
    frame_out_tails455(c);
}



void f_088616EC(Cpu *c);

static void frame_s0_out_tails456(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): v0 = 1 after steps 1, 0, 7, 0, +236 = 4, facing (+11) from +697, +235 = 1, +696 and +127
 * cleared, its owner's (+92) +127 = 0x11, +573 = 0x15, +777 = 1 and 0x088616EC (fighter, 6) (s0 kept,
 * 0x20 frame). */
SFA_FUNC(08910258, steps_1_0_7_0_owner_11_v0) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 92);
    c->r[6] = 1;
    *B(ARG(0) + 4) = 1;
    c->r[6] = 7;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 7;
    *B(ARG(0) + 7) = 0;
    c->r[6] = 4;
    c->r[7] = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 236) = 4;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = 1;
    *B(ARG(0) + 11) = (uint8_t)c->r[7];
    *B(ARG(0) + 235) = 1;
    *B(ARG(0) + 696) = 0;
    *B(ARG(0) + 127) = 0;
    c->r[6] = 0x11;
    *B(c->r[5] + 127) = 0x11;
    c->r[5] = 0x15;
    *B(ARG(0) + 573) = 0x15;
    *B(ARG(0) + 777) = 1;
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 6; f_088616EC(c);
    c->r[2] = c->r[16];
    frame_s0_out_tails456(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08864740(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_08978890(Cpu *c);

static void frame_out_tails457(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails457(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): step 6, +281 cleared, +96 set to close in on its owner (+92) less 0x50 its way (the gap in
 * x +18, << 11), +260 the byte for its +194 at 0x08A90103, then 0x088616EC (fighter, 0x24) (0x20
 * frame). */
SFA_FUNC(08974CA0, step_6_close_on_owner_16ec_24) {
    c->r[29] -= 0x20;
    ARG(2) = *W(ARG(0) + 92);
    ARG(3) = 6;
    *B(ARG(0) + 7) = 6;
    ARG(3) = *B(ARG(0) + 11);
    ARG(1) = 0x50;
    *B(ARG(0) + 281) = 0;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(3) == 0) ARG(1) = 0xFFFFFFB0u;
    ARG(3) = ARG(0);
    ARG(0) = (uint32_t)S16(ARG(3) + 18);
    ARG(2) = (uint32_t)S16(ARG(2) + 18);
    ARG(0) -= ARG(1);
    ARG(0) = ARG(2) - ARG(0);
    ARG(0) <<= 16;
    ARG(0) = (uint32_t)((int32_t)ARG(0) >> 5);
    ARG(1) = (uint32_t)S8(ARG(3) + 194);
    *W(ARG(3) + 96) = ARG(0);
    ARG(0) = 0x08A90103u;
    ARG(0) = ARG(1) + ARG(0);
    ARG(1) = (uint32_t)S8(ARG(0));
    ARG(0) = ARG(3);
    *B(ARG(3) + 260) = (uint8_t)ARG(1);
    ARG(1) = 0x24; f_088616EC(c);
    frame_out_tails457(c);
}

/* (fighter): 0x08864740 when bit 7 of its +75 is set; else, when its +77 is set, +77 cleared, +260 the
 * byte for its +194 at 0x08A90165, 0x0886B144 (fighter, 0x30), 0x08861848 and 0x0886DDCC; otherwise
 * 0x08978890 (0x20 frame). */
SFA_FUNC(08975DAC, by_75_4740_or_77_b144_30) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_08864740(c); frame_s0_out_tails457(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08978890(c); frame_s0_out_tails457(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0x08A90165u;
    *B(c->r[16] + 77) = 0;
    ARG(0) += c->r[5];
    c->r[5] = (uint32_t)S8(ARG(0));
    ARG(0) = c->r[16];
    *B(c->r[16] + 260) = (uint8_t)c->r[5];
    c->r[5] = 0x30; f_0886B144(c);
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails457(c);
}



void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_0887C614(Cpu *c);

static void frame_s0_out_tails459(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): y (+20) down by 0x2F000 and 0x08862004; when it says so it stands on its floor (+132), +73
 * cleared, 0x0887C614 and 0x0886469C; otherwise 0x08861848 and, when its +77 is set, +77 cleared and
 * turned round (+11) (s0 kept, 0x20 frame). */
SFA_FUNC(08975040, sink_2004_land_469c_or_turn) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 20);
    c->r[5] = 0x2F000;
    ARG(0) -= c->r[5];
    *W(c->r[16] + 20) = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        ARG(0) = c->r[16]; f_0887C614(c);
        ARG(0) = c->r[16]; f_0886469C(c);
        frame_s0_out_tails459(c);
        return;
    }
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 11);
        *B(c->r[16] + 77) = 0;
        ARG(0) ^= 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
    }
    frame_s0_out_tails459(c);
}



void f_08861848(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_08978890(Cpu *c);

static void frame_s0_out_tails462(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): x (+16) by +96; 0x08978890 until its +77 is set, then +7 one up, +77 cleared, in the air
 * (+73 = 1), its speeds set (+100 0x70000, +108 -0x8000, +96 0x30000, -0x30000 when its +11 is set),
 * 0x08861848 and 0x0886DDCC (s0 kept, 0x20 frame). */
SFA_FUNC(08975C68, slide_8890_or_leap_ddcc) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = (uint32_t)S8(ARG(0) + 77);
    c->r[5] += c->r[6];
    *W(ARG(0) + 16) = c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[7] == 0) { ARG(0) = c->r[16]; f_08978890(c); frame_s0_out_tails462(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 1;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 77) = 0;
    *B(c->r[16] + 73) = 1;
    ARG(0) = 0x70000;
    c->r[5] = 0xFFFF8000u;
    *W(c->r[16] + 100) = 0x70000;
    *W(c->r[16] + 108) = 0xFFFF8000u;
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = c->r[5] != 0 ? 0xFFFD0000u : 0x30000u;
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails462(c);
}



void f_088616EC(Cpu *c);
void f_08862004(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887DD30(Cpu *c);
void f_08978890(Cpu *c);
void f_0897C42C(Cpu *c);

static void frame_s0_out_tails463(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x0897C42C while its +386 is set; else steps 1, 0, 7, 0, +236 = 10, +696 and +127 cleared,
 * +235 = 1, facing (+11) from +697, its owner's (+92) +127 = 0x15, +573 = 0x19, +777 = 1, 0x088616EC
 * (fighter, 0x18) and v0 = 1 (s0 kept, 0x20 frame). */
SFA_FUNC(0897C394, by_386_c42c_or_start_16ec_18) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = *W(ARG(0) + 92);
    if (c->r[6] != 0) { f_0897C42C(c); frame_s0_out_tails463(c); return; }
    c->r[6] = 1;
    *B(ARG(0) + 4) = 1;
    c->r[6] = 7;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 7;
    c->r[6] = 0xA;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 236) = 0xA;
    *B(ARG(0) + 696) = 0;
    c->r[16] = 1;
    c->r[6] = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 235) = 1;
    *B(ARG(0) + 127) = 0;
    *B(ARG(0) + 11) = (uint8_t)c->r[6];
    c->r[6] = 0x15;
    *B(c->r[5] + 127) = 0x15;
    c->r[5] = 0x19;
    *B(ARG(0) + 573) = 0x19;
    *B(ARG(0) + 777) = 1;
    c->r[5] = 0x18; f_088616EC(c);
    c->r[2] = c->r[16];
    frame_s0_out_tails463(c);
}

/* (fighter): 0x08862004; when it says so, +7 one up, it stands on its floor (+132), the byte at
 * 0x092E124B = 0x2D, 0x0887DD30 (fighter, 0x32), 0x0886E3CC (10, 0x1E) for it and its owner (+92),
 * 0x088616EC (fighter, 0x2F) and 0x0886DDCC; otherwise 0x08978890 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08976500, f2004_land_dd30_32_e3cc_16ec_2f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); f_08862004(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; f_08978890(c); tail_s0_s1(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    c->r[5] = 0x092E0000u;
    *H(c->r[16] + 20) = 0;
    ARG(0) = 0x2D;
    c->r[5] += 0x1228;
    *B(c->r[5] + 35) = 0x2D;
    ARG(0) = c->r[16]; c->r[5] = 0x32; f_0887DD30(c);
    ARG(0) = c->r[16]; c->r[5] = 0xA; c->r[6] = 0x1E; f_0886E3CC(c);
    ARG(0) = c->r[17]; c->r[5] = 0xA; c->r[6] = 0x1E; f_0886E3CC(c);
    ARG(0) = c->r[16]; c->r[5] = 0x2F; f_088616EC(c);
    ARG(0) = c->r[16]; f_0886DDCC(c);
    tail_s0_s1(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887DD30(Cpu *c);
void f_08978890(Cpu *c);

static void frame_s0_out_tails464(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails464(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x08862004; when it says so, +7 one up, +73 cleared, it stands on its floor (+132),
 * 0x0886E3CC (10, 0x14) for it and its owner (+92), the byte at 0x092E124B = 0x1E, 0x0887DD30 (fighter,
 * 0x5A), 0x088616EC (fighter, 0x1A) and 0x0886DDCC; otherwise 0x08978890 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08975CFC, f2004_land_e3cc_dd30_5a_16ec_1a) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); f_08862004(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; f_08978890(c); tail_s0_s1_tails464(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 73) = 0;
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    *H(c->r[16] + 20) = 0;
    ARG(0) = c->r[16]; c->r[5] = 0xA; c->r[6] = 0x14; f_0886E3CC(c);
    ARG(0) = c->r[17]; c->r[5] = 0xA; c->r[6] = 0x14; f_0886E3CC(c);
    c->r[5] = 0x092E1228u;
    ARG(0) = 0x1E;
    *B(c->r[5] + 35) = 0x1E;
    ARG(0) = c->r[16]; c->r[5] = 0x5A; f_0887DD30(c);
    ARG(0) = c->r[16]; c->r[5] = 0x1A; f_088616EC(c);
    ARG(0) = c->r[16]; f_0886DDCC(c);
    tail_s0_s1_tails464(c);
}

/* (fighter): 0x08861848; then when its +77 is set, +7 one up, +100 = 0x7C000, +108 = -0x8000, +104
 * cleared and +96 = 0x3C000 with x (+18) up by 0x24 (both the other way when its +11 is set); then
 * 0x0886DDCC (s0 kept, 0x20 frame). */
SFA_FUNC(08976460, f1848_if_77_hop_3c000_24) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0x80000;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x7C000;
        c->r[5] = 0xFFFF8000u;
        *W(c->r[16] + 100) = 0x7C000;
        *W(c->r[16] + 108) = 0xFFFF8000u;
        c->r[5] = *B(c->r[16] + 11);
        *W(c->r[16] + 104) = 0;
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        if (c->r[5] != 0) {
            c->r[5] = 0xFFFC4000u;
            ARG(0) -= 0x24;
        } else {
            c->r[5] = 0x3C000;
            ARG(0) += 0x24;
        }
        *W(c->r[16] + 96) = c->r[5];
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
    }
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails464(c);
}



void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_08978890(Cpu *c);

static void tail_s0_s1_tails467(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x0886469C once bit 7 of its +75 is set; else with +77 clear 0x08978890; with +77 positive
 * +77 cleared, 0x0886B144 (fighter, 0x2A) and 0x08861848; with bit 7 of +77 set +77 cleared, the round's
 * byte at 0x092E124B = 0x1E, 0x0886E3CC (fighter, 0xA, 0x14) and (its opponent (+92), 0xA, 0x14),
 * 0x0886B68C (fighter, 0x33) and 0x08978890 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08975FEC, by_75_77_469c_8890_b144_b68c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] &= 0x80;
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) { ARG(0) = c->r[16]; f_0886469C(c); tail_s0_s1_tails467(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    int set = ARG(0) != 0;
    ARG(0) &= 0x80;
    if (!set) { ARG(0) = c->r[16]; f_08978890(c); tail_s0_s1_tails467(c); return; }
    c->r[5] = 0x092E0000u;
    if (ARG(0) == 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0x2A; f_0886B144(c);
        ARG(0) = c->r[16]; f_08861848(c);
        tail_s0_s1_tails467(c);
        return;
    }
    *B(c->r[16] + 77) = 0;
    ARG(0) = 0x1E;
    c->r[5] = 0x092E1228u;
    *B(c->r[5] + 35) = 0x1E;
    ARG(0) = c->r[16];
    c->r[5] = 0xA;
    c->r[6] = 0x14; f_0886E3CC(c);
    ARG(0) = c->r[17];
    c->r[5] = 0xA;
    c->r[6] = 0x14; f_0886E3CC(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x33; f_0886B68C(c);
    ARG(0) = c->r[16]; f_08978890(c);
    tail_s0_s1_tails467(c);
}



void f_08821330(Cpu *c);
void f_08861848(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886DEC8(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887DD30(Cpu *c);
void f_08978890(Cpu *c);

static void frame_s0_out_tails468(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails468(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): with its +77 clear 0x08861848 and 0x0886DEC8; else +7 one up, +82 = 2, on its floor, +73
 * cleared, 0x0886E3CC (fighter, 0xA, 0xA) and (its opponent (+92), 0xA, 0xA), the round's byte at
 * 0x092E124B = 0x1E, 0x0887DD30 (fighter, 0x36), +96 0x40000 facing right (else -0x40000), 0x08861848 and
 * 0x0886DDCC (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089750D0, by_77_land_e3cc_dd30_36) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; f_08861848(c);
        ARG(0) = c->r[16]; f_0886DEC8(c);
        tail_s0_s1_tails468(c);
        return;
    }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 2;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    *H(c->r[16] + 82) = 2;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0xA;
    c->r[6] = 0xA; f_0886E3CC(c);
    ARG(0) = c->r[17];
    c->r[5] = 0xA;
    c->r[6] = 0xA; f_0886E3CC(c);
    c->r[5] = 0x092E1228u;
    ARG(0) = 0x1E;
    *B(c->r[5] + 35) = 0x1E;
    ARG(0) = c->r[16];
    c->r[5] = 0x36; f_0887DD30(c);
    ARG(0) = *B(c->r[16] + 11);
    c->r[17] = ARG(0) != 0 ? 0x40000u : 0xFFFC0000u;
    *W(c->r[16] + 96) = c->r[17];
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = c->r[16]; f_0886DDCC(c);
    tail_s0_s1_tails468(c);
}

/* (fighter): x (+16) by +96; with its +77 clear 0x08978890; else +7 one up, +77 cleared, in the air (+73
 * = 1), +96 a 32nd of the way to 0x1E0 past 0x08821330's answer's x (-0x60 facing right), +82 = 0x20,
 * +100 = 0x60000, +108 = -0x6000, 0x08861848 and 0x0886DDCC (s0 kept, 0x20 frame). */
SFA_FUNC(089761B8, slide_by_77_leap_to_1330) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = (uint32_t)S8(ARG(0) + 77);
    c->r[5] += c->r[6];
    *W(ARG(0) + 16) = c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[7] == 0) { ARG(0) = c->r[16]; f_08978890(c); frame_s0_out_tails468(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 1;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 77) = 0;
    *B(c->r[16] + 73) = 1;
    ARG(0) = c->r[16]; f_08821330(c);
    c->r[6] = *B(c->r[16] + 11);
    c->r[5] = c->r[2];
    ARG(0) = c->r[6] != 0 ? 0xFFFFFFA0u : 0x1E0u;
    c->r[5] = (uint32_t)S16(c->r[5] + 18);
    c->r[6] = *W(c->r[16] + 16);
    ARG(0) += c->r[5];
    ARG(0) = (uint32_t)((int32_t)(ARG(0) << 16) >> 16) << 16;
    ARG(0) -= c->r[6];
    ARG(0) = (uint32_t)((int32_t)ARG(0) >> 5);
    c->r[5] = 0x20;
    *W(c->r[16] + 96) = ARG(0);
    *H(c->r[16] + 82) = 0x20;
    ARG(0) = 0x60000;
    c->r[5] = 0xFFFFA000u;
    *W(c->r[16] + 100) = 0x60000;
    *W(c->r[16] + 108) = 0xFFFFA000u;
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails468(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887DD30(Cpu *c);

static void frame_s0_out_tails470(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails470(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): with bit 7 of +75 set 0x0886469C; while +77 is clear 0x08861848 and 0x0886DDCC; a
 * negative +77 (cleared) shakes (+35 of 0x092E1228 = 0x1E) with 0x0886E3CC (0xA, 0x14) for it and its
 * opponent (+92) and 0x0887DD30 (fighter, 0x34); a positive one (cleared) gives +260 from the side's
 * (+194) byte at 0x08A90162, 0x0886B144 (fighter, 0x2F), 0x08861848 and 0x0886DDCC (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(08975B08, hit_77_shake_or_b144) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 75) & 0x80;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; f_0886469C(c);
        tail_s0_s1_tails470(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    int set = ARG(0) != 0;
    ARG(0) &= 0x80;
    if (!set) {
        ARG(0) = c->r[16]; f_08861848(c);
        ARG(0) = c->r[16]; f_0886DDCC(c);
        tail_s0_s1_tails470(c);
        return;
    }
    c->r[5] = 0x092E0000u;
    if (ARG(0) != 0) {
        *B(c->r[16] + 77) = 0;
        *B(0x092E1228u + 35) = 0x1E;
        ARG(0) = c->r[16];
        c->r[5] = 0xA;
        c->r[6] = 0x14; f_0886E3CC(c);
        ARG(0) = c->r[17];
        c->r[5] = 0xA;
        c->r[6] = 0x14; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x34; f_0887DD30(c);
        tail_s0_s1_tails470(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 77) = 0;
    c->r[5] = (uint32_t)S8(ARG(0) + 0x08A90162u);
    ARG(0) = c->r[16];
    *B(c->r[16] + 260) = (uint8_t)c->r[5];
    c->r[5] = 0x2F; f_0886B144(c);
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = c->r[16]; f_0886DDCC(c);
    tail_s0_s1_tails470(c);
}

/* (fighter): restarts at step 1.0.7.0 with +235 = 1, +11 = +697 and +696 and +127 cleared; with +386
 * set +236 = 4, the opponent's (+92) +127 = 0x11, +573 = 0x15 and the move 6, else 6, 0x12, 0x16 and
 * the move 5; +777 = 1 and r2 = 1 (s0 kept, 0x20 frame). */
SFA_FUNC(089102D0, restart_by_386_moves_6_5) {
    c->r[29] -= 0x20;
    c->r[8] = *W(ARG(0) + 92);
    c->r[9] = (uint32_t)S8(ARG(0) + 386);
    c->r[7] = 1;
    c->r[6] = 7;
    c->r[5] = (uint32_t)S8(ARG(0) + 697);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = 1;
    int set = c->r[9] != 0;
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 7;
    c->r[6] = set ? 4 : 6;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 236) = (uint8_t)c->r[6];
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
    *B(ARG(0) + 235) = 1;
    *B(ARG(0) + 696) = 0;
    *B(ARG(0) + 127) = 0;
    *B(c->r[8] + 127) = set ? 0x11 : 0x12;
    c->r[5] = set ? 0x15 : 0x16;
    *B(ARG(0) + 573) = (uint8_t)c->r[5];
    *B(ARG(0) + 777) = 1;
    c->r[5] = set ? 6 : 5;
    c->r[31] = set ? 0x0891033Cu : 0x08910394u; f_088616EC(c);
    c->r[2] = c->r[16];
    frame_s0_out_tails470(c);
}



void f_08861848(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887DD30(Cpu *c);

static void tail_s0_s1_tails471(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): with +77 set (cleared) +82 counts down and at zero +7 one up, +82 = 0x10, 0x0886E3CC (0xA,
 * 0x14) for it and its opponent (+92), the shake (+35 of 0x092E1228 = 0x2D), 0x0887DD30 (fighter, 0x36),
 * +260 the side's byte at 0x08A90115 and 0x0886B144 (fighter, 0x2D); then x by +96, 0x08861848 and
 * 0x0886DDCC (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0897519C, count_82_shake_2d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
        *B(c->r[16] + 77) = 0;
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        if (ARG(0) == 0) {
            *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
            *H(c->r[16] + 82) = 0x10;
            ARG(0) = c->r[16];
            c->r[5] = 0xA;
            c->r[6] = 0x14; f_0886E3CC(c);
            ARG(0) = c->r[17];
            c->r[5] = 0xA;
            c->r[6] = 0x14; f_0886E3CC(c);
            *B(0x092E1228u + 35) = 0x2D;
            ARG(0) = c->r[16];
            c->r[5] = 0x36; f_0887DD30(c);
            c->r[5] = (uint32_t)S8((uint32_t)S8(c->r[16] + 194) + 0x08A90115u);
            ARG(0) = c->r[16];
            *B(c->r[16] + 260) = (uint8_t)c->r[5];
            c->r[5] = 0x2D; f_0886B144(c);
        }
    }
    c->r[5] = *W(c->r[16] + 16);
    c->r[6] = *W(c->r[16] + 96);
    ARG(0) = c->r[16];
    c->r[5] += c->r[6];
    *W(c->r[16] + 16) = c->r[5];
    f_08861848(c);
    ARG(0) = c->r[16]; f_0886DDCC(c);
    tail_s0_s1_tails471(c);
}

/* (fighter): on the floor (+22 = +132, +73 cleared), 0x08861848, a nudge of 0x20 its way when +76 is set
 * (cleared) and 0x0886DDCC; with +77 set +7 one up, the shake (+35 of 0x092E1228 = 0x28), 0x0886E3CC (0xA,
 * 0x14) for it and its opponent (+92), 0x0887DD30 (fighter, 0x36), +260 the side's byte at 0x08A90112
 * and 0x0886B144 (fighter, 0x2C) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08974F54, ground_hit_shake_2c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 92);
    *H(c->r[16] + 22) = *H(c->r[16] + 132);
    *B(c->r[16] + 73) = 0;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) != 0) {
        *B(c->r[16] + 76) = 0;
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        c->r[6] = *B(c->r[16] + 11);
        ARG(0) = c->r[6] != 0 ? 0x20 : 0xFFFFFFE0u;
        ARG(0) += c->r[5];
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
    }
    ARG(0) = c->r[16]; f_0886DDCC(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        *B(0x092E1228u + 35) = 0x28;
        ARG(0) = c->r[16];
        c->r[5] = 0xA;
        c->r[6] = 0x14; f_0886E3CC(c);
        ARG(0) = c->r[17];
        c->r[5] = 0xA;
        c->r[6] = 0x14; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x36; f_0887DD30(c);
        c->r[5] = (uint32_t)S8((uint32_t)S8(c->r[16] + 194) + 0x08A90112u);
        ARG(0) = c->r[16];
        *B(c->r[16] + 260) = (uint8_t)c->r[5];
        c->r[5] = 0x2C; f_0886B144(c);
    }
    tail_s0_s1_tails471(c);
}



void f_0886DDCC(Cpu *c);

static void frame_out_tails472(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter): the mash counter: the high byte of +82 one down; while it lasts a fresh press (+760 low bits,
 * with +373 clear) counts the low byte on and sets +268 = ±1 by it, and the opponent's (+92) presses take
 * a further one off and set its +268; when it runs out +7 one up and the low byte copied to both halves;
 * then 0x0886DDCC (0x20 frame). */
SFA_FUNC(0897631C, mash_count_82_268) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 92);
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 0x100;
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    ARG(2) &= 0xFF00;
    *W(c->r[29] + 16) = c->r[31];
    int out = ARG(2) == 0;
    if (!out) {
        ARG(2) = (uint32_t)S8(ARG(0) + 373);
        if (ARG(2) == 0) {
            ARG(2) = *H(ARG(0) + 760) & 0xF;
            if (ARG(2) != 0) {
                ARG(2) = (uint32_t)S16(ARG(0) + 82);
                ARG(3) = (ARG(2) + 1) & 0xFF;
                ARG(2) = (ARG(2) & 0xFF00) | ARG(3);
                *H(ARG(0) + 82) = (uint16_t)ARG(2);
                ARG(3) = (uint32_t)S16(ARG(0) + 82) & 1;
                ARG(2) = ARG(3) != 0 ? 1 : 0xFFFFFFFFu;
                *H(ARG(0) + 268) = (uint16_t)ARG(2);
            }
        }
        ARG(2) = (uint32_t)S8(ARG(1) + 373);
        if (ARG(2) == 0) {
            ARG(2) = *H(ARG(1) + 760) & 0xF;
            if (ARG(2) != 0) {
                ARG(2) = (uint32_t)S16(ARG(0) + 82) - 0x100;
                *H(ARG(0) + 82) = (uint16_t)ARG(2);
                ARG(2) &= 0xFF00;
                if (ARG(2) == 0) {
                    out = 1;
                } else {
                    ARG(3) = (uint32_t)S16(ARG(0) + 82) & 1;
                    ARG(2) = ARG(3) != 0 ? 0xFFFFFFFFu : 1;
                    *H(ARG(1) + 268) = (uint16_t)ARG(2);
                }
            }
        }
        if (!out) {
            f_0886DDCC(c);
            frame_out_tails472(c);
            return;
        }
    }
    ARG(1) = *B(ARG(0) + 7);
    ARG(2) = (uint32_t)S16(ARG(0) + 82) & 0xFF;
    ARG(1) += 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = ARG(2) | (ARG(2) << 8);
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    f_0886DDCC(c);
    frame_out_tails472(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_08864740(Cpu *c);
void f_0886B058(Cpu *c);
void f_0886DEC8(Cpu *c);

static void tail_s0_s1_tails475(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter, +92 the opponent): 0x08862004: landed on the floor (+132), +73 clear, 0x08864740 with a +123
 * hit, else step 0xA in the air (+100 0x40000, +108 -0x8000, +282 clear) with 0x47; in the air a
 * +123 hit or a set opponent +599 (with +373, or a pad +752 direction) is 0x08861848, otherwise
 * 0x0886B058 (0x2C) when it takes step 3 with 0xB (with +193) or step 7 with 0xC, and 0x0886DEC8. */
SFA_FUNC(08974DB4, land_or_air_attack) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92);
    f_08862004(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 123);
    if (c->r[2] != 0) {
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        *H(c->r[16] + 20) = 0;
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        *B(c->r[16] + 73) = 0;
        if (ARG(0) != 0) {
            ARG(0) = c->r[16]; f_08864740(c);
        } else {
            *B(c->r[16] + 7) = 0xA;
            *W(c->r[16] + 100) = 0x40000;
            *W(c->r[16] + 108) = 0xFFFF8000u;
            *B(c->r[16] + 282) = 0;
            *B(c->r[16] + 73) = 1;
            ARG(0) = c->r[16]; c->r[5] = 0x47;
            f_088616EC(c);
        }
        tail_s0_s1_tails475(c);
        return;
    }
    uint32_t ra = 0x08974E44u;
    int plain = ARG(0) != 0;
    if (!plain) {
        if (S8(c->r[16] + 373) == 0 && (*H(c->r[16] + 752) & 3) == 0) {
            plain = 1; ra = 0x08974E88u;
        } else {
            plain = S8(c->r[17] + 599) != 0; ra = 0x08974E78u;
        }
    }
    if (plain) {
        ARG(0) = c->r[16]; c->r[31] = ra; f_08861848(c);
        tail_s0_s1_tails475(c);
        return;
    }
    ARG(0) = c->r[16]; c->r[5] = 0x2C;
    f_0886B058(c);
    if (c->r[2] == 0) {
        ARG(0) = c->r[16]; f_08861848(c);
    } else {
        if (S8(c->r[16] + 193) != 0) {
            *B(c->r[16] + 7) = 3;
            ARG(0) = c->r[16]; c->r[5] = 0xB;
            f_088616EC(c);
        } else {
            *B(c->r[16] + 7) = 7;
            ARG(0) = c->r[16]; c->r[5] = 0xC;
            f_088616EC(c);
        }
        ARG(0) = c->r[16]; f_0886DEC8(c);
    }
    tail_s0_s1_tails475(c);
}



void f_08861848(Cpu *c);
void f_088F333C(Cpu *c);
void f_0897594C(Cpu *c);
void f_089759BC(Cpu *c);
void f_08977BF8(Cpu *c);

/* By the fighter's +254: 0 when clear, else fn's result. */
static void if_254(Cpu *c, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 254);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) c->r[2] = 0;
    else { c->r[31] = back; fn(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* By whether the owner is gone (+75 bit 7): gone runs gone_fn, else live_fn. */
static void by_75_gone(Cpu *c, void (*gone_fn)(Cpu *), uint32_t b1, void (*live_fn)(Cpu *), uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 0x80;
    if (c->r[5] != 0) { c->r[31] = b1; gone_fn(c); }
    else { c->r[31] = b2; live_fn(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x088F333C when +254 is set, else 0. */
SFA_FUNC(088F3304, if_254_f333c) { if_254(c, f_088F333C, 0x088F3320u); }

/* (obj): 0x08977BF8, or 0x08861848 once the owner is gone. */
SFA_FUNC(0897561C, gone_7bf8_else_61848) { by_75_gone(c, f_08977BF8, 0x0897563Cu, f_08861848, 0x08975650u); }

/* (fighter): 0x0897594C when +760 has any of 0x70, else 0x089759BC. */
SFA_FUNC(08975864, by_760_594c_59bc) {
    c->r[29] -= 0x20;
    ARG(1) = *H(ARG(0) + 760);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) &= 0x70;
    if (ARG(1) != 0) { f_0897594C(c); }
    else { f_089759BC(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_08861848(Cpu *c);
void f_0886B2A4(Cpu *c);

/* (fighter): with +77 set 0x0886B2A4, +282 cleared, the state (+7) on and a hop (x 2 by facing,
 * +100 1, y -0x6000, airborne); then 0x08861848. */
SFA_FUNC(0897565C, hop_b2a4) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; f_08861848(c); }
    else {
        ARG(0) = c->r[16]; f_0886B2A4(c);
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 282) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x10000;
        c->r[5] = 0xFFFFA000u;
        *W(c->r[16] + 100) = ARG(0);
        *W(c->r[16] + 108) = c->r[5];
        ARG(0) = 1;
        *W(c->r[16] + 104) = 0;
        *B(c->r[16] + 73) = (uint8_t)ARG(0);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = 0xFFFE0000u;
        if (c->r[5] != 0) ARG(0) = 0x20000;
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = c->r[16]; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_088616EC(Cpu *c);
void f_08862004(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_08978A3C(Cpu *c);

/* (obj): its +82 timer: while it lasts it rises (+20 by 2) with 0x08862004; at the end the state (+7)
 * on, +82 0x3C00, facing flipped, 0x08978A3C and move 0x2E; then 0x0886DDCC. */
SFA_FUNC(08976280, rise_then_turn) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] -= 1;
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) += 1;
        c->r[6] = 0x3C00;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 82) = (uint16_t)c->r[6];
        ARG(0) = c->r[5] ^ 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; f_08978A3C(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x2E; f_088616EC(c);
        ARG(0) = c->r[16]; f_0886DDCC(c);
    } else {
        ARG(0) = *W(c->r[16] + 20);
        c->r[5] = 0x20000;
        ARG(0) += c->r[5];
        *W(c->r[16] + 20) = ARG(0);
        ARG(0) = c->r[16]; f_08862004(c);
        ARG(0) = c->r[16]; f_0886DDCC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08861848(Cpu *c);
void f_0897536C(Cpu *c);

/* (obj): 0x0897536C, 0x08861848; placed at its parent (+88) plus the 0x08A90106 offset by +77
 * (mirrored by facing). */
SFA_FUNC(08974D18, place_at_parent) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 88);
    f_0897536C(c);
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = (uint32_t)S16(c->r[17] + 18);
    c->r[5] = (uint32_t)S8(c->r[16] + 77);
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[17] + 22);
    c->r[8] = *B(c->r[16] + 11);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[5] << 1;
    c->r[5] = ARG(0) + ARG(0);
    ARG(0) = 0x08A90106u;
    c->r[7] = (uint32_t)S16(c->r[16] + 18);
    c->r[6] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] += ARG(0);
    ARG(0) = (uint32_t)S16(c->r[5]);
    if (c->r[8] != 0) ARG(0) = c->r[7] + ARG(0);
    else ARG(0) = c->r[7] - ARG(0);
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    c->r[7] = (uint32_t)S16(c->r[5] + 2);
    c->r[7] = c->r[6] + c->r[7];
    *H(c->r[16] + 22) = (uint16_t)c->r[7];
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886B250(Cpu *c);

/* (fighter): with +77 set 0x0886B250, state 2 and a hop (x 3 by facing, +100 6, y -0x6000,
 * airborne) then 0x08861848; else with +373 clear and a button (+760 0x3F0) held state 5 and move 7,
 * otherwise 0x08861848. */
SFA_FUNC(08975568, hop_or_press) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; f_0886B250(c);
        ARG(0) = 2;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x60000;
        c->r[5] = 0xFFFFA000u;
        *W(c->r[16] + 100) = ARG(0);
        *W(c->r[16] + 108) = c->r[5];
        ARG(0) = 1;
        *W(c->r[16] + 104) = 0;
        *B(c->r[16] + 73) = (uint8_t)ARG(0);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = 0xFFFD0000u;
        if (c->r[5] != 0) ARG(0) = 0x30000;
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = c->r[16]; f_08861848(c);
        goto done;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    if (ARG(0) == 0) {
        ARG(0) = *H(c->r[16] + 760) & 0x3F0;
        int press = ARG(0) != 0;
        ARG(0) = 5;
        if (press) {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 7; f_088616EC(c);
            goto done;
        }
    }
    ARG(0) = c->r[16]; f_08861848(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08861A14(Cpu *c);
void f_08862004(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_088D325C(Cpu *c);
void f_08978D00(Cpu *c);

/* (fighter): 0x08862004; with +77 set: falling state 2 and move 0x28; else when 0x0886A6D4 (0x2E) is
 * set state 3, +77 cleared, the owner nudged 1 toward its facing, 0x08978D00 and 0x08861A14 (owner's
 * +696 set, 0); without +77 0x08861848. */
SFA_FUNC(089753D8, push_owner_1a14) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92);
    f_08862004(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08861848(c); goto done; }
    ARG(0) = *W(c->r[16] + 100);
    c->r[5] = 0x80000000u;
    ARG(0) &= c->r[5];
    {
        int fall = ARG(0) != 0;
        ARG(0) = 2;
        if (fall) {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x28; f_088616EC(c);
            goto done;
        }
    }
    ARG(0) = c->r[16];
    c->r[5] = 0x2E; f_0886A6D4(c);
    {
        int none = c->r[2] == 0;
        ARG(0) = 3;
        if (none) goto done;
    }
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 77) = 0;
    c->r[5] = (uint32_t)S16(c->r[17] + 18);
    c->r[6] = *B(c->r[16] + 11);
    ARG(0) = 1;
    if (c->r[6] != 0) ARG(0) = 0xFFFFFFFFu;
    ARG(0) = c->r[5] + ARG(0);
    *H(c->r[17] + 18) = (uint16_t)ARG(0);
    ARG(0) = c->r[16]; f_08978D00(c);
    c->r[5] = (uint32_t)S8(c->r[17] + 696);
    ARG(0) = c->r[16];
    c->r[5] = 0 < c->r[5];
    c->r[6] = 0; f_08861A14(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): by its +236 kind (0x08A017B0 table): 0..2 and 9 yes; 3 / 4 yes unless +386 is negative;
 * 5 0x088D325C unless +386 is positive, 6 unless it is set; 7 yes with +254 set (+235 cleared);
 * else no. */
SFA_FUNC(089B57E8, kind_allows) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 236);
    *W(c->r[29] + 16) = c->r[31];
    ARG(2) = ARG(1) < 0xAu;
    int no = 1;
    if (ARG(2) != 0) {
        uint32_t k = ARG(1);
        ARG(1) <<= 2;
        c->r[1] = *W(0x08A00000u + ARG(1) + 6064);
        switch (k) {
        case 0: case 1: case 2: case 9:
            c->r[2] = 1; no = 0;
            break;
        case 3: case 4:
            ARG(0) = (uint32_t)S8(ARG(0) + 386);
            if ((int32_t)ARG(0) >= 0) { c->r[2] = 1; no = 0; }
            break;
        case 5:
            ARG(1) = (uint32_t)S8(ARG(0) + 386);
            if ((int32_t)ARG(1) <= 0) { f_088D325C(c); no = 0; }
            break;
        case 6:
            ARG(1) = (uint32_t)S8(ARG(0) + 386);
            if (ARG(1) == 0) { f_088D325C(c); no = 0; }
            break;
        case 7:
            ARG(1) = (uint32_t)S8(ARG(0) + 254);
            if (ARG(1) != 0) { *B(ARG(0) + 235) = 0; c->r[2] = 1; no = 0; }
            break;
        default:
            break;
        }
    }
    if (no) c->r[2] = 0;
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0897536C(Cpu *c);

/* (obj): 0x08862004, it rises (+20 by 2.9375), 0x0897536C; the +82 timer: at its end the state (+7)
 * on, +123 cleared, placed 46 ahead of its parent and 94 lower and move 0x29; else 0x08861848. */
SFA_FUNC(08974AF0, rise_then_place) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 88);
    f_08862004(c);
    ARG(0) = *W(c->r[16] + 20);
    c->r[5] = 0x2F000;
    ARG(0) += c->r[5];
    *W(c->r[16] + 20) = ARG(0);
    ARG(0) = c->r[16]; f_0897536C(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_08861848(c); }
    else {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 123) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[17] + 18);
        c->r[6] = *B(c->r[16] + 11);
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = 0x2E;
        if (c->r[6] != 0) ARG(0) = 0xFFFFFFD2u;
        ARG(0) = c->r[5] + ARG(0);
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[17] + 22);
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = c->r[16];
        c->r[5] += 0x5E;
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        c->r[5] = 0x29; f_088616EC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_088D325C(Cpu *c);
void f_088D32D8(Cpu *c);

/* (fighter): whether its +236 move may go on, by kind: 0 with +386 not negative, 1/11 always, 2 with
 * +386 set, 3 (+820 cleared), 4 (+235 cleared), 5 0x088D325C with +386 clear, 6 0x088D32D8 with
 * +386 not positive, 7 with +254 set (+235 cleared); 9 clears +78; others no. */
SFA_FUNC(089C1170, move_may_continue) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 236);
    *W(c->r[29] + 16) = c->r[31];
    ARG(2) = ARG(1) < 0xCu;
    if (ARG(2) == 0) goto no;
    ARG(1) <<= 2;
    c->r[1] = *W(0x08A00000u + ARG(1) + 6192);
    switch (ARG(1) >> 2) {
    case 7:
        ARG(1) = (uint32_t)S8(ARG(0) + 254);
        if (ARG(1) == 0) goto no;
        *B(ARG(0) + 235) = 0;
        goto yes;
    case 4: *B(ARG(0) + 235) = 0; goto yes;
    case 3: *W(ARG(0) + 820) = 0; goto yes;
    case 1: case 11: goto yes;
    case 0:
        ARG(0) = (uint32_t)S8(ARG(0) + 386);
        if ((int32_t)ARG(0) < 0) goto no;
        goto yes;
    case 2:
        ARG(0) = (uint32_t)S8(ARG(0) + 386);
        if (ARG(0) == 0) goto no;
        goto yes;
    case 5:
        ARG(1) = (uint32_t)S8(ARG(0) + 386);
        if (ARG(1) != 0) goto no;
        f_088D325C(c);
        goto out;
    case 6:
        ARG(1) = (uint32_t)S8(ARG(0) + 386);
        if ((int32_t)ARG(1) > 0) goto no;
        f_088D32D8(c);
        goto out;
    case 9: *B(ARG(0) + 78) = 0; goto no;
    default: goto no;
    }
yes:
    c->r[2] = 1;
    goto out;
no:
    c->r[2] = 0;
out:
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}


void f_088D325C(Cpu *c);

/* (fighter): whether its +236 move may go on, by kind: 0/12 always, 1 (+78 cleared), 2 airborne,
 * 3 airborne with +238 set (+193 set), 4 with +112 positive, 5 0x088D325C with +386 not positive,
 * 6 0x088D325C with +386 clear and airborne, 8 with +254 set (+235 cleared), 11 airborne with +238
 * set (+193 cleared); others no. */
SFA_FUNC(089B9C5C, move_may_continue_b) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 236);
    *W(c->r[29] + 16) = c->r[31];
    ARG(2) = ARG(1) < 0xDu;
    if (ARG(2) == 0) goto no;
    ARG(1) <<= 2;
    c->r[1] = *W(0x08A00000u + ARG(1) + 6104);
    switch (ARG(1) >> 2) {
    case 0: case 12: goto yes;
    case 1: *B(ARG(0) + 78) = 0; goto yes;
    case 2:
        ARG(0) = (uint32_t)S8(ARG(0) + 73);
        if (ARG(0) == 0) goto no;
        goto yes;
    case 3:
        ARG(1) = (uint32_t)S8(ARG(0) + 73);
        if (ARG(1) == 0) goto no;
        ARG(1) = (uint32_t)S8(ARG(0) + 238);
        c->r[2] = 1;
        if (ARG(1) == 0) goto no;
        *B(ARG(0) + 193) = (uint8_t)c->r[2];
        goto out;
    case 4:
        ARG(0) = (uint32_t)S16(ARG(0) + 112);
        if ((int32_t)ARG(0) <= 0) goto no;
        goto yes;
    case 5:
        ARG(1) = (uint32_t)S8(ARG(0) + 386);
        if ((int32_t)ARG(1) > 0) goto no;
        f_088D325C(c);
        goto out;
    case 6:
        ARG(1) = (uint32_t)S8(ARG(0) + 386);
        if (ARG(1) != 0) goto no;
        ARG(1) = (uint32_t)S8(ARG(0) + 73);
        if (ARG(1) == 0) goto no;
        f_088D325C(c);
        goto out;
    case 8:
        ARG(1) = (uint32_t)S8(ARG(0) + 254);
        if (ARG(1) == 0) goto no;
        *B(ARG(0) + 235) = 0;
        goto yes;
    case 11:
        ARG(1) = (uint32_t)S8(ARG(0) + 73);
        if (ARG(1) == 0) goto no;
        ARG(1) = (uint32_t)S8(ARG(0) + 238);
        if (ARG(1) == 0) goto no;
        *B(ARG(0) + 193) = 0;
        goto yes;
    default: goto no;
    }
yes:
    c->r[2] = 1;
    goto out;
no:
    c->r[2] = 0;
out:
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_088D325C(Cpu *c);
void f_088D32D8(Cpu *c);

/* (a): whether the move kind +236 may start now (v0 1/0): 1 with +254 (+235 cleared); 2..4,
 * 10, 11 always; 5/7 with +73 and +22 at least 0x40 over +132 (+236 7); 6 0x088D325C when on
 * the ground with +73 and +536 clear; 8 the same test is 1; 9 also with 0x08E7595A clear and
 * 0x088D32D8; 0 with +73 clear and +536 0 (or below 2 with +251); 14 in the air with +73 clear
 * (+235 cleared); else 0. */
SFA_FUNC(089C6FE0, move_kind_ready) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 236);
    *W(c->r[29] + 20) = c->r[17];
    c->r[5] = ARG(0) < 0xFu;
    *W(c->r[29] + 24) = c->r[31];
    if (c->r[5] == 0) goto no;
    {
        static const uint16_t to[15] = { 0x7190, 0x701C, 0x7044, 0x7044, 0x7044, 0x705C, 0x709C, 0x705C,
                                         0x714C, 0x70DC, 0x7044, 0x7044, 0x7134, 0x7134, 0x71EC };
        uint32_t k = ARG(0);
        ARG(0) = k << 2;
        c->r[1] = 0x089C0000u + to[k];
        switch (to[k]) {
        case 0x701C:
            ARG(0) = (uint32_t)S8(c->r[16] + 254);
            if (ARG(0) == 0) goto no;
            *B(c->r[16] + 235) = 0;
            goto yes;
        case 0x7044:
            goto yes;
        case 0x705C:
            ARG(0) = (uint32_t)S8(c->r[16] + 73);
            if (ARG(0) == 0) goto no;
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            c->r[5] = (uint32_t)S16(c->r[16] + 22);
            ARG(0) += 0x40;
            ARG(0) = (int32_t)c->r[5] < (int32_t)ARG(0);
            {
                int near_ = ARG(0) != 0;
                ARG(0) = 7;
                if (near_) goto no;
            }
            *B(c->r[16] + 236) = 7;
            goto yes;
        case 0x709C:
            ARG(0) = (uint32_t)S8(c->r[16] + 386);
            if (ARG(0) != 0) goto no;
            ARG(0) = (uint32_t)S8(c->r[16] + 73);
            if (ARG(0) != 0) goto no;
            ARG(0) = *B(c->r[16] + 536);
            if (ARG(0) != 0) goto no;
            ARG(0) = c->r[16]; f_088D325C(c);
            goto out;
        case 0x70DC:
            ARG(0) = (uint32_t)S8(c->r[16] + 386);
            if ((int32_t)ARG(0) > 0) goto no;
            ARG(0) = *B(c->r[16] + 536);
            {
                int busy = ARG(0) != 0;
                ARG(0) = 0x08E70000u;
                if (busy) goto no;
            }
            ARG(0) = (uint32_t)S8(0x08E75910u + 74);
            if (ARG(0) != 0) goto no;
            ARG(0) = (uint32_t)S8(c->r[16] + 73);
            if (ARG(0) != 0) goto no;
            ARG(0) = c->r[16]; f_088D325C(c);
            c->r[17] = 1;
            if (c->r[2] != c->r[17]) goto no;
            ARG(0) = c->r[16]; f_088D32D8(c);
            if (c->r[2] == 0) goto no;
            c->r[2] = c->r[17];
            goto out;
        case 0x714C:
            ARG(0) = (uint32_t)S8(c->r[16] + 386);
            if (ARG(0) != 0) goto no;
            ARG(0) = (uint32_t)S8(c->r[16] + 73);
            if (ARG(0) != 0) goto no;
            ARG(0) = c->r[16]; f_088D325C(c);
            c->r[17] = 1;
            if (c->r[2] != c->r[17]) goto no;
            c->r[2] = c->r[17];
            goto out;
        case 0x7190:
            ARG(0) = (uint32_t)S8(c->r[16] + 73);
            if (ARG(0) != 0) goto no;
            ARG(0) = (uint32_t)S8(c->r[16] + 251);
            c->r[16] = *B(c->r[16] + 536);
            if (ARG(0) != 0) {
                ARG(0) = (int32_t)c->r[16] < 2;
                if (ARG(0) == 0) goto no;
                goto yes;
            }
            if (c->r[16] != 0) goto no;
            goto yes;
        case 0x71EC:
            ARG(0) = (uint32_t)S8(c->r[16] + 386);
            if (ARG(0) == 0) goto no;
            ARG(0) = (uint32_t)S8(c->r[16] + 73);
            if (ARG(0) != 0) goto no;
            *B(c->r[16] + 235) = 0;
            goto yes;
        default:
            goto no;
        }
    }
yes:
    c->r[2] = 1;
    goto out;
no:
    c->r[2] = 0;
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_08975864(Cpu *c);
void f_089758A4(Cpu *c);
void f_089758F8(Cpu *c);
void f_0897594C(Cpu *c);

/* (x): the +82 timer down; at 0 0x0886469C; else on the 2P side +373 0x0897594C, or by the pad
 * bits +760 / +752: none 0x08861848, +752's 0x3 0x08975864, +760's 0x70 0x089758A4, else
 * 0x089758F8. */
SFA_FUNC(089757A0, timer82_pad_pick) {
    c->r[29] -= 0x20;
    uint32_t x = ARG(0);
    ARG(2) = (uint32_t)S16(x + 82) - 1;
    ARG(1) = (uint32_t)(int32_t)(int16_t)ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    *H(x + 82) = (uint16_t)ARG(2);
    void (*fn)(Cpu *);
    uint32_t ra;
    if (ARG(1) == 0) { fn = f_0886469C; ra = 0x089757C8u; }
    else if (S8(x + 373) != 0) { fn = f_0897594C; ra = 0x089757E8u; }
    else {
        ARG(1) = *H(x + 760);
        ARG(2) = ARG(1) & 0x3F0;
        if (ARG(2) == 0) { fn = f_08861848; ra = 0x08975808u; }
        else {
            ARG(2) = *H(x + 752) & 3;
            ARG(1) &= 0x70;
            if (ARG(2) != 0) { fn = f_08975864; ra = 0x08975828u; }
            else if (ARG(1) != 0) { fn = f_089758A4; ra = 0x08975844u; }
            else { fn = f_089758F8; ra = 0x08975858u; }
        }
    }
    c->r[31] = ra; fn(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08977C34(Cpu *c);
void f_089788D8(Cpu *c);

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

/* (x): step 0 starts a slide (step 1, x speed `vx`, +123 / +88 cleared, +260 from the
 * 0x08A90000 + `tab` table by +194, action `act`); later 0x08861848, a +123 is cleared (with +260
 * when `clear260`) through 0x089788D8, a hit (+75) runs 0x08977C34, else without a +77 x slides
 * by +96 toward its facing +11. */
static void slide_step(Cpu *c, uint32_t vx, uint32_t tab, uint32_t act, int clear260, uint32_t base) {
    uint32_t x = frame_x_in(c);
    uint32_t s = *B(x + 7);
    if (s == 0) {
        *B(x + 7) = 1;
        *W(x + 96) = vx;
        int32_t k = S8(x + 194);
        *B(x + 123) = 0;
        *W(x + 88) = 0;
        c->r[5] = (uint32_t)S8(0x08A90000u + tab + k);
        *B(x + 260) = (uint8_t)c->r[5];
        c->r[5] = act;
        call_x(c, x, f_088616EC, base + 0x54);
    } else {
        call_x(c, x, f_08861848, base + 0x64);
        if (S8(x + 123) != 0) {
            if (clear260) *B(x + 260) = 0;
            *B(x + 123) = 0;
            call_x(c, x, f_089788D8, base + (clear260 ? 0x80 : 0x7C));
        }
        uint32_t o = clear260 ? 0 : 4;
        if (S8(x + 75) & 0x80) call_x(c, x, f_08977C34, base + 0x98 - o);
        else if (S8(x + 77) == 0) {
            uint32_t v = *W(x + 96);
            *W(x + 16) = *B(x + 11) != 0 ? *W(x + 16) + v : *W(x + 16) + (0 - v);
        }
    }
    frame_x_out(c);
}

SFA_FUNC(0897481C, slide_step_21) { slide_step(c, 0x30000, 0xC6, 0x21, 1, 0x0897481Cu); }

SFA_FUNC(089748F8, slide_step_22) { slide_step(c, 0x40000, 0xC9, 0x22, 0, 0x089748F8u); }



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08974CA0(Cpu *c);
void f_08974D18(Cpu *c);
void f_08977C34(Cpu *c);
void f_089788D8(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in_tails553(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out_tails553(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x_tails553(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): step 0 starts a braking slide (step 1, speeds 0x60000 / -0x2000, +123 / +88 cleared, +260
 * from the 0x08A900CC table by +194, action 0x23); later 0x08861848, a +123 cleared through
 * 0x089788D8, a hit (+75) runs 0x08977C34, else x slides toward its facing until the speed runs
 * out. */
SFA_FUNC(089749D0, slide_brake_23) {
    uint32_t x = frame_x_in_tails553(c);
    if (*B(x + 7) == 0) {
        *B(x + 7) = 1;
        *W(x + 96) = 0x60000;
        *W(x + 104) = 0xFFFFE000u;
        int32_t k = S8(x + 194);
        *B(x + 123) = 0;
        *W(x + 88) = 0;
        c->r[5] = (uint32_t)S8(0x08A900CCu + k);
        *B(x + 260) = (uint8_t)c->r[5];
        c->r[5] = 0x23;
        call_x_tails553(c, x, f_088616EC, 0x08974A2Cu);
    } else {
        call_x_tails553(c, x, f_08861848, 0x08974A3Cu);
        if (S8(x + 123) != 0) { *B(x + 123) = 0; call_x_tails553(c, x, f_089788D8, 0x08974A54u); }
        if (S8(x + 75) & 0x80) call_x_tails553(c, x, f_08977C34, 0x08974A6Cu);
        else {
            uint32_t v = *W(x + 96);
            *W(x + 16) = *B(x + 11) != 0 ? *W(x + 16) + v : *W(x + 16) + (0 - v);
            uint32_t nv = v + *W(x + 104);
            *W(x + 96) = nv;
            if ((int32_t)nv < 0) { *W(x + 104) = 0; *W(x + 96) = 0; }
        }
    }
    frame_x_out_tails553(c);
}

/* (x): a grab's start: without a +76 0x08974D18; with one the step on, +73 1, the held (+88)
 * +82 0x14, the rise 0x60000 / -0x6000, +104 0, +281 -1, +123 0; unless a +193 throw is pending
 * on the 1P side with no direction (then 0x08974CA0), the x speed toward the target (+92) and
 * +260 from the 0x08A90100 table by +194, then 0x08861848 (x, x). */
SFA_FUNC(08974BB8, grab_start) {
    c->r[29] -= 0x20;
    uint32_t x = ARG(0);
    ARG(2) = *W(x + 92);
    ARG(3) = (uint32_t)S8(x + 76);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(x + 88);
    if (ARG(3) == 0) {
        f_08974D18(c);
        c->r[31] = *W(c->r[29] + 16);
        c->r[29] += 0x20;
        return;
    }
    *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
    c->r[8] = 1;
    *B(x + 73) = 1;
    *H(ARG(1) + 82) = 0x14;
    *W(x + 100) = 0x60000;
    *W(x + 108) = 0xFFFFA000u;
    *W(x + 104) = 0;
    *B(x + 281) = 0xFF;
    ARG(1) = (uint32_t)S8(x + 373);
    *B(x + 123) = 0;
    if (ARG(1) == 0 && (*H(x + 752) & 3) == 0) {
        ARG(1) = (uint32_t)S8(x + 193);
        if (ARG(1) != 0) {
            f_08974CA0(c);
            c->r[31] = *W(c->r[29] + 16);
            c->r[29] += 0x20;
            return;
        }
    }
    ARG(1) = x;
    int32_t d = S16(ARG(2) + 18) - S16(x + 18);
    *W(x + 96) = (uint32_t)((int32_t)((uint32_t)d << 16) >> 5);
    ARG(2) = (uint32_t)S8(0x08A90100u + (uint32_t)S8(x + 194));
    *B(x + 260) = (uint8_t)ARG(2);
    ARG(0) = x;
    f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}


#include "../object/step.h"

void f_0886469C(Cpu *c);
void f_08864740(Cpu *c);

static void call1(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void frame_in(Cpu *c, uint32_t *ra) { *ra = c->r[31]; c->r[29] -= 0x20; *W(c->r[29] + 16) = *ra; }

static void frame_out_crouch166(Cpu *c, uint32_t ra) { c->r[31] = ra; c->r[29] += 0x20; }

/* (fighter): crouching back with +696, else standing. */
SFA_FUNC(0894CBCC, move_crouch_or_stand) {
    gaddr o = ARG(0); uint32_t ra;
    frame_in(c, &ra);
    if (S8(o + 696) != 0) call1(c, o, f_08864740, 0x0894CBE8u);
    else call1(c, o, f_0886469C, 0x0894CBFCu);
    frame_out_crouch166(c, ra);
}


SFA_FUNC(088F32C8, step_088F32C8) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A4540Cu, 5, 0x088F32F0u); }

SFA_FUNC(08920F28, step_08920F28) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A66D10u, 5, 0x08920F50u); }

SFA_FUNC(0893051C, step_0893051C) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A6DA94u, 5, 0x08930544u); }

SFA_FUNC(0893DBA0, step_0893DBA0) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A743F8u, 5, 0x0893DBC8u); }

SFA_FUNC(08967954, step_08967954) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A8B798u, 5, 0x0896797Cu); }

SFA_FUNC(08973B6C, step_08973B6C) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A8FFB4u, 5, 0x08973B94u); }

SFA_FUNC(08974ABC, step_08974ABC) { run_step(c, *B(ARG(0) + 7), 0x08A900D0u, 5, 0x08974AE4u); }

SFA_FUNC(089753A4, step_089753A4) { run_step(c, *B(ARG(0) + 7), 0x08A90118u, 5, 0x089753CCu); }

SFA_FUNC(08975E38, step_08975E38) { run_step(c, *B(ARG(0) + 7), 0x08A90168u, 5, 0x08975E60u); }

SFA_FUNC(089760BC, step_089760BC) { run_step(c, *B(ARG(0) + 7), 0x08A9017Cu, 5, 0x089760E4u); }

SFA_FUNC(0899F280, step_0899F280) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A9BEBCu, 5, 0x0899F2A8u); }



/* (fighter): 0 for the CPU (+373); else 1 when a kick (bits 7 - 9 of +760) was just pressed. */
SFA_FUNC(089746E4, human_kick_pressed) {
    gaddr f = ARG(0);
    if (S8(f + 373) != 0) { RETURN(0); return; }
    RETURN((*H(f + 760) & 0x380) != 0);
}

