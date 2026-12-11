/* The fight HUD's health bars: who each side shows (by the line-up), the bars' lengths with the red
 * "damage" part catching up every fourth frame, their markers, and their colours (dimmed while halted
 * or paused).
 * Written by reading the translations; checked with the snapshot test and the parity scenarios.
 */
#include "../decomp.h"
#include "frames.h"
#include "../guest_mem.h"
#include "../select/slot_tables.h"

#define GAME      0x08E75910u
#define BATTLE    0x092E1228u
#define MARKS     0x08A26D40u   /* a side's marker by the fighter's +337 */
#define POS_X     0x08A26D76u   /* x nudge by the fighter's +338 */
#define POS_Y     0x08A26D4Cu
#define COLOURS   0x08A26CA8u   /* a bar's colour (BGR555) by HUD +16 / +36 */
#define LOW       0x39E         /* the colour at under 43 health */
#define FULL      0x90          /* a bar's longest */

/* HUD fields: +20 / +40 the two sides' health shown, +22 / +42 their red part, +24 / +44 the red part's
   step counters, +12 / +32 the fighters shown; bars at +0x1B4 (side 1), +0x1F4 (its red part), +0x7F4
   (side 2), +0x834 (its red part), shades of the frames at +0x274 / +0x874. */

int twox_on(void);   /* extensions/twox.c: a 2X DRAMATIC BATTLE fight */
int twox_bars_separated(void);   /* extensions/twox.c: EX. MODES > HEALTH BARS, MULTI or MULTI NARROW */
int twovar_on(void);             /* extensions/twovar.c: a 2XVARIABLE BATTLE fight (an enemy tag pair) */
gaddr twovar_enemy_lead(void);   /*   and its enemy on the stage (fighter 2 or 3) */

static int32_t set16(gaddr a, int32_t v) { *H(a) = (uint16_t)v; return S16(a); }

/* A fighter's partner (+92) or, without one, the given stand-in. */
static gaddr partner(gaddr f, gaddr none) { gaddr p = *W(f + 92); return p ? p : none; }

/* A bar's length (+14) from a value; 0 shown as 1 while the value is above 0 (it can't be here). */
static int32_t bar_len(gaddr bar, gaddr value_at, int32_t v) {
    int32_t n = set16(bar + 14, v);
    if (n == 0 && S16(value_at) > 0) n = set16(bar + 14, 1);
    return n;
}

static void quads(gaddr s, uint8_t b, uint8_t g, uint8_t r) {
    *B(s + 36) = b; *B(s + 42) = g; *B(s + 48) = r;
    for (int i = 1; i < 4; i++) { *B(s + 36 + i) = b; *B(s + 42 + i) = g; *B(s + 48 + i) = r; }
}

/* A bar's colour: corners 36 / 42 / 48 and 39 / 45 / 51 take c (left) or the fixed shade, and
   37 - 38 / 43 - 44 / 49 - 50 the other; `sh` 0 dimmed (>> 8 / >> 3 / << 2, shade 0x78 / 0x70 / 0),
   1 bright (>> 7 / >> 2 / << 3, shade 0xF0 / 0xE0 / 0). Side 2 is mirrored. */
static void bar_colour(gaddr bar, uint32_t c, int bright, int mirrored) {
    uint8_t r = (uint8_t)(bright ? (c & 0x7C00) >> 7 : (c & 0x7C00) >> 8);
    uint8_t g = (uint8_t)(bright ? (c & 0x3E0) >> 2 : (c & 0x3E0) >> 3);
    uint8_t b = (uint8_t)(bright ? (c & 0x1F) << 3 : (c & 0x1F) << 2);
    uint8_t fb = bright ? 0xF0 : 0x78, fg = bright ? 0xE0 : 0x70;
    uint8_t ob = mirrored ? fb : b, og = mirrored ? fg : g, orr = mirrored ? 0 : r;   /* outer corners */
    uint8_t ib = mirrored ? b : fb, ig = mirrored ? g : fg, ir = mirrored ? r : 0;    /* inner */
    *B(bar + 36) = ob; *B(bar + 39) = ob; *B(bar + 37) = ib; *B(bar + 38) = ib;
    *B(bar + 42) = og; *B(bar + 45) = og; *B(bar + 43) = ig; *B(bar + 44) = ig;
    *B(bar + 48) = orr; *B(bar + 51) = orr; *B(bar + 49) = ir; *B(bar + 50) = ir;
}

static uint32_t colour_of(gaddr f, gaddr hud_index) {
    if (S16(f + 112) < 43) return LOW;
    return *H(COLOURS + (uint32_t)(int32_t)S8(hud_index) * 2);
}

/* (hud): each side's fighter and health shown, the red parts catching up, the bars' lengths and
   colours. */
