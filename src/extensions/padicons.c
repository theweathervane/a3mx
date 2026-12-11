/* The players' pad bubbles and the MODE MENU's timing badge.
 *   - The numbered bubbles, 1 - 8 in that player's colours: red, blue and green as the game's own 1P / 2P
 *     / 3P boxes, then ours: yellow, orange, purple, pink and silver (padicon_art.h). Gamepad k is player
 *     k (host_sdl.c). Since 0.335.0 they are no longer on the MODE MENU's bar: PLAYER CONFIG shows the
 *     eight as its first row (lit when plugged in) and each CONTROLS page its pad's (padicons_row,
 *     padicons_bubble, as standard), and with PAD ICONS (EX. DISPLAY) the selects with boxes and
 *     highlighted rows (Survival, Free Battle, Training, World Tour; not the Arcade-style one, Dan) put the
 *     small one of the pad that has to choose left of the choice (padicons_mark).
 *   - On the MODE MENU bar's right, the frame timing the player is actually getting (pacing.c,
 *     pacing_given): ORIGINAL in a red box, SMOOTH in a blue one, white capitals with a dark outline, in
 *     the language chosen (FRAME TIMING's words: ORIGINALE / FLUIDO, the box widened to fit, 0.264.0).
 *     With FRAME TIMING AUTO it says which AUTO picked, which it does when this menu opens
 *     (pacing_decide). Shown with any extension since 0.335.0 (no longer a flag's).
 * Each has a light outline and a black shadow, like the game's boxes, so it stands out on the menu's
 * background.
 *
 * Drawn at the end of the text pass (selectscreen.c calls padicons_draw), as textured quads through the
 * game's 2D library like JOIN / WAIT: our 16-bit texture on page 0x3D only while drawing, layer 22. */
#include "rt.h"
#include "ext_features.h"
#include <string.h>
#include "padicon_art.h"                    /* the bubbles' pixels, shared with the launcher's Controllers tab */

int host_pad_connected(int i);
extern int rt_human[4];
int rt_pads_forced = -1;                    /* --pads: the gamepads taken as plugged in (bit k = pad k + 1), tests */
void f_089E0CF4(Cpu *c);
void f_089E1618(Cpu *c);

#define PAGES      0x08B0C334u
#define TEXT_TEXTURES 0x08A05080u
#define OUR_PAGE   0x3D
#define LAYER      22
#define TEX_W      128
#define TEX_H      64                       /* (a power of two: at 48 the bubbles were read at 3/4 of their place) */
#define BUB        16                       /* a bubble: 13 across, its outline and shadow (u = BUB * k, v 0): PLAYER CONFIG */
#define SMALL      PADICON_SMALL            /* a small bubble: 9 across, its outline and shadow (u = SMALL * k, v SMALL_V): the MODE MENU */
#define SMALL_V    32
#define BADGE_W    50                       /* a timing badge: the box, its frame and shadow (v 16; u 0 ORIGINAL, 64 SMOOTH) */
#define BADGE_H    14
#define BADGE_V    16
/* Drawn on the game's own pixel grid, the text pass's 384 x 224 (stretched to the 480 x 272 screen),
 * one texel a screen pixel like the rest of the menu. */
#define EDGE       2                        /* from the bar's ends */
#define BAR_Y      13                       /* the menu bar is 12 - 28: centred in it */

