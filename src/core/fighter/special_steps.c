/* Special moves that run through several steps of their own: a start that hands each step to a table
 * by strength, a three-step special, a leap at the opponent, a slide to a stop, a held special that is
 * let go, a mashed special that restarts on presses, and a throw that runs its steps from a table.
 *
 * Calls set only the arguments the PSP code sets; the rest are left as they are.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../guest_mem.h"

void rt_call_indirect(Cpu *c, uint32_t addr);
void f_08861848(Cpu *c);   /* (fighter): its animation ticked */
void f_0886469C(Cpu *c);   /* (fighter): standing again */
void f_088616EC(Cpu *c);   /* (fighter, n): its animation n of the second list */
void f_0886CA2C(Cpu *c);   /* (fighter, n): the meter by n */
void f_0886D468(Cpu *c);   /* (fighter): the gain by distance */
void f_08837098(Cpu *c); void f_088370D8(Cpu *c); void f_0887D144(Cpu *c); void f_0886DB2C(Cpu *c);
void f_089A0194(Cpu *c); void f_089A0308(Cpu *c); void f_089A0454(Cpu *c); void f_089A04A4(Cpu *c);
void f_0886E3CC(Cpu *c);   /* (fighter, a, b): the shake */
void f_088632C4(Cpu *c); void f_0896D594(Cpu *c); void f_0886DC3C(Cpu *c); void f_08861900(Cpu *c);
void f_08877258(Cpu *c); void f_0896D2AC(Cpu *c); void f_0886E17C(Cpu *c);

#define BATTLE_AT      0x092E1228u
#define GAME_AT        0x08E75910u
#define F_STEP         7
#define F_FACING       11
#define F_X            16            /* a word, 16.16; the whole pixels at +18 */
#define F_Y            20            /* a word, 16.16; the whole pixels at +22 */
#define F_FRAME        28            /* the animation's frame */
#define F_AIRBORNE     73
#define F_GAUGE_74     74
#define F_ANIM_ENDED   75            /* s8: below zero, the animation is over */
#define F_FRAME_NO     76            /* s8 */
#define F_CUE          77            /* s8: a frame's cue */
#define F_ANIM         84            /* u16: the animation's number */
#define F_COUNT        0x53          /* s8 */
#define F_OPPONENT     92
#define F_SPEED_X      96
#define F_SPEED_Y      100
#define F_BRAKE_X      104
#define F_BRAKE_Y      108
#define F_HIT_STOPPED  123
#define F_STRENGTH     194
#define F_FIRST        196           /* s8: the special's own step */
#define F_262          262
#define F_CHARACTER    338
#define F_IS_CPU       373
#define F_ANIMS        416           /* a pointer: +4 the animation table */
#define F_543          543
#define F_551          551
#define F_GAUGE_656    656
#define F_DIVE_696     696
#define F_PRESSED_760  760           /* u16 */
#define F_HELD_MARK    0x334         /* +4: held */

static void tick(Cpu *c, gaddr fighter) { ARG(0) = fighter; f_08861848(c); }
static void step_on(gaddr fighter) { *B(fighter + F_STEP) = (uint8_t)(*B(fighter + F_STEP) + 1); }
static void animation(Cpu *c, gaddr fighter, uint32_t n) { ARG(0) = fighter; ARG(1) = n; f_088616EC(c); }
static void meter(Cpu *c, gaddr fighter, uint32_t n) { ARG(0) = fighter; ARG(1) = n; f_0886CA2C(c); }
static void call_on(Cpu *c, gaddr fighter, GuestFunc f) { ARG(0) = fighter; f(c); }

/* The step's handler from `table` (a word by step), given the fighter and the handler. */
static void by_step(Cpu *c, gaddr fighter, gaddr table, uint32_t index) {
    uint32_t handler = *W(table + (index << 2));
    ARG(0) = fighter; ARG(1) = handler; rt_call_indirect(c, handler);
}

#define STEPS_STRENGTH_0 0x08A64478u
#define STEPS_STRENGTH_1 0x08A64480u
#define STEPS_STRENGTH_2 0x08A64494u

/* (fighter): the first time +123 cleared, the gain by distance, 0x088370D8, 0x0887D144 without +540 and
   animation 0x1D + strength; after that the step's handler from its strength's table. */
SFA_FUNC(0891AE64, start_by_strength_tables) {
    gaddr fighter = ARG(0);
    int32_t first = S8(fighter + F_FIRST);
    if (first == 0) {
        *B(fighter + F_FIRST) = 1; *B(fighter + F_HIT_STOPPED) = 0;
        call_on(c, fighter, f_0886D468);
        call_on(c, fighter, f_088370D8);
        if (S8(fighter + 540) == 0) call_on(c, fighter, f_0887D144);
        animation(c, fighter, (uint32_t)(S8(fighter + F_STRENGTH) + 0x1D) & 0xFFFF);
    } else if (first == 1) {
        static const uint32_t tables[3] = { STEPS_STRENGTH_0, STEPS_STRENGTH_1, STEPS_STRENGTH_2 };
        uint32_t strength = (uint32_t)S8(fighter + F_STRENGTH);
        if (strength < 3) by_step(c, fighter, tables[strength], *B(fighter + F_STEP));
    }
}

#define THREE_STEP_74_A  0x08A58448u  /* u8 by strength */
#define THREE_STEP_74_B  0x08A5844Cu

/* (fighter): 0: step 1, +696 / +235 cleared, +262 set, +644 = 3, the meter by 4, animation 0x1D and
   +74 by strength; 1: a cue (cleared) sets +74 again, ticked until the animation ends, then step 2 and
   animation 0x1E + strength; 2: ticked, at the end +262 cleared and standing. */
SFA_FUNC(0890C200, special_three_step) {
    gaddr fighter = ARG(0);
    uint32_t step = *B(fighter + F_STEP);
    if (step == 0) {
        *B(fighter + F_STEP) = 1; *B(fighter + F_DIVE_696) = 0; *B(fighter + 235) = 0;
        *B(fighter + F_262) = 1; *B(fighter + 644) = 3;
        meter(c, fighter, 4);
        animation(c, fighter, 0x1D);
        *B(fighter + F_GAUGE_74) = *B(THREE_STEP_74_A + (uint32_t)S8(fighter + F_STRENGTH));
    } else if (step == 1) {
        if (S8(fighter + F_CUE) != 0) {
            *B(fighter + F_CUE) = 0;
            *B(fighter + F_GAUGE_74) = *B(THREE_STEP_74_B + (uint32_t)S8(fighter + F_STRENGTH));
        }
        if (S8(fighter + F_ANIM_ENDED) >= 0) { tick(c, fighter); return; }
        *B(fighter + F_STEP) = 2;
        animation(c, fighter, (uint32_t)(S8(fighter + F_STRENGTH) + 0x1E) & 0xFFFF);
    } else if (step == 2) {
        if (S8(fighter + F_ANIM_ENDED) >= 0) { tick(c, fighter); return; }
        *B(fighter + F_262) = 0;
        call_on(c, fighter, f_0886469C);
    }
}

#define LEAP_HEIGHTS_AIR    0x08A66A6Cu   /* s16 by the opponent's character */
#define LEAP_HEIGHTS_CROUCH 0x08A66ABCu
#define LEAP_HEIGHTS_STAND  0x08A66B0Cu
#define F_LEAP_HEIGHT       0x3A0         /* s16 */

/* (fighter): +656 / +123 cleared, the next step, +262 set, the meter by 6, 0x08837098; x a 32nd of the
   way to the opponent plus 12.0 either way, a jump (y 8.0, falling -0.5625) raised by a 32nd of the
   height to the opponent plus its character's height (in the air, crouching or standing; 0x90 at
   most), and animation 0xA. */
SFA_FUNC(089212A0, leap_to_opponent) {
    gaddr fighter = ARG(0);
    *B(fighter + F_GAUGE_656) = 0;
    step_on(fighter);
    *B(fighter + F_HIT_STOPPED) = 0; *B(fighter + F_262) = 1;
    meter(c, fighter, 6);
    call_on(c, fighter, f_08837098);
    gaddr other = *W(fighter + F_OPPONENT);
    int32_t dx = (int32_t)(*W(other + F_X) - *W(fighter + F_X));
    *W(fighter + F_SPEED_X) = (uint32_t)((dx >= 0 ? dx + 0xC0000 : dx - 0xC0000) >> 5);
    *W(fighter + F_BRAKE_X) = 0; *W(fighter + F_SPEED_Y) = 0x80000; *W(fighter + F_BRAKE_Y) = 0xFFFF7000u;
    gaddr heights = S8(other + F_AIRBORNE) != 0 ? LEAP_HEIGHTS_AIR
                  : S8(other + F_DIVE_696) != 0 ? LEAP_HEIGHTS_CROUCH : LEAP_HEIGHTS_STAND;
    *H(fighter + F_LEAP_HEIGHT) = (uint16_t)S16(heights + (uint32_t)(S8(other + F_CHARACTER) * 2));
    uint32_t gap = *W(other + F_Y) - *W(fighter + F_Y);
    gap = (gap & 0xFFFF) | ((uint32_t)(uint16_t)((gap >> 16) + (uint32_t)S16(fighter + F_LEAP_HEIGHT)) << 16);
    if (gap > 0x900000u) gap = 0x900000u;
    *W(fighter + F_SPEED_Y) = *W(fighter + F_SPEED_Y) + (uint32_t)((int32_t)gap >> 5);
    animation(c, fighter, 0xA);
}

#define SLIDE_BRAKES   0x08A98868u   /* by strength */

/* (fighter): the first time crouching (+696 / +235 set), no y speed, the slowing by strength and the
   meter by 3; then it slides toward its facing as it slows, stopping (+74 set) once it would turn
   round, ticked unless a cue; then 0x0886DB2C and ticked until the animation ends, when the
   opponent's +543 = 5 and standing. */
SFA_FUNC(08995DC0, slide_to_stop) {
    gaddr fighter = ARG(0), other = *W(fighter + F_OPPONENT);
    int32_t first = S8(fighter + F_FIRST);
    if (first == 0) {
        *B(fighter + F_FIRST) = 1; *B(fighter + F_DIVE_696) = 1; *B(fighter + 235) = 1;
        *W(fighter + F_SPEED_Y) = 0;
        *W(fighter + F_BRAKE_X) = *W(SLIDE_BRAKES + ((uint32_t)S8(fighter + F_STRENGTH) << 2));
        *W(fighter + F_BRAKE_Y) = 0;
        meter(c, fighter, 3);
    } else if (first == 1) {
        uint32_t speed = *W(fighter + F_SPEED_X);
        *W(fighter + F_X) = *B(fighter + F_FACING) != 0 ? *W(fighter + F_X) + speed : *W(fighter + F_X) - speed;
        int32_t next = (int32_t)(speed + *W(fighter + F_BRAKE_X));
        *W(fighter + F_SPEED_X) = (uint32_t)next;
        if (next < 0) {
            *W(fighter + F_SPEED_X) = 0; *W(fighter + F_BRAKE_X) = 0;
            *B(fighter + F_FIRST) = 2; *B(fighter + F_GAUGE_74) = 1;
            tick(c, fighter);
        } else if (S8(fighter + F_CUE) == 0) tick(c, fighter);
    } else if (first == 2) {
        if (S8(fighter + F_ANIM_ENDED) < 0) { *B(other + F_543) = 5; call_on(c, fighter, f_0886469C); }
        else { call_on(c, fighter, f_0886DB2C); tick(c, fighter); }
    }
}

/* (fighter): a held special. With a cue 0x089A0194, without one 0x089A0308. A negative cue lets go:
   0x089A0308 once the animation ends, 0x089A0194 while it isn't held; held, the next step, the meter
   by strength + 7, 0x08837098, no longer held, +904 .. +911 copied to +888 .. +895 (+895 then set),
   0x089A0454, 0x089A04A4 and animation 0x12 + strength. */
SFA_FUNC(089A0068, held_release_12) {
    gaddr fighter = ARG(0);
    int32_t cue = S8(fighter + F_CUE);
    if (cue > 0) { call_on(c, fighter, f_089A0194); return; }
    if (cue == 0) { call_on(c, fighter, f_089A0308); return; }
    if (S8(fighter + F_ANIM_ENDED) < 0) { call_on(c, fighter, f_089A0308); return; }
    if (S8(fighter + F_HELD_MARK + 4) == 0) { call_on(c, fighter, f_089A0194); return; }
    step_on(fighter);
    meter(c, fighter, (uint32_t)(S8(fighter + F_STRENGTH) + 7));
    call_on(c, fighter, f_08837098);
    *B(fighter + F_HELD_MARK + 4) = 0;
    for (int i = 0; i < 8; i++) *B(fighter + 0x378 + i) = *B(fighter + 0x388 + i);
    *B(fighter + 895) = 1;
    call_on(c, fighter, f_089A0454);
    call_on(c, fighter, f_089A04A4);
    animation(c, fighter, (uint32_t)(S8(fighter + F_STRENGTH) + 0x12) & 0xFFFF);
}

#define MASH_LEVELS    0x08A8DE64u   /* u16 by strength: the count a press must beat */
#define MASH_CPU_COUNT 0x08A8DE54u   /* u8 by +193 */
#define MASH_CPU_ENDS  0x08A8DAD0u

/* Again: 0x0886DC3C, 0x08837098, +551 = -1 and ticked. */
static void mash_again(Cpu *c, gaddr fighter) {
    call_on(c, fighter, f_0886DC3C);
    call_on(c, fighter, f_08837098);
    *B(fighter + F_551) = 0xFF;
    tick(c, fighter);
}

/* (fighter): a shake (7, 4); it ends (0x0896D594) while the fight halts (BATTLE + 13 / + 14, GAME +
   38) or 0x088632C4 says so. A person's punch (light / middle / heavy) with the count above its
   strength's level sets the count to 15 and goes again: at the same strength as above, at another the
   animation for it (0xF + strength) from its frame (+76); without a press the count runs down and ends
   it at 0, else again. The computer ticks until the animation ends, then 0x0886DC3C, 0x08837098, +551
   = -1 if clear, and with +193 ends once the count is 0, else when 0x08877258 says so; else ticked. */
SFA_FUNC(0896D2AC, mashed_special) {
    gaddr fighter = ARG(0);
    ARG(1) = 7; ARG(2) = 4; f_0886E3CC(c);
    int halted = (int8_t)(S8(BATTLE_AT + 13) | S8(BATTLE_AT + 14) | S8(GAME_AT + 38)) != 0;
    if (!halted) { call_on(c, fighter, f_088632C4); halted = c->r[2] != 0; }
    if (halted) { call_on(c, fighter, f_0896D594); return; }
    if (S8(fighter + F_IS_CPU) == 0) {
        uint32_t pressed = *H(fighter + F_PRESSED_760);
        if (pressed & 0x70) {
            int32_t level = (pressed & 0x10) ? 0 : (pressed & 0x20) ? 1 : 2;
            int32_t beat = *H(MASH_LEVELS + (uint32_t)(level * 2));
            if (beat < (int32_t)((uint32_t)S8(fighter + F_COUNT) & 0xFFFF)) {
                *B(fighter + F_COUNT) = 0xF;
                if (S8(fighter + F_STRENGTH) == level) { mash_again(c, fighter); return; }
                *B(fighter + F_STRENGTH) = (uint8_t)level;
                *H(fighter + F_ANIM) = (uint16_t)(level + 0xF);
                gaddr anims = *W(*W(fighter + F_ANIMS) + 4);
                *W(fighter + F_FRAME) = *W(anims + ((uint32_t)*H(fighter + F_ANIM) << 2)) + (uint32_t)(S8(fighter + F_FRAME_NO) * 10);
                call_on(c, fighter, f_08861900);
                return;
            }
        }
        int8_t left = (int8_t)(S8(fighter + F_COUNT) - 1);
        *B(fighter + F_COUNT) = (uint8_t)left;
        if (left == 0) call_on(c, fighter, f_0896D594);
        else mash_again(c, fighter);
        return;
    }
    if (S8(fighter + F_ANIM_ENDED) == 0) { tick(c, fighter); return; }
    call_on(c, fighter, f_0886DC3C);
    call_on(c, fighter, f_08837098);
    if (S8(fighter + F_551) == 0) *B(fighter + F_551) = 0xFF;
    int ends;
    if (S8(fighter + 193) != 0) ends = S8(fighter + F_COUNT) == 0;
    else { ARG(0) = fighter; ARG(1) = MASH_CPU_ENDS; f_08877258(c); ends = c->r[2] != 0; }
    if (ends) call_on(c, fighter, f_0896D594);
    else tick(c, fighter);
}

