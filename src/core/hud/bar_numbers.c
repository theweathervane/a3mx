/* The fight's display: the numbers under the two health bars, the hit counts, and a bar's row of
 * icons.
 *
 * Under each bar goes the fighter's score, or in some modes the fight's number or another display.
 * The numbers are written as text into fixed buffers and asked for like any other text.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../frames.h"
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

/* ---- the mark beside a fighter --------------------------------------------------------------------- */

void f_088A0588(Cpu *c);   /* (mark): hidden */
void f_088A0104(Cpu *c);   /* (mark, fighter, pair): restarted */

#define MARK_SHOWS     36            /* u16: the pair it shows */
#define MARK_SHAKE     82            /* s16 */
#define MODE_DRAMATIC_8   8
#define MODE_VARIABLE_15  15

/* (mark, fighter): hidden while the fighter is not in use or its +76 / +77 pair is 0; else shown,
   restarted with a 16-frame shake when the pair is not what it shows; at the fighter's height,
   shaking up and down while the shake runs, 0x30 to one side of it: by GAME + 53 in VARIABLE and
   DRAMATIC, else by the opponent's side. */
SFA_FUNC(0889FFF4, side_mark_place) {
    gaddr mark = ARG(0), fighter = ARG(1);
    uint32_t pair = (uint32_t)((S8(fighter + 76) << 8) + S8(fighter + 77)) & 0xFFFF;
    if (*B(fighter + 1) == 0 || pair == 0) { CALL1(f_088A0588, mark); return; }
    *B(mark + 1) = 1;
    if (*H(mark + MARK_SHOWS) != pair) { *H(mark + MARK_SHAKE) = 0x10; CALL3(f_088A0104, mark, fighter, pair); }
    int32_t shake = S16(mark + MARK_SHAKE);
    if (shake != 0) {
        *H(mark + MARK_SHAKE) = (uint16_t)(shake - 1);
        if (shake & 1) shake = -shake;
        shake >>= 1;
    }
    *H(mark + 22) = (uint16_t)(shake + S16(fighter + 22));
    int32_t mode = S8(GAME + G_MODE), side = -0x30;
    if (mode == MODE_VARIABLE_15 || mode == MODE_DRAMATIC_8) { if (!(S8(GAME + G_53) & 1)) side = 0x30; }
    else if (S8(*W(fighter + 92) + 337) != 0) side = 0x30;
    *H(mark + 18) = (uint16_t)(side + S16(fighter + 18));
}

/* ---- a fighter's three gauge pieces ---------------------------------------------------------------- */

void f_0887CAD0(Cpu *c);   /* (side): the pieces' value */
void f_0887CB3C(Cpu *c);   /* (): 1 when the pieces are shown */
void f_0887CC00(Cpu *c);   /* (fighter, piece, k) */

#define GAUGE_PIECES   { 0x08B02698u, 0x08B02694u, 0x08B02690u }   /* pointers to the three pieces */
#define F_GAUGE_656    656

/* (fighter): when the pieces are shown, +656 = 4 and its three pieces set: its +14, the value for its
   side (+96), a wait of 2 / 4 / 6, 0x0887CC00 (fighter, piece, k), +100 = 0x01000800 and their +13
   moved on by 3 / 4 / 4. */
SFA_FUNC(0887CC68, fighter_gauge_pieces) {
    gaddr fighter = ARG(0);
    ARG(0) = (uint32_t)S8(fighter + 337); f_0887CAD0(c);
    uint32_t value = RESULT;
    f_0887CB3C(c);
    if (RESULT == 0) return;
    *B(fighter + F_GAUGE_656) = 4;
    static const uint32_t pieces[3] = GAUGE_PIECES;
    static const uint8_t more[3] = { 3, 4, 4 };
    for (uint32_t k = 0; k < 3; k++) {
        gaddr piece = *W(pieces[k]);
        *B(piece + 14) = *B(fighter + 14);
        *W(piece + 96) = value;
        *H(piece + 82) = (uint16_t)(2 + 2 * k);
        CALL3(f_0887CC00, fighter, piece, k);
        *W(piece + 100) = 0x01000800u;
        *B(piece + 13) = (uint8_t)(*B(piece + 13) + more[k]);
    }
}

#define GAUGE_MARKS    0x08A22E14u   /* three pointers to the marks' pointers */
#define GAUGE_MARK_KINDS 0x08A22E20u /* a byte each */
#define GAUGE_MARK_WAITS 0x08A22E24u /* s16 each */

/* (fighter): when the pieces are shown, +656 = 4 and its three gauge marks set up (0x0887CC00 with
   each mark's kind), then +2 = 0x11, the value for its side (+96), its +14, +72 = 1, the mark's wait,
   +112 its +12 / +13, and +139 .. +142 = 1 / 0 / 8 / 0. */
SFA_FUNC(0887D020, fighter_gauge_marks) {
    gaddr fighter = ARG(0);
    ARG(0) = (uint32_t)S8(fighter + 337); f_0887CAD0(c);
    uint32_t value = RESULT;
    f_0887CB3C(c);
    if (RESULT == 0) return;
    *B(fighter + F_GAUGE_656) = 4;
    for (uint32_t i = 0; i < 3; i++) {
        gaddr mark = *W(*W(GAUGE_MARKS + 4 * i));
        CALL3(f_0887CC00, fighter, mark, *B(GAUGE_MARK_KINDS + i));
        *B(mark + 2) = 0x11;
        *W(mark + 96) = value;
        *B(mark + 14) = *B(fighter + 14);
        *B(mark + 72) = 1;
        *H(mark + 82) = (uint16_t)S16(GAUGE_MARK_WAITS + 2 * i);
        *H(mark + 112) = (uint16_t)(((uint32_t)*B(fighter + 12) << 8) | *B(fighter + 13));
        *B(mark + 139) = 1; *B(mark + 140) = 0; *B(mark + 141) = 8; *B(mark + 142) = 0;
    }
}

