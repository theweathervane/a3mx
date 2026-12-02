/* The colour-cycling object: an object that moves to its home, waits, and cycles two pairs of
 * colours in the palette list while it is drawn.
 *
 * Its steps go: move home, wait, signal the screen (GAME + 20 bit 0), wait for the screen's answer
 * (bit 7). While the screen is being skipped (BATTLE + 81) it goes straight home.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../guest_mem.h"

void f_0889E1EC(Cpu *c); void f_0889E318(Cpu *c);
void f_0889E3F8(Cpu *c);   /* (object): drawn */
void f_0889CE64(Cpu *c);   /* (object): moved across towards +114; whether it got there */
void f_0889CEA4(Cpu *c);   /* (object): moved down towards +114; whether it got there */

#define GAME          0x08E75910u
#define G_SIGNALS     20            /* s16: bit 0 the object waited, bit 7 the screen answered */
#define BATTLE        0x092E1228u
#define B_SKIPPING    81

#define O_STEP        5
#define O_ARRIVED     6             /* bit 0 across, bit 1 down */
#define O_X           16            /* a word: 16.16, the whole part at +18 */
#define O_Y           20            /* a word: 16.16, the whole part at +22 */
#define O_COLOUR_TIME 74            /* s8 */
#define O_COLOUR_ROW  77            /* s8 */
#define O_WAIT        82            /* s16 */
#define O_HOME_X      112           /* s16 */
#define O_HOME_Y      114           /* s16 */

#define BY_PLACE      0x08A2B058u   /* two colours by the low four bits of x and of y */
#define CYCLE         0x08A2B080u   /* pairs of colours, a pair a row */
#define CYCLE_WAITS   0x08A2B078u   /* s8 by row */
#define PALETTE_A     0x08A28324u   /* the palette entries the colours go to */
#define PALETTE_B     0x08A2832Au
#define PALETTE_C     0x08A2830Cu
#define PALETTE_D     0x08A28312u

static int skipping(void) { return S8(BATTLE + B_SKIPPING) != 0; }

static void next_step(gaddr object) { *B(object + O_STEP) = (uint8_t)(*B(object + O_STEP) + 1); }

/* A frame of waiting: 1 when the wait ran out. */
static int waited(gaddr object) {
    int16_t left = (int16_t)(S16(object + O_WAIT) - 1);
    *H(object + O_WAIT) = (uint16_t)left;
    return left == 0;
}

/* Its colours and its drawing, every frame. */
static void colours_and_draw(Cpu *c, gaddr object) {
    CALL1(f_0889E318, object);
    CALL1(f_0889E3F8, object);
}

/* (object): two colours by where it is; and when its colour time runs out, the next pair of the
   cycle, with the next time. */
SFA_FUNC(0889E318, colours_by_place) {
    gaddr object = ARG(0);
    *H(PALETTE_A) = *H(BY_PLACE + 2 * (uint32_t)(S16(object + O_X + 2) & 0xF));
    *H(PALETTE_B) = *H(BY_PLACE + 2 * (uint32_t)(S16(object + O_Y + 2) & 0xF));
    int time = S8(object + O_COLOUR_TIME);
    if (time < 0) return;
    *B(object + O_COLOUR_TIME) = (uint8_t)(time - 1);
    if ((int8_t)(time - 1) != 0) return;
    int row = S8(object + O_COLOUR_ROW);
    *B(object + O_COLOUR_ROW) = (uint8_t)(row + 1);
    *B(object + O_COLOUR_TIME) = (uint8_t)S8(CYCLE_WAITS + (uint32_t)row);
    int pair = (int16_t)(row + row);
    *H(PALETTE_C) = *H(CYCLE + 2 * (uint32_t)pair);
    *H(PALETTE_D) = *H(CYCLE + 2 * (uint32_t)(int32_t)(int16_t)(pair + 1));
}

