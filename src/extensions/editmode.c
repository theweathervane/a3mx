/* EDIT MODE's highlights (0.274.0, in every language; not on the PSP: Dan, 2026-12-02).
 *
 * The edit screen's pieces are kind 0x1B of the third list, each type stepped by its own function
 * (0x08A3F408): 0 the stats chart (0x088EA498), 1 the cards (STATUS EDIT, ISM PLUS EDIT, YOUR ISM PLUS,
 * SAVE, EXIT: windows, numbered at +98; 0x088EA9B8), 2 ISM PLUS's cells (0x088EAAD4), 4 the box round
 * the STATUS EDIT row being changed (0x088EA718). The game lights the card the cursor is on (GAME + 8)
 * white, steady, then pulsing once it is chosen (GAME + 6 set), and the row box white. A piece's
 * colours are +36 red, +42 green, +48 blue, a byte for each corner. Here, after each:
 *   - the card the cursor is on pulses yellow; a chosen card is bright green, steady;
 *   - the row being changed pulses yellow, and so does the stat's point on the chart (a dot drawn over
 *     it at the end of the text pass, editmode_draw);
 *   - ISM PLUS's cell under the cursor pulses yellow.
 * With the extensions off (PSP original) the game's white stays. */
#include "rt.h"
#include <string.h>

#define GAME          0x08E75910u           /* +6: a card chosen; +8: the card the cursor is on */
#define EDITOR        0x09525DA0u           /* the editor's record: +20.. the five stats, +43 the row */
#define EDIT_KIND     0x1B

uint64_t rt_vblank_count(void);
void f_089E0CF4(Cpu *c);                    /* 2D: texture list */
void f_089E1618(Cpu *c);                    /* 2D: draw (prim, count, flags; f12 layer) */

/* a pulse between 176 and 255, a second there and back (bright enough on the SAVE / EXIT buttons' thin box) */
static int pulse(void) {
    int t = (int)(rt_vblank_count() % 60);
    return 176 + (t < 30 ? t : 60 - t) * 79 / 30;
}
static void colour(uint32_t p, int r, int g, int b) {
    for (int k = 0; k < 4; k++) { WB(p + 36 + (uint32_t)k, (uint32_t)r); WB(p + 42 + (uint32_t)k, (uint32_t)g); WB(p + 48 + (uint32_t)k, (uint32_t)b); }
}
static void yellow(uint32_t p) { int v = pulse(); colour(p, v, v, v / 6); }

/* after row_highlight_pulse (a card): lit, in our colours */
int editmode_window(Cpu *c, uint32_t window, int after) {
    (void)c;
    if (!after || RB(window + 91) != EDIT_KIND || RB(window + 88) != 4) return 0;   /* (not lit) */
    if (RH(GAME + 6) != 0) colour(window, 0x30, 0xF8, 0x50);   /* chosen: bright green */
    else yellow(window);                                       /* the cursor's */
    return 0;
}

/* after place_by_player_43 (the row box): shown, pulsing yellow */
int editmode_row(Cpu *c, uint32_t box, int after) {
    (void)c;
    if (after && RB(box + 91) == EDIT_KIND && RB(box + 93)) yellow(box);
    return 0;
}

/* after cell_glow_set (a cell): the one under the cursor (lit 0xFF at its +42) pulsing yellow */
int editmode_cell(Cpu *c, uint32_t cell, int after) {
    (void)c;
    if (after && RB(cell + 91) == EDIT_KIND && RB(cell + 42) == 0xFF) yellow(cell);
    return 0;
}

/* after stat_chart_points_b (the chart): where the row's stat's point is (+12.. the five x, +24.. the
   five y, in half pixels from the chart's middle: +6 across, +10 down in half pixels), kept for
   editmode_draw while the row box is shown */
static struct { int on; float x, y; uint64_t frame; } point;
int editmode_chart(Cpu *c, uint32_t chart, int after) {
    (void)c;
    if (!after || RB(chart + 91) != EDIT_KIND) return 0;
    int k = (int8_t)RB(EDITOR + 43);
    point.on = RH(GAME + 6) != 0 && RH(GAME + 8) == 0 && k >= 0 && k < 5;
    point.x = (int16_t)RH(chart + 6) + (int16_t)RH(chart + 12 + 2 * (uint32_t)k) / 2.0f;
    point.y = ((int16_t)RH(chart + 10) + (int16_t)RH(chart + 24 + 2 * (uint32_t)k)) / 2.0f;
    point.frame = rt_vblank_count();
    return 0;
}

