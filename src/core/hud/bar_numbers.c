/* The fight's display: the numbers under the two health bars, the hit counts, and a bar's row of
 * icons.
 *
 * Under each bar goes the fighter's score, or in some modes the fight's number or another display.
 * The numbers are written as text into fixed buffers and asked for like any other text.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../guest_mem.h"

void f_088872FC(Cpu *c); void f_088873DC(Cpu *c); void f_088874C8(Cpu *c);
void f_0880A6CC(Cpu *c);   /* (string, font, x, y, colour): text asked for; answers its request */
void f_0888722C(Cpu *c);   /* (fighter, x): the other display under a bar */
void f_088D7CE0(Cpu *c); void f_088D5E7C(Cpu *c);   /* (): two network states that show no number */
void f_08830384(Cpu *c);   /* (n, fighter): flag n of the fighter's 48 */

#define GAME          0x08E75910u
#define G_FLAGS       32            /* bit 6: scores are shown in every mode */
#define G_53          53
#define G_PLAYERS     57            /* bit 0: player 1 fights */
#define G_70          70
#define G_MODE        114
#define G_137         137

#define BATTLE        0x092E1228u
#define B_FIGHT       20            /* s16: the fight's number, from 0 */
#define B_LAYOUT      56            /* s16: 0 one against one, 1 and 2 two against one, 3 two against fighter 2 */
#define B_ICONS       72            /* s16: the last icon of the row */
#define B_LEADERS     136           /* two words: the left bar's fighter and the right bar's */
#define B_159         159

#define FIGHTER(n)    (0x092E3EA0u + (uint32_t)(n) * 0x498u)
#define F_OPPONENT    92
#define F_HITS        126           /* s8: its hit count */
#define F_SCORE       352           /* a word */
#define F_BEST_HITS   357
#define F_IS_CPU      373
#define F_426         426           /* s16 */
#define F_HITS_SHOWN  769

#define SCORE_TEXT    0x08A25A58u   /* a pointer to the score's seven characters */
#define FIGHT_TEXT    0x08A25A68u   /* a pointer to a text whose sixth character on is the fight's number */
#define ICON_KINDS    0x09517988u   /* a byte for each icon of the row */
#define ICON_PICTURES 0x08A2B190u   /* a halfword by kind */
#define ICON_ROW      0x08A282C6u   /* the row drawn: six bytes an icon, the picture at +4 */
#define ICON_BLANK    0x1EF

#define LEFT_X        0x48
#define RIGHT_X       0x118

/* ---- the hit counts ----------------------------------------------------------------------- */

/* (): the hit count each side shows is the other side's: one against one each fighter's own; a
   pair's two counts are added (99 at most) for the fighter facing them, who also keeps the highest.
   (A layout outside 0..3 writes into the battle's own memory, as the PSP code does.) */
SFA_FUNC(0886B540, hit_counts_show) {
    int layout = S16(BATTLE + B_LAYOUT);
    gaddr left = *W(BATTLE + B_LEADERS), right = *W(BATTLE + B_LEADERS + 4);
    gaddr shows_sum; int sum;
    switch (layout) {
    case 0:
        {
            int8_t second = S8(FIGHTER(1) + F_HITS), first = S8(FIGHTER(0) + F_HITS);
            *B(FIGHTER(0) + F_HITS_SHOWN) = (uint8_t)second;
            *B(FIGHTER(1) + F_HITS_SHOWN) = (uint8_t)first;
        }
        return;
    case 1:
        *B(right + F_HITS_SHOWN) = (uint8_t)S8(FIGHTER(0) + F_HITS);
        shows_sum = left; sum = S8(FIGHTER(2) + F_HITS) + S8(FIGHTER(3) + F_HITS);
        break;
    case 2:
        *B(left + F_HITS_SHOWN) = (uint8_t)S8(FIGHTER(1) + F_HITS);
        shows_sum = right; sum = S8(FIGHTER(2) + F_HITS) + S8(FIGHTER(3) + F_HITS);
        break;
    case 3:
        {
            int swapped = (S8(GAME + G_70) & 1) != 0;
            *B((swapped ? left : right) + F_HITS_SHOWN) = (uint8_t)S8(FIGHTER(2) + F_HITS);
            shows_sum = swapped ? right : left; sum = S8(FIGHTER(0) + F_HITS) + S8(FIGHTER(1) + F_HITS);
        }
        break;
    default:
        shows_sum = BATTLE; sum = layout < 0 ? layout : 0;
        break;
    }
    if (sum > 99) sum = 99;
    int best = S8(shows_sum + F_BEST_HITS);
    *B(shows_sum + F_HITS_SHOWN) = (uint8_t)sum;
    if (best < sum) *B(shows_sum + F_BEST_HITS) = (uint8_t)sum;
}

/* ---- the numbers under the bars ----------------------------------------------------------- */

/* The text asked for at (x, 0); its request is marked as the display's (+3 = 7, +12 = 1). */
static void number_text(Cpu *c, gaddr text, int x) {
    gaddr request = CALL5(f_0880A6CC, text, 1, (uint32_t)x, 0, 5);
    *B(request + 3) = 7;
    *B(request + 12) = 1;
}

