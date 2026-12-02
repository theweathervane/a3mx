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

/* ---- entrances by who the opponent is --------------------------------------------------------- */

void f_0890E804(Cpu *c); void f_0890E400(Cpu *c); void f_0890E248(Cpu *c);
void f_08924C28(Cpu *c); void f_08924E58(Cpu *c); void f_0892540C(Cpu *c); void f_08924B90(Cpu *c);
void f_0897AA50(Cpu *c); void f_0897AA00(Cpu *c);
void f_08821368(Cpu *c);   /* (): a random number */

/* A random number, with a0 as the PSP code leaves it (`a0`). */
static uint32_t random_with(Cpu *c, uint32_t a0) { return on(c, f_08821368, a0); }

/* (fighter): against character 0x1B, of the other kind 0x0890E804, of the same one 0x0890E400 or
   0x0890E248 by chance; against anyone else the same two by chance the other way round. */
SFA_FUNC(0890E190, entrance_by_opponent_0e190) {
    gaddr fighter = ARG(0), other = opponent(fighter);
    if (S8(other + F_CHARACTER) == 0x1B) {
        if (other_kind(fighter)) on(c, f_0890E804, fighter);
        else on(c, (random_with(c, 0) & 1) ? f_0890E400 : f_0890E248, fighter);
    } else on(c, (random_with(c, other) & 1) ? f_0890E248 : f_0890E400, fighter);
}

/* (fighter): shown; against character 0 the computer always, and a person half the time, goes by its
   choice (0x08924C28). Otherwise: with the computer on either side against character 5, step 8 and
   0x08924E58; against character 0x26 the three animations in a row; else step 1 and 0x08924B90. */
SFA_FUNC(08924ABC, entrance_by_opponent_24abc) {
    gaddr fighter = ARG(0), other = opponent(fighter);
    *B(fighter + F_SHOWN) = 1;
    if (S8(other + F_CHARACTER) == 0) {
        int by_choice = S8(fighter + F_IS_CPU) != 0 || (int32_t)(random_with(c, 0) & 0xF) < 8;
        if (by_choice) { on(c, f_08924C28, fighter); return; }
    }
    int cpu = (S8(fighter + F_IS_CPU) | S8(other + F_IS_CPU)) != 0;
    int32_t who = S8(other + F_CHARACTER);
    if (cpu && who == 5) { *B(fighter + F_STEP) = 8; on(c, f_08924E58, fighter); }
    else if (who == 0x26) on(c, f_0892540C, fighter);
    else { *B(fighter + F_STEP) = 1; on(c, f_08924B90, fighter); }
}

/* (fighter): against character 7 of the other kind step 2 and 0x0897AA50; everyone else step 1 and
   0x0897AA00. */
SFA_FUNC(0897A990, entrance_by_opponent_7a990) {
    gaddr fighter = ARG(0), other = opponent(fighter);
    int32_t who = S8(other + F_CHARACTER);
    ARG(1) = 1; ARG(2) = 7; ARG(3) = (uint32_t)who;
    if (who == 7 && S8(fighter + F_IS_CPU) != S8(other + F_IS_CPU)) {
        ARG(1) = 2; *B(fighter + F_STEP) = 2;
        f_0897AA50(c);
    } else {
        *B(fighter + F_STEP) = 1;
        f_0897AA00(c);
    }
}

/* ---- two moves' steps ------------------------------------------------------------------------- */

void f_0886469C(Cpu *c);   /* (fighter): it stands */
void f_088F0BEC(Cpu *c); void f_088F0C48(Cpu *c); void f_088F0B94(Cpu *c);
void f_088F1E74(Cpu *c);   /* (fighter): the pair of objects */
void f_089028AC(Cpu *c); void f_08902698(Cpu *c);
void f_0886E3CC(Cpu *c);   /* (fighter, strength, 8): the shake */

#define F_HIT_STOPPED  123           /* s8 */
#define F_260          260
#define F_OPPONENT_OBJ 296           /* the object of the opponent's: +5 its step */
#define F_HEALTH       112           /* s16 */
#define F_REACH        508           /* s16 */
#define CPU_HOLDS      0x08A514ECu   /* s16 by +193: how long the computer holds */
#define SHAKES         0x08A512C8u   /* by strength */

/* (fighter): at the animation's end it stands; until its cue 0x088F0BEC. On the cue: without +123 step
   7 and 0x088F0C48; with it step 4: with fewer than 7 frames left, or not within 96 on the ground of a
   live opponent whose +296 object's step is clear, 0x088F0B94; else step 8: +260 cleared, 0x20
   forward, the pair of objects and the animation 0x2C. */
SFA_FUNC(088F0A78, move_step_f0a78) {
    gaddr fighter = ARG(0), other = opponent(fighter);
    if (S8(fighter + F_ANIM_ENDED) < 0) { on(c, f_0886469C, fighter); return; }
    if (S8(fighter + F_MOVING) >= 0) { on(c, f_088F0BEC, fighter); return; }
    *B(fighter + F_MOVING) = 0;
    int32_t held = S8(fighter + F_HIT_STOPPED);
    *B(fighter + F_STEP) = 7;
    if (held == 0) { on(c, f_088F0C48, fighter); return; }
    int32_t left = S16(fighter + F_TIMER);
    *B(fighter + F_STEP) = 4;
    if (left < 7) { on(c, f_088F0B94, fighter); return; }
    int32_t reach = S16(fighter + F_REACH);
    *B(fighter + F_260) = 0;
    if (reach < 96 && S8(fighter + F_AIRBORNE) == 0 && *B(*W(other + F_OPPONENT_OBJ) + 5) == 0
        && S16(other + F_HEALTH) >= 0) {
        uint8_t facing = *B(fighter + F_FACING);
        *B(fighter + F_STEP) = 8;
        int32_t x = S16(fighter + 18);
        *H(fighter + 18) = (uint16_t)(facing != 0 ? x + 0x20 : x - 0x20);
        on(c, f_088F1E74, fighter);
        on2(c, f_088616EC, fighter, 0x2C);
    } else on(c, f_088F0B94, fighter);
}

/* (fighter): a held move's first step: ticked until the cue; then step 2 for 0xF frames: the computer
   holds as long as CPU_HOLDS says and goes on as 0x089028AC; a person gets the strength's shake and
   goes on as 0x08902698. */
SFA_FUNC(089025F4, held_move_first) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_MOVING) == 0) { on(c, f_08861848, fighter); return; }
    *B(fighter + F_STEP) = 2;
    int32_t cpu = S8(fighter + F_IS_CPU);
    *H(fighter + F_TIMER) = 0xF;
    if (cpu != 0) {
        *H(fighter + F_TIMER) = (uint16_t)S16(CPU_HOLDS + (uint32_t)(S8(fighter + F_SECOND) * 2));
        on(c, f_089028AC, fighter);
    } else {
        ARG(0) = fighter; ARG(1) = *B(SHAKES + (uint32_t)(int32_t)S8(fighter + 194)); ARG(2) = 8; f_0886E3CC(c);
        on(c, f_08902698, fighter);
    }
}

void f_089078C0(Cpu *c); void f_08907914(Cpu *c); void f_08907700(Cpu *c);

/* (fighter): by the animation's flags: at its end 0x089078C0; on its second flag (+76) the follow-up
   by button (0x08907914); else 0x08907700. */
SFA_FUNC(089076A8, step_by_anim_flags) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_ANIM_ENDED) < 0) f_089078C0(c);
    else if (S8(fighter + F_FLIES) < 0) f_08907914(c);
    else f_08907700(c);
}

/* ---- dives, leaps and repeats on the way down; an air move by button; another entrance ---------- */

void f_088FA7FC(Cpu *c); void f_088FA9F0(Cpu *c);   /* a person's checks for a hit on the way down */
void f_088FA730(Cpu *c); void f_088FA924(Cpu *c);   /* the computer's */
void f_08912FEC(Cpu *c);
void f_0887C614(Cpu *c);   /* (fighter): the landing's sound */
void f_08910830(Cpu *c); void f_089107E8(Cpu *c); void f_089166B0(Cpu *c);
void f_089216B4(Cpu *c); void f_08921988(Cpu *c); void f_08921850(Cpu *c); void f_08921940(Cpu *c);
void f_08867BB0(Cpu *c);   /* (fighter, n): presses */
void f_089218B8(Cpu *c);   /* (fighter, kick) */
void f_0886163C(Cpu *c);   /* (fighter, n) */
void f_08821330(Cpu *c);   /* (fighter): an object to fly in from */
void f_0887CF24(Cpu *c);   /* (fighter, at): the trail objects */
void f_0887C408(Cpu *c);   /* (fighter, side, n): a cue */

#define F_FLOOR_       132           /* s16 */
#define F_696_         696
#define F_702          702
#define F_HELD_        752           /* u16 */
#define DIVE_PULLS     0x08A49874u   /* by strength */

/* (fighter): a dive's flight: ticked and moved by hand (along its facing, with its pulls). Down at the
   floor: step 4, crouching, flagged, the strength's pull from DIVE_PULLS and the animation 0x32 +
   strength. Still up: the two checks for a hit on the way down (a person's or the computer's). */
SFA_FUNC(088FA62C, dive_flight) {
    gaddr fighter = ARG(0);
    f_08861848(c);
    uint8_t facing = *B(fighter + F_FACING);
    uint32_t x = *W(fighter + 16), vx = *W(fighter + F_SPEED_X);
    int32_t floor = S16(fighter + F_FLOOR_);
    uint32_t y = *W(fighter + 20), vy = *W(fighter + F_SPEED_Y), ax = *W(fighter + F_BRAKE_X);
    *W(fighter + 16) = facing != 0 ? x + vx : x - vx;
    *W(fighter + 20) = y + vy;
    *W(fighter + F_SPEED_X) = vx + ax;
    *W(fighter + F_SPEED_Y) = vy + *W(fighter + F_BRAKE_Y);
    if (floor >= S16(fighter + 22)) {
        *B(fighter + F_STEP) = 4;
        int32_t strength = S8(fighter + 194);
        *B(fighter + F_AIRBORNE) = 0;
        *H(fighter + 22) = (uint16_t)floor;
        *B(fighter + F_696_) = 1;
        *W(fighter + F_BRAKE_X) = *W(DIVE_PULLS + (uint32_t)(strength << 2));
        *B(fighter + 235) = 1;
        on2(c, f_088616EC, fighter, (uint32_t)(strength + 0x32) & 0xFFFF);
    } else if (S8(fighter + F_IS_CPU) == 0) { on(c, f_088FA7FC, fighter); on(c, f_088FA9F0, fighter); }
    else { on(c, f_088FA730, fighter); on(c, f_088FA924, fighter); }
}

/* (fighter): a leap's way down after 0x08912FEC: ticked while it rises. Falling, below the floor it
   lands: step 7, +262 cleared, the landing's sound and the animation 0xB. Else a person goes by
   0x08910830, the computer by the timed 0x089107E8, clearing the opponent's +696 when the opponent is
   not at a wall (+238). */
SFA_FUNC(089106D4, leap_down) {
    gaddr fighter = ARG(0), other = opponent(fighter);
    f_08912FEC(c);
    if (!(*W(fighter + F_SPEED_Y) & 0x80000000u)) { on(c, f_08861848, fighter); return; }
    int32_t floor = S16(fighter + F_FLOOR_);
    if (S16(fighter + 22) < floor) {
        *B(fighter + F_STEP) = 7;
        *W(fighter + 20) = (uint32_t)floor << 16;
        *B(fighter + F_AIRBORNE) = 0;
        *B(fighter + F_262) = 0;
        on(c, f_0887C614, fighter);
        on2(c, f_088616EC, fighter, 0xB);
    } else if (S8(fighter + F_IS_CPU) == 0) on(c, f_08910830, fighter);
    else if (S8(other + F_238) != 0) on(c, f_089107E8, fighter);
    else { *B(other + F_696_) = 0; on(c, f_089107E8, fighter); }
}

/* (fighter): a move's repeat by strength: the light one is 0x089166B0. The others move on by hand until
   the count (+0x338) is 2 and are ticked to the animation's end; then the count goes up: before 3 step 1
   with the animation 0x2E + strength; at 3 step 4 with the animation 0x3A for the medium one and 0x3B
   for the heavy, which without the opponent's +702 ends instead (it stands). */
SFA_FUNC(0891675C, repeat_step_1675c) {
    gaddr fighter = ARG(0), other = opponent(fighter);
    int32_t strength = S8(fighter + 194);
    ARG(1) = (uint32_t)strength; ARG(2) = other;
    if (strength == 0) { f_089166B0(c); return; }
    gaddr count = fighter + 0x334 + 4;
    ARG(1) = fighter + 0x334;
    if (S8(count) != 2) {
        uint32_t x = *W(fighter + 16), v = *W(fighter + F_SPEED_X), a = *W(fighter + F_BRAKE_X);
        *W(fighter + 16) = x + v;
        *W(fighter + F_SPEED_X) = v + a;
    }
    if (!(S8(fighter + F_ANIM_ENDED) & 0x80)) { f_08861848(c); return; }
    int32_t n = S8(count) + 1;
    *B(count) = (uint8_t)n;
    strength = S8(fighter + 194);
    if ((int8_t)n != 3) { *B(fighter + F_STEP) = 1; on2(c, f_088616EC, fighter, (uint32_t)(strength + 0x2E) & 0xFFFF); }
    else if (strength != 1 && S8(other + F_702) == 0) f_0886469C(c);
    else { *B(fighter + F_STEP) = 4; on2(c, f_088616EC, fighter, strength == 1 ? 0x3A : 0x3B); }
}

/* (fighter): an air move's person side (the computer's is 0x089216B4): 0x08921988, then 0x08921940
   once 0x08921850 says so. Rising it is ticked; falling, a kick held or just pressed turns it into one
   of three others (0x089218B8 with 0, 1 or 2 for the light, medium and heavy kick); without one it is
   ticked. */
SFA_FUNC(089215B8, air_move_player) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_IS_CPU) != 0) { on(c, f_089216B4, fighter); return; }
    on(c, f_08921988, fighter);
    if (on(c, f_08921850, fighter) != 0) { on(c, f_08921940, fighter); return; }
    if ((int32_t)*W(fighter + F_SPEED_Y) >= 0) { on(c, f_08861848, fighter); return; }
    uint32_t pressed = on2(c, f_08867BB0, fighter, 0x2B) & 0xFFFF;
    uint32_t held = *H(fighter + F_HELD_);
    int which = -1;
    for (int k = 0; k < 3 && which < 0; k++) if ((held & (0x10u << k)) || (pressed & (0x80u << k))) which = k;
    if (which < 0) on(c, f_08861848, fighter);
    else on2(c, f_089218B8, fighter, (uint32_t)which);
}

/* (fighter): an entrance by who the opponent is. Character 0: part 7, +234 set, 0x13 frames, +100 from
   where it stands, the cue 0x33. Characters 2 and 0x24: part 2, flying in at 7.0 from the far side of
   what 0x08821330 returns (0x30 before it facing right, 0x1B0 past it facing left), +108 from it too,
   with the trail objects, the cue 0x221 and the animation 0x32. Anyone else: the next part, turned
   round, the cue 0x33. */
SFA_FUNC(08961CFC, entrance_by_opponent_61cfc) {
    gaddr fighter = ARG(0);
    int32_t who = opponent_character(fighter);
    *B(fighter + F_SHOWN) = 1;
    if (who == 0) {
        *B(fighter + F_6) = 7;
        *B(fighter + 234) = 1;
        uint32_t at = *W(fighter + 16);
        *H(fighter + F_TIMER) = 0x13;
        *W(fighter + F_SPEED_Y) = at;
        on2(c, f_0886163C, fighter, 0x33);
    } else if (who == 2 || who == 0x24) {
        *B(fighter + F_6) = 2;
        gaddr from = on(c, f_08821330, fighter);
        *W(fighter + F_SPEED_Y) = *W(fighter + 16);
        int32_t off;
        if (*B(fighter + F_FACING) != 0) {
            *W(fighter + F_SPEED_X) = 0x70000;
            *H(fighter + 18) = (uint16_t)(S16(from + 18) - 0x30);
            off = 0xA0;
        } else {
            *W(fighter + F_SPEED_X) = 0xFFF90000u;
            *H(fighter + 18) = (uint16_t)(S16(from + 18) + 0x1B0);
            off = 0xE0;
        }
        int32_t base = S16(from + 18);
        *B(fighter + 10) = 0;
        *W(fighter + F_BRAKE_Y) = (uint32_t)(base + off) << 16;
        ARG(2) = from;
        on2(c, f_0887CF24, fighter, fighter + 0xA);
        ARG(0) = fighter; ARG(1) = (uint32_t)(int32_t)S8(fighter + 337); ARG(2) = 0x221; f_0887C408(c);
        on2(c, f_088616EC, fighter, 0x32);
    } else {
        uint8_t facing = *B(fighter + F_FACING);
        *B(fighter + F_6) = (uint8_t)(*B(fighter + F_6) + 1);
        *B(fighter + F_FACING) = facing ^ 1;
        on2(c, f_0886163C, fighter, 0x33);
    }
}

/* ---- by stance (+192) and the move's other way (+193) ---------------------------------------------- */

void f_08909110(Cpu *c); void f_089091D8(Cpu *c); void f_089093BC(Cpu *c);
void f_08910D94(Cpu *c); void f_08910D44(Cpu *c);
void f_08925760(Cpu *c); void f_0892582C(Cpu *c); void f_08925A84(Cpu *c); void f_08925AFC(Cpu *c);
void f_0892A258(Cpu *c); void f_0892A15C(Cpu *c); void f_0886D678(Cpu *c); void f_0892B188(Cpu *c);
void f_08863114(Cpu *c);
void f_08943028(Cpu *c); void f_08942D54(Cpu *c); void f_08942C80(Cpu *c); void f_08942894(Cpu *c);
void f_08966B54(Cpu *c); void f_08966EF8(Cpu *c); void f_08966C60(Cpu *c); void f_08967024(Cpu *c);
void f_0896709C(Cpu *c);
void f_0896BA88(Cpu *c); void f_0896B800(Cpu *c); void f_089897BC(Cpu *c); void f_0898958C(Cpu *c);
void f_08989878(Cpu *c);

#define F_SPECIAL_FLAG 235
#define F_STRENGTH     194
#define F_TOWARDS      697
#define F_CHOICE       386           /* s8 */
#define STRENGTH_MOVES_6A374  0x08A6A374u   /* by strength */
#define PICKS_DD40     0x08A8DD40u   /* four handlers, one at random */

/* Standing (+696 cleared): the second way's handler with +193, else the first's. */
static void standing(Cpu *c, gaddr fighter, GuestFunc second, GuestFunc first) {
    *B(fighter + F_696) = 0;
    if (S8(fighter + F_SECOND) != 0) second(c); else first(c);
}