/* ---- a number of three cells ----------------------------------------------------------------------- */

void f_08858418(Cpu *c);   /* (object, n): its cells set up */
void f_088215C4(Cpu *c);   /* (object): drawn */

#define NUMBER_XS      0x08A17268u   /* s16 by kind x 2 + the round's state */
#define NUMBER_CELLS   0x70          /* three 8-byte cells: x, y, picture, 1, 0x15 */
#define DIGIT_0        0x216         /* the picture of 0 */

/* (number, fighter): the next step, +139 = 0x10, +140 = 3, +142 the fighter's +769, x by its kind and
   the round's state; three cells (x -0x20, -0x10, 0; y -8): the tens, the units and 0x8235, set up
   (0xF) as its cells (+148 = 5); drawn. */
SFA_FUNC(0885823C, number_three_cells) {
    gaddr number = ARG(0), fighter = ARG(1);
    *B(number + 7) = (uint8_t)(*B(number + 7) + 1);
    *B(number + 139) = 0x10;
    *B(number + 140) = 3;
    *B(number + 142) = (uint8_t)S8(fighter + 769);
    uint32_t i = 2u * *B(number + 3) + (uint32_t)S8(BATTLE + 7);
    *H(number + 18) = (uint16_t)S16(NUMBER_XS + 2 * i);
    gaddr cell = number + NUMBER_CELLS;
    int32_t value = S8(number + 142);
    const uint32_t picture[3] = { (uint32_t)(value / 10) + DIGIT_0, (uint32_t)(value % 10) + DIGIT_0, 0x8235 };
    for (int k = 0; k < 3; k++) {
        *H(cell + 8 * k) = (uint16_t)(-0x20 + 0x10 * k);
        *H(cell + 8 * k + 2) = (uint16_t)-8;
        *H(cell + 8 * k + 4) = (uint16_t)picture[k];
        *B(cell + 8 * k + 6) = 1;
        *B(cell + 8 * k + 7) = 0x15;
    }
    CALL2(f_08858418, number, 0xF);
    *W(number + 148) = 5;
    *W(number + 156) = cell;
    CALL1(f_088215C4, number);
}

void f_08858460(Cpu *c);   /* (object): animated */

/* (number): animated; once its animation ends the next step, +139 = 0x3C and its cells set up (+6);
   drawn. */
SFA_FUNC(08857DC0, animate_then_08858418) {
    gaddr number = ARG(0);
    f_08858460(c);
    if (S8(number + 75) != 0) {
        *B(number + 7) = (uint8_t)(*B(number + 7) + 1);
        *B(number + 139) = 0x3C;
        ARG(0) = number; ARG(1) = (uint32_t)(int32_t)(int16_t)*B(number + 6); ARG(2) = 0x3C; f_08858418(c);
    }
    CALL1(f_088215C4, number);
}

#define F_COLOUR_MODE  593           /* s8 */

/* (fighter): when the pieces are shown, +656 = 4 and its three gauge pieces set: its +14, the value for
   its side (+96), a wait of 8 / 0x10 / 0x18, +72 set, +100 = 0x01000800, 0x0887CC00 (fighter, piece, 0);
   then their colour rows (+13) moved on by its colour mode: 3 by 3 / 3 / 3; 4 by 3 / 4 / 4 lit (+12 set);
   5 by 4 / 6 / 6; any other by 3 / 4 / 4. */
SFA_FUNC(0887D144, fighter_gauge_pieces_mode_2) {
    gaddr fighter = ARG(0);
    ARG(0) = (uint32_t)S8(fighter + 337); f_0887CAD0(c);
    uint32_t value = RESULT;
    f_0887CB3C(c);
    if (RESULT == 0) return;
    *B(fighter + F_GAUGE_656) = 4;
    static const uint32_t pieces[3] = GAUGE_PIECES;
    for (uint32_t k = 0; k < 3; k++) {
        gaddr piece = *W(pieces[k]);
        *B(piece + 14) = *B(fighter + 14);
        *W(piece + 96) = value;
        *H(piece + 82) = (uint16_t)(8 * (k + 1));
        *B(piece + 72) = 1;
        *W(piece + 100) = 0x01000800u;
        CALL3(f_0887CC00, fighter, piece, 0);
    }
    int32_t mode = S8(fighter + F_COLOUR_MODE);
    static const uint8_t more[3][3] = { { 3, 3, 3 }, { 3, 4, 4 }, { 4, 6, 6 } };
    const uint8_t *by = mode >= 3 && mode <= 5 ? more[mode - 3] : more[1];
    for (int k = 0; k < 3; k++) *B(*W(pieces[k]) + 13) = (uint8_t)(*B(*W(pieces[k]) + 13) + by[k]);
    if (mode == 4) for (int k = 0; k < 3; k++) *B(*W(pieces[k]) + 12) = 1;
}

void f_08822D2C(Cpu *c);   /* (fighter, list, n): an object made for it */

#define GAUGE_STOCKS   0x095176F0u   /* s8 by side (+121) */

/* One gauge helper set up from its fighter. */
static void gauge_helper(gaddr helper, gaddr fighter, uint32_t which, uint32_t value, uint8_t wait, uint8_t up, uint16_t life) {
    *B(helper + 3) = (uint8_t)which;
    *B(helper + 255) = 5; *B(helper + 347) = 1;
    *B(helper + 346) = (uint8_t)S8(fighter + 194);
    *B(helper + 14) = *B(fighter + 14);
    *B(helper + 78) = (uint8_t)S8(fighter + 337);
    *B(helper + 122) = (uint8_t)S8(fighter + 122);
    *B(helper + 121) = (uint8_t)S8(fighter + 121);
    *B(helper + 80) = (uint8_t)S8(fighter + 80);
    *W(helper + 96) = value;
    *B(helper + 81) = (uint8_t)S8(fighter + 81);
    *B(helper + 0x52) = wait; *B(helper + 0x53) = (uint8_t)which;
    *W(helper + 88) = fighter;
    *B(helper + 12) = (uint8_t)S8(fighter + 12);
    *B(helper + 13) = (uint8_t)(*B(fighter + 13) + up);
    *H(helper + 0x150) = life;
    *H(helper + 86) = *H(fighter + 86);
    *W(helper + 164) = *W(fighter + 164);
}