/* capitals, 7 high, for ORIGINAL and SMOOTH */
static const struct { char ch; const char *row[7]; } letters[] = {
    { 'O', { ".###.", "#...#", "#...#", "#...#", "#...#", "#...#", ".###." } },
    { 'R', { "####.", "#...#", "#...#", "####.", "#.#..", "#..#.", "#...#" } },
    { 'I', { "###", ".#.", ".#.", ".#.", ".#.", ".#.", "###" } },
    { 'G', { ".###.", "#...#", "#....", "#.###", "#...#", "#...#", ".###." } },
    { 'N', { "#...#", "##..#", "#.#.#", "#.#.#", "#.#.#", "#..##", "#...#" } },
    { 'A', { ".###.", "#...#", "#...#", "#####", "#...#", "#...#", "#...#" } },
    { 'L', { "#....", "#....", "#....", "#....", "#....", "#....", "#####" } },
    { 'S', { ".####", "#....", "#....", ".###.", "....#", "....#", "####." } },
    { 'M', { "#...#", "##.##", "#.#.#", "#.#.#", "#...#", "#...#", "#...#" } },
    { 'T', { "#####", "..#..", "..#..", "..#..", "..#..", "..#..", "..#.." } },
    { 'H', { "#...#", "#...#", "#...#", "#####", "#...#", "#...#", "#...#" } },
    /* (for the words in a translation: ORIGINALE / FLUIDO and the like) */
    { 'E', { "#####", "#....", "#....", "####.", "#....", "#....", "#####" } },
    { 'F', { "#####", "#....", "#....", "####.", "#....", "#....", "#...." } },
    { 'U', { "#...#", "#...#", "#...#", "#...#", "#...#", "#...#", ".###." } },
    { 'D', { "####.", "#...#", "#...#", "#...#", "#...#", "#...#", "####." } },
    { 'C', { ".###.", "#...#", "#....", "#....", "#....", "#...#", ".###." } },
    { 'P', { "####.", "#...#", "#...#", "####.", "#....", "#....", "#...." } },
    { 'B', { "####.", "#...#", "#...#", "####.", "#...#", "#...#", "####." } },
    { 'V', { "#...#", "#...#", "#...#", "#...#", "#...#", ".#.#.", "..#.." } },
    { 'K', { "#...#", "#..#.", "#.#..", "##...", "#.#..", "#..#.", "#...#" } },
    { 'Z', { "#####", "....#", "...#.", "..#..", ".#...", "#....", "#####" } },
    { 'Y', { "#...#", "#...#", ".#.#.", "..#..", "..#..", "..#..", "..#.." } },
    { 'W', { "#...#", "#...#", "#...#", "#.#.#", "#.#.#", "##.##", "#...#" } },
    { ' ', { "..", "..", "..", "..", "..", "..", ".." } },
};
/* per timing (0 ORIGINAL, 1 SMOOTH): text outline, box */
static const uint32_t badge_colours[2][2] = {
    { 0x3A0000, 0xC01818 },                 /* ORIGINAL: red */
    { 0x00103A, 0x1840C0 },                 /* SMOOTH: blue */
};
#define LIGHT 0xF7F7E7                      /* the outline round each, like the boxes' frame */
#define WHITE 0xFFFFFF
#define SET   (1u << 24)                    /* a pixel that is drawn (black is SET alone) */

static uint16_t c5551(uint32_t rgb) { return (uint16_t)(0x8000 | ((rgb >> 19) & 31) | (((rgb >> 11) & 31) << 5) | (((rgb >> 3) & 31) << 10)); }