/* (fighter): on a cue the next step, the count 15 (the computer's by +193), +656 = 0x1D and the mashed
   special; else ticked. */
SFA_FUNC(0896D22C, mashed_start) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) == 0) { f_08861848(c); return; }
    step_on(fighter);
    *B(fighter + F_COUNT) = 0xF;
    *B(fighter + F_GAUGE_656) = 0x1D;
    if (S8(fighter + F_IS_CPU) != 0) *B(fighter + F_COUNT) = *B(MASH_CPU_COUNT + (uint32_t)S8(fighter + 193));
    f_0896D2AC(c);
}

#define THROW_STEPS    0x08A708B8u   /* a handler by +196 */

/* (fighter): the throw's step from its table by +196, then the opponent kept posed (0x0886E17C). */
SFA_FUNC(08937248, throw_step_pose) {
    gaddr fighter = ARG(0);
    by_step(c, fighter, THROW_STEPS, (uint32_t)S8(fighter + F_FIRST));
    call_on(c, fighter, f_0886E17C);
}

/* ---- a mashed hold, a hop kept up by mashing, a held charge --------------------------------------- */

void f_0894CBCC(Cpu *c); void f_0894CAF4(Cpu *c); void f_0887C408(Cpu *c); void f_0894A35C(Cpu *c);
void f_089A3ED8(Cpu *c); void f_089A3F24(Cpu *c);

#define F_TIMER        82            /* s16 */
#define F_HOLD_592     592
#define F_FLAG_76      76
#define F_SIDE         337
#define F_MASHES       199           /* s8: mashes so far */
#define F_MASHES_TO_GO 198           /* s8: the last mash */
#define F_FRAMES_820   820           /* a word: frames counted */
#define F_STICK_290    290           /* u16 */
#define F_REACH_508    508           /* s16 */
#define MASH_HOLD_ENDS 0x08A78D70u   /* the computer's pattern for letting go */
#define MASH_HOP_BUTTONS 0x08A790D8u /* u16 by strength */
#define MASH_HOP_CPU   0x08A78DF0u   /* the computer's pattern for a mash */

static int fight_halts(void) { return (S8(BATTLE_AT + 13) | S8(BATTLE_AT + 14) | S8(GAME_AT + 38)) != 0; }

/* The hold kept: the opponent let go of what it was in (+592 to +270), and on the +76 cue with +74 at 1
   the hold starts over (0x0886DC3C, 0x08837098, +551 = -1 if clear). */
static void hold_kept(Cpu *c, gaddr fighter, gaddr other) {
    if (S8(other + F_HOLD_592) != 0) { *B(other + 270) = 1; *B(other + F_HOLD_592) = 0; }
    if (S8(fighter + F_FLAG_76) != 0 && S8(fighter + F_GAUGE_74) == 1) {
        *B(fighter + F_FLAG_76) = 0;
        call_on(c, fighter, f_0886DC3C);
        call_on(c, fighter, f_08837098);
        if (S8(fighter + F_551) == 0) *B(fighter + F_551) = 0xFF;
    }
}
/* Let go: the next step, +262 cleared and animation 0x11 + 2 x strength. */
static void hold_let_go(Cpu *c, gaddr fighter) {
    step_on(fighter);
    *B(fighter + F_262) = 0;
    animation(c, fighter, (uint32_t)((S8(fighter + F_STRENGTH) << 1) + 0x11) & 0xFFFF);
}
/* The wait runs down: let go at its end, else ticked. */
static void hold_wait(Cpu *c, gaddr fighter) {
    int16_t left = (int16_t)(S16(fighter + F_TIMER) - 1);
    *H(fighter + F_TIMER) = (uint16_t)left;
    if (left == 0) hold_let_go(c, fighter); else tick(c, fighter);
}

/* (fighter): a mashed hold. Step 0: step 1, +262 set, the meter by strength + 3, 0x08837098, +551
   cleared and animation 0x10 + 2 x strength. Step 1 waits for a cue, then step 2 with a wait of 15 (the
   computer's its +193). Step 2 lets go while the fight halts or 0x088632C4 says so; else the hold is
   kept, and a person's punch with the wait under 3 x its strength counts down (letting go at 0), else
   the wait is 15 again and a new strength starts its animation from the same frame; without a punch
   the wait runs down. The computer with +193 waits, else lets go when 0x08877258 says so. Every
   step-2 frame ends with a shake (8, 4). Step 3: once the animation ends the opponent's +543 = 5 and
   0x0894CBCC, else 0x0886DB2C and ticked. */
SFA_FUNC(0894D6E8, mashed_hold) {
    gaddr fighter = ARG(0), other = *W(fighter + F_OPPONENT);
    uint32_t step = *B(fighter + F_STEP);
    if (step == 0) {
        *B(fighter + F_STEP) = 1; *B(fighter + F_262) = 1;
        meter(c, fighter, (uint32_t)(S8(fighter + F_STRENGTH) + 3));
        call_on(c, fighter, f_08837098);
        *B(fighter + F_551) = 0;
        animation(c, fighter, (uint32_t)((S8(fighter + F_STRENGTH) << 1) + 0x10) & 0xFFFF);
        return;
    }
    if (step == 3) {
        if (S8(fighter + F_ANIM_ENDED) < 0) { *B(other + F_543) = 5; call_on(c, fighter, f_0894CBCC); }
        else { call_on(c, fighter, f_0886DB2C); tick(c, fighter); }
        return;
    }
    if (step == 1) {
        if (S8(fighter + F_CUE) == 0) { tick(c, fighter); return; }
        *B(fighter + F_STEP) = 2; *H(fighter + F_TIMER) = 0xF;
        if (S8(fighter + F_IS_CPU) != 0) *H(fighter + F_TIMER) = (uint16_t)S8(fighter + 193);
    } else if (step != 2) return;
    int cpu = S8(fighter + F_IS_CPU) != 0;
    int let_go = fight_halts();
    if (!let_go) { call_on(c, fighter, f_088632C4); let_go = c->r[2] != 0; }
    if (let_go) hold_let_go(c, fighter);
    else {
        hold_kept(c, fighter, other);
        if (cpu) {
            if (S8(fighter + 193) != 0) hold_wait(c, fighter);
            else {
                ARG(0) = fighter; ARG(1) = MASH_HOLD_ENDS; f_08877258(c);
                if (c->r[2] != 0) hold_let_go(c, fighter); else tick(c, fighter);
            }
        } else {
            uint32_t pressed = *H(fighter + F_PRESSED_760);
            int32_t wait = S16(fighter + F_TIMER);
            if ((pressed & 0x70) == 0) hold_wait(c, fighter);
            else {
                int32_t level = (pressed & 0x10) ? 0 : (pressed & 0x20) ? 1 : 2;
                if (wait < level * 3) {
                    *H(fighter + F_TIMER) = (uint16_t)(wait - 1);
                    if ((int16_t)(wait - 1) == 0) hold_let_go(c, fighter);
                } else {
                    *H(fighter + F_TIMER) = 0xF;
                    if (S8(fighter + F_STRENGTH) == level) tick(c, fighter);
                    else {
                        *B(fighter + F_STRENGTH) = (uint8_t)level;
                        int32_t frame = S8(fighter + F_CUE);
                        animation(c, fighter, (uint32_t)((level << 1) + 0x10) & 0xFFFF);
                        *W(fighter + F_FRAME) = *W(fighter + F_FRAME) + (uint32_t)(frame * 10);
                        call_on(c, fighter, f_08861900);
                    }
                }
            }
        }
    }
    ARG(0) = fighter; ARG(1) = 8; ARG(2) = 4; f_0886E3CC(c);
}

/* (fighter): 0x0894CAF4; with the wait out step 5, falling -0.375, animation 0x2E. Else it runs down
   (frames counted at +820), and a pending hit-stop with the strength's button held (the computer: late
   in the wait just below the opponent, by its pattern) is a mash: the wait shortened by the frames
   counted, voice 0x208, the count and hit-stop cleared, x 0.75, y 1.56, and on the last mash the next
   step slowing 0.125, falling -0.3125; then 0x0894A35C. Otherwise ticked. */
SFA_FUNC(0894A0B0, move_mash_hop) {
    gaddr fighter = ARG(0), other = *W(fighter + F_OPPONENT);
    call_on(c, fighter, f_0894CAF4);
    int32_t wait = S16(fighter + F_TIMER);
    if (wait == 0) {
        *B(fighter + F_STEP) = 5; *W(fighter + F_BRAKE_Y) = 0xFFFFA000u;
        animation(c, fighter, 0x2E);
        return;
    }
    *H(fighter + F_TIMER) = (uint16_t)(wait - 1);
    *W(fighter + F_FRAMES_820) = *W(fighter + F_FRAMES_820) + 1;
    int mash = 0;
    if (S8(fighter + F_HIT_STOPPED) != 0) {
        if (S8(fighter + F_IS_CPU) == 0)
            mash = (*H(fighter + F_PRESSED_760) & *H(MASH_HOP_BUTTONS + (uint32_t)(S8(fighter + F_STRENGTH) * 2))) != 0;
        else if (S16(fighter + F_TIMER) < 6 && S16(other + F_Y + 2) - S16(fighter + F_Y + 2) < 16) {
            ARG(0) = fighter; ARG(1) = MASH_HOP_CPU; f_08877258(c);
            mash = c->r[2] != 0;
        }
    }
    if (!mash) { tick(c, fighter); return; }
    uint32_t counted = *W(fighter + F_FRAMES_820);
    *B(fighter + F_MASHES) = (uint8_t)(S8(fighter + F_MASHES) + 1);
    *H(fighter + F_TIMER) = (uint16_t)(counted != 0 ? counted - 1 : counted);
    ARG(0) = fighter; ARG(1) = (uint32_t)(int32_t)S8(fighter + F_SIDE); ARG(2) = 0x208; f_0887C408(c);
    *W(fighter + F_FRAMES_820) = 0;
    *B(fighter + F_HIT_STOPPED) = 0;
    if (S8(fighter + F_MASHES_TO_GO) == S8(fighter + F_MASHES)) {
        step_on(fighter);
        *W(fighter + F_BRAKE_X) = 0xFFFFE000u; *W(fighter + F_BRAKE_Y) = 0xFFFFB000u;
    }
    *W(fighter + F_SPEED_X) = 0xC000; *W(fighter + F_SPEED_Y) = 0x19000;
    call_on(c, fighter, f_0894A35C);
}

/* The held charge ends: the next step and animation 0x15 + 4 x its charges (+96). */
static void charge_end(Cpu *c, gaddr fighter) {
    step_on(fighter);
    animation(c, fighter, (uint32_t)((*W(fighter + F_SPEED_X) << 2) + 0x15) & 0xFFFF);
}

/* (fighter): a held charge. It ends at once while a side is held. Else the wait runs down (a person's
   punch while it lasts takes one off +78 and restarts it at 9); ticked on the +76 cue. As +820 runs
   out: with +78 left and the wait left +820 = 3 more, with no wait it ends; with +78 run out the
   charges left (+100) count down: another charge (a wait of 9, +820 = 7, +78 = 4, 0x089A3F24, +96 up,
   the meter by 2, 0x089A3ED8), or it ends. Ticked unless BATTLE + 52. */
SFA_FUNC(089A3F8C, held_charge) {
    gaddr fighter = ARG(0);
    if ((S8(BATTLE_AT + 14) | S8(BATTLE_AT + 13)) != 0) { charge_end(c, fighter); return; }
    int16_t wait = (int16_t)(S16(fighter + F_TIMER) - 1);
    *H(fighter + F_TIMER) = (uint16_t)wait;
    if (S8(fighter + F_IS_CPU) == 0 && wait >= 0 && (*H(fighter + F_PRESSED_760) & 0x70)) {
        *B(fighter + 78) = (uint8_t)(S8(fighter + 78) - 1);
        *H(fighter + F_TIMER) = 9;
    }
    if (S8(fighter + F_FLAG_76) != 0) { tick(c, fighter); return; }
    int32_t left = (int32_t)*W(fighter + F_FRAMES_820) - 1;
    *W(fighter + F_FRAMES_820) = (uint32_t)left;
    if (left < 0) {
        if (S8(fighter + 78) >= 0) {
            if (S16(fighter + F_TIMER) < 0) { charge_end(c, fighter); return; }
            *W(fighter + F_FRAMES_820) = *W(fighter + F_FRAMES_820) + 4;
        } else {
            int32_t charges = (int32_t)*W(fighter + F_SPEED_Y) - 1;
            *W(fighter + F_SPEED_Y) = (uint32_t)charges;
            if (charges < 0) { charge_end(c, fighter); return; }
            *H(fighter + F_TIMER) = 9; *W(fighter + F_FRAMES_820) = 7; *B(fighter + 78) = 4;
            call_on(c, fighter, f_089A3F24);
            *W(fighter + F_SPEED_X) = *W(fighter + F_SPEED_X) + 1;
            meter(c, fighter, 2);
            call_on(c, fighter, f_089A3ED8);
            return;
        }
    }
    if (S8(BATTLE_AT + 52) == 0) tick(c, fighter);
}

/* ---- a held move's person side ------------------------------------------------------------------ */

void f_089028AC(Cpu *c); void f_0886175C(Cpu *c);

#define HELD_KICK_WAITS 0x08A512CCu  /* s16 by kick: the time that must be left */
#define HELD_KICK_SHAKE 0x08A512C8u  /* u8 by kick */

/* It goes on: the next step, +262 cleared, animation 0xA + 2 x strength. */
static void held_goes_on(Cpu *c, gaddr fighter) {
    step_on(fighter);
    *B(fighter + F_262) = 0;
    animation(c, fighter, (uint32_t)((S8(fighter + F_STRENGTH) << 1) + 0xA) & 0xFFFF);
}

/* (fighter): a held move, a person's side (the computer's is 0x089028AC). While the fight halts, or
   when 0x088632C4 says so, it goes on. Else the hold kept; a kick with more time left than that kick
   needs puts the time back to 15 with a shake: the same strength ticks, another changes to it in
   animation 9 + 2 x strength from the same frame. Otherwise the time runs down, ticked until it is
   out, then it goes on. */
SFA_FUNC(08902698, held_move_player) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_IS_CPU) != 0) { f_089028AC(c); return; }
    int go = fight_halts();
    if (!go) { call_on(c, fighter, f_088632C4); go = c->r[2] != 0; }
    if (go) { held_goes_on(c, fighter); return; }
    hold_kept(c, fighter, *W(fighter + F_OPPONENT));
    uint32_t kicks = *H(fighter + F_PRESSED_760) & 0x380;
    int32_t left = S16(fighter + F_TIMER);
    if (kicks != 0) {
        uint32_t which = (kicks & 0x80) ? 0 : (kicks & 0x100) ? 1 : 2;
        if (S16(HELD_KICK_WAITS + which * 2) < left) {
            *H(fighter + F_TIMER) = 0xF;
            ARG(0) = fighter; ARG(1) = *B(HELD_KICK_SHAKE + which); ARG(2) = 8; f_0886E3CC(c);
            if (which == (uint32_t)(int32_t)S8(fighter + F_STRENGTH)) { tick(c, fighter); return; }
            *B(fighter + F_STRENGTH) = (uint8_t)which;
            uint32_t frame = (uint32_t)S8(fighter + F_CUE) & 0xFF;
            animation(c, fighter, (uint32_t)((S8(fighter + F_STRENGTH) << 1) + 9) & 0xFFFF);
            *W(fighter + F_FRAME) = *W(fighter + F_FRAME) + frame * 10;
            call_on(c, fighter, f_0886175C);
            return;
        }
    }
    left -= 1;
    *H(fighter + F_TIMER) = (uint16_t)left;
    if ((int16_t)left != 0) tick(c, fighter);
    else held_goes_on(c, fighter);
}


