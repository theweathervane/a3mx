/* Characters' steps that choose between two ways on: by who the opponent is, by whether the computer
 * plays the fighter, by a button in a window, or by a flag the move set earlier. Most hand on to one
 * of two handlers with the caller's arguments.
 *
 * Calls here set only the arguments the PSP code sets and leave the other argument registers as they
 * are (`on`, `on2`, or ARG(n) before a straight call): the handlers may read them.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../guest_mem.h"

void rt_call_indirect(Cpu *c, uint32_t addr);
void f_089AFF78(Cpu *c); void f_089B0208(Cpu *c); void f_0899DEDC(Cpu *c); void f_0899DE6C(Cpu *c);
void f_08929E18(Cpu *c); void f_08929CD0(Cpu *c); void f_0890EE6C(Cpu *c); void f_0890EF5C(Cpu *c);
void f_0892E6BC(Cpu *c); void f_089BB11C(Cpu *c); void f_089BB0F0(Cpu *c); void f_0886DEC8(Cpu *c);
void f_08910E6C(Cpu *c); void f_089110B0(Cpu *c); void f_088F61C8(Cpu *c); void f_088F65D0(Cpu *c);
void f_088F6160(Cpu *c); void f_08948810(Cpu *c); void f_0894885C(Cpu *c); void f_088FA880(Cpu *c);
void f_088FA8F0(Cpu *c); void f_088FAA74(Cpu *c); void f_088FAAE8(Cpu *c); void f_0898B67C(Cpu *c);
void f_08938718(Cpu *c); void f_089385B8(Cpu *c); void f_089376A8(Cpu *c); void f_08914BD8(Cpu *c);
void f_08914B60(Cpu *c); void f_08910BE0(Cpu *c); void f_089108D4(Cpu *c);
void f_08861674(Cpu *c);   /* (fighter, n): animation n */
void f_0886DDCC(Cpu *c);   /* (fighter): the move's step on the ground */
void f_088D3EC0(Cpu *c);   /* (part): an ending step ends the animation */
void f_088D2E04(Cpu *c);   /* (fighter, n) */
void f_088D2E54(Cpu *c);   /* (fighter, n) */
void f_0886B058(Cpu *c);   /* (fighter, kind): the throw check */
void f_0886CA2C(Cpu *c);   /* (fighter, amount): the meter */
void f_08837098(Cpu *c);   /* (fighter): counts the move */
void f_088616EC(Cpu *c);   /* (fighter, n): its animation n */
void f_08863A9C(Cpu *c);   /* (fighter, out): a byte into out */
void f_08864740(Cpu *c);   /* (fighter): it crouches */
void f_08861848(Cpu *c);   /* (fighter): its animation ticked */

#define F_SHOWN        1
#define F_6            6
#define F_STEP         7
#define F_FACING       11
#define F_AIRBORNE     73
#define F_ANIM_ENDED   75            /* bit 7 */
#define F_FLIES        76            /* s8 */
#define F_MOVING       77            /* s8 */
#define F_78           78
#define F_TIMER        82            /* s16 */
#define F_OPPONENT     92
#define F_SPEED_X      96            /* a word, 16.16 */
#define F_SPEED_Y      100
#define F_BRAKE_X      104
#define F_BRAKE_Y      108
#define F_ALT          192           /* s8: the move's other way */
#define F_SECOND       193           /* s8 */
#define F_238          238
#define F_262          262
#define F_CPU_BUTTONS  290           /* u16: bits 0, 1 the directions */
#define F_CHARACTER    338
#define F_IS_CPU       373
#define F_543          543
#define F_591          591
#define F_696          696
#define F_PRESSED      760           /* u16 */
#define F_PRESSED_2    762           /* u16 */
#define F_820          820           /* a word */
#define F_836          836           /* a word */

#define PUNCHES        0x70
#define KICKS          0x380

#define STEPS_192_OFF  0x08A6BF20u   /* 0x0892E498's handlers by step */
#define STEPS_MOVE     0x08A5FEB8u   /* 0x08914648's handlers by step */
#define STEPS_MOVE_2   0x08A5FEC8u   /* the same with +193 */