/* a W x H picture, built up in layers */
#define PW 64
#define PH 16
typedef struct { uint32_t px[PH][PW]; } Pic;
static int near_set(const Pic *p, int y, int x, int diagonals) {
    for (int dy = -1; dy <= 1; dy++) for (int dx = -1; dx <= 1; dx++) {
        if (!(dx || dy) || (!diagonals && dx && dy)) continue;
        int yy = y + dy, xx = x + dx;
        if (yy >= 0 && yy < PH && xx >= 0 && xx < PW && p->px[yy][xx]) return 1;
    }
    return 0;
}
/* ink (1 where set) at x, y in `fill`, with a one-pixel outline in `edge` all round */
static void ink(Pic *p, const uint8_t m[PH][PW], int x0, int y0, uint32_t fill, uint32_t edge) {
    Pic tmp; memset(&tmp, 0, sizeof tmp);
    for (int y = 0; y < PH; y++) for (int x = 0; x < PW; x++) if (m[y][x]) tmp.px[y][x] = 1;
    for (int y = 0; y < PH; y++) for (int x = 0; x < PW; x++) {
        int yy = y0 + y - 1, xx = x0 + x - 1;
        if (yy < 0 || yy >= PH || xx < 0 || xx >= PW) continue;
        if (tmp.px[y][x]) p->px[yy][xx] = fill | SET;
        else if (near_set(&tmp, y, x, 1)) p->px[yy][xx] = edge | SET;
    }
}
/* the light outline round what is drawn, then the black shadow down and right */
static void frame_and_shadow(Pic *p) {
    Pic out = *p;
    for (int y = 0; y < PH; y++) for (int x = 0; x < PW; x++) if (!p->px[y][x] && near_set(p, y, x, 0)) out.px[y][x] = LIGHT | SET;
    for (int y = PH - 1; y >= 1; y--) for (int x = PW - 1; x >= 1; x--)
        if (!out.px[y][x] && out.px[y - 1][x - 1] && out.px[y - 1][x - 1] != SET) out.px[y][x] = SET;
    *p = out;
}
static void put(uint32_t m, const Pic *p, int u, int v, int w, int h) {
    for (int y = 0; y < h; y++) for (int x = 0; x < w; x++)
        WH(m + (uint32_t)(((v + y) * TEX_W + u + x) * 2), p->px[y][x] ? c5551(p->px[y][x] & 0xFFFFFF) : 0);
}
static int glyph(char ch) { for (size_t i = 0; i < sizeof letters / sizeof *letters; i++) if (letters[i].ch == ch) return (int)i; return -1; }
static int text_width(const char *t) {
    int w = 0;
    for (; *t; t++) { int g = glyph(*t); if (g >= 0) w += (int)strlen(letters[g].row[0]) + (t[1] ? 1 : 0); }
    return w;
}

static uint32_t tex, desc, list, prim;
const char *translations_text_of(const char *english);   /* translations.c: the language's words for it */
int translations_generation(void);
static int badge_w[2] = { BADGE_W, BADGE_W }, badge_generation = -1;
/* the badges: a box (BADGE_W, or wider for a longer word, up to its 64-texel slot) 11 high at 1, 1, the
   word centred in it, in the language chosen (SCREEN SETTING's FRAME TIMING words) */
static void badges(uint32_t m) {
    static uint8_t mask[PH][PW];
    badge_generation = translations_generation();
    for (int t = 0; t < 2; t++) {
        const char *word = translations_text_of(t ? "SMOOTH" : "ORIGINAL");
        int bw = text_width(word) + 7;
        if (bw < BADGE_W) bw = BADGE_W;
        if (bw > 62) bw = 62;
        badge_w[t] = bw;
        Pic p; memset(&p, 0, sizeof p);
        for (int y = 0; y < 11; y++) for (int x = 0; x < bw - 3; x++) p.px[y + 1][x + 1] = badge_colours[t][1] | SET;
        memset(mask, 0, sizeof mask);
        int x = 1;
        for (const char *ch = word; *ch; ch++) {
            int g = glyph(*ch); if (g < 0) continue;
            int w = (int)strlen(letters[g].row[0]);
            for (int y = 0; y < 7; y++) for (int i = 0; i < w && x + i < PW; i++) mask[y + 1][x + i] = letters[g].row[y][i] == '#';
            x += w + 1;
        }
        int tx = 1 + (bw - 3 - text_width(word)) / 2;
        ink(&p, (const uint8_t (*)[PW])mask, tx, 3, WHITE, badge_colours[t][0]);
        frame_and_shadow(&p);
        for (int y = 0; y < BADGE_H; y++) for (int i = 0; i < 64; i++) WH(m + (uint32_t)(((BADGE_V + y) * TEX_W + 64 * t + i) * 2), 0);
        put(m, &p, 64 * t, BADGE_V, bw, BADGE_H);
    }
}
static int build(void) {
    if (tex) return 1;
    uint32_t m = rt_alloc_ext(TEX_W * TEX_H * 2 + 0x100, 256, "pad icons");
    if (!m) return 0;
    memset(HOST(m), 0, TEX_W * TEX_H * 2);
    for (int k = 0; k < PADICON_PLAYERS; k++) {   /* the bubbles (padicon_art.h: the number one right of centre since 0.50.1, the maintainer's eye) */
        uint32_t b[PADICON_SIZE][PADICON_SIZE];
        padicon_bubble(k, b);
        Pic p; memset(&p, 0, sizeof p);
        for (int y = 0; y < BUB; y++) for (int x = 0; x < BUB; x++) p.px[y][x] = b[y][x];
        put(m, &p, BUB * k, 0, BUB, BUB);
        padicon_small(k, b);
        memset(&p, 0, sizeof p);
        for (int y = 0; y < SMALL; y++) for (int x = 0; x < SMALL; x++) p.px[y][x] = b[y][x];
        put(m, &p, SMALL * k, SMALL_V, SMALL, SMALL);
    }
    badges(m);
    tex = m;
    desc = m + TEX_W * TEX_H * 2;
    list = desc + 0x48; prim = list + 0x18;
    memcpy(HOST(desc), HOST(RW(PAGES + 0x14)), 0x44);   /* like page 0's (16-bit 5551) */
    WW(desc, OUR_PAGE); WW(desc + 4, 0); WW(desc + 0x18, 0x01000000); WW(desc + 0x24, TEX_W); WW(desc + 0x28, TEX_H);
    uint32_t d0 = RW(TEXT_TEXTURES);
    WW(list + 8, RW(d0)); WW(list + 12, RW(d0 + 4)); WW(list + 16, OUR_PAGE);
    WW(list, list + 8); WW(list + 4, 1);
    return 1;
}

