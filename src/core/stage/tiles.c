/* The stage backgrounds' tile drawers: a stage layer is a grid of square tiles (32 or 16 pixels) read
 * from a tile map that wraps, drawn one textured quad per tile, row by row, from the layer's scroll.
 *
 *   0x0881AB28  32-pixel tiles, 13 columns by 9 rows. Works out the grid from the layer (its scroll,
 *               kind and animation) into a record on its own stack frame, then draws it.
 *   0x0881B268  16-pixel tiles, 25 columns by a row count the record gives. The record is the caller's
 *               (it persists in game memory), already worked out, so every field it writes is kept.
 *
 * Both draw through the same record layout (GRID_*). A map word: bit 31 set = a tile to draw; bits
 * 28-29 flip it (1 across, 2 up and down); bit 30 picks the blend; bits 8-15 its palette, bits 0-7 its
 * texel cell (16 x 16 cells of 16 texels).
 *
 *   0x0881B7C8  32-pixel tiles like 0x0881AB28, from a map 24 tiles wide whose horizontal scroll wraps
 *               every 768 pixels (only 0x0881A2C8 calls it: the endings, arcade_ending_full).
 *
 * WIDE NATIVE (rt_widescreen), after Rickow's 16:9 patch (sfa3-PSP-widescreen, MIT): the 32-pixel
 * drawers start two tiles further left and draw 17 columns, 0x0881B268 three tiles and 31.
 *
 * One change to the patch (0.97.0): it starts a row further left by moving the map pointer back, so when
 * the grid's first map column is less than that (0 or 1; 0 - 2 for 16-pixel tiles: layer 0 at the left
 * wall on many stages) it read the end of the row above. The map wraps across, as the arcade's tile
 * layers do, so here it wraps round within the same row, and the row's wrap moves to match (0x0881B7C8
 * too since 0.99.1). Not for the maps whose wrap is something else: the animated kinds 0xDA / 0xEE
 * (their wrap distance isn't set), 0x0881B268's strips (0x90, the next strip) and animated 0x85.
 *
 * Animated layers (0.121.1, corrected 0.127.1): 0xDA / 0xEE (M. Bison's two stages) keep each map row
 * as one strip of pictures; a frame's window starts 24 columns on from the last's, and its own picture
 * is the window's columns 8 - 31 (0 - 7 hold the previous frame's end, 32 on the next frame's start: the
 * 4:3 screen shows 8 - 32). WIDE NATIVE's extra columns wrap round within the frame's own picture (its
 * art meets itself there as at any tile edge), so they animate with the rest; 0.121.1 took frame 10's
 * columns for frame 0 only, which left a seam and the right side as it was.
 *
 * Every float multiply and add is its own statement, so the compiler can't fuse them (FMA) and round
 * differently from the PSP.
 */
#include "../decomp.h"
#include "../frames.h"

extern int rt_widescreen;   /* WIDE NATIVE: extensions/widescreen.c (extensions_off.c: 0) */

void f_089E0EA4(Cpu *c);   /* selects a palette (a0) */
void f_0880A3C4(Cpu *c);   /* a draw depth from the depth table: a0 the table's row, a1 its column */
void f_089E1618(Cpu *c);   /* draws a quad list: a0 its descriptor, a1 vertex count, a2 flags, f12 depth */

#include "../guest_mem.h"
static inline void      SET16(gaddr a, int32_t v) { *H(a) = (uint16_t)v; }
static inline float     F(gaddr a) { float f; memcpy(&f, guest_ptr(a), 4); return f; }

#define SCALE_X      0x08E759E8u   /* float: screen scale */
#define SCALE_Y      0x08E759ECu
#define OFFSET_X     0x08E75A04u   /* float: screen offset */
#define OFFSET_Y     0x08E75A0Cu
#define QUAD         0x08B014DCu   /* the quad list's descriptor (its positions, colours and texels) */
#define QUAD_XY      0x08B014ECu   /* s16 x, y for its 4 corners: top left, top right, bottom right, bottom left */
#define QUAD_UV      0x08B0150Cu   /* s16 u, v, the same order */
#define GAME         0x08E75910u   /* +0 u16: the screen (2: the attract mode) */
#define PAUSED       0x08E75969u   /* s8: nonzero stops background animation (with the two below) */
#define FIGHT        0x092E1228u   /* +15, +37: s8 flags that stop it too */
#define ANIM_B268    0x092E8800u   /* 0x0881B268's animation for kind 0x85: +60 countdown, +131 frame (layer 0's record; 0.49.0 - 0.88.2 had 0x092F8800, writing elsewhere) */
#define ANIM_B268_ROWS 0x08A08AD8u /* s8[4]: the frame's offset in the map, in steps of 192 bytes */

/* The grid record (halfwords unless marked) */
enum {
    GRID_COL = 0,            /* word: column being drawn */
    GRID_ROW = 4,            /* word: row being drawn */
    GRID_X = 8,              /* the tile's left edge */
    GRID_Y = 12,             /* the row's top edge */
    GRID_Y0 = 14,            /* (0x0881AB28 only) the first row's top */
    GRID_TILE = 16,          /* word: map address of the tile */
    GRID_LINE = 20,          /* word: map address of the row's first tile */
    GRID_STEP_X = 24, GRID_STEP_Y = 26,     /* a tile's size on screen */
    GRID_OFS_X = 28, GRID_OFS_Y = 30,       /* the screen offset, rounded */
    GRID_X0 = 32,            /* a row's first left edge */
    GRID_COL_WRAP = 34,      /* the column at which the map wraps across */
    GRID_ROW_WRAP = 36,      /* the row at which it wraps down */
    GRID_U = 38, GRID_V = 40,
    GRID_LEFT = 42, GRID_RIGHT = 44, GRID_TOP = 46, GRID_BOTTOM = 48,
    GRID_MAP_COL = 54,       /* the map column the grid starts at */
    GRID_SCROLL = 56,        /* vertical scroll (0x0881B268's kind 0x90: its strips' offset) */
    GRID_WORD = 58,          /* the tile's low 16 bits */
    GRID_DEPTH = 60,         /* (0x0881B268) the depth table column */
    GRID_ROWS = 62,          /* (0x0881B268) rows to draw */
    GRID_STRIPS = 72,        /* (0x0881B268, kind 0x90) words: each strip's map address */
    GRID_BASE = 80,          /* (0x0881B268) word: map address of the first row */
    GRID_LINE_STEP = 84,     /* map words from one row to the next */
    GRID_COL_BACK = 86,      /* map words back when wrapping across */
    GRID_COLS_TO_WRAP = 88,  /* columns from the grid's first to the wrap */
    GRID_ROWS_PER_WRAP = 92, /* rows between wraps down */
    GRID_KIND = 94,
    GRID_NEW_WRAP = 96,      /* (0x0881B268) set when the map wrapped down */
    GRID_LAYER = 100,        /* (0x0881AB28) word: the layer */
    GRID_MAP = 104,          /* (0x0881AB28) word: map address of the first row */
};