/* (fighter, x): the fighter's score as seven digits, blanks before the first, 0 for none. */
SFA_FUNC(088872FC, score_show) {
    int x = (int16_t)ARG(1);
    uint32_t score = *W(ARG(0) + F_SCORE), place = 1000000;
    gaddr at = *W(SCORE_TEXT);
    int started = 0;
    for (int i = 0; i < 7; i++, at++) {
        uint32_t digit = score / place;
        if (digit != 0) started = 1;
        *B(at) = started ? (uint8_t)(digit + '0') : ' ';
        score %= place; place /= 10;
    }
    if (!started) *B(at - 1) = '0';
    number_text(c, *W(SCORE_TEXT), x);
}

/* (fighter, x): the fight's number, from 1, as three digits with blanks before the first. */
SFA_FUNC(088873DC, fight_number_show) {
    int x = (int16_t)ARG(1);
    uint32_t number = (uint32_t)(S16(BATTLE + B_FIGHT) + 1) & 0xFFFF, place = 100;
    gaddr at = *W(FIGHT_TEXT) + 5;
    int started = 0;
    for (int i = 0; i < 3; i++, at++) {
        uint32_t digit = number / place;
        if (digit != 0) started = 1;
        *B(at) = started ? (uint8_t)(digit + '0') : ' ';
        number = (number % place) & 0xFFFF; place = (place / 10) & 0xFFFF;
    }
    number_text(c, *W(FIGHT_TEXT), x);
}

/* (fighter, x): what goes under a fighter's bar. Nothing while the battle's +36, in two network
   states, or in mode 0x10 with +159 = 2. With +61 the other display. Nothing while +16, or for a
   computer fighter. Otherwise the score, except: mode 0x12 shows the fight's number, and a fighter
   with +426 (or any in mode 7) the other display, unless scores are shown in every mode. */
SFA_FUNC(088874C8, bar_number_show) {
    gaddr fighter = ARG(0);
    uint32_t x = (uint32_t)(int32_t)(int16_t)ARG(1);
    if (S8(BATTLE + 36) != 0) return;
    if (CALL2(f_088D7CE0, fighter, x) != 0) return;
    if (CALL2(f_088D5E7C, fighter, x) != 0) return;
    int mode = S8(GAME + G_MODE);
    if (mode == 0x10 && S8(BATTLE + B_159) == 2) return;
    if (S8(BATTLE + 61) != 0) { CALL2(f_0888722C, fighter, x); return; }
    if (S8(BATTLE + 16) != 0 || S8(fighter + F_IS_CPU) != 0) return;

    int always_scores = (*B(GAME + G_FLAGS) & 0x40) != 0;
    GuestFunc show = f_088872FC;
    if (S8(GAME + G_137) == 0 && !always_scores) {
        if (mode == 0x12) show = f_088873DC;
        else if (S16(fighter + F_426) != 0 || mode == 7) show = f_0888722C;
    }
    CALL2(show, fighter, x);
}

/* (): the numbers under both bars: the two leaders'. In mode 0xF, and mode 0x10 with +159 = 3, only
   in layout 3: fighter 2 and its opponent, their sides by the game's +53. */
SFA_FUNC(08887168, bar_numbers_show) {
    int mode = S8(GAME + G_MODE);
    if (mode == 0xF || (mode == 0x10 && S8(BATTLE + B_159) == 3)) {
        if (S16(BATTLE + B_LAYOUT) != 3) return;
        int right = S8(GAME + G_53) == 2;
        CALL2(f_088874C8, *W(FIGHTER(2) + F_OPPONENT), right ? RIGHT_X : LEFT_X);
        CALL2(f_088874C8, FIGHTER(2), right ? LEFT_X : RIGHT_X);
        return;
    }
    CALL2(f_088874C8, *W(BATTLE + B_LEADERS), LEFT_X);
    CALL2(f_088874C8, *W(BATTLE + B_LEADERS + 4), RIGHT_X);
}

/* ---- a bar's icons ------------------------------------------------------------------------ */

/* (bar): fills the row's pictures: for each icon, its picture when the player's fighter has the
   icon's flag and the bar still has room (its +82), else the blank. Answers how many more the
   fighter has than the bar shows. */
SFA_FUNC(0889F35C, bar_icons_fill) {
    gaddr bar = ARG(0);
    gaddr fighter = (S8(GAME + G_PLAYERS) & 1) ? FIGHTER(0) : FIGHTER(1);
    uint32_t last = (uint16_t)S16(BATTLE + B_ICONS), has = 0, shown = 0;
    gaddr out = ICON_ROW;
    for (uint32_t i = 0; ; i = (i + 1) & 0xFFFF, out += 6) {
        uint32_t kind = *B(ICON_KINDS + i), picture = ICON_BLANK;
        if (CALL2(f_08830384, kind, fighter) != 0) {
            has = (has + 1) & 0xFFFF;
            if ((int32_t)shown < S16(bar + 82)) {
                picture = *H(ICON_PICTURES + 2 * kind);
                shown = (shown + 1) & 0xFFFF;
            }
        }
        *H(out + 4) = (uint16_t)picture;
        if (i == last) break;
    }
    RETURN((has - shown) & 0xFFFF);
}
