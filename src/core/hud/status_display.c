/* The fight's status display: every piece laid out (the bars, the names, the win marks, the gauges and
 * their levels, for both sides), and the run's own line in the modes with a list of opponents.
 * Written by reading the translations; checked against them by the snapshot test.
 */
#include "../object/step.h"
#include "../frames.h"
#include "../guest_mem.h"

#define GAME   0x08E75910u
#define BATTLE 0x092E1228u
#define F1     0x092E3EA0u   /* the fighters, as fighter_at(0) - (2) */
#define F2     0x092E4338u
#define F3     0x092E47D0u
#define PAIR   0x095179E0u   /* the run: +4 its fights, +12 - +14 its time */

void f_0880AEA8(Cpu *c); void f_0888F0EC(Cpu *c); void f_0888FF38(Cpu *c); void f_0888D8BC(Cpu *c);

/* The display's pieces are 0x40 bytes each from +0x34 of the display: +0 whether it is a picture
   (1) or a box (0), +2 and +54 its palette and a flag, +6 and +10 its place, +14 and +26 a box's
   size (+12 and +24 its start), +36.. its colours, +56 its layer, +60 its picture. */
#define PIECE(o, n) ((o) + 0x34u + 0x40u * (uint32_t)(n))

static void place(gaddr p, uint8_t kind, uint8_t layer, uint32_t x, uint32_t y) {
    *B(p) = kind; *B(p + 56) = layer; *H(p + 6) = (uint16_t)x; *H(p + 10) = (uint16_t)y;
}
static void box(gaddr p, uint8_t layer, uint32_t x, uint32_t y, uint32_t w, uint32_t h) {
    place(p, 0, layer, x, y);
    *H(p + 12) = 0; *H(p + 24) = 0; *H(p + 14) = (uint16_t)w; *H(p + 26) = (uint16_t)h;
}
static void pal(gaddr p, uint8_t palette) { *B(p + 2) = palette; *B(p + 54) = 0x10; }

/* A box's colours from a 15-bit colour: each part as a byte, the same at all four corners. */
static void tint(gaddr p, uint32_t colour) {
    uint8_t r = (uint8_t)((colour & 0x7C00) >> 8), g = (uint8_t)((colour & 0x3E0) >> 3);
    uint8_t b = (uint8_t)((colour & 0x1F) << 2);
    *B(p + 48) = r; *B(p + 42) = g; *B(p + 36) = b;
    *B(p + 39) = b; *B(p + 38) = b; *B(p + 37) = b;
    *B(p + 45) = g; *B(p + 44) = g; *B(p + 43) = g;
    *B(p + 51) = r; *B(p + 50) = r; *B(p + 49) = r;
}

/* A win mark's picture from how the round was won (0 for none: the empty mark 0xF3): the kind
   in the low four bits through the table at 0x08A26D1C, 10 further for bit 6 and 20 for bit
   5. */
static void win_mark(gaddr p, int32_t how) {
    if (how == 0) { *H(p + 60) = 0xF3; return; }
    *H(p + 60) = *H(0x08A26D1Cu + 2 * ((uint32_t)how & 0xF));
    if (how & 0x40) *H(p + 60) = (uint16_t)(*H(p + 60) + 0xA);
    if (how & 0x20) *H(p + 60) = (uint16_t)(*H(p + 60) + 0x14);
}

/* One digit of the level in a fighter's gauge record (+784, when it is in use): the picture
   0x16E plus the level and one, either its tens or what is left over. */
static void level_digit(Cpu *c, gaddr p, gaddr fighter, int tens) {
    gaddr gauge = *W(fighter + 784);
    if (gauge == 0 || S8(gauge) == 0) return;
    uint32_t level = *B(*W(fighter + 784) + 4) + 1u;
    *H(p + 60) = (uint16_t)(0x16E + (tens ? level / 10 : level % 10));
}

/* The fighter's state for the display's tables: 0x10 further in its extra state (+309), 0x18
   with +308, 8 when its gauge record is in use. */
static uint32_t state_offset(gaddr fighter) {
    if (S8(fighter + 309) != 0) return 0x10;
    if (S8(fighter + 308) != 0) return 0x18;
    gaddr gauge = *W(fighter + 784);
    return (gauge != 0 && S8(gauge) != 0) ? 8 : 0;
}

/* The style a side shows (0, 1 or 2 from the sign of the fighter's +386: below 0, 0, above),
   kept at `at`. */
static void style_from(gaddr at, int32_t v) {
    *B(at) = v == 0 ? 1 : v > 0 ? 2 : 0;
}

/* A sheet for one side: the table's entry for the style picks which of the sheets (0x20 bytes
   each, the second set 0x440 further on) is loaded as `number`. */
static void load_sheet(Cpu *c, uint32_t entry, int second, uint32_t number) {
    uint32_t off = entry << 5;
    if (second) {
        off += 0x440;
        off += (uint32_t)((int32_t)off >> 2) >> 30;
        off = (uint32_t)((int32_t)off >> 2) << 2;
    }
    ARG(1) = *W(0x092D9E40u) + off;
    ARG(0) = 0; ARG(2) = 0; ARG(3) = number; ARG(4) = 1;
    f_0880AEA8(c);
}

/* (o): the status display's step that lays everything out. The count at +2 goes up. The two
   fighters shown are chosen by the kind of fight (the battle's +56): the first two, the first
   and third, or the third and second; in kind 3 the battle's own choice (+136) with the first or
   second. Each side's style (+16 and +36) comes from its fighter's +386, 0 when its +371 is 2,
   and 3 (the old one kept at +17 and +37) when its gauge record is in use; the four sheets for
   the two styles are loaded, and the display's three routines run. Then every piece is placed,
   those that hang from the top 0x28 or 0x10 or 0x1D less the display's drop (+4, set to 0x30 when
   the battle's +2 is 0), those at the bottom that much more: the frame and the two names, the
   two life bars with their colours, the timer, each side's win marks (not in game mode 2; the
   second and third only for fights of that many rounds), its gauge with its level, its style's
   own pieces, and its portrait or its mark. Last, in game mode 6 (or 0x10 with the battle's
   +159 at 2, or with the game's +137 set and the link's +904 at 2) the win marks not yet earned
   are hidden. */
