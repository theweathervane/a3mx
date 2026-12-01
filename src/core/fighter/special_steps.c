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
    ARG(1) = 1;
    ARG(2) = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + step) = 1;
    *B(ARG(0) + 11) = (uint8_t)ARG(2);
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
    c->r[31] = *W(c->r[29] + 20);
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
    c->r[31] = *W(c->r[29] + 20);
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
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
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
    c->r[31] = *W(c->r[29] + 20);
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
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): v0 = 1 when bit 7 of its +386 is clear and 0x0886BF84 says so; then steps 1, 0, 7, 0,
 * +236 and +235 = 1, facing (+11) from +697, +123 cleared and 0x0886DBE8 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0894F644, unless_386_if_bf84_steps_dbe8) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    if ((int32_t)ARG(1) >= 0) {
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
            ARG(1) = (uint32_t)S8(c->r[16] + 697);
            *B(c->r[16] + 236) = 1;
            *B(c->r[16] + 235) = 1;
            *B(c->r[16] + 11) = (uint8_t)ARG(1);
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
    ARG(1) = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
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
            ARG(1) = 1;
            ARG(0) = (uint32_t)S8(c->r[16] + 697);
            *B(c->r[16] + 235) = 1;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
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
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): v0 = 1 when its +386 is not above zero and 0x0886C6EC says so; then steps 1, 0, 8, 0,
 * +236 = 6, +235 = 1, facing (+11) from +697 and 0x0886D3E0 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0894F978, unless_386_pos_if_c6ec_steps_d3e0) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    if ((int32_t)ARG(1) <= 0) {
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
            ARG(1) = 1;
            ARG(0) = (uint32_t)S8(c->r[16] + 697);
            *B(c->r[16] + 235) = 1;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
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
    ARG(1) = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    if (ARG(1) == 0) {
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
            ARG(1) = 1;
            ARG(0) = (uint32_t)S8(c->r[16] + 697);
            *B(c->r[16] + 235) = 1;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
            ARG(0) = c->r[16]; f_0886D2EC(c);
        }
    }
    c->r[2] = c->r[17];
    tail_s0_s1_tails457(c);
}