/* A call that sets only the arguments given. */
static uint32_t on(Cpu *c, GuestFunc fn, gaddr a0) { ARG(0) = a0; fn(c); return c->r[2]; }
static uint32_t on2(Cpu *c, GuestFunc fn, gaddr a0, uint32_t a1) { ARG(0) = a0; ARG(1) = a1; fn(c); return c->r[2]; }

/* A few bytes of the PSP's stack for a callee to write into. */
static gaddr stack_take(Cpu *c, uint32_t n) { c->r[29] -= n; return c->r[29]; }
static void stack_give(Cpu *c, uint32_t n) { c->r[29] += n; }

static gaddr opponent(gaddr fighter) { return *W(fighter + F_OPPONENT); }
static int32_t opponent_character(gaddr fighter) { return S8(opponent(fighter) + F_CHARACTER); }
/* A person against the computer, or the other way round. */
static int other_kind(gaddr fighter) { return S8(fighter + F_IS_CPU) != S8(opponent(fighter) + F_IS_CPU); }

/* ---- by who plays it -------------------------------------------------------------------------- */

/* (fighter): +6 = 1 and 0x089AFF78 for the computer, +6 = 2 and 0x089B0208 for a person. */
SFA_FUNC(089AFF38, step_6_by_cpu) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_IS_CPU) != 0) { ARG(1) = 1; *B(fighter + F_6) = 1; f_089AFF78(c); }
    else { ARG(1) = 2; *B(fighter + F_6) = 2; f_089B0208(c); }
}

/* (fighter): a person takes 0x0890EE6C; the computer the animation 0x22 with forward held, else
   0x0890EF5C. */
SFA_FUNC(0890EE10, anim_by_cpu_stick) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_IS_CPU) == 0) f_0890EE6C(c);
    else if (*H(fighter + F_CPU_BUTTONS) & 2) { ARG(1) = 0x22; f_08861674(c); }
    else { ARG(1) = 0; f_0890EF5C(c); }
}

/* (fighter): the computer with +193 takes 0x0898B67C; else step 2 with +262 set, the meter by 3 (1 once
   +836 is set), the move counted and the animation 15. */
SFA_FUNC(0898B5EC, step_2_meter_anim_f) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_IS_CPU) != 0 && S8(fighter + F_SECOND) != 0) { on(c, f_0898B67C, fighter); return; }
    *B(fighter + F_STEP) = 2;
    uint32_t again = *W(fighter + F_836);
    *B(fighter + F_262) = 1;
    on2(c, f_0886CA2C, fighter, again == 0 ? 3 : 1);
    on(c, f_08837098, fighter);
    on2(c, f_088616EC, fighter, 0xF);
}

/* ---- by who the opponent is ------------------------------------------------------------------- */

/* (fighter): 0x0899DEDC when the opponent is character 40, else 0x0899DE6C. */
SFA_FUNC(0899DE28, step_by_opponent_40) {
    int32_t who = opponent_character(ARG(0));
    ARG(1) = (uint32_t)who; ARG(2) = 0x28;
    if (who == 0x28) f_0899DEDC(c);
    else f_0899DE6C(c);
}

/* (fighter): 0x08929E18 against character 25 of the other kind, else 0x08929CD0. */
SFA_FUNC(08929C7C, step_by_opponent_25) {
    gaddr fighter = ARG(0), other = opponent(fighter);
    int32_t who = S8(other + F_CHARACTER);
    ARG(1) = other; ARG(2) = 0x19; ARG(3) = (uint32_t)who;
    if (who == 0x19 && other_kind(fighter)) f_08929E18(c);
    else f_08929CD0(c);
}

/* (fighter): against characters 17 and 19 the steps 0x088F61C8, against 23 the steps 0x088F65D0 (both
   with the opponent), else 0x088F6160. */
SFA_FUNC(088F60F8, step_by_opponent_17_23) {
    gaddr other = opponent(ARG(0));
    int32_t who = S8(other + F_CHARACTER);
    ARG(2) = other;
    if (who == 0x11 || who == 0x13) { ARG(1) = other; f_088F61C8(c); }
    else if (who == 0x17) { ARG(1) = other; f_088F65D0(c); }
    else { ARG(1) = (uint32_t)who; f_088F6160(c); }
}