/* What differs between the two drawers' loops */
typedef struct {
    int size;            /* tile size in texels */
    int cols, wide_cols; /* columns, and with WIDE NATIVE */
    int wide_tiles;      /* tiles further left with WIDE NATIVE */
    int b268;            /* 0x0881B268: its rows, wrap and strips; else 0x0881AB28's */
    int wraps_left;      /* WIDE NATIVE: the extra tiles wrap round within the row */
} Grid;

static const Grid GRID_AB28 = { 32, 13, 17, 2, 0, 1 };
static const Grid GRID_B268 = { 16, 25, 31, 3, 1, 1 };
static const Grid GRID_B7C8 = { 32, 13, 17, 2, 0, 1 };

static int columns(const Grid *g) { return rt_widescreen ? g->wide_cols : g->cols; }

/* WIDE NATIVE, 0x0881AB28's kind 5 (the title and attract screens' backdrops): a scene standing still
   has its own columns carried on round its 12 past its sides (scene_mirror). */
static int scene_mirror;          /* set for 0x0881AB28's kind 5 */
static int32_t scene_map_w = 24;  /* the map's width in tiles */
/* WIDE NATIVE: a grid drawn 1.25 times over-sized about the 4:3 screen's middle (192, 120 in the 2D
   library's rows), as the attract mode's Akuma screens and the super finish's backdrops are: its 384
   fill the 480. 32-pixel tiles become 40 (x' = 1.25 x - 48), on whole pixels, the shared edges alike */
static int scene_oversize;
uint64_t rt_vblank_count(void);
static long scene_oversize_frame = -10;   /* the last frame the scene's kind 5 layer was drawn over-sized */
int stage_scene_oversized(void) { return (long)rt_vblank_count() - scene_oversize_frame <= 1; }
static int32_t oversize(int32_t p, int32_t mid) { int32_t d = (p - mid) * 5; return mid + (d >= 0 ? d / 4 : -((-d + 3) / 4)); }
/* WIDE NATIVE, an ending's layers (core/task/ending.c sets tiles_ending_mode around them; every tile and
   picture layer of the ending draws through tiles_ending_quad):
     1  the scaled endings off: each quad cut at the 4:3 picture's sides, its texels across cut with it,
        so the sides stay black;
     2  the scene drawn 1.25 times larger about the middle of its top (192, 8: its rows 8 - 136 above the
        text band): its top stays, its bottom 32 rows go under the text band.
   And tiles_counting: the tile layers' columns counted instead of drawn, in and past each side of the
   4:3 picture (rows 8 - 136), the ones with a tile and all of them (ending.c: does the scene have art past its sides?) */
int tiles_ending_mode, tiles_counting;
int widescreen_in_ending(void);   /* extensions/widescreen.c */
int tiles_ending_shift;   /* mode 0: the scene's view moved right by this many pixels (ending.c: E. Honda's dojo) */
int32_t tiles_count_in, tiles_count_in_art, tiles_count_out[2], tiles_count_out_art[2];   /* past the left side, the right */
#define SCENE_TOP    8
#define SCENE_BOTTOM 136
static void picture_sides(int32_t *lo, int32_t *hi) {
    float a = F(SCALE_X), b = F(SCALE_X);
    a = a * 0.0f; a = a + F(OFFSET_X);
    b = b * 384.0f; b = b + F(OFFSET_X);
    *lo = (int32_t)a; *hi = (int32_t)b;
}
/* the quad list's quad (QUAD_XY / QUAD_UV: top left, top right, bottom right, bottom left) as the mode
   says; 0 when nothing of it is left to draw */
int tiles_ending_quad(void) {
    if (tiles_ending_mode == 2) {
        for (uint32_t i = 0; i < 4; i++) {
            SET16(QUAD_XY + i * 4, oversize(S16(QUAD_XY + i * 4), 192));
            SET16(QUAD_XY + i * 4 + 2, oversize(S16(QUAD_XY + i * 4 + 2), SCENE_TOP));
        }
        return 1;
    }
    if (tiles_ending_mode == 0 && tiles_ending_shift && widescreen_in_ending())   /* never past the ending */
        for (uint32_t i = 0; i < 4; i++) SET16(QUAD_XY + i * 4, S16(QUAD_XY + i * 4) - tiles_ending_shift);
    if (tiles_ending_mode != 1) return 1;
    int32_t lo, hi;
    picture_sides(&lo, &hi);
    static const uint32_t pair[2][2] = { { 0, 1 }, { 3, 2 } };   /* the top edge's corners, the bottom's */
    for (int e = 0; e < 2; e++) {
        gaddr a = pair[e][0] * 4u, b = pair[e][1] * 4u;
        int32_t xa = S16(QUAD_XY + a), xb = S16(QUAD_XY + b), ua = S16(QUAD_UV + a), ub = S16(QUAD_UV + b);
        if ((xa <= lo && xb <= lo) || (xa >= hi && xb >= hi) || xa == xb) return 0;
        int32_t na = xa < lo ? lo : xa > hi ? hi : xa, nb = xb < lo ? lo : xb > hi ? hi : xb;
        SET16(QUAD_XY + a, na); SET16(QUAD_XY + b, nb);
        SET16(QUAD_UV + a, ua + (ub - ua) * (na - xa) / (xb - xa));
        SET16(QUAD_UV + b, ua + (ub - ua) * (nb - xa) / (xb - xa));
    }
    return 1;
}
/* a tile layer's column counted (tiles_counting): in or past the 4:3 picture, and whether it has a tile */
static void count_column(gaddr st, int art) {
    int32_t mid_y = (S16(st + GRID_TOP) + S16(st + GRID_BOTTOM)) / 2;
    if (mid_y < SCENE_TOP || mid_y >= SCENE_BOTTOM) return;
    int32_t lo, hi;
    picture_sides(&lo, &hi);
    int32_t x = S16(st + GRID_X) + S16(st + GRID_OFS_X) + S16(st + GRID_STEP_X) / 2;
    if (x >= lo && x < hi) { tiles_count_in++; tiles_count_in_art += art; }
    else { int side = x >= hi; tiles_count_out[side]++; tiles_count_out_art[side] += art; }
}
#define SCENE_W 12