SFA_FUNC_WRAPPED(0888DB10, status_display_layout, ism_presentation_wt_gauge) {   /* (extensions/wt_boss_view.c: a Final Bison's I-ISM label) */
    gaddr o = ARG(0);
    gaddr a = ARG(3), b = ARG(4);
    *B(o + 2) = (uint8_t)(*B(o + 2) + 1);
    int32_t kind = S16(BATTLE + 56);
    int32_t v;
    if (kind >= 0 && kind < 4) {
        if (kind == 0) { a = F1; b = F2; }
        else if (kind == 1) { a = F1; b = F3; }
        else if (kind == 2) { a = F3; b = F2; }
        else {
            a = *W(BATTLE + 136);
            if (S8(a + 337) != 2) { a = F1; b = F3; }
            else b = S8(F1 + 373) == 0 ? F1 : F2;
        }
        v = S8(a + 386);
    } else {
        if (kind >= 4) a = 0x092E0000u;
        v = S8(a + 386);
    }
    style_from(o + 16, v);
    style_from(o + 36, S8(b + 386));
    if (S8(a + 371) == 2) *B(o + 16) = 0;
    int32_t style1 = S8(o + 16);
    if (S8(b + 371) == 2) *B(o + 36) = 0;
    if (S16(BATTLE + 2) == 0) *H(o + 4) = 0x30;
    gaddr gauge = *W(a + 784);
    if (gauge != 0 && S8(gauge) != 0) {
        *B(o + 17) = (uint8_t)style1;
        *B(o + 16) = 3;
        style1 = S8(o + 16);
    }
    gauge = *W(b + 784);
    if (gauge != 0 && S8(gauge) != 0) {
        *B(o + 37) = *B(o + 36);
        *B(o + 36) = 3;
    }
    load_sheet(c, *B(0x08A26D36u + (uint32_t)style1), 0, 0xF);
    load_sheet(c, *B(0x08A26D3Au + (uint32_t)S8(o + 16)), 1, 0x10);
    load_sheet(c, *B(0x08A26D36u + (uint32_t)S8(o + 36)), 0, 0x11);
    load_sheet(c, *B(0x08A26D3Au + (uint32_t)S8(o + 36)), 1, 0x12);
    ARG(0) = o; f_0888F0EC(c);
    ARG(0) = o; f_0888FF38(c);
    ARG(0) = o; f_0888D8BC(c);

    gaddr p1 = *W(o + 12), p2 = *W(o + 32);
    uint32_t drop = (uint32_t)S16(o + 4);
    uint32_t top = 0x28 - drop, mark_y = 0x10 - drop, name_y = 0x1D - drop;
    uint32_t low = drop + 0xE0, mid = drop + 0xD0, bar_y = drop + 0x1D;
    int32_t game_mode = S8(GAME + 114);
    int32_t rounds = S8(BATTLE + 8);

    /* The frame and the two names. */
    place(PIECE(o, 0), 1, 4, 0xC0, top);
    *H(PIECE(o, 0) + 60) = 0xBE;
    place(PIECE(o, 1), 1, 4, 0xBA, name_y);
    place(PIECE(o, 2), 1, 4, 0xC6, name_y);
    if (S8(GAME + 47) == 3) {
        *H(PIECE(o, 1) + 6) = 0xC0;
        *H(PIECE(o, 1) + 60) = 0xCA;
        *H(PIECE(o, 2) + 60) = 0x8000;
    }
    /* The timer's box, the first side's life bar and what lies under it. */
    box(PIECE(o, 3), 4, 0xBE, mid, 4, 6);
    box(PIECE(o, 9), 4, 0x20, low, 0x90, 8);
    tint(PIECE(o, 9), *H(0x08A26CA8u + 2 * (uint32_t)S8(o + 16)));
    box(PIECE(o, 6), 4, 0xB0, low, 0, 8);
    box(PIECE(o, 7), 4, 0xB0, low, 0, 8);
    place(PIECE(o, 8), 1, 4, 0xC0, top);
    *B(PIECE(o, 8) + 2) = 0x10;
    *H(PIECE(o, 8) + 60) = 0x179;
    *B(PIECE(o, 8) + 54) = 0x10;
    place(PIECE(o, 10), 1, 4, 0xC0, top);
    *B(PIECE(o, 10) + 54) = 0x10;
    place(PIECE(o, 11), 1, 4, 0xC0, top);

    /* The first side's win marks. */
    if (game_mode != 2) {
        gaddr m = PIECE(o, 12);
        place(m, 1, 4, 0xA8, mark_y);
        int32_t how = S8(p1 + 378);
        win_mark(m, how);
        if (how != 0 && S8(p2 + 309) != 0 && *H(m + 60) == 0xCC) *H(m + 60) = 0xF3;
        m = PIECE(o, 13);
        place(m, 1, 4, 0x98, mark_y);
        if (rounds >= 2 && S8(p2 + 309) == 0) win_mark(m, S8(p1 + 379));
        m = PIECE(o, 14);
        place(m, 1, 4, 0x88, mark_y);
        if (rounds >= 3 && S8(p2 + 309) == 0) win_mark(m, S8(p1 + 380));
    }
    box(PIECE(o, 15), 5, 0xC0, bar_y, 0, 6);

    /* The first side's gauge. */
    if (S8(p1 + 313) == 0) {
        if (S8(p1 + 309) == 0 && S8(p1 + 308) == 0) {
            gaddr d = PIECE(o, 4);
            place(d, 0, 5, 0x52, mid);
            pal(d, 0x10);
            level_digit(c, d, p1, 0);
            d = PIECE(o, 5);
            place(d, 0, 5, 0x4C, mid);
            pal(d, 0x10);
            level_digit(c, d, p1, 1);
        }
        gaddr g = PIECE(o, 16);
        place(g, 0, 5, 0xC0, low);
        pal(g, 0x10);
        if (S8(p1 + 371) == 2) *H(g + 60) = 0x1D8;
        else {
            uint32_t n = ((uint32_t)S8(o + 16) << 1) + state_offset(p1);
            *H(g + 60) = *H(0x08A26CCCu + 2 * n);
        }
        g = PIECE(o, 17);
        place(g, 0, 5, 0xC0, low);
        *B(g + 2) = 0xF;
        *B(g + 54) = 0x10;
        *H(g + 60) = *H(0x08A26D0Cu + 4 * (uint32_t)S8(o + 16));
        if (S8(o + 16) >= 2) *H(g + 60) = (uint16_t)(*H(g + 60) + (uint32_t)S16(p1 + 366));
        place(PIECE(o, 18), 0, 5, 0x68, low);
        g = PIECE(o, 19);
        *B(g) = 0; *B(g + 56) = 5; *H(g + 6) = 0xC0;
        *B(g + 2) = 0xF;
        if (S8(o + 16) != 1) *B(g + 54) = 0x10;
        if (S8(o + 16) != 0) *H(g + 6) = (uint16_t)((uint32_t)S16(g + 6) - 0xB0);
        *H(g + 10) = (uint16_t)low;
        int32_t style = S8(o + 16);
        if (style == 1) {
            box(PIECE(o, 20), 5, 0xC0, bar_y, 0, 3);
            box(PIECE(o, 21), 5, 0xC0, bar_y, 0, 5);
            box(PIECE(o, 22), 5, 0xC0, bar_y, 0, 7);
        } else if (style == 2) {
            static const uint16_t xs[3] = { 6, 0x10, 0x20 };
            for (int i = 0; i < 3; i++) {
                place(PIECE(o, 20 + i), 0, 5, xs[i], low);
                pal(PIECE(o, 20 + i), 0xF);
            }
            g = PIECE(o, 23);
            place(g, 0, 5, 0xB1, drop + 0xE6);
            pal(g, 0xF);
            *H(g + 60) = 0x324;
        } else if (style == 3) {
            g = PIECE(o, 20);
            place(g, 0, 5, 0xB1, drop + 0xE6);
            pal(g, 0xF);
            *H(g + 60) = 0x34B;
        }
    }
    /* The first side's portrait, or its mark. */
    if (S16(BATTLE + 56) == 0 && S8(p1 + 313) == 0 && (*W(p1 + 792) & 0x00820010u) == 0) {
        gaddr g = PIECE(o, 24);
        place(g, 1, 4, 0xC0, top);
        pal(g, 0x10);
        *H(g + 60) = (uint16_t)((uint32_t)S8(p1 + 556) + 0x110);
        g = PIECE(o, 26);
        place(g, 1, 4, 0xC0, top);
        pal(g, 0xF);
        *H(g + 60) = (uint16_t)((uint32_t)S8(p1 + 556) + 0x59);
        g = PIECE(o, 27);
        place(g, 1, 4, 0xAA - (uint32_t)S8(p1 + 556), top);
        *H(g + 60) = 0xBB;
        place(PIECE(o, 28), 1, 4, 0xC0, top);
    } else {
        gaddr g = PIECE(o, 25);
        place(g, 1, 4, 0xC0, top);
        pal(g, 0x10);
        *H(g + 60) = 0x16C;
    }

    /* The second side's life bar and what lies under it. */
    box(PIECE(o, 33), 4, 0xD0, low, 0x90, 8);
    tint(PIECE(o, 33), *H(0x08A26CA8u + 2 * (uint32_t)S8(o + 36)));
    box(PIECE(o, 31), 4, 0xD0, low, 0, 8);
    box(PIECE(o, 32), 4, 0xD0, low, 0, 8);
    place(PIECE(o, 34), 1, 4, 0xC0, top);
    pal(PIECE(o, 34), 0x12);
    *H(PIECE(o, 34) + 60) = 0x17A;
    place(PIECE(o, 35), 1, 4, 0xC0, top);
    *B(PIECE(o, 35) + 54) = 0x10;
    place(PIECE(o, 36), 1, 4, 0xC0, top);

    /* The second side's win marks. */
    if (game_mode != 2) {
        gaddr m = PIECE(o, 37);
        place(m, 1, 4, 0xD8, mark_y);
        int32_t how = S8(p2 + 378);
        win_mark(m, how);
        if (how != 0 && S8(p1 + 309) != 0 && *H(m + 60) == 0xCC) *H(m + 60) = 0xF3;
        m = PIECE(o, 38);
        place(m, 1, 4, 0xE8, mark_y);
        if (rounds >= 2 && S8(p1 + 309) == 0) win_mark(m, S8(p2 + 379));
        m = PIECE(o, 39);
        place(m, 1, 4, 0xF8, mark_y);
        if (rounds >= 3 && S8(p1 + 309) == 0) win_mark(m, S8(p2 + 380));
    }

    /* The second side's gauge. */
    if (S8(p2 + 313) == 0) {
        if (S8(p2 + 309) == 0 && S8(p2 + 308) == 0) {
            gaddr d = PIECE(o, 29);
            place(d, 0, 5, 0x17A, mid);
            pal(d, 0x12);
            level_digit(c, d, p2, 0);
            d = PIECE(o, 30);
            place(d, 0, 5, 0x174, mid);
            pal(d, 0x12);
            level_digit(c, d, p2, 1);
        }
        box(PIECE(o, 40), 5, 0xC0, bar_y, 0, 6);
        gaddr g = PIECE(o, 41);
        place(g, 0, 5, 0xC0, low);
        pal(g, 0x12);
        if (S8(p2 + 371) == 2) *H(g + 60) = 0x1DF;
        else {
            uint32_t n = ((uint32_t)S8(o + 36) << 1) + 1 + state_offset(p2);
            *H(g + 60) = *H(0x08A26CCCu + 2 * n);
        }
        g = PIECE(o, 42);
        place(g, 0, 5, 0xC0, low);
        *B(g + 2) = 0x11;
        *B(g + 54) = 0x10;
        *H(g + 60) = *H(0x08A26D0Cu + 4 * (uint32_t)S8(o + 36) + 2);
        if (S8(o + 36) >= 2) *H(g + 60) = (uint16_t)(*H(g + 60) + (uint32_t)S16(p2 + 366));
        place(PIECE(o, 43), 0, 5, 0x118, low);
        g = PIECE(o, 44);
        *B(g) = 0; *B(g + 56) = 5; *H(g + 6) = 0xC0;
        *B(g + 2) = 0x11;
        if (S8(o + 36) != 1) *B(g + 54) = 0x10;
        if (S8(o + 36) != 0) *H(g + 6) = (uint16_t)((uint32_t)S16(g + 6) + 0xB0);
        *H(g + 10) = (uint16_t)low;
        int32_t style = S8(o + 36);
        if (style == 1) {
            box(PIECE(o, 45), 5, 0xCD, bar_y, 0, 3);
            box(PIECE(o, 46), 5, 0xFD, bar_y, 0, 5);
            box(PIECE(o, 47), 5, 0x12D, bar_y, 0, 7);
        } else if (style == 2) {
            static const uint16_t xs[3] = { 0x166, 0x170, 0x180 };
            for (int i = 0; i < 3; i++) {
                place(PIECE(o, 45 + i), 0, 5, xs[i], low);
                pal(PIECE(o, 45 + i), 0x11);
            }
            g = PIECE(o, 48);
            place(g, 0, 5, 0xD0, drop + 0xE6);
            pal(g, 0x11);
            *H(g + 60) = 0x324;
        } else if (style == 3) {
            g = PIECE(o, 45);
            place(g, 0, 5, 0xD0, drop + 0xE6);
            pal(g, 0x11);
            *H(g + 60) = 0x34B;
        }
    }
    /* The second side's portrait, or its mark. */
    if (S16(BATTLE + 56) == 0 && S8(p2 + 313) == 0 && (*W(p2 + 792) & 0x00820010u) == 0) {
        gaddr g = PIECE(o, 49);
        place(g, 1, 4, 0xC0, top);
        pal(g, 0x12);
        *H(g + 60) = (uint16_t)((uint32_t)S8(p2 + 556) + 0xB2);
        g = PIECE(o, 51);
        place(g, 1, 4, 0xC0, top);
        pal(g, 0x11);
        *H(g + 60) = (uint16_t)S8(p2 + 556);
        g = PIECE(o, 52);
        place(g, 1, 4, (uint32_t)S8(p2 + 556) + 0xD6, top);
        *H(g + 60) = 0x5D;
        place(PIECE(o, 53), 1, 4, 0xC0, top);
    } else {
        gaddr g = PIECE(o, 50);
        place(g, 1, 4, 0xC0, top);
        pal(g, 0x12);
        *H(g + 60) = 0x10E;
    }

    /* The win marks not yet earned are hidden where the fight is for a set number of wins. */
    game_mode = S8(GAME + 114);
    int hide = game_mode == 6 || (game_mode == 0x10 && S8(BATTLE + 159) == 2);
    if (!hide) hide = S8(GAME + 137) != 0 && S8(0x09517A78u + 904) == 2;
    if (hide) {
        if (S8(0x09517A50u) < 1) *H(PIECE(o, 13) + 60) = 0x8000;
        if (S8(0x09517A50u) < 2) *H(PIECE(o, 14) + 60) = 0x8000;
        if (S8(0x09517A28u) < 1) *H(PIECE(o, 38) + 60) = 0x8000;
        if (S8(0x09517A28u) < 2) *H(PIECE(o, 39) + 60) = 0x8000;
    }
}

