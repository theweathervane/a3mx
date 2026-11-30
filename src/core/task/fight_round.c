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