/* (fighter): with two or more of its side's gauge stocks, +540 = 2, +656 = 4 and two helpers of list
   0x17 (0 and 1), the one at the higher address first: kind 0 / 1, the value for its side, a wait of 8 /
   0x10, +13 three / four on, a life of 0x16 / 8, and the fighter's looks and strength. */
SFA_FUNC(0891F508, fighter_gauge_helpers) {
    gaddr fighter = ARG(0);
    ARG(0) = (uint32_t)S8(fighter + 337); f_0887CAD0(c);
    uint32_t value = RESULT;
    int32_t stocks = S8(GAUGE_STOCKS + (S8(fighter + 121) != 0 ? 1 : 0));
    if (stocks < 2) return;
    *B(fighter + 540) = 2;
    *B(fighter + F_GAUGE_656) = 4;
    gaddr a = CALL3(f_08822D2C, fighter, 0x17, 0);
    gaddr b = CALL3(f_08822D2C, fighter, 0x17, 1);
    gaddr high = b < a ? a : b, low = b < a ? b : a;
    gauge_helper(high, fighter, 0, value, 8, 3, 0x16);
    gauge_helper(low, fighter, 1, value, 0x10, 4, 8);
}

/* ---- a fighter's three gauge pieces by its colour mode ------------------------------------------- */

void f_0887CC00(Cpu *c);   /* (fighter, piece, n) */


/* (owner, fighter, value): the three gauge pieces take the owner's +14, the value for the fighter's
   side, a wait of 8 / 16 / 24, 0x0887CC00 (fighter, piece, n), +72 set and `value` at +100; then their
   colour rows move on by the fighter's colour mode (3: 3 / 3 / 3; 4: 3 / 4 / 4 and lit; 5: 4 / 6 / 6;
   others 3 / 4 / 4). */
SFA_FUNC(0887D348, fighter_gauge_pieces_mode) {
    gaddr owner = ARG(0), fighter = ARG(1);
    uint32_t value = ARG(2);
    ARG(0) = (uint32_t)S8(fighter + 337); f_0887CAD0(c);
    uint32_t side_value = RESULT;
    static const uint32_t kept[3] = GAUGE_PIECES;
    for (uint32_t k = 0; k < 3; k++) {
        gaddr piece = *W(kept[k]);
        *B(piece + 14) = *B(owner + 14);
        *W(piece + 96) = side_value;
        *H(piece + 82) = (uint16_t)(8 * (k + 1));
        ARG(0) = fighter; ARG(1) = piece; ARG(2) = k; f_0887CC00(c);
        *B(piece + 72) = 1;
        *W(piece + 100) = value;
    }
    int32_t mode = S8(fighter + F_COLOUR_MODE);
    static const uint8_t rows[3][3] = { { 3, 3, 3 }, { 3, 4, 4 }, { 4, 6, 6 } };
    const uint8_t *add = mode >= 3 && mode <= 5 ? rows[mode - 3] : rows[1];
    for (int k = 0; k < 3; k++) *B(*W(kept[k]) + 13) = (uint8_t)(*B(*W(kept[k]) + 13) + add[k]);
    if (mode == 4) for (int k = 0; k < 3; k++) *B(*W(kept[k]) + 12) = 1;
}

/* ---- a hit's score points, and the score panel's digits ---- */

#define SCORE_MAX      9999999u
#define B_SET_MATCH    16            /* s8 */
#define B_NO_SCORE     61            /* s8 */
#define B_KIND_SC      79
#define G_MODE_SC      114
#define F_PARTNER      1168          /* its partner's record */
#define F_HIT_KIND_SC  248           /* s8: low four bits the points' row, bit 5 the second table */
#define TOUR           0x09517A78u   /* the edited fighter's record in World Tour */
#define T_DONE         899           /* s8 */
#define T_913          913
#define T_LEVEL        906           /* s8 */
#define T_SCORE        920           /* a word */
#define POINTS         0x08A17300u   /* u16 by row */
#define POINTS_TOUR    0x08A17340u
#define POINTS_B       0x08A17320u

void f_08822E74(Cpu *c);   /* (kind, type): an object made (list 8) */

/* A score up by `points`, at most 9,999,999. */
static void score_add(gaddr at, uint32_t points) {
    uint32_t score = *W(at) + points;
    *W(at) = score;
    if ((int32_t)SCORE_MAX < (int32_t)score) *W(at) = SCORE_MAX;
}

/* (hit object): its follower (kind 4, type the fighter's +248) made; then, outside a set match, with
   scores on and a person's fighter, the hit's points added to its score and, in Variable Battle,
   Survival kind 5 and Free Battle kind 3, to its partner's too. In World Tour only while the tour is
   not done and either +913 or its level under 46 (its own table), into the score and the tour's. */