/* ---- the run's line ---- */

void f_0880A6CC(Cpu *c); void f_0883296C(Cpu *c);

/* 0x0880A6CC: (text, a, x, y, e). */
static void text_at(Cpu *c, uint32_t text, uint32_t a, uint32_t x, uint32_t y, uint32_t e) {
    ARG(0) = text; ARG(1) = a; ARG(2) = x; ARG(3) = y; ARG(4) = e;
    f_0880A6CC(c);
}

/* (g, y, fighter, x, tx): nothing unless the fighter's +412 is set. With g's +137 clear the label
   0x089FE2C4 at tx and the run's time (PAIR + 12..14, written out at 0x08A0F82C) at x / 0xB8.
   From mode 4 on (y + 79), a row of marks is built at 0x08A0F837 and drawn at 0xE0 / 0x20 for the
   first side and 0x50 / 0x20 for the second: one for each fight of the run (PAIR + 4), 0x23 for
   those done (y + 108) and 0x22 for the rest, filled from the right for the first side and padded
   to five with spaces on the left for the second. But with g's +137 set and six or more at
   0x09517A78 + 910, a number is drawn instead (at 0x108, or 0x44 for the second side): how many
   are left, or in mode 0xE (+946) how many are done, as three digits (the hundreds and, without
   hundreds, the tens from the table 0x08A0F708, the others from 0x08A0F6F8), and the drawn text's
   +3 = 7 and +12 = 1. */