/* One tile: its palette, the quad's corners (flipped as the map word says) and texels, then the draw. */
static void draw_tile(Cpu *c, gaddr st, const Grid *g) {
    if (tiles_counting) return;   /* counted in draw_grid */
    SET16(st + GRID_WORD, *W(*W(st + GRID_TILE)));
    CALL1(f_089E0EA4, (uint32_t)(*H(st + GRID_WORD) >> 8));
    int32_t x = S16(st + GRID_X);
    SET16(st + GRID_LEFT, x + S16(st + GRID_OFS_X));
    SET16(st + GRID_RIGHT, x + S16(st + GRID_STEP_X) + S16(st + GRID_OFS_X));

    uint32_t flip = *W(*W(st + GRID_TILE)) & 0x30000000u;
    int32_t l = S16(st + GRID_LEFT), r = S16(st + GRID_RIGHT);
    int32_t t = S16(st + GRID_TOP), b = S16(st + GRID_BOTTOM);
    if (scene_oversize) { l = oversize(l, 192); r = oversize(r, 192); t = oversize(t, 120); b = oversize(b, 120); }
    if (flip & 0x10000000u) { int32_t s = l; l = r; r = s; }
    if (flip & 0x20000000u) { int32_t s = t; t = b; b = s; }
    SET16(QUAD_XY + 0, l);  SET16(QUAD_XY + 12, l);
    SET16(QUAD_XY + 4, r);  SET16(QUAD_XY + 8, r);
    SET16(QUAD_XY + 2, t);  SET16(QUAD_XY + 6, t);
    SET16(QUAD_XY + 10, b); SET16(QUAD_XY + 14, b);

    uint16_t w = *H(st + GRID_WORD);
    SET16(st + GRID_U, (w & 0xF) << 4);
    SET16(st + GRID_V, w & 0xF0);
    int32_t u = S16(st + GRID_U), v = S16(st + GRID_V);
    SET16(QUAD_UV + 0, u);  SET16(QUAD_UV + 12, u);
    SET16(QUAD_UV + 4, u + g->size);  SET16(QUAD_UV + 8, u + g->size);
    SET16(QUAD_UV + 2, v);  SET16(QUAD_UV + 6, v);
    SET16(QUAD_UV + 10, v + g->size); SET16(QUAD_UV + 14, v + g->size);

    if ((tiles_ending_mode || tiles_ending_shift) && !tiles_ending_quad()) return;
    uint32_t column = g->b268 ? (uint32_t)S16(st + GRID_DEPTH) : *B(*W(st + GRID_LAYER) + 122);
    uint32_t blend = *W(*W(st + GRID_TILE)) & 0x40000000u;
    uint32_t depth = CALL2(f_0880A3C4, 1, column);
    float z = (float)(int32_t)depth;
    memcpy(&c->f[12], &z, 4);                                   /* the float argument */
    CALL3(f_089E1618, QUAD, 4, blend ? 0x80000060u : 0x80000020u);
}

/* 0x0881B268's kind 0x90 wraps across into the next of its strips, each a map of its own. */
static void next_strip(gaddr st, gaddr *strip) {
    uint32_t map = *W(*strip + GRID_STRIPS);
    *W(st + GRID_TILE) = map;
    int32_t row = (int32_t)*W(st + GRID_ROW);
    if (S16(st + GRID_NEW_WRAP) != 0) {
        SET16(st + GRID_SCROLL, -(row << 4));
        SET16(st + GRID_NEW_WRAP, 0);
    }
    uint32_t v = (uint32_t)S16(st + GRID_SCROLL) & 0xFFF0;
    int32_t ofs = (int16_t)(v * 13);
    int32_t line = S16(st + GRID_LINE_STEP) * row;
    *W(st + GRID_TILE) = map + (uint32_t)(ofs << 2) + (uint32_t)(line << 2);
    SET16(st + GRID_COL_WRAP, S16(st + GRID_COL_WRAP) + 0x10);
    *strip += 4;
}

/* WIDE NATIVE: whether a row's extra tiles on the left wrap round within the row (the grid starts at a
   map column less than the extra tiles, and the map wraps back by its own width) */
static int wide_wraps_left(gaddr st, const Grid *g) {
    int32_t col0 = S16(st + GRID_MAP_COL), kind = S16(st + GRID_KIND);
    if (!g->wraps_left || col0 >= g->wide_tiles) return 0;
    if (!g->b268) return kind != 0xDA && kind != 0xEE;
    return kind != 0x85 && S16(st + GRID_COL_BACK) == S16(st + GRID_COLS_TO_WRAP) + col0;
}

/* WIDE NATIVE: 0x0881B268's kind 0x90 (GUILE's strips, 16 columns each, side by side as a table picks
   them: stage/background.c) starts 3 tiles further left; left of the first strip's start (its map column
   0) those come from the end of the strip before it in the table, which background.c sets here while it
   draws (before 0.99.37 they were read from the words before the strip: a pale column, or none) */
gaddr stage_strip_before;
#define STRIP_W 16

/* WIDE NATIVE: 0x0881AB28's animated kinds (0xDA / 0xEE). Each map row is one strip of pictures: the
   frame's window starts 24 columns further on each frame (GRID_LINE has the frame's offset), and the
   frame's own picture is the window's columns 8 - 31; columns 0 - 7 are the previous frame's end (frame
   0's are empty) and 32 on the next frame's start. */
#define ANIM_FIRST 8
#define ANIM_W     24
static int animated_kind(gaddr st, const Grid *g) {
    int32_t kind = S16(st + GRID_KIND);
    return !g->b268 && (kind == 0xDA || kind == 0xEE);
}