/* (object): at home, in step 3. */
SFA_FUNC(0889E1EC, cycler_home) {
    gaddr object = ARG(0);
    int16_t x = S16(object + O_HOME_X), y = S16(object + O_HOME_Y);
    *B(object + O_STEP) = 3;
    *B(object + O_ARRIVED) = 0;
    *H(object + O_X + 2) = (uint16_t)x; *H(object + O_Y + 2) = (uint16_t)y;
    *H(object + O_Y) = 0; *H(object + O_X) = 0;
    colours_and_draw(c, object);
}

/* (object): a wait before the next step; drawn (without the colours). */
SFA_FUNC(0889DFF4, cycler_wait) {
    gaddr object = ARG(0);
    if (skipping()) { CALL1(f_0889E1EC, object); return; }
    if (waited(object)) { *B(object + O_ARRIVED) = 0; next_step(object); }
    CALL1(f_0889E3F8, object);
}

/* (object): moving home, across and down each until it arrives (across is run with +114 holding the
   home's x, as the move function wants); both there: the next step, a wait of 16, the colour cycle
   started. */
SFA_FUNC(0889E060, cycler_move_home) {
    gaddr object = ARG(0);
    if (skipping()) { CALL1(f_0889E1EC, object); return; }
    uint32_t arrived = *B(object + O_ARRIVED);
    if (!(arrived & 1)) {
        int16_t home_y = S16(object + O_HOME_Y);
        *H(object + O_HOME_Y) = (uint16_t)S16(object + O_HOME_X);
        int there = CALL1(f_0889CE64, object) != 0;
        arrived = *B(object + O_ARRIVED);
        if (there) {
            *H(object + O_X + 2) = (uint16_t)S16(object + O_HOME_X); *H(object + O_X) = 0;
            *B(object + O_ARRIVED) = (uint8_t)(arrived | 1);
            arrived = *B(object + O_ARRIVED);
        }
        *H(object + O_HOME_Y) = (uint16_t)home_y;
    }
    if (!(arrived & 2)) {
        int there = CALL1(f_0889CEA4, object) != 0;
        arrived = *B(object + O_ARRIVED);
        if (there) {
            *H(object + O_Y + 2) = (uint16_t)S16(object + O_HOME_Y); *H(object + O_Y) = 0;
            *B(object + O_ARRIVED) = (uint8_t)(arrived | 2);
            arrived = *B(object + O_ARRIVED);
        }
    }
    if (arrived == 3) {
        next_step(object);
        *B(object + O_ARRIVED) = 0;
        *H(object + O_WAIT) = 0x10;
        *B(object + O_COLOUR_TIME) = 1;
    }
    colours_and_draw(c, object);
}

/* (object): a wait, then the next step and the signal to the screen. */
SFA_FUNC(0889E160, cycler_wait_flag) {
    gaddr object = ARG(0);
    if (skipping()) { CALL1(f_0889E1EC, object); return; }
    if (waited(object)) {
        next_step(object);
        *H(GAME + G_SIGNALS) = (uint16_t)(S16(GAME + G_SIGNALS) | 1);
    }
    colours_and_draw(c, object);
}

/* (object): waits for the screen's answer, then the next step and a wait of 16. */
SFA_FUNC(0889E240, cycler_await_flag) {
    gaddr object = ARG(0);
    if (S16(GAME + G_SIGNALS) & 0x80) {
        next_step(object);
        *H(object + O_WAIT) = 0x10;
    }
    colours_and_draw(c, object);
}


void f_0889E318(Cpu *c);
void f_0889E3F8(Cpu *c);

static void frame_s0_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its count at +82 one down; at zero its step (+4) one up and bit 0 of the half-word at
 * 0x08E75924 set; then on even counts 0x0889E318 and 0x0889E3F8 (0x20 frame). */
SFA_FUNC(0889E29C, count_82_mark_5924_even_calls) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] -= 1;
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 4) + 1u;
        c->r[5] = 0x08E70000u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] + 0x5910;
        c->r[5] = (uint32_t)S16(ARG(0) + 20) | 1;
        *H(ARG(0) + 20) = (uint16_t)c->r[5];
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 82) & 1;
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; f_0889E318(c);
        ARG(0) = c->r[16]; f_0889E3F8(c);
    }
    frame_s0_out(c);
}

