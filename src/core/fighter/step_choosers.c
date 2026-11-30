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

#define F_REACH        508           /* s16 */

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