/* (fighter): crouching (+192) 0x089093BC; else standing, 0x089091D8 with +193 or 0x08909110. */
SFA_FUNC(089090B4, move_by_192_090b4) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_ALT) != 0) { f_089093BC(c); return; }
    standing(c, fighter, f_089091D8, f_08909110);
}

/* (fighter): the computer goes by distance (0x08910D44); a person pressing a kick 0x089110B0, else
   0x08910D94. */
SFA_FUNC(08910CE4, by_kick_or_distance) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_IS_CPU) != 0) f_08910D44(c);
    else if (*H(fighter + F_PRESSED) & KICKS) f_089110B0(c);
    else f_08910D94(c);
}

/* (fighter): crouching (+192, +696 set) 0x08925A84 then 0x08925AFC; else standing: with +193 the
   strength's own move (STRENGTH_MOVES_6A374), without it 0x08925760 then 0x0892582C. */
SFA_FUNC(089256AC, move_by_192_256ac) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_ALT) != 0) {
        *B(fighter + F_696) = 1;
        if (*B(fighter + F_STEP) != 0) f_08925AFC(c); else f_08925A84(c);
        return;
    }
    *B(fighter + F_696) = 0;
    if (S8(fighter + F_SECOND) != 0)
        rt_call_indirect(c, *W(STRENGTH_MOVES_6A374 + ((uint32_t)S8(fighter + F_STRENGTH) << 2)));
    else if (*B(fighter + F_STEP) != 0) f_0892582C(c);
    else f_08925760(c);
}

/* (fighter): crouching (+192) 0x0892A258; else standing: with +193 0x0892A15C; without it first a
   start (facing the opponent, flagged, 0x0892B188, 0x08863114, the meter by the strength and the
   animation twice the strength), then 0x0886D678. */
SFA_FUNC(0892A0A0, move_by_192_2a0a0) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_ALT) != 0) { f_0892A258(c); return; }
    *B(fighter + F_696) = 0;
    if (S8(fighter + F_SECOND) != 0) { f_0892A15C(c); return; }
    if (*B(fighter + F_STEP) != 0) { f_0886D678(c); return; }
    *B(fighter + F_STEP) = 1;
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    on(c, f_0892B188, fighter);
    on(c, f_08863114, fighter);
    int32_t strength = S8(fighter + F_STRENGTH);
    on2(c, f_0886CA2C, fighter, (uint32_t)strength);
    on2(c, f_08861674, fighter, (uint32_t)(strength << 1) & 0xFFFF);
}

/* (fighter): +192 = 2 0x08943028, another +192 0x08942D54; else standing, 0x08942C80 with +193 or
   0x08942894. */
SFA_FUNC(0894281C, move_by_192_4281c) {
    gaddr fighter = ARG(0);
    int32_t alt = S8(fighter + F_ALT);
    ARG(1) = (uint32_t)alt; ARG(2) = 2;
    if (alt == 2) { f_08943028(c); return; }
    if (alt != 0) { f_08942D54(c); return; }
    ARG(1) = (uint32_t)S8(fighter + F_SECOND);
    standing(c, fighter, f_08942C80, f_08942894);
}

/* (fighter): crouching (+192, +696 set) 0x08967024 then 0x0896709C; else standing: without +193
   0x08966B54; with it 0x08966EF8 for no choice (-1), else 0x08966C60. */
SFA_FUNC(08966AB4, move_by_192_66ab4) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_ALT) != 0) {
        *B(fighter + F_696) = 1;
        if (*B(fighter + F_STEP) != 0) f_0896709C(c); else f_08967024(c);
        return;
    }
    *B(fighter + F_696) = 0;
    if (S8(fighter + F_SECOND) == 0) f_08966B54(c);
    else if (S8(fighter + F_CHOICE) == -1) f_08966EF8(c);
    else f_08966C60(c);
}

/* ---- picks by the opponent ------------------------------------------------------------------------- */

/* (fighter): against character 0xC of the other kind 0x0896B800; against 0x29 0x0896BA88; else one of
   the four at PICKS_DD40 at random. */
SFA_FUNC(0896AE7C, pick_by_opponent_6ae7c) {
    gaddr fighter = ARG(0);
    int32_t who = opponent_character(fighter);
    if (who == 0xC && other_kind(fighter)) { on(c, f_0896B800, fighter); return; }
    if (who == 0x29) { on(c, f_0896BA88, fighter); return; }
    uint32_t pick = random_with(c, (uint32_t)who) & 3;
    ARG(0) = fighter;
    rt_call_indirect(c, *W(PICKS_DD40 + (pick << 2)));
}

/* (fighter): the computer against a person's character 0xD or 7 takes 0x0898958C; else 0x089897BC or
   0x08989878 at random. */
SFA_FUNC(089894F8, pick_by_opponent_894f8) {
    gaddr fighter = ARG(0), other = opponent(fighter);
    int32_t who = S8(other + F_CHARACTER);
    if (S8(fighter + F_IS_CPU) != 0 && S8(other + F_IS_CPU) == 0 && (who == 0xD || who == 7)) {
        on(c, f_0898958C, fighter);
        return;
    }
    f_08821368(c);
    on(c, (c->r[2] & 1) ? f_089897BC : f_08989878, fighter);
}

#define STEPS_924D0    0x08A924D0u   /* standing */
#define STEPS_924D8    0x08A924D8u   /* standing, +193 */
#define STEPS_924EC    0x08A924ECu   /* +0x338 */
#define STEPS_924F8    0x08A924F8u   /* crouching */

/* (fighter): its step's handler: standing (+696 cleared) from STEPS_924D8 with +193, STEPS_924EC with
   +0x338, else STEPS_924D0; crouching (+696 set) from STEPS_924F8, or STEPS_924EC with +0x338 and no
   +193. */
SFA_FUNC(0897AFA4, fighter_step_by_flags_4) {
    gaddr fighter = ARG(0);
    int second = S8(fighter + F_SECOND) != 0, g = S8(fighter + 0x338) != 0;
    gaddr steps;
    if (S8(fighter + F_ALT) == 0) {
        *B(fighter + F_696) = 0;
        steps = second ? STEPS_924D8 : g ? STEPS_924EC : STEPS_924D0;
    } else {
        ARG(3) = 1;
        *B(fighter + F_696) = 1;
        steps = second ? STEPS_924F8 : g ? STEPS_924EC : STEPS_924F8;
    }
    uint32_t handler = *W(steps + ((uint32_t)*B(fighter + F_STEP) << 2));
    ARG(1) = handler; ARG(2) = steps;
    rt_call_indirect(c, handler);
}

/* ---- a standing fighter's next move ---------------------------------------------------------------- */

void f_0885B640(Cpu *c);   /* (fighter): the computer's choice */
void f_08866824(Cpu *c);   /* (fighter, calling): whether the partner may come (partners.c) */
void f_08862164(Cpu *c);   /* (fighter): the partner called in */
void f_08863B40(Cpu *c); void f_08863D4C(Cpu *c); void f_088639C0(Cpu *c); void f_088639CC(Cpu *c);
void f_08861E94(Cpu *c); void f_08861EDC(Cpu *c); void f_08861D5C(Cpu *c); void f_08861D78(Cpu *c);
void f_088623BC(Cpu *c); void f_0886163C(Cpu *c); void f_08862484(Cpu *c); void f_088628EC(Cpu *c);
void f_0886469C(Cpu *c);

/* (fighter): the computer's choice (0x0885B640); a person's is the first that applies: the partner
   standing by called in; four checks each with its start; 0x088623BC with the next step and the move
   0xD past its cue; 0x08862484 with 0x088628EC; at the animation's end 0x0886469C; else it faces the
   opponent and its animation ticks. */
SFA_FUNC(0885B4E4, standing_next_move) {
    static const GuestFunc check[4] = { f_08863B40, f_088639C0, f_08861E94, f_08861D5C };
    static const GuestFunc start[4] = { f_08863D4C, f_088639CC, f_08861EDC, f_08861D78 };
    gaddr fighter = ARG(0);
    if (S8(fighter + F_IS_CPU) != 0) { on(c, f_0885B640, fighter); return; }
    if (on2(c, f_08866824, fighter, 0) != 0) { on(c, f_08862164, fighter); return; }
    for (int i = 0; i < 4; i++)
        if (on(c, check[i], fighter) != 0) { on(c, start[i], fighter); return; }
    if (on(c, f_088623BC, fighter) != 0) {
        *B(fighter + F_STEP) = (uint8_t)(*B(fighter + F_STEP) + 1);
        on2(c, f_0886163C, fighter, ((uint32_t)(int32_t)S8(fighter + F_MOVING) + 0xD) & 0xFFFF);
        return;
    }
    if (on(c, f_08862484, fighter) != 0) { on(c, f_088628EC, fighter); return; }
    if (S8(fighter + F_ANIM_ENDED) & 0x80) { on(c, f_0886469C, fighter); return; }
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    on(c, f_08861848, fighter);
}

/* (fighter): its step's handler from one of four tables: standing (+696 cleared) the first, or the
   second with +193; crouching (+696 set) the third, or the fourth with +193. */
static void step_by_flags(Cpu *c, const gaddr steps[4]) {
    gaddr fighter = ARG(0);
    int crouching = S8(fighter + F_ALT) != 0, second = S8(fighter + F_SECOND) != 0;
    gaddr table = steps[(crouching ? 2 : 0) + (second ? 1 : 0)];
    *B(fighter + F_696) = crouching ? 1 : 0;
    uint32_t handler = *W(table + ((uint32_t)*B(fighter + F_STEP) << 2));
    ARG(3) = crouching ? 1 : 0; ARG(2) = table; ARG(1) = handler;
    rt_call_indirect(c, handler);
}
SFA_FUNC(08972834, fighter_step_by_flags_1) {
    static const gaddr steps[4] = { 0x08A8FF4Cu, 0x08A8FF58u, 0x08A8FF6Cu, 0x08A8FF88u };
    step_by_flags(c, steps);
}
SFA_FUNC(089B86E8, fighter_step_by_flags_2) {
    static const gaddr steps[4] = { 0x08AAA018u, 0x08AAA034u, 0x08AAA040u, 0x08AAA048u };
    step_by_flags(c, steps);
}

/* (fighter): its step's handler: standing (+192 = 0, +696 cleared) from 0x08AB14DC (0x08AB14FC with
   +193); crouching (+192 = 1, +696 set) from 0x08AB1518 (0x08AB1520 with +193); any other +192
   (+696 cleared) from 0x08AB152C. */
SFA_FUNC(089BF93C, fighter_step_by_flags_3) {
    gaddr fighter = ARG(0);
    int32_t alt = S8(fighter + F_ALT);
    int second = S8(fighter + F_SECOND) != 0;
    gaddr steps;
    if (alt == 0) { *B(fighter + F_696) = 0; steps = second ? 0x08AB14FCu : 0x08AB14DCu; }
    else if (alt == 1) { ARG(3) = (uint32_t)S8(fighter + F_SECOND); *B(fighter + F_696) = 1; steps = second ? 0x08AB1520u : 0x08AB1518u; }
    else { ARG(3) = (uint32_t)alt; *B(fighter + F_696) = 0; steps = 0x08AB152Cu; }
    uint32_t handler = *W(steps + ((uint32_t)*B(fighter + F_STEP) << 2));
    ARG(2) = steps; ARG(1) = handler;
    rt_call_indirect(c, handler);
}

#define STEPS_236_CPU   0x08A9BF0Cu   /* by +236 */
#define STEPS_236_HUMAN 0x08A9BEE4u

/* (fighter): its step by its special (+236) from the computer's table or a person's. */
SFA_FUNC(0899F354, step_236_by_cpu) {
    gaddr fighter = ARG(0);
    gaddr table = S8(fighter + F_IS_CPU) != 0 ? STEPS_236_CPU : STEPS_236_HUMAN;
    uint32_t handler = *W(table + ((uint32_t)S8(fighter + 236) << 2));
    ARG(1) = handler; ARG(2) = table;
    rt_call_indirect(c, handler);
}

/* ---- the walk -------------------------------------------------------------------------------------- */

void f_0885A2C4(Cpu *c); void f_0885A500(Cpu *c);
void f_0885A7B8(Cpu *c);   /* (fighter): the walk's choice */
void f_088629CC(Cpu *c); void f_08863504(Cpu *c); void f_08862B84(Cpu *c); void f_08862C48(Cpu *c);
void f_08864284(Cpu *c); void f_088623E4(Cpu *c); void f_088622C0(Cpu *c); void f_08864650(Cpu *c);
void f_088622CC(Cpu *c); void f_088622E8(Cpu *c); void f_08861E30(Cpu *c); void f_088632C4(Cpu *c);

#define F_WALK_SPEEDS  704           /* a pointer: (forward, back) s16 pairs by character */
#define F_WANTS_BACK   497           /* s8 */
#define B_HELD_13      (0x092E1228u + 13)

typedef struct { GuestFunc check, start; } Try;

/* Each check in turn; the first that answers starts its move. */
static int try_each(Cpu *c, gaddr fighter, const Try *t, int n) {
    for (int i = 0; i < n; i++)
        if (on(c, t[i].check, fighter) != 0) { on(c, t[i].start, fighter); return 1; }
    return 0;
}

/* (fighter): the next step, the computer's move 7, then the choice 0x0885A2C4. */
SFA_FUNC(0885A27C, step_on_then_choice_c) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = (uint8_t)(*B(fighter + F_STEP) + 1);
    if (S8(fighter + F_IS_CPU) != 0) on2(c, f_0886163C, fighter, 7);
    on(c, f_0885A2C4, fighter);
}

/* (fighter): the next step, the computer's move 4, then the choice 0x0885A500. */
SFA_FUNC(0885A4B8, step_on_then_choice_d) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = (uint8_t)(*B(fighter + F_STEP) + 1);
    if (S8(fighter + F_IS_CPU) != 0) on2(c, f_0886163C, fighter, 4);
    on(c, f_0885A500, fighter);
}

/* (fighter): a walk starts: facing the opponent, move 2 (3 walking back, +78), its speed its
   character's forward or back walk (x 256), to the left when facing that way; then the walk's
   choice. */
SFA_FUNC(0885A728, walk_start) {
    gaddr fighter = ARG(0);
    int32_t back = S8(fighter + F_78);
    ARG(2) = (uint32_t)back;
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    on2(c, f_0886163C, fighter, back != 0 ? 3 : 2);
    gaddr speeds = *W(fighter + F_WALK_SPEEDS) + ((uint32_t)(int32_t)S8(fighter + F_CHARACTER) << 2);
    uint32_t speed = (uint32_t)(int32_t)S16(speeds + (S8(fighter + F_78) != 0 ? 2 : 0)) << 8;
    if (*B(fighter + F_FACING) != 0) speed = 0 - speed;
    *W(fighter + F_SPEED_X) = speed;
    on(c, f_0885A7B8, fighter);
}

/* (fighter): the walk's choice. While a side is held 0x088629CC. Else three checks (the third stops
   the walk); a person may call in the partner, then five more checks; without 0x088622C0 it goes to
   0x08864650, else 0x088622CC with its start, or 0x08861E30 and ticked. The computer walks again on
   0x088622CC or when the way it wants (+497) is not the way it walks, else steps on and ticks. */
SFA_FUNC(0885A7B8, walk_choice) {
    static const Try first[3] = { { f_088632C4, f_08863504 }, { f_08862B84, f_08862C48 }, { f_08864284, f_08861848 } };
    static const Try rest[5] = { { f_08863B40, f_08863D4C }, { f_088639C0, f_088639CC }, { f_08861E94, f_08861EDC },
                                 { f_08862484, f_088628EC }, { f_088623BC, f_088623E4 } };
    static const Try last[1] = { { f_088622CC, f_088622E8 } };
    gaddr fighter = ARG(0);
    if (S8(B_HELD_13) != 0) { on(c, f_088629CC, fighter); return; }
    if (try_each(c, fighter, first, 3)) return;
    if (S8(fighter + F_IS_CPU) == 0) {
        if (on2(c, f_08866824, fighter, 0) != 0) { on(c, f_08862164, fighter); return; }
        if (try_each(c, fighter, rest, 5)) return;
        if (on(c, f_088622C0, fighter) == 0) { on(c, f_08864650, fighter); return; }
        if (try_each(c, fighter, last, 1)) return;
        on(c, f_08861E30, fighter);
        on(c, f_08861848, fighter);
        return;
    }
    if (on(c, f_088622CC, fighter) != 0) { on(c, f_0885A728, fighter); return; }
    if (S8(fighter + F_78) != S8(fighter + F_WANTS_BACK)) {
        *B(fighter + F_78) = (uint8_t)S8(fighter + F_WANTS_BACK);
        on(c, f_0885A728, fighter);
        return;
    }
    *W(fighter + 16) += *W(fighter + F_SPEED_X);
    on(c, f_08861848, fighter);
}

void f_0890EE10(Cpu *c); void f_08910BE0(Cpu *c);


/* (fighter): strength 1 animation 3, the others 0x0890EE10. */
SFA_FUNC(0890EDD0, by_strength_edd0) {
    gaddr fighter = ARG(0);
    int32_t strength = S8(fighter + 194);
    ARG(1) = (uint32_t)strength; ARG(2) = 1;
    if (strength == 1) on2(c, f_08861674, fighter, 3);
    else f_0890EE10(c);
}

/* (fighter): further than 0x30 (0x60 for a strength past the first) 0x08910D94, else 0x089110B0. */
SFA_FUNC(08910D44, by_distance_10d44) {
    gaddr fighter = ARG(0);
    int32_t reach = S8(fighter + 194) != 0 ? 0x60 : 0x30;
    int32_t distance = S16(fighter + F_REACH);
    ARG(2) = (uint32_t)distance; ARG(1) = (uint32_t)(reach < distance);
    if (reach < distance) f_08910D94(c); else f_089110B0(c);
}

/* ---- four more choices of what to do next ------------------------------------------------------- */

void f_08862164(Cpu *c); void f_088623BC(Cpu *c); void f_088639C0(Cpu *c); void f_088639CC(Cpu *c);
void f_08863B40(Cpu *c); void f_08863D4C(Cpu *c); void f_08861E94(Cpu *c); void f_08861EDC(Cpu *c);
void f_08862484(Cpu *c); void f_088628EC(Cpu *c); void f_08861D5C(Cpu *c); void f_08861D78(Cpu *c);
void f_0885A1DC(Cpu *c); void f_0886244C(Cpu *c); void f_0885A458(Cpu *c); void f_0885A66C(Cpu *c);

#define B_HELD_14      (0x092E1228u + 14)

/* A person may call in the partner standing by. */
static int partner_called(Cpu *c, gaddr fighter) {
    if (on2(c, f_08866824, fighter, 0) == 0) return 0;
    on(c, f_08862164, fighter);
    return 1;
}

/* (fighter): standing. While a side is held 0x088629CC. Else two checks; then 0x08864284 or BATTLE
   + 14 keeps it ticking; one more check; the computer ticks; a person may call in the partner and has
   six more checks before it ticks. */