SFA_FUNC(088586C8, hit_score_points) {
    gaddr o = ARG(0), fighter = *W(o + 88);
    ARG(0) = 4; ARG(1) = (uint32_t)S8(fighter + F_HIT_KIND_SC) & 0xFF; f_08822E74(c);
    gaddr follower = RESULT;
    if (follower != 0) {
        *B(follower + 78) = *B(o + 3);
        *B(follower + 9) = (uint8_t)(*B(o + 9) + 2);
        *W(follower + 88) = o;
        *W(follower + 96) = *W(o + 96);
        *W(follower + 92) = fighter;
    }
    if ((S8(BATTLE + B_SET_MATCH) | S8(BATTLE + B_NO_SCORE) | S8(fighter + F_IS_CPU)) != 0) return;
    int32_t kind = S8(fighter + F_HIT_KIND_SC);
    uint32_t row = (uint32_t)(kind & 0xF) * 2;
    int second = (kind & 0x20) != 0;
    int mode = S8(GAME + G_MODE_SC);
    if (mode == 3) {
        if (S8(TOUR + T_DONE) != 0) return;
        if (S8(TOUR + T_913) == 0 && !(S8(TOUR + T_LEVEL) < 46)) return;
        uint32_t points = *H((second ? POINTS_B : POINTS_TOUR) + row);
        if (points == 0) return;
        score_add(fighter + F_SCORE, points);
        score_add(TOUR + T_SCORE, points);
        return;
    }
    uint32_t points = *H((second ? POINTS_B : POINTS) + row);
    if (points == 0) return;
    score_add(fighter + F_SCORE, points);
    if (mode == 15 || (mode == 7 && S8(BATTLE + B_KIND_SC) == 5) || (mode == 0x10 && S8(BATTLE + B_159) == 3))
        score_add(*W(fighter + F_PARTNER) + F_SCORE, points);
}

#define PANEL_ANIMS    0x08A16B0Cu   /* +20, by the panel's kind */
#define DIGIT_PICTURES 0x08A166D8u   /* six bytes a picture, by its frame's +4 */
#define RESULTS        0x09523C88u   /* +0 the bonus, +4 / +8 the score parts, +12 the clear time */
#define F_RESULT_392   392           /* a word */
#define P_KIND         73            /* s8: 0 set match, 1, 2 with BATTLE + 5, 3 also then */

void f_08857678(Cpu *c);   /* (): the fighter the panel is for, by layout */
void f_088576EC(Cpu *c);   /* (pictures, n, digits): n into the pictures; gives the next */
void f_0882196C(Cpu *c);   /* (object, animation) */

static gaddr digits_put(Cpu *c, gaddr at, uint32_t n, uint32_t top) {
    ARG(0) = at; ARG(1) = n; ARG(2) = top; f_088576EC(c); return RESULT;
}

/* (panel): the next step, a wait of 0x17; set up as a 6-cell picture at (0xF6, 0x78) with the kind's
   animation (0 in a set match, else 1; 2 with BATTLE + 5, 3 when then BATTLE + 32 is clear or GAME + 137
   set); then the digits into its frame's pictures for the fighter: kind 0 the clear time and wins, 1
   the score parts and +392, 2 and 3 as 1 led by the time (and, for 2, the bonus); the last picture's
   bit 15 set. */
SFA_FUNC(08857810, score_panel_digits) {
    gaddr panel = ARG(0);
    *B(panel + 4) = (uint8_t)(*B(panel + 4) + 1);
    *H(panel + 82) = 0x17;
    f_08857678(c);
    gaddr fighter = RESULT;
    *B(panel + 9) = 4; *B(panel + 14) = 0; *H(panel + 86) = 6; *W(panel + 164) = 1; *W(panel + 148) = 1;
    *B(panel + 13) = 0; *B(panel + 12) = 0; *H(panel + 24) = 7;
    *B(panel + P_KIND) = 0;
    if (S8(BATTLE + B_SET_MATCH) == 0) {
        *B(panel + P_KIND) = 1;
        if (S8(BATTLE + 5) != 0) {
            *B(panel + P_KIND) = 2;
            if (S8(BATTLE + 32) == 0 || S8(GAME + G_137) != 0) *B(panel + P_KIND) = 3;
        }
    }
    int32_t kind = S8(panel + P_KIND);
    *H(panel + 18) = 0xF6;
    *H(panel + 22) = 0x78;
    ARG(0) = panel; ARG(1) = *W(PANEL_ANIMS + (uint32_t)kind * 4 + 20); ARG(2) = 0x78; f_0882196C(c);
    gaddr at = DIGIT_PICTURES + (uint32_t)*H(*W(panel + 28) + 4) * 6;
    if (kind == 0) {
        at = digits_put(c, at, *W(RESULTS + 12), 10);
        at = digits_put(c, at, (uint32_t)(int32_t)S16(fighter + F_426), 10);
    } else if (kind >= 1 && kind <= 3) {
        if (kind == 2) at = digits_put(c, at, *W(RESULTS), 100000);
        if (kind != 1) at = digits_put(c, at, *W(RESULTS + 12), 10);
        at = digits_put(c, at, *W(RESULTS + 4), 10000);
        at = digits_put(c, at, *W(RESULTS + 8), 10);
        at = digits_put(c, at, *W(fighter + F_RESULT_392), 1000000);
    }
    *H(at - 2) = (uint16_t)(*H(at - 2) | 0x8000);
}

#define E_STEP         6
#define E_SUBSTEP      7
#define E_SHOWN        141           /* s8: the fighter's +769 last seen */
#define F_STEP_ASKED   356           /* s8: twice the step to go to */
#define F_HITS_SHOWN_E 769
#define STEP_BY_HITS   0x08A17170u   /* s8 by the hits shown */
#define STEP_BY_KIND   0x08A17160u   /* s8 by the hit kind's low four bits */
#define EFFECT_STEPS   0x08A17120u

/* (effect, fighter): the effect's step: half the fighter's asked step (then cleared), or by its hits
   shown when they change; a fighter's hit to score (+248 bit 7) gives its step by kind (unless
   negative, or the step is 7 or more), loses the bit and scores (hit_score_points); then the step runs.
   The steps may read the effect and fighter from s1 / s0, so those are set as the PSP code sets them. */