void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);

/* (fighter): the byte at +step becomes 1 and +11 takes +697, then f on (fighter, 0) (0x20 frame). */
static void step_1_then(Cpu *c, uint32_t step, GuestFn f, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = 1;
    c->r[6] = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + step) = 1;
    *B(ARG(0) + 11) = (uint8_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0;
    c->r[31] = back; f(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(0894EB30, step_6_is_1_then_6163c_d) { step_1_then(c, 6, f_0886163C, 0x0894EB50u); }

/* The end of a routine with the object in s0 (0x20 frame): its +7 one up, then 0x088616EC on (it,
   4 * its +96 + 0x15, as a half-word). */
SFA_FUNC(089A3FD0, tail_step_up_616ec_by_96) {
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = *W(c->r[16] + 96) << 2;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(1) = (c->r[5] + 0x15) & 0xFFFF;
    ARG(0) = c->r[16];
    f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08861848(Cpu *c);
void f_08864740(Cpu *c);
void f_0886A530(Cpu *c);

/* (fighter): its +6 becomes 2 unless the round state's (0x092E1228) +36 or +28 is set; then
   0x08861848 (0x20 frame). */
SFA_FUNC(0894EB5C, step_6_is_2_unless_round_d) {
    c->r[29] -= 0x20;
    ARG(1) = 0x092E1228u;
    ARG(2) = (uint32_t)S8(0x092E1228u + 36);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) == 0) {
        ARG(1) = (uint32_t)S8(0x092E1228u + 28);
        int set = ARG(1) != 0;
        ARG(1) = 2;
        if (!set) *B(ARG(0) + 6) = 2;
    }
    f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): landed (+75 below zero), 0x08864740; otherwise 0x0886A530 and 0x08861848 (0x20 frame,
   s0). */
SFA_FUNC(0894F108, landed_4740_or_a530_go_b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) { f_08864740(c); }
    else {
        f_0886A530(c);
        ARG(0) = c->r[16]; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08861848(Cpu *c);
void f_0894CAF4(Cpu *c);

static void frame_s0_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): when 0x0894CAF4 says so, +7 one up and its +108 = -0x7000; then 0x08861848 (0x20 frame). */
SFA_FUNC(0894A240, if_caf4_up_drop) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0894CAF4(c);
    if (c->r[2] != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 0xFFFF9000u;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 108) = 0xFFFF9000u;
    }
    ARG(0) = c->r[16];
    f_08861848(c);
    frame_s0_out(c);
}



void f_088616EC(Cpu *c);
void f_0886E3CC(Cpu *c);

/* The end of a routine with the fighter in s0 (s0..s2 kept, 0x20 frame): +7 one up, +262 cleared,
 * 0x088616EC (s0, 0x11 + twice +194), then 0x0886E3CC (s0, 8, 4). */
SFA_FUNC(0894DA48, tail_16ec_11_e3cc) {
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] << 1;
    c->r[5] = ARG(0) + 0x11;
    *B(c->r[16] + 262) = 0;
    c->r[5] &= 0xFFFF;
    ARG(0) = c->r[16]; f_088616EC(c);
    ARG(0) = c->r[16]; c->r[5] = 8; c->r[6] = 4; f_0886E3CC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}


void f_088370D8(Cpu *c);
void f_088616EC(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886D468(Cpu *c);
void f_0887D144(Cpu *c);

static void frame_out(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails446(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +197 = -1; unless its partner (+600) is at steps 1, 0, 7, +573 cleared; then +579 cleared
 * and 0x0886469C (0x20 frame). */
SFA_FUNC(089966D4, unless_partner_1_0_7_469c) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 600);
    ARG(2) = 0xFFFFFFFFu;
    *B(ARG(0) + 197) = 0xFF;
    ARG(2) = *B(ARG(1) + 4);
    ARG(3) = 1;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) == ARG(3)) {
        ARG(2) = *B(ARG(1) + 5);
        if (ARG(2) == 0) {
            ARG(1) = *B(ARG(1) + 6);
            ARG(2) = 7;
            if (ARG(1) == ARG(2)) { frame_out(c); return; }
        }
    }
    *B(ARG(0) + 573) = 0;
    *B(ARG(0) + 579) = 0;
    f_0886469C(c);
    frame_out(c);
}

/* (fighter): +7 one up, +696 cleared, +543 = 2, 0x0887D144, 0x0886D468, 0x088370D8, then 0x088616EC
 * (fighter, 0x21 + +194) (0x20 frame). */
SFA_FUNC(08995FD0, up_543_2_four_calls_21) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[5] = 2;
    *B(c->r[16] + 696) = 0;
    *B(c->r[16] + 543) = 2;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0887D144(c);
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x21) & 0xFFFF;
    f_088616EC(c);
    frame_s0_out_tails446(c);
}



void f_08861848(Cpu *c);

static void frame_out_tails451(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter): unless its +77 is set, +7 one up, in the air (+73 = 1), +82 = 5, +123 cleared, +104 = 0
 * and +96 the word for its +194 at 0x08A988D0; then 0x08861848 (0x20 frame). */
SFA_FUNC(08996260, unless_77_hop_by_194) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 7);
        ARG(2) = 1;
        ARG(1) += 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        ARG(3) = (uint32_t)S8(ARG(0) + 194);
        ARG(1) = 5;
        *B(ARG(0) + 73) = 1;
        *H(ARG(0) + 82) = 5;
        ARG(2) = 0x08A988D0u;
        ARG(1) = ARG(3) << 2;
        *B(ARG(0) + 123) = 0;
        ARG(1) = *W(ARG(1) + ARG(2));
        *W(ARG(0) + 104) = 0;
        *W(ARG(0) + 96) = ARG(1);
    }
    f_08861848(c);
    frame_out_tails451(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886BF84(Cpu *c);
void f_0886DBE8(Cpu *c);
void f_08999370(Cpu *c);

static void frame_s0_out_tails452(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): v0 = whether 0x0886BF84 says so; when it does, steps 1, 0, 7, 0, +236 cleared, +235 = 1,
 * facing (+11) from +697 and 0x0886DBE8 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0894F5D4, if_bf84_steps_1_0_7_0_dbe8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 0; f_0886BF84(c);
    int yes = c->r[2] != 0;
    ARG(0) = 1;
    if (yes) {
        *B(c->r[16] + 4) = 1;
        ARG(0) = 7;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 7;
        *B(c->r[16] + 7) = 0;
        *B(c->r[16] + 236) = 0;
        ARG(0) = 1;
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 235) = 1;
        c->r[17] = 1;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        ARG(0) = c->r[16]; f_0886DBE8(c);
    }
    c->r[2] = c->r[17];
    tail_s0_s1(c);
}

/* (fighter): 0x08999370; +73 cleared when it and +77 are set; then once +96 is below zero, +7 one up and
 * 0x088616EC (fighter, 0x25 + +194); else 0x08861848 (0x20 frame). */
SFA_FUNC(089961E8, f9370_back_16ec_25) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08999370(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 73);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) *B(c->r[16] + 73) = 0;
    }
    ARG(0) = *W(c->r[16] + 96);
    if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails452(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[5] = (c->r[5] + 0x25) & 0xFFFF;
    ARG(0) = c->r[16]; f_088616EC(c);
    frame_s0_out_tails452(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0887FD2C(Cpu *c);
void f_08999370(Cpu *c);

static void frame_s0_out_tails454(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +543 = 2; when bit 7 of its +77 is set, +7 one up, +237 = 1 when +81 is set (else -1)
 * and 0x0887FD2C (fighter, -6, 0x16); then 0x08861848 (0x20 frame). */
SFA_FUNC(08996034, by_77_neg_fd2c_16) {
    c->r[29] -= 0x20;
    c->r[5] = 2;
    c->r[6] = (uint32_t)S8(ARG(0) + 77);
    *B(ARG(0) + 543) = 2;
    c->r[5] = c->r[6] & 0x80;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0xFFFFFFFAu;
        c->r[6] = 0x16; f_0887FD2C(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails454(c);
}

/* (fighter): 0x08861848 unless its +77 is set; then 0x08999370, and once y (+22) is not past its floor
 * (+132), +7 one up, it lands (y +20 the floor, +73 cleared) and 0x088616EC (fighter, 0x4A + +194)
 * (0x20 frame). */
SFA_FUNC(08996420, f9370_land_16ec_4a) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; f_08861848(c); }
    ARG(0) = c->r[16]; f_08999370(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 7);
        c->r[6] = (uint32_t)S8(c->r[16] + 194);
        c->r[5] += 1;
        ARG(0) <<= 16;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *W(c->r[16] + 20) = ARG(0);
        c->r[5] = c->r[6] + 0x4A;
        *B(c->r[16] + 73) = 0;
        c->r[5] &= 0xFFFF;
        ARG(0) = c->r[16]; f_088616EC(c);
    }
    frame_s0_out_tails454(c);
}



void f_0886BF84(Cpu *c);
void f_0886DB94(Cpu *c);
void f_0886DBE8(Cpu *c);

static void tail_s0_s1_tails456(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): v0 = 1 when bit 7 of its +386 is clear and 0x0886BF84 says so; then steps 1, 0, 7, 0,
 * +236 and +235 = 1, facing (+11) from +697, +123 cleared and 0x0886DBE8 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0894F644, unless_386_if_bf84_steps_dbe8) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; f_0886BF84(c);
        int yes = c->r[2] != 0;
        ARG(0) = 1;
        if (yes) {
            *B(c->r[16] + 4) = 1;
            ARG(0) = 7;
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = 7;
            *B(c->r[16] + 7) = 0;
            ARG(0) = 1;
            c->r[5] = (uint32_t)S8(c->r[16] + 697);
            *B(c->r[16] + 236) = 1;
            *B(c->r[16] + 235) = 1;
            *B(c->r[16] + 11) = (uint8_t)c->r[5];
            c->r[17] = 1;
            *B(c->r[16] + 123) = 0;
            ARG(0) = c->r[16]; f_0886DBE8(c);
        }
    }
    c->r[2] = c->r[17];
    tail_s0_s1_tails456(c);
}

/* (fighter): v0 = 1 when bit 7 of its +386 is set and 0x0886BF84 says so; then steps 1, 0, 7, 0, +236
 * = 3, +235 = 1, facing (+11) from +697 and 0x0886DB94 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0894F78C, if_386_if_bf84_steps_db94) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = c->r[16]; f_0886BF84(c);
        int yes = c->r[2] != 0;
        ARG(0) = 1;
        if (yes) {
            *B(c->r[16] + 4) = 1;
            ARG(0) = 7;
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = 7;
            ARG(0) = 3;
            *B(c->r[16] + 7) = 0;
            *B(c->r[16] + 236) = 3;
            c->r[5] = 1;
            ARG(0) = (uint32_t)S8(c->r[16] + 697);
            *B(c->r[16] + 235) = 1;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
            c->r[17] = 1;
            ARG(0) = c->r[16]; f_0886DB94(c);
        }
    }
    c->r[2] = c->r[17];
    tail_s0_s1_tails456(c);
}


void f_0886C6EC(Cpu *c);
void f_0886D2EC(Cpu *c);
void f_0886D3E0(Cpu *c);

static void tail_s0_s1_tails457(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): v0 = 1 when its +386 is not above zero and 0x0886C6EC says so; then steps 1, 0, 8, 0,
 * +236 = 6, +235 = 1, facing (+11) from +697 and 0x0886D3E0 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0894F978, unless_386_pos_if_c6ec_steps_d3e0) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] <= 0) {
        ARG(0) = c->r[16]; f_0886C6EC(c);
        int yes = c->r[2] != 0;
        ARG(0) = 1;
        if (yes) {
            *B(c->r[16] + 4) = 1;
            ARG(0) = 8;
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = 8;
            ARG(0) = 6;
            *B(c->r[16] + 7) = 0;
            *B(c->r[16] + 236) = 6;
            c->r[5] = 1;
            ARG(0) = (uint32_t)S8(c->r[16] + 697);
            *B(c->r[16] + 235) = 1;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
            c->r[17] = 1;
            ARG(0) = c->r[16]; f_0886D3E0(c);
        }
    }
    c->r[2] = c->r[17];
    tail_s0_s1_tails457(c);
}

/* (fighter): v0 = 1 when its +386 is clear and 0x0886C6EC says so; then steps 1, 0, 8, 0, +236 = 8,
 * +235 = 1, facing (+11) from +697 and 0x0886D2EC (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0894FA84, unless_386_if_c6ec_steps_d2ec) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; f_0886C6EC(c);
        int yes = c->r[2] != 0;
        ARG(0) = 1;
        if (yes) {
            *B(c->r[16] + 4) = 1;
            ARG(0) = 8;
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = 8;
            ARG(0) = 8;
            *B(c->r[16] + 7) = 0;
            *B(c->r[16] + 236) = 8;
            c->r[5] = 1;
            ARG(0) = (uint32_t)S8(c->r[16] + 697);
            *B(c->r[16] + 235) = 1;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
            c->r[17] = 1;
            ARG(0) = c->r[16]; f_0886D2EC(c);
        }
    }
    c->r[2] = c->r[17];
    tail_s0_s1_tails457(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08999370(Cpu *c);

static void frame_s0_out_tails458(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08999370; when it says so and y (+22) is not past its floor (+132), +7 one up, it lands
 * (y +20 the floor), its speeds set (+96 0x30000, +104 -0x7800, +100 and +108 0) and 0x088616EC
 * (fighter, 0x24); else 0x08861848 (0x20 frame). */
SFA_FUNC(08996164, f9370_land_slide_16ec_24) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08999370(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] == 0) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) <<= 16;
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            *W(c->r[16] + 20) = ARG(0);
            ARG(0) = 0x30000;
            c->r[5] = 0xFFFF8800u;
            *W(c->r[16] + 96) = 0x30000;
            *W(c->r[16] + 104) = 0xFFFF8800u;
            *W(c->r[16] + 100) = 0;
            *W(c->r[16] + 108) = 0;
            ARG(0) = c->r[16]; c->r[5] = 0x24; f_088616EC(c);
            frame_s0_out_tails458(c);
            return;
        }
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails458(c);
}



void f_08861848(Cpu *c);

static void frame_s0_out_tails460(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +696 cleared and 0x08861848; then by its +77: above zero, in the air (+73 = 1); zero, step
 * 3, in the air, +696 cleared and its speeds set (+96 0x18000 when its +11 is clear, else -0x18000;
 * +100 0x78000, +104 0, +108 -0x6800) (s0 kept, 0x20 frame). The same as 0x08901524. */
SFA_FUNC(0894EFEC, f1848_by_77_hop_18000_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    *B(c->r[16] + 696) = 0; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) > 0) {
        ARG(0) = 1;
        *B(c->r[16] + 73) = 1;
        frame_s0_out_tails460(c);
        return;
    }
    int neg = ARG(0) != 0;
    ARG(0) = 3;
    if (neg) { frame_s0_out_tails460(c); return; }
    c->r[5] = 1;
    *B(c->r[16] + 7) = 3;
    *B(c->r[16] + 73) = 1;
    *B(c->r[16] + 696) = 0;
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0x78000;
    c->r[5] = 0xFFFF9800u;
    *W(c->r[16] + 100) = 0x78000;
    *W(c->r[16] + 108) = 0xFFFF9800u;
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = c->r[5] == 0 ? 0x18000u : 0xFFFE8000u;
    *W(c->r[16] + 96) = ARG(0);
    frame_s0_out_tails460(c);
}


void f_0886163C(Cpu *c);

