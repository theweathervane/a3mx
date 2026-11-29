/* A bar's row of icons, shown one by one (the icons themselves are filled by bar_icons_fill in
 * hud/bar_numbers.c).
 *
 * Its steps: set up and placed beside its owner's side, then the icons come in every fourth frame,
 * then it signals the screen (GAME + 20 bit 5) and waits for the screen to move on. While the
 * screen is being skipped (BATTLE + 81) the whole row is shown at once.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../guest_mem.h"

void f_0889F31C(Cpu *c);
void f_0889F35C(Cpu *c);   /* (bar): the icons filled; answers how many are still to show */
void f_0889CFE8(Cpu *c);   /* (bar, 0): an object's set-up */
void f_088988FC(Cpu *c);   /* (fighter, 16): its side */
void f_0889FB94(Cpu *c);   /* (bar): its y */
void f_0882196C(Cpu *c);   /* (object, animation): starts an animation */

#define GAME          0x08E75910u
#define G_SIGNALS     20            /* s16: bit 5 the row is full; the high byte 3: the screen moves on */
#define BATTLE        0x092E1228u
#define B_ICONS       72            /* s16: the last icon of the row */
#define B_SKIPPING    81

#define R_STATE       4
#define R_STEP        5
#define R_X           18            /* s16 */
#define R_Y           22            /* s16 */
#define R_SHOWN       82            /* s16: how many icons it shows */
#define R_86          86
#define R_OWNER       92
#define R_TIMER       112           /* s16 */
#define R_148         148           /* a word */

#define SIDE_X        0x08A2B180u   /* s16 by side */
#define ICON_ROW      0x08A282C6u   /* the row drawn: six bytes an icon, the picture at +4 */
#define ICON_BLANK    0x1EF
#define ROW_ANIMATION 0x08A28410u

/* (bar, more): the row at its end: every icon shown, and `more` past them. */
SFA_FUNC(0889F31C, icon_row_end) {
    gaddr bar = ARG(0);
    *B(bar + R_STEP) = 1; *B(bar + R_STATE) = 1;
    *H(bar + R_SHOWN) = (uint16_t)((int16_t)ARG(1) + S16(BATTLE + B_ICONS));
    CALL1(f_0889F35C, bar);
}

/* (bar): the first step: set up, placed by the owner's side, all ten icons blanked (their top bit
   kept), filled, and its animation started. After that: the end while skipping, or the next state
   once the screen moves on. */
SFA_FUNC(0889F0DC, icon_row_start) {
    gaddr bar = ARG(0);
    if (*B(bar + R_STEP) == 0) {
        CALL2(f_0889CFE8, bar, 0);
        *B(bar + R_STEP) = (uint8_t)(*B(bar + R_STEP) + 1);
        *W(bar + R_148) = 2;
        *H(bar + R_86) = 8;
        *H(bar + R_TIMER) = 0x10;
        *H(bar + R_X) = (uint16_t)S16(SIDE_X + CALL2(f_088988FC, *W(bar + R_OWNER), 0x10) * 2);
        *H(bar + R_Y) = (uint16_t)CALL1(f_0889FB94, bar);
        for (uint32_t i = 0; i < 10; i++) {
            gaddr icon = ICON_ROW + i * 6;
            *H(icon + 4) = (uint16_t)((*H(icon + 4) & 0x8000) | ICON_BLANK);
        }
        CALL1(f_0889F35C, bar);
        CALL2(f_0882196C, bar, *W(ROW_ANIMATION));
    } else if (S8(BATTLE + B_SKIPPING) != 0) {
        CALL2(f_0889F31C, bar, 2);
    } else if ((S16(GAME + G_SIGNALS) & 0xFF00) == 0x300) {
        *B(bar + R_STEP) = 0;
        *B(bar + R_STATE) = (uint8_t)(*B(bar + R_STATE) + 1);
    }
}

/* (bar): every fourth frame one more icon shows (up to the whole row); when none are left to show,
   the next step and the signal to the screen. */
SFA_FUNC(0889F254, icon_row_fill) {
    gaddr bar = ARG(0);
    if (S8(BATTLE + B_SKIPPING) != 0) { CALL2(f_0889F31C, bar, 0); return; }
    int16_t left = (int16_t)(S16(bar + R_TIMER) - 1);
    *H(bar + R_TIMER) = (uint16_t)left;
    if (left == 0) {
        *H(bar + R_TIMER) = 4;
        *H(bar + R_SHOWN) = (uint16_t)(S16(bar + R_SHOWN) + 1);
        int16_t all = (int16_t)(S16(BATTLE + B_ICONS) + 1);
        if (all < S16(bar + R_SHOWN)) *H(bar + R_SHOWN) = (uint16_t)all;
    }
    if (CALL1(f_0889F35C, bar) == 0) {
        *B(bar + R_STEP) = (uint8_t)(*B(bar + R_STEP) + 1);
        *H(GAME + G_SIGNALS) = (uint16_t)(S16(GAME + G_SIGNALS) | 0x20);
    }
}