/* The grid, row by row: the map wraps down at GRID_ROW_WRAP rows and across at GRID_COL_WRAP columns. */
static void draw_grid(Cpu *c, gaddr st, const Grid *g) {
    *W(st + GRID_ROW) = 0;
    int32_t row = 0;
    while (row < (g->b268 ? S16(st + GRID_ROWS) : 9)) {
        if (row == S16(st + GRID_ROW_WRAP)) {
            uint32_t first = g->b268 ? *W(st + GRID_BASE) : *W(st + GRID_MAP);
            *W(st + GRID_LINE) = first + (uint32_t)(S16(st + GRID_MAP_COL) << 2);
            SET16(st + GRID_ROW_WRAP, S16(st + GRID_ROW_WRAP) + S16(st + GRID_ROWS_PER_WRAP));
            if (g->b268) SET16(st + GRID_NEW_WRAP, 1);
        }
        int32_t y = S16(st + GRID_Y) + S16(st + GRID_STEP_Y);
        int32_t top = S16(st + GRID_BOTTOM);
        *W(st + GRID_TILE) = *W(st + GRID_LINE);
        int wrapped = 0;
        if (rt_widescreen) {                                     /* WIDE NATIVE: start further left */
            SET16(st + GRID_X, S16(st + GRID_X0) - g->wide_tiles * g->size);
            *W(st + GRID_TILE) -= (uint32_t)(g->wide_tiles * 4);
            wrapped = wide_wraps_left(st, g);                    /* round within the row: + its width */
            if (wrapped) *W(st + GRID_TILE) += (uint32_t)((S16(st + GRID_COLS_TO_WRAP) + S16(st + GRID_MAP_COL)) * 4);
        } else {
            SET16(st + GRID_X, S16(st + GRID_X0));
        }
        SET16(st + GRID_Y, y);
        SET16(st + GRID_TOP, top);
        SET16(st + GRID_BOTTOM, S16(st + GRID_Y) + S16(st + GRID_OFS_Y));
        if (wrapped) SET16(st + GRID_COL_WRAP, g->wide_tiles - S16(st + GRID_MAP_COL));   /* where its end is */
        else SET16(st + GRID_COL_WRAP, S16(st + GRID_COLS_TO_WRAP) + (rt_widescreen ? g->wide_tiles : 0));

        *W(st + GRID_COL) = 0;
        gaddr strip = st;
        int strip_left = rt_widescreen && g->b268 && S16(st + GRID_KIND) == 0x90 && stage_strip_before != 0;
        int anim_wrap = rt_widescreen && animated_kind(st, g);
        int32_t col = 0;
        do {
            if (scene_mirror) {   /* the scene's own column, round within its 12 past its sides */
                int32_t r = col - g->wide_tiles;
                r = (r % SCENE_W + SCENE_W) % SCENE_W;
                int32_t col0 = S16(st + GRID_MAP_COL), mc = (col0 + r) % scene_map_w;
                *W(st + GRID_TILE) = *W(st + GRID_LINE) + (uint32_t)((mc - col0) * 4);
            } else if (anim_wrap) {   /* within the frame's own picture, map columns 8 - 31 */
                int32_t col0 = S16(st + GRID_MAP_COL), mc = col - g->wide_tiles + col0;
                int32_t w = mc < ANIM_FIRST ? mc + ANIM_W : mc >= ANIM_FIRST + ANIM_W ? mc - ANIM_W : mc;
                *W(st + GRID_TILE) = *W(st + GRID_LINE) + (uint32_t)((w - col0) * 4);
            } else if (col == S16(st + GRID_COL_WRAP)) {
                if (g->b268 && S16(st + GRID_KIND) == 0x90) next_strip(st, &strip);
                else *W(st + GRID_TILE) -= (uint32_t)(S16(st + GRID_COL_BACK) << 2);
            }
            gaddr tile = *W(st + GRID_TILE);
            int32_t r = col - (rt_widescreen ? g->wide_tiles : 0) + S16(st + GRID_MAP_COL);
            if (tiles_counting) count_column(st, (int32_t)*W(tile) < 0);
            if (strip_left && r < 0) {   /* WIDE NATIVE: left of the first strip: the strip before's end */
                gaddr at = stage_strip_before + (*W(st + GRID_LINE) - (uint32_t)(S16(st + GRID_MAP_COL) * 4) - *W(st + GRID_BASE))
                           + (uint32_t)((STRIP_W + r) * 4);
                *W(st + GRID_TILE) = at;
                if ((int32_t)*W(at) < 0) draw_tile(c, st, g);
                *W(st + GRID_TILE) = tile;
            } else if ((int32_t)*W(tile) < 0) draw_tile(c, st, g);
            col++;
            SET16(st + GRID_X, S16(st + GRID_X) + S16(st + GRID_STEP_X));
            *W(st + GRID_COL) = (uint32_t)col;
            *W(st + GRID_TILE) = tile + 4;
        } while (col < columns(g));

        row++;
        *W(st + GRID_ROW) = (uint32_t)row;
        *W(st + GRID_LINE) += (uint32_t)(S16(st + GRID_LINE_STEP) << 2);
    }
}

/* Background animation is stopped while any of three flags is set (pause and two fight states); the
   callers then run a countdown and step a frame of their own. */
static int anim_stopped(void) {
    return ((int8_t)*B(PAUSED) | (int8_t)*B(FIGHT + 15)) != 0 || (int8_t)*B(FIGHT + 37) != 0;
}

/* ---- 0x0881AB28: a 32-pixel layer ----
   a0 the layer: +2, +3 its kind (5: a 16 x 104-tile map that scrolls up through 0xD00 pixels; 0xDA and
   0xEE: an animated one of 11 frames, each 96 bytes on in the map; others 32 tiles wide), +18 horizontal and +98 vertical
   scroll, +60 the animation's countdown, +122 its depth column, +131 its frame. a1 the tile map. */