SFA_FUNC(0888F0EC, hud_health_bars) {
    gaddr o = ARG(0);
    int32_t step1 = S16(o + 24), step2 = S16(o + 44);
    int32_t order = S16(BATTLE + 56);
    gaddr f1, f2;   /* side 1 / side 2's fighter (an unknown order leaves the original's raw values) */

    if (order == 0) {
        f1 = fighter_at(0); f2 = fighter_at(1);
        *H(o + 20) = *H(f1 + 112);
        *H(o + 40) = *H(f2 + 112);
        *B(o + 694) = 0; *B(o + 2294) = 0x40;
    } else {
        if (order == 1) {
            f1 = fighter_at(0); f2 = partner(fighter_at(0), fighter_at(2));
            *B(o + 694) = 0;
            *H(o + 42) = *H(f2 + 112);
            *B(o + 2294) = (uint8_t)*W(MARKS + (uint32_t)(int32_t)S8(f2 + 337) * 4 - 4);
        } else if (order == 2) {
            f2 = fighter_at(1); f1 = partner(fighter_at(1), fighter_at(2));
            *H(o + 22) = *H(f1 + 112);
            *B(o + 2294) = 0;
            *B(o + 694) = (uint8_t)*W(MARKS + (uint32_t)(int32_t)S8(f1 + 337) * 4 - 4);
        } else if (order == 3 && twox_on()) {
            /* 2X DRAMATIC BATTLE (extensions/twox.c): each side shows its first fighter, fighter 0 and
               fighter 2, on the side the game puts it, with its red part catching up as in a usual fight;
               the partners' bars go under them (twox_hud_partners, object/hud.c) */
            gaddr lead = *W(BATTLE + 136), players = fighter_at(0), enemy = fighter_at(2);
            uint8_t mark = (uint8_t)*W(MARKS + (uint32_t)(int32_t)S8(players + 337) * 4);
            int enemy_first = S8(lead + 337) == 2;
            gaddr ps = players, es = enemy;
            uint8_t pp = mark, ep = 0x48;
            if (!twox_bars_separated()) {
                /* HEALTH BARS NORMAL: each side's bar shows one of its pair, as DRAMATIC BATTLE's pair side
                   does (order 1 / 2 above: the fighter the other side faces, its +92): the players' bar the
                   one fighter 2 faces, the enemy's the one that fighter faces; a fighter of the pair other
                   than the first keeps its own palette (+13). The red part starts at the health shown when
                   the bar switches to another fighter. */
                static gaddr shown[2];
                ps = partner(enemy, players); es = partner(ps, enemy);
                if (ps != players) pp = *B(ps + 13);
                if (es != enemy) ep = *B(es + 13);
                gaddr s1 = enemy_first ? es : ps, s2 = enemy_first ? ps : es;
                if (shown[0] != s1) { shown[0] = s1; *H(o + 22) = *H(s1 + 112); }
                if (shown[1] != s2) { shown[1] = s2; *H(o + 42) = *H(s2 + 112); }
            }
            f1 = enemy_first ? es : ps; f2 = enemy_first ? ps : es;
            *B(o + 694) = enemy_first ? ep : pp;
            *B(o + 2294) = enemy_first ? pp : ep;
        } else if (order == 3) {
            gaddr lead = *W(BATTLE + 136);
            /* the enemy: fighter 2; in 2XVARIABLE BATTLE (extensions/twovar.c) whichever of its tag pair is on
               the stage, as the players' bar follows theirs, its red part starting afresh when it changes
               and its own palette (+13) for the portrait */
            /* The players' bar: VARIABLE puts its red part at the health every frame (no red damage); in
               2XVARIABLE the red part shows the damage as the enemy's does, starting afresh only when the bar
               changes fighter (a tag: the true value at once, Dan 10 Dec) */
            gaddr enemy = fighter_at(2);
            uint8_t ep = 0x48;
            int tags = twovar_on();
            static gaddr shown_players;
            if (tags) {
                static gaddr shown;
                enemy = twovar_enemy_lead();
                if (enemy != fighter_at(2)) ep = *B(enemy + 13);
                if (shown != enemy) { shown = enemy; *H(o + (S8(lead + 337) == 2 ? 22 : 42)) = *H(enemy + 112); }
            }
            if (S8(lead + 337) == 2) {
                f1 = enemy; f2 = partner(enemy, fighter_at(0));
                *B(o + 694) = ep;
                if (!tags || shown_players != f2) { shown_players = f2; *H(o + 42) = *H(f2 + 112); }
                *B(o + 2294) = (uint8_t)*W(MARKS + (uint32_t)(int32_t)S8(f2 + 337) * 4);
            } else {
                f2 = enemy; f1 = partner(enemy, fighter_at(0));
                if (!tags || shown_players != f1) { shown_players = f1; *H(o + 22) = *H(f1 + 112); }
                *B(o + 2294) = ep;
                *B(o + 694) = (uint8_t)*W(MARKS + (uint32_t)(int32_t)S8(f1 + 337) * 4);
            }
        } else {
            f1 = 2; f2 = (gaddr)order;   /* as the original: no fighters */
        }
        *H(o + 20) = *H(f1 + 112);
        *H(o + 40) = *H(f2 + 112);
    }
    int32_t hp1 = S16(o + 20), hp2 = S16(o + 40), red2 = S16(o + 42), red1 = S16(o + 22);

    *W(o + 12) = f1; *W(o + 32) = f2;
    *H(o + 752)  = (uint16_t)(*B(POS_X + (uint32_t)(int32_t)S8(f1 + 338)) + 0x17D);
    *H(o + 816)  = (uint16_t)(*B(POS_Y + (uint32_t)(int32_t)S8(f1 + 338)) + 0xF6);
    *H(o + 2352) = (uint16_t)(*B(POS_X + (uint32_t)(int32_t)S8(f2 + 338)) + 0x1AA);
    *H(o + 2416) = (uint16_t)(*B(POS_Y + (uint32_t)(int32_t)S8(f2 + 338)) + 0x125);

    int halted = S8(GAME + 89) != 0 || S8(GAME + 145) != 0;
    if (!halted) {   /* the red parts move every fourth frame */
        set16(o + 24, step1 + 1); set16(o + 44, step2 + 1);
        step1 = set16(o + 24, S16(o + 24) & 3);
        step2 = set16(o + 44, S16(o + 44) & 3);
    }
    if (step1 == 0) red1 = set16(o + 22, red1 - (hp1 < red1));
    if (step2 == 0) red2 = set16(o + 42, red2 - (hp2 < red2));
    if (red1 < hp1) red1 = set16(o + 22, hp1);
    if (red2 < hp2) red2 = set16(o + 42, hp2);
    if (red1 < 0) red1 = set16(o + 22, 0);
    if (hp1 < 0)  hp1 = set16(o + 20, 0);
    if (red2 < 0) red2 = set16(o + 42, 0);
    if (hp2 < 0)  hp2 = set16(o + 40, 0);
    if (red1 > FULL) set16(o + 22, FULL);
    if (hp1 > FULL)  hp1 = set16(o + 20, FULL);
    if (red2 > FULL) set16(o + 42, FULL);
    if (hp2 > FULL)  set16(o + 40, FULL);

    /* Lengths (+14); side 1's run from the right (x +6 = 0xB0 - length). */
    *H(o + 0x1B4 + 6) = (uint16_t)(0xB0 - bar_len(o + 0x1B4, o + 20, hp1));
    *H(o + 0x1F4 + 6) = (uint16_t)(0xB0 - bar_len(o + 0x1F4, o + 22, S16(o + 22)));
    bar_len(o + 0x7F4, o + 40, S16(o + 40));
    bar_len(o + 0x834, o + 42, S16(o + 42));

    if (S8(BATTLE + 37) != 0 || halted) {
        /* Dimmed: frames dark, bars at half, red parts 0x50 (side 2's with the original's odd corners). */
        quads(o + 0x274, 0, 0, 0);
        quads(o + 0x874, 0, 0, 0);
        bar_colour(o + 0x1B4, colour_of(f1, o + 16), 0, 0);
        bar_colour(o + 0x7F4, colour_of(f2, o + 36), 0, 1);
        quads(o + 0x1F4, 0x50, 0, 0);
        quads(o + 0x834, 0x50, 0, 0);
        *B(o + 0x834 + 37) = 0; *B(o + 0x834 + 49) = 0x50;
    } else {
        uint32_t c1 = *H(COLOURS + (uint32_t)(int32_t)S8(o + 16) * 2);
        uint32_t c2 = *H(COLOURS + (uint32_t)(int32_t)S8(o + 36) * 2);
        quads(o + 0x274, (uint8_t)((c1 & 0x1F) << 2), (uint8_t)((c1 & 0x3E0) >> 3), (uint8_t)((c1 & 0x7C00) >> 8));
        quads(o + 0x874, (uint8_t)((c2 & 0x1F) << 2), (uint8_t)((c2 & 0x3E0) >> 3), (uint8_t)((c2 & 0x7C00) >> 8));
        bar_colour(o + 0x1B4, colour_of(f1, o + 16), 1, 0);
        bar_colour(o + 0x7F4, colour_of(f2, o + 36), 1, 1);
        quads(o + 0x1F4, 0xA0, 0, 0);
        quads(o + 0x834, 0xA0, 0, 0);
    }
}

