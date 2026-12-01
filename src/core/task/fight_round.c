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
    if (c->r[2] != 0 && n < 8) { ARG(0) = x; ARG(1) = y; f_08826EC4(c); return; }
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
    if (c->r[2] != 0) { ARG(0) = 3; ARG(1) = 1; f_08823338(c); ok = c->r[2] != 0; }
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
    *B(y + 12) = (uint8_t)c->r[2];
    if ((int8_t)c->r[2] == 0) {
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
    if (c->r[2] == 0) return;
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
    if (c->r[2] == 0) { ARG(0) = x; ARG(1) = y; ARG(2) = fighter; f_08834150(c); return; }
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
    if (c->r[2] != 0) {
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
            if (c->r[2] != 0) { ARG(0) = y; f_088D63E8(c); }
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
    if (ask) { ARG(0) = x; ARG(1) = y; f_0883B800(c); came = c->r[2] != 0; }
    if (came) *H(x + 4) = 9;
    else if (next) *H(x + 4) = (uint16_t)(*H(x + 4) + 1);
    else *H(x + 4) = 8;
}

/* (x, y): with x's +93 set 0x089DEBE8. Otherwise a challenger coming in moves x's +4 on with 0xB4 at
   +18; without one 0x08813770 and 0x08814384 run and x's first word moves on with +4 and +18 cleared.
   Both clear +20 and end with 0x08821F9C and a fade in. */
SFA_FUNC(089DECE0, step_by_challenger_b) {
    uint32_t back = c->r[31];   /* the return address comes back as the PSP code leaves it */
    gaddr x = ARG(0), y = ARG(1);
    if (S8(x + 93) != 0) { ARG(0) = y; ARG(1) = y; f_089DEBE8(c); c->r[31] = back; return; }
    ARG(0) = x; ARG(1) = y; f_0883B800(c);
    if (c->r[2] != 0) {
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
    c->r[31] = back;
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
        if (c->r[2] != 0) ending = f_08826A14;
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
        if (c->r[2] == 0 || at >= length) break;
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
    if (c->r[2] != 0) { RETURN((uint32_t)(int32_t)S8(BATTLE + B_TEAM)); return; }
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
            *B(BATTLE + B_TEAM) = (uint8_t)c->r[2];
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
    *B(out + 1) = (uint8_t)S8(0x08A0E324u + ((uint32_t)row << 5) + (c->r[2] & 0x1F));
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
    *B(out + 1) = (uint8_t)S8(0x08A0E549u + ((uint32_t)row << 5) + (c->r[2] & 0x1F));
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
    if (c->r[2] != 0) { *H(game + 6) = 4; *H(game + 18) = 0; return; }
    ARG(0) = (uint32_t)S8(winner + F_CHARACTER); f_0882E110(c);
    if (S8(winner + 373) == 0 && (S16(winner + 426) & 3) == 3) {
        f_08821368(c);
        *H(battle + 102) = (uint16_t)(c->r[2] & 3);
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
    c->r[6] = *H(game + 4) + 1u; c->r[7] = 0x3C;
    *H(game + 4) = (uint16_t)c->r[6];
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
    *W(battle + 92) = c->r[2];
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
        count = c->r[2] != 0;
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
    if (c->r[2] == 0) return;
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
    *H(CPU_TIMING) = (uint16_t)(timing - S8(TIMING_CHANCES + (c->r[2] & 0x1F)));
}

/* ---- three texts of the option screen ---- */

#define OPTION_TEXTS   0x08A12244u   /* three of 12 bytes: the text, +4 its font, +6 x, +8 y */
#define OPTION_TITLE   0x089FE5B0u

void f_0880A6CC(Cpu *c);   /* (text, font, x, y, colour): a text shown */

static void text_fr(Cpu *c, gaddr t, uint32_t font, uint32_t x, uint32_t y, uint32_t colour) {
    ARG(0) = t; ARG(1) = font; ARG(2) = x; ARG(3) = y; c->r[8] = colour; f_0880A6CC(c);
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
    ARG(0) = winner; ARG(1) = c->r[2]; f_08830348(c);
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
    if (layout < 2) c->r[2] = (uint32_t)layout;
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
    if (c->r[2] == 0 || S8(battle + 52) != 0) return;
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
    if (S8(b + F_579) != 0) { ARG(0) = a; ARG(1) = d; ARG(2) = out; ARG(3) = a; c->r[8] = (uint32_t)(int32_t)S8(b + F_579); f_0881EB14(c); return; }
    if (S8(d + F_579) != 0) { ARG(0) = a; ARG(1) = b; ARG(2) = out; ARG(3) = a; c->r[8] = (uint32_t)(int32_t)S8(d + F_579); f_0881EB14(c); return; }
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
    if (c->r[2] == 0) return 0;
    *W(c->r[2] + (name ? NAME_FIGHTER : MARKER_FIGHTER)) = fighter;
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
    if (c->r[2] == 0) {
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
                if (c->r[2] != 0) *B(first + F_RESET_336) = 2;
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
    c->r[29] -= 0x30;
    gaddr three = c->r[29] + 16;
    switch (S16(BATTLE + Y_LAYOUT)) {
    case 1: *W(three) = fighter_at(0); *W(three + 4) = fighter_at(2); *W(three + 8) = fighter_at(3); break;
    case 2: *W(three) = fighter_at(1); *W(three + 4) = fighter_at(2); *W(three + 8) = fighter_at(3); break;
    case 3: *W(three) = fighter_at(0); *W(three + 4) = fighter_at(1); *W(three + 8) = fighter_at(2); break;
    }
    if ((uint32_t)(int32_t)S8(FREE_32) >= 0x11u) {
        for (gaddr p = PIECES_17; p < PIECES_17 + 17 * 3; p += 3) {
            ARG(0) = 0x47; ARG(1) = *B(p) & 0x7F; f_08822EAC(c);
            gaddr o = c->r[2];
            *W(o + NAME_FIGHTER) = *W(three + *B(p + 1) * 4);
            *B(o + 10) = *B(p + 2);
        }
    }
    ARG(0) = 0xA; ARG(1) = 0; f_08823338(c);
    c->r[29] += 0x30;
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
        ARG(0) = d; ARG(1) = b; ARG(2) = left; ARG(3) = right; c->r[8] = left; c->r[9] = right; f_0881E760(c);
    } else if (S8(b + F_SPAN_579) != 0) {
        ARG(0) = a; ARG(1) = d; ARG(2) = left; ARG(3) = right; c->r[8] = a; c->r[9] = right; f_0881E760(c);
    } else if (S8(d + F_SPAN_579) != 0) {
        ARG(0) = a; ARG(1) = b; ARG(2) = left; ARG(3) = right; c->r[8] = a; c->r[9] = (uint32_t)(int32_t)S8(d + F_SPAN_579); f_0881E760(c);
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
                v += c->r[2] != 0 ? k * 5 : k * 60;
            }
            if ((uint32_t)(S8(STAGE_NUMBER) - 1) < 6u) v += 200;
        }
        *W(RESULTS + 4) = (uint32_t)(v * 100);
        ARG(0) = g; ARG(1) = rec; f_0882BD04(c);
        *W(RESULTS + 8) = c->r[2];
        int64_t m = (int64_t)(int32_t)c->r[2] * v;
        c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
        v = (int32_t)c->lo;
        if (S8(g + G_VERSUS_137) == 0) {
            ARG(0) = g; ARG(1) = rec; f_088301F4(c);
            int32_t t = (int32_t)c->r[2];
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
    if (c->r[2] != 0) {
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
    uint32_t ra = c->r[31];
    ARG(0) = 0x60; ARG(1) = h; c->r[31] = 0x0882DE74u;
    rt_call_indirect(c, h);
    c->r[31] = ra;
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
        *H(wait) = *H(PARTNER_WAITS + (c->r[2] & 0xF) * 2);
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
    DIV(c, c->r[2], 3);
    *B(kind) = (uint8_t)(c->hi - 1);
    int32_t ch;
    do {
        f_08821368(c);
        DIV(c, c->r[2], 0x2A);
        ch = (int8_t)c->hi;
        ARG(0) = (uint32_t)ch & 0xFF; ARG(1) = 0; ARG(2) = OPPONENT_OK; f_0882F024(c);
    } while (c->r[2] == 0);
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
    if (c->r[2] == 0 && n == 0x29) {
        f_08821368(c);
        DIV(c, c->r[2], 0x29);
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
    *H(y + 100) = (uint16_t)c->r[2];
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
            uint32_t last_kind = c->r[2];
            ARG(0) = ch; f_08831798(c);
            if (last_kind == c->r[2]) { RETURN(0); return; }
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
        DIV(c, c->r[2], 0x2A);
        ch = c->hi & 0xFF;
        ARG(0) = ch; ARG(1) = n; ARG(2) = *W(CPU_AVOID_LISTS + ((uint32_t)(int32_t)S8(f + F_CHARACTER) << 2)); f_0882F024(c);
    } while (c->r[2] == 0);
    RETURN(ch);
}

/* (fighter, n): the CPU's next opponent from the fighter's rows: a row is taken when a random number
   comes under its chance for n and its character is allowed (against an empty list, kept on the stack
   as the PSP code passes it); gives that row's character, or 0xFF. */
SFA_FUNC(0882EF74, cpu_pick_rows) {
    gaddr f = ARG(0);
    uint32_t n = ARG(1) & 0xFF;
    gaddr row = *W(CPU_ROWS + ((uint32_t)(int32_t)S8(f + F_CHARACTER) << 2));
    c->r[29] -= 0x30;
    gaddr none = c->r[29] + 16;
    *B(none) = 0xFF;
    for (; *B(row) != 0xFF; row += 11) {
        f_08821368(c);
        if ((int32_t)c->r[2] >= (int32_t)*B(row + n + 1)) continue;
        ARG(0) = *B(row); ARG(1) = n; ARG(2) = none; f_0882F024(c);
        if (c->r[2] != 0) break;
    }
    RETURN(*B(row));
    c->r[29] += 0x30;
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
        gaddr second = c->r[2];
        *W(second + 20) = 0x1000000u; *W(second + 100) = 0xFFF00000u;
        ARG(0) = 0xD; ARG(1) = 6; f_08822EAC(c);
        gaddr third = c->r[2];
        *W(third + 20) = 0; *W(third + 100) = 0x100000u; *B(third + 10) = 1;
    }
    ARG(0) = 4; ARG(1) = 1; f_08823338(c);
    gaddr n = c->r[2];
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
            if (c->r[2] == 0xFF) { ARG(0) = f; ARG(1) = i; f_0882EEE8(c); }
            *B(out) = (uint8_t)c->r[2];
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
    c->r[29] -= 0x50;
    gaddr pad = c->r[29] + 16, from = (S8(o + 53) & 1) ? GRID_PAD_1 : GRID_PAD_2;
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
    c->r[29] += 0x50;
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
    uint32_t back = c->r[31];
    c->r[29] -= 0x20;
    if (*H(a + 6) == 0) f_088BDE40(c); else f_088BDFBC(c);
    f_0880B6CC(c);
    c->r[29] += 0x20;
    c->r[31] = back;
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
    if (c->r[2] != 0) {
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
                if (c->r[2] != 0) {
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
    c->r[29] -= 0x80;
    gaddr copy = c->r[29] + 60;
    for (int i = 0; i < 11; i++) *W(copy + 4 * i) = *W(pad + 4 * i);
    if (*B(o + 1) != 0xFF) grid_axis(c, o + 1, o + 2, o + 4, *W(copy + 12), *W(copy + 4), 8, 4);
    if (*B(o) != 0xFF) grid_axis(c, o, o + 3, o + 6, *W(copy + 12), *W(copy + 4), 2, 1);
    c->r[29] += 0x80;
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
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(1);
    f_0882B578(c);
    ARG(0) = 0xFFFFFFFFu;
    *B(c->r[16] + 4) = 0xFF;
    f_08821F9C(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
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
    f_08821F58(c);
    c->r[16] = *W(c->r[29] + 24); c->r[17] = *W(c->r[29] + 28); c->r[18] = *W(c->r[29] + 32);
    c->r[19] = *W(c->r[29] + 36); c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* (obj): the handler its +6 (a half-word) picks from the table at 0x08A12348, then 0x088D2B5C (0x20
   frame; the handler left in a2, the table in a3). */
SFA_FUNC(0883BC3C, step_by_6_then_d2b5c) {
    c->r[29] -= 0x20;
    c->r[7] = 0x08A12348u;
    c->r[6] = *W((*H(ARG(0) + 6) << 2) + 0x08A12348u);
    *W(c->r[29] + 16) = c->r[31];
    rt_call_indirect(c, c->r[6]);
    f_088D2B5C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): moved by +96 until its +18 is 0x100, then 0x088215C4 (0x20 frame). */
SFA_FUNC(0883F60C, move_x_to_100_then_215c4) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S16(ARG(0) + 18);
    ARG(2) = 0x100;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0x100) {
        ARG(2) = *W(ARG(0) + 96);
        ARG(1) = *W(ARG(0) + 16) + ARG(2);
        *W(ARG(0) + 16) = ARG(1);
    }
    f_088215C4(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (rec): +0 = 1, +2 = 2, +4 = 4, +6..+10 cleared, then 0x0880ABD4 (0x10 frame). */
SFA_FUNC(088D218C, rec_124_then_abd4) {
    c->r[29] -= 0x10;
    c->r[6] = 2;
    *H(ARG(0)) = 1;
    c->r[5] = 4;
    *H(ARG(0) + 2) = 2;
    *H(ARG(0) + 4) = 4;
    *H(ARG(0) + 6) = 0;
    *H(ARG(0) + 8) = 0;
    *W(c->r[29]) = c->r[31];
    *H(ARG(0) + 10) = 0;
    f_0880ABD4(c);
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}



/* How many of the two fighters (0x092E3EA0, 0x092E4338) have 10 at +338: the first sets v0 to 1 (v0
   is left as it was when it does not), the second adds one. */
SFA_FUNC(08961384, count_338_is_10) {
    ARG(1) = (uint32_t)S8(0x092E3EA0u + 338);
    if (ARG(1) == 10) c->r[2] = 1;
    ARG(1) = (uint32_t)S8(0x092E4338u + 338);
    if (ARG(1) == 10) c->r[2] += 1;
}

/* (rec, mask): 0 when the rec's kind (+0) is 0; otherwise its +12 masked by mask | 0x80 (mask |
   0x280 for kind 2), as a half-word. */
SFA_FUNC(088331E4, rec_bits_by_kind) {
    ARG(2) = *H(ARG(0));
    ARG(1) &= 0xFFFF;
    c->r[2] = 0;
    if (ARG(2) == 0) return;
    ARG(1) = (ARG(2) == 2 ? ARG(1) | 0x280u : ARG(1) | 0x80u) & 0xFFFF;
    c->r[2] = *W(ARG(0) + 12) & ARG(1);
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

static void frame_s0_out(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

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
    c->r[29] -= 0x20;
    ARG(0) = 5;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0;
    f_08822F8C(c);
    c->r[16] = c->r[2];
    ARG(0) = 0x80;
    *H(c->r[16] + 26) = 0x80;
    *H(c->r[16] + 30) = 0;
    ARG(0) = 0x10000;
    *W(c->r[16] + 20) = 0x10000;
    f_08821368(c);
    ARG(0) = c->r[2] & 3;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    frame_s0_out(c);
}



void f_0880ABD4(Cpu *c);
void f_08822EAC(Cpu *c);
void f_08823338(Cpu *c);

static void frame_out(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails444(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, rec): unless the obj's +93 is set, the byte at 0x092E891B cleared, the obj's next step (+8,
 * +10 cleared), the rec's +36 cleared and 0x0880ABD4 (rec, obj) (0x10 frame). */
SFA_FUNC(0883B0D0, next_then_abd4) {
    c->r[29] -= 0x10;
    c->r[6] = ARG(1);
    c->r[7] = (uint32_t)S8(ARG(0) + 93);
    c->r[5] = ARG(0);
    *W(c->r[29]) = c->r[31];
    ARG(0) = c->r[6];
    if (c->r[7] == 0) {
        c->r[6] = 0x092E88A0u;
        *B(0x092E88A0u + 123) = 0;
        c->r[6] = *H(c->r[5] + 8);
        *H(c->r[5] + 10) = 0;
        c->r[6] += 1;
        *H(c->r[5] + 8) = (uint16_t)c->r[6];
        *B(ARG(0) + 36) = 0;
        f_0880ABD4(c);
    }
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* 0x08822EAC (0x80, 4); its answer's +84 the half-word for the byte at 0x08B01F61 in the table at
 * 0x08A11F80; then 0x08823338 (0x16, 0) (0x20 frame). */
SFA_FUNC(0883B448, eac_80_4_then_3338) {
    c->r[29] -= 0x20;
    ARG(0) = 0x80;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 4;
    f_08822EAC(c);
    ARG(0) = (uint32_t)S8(0x08B01F61u);
    ARG(1) = 0x08A11F80u;
    ARG(0) = ARG(0) + ARG(0) + ARG(1);
    ARG(1) = *H(ARG(0));
    ARG(0) = 0x16;
    *H(c->r[2] + 84) = (uint16_t)ARG(1);
    ARG(1) = 0;
    f_08823338(c);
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
    c->r[8] = *W(ARG(0) + 24) & 0x5FFF9FFFu;
    ARG(0) = 0x5FFF9FFFu;
    *W(ARG(1) + 20) = c->r[8];
    ARG(3) = 0;
    ARG(2) = 0;
    ARG(0) = 1;
    c->r[9] = 1;
    for (;;) {
        c->r[9] = c->r[8] & c->r[9];
        if (c->r[9] != 0) ARG(3) += 1;
        ARG(2) += 1;
        int more = (int32_t)ARG(2) < 32;
        c->r[9] = 1u << (ARG(2) & 31);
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
    c->r[29] -= 0x20;
    ARG(0) = 0x80;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 6;
    f_08822EAC(c);
    ARG(0) = 0x08B01F60u;
    *W(c->r[2] + 88) = 0x08B01F60u;
    ARG(0) = 0x16;
    ARG(1) = 1;
    f_08823338(c);
    ARG(0) = 0xD0;
    ARG(1) = 0xA0;
    *H(c->r[2] + 6) = 0xD0;
    *H(c->r[2] + 10) = 0xA0;
    ARG(0) = 0x50;
    *H(c->r[2] + 14) = 0xA0;
    *H(c->r[2] + 26) = 0x50;
    frame_out(c);
}

/* 0x08822EAC (0x81, 0xE), then two of (0x80, 2) and (0x80, 3) kept at +40 and +44 of the record the
 * word at 0x08B01F80 names (the second's +78 cleared) (0x20 frame). */
SFA_FUNC(0883B498, eac_81_e_then_two) {
    c->r[29] -= 0x20;
    ARG(0) = 0x81;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0xE;
    f_08822EAC(c);
    c->r[6] = 0x08B01F60u;
    ARG(0) = 0x80;
    c->r[5] = 2;
    c->r[16] = *W(0x08B01F80u);
    f_08822EAC(c);
    *W(c->r[16] + 40) = c->r[2];
    ARG(0) = 0x80;
    c->r[5] = 3;
    f_08822EAC(c);
    *B(c->r[2] + 78) = 0;
    *W(c->r[16] + 44) = c->r[2];
    frame_s0_out_tails444(c);
}



void f_08816FBC(Cpu *c);

static void frame_s0_out_tails446(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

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
    c->r[29] -= 0x20;
    ARG(3) = 0x09523C60u;
    *W(ARG(3) + 24) = ARG(0);
    *W(ARG(3) + 28) = ARG(1);
    *W(ARG(3) + 32) = ARG(2);
    ARG(2) = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(1) == 1) { ARG(1) = ARG(0); ARG(0) = 0; f_08816FBC(c); }
    ARG(0) = 0xC;
    int twelve = c->r[16] == 0xC;
    ARG(0) = 0x09520000u;
    if (twelve) *B(0x0951F94Bu) = 0;
    c->r[2] = 0;
    frame_s0_out_tails446(c);
}



void f_088215C4(Cpu *c);
void f_088D7CE0(Cpu *c);

static void frame_out_tails447(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (obj): while its +78 is set and it is at +5 = 1, x (+16) by +96; once x reaches +104, +5 cleared and
 * the half-word at 0x08E7591A = 1; then 0x088215C4 (0x20 frame). */
SFA_FUNC(0883FFB4, slide_to_104_flag_591a) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 78);
    *W(c->r[29] + 16) = c->r[31];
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
    f_088215C4(c);
    frame_out_tails447(c);
}

/* (obj): at +5 = 0, its count at +82 one down with +160 0x10 up each time, and once it is at zero +5 =
 * 1 and the half-word at 0x08E75918 = 1; then 0x088215C4 (0x20 frame). */
SFA_FUNC(088409AC, count_82_fade_160_flag_5918) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 5);
    *W(c->r[29] + 16) = c->r[31];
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
    f_088215C4(c);
    frame_out_tails447(c);
}

/* v0 = 1 when 0x088D7CE0 says so and the bytes at 0x08E75939, 0x08E75945 and 0x08E75949 OR-ed come
 * to exactly 1, else 0 (s0, s1 kept at 0.., 0x10 frame). */
SFA_FUNC(088A05D8, d7ce0_and_flags_one) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[17];
    c->r[17] = 0x08E70000u;
    c->r[16] = 0;
    *W(c->r[29] + 8) = c->r[31];
    c->r[17] = 0x08E75910u;
    f_088D7CE0(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S8(c->r[17] + 57);
        c->r[5] = (uint32_t)S8(c->r[17] + 41);
        c->r[6] = (uint32_t)S8(c->r[17] + 53);
        ARG(0) = ARG(0) | c->r[5] | c->r[6];
        c->r[5] = 1;
        if (ARG(0) == 1) c->r[16] = 1;
    }
    c->r[2] = c->r[16];
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[31] = *W(c->r[29] + 8);
    c->r[29] += 0x10;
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
    ARG(1) = (uint32_t)S16(ARG(0) + 16);
    c->r[11] = 0x09510000u;
    if (ARG(1) == 0) return;
    c->r[10] = 0;
    c->r[8] = 0x81;
    ARG(3) = 7;
    ARG(2) = 6;
    ARG(1) = 3;
    c->r[11] += 0x2770;
    do {
        c->r[9] = *B(c->r[11]);
        if (c->r[9] != 0) {
            c->r[9] = *B(c->r[11] + 2);
            if (c->r[9] == 0x81) *H(c->r[11] + 24) = 7;
            else if (c->r[9] == 6) *H(c->r[11] + 24) = 3;
        }
        c->r[10] += 1;
        c->r[9] = (int32_t)c->r[10] < 32;
        c->r[11] += 0xC0;
    } while (c->r[9] != 0);
    *H(ARG(0) + 16) = 0;
}


void f_089E0B64(Cpu *c);

static void frame_out_tails452(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (obj): 0x089E0B64 with the colours for its +2: below zero (0xFF800000, 0xFF800000, 0xFF100000), zero
 * (0xFF008000, 0xFF008000, 0xFF001000), above (0xFF000080, 0xFF000080, 0xFF000010) (0x20 frame). */
SFA_FUNC(0883CE48, colours_by_2_0b64) {
    c->r[29] -= 0x20;
    ARG(0) = (uint32_t)S8(ARG(0) + 2);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = 0xFF800000u; ARG(1) = ARG(0); ARG(2) = 0xFF100000u;
        f_089E0B64(c);
    } else if (ARG(0) == 0) {
        ARG(0) = 0xFF008000u; ARG(2) = 0xFF001000u; ARG(1) = ARG(0);
        f_089E0B64(c);
    } else {
        ARG(0) = 0xFF000080u; ARG(2) = 0xFF000010u; ARG(1) = ARG(0);
        f_089E0B64(c);
    }
    frame_out_tails452(c);
}



void f_08822EAC(Cpu *c);

static void tail_s0_s1(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (): the record at 0x08B01F60's +32 gets two new objects 0x08822EAC (0x80, 2) at +40 and (0x80, 3) at
 * +44; the second's +78 = 1 and +84 the half-word for the record's +1 at 0x08A11FC0 (s0, s1 kept,
 * 0x20 frame). */
SFA_FUNC(0883B510, spawn_two_80_into_1f60) {
    c->r[29] -= 0x20;
    c->r[6] = 0x08B00000u;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = c->r[6] + 0x1F60;
    ARG(0) = 0x80;
    c->r[5] = 2;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 32); f_08822EAC(c);
    *W(c->r[17] + 40) = c->r[2];
    ARG(0) = 0x80;
    c->r[5] = 3; f_08822EAC(c);
    ARG(0) = 1;
    *B(c->r[2] + 78) = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 1);
    c->r[5] = 0x08A11FC0u;
    ARG(0) = ARG(0) + ARG(0) + c->r[5];
    ARG(0) = *H(ARG(0));
    *H(c->r[2] + 84) = (uint16_t)ARG(0);
    *W(c->r[17] + 44) = c->r[2];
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

static void frame_out_tails456(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (obj): while its +93 is clear, +4 one up, +6 cleared and 0x0880ABD4; else its frame (+20) one up,
 * wrapping 8 to 1, and 0x0880A6CC (0x08A01CF8, 2, 0x18, 0x70, the frame) (0x30 frame). */
SFA_FUNC(089DEE20, frame_20_a6cc_or_abd4) {
    c->r[29] -= 0x30;
    ARG(1) = (uint32_t)S8(ARG(0) + 93);
    *W(c->r[29] + 32) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = *H(ARG(0) + 4);
        *H(ARG(0) + 6) = 0;
        ARG(1) += 1;
        *H(ARG(0) + 4) = (uint16_t)ARG(1); f_0880ABD4(c);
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
        ARG(3) = 0x70; f_0880A6CC(c);
    }
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (obj): step (+4) 1, its picture reset (+20, +16, +38, +15, +14, +11, +9 cleared, +24 = 5, +72 = 1,
 * +12 = 0xFF, +13 = 6), then the handler the table at 0x08A129DC holds for its +3, called (0x20
 * frame). */
SFA_FUNC(08840414, reset_picture_then_by_3) {
    c->r[29] -= 0x20;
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
    *W(c->r[29] + 16) = c->r[31];
    rt_call_indirect(c, ARG(1));
    frame_out_tails456(c);
}



void f_0882DE00(Cpu *c);

static void frame_s0_out_tails457(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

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
    ARG(0) = ARG(1) | ARG(2);
    *W(c->r[29] + 20) = c->r[31];
    int some = ARG(0) != 0;
    ARG(0) = 0x092E0000u;
    if (!some) {
        ARG(0) = 0x40; ARG(1) = 8; ARG(2) = c->r[16]; c->r[31] = b[0]; f_0882DE00(c);
        ARG(0) = 0x48; ARG(1) = 8; ARG(2) = c->r[16]; c->r[31] = b[1]; f_0882DE00(c);
        frame_s0_out_tails457(c);
        return;
    }
    ARG(0) = rec;
    ARG(0) = (uint32_t)S8(ARG(0) + 237);
    int set = ARG(0) != 0;
    ARG(0) = 0;
    if (!set) { ARG(1) = 8; ARG(2) = c->r[16]; c->r[31] = b[2]; f_0882DE00(c); }
    frame_s0_out_tails457(c);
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
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(0x092E47D0u + 237);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = 0x48; c->r[5] = 8; c->r[6] = c->r[16]; f_0882DE00(c);
        frame_s0_out_tails457(c);
        return;
    }
    ARG(0) = 0x092E3EA0u;
    c->r[5] = 0x092E0000u;
    ARG(0) = (uint32_t)S8(ARG(0) + 237);
    c->r[5] += 0x4338;
    c->r[5] = (uint32_t)S8(c->r[5] + 237);
    ARG(0) |= c->r[5];
    int some = ARG(0) != 0;
    ARG(0) = 0;
    if (!some) {
        c->r[5] = 8; c->r[6] = c->r[16]; f_0882DE00(c);
        ARG(0) = 0x40; c->r[5] = 8; c->r[6] = c->r[16]; f_0882DE00(c);
    }
    frame_s0_out_tails457(c);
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