SFA_FUNC(0883323C, run_line) {
    const gaddr marks = 0x08A0F837u;
    gaddr g = ARG(0), y = ARG(1), f = ARG(2);
    int32_t x = (int16_t)ARG(3), tx = (int16_t)ARG(4);
    int32_t shown = S8(f + 412);
    if (shown == 0) goto out;
    if (S8(g + 137) == 0) {
        text_at(c, 0x089FE2C4u, 1, (uint32_t)tx, 0, 4);
        const gaddr time = 0x08A0F82Cu;
        ARG(1) = (uint32_t)(int32_t)S8(PAIR + 12);
        ARG(2) = (uint32_t)(int32_t)S8(PAIR + 13);
        ARG(3) = (uint32_t)(int32_t)S8(PAIR + 14);
        ARG(0) = time; f_0883296C(c);
        text_at(c, time, 1, (uint32_t)x, 0xB8, 3);
    }
    if (S8(y + 79) < 4) goto out;
    {
        int32_t paused = S8(g + 137);
        int32_t side = S8(f + 337);
        if (paused != 0 && !(S8(0x09517A78u + 910) < 6)) {
            const gaddr blank_zero = 0x08A0F708u, digits = 0x08A0F6F8u;
            int32_t done = S8(y + 108);
            int32_t n;
            gaddr text, at;
            if (S16(0x09517A78u + 946) == 0xE) { text = 0x08A0F846u; at = text; n = (int8_t)done; }
            else { text = 0x08A0F83Eu; at = text + 4; n = (int16_t)(*W(PAIR + 4) - (uint32_t)done); }
            int32_t hundreds = n / 100;
            *B(at) = (uint8_t)S8(blank_zero + (uint32_t)hundreds);
            n = (int16_t)(n % 100);
            *B(at + 1) = (uint8_t)S8((hundreds != 0 ? digits : blank_zero) + (uint32_t)(n / 10));
            *B(at + 2) = (uint8_t)S8(digits + (uint32_t)(n % 10));
            text_at(c, text, 1, side != 0 ? 0x44 : 0x108, 0, 1);
            *B(RESULT + 3) = 7;
            *B(RESULT + 12) = 1;
            goto out;
        }
        uint32_t total = *W(PAIR + 4);
        uint32_t col;
        if (side == 0) {
            *B(marks + total) = 0;
            int32_t at = (int16_t)(*W(PAIR + 4) - 1);
            int32_t stop = (int16_t)(at - S8(y + 108));
            while (stop < at) {
                *B(marks + (uint32_t)at) = 0x23;
                at = (int16_t)(at - 1);
            }
            while (!(at < 0)) {
                *B(marks + (uint32_t)at) = 0x22;
                at = (int16_t)(at - 1);
            }
            col = 0xE0;
        } else {
            gaddr p = marks;
            int32_t pad = (int16_t)(5 - total);
            for (int32_t i = 0; i < pad; i = (int16_t)(i + 1)) *B(p++) = 0x20;
            for (int32_t i = 0; i < S8(y + 108); i = (int16_t)(i + 1)) *B(p++) = 0x23;
            int32_t left = (int16_t)(*W(PAIR + 4) - (uint32_t)(int32_t)S8(y + 108));
            int32_t i = 0;
            for (; i < left; i = (int16_t)(i + 1)) *B(p++) = 0x22;
            *B(p) = 0;
            col = 0x50;
        }
        text_at(c, marks, 2, col, 0x20, 3);
    }
out:
    return;
}