SFA_FUNC(08857BD0, hit_effect_step) {
    gaddr effect = ARG(0), fighter = ARG(1);
    uint32_t s0 = get_s(c, 0), s1 = get_s(c, 1);
    c->r[29] -= 0x20;
    set_s(c, 1, effect); set_s(c, 0, fighter);
    int32_t asked = S8(fighter + F_STEP_ASKED);
    if (asked != 0) {
        *B(effect + E_STEP) = (uint8_t)(asked >> 1);
        *B(effect + E_SUBSTEP) = 0;
        *B(fighter + F_STEP_ASKED) = 0;
    } else {
        int8_t shown = S8(fighter + F_HITS_SHOWN_E);
        if (shown != S8(effect + E_SHOWN)) {
            *B(effect + E_SHOWN) = (uint8_t)shown;
            int8_t step = S8(STEP_BY_HITS + (uint32_t)(int32_t)S8(effect + E_SHOWN));
            if (step != 0) { *B(effect + E_STEP) = (uint8_t)step; *B(effect + E_SUBSTEP) = 0; }
        }
    }
    int32_t kind = S8(fighter + F_HIT_KIND_SC);
    ARG(2) = 0x08A10000u;
    if (kind < 0) {
        int8_t step = S8(STEP_BY_KIND + (uint32_t)(kind & 0xF));
        if (step >= 0 && *B(effect + E_STEP) < 7) {
            *B(effect + E_STEP) = (uint8_t)step;
            kind = S8(fighter + F_HIT_KIND_SC);
        }
        *B(fighter + F_HIT_KIND_SC) = (uint8_t)(kind & 0x7F);
        ARG(0) = effect; ARG(1) = (uint32_t)kind; f_088586C8(c);
    }
    gaddr step = *W(EFFECT_STEPS + (uint32_t)*B(effect + E_STEP) * 4);
    ARG(0) = effect; ARG(1) = fighter;
    rt_call_indirect(c, step);
    c->r[29] += 0x20;
    set_s(c, 0, s0); set_s(c, 1, s1);
}

/* ---- the score shown for a record ---- */

void f_0885847C(Cpu *c);   /* (object, -, 7): the score for the record */
void f_08858418(Cpu *c);   /* (object, n): its owner's animation n */
void f_088215C4(Cpu *c);   /* (object): drawn */

/* (object): the next step, the score for the record, x -0x40 (type 0) or 0x1C0, animation type + 16,
   drawn. */
SFA_FUNC(08857CFC, score_then_animate) {
    gaddr o = ARG(0);
    *B(o + 7) = (uint8_t)(*B(o + 7) + 1);
    *B(o + 139) = 7;
    *W(o + 148) = 6;
    ARG(0) = o; ARG(2) = 7; f_0885847C(c);
    uint32_t type = *B(o + 3);
    *H(o + 18) = type != 0 ? 0x1C0 : 0xFFC0;
    ARG(0) = o; ARG(1) = (uint32_t)(int32_t)(int16_t)(type + 0x10); f_08858418(c);
    ARG(0) = o; f_088215C4(c);
}

/* ---- a number as digit pictures ---- */

#define PICTURE_DIGIT_0        0x49
#define BLANK_PICTURE  0x4000

/* (pictures, value, divisor): the value's digits (as many as the divisor has) as pictures 0x49 + digit,
   six bytes apart from +4; leading zeros blank, a lone 0 drawn at the last; gives the place after. */
SFA_FUNC(088576EC, digits_as_pictures) {
    gaddr at = ARG(0);
    uint32_t value = ARG(1), divisor = ARG(2), started = 0, t = divisor;
    int32_t digits = -1;
    do { DIV(c, t, 10); t = c->lo; digits++; } while (t != 0);
    for (; digits >= 0; digits--, at += 6) {
        DIVU(c, value, divisor);
        if ((c->lo | started) == 0) *H(at + 4) = BLANK_PICTURE;
        else { started = 1; *H(at + 4) = (uint16_t)(c->lo + PICTURE_DIGIT_0); }
        value = c->hi;
        DIVU(c, divisor, 10);
        divisor = c->lo;
    }
    if (started == 0) *H(at - 2) = PICTURE_DIGIT_0;
    ARG(1) = PICTURE_DIGIT_0;
    RETURN(at);
}

/* ---- the reward count's shapes ---- */

#define B_7_BN         7
#define SHAPE_PICKS    0x08A17208u   /* s8 by the wait */
#define SHAPES_BN      0x08A17218u   /* four s16 */

void f_088585B0(Cpu *c);   /* (object): the reward counted */

/* (object, fighter): +139 counts down through its shapes; the reward counted and the next step with 60
   more unless the fighter shows its hits; with BATTLE + 7 step 3 instead. Drawn. */
SFA_FUNC(08857F8C, reward_count_shapes) {
    gaddr o = ARG(0), fighter = ARG(1);
    if (S8(o + 139) != 0) {
        *B(o + 139) = (uint8_t)(S8(o + 139) - 1);
        gaddr shape = SHAPES_BN + (uint32_t)(int32_t)S8(SHAPE_PICKS + (uint32_t)(int32_t)S8(o + 139)) * 2;
        *H(o + 0x70) = (uint16_t)S16(shape); *H(o + 0x72) = (uint16_t)S16(shape + 2);
        *H(o + 0x78) = (uint16_t)S16(shape + 4); *H(o + 0x7A) = (uint16_t)S16(shape + 6);
    }
    if (S8(BATTLE + B_7_BN) != 0) { *B(o + 7) = 3; *B(o + 127) = 0x15; *B(o + 119) = 0x15; }
    else if (S8(fighter + F_HITS_SHOWN_E) == 0) {
        ARG(0) = o; f_088585B0(c);
        *B(o + 7) = (uint8_t)(*B(o + 7) + 1);
        *B(o + 139) = 0x3C;
    }
    ARG(0) = o; f_088215C4(c);
}

/* ---- the gauge's digits ---- */