SFA_FUNC(08859E80, next_move_a) {
    static const Try first[2] = { { f_088632C4, f_08863504 }, { f_08862B84, f_08862C48 } };
    static const Try third[1] = { { f_088622CC, f_088622E8 } };
    static const Try rest[6] = { { f_08863B40, f_08863D4C }, { f_088639C0, f_088639CC }, { f_088623BC, f_088623E4 },
                                 { f_08861E94, f_08861EDC }, { f_08862484, f_088628EC }, { f_08861D5C, f_08861D78 } };
    gaddr fighter = ARG(0);
    *B(fighter + 696) = 0;
    if (S8(B_HELD_13) != 0) { on(c, f_088629CC, fighter); return; }
    if (try_each(c, fighter, first, 2)) return;
    if ((on(c, f_08864284, fighter) | (uint32_t)(int32_t)S8(B_HELD_14)) != 0) { on(c, f_08861848, fighter); return; }
    if (try_each(c, fighter, third, 1)) return;
    if (S8(fighter + F_IS_CPU) != 0) { on(c, f_08861848, fighter); return; }
    if (partner_called(c, fighter) || try_each(c, fighter, rest, 6)) return;
    on(c, f_08861848, fighter);
}

/* (fighter): crouching. While a side is held 0x088629CC. Else four checks (the third goes to
   0x0885A1DC); the computer goes to 0x0885A1DC; a person may call in the partner and has two more
   checks; then without 0x088623BC 0x0886244C, with it 0x088628EC when 0x08862484 agrees, else
   0x0885A1DC. */
SFA_FUNC(0885A054, next_move_b) {
    static const Try first[4] = { { f_088632C4, f_08863504 }, { f_08862B84, f_08862C48 },
                                  { f_08864284, f_0885A1DC }, { f_088622CC, f_088622E8 } };
    static const Try rest[2] = { { f_08863B40, f_08863D4C }, { f_088639C0, f_088639CC } };
    static const Try last[1] = { { f_08862484, f_088628EC } };
    gaddr fighter = ARG(0);
    *B(fighter + 696) = 1;
    if (S8(B_HELD_13) != 0) { on(c, f_088629CC, fighter); return; }
    if (try_each(c, fighter, first, 4)) return;
    if (S8(fighter + F_IS_CPU) != 0) { on(c, f_0885A1DC, fighter); return; }
    if (partner_called(c, fighter) || try_each(c, fighter, rest, 2)) return;
    if (on(c, f_088623BC, fighter) == 0) { on(c, f_0886244C, fighter); return; }
    if (!try_each(c, fighter, last, 1)) on(c, f_0885A1DC, fighter);
}

/* (fighter): while a side is held 0x088629CC. Else two checks; the computer goes to 0x0885A458; a
   person may call in the partner and has six more checks; when none answers the next step and
   animation 4 past its cue. */
SFA_FUNC(0885A2C4, next_move_c) {
    static const Try first[2] = { { f_088632C4, f_08863504 }, { f_08862B84, f_08862C48 } };
    static const Try rest[6] = { { f_08863B40, f_08863D4C }, { f_088639C0, f_088639CC }, { f_08861E94, f_08861EDC },
                                 { f_08862484, f_088628EC }, { f_088623BC, f_0885A458 }, { f_08861D5C, f_08861D78 } };
    gaddr fighter = ARG(0);
    if (S8(B_HELD_13) != 0) { on(c, f_088629CC, fighter); return; }
    if (try_each(c, fighter, first, 2)) return;
    if (S8(fighter + F_IS_CPU) != 0) { on(c, f_0885A458, fighter); return; }
    if (partner_called(c, fighter) || try_each(c, fighter, rest, 6)) return;
    *B(fighter + F_STEP) = (uint8_t)(*B(fighter + F_STEP) + 1);
    on2(c, f_0886163C, fighter, ((uint32_t)(int32_t)S8(fighter + 77) + 4) & 0xFFFF);
}

/* (fighter): while a side is held 0x088629CC. Else two checks; the computer goes to 0x0885A66C; a
   person may call in the partner and has four more checks; then with 0x088623BC step 0 and animation
   7 past its cue, without it 0x0885A66C. */
SFA_FUNC(0885A500, next_move_d) {
    static const Try first[2] = { { f_088632C4, f_08863504 }, { f_08862B84, f_08862C48 } };
    static const Try rest[4] = { { f_08863B40, f_08863D4C }, { f_088639C0, f_088639CC }, { f_08861E94, f_08861EDC },
                                 { f_08862484, f_088628EC } };
    gaddr fighter = ARG(0);
    if (S8(B_HELD_13) != 0) { on(c, f_088629CC, fighter); return; }
    if (try_each(c, fighter, first, 2)) return;
    if (S8(fighter + F_IS_CPU) != 0) { on(c, f_0885A66C, fighter); return; }
    if (partner_called(c, fighter) || try_each(c, fighter, rest, 4)) return;
    if (on(c, f_088623BC, fighter) == 0) { on(c, f_0885A66C, fighter); return; }
    int32_t cue = S8(fighter + 77);
    *B(fighter + F_STEP) = 0;
    on2(c, f_0886163C, fighter, ((uint32_t)cue + 7) & 0xFFFF);
}

/* ---- a step by crouching and the jump flag ---- */

#define STEPS_STAND    0x08A5ACDCu
#define STEPS_STAND_J  0x08A5ACF0u
#define STEPS_CROUCH   0x08A5ACFCu
#define STEPS_CROUCH_J 0x08A5AD04u

/* (fighter): its step by +7 from the table for its stance (+192) and +193; +696 set when crouching. */
SFA_FUNC(0890EC3C, fighter_step_by_192_193) {
    gaddr fighter = ARG(0);
    int32_t crouching = S8(fighter + 192), jump = S8(fighter + 193);
    uint32_t step = *B(fighter + 7);
    gaddr table;
    if (crouching == 0) { *B(fighter + 696) = 0; table = jump != 0 ? STEPS_STAND_J : STEPS_STAND; ARG(3) = 0; }
    else { *B(fighter + 696) = 1; table = jump != 0 ? STEPS_CROUCH_J : STEPS_CROUCH; ARG(3) = 1; }
    gaddr routine = *W(table + step * 4);
    ARG(1) = routine; ARG(2) = table;
    rt_call_indirect(c, routine);
}

/* ---- a roll that turns, and an object that leaps back ---- */

#define F_MARK_334     0x334         /* s8: 7 the roll that may turn */
#define F_STRENGTH_SC  194
#define F_PRESSED_SC   760           /* u16: 0x200 heavy kick */
#define F_123_SC       123
#define F_STICK_SC     290           /* u16: 4 down */
#define F_CHOICE_SC    386

void f_0890F2D4(Cpu *c);   /* (fighter): the roll goes on */
void f_0890F268(Cpu *c);   /* (fighter): the turn */
void f_0886A66C(Cpu *c);   /* (fighter, n): allowed */
void f_088616EC(Cpu *c);   /* (fighter, n): animation n of its second list */
void f_08921850(Cpu *c);   /* (object): whether it is done */
void f_08922AC0(Cpu *c); void f_08922B08(Cpu *c);   /* (object[, n]) */
void f_08821368(Cpu *c);   /* (): a random number */
void f_08861848(Cpu *c);   /* (fighter): its animation ticked */

/* (fighter): a roll's turn, only from roll 7 at heavy strength with heavy kick and +123: without down
   held the turn; with it and no choice, step 3 and animation 0x31 when allowed (0x64), else the turn.
   Anything else rolls on. */
SFA_FUNC(0890F16C, roll_turn) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_MARK_334) != 7 || S8(fighter + F_STRENGTH_SC) != 2 || !(*H(fighter + F_PRESSED_SC) & 0x200)
        || S8(fighter + F_123_SC) == 0) { ARG(0) = fighter; f_0890F2D4(c); return; }
    if (!(*H(fighter + F_STICK_SC) & 4)) { ARG(0) = fighter; f_0890F268(c); return; }
    if (!(S8(fighter + F_CHOICE_SC) & 0x80)) { ARG(0) = fighter; f_0890F2D4(c); return; }
    ARG(0) = fighter; ARG(1) = 0x64; f_0886A66C(c);
    if (c->r[2] == 0) { ARG(0) = fighter; f_0890F268(c); return; }
    *B(fighter + 7) = 3;
    ARG(0) = fighter; ARG(1) = 0x31; f_088616EC(c);
}

/* (object): 0x08922AC0 once done. Else near the top of its flight (under 5 a frame up or down), one
   time in sixteen it leaps back (0 - 2; a fourth draw nothing); ticked either way. */
SFA_FUNC(089229C0, object_9229c0) {
    gaddr o = ARG(0);
    f_08921850(c);
    if (c->r[2] != 0) { ARG(0) = o; f_08922AC0(c); return; }
    int32_t whole = S16(o + 102);
    if ((int32_t)*W(o + 100) < 0) whole = (int16_t)-whole;
    if ((int32_t)((uint32_t)whole & 0xFFFF) < 5) {
        ARG(0) = 1; f_08821368(c);
        if ((c->r[2] & 0xF) == 0) {
            ARG(0) = 0; f_08821368(c);
            uint32_t how = c->r[2] & 3;
            if (how != 3) { ARG(0) = o; ARG(1) = how; f_08922B08(c); }
        }
    }
    ARG(0) = o; f_08861848(c);
}

/* (fighter): its +696 cleared, its step (+7) on, and a walk started. */
SFA_FUNC(0885A700, walk_start_step_on) {
    gaddr f = ARG(0);
    *B(f + 696) = 0;
    *B(f + 7) = (uint8_t)(*B(f + 7) + 1);
    f_0885A728(c);
}


void f_08861674(Cpu *c);
void f_08861848(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_088D3A64(Cpu *c);

/* Ends of routines with s0, s1 kept (0x20 frame): s0's +7 = step, then 0x0886CA2C (s0, n) and
   0x08861674 (s0, m). */
static void tail_step_ca2c_61674(Cpu *c, uint32_t step, uint32_t n, uint32_t m, uint32_t back) {
    ARG(0) = step;
    *B(c->r[16] + 7) = (uint8_t)step;
    ARG(0) = c->r[16]; ARG(1) = n;
    c->r[31] = back; f_0886CA2C(c);
    ARG(0) = c->r[16]; ARG(1) = m;
    c->r[31] = back + 12; f_08861674(c);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* Ends of routines with s0, s1 kept (0x20 frame): 0x088D3A64 on (s0, near or far by its +508). */
static void tail_3a64_by_508_below(Cpu *c, int32_t below, uint32_t near, uint32_t far, uint32_t back) {
    c->r[5] = (int32_t)S16(c->r[16] + 508) < below;
    ARG(1) = c->r[5] != 0 ? near : far;
    ARG(0) = c->r[16];
    c->r[31] = back; f_088D3A64(c);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

SFA_FUNC(0896239C, tail_step_2_ca2c_b) { tail_step_ca2c_61674(c, 2, 1, 0x1E, 0x089623B0u); }

SFA_FUNC(08962404, tail_step_3_ca2c_b) { tail_step_ca2c_61674(c, 3, 2, 0x21, 0x08962418u); }

SFA_FUNC(089B88A0, tail_3a64_by_508_58a) { tail_3a64_by_508_below(c, 58, 4, 5, 0x089B88C0u); }

SFA_FUNC(089BFB48, tail_3a64_by_508_58b) { tail_3a64_by_508_below(c, 58, 4, 5, 0x089BFB68u); }

/* (fighter): with its +77 set, it is cleared and +7 goes one up; then 0x08861848 (0x20 frame). */
SFA_FUNC(0899F678, done_77_step_up_then_61848) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) {
        ARG(1) = *B(ARG(0) + 7);
        *B(ARG(0) + 77) = 0;
        ARG(1) += 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
    }
    f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_08861848(Cpu *c);
void f_088D3A64(Cpu *c);
void f_08963624(Cpu *c);

/* (fighter): steps (1, 0, 7, 0), +236 = 3, +235 = 1, then 0x08963624 (0x20 frame). */
SFA_FUNC(08962950, steps_3_then_63624) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 4) = 1; *B(ARG(0) + 5) = 0; *B(ARG(0) + 6) = 7; *B(ARG(0) + 7) = 0;
    ARG(1) = 3; ARG(2) = 1;
    *B(ARG(0) + 236) = 3;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 235) = 1;
    f_08963624(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): with its +77 set, its +7 one up, +77 cleared and +73 = 1; then 0x08861848 (0x20 frame). */
SFA_FUNC(0899F6B0, done_77_step_up_73) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        ARG(2) = 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        *B(ARG(0) + 77) = 0;
        *B(ARG(0) + 73) = 1;
    }
    f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* The end of a routine with s0, s1 kept (0x20 frame): s0's +7 = 2, then 0x088D3A64 (s0, 0 when its
   +508 is below 32, else 1). */
SFA_FUNC(089B8860, tail_step_2_3a64_by_508) {
    ARG(0) = 2;
    c->r[5] = (uint32_t)S16(c->r[16] + 508);
    *B(c->r[16] + 7) = 2;
    c->r[5] = (int32_t)c->r[5] < 32;
    ARG(1) = c->r[5] != 0 ? 0 : 1;
    ARG(0) = c->r[16];
    f_088D3A64(c);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886A530(Cpu *c);
void f_0886DB2C(Cpu *c);
void f_0887C614(Cpu *c);
void f_088D3A64(Cpu *c);

static void frame_out(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }
static void frame_s0_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* The end of a routine with the fighter in s0 (s0, s1 kept, 0x20 frame): step 5, then 0x088D3A64
 * (s0, whether its +508 is at least 32). */
SFA_FUNC(089BFB00, tail_step_5_by_508) {
    c->r[5] = (int32_t)S16(c->r[16] + 508) < 32;
    ARG(0) = 5;
    *B(c->r[16] + 7) = 5;
    ARG(0) = c->r[5] == 0 ? 1 : 0;
    c->r[5] = ARG(0);
    ARG(0) = c->r[16];
    f_088D3A64(c);
    tail_s0_s1(c);
}

/* (fighter): as 0x088F6568, with +234 also cleared. */
SFA_FUNC(08962248, restart_by_75_234) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int ahead = (int32_t)ARG(1) >= 0;
    ARG(1) = 1;
    if (ahead) { f_08861848(c); frame_out(c); return; }
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 5) = 0; *B(ARG(0) + 6) = 0; *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 234) = 0;
    ARG(1) = 0;
    f_0886163C(c);
    frame_out(c);
}

/* (fighter): when +75 is below zero, 0x0887C614, 0x0886A530 and 0x0886469C; else 0x0886DB2C then
 * 0x08861848 (0x20 frame). */
SFA_FUNC(0899F824, land_three_by_75) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = c->r[16]; f_0887C614(c);
        ARG(0) = c->r[16]; f_0886A530(c);
        ARG(0) = c->r[16]; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; f_0886DB2C(c);
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out(c);
}



void f_08863114(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_088D3A64(Cpu *c);

static void frame_s0_out_tails444(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* The end of a routine with the fighter in s0 (0x20 frame): step 4, +123 cleared, +194 and +235 = 1,
 * facing (+11) from +697, 0x08863114, 0x0886CA2C (s0, +194), then 0x088D3A64 (s0, 0x23). */
SFA_FUNC(089BFFBC, tail_step_4_kind_1) {
    ARG(0) = 4;
    *B(c->r[16] + 7) = 4;
    *B(c->r[16] + 123) = 0;
    ARG(0) = 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 194) = 1;
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[5] = 0x23; f_088D3A64(c);
    frame_s0_out_tails444(c);
}



void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08863114(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886BB1C(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886DEC8(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_0899FC90(Cpu *c);
void f_089BB0F0(Cpu *c);

static void frame_s0_out_tails445(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0899FC90; while its +100 is below zero, +7 one up and 0x088616EC (fighter, 0x38); else
 * 0x08861848 (0x20 frame). */
SFA_FUNC(0899F750, fc90_up_38_when_falling) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0899FC90(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x38;
        f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out_tails445(c);
}

/* The end of a routine with the fighter in s0 (0x20 frame): +78 = 2, 0x089BB0F0, thrown up (+100
 * 0x60000, +108 -0x6000), then 0x0886DEC8 when its +76 is set, else 0x0886DDCC. */
SFA_FUNC(089BC05C, tail_rise_then_by_76) {
    ARG(0) = 2;
    *B(c->r[16] + 78) = 2;
    ARG(0) = c->r[16]; f_089BB0F0(c);
    ARG(0) = 0x60000;
    c->r[5] = 0xFFFFA000u;
    *W(c->r[16] + 100) = 0x60000;
    *W(c->r[16] + 108) = 0xFFFFA000u;
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_0886DEC8(c); }
    else { ARG(0) = c->r[16]; f_0886DDCC(c); }
    frame_s0_out_tails445(c);
}

/* The end of a routine with the fighter in s0 (0x20 frame): +7 one up, +123 cleared, +194 = 2, +235 = 1,
 * facing (+11) from +697, 0x08863114, 0x0886CA2C (s0, +194), then 0x08861674 (s0, 0x21). */
SFA_FUNC(089BFC10, tail_kind_2_then_1674) {
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = 2;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 123) = 0;
    *B(c->r[16] + 194) = 2;
    ARG(0) = 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[5] = 0x21; f_08861674(c);
    frame_s0_out_tails445(c);
}

/* (fighter): 0x088D3EC0; when +75 is below zero 0x0886469C; else for the player's fighter (+373 clear),
 * when 0x0886BB1C says so, step 0 and +567 = -1 (0x20 frame). */
SFA_FUNC(089BFD94, d3ec0_then_bb1c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = c->r[16]; f_0886469C(c);
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 373);
        if (ARG(0) == 0) {
            ARG(0) = c->r[16]; f_0886BB1C(c);
            int no = c->r[2] == 0;
            ARG(0) = 0xFFFFFFFFu;
            if (!no) { *B(c->r[16] + 7) = 0; *B(c->r[16] + 567) = 0xFF; }
        }
    }
    frame_s0_out_tails445(c);
}



void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08863114(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_088D3140(Cpu *c);
void f_0899FC90(Cpu *c);
void f_089A25A0(Cpu *c);
void f_089A26D8(Cpu *c);

static void frame_out_tails446(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails446(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0899FC90; when its +77 is set, +7 one up, +77 cleared, +73 = 1, 0x089A25A0 and
 * 0x089A26D8; then 0x08861848 (0x20 frame). */
SFA_FUNC(0899F6F0, fc90_if_77_two_then_61848) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0899FC90(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 77) = 0;
        *B(c->r[16] + 73) = 1;
        ARG(0) = c->r[16]; f_089A25A0(c);
        ARG(0) = c->r[16]; f_089A26D8(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails446(c);
}

/* (fighter): when bit 7 of its +75 is set, its count at +82 one down, and once it is below zero +6 one
 * up and 0x088616EC (fighter, 0x26); otherwise 0x08861848 (0x20 frame). */
SFA_FUNC(089621E4, by_75_count_82_16ec_26) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = (uint32_t)S16(ARG(0) + 82) - 1;
        ARG(2) = ARG(1) << 16;
        *H(ARG(0) + 82) = (uint16_t)ARG(1);
        ARG(1) = (uint32_t)((int32_t)ARG(2) >> 16);
        if ((int32_t)ARG(1) < 0) {
            ARG(2) = *B(ARG(0) + 6) + 1u;
            ARG(1) = 0x26;
            *B(ARG(0) + 6) = (uint8_t)ARG(2);
            f_088616EC(c);
            frame_out_tails446(c);
            return;
        }
    }
    f_08861848(c);
    frame_out_tails446(c);
}

/* The end of a routine with the fighter in s0 (0x20 frame): step 7, +123 cleared, +194 = 2, +235 = a0,
 * facing (+11) from +697, 0x08863114, 0x0886CA2C (fighter, +194), pushed (+96 0x1C0000, +104 0),
 * 0x088D3140, then 0x08861674 (fighter, 0x22). */
SFA_FUNC(089BFD18, tail_step_7_push_1c0000) {
    c->r[5] = 7;
    *B(c->r[16] + 7) = 7;
    *B(c->r[16] + 123) = 0;
    c->r[5] = 2;
    c->r[6] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 194) = 2;
    *B(c->r[16] + 235) = (uint8_t)ARG(0);
    *B(c->r[16] + 11) = (uint8_t)c->r[6];
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    ARG(0) = 0x1C0000;
    *W(c->r[16] + 96) = 0x1C0000;
    *W(c->r[16] + 104) = 0;
    ARG(0) = c->r[16]; f_088D3140(c);
    ARG(0) = c->r[16]; c->r[5] = 0x22; f_08861674(c);
    frame_s0_out_tails446(c);
}



void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0887C408(Cpu *c);

static void frame_out_tails447(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter): 0x0886469C when bit 7 of its +75 is set; else, when its +77 is set, x (+16) 0x20000 its
 * way (+11), then 0x08861848 (0x20 frame). */
SFA_FUNC(089624B0, by_75_469c_or_step_x_20000_c) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) { f_0886469C(c); frame_out_tails447(c); return; }
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    if (ARG(1) != 0) {
        ARG(3) = *B(ARG(0) + 11);
        ARG(2) = *W(ARG(0) + 16);
        ARG(1) = 0x20000;
        ARG(1) = ARG(3) != 0 ? ARG(2) + ARG(1) : ARG(2) - ARG(1);
        *W(ARG(0) + 16) = ARG(1);
    }
    f_08861848(c);
    frame_out_tails447(c);
}