/* ---- the chart's dot: a 7-pixel disc, yellow with a dark edge, on our page while drawing ---- */
#define PAGES         0x08B0C334u
#define TEXT_TEXTURES 0x08A05080u
#define OUR_PAGE      0x3D
#define LAYER         22
#define DOT           8
static uint32_t tex, desc, list, prim;
static uint32_t fbits(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
static float ffrom(uint32_t u) { float f; memcpy(&f, &u, 4); return f; }
static int build(void) {
    if (tex) return 1;
    uint32_t m = rt_alloc_ext(DOT * DOT * 2 + 0x100, 256, "EDIT MODE dot");
    if (!m) return 0;
    tex = m; desc = m + DOT * DOT * 2; list = desc + 0x48; prim = list + 0x18;
    for (int y = 0; y < DOT; y++) for (int x = 0; x < DOT; x++) {
        int dx = 2 * x - 6, dy = 2 * y - 6, r2 = dx * dx + dy * dy;   /* (centred on 3, 3) */
        uint16_t p = r2 <= 20 ? 0xFFFF : r2 <= 40 ? (uint16_t)(0x8000 | 2 | 2 << 5 | 4 << 10) : 0;
        WH(m + (uint32_t)((y * DOT + x) * 2), p);
    }
    memcpy(HOST(desc), HOST(RW(PAGES + 0x14)), 0x44);   /* like page 0's (16-bit 5551) */
    WW(desc, OUR_PAGE); WW(desc + 4, 0); WW(desc + 0x18, 0x01000000); WW(desc + 0x24, DOT); WW(desc + 0x28, DOT);
    uint32_t d0 = RW(TEXT_TEXTURES);
    WW(list + 8, RW(d0)); WW(list + 12, RW(d0 + 4)); WW(list + 16, OUR_PAGE);
    WW(list, list + 8); WW(list + 4, 1);
    return 1;
}

/* selectscreen.c, at the end of the text pass */
void editmode_draw(Cpu *c) {
    if (!point.on || rt_vblank_count() - point.frame > 2 || !build()) return;
    uint32_t keep_r[32], keep_f12 = c->f[12];
    memcpy(keep_r, c->r, sizeof keep_r);
    uint32_t e = PAGES + 0x18u * OUR_PAGE, keep_page[6];
    for (int i = 0; i < 6; i++) keep_page[i] = RW(e + 4u * (uint32_t)i);
    WW(e, tex); WW(e + 4, tex); WW(e + 8, 0); WW(e + 0xC, 0); WW(e + 0x10, 0x80000000u); WW(e + 0x14, desc);
    c->r[4] = list; c->r[31] = 0x0880B0E8; f_089E0CF4(c);
    float sx = ffrom(RW(0x08E759E8)), sy = ffrom(RW(0x08E759EC)), ox = ffrom(RW(0x08E75A04)), oy = ffrom(RW(0x08E75A0C));
    int x0 = (int)((point.x - 3.5f) * sx + ox + 0.5f), y0 = (int)((point.y - 3.5f) * sy + oy + 0.5f);
    int x1 = (int)((point.x + 3.5f) * sx + ox + 0.5f), y1 = (int)((point.y + 3.5f) * sy + oy + 0.5f);
    uint32_t xy = prim + 0x10, col = xy + 0x10, uv = col + 0x10, v = (uint32_t)pulse();
    uint32_t tint = 0xFF000000u | v << 16 | v << 8 | v / 6;   /* (yellow, as the row: ARGB) */
    WH(xy + 0, x0); WH(xy + 2, y0); WH(xy + 4, x1); WH(xy + 6, y0); WH(xy + 8, x1); WH(xy + 0xA, y1); WH(xy + 0xC, x0); WH(xy + 0xE, y1);
    for (int i = 0; i < 4; i++) WW(col + 4u * (uint32_t)i, tint);
    WH(uv + 0, 0); WH(uv + 2, 0); WH(uv + 4, 7); WH(uv + 6, 0); WH(uv + 8, 7); WH(uv + 0xA, 7); WH(uv + 0xC, 0); WH(uv + 0xE, 7);
    WW(prim, xy); WW(prim + 4, col); WW(prim + 8, uv); WW(prim + 0xC, 4);
    c->r[4] = prim; c->r[5] = 4; c->r[6] = 0x80000060u; c->f[12] = fbits(LAYER);
    c->r[31] = 0x0880B0E8; f_089E1618(c);
    c->r[4] = TEXT_TEXTURES; c->r[31] = 0x0880B0E8; f_089E0CF4(c);
    for (int i = 0; i < 6; i++) WW(e + 4u * (uint32_t)i, keep_page[i]);
    memcpy(c->r, keep_r, sizeof keep_r); c->f[12] = keep_f12;
}
