/* Draw depths: how far forward each layer of a screen is drawn (a larger depth is in front). */
#include "../decomp.h"
#include "../frames.h"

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
    RETURN(c->r[17]);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



/* (x, y, colour, text): the text into the 80 x 33 cell grid at 0x092DCA40 from (x, y) (nothing when
 * off it): each character a cell of 8, the low bits of the colour and the character; a space clears the
 * cell's character (0xFFFF) and moves on, a newline moves 0x80 bytes down, and 0 or '#' ends it. */
SFA_FUNC(0880A3E4, text_to_grid_ca40) {
    set_reg(c, R_T0, ARG(2));
    ARG(2) = ARG(0) & 0xFFFF;
    ARG(0) = get_reg(c, R_T0) & 0xFFFF;
    set_reg(c, R_T0, (int32_t)ARG(2) < 81);
    ARG(1) &= 0xFFFF;
    if (get_reg(c, R_T0) == 0) return;
    set_reg(c, R_T0, (int32_t)ARG(1) < 33);
    int fits = get_reg(c, R_T0) != 0;
    set_reg(c, R_T0, ARG(1) << 6);
    if (!fits) return;
    ARG(1) <<= 4;
    set_reg(c, R_T3, ARG(0));
    ARG(0) = ARG(2) + get_reg(c, R_T0) + ARG(1);
    RETURN((ARG(0) << 2) + 0x092DCA40u);
    ARG(2) = get_reg(c, R_T3) & 7;
    set_reg(c, R_T2, 0x23);
    set_reg(c, R_T1, 0xA);
    set_reg(c, R_T0, 0x20);
    ARG(1) = 0xFFFFFFFFu;
    ARG(0) = 8;
    set_reg(c, R_T3, *B(ARG(3)));
    for (;;) {
        if (get_reg(c, R_T3) == 0 || get_reg(c, R_T3) == get_reg(c, R_T2)) return;
        if (get_reg(c, R_T3) == get_reg(c, R_T1)) {
            ARG(3) += 1;
            RESULT += 0x80;
            set_reg(c, R_T3, *B(ARG(3)));
        }
        if (get_reg(c, R_T3) == get_reg(c, R_T0)) {
            *H(RESULT + 2) = (uint16_t)ARG(1);
            ARG(3) += 1;
            RESULT += 4;
            set_reg(c, R_T3, *B(ARG(3)));
        }
        if (get_reg(c, R_T3) == get_reg(c, R_T1) || get_reg(c, R_T3) == get_reg(c, R_T0) || get_reg(c, R_T3) == 0 || get_reg(c, R_T3) == get_reg(c, R_T2)) continue;
        set_reg(c, R_T3, *B(ARG(3)));
        *B(RESULT) = (uint8_t)ARG(0);
        *B(RESULT + 1) = (uint8_t)ARG(2);
        ARG(3) += 1;
        *H(RESULT + 2) = (uint16_t)get_reg(c, R_T3);
        RESULT += 4;
        set_reg(c, R_T3, *B(ARG(3)));
    }
}



void f_0880A68C(Cpu *c);
void f_089F351C(Cpu *c);

/* (n, v): v in hex, zero-padded to 4 digits for n 2 or 8 for n 4 (2 otherwise), into the buffer
 * at 0x08AD92E4 (digits written lowest first, then turned round by 0x0880A68C); returns the
 * buffer. */
SFA_FUNC(0880A5CC, hex_text) {
    frame_alloc(c, 0x20);
    ARG(2) = ARG(0) & 0xFF;
    frame_keep_s(c, 20, 1);
    set_s(c, 1, 0x08AD92E4u);
    frame_keep_s(c, 16, 0);
    frame_keep_ra(c, 24);
    uint32_t width;
    if (ARG(2) == 2) { width = 4; ARG(3) = 2; }
    else { ARG(3) = 4; width = ARG(2) == 4 ? 8 : 2; }
    ARG(0) = width;
    uint32_t buf = get_s(c, 1), n = 0, v = ARG(1);
    do {
        uint32_t d = v & 0xF;
        *B(buf + n) = (uint8_t)(d + ((int32_t)d < 10 ? 0x30 : 0x37));
        n += 1;
        v >>= 4;
    } while (v != 0);
    ARG(1) = v;
    set_reg(c, R_T0, n);
    ARG(3) = n + buf;
    if ((int32_t)n < (int32_t)width) {
        do {
            *B(ARG(3)) = 0x30;
            set_reg(c, R_T0, get_reg(c, R_T0) + (1));
            ARG(3) = get_reg(c, R_T0) + buf;
        } while ((int32_t)get_reg(c, R_T0) < (int32_t)width);
    }
    *B(ARG(3)) = 0;
    set_s(c, 0, 0);
    ARG(0) = buf; call(c, f_089F351C, 0x0880A67Cu);
    ARG(3) = RESULT - 1;
    if ((int32_t)get_s(c, 0) < (int32_t)ARG(3)) { f_0880A68C(c); return; }
    RETURN(get_s(c, 1));
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_ra(c, 24);
    frame_free(c, 0x20);
}



void f_0880A534(Cpu *c);