static void frame_out_tails462(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter): +6 = 3, +82 = 0x3C, then 0x0886163C (fighter, 0x23 at +112 0x90 or +692 6, else 0x23 + the
 * byte at 0x08A7E720 for +692 less one, or for the low four bits of the byte at 0x08E75930 when +692 is
 * clear) (0x20 frame). The same as 0x089010D4 with another table. */
SFA_FUNC(0894EB9C, f163c_23_by_692_e720) {
    c->r[29] -= 0x20;
    ARG(1) = 3;
    ARG(2) = 0x3C;
    *B(ARG(0) + 6) = 3;
    *H(ARG(0) + 82) = 0x3C;
    ARG(2) = (uint32_t)S16(ARG(0) + 112);
    ARG(3) = 0x90;
    *W(c->r[29] + 16) = c->r[31];
    int full = ARG(2) == ARG(3);
    ARG(1) = 0;
    if (!full) {
        ARG(2) = (uint32_t)S8(ARG(0) + 692);
        ARG(3) = 6;
        int six = ARG(2) == ARG(3);
        ARG(1) += 0x23;
        if (six) {
            ARG(1) &= 0xFFFF; f_0886163C(c);
            frame_out_tails462(c);
            return;
        }
        ARG(1) = (uint32_t)(int32_t)(int8_t)ARG(2) & 0xFFFF;
        int zero = ARG(1) == 0;
        ARG(1) -= 1;
        if (zero) {
            ARG(1) = 0x08E75910u;
            ARG(1) = *B(ARG(1) + 32) & 0xF;
        } else {
            ARG(1) &= 0xFFFF;
        }
        ARG(2) = 0x08A7E720u;
        ARG(1) += ARG(2);
        ARG(1) = *B(ARG(1)) & 0xFF;
    }
    ARG(1) += 0x23;
    ARG(1) &= 0xFFFF; f_0886163C(c);
    frame_out_tails462(c);
}


void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08864740(Cpu *c);
void f_0886DB2C(Cpu *c);
void f_0886E294(Cpu *c);
void f_0887FD2C(Cpu *c);
void f_0891CDFC(Cpu *c);
void f_08999370(Cpu *c);

static void frame_s0_out_tails463(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; with its +77 clear, +237 cleared, +7 one up, +573 cleared, 0x0886E294, +573 = 4
 * unless its +81 is set and 0x0891CDFC; with +77 set and not 2, +77 = 2, +237 = 1 (-1 unless its +81 is
 * set) and 0x0887FD2C (fighter, 0, 0x54) (s0 kept, 0x20 frame). */
SFA_FUNC(0891AF74, f1848_by_77_e294_cdfc_or_fd2c_54) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = ARG(0);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 237) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 573) = 0;
        ARG(0) = c->r[16]; f_0886E294(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 81);
        int set = ARG(0) != 0;
        ARG(0) = 4;
        if (!set) *B(c->r[16] + 573) = 4;
        ARG(0) = c->r[16]; f_0891CDFC(c);
        frame_s0_out_tails463(c);
        return;
    }
    ARG(0) = 2;
    if (c->r[5] == ARG(0)) { frame_s0_out_tails463(c); return; }
    *B(c->r[16] + 77) = 2;
    c->r[5] = 0xFFFFFFFFu;
    ARG(0) = (uint32_t)S8(c->r[16] + 81);
    *B(c->r[16] + 237) = 0xFF;
    if (ARG(0) != 0) {
        ARG(0) = 1;
        *B(c->r[16] + 237) = 1;
    }
    ARG(0) = c->r[16];
    c->r[5] = 0;
    c->r[6] = 0x54; f_0887FD2C(c);
    frame_s0_out_tails463(c);
}

/* (fighter): with its +196 clear, 0x08999370 and once it is down to its floor (+132) it stands on it,
 * +196 one up, +73 cleared and 0x088616EC (fighter, 0x1C), else 0x08861848; with +196 set, its owner's
 * (+92) +543 = 5 and 0x08864740 when bit 7 of its +75 is set, else 0x0886DB2C and 0x08861848 (s0 kept,
 * 0x20 frame). */
SFA_FUNC(08995EEC, by_196_9370_land_16ec_1c_or_4740) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 196);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = *W(c->r[16] + 92);
    if (c->r[5] != 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 75);
        int clear = (int32_t)c->r[5] >= 0;
        c->r[5] = 5;
        if (!clear) {
            *B(ARG(0) + 543) = 5;
            ARG(0) = c->r[16]; f_08864740(c);
        } else {
            ARG(0) = c->r[16]; f_0886DB2C(c);
            ARG(0) = c->r[16]; f_08861848(c);
        }
        frame_s0_out_tails463(c);
        return;
    }
    ARG(0) = c->r[16]; f_08999370(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] != 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails463(c); return; }
    c->r[5] = (uint32_t)S8(c->r[16] + 196);
    ARG(0) <<= 16;
    c->r[5] += 1;
    *B(c->r[16] + 196) = (uint8_t)c->r[5];
    *W(c->r[16] + 20) = ARG(0);
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0x1C; f_088616EC(c);
    frame_s0_out_tails463(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08995134(Cpu *c);
void f_08999370(Cpu *c);

static void frame_s0_out_tails464(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08995134 when its +77 and +123 are both set; else +123 cleared (+96, +104 cleared once +96
 * is below zero), then once it is falling (+100 below zero) +7 one up, +96 = 0x8000, +104 cleared and
 * 0x088616EC (fighter, 6 + +194), until then 0x08999370 and 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(08996378, by_77_123_5134_or_fall_16ec_6) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 123);
        if (ARG(0) != 0) { ARG(0) = c->r[16]; f_08995134(c); frame_s0_out_tails464(c); return; }
    }
    ARG(0) = *W(c->r[16] + 96);
    *B(c->r[16] + 123) = 0;
    if ((int32_t)ARG(0) < 0) {
        *W(c->r[16] + 96) = 0;
        *W(c->r[16] + 104) = 0;
    }
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) >= 0) {
        ARG(0) = c->r[16]; f_08999370(c);
        ARG(0) = c->r[16]; f_08861848(c);
        frame_s0_out_tails464(c);
        return;
    }
    ARG(0) = *B(c->r[16] + 7);
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) += 1;
    c->r[5] = 0x8000;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[16] + 96) = 0x8000;
    c->r[5] = c->r[6] + 6;
    *W(c->r[16] + 104) = 0;
    c->r[5] &= 0xFFFF;
    ARG(0) = c->r[16]; f_088616EC(c);
    frame_s0_out_tails464(c);
}



void f_08822EAC(Cpu *c);
void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_0886BF84(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886DB94(Cpu *c);

static void tail_s0_s1_tails465(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): +7 one up, +262 = 1, +696 and +196..+199 cleared, +656 = 0x23, 0x0886CA2C (fighter, 6),
 * 0x08837098, +82 = 0x50, +820 = 5, +96 = 0, +100 = 1, a new object 0x08822EAC (0x44, 5) owned by it
 * (+88) and 0x088616EC (fighter, 0x51) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0899650C, start_ca2c_6_spawn_44_16ec_51) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[17];
    ARG(0) += 1;
    c->r[17] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 696) = 0;
    *B(c->r[16] + 199) = 0;
    *B(c->r[16] + 198) = 0;
    *B(c->r[16] + 197) = 0;
    *B(c->r[16] + 196) = 0;
    *B(c->r[16] + 656) = 0x23;
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 6; f_0886CA2C(c);
    ARG(0) = c->r[16]; f_08837098(c);
    *H(c->r[16] + 82) = 0x50;
    *W(c->r[16] + 820) = 5;
    *W(c->r[16] + 96) = 0;
    *W(c->r[16] + 100) = 1;
    ARG(0) = 0x44;
    c->r[5] = 5; f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) *W(ARG(0) + 88) = c->r[16];
    ARG(0) = c->r[16];
    c->r[5] = 0x51; f_088616EC(c);
    tail_s0_s1_tails465(c);
}

/* (fighter): unless bit 7 of its +386 is set, when (with +251 set) +536 is below 2 or (with +251 clear)
 * +536 is clear and 0x0886BF84 answers, step 1, 0, 7, 0 (+4..+7), +236 = 4, +235 = 1, it faces its +697
 * (+11), 0x0886DB94 and 1; otherwise 0 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0894F80C, try_bf84_step_1_0_7_db94) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    int go = 0;
    if ((int32_t)c->r[5] >= 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 251);
        ARG(0) = *B(c->r[16] + 536);
        if (c->r[5] != 0) {
            ARG(0) = (int32_t)ARG(0) < 2;
            go = ARG(0) != 0;
        } else {
            go = ARG(0) == 0;
        }
    }
    if (go) {
        ARG(0) = c->r[16]; f_0886BF84(c);
        int none = c->r[2] == 0;
        ARG(0) = 1;
        if (!none) {
            *B(c->r[16] + 4) = 1;
            ARG(0) = 7;
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = 7;
            ARG(0) = 4;
            *B(c->r[16] + 7) = 0;
            *B(c->r[16] + 236) = 4;
            c->r[17] = 1;
            ARG(0) = (uint32_t)S8(c->r[16] + 697);
            *B(c->r[16] + 235) = 1;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
            ARG(0) = c->r[16]; f_0886DB94(c);
            c->r[2] = c->r[17];
            tail_s0_s1_tails465(c);
            return;
        }
    }
    c->r[2] = 0;
    tail_s0_s1_tails465(c);
}



void f_08828C04(Cpu *c);
void f_08861848(Cpu *c);
void f_0886BF84(Cpu *c);
void f_08995134(Cpu *c);
void f_08999370(Cpu *c);

static void frame_s0_out_tails466(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails466(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* The same as 0x089AAA18 with +236 = 9 and +235 = 1 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0894FB04, try_bf84_step_1_0_7_8c04_b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 251);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 254);
        if (ARG(0) == 0) { c->r[2] = 0; tail_s0_s1_tails466(c); return; }
    }
    ARG(0) = c->r[16]; f_0886BF84(c);
    int go = c->r[2] != 0;
    ARG(0) = 1;
    if (go) {
        *B(c->r[16] + 4) = 1;
        ARG(0) = 7;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 7;
        ARG(0) = 9;
        *B(c->r[16] + 7) = 0;
        *B(c->r[16] + 236) = 9;
        c->r[5] = 1;
        ARG(0) = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 235) = 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        c->r[17] = 1;
        ARG(0) = c->r[16]; f_08828C04(c);
    }
    c->r[2] = c->r[17];
    tail_s0_s1_tails466(c);
}

/* (fighter): 0x08999370; 0x08995134 when its +77 and +123 are both set; else +123 cleared, +82 one down
 * and at zero +7 one up and its speeds set (+96 the word for +194 at 0x08A988DC, +104 -0x3000, +100
 * 0x80000, +108 -0x6000); then 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(089962C8, after_9370_5134_or_count_82_leap) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_08999370(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 123);
        if (ARG(0) != 0) { ARG(0) = c->r[16]; f_08995134(c); frame_s0_out_tails466(c); return; }
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    *B(c->r[16] + 123) = 0;
    ARG(0) -= 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] << 2;
        c->r[5] = 0x08A988DCu;
        ARG(0) = *W(ARG(0) + c->r[5]);
        c->r[5] = 0xFFFFD000u;
        *W(c->r[16] + 96) = ARG(0);
        *W(c->r[16] + 104) = 0xFFFFD000u;
        ARG(0) = 0x80000;
        c->r[5] = 0xFFFFA000u;
        *W(c->r[16] + 100) = 0x80000;
        *W(c->r[16] + 108) = 0xFFFFA000u;
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails466(c);
}



void f_08861848(Cpu *c);
void f_0886BF84(Cpu *c);
void f_0886C2B4(Cpu *c);
void f_0886DBE8(Cpu *c);
void f_0886E294(Cpu *c);

static void frame_s0_out_tails468(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails468(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): with bit 7 of its +386 set, when (in the air, +73 set) 0x0886C2B4 answers (+192 = 2) or (on
 * the ground) 0x0886BF84 answers (+192 cleared, it faces its +697), step 1, 0, 7, 0 (+4..+7), +236 = 2,
 * +235 = 1, 0x0886DBE8 and 1; otherwise 0 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0894F6C4, try_c2b4_or_bf84_step_1_0_7_dbe8) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) { c->r[2] = 0; tail_s0_s1_tails468(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 73);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; f_0886C2B4(c);
        int none = c->r[2] == 0;
        ARG(0) = 2;
        if (none) { c->r[2] = 0; tail_s0_s1_tails468(c); return; }
        *B(c->r[16] + 192) = 2;
    } else {
        ARG(0) = c->r[16]; f_0886BF84(c);
        if (c->r[2] == 0) { c->r[2] = 0; tail_s0_s1_tails468(c); return; }
        ARG(0) = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 192) = 0;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
    }
    c->r[5] = 1;
    ARG(0) = 7;
    c->r[17] = 1;
    *B(c->r[16] + 4) = 1;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 7;
    ARG(0) = 2;
    *B(c->r[16] + 7) = 0;
    *B(c->r[16] + 236) = 2;
    *B(c->r[16] + 235) = 1;
    ARG(0) = c->r[16]; f_0886DBE8(c);
    c->r[2] = c->r[17];
    tail_s0_s1_tails468(c);
}

/* (fighter): +543 = 2, 0x08861848, and unless bit 7 of its +77 is set, +237 cleared, +7 one up,
 * 0x0886E294, +573 the byte at 0x08A9889C for its answer (for +194 with +81 clear), in the air (+73 = 1)
 * and its speeds the four words for +194 at 0x08A988A0 (+96, +104, +100, +108) (s0 kept, 0x20 frame). */