/* (fighter): the next step, shown: against character 2 or 36 of the other kind step 2 and 0x0894885C;
   else 0x08948810. */
SFA_FUNC(0894879C, entrance_by_opponent) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = (uint8_t)(*B(fighter + F_STEP) + 1);
    *B(fighter + F_SHOWN) = 1;
    int32_t who = opponent_character(fighter);
    if ((who == 2 || who == 0x24) && other_kind(fighter)) {
        ARG(1) = 2; *B(fighter + F_STEP) = 2;
        f_0894885C(c);
    } else f_08948810(c);
}

/* ---- by a flag the move set ------------------------------------------------------------------- */

/* (fighter): with +192 the step 0x0892E6BC; else the step's handler (STEPS_192_OFF) and the move's
   step on the ground. */
SFA_FUNC(0892E498, step_by_192) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_ALT) != 0) { on(c, f_0892E6BC, fighter); return; }
    gaddr handler = *W(STEPS_192_OFF + (uint32_t)*B(fighter + F_STEP) * 4);
    ARG(1) = handler;
    rt_call_indirect(c, handler);
    on(c, f_0886DDCC, fighter);
}

/* (fighter): a move's step: with +192, +696 set and 0x08914B60 at step 0 or 0x08914BD8 later; else
   +696 cleared and the step's handler from STEPS_MOVE (STEPS_MOVE_2 with +193). */
SFA_FUNC(08914648, move_step_by_192) {
    gaddr fighter = ARG(0);
    uint32_t step = *B(fighter + F_STEP);
    if (S8(fighter + F_ALT) != 0) {
        ARG(1) = step; ARG(2) = 1;
        *B(fighter + F_696) = 1;
        if (step != 0) f_08914BD8(c);
        else f_08914B60(c);
        return;
    }
    gaddr table = S8(fighter + F_SECOND) != 0 ? STEPS_MOVE_2 : STEPS_MOVE;
    *B(fighter + F_696) = 0;
    gaddr handler = *W(table + step * 4);
    ARG(1) = handler; ARG(2) = table;
    rt_call_indirect(c, handler);
}

/* (fighter): after the ending step, once it stands still: the next step into the air. With +820 set
   it leaps up (+78 by its facing, 0x089BB0F0 or 0x089BB11C, 6.0 up with gravity 0x6000); else across
   (12.0 along its facing and 4.0 up with gravity 0x4000, with 0x088D2E04 (0x13) and 0x088D2E54 (0x54)).
   Then 0x0886DEC8 while it flies, else the move's step on the ground. */
SFA_FUNC(089BBFFC, leap_start_by_820) {
    gaddr fighter = ARG(0);
    f_088D3EC0(c);
    if (S8(fighter + F_MOVING) == 0) {
        *B(fighter + F_STEP) = (uint8_t)(*B(fighter + F_STEP) + 1);
        *B(fighter + F_AIRBORNE) = 1;
        uint32_t up = *W(fighter + F_820);
        *B(fighter + F_591) = 1;
        uint8_t facing = *B(fighter + F_FACING);
        if (up != 0) {
            if (facing != 0) { *B(fighter + F_78) = 2; on(c, f_089BB0F0, fighter); }
            else { *B(fighter + F_78) = 1; on(c, f_089BB11C, fighter); }
            *W(fighter + F_SPEED_Y) = 0x60000; *W(fighter + F_BRAKE_Y) = 0xFFFFA000u;
        } else {
            *W(fighter + F_SPEED_X) = 0xC0000; *W(fighter + F_BRAKE_X) = 0;
            *W(fighter + F_SPEED_Y) = 0x40000; *W(fighter + F_BRAKE_Y) = 0xFFFFC000u;
            *B(fighter + F_78) = 2;
            if (facing == 0) {
                uint32_t vx = *W(fighter + F_SPEED_X), ax = *W(fighter + F_BRAKE_X);
                *B(fighter + F_78) = 1;
                *W(fighter + F_SPEED_X) = 0 - vx; *W(fighter + F_BRAKE_X) = 0 - ax;
            }
            on2(c, f_088D2E04, fighter, 0x13);
            on2(c, f_088D2E54, fighter, 0x54);
        }
    }
    if (S8(fighter + F_FLIES) != 0) on(c, f_0886DEC8, fighter);
    else on(c, f_0886DDCC, fighter);
}