static int plugged(int k) {
    if (rt_pads_forced >= 0) return (rt_pads_forced >> k) & 1;
    if (k >= 1 && k <= 3 && rt_human[k] >= 0) return rt_human[k];
    return host_pad_connected(k);
}

static uint64_t menu_frame = ~0ull;
/* around the MODE MENU running state (0x0888C5B0, src/core/task/mode_menu.c: SFA_FUNC_WRAPPED) */
void pacing_decide(const char *where);      /* pacing.c: FRAME TIMING AUTO chooses only here and on leaving SCREEN SETTING */
int padicons_mode_menu(Cpu *c, uint32_t a0, int after) {
    if (after) return 0;
    { void hooks_menu_frame(void); hooks_menu_frame(); }   /* hooks.c: every pad has the menu (0.332.0) */
    { void exsetting_mode_menu(Cpu *c, uint32_t g); if (FEATURE(MENUS)) exsetting_mode_menu(c, a0); }   /* VIRTUAL PSPS off: NETWORK greyed, not chosen */
    { void exmodemenu_menu_running(Cpu *c, uint32_t g); if (FEATURE(EXTRA_MODES)) exmodemenu_menu_running(c, a0); }   /* the EX. MODE MENU page (left / right past the tiles) */
    uint64_t now = rt_vblank_count();
    if (menu_frame == ~0ull || now - menu_frame > 2) pacing_decide("the MODE MENU");   /* it has just opened (the first time, or coming back) */
    menu_frame = now;
    return 0;
}