SFA_FUNC(089960A8, after_1848_by_77_e294_leap_88a0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 2;
    *B(c->r[16] + 543) = 2;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77) & 0x80;
    if (ARG(0) != 0) { frame_s0_out_tails468(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 237) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; f_0886E294(c);
    c->r[6] = (uint32_t)S8(c->r[16] + 81);
    c->r[5] = c->r[2];
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    if (c->r[6] == 0) c->r[5] = ARG(0);
    c->r[6] = 0x08A9889Cu;
    c->r[5] = *B(c->r[5] + c->r[6]);
    ARG(0) <<= 4;
    *B(c->r[16] + 573) = (uint8_t)c->r[5];
    c->r[5] = 0x08A988A0u;
    c->r[6] = 1;
    *B(c->r[16] + 73) = 1;
    ARG(0) += c->r[5];
    *W(c->r[16] + 96) = *W(ARG(0));
    *W(c->r[16] + 104) = *W(ARG(0) + 4);
    c->r[5] = *W(ARG(0) + 8);
    *W(c->r[16] + 100) = c->r[5];
    ARG(0) = *W(ARG(0) + 12);
    *W(c->r[16] + 108) = ARG(0);
    frame_s0_out_tails468(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886B100(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0887DD30(Cpu *c);

static void frame_s0_out_tails471(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* Two copies: the fighter (a0): at step 0 +7 = 1, +262 = 1, 0x0886CA2C (fighter, 6), 0x0887DD30 (fighter, 0x51) and with
 * 0x0886B100 (fighter, +194 + 0x56) the move 1, else +7 = 2 and the move 0x30; at step 1 with +77 set +7
 * = 2, the opponent's (+92) +698 = 1 and 0x0886B144 (fighter, +194 + 0x56), and 0x08861848; at step 2
 * once bit 7 of +75 is set +262 cleared and 0x0886469C, else 0x08861848; then 0x0886DDCC (s0 kept, 0x20
 * frame). */
static void hit_steps_56_ddcc_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 1;
    if (c->r[5] == 0) {
        *B(c->r[16] + 7) = 1;
        *B(c->r[16] + 262) = 1;
        ARG(0) = c->r[16];
        c->r[5] = 6; c->r[31] = b[0]; f_0886CA2C(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x51; c->r[31] = b[1]; f_0887DD30(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 194) + 0x56;
        ARG(0) = c->r[16]; c->r[31] = b[2]; f_0886B100(c);
        int ok = c->r[2] != 0;
        ARG(0) = c->r[16];
        if (ok) {
            c->r[5] = 1; c->r[31] = b[3]; f_088616EC(c);
        } else {
            *B(c->r[16] + 7) = 2;
            ARG(0) = c->r[16];
            c->r[5] = 0x30; c->r[31] = b[4]; f_088616EC(c);
        }
    } else if (c->r[5] == ARG(0)) {
        c->r[6] = (uint32_t)S8(c->r[16] + 77);
        c->r[5] += 1;
        if (c->r[6] == 0) {
            ARG(0) = c->r[16]; c->r[31] = b[5]; f_08861848(c);
        } else {
            c->r[6] = *W(c->r[16] + 92);
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            *B(c->r[6] + 698) = 1;
            c->r[5] = (uint32_t)S8(c->r[16] + 194) + 0x56;
            ARG(0) = c->r[16]; c->r[31] = b[6]; f_0886B144(c);
            ARG(0) = c->r[16]; c->r[31] = b[7]; f_08861848(c);
        }
    } else {
        ARG(0) = 2;
        if (c->r[5] == ARG(0)) {
            ARG(0) = (uint32_t)S8(c->r[16] + 75);
            if ((int32_t)ARG(0) < 0) {
                *B(c->r[16] + 262) = 0;
                ARG(0) = c->r[16]; c->r[31] = b[8]; f_0886469C(c);
            } else {
                ARG(0) = c->r[16]; c->r[31] = b[9]; f_08861848(c);
            }
        }
    }
    ARG(0) = c->r[16]; c->r[31] = b[10]; f_0886DDCC(c);
    frame_s0_out_tails471(c);
}

/* (fighter): the hit steps with the move set 0x56. */
SFA_FUNC(0890C314, hit_steps_56_ddcc) {
    static const uint32_t b[11] = { 0x0890C348u, 0x0890C354u, 0x0890C364u, 0x0890C390u, 0x0890C380u, 0x0890C3B4u,
                                    0x0890C3D8u, 0x0890C3E0u, 0x0890C414u, 0x0890C404u, 0x0890C41Cu };
    hit_steps_56_ddcc_at(c, b);
}



void f_08822F54(Cpu *c);
void f_0886EB48(Cpu *c);

static void frame_s0_out_tails473(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +171 clear, +12 -1, the 39-word table of 0x08A7E65C copied to its +416 block,
 * 0x0886EB48 (0x12, 0x08A7E6F8), +86 from +337 and +164 1; then two 0x08822F54 kind 4 children (0 kept
 * at +44, 1 at +40), each with +88 the fighter, +86, +164 and its step +7 from +338. */
SFA_FUNC(0894E8BC, setup_two_kind4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 171) = 0;
    *B(c->r[16] + 12) = 0xFF;
    ARG(0) = *W(c->r[16] + 416);
    c->r[5] = 0x08A7E65Cu;
    *W(c->r[29] + 20) = c->r[31];
    for (c->r[6] = 0; c->r[6] < 0x27; c->r[6]++) {
        c->r[7] = *W(c->r[5]);
        *W(ARG(0)) = c->r[7];
        c->r[5] += 4;
        ARG(0) += 4;
    }
    ARG(0) = c->r[16]; c->r[5] = 0x12; c->r[6] = 0x08A7E6F8u;
    f_0886EB48(c);
    *H(c->r[16] + 86) = (uint16_t)S8(c->r[16] + 337);
    *W(c->r[16] + 164) = 1;
    ARG(0) = 4; c->r[5] = 0;
    f_08822F54(c);
    ARG(0) = c->r[2];
    c->r[5] = ARG(0);
    if (ARG(0) != 0) {
        *W(c->r[5] + 88) = c->r[16];
        *H(c->r[5] + 86) = (uint16_t)S8(c->r[16] + 337);
        *W(c->r[5] + 164) = *W(c->r[16] + 164);
        c->r[6] = (uint32_t)S8(c->r[16] + 338);
        *W(c->r[16] + 44) = c->r[5];
        *B(c->r[5] + 7) = (uint8_t)c->r[6];
        ARG(0) = 4; c->r[5] = 1;
        f_08822F54(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            *W(ARG(0) + 88) = c->r[16];
            *H(ARG(0) + 86) = (uint16_t)S8(c->r[16] + 337);
            *W(ARG(0) + 164) = *W(c->r[16] + 164);
            c->r[5] = (uint32_t)S8(c->r[16] + 338);
            *W(c->r[16] + 40) = ARG(0);
            *B(ARG(0) + 7) = (uint8_t)c->r[5];
        }
    }
    frame_s0_out_tails473(c);
}


void f_08822EAC(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861674(Cpu *c);
void f_08861848(Cpu *c);
void f_08863114(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0887C408(Cpu *c);

static void frame_s0_out_tails474(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails474(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* Two copies: (fighter): step 1 at +7, faces +697, +235 set and 0x08863114; by +194 with pad +290 bit 2:
 * 2 is a hop (step 3, airborne, +696 clear, 0x0886CA2C (2), speeds +96 0x18000 the facing way, +100
 * 0x78000, +104 0, +108 -0x5000, 16 up, step 0x1F), others step 2 (+696 clear, 0x0886CA2C (1), step
 * 0x1E); otherwise 0x0886CA2C (+194) and step +194 + 0xF. */
static void hop_or_step_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 7) = 1;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_08863114(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = ARG(0);
    if (ARG(0) == 0 || (*H(c->r[16] + 290) & 2) == 0) {
        c->r[5] = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886CA2C(c);
        c->r[5] = ((uint32_t)S8(c->r[16] + 194) + 0xF) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = b[2]; f_08861674(c);
    } else if (ARG(0) == 2) {
        *B(c->r[16] + 7) = 3;
        *B(c->r[16] + 73) = (uint8_t)c->r[17];
        *B(c->r[16] + 696) = 0;
        ARG(0) = c->r[16]; c->r[5] = 2;
        c->r[31] = b[3]; f_0886CA2C(c);
        *W(c->r[16] + 100) = 0x78000;
        *W(c->r[16] + 108) = 0xFFFFB000u;
        c->r[17] = *B(c->r[16] + 11) != 0 ? 0x18000 : 0xFFFE8000u;
        ARG(0) = (uint32_t)S16(c->r[16] + 22);
        *W(c->r[16] + 96) = c->r[17];
        *W(c->r[16] + 104) = 0;
        *H(c->r[16] + 22) = (uint16_t)(ARG(0) + 0x10);
        ARG(0) = c->r[16]; c->r[5] = 0x1F;
        c->r[31] = b[4]; f_08861674(c);
    } else {
        *B(c->r[16] + 7) = 2;
        *B(c->r[16] + 696) = 0;
        ARG(0) = c->r[16]; c->r[5] = 1;
        c->r[31] = b[5]; f_0886CA2C(c);
        ARG(0) = c->r[16]; c->r[5] = 0x1E;
        c->r[31] = b[6]; f_08861674(c);
    }
    tail_s0_s1_tails474(c);
}

/* (fighter): the same as 0x089013E4. */
SFA_FUNC(0894EEAC, hop_or_step_b) {
    static const uint32_t b[7] = { 0x0894EEE0u, 0x0894EFA8u, 0x0894EFBCu, 0x0894EF4Cu, 0x0894EF98u,
                                   0x0894EF20u, 0x0894EF2Cu };
    hop_or_step_at(c, b);
}

/* (fighter, +92 the partner): at step 0 (shown) a team-up start when the partner is in its phase 10
 * with +373 (and neither +79 of 0x092E1228 nor this one's +373; +415 not set unless in mode 9): a 0x19
 * object of kind 2 for it (+656 0x20), +372 clear and 0x0886163C (0x31); otherwise step 2, or at step 1
 * step 2 in mode 2 of 0x08E75910; steps 2 and on wait for +75 to go negative to restart (0x0886163C 0),
 * else 0x08861848. */
SFA_FUNC(0894E9C4, team_up_start) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = *W(c->r[16] + 92);
    if (ARG(0) == 0) {
        *B(c->r[16] + 7) = 1;
        *B(c->r[16] + 1) = 1;
        int start = S8(0x092E1228u + 79) == 0;
        if (start && S8(c->r[16] + 415) >= 0) start = S8(0x08E75910u + 114) == 9;
        if (start) start = S8(c->r[16] + 373) == 0 && S8(c->r[5] + 373) != 0 && S8(c->r[5] + 338) == 0xA;
        if (start) {
            ARG(0) = 0x19; c->r[5] = 2;
            f_08822EAC(c);
            ARG(0) = c->r[2];
            if (ARG(0) != 0) {
                *W(ARG(0) + 88) = c->r[16];
                *B(c->r[16] + 656) = 0x20;
            }
            *B(c->r[16] + 372) = 0;
            ARG(0) = c->r[16]; c->r[5] = 0x31;
            f_0886163C(c);
            frame_s0_out_tails474(c);
            return;
        }
        *B(c->r[16] + 7) = 2;
    } else if (ARG(0) == 1) {
        c->r[5] = *H(0x08E75910u + 6);
        ARG(0) = 2;
        if (c->r[5] == ARG(0)) *B(c->r[16] + 7) = 2;
        frame_s0_out_tails474(c);
        return;
    }
    ARG(0) = 1;
    if (S8(c->r[16] + 75) < 0) {
        *B(c->r[16] + 4) = 1;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 0;
        *B(c->r[16] + 7) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0;
        f_0886163C(c);
    } else {
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out_tails474(c);
}

/* (fighter): the jump start (state 1/0/3/1, +235 clear, 0x0887C408 (+337, 0x20F), +100 0x60000, +108
 * -0x4800, +104 -0x500): across by the pad +290 (bit 2 -0x18000, bit 1 0x18000, turned for the facing)
 * plus a push of 0x40000 towards the layer 0x092E88A0 (held off past 0x120, or by the running speed
 * +96, with +104 0x500 when pushed back); +78 from the bit of the facing against the speed. */
SFA_FUNC(0894F150, jump_start_by_pad) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 4) = 1;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 3;
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    *B(c->r[16] + 7) = 1;
    *B(c->r[16] + 235) = 0;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[6] = 0x20F;
    f_0887C408(c);
    *W(c->r[16] + 100) = 0x60000;
    *W(c->r[16] + 108) = 0xFFFFB800u;
    c->r[8] = *H(c->r[16] + 290);
    c->r[5] = 0xFFFE8000u;
    c->r[6] = 0xFFFFFB00u;
    c->r[9] = c->r[8] & 2;
    ARG(0) = *B(c->r[16] + 11);
    c->r[7] = 0x40000;
    if (c->r[9] == 0) {
        c->r[5] = 0x18000;
        c->r[8] &= 1;
        if (c->r[8] == 0) c->r[5] = 0;
    }
    if (ARG(0) != 0) c->r[5] = 0 - c->r[5];
    c->r[8] = (uint32_t)(int32_t)(int16_t)((uint32_t)S16(c->r[16] + 18) - (uint32_t)S16(0x092E88A0u + 18));
    c->r[9] = 0x120;
    int back;
    if ((int32_t)c->r[8] < 96) back = 0;
    else if ((int32_t)c->r[9] < (int32_t)c->r[8]) back = 1;
    else {
        c->r[8] = *W(c->r[16] + 96);
        if ((int32_t)c->r[8] > 0) back = 0;
        else if ((int32_t)c->r[8] < 0) back = 1;
        else back = ARG(0) == 0;
    }
    if (back) { c->r[6] = 0x500; c->r[7] = 0xFFFC0000u; }
    c->r[5] += c->r[7];
    c->r[7] = (c->r[5] & 0x8000) != 0;
    c->r[8] = c->r[5] << 1;
    c->r[7] = c->r[8] | c->r[7];
    *W(c->r[16] + 96) = c->r[5];
    c->r[7] = ARG(0) ^ c->r[7];
    *W(c->r[16] + 104) = c->r[6];
    ARG(0) = c->r[7] & 1;
    if (ARG(0) == 0) c->r[7] = 0xFFFFFFFFu;
    *B(c->r[16] + 78) = (uint8_t)c->r[7];
    frame_s0_out_tails474(c);
}



void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0890C634(Cpu *c);

static void frame_s0_out_tails475(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): by +7: 0 lands on the floor and arms it (+35 of 0x092E1228 and +0x336 10, 0x0886CA2C (7),
 * 0x08837098, faces +697, step 0x25); 1 waits for +75 to go negative (step 2, +0x33A from +194 + 1,
 * +235 set, step 0x26); 2 runs at 0x80000 the facing way, each +77 hit (cleared) using one of +0x33A
 * (when gone the next step with 0x24); 3 is 0x0890C634. */
SFA_FUNC(0890C42C, dash_hits_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1;
    if (ARG(0) == 0) {
        *B(c->r[16] + 7) = 1;
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        *B(0x092E1228u + 35) = 0xA;
        c->r[6] = c->r[16] + 0x334;
        *B(c->r[6] + 2) = 0xA;
        ARG(0) = c->r[16]; c->r[5] = 7;
        f_0886CA2C(c);
        ARG(0) = c->r[16]; f_08837098(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        ARG(0) = c->r[16]; c->r[5] = 0x25;
        f_088616EC(c);
    } else if (ARG(0) == c->r[5]) {
        c->r[6] = (uint32_t)S8(c->r[16] + 75);
        ARG(0) += 1;
        if ((int32_t)c->r[6] >= 0) {
            ARG(0) = c->r[16]; f_08861848(c);
        } else {
            c->r[6] = (uint32_t)S8(c->r[16] + 194);
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            c->r[6] += 1;
            *B(c->r[16] + 0x33A) = (uint8_t)c->r[6];
            c->r[6] = c->r[16] + 0x334;
            *B(c->r[16] + 235) = (uint8_t)c->r[5];
            ARG(0) = c->r[16]; c->r[5] = 0x26;
            f_088616EC(c);
        }
    } else if (ARG(0) == 2) {
        c->r[5] = 3;
        if (S8(c->r[16] + 77) != 0) {
            *B(c->r[16] + 77) = 0;
            ARG(0) = c->r[16] + 0x334;
            c->r[5] = (uint32_t)S8(ARG(0) + 6) - 1;
            *B(ARG(0) + 6) = (uint8_t)c->r[5];
            if ((int8_t)c->r[5] < 0) {
                c->r[5] = *B(c->r[16] + 7) + 1;
                *B(c->r[16] + 7) = (uint8_t)c->r[5];
                ARG(0) = c->r[16]; c->r[5] = 0x24;
                f_088616EC(c);
                frame_s0_out_tails475(c);
                return;
            }
        }
        c->r[6] = *B(c->r[16] + 11);
        c->r[5] = *W(c->r[16] + 16);
        ARG(0) = 0x80000;
        *W(c->r[16] + 16) = c->r[6] != 0 ? c->r[5] + ARG(0) : c->r[5] - ARG(0);
        ARG(0) = c->r[16]; f_08861848(c);
    } else {
        c->r[5] = 3;
        if (ARG(0) == c->r[5]) { ARG(0) = c->r[16]; f_0890C634(c); }
    }
    frame_s0_out_tails475(c);
}



void f_0894FFF0(Cpu *c);

/* (tail, s0 the object, s1 / a0 its two bytes): started (+4 1, +5 0, +6 7, +7 0) with +236 / +235,
 * then 0x0894FFF0; s0, s1 and ra restored from the 0x20 frame. */
SFA_FUNC(0894F2DC, start_236_235_tail) {
    c->r[5] = 1;
    *B(c->r[16] + 4) = (uint8_t)c->r[5];
    c->r[5] = 7;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = (uint8_t)c->r[5];
    *B(c->r[16] + 7) = 0;
    *B(c->r[16] + 236) = (uint8_t)ARG(0);
    *B(c->r[16] + 235) = (uint8_t)c->r[17];
    ARG(0) = c->r[16]; f_0894FFF0(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_08877258(Cpu *c);

/* (tail, s0 the fighter): on 0x08877258 (fighter, 0x08A78D70) the state (+7) on, +262 cleared and
 * move 0x11 + +194 * 2, else 0x08861848; then 0x0886E3CC (fighter, 8, 4); s0..s2 and ra restored
 * from the 0x20 frame. */
SFA_FUNC(0894DA20, check_7258_move11_tail) {
    c->r[5] = 0x08A78D70u;
    ARG(0) = c->r[16];
    f_08877258(c);
    if (c->r[2] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] << 1;
        c->r[5] = ARG(0) + 0x11;
        *B(c->r[16] + 262) = 0;
        c->r[5] &= 0xFFFF;
        ARG(0) = c->r[16]; f_088616EC(c);
    } else { ARG(0) = c->r[16]; f_08861848(c); }
    ARG(0) = c->r[16];
    c->r[5] = 8;
    c->r[6] = 4; f_0886E3CC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}



void f_08861674(Cpu *c);
void f_08861848(Cpu *c);
void f_0886C6EC(Cpu *c);
void f_0886D3E0(Cpu *c);
void f_0887C614(Cpu *c);
void f_0894FDDC(Cpu *c);
void f_089524C4(Cpu *c);

/* (fighter): +696 cleared; landing when 0x089524C4 is negative and y has reached the floor: state 4
 * (+7), y at the floor, grounded, facing flipped for +194 2, 0x0887C614 and 0x08861674 (0x22); else
 * 0x08861848. */
SFA_FUNC(0894F078, land_move22) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    *B(c->r[16] + 696) = 0;
    f_089524C4(c);
    int land = 0;
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        land = c->r[5] == 0;
        c->r[5] = 4;
    }
    if (land) {
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 2;
        *B(c->r[16] + 73) = 0;
        if (ARG(0) == c->r[5]) {
            ARG(0) = *B(c->r[16] + 11) ^ 1;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
        }
        ARG(0) = c->r[16]; f_0887C614(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x22; f_08861674(c);
    } else { ARG(0) = c->r[16]; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 1 when, with +386 clear, 0x0886C6EC is set: 0x0894FDDC, reset to state 1/0/8/0 (+236 7,
 * +235 set, facing from +697) and 0x0886D3E0; else 0. */
SFA_FUNC(0894F9F8, try_reset_8) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; f_0886C6EC(c);
        if (c->r[2] != 0) {
            c->r[17] = 1;
            ARG(0) = c->r[16]; f_0894FDDC(c);
            ARG(0) = 1;
            *B(c->r[16] + 4) = (uint8_t)ARG(0);
            ARG(0) = 8;
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = (uint8_t)ARG(0);
            ARG(0) = 7;
            *B(c->r[16] + 7) = 0;
            *B(c->r[16] + 236) = (uint8_t)ARG(0);
            c->r[5] = 1;
            ARG(0) = (uint32_t)S8(c->r[16] + 697);
            *B(c->r[16] + 235) = (uint8_t)c->r[5];
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
            ARG(0) = c->r[16]; f_0886D3E0(c);
        }
    }
    c->r[2] = c->r[17];
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_0886BF84(Cpu *c);
void f_0886C8BC(Cpu *c);
void f_0886DBE8(Cpu *c);
void f_0894FDDC(Cpu *c);

/* (fighter): 1 when 0x0886C8BC (+386 negative) or 0x0886BF84 is set: 0x0894FDDC, reset to state
 * 1/0/7/0 (+236 5, +235 set, facing from +697) and 0x0886DBE8; else 0. */
SFA_FUNC(0894F8BC, try_reset_5) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = c->r[16]; f_0886C8BC(c);
        if (c->r[2] == 0) { c->r[2] = 0; goto done; }
        c->r[17] = 1;
    } else {
        ARG(0) = c->r[16]; f_0886BF84(c);
        if (c->r[2] == 0) { c->r[2] = c->r[17]; goto done; }
        c->r[17] = 1;
    }
    ARG(0) = c->r[16]; f_0894FDDC(c);
    ARG(0) = 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = 7;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = (uint8_t)ARG(0);
    ARG(0) = 5;
    *B(c->r[16] + 7) = 0;
    *B(c->r[16] + 236) = (uint8_t)ARG(0);
    c->r[5] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = (uint8_t)c->r[5];
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; f_0886DBE8(c);
    c->r[2] = c->r[17];
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_08822EAC(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886CC70(Cpu *c);

/* (fighter): unless +77 is set: +656 from +76 / 2, +100 down (at its end 1 and 0x0886CC70 (1)), the
 * +820 timer (every 6 frames an 0x08822EAC (0x44, 4) child with +88 and +78 from it, +96 up 2); then
 * the +82 count: at its end +656 cleared, the state (+7) on and move 0x52; else 0x08861848. */
SFA_FUNC(089965B4, spawn_count_52) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 76);
        c->r[5] = *W(c->r[16] + 100);
        ARG(0) = (uint32_t)((int32_t)ARG(0) >> 1);
        *B(c->r[16] + 656) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] - 1;
        *W(c->r[16] + 100) = ARG(0);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = 1;
            *W(c->r[16] + 100) = ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 1; f_0886CC70(c);
        }
        ARG(0) = *W(c->r[16] + 820) - 1;
        *W(c->r[16] + 820) = ARG(0);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = 5;
            *W(c->r[16] + 820) = ARG(0);
            ARG(0) = 0x44;
            c->r[5] = 4; f_08822EAC(c);
            ARG(0) = c->r[2];
            if (ARG(0) != 0) {
                c->r[5] = *W(c->r[16] + 96);
                *W(ARG(0) + 88) = c->r[16];
                *B(ARG(0) + 78) = (uint8_t)c->r[5];
                ARG(0) = *W(c->r[16] + 96) + 2;
                *W(c->r[16] + 96) = ARG(0);
            }
        }
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 656) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x52; f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08861674(Cpu *c);
void f_08863A50(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0894FFF0(Cpu *c);

/* (a): +192 2; with +373 set and +386 negative and +491 bit 3 the 1/0/7/0 start and 0x0894FFF0;
 * else +7 3, +235 1, 0x08863A50 and by +193/+194 either the 1/0/5/0 start (+194 1 with +290 low 4),
 * 0x0886CA2C (1) and 0x08861674 (0x20 or 0x21 by +78), or 0x0886CA2C with the 0x08A7E744 row by
 * +194 and 0x08861674 (0x12 or 0x18 by +78, 3 more with +193, plus +194). */
SFA_FUNC(0894F270, fall_land_start) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 2;
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 192) = 2;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 1;
    if (c->r[5] != 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 386);
        if ((int32_t)c->r[5] < 0) {
            c->r[5] = (uint32_t)S8(c->r[16] + 491) & 0x8;
            int bit = c->r[5] != 0;
            c->r[5] = 1;
            if (bit) {
                *B(c->r[16] + 4) = 1;
                c->r[5] = 7;
                *B(c->r[16] + 5) = 0;
                *B(c->r[16] + 6) = 7;
                *B(c->r[16] + 7) = 0;
                *B(c->r[16] + 236) = (uint8_t)ARG(0);
                *B(c->r[16] + 235) = 1;
                ARG(0) = c->r[16]; f_0894FFF0(c);
                goto out;
            }
        }
    }
    ARG(0) = 3;
    *B(c->r[16] + 7) = 3;
    *B(c->r[16] + 235) = 1;
    ARG(0) = c->r[16]; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0x08A80000u;
    if (*B(c->r[16] + 193) != 0 && ARG(0) == c->r[17]) {
        c->r[5] = *H(c->r[16] + 290) & 0xF;
        c->r[6] = 4;
        int four = c->r[5] == c->r[6];
        c->r[5] = 0x08A80000u;
        if (four) {
            *B(c->r[16] + 4) = 1;
            ARG(0) = 5;
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = 5;
            *B(c->r[16] + 7) = 0;
            ARG(0) = c->r[16];
            c->r[5] = 1; f_0886CA2C(c);
            *B(c->r[16] + 123) = 0;
            *B(c->r[16] + 199) = 0;
            c->r[5] = (uint32_t)S8(c->r[16] + 78);
            ARG(0) = c->r[5] != 0 ? 0x21 : 0x20;
            c->r[5] = ARG(0) & 0xFFFF;
            ARG(0) = c->r[16]; f_08861674(c);
            goto out;
        }
    }
    ARG(0) += ARG(0);
    c->r[5] += 0xFFFFE744u;
    ARG(0) += c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0));
    ARG(0) = c->r[16]; f_0886CA2C(c);
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    c->r[5] = c->r[6] == 0 ? 0x12 : 0x18;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[7] = (uint32_t)S8(c->r[16] + 193);
    c->r[6] = c->r[5];
    if (c->r[7] != 0) {
        c->r[5] += 3;
        c->r[6] = (uint32_t)(int32_t)(int16_t)c->r[5];
    }
    c->r[5] = (c->r[6] + ARG(0)) & 0xFFFF;
    ARG(0) = c->r[16]; f_08861674(c);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_08861674(Cpu *c);
