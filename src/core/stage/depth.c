/* Draw depths: how far forward each layer of a screen is drawn (a larger depth is in front). */
#include "../decomp.h"

#define DEPTHS 0x08A03B10u    /* u16 pairs: [column][row] */

/* The depth in the table's `row` (0 or 1) of `column`. */
SFA_FUNC(0880A3C4, draw_depth) {
    uint32_t row = ARG(0), column = ARG(1);
    RETURN(*(uint16_t *)guest_ptr(DEPTHS + (column * 2u + row) * 2u));
}

#include "../guest_mem.h"

/* The loop and end of a routine that turns a string round in place (s1 the string, s0 counting
   up from the front, a3 down from the back; 0x20 frame, s0, s1 and the return address kept): the
   two ends swapped until they meet; the string returned. */
SFA_FUNC(0880A68C, tail_string_reverse_loop) {
    do {
        ARG(0) = c->r[16] + c->r[17];
        ARG(1) = ARG(3) + c->r[17];
        ARG(2) = (uint32_t)S8(ARG(0));
        c->r[8] = (uint32_t)S8(ARG(1));
        c->r[16] += 1;
        *B(ARG(0)) = (uint8_t)c->r[8];
        ARG(3) -= 1;
        ARG(0) = (int32_t)c->r[16] < (int32_t)ARG(3);
        *B(ARG(1)) = (uint8_t)ARG(2);
    } while (ARG(0) != 0);
    c->r[2] = c->r[17];
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



/* (x, y, colour, text): the text into the 80 x 33 cell grid at 0x092DCA40 from (x, y) (nothing when
 * off it): each character a cell of 8, the low bits of the colour and the character; a space clears the
 * cell's character (0xFFFF) and moves on, a newline moves 0x80 bytes down, and 0 or '#' ends it. */
SFA_FUNC(0880A3E4, text_to_grid_ca40) {
    c->r[8] = ARG(2);
    ARG(2) = ARG(0) & 0xFFFF;
    ARG(0) = c->r[8] & 0xFFFF;
    c->r[8] = (int32_t)ARG(2) < 81;
    ARG(1) &= 0xFFFF;
    if (c->r[8] == 0) return;
    c->r[8] = (int32_t)ARG(1) < 33;
    int fits = c->r[8] != 0;
    c->r[8] = ARG(1) << 6;
    if (!fits) return;
    ARG(1) <<= 4;
    c->r[11] = ARG(0);
    ARG(0) = ARG(2) + c->r[8] + ARG(1);
    c->r[2] = (ARG(0) << 2) + 0x092DCA40u;
    ARG(2) = c->r[11] & 7;
    c->r[10] = 0x23;
    c->r[9] = 0xA;
    c->r[8] = 0x20;
    ARG(1) = 0xFFFFFFFFu;
    ARG(0) = 8;
    c->r[11] = *B(ARG(3));
    for (;;) {
        if (c->r[11] == 0 || c->r[11] == c->r[10]) return;
        if (c->r[11] == c->r[9]) {
            ARG(3) += 1;
            c->r[2] += 0x80;
            c->r[11] = *B(ARG(3));
        }
        if (c->r[11] == c->r[8]) {
            *H(c->r[2] + 2) = (uint16_t)ARG(1);
            ARG(3) += 1;
            c->r[2] += 4;
            c->r[11] = *B(ARG(3));
        }
        if (c->r[11] == c->r[9] || c->r[11] == c->r[8] || c->r[11] == 0 || c->r[11] == c->r[10]) continue;
        c->r[11] = *B(ARG(3));
        *B(c->r[2]) = (uint8_t)ARG(0);
        *B(c->r[2] + 1) = (uint8_t)ARG(2);
        ARG(3) += 1;
        *H(c->r[2] + 2) = (uint16_t)c->r[11];
        c->r[2] += 4;
        c->r[11] = *B(ARG(3));
    }
}