/* (fighter): its count at +83 one down; once it is below zero, +7 one up, +100 = 0, +108 = -0x5800 and
 * 0x0887C408 (fighter, +337, 0x211) (0x20 frame). */
SFA_FUNC(0896B2F8, count_83_fall_c408) {
    c->r[29] -= 0x20;
    ARG(1) = ARG(0) + 0x53;
    ARG(2) = (uint32_t)S8(ARG(1)) - 1;
    ARG(3) = ARG(2) << 24;
    *B(ARG(1)) = (uint8_t)ARG(2);
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 24);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        ARG(2) = 0xFFFFA800u;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        *W(ARG(0) + 100) = 0;
        ARG(1) = (uint32_t)S8(ARG(0) + 337);
        *W(ARG(0) + 108) = 0xFFFFA800u;
        ARG(2) = 0x211; f_0887C408(c);
    }
    frame_out_tails447(c);
}



void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);

static void frame_out_tails448(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter): 0x0886469C when bit 7 of its +75 is set; else, when its +77 is set, x (+16) 0x38000 its way
 * (+11), then 0x08861848 (0x20 frame). */
SFA_FUNC(08962518, by_75_469c_or_step_x_38000_b) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) { f_0886469C(c); frame_out_tails448(c); return; }
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    if (ARG(1) != 0) {
        ARG(3) = *B(ARG(0) + 11);
        ARG(2) = *W(ARG(0) + 16);
        ARG(1) = 0x38000;
        ARG(1) = ARG(3) != 0 ? ARG(2) + ARG(1) : ARG(2) - ARG(1);
        *W(ARG(0) + 16) = ARG(1);
    }
    f_08861848(c);
    frame_out_tails448(c);
}

/* (fighter): when bit 7 of its +75 is set, +7 one up, +82 = 2 and 0x0886163C (fighter, 0x38 + +376);
 * else 0x08861848 (0x20 frame). */
SFA_FUNC(0896B138, by_75_163c_by_376) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) >= 0) { f_08861848(c); frame_out_tails448(c); return; }
    ARG(1) = *B(ARG(0) + 7);
    ARG(2) = 2;
    ARG(1) += 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = ARG(0) + 0x52;
    *B(ARG(1)) = 2;
    ARG(1) = (uint32_t)S8(ARG(0) + 376) & 0xFFFF;
    ARG(1) = (ARG(1) + 0x38) & 0xFFFF;
    f_0886163C(c);
    frame_out_tails448(c);
}

/* (fighter): when bit 7 of its +75 is set, its count at +82 one down, and once it is below zero steps
 * 1, 0, 0, 0, +656 cleared and 0x0886163C (fighter, 0); otherwise 0x08861848 (0x20 frame). */
SFA_FUNC(0896B1A0, by_75_count_82_steps_1) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int high = (int32_t)ARG(1) < 0;
    ARG(1) = ARG(0) + 0x52;
    if (high) {
        ARG(2) = (uint32_t)S8(ARG(1)) - 1;
        ARG(3) = ARG(2) << 24;
        *B(ARG(1)) = (uint8_t)ARG(2);
        ARG(1) = (uint32_t)((int32_t)ARG(3) >> 24);
        int left = (int32_t)ARG(1) >= 0;
        ARG(1) = 1;
        if (!left) {
            *B(ARG(0) + 4) = 1;
            *B(ARG(0) + 5) = 0;
            *B(ARG(0) + 6) = 0;
            *B(ARG(0) + 7) = 0;
            *B(ARG(0) + 656) = 0;
            ARG(1) = 0; f_0886163C(c);
            frame_out_tails448(c);
            return;
        }
    }
    f_08861848(c);
    frame_out_tails448(c);
}



void f_088D3A64(Cpu *c);

static void tail_s0_s1_tails450(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* The end of a routine with the fighter in s0 (s0, s1 kept, 0x20 frame): 0x088D3A64 (fighter, k): k =
 * 2 (3 from +508 = 46 on) for a1 below 2, 4 (5 from +508 = 58 on) for a1 = 2, else 0. */
SFA_FUNC(089B8844, tail_3a64_by_508_a1) {
    ARG(0) = (int32_t)c->r[5] < 2;
    int low = ARG(0) != 0;
    ARG(0) = (int32_t)c->r[5] < 3;
    if (low) {
        c->r[5] = (uint32_t)S16(c->r[16] + 508);
        ARG(0) = 3;
        c->r[5] = (int32_t)c->r[5] < 46;
        if (c->r[5] != 0) ARG(0) = 2;
        c->r[5] = ARG(0);
    } else if (ARG(0) != 0) {
        c->r[5] = (uint32_t)S16(c->r[16] + 508);
        ARG(0) = 5;
        c->r[5] = (int32_t)c->r[5] < 58;
        if (c->r[5] != 0) ARG(0) = 4;
        c->r[5] = ARG(0);
    } else c->r[5] = ARG(0);
    ARG(0) = c->r[16]; f_088D3A64(c);
    tail_s0_s1_tails450(c);
}



void f_088616EC(Cpu *c);

static void frame_out_tails451(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter): x (+16) by +96; once it reaches the target x (+108), it is set there, +6 one up, +82 = 15
 * and 0x088616EC (fighter, 0x33) (0x20 frame). */
SFA_FUNC(08961E88, slide_to_108_up_6) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 16);
    ARG(3) = *W(ARG(0) + 96);
    ARG(1) += ARG(3);
    *W(ARG(0) + 16) = ARG(1);
    ARG(2) = 0;
    ARG(1) = *W(ARG(0) + 108);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(3) < 0) ARG(2) = 0xFFFFFFFFu;
    ARG(3) = *W(ARG(0) + 16);
    ARG(3) = ARG(1) - ARG(3);
    ARG(2) ^= ARG(3);
    if ((int32_t)ARG(2) < 0) {
        ARG(2) = *B(ARG(0) + 6) + 1u;
        ARG(3) = 0xF;
        *B(ARG(0) + 6) = (uint8_t)ARG(2);
        *W(ARG(0) + 16) = ARG(1);
        *H(ARG(0) + 82) = 0xF;
        ARG(1) = 0x33; f_088616EC(c);
    }
    frame_out_tails451(c);
}



void f_088D3A64(Cpu *c);

static void tail_s0_s1_tails453(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* The end of a routine with s0, s1 kept in a 0x20 frame (a1 a kind): 0x088D3A64 (s0, k) for kind 0
 * or 1 (with +7 = 2; k 2 when s0's +508 is below 44, else 3), kind 2 (k 4 below 58, else 5), and
 * any other (k 0). */
SFA_FUNC(089BFAE0, tail_3a64_by_kind_508) {
    ARG(0) = (int32_t)c->r[5] < 2;
    int low = ARG(0) != 0;
    ARG(0) = 2;
    if (low) {
        c->r[5] = (uint32_t)S16(c->r[16] + 508);
        *B(c->r[16] + 7) = 2;
        ARG(0) = 3;
        c->r[5] = (int32_t)c->r[5] < 44;
        if (c->r[5] != 0) ARG(0) = 2;
        c->r[5] = ARG(0);
    } else {
        ARG(0) = (int32_t)c->r[5] < 3;
        if (ARG(0) != 0) {
            c->r[5] = (uint32_t)S16(c->r[16] + 508);
            ARG(0) = 5;
            c->r[5] = (int32_t)c->r[5] < 58;
            if (c->r[5] != 0) ARG(0) = 4;
        }
        c->r[5] = ARG(0);
    }
    ARG(0) = c->r[16]; f_088D3A64(c);
    tail_s0_s1_tails453(c);
}



void f_0882E138(Cpu *c);
void f_08861674(Cpu *c);
void f_08861724(Cpu *c);
void f_08861848(Cpu *c);
void f_08863114(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0896F658(Cpu *c);

static void frame_s0_out_tails454(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +7 one up, +235 = 1, facing (+11) from +697, 0x08863114, 0x0886CA2C (fighter, +194) and
 * 0x08861674 (fighter, 0xC + +194, 3 more when its +193 is set) (0x20 frame). Four copies. */
static void up_3114_ca2c_1674_by_193_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[5] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    ARG(0) = (ARG(0) + 0xC) & 0xFFFF;
    if (c->r[5] != 0) ARG(0) = (ARG(0) + 3) & 0xFFFF;
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = b[2]; f_08861674(c);
    frame_s0_out_tails454(c);
}

SFA_FUNC(08962804, up_3114_ca2c_1674_by_193_b) {
    static const uint32_t b[3] = { 0x08962838u, 0x08962844u, 0x0896286Cu };
    up_3114_ca2c_1674_by_193_at(c, b);
}

/* (fighter): its count at +82 one down; once below zero, +6 one up, 0x0882E138, +10 = 0xFF, +82 =
 * 0x3E, +832 and +78 cleared and 0x08861724 (fighter, 0x2B) (0x20 frame). */
SFA_FUNC(08961EF0, count_82_e138_1724_2b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] -= 1;
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *B(c->r[16] + 6) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 6) = (uint8_t)c->r[5]; f_0882E138(c);
        ARG(0) = 0xFF;
        c->r[5] = 0x3E;
        *B(c->r[16] + 10) = 0xFF;
        *H(c->r[16] + 82) = 0x3E;
        *W(c->r[16] + 832) = 0;
        *B(c->r[16] + 78) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x2B; f_08861724(c);
    }
    frame_s0_out_tails454(c);
}

/* (fighter): 0x0896F658; once it is falling (+100 below zero) and y (+22) is not past its floor (+132)
 * (as half-words), it lands there (+20, +73 cleared) and +7 one up; else 0x08861848 (0x20 frame). */
SFA_FUNC(0896B3F0, f658_falling_land_up) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0896F658(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[6] = ARG(0) & 0xFFFF;
        c->r[5] &= 0xFFFF;
        c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
        if (c->r[5] == 0) {
            c->r[5] = *B(c->r[16] + 7);
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            ARG(0) = c->r[5] + 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *H(c->r[16] + 20) = 0;
            *B(c->r[16] + 73) = 0;
            frame_s0_out_tails454(c);
            return;
        }
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails454(c);
}



void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);

static void frame_out_tails455(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter): x (+16) by +96; once it passes the target x (+104), it is set there, +20 and +656
 * cleared, steps 1, 0, 0, 0 and 0x0886163C (fighter, 0); else 0x08861848 (0x20 frame). */
SFA_FUNC(0896B46C, slide_past_104_163c_0) {
    c->r[29] -= 0x20;
    ARG(2) = *W(ARG(0) + 16);
    ARG(3) = *W(ARG(0) + 96);
    ARG(1) = *W(ARG(0) + 104);
    ARG(2) += ARG(3);
    c->r[8] = ARG(1) - ARG(2);
    *W(ARG(0) + 16) = ARG(2);
    ARG(2) = c->r[8] ^ ARG(3);
    ARG(3) = 0x80000000u;
    ARG(2) &= ARG(3);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) == 0) { f_08861848(c); frame_out_tails455(c); return; }
    *W(ARG(0) + 16) = ARG(1);
    ARG(1) = 1;
    *H(ARG(0) + 20) = 0;
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 0;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 656) = 0;
    ARG(1) = 0; f_0886163C(c);
    frame_out_tails455(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_088D35D0(Cpu *c);
void f_088D36D0(Cpu *c);
void f_088D3960(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_0899FC90(Cpu *c);

static void frame_out_tails456(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails456(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails456(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): at step 0, +7 and +262 = 1, +254 one down unless its +80 is set, +696 and +235 cleared
 * and 0x088616EC (fighter, k); later 0x0886469C when bit 7 of its +75 is set, else 0x08861848 (0x20
 * frame). Two copies. */
static void start_262_254_235_at(Cpu *c, uint32_t k, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    int later = c->r[5] != 0;
    c->r[5] += 1;
    if (later) {
        c->r[5] = (uint32_t)S8(ARG(0) + 75);
        if ((int32_t)c->r[5] < 0) { c->r[31] = b[1]; f_0886469C(c); }
        else { c->r[31] = b[2]; f_08861848(c); }
        frame_out_tails456(c);
        return;
    }
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[6] = 1;
    c->r[5] = (uint32_t)S8(ARG(0) + 80);
    *B(ARG(0) + 262) = 1;
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)c->r[5];
    }
    *B(ARG(0) + 696) = 0;
    *B(ARG(0) + 235) = 0;
    c->r[5] = k; c->r[31] = b[0]; f_088616EC(c);
    frame_out_tails456(c);
}

SFA_FUNC(0899F534, start_262_254_235_16ec_3b) {
    static const uint32_t b[3] = { 0x0899F578u, 0x0899F598u, 0x0899F5ACu };
    start_262_254_235_at(c, 0x3B, b);
}

/* (fighter): 0x0899FC90; once y (+22) is above its floor (+132), +7 one up, it lands (y +20 the floor;
 * +73, +235, +262 cleared) and 0x088616EC (fighter, 0x39); else +77 cleared and 0x08861848 (0x20
 * frame). */
SFA_FUNC(0899F7A8, fc90_land_16ec_39) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0899FC90(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16]; f_08861848(c);
        frame_s0_out_tails456(c);
        return;
    }
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) <<= 16;
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *B(c->r[16] + 73) = 0;
    *W(c->r[16] + 20) = ARG(0);
    *B(c->r[16] + 235) = 0;
    *B(c->r[16] + 262) = 0;
    ARG(0) = c->r[16]; c->r[5] = 0x39; f_088616EC(c);
    frame_s0_out_tails456(c);
}

/* (fighter): 0x08862004 and 0x088D35D0; when that answers 1, step 1, +73 and +235 cleared, 0x088D36D0,
 * 0x088D3960 (fighter, 0, 0), +74 = 1 and 0x088D3EC0; else 0x088D3EC0 unless its +77 is set (s0, s1
 * kept, 0x20 frame). */
SFA_FUNC(089C026C, f35d0_land_36d0_3960_3ec0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    ARG(0) = c->r[16]; f_088D35D0(c);
    c->r[17] = 1;
    int other = c->r[2] != 1;
    ARG(0) = 1;
    if (other) {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; f_088D3EC0(c); }
        tail_s0_s1_tails456(c);
        return;
    }
    *B(c->r[16] + 7) = 1;
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16]; f_088D36D0(c);
    *B(c->r[16] + 235) = 0;
    ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0; f_088D3960(c);
    *B(c->r[16] + 74) = 1;
    ARG(0) = c->r[16]; f_088D3EC0(c);
    tail_s0_s1_tails456(c);
}



void f_0886469C(Cpu *c);
void f_0886BB1C(Cpu *c);
void f_088D31AC(Cpu *c);
void f_088D3EC0(Cpu *c);

static void frame_s0_out_tails458(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x088D3EC0; 0x0886469C when bit 7 of its +75 is set; else, when its +76 is set, +96 =
 * 0x100000 its way (+11), +76 cleared and 0x088D31AC; then unless its +373 is set, when 0x0886BB1C
 * says so +7 cleared and +567 = -1 (0x20 frame). */
SFA_FUNC(089C0158, f3ec0_by_75_or_76_dash_bb1c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; f_0886469C(c); frame_s0_out_tails458(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    int set = ARG(0) != 0;
    ARG(0) = 0x100000;
    if (set) {
        *W(c->r[16] + 96) = 0x100000;
        ARG(0) = *B(c->r[16] + 11);
        *B(c->r[16] + 76) = 0;
        if (ARG(0) == 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
        ARG(0) = c->r[16]; f_088D31AC(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; f_0886BB1C(c);
        int yes = c->r[2] != 0;
        ARG(0) = 0xFFFFFFFFu;
        if (yes) {
            *B(c->r[16] + 7) = 0;
            *B(c->r[16] + 567) = 0xFF;
        }
    }
    frame_s0_out_tails458(c);
}



void f_0886469C(Cpu *c);
void f_0886BB1C(Cpu *c);
void f_088D3EC0(Cpu *c);

static void frame_s0_out_tails459(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x088D3EC0; 0x0886469C when bit 7 of its +75 is set; else unless its +251 is set, a
 * pending +123 cleared with +643 = 6; then unless its +373 is set, when 0x0886BB1C says so +7 cleared
 * and +567 = -1 (s0 kept, 0x20 frame). */
SFA_FUNC(089C0024, f3ec0_by_75_123_643_bb1c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; f_0886469C(c); frame_s0_out_tails459(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 251);
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 123);
        int none = ARG(0) == 0;
        ARG(0) = 6;
        if (!none) {
            *B(c->r[16] + 123) = 0;
            *B(c->r[16] + 643) = 6;
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; f_0886BB1C(c);
        int no = c->r[2] == 0;
        ARG(0) = 0xFFFFFFFFu;
        if (!no) {
            *B(c->r[16] + 7) = 0;
            *B(c->r[16] + 567) = 0xFF;
        }
    }
    frame_s0_out_tails459(c);
}

/* (fighter): 0x088D3EC0; then unless its +77 is set, +7 one up, in the air (+73 = 1) and its speeds set
 * (+96 0x10000 and +104 0 its way, +11; +100 0x38000, +108 -0x6000) (s0 kept, 0x20 frame). */
SFA_FUNC(089C01E8, f3ec0_unless_77_hop_10000) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
        *W(c->r[16] + 96) = 0x10000;
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 100) = 0x38000;
        c->r[5] = 0xFFFFA000u;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 108) = 0xFFFFA000u;
        if (ARG(0) == 0) {
            ARG(0) = *W(c->r[16] + 96);
            c->r[5] = *W(c->r[16] + 104);
            ARG(0) = 0 - ARG(0);
            *W(c->r[16] + 96) = ARG(0);
            ARG(0) = 0 - c->r[5];
            *W(c->r[16] + 104) = ARG(0);
        }
    }
    frame_s0_out_tails459(c);
}