#define B_GAUGE_RECORD 92            /* the record whose gauge is shown */
#define GAUGE_ROWS     0x08A29888u   /* six bytes a row, from +0x96 down */
#define GAUGE_TENS     0x08A24B28u   /* u16 by digit */
#define GAUGE_ONES     0x08A24B14u

/* (object): the gauge's two numbers from the shown record (+346 x 10 / 128, and +348); when they change,
   its x fraction cleared, kept at +73 / +112, and the 13 row pairs given their glyphs (blank once the
   count is spent); +154's bit 15 set. */
SFA_FUNC(088812AC, gauge_digits) {
    gaddr o = ARG(0), record = *W(BATTLE + B_GAUGE_RECORD);
    int16_t tens = (int16_t)((int32_t)(int16_t)(S16(record + 346) * 10) >> 7);
    int16_t ones = S16(record + 348);
    if (S8(o + 73) == tens && S16(o + 112) == ones) return;
    *W(o + 16) = 0;
    *B(o + 73) = (uint8_t)tens;
    *H(o + 112) = (uint16_t)ones;
    gaddr row = GAUGE_ROWS + 0x96;
    for (int16_t n = 0xC; ; ) {
        gaddr next = row - 6;
        if (ones < 0) { *H(row + 4) = 0x4000; *H(next + 4) = 0x4000; }
        else {
            *H(row + 4) = *H(GAUGE_TENS + (uint32_t)(int32_t)tens * 2);
            *H(next + 4) = *H(GAUGE_ONES + (uint32_t)(int32_t)ones * 2);
            tens = (int16_t)(tens - 1);
            if (tens < 0) { ones = (int16_t)(ones - 1); tens = 9; }
        }
        row = next - 6;
        int16_t was = n; n = (int16_t)(n - 1);
        if (was == 0) break;
    }
    *H(GAUGE_ROWS + 154) |= 0x8000;
}

#define GAUGE_ROWS_KEPT 0x092E3E98u  /* u32: the rows the digits draw from */
#define GAUGE_DIGITS_ANIM 0x08A29A24u
#define G_PAUSE_69     69            /* s8: below 0 while the fight is held */
#define G_FIGHTING_42  42            /* u8 */

void f_08881D9C(Cpu *c);   /* (object, kind, x, y): set up */
void f_0882196C(Cpu *c);   /* (object, animation) */

/* (object): the gauge digits' start: set up as kind 0 at (0, 0x8C), its rows kept, +148 = 1, the digits
   drawn and its animation set. */
SFA_FUNC(088811C8, gauge_digits_start) {
    gaddr o = ARG(0);
    *H(o + 112) = 0;
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    ARG(0) = o; ARG(1) = 0; ARG(2) = 0; ARG(3) = 0x8C; f_08881D9C(c);
    *W(GAUGE_ROWS_KEPT) = GAUGE_ROWS;
    *W(o + 148) = 1;
    ARG(0) = o; f_088812AC(c);
    ARG(0) = o; ARG(1) = *W(GAUGE_DIGITS_ANIM); f_0882196C(c);
}

/* (object): the gauge digits' step: ended once the fight is held or over; else slid 0xA000 down, the
   digits and drawn. */
SFA_FUNC(08881240, gauge_digits_step) {
    gaddr o = ARG(0);
    if (S8(GAME + G_PAUSE_69) < 0 || S8(GAME + G_FIGHTING_42) == 0) { *B(o + 4) = (uint8_t)(*B(o + 4) + 1); return; }
    *W(o + 16) += 0xA000;
    ARG(0) = o; f_088812AC(c);
    ARG(0) = o; f_088215C4(c);
}


/* (obj): at +5 = 0, +5 = 1 and the count +18 = 24 while the round's +2 is clear, else the next step;
 * at +5 set, the count +18 one down, and at zero the next step (+4 one up, +5 cleared). */
SFA_FUNC(08887664, wait_round_2_count_18) {
    ARG(1) = *B(ARG(0) + 5);
    ARG(2) = 0x092E0000u;
    if (ARG(1) != 0) {
        ARG(1) = *B(ARG(0) + 18) - 1u;
        *B(ARG(0) + 18) = (uint8_t)ARG(1);
        ARG(1) &= 0xFF;
        if (ARG(1) != 0) return;
    } else {
        ARG(2) = 0x092E1228u;
        ARG(2) = (uint32_t)S16(ARG(2) + 2);
        ARG(1) += 1;
        if (ARG(2) == 0) {
            *B(ARG(0) + 5) = (uint8_t)ARG(1);
            *B(ARG(0) + 18) = 0x18;
            return;
        }
    }
    ARG(1) = *B(ARG(0) + 4);
    *B(ARG(0) + 5) = 0;
    ARG(1) += 1;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
}



/* (_, pair): the +769 of the pair's first (+136) from the +126 of the fighter record at 0x092E4338; the
 * second's (+140) +769 the sum of the +126 of 0x092E47D0 and 0x092E4C68 (99 at most), and its +357 the
 * greater of that and itself. */
SFA_FUNC(0886B5D8, set_769_from_records) {
    ARG(2) = 0x092E0000u;
    ARG(0) = *W(ARG(1) + 136);
    ARG(2) = 0x092E4338u;
    ARG(2) = (uint32_t)S8(ARG(2) + 126);
    *B(ARG(0) + 769) = (uint8_t)ARG(2);
    ARG(1) = *W(ARG(1) + 140);
    ARG(0) = 0x092E47D0u;
    ARG(2) = 0x092E0000u;
    ARG(0) = (uint32_t)S8(ARG(0) + 126);
    ARG(2) = 0x092E4C68u;
    ARG(2) = (uint32_t)S8(ARG(2) + 126);
    ARG(0) += ARG(2);
    ARG(2) = (int32_t)ARG(0) < 99;
    if (ARG(2) == 0) ARG(0) = 0x63;
    ARG(2) = (uint32_t)S8(ARG(1) + 357);
    *B(ARG(1) + 769) = (uint8_t)ARG(0);
    ARG(2) = (int32_t)ARG(2) < (int32_t)ARG(0);
    if (ARG(2) != 0) *B(ARG(1) + 357) = (uint8_t)ARG(0);
}