void f_08809FC8(Cpu *c);
void f_0880A6CC(Cpu *c);
void f_0880A7B0(Cpu *c);
void f_0880B6CC(Cpu *c);
void f_08817834(Cpu *c);
void f_08821B6C(Cpu *c);
void f_08821F9C(Cpu *c);
void f_08822EAC(Cpu *c);
void f_08823338(Cpu *c);
void f_08837690(Cpu *c);
void f_0887C4CC(Cpu *c);
void f_08887AFC(Cpu *c);

/* (a): the pad (as 08832DDC) to 0x09524A38; by the step +6: 0 0x08809FC8, on, 0x08821F9C, the
 * eight 0x08823338 rows, two 0x08822EAC (0x9A, 7) pieces (+10 0 and 1) and the 0x09524A28 menu
 * (0xFF, 0, 2, 0); 1 with a direction 0x08821B6C on the menu, else a confirm (0x39) to its row +
 * 2 or a cancel (0x2F) to 4; 2 0x08817834 (1, 0), 0x08821F9C and 3; 4 0x08821F9C and the page
 * cleared; always the two 0x0880A6CC lines (0x089FE2BC, 0x089FE2D4), 0x0880A7B0 (0, 0x98, 0xCA),
 * 0x08837690, 0x08887AFC and 0x0880B6CC. */