void f_08861848(Cpu *c);
void f_08863114(Cpu *c);
void f_08864888(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886D678(Cpu *c);
void f_0894EE78(Cpu *c);
void f_0894F150(Cpu *c);
void f_089524C4(Cpu *c);

/* The 0894EC88 start: +7 1, +11 from +697, +235 1, 0x08863114 and 0x0886CA2C (+194). */
static void turn_start_197(Cpu *c, uint32_t ra) {
    *B(c->r[16] + 7) = 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = (uint8_t)c->r[17];
    ARG(0) = c->r[16]; c->r[31] = ra; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = ra + 12; f_0886CA2C(c);
}

/* (a): by +192: 0 with step +7 0 the start and 0x08861674 (+194 twice, 6 more with +193, one on
 * by +290 bit 0 or the 0x08A7E5A8 limit against +508), else 0x0886D678; 1 +696 1 and with +193
 * 0x0894EE78, else the start and 0x08861674 (+194 + 0xC) or 0x0886D678; else with +199 clear
 * 0x0894F150 (+123), 0x08864888 (0x089524C4 negative, +132 not below +22) or 0x08861848. */
SFA_FUNC(0894EC88, turn_pose_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 192);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 1;
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 696) = 0;
        if (ARG(0) != 0) { ARG(0) = c->r[16]; f_0886D678(c); goto out; }
        ARG(0) = 1;
        turn_start_197(c, 0x0894ECD4u);
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
        ARG(0) = c->r[5] != 0 ? 6 : 0;
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        c->r[6] = (uint32_t)S8(c->r[16] + 373);
        c->r[5] <<= 1;
        ARG(0) = (ARG(0) + c->r[5]) & 0xFFFF;
        if (c->r[6] == 0) {
            c->r[5] = (uint32_t)S8(c->r[16] + 386);
            int other = c->r[5] != c->r[17];
            c->r[5] = (uint32_t)((int32_t)ARG(0) >> 1);
            if (!other) {
                c->r[5] = *H(c->r[16] + 290) & 0x1;
                int bit = c->r[5] != 0;
                c->r[5] = ARG(0);
                if (!bit) ARG(0) = (ARG(0) + 1) & 0xFFFF;
                c->r[5] = ARG(0);
                goto pose;
            }
        } else {
            c->r[5] = (uint32_t)((int32_t)ARG(0) >> 1);
        }
        c->r[6] = 0x08A7E5A8u;
        c->r[5] = (uint32_t)S16(c->r[5] + c->r[5] + c->r[6]);
        c->r[6] = (uint32_t)S16(c->r[16] + 508);
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
        {
            int below = c->r[5] != 0;
            c->r[5] = ARG(0);
            if (below) { ARG(0) = (ARG(0) + 1) & 0xFFFF; c->r[5] = ARG(0); }
        }
    pose:
        ARG(0) = c->r[16]; f_08861674(c);
        goto out;
    }
    if (ARG(0) == c->r[17]) {
        ARG(0) = (uint32_t)S8(c->r[16] + 193);
        *B(c->r[16] + 696) = (uint8_t)c->r[17];
        if (ARG(0) != 0) { ARG(0) = c->r[16]; f_0894EE78(c); goto out; }
        ARG(0) = *B(c->r[16] + 7);
        {
            int stepped = ARG(0) != 0;
            ARG(0) = 1;
            if (stepped) { ARG(0) = c->r[16]; f_0886D678(c); goto out; }
        }
        turn_start_197(c, 0x0894EDBCu);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] = (c->r[5] + 0xC) & 0xFFFF; f_08861674(c);
        goto out;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 199);
    if (ARG(0) != 0) goto out;
    ARG(0) = (uint32_t)S8(c->r[16] + 123);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_0894F150(c); goto out; }
    ARG(0) = c->r[16]; f_089524C4(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08864888(c); goto out; }
    }
    ARG(0) = c->r[16]; f_08861848(c);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886AC60(Cpu *c);
void f_0886E17C(Cpu *c);

/* (a, with the +92 target t): +16 by +96 (against +11); t from the +594 bits (the four sides);
 * with +123 and t standing, stepping 1/1, holdable and within reach the grab: +92 t, 0x0886AC60,
 * the lift (+96 0xC0000, +104 -0x8000, +100 +18, t's +22, +579/+73), 0x088616EC (2 +194 + 0x4D)
 * and 0x0886E17C; else the fall check by +100/+104 against +18 (0x08861848 unless the +238 bit),
 * step +7 by 2, t pushed one pixel (its +238 bit) and the 0x80000 / -0x10000 bounce,
 * 0x088616EC (0x52). */
SFA_FUNC(0894DD64, leap_grab_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 92);
    c->r[7] = *B(c->r[16] + 11);
    ARG(0) = *W(c->r[16] + 16);
    c->r[5] = *W(c->r[16] + 96);
    *W(c->r[29] + 24) = c->r[31];
    c->r[6] = (uint32_t)S8(c->r[16] + 594);
    ARG(0) = c->r[7] != 0 ? ARG(0) + c->r[5] : ARG(0) - c->r[5];
    *W(c->r[16] + 16) = ARG(0);
    {
        static const uint32_t sides[4] = { 0x092E3EA0u, 0x092E4338u, 0x092E47D0u, 0x092E4C68u };
        for (int i = 0; i < 4; i++) {
            ARG(0) = c->r[6] & (1u << i);
            int set = ARG(0) != 0;
            if (i < 3) ARG(0) = c->r[6] & (2u << i);
            if (set) { c->r[17] = sides[i]; break; }
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 123);
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    if ((int32_t)ARG(0) <= 0) goto fall;
    ARG(0) = (uint32_t)S8(c->r[17] + 702) | (uint32_t)S8(c->r[17] + 135);
    c->r[5] = (uint32_t)S8(c->r[17] + 135);
    if (ARG(0) != 0) goto fall_h;
    c->r[5] = *B(c->r[17] + 4);
    ARG(0) = 1;
    if (c->r[5] != ARG(0)) goto fall_h;
    c->r[5] = *B(c->r[17] + 5);
    if (c->r[5] != ARG(0)) goto fall_h;
    ARG(0) = *B(c->r[17] + 117);
    c->r[5] = 0xFF;
    if (ARG(0) == c->r[5]) goto fall_h;
    ARG(0) = (uint32_t)S16(c->r[17] + 132) + 0x20;
    c->r[5] = (uint32_t)S16(c->r[17] + 22);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) goto fall_h;
    *W(c->r[16] + 92) = c->r[17];
    ARG(0) = c->r[16]; f_0886AC60(c);
    if (c->r[2] == 0) goto fall_h;
    ARG(0) = *B(c->r[16] + 7) + 1;
    c->r[5] = 0xC0000;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 0xFFFF8000u;
    *W(c->r[16] + 96) = c->r[5];
    *W(c->r[16] + 104) = ARG(0);
    *B(c->r[17] + 579) = 0;
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    *W(c->r[16] + 100) = ARG(0);
    *H(c->r[17] + 22) = (uint16_t)c->r[5];
    *B(c->r[17] + 73) = 0;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = ((c->r[5] << 1) + 0x4D) & 0xFFFF; f_088616EC(c);
    ARG(0) = c->r[16]; f_0886E17C(c);
    goto out;