void f_0880A6CC(Cpu *c);

/* A three-digit count (at most 999) written from r7: the hundreds from the digit table at r2, the tens
 * from r10's table (r2's when there are no hundreds), r7 left at the units, r6 the count mod 100. */
static void count_digits(Cpu *c) {
    c->r[12] = 100;
    DIV(c, ARG(2), c->r[12]);
    c->r[13] = ARG(2);
    c->r[14] = c->lo;
    DIV(c, ARG(2), c->r[12]);
    ARG(2) = (uint32_t)S8(c->r[14] + RESULT);
    *B(ARG(3)) = (uint8_t)ARG(2);
    ARG(3) += 1;
    ARG(2) = c->hi;
    DIV(c, c->r[13], c->r[12]);
    c->r[12] = c->lo;
    ARG(2) &= 0xFFFF;
    DIV(c, ARG(2), c->r[11]);
    if (c->r[12] != 0) {
        RETURN(c->lo + c->r[10]);
    } else {
        c->r[12] = c->lo;
        RETURN(c->r[12] + RESULT);
    }
    RETURN((uint32_t)S8(RESULT));
    *B(ARG(3)) = (uint8_t)RESULT;
    ARG(3) += 1;
}

/* (fighter, y): the fighter's corner count when the round's banner (0x092E1228's +36) is off and the
 * fighter is in play (+373 clear; in mode 7 with +79 4 / 5 also a computer side once +16 is set):
 * in mode 7 the combo / time count (+20 + 1, or +79's 0x08A25A80 / 0x08A25A88 texts for kinds below
 * 7 / 7..8 with 0x095179E0's +10 + +108) as three digits, drawn (0x0880A6CC (text, 1, y, 0, 5)) unless
 * 0x08E75910's +32 has 0x40; otherwise the score (+352) as up to seven digits (spaces before the
 * first, '0' when none) in 0x08A25A84's text, drawn the same (s0 and ra kept at +32, 0x30 frame). */
SFA_FUNC(08887798, corner_count) {
    frame_alloc(c, 0x30);
    ARG(3) = 0x092E1228u;
    ARG(2) = (uint32_t)S8(ARG(3) + 36);
    ARG(1) <<= 16;
    frame_keep_s(c, 32, 0);
    frame_keep_ra(c, 36);
    ARG(1) = (uint32_t)((int32_t)ARG(1) >> 16);
    if (ARG(2) != 0) goto out;
    set_reg(c, R_T0, 0x08E75910u);
    set_reg(c, R_T2, (uint32_t)S8(get_reg(c, R_T0) + 114));
    set_reg(c, R_T1, 0);
    set_reg(c, R_V1, 7);
    ARG(2) = (uint32_t)S8(ARG(3) + 16);
    int cpu_side = 0;
    if (get_reg(c, R_T2) == get_reg(c, R_V1)) {
        RETURN((uint32_t)S8(ARG(3) + 79));
        set_reg(c, R_T3, 4);
        int k4 = RESULT == get_reg(c, R_T3);
        set_reg(c, R_T3, 5);
        if (k4 || RESULT == get_reg(c, R_T3)) {
            set_reg(c, R_T3, (uint32_t)S8(ARG(0) + 373));
            if (get_reg(c, R_T3) == 0 && ARG(2) != 0) { set_reg(c, R_T1, 1); cpu_side = 1; }
        }
    }
    if (!cpu_side) {
        if (ARG(2) != 0) goto out;
        ARG(2) = (uint32_t)S8(ARG(0) + 373);
        if (ARG(2) != 0) goto out;
    }
    set_reg(c, R_T3, 0x08A20000u);
    if (get_reg(c, R_T2) != get_reg(c, R_V1)) goto score;
    ARG(2) = ((uint32_t)S16(ARG(3) + 20) + 1) & 0xFFFF;
    RETURN((uint32_t)S8(ARG(3) + 79));
    if (ARG(2) == 0 && RESULT == 0) goto no_count;
    set_reg(c, R_T2, 0x08A20000u);
    set_reg(c, R_T4, (int32_t)RESULT < 7);
    set_reg(c, R_T3, 0xA);
    set_reg(c, R_T2, 0x08A25A96u);
    if (get_reg(c, R_T4) != 0) {
        ARG(3) = 0x08A20000u;
        set_reg(c, R_V1, *W(ARG(3) + 23168));
        RETURN(0x08A20000u);
        set_reg(c, R_T4, (int32_t)ARG(2) < 1000);
        ARG(3) = get_reg(c, R_V1) + 5;
        RETURN(0x08A25A8Cu);
        if (get_reg(c, R_T4) == 0) ARG(2) = 999;
        count_digits(c);
    } else {
        int k7 = RESULT == get_reg(c, R_V1);
        set_reg(c, R_V1, 8);
        if (k7 || RESULT == get_reg(c, R_V1)) {
            ARG(2) = 0x08A25A80u;
            set_reg(c, R_V1, *W(ARG(2) + 8));
            ARG(2) = (uint32_t)S8(ARG(3) + 108);
            ARG(3) = (uint32_t)S16(0x095179E0u + 10);
            RETURN(0x08A20000u);
            ARG(2) = (ARG(3) + ARG(2)) & 0xFFFF;
            ARG(3) = (int32_t)ARG(2) < 1000;
            RETURN(0x08A25A8Cu);
            if (ARG(3) == 0) ARG(2) = 999;
            ARG(3) = get_reg(c, R_V1);
            count_digits(c);
        }
    }
    DIV(c, ARG(2), get_reg(c, R_T3));
    ARG(2) = (uint32_t)S8(c->hi + get_reg(c, R_T2));
    *B(ARG(3)) = (uint8_t)ARG(2);
    *B(get_reg(c, R_V1) + 8) = 0;
    if (get_reg(c, R_T1) == 0) {
        ARG(2) = *B(get_reg(c, R_T0) + 32) & 0x40;
        if (ARG(2) != 0) goto no_count;
    }
    ARG(2) = ARG(1);
    set_s(c, 0, 1);
    ARG(0) = get_reg(c, R_V1);
    ARG(1) = 1; ARG(3) = 0; ARG(4) = 5;
    call(c, f_0880A6CC, 0x08887A04u);
    ARG(0) = 7;
    *B(RESULT + 3) = (uint8_t)ARG(0);
    *B(RESULT + 12) = (uint8_t)get_s(c, 0);
    goto out;
no_count:
    if (get_reg(c, R_T1) != 0) goto out;
    set_reg(c, R_T3, 0x08A20000u);
score:
    set_reg(c, R_T3, get_reg(c, R_T3) + (0x5A80));
    ARG(3) = *W(get_reg(c, R_T3) + 4);
    set_reg(c, R_T1, *W(ARG(0) + 352));
    set_reg(c, R_T2, 1000000);
    RETURN(0); ARG(2) = 0; set_reg(c, R_T0, 0x20); ARG(0) = 0xA;
    do {
        DIVU(c, get_reg(c, R_T1), get_reg(c, R_T2));
        set_reg(c, R_T4, c->lo | RESULT);
        set_reg(c, R_V1, ARG(3) + 1);
        if (get_reg(c, R_T4) == 0) {
            *B(ARG(3)) = (uint8_t)get_reg(c, R_T0);
        } else {
            DIVU(c, get_reg(c, R_T1), get_reg(c, R_T2));
            RETURN(1);
            set_reg(c, R_T4, c->lo + 0x30);
            *B(ARG(3)) = (uint8_t)get_reg(c, R_T4);
        }
        ARG(3) = get_reg(c, R_V1);
        DIVU(c, get_reg(c, R_T1), get_reg(c, R_T2));
        ARG(2) = (ARG(2) + 1) & 0xFFFF;
        set_reg(c, R_V1, (int32_t)ARG(2) < 7);
        ARG(5) = c->hi;
        DIVU(c, get_reg(c, R_T2), ARG(0));
        set_reg(c, R_T2, c->lo);
    } while (get_reg(c, R_V1) != 0);
    ARG(2) = ARG(1);
    if (RESULT == 0) { ARG(0) = 0x30; *B(ARG(3) - 1) = (uint8_t)ARG(0); }
    *B(ARG(3)) = 0;
    ARG(0) = *W(get_reg(c, R_T3) + 4);
    set_s(c, 0, 1); ARG(1) = 1; ARG(3) = 0; ARG(4) = 5;
    call(c, f_0880A6CC, 0x08887AE0u);
    ARG(0) = 7;
    *B(RESULT + 3) = (uint8_t)ARG(0);
    *B(RESULT + 12) = (uint8_t)get_s(c, 0);
out:
    frame_take_s(c, 32, 0);
    frame_take_ra(c, 36);
    frame_free(c, 0x30);
}