static void draw_layer_32(Cpu *c, gaddr layer, gaddr map) {
    gaddr stack = stack_buffer(c, 0xB0);                       /* the original's frame: the record lives in it, and the */
    gaddr st = stack + 16;               /* callees' frames sit below it as in the original */

    SET16(st + 64, *B(layer + 2));
    SET16(st + GRID_KIND, *B(layer + 3));
    float sx = F(SCALE_X), sy = F(SCALE_Y), f;
    f = sx * 32.0f;
    SET16(st + GRID_STEP_X, CVT_TRUNC(NULL, f));
    f = sy * 32.0f;
    SET16(st + GRID_STEP_Y, CVT_TRUNC(NULL, f));
    int32_t kind = S16(st + GRID_KIND);
    SET16(st + GRID_SCROLL, *H(layer + 98));

    /* the vertical scroll, kept inside the map's height */
    int32_t s = S16(st + GRID_SCROLL);
    if (kind == 5) {
        if (s < 0) {
            do s = (int16_t)(s + 0xD00); while (s < 0);
            SET16(st + GRID_SCROLL, s);
        }
    } else {
        SET16(st + GRID_SCROLL, (kind == 0xDA || kind == 0xEE) ? (s & 0xFF) : (s & 0x1FF));
        s = S16(st + GRID_SCROLL);
    }
    SET16(st + GRID_MAP_COL, *H(layer + 18));
    SET16(st + GRID_MAP_COL, S16(st + GRID_MAP_COL) & (kind == 5 ? 0x1FF : 0x3FF));
    int32_t h = S16(st + GRID_MAP_COL);

    /* the part of a tile scrolled past, on screen, and the first tile: rows from the vertical scroll,
       columns from the horizontal one */
    float part = (float)(s & 0x1F);
    part = part * sy;
    part = -part;
    SET16(st + GRID_Y, CVT_TRUNC(NULL, part));
    part = (float)(h & 0x1F);
    part = part * sx;
    SET16(st + GRID_MAP_COL, h >> 5);
    int32_t col0 = S16(st + GRID_MAP_COL);
    *W(st + GRID_LINE) = map;
    part = -part;
    SET16(st + GRID_X0, CVT_TRUNC(NULL, part));

    int32_t row0 = s >> 5, rows_in = s & 0xFFE0;
    gaddr line;
    if (kind == 5) {
        SET16(st + GRID_ROW_WRAP, 0x68 - row0);
        SET16(st + GRID_ROWS_PER_WRAP, 0x68);
        line = map + (uint32_t)((rows_in >> 1) << 2);
        SET16(st + GRID_COLS_TO_WRAP, 0x10 - col0);
    } else if (kind == 0xDA || kind == 0xEE) {
        SET16(st + GRID_ROW_WRAP, 8 - row0);
        SET16(st + GRID_ROWS_PER_WRAP, 8);
        int32_t q = rows_in >> 2;
        line = map + (uint32_t)((q << 7) + (q << 3));
        SET16(st + GRID_COLS_TO_WRAP, 0x20 - col0);
    } else {
        SET16(st + GRID_ROW_WRAP, 0x10 - row0);
        SET16(st + GRID_ROWS_PER_WRAP, 0x10);
        line = map + (uint32_t)(rows_in << 2);
        SET16(st + GRID_COLS_TO_WRAP, 0x20 - col0);
    }
    *W(st + GRID_LINE) = line + (uint32_t)(col0 << 2);

    f = F(OFFSET_X) + 0.5f;
    SET16(st + GRID_OFS_X, CVT_TRUNC(NULL, f));
    SET16(st + GRID_Y0, S16(st + GRID_Y));
    f = F(OFFSET_Y) + 0.5f;
    SET16(st + GRID_OFS_Y, CVT_TRUNC(NULL, f));
    SET16(st + GRID_BOTTOM, S16(st + GRID_Y0) + S16(st + GRID_OFS_Y));

    gaddr first = map;
    if (kind == 5) {
        SET16(st + GRID_LINE_STEP, 0x10);
        SET16(st + GRID_COL_BACK, 0x10);
    } else if (kind == 0xDA || kind == 0xEE) {
        /* animated: 11 frames 96 bytes apart in the map, each shown for 6 calls. GRID_COL_BACK is not set: the original
           reads what its stack frame held (only a wrap across reads it). */
        SET16(st + GRID_LINE_STEP, 0x110);
        if (!anim_stopped()) {
            uint32_t n = *W(layer + 60) - 1;
            *W(layer + 60) = n;
            if (n == 0) {
                int32_t frame = (int8_t)*B(layer + 131) + 1;
                *W(layer + 60) = 6;
                *B(layer + 131) = (uint8_t)frame;
                if ((int8_t)frame == 11) *B(layer + 131) = 0;
            }
        }
        int32_t frame = (int8_t)*B(layer + 131);
        uint32_t ofs = (uint32_t)(frame * 96);
        first = map + ofs;
        *W(st + GRID_LINE) += ofs;
    } else {
        SET16(st + GRID_LINE_STEP, 0x20);
        SET16(st + GRID_COL_BACK, 0x20);
    }
    *W(st + GRID_LAYER) = layer;
    *W(st + GRID_MAP) = first;

    /* WIDE NATIVE: kind 5 (the title and attract screens' backdrops, a map 16 tiles wide, one 12-tile
       scene a band of rows, the 4 columns past it blank) standing at scroll 0 on a whole band (v scroll,
       +98, a multiple of 256, and not scrolling: moved less than 64 since the frame before, but not 0:
       the flames before M. Bison, which step from band to band): the columns past the scene's sides are
       its own, round within its 12 (the flames repeat every 6 tiles). A scene that scrolls through the
       bands (Ryu under the clouds, then M. Bison, in the attract mode) is not wrapped: it is drawn
       over-sized instead (below). */
    static int32_t last_v = 0x7FFF;
    int32_t v = (int16_t)*H(layer + 98), dv = v - last_v;
    int scrolling = dv != 0 && dv > -64 && dv < 64;
    last_v = v;
    scene_mirror = rt_widescreen && kind == 5 && S16(st + GRID_MAP_COL) == 0 && S16(st + GRID_X0) == 0
                   && v % 256 == 0 && !scrolling;
    /* WIDE NATIVE: that scene (the attract mode, GAME + 0 = 2: the map's top bands, v scroll under 768)
       drawn 1.25 times over-sized instead, so it fills the 16:9 screen with its own picture (with M. Bison's
       layer and the eagle; Ryu, in front, stays as drawn) */
    scene_oversize = rt_widescreen && kind == 5 && *H(GAME) == 2 && v < 768 && S16(st + GRID_MAP_COL) == 0
                     && S16(st + GRID_X0) == 0;
    if (scene_oversize) { scene_mirror = 0; scene_oversize_frame = (long)rt_vblank_count(); }
    scene_map_w = 16;
    draw_grid(c, st, &GRID_AB28);
    scene_mirror = 0;
    scene_oversize = 0;
    stack_buffer_free(c, 0xB0);
}

/* void draw_layer_32(layer *a0, u32 *map a1) */
SFA_FUNC_WRAPPED(0881AB28, stage_draw_layer_32, stagestrips_layer_32) {
    gaddr layer = ARG(0), map = ARG(1);
    RETURN(layer);                          /* v0 as the original leaves it when it draws nothing */
    draw_layer_32(c, layer, map);
}

/* ---- 0x0881B268: a 16-pixel layer from its record ----
   a0 the record (GRID_*), worked out by the caller. Kind 0x85: animated, 4 frames of 8 each, the frame
   moving the map by a table (ANIM_B268_ROWS) of 192-byte steps; 0x90: strips (GRID_STRIPS) side by side;
   others: a 64-word-wide map. */