/* A loop's end test: t3 == t2 returns, else the next pass (0x0880A534). */
SFA_FUNC(0880A52C, loop_end_t3_t2) {
    if (c->r[11] == c->r[10]) return;
    f_0880A534(c);
}



/* The text cell loop of a message layout (t7 the text, t3 its byte, v0 the cell pair at +0 /
 * +320, a2 the colour, a0 the blank glyph, a1 the glyph table; t0 / t1 / t2 the space,
 * newline and end codes). A newline moves v0 down a row (0x100); a space puts a blank cell;
 * any other byte its glyph (the a1 table's halfword at byte * 2 - 64, the lower half 0x20
 * on). 0 or t2 ends it. The entries are the branch targets the original jumps to. */
static void text_cells_run(Cpu *c, uint32_t entry) {
    switch (entry) {
    case 0x0880A534u: goto e_0880A534;
    case 0x0880A53Cu: goto e_0880A53C;
    case 0x0880A550u: goto e_0880A550;
    case 0x0880A574u: goto e_0880A574;
    case 0x0880A57Cu: goto e_0880A57C;
    case 0x0880A584u: goto e_0880A584;
    default: goto e_0880A58C;
    }
e_0880A524:
    if (c->r[11] == 0) return;
    if (c->r[11] == c->r[10]) return;
e_0880A534:
    if (c->r[11] == c->r[9]) {
e_0880A53C:
        ARG(3)++;                         /* newline: the next row */
        c->r[2] += 0x100;
        c->r[11] = *B(ARG(3));
    }
    if (c->r[11] == c->r[8]) {
e_0880A550:
        *B(RESULT) = (uint8_t)ARG(2);    /* space: a blank cell */
        *H(RESULT + 2) = (uint16_t)ARG(0);
        *B(RESULT + 320) = (uint8_t)ARG(2);
        *H(RESULT + 322) = (uint16_t)ARG(0);
        ARG(3)++;
        c->r[2] += 4;
        c->r[11] = *B(ARG(3));
    }
    if (c->r[11] == c->r[9]) goto e_0880A524;
e_0880A574:
    if (c->r[11] == c->r[8]) goto e_0880A524;
e_0880A57C:
    if (c->r[11] == 0) goto e_0880A524;
e_0880A584:
    if (c->r[11] == c->r[10]) goto e_0880A524;
e_0880A58C:
    c->r[11] = *B(ARG(3));                /* a glyph, its lower half 0x20 on */
    c->r[11] = (uint32_t)S16((c->r[11] << 1) + ARG(1) - 64);
    *B(RESULT) = (uint8_t)ARG(2);
    *B(RESULT + 1) = 0;
    *H(RESULT + 2) = (uint16_t)c->r[11];
    c->r[11] += 0x20;
    *B(RESULT + 320) = (uint8_t)ARG(2);
    ARG(3)++;
    *H(RESULT + 322) = (uint16_t)c->r[11];
    c->r[2] += 4;
    c->r[11] = *B(ARG(3));
    goto e_0880A524;
}

SFA_FUNC(0880A534, text_cells_at_a534) { text_cells_run(c, 0x0880A534u); }

SFA_FUNC(0880A53C, text_cells_newline) { text_cells_run(c, 0x0880A53Cu); }

SFA_FUNC(0880A550, text_cells_space) { text_cells_run(c, 0x0880A550u); }

SFA_FUNC(0880A574, text_cells_at_a574) { text_cells_run(c, 0x0880A574u); }

SFA_FUNC(0880A57C, text_cells_at_a57c) { text_cells_run(c, 0x0880A57Cu); }

SFA_FUNC(0880A584, text_cells_at_a584) { text_cells_run(c, 0x0880A584u); }

SFA_FUNC(0880A58C, text_cells_glyph) { text_cells_run(c, 0x0880A58Cu); }



void f_0880A52C(Cpu *c);

/* (x, y, text): a message put on the 80x32 cell screen at 0x092DCA40 (4 bytes a cell): the
 * cell loop 0x0880A52C with colour 8, the 0x08A03B40 glyphs and the codes 0x20 / 0xA / 0x23;
 * off-screen or empty text does nothing. */
SFA_FUNC(0880A4C8, text_cells_put) {
    uint32_t t3 = get_reg(c, R_T3);
    ARG(2) = ARG(1);
    uint32_t x = ARG(0) & 0xFFFF, y = ARG(2) & 0xFFFF;
    ARG(1) = x;
    ARG(0) = y;
    ARG(2) = (int32_t)x < 81;
    int fits = ARG(2) != 0;
    ARG(2) = (int32_t)y < 33;
    if (!fits) return;
    fits = ARG(2) != 0;
    ARG(2) = y << 6;
    if (!fits) return;
    ARG(0) = ARG(2) + (y << 4) + x;            /* y * 80 + x */
    RETURN((ARG(0) << 2) + 0x092DCA40u);
    ARG(0) = 0x092DCA40u;
    set_reg(c, R_T2, 0x23);
    set_reg(c, R_T1, 0xA);
    set_reg(c, R_T0, 0x20);
    ARG(2) = 8;
    ARG(0) = 0xFFFFFFFFu;
    t3 = set_reg(c, R_T3, *B(ARG(3)));
    ARG(1) = 0x08A03B40u;
    if (t3 == 0) return;
    f_0880A52C(c);
}