void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887C408(Cpu *c);
void f_0896F568(Cpu *c);
void f_0896F658(Cpu *c);

static void frame_s0_out_tails462(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0896F658; once y (+22) is down to its floor (+132, as unsigned halves), 0x0886E3CC
 * (fighter, 8, 0xC), +7 one up, +96 = (+104 - x) >> 4, +100 = 0x40000, 0x0896F568 and 0x0887C408
 * (fighter, +337, 0x27); before that 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0896B354, f658_land_hop_to_104_c408_27) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0896F658(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132) & 0xFFFF;
    c->r[5] = (uint32_t)S16(c->r[16] + 22) & 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    int above = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (above) { f_08861848(c); frame_s0_out_tails462(c); return; }
    c->r[5] = 8;
    c->r[6] = 0xC; f_0886E3CC(c);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = *W(c->r[16] + 104);
    c->r[6] = *W(c->r[16] + 16);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] - c->r[6];
    ARG(0) = (uint32_t)((int32_t)ARG(0) >> 4);
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = 0x40000;
    *W(c->r[16] + 100) = 0x40000;
    ARG(0) = c->r[16]; f_0896F568(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    ARG(0) = c->r[16];
    c->r[6] = 0x27; f_0887C408(c);
    frame_s0_out_tails462(c);
}

/* (fighter): 0x0886469C when bit 7 of its +75 is set; else 0x08861848 and, when bits 0..2 of its +76 are
 * set, +76 cleared and x (+18) moved by the half for them at 0x08A8FF9E its way (+11) (s0 kept, 0x20
 * frame). */
SFA_FUNC(08972A14, by_75_469c_or_nudge_by_76) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_0886469C(c); frame_s0_out_tails462(c); return; }
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76) & 7;
    c->r[5] = ARG(0) << 24;
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> 24);
    if (c->r[5] != 0) {
        *B(c->r[16] + 76) = 0;
        c->r[7] = 0x08A8FF9Eu;
        c->r[6] = *B(c->r[16] + 11);
        ARG(0) += ARG(0);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) += c->r[7];
        ARG(0) = (uint32_t)S16(ARG(0));
        ARG(0) = c->r[6] != 0 ? c->r[5] + ARG(0) : c->r[5] - ARG(0);
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
    }
    frame_s0_out_tails462(c);
}



void f_08821330(Cpu *c);
void f_08861848(Cpu *c);
void f_0887C408(Cpu *c);
void f_0896F514(Cpu *c);

static void frame_out_tails463(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails463(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): x (+16) by +96 and +96 by +104; once it passes its target x (+100, by the sign of +96), +6
 * one up, x the target, +82 = 0x3E and its x, y (+18, +22) kept at +0x3B0; else 0x08861848 (0x20
 * frame). */
SFA_FUNC(08962040, slide_to_100_mark_3b0) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 16);
    ARG(2) = *W(ARG(0) + 96);
    ARG(3) = *W(ARG(0) + 104);
    ARG(1) += ARG(2);
    *W(ARG(0) + 16) = ARG(1);
    ARG(3) = ARG(2) + ARG(3);
    *W(ARG(0) + 96) = ARG(3);
    ARG(2) = 1;
    ARG(1) = *W(ARG(0) + 100);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(3) < 0) ARG(2) = 0xFFFFFFFFu;
    ARG(3) = *W(ARG(0) + 16);
    ARG(3) = ARG(1) - ARG(3);
    ARG(2) ^= ARG(3);
    if ((int32_t)ARG(2) >= 0) { f_08861848(c); frame_out_tails463(c); return; }
    ARG(2) = *B(ARG(0) + 6) + 1u;
    ARG(3) = 0x3E;
    *B(ARG(0) + 6) = (uint8_t)ARG(2);
    *W(ARG(0) + 16) = ARG(1);
    *H(ARG(0) + 82) = 0x3E;
    ARG(1) = (uint32_t)S16(ARG(0) + 18);
    ARG(2) = ARG(0) + 0x3B0;
    *H(ARG(2)) = (uint16_t)ARG(1);
    ARG(0) = (uint32_t)S16(ARG(0) + 22);
    *H(ARG(2) + 2) = (uint16_t)ARG(0);
    frame_out_tails463(c);
}

/* (fighter): step 2, in the air (+73 = 1), x (+18) the x of 0x08821330's answer + the half for its +11
 * at 0x08A8DD50, y (+22) up by 0x40, +656 = 0x1E, 0x0887C408 (fighter, +337, 0x210), +83 = 0x18 and
 * 0x0896F514 (s0 kept, 0x20 frame). */
SFA_FUNC(0896AF24, place_by_1330_c408_210_f514) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 2;
    c->r[5] = 1;
    *B(c->r[16] + 7) = 2;
    *B(c->r[16] + 73) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_08821330(c);
    ARG(0) = *B(c->r[16] + 11);
    c->r[6] = 0x08A8DD50u;
    ARG(0) += ARG(0);
    c->r[5] = (uint32_t)S16(c->r[2] + 18);
    ARG(0) += c->r[6];
    ARG(0) = (uint32_t)S16(ARG(0));
    c->r[6] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = c->r[5] + ARG(0);
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = c->r[6] + 0x40;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    c->r[5] = 0x1E;
    c->r[6] = (uint32_t)S8(c->r[16] + 337);
    *B(c->r[16] + 656) = 0x1E;
    c->r[5] = c->r[6];
    ARG(0) = c->r[16];
    c->r[6] = 0x210; f_0887C408(c);
    ARG(0) = c->r[16] + 0x53;
    c->r[5] = 0x18;
    *B(ARG(0)) = 0x18;
    ARG(0) = c->r[16]; f_0896F514(c);
    frame_s0_out_tails463(c);
}



void f_08821330(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_088D31AC(Cpu *c);
void f_088D31CC(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_0896F62C(Cpu *c);

static void frame_s0_out_tails464(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x088D3EC0; 0x0886469C when bit 7 of its +75 is set; else +96 the word for its +76 at
 * 0x08AB1534 its way (+11), +76 cleared and 0x088D31AC; then with its +77 set it stands on its floor
 * (+132, +73 cleared), else in the air (+73 = 1) and 0x088D31CC (s0 kept, 0x20 frame). */
SFA_FUNC(089C00B4, f3ec0_dash_by_76_31ac_by_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; f_0886469C(c); frame_s0_out_tails464(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    c->r[5] = 0x08AB1534u;
    ARG(0) <<= 2;
    ARG(0) += c->r[5];
    ARG(0) = *W(ARG(0));
    c->r[5] = *B(c->r[16] + 11);
    *W(c->r[16] + 96) = ARG(0);
    *B(c->r[16] + 76) = 0;
    if (c->r[5] == 0) {
        ARG(0) = 0 - *W(c->r[16] + 96);
        *W(c->r[16] + 96) = ARG(0);
    }
    ARG(0) = c->r[16]; f_088D31AC(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    int none = ARG(0) == 0;
    ARG(0) = 1;
    if (!none) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        frame_s0_out_tails464(c);
        return;
    }
    *B(c->r[16] + 73) = 1;
    ARG(0) = c->r[16]; f_088D31CC(c);
    frame_s0_out_tails464(c);
}

/* (fighter): 0x0896F62C; once y (+22) is down to its floor (+132, as unsigned halves), +7 one up, it
 * stands on it, +16 and +73 cleared, x (+18) the x of 0x08821330's answer + the half for its +337 at
 * 0x08A8DD54 and 0x0886163C (fighter, 0x37); before that 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0896B094, f62c_land_by_1330_163c_37) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0896F62C(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) & 0xFFFF;
    c->r[5] &= 0xFFFF;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    if (c->r[5] != 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails464(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[5] + 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *H(c->r[16] + 20) = 0;
    *H(c->r[16] + 16) = 0;
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16]; f_08821330(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 337);
    c->r[6] = 0x08A8DD54u;
    ARG(0) += ARG(0);
    c->r[5] = (uint32_t)S16(c->r[2] + 18);
    ARG(0) += c->r[6];
    c->r[6] = (uint32_t)S16(ARG(0));
    ARG(0) = c->r[16];
    c->r[5] += c->r[6];
    *H(c->r[16] + 18) = (uint16_t)c->r[5];
    c->r[5] = 0x37; f_0886163C(c);
    frame_s0_out_tails464(c);
}



void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_08867708(Cpu *c);
void f_0886A264(Cpu *c);
void f_0886A2D8(Cpu *c);
void f_08962CD8(Cpu *c);
void f_08962D60(Cpu *c);
void f_08962EA8(Cpu *c);
void f_08962F28(Cpu *c);
void f_08962FE0(Cpu *c);
void f_089631C8(Cpu *c);

/* The tail of a fighter's input check (s0 the fighter): the first of four moves that 0x08867708 finds
 * (fighter, its input slot, kind) and whose own check answers; then a fifth check after 0x0886A264 and
 * a sixth after 0x0886A2D8; then the caller's s0 and ra back and its 0x20 frame gone. Two copies. */
typedef struct {
    uint32_t off[4], kind[4];
    void (*try_[6])(Cpu *);
    uint32_t ra[12];
} InputTail;

static void frame_out_tails466(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter): +82 two down and it shakes about its spot (+18, +22) by the byte pair for +82's low four
 * bits in the table; once +82 is zero step 1, 0, 0, 0 (+4..+7), it is back on the spot and 0x0886163C
 * (fighter, 0); until then 0x08861848 (0x20 frame). Three copies. */
static void shake_about_163c_0_at(Cpu *c, uint32_t spot, uint32_t table, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[6] = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[6] + 82) - 2;
    *H(c->r[6] + 82) = (uint16_t)ARG(0);
    c->r[7] = (uint32_t)S16(c->r[6] + 82);
    c->r[8] = table;
    c->r[5] = c->r[6] + spot;
    ARG(0) = (c->r[7] & 0xF) + c->r[8];
    c->r[9] = (uint32_t)S16(c->r[5] + 2);
    c->r[8] = c->r[9] + (uint32_t)S8(ARG(0) + 1);
    *H(c->r[6] + 22) = (uint16_t)c->r[8];
    c->r[8] = (uint32_t)S16(c->r[5]);
    c->r[9] = (uint32_t)S8(ARG(0));
    ARG(0) = c->r[6];
    c->r[8] += c->r[9];
    *W(c->r[29] + 16) = c->r[31];
    *H(c->r[6] + 18) = (uint16_t)c->r[8];
    if (c->r[7] != 0) { c->r[31] = b[0]; f_08861848(c); frame_out_tails466(c); return; }
    c->r[6] = ARG(0);
    ARG(0) = 1;
    *B(c->r[6] + 4) = 1;
    *B(c->r[6] + 5) = 0;
    *B(c->r[6] + 6) = 0;
    *B(c->r[6] + 7) = 0;
    c->r[7] = (uint32_t)S16(c->r[5]);
    ARG(0) = c->r[6];
    *H(c->r[6] + 18) = (uint16_t)c->r[7];
    c->r[7] = (uint32_t)S16(c->r[5] + 2);
    c->r[5] = 0;
    *H(c->r[6] + 22) = (uint16_t)c->r[7]; c->r[31] = b[1]; f_0886163C(c);
    frame_out_tails466(c);
}

static void input_tail_moves_at(Cpu *c, const InputTail *t) {
    c->r[5] = c->r[16] + t->off[0];
    for (int k = 0; k < 4; k++) {
        ARG(0) = c->r[16];
        c->r[6] = t->kind[k]; c->r[31] = t->ra[2 * k]; f_08867708(c);
        int found = c->r[2] != 0;
        if (k < 3) c->r[5] = c->r[16] + t->off[k + 1];
        if (found) {
            ARG(0) = c->r[16]; c->r[31] = t->ra[2 * k + 1]; t->try_[k](c);
            if (c->r[2] != 0) goto out;
            if (k < 3) c->r[5] = c->r[16] + t->off[k + 1];
        }
    }
    ARG(0) = c->r[16]; c->r[31] = t->ra[8]; f_0886A264(c);
    if (c->r[2] != 0) {
        ARG(0) = c->r[16]; c->r[31] = t->ra[9]; t->try_[4](c);
        if (c->r[2] != 0) goto out;
    }
    ARG(0) = c->r[16]; c->r[31] = t->ra[10]; f_0886A2D8(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = t->ra[11]; t->try_[5](c); }
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089620D4, shake_about_3b0_163c_0) {
    static const uint32_t b[2] = { 0x08962174u, 0x08962160u };
    shake_about_163c_0_at(c, 0x3B0, 0x08A8A804u, b);
}

/* Its inputs at +896, +848, +856 and +864 for 0x11, 1, 5 and 4. */
SFA_FUNC(08962B38, input_tail_moves_7708_b) {
    static const InputTail t = {
        { 0x380, 0x350, 0x358, 0x360 }, { 0x11, 1, 5, 4 },
        { f_08962FE0, f_08962F28, f_08962EA8, f_089631C8, f_08962D60, f_08962CD8 },
        { 0x08962B48u, 0x08962B58u, 0x08962B70u, 0x08962B80u, 0x08962B98u, 0x08962BA8u,
          0x08962BC0u, 0x08962BD0u, 0x08962BE0u, 0x08962BF0u, 0x08962C00u, 0x08962C10u } };
    input_tail_moves_at(c, &t);
}



void f_08821330(Cpu *c);
void f_0886163C(Cpu *c);
void f_0887C408(Cpu *c);

static void frame_s0_out_tails469(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): until +0x390 is set the count +0x53 one down and at zero 0x0887C408 (fighter, +337,
 * 0x210); after, +7 one up, x by 0x08821330's object's +18 (0x180 more facing left), speed (0x30000, 0)
 * with -0x2000 pulls, 0x0887C408 (fighter, +337, 0x211), +1 = 1 and 0x0886163C (fighter, 0x22) (s0
 * kept, 0x20 frame). */
SFA_FUNC(0896AFC0, count_53_or_launch_c408) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 0x390);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16] + 0x53;
        c->r[5] = (uint32_t)S8(ARG(0)) - 1;
        c->r[6] = c->r[5] << 24;
        *B(ARG(0)) = (uint8_t)c->r[5];
        ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
        if (ARG(0) == 0) {
            c->r[5] = (uint32_t)S8(c->r[16] + 337);
            ARG(0) = c->r[16];
            c->r[6] = 0x210; f_0887C408(c);
        }
        frame_s0_out_tails469(c);
        return;
    }
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    ARG(0) = c->r[16]; f_08821330(c);
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = (uint32_t)S16(c->r[2] + 18);
    if (c->r[5] == 0) ARG(0) += 0x180;
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    *W(c->r[16] + 96) = 0x30000;
    *W(c->r[16] + 104) = 0;
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    *W(c->r[16] + 100) = 0xFFFFE000u;
    *W(c->r[16] + 108) = 0xFFFFE000u;
    ARG(0) = c->r[16];
    c->r[6] = 0x211; f_0887C408(c);
    *B(c->r[16] + 1) = 1;
    ARG(0) = c->r[16];
    c->r[5] = 0x22; f_0886163C(c);
    frame_s0_out_tails469(c);
}



void f_08861674(Cpu *c);
void f_08861848(Cpu *c);
void f_0887C408(Cpu *c);

static void frame_s0_out_tails470(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with +123 set it is cleared and 0x0887C408 (fighter, +337, 0x20D) runs; while +77 is set
 * 0x08861848; else it flies (+73 = 1, x and y by the speed, the up speed by its pull) until y reaches
 * the floor +132, then y the floor (+20 cleared), +7 one up, +235 and +73 cleared and 0x08861674
 * (fighter, 0x20) (s0 kept, 0x20 frame). */
SFA_FUNC(089626E4, fly_to_floor_20) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 123);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        *B(c->r[16] + 123) = 0;
        ARG(0) = c->r[16];
        c->r[6] = 0x20D; f_0887C408(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; f_08861848(c);
        frame_s0_out_tails470(c);
        return;
    }
    ARG(0) = *W(c->r[16] + 20);
    c->r[5] = *W(c->r[16] + 16);
    c->r[6] = *W(c->r[16] + 100);
    c->r[7] = 1;
    c->r[8] = *W(c->r[16] + 96);
    *B(c->r[16] + 73) = 1;
    *W(c->r[16] + 20) = ARG(0) + c->r[6];
    *W(c->r[16] + 16) = c->r[5] + c->r[8];
    c->r[5] = *W(c->r[16] + 108);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = c->r[6] + c->r[5];
    c->r[6] = (uint32_t)S16(c->r[16] + 22);
    *W(c->r[16] + 100) = c->r[5];
    if ((int32_t)ARG(0) < (int32_t)c->r[6]) {
        c->r[5] = 1;
        ARG(0) = c->r[16]; f_08861848(c);
        frame_s0_out_tails470(c);
        return;
    }
    c->r[5] = *B(c->r[16] + 7);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *B(c->r[16] + 7) = (uint8_t)(c->r[5] + 1);
    *B(c->r[16] + 235) = 0;
    *B(c->r[16] + 73) = 0;
    *H(c->r[16] + 20) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0x20; f_08861674(c);
    frame_s0_out_tails470(c);
}