fall_h:
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
fall:
    ARG(0) = *W(c->r[16] + 100);
    c->r[6] = c->r[5] << 16;
    c->r[7] = *W(c->r[16] + 104);
    ARG(0) = c->r[6] - ARG(0) + c->r[7];
    c->r[6] = (c->r[7] << 1) < ARG(0);
    {
        int over = c->r[6] != 0;
        ARG(0) = *B(c->r[16] + 11);
        if (!over) {
            c->r[6] = (uint32_t)S8(c->r[16] + 238);
            c->r[7] = 1u << (ARG(0) & 31);
            c->r[6] &= c->r[7];
            if (c->r[6] == 0) { ARG(0) = c->r[16]; f_08861848(c); goto out; }
        }
    }
    c->r[6] = *B(c->r[16] + 7) + 2;
    *B(c->r[16] + 7) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)S16(c->r[17] + 18);
    c->r[7] = c->r[5];
    if (ARG(0) == 0) {
        c->r[5] = 1;
        c->r[7] = (int32_t)c->r[6] < (int32_t)c->r[7];
    } else {
        c->r[5] = 0xFFFFFFFFu;
        c->r[7] = (int32_t)c->r[7] < (int32_t)c->r[6];
    }
    if (c->r[7] == 0) {
        c->r[7] = (uint32_t)S8(c->r[17] + 238);
        c->r[8] = 1;
        ARG(0) = c->r[7] & (c->r[8] << (ARG(0) & 31));
        if (ARG(0) != 0) {
            ARG(0) = c->r[6] + c->r[5];
            *H(c->r[17] + 18) = (uint16_t)ARG(0);
            *B(c->r[17] + 238) = 0;
        }
    }
    ARG(0) = 0x80000;
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = 0xFFFF0000u;
    *W(c->r[16] + 104) = ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0x52; f_088616EC(c);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_08821330(Cpu *c);
void f_08821368(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08864888(Cpu *c);
void f_0886AE04(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886DEC8(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_08877258(Cpu *c);
void f_0894CAB4(Cpu *c);

/* (a, with the +92 target t): 0x0894CAB4; on the ground 0x08861848. In the air with a 0x08877258
 * target a coin (0x08821368) between the kick (step 6) and the leap; without one the back hop
 * (step 7: +96 -0x18000 against +11, +100 -0x10000, +108 -0x6000, 0x088616EC 0x43). Landed the
 * +752 bits choose: bit 3 the leap, bit 0 the back hop, else the kick. The leap: step on, +96/+100
 * a sixteenth of the way to t's +16 and to +132 + 0x8A (plus 0x4000), 0x088616EC (0x3B). The
 * kick: +78 cleared, the 0x08A79454 row by +194, high (+752 bit 1, or in the air the far/near
 * side of the 0x08821330 target against +11), its speeds and 0x088616EC (2 +194 + 0x35/0x36). */
SFA_FUNC(0894DAD8, leap_kick_pick) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); f_0894CAB4(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) >= 0) {
        ARG(0) = c->r[16]; f_08861848(c);
        goto out;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    c->r[5] = 0x08A80000u;
    if (ARG(0) != 0) {
        ARG(0) = c->r[16];
        c->r[5] = 0x08A78E70u; f_08877258(c);
        {
            int none = c->r[2] == 0;
            ARG(0) = 7;
            if (none) goto back;
        }
        f_08821368(c);
        ARG(0) = c->r[2] & 0x1;
        if (ARG(0) == 0) { ARG(0) = *B(c->r[16] + 7); goto leap; }
        ARG(0) = 6;
        goto kick;
    }
    ARG(0) = *H(c->r[16] + 752);
    c->r[5] = ARG(0) & 0x8;
    ARG(0) &= 0x1;
    if (c->r[5] != 0) { ARG(0) = *B(c->r[16] + 7); goto leap; }
    {
        int none = ARG(0) == 0;
        ARG(0) = 6;
        if (none) goto kick;
    }
    ARG(0) = 7;
back:
    c->r[5] = *B(c->r[16] + 11);
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] != 0 ? 0x18000u : 0xFFFE8000u;
    *W(c->r[16] + 96) = ARG(0);
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0xFFFF0000u;
    c->r[5] = 0xFFFFA000u;
    *W(c->r[16] + 100) = ARG(0);
    *W(c->r[16] + 108) = c->r[5];
    ARG(0) = c->r[16];
    c->r[5] = 0x43; f_088616EC(c);
    goto out;
leap:
    c->r[5] = *W(c->r[16] + 16);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = *W(c->r[17] + 16);
    c->r[6] = (uint32_t)S16(c->r[16] + 132);
    ARG(0) -= c->r[5];
    c->r[5] = (uint32_t)((int32_t)ARG(0) >> 4);
    c->r[6] += 0x8A;
    c->r[7] = *W(c->r[16] + 20);
    c->r[5] >>= 28;
    c->r[6] <<= 16;
    ARG(0) += c->r[5];
    c->r[5] = c->r[6] - c->r[7];
    ARG(0) = (uint32_t)((int32_t)ARG(0) >> 4);
    c->r[6] = (uint32_t)((int32_t)c->r[5] >> 4);
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = c->r[6] >> 28;
    ARG(0) = c->r[5] + ARG(0);
    ARG(0) = (uint32_t)((int32_t)ARG(0) >> 4) + 0x4000;
    *W(c->r[16] + 100) = ARG(0);
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 108) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0x3B; f_088616EC(c);
    goto out;
kick:
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 78) = 0;
    c->r[18] = 0x08A79454u;
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; f_08821330(c);
        ARG(0) = (uint32_t)S16(c->r[17] + 18);
        c->r[5] = (uint32_t)S16(c->r[2] + 18);
        c->r[6] = 2;
        ARG(0) -= c->r[5];
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        c->r[7] = (int32_t)ARG(0) < 192;
        ARG(0) = c->r[5] << 2;
        c->r[17] = *B(c->r[16] + 11);
        c->r[5] <<= 1;
        if (c->r[7] != 0) c->r[6] = 0;
        c->r[7] = c->r[17] != 0 ? c->r[6] ^ 0x2 : c->r[6];
    } else {
        ARG(0) = *H(c->r[16] + 752);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        c->r[6] = ARG(0) & 0x2;
        ARG(0) = c->r[5] << 2;
        c->r[7] = 0;
        c->r[17] = *B(c->r[16] + 11);
        c->r[5] <<= 1;
        if (c->r[6] != 0) c->r[7] = 2;
    }
    c->r[6] = c->r[7] & 0x2;
    if (c->r[6] != 0) {
        ARG(0) = (ARG(0) + 0xC) << 2;
        c->r[6] = c->r[5] + 0x36;
    } else {
        ARG(0) <<= 2;
        c->r[6] = c->r[5] + 0x35;
    }
    ARG(0) += c->r[18];
    c->r[5] = *W(ARG(0));
    c->r[6] &= 0xFFFF;
    if (c->r[17] != 0) {
        *W(c->r[16] + 96) = c->r[5];
        c->r[5] = *W(ARG(0) + 4);
        *W(c->r[16] + 104) = c->r[5];
    } else {
        c->r[5] = 0 - c->r[5];
        *W(c->r[16] + 96) = c->r[5];
        c->r[5] = 0 - *W(ARG(0) + 4);
        *W(c->r[16] + 104) = c->r[5];
    }
    c->r[5] = *W(ARG(0) + 8);
    *W(c->r[16] + 100) = c->r[5];
    c->r[5] = *W(ARG(0) + 12);
    ARG(0) = c->r[16];
    *W(c->r[16] + 108) = c->r[5];
    c->r[5] = c->r[6]; f_088616EC(c);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (a, with the +92 target t): by step +7: 0 on and with 0x0886AE04 (0xCD) the catch (+96/+104
 * cleared, +108 -0x4800, +100 not above 0, turned on the ground by +752 bit 1, 0x088616EC 5 and
 * 0x0886DEC8), else landing 0x08864888 or on by 2 and 0x088616EC (2); 1 without a +76 cue and
 * landed within 8 0x08861848 and 0x0886DDCC, else on, +20 the floor, turned, 0x088616EC (6) and
 * 0x0886DDCC; 2 a +77 hit (0x092E124B 0x18, 0x0886B68C +77 + 0xCD, 0x0886E3CC 9/0xA for a and
 * t), a +76 cue the throw (on, 0x0886B144 0xCD, +96 4 against +11, +100 6, +108 -0x6000), then
 * 0x08861848 and 0x0886DEC8; 3 landing 0x08864888, else 0x08861848. */
SFA_FUNC(0894DFA0, catch_throw_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92);
    if (ARG(0) == 0) {
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0xCD; f_0886AE04(c);
        if (c->r[2] != 0) {
            *W(c->r[16] + 96) = 0;
            *W(c->r[16] + 104) = 0;
            ARG(0) = 0xFFFFB800u;
            c->r[5] = *W(c->r[16] + 100);
            *W(c->r[16] + 108) = ARG(0);
            if ((int32_t)c->r[5] >= 0) *W(c->r[16] + 100) = 0;
            ARG(0) = (uint32_t)S8(c->r[16] + 373);
            if (ARG(0) == 0) {
                ARG(0) = *H(c->r[16] + 752) & 0x2;
                if (ARG(0) != 0) {
                    ARG(0) = *B(c->r[16] + 11) ^ 1;
                    *B(c->r[16] + 11) = (uint8_t)ARG(0);
                }
            }
            ARG(0) = c->r[16];
            c->r[5] = 5; f_088616EC(c);
            ARG(0) = c->r[16]; f_0886DEC8(c);
            goto out;
        }
        ARG(0) = c->r[16]; f_0894CAB4(c);
        if (c->r[2] != 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            c->r[5] = (uint32_t)S16(c->r[16] + 22);
            ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
            if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08864888(c); goto out; }
        }
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 2;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 2; f_088616EC(c);
        goto out;
    }
    c->r[5] = 1;
    {
        int other = ARG(0) != c->r[5];
        c->r[5] = 2;
        if (!other) {
            ARG(0) = (uint32_t)S8(c->r[16] + 76);
            if (ARG(0) == 0) {
                ARG(0) = c->r[16]; f_0894CAB4(c);
                if (c->r[2] != 0) {
                    ARG(0) = (uint32_t)S16(c->r[16] + 132) + 8;
                    c->r[5] = (uint32_t)S16(c->r[16] + 22);
                    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
                    if (c->r[5] == 0) {
                        c->r[5] = *B(c->r[16] + 7);
                        c->r[6] = *B(c->r[16] + 11);
                        c->r[5] += 1;
                        ARG(0) <<= 16;
                        *B(c->r[16] + 7) = (uint8_t)c->r[5];
                        *W(c->r[16] + 20) = ARG(0);
                        ARG(0) = c->r[6] ^ 1;
                        *B(c->r[16] + 11) = (uint8_t)ARG(0);
                        ARG(0) = c->r[16];
                        c->r[5] = 6; f_088616EC(c);
                        ARG(0) = c->r[16]; f_0886DDCC(c);
                        goto out;
                    }
                }
            }
            ARG(0) = c->r[16]; f_08861848(c);
            ARG(0) = c->r[16]; f_0886DDCC(c);
            goto out;
        }
    }
    {
        int other = ARG(0) != c->r[5];
        c->r[5] = 3;
        if (!other) {
            ARG(0) = (uint32_t)S8(c->r[16] + 77);
            c->r[5] = 0x092E0000u;
            if (ARG(0) != 0) {
                ARG(0) = 0x18;
                c->r[5] = 0x092E1228u;
                *B(c->r[5] + 35) = 0x18;
                c->r[5] = (uint32_t)S8(c->r[16] + 77);
                ARG(0) = c->r[16];
                c->r[5] += 0xCD; f_0886B68C(c);
                *B(c->r[16] + 77) = 0;
                ARG(0) = c->r[16];
                c->r[5] = 9;
                c->r[6] = 0xA; f_0886E3CC(c);
                ARG(0) = c->r[17];
                c->r[5] = 9;
                c->r[6] = 0xA; f_0886E3CC(c);
            }
            ARG(0) = (uint32_t)S8(c->r[16] + 76);
            if (ARG(0) != 0) {
                c->r[5] = *B(c->r[16] + 7);
                ARG(0) = c->r[16];
                c->r[5] += 1;
                *B(c->r[16] + 7) = (uint8_t)c->r[5];
                c->r[5] = 0xCD; f_0886B144(c);
                ARG(0) = *B(c->r[16] + 11);
                ARG(0) = ARG(0) != 0 ? 0xFFFC0000u : 0x40000u;
                *W(c->r[16] + 96) = ARG(0);
                *W(c->r[16] + 104) = 0;
                ARG(0) = 0x60000;
                c->r[5] = 0xFFFFA000u;
                *W(c->r[16] + 100) = ARG(0);
                *W(c->r[16] + 108) = c->r[5];
            }
            ARG(0) = c->r[16]; f_08861848(c);
            ARG(0) = c->r[16]; f_0886DEC8(c);
            goto out;
        }
    }
    if (ARG(0) != c->r[5]) goto out;
    ARG(0) = c->r[16]; f_0894CAB4(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; f_08861848(c); goto out; }
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08864888(c); }
    else { ARG(0) = c->r[16]; f_08861848(c); }
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_08821424(Cpu *c);
void f_08822F54(Cpu *c);
void f_088231C8(Cpu *c);
void f_0887C408(Cpu *c);
void f_0894D034(Cpu *c);
void f_0894D070(Cpu *c);
void f_0894D0A0(Cpu *c);

/* (a, with owner +88 o and target +92 t): a held-object effect. Step +4: 0 the start (+9 2, t's
 * +14/+15/+24/+121, +72 1, +86 o's side, +164), 0x0894D0A0, 0x0894D070, 0x0887C408 (o, +337,
 * 0x220), +82 t's +628 and 0x0894D034; 1 0x0894D070, and unless t is held (+628/+629) and no
 * pause flag, on with t's +656 cleared; a new +628 restarts it (0x0894D0A0, +656 1, 0x0887C408,
 * 0x0894D034, 0x08821424); else +5 0 counts +78 to the 0x08822F54 (0x1E, 0) spark at +52 (when
 * 0x095176F6), +5 1 counts to 0x0894D034 (0xA) and at 6 the (0x1E, 1) spark at +48, then
 * 0x08821424; 2 on, o's +828 cleared and both sparks ended (+4 3); 3 0x088231C8. */