static void draw_layer_16(Cpu *c, gaddr st) {
                       /* the original's frame, so the callees' sit where they did */
    int32_t kind = S16(st + GRID_KIND);
    if (kind == 0x85) {
        SET16(st + GRID_LINE_STEP, 0x90);
        if (!anim_stopped()) {
            uint32_t n = *W(ANIM_B268 + 60) - 1;
            *W(ANIM_B268 + 60) = n;
            if (n == 0) {
                *B(ANIM_B268 + 131) = (uint8_t)((int8_t)*B(ANIM_B268 + 131) + 1);
                int32_t frame = (int8_t)*B(ANIM_B268 + 131);
                *W(ANIM_B268 + 60) = 8;
                *B(ANIM_B268 + 131) = (uint8_t)(frame & 3);
            }
        }
        int32_t frame = (int8_t)*B(ANIM_B268 + 131);
        int32_t step = (int8_t)*B(ANIM_B268_ROWS + (uint32_t)frame);
        uint32_t ofs = (uint32_t)(step * 192);
        *W(st + GRID_LINE) += ofs;
        *W(st + GRID_BASE) += ofs;
    } else if (kind == 0x90) {
        SET16(st + GRID_NEW_WRAP, 0);
        SET16(st + GRID_LINE_STEP, 0xD0);
        SET16(st + GRID_COL_BACK, 0xD0);
    } else {
        SET16(st + GRID_COL_BACK, 0x40);
        SET16(st + GRID_LINE_STEP, 0x40);
    }
    /* WIDE NATIVE: that scene's 16-pixel layer over the backdrop too (kind 3, the clouds' and M. Bison's;
       the attract mode has kind 3 only in this scene). Ryu's close-up (kind 4) stays as drawn */
    scene_oversize = rt_widescreen && *H(GAME) == 2 && kind == 3;
    if (scene_oversize) scene_oversize_frame = (long)rt_vblank_count();
    draw_grid(c, st, &GRID_B268);
    scene_oversize = 0;
}

/* void draw_layer_16(grid *a0) */
SFA_FUNC_WRAPPED(0881B268, stage_draw_layer_16, stagestrips_layer_16) {
    gaddr st = ARG(0);
    RETURN(RESULT);
    draw_layer_16(c, st);
}

/* ---- 0x0881B7C8: a 32-pixel layer from a 24-tile-wide map ----
   a0 the layer (+2, +3 its kind, kept in the record but not used; +18 horizontal scroll, wrapped into
   0 - 767; +98 vertical, & 0x7FF; +122 its depth column), a1 the map: 24 tiles across, wrapping down
   every 64 rows. The record and its frame as 0x0881AB28's. */
static void draw_layer_32_wide_map(Cpu *c, gaddr layer, gaddr map) {
    gaddr stack = stack_buffer(c, 0xB0);
    gaddr st = stack + 16;

    SET16(st + 64, *B(layer + 2));
    SET16(st + GRID_KIND, *B(layer + 3));
    float sx = F(SCALE_X), sy = F(SCALE_Y), f;
    f = sx * 32.0f;
    SET16(st + GRID_STEP_X, CVT_TRUNC(NULL, f));
    f = sy * 32.0f;
    SET16(st + GRID_STEP_Y, CVT_TRUNC(NULL, f));
    *W(st + GRID_LAYER) = layer;
    SET16(st + GRID_SCROLL, *H(layer + 98));
    SET16(st + GRID_SCROLL, S16(st + GRID_SCROLL) & 0x7FF);
    SET16(st + GRID_MAP_COL, *H(layer + 18));
    int32_t h = S16(st + GRID_MAP_COL);
    if (h < 0) {
        do h = (int16_t)(h + 0x300); while (h < 0);
        SET16(st + GRID_MAP_COL, h);
    } else if (h >= 768) {
        do h = (int16_t)(h - 0x300); while (h >= 768);
        SET16(st + GRID_MAP_COL, h);
    }
    int32_t s = S16(st + GRID_SCROLL);

    float part = (float)(s & 0x1F);
    part = part * sy;
    part = -part;
    SET16(st + GRID_Y, CVT_TRUNC(NULL, part));
    part = (float)(h & 0x1F);
    part = part * sx;
    SET16(st + GRID_MAP_COL, h >> 5);
    int32_t col0 = S16(st + GRID_MAP_COL);
    *W(st + GRID_LINE) = map;
    part = -part;
    SET16(st + GRID_X0, CVT_TRUNC(NULL, part));

    SET16(st + GRID_ROW_WRAP, 0x40 - (s >> 5));
    SET16(st + GRID_ROWS_PER_WRAP, 0x40);
    int32_t q = (s & 0xFFE0) >> 2;
    *W(st + GRID_LINE) = map + (uint32_t)((q * 3) << 2) + (uint32_t)(col0 << 2);
    SET16(st + GRID_COLS_TO_WRAP, 0x18 - col0);

    f = F(OFFSET_X) + 0.5f;
    SET16(st + GRID_OFS_X, CVT_TRUNC(NULL, f));
    SET16(st + GRID_Y0, S16(st + GRID_Y));
    SET16(st + GRID_LINE_STEP, 0x18);
    SET16(st + GRID_COL_BACK, 0x18);
    f = F(OFFSET_Y) + 0.5f;
    SET16(st + GRID_OFS_Y, CVT_TRUNC(NULL, f));
    SET16(st + GRID_BOTTOM, S16(st + GRID_Y0) + S16(st + GRID_OFS_Y));
    *W(st + GRID_MAP) = map;

    scene_map_w = 2 * SCENE_W;
    draw_grid(c, st, &GRID_B7C8);
    stack_buffer_free(c, 0xB0);
}

/* void draw_layer_32_wide_map(layer *a0, u32 *map a1) */
SFA_FUNC(0881B7C8, stage_draw_layer_32_wide_map) { draw_layer_32_wide_map(c, ARG(0), ARG(1)); }


void f_0880A3C4(Cpu *c);
void f_089E0EA4(Cpu *c);
void f_089E1618(Cpu *c);

/* The four corners of the tile quad (0x08B014EC; its first half mirrored at 0x08B014EC by the +5356
 * of 0x08B00000) from the tile's x0 (+42), x1 (+44), y0 (+46) and y1 (+48), flipped across by bit
 * 0x10000000 and up by bit 0x20000000 of its cell. */
static void tile_quad_corners(Cpu *c, uint32_t s0, uint32_t s1, uint32_t s3, int flip_x, int flip_y) {
    static const uint8_t lo_x[2] = { 12, 8 }, lo_x2[2] = { 0, 4 };
    static const uint8_t lo_y[2] = { 6, 14 }, lo_y2[2] = { 2, 10 };
    for (int k = 0; k < 2; k++) {
        ARG(0) = (uint32_t)S16(s0 + 42 + 2 * k);
        int at = k ^ flip_x;
        *H(s1 + lo_x[at]) = (uint16_t)ARG(0);
        if (at == 0) *H(s3 + 5356) = (uint16_t)ARG(0);
        else *H(s1 + lo_x2[at]) = (uint16_t)ARG(0);
    }
    for (int k = 0; k < 2; k++) {
        ARG(0) = (uint32_t)S16(s0 + 46 + 2 * k);
        int at = k ^ flip_y;
        *H(s1 + lo_y[at]) = (uint16_t)ARG(0);
        *H(s1 + lo_y2[at]) = (uint16_t)ARG(0);
    }
}