/* ---- the fight HUD's frame ---- */

#define HUD_CELLS      54            /* 64 bytes each from +0x34 */

void f_0888D8BC(Cpu *c); void f_0888F9D4(Cpu *c); void f_0888FF38(Cpu *c);   /* the pop-ups, the stun gauges */
void f_0888D924(Cpu *c); void f_0888DA7C(Cpu *c);

/* (hud): each frame its cells' shades (three colour bytes and the three after each) dim (0x40) while
   halted or paused, else full; then the health bars and the rest of the HUD. */
SFA_FUNC(0888D788, hud_frame) {
    gaddr o = ARG(0);
    uint8_t shade = (S8(BATTLE + 37) != 0 || S8(GAME + 89) != 0 || S8(GAME + 145) != 0) ? 0x40 : 0xFF;
    for (uint32_t n = 0; n < HUD_CELLS; n++) {
        gaddr p = o + 0x34 + 0x40 * n;
        for (int i = 0; i < 4; i++) { *B(p + 36 + i) = shade; *B(p + 42 + i) = shade; *B(p + 48 + i) = shade; }
    }
    static const GuestFunc PARTS[6] = { f_0888F0EC, f_0888D8BC, f_0888F9D4, f_0888FF38, f_0888D924, f_0888DA7C };
    for (int i = 0; i < 6; i++) { ARG(0) = o; PARTS[i](c); }
}

/* ---- the super gauge ---- */

#define HUD_CELLS_AT   0x092E51C0u   /* the HUD's 64-byte cells; a cell's picture at +60, its y at +6 */
#define HUD_BLINK      (HUD_CELLS_AT + 6)   /* u16: bit 6 the MAX cell's blink */
#define HUD_PULSE      (HUD_CELLS_AT + 9)   /* u8: the flashing palette's count */
#define GAUGE_FULL     144
#define GAUGE_LEVEL    72
#define HIDDEN         0x8000
#define DIGIT_0        0x30E
#define DIGIT_RANDOM_0 0x318
#define GAUGE_PALETTES (0x092D9E00u + 64)   /* u32: list 16's palettes */

void f_08821368(Cpu *c);   /* (): a random number */
void f_0880AEA8(Cpu *c);   /* (1, set, 0, slot, count) */

static uint16_t *hud_cell(uint32_t at) { return H(HUD_CELLS_AT + at + 60); }

/* A side's cells: the bar, MAX, the level marks, the level cell and its three digits. */
typedef struct { uint32_t bar, bar_base, max, marks, level, digits[3], palette_slot; } GaugeCells;
static const GaugeCells GAUGE_CELLS[2] = {
    { 0x474, 0x1EC, 0x4B4, 0x4F4, 0x5F4, { 0x534, 0x574, 0x5B4 }, 0xF },
    { 0xAB4, 0x27D, 0xAF4, 0xB34, 0xC34, { 0xB74, 0xBB4, 0xBF4 }, 0x11 },
};

/* (-, fighter, side): one side's super gauge each frame (the fighter's gauge at +366, 0 - 144): the
   bar; MAX (blinking, hidden under 144 or while the gauge is held (+251) or maxed (+237); in the
   line-ups whose partners or both fighters share the side, their flags together); the level marks;
   the level cell, placed by the gauge and nudged by its place in its 32; while held the level digits
   (gauge x 100 / 0x5A0, then x 100 / 0x90 mod 10, the last one at random), or the top's three at 10 or
   more; then its flashing palette into slot 0xF or 0x11. */
SFA_FUNC(08891354, hud_super_gauge) {
    gaddr f = ARG(1);
    uint32_t side = ARG(2);
    const GaugeCells *g = &GAUGE_CELLS[side != 0];
    int32_t gauge = S16(f + 366), lineup = S16(BATTLE + 56);
    int person_first = (S8(GAME + 53) & 1) != 0;
    gaddr x = 0, y = 0;
    if (lineup == (side == 0 ? 2 : 1)) { x = fighter_at(2); y = fighter_at(3); }
    else if (lineup == 3 && person_first == (side == 0)) { x = fighter_at(0); y = fighter_at(1); }
    int32_t maxed, held;
    if (x != 0) { maxed = S8(x + 237) | S8(y + 237); held = S8(x + 251) | S8(y + 251); }
    else { maxed = S8(f + 237); held = S8(f + 251); }

    *hud_cell(g->bar) = (uint16_t)(gauge + g->bar_base);
    if (S16(f + 366) < GAUGE_FULL || (held | maxed) != 0) *hud_cell(g->max) = HIDDEN;
    else *hud_cell(g->max) = (*H(HUD_BLINK) & 0x40) ? 0x157 : 0x158;

    uint32_t pulse = 0x13;
    if (S16(f + 366) >= GAUGE_LEVEL || held != 0) {
        uint32_t t = *B(HUD_PULSE) & 7;
        pulse = t < 4 ? t + 0x13 : 0x1B - t;
    }
    if (maxed != 0) pulse = (*B(HUD_PULSE) & 1) ? 0x13 : 0x17;

    *hud_cell(g->marks) = HIDDEN;
    if (S16(f + 366) >= GAUGE_LEVEL) *hud_cell(g->marks) = S16(f + 366) >= GAUGE_FULL ? 0x323 : 0x322;
    if (held != 0) *hud_cell(g->marks) = HIDDEN;

    int32_t v = S16(f + 366);
    *H(HUD_CELLS_AT + g->level + 6) = (uint16_t)(side == 0 ? 0xB1 - v : v + 0xD0);
    *hud_cell(g->level) = 0x324;
    if (held == 0) { for (int i = 0; i < 3; i++) *hud_cell(g->digits[i]) = HIDDEN; }
    else {
        if (S16(f + 366) % 32 >= 24) *hud_cell(g->level) = (uint16_t)(*hud_cell(g->level) - 1);
        if (S16(f + 366) % 32 >= 16) *hud_cell(g->level) = (uint16_t)(*hud_cell(g->level) + 1);
        if (S16(f + 366) % 32 >= 8) *hud_cell(g->level) = (uint16_t)(*hud_cell(g->level) + 1);
        int32_t level = S16(f + 366) * 100 / 0x5A0;
        if (level >= 10) { *hud_cell(g->digits[0]) = 0x317; *hud_cell(g->digits[1]) = 0x317; *hud_cell(g->digits[2]) = 0x321; }
        else {
            *hud_cell(g->digits[0]) = (uint16_t)(level + DIGIT_0);
            *hud_cell(g->digits[1]) = (uint16_t)(S16(f + 366) * 100 / 0x90 % 10 + DIGIT_0);
            f_08821368(c);
            uint32_t r = RESULT & 0xF;
            if (r >= 10) r -= 10;
            *hud_cell(g->digits[2]) = (uint16_t)(r + DIGIT_RANDOM_0);
        }
    }
    ARG(0) = 0; ARG(1) = *W(GAUGE_PALETTES) + (pulse << 5); ARG(2) = 0; ARG(3) = g->palette_slot; ARG(4) = 1;
    f_0880AEA8(c);
}

