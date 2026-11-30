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
