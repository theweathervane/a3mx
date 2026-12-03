/* A fight's rounds as the fight task sees them: a round's end by its screen, the winner's gauge from the
 * computer's two choices, the count before the music's tempo changes, the way on to the next screen,
 * and a pause's start and end.
 *
 * (x, y) are the game and the battle records, as everywhere in the fight task. Calls set only the
 * arguments the PSP code sets.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../frames.h"
#include "../guest_mem.h"
#include "../select/slot_tables.h"

void rt_call_indirect(Cpu *c, uint32_t addr);
void f_088249A0(Cpu *c); void f_08826EC4(Cpu *c);
void f_088D5E44(Cpu *c);   /* (mode, 7): a person's fight */
void f_088284DC(Cpu *c);   /* (.., y, out, winner): the computer's first choice, six bytes */
void f_0882872C(Cpu *c);   /* (a, y, out, winner): its second choice */
void f_08809BC8(Cpu *c);   /* (n): the tempo's other way */
void f_08823304(Cpu *c); void f_0880A39C(Cpu *c);
void f_08812DDC(Cpu *c);   /* (list): its buffers freed */
void f_08821F9C(Cpu *c);
void f_08809FC8(Cpu *c);   /* the sound thread's bit 8 */
void f_088325DC(Cpu *c);   /* (x, y): back to the mode menu */
void f_08823338(Cpu *c);   /* (kind, n) */
void f_0882DD5C(Cpu *c);
void f_08809BE4(Cpu *c);   /* (n): the music's tempo */
void f_08809FE8(Cpu *c);   /* the sound thread's bit 0x10 set */
void f_088099D4(Cpu *c);   /* the callback tables reset */
void f_088D2B54(Cpu *c); void f_08822B88(Cpu *c); void f_0882DB4C(Cpu *c);
void f_0880A004(Cpu *c);   /* the sound thread's bit 0x10 cleared */
void f_0882E0D0(Cpu *c);
void f_089E0B64(Cpu *c);   /* (three colours) */
void f_0880AA74(Cpu *c);   /* fade out */

#define FIGHTER(n)     (0x092E3EA0u + (uint32_t)(n) * 0x498u)
#define F_VITALITY     112           /* s16 */
#define F_GAUGE_NEXT   420           /* s16: what the gauge starts the next fight with */
#define ROUND_ENDS     0x08A0E298u   /* by y + 59 */
#define CPU_CHOICE_2   0x08B01F2Cu   /* six bytes */

/* A few bytes of the PSP's stack for a callee to write into. */
static gaddr stack_take(Cpu *c, uint32_t n) { c->r[29] -= n; return c->r[29]; }
static void stack_give(Cpu *c, uint32_t n) { c->r[29] += n; }

/* The screen goes black with nothing let through. */
static void black(Cpu *c) { ARG(0) = 0xFF000000u; ARG(1) = 0xFF000000u; ARG(2) = 0xFF000000u; f_089E0B64(c); }

/* (x, y): a round's end by its screen: 0x088249A0 with x's +38 at 1; nothing with +39 set; the screen's
   start (0x08826EC4) before the fight is over (y + 5), with x's +69 set, in mode 7, and for a person's
   fights below the eighth (y + 59); the others by ROUND_ENDS. */
SFA_FUNC(08826DE0, round_end_by_screen) {
    gaddr x = ARG(0), y = ARG(1);
    if (S8(x + 38) == 1) { ARG(0) = x; ARG(1) = y; f_088249A0(c); return; }
    if (S8(x + 39) != 0) return;
    if (S8(y + 5) == 0 || S8(x + 69) != 0 || S8(x + 114) == 7) { ARG(0) = x; ARG(1) = y; f_08826EC4(c); return; }
    ARG(0) = (uint32_t)(int32_t)S8(x + 114); ARG(1) = 7; f_088D5E44(c);
    int32_t n = S8(y + 59);
    if (RESULT != 0 && n < 8) { ARG(0) = x; ARG(1) = y; f_08826EC4(c); return; }
    uint32_t end = *W(ROUND_ENDS + ((uint32_t)n << 2));
    ARG(2) = end; ARG(0) = x; ARG(1) = y;
    rt_call_indirect(c, end);
}

/* The two digits of a choice's bytes +3 / +4, as one number. */
static uint32_t choice_word(gaddr out) { return ((((uint32_t)*B(out + 3) << 8) & 0xFFFF) | *B(out + 4)) & 0xFFFF; }

/* (a, y): once the fight is over without a draw, the winner gets the computer's first choice added to
   its vitality as the next fight's gauge (0x90 at most): a person always, the computer in modes 4 and
   5 unless its +337 has bit 1. In those modes its partner (fighter 1 or 2 by its +337) gets the same,
   with -1 kept as 0. The choice is written on the PSP's stack. */
SFA_FUNC(088283B0, winner_gauge_a) {
    gaddr y = ARG(1);
    if (S8(y + 5) == 0 || S8(y + 76) != 0) return;
    gaddr winner = *W(y + 112);
    if (S8(winner + 373) != 0) {
        int32_t mode = S8(y + 79);
        if ((mode != 4 && mode != 5) || (S8(winner + 337) & 2)) return;
    }
    gaddr out = stack_take(c, 0x30) + 16;
    ARG(1) = y; ARG(2) = out; ARG(3) = winner; f_088284DC(c);
    uint32_t v = choice_word(out);
    int32_t t = (int16_t)((uint32_t)(int32_t)S16(winner + F_VITALITY) + v);
    *H(winner + F_GAUGE_NEXT) = (uint16_t)(t < 144 ? t : 0x90);
    int32_t mode = S8(y + 79);
    if (mode == 4 || mode == 5) {
        gaddr other = S8(winner + 337) != 0 ? FIGHTER(0) : FIGHTER(1);
        int32_t u = (int16_t)((uint32_t)(int32_t)S16(other + F_VITALITY) + v);
        if (u >= 144) u = 0x90;
        else if (u == -1) u = 0;
        *H(other + F_GAUGE_NEXT) = (uint16_t)u;
    }
    stack_give(c, 0x30);
}

/* (a, y): without a draw, the winner gets the computer's second choice added to its vitality as the
   next fight's gauge, read as two decimal digits, 0x90 at most; unless its +441 is set its +422 takes
   its gauge (+366). */
SFA_FUNC(08828674, winner_gauge_b) {
    uint32_t a = ARG(0);
    gaddr y = ARG(1);
    if (S8(y + 76) != 0) return;
    gaddr winner = *W(y + 112);
    ARG(0) = a; ARG(1) = y; ARG(2) = CPU_CHOICE_2; ARG(3) = winner; f_0882872C(c);
    uint32_t v = choice_word(CPU_CHOICE_2);
    uint32_t t = ((v >> 4) * 10 + (v & 0xF) + (uint32_t)(int32_t)S16(winner + F_VITALITY)) & 0xFFFF;
    if ((int32_t)t >= 144) t = 0x90;
    *H(winner + F_GAUGE_NEXT) = (uint16_t)t;
    if (S8(winner + 441) == 0) *H(winner + 422) = (uint16_t)S16(winner + 366);
}

/* (.., y): y's +36 counts down, and at 0 the tempo's other way goes to 0x1E. */
SFA_FUNC(088288B8, count_36_then_tempo) {
    gaddr y = ARG(1);
    int32_t t = S8(y + 36) - 1;
    *B(y + 36) = (uint8_t)t;
    if ((int8_t)t == 0) { ARG(0) = 0x1E; f_08809BC8(c); }
}

/* (x, y): 0x08823304 and 0x0880A39C; then with y's +159 set the fight is left for the next screen:
   list 0x12 freed, x's +2 on with +4 cleared, y's +105 from 0x08A058E1, the fight's flags and the four
   fighters' +1 cleared, and 0x08821F9C. Without it the sound thread's bit 8 and back to the mode
   menu. */
SFA_FUNC(088307A0, fight_to_next_screen) {
    gaddr x = ARG(0), y = ARG(1);
    f_08823304(c);
    f_0880A39C(c);
    if (S8(y + 159) == 0) {
        f_08809FC8(c);
        ARG(0) = x; ARG(1) = y; f_088325DC(c);
        return;
    }
    ARG(0) = 0x12; f_08812DDC(c);
    *H(x + 4) = 0;
    *H(x + 2) = (uint16_t)(*H(x + 2) + 1);
    *B(y + 105) = (uint8_t)S8(0x08A058A0u + 65);
    *B(x + 56) = 1;
    *B(y + 59) = 0;
    *B(y + 45) = 0;
    *B(y + 36) = 0;
    *B(y + 15) = 0;
    *B(x + 125) = 0;
    *B(x + 190) = 1;
    for (int i = 3; i >= 0; i--) *B(FIGHTER(i) + 1) = 0;
    ARG(0) = FIGHTER(0); ARG(1) = 1; f_08821F9C(c);
}

/* (a, .., p): a pause starts: p's first byte on, its +1 .. +3 and +8 cleared and +10 set. With both
   0x08823338 (3, 0) and (3, 1) agreeing: 0x0882DD5C, the music's tempo 0x1E, the sound thread's bit
   0x10, the callback tables reset and 0x088D2B54. Otherwise it is called off: p's first byte and +10,
   a's +89 and the word at 0x08B01F4E cleared. */
SFA_FUNC(08834A04, pause_start) {
    gaddr a = ARG(0), p = ARG(2);
    *B(p) = (uint8_t)(*B(p) + 1);
    *B(p + 3) = 0; *B(p + 2) = 0; *B(p + 1) = 0;
    *B(p + 8) = 0;
    *B(p + 10) = 1;
    int ok = 0;
    ARG(0) = 3; ARG(1) = 0; f_08823338(c);
    if (RESULT != 0) { ARG(0) = 3; ARG(1) = 1; f_08823338(c); ok = RESULT != 0; }
    if (!ok) {
        *B(p) = 0;
        *B(p + 10) = 0;
        *B(a + 89) = 0;
        *H(0x08B01F4Eu) = 0;
        return;
    }
    f_0882DD5C(c);
    ARG(0) = 0x1E; f_08809BE4(c);
    f_08809FE8(c);
    f_088099D4(c);
    f_088D2B54(c);
}

/* (a, .., p): a pause ends: 0x08822B88, p's +10 and a's +89 cleared, 0x0882DB4C, the sound thread's
   bit 0x10 cleared and the tempo's other way at 0x1E. */
SFA_FUNC(08834FA4, pause_end) {
    gaddr a = ARG(0), p = ARG(2);
    f_08822B88(c);
    *B(p + 10) = 0;
    *B(a + 89) = 0;
    f_0882DB4C(c);
    f_0880A004(c);
    ARG(0) = 0x1E; f_08809BC8(c);
}

/* (x): x's +4 on, the sound thread's bit 8, the callback tables reset, 0x0882E0D0, the screen black and
   a fade out. */
SFA_FUNC(088BE0CC, step_on_and_black) {
    gaddr x = ARG(0);
    *H(x + 4) = (uint16_t)(*H(x + 4) + 1);
    ARG(1) = *H(x + 4);
    f_08809FC8(c);
    f_088099D4(c);
    f_0882E0D0(c);
    black(c);
    f_0880AA74(c);
}

/* ---- the round's judge, and a side's place for the next fight --------------------------------- */

void f_08821F58(Cpu *c);   /* (n): the screen's set-up */
void f_08828C30(Cpu *c);
void f_088261E0(Cpu *c);   /* (x, y): who won, 0 for none yet, 3 for a draw */
void f_08828184(Cpu *c);   /* (x, y): time up, the leader on vitality wins */
void f_08825C08(Cpu *c); void f_08825C88(Cpu *c); void f_08825D08(Cpu *c); void f_08833068(Cpu *c);
void f_088259E8(Cpu *c);   /* (x, y): a round's end for the fights through lists */
void f_08826148(Cpu *c);   /* (y, &winner, &loser) */
void f_08829D70(Cpu *c);   /* (x, y, winner, loser): a round's end */
void f_0883311C(Cpu *c); void f_0882659C(Cpu *c); void f_08826424(Cpu *c); void f_08836F24(Cpu *c);
void f_0882EACC(Cpu *c);   /* (x, y): a new list */

#define NET_STATE      0x09523980u   /* +41 the round's winner, +52 the line-up, for the link */
#define Y_WINNER       112
#define Y_LOSER        116
#define F_GONE         1172

/* (x, y): the round's judge, every frame of a fight (not in mode 2). With x's +38 = 1 the round is
   called off: +38, y's +14 and x's +72 = -1, y's +15 and +45 cleared, and the screen's set-up (-1).
   Otherwise, unless x's +39 is set: 0x08828C30, and 0x088261E0 says who won (kept at y + 12). With no
   winner yet (and x's +89 clear) the clock (y + 9 seconds, y + 10 frames of 60) runs unless it is off
   (x + 47 = 3) or the fight is held (y + 36, + 37), and at 0 time is up (y + 13 = -1) and whoever
   leads on vitality wins; mode 7 runs the partners' frame and 0x08825C88, mode 0x12 0x08825D08, and
   x's +146 0x08833068. With a winner (1, 2, or 3 for a draw): a draw clears y's +36 and sets +76; the
   fights through lists (y + 155) have their own round's end; the others take the winner and loser
   from 0x08826148 (written on the PSP's stack): a draw keeps them at y + 112 / + 116 with +1172
   cleared, a win runs the round's end; then 0x0883311C and 0x0882659C. The winner and the line-up go
   to the link (+41, +52), 0x08826424 runs, and without time up y's +28 .. +30 are 0x3C, 3, 3. Then the
   next phase: x's +6 on and +8 cleared, y's +14 and +7 and x's +43 set, x's +72 = -1, y's +45 and the
   four fighters' +237 cleared, and 0x08836F24. */
SFA_FUNC(08829A90, round_judge) {
    gaddr x = ARG(0), y = ARG(1);
    if (S8(x + 114) == 2) return;
    if (S8(x + 38) == 1) {
        *B(x + 38) = 0xFF;
        *B(y + 14) = 0xFF;
        *B(x + 72) = 0xFF;
        *B(y + 15) = 0;
        *B(y + 45) = 0;
        ARG(0) = 0xFFFFFFFFu; f_08821F58(c);
        return;
    }
    if (S8(x + 39) != 0) return;
    ARG(0) = x; ARG(1) = y; f_08828C30(c);
    ARG(0) = x; ARG(1) = y; f_088261E0(c);
    *B(y + 12) = (uint8_t)RESULT;
    if ((int8_t)RESULT == 0) {
        if (S8(x + 89) != 0) return;
        if (S8(x + 47) != 3 && (S8(y + 37) | S8(y + 36)) == 0) {
            int32_t frames = S8(y + 10) - 1;
            *B(y + 10) = (uint8_t)frames;
            if ((int8_t)frames == 0) {
                int32_t seconds = S8(y + 9) - 1;
                *B(y + 10) = 0x3B;
                *B(y + 9) = (uint8_t)seconds;
                if ((int8_t)seconds < 0) {
                    *B(y + 9) = 0;
                    *B(y + 13) = 0xFF;
                    ARG(0) = x; ARG(1) = y; f_08828184(c);
                }
            }
        }
        if (S8(x + 114) == 7) { ARG(0) = x; ARG(1) = y; f_08825C08(c); f_08825C88(c); }
        if (S8(x + 114) == 0x12) { ARG(0) = 0x12; f_08825D08(c); }
        if (S8(x + 146) != 0) { ARG(0) = x; ARG(1) = y; f_08833068(c); }
    }
    int32_t won = S8(y + 12);
    if (won == 0) return;
    int32_t lists = S8(y + 155);
    if (won == 3 && lists != 0) { *B(y + 36) = 0; *B(y + 76) = 1; }
    if (lists != 0) { ARG(0) = x; ARG(1) = y; f_088259E8(c); }
    else {
        gaddr pair = stack_take(c, 0x30) + 16;
        if (won == 3) { *B(y + 36) = 0; *B(y + 76) = 1; }
        ARG(0) = y; ARG(1) = pair; ARG(2) = pair + 4; f_08826148(c);
        gaddr winner = *W(pair), loser = *W(pair + 4);
        if (won == 3) {
            *W(y + Y_WINNER) = winner; *W(y + Y_LOSER) = loser;
            *B(winner + F_GONE) = 0;
            *B(*W(pair + 4) + F_GONE) = 0;
        } else {
            ARG(2) = winner; ARG(3) = loser;
            ARG(0) = x; ARG(1) = y; f_08829D70(c);
        }
        stack_give(c, 0x30);
        ARG(0) = y; f_0883311C(c);
        ARG(0) = x; ARG(1) = y; f_0882659C(c);
    }
    *B(NET_STATE + 41) = (uint8_t)S8(y + 12);
    *H(NET_STATE + 52) = (uint16_t)S16(y + 56);
    ARG(0) = x; ARG(1) = y; f_08826424(c);
    if (S8(y + 13) == 0) { *B(y + 28) = 0x3C; *B(y + 29) = 3; *B(y + 30) = 3; }
    uint16_t phase = *H(x + 6);
    *H(x + 8) = 0;
    *H(x + 6) = (uint16_t)(phase + 1);
    *B(y + 14) = 1;
    *B(x + 43) = 1;
    *B(x + 72) = 0xFF;
    *B(y + 7) = 1;
    *B(y + 45) = 0;
    for (int i = 0; i < 4; i++) *B(FIGHTER(i) + 237) = 0;
    ARG(0) = FIGHTER(3); f_08836F24(c);
}

/* (x, y, fighter): a side's place for the next fight. In modes 7 and 8 (y + 79), once the list is
   through (y + 20 has reached y + 72), the fighter's +400 and +404 cleared, a new list made and y's +20
   starting over at -1; in the other modes y's +48 is the fighter's side. */
SFA_FUNC(0882F194, side_next_fight) {
    gaddr x = ARG(0), y = ARG(1), fighter = ARG(2);
    int32_t mode = S8(y + 79);
    if (mode != 7 && mode != 8) { *B(y + 48) = (uint8_t)S8(fighter + 337); return; }
    if (S16(y + 20) < S16(y + 72)) return;
    *H(fighter + 404) = 0;
    *W(fighter + 400) = 0;
    ARG(0) = x; ARG(1) = y; f_0882EACC(c);
    *H(y + 20) = 0xFFFF;
}

/* ---- the frame's end while the fight waits, the continue screen and a challenger ---------------- */

void f_088054F0(Cpu *c);   /* (n): a plain frame's end */
void f_0880509C(Cpu *c);
void f_088347B4(Cpu *c);   /* (fighter, how) */
void f_08834604(Cpu *c);   /* (x, y, fighter): whether it came in */
void f_0882E264(Cpu *c); void f_08833DDC(Cpu *c); void f_08834298(Cpu *c); void f_08834150(Cpu *c);
void f_088E3604(Cpu *c); void f_08822600(Cpu *c); void f_088D63E8(Cpu *c); void f_0882E380(Cpu *c);
void f_08823BEC(Cpu *c); void f_08821FC8(Cpu *c); void f_08837690(Cpu *c); void f_0883771C(Cpu *c);
void f_0880B6CC(Cpu *c); void f_08819144(Cpu *c);
void f_0883B800(Cpu *c);   /* (x, y): whether a challenger comes in */
void f_0880ABD4(Cpu *c);   /* fade in */
void f_08813770(Cpu *c); void f_08814384(Cpu *c); void f_089DEBE8(Cpu *c);

#define GAME           0x08E75910u
#define BATTLE         0x092E1228u

/* (x, y): the frame's end: a plain one while x's +36 is set and y's +23 is not, 0x0880509C otherwise. */
SFA_FUNC(0882362C, frame_end_by_wait) {
    gaddr y = ARG(1);
    int32_t wait = S8(ARG(0) + 36);
    ARG(0) = (uint32_t)wait;
    if (wait != 0 && S8(y + 23) == 0) { ARG(0) = 1; f_088054F0(c); return; }
    if (wait != 0) ARG(0) = (uint32_t)(int32_t)S8(y + 23);
    f_0880509C(c);
}

/* (x, y, fighter): a fighter waiting to come in. While anything holds the screen (y's +4, +6 and +70,
   x's +40 and +43) its +412 is cleared. The first free frame marks +341 and 0x088347B4 (1) runs.
   Afterwards 0x088347B4 with 1 (with x's +32 bit 0x20: the fighter's +360, 0 when that is 1), and when
   0x08834604 says it came in: its +340 on, its counters cleared, +448 its side, +449 = 2,
   0x0882E264 (0) and 0x08833DDC. */
SFA_FUNC(08833C8C, fighter_waiting_in) {
    gaddr x = ARG(0), y = ARG(1), fighter = ARG(2);
    int32_t busy = S8(y + 4) | S8(y + 6) | S8(x + 40) | S8(y + 70) | S8(x + 43);
    if (busy != 0) { *B(fighter + 412) = 0; return; }
    if (S8(fighter + 341) == 0) { *B(fighter + 341) = 1; ARG(0) = fighter; ARG(1) = 1; f_088347B4(c); return; }
    uint32_t how = 1;
    if (*B(x + 32) & 0x20) {
        int32_t v = S8(fighter + 360);
        ARG(2) = 1;
        how = v == 1 ? 0 : ((uint32_t)v & 0xFFFF);
    }
    ARG(0) = fighter; ARG(1) = how; f_088347B4(c);
    ARG(0) = x; ARG(1) = y; ARG(2) = fighter; f_08834604(c);
    if (RESULT == 0) return;
    *B(fighter + 340) = (uint8_t)(S8(fighter + 340) + 1);
    *B(fighter + 450) = 0;
    *B(fighter + 429) = 0;
    *H(fighter + 404) = 0;
    *W(fighter + 400) = 0;
    *B(fighter + 361) = 0;
    *B(fighter + 411) = 0;
    *B(fighter + 407) = 0;
    *W(fighter + 352) = 0;
    *B(fighter + 341) = 0;
    *B(fighter + 448) = (uint8_t)S8(fighter + 337);
    *B(fighter + 449) = 2;
    ARG(0) = 0; f_0882E264(c);
    ARG(0) = x; ARG(1) = y; ARG(2) = fighter; f_08833DDC(c);
}

/* (x, y, fighter): 0x08834298, then by 0x08834604: 0 leaves it to 0x08834150; otherwise the fighter
   comes back: its side's bit of x's +42 cleared, +340 = 2, +341 cleared, +407 and +350 set, its
   comebacks (+361) counted, and unless that stood at 99 its +352 on, wrapping at 100 (its partner's
   too in mode 0xF); then 0x08833DDC. */
SFA_FUNC(0883402C, fighter_comes_back) {
    gaddr x = ARG(0), y = ARG(1), fighter = ARG(2);
    f_08834298(c);
    ARG(0) = x; ARG(1) = y; ARG(2) = fighter; f_08834604(c);
    if (RESULT == 0) { ARG(0) = x; ARG(1) = y; ARG(2) = fighter; f_08834150(c); return; }
    uint32_t bit = 1u << ((uint32_t)S8(fighter + 337) & 31);
    *B(x + 42) = (uint8_t)((uint32_t)(int32_t)S8(x + 42) & (0xFF - bit));
    *B(fighter + 340) = 2;
    *B(fighter + 341) = 0;
    *B(fighter + 407) = 1;
    *H(fighter + 350) = 1;
    int32_t times = S8(fighter + 361);
    *B(fighter + 361) = (uint8_t)(times + 1);
    if (times != 0x63) {
        uint32_t w = *W(fighter + 352) + 1;
        int32_t mode = S8(GAME + 114);
        uint32_t wrapped = (uint32_t)((int32_t)w % 0x64);
        *W(fighter + 352) = w;
        if (mode == 0xF) {
            gaddr partner = *W(fighter + 1168);
            *W(fighter + 352) = wrapped;
            uint32_t w2 = *W(partner + 352) + 1;
            *W(partner + 352) = (uint32_t)((int32_t)w2 % 0x64);
            c->hi = *W(partner + 352);
        } else { *W(fighter + 352) = wrapped; c->hi = wrapped; }
    }
    ARG(0) = x; ARG(1) = y; ARG(2) = fighter; f_08833DDC(c);
}

/* (x, y): a screen's wait of 0x20 frames once 0x088E3604 agrees; when it is over x's +2 on with its
   counters cleared and +134 set, a person's fight gets 0x088D63E8, the fight is prepared (0x0882E380),
   x's +41 and +157 cleared, and 0x08823BEC and 0x08821FC8 run. The screen's two parts are drawn while
   it waits; 0x0880B6CC and 0x08819144 end every frame. */
SFA_FUNC(088944AC, screen_wait_then_fight) {
    uint32_t back = c->r[31];   /* the return address comes back as the PSP code leaves it */
    gaddr x = ARG(0), y = ARG(1);
    f_088E3604(c);
    if (RESULT != 0) {
        f_08822600(c);
        if (*H(x + 6) == 0) { *H(x + 6) = 1; *H(x + 18) = 0x20; }
        int32_t t = S16(x + 18) - 1;
        *H(x + 18) = (uint16_t)t;
        if ((int16_t)t == 0) {
            *H(x + 2) = (uint16_t)(*H(x + 2) + 1);
            *B(x + 56) = 0;
            *H(x + 22) = 0; *H(x + 20) = 0; *H(x + 18) = 0; *H(x + 10) = 0;
            *H(x + 8) = 0; *H(x + 6) = 0; *H(x + 4) = 0;
            *B(x + 134) = 1;
            ARG(0) = 0; ARG(1) = 1; f_088D5E44(c);
            if (RESULT != 0) { ARG(0) = y; f_088D63E8(c); }
            ARG(0) = x; ARG(1) = BATTLE; f_0882E380(c);
            *B(x + 41) = 0;
            ARG(0) = GAME; ARG(1) = y; f_08823BEC(c);
            f_08821FC8(c);
            *B(x + 157) = 0;
        }
        f_08837690(c);
        f_0883771C(c);
    }
    f_0880B6CC(c);
    f_08819144(c);
    c->r[31] = back;
}

/* (x, y): unless x's +93 is set, the byte at 0x092E891B is cleared and x's step (+4) is chosen by the
   mode: where a challenger may come in (mode 7 in the kinds 1, 2, 3 and 6 of y's +79, modes 0x11 and
   0x12, mode 9 with x's +191 set) step 9 when one does; else the next step in modes 7 and 0x12, and
   step 8 in the others. */
SFA_FUNC(088D1F9C, step_by_challenger) {
    gaddr x = ARG(0), y = ARG(1);
    if (S8(x + 93) != 0) return;
    *B(0x092E88A0u + 123) = 0;
    int32_t mode = S8(x + 114);
    int ask = 0, next = 0;
    if (mode == 7) {
        int32_t kind = S8(y + 79);
        next = 1;
        ask = kind == 1 || kind == 2 || kind == 3 || kind == 6;
    } else if (mode == 0x12) { ask = 1; next = 1; }
    else if (mode == 0x11) ask = 1;
    else if (mode == 9 && S8(x + 191) != 0) ask = 1;
    int came = 0;
    if (ask) { ARG(0) = x; ARG(1) = y; f_0883B800(c); came = RESULT != 0; }
    if (came) *H(x + 4) = 9;
    else if (next) *H(x + 4) = (uint16_t)(*H(x + 4) + 1);
    else *H(x + 4) = 8;
}

/* (x, y): with x's +93 set 0x089DEBE8. Otherwise a challenger coming in moves x's +4 on with 0xB4 at
   +18; without one 0x08813770 and 0x08814384 run and x's first word moves on with +4 and +18 cleared.
   Both clear +20 and end with 0x08821F9C and a fade in. */
SFA_FUNC(089DECE0, step_by_challenger_b) {
    uint32_t back = return_address(c);   /* the return address comes back as the PSP code leaves it */
    gaddr x = ARG(0), y = ARG(1);
    if (S8(x + 93) != 0) { ARG(0) = y; ARG(1) = y; f_089DEBE8(c); set_return_address(c, back); return; }
    ARG(0) = x; ARG(1) = y; f_0883B800(c);
    if (RESULT != 0) {
        *H(x + 4) = (uint16_t)(*H(x + 4) + 1);
        *H(x + 18) = 0xB4;
        *H(x + 20) = 0;
    } else {
        f_08813770(c);
        f_08814384(c);
        *H(x + 4) = 0;
        *H(x) = (uint16_t)(*H(x) + 1);
        *H(x + 18) = 0;
        *H(x + 20) = 0;
    }
    f_08821F9C(c);
    f_0880ABD4(c);
    set_return_address(c, back);
}

/* ---- a fight's frame while it can be left, a round's last frames, two tempo changes -------------- */

void f_08822F8C(Cpu *c);   /* (n, 0) */
void f_0888D5B0(Cpu *c); void f_08819A20(Cpu *c); void f_0884AE40(Cpu *c); void f_0881DF10(Cpu *c);
void f_0880AEE4(Cpu *c);
void f_08824AA0(Cpu *c); void f_08826A64(Cpu *c); void f_08826A14(Cpu *c);

#define FIGHT_DONE     (0x092E5100u + 15)   /* u8: bit 7 once the fight can be left */
#define Y_LAYOUT       56                   /* y + 56, s16: the line-up (BATTLE + 56) */

/* (x, y): a fight's frame while it can be left: once FIGHT_DONE (and x's +145 clear), x's +6 on, y's
   +37 = -1, 0x08821F9C, outside mode 2 0x08822F8C (2, or 3 past the first kind), the five clean-ups,
   and unless y's +104 is set the music's tempo 0xF0 and the byte at 0x092DA22B. Then 0x08837690 unless
   x's +145 is set, and 0x0880B6CC. */
SFA_FUNC(08824438, fight_leave) {
    gaddr x = ARG(0), y = ARG(1);
    if ((*B(FIGHT_DONE) & 0x80) && S8(x + 145) == 0) {
        uint32_t phase = (uint32_t)*H(x + 6) + 1;
        *H(x + 6) = (uint16_t)phase;
        *B(y + 37) = 0xFF;
        ARG(0) = phase; ARG(1) = 0xFFFFFFFFu; f_08821F9C(c);
        if (S8(x + 114) != 2) { ARG(0) = S8(y + 79) != 0 ? 3 : 2; ARG(1) = 0; f_08822F8C(c); }
        f_0888D5B0(c);
        f_08819A20(c);
        f_0884AE40(c);
        f_0881DF10(c);
        f_0880AEE4(c);
        if (S8(y + 104) == 0) { ARG(0) = 0xF0; f_08809BE4(c); *B(0x092DA1B0u + 123) = 1; }
    }
    if (S8(x + 145) == 0) f_08837690(c);
    f_0880B6CC(c);
}

/* (x, y): the music's tempo 0x96, then 0x08824AA0. */
SFA_FUNC(088250F0, tempo_96_then_24aa0) {
    gaddr x = ARG(0), y = ARG(1);
    ARG(0) = 0x96; f_08809BE4(c);
    ARG(0) = x; ARG(1) = y; f_08824AA0(c);
}

/* (x, y): a round's last frames. On the deciding round (y's +2 at twice +8 less one), with the fight
   over or in the fights through lists, the music's tempo goes to 0x12C. Unless y's +70 or x's +50 or
   +69 is set, x's +43 and +72 are cleared. Then one of two endings: 0x08826A64 after a draw, for the
   second side's winner in line-up 3, and for a computer winner when 0x088D5E44 says 0; 0x08826A14 for
   the others. */
SFA_FUNC(088268D4, round_last_frames) {
    gaddr x = ARG(0), y = ARG(1);
    gaddr winner = *W(y + Y_WINNER);
    int32_t last = (S8(y + 8) << 1) - 1;
    if (S16(y + 2) == last || S8(y + 5) != 0 || S8(y + 155) != 0) { ARG(0) = 0x12C; f_08809BE4(c); }
    if (S8(y + 70) == 0 && S8(x + 50) == 0 && S8(x + 69) == 0) { *B(x + 43) = 0; *B(x + 72) = 0; }
    GuestFunc ending;
    if (S8(y + 76) != 0) ending = f_08826A64;
    else if (S16(y + Y_LAYOUT) == 3) ending = (S8(winner + 337) & 2) ? f_08826A64 : f_08826A14;
    else {
        ARG(0) = (uint32_t)(int32_t)S16(y + Y_LAYOUT); ARG(1) = 3; f_088D5E44(c);
        if (RESULT != 0) ending = f_08826A14;
        else ending = S8(winner + 373) != 0 ? f_08826A64 : f_08826A14;
    }
    ARG(0) = x; ARG(1) = y; ending(c);
}

/* (x): a countdown at x + 16: the music's tempo goes to 0x1E when it stands at 0x3C, it counts down,
   and below 0 x's +4 moves on with +6 cleared. */
SFA_FUNC(088BC0E4, countdown_with_tempo) {
    gaddr x = ARG(0);
    if (S16(x + 16) == 0x3C) { ARG(0) = 0x1E; f_08809BE4(c); }
    int32_t t = S16(x + 16) - 1;
    *H(x + 16) = (uint16_t)t;
    if ((int16_t)t < 0) {
        uint16_t step = *H(x + 4);
        *H(x + 6) = 0;
        *H(x + 4) = (uint16_t)(step + 1);
    }
}

/* ---- the next opponent a list allows ------------------------------------------------------------ */

void f_08830384(Cpu *c);   /* (character, d): whether it is held back */
void f_0882FC2C(Cpu *c);   /* (a, b, d, character) */
void f_08831A78(Cpu *c);   /* (b, character) */

#define OPPONENT_LIST  0x09517988u   /* the characters in order */
#define OPPONENT_CHOICES 0x095179B0u /* their choices */
#define Y_LIST_AT      20            /* s16: the place in the list */
#define Y_LIST_LENGTH  72            /* s16 */

/* (a, b, d, fighter): the first opponent on the list that 0x08830384 does not hold back (with d), up
   to the list's length; its place is kept at b + 20. Within the list it becomes the fighter's
   character and choice: the given fighter, or with a line-up (b + 56) the first fighter of a's side
   (+57). Then in mode 7 0x08831A78 with the character, else 0x0882FC2C. */
SFA_FUNC(0882FEB8, first_free_opponent) {
    gaddr a = ARG(0), b = ARG(1);
    uint32_t d = ARG(2);
    gaddr fighter = ARG(3);
    *H(b + Y_LIST_AT) = 0xFFFF;
    int32_t at = -1, length;
    uint32_t character;
    for (;;) {
        at += 1;
        character = *B(OPPONENT_LIST + (uint32_t)at);
        ARG(0) = *B(OPPONENT_LIST + (uint32_t)at); ARG(1) = d; f_08830384(c);
        length = S16(b + Y_LIST_LENGTH);
        if (RESULT == 0 || at >= length) break;
    }
    *H(b + Y_LIST_AT) = (uint16_t)at;
    if (at > length) return;
    if (S16(b + Y_LAYOUT) != 0) fighter = (S8(a + 57) & 1) ? FIGHTER(1) : FIGHTER(0);
    *B(fighter + 338) = (uint8_t)character;
    *B(fighter + 386) = *B(OPPONENT_CHOICES + (uint32_t)at);
    if (S8(a + 114) == 7) { ARG(0) = b; ARG(1) = (uint32_t)(int32_t)S8(fighter + 338); f_08831A78(c); }
    else { ARG(3) = character; ARG(0) = a; ARG(1) = b; ARG(2) = d; f_0882FC2C(c); }
}

/* ---- which team is fighting, a fighter beaten with a partner left ---------------------------------- */


void f_088A05B4(Cpu *c);   /* (-1): 1 when the team is already known */
void f_08834318(Cpu *c);   /* (x, y, fighter) */
void f_0883402C(Cpu *c);   /* (x, y, fighter): coming back */

#define TEAMS          0x08A0E024u   /* fourteen teams: four pads each, -1 for none */
#define B_TEAM         154           /* s8 */
#define F_PAD          775           /* s8 */

/* Which of the fourteen teams is fighting: BATTLE + 154 when 0x088A05B4 says it is known; else the pads
   of the line-up's fighters (line-up 1: the first player, then the two partners; line-up 2: the two
   partners, then the second player; a partner on pad 2 goes after the other one) looked up in TEAMS.
   The team's number, 0 when none fits. */
SFA_FUNC(08820EB4, cpu_team_number) {
    ARG(0) = 0xFFFFFFFFu; f_088A05B4(c);
    if (RESULT != 0) { RETURN((uint32_t)(int32_t)S8(BATTLE + B_TEAM)); return; }
    int8_t pads[4] = { -1, -1, -1, -1 };
    int32_t lineup = S16(BATTLE + Y_LAYOUT);
    int8_t a = (int8_t)S8(fighter_at(2) + F_PAD), b = (int8_t)S8(fighter_at(3) + F_PAD);
    int8_t first = a == 2 ? b : a, second = b == 2 ? a : b;
    if (lineup == 1) { pads[0] = (int8_t)S8(fighter_at(0) + F_PAD); pads[1] = first; pads[2] = second; }
    else if (lineup == 2) { pads[0] = first; pads[1] = second; pads[2] = (int8_t)S8(fighter_at(1) + F_PAD); }
    for (uint32_t i = 0; i < 0xE; i++) {
        int same = 1;
        for (uint32_t j = 0; j < 4 && same; j++) same = S8(TEAMS + i * 4 + j) == pads[j];
        if (same) { RETURN(i); return; }
    }
    RETURN(0);
}

/* (x, y, fighter): a fighter is beaten: its side's bit of x's +42 set. With y's +70 or +6 set or
   without y's +31, 0x08834318 takes it; else its first frame starts its wait (+341 set, +346 = 0x7F,
   +348 = 9, +350 = 1, +412 cleared) and the later ones are its coming back (0x0883402C). */
SFA_FUNC(08833F74, fighter_beaten) {
    gaddr x = ARG(0), y = ARG(1), fighter = ARG(2);
    *B(x + 42) = (uint8_t)((uint32_t)(int32_t)S8(x + 42) | (1u << ((uint32_t)S8(fighter + 337) & 31)));
    ARG(3) = fighter;
    if (S8(y + 70) != 0 || S8(y + 6) != 0 || S8(y + 31) == 0) { f_08834318(c); return; }
    if (S8(fighter + 341) != 0) { f_0883402C(c); return; }
    *B(fighter + 341) = 1;
    *H(fighter + 346) = 0x7F; *H(fighter + 348) = 9; *H(fighter + 350) = 1;
    *B(fighter + 412) = 0;
}

/* ---- a round's start once everyone is ready -------------------------------------------------------- */

void f_08857A3C(Cpu *c); void f_0881F6A0(Cpu *c);
void f_0887C708(Cpu *c);   /* the sound thread restarted */
void f_08825588(Cpu *c);   /* the partners paired */
void f_0882581C(Cpu *c);   /* (x, y) */

#define READY_LEVEL    0x095176F2u   /* s8: 2 once everything is loaded */
#define LAYERS         { 0x092E8800u, 0x092E88A0u, 0x092E8940u }   /* the three screen layers */

/* (x, y): once y's +44 is 6 and everything is loaded: x's +6 on with +8 and +10 cleared, y's +44 and
   +14 cleared and +45 set, the three layers on, the four fighters' +372 and +415 cleared, 0x08857A3C
   and 0x0881F6A0, the sound thread restarted for a first round (y + 2) or in the fights through lists
   (y + 155) unless y's +63; where partners fight they are paired, BATTLE + 154 = 6 or 7 by the side
   (x + 53), and in mode 0x13 the team that is fighting. 0x0882581C (x, y) ends every call. */
SFA_FUNC(0882565C, round_start_when_ready) {
    gaddr x = ARG(0), y = ARG(1);
    uint32_t back = c->r[31];   /* a task step: the caller's return address is kept */
    if (S8(y + 44) == 6 && S8(READY_LEVEL) >= 2) {
        *H(x + 10) = 0;
        *H(x + 6) = (uint16_t)(*H(x + 6) + 1);
        *H(x + 8) = 0;
        *B(y + 44) = 0; *B(y + 14) = 0; *B(y + 45) = 1;
        static const uint32_t layers[3] = LAYERS;
        for (int i = 0; i < 3; i++) *B(layers[i]) = 1;
        for (uint32_t side = 0; side < 4; side++) { *B(fighter_at(side) + 372) = 0; *B(fighter_at(side) + 415) = 0; }
        ARG(0) = fighter_at(3); ARG(1) = fighter_at(2); ARG(2) = fighter_at(1); ARG(3) = fighter_at(0);
        f_08857A3C(c);
        f_0881F6A0(c);
        if (S16(y + 2) == 0 || (S8(y + 155) != 0 && S8(y + 63) == 0)) f_0887C708(c);
        int32_t mode = S8(x + 114);
        if (mode == 0xF || (mode == 7 && S8(y + 79) == 5) || (mode == 0x10 && S8(y + 159) == 3)) {
            f_08825588(c);
            *B(BATTLE + B_TEAM) = (S8(x + 53) & 1) ? 6 : 7;
        } else if (mode == 0x13) {
            f_08825588(c);
            f_08820EB4(c);
            *B(BATTLE + B_TEAM) = (uint8_t)RESULT;
        }
    }
    ARG(0) = x; ARG(1) = y; f_0882581C(c);
    c->r[31] = back;
}

void f_088268D4(Cpu *c);   /* (x, y): a round's last frames */

#define ROUND_END_SIDE 0x08A0E280u   /* s8 by the line-up: the side whose round's end it is */

/* (x, y): a round's last frames once y's +44 is 4 and its +11 is the side ROUND_END_SIDE names for the
   line-up. */
SFA_FUNC(0882687C, round_last_frames_for_kind) {
    gaddr y = ARG(1);
    if (S8(y + 44) == 4 && S8(y + 11) == S8(ROUND_END_SIDE + (uint32_t)(int32_t)S16(y + Y_LAYOUT))) f_088268D4(c);
}

/* ---- the computer's choice for a stage ------------------------------------------------------------- */

void f_08821368(Cpu *c);   /* (): a random number */

#define CPU_CHOICE     0x095179D8u   /* the record of the last choice */
#define PAIR_COUNT     (0x095179E0u + 4)   /* a word */

/* The end both choices share: the third byte by the fighter's +357 (15 at most) from `table`, then the
   sum of the three into the record's +4 and, high byte first, out's +3 and +4. */
static void choice_sum(gaddr out, gaddr fighter, gaddr table) {
    int32_t level = S8(fighter + 357);
    if (level >= 15) level = 0xF;
    int32_t v = S8(table + (uint32_t)level);
    *B(CPU_CHOICE + 2) = (uint8_t)v;
    *B(out + 2) = (uint8_t)v;
    uint32_t sum = (uint32_t)*B(out) + *B(out + 1) + *B(out + 2);
    *H(CPU_CHOICE + 4) = (uint16_t)sum;
    *B(out + 3) = (uint8_t)((sum & 0xFFFF) >> 8);
    *B(out + 4) = (uint8_t)sum;
}

/* (-, y, out, fighter): the computer's choice for the stage (y + 20), six bytes at out (kept in
   CPU_CHOICE too): one of 32 at random from the stage's row, plus the stage's entry and y's +9 for the
   first; the fifth 3 with y's +13, else the fighter's +248; the second by its low four bits; in mode 7
   the second grows by six times the pair count and the first is halved. */
SFA_FUNC(088284DC, cpu_choice_a) {
    gaddr y = ARG(1), out = ARG(2), fighter = ARG(3);
    int32_t row = S8(0x08A0E2FCu + (uint32_t)(int32_t)S16(y + 20));
    ARG(0) = (uint32_t)row; ARG(1) = 0x08A0E2FCu; f_08821368(c);
    *B(out + 1) = (uint8_t)S8(0x08A0E324u + ((uint32_t)row << 5) + (RESULT & 0x1F));
    uint32_t at = (uint32_t)*B(0x08A0E3E4u + (uint32_t)(int32_t)S16(y + 20)) + (uint32_t)(int32_t)S8(y + 9);
    *B(out) = (uint8_t)(*B(out + 1) + S8(0x08A0E405u + at));
    uint32_t fifth = S8(y + 13) != 0 ? 3 : *B(fighter + 248);
    *B(out + 5) = (uint8_t)fifth; *B(CPU_CHOICE + 3) = (uint8_t)fifth;
    *B(out + 1) = (uint8_t)S8(0x08A0E509u + (*B(out + 5) & 0xF));
    if (S8(y + 79) == 7) {
        *B(out + 1) = (uint8_t)(*B(out + 1) + *W(PAIR_COUNT) * 6);
        *B(out) = (uint8_t)(*B(out) >> 1);
    }
    *B(CPU_CHOICE) = *B(out);
    *B(CPU_CHOICE + 1) = *B(out + 1);
    choice_sum(out, fighter, 0x08A0E519u);
}

/* (-, y, out, fighter): the same from the tables at 0x08A0E529 on, with half the stage's entry and no
   mode 7. */
SFA_FUNC(0882872C, cpu_choice_b) {
    gaddr y = ARG(1), out = ARG(2), fighter = ARG(3);
    int32_t row = S8(0x08A0E529u + (uint32_t)(int32_t)S16(y + 20));
    ARG(0) = (uint32_t)row; ARG(1) = 0x08A0E529u; f_08821368(c);
    *B(out + 1) = (uint8_t)S8(0x08A0E549u + ((uint32_t)row << 5) + (RESULT & 0x1F));
    uint32_t at = (uint32_t)*B(0x08A0E609u + (uint32_t)(int32_t)S16(y + 20)) + (uint32_t)(int32_t)S8(y + 9);
    uint32_t first = (uint32_t)*B(out + 1) + (uint32_t)(S8(0x08A0E624u + at) / 2);
    *B(out) = (uint8_t)first; *B(CPU_CHOICE) = (uint8_t)first;
    uint32_t fifth = S8(y + 13) != 0 ? 3 : *B(fighter + 248);
    *B(out + 5) = (uint8_t)fifth; *B(CPU_CHOICE + 3) = (uint8_t)fifth;
    int32_t second = S8(0x08A0E728u + (*B(out + 5) & 0xF));
    *B(out + 1) = (uint8_t)second; *B(CPU_CHOICE + 1) = (uint8_t)second;
    choice_sum(out, fighter, 0x08A0E738u);
}

/* ---- a round's start by the kind of fight ---------------------------------------------------------- */

void f_088249A0(Cpu *c); void f_08825130(Cpu *c); void f_08824AC8(Cpu *c);
void f_088D5E44(Cpu *c);   /* (0): 1 in a network session */
void rt_call_indirect(Cpu *c, uint32_t addr);

#define ROUND_STARTS   0x08A0E1B0u   /* by y's +59 */
#define EDIT_940       (0x09517A78u + 940)   /* a word */

/* (x, y): with x's +38 = 1 0x088249A0; else unless x's +39: in the first mode (y + 79 = 0), or in a
   session with EDIT_940 set, the kind's own start (ROUND_STARTS by y's +59); otherwise kind 7
   0x08825130, the others 0x08824AC8. */
SFA_FUNC(088249CC, round_start_by_kind) {
    gaddr x = ARG(0), y = ARG(1);
    if (S8(x + 38) == 1) { CALL2(f_088249A0, x, y); return; }
    if (S8(x + 39) != 0) return;
    uint32_t session = CALL1(f_088D5E44, 0);
    int32_t kind = S8(y + 59);
    if ((session != 0 && *W(EDIT_940) != 0) || S8(y + 79) == 0) {
        uint32_t start = *W(ROUND_STARTS + (uint32_t)(kind << 2));
        ARG(0) = x; ARG(1) = y; ARG(2) = start;
        rt_call_indirect(c, start);
    } else if (kind == 7) CALL2(f_08825130, x, y);
    else CALL2(f_08824AC8, x, y);
}

/* ---- a round's end for the winner ------------------------------------------------------------------ */

void f_08826184(Cpu *c);   /* (b): the winner's partner */
void f_088261A0(Cpu *c);   /* (b): how it ended: bit 0 the partner won too, bit 1 no records */
void f_08825FF8(Cpu *c);   /* (a, b, winner, loser, partner): mode 7's own end */
void f_08830334(Cpu *c);   /* (character): its record's key */
void f_08830348(Cpu *c);   /* (winner, key): the win recorded */

#define F_HEALTH_112   112           /* s16: 0x90 full */
#define F_ID           337
#define F_CHARACTER    338
#define F_ROUNDS       374           /* s8 */
#define F_LOST         407
#define F_WINS         426           /* s16, 99 at most; kept at +451 */
#define F_RESULT       1172          /* s8: 1 won, -1 lost */
#define B_STANDING     64            /* BATTLE + 64, s8: who is still standing */

/* The wins (+426) one more, 99 at most, kept at +451 too. */
static void one_more_win(gaddr fighter) {
    int16_t wins = (int16_t)(S16(fighter + F_WINS) + 1);
    *H(fighter + F_WINS) = (uint16_t)(wins >= 100 ? 0x63 : wins);
    *B(fighter + 451) = (uint8_t)S16(fighter + F_WINS);
}

/* The winner's result recorded against the loser's character. */
static void record_win(Cpu *c, gaddr winner, gaddr loser) {
    uint32_t key = CALL1(f_08830334, (uint32_t)(int32_t)S8(loser + F_CHARACTER));
    CALL2(f_08830348, winner, key);
}

/* The list of opponents is through (b's +20 has reached +72, unless b's +85). */
static void list_done(gaddr a, gaddr b) {
    if (S8(b + 85) == 0 && S16(b + 20) == S16(b + 72)) { *B(b + 70) = 0xFF; *B(a + 72) = 0xFF; }
}

/* Mode 7's own end. */
static void mode_7_end(Cpu *c, gaddr a, gaddr b, gaddr winner, gaddr loser, gaddr partner) {
    ARG(0) = a; ARG(1) = b; ARG(2) = winner; ARG(3) = loser; ARG(4) = partner; f_08825FF8(c);
}

/* (a, b, fighter, fighter): a round's end. The winner is the one b's +12 names (odd: the first); its
   partner comes from 0x08826184. Winner and loser are kept (b + 112 / + 116, their characters at + 50
   / + 51) and marked won and lost.
   One on one: b's +83 says whether the winner kept full health, a person who lost is marked, the
   winner's rounds go up; with the rounds needed the fight is over (b + 5 = -1): in the first mode on
   the last stage b's +32 is set and, outside mode 0x12, b's +55 counted. Then with b's +61 the
   winner's wins and its +437 go up (99 at most) and the loser's are cleared; without it mode 0x12
   counts a win and ends the list when it is through; else a person who won: mode 7 its own end, the
   others the win recorded and the list ended when through.
   With partners: BATTLE + 64 says who is still standing (line-ups 1 and 2 with the winner on the far
   side: 2 when the second partner is down and the first up, 3 the other way; line-up 3 with the winner
   on the near side: 0 or 1 for the second or first player down while the other stands, the computer's
   counting as down in mode 0xF and 0x10 with BATTLE + 159 = 3). b's +83 cleared, and b + 50 the
   partner's character (line-up 3 when +64 is odd, the others when it is 3). Then 0x088261A0: bit 0
   clear, the partner lost with the loser (both marked); set, the partner won as well (its rounds up
   too). The rounds, the fight's end, the wins and the records follow as above: records only for the
   right line-up (not 3 when the partner lost, 3 when it won, where the partner also takes the
   winner's +400 and +404) and with bit 1 clear. */
SFA_FUNC(08829D70, round_end) {
    gaddr a = ARG(0), b = ARG(1), winner = ARG(2), loser = ARG(3);
    uint32_t first_won = (uint32_t)S8(b + 12) & 1;
    if (!first_won) { gaddr t = winner; winner = loser; loser = t; }
    ARG(4) = first_won;
    gaddr partner = CALL1(f_08826184, b);
    *W(b + 112) = winner; *W(b + 116) = loser;
    *B(b + 50) = (uint8_t)S8(winner + F_CHARACTER);
    *B(b + 51) = (uint8_t)S8(loser + F_CHARACTER);
    *B(winner + F_RESULT) = 1;
    *B(loser + F_RESULT) = 0xFF;
    int32_t lineup = S16(b + Y_LAYOUT);
    if (lineup == 0) {
        *B(b + 83) = S16(winner + F_HEALTH_112) == 0x90 ? 0xFF : 0;
        if (S8(loser + 373) == 0) *B(loser + F_LOST) = 0xFF;
        int8_t rounds = (int8_t)(S8(winner + F_ROUNDS) + 1);
        int32_t need = S8(b + 8);
        *B(winner + F_ROUNDS) = (uint8_t)rounds;
        if (rounds != need) return;
        *B(b + 5) = 0xFF;
        *B(b + 32) = 0;
        if (S8(b + 79) == 0 && need - 1 == S16(b + 2)) {
            *B(b + 32) = 0xFF;
            if (S8(a + 114) != 0x12) *B(b + 55) = (uint8_t)(S8(b + 55) + 1);
        }
        if (S8(b + 61) != 0) {
            int16_t wins = (int16_t)(S16(winner + F_WINS) + 1);
            *H(winner + F_WINS) = (uint16_t)(wins >= 100 ? 0x63 : wins);
            int8_t more = (int8_t)(S8(winner + 437) + 1);
            *B(winner + 437) = (uint8_t)(more >= 100 ? 0x63 : more);
            *B(winner + 451) = (uint8_t)S16(winner + F_WINS);
            *H(loser + F_WINS) = 0;
            return;
        }
        int32_t mode = S8(a + 114);
        if (mode == 0x12) {
            if (S16(b + 20) == S16(b + 72)) { *B(b + 70) = 0xFF; *B(a + 72) = 0xFF; }
            *H(winner + F_WINS) = (uint16_t)(S16(winner + F_WINS) + 1);
        } else if (S8(winner + 373) == 0) {
            if (mode == 7) mode_7_end(c, a, b, winner, loser, partner);
            else { record_win(c, winner, loser); list_done(a, b); }
        }
        return;
    }
    if (lineup == 1 || lineup == 2) {
        if (S8(winner + F_ID) & 2) {
            int32_t hp3 = S16(fighter_at(2) + F_HEALTH_112), hp4 = S16(fighter_at(3) + F_HEALTH_112);
            if (hp4 < 0 && hp3 >= 0) *B(BATTLE + B_STANDING) = 2;
            if (hp3 < 0 && hp4 >= 0) *B(BATTLE + B_STANDING) = 3;
        }
    } else if (lineup == 3 && !(S8(winner + F_ID) & 2)) {
        gaddr p1 = fighter_at(0), p2 = fighter_at(1);
        int32_t mode = S8(GAME + 114);
        if (mode == 0xF || (mode == 0x10 && S8(BATTLE + 159) == 3)) {
            if ((S8(p2 + 373) != 0 || S16(p2 + F_HEALTH_112) < 0) && S16(p1 + F_HEALTH_112) >= 0) *B(BATTLE + B_STANDING) = 0;
            if ((S8(p1 + 373) != 0 || S16(p1 + F_HEALTH_112) < 0) && S16(p2 + F_HEALTH_112) >= 0) *B(BATTLE + B_STANDING) = 1;
        } else {
            if (S16(p2 + F_HEALTH_112) < 0 && S16(p1 + F_HEALTH_112) >= 0) *B(BATTLE + B_STANDING) = 0;
            if (S16(p1 + F_HEALTH_112) < 0 && S16(p2 + F_HEALTH_112) >= 0) *B(BATTLE + B_STANDING) = 1;
        }
    }
    lineup = S16(b + Y_LAYOUT);
    *B(b + 83) = 0;
    int32_t standing = S8(b + 64);
    if (lineup == 3 ? (standing & 1) != 0 : standing == 3) *B(b + 50) = (uint8_t)S8(partner + F_CHARACTER);
    uint32_t how = CALL1(f_088261A0, b);
    int both = (how & 1) != 0;
    if (!both) {
        *B(loser + F_LOST) = 0xFF;
        *B(partner + F_LOST) = 0xFF;
        *B(partner + F_RESULT) = 0xFF;
        if (S16(winner + F_HEALTH_112) == 0x90) *B(b + 83) = 0xFF;
        *B(winner + F_ROUNDS) = (uint8_t)(S8(winner + F_ROUNDS) + 1);
    } else {
        if (S16(winner + F_HEALTH_112) == 0x90 && S16(partner + F_HEALTH_112) == 0x90) *B(b + 83) = 0xFF;
        *B(winner + F_ROUNDS) = (uint8_t)(S8(winner + F_ROUNDS) + 1);
        *B(partner + F_RESULT) = 1;
        *B(partner + F_ROUNDS) = (uint8_t)(S8(partner + F_ROUNDS) + 1);
    }
    int32_t need = S8(b + 8);
    if (need != S8(winner + F_ROUNDS)) return;
    *B(b + 5) = 0xFF;
    *B(b + 32) = 0;
    if (need - 1 == S16(b + 2)) { *B(b + 32) = 0xFF; *B(b + 55) = (uint8_t)(S8(b + 55) + 1); }
    if (S8(b + 61) != 0) {
        one_more_win(winner);
        if (both) one_more_win(partner); else *H(partner + F_WINS) = 0;
        *H(loser + F_WINS) = 0;
        return;
    }
    if ((S16(b + Y_LAYOUT) == 3) != both || (how & 2)) return;
    if (S8(a + 114) == 7) { mode_7_end(c, a, b, winner, loser, partner); return; }
    record_win(c, winner, loser);
    if (both) { *W(partner + 400) = *W(winner + 400); *H(partner + 404) = (uint16_t)S16(winner + 404); }
    list_done(a, b);
}

/* Bit 2 of GAME + 41, + 53 and + 57 together (whether the team is known). */
SFA_FUNC(088A05B4, game_bit_4_any) {
    RETURN((uint32_t)((int32_t)S8(GAME + 57) | S8(GAME + 41) | S8(GAME + 53)) & 4);
}

/* ---- a round's winner marked ----------------------------------------------------------------------- */

void f_088288B8(Cpu *c);   /* (x, y): while y's +36 counts */
void f_089E0B64(Cpu *c);   /* (colour, colour, colour): the screen's colour */
void f_08855CB0(Cpu *c);
void f_088283B0(Cpu *c);   /* (x, y): the winner's gauge */
void f_08828674(Cpu *c);   /* (x, y): the same in the fights through lists */

#define F_MARKS        248           /* bit 7: won */

static void mark_won(gaddr fighter) { *B(fighter + F_MARKS) = (uint8_t)(S8(fighter + F_MARKS) | 0x80); }

/* (x, y): while y's +36 counts, 0x088288B8 only. Then x's +8 on, its +20 = 0x97, the screen black,
   0x08855CB0; without a draw (y + 76) or y's +13 the winner (y + 112) is marked: one on one itself;
   line-ups 1 and 2 both partners when the winner is on the far side, else the winner; line-up 3 the
   winner when it is on the far side, else both players. Last the winner's gauge (0x088283B0 past the
   first mode, 0x08828674 in the fights through lists). */
SFA_FUNC(088266B8, round_winner_marked) {
    gaddr x = ARG(0), y = ARG(1), winner = *W(y + 112);
    if (S8(y + 36) != 0) { CALL2(f_088288B8, x, y); return; }
    *H(x + 8) = (uint16_t)(*H(x + 8) + 1);
    *H(x + 20) = 0x97;
    CALL3(f_089E0B64, 0xFF000000u, 0xFF000000u, 0xFF000000u);
    f_08855CB0(c);
    if (S8(y + 76) == 0 && S8(y + 13) == 0) {
        int32_t lineup = S16(y + Y_LAYOUT);
        int far = (S8(winner + F_ID) & 2) != 0;
        if (lineup == 0) mark_won(winner);
        else if (lineup == 1 || lineup == 2) { if (far) { mark_won(fighter_at(2)); mark_won(fighter_at(3)); } else mark_won(winner); }
        else if (lineup == 3) { if (far) mark_won(winner); else { mark_won(fighter_at(0)); mark_won(fighter_at(1)); } }
    }
    if (S8(y + 79) != 0) CALL2(f_088283B0, x, y);
    else if (S8(y + 155) != 0) CALL2(f_08828674, x, y);
}

/* ---- a pair's game starts, a fight is won -------------------------------------------------------- */

void f_0887C6E4(Cpu *c);   /* (n): the music n */
void f_08823338(Cpu *c);   /* (kind, n): a piece asked for */
void f_088D2B54(Cpu *c); void f_08821F58(Cpu *c); void f_0888D5B0(Cpu *c); void f_088D7CE0(Cpu *c);
void f_0882E110(Cpu *c);   /* (character): its win routine */
void f_08821368(Cpu *c);   /* (): a random number */
void f_0887C680(Cpu *c); void f_088969BC(Cpu *c); void f_0882DB10(Cpu *c);

#define PAIR_RECORD    0x095179E0u   /* +0 / +4 words, +8 / +10 u16, +12 .. +15 bytes */
#define PAIR_KINDS     0x08A0E778u   /* the twelve kinds, in order */
#define PAIR_KIND_AT   0x08B01F34u   /* s8: where the kind stands in that list */
#define PAIR_SIDE_KEPT 0x08B01F36u
#define EFFECTS_LIST   0x09514B70u   /* sixteen 0xC0-byte objects */

/* (game, battle): the music 0x100 and the game's step on; the player's fighter (the first when the
   game's +53 is odd, else the second) marked (+413); the pair's record cleared; fifteen pieces asked
   for (six of kind 6, nine of kind 0xE); the battle's +90 / +20 cleared, the game's side kept, the
   battle's kind 1 if it was 0 and its place among the twelve kinds found; then 0x088D2B54. */
SFA_FUNC(0882BED4, pair_game_start) {
    gaddr game = ARG(0), battle = ARG(1);
    ARG(0) = 0x100; f_0887C6E4(c);
    *H(game + 4) = (uint16_t)(*H(game + 4) + 1);
    *B(fighter_at((S8(game + 53) & 1) != 0 ? 0 : 1) + 413) = 1;
    *W(PAIR_RECORD) = 0; *H(PAIR_RECORD + 10) = 0; *W(PAIR_RECORD + 4) = 0; *H(PAIR_RECORD + 8) = 0;
    for (int i = 12; i < 16; i++) *B(PAIR_RECORD + (uint32_t)i) = 0;
    static const uint8_t pieces[15][2] = {
        { 6, 0x10 }, { 6, 0x11 }, { 6, 0x12 }, { 6, 0x13 }, { 6, 0x14 }, { 6, 0x19 },
        { 0xE, 0 }, { 0xE, 1 }, { 0xE, 2 }, { 0xE, 3 }, { 0xE, 4 }, { 0xE, 5 }, { 0xE, 6 }, { 0xE, 7 }, { 0xE, 8 },
    };
    for (int i = 0; i < 15; i++) { ARG(0) = pieces[i][0]; ARG(1) = pieces[i][1]; f_08823338(c); }
    *B(battle + 90) = 0; *H(battle + 20) = 0;
    *B(PAIR_SIDE_KEPT) = *B(game + 53);
    if (S8(battle + 79) == 0) *B(battle + 79) = 1;
    *B(PAIR_KIND_AT) = 0;
    while (S8(PAIR_KIND_AT) < 12 && (uint32_t)S8(battle + 79) != *B(PAIR_KINDS + (uint32_t)S8(PAIR_KIND_AT)))
        *B(PAIR_KIND_AT) = (uint8_t)(S8(PAIR_KIND_AT) + 1);
    f_088D2B54(c);
}

/* (game, battle): a fight is won: the game's step on with a wait of 60, the four fighters' +1 cleared,
   the screen made ready. When 0x088D7CE0 says so step 4 at once and no more. Else the winner's
   routine by character, a random pose (0 - 3) when a person's +426 asks for one, the effects of kind
   7 shown, the music 0x132 (and without the game's +69 its +130 cleared and 0x0887C680). Then step 4
   at once with the battle's +79 set; without +69 when the battle's +85 is negative; in mode 0x12; in
   mode 0x10 with the battle's +76 set (with the voice for the battle's +102). Then 0x0882DB10. */
SFA_FUNC(08827C30, fight_won) {
    gaddr game = ARG(0), battle = ARG(1), winner = *W(battle + Y_WINNER);
    *H(game + 6) = (uint16_t)(*H(game + 6) + 1);
    *H(game + 18) = 0x3C;
    for (uint32_t side = 4; side-- > 0;) *B(fighter_at(side) + 1) = 0;
    *B(battle + 81) = 0; *B(battle + 15) = 0;
    *B(game + 43) = 1; *B(game + 72) = 0xFF;
    *B(battle + 37) = 1;
    ARG(0) = 1; ARG(1) = 0xFFFFFFFFu; f_08821F58(c);
    f_0888D5B0(c);
    f_088D7CE0(c);
    if (RESULT != 0) { *H(game + 6) = 4; *H(game + 18) = 0; return; }
    ARG(0) = (uint32_t)S8(winner + F_CHARACTER); f_0882E110(c);
    if (S8(winner + 373) == 0 && (S16(winner + 426) & 3) == 3) {
        f_08821368(c);
        *H(battle + 102) = (uint16_t)(RESULT & 3);
    }
    gaddr effect = EFFECTS_LIST;
    for (int i = 0; i < 16; i++, effect += 0xC0)
        if (*B(effect) != 0 && *H(effect + 24) == 7 && *B(effect + 9) == 0) *B(effect + 9) = 1;
    ARG(0) = 0x132; f_0887C6E4(c);
    if (S8(game + 69) == 0) { *H(game + 130) = 0; f_0887C680(c); }
    int32_t mode = S8(game + 114);
    int at_once = S8(battle + 79) != 0 || (S8(game + 69) == 0 && S8(battle + 85) < 0) || mode == 0x12
               || (mode == 0x10 && S8(battle + 76) != 0);
    if (at_once) {
        *H(game + 6) = 4; *H(game + 18) = 0;
        if (mode == 0x10) {
            ARG(0) = ((uint32_t)S16(BATTLE + 102) << 2) + 0x68E; ARG(1) = 0x1C; ARG(2) = 1;
            f_088969BC(c);
        }
    }
    f_0882DB10(c);
}

/* ---- a screen's wait for the player ------------------------------------------------------------- */

void f_0882B4E4(Cpu *c); void f_0882B578(Cpu *c); void f_0882AE20(Cpu *c); void f_0882B558(Cpu *c);

/* (game, battle): the game's step on with a wait of 60, the battle's +81 = -1. */
SFA_FUNC(0882B558, step_on_with_wait) {
    gaddr game = ARG(0), battle = ARG(1);
    ARG(2) = *H(game + 4) + 1u; ARG(3) = 0x3C;
    *H(game + 4) = (uint16_t)ARG(2);
    *H(game + 16) = 0x3C;
    ARG(0) = 0xFFFFFFFFu;
    *B(battle + 81) = 0xFF;
}

/* (game, battle): the screen's wait: 0x0882B4E4's answer kept at the battle's +92. With the game's
   +69 negative the step goes on with its wait; else unless the game's +42: in the plain game with
   the battle's +85 clear, +20 at 9, a line-up of 0 and +61 clear, the battle's +69 set and the mode's
   end (0x0882AE20); otherwise 0x0882B578. */
SFA_FUNC(0882B394, screen_wait_step) {
    gaddr game = ARG(0), battle = ARG(1);
    f_0882B4E4(c);
    *W(battle + 92) = RESULT;
    ARG(0) = game; ARG(1) = battle;
    if (S8(game + 69) < 0) { f_0882B558(c); return; }
    if (S8(game + 42) != 0) return;
    if (S8(game + 114) == 0 && S8(battle + 85) == 0 && S16(battle + 20) == 9 && S16(battle + Y_LAYOUT) == 0 && S8(battle + 61) == 0) {
        *B(battle + 69) = 1;
        f_0882AE20(c);
    } else f_0882B578(c);
}

/* ---- continues, and the special match for character 9 ---- */

#define G_MODE_FR      114
#define G_SIDES_FR     57
#define G_CONTINUE_43  43
#define G_72           72
#define F_CONTINUES    340
#define F_CHARACTER_FR 338
#define F_BECOMES      430           /* s8: the character 10 plays as */
#define F_CPU_FR       373
#define ROW_PICKS      0x08A0F81Cu   /* s8 by the pad's low four bits */
#define ICON_KINDS_FR  0x09517988u   /* +9: the opponent of fight 9 */
#define CHARACTER_9_FIGHT 9

void f_08892A58(Cpu *c);   /* (character, 10): whether it always counts its continues */
void f_08891DF0(Cpu *c);   /* (fighter): its step */
void f_088D7C1C(Cpu *c);   /* (): a continuing match */

/* (game, record, fighter): continues counted for the modes that always do (8, 15, 17, 18), for
   character 10 playing as another, or when its character says so; otherwise the fighter's step,
   unless GAME + 43 is set with the record's +4 and +6 clear. */
SFA_FUNC(0883436C, continue_count_or_step) {
    gaddr game = ARG(0), record = ARG(1), fighter = ARG(2);
    int32_t mode = S8(game + G_MODE_FR);
    int count = mode == 8 || mode == 15 || mode == 17 || mode == 18;
    if (!count && S8(fighter + F_CHARACTER_FR) == 10 && S8(fighter + F_BECOMES) != 0) count = 1;
    if (!count) {
        ARG(0) = (uint32_t)(S8(fighter + F_CHARACTER_FR) == 10 ? S8(fighter + F_BECOMES) : S8(fighter + F_CHARACTER_FR));
        ARG(1) = 10;
        f_08892A58(c);
        count = RESULT != 0;
    }
    if (count) *B(fighter + F_CONTINUES) = (uint8_t)(S8(fighter + F_CONTINUES) + 1);
    else if (S8(game + G_CONTINUE_43) == 0 || S8(record + 4) != 0 || S8(record + 6) != 0) { ARG(0) = fighter; f_08891DF0(c); }
}

/* (object): in a continuing match, its pick for the next round (+157): 6 / 7 by +13 for a person (+12
   3 or 0) or a computer with +76, with no side (+158 = -1); otherwise its side and 5 with +13, or by
   its owner's pad: 0x20 gives 4, 0x40 3, else from the table. */
SFA_FUNC(0883311C, continue_pick) {
    gaddr o = ARG(0);
    f_088D7C1C(c);
    if (RESULT == 0) return;
    int32_t who = S8(o + 12), b = S8(o + 13);
    if (who == 3 || S8(o + 76) != 0 || who == 0) {
        *B(o + 158) = 0xFF;
        *B(o + 157) = b != 0 ? 7 : 6;
        return;
    }
    *B(o + 158) = (uint8_t)who;
    if (b != 0) { *B(o + 157) = 5; return; }
    int32_t pad = S8(*W(o + 112) + 248);
    if (pad & 0x20) *B(o + 157) = 4;
    else if (pad & 0x40) *B(o + 157) = 3;
    else *B(o + 157) = (uint8_t)S8(ROW_PICKS + (uint32_t)(pad & 0xF));
}

/* (game, battle): the special match for character 9 (mode 9, or fight 9 against the right opponent):
   its two fighters (the one fighting first; swapped by GAME + 57 bit 0) and characters noted; +69 set
   for a computer opponent, +70 and GAME + 72 = -1. Not with partners, in BATTLE + 79's kinds or with
   +61. */
SFA_FUNC(0882659C, special_match_9) {
    gaddr game = ARG(0), battle = ARG(1);
    gaddr first = fighter_at(0), second = fighter_at(1);
    if (S16(battle + 56) != 0 || S8(battle + 79) != 0 || S8(battle + 61) != 0) return;
    if ((S8(game + G_SIDES_FR) & 1) == 0) { first = fighter_at(1); second = fighter_at(0); }
    if (S8(game + G_MODE_FR) != CHARACTER_9_FIGHT) {
        if (S16(battle + 20) != CHARACTER_9_FIGHT) return;
        if ((uint32_t)*B(ICON_KINDS_FR + 9) != (uint32_t)(int32_t)S8(second + F_CHARACTER_FR)) return;
    }
    int32_t done = S8(battle + 70);
    *B(battle + 69) = 0;
    if (done != 0) return;
    if (S8(battle + 5) == 0) {
        if (S8(battle + 63) == 0) return;
        *W(battle + 112) = second;
        *W(battle + 116) = first;
        *B(battle + 50) = (uint8_t)S8(second + F_CHARACTER_FR);
        *B(battle + 51) = (uint8_t)S8(first + F_CHARACTER_FR);
    }
    if (S8(game + G_MODE_FR) != CHARACTER_9_FIGHT) return;
    if (S8(second + F_CPU_FR) != 0) *B(battle + 69) = 1;
    *B(battle + 70) = 0xFF;
    *B(game + G_72) = 0xFF;
}

/* ---- the computer's timing nudged at random ---- */

#define CPU_TIMING     0x09524A68u   /* s16 */
#define G_LEVEL_73     73            /* s8 */
#define TIMING_BY_LEVEL 0x08A0FA20u  /* s8 by GAME + 73 */
#define TIMING_CHANCES 0x08A0FA28u   /* s8 [32] */

void f_08821368(Cpu *c);   /* (): a random number */

/* (): the timing lowered by the level's step and then by a random one. */
SFA_FUNC(088369C8, lower_4A68_random) {
    *H(CPU_TIMING) = (uint16_t)(S16(CPU_TIMING) - S8(TIMING_BY_LEVEL + (uint32_t)(int32_t)S8(GAME + G_LEVEL_73)));
    int32_t timing = S16(CPU_TIMING);
    f_08821368(c);
    *H(CPU_TIMING) = (uint16_t)(timing - S8(TIMING_CHANCES + (RESULT & 0x1F)));
}

/* ---- three texts of the option screen ---- */

#define OPTION_TEXTS   0x08A12244u   /* three of 12 bytes: the text, +4 its font, +6 x, +8 y */
#define OPTION_TITLE   0x089FE5B0u

void f_0880A6CC(Cpu *c);   /* (text, font, x, y, colour): a text shown */

static void text_fr(Cpu *c, gaddr t, uint32_t font, uint32_t x, uint32_t y, uint32_t colour) {
    ARG(0) = t; ARG(1) = font; ARG(2) = x; ARG(3) = y; ARG(4) = colour; f_0880A6CC(c);
}

/* (): the three texts of the list (colour 9) and the title at (0x70, 0x14). */
SFA_FUNC(0883A6E0, texts_2244) {
    for (uint32_t i = 0; i < 3; i++) {
        gaddr e = OPTION_TEXTS + i * 12;
        text_fr(c, *W(e), *B(e + 4), (uint32_t)(int32_t)S16(e + 6), (uint32_t)(int32_t)S16(e + 8), 9);
    }
    text_fr(c, OPTION_TITLE, 2, 0x70, 0x14, 3);
}

/* ---- the next round's flags ---- */

#define SYS_SETTINGS_FR 0x08A058A0u   /* +82 u16: bit 0 the select screen's extras unlocked */

/* (game, battle): the next round's flags: GAME + 0 on, the four fighters' +1 / +336 / +424 cleared and
   +373 set, and the extras unlocked unless the battle's +69 or GAME + 114 (Arcade cleared: wrapped by
   extensions/cheats_unlocks.c, which follows what is earned). */
SFA_FUNC_WRAPPED(089DE194, next_round_flags, cheats_unlocks_next_round) {
    gaddr game = ARG(0), battle = ARG(1);
    *H(game) = (uint16_t)(*H(game) + 1);
    *B(game + 125) = 1; *B(game + 43) = 1;
    *H(battle + 56) = 0;
    *B(battle + 55) = 0; *B(battle + 84) = 0; *B(battle + 36) = 0;
    *B(game + 69) = 0; *B(game + 72) = 0; *B(game + 93) = 0; *B(game + 92) = 0;
    *B(fighter_at(0) + 373) = 1; *B(fighter_at(1) + 373) = 1;
    *H(fighter_at(1) + 424) = 0; *H(fighter_at(0) + 424) = 0;
    *B(fighter_at(1) + 336) = 0; *B(fighter_at(0) + 336) = 0;
    for (int side = 3; side >= 0; side--) *B(fighter_at((uint32_t)side) + 1) = 0;
    if (S8(battle + 69) == 0 && S8(game + G_MODE_FR) == 0)
        *H(SYS_SETTINGS_FR + 82) = (uint16_t)(S16(SYS_SETTINGS_FR + 82) | 1);
}

/* ---- the round's winner, and who leads on life ---- */

#define RUN_PAIR_COUNT     0x095179E0u   /* a word: the two-on-one fight's count; +4 what it adds */
#define F_WINS_FR      426           /* s16 */
#define F_LIFE_FR      112           /* s16 */
#define F_GAUGE_FR     366           /* s16 */
#define F_KEEP_LIFE    420
#define F_KEEP_GAUGE   422
#define MOST_WINS      999

void f_08830334(Cpu *c);   /* (character): what the win gives */
void f_08830348(Cpu *c);   /* (fighter, it): kept */

static void win_kept(Cpu *c, gaddr winner, gaddr by) {
    ARG(0) = (uint32_t)(int32_t)S8(by + 338); f_08830334(c);
    ARG(0) = winner; ARG(1) = RESULT; f_08830348(c);
}
static void life_kept(gaddr fighter) {
    *H(fighter + F_KEEP_LIFE) = (uint16_t)S16(fighter + F_LIFE_FR);
    *H(fighter + F_KEEP_GAUGE) = (uint16_t)S16(fighter + F_GAUGE_FR);
}

/* (game, battle, winner, loser, partner): a round's end: the winner's wins up (to 999) and what the
   loser's character gives kept. By the kind of fight: 7 keeps its life and gauge, also what the
   partner gives, and adds to the count; 8 keeps them and counts one; 4 and 5 keep them for both and
   copy the wins to fighters 0 and 1; then, as in every other kind, the last fight (BATTLE + 20 at
   +72) marks GAME + 72 and the battle's +70. */
SFA_FUNC(08825FF8, round_end_winner) {
    gaddr game = ARG(0), battle = ARG(1), winner = ARG(2), loser = ARG(3), partner = c->r[8];
    int32_t wins = S16(winner + F_WINS_FR);
    ARG(1) = (uint32_t)wins;
    if (wins < MOST_WINS) { ARG(1) = (uint32_t)(wins + 1); *H(winner + F_WINS_FR) = (uint16_t)(wins + 1); }
    win_kept(c, winner, loser);
    int32_t kind = S8(battle + 79);
    if (kind == 7 || kind == 8 || kind == 4 || kind == 5) life_kept(winner);
    if (kind == 7) { win_kept(c, winner, partner); *W(RUN_PAIR_COUNT) += *W(RUN_PAIR_COUNT + 4); return; }
    if (kind == 8) { *W(RUN_PAIR_COUNT) += 1; return; }
    if (kind == 4 || kind == 5) {
        life_kept(partner);
        int32_t n = S16(winner + F_WINS_FR);
        *H(fighter_at(0) + F_WINS_FR) = (uint16_t)n;
        *H(fighter_at(1) + F_WINS_FR) = (uint16_t)n;
    }
    if (S16(battle + 20) == S16(battle + 72)) { *B(game + 72) = 0xFF; *B(battle + 70) = 0xFF; }
}

/* (-, battle): who leads on life, into the battle's +12 (1 the left side, 2 the right, 3 level), by
   the line-up: 0 fighter 0 against 1; 1 twice fighter 0 against 2 and 3; 2 twice fighter 1 against 2
   and 3; 3 fighters 0 and 1 against twice fighter 2. Below 0 it is 1, from 4 on 3. */
SFA_FUNC(08828200, vitality_lead) {
    gaddr battle = ARG(1);
    int32_t layout = S16(battle + 56);
    int32_t life[4];
    for (uint32_t i = 0; i < 4; i++) life[i] = S16(fighter_at(i) + F_LIFE_FR);
    int32_t left, right;
    if (layout < 0) { left = 1; right = layout; }
    else if (layout == 0) { left = life[0]; right = life[1]; }
    else if (layout == 1) { left = life[0] << 1; right = life[2] + life[3]; }
    else if (layout == 2) { left = life[1] << 1; right = life[2] + life[3]; }
    else if (layout == 3) { left = life[0] + life[1]; right = life[2] << 1; }
    else { left = 0; right = 0; }
    *B(battle + 12) = left == right ? 3 : right < left ? 1 : 2;
}

/* ---- who leads with a handicap, and a round through the lists of opponents ---- */

#define F_IS_CPU_FR    373
#define F_RESULT_1172  1172
#define F_WINS_KEPT    451
#define PARTY_1_FR     0x09517A28u   /* a side's list: +0 its length, +1 the place, +2 its rounds */
#define PARTY_2_FR     0x09517A50u

void f_08825BE0(Cpu *c);   /* (fighter, rounds): shown */

static uint8_t lead(int32_t left, int32_t right) { return left == right ? 3 : right < left ? 1 : 2; }

/* (-, battle): who leads on life into the battle's +12, by the line-up: 0 fighter 0 against 1 (in
   kind 7 with a handicap (+109) a draw goes to the computer's opponent and a computer's lead is turned
   over); 1 and 2 twice fighter 0 (or 1) less fighter 2 (with the handicap less 0x90) against fighter
   3; 3 fighters 0 and 1 less fighter 2 against fighter 2. */
SFA_FUNC(0882AC40, vitality_lead_handicap) {
    gaddr battle = ARG(1);
    int32_t layout = S16(battle + 56);
    if (layout < 2) RETURN((uint32_t)layout);
    if (layout < 0 || layout > 3) return;
    int32_t life[4];
    for (uint32_t i = 0; i < 4; i++) life[i] = S16(fighter_at(i) + F_LIFE_FR);
    if (layout == 3) { *B(battle + 12) = lead((int16_t)(life[0] + life[1] - life[2]), life[2]); return; }
    int handicap = S8(battle + 79) == 7 && S8(battle + 109) != 0;
    if (layout == 0) {
        uint8_t who = lead(life[0], life[1]);
        *B(battle + 12) = who;
        if (!handicap) return;
        if (who == 3) *B(battle + 12) = S8(fighter_at(0) + F_IS_CPU_FR) != 0 ? 1 : 2;
        else if (who == 1) { if (S8(fighter_at(0) + F_IS_CPU_FR) == 0) *B(battle + 12) = 2; }
        else if (S8(fighter_at(1) + F_IS_CPU_FR) == 0) *B(battle + 12) = 1;
        return;
    }
    int32_t mine = (int16_t)(life[layout == 1 ? 0 : 1] << 1);
    mine = (int16_t)(mine - (handicap ? 0x90 : life[2]));
    *B(battle + 12) = lead(mine, life[3]);
}

/* The round's winner and loser kept (and their characters), marked 1 and -1. */
static void keep_result(gaddr battle, gaddr winner, gaddr loser) {
    *W(battle + 112) = winner; *W(battle + 116) = loser;
    *B(battle + 50) = (uint8_t)S8(winner + 338);
    *B(battle + 51) = (uint8_t)S8(loser + 338);
    *B(winner + F_RESULT_1172) = 1;
    *B(loser + F_RESULT_1172) = 0xFF;
}
static void count_on(gaddr at) { *B(at) = (uint8_t)(S8(at) + 1); }

/* (-, battle): a round's result (+12: 1 or 2 the winner, 3 a draw) in the fights through a list of
   opponents on each side. +83 cleared. A win: the result kept, +83 -1 for a winner on full life, its
   rounds and its list's on; once its list's rounds pass the other's length the fight is over. A draw:
   a side at its list's end is out; with one out the other wins (its wins, to 99, kept at +451, the
   loser's cleared), with both out both cleared; either way the fight is over and the result kept.
   Then both fighters' rounds on and shown, and both lists' rounds. */
SFA_FUNC(088259E8, list_fight_round) {
    gaddr battle = ARG(1);
    int32_t result = S8(battle + 12);
    *B(battle + 83) = 0;
    gaddr winner = fighter_at(0), loser = fighter_at(1);
    if (result != 3) {
        if ((result & 1) == 0) { winner = fighter_at(1); loser = fighter_at(0); }
        keep_result(battle, winner, loser);
        if (S16(winner + F_LIFE_FR) == 0x90) *B(battle + 83) = 0xFF;
        int32_t side = S8(winner + 337);
        count_on(winner + F_ROUNDS);
        gaddr mine = side == 0 ? PARTY_1_FR : PARTY_2_FR, theirs = side == 0 ? PARTY_2_FR : PARTY_1_FR;
        count_on(mine + 2);
        if (S8(mine + 2) >= S8(theirs) + 1) { *B(battle + 5) = 0xFF; *B(battle + 32) = 0; }
        return;
    }
    uint32_t out = 0;
    if (S8(PARTY_1_FR + 1) >= S8(PARTY_1_FR)) out = 1;
    if (S8(PARTY_2_FR + 1) >= S8(PARTY_2_FR)) out |= 2;
    if (out != 0) {
        *B(battle + 5) = 0xFF;
        if (out == 3) { *H(fighter_at(1) + F_WINS_FR) = 0; *H(fighter_at(0) + F_WINS_FR) = 0; }
        else {
            if (out & 1) { winner = fighter_at(1); loser = fighter_at(0); }
            int32_t wins = S16(winner + F_WINS_FR);
            if (wins < 99) { *H(winner + F_WINS_FR) = (uint16_t)(wins + 1); wins = S16(winner + F_WINS_FR); }
            *B(winner + F_WINS_KEPT) = (uint8_t)wins;
            *H(loser + F_WINS_FR) = 0;
        }
        keep_result(battle, winner, loser);
    }
    count_on(winner + F_ROUNDS); count_on(loser + F_ROUNDS);
    ARG(0) = winner; ARG(1) = (uint32_t)S8(winner + F_ROUNDS) & 0xFF; f_08825BE0(c);
    ARG(0) = loser; ARG(1) = (uint32_t)S8(loser + F_ROUNDS) & 0xFF; f_08825BE0(c);
    count_on(PARTY_1_FR + 2); count_on(PARTY_2_FR + 2);
}

/* (game, battle, -, other): who is ahead into the battle's +12: with no partners by the two fighters'
   life (otherwise the line-up against what the caller left in a3); level 1 when GAME + 53 is 2, else 2. */
SFA_FUNC(08828308, ahead_by_vitality) {
    gaddr game = ARG(0), battle = ARG(1);
    int32_t second = S16(battle + 56), first = (int32_t)ARG(3);
    if (second == 0) { first = S16(fighter_at(0) + F_LIFE_FR); second = S16(fighter_at(1) + F_LIFE_FR); }
    if (first == second) *B(battle + 12) = S8(game + 53) == 2 ? 1 : 2;
    else *B(battle + 12) = second < first ? 1 : 2;
}

/* ---- the play clocks ---- */

#define CLOCK_A        0x09517A20u   /* minutes, seconds, frames */
#define CLOCK_B        0x095179ECu

/* A play clock one frame on: frames (60 a second), seconds (60 a minute) and minutes, stopping at 99
   with the rest at 0. */
static void clock_tick(gaddr clock) {
    gaddr minutes = clock, seconds = clock + 1, frames = clock + 2;
    int32_t m = S8(minutes);
    if (m == 99) return;
    *B(frames) = (uint8_t)(S8(frames) + 1);
    if (S8(frames) < 60) return;
    int32_t s = S8(seconds);
    *B(frames) = 0;
    *B(seconds) = (uint8_t)(s + 1);
    if (S8(seconds) < 60) return;
    *B(minutes) = (uint8_t)(m + 1);
    *B(seconds) = 0;
    if (S8(minutes) < 100) return;
    *B(minutes) = 99; *B(seconds) = 0; *B(frames) = 0;
}
SFA_FUNC(08825D08, clock_tick_17a20) { clock_tick(CLOCK_A); }
SFA_FUNC(08825C88, clock_tick_179ec) { clock_tick(CLOCK_B); }

/* ---- the network battle's clock, targets by layout, and both fighters losing one ---- */

void f_088594D0(Cpu *c);   /* (fighter, a, b): its targets */
void f_088D5E44(Cpu *c);   /* (): a network battle */

/* (object, battle): in a network battle, unless the battle's +52, a clock at +141 - +143 (minutes,
   seconds, frames) counting up to 99 minutes. */
SFA_FUNC(08833068, network_clock) {
    gaddr o = ARG(0), battle = ARG(1);
    f_088D5E44(c);
    if (RESULT == 0 || S8(battle + 52) != 0) return;
    clock_tick(o + 141);
}

/* (): the targets by the line-up: 1 fighter 0 against 2 and 3, 2 fighter 1 against 2 and 3, 3 fighter
   2 against 0 and 1. */
SFA_FUNC(08859418, targets_by_layout) {
    int32_t layout = S16(0x092E1228u + 56);
    uint32_t a, b, d;
    if (layout == 1) { a = 0; b = 2; d = 3; }
    else if (layout == 2) { a = 1; b = 2; d = 3; }
    else if (layout == 3) { a = 2; b = 0; d = 1; }
    else return;
    ARG(0) = fighter_at(a); ARG(1) = fighter_at(b); ARG(2) = fighter_at(d);
    f_088594D0(c);
}

/* One fighter loses one: +0 on; unless its +255 is 1 or 6, routine 1 and a point of life off; at 1 or
   6, or below 0 life, routine 2. */
static void lose_one(gaddr fighter) {
    *B(fighter) = (uint8_t)(*B(fighter) + 1);
    int8_t k = S8(fighter + 255);
    if (k != 1 && k != 6) {
        *B(fighter + 4) = 1; *B(fighter + 5) = 1; *B(fighter + 6) = 0; *B(fighter + 7) = 0;
        int16_t life = (int16_t)(S16(fighter + F_LIFE_FR) - 1);
        *H(fighter + F_LIFE_FR) = (uint16_t)life;
        if (life >= 0) return;
    }
    *B(fighter + 4) = 2; *B(fighter + 5) = 0; *B(fighter + 6) = 0; *B(fighter + 7) = 0;
}

/* (a, b): both fighters lose one. */
SFA_FUNC(0887456C, fighters_lose_one) { lose_one(ARG(0)); lose_one(ARG(1)); }

/* ---- the highest of three, and the CPU levels by line-up ---- */

#define F_579          579
#define CPU_LEVEL_GROWING 0x09524A68u   /* s16 */

void f_0881EB14(Cpu *c);   /* (a, b, out, ...): the camera height of a pair */

/* (a, b, d, out): with a fighter's +579 set the camera height of the other two (a first, then b, then
   d); with none, the highest of their heights into *out. */
SFA_FUNC(0881EBCC, height_of_three) {
    gaddr a = ARG(0), b = ARG(1), d = ARG(2), out = ARG(3);
    if (S8(a + F_579) != 0) { ARG(0) = d; ARG(1) = b; ARG(2) = out; ARG(3) = out; f_0881EB14(c); return; }
    if (S8(b + F_579) != 0) { ARG(0) = a; ARG(1) = d; ARG(2) = out; ARG(3) = a; ARG(4) = (uint32_t)(int32_t)S8(b + F_579); f_0881EB14(c); return; }
    if (S8(d + F_579) != 0) { ARG(0) = a; ARG(1) = b; ARG(2) = out; ARG(3) = a; ARG(4) = (uint32_t)(int32_t)S8(d + F_579); f_0881EB14(c); return; }
    int32_t ya = S16(a + 22), yb = S16(b + 22), yd = S16(d + 22);
    int32_t low = yd < yb ? yd : yb, high = yd < yb ? yb : yd, v = low;
    if (v < ya) v = ya;
    if (v < high) v = high;
    *H(out) = (uint16_t)v;
}

/* ---- the fight frame's objects ---- */

#define FRAME_KIND     0x0950FF40u   /* u8: the routine by it */
#define FRAME_ROUTINES 0x08A0F954u
#define FRAME_RECORDS  0x092E2B88u   /* 32 of 0x94: +90 in use, +91 / +92 the kind */
#define FRAME_RECORD_SIZE 0x94

void f_088884C8(Cpu *c); void f_088891CC(Cpu *c);   /* (record): its step by kind */
void f_08835B30(Cpu *c);   /* (game, fighter): its slot marks */

/* (out): the highest of fighters 0, 1 and 3 (height_of_three). */
SFA_FUNC(0881EAE0, height_of_fighters_1_2_4) {
    uint32_t out = ARG(0);
    ARG(0) = fighter_at(0); ARG(1) = fighter_at(1); ARG(2) = fighter_at(3); ARG(3) = out;
    f_0881EBCC(c);
}

/* (game): the fight frame's objects: the routine by the frame's kind, the 32 records in use stepped by
   kind (3, or 4 with +92 3), then each fighter's slot marks. */
SFA_FUNC(088348F8, fight_frame_objects) {
    gaddr game = ARG(0);
    uint32_t routine = *W(FRAME_ROUTINES + *B(FRAME_KIND) * 4);
    ARG(0) = game; ARG(2) = FRAME_KIND; ARG(3) = routine;
    rt_call_indirect(c, routine);
    for (uint32_t i = 0; i < 32; i++) {
        gaddr record = FRAME_RECORDS + i * FRAME_RECORD_SIZE;
        if (*B(record + 90) == 0) continue;
        if (*B(record + 91) == 3) { ARG(0) = record; f_088884C8(c); }
        if (*B(record + 91) == 4 && *B(record + 92) == 3) { ARG(0) = record; f_088891CC(c); }
    }
    for (uint32_t side = 0; side < 4; side++) { ARG(0) = game; ARG(1) = fighter_at(side); f_08835B30(c); }
}

/* ---- the round's markers, a round's end by its record, the 17 pieces by line-up ---- */

#define R_FIGHTER_A    136           /* the record's two fighters */
#define R_FIGHTER_B    140
#define MARKER_FIGHTER 124           /* a marker's fighter */
#define NAME_FIGHTER   92            /* a name object's fighter */
#define F_IS_CPU_373   373           /* s8: 0 for a person */
#define F_RESET_336    336
#define F_COUNT_424    424           /* s16 */
#define G_SIDES_57     57            /* bit by fighter id: the side fights */
#define G_50           50
#define PIECES_17      0x08A2B9FFu   /* 17 triples: type, which fighter, +10 */
#define FREE_32        0x095176F3u   /* s8: how many of the pool of 32 are free */

void f_08822EAC(Cpu *c);   /* (kind, type): an object from the pool of 32 */
void f_0882655C(Cpu *c);   /* (game, record): the fighters reset */

/* A marker (list 3, kind 1 / 4) and a name (kind 0xE / 6) for the fighter, as far as they are made. */
static int marker_for(Cpu *c, gaddr fighter, int name) {
    if (name) { ARG(0) = 0xE; ARG(1) = 6; f_08822EAC(c); }
    else      { ARG(0) = 1;   ARG(1) = 4; f_08823338(c); }
    if (RESULT == 0) return 0;
    *W(RESULT + (name ? NAME_FIGHTER : MARKER_FIGHTER)) = fighter;
    return 1;
}

/* (object, record): the next step, +22 = 0x17, the record's +65 cleared and +18 = -1; markers then
   names for the record's two fighters; in a network battle one of each, for the person of the two. */
SFA_FUNC(08831B68, round_markers) {
    gaddr o = ARG(0), r = ARG(1);
    *H(o + 10) = (uint16_t)(*H(o + 10) + 1);
    *H(o + 22) = 0x17;
    *B(r + 65) = 0;
    *H(r + 18) = 0xFFFF;
    ARG(0) = 0xFFFFFFFFu; f_088D5E44(c);
    if (RESULT == 0) {
        gaddr a = *W(r + R_FIGHTER_A);
        (void)(marker_for(c, a, 0) && marker_for(c, *W(r + R_FIGHTER_B), 0)
            && marker_for(c, a, 1) && marker_for(c, *W(r + R_FIGHTER_B), 1));
    } else {
        gaddr f = *W(r + R_FIGHTER_A);
        if (S8(f + F_IS_CPU_373) == 0) f = *W(r + R_FIGHTER_B);
        (void)(marker_for(c, f, 0) && marker_for(c, f, 1));
    }
}

/* (game, record): a round's end by its record (+112 / +116 the fighters). Without +5 the fighters are
   reset when +79 or +63; with it, unless +70: reset when the game's +50, or in line-up 3 when the first
   has id bit 1; else both sides' +336 cleared, the second's side off the game's sides and its +424
   cleared, and the first reset, or given +336 = 2 as a person or in a network battle. */
SFA_FUNC(08826424, round_end_by_record) {
    gaddr g = ARG(0), rec = ARG(1);
    gaddr first = *W(rec + Y_WINNER), second = *W(rec + Y_LOSER);
    int reset = 0;
    if (S8(rec + 5) == 0) reset = S8(rec + 79) != 0 || S8(rec + 63) != 0;
    else if (S8(rec + 70) == 0) {
        if (S8(g + G_50) != 0) reset = 1;
        else if (S16(rec + Y_LAYOUT) == 3) reset = (S8(first + F_ID) & 2) != 0;
        else {
            *B(fighter_at(0) + F_RESET_336) = 0;
            *B(fighter_at(1) + F_RESET_336) = 0;
            *B(g + G_SIDES_57) = (uint8_t)(S8(g + G_SIDES_57) & ~(1u << (S8(second + F_ID) & 31)));
            *H(second + F_COUNT_424) = 0;
            if (S8(first + F_IS_CPU_373) == 0) *B(first + F_RESET_336) = 2;
            else {
                f_088D5E44(c);
                if (RESULT != 0) *B(first + F_RESET_336) = 2;
                else reset = 1;
            }
        }
    }
    if (reset) { ARG(0) = g; ARG(1) = rec; f_0882655C(c); }
}

/* (): with 17 free in the pool of 32, the 17 pieces of kind 0x47 made, each following one of the three
   fighters the line-up (BATTLE +56) puts on screen; then a list-3 object of kind 0xA. The three live
   on the stack, as the PSP code keeps them. */
SFA_FUNC(088A4B30, objects_17_by_layout) {
    frame_alloc(c, 0x30);
    gaddr three = frame_at(c, 16);
    switch (S16(BATTLE + Y_LAYOUT)) {
    case 1: *W(three) = fighter_at(0); *W(three + 4) = fighter_at(2); *W(three + 8) = fighter_at(3); break;
    case 2: *W(three) = fighter_at(1); *W(three + 4) = fighter_at(2); *W(three + 8) = fighter_at(3); break;
    case 3: *W(three) = fighter_at(0); *W(three + 4) = fighter_at(1); *W(three + 8) = fighter_at(2); break;
    }
    if ((uint32_t)(int32_t)S8(FREE_32) >= 0x11u) {
        for (gaddr p = PIECES_17; p < PIECES_17 + 17 * 3; p += 3) {
            ARG(0) = 0x47; ARG(1) = *B(p) & 0x7F; f_08822EAC(c);
            gaddr o = RESULT;
            *W(o + NAME_FIGHTER) = *W(three + *B(p + 1) * 4);
            *B(o + 10) = *B(p + 2);
        }
    }
    ARG(0) = 0xA; ARG(1) = 0; f_08823338(c);
    frame_free(c, 0x30);
}

/* ---- a hold counter and its text ---- */

#define F_HOLD_ON      412           /* u8 */
#define F_HOLD_FRAMES  350           /* u16 */
#define F_HOLD_TICKS   346           /* u16: 0x7F a round */
#define F_HOLD_ROUNDS  348           /* u16 */
#define F_HOLD_DONE    340           /* s8 */
#define G_SIDES_HELD   42            /* bit by fighter id */
#define HOLD_TEXTS     0x08A0F8C8u   /* by the rounds left */

void f_088347B4(Cpu *c);   /* (fighter, n): its +412 step */
void f_0880A6CC(Cpu *c);   /* (text, 1, x, y, colour): a text */

/* (game, -, fighter): a hold counter: off while the game's +40 / +43 / +72. Else the frames count down,
   then the ticks (0x7F a round), then the rounds; once they run out the hold is done, the counter
   cleared and the side's bit off the game's +42; until then the fighter's +412 step. Its text by the
   rounds left at 0x78 or 0x150 by side, unless +72. */
SFA_FUNC(08834150, hold_counter) {
    gaddr g = ARG(0), f = ARG(2);
    if (S8(g + 40) != 0 || S8(g + 43) != 0 || S8(g + 72) != 0) { *B(f + F_HOLD_ON) = 0; return; }
    int counting = 1;
    uint16_t frames = *H(f + F_HOLD_FRAMES);
    *H(f + F_HOLD_FRAMES) = (uint16_t)(frames - 1);
    if (frames == 0) {
        *H(f + F_HOLD_FRAMES) = 1;
        uint16_t ticks = (uint16_t)(*H(f + F_HOLD_TICKS) - 1);
        *H(f + F_HOLD_TICKS) = ticks;
        if (ticks != 0) counting = 0;
        else {
            *H(f + F_HOLD_TICKS) = 0x7F;
            uint16_t rounds = *H(f + F_HOLD_ROUNDS);
            *H(f + F_HOLD_ROUNDS) = (uint16_t)(rounds - 1);
            if (rounds == 0) {
                counting = 0;
                *B(f + F_HOLD_DONE) = (uint8_t)(S8(f + F_HOLD_DONE) + 1);
                *B(f + 413) = 0; *B(f + 361) = 0;
                *H(f + F_HOLD_ROUNDS) = 0; *H(f + F_HOLD_TICKS) = 0;
                *B(f + 343) = 0; *B(f + 342) = 0; *B(f + 341) = 0;
                *B(g + G_SIDES_HELD) = (uint8_t)(S8(g + G_SIDES_HELD) & (0xFF - (1 << (S8(f + F_ID) & 31))));
                *B(f + F_HOLD_ON) = 0;
            }
        }
    }
    if (counting) { ARG(0) = f; ARG(1) = 9; f_088347B4(c); }
    if (S8(g + 72) == 0) {
        ARG(0) = *W(HOLD_TEXTS + *H(f + F_HOLD_ROUNDS) * 4);
        ARG(1) = 1; ARG(2) = S8(f + F_ID) != 0 ? 0x150 : 0x78; ARG(3) = 0; c->r[8] = 4;
        f_0880A6CC(c);
    }
}

/* ---- the fighters' pause check and their fade flag ---- */

#define G_SCREEN_6     6             /* u16: 3 while the fight is on screen */
#define G_PAUSED_89    89            /* s8 */
#define G_BANNER_93    93
#define G_135          135
#define BT_14          14
#define PAUSE_BYTES    0x0950FF60u   /* cleared on a pause in mode 2 */
#define F_FADES_237    237           /* s8: the fighter fades the fight */
#define FADE_ANY       37            /* the record's +37: any fighter's +237 */
#define FADE_WAIT      38            /* s16 */

void f_08828AF4(Cpu *c);   /* (game, fighter, side): its pause check */
void f_08822B88(Cpu *c);   /* (): 0x0950FF40 cleared */
void f_0886E3CC(Cpu *c);   /* (fighter, kind, value): its call by kind */
void f_0882DE3C(Cpu *c);   /* (record): the line-up faded */
void f_0882E0D0(Cpu *c);   /* (record): the fade reset */

/* Each fighter's call by kind (kind, value); only those fading the fight when asked. */
static void fighters_call(Cpu *c, uint32_t kind, uint32_t value, int only_fading) {
    for (uint32_t side = 0; side < 4; side++) {
        gaddr f = fighter_at(side);
        if (only_fading && S8(f + F_FADES_237) == 0) continue;
        ARG(0) = f; ARG(1) = kind; ARG(2) = value; f_0886E3CC(c);
    }
}

/* (game, battle): unless paused, a banner shows or the battle's +14, on the fight's screen each
   fighter's pause check; when one paused, 0x0950FF40 cleared, every fighter's kind 0 call with 1, and in
   mode 2 the pause bytes cleared. +135 cleared. */
SFA_FUNC(088289A4, fighters_pause_check) {
    gaddr g = ARG(0), bt = ARG(1);
    if (S8(g + G_PAUSED_89) == 0 && S8(g + G_BANNER_93) == 0 && S8(bt + BT_14) == 0 && *H(g + G_SCREEN_6) == 3) {
        for (uint32_t side = 0; side < 4; side++) { ARG(0) = g; ARG(1) = fighter_at(side); ARG(2) = side; f_08828AF4(c); }
        if (S8(g + G_PAUSED_89) != 0) {
            f_08822B88(c);
            fighters_call(c, 0, 1, 0);
            if (S8(g + G_MODE_FR) == 2) {
                static const uint8_t AT[] = { 22, 21, 3, 2, 1, 0 };
                for (unsigned i = 0; i < sizeof AT; i++) *B(PAUSE_BYTES + AT[i]) = 0;
            }
        }
    }
    *B(g + G_135) = 0;
}

/* (-, record): +37 = any fighter's +237. Without +7, when one fades: a positive flag sets the wait to
   -1, and a wait at 0 fades the line-up (wait -1) and gives each fading fighter kind 9 with 0x12C. With
   +7 or none fading, a wait left over is cleared, the fade reset and every fighter's kind 0 with 1. */
SFA_FUNC(0882D998, fighters_flag_237) {
    gaddr rec = ARG(1);
    int8_t any = 0;
    for (uint32_t side = 0; side < 4; side++) any = (int8_t)(any | S8(fighter_at(side) + F_FADES_237));
    *B(rec + FADE_ANY) = (uint8_t)any;
    ARG(0) = rec;
    if (S8(rec + 7) == 0 && any != 0) {
        if (any >= 0) *H(rec + FADE_WAIT) = 0xFFFF;
        if (S16(rec + FADE_WAIT) == 0) {
            *H(rec + FADE_WAIT) = 0xFFFF;
            ARG(0) = rec; f_0882DE3C(c);
            fighters_call(c, 9, 0x12C, 1);
        }
    } else if (S16(rec + FADE_WAIT) != 0) {
        *H(rec + FADE_WAIT) = 0;
        ARG(0) = rec; f_0882E0D0(c);
        fighters_call(c, 0, 1, 0);
    }
}

/* ---- the edges of three fighters for the camera ---- */

#define F_X_18         18            /* s16 */
#define F_HALF_WIDTH   232           /* s16 */
#define F_SPAN_579     579           /* s8: the camera follows the other two */

void f_0881E760(Cpu *c);   /* (a, b, left, right): the camera span of a pair */

/* (a, b, d, left, right): with a fighter's +579 set, the camera span of the other two (a checked first,
   then b, then d; the registers past the arguments as the PSP code leaves them); with none, *left the
   lowest x less half the width, *right the highest x plus it. */
SFA_FUNC(0881E8B0, edges_of_three) {
    gaddr a = ARG(0), b = ARG(1), d = ARG(2), left = ARG(3), right = c->r[8];
    if (S8(a + F_SPAN_579) != 0) {
        ARG(0) = d; ARG(1) = b; ARG(2) = left; ARG(3) = right; ARG(4) = left; ARG(5) = right; f_0881E760(c);
    } else if (S8(b + F_SPAN_579) != 0) {
        ARG(0) = a; ARG(1) = d; ARG(2) = left; ARG(3) = right; ARG(4) = a; ARG(5) = right; f_0881E760(c);
    } else if (S8(d + F_SPAN_579) != 0) {
        ARG(0) = a; ARG(1) = b; ARG(2) = left; ARG(3) = right; ARG(4) = a; ARG(5) = (uint32_t)(int32_t)S8(d + F_SPAN_579); f_0881E760(c);
    } else {
        int16_t lo = (int16_t)(S16(a + F_X_18) - S16(a + F_HALF_WIDTH));
        int16_t hi = (int16_t)(S16(a + F_X_18) + S16(a + F_HALF_WIDTH));
        const gaddr others[2] = { b, d };
        for (int i = 0; i < 2; i++) {
            int16_t l = (int16_t)(S16(others[i] + F_X_18) - S16(others[i] + F_HALF_WIDTH));
            int16_t r = (int16_t)(S16(others[i] + F_X_18) + S16(others[i] + F_HALF_WIDTH));
            if (l < lo) lo = l;
            if (r > hi) hi = r;
        }
        *H(left) = (uint16_t)lo;
        *H(right) = (uint16_t)hi;
    }
}

/* (left, right): edges_of_three of fighters 1, 2 and 3. */
SFA_FUNC(0881E728, edges_of_fighters_1_2_3) {
    uint32_t left = ARG(0), right = ARG(1);
    ARG(0) = fighter_at(0); ARG(1) = fighter_at(1); ARG(2) = fighter_at(2); ARG(3) = left; c->r[8] = right;
    f_0881E8B0(c);
}

#define B_FADING_37    37            /* s8: a fighter fades the fight */
#define FADE_SLOT_FULL 0x19

void f_0882DE00(Cpu *c);   /* (first, count, shade): palette slots faded */

static void fade_run(Cpu *c, uint32_t first, uint32_t count) { ARG(0) = first; ARG(1) = count; ARG(2) = 0xFF; f_0882DE00(c); }

/* (): while a fighter fades the fight, slot 0x19 faded full and the fading fighters' eight slots (from
   0, 0x40 or 0x48 by the line-up); else the fade reset. */
SFA_FUNC(0882DB4C, fade_flagged_fighters) {
    if (S8(BATTLE + B_FADING_37) == 0) { f_0882E0D0(c); return; }
    fade_run(c, FADE_SLOT_FULL, 1);
    int fading[4];
    for (uint32_t side = 0; side < 4; side++) fading[side] = S8(fighter_at(side) + F_FADES_237) != 0;
    switch (S16(BATTLE + Y_LAYOUT)) {
    case 0:
        if (fading[0]) fade_run(c, 0, 8);
        if (fading[1]) fade_run(c, 0x40, 8);
        break;
    case 1: case 2:
        if (fading[2] || fading[3]) { fade_run(c, 0x40, 8); fade_run(c, 0x48, 8); }
        else if (S16(BATTLE + Y_LAYOUT) == 1 ? fading[0] : fading[1]) fade_run(c, 0, 8);
        break;
    case 3:
        if (fading[2]) fade_run(c, 0x48, 8);
        else if (fading[0] || fading[1]) { fade_run(c, 0, 8); fade_run(c, 0x40, 8); }
        break;
    }
}

/* ---- a round's results scored ---- */

#define RESULTS        0x09523C88u   /* +0 the time bonus, +4 vital, +8 level, +12 the best combo */
#define STAGE_NUMBER   0x09517E09u   /* s8: stages 1 - 6 give 200 more */
#define G_VERSUS_137   137           /* s8 */
#define G_WINNER_SIDE  53            /* s8: bit 0 the first side won */
#define Y_NO_SCORE     16            /* s8 */
#define Y_TIME_SCORED  32            /* s8 */
#define Y_79           79
#define Y_108          108           /* s8: counts 5 (network) or 60 */
#define Y_155          155
#define F_SCORE_352    352
#define F_SCORE_392    392
#define F_SCORE_396    396
#define F_BEST_COMBO   357           /* s8 */
#define F_SIDE_RECORD  784           /* +36 its best combo */

void f_08821080(Cpu *c);   /* (points, fighter): added to the team's score */
void f_0882BD04(Cpu *c);   /* (game, record): the level's multiplier */
void f_088301F4(Cpu *c);   /* (game, record): the time bonus */
void f_08855BD8(Cpu *c);   /* (combo or 2): the intro's owner */

static int32_t best_combo_of(gaddr a, gaddr b) {
    int32_t x = S8(a + F_BEST_COMBO), y = S8(b + F_BEST_COMBO);
    return x < y ? y : x;
}

/* (game, record): the round's results. Unless the record's +16: the winner's health is the base (in
   line-up 3 the pair's average, fighter 2 when the first side lost; 0 below 0, full counts 300), with
   versus scoring more for +108 and 200 for stages 1 - 6; 100 x base the vital bonus, times the level,
   plus the time bonus outside versus, added to the winner's score. The best combo of the winner's side
   at +12, kept in the side's record in versus. Then the intro's owner. */
SFA_FUNC(0882A5B8, round_results_score) {
    gaddr g = ARG(0), rec = ARG(1);
    gaddr win = *W(rec + Y_WINNER);
    *H(g + 8) = 4; *H(g + 20) = 0xB4;
    int32_t layout = S16(rec + Y_LAYOUT);
    if (S8(rec + Y_NO_SCORE) == 0) {
        int32_t v = S16(win + F_HEALTH_112);
        if (layout == 3) {
            v = (v + S16(fighter_at(1) + F_HEALTH_112)) >> 1;
            if ((S8(g + G_SIDES_57) & 1) == 0) win = fighter_at(1);
        }
        if (v < 0) v = 0;
        else if (v == 0x90) v = 0x12C;
        if (S8(g + G_VERSUS_137) != 0) {
            if (S8(rec + Y_79) != 0) {
                f_088D5E44(c);
                int32_t k = S8(rec + Y_108);
                v += RESULT != 0 ? k * 5 : k * 60;
            }
            if ((uint32_t)(S8(STAGE_NUMBER) - 1) < 6u) v += 200;
        }
        *W(RESULTS + 4) = (uint32_t)(v * 100);
        ARG(0) = g; ARG(1) = rec; f_0882BD04(c);
        *W(RESULTS + 8) = RESULT;
        int64_t m = (int64_t)(int32_t)RESULT * v;
        c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
        v = (int32_t)c->lo;
        if (S8(g + G_VERSUS_137) == 0) {
            ARG(0) = g; ARG(1) = rec; f_088301F4(c);
            int32_t t = (int32_t)RESULT;
            *W(RESULTS) = (uint32_t)(t * 100);
            if (S8(rec + Y_TIME_SCORED) != 0) v += t;
        }
        ARG(0) = (uint32_t)(v * 100); ARG(1) = win; f_08821080(c);
        *W(win + F_SCORE_392) = *W(win + F_SCORE_352) - *W(win + F_SCORE_396);
        layout = S16(rec + Y_LAYOUT);
    }
    int32_t combo = S8(win + F_BEST_COMBO);
    if (layout != 0) {
        int second_pair = (S8(win + F_ID) & 2) != 0;
        if (layout == 3) { if (!second_pair) combo = best_combo_of(fighter_at(0), fighter_at(1)); }
        else if (second_pair) combo = best_combo_of(fighter_at(2), fighter_at(3));
    }
    *W(RESULTS + 12) = (uint32_t)combo;
    ARG(0) = (uint32_t)combo;
    if (S8(g + G_VERSUS_137) != 0) {
        gaddr side = *W(fighter_at((S8(g + G_WINNER_SIDE) & 1) ? 0 : 1) + F_SIDE_RECORD);
        if ((int32_t)*B(side + 36) < combo) *B(side + 36) = (uint8_t)combo;
        if (S8(rec + Y_155) != 0) { *H(g + 8) = 2; *H(g + 20) = 0xB4; }
        ARG(0) = 2;
    }
    f_08855BD8(c);
}

#define FADE_BY_SLOT   0x092E11A0u   /* u8 by palette slot: its fade */

/* (from, count, level): the fade of slots from .. from + count - 1 set to level. */
SFA_FUNC(0882DE00, fade_slots) {
    int32_t from = (int32_t)ARG(0), end = (int32_t)(ARG(1) + ARG(0));
    for (int32_t i = from; i < end; i++) *B(FADE_BY_SLOT + (uint32_t)i) = (uint8_t)ARG(2);
}

/* (fighter or record): both fighters' +424, +412, +336 cleared and +360 = 1; its own +57 cleared and
   +69 = 1. */
SFA_FUNC(0882655C, fighters_reset_424) {
    gaddr r = ARG(0);
    *B(r + 57) = 0;
    *B(r + 69) = 1;
    for (uint32_t side = 0; side < 2; side++) {
        gaddr f = fighter_at(side);
        *H(f + F_COUNT_424) = 0;
        *B(f + F_HOLD_ON) = 0;
        *B(f + F_RESET_336) = 0;
        *B(f + 360) = 1;
    }
}

/* (): how many fighters this layout (BATTLE +56) has as character 10: 1 for layouts 1 - 3, 0 for 4 up
   or a negative one; for layout 0 the two fighters' characters are counted. */
SFA_FUNC(0896134C, count_character_10) {
    int32_t layout = S16(BATTLE + Y_LAYOUT);
    if (layout != 0) { RETURN(layout > 0 && layout < 4); return; }
    RETURN((S8(fighter_at(0) + F_CHARACTER) == 10) + (S8(fighter_at(1) + F_CHARACTER) == 10));
}

/* ---- records stepped and a side's fade ---- */

#define SINGLE_TAKEN   (0x092E5100u + 10)   /* u8 */

void f_088858D8(Cpu *c);   /* (0, kind): the single object of a kind taken */
void f_0882235C(Cpu *c);   /* (n, -1): the small objects reset */

/* (record, object): the record's step 4, +4 - +22 (but +12) and +69 / +72 cleared, +43 = 1; the
   object's +37 / +81 = 1, +15 / +6 cleared, step 1. */
SFA_FUNC(0882B578, record_step_4) {
    gaddr r = ARG(0), o = ARG(1);
    *H(r + 2) = 4;
    *H(r + 22) = 0; *H(r + 20) = 0; *H(r + 18) = 0; *H(r + 16) = 0; *H(r + 14) = 0;
    *H(r + 10) = 0; *H(r + 8) = 0; *H(r + 6) = 0; *H(r + 4) = 0;
    *B(r + 72) = 0; *B(r + 69) = 0;
    *B(o + 37) = 1; *B(o + 81) = 1; *B(o + 15) = 0;
    *B(r + 43) = 1;
    *B(o + 6) = 0; *B(o + 4) = 1;
}

/* (record): the next step (+8) once none of the four fighters has +372 set. */
SFA_FUNC(0882507C, step_when_fighters_372_clear) {
    gaddr r = ARG(0);
    if ((*B(fighter_at(2) + 372) | *B(fighter_at(3) + 372) | *B(fighter_at(0) + 372) | *B(fighter_at(1) + 372)) == 0)
        *H(r + 8) = (uint16_t)(*H(r + 8) + 1);
}

/* (record): when the single object kind 14 is taken, its flag cleared, the next part (+6), +40 =
   -1, and the small objects reset. */
SFA_FUNC(0882804C, take_single_14) {
    gaddr r = ARG(0);
    ARG(0) = 0; ARG(1) = 0xE;
    f_088858D8(c);
    if (RESULT != 0) {
        *B(SINGLE_TAKEN) = 0;
        uint16_t n = (uint16_t)(*H(r + 6) + 1);
        *H(r + 6) = n;
        *B(r + 40) = 0xFF;
        ARG(0) = n; ARG(1) = 0xFFFFFFFFu;
        f_0882235C(c);
    }
}

/* (level): the fade of fighter 1's slots (0 - 7) set to level unless its +237 is set; failing that,
   fighter 2's (0x40 - 0x47) unless its +237 is. */
SFA_FUNC(0882DED8, fade_side) {
    uint32_t level = ARG(0);
    if (S8(fighter_at(0) + F_FADES_237) == 0) { ARG(0) = 0; ARG(1) = 8; ARG(2) = level; f_0882DE00(c); }
    else if (S8(fighter_at(1) + F_FADES_237) == 0) { ARG(0) = 0x40; ARG(1) = 8; ARG(2) = level; f_0882DE00(c); }
}

/* ---- a fighter's slot marks; the line-up faded ---- */

void f_08822BB0(Cpu *c);   /* clear_0950 */
void f_0882DE00(Cpu *c);   /* fade_slots */

/* (object, fighter): once, when +57 has the fighter's side (+337) and its slot's record (0x08E75BA0 +
   44 n by +775) is clear, +138 = that slot's bit and 0x0950 cleared (clear_0950). */
SFA_FUNC(08835B30, mark_slot_138) {
    gaddr o = ARG(0), f = ARG(1);
    if (S8(o + 138) == 0) {
        ARG(2) = 1;
        ARG(3) = (uint32_t)S8(o + 57) & (1u << (S8(f + 337) & 31));
        if (ARG(3) != 0) {
            int32_t n = S8(f + 775);
            ARG(3) = *H(0x08E75BA0u + (uint32_t)n * 44);
            ARG(1) = 1u << (n & 31);
            if (ARG(3) == 0) {
                *B(o + 138) = (uint8_t)ARG(1);
                f_08822BB0(c);
            }
        }
    }
}

/* (level): the fade levels for this layout (BATTLE +56, its routine from 0x08A0F1B4 with the level) and
   slots 0x38 - 0x3D, 0x15 - 0x18, 0x0F - 0x13, 0x1A - 0x1F; the rest (0x092E1220) and 0x08E75C44 = 0x60. */
SFA_FUNC(0882DE3C, fade_layout_60) {
    gaddr h = *W(0x08A0F1B4u + (uint32_t)((int32_t)S16(BATTLE + 56) * 4));
    uint32_t ra = return_address(c);
    ARG(0) = 0x60; ARG(1) = h; set_return_address(c, 0x0882DE74u);
    rt_call_indirect(c, h);
    set_return_address(c, ra);
    static const uint8_t runs[4][2] = { { 0x38, 6 }, { 0x15, 4 }, { 0x0F, 5 }, { 0x1A, 6 } };
    for (int i = 0; i < 4; i++) {
        ARG(0) = runs[i][0]; ARG(1) = runs[i][1]; ARG(2) = 0x60;
        f_0882DE00(c);
    }
    ARG(0) = 0x60; ARG(1) = 0x092E0000u;
    *B(0x092E1220u) = 0x60;
    ARG(0) = 0x08E70000u;
    *H(0x08E75C44u) = 0x60;
}

/* ---- fade levels ---- */

#define FADE_ALL       0x092E1220u
#define FADE_GAME      0x08E75C44u
void f_0882DE00(Cpu *c);   /* fade_slots */

/* Fade levels: slots in runs of (first, count) at `level`, then the rest and the game's at `level`. */
static void fade_runs(Cpu *c, const uint8_t (*runs)[2], int n, uint32_t level) {
    for (int i = 0; i < n; i++) {
        ARG(0) = runs[i][0]; ARG(1) = runs[i][1]; ARG(2) = level;
        f_0882DE00(c);
    }
}

/* (): the rest and the game's fade levels 0x80, slots 0x38 - 0x3D at 0x80. */
SFA_FUNC(0882DB10, fade_80) {
    *B(FADE_ALL) = 0x80;
    *H(FADE_GAME) = 0x80;
    static const uint8_t runs[1][2] = { { 0x38, 6 } };
    fade_runs(c, runs, 1, 0x80);
}

/* (): fade levels 0x60 for both sides' slots (0 - 7, 0x40 - 0x4F) and the stage's runs; the rest and
   the game's 0x60. */
SFA_FUNC(0882DD5C, fade_both_60) {
    static const uint8_t runs[7][2] = { { 0, 8 }, { 0x40, 8 }, { 0x48, 8 }, { 0x15, 6 }, { 0x0F, 5 }, { 0x1B, 5 }, { 0x38, 6 } };
    fade_runs(c, runs, 7, 0x60);
    *B(FADE_ALL) = 0x60;
    *H(FADE_GAME) = 0x60;
}

/* ---- the two-on-one fight's partners down and back, a random opponent, a time as text ---- */

#define PAIR_WAITS     (PAIR_RECORD + 16)   /* s16 by side: frames before the partner comes back */
#define PAIR_BACKS     (PAIR_RECORD + 8)    /* s16 */
#define X_MARKS        107           /* s8: a bit by side, the partner is down */
#define X_PARTNERS     109           /* s8: partners left */
#define PARTNER_WAITS  0x08A0E224u   /* sixteen s16 */
#define OPPONENT_OK    0x08A0F33Cu   /* the table the opponent's check reads */

void f_08823ED4(Cpu *c);   /* (game, x, fighter): the partner comes in */
void f_0882F024(Cpu *c);   /* (character, 0, table): whether it may be the opponent */

/* (x, fighter): a partner just down for good (1.6.-.0xFF) while x has partners left is marked once by
   its side; with both marked its wait is 0xB4 and the other's 0, else 1 in mode 10 and otherwise a
   random one of sixteen. */
SFA_FUNC(08825D84, partner_down) {
    gaddr x = ARG(0), f = ARG(1);
    if (*B(f + 4) != 1 || *B(f + 5) != 6 || *B(f + 7) != 0xFF || S8(x + X_PARTNERS) <= 0) return;
    uint32_t side = (uint32_t)S8(f + F_ID) & 1, bit = 1u << side;
    int32_t marks = S8(x + X_MARKS);
    if ((uint32_t)marks & bit) return;
    *B(x + X_MARKS) = (uint8_t)((uint32_t)marks | bit);
    gaddr wait = PAIR_WAITS + side * 2;
    if (S8(x + X_MARKS) == 3) { *H(wait) = 0xB4; *H(PAIR_WAITS + (side ^ 1) * 2) = 0; }
    else if (S8(x + Y_79) == 0xA) *H(wait) = 1;
    else {
        ARG(0) = (uint32_t)(int32_t)S8(x + Y_79); f_08821368(c);
        *H(wait) = *H(PARTNER_WAITS + (RESULT & 0xF) * 2);
    }
}

/* (x, side): a partner comes back in: x's partners count down (at 0 or below the marks cleared too),
   the side's mark cleared, fighter 3 or 4 to 1.7.0.0 with +771 0xC and +573 1, it
   comes in, one more back, the side's wait cleared and the fighter's +702. */
SFA_FUNC(08825E6C, partner_back) {
    gaddr x = ARG(0);
    int32_t side = (int8_t)ARG(1);
    gaddr f = fighter_at(side != 0 ? 3 : 2);
    *B(x + X_PARTNERS) = (uint8_t)(S8(x + X_PARTNERS) - 1);
    if (S8(x + X_PARTNERS) <= 0) { *B(x + X_PARTNERS) = 0; *B(x + X_MARKS) = 0; }
    *B(x + X_MARKS) = (uint8_t)((uint32_t)S8(x + X_MARKS) & ~(1u << (side & 31)));
    *B(f + 4) = 1; *B(f + 5) = 7; *B(f + 6) = 0; *B(f + 7) = 0;
    *B(f + 771) = 0xC;
    *B(f + 573) = 1;
    ARG(0) = GAME; ARG(1) = x; ARG(2) = f; f_08823ED4(c);
    *H(PAIR_BACKS) = (uint16_t)(S16(PAIR_BACKS) + 1);
    *H(PAIR_WAITS + (uint32_t)side * 2) = 0;
    *B(f + 702) = 0;
}

/* (who, kind, d, e): a random opponent: the kind a random -1, 0 or 1, the character a random one of
   0x2A the check lets through (4 and 6 become 0x12 and 0x14 for kind -1); d cleared and e -1. */
SFA_FUNC(0882F9D0, random_opponent) {
    gaddr who = ARG(0), kind = ARG(1), d = ARG(2), e = ARG(3);
    f_08821368(c);
    DIV(c, RESULT, 3);
    *B(kind) = (uint8_t)(c->hi - 1);
    int32_t ch;
    do {
        f_08821368(c);
        DIV(c, RESULT, 0x2A);
        ch = (int8_t)c->hi;
        ARG(0) = (uint32_t)ch & 0xFF; ARG(1) = 0; ARG(2) = OPPONENT_OK; f_0882F024(c);
    } while (RESULT == 0);
    if (S8(kind) == -1) {
        if (ch == 4) ch = 0x12;
        if (ch == 6) ch = 0x14;
    }
    *B(who) = (uint8_t)ch;
    *B(d) = 0;
    *B(e) = 0xFF;
}

/* (text, minutes, seconds, frames): a time as nine bytes: two digits of minutes, 0x27, two of seconds,
   0x22, two of hundredths (frames x 5 / 3), then 0. It leaves text + 4 and text + 5 in v0 and v1. */
SFA_FUNC(0883296C, time_text) {
    gaddr text = ARG(0);
    int32_t minutes = (int8_t)ARG(1), seconds = (int8_t)ARG(2), frames = (int8_t)ARG(3);
    int32_t hundredths = (int16_t)(frames * 5 / 3);
    *B(text) = (uint8_t)(minutes / 10 + 0x30);
    *B(text + 1) = (uint8_t)(minutes % 10 + 0x30);
    *B(text + 2) = 0x27;
    *B(text + 3) = (uint8_t)(seconds / 10 + 0x30);
    *B(text + 4) = (uint8_t)(seconds % 10 + 0x30);
    *B(text + 5) = 0x22;
    DIV(c, (uint32_t)hundredths, 10);
    *B(text + 6) = (uint8_t)(c->lo + 0x30);
    *B(text + 7) = (uint8_t)(c->hi + 0x30);
    *B(text + 8) = 0;
    RETURN(text + 4); c->r[3] = text + 5;
}

/* ---- the next opponents out of the list ---- */

#define OPPONENT_CHOICES_Y 0x095179B0u   /* u8 by place: the choice */
#define OPPONENT_ENTRIES   0x095179F8u   /* four bytes by place: +2 / +3 the characters */
#define Y_PLACE            20            /* s16 */

/* (x, y): the next place in the opponents' list: one opponent (the first side's fighter when x's +53
   is 2, else the second's) takes its choice and character; with a line-up the two partners take the
   choice and a character each. Gives the line-up. */
SFA_FUNC(0882FFE4, next_opponent) {
    gaddr x = ARG(0), y = ARG(1);
    int32_t lineup = S16(y + Y_LAYOUT);
    *H(y + Y_PLACE) = (uint16_t)(S16(y + Y_PLACE) + 1);
    uint32_t place = (uint32_t)(int32_t)S16(y + Y_PLACE);
    uint8_t choice = *B(OPPONENT_CHOICES_Y + place);
    gaddr entry = OPPONENT_ENTRIES + (place << 2);
    if (lineup == 0) {
        gaddr f = fighter_at(S8(x + 53) == 2 ? 0 : 1);
        *B(f + 386) = choice;
        *B(f + F_CHARACTER) = *B(entry + 2);
    } else {
        *B(fighter_at(3) + 386) = choice; *B(fighter_at(2) + 386) = choice;
        *B(fighter_at(2) + F_CHARACTER) = *B(entry + 2);
        *B(fighter_at(3) + F_CHARACTER) = *B(entry + 3);
    }
    RETURN((uint32_t)lineup);
}

/* ---- the two-on-one fight's set-up, a table byte picked, a stored block started ---- */

#define PAIR_WAIT_WORDS (PAIR_RECORD + 16)   /* two s16 */
#define PICKS_BY_N     0x08A0F604u   /* s8 by n */
#define PICKS_BY_79    0x08A0F62Eu   /* s8 by +79 - 7 */
#define STORED_BLOCKS  (0x09517A78u + 924)   /* three words */
#define OWN_PLACE_1    0x0951CE68u
#define OWN_PLACE_2    0x0951D910u
#define F_STORED       815

void f_08824AA0(Cpu *c);   /* (x, y): the fight's step */
void f_088D7C1C(Cpu *c);   /* (kind, 1) */
void f_08838D48(Cpu *c);   /* (place, block): the stored block started */

/* (x, y): the first time: y's +15 and x's +72 / +43 cleared, the fighting side's first fighter hidden,
   fighters 3 and 4 the characters 0x1E and 0x1F with choice 0; in mode 7 their +413 set, y's +107 and
   the partners' waits cleared. Afterwards the fight's step. */
SFA_FUNC(08825130, partners_setup) {
    gaddr x = ARG(0), y = ARG(1);
    if (*H(x + 8) != 0) { f_08824AA0(c); return; }
    *H(x + 8) = 1;
    *B(y + 15) = 0;
    *B(x + 72) = 0;
    uint32_t side = (uint32_t)S8(x + G_SIDES_57) & 1;
    *B(x + 43) = 0;
    *B(fighter_at(side) + 1) = 0;
    *B(fighter_at(2) + F_CHARACTER) = 0x1E; *B(fighter_at(3) + F_CHARACTER) = 0x1F;
    *B(fighter_at(2) + 386) = 0; *B(fighter_at(3) + 386) = 0;
    if (S8(x + G_MODE_FR) == 7) {
        *B(fighter_at(2) + 413) = 1; *B(fighter_at(3) + 413) = 1;
        *B(y + 107) = 0;
        *H(PAIR_WAIT_WORDS + 2) = 0; *H(PAIR_WAIT_WORDS) = 0;
    }
}

/* (x, n): x's +98 its first halfword, +100 a byte: below 7 at +79 the byte for n (a random one of the
   0x29 for n 0x29 when 0x088D7C1C says 0), else the byte for +79. */
SFA_FUNC(08831A78, pick_table_byte) {
    gaddr x = ARG(0);
    int32_t n = (int16_t)ARG(1);
    int32_t v = S8(x + 79);
    *H(x + 98) = *H(x);
    if (v >= 7) { *H(x + 100) = (uint16_t)S8(PICKS_BY_79 + (uint32_t)v - 7); return; }
    ARG(0) = (uint32_t)v; ARG(1) = 1; f_088D7C1C(c);
    if (RESULT == 0 && n == 0x29) {
        f_08821368(c);
        DIV(c, RESULT, 0x29);
        n = (int16_t)c->hi;
    }
    *H(x + 100) = (uint16_t)S8(PICKS_BY_N + (uint32_t)n);
}

/* (fighter, which): +815 whether a stored block is there for `which` (0 - 2); one there is started at
   the fighter's own place. */
SFA_FUNC(08838C88, stored_block_start) {
    gaddr fighter = ARG(0);
    uint32_t which = ARG(1);
    gaddr place = S8(fighter + F_ID) != 0 ? OWN_PLACE_2 : OWN_PLACE_1;
    *B(fighter + F_STORED) = 0;
    if (which >= 3 || *W(STORED_BLOCKS + which * 4) == 0) return;
    *B(fighter + F_STORED) = 1;
    if (which != 0) { c->r[8] = 1; c->r[9] = 2; }   /* as the PSP code leaves them */
    ARG(0) = place; ARG(1) = *W(STORED_BLOCKS + which * 4); f_08838D48(c);
}

/* ---- who leads on vitality, a random fighter 2 ---- */

void f_08828308(Cpu *c); void f_08828200(Cpu *c); void f_0882AC40(Cpu *c);   /* (a, b): the leader by mode */
void f_0883021C(Cpu *c);   /* (character): its value */

/* (a, b): who leads on vitality: mode 0x12 its own way; else the plain way in the first kind, the
   handicapped way otherwise. */
SFA_FUNC(08828184, vitality_lead_by_mode) {
    gaddr a = ARG(0), b = ARG(1);
    if (S8(a + G_MODE_FR) == 0x12) f_08828308(c);
    else if (S8(b + Y_79) == 0) f_08828200(c);
    else f_0882AC40(c);
}

/* (-, y): fighter 2 becomes a random opponent (its character, choice, +438 and +1173), and y's +100
   the character's value. */
SFA_FUNC(0882FABC, random_fighter_2) {
    gaddr y = ARG(1), f = fighter_at(1);
    ARG(0) = f + 0x152; ARG(1) = f + 0x182; ARG(2) = f + 0x1B6; ARG(3) = f + 0x495;
    f_0882F9D0(c);
    ARG(0) = (uint32_t)(int32_t)S8(f + F_CHARACTER); f_0883021C(c);
    *H(y + 100) = (uint16_t)RESULT;
}

/* ---- the fight task's sub-step ---- */

void f_08837690(Cpu *c);
void f_08887AFC(Cpu *c);
void f_0883771C(Cpu *c);
void f_088379B8(Cpu *c);
void f_0880B6CC(Cpu *c);

/* A step handler called as the PSP code calls it: (subject, the handler) in a0 / a1, s0 the subject (the
   handlers read it there), behind a frame of its own that keeps the return address. */
static void step_call_fight(Cpu *c, uint32_t handler, gaddr subject, uint32_t s0) {
    uint32_t back = c->r[31], keep = c->r[16];
    c->r[29] -= 0x20;
    c->r[16] = s0;
    ARG(0) = subject; ARG(1) = handler;
    rt_call_indirect(c, handler);
    c->r[29] += 0x20;
    c->r[16] = keep; c->r[31] = back;
}

/* (): the fight task's sub-step (GAME + 8 into the table 0x08A123A4, with 0x08B01F90), then
   0x08837690, 0x08887AFC, 0x0883771C, 0x088379B8 and 0x0880B6CC. */
SFA_FUNC(0883D368, fight_substep_run) {
    gaddr handler = *W(0x08A123A4u + (uint32_t)*H(GAME + 8) * 4);
    step_call_fight(c, handler, 0x08B01F90u, c->r[16]);
    f_08837690(c);
    f_08887AFC(c);
    f_0883771C(c);
    f_088379B8(c);
    f_0880B6CC(c);
}

/* ---- marks, callbacks, kinds with their mark, the side by line-up, five copied ---- */

void f_089E3A68(Cpu *c);
void f_089E3A70(Cpu *c);

/* (base, n): the n-th byte (from 1) of the list at base + 0x17A becomes 4 when it is 0. */
SFA_FUNC(08825BE0, list_17a_mark) {
    gaddr p = ARG(0) + 0x17A + ((ARG(1) & 0xFF) - 1);
    if (S8(p) == 0) *B(p) = 4;
}

/* (): registers the two callbacks 0x0881686C and 0x088168C8 with the library (0x089E3A68, 0x089E3A70). */
SFA_FUNC(08816840, callbacks_register) {
    ARG(0) = 0x0881686Cu; f_089E3A68(c);
    ARG(0) = 0x088168C8u; f_089E3A70(c);
}

/* (kind, mark): the kind's byte; with the mark 255, kind 4 becomes 0x12 and kind 6 0x14. */
SFA_FUNC(0882EB74, kind_with_mark) {
    uint32_t kind = ARG(0) & 0xFF, v = kind;
    if ((ARG(1) & 0xFF) == 0xFF) {
        if (kind == 4) v = 0x12;
        if (kind == 6) v = 0x14;
    }
    RETURN(v & 0xFF);
}

/* (battle): which side its current fighter (+112) is on, by line-up (+56): the first two fighters 0
   (1 in line-up 3), the others 3 (2 in line-up 3). */
SFA_FUNC(088261A0, side_by_lineup) {
    gaddr b = ARG(0);
    int first = S8(*W(b + 112) + 337) < 2;
    if (S16(b + 56) == 3) RETURN(first ? 1 : 2);
    else RETURN(first ? 0 : 3);
}

/* (object, words): five words copied to the object's +0x9C. */
SFA_FUNC(08838D48, copy_five_to_9c) {
    gaddr to = ARG(0) + 0x9C, from = ARG(1);
    for (uint32_t i = 0; i < 5; i++) *W(to + 4 * i) = *W(from + 4 * i);
}

/* ---- whether a character may be picked ---- */

#define TAKEN_CHARACTERS 0x09517988u   /* the characters already taken */

void f_08831798(Cpu *c);   /* (character): its kind */

/* (character, n, list): 1 when the character may be picked: not among the n already taken (4 neither
   with 0x12 there, 6 neither with 0x14), not of the last one's kind, and not in the list before its
   0xFF end. */
SFA_FUNC(0882F024, character_free) {
    uint32_t ch = ARG(0) & 0xFF, n = ARG(1) & 0xFF;
    gaddr list = ARG(2);
    RETURN(0);
    for (uint32_t j = 0;; j = (j + 1) & 0xFF) {
        for (uint32_t i = 0; (int32_t)i < (int32_t)n; i = (i + 1) & 0xFF) {
            uint32_t x = *B(TAKEN_CHARACTERS + i);
            if (x == ch || (ch == 4 && x == 0x12) || (ch == 6 && x == 0x14)) { RETURN(0); return; }
        }
        if ((int32_t)n > 0) {
            ARG(0) = *B(TAKEN_CHARACTERS + n - 1); f_08831798(c);
            uint32_t last_kind = RESULT;
            ARG(0) = ch; f_08831798(c);
            if (last_kind == RESULT) { RETURN(0); return; }
        }
        uint32_t y = *B(list + j);
        if (y == ch) { RETURN(0); return; }
        if (y == 0xFF) { RETURN(1); return; }
    }
}

/* ---- the CPU's next opponent: at random, or from its rows ---- */

#define CPU_AVOID_LISTS 0x08A0EA24u   /* by character: the characters it never picks */
#define CPU_ROWS        0x08A0ECC0u   /* by character: 11-byte rows (character, chances by n), 0xFF ends */

/* (fighter, n): a random character (0 - 41) allowed against the n taken and the fighter's own list. */
SFA_FUNC(0882EEE8, cpu_pick_random) {
    gaddr f = ARG(0);
    uint32_t n = ARG(1) & 0xFF, ch;
    do {
        f_08821368(c);
        DIV(c, RESULT, 0x2A);
        ch = c->hi & 0xFF;
        ARG(0) = ch; ARG(1) = n; ARG(2) = *W(CPU_AVOID_LISTS + ((uint32_t)(int32_t)S8(f + F_CHARACTER) << 2)); f_0882F024(c);
    } while (RESULT == 0);
    RETURN(ch);
}

/* (fighter, n): the CPU's next opponent from the fighter's rows: a row is taken when a random number
   comes under its chance for n and its character is allowed (against an empty list, kept on the stack
   as the PSP code passes it); gives that row's character, or 0xFF. */
SFA_FUNC(0882EF74, cpu_pick_rows) {
    gaddr f = ARG(0);
    uint32_t n = ARG(1) & 0xFF;
    gaddr row = *W(CPU_ROWS + ((uint32_t)(int32_t)S8(f + F_CHARACTER) << 2));
    frame_alloc(c, 0x30);
    gaddr none = frame_at(c, 16);
    *B(none) = 0xFF;
    for (; *B(row) != 0xFF; row += 11) {
        f_08821368(c);
        if ((int32_t)RESULT >= (int32_t)*B(row + n + 1)) continue;
        ARG(0) = *B(row); ARG(1) = n; ARG(2) = none; f_0882F024(c);
        if (RESULT != 0) break;
    }
    RETURN(*B(row));
    frame_free(c, 0x30);
}

/* ---- SURVIVAL's pieces ---- */

void f_088969BC(Cpu *c);   /* (palette, slot, count) */

/* (): with three free in the pool, three pieces of kind 0xD (types 4 - 6: the second at y 0x100 falling
   at -16, the third at y 0 rising at 16); then a list-4 piece of type 1 and four of the stage's
   palettes into slot 0x1B. */
SFA_FUNC(08881CF0, survival_objects) {
    if (S8(FREE_32) >= 3) {
        ARG(0) = 0xD; ARG(1) = 4; f_08822EAC(c);
        ARG(0) = 0xD; ARG(1) = 5; f_08822EAC(c);
        gaddr second = RESULT;
        *W(second + 20) = 0x1000000u; *W(second + 100) = 0xFFF00000u;
        ARG(0) = 0xD; ARG(1) = 6; f_08822EAC(c);
        gaddr third = RESULT;
        *W(third + 20) = 0; *W(third + 100) = 0x100000u; *B(third + 10) = 1;
    }
    ARG(0) = 4; ARG(1) = 1; f_08823338(c);
    gaddr n = RESULT;
    *H(n + 98) = 0x10;
    *W(n + 104) = 8;
    ARG(0) = ((uint32_t)(int32_t)S16(BATTLE + 102) << 2) + 0x68D; ARG(1) = 0x1B; ARG(2) = 4; f_088969BC(c);
}

/* ---- the music's pace ---- */

void f_08836E60(Cpu *c);   /* (n): the pace raised */
void f_088369C8(Cpu *c); void f_08836E90(Cpu *c); void f_088369AC(Cpu *c);

/* (): the music's pace by the clock (0xA under 20, 6, 4, 6, 0x10 from 80), by the leader's health for a
   person (-8 under 16, 0, 8, 0xA, 0x10 from 112) and by BATTLE +13 (2 with no leader, -8 for the CPU);
   then the music's steps. Not with both players fighting or in fight state 7. */
SFA_FUNC(08836F24, music_pace) {
    if (S8(GAME + 57) == 3 || S8(BATTLE + 79) == 7) return;
    int32_t clock = S8(BATTLE + 9);
    ARG(0) = (uint32_t)(clock >= 80 ? 0x10 : clock >= 60 ? 6 : clock >= 40 ? 4 : clock >= 20 ? 6 : 0xA);
    f_08836E60(c);
    gaddr f = *W(BATTLE + 112);
    if (f != 0 && S8(f + 373) == 0) {
        int32_t h = S16(f + 112);
        ARG(0) = (uint32_t)(int32_t)(int16_t)(h >= 112 ? 0x10 : h >= 80 ? 0xA : h >= 48 ? 8 : h >= 16 ? 0 : -8);
        f_08836E60(c);
    }
    int32_t k = S8(BATTLE + 13);
    if (k != 0) {
        gaddr g = *W(BATTLE + 112);
        ARG(0) = (uint32_t)(int32_t)(int16_t)(g == 0 ? 2 : S8(g + 373) != 0 ? -8 : k);
        f_08836E60(c);
    }
    f_088369C8(c); f_08836E90(c); f_088369AC(c);
}

/* ---- the arcade route ---- */

#define ROUTE_KINDS    0x08A0ED68u   /* 10 bytes by route group: the stages' kinds */
#define ROUTE_NOTED    0x095179B0u   /* u8 by stage: its kind */
#define RIVALS         0x08A0E7D8u   /* u8 by character: stage 4's rival */
#define BOSSES_8       0x08A0E784u   /* u8 by character */
#define BOSSES_9       0x08A0E7AEu
#define G_AFTER_29     192

void f_0882134C(Cpu *c);   /* (n, side) */

/* (-, route, fighter): the arcade route for the fighter: 0x0882134C (0x1C3 + the route's +33, side),
   then for stages 0 - 9 their kinds noted and their opponents: stage 4 the fighter's rival, 8 and 9 the
   bosses, the others the CPU's pick from its rows, or at random. After opponent 0x29 the next one is
   kept at GAME +192; on stages of kind 0xFF, 4 becomes 0x12 and 6 becomes 0x14. */
SFA_FUNC(0882ECD0, arcade_route_make) {
    gaddr s = ARG(1), f = ARG(2);
    *B(s + 48) = (uint8_t)S8(f + 337);
    ARG(0) = ((uint32_t)(int32_t)S8(s + 33) + 0x1C3) & 0xFFFF; ARG(1) = (uint32_t)(int32_t)S8(f + 337); f_0882134C(c);
    for (uint32_t i = 0; i < 10; i++) {
        uint32_t group = (uint32_t)S8(s + 34) & 0xF;
        gaddr out = TAKEN_CHARACTERS + i;
        *B(ROUTE_NOTED + i) = *B(ROUTE_KINDS + ((10u * group) & 0xFF) + i);
        uint32_t ch = (uint32_t)(int32_t)S8(f + 338);
        if (i == 4) *B(out) = *B(RIVALS + ch);
        else if (i == 8) *B(out) = *B(BOSSES_8 + ch);
        else if (i == 9) *B(out) = *B(BOSSES_9 + ch);
        else {
            ARG(0) = f; ARG(1) = i; f_0882EF74(c);
            if (RESULT == 0xFF) { ARG(0) = f; ARG(1) = i; f_0882EEE8(c); }
            *B(out) = (uint8_t)RESULT;
        }
        if (i > 0 && *B(out - 1) == 0x29) *B(GAME + G_AFTER_29) = *B(out);
        if (*B(ROUTE_NOTED + i) == 0xFF) {
            if (*B(out) == 4) *B(out) = 0x12;
            if (*B(out) == 6) *B(out) = 0x14;
        }
    }
}

/* ---- the grid menu ---- */

#define GRID_CURSOR    0x08B01F58u   /* +0 row, +1 column, +2 columns, +3 */
#define GRID_PAD_1     0x08E75BA0u   /* 44 bytes: the pad as the menu reads it */
#define GRID_PAD_2     0x08E75BCCu
#define GRID_KINDS     0x08A1223Cu   /* u8 by +124 + +118 - 1 */

void f_08821B6C(Cpu *c);   /* (cursor, pad): moved */
void f_0882E0D0(Cpu *c);   /* (-, cursor, columns, row) */
void f_0887C4CC(Cpu *c);   /* (bank, sound, volume) */

/* (menu, a1): the pad (by +53 bit 0) copied into the frame; a pick (+12 bits 7 / 15) moves the menu on
   with the cue 0x39; a cancel (bit 8) moves it on with +18 = 1 and the cue 0x2F; otherwise the grid
   cursor moves by the pad. +10 takes the cursor's column, then 0x0883A6E0 draws it. The pad is passed
   in the frame, so it stays. */
SFA_FUNC(0883A490, grid_menu) {
    gaddr o = ARG(0), a1 = ARG(1);
    frame_alloc(c, 0x50);
    gaddr pad = frame_at(c, 16), from = (S8(o + 53) & 1) ? GRID_PAD_1 : GRID_PAD_2;
    for (int i = 0; i < 11; i++) *W(pad + 4 * i) = *W(from + 4 * i);
    uint32_t pressed = *W(pad + 12);
    if (pressed & 0x8080) { *H(o + 6) = (uint16_t)(*H(o + 6) + 1); ARG(0) = 0; ARG(1) = 0x39; ARG(2) = 0xC0; f_0887C4CC(c); }
    else if (pressed & 0x100) {
        *H(o + 6) = (uint16_t)(*H(o + 6) + 1);
        *H(o + 18) = 1;
        ARG(0) = 0; ARG(1) = 0x2F; ARG(2) = 0xC0; f_0887C4CC(c);
    } else { ARG(0) = GRID_CURSOR; ARG(1) = pad; f_08821B6C(c); }
    *H(o + 10) = *B(GRID_CURSOR + 1);
    ARG(0) = o; ARG(1) = a1; f_0883A6E0(c);
    frame_free(c, 0x50);
}

/* (menu, a1): the grid menu's start: a1's +22 from GRID_KINDS (when +118 is set), +18 / +8 / +10
   cleared, on a step, the grid cursor reset (column 0 of 3, no row), 0x0882E0D0, three list-0x11
   pieces (types 0, 1, 3) and its first frame. */
SFA_FUNC(0883A3CC, grid_menu_start) {
    gaddr o = ARG(0), a1 = ARG(1);
    int32_t k = S8(o + 118);
    if (k != 0) *B(a1 + 22) = *B(GRID_KINDS + ((*B(o + 124) + (uint32_t)k - 1) & 0xFF));
    *H(o + 18) = 0;
    *H(o + 6) = (uint16_t)(*H(o + 6) + 1);
    *H(o + 8) = 0; *H(o + 10) = 0;
    *B(GRID_CURSOR + 1) = 0; *B(GRID_CURSOR + 2) = 3; *B(GRID_CURSOR) = 0xFF; *B(GRID_CURSOR + 3) = 0;
    ARG(0) = 0x08B00000u; ARG(1) = GRID_CURSOR; ARG(2) = 3; ARG(3) = 0xFF; f_0882E0D0(c);
    static const uint32_t TYPES[3] = { 0, 1, 3 };
    for (int i = 0; i < 3; i++) { ARG(0) = 0x11; ARG(1) = TYPES[i]; f_08823338(c); }
    ARG(0) = o; ARG(1) = a1; f_0883A490(c);
}

/* ---- a six-item menu ---- */

#define MENU6_CURSOR   0x08B01F34u   /* s8 */
#define MENU6_REPEAT   0x08B01F35u   /* s8: frames to the next repeat */
#define MENU6_TITLE    0x089FE160u

void f_0880A6CC(Cpu *c); void f_08887AFC(Cpu *c); void f_0880B6CC(Cpu *c); void f_088D2B5C(Cpu *c);

/* The cursor moved one way or the other with the cue 0x38. */
static void menu6_move(Cpu *c, int by) {
    *B(MENU6_CURSOR) = (uint8_t)(S8(MENU6_CURSOR) + by);
    ARG(0) = 0; ARG(1) = 0x38; ARG(2) = 0xC0; f_0887C4CC(c);
}

/* (menu, choice): the pad (by +53 bit 0): a press of bit 2 / 3 moves the cursor on / back (wrapping over
   0 - 5) with the repeat at 20 frames; holding them repeats every 6. The cursor goes to the choice's
   +159. On a pick (+12 bits 7 / 15) the choice's +56 is set (3 for items 3 and 4; item 5 by +53: 1 with
   +154 cleared or 2 with +154 = 1), +155 = 1 for item 2, the menu on a step and the cue 0x39; on cancel
   (bit 8) +159 cleared, on a step and the cue 0x2F. Then the title and 0x08887AFC, 0x0880B6CC,
   0x088D2B5C. */
SFA_FUNC(088304FC, menu6_cursor) {
    gaddr o = ARG(0), ch = ARG(1);
    gaddr pad = (S8(o + 53) & 1) ? GRID_PAD_1 : GRID_PAD_2;
    uint32_t pressed = *W(pad + 12), held = *W(pad + 4);
    if (pressed & 4) { *B(MENU6_REPEAT) = 0x14; menu6_move(c, 1); }
    else if (pressed & 8) { *B(MENU6_REPEAT) = 0x14; menu6_move(c, -1); }
    else if (held & 0xC) {
        *B(MENU6_REPEAT) = (uint8_t)(S8(MENU6_REPEAT) - 1);
        if (S8(MENU6_REPEAT) < 0) { *B(MENU6_REPEAT) = 6; menu6_move(c, (held & 4) ? 1 : -1); }
    }
    *B(MENU6_CURSOR) = (uint8_t)((S8(MENU6_CURSOR) + 6) % 6);
    *B(ch + 159) = (uint8_t)S8(MENU6_CURSOR);
    pressed = *W(pad + 12);
    if (pressed & 0x8080) {
        int32_t item = S8(ch + 159);
        if (item == 3 || item == 4) *H(ch + 56) = 3;
        if (item == 5) {
            int32_t m = S8(o + 53);
            if (m & 1) { *H(ch + 56) = 1; *B(ch + 154) = 0; }
            else if (m & 2) { *H(ch + 56) = 2; *B(ch + 154) = 1; }
        }
        if (item == 2) *B(ch + 155) = 1;
        *H(o + 4) = (uint16_t)(*H(o + 4) + 1);
        ARG(0) = 0; ARG(1) = 0x39; ARG(2) = 0xC0; f_0887C4CC(c);
    } else if (pressed & 0x100) {
        *B(ch + 159) = 0;
        *H(o + 4) = (uint16_t)(*H(o + 4) + 1);
        ARG(0) = 0; ARG(1) = 0x2F; ARG(2) = 0xC0; f_0887C4CC(c);
    }
    ARG(0) = MENU6_TITLE; ARG(1) = 2; ARG(2) = 0x40; ARG(3) = 5; ARG(4) = 0xB; f_0880A6CC(c);
    f_08887AFC(c);
    f_0880B6CC(c);
    f_088D2B5C(c);
}

/* ---- a fight's step that sets it up first ---- */

void f_088BDE40(Cpu *c); void f_088BDFBC(Cpu *c);

/* (a, b): a's first step (+6 at 0) sets the fight up (0x088BDE40), its later ones run 0x088BDFBC; then
   the frame's last routine. The set-up waits, so the frame and the caller's return address stay. */
SFA_FUNC(088BDDE8, fight_b_step) {
    gaddr a = ARG(0);
    uint32_t back = return_address(c);
    frame_alloc(c, 0x20);
    if (*H(a + 6) == 0) f_088BDE40(c); else f_088BDFBC(c);
    f_0880B6CC(c);
    frame_free(c, 0x20);
    set_return_address(c, back);
}

/* ---- a three-item menu, and the grid cursor ---- */

#define MENU3_LABELS   0x08A3F340u   /* u32: the last of three labels */
#define MENU3_TITLE    0x08A014E0u

void f_088D5E7C(Cpu *c); void f_088E348C(Cpu *c); void f_088D55F8(Cpu *c); void f_088E376C(Cpu *c);
void f_088D561C(Cpu *c);

/* (menu): a three-item menu. While 0x088D5E7C says it is idle, +20 counts down and at 0 the menu is
   picked (0x088E348C (menu, 1), +20 cleared, cursor 2, on a step). Otherwise +20 counts down too (at 0
   cursor 2 and picked); before then the first pad moves the cursor (+22) up (bit 3) or down (bit 2)
   with the sound 0x088D55F8, or once 0x088E376C allows it the button (bit 7, sound 0x088D561C) picks;
   the cursor wraps over 0 - 2; a pick moves it on a step, clears +20 and runs 0x088E348C (menu, 1).
   Then the three labels are drawn at y 0x90 (their x by mode 6 or not, the cursor's one lit). In mode
   6 the title is drawn too. */
SFA_FUNC(088E9AE0, menu3_cursor) {
    gaddr o = ARG(0);
    f_088D5E7C(c);
    int16_t t = (int16_t)(S16(o + 20) - 1);
    *H(o + 20) = (uint16_t)t;
    if (RESULT != 0) {
        if (t == 0) {
            ARG(0) = o; ARG(1) = 1; f_088E348C(c);
            *H(o + 20) = 0; *H(o + 22) = 2;
            *H(o + 4) = (uint16_t)(*H(o + 4) + 1);
        }
    } else {
        int picked = 0;
        if (t == 0) { *H(o + 22) = 2; picked = 1; }
        else {
            uint32_t pressed = *W(GRID_PAD_1 + 12);
            ARG(0) = pressed & 4; ARG(1) = pressed & 8;
            if (pressed & 8) { f_088D55F8(c); *H(o + 22) = (uint16_t)(S16(o + 22) - 1); }
            else if (pressed & 4) { f_088D55F8(c); *H(o + 22) = (uint16_t)(S16(o + 22) + 1); }
            else {
                f_088E376C(c);
                if (RESULT != 0) {
                    ARG(0) = *W(GRID_PAD_1 + 12) & 0x80;
                    if (ARG(0) != 0) { f_088D561C(c); picked = 1; }
                }
            }
        }
        if (S16(o + 22) >= 3) *H(o + 22) = 0;
        if (S16(o + 22) < 0) *H(o + 22) = 2;
        if (picked) {
            *H(o + 20) = 0;
            *H(o + 4) = (uint16_t)(*H(o + 4) + 1);
            ARG(0) = o; ARG(1) = 1; f_088E348C(c);
        }
        for (int32_t i = 2; i >= 0; i--) {
            uint32_t x = S8(o + 114) == 6 ? 0xC4 - 13 * (uint32_t)(2 - i) : 0xBD - 16 * (uint32_t)(2 - i);
            ARG(0) = *W(MENU3_LABELS - 4 * (uint32_t)(2 - i)); ARG(1) = 3; ARG(2) = 0x90; ARG(3) = x; ARG(4) = S16(o + 22) == i ? 3 : 9;
            f_0880A6CC(c);
        }
    }
    if (S8(o + 114) == 6) { ARG(0) = MENU3_TITLE; ARG(1) = 2; ARG(2) = 0x58; ARG(3) = 5; ARG(4) = 0xB; f_0880A6CC(c); }
}

/* A grid axis's place moved back or on, wrapping over its count. */
static void grid_back(gaddr at, gaddr count) {
    int32_t v = (int32_t)*B(at) - 1;
    *B(at) = (uint8_t)(v >= 0 ? v : (int32_t)*B(count) - 1);
}
static void grid_on(gaddr at, gaddr count) {
    int32_t v = (int32_t)*B(at) + 1;
    *B(at) = (uint8_t)(v < (int32_t)*B(count) ? (v & 0xFF) : 0);
}

static void grid_cue(Cpu *c) { ARG(0) = 0; ARG(1) = 0x38; ARG(2) = 0xC0; f_0887C4CC(c); }

/* One axis: `at` of `count` with its repeat (`repeat`): a press moves it with the cue and the repeat at
   0x20; holding it repeats every 8; nothing pressed or held resets the repeat. An axis of fewer than
   two places does not move. */
static void grid_axis(Cpu *c, gaddr at, gaddr count, gaddr repeat, uint32_t pressed, uint32_t held, uint32_t back, uint32_t on) {
    if (pressed & back) { if (*B(count) < 2) return; grid_cue(c); *H(repeat) = 0x20; grid_back(at, count); }
    else if (pressed & on) { if (*B(count) < 2) return; grid_cue(c); *H(repeat) = 0x20; grid_on(at, count); }
    else if (held & (back | on)) {
        if (*B(count) < 2) return;
        *H(repeat) = (uint16_t)(S16(repeat) - 1);
        if (S16(repeat) >= 0) return;
        grid_cue(c);
        *H(repeat) = 8;
        if (held & back) grid_back(at, count); else grid_on(at, count);
    } else *H(repeat) = 0x20;
}

/* (cursor, pad): a grid cursor: its column (+1 of +2, repeat +4) by the pad's bits 3 / 2 and its row
   (+0 of +3, repeat +6) by bits 1 / 0, pressed (+12) or held (+4); 0xFF marks an axis that does not
   move. The pad is copied into the frame first, so it stays. */
SFA_FUNC(08821B6C, grid_cursor) {
    gaddr o = ARG(0), pad = ARG(1);
    frame_alloc(c, 0x80);
    gaddr copy = frame_at(c, 60);
    for (int i = 0; i < 11; i++) *W(copy + 4 * i) = *W(pad + 4 * i);
    if (*B(o + 1) != 0xFF) grid_axis(c, o + 1, o + 2, o + 4, *W(copy + 12), *W(copy + 4), 8, 4);
    if (*B(o) != 0xFF) grid_axis(c, o, o + 3, o + 6, *W(copy + 12), *W(copy + 4), 2, 1);
    frame_free(c, 0x80);
}


void f_0880ABD4(Cpu *c);
void f_088215C4(Cpu *c);
void f_08821F58(Cpu *c);
void f_08821F9C(Cpu *c);
void f_0882B578(Cpu *c);
void f_088D2B5C(Cpu *c);

/* (p): 19 bytes from p cleared (left: a0 = 19, a1 past them, a2 = 0). */
SFA_FUNC(0883D44C, clear_19_bytes) {
    gaddr p = ARG(0);
    for (uint32_t i = 0; i < 19; i++) *B(p + i) = 0;
    ARG(0) = 19; ARG(1) = p + 19; ARG(2) = 0;
}

/* The end of a routine with s0..s3 kept (0x30 frame): s1's +6 = 4 and +18 cleared. */
SFA_FUNC(08827CEC, tail_s1_6_is_4) {
    ARG(0) = 4;
    *H(c->r[17] + 6) = 4;
    *H(c->r[17] + 18) = 0;
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28); c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (a0, obj): 0x0882B578 (a0, obj), then obj's +4 = -1 and 0x08821F9C on (-1, obj) (0x20 frame, the
   object kept in s0). */
SFA_FUNC(0882B5CC, b578_then_end) {
    frame_open(c, 0x20, 16, 1, 20);
    gaddr s0 = set_s(c, 0, ARG(1));
    call(c, f_0882B578, 0x0882B5E0u);
    ARG(0) = 0xFFFFFFFFu;
    *B(s0 + 4) = 0xFF;
    call(c, f_08821F9C, 0x0882B5ECu);
    frame_close(c, 0x20, 16, 1, 20);
}

/* (p): 19 bytes from p cleared, then its +9 set to 1 (left: a1 = 1, a2 past them, a3 = 0). */
SFA_FUNC(0883E04C, clear_19_bytes_set_9) {
    gaddr p = ARG(0);
    for (uint32_t i = 0; i < 19; i++) *B(p + i) = 0;
    ARG(2) = p + 19; ARG(3) = 0; ARG(1) = 1;
    *B(p + 9) = 1;
}

/* (obj): its +1 becomes 3 when the byte at 0x09523C64 is 0x11, else 5. */
SFA_FUNC(0883D534, obj_1_by_3c64) {
    ARG(2) = (uint32_t)S8(0x09523C60u + 4);
    ARG(1) = ARG(2) == 0x11 ? 3 : 5;
    *B(ARG(0) + 1) = (uint8_t)ARG(1);
}

/* (obj): set up: +148 = 3, +86 = 0x1D, +84 = 8, +18 = 0xD0, +22 = 0xD8. */
SFA_FUNC(088405B0, obj_setup_d0_d8) {
    gaddr o = ARG(0);
    *W(o + 148) = 3;
    *H(o + 86) = 0x1D;
    *H(o + 84) = 8;
    *H(o + 18) = 0xD0;
    *H(o + 22) = 0xD8;
}

/* The end of a routine with s0..s3 kept at +24 on (0x30 frame): s1's +38 and +72 and s0's +14 set
   to -1, s0's +15 and +45 cleared, then 0x08821F58. */
SFA_FUNC(08829AE0, tail_reset_then_21f58) {
    ARG(0) = 0xFFFFFFFFu;
    *B(c->r[17] + 38) = 0xFF;
    *B(c->r[16] + 14) = 0xFF;
    *B(c->r[17] + 72) = 0xFF;
    *B(c->r[16] + 15) = 0;
    *B(c->r[16] + 45) = 0;
    call(c, f_08821F58, 0x08829AFCu);
    c->r[16] = *W(c->r[29] + 24); c->r[17] = *W(c->r[29] + 28); c->r[18] = *W(c->r[29] + 32);
    c->r[19] = *W(c->r[29] + 36); c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* (obj): the handler its +6 (a half-word) picks from the table at 0x08A12348, then 0x088D2B5C (0x20
   frame; the handler left in a2, the table in a3). */
SFA_FUNC(0883BC3C, step_by_6_then_d2b5c) {
    frame_ra_in(c);
    ARG(3) = 0x08A12348u;
    ARG(2) = *W((*H(ARG(0) + 6) << 2) + 0x08A12348u);
    rt_call_indirect(c, ARG(2));
    call(c, f_088D2B5C, 0x0883BC6Cu);
    frame_out(c);
}

/* (obj): moved by +96 until its +18 is 0x100, then 0x088215C4 (0x20 frame). */
SFA_FUNC(0883F60C, move_x_to_100_then_215c4) {
    frame_ra_in(c);
    ARG(1) = (uint32_t)S16(ARG(0) + 18);
    ARG(2) = 0x100;
    if (ARG(1) != 0x100) {
        ARG(2) = *W(ARG(0) + 96);
        ARG(1) = *W(ARG(0) + 16) + ARG(2);
        *W(ARG(0) + 16) = ARG(1);
    }
    call(c, f_088215C4, 0x0883F63Cu);
    frame_out(c);
}

/* (rec): +0 = 1, +2 = 2, +4 = 4, +6..+10 cleared, then 0x0880ABD4 (0x10 frame). */
SFA_FUNC(088D218C, rec_124_then_abd4) {
    frame_ra_in_at(c, 0x10, 0);
    ARG(2) = 2;
    *H(ARG(0)) = 1;
    ARG(1) = 4;
    *H(ARG(0) + 2) = 2;
    *H(ARG(0) + 4) = 4;
    *H(ARG(0) + 6) = 0;
    *H(ARG(0) + 8) = 0;
    *H(ARG(0) + 10) = 0;
    call(c, f_0880ABD4, 0x088D21BCu);
    frame_out_at(c, 0x10, 0);
}



/* How many of the two fighters (0x092E3EA0, 0x092E4338) have 10 at +338: the first sets v0 to 1 (v0
   is left as it was when it does not), the second adds one. */
SFA_FUNC(08961384, count_338_is_10) {
    ARG(1) = (uint32_t)S8(0x092E3EA0u + 338);
    if (ARG(1) == 10) RETURN(1);
    ARG(1) = (uint32_t)S8(0x092E4338u + 338);
    if (ARG(1) == 10) c->r[2] += 1;
}

/* (rec, mask): 0 when the rec's kind (+0) is 0; otherwise its +12 masked by mask | 0x80 (mask |
   0x280 for kind 2), as a half-word. */
SFA_FUNC(088331E4, rec_bits_by_kind) {
    ARG(2) = *H(ARG(0));
    ARG(1) &= 0xFFFF;
    RETURN(0);
    if (ARG(2) == 0) return;
    ARG(1) = (ARG(2) == 2 ? ARG(1) | 0x280u : ARG(1) | 0x80u) & 0xFFFF;
    RETURN(*W(ARG(0) + 12) & ARG(1));
}

/* (rec): +6 = 2, +8 and +10 = 1, and the +128 of the three objects at 0x08B01F84..8C set to 2. */
SFA_FUNC(0883C328, rec_and_three_to_2) {
    *H(ARG(0) + 6) = 2;
    *H(ARG(0) + 8) = 1;
    *H(ARG(0) + 10) = 1;
    ARG(0) = *W(0x08B01F84u);
    *B(ARG(0) + 128) = 2;
    ARG(0) = *W(0x08B01F88u);
    *B(ARG(0) + 128) = 2;
    ARG(0) = *W(0x08B01F8Cu);
    *B(ARG(0) + 128) = 2;
}



void f_08821368(Cpu *c);
void f_08822F8C(Cpu *c);

/* (obj): the next step (+4), its fields reset (+9, +11, +14..+16, +20, +38 cleared, +12 = -1,
 * +13 = 6, +24 = 7). */
SFA_FUNC(0883F67C, obj_next_reset) {
    ARG(1) = *B(ARG(0) + 4) + 1u;
    *H(ARG(0) + 20) = 0;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    *H(ARG(0) + 16) = 0;
    *H(ARG(0) + 38) = 0;
    *B(ARG(0) + 15) = 0;
    *B(ARG(0) + 14) = 0;
    *B(ARG(0) + 11) = 0;
    *H(ARG(0) + 24) = 7;
    *B(ARG(0) + 9) = 0;

    *B(ARG(0) + 12) = 0xFF;
    *B(ARG(0) + 13) = 6;
}

/* A new object (0x08822F8C (5, 0)) set up: +26 = 0x80, +30 cleared, +20 = 0x10000, its +7 the low two
 * bits of 0x08821368's answer (0x20 frame). */
SFA_FUNC(088D2AC0, new_obj_5) {
    frame_s0_save(c);
    gaddr o;
    ARG(0) = 5;
    ARG(1) = 0;
    call(c, f_08822F8C, 0x088D2AD8u);
    o = RESULT;
    ARG(0) = 0x80;
    *H(o + 26) = 0x80;
    *H(o + 30) = 0;
    ARG(0) = 0x10000;
    *W(o + 20) = 0x10000;
    call(c, f_08821368, 0x088D2AF4u);
    ARG(0) = RESULT & 3;
    *B(o + 7) = (uint8_t)ARG(0);
    frame_s0_out(c);
}



void f_0880ABD4(Cpu *c);
void f_08822EAC(Cpu *c);
void f_08823338(Cpu *c);

/* (obj, rec): unless the obj's +93 is set, the byte at 0x092E891B cleared, the obj's next step (+8,
 * +10 cleared), the rec's +36 cleared and 0x0880ABD4 (rec, obj) (0x10 frame). */
SFA_FUNC(0883B0D0, next_then_abd4) {
    frame_ra_in_at(c, 0x10, 0);
    ARG(2) = ARG(1);
    ARG(3) = (uint32_t)S8(ARG(0) + 93);
    ARG(1) = ARG(0);
    ARG(0) = ARG(2);
    if (ARG(3) == 0) {
        ARG(2) = 0x092E88A0u;
        *B(0x092E88A0u + 123) = 0;
        ARG(2) = *H(ARG(1) + 8);
        *H(ARG(1) + 10) = 0;
        ARG(2) += 1;
        *H(ARG(1) + 8) = (uint16_t)ARG(2);
        *B(ARG(0) + 36) = 0;
        call(c, f_0880ABD4, 0x0883B110u);
    }
    frame_out_at(c, 0x10, 0);
}

/* 0x08822EAC (0x80, 4); its answer's +84 the half-word for the byte at 0x08B01F61 in the table at
 * 0x08A11F80; then 0x08823338 (0x16, 0) (0x20 frame). */
SFA_FUNC(0883B448, eac_80_4_then_3338) {
    frame_ra_in(c);
    ARG(0) = 0x80;
    ARG(1) = 4;
    call(c, f_08822EAC, 0x0883B45Cu);
    ARG(0) = (uint32_t)S8(0x08B01F61u);
    ARG(1) = 0x08A11F80u;
    ARG(0) = ARG(0) + ARG(0) + ARG(1);
    ARG(1) = *H(ARG(0));
    ARG(0) = 0x16;
    *H(RESULT + 84) = (uint16_t)ARG(1);
    ARG(1) = 0;
    call(c, f_08823338, 0x0883B48Cu);
    frame_out(c);
}

/* (obj, n): the n-th half-word at 0x09524A98 = the obj's +4, with 0x80 set unless bit 7 of +6 is. */
SFA_FUNC(0883BC78, list_4a98_from_obj) {
    ARG(2) = ARG(0);
    ARG(3) = (uint32_t)S8(ARG(2) + 4);
    ARG(1) = ARG(1) + ARG(1);
    ARG(0) = ARG(1) + 0x09524A98u;
    *H(ARG(0)) = (uint16_t)ARG(3);
    ARG(1) = (uint32_t)S8(ARG(2) + 6) & 0x80;
    if (ARG(1) == 0) {
        ARG(1) = (uint32_t)S16(ARG(0)) | 0x80;
        *H(ARG(0)) = (uint16_t)ARG(1);
    }
}

/* (a, b): b's +20 = a's +24 without bits 13, 14 and 29..31; b's +28 = how many bits that leaves. */
SFA_FUNC(0883CEC4, mask_and_count) {
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1);
    t0 = set_reg(c, R_T0, *W(ARG(0) + 24) & 0x5FFF9FFFu);
    ARG(0) = 0x5FFF9FFFu;
    *W(ARG(1) + 20) = t0;
    ARG(3) = 0;
    ARG(2) = 0;
    ARG(0) = 1;
    t1 = set_reg(c, R_T1, 1);
    for (;;) {
        t1 = set_reg(c, R_T1, t0 & t1);
        if (t1 != 0) ARG(3) += 1;
        ARG(2) += 1;
        int more = (int32_t)ARG(2) < 32;
        t1 = set_reg(c, R_T1, 1u << (ARG(2) & 31));
        if (!more) break;
    }
    *B(ARG(1) + 28) = (uint8_t)ARG(3);
}

/* (obj): +148 = 3, +86 = 0x1D, +84 from the table at 0x08A12A1C by the byte at 0x09517DD0, placed at (0x20, 0x30). */
SFA_FUNC(088405DC, obj_setup_1d) {
    ARG(1) = 3;
    *W(ARG(0) + 148) = 3;
    ARG(2) = 0x1D;
    *H(ARG(0) + 86) = 0x1D;
    ARG(1) = (uint32_t)S8(0x09517DD0u);
    ARG(2) = 0x08A12A1Cu;
    ARG(1) = (uint32_t)S16(ARG(1) + ARG(1) + ARG(2));
    *H(ARG(0) + 84) = (uint16_t)ARG(1);
    *H(ARG(0) + 18) = 0x20;
    *H(ARG(0) + 22) = 0x30;
}

/* 0x08822EAC (0x80, 6) owned by the record at 0x08B01F60 (+88); 0x08823338 (0x16, 1) set up: +6 = 0xD0,
 * +10 and +14 = 0xA0, +26 = 0x50 (0x20 frame). */
SFA_FUNC(0883B3F4, eac_80_6_then_3338) {
    frame_ra_in(c);
    ARG(0) = 0x80;
    ARG(1) = 6;
    call(c, f_08822EAC, 0x0883B408u);
    ARG(0) = 0x08B01F60u;
    *W(RESULT + 88) = 0x08B01F60u;
    ARG(0) = 0x16;
    ARG(1) = 1;
    call(c, f_08823338, 0x0883B420u);
    ARG(0) = 0xD0;
    ARG(1) = 0xA0;
    *H(RESULT + 6) = 0xD0;
    *H(RESULT + 10) = 0xA0;
    ARG(0) = 0x50;
    *H(RESULT + 14) = 0xA0;
    *H(RESULT + 26) = 0x50;
    frame_out(c);
}

/* 0x08822EAC (0x81, 0xE), then two of (0x80, 2) and (0x80, 3) kept at +40 and +44 of the record the
 * word at 0x08B01F80 names (the second's +78 cleared) (0x20 frame). */
SFA_FUNC(0883B498, eac_81_e_then_two) {
    frame_s0_save(c);
    gaddr o;
    ARG(0) = 0x81;
    ARG(1) = 0xE;
    call(c, f_08822EAC, 0x0883B4B0u);
    ARG(2) = 0x08B01F60u;
    ARG(0) = 0x80;
    ARG(1) = 2;
    o = *W(0x08B01F80u);
    call(c, f_08822EAC, 0x0883B4C8u);
    *W(o + 40) = RESULT;
    ARG(0) = 0x80;
    ARG(1) = 3;
    call(c, f_08822EAC, 0x0883B4D8u);
    *B(RESULT + 78) = 0;
    *W(o + 44) = RESULT;
    frame_s0_out(c);
}



void f_08816FBC(Cpu *c);

/* (obj): its +1 one up, then the seven 0x354-byte records at 0x09517E38 cleared. */
SFA_FUNC(0883E258, up_1_clear_7e38) {
    ARG(2) = (uint32_t)S8(ARG(0) + 1) + 1;
    *B(ARG(0) + 1) = (uint8_t)ARG(2);
    ARG(0) = 0x09517E38u;
    for (ARG(1) = 0; (int32_t)ARG(1) < 7; ARG(1)++, ARG(0) += 0x354) {
        ARG(3) = ARG(0);
        for (ARG(2) = 0; ARG(2) < 0x354; ARG(2)++, ARG(3)++) *B(ARG(3)) = 0;
    }
    ARG(2) = 0;
    c->r[8] = 0;
}

/* (a, b, c): kept at 0x09523C78..0x09523C80; 0x08816FBC (0, a) when b is 1; the byte at 0x0951F94B
 * cleared when b is 0xC; v0 = 0 (0x20 frame). */
SFA_FUNC(0881686C, keep_args_3c60) {
    frame_s0_save(c);
    gaddr o;
    ARG(3) = 0x09523C60u;
    *W(ARG(3) + 24) = ARG(0);
    *W(ARG(3) + 28) = ARG(1);
    *W(ARG(3) + 32) = ARG(2);
    ARG(2) = 1;
    o = ARG(1);
    if (ARG(1) == 1) { ARG(1) = ARG(0); ARG(0) = 0; call(c, f_08816FBC, 0x088168A4u); }
    ARG(0) = 0xC;
    int twelve = o == 0xC;
    ARG(0) = 0x09520000u;
    if (twelve) *B(0x0951F94Bu) = 0;
    RETURN(0);
    frame_s0_out(c);
}



void f_088215C4(Cpu *c);
void f_088D7CE0(Cpu *c);

/* (obj): while its +78 is set and it is at +5 = 1, x (+16) by +96; once x reaches +104, +5 cleared and
 * the half-word at 0x08E7591A = 1; then 0x088215C4 (0x20 frame). */
SFA_FUNC(0883FFB4, slide_to_104_flag_591a) {
    frame_ra_in(c);
    ARG(1) = (uint32_t)S8(ARG(0) + 78);
    if (ARG(1) != 0) {
        ARG(1) = *B(ARG(0) + 5);
        ARG(2) = 1;
        if (ARG(1) == 1) {
            ARG(1) = *W(ARG(0) + 16);
            ARG(2) = *W(ARG(0) + 96);
            ARG(3) = *W(ARG(0) + 104);
            ARG(1) += ARG(2);
            *W(ARG(0) + 16) = ARG(1);
            if (ARG(1) == ARG(3)) {
                ARG(2) = 0x08E70000u;
                *B(ARG(0) + 5) = 0;
                ARG(1) = 1;
                ARG(2) = 0x08E75910u;
                *H(ARG(2) + 10) = 1;
            }
        }
    }
    call(c, f_088215C4, 0x0884000Cu);
    frame_out(c);
}

/* (obj): at +5 = 0, its count at +82 one down with +160 0x10 up each time, and once it is at zero +5 =
 * 1 and the half-word at 0x08E75918 = 1; then 0x088215C4 (0x20 frame). */
SFA_FUNC(088409AC, count_82_fade_160_flag_5918) {
    frame_ra_in(c);
    ARG(1) = *B(ARG(0) + 5);
    if (ARG(1) == 0) {
        ARG(2) = (uint32_t)S16(ARG(0) + 82);
        ARG(1) += 1;
        if (ARG(2) == 0) {
            *B(ARG(0) + 5) = (uint8_t)ARG(1);
            ARG(2) = 0x08E70000u;
            ARG(1) = 1;
            ARG(2) = 0x08E75910u;
            *H(ARG(2) + 8) = 1;
        } else {
            ARG(1) = *B(ARG(0) + 160);
            ARG(2) -= 1;
            ARG(1) += 0x10;
            *B(ARG(0) + 160) = (uint8_t)ARG(1);
            *H(ARG(0) + 82) = (uint16_t)ARG(2);
        }
    }
    call(c, f_088215C4, 0x08840A00u);
    frame_out(c);
}

/* v0 = 1 when 0x088D7CE0 says so and the bytes at 0x08E75939, 0x08E75945 and 0x08E75949 OR-ed come
 * to exactly 1, else 0 (s0, s1 kept at 0.., 0x10 frame). */
SFA_FUNC(088A05D8, d7ce0_and_flags_one) {
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x10);
    *W(frame_at(c, 0)) = s0;
    frame_keep_s(c, 4, 1);
    s1 = set_s(c, 1, 0x08E70000u);
    s0 = set_s(c, 0, 0);
    frame_keep_ra(c, 8);
    s1 = set_s(c, 1, 0x08E75910u);
    call(c, f_088D7CE0, 0x088A05F8u);
    if (RESULT != 0) {
        ARG(0) = (uint32_t)S8(s1 + 57);
        ARG(1) = (uint32_t)S8(s1 + 41);
        ARG(2) = (uint32_t)S8(s1 + 53);
        ARG(0) = ARG(0) | ARG(1) | ARG(2);
        ARG(1) = 1;
        if (ARG(0) == 1) s0 = set_s(c, 0, 1);
    }
    RETURN(s0);
    s0 = set_s(c, 0, *W(frame_at(c, 0)));
    frame_take_s(c, 4, 1);
    frame_take_ra(c, 8);
    frame_free(c, 0x10);
}



/* (obj): step (+4) one up and set up: +38, +15, +14, +11, +9 cleared, at (60, 92), +24 = 7, +148 = 3,
 * +86 = 0x1D, +12 = 1, +13 = 0xD, +72 = 1. */
SFA_FUNC(0883FA20, next_set_up_at_60_92) {
    ARG(1) = *B(ARG(0) + 4);
    *H(ARG(0) + 38) = 0;
    ARG(1) += 1;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    *B(ARG(0) + 15) = 0;
    *B(ARG(0) + 14) = 0;
    *B(ARG(0) + 11) = 0;
    *H(ARG(0) + 18) = 0x3C;
    *H(ARG(0) + 22) = 0x5C;
    *H(ARG(0) + 24) = 7;
    *B(ARG(0) + 9) = 0;
    *W(ARG(0) + 148) = 3;
    *H(ARG(0) + 86) = 0x1D;
    *B(ARG(0) + 12) = 1;
    *B(ARG(0) + 13) = 0xD;
    *B(ARG(0) + 72) = 1;
}



/* (obj): step (+4) one up; in the record its +88 points to, the five half-words +2..+10 each lose
 * the one ten bytes on (+12..+20). */
SFA_FUNC(0883FD44, next_sub_5_halves) {
    ARG(1) = *B(ARG(0) + 4) + 1u;
    ARG(2) = *W(ARG(0) + 88);
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    for (int i = 0; i < 5; i++) {
        uint32_t v = (uint32_t)S16(ARG(2) + 2 + 2 * i) - (uint32_t)S16(ARG(2) + 12 + 2 * i);
        *H(ARG(2) + 2 + 2 * i) = (uint16_t)v;
        if (i == 3) ARG(1) = v;
        if (i == 4) ARG(0) = v;
    }
    ARG(3) = (uint32_t)S16(ARG(2) + 20);
}



/* (rec): when its +16 is set: for each of the 32 objects of 0xC0 from 0x09512770 in use, +24 = 7 for
 * kind (+2) 0x81 and 3 for kind 6; then +16 cleared. */
SFA_FUNC(0883A800, mark_kinds_81_6) {
    uint32_t t1 = get_reg(c, R_T1), t2 = get_reg(c, R_T2), t3 = get_reg(c, R_T3);
    ARG(1) = (uint32_t)S16(ARG(0) + 16);
    t3 = set_reg(c, R_T3, 0x09510000u);
    if (ARG(1) == 0) return;
    t2 = set_reg(c, R_T2, 0);
    set_reg(c, R_T0, 0x81);
    ARG(3) = 7;
    ARG(2) = 6;
    ARG(1) = 3;
    t3 = set_reg(c, R_T3, t3 + 0x2770);
    do {
        t1 = set_reg(c, R_T1, *B(t3));
        if (t1 != 0) {
            t1 = set_reg(c, R_T1, *B(t3 + 2));
            if (t1 == 0x81) *H(t3 + 24) = 7;
            else if (t1 == 6) *H(t3 + 24) = 3;
        }
        t2 = set_reg(c, R_T2, t2 + 1);
        t1 = set_reg(c, R_T1, (int32_t)t2 < 32);
        t3 = set_reg(c, R_T3, t3 + 0xC0);
    } while (t1 != 0);
    *H(ARG(0) + 16) = 0;
}


void f_089E0B64(Cpu *c);

/* (obj): 0x089E0B64 with the colours for its +2: below zero (0xFF800000, 0xFF800000, 0xFF100000), zero
 * (0xFF008000, 0xFF008000, 0xFF001000), above (0xFF000080, 0xFF000080, 0xFF000010) (0x20 frame). */
SFA_FUNC(0883CE48, colours_by_2_0b64) {
    frame_ra_in(c);
    ARG(0) = (uint32_t)S8(ARG(0) + 2);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = 0xFF800000u; ARG(1) = ARG(0); ARG(2) = 0xFF100000u;
        call(c, f_089E0B64, 0x0883CE6Cu);
    } else if (ARG(0) == 0) {
        ARG(0) = 0xFF008000u; ARG(2) = 0xFF001000u; ARG(1) = ARG(0);
        call(c, f_089E0B64, 0x0883CE98u);
    } else {
        ARG(0) = 0xFF000080u; ARG(2) = 0xFF000010u; ARG(1) = ARG(0);
        call(c, f_089E0B64, 0x0883CEB8u);
    }
    frame_out(c);
}



void f_08822EAC(Cpu *c);

/* (): the record at 0x08B01F60's +32 gets two new objects 0x08822EAC (0x80, 2) at +40 and (0x80, 3) at
 * +44; the second's +78 = 1 and +84 the half-word for the record's +1 at 0x08A11FC0 (s0, s1 kept,
 * 0x20 frame). */
SFA_FUNC(0883B510, spawn_two_80_into_1f60) {
    frame_s0_s1_save(c);
    gaddr o, p;
    ARG(2) = 0x08B00000u;
    o = ARG(2) + 0x1F60;
    ARG(0) = 0x80;
    ARG(1) = 2;
    p = *W(o + 32); call(c, f_08822EAC, 0x0883B538u);
    *W(p + 40) = RESULT;
    ARG(0) = 0x80;
    ARG(1) = 3; call(c, f_08822EAC, 0x0883B548u);
    ARG(0) = 1;
    *B(RESULT + 78) = 1;
    ARG(0) = (uint32_t)S8(o + 1);
    ARG(1) = 0x08A11FC0u;
    ARG(0) = ARG(0) + ARG(0) + ARG(1);
    ARG(0) = *H(ARG(0));
    *H(RESULT + 84) = (uint16_t)ARG(0);
    *W(p + 44) = RESULT;
    tail_s0_s1(c);
}

/* (): copies 0x354 bytes from 0x09358528 (bit 0 of the byte at 0x08E75945 set) or 0x0935887C (clear)
 * into slot +144 (of the byte at 0x08E75910) of the 0x354-byte records at 0x09519588. */
SFA_FUNC(0883E1EC, copy_354_into_slot) {
    ARG(1) = 0x08E75910u;
    ARG(0) = (uint32_t)S8(ARG(1) + 53);
    ARG(2) = 0x09360000u;
    ARG(3) = ARG(0) & 1;
    ARG(0) = ARG(2) - 0x7BF0;
    ARG(0) += ARG(3) != 0 ? 0x118 : 0x46C;
    ARG(1) = (uint32_t)S8(ARG(1) + 144);
    ARG(2) = 0x354;
    { int64_t m = (int64_t)(int32_t)ARG(1) * (int32_t)ARG(2); c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
    ARG(2) = 0x09519588u;
    ARG(1) = 0;
    ARG(3) = c->lo;
    ARG(2) = ARG(3) + ARG(2);
    do {
        ARG(3) = *B(ARG(0));
        ARG(1) += 1;
        *B(ARG(2)) = (uint8_t)ARG(3);
        ARG(0) += 1;
        ARG(3) = ARG(1) < 0x354u;
        ARG(2) += 1;
    } while (ARG(3) != 0);
}

/* (obj): step (+4) one up and its picture set: +38, +15, +14, +11, +9 cleared, +24 = 7, at (0xC0,
 * 0x30), +84 = 0x11, +12 = 0xFF, +13 = 6, +148 = 3, +86 = 0x1D, +72 = 1. */
SFA_FUNC(0883FDDC, set_picture_11_at_c0_30) {
    ARG(1) = *B(ARG(0) + 4);
    *H(ARG(0) + 38) = 0;
    ARG(1) += 1;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    *B(ARG(0) + 15) = 0;
    *B(ARG(0) + 14) = 0;
    *B(ARG(0) + 11) = 0;
    *H(ARG(0) + 24) = 7;
    *B(ARG(0) + 9) = 0;
    *H(ARG(0) + 18) = 0xC0;
    *H(ARG(0) + 22) = 0x30;
    *H(ARG(0) + 84) = 0x11;
    *B(ARG(0) + 12) = 0xFF;
    *B(ARG(0) + 13) = 6;
    *W(ARG(0) + 148) = 3;
    *H(ARG(0) + 86) = 0x1D;
    *B(ARG(0) + 72) = 1;
}



/* (obj): step (+4) one up and its picture set: shown (+1), +38, +15, +14, +11, +9 cleared, at (0x10,
 * 0x38), +24 = 7, +148 = 3, +86 = 0x1D, +84 = 0xE7, +12 = 1, +13 = 14, +72 = 1. */
SFA_FUNC(0883F878, set_picture_e7_at_10_38) {
    ARG(1) = *B(ARG(0) + 4);
    ARG(1) += 1;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    *B(ARG(0) + 1) = 1;
    *H(ARG(0) + 38) = 0;
    *B(ARG(0) + 15) = 0;
    *B(ARG(0) + 14) = 0;
    *B(ARG(0) + 11) = 0;
    *H(ARG(0) + 18) = 0x10;
    *H(ARG(0) + 22) = 0x38;
    *H(ARG(0) + 24) = 7;
    *B(ARG(0) + 9) = 0;
    *W(ARG(0) + 148) = 3;
    *H(ARG(0) + 86) = 0x1D;
    *H(ARG(0) + 84) = 0xE7;
    *B(ARG(0) + 12) = 1;
    *B(ARG(0) + 13) = 0xE;
    *B(ARG(0) + 72) = 1;
}



void f_0880A6CC(Cpu *c);
void f_0880ABD4(Cpu *c);

/* (obj): while its +93 is clear, +4 one up, +6 cleared and 0x0880ABD4; else its frame (+20) one up,
 * wrapping 8 to 1, and 0x0880A6CC (0x08A01CF8, 2, 0x18, 0x70, the frame) (0x30 frame). */
SFA_FUNC(089DEE20, frame_20_a6cc_or_abd4) {
    frame_ra_in_at(c, 0x30, 32);
    ARG(1) = (uint32_t)S8(ARG(0) + 93);
    if (ARG(1) == 0) {
        ARG(1) = *H(ARG(0) + 4);
        *H(ARG(0) + 6) = 0;
        ARG(1) += 1;
        *H(ARG(0) + 4) = (uint16_t)ARG(1); call(c, f_0880ABD4, 0x089DEE48u);
    } else {
        ARG(1) = (uint32_t)S16(ARG(0) + 20);
        ARG(2) = 8;
        ARG(1) += 1;
        ARG(3) = ARG(1) << 16;
        *H(ARG(0) + 20) = (uint16_t)ARG(1);
        ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
        int eight = ARG(1) == 8;
        ARG(1) = 1;
        if (eight) *H(ARG(0) + 20) = 1;
        c->r[8] = (uint32_t)S16(ARG(0) + 20);
        ARG(0) = 0x08A01CF8u;
        ARG(1) = 2;
        ARG(2) = 0x18;
        ARG(3) = 0x70; call(c, f_0880A6CC, 0x089DEE90u);
    }
    frame_out_at(c, 0x30, 32);
}

/* (obj): step (+4) 1, its picture reset (+20, +16, +38, +15, +14, +11, +9 cleared, +24 = 5, +72 = 1,
 * +12 = 0xFF, +13 = 6), then the handler the table at 0x08A129DC holds for its +3, called (0x20
 * frame). */
SFA_FUNC(08840414, reset_picture_then_by_3) {
    frame_ra_in(c);
    ARG(1) = 1;
    *B(ARG(0) + 4) = 1;
    *H(ARG(0) + 20) = 0;
    *H(ARG(0) + 16) = 0;
    *H(ARG(0) + 38) = 0;
    *B(ARG(0) + 15) = 0;
    *B(ARG(0) + 14) = 0;
    ARG(1) = 5;
    *B(ARG(0) + 11) = 0;
    *H(ARG(0) + 24) = 5;
    ARG(1) = 1;
    *B(ARG(0) + 9) = 0;
    *B(ARG(0) + 72) = 1;
    ARG(2) = 0xFFFFFFFFu;
    ARG(1) = *B(ARG(0) + 3);
    *B(ARG(0) + 12) = 0xFF;
    ARG(2) = 0x08A129DCu;
    ARG(3) = 6;
    ARG(1) <<= 2;
    *B(ARG(0) + 13) = 6;
    ARG(1) += ARG(2);
    ARG(1) = *W(ARG(1));
    rt_call_indirect(c, ARG(1));
    frame_out(c);
}



void f_0882DE00(Cpu *c);

/* (x): 0x0882DE00 (0x40, 8, x) and (0x48, 8, x) when neither player record's (0x092E47D0, 0x092E4C68)
 * +237 is set; else 0x0882DE00 (0, 8, x) unless the record at rec has its +237 set (0x20 frame). Two
 * copies. */
static void de00_by_records_237_at(Cpu *c, uint32_t rec, const uint32_t *b) {
    c->r[29] -= 0x20;
    ARG(1) = 0x092E47D0u;
    ARG(2) = 0x092E0000u;
    ARG(1) = (uint32_t)S8(ARG(1) + 237);
    ARG(2) += 0x4C68;
    ARG(2) = (uint32_t)S8(ARG(2) + 237);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = ARG(1) | ARG(2);
    *W(c->r[29] + 20) = c->r[31];
    int some = ARG(0) != 0;
    ARG(0) = 0x092E0000u;
    if (!some) {
        ARG(0) = 0x40; ARG(1) = 8; ARG(2) = c->r[16]; c->r[31] = b[0]; f_0882DE00(c);
        ARG(0) = 0x48; ARG(1) = 8; ARG(2) = c->r[16]; c->r[31] = b[1]; f_0882DE00(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = rec;
    ARG(0) = (uint32_t)S8(ARG(0) + 237);
    int set = ARG(0) != 0;
    ARG(0) = 0;
    if (!set) { ARG(1) = 8; ARG(2) = c->r[16]; c->r[31] = b[2]; f_0882DE00(c); }
    frame_s0_out(c);
}

SFA_FUNC(0882DF38, de00_by_records_237) {
    static const uint32_t b[3] = { 0x0882DF7Cu, 0x0882DF8Cu, 0x0882DFB0u };
    de00_by_records_237_at(c, 0x092E3EA0u, b);
}

SFA_FUNC(0882DFC0, de00_by_records_237_b) {
    static const uint32_t b[3] = { 0x0882E004u, 0x0882E014u, 0x0882E038u };
    de00_by_records_237_at(c, 0x092E4338u, b);
}

/* (x): 0x0882DE00 (0x48, 8, x) while the player record at 0x092E47D0 has its +237 clear; else, when
 * neither record at 0x092E3EA0 or 0x092E4338 has its +237 set, 0x0882DE00 (0, 8, x) and (0x40, 8, x)
 * (0x20 frame). */
SFA_FUNC(0882E048, de00_by_records_237_c) {
    gaddr o = frame_x_in(c);
    ARG(1) = (uint32_t)S8(0x092E47D0u + 237);
    if (ARG(1) == 0) {
        ARG(0) = 0x48; ARG(1) = 8; ARG(2) = o; call(c, f_0882DE00, 0x0882E078u);
        frame_s0_out(c); return;
    }
    ARG(0) = 0x092E3EA0u;
    ARG(1) = 0x092E0000u;
    ARG(0) = (uint32_t)S8(ARG(0) + 237);
    ARG(1) += 0x4338;
    ARG(1) = (uint32_t)S8(ARG(1) + 237);
    ARG(0) |= ARG(1);
    int some = ARG(0) != 0;
    ARG(0) = 0;
    if (!some) {
        ARG(1) = 8; ARG(2) = o; call(c, f_0882DE00, 0x0882E0B0u);
        ARG(0) = 0x40; ARG(1) = 8; ARG(2) = o; call(c, f_0882DE00, 0x0882E0C0u);
    }
    frame_s0_out(c);
}

/* (): the byte at 0x092E123E from the table at 0x08A123D0: by the byte at 0x08E75940 while the one at
 * 0x08E75986 is clear, else entry 1 for 1 and entry 2 for 2 (nothing for other values). */
SFA_FUNC(0883DA0C, set_123e_by_5986) {
    ARG(1) = 0x08E75910u;
    ARG(0) = (uint32_t)S8(ARG(1) + 118);
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(ARG(1) + 48);
        ARG(1) = 0x08A123D0u;
        ARG(0) += ARG(1);
        ARG(0) = *B(ARG(0));
        ARG(1) = 0x092E1228u;
        *B(ARG(1) + 22) = (uint8_t)ARG(0);
        return;
    }
    ARG(1) = 1;
    int one = ARG(0) == 1;
    ARG(1) = 2;
    if (one) {
        ARG(0) = *B(0x08A123D0u + 1);
        ARG(1) = 0x092E1228u;
        *B(ARG(1) + 22) = (uint8_t)ARG(0);
        return;
    }
    int two = ARG(0) == 2;
    ARG(0) = 0x08A10000u;
    if (!two) return;
    ARG(0) = *B(0x08A123D0u + 2);
    ARG(1) = 0x092E1228u;
    *B(ARG(1) + 22) = (uint8_t)ARG(0);
}

/* (obj): its picture set (+148 = 3, +86 = 8, +84 = 0x127 + the byte at 0x08ACCAE6 for the +338 of the
 * player record 0x092E3EA0 (bit 0 of the byte at 0x08E75945 set) or 0x092E4338), at (0xA0, 0xE0),
 * +12 = 1 and +13 = 16. */
SFA_FUNC(08840538, set_picture_by_side_record_338) {
    ARG(1) = 0x08E75910u;
    ARG(1) = (uint32_t)S8(ARG(1) + 53) & 1;
    int odd = ARG(1) != 0;
    ARG(1) = 0x092E0000u;
    ARG(1) += odd ? 0x3EA0 : 0x4338;
    ARG(2) = 3;
    *W(ARG(0) + 148) = 3;
    *H(ARG(0) + 86) = 8;
    ARG(1) = (uint32_t)S8(ARG(1) + 338);
    ARG(2) = 0x08ACCAE6u;
    ARG(1) += ARG(2);
    ARG(1) = *B(ARG(1));
    ARG(1) += 0x127;
    *H(ARG(0) + 84) = (uint16_t)ARG(1);
    *H(ARG(0) + 18) = 0xA0;
    *H(ARG(0) + 22) = 0xE0;
    *B(ARG(0) + 12) = 1;
    *B(ARG(0) + 13) = 0x10;
}



/* (): for each of the six 0x354-byte records from 0x09519588 whose number is the word at 0x08A05894,
 * the 0x6A pairs of words from 0x0951CAD0 copied in, with one word more. */
SFA_FUNC(0883E9AC, copy_records_by_5894) {
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1), t2 = get_reg(c, R_T2), t3 = get_reg(c, R_T3);
    ARG(0) = 0x09519588u;
    t2 = set_reg(c, R_T2, 0);
    ARG(3) = 0x09520000u;
    RETURN(0);
    t2 = set_reg(c, R_T2, t2 + (ARG(0)));
    ARG(3) -= 0x3530;
    t3 = set_reg(c, R_T3, 0x08A00000u);
    int more;
    do {
        ARG(0) = *W(t3 + 22676);
        ARG(2) = ARG(3);
        if (ARG(0) == RESULT) {
            t1 = set_reg(c, R_T1, 0);
            t0 = set_reg(c, R_T0, 0x6A);
            ARG(1) = *W(ARG(2));
            ARG(0) = t2;
            int go;
            do {
                ARG(2) = *W(ARG(2) + 4);
                *W(ARG(0)) = ARG(1);
                t1 = set_reg(c, R_T1, t1 + 8);
                *W(ARG(0) + 4) = ARG(2);
                ARG(2) = t1 + ARG(3);
                t0 = set_reg(c, R_T0, t0 - 1);
                ARG(1) = *W(ARG(2));
                go = t0 != 0;
                ARG(0) = t2 + t1;
            } while (go);
            *W(ARG(0)) = ARG(1);
        }
        c->r[2] += 1;
        ARG(0) = (int32_t)RESULT < 6;
        more = ARG(0) != 0;
        t2 = set_reg(c, R_T2, t2 + 0x354);
    } while (more);
}



void f_0880A39C(Cpu *c);
void f_0880ABD4(Cpu *c);
void f_0880AEA8(Cpu *c);
void f_08821F9C(Cpu *c);

/* (side, view, rec): the view's +46 the rec's +909 & 0x1F, the side's +73 = 3, the fighter for the side
 * (0x092E3EA0, or 0x092E4338 by bit 0 of its +53) +432 set by bit 7 of the rec's +909, and the screen
 * words at 0x09524A68 set to (+46 * 8, 0x280, 0) (leaf). */
SFA_FUNC(08839014, set_view_by_909) {
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1);
    ARG(3) = (uint32_t)S8(ARG(0) + 53) & 1;
    ARG(3) = ARG(3) != 0 ? 0x092E4338u : 0x092E3EA0u;
    t0 = set_reg(c, R_T0, (uint32_t)S8(ARG(2) + 909));
    t1 = set_reg(c, R_T1, ARG(0));
    ARG(0) = t0 & 0x1F;
    *H(ARG(1) + 46) = (uint16_t)ARG(0);
    *B(t1 + 73) = 3;
    ARG(2) = (uint32_t)S8(ARG(2) + 909) & 0x80;
    ARG(0) = ARG(3);
    if (ARG(2) != 0) {
        *B(ARG(0) + 432) = 1;
    } else {
        *B(ARG(0) + 432) = 0;
    }
    ARG(0) = (uint32_t)S16(ARG(1) + 46) << 3;
    ARG(1) = 0x09520000u;
    *H(ARG(1) + 19048) = (uint16_t)ARG(0);
    ARG(0) = ARG(1) + 0x4A68;
    *H(ARG(0) + 2) = 0x280;
    *H(ARG(0) + 4) = 0;
}

/* The end of a routine with s0..s4 kept in a 0x40 frame (s1, s3 the two fighters, s0 a flag): 0x0880AEA8
 * (0, a2 + a1 * 0xA0, 0, s4, 3), both fighters' +373 = s0 and +424, +336, +1 cleared, the bytes at
 * 0x092E4C69 and 0x092E47D1 cleared, then 0x0880A39C, 0x08821F9C and 0x0880ABD4. */
SFA_FUNC(088D2358, tail_aea8_reset_pair_a39c) {
    ARG(0) = ARG(1) << 7;
    ARG(1) <<= 5;
    ARG(1) = ARG(0) + ARG(1);
    ARG(1) = ARG(2) + ARG(1);
    ARG(0) = 0;
    ARG(2) = 0;
    ARG(3) = c->r[20];
    ARG(4) = 3; call(c, f_0880AEA8, 0x088D237Cu);
    *B(c->r[17] + 373) = (uint8_t)c->r[16];
    *B(c->r[19] + 373) = (uint8_t)c->r[16];
    *H(c->r[19] + 424) = 0;
    *H(c->r[17] + 424) = 0;
    *B(c->r[19] + 336) = 0;
    *B(c->r[17] + 336) = 0;
    ARG(0) = 0x092E4C68u;
    *B(ARG(0) + 1) = 0;
    ARG(0) = 0x092E47D0u;
    *B(ARG(0) + 1) = 0;
    *B(c->r[19] + 1) = 0;
    *B(c->r[17] + 1) = 0; call(c, f_0880A39C, 0x088D24A0u);
    call(c, f_08821F9C, 0x088D24A8u);
    call(c, f_0880ABD4, 0x088D24B0u);
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 52);
    c->r[29] += 0x40;
}



void f_0880A6CC(Cpu *c);
void f_0880AA74(Cpu *c);

/* (rec): its count at +18 one down (at zero +4 one up and 0x0880AA74), its frame at +20 one up (8 wraps to
 * 1), then 0x0880A6CC (0x08A01CF8, 2, 0x18, 0x70, the frame) (s0 kept, 0x30 frame). The same as
 * 0x088CC420 with another sheet. */
SFA_FUNC(089DED90, count_18_frame_20_a6cc_1cf8) {
    frame_alloc(c, 0x30);
    ARG(1) = (uint32_t)S16(ARG(0) + 18);
    frame_keep_s(c, 32, 0);
    ARG(1) -= 1;
    gaddr s0 = set_s(c, 0, ARG(0));
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    ARG(0) = (uint32_t)((int32_t)ARG(2) >> 16);
    frame_keep_ra(c, 36);
    if (ARG(0) == 0) {
        ARG(0) = *H(s0 + 4) + 1u;
        *H(s0 + 4) = (uint16_t)ARG(0); call(c, f_0880AA74, 0x089DEDCCu);
    }
    ARG(0) = (uint32_t)S16(s0 + 20);
    ARG(1) = 8;
    ARG(0) += 1;
    ARG(2) = ARG(0) << 16;
    *H(s0 + 20) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)ARG(2) >> 16);
    if (ARG(0) == ARG(1)) {
        ARG(0) = 1;
        *H(s0 + 20) = 1;
    }
    ARG(0) = 0x08A00000u;
    c->r[8] = (uint32_t)S16(s0 + 20);
    ARG(1) = 2;
    ARG(2) = 0x18;
    ARG(3) = 0x70;
    ARG(0) += 0x1CF8; call(c, f_0880A6CC, 0x089DEE10u);
    frame_take_s(c, 32, 0);
    frame_take_ra(c, 36);
    frame_free(c, 0x30);
}

/* (rec): bit +907 set in its +898; when bit +908 is then set too, bit +892 set in the word for its +856
 * at +868, +900 = 1, +898 cleared, and when its +860 record's +8 and +12 are both below zero, +857 = 1
 * and bit +856 set in +858 (leaf). */
SFA_FUNC(08839098, mark_898_by_907_908) {
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1), t2 = get_reg(c, R_T2);
    ARG(1) = (uint32_t)S8(ARG(0) + 907);
    ARG(2) = (uint32_t)S8(ARG(0) + 898);
    ARG(3) = 1;
    ARG(1) = ARG(3) << (ARG(1) & 31);
    t0 = set_reg(c, R_T0, *W(ARG(0) + 860));
    ARG(1) = ARG(2) | ARG(1);
    *B(ARG(0) + 898) = (uint8_t)ARG(1);
    ARG(1) = (uint32_t)S8(ARG(0) + 908);
    ARG(2) = (uint32_t)S8(ARG(0) + 898);
    ARG(1) = ARG(3) << (ARG(1) & 31);
    ARG(1) = ARG(2) & ARG(1);
    if (ARG(1) == 0) return;
    ARG(2) = (uint32_t)S8(ARG(0) + 856);
    ARG(1) = (uint32_t)S16(ARG(0) + 892);
    t1 = set_reg(c, R_T1, ARG(2) << 2);
    t1 = set_reg(c, R_T1, ARG(0) + t1);
    t2 = set_reg(c, R_T2, *W(t1 + 868));
    ARG(1) = ARG(3) << (ARG(1) & 31);
    ARG(1) = t2 | ARG(1);
    *W(t1 + 868) = ARG(1);
    *B(ARG(0) + 900) = 1;
    *B(ARG(0) + 898) = 0;
    ARG(1) = *W(t0 + 8);
    if ((int32_t)ARG(1) >= 0) return;
    t0 = set_reg(c, R_T0, *W(t0 + 12));
    int pos = (int32_t)t0 >= 0;
    ARG(1) = (int32_t)ARG(1) < 2;
    if (pos) return;
    if (ARG(1) == 0) return;
    ARG(1) = (uint32_t)S8(ARG(0) + 858);
    ARG(2) = ARG(3) << (ARG(2) & 31);
    *B(ARG(0) + 857) = 1;
    ARG(1) |= ARG(2);
    *B(ARG(0) + 858) = (uint8_t)ARG(1);
}



void f_08822EAC(Cpu *c);
void f_0887E84C(Cpu *c);

/* The end of a routine with s0..s3 kept in a 0x30 frame (s0 a rec): a new object 0x08822EAC (0x92, 1)
 * placed at (0xC0, 0x28) with the rec's fighter (+112) as its owner (+88) and its +12, +13, +171; the
 * rec's +43 cleared and +68 the byte after the fighter's +386 at 0x08A3D330, then 0x0887E84C
 * (0x092E3EA0). */
SFA_FUNC(088D253C, tail_spawn_92_e84c) {
    ARG(0) = 0x92;
    ARG(1) = 1; call(c, f_08822EAC, 0x088D2548u);
    c->r[18] = 0x08A40000u;
    c->r[17] = 0x092E0000u;
    ARG(0) = RESULT;
    ARG(1) = *W(c->r[16] + 112);
    c->r[18] -= 0x2CD0;
    c->r[17] += 0x3EA0;
    if (ARG(0) != 0) {
        ARG(2) = (uint32_t)S8(ARG(1) + 12);
        ARG(3) = 0xC00000;
        *B(ARG(0) + 12) = (uint8_t)ARG(2);
        ARG(2) = *B(ARG(1) + 13);
        *B(ARG(0) + 13) = (uint8_t)ARG(2);
        ARG(2) = (uint32_t)S8(ARG(1) + 171);
        *W(ARG(0) + 16) = 0xC00000;
        *B(ARG(0) + 171) = (uint8_t)ARG(2);
        ARG(2) = 0x280000;
        *W(ARG(0) + 20) = 0x280000;
        *W(ARG(0) + 88) = ARG(1);
        ARG(1) = *W(c->r[16] + 112);
    }
    ARG(0) = (uint32_t)S8(ARG(1) + 386);
    *B(c->r[16] + 43) = 0;
    ARG(0) += c->r[18];
    ARG(1) = (uint32_t)S8(ARG(0) + 1);
    ARG(0) = c->r[17];
    *B(c->r[16] + 68) = (uint8_t)ARG(1); call(c, f_0887E84C, 0x088D25B0u);
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}



/* (obj): the 11 words at 0x08E75BA0 (0x08E75BCC when bit 0 of the byte at 0x08E75945 is clear) copied to
 * the stack below, and +1 = 5 when bits 7 or 8 of the fourth are set (0x30 frame, leaf). */
SFA_FUNC(0883D564, by_settings_word3_180_set_1_5) {
    frame_alloc(c, 0x30);
    ARG(1) = (uint32_t)S8(0x08E75945u);
    ARG(2) = 0x08E70000u;
    ARG(3) = ARG(1) & 1;
    ARG(1) = 0x08E75BA0u;
    if (ARG(3) == 0) ARG(1) += 0x2C;
    for (int k = 0; k < 11; k++) *W(frame_at(c, 4 * k)) = *W(ARG(1) + 4 * k);
    c->r[9] = *W(ARG(1) + 8);
    ARG(3) = *W(ARG(1) + 32);
    c->r[8] = *W(ARG(1) + 36);
    ARG(2) = *W(frame_at(c, 12));
    ARG(1) = ARG(2) & 0x180;
    int none = ARG(1) == 0;
    ARG(1) = 5;
    if (!none) *B(ARG(0) + 1) = 5;
    frame_free(c, 0x30);
}



/* (effect): +148 = 3, +86 = 0x1D, +84 = 3, +112 = 6, +114 cleared, +82 = 3, at the point pair for the
 * half at 0x09524A98 for the byte at 0x09524A90 (doubled, low 7 bits) in the list at 0x08A126B0 for the
 * settings' +856 (x +18, y +22 negated), +14 = 2 (leaf). */
SFA_FUNC(088408AC, effect_at_by_settings_26b0) {
    ARG(1) = 3;
    *W(ARG(0) + 148) = 3;
    ARG(3) = 3;
    *H(ARG(0) + 86) = 0x1D;
    *H(ARG(0) + 84) = 3;
    *H(ARG(0) + 112) = 6;
    *H(ARG(0) + 114) = 0;
    *H(ARG(0) + 82) = 3;
    ARG(1) = *B(0x09524A90u);
    ARG(1) = (uint32_t)S16(ARG(1) + ARG(1) + 0x09524A98u);
    ARG(2) = (uint32_t)S8(0x09517DD0u);
    ARG(3) = 0x08A126B0u;
    ARG(1) = (ARG(1) << 1) & 0x7F;
    ARG(2) = *W((ARG(2) << 2) + ARG(3));
    ARG(1) <<= 1;
    ARG(1) += ARG(1);
    ARG(1) = ARG(2) + ARG(1);
    ARG(2) = (uint32_t)S16(ARG(1));
    ARG(1) += 2;
    *H(ARG(0) + 18) = (uint16_t)ARG(2);
    ARG(1) = 0 - (uint32_t)S16(ARG(1));
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
    *B(ARG(0) + 14) = 2;
}



void f_0880A6CC(Cpu *c);
void f_0881CFD0(Cpu *c);
void f_088215C4(Cpu *c);
void f_08821AA8(Cpu *c);
void f_088231C8(Cpu *c);

/* (obj): with its +3 set, 0x08821AA8 and 0x088215C4 while the round's byte at 0x092E124C is set, else
 * 0x088231C8; with +3 clear, 0x0881CFD0 (0x80, 0xB0) and the three texts at 0x08A001C0, 0x08A001D8 and
 * 0x08A001E8 drawn by 0x0880A6CC (s0 kept, 0x30 frame). */
SFA_FUNC(088D2818, by_3_draw_or_31c8) {
    frame_open(c, 0x30, 32, 1, 36);
    ARG(1) = *B(ARG(0) + 3);
    gaddr s0 = set_s(c, 0, ARG(0));
    if (ARG(1) != 0) {
        ARG(0) = (uint32_t)S8(0x092E124Cu);
        if (ARG(0) != 0) {
            ARG(0) = s0; call(c, f_08821AA8, 0x088D284Cu);
            ARG(0) = s0; call(c, f_088215C4, 0x088D2854u);
        } else {
            ARG(0) = s0; call(c, f_088231C8, 0x088D2864u);
        }
    } else {
        ARG(0) = 0x80;
        ARG(1) = 0xB0; call(c, f_0881CFD0, 0x088D2878u);
        ARG(1) = 2; ARG(2) = 0x18; ARG(3) = 0x30; c->r[8] = 3;
        ARG(0) = 0x08A001C0u; call(c, f_0880A6CC, 0x088D2894u);
        ARG(1) = 3; ARG(2) = 0x7C; ARG(3) = 0x8A; c->r[8] = 3;
        ARG(0) = 0x08A001D8u; call(c, f_0880A6CC, 0x088D28B0u);
        ARG(1) = 1; ARG(2) = 0x68; ARG(3) = 0xD0; c->r[8] = 4;
        ARG(0) = 0x08A001E8u; call(c, f_0880A6CC, 0x088D28CCu);
    }
    frame_close(c, 0x30, 32, 1, 36);
}



void f_088215C4(Cpu *c);
void f_08821A64(Cpu *c);
void f_0889693C(Cpu *c);
void f_089CCEC0(Cpu *c);

/* The grabber (register g) takes the held object (register h): both one up (+0) at step 1, 2 + the
 * grabber's +346, 0, 0 (+4..+7), the grabber's +340 the held one, the held one's +121 flipped, its old
 * owner's (+88) +536 one down (its +228 cleared at zero) and the grabber's owner its new owner, holding
 * it (+228) and +536 one up; the g register ends as that owner (leaf). Two copies. */
static void take_held_at(Cpu *c, int g, int h) {
    ARG(2) = *B(c->r[g]) + 1u;
    ARG(3) = 2;
    *B(c->r[g] + 5) = 2;
    c->r[8] = 1;
    *B(c->r[g]) = (uint8_t)ARG(2);
    *B(c->r[g] + 4) = 1;
    ARG(2) = *B(c->r[g] + 5);
    c->r[9] = (uint32_t)S8(c->r[g] + 346);
    *B(c->r[g] + 6) = 0;
    *B(c->r[g] + 7) = 0;
    ARG(2) += c->r[9];
    *B(c->r[g] + 5) = (uint8_t)ARG(2);
    *W(c->r[g] + 340) = c->r[h];
    ARG(2) = *B(c->r[h]);
    *B(c->r[h] + 4) = 1;
    ARG(2) += 1;
    *B(c->r[h]) = (uint8_t)ARG(2);
    *B(c->r[h] + 5) = 2;
    *B(c->r[h] + 6) = 0;
    *B(c->r[h] + 7) = 0;
    ARG(2) = *B(c->r[h] + 5);
    ARG(3) = (uint32_t)S8(c->r[g] + 346);
    c->r[8] = (uint32_t)S8(c->r[h] + 121);
    ARG(2) += ARG(3);
    *B(c->r[h] + 5) = (uint8_t)ARG(2);
    ARG(2) = c->r[8] ^ 1;
    ARG(3) = *W(c->r[h] + 88);
    *B(c->r[h] + 121) = (uint8_t)ARG(2);
    ARG(2) = ARG(3);
    ARG(3) = *B(ARG(2) + 536) - 1u;
    *B(ARG(2) + 536) = (uint8_t)ARG(3);
    ARG(3) &= 0xFF;
    if (ARG(3) == 0) *W(ARG(2) + 228) = 0;
    c->r[g] = *W(c->r[g] + 88);
    ARG(2) = *B(c->r[g] + 536);
    *W(c->r[g] + 228) = c->r[h];
    ARG(2) += 1;
    *B(c->r[g] + 536) = (uint8_t)ARG(2);
    *W(c->r[h] + 88) = c->r[g];
}

/* (obj): for the fighter on the round's side (bit 0 of the byte at 0x08E75945: 0x092E3EA0 set, else
 * 0x092E4338), +148 = 3, +86 = 0x1D, +84 the half at 0x08ACC9C0 for its +338 (0x25 as 0x15, 0x13 as 0x11),
 * at (0x32, 0xD8), +13 = 0x18 and 0x0889693C (that, 0, its +376, 0x18) (0x20 frame). */
SFA_FUNC(0884048C, setup_by_side_fighter_c9c0_693c) {
    frame_ra_in(c);
    ARG(1) = (uint32_t)S8(0x08E75945u);
    ARG(1) &= 1;
    ARG(2) = ARG(1) != 0 ? 0x092E3EA0u : 0x092E4338u;
    ARG(1) = (uint32_t)S8(ARG(2) + 338);
    ARG(3) = 0x25;
    if (ARG(1) == ARG(3)) ARG(1) = 0x15;
    ARG(3) = 0x13;
    if (ARG(1) == ARG(3)) ARG(1) = 0x11;
    ARG(3) = 3;
    c->r[8] = 0x1D;
    *W(ARG(0) + 148) = 3;
    *H(ARG(0) + 86) = 0x1D;
    c->r[8] = 0x08ACC9C0u;
    ARG(3) = *H(ARG(1) + ARG(1) + c->r[8]);
    c->r[8] = 0x32;
    *H(ARG(0) + 84) = (uint16_t)ARG(3);
    ARG(3) = 0xD8;
    *H(ARG(0) + 18) = 0x32;
    c->r[8] = 0x18;
    *H(ARG(0) + 22) = 0xD8;
    *B(ARG(0) + 13) = 0x18;
    ARG(0) = ARG(1);
    ARG(2) = (uint32_t)S8(ARG(2) + 376);
    ARG(1) = 0;
    ARG(3) = 0x18; call(c, f_0889693C, 0x0884052Cu);
    frame_out(c);
}

/* (held, grabber). */
SFA_FUNC(08874640, take_held_ba) { take_held_at(c, 5, 4); }

/* (grabber, held). */
SFA_FUNC(088746EC, take_held_ab) { take_held_at(c, 4, 5); }

/* (obj): +4 = 1, +38 and +15 cleared; with its +3 set, +121 cleared, +9 = 1, +24 = 7, +72 = 1, its owner's
 * (+88) +86, +164 = 1 and the owner's +148, 0x08821A64 (obj, the owner's block's (+416) script for the
 * byte at 0x08A3D348 for its +338), 0x088215C4 and with the owner's +338 at 0x29 0x089CCEC0 (s0, s1 kept,
 * 0x20 frame). */
SFA_FUNC(088D2758, setup_by_owner_338_1a64) {
    gaddr o = frame_s0_s1_keep(c);
    ARG(0) = 1;
    *B(o + 4) = 1;
    *H(o + 38) = 0;
    ARG(1) = *B(o + 3);
    *B(o + 15) = 0;
    if (ARG(1) == 0) { tail_s0_s1(c); return; }
    gaddr p = set_s1(c, *W(o + 88));
    *B(o + 121) = 0;
    ARG(1) = 7;
    *B(o + 9) = 1;
    ARG(2) = 1;
    *H(o + 24) = 7;
    *B(o + 72) = 1;
    ARG(1) = *H(p + 86);
    *H(o + 86) = (uint16_t)ARG(1);
    ARG(1) = *W(p + 148);
    *W(o + 164) = ARG(0);
    *W(o + 148) = ARG(1);
    ARG(0) = (uint32_t)S8(p + 338);
    ARG(1) = 0x08A3D348u;
    ARG(0) += ARG(1);
    ARG(1) = *W(p + 416);
    ARG(0) = *B(ARG(0));
    ARG(1) = *W(ARG(1));
    ARG(0) <<= 2;
    ARG(0) = ARG(1) + ARG(0);
    ARG(1) = *W(ARG(0));
    ARG(0) = o; call(c, f_08821A64, 0x088D27E4u);
    ARG(0) = o; call(c, f_088215C4, 0x088D27ECu);
    ARG(0) = (uint32_t)S8(p + 338);
    ARG(1) = 0x29;
    if (ARG(0) == ARG(1)) { ARG(0) = o; call(c, f_089CCEC0, 0x088D2804u); }
    tail_s0_s1(c);
}



void f_088215C4(Cpu *c);
void f_08822EAC(Cpu *c);
void f_08823338(Cpu *c);

/* (round): the screen pieces: 0x08823338 (0x16, 6) and (0x16, 5), new objects 0x08822EAC (0x80, 0),
 * (0x81, 0), (0x81, 1), (0x81, 2), (0x80, 1), (0x81, 5) and (0x80, 7) (the last kept at 0x08B01F80), and
 * with the byte at 0x08E75982 at 3 and the round's +150 clear 0x08823338 (0x16, 1) placed at (8, 0xC0)
 * with +14 = 0xA8 and +26 = 0x70 (s0 kept, 0x20 frame). */
SFA_FUNC(0883B2F0, round_screen_pieces) {
    static const uint32_t kind[7] = { 0x80, 0x81, 0x81, 0x81, 0x80, 0x81, 0x80 };
    static const uint32_t sub[7] = { 0, 0, 1, 2, 1, 5, 7 };
    static const uint32_t ra[7] = { 0x0883B324u, 0x0883B330u, 0x0883B33Cu, 0x0883B348u, 0x0883B354u,
                                    0x0883B360u, 0x0883B36Cu };
    frame_alloc(c, 0x20);
    frame_keep_s(c, 16, 0);
    gaddr s0 = set_s(c, 0, ARG(0));
    ARG(0) = 0x16;
    frame_keep_ra(c, 20);
    ARG(1) = 6; call(c, f_08823338, 0x0883B30Cu);
    ARG(0) = 0x16;
    ARG(1) = 5; call(c, f_08823338, 0x0883B318u);
    for (int k = 0; k < 7; k++) {
        ARG(0) = kind[k];
        ARG(1) = sub[k]; call(c, f_08822EAC, ra[k]);
    }
    ARG(0) = 0x08B01F60u;
    ARG(1) = 0x08E70000u;
    *W(ARG(0) + 32) = RESULT;
    ARG(1) = (uint32_t)S8(0x08E75982u);
    ARG(0) = 3;
    if (ARG(1) == ARG(0)) {
        ARG(0) = (uint32_t)S8(s0 + 150);
        int set = ARG(0) != 0;
        ARG(0) = 0x16;
        if (!set) {
            ARG(1) = 1; call(c, f_08823338, 0x0883B3A4u);
            ARG(0) = 8;
            ARG(1) = 0xC0;
            *H(RESULT + 6) = 8;
            ARG(0) = 0xA8;
            *H(RESULT + 10) = 0xC0;
            ARG(1) = 0x70;
            *H(RESULT + 14) = 0xA8;
            *H(RESULT + 26) = 0x70;
        }
    }
    frame_s0_out(c);
}

/* (effect): every fourth frame (+82) its frame +112 steps (0..3), then each entry of its list (+156, six
 * bytes, up to a -1 in the halves at 0x09524A98) takes the byte at 0x08A12A6C for the frame (+4 more for
 * entries with bit 7 set), the entry after the last flagged (bit 15); then 0x088215C4 (0x20 frame). */
SFA_FUNC(08840A0C, effect_frames_2a6c) {
    frame_ra_in(c);
    ARG(1) = (uint32_t)S16(ARG(0) + 82);
    ARG(3) = 0x09520000u;
    ARG(3) = 0x09524A98u;
    if (ARG(1) == 0) {
        ARG(1) = (uint32_t)S16(ARG(0) + 112) + 1;
        ARG(2) = 3;
        *H(ARG(0) + 112) = (uint16_t)ARG(1);
        *H(ARG(0) + 82) = 3;
        ARG(1) = (uint32_t)S16(ARG(0) + 112);
        ARG(1) = (int32_t)ARG(1) < 4;
        if (ARG(1) == 0) *H(ARG(0) + 112) = 0;
    } else {
        ARG(1) -= 1;
        *H(ARG(0) + 82) = (uint16_t)ARG(1);
    }
    ARG(1) = *W(ARG(0) + 156);
    ARG(2) = 0xFFFFFFFFu;
    c->r[8] = ARG(1) - 6;
    ARG(1) = 0x08A10000u;
    c->r[8] += 6;
    ARG(3) -= 2;
    ARG(1) = 0x08A12A6Cu;
    for (;;) {
        c->r[10] = c->r[8];
        ARG(3) += 2;
        c->r[8] = (uint32_t)S16(ARG(3));
        if (c->r[8] == ARG(2)) break;
        c->r[9] = (uint32_t)S16(ARG(0) + 112);
        c->r[11] = c->r[8] & 0x80;
        c->r[9] += ARG(1);
        c->r[8] = c->r[10] + 6;
        c->r[9] = (uint32_t)S8(c->r[9]);
        if (c->r[11] != 0) c->r[9] += 4;
        *H(c->r[10] + 4) = (uint16_t)c->r[9];
    }
    ARG(1) = *H(c->r[10] + 4) | 0x8000;
    *H(c->r[10] + 4) = (uint16_t)ARG(1); call(c, f_088215C4, 0x08840AC0u);
    frame_out(c);
}



void f_0889DB48(Cpu *c);

/* (obj): 0x0889DB48 with +338 and +376 of the side picked by bit 0 of +53 of 0x08E75910 (0x092E3EA0
 * when set, else 0x092E4338); then the object starts at (0, -0xC2) / 0x67 with look 7, +9, +72 and +164
 * = 1, +96 = 0x320000, +148 = 3, +86 = 0xD, +11, +12, +14, +15, +38, +84 and +169 cleared and +4 one up
 * (s0 kept, 0x20 frame). */
SFA_FUNC(0883F548, start_by_side_db48) {
    gaddr o = frame_x_in(c);
    ARG(0) = (uint32_t)S8(0x08E75910u + 53) & 1;
    uint32_t side = ARG(0) != 0 ? 0x092E3EA0u : 0x092E4338u;
    ARG(1) = (uint32_t)S8(side + 376);
    ARG(0) = (uint32_t)S8(side + 338); call(c, f_0889DB48, 0x0883F58Cu);
    *H(o + 24) = 7;
    *B(o + 11) = 0;
    ARG(0) = 1;
    *B(o + 14) = 0;
    *B(o + 9) = 1;
    *H(o + 38) = 0;
    *B(o + 12) = 0;
    *H(o + 18) = 0xFF3E;
    *H(o + 16) = 0;
    *H(o + 22) = 0x67;
    *B(o + 15) = 0;
    *B(o + 169) = 0;
    *B(o + 72) = 1;
    *W(o + 96) = 0x320000;
    *W(o + 148) = 3;
    ARG(2) = *B(o + 4);
    ARG(1) = 0xD;
    *H(o + 86) = 0xD;
    *W(o + 164) = 1;
    *H(o + 84) = 0;
    ARG(0) = ARG(2) + 1;
    *B(o + 4) = (uint8_t)ARG(0);
    frame_s0_out(c);
}



void f_088215C4(Cpu *c);
void f_088231C8(Cpu *c);

/* (obj): +4 one up, +1 and +12 = 1, +38, +15, +14 and +11 cleared, +13 = 8; on the ground (+78) at (0x40,
 * 0x3A) with +84 from the half list at 0x08A12494 by the +13 of the current entry (+907) of the 24-byte
 * table at +860 of 0x09517A78, else at (0x8C, 0x2B) with +13 = 0x1E; then look 7, +9 cleared, +148 = 3
 * and +86 = 0x1D. */
SFA_FUNC(0883F924, start_panel_by_entry_2494) {
    *B(ARG(0) + 4) = (uint8_t)(*B(ARG(0) + 4) + 1);
    *B(ARG(0) + 1) = 1;
    *H(ARG(0) + 38) = 0;
    *B(ARG(0) + 15) = 0;
    *B(ARG(0) + 14) = 0;
    *B(ARG(0) + 11) = 0;
    *B(ARG(0) + 12) = 1;
    ARG(2) = 8;
    ARG(1) = (uint32_t)S8(ARG(0) + 78);
    *B(ARG(0) + 13) = 8;
    if (ARG(1) == 0) {
        *H(ARG(0) + 18) = 0x40;
        *H(ARG(0) + 22) = 0x3A;
        ARG(2) = *W(*W(0x09517A78u + 860));
        ARG(1) = (uint32_t)S8(0x09517A78u + 907) << 3;
        ARG(3) = ARG(1) + ARG(1);
        ARG(1) = ARG(2) + ARG(1) + ARG(3);
        ARG(1) = (uint32_t)S8(ARG(1) + 13);
        ARG(2) = 0x08A12494u;
        ARG(1) = *H(ARG(1) * 2 + ARG(2));
        *H(ARG(0) + 84) = (uint16_t)ARG(1);
    } else {
        *H(ARG(0) + 18) = 0x8C;
        *H(ARG(0) + 22) = 0x2B;
        *B(ARG(0) + 13) = 0x1E;
    }
    *H(ARG(0) + 24) = 7;
    *B(ARG(0) + 9) = 0;

    *W(ARG(0) + 148) = 3;
    *H(ARG(0) + 86) = 0x1D;
}

/* (obj): in the air (+78) it slides on by 0x18 a step: at step 1 until x reaches 0xC0, then (with +78 =
 * 1) +5 cleared and +10 of 0x08E75910 = 1, else +82 = 0x78 and step 2; at step 2 the wait +82 runs out
 * into step 3; at step 3 until x reaches 0x240, then +10 of 0x08E75910 = 1 and 0x088231C8; then
 * 0x088215C4 (s0 kept, 0x20 frame). */
SFA_FUNC(0883FE84, slide_in_c0_240) {
    gaddr o = frame_x_in(c);
    ARG(0) = (uint32_t)S8(o + 78);
    if (ARG(0) != 0) {
        ARG(2) = *B(o + 5);
        ARG(1) = 1;
        if (ARG(2) == ARG(1)) {
            ARG(3) = 0xC0;
            *H(o + 18) = (uint16_t)((uint32_t)S16(o + 18) + 0x18);
            ARG(2) = (uint32_t)S16(o + 18);
            if (ARG(2) == ARG(3)) {
                int one = ARG(0) == ARG(1);
                ARG(0) = 0x78;
                if (one) {
                    *B(o + 5) = 0;
                    ARG(0) = 1;
                    ARG(1) = 0x08E75910u;
                    *H(ARG(1) + 10) = 1;
                } else {
                    ARG(1) = 2;
                    *H(o + 82) = 0x78;
                    *B(o + 5) = 2;
                }
            }
        } else {
            ARG(0) = 2;
            if (ARG(2) == ARG(0)) {
                ARG(0) = (uint32_t)S16(o + 82) - 1;
                ARG(1) = ARG(0) << 16;
                *H(o + 82) = (uint16_t)ARG(0);
                ARG(0) = (uint32_t)((int32_t)ARG(1) >> 16);
                int left = ARG(0) != 0;
                ARG(0) = 3;
                if (!left) *B(o + 5) = 3;
            } else {
                ARG(0) = 3;
                if (ARG(2) == ARG(0)) {
                    ARG(1) = 0x240;
                    *H(o + 18) = (uint16_t)((uint32_t)S16(o + 18) + 0x18);
                    ARG(0) = (uint32_t)S16(o + 18);
                    int there = ARG(0) == ARG(1);
                    ARG(1) = 0x08E70000u;
                    if (there) {
                        ARG(0) = 1;
                        ARG(1) += 0x5910;
                        *H(ARG(1) + 10) = 1;
                        ARG(0) = o; call(c, f_088231C8, 0x0883FF60u);
                    }
                }
            }
        }
    }
    ARG(0) = o; call(c, f_088215C4, 0x0883FF68u);
    frame_s0_out(c);
}



void f_0882196C(Cpu *c);

/* (tail, 0x10 frame): the team key of the three slots' +775 (0x092E3EA0, then 0x092E47D0 and 0x092E4C68,
 * the two swapped when one is 2) in the first three bytes on the stack, looked up among the fourteen
 * four-byte rows at 0x08A0E024; r2 = the matching row, else 0; then the caller's ra (+4) back and the
 * frame gone. */
SFA_FUNC(08820F20, team_key_rows_e024) {
    ARG(0) = (uint32_t)S8(0x092E3EA0u + 775);
    ARG(1) = 0x092E0000u;
    *B(c->r[29]) = (uint8_t)ARG(0);
    ARG(2) = (uint32_t)S8(0x092E47D0u + 775);
    ARG(0) = (uint32_t)S8(0x092E4C68u + 775);
    ARG(1) = 2;
    *B(c->r[29] + 1) = (uint8_t)(ARG(2) == ARG(1) ? ARG(0) : ARG(2));
    *B(c->r[29] + 2) = (uint8_t)(ARG(0) == ARG(1) ? ARG(2) : ARG(0));
    ARG(0) = 0x08A0E024u;
    RETURN(0);
    ARG(3) = 0;
    for (;;) {
        ARG(2) = 0;
        ARG(1) = RESULT << 2;
        c->r[8] = ARG(1) + ARG(2);
        for (;;) {
            c->r[8] += ARG(0);
            c->r[9] = c->r[29] + ARG(2);
            c->r[8] = (uint32_t)S8(c->r[8]);
            c->r[9] = (uint32_t)S8(c->r[9]);
            int same = c->r[8] == c->r[9];
            ARG(2) += 1;
            if (!same) { ARG(3) = 1; break; }
            ARG(2) = (uint32_t)(int32_t)(int8_t)ARG(2);
            c->r[8] = (int32_t)ARG(2) < 4;
            int more = c->r[8] != 0;
            c->r[8] = ARG(1) + ARG(2);
            if (!more) break;
        }
        int found = ARG(3) == 0;
        ARG(1) = RESULT + 1;
        if (found) break;
        RETURN((uint32_t)(int32_t)(int8_t)ARG(1));
        ARG(1) = RESULT < 0xEu;
        ARG(3) = 0;
        if (ARG(1) == 0) { RETURN(0); break; }
    }
    c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

/* (obj): +148 = 6, +86 = 0x1D and the sprite list at 0x08B023CC (+156) built from the half list at
 * 0x09524A98 until -1: each six-byte entry flags 0x4000 and the offset pair for the half's low 7 bits
 * from the table of the current set (+856 of 0x09517A78) in 0x08A126B0, the last one flagged 0x8000 too;
 * +112 cleared, +82 = 3, +14 = 2 and 0x0882196C (obj, 0x08A126C8) (0x20 frame). */
SFA_FUNC(088406F8, build_sprite_list_23cc) {
    frame_ra_in(c);
    *W(ARG(0) + 148) = 6;
    ARG(2) = 0x1D;
    ARG(1) = 0x08B023CCu;
    *H(ARG(0) + 86) = 0x1D;
    *W(ARG(0) + 156) = ARG(1);
    c->r[9] = 0x4000;
    ARG(3) = 0xFFFFFFFFu;
    c->r[10] = ARG(1);
    c->r[8] = 0x09524A98u - 2;
    ARG(2) = 0x09517A78u;
    ARG(1) = 0x08A126B0u;
    for (;;) {
        c->r[11] = c->r[10];
        c->r[8] += 2;
        *H(c->r[11] + 4) = (uint16_t)c->r[9];
        c->r[10] = (uint32_t)S16(c->r[8]);
        if (c->r[10] == ARG(3)) { ARG(1) = *H(c->r[11] + 4); break; }
        RETURN(*W(((uint32_t)S8(ARG(2) + 856) << 2) + ARG(1)));
        c->r[10] = RESULT + ((c->r[10] & 0x7F) << 2);
        *H(c->r[11]) = *H(c->r[10]);
        c->r[10] += 2;
        RETURN((uint32_t)S16(c->r[10]));
        c->r[10] = c->r[11] + 6;
        *H(c->r[11] + 2) = (uint16_t)RESULT;
    }
    ARG(2) = 3;
    ARG(1) |= 0x8000;
    *H(c->r[11] + 4) = (uint16_t)ARG(1);
    *H(ARG(0) + 112) = 0;
    *H(ARG(0) + 82) = 3;
    *B(ARG(0) + 14) = 2;
    ARG(1) = 0x08A126C8u; call(c, f_0882196C, 0x088407C4u);
    frame_out(c);
}

/* (obj): +148 = 6, +86 = 0x1D and the sprite list at 0x08B023E4 (+156) built in twelve-byte pairs from
 * the half list at 0x09524AA0 until a negative one: each the second half of its entry in the table of the
 * current set (+856 of 0x09517A78) in 0x08A126B0 at (it, 0) and (it, 0), flagged 0x4000, the last flag
 * 0x8000 too; +112, +18 and +22 cleared, +82 = 3, +14 = 2 and 0x0882196C (obj, 0x08A126C8) (0x20
 * frame). */
SFA_FUNC(088407D0, build_sprite_pairs_23e4) {
    frame_ra_in(c);
    ARG(1) = 6;
    ARG(2) = 0x1D;
    *W(ARG(0) + 148) = 6;
    *H(ARG(0) + 86) = 0x1D;
    c->r[10] = 0x08B023E4u;
    *W(ARG(0) + 156) = c->r[10];
    c->r[9] = 0x4000;
    *H(c->r[10] + 4) = 0x4000;
    *H(c->r[10] + 10) = 0x4000;
    c->r[8] = 0x09524AA0u;
    ARG(3) = (uint32_t)S16(c->r[8]);
    ARG(2) = 0x09517A78u;
    ARG(1) = 0x08A126B0u;
    while ((int32_t)ARG(3) >= 0) {
        c->r[11] = *W(((uint32_t)S8(ARG(2) + 856) << 2) + ARG(1));
        ARG(3) = (uint32_t)S16(c->r[11] + (ARG(3) << 2) + 2);
        *H(c->r[10] + 2) = 0;
        *H(c->r[10]) = (uint16_t)ARG(3);
        *H(c->r[10] + 4) = (uint16_t)c->r[9];
        *H(c->r[10] + 6) = (uint16_t)ARG(3);
        *H(c->r[10] + 8) = 0;
        *H(c->r[10] + 10) = (uint16_t)c->r[9];
        c->r[8] += 2;
        c->r[10] += 0xC;
        ARG(3) = (uint32_t)S16(c->r[8]);
    }
    ARG(1) = *H(c->r[10] + 10);
    ARG(2) = 3;
    ARG(1) |= 0x8000;
    *H(c->r[10] + 10) = (uint16_t)ARG(1);
    *H(ARG(0) + 112) = 0;
    *H(ARG(0) + 82) = 3;
    *B(ARG(0) + 14) = 2;
    *H(ARG(0) + 18) = 0;
    *H(ARG(0) + 22) = 0;
    ARG(1) = 0x08A126C8u; call(c, f_0882196C, 0x088408A0u);
    frame_out(c);
}



void f_088739CC(Cpu *c);

/* (fighter, list end): r2 = 1 when one of twelve fighters from the end back (0x168 bytes apart), in play
 * (+0), of the other team (+121), with a hit box (+256 entry's first byte) and not at step 0x22 (+2), is
 * caught by 0x088739CC (fighter, it, the fighter's +224 row for its +296 entry's +1, its +208 box) (s0..s4
 * kept, 0x30 frame). */
SFA_FUNC(08874798, hit_any_of_twelve_39cc) {
    frame_alloc(c, 0x30);
    ARG(2) = *W(ARG(0) + 296);
    frame_keep_s(c, 32, 4);
    gaddr s4 = set_s(c, 4, *W(ARG(0) + 224));
    ARG(2) = (uint32_t)*B(ARG(2) + 1) << 5;
    frame_keep_s(c, 16, 0);
    frame_keep_s(c, 20, 1);
    frame_keep_s(c, 24, 2);
    frame_keep_s(c, 28, 3);
    gaddr s3 = set_s(c, 3, 0xB);
    s4 = set_s(c, 4, s4 + (ARG(2)));
    gaddr s2 = set_s(c, 2, 0x22);
    gaddr s1 = set_s(c, 1, ARG(0));
    gaddr s0 = set_s(c, 0, ARG(1));
    frame_keep_ra(c, 36);
    RETURN(0);
    for (;;) {
        int skip = 1;
        ARG(0) = *B(s0);
        if (ARG(0) != 0) {
            ARG(0) = (uint32_t)S8(s1 + 121);
            ARG(1) = (uint32_t)S8(s0 + 121);
            if (ARG(0) != ARG(1)) {
                ARG(0) = *W(s0 + 256);
                if (ARG(0) != 0) {
                    ARG(0) = *B(ARG(0));
                    if (ARG(0) != 0) {
                        ARG(1) = *B(s0 + 2);
                        if (ARG(1) != s2) skip = 0;
                    }
                }
            }
        }
        if (!skip) {
            ARG(3) = *W(s0 + 208) + (ARG(0) << 3);
            ARG(0) = s1;
            ARG(1) = s0;
            ARG(2) = s4; call(c, f_088739CC, 0x08874838u);
            if (RESULT != 0) { RETURN(1); break; }
        }
        s3 = set_s(c, 3, s3 - (1));
        int more = (int32_t)s3 >= 0;
        s0 = set_s(c, 0, s0 - (0x168));
        if (!more) { RETURN(0); break; }
    }
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(frame_at(c, 16) + 4 * k);
    frame_take_ra(c, 36);
    frame_free(c, 0x30);
}



void f_08821368(Cpu *c);
void f_088215C4(Cpu *c);

/* (fighter, list): for each entry up to its count +72 the three-byte rows of 0x08A0EEA8 (from row 10 with
 * +191 set): the first byte into 0x09517988 and the third into 0x095179B0, or a roll of 0x08821368 mod 3
 * less 1 when it is -2 (s0..s7 and fp kept at +0..+32, 0x30 frame). */
SFA_FUNC(0882F53C, rows_eea8_with_rolls) {
    frame_alloc(c, 0x30);
    ARG(0) = (uint32_t)S8(ARG(0) + 191);
    frame_keep_s(c, 0, 0);
    frame_keep_s(c, 4, 1);
    set_s(c, 1, 0);
    set_s(c, 0, ARG(1));
    frame_keep_s(c, 8, 2);
    frame_keep_s(c, 12, 3);
    frame_keep_s(c, 16, 4);
    frame_keep_s(c, 20, 5);
    frame_keep_s(c, 24, 6);
    frame_keep_s(c, 28, 7);
    *W(frame_at(c, 32)) = get_reg(c, R_S8);
    frame_keep_ra(c, 36);
    if (ARG(0) != 0) set_s(c, 1, 0x1E);
    ARG(0) = (int32_t)S16(get_s(c, 0) + 72) < 0;
    set_s(c, 2, 0);
    if (ARG(0) == 0) {
        set_s(c, 3, 0x08A0EEA8u);
        set_s(c, 4, 0x09517988u);
        set_s(c, 7, 0x095179B0u);
        set_s(c, 5, 0xFFFFFFFEu);
        set_s(c, 6, 3);
        do {
            ARG(0) = get_s(c, 1) + get_s(c, 3);
            ARG(1) = (uint32_t)S8(ARG(0));
            ARG(2) = get_s(c, 2) + get_s(c, 4);
            ARG(0) = (uint32_t)S8(ARG(0) + 2);
            *B(ARG(2)) = (uint8_t)ARG(1);
            set_reg(c, R_S8, get_s(c, 2) + get_s(c, 7));
            if (ARG(0) == get_s(c, 5)) {
                call(c, f_08821368, 0x0882F5D0u);
                DIV(c, RESULT, get_s(c, 6));
                ARG(0) = c->hi - 1;
            }
            *B(get_reg(c, R_S8)) = (uint8_t)ARG(0);
            set_reg(c, R_S8, (uint32_t)S16(get_s(c, 0) + 72));
            set_s(c, 2, get_s(c, 2) + (1));
            ARG(0) = (int32_t)get_reg(c, R_S8) < (int32_t)get_s(c, 2);
            set_s(c, 1, get_s(c, 1) + (3));
        } while (ARG(0) == 0);
    }
    frame_take_s(c, 0, 0);
    for (int k = 1; k < 8; k++) set_s(c, k, *W(frame_at(c, 0) + 4 * k));
    set_reg(c, R_S8, *W(frame_at(c, 32)));
    frame_take_ra(c, 36);
    frame_free(c, 0x30);
}

/* (object): the +82 timer run down; at 0 it restarts at 3 and the frame +114 steps (kept in 0..8) into
 * +13 (+6); then the offsets +18 and +22 (negated) from the frame's pair in the table of 0x08A126B0 by
 * 0x09517DD0, at the wave half of 0x09524A98 by 0x09524A90 (& 0x7F); then 0x088215C4. */
SFA_FUNC(08840C38, wave_offsets_step) {
    frame_ra_in(c);
    c->r[9] = (uint32_t)S16(ARG(0) + 82);
    if (c->r[9] == 0) {
        *H(ARG(0) + 114) = (uint16_t)(S16(ARG(0) + 114) + 1);
        *H(ARG(0) + 82) = 3;
        if ((int32_t)S16(ARG(0) + 114) >= 9) *H(ARG(0) + 114) = 0;
        *B(ARG(0) + 13) = (uint8_t)(S16(ARG(0) + 114) + 6);
    } else {
        *H(ARG(0) + 82) = (uint16_t)(c->r[9] - 1);
    }
    ARG(1) = ((uint32_t)S16(*B(0x09524A90u) * 2 + 0x09524A98u) & 0x7F) << 1;
    c->r[8] = *W(((uint32_t)S8(0x09517DD0u) << 2) + 0x08A126B0u);
    ARG(2) = ARG(0);
    ARG(0) = c->r[8] + ARG(1) + ARG(1);
    *H(ARG(2) + 18) = (uint16_t)S16(ARG(0));
    *H(ARG(2) + 22) = (uint16_t)(0 - (uint32_t)S16(ARG(0) + 2));
    ARG(0) = ARG(2);
    call(c, f_088215C4, 0x08840D24u);
    frame_out(c);
}



void f_0880A6CC(Cpu *c);
void f_08821368(Cpu *c);

/* a * b into lo/hi, the low word back. */
static uint32_t mul_lo(Cpu *c, uint32_t a, uint32_t b) {
    int64_t m = (int64_t)(int32_t)a * (int32_t)b;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    return c->lo;
}

/* (player, pad): unless +89 or the pad's +36, the name of the 0x08A12090 entry for 0x09517A78's +901
 * drawn by 0x0880A6CC from 0x08A120AC at (0x18, or the 0x08A120CC half with +57 bit 1; 0xB8) while +32
 * bit 0x20 is set, with the 0x08A120DC suffix for +338 of 0x092E47D0 0x38 further on for entry 7
 * (s0..s2 and ra kept at +32, 0x30 frame). */
SFA_FUNC(088391D0, draw_mode_name) {
    frame_open(c, 0x30, 32, 3, 44);
    uint32_t s0, s1, s2;
    ARG(2) = (uint32_t)S8(ARG(0) + 89);
    s0 = set_s(c, 0, 0x09517A78u);
    if (ARG(2) == 0 && S8(ARG(1) + 36) == 0) {
        s0 = set_s(c, 0, (uint32_t)S8((uint32_t)S8(s0 + 901) + 0x08A12090u));
        if ((int16_t)s0 >= 0) {
            s2 = set_s(c, 2, 0x18);
            if (S8(ARG(0) + 57) & 1) s2 = set_s(c, 2, (uint32_t)S16(s0 + s0 + 0x08A120CCu));
            s1 = set_s(c, 1, 0xB8);
            if (*B(ARG(0) + 32) & 0x20) {
                ARG(0) = *W((s0 << 2) + 0x08A120ACu);
                ARG(1) = 1; ARG(2) = s2; ARG(3) = s1; c->r[8] = 3;
                call(c, f_0880A6CC, 0x08839288u);
                if (s0 == 7) {
                    ARG(2) = (uint32_t)(int32_t)(int16_t)(s2 + 0x38);
                    ARG(0) = *W(((uint32_t)S8(0x092E47D0u + 338) << 2) + 0x08A120DCu);
                    ARG(1) = 1; ARG(3) = s1; c->r[8] = 3;
                    call(c, f_0880A6CC, 0x088392CCu);
                }
            }
        }
    }
    frame_close(c, 0x30, 32, 3, 44);
}

/* (player): the 0x09517A78 settings (+858 into +37, six words from +868 into +60) copied into its
 * 0x354-byte block (the +784 pointer of 0x092E3EA0 / 0x092E4338 for side 0, else 0x09358528 /
 * 0x0935887C, by bit 1 of +53 of 0x08E75910), then that block copied into slot +5 (row of 0x08A123D8)
 * of 0x09517E38. */
SFA_FUNC(0883E530, store_player_block) {
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1), t2 = get_reg(c, R_T2), t3 = get_reg(c, R_T3);
    ARG(2) = 0x08E75910u;
    t1 = set_reg(c, R_T1, (uint32_t)S8(ARG(0) + 11));
    t0 = set_reg(c, R_T0, (uint32_t)S8(ARG(2) + 53) & 1);
    ARG(3) = 0x09517A78u;
    ARG(1) = 0x08A123D8u;
    if (t1 == 0) {
        t0 = set_reg(c, R_T0, t0 != 0 ? 0x092E3EA0u : 0x092E4338u);
        t1 = set_reg(c, R_T1, *W(t0 + 784));
    } else {
        t1 = set_reg(c, R_T1, t0 != 0 ? 0x09358528u : 0x0935887Cu);
    }
    t2 = set_reg(c, R_T2, ARG(3));
    t3 = set_reg(c, R_T3, (uint32_t)S8(t2 + 858));
    *B(t1 + 37) = (uint8_t)t3;
    for (ARG(3) = 0; (int32_t)ARG(3) < 6; ARG(3)++) {
        t3 = set_reg(c, R_T3, *W(t2 + 868));
        *W(t1 + 60) = t3;
        t2 = set_reg(c, R_T2, t2 + 4);
        t1 = set_reg(c, R_T1, t1 + 4);
    }
    ARG(3) = (uint32_t)S8(ARG(0) + 5);
    ARG(0) = (uint32_t)S8(ARG(0) + 11);
    ARG(1) = (uint32_t)S8(ARG(3) * 3 + ARG(1));
    if (ARG(0) == 0) t0 = set_reg(c, R_T0, *W(t0 + 784));
    else t0 = set_reg(c, R_T0, (S8(ARG(2) + 53) & 1) ? 0x09358528u : 0x0935887Cu);
    ARG(1) = mul_lo(c, ARG(1), 0x354) + 0x09517E38u;
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
    for (ARG(3) = 0; ARG(3) < 0x354u; ARG(3)++) {
        *B(ARG(1)) = *B(t0);
        t0 = set_reg(c, R_T0, t0 + 1);
        ARG(1) += 1;
    }
    ARG(0) = 0;
}

/* (fighter, character, colour, mode): the pick stored (+338, +386, +376; +430, +439, +440 clear); colour
 * 2 is 0 with +440 set (and +439 for character 10); colour 3 and mode 6 are rolled from 0x08A12000 and
 * 0x08A12008; then the shadow characters swapped (4 <-> 0x12, 6 <-> 0x14) by whether the colour is -1
 * (s0, s1 and ra kept at +0, 0x10 frame). */
SFA_FUNC(08838D74, store_pick) {
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x10);
    *B(ARG(0) + 430) = 0;
    *B(ARG(0) + 439) = 0;
    *B(ARG(0) + 386) = (uint8_t)ARG(2);
    *B(ARG(0) + 440) = 0;
    *B(ARG(0) + 338) = (uint8_t)ARG(1);
    ARG(1) = (uint32_t)S8(ARG(0) + 386);
    frame_keep_s(c, 4, 1);
    *B(ARG(0) + 376) = (uint8_t)ARG(3);
    ARG(2) = 2;
    s1 = set_s(c, 1, 6);
    *W(frame_at(c, 0)) = s0;
    frame_keep_ra(c, 8);
    s0 = set_s(c, 0, ARG(0));
    if (ARG(1) == ARG(2)) {
        *B(s0 + 386) = 0;
        ARG(0) = 1;
        ARG(1) = (uint32_t)S8(s0 + 338);
        ARG(2) = 0xA;
        *B(s0 + 440) = 1;
        if (ARG(1) == ARG(2)) *B(s0 + 439) = 1;
    }
    if (S8(s0 + 386) == 3) {
        call(c, f_08821368, 0x08838DE4u);
        ARG(1) = 0x08A12000u;
        *B(s0 + 386) = (uint8_t)S8((RESULT & 7) + ARG(1));
    }
    if ((uint32_t)S8(s0 + 376) == s1) {
        call(c, f_08821368, 0x08838E10u);
        ARG(1) = 0x08A12008u;
        *B(s0 + 376) = (uint8_t)S8((RESULT & 7) + ARG(1));
    }
    ARG(1) = (uint32_t)S8(s0 + 386);
    ARG(2) = 0xFFFFFFFFu;
    ARG(0) = (uint32_t)S8(s0 + 338);
    if (ARG(1) == ARG(2)) {
        ARG(1) = 4;
        if (ARG(0) == ARG(1)) { *B(s0 + 338) = 0x12; ARG(0) = (uint32_t)S8(s0 + 338); }
        int six = ARG(0) == s1;
        ARG(0) = 0x14;
        if (six) *B(s0 + 338) = 0x14;
    } else {
        ARG(1) = 0x12;
        if (ARG(0) == ARG(1)) { *B(s0 + 338) = 4; ARG(0) = (uint32_t)S8(s0 + 338); }
        ARG(1) = 0x14;
        if (ARG(0) == ARG(1)) *B(s0 + 338) = (uint8_t)s1;
    }
    s0 = set_s(c, 0, *W(frame_at(c, 0)));
    frame_take_s(c, 4, 1);
    frame_take_ra(c, 8);
    frame_free(c, 0x10);
}



void f_0880A39C(Cpu *c);
void f_0880A6CC(Cpu *c);
void f_0880ABD4(Cpu *c);
void f_0880AEA8(Cpu *c);
void f_08821B6C(Cpu *c);
void f_08821F9C(Cpu *c);
void f_08823338(Cpu *c);
void f_0882EACC(Cpu *c);
void f_0882FC2C(Cpu *c);
void f_08830384(Cpu *c);
void f_0883296C(Cpu *c);
void f_0887C4CC(Cpu *c);

/* a * b into lo/hi, the low word back. */
static uint32_t mul_lo_tails475(Cpu *c, uint32_t a, uint32_t b) {
    int64_t m = (int64_t)(int32_t)a * (int32_t)b;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    return c->lo;
}

/* One side's palette: its +376 colour block (256 bytes for 0x29, else 160) of the given table by
 * 0x0880AEA8 at its +13. */
static void side_palette_at(Cpu *c, uint32_t p, uint32_t table, uint32_t ra29, uint32_t ra) {
    ARG(3) = (uint32_t)S8(p + 338);
    ARG(1) = (uint32_t)S8(p + 376);
    ARG(0) = *W(table);
    c->r[8] = 0x29;
    ARG(2) = *B(p + 13);
    int big = ARG(3) == c->r[8];
    ARG(3) = ARG(2);
    ARG(1) = big ? (ARG(1) << 8) : (ARG(1) << 7) + (ARG(1) << 5);
    ARG(2) = big ? 0 : ARG(1);
    ARG(1) = ARG(0) + ARG(1);
    ARG(0) = 0; ARG(2) = 0; c->r[8] = 3;
    c->r[31] = big ? ra29 : ra; f_0880AEA8(c);
}

/* (player): its stored block (slot +5 of 0x08A12388 in 0x09517E38) copied into the live 0x354-byte
 * block of the other side (0x09358528 / 0x0935887C by bit 1 of +53 of 0x08E75910), which the side's
 * block (0x092E3EA0 / 0x092E4338) points at (+784) and takes its pick from (+338, +386, +352, +376,
 * +448, +450); +57 of 0x08E75910 from +53, and +858 and six words at +868 of 0x09517A78 from it. */
SFA_FUNC(0883D80C, load_player_block) {
    set_reg(c, R_T1, 0x08E75910u);
    ARG(2) = (uint32_t)S8(get_reg(c, R_T1) + 53) & 1;
    ARG(3) = 0x09358410u;
    ARG(1) = 0x09517A78u;
    set_reg(c, R_T0, ARG(2) != 0 ? 0 : 1);
    ARG(0) = (uint32_t)S8(((uint32_t)S8(ARG(0) + 5) << 2) + 0x08A12388u);
    RETURN(mul_lo_tails475(c, ARG(0), 0x354));
    ARG(2) = 0x354;
    set_reg(c, R_T2, ARG(3) + 0x118);
    set_reg(c, R_T3, RESULT + 0x09517E38u);
    set_reg(c, R_T0, mul_lo_tails475(c, get_reg(c, R_T0), 0x354));
    ARG(2) = get_reg(c, R_T0) + get_reg(c, R_T2);
    set_reg(c, R_T2, ARG(2));
    for (ARG(0) = 0; ARG(0) < 0x354u; ARG(0)++) {
        RETURN((uint32_t)S8(get_reg(c, R_T3)));
        *B(get_reg(c, R_T2)) = (uint8_t)RESULT;
        set_reg(c, R_T3, get_reg(c, R_T3) + (1));
        set_reg(c, R_T2, get_reg(c, R_T2) + (1));
    }
    ARG(0) = (S8(get_reg(c, R_T1) + 53) & 1) ? 0x092E3EA0u : 0x092E4338u;
    *W(ARG(0) + 784) = ARG(2);
    ARG(2) = get_reg(c, R_T0) + ARG(3);
    *B(ARG(0) + 338) = (uint8_t)S8(ARG(2) + 281);
    *B(ARG(0) + 386) = (uint8_t)S8(ARG(2) + 282);
    *W(ARG(0) + 352) = *W(ARG(2) + 288);
    set_reg(c, R_T3, (uint32_t)S8(ARG(0) + 338));
    set_reg(c, R_T2, (uint32_t)S8(ARG(2) + 283));
    RETURN((uint32_t)S8(ARG(0) + 386));
    *B(ARG(0) + 376) = (uint8_t)get_reg(c, R_T2);
    *B(ARG(0) + 448) = (uint8_t)get_reg(c, R_T3);
    *B(ARG(0) + 450) = (uint8_t)RESULT;
    ARG(0) = (uint32_t)S8(get_reg(c, R_T1) + 53);
    ARG(2) = (uint32_t)S8(ARG(2) + 317);
    *B(get_reg(c, R_T1) + 57) = (uint8_t)ARG(0);
    *B(ARG(1) + 858) = (uint8_t)ARG(2);
    set_reg(c, R_T1, get_reg(c, R_T0) + ARG(3));
    for (ARG(0) = 0; (int32_t)ARG(0) < 6; ARG(0)++) {
        ARG(2) = *W(get_reg(c, R_T1) + 340);
        *W(ARG(1) + 868) = ARG(2);
        set_reg(c, R_T1, get_reg(c, R_T1) + (4));
        ARG(1) += 4;
    }
    ARG(2) = 0;
}

/* (): unless +36 of 0x092E1228: in mode 3 (+114 of 0x08E75910) the round text 0x089FE2B4 and its
 * number (0x08B01F4C, from 0x08A0F6F9 by +907 of 0x09517A78) at 0x38 (0x110 on side 1), both look 7
 * shown; otherwise (no +89) the mode's +141..+143 into 0x08A0F7EA by 0x0883296C, drawn at 0x128 (0x14)
 * by 0xB8 (s0..s3 and ra kept at +32, 0x40 frame). */
SFA_FUNC(08832A6C, round_or_mode_text) {
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x40);
    ARG(0) = (uint32_t)S8(0x092E1228u + 36);
    for (int k = 0; k < 4; k++) *W(frame_at(c, 32) + 4 * k) = c->r[16 + k];
    frame_keep_ra(c, 48);
    s0 = set_s(c, 0, 0x08E70000u);
    if (ARG(0) == 0) {
        s0 = set_s(c, 0, 0x08E75910u);
        ARG(1) = (uint32_t)S8(s0 + 114);
        ARG(0) = 0x09510000u;
        if (ARG(1) == 3) {
            ARG(0) = (uint32_t)S8((uint32_t)S8(0x09517A78u + 907) + 0x08A0F6F8u + 1);
            *B(0x08B01F4Cu) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)S8(s0 + 53);
            s1 = set_s(c, 1, 0x08B01F4Cu);
            *B(s1 + 1) = 0;
            s0 = set_s(c, 0, (ARG(0) & 1) ? 0x110 : 0x38);
            ARG(0) = 0x089FE2B4u; ARG(1) = 1; ARG(2) = s0; ARG(3) = 0; set_reg(c, R_T0, 1);
            call(c, f_0880A6CC, 0x08832B04u);
            set_s(c, 2, 7);
            set_s(c, 3, 1);
            *B(RESULT + 3) = 7;
            *B(RESULT + 12) = 1;
            ARG(2) = (uint32_t)(int32_t)(int16_t)(s0 + 0x30);
            ARG(0) = s1; ARG(1) = 1; ARG(3) = 0; set_reg(c, R_T0, 1);
            call(c, f_0880A6CC, 0x08832B34u);
            *B(RESULT + 3) = 7;
            *B(RESULT + 12) = 1;
        } else {
            s1 = set_s(c, 1, s0);
            if (S8(s0 + 89) == 0) {
                ARG(1) = (uint32_t)S8(s1 + 141);
                s0 = set_s(c, 0, 0x08A0F7EAu);
                ARG(2) = (uint32_t)S8(s1 + 142);
                ARG(3) = (uint32_t)S8(s1 + 143);
                ARG(0) = s0; call(c, f_0883296C, 0x08832B68u);
                ARG(2) = (S8(s1 + 53) & 1) ? 0x14 : 0x128;
                ARG(0) = s0; ARG(1) = 1; ARG(3) = 0xB8; set_reg(c, R_T0, 3);
                call(c, f_0880A6CC, 0x08832B94u);
            }
        }
    }
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(frame_at(c, 32) + 4 * k);
    frame_take_ra(c, 48);
    frame_free(c, 0x40);
}

/* (tail, s0 the setting, s1 and s3 the two sides): each side without +373 gets its palette back
 * (0x092D9E00, 0x092D9E04), then both +373 set to s0, +424 and +336 cleared, the +1 flags of both
 * sides and of 0x092E47D0 / 0x092E4C68 cleared, 0x0880A39C, 0x08821F9C and 0x0880ABD4; then s0..s4 and
 * ra back from +32 and the 0x40 frame gone. */
SFA_FUNC(088D2384, restore_palettes_tail) {
    if (S8(c->r[17] + 373) == 0) side_palette_at(c, c->r[17], 0x092D9E00u, 0x088D23C8u, 0x088D23F4u);
    ARG(0) = (uint32_t)S8(c->r[19] + 373);
    if (ARG(0) == 0) side_palette_at(c, c->r[19], 0x092D9E04u, 0x088D2438u, 0x088D2464u);
    *B(c->r[17] + 373) = (uint8_t)c->r[16];
    *B(c->r[19] + 373) = (uint8_t)c->r[16];
    *H(c->r[19] + 424) = 0;
    *H(c->r[17] + 424) = 0;
    *B(c->r[19] + 336) = 0;
    *B(c->r[17] + 336) = 0;
    *B(0x092E4C68u + 1) = 0;
    ARG(0) = 0x092E47D0u;
    *B(ARG(0) + 1) = 0;
    *B(c->r[19] + 1) = 0;
    *B(c->r[17] + 1) = 0;
    call(c, f_0880A39C, 0x088D24A0u);
    call(c, f_08821F9C, 0x088D24A8u);
    call(c, f_0880ABD4, 0x088D24B0u);
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 52);
    c->r[29] += 0x40;
}

/* (mode, state): the CPU opponent for the side by bit 1 of +57 (the other side's block): +48 the
 * player's +337, the character from 0x08A0E7AE by the player's +338 (0x24 with +191) into 0x09517988 and
 * +338 (+432 set, +375 31), its colour ((+34 & 15) * 10 entry of 0x08A0ED68 + 1, doubled; else 2) and
 * +386 (into 0x095179B0); character 0x24 keeps the state's first half at +98 (+100 0x24), others
 * 0x0882FC2C; then +411 -1 and the state's +17 set. */
SFA_FUNC(0882F220, pick_cpu_opponent) {
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1);
    frame_alloc(c, 0x20);
    frame_keep_s(c, 16, 0);
    gaddr s0 = set_s(c, 0, ARG(1));
    *H(s0 + 20) = 0;
    *H(s0 + 72) = 0;
    ARG(1) = (uint32_t)S8(ARG(0) + 57);
    ARG(3) = 0x092E3EA0u;
    t0 = set_reg(c, R_T0, ARG(1) & 1);
    frame_keep_s(c, 20, 1);
    frame_keep_s(c, 24, 2);
    gaddr s2 = set_s(c, 2, 0x092E4338u);
    ARG(2) = ARG(3);
    gaddr s1 = set_s(c, 1, 1);
    ARG(1) = 0x24;
    frame_keep_ra(c, 28);
    if (t0 == 0) { ARG(2) = s2; s2 = set_s(c, 2, ARG(3)); }
    *B(s0 + 48) = (uint8_t)S8(ARG(2) + 337);
    t0 = set_reg(c, R_T0, *B((uint32_t)S8(ARG(2) + 338) + 0x08A0E7AEu));
    if (S8(ARG(0) + 191) != 0) t0 = set_reg(c, R_T0, ARG(1));
    *B(0x09517988u) = (uint8_t)t0;
    *B(s2 + 338) = (uint8_t)t0;
    ARG(3) = 0x1F;
    *B(s2 + 432) = 1;
    *B(s2 + 375) = 0x1F;
    t1 = set_reg(c, R_T1, 2);
    if (t0 == 0 || t0 == ARG(1)) {
        ARG(3) = (uint32_t)S8(s0 + 34) & 0xF;
        ARG(3) = (ARG(3) * 10) & 0xFF;
        ARG(3) = *B(ARG(3) + 0x08A0ED68u);
        t1 = set_reg(c, R_T1, (ARG(3) + 1) << 1);
    } else {
        ARG(3) = 0;
    }
    *B(s2 + 376) = (uint8_t)t1;
    *B(s2 + 449) = (uint8_t)t1;
    *B(s2 + 386) = (uint8_t)ARG(3);
    *B(0x095179B0u) = (uint8_t)ARG(3);
    t1 = set_reg(c, R_T1, 0x09510000u);
    if (t0 == ARG(1)) {
        ARG(0) = (uint32_t)S16(s0);
        *H(s0 + 100) = (uint16_t)t0;
        *H(s0 + 98) = (uint16_t)ARG(0);
    } else {
        ARG(3) = (uint32_t)S8(s2 + 338);
        ARG(1) = s0;
        call(c, f_0882FC2C, 0x0882F330u);
    }
    ARG(0) = 0xFFFFFFFFu;
    *B(s2 + 411) = 0xFF;
    *B(s0 + 17) = (uint8_t)s1;
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_s(c, 24, 2);
    frame_take_ra(c, 28);
    frame_free(c, 0x20);
}

/* (mode, state, player, block): unless +337 bit 2: with +79 0x0882EACC; otherwise both sides' +400
 * words and +404 halves merged, the state's +72 list (0x09517988) walked by 0x08830384 against side 0
 * to the first that fails, its index into +20 and, while in the list, its character and colour
 * (0x095179B0) into the block for 0x0882FC2C (s0..s6 and ra kept at +16, 0x30 frame). */
SFA_FUNC(088300B0, next_cpu_in_list) {
    gaddr s6 = get_s(c, 6);
    gaddr s5 = get_s(c, 5);
    gaddr s4 = get_s(c, 4);
    gaddr s3 = get_s(c, 3);
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x30);
    c->r[8] = (uint32_t)S8(ARG(2) + 337);
    frame_keep_s(c, 16, 0);
    frame_keep_s(c, 32, 4);
    frame_keep_s(c, 36, 5);
    s0 = set_s(c, 0, ARG(0));
    frame_keep_s(c, 20, 1);
    frame_keep_s(c, 24, 2);
    ARG(0) = c->r[8] & 2;
    s1 = set_s(c, 1, ARG(1));
    s2 = set_s(c, 2, ARG(2));
    s4 = set_s(c, 4, 0x092E3EA0u);
    s5 = set_s(c, 5, 0x092E4338u);
    frame_keep_s(c, 28, 3);
    frame_keep_s(c, 40, 6);
    frame_keep_ra(c, 44);
    s3 = set_s(c, 3, ARG(3));
    if (ARG(0) == 0) {
        if (S8(s1 + 79) != 0) {
            ARG(0) = s0; ARG(1) = s1;
            call(c, f_0882EACC, 0x08830114u);
        } else {
            ARG(0) = *W(s4 + 400) | *W(s5 + 400);
            *W(s5 + 400) = ARG(0);
            *W(s4 + 400) = ARG(0);
            ARG(0) = (uint32_t)S16(s4 + 404) | (uint32_t)S16(s5 + 404);
            *H(s5 + 404) = (uint16_t)ARG(0);
            *H(s4 + 404) = (uint16_t)ARG(0);
            ARG(0) = (int32_t)S16(s1 + 72) < 0;
            s5 = set_s(c, 5, 0);
            if (ARG(0) == 0) {
                s6 = set_s(c, 6, 0x09517988u);
                for (;;) {
                    ARG(0) = *B(s5 + s6);
                    ARG(1) = s4;
                    call(c, f_08830384, 0x0883016Cu);
                    ARG(0) = (uint32_t)S16(s1 + 72);
                    if (RESULT == 0) break;
                    s5 = set_s(c, 5, s5 + (1));
                    ARG(1) = (int32_t)ARG(0) < (int32_t)s5;
                    if (ARG(1) != 0) break;
                }
                ARG(0) = (int32_t)ARG(0) < (int32_t)s5;
            }
            *H(s1 + 20) = (uint16_t)s5;
            if (ARG(0) == 0) {
                *B(s3 + 338) = *B(s5 + 0x09517988u);
                *B(s3 + 386) = *B(s5 + 0x095179B0u);
                ARG(3) = (uint32_t)S8(s3 + 338);
                ARG(0) = s0; ARG(1) = s1; ARG(2) = s2;
                call(c, f_0882FC2C, 0x088301CCu);
            }
        }
    }
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_s(c, 24, 2);
    frame_take_s(c, 28, 3);
    frame_take_s(c, 32, 4);
    frame_take_s(c, 36, 5);
    frame_take_s(c, 40, 6);
    frame_take_ra(c, 44);
    frame_free(c, 0x30);
}

/* (menu): the side's 11-word pad block (0x08E75BA0, 0x08E75BCC for side 0) read by 0x08821B6C into
 * 0x09524A90, the cursor half into +894 of 0x09517A78; a confirm press (0x8080) moves the menu on (+8,
 * +10 clear) with sound 0x39 and three pieces (0x14 kinds 0 and 1, 4 kind 4) kept at 0x08B01F84.. (0x50
 * frame, s0, s1 and ra kept at +60). */
SFA_FUNC(0883BDF0, menu_confirm_pieces) {
    frame_alloc(c, 0x50);
    frame_keep_s(c, 60, 0);
    gaddr s0 = set_s(c, 0, ARG(0));
    ARG(0) = (uint32_t)S8(0x08E75910u + 53);
    ARG(1) = 0x08E70000u;
    ARG(2) = ARG(0) & 1;
    frame_keep_s(c, 64, 1);
    frame_keep_ra(c, 68);
    ARG(0) = 0x08E75BA0u;
    if (ARG(2) == 0) ARG(0) += 0x2C;
    for (int k = 0; k < 11; k++) *W(frame_at(c, 16) + 4 * k) = *W(ARG(0) + 4 * k);
    set_s(c, 1, 0x09520000u);
    ARG(1) = frame_at(c, 0x10);
    ARG(0) = 0x09524A90u;
    call(c, f_08821B6C, 0x0883BE90u);
    ARG(0) = (uint32_t)S16(*B(0x09524A90u) * 2 + 0x09524AE0u);
    ARG(1) = 0x09517A78u;
    ARG(2) = *W(frame_at(c, 28));
    *H(ARG(1) + 894) = (uint16_t)ARG(0);
    ARG(0) = ARG(2) & 0x8080;
    if (ARG(0) != 0) {
        *H(s0 + 10) = 0;
        *H(s0 + 8) = (uint16_t)(*H(s0 + 8) + 1);
        ARG(0) = 0; ARG(1) = 0x39; ARG(2) = 0xC0;
        call(c, f_0887C4CC, 0x0883BEE4u);
        ARG(0) = 0x14; ARG(1) = 0;
        call(c, f_08823338, 0x0883BEF0u);
        *W(0x08B01F84u) = RESULT;
        *B(RESULT + 131) = 0;
        ARG(0) = 0x14; ARG(1) = 1;
        call(c, f_08823338, 0x0883BF08u);
        *W(0x08B01F88u) = RESULT;
        ARG(0) = 4; ARG(1) = 4;
        call(c, f_08823338, 0x0883BF1Cu);
        ARG(0) = 0x08B00000u;
        *W(0x08B01F8Cu) = RESULT;
    }
    frame_take_s(c, 60, 0);
    frame_take_s(c, 64, 1);
    frame_take_ra(c, 68);
    frame_free(c, 0x50);
}



void f_0880A39C(Cpu *c);
void f_0880A6CC(Cpu *c);
void f_0882134C(Cpu *c);
void f_08821368(Cpu *c);
void f_088215C4(Cpu *c);
void f_08821F58(Cpu *c);
void f_08822444(Cpu *c);
void f_08822EAC(Cpu *c);
void f_08822EE4(Cpu *c);
void f_08822F1C(Cpu *c);
void f_08822F54(Cpu *c);
void f_088231C8(Cpu *c);
void f_08823338(Cpu *c);
void f_08825FF8(Cpu *c);
void f_088261A0(Cpu *c);
void f_0882E0D0(Cpu *c);
void f_0882F024(Cpu *c);
void f_0883021C(Cpu *c);
void f_08830334(Cpu *c);
void f_08830348(Cpu *c);
void f_08830384(Cpu *c);
void f_0887C4CC(Cpu *c);
void f_089E0B64(Cpu *c);

/* A side's +426 win streak one on, kept under 100, shown at +451. */
static void streak_on(Cpu *c, gaddr side) {
    ARG(0) = (uint32_t)S16(side + 426) + 1;
    ARG(1) = ARG(0) << 16;
    *H(side + 426) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)ARG(1) >> 16);
    ARG(0) = (int32_t)ARG(0) < 100;
    int under = ARG(0) != 0;
    ARG(0) = 0x63;
    if (!under) *H(side + 426) = 0x63;
    ARG(0) = (uint32_t)S16(side + 426);
    *B(side + 451) = (uint8_t)ARG(0);
}

/* A select-screen key of the pad copy at +28 of the frame: confirm (0x8000 / 0x80) or cancel (0x100),
 * each only while the 0x08B01F84 piece's +129 is set; 1 confirm, 2 cancel, 0 none. */
static int pad_choice(Cpu *c) {
    ARG(0) = *W(c->r[29] + 28);
    if ((ARG(0) & 0x8000) != 0 || (ARG(0) & 0x80) != 0) {
        if (*B(*W(0x08B01F84u) + 129) != 0) return 1;
    }
    ARG(0) &= 0x100;
    if (ARG(0) == 0) return 0;
    return *B(*W(0x08B01F84u) + 129) != 0 ? 2 : 0;
}

/* The pad keys (low half) of the side by +53 of 0x08E75910: +12 of 0x08E75BA0 for bit 1, else +56. */
static uint32_t side_pad_keys(void) {
    return *W(0x08E75BA0u + ((S8(0x08E75910u + 53) & 1) != 0 ? 12 : 56)) & 0xFFFF;
}

/* The menu (s0) on by one step (+2), or two when +28 is clear. */
static void menu_step_on(Cpu *c) {
    ARG(0) = (uint32_t)S8(c->r[16] + 28);
    c->r[17] = *H(c->r[16] + 2);
    ARG(0) = c->r[17] + (ARG(0) != 0 ? 1 : 2);
    *H(c->r[16] + 2) = (uint16_t)ARG(0);
}

/* (pad, index, last): r2 the index moved by the pad (copied to the frame): a press up (8) / down (4)
 * one back / on (sound 0x38, the repeat timer +6 of timer 20), a hold (+4 word) the same each time the
 * timer runs out (then 6), wrapping 0..last (s0..s2 and ra kept at +104, 0x80 frame); ra the four
 * sound calls' returns (press back / on, hold back / on). */
static void index_by_pad_repeat(Cpu *c, gaddr timer, const uint32_t ra[4]) {
    c->r[29] -= 0x80;
    *W(c->r[29] + 108) = c->r[17];
    c->r[17] = ARG(2) << 24;
    for (int k = 0; k < 11; k++) *W(c->r[29] + 60 + 4 * k) = *W(ARG(0) + 4 * (uint32_t)k);
    ARG(0) = *W(c->r[29] + 72);
    c->r[17] = (uint32_t)((int32_t)c->r[17] >> 24);
    ARG(2) = ARG(0) & 8;
    *W(c->r[29] + 104) = c->r[16];
    *W(c->r[29] + 112) = c->r[18];
    *W(c->r[29] + 116) = c->r[31];
    c->r[16] = ARG(1);
    if (ARG(2) != 0) {
        ARG(0) = 0; ARG(1) = 0x38; ARG(2) = 0xC0;
        c->r[31] = ra[0]; f_0887C4CC(c);
        ARG(1) = timer;
        ARG(0) = 0x14;
        c->r[16] -= 1;
        *B(ARG(1) + 6) = 0x14;
        if ((int32_t)c->r[16] < 0) c->r[16] = c->r[17];
    } else if ((ARG(0) & 4) != 0) {
        ARG(0) = 0; ARG(1) = 0x38; ARG(2) = 0xC0;
        c->r[31] = ra[1]; f_0887C4CC(c);
        ARG(1) = timer;
        ARG(0) = 0x14;
        c->r[16] += 1;
        *B(ARG(1) + 6) = 0x14;
        ARG(0) = (int32_t)c->r[17] < (int32_t)c->r[16];
        if (ARG(0) != 0) c->r[16] = 0;
    } else {
        ARG(0) = *W(c->r[29] + 64);
        ARG(1) = ARG(0) & 8;
        int back = ARG(1) != 0;
        ARG(0) &= 4;
        c->r[18] = timer & 0xFFFF0000u;
        if (back || ARG(0) != 0) {
            c->r[18] = timer;
            ARG(0) = (uint32_t)S8(c->r[18] + 6) - 1;
            ARG(1) = ARG(0) << 24;
            *B(c->r[18] + 6) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)ARG(1) >> 24);
            int due = (int32_t)ARG(0) < 0;
            ARG(0) = 0;
            if (due) {
                ARG(1) = 0x38; ARG(2) = 0xC0;
                c->r[31] = back ? ra[2] : ra[3]; f_0887C4CC(c);
                ARG(0) = 6;
                if (back) {
                    c->r[16] -= 1;
                    *B(c->r[18] + 6) = 6;
                    if ((int32_t)c->r[16] < 0) c->r[16] = c->r[17];
                } else {
                    c->r[16] += 1;
                    *B(c->r[18] + 6) = 6;
                    ARG(0) = (int32_t)c->r[17] < (int32_t)c->r[16];
                    if (ARG(0) != 0) c->r[16] = 0;
                }
            }
        }
    }
    RETURN(c->r[16]);
    c->r[16] = *W(c->r[29] + 104);
    c->r[17] = *W(c->r[29] + 108);
    c->r[18] = *W(c->r[29] + 112);
    c->r[31] = *W(c->r[29] + 116);
    c->r[29] += 0x80;
}

/* A count (cut to 99) written as two characters at at: the tens (a space for none) and the units. */
static void two_digits_at(Cpu *c, gaddr at, uint32_t n) {
    ARG(2) = 0xA;
    ARG(3) = (uint32_t)(int32_t)(int8_t)n;
    c->r[8] = (int32_t)ARG(3) < 99;
    if (c->r[8] == 0) ARG(3) = 0x63;
    DIV(c, ARG(3), ARG(2));
    c->r[8] = c->lo;
    if (c->r[8] == 0) {
        c->r[8] = 0x20;
        *B(at) = 0x20;
    } else {
        c->r[8] = c->lo + 0x30;
        *B(at) = (uint8_t)c->r[8];
    }
    ARG(3) = c->hi + 0x30;
    *B(at + 1) = (uint8_t)ARG(3);
}

/* A number written right-aligned in the 8-character text at base: its digits from +7 down ('0' alone
 * for none), the rest spaces (r7 / r8 the place, r9 / r10 scratch as the original). */
static void decimal_right_in8(Cpu *c, gaddr base, uint32_t n) {
    uint32_t at = 7;
    if (n != 0) {
        c->r[10] = 0xA;
        do {
            DIVU(c, n, c->r[10]);
            c->r[11] = at + base;
            RETURN(c->hi);
            *B(c->r[11]) = (uint8_t)(RESULT + 0x30);
            n = c->lo;
            at -= 1;
        } while (n != 0);
    }
    c->r[9] = 0x30;
    if (at == 7) {
        *B(at + base) = 0x30;
        at -= 1;
    }
    c->r[9] = 0x20;
    while ((int32_t)at >= 0) {
        *B(at + base) = 0x20;
        at -= 1;
    }
}

/* (mode, pad): the +18 count runs out: 0x0880A39C, 0x08821F58, 0x08822444, 0x0882E0D0, +123 of the
 * layer 0x092E88A0 clear and 0x089E0B64 (black); then in mode 3 (+114) without the pad's +150 the
 * +900 continue state of 0x09517A78: set (to 2) or, the first time, the mode's counters cleared (+43,
 * +54 set, +72 -1, +920 0, the sides' +1 flags clear); at 2 the mode goes to phase 5; otherwise the pad's
 * +36 cleared and +4 on (s0..s2 and ra kept at +16). */
SFA_FUNC(0883B184, continue_count_out) {
    frame_alloc(c, 0x20);
    ARG(2) = (uint32_t)S16(ARG(0) + 18) - 1;
    frame_keep_s(c, 16, 0);
    frame_keep_s(c, 20, 1);
    gaddr s0 = set_s(c, 0, ARG(0));
    *H(ARG(0) + 18) = (uint16_t)ARG(2);
    gaddr s1 = set_s(c, 1, 0x09517A78u);
    ARG(0) = (uint32_t)(int32_t)(int16_t)ARG(2);
    frame_keep_s(c, 24, 2);
    frame_keep_ra(c, 28);
    gaddr s2 = set_s(c, 2, ARG(1));
    if (ARG(0) == 0) {
        call(c, f_0880A39C, 0x0883B1C8u);
        call(c, f_08821F58, 0x0883B1D0u);
        call(c, f_08822444, 0x0883B1D8u);
        call(c, f_0882E0D0, 0x0883B1E0u);
        *B(0x092E88A0u + 123) = 0;
        ARG(0) = 0xFF000000u; ARG(1) = ARG(0); ARG(2) = ARG(0);
        call(c, f_089E0B64, 0x0883B1FCu);
        if (S8(s0 + 114) != 3 || S8(s2 + 150) != 0) {
            *B(s2 + 36) = 0;
            *H(s0 + 4) = (uint16_t)(*H(s0 + 4) + 1);
        } else {
            ARG(1) = (uint32_t)S8(s1 + 900);
            ARG(0) = 2;
            if (ARG(1) != 0) {
                *B(s1 + 900) = 2;
            } else {
                static const uint8_t halves[8] = { 22, 20, 18, 16, 10, 8, 6, 4 };
                for (int k = 0; k < 8; k++) *H(s0 + halves[k]) = 0;
                *B(s0 + 43) = 1;
                *B(s0 + 54) = 1;
                *B(s0 + 72) = 0xFF;
                *W(s1 + 920) = 0;
                *B(0x092E4C68u + 1) = 0;
                *B(0x092E47D0u + 1) = 0;
                *B(0x092E4338u + 1) = 0;
                *B(0x092E3EA0u + 1) = 0;
                ARG(1) = 0x092E3EA0u; ARG(2) = 0xFFFFFFFFu;
            }
            s1 = set_s(c, 1, (uint32_t)S8(s1 + 900));
            if (s1 == ARG(0)) {
                ARG(0) = 5;
                *H(s0 + 4) = 5;
                *H(s0 + 6) = 0;
                *H(s0 + 8) = 0;
                *H(s0 + 10) = 0;
            } else {
                ARG(0) = 5;
            }
        }
    }
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_s(c, 24, 2);
    frame_take_ra(c, 28);
    frame_free(c, 0x20);
}

/* (credits): the scroll (+28 by +20) steps the 16-line window (+30 up, +40 the first line) every 16
 * pixels; each line of the 0x08A3E1F8 list (0xFFFF ends it: the next step at +4; 0 is a gap) drawn by
 * 0x0880A6CC from its 8-byte entry of 0x08A3D378 (colour, x offset, text) at (+26 + x, y) (s0..s6 and ra
 * kept at +32, 0x40 frame). */
SFA_FUNC(088D2970, credits_scroll_lines) {
    uint32_t t0 = get_reg(c, R_T0);
    frame_alloc(c, 0x40);
    *W(ARG(0) + 28) = *W(ARG(0) + 28) - *W(ARG(0) + 20);
    frame_keep_s(c, 52, 5);
    gaddr s5 = set_s(c, 5, (uint32_t)S16(ARG(0) + 30));
    frame_keep_s(c, 32, 0);
    gaddr s0 = set_s(c, 0, ARG(0));
    ARG(0) = (int32_t)s5 < -15;
    for (int k = 1; k < 5; k++) *W(frame_at(c, 32) + 4 * k) = c->r[16 + k];
    frame_keep_s(c, 56, 6);
    frame_keep_ra(c, 60);
    if (ARG(0) != 0) {
        *H(s0 + 40) = (uint16_t)((uint32_t)S16(s0 + 40) + 1);
        *H(s0 + 30) = (uint16_t)(s5 + 0x10);
        s5 = set_s(c, 5, (uint32_t)S16(s0 + 30));
    }
    gaddr s1 = set_s(c, 1, 0x08A3D378u);
    gaddr s6 = set_s(c, 6, (uint32_t)S16(s0 + 26));
    gaddr s4 = set_s(c, 4, 0);
    gaddr s2 = set_s(c, 2, 0xFFFF);
    gaddr s3 = set_s(c, 3, 0x08A3E1F8u);
    do {
        ARG(0) = *H(((uint32_t)S16(s0 + 40) + s4) * 2 + s3);
        if (ARG(0) == s2) {
            *B(s0 + 4) = (uint8_t)(*B(s0 + 4) + 1);
            t0 = get_reg(c, R_T0);
            break;
        }
        ARG(1) = s4 + 1;
        if (ARG(0) != 0) {
            ARG(0) = (ARG(0) << 3) + s1;
            ARG(1) = (uint32_t)S16(ARG(0) + 2);
            t0 = set_reg(c, R_T0, *H(ARG(0)));
            ARG(2) = (uint32_t)(int32_t)(int16_t)(s6 + ARG(1));
            ARG(0) = *W(ARG(0) + 4);
            t0 = set_reg(c, R_T0, t0 & 0xFF);
            ARG(1) = 7;
            ARG(3) = s5;
            call(c, f_0880A6CC, 0x088D2A78u);
            t0 = get_reg(c, R_T0);
            ARG(1) = s4 + 1;
        }
        ARG(0) = s5 + 0x10;
        s4 = set_s(c, 4, (uint32_t)(int32_t)(int16_t)ARG(1));
        s5 = set_s(c, 5, (uint32_t)(int32_t)(int16_t)ARG(0));
        ARG(0) = (int32_t)s4 < 16;
    } while (ARG(0) != 0);
    for (int k = 0; k < 7; k++) c->r[16 + k] = *W(frame_at(c, 32) + 4 * k);
    frame_take_ra(c, 60);
    frame_free(c, 0x40);
}

/* (fighter, record, slot, character, colour, mode): the record's pick for the slot (+3, +6, +9, +18
 * clear): colour 3 and mode 6 rolled from 0x08A12000 / 0x08A12008, the shadow characters swapped (4 <->
 * 0x12, 6 <-> 0x14) by colour -1, and the mode moved on (kept under 6) when the same character (or the
 * 0x15 / 0x25 pair, by 0x08830334) already uses it (s0..s6 and ra kept at +16, 0x30 frame). */
SFA_FUNC(08838E98, record_pick) {
    frame_alloc(c, 0x30);
    frame_keep_s(c, 24, 2);
    frame_keep_s(c, 28, 3);
    frame_keep_s(c, 32, 4);
    frame_keep_s(c, 36, 5);
    gaddr s2 = set_s(c, 2, (uint32_t)(int32_t)(int8_t)ARG(2));
    gaddr s3 = set_s(c, 3, (uint32_t)(int32_t)(int8_t)ARG(3));
    gaddr s4 = set_s(c, 4, (uint32_t)(int32_t)(int8_t)c->r[8]);
    gaddr s5 = set_s(c, 5, (uint32_t)(int32_t)(int8_t)c->r[9]);
    frame_keep_s(c, 16, 0);
    frame_keep_s(c, 40, 6);
    ARG(2) = 3;
    gaddr s6 = set_s(c, 6, 6);
    gaddr s0 = set_s(c, 0, ARG(0));
    frame_keep_s(c, 20, 1);
    frame_keep_ra(c, 44);
    gaddr s1 = set_s(c, 1, ARG(1));
    if (s4 == ARG(2)) {
        call(c, f_08821368, 0x08838EF8u);
        ARG(1) = 0x08A12000u;
        s4 = set_s(c, 4, (uint32_t)S8((RESULT & 7) + ARG(1)));
    }
    if (s5 == s6) {
        call(c, f_08821368, 0x08838F1Cu);
        ARG(1) = 0x08A12008u;
        s5 = set_s(c, 5, (uint32_t)S8((RESULT & 7) + ARG(1)));
    }
    ARG(0) = 0xFFFFFFFFu;
    if (s4 == ARG(0)) {
        if (s3 == 4) s3 = set_s(c, 3, 0x12);
        if (s3 == s6) s3 = set_s(c, 3, 0x14);
    } else {
        if (s3 == 0x12) s3 = set_s(c, 3, 4);
        if (s3 == 0x14) s3 = set_s(c, 3, 6);
    }
    ARG(0) = (uint32_t)S8(s0 + 338);
    call(c, f_08830334, 0x08838F78u);
    s6 = set_s(c, 6, RESULT & 0xFF);
    ARG(0) = s3;
    call(c, f_08830334, 0x08838F84u);
    ARG(0) = RESULT & 0xFF;
    ARG(1) = 0x15;
    ARG(2) = 0x25;
    int same = s6 == ARG(0) || (s6 == ARG(1) && ARG(0) == ARG(2))
               || (s6 == ARG(2) && ARG(0) == ARG(1));
    if (same) {
        ARG(0) = (uint32_t)S8(s0 + 376);
        if (ARG(0) == s5) {
            s5 = set_s(c, 5, (uint32_t)(int32_t)(int8_t)(s5 + 1));
            if (!((int32_t)s5 < 6)) s5 = set_s(c, 5, 0);
        }
    }
    ARG(0) = s1 + s2;
    *B(ARG(0) + 3) = (uint8_t)s3;
    *B(ARG(0) + 6) = (uint8_t)s4;
    *B(ARG(0) + 9) = (uint8_t)s5;
    *B(ARG(0) + 18) = 0;
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_s(c, 24, 2);
    frame_take_s(c, 28, 3);
    frame_take_s(c, 32, 4);
    frame_take_s(c, 36, 5);
    frame_take_s(c, 40, 6);
    frame_take_ra(c, 44);
    frame_free(c, 0x30);
}

/* (mode, state): the partner pair (0x092E47D0, 0x092E4C68) for the side by +53: the first CPU of the
 * +72 list (0x09517988) that 0x08830384 turns down picks its two characters from the 3-byte rows of
 * 0x08A0EEA8 (from row 10 with +191), shadowed (4 -> 0x12, 6 -> 0x14) for colour 0xFF of 0x095179B0, and
 * its colour; then the state's +100 from 0x0883021C (s0..s5 and ra kept at +20, 0x30 frame). */
SFA_FUNC(0882F630, pick_partner_pair) {
    frame_alloc(c, 0x30);
    frame_keep_s(c, 40, 5);
    ARG(2) = (uint32_t)S8(ARG(0) + 53);
    set_s(c, 5, 0x095179B0u);
    ARG(3) = 2;
    for (int k = 0; k < 5; k++) *W(frame_at(c, 20) + 4 * k) = get_s(c, k);
    frame_keep_ra(c, 44);
    set_s(c, 0, ARG(1));
    set_s(c, 2, ARG(2) == ARG(3) ? 0x092E4338u : 0x092E3EA0u);
    set_s(c, 1, S8(ARG(0) + 191) != 0 ? 0x1E : 0);
    set_s(c, 3, 0);
    if ((int32_t)S16(get_s(c, 0) + 72) >= 0) {
        set_s(c, 4, 0x09517988u);
        for (;;) {
            ARG(0) = *B(get_s(c, 3) + get_s(c, 4));
            ARG(1) = get_s(c, 2);
            call(c, f_08830384, 0x0882F6B4u);
            if (RESULT == 0) break;
            set_s(c, 3, get_s(c, 3) + (1));
            set_s(c, 1, get_s(c, 1) + (3));
            if ((int32_t)S16(get_s(c, 0) + 72) < (int32_t)get_s(c, 3)) break;
        }
    }
    ARG(0) = get_s(c, 1) + 0x08A0EEA8u;
    ARG(1) = (uint32_t)S8(ARG(0));
    ARG(0) = (uint32_t)S8(ARG(0) + 1);
    *B(frame_at(c, 16)) = (uint8_t)ARG(1);
    set_s(c, 1, *B(get_s(c, 3) + get_s(c, 5)));
    *B(frame_at(c, 17)) = (uint8_t)ARG(0);
    ARG(0) = 0xFF;
    if (get_s(c, 1) == ARG(0)) {
        for (ARG(0) = 0; (int32_t)ARG(0) < 2; ARG(0)++) {
            ARG(1) = frame_at(c, 0) + ARG(0);
            set_reg(c, R_T2, *B(ARG(1) + 16));
            if (get_reg(c, R_T2) == 4) *B(ARG(1) + 16) = 0x12;
            set_reg(c, R_T2, *B(ARG(1) + 16));
            if (get_reg(c, R_T2) == 6) *B(ARG(1) + 16) = 0x14;
        }
        ARG(1) = 1; ARG(2) = 4; ARG(3) = 0x12; set_reg(c, R_T0, 6); set_reg(c, R_T1, 0x14);
    }
    ARG(1) = 0x092E47D0u;
    ARG(2) = 0x092E4C68u;
    *B(ARG(1) + 338) = *B(frame_at(c, 16));
    *B(ARG(2) + 338) = *B(frame_at(c, 17));
    ARG(0) = (uint32_t)S8(ARG(1) + 338);
    *B(ARG(1) + 386) = (uint8_t)get_s(c, 1);
    *B(ARG(2) + 386) = (uint8_t)get_s(c, 1);
    call(c, f_0883021C, 0x0882F76Cu);
    *H(get_s(c, 0) + 100) = (uint16_t)RESULT;
    for (int k = 0; k < 6; k++) set_s(c, k, *W(frame_at(c, 20) + 4 * k));
    frame_take_ra(c, 44);
    frame_free(c, 0x30);
}

/* The partner's pick taken over after a round (s0 the mode, s1 the round, s2 the winner, s3 / s4 the
 * others, s6 1, s7 the -1 end, fp the human side): the 0x092E1228 +64 flag from the two partners'
 * +112 (with +337 bit 2), the round's +50 from s4's +338 for the human side, then by 0x088261A0's bit 1:
 * a loss marks +407 / +1172 and s2's +374 on, a win (with both +112 ended, +83) both +374 on and
 * s4's +1172; once +8 reaches the count the round is over (+5, +32 / +55 for the last but one), and with
 * +61 the streaks (+426) move, else the human side's next pick (0x08830334 / 0x08830348, +400 / +404
 * kept for a win) or 0x08825FF8 in mode 7; then s0..s7, fp and ra back from +32 and the 0x50 frame
 * gone. */
SFA_FUNC(08829FC0, round_over_tail) {
    ARG(0) = (uint32_t)S8(c->r[18] + 337) & 2;
    if (ARG(0) != 0) {
        ARG(1) = (uint32_t)S16(0x092E4C68u + 112);
        ARG(0) = (uint32_t)S16(0x092E47D0u + 112);
        if ((int32_t)ARG(1) < 0) ARG(3) = 0x092E0000u;
        if ((int32_t)ARG(1) < 0 && (int32_t)ARG(0) >= 0) {
            ARG(3) = 0x092E1228u;
            ARG(2) = 2;
            *B(0x092E1268u) = 2;
        }
        if ((int32_t)ARG(0) < 0) {
            int set = (int32_t)ARG(1) >= 0;
            ARG(0) = 0x092E0000u;
            if (set) { ARG(0) = 0x092E1228u; *B(0x092E1268u) = (uint8_t)c->r[30]; }
        }
    }
    ARG(1) = (uint32_t)S16(c->r[17] + 56);
    *B(c->r[17] + 83) = 0;
    ARG(0) = (uint32_t)S8(c->r[17] + 64);
    if (ARG(1) == c->r[30]) {
        ARG(0) &= 1;
        if (ARG(0) != 0) {
            ARG(0) = (uint32_t)S8(c->r[20] + 338);
            *B(c->r[17] + 50) = (uint8_t)ARG(0);
        }
    } else if (ARG(0) == c->r[30]) {
        ARG(0) = (uint32_t)S8(c->r[20] + 338);
        *B(c->r[17] + 50) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[17]; call(c, f_088261A0, 0x0882A188u);
    ARG(0) = RESULT;
    ARG(1) = ARG(0) & 1;
    if (ARG(1) == 0) {
        *B(c->r[19] + 407) = (uint8_t)c->r[22];
        *B(c->r[20] + 407) = (uint8_t)c->r[22];
        *B(c->r[20] + 1172) = (uint8_t)c->r[22];
        ARG(2) = (uint32_t)S16(c->r[18] + 112);
        if (ARG(2) == c->r[23]) *B(c->r[17] + 83) = (uint8_t)c->r[22];
        ARG(2) = (uint32_t)S8(c->r[18] + 374) + 1;
        *B(c->r[18] + 374) = (uint8_t)ARG(2);
        c->r[21] = (uint32_t)S8(c->r[18] + 374);
    } else {
        ARG(2) = (uint32_t)S16(c->r[18] + 112);
        if (ARG(2) == c->r[23]) {
            ARG(2) = (uint32_t)S16(c->r[20] + 112);
            if (ARG(2) == c->r[23]) *B(c->r[17] + 83) = (uint8_t)c->r[22];
        }
        ARG(2) = (uint32_t)S8(c->r[18] + 374) + 1;
        *B(c->r[18] + 374) = (uint8_t)ARG(2);
        ARG(2) = (uint32_t)S8(c->r[20] + 374);
        *B(c->r[20] + 1172) = (uint8_t)c->r[21];
        ARG(2) += 1;
        *B(c->r[20] + 374) = (uint8_t)ARG(2);
        c->r[21] = (uint32_t)S8(c->r[18] + 374);
    }
    ARG(2) = (uint32_t)S8(c->r[17] + 8);
    if (ARG(2) == c->r[21]) {
        *B(c->r[17] + 5) = (uint8_t)c->r[22];
        *B(c->r[17] + 32) = 0;
        ARG(3) = ARG(2) - 1;
        c->r[8] = (uint32_t)S16(c->r[17] + 2);
        ARG(2) = (uint32_t)S8(c->r[17] + 61);
        if (ARG(3) == c->r[8]) {
            ARG(3) = (uint32_t)S8(c->r[17] + 55);
            *B(c->r[17] + 32) = (uint8_t)c->r[22];
            ARG(3) += 1;
            *B(c->r[17] + 55) = (uint8_t)ARG(3);
        }
        int streaks = ARG(2) != 0;
        ARG(2) = ARG(1);
        if (streaks) {
            if (ARG(1) == 0) {
                streak_on(c, c->r[18]);
                *H(c->r[19] + 426) = 0;
                *H(c->r[20] + 426) = 0;
            } else {
                streak_on(c, c->r[18]);
                streak_on(c, c->r[20]);
                *H(c->r[19] + 426) = 0;
            }
        } else {
            int won = ARG(2) != 0;
            ARG(1) = (uint32_t)S16(c->r[17] + 56);
            if (won ? ARG(1) == c->r[30] : ARG(1) != c->r[30]) {
                ARG(1) = (uint32_t)S8(c->r[16] + 114);
                ARG(2) = 7;
                int mode7 = ARG(1) == ARG(2);
                ARG(0) &= 2;
                if (mode7) {
                    int skip = ARG(0) != 0;
                    ARG(0) = c->r[16];
                    if (!skip) {
                        ARG(1) = c->r[17]; ARG(2) = c->r[18]; ARG(3) = c->r[19]; c->r[8] = c->r[20];
                        call(c, f_08825FF8, won ? 0x0882A3E0u : 0x0882A350u);
                    }
                } else if (ARG(0) == 0) {
                    ARG(0) = (uint32_t)S8(c->r[19] + 338);
                    call(c, f_08830334, won ? 0x0882A380u : 0x0882A300u);
                    ARG(0) = c->r[18]; ARG(1) = RESULT;
                    call(c, f_08830348, won ? 0x0882A38Cu : 0x0882A30Cu);
                    if (won) {
                        ARG(0) = *W(c->r[18] + 400);
                        *W(c->r[20] + 400) = ARG(0);
                        ARG(0) = (uint32_t)S16(c->r[18] + 404);
                        *H(c->r[20] + 404) = (uint16_t)ARG(0);
                    }
                    ARG(0) = (uint32_t)S8(c->r[17] + 85);
                    if (ARG(0) == 0) {
                        ARG(0) = (uint32_t)S16(c->r[17] + 20);
                        ARG(1) = (uint32_t)S16(c->r[17] + 72);
                        if (ARG(0) == ARG(1)) {
                            *B(c->r[17] + 70) = (uint8_t)c->r[22];
                            *B(c->r[16] + 72) = (uint8_t)c->r[22];
                        }
                    }
                }
            }
        }
    }
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[30] = *W(c->r[29] + 64);
    c->r[31] = *W(c->r[29] + 68);
    c->r[29] += 0x50;
}

/* (mode, team): the team's +33 voice (0x0882134C, 0x1C3 + it), then each member (+72 the last) its
 * character and colour: a -1 character in the 0x08A0F2FA row (from 10 with +191) rolls a colour
 * (0..2 - 1) and a free character (0..0x29 by 0x0882F024, shadowed 4 -> 0x12 / 6 -> 0x14 for colour
 * 0xFF), else both from the rows (0x08A0F2FA, 0x08A0F30E); a member after a 0x29 one also sets +192 of
 * 0x08E75910 (s0..s7, fp and ra kept at +36, 0x50 frame). */
SFA_FUNC(0882F354, team_pick_members) {
    frame_alloc(c, 0x50);
    frame_keep_s(c, 36, 0);
    set_s(c, 0, ARG(1));
    ARG(1) = (uint32_t)S8(get_s(c, 0) + 33);
    frame_keep_s(c, 40, 1);
    set_s(c, 1, ARG(0));
    ARG(0) = ARG(1) + 0x1C3;
    for (int k = 2; k < 8; k++) *W(frame_at(c, 36) + 4 * k) = get_s(c, k);
    *W(frame_at(c, 68)) = get_reg(c, R_S8);
    frame_keep_ra(c, 72);
    ARG(0) &= 0xFFFF;
    call(c, f_0882134C, 0x0882F398u);
    ARG(0) = (uint32_t)S8(get_s(c, 1) + 191);
    set_s(c, 7, ARG(0) != 0 ? 0xA : 0);
    ARG(2) = get_s(c, 0);
    *W(frame_at(c, 32)) = ARG(2);
    ARG(0) = (int32_t)S16(ARG(2) + 72) < 0;
    set_s(c, 6, 0);
    if (ARG(0) == 0) {
        ARG(0) = 0x08A0F2FAu;
        ARG(1) = 0x095179B0u;
        *W(frame_at(c, 28)) = ARG(0);
        *W(frame_at(c, 24)) = ARG(1);
        ARG(0) = 0x09517988u;
        ARG(1) = 0x08A0F30Eu;
        *W(frame_at(c, 20)) = ARG(0);
        set_s(c, 5, 0x2A);
        *W(frame_at(c, 16)) = ARG(1);
        set_s(c, 4, 0x08A0F322u);
        set_reg(c, R_S8, 0x08E75910u);
        set_s(c, 1, 0x08B00000u);
        do {
            ARG(0) = *W(frame_at(c, 28));
            frame_take_s(c, 24, 2);
            ARG(0) = get_s(c, 7) + ARG(0);
            frame_take_s(c, 20, 3);
            ARG(0) = (uint32_t)S8(ARG(0));
            set_s(c, 2, get_s(c, 6) + get_s(c, 2));
            ARG(1) = 0xFFFFFFFFu;
            set_s(c, 3, get_s(c, 6) + get_s(c, 3));
            if (ARG(0) == ARG(1)) {
                call(c, f_08821368, 0x0882F434u);
                ARG(0) = 3;
                DIV(c, RESULT, ARG(0));
                set_s(c, 0, get_s(c, 6) & 0xFF);
                ARG(0) = c->hi - 1;
                *B(get_s(c, 2)) = (uint8_t)ARG(0);
                do {
                    call(c, f_08821368, 0x0882F454u);
                    DIV(c, RESULT, get_s(c, 5));
                    ARG(1) = get_s(c, 0);
                    ARG(2) = get_s(c, 4);
                    ARG(0) = c->hi;
                    *B(get_s(c, 1) + 7996) = (uint8_t)ARG(0);
                    ARG(0) = (uint32_t)S8(get_s(c, 1) + 7996) & 0xFF;
                    call(c, f_0882F024, 0x0882F474u);
                } while (RESULT == 0);
                ARG(0) = (uint32_t)S8(get_s(c, 1) + 7996);
                ARG(1) = *B(get_s(c, 2));
                *B(get_s(c, 3)) = (uint8_t)ARG(0);
                ARG(0) = 0xFF;
                if (ARG(1) == ARG(0)) {
                    ARG(0) = *B(get_s(c, 3));
                    ARG(1) = 4;
                    if (ARG(0) == ARG(1)) {
                        *B(get_s(c, 3)) = 0x12;
                        ARG(0) = *B(get_s(c, 3));
                    }
                    ARG(1) = 6;
                    int six = ARG(0) == ARG(1);
                    ARG(0) = 0x14;
                    if (six) *B(get_s(c, 3)) = 0x14;
                }
            } else {
                ARG(1) = *W(frame_at(c, 16));
                *B(get_s(c, 3)) = (uint8_t)ARG(0);
                ARG(0) = (uint32_t)S8(get_s(c, 7) + ARG(1));
                *B(get_s(c, 2)) = (uint8_t)ARG(0);
            }
            if ((int32_t)get_s(c, 6) > 0) {
                ARG(0) = *B(get_s(c, 3) - 1);
                ARG(1) = 0x29;
                if (ARG(0) == ARG(1)) {
                    ARG(0) = *B(get_s(c, 3));
                    *B(get_reg(c, R_S8) + 192) = (uint8_t)ARG(0);
                }
            }
            ARG(0) = *W(frame_at(c, 32));
            set_s(c, 6, get_s(c, 6) + (1));
            ARG(0) = (int32_t)S16(ARG(0) + 72) < (int32_t)get_s(c, 6);
            set_s(c, 7, get_s(c, 7) + (1));
        } while (ARG(0) == 0);
    }
    frame_take_s(c, 36, 0);
    for (int k = 1; k < 8; k++) set_s(c, k, *W(frame_at(c, 36) + 4 * k));
    set_reg(c, R_S8, *W(frame_at(c, 68)));
    frame_take_ra(c, 72);
    frame_free(c, 0x50);
}

/* (mode, slot): the team of the slot (+20 by the team size at 0x08A0F33B): from a team's start, the
 * picks at 0x08B01F45 (one per member, the table 0x08A0F32E for slots under 51, else 0x08A0F336, at
 * 0x08B01F40): each member's colour from the 10-byte rows of 0x08A0ED68 (by +34) and a free character
 * (0..0x29 by 0x0882F024, shadowed 4 -> 0x12 / 6 -> 0x14 for colour 0xFF); then the side's (by +53)
 * +338 / +386 from the slot's member and 0x0883021C into +100 (s0..s7, fp and ra kept at +36, 0x50
 * frame). */
SFA_FUNC(0882F794, team_member_pick) {
    frame_alloc(c, 0x50);
    ARG(2) = (uint32_t)S8(ARG(0) + 53);
    frame_keep_s(c, 48, 3);
    set_s(c, 3, (uint32_t)S16(ARG(1) + 20));
    ARG(0) = 0x095179B0u;
    set_reg(c, R_T0, 0x09517988u);
    *W(frame_at(c, 16)) = ARG(0);
    *W(frame_at(c, 28)) = get_reg(c, R_T0);
    ARG(0) = *B(0x08A0F33Bu);
    ARG(3) = 2;
    frame_keep_s(c, 36, 0);
    frame_keep_s(c, 40, 1);
    frame_keep_s(c, 44, 2);
    for (int k = 4; k < 8; k++) *W(frame_at(c, 36) + 4 * k) = get_s(c, k);
    *W(frame_at(c, 68)) = get_reg(c, R_S8);
    frame_keep_ra(c, 72);
    *W(frame_at(c, 24)) = ARG(1);
    ARG(1) = ARG(2) == ARG(3) ? 0x092E3EA0u : 0x092E4338u;
    *W(frame_at(c, 32)) = ARG(1);
    DIV(c, get_s(c, 3), ARG(0));
    ARG(1) = c->hi;
    int start = ARG(1) == 0;
    ARG(1) = (int32_t)get_s(c, 3) < 51;
    if (start) {
        set_s(c, 3, 0x08B00000u);
        set_s(c, 2, 0x08B00000u);
        *W(0x08B01F40u) = ARG(1) != 0 ? 0x08A0F32Eu : 0x08A0F336u;
        ARG(1) = ARG(1) != 0 ? 0x08A0F32Eu : 0x08A0F336u;
        *B(get_s(c, 2) + 8005) = 0;
        ARG(1) = *B(get_s(c, 2) + 8005);
        ARG(2) = (int32_t)ARG(1) < (int32_t)ARG(0);
        if (ARG(2) != 0) {
            ARG(0) = 0x08A0ED68u;
            set_s(c, 1, 0x2A);
            set_reg(c, R_S8, 0xFF);
            set_s(c, 7, 4);
            *W(frame_at(c, 20)) = ARG(0);
            set_s(c, 6, 0x12);
            set_s(c, 5, 6);
            set_s(c, 4, 0x14);
            set_s(c, 0, 0x08B00000u);
            ARG(0) = *W(frame_at(c, 24));
            do {
                ARG(0) = (uint32_t)S8(ARG(0) + 34) & 0xF;
                ARG(0) = (ARG(0) * 10) & 0xFF;
                ARG(2) = *W(frame_at(c, 20));
                ARG(3) = *W(frame_at(c, 16));
                ARG(0) = *B(ARG(0) + ARG(1) + ARG(2));
                ARG(1) += ARG(3);
                *B(ARG(1)) = (uint8_t)ARG(0);
                do {
                    call(c, f_08821368, 0x0882F8C4u);
                    DIV(c, RESULT, get_s(c, 1));
                    ARG(1) = *B(get_s(c, 2) + 8005);
                    ARG(2) = *W(get_s(c, 3) + 8000);
                    ARG(0) = c->hi;
                    *B(get_s(c, 0) + 8004) = (uint8_t)ARG(0);
                    ARG(0) = *B(get_s(c, 0) + 8004);
                    call(c, f_0882F024, 0x0882F8E0u);
                } while (RESULT == 0);
                ARG(1) = *B(get_s(c, 2) + 8005);
                ARG(2) = *W(frame_at(c, 28)) + ARG(1);
                ARG(0) = *B(get_s(c, 0) + 8004);
                ARG(3) = *W(frame_at(c, 16)) + ARG(1);
                *B(ARG(2)) = (uint8_t)ARG(0);
                ARG(3) = *B(ARG(3));
                ARG(0) = *B(0x08A0F33Bu);
                if (ARG(3) == get_reg(c, R_S8)) {
                    ARG(3) = *B(ARG(2));
                    if (ARG(3) == get_s(c, 7)) {
                        *B(ARG(2)) = (uint8_t)get_s(c, 6);
                        ARG(3) = *B(ARG(2));
                    }
                    if (ARG(3) == get_s(c, 5)) *B(ARG(2)) = (uint8_t)get_s(c, 4);
                }
                ARG(1) += 1;
                *B(get_s(c, 2) + 8005) = (uint8_t)ARG(1);
                ARG(1) = *B(get_s(c, 2) + 8005);
                ARG(2) = (int32_t)ARG(1) < (int32_t)ARG(0);
                if (ARG(2) != 0) ARG(0) = *W(frame_at(c, 24));
            } while (ARG(2) != 0);
        }
    }
    frame_take_s(c, 24, 0);
    ARG(1) = (uint32_t)S16(get_s(c, 0) + 20);
    DIV(c, ARG(1), ARG(0));
    ARG(0) = *W(frame_at(c, 28));
    ARG(1) = *W(frame_at(c, 32));
    ARG(3) = *W(frame_at(c, 16));
    set_reg(c, R_T0, c->hi);
    ARG(0) = *B(get_reg(c, R_T0) + ARG(0));
    *B(ARG(1) + 338) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S16(get_s(c, 0) + 20);
    ARG(2) = *B(0x08A0F33Bu);
    DIV(c, ARG(0), ARG(2));
    ARG(0) = (uint32_t)S8(ARG(1) + 338);
    ARG(2) = *B(c->hi + ARG(3));
    *B(ARG(1) + 386) = (uint8_t)ARG(2);
    call(c, f_0883021C, 0x0882F99Cu);
    *H(get_s(c, 0) + 100) = (uint16_t)RESULT;
    for (int k = 0; k < 8; k++) set_s(c, k, *W(frame_at(c, 36) + 4 * k));
    set_reg(c, R_S8, *W(frame_at(c, 68)));
    frame_take_ra(c, 72);
    frame_free(c, 0x50);
}

/* (by_mode): the select screen's pieces: the team slots by +775 of the four fighters at 0x08A17F88 (s2
 * for kind 0, r8 kind 1, r10 kind 2, those with +373 skipped), the cursor kind at 0x0950FF45 from +89
 * of 0x08E75910 (bits 1 / 2 / 4 -> 0 / 1 / 2) or, by mode, kept (mode 0xD); in mode 0xD the three 0x03 /
 * 0x04 pieces first; then three 3/3 + 1/2 rows and four 3/2 + 3/3 + 1/0 + 1/1 columns (+100 the index,
 * +102, +78 / +76 the slot); r2 1, or 0 when a piece is missing (s0..s2 and ra kept at +16). */
SFA_FUNC(08835BA0, select_screen_pieces) {
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    uint32_t v1 = get_reg(c, R_V1), t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1), t2 = get_reg(c, R_T2), t3 = get_reg(c, R_T3);
    frame_alloc(c, 0x20);
    ARG(2) = (uint32_t)(int32_t)(int8_t)ARG(0);
    ARG(0) = 0x08E75910u;
    ARG(3) = 0x08A17F88u;
    frame_keep_s(c, 20, 1);
    t3 = set_reg(c, R_T3, 0);
    s1 = set_s(c, 1, 1);
    t1 = set_reg(c, R_T1, 2);
    ARG(1) = 0xD;
    frame_keep_s(c, 16, 0);
    frame_keep_s(c, 24, 2);
    frame_keep_ra(c, 28);
    do {
        RETURN(*W(ARG(3)));
        v1 = get_reg(c, R_V1); t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
        v1 = set_reg(c, R_V1, (uint32_t)S8(RESULT + 373));
        if ((int32_t)v1 <= 0) {
            RETURN((uint32_t)S8(RESULT + 775));
            uint32_t slot = (uint32_t)(int32_t)(int8_t)t3;
            if (RESULT == 0) s2 = set_s(c, 2, slot);
            if (RESULT == s1) t0 = set_reg(c, R_T0, slot);
            if (RESULT == t1) t2 = set_reg(c, R_T2, slot);
        }
        t3 = set_reg(c, R_T3, t3 + 1);
        RETURN((int32_t)t3 < 4);
        ARG(3) += 4;
    } while (RESULT != 0);
    if (ARG(2) == 0) {
        ARG(2) = (uint32_t)S8(ARG(0) + 89);
        ARG(3) = ARG(2) & 1;
        if (ARG(3) != 0) {
            ARG(3) = ARG(2) & 2;
            ARG(2) = 0x0950FF40u;
            *B(ARG(2) + 5) = 0;
        } else if ((ARG(2) & 2) != 0) {
            ARG(3) = 0x0950FF40u;
            ARG(2) = 1;
            s2 = set_s(c, 2, t0);
            *B(ARG(3) + 5) = 1;
        } else {
            ARG(2) &= 4;
            ARG(3) = 0x09510000u;
            if (ARG(2) != 0) {
                ARG(2) = 2;
                ARG(3) = 0x0950FF40u;
                s2 = set_s(c, 2, t2);
                *B(ARG(3) + 5) = 2;
            }
        }
    } else {
        ARG(2) = (uint32_t)S8(ARG(0) + 114);
        int keep = ARG(2) == ARG(1);
        ARG(2) = 0x09510000u;
        if (keep) {
            ARG(2) = *B(0x0950FF45u);
            if (ARG(2) == s1) s2 = set_s(c, 2, t0);
            else if (ARG(2) == t1) s2 = set_s(c, 2, t2);
        }
    }
    ARG(0) = (uint32_t)S8(ARG(0) + 114);
    int ok = 1;
    s0 = set_s(c, 0, 0);
    if (ARG(0) == ARG(1)) {
        ARG(0) = 1; ARG(1) = 3;
        call(c, f_08822EE4, 0x08835CE8u);
        v1 = get_reg(c, R_V1); t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
        ARG(0) = 1;
        if (RESULT == 0) { ok = 0; goto out; }
        ARG(1) = 4;
        call(c, f_08822EE4, 0x08835CF8u);
        v1 = get_reg(c, R_V1); t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
        ARG(0) = RESULT;
        if (ARG(0) == 0) { ok = 0; goto out; }
        *B(ARG(0) + 76) = 0;
        ARG(0) = 1; ARG(1) = 4;
        call(c, f_08822EE4, 0x08835D14u);
        v1 = get_reg(c, R_V1); t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
        ARG(0) = RESULT;
        if (ARG(0) == 0) { ok = 0; goto out; }
        *B(ARG(0) + 76) = (uint8_t)s1;
        s0 = set_s(c, 0, 0);
    }
    do {
        ARG(0) = 3; ARG(1) = 3;
        call(c, f_08823338, 0x08835D34u);
        v1 = get_reg(c, R_V1); t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
        ARG(0) = RESULT;
        if (ARG(0) == 0) { ok = 0; goto out; }
        *H(ARG(0) + 100) = (uint16_t)s0;
        *H(ARG(0) + 102) = (uint16_t)s1;
        ARG(0) = 1; ARG(1) = 2;
        call(c, f_08822EE4, 0x08835D54u);
        v1 = get_reg(c, R_V1); t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
        ARG(0) = RESULT;
        if (ARG(0) == 0) { ok = 0; goto out; }
        *B(ARG(0) + 78) = (uint8_t)s0;
        s0 = set_s(c, 0, s0 + (1));
        ARG(0) = (int32_t)s0 < 3;
    } while (ARG(0) != 0);
    s0 = set_s(c, 0, 0);
    do {
        ARG(0) = 3; ARG(1) = 2;
        call(c, f_08823338, 0x08835D84u);
        v1 = get_reg(c, R_V1); t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
        ARG(0) = RESULT;
        if (ARG(0) == 0) { ok = 0; goto out; }
        *H(ARG(0) + 100) = (uint16_t)s0;
        ARG(0) = 3; ARG(1) = 3;
        call(c, f_08823338, 0x08835DA0u);
        v1 = get_reg(c, R_V1); t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
        ARG(0) = RESULT;
        if (ARG(0) == 0) { ok = 0; goto out; }
        *H(ARG(0) + 100) = (uint16_t)s0;
        *H(ARG(0) + 102) = 0;
        ARG(0) = 1; ARG(1) = 0;
        call(c, f_08822EE4, 0x08835DC0u);
        v1 = get_reg(c, R_V1); t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
        ARG(0) = RESULT;
        if (ARG(0) == 0) { ok = 0; goto out; }
        *B(ARG(0) + 78) = (uint8_t)s0;
        *B(ARG(0) + 76) = (uint8_t)s2;
        ARG(0) = 1; ARG(1) = 1;
        call(c, f_08822EE4, 0x08835DE0u);
        v1 = get_reg(c, R_V1); t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
        ARG(0) = RESULT;
        if (ARG(0) == 0) { ok = 0; goto out; }
        *B(ARG(0) + 78) = (uint8_t)s0;
        s0 = set_s(c, 0, s0 + (1));
        *B(ARG(0) + 76) = (uint8_t)s2;
        ARG(0) = (int32_t)s0 < 4;
    } while (ARG(0) != 0);
    ARG(0) = 3;
out:
    RETURN(ok ? s1 : 0);
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_s(c, 24, 2);
    frame_take_ra(c, 28);
    frame_free(c, 0x20);
}

/* (menu): the pad (0x08E75BA0, or +0x2C for side 2 by +53) copied to the frame; by +10: 0 the choice
 * (confirm: sound 0x39 and for +16 4 the 0x09524AE8 prompt (+2 2, +1 1, +10 2), else +8 / +6 on;
 * cancel: sound 0x2F, +10 on and the three pieces at 0x08B01F84.. +128 2), 1 waits for +93 then
 * 0x0882E0D0, 2 the prompt (confirm: sound 0x39 and the 0x09524AE8 answer (+1 set: +2 5, +1 4, +16
 * of 0x08E75910 4) or +8 4; cancel: sound 0x2F and the same 5 / 4 / 4) (s0, s1 and ra kept at +60). */
SFA_FUNC(0883BF38, select_prompt_step) {
    frame_alloc(c, 0x50);
    frame_keep_s(c, 64, 1);
    gaddr s1 = set_s(c, 1, 0x08E75910u);
    frame_keep_s(c, 60, 0);
    gaddr s0 = set_s(c, 0, ARG(0));
    ARG(0) = (uint32_t)S8(s1 + 53);
    ARG(1) = 0x08E75BA0u;
    ARG(2) = ARG(0) & 1;
    frame_keep_ra(c, 68);
    ARG(0) = *H(s0 + 10);
    if (ARG(2) == 0) ARG(1) += 0x2C;
    for (int k = 0; k < 11; k++) *W(frame_at(c, 16) + 4 * k) = *W(ARG(1) + 4 * (uint32_t)k);
    if (ARG(0) == 0) {
        int ch = pad_choice(c);
        if (ch == 1) {
            ARG(0) = 0; ARG(1) = 0x39; ARG(2) = 0xC0;
            call(c, f_0887C4CC, 0x0883C010u);
            ARG(0) = (uint32_t)S16(s0 + 16);
            ARG(1) = 4;
            if (ARG(0) == ARG(1)) {
                ARG(0) = 2;
                *H(s0 + 10) = 2;
                ARG(1) = 0x09524AE8u;
                ARG(2) = 1;
                *B(ARG(1) + 2) = 2;
                *B(ARG(1) + 1) = 1;
            } else {
                ARG(1) = *H(s0 + 6);
                *H(s0 + 8) = (uint16_t)ARG(0);
                ARG(0) = ARG(1) + 1;
                *H(s0 + 6) = (uint16_t)ARG(0);
                *H(s0 + 10) = 0;
            }
        } else {
            s1 = set_s(c, 1, 0x08B00000u);
            if (ch == 2) {
                ARG(0) = 0; ARG(1) = 0x2F; ARG(2) = 0xC0;
                call(c, f_0887C4CC, 0x0883C078u);
                ARG(0) = *H(s0 + 10) + 1;
                ARG(1) = 2;
                *H(s0 + 10) = (uint16_t)ARG(0);
                ARG(2) = 0x08B00000u;
                for (int k = 0; k < 3; k++) {
                    ARG(0) = *W(0x08B01F84u + 4 * (uint32_t)k);
                    *B(ARG(0) + 128) = 2;
                }
            }
        }
    } else if (ARG(0) == 1) {
        ARG(1) = 2;
        ARG(0) = (uint32_t)S8(s0 + 93);
        if (ARG(0) == 0) {
            *H(s0 + 8) = 0;
            *H(s0 + 10) = 0;
            call(c, f_0882E0D0, 0x0883C0D0u);
        }
    } else if (ARG(0) == 2) {
        int ch = pad_choice(c);
        int answer = 0;
        if (ch == 1) {
            ARG(0) = 0; ARG(1) = 0x39; ARG(2) = 0xC0;
            call(c, f_0887C4CC, 0x0883C120u);
            ARG(1) = *B(0x09524AE8u + 1);
            ARG(0) = 4;
            if (ARG(1) != 0) {
                answer = 1;
            } else {
                ARG(1) = *H(s0 + 6);
                *H(s0 + 8) = (uint16_t)ARG(0);
                ARG(0) = ARG(1) + 1;
                *H(s0 + 6) = (uint16_t)ARG(0);
                *H(s0 + 10) = 0;
            }
        } else if (ch == 2) {
            ARG(0) = 0; ARG(1) = 0x2F; ARG(2) = 0xC0;
            call(c, f_0887C4CC, 0x0883C170u);
            ARG(0) = 4;
            answer = 1;
        }
        if (answer) {
            ARG(2) = 0x09524AE8u;
            *H(s0 + 10) = 0;
            ARG(1) = 5;
            *B(ARG(2) + 2) = 5;
            ARG(1) = 4;
            *B(ARG(2) + 1) = (uint8_t)ARG(0);
            *H(s1 + 16) = 4;
        }
    }
    frame_take_s(c, 60, 0);
    frame_take_s(c, 64, 1);
    frame_take_ra(c, 68);
    frame_free(c, 0x50);
}

/* (menu): without +118 of 0x08E75910 the menu just steps on; otherwise the two-way choice +25 (left /
 * right 2 / 1 clamped 0..1, sound 0x38), cancel 0x100 (sound 0x2F, +2 back), or confirm 0x8080 (sound
 * 0x39: +124 the choice and +22 of 0x092E1228 from the bytes 0, 6, 8, 0 by +118 + the choice, then on)
 * (s0, s1 and ra kept at +20). */
SFA_FUNC(0883CBBC, two_way_choice_step) {
    frame_alloc(c, 0x20);
    frame_keep_s(c, 20, 0);
    gaddr s0 = set_s(c, 0, ARG(0));
    *B(frame_at(c, 16)) = 0;
    *B(frame_at(c, 17)) = 6;
    frame_keep_s(c, 24, 1);
    *B(frame_at(c, 18)) = 8;
    gaddr s1 = set_s(c, 1, 0x08E75910u);
    *B(frame_at(c, 19)) = 0;
    frame_keep_ra(c, 28);
    ARG(0) = side_pad_keys();
    ARG(1) = (uint32_t)S8(s1 + 118);
    uint32_t keys = ARG(0);
    if (ARG(1) == 0) {
        menu_step_on(c);
    } else if (keys & 2) {
        ARG(0) = 0; ARG(1) = 0x38; ARG(2) = 0xC0;
        call(c, f_0887C4CC, 0x0883CC60u);
        ARG(0) = (uint32_t)S8(s0 + 25) - 1;
        *B(s0 + 25) = (uint8_t)ARG(0);
        if ((int8_t)ARG(0) < 0) *B(s0 + 25) = 0;
    } else if (keys & 1) {
        ARG(0) = 0; ARG(1) = 0x38; ARG(2) = 0xC0;
        call(c, f_0887C4CC, 0x0883CC9Cu);
        ARG(0) = (uint32_t)S8(s0 + 25) + 1;
        *B(s0 + 25) = (uint8_t)ARG(0);
        int over = !((int8_t)ARG(0) < 2);
        ARG(0) = 1;
        if (over) *B(s0 + 25) = 1;
    } else if (keys & 0x100) {
        ARG(0) = 0; ARG(1) = 0x2F; ARG(2) = 0xC0;
        call(c, f_0887C4CC, 0x0883CCDCu);
        ARG(0) = *H(s0 + 2) - 1;
        *H(s0 + 2) = (uint16_t)ARG(0);
    } else if (keys & 0x8080) {
        ARG(0) = 0; ARG(1) = 0x39; ARG(2) = 0xC0;
        call(c, f_0887C4CC, 0x0883CD00u);
        ARG(0) = (uint32_t)S8(s0 + 25);
        ARG(1) = (uint32_t)S8(s1 + 118);
        *B(s1 + 124) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(s0 + 25);
        ARG(2) = 0x092E0000u;
        ARG(0) = *B(ARG(1) + ARG(0) + frame_at(c, 15));
        ARG(1) = 0x092E1228u;
        *B(ARG(1) + 22) = (uint8_t)ARG(0);
        menu_step_on(c);
    } else {
        ARG(0) = 0;
    }
    frame_take_s(c, 20, 0);
    frame_take_s(c, 24, 1);
    frame_take_ra(c, 28);
    frame_free(c, 0x20);
}

/* (): the record screen's pieces: 0x7E kinds 0..0xA, 0xB with +118 of 0x08E75910, 0xC, 0xE, 0xF and,
 * for +29 1 of 0x0951CE28, 0x10 / 0x11; the 0x13 frames (kind 0, and without +29 kind 1 at +98 0, 1 (with
 * +118) and 2), six kind-2 rows each with a 0x0D line (+98 / +82 the row) and three kind-4 pieces. */
SFA_FUNC(0883CF0C, record_screen_pieces) {
    frame_alloc(c, 0x20);
    frame_keep_s(c, 16, 0);
    frame_keep_s(c, 20, 1);
    frame_keep_ra(c, 24);
    for (uint32_t k = 0; k <= 0xA; k++) {
        ARG(0) = 0x7E; ARG(1) = k;
        call(c, f_08822EAC, 0x0883CF28u + 12 * k);
    }
    gaddr s1 = set_s(c, 1, 0x08E75910u);
    ARG(0) = (uint32_t)S8(s1 + 118);
    gaddr s0 = set_s(c, 0, 0x0951CE28u);
    if (ARG(0) != 0) { ARG(0) = 0x7E; ARG(1) = 0xB; call(c, f_08822EAC, 0x0883CFD0u); }
    ARG(0) = 0x7E; ARG(1) = 0xC; call(c, f_08822EAC, 0x0883CFDCu);
    ARG(0) = 0x7E; ARG(1) = 0xE; call(c, f_08822EAC, 0x0883CFE8u);
    ARG(0) = 0x7E; ARG(1) = 0xF; call(c, f_08822EAC, 0x0883D004u);
    ARG(0) = (uint32_t)S8(s0 + 29);
    ARG(1) = 1;
    if (ARG(0) == ARG(1)) {
        ARG(0) = 0x7E; ARG(1) = 0x10; call(c, f_08822EAC, 0x0883D010u);
        ARG(0) = 0x7E; ARG(1) = 0x11; call(c, f_08822EAC, 0x0883D08Cu);
    }
    ARG(0) = 0x13; ARG(1) = 0;
    call(c, f_08823338, 0x0883D0B0u);
    ARG(0) = (uint32_t)S8(s0 + 29);
    s0 = set_s(c, 0, 0);
    if (ARG(0) == 0) {
        ARG(0) = 0x13; ARG(1) = 1;
        f_08823338(c);
        *H(RESULT + 98) = 0;
        ARG(0) = (uint32_t)S8(s1 + 118);
        if (ARG(0) != 0) {
            ARG(0) = 0x13; ARG(1) = 1;
            f_08823338(c);
            ARG(0) = 1;
            *H(RESULT + 98) = 1;
        }
        ARG(0) = 0x13; ARG(1) = 1;
        f_08823338(c);
        ARG(0) = 2;
        *H(RESULT + 98) = 2;
        s0 = set_s(c, 0, 0);
    }
    do {
        ARG(0) = 0x13; ARG(1) = 2;
        f_08823338(c);
        *H(RESULT + 98) = (uint16_t)s0;
        ARG(0) = 0x7E; ARG(1) = 0xD;
        f_08822EAC(c);
        *H(RESULT + 82) = (uint16_t)s0;
        s0 = set_s(c, 0, s0 + (1));
        ARG(0) = (int32_t)s0 < 6;
    } while (ARG(0) != 0);
    s0 = set_s(c, 0, 0);
    do {
        ARG(0) = 0x13; ARG(1) = 4;
        f_08823338(c);
        *H(RESULT + 98) = (uint16_t)s0;
        s0 = set_s(c, 0, s0 + (1));
        ARG(0) = (int32_t)s0 < 3;
    } while (ARG(0) != 0);
    ARG(0) = 0x13;
    tail_s0_s1(c);
}

/* (grid menu, +26 the column, +27 the row, +28 the count): up / down (8 / 4) move the row within the
 * three-wide grid's rows (the last row only as far as the count reaches), left / right (2 / 1) the
 * column (kept within the grid and the count), each with sound 0x38 when it moved;
 * cancel (0x100) with +29 confirms, else backs out (sound 0x2F, +2 back one or two by +118 of
 * 0x08E75910); confirm (0x8080) moves +2 on (sound 0x39) (s0, s1 and ra kept at +16). */
SFA_FUNC(0883D0D8, grid_menu_step) {
    frame_alloc(c, 0x20);
    frame_keep_s(c, 20, 1);
    set_s(c, 1, 0x08E75910u);
    ARG(1) = (uint32_t)S8(get_s(c, 1) + 53);
    frame_keep_s(c, 16, 0);
    set_s(c, 0, ARG(0));
    ARG(0) = (uint32_t)S8(get_s(c, 0) + 26);
    ARG(2) = ARG(1) & 1;
    frame_keep_ra(c, 24);
    ARG(1) = (uint32_t)S8(get_s(c, 0) + 27);
    set_reg(c, R_T0, *W(0x08E75BA0u + (ARG(2) != 0 ? 12 : 56)) & 0xFFFF);
    ARG(2) = ARG(0);
    ARG(3) = ARG(1);
    int moved = 0;
    if (get_reg(c, R_T0) & 8) {
        set_reg(c, R_T1, get_reg(c, R_T0) & 8);
        ARG(0) = ARG(1) - 1;
        *B(get_s(c, 0) + 27) = (uint8_t)ARG(0);
        ARG(1) = (uint32_t)S8(get_s(c, 0) + 27);
        if ((int32_t)ARG(1) < 0) {
            *B(get_s(c, 0) + 27) = 0;
            ARG(1) = (uint32_t)S8(get_s(c, 0) + 27);
        }
        moved = ARG(3) != ARG(1) ? 1 : 0;
        ARG(0) = 0;
    } else if (get_reg(c, R_T0) & 4) {
        set_reg(c, R_T1, get_reg(c, R_T0) & 2);
        set_reg(c, R_T0, ARG(0));
        ARG(2) = (uint32_t)S8(get_s(c, 0) + 28);
        ARG(0) = 3;
        DIV(c, ARG(2), ARG(0));
        ARG(1) += 1;
        *B(get_s(c, 0) + 27) = (uint8_t)ARG(1);
        set_reg(c, R_T1, c->lo);
        set_reg(c, R_T0, (int32_t)get_reg(c, R_T0) < (int32_t)get_reg(c, R_T1));
        ARG(1) = (uint32_t)S8(get_s(c, 0) + 27);
        if (get_reg(c, R_T0) != 0) {
            ARG(0) = (int32_t)ARG(1) < 3;
            int over = ARG(0) == 0;
            ARG(0) = 2;
            if (over) *B(get_s(c, 0) + 27) = 2;
            ARG(0) = (uint32_t)S8(get_s(c, 0) + 27);
        } else {
            DIV(c, ARG(2), ARG(0));
            set_reg(c, R_T0, c->hi - 1);
            ARG(1) = (int32_t)get_reg(c, R_T0) < (int32_t)ARG(1);
            if (ARG(1) != 0) {
                DIV(c, ARG(2), ARG(0));
                ARG(0) = c->hi - 1;
                *B(get_s(c, 0) + 27) = (uint8_t)ARG(0);
            }
            ARG(0) = (uint32_t)S8(get_s(c, 0) + 27);
        }
        moved = ARG(3) != ARG(0) ? 2 : 0;
        ARG(0) = 0;
    } else if (get_reg(c, R_T0) & 2) {
        set_reg(c, R_T1, get_reg(c, R_T0) & 1);
        ARG(0) -= 1;
        *B(get_s(c, 0) + 26) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(get_s(c, 0) + 26);
        if ((int32_t)ARG(0) < 0) {
            *B(get_s(c, 0) + 26) = 0;
            ARG(0) = (uint32_t)S8(get_s(c, 0) + 26);
        }
        moved = ARG(2) != ARG(0) ? 3 : 0;
        ARG(0) = 0;
    } else if (get_reg(c, R_T0) & 1) {
        set_reg(c, R_T0, (uint32_t)S8(get_s(c, 0) + 28));
        set_reg(c, R_T1, 3);
        ARG(6) = get_reg(c, R_T0) - 1;
        DIV(c, get_reg(c, R_T2), get_reg(c, R_T1));
        ARG(0) += 1;
        *B(get_s(c, 0) + 26) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(get_s(c, 0) + 26);
        set_reg(c, R_T3, (int32_t)c->lo < (int32_t)ARG(0));
        int wrap = get_reg(c, R_T3) != 0;
        set_reg(c, R_T3, ARG(0) + ARG(0));
        if (wrap) {
            DIV(c, get_reg(c, R_T2), get_reg(c, R_T1));
            ARG(0) = c->lo;
            *B(get_s(c, 0) + 26) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)S8(get_s(c, 0) + 26);
            set_reg(c, R_T3, ARG(0) + ARG(0));
        }
        set_reg(c, R_T3, ARG(0) + get_reg(c, R_T3));
        ARG(1) = get_reg(c, R_T3) + ARG(1);
        ARG(1) = (int32_t)ARG(1) < (int32_t)get_reg(c, R_T0);
        if (ARG(1) == 0) {
            DIV(c, get_reg(c, R_T2), get_reg(c, R_T1));
            ARG(1) = c->hi;
            *B(get_s(c, 0) + 27) = (uint8_t)ARG(1);
        }
        if (ARG(2) != ARG(0)) {
            moved = 4;
        } else {
            ARG(0) = (uint32_t)S8(get_s(c, 0) + 27);
            moved = ARG(3) != ARG(0) ? 4 : 0;
        }
        ARG(0) = 0;
    } else if (get_reg(c, R_T0) & 0x100) {
        ARG(0) = (uint32_t)S8(get_s(c, 0) + 29);
        if (ARG(0) != 0) {
            ARG(0) = 0; ARG(1) = 0x39; ARG(2) = 0xC0;
            call(c, f_0887C4CC, 0x0883D324u);
            ARG(0) = *H(get_s(c, 0) + 2) + 1;
            *H(get_s(c, 0) + 2) = (uint16_t)ARG(0);
        } else {
            ARG(0) = 0; ARG(1) = 0x2F; ARG(2) = 0xC0;
            call(c, f_0887C4CC, 0x0883D2F4u);
            ARG(0) = (uint32_t)S8(get_s(c, 1) + 118);
            set_s(c, 1, *H(get_s(c, 0) + 2));
            ARG(0) = get_s(c, 1) + (ARG(0) != 0 ? 0xFFFFFFFFu : 0xFFFFFFFEu);
            *H(get_s(c, 0) + 2) = (uint16_t)ARG(0);
        }
    } else if (get_reg(c, R_T0) & 0x8080) {
        ARG(0) = 0; ARG(1) = 0x39; ARG(2) = 0xC0;
        call(c, f_0887C4CC, 0x0883D348u);
        ARG(0) = *H(get_s(c, 0) + 2) + 1;
        *H(get_s(c, 0) + 2) = (uint16_t)ARG(0);
    } else {
        ARG(0) = 0;
    }
    if (moved) {
        static const uint32_t ra[4] = { 0x0883D164u, 0x0883D1F4u, 0x0883D234u, 0x0883D2C8u };
        ARG(0) = 0; ARG(1) = 0x38; ARG(2) = 0xC0;
        call(c, f_0887C4CC, ra[moved - 1]);
    }
    tail_s0_s1(c);
}

SFA_FUNC(0883DB08, index_by_pad_repeat_1f90) {
    static const uint32_t ra[4] = { 0x0883DB9Cu, 0x0883DBD4u, 0x0883DC3Cu, 0x0883DC88u };
    index_by_pad_repeat(c, 0x08B01F90u, ra);
}

/* The same for the repeat timer at 0x08B01FA3. */
SFA_FUNC(0883E7F4, index_by_pad_repeat_1fa3) {
    static const uint32_t ra[4] = { 0x0883E888u, 0x0883E8C0u, 0x0883E928u, 0x0883E974u };
    index_by_pad_repeat(c, 0x08B01FA3u, ra);
}

/* (screen): +1 on, the 0x092E88A0 camera at (-0xA1, -0x3C), the 6 / 0x10 and 0x17 pieces (1, four 2s
 * with +102, 6) and the 0x8C one; then for each of the four sides its 0x354-byte record (by the 4-byte
 * row +5 of 0x08A12388) copied from 0x09517E38 into 0x09524AF0.. and, with a 0x8C kind-1 frame at (0x20,
 * 0x90 - 32 per side) (+88 0x08B01F90), its kind-2 name (+0xF0, +8, +32 the record's +1), a 0x17 cursor
 * (+124, +6 / +10 / +94), a 0x2B marker (+40, +0x2C, -0x18) and a 0x7D kind-2 shadow (s0..s7, fp and ra
 * kept at +24, 0x40 frame). */
SFA_FUNC(0883DCC0, versus_records_screen) {
    frame_alloc(c, 0x40);
    ARG(1) = (uint32_t)S8(ARG(0) + 1);
    *W(frame_at(c, 20)) = ARG(0);
    ARG(1) += 1;
    *B(ARG(0) + 1) = (uint8_t)ARG(1);
    ARG(1) = 0x092E88A0u;
    ARG(0) = 0xFFFFFF5Fu;
    ARG(2) = 0xFFFFFFC4u;
    *H(ARG(1) + 18) = (uint16_t)ARG(0);
    *H(ARG(1) + 22) = (uint16_t)ARG(2);
    for (int k = 0; k < 8; k++) *W(frame_at(c, 24) + 4 * k) = get_s(c, k);
    *W(frame_at(c, 56)) = get_reg(c, R_S8);
    frame_keep_ra(c, 60);
    ARG(0) = 6; ARG(1) = 0x10;
    call(c, f_08823338, 0x0883DD20u);
    ARG(0) = 0x17; ARG(1) = 1;
    call(c, f_08823338, 0x0883DD2Cu);
    set_s(c, 2, 0x09524AF0u);
    set_s(c, 0, 0);
    do {
        ARG(0) = 0x17; ARG(1) = 2;
        call(c, f_08823338, 0x0883DD44u);
        *H(RESULT + 102) = (uint16_t)get_s(c, 0);
        set_s(c, 0, get_s(c, 0) + (1));
        ARG(0) = (int32_t)get_s(c, 0) < 4;
    } while (ARG(0) != 0);
    ARG(0) = 0x8C; ARG(1) = 0;
    call(c, f_08822EAC, 0x0883DD64u);
    ARG(0) = 0x17; ARG(1) = 6;
    call(c, f_08823338, 0x0883DD70u);
    ARG(0) = 0x08A12388u;
    *W(frame_at(c, 16)) = ARG(0);
    ARG(0) = 0;
    set_reg(c, R_S8, 0x09517E38u);
    set_s(c, 5, 0x08B01F90u);
    set_s(c, 3, 0);
    set_s(c, 7, 0x20);
    set_s(c, 6, 0x90);
    do {
        ARG(0) = *W(frame_at(c, 20));
        ARG(1) = *W(frame_at(c, 16));
        ARG(0) = ((uint32_t)S8(ARG(0) + 5) << 2) + get_s(c, 3) + ARG(1);
        ARG(0) = (uint32_t)S8(ARG(0));
        ARG(1) = 0x354;
        { int64_t m = (int64_t)(int32_t)ARG(0) * (int32_t)ARG(1); c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
        ARG(2) = 0;
        ARG(3) = 0x6A;
        ARG(0) = get_s(c, 2);
        ARG(1) = c->lo + get_reg(c, R_S8);
        set_reg(c, R_T0, ARG(1));
        set_s(c, 4, *W(get_reg(c, R_T0)));
        do {
            set_reg(c, R_T0, *W(get_reg(c, R_T0) + 4));
            *W(ARG(0)) = get_s(c, 4);
            ARG(2) += 8;
            *W(ARG(0) + 4) = get_reg(c, R_T0);
            set_reg(c, R_T0, ARG(1) + ARG(2));
            ARG(3) -= 1;
            set_s(c, 4, *W(get_reg(c, R_T0)));
            ARG(0) = get_s(c, 2) + ARG(2);
        } while (ARG(3) != 0);
        *W(ARG(0)) = get_s(c, 4);
        set_s(c, 4, get_s(c, 2));
        ARG(0) = 0x8C; ARG(1) = 1;
        call(c, f_08822EAC, 0x0883DE18u);
        set_s(c, 1, RESULT);
        ARG(0) = get_s(c, 3) << 5;
        if (get_s(c, 1) != 0) {
            *H(get_s(c, 1) + 18) = (uint16_t)get_s(c, 7);
            ARG(0) = get_s(c, 6) - ARG(0);
            *H(get_s(c, 1) + 22) = (uint16_t)ARG(0);
            *W(get_s(c, 1) + 88) = get_s(c, 5);
            *B(get_s(c, 1) + 78) = (uint8_t)get_s(c, 3);
            ARG(0) = 0x8C; ARG(1) = 2;
            call(c, f_08822EAC, 0x0883DE44u);
            ARG(0) = (uint32_t)S16(get_s(c, 1) + 18);
            set_s(c, 0, RESULT);
            *H(get_s(c, 0) + 18) = (uint16_t)(ARG(0) + 0xF0);
            ARG(0) = (uint32_t)S16(get_s(c, 1) + 22);
            *W(get_s(c, 0) + 88) = get_s(c, 1);
            *H(get_s(c, 0) + 22) = (uint16_t)(ARG(0) + 8);
            *B(get_s(c, 0) + 78) = (uint8_t)get_s(c, 3);
            ARG(1) = (uint32_t)S8(get_s(c, 4) + 1);
            ARG(0) = 0x17;
            *H(get_s(c, 0) + 32) = (uint16_t)ARG(1);
            ARG(1) = 0;
            call(c, f_08823338, 0x0883DE84u);
            *W(RESULT + 124) = get_s(c, 0);
            ARG(0) = (uint32_t)S16(get_s(c, 0) + 18);
            ARG(1) = 0;
            *H(RESULT + 6) = (uint16_t)(ARG(0) - 0x198);
            ARG(0) = (uint32_t)S16(get_s(c, 0) + 22);
            *H(RESULT + 94) = (uint16_t)get_s(c, 3);
            *H(RESULT + 10) = (uint16_t)(ARG(0) + 1);
            ARG(0) = 0x2B;
            call(c, f_08822F54, 0x0883DEB0u);
            ARG(0) = RESULT;
            if (ARG(0) != 0) {
                *W(ARG(0) + 88) = get_s(c, 0);
                ARG(1) = (uint32_t)S16(get_s(c, 0) + 18);
                *W(get_s(c, 0) + 40) = ARG(0);
                *H(ARG(0) + 18) = (uint16_t)(ARG(1) + 0x2C);
                ARG(1) = (uint32_t)S16(get_s(c, 0) + 22) - 0x18;
                *H(ARG(0) + 22) = (uint16_t)ARG(1);
                ARG(1) = (uint32_t)S8(get_s(c, 4) + 1);
                *H(ARG(0) + 32) = (uint16_t)ARG(1);
            }
            ARG(0) = 0x7D; ARG(1) = 2;
            call(c, f_08822F1C, 0x0883DEF8u);
            ARG(0) = (uint32_t)S16(get_s(c, 1) + 18);
            *H(RESULT + 18) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)S16(get_s(c, 1) + 22);
            *W(RESULT + 88) = get_s(c, 1);
            *H(RESULT + 22) = (uint16_t)ARG(0);
            *B(RESULT + 78) = (uint8_t)get_s(c, 3);
        }
        set_s(c, 3, get_s(c, 3) + (1));
        ARG(0) = (int32_t)get_s(c, 3) < 4;
        set_s(c, 2, get_s(c, 2) + (0x354));
    } while (ARG(0) != 0);
    for (int k = 0; k < 8; k++) set_s(c, k, *W(frame_at(c, 24) + 4 * k));
    set_reg(c, R_S8, *W(frame_at(c, 56)));
    frame_take_ra(c, 60);
    frame_free(c, 0x40);
}

/* (pad, value, max): r2 the value moved by the pad (copied to the frame), kept within 0..max: a press
 * up (8) / down (4) one down / up (sound 0x38, the repeat timer +6 of 0x08B01FB8 10, or 20 without the
 * held 0x80 fast key), a hold (+4 word) the same each time the timer runs out (then 3, or 6) (s0..s3
 * and ra kept at +104, 0x80 frame). */
SFA_FUNC(0883F318, value_by_pad_repeat) {
    gaddr s3 = get_s(c, 3);
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x80);
    frame_keep_s(c, 104, 0);
    s0 = set_s(c, 0, ARG(1));
    frame_keep_s(c, 112, 2);
    s2 = set_s(c, 2, ARG(2) << 24);
    for (int k = 0; k < 11; k++) *W(frame_at(c, 60) + 4 * k) = *W(ARG(0) + 4 * (uint32_t)k);
    ARG(1) = *W(frame_at(c, 64));
    s2 = set_s(c, 2, (uint32_t)((int32_t)s2 >> 24));
    ARG(2) = ARG(1) & 0x80;
    frame_keep_s(c, 108, 1);
    frame_keep_s(c, 116, 3);
    frame_keep_ra(c, 120);
    ARG(0) = *W(frame_at(c, 72));
    if (ARG(2) != 0) { s3 = set_s(c, 3, 0xA); s1 = set_s(c, 1, 3); }
    else { s3 = set_s(c, 3, 0x14); s1 = set_s(c, 1, 6); }
    ARG(2) = ARG(0) & 8;
    if (ARG(2) != 0) {
        ARG(0) = 0; ARG(1) = 0x38; ARG(2) = 0xC0;
        call(c, f_0887C4CC, 0x0883F3D4u);
        ARG(0) = 0x08B01FB8u;
        s0 = set_s(c, 0, s0 - (1));
        *B(ARG(0) + 6) = (uint8_t)s3;
        if ((int32_t)s0 < 0) s0 = set_s(c, 0, 0);
    } else if ((ARG(0) & 4) != 0) {
        ARG(0) = 0; ARG(1) = 0x38; ARG(2) = 0xC0;
        call(c, f_0887C4CC, 0x0883F408u);
        ARG(0) = 0x08B01FB8u;
        s0 = set_s(c, 0, s0 + (1));
        *B(ARG(0) + 6) = (uint8_t)s3;
        ARG(0) = (int32_t)s2 < (int32_t)s0;
        if (ARG(0) != 0) s0 = set_s(c, 0, s2);
    } else {
        int down = (ARG(1) & 8) != 0;
        ARG(0) = ARG(1) & 4;
        if (down || ARG(0) != 0) {
            s3 = set_s(c, 3, 0x08B01FB8u);
            ARG(0) = (uint32_t)S8(s3 + 6) - 1;
            ARG(1) = ARG(0) << 24;
            *B(s3 + 6) = (uint8_t)ARG(0);
            int due = (int32_t)ARG(1) >> 24 < 0;
            ARG(0) = 0;
            if (due) {
                ARG(1) = 0x38; ARG(2) = 0xC0;
                call(c, f_0887C4CC, down ? 0x0883F464u : 0x0883F4ACu);
                if (down) {
                    s0 = set_s(c, 0, s0 - (1));
                    *B(s3 + 6) = (uint8_t)s1;
                    if ((int32_t)s0 < 0) s0 = set_s(c, 0, 0);
                } else {
                    s0 = set_s(c, 0, s0 + (1));
                    ARG(0) = (int32_t)s2 < (int32_t)s0;
                    *B(s3 + 6) = (uint8_t)s1;
                    if (ARG(0) != 0) s0 = set_s(c, 0, s2);
                }
            }
        } else {
            s3 = set_s(c, 3, 0x08B00000u);
        }
    }
    RETURN(s0);
    frame_take_s(c, 104, 0);
    frame_take_s(c, 108, 1);
    frame_take_s(c, 112, 2);
    frame_take_s(c, 116, 3);
    frame_take_ra(c, 120);
    frame_free(c, 0x80);
}

/* (screen): the side's (by +53 of 0x08E75910) record (+784 of 0x092E3EA0 / 0x092E4338): on the first
 * step (+5) its wins (+4 + 1) into the text 0x08A12470 and its current character's (+2) count (+6 + it,
 * + 1) into 0x08A12473; then both drawn (at 0x90 and 0x138) with the character's name 0x08A12478 + 2
 * * it at 0xE0 (s0, s1 and ra kept at +32, 0x30 frame). */
SFA_FUNC(0883F6C0, side_record_counts) {
    frame_open(c, 0x30, 32, 2, 40);
    uint32_t s0, s1;
    ARG(1) = (uint32_t)S8(0x08E75910u + 53);
    ARG(2) = ARG(1) & 1;
    ARG(1) = 0x08A12470u;
    ARG(3) = *B(ARG(0) + 5);
    s0 = set_s(c, 0, ARG(1) + 3);
    s1 = set_s(c, 1, ARG(2) != 0 ? 0x092E3EA0u : 0x092E4338u);
    s1 = set_s(c, 1, *W(s1 + 784));
    if (ARG(3) == 0) {
        ARG(2) = ARG(3) + 1;
        *B(ARG(0) + 5) = (uint8_t)ARG(2);
        ARG(0) = *B(s1 + 4) + 1;
        two_digits_at(c, ARG(1), ARG(0));
        ARG(0) = (uint32_t)S8(s1 + 2);
        ARG(0) = *B(s1 + ARG(0) + 6) + 1;
        two_digits_at(c, s0, ARG(0));
    }
    ARG(0) = ARG(1); ARG(1) = 2; ARG(2) = 0x90; ARG(3) = 0x17; ARG(4) = 0xB;
    call(c, f_0880A6CC, 0x0883F7ECu);
    ARG(0) = (uint32_t)S8(s1 + 2);
    ARG(2) = 0x08A12478u;
    ARG(0) = ARG(0) + ARG(0) + ARG(2);
    ARG(1) = 2; ARG(2) = 0xE0; ARG(3) = 0x18; ARG(4) = 0xB;
    call(c, f_0880A6CC, 0x0883F818u);
    ARG(0) = s0; ARG(1) = 2; ARG(2) = 0x138; ARG(3) = 0x17; ARG(4) = 0xB;
    call(c, f_0880A6CC, 0x0883F830u);
    frame_close(c, 0x30, 32, 2, 40);
}

/* (screen): on the first step (+5) the side's (by +53 of 0x08E75910) record (+784) shown: the
 * character's (+2) label byte (0x08A124DD + it) at 0x08A12508, its score (+16 + 4 * it) into the text
 * 0x08A124E0 and, unless the wins (+4 + 1) reach 0x20, its rank's score (the +6 + it entry of the
 * character's 0x08A12518 list) into 0x08A124EA (+6 0), else +6 1 or 2 by that entry; then the three
 * texts drawn (the third the +6 one of the 10-byte texts at 0x08A124EA) (s0..s2 and ra kept at +32). */
SFA_FUNC(0883FAE0, side_record_scores) {
    frame_alloc(c, 0x30);
    frame_keep_s(c, 32, 0);
    set_s(c, 0, ARG(0));
    frame_keep_s(c, 36, 1);
    frame_keep_s(c, 40, 2);
    ARG(2) = *B(get_s(c, 0) + 5);
    set_s(c, 1, 0x08A124E0u);
    set_s(c, 2, 0x08A124EAu);
    frame_keep_ra(c, 44);
    ARG(0) = 0x08A10000u;
    if (ARG(2) == 0) {
        ARG(1) = ARG(2) + 1;
        *B(get_s(c, 0) + 5) = (uint8_t)ARG(1);
        ARG(2) = 7;
        ARG(3) = 0x20;
        ARG(1) = (S8(0x08E75910u + 53) & 1) != 0 ? 0x092E3EA0u : 0x092E4338u;
        ARG(1) = *W(ARG(1) + 784);
        set_reg(c, R_T1, (uint32_t)S8(ARG(1) + 2));
        set_reg(c, R_T0, *B(get_reg(c, R_T1) + 0x08A124DCu + 1));
        *B(ARG(0) + 9480) = (uint8_t)get_reg(c, R_T0);
        set_reg(c, R_T0, ((uint32_t)S8(ARG(1) + 2) << 2) + ARG(1));
        ARG(5) = *W(get_reg(c, R_T0) + 16);
        decimal_right_in8(c, get_s(c, 1), get_reg(c, R_T1));
        set_reg(c, R_T0, ARG(1));
        set_reg(c, R_T1, *B(get_reg(c, R_T0) + 4) + 1);
        ARG(1) = (uint32_t)S8(get_reg(c, R_T0) + 2);
        set_reg(c, R_T0, *B(get_reg(c, R_T0) + ARG(1) + 6));
        if (get_reg(c, R_T1) == ARG(3)) {
            ARG(1) = get_reg(c, R_T0) + 1;
            *B(get_s(c, 0) + 6) = ARG(1) == ARG(3) ? 1 : 2;
            ARG(1) = ARG(1) == ARG(3) ? 1 : 2;
        } else {
            ARG(1) = *W((ARG(1) << 2) + 0x08A12514u + 4);
            ARG(3) = get_reg(c, R_T0) << 2;
            ARG(1) = *W(ARG(1) + ARG(3));
            decimal_right_in8(c, get_s(c, 2), ARG(1));
            *B(get_s(c, 0) + 6) = 0;
        }
    }
    ARG(0) += 0x2508; ARG(1) = 1; ARG(2) = 0x10; ARG(3) = 0x30; ARG(4) = 9;
    call(c, f_0880A6CC, 0x0883FCB8u);
    ARG(0) = get_s(c, 1); ARG(1) = 1; ARG(2) = 0x18; ARG(3) = 0x40; ARG(4) = 3;
    call(c, f_0880A6CC, 0x0883FCD0u);
    ARG(0) = *B(get_s(c, 0) + 6);
    ARG(0) = ARG(0) * 10 + get_s(c, 2);
    ARG(1) = 1; ARG(2) = 0x60; ARG(3) = 0x40; ARG(4) = 3;
    call(c, f_0880A6CC, 0x0883FCF8u);
    frame_take_s(c, 32, 0);
    frame_take_s(c, 36, 1);
    frame_take_s(c, 40, 2);
    frame_take_ra(c, 44);
    frame_free(c, 0x30);
}

/* (sprite): the cursor's frame list (+156) from the halves at 0x09524AA0 (to a negative one): every
 * 4 frames (+82) +112 moves on through 4 shades; each entry a 2x2 tile pair from the +856 table of
 * 0x09517A78 (0x08A126B0) with the shade (0x08A12A70 + +112, + 0xCF) built at 0x08B02510, then copied
 * back to front into the list (the last marked 0x8000); 0x088215C4 draws it. */
SFA_FUNC(08840ACC, cursor_frames_by_shade) {
    frame_ra_in(c);
    ARG(2) = (uint32_t)S16(ARG(0) + 82);
    ARG(1) = 0x09524AA0u;
    if (ARG(2) == 0) {
        ARG(2) = (uint32_t)S16(ARG(0) + 112) + 1;
        ARG(3) = 3;
        *H(ARG(0) + 112) = (uint16_t)ARG(2);
        *H(ARG(0) + 82) = 3;
        ARG(2) = (int32_t)S16(ARG(0) + 112) < 4;
        if (ARG(2) == 0) *H(ARG(0) + 112) = 0;
    } else {
        *H(ARG(0) + 82) = (uint16_t)(ARG(2) - 1);
    }
    ARG(2) = *W(ARG(0) + 156);
    RETURN(ARG(1));
    ARG(1) = 0x4000;
    ARG(3) = 0xC000;
    *H(ARG(2) + 4) = 0x4000;
    *H(ARG(2) + 10) = 0xC000;
    ARG(2) = 0x08B02510u;
    c->r[10] = 0x09517A78u;
    c->r[9] = 0x08A126B0u;
    ARG(3) = 0x08A12A70u;
    ARG(1) = 0;
    c->r[8] = 0xD5;
    c->r[11] = (uint32_t)S16(RESULT);
    while ((int32_t)c->r[11] >= 0) {
        c->r[3] = *W(((uint32_t)S8(c->r[10] + 856) << 2) + c->r[9]);
        c->r[11] = c->r[3] + (c->r[11] << 2);
        c->r[3] = (uint32_t)S16(c->r[11] + 2);
        c->r[11] = (uint32_t)S16(c->r[11]);
        *H(ARG(2)) = (uint16_t)c->r[11];
        *H(ARG(2) + 2) = (uint16_t)c->r[3];
        c->r[11] += 1;
        *H(ARG(2) + 4) = (uint16_t)c->r[8];
        c->r[3] += 2;
        *H(ARG(2) + 6) = (uint16_t)c->r[11];
        *H(ARG(2) + 8) = (uint16_t)c->r[3];
        c->r[11] = (uint32_t)S16(ARG(0) + 112);
        c->r[2] += 2;
        c->r[11] = (uint32_t)S8(c->r[11] + ARG(3));
        ARG(1) += 1;
        c->r[11] += 0xCF;
        *H(ARG(2) + 10) = (uint16_t)c->r[11];
        ARG(2) += 0xC;
        c->r[11] = (uint32_t)S16(RESULT);
    }
    ARG(3) = 0;
    if (ARG(1) != 0) {
        ARG(1) <<= 1;
        c->r[8] = *W(ARG(0) + 156);
        ARG(2) -= 6;
        do {
            c->r[9] = (uint32_t)S16(ARG(2));
            ARG(3) += 1;
            *H(c->r[8]) = (uint16_t)c->r[9];
            c->r[9] = (uint32_t)S16(ARG(2) + 2);
            *H(c->r[8] + 2) = (uint16_t)c->r[9];
            c->r[9] = *H(ARG(2) + 4);
            ARG(2) -= 6;
            *H(c->r[8] + 4) = (uint16_t)c->r[9];
            c->r[9] = (int32_t)ARG(3) < (int32_t)ARG(1);
            c->r[8] += 6;
        } while (c->r[9] != 0);
        ARG(1) = *H(c->r[8] - 2) | 0x8000;
        *H(c->r[8] - 2) = (uint16_t)ARG(1);
    }
    call(c, f_088215C4, 0x08840C2Cu);
    frame_out(c);
}

/* (): the selected record's line (the +907 entry, 24 bytes, of the +860 list of 0x09517A78): its
 * title (0x089FE97C when it is the +908 one, else 0x089FE988), the 0x089FE994 label, then by its kind
 * (+13): 9 three names (+15, +18, +21 of 0x08A126D0), 8 / 0xC / 0x15 two (+15, +18), others one (+15),
 * and the kind's text (0x08A12934) after them (s0..s4 and ra kept at +32, 0x40 frame). */
SFA_FUNC(08840D30, record_line_texts) {
    frame_alloc(c, 0x40);
    ARG(0) = 0x09517A78u;
    ARG(1) = *W(ARG(0) + 860);
    ARG(2) = (uint32_t)S8(ARG(0) + 907);
    frame_keep_s(c, 48, 4);
    gaddr s4 = set_s(c, 4, *W(ARG(1)));
    ARG(1) = ARG(2) << 3;
    ARG(3) = ARG(1) + ARG(1);
    frame_keep_s(c, 36, 1);
    ARG(1) += ARG(3);
    ARG(0) = (uint32_t)S8(ARG(0) + 908);
    frame_keep_s(c, 32, 0);
    s4 = set_s(c, 4, s4 + (ARG(1)));
    gaddr s1 = set_s(c, 1, 0x08A126D0u);
    frame_keep_s(c, 40, 2);
    frame_keep_s(c, 44, 3);
    frame_keep_ra(c, 52);
    gaddr s0 = set_s(c, 0, 0x08A12934u);
    int sel = ARG(2) == ARG(0);
    ARG(0) = sel ? 0x089FE97Cu : 0x089FE988u;
    ARG(1) = 1; ARG(2) = 0x10; ARG(3) = 0xA6; set_reg(c, R_T0, 1);
    call(c, f_0880A6CC, sel ? 0x08840DA4u : 0x08840DCCu);
    gaddr s3 = set_s(c, 3, sel ? 0x70 : 0x68);
    gaddr s2 = set_s(c, 2, sel ? 0x88 : 0x80);
    ARG(0) = 0x089FE994u; ARG(1) = 1; ARG(2) = s3; ARG(3) = 0xA6; set_reg(c, R_T0, 3);
    call(c, f_0880A6CC, 0x08840E24u);
    ARG(0) = ((uint32_t)S8(s4 + 15) << 2) + s1;
    ARG(1) = (uint32_t)S8(s4 + 13);
    s3 = set_s(c, 3, s2);
    ARG(2) = 9;
    ARG(0) = *W(ARG(0));
    if (ARG(1) == ARG(2)) {
        ARG(1) = 0; ARG(2) = s3; ARG(3) = 0xA7; set_reg(c, R_T0, 3);
        call(c, f_0880A6CC, 0x08840E48u);
        ARG(0) = *W(((uint32_t)S8(s4 + 18) << 2) + s1);
        ARG(1) = 0; ARG(2) = s3; ARG(3) = 0xAF; set_reg(c, R_T0, 3);
        call(c, f_0880A6CC, 0x08840E78u);
        ARG(0) = (uint32_t)S8(s4 + 21) << 2;
        s2 = set_s(c, 2, (uint32_t)(int32_t)(int16_t)(s2 + 0x28));
        ARG(0) = *W(ARG(0) + s1);
        ARG(1) = 0; ARG(2) = s2; ARG(3) = 0xA7; set_reg(c, R_T0, 3);
        call(c, f_0880A6CC, 0x08840EC8u);
        ARG(0) = s2 + 0x40;
        ARG(1) = (uint32_t)S8(s4 + 13);
        s3 = set_s(c, 3, (uint32_t)(int32_t)(int16_t)ARG(0));
        ARG(0) = ARG(1) << 2;
        s4 = set_s(c, 4, *W(ARG(0) + s0));
    } else {
        int two = ARG(1) == 8 || ARG(1) == 0xC || ARG(1) == 0x15;
        if (two) {
            ARG(1) = 0; ARG(2) = s3; ARG(3) = 0xA7; set_reg(c, R_T0, 3);
            call(c, f_0880A6CC, 0x08840EECu);
            ARG(0) = *W(((uint32_t)S8(s4 + 18) << 2) + s1);
            ARG(1) = 0; ARG(2) = s3; ARG(3) = 0xAF; set_reg(c, R_T0, 3);
            call(c, f_0880A6CC, 0x08840F10u);
        } else {
            ARG(1) = 1; ARG(2) = s3; ARG(3) = 0xA6; set_reg(c, R_T0, 3);
            call(c, f_0880A6CC, 0x08840F44u);
        }
        ARG(0) = (uint32_t)S8(s4 + 13) << 2;
        s4 = set_s(c, 4, *W(ARG(0) + s0));
        ARG(0) = s2 + 0x48;
        s3 = set_s(c, 3, (uint32_t)(int32_t)(int16_t)ARG(0));
    }
    ARG(0) = s4; ARG(1) = 1; ARG(2) = s3; ARG(3) = 0xA6; set_reg(c, R_T0, 2);
    f_0880A6CC(c);
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(frame_at(c, 32) + 4 * k);
    frame_take_ra(c, 52);
    frame_free(c, 0x40);
}

/* (window): on the first step (+5) either (with +857 of 0x09517A78) +82 1, or the shown record's three
 * bytes (from the +894 / +856 entry of 0x08A12778) into the 0x08A12A74 text and a rolled +84; later
 * (until mode +8 of 0x08E75910 reaches 9, then 0x088231C8) the record text and 0x089FE998 (moved by
 * the +9 byte) and the +84 rolled line (0x08A12990 at the 0x08A12A9C column), or with +857 the
 * flashing pair (+82 1..7, held at 2 by +6 of the mode) of the +856 entry (0x08A129B0, the 0x08A12A80
 * columns) (s0..s3 and ra kept at +32, 0x40 frame). */
SFA_FUNC(08840F64, record_window_step) {
    gaddr s3 = get_s(c, 3);
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    uint32_t t0 = get_reg(c, R_T0);
    frame_alloc(c, 0x40);
    frame_keep_s(c, 32, 0);
    s0 = set_s(c, 0, ARG(0));
    ARG(0) = *B(s0 + 5);
    frame_keep_s(c, 36, 1);
    frame_keep_s(c, 40, 2);
    frame_keep_s(c, 44, 3);
    frame_keep_ra(c, 48);
    int first = ARG(0) == 0;
    ARG(0) += 1;
    if (first) {
        *B(s0 + 5) = (uint8_t)ARG(0);
        ARG(0) = 0x09517A78u;
        ARG(1) = (uint32_t)S8(ARG(0) + 857);
        if (ARG(1) != 0) {
            ARG(0) = 1;
            *H(s0 + 82) = 1;
        } else {
            ARG(1) = (uint32_t)S8(ARG(0) + 856);
            ARG(2) = 0x08A12AACu;
            ARG(0) = (uint32_t)S16(ARG(0) + 894);
            ARG(1) = *H(ARG(1) + ARG(1) + ARG(2));
            ARG(0) = *W(((ARG(0) + ARG(1)) << 2) + 0x08A12778u);
            ARG(1) = 0x08A12A74u;
            ARG(2) = (uint32_t)S8(ARG(0));
            *B(ARG(1) + 6) = (uint8_t)ARG(2);
            ARG(2) = (uint32_t)S8(ARG(0) + 2);
            *B(ARG(1) + 8) = (uint8_t)ARG(2);
            ARG(0) = (uint32_t)S8(ARG(0) + 3);
            *B(ARG(1) + 9) = (uint8_t)ARG(0);
            call(c, f_08821368, 0x08840FFCu);
            t0 = get_reg(c, R_T0);
            ARG(0) = RESULT & 7;
            *H(s0 + 84) = (uint16_t)ARG(0);
        }
    } else {
        ARG(0) = 0x08E75910u;
        ARG(1) = (int32_t)*H(ARG(0) + 8) < 9;
        if (ARG(1) == 0) {
            ARG(0) = s0; call(c, f_088231C8, 0x0884104Cu);
            t0 = get_reg(c, R_T0);
            goto out;
        }
        s2 = set_s(c, 2, 0x09517A78u);
        ARG(1) = (uint32_t)S8(s2 + 857);
        s1 = set_s(c, 1, 0x089FE998u);
        if (ARG(1) == 0) {
            ARG(0) = 0x08A12A74u;
            ARG(1) = (uint32_t)S8(ARG(0) + 9);
            s2 = set_s(c, 2, 0x08A12990u);
            s3 = set_s(c, 3, 0x08A12A9Cu);
            int moved = ARG(1) != 0;
            ARG(1) = 2; ARG(2) = moved ? 0x18 : 0x20; ARG(3) = 0xB5; t0 = set_reg(c, R_T0, 2);
            call(c, f_0880A6CC, moved ? 0x0884109Cu : 0x088410E8u);
            t0 = get_reg(c, R_T0);
            ARG(0) = s1; ARG(1) = 2; ARG(2) = moved ? 0xC8 : 0xC0; ARG(3) = 0xB5; t0 = set_reg(c, R_T0, 2);
            call(c, f_0880A6CC, moved ? 0x088410B4u : 0x08841100u);
            t0 = get_reg(c, R_T0);
            ARG(0) = *H(s0 + 84);
            ARG(1) = ARG(0) << 2;
            s0 = set_s(c, 0, *W(ARG(1) + s2));
            ARG(0) = (uint32_t)S16(ARG(0) + ARG(0) + s3);
            ARG(2) = ARG(0);
            ARG(0) = s0; ARG(1) = 2; ARG(3) = 0xC5; t0 = set_reg(c, R_T0, 2);
            call(c, f_0880A6CC, 0x088411DCu);
            t0 = get_reg(c, R_T0);
        } else {
            ARG(1) = *H(ARG(0) + 6);
            ARG(0) = 2;
            if (ARG(1) == ARG(0)) {
                *H(s0 + 82) = 2;
            } else {
                ARG(0) = (uint32_t)S16(s0 + 82) + 1;
                ARG(1) = 8;
                ARG(2) = ARG(0) << 16;
                *H(s0 + 82) = (uint16_t)ARG(0);
                int wrap = (uint32_t)((int32_t)ARG(2) >> 16) == ARG(1);
                ARG(0) = 1;
                if (wrap) *H(s0 + 82) = 1;
            }
            ARG(0) = (uint32_t)S8(s2 + 856);
            ARG(1) = *W((ARG(0) << 2) + 0x08A129B0u);
            s3 = set_s(c, 3, 0x08A12A80u);
            ARG(2) = (uint32_t)S16(s0 + 82);
            ARG(0) = ARG(0) + ARG(0) + s3;
            t0 = set_reg(c, R_T0, ARG(2) & 0xFF);
            ARG(2) = (uint32_t)S16(ARG(0));
            ARG(0) = ARG(1); ARG(1) = 2; ARG(3) = 0xBD;
            f_0880A6CC(c);
            t0 = get_reg(c, R_T0);
            ARG(0) = (uint32_t)S8(s2 + 856);
            t0 = set_reg(c, R_T0, (uint32_t)S16(s0 + 82));
            ARG(0) = ARG(0) + ARG(0) + s3;
            ARG(2) = (uint32_t)S16(ARG(0) + 14);
            t0 = set_reg(c, R_T0, t0 & 0xFF);
            ARG(0) = s1; ARG(1) = 2; ARG(3) = 0xBD;
            f_0880A6CC(c);
            t0 = get_reg(c, R_T0);
        }
    }
out:
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(frame_at(c, 32) + 4 * k);
    frame_take_ra(c, 48);
    frame_free(c, 0x40);
}



void f_08822EAC(Cpu *c);
void f_0887E84C(Cpu *c);
void f_088D2520(Cpu *c);
void f_088D2520(Cpu *c);

/* (tail, a0 the step, s0 the state, s3 the facing): steps 0..3 two 0x92 kind-1 banners (at 0x80 and
 * 0x100 by 0x28, the first faced by s3 and lit -1 / 0, the second -1 / 0x40, each by its side's
 * +171) for 0x092E3EA0 / 0x092E4338; step 4 one banner at 0xC0 for the side by +53 of 0x08E75910 (its
 * +12 / +13 / +171); then +43 clear, +68 from the side's +386 entry of 0x08A3D330 and 0x0887E84C on
 * 0x092E3EA0 (s0..s3 and ra back from +16, 0x30 frame). */
SFA_FUNC(088D2520, round_banners_tail) {
    if ((int32_t)ARG(0) < 4) {
        ARG(0) = 0x92; ARG(1) = 1;
        call(c, f_08822EAC, 0x088D25C4u);
        c->r[18] = 0x08A3D330u;
        c->r[17] = 0x092E3EA0u;
        ARG(0) = RESULT;
        if (ARG(0) != 0) {
            ARG(1) = 0xFFFFFFFFu;
            *B(ARG(0) + 11) = (uint8_t)c->r[19];
            *B(ARG(0) + 12) = 0xFF;
            *B(ARG(0) + 13) = 0;
            ARG(1) = (uint32_t)S8(c->r[17] + 171);
            ARG(2) = 0x800000;
            *B(ARG(0) + 171) = (uint8_t)ARG(1);
            *W(ARG(0) + 16) = 0x800000;
            ARG(1) = 0x280000;
            *W(ARG(0) + 20) = 0x280000;
            *W(ARG(0) + 88) = c->r[17];
        }
        ARG(0) = 0x92; ARG(1) = 1;
        call(c, f_08822EAC, 0x088D2614u);
        ARG(0) = RESULT;
        ARG(1) = 0xFFFFFFFFu;
        if (ARG(0) != 0) {
            *B(ARG(0) + 12) = 0xFF;
            ARG(2) = 0x40;
            *B(ARG(0) + 13) = 0x40;
            ARG(1) = 0x092E4338u;
            ARG(2) = (uint32_t)S8(ARG(1) + 171);
            ARG(3) = 0x1000000;
            *B(ARG(0) + 171) = (uint8_t)ARG(2);
            *W(ARG(0) + 16) = 0x1000000;
            ARG(2) = 0x280000;
            *W(ARG(0) + 20) = 0x280000;
            *W(ARG(0) + 88) = ARG(1);
        }
        ARG(0) = *W(c->r[16] + 112);
        ARG(0) = (uint32_t)S8(ARG(0) + 386);
        *B(c->r[16] + 43) = 0;
        ARG(1) = (uint32_t)S8(ARG(0) + c->r[18] + 1);
        ARG(0) = c->r[17];
        *B(c->r[16] + 68) = (uint8_t)ARG(1);
        call(c, f_0887E84C, 0x088D2670u);
    } else if ((int32_t)ARG(0) < 5) {
        ARG(0) = 0x92; ARG(1) = 1;
        call(c, f_08822EAC, 0x088D2680u);
        c->r[18] = 0x08A3D330u;
        c->r[17] = 0x092E3EA0u;
        ARG(0) = RESULT;
        if (ARG(0) != 0) {
            ARG(2) = (uint32_t)S8(0x08E75910u + 53);
            ARG(1) = 2;
            ARG(2) = ARG(2) == ARG(1) ? 0x092E4338u : c->r[17];
            ARG(1) = (uint32_t)S8(ARG(2) + 12);
            *B(ARG(0) + 12) = (uint8_t)ARG(1);
            ARG(1) = *B(ARG(2) + 13);
            ARG(3) = 0xC00000;
            *B(ARG(0) + 13) = (uint8_t)ARG(1);
            ARG(1) = (uint32_t)S8(ARG(2) + 171);
            *W(ARG(0) + 16) = 0xC00000;
            *B(ARG(0) + 171) = (uint8_t)ARG(1);
            ARG(1) = 0x280000;
            *W(ARG(0) + 20) = 0x280000;
            *W(ARG(0) + 88) = ARG(2);
        }
        ARG(0) = (uint32_t)S8(c->r[17] + 386);
        *B(c->r[16] + 43) = 0;
        ARG(1) = (uint32_t)S8(ARG(0) + c->r[18] + 1);
        ARG(0) = c->r[17];
        *B(c->r[16] + 68) = (uint8_t)ARG(1);
        call(c, f_0887E84C, 0x088D2708u);
    } else {
        ARG(0) = 0x92;
    }
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (banner state, round): +6 1 and +18 0x168; by the round's +69: 2 one 0x92 banner at 0xC0 with the
 * round's +112 fighter's look, then +43 / +68 and 0x0887E84C on 0x092E3EA0; 3.. as 0x088D2520; under 2
 * nothing (s0..s3 and ra kept at +16, 0x30 frame). */
SFA_FUNC(088D24D0, round_banners) {
    frame_alloc(c, 0x30);
    frame_keep_s(c, 28, 3);
    set_s(c, 3, 1);
    ARG(2) = 0x168;
    *H(ARG(0) + 6) = 1;
    *H(ARG(0) + 18) = 0x168;
    ARG(0) = (uint32_t)S8(ARG(1) + 69);
    frame_keep_s(c, 16, 0);
    set_s(c, 0, ARG(1));
    ARG(1) = (int32_t)ARG(0) < 3;
    frame_keep_s(c, 20, 1);
    frame_keep_s(c, 24, 2);
    frame_keep_ra(c, 32);
    if (ARG(1) == 0) { f_088D2520(c); return; }
    ARG(0) = (int32_t)ARG(0) < 2;
    if (ARG(0) == 0) {
        ARG(0) = 0x92; ARG(1) = 1;
        call(c, f_08822EAC, 0x088D2548u);
        set_s(c, 2, 0x08A3D330u);
        set_s(c, 1, 0x092E3EA0u);
        ARG(0) = RESULT;
        ARG(1) = *W(get_s(c, 0) + 112);
        if (ARG(0) != 0) {
            *B(ARG(0) + 12) = (uint8_t)S8(ARG(1) + 12);
            *B(ARG(0) + 13) = *B(ARG(1) + 13);
            ARG(2) = (uint32_t)S8(ARG(1) + 171);
            ARG(3) = 0xC00000;
            *W(ARG(0) + 16) = 0xC00000;
            *B(ARG(0) + 171) = (uint8_t)ARG(2);
            ARG(2) = 0x280000;
            *W(ARG(0) + 20) = 0x280000;
            *W(ARG(0) + 88) = ARG(1);
            ARG(1) = *W(get_s(c, 0) + 112);
        }
        ARG(0) = (uint32_t)S8(ARG(1) + 386);
        *B(get_s(c, 0) + 43) = 0;
        ARG(1) = (uint32_t)S8(ARG(0) + get_s(c, 2) + 1);
        ARG(0) = get_s(c, 1);
        *B(get_s(c, 0) + 68) = (uint8_t)ARG(1);
        call(c, f_0887E84C, 0x088D25B0u);
    }
    for (int k = 0; k < 4; k++) set_s(c, k, *W(frame_at(c, 16) + 4 * k));
    frame_take_ra(c, 32);
    frame_free(c, 0x30);
}



void f_0880A39C(Cpu *c);
void f_0880ABD4(Cpu *c);
void f_0880AEA8(Cpu *c);
void f_08821F9C(Cpu *c);

/* A side's portrait texture: the record's +376 entry (256 bytes each for character 0x29, else 160)
 * of the list, in its colour (+13), by 0x0880AEA8 (0, entry, 0, colour, 3). */
static void side_portrait(Cpu *c, uint32_t chr, uint32_t idx, uint32_t list, uint32_t colour,
                          uint32_t ra29, uint32_t ra) {
    int big = chr == 0x29;
    ARG(3) = colour;
    ARG(1) = big ? list + (idx << 8) : list + (idx << 7) + (idx << 5);
    ARG(0) = 0; ARG(2) = 0; c->r[8] = 3;
    c->r[31] = big ? ra29 : ra; f_0880AEA8(c);
}

/* (versus state, round): the round's start: the state cleared and stepped (+4 on, +125 / +43 set),
 * the round's flags reset (+15 / +6 set, +56 / +55 / +84 / +36 clear); both sides' portraits (lists
 * +0 / +4 of 0x092D9E00) in mode 7 with +79 4 / 5, mode 8 / 0xF or +146; otherwise each player side's
 * (+373 clear) portrait; then both marked (+373), +424 / +336 / +1 cleared and 0x0880A39C,
 * 0x08821F9C and 0x0880ABD4 (s0..s4 and ra kept at +32, 0x40 frame). */
SFA_FUNC(088D21C8, versus_round_start) {
    gaddr s4 = get_s(c, 4);
    gaddr s3 = get_s(c, 3);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1);
    frame_alloc(c, 0x40);
    ARG(2) = *H(ARG(0) + 4);
    *H(ARG(0) + 22) = 0;
    *H(ARG(0) + 4) = (uint16_t)(ARG(2) + 1);
    *H(ARG(0) + 20) = 0;
    *H(ARG(0) + 18) = 0;
    *H(ARG(0) + 16) = 0;
    *H(ARG(0) + 10) = 0;
    *H(ARG(0) + 8) = 0;
    frame_keep_s(c, 32, 0);
    s0 = set_s(c, 0, 1);
    *H(ARG(0) + 6) = 0;
    *B(ARG(0) + 125) = 1;
    *B(ARG(0) + 43) = 1;
    *B(ARG(1) + 15) = 1;
    *B(ARG(1) + 6) = 1;
    *H(ARG(1) + 56) = 0;
    *B(ARG(1) + 55) = 0;
    *B(ARG(1) + 84) = 0;
    *B(ARG(1) + 36) = 0;
    *B(ARG(0) + 69) = 0;
    *B(ARG(0) + 57) = 0;
    *B(ARG(0) + 72) = 0;
    *B(ARG(0) + 93) = 0;
    frame_keep_s(c, 36, 1);
    ARG(2) = (uint32_t)S8(ARG(0) + 114);
    s1 = set_s(c, 1, 0x092E3EA0u);
    frame_keep_s(c, 44, 3);
    *B(ARG(0) + 92) = 0;
    ARG(3) = 7;
    frame_keep_s(c, 40, 2);
    frame_keep_s(c, 48, 4);
    frame_keep_ra(c, 52);
    s3 = set_s(c, 3, 0x092E4338u);
    int both = 1;
    if (ARG(2) == ARG(3)) {
        t0 = set_reg(c, R_T0, (uint32_t)S8(ARG(1) + 79));
        t1 = set_reg(c, R_T1, 4);
        if (t0 != t1) {
            ARG(1) = (uint32_t)S8(ARG(1) + 79);
            ARG(3) = 5;
            if (ARG(1) != ARG(3)) ARG(1) = 8;
            else goto lit;
        } else goto lit;
    } else ARG(1) = 8;
    {
        int is8 = ARG(2) == ARG(1);
        ARG(1) = 0xF;
        if (!is8 && ARG(2) != ARG(1)) {
            ARG(0) = (uint32_t)S8(ARG(0) + 146);
            if (ARG(0) == 0) both = 0;
        }
    }
lit:
    if (both) {
        ARG(3) = (uint32_t)S8(s1 + 338);
        ARG(1) = (uint32_t)S8(s1 + 376);
        ARG(0) = *B(s1 + 13);
        s4 = set_s(c, 4, 0x092D9E00u);
        ARG(2) = *W(s4);
        set_s(c, 2, 0x29);
        side_portrait(c, ARG(3), ARG(1), ARG(2), ARG(0), 0x088D22E4u, 0x088D231Cu);
        t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1);
        ARG(2) = *W(s4 + 4);
        ARG(0) = (uint32_t)S8(s3 + 338);
        ARG(1) = (uint32_t)S8(s3 + 376);
        s4 = set_s(c, 4, *B(s3 + 13));
        side_portrait(c, ARG(0), ARG(1), ARG(2), s4, 0x088D2350u, 0x088D237Cu);
        t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1);
    } else {
        ARG(0) = (uint32_t)S8(s1 + 373);
        if (ARG(0) == 0) {
            ARG(3) = (uint32_t)S8(s1 + 338);
            ARG(1) = (uint32_t)S8(s1 + 376);
            ARG(0) = *W(0x092D9E00u);
            t0 = set_reg(c, R_T0, 0x29);
            ARG(2) = *B(s1 + 13);
            side_portrait(c, ARG(3), ARG(1), ARG(0), ARG(2), 0x088D23C8u, 0x088D23F4u);
            t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1);
        }
        ARG(0) = (uint32_t)S8(s3 + 373);
        if (ARG(0) == 0) {
            ARG(3) = (uint32_t)S8(s3 + 338);
            ARG(0) = *W(0x092D9E00u + 4);
            ARG(1) = (uint32_t)S8(s3 + 376);
            t0 = set_reg(c, R_T0, 0x29);
            ARG(2) = *B(s3 + 13);
            side_portrait(c, ARG(3), ARG(1), ARG(0), ARG(2), 0x088D2438u, 0x088D2464u);
            t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1);
        } else {
            ARG(0) = 0x092E0000u;
        }
    }
    *B(s1 + 373) = (uint8_t)s0;
    *B(s3 + 373) = (uint8_t)s0;
    *H(s3 + 424) = 0;
    *H(s1 + 424) = 0;
    *B(s3 + 336) = 0;
    *B(s1 + 336) = 0;
    *B(0x092E4C68u + 1) = 0;
    ARG(0) = 0x092E47D0u;
    *B(ARG(0) + 1) = 0;
    *B(s3 + 1) = 0;
    *B(s1 + 1) = 0;
    call(c, f_0880A39C, 0x088D24A0u);
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1);
    call(c, f_08821F9C, 0x088D24A8u);
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1);
    call(c, f_0880ABD4, 0x088D24B0u);
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1);
    frame_take_s(c, 32, 0);
    frame_take_s(c, 36, 1);
    frame_take_s(c, 40, 2);
    frame_take_s(c, 44, 3);
    frame_take_s(c, 48, 4);
    frame_take_ra(c, 52);
    frame_free(c, 0x40);
}



void f_0880A6CC(Cpu *c);

/* A text drawn by 0x0880A6CC (text, align, x, y, 0xB) and given layer 5. */
static void info_text(Cpu *c, uint32_t text, uint32_t align, uint32_t x, uint32_t y, uint32_t back) {
    ARG(0) = text; ARG(1) = align; ARG(2) = x; ARG(3) = y; c->r[8] = 0xB;
    c->r[31] = back; f_0880A6CC(c);
    *B(RESULT + 3) = (uint8_t)c->r[21];
}

/* A shown count: the stored count + 1 (as a signed byte), at most 99. */
static uint32_t info_count(Cpu *c, uint32_t v) {
    v = (uint32_t)(int32_t)(int8_t)(v + 1);
    if (!((int32_t)v < 99)) v = 99;
    return v;
}

/* (): the training info panel for the side 0x08E75910's +53 picks (0x092E3EA0 / 0x092E4338's +784
 * record): the level (+4 + 1, at 0x90, 0x17), the mode name (+2, at 0xE0, 0x18) and that mode's count
 * (+6 + mode, at 0x138, 0x17); then 0x09517A78's current list (+852 entry +894): each of its entries
 * (+7 + 1, 0x18 bytes) not hidden (+15 >= 0) as a row from y 0xA7 down 0x10: the bullet, the
 * command (kinds 8 / 0xC / 0x15 two parts from 0x08A126D0 by +15 / +18, others one) and its name
 * (0x08A12934 by +13); and the page text (0x08A12778 by +856 and +894) unless +856 is 5 (s0..s7, fp
 * and ra kept at +44, 0x60 frame). */
SFA_FUNC(08841214, training_info) {
    frame_alloc(c, 0x60);
    ARG(0) = 0x08E75910u;
    ARG(1) = 0x09510000u;
    ARG(2) = 0x09517A78u;
    ARG(0) = (uint32_t)S8(ARG(0) + 53);
    ARG(1) = 0x08A12AB8u;
    frame_keep_s(c, 48, 1);
    frame_keep_s(c, 52, 2);
    frame_keep_s(c, 64, 5);
    set_s(c, 1, 0xA);
    ARG(0) &= 1;
    set_s(c, 5, 5);
    set_s(c, 2, ARG(1) + 3);
    frame_keep_s(c, 44, 0);
    frame_keep_s(c, 56, 3);
    frame_keep_s(c, 60, 4);
    frame_keep_s(c, 68, 6);
    frame_keep_s(c, 72, 7);
    *W(frame_at(c, 76)) = get_reg(c, R_S8);
    frame_keep_ra(c, 80);
    *W(frame_at(c, 40)) = ARG(2);
    set_s(c, 0, ARG(0) == 0 ? 0x092E4338u : 0x092E3EA0u);
    set_s(c, 0, *W(get_s(c, 0) + 784));
    ARG(2) = ARG(1) + 1;
    /* the level */
    ARG(0) = info_count(c, *B(get_s(c, 0) + 4));
    ARG(3) = (int32_t)ARG(0) < 99;
    DIV(c, ARG(0), get_s(c, 1));
    ARG(3) = c->lo;
    if (ARG(3) == 0) { ARG(3) = 0x20; }
    else { DIV(c, ARG(0), get_s(c, 1)); ARG(3) = c->lo + 0x30; }
    *B(ARG(1)) = (uint8_t)ARG(3);
    DIV(c, ARG(0), get_s(c, 1));
    set_reg(c, R_T1, ARG(2));
    set_reg(c, R_T2, c->hi + 0x30);
    *B(get_reg(c, R_T1)) = (uint8_t)get_reg(c, R_T2);
    info_text(c, ARG(1), 2, 0x90, 0x17, 0x08841300u);
    /* the mode */
    ARG(0) = (uint32_t)S8(get_s(c, 0) + 2);
    ARG(2) = 0x08A12AC0u;
    info_text(c, ARG(0) + ARG(0) + ARG(2), 2, 0xE0, 0x18, 0x08841330u);
    /* its count */
    ARG(0) = (uint32_t)S8(get_s(c, 0) + 2);
    ARG(0) = *B(get_s(c, 0) + ARG(0) + 6);
    set_s(c, 0, get_s(c, 2) + 1);
    ARG(0) = info_count(c, ARG(0));
    ARG(1) = (int32_t)ARG(0) < 99;
    DIV(c, ARG(0), get_s(c, 1));
    ARG(1) = c->lo;
    if (ARG(1) == 0) { ARG(1) = 0x20; }
    else { DIV(c, ARG(0), get_s(c, 1)); ARG(1) = c->lo + 0x30; }
    frame_keep_s(c, 36, 2);
    *B(get_s(c, 2)) = (uint8_t)ARG(1);
    ARG(1) = 0xA;
    DIV(c, ARG(0), ARG(1));
    set_reg(c, R_T1, c->hi + 0x30);
    *B(get_s(c, 0)) = (uint8_t)get_reg(c, R_T1);
    ARG(0) = *W(frame_at(c, 36));
    ARG(1) = 2; ARG(2) = 0x138; ARG(3) = 0x17; ARG(4) = 0xB;
    call(c, f_0880A6CC, 0x088413B8u);
    ARG(0) = *W(frame_at(c, 40));
    *B(RESULT + 3) = (uint8_t)get_s(c, 5);
    /* the list's rows */
    ARG(1) = (uint32_t)S16(ARG(0) + 894);
    ARG(0) = *W(ARG(0) + 852);
    ARG(0) = *W(ARG(0) + (ARG(1) << 2));
    ARG(1) = (uint32_t)S8(ARG(0) + 7);
    set_s(c, 0, *W(ARG(0)));
    set_s(c, 2, (uint32_t)(int32_t)(int8_t)(ARG(1) + 1));
    *W(frame_at(c, 32)) = 0x089FE994u;
    set_s(c, 1, 0xA7); set_reg(c, R_S8, 8); set_s(c, 7, 0xC); set_s(c, 6, 0x15);
    set_s(c, 4, 0x08A126D0u);
    set_s(c, 3, 0x08A12934u);
    do {
        ARG(0) = (uint32_t)S8(get_s(c, 0) + 15);
        int hidden = (int32_t)ARG(0) < 0;
        ARG(0) = get_s(c, 1) + 0x10;
        if (!hidden) {
            info_text(c, *W(frame_at(c, 32)), 1, 0x66, get_s(c, 1), 0x08841438u);
            ARG(1) = (uint32_t)S8(get_s(c, 0) + 15);
            ARG(0) = (uint32_t)S8(get_s(c, 0) + 13);
            ARG(1) = *W((ARG(1) << 2) + get_s(c, 4));
            if (ARG(0) == get_reg(c, R_S8) || ARG(0) == get_s(c, 7) || ARG(0) == get_s(c, 6)) {
                info_text(c, ARG(1), 0, 0x7C, get_s(c, 1), 0x0884147Cu);
                ARG(0) = (uint32_t)S8(get_s(c, 0) + 18);
                ARG(1) = get_s(c, 1) + 8;
                ARG(0) = *W((ARG(0) << 2) + get_s(c, 4));
                info_text(c, ARG(0), 0, 0x7C, (uint32_t)(int32_t)(int16_t)ARG(1), 0x088414ACu);
            } else {
                info_text(c, ARG(1), 1, 0x7C, get_s(c, 1), 0x088414D8u);
            }
            ARG(0) = (uint32_t)S8(get_s(c, 0) + 13);
            ARG(1) = *W((ARG(0) << 2) + get_s(c, 3));
            info_text(c, ARG(1), 1, 0xC2, get_s(c, 1), 0x08841504u);
            ARG(0) = get_s(c, 1) + 0x10;
        }
        set_s(c, 1, (uint32_t)(int32_t)(int16_t)ARG(0));
        ARG(0) = get_s(c, 2) - 1;
        set_s(c, 2, (uint32_t)(int32_t)(int8_t)ARG(0));
        set_s(c, 0, get_s(c, 0) + (0x18));
    } while (get_s(c, 2) != 0);
    /* the page text */
    ARG(0) = *W(frame_at(c, 40));
    ARG(1) = 5;
    ARG(0) = (uint32_t)S8(ARG(0) + 856);
    if (ARG(0) != ARG(1)) {
        ARG(1) = *W(frame_at(c, 40));
        ARG(2) = 0x08A12AC4u;
        ARG(0) += ARG(0);
        ARG(1) = (uint32_t)S16(ARG(1) + 894);
        ARG(0) = *H(ARG(0) + ARG(2));
        ARG(2) = 0x08A10000u;
        ARG(0) = (ARG(1) + ARG(0)) << 2;
        ARG(1) = 0x08A12778u;
        info_text(c, *W(ARG(0) + ARG(1)), 1, 0x150, 0xBA, 0x08841584u);
    }
    frame_take_s(c, 44, 0);
    frame_take_s(c, 48, 1);
    frame_take_s(c, 52, 2);
    frame_take_s(c, 56, 3);
    frame_take_s(c, 60, 4);
    frame_take_s(c, 64, 5);
    frame_take_s(c, 68, 6);
    frame_take_s(c, 72, 7);
    set_reg(c, R_S8, *W(frame_at(c, 76)));
    frame_take_ra(c, 80);
    frame_free(c, 0x60);
}



void f_0880A6CC(Cpu *c);
void f_0880AABC(Cpu *c);
void f_0880B6CC(Cpu *c);
void f_0883F170(Cpu *c);
void f_088D2970(Cpu *c);

/* A 1..99 count (v + 1 as a halfword, at most 99) written as two characters at dst + 12 (a space for
 * no tens; r10 10, r11 ' '). */
static void record_count(Cpu *c, uint32_t v, uint32_t dst) {
    c->r[3] = (uint32_t)(int32_t)(int16_t)(v + 1);
    c->r[8] = (int32_t)c->r[3] < 99;
    if (c->r[8] == 0) c->r[3] = 99;
    c->r[8] = (int32_t)c->r[3] < 10;
    if (c->r[8] != 0) {
        *B(dst + 12) = (uint8_t)c->r[11];
    } else {
        DIV(c, c->r[3], c->r[10]);
        c->r[8] = c->lo + 0x30;
        *B(dst + 12) = (uint8_t)c->r[8];
    }
    DIV(c, c->r[3], c->r[10]);
    c->r[8] = c->hi + 0x30;
    *B(dst + 13) = (uint8_t)c->r[8];
}

/* (panel, +88 the results): the training results panel for the side 0x08E75910's +53 picks (that
 * side's +784 record). On its first step (+5) the texts are built: the mode's two names (0x08A12550 by
 * +2, its byte into 0x08A12554 and 0x08A12564), the mode count (+6 + mode) and level (+4) into 0x08A12564 /
 * 0x08A12573, and five result rows (19 bytes each from 0x08A12582): the score (+2, '-' for above 0 else '+', and two
 * digits of its size) and the time (+12, as seconds.frames by 100). Each step its flash colour (+82,
 * 1..7, held at 2 from page 6 on or while +6 is 2) is advanced and the heading, the two counts and the rows
 * drawn (a row in white when its +12 matches its +22 best, else the mode's colour from
 * 0x08A125E1) (s0..s5 and ra kept at +32, 0x40 frame). */
SFA_FUNC(08840018, training_results) {
    frame_alloc(c, 0x40);
    frame_keep_s(c, 44, 3);
    set_s(c, 3, ARG(0));
    frame_keep_s(c, 48, 4);
    set_s(c, 4, *W(get_s(c, 3) + 88));
    ARG(1) = 0x08E75910u;
    set_reg(c, R_T2, *B(get_s(c, 3) + 5));
    ARG(0) = (uint32_t)S8(ARG(1) + 53);
    frame_keep_s(c, 32, 0);
    frame_keep_s(c, 40, 2);
    set_reg(c, R_T0, 0x08A10000u);
    frame_keep_s(c, 36, 1);
    set_reg(c, R_T1, ARG(0) & 1);
    ARG(2) = 0x64;
    set_s(c, 1, 0x08A12564u);
    set_s(c, 0, 0x08A12573u);
    set_s(c, 2, 0x08A12582u);
    ARG(3) = 2;
    frame_keep_s(c, 52, 5);
    frame_keep_ra(c, 56);
    ARG(0) = 0x08A10000u;
    set_s(c, 5, get_reg(c, R_T1) == 0 ? 0x092E4338u : 0x092E3EA0u);
    set_s(c, 5, *W(get_s(c, 5) + 784));
    if (get_reg(c, R_T2) == 0) {
        set_reg(c, R_T1, get_reg(c, R_T2) + 1);
        set_reg(c, R_T2, 1);
        *B(get_s(c, 3) + 5) = (uint8_t)get_reg(c, R_T1);
        *H(get_s(c, 3) + 82) = (uint16_t)get_reg(c, R_T2);
        set_reg(c, R_T2, 0x08A12550u);
        set_reg(c, R_T1, *B((uint32_t)S8(get_s(c, 5) + 2) + get_reg(c, R_T2) + 1));
        *B(ARG(0) + 9556) = (uint8_t)get_reg(c, R_T1);
        set_reg(c, R_T1, *B((uint32_t)S8(get_s(c, 5) + 2) + get_reg(c, R_T2) + 1));
        *B(get_reg(c, R_T0) + 9572) = (uint8_t)get_reg(c, R_T1);
        set_reg(c, R_T0, (uint32_t)S8(get_s(c, 5) + 2));
        set_reg(c, R_T0, *B(get_s(c, 5) + get_reg(c, R_T0) + 6));
        set_reg(c, R_T2, 0xA);
        set_reg(c, R_T0, (uint32_t)(int32_t)(int16_t)(get_reg(c, R_T0) & 0xFF));
        ARG(7) = 0x20;
        record_count(c, get_reg(c, R_T0), get_s(c, 1));
        record_count(c, *B(get_s(c, 5) + 4), get_s(c, 0));
        set_reg(c, R_T7, 0); set_reg(c, R_V1, 0x2B); set_reg(c, R_T4, 0x2D);
        set_reg(c, R_T6, get_s(c, 4)); set_reg(c, R_T5, get_s(c, 2));
        do {
            /* the score: sign and two digits */
            RETURN((uint32_t)S16(get_reg(c, R_T6) + 2));
            int pos = (int32_t)RESULT > 0;
            set_reg(c, R_T0, 0 - RESULT);
            if (!pos) {
                RETURN((uint32_t)(int32_t)(int16_t)get_reg(c, R_T0));
                DIV(c, RESULT, get_reg(c, R_T2));
                *B(get_reg(c, R_T5) + 10) = (uint8_t)get_reg(c, R_V1);
            } else {
                DIV(c, RESULT, get_reg(c, R_T2));
                *B(get_reg(c, R_T5) + 10) = (uint8_t)get_reg(c, R_T4);
            }
            set_reg(c, R_T1, (int32_t)RESULT < 10);
            set_reg(c, R_T0, c->hi + 0x30);
            if (get_reg(c, R_T1) != 0) {
                *B(get_reg(c, R_T5) + 11) = (uint8_t)get_reg(c, R_T3);
            } else {
                DIV(c, RESULT, get_reg(c, R_T2));
                set_reg(c, R_T1, c->lo + 0x30);
                *B(get_reg(c, R_T5) + 11) = (uint8_t)get_reg(c, R_T1);
            }
            *B(get_reg(c, R_T5) + 12) = (uint8_t)get_reg(c, R_T0);
            /* the time: seconds and hundredths */
            set_reg(c, R_T0, (uint32_t)S16(get_reg(c, R_T6) + 12));
            set_reg(c, R_T1, (int32_t)get_reg(c, R_T0) < 100);
            if (get_reg(c, R_T1) == 0) {
                DIV(c, get_reg(c, R_T0), ARG(2));
                ARG(5) = c->hi;
                DIV(c, get_reg(c, R_T0), ARG(2));
                set_reg(c, R_T0, (uint32_t)(int32_t)(int16_t)get_reg(c, R_T1));
                set_reg(c, R_T1, (int32_t)get_reg(c, R_T0) < 10);
                RETURN(c->lo);
                DIV(c, get_reg(c, R_T0), get_reg(c, R_T2));
                c->r[2] += 0x30;
                *B(get_reg(c, R_T5) + 15) = (uint8_t)RESULT;
                RETURN(c->hi + 0x30);
            } else {
                DIV(c, get_reg(c, R_T0), get_reg(c, R_T2));
                *B(get_reg(c, R_T5) + 15) = (uint8_t)get_reg(c, R_T3);
                set_reg(c, R_T1, (int32_t)get_reg(c, R_T0) < 10);
                RETURN(c->hi + 0x30);
            }
            int blank = 0;
            if (get_reg(c, R_T1) != 0) {
                set_reg(c, R_T1, (uint32_t)S16(get_reg(c, R_T6) + 12));
                set_reg(c, R_T1, (int32_t)get_reg(c, R_T1) < 10);
                blank = get_reg(c, R_T1) != 0;
            }
            if (blank) {
                *B(get_reg(c, R_T5) + 16) = (uint8_t)get_reg(c, R_T3);
            } else {
                DIV(c, get_reg(c, R_T0), get_reg(c, R_T2));
                set_reg(c, R_T0, c->lo + 0x30);
                *B(get_reg(c, R_T5) + 16) = (uint8_t)get_reg(c, R_T0);
            }
            *B(get_reg(c, R_T5) + 17) = (uint8_t)RESULT;
            set_reg(c, R_T7, get_reg(c, R_T7) + (1));
            set_reg(c, R_T6, get_reg(c, R_T6) + (2));
            set_reg(c, R_T0, (int32_t)get_reg(c, R_T7) < 5);
            set_reg(c, R_T5, get_reg(c, R_T5) + (0x13));
        } while (get_reg(c, R_T0) != 0);
    }
    /* the flash colour */
    ARG(2) = *H(ARG(1) + 8);
    ARG(2) = (int32_t)ARG(2) < 6;
    int hold = ARG(2) == 0;
    if (!hold) {
        ARG(1) = *H(ARG(1) + 6);
        hold = ARG(1) == ARG(3);
    }
    if (hold) {
        *H(get_s(c, 3) + 82) = (uint16_t)ARG(3);
    } else {
        ARG(1) = (uint32_t)S16(get_s(c, 3) + 82);
        ARG(2) = 8;
        ARG(1) += 1;
        ARG(3) = ARG(1) << 16;
        *H(get_s(c, 3) + 82) = (uint16_t)ARG(1);
        ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
        int wrap = ARG(1) == ARG(2);
        ARG(1) = 1;
        if (wrap) *H(get_s(c, 3) + 82) = (uint16_t)ARG(1);
    }
    /* the heading and counts */
    ARG(0) += 0x2554;
    ARG(1) = 1; ARG(2) = 0xD8; ARG(3) = 0x58; ARG(4) = 9;
    call(c, f_0880A6CC, 0x08840300u);
    ARG(1) = (uint32_t)S16(get_s(c, 3) + 82);
    ARG(0) = get_s(c, 1);
    set_reg(c, R_T0, ARG(1) & 0xFF);
    ARG(1) = 1; ARG(2) = 0x10; ARG(3) = 0x54;
    call(c, f_0880A6CC, 0x0884031Cu);
    set_reg(c, R_T0, (uint32_t)S16(get_s(c, 3) + 82) & 0xFF);
    ARG(0) = get_s(c, 0);
    ARG(1) = 1; ARG(2) = 0x10; ARG(3) = 0x64;
    call(c, f_0880A6CC, 0x08840338u);
    /* the rows */
    set_s(c, 1, get_s(c, 4));
    set_s(c, 0, get_s(c, 2));
    set_s(c, 3, 0);
    set_s(c, 2, 0x70);
    set_s(c, 4, 0x08A125E1u);
    do {
        ARG(1) = (uint32_t)S16(get_s(c, 1) + 12);
        ARG(2) = (uint32_t)S16(get_s(c, 1) + 22);
        ARG(0) = (uint32_t)(int32_t)(int16_t)get_s(c, 2);
        if (ARG(1) == ARG(2)) {
            ARG(3) = ARG(0);
            ARG(0) = get_s(c, 0); ARG(1) = 0; ARG(2) = 0xD8; ARG(4) = 3;
            call(c, f_0880A6CC, 0x0884037Cu);
        } else {
            ARG(1) = (uint32_t)S8(get_s(c, 5) + 2);
            ARG(3) = ARG(0);
            ARG(1) += get_s(c, 4);
            set_reg(c, R_T0, *B(ARG(1) + 1));
            ARG(0) = get_s(c, 0); ARG(1) = 0; ARG(2) = 0xD8;
            call(c, f_0880A6CC, 0x088403A4u);
        }
        set_s(c, 3, get_s(c, 3) + (1));
        set_s(c, 1, get_s(c, 1) + (2));
        set_s(c, 0, get_s(c, 0) + (0x13));
        ARG(0) = (int32_t)get_s(c, 3) < 5;
        set_s(c, 2, get_s(c, 2) + (8));
    } while (ARG(0) != 0);
    frame_take_s(c, 32, 0);
    frame_take_s(c, 36, 1);
    frame_take_s(c, 40, 2);
    frame_take_s(c, 44, 3);
    frame_take_s(c, 48, 4);
    frame_take_s(c, 52, 5);
    frame_take_ra(c, 56);
    frame_free(c, 0x40);
}

/* (): the game's page set to 3 (0x08E75910's +8) and 0x0880AABC. */
SFA_FUNC(0883D7B8, set_page_3) {
    frame_ra_in_at(c, 0x10, 0);
    ARG(1) = 0x08E75910u;
    ARG(0) = 3;
    *H(ARG(1) + 8) = (uint16_t)ARG(0);
    call(c, f_0880AABC, 0x0883D7D4u);
    frame_out_at(c, 0x10, 0);
}

/* (tail): the game's end of frame (0x0880B6CC), then the shared frame end 0x0883F170. */
SFA_FUNC(0883F168, end_of_frame_tail) {
    call(c, f_0880B6CC, 0x0883F170u);
    f_0883F170(c);
}

/* (credits): the credits started (+4 1, +40 / +1 clear) and their lines scrolled. */
SFA_FUNC(088D2948, credits_start) {
    frame_ra_in(c);
    ARG(1) = 1;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    *H(ARG(0) + 40) = 0;
    *B(ARG(0) + 1) = 0;
    call(c, f_088D2970, 0x088D2964u);
    frame_out(c);
}



void f_0880AABC(Cpu *c);
void f_08814574(Cpu *c);
void f_08816F5C(Cpu *c);
void f_08817834(Cpu *c);
void f_088221B8(Cpu *c);
void f_08822808(Cpu *c);
void f_08822934(Cpu *c);
void f_088229CC(Cpu *c);
void f_08822AA8(Cpu *c);
void f_08823304(Cpu *c);
void f_088325DC(Cpu *c);

/* fn () then back to the mode menu with the caller's two arguments. */
static void free_then_menu(Cpu *c, void (*fn)(Cpu *), uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(1);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = ARG(0);
    c->r[31] = b1; fn(c);
    ARG(0) = c->r[17]; ARG(1) = c->r[16];
    c->r[31] = b2; f_088325DC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (): the object system's six per-frame passes. */
SFA_FUNC(08821F14, objects_frame) {
    frame_ra_in_at(c, 0x10, 0);
    call(c, f_08822AA8, 0x08821F24u);
    call(c, f_08822808, 0x08821F2Cu);
    call(c, f_08822934, 0x08821F34u);
    call(c, f_088229CC, 0x08821F3Cu);
    call(c, f_08823304, 0x08821F44u);
    call(c, f_088221B8, 0x08821F4Cu);
    frame_out_at(c, 0x10, 0);
}

/* (state): its +1 counted on and 0x08817834 (0, 1). */
SFA_FUNC(0883D508, step_then_17834) {
    frame_ra_in(c);
    ARG(2) = (uint32_t)S8(ARG(0) + 1) + 1;
    ARG(1) = 1;
    *B(ARG(0) + 1) = (uint8_t)ARG(2);
    ARG(0) = 0; call(c, f_08817834, 0x0883D528u);
    frame_out(c);
}

/* (): the game's page (0x08E75910's +8) on by one and 0x0880AABC. */
SFA_FUNC(0883D7E0, page_next) {
    frame_ra_in_at(c, 0x10, 0);
    ARG(0) = 0x08E75910u;
    ARG(1) = *H(ARG(0) + 8);
    ARG(1) += 1;
    *H(ARG(0) + 8) = (uint16_t)ARG(1);
    call(c, f_0880AABC, 0x0883D800u);
    frame_out_at(c, 0x10, 0);
}

/* (): 0x08816F5C, then the sub-page (+10) set to 3 and 0x0880AABC. */
SFA_FUNC(0883E4CC, subpage_3) {
    frame_ra_in_at(c, 0x10, 0);
    call(c, f_08816F5C, 0x0883E4DCu);
    ARG(1) = 0x08E75910u;
    ARG(0) = 3;
    *H(ARG(1) + 10) = (uint16_t)ARG(0);
    call(c, f_0880AABC, 0x0883E4F0u);
    frame_out_at(c, 0x10, 0);
}

/* (): 0x08816F5C, then the sub-page (+10) on by one and 0x0880AABC. */
SFA_FUNC(0883E4FC, subpage_next) {
    frame_ra_in_at(c, 0x10, 0);
    call(c, f_08816F5C, 0x0883E50Cu);
    ARG(0) = 0x08E75910u;
    ARG(1) = *H(ARG(0) + 10) + 1;
    *H(ARG(0) + 10) = (uint16_t)ARG(1);
    call(c, f_0880AABC, 0x0883E524u);
    frame_out_at(c, 0x10, 0);
}

/* (game, state): slots 29..13 freed, then back to the mode menu. */
SFA_FUNC(0883C364, slots_free_to_menu) { free_then_menu(c, f_08814574, 0x0883C380u, 0x0883C38Cu); }



void f_0880B6CC(Cpu *c);
void f_0881A614(Cpu *c);
void f_08837690(Cpu *c);
void f_08887AFC(Cpu *c);

/* A screen's frame: its page handler (the table at tab by the screen's +off) called, then the four
 * shared passes. */
static void screen_frame(Cpu *c, uint32_t off, uint32_t tab, uint32_t back, void (*p1)(Cpu *), uint32_t b1,
                         void (*p2)(Cpu *), uint32_t b2, void (*p3)(Cpu *), uint32_t b3, uint32_t b4) {
    c->r[29] -= 0x20;
    ARG(2) = *H(ARG(0) + off) << 2;
    ARG(3) = tab;
    ARG(2) = *W(ARG(2) + ARG(3));
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = back; rt_call_indirect(c, ARG(2));
    c->r[31] = b1; p1(c);
    c->r[31] = b2; p2(c);
    c->r[31] = b3; p3(c);
    c->r[31] = b4; f_0880B6CC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (game): a menu screen's frame by its page (+8, handlers at 0x08A12368). */
SFA_FUNC(0883BD9C, menu_frame_a) {
    screen_frame(c, 8, 0x08A12368u, 0x0883BDC4u, f_08837690, 0x0883BDCCu, f_08887AFC, 0x0883BDD4u,
                 f_0881A614, 0x0883BDDCu, 0x0883BDE4u);
}

/* (game): a menu screen's frame by its page (+8, handlers at 0x08A12370). */
SFA_FUNC(0883C1A8, menu_frame_b) {
    screen_frame(c, 8, 0x08A12370u, 0x0883C1D0u, f_08837690, 0x0883C1D8u, f_08887AFC, 0x0883C1E0u,
                 f_0881A614, 0x0883C1E8u, 0x0883C1F0u);
}



void f_0880B6CC(Cpu *c);
void f_08837690(Cpu *c);
void f_0883771C(Cpu *c);
void f_08887AFC(Cpu *c);

/* (v): v kept at 0x08B01FAE, the sub-page handler (0x08E75910's +10, table at 0x08A123F0) called on
 * 0x08B01FA3, then the shared passes and the end of frame. */
SFA_FUNC(0883DF50, subpage_frame) {
    frame_ra_in(c);
    ARG(1) = 0x08B01FA3u;
    *B(ARG(1) + 11) = (uint8_t)ARG(0);
    ARG(0) = 0x08E75910u;
    ARG(0) = *H(ARG(0) + 10) << 2;
    ARG(2) = 0x08A123F0u;
    ARG(0) += ARG(2);
    ARG(2) = *W(ARG(0));
    ARG(0) = ARG(1);
    rt_call_indirect(c, ARG(2));
    call(c, f_08837690, 0x0883DF94u);
    call(c, f_08887AFC, 0x0883DF9Cu);
    call(c, f_0883771C, 0x0883DFA4u);
    call(c, f_0880B6CC, 0x0883DFACu);
    frame_out(c);
}



void f_0880A6CC(Cpu *c);
void f_0880ABD4(Cpu *c);
void f_08813770(Cpu *c);
void f_08814384(Cpu *c);
void f_08821F9C(Cpu *c);
void f_0883D4D4(Cpu *c);
void f_08874798(Cpu *c);

/* (fighter): 0 unless its data (+296)'s +1 is set; then 1 when 0x08874798 matches either list
 * (0x09510F28 or 0x09512008), else 0. */
SFA_FUNC(08874894, in_either_list) {
    gaddr o = frame_x_in(c);
    ARG(1) = *W(ARG(0) + 296);
    ARG(1) = *B(ARG(1) + 1);
    RETURN(0);
    if (ARG(1) != 0) {
        ARG(0) = 0x09510000u;
        ARG(1) = 0x09510F28u;
        ARG(0) = o; call(c, f_08874798, 0x088748C8u);
        int hit = RESULT != 0;
        ARG(0) = 0x09510000u;
        if (!hit) {
            ARG(1) = 0x09512008u;
            ARG(0) = o; call(c, f_08874798, 0x088748E0u);
        }
    }
    frame_s0_out(c);
}

/* (state): 0x08813770 and 0x08814384, then the state counted on (+0) with its fields cleared,
 * 0x08821F9C and 0x0880ABD4. */
SFA_FUNC(089DEED8, state_reset_next) {
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x10);
    *W(frame_at(c, 0)) = s0;
    frame_keep_ra(c, 4);
    s0 = set_s(c, 0, ARG(0));
    call(c, f_08813770, 0x089DEEECu);
    call(c, f_08814384, 0x089DEEF4u);
    ARG(0) = *H(s0);
    *H(s0 + 22) = 0;
    ARG(0) += 1;
    *H(s0) = (uint16_t)ARG(0);
    *H(s0 + 20) = 0;
    *H(s0 + 18) = 0;
    *H(s0 + 16) = 0;
    *H(s0 + 10) = 0;
    *H(s0 + 8) = 0;
    *H(s0 + 6) = 0;
    *H(s0 + 4) = 0;
    call(c, f_08821F9C, 0x089DEF24u);
    call(c, f_0880ABD4, 0x089DEF2Cu);
    s0 = set_s(c, 0, *W(frame_at(c, 0)));
    frame_take_ra(c, 4);
    frame_free(c, 0x10);
}

/* (state): the 0x089FE5E8 message (at 0x78, 5) from +1 2 on; first (+0 clear) the state set on,
 * after it 0x0883D4D4. */
SFA_FUNC(0883D470, message_then_d4d4) {
    frame_alloc(c, 0x30);
    ARG(1) = (uint32_t)S8(ARG(0) + 1);
    frame_keep_s(c, 32, 0);
    gaddr s0 = set_s(c, 0, ARG(0));
    ARG(0) = (int32_t)ARG(1) < 2;
    frame_keep_ra(c, 36);
    int early = ARG(0) != 0;
    ARG(0) = 0x08A00000u;
    if (!early) {
        ARG(1) = 2; ARG(2) = 0x78; ARG(3) = 5; c->r[8] = 0xB;
        ARG(0) = 0x089FE5E8u; call(c, f_0880A6CC, 0x0883D4A8u);
    }
    ARG(0) = (uint32_t)S8(s0);
    int started = ARG(0) != 0;
    ARG(0) += 1;
    if (!started) *B(s0) = (uint8_t)ARG(0);
    else { ARG(0) = s0; call(c, f_0883D4D4, 0x0883D4C4u); }
    frame_take_s(c, 32, 0);
    frame_take_ra(c, 36);
    frame_free(c, 0x30);
}



void f_0880B6CC(Cpu *c);
void f_08819CFC(Cpu *c);
void f_08837690(Cpu *c);
void f_088379B8(Cpu *c);
void f_08887AFC(Cpu *c);

/* (screen): its page handler (+6, table at 0x08A122C8); unless the page (+8) became 20, the shared
 * passes and the end of frame. */
SFA_FUNC(0883A754, screen_page_frame_b) {
    gaddr o = frame_x_in(c);
    ARG(0) = *H(o + 6) << 2;
    ARG(2) = 0x08A122C8u;
    ARG(0) += ARG(2);
    ARG(2) = *W(ARG(0));
    ARG(0) = o;
    rt_call_indirect(c, ARG(2));
    ARG(0) = *H(o + 8);
    ARG(1) = 0x14;
    if (ARG(0) != ARG(1)) {
        call(c, f_08837690, 0x0883A79Cu);
        call(c, f_088379B8, 0x0883A7A4u);
        call(c, f_08819CFC, 0x0883A7ACu);
        call(c, f_08887AFC, 0x0883A7B4u);
        call(c, f_0880B6CC, 0x0883A7BCu);
    }
    frame_s0_out(c);
}



void f_0880A6CC(Cpu *c);
void f_0883E0EC(Cpu *c);

/* (state): kinds 2 / 3 (+11) skip the 0x089FE5F8 message (drawn while +1 is set); first (+0 clear)
 * the state set on, after it 0x0883E0EC. */
SFA_FUNC(0883E074, message_then_e0ec) {
    frame_alloc(c, 0x30);
    frame_keep_s(c, 32, 0);
    gaddr s0 = set_s(c, 0, ARG(0));
    ARG(0) = (uint32_t)S8(s0 + 11);
    ARG(1) = 2;
    frame_keep_ra(c, 36);
    int k2 = ARG(0) == ARG(1);
    ARG(1) = 3;
    if (!k2 && ARG(0) != ARG(1)) {
        ARG(0) = (uint32_t)S8(s0 + 1);
        int none = ARG(0) == 0;
        ARG(0) = 0x08A00000u;
        if (!none) {
            ARG(1) = 2; ARG(2) = 0x78; ARG(3) = 5; c->r[8] = 0xB;
            ARG(0) = 0x089FE5F8u; call(c, f_0880A6CC, 0x0883E0C0u);
        }
    }
    ARG(0) = (uint32_t)S8(s0);
    int started = ARG(0) != 0;
    ARG(0) += 1;
    if (!started) *B(s0) = (uint8_t)ARG(0);
    else { ARG(0) = s0; call(c, f_0883E0EC, 0x0883E0DCu); }
    frame_take_s(c, 32, 0);
    frame_take_ra(c, 36);
    frame_free(c, 0x30);
}



void f_08821F9C(Cpu *c);
void f_0883D44C(Cpu *c);
void f_089E0B64(Cpu *c);

/* (state): unless 0x08E75910's +93 is set: 0x089E0B64 (0, 0, 0), 0x08E75C48's three halfwords -1,
 * 0x08821F9C, the game's +4 / +6 / +8 / +18 cleared and 0x0883D44C. */
SFA_FUNC(0883DA8C, game_reset_d44c) {
    frame_alloc(c, 0x20);
    frame_keep_s(c, 20, 1);
    gaddr s1 = set_s(c, 1, 0x08E75910u);
    ARG(1) = (uint32_t)S8(s1 + 93);
    frame_keep_s(c, 16, 0);
    frame_keep_ra(c, 24);
    gaddr s0 = set_s(c, 0, ARG(0));
    if (ARG(1) == 0) {
        ARG(0) = 0; ARG(1) = 0;
        ARG(2) = 0; call(c, f_089E0B64, 0x0883DAC0u);
        ARG(1) = 0x08E70000u;
        ARG(0) = 0xFFFFFFFFu;
        ARG(2) = ARG(1) + 0x5C48;
        *H(ARG(2) + 4) = (uint16_t)ARG(0);
        *H(ARG(2) + 2) = (uint16_t)ARG(0);
        *H(ARG(1) + 23624) = (uint16_t)ARG(0);
        call(c, f_08821F9C, 0x0883DADCu);
        *H(s1 + 4) = 0;
        *H(s1 + 6) = 0;
        *H(s1 + 8) = 0;
        *H(s1 + 18) = 0;
        ARG(0) = s0; call(c, f_0883D44C, 0x0883DAF4u);
    }
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_ra(c, 24);
    frame_free(c, 0x20);
}



void f_0880A6CC(Cpu *c);
void f_0880AA74(Cpu *c);
void f_0880B6CC(Cpu *c);
void f_088325DC(Cpu *c);
void f_0883B3D4(Cpu *c);
void f_0883B448(Cpu *c);
void f_0883B510(Cpu *c);
void f_0887C4CC(Cpu *c);
void f_08887AFC(Cpu *c);
void f_088D2B5C(Cpu *c);

/* (tail, s0 the menu, s1 the state, s2 the presses): on 0x100 the state's +159 cleared, the page
 * (+4) on and sound 0x2F; then the 0x089FE160 message (0x40, 5), 0x08887AFC, the end of frame and
 * 0x088D2B5C; s0..s6 and ra restored from the 0x40 frame. */
SFA_FUNC(08830718, menu_back_tail) {
    ARG(0) = c->r[18] & 0x100;
    int back = ARG(0) != 0;
    ARG(0) = 0x08A00000u;
    if (back) {
        *B(c->r[17] + 159) = 0;
        ARG(1) = *H(c->r[16] + 4);
        ARG(0) = 0;
        ARG(1) += 1;
        *H(c->r[16] + 4) = (uint16_t)ARG(1);
        ARG(1) = 0x2F;
        ARG(2) = 0xC0; call(c, f_0887C4CC, 0x08830744u);
    }
    ARG(1) = 2; ARG(2) = 0x40; ARG(3) = 5; c->r[8] = 0xB;
    ARG(0) = 0x089FE160u; call(c, f_0880A6CC, 0x08830760u);
    call(c, f_08887AFC, 0x08830768u);
    call(c, f_0880B6CC, 0x08830770u);
    call(c, f_088D2B5C, 0x08830778u);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[19] = *W(c->r[29] + 44);
    c->r[20] = *W(c->r[29] + 48);
    c->r[21] = *W(c->r[29] + 52);
    c->r[22] = *W(c->r[29] + 56);
    c->r[31] = *W(c->r[29] + 60);
    c->r[29] += 0x40;
}

/* (game, side): in mode 3 with the side's +150 clear 0x0883B3D4, the page (+8) on with +16 30 and
 * sound 0x3D; otherwise 0x0883B448, 0x0883B510 and page 9 (+10 cleared). */
SFA_FUNC(0883A86C, mode3_page) {
    gaddr o = frame_x_in(c);
    ARG(2) = (uint32_t)S8(ARG(0) + 114);
    ARG(3) = 3;
    int go = 0;
    if (ARG(2) == ARG(3)) {
        ARG(0) = (uint32_t)S8(ARG(1) + 150);
        go = ARG(0) == 0;
    }
    if (go) {
        call(c, f_0883B3D4, 0x0883A89Cu);
        ARG(0) = *H(o + 8);
        ARG(1) = 0x1E;
        *H(o + 16) = (uint16_t)ARG(1);
        ARG(0) += 1;
        *H(o + 8) = (uint16_t)ARG(0);
        ARG(0) = 0; ARG(1) = 0x3D;
        ARG(2) = 0xC0; call(c, f_0887C4CC, 0x0883A8C0u);
    } else {
        call(c, f_0883B448, 0x0883A8D0u);
        call(c, f_0883B510, 0x0883A8D8u);
        ARG(0) = 9;
        *H(o + 8) = (uint16_t)ARG(0);
        *H(o + 10) = 0;
    }
    frame_s0_out(c);
}

/* (game, state): unless +93 is set: modes 7 / 18 (+114) clear the game's fields and go back to the
 * mode menu (game, state); others set page 8 (+4) and 0x0880AA74. */
SFA_FUNC(088D210C, mode_end_or_page8) {
    frame_ra_in(c);
    ARG(2) = ARG(1);
    ARG(3) = (uint32_t)S8(ARG(0) + 93);
    ARG(1) = ARG(0);
    ARG(0) = ARG(2);
    if (ARG(3) == 0) {
        ARG(2) = (uint32_t)S8(ARG(1) + 114);
        ARG(3) = 7;
        int k = ARG(2) == ARG(3);
        ARG(3) = 0x12;
        if (k || ARG(2) == ARG(3)) {
            *H(ARG(1) + 4) = 0;
            *H(ARG(1) + 6) = 0;
            *H(ARG(1) + 8) = 0;
            *H(ARG(1) + 22) = 0;
            *H(ARG(1) + 20) = 0;
            ARG(2) = ARG(0);
            *H(ARG(1) + 18) = 0;
            *H(ARG(1) + 16) = 0;
            ARG(0) = ARG(1);
            ARG(1) = ARG(2);
            call(c, f_088325DC, 0x088D216Cu);
        } else {
            ARG(0) = 8;
            *H(ARG(1) + 4) = (uint16_t)ARG(0);
            call(c, f_0880AA74, 0x088D2180u);
        }
    }
    frame_out(c);
}



void f_08814320(Cpu *c);
void f_0881781C(Cpu *c);
void f_08821F58(Cpu *c);
void f_08821F9C(Cpu *c);
void f_0883B498(Cpu *c);
void f_0883B4F0(Cpu *c);
void f_0883E04C(Cpu *c);
void f_0887C4CC(Cpu *c);
void f_089E0B64(Cpu *c);

/* (menu): its +16 countdown; at 0 sound 0x3D and 0x0883B498 (or 0x0883B4F0 with 0x09517DFC set),
 * then the page (+8) on. */
SFA_FUNC(0883AAE8, countdown_page) {
    gaddr o = frame_x_in(c);
    ARG(1) = (uint32_t)S16(ARG(0) + 16);
    ARG(1) -= 1;
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 16) = (uint16_t)ARG(1);
    ARG(0) = (uint32_t)((int32_t)ARG(2) >> 16);
    int wait = ARG(0) != 0;
    ARG(0) = 0;
    if (!wait) {
        ARG(1) = 0x3D;
        ARG(2) = 0xC0; call(c, f_0887C4CC, 0x0883AB20u);
        ARG(0) = (uint32_t)S8(0x09517A78u + 900);
        if (ARG(0) == 0) { call(c, f_0883B498, 0x0883AB3Cu); }
        else { call(c, f_0883B4F0, 0x0883AB50u); }
        ARG(0) = *H(o + 8) + 1;
        *H(o + 8) = (uint16_t)ARG(0);
    }
    frame_s0_out(c);
}

/* (obj, other): its +18 countdown; when it runs out its fields (+2..+22, +72, +69) cleared, the
 * other's +15 / +81 cleared, +43 set, 0x08821F9C (other) and 0x08814320. */
SFA_FUNC(0882B460, countdown_reset) {
    frame_ra_in_at(c, 0x10, 0);
    ARG(2) = (uint32_t)S16(ARG(0) + 18);
    ARG(3) = ARG(1);
    ARG(1) = ARG(2) - 1;
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    ARG(1) = ARG(0);
    ARG(2) = (uint32_t)((int32_t)ARG(2) >> 16);
    ARG(0) = ARG(3);
    if ((int32_t)ARG(2) < 0) {
        *H(ARG(1) + 2) = 0;
        *H(ARG(1) + 22) = 0;
        *H(ARG(1) + 20) = 0;
        *H(ARG(1) + 18) = 0;
        *H(ARG(1) + 16) = 0;
        *H(ARG(1) + 14) = 0;
        *H(ARG(1) + 10) = 0;
        *H(ARG(1) + 8) = 0;
        *H(ARG(1) + 6) = 0;
        *H(ARG(1) + 4) = 0;
        *B(ARG(0) + 15) = 0;
        *B(ARG(1) + 72) = 0;
        *B(ARG(0) + 81) = 0;
        *B(ARG(1) + 69) = 0;
        ARG(0) = 1;
        *B(ARG(1) + 43) = (uint8_t)ARG(0);
        call(c, f_08821F9C, 0x0882B4D0u);
        call(c, f_08814320, 0x0882B4D8u);
    }
    frame_out_at(c, 0x10, 0);
}

/* (obj): by its +11: below 2 0x08821F9C and 0x089E0B64 (0xFF000080, 0xFF000080, 0xFF000010); 2 or
 * 3 0x08821F58; then 0x0881781C, the frame count (0x08E7591A) on and 0x0883E04C. */
SFA_FUNC(0883DFB8, by_11_frame) {
    gaddr o = frame_x_in(c);
    ARG(0) = (uint32_t)S8(o + 11);
    ARG(1) = (int32_t)ARG(0) < 2;
    int low = ARG(1) != 0;
    ARG(1) = 2;
    if (low) {
        call(c, f_08821F9C, 0x0883DFE0u);
        ARG(0) = 0xFF000080u;
        ARG(2) = 0xFF000010u;
        ARG(1) = ARG(0);
        call(c, f_089E0B64, 0x0883DFF8u);
    } else {
        int two = ARG(0) == ARG(1);
        ARG(1) = 3;
        if (two || ARG(0) == ARG(1)) { call(c, f_08821F58, 0x0883E018u); }
    }
    call(c, f_0881781C, 0x0883E020u);
    ARG(0) = 0x08E70000u;
    ARG(1) = ARG(0) + 0x5910;
    ARG(2) = *H(ARG(1) + 10) + 1;
    ARG(0) = o;
    *H(ARG(1) + 10) = (uint16_t)ARG(2);
    call(c, f_0883E04C, 0x0883E03Cu);
    frame_s0_out(c);
}



void f_0883E530(Cpu *c);
void f_0883E7F4(Cpu *c);
void f_0887C4CC(Cpu *c);

/* (tail, a0 the step, s0 the dialog): below 3 the step (+1) on with +2 cleared and 0x0883E530; at 3
 * the choice (+9) from 0x0883E7F4 (stack record, choice, 1): confirm (0x80) on 0 sound 0x2F and step
 * 5, else +2 cleared; back (0x100) clears +2; s0, s1 and ra restored from the 0x50 frame. */
SFA_FUNC(0883EF20, dialog_step_tail) {
    ARG(1) = (int32_t)ARG(0) < 3;
    int low = ARG(1) != 0;
    ARG(0) = (int32_t)ARG(0) < 4;
    if (low) {
        ARG(0) = (uint32_t)S8(c->r[16] + 1);
        *B(c->r[16] + 2) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 1) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; call(c, f_0883E530, 0x0883F0A8u);
    } else if (ARG(0) != 0) {
        ARG(1) = (uint32_t)S8(c->r[16] + 9);
        ARG(0) = c->r[29] + 0x10;
        ARG(2) = 1; call(c, f_0883E7F4, 0x0883F0BCu);
        ARG(0) = *W(c->r[29] + 28);
        ARG(1) = ARG(0) & 0x80;
        *B(c->r[16] + 9) = (uint8_t)RESULT;
        if (ARG(1) != 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 9);
            int other = ARG(0) != 0;
            ARG(0) = 0;
            if (other) *B(c->r[16] + 2) = 0;
            else {
                ARG(1) = 0x2F;
                ARG(2) = 0xC0; call(c, f_0887C4CC, 0x0883F0E4u);
                ARG(0) = 5;
                *B(c->r[16] + 1) = (uint8_t)ARG(0);
            }
        } else {
            ARG(0) &= 0x100;
            if (ARG(0) != 0) *B(c->r[16] + 2) = 0;
        }
    }
    c->r[16] = *W(c->r[29] + 60);
    c->r[17] = *W(c->r[29] + 64);
    c->r[31] = *W(c->r[29] + 68);
    c->r[29] += 0x50;
}



void f_08816F5C(Cpu *c);
void f_0882222C(Cpu *c);
void f_08822934(Cpu *c);
void f_08823304(Cpu *c);
void f_0887C6E4(Cpu *c);
void f_089E0B64(Cpu *c);

/* The game's exit step (0x08E75910, without +93): mode 14 0x08822934 / 0x08823304 / 0x0882222C and
 * +12 on; page 3 (+2) a cleared 0x089E0B64; else sound 0x108 and the same three with +18 / +10 / +6
 * cleared; then 0x08816F5C. */
SFA_FUNC(0883E640, game_exit_step) {
    frame_alloc(c, 0x20);
    frame_keep_s(c, 16, 0);
    gaddr s0 = set_s(c, 0, 0x08E75910u);
    ARG(0) = (uint32_t)S8(s0 + 93);
    frame_keep_ra(c, 20);
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(s0 + 114);
        ARG(1) = 0xE;
        if (ARG(0) == ARG(1)) {
            call(c, f_08822934, 0x0883E678u);
            call(c, f_08823304, 0x0883E680u);
            call(c, f_0882222C, 0x0883E688u);
            ARG(0) = (uint32_t)S16(s0 + 12) + 1;
            *H(s0 + 12) = (uint16_t)ARG(0);
            call(c, f_08816F5C, 0x0883E698u);
        } else {
            ARG(0) = *H(s0 + 2);
            ARG(1) = 3;
            if (ARG(0) == ARG(1)) {
                *H(s0 + 4) = 0;
                ARG(0) = 0; ARG(1) = 0;
                ARG(2) = 0; call(c, f_089E0B64, 0x0883E6C0u);
            } else {
                ARG(0) = 0x108; call(c, f_0887C6E4, 0x0883E6D0u);
                call(c, f_08822934, 0x0883E6D8u);
                call(c, f_08823304, 0x0883E6E0u);
                call(c, f_0882222C, 0x0883E6E8u);
                *H(s0 + 18) = 0;
                *H(s0 + 10) = 0;
                *H(s0 + 6) = 0;
            }
            call(c, f_08816F5C, 0x0883E6FCu);
        }
    }
    frame_take_s(c, 16, 0);
    frame_take_ra(c, 20);
    frame_free(c, 0x20);
}



void f_0880B6CC(Cpu *c);
void f_0881A614(Cpu *c);
void f_08822EAC(Cpu *c);
void f_08837690(Cpu *c);
void f_08887AFC(Cpu *c);

/* (menu): at page step 1 (+8) the step cleared, the page (+6) on, the nine 0x81 effects
 * (0..4, 7..10) and from page 4 step 1 again; then 0x08837690, 0x08887AFC, 0x0881A614 and the end of
 * frame. */
SFA_FUNC(0883BCC0, page_effects_81) {
    frame_open(c, 0x20, 16, 1, 20);
    ARG(1) = *H(ARG(0) + 8);
    ARG(2) = 1;
    gaddr s0 = set_s(c, 0, ARG(0));
    if (ARG(1) == ARG(2)) {
        ARG(0) = *H(s0 + 6);
        *H(s0 + 8) = 0;
        ARG(0) += 1;
        *H(s0 + 6) = (uint16_t)ARG(0);
        static const uint32_t ids[9] = { 0, 1, 2, 3, 4, 7, 8, 9, 10 };
        static const uint32_t rets[9] = { 0x0883BCF8u, 0x0883BD04u, 0x0883BD10u, 0x0883BD1Cu, 0x0883BD28u,
                                          0x0883BD34u, 0x0883BD40u, 0x0883BD4Cu, 0x0883BD58u };
        for (int i = 0; i < 9; i++) { ARG(0) = 0x81; ARG(1) = ids[i]; call(c, f_08822EAC, rets[i]); }
        ARG(0) = *H(s0 + 6);
        ARG(0) = (int32_t)ARG(0) < 4;
        int low = ARG(0) != 0;
        ARG(0) = 1;
        if (!low) *H(s0 + 8) = (uint16_t)ARG(0);
    }
    call(c, f_08837690, 0x0883BD74u);
    call(c, f_08887AFC, 0x0883BD7Cu);
    call(c, f_0881A614, 0x0883BD84u);
    call(c, f_0880B6CC, 0x0883BD8Cu);
    frame_close(c, 0x20, 16, 1, 20);
}



void f_08814260(Cpu *c);
void f_08816F5C(Cpu *c);
void f_08820EB4(Cpu *c);
void f_08821F9C(Cpu *c);
void f_0882222C(Cpu *c);
void f_08822934(Cpu *c);
void f_08823304(Cpu *c);
void f_08825588(Cpu *c);
void f_0882581C(Cpu *c);
void f_0883DA0C(Cpu *c);
void f_0883E04C(Cpu *c);
void f_0887C708(Cpu *c);
void f_089E0B64(Cpu *c);

/* (tail, s0 the side, s1 the game, s2 the pick): 0x0887C708 with +155 set and +63 clear; by the mode
 * (+114): 15, 7 with +79 5 or 16 with +159 3 0x08825588 and 0x092E1282 from the pick (7 for the even
 * side); 19 0x08825588 / 0x08820EB4 into it; then 0x0882581C (game, side); s0..s2 and ra restored. */
SFA_FUNC(08825740, mode_pick_tail) {
    ARG(0) = (uint32_t)S8(c->r[16] + 155);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 63);
        if (ARG(0) == 0) { call(c, f_0887C708, 0x08825760u); }
    }
    ARG(0) = (uint32_t)S8(c->r[17] + 114);
    ARG(1) = 0xF;
    int pick = ARG(0) == ARG(1);
    ARG(1) = 7;
    if (!pick) {
        int seven = ARG(0) == ARG(1);
        ARG(1) = 0x10;
        if (seven) {
            ARG(1) = (uint32_t)S8(c->r[16] + 79);
            ARG(2) = 5;
            pick = ARG(1) == ARG(2);
            ARG(1) = 0x10;
        }
        if (!pick) {
            int sixteen = ARG(0) == ARG(1);
            ARG(1) = 0x13;
            if (sixteen) {
                ARG(1) = (uint32_t)S8(c->r[16] + 159);
                ARG(2) = 3;
                pick = ARG(1) == ARG(2);
                ARG(1) = 0x13;
            }
        }
    }
    if (pick) {
        call(c, f_08825588, 0x088257ACu);
        ARG(0) = (uint32_t)S8(c->r[17] + 53);
        ARG(1) = 0x092E0000u;
        ARG(2) = ARG(0) & 1;
        ARG(0) = ARG(1) + 0x1228;
        if (ARG(2) != 0) *B(ARG(0) + 154) = (uint8_t)c->r[18];
        else { ARG(1) = 7; *B(ARG(0) + 154) = (uint8_t)ARG(1); }
        ARG(0) = c->r[17];
    } else {
        int nineteen = ARG(0) == ARG(1);
        ARG(0) = c->r[17];
        if (nineteen) {
            call(c, f_08825588, 0x088257E4u);
            call(c, f_08820EB4, 0x088257ECu);
            ARG(0) = 0x092E1228u;
            *B(ARG(0) + 154) = (uint8_t)RESULT;
            ARG(0) = c->r[17];
        }
    }
    ARG(1) = c->r[16]; call(c, f_0882581C, 0x08825804u);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (screen): the game's return step (0x08E75910, without +93): mode 14 0x08822934 / 0x08823304 /
 * 0x0882222C with page 1 (+6), 0x0883E04C and 0x08816F5C; page 3 (+2) a cleared 0x089E0B64; else the
 * same three with +6 / +10 / +18 cleared, 0x0883E04C and 0x08816F5C. */
SFA_FUNC(0883E70C, game_return_step) {
    frame_alloc(c, 0x20);
    frame_keep_s(c, 20, 1);
    gaddr s1 = set_s(c, 1, 0x08E75910u);
    ARG(1) = (uint32_t)S8(s1 + 93);
    frame_keep_s(c, 16, 0);
    frame_keep_ra(c, 24);
    gaddr s0 = set_s(c, 0, ARG(0));
    if (ARG(1) == 0) {
        ARG(0) = (uint32_t)S8(s1 + 114);
        ARG(1) = 0xE;
        if (ARG(0) == ARG(1)) {
            call(c, f_08822934, 0x0883E748u);
            call(c, f_08823304, 0x0883E750u);
            call(c, f_0882222C, 0x0883E758u);
            ARG(0) = 1;
            *H(s1 + 4) = 0;
            *H(s1 + 6) = (uint16_t)ARG(0);
            *H(s1 + 10) = 0;
            *H(s1 + 18) = 0;
            ARG(0) = s0; call(c, f_0883E04C, 0x0883E774u);
            call(c, f_08816F5C, 0x0883E77Cu);
        } else {
            ARG(0) = *H(s1 + 2);
            ARG(1) = 3;
            if (ARG(0) == ARG(1)) {
                *H(s1 + 4) = 0;
                ARG(0) = 0; ARG(1) = 0;
                ARG(2) = 0; call(c, f_089E0B64, 0x0883E7A4u);
            } else {
                call(c, f_08822934, 0x0883E7B4u);
                call(c, f_08823304, 0x0883E7BCu);
                call(c, f_0882222C, 0x0883E7C4u);
                *H(s1 + 6) = 0;
                *H(s1 + 10) = 0;
                *H(s1 + 18) = 0;
                ARG(0) = s0; call(c, f_0883E04C, 0x0883E7D8u);
                call(c, f_08816F5C, 0x0883E7E0u);
            }
        }
    }
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_ra(c, 24);
    frame_free(c, 0x20);
}

/* The new game's side records reset: the active one (0x09358528, or 0x0935887C for an odd
 * 0x08E75945) cleared for 0x354 bytes; unless +93 is set the screen cleared (0x089E0B64), the camera
 * (0x08E75C48..) -1, 0x08814260, 0x08821F9C, 0x0883DA0C, page 3 (+4) with its fields cleared and
 * 0x08816F5C. */
SFA_FUNC(0883D93C, new_game_reset) {
    frame_alloc(c, 0x20);
    frame_keep_s(c, 16, 0);
    gaddr s0 = set_s(c, 0, 0x08E75910u);
    ARG(0) = (uint32_t)S8(s0 + 53);
    ARG(2) = 0x09360000u;
    ARG(3) = ARG(0) & 1;
    ARG(1) = 1;
    ARG(0) = ARG(2) + 0xFFFF8410u;
    frame_keep_ra(c, 20);
    if (ARG(3) != 0) ARG(1) = 0;
    if (ARG(1) != 0) ARG(0) += 0x118;
    else ARG(0) += 0x46C;
    ARG(1) = 0;
    do {
        *B(ARG(0)) = 0;
        ARG(1) += 1;
        ARG(2) = ARG(1) < 0x354u;
        ARG(0) += 1;
    } while (ARG(2) != 0);
    ARG(0) = (uint32_t)S8(s0 + 93);
    int skip = ARG(0) != 0;
    ARG(0) = 0;
    if (!skip) {
        ARG(1) = 0;
        ARG(2) = 0; call(c, f_089E0B64, 0x0883D9ACu);
        ARG(1) = 0x08E70000u;
        ARG(0) = 0xFFFFFFFFu;
        ARG(2) = ARG(1) + 0x5C48;
        *H(ARG(2) + 4) = (uint16_t)ARG(0);
        *H(ARG(2) + 2) = (uint16_t)ARG(0);
        *H(ARG(1) + 23624) = (uint16_t)ARG(0);
        call(c, f_08814260, 0x0883D9C8u);
        call(c, f_08821F9C, 0x0883D9D0u);
        call(c, f_0883DA0C, 0x0883D9D8u);
        ARG(0) = 3;
        *H(s0 + 4) = (uint16_t)ARG(0);
        *H(s0 + 22) = 0;
        *H(s0 + 20) = 0;
        *H(s0 + 18) = 0;
        *H(s0 + 16) = 0;
        *H(s0 + 8) = 0;
        *H(s0 + 6) = 0;
        call(c, f_08816F5C, 0x0883D9FCu);
    }
    frame_take_s(c, 16, 0);
    frame_take_ra(c, 20);
    frame_free(c, 0x20);
}



void f_08809BE4(Cpu *c);
void f_0880AA74(Cpu *c);
void f_0883E1EC(Cpu *c);
void f_0887C4CC(Cpu *c);

/* (menu): the presses of the chosen pad (0x08E75BAC, or 0x08E75BD8 for an even 0x08E75945): left /
 * right flip the choice (+10) with sound 0x38; confirm (0x80) sound 0x39 after 0x08809BE4 (30) and
 * the choice's step (0x0880AA74 with +8 on, or 0x0883E1EC with +6 on and +18 30). */
SFA_FUNC(0883AFF4, yes_no_pick) {
    frame_alloc(c, 0x20);
    ARG(1) = (uint32_t)S8(ARG(0) + 53);
    frame_keep_s(c, 20, 1);
    gaddr s1 = set_s(c, 1, 0x08E70000u);
    ARG(1) &= 1;
    s1 = set_s(c, 1, s1 + (0x5BA0));
    frame_keep_s(c, 16, 0);
    frame_keep_ra(c, 24);
    gaddr s0 = set_s(c, 0, ARG(0));
    if (ARG(1) != 0) s1 = set_s(c, 1, *W(s1 + 12) & 0xFFFF);
    else s1 = set_s(c, 1, *W(s1 + 56) & 0xFFFF);
    ARG(0) = s1 & 3;
    int lr = ARG(0) != 0;
    ARG(0) = s1 & 0x80;
    if (lr) {
        ARG(0) = 0; ARG(1) = 0x38;
        ARG(2) = 0xC0; call(c, f_0887C4CC, 0x0883B04Cu);
        ARG(0) = *H(s0 + 10) ^ 1;
        *H(s0 + 10) = (uint16_t)ARG(0);
        ARG(0) = s1 & 0x80;
    }
    if (ARG(0) != 0) {
        ARG(0) = 0x1E; call(c, f_08809BE4, 0x0883B06Cu);
        ARG(0) = 0; ARG(1) = 0x39;
        ARG(2) = 0xC0; call(c, f_0887C4CC, 0x0883B07Cu);
        ARG(0) = *H(s0 + 10);
        if (ARG(0) == 0) {
            call(c, f_0880AA74, 0x0883B090u);
            ARG(0) = *H(s0 + 8) + 1;
            *H(s0 + 8) = (uint16_t)ARG(0);
        } else {
            call(c, f_0883E1EC, 0x0883B0A8u);
            ARG(0) = *H(s0 + 6);
            ARG(1) = 0x1E;
            ARG(0) += 1;
            *H(s0 + 6) = (uint16_t)ARG(0);
            *H(s0 + 18) = (uint16_t)ARG(1);
        }
    }
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_ra(c, 24);
    frame_free(c, 0x20);
}



void f_0884095C(Cpu *c);

/* (obj): set up by its kind (+3): +148 3, +86 0x1D, +84 (kind - 5) * 2 + 7, +18 0xC0, +22 0x30 (0xD8
 * for kind 5); +160 by the 0x08E75910 count (below 4: 0 or 0x10 for kind 6; else 0xE0 or 0xF0 with
 * +5 and the count's +8 set and 0x0884095C); then +82 14 and +9 set. */
SFA_FUNC(08840624, kind_setup_160) {
    frame_alloc(c, 0x20);
    frame_keep_s(c, 16, 0);
    gaddr s0 = set_s(c, 0, ARG(0));
    ARG(3) = *B(s0 + 3);
    ARG(0) = 3;
    ARG(2) = ARG(3) - 5;
    *W(s0 + 148) = ARG(0);
    ARG(1) = 0x1D;
    ARG(0) = ARG(2) << 1;
    *H(s0 + 86) = (uint16_t)ARG(1);
    ARG(0) += 7;
    ARG(1) = 0xC0;
    *H(s0 + 84) = (uint16_t)ARG(0);
    *H(s0 + 18) = (uint16_t)ARG(1);
    frame_keep_s(c, 20, 1);
    ARG(2) = 0x30;
    c->r[8] = 5;
    ARG(0) = 6;
    ARG(1) = 0x08E75910u;
    gaddr s1 = set_s(c, 1, 1);
    frame_keep_ra(c, 24);
    if (ARG(3) == c->r[8]) ARG(2) = 0xD8;
    *H(s0 + 22) = (uint16_t)ARG(2);
    ARG(2) = *H(ARG(1) + 6);
    ARG(2) = (int32_t)ARG(2) < 4;
    if (ARG(2) != 0) {
        int other = ARG(3) != ARG(0);
        ARG(0) = 0x10;
        *B(s0 + 160) = other ? (uint8_t)ARG(0) : 0;
    } else {
        int other = ARG(3) != ARG(0);
        ARG(0) = 0xF0;
        if (!other) ARG(0) = 0xE0;
        *B(s0 + 160) = (uint8_t)ARG(0);
        *B(s0 + 5) = (uint8_t)s1;
        *H(ARG(1) + 8) = (uint16_t)s1;
        ARG(0) = s0; call(c, f_0884095C, 0x088406D8u);
    }
    ARG(0) = 0xE;
    *H(s0 + 82) = (uint16_t)ARG(0);
    *B(s0 + 9) = (uint8_t)s1;
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_ra(c, 24);
    frame_free(c, 0x20);
}



void f_088397B0(Cpu *c);
void f_0883B448(Cpu *c);
void f_0883B498(Cpu *c);
void f_0883B4F0(Cpu *c);
void f_0883CE48(Cpu *c);
void f_0887C4CC(Cpu *c);

/* (obj): its +16 wait; at the end 0x0887C4CC (0, 0x3D, 0xC0) and 0x088397B0 for the side picked by
 * +53 bit 0, its result into 0x08B01F61: set (not -1) 0x0883B448, +16 30 and the step (+8) on; else
 * by 0x09517DFC 0x0883B498 or 0x0883B4F0 and step 5. */
SFA_FUNC(0883A9FC, wait_side_b448) {
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x20);
    ARG(1) = (uint32_t)S16(ARG(0) + 16);
    frame_keep_s(c, 16, 0);
    ARG(1) -= 1;
    s0 = set_s(c, 0, ARG(0));
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 16) = (uint16_t)ARG(1);
    ARG(0) = (uint32_t)((int32_t)ARG(2) >> 16);
    frame_keep_s(c, 20, 1);
    frame_keep_ra(c, 24);
    if (ARG(0) != 0) goto done;
    ARG(0) = (uint32_t)S8(s0 + 53) & 1;
    ARG(0) = ARG(0) != 0 ? 0x092E3EA0u : 0x092E4338u;
    s1 = set_s(c, 1, ARG(0));
    ARG(0) = 0;
    ARG(1) = 0x3D; ARG(2) = 0xC0; call(c, f_0887C4CC, 0x0883AA60u);
    ARG(0) = s1; call(c, f_088397B0, 0x0883AA68u);
    ARG(0) = 0x08B01F60u;
    *B(ARG(0) + 1) = (uint8_t)RESULT;
    ARG(0) = (uint32_t)S8(ARG(0) + 1);
    ARG(1) = 0xFFFFFFFFu;
    {
        int none = ARG(0) == ARG(1);
        ARG(0) = 0x09510000u;
        if (!none) {
            call(c, f_0883B448, 0x0883AA8Cu);
            ARG(0) = *H(s0 + 8);
            ARG(1) = 0x1E;
            *H(s0 + 16) = (uint16_t)ARG(1);
            ARG(0) += 1;
            *H(s0 + 8) = (uint16_t)ARG(0);
            goto done;
        }
    }
    ARG(0) = 0x09517A78u;
    ARG(0) = (uint32_t)S8(ARG(0) + 900);
    if (ARG(0) == 0) { call(c, f_0883B498, 0x0883AABCu); }
    else { call(c, f_0883B4F0, 0x0883AACCu); }
    ARG(0) = 5;
    *H(s0 + 8) = (uint16_t)ARG(0);
done:
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_ra(c, 24);
    frame_free(c, 0x20);
}

/* (a, b): b's +2 from a's +24 less 1, copied to the side's (by 0x08E75945 bit 0) +386; then the
 * side's +338 stepped round (negative: 4 -> 0x12, 6 -> 0x14, 0x13 -> 0x11; else 0x12 -> 4, 0x14 ->
 * 6) into its +448/+338 and b's +1; then 0x0883CE48 (b). */
SFA_FUNC(0883CD5C, side_cycle_ce48) {
    frame_ra_in(c);
    ARG(2) = 0x08E75910u;
    ARG(2) = (uint32_t)S8(ARG(2) + 53);
    ARG(2) &= 1;
    ARG(2) = ARG(2) != 0 ? 0x092E3EA0u : 0x092E4338u;
    ARG(0) = (uint32_t)S8(ARG(0) + 24) - 1;
    *B(ARG(1) + 2) = (uint8_t)ARG(0);
    ARG(3) = (uint32_t)S8(ARG(1) + 2);
    ARG(0) = (uint32_t)S8(ARG(2) + 338);
    *B(ARG(2) + 386) = (uint8_t)ARG(3);
    ARG(3) = (uint32_t)S8(ARG(2) + 386);
    int st = 0;
    uint32_t v = 0;
    if ((int32_t)ARG(3) < 0) {
        ARG(3) = 6;
        if (ARG(0) == 4) { st = 1; v = 0x12; }
        else {
            ARG(3) = 0x13;
            if (ARG(0) == 6) { st = 1; v = 0x14; }
            else {
                int ne = ARG(0) != 0x13;
                ARG(0) = 0x11;
                if (!ne) { st = 1; v = 0x11; }
            }
        }
    } else {
        ARG(3) = 0x14;
        if (ARG(0) == 0x12) { st = 1; v = 4; }
        else {
            int ne = ARG(0) != 0x14;
            ARG(0) = 6;
            if (!ne) { st = 1; v = 6; }
        }
    }
    if (st) {
        ARG(0) = v;
        *B(ARG(2) + 448) = (uint8_t)v;
        *B(ARG(2) + 338) = (uint8_t)v;
        *B(ARG(1) + 1) = (uint8_t)v;
    }
    ARG(0) = ARG(1); call(c, f_0883CE48, 0x0883CE3Cu);
    frame_out(c);
}



void f_088397B0(Cpu *c);
void f_0883B3F4(Cpu *c);
void f_0883B448(Cpu *c);
void f_0883B498(Cpu *c);
void f_0883B4F0(Cpu *c);
void f_0887C4CC(Cpu *c);

/* (obj): its +16 wait; at the end 0x0887C4CC (0, 0x3D, 0xC0) and with 0x08B01F60 set 0x0883B3F4,
 * +16 30 and the step (+8) on; else 0x088397B0 for the side by +53 bit 0 into 0x08B01F61: set
 * 0x0883B448 with +16 30 and step 4, -1 by 0x09517DFC 0x0883B498 or 0x0883B4F0 and step 5. */
SFA_FUNC(0883A8F4, wait_side_b3f4) {
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x20);
    ARG(1) = (uint32_t)S16(ARG(0) + 16) - 1;
    frame_keep_s(c, 16, 0);
    s0 = set_s(c, 0, ARG(0));
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 16) = (uint16_t)ARG(1);
    ARG(0) = (uint32_t)((int32_t)ARG(2) >> 16);
    frame_keep_s(c, 20, 1);
    frame_keep_ra(c, 24);
    {
        int wait = ARG(0) != 0;
        ARG(0) = 0;
        if (wait) goto done;
    }
    ARG(1) = 0x3D; ARG(2) = 0xC0; call(c, f_0887C4CC, 0x0883A930u);
    s1 = set_s(c, 1, 0x08B00000u);
    ARG(0) = (uint32_t)S8(s1 + 8032);
    if (ARG(0) != 0) {
        call(c, f_0883B3F4, 0x0883A948u);
        ARG(0) = *H(s0 + 8);
        ARG(1) = 0x1E;
        *H(s0 + 16) = (uint16_t)ARG(1);
        ARG(0) += 1;
        *H(s0 + 8) = (uint16_t)ARG(0);
        goto done;
    }
    ARG(0) = (uint32_t)S8(s0 + 53) & 1;
    ARG(0) = ARG(0) != 0 ? 0x092E3EA0u : 0x092E4338u;
    call(c, f_088397B0, 0x0883A984u);
    ARG(0) = s1 + 0x1F60;
    *B(ARG(0) + 1) = (uint8_t)RESULT;
    ARG(0) = (uint32_t)S8(ARG(0) + 1);
    ARG(1) = 0xFFFFFFFFu;
    {
        int none = ARG(0) == ARG(1);
        ARG(0) = 0x09510000u;
        if (!none) {
            call(c, f_0883B448, 0x0883A9A4u);
            ARG(0) = 0x1E;
            ARG(1) = 4;
            *H(s0 + 16) = (uint16_t)ARG(0);
            *H(s0 + 8) = (uint16_t)ARG(1);
            goto done;
        }
    }
    ARG(0) = (uint32_t)S8(0x09517A78u + 900);
    if (ARG(0) == 0) { call(c, f_0883B498, 0x0883A9D0u); }
    else { call(c, f_0883B4F0, 0x0883A9E0u); }
    ARG(0) = 5;
    *H(s0 + 8) = (uint16_t)ARG(0);
done:
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_ra(c, 24);
    frame_free(c, 0x20);
}



void f_08809BE4(Cpu *c);
void f_08823338(Cpu *c);
void f_088325DC(Cpu *c);
void f_088392E4(Cpu *c);
void f_0883B510(Cpu *c);
void f_0887C4CC(Cpu *c);

/* (a, b): the two score entries (0x09358528/0x0935887C) reset by 0x088392E4 and hung on the sides'
 * +784; then with a's +18 clear the side's (by +53 bit 0) entry flagged when 0x08B01F59 is 0 or 1,
 * else (or with +18 set) 0x088325DC (a, b); a's step (+4) on and its timers cleared. */
SFA_FUNC(0883A5D0, score_entries_reset) {
    frame_alloc(c, 0x30);
    frame_keep_s(c, 20, 1);
    gaddr s1 = set_s(c, 1, ARG(0));
    frame_keep_s(c, 24, 2);
    gaddr s2 = set_s(c, 2, 0x09358410u);
    frame_keep_s(c, 16, 0);
    frame_keep_s(c, 28, 3);
    gaddr s3 = set_s(c, 3, s2 + 0x118);
    gaddr s0 = set_s(c, 0, ARG(1));
    frame_keep_ra(c, 32);
    ARG(0) = s3; call(c, f_088392E4, 0x0883A604u);
    s2 = set_s(c, 2, s2 + (0x46C));
    ARG(0) = s2; call(c, f_088392E4, 0x0883A610u);
    ARG(1) = 0x092E3EA0u;
    *W(ARG(1) + 784) = s3;
    ARG(0) = 0x092E4338u;
    *W(ARG(0) + 784) = s2;
    ARG(2) = (uint32_t)S8(s1 + 53) & 1;
    ARG(0) = ARG(2) == 0 ? *W(ARG(0) + 784) : *W(ARG(1) + 784);
    ARG(1) = (uint32_t)S16(s1 + 18);
    {
        int set = ARG(1) != 0;
        ARG(1) = 0x08B00000u;
        if (set) {
            ARG(0) = s1;
            ARG(1) = s0; call(c, f_088325DC, 0x0883A6A4u);
        } else {
            ARG(2) = *B(ARG(1) + 0x1F58 + 1);
            int some = ARG(2) != 0;
            ARG(1) = 1;
            if (!some || ARG(2) == ARG(1)) *B(ARG(0)) = (uint8_t)ARG(1);
            else {
                ARG(0) = s1;
                ARG(1) = s0; call(c, f_088325DC, 0x0883A68Cu);
            }
        }
    }
    ARG(0) = *H(s1 + 4) + 1;
    *H(s1 + 4) = (uint16_t)ARG(0);
    *H(s1 + 22) = 0;
    *H(s1 + 20) = 0;
    *H(s1 + 18) = 0;
    *H(s1 + 8) = 0;
    *H(s1 + 6) = 0;
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_s(c, 24, 2);
    frame_take_s(c, 28, 3);
    frame_take_ra(c, 32);
    frame_free(c, 0x30);
}

/* (obj): on its side's (by +53 bit 0) button 0x80 0x0887C4CC (0, 0x39, 0xC0) and: with 0x08B01F61
 * set 0x0883B510 and step 9; else by 0x09517DFC the three 0x08823338 (0x16, 4..2) slots and the step
 * (+8) on, or 0x08809BE4 (30), +6 on and +18 30. */
SFA_FUNC(0883AB6C, confirm_side_b510) {
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x20);
    frame_keep_s(c, 16, 0);
    s0 = set_s(c, 0, ARG(0));
    ARG(0) = (uint32_t)S8(s0 + 53);
    ARG(1) = 0x08E70000u;
    ARG(2) = ARG(0) & 1;
    frame_keep_s(c, 20, 1);
    frame_keep_ra(c, 24);
    ARG(0) = 0x08E75BA0u;
    ARG(0) = (ARG(2) != 0 ? *W(ARG(0) + 12) : *W(ARG(0) + 56)) & 0xFFFF;
    ARG(0) &= 0x80;
    ARG(1) = 0x08B00000u;
    if (ARG(0) == 0) goto done;
    ARG(1) = (uint32_t)S8(0x08B01F60u + 1);
    ARG(0) = 0xFFFFFFFFu;
    {
        int none = ARG(1) == ARG(0);
        ARG(0) = 0x09510000u;
        if (!none) {
            ARG(0) = 0;
            ARG(1) = 0x39; ARG(2) = 0xC0; call(c, f_0887C4CC, 0x0883ABD8u);
            call(c, f_0883B510, 0x0883ABE0u);
            ARG(0) = 9;
            *H(s0 + 8) = (uint16_t)ARG(0);
            *H(s0 + 10) = 0;
            goto done;
        }
    }
    ARG(0) = (uint32_t)S8(0x09517A78u + 900);
    s1 = set_s(c, 1, 0x1E);
    if (ARG(0) == 0) {
        ARG(0) = 0;
        ARG(1) = 0x39; ARG(2) = 0xC0; call(c, f_0887C4CC, 0x0883AC10u);
        for (uint32_t i = 0; i < 3; i++) {
            ARG(0) = 0x16;
            ARG(1) = 4 - i; call(c, f_08823338, 0x0883AC1Cu + 12u * i);
        }
        ARG(0) = *H(s0 + 8);
        *H(s0 + 10) = 0;
        ARG(0) += 1;
        *H(s0 + 8) = (uint16_t)ARG(0);
    } else {
        ARG(0) = 0x1E; call(c, f_08809BE4, 0x0883AC50u);
        ARG(0) = 0;
        ARG(1) = 0x39; ARG(2) = 0xC0; call(c, f_0887C4CC, 0x0883AC60u);
        ARG(0) = *H(s0 + 6);
        *H(s0 + 8) = 0;
        ARG(0) += 1;
        *H(s0 + 6) = (uint16_t)ARG(0);
        *H(s0 + 18) = (uint16_t)s1;
    }
done:
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_ra(c, 24);
    frame_free(c, 0x20);
}



void f_08809BE4(Cpu *c);
void f_0880AA74(Cpu *c);
void f_0887C4CC(Cpu *c);

/* (obj): on its side's (+53 bit 0) pad: left/right 0x0887C4CC (0, 0x38, 0xC0) flips +10; button
 * 0x80 0x0887C4CC (0x39): with +10 clear the step (+8) on, else +6 on, +18 30, 0x08809BE4 (30)
 * and the 0x08B01F61 bit cleared in that side's score entry (+24 and +28). */
SFA_FUNC(0883ADA8, toggle_confirm_bits) {
    frame_alloc(c, 0x20);
    ARG(1) = (uint32_t)S8(ARG(0) + 53);
    frame_keep_s(c, 20, 1);
    gaddr s1 = set_s(c, 1, 0x08E75BA0u);
    ARG(1) &= 1;
    frame_keep_s(c, 16, 0);
    frame_keep_ra(c, 24);
    gaddr s0 = set_s(c, 0, ARG(0));
    s1 = set_s(c, 1, (ARG(1) != 0 ? *W(s1 + 12) : *W(s1 + 56)) & 0xFFFF);
    ARG(0) = s1 & 3;
    {
        int lr = ARG(0) != 0;
        ARG(0) = s1 & 0x80;
        if (lr) {
            ARG(0) = 0;
            ARG(1) = 0x38; ARG(2) = 0xC0; call(c, f_0887C4CC, 0x0883AE00u);
            ARG(0) = *H(s0 + 10) ^ 1;
            *H(s0 + 10) = (uint16_t)ARG(0);
            ARG(0) = s1 & 0x80;
        }
    }
    {
        int press = ARG(0) != 0;
        ARG(0) = 0;
        if (!press) goto done;
    }
    ARG(1) = 0x39; ARG(2) = 0xC0; call(c, f_0887C4CC, 0x0883AE24u);
    ARG(0) = *H(s0 + 10);
    if (ARG(0) == 0) {
        ARG(0) = *H(s0 + 8);
        *H(s0 + 10) = 0;
        ARG(0) += 1;
        *H(s0 + 8) = (uint16_t)ARG(0);
        goto done;
    }
    ARG(0) = *H(s0 + 6);
    ARG(1) = 0x1E;
    ARG(0) += 1;
    *H(s0 + 6) = (uint16_t)ARG(0);
    *H(s0 + 18) = (uint16_t)ARG(1);
    ARG(0) = 0x1E; call(c, f_08809BE4, 0x0883AE5Cu);
    ARG(0) = (uint32_t)S8(s0 + 53) & 1;
    ARG(0) = ARG(0) != 0 ? 0x092E3EA0u : 0x092E4338u;
    ARG(0) = *W(ARG(0) + 784);
    ARG(2) = (uint32_t)S8(0x08B01F60u + 1);
    ARG(1) = 1u << (ARG(2) & 31);
    ARG(3) = 0xFFFFFFFFu;
    ARG(2) = *W(ARG(0) + 24);
    ARG(1) ^= ARG(3);
    ARG(1) = ARG(2) & ARG(1);
    *W(ARG(0) + 24) = ARG(1);
    *W(ARG(0) + 28) = ARG(1);
done:
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_ra(c, 24);
    frame_free(c, 0x20);
}

/* (a, b): on a's side pad: left/right 0x0887C4CC (0x38) flips +10; button 0x80 0x0887C4CC (0x39):
 * with +10 set the step (+8) on; else in mode 3 with b's +150 clear +6 on, +18 30 and 0x08809BE4
 * (30); in mode 3 otherwise +6 on, +18 30 and 0x0880AA74; other modes step 16. */
SFA_FUNC(0883AEC0, toggle_confirm_mode) {
    frame_alloc(c, 0x20);
    ARG(2) = (uint32_t)S8(ARG(0) + 53);
    frame_keep_s(c, 20, 1);
    frame_keep_s(c, 24, 2);
    gaddr s1 = set_s(c, 1, ARG(0));
    gaddr s2 = set_s(c, 2, 0x08E75BA0u);
    ARG(0) = ARG(2) & 1;
    frame_keep_s(c, 16, 0);
    frame_keep_ra(c, 28);
    gaddr s0 = set_s(c, 0, ARG(1));
    s2 = set_s(c, 2, (ARG(0) != 0 ? *W(s2 + 12) : *W(s2 + 56)) & 0xFFFF);
    ARG(0) = s2 & 3;
    {
        int lr = ARG(0) != 0;
        ARG(0) = s2 & 0x80;
        if (lr) {
            ARG(0) = 0;
            ARG(1) = 0x38; ARG(2) = 0xC0; call(c, f_0887C4CC, 0x0883AF20u);
            ARG(0) = *H(s1 + 10) ^ 1;
            *H(s1 + 10) = (uint16_t)ARG(0);
            ARG(0) = s2 & 0x80;
        }
    }
    {
        int press = ARG(0) != 0;
        ARG(0) = 0;
        if (!press) goto done;
    }
    ARG(1) = 0x39; ARG(2) = 0xC0; call(c, f_0887C4CC, 0x0883AF44u);
    ARG(0) = *H(s1 + 10);
    if (ARG(0) != 0) {
        ARG(0) = *H(s1 + 8);
        *H(s1 + 10) = 0;
        ARG(0) += 1;
        *H(s1 + 8) = (uint16_t)ARG(0);
        goto done;
    }
    ARG(1) = (uint32_t)S8(s1 + 114);
    ARG(0) = 3;
    if (ARG(1) == ARG(0)) {
        ARG(2) = (uint32_t)S8(s0 + 150);
        if (ARG(2) == 0) {
            ARG(0) = *H(s1 + 6);
            ARG(1) = 0x1E;
            ARG(0) += 1;
            *H(s1 + 6) = (uint16_t)ARG(0);
            *H(s1 + 18) = (uint16_t)ARG(1);
            ARG(0) = 0x1E; call(c, f_08809BE4, 0x0883AF88u);
            goto done;
        }
    }
    {
        int other = ARG(1) != ARG(0);
        ARG(0) = 0x10;
        if (!other) {
            ARG(0) = *H(s1 + 6);
            ARG(1) = 0x1E;
            ARG(0) += 1;
            *H(s1 + 6) = (uint16_t)ARG(0);
            *H(s1 + 18) = (uint16_t)ARG(1); call(c, f_0880AA74, 0x0883AFB0u);
            goto done;
        }
    }
    *H(s1 + 10) = 0;
    *H(s1 + 8) = (uint16_t)ARG(0);
done:
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_s(c, 24, 2);
    frame_take_ra(c, 28);
    frame_free(c, 0x20);
}



void f_0880AEA8(Cpu *c);
void f_08821F9C(Cpu *c);
void f_0883CE48(Cpu *c);
void f_0883CEC4(Cpu *c);

/* (code): the 0x0951CE28 score panel set up: for 0 the side's (by 0x08E75945 bit 0) score entry
 * (+29 0), for bit 7 the 0x09519588 entry by the low bits (852 each, +29 1), else the side's entry
 * (+29 2); timers cleared, +16 the entry, +24/+25 from it and 0x08E7598C, 0x0883CEC4,
 * 0x0883CE48, +30/+31 from it, 0x08821F9C and 0x0880AEA8 (0, 0x092D9E74 word, 0, 0, 0x12). */
SFA_FUNC(0883C730, score_panel_setup) {
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x30);
    frame_keep_s(c, 36, 1);
    s1 = set_s(c, 1, 0x0951CE28u);
    frame_keep_s(c, 32, 0);
    frame_keep_ra(c, 40);
    ARG(1) = 0x08E75910u;
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(ARG(1) + 53) & 1;
        ARG(0) = ARG(0) != 0 ? 0x092E3EA0u : 0x092E4338u;
        s0 = set_s(c, 0, *W(ARG(0) + 784));
        *B(s1 + 29) = 0;
    } else {
        ARG(2) = ARG(0) & 0x80;
        ARG(0) &= 0x7F;
        if (ARG(2) != 0) {
            ARG(2) = 0x354;
            int64_t m = (int64_t)(int32_t)ARG(0) * (int32_t)ARG(2);
            c->lo = (uint32_t)m;
            c->hi = (uint32_t)(m >> 32);
            ARG(0) = 1;
            *B(s1 + 29) = (uint8_t)ARG(0);
            s0 = set_s(c, 0, 0x09519588u);
            ARG(0) = c->lo;
            s0 = set_s(c, 0, ARG(0) + s0);
        } else {
            ARG(0) = (uint32_t)S8(ARG(1) + 53) & 1;
            ARG(0) = ARG(0) != 0 ? 0x092E3EA0u : 0x092E4338u;
            s0 = set_s(c, 0, *W(ARG(0) + 784));
            ARG(0) = 2;
            *B(s1 + 29) = (uint8_t)ARG(0);
        }
    }
    *H(s1 + 14) = 0;
    *H(s1 + 12) = 0;
    *H(s1 + 10) = 0;
    *H(s1 + 8) = 0;
    *H(s1 + 6) = 0;
    *H(s1 + 4) = 0;
    *H(s1 + 2) = 0;
    *H(s1) = 0;
    *W(s1 + 16) = s0;
    ARG(0) = (uint32_t)S8(s0 + 2) + 1;
    *B(s1 + 24) = (uint8_t)ARG(0);
    ARG(0) = *B(ARG(1) + 124);
    *B(s1 + 26) = 0;
    *B(s1 + 25) = (uint8_t)ARG(0);
    *B(s1 + 27) = 0;
    ARG(0) = s0;
    ARG(1) = s1; call(c, f_0883CEC4, 0x0883C830u);
    ARG(0) = s0; call(c, f_0883CE48, 0x0883C838u);
    ARG(0) = (uint32_t)S8(s0 + 58);
    *B(s1 + 30) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(s0 + 59);
    *B(s1 + 31) = (uint8_t)ARG(0); call(c, f_08821F9C, 0x0883C84Cu);
    ARG(0) = 0x092D9E00u;
    ARG(1) = *W(ARG(0) + 116);
    ARG(0) = 0;
    ARG(2) = 0;
    ARG(3) = 0;
    ARG(4) = 0x12; call(c, f_0880AEA8, 0x0883C86Cu);
    frame_take_s(c, 32, 0);
    frame_take_s(c, 36, 1);
    frame_take_ra(c, 40);
    frame_free(c, 0x30);
}



void f_08824AA0(Cpu *c);
void f_0887C6E4(Cpu *c);

/* (a, b): b's +79 locks the two partner slots (+413) and clears the 0x095179F0 pair; with the
 * 0x09517E24 list and the side (by a's +57 bit 0) not yet flagged (+411 bit 5) it is flagged and
 * the +415 slots cleared by b's +56 (0 both sides, 1..2 all three, 3 partner and both sides), a's
 * +8 step on, flags cleared and 0x0887C6E4 (0x10A, or 0x10B without its +8 word); else 0x08824AA0. */
SFA_FUNC(08825224, side_flag_slots) {
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1), t2 = get_reg(c, R_T2), t3 = get_reg(c, R_T3);
    frame_alloc(c, 0x20);
    ARG(2) = (uint32_t)S8(ARG(0) + 57);
    t2 = set_reg(c, R_T2, 0x09517A78u);
    t1 = set_reg(c, R_T1, 0x092E47D0u);
    ARG(2) &= 1;
    frame_keep_ra(c, 16);
    t0 = set_reg(c, R_T0, 0x092E4C68u);
    ARG(3) = ARG(2) != 0 ? 0x092E3EA0u : 0x092E4338u;
    ARG(2) = (uint32_t)S8(ARG(1) + 79);
    {
        int set = ARG(2) != 0;
        ARG(2) = 1;
        if (set) {
            *B(t1 + 413) = (uint8_t)ARG(2);
            *B(t0 + 413) = (uint8_t)ARG(2);
            ARG(2) = 0x095179E0u;
            *B(ARG(1) + 107) = 0;
            *H(ARG(2) + 18) = 0;
            *H(ARG(2) + 16) = 0;
        }
    }
    ARG(2) = *W(t2 + 940);
    if (ARG(2) == 0) goto other;
    ARG(2) = (uint32_t)S8(ARG(3) + 411);
    t3 = set_reg(c, R_T3, ARG(2) & 0x20);
    ARG(2) |= 0x20;
    if (t3 != 0) goto other;
    *B(ARG(3) + 411) = (uint8_t)ARG(2);
    ARG(2) = (uint32_t)S16(ARG(1) + 56);
    t3 = set_reg(c, R_T3, (int32_t)ARG(2) < 3);
    if ((int32_t)ARG(2) > 0) {
        int low = t3 != 0;
        ARG(2) = (int32_t)ARG(2) < 4;
        if (low) {
            ARG(2) = 0xFFFFFFFFu;
            *B(t0 + 415) = (uint8_t)ARG(2);
            *B(t1 + 415) = (uint8_t)ARG(2);
            *B(ARG(3) + 415) = (uint8_t)ARG(2);
        } else {
            int three = ARG(2) != 0;
            ARG(2) = 0xFFFFFFFFu;
            if (!three) { ARG(2) = *H(ARG(0) + 8); goto step; }
            *B(t1 + 415) = (uint8_t)ARG(2);
            ARG(3) = 0x092E4338u;
            *B(ARG(3) + 415) = (uint8_t)ARG(2);
            ARG(3) = 0x092E3EA0u;
            *B(ARG(3) + 415) = (uint8_t)ARG(2);
        }
    } else {
        int neg = (int32_t)ARG(2) < 0;
        ARG(3) = 0x092E0000u;
        if (!neg) {
            ARG(2) = 0xFFFFFFFFu;
            ARG(3) = 0x092E4338u;
            *B(ARG(3) + 415) = (uint8_t)ARG(2);
            ARG(3) = 0x092E3EA0u;
            *B(ARG(3) + 415) = (uint8_t)ARG(2);
        }
    }
    ARG(2) = *H(ARG(0) + 8);
step:
    *B(ARG(0) + 72) = 0;
    ARG(2) += 1;
    *H(ARG(0) + 8) = (uint16_t)ARG(2);
    *B(ARG(0) + 43) = 0;
    *B(ARG(1) + 15) = 0;
    *B(ARG(1) + 66) = 0;
    ARG(0) = *W(t2 + 940);
    ARG(0) = *W(ARG(0) + 8);
    if (ARG(0) != 0) { ARG(0) = 0x10A; call(c, f_0887C6E4, 0x08825380u); }
    else { ARG(0) = 0x10B; call(c, f_0887C6E4, 0x0882536Cu); }
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
    goto done;
other:
    call(c, f_08824AA0, 0x088252B0u);
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
done:
    frame_take_ra(c, 16);
    frame_free(c, 0x20);
}



void f_0880A39C(Cpu *c);
void f_0883F318(Cpu *c);
void f_0887C4CC(Cpu *c);

/* (a): the pad (as 08832DDC) copied to the stack; unless 0x08E75910's +93 is set: from a's +16 4
 * on 0x0883F318 (pad, +4, +16 - 4) moves +4, then the four 0x08B01FCC rows from +4 copied to
 * 0x09525840 (a half and three words each), and on a 0x8100 press 0x0887C4CC (0x2F), 0x0880A39C
 * and +10 on. */
SFA_FUNC(0883F184, row_table_scroll) {
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1), t2 = get_reg(c, R_T2);
    frame_alloc(c, 0x50);
    frame_keep_s(c, 64, 1);
    frame_keep_s(c, 60, 0);
    s0 = set_s(c, 0, ARG(0));
    s1 = set_s(c, 1, 0x08E75910u);
    ARG(0) = (uint32_t)S8(s1 + 53);
    ARG(1) = 0x08E70000u;
    ARG(2) = ARG(0) & 1;
    frame_keep_s(c, 68, 2);
    frame_keep_ra(c, 72);
    ARG(0) = ARG(2) != 0 ? 0x08E75BA0u : 0x08E75BCCu;
    {
        uint32_t w[11];
        for (int i = 0; i < 11; i++) w[i] = *W(ARG(0) + 4 * i);
        for (int i = 0; i < 11; i++) *W(frame_at(c, 16) + 4 * i) = w[i];
        ARG(2) = w[7];
        ARG(3) = w[8];
        ARG(0) = w[10];
    }
    ARG(1) = (uint32_t)S8(s1 + 93);
    if (ARG(1) != 0) goto out;
    ARG(0) = (uint32_t)S8(s0 + 16);
    ARG(1) = (int32_t)ARG(0) < 4;
    s2 = set_s(c, 2, 0x09525840u);
    if (ARG(1) == 0) {
        ARG(0) += 0xFFFFFFFCu;
        ARG(3) = frame_at(c, 0x10);
        ARG(2) = (uint32_t)(int32_t)(int8_t)ARG(0);
        ARG(1) = (uint32_t)S8(s0 + 4);
        ARG(0) = ARG(3); call(c, f_0883F318, 0x0883F250u);
        t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2);
        *B(s0 + 4) = (uint8_t)RESULT;
    }
    ARG(2) = s2;
    ARG(1) = 0;
    s2 = set_s(c, 2, s2 + (4));
    ARG(1) = 0x08B01FCCu;
    ARG(0) = 0;
    ARG(3) = ARG(1) + 4;
    for (;;) {
        t0 = set_reg(c, R_T0, (((uint32_t)S8(s0 + 4) + ARG(0)) << 4) + ARG(1));
        t0 = set_reg(c, R_T0, (uint32_t)S16(t0));
        *H(ARG(2)) = (uint16_t)t0;
        t0 = set_reg(c, R_T0, (((uint32_t)S8(s0 + 4) + ARG(0)) << 4) + ARG(3));
        t1 = set_reg(c, R_T1, *W(t0));
        t2 = set_reg(c, R_T2, *W(t0 + 4));
        t0 = set_reg(c, R_T0, *W(t0 + 8));
        *W(s2) = t1;
        *W(s2 + 4) = t2;
        *W(s2 + 8) = t0;
        ARG(0) += 1;
        ARG(2) += 0x10;
        t0 = set_reg(c, R_T0, (int32_t)ARG(0) < 4);
        s2 = set_s(c, 2, s2 + (0x10));
        if (t0 == 0) break;
    }
    ARG(0) = *W(frame_at(c, 28)) & 0x8100;
    {
        int none = ARG(0) == 0;
        ARG(0) = 0;
        if (none) goto out;
    }
    ARG(1) = 0x2F;
    ARG(2) = 0xC0; call(c, f_0887C4CC, 0x0883F2E4u);
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2);
    call(c, f_0880A39C, 0x0883F2ECu);
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2);
    ARG(0) = *H(s1 + 10) + 1;
    *H(s1 + 10) = (uint16_t)ARG(0);
out:
    frame_take_s(c, 60, 0);
    frame_take_s(c, 64, 1);
    frame_take_s(c, 68, 2);
    frame_take_ra(c, 72);
    frame_free(c, 0x50);
}



void f_0883D80C(Cpu *c);
void f_0883DB08(Cpu *c);
void f_0887C4CC(Cpu *c);

/* (a): the pad copied to the stack; 0x0883DB08 (pad, +5, 6) moves +5; the four 0x354-byte
 * records picked by the 0x08A12388 row at +5 (from 0x09517E38) copied to 0x09524AF0; a confirm
 * with 0x09524AF0 set and its +58 clear 0x0887C4CC (0x39), 0x0883D80C and +1 6, a cancel
 * 0x0887C4CC (0x2F) and +1 5. */
SFA_FUNC(0883D600, record_pick_copy) {
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1), t2 = get_reg(c, R_T2);
    frame_alloc(c, 0x50);
    frame_keep_s(c, 60, 0);
    gaddr s0 = set_s(c, 0, ARG(0));
    ARG(0) = (uint32_t)S8(0x08E75910u + 53);
    ARG(1) = 0x08E70000u;
    ARG(2) = ARG(0) & 1;
    frame_keep_s(c, 64, 1);
    gaddr s1 = set_s(c, 1, 0x09520000u);
    ARG(0) = ARG(2) != 0 ? 0x08E75BA0u : 0x08E75BCCu;
    frame_keep_s(c, 68, 2);
    frame_keep_ra(c, 72);
    gaddr s2 = set_s(c, 2, 0x09524AF0u);
    {
        uint32_t w[11];
        for (int i = 0; i < 11; i++) w[i] = *W(ARG(0) + 4 * i);
        for (int i = 0; i < 11; i++) *W(frame_at(c, 16) + 4 * i) = w[i];
        ARG(3) = w[8];
    }
    ARG(1) = (uint32_t)S8(s0 + 5);
    ARG(0) = frame_at(c, 0x10);
    ARG(2) = 6; call(c, f_0883DB08, 0x0883D6ACu);
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2);
    *B(s0 + 5) = (uint8_t)RESULT;
    ARG(3) = 0x08A12388u;
    t0 = set_reg(c, R_T0, 0x09517E38u);
    ARG(1) = 0;
    ARG(0) = *W(frame_at(c, 28));
    ARG(2) = s2;
    for (;;) {
        t1 = set_reg(c, R_T1, (uint32_t)S8(((uint32_t)S8(s0 + 5) << 2) + ARG(1) + ARG(3)));
        t2 = set_reg(c, R_T2, 0x354);
        {
            int64_t m = (int64_t)(int32_t)t1 * (int32_t)t2;
            c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
        }
        t1 = set_reg(c, R_T1, c->lo + t0);
        for (uint32_t k = 0; k < 0x354; k += 4) *W(ARG(2) + k) = *W(t1 + k);
        t2 = set_reg(c, R_T2, 0x350);
        set_reg(c, R_T3, 0);
        set_reg(c, R_T4, ARG(2) + 0x350);
        RETURN(t1 + 0x350);
        set_reg(c, R_V1, *W(RESULT));
        ARG(1) += 1;
        t1 = set_reg(c, R_T1, (int32_t)ARG(1) < 4);
        ARG(2) += 0x354;
        if (t1 == 0) break;
    }
    ARG(1) = ARG(0) & 0x80;
    ARG(0) &= 0x100;
    if (ARG(1) != 0) {
        ARG(0) = (uint32_t)S8(s1 + 19184);
        if (ARG(0) == 0) goto out;
        ARG(0) = (uint32_t)S8(s2 + 58);
        {
            int set = ARG(0) != 0;
            ARG(0) = 0;
            if (set) goto out;
        }
        ARG(1) = 0x39;
        ARG(2) = 0xC0; call(c, f_0887C4CC, 0x0883D770u);
        t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2);
        ARG(0) = s0; call(c, f_0883D80C, 0x0883D778u);
        t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2);
        ARG(0) = 6;
        *B(s0 + 1) = 6;
        goto out;
    }
    {
        int none = ARG(0) == 0;
        ARG(0) = 0;
        if (none) goto out;
    }
    ARG(1) = 0x2F;
    ARG(2) = 0xC0; call(c, f_0887C4CC, 0x0883D798u);
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2);
    ARG(0) = 5;
    *B(s0 + 1) = 5;
out:
    frame_take_s(c, 60, 0);
    frame_take_s(c, 64, 1);
    frame_take_s(c, 68, 2);
    frame_take_ra(c, 72);
    frame_free(c, 0x50);
}


void f_08816F5C(Cpu *c);
void f_08822EAC(Cpu *c);
void f_08822F54(Cpu *c);
void f_08823338(Cpu *c);

/* The 0883EA28 badge: 0x08822F54 (0x27, kind) beside a's piece p at (+0x2C, -0x18) in its
 * colour; p's +40 the badge. */
static void badge_spawn(Cpu *c, uint32_t p, uint32_t colour_src) {
    ARG(0) = RESULT;
    if (ARG(0) == 0) return;
    *W(ARG(0) + 88) = p;
    ARG(1) = (uint32_t)S16(p + 18);
    *W(p + 40) = ARG(0);
    ARG(1) += 0x2C;
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)S16(p + 22) + 0xFFFFFFE8u;
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)S8(colour_src + 1);
    *H(ARG(0) + 32) = (uint16_t)ARG(1);
}

/* (a): the record select screen set up: +1 on, the camera at (-0xA0, -0x10), the 0x08823338
 * rows (6/0x10, 0x17/1, 0x17/7, two 0x17/8 cursors on 0x08B01FA3), two 0x08822EAC (0x88, 0)
 * frames; for the three records of the row +5 (0x08A123D8 picks from 0x09517E38, copied to
 * 0x09524AF0 on) a plate (0x88 1) at (0x20, 0x90 - 0x20 i), its name (0x88 2), its 0x17/3 label
 * with a badge and its 0x88 6 shadow; three 0x17/4 rows; the side's record (+784, or the
 * 0x09358528 / 0x0935887C block with +11) with its plate (0x88 3/4 at 0xC0, 0xC4), 0x17/5 label
 * and badge; then 0x08816F5C. */
SFA_FUNC(0883EA28, record_select_setup) {
    frame_alloc(c, 0x50);
    ARG(1) = (uint32_t)S8(ARG(0) + 1);
    *W(frame_at(c, 20)) = ARG(0);
    ARG(1) += 1;
    *B(ARG(0) + 1) = (uint8_t)ARG(1);
    ARG(1) = 0x092E88A0u;
    ARG(0) = 0xFFFFFF60u;
    ARG(2) = 0xFFFFFFF0u;
    *H(ARG(1) + 18) = (uint16_t)ARG(0);
    *H(ARG(1) + 22) = (uint16_t)ARG(2);
    ARG(0) = 6;
    for (int k = 0; k < 10; k++) *W(frame_at(c, 28) + 4 * k) = get_reg(c, k < 8 ? 16 + k : (k == 8 ? 30 : 31));
    ARG(1) = 0x10; call(c, f_08823338, 0x0883EA88u);
    ARG(0) = 0x17;
    ARG(1) = 1; call(c, f_08823338, 0x0883EA94u);
    ARG(0) = 0x17;
    ARG(1) = 7; call(c, f_08823338, 0x0883EAA0u);
    ARG(0) = 0x08E75910u;
    set_s(c, 1, 0x08B01FA3u);
    set_s(c, 2, 0x09524AF0u);
    set_s(c, 0, 0);
    *W(frame_at(c, 24)) = ARG(0);
    do {
        ARG(0) = 0x17;
        ARG(1) = 8; call(c, f_08823338, 0x0883EACCu);
        *H(RESULT + 94) = (uint16_t)get_s(c, 0);
        set_s(c, 0, get_s(c, 0) + (1));
        ARG(0) = (int32_t)get_s(c, 0) < 2;
        *W(RESULT + 124) = get_s(c, 1);
    } while (ARG(0) != 0);
    frame_keep_s(c, 16, 1);
    set_s(c, 0, 0);
    ARG(0) = 0x88;
    do {
        ARG(1) = 0; call(c, f_08822EAC, 0x0883EAF4u);
        ARG(0) = *W(frame_at(c, 16));
        *B(RESULT + 76) = (uint8_t)get_s(c, 0);
        set_s(c, 0, get_s(c, 0) + (1));
        *W(RESULT + 88) = ARG(0);
        ARG(0) = (int32_t)get_s(c, 0) < 2;
        int more = ARG(0) != 0;
        ARG(0) = 0x88;
        if (!more) break;
    } while (1);
    ARG(0) = 0;
    set_reg(c, R_S8, 0x08A123D8u);
    set_s(c, 7, 0x09517E38u);
    set_s(c, 3, 0);
    set_s(c, 6, 0x20);
    set_s(c, 5, 0x90);
    do {
        ARG(0) = *W(frame_at(c, 20));
        ARG(0) = (uint32_t)S8(ARG(0) + 5);
        ARG(1) = ARG(0) + ARG(0);
        ARG(0) = (uint32_t)S8(ARG(0) + ARG(1) + get_s(c, 3) + get_reg(c, R_S8));
        ARG(1) = 0x354;
        {
            int64_t m = (int64_t)(int32_t)ARG(0) * (int32_t)ARG(1);
            c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
        }
        ARG(1) = c->lo + get_s(c, 7);
        for (uint32_t k = 0; k < 0x354; k += 4) *W(get_s(c, 2) + k) = *W(ARG(1) + k);
        ARG(2) = 0x350;
        ARG(3) = 0;
        set_reg(c, R_T0, ARG(1) + 0x350);
        set_s(c, 0, *W(get_reg(c, R_T0)));
        set_s(c, 4, get_s(c, 2));
        ARG(0) = 0x88;
        ARG(1) = 1; call(c, f_08822EAC, 0x0883EBACu);
        set_s(c, 1, RESULT);
        ARG(0) = get_s(c, 3) << 5;
        *H(get_s(c, 1) + 18) = (uint16_t)get_s(c, 6);
        ARG(1) = *W(frame_at(c, 16));
        ARG(0) = get_s(c, 5) - ARG(0);
        *H(get_s(c, 1) + 22) = (uint16_t)ARG(0);
        *W(get_s(c, 1) + 88) = ARG(1);
        *B(get_s(c, 1) + 78) = (uint8_t)get_s(c, 3);
        ARG(0) = 0x88;
        ARG(1) = 2; call(c, f_08822EAC, 0x0883EBD8u);
        ARG(0) = (uint32_t)S16(get_s(c, 1) + 18) + 0xF0;
        set_s(c, 0, RESULT);
        *H(get_s(c, 0) + 18) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S16(get_s(c, 1) + 22);
        *W(get_s(c, 0) + 88) = get_s(c, 1);
        ARG(0) += 8;
        *H(get_s(c, 0) + 22) = (uint16_t)ARG(0);
        *B(get_s(c, 0) + 78) = (uint8_t)get_s(c, 3);
        ARG(1) = (uint32_t)S8(get_s(c, 4) + 1);
        ARG(0) = 0x17;
        *H(get_s(c, 0) + 32) = (uint16_t)ARG(1);
        ARG(1) = 3; call(c, f_08823338, 0x0883EC18u);
        *W(RESULT + 124) = get_s(c, 0);
        ARG(0) = (uint32_t)S16(get_s(c, 0) + 18);
        ARG(1) = 0;
        ARG(0) += 0xFFFFFE68u;
        *H(RESULT + 6) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S16(get_s(c, 0) + 22);
        *H(RESULT + 94) = (uint16_t)get_s(c, 3);
        ARG(0) += 1;
        *H(RESULT + 10) = (uint16_t)ARG(0);
        ARG(0) = 0x27; call(c, f_08822F54, 0x0883EC44u);
        badge_spawn(c, get_s(c, 0), get_s(c, 4));
        ARG(0) = 0x88;
        ARG(1) = 6; call(c, f_08822EAC, 0x0883EC8Cu);
        ARG(0) = (uint32_t)S16(get_s(c, 1) + 18);
        set_s(c, 2, get_s(c, 2) + (0x354));
        *H(RESULT + 18) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S16(get_s(c, 1) + 22);
        *B(RESULT + 78) = (uint8_t)get_s(c, 3);
        *H(RESULT + 22) = (uint16_t)ARG(0);
        set_s(c, 3, get_s(c, 3) + (1));
        ARG(0) = (int32_t)get_s(c, 3) < 3;
        *W(RESULT + 88) = get_s(c, 1);
    } while (ARG(0) != 0);
    set_s(c, 0, 0);
    ARG(0) = 0x17;
    do {
        ARG(1) = 4; call(c, f_08823338, 0x0883ECC4u);
        *H(RESULT + 102) = (uint16_t)get_s(c, 0);
        set_s(c, 0, get_s(c, 0) + (1));
        ARG(0) = (int32_t)get_s(c, 0) < 3;
        int more = ARG(0) != 0;
        ARG(0) = 0x17;
        if (!more) break;
    } while (1);
    ARG(0) = *W(frame_at(c, 24));
    ARG(1) = *W(frame_at(c, 20));
    ARG(0) = (uint32_t)S8(ARG(0) + 53);
    ARG(1) = (uint32_t)S8(ARG(1) + 11);
    ARG(0) &= 0x1;
    if (ARG(1) == 0) {
        set_s(c, 1, *W((ARG(0) != 0 ? 0x092E3EA0u : 0x092E4338u) + 784));
    } else {
        set_s(c, 1, 0x09358410u + (ARG(0) != 0 ? 0x118 : 0x46C));
    }
    ARG(0) = 0x88;
    ARG(1) = 3; call(c, f_08822EAC, 0x0883ED34u);
    set_s(c, 0, RESULT);
    set_s(c, 2, get_s(c, 0));
    if (get_s(c, 0) != 0) {
        ARG(0) = 0xC0;
        ARG(1) = *W(frame_at(c, 16));
        *H(get_s(c, 2) + 18) = 0xC0;
        ARG(0) = 0xC4;
        *H(get_s(c, 2) + 22) = 0xC4;
        *W(get_s(c, 2) + 88) = ARG(1);
        ARG(0) = 0x88;
        ARG(1) = 4; call(c, f_08822EAC, 0x0883ED64u);
        ARG(0) = (uint32_t)S16(get_s(c, 2) + 18) + 0xFFFFFFF0u;
        set_s(c, 0, RESULT);
        *H(get_s(c, 0) + 18) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S16(get_s(c, 2) + 22);
        *W(get_s(c, 0) + 88) = get_s(c, 2);
        ARG(0) += 8;
        *H(get_s(c, 0) + 22) = (uint16_t)ARG(0);
        ARG(1) = (uint32_t)S8(get_s(c, 1) + 1);
        ARG(0) = 0x17;
        *H(get_s(c, 0) + 32) = (uint16_t)ARG(1);
        ARG(1) = 5; call(c, f_08823338, 0x0883EDA0u);
        *W(RESULT + 124) = get_s(c, 0);
        ARG(1) = (uint32_t)S16(get_s(c, 0) + 18);
        ARG(0) = 0x27;
        *H(RESULT + 6) = (uint16_t)ARG(1);
        ARG(2) = (uint32_t)S16(get_s(c, 0) + 22);
        ARG(1) = 1;
        *H(RESULT + 10) = (uint16_t)ARG(2); call(c, f_08822F54, 0x0883EDC0u);
        badge_spawn(c, get_s(c, 0), get_s(c, 1));
    }
    call(c, f_08816F5C, 0x0883EE04u);
    for (int k = 0; k < 8; k++) set_s(c, k, *W(frame_at(c, 28) + 4 * k));
    set_reg(c, R_S8, *W(frame_at(c, 60)));
    frame_take_ra(c, 64);
    frame_free(c, 0x50);
}



void f_088356E8(Cpu *c);
void f_0887C4CC(Cpu *c);

/* 08835E3C: the cursor cue 0x0887C4CC (6, 0x38, 0xC0). */
static void pad_cue(Cpu *c, uint32_t ra) {
    ARG(0) = 6;
    ARG(1) = 0x38;
    ARG(2) = 0xC0; c->r[31] = ra; f_0887C4CC(c);
}

/* 08835E3C: a fresh press sets the 0x08B01F4E repeat delay to 0x14. */
static void pad_press(Cpu *c) {
    ARG(0) = 0x14;
    ARG(1) = 0x08B00000u;
    *H(0x08B01F4Eu) = 0x14;
}

/* 08835E3C: a held direction counts the repeat delay down; at -1 it is 6 again and the step
 * happens. Returns nonzero when it does. */
static int pad_repeat(Cpu *c) {
    ARG(0) = 0x08B00000u;
    ARG(1) = (uint32_t)S16(ARG(0) + 8014) - 1;
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 8014) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 16);
    int wait = (int32_t)ARG(1) >= 0;
    ARG(1) = 6;
    if (wait) return 0;
    *H(ARG(0) + 8014) = 6;
    return 1;
}

/* 08835E3C: the row count less k (0x08A0F900 by 0x088356E8). */
static uint32_t pad_rows(Cpu *c, uint32_t ra, uint32_t k) {
    c->r[31] = ra; f_088356E8(c);
    ARG(1) = 0x08A0F900u;
    ARG(0) = RESULT + RESULT + ARG(1);
    ARG(0) = *H(ARG(0));
    ARG(0) -= k;
    return ARG(0);
}

/* 08835E3C: the row +4 one up (wrapping to the last row) after the cue. */
static void row_up(Cpu *c, uint32_t ra_cue) {
    pad_cue(c, ra_cue);
    ARG(0) = *B(c->r[16] + 4);
    int some = ARG(0) != 0;
    ARG(0) -= 1;
    if (!some) pad_rows(c, ra_cue + 0x14, 6);
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
}

/* 08835E3C: the row +4 one down (wrapping to 0) after the cue. */
static void row_down(Cpu *c, uint32_t ra_cue) {
    pad_cue(c, ra_cue);
    ARG(0) = *B(c->r[16] + 4) + 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    c->r[17] = ARG(0) & 0xFF;
    if (c->r[17] == pad_rows(c, ra_cue + 0x14, 5)) *B(c->r[16] + 4) = 0;
}

/* 08835E3C: the column +5 one left (wrapping to 2) or right (wrapping to 0) after the press. */
static void col_step(Cpu *c, int right, uint32_t ra_cue) {
    pad_press(c);
    pad_cue(c, ra_cue);
    ARG(0) = *B(c->r[16] + 5);
    if (right) {
        ARG(1) = 3;
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) &= 0xFF;
        if (ARG(0) == ARG(1)) *B(c->r[16] + 5) = 0;
    } else {
        int some = ARG(0) != 0;
        ARG(0) -= 1;
        if (!some) ARG(0) = 2;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
}

/* (): the 0x0950FF40 grid cursor (+4 row, +5 column) from the three pads' press and held words
 * at 0x08E75BA0 (+100/+92, +56/+48, +12/+4): the first of up/down pressed (repeat 0x14) or held
 * (repeat 6) moves the row with wrap over the 0x08A0F900 rows for 0x088356E8, else the first of
 * left/right pressed moves the column over 0..2; each move cues 0x38. */
SFA_FUNC(08835E3C, grid_cursor_pads) {
    frame_alloc(c, 0x20);
    ARG(0) = 0x08E75BA0u;
    ARG(1) = *W(ARG(0) + 100);
    frame_keep_s(c, 16, 0);
    set_s(c, 0, 0x0950FF40u);
    ARG(2) = ARG(1) & 0x8;
    frame_keep_s(c, 20, 1);
    frame_keep_ra(c, 24);
    if (ARG(2) != 0) { pad_press(c); row_up(c, 0x08835E84u); goto out; }
    ARG(2) = ARG(1) & 0x4;
    if (ARG(2) != 0) { pad_press(c); row_down(c, 0x08835EE8u); goto out; }
    ARG(2) = *W(ARG(0) + 92);
    ARG(3) = ARG(2) & 0x8;
    ARG(2) &= 0x4;
    if (ARG(3) != 0) { if (pad_repeat(c)) row_up(c, 0x08835F64u); goto out; }
    if (ARG(2) != 0) { if (pad_repeat(c)) row_down(c, 0x08835FDCu); goto out; }
    ARG(2) = *W(ARG(0) + 56);
    ARG(3) = ARG(2) & 0x8;
    {
        int up = ARG(3) != 0;
        ARG(3) = ARG(2) & 0x4;
        if (up) { pad_press(c); row_up(c, 0x08836040u); goto out; }
    }
    if (ARG(3) != 0) { pad_press(c); row_down(c, 0x088360A0u); goto out; }
    ARG(3) = *W(ARG(0) + 48);
    set_reg(c, R_T0, ARG(3) & 0x8);
    ARG(3) &= 0x4;
    if (get_reg(c, R_T0) != 0) { if (pad_repeat(c)) row_up(c, 0x0883611Cu); goto out; }
    if (ARG(3) != 0) { if (pad_repeat(c)) row_down(c, 0x08836194u); goto out; }
    ARG(3) = *W(ARG(0) + 12);
    set_reg(c, R_T0, ARG(3) & 0x8);
    {
        int up = get_reg(c, R_T0) != 0;
        set_reg(c, R_T0, ARG(3) & 0x4);
        if (up) { pad_press(c); row_up(c, 0x088361F8u); goto out; }
    }
    if (get_reg(c, R_T0) != 0) { pad_press(c); row_down(c, 0x08836258u); goto out; }
    ARG(0) = *W(ARG(0) + 4);
    set_reg(c, R_T0, ARG(0) & 0x8);
    ARG(0) &= 0x4;
    if (get_reg(c, R_T0) != 0) { if (pad_repeat(c)) row_up(c, 0x088362D4u); goto out; }
    {
        static const struct { uint8_t reg, bit, right; uint32_t ra; } lr[6] = {
            { 5, 2, 0, 0x088363ACu }, { 5, 1, 1, 0x088363F0u }, { 6, 2, 0, 0x08836438u },
            { 6, 1, 1, 0x0883647Cu }, { 7, 2, 0, 0x088364C4u }, { 7, 1, 1, 0x08836504u },
        };
        int held = ARG(0) != 0;
        ARG(0) = ARG(1) & 0x2;
        if (held) { if (pad_repeat(c)) row_down(c, 0x0883634Cu); goto out; }
        for (int i = 0; i < 6; i++) {
            int hit = ARG(0) != 0;
            ARG(0) = i < 5 ? c->r[lr[i + 1].reg] & lr[i + 1].bit : 0x14;
            if (hit) { col_step(c, lr[i].right, lr[i].ra); goto out; }
        }
    }
out:
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_ra(c, 24);
    frame_free(c, 0x20);
}


void f_0883F168(Cpu *c);
void f_08887AFC(Cpu *c);

static void t_call0(Cpu *c, void (*fn)(Cpu *), uint32_t back) { c->r[31] = back; fn(c); }

/* Tail: 0x08887AFC, then on at 0x0883F168. */
SFA_FUNC(0883F160, frame_call_then_on) {
    t_call0(c, f_08887AFC, 0x0883F168u);
    f_0883F168(c);
}



void f_0883DF50(Cpu *c);

SFA_FUNC(0883C30C, call_3df50_0) { ARG(0) = 0; framed_call(c, 0x20, 16, f_0883DF50, 0x0883C31Cu); }



void f_0883A754(Cpu *c);
void f_0883E1EC(Cpu *c);

/* (x, y): 0x0883E1EC (x, y), then 0x0883A754 (x, y). */
static void e1ec_then_a754(Cpu *c, uint32_t back, uint32_t back2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(1);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = ARG(0);
    c->r[31] = back; f_0883E1EC(c);
    ARG(0) = c->r[17]; ARG(1) = c->r[16];
    c->r[31] = back2; f_0883A754(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

SFA_FUNC(089DEE9C, e1ec_then_a754_b) { e1ec_then_a754(c, 0x089DEEB8u, 0x089DEEC4u); }



void f_0880ABD4(Cpu *c);
void f_08821F58(Cpu *c);
void f_0883DF50(Cpu *c);
void f_089E0B64(Cpu *c);

/* (x): the menu's 0x0883DF50 (3); once the +10 count reaches 2 the 0x089E0B64 fade to black,
 * 0x08821F58, 0x0880ABD4, the page +6 on and +18 1. */
SFA_FUNC(0883B11C, menu_fade_out) {
    uint32_t x = frame_x_in(c);
    ARG(0) = 3; call(c, f_0883DF50, 0x0883B134u);
    if (!((int32_t)*H(x + 10) < 2)) {
        ARG(0) = 0xFF000000u; ARG(1) = ARG(0); ARG(2) = ARG(0);
        call(c, f_089E0B64, 0x0883B150u);
        call(c, f_08821F58, 0x0883B158u);
        call(c, f_0880ABD4, 0x0883B160u);
        *H(x + 6) = (uint16_t)(*H(x + 6) + 1);
        ARG(1) = 1;
        *H(x + 18) = 1;
    } else ARG(0) = 0xFF000000u;
    frame_s0_out(c);
}



void f_08815074(Cpu *c);
void f_0881781C(Cpu *c);
void f_08821F9C(Cpu *c);
void f_0883D44C(Cpu *c);
void f_089E0B64(Cpu *c);

/* (m): the menu's leave: 0x08821F9C, 0x08815074, 0x0881781C, the 0x089E0B64 fade (0xFF000080,
 * 0xFF000080, 0xFF000010), the 0x08E75910 page +8 on, the 0x092E88A0 window at (0, -0x38),
 * then 0x0883D44C. */
SFA_FUNC(0883D3D0, menu_leave_fade) {
    uint32_t m = frame_x_in(c);
    call(c, f_08821F9C, 0x0883D3E4u);
    call(c, f_08815074, 0x0883D3ECu);
    call(c, f_0881781C, 0x0883D3F4u);
    ARG(0) = 0xFF000080u; ARG(1) = 0xFF000080u; ARG(2) = 0xFF000010u;
    call(c, f_089E0B64, 0x0883D40Cu);
    ARG(1) = 0x08E75910u;
    *H(ARG(1) + 8) = (uint16_t)(*H(ARG(1) + 8) + 1);
    ARG(0) = 0x092E88A0u;
    ARG(1) = 0xFFFFFFC8u;
    *H(ARG(0) + 18) = 0;
    *H(ARG(0) + 22) = 0xFFC8;
    call1(c, m, f_0883D44C, 0x0883D43Cu);
    frame_s0_out(c);
}



void f_08839014(Cpu *c);
void f_08839E40(Cpu *c);

/* (round, data, f): unless f is on the 2P side (+373) or the 0x09517A78 +900 flag is set (then
 * the data's +17 cleared), the round's row set-up 0x08839E40 (round, data, 0x09517A78, f, the
 * fighter of the round's side +53) and 0x08839014, the data's +17 cleared. A 0x30 frame. */
SFA_FUNC(08839130, round_row_start) {
    frame_alloc(c, 0x30);
    frame_keep_s(c, 40, 2);
    ARG(3) = (uint32_t)S8(ARG(2) + 373);
    gaddr s2 = set_s(c, 2, 0x09517A78u);
    frame_keep_s(c, 32, 0);
    frame_keep_s(c, 36, 1);
    gaddr s1 = set_s(c, 1, ARG(0));
    gaddr s0 = set_s(c, 0, ARG(1));
    frame_keep_ra(c, 44);
    ARG(0) = ARG(2);
    if (ARG(3) == 0) {
        ARG(1) = (uint32_t)S8(s2 + 900);
        if (ARG(1) != 0) *B(s0 + 17) = 0;
        else {
            ARG(1) = (uint32_t)S8(s1 + 53) & 1;
            ARG(1) = ARG(1) != 0 ? 0x092E4338u : 0x092E3EA0u;
            ARG(3) = ARG(0);
            c->r[8] = ARG(1);
            ARG(0) = s1; ARG(1) = s0; ARG(2) = s2;
            call(c, f_08839E40, 0x088391A4u);
            ARG(0) = s1; ARG(1) = s0; ARG(2) = s2;
            call(c, f_08839014, 0x088391B4u);
            *B(s0 + 17) = 0;
        }
    }
    frame_take_s(c, 32, 0);
    frame_take_s(c, 36, 1);
    frame_take_s(c, 40, 2);
    frame_take_ra(c, 44);
    frame_free(c, 0x30);
}



void f_08817834(Cpu *c);
void f_08818094(Cpu *c);

/* (o): a file object's next state by its +11: 2 or 3 set the 0x08E75910 +10 mode 2 and run
 * 0x08817834 (1, 0); else 0x08818094's result moves +1: -1 to 5, 0 one on, 1 to 2. */
SFA_FUNC(0883E120, file_state_next) {
    frame_alloc(c, 0x20);
    frame_keep_s(c, 16, 0);
    uint32_t o = get_s(c, 0);
    ARG(0) = (uint32_t)S8(o + 11);
    frame_keep_s(c, 20, 1);
    frame_keep_ra(c, 24);
    ARG(1) = 3;
    if (ARG(0) == 2 || (ARG(1) = 0x08E70000u, ARG(0) == 3)) {
        uint32_t ra = ARG(0) == 2 ? 0x0883E160u : 0x0883E188u;
        ARG(1) = 0x08E75910u;
        ARG(0) = 2;
        *H(ARG(1) + 10) = 2;
        ARG(0) = 1; ARG(1) = 0;
        call(c, f_08817834, ra);
    } else {
        call(c, f_08818094, 0x0883E198u);
        ARG(0) = RESULT;
        if (ARG(0) == 0xFFFFFFFFu) { ARG(0) = 5; *B(o + 1) = 5; }
        else {
            if (ARG(0) == 0) { ARG(0) = (uint32_t)S8(o + 1) + 1; *B(o + 1) = (uint8_t)ARG(0); }
            else if (ARG(0) == 1) *B(o + 1) = 2;
        }
    }
    frame_take_ra(c, 24);
    frame_free(c, 0x20);
}



void f_0883C730(Cpu *c);
void f_0887C4CC(Cpu *c);

/* (m): a yes / no prompt on the side's pad (0x08E75BA0 +12 or +56 by +53): left / right cue
 * 0x38 and flip +10; confirm cues 0x39 and on yes (+10 0) moves the page +6 on (+8 0, +18 1),
 * on no clears the 0x092E88A0 +123 flag, runs 0x0883C730 (0) and counts +8. */
SFA_FUNC(0883AC90, yes_no_prompt) {
    frame_open(c, 0x20, 16, 2, 24);
    ARG(1) = (uint32_t)S8(ARG(0) + 53) & 1;
    gaddr s0 = set_s(c, 0, ARG(0));
    uint32_t m = s0;
    gaddr s1 = set_s(c, 1, *W(0x08E75BA0u + (ARG(1) != 0 ? 12 : 56)) & 0xFFFF);
    if (s1 & 0xC) {
        ARG(0) = 0; ARG(1) = 0x38; ARG(2) = 0xC0;
        call(c, f_0887C4CC, 0x0883ACE8u);
        *H(m + 10) = (uint16_t)(*H(m + 10) ^ 1);
    }
    ARG(0) = s1 & 0x80;
    if (ARG(0) != 0) {
        ARG(0) = 0; ARG(1) = 0x39; ARG(2) = 0xC0;
        call(c, f_0887C4CC, 0x0883AD0Cu);
        if (*H(m + 10) == 0) {
            uint32_t pg = *H(m + 6);
            *H(m + 8) = 0;
            ARG(1) = 1;
            *H(m + 6) = (uint16_t)(pg + 1);
            *H(m + 18) = 1;
        } else {
            *B(0x092E88A0u + 123) = 0;
            ARG(0) = 0; call(c, f_0883C730, 0x0883AD44u);
            *H(m + 8) = (uint16_t)(*H(m + 8) + 1);
        }
    }
    frame_close(c, 0x20, 16, 2, 24);
}



void f_0883CD5C(Cpu *c);
void f_0887C4CC(Cpu *c);

/* (m, a): a three-row cursor +24 on the side's pad: up / down move it (cue 0x38, kept in
 * 0..2); confirm runs 0x0883CD5C (m, a), cues 0x39 and moves the page +2 on. */
SFA_FUNC(0883CABC, three_row_cursor) {
    frame_alloc(c, 0x20);
    frame_keep_s(c, 16, 0);
    uint32_t m = get_s(c, 0);
    uint32_t a = ARG(1);
    ARG(3) = (uint32_t)S8(0x08E75910u + 53) & 1;
    frame_keep_ra(c, 20);
    uint32_t pads = *W(0x08E75BA0u + (ARG(3) != 0 ? 12 : 56)) & 0xFFFF;
    if (pads & 8) {
        ARG(0) = 0; ARG(1) = 0x38; ARG(2) = 0xC0;
        call(c, f_0887C4CC, 0x0883CB1Cu);
        int32_t r = S8(m + 24) - 1;
        *B(m + 24) = (uint8_t)r;
        if ((int8_t)r < 0) *B(m + 24) = 0;
    } else if (pads & 4) {
        ARG(0) = 0; ARG(1) = 0x38; ARG(2) = 0xC0;
        call(c, f_0887C4CC, 0x0883CB58u);
        int32_t r = S8(m + 24) + 1;
        *B(m + 24) = (uint8_t)r;
        if (!((int8_t)r < 3)) *B(m + 24) = 2;
    } else if (pads & 0x8080) {
        ARG(0) = m; ARG(1) = a;
        call(c, f_0883CD5C, 0x0883CB90u);
        ARG(0) = 0; ARG(1) = 0x39; ARG(2) = 0xC0;
        call(c, f_0887C4CC, 0x0883CBA0u);
        *H(m + 2) = (uint16_t)(*H(m + 2) + 1);
    }
    frame_take_ra(c, 20);
    frame_free(c, 0x20);
}



void f_08814574(Cpu *c);
void f_08821F9C(Cpu *c);
void f_08838830(Cpu *c);
void f_089E0B64(Cpu *c);

/* (round, fighter): a turn starts: the turn number comes from the 0x09524AE0 table by the
 * stage index 0x09524A90 into the round block's +892, the turn set-up 0x08838830 runs, the
 * round's halfwords +4..+22 are cleared, the screen fades from black (0x089E0B64) and
 * 0x08821F9C / 0x08814574 follow. */
SFA_FUNC(0883C1FC, turn_start) {
    uint32_t x = frame_x_in(c);
    uint32_t idx = *B(0x09524A90u);
    *H(0x09517A78u + 892) = (uint16_t)S16(0x09524AE0u + idx * 2);
    ARG(2) = 0x09517A78u;
    call1(c, x, f_08838830, 0x0883C23Cu);
    *H(x + 4) = 0;
    *H(x + 22) = 0;
    *H(x + 20) = 0;
    *H(x + 18) = 0;
    *H(x + 16) = 0;
    *H(x + 10) = 0;
    *H(x + 8) = 0;
    *H(x + 6) = 0;
    ARG(0) = 0xFF000000u; ARG(1) = 0xFF000000u; ARG(2) = 0xFF000000u;
    call(c, f_089E0B64, 0x0883C26Cu);
    call(c, f_08821F9C, 0x0883C274u);
    call(c, f_08814574, 0x0883C27Cu);
    frame_s0_out(c);
}



void f_0880A6CC(Cpu *c);
void f_0880A7B0(Cpu *c);
void f_0883CABC(Cpu *c);
void f_0883CBBC(Cpu *c);
void f_0883CF0C(Cpu *c);
void f_0883D0D8(Cpu *c);
void f_0887C4CC(Cpu *c);

/* (round): the continue / quit prompt in 0x0951CE28 (+0 the state, +2 the page, +16 the
 * argument, +28 / +29 the choices), read with the deciding player's pad (+53 bit 1: the
 * 0x08E75BA0 block's +12, else +56). State 0 sets up (0x0883CF0C) and picks the page or state
 * 2 by +28 / +29; state 1 runs page 0 / 1 / 2 (0x0883CABC / 0x0883CBBC / 0x0883D0D8) or moves
 * to state 2; state 2 draws the prompt (with or without its second line) and takes the
 * answer: 0x8080 goes on (sound 0x39, next state), 0x100 confirms (sound 0x2F) to state 1 on
 * the page +28 / +29 / the 0x08E75910 +118 flag choose. 0 while it runs, 1 past state 2. A 0x30
 * frame keeping s0 / s1. */
SFA_FUNC(0883C880, continue_prompt) {
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    gaddr sp = frame_alloc(c, 0x30);
    *W(sp + 32) = s0;
    const uint32_t M = 0x0951CE28u, pads = 0x08E75BA0u;
    s0 = set_s(c, 0, M);
    ARG(2) = (uint32_t)S8(ARG(0) + 53) & 1;
    *W(sp + 36) = s1;
    ARG(0) = *W(M + 16);
    *W(sp + 40) = return_address(c);
    uint32_t state = *H(M);
    ARG(1) = state;
    uint32_t pad = (ARG(2) != 0 ? *W(pads + 12) : *W(pads + 56)) & 0xFFFF;
    s1 = set_s(c, 1, pad);
    RETURN(1);
    if (state == 0) {
        ARG(0) = 1;
        *H(M) = 1;
        call(c, f_0883CF0C, 0x0883C8DCu);
        ARG(0) = (uint32_t)S8(M + 29);
        if (ARG(0) != 0) {
            ARG(1) = (uint32_t)S8(M + 28);
            ARG(0) = 2;
            if (ARG(1) == 0) *H(M) = 2;
            else *H(M + 2) = 2;
        }
        goto ok;
    }
    if (state == 1) {
        ARG(2) = *H(M + 2);
        ARG(1) = ARG(0);
        if (ARG(2) == 0) { ARG(0) = M; call(c, f_0883CABC, 0x0883C938u); goto ok; }
        ARG(3) = 2;
        if (ARG(2) == 1) { ARG(0) = M; call(c, f_0883CBBC, 0x0883C954u); goto ok; }
        if (ARG(2) == 2) { ARG(0) = M; call(c, f_0883D0D8, 0x0883C970u); goto ok; }
        ARG(1) = state;
        ARG(0) = state + 1;
        *H(M) = (uint16_t)ARG(0);
        goto ok;
    }
    ARG(0) = 2;
    if (state != 2) goto out;
    if (S8(M + 29) == 0) {
        ARG(0) = 0x089FE5C0u; ARG(1) = 0; ARG(2) = 0x7C; ARG(3) = 0xD0; c->r[8] = 0xB;
        call(c, f_0880A6CC, 0x0883C9B0u);
        ARG(0) = 3; ARG(1) = 0x7C; ARG(2) = 0xCC;
        call(c, f_0880A7B0, 0x0883C9C0u);
        ARG(0) = 0; ARG(1) = 0xBC; ARG(2) = 0xCC;
        call(c, f_0880A7B0, 0x0883C9D0u);
    } else {
        ARG(0) = 0x089FE5D4u; ARG(1) = 0; ARG(2) = 0x7C; ARG(3) = 0xD0; c->r[8] = 0xB;
        call(c, f_0880A6CC, 0x0883C9F4u);
        ARG(0) = 3; ARG(1) = 0xB0; ARG(2) = 0xCC;
        call(c, f_0880A7B0, 0x0883CA04u);
    }
    if (pad & 0x8080) {
        ARG(0) = 0; ARG(1) = 0x39; ARG(2) = 0xC0;
        call(c, f_0887C4CC, 0x0883CA20u);
        ARG(0) = (uint32_t)*H(M) + 1;
        *H(M) = (uint16_t)ARG(0);
        goto ok;
    }
    ARG(0) = 0;
    if (!(pad & 0x100)) goto ok;
    ARG(1) = 0x2F; ARG(2) = 0xC0;
    call(c, f_0887C4CC, 0x0883CA44u);
    ARG(1) = (uint32_t)S8(M + 29);
    ARG(0) = (uint32_t)S8(M + 28);
    if (ARG(1) != 0) {
        uint32_t pick = ARG(0);
        ARG(0) = 1;
        if (pick != 0) { ARG(1) = 2; *H(M) = 1; *H(M + 2) = 2; }
    } else {
        ARG(1) = ARG(0);
        ARG(0) = 1;
        *H(M) = 1;
        if (ARG(1) != 0) { ARG(0) = 2; *H(M + 2) = 2; }
        else {
            ARG(1) = (uint32_t)S8(0x08E75910u + 118);
            *H(M + 2) = ARG(1) != 0 ? 1 : 0;
        }
    }
ok:
    RETURN(0);
out:
    s0 = set_s(c, 0, *W(sp + 32));
    s1 = set_s(c, 1, *W(sp + 36));
    set_return_address(c, *W(sp + 40));
    frame_free(c, 0x30);
}



void f_08818658(Cpu *c);
void f_08818680(Cpu *c);

/* (m): a memory card load by +2, read with the deciding player's pad (the 0x08E75BA0 block of
 * 0x08E75910 +53, copied to the stack). 0 marks the save slot (the 0x08A123D8 table by +5 into
 * the 0x354-byte records at 0x09517E38) and starts the load (0x08818658); 1 polls it
 * (0x08818680 into +12): failed steps on, done copies the three records of the set into
 * 0x09524AF0 and steps on; 2 waits for the 0x80 press to clear the 0x08E75910 +10 flag (on a
 * failure) or close (+1 6). A 0x40 frame keeping s0 / s1. EDIT MODE's save of the World Tour data;
 * with Enhanced saves it is made at once, with no "Saving data..." / "Save completed." screens
 * (saves_edit_save, src/extensions/saves.c). */
SFA_FUNC_WRAPPED(0883E2AC, card_load_steps, saves_edit_save) {
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    gaddr sp = frame_alloc(c, 0x40);
    *W(sp + 44) = s0;
    uint32_t m = ARG(0);
    const uint32_t G = 0x08E75910u, recs = 0x09517E38u, set = 0x08A123D8u;
    ARG(0) = G;
    ARG(3) = (uint32_t)S8(G + 53) & 1;
    int32_t state = S8(m + 2);
    ARG(2) = (uint32_t)state;
    uint32_t pad = 0x08E75BA0u + (ARG(3) != 0 ? 0 : 0x2C);
    *W(sp + 48) = s1;
    *W(sp + 52) = return_address(c);
    for (int k = 0; k < 11; k++) *W(sp + 4 * k) = *W(pad + 4 * k);
    ARG(3) = *W(pad + 36);
    set_reg(c, R_T0, *W(pad + 28));
    set_reg(c, R_T1, *W(pad + 32));
    ARG(1) = *W(pad + 40);
    if (state == 0) {
        int32_t slot = S8(m + 5);
        ARG(1) = (uint32_t)(state + 1);
        *B(m + 2) = (uint8_t)ARG(1);
        ARG(2) = (uint32_t)slot * 2;
        int32_t idx = S8(set + (uint32_t)slot * 3);
        uint64_t lo = (uint64_t)((int64_t)idx * 0x354);
        c->lo = (uint32_t)lo; c->hi = (uint32_t)(lo >> 32);
        ARG(1) = c->lo;
        ARG(0) = ARG(1) + recs;
        *B(ARG(0)) = 1;
        call(c, f_08818658, 0x0883E38Cu);
        goto out;
    }
    ARG(1) = 2;
    if (state == 1) {
        call(c, f_08818680, 0x0883E3A4u);
        *B(m + 12) = (uint8_t)RESULT;
        int32_t res = S8(m + 12);
        ARG(0) = (uint32_t)res;
        if (res < 0) { ARG(0) = (uint32_t)S8(m + 2) + 1; *B(m + 2) = (uint8_t)ARG(0); goto out; }
        if (res != 1) goto out;
        ARG(0) = (uint32_t)S8(m + 2) + 1;
        *B(m + 2) = (uint8_t)ARG(0);
        ARG(3) = 0x09524AF0u;
        ARG(0) = set; ARG(1) = recs;
        for (ARG(2) = 0; (int32_t)ARG(2) < 3; ) {
            int32_t idx = S8(set + (uint32_t)S8(m + 5) * 3 + ARG(2));
            int64_t pr = (int64_t)idx * 0x354;
            c->lo = (uint32_t)pr; c->hi = (uint32_t)((uint64_t)pr >> 32);
            uint32_t src = c->lo + recs, dst = ARG(3);
            set_reg(c, R_T0, src);
            for (uint32_t o = 0; o < 0x354; o += 4) *W(dst + o) = *W(src + o);
            set_reg(c, R_T1, 0x350);
            set_reg(c, R_T2, 0);
            set_reg(c, R_T3, src + 0x350);
            RETURN(*W(src + 0x350));
            set_reg(c, R_V1, dst + 0x350);
            ARG(2)++;
            set_reg(c, R_T0, (int32_t)ARG(2) < 3);
            ARG(3) += 0x354;
        }
        goto out;
    }
    if (state != 2) goto out;
    ARG(1) = *W(sp + 12) & 0x80;
    if (ARG(1) == 0) goto out;
    ARG(1) = (uint32_t)S8(m + 12);
    if ((int32_t)ARG(1) < 0) { *H(G + 10) = 0; goto out; }
    ARG(0) = 6;
    if (ARG(1) == 1) *B(m + 1) = 6;
out:
    set_return_address(c, *W(sp + 52));
    frame_free(c, 0x40);
}


void f_0883C730(Cpu *c);
void f_0883C880(Cpu *c);
void f_089E0B64(Cpu *c);

/* (s, round): the continue prompt (0x0883C880); once it is done the scene steps on (+6, +8 0,
 * +18 1). */
SFA_FUNC(0883AD64, scene_continue_step) {
    uint32_t s = frame_x_in(c);
    call1(c, s, f_0883C880, 0x0883AD78u);
    if (RESULT != 0) {
        ARG(0) = (uint32_t)*H(s + 6) + 1;
        *H(s + 8) = 0;
        ARG(1) = 1;
        *H(s + 6) = (uint16_t)ARG(0);
        *H(s + 18) = 1;
    }
    frame_s0_out(c);
}

/* (s, round): the first pass (+10 0) clears the 0x092E88A0 +123 flag and opens the prompt
 * screen 0x0883C730 (0); then the continue prompt runs and, once done, the scene goes to step
 * 4 (+8 / +10 0) from black (0x089E0B64). */
SFA_FUNC(0883C28C, scene_prompt_open) {
    ARG(2) = *H(ARG(0) + 10);
    uint32_t s = frame_x_in(c);
    ARG(0) = ARG(1);
    if (ARG(2) == 0) {
        *B(0x092E88A0u + 123) = 0;
        ARG(0) = 0; call(c, f_0883C730, 0x0883C2BCu);
        ARG(0) = (uint32_t)*H(s + 10) + 1;
        *H(s + 10) = (uint16_t)ARG(0);
    } else {
        call1(c, s, f_0883C880, 0x0883C2D8u);
        ARG(0) = 4;
        if (RESULT != 0) {
            *H(s + 6) = 4;
            *H(s + 8) = 0;
            *H(s + 10) = 0;
            ARG(0) = 0xFF000000u; ARG(1) = 0xFF000000u; ARG(2) = 0xFF000000u;
            call(c, f_089E0B64, 0x0883C2FCu);
        }
    }
    frame_s0_out(c);
}



void f_0880AEA8(Cpu *c);
void f_08814384(Cpu *c);
void f_08814574(Cpu *c);
void f_08814670(Cpu *c);
void f_08821F58(Cpu *c);
void f_0882DB10(Cpu *c);
void f_088393E0(Cpu *c);
void f_0883B2F0(Cpu *c);
void f_0887C6E4(Cpu *c);
void f_0887E84C(Cpu *c);

/* (round, fighter): a round's results start. 0x08821F58, +37 1. In the training mode (+114 3)
 * with +150 clear the deciding side's (+53) display block (+784) is copied into 0x08B01F60
 * (its frame halfwords, around the 0x088393E0 pick at +0) and the 16 0xC0-byte slots of
 * 0x09514B70 in state 7 get their +9 flag; else 0x08814574 / 0x08814384 run. Then 0x08814670,
 * sound 0x132, the four result panels (0x0880AEA8), and either 0x0882DB10 (training) or the
 * winner's portrait (+68 from the 0x08A12328 table by the 2P fighter's +386, +43 0,
 * 0x0887E84C); 0x0883B2F0, +16 1 and the next step (+6). A 0x40 frame keeping s0..s6. */
SFA_FUNC(0883B584, round_results_start) {
    frame_open(c, 0x40, 32, 7, 60);   /* s0 - s6 at +32, ra at +60 */
    uint32_t round = ARG(0), f = ARG(1);
    set_s(c, 0, f);
    set_s(c, 1, round);
    call(c, f_08821F58, 0x0883B5B4u);
    set_s(c, 3, 1);
    *B(f + 37) = 1;
    ARG(0) = (uint32_t)S8(round + 114);
    set_s(c, 2, 3);
    if (ARG(0) != 3) {
        call(c, f_08814574, 0x0883B6E4u);
        call(c, f_08814384, 0x0883B6ECu);
    } else if ((ARG(0) = (uint32_t)S8(f + 150)) == 0) {
        ARG(0) = (uint32_t)S8(round + 53) & 1;
        uint32_t side = ARG(0) != 0 ? 0x092E3EA0u : 0x092E4338u;
        ARG(3) = side;
        uint32_t d = *W(side + 784);
        set_s(c, 4, d);
        set_s(c, 5, 0x08B00000u);
        const uint32_t out = 0x08B01F60u;
        set_s(c, 6, out);
        for (int k = 0; k < 3; k++) *H(out + 2 + 2 * k) = (uint16_t)S16(d + 38 + 2 * k);
        ARG(1) = (uint32_t)S16(d + 44);
        ARG(0) = side;
        *H(out + 8) = (uint16_t)ARG(1);
        ARG(1) = (uint32_t)S16(d + 46);
        *H(out + 10) = (uint16_t)ARG(1);
        call(c, f_088393E0, 0x0883B634u);
        *B(out) = (uint8_t)RESULT;
        for (int k = 0; k < 10; k++) {
            ARG(0) = (uint32_t)S16(d + 38 + 2 * k);
            *H(out + 12 + 2 * k) = (uint16_t)ARG(0);
        }
        ARG(3) = 0x09514B70u;
        ARG(1) = 7;
        ARG(0) = 1;
        for (ARG(2) = 0; (int32_t)ARG(2) < 16; ARG(3) += 0xC0) {
            uint32_t e = ARG(3);
            if (set_reg(c, R_T0, *B(e)) != 0 && set_reg(c, R_T0, *H(e + 24)) == 7 && set_reg(c, R_T0, *B(e + 9)) == 0)
                *B(e + 9) = 1;
            ARG(2)++;
            set_reg(c, R_T0, (int32_t)ARG(2) < 16);
        }
    }
    call(c, f_08814670, 0x0883B6F4u);
    ARG(0) = 0x132; call(c, f_0887C6E4, 0x0883B6FCu);
    static const struct { uint32_t text, w, h, ra; } panel[4] = {
        { 0, 8, 6, 0x0883B71Cu }, { 0x08A12268u, 0xE, 1, 0x0883B738u },
        { 0x08A12288u, 8, 1, 0x0883B754u }, { 0x08A122A8u, 0x1E, 1, 0x0883B770u },
    };
    for (int k = 0; k < 4; k++) {
        ARG(1) = k == 0 ? *W(0x092D9E00u + 116) : panel[k].text;
        ARG(0) = 0; ARG(2) = 0; ARG(3) = panel[k].w; ARG(4) = panel[k].h;
        call(c, f_0880AEA8, panel[k].ra);
    }
    if (S8(round + 114) == 3 && (ARG(0) = (uint32_t)S8(f + 150)) == 0) {
        call(c, f_0882DB10, 0x0883B790u);
    } else {
        uint32_t p2 = *W(f + 112);
        *B(f + 43) = 0;
        ARG(1) = 0x08A12328u;
        ARG(0) = (uint32_t)S8((uint32_t)S8(p2 + 386) + 0x08A12328u + 1);
        ARG(1) = 0x092E0000u;
        *B(f + 68) = (uint8_t)ARG(0);
        ARG(0) = 0x092E3EA0u; call(c, f_0887E84C, 0x0883B7C0u);
    }
    ARG(0) = f; call(c, f_0883B2F0, 0x0883B7C8u);
    ARG(0) = *H(round + 6);
    *H(round + 16) = 1;
    ARG(0) += 1;
    *H(round + 6) = (uint16_t)ARG(0);
    frame_close(c, 0x40, 32, 7, 60);
}


void f_08816AE4(Cpu *c);
void f_08818634(Cpu *c);
void f_0883E530(Cpu *c);
void f_0883E7F4(Cpu *c);
void f_0887C4CC(Cpu *c);

/* (m): the memory card save menu by +2, with the deciding player's pad (the 0x08E75BA0 block of
 * 0x08E75910 +53, copied to the stack) and the card checks 0x08816AE4 / 0x08818634 (no card
 * clears the 0x08E75910 +10 flag). 0 picks the set (+5 by 0x0883E7F4, six choices), copies its
 * three 0x354-byte records (0x08A123D8 by +5, from 0x09517E38) to 0x09524AF0, and takes 0x80
 * (sound 0x39, on, +9 1) or 0x100 (+9 1, step 3); 1 asks yes / no (+9): yes saves (on), no
 * goes back (0); a 0x100 back (sound 0x2F, 0); 2 saves (0x0883E530, +1 on, +2 0); 3 is the
 * leave prompt: yes refuses (sound 0x2F, +1 5), no or back returns to 0. A 0x50 frame keeping
 * s0 / s1. */
SFA_FUNC(0883EE34, card_save_menu) {
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    uint32_t t4 = get_reg(c, R_T4);
    gaddr sp = frame_alloc(c, 0x50);
    t4 = get_reg(c, R_T4);
    *W(sp + 64) = s1;
    const uint32_t G = 0x08E75910u, recs = 0x09517E38u, set = 0x08A123D8u, sets = 0x09524AF0u;
    *W(sp + 60) = s0;
    uint32_t m = ARG(0);
    ARG(0) = (uint32_t)S8(G + 53);
    ARG(1) = 0x08E70000u;
    ARG(2) = ARG(0) & 1;
    *W(sp + 68) = return_address(c);
    uint32_t pad = 0x08E75BA0u + (ARG(2) != 0 ? 0 : 0x2C);
    for (int k = 0; k < 11; k++) *W(sp + 16 + 4 * k) = *W(pad + 4 * k);
    ARG(1) = *W(pad + 36); ARG(2) = *W(pad + 28); ARG(3) = *W(pad + 32); ARG(0) = *W(pad + 40);
    call(c, f_08816AE4, 0x0883EEC8u);
    t4 = get_reg(c, R_T4);
    call(c, f_08818634, 0x0883EED0u);
    t4 = get_reg(c, R_T4);
    if (RESULT == 0) { *H(G + 10) = 0; goto out; }
    int32_t st = S8(m + 2);
    ARG(0) = (uint32_t)st;
    ARG(1) = st < 2;
    uint32_t press;
    if (st < 0) { ARG(1) = (uint32_t)st; goto out; }
    if (st == 0) {
        ARG(0) = sp + 0x10;
        ARG(1) = (uint32_t)S8(m + 5);
        ARG(2) = 6;
        call(c, f_0883E7F4, 0x0883EF48u);
        t4 = get_reg(c, R_T4);
        ARG(2) = sets;
        ARG(1) = sets;
        *B(m + 5) = (uint8_t)RESULT;
        ARG(2) = set; ARG(3) = recs;
        t4 = set_reg(c, R_T4, *W(sp + 28));
        for (ARG(0) = 0; (int32_t)ARG(0) < 3; ) {
            int32_t idx = S8(set + (uint32_t)S8(m + 5) * 3 + ARG(0));
            int64_t pr = (int64_t)idx * 0x354;
            c->lo = (uint32_t)pr; c->hi = (uint32_t)((uint64_t)pr >> 32);
            uint32_t src = c->lo + recs, dst = ARG(1);
            for (uint32_t o = 0; o < 0x354; o += 4) *W(dst + o) = *W(src + o);
            set_reg(c, R_T0, src); set_reg(c, R_T1, 0x350); set_reg(c, R_T2, 0); set_reg(c, R_T3, src + 0x350);
            RETURN(*W(src + 0x350)); set_reg(c, R_V1, dst + 0x350);
            t4 = get_reg(c, R_T4);
            ARG(0)++;
            set_reg(c, R_T0, (int32_t)ARG(0) < 3);
            ARG(1) += 0x354;
        }
        press = t4;
        ARG(0) = press & 0x100;
        if (press & 0x80) {
            ARG(0) = 0; ARG(1) = 0x39; ARG(2) = 0xC0;
            call(c, f_0887C4CC, 0x0883F004u);
            t4 = get_reg(c, R_T4);
            ARG(0) = (uint32_t)S8(m + 2) + 1;
            ARG(1) = 1;
            *B(m + 2) = (uint8_t)ARG(0);
            *B(m + 9) = 1;
        } else {
            uint32_t back = ARG(0);
            ARG(0) = 1;
            if (back != 0) { ARG(1) = 3; *B(m + 9) = 1; *B(m + 2) = 3; }
        }
        goto out;
    }
    if (st == 2) {
        ARG(0) = (uint32_t)S8(m + 1);
        *B(m + 2) = 0;
        *B(m + 1) = (uint8_t)(ARG(0) + 1);
        ARG(0) = m; call(c, f_0883E530, 0x0883F0A8u);
        t4 = get_reg(c, R_T4);
        goto out;
    }
    if (st > 3) { ARG(0) = st < 4; ARG(1) = st < 3; goto out; }
    /* 1 the save prompt, 3 the leave prompt: yes / no in +9 */
    ARG(0) = sp + 0x10;
    ARG(1) = (uint32_t)S8(m + 9);
    ARG(2) = 1;
    call(c, f_0883E7F4, st == 1 ? 0x0883F03Cu : 0x0883F0BCu);
    t4 = get_reg(c, R_T4);
    press = *W(sp + 28);
    ARG(0) = press;
    ARG(1) = press & 0x80;
    *B(m + 9) = (uint8_t)RESULT;
    if (ARG(1) != 0) {
        ARG(0) = (uint32_t)S8(m + 9);
        int yes = ARG(0) == 0;
        if (st == 1) {
            if (yes) { ARG(0) = (uint32_t)S8(m + 2) + 1; *B(m + 2) = (uint8_t)ARG(0); }
            else *B(m + 2) = 0;
        } else {
            ARG(0) = 0;
            if (yes) {
                ARG(1) = 0x2F; ARG(2) = 0xC0;
                call(c, f_0887C4CC, 0x0883F0E4u);
                t4 = get_reg(c, R_T4);
                ARG(0) = 5;
                *B(m + 1) = 5;
            } else *B(m + 2) = 0;
        }
        goto out;
    }
    ARG(0) = press & 0x100;
    if (st == 1) {
        uint32_t back = ARG(0);
        ARG(0) = 0;
        if (back != 0) {
            ARG(1) = 0x2F; ARG(2) = 0xC0;
            call(c, f_0887C4CC, 0x0883F088u);
            t4 = get_reg(c, R_T4);
            *B(m + 2) = 0;
        }
    } else if (ARG(0) != 0) *B(m + 2) = 0;
out:
    set_return_address(c, *W(sp + 68));
    frame_free(c, 0x50);
    t4 = get_reg(c, R_T4);
}


void f_08814670(Cpu *c);
void f_088148A4(Cpu *c);
void f_0881584C(Cpu *c);
void f_0881A614(Cpu *c);
void f_08821F9C(Cpu *c);
void f_08822EAC(Cpu *c);
void f_08823338(Cpu *c);
void f_088386B0(Cpu *c);
void f_0883BC78(Cpu *c);
void f_0887C6E4(Cpu *c);
void f_088D2B54(Cpu *c);
void f_089E0B64(Cpu *c);

/* (scene, arg): the team round's line-up screen set-up (the round block 0x09517A78, the
 * screen block 0x09524A90). After 0x08821F9C (and on the first pass 0x08814670, 0x088148A4,
 * 0x088386B0) the scene steps on (+6, +8 0). The roster 0x09524AA0 (32 halfwords) lists the
 * slot numbers (+4) of the entries whose bit is set in the round's +868 mask (by +856); the
 * four 0x09524A98 slots clear. The turn's entry (+860) gives up to three members (+8 / +12 /
 * +16 into 0x09524AE0..), each drawn by 0x0883BC78 (its place 0..2) and counted into
 * 0x09524A93; 0x09524A90 marks the current one (+894), 0x09524A91 0xFF, 0x09524A92 0. Two 0x81
 * objects (5, 6), then either the sound 0x108 (first pass) or the three 0x08823338 panels
 * (0x08B01F84 / 88 / 8C), the screen fade (0xFF0000FF to 0xFFCCCCCC), the camera 0x092E88A0
 * (+8 / +16 0x1400000, +18 / +22 from the 0x08A12330 pair by +856, +123 2), 0x092E5F78 +128
 * 0x60, and 0x0881A614, 0x0881584C, 0x088D2B54. A 0x40 frame keeping s0..s7 and fp. */
SFA_FUNC(0883C3A0, team_lineup_setup) {
    gaddr sp = frame_alloc(c, 0x40);
    static const int keep[] = { 16, 17, 18, 19, 20, 21, 22, 23, 30, 31 };
    for (int k = 0; k < 10; k++) *W(sp + 24 + 4 * k) = get_reg(c, keep[k]);
    const uint32_t T = 0x09517A78u, S = 0x09524A90u, roster = 0x09524AA0u, members = 0x09524AE0u;
    uint32_t scene = ARG(0), arg = ARG(1);
    set_s(c, 2, T);
    set_s(c, 4, arg);
    set_s(c, 0, scene);
    call(c, f_08821F9C, 0x0883C3E0u);
    set_s(c, 6, 0x09520000u);
    int first = (int32_t)*H(scene + 6) < 4;
    ARG(2) = scene;
    ARG(1) = S;
    set_s(c, 7, 0x09520000u);
    *W(sp + 20) = S;
    set_s(c, 1, 0xFFFFFFFFu);
    ARG(0) = (uint32_t)first;
    set_s(c, 3, 1);
    set_s(c, 0, roster);
    set_s(c, 5, members);
    *W(sp + 16) = scene;
    if (first) {
        set_reg(c, R_S8, scene);
        call(c, f_08814670, 0x0883C420u);
        call(c, f_088148A4, 0x0883C428u);
        ARG(0) = scene; ARG(1) = arg;
        call(c, f_088386B0, 0x0883C434u);
    }
    ARG(1) = (uint32_t)*H(scene + 6) + 1;
    *H(scene + 8) = 0;
    *H(scene + 6) = (uint16_t)ARG(1);
    uint32_t ents = *W(T + 852), turn = *W(T + 860);
    set_s(c, 4, ents);
    set_reg(c, R_S8, turn);
    for (uint32_t i = 0; i < 32; i++) *H(roster + 2 * i) = 0xFFFF;
    /* the roster: the slot of each entry the round's mask lets in */
    uint32_t n = 0;
    for (uint32_t j = 0; j < 32; j++) {
        ARG(3) = 1u << j;
        ARG(2) = *W(T + ((uint32_t)S8(T + 856) << 2) + 868) & ARG(3);
        if (ARG(2) != 0) {
            ARG(2) = (uint32_t)S8(*W(ents + (j << 2)) + 4);
            ARG(3) = roster + n * 2;
            *H(ARG(3)) = (uint16_t)ARG(2);
            n = (n + 1) & 0xFFFF;
        }
    }
    ARG(1) = 32; ARG(2) = 0;
    for (uint32_t i = 0; i < 4; i++) *H(0x09524A98u + 2 * i) = 0xFFFF;
    ARG(1) = 4; ARG(2) = 8;
    set_s(c, 1, S);
    *B(S + 1) = 0xFF;
    *B(S + 2) = 0;
    /* the turn's members: up to three slots, each drawn at its place */
    uint32_t count = 0;
    static const uint32_t ra[3] = { 0x0883C548u, 0x0883C580u, 0x0883C5B8u };
    for (uint32_t k = 0; k < 3; k++) {
        uint32_t slot = *W(turn + 8 + 4 * k);
        ARG(1) = slot << 16;
        *H(members + 2 * k) = (uint16_t)slot;
        ARG(0) = (uint32_t)(int32_t)(int16_t)slot;
        if ((int16_t)slot >= 0) {
            count = (count + 1) & 0xFFFF;
            set_s(c, 0, count);
            ARG(0) = *W(ents + ((uint32_t)S16(members + 2 * k) << 2));
            ARG(1) = k;
            call(c, f_0883BC78, ra[k]);
        } else set_s(c, 0, count);
        if (k < 2) ARG(0) = *W(turn + 12 + 4 * k);
    }
    *B(S + 3) = (uint8_t)count;
    *B(S) = 0;
    for (uint32_t k = 0; k < 3; k++) {
        ARG(0) = (uint32_t)S16(members + 2 * k);
        ARG(1) = (uint32_t)S16(T + 894);
        if (ARG(0) == ARG(1)) *B(S) = (uint8_t)k;
    }
    set_s(c, 0, 3);
    ARG(0) = 6;
    ARG(0) = 0x81; ARG(1) = 5; call(c, f_08822EAC, 0x0883C5FCu);
    ARG(0) = 0x81; ARG(1) = 6; call(c, f_08822EAC, 0x0883C608u);
    if ((int32_t)*H(*W(sp + 16) + 6) < 4) {
        ARG(0) = 0x108; call(c, f_0887C6E4, 0x0883C668u);
    } else {
        ARG(0) = 0x14; ARG(1) = 0; call(c, f_08823338, 0x0883C624u);
        *W(0x08B01F84u) = RESULT;
        *B(RESULT + 131) = 1;
        ARG(0) = 0x14; ARG(1) = 1; call(c, f_08823338, 0x0883C640u);
        *W(0x08B01F88u) = RESULT;
        ARG(0) = 4; ARG(1) = 4; call(c, f_08823338, 0x0883C654u);
        ARG(0) = 0x08B00000u;
        *W(0x08B01F8Cu) = RESULT;
    }
    ARG(0) = 0xFF0000FFu; ARG(1) = 0xFF0000FFu; ARG(2) = 0xFFCCCCCCu;
    call(c, f_089E0B64, 0x0883C680u);
    const uint32_t cam = 0x092E88A0u, pos = 0x08A12330u;
    *H(cam + 90) = 0;
    *B(cam + 123) = 2;
    *W(cam + 8) = 0x01400000u;
    *W(cam + 16) = 0x01400000u;
    *W(cam + 20) = 0;
    ARG(2) = pos;
    *H(cam + 18) = (uint16_t)S16(((uint32_t)S8(T + 856) << 2) + pos);
    ARG(3) = 0x092E0000u;
    ARG(1) = (uint32_t)S16(((uint32_t)S8(T + 856) << 2) + pos + 2);
    ARG(2) = 0x60;
    *H(cam + 22) = (uint16_t)ARG(1);
    ARG(0) = 0x092E5F78u;
    *H(0x092E5F78u + 128) = 0x60;
    call(c, f_0881A614, 0x0883C6F0u);
    call(c, f_0881584C, 0x0883C6F8u);
    call(c, f_088D2B54, 0x0883C700u);
    for (int k = 0; k < 10; k++) set_reg(c, keep[k], *W(sp + 24 + 4 * k));
    frame_free(c, 0x40);
}


void f_08837690(Cpu *c);
void f_0883F160(Cpu *c);

/* The current mode's (0x08E75910 +10) screen handler from the 0x08A12420 table on the screen
 * block 0x08B01FB8, then 0x08837690; 0x0883F160 pops the frame. */
SFA_FUNC(0883F124, mode_screen_handler) {
    c->r[29] -= 0x20;
    uint32_t mode = *H(0x08E75910u + 10);
    ARG(1) = *W(0x08A12420u + (mode << 2));
    ARG(0) = 0x08B00000u;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = 0x08B01FB8u;
    rt_call_indirect(c, ARG(1));
    call(c, f_08837690, 0x0883F160u);
    f_0883F160(c);
}



void f_0880A6CC(Cpu *c);
void f_0880A7B0(Cpu *c);
void f_0887C4CC(Cpu *c);

/* The continue prompt's two-line page and answer in its 0x30 frame (s0 the prompt block, s1
 * the pad; see 0x0883C880): the texts drawn, then 0x8080 goes on (sound 0x39, +0 on) or 0x100
 * confirms (sound 0x2F) to state 1 on the page the +28 / +29 / 0x08E75910 +118 choices make.
 * Returns 0. */
SFA_FUNC(0883C9D8, continue_prompt_page2) {
    uint32_t M = c->r[16], pad = c->r[17];
    ARG(0) = 0x089FE5D4u; ARG(1) = 0; ARG(2) = 0x7C; ARG(3) = 0xD0; c->r[8] = 0xB;
    call(c, f_0880A6CC, 0x0883C9F4u);
    ARG(0) = 3; ARG(1) = 0xB0; ARG(2) = 0xCC;
    call(c, f_0880A7B0, 0x0883CA04u);
    if (pad & 0x8080) {
        ARG(0) = 0; ARG(1) = 0x39; ARG(2) = 0xC0;
        call(c, f_0887C4CC, 0x0883CA20u);
        ARG(0) = (uint32_t)*H(M) + 1;
        *H(M) = (uint16_t)ARG(0);
    } else {
        ARG(0) = 0;
        if (pad & 0x100) {
            ARG(1) = 0x2F; ARG(2) = 0xC0;
            call(c, f_0887C4CC, 0x0883CA44u);
            ARG(1) = (uint32_t)S8(M + 29);
            ARG(0) = (uint32_t)S8(M + 28);
            if (ARG(1) != 0) {
                uint32_t pick = ARG(0);
                ARG(0) = 1;
                if (pick != 0) { ARG(1) = 2; *H(M) = 1; *H(M + 2) = 2; }
            } else {
                ARG(1) = ARG(0);
                ARG(0) = 1;
                *H(M) = 1;
                if (ARG(1) != 0) { ARG(0) = 2; *H(M + 2) = 2; }
                else {
                    ARG(1) = (uint32_t)S8(0x08E75910u + 118);
                    *H(M + 2) = ARG(1) != 0 ? 1 : 0;
                }
            }
        }
    }
    RETURN(0);
    uint32_t sp = c->r[29];
    c->r[16] = *W(sp + 32);
    c->r[17] = *W(sp + 36);
    c->r[31] = *W(sp + 40);
    c->r[29] += 0x30;
}



void f_088076C4(Cpu *c);
void f_088099D4(Cpu *c);
void f_0882235C(Cpu *c);
void f_08834318(Cpu *c);
void f_0883465C(Cpu *c);
void f_08836EBC(Cpu *c);
void f_0887C6E4(Cpu *c);
void f_088858D8(Cpu *c);
void f_0883465C(Cpu *c);

/* (game, side, f): a player not playing presses Start (side +6 / +70 the continue paths, which
 * 0x08834318 runs). On a select screen (f +341 0) it joins (0x0883465C), or the next waiting one
 * moves on (+69, 0x08836EBC); with a fight's continue (+56) the challenger flow: 0x088858D8
 * says, the 0x092E5100 block, f +341 + 1, game +38..+40 1, +92 / +93 0, then 0x0882235C,
 * 0x088099D4, 0x088076C4 and the music 0x104. In a fight (+341 set), game +39 bit 0x80 lets it
 * join at once with the game's timers cleared. f +412 is cleared after. hooks.c keeps others
 * out of R.DRAMATIC BATTLE. A 0x20 frame keeping s0..s2 and ra. */
SFA_FUNC_WRAPPED(08833DDC, player_presses_start, hooks_player_presses_start) {
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    gaddr sp = frame_alloc(c, 0x20);
    ARG(3) = (uint32_t)S8(ARG(1) + 6);
    c->r[8] = (uint32_t)S8(ARG(1) + 70);
    *W(sp + 24) = s2;
    s2 = set_s(c, 2, ARG(0));
    *W(sp + 20) = s1;
    ARG(0) = ARG(3) | c->r[8];
    s1 = set_s(c, 1, ARG(1));
    *W(sp + 16) = s0;
    *W(sp + 28) = return_address(c);
    s0 = set_s(c, 0, ARG(2));
    uint32_t g = get_s(c, 2), f = get_s(c, 0);
    if (ARG(0) != 0) {
        ARG(0) = g; ARG(1) = s1; ARG(2) = f;
        call(c, f_08834318, 0x08833E1Cu);
        goto out;
    }
    ARG(0) = (uint32_t)S8(f + 341);
    if (ARG(0) != 0) {
        /* in a fight */
        ARG(0) = (uint32_t)S8(g + 39) & 0x80;
        int now = ARG(0) != 0;
        ARG(0) = g;
        if (now) {
            ARG(1) = s1; ARG(2) = f;
            call(c, f_0883465C, 0x08833F18u);
            ARG(0) = 1;
            ARG(1) = 0;
            *H(g) = 1;
            *B(g + 38) = 0;
            ARG(0) = 0;
            static const uint8_t T[11] = { 22, 10, 20, 8, 18, 6, 16, 4, 14, 2, 12 };
            for (int i = 0; i < 11; i++) *H(g + T[i]) = 0;
        }
        *B(f + 412) = 0;
        goto out;
    }
    ARG(0) = (uint32_t)S8(g + 40) | (uint32_t)S8(g + 43) | (uint32_t)S8(g + 38);
    if (ARG(0) != 0) { *B(f + 412) = 0; goto out; }
    ARG(0) = (uint32_t)S8(g + 69);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(g + 53);
        ARG(1) = 3;
        if (ARG(0) != ARG(1)) { ARG(0) = f; call(c, f_08836EBC, 0x08833E74u); }
        ARG(0) = 0xFFFFFFFFu;
        *B(g + 69) = 0xFF;
    } else {
        ARG(0) = (uint32_t)S8(g + 56);
        int cont = ARG(0) != 0;
        ARG(0) = 1;
        if (!cont) {
            /* the challenger */
            ARG(1) = 0; call(c, f_088858D8, 0x08833EA8u);
            ARG(0) = 0x092E0000u;
            if (RESULT == 0) goto out;
            ARG(0) = 0x092E5100u;
            *B(ARG(0) + 10) = 0;
            ARG(0) = (uint32_t)S8(f + 341) + 1;
            ARG(1) = 1;
            *B(f + 341) = (uint8_t)ARG(0);
            *B(g + 39) = 1; *B(g + 40) = 1; *B(g + 38) = 1;
            *B(g + 93) = 0; *B(g + 92) = 0;
            call(c, f_0882235C, 0x08833EE0u);
            call(c, f_088099D4, 0x08833EE8u);
            call(c, f_088076C4, 0x08833EF0u);
            ARG(0) = 0x104; call(c, f_0887C6E4, 0x08833EF8u);
            goto out;
        }
    }
    ARG(0) = g; ARG(1) = s1; ARG(2) = f;
    call(c, f_0883465C, 0x08833E98u);
    *B(f + 412) = 0;
out:
    s0 = set_s(c, 0, *W(sp + 16));
    s1 = set_s(c, 1, *W(sp + 20));
    s2 = set_s(c, 2, *W(sp + 24));
    set_return_address(c, *W(sp + 28));
    frame_free(c, 0x20);
}



#define CLEARS 0x08A058A0u     /* the options piece: +80 the variant kinds, +82 the modes cleared, +512 the ISM-Pluses */

void f_08805564(Cpu *c);
void f_088099D4(Cpu *c);
void f_08814384(Cpu *c);
void f_088D7C4C(Cpu *c);

/* One ISM-Plus earned: entry e's +24 / +28 take the bit unless +24 already had it (v0 0), the bit's
 * number goes to 0x08B01F61 for the message and the clears' ISM-Plus word (+512) takes +24 (v0 1). */
static void earn_ism_plus(Cpu *c, uint32_t bit, uint32_t n)
{
    uint32_t e = ARG(2);
    ARG(0) = *W(e + 24);
    ARG(1) = bit;
    ARG(3) = ARG(0) & bit;
    ARG(0) |= bit;
    if (ARG(3) != 0) { RETURN(0); return; }
    *W(e + 24) = ARG(0);
    *W(e + 28) = ARG(0);
    ARG(0) = n;
    ARG(1) = 0x08B01F60u;
    *B(ARG(1) + 1) = (uint8_t)n;
    ARG(1) = CLEARS;
    ARG(0) = *W(e + 24);
    ARG(2) = *W(CLEARS + 512);
    RETURN(1);
    ARG(0) = ARG(2) | ARG(0);
    *W(CLEARS + 512) = ARG(0);
}

/* (gs, st): a mode cleared, at the end of its last fight. The fight state is reset (gs +2 5, its
 * timers 0; st +15 / +6 1, gs +43 1), st +50 is kept at 0x09358BE0, both sides' +1 / +336 / +424
 * cleared (0x092E3EA0, 0x092E4338). ARCADE (mode 0): gs +53 the winner's bit (1 << +337 of
 * st +116's fighter if st +112's +373, else of st +112's). Otherwise, unless 0x088D7C4C (st +69 3), the mode's
 * bit goes into the clears (+82): Dramatic 3 0x400 (0x800 too with st +150), Survival 7 its kind
 * (st +79 1..6: 0x20 0x40 0x100 0x80 0x200 0x10), 8 / 15 / 17 0x4 / 0x2 / 0x8 (and the variant
 * kinds +80 1 / 2 / 4 when gs +191), 18 (VS 100 KUMITE) the winner's wins (+478: 100 0x7000, 91..
 * 0x3000, 81.. 0x1000), 9 with gs +191 0x8000 when st +112's +373 is 0, else the fight starts over
 * (0x08814384). Then 0x088099D4 and 0x08805564(3). cheats_unlocks.c runs it with its forced bits
 * off. A 0x30 frame keeping s0..s4 and ra. */
SFA_FUNC_WRAPPED(0882AE20, mode_cleared, cheats_unlocks_mode_cleared) {
    gaddr s4 = get_s(c, 4);
    gaddr s3 = get_s(c, 3);
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    gaddr sp = frame_alloc(c, 0x30);
    uint32_t gs = ARG(0), st = ARG(1);
    ARG(2) = 5;
    *H(gs + 2) = 5;
    *H(gs + 10) = 0;
    *H(gs + 8) = 0;
    *H(gs + 6) = 0;
    *W(sp + 32) = s4;
    *H(gs + 4) = 0;
    s4 = set_s(c, 4, 1);
    *B(st + 15) = 1;
    *B(gs + 43) = 1;
    *B(gs + 72) = 0;
    *B(gs + 57) = 0;
    *B(gs + 69) = 0;
    *B(st + 6) = 1;
    *B(gs + 93) = 0;
    *B(gs + 92) = 0;
    ARG(2) = (uint32_t)S8(st + 50);
    *B(st + 84) = 0;
    *W(sp + 24) = s2;
    *B(st + 36) = 0;
    ARG(3) = 0x09360000u;
    s2 = set_s(c, 2, 0x092E3EA0u);
    *W(sp + 28) = s3;
    *H(0x09358BE0u) = (uint16_t)ARG(2);
    s3 = set_s(c, 3, 0x092E4338u);
    *B(s2 + 1) = 0;
    *B(s3 + 1) = 0;
    *B(s2 + 336) = 0;
    *B(s3 + 336) = 0;
    *H(s2 + 424) = 0;
    *H(s3 + 424) = 0;
    ARG(2) = (uint32_t)S8(gs + 114);
    *W(sp + 16) = s0;
    s0 = set_s(c, 0, gs);
    *W(sp + 20) = s1;
    *W(sp + 36) = return_address(c);
    s1 = set_s(c, 1, st);
    if (ARG(2) == 0) {
        /* ARCADE: the winner's bit */
        ARG(0) = *W(st + 112);
        ARG(1) = (uint32_t)S8(ARG(0) + 373);
        s1 = set_s(c, 1, *W(st + 116));
        ARG(0) = (uint32_t)S8((ARG(1) != 0 ? s1 : ARG(0)) + 337);
        ARG(0) = 1u << (ARG(0) & 31);
        *B(gs + 53) = (uint8_t)ARG(0);
        goto done;
    }
    call(c, f_088D7C4C, 0x0882AF04u);
    ARG(1) = 3;
    if (RESULT != 0) { *B(st + 69) = 3; goto done; }
    ARG(0) = (uint32_t)S8(gs + 114);
    ARG(2) = 7;
    if (ARG(0) == 3) {
        /* Dramatic */
        ARG(0) = CLEARS;
        *B(st + 69) = 0;
        ARG(1) = (uint32_t)S16(CLEARS + 82) | 0x400;
        *H(CLEARS + 82) = (uint16_t)ARG(1);
        ARG(1) = (uint32_t)S8(st + 150);
        if (ARG(1) == 0) goto done;
        ARG(1) = (uint32_t)S16(CLEARS + 82) | 0x800;
        *H(CLEARS + 82) = (uint16_t)ARG(1);
        goto done;
    }
    {
        int seven = ARG(0) == ARG(2);
        ARG(2) = 8;
        if (seven) {
            /* Survival: its kind's bit */
            ARG(0) = (uint32_t)S8(st + 79);
            ARG(2) = 4;
            int four = ARG(0) == ARG(2);
            ARG(2) = 5;
            if (!four && ARG(0) != ARG(2)) ARG(1) = 2;
            *B(st + 69) = (uint8_t)ARG(1);
            ARG(0) -= 1;
            ARG(1) = ARG(0) < 6u;
            {
                int kind = ARG(1) != 0;
                ARG(1) = 0x08A00000u;
                if (!kind) goto done;
            }
            ARG(2) = ARG(0);
            ARG(1) = CLEARS;
            ARG(0) = (uint32_t)S16(ARG(1) + 82);
            static const uint16_t kind_bit[6] = { 0x10, 0x20, 0x40, 0x100, 0x80, 0x200 };
            c->r[1] = ARG(2) >= 1 && ARG(2) <= 3 ? ARG(2) + 1 : 5;
            ARG(0) |= kind_bit[ARG(2)];
            *H(ARG(1) + 82) = (uint16_t)ARG(0);
            goto done;
        }
    }
    {
        /* 8 / 15 / 17: a clear bit and a variant kind */
        uint32_t clear = 0, kind = 0;
        if (ARG(0) == ARG(2)) { ARG(2) = 0xF; *B(st + 69) = (uint8_t)ARG(1); clear = 0x4; kind = 0x1; }
        else {
            ARG(2) = 0xF;
            if (ARG(0) == ARG(2)) { *B(st + 69) = (uint8_t)ARG(1); clear = 0x2; kind = 0x2; }
            else {
                ARG(1) = 0x11;
                int seventeen = ARG(0) == ARG(1);
                ARG(1) = 0x12;
                if (seventeen) { ARG(0) = 2; *B(st + 69) = 2; clear = 0x8; kind = 0x4; }
            }
        }
        if (clear) {
            s1 = set_s(c, 1, CLEARS);
            ARG(0) = (uint32_t)S16(CLEARS + 82) | clear;
            *H(CLEARS + 82) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)S8(gs + 191);
            if (ARG(0) == 0) goto done;
            ARG(0) = (uint32_t)S8(CLEARS + 80) | kind;
            *B(CLEARS + 80) = (uint8_t)ARG(0);
            goto done;
        }
    }
    {
        int kumite = ARG(0) == ARG(1);
        ARG(1) = 9;
        if (kumite) {
            /* VS 100 KUMITE: by the winner's wins */
            ARG(0) = 4;
            *B(st + 69) = 4;
            ARG(0) = (uint32_t)S8(0x08E75945u) & 1;
            s2 = set_s(c, 2, ARG(0) == 0 ? *H(s3 + 478) : *H(s2 + 478));
            ARG(0) = 100;
            uint32_t bit;
            if (s2 == ARG(0)) bit = 0x7000;
            else {
                ARG(0) = (int32_t)s2 < 91;
                if (ARG(0) == 0) bit = 0x3000;
                else {
                    ARG(0) = (int32_t)s2 < 81;
                    int few = ARG(0) != 0;
                    ARG(0) = 0x08A00000u;
                    if (few) goto done;
                    bit = 0x1000;
                }
            }
            ARG(0) = CLEARS;
            ARG(1) = (uint32_t)S16(CLEARS + 82) | bit;
            *H(CLEARS + 82) = (uint16_t)ARG(1);
            goto done;
        }
    }
    if (ARG(0) != ARG(1)) goto done;
    ARG(0) = (uint32_t)S8(gs + 191);
    if (ARG(0) == 0) goto done;
    ARG(0) = (uint32_t)S8(*W(st + 112) + 373);
    {
        int over = ARG(0) != 0;
        ARG(0) = 2;
        if (!over) {
            *B(st + 69) = 2;
            ARG(0) = CLEARS;
            ARG(1) = (uint32_t)S16(CLEARS + 82) | 0x8000;
            *H(CLEARS + 82) = (uint16_t)ARG(1);
            goto done;
        }
    }
    /* the fight starts over */
    *B(gs + 43) = 1;
    *B(st + 6) = 0;
    *B(st + 4) = 1;
    *B(gs + 72) = 0;
    *B(gs + 69) = 0;
    *B(gs + 125) = 0;
    *B(st + 81) = 0;
    *B(st + 15) = 1;
    *B(st + 37) = 1;
    call(c, f_08814384, 0x0882B1C0u);
    *B(s1 + 4) = 1;
    ARG(0) = 4;
    *H(s0 + 2) = 4;
    *H(s0 + 4) = 0;
    *H(s0 + 8) = 0;
done:
    call(c, f_088099D4, 0x0882B1DCu);
    ARG(0) = 3;
    call(c, f_08805564, 0x0882B1E4u);
    s0 = set_s(c, 0, *W(sp + 16));
    s1 = set_s(c, 1, *W(sp + 20));
    s2 = set_s(c, 2, *W(sp + 24));
    s3 = set_s(c, 3, *W(sp + 28));
    s4 = set_s(c, 4, *W(sp + 32));
    set_return_address(c, *W(sp + 36));
    frame_free(c, 0x30);
}

/* (gs, st): the ISM-Pluses an entry earns at a mode's end. The side's entry (0x092E3EA0 / 0x092E4338
 * by gs +53 bit 0, +784) adds its ISM-Pluses (+24) to the clears' word when its +0 and +58 hold; then
 * the winner's entry (st +112's +784, with +0 and +58) earns the mode's: ARCADE 0x8000 (15), Survival
 * kinds 1 / 2 / 3 / 6 0x100000 / 0x200000 / 0x400000 / 0x20000 (20 21 22 17), VS 100 KUMITE with 100
 * wins 0x1000000 (24), 17 0x800000 (23) with gs +191 else 0x80000 (19), 9 with gs +191 0x4000000 (26),
 * Dramatic with st +150 0x8000000 (27). v0 1 when one was earned. cheats_unlocks.c runs it with its
 * forced bits off. */
SFA_FUNC_WRAPPED(0883B800, entry_ism_pluses, cheats_unlocks_ism_pluses) {
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1), t2 = get_reg(c, R_T2);
    uint32_t gs = ARG(0), st = ARG(1);
    ARG(2) = (uint32_t)S8(gs + 53) & 1;
    ARG(2) = *W((ARG(2) == 0 ? 0x092E4338u : 0x092E3EA0u) + 784);
    if (ARG(2) == 0) goto none;
    ARG(3) = (uint32_t)S8(ARG(2));
    if (ARG(3) != 0) {
        ARG(3) = (uint32_t)S8(ARG(2) + 58);
        int on = ARG(3) != 0;
        ARG(3) = 0x08A00000u;
        if (on) {
            ARG(2) = *W(ARG(2) + 24);
            ARG(3) = CLEARS;
            t0 = set_reg(c, R_T0, *W(CLEARS + 512));
            ARG(2) = t0 | ARG(2);
            *W(CLEARS + 512) = ARG(2);
        }
    }
    ARG(2) = *W(*W(st + 112) + 784);
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2);
    if (ARG(2) == 0) goto none;
    ARG(3) = (uint32_t)S8(ARG(2));
    if (ARG(3) == 0) goto none;
    ARG(3) = (uint32_t)S8(ARG(2) + 58);
    if (ARG(3) == 0) goto none;
    t1 = set_reg(c, R_T1, (uint32_t)S8(gs + 114));
    t0 = set_reg(c, R_T0, 7);
    if (t1 == 0) {
        /* ARCADE (tested in a1, not a3) */
        uint32_t e = ARG(2);
        ARG(0) = *W(e + 24);
        ARG(1) = ARG(0) & 0x8000;
        ARG(0) |= 0x8000;
        if (ARG(1) != 0) goto none;
        *W(e + 24) = ARG(0);
        *W(e + 28) = ARG(0);
        ARG(0) = 0xF;
        *B(0x08B01F61u) = 0xF;
        ARG(1) = CLEARS;
        ARG(0) = *W(e + 24);
        ARG(2) = *W(CLEARS + 512);
        RETURN(1);
        ARG(0) = ARG(2) | ARG(0);
        *W(CLEARS + 512) = ARG(0);
        return;
    }
    if (t1 == t0) {
        /* Survival: kinds 1 and 2 */
        ARG(3) = (uint32_t)S8(st + 79);
        RETURN(1);
        t2 = set_reg(c, R_T2, 2);
        if (ARG(3) == RESULT) { earn_ism_plus(c, 0x100000, 0x14); return; }
        t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2);
        if (ARG(3) == t2) { earn_ism_plus(c, 0x200000, 0x15); return; }
        t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2);
    }
    ARG(3) = 0x12;
    if (t1 == t0) {
        /* Survival: kinds 3 and 6 */
        ARG(3) = (uint32_t)S8(st + 79);
        t0 = set_reg(c, R_T0, 3);
        int three = ARG(3) == t0;
        t0 = set_reg(c, R_T0, 6);
        if (three) { earn_ism_plus(c, 0x400000, 0x16); return; }
        t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2);
        int six = ARG(3) == t0;
        ARG(3) = 0x12;
        if (six) { earn_ism_plus(c, 0x20000, 0x11); return; }
        t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2);
    }
    {
        int kumite = t1 == ARG(3);
        ARG(3) = 0x11;
        if (kumite) {
            /* VS 100 KUMITE: with 100 wins */
            ARG(0) = (uint32_t)S8(0x08E75945u) & 1;
            ARG(0) = *H((ARG(0) == 0 ? 0x092E4338u : 0x092E3EA0u) + 478);
            ARG(1) = 100;
            if (ARG(0) != ARG(1)) goto none;
            earn_ism_plus(c, 0x1000000, 0x18);
            t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2);
            return;
        }
    }
    {
        int seventeen = t1 == ARG(3);
        ARG(3) = 9;
        if (seventeen) {
            ARG(1) = (uint32_t)S8(gs + 191);
            if (ARG(1) != 0) earn_ism_plus(c, 0x800000, 0x17);
            else earn_ism_plus(c, 0x80000, 0x13);
            t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2);
            return;
        }
    }
    if (t1 == ARG(3)) {
        ARG(0) = (uint32_t)S8(gs + 191);
        if (ARG(0) == 0) goto none;
        earn_ism_plus(c, 0x4000000, 0x1A);
        t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2);
        return;
    }
    ARG(0) = 3;
    if (t1 != ARG(0)) goto none;
    ARG(0) = (uint32_t)S8(st + 150);
    if (ARG(0) == 0) goto none;
    earn_ism_plus(c, 0x8000000, 0x1B);
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2);
    return;
none:
    RETURN(0);
}


#define P1    0x092E3EA0u
#define P2    0x092E4338u
#define PART1 0x092E47D0u
#define PART2 0x092E4C68u

void f_08825908(Cpu *c);

/* (attacker, hit): unless the hit has +2, every gauge fills (0x08825908 for the four fighter slots)
   when the attack (+119 / +137) or the hit (+79) asks for it or in mode 2 (+114); otherwise only the
   partners' slots fill, and only with the attacker's +191. */
SFA_FUNC(0882581C, gauges_fill_after_hit) {
    gaddr a = ARG(0), h = ARG(1);
    uint32_t ra = return_address(c), s0 = get_s(c, 0), s1 = get_s(c, 1);
    frame_alloc(c, 0x20);
    *W(frame_at(c, 20)) = s1;
    set_s(c, 1, a);
    *W(frame_at(c, 16)) = s0; *W(frame_at(c, 24)) = ra;
    set_s(c, 0, h);
    static const uint32_t slots[4] = { P1, P2, PART1, PART2 };
    static const uint32_t backs[4] = { 0x08825884u, 0x08825898u, 0x088258ACu, 0x088258C0u };
    if (S16(h + 2) == 0) {
        int first = -1;
        if (S8(a + 119) != 0 || S8(a + 137) != 0 || S8(h + 79) != 0 || S8(a + 114) == 2) first = 0;
        else if (S8(a + 191) != 0) first = 2;
        if (first == 0)
            for (int i = 0; i < 4; i++) { ARG(0) = a; ARG(1) = h; ARG(2) = slots[i]; call(c, f_08825908, backs[i]); }
        else if (first == 2) {
            ARG(0) = a; ARG(1) = h; ARG(2) = PART1; f_08825908(c);
            ARG(0) = a; ARG(1) = h; ARG(2) = PART2; f_08825908(c);
        }
    }
    set_s(c, 0, s0); set_s(c, 1, s1); set_return_address(c, ra);
    frame_free(c, 0x20);
}


void f_0880B6CC(Cpu *c);
void f_08837690(Cpu *c);
void f_088379B8(Cpu *c);
void f_08887AFC(Cpu *c);

/* (record): the step 0x08AB76D8[+4], then object lists 1 - 3 and the end of the frame. */
SFA_FUNC(089DEF3C, step_76d8_then_frame) {
    gaddr r = ARG(0);
    uint32_t fn = *W(0x08AB76D8u + (uint32_t)*H(r + 4) * 4);
    c->r[29] -= 0x20;
    ARG(2) = fn; ARG(3) = 0x08AB76D8u;
    rt_call_indirect(c, fn);
    f_08837690(c);
    f_088379B8(c);
    f_08887AFC(c);
    f_0880B6CC(c);
    c->r[29] += 0x20;
}

/* (object, kind, x, y): set up: +9 the kind, +24 = 7, +86 = 8, x / y (+16 / +20) in whole pixels,
   +11 - +15 / +38 / +148 cleared. */
SFA_FUNC(08881D9C, setup_kind_at) {
    gaddr o = ARG(0);
    *B(o + 9) = (uint8_t)ARG(1);
    *H(o + 24) = 7;
    *B(o + 13) = 0; *B(o + 12) = 0;
    *H(o + 38) = 0;
    *B(o + 15) = 0; *B(o + 14) = 0; *B(o + 11) = 0;
    *W(o + 16) = (uint32_t)(int32_t)(int16_t)ARG(2) << 16;
    *W(o + 20) = (uint32_t)(int32_t)(int16_t)ARG(3) << 16;
    *H(o + 86) = 8;
    *W(o + 148) = 0;
}


#include "../object/step.h"

SFA_FUNC(088251F0, step_088251F0) { run_step(c, *H(ARG(0) + 8), 0x08A0E208u, 6, 0x08825218u); }

SFA_FUNC(0883A7CC, step_0883A7CC) { run_step(c, *H(ARG(0) + 8), 0x08A122D4u, 6, 0x0883A7F4u); }

SFA_FUNC(0883D4D4, step_0883D4D4) { run_step(c, (uint32_t)S8(ARG(0) + 1), 0x08A123B4u, 5, 0x0883D4FCu); }

SFA_FUNC(0883E0EC, step_0883E0EC) { run_step(c, (uint32_t)S8(ARG(0) + 1), 0x08A12400u, 5, 0x0883E114u); }

SFA_FUNC(0883F4E0, step_0883F4E0) { run_step(c, *B(ARG(0) + 3), 0x08A12430u, 5, 0x0883F508u); }

SFA_FUNC(0883F514, step_0883F514) { run_step(c, *B(ARG(0) + 4), 0x08A12458u, 5, 0x0883F53Cu); }

SFA_FUNC(0883F648, step_0883F648) { run_step(c, *B(ARG(0) + 4), 0x08A12464u, 5, 0x0883F670u); }

SFA_FUNC(0883F844, step_0883F844) { run_step(c, *B(ARG(0) + 4), 0x08A1247Cu, 5, 0x0883F86Cu); }

SFA_FUNC(0883F8F0, step_0883F8F0) { run_step(c, *B(ARG(0) + 4), 0x08A12488u, 5, 0x0883F918u); }

SFA_FUNC(0883F9EC, step_0883F9EC) { run_step(c, *B(ARG(0) + 4), 0x08A124C4u, 5, 0x0883FA14u); }

SFA_FUNC(0883FA9C, step_0883FA9C) { run_step(c, *B(ARG(0) + 4), 0x08A124D0u, 5, 0x0883FAC4u); }

SFA_FUNC(0883FD10, step_0883FD10) { run_step(c, *B(ARG(0) + 4), 0x08A12520u, 5, 0x0883FD38u); }

SFA_FUNC(0883FDA8, step_0883FDA8) { run_step(c, *B(ARG(0) + 4), 0x08A1252Cu, 5, 0x0883FDD0u); }

SFA_FUNC(0883FE48, step_0883FE48) { run_step(c, *B(ARG(0) + 4), 0x08A12538u, 5, 0x0883FE70u); }

SFA_FUNC(0883FF78, step_0883FF78) { run_step(c, *B(ARG(0) + 4), 0x08A12544u, 5, 0x0883FFA0u); }

SFA_FUNC(088403E0, step_088403E0) { run_step(c, *B(ARG(0) + 4), 0x08A129CCu, 5, 0x08840408u); }

SFA_FUNC(0884095C, step_0884095C) { run_step(c, *B(ARG(0) + 3), 0x08A12A2Cu, 5, 0x08840984u); }

SFA_FUNC(088D2724, step_088D2724) { run_step(c, *B(ARG(0) + 4), 0x08A3D338u, 5, 0x088D274Cu); }

SFA_FUNC(088D2914, step_088D2914) { run_step(c, *B(ARG(0) + 4), 0x08A3E5F0u, 5, 0x088D293Cu); }



#define WRAP20(back, fn) wrap(c, 0x20, 16, back, fn)

void f_08831B34(Cpu *c);

/* one each */
SFA_FUNC(088250D4, call_08831B34) { WRAP20(0x088250E4u, f_08831B34); }

/* (record): +2 on by 1, +4 - +10 cleared. */
SFA_FUNC(088BC144, count_2_clear_4_to_10) {
    gaddr r = ARG(0);
    uint16_t n = *H(r + 2);
    *H(r + 4) = 0;
    *H(r + 2) = (uint16_t)(n + 1);
    *H(r + 6) = 0; *H(r + 8) = 0; *H(r + 10) = 0;
}