SFA_FUNC(088338C8, yes_no_menu_steps) {
    frame_alloc(c, 0x30);
    frame_keep_s(c, 32, 0);
    gaddr s0 = set_s(c, 0, ARG(0));
    ARG(0) = (uint32_t)S8(s0 + 53);
    ARG(3) = ARG(0) & 1;
    ARG(1) = 0x09520000u;
    ARG(2) = ARG(3) != 0 ? 0x08E75BA0u : 0x08E75BCCu;
    frame_keep_ra(c, 36);
    ARG(0) = 0x09524A38u;
    {
        uint32_t w[11];
        for (int i = 0; i < 11; i++) w[i] = *W(ARG(2) + 4 * i);
        for (int i = 0; i < 11; i++) *W(ARG(0) + 4 * i) = w[i];
        ARG(1) = w[9];
        ARG(3) = w[7];
        set_reg(c, R_T0, w[8]);
        set_reg(c, R_T1, w[2]);
    }
    ARG(2) = *H(s0 + 6);
    ARG(1) = ARG(2) < 5u;
    if (ARG(1) == 0) { ARG(0) = 0x08A00000u; goto tail; }
    switch (ARG(2)) {
    case 0:
        set_reg(c, R_AT, 4);
        call(c, f_08809FC8, 0x08833990u);
        ARG(0) = *H(s0 + 6) + 1;
        *H(s0 + 6) = (uint16_t)ARG(0); call(c, f_08821F9C, 0x088339A0u);
        {
            static const uint8_t rows[8][2] = { { 6, 0x10 }, { 6, 0x11 }, { 6, 0x12 }, { 6, 0x13 },
                                                { 6, 0x14 }, { 6, 0x19 }, { 0x18, 1 }, { 0x10, 6 } };
            for (int i = 0; i < 8; i++) {
                ARG(0) = rows[i][0];
                ARG(1) = rows[i][1]; call(c, f_08823338, 0x088339ACu + 12 * i);
            }
        }
        ARG(0) = 0x9A;
        ARG(1) = 7; call(c, f_08822EAC, 0x08833A0Cu);
        *B(RESULT + 10) = 0;
        ARG(0) = 0x9A;
        ARG(1) = 7; call(c, f_08822EAC, 0x08833A1Cu);
        ARG(0) = 1;
        *B(RESULT + 10) = 1;
        ARG(0) = 0xFF;
        ARG(1) = 0x09520000u;
        ARG(2) = 0x09524A28u;
        *B(ARG(2)) = 0xFF;
        *B(ARG(2) + 3) = 0;
        ARG(0) = 2;
        *B(ARG(2) + 1) = 0;
        *B(ARG(2) + 2) = 2;
        break;
    case 1:
        set_reg(c, R_AT, 2);
        ARG(1) = *W(ARG(0) + 4) & 0xF;
        {
            int none = ARG(1) == 0;
            ARG(1) = ARG(0);
            if (!none) {
                ARG(0) = 0x09524A28u; call(c, f_08821B6C, 0x08833A64u);
                ARG(0) = 0x08A00000u;
                goto tail;
            }
        }
        ARG(0) = *W(ARG(0) + 12);
        ARG(1) = ARG(0) & 0x80;
        ARG(0) &= 0x100;
        if (ARG(1) != 0) {
            ARG(0) = 0;
            ARG(1) = 0x39;
            ARG(2) = 0xC0; call(c, f_0887C4CC, 0x08833A8Cu);
            ARG(0) = *B(0x09524A29u) + 2;
            *H(s0 + 6) = (uint16_t)ARG(0);
            break;
        }
        {
            int none = ARG(0) == 0;
            ARG(0) = 0x08A00000u;
            if (none) goto tail;
        }
        ARG(0) = 0;
        ARG(1) = 0x2F;
        ARG(2) = 0xC0; call(c, f_0887C4CC, 0x08833ABCu);
        ARG(0) = 4;
        *H(s0 + 6) = 4;
        break;
    case 2:
        set_reg(c, R_AT, 3);
        ARG(0) = 1;
        ARG(1) = 0; call(c, f_08817834, 0x08833AD4u);
        call(c, f_08821F9C, 0x08833ADCu);
        ARG(0) = 3;
        *H(s0 + 6) = 3;
        break;
    case 3:
        set_reg(c, R_AT, 4);
        break;
    default:
        set_reg(c, R_AT, 4);
        call(c, f_08821F9C, 0x08833AF4u);
        *H(s0 + 4) = 0;
        *H(s0 + 6) = 0;
        break;
    }
    ARG(0) = 0x08A00000u;
tail:
    ARG(1) = 2;
    ARG(2) = 0x88;
    ARG(3) = 5;
    set_reg(c, R_T0, 0xB);
    ARG(0) = 0x089FE2BCu; call(c, f_0880A6CC, 0x08833B18u);
    ARG(0) = 0x089FE2D4u;
    ARG(1) = 1;
    ARG(2) = 0x68;
    ARG(3) = 0xCA;
    set_reg(c, R_T0, 0xB); call(c, f_0880A6CC, 0x08833B34u);
    ARG(0) = 0;
    ARG(1) = 0x98;
    ARG(2) = 0xCA; call(c, f_0880A7B0, 0x08833B44u);
    call(c, f_08837690, 0x08833B4Cu);
    call(c, f_08887AFC, 0x08833B54u);
    call(c, f_0880B6CC, 0x08833B5Cu);
    frame_take_s(c, 32, 0);
    frame_take_ra(c, 36);
    frame_free(c, 0x30);
}



void f_0880A6CC(Cpu *c);
void f_0880A7B0(Cpu *c);
void f_0880B6CC(Cpu *c);
void f_088331E4(Cpu *c);
void f_08837690(Cpu *c);
void f_0887C4CC(Cpu *c);
void f_08887AFC(Cpu *c);

/* A load prompt's answer in its parent's 0x30 frame (s0 the scene, s1 the input object):
 * 0x088331E4 takes it (sound 0x39, +6 the 0x09524A29 choice + 2), a 0x100 press backs out
 * (sound 0x2F, +6 4); then the prompt's texts (0x0880A6CC, 0x0880A7B0) and 0x08837690,
 * 0x08887AFC, 0x0880B6CC. */