/* ---- the super gauge's stocks ---- */

#define SUPER_FLASH    0x08B02712u   /* u8 by side: the gauge when the super started (at most 0x60) */
#define STOCK_CELLS    48            /* gauge units a stock */
#define SEGMENT_GREEN  0xC0

/* A segment's three corner colours set (each byte copied to its three neighbours). */
static void segment_colour(gaddr q, uint8_t r, uint8_t g, uint8_t b) {
    *B(q + 48) = b; *B(q + 42) = g; *B(q + 36) = r;
    for (int i = 1; i <= 3; i++) { *B(q + 36 + i) = r; *B(q + 42 + i) = g; *B(q + 48 + i) = b; }
}

/* The flash while a super runs: white on blinking frames, the segment shown full. */
static void segment_flash(gaddr q) {
    if (*B(HUD_PULSE) & 1) segment_colour(q, 0xFF, 0xFF, 0xFF);
    *H(q + 14) = 0x30;
}

/* Dimmed while the other fighter's super runs, or while halted or paused. */
static void segment_dim(gaddr q, gaddr f) {
    if (S8(*W(f + 92) + 237) == 0 && S8(GAME + 89) == 0 && S8(GAME + 145) == 0) return;
    segment_colour(q, (uint8_t)(*B(q + 36) >> 1), (uint8_t)(*B(q + 42) >> 1), (uint8_t)(*B(q + 48) >> 1));
}

/* A side's cells: the MAX flag, the stock count, the three segments. */
typedef struct { uint32_t max, count, segments[3], palette_slot; } StockCells;
static const StockCells STOCK_CELLS_BY_SIDE[2] = {
    { 0x4B4, 0x4F4, { 0x534, 0x574, 0x5B4 }, 0xF },
    { 0xAF4, 0xB34, { 0xB74, 0xBB4, 0xBF4 }, 0x11 },
};

/* (-, fighter, side): the stock super gauge each frame (the fighter's gauge at +366, up to 144, 48 a
   stock). The flash counter takes the gauge when the fighter's super (+237) starts and clears after.
   The MAX flag blinks at three stocks; the count shows 0x159 + stocks. The three segments fill by the
   gauge in green, flash while the super's stocks last, and dim while the other fighter's super runs or
   the game halts; side 0's are placed by their height. Then the colour row (0x18, 0x18 + stocks on
   blinking frames, 0x18 during the super) into slot 0xF or 0x11. */
SFA_FUNC(0889086C, hud_super_stocks) {
    gaddr f = ARG(1);
    uint32_t side = ARG(2);
    const StockCells *cells = &STOCK_CELLS_BY_SIDE[side != 0];
    gaddr flash = SUPER_FLASH + side;
    if (S8(f + 237) == 0) { if (*B(flash) != 0) *B(flash) = 0; }
    else if (*B(flash) == 0) {
        *B(flash) = (uint8_t)S16(f + 366);
        if (*B(flash) >= 97) *B(flash) = 0x60;
    }
    int32_t gauge = S16(f + 366);
    uint32_t stocks = (gauge >= 48) + (gauge >= 96) + (gauge >= 144);
    uint32_t row = 0x18;
    if (stocks != 0 && (*B(HUD_PULSE) & 1)) row = stocks + 0x18;
    if (S8(f + 237) != 0) row = 0x18;
    if (stocks != 3) *hud_cell(cells->max) = HIDDEN;
    else if (*H(HUD_BLINK) & 0x3F) *hud_cell(cells->max) = (*H(HUD_BLINK) & 0x40) ? 0x154 : 0x156;
    *hud_cell(cells->count) = stocks == 0 ? HIDDEN : (uint16_t)(stocks + 0x159);

    int super = S8(f + 237) != 0;
    int32_t level = S8(f + 194), started = *B(flash);
    gaddr q = HUD_CELLS_AT + cells->segments[0];
    gauge = S16(f + 366);
    *H(q + 14) = (uint16_t)(gauge < 49 ? gauge : 0x30);
    segment_colour(q, 0, SEGMENT_GREEN, 0);
    if (super && started < 48) segment_flash(q);
    segment_dim(q, f);
    if (side == 0) *H(q + 6) = (uint16_t)(0xB3 - S16(q + 14));

    q = HUD_CELLS_AT + cells->segments[1];
    gauge = S16(f + 366);
    *H(q + 14) = (uint16_t)(gauge < 49 ? 0 : gauge < 97 ? gauge - 0x30 : 0x30);
    segment_colour(q, 0, SEGMENT_GREEN, 0);
    if (super) {
        level = S8(f + 194); started = *B(flash);
        if (started + 48 * level >= 48 && (level == 0 ? 48 : 0) + started != 0x90) segment_flash(q);
    }
    segment_dim(q, f);
    if (side == 0) *H(q + 6) = (uint16_t)(0x83 - S16(q + 14));

    q = HUD_CELLS_AT + cells->segments[2];
    gauge = S16(f + 366);
    *H(q + 14) = (uint16_t)(gauge < 97 ? 0 : gauge - 0x60);
    segment_colour(q, 0, SEGMENT_GREEN, 0);
    if (super && (int32_t)*B(flash) + 48 * S8(f + 194) >= 96) segment_flash(q);
    segment_dim(q, f);
    if (side == 0) *H(q + 6) = (uint16_t)(0x53 - S16(q + 14));

    ARG(0) = 0; ARG(1) = *W(GAUGE_PALETTES) + (row << 5); ARG(2) = 0; ARG(3) = cells->palette_slot; ARG(4) = 1;
    f_0880AEA8(c);
}

/* ---- the level gauge's colours ---- */

#define GAUGE_COLOURS  0x092DF980u   /* the palettes' colours: +508 side 0's bar, +572 side 1's */

/* A bar's three corner colours from a 15-bit colour. */
static void bar_colour_from(gaddr q, uint32_t colour) {
    segment_colour(q, (uint8_t)((colour & 0x1F) << 3), (uint8_t)((int32_t)(colour & 0x3E0) >> 2),
                   (uint8_t)((int32_t)(colour & 0x7C00) >> 7));
}

/* (-, fighter, side): the level gauge's colours each frame: its MAX flag (hidden under 144, else 0x331
   / 0x332) and its flash row (cycling 0xE - 0x16 by the HUD's pulse, 0xE at rest) into slot 0xF or
   0x11; the bar (its length the gauge) in its colour, full and lit white on blinking frames during
   the fighter's super, dimmed while the other's super runs or the game halts; side 0's bar placed by
   its length, side 1's at 0xCF. */
