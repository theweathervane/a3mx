/* Cancelling a move into a special or a super, and a special's input check.
 *
 * A cancel needs the fighter to be in a cancellable moment (+251 or +254) and free to start a
 * special; it then faces the opponent and marks its side in the game's +135.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "frames.h"
#include "../guest_mem.h"

void f_08828C04(Cpu *c);
void f_0886BF84(Cpu *c);   /* (fighter): 1 when a special may start */
void f_088D30D8(Cpu *c);   /* (fighter): 1 when a super's cancel is allowed */
void f_088D3488(Cpu *c);   /* (fighter): prepares a special */
void f_0886C164(Cpu *c);   /* (fighter, 1, 1): whether a move may start (anthology_may_start wraps it) */
void f_0886C08C(Cpu *c);   /* (fighter, 1, 1) */

#define GAME           0x08E75910u
#define G_CANCELLED    135           /* a bit for each side that cancelled */

#define F_STATE        4             /* four bytes */
#define F_FACING       11
#define F_STRENGTH     194
#define F_SPECIAL_FLAG 235
#define F_SPECIAL      236
#define F_CANCEL_A     251
#define F_CANCEL_B     254
#define F_ID           337
#define F_CHARACTER    338
#define F_TOWARDS      697

static void set_state(gaddr fighter, int a, int b, int d, int e) {
    *B(fighter + F_STATE) = (uint8_t)a; *B(fighter + F_STATE + 1) = (uint8_t)b;
    *B(fighter + F_STATE + 2) = (uint8_t)d; *B(fighter + F_STATE + 3) = (uint8_t)e;
}

static int may_cancel(gaddr fighter) { return S8(fighter + F_CANCEL_A) != 0 || S8(fighter + F_CANCEL_B) != 0; }

/* (fighter): its side's bit set in the game's +135. */
SFA_FUNC(08828C04, mark_side_135) {
    gaddr fighter = ARG(0);
    *B(GAME + G_CANCELLED) = (uint8_t)((1u << ((uint32_t)S8(fighter + F_ID) & 31)) | (uint32_t)S8(GAME + G_CANCELLED));
}

/* (fighter): a cancel into special 6: 1 when it happens. */
SFA_FUNC(088EED14, cancel_special) {
    gaddr fighter = ARG(0);
    if (!may_cancel(fighter) || CALL1(f_0886BF84, fighter) == 0) { RETURN(0); return; }
    set_state(fighter, 1, 0, 7, 0);
    *B(fighter + F_SPECIAL) = 6;
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    CALL1(f_08828C04, fighter);
    RETURN(1);
}

/* A cancel into a super of `kind`: 1 when it happens. */
static uint32_t cancel_super(Cpu *c, gaddr fighter, int kind) {
    if (CALL1(f_088D30D8, fighter) != 1 || !may_cancel(fighter)) return 0;
    if (CALL1(f_0886BF84, fighter) != 1) return 0;
    CALL1(f_088D3488, fighter);
    *B(fighter + F_SPECIAL) = (uint8_t)kind;
    *B(fighter + F_SPECIAL_FLAG) = 0;
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    CALL1(f_08828C04, fighter);
    return 1;
}
SFA_FUNC(089C6ED8, cancel_super_1)  { RETURN(cancel_super(c, ARG(0), 1)); }
SFA_FUNC(089B56DC, cancel_super_7)  { RETURN(cancel_super(c, ARG(0), 7)); }
SFA_FUNC(089B9B50, cancel_super_8)  { RETURN(cancel_super(c, ARG(0), 8)); }
SFA_FUNC(089C1064, cancel_super_7b) { RETURN(cancel_super(c, ARG(0), 7)); }

/* (fighter): the computer starts special 6 at strength 2 (character 0xF without the special flag). */
SFA_FUNC(0885EA78, cpu_special_start) {
    gaddr fighter = ARG(0);
    set_state(fighter, 1, 0, 7, 0);
    *B(fighter + F_STRENGTH) = 2;
    *B(fighter + 560) = 0; *B(fighter + 561) = 0; *B(fighter + 562) = 0;
    *B(fighter + F_SPECIAL) = 6;
    *B(fighter + F_SPECIAL_FLAG) = 1;
    if (S8(fighter + F_CHARACTER) == 0xF) *B(fighter + F_SPECIAL_FLAG) = 0;
}

/* (fighter): a special's input check: neither while cancellable (+251) nor in state 1 / 0 / 3 / 3;
   both checks with (1, 1), answering the second's. */
SFA_FUNC(0886C8F4, special_check_11) {
    gaddr fighter = ARG(0);
    int in_3_3 = *B(fighter + F_STATE) == 1 && *B(fighter + F_STATE + 1) == 0
              && *B(fighter + F_STATE + 2) == 3 && *B(fighter + F_STATE + 3) == 3;
    if (S8(fighter + F_CANCEL_A) != 0 || in_3_3) { RETURN(0); return; }
    if (CALL3(f_0886C164, fighter, 1, 1) == 0) { RETURN(0); return; }
    RETURN(CALL3(f_0886C08C, fighter, 1, 1));
}


void f_08862DF8(Cpu *c);

/* (fighter): the character's routine +96 (a human) or +100 (the CPU), then kept on the screen unless
   +135 is set. */
SFA_FUNC(0885EACC, fighter_routine_by_cpu) {
    gaddr f = ARG(0), s16 = get_s(c, 0);
    gaddr table = *W(f + 416);
    uint32_t fn = *W(table + (S8(f + 373) != 0 ? 100 : 96));
    frame_alloc(c, 0x20);
    set_s(c, 0, f);
    ARG(0) = f; ARG(1) = fn;
    rt_call_indirect(c, fn);
    ARG(0) = (uint32_t)(int32_t)S8(f + 135);
    if (S8(f + 135) == 0) { ARG(0) = f; f_08862DF8(c); }
    frame_free(c, 0x20);
    set_s(c, 0, s16);
}

