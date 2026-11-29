/* A scrolling list of six entries (an object with the entries from +0x20, 16 bytes each), moved on
 * by a few steps: picking pieces, changing speed, waiting, and settling.
 *
 * Each step first asks whether the screen is being skipped; if so it hands over to the list's skip
 * step instead.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../guest_mem.h"

void f_08886454(Cpu *c);   /* (list): the scroll itself (below) */
void f_0882B8EC(Cpu *c);   /* (game, battle): whether the screen is being skipped */
void f_08886590(Cpu *c);   /* (list): the skip step */
void f_0888639C(Cpu *c);   /* (list, piece): moves a piece on; 0 when it is done */

#define GAME          0x08E75910u
#define BATTLE        0x092E1228u
#define SKIP_ANYWAY   0x08E7606Cu

#define L_STEP        5
#define L_16          16            /* s16 */
#define L_18          18            /* s16 */
#define L_COUNT       0x10          /* which of a table's rows comes next */
#define L_PIECE_ROW   0x11
#define L_WAIT        0x12          /* s8: frames until the next row */
#define L_PIECE_TIME  0x13          /* s8 */
#define ENTRIES       0x20          /* six entries, 16 bytes each */

/* an entry */
#define E_SET_DOWN    1             /* not wrapped any more */
#define E_Y           2             /* s16 */
#define E_X           4             /* s16 */
#define E_BACKWARDS   10            /* s8: below zero, the step goes back */
#define E_STEP        11            /* the step size */

#define PIECES        0x08A25800u   /* which piece, by row */
#define PIECE_WAITS   0x08A25804u   /* s8 by row; below zero ends the step */
#define SPEEDS        0x08A25812u   /* two s8 a row: a wait and a step size */
#define HOMES         0x08A257E8u   /* two s16 an entry: where it settles */

static gaddr entry(gaddr list, uint32_t n) { return list + ENTRIES + n * 0x10; }

/* The skip: answers 1 when it took the frame. */
static int skipped(Cpu *c, gaddr list) {
    if (CALL2(f_0882B8EC, GAME, BATTLE) == 0) return 0;
    if (*B(list + 10) != 0 && *B(SKIP_ANYWAY) == 0) return 0;
    CALL1(f_08886590, list);
    return 1;
}

/* Every entry back at its home, and no longer wrapped when `set_down`. */
static void entries_home(gaddr list, uint32_t count, int set_down) {
    for (uint32_t k = 0; k < count; k++) {
        gaddr e = entry(list, k);
        if (set_down) *B(e + E_SET_DOWN) = 1;
        *H(e + E_Y) = (uint16_t)S16(HOMES + 4 * k);
        *H(e + E_X) = (uint16_t)S16(HOMES + 4 * k + 2);
    }
}

/* (list): moves the six entries by their steps: the first three across (+4), wrapping within
   0..240, the next three down (+2), wrapping back by 400 from 64; an entry set down does not
   wrap. Ten bits are kept. */
SFA_FUNC(08886454, scroll_six) {
    gaddr list = ARG(0);
    for (uint32_t k = 0; k < 6; k++) {
        gaddr e = entry(list, k);
        int step = S8(e + E_BACKWARDS) >= 0 ? *B(e + E_STEP) : (int16_t)-(int32_t)*B(e + E_STEP);
        int across = k < 3;
        int at = (int16_t)(step + S16(e + (across ? E_X : E_Y)));
        if (*B(e + E_SET_DOWN) == 0) {
            if (across) {
                if (at < 0) at = (int16_t)(at + 240);
                if (at > 240) at = (int16_t)(at - 240);
            } else if (at >= 64) at = (int16_t)(at - 400);
        }
        *H(e + (across ? E_X : E_Y)) = (uint16_t)(at & 0x3FF);
    }
}

/* (list): a piece is moved on; once it is done its time runs down, and then the next row's wait
   comes (a wait below zero ends the step). The list scrolls. */
SFA_FUNC(08885C40, scroll_step_pieces) {
    gaddr list = ARG(0);
    if (skipped(c, list)) return;
    if (CALL2(f_0888639C, list, list + *B(PIECES + *B(list + L_PIECE_ROW))) == 0) {
        int8_t left = (int8_t)(S8(list + L_PIECE_TIME) - 1);
        *B(list + L_PIECE_TIME) = (uint8_t)left;
        if (left < 0) {
            uint32_t row = *B(list + L_PIECE_ROW);
            *B(list + L_PIECE_ROW) = (uint8_t)(row + 1);
            int8_t wait = S8(PIECE_WAITS + row);
            *B(list + L_WAIT) = (uint8_t)wait;
            if (wait < 0) {
                *H(list + L_16) = 0;
                *B(list + L_STEP) = (uint8_t)(*B(list + L_STEP) + 1);
                *H(list + L_18) = 0;
            }
        }
    }
    CALL1(f_08886454, list);
}

/* (list): when the wait runs out, the next row gives a new wait and the first three entries' step
   size. A wait below zero ends the step: the entries go home and wait 6 frames. Otherwise the list
   scrolls. */
SFA_FUNC(08885D34, scroll_step_speeds) {
    gaddr list = ARG(0);
    if (skipped(c, list)) return;
    int8_t left = (int8_t)(S8(list + L_WAIT) - 1);
    *B(list + L_WAIT) = (uint8_t)left;
    if (left >= 0) { CALL1(f_08886454, list); return; }
    int row = S8(list + L_COUNT);
    gaddr speeds = SPEEDS + (uint32_t)(row << 1);
    int8_t wait = S8(speeds), size = S8(speeds + 1);
    *B(list + L_COUNT) = (uint8_t)(row + 1);
    for (uint32_t k = 0; k < 3; k++) *B(entry(list, k) + E_STEP) = (uint8_t)size;
    *B(list + L_WAIT) = (uint8_t)wait;
    if (wait >= 0) { CALL1(f_08886454, list); return; }
    *B(list + L_STEP) = (uint8_t)(*B(list + L_STEP) + 1);
    *B(list + L_WAIT) = 6;
    entries_home(list, 3, 0);
}

/* (list): a step that only waits; the list scrolls. */
SFA_FUNC(08885E94, scroll_step_wait) {
    gaddr list = ARG(0);
    if (skipped(c, list)) return;
    int8_t left = (int8_t)(S8(list + L_WAIT) - 1);
    *B(list + L_WAIT) = (uint8_t)left;
    if (left < 0) *B(list + L_STEP) = (uint8_t)(*B(list + L_STEP) + 1);
    CALL1(f_08886454, list);
}

/* (list): the last step: it scrolls until the wait runs out, then all six entries are set down at
   home. */
SFA_FUNC(08885FE8, scroll_step_settle) {
    gaddr list = ARG(0);
    if (skipped(c, list)) return;
    int8_t left = (int8_t)(S8(list + L_WAIT) - 1);
    *B(list + L_WAIT) = (uint8_t)left;
    if (left >= 0) { CALL1(f_08886454, list); return; }
    *H(list + L_16) = 0;
    *B(list + L_STEP) = (uint8_t)(*B(list + L_STEP) + 1);
    entries_home(list, 6, 1);
}