/* (fighter): with +77 clear and 0x08938718 agreeing, 0x08863A9C fills a byte for +78 and the next step
   starts (0x089385B8); else 0x089376A8, and at the animation's end the opponent's +543 = 5, +262
   cleared and the fighter crouches, otherwise its animation ticks. */
SFA_FUNC(0893851C, step_or_crouch_at_end) {
    gaddr fighter = ARG(0);
    gaddr sp = stack_take(c, 0x20);
    int next = S8(fighter + F_MOVING) == 0 && on(c, f_08938718, fighter) != 0;
    if (next) {
        on2(c, f_08863A9C, fighter, sp + 16);
        uint8_t v = *B(sp + 16);
        ARG(1) = v;
        *B(fighter + F_78) = v;
        on(c, f_089385B8, fighter);
    } else {
        on(c, f_089376A8, fighter);
        if (S8(fighter + F_ANIM_ENDED) < 0) {
            *B(opponent(fighter) + F_543) = 5;
            *B(fighter + F_262) = 0;
            on(c, f_08864740, fighter);
        } else on(c, f_08861848, fighter);
    }
    stack_give(c, 0x20);
}

/* ---- by a button ------------------------------------------------------------------------------ */

/* (fighter): while the wait (+82) runs a kick goes to the strength's handler (0x089110B0); else
   0x08910E6C. */
SFA_FUNC(08910E08, kick_window) {
    gaddr fighter = ARG(0);
    int32_t wait = S16(fighter + F_TIMER);
    if (wait == 0) { f_08910E6C(c); return; }
    uint32_t pressed = *H(fighter + F_PRESSED);
    *H(fighter + F_TIMER) = (uint16_t)(wait - 1);
    if (pressed & KICKS) f_089110B0(c);
    else f_08910E6C(c);
}

/* A falling attack's follow-up on one of `buttons`: with a direction held, an opponent whose +238 is
   clear and the throw check passing, the throw's start; else the attack's. Nothing while rising or with
   none of the buttons down. */
static void fall_follow_up(Cpu *c, uint32_t buttons, uint32_t kind, GuestFunc grab, GuestFunc attack) {
    gaddr fighter = ARG(0);
    if ((int32_t)*W(fighter + F_SPEED_Y) >= 0) return;
    if (((*H(fighter + F_PRESSED) | *H(fighter + F_PRESSED_2)) & buttons) == 0) return;
    if ((*H(fighter + F_CPU_BUTTONS) & 3) != 0 && S8(opponent(fighter) + F_238) == 0
        && on2(c, f_0886B058, fighter, kind) != 0) { on(c, grab, fighter); return; }
    on(c, attack, fighter);
}
SFA_FUNC(088FA7FC, fall_follow_up_punch) { fall_follow_up(c, PUNCHES, 0x5E, f_088FA880, f_088FA8F0); }
SFA_FUNC(088FA9F0, fall_follow_up_kick)  { fall_follow_up(c, KICKS, 0x5F, f_088FAA74, f_088FAAE8); }

/* (fighter): with no punch down its animation ticks; with one, a drop (0x08910BE0) when +238 or +696
   is set or the throw check fails, else the hop (0x089108D4). */
SFA_FUNC(08910830, punch_drop_or_hop) {
    gaddr fighter = ARG(0);
    uint32_t punch = (uint32_t)(*H(fighter + F_PRESSED) | *H(fighter + F_PRESSED_2)) & PUNCHES;
    if (punch == 0) on(c, f_08861848, fighter);
    else if (S8(fighter + F_238) != 0 || S8(fighter + F_696) != 0) on(c, f_08910BE0, fighter);
    else if (on2(c, f_0886B058, fighter, 0x5F) != 0) on(c, f_089108D4, fighter);
    else on(c, f_08910BE0, fighter);
}