void f_08887798(Cpu *c);

/* The two fighters' 0x08887798 colours (0x48 / 0x118): in mode 7 with 0x092E12A1 5 and 0x092E1260 3
 * by the third side's +92 (order by 0x08E75945 2); otherwise for 0x092E12B0 and 0x092E12B4. */
SFA_FUNC(088876C0, fighter_colours) {
    frame_alloc(c, 0x20);
    ARG(0) = 0x08E75910u;
    ARG(2) = (uint32_t)S8(ARG(0) + 114);
    frame_keep_s(c, 16, 0);
    gaddr s0 = set_s(c, 0, 0x092E0000u);
    ARG(1) = 7;
    frame_keep_ra(c, 20);
    s0 = set_s(c, 0, s0 + (0x1228));
    int normal = 1;
    if (ARG(2) == ARG(1)) {
        ARG(1) = (uint32_t)S8(s0 + 79);
        ARG(2) = 5;
        if (ARG(1) == ARG(2)) {
            ARG(1) = (uint32_t)S16(s0 + 56);
            ARG(2) = 3;
            int three = ARG(1) == ARG(2);
            s0 = set_s(c, 0, 0x092E0000u);
            if (!three) goto done;
            ARG(1) = (uint32_t)S8(ARG(0) + 53);
            s0 = set_s(c, 0, s0 + (0x47D0));
            ARG(2) = 2;
            int two = ARG(1) == ARG(2);
            ARG(0) = *W(s0 + 92);
            if (two) {
                ARG(1) = 0x118; call(c, f_08887798, 0x08887724u);
                ARG(0) = s0;
                ARG(1) = 0x48; call(c, f_08887798, 0x08887730u);
            } else {
                ARG(1) = 0x48; call(c, f_08887798, 0x08887740u);
                ARG(0) = s0;
                ARG(1) = 0x118; call(c, f_08887798, 0x0888774Cu);
            }
            goto done;
        }
        normal = 0;
        ARG(0) = *W(s0 + 136);
    }
    if (normal) ARG(0) = *W(s0 + 136);
    ARG(1) = 0x48; call(c, f_08887798, 0x08887760u);
    ARG(0) = *W(s0 + 140);
    ARG(1) = 0x118; call(c, f_08887798, 0x0888776Cu);
done:
    frame_take_s(c, 16, 0);
    frame_take_ra(c, 20);
    frame_free(c, 0x20);
}


#include "../object/step.h"

SFA_FUNC(08887630, step_08887630) { run_step(c, *B(ARG(0) + 4), 0x08A25A70u, 5, 0x08887658u); }