void f_0885B640(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861674(Cpu *c);
void f_08861848(Cpu *c);
void f_08861E94(Cpu *c);
void f_08861EDC(Cpu *c);
void f_08862164(Cpu *c);
void f_088623BC(Cpu *c);
void f_08862484(Cpu *c);
void f_088628EC(Cpu *c);
void f_08863114(Cpu *c);
void f_088639C0(Cpu *c);
void f_088639CC(Cpu *c);
void f_08863B40(Cpu *c);
void f_08863D4C(Cpu *c);
void f_0886469C(Cpu *c);
void f_08864740(Cpu *c);
void f_08866824(Cpu *c);
void f_0886BB1C(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_088D3A64(Cpu *c);
void f_088D3EC0(Cpu *c);

static void frame_s0_out_tails471(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x088D3EC0; with bit 7 of +75 set 0x0886469C; else with +373 clear, at +123 (with the
 * pressed bit 5, from +832 when set (cleared) or +760, and no direction in +752) +7 = 4, +123 cleared,
 * +194 and +235 = 1, +11 = +697, 0x08863114, 0x0886CA2C (fighter, +194) and 0x088D3A64 (fighter, 0x23);
 * otherwise with 0x0886BB1C holding +7 cleared and +567 = -1 (s0 kept, 0x20 frame). */
SFA_FUNC(089BFF28, press_32_or_bb1c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = c->r[16]; f_0886469C(c);
        frame_s0_out_tails471(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    if (ARG(0) != 0) { frame_s0_out_tails471(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 123);
    if (ARG(0) != 0) {
        ARG(0) = *W(c->r[16] + 832);
        if (ARG(0) != 0) {
            *W(c->r[16] + 832) = 0;
            ARG(0) = (ARG(0) & 0xFFFF) & 0x20;
        } else {
            ARG(0) = *H(c->r[16] + 760) & 0x20;
        }
        if (ARG(0) != 0) {
            ARG(0) = *H(c->r[16] + 752) & 0xF;
            int still = ARG(0) == 0;
            ARG(0) = 4;
            if (still) {
                *B(c->r[16] + 7) = 4;
                *B(c->r[16] + 123) = 0;
                ARG(0) = 1;
                c->r[5] = (uint32_t)S8(c->r[16] + 697);
                *B(c->r[16] + 194) = 1;
                *B(c->r[16] + 235) = 1;
                *B(c->r[16] + 11) = (uint8_t)c->r[5];
                ARG(0) = c->r[16]; f_08863114(c);
                c->r[5] = (uint32_t)S8(c->r[16] + 194);
                ARG(0) = c->r[16]; f_0886CA2C(c);
                ARG(0) = c->r[16];
                c->r[5] = 0x23; f_088D3A64(c);
                frame_s0_out_tails471(c);
                return;
            }
        }
    }
    ARG(0) = c->r[16]; f_0886BB1C(c);
    ARG(0) = 0xFFFFFFFFu;
    if (c->r[2] != 0) {
        *B(c->r[16] + 7) = 0;
        *B(c->r[16] + 567) = 0xFF;
    }
    frame_s0_out_tails471(c);
}

/* (fighter): with +373 set 0x0885B640; else the first of these checks that holds runs its action:
 * 0x08866824 (fighter, 0) → 0x08862164, 0x08863B40 → 0x08863D4C, 0x088639C0 → 0x088639CC, 0x08861E94 →
 * 0x08861EDC, 0x08862484 → 0x088628EC; failing 0x088623BC too +7 cleared and 0x0886163C (fighter, +77 +
 * 0xA); else 0x08864740 with bit 7 of +75 set, or +11 = +697 and 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0885B6A0, idle_checks_6824_23bc) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; f_0885B640(c);
        frame_s0_out_tails471(c);
        return;
    }
    ARG(0) = c->r[16];
    c->r[5] = 0; f_08866824(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; f_08862164(c); frame_s0_out_tails471(c); return; }
    ARG(0) = c->r[16]; f_08863B40(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; f_08863D4C(c); frame_s0_out_tails471(c); return; }
    ARG(0) = c->r[16]; f_088639C0(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; f_088639CC(c); frame_s0_out_tails471(c); return; }
    ARG(0) = c->r[16]; f_08861E94(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; f_08861EDC(c); frame_s0_out_tails471(c); return; }
    ARG(0) = c->r[16]; f_08862484(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; f_088628EC(c); frame_s0_out_tails471(c); return; }
    ARG(0) = c->r[16]; f_088623BC(c);
    if (c->r[2] == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        *B(c->r[16] + 7) = 0;
        c->r[5] = (ARG(0) + 0xA) & 0xFFFF;
        ARG(0) = c->r[16]; f_0886163C(c);
        frame_s0_out_tails471(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; f_08864740(c);
    } else {
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        ARG(0) = c->r[16];
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        f_08861848(c);
    }
    frame_s0_out_tails471(c);
}

/* (fighter): 0x088D3EC0; with bit 7 of +75 set 0x0886469C; else with +373 clear, at +123 with the press
 * bit 6 (from +832 when set (cleared) or +760) and no direction in +752 +7 one up, +123 cleared, +194 =
 * 2, +235 = 1, +11 = +697, 0x08863114, 0x0886CA2C (fighter, +194) and the move 0x21 by 0x08861674;
 * otherwise with 0x0886BB1C holding +7 cleared and +567 = -1 (s0 kept, 0x20 frame). */
SFA_FUNC(089BFB7C, press_832_40_or_bb1c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = c->r[16]; f_0886469C(c);
        frame_s0_out_tails471(c);
        return;
    }
    int go = S8(c->r[16] + 373) == 0 && S8(c->r[16] + 123) != 0;
    if (go) {
        ARG(0) = *W(c->r[16] + 832);
        if (ARG(0) != 0) {
            *W(c->r[16] + 832) = 0;
            ARG(0) = (ARG(0) & 0xFFFF) & 0x40;
        } else {
            ARG(0) = *H(c->r[16] + 760) & 0x40;
        }
        go = ARG(0) != 0;
    }
    if (go) { ARG(0) = *H(c->r[16] + 752) & 0xF; go = ARG(0) == 0; }
    if (!go) {
        ARG(0) = c->r[16]; f_0886BB1C(c);
        ARG(0) = 0xFFFFFFFFu;
        if (c->r[2] != 0) {
            *B(c->r[16] + 7) = 0;
            *B(c->r[16] + 567) = 0xFF;
        }
        frame_s0_out_tails471(c);
        return;
    }
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *B(c->r[16] + 123) = 0;
    *B(c->r[16] + 194) = 2;
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x21; f_08861674(c);
    frame_s0_out_tails471(c);
}



void f_08821368(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861674(Cpu *c);
void f_08863114(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886BB1C(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_088D3140(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_0896F498(Cpu *c);

static void frame_s0_out_tails472(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails472(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): +7 = 7, +73 = 1, +656 = 0x1E, the start x kept in +104; x moved by a pick from the words at
 * 0x08A8DD58 by the low bits of 0x08821368, y 0xD8 below the floor +132, +0x53 = 0x28, 0x0896F498, the
 * shake (+35 of 0x092E1228 = 0x20), +1 = 1 and 0x0886163C (fighter, 0x41 when it moved its way, else
 * 0x42) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0896B20C, warp_by_dd58_41_42) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 7) = 7;
    c->r[5] = 1;
    *B(c->r[16] + 73) = 1;
    ARG(0) = 0x1E;
    c->r[5] = *W(c->r[16] + 16);
    *B(c->r[16] + 656) = 0x1E;
    *W(c->r[16] + 104) = c->r[5];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = (uint32_t)S16(c->r[16] + 18); f_08821368(c);
    ARG(0) = *W(((c->r[2] & 0xF) << 2) + 0x08A8DD58u);
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    *H(c->r[16] + 18) = (uint16_t)(c->r[17] + ARG(0));
    *H(c->r[16] + 22) = (uint16_t)(c->r[5] + 0xD8);
    c->r[5] = 0x28;
    *B(c->r[16] + 0x53) = 0x28;
    ARG(0) = c->r[16]; f_0896F498(c);
    *B(0x092E1228u + 35) = 0x20;
    c->r[6] = *B(c->r[16] + 11);
    c->r[5] = *W(c->r[16] + 16);
    ARG(0) = *W(c->r[16] + 104);
    c->r[5] = c->r[6] != 0 ? ARG(0) - c->r[5] : c->r[5] - ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 1) = 1;
    int fwd = (int32_t)c->r[5] >= 0;
    ARG(0) = c->r[16];
    c->r[5] = fwd ? 0x41 : 0x42; c->r[31] = fwd ? 0x0896B2E4u : 0x0896B2D0u; f_0886163C(c);
    tail_s0_s1_tails472(c);
}

/* (fighter): 0x088D3EC0; with bit 7 of +75 set 0x0886469C; else with +373 clear, at +123 with the press
 * bit 6 (from +832 when set (cleared) or +760) and the direction 1 in +752: +7 = 7, +123 cleared, +194 =
 * 2, +235 = 1, +11 = +697, 0x08863114, 0x0886CA2C (fighter, +194), +96 = 0x1C0000 (no drag), 0x088D3140
 * and the move 0x22; otherwise with 0x0886BB1C holding +7 cleared and +567 = -1 (s0 kept, 0x20 frame). */
SFA_FUNC(089BFC80, press_40_fwd_dash_22) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = c->r[16]; f_0886469C(c);
        frame_s0_out_tails472(c);
        return;
    }
    int go = S8(c->r[16] + 373) == 0 && S8(c->r[16] + 123) != 0;
    if (go) {
        ARG(0) = *W(c->r[16] + 832);
        if (ARG(0) != 0) {
            *W(c->r[16] + 832) = 0;
            ARG(0) = (ARG(0) & 0xFFFF) & 0x40;
        } else {
            ARG(0) = *H(c->r[16] + 760) & 0x40;
        }
        go = ARG(0) != 0;
    }
    if (go) {
        c->r[5] = *H(c->r[16] + 752) & 0xF;
        ARG(0) = 1;
        go = c->r[5] == ARG(0);
        c->r[5] = 7;
    }
    if (!go) {
        ARG(0) = c->r[16]; f_0886BB1C(c);
        ARG(0) = 0xFFFFFFFFu;
        if (c->r[2] != 0) {
            *B(c->r[16] + 7) = 0;
            *B(c->r[16] + 567) = 0xFF;
        }
        frame_s0_out_tails472(c);
        return;
    }
    *B(c->r[16] + 7) = 7;
    *B(c->r[16] + 123) = 0;
    c->r[5] = 2;
    c->r[6] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 194) = 2;
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[6];
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    *W(c->r[16] + 96) = 0x1C0000;
    *W(c->r[16] + 104) = 0;
    ARG(0) = c->r[16]; f_088D3140(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x22; f_08861674(c);
    frame_s0_out_tails472(c);
}



void f_08861674(Cpu *c);
void f_08863114(Cpu *c);
void f_0886CA2C(Cpu *c);

static void tail_s0_s1_tails473(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): the next step at +7, +235 set and +11 from +697, 0x08863114 and 0x0886CA2C (+194); at
 * +194 = 2 step 2 with +18 moved 12 the facing way; then 0x08861674 with +194 * 2, one on (with +373, or
 * +386 not 1) when the +194 half of 0x08A8FF98 is under +508, (with +386 at 1) when +290 bit 1 is clear. */
SFA_FUNC(089728F4, step_by_194_and_508) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    if (ARG(0) == 2) {
        *B(c->r[16] + 7) = 2;
        c->r[6] = (uint32_t)S16(c->r[16] + 18);
        c->r[7] = *B(c->r[16] + 11);
        c->r[5] = c->r[7] != 0 ? 0xC : 0xFFFFFFF4u;
        *H(c->r[16] + 18) = (uint16_t)(c->r[6] + c->r[5]);
    }
    c->r[5] = (ARG(0) << 1) & 0xFFFF;
    c->r[6] = (uint32_t)S8(c->r[16] + 373);
    int by_508 = c->r[6] != 0;
    if (!by_508) {
        c->r[6] = (uint32_t)S8(c->r[16] + 386);
        by_508 = c->r[6] != c->r[17];
    }
    c->r[6] = 0x08A90000u;
    if (by_508) {
        ARG(0) = (uint32_t)S16(ARG(0) + ARG(0) + 0x08A8FF98u);
        c->r[6] = (uint32_t)S16(c->r[16] + 508);
        if ((int32_t)ARG(0) < (int32_t)c->r[6]) c->r[5] = (c->r[5] + 1) & 0xFFFF;
        ARG(0) = c->r[16]; f_08861674(c);
    } else {
        if ((*H(c->r[16] + 290) & 1) == 0) c->r[5] = (c->r[5] + 1) & 0xFFFF;
        ARG(0) = c->r[16]; f_08861674(c);
    }
    tail_s0_s1_tails473(c);
}



void f_08861674(Cpu *c);
void f_08863114(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886BB1C(Cpu *c);
void f_0886BE50(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_088D3EC0(Cpu *c);

static void frame_s0_out_tails474(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): without +373 a +123 hit with pad +760 bit 0x80 (or the +832 press, used up) and no +752
 * direction starts the dash (the next step, +123 and +194 clear, +235 set, faces +697, 0x08863114,
 * 0x0886CA2C (+194), step 0x25); a negative +77 asks 0x0886BE50 (1: back to step 0); otherwise
 * 0x0886BB1C (taken: step 0 with +567 -1); then 0x088D3EC0 and 0x0886469C with +75 negative. */
SFA_FUNC(089BFDF4, dash_or_guard_b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        int dash = 0;
        if (S8(c->r[16] + 123) != 0) {
            ARG(0) = *W(c->r[16] + 832);
            if (ARG(0) != 0) { *W(c->r[16] + 832) = 0; ARG(0) &= 0x80; }
            else ARG(0) = *H(c->r[16] + 760) & 0x80;
            dash = ARG(0) != 0 && (*H(c->r[16] + 752) & 0xF) == 0;
        }
        if (dash) {
            ARG(0) = *B(c->r[16] + 7);
            *B(c->r[16] + 123) = 0;
            *B(c->r[16] + 7) = (uint8_t)(ARG(0) + 1);
            *B(c->r[16] + 194) = 0;
            c->r[5] = (uint32_t)S8(c->r[16] + 697);
            *B(c->r[16] + 235) = 1;
            *B(c->r[16] + 11) = (uint8_t)c->r[5];
            ARG(0) = c->r[16]; f_08863114(c);
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            ARG(0) = c->r[16]; f_0886CA2C(c);
            ARG(0) = c->r[16]; c->r[5] = 0x25;
            f_08861674(c);
            frame_s0_out_tails474(c);
            return;
        }
        if (S8(c->r[16] + 77) < 0) {
            ARG(0) = c->r[16]; f_0886BE50(c);
            ARG(0) = 1;
            if (c->r[2] == ARG(0)) {
                *B(c->r[16] + 7) = 0;
                frame_s0_out_tails474(c);
                return;
            }
        }
        ARG(0) = c->r[16]; f_0886BB1C(c);
        ARG(0) = 0xFFFFFFFFu;
        if (c->r[2] != 0) {
            *B(c->r[16] + 7) = 0;
            *B(c->r[16] + 567) = 0xFF;
        }
    }
    ARG(0) = c->r[16]; f_088D3EC0(c);
    if (S8(c->r[16] + 75) < 0) { ARG(0) = c->r[16]; f_0886469C(c); }
    frame_s0_out_tails474(c);
}



void f_08861674(Cpu *c);
void f_08863114(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_088D3A64(Cpu *c);

static void tail_s0_s1_tails475(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): the next step, faces +697, +235 set, 0x08863114, 0x0886CA2C (+194), then 0x088D3A64 with
 * the strength: with +386 at 1 (no +373) +194 * 2 (one on with pad +290 bit 1 clear; step 5 for +194 0,
 * step 2 for 1); otherwise by +194 and +508: 0 is step 5 with 0 (+508 under 32) or 1, 1 is step 2 with 2
 * (+508 under 44) or 3, 2 is 4 (+508 under 58) or 5, negatives 1 and others 0. */
SFA_FUNC(089BFA30, strength_by_508) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    if (ARG(0) == 0 && (uint32_t)S8(c->r[16] + 386) == c->r[17]) {
        c->r[6] = *H(c->r[16] + 290) & 1;
        ARG(0) = c->r[5] + c->r[5];
        if (c->r[6] == 0) ARG(0) += 1;
        if (c->r[5] == 0) *B(c->r[16] + 7) = 5;
        else if (c->r[5] == c->r[17]) *B(c->r[16] + 7) = 2;
        c->r[5] = ARG(0);
    } else {
        int32_t k = (int32_t)c->r[5];
        ARG(0) = k < 2;
        if (k == 0) {
            c->r[5] = (int32_t)(uint32_t)S16(c->r[16] + 508) < 32;
            *B(c->r[16] + 7) = 5;
            c->r[5] = c->r[5] != 0 ? 0 : 1;
        } else if (k < 0) {
            c->r[5] = ARG(0);
        } else if (k == 1) {
            c->r[5] = (int32_t)(uint32_t)S16(c->r[16] + 508) < 44;
            *B(c->r[16] + 7) = 2;
            c->r[5] = c->r[5] != 0 ? 2 : 3;
        } else if (k == 2) {
            c->r[5] = (int32_t)(uint32_t)S16(c->r[16] + 508) < 58;
            c->r[5] = c->r[5] != 0 ? 4 : 5;
        } else {
            c->r[5] = 0;
        }
        ARG(0) = c->r[5];
    }
    ARG(0) = c->r[16]; f_088D3A64(c);
    tail_s0_s1_tails475(c);
}

/* (fighter): the next step, faces +697, +235 set, 0x08863114; with pad +290 bit 2 +194 1 is step 2 with
 * 0x0886CA2C (1) and 0x1E, +194 2 with +386 step 3 with 0x0886CA2C (2) and 0x21; otherwise 0x0886CA2C
 * (+194) and 0x08861674 with +194 * 2, one on with +386 at 1 (no +373) when +290 bit 1 is clear, else
 * when the +194 half of 0x08A8A834 is under +508, and 0x22 more for a negative +386. */
SFA_FUNC(08962338, attack_by_a834) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[5] = *H(c->r[16] + 290) & 2;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    if (c->r[5] != 0) {
        if (ARG(0) == c->r[17]) {
            *B(c->r[16] + 7) = 2;
            ARG(0) = c->r[16]; c->r[5] = 1;
            f_0886CA2C(c);
            ARG(0) = c->r[16]; c->r[5] = 0x1E;
            f_08861674(c);
            tail_s0_s1_tails475(c);
            return;
        }
        c->r[5] = (uint32_t)S8(c->r[16] + 386);
        if (c->r[5] != 0) {
            c->r[5] = 2;
            if (ARG(0) == c->r[5]) {
                *B(c->r[16] + 7) = 3;
                ARG(0) = c->r[16]; c->r[5] = 2;
                f_0886CA2C(c);
                ARG(0) = c->r[16]; c->r[5] = 0x21;
                f_08861674(c);
                tail_s0_s1_tails475(c);
                return;
            }
        }
    }
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[7] = (uint32_t)S8(c->r[16] + 373);
    c->r[5] = (ARG(0) << 1) & 0xFFFF;
    c->r[6] = (uint32_t)S8(c->r[16] + 386);
    if (c->r[7] == 0 && c->r[6] == c->r[17]) {
        if ((*H(c->r[16] + 290) & 1) == 0) c->r[5] = (c->r[5] + 1) & 0xFFFF;
    } else {
        c->r[7] = 0x08A8A834u;
        c->r[4] = (int32_t)(uint32_t)S16(ARG(0) + ARG(0) + c->r[7]) < (int32_t)(uint32_t)S16(c->r[16] + 508);
        if (c->r[4] != 0) c->r[5] = (c->r[5] + 1) & 0xFFFF;
    }
    if ((int32_t)c->r[6] < 0) c->r[5] = (c->r[5] + 0x22) & 0xFFFF;
    ARG(0) = c->r[16]; f_08861674(c);
    tail_s0_s1_tails475(c);
}

/* (fighter): the next step, faces +697, +235 set, 0x08863114; at +194 1 with pad +290 bit 2 (+386 not
 * negative) a hop (step 2, 0x0886CA2C (1), +96 0x36000 the facing way, +100 0x40000, +108 -0x6000,
 * +123 clear, 0x1F); otherwise 0x0886CA2C (+194) and 0x08861674 with +194 * 2 + 6, one on with +386 at
 * 1 (no +373) when +290 bit 1 is clear, else when the +194 half of 0x08A8A83A is under +508, and 0x22
 * more for a negative +386. */
SFA_FUNC(08962584, attack_or_hop_a83a) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 386);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    if ((int32_t)c->r[5] >= 0 && ARG(0) == c->r[17] && (*H(c->r[16] + 290) & 2)) {
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16]; c->r[5] = 1;
        f_0886CA2C(c);
        *W(c->r[16] + 96) = *B(c->r[16] + 11) != 0 ? 0x36000 : 0xFFFCA000u;
        *W(c->r[16] + 100) = 0x40000;
        *W(c->r[16] + 108) = 0xFFFFA000u;
        *B(c->r[16] + 123) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x1F;
        f_08861674(c);
        tail_s0_s1_tails475(c);
        return;
    }
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[7] = (uint32_t)S8(c->r[16] + 373);
    c->r[5] = ((ARG(0) << 1) + 6) & 0xFFFF;
    c->r[6] = (uint32_t)S8(c->r[16] + 386);
    if (c->r[7] == 0 && c->r[6] == c->r[17]) {
        if ((*H(c->r[16] + 290) & 1) == 0) c->r[5] = (c->r[5] + 1) & 0xFFFF;
    } else {
        c->r[7] = 0x08A8A83Au;
        c->r[4] = (int32_t)(uint32_t)S16(ARG(0) + ARG(0) + c->r[7]) < (int32_t)(uint32_t)S16(c->r[16] + 508);
        if (c->r[4] != 0) c->r[5] = (c->r[5] + 1) & 0xFFFF;
    }
    if ((int32_t)c->r[6] < 0) c->r[5] = (c->r[5] + 0x22) & 0xFFFF;
    ARG(0) = c->r[16]; f_08861674(c);
    tail_s0_s1_tails475(c);
}