SFA_FUNC(08890440, hud_super_gauge_colours) {
    gaddr f = ARG(1);
    uint32_t side = ARG(2);
    gaddr flag = HUD_CELLS_AT + (side != 0 ? 0xB34 : 0x4F4);
    uint32_t row;
    if (S16(f + 366) < GAUGE_FULL) { *H(flag + 60) = HIDDEN; row = 0x1C0; }
    else {
        *H(flag + 60) = side != 0 ? 0x332 : 0x331;
        uint32_t t = *B(HUD_CELLS_AT + 8) & 7;
        row = (t < 4 ? t + 0xE : 0x16 - t) << 5;
    }
    gaddr q = HUD_CELLS_AT + (side != 0 ? 0xA34 : 0x3F4);
    *H(q + 14) = (uint16_t)S16(f + 366);
    bar_colour_from(q, *H(GAUGE_COLOURS + (side != 0 ? 572 : 508)));
    if (S8(f + 237) != 0) {
        *H(q + 14) = 0x90;
        if (*B(HUD_PULSE) & 1) {
            if (side == 0) *H(q + 6) = (uint16_t)(0xB0 - S16(q + 14));
            segment_colour(q, 0xFF, 0xFF, 0xFF);
        }
    }
    segment_dim(q, f);
    *H(q + 6) = (uint16_t)(side == 0 ? 0xB1 - S16(q + 14) : 0xCF);
    ARG(0) = 0; ARG(1) = *W(GAUGE_PALETTES) + row; ARG(2) = 0; ARG(3) = side != 0 ? 0x11 : 0xF; ARG(4) = 1;
    f_0880AEA8(c);
}


void f_0880AEA8(Cpu *c);

/* A gauge colour's red (+36), green (+42) and blue (+48) bytes copied to its other three corners
 * (r[a] red then blue, r[g] green). */
static void gauge_spread(Cpu *c, uint32_t at, int a, int g) {
    c->r[a] = *B(at + 36);
    c->r[g] = *B(at + 42);
    *B(at + 39) = (uint8_t)c->r[a]; *B(at + 38) = (uint8_t)c->r[a]; *B(at + 37) = (uint8_t)c->r[a];
    *B(at + 45) = (uint8_t)c->r[g];
    c->r[a] = *B(at + 48);
    *B(at + 44) = (uint8_t)c->r[g]; *B(at + 43) = (uint8_t)c->r[g];
    *B(at + 51) = (uint8_t)c->r[a]; *B(at + 50) = (uint8_t)c->r[a]; *B(at + 49) = (uint8_t)c->r[a];
}

/* A 15-bit colour (r8) split into the gauge's red, green and blue bytes. */
static void gauge_colour(Cpu *c, uint32_t at) {
    ARG(5) = (ARG(4) & 0x7C00) >> 7;
    RETURN(ARG(4) & 0x3E0);
    *B(at + 48) = (uint8_t)ARG(5);
    ARG(5) = RESULT >> 2;
    ARG(4) &= 0x1F;
    *B(at + 42) = (uint8_t)ARG(5);
    ARG(4) <<= 3;
    *B(at + 36) = (uint8_t)ARG(4);
    gauge_spread(c, at, 8, 9);
}

/* The gauge's colour at half brightness. */
static void gauge_dim(Cpu *c, uint32_t at) {
    ARG(1) = *B(at + 48);
    ARG(3) = *B(at + 42);
    ARG(1) >>= 1;
    ARG(4) = *B(at + 36);
    *B(at + 48) = (uint8_t)ARG(1);
    ARG(1) = ARG(3) >> 1;
    *B(at + 42) = (uint8_t)ARG(1);
    ARG(1) = ARG(4) >> 1;
    *B(at + 36) = (uint8_t)ARG(1);
    gauge_spread(c, at, 5, 7);
}

/* Whether the gauges are dimmed: the fighter's partner (+92) not in play (+237 clear) while
 * 0x08E75910's +89 or +145 is set, or in play. */
static int gauge_dimmed(Cpu *c) {
    ARG(1) = (uint32_t)S8(ARG(1) + 237);
    int on = ARG(1) != 0;
    ARG(1) = 0x08E70000u;
    if (on) return 1;
    ARG(1) = 0x08E75910u;
    ARG(3) = (uint32_t)S8(ARG(1) + 89);
    if (ARG(3) != 0) return 1;
    ARG(1) = (uint32_t)S8(ARG(1) + 145);
    return ARG(1) != 0;
}

/* (tail, a0 the gauge set, a1 the fighter, a2 the side, a3 the gauges, t0 the colours, t1 the width,
 * t2 the level): a side's level gauge (+0x3F4 left / +0xA34 right): its width (+14) and colour (the
 * level's from t0 +508 / +572) set, full white (width 0x90) when the fighter is in play and the
 * gauges' +9 has bit 0, dimmed by the partner; its x (0xB1 - width left, 0xCF right) and its
 * palette (a0's +64 entry 22 - level % 8, 32 bytes each) loaded (0x0880AEA8, slot 0xF / 0x11). */