static uint32_t fbits(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
static float ffrom(uint32_t u) { float f; memcpy(&f, &u, 4); return f; }

#define DIM 0xFF505050u                     /* a pad not plugged in: its bubble's colours a third as bright (vertex colour, ABGR) */
static void quad(Cpu *c, int x0, int y0, int u0, int v0, int w, int h, uint32_t tint) {
    uint32_t xy = prim + 0x10, col = xy + 0x10, uv = col + 0x10;
    int x1 = x0 + w, y1 = y0 + h, u1 = u0 + w, v1 = v0 + h;
    WH(xy + 0, x0); WH(xy + 2, y0); WH(xy + 4, x1); WH(xy + 6, y0); WH(xy + 8, x1); WH(xy + 0xA, y1); WH(xy + 0xC, x0); WH(xy + 0xE, y1);
    for (int i = 0; i < 4; i++) WW(col + 4u * (uint32_t)i, tint);
    WH(uv + 0, u0); WH(uv + 2, v0); WH(uv + 4, u1); WH(uv + 6, v0); WH(uv + 8, u1); WH(uv + 0xA, v1); WH(uv + 0xC, u0); WH(uv + 0xE, v1);
    WW(prim, xy); WW(prim + 4, col); WW(prim + 8, uv); WW(prim + 0xC, 4);
    c->r[4] = prim; c->r[5] = 4; c->r[6] = 0x80000060u; c->f[12] = fbits(LAYER);
    c->r[31] = 0x0880B0E8; f_089E1618(c);
}

/* Bubbles asked for this frame, drawn at the end of the text pass: x, y the top left of the tile in the
   text pass's units (384 x 224), one texel a pixel.
     padicons_bubble   a big one (13 across): PLAYER CONFIG's pages and its row of pads (exsetting.c), as standard
     padicons_mark     a small one (9 across): PAD ICONS, the pad that has to choose, left of the choice (0.335.0) */
#define QUEUED 16
static struct { int pad, x, y, small, dim; } queued[QUEUED];
static int nqueued;
static uint64_t queued_frame = ~0ull;
static void ask(int pad, int x, int y, int small, int dim) {
    if (pad < 0 || pad >= PADICON_PLAYERS) return;
    uint64_t now = rt_vblank_count();
    if (queued_frame != now) { queued_frame = now; nqueued = 0; }   /* (a frame's asks: the last frame's are gone) */
    if (nqueued < QUEUED) { queued[nqueued].pad = pad; queued[nqueued].x = x; queued[nqueued].y = y; queued[nqueued].small = small; queued[nqueued].dim = dim; nqueued++; }
}
void padicons_bubble(int pad, int x, int y) { ask(pad, x, y, 0, 0); }
void padicons_mark(int pad, int x, int y) { if (FEATURE(PAD_ICONS)) ask(pad, x, y, 1, 0); }
/* PLAYER CONFIG's first row (0.335.0, as standard): the eight pads' bubbles side by side from x, y, those
   plugged in lit, the others dimmed (as the launcher's Inputs tab shows them) */
void padicons_row(int x, int y) { for (int k = 0; k < PADICON_PLAYERS; k++) ask(k, x + BUB * k, y, 0, !plugged(k)); }
/* ---------------------------------------------------------------- PAD ICONS: who has to choose (0.335.0)
 * Dan, 9 Dec: a static small bubble of the pad that has to make the choice, left of the choice being made,
 * moving on to the next as each is made; not on the character grid.
 *
 * Survival / Free Battle / Training / World Tour's select (src/core/select/battle_select.c): each box's
 * rows are text in the box font (font 3, 12 apart, its letters rows 2 - 11 of the line), at places from
 * the game's table (BOX_PLACES). A box chooses one row at a time, by its state (+4) with its choose step
 * (+5 = 1): 2 MODE (the style), 3 ISM, 6 the difficulty (Free Battle), 7 SPEED (one box for both), 8 the
 * stage; and the Anthology's TYPE before MODE (anthology_select.c). The pad is the one whose buttons the
 * box reads (hooks.c, hooks_box_decider). The bubble goes just left of the value (the game's highlight
 * starts 2 left of it), or of SPEED: / STAGE: where the value follows its label on the line. */
#define GAME_       0x08E75910u
#define FIGHTER_(k) (0x092E3EA0u + 0x498u * (uint32_t)(k))
#define BOX_PLACES  0x08A2B4C4u               /* s16 x, y: by side (36 bytes each): heading, then rows */
#define MARK_DX     (-14)                     /* the bubble's tile (12) left of the value, its disc 4 clear of it */
#define MARK_DY     2                         /* its disc (rows 1 - 9) on the letters (rows 2 - 11) */
#define LINE_DX     (-16)                     /* before a whole line (SPEED:, STAGE:): 4 px clear of its highlight */
#define DIFF_DX     (-19)                     /* DIFF's highlight starts 3 further left: 4 px clear of it too */
#define DIFF_DY     0                         /* (DIFF's 8-high letters: 2 higher than the rows') */
#define SPEED_DY    (-1)                      /* (centred on SPEED:'s letters) */
#define STAGE_DY    1                         /* (the stage's line is the screen's last: its shadow kept on) */
#define GAUGE_DX    0                         /* GAUGE RESET's value: as MODE's */
#define GAUGE_DY    0
#define F_GAUGE_RESET 441                     /* s8: 0 OFF, 1 ON (battle_select.c's choice of two, 0x088A44B8) */
int hooks_box_decider(uint32_t f);
int anthology_bselect_type_choosing(uint32_t me);
int anthology_bselect_guard_row(uint32_t me);
int freeplus_assist_choosing(uint32_t me, int *x, int *y);   /* freeplus.c: its ASSIST being chosen, the value's place */
void f_088A4EB4(Cpu *c);                    /* battle_select.c: (fighter) its box is on the right */
static int box_right(Cpu *c, uint32_t me) {
    uint32_t keep[8], ra = c->r[31], v0 = c->r[2]; memcpy(keep, &c->r[4], sizeof keep);
    c->r[4] = me; f_088A4EB4(c);
    int r = (int)(c->r[2] & 0xFF);
    memcpy(&c->r[4], keep, sizeof keep); c->r[31] = ra; c->r[2] = v0;
    return r;
}
static int16_t place(uint32_t at) { return (int16_t)RH(at); }
static int battle_select_up(void) {         /* screen 1 run by 0x088A0664 (fight.c's screen_1), its frame step */
    int8_t mode = (int8_t)RB(GAME_ + 114);
    if (RH(GAME_ + 2) != 1 || RH(GAME_ + 4) != 2) return 0;
    return mode == 2 || mode == 3 || mode == 6 || mode == 7 || mode == 13 || mode == 14 || mode == 16 || mode == 19;
}
static void battle_select_marks(Cpu *c) {
    int speed_done = 0;
    for (int i = 0; i < 4; i++) {
        uint32_t me = FIGHTER_(i);
        if (!RB(me)) continue;
        int state = RB(me + 4), step = RB(me + 5), x, y;
        int slot = (int8_t)RB(me + 337);
        uint32_t mode_at = BOX_PLACES + (uint32_t)((slot * 2 + 18) * 4);
        if (state == 2 && step == 0 && FEATURE(ANTHOLOGY) && anthology_bselect_type_choosing(me)) {   /* TYPE, over MODE */
            x = place(mode_at + 4); y = place(mode_at + 6) - 24;
        } else if (state == 3 && step == 0 && FEATURE(EXTRA_MODES) && freeplus_assist_choosing(me, &x, &y)) {   /* FREE BATTLE+'s ASSIST, before the ISM */
        } else if (step != 1) continue;
        else if (state == 2) { x = place(mode_at + 4); y = place(mode_at + 6); }   /* MODE */
        else if (state == 3) {                                                    /* ISM (or MANUAL / AUTO) */
            uint32_t row = BOX_PLACES + (uint32_t)box_right(c, me) * 36u + 4u;
            x = FEATURE(ANTHOLOGY) && anthology_bselect_guard_row(me) ? place(mode_at + 4) : place(row + 4);
            y = place(row + 6);
        } else if (state == 5) {                                                  /* GAUGE RESET (TEAM, mode 6): left of its value, OFF or ON */
            uint32_t at = BOX_PLACES + (box_right(c, me) ? 0xB0u : 0xA0u);         /* (box_team: GAUGE, RESET, then the value at + 8 / + 12 by it) */
            at += (int8_t)RB(me + F_GAUGE_RESET) ? 12u : 8u;
            x = place(at) + GAUGE_DX; y = place(at + 2) + GAUGE_DY;
        } else if (state == 6) {                                                  /* the difficulty: before DIFF (its value 16 after the word: too tight) */
            uint32_t at = BOX_PLACES + (uint32_t)box_right(c, me) * 4u + 152u;
            x = place(at) + DIFF_DX - MARK_DX; y = place(at + 2) + DIFF_DY - MARK_DY;
        } else if (state == 7) {                                                  /* SPEED: (one line) */
            if (speed_done++) continue;
            x = 0x78 + LINE_DX - MARK_DX; y = 0xC2 + SPEED_DY;
        } else if (state == 8) { x = 0x72 + LINE_DX - MARK_DX; y = 0xD2 + STAGE_DY - MARK_DY; }   /* STAGE: */
        else continue;
        padicons_mark(hooks_box_decider(me), x + MARK_DX, y + MARK_DY);
    }
}

/* ---------------------------------------------------------------- PAD ICONS: under each player's box (0.335.0)
 * Dan, 10 Dec: on the same selects, a small bubble centred under each player's box (the portrait of the
 * character that player chooses, not the grid): the starter's always, another player's only once a pad
 * has joined it (never a computer's, never while it says JOIN). The boxes are the game's display tasks
 * (src/core/select/battle_display.c), placed by mode and layout: Survival's, Training's, World Tour's and
 * Free Battle's portrait (0x088A781C, which 0), TEAM's column of team-size pictures and members (0x088A7A4C:
 * the lowest drawn), the Dramatic kinds' portraits (0x088A8174). Each run that draws records its box's
 * place for its player, this frame; the bubble goes under the lowest. A task's x is the centre of its box
 * in the text pass's units, its y counts up: the box's centre is 240 - y, its bottom edge BOX_HALF below. */
#define T_PLAYER    92                        /* (a display task: its player, a fighter) */
#define T_WHICH     10
#define T_X         18
#define T_Y         22
#define BOX_TOP     240                       /* a task's y to the text pass's: 240 - y, the box's centre */
#define BOX_HALF    11                        /* the box's bottom edge below its centre */
#define DBOX_HALF   16                        /* the Dramatic kinds' taller boxes (Dramatic, FREE BATTLE+ 2X DRAMATIC): 4 lower, then 1 more (Dan, 10 Dec) */
#define UNDER_DX    (-5)                      /* the tile's left to its disc's centre */
#define UNDER_DY    2                         /* the disc's outline 2 below the box's frame */
extern uint64_t decomp_calls_088215C4;      /* (object_draw, src/core/object/frame.c: counted) */
static struct { int x, bottom; uint64_t frame; } box_at[4];
static uint64_t drawn_before;
static void box_seen(uint32_t task, int half) {
    uint32_t p = RW(task + T_PLAYER);
    if (decomp_calls_088215C4 == drawn_before) return;   /* (not drawn this frame) */
    if (p < FIGHTER_(0) || (p - FIGHTER_(0)) % 0x498u || (p - FIGHTER_(0)) / 0x498u > 3) return;
    int i = (int)((p - FIGHTER_(0)) / 0x498u), x = (int16_t)RH(task + T_X), bottom = BOX_TOP - (int16_t)RH(task + T_Y) + half;
    uint64_t now = rt_vblank_count();
    if (box_at[i].frame == now && box_at[i].bottom >= bottom) return;
    box_at[i].x = x; box_at[i].bottom = bottom; box_at[i].frame = now;
}
/* around the portraits' runs (src/core/select/battle_display.c): before, the draws so far; after, the box if it drew */
int padicons_portrait(Cpu *c, uint32_t task, int after) {   /* (drawn or not: its place is the box's) */
    (void)c;
    if (!after) return 0;
    drawn_before = decomp_calls_088215C4 - 1;
    if (RB(task + T_WHICH) == 0) box_seen(task, BOX_HALF);   /* (which 1: the picture over it) */
    return 0;
}
int padicons_member(Cpu *c, uint32_t task, int after) {
    (void)c;
    if (!after) { drawn_before = decomp_calls_088215C4; return 0; }
    box_seen(task, BOX_HALF);
    return 0;
}
int padicons_dportrait(Cpu *c, uint32_t task, int after) {  /* (drawn or not, as above) */
    (void)c;
    if (!after) return 0;
    drawn_before = decomp_calls_088215C4 - 1;
    box_seen(task, DBOX_HALF);
    return 0;
}
/* a box a player chooses for: the starter's (its slot present, not the computer's) or one a pad has joined */
int hooks_pad_of(uint32_t f);
int freeplus_box_joined(uint32_t f);
static int box_played(uint32_t me) {
    int fp = FEATURE(EXTRA_MODES) ? freeplus_box_joined(me) : -2;   /* FREE BATTLE+: its own pads, not the game's slots (Dan, 10 Dec) */
    if (fp != -2) return fp;
    if (hooks_pad_of(me) >= 0) return 1;
    int slot = (int8_t)RB(me + 337);
    return slot >= 0 && slot < 3 && ((RB(GAME_ + 0x35) >> slot) & 1) && !RB(me + 0x175);
}
int selectscreen_box_place(int i, int *x, int *y);
int hooks_join_kind(void);                  /* hooks.c: JK_DRAMATIC 5, JK_RDRAMATIC 6 */   /* (a joined box with no portrait in it yet: WAIT) */
static void box_marks(void) {
    uint64_t now = rt_vblank_count();
    for (int i = 0; i < 4; i++) {
        uint32_t me = FIGHTER_(i);
        if (!RB(me) || !box_played(me)) continue;
        int x, bottom;
        if (now - box_at[i].frame <= 1) { x = box_at[i].x; bottom = box_at[i].bottom; }
        else if (selectscreen_box_place(i, &x, &bottom)) bottom += hooks_join_kind() >= 5 ? DBOX_HALF : BOX_HALF;   /* (5, 6: the Dramatic kinds' taller boxes) */
        else continue;
        padicons_mark(hooks_box_decider(me), x + UNDER_DX, bottom + UNDER_DY);
    }
}

int pacing_given(void);                     /* pacing.c: 1 SMOOTH, 0 ORIGINAL */
/* selectscreen.c, at the end of the text pass: the MODE MENU's timing badge, and the bubbles asked for */
void padicons_draw(Cpu *c) {
    uint64_t now = rt_vblank_count();
    if (FEATURE(PAD_ICONS) && battle_select_up()) { battle_select_marks(c); box_marks(); }
    int menu = menu_frame != ~0ull && now - menu_frame <= 2;
    int n = queued_frame != ~0ull && now - queued_frame <= 1 ? nqueued : 0;
    if (!menu && !n) return;
    if (!build()) return;
    uint32_t keep_r[32], keep_f12 = c->f[12]; memcpy(keep_r, c->r, sizeof keep_r);
    uint32_t e = PAGES + 0x18u * OUR_PAGE, keep_page[6];
    for (int i = 0; i < 6; i++) keep_page[i] = RW(e + 4u * (uint32_t)i);
    WW(e, tex); WW(e + 4, tex); WW(e + 8, 0); WW(e + 0xC, 0); WW(e + 0x10, 0x80000000u); WW(e + 0x14, desc);
    c->r[4] = list; c->r[31] = 0x0880B0E8; f_089E0CF4(c);
    float sx = ffrom(RW(0x08E759E8)), sy = ffrom(RW(0x08E759EC)), ox = ffrom(RW(0x08E75A04)), oy = ffrom(RW(0x08E75A0C));
    for (int q = 0; q < n; q++) {           /* the bubbles, their texels on the text's pixel grid */
        int k = queued[q].pad, x = (int)(queued[q].x * sx + ox + 0.5f), y = (int)(queued[q].y * sy + oy + 0.5f);
        uint32_t tint = queued[q].dim ? DIM : 0xFFFFFFFFu;
        if (queued[q].small) quad(c, x, y, SMALL * k, SMALL_V, SMALL, SMALL, tint);
        else quad(c, x, y, BUB * k, 0, BUB, BUB, tint);
    }
    if (menu) {                             /* the timing badge at the bar's right end, with any extension (0.335.0: no longer a flag's) */
        float mid = BAR_Y * sy + oy - 0.5f; /* the bar's middle, on screen (as the old 15-high pad icons) */
        /* 0.50.1: the bar fills screen rows 5 - 23 (middle 14); the badge's box (rows 1 - 11) is centred on it.
           (The pad bubbles left the bar in 0.335.0: PLAYER CONFIG has them, and PAD ICONS by each choice.) */
        int t = pacing_given() ? 1 : 0;
        if (badge_generation != translations_generation()) badges(tex);   /* (the language changed) */
        quad(c, (int)((384 - EDGE) * sx + ox + 0.5f) - badge_w[t], (int)(mid - 7.5f + 0.5f), 64 * t, BADGE_V, badge_w[t], BADGE_H, 0xFFFFFFFFu);
    }
    c->r[4] = TEXT_TEXTURES; c->r[31] = 0x0880B0E8; f_089E0CF4(c);
    for (int i = 0; i < 6; i++) WW(e + 4u * (uint32_t)i, keep_page[i]);
    memcpy(c->r, keep_r, sizeof keep_r); c->f[12] = keep_f12;
}