void f_08861848(Cpu *c);
void f_08921850(Cpu *c);
void f_08922AC0(Cpu *c);
void f_08922BC0(Cpu *c);

/* (fighter): 0x08922AC0 when 0x08921850 is set; else 0x08922BC0 without +77, then 0x08861848. */
SFA_FUNC(08922A68, by_1850_2ac0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08921850(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; f_08922AC0(c); }
    else {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08922BC0(c); }
        ARG(0) = c->r[16]; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_0886D440(Cpu *c);

/* The state (+7) on, 0x0886D440 and 0x088370D8, then move 0x2B, or 0x2F with +73 (each call from
 * its own return address). */
static void step7_2b_2f(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b2b, uint32_t b2f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[31] = b1; f_0886D440(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f_088370D8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 73);
    int alt = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (alt) { c->r[5] = 0x2F; c->r[31] = b2f; f_0886163C(c); }
    else { c->r[5] = 0x2B; c->r[31] = b2b; f_0886163C(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the state on, then move 0x2B / 0x2F. */
SFA_FUNC(0899F3E8, step7_2b_2f_m) { step7_2b_2f(c, 0x0899F408u, 0x0899F410u, 0x0899F428u, 0x0899F438u); }



void f_08861848(Cpu *c);
void f_088823E0(Cpu *c);
void f_089A2010(Cpu *c);

/* With +76 set: the state (+7) on, out of play (+237 -1), +82 30, 0x088823E0 (fighter, dx, look) by
 * +73 (each from its own call) and fn; then 0x08861848. */
static void out76_step(Cpu *c, uint32_t dx0, uint32_t lk0, uint32_t b0, uint32_t dx1, uint32_t lk1,
                       uint32_t b1, void (*fn)(Cpu *), uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xFFFFFFFFu;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 237) = (uint8_t)c->r[5];
        ARG(0) = 0x1E;
        c->r[5] = (uint32_t)S8(c->r[16] + 73);
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = c->r[16];
        if (c->r[5] != 0) { c->r[5] = dx1; c->r[6] = lk1; c->r[31] = b1; f_088823E0(c); }
        else { c->r[5] = dx0; c->r[6] = lk0; c->r[31] = b0; f_088823E0(c); }
        ARG(0) = c->r[16]; c->r[31] = b2; fn(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b3; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(0899F448, out76_2010) { out76_step(c, 1, 0x30, 0x0899F494u, 0xFFFFFFFDu, 0x41, 0x0899F4ACu, f_089A2010, 0x0899F4B4u, 0x0899F4BCu); }



void f_08962804(Cpu *c);
void f_0896287C(Cpu *c);

/* (fighter): with +192 set +696 set and 0x08962804 (state 0) or 0x0896287C; else +696 cleared and
 * the state's (+7) handler from the 0x08A8A814 table (0x08A8A824 with +193 set). */
SFA_FUNC(08962298, by_state_192) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S8(ARG(0) + 192);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *B(ARG(0) + 7);
    if (ARG(2) == 0) {
        ARG(2) = (uint32_t)S8(ARG(0) + 193);
        *B(ARG(0) + 696) = 0;
        int alt = ARG(2) != 0;
        ARG(1) <<= 2;
        if (!alt) {
            ARG(2) = 0x08A8A814u;
            ARG(1) += ARG(2);
            ARG(1) = *W(ARG(1));
            rt_call_indirect(c, ARG(1));
        } else {
            ARG(2) = 0x08A8A824u;
            ARG(1) += ARG(2);
            ARG(1) = *W(ARG(1));
            rt_call_indirect(c, ARG(1));
        }
    } else {
        ARG(2) = 1;
        *B(ARG(0) + 696) = (uint8_t)ARG(2);
        if (ARG(1) == 0) { f_08962804(c); }
        else { f_0896287C(c); }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_08861674(Cpu *c);
void f_08863A50(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_08962950(Cpu *c);

/* (fighter): unless +373 is set with +491 bit 3 (0x08962950), state 3 with +235 set, 0x08863A50,
 * 0x0886CA2C (+194) and 0x08861674 with 0x18 (0x12 airborne), +3 with +193, plus +194. */
SFA_FUNC(08962898, move_by_194_1674) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 491) & 8;
        if (ARG(0) != 0) { ARG(0) = c->r[16]; f_08962950(c); goto done; }
    }
    ARG(0) = 3;
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 235) = (uint8_t)c->r[5];
    ARG(0) = c->r[16]; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    c->r[5] = 0x18;
    if (ARG(0) == 0) c->r[5] = 0x12;
    c->r[6] = (uint32_t)S8(c->r[16] + 193);
    ARG(0) = c->r[5];
    if (c->r[6] != 0) ARG(0) = (c->r[5] + 3) & 0xFFFF;
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = ARG(0) + c->r[6];
    ARG(0) = c->r[16];
    c->r[5] &= 0xFFFF; f_08861674(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_0882E1A0(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887DD30(Cpu *c);
void f_0887DEE4(Cpu *c);

/* (fighter): every 4th frame (+832) 0x0887DD30 (0x5D, 0x5E with +82 bit 3) and 0x0886E3CC (9, 4)
 * for its owner; then the +82 count: at its end +6 on, 0x0882E1A0, a push back (x -16 .., mirrored
 * when facing 0) and 0x0887DEE4 (0x20 or -0x20, 0). */
SFA_FUNC(08961F64, shake_then_push) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 832) + 1;
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    c->r[5] &= 3;
    *W(c->r[29] + 20) = c->r[31];
    *W(c->r[16] + 832) = c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = ARG(0) & 8;
        ARG(0) = c->r[5] != 0 ? 0x5E : 0x5D;
        c->r[5] = ARG(0);
        ARG(0) = c->r[16]; f_0887DD30(c);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 9; c->r[6] = 4; f_0886E3CC(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 82);
    }
    ARG(0) -= 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *B(c->r[16] + 6);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 6) = (uint8_t)c->r[5]; f_0882E1A0(c);
        ARG(0) = 0xFFF00000u;
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = 0x10000;
        *W(c->r[16] + 104) = ARG(0);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = 0x20;
        if (c->r[5] == 0) {
            ARG(0) = 0x100000;
            *W(c->r[16] + 96) = ARG(0);
            ARG(0) = 0xFFFF0000u;
            *W(c->r[16] + 104) = ARG(0);
            ARG(0) = 0xFFFFFFE0u;
        }
        c->r[5] = (uint32_t)((int32_t)(ARG(0) << 16) >> 16);
        ARG(0) = c->r[16];
        c->r[6] = 0; f_0887DEE4(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886DC78(Cpu *c);
void f_0887E14C(Cpu *c);

/* One of two routines on x (a0) in a fresh 0x20 frame with ra at +16: `b` when take_b. */
static void ra20_pick(Cpu *c, int take_b, void (*a)(Cpu *), uint32_t ra_a, void (*b)(Cpu *), uint32_t ra_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    if (take_b) { c->r[31] = ra_b; b(c); }
    else { c->r[31] = ra_a; a(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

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

/* The landing step: with +73 set the step bytes +4..+7 become 1, 0, 3, 1. */
static void land_steps(uint32_t x) {
    if (S8(x + 73) == 0) return;
    *B(x + 4) = 1;
    *B(x + 5) = 0;
    *B(x + 6) = 3;
    *B(x + 7) = 1;
}

/* (x): the +82 timer down; at 0 the landing steps and 0x0886DC78, else 0x08861848. */
static void timer82_land(Cpu *c, uint32_t ra_land, uint32_t ra_run) {
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    int done = c->r[5] == 0;
    if (done) {
        c->r[5] = (uint32_t)S8(ARG(0) + 73);
        land_steps(ARG(0));
        if (c->r[5] != 0) { c->r[5] = 1; c->r[6] = 3; } else c->r[5] = 1;
    }
    ra20_pick(c, done, f_08861848, ra_run, f_0886DC78, ra_land);
}

/* (x): a hit (+75) steps on with action `act`; else the +77 clear and 0x08861848. */
static void hit_action(Cpu *c, uint32_t act, uint32_t ra_act, uint32_t ra_flag, uint32_t ra_run) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in(c);
    if ((int32_t)c->r[5] < 0) {
        *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
        c->r[5] = act;
        call_x(c, x, f_088616EC, ra_act);
    } else {
        if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x(c, x, f_0887E14C, ra_flag); }
        call_x(c, x, f_08861848, ra_run);
    }
    frame_x_out(c);
}

/* (x): the +82 timer down; past 0 the part +6 on, +82 3, 0x0887E14C and action 0x16. */
SFA_FUNC(08962180, timer82_part_on) {
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1;
    uint32_t x = frame_x_in(c);
    *H(x + 82) = (uint16_t)c->r[5];
    if ((int16_t)c->r[5] < 0) {
        *B(x + 6) = (uint8_t)(*B(x + 6) + 1);
        *H(x + 82) = 3;
        call_x(c, x, f_0887E14C, 0x089621C8u);
        c->r[5] = 0x16;
        call_x(c, x, f_088616EC, 0x089621D4u);
    }
    frame_x_out(c);
}

SFA_FUNC(0899F8B0, hit_action_3a) { hit_action(c, 0x3A, 0x0899F8E0u, 0x0899F900u, 0x0899F908u); }

SFA_FUNC(0899F4CC, timer82_land_q) { timer82_land(c, 0x0899F528u, 0x0899F4F4u); }



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0887E14C(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in_tails546(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out_tails546(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x_tails546(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): a hit (+75) steps on with the speeds 0x5E000 / 0x80000 / -0x8000 / -0x5800 and action
 * 0x37; else the +77 clear and 0x08861848. */
SFA_FUNC(0899F5EC, hit_launch_37) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in_tails546(c);
    if ((int32_t)c->r[5] < 0) {
        *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
        *W(x + 96) = 0x5E000;
        *W(x + 100) = 0x80000;
        *W(x + 104) = 0xFFFF8000u;
        *W(x + 108) = 0xFFFFA800u;
        c->r[5] = 0x37;
        call_x_tails546(c, x, f_088616EC, 0x0899F640u);
    } else {
        if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x_tails546(c, x, f_0887E14C, 0x0899F660u); }
        call_x_tails546(c, x, f_08861848, 0x0899F668u);
    }
    frame_x_out_tails546(c);
}



void f_088616EC(Cpu *c);
void f_08862004(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_088D2D74(Cpu *c);
void f_088D2E54(Cpu *c);
void f_088D39D0(Cpu *c);
void f_088D3EC0(Cpu *c);

/* (fighter): 0x088D3EC0 and 0x08862004; on reaching the wall (+238 = +78) +7 on, the hit 0x50 + strength,
   0x088D39D0 (-0x20, 0x3E), 0x088D2E54 (0x34), 0x088D2D74 (opponent) and move 0x20; 0x0886DDCC. A frame
   keeping s0, s1 (the opponent). */
SFA_FUNC(089BC110, hold_wall_50) {
    gaddr o = ARG(0);
    uint32_t s0 = c->r[16], s1 = c->r[17], ra = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = s0; c->r[16] = o;
    *W(c->r[29] + 20) = s1; *W(c->r[29] + 24) = ra;
    gaddr p = *W(o + 92); c->r[17] = p;
    ARG(0) = o; f_088D3EC0(c);
    ARG(0) = o; f_08862004(c);
    if (S8(o + 238) == S8(o + 78)) {
        *B(o + 7) = (uint8_t)(*B(o + 7) + 1);
        ARG(0) = o; ARG(1) = (uint32_t)(S8(o + 194) + 0x50); f_0886B68C(c);
        ARG(0) = o; ARG(1) = 0xFFFFFFE0u; ARG(2) = 0x3E; f_088D39D0(c);
        ARG(0) = o; ARG(1) = 0x34; f_088D2E54(c);
        ARG(0) = p; f_088D2D74(c);
        ARG(0) = o; ARG(1) = 0x20; f_088616EC(c);
    }
    ARG(0) = o; f_0886DDCC(c);
    c->r[16] = s0; c->r[17] = s1; c->r[31] = ra; c->r[29] += 0x20;
}


#define NONE 0xFFFFFFFFu
#define PLAIN(check, b1, start, b2) { check, NONE, NONE, b1, start, NONE, b2 }
#define INPUT(check, off, code, b1, start, b2) { check, off, code, b1, start, NONE, b2 }
#define COUNT(t) ((int)(sizeof(t) / sizeof((t)[0])))

void f_08867708(Cpu *c);
void f_08868488(Cpu *c);
void f_0886A1E4(Cpu *c);
void f_0886A264(Cpu *c);
void f_0886A2D8(Cpu *c);
void f_08962C20(Cpu *c);
void f_08962CD8(Cpu *c);
void f_08962D60(Cpu *c);
void f_08962EA8(Cpu *c);
void f_08962F28(Cpu *c);
void f_08962FE0(Cpu *c);
void f_0896309C(Cpu *c);
void f_08963138(Cpu *c);
void f_089631C8(Cpu *c);
void f_0896327C(Cpu *c);
void f_0896331C(Cpu *c);
void f_0896341C(Cpu *c);
void f_08963490(Cpu *c);

/* One step: `check` (fighter, fighter + off, code), where NONE leaves that argument as it was, and
   the move's `start` (fighter, arg) when it passes. */
typedef struct {
    void (*check)(Cpu *);
    uint32_t off, code, back_check;
    void (*start)(Cpu *);
    uint32_t arg, back_start;
} Check;

/* The steps in order; returns 1 as soon as a start returns nonzero. */
static int run(Cpu *c, gaddr o, const Check *t, int n) {
    for (int i = 0; i < n; i++) {
        if (t[i].off != NONE) ARG(1) = o + t[i].off;
        ARG(0) = o;
        if (t[i].code != NONE) ARG(2) = t[i].code;
        c->r[31] = t[i].back_check;
        t[i].check(c);
        if (c->r[2] == 0) continue;
        ARG(0) = o;
        if (t[i].arg != NONE) ARG(1) = t[i].arg;
        c->r[31] = t[i].back_start;
        t[i].start(c);
        if (c->r[2] != 0) return 1;
    }
    return 0;
}

static void enter(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_inputs319(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* (fighter): the same turn on +251. */
SFA_FUNC(08962990, move_inputs_62990) {
    static const Check first[] = {
        PLAIN(f_0886A1E4, 0x089629A4u, f_08962C20, 0x089629B4u),
        INPUT(f_08868488, 0x3A0, 0x21, 0x089629CCu, f_0896327C, 0x089629DCu),
        INPUT(f_08867708, 0x390, 0x15, 0x089629F4u, f_0896341C, 0x08962A04u),
        INPUT(f_08867708, 0x398, 0x16, 0x08962A1Cu, f_08963490, 0x08962A2Cu),
        INPUT(f_08867708, 0x370, 0x1B, 0x08962A44u, f_08963138, 0x08962A54u),
        INPUT(f_08867708, 0x368, 0x1C, 0x08962A6Cu, f_0896309C, 0x08962A7Cu),
        INPUT(f_08867708, 0x3A8, 0x18, 0x08962A94u, f_0896331C, 0x08962AA4u),
    };
    static const Check free_order[] = {
        INPUT(f_08867708, 0x358, 0x5, 0x08962AC8u, f_08962EA8, 0x08962AD8u),
        INPUT(f_08867708, 0x380, 0x11, 0x08962AF0u, f_08962FE0, 0x08962B00u),
        INPUT(f_08867708, 0x350, 0x1, 0x08962B18u, f_08962F28, 0x08962B28u),
    };
    static const Check held_order[] = {
        INPUT(f_08867708, 0x380, 0x11, 0x08962B48u, f_08962FE0, 0x08962B58u),
        INPUT(f_08867708, 0x350, 0x1, 0x08962B70u, f_08962F28, 0x08962B80u),
        INPUT(f_08867708, 0x358, 0x5, 0x08962B98u, f_08962EA8, 0x08962BA8u),
    };
    static const Check last[] = {
        INPUT(f_08867708, 0x360, 0x4, 0x08962BC0u, f_089631C8, 0x08962BD0u),
        PLAIN(f_0886A264, 0x08962BE0u, f_08962D60, 0x08962BF0u),
        PLAIN(f_0886A2D8, 0x08962C00u, f_08962CD8, 0x08962C10u),
    };
    gaddr o = ARG(0);
    uint32_t sv[2];
    enter(c, o, sv);
    if (!run(c, o, first, COUNT(first))) {
        int ended = S8(o + 251) == 0 ? run(c, o, free_order, COUNT(free_order))
                                     : run(c, o, held_order, COUNT(held_order));
        if (!ended) run(c, o, last, COUNT(last));
    }
    leave_inputs319(c, sv);
}


#include "../object/step.h"

void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);

static void call1(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void frame_in(Cpu *c, uint32_t *ra) { *ra = c->r[31]; c->r[29] -= 0x20; *W(c->r[29] + 16) = *ra; }

static void frame_out_moves148(Cpu *c, uint32_t ra) { c->r[31] = ra; c->r[29] += 0x20; }

static void enter_moves148(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static void stand(gaddr o) { *B(o + 4) = 1; *B(o + 5) = 0; *B(o + 6) = 0; *B(o + 7) = 0; }

/* (fighter): when the animation ends, standing again facing the other way; else ticked. */
SFA_FUNC(08961E30, move_end_turn) {
    gaddr o = ARG(0);
    uint32_t ra;
    frame_in(c, &ra);
    if (S8(o + 75) < 0) {
        uint32_t f = *B(o + 11);
        stand(o);
        *B(o + 11) = (uint8_t)(f ^ 1);
        call2(c, o, 0, f_0886163C, 0x08961E68u);
    } else call1(c, o, f_08861848, 0x08961E7Cu);
    frame_out_moves148(c, ra);
}

/* (fighter): ticked; when the +82 timer runs out, standing again. */
SFA_FUNC(08929DBC, move_tick_timer_stand) {
    gaddr o = ARG(0);
    uint32_t sv[2];
    enter_moves148(c, o, sv);
    call1(c, o, f_08861848, 0x08929DD0u);
    uint32_t t = (uint32_t)S16(o + 82) - 1;
    *H(o + 82) = (uint16_t)t;
    if ((int16_t)t == 0) { stand(o); call2(c, o, 0, f_0886163C, 0x08929E08u); }
    leave(c, sv);
}



void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);

static void call1_moves154(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2_moves154(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void frame_in_moves154(Cpu *c, uint32_t *ra) { *ra = c->r[31]; c->r[29] -= 0x20; *W(c->r[29] + 16) = *ra; }

static void frame_out_moves154(Cpu *c, uint32_t ra) { c->r[31] = ra; c->r[29] += 0x20; }

/* (fighter): step 0 picks move 0x22 (step 1); later, back to standing when the animation ends, else ticked. */
static void start_22_or_end(Cpu *c, uint32_t b_start, uint32_t b_stand, uint32_t b_tick) {
    gaddr o = ARG(0);
    uint32_t ra;
    uint32_t st = *B(o + 7);
    frame_in_moves154(c, &ra);
    if (st == 0) { *B(o + 7) = 1; call2_moves154(c, o, 0x22, f_0886163C, b_start); }
    else if (S8(o + 75) < 0) {
        *B(o + 4) = 1; *B(o + 5) = 0; *B(o + 6) = 0; *B(o + 7) = 0;
        call2_moves154(c, o, 0, f_0886163C, b_stand);
    } else call1_moves154(c, o, f_08861848, b_tick);
    frame_out_moves154(c, ra);
}

SFA_FUNC(0899DE6C, move_start_22_or_end) { start_22_or_end(c, 0x0899DE8Cu, 0x0899DEBCu, 0x0899DED0u); }



void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_08908BA8(Cpu *c);
void f_08911058(Cpu *c);
void f_08911550(Cpu *c);
void f_0892EA9C(Cpu *c);

static void call1_moves155(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2_moves155(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void enter_moves155(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves155(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static gaddr by_strength(gaddr tab, gaddr o, uint32_t size) { return tab + (uint32_t)S8(o + 194) * size; }

/* (fighter): 0x08911550; the +82 charge timer runs down; when out, or with +508 below 32, released
   (0x08911058); else ticked. */
SFA_FUNC(08910D94, move_charge_release) {
    gaddr o = ARG(0);
    uint32_t sv[2];
    enter_moves155(c, o, sv);
    call1_moves155(c, o, f_08911550, 0x08910DA8u);
    uint32_t t = (uint32_t)S16(o + 82) - 1;
    *H(o + 82) = (uint16_t)t;
    if ((int16_t)t == 0) call1_moves155(c, o, f_08911058, 0x08910DCCu);
    else if (S16(o + 508) < 32) call1_moves155(c, o, f_08911058, 0x08910DE8u);
    else call1_moves155(c, o, f_08861848, 0x08910DF8u);
    leave_moves155(c, sv);
}

/* (fighter): 0x0892EA9C; on reaching its target x (+16 = +108) step 3, +82 = 72 and move 0x23 (0x36 when
   the opponent is in state 11); else ticked. */
SFA_FUNC(08929D48, move_reach_target) {
    gaddr o = ARG(0);
    uint32_t sv[2];
    enter_moves155(c, o, sv);
    call1_moves155(c, o, f_0892EA9C, 0x08929D5Cu);
    if (*W(o + 16) == *W(o + 108)) {
        *B(o + 7) = 3;
        gaddr opp = *W(o + 92);
        *H(o + 82) = 0x48;
        call2_moves155(c, o, S8(opp + 338) == 0xB ? 0x36 : 0x23, f_0886163C, 0x08929DACu);
    } else call1_moves155(c, o, f_08861848, 0x08929D74u);
    leave_moves155(c, sv);
}

/* (fighter): with a frame flag (3: x speeds by strength from 0x08A53ADC) and 0x08908BA8 negative the x
   speeds stop; ticked. */
SFA_FUNC(08907700, move_flag_speed_check) {
    gaddr o = ARG(0);
    uint32_t sv[2];
    int32_t k = S8(o + 77);
    enter_moves155(c, o, sv);
    if (k != 0) {
        if (k == 3) {
            gaddr e = by_strength(0x08A53ADCu, o, 4);
            *W(o + 96) = *W(e); *W(o + 104) = *W(e + 12);
        }
        call1_moves155(c, o, f_08908BA8, 0x08907750u);
        if ((int32_t)c->r[2] < 0) { *W(o + 104) = 0; *W(o + 96) = 0; }
    }
    call1_moves155(c, o, f_08861848, 0x08907768u);
    leave_moves155(c, sv);
}



void f_08821330(Cpu *c);
void f_0886163C(Cpu *c);

static void call1_moves161(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2_moves161(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void enter_moves161(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves161(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* (fighter): a throw: +1 = 1, step 2, +108 keeps its x, placed 0x230 / -0xB0 from the opponent
   (0x08821330) by its side, x 8.0, move 0x22. */
SFA_FUNC(08929CD0, move_throw_place) {
    gaddr o = ARG(0);
    uint32_t sv[2];
    enter_moves161(c, o, sv);
    *B(o + 1) = 1;
    uint32_t x = *W(o + 16);
    *B(o + 7) = 2; *W(o + 108) = x;
    call1_moves161(c, o, f_08821330, 0x08929D00u);
    int32_t d = S8(o + 337) != 0 ? 0x230 : -0xB0;
    *H(o + 18) = (uint16_t)(d + S16(c->r[2] + 18));
    *W(o + 96) = 0x80000; *W(o + 104) = 0;
    call2_moves161(c, o, 0x22, f_0886163C, 0x08929D38u);
    leave_moves161(c, sv);
}



void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_08864740(Cpu *c);

static void call1_moves168(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void frame_in_moves168(Cpu *c, uint32_t *ra) { *ra = c->r[31]; c->r[29] -= 0x20; *W(c->r[29] + 16) = *ra; }

static void frame_out_moves168(Cpu *c, uint32_t ra) { c->r[31] = ra; c->r[29] += 0x20; }

/* (fighter): ended: crouching with +696, else standing; not ended ticked. */
SFA_FUNC(0885B640, move_end_by_696) {
    gaddr o = ARG(0); uint32_t ra;
    frame_in_moves168(c, &ra);
    if (S8(o + 75) & 0x80) {
        if (S8(o + 696) != 0) call1_moves168(c, o, f_08864740, 0x0885B680u);
        else call1_moves168(c, o, f_0886469C, 0x0885B66Cu);
    } else call1_moves168(c, o, f_08861848, 0x0885B694u);
    frame_out_moves168(c, ra);
}



void f_0886163C(Cpu *c);
void f_0887C408(Cpu *c);
void f_0890E6C0(Cpu *c);

static void call1_moves176(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2_moves176(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void enter_moves176(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves176(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* (fighter): a jump: step 2, +73 = 1, 0x90 toward its side and 56 up, x 4.0, y 1.0, fall -0.164;
   0x0890E6C0, cue 0x220 from its side and move 0x38. */
SFA_FUNC(0890E248, move_side_jump_38) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves176(c, o, sv);
    *B(o + 7) = 2; *B(o + 73) = 1;
    uint32_t d = S8(o + 337) != 0 ? 0x90u : 0xFF70u;
    int32_t x = S16(o + 18), y = S16(o + 22);
    *H(o + 18) = (uint16_t)(x + d);
    *H(o + 22) = (uint16_t)(y + 0x38);
    *W(o + 96) = 0x40000; *W(o + 104) = 0; *W(o + 100) = 0x10000; *W(o + 108) = 0xFFFFD600u;
    call1_moves176(c, o, f_0890E6C0, 0x0890E2B4u);
    ARG(0) = o; ARG(1) = (uint32_t)(int32_t)S8(o + 337); ARG(2) = 0x220; c->r[31] = 0x0890E2C4u; f_0887C408(c);
    call2_moves176(c, o, 0x38, f_0886163C, 0x0890E2D0u);
    leave_moves176(c, sv);
}


void f_08863114(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_088D3A64(Cpu *c);

static void call1_moves225(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2_moves225(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void enter3(Cpu *c, gaddr o, uint32_t sv[3]) {
    sv[0] = c->r[16]; sv[1] = c->r[17]; sv[2] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1]; *W(c->r[29] + 24) = sv[2];
    c->r[16] = o;
}

static void leave3(Cpu *c, const uint32_t sv[3]) {
    c->r[16] = sv[0]; c->r[17] = sv[1]; c->r[31] = sv[2]; c->r[29] += 0x20;
}

static void step_on(gaddr o) { *B(o + 7) = (uint8_t)(*B(o + 7) + 1); }

/* (character): +7 on, facing the opponent, +235 = 1, 0x08863114, the meter by strength, and 0x088D3A64
   with a strength level: unlocked with no choice made 2 x strength (+1 without +290 bit 0; step 2 at
   strength 0); else by distance (+508): strength 0 step 2 and 0 / 1 at 32, strength 1 2 / 3 at 46,
   strength 2 4 / 5 at 58. */
SFA_FUNC(089B87A8, part_level_by_distance) {
    gaddr o = ARG(0); uint32_t sv[3];
    enter3(c, o, sv);
    step_on(o);
    c->r[17] = 1;
    int32_t face = S8(o + 697);
    *B(o + 235) = 1; *B(o + 11) = (uint8_t)face;
    call1_moves225(c, o, f_08863114, 0x089B87E0u);
    call2_moves225(c, o, (uint32_t)(int32_t)S8(o + 194), f_0886CA2C, 0x089B87ECu);
    int32_t s = S8(o + 194);
    uint32_t n;
    if (S8(o + 373) == 0 && S8(o + 386) == 1) {
        n = (uint32_t)(s + s);
        if ((*H(o + 290) & 1) == 0) n += 1;
        if (s == 0) *B(o + 7) = 2;
    } else if (s < 0) n = 1;
    else if (s == 0) { *B(o + 7) = 2; n = S16(o + 508) < 32 ? 0 : 1; }
    else if (s == 1) n = S16(o + 508) < 46 ? 2 : 3;
    else if (s == 2) n = S16(o + 508) < 58 ? 4 : 5;
    else n = 0;
    call2_moves225(c, o, n, f_088D3A64, 0x089B88C0u);
    leave3(c, sv);
}


void f_08861674(Cpu *c);
void f_08863114(Cpu *c);
void f_0886CA2C(Cpu *c);

static void call1_moves230(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2_moves230(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void enter3_moves230(Cpu *c, gaddr o, uint32_t sv[3]) {
    sv[0] = c->r[16]; sv[1] = c->r[17]; sv[2] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1]; *W(c->r[29] + 24) = sv[2];
    c->r[16] = o;
}

static void leave3_moves230(Cpu *c, const uint32_t sv[3]) {
    c->r[16] = sv[0]; c->r[17] = sv[1]; c->r[31] = sv[2]; c->r[29] += 0x20;
}

/* (fighter): +7 on, facing the opponent, +235 = 1, 0x08863114, the meter by strength and move 2 x
   strength (+1 beyond the distance from 0x08A92510; at strength 0 every fifth use (+668) 0x20; at
   strength 1 with +290 bit 1 0x1E) of its list. */
SFA_FUNC(0897B0C4, special_counted_fifth) {
    gaddr o = ARG(0); uint32_t sv[3];
    enter3_moves230(c, o, sv);
    uint32_t st = *B(o + 7);
    int32_t face = S8(o + 697);
    *B(o + 7) = (uint8_t)(st + 1);
    c->r[17] = 1;
    *B(o + 11) = (uint8_t)face; *B(o + 235) = 1;
    call1_moves230(c, o, f_08863114, 0x0897B0FCu);
    call2_moves230(c, o, (uint32_t)(int32_t)S8(o + 194), f_0886CA2C, 0x0897B108u);
    int32_t s = S8(o + 194);
    uint32_t n = (uint32_t)(s << 1) & 0xFFFF;
    if (s == 0) {
        gaddr p = o + 0x29C;
        int32_t k = S8(p);
        *B(p) = (uint8_t)(k + 1);
        if (k < 5) { *B(o + 668) = 0; n = 0x20; }
    }
    if (S16(0x08A92510u + (uint32_t)(s + s)) < S16(o + 508)) n = (n + 1) & 0xFFFF;
    if (s == 1 && (*H(o + 290) & 2)) n = 0x1E;
    call2_moves230(c, o, n, f_08861674, 0x0897B190u);
    leave3_moves230(c, sv);
}

/* (fighter): +7 on, facing the opponent, +235 = 1, +123 / +82 cleared, 0x08863114, the meter by strength
   and move 2 x strength (+1 unlocked with no choice made without +290 bit 0, else beyond the distance
   from 0x08A5FED4; move 4 sets step 2) of its list. */
SFA_FUNC(089146E8, special_by_distance_b) {
    gaddr o = ARG(0); uint32_t sv[3];
    enter3_moves230(c, o, sv);
    uint32_t st = *B(o + 7);
    int32_t face = S8(o + 697);
    *B(o + 7) = (uint8_t)(st + 1);
    c->r[17] = 1;
    *B(o + 11) = (uint8_t)face; *B(o + 235) = 1; *B(o + 123) = 0; *H(o + 82) = 0;
    call1_moves230(c, o, f_08863114, 0x08914730u);
    call2_moves230(c, o, (uint32_t)(int32_t)S8(o + 194), f_0886CA2C, 0x0891473Cu);
    int32_t s = S8(o + 194);
    uint32_t n = (uint32_t)(s << 1) & 0xFFFF;
    if (S8(o + 373) == 0 && S8(o + 386) == 1) { if ((*H(o + 290) & 1) == 0) n = (n + 1) & 0xFFFF; }
    else if (S16(0x08A5FED4u + (uint32_t)(s + s)) < S16(o + 508)) n = (n + 1) & 0xFFFF;
    if (n == 4) *B(o + 7) = 2;
    call2_moves230(c, o, n, f_08861674, 0x089147C4u);
    leave3_moves230(c, sv);
}



void f_08861674(Cpu *c);
void f_08863114(Cpu *c);
void f_0886CA2C(Cpu *c);

static void call1_moves238(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2_moves238(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void enter3_moves238(Cpu *c, gaddr o, uint32_t sv[3]) {
    sv[0] = c->r[16]; sv[1] = c->r[17]; sv[2] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1]; *W(c->r[29] + 24) = sv[2];
    c->r[16] = o;
}

static void leave3_moves238(Cpu *c, const uint32_t sv[3]) {
    c->r[16] = sv[0]; c->r[17] = sv[1]; c->r[31] = sv[2]; c->r[29] += 0x20;
}

/* (fighter): step strength + 1, facing the opponent, +235 = 1, 0x08863114, the meter by strength; at
   strength 1 with +290 bit 1 x 2.0 and move 0x22, with bit 0 and no choice made x -1.0 and move 0x22;
   otherwise x cleared there and move 2 x strength + 6 (+1 unlocked with no choice made without +290 bit
   0, else beyond the distance from 0x08A8FFAE) of its list. */
SFA_FUNC(08972AAC, special_by_button_nudge) {
    gaddr o = ARG(0); uint32_t sv[3];
    enter3_moves238(c, o, sv);
    *B(o + 7) = (uint8_t)(S8(o + 194) + 1);
    c->r[17] = 1;
    int32_t face = S8(o + 697);
    *B(o + 235) = 1; *B(o + 11) = (uint8_t)face;
    call1_moves238(c, o, f_08863114, 0x08972AE4u);
    call2_moves238(c, o, (uint32_t)(int32_t)S8(o + 194), f_0886CA2C, 0x08972AF0u);
    int32_t s = S8(o + 194);
    uint32_t n = (uint32_t)((s << 1) + 6) & 0xFFFF;
    if (s == 1) {
        uint32_t h = *H(o + 290);
        *W(o + 96) = 0;
        if (h & 3) {
            *W(o + 96) = 0x20000;
            if (h & 2) { call2_moves238(c, o, 0x22, f_08861674, 0x08972B48u); leave3_moves238(c, sv); return; }
            int32_t k = S8(o + 386);
            *W(o + 96) = 0;
            if (k == -1) {
                *W(o + 96) = 0xFFFF0000u;
                call2_moves238(c, o, 0x22, f_08861674, 0x08972B48u); leave3_moves238(c, sv); return;
            }
        }
    }
    if (S8(o + 373) == 0 && S8(o + 386) == 1) {
        if ((*H(o + 290) & 1) == 0) n = (n + 1) & 0xFFFF;
        call2_moves238(c, o, n, f_08861674, 0x08972B98u);
    } else {
        if (S16(0x08A8FFAEu + (uint32_t)(s + s)) < S16(o + 508)) n = (n + 1) & 0xFFFF;
        call2_moves238(c, o, n, f_08861674, 0x08972BD4u);
    }
    leave3_moves238(c, sv);
}


SFA_FUNC(0899F3B4, step_0899F3B4) { run_step(c, *B(ARG(0) + 7), 0x08A9BF34u, 5, 0x0899F3DCu); }

SFA_FUNC(0899F5B8, step_0899F5B8) { run_step(c, *B(ARG(0) + 7), 0x08A9BF40u, 5, 0x0899F5E0u); }

SFA_FUNC(0899F87C, step_0899F87C) { run_step(c, *B(ARG(0) + 7), 0x08A9BF5Cu, 5, 0x0899F8A4u); }