SFA_FUNC(08890508, level_gauge) {
    ARG(7) = ARG(6);
    ARG(6) = 0x16;
    if ((int32_t)ARG(7) >= 0) {
        ARG(7) &= 7;
    } else {
        ARG(7) = 0 - ((0 - ARG(7)) & 7);
    }
    ARG(6) = (ARG(6) - ARG(7)) & 0xFFFF;
    ARG(7) = ARG(6) << 5;
    int right = ARG(2) != 0;
    ARG(6) = ARG(3) + (right ? 0xA34 : 0x3F4);
    *H(ARG(6) + 14) = (uint16_t)ARG(5);
    ARG(4) = *H(ARG(4) + (right ? 572 : 508));
    gauge_colour(c, ARG(6));
    ARG(4) = (uint32_t)S8(ARG(1) + 237);
    if (ARG(4) != 0) {
        ARG(4) = *B(ARG(3) + 9) & 1;
        ARG(3) = 0x90;
        if (ARG(4) != 0) {
            if (!right) {
                *H(ARG(6) + 14) = (uint16_t)ARG(3);
                ARG(3) = (uint32_t)S16(ARG(6) + 14);
                ARG(5) = 0xFF;
                *B(ARG(6) + 48) = (uint8_t)ARG(5);
                ARG(4) = 0xB0;
                *B(ARG(6) + 42) = (uint8_t)ARG(5);
                ARG(3) = ARG(4) - ARG(3);
                *B(ARG(6) + 36) = (uint8_t)ARG(5);
                *H(ARG(6) + 6) = (uint16_t)ARG(3);
            } else {
                ARG(4) = 0xFF;
                *B(ARG(6) + 48) = (uint8_t)ARG(4);
                *B(ARG(6) + 42) = (uint8_t)ARG(4);
                *B(ARG(6) + 36) = (uint8_t)ARG(4);
                *H(ARG(6) + 14) = (uint16_t)ARG(3);
            }
            gauge_spread(c, ARG(6), 7, 8);
        } else {
            *H(ARG(6) + 14) = (uint16_t)ARG(3);
        }
    }
    ARG(1) = *W(ARG(1) + 92);
    if (!right) {
        if (gauge_dimmed(c)) gauge_dim(c, ARG(6));
        ARG(1) = (uint32_t)S16(ARG(6) + 14);
        ARG(3) = 0xB1;
        ARG(1) = ARG(3) - ARG(1);
    } else {
        if (gauge_dimmed(c)) gauge_dim(c, ARG(6));
        ARG(1) = 0xCF;
    }
    *H(ARG(6) + 6) = (uint16_t)ARG(1);
    ARG(6) = *W(ARG(0) + 64) + ARG(7);
    ARG(0) = 0;
    ARG(1) = ARG(6); ARG(2) = 0; ARG(3) = right ? 0x11 : 0xF; ARG(4) = 1;
    c->r[31] = right ? 0x08890860u : 0x08890840u; f_0880AEA8(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}



void f_0880AEA8(Cpu *c);

/* The full-stock blink frame (r8 the frame counter): 0x1D, 0x1E, 0x1F, then 0x1E (r9 left as used). */
static void stock_blink(Cpu *c) {
    ARG(5) = (ARG(4) & 3) < 3;
    if (ARG(5) != 0) {
        ARG(4) = ((ARG(4) & 3) + 0x1D) & 0xFFFF;
    } else {
        ARG(5) = ARG(4);
        ARG(4) = 0x21;
        ARG(4) = (ARG(4) - (ARG(5) & 3)) & 0xFFFF;
    }
}

/* (_, fighter, side): a side's super gauge on the HUD (0x092E51C0, side records 20 bytes on): the
 * bar's frame (0x34C / 0x3DD + gauge +366), the stock count (gauge past 48 / 96 / 144), the gauge
 * picture (0x1D on, the full-stock blink at 3 stocks, the level's flash in mode 1, the low-gauge
 * blink in mode 2 under 72 unless +251), the 'MAX' sign (0x167, flashing on frames 43 / 85 of 128) at
 * 3 stocks, the stock digit, its x (0xB1 - gauge left, 0xD0 + gauge right), the shown stock (0x08B02714
 * + side) tracking the gauge for the in-play fighter, the colour by +194 or the bar's mode, and the
 * picture's palette (0x092D9E00's +64 + frame * 32, 0x0880AEA8 slot 0xF / 0x11) (ra kept at +32). */
SFA_FUNC(0889192C, super_gauge) {
    uint32_t t9;
    uint32_t t8;
    uint32_t t7;
    uint32_t t6;
    uint32_t t5;
    uint32_t t4;
    uint32_t v1;
    frame_alloc(c, 0x30);
    ARG(0) = ARG(2) << 4;
    ARG(3) = ARG(2) << 2;
    set_reg(c, R_T2, ARG(0) + ARG(3));
    ARG(0) = 0x092E51C0u;
    v1 = 0x08B00000u;
    t4 = 0x08B02714u;
    t8 = (uint32_t)S16(ARG(1) + 366);
    set_reg(c, R_T2, ARG(0) + get_reg(c, R_T2));
    set_reg(c, R_T3, 1);
    RETURN(2);
    t5 = ARG(2) + t4;
    frame_keep_ra(c, 32);
    t6 = 0x092D9E00u;
    int right = ARG(2) != 0;
    ARG(3) = ARG(0) + (right ? 0xAB4 : 0x474);
    set_reg(c, R_T0, t8 + (right ? 0x3DD : 0x34C));
    *H(ARG(3) + 60) = (uint16_t)get_reg(c, R_T0);
    t8 = (uint32_t)S16(ARG(1) + 366);
    t7 = (uint32_t)S8(get_reg(c, R_T2) + 17);
    ARG(3) = (int32_t)t8 < 48;
    set_reg(c, R_T0, (int32_t)t8 < 96);
    set_reg(c, R_T1, (int32_t)t8 < 144);
    /* the stocks */
    t9 = ARG(3);
    ARG(3) = 0;
    if (t9 == 0) ARG(3) = get_reg(c, R_T3);
    if (get_reg(c, R_T0) == 0) ARG(3) += 1;
    if (get_reg(c, R_T1) == 0) ARG(3) += 1;
    /* the gauge picture */
    set_reg(c, R_T0, 0x1D);
    if ((int32_t)ARG(3) > 0) {
        set_reg(c, R_T1, (int32_t)ARG(3) < 3);
        int under3 = get_reg(c, R_T1) != 0;
        set_reg(c, R_T1, (int32_t)ARG(3) < 4);
        if (under3) {
            if (t7 == get_reg(c, R_T3)) {
                t9 = *B(ARG(0) + 9);
                set_reg(c, R_T1, t9 & 1);
                if (get_reg(c, R_T1) != 0) set_reg(c, R_T0, (ARG(3) + 0x1F) & 0xFFFF);
            }
        } else if (get_reg(c, R_T1) != 0) {
            ARG(4) = *B(ARG(0) + 8);
            stock_blink(c);
        }
    }
    set_reg(c, R_T1, (int32_t)t8 < 72);
    int shifted = 0;
    if (t7 == RESULT) {
        int blink = 1;
        if (get_reg(c, R_T1) != 0) {
            set_reg(c, R_T1, (uint32_t)S8(ARG(1) + 251));
            if (get_reg(c, R_T1) == 0) { set_reg(c, R_T0, get_reg(c, R_T0) << (3)); shifted = 1; blink = 0; }
        }
        if (blink) {
            ARG(4) = *B(ARG(0) + 8);
            stock_blink(c);
        }
    }
    if (!shifted) set_reg(c, R_T0, get_reg(c, R_T0) << (3));
    set_reg(c, R_T0, get_reg(c, R_T0) << (2));
    /* the MAX sign */
    set_reg(c, R_T1, ARG(0) + (right ? 0xAF4 : 0x4B4));
    t7 = 3;
    int full = ARG(3) == t7;
    t7 = 0x8000;
    if (!full) {
        *H(get_reg(c, R_T1) + 60) = (uint16_t)t7;
    } else {
        t7 = 0x167;
        *H(get_reg(c, R_T1) + 60) = (uint16_t)t7;
        t7 = *H(ARG(0) + 6) & 0x7F;
        t7 = (int32_t)t7 < 43;
        if (t7 == 0) *H(get_reg(c, R_T1) + 60) = (uint16_t)(*H(get_reg(c, R_T1) + 60) + 1);
        t7 = *H(ARG(0) + 6) & 0x7F;
        t7 = (int32_t)t7 < 85;
        if (t7 == 0) *H(get_reg(c, R_T1) + 60) = (uint16_t)(*H(get_reg(c, R_T1) + 60) + 1);
    }
    t7 = (uint32_t)S8(ARG(1) + 251);
    int hidden = t7 != 0;
    t7 = 0x8000;
    if (hidden) *H(get_reg(c, R_T1) + 60) = (uint16_t)t7;
    /* the stock digit */
    t7 = ARG(0) + (right ? 0xB34 : 0x4F4);
    set_reg(c, R_T1, 0x8000);
    if (ARG(3) == 0) *H(t7 + 60) = (uint16_t)get_reg(c, R_T1);
    else { set_reg(c, R_T1, ARG(3) + 0x344); *H(t7 + 60) = (uint16_t)get_reg(c, R_T1); }
    set_reg(c, R_T1, (uint32_t)S8(get_reg(c, R_T2) + 17));
    ARG(3) = (int32_t)ARG(3) < 3;
    if (get_reg(c, R_T1) != get_reg(c, R_T3)) {
        int under3 = ARG(3) != 0;
        ARG(3) = 0x8000;
        if (under3) *H(t7 + 60) = (uint16_t)ARG(3);
    }
    ARG(3) = (uint32_t)S8(ARG(1) + 251);
    hidden = ARG(3) != 0;
    ARG(3) = 0x8000;
    if (hidden) *H(t7 + 60) = (uint16_t)ARG(3);
    /* the bar's x */
    ARG(3) = (uint32_t)S16(ARG(1) + 366);
    if (!right) {
        set_reg(c, R_T1, 0xB1);
        set_reg(c, R_T3, ARG(0) + 0x534);
        ARG(3) = get_reg(c, R_T1) - ARG(3);
        *H(get_reg(c, R_T3) + 6) = (uint16_t)ARG(3);
    } else {
        set_reg(c, R_T1, ARG(0) + 0xB74);
        ARG(3) += 0xD0;
        *H(get_reg(c, R_T1) + 6) = (uint16_t)ARG(3);
    }
    /* the shown stock */
    ARG(3) = (uint32_t)S8(ARG(1) + 237);
    set_reg(c, R_T1, *B(t5));
    if (ARG(3) == 0) {
        if (get_reg(c, R_T1) != 0) *B(t5) = 0;
    } else if (get_reg(c, R_T1) == 0) {
        ARG(3) = (uint32_t)S16(ARG(1) + 366);
        *B(t5) = (uint8_t)ARG(3);
        ARG(3) = (uint32_t)S8(get_reg(c, R_T2) + 17);
        if (ARG(3) != RESULT) {
            ARG(3) = (uint32_t)S8(ARG(1) + 194);
            set_reg(c, R_T1, *B(t5));
            set_reg(c, R_T3, ARG(3) << 4);
            t7 = get_reg(c, R_T3) + get_reg(c, R_T3);
            set_reg(c, R_T3, get_reg(c, R_T3) + t7);
            set_reg(c, R_T1, get_reg(c, R_T3) + get_reg(c, R_T1) + 0x30);
            set_reg(c, R_T1, (int32_t)get_reg(c, R_T1) < 145);
            int fits = get_reg(c, R_T1) != 0;
            set_reg(c, R_T1, 0xFFFFFFD0u);
            if (!fits) {
                int64_t m = (int64_t)(int32_t)ARG(3) * (int32_t)get_reg(c, R_T1);
                c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
                ARG(3) = c->lo + 0x60;
                *B(t5) = (uint8_t)ARG(3);
            }
        }
    }
    /* the bar's colour */
    ARG(3) = (uint32_t)S8(ARG(1) + 237);
    if (ARG(3) != 0) {
        ARG(3) = *B(ARG(0) + 9);
        set_reg(c, R_T2, (uint32_t)S8(get_reg(c, R_T2) + 17));
        ARG(3) &= 1;
        if (!right) {
            ARG(0) += 0x474;
            if (get_reg(c, R_T2) != RESULT) {
                v1 = *B(v1 + 10004);
                if (ARG(3) != 0) {
                    ARG(1) = (uint32_t)S8(ARG(1) + 194) << 4;
                    ARG(3) = ARG(1) + ARG(1);
                    ARG(1) = v1 + ARG(1) + ARG(3) + 0x37C;
                } else ARG(1) = v1 + 0x34C;
            } else {
                ARG(1) = 0x34C;
                if (ARG(3) != 0) ARG(1) = *B(v1 + 10004) + 0x34C;
            }
        } else {
            ARG(0) += 0xAB4;
            if (get_reg(c, R_T2) != RESULT) {
                t4 = *B(t4 + 1);
                if (ARG(3) != 0) {
                    ARG(1) = (uint32_t)S8(ARG(1) + 194) << 4;
                    ARG(3) = ARG(1) + ARG(1);
                    ARG(1) = t4 + ARG(1) + ARG(3) + 0x40D;
                } else ARG(1) = t4 + 0x3DD;
            } else {
                ARG(1) = 0x3DD;
                if (ARG(3) != 0) ARG(1) = *B(t4 + 1) + 0x3DD;
            }
        }
        *H(ARG(0) + 60) = (uint16_t)ARG(1);
    }
    t6 = *W(t6 + 64) + get_reg(c, R_T0);
    ARG(0) = 0; ARG(1) = t6; ARG(2) = 0; ARG(3) = right ? 0x11 : 0xF; set_reg(c, R_T0, 1);
    set_return_address(c, right ? 0x08891DE4u : 0x08891DC0u); f_0880AEA8(c);
    frame_take_ra(c, 32);
    frame_free(c, 0x30);
}


#include "../object/step.h"

#define FIGHTER0  0x092E3EA0u
#define FIGHTER1  0x092E4338u
#define PAL_DIRTY 0x092E12D8u   /* u32: set when the palette words below changed */

/* One side's stun gauge (cells at the HUD object's offsets; palette words `pal` from `src`). */
struct gauge { uint32_t full, full_add, bar, bar_add, bar_min, mark, timer; gaddr pal, src; uint16_t glyph[3]; };

static const struct gauge GAUGES[2] = {
    { 0x6B4, 0x59, 0x634, 0x110, 273, 0x734, 26, 0x092E14FCu, 0x092DFB9Cu, { 0xB9, 0xB8, 0xB7 } },
    { 0xCF4, 0,    0xC74, 0xB2,  179, 0xD74, 46, 0x092E153Cu, 0x092DFBDCu, { 0x5B, 0x5A, 0x59 } },
};

/* A side's gauge: its full mark (+556) and bar (+556 - +557, hidden below its start); with the health
   below 0 the palette back to normal and the mark hidden; else its hit flash (timer counting down:
   white 0xFBC8 at 0x20 and 0x2C, else normal; a new one 0x30 on +698 with +599) and, when the bar is
   short (+556 - +557 < 17), the blinking mark (by HUD +9) and the palette flashing with HUD +6. */
static void gauge(gaddr o, gaddr f, const struct gauge *g) {
    *H(o + g->full + 60) = (uint16_t)(S8(f + 556) + g->full_add);
    gaddr bar = o + g->bar;
    *H(bar + 60) = (uint16_t)(S8(f + 556) - S8(f + 557) + g->bar_add);
    if ((int32_t)*H(bar + 60) < (int32_t)g->bar_min) *H(bar + 60) = 0x8000;
    gaddr mark = o + g->mark, pal = g->pal, src = g->src;
    if (S16(f + 112) < 0) {
        *H(pal) = *H(src);
        *H(pal + 2) = *H(src + 2);
        *H(mark + 60) = 0x8000;
        return;
    }
    int8_t t = S8(o + g->timer);
    if (t != 0) {
        *B(o + g->timer) = (uint8_t)(t - 1);
        int8_t t2 = S8(o + g->timer);
        if (t2 == 0x20 || t2 == 0x2C) { *H(pal) = 0xFBC8; *H(pal + 2) = 0xFBC8; }
        else { *H(pal) = *H(src); *H(pal + 2) = *H(src + 2); }
        *W(PAL_DIRTY) = 1;
    } else if (S8(f + 698) != 0 && S8(f + 599) != 0) {
        *B(o + g->timer) = 0x30;
    }
    if (!(S8(f + 556) - S8(f + 557) < 17)) { *H(mark + 60) = 0x8000; return; }
    uint32_t blink = *B(o + 9);
    *H(mark + 60) = (blink & 1) ? g->glyph[0] : (blink & 3) ? g->glyph[1] : g->glyph[2];
    if (*H(o + 6) & 2) { *H(pal) = 0xFFFF; *H(pal + 2) = 0xFFFF; }
    else { *H(pal) = *H(src); *H(pal + 2) = *H(src + 2); }
    *W(PAL_DIRTY) = 1;
}

/* (hud): in layout 0 only: the gauges' shades (+0xF4 +36 - +51: 0 / 0 / 8, or 0x10 unpaused and
   unhalted); unless paused (GAME +89 / +145), each of fighters 1 and 2 not out (+313) nor in states
   0x820010 (+792) has its gauge drawn (fighter 2's only when fighter 1 isn't skipped by +313 / +792:
   both are checked in turn). */
SFA_FUNC(0888FF38, stun_gauges) {
    gaddr o = ARG(0);
    if (S16(BATTLE + 56) != 0) return;
    gaddr s = o + 0xF4;
    uint8_t v = (S8(BATTLE + 37) != 0 || S8(GAME + 89) != 0 || S8(GAME + 145) != 0) ? 8 : 0x10;
    *B(s + 48) = v; *B(s + 42) = 0; *B(s + 36) = 0;
    for (int i = 1; i <= 3; i++) { *B(s + 36 + i) = 0; *B(s + 42 + i) = 0; *B(s + 48 + i) = v; }
    if (S8(GAME + 89) != 0 || S8(GAME + 145) != 0) return;
    static const gaddr F[2] = { FIGHTER0, FIGHTER1 };
    for (int k = 0; k < 2; k++) {
        gaddr f = F[k];
        if (S8(f + 313) != 0 || (*W(f + 792) & 0x820010u)) { if (k == 0) continue; return; }
        gauge(o, f, &GAUGES[k]);
    }
}


#define IDLE      0xF3          /* a cell waiting */
#define VALUES    0x08A26DA0u   /* the pop-up's value by kind & 0xF */

/* A side's timer_steps29 (HUD +slot: cell number, count, value): when it runs out the cell (HUD + 0x34 + 64 n)
   takes the value (with colour 0x83 first on side 2), coloured 0x82 for 205 - 207 and 0x81 for 207 -
   212. */
static void timer_steps29(gaddr o, uint32_t slot) {
    uint8_t n = *B(o + slot + 1);
    if (n == 0) return;
    *B(o + slot + 1) = (uint8_t)(n - 1);
    if (*B(o + slot + 1) != 0) return;
    gaddr cell = o + (uint32_t)*B(o + slot) * 64 + 0x34;
    *H(cell + 60) = *H(o + slot + 2);
    if (slot == 48) *B(cell + 2) = 0x83;
    int32_t v = *H(cell + 60);
    if (v >= 205 && v < 208) { *B(cell + 2) = 0x82; v = *H(cell + 60); }
    if (!(v < 207) && v < 213) *B(cell + 2) = 0x81;
}

/* A waiting cell set off by kind k: colour 0x83, the timer_steps29 (kind number, 2 frames, value from 0x08A26DA0
   plus 10 for bit 6 and 20 for bit 5), shown as 0xF5 with bits 6 / 7, else 0xF4. */
static void pop(gaddr o, gaddr cell, int32_t k, uint32_t slot, uint8_t number) {
    if (*H(cell + 60) != IDLE || k == 0) return;
    *B(cell + 2) = 0x83;
    *B(o + slot) = number; *B(o + slot + 1) = 2;
    *H(o + slot + 2) = *H(VALUES + (uint32_t)(k & 0xF) * 2);
    if (k & 0x40) *H(o + slot + 2) = (uint16_t)(*H(o + slot + 2) + 0xA);
    if (k & 0x20) *H(o + slot + 2) = (uint16_t)(*H(o + slot + 2) + 0x14);
    *H(cell + 60) = (k & 0xC0) ? 0xF5 : 0xF4;
}

/* A side's three cells (HUD + base, + 0x40, + 0x80) by its fighter's +378 / +379 / +380; while the other
   fighter has +309 only the first, by the last of them that is set (+378 when not 4). */
static void side(gaddr o, gaddr f, gaddr other, uint32_t base, uint32_t slot, uint8_t number) {
    int32_t k = S8(f + 378);
    if (S8(other + 309) != 0) {
        if ((k & 0xF) == 4) k = 0;
        if (S8(f + 379) != 0) k = S8(f + 379);
        if (S8(f + 380) != 0) k = S8(f + 380);
    }
    pop(o, o + base, k, slot, number);
    if (S8(other + 309) != 0) return;
    pop(o, o + base + 0x40, S8(f + 379), slot, (uint8_t)(number + 1));
    pop(o, o + base + 0x80, S8(f + 380), slot, (uint8_t)(number + 2));
}

/* (hud): outside mode 2, both sides' timers run and their cells set off: side 1 (fighter +12, cells
   +0x334, kinds 0xC - 0xE, timer_steps29 +28) against fighter +32, side 2 (fighter +32, cells +0x974, kinds 0x25 -
   0x27, timer_steps29 +48) against fighter +12. */
SFA_FUNC(0888F9D4, hud_pop_cells) {
    gaddr o = ARG(0);
    if (S8(GAME + 114) == 2) return;
    gaddr f1 = *W(o + 12), f2 = *W(o + 32);
    timer_steps29(o, 28);
    timer_steps29(o, 48);
    side(o, f1, f2, 0x334, 28, 0xC);
    side(o, f2, f1, 0x974, 48, 0x25);
}