SFA_FUNC(088337D8, load_prompt_answer) {
    uint32_t s = c->r[16], in = c->r[17];
    ARG(0) = in; ARG(1) = 0;
    call(c, f_088331E4, 0x088337E4u);
    ARG(0) = 0;
    if (RESULT != 0) {
        ARG(1) = 0x39; ARG(2) = 0xC0;
        call(c, f_0887C4CC, 0x088337F8u);
        ARG(0) = (uint32_t)*B(0x09524A28u + 1) + 2;
        *H(s + 6) = (uint16_t)ARG(0);
    } else {
        ARG(0) = *W(in + 12) & 0x100;
        int back = ARG(0) != 0;
        ARG(0) = 0x08A00000u;
        if (back) {
            ARG(0) = 0; ARG(1) = 0x2F; ARG(2) = 0xC0;
            call(c, f_0887C4CC, 0x08833830u);
            *H(s + 6) = 4;
        }
    }
    ARG(0) = 0x089FE2BCu; ARG(1) = 2; ARG(2) = 0x88; ARG(3) = 5; ARG(4) = 0xB;
    call(c, f_0880A6CC, 0x08833758u);
    ARG(0) = 0x089FE2D4u; ARG(1) = 1; ARG(2) = 0x68; ARG(3) = 0xCA; ARG(4) = 0xB;
    call(c, f_0880A6CC, 0x08833774u);
    ARG(0) = 0; ARG(1) = 0x98; ARG(2) = 0xCA;
    call(c, f_0880A7B0, 0x08833784u);
    call(c, f_08837690, 0x0883378Cu);
    call(c, f_08887AFC, 0x08833794u);
    call(c, f_0880B6CC, 0x0883379Cu);
    uint32_t sp = c->r[29];
    c->r[16] = *W(sp + 32);
    c->r[17] = *W(sp + 36);
    c->r[31] = *W(sp + 40);
    c->r[29] += 0x30;
}


void f_08805614(Cpu *c);
void f_08809FC8(Cpu *c);
void f_0880A6CC(Cpu *c);
void f_0880A7B0(Cpu *c);
void f_0880B6CC(Cpu *c);
void f_0881515C(Cpu *c);
void f_0881781C(Cpu *c);
void f_08817834(Cpu *c);
void f_08821B6C(Cpu *c);
void f_08821F9C(Cpu *c);
void f_08822EAC(Cpu *c);
void f_08823338(Cpu *c);
void f_088331E4(Cpu *c);
void f_08837690(Cpu *c);
void f_0887C4CC(Cpu *c);
void f_08887AFC(Cpu *c);

/* (t): entering NETWORK (t +6 the state, +53 bit 0 which pad): the pad's 44-byte state copied to
 * 0x09524A38, then 0 sets the question up (0x08809FC8, 0x08821F9C, the 0x08823338 cues, two
 * 0x08822EAC boxes, the answer block 0x09524A28, 0x0881781C) and on to 1; 1 asks "Save SYSTEM
 * DATA now?" (a held direction 0x08821B6C, the answer 0x088331E4: state 2 + the answer, cancel
 * 4); 2 saves (0x08817834) and moves to 3; 3 enters (0x0881515C, +146 / +136 1, 0x08805614 with
 * 0x088D8128); 4 goes back (+4 6). States 0 / 1 draw the question's texts and boxes
 * (0x08837690, 0x08887AFC, 0x0880B6CC). sysdata.c answers No by itself. A 0x30 frame keeping
 * s0 / s1 and ra. */
