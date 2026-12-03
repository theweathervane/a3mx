/* A scrolling list of six entries (an object with the entries from +0x20, 16 bytes each), moved on
 * by a few steps: picking pieces, changing speed, waiting, and settling.
 *
 * Each step first asks whether the screen is being skipped; if so it hands over to the list's skip
 * step instead.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "frames.h"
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

/* ---- a text scroller ---- */

#define SCROLL_SPEED   20            /* u32, 16.16 */
#define SCROLL_X       24            /* u32, 16.16 */
#define SCROLL_Y       28            /* u32, 16.16; the whole pixels at +30 */
#define SCROLL_LINE    40            /* s16: the first line shown */
#define SCROLL_LINES   0x08AB7378u   /* u16 by line: an entry, 0 blank, 0xFFFF the end */
#define SCROLL_ENTRIES 0x08AB6F60u   /* 8 bytes an entry: colour (u16), x (s16), text */
#define SCROLL_SHOWN   18            /* lines drawn at once */

void f_0880A6CC(Cpu *c);   /* (text, font, x, y, colour): a text */

/* The top 16 bits of a 16.16 value, rounded toward 0. */
static int32_t whole_part(uint32_t v) {
    uint32_t round = (uint32_t)((int32_t)v >> 16) >> 16;
    return (int32_t)(v + round) >> 16;
}

/* The scroll's slope: speed << 12 over speed, as the PSP code divides it (left in lo / hi). */
static uint32_t scroll_slope(Cpu *c, uint32_t speed) { DIV(c, speed << 12, speed); return c->lo; }

/* (scroller): moved up and right by its speed; past y -23 the next line comes in 16 lower. Up to 18
   lines are drawn 16 pixels apart, each lower line further left by the slope; the end of the lines
   ends the scroller. */
SFA_FUNC(089DDEEC, text_scroller) {
    gaddr o = ARG(0);
    uint32_t speed = *W(o + SCROLL_SPEED);
    *W(o + SCROLL_Y) -= speed;
    uint32_t across = *W(o + SCROLL_X) + speed;
    *W(o + SCROLL_X) = across;
    int32_t y = S16(o + SCROLL_Y + 2);
    if (y < -23) {
        uint32_t slope = scroll_slope(c, speed);
        *H(o + SCROLL_LINE) = (uint16_t)(S16(o + SCROLL_LINE) + 1);
        *H(o + SCROLL_Y + 2) = (uint16_t)(y + 0x10);
        y = S16(o + SCROLL_Y + 2);
        across -= slope << 8;
        *W(o + SCROLL_X) = across;
    }
    int32_t x = (int16_t)whole_part(across);
    for (int32_t i = 0; i < SCROLL_SHOWN; i++) {
        uint32_t line = *H(SCROLL_LINES + (uint32_t)(S16(o + SCROLL_LINE) + i) * 2);
        if (line == 0xFFFF) { *B(o + 4) = (uint8_t)(*B(o + 4) + 1); return; }
        if (line != 0) {
            gaddr e = SCROLL_ENTRIES + line * 8;
            int32_t lean = whole_part(scroll_slope(c, speed) * 4352);
            c->r[9] = (uint32_t)lean;   /* as the PSP code leaves it */
            ARG(0) = *W(e + 4); ARG(1) = 7;
            ARG(2) = (uint32_t)(int32_t)(int16_t)(x + S16(e + 2) - lean + 0x110);
            ARG(3) = (uint32_t)y;
            c->r[8] = *H(e) & 0xFF;
            f_0880A6CC(c);
            speed = *W(o + SCROLL_SPEED);
        }
        uint32_t slope = scroll_slope(c, speed);
        y = (int16_t)(y + 0x10);
        across -= slope << 8;
        x = (int16_t)whole_part(across);
    }
}

/* (scroller): started at its first line and run once. */
SFA_FUNC(089DDEC4, text_scroller_start) {
    gaddr o = ARG(0);
    *B(o + 4) = 1; *H(o + SCROLL_LINE) = 0; *B(o + 1) = 0;
    ARG(1) = 1;
    f_089DDEEC(c);
}


void f_08886590(Cpu *c);
void f_0882B8EC(Cpu *c);

/* (screen): a menu press (with +10 set and 0x08E7606C set) calls 0x08886590; otherwise, and without a
   press, +5 on, +18 = 4 and its three entries from +32 (16 bytes each) step: +11 doubled, +10 flipped. */
SFA_FUNC(08885F2C, screen_blink) {
    gaddr o = ARG(0);
    uint32_t s0 = get_s(c, 0), s1 = get_s(c, 1), ra = return_address(c);
    frame_alloc(c, 0x20);
    *W(frame_at(c, 16)) = s0; set_s(c, 0, o);
    *W(frame_at(c, 20)) = s1; set_s(c, 1, 2);
    *W(frame_at(c, 24)) = ra;
    ARG(0) = 0x08E75910u; ARG(1) = 0x092E1228u; f_0882B8EC(c);
    int skip = RESULT != 0 && (*B(o + 10) == 0 || *B(0x08E70000u + 0x6068 + 4) != 0);
    if (skip) { ARG(0) = o; f_08886590(c); }
    else {
        *B(o + 5) = (uint8_t)(*B(o + 5) + 1);
        *B(o + 0x12) = 4;
        gaddr p = o + 0x20;
        for (int32_t k = 2; ; ) {
            *B(p + 11) = (uint8_t)(*B(p + 11) << 1);
            *B(p + 10) = (uint8_t)~S8(p + 10);
            int32_t old = k;
            k = (int8_t)(k - 1);
            p += 0x10;
            if (old == 0) break;
        }
        set_s(c, 1, 0xFFFFFFFFu); set_s(c, 0, p);
    }
    set_s(c, 0, s0); set_s(c, 1, s1); set_return_address(c, ra); frame_free(c, 0x20);
}