SFA_FUNC(0894E23C, hold_effect_steps) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = *W(c->r[16] + 92);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[31];
    c->r[19] = 1;
    if (ARG(0) == 0) {
        ARG(0) += 1;
        c->r[5] = 2;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        *B(c->r[16] + 9) = 2;
        *B(c->r[16] + 11) = 0;
        *B(c->r[16] + 12) = 0;
        *B(c->r[16] + 13) = 0;
        ARG(0) = *B(c->r[18] + 14);
        *B(c->r[16] + 14) = (uint8_t)ARG(0);
        ARG(0) = *B(c->r[18] + 15);
        *B(c->r[16] + 15) = (uint8_t)ARG(0);
        ARG(0) = *H(c->r[18] + 24);
        *H(c->r[16] + 32) = 0;
        *H(c->r[16] + 24) = (uint16_t)ARG(0);
        *H(c->r[16] + 34) = 0;
        *H(c->r[16] + 36) = 0;
        *B(c->r[16] + 72) = (uint8_t)c->r[19];
        ARG(0) = (uint32_t)S8(c->r[18] + 121);
        *B(c->r[16] + 121) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[17] + 337);
        *H(c->r[16] + 86) = (uint16_t)ARG(0);
        c->r[5] = *W(c->r[17] + 164);
        ARG(0) = c->r[16];
        *W(c->r[16] + 164) = c->r[5];
        c->r[5] = c->r[18]; f_0894D0A0(c);
        ARG(0) = c->r[16];
        c->r[5] = c->r[18]; f_0894D070(c);
        c->r[5] = (uint32_t)S8(c->r[17] + 337);
        ARG(0) = c->r[17];
        c->r[6] = 0x220; f_0887C408(c);
        ARG(0) = (uint32_t)S8(c->r[18] + 628);
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        c->r[5] = (uint32_t)S16(c->r[16] + 82);
        ARG(0) = c->r[16]; f_0894D034(c);
        goto out;
    }
    c->r[5] = 2;
    if (ARG(0) == c->r[19]) {
        ARG(0) = c->r[16];
        c->r[5] = c->r[18]; f_0894D070(c);
        ARG(0) = (uint32_t)S8(c->r[18] + 628);
        c->r[5] = 0x092E0000u;
        int held = 1;
        if (ARG(0) == 0) {
            c->r[5] = (uint32_t)S8(c->r[18] + 629);
            if (c->r[5] == 0) held = 0;
            else c->r[5] = 0x092E0000u;
        }
        if (held) {
            c->r[5] = 0x092E1228u;
            c->r[6] = (uint32_t)S8(c->r[5] + 13);
            c->r[5] = (uint32_t)S8(c->r[5] + 14);
            c->r[7] = 0x08E75910u;
            c->r[5] |= c->r[6];
            c->r[6] = (uint32_t)S8(c->r[7] + 38);
            c->r[5] |= c->r[6];
            if (c->r[5] == 0) { c->r[5] = (uint32_t)S16(c->r[16] + 82); goto held_on; }
        }
        ARG(0) = *B(c->r[16] + 4) + 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        *B(c->r[18] + 656) = 0;
        goto out;
    held_on:
        if (ARG(0) != c->r[5]) {
            *B(c->r[16] + 5) = 0;
            c->r[5] = (uint32_t)S8(c->r[18] + 628);
            ARG(0) = c->r[16];
            *H(c->r[16] + 82) = (uint16_t)c->r[5];
            c->r[5] = c->r[18]; f_0894D0A0(c);
            *B(c->r[18] + 656) = (uint8_t)c->r[19];
            c->r[5] = (uint32_t)S8(c->r[17] + 337);
            ARG(0) = c->r[17];
            c->r[6] = 0x220; f_0887C408(c);
            c->r[5] = (uint32_t)S16(c->r[16] + 82);
            ARG(0) = c->r[16]; f_0894D034(c);
            ARG(0) = c->r[16]; f_08821424(c);
            goto out;
        }
        ARG(0) = *B(c->r[16] + 5);
        if (ARG(0) == 0) {
            c->r[5] = (uint32_t)S8(c->r[16] + 78) - 1;
            c->r[6] = c->r[5] << 24;
            *B(c->r[16] + 78) = (uint8_t)c->r[5];
            c->r[5] = (uint32_t)((int32_t)c->r[6] >> 24);
            int wait = c->r[5] != 0;
            c->r[5] = 0x09510000u;
            if (!wait) {
                c->r[5] = (uint32_t)S8(0x095176F6u);
                int off = (int32_t)c->r[5] <= 0;
                ARG(0) += 1;
                if (!off) {
                    c->r[5] = 0xC;
                    *B(c->r[16] + 5) = (uint8_t)ARG(0);
                    *B(c->r[16] + 78) = 0xC;
                    ARG(0) = 0x1E;
                    c->r[5] = 0; f_08822F54(c);
                    ARG(0) = c->r[2];
                    if (ARG(0) != 0) {
                        *W(ARG(0) + 88) = c->r[16];
                        *W(c->r[16] + 52) = ARG(0);
                    }
                }
            }
        } else if (ARG(0) == c->r[19]) {
            c->r[5] = (uint32_t)S8(c->r[16] + 78) - 1;
            c->r[6] = c->r[5] << 24;
            *B(c->r[16] + 78) = (uint8_t)c->r[5];
            c->r[5] = (uint32_t)((int32_t)c->r[6] >> 24);
            int wait = c->r[5] != 0;
            ARG(0) += 1;
            if (!wait) {
                *B(c->r[16] + 5) = (uint8_t)ARG(0);
                ARG(0) = c->r[16];
                c->r[5] = 0xA; f_0894D034(c);
                *B(c->r[18] + 656) = 0;
            } else {
                ARG(0) = (uint32_t)S8(c->r[16] + 78);
                c->r[5] = 6;
                if (ARG(0) == c->r[5]) {
                    ARG(0) = (uint32_t)S8(c->r[18] + 628);
                    int set = ARG(0) != 0;
                    ARG(0) = 0x1E;
                    if (!set) {
                        c->r[5] = 1; f_08822F54(c);
                        ARG(0) = c->r[2];
                        if (ARG(0) != 0) {
                            *W(ARG(0) + 88) = c->r[16];
                            *W(c->r[16] + 48) = ARG(0);
                        }
                    }
                }
            }
        }
        ARG(0) = c->r[16]; f_08821424(c);
        goto out;
    }
    {
        int other = ARG(0) != c->r[5];
        c->r[5] = 3;
        if (other) {
            if (ARG(0) == c->r[5]) { ARG(0) = c->r[16]; f_088231C8(c); }
            goto out;
        }
    }
    ARG(0) += 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *W(c->r[17] + 828) = 0;
    c->r[17] = *W(c->r[16] + 48);
    if (c->r[17] != 0) {
        ARG(0) = *W(c->r[17] + 88);
        int mine = c->r[16] == ARG(0);
        ARG(0) = 3;
        if (mine) {
            *B(c->r[17] + 4) = 3;
            *W(c->r[16] + 48) = 0;
        }
    }
    ARG(0) = *W(c->r[16] + 52);
    if (ARG(0) == 0) goto out;
    c->r[5] = *W(ARG(0) + 88);
    {
        int mine = c->r[16] == c->r[5];
        c->r[5] = 3;
        if (mine) {
            *B(ARG(0) + 4) = 3;
            *W(c->r[16] + 52) = 0;
        }
    }
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}


void f_08867708(Cpu *c);
void f_08869008(Cpu *c);
void f_088699FC(Cpu *c);
void f_0886A1E4(Cpu *c);
void f_0886A264(Cpu *c);
void f_0886A2D8(Cpu *c);
void f_0894F5D4(Cpu *c);
void f_0894F644(Cpu *c);
void f_0894F6C4(Cpu *c);
void f_0894F78C(Cpu *c);
void f_0894F80C(Cpu *c);
void f_0894F8BC(Cpu *c);
void f_0894F978(Cpu *c);
void f_0894F9F8(Cpu *c);
void f_0894FA84(Cpu *c);
void f_0894FB04(Cpu *c);
void f_0894FBB0(Cpu *c);
void f_0894FD28(Cpu *c);

/* A fighter's special-input checks: each check (x, x + slot, code) that holds runs its move
 * (x); a move that starts (non-zero) ends the chain. Before the table comes 0x0886A1E4 with
 * its move, after it the plain checks 0x0886A264 and 0x0886A2D8 with theirs. */
struct special { void (*check)(Cpu *); uint32_t slot, code, ra_check; void (*move)(Cpu *); uint32_t ra_move; };

struct special_set {
    void (*first)(Cpu *); uint32_t ra_a1e4, ra_first;
    const struct special *t; int n;
    void (*after264)(Cpu *); uint32_t ra_a264, ra_after264;
    void (*after2d8)(Cpu *); uint32_t ra_a2d8, ra_after2d8;
};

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

static void special_chain_run(Cpu *c, const struct special_set *k) {
    uint32_t x = frame_x_in(c);
    const struct special *t = k->t;
    call_x(c, x, f_0886A1E4, k->ra_a1e4);
    c->r[5] = x + t[0].slot;
    if (c->r[2] != 0) {
        call_x(c, x, k->first, k->ra_first);
        if (c->r[2] != 0) goto out;
        c->r[5] = x + t[0].slot;
    }
    for (int i = 0; i < k->n; i++) {
        int more = i + 1 < k->n;
        c->r[6] = t[i].code;
        call_x(c, x, t[i].check, t[i].ra_check);
        if (more) c->r[5] = x + t[i + 1].slot;
        if (c->r[2] != 0) {
            call_x(c, x, t[i].move, t[i].ra_move);
            if (c->r[2] != 0) goto out;
            if (more) c->r[5] = x + t[i + 1].slot;
        }
    }
    call_x(c, x, f_0886A264, k->ra_a264);
    if (c->r[2] != 0) {
        call_x(c, x, k->after264, k->ra_after264);
        if (c->r[2] != 0) goto out;
    }
    call_x(c, x, f_0886A2D8, k->ra_a2d8);
    if (c->r[2] != 0) call_x(c, x, k->after2d8, k->ra_after2d8);
out:
    frame_x_out(c);
}

SFA_FUNC(0894F3F8, special_checks_f) {
    static const struct special t[] = {
        { f_08867708, 0x390, 0x1C, 0x0894F434u, f_0894FA84, 0x0894F444u },
        { f_08869008, 0x388, 0x35, 0x0894F45Cu, f_0894F9F8, 0x0894F46Cu },
        { f_08869008, 0x380, 0x32, 0x0894F484u, f_0894F978, 0x0894F494u },
        { f_08869008, 0x360, 0x2C, 0x0894F4ACu, f_0894F78C, 0x0894F4BCu },
        { f_08869008, 0x378, 0x2D, 0x0894F4D4u, f_0894F6C4, 0x0894F4E4u },
        { f_08869008, 0x368, 0x2B, 0x0894F4FCu, f_0894F8BC, 0x0894F50Cu },
        { f_08867708, 0x358, 0x0D, 0x0894F524u, f_0894F80C, 0x0894F534u },
        { f_08867708, 0x370, 0x14, 0x0894F54Cu, f_0894F644, 0x0894F55Cu },
        { f_088699FC, 0x350, 0x3F, 0x0894F574u, f_0894F5D4, 0x0894F584u },
    };
    static const struct special_set k = {
        f_0894FD28, 0x0894F40Cu, 0x0894F41Cu, t, 9,
        f_0894FBB0, 0x0894F594u, 0x0894F5A4u, f_0894FB04, 0x0894F5B4u, 0x0894F5C4u,
    };
    special_chain_run(c, &k);
}



void f_0886E638(Cpu *c);

static void part(Cpu *c, gaddr t, uint32_t off, uint32_t id, uint32_t back) {
    ARG(0) = t + off; ARG(1) = *W(t + 196); ARG(2) = *W(t + 192); ARG(3) = id;
    c->r[31] = back; f_0886E638(c);
}

/* (fighter): its picture table's (+416) parts reset (0x0886E638 with the table's +196 / +192): for
   character 0x11 +0xC8 / +0x308 / +0x548 as 1 / 2 / 3, +0x788 as 4 (5 with +386 = -1), +0x9F0 as 0x14;
   for 0x13 as 6 / 7 / 8, 9 (0xA), 0x18; then for all +0x9D4 - +0x9EC as 0xC - 0x12, +0x9FC as 0x20,
   +0x10 / +0x18 / +0x20 / +0x28 / +0x2C as 0xB / 0x13 / 0x1C / 0x1D / 0x1E, +0x80 and +0x84 (twice) as 0x1F;
   and the table's part pointers (+0 / +4 / +8 / +12 / +20 / +28 / +36, +2504 - +2512). */
SFA_FUNC(0894E548, fighter_parts_set_11_13) {
    gaddr f = ARG(0);
    uint32_t ra = c->r[31];
    uint32_t sv[9] = { c->r[16], c->r[17], c->r[18], c->r[19], c->r[20], c->r[21], c->r[22], c->r[23], c->r[30] };
    c->r[29] -= 0x40;
    gaddr sp = c->r[29];
    for (int i = 0; i < 8; i++) *W(sp + 16 + 4 * i) = sv[i];
    *W(sp + 48) = sv[8]; *W(sp + 52) = ra;
    c->r[16] = f;
    gaddr t = *W(f + 416);
    c->r[17] = t;
    c->r[18] = t + 0xC8; c->r[19] = t + 0x308; c->r[20] = t + 0x548; c->r[21] = t + 0x788;
    c->r[22] = t + 0x9F0; c->r[23] = t + 0x9FC;
    int32_t ch = S8(f + 338);
    if (ch == 0x11 || ch == 0x13) {
        int a = ch == 0x11;
        part(c, t, 0xC8, a ? 1 : 6, a ? 0x0894E5C0u : 0x0894E674u);
        part(c, t, 0x308, a ? 2 : 7, a ? 0x0894E5D4u : 0x0894E688u);
        part(c, t, 0x548, a ? 3 : 8, a ? 0x0894E5E8u : 0x0894E69Cu);
        if (S8(f + 386) == -1) part(c, t, 0x788, a ? 5 : 0xA, a ? 0x0894E610u : 0x0894E6C4u);
        else part(c, t, 0x788, a ? 4 : 9, a ? 0x0894E630u : 0x0894E6E4u);
        part(c, t, 0x9F0, a ? 0x14 : 0x18, a ? 0x0894E64Cu : 0x0894E700u);
    }
    c->r[16] = t + 0x9D4;
    static const uint32_t off[16] = { 0x9D4, 0x9D8, 0x9DC, 0x9E0, 0x9E4, 0x9E8, 0x9EC, 0x9FC,
        0x10, 0x18, 0x20, 0x28, 0x2C, 0x80, 0x84, 0x84 };
    static const uint32_t id[16] = { 0xC, 0xD, 0xE, 0xF, 0x10, 0x11, 0x12, 0x20, 0xB, 0x13, 0x1C, 0x1D, 0x1E, 0x1F, 0x1F, 0x1F };
    static const uint32_t back[16] = { 0x0894E720u, 0x0894E734u, 0x0894E748u, 0x0894E75Cu, 0x0894E770u,
        0x0894E784u, 0x0894E798u, 0x0894E7ACu, 0x0894E7C0u, 0x0894E7D4u, 0x0894E7E8u, 0x0894E7FCu,
        0x0894E810u, 0x0894E824u, 0x0894E83Cu, 0x0894E850u };
    for (int i = 0; i < 16; i++) {
        if (i == 14) c->r[30] = t + 0x84;
        part(c, t, off[i], id[i], back[i]);
    }
    for (uint32_t i = 0; i < 3; i++) *W(t + 2504 + 4 * i) = t + 0x9D4;
    *W(t + 20) = t + 0x9C8;
    *W(t) = t + 0xC8;
    *W(t + 4) = t + 0x308;
    *W(t + 8) = t + 0x548;
    *W(t + 12) = t + 0x788;
    *W(t + 28) = t + 0x9F0;
    *W(t + 36) = t + 0x9FC;
    for (int i = 0; i < 8; i++) c->r[16 + i] = sv[i];
    c->r[30] = sv[8];
    c->r[31] = ra;
    c->r[29] += 0x40;
}

#include "../object/step.h"

void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886DB2C(Cpu *c);

static void call1(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void enter(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static int ended(gaddr o) { return S8(o + 75) < 0; }

/* Ended: standing; else 0x0886DB2C and ticked. */
static void end_db2c(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter(c, o, sv);
    if (ended(o)) call1(c, o, f_0886469C, b1);
    else { call1(c, o, f_0886DB2C, b2); call1(c, o, f_08861848, b3); }
    leave(c, sv);
}

SFA_FUNC(089A415C, move_end_or_db2c_415c) { end_db2c(c, 0x089A417Cu, 0x089A418Cu, 0x089A4194u); }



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

SFA_FUNC(0894EC2C, count_82_mark_0894EC2C) { count_82_then_mark(c, 0x092E1228u, 11, f_08861848, 0x0894EC7Cu); }



SFA_FUNC(0894EAFC, step_0894EAFC) { run_step(c, *B(ARG(0) + 6), 0x08A7E710u, 5, 0x0894EB24u); }

SFA_FUNC(0894EE78, step_0894EE78) { run_step(c, *B(ARG(0) + 7), 0x08A7E730u, 5, 0x0894EEA0u); }

SFA_FUNC(08995F9C, step_08995F9C) { run_step(c, *B(ARG(0) + 7), 0x08A98874u, 5, 0x08995FC4u); }

SFA_FUNC(089964D8, step_089964D8) { run_step(c, *B(ARG(0) + 7), 0x08A988E8u, 5, 0x08996500u); }