SFA_FUNC_WRAPPED(088335B8, network_entry, sysdata_network_entry) {
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    uint32_t t0 = get_reg(c, R_T0);
    gaddr sp = frame_alloc(c, 0x30);
    t0 = get_reg(c, R_T0);
    *W(sp + 32) = s0;
    uint32_t t = ARG(0);
    s0 = set_s(c, 0, t);
    ARG(0) = (uint32_t)S8(t + 53);
    ARG(2) = ARG(0) & 1;
    ARG(0) = 0x09520000u;
    ARG(1) = 0x08E75BA0u;
    *W(sp + 36) = s1;
    *W(sp + 40) = return_address(c);
    s1 = set_s(c, 1, 0x09524A38u);
    if (ARG(2) == 0) ARG(1) += 0x2C;
    /* the pad's state, as the original copies it */
    ARG(2) = *W(ARG(1));
    ARG(3) = *W(ARG(1) + 4);
    t0 = set_reg(c, R_T0, *W(ARG(1) + 8));
    *W(0x09524A38u) = ARG(2);
    ARG(0) = *W(ARG(1) + 12);
    *W(s1 + 4) = ARG(3);
    ARG(2) = *W(ARG(1) + 16);
    *W(s1 + 8) = t0;
    ARG(3) = *W(ARG(1) + 20);
    *W(s1 + 12) = ARG(0);
    ARG(0) = *W(ARG(1) + 24);
    *W(s1 + 16) = ARG(2);
    ARG(2) = *W(ARG(1) + 28);
    *W(s1 + 20) = ARG(3);
    ARG(3) = *W(ARG(1) + 32);
    *W(s1 + 24) = ARG(0);
    ARG(0) = *W(ARG(1) + 36);
    *W(s1 + 28) = ARG(2);
    ARG(1) = *W(ARG(1) + 40);
    *W(s1 + 32) = ARG(3);
    *W(s1 + 36) = ARG(0);
    *W(s1 + 40) = ARG(1);
    ARG(1) = *H(t + 6);
    ARG(0) = ARG(1) < 5;
    {
        int known = ARG(0) != 0;
        ARG(0) = 0x08A00000u;
        if (!known) goto draw;
    }
    set_reg(c, R_AT, ARG(1) >= 1 && ARG(1) <= 3 ? ARG(1) + 1 : 4);   /* the original's compare chain */
    switch (ARG(1)) {
    case 0:
        call(c, f_08809FC8, 0x08833684u);
        t0 = get_reg(c, R_T0);
        ARG(0) = (uint32_t)*H(t + 6) + 1;
        *H(t + 6) = (uint16_t)ARG(0);
        call(c, f_08821F9C, 0x08833694u);
        t0 = get_reg(c, R_T0);
        {
            static const struct { uint8_t a, b; uint32_t ra; } CUES[6] = {
                { 6, 0x10, 0x088336A0u }, { 6, 0x11, 0x088336ACu }, { 6, 0x12, 0x088336B8u },
                { 6, 0x13, 0x088336C4u }, { 6, 0x14, 0x088336D0u }, { 6, 0x19, 0x088336DCu },
            };
            for (int i = 0; i < 6; i++) {
                ARG(0) = CUES[i].a; ARG(1) = CUES[i].b;
                call(c, f_08823338, CUES[i].ra);
                t0 = get_reg(c, R_T0);
            }
        }
        s0 = set_s(c, 0, 1);
        ARG(0) = 0x18; ARG(1) = 1; call(c, f_08823338, 0x088336F8u);
        t0 = get_reg(c, R_T0);
        ARG(0) = 0x10; ARG(1) = 6; f_08823338(c);
        t0 = get_reg(c, R_T0);
        ARG(0) = 0x9A; ARG(1) = 7; call(c, f_08822EAC, 0x08833704u);
        t0 = get_reg(c, R_T0);
        *B(RESULT + 10) = 0;
        ARG(0) = 0x9A; ARG(1) = 7; call(c, f_08822EAC, 0x08833714u);
        t0 = get_reg(c, R_T0);
        *B(RESULT + 10) = (uint8_t)s0;
        ARG(0) = 0xFF;
        ARG(1) = 0x09520000u;
        ARG(2) = 0x09524A28u;
        *B(0x09524A28u) = 0xFF;
        *B(ARG(2) + 3) = 0;
        ARG(0) = 2;
        *B(ARG(2) + 1) = 0;
        *B(ARG(2) + 2) = 2;
        call(c, f_0881781C, 0x0883373Cu);
        t0 = get_reg(c, R_T0);
        ARG(0) = 0x08A00000u;
        break;
    case 1:
        ARG(0) = *W(s1 + 4) & 0xF;
        {
            int held = ARG(0) != 0;
            ARG(0) = s1;
            if (held) {
                ARG(0) = 0x09524A28u; ARG(1) = s1;
                call(c, f_08821B6C, 0x088337D0u);
                t0 = get_reg(c, R_T0);
                ARG(0) = 0x08A00000u;
                break;
            }
        }
        ARG(1) = 0; call(c, f_088331E4, 0x088337E4u);
        t0 = get_reg(c, R_T0);
        {
            int answered = RESULT != 0;
            ARG(0) = 0;
            if (answered) {
                ARG(1) = 0x39; ARG(2) = 0xC0;
                call(c, f_0887C4CC, 0x088337F8u);
                t0 = get_reg(c, R_T0);
                ARG(0) = (uint32_t)*B(0x09524A29u) + 2;
                *H(t + 6) = (uint16_t)ARG(0);
                ARG(0) = 0x08A00000u;
                break;
            }
        }
        ARG(0) = *W(s1 + 12) & 0x100;
        {
            int cancel = ARG(0) != 0;
            ARG(0) = 0x08A00000u;
            if (!cancel) break;
        }
        ARG(0) = 0; ARG(1) = 0x2F; ARG(2) = 0xC0;
        call(c, f_0887C4CC, 0x08833830u);
        t0 = get_reg(c, R_T0);
        ARG(0) = 4;
        *H(t + 6) = 4;
        ARG(0) = 0x08A00000u;
        break;
    case 2:
        ARG(0) = 1; ARG(1) = 0; call(c, f_08817834, 0x08833848u);
        t0 = get_reg(c, R_T0);
        call(c, f_08821F9C, 0x08833850u);
        t0 = get_reg(c, R_T0);
        ARG(0) = 3;
        *H(t + 6) = 3;
        goto out;
    case 3:
        call(c, f_0881515C, 0x08833874u);
        t0 = get_reg(c, R_T0);
        ARG(0) = 1;
        *B(t + 146) = 1;
        *B(t + 136) = 1;
        ARG(0) = 0x088D8128u; call(c, f_08805614, 0x0883388Cu);
        t0 = get_reg(c, R_T0);
        goto out;
    default: /* 4 */
        call(c, f_08821F9C, 0x088338A8u);
        t0 = get_reg(c, R_T0);
        ARG(0) = 6;
        *H(t + 4) = 6;
        *H(t + 6) = 0;
        goto out;
    }
draw:
    ARG(0) = 0x089FE2BCu; ARG(1) = 2; ARG(2) = 0x88; ARG(3) = 5; t0 = set_reg(c, R_T0, 0xB);
    call(c, f_0880A6CC, 0x08833758u);
    t0 = get_reg(c, R_T0);
    ARG(0) = 0x089FE2D4u; ARG(1) = 1; ARG(2) = 0x68; ARG(3) = 0xCA; t0 = set_reg(c, R_T0, 0xB);
    call(c, f_0880A6CC, 0x08833774u);
    t0 = get_reg(c, R_T0);
    ARG(0) = 0; ARG(1) = 0x98; ARG(2) = 0xCA;
    call(c, f_0880A7B0, 0x08833784u);
    t0 = get_reg(c, R_T0);
    call(c, f_08837690, 0x0883378Cu);
    t0 = get_reg(c, R_T0);
    call(c, f_08887AFC, 0x08833794u);
    t0 = get_reg(c, R_T0);
    call(c, f_0880B6CC, 0x0883379Cu);
    t0 = get_reg(c, R_T0);
out:
    s0 = set_s(c, 0, *W(sp + 32));
    s1 = set_s(c, 1, *W(sp + 36));
    set_return_address(c, *W(sp + 40));
    frame_free(c, 0x30);
    t0 = get_reg(c, R_T0);
}