/* (tail, s0 the tile map, r4 / r5 0x08E70000, r6 the scroll, r7 the cells): the scroll wrapped under
 * 768 (into +54), the map's start (+12, +32 the screen of the scroll by +23020 / +23016, +36 / +54 /
 * +92 / +88 the cell counts and +20 the first cell, +28 / +30 the +23044 / +23052 centre, +84 / +86 0x18,
 * +14 / +48 the rows), then 9 rows of 13 cells (+4, +0): each row from +20 (jumping by +92 cells at the
 * +36 one), each cell (+16, back +86 at the +34 one) with a negative word drawn: its texture (+58 >> 8,
 * 0x089E0EA4), the quad corners flipped by the cell's top bits, the texture box from the +58 low byte
 * (0x08B0150C) and 0x089E1618 (0x80000060 / 0x80000020 by bit 0x40000000) with 0x0880A3C4 (1, +122 of
 * the +116 word); then s0..s7, fp and ra back from +124 and the 0xB0 frame gone. */
SFA_FUNC(0881B898, tile_map_draw_tail) {
    if (!((int32_t)ARG(2) < 768)) {
        ARG(2) -= 0x300;
        for (;;) {
            ARG(2) = (uint32_t)(int32_t)(int16_t)ARG(2);
            if ((int32_t)ARG(2) < 768) break;
            ARG(2) -= 0x300;
        }
        *H(c->r[16] + 54) = (uint16_t)ARG(2);
        ARG(2) = (uint32_t)S16(c->r[16] + 54);
    }
    ARG(4) = (uint32_t)S16(c->r[16] + 56);
    c->f[12] = *W(ARG(0) + 23020);
    ARG(0) = ARG(4) & 0x1F;
    c->f[13] = ARG(0);
    FSET(c, 13, (float)(int32_t)c->f[13]);
    ARG(0) = ARG(2) & 0x1F;
    c->f[14] = ARG(0);
    *W(c->r[29] + 120) = ARG(3);
    FSET(c, 14, (float)(int32_t)c->f[14]);
    FSET(c, 12, FS(c, 13) * FS(c, 12));
    ARG(0) = (uint32_t)((int32_t)ARG(2) >> 5);
    ARG(2) = ARG(4) & 0xFFE0;
    c->f[12] ^= 0x80000000u;
    c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 12));
    ARG(5) = c->f[12];
    *H(c->r[16] + 12) = (uint16_t)ARG(5);
    c->f[13] = *W(ARG(1) + 23016);
    FSET(c, 13, FS(c, 14) * FS(c, 13));
    *H(c->r[16] + 54) = (uint16_t)ARG(0);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 2);
    *W(c->r[16] + 20) = ARG(3);
    ARG(0) = (uint32_t)((int32_t)ARG(4) >> 5);
    c->f[13] ^= 0x80000000u;
    ARG(2) = 0x40;
    c->f[13] = (uint32_t)CVT_TRUNC(c, FS(c, 13));
    ARG(4) = ARG(1) + ARG(1);
    ARG(0) = ARG(2) - ARG(0);
    ARG(1) += ARG(4);
    ARG(5) = c->f[13];
    *H(c->r[16] + 32) = (uint16_t)ARG(5);
    *H(c->r[16] + 36) = (uint16_t)ARG(0);
    *H(c->r[16] + 92) = (uint16_t)ARG(2);
    ARG(0) = ARG(1) << 2;
    ARG(1) = (uint32_t)S16(c->r[16] + 54);
    ARG(0) = ARG(3) + ARG(0);
    ARG(2) = 0x18;
    ARG(3) = ARG(2) - ARG(1);
    *W(c->r[16] + 20) = ARG(0);
    ARG(1) <<= 2;
    *H(c->r[16] + 88) = (uint16_t)ARG(3);
    ARG(0) += ARG(1);
    *W(c->r[16] + 20) = ARG(0);
    c->f[12] = *W(0x08E75A04u);
    ARG(0) = 0x3F000000u;
    c->f[13] = ARG(0);
    FSET(c, 12, FS(c, 12) + FS(c, 13));
    ARG(1) = (uint32_t)S16(c->r[16] + 12);
    ARG(0) = 0x08E70000u;
    c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 12));
    ARG(3) = c->f[12];
    *H(c->r[16] + 28) = (uint16_t)ARG(3);
    c->f[14] = *W(0x08E75A0Cu);
    *H(c->r[16] + 14) = (uint16_t)ARG(1);
    FSET(c, 13, FS(c, 14) + FS(c, 13));
    ARG(0) = (uint32_t)S16(c->r[16] + 14);
    *H(c->r[16] + 84) = (uint16_t)ARG(2);
    *H(c->r[16] + 86) = (uint16_t)ARG(2);
    c->f[13] = (uint32_t)CVT_TRUNC(c, FS(c, 13));
    ARG(1) = 0;
    ARG(2) = c->f[13];
    *H(c->r[16] + 30) = (uint16_t)ARG(2);
    ARG(2) = (uint32_t)S16(c->r[16] + 30);
    *W(c->r[16] + 4) = 0;
    ARG(0) += ARG(2);
    *H(c->r[16] + 48) = (uint16_t)ARG(0);
    c->r[19] = 0x08B00000u;
    c->r[22] = 0x08B00000u;
    c->r[17] = 0x08B014ECu;
    c->r[18] = 0x08B0150Cu;
    c->r[20] = 0x08B014DCu;
    c->r[30] = 0x80000060u;
    c->r[23] = 0x80000020u;
    c->r[21] = 0x30000000u;
    ARG(0) = (uint32_t)S16(c->r[16] + 36);
    do {
        if (ARG(1) == ARG(0)) {
            ARG(2) = (uint32_t)S16(c->r[16] + 54);
            ARG(3) = *W(c->r[29] + 120);
            ARG(2) <<= 2;
            ARG(4) = (uint32_t)S16(c->r[16] + 92);
            ARG(2) = ARG(3) + ARG(2);
            *W(c->r[16] + 20) = ARG(2);
            ARG(0) += ARG(4);
            *H(c->r[16] + 36) = (uint16_t)ARG(0);
        }
        ARG(2) = (uint32_t)S16(c->r[16] + 12);
        ARG(3) = (uint32_t)S16(c->r[16] + 26);
        ARG(0) = *W(c->r[16] + 20);
        ARG(4) = (uint32_t)S16(c->r[16] + 32);
        ARG(2) += ARG(3);
        *W(c->r[16] + 16) = ARG(0);
        ARG(3) = (uint32_t)S16(c->r[16] + 48);
        *H(c->r[16] + 8) = (uint16_t)ARG(4);
        *H(c->r[16] + 12) = (uint16_t)ARG(2);
        *H(c->r[16] + 46) = (uint16_t)ARG(3);
        ARG(2) = (uint32_t)S16(c->r[16] + 12);
        ARG(3) = (uint32_t)S16(c->r[16] + 30);
        ARG(4) = (uint32_t)S16(c->r[16] + 88);
        ARG(2) += ARG(3);
        *H(c->r[16] + 48) = (uint16_t)ARG(2);
        *H(c->r[16] + 34) = (uint16_t)ARG(4);
        ARG(2) = 0;
        ARG(3) = 1;
        *W(c->r[16]) = 0;
        ARG(1) = (uint32_t)S16(c->r[16] + 34);
        do {
            ARG(0) = *W(c->r[16] + 16);
            if (ARG(2) == ARG(1)) {
                ARG(1) = (uint32_t)S16(c->r[16] + 86) << 2;
                ARG(0) -= ARG(1);
                *W(c->r[16] + 16) = ARG(0);
            }
            ARG(1) = *W(ARG(0));
            if ((int32_t)ARG(1) >= 0) {
                ARG(1) = (uint32_t)S16(c->r[16] + 8);
            } else {
                *H(c->r[16] + 58) = (uint16_t)ARG(1);
                ARG(0) = *H(c->r[16] + 58) >> 8;
                call(c, f_089E0EA4, 0x0881BABCu);
                ARG(0) = (uint32_t)S16(c->r[16] + 8);
                ARG(1) = (uint32_t)S16(c->r[16] + 28);
                ARG(2) = (uint32_t)S16(c->r[16] + 24);
                ARG(3) = ARG(0) + ARG(1);
                ARG(0) += ARG(2);
                *H(c->r[16] + 42) = (uint16_t)ARG(3);
                ARG(0) += ARG(1);
                ARG(1) = *W(c->r[16] + 16);
                *H(c->r[16] + 44) = (uint16_t)ARG(0);
                ARG(1) = *W(ARG(1)) & c->r[21];
                if (ARG(1) == 0x30000000u) {
                    ARG(0) = 0x20000000u;
                    tile_quad_corners(c, get_s(c, 0), get_s(c, 1), get_s(c, 3), 1, 1);
                    ARG(0) = *H(c->r[16] + 58);
                } else if (ARG(1) == 0x20000000u) {
                    tile_quad_corners(c, get_s(c, 0), get_s(c, 1), get_s(c, 3), 0, 1);
                    ARG(0) = *H(c->r[16] + 58);
                } else if (ARG(1) == 0x10000000u) {
                    tile_quad_corners(c, get_s(c, 0), get_s(c, 1), get_s(c, 3), 1, 0);
                    ARG(0) = *H(c->r[16] + 58);
                } else if (ARG(1) != 0) {
                    ARG(0) = *H(c->r[16] + 58);
                } else {
                    tile_quad_corners(c, get_s(c, 0), get_s(c, 1), get_s(c, 3), 0, 0);
                    ARG(0) = *H(c->r[16] + 58);
                }
                ARG(1) = (ARG(0) & 0xF) << 4;
                *H(c->r[16] + 38) = (uint16_t)ARG(1);
                ARG(0) &= 0xF0;
                ARG(1) = (uint32_t)S16(c->r[16] + 38);
                *H(c->r[16] + 40) = (uint16_t)ARG(0);
                *H(c->r[18] + 12) = (uint16_t)ARG(1);
                *H(c->r[22] + 5388) = (uint16_t)ARG(1);
                ARG(0) = (uint32_t)S16(c->r[16] + 38) + 0x20;
                *H(c->r[18] + 8) = (uint16_t)ARG(0);
                *H(c->r[18] + 4) = (uint16_t)ARG(0);
                ARG(0) = (uint32_t)S16(c->r[16] + 40);
                *H(c->r[18] + 6) = (uint16_t)ARG(0);
                *H(c->r[18] + 2) = (uint16_t)ARG(0);
                ARG(0) = (uint32_t)S16(c->r[16] + 40);
                ARG(2) = 0x40000000u;
                ARG(0) += 0x20;
                *H(c->r[18] + 14) = (uint16_t)ARG(0);
                *H(c->r[18] + 10) = (uint16_t)ARG(0);
                ARG(0) = *W(c->r[16] + 16);
                ARG(1) = *W(c->r[29] + 116);
                ARG(0) = *W(ARG(0));
                ARG(2) = ARG(0) & ARG(2);
                ARG(0) = *B(ARG(1) + 122);
                int light = ARG(2) != 0;
                ARG(1) = ARG(0);
                ARG(0) = 1;
                call(c, f_0880A3C4, light ? 0x0881BC48u : 0x0881BC78u);
                c->f[12] = RESULT;
                ARG(0) = c->r[20];
                FSET(c, 12, (float)(int32_t)c->f[12]);
                ARG(1) = 4;
                ARG(2) = light ? c->r[30] : c->r[23];
                call(c, f_089E1618, light ? 0x0881BC60u : 0x0881BC90u);
                ARG(0) = *W(c->r[16] + 16);
                ARG(2) = *W(c->r[16]);
                ARG(1) = (uint32_t)S16(c->r[16] + 8);
            }
            ARG(2) += 1;
            ARG(3) = (uint32_t)S16(c->r[16] + 24);
            ARG(0) += 4;
            *W(c->r[16]) = ARG(2);
            *W(c->r[16] + 16) = ARG(0);
            ARG(0) = ARG(1) + ARG(3);
            *H(c->r[16] + 8) = (uint16_t)ARG(0);
            ARG(0) = (int32_t)ARG(2) < 13;
            if (ARG(0) != 0) ARG(1) = (uint32_t)S16(c->r[16] + 34);
        } while (ARG(0) != 0);
        ARG(0) = *W(c->r[16] + 20);
        ARG(1) = *W(c->r[16] + 4);
        ARG(2) = (uint32_t)S16(c->r[16] + 84);
        ARG(1) += 1;
        ARG(2) <<= 2;
        *W(c->r[16] + 4) = ARG(1);
        ARG(0) += ARG(2);
        *W(c->r[16] + 20) = ARG(0);
        ARG(0) = (int32_t)ARG(1) < 9;
        if (ARG(0) != 0) ARG(0) = (uint32_t)S16(c->r[16] + 36);
        else break;
    } while (1);
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 124 + 4 * k);
    c->r[30] = *W(c->r[29] + 156);
    c->r[31] = *W(c->r[29] + 160);
    c->r[29] += 0xB0;
}

