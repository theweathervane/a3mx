/* EX. MODE MENU (EX. SETTING > EX. MODES > EXTRA MODES, off by default; 0.276.0): a second page of the MODE
 * MENU for the project's own modes: ARCADE MODE+ (arcadeplus.c: ARCADE MODE on the arcade's 12-stage ladder),
 * FREE BATTLE+ (freeplus.c), 2X DRAMATIC BATTLE (twox.c: your pair against an enemy pair; the notes in
 * C:\_Notes\feature-2x-dramatic.md) and 2XVARIABLE BATTLE (twovar.c). A tile can still be greyed (not
 * ready: can't be chosen, as NETWORK is with VIRTUAL PSPS off).
 *
 * Left / right past the tiles turn the page (Dan, 4 Dec: L and R did, which took L + R + START, the game's
 * mode variants, off the MODE MENU): right from the MODE MENU's last column or left from its first goes to
 * the EX. page, and left / right there goes back, to the last column or the first, on the row the cursor
 * left (a fresh press only: a held direction moving the cursor along never turns the page). A purple arrow
 * on each side of the tiles says so, on both pages (menulist.c's arrows). L and R are the game's again, so
 * L + R + START on an EX. tile is its mode's variant (on 2X DRAMATIC BATTLE: R.DRAMATIC's second ladder,
 * twox.c). On the EX. page:
 *   - the background is the MODE MENU's own;
 *   - the title is EX. MODE MENU: in English the game's MODE and MENU letters (texture page 0x30, drawn
 *     there on their side) with an EX. made to match; in a translation, text as the MODE MENU's title is
 *     then (translations_menu.c): EX. and the language's MODE MENU, in font 2;
 *   - the game's tiles, title and bottom-bar picture are moved out of sight (y + 0x4000); our tiles are
 *     the game's own tile pieces at the same places showing our picture instead (texture page 0x34, free
 *     on the MODE MENU), so they sit and light up as ARCADE MODE does. A tile is made by tiles_make: a
 *     purple-to-dark-blue gradient with its name (mode_menu_tiles.<name>) in the language, and greyed. It
 *     is ours in every language: EX. DISPLAY's ORIGINAL TILES doesn't touch it (there is no game tile);
 *   - the bottom bar's two lines are the tile's description (mode_menu.<name>_1 / _2), drawn by
 *     translations_menu.c as the MODE MENU's are, in the box a row taller (exmodemenu_description);
 *   - the cursor moves over our tiles as the MODE MENU's over its own (a tile's place is column * 5 + row,
 *     ExTile.place; 0.338.0, Dan 12 Dec: ARCADE MODE+ and FREE BATTLE+ under it in the first column, 2X
 *     DRAMATIC BATTLE and 2XVARIABLE BATTLE under it in the second; left and right turn
 *     the page only past the tiles); Cross / START
 *     on a greyed tile is the game's no (its sound 0x2F), nothing starts; on another, the tile's mode
 *     (ExTile.mode) is put in GAME + 0x72 that same frame, so the MODE MENU's own Cross / START starts it
 *     (until then GAME + 0x72 holds the mode of the cursor's place, which is what lights our tile piece and
 *     keeps any other mode's description off our page); Circle goes back.
 *
 * Runs before the MODE MENU's running state (padicons_mode_menu, around 0x0888C5B0) and draws after the
 * text pass (selectscreen.c), as textured quads through the game's 2D library like padicons.c: our
 * 16-bit texture on page 0x3C only while drawing, layer 22. A tile more is a row more in ex_tiles. */
#include "rt.h"
#include "ext_features.h"
#include "menulist.h"
#include <string.h>
#include <stdio.h>

void f_089E0CF4(Cpu *c);                    /* 2D: texture list */
void f_089E1618(Cpu *c);                    /* 2D: draw (prim, count, flags; f12 layer) */
void f_0887C4CC(Cpu *c);                    /* sound effect (0, id, volume) */
void f_0880A6CC(Cpu *c);                    /* (text, font, x, y, look): a text shown */
#define RT_H 56                             /* tiles.c's tile buffers */
#define RT_W 176
void tiles_make(uint16_t out[RT_H][RT_W], int w, int h, uint16_t from, uint16_t to, const char *text,
                uint16_t fill, int style, uint16_t icons[RT_H][RT_W], int icons_h);
int tiles_font(void);
const char *translations_id(const char *id);
const char *translations_text_of(const char *english);
int translations_generation(void);

#define GAME          0x08E75910u
#define G_MODE        0x72                  /* s8: the mode chosen */
#define PADS          0x08E75BA0u           /* 44 bytes a slot: +4 held, +12 pressed (while held, as the game reads it) */
#define MODE_CURSOR   0x08B02711u           /* s8: the MODE MENU's cursor, column * 5 + row */
#define MENU_MODES    0x08A26C68u           /* u8[15]: the mode at each cursor place */
#define MODE_MENU_TEXT 0x08A01054u          /* the game's MODE MENU text (translations_menu.c draws it as the title) */
#define PAGES         0x08B0C334u
#define TEXT_TEXTURES 0x08A05080u
#define OUR_PAGE      0x3C
#define LAYER         22
#define TITLE_PAGE    0x30                  /* MODE and MENU, on their side at u 180 / 200, v 0 - 173 */

#define B_RIGHT   0x0001u
#define B_LEFT    0x0002u
#define B_DOWN    0x0004u
#define B_UP      0x0008u
#define B_CANCEL  0x0100u
#define B_CONFIRM 0x8080u
#define B_DIRS    (B_RIGHT | B_LEFT | B_DOWN | B_UP)
#define SND_CURSOR 0x38
#define SND_PAGE   0x38
#define SND_NO     0x2F

/* places on the text's 384 x 224 grid */
#define TITLE_Y     7.0f                    /* MODE MENU's letters: 77 x 11.5 */
#define TITLE_H     11.5f
#define WORD_GRID_W 77.0f
#define ARROW_LX    3                       /* the arrows: at the 4:3 picture's sides, half-way down the tiles */
#define ARROW_RX    374
#define ARROW_MID_Y 103

/* ---------------------------------------------------------------- our modes */
typedef struct {
    const char *name;                       /* ids mode_menu_tiles.<name> and mode_menu.<name>_1 / _2 */
    const char *english;                    /* the tile's name without strings.txt */
    int greyed;                             /* not ready: greyed, can't be chosen */
    int mode;                               /* the game's mode Cross / START starts (GAME + 0x72) */
    void (*begin)(void);                    /* ours, set up before the game starts it */
    int place;                              /* where it sits, as the MODE MENU's cursor counts: column * 5 + row */
} ExTile;
void twox_begin(void); void twox_end(void);  /* twox.c: 2X DRAMATIC BATTLE */
void freeplus_begin(void); void freeplus_end(void);   /* freeplus.c: FREE BATTLE+ */
void twovar_begin(void); void twovar_end(void);       /* twovar.c: 2XVARIABLE BATTLE */
void arcadeplus_begin(void); void arcadeplus_end(void); /* arcadeplus.c: ARCADE MODE+ */
#define MODE_ARCADE 0
#define MODE_DRAMATIC 8
#define MODE_FREE_BATTLE 16
#define MODE_VARIABLE 15
#define ROWS 5
#define PLACE(column, row) ((column) * ROWS + (row))
static const ExTile ex_tiles[] = {
    { "arcade_plus", "ARCADE MODE+", 0, MODE_ARCADE, arcadeplus_begin, PLACE(0, 0) },
    { "free_battle_plus", "FREE BATTLE+", 0, MODE_FREE_BATTLE, freeplus_begin, PLACE(0, 1) },
    { "two_x_dramatic", "2X DRAMATIC BATTLE", 0, MODE_DRAMATIC, twox_begin, PLACE(1, 0) },
    { "two_x_variable", "2XVARIABLE BATTLE", 0, MODE_VARIABLE, twovar_begin, PLACE(1, 1) },
};
#define N_TILES ((int)(sizeof ex_tiles / sizeof *ex_tiles))
/* the tile at a place, or -1 */
static int tile_at(int place) {
    for (int k = 0; k < N_TILES; k++) if (ex_tiles[k].place == place) return k;
    return -1;
}

static int page;                            /* 0 the MODE MENU, 1 the EX. MODE MENU */
static int at;                              /* our cursor: an index into ex_tiles */
static uint64_t last_frame = ~0ull;
static uint32_t swallow;                    /* buttons the game must not see until they are let go */
static uint32_t held_before;                /* the pads' held buttons last frame: a fresh press is new in held */
static int8_t cursor_left_at = -1;          /* the MODE MENU's cursor when its page was left */
#define MODE_ON     0x09525DD0u             /* u8 by mode: 0 = off (the MODE MENU's cursor skips it) */
#define MENU_ROWS   5
#define MENU_COLS   3

/* ---------------------------------------------------------------- the pictures */
#define TEX_W 256
#define TEX_H 256                           /* (four tiles and the arrows go past 128 rows) */
#define EX_V      0                         /* EX. (ex_w x 12) */
#define MODE_V    16                        /* MODE, then MENU, the right way up (174 x 12) */
#define MENU_V    32
#define WORD_W    174
#define LETTER_H  12
#define TILE_V    48                        /* our tiles, 176 x 32, one under the other */
#define TILE_W    176
#define TILE_H    32
#define ARROW_V   (TILE_V + TILE_H * N_TILES)
static uint32_t tex, desc, list, prim, desc2;
static int built = -1, ex_w;                /* (built: the language the tiles were made in) */

static uint16_t rgb(int r, int g, int b) { return (uint16_t)(0x8000 | (r >> 3) | (g >> 3) << 5 | (b >> 3) << 10); }
static void texel(int u, int v, uint16_t p) { WH(tex + (uint32_t)((v * TEX_W + u) * 2), p); }
static uint16_t texel_at(int u, int v) { return (uint16_t)RH(tex + (uint32_t)((v * TEX_W + u) * 2)); }

/* MODE and MENU from the title page, turned the right way up (the page's u is the letters' height, top
   first; v runs from the word's end to its start) */
static int copy_words(void) {
    uint32_t pc = RW(PAGES + 0x18u * TITLE_PAGE + 4);
    if (!pc) return 0;
    for (int w = 0; w < 2; w++)
        for (int y = 0; y < LETTER_H; y++) for (int x = 0; x < WORD_W; x++)
            texel(x, (w ? MENU_V : MODE_V) + y, (uint16_t)RH(pc + (uint32_t)(((WORD_W - 1 - x) * 256 + 180 + 20 * w + y) * 2)));
    return 1;
}

/* EX. in the same lettering: MODE's E as it is, an X drawn to match it (two strokes as wide as E's, the
   colours row by row from E's), and a full stop on the bottom rows; each with the purple outline */
#define E_W 41
#define X_W 42
#define DOT_W 14
#define GAP 3
static void make_ex(void) {
    const uint16_t outline = texel_at(WORD_W - 1, MODE_V);     /* E's corner: the outline colour */
    uint16_t fill[LETTER_H];
    for (int y = 0; y < LETTER_H; y++) fill[y] = texel_at(WORD_W - E_W + 3, MODE_V + y);   /* E's upright */
    for (int y = 0; y < LETTER_H; y++) for (int x = 0; x < E_W; x++) texel(x, EX_V + y, texel_at(WORD_W - E_W + x, MODE_V + y));
    static uint8_t m[LETTER_H][X_W + DOT_W + GAP];             /* 1 fill */
    memset(m, 0, sizeof m);
    for (int y = 1; y < LETTER_H - 1; y++) {
        double t = (y - 1) / (double)(LETTER_H - 3);           /* 0 at the top row, 1 at the bottom */
        for (int s = 0; s < 2; s++) {
            double c = s ? (X_W - 1 - 8) - t * (X_W - 1 - 16) : 8 + t * (X_W - 1 - 16);   /* the stroke's middle */
            for (int x = 1; x < X_W - 1; x++) if (x >= c - 7 && x <= c + 7) m[y][x] = 1;
        }
    }
    for (int y = LETTER_H - 5; y < LETTER_H - 1; y++) for (int x = X_W + GAP + 1; x < X_W + GAP + DOT_W - 1; x++) m[y][x] = 1;
    int at0 = E_W + GAP;
    for (int y = 0; y < LETTER_H; y++) for (int x = 0; x < X_W + GAP + DOT_W; x++) {
        uint16_t p = 0;
        if (m[y][x]) p = fill[y];
        else for (int dy = -1; dy <= 1 && !p; dy++) for (int dx = -1; dx <= 1; dx++) {
            int yy = y + dy, xx = x + dx;
            if (yy >= 0 && yy < LETTER_H && xx >= 0 && xx < X_W + GAP + DOT_W && m[yy][xx]) { p = outline; break; }
        }
        texel(at0 + x, EX_V + y, p);
    }
    ex_w = at0 + X_W + GAP + DOT_W;
}

/* Each mode's tile its own gradient, top to bottom (Dan, 10 Dec: no two alike; the same in every language,
   and FREE BATTLE MODE+'s tiles for 2X DRAMATIC and 2XVARIABLE use their EX. MODE MENU tile's) */
void exmodemenu_gradient(const char *mode, uint16_t *from, uint16_t *to) {
    if (!strcmp(mode, "free_battle_plus"))    { *from = rgb(0x38, 0x80, 0xE8); *to = rgb(0x10, 0x18, 0x68); }   /* blue */
    else if (!strcmp(mode, "two_x_variable")) { *from = rgb(0xD0, 0x38, 0x48); *to = rgb(0x50, 0x08, 0x20); }   /* crimson */
    else if (!strcmp(mode, "arcade_plus"))    { *from = rgb(0xE8, 0x90, 0x20); *to = rgb(0x68, 0x18, 0x08); }   /* amber (0.338.0) */
    else                                      { *from = rgb(0x98, 0x38, 0xD8); *to = rgb(0x18, 0x18, 0x78); }   /* purple: 2X DRAMATIC */
}
/* tile k: the white frame of the game's tiles (rounded corners) round its gradient (exmodemenu_gradient), the
   name in the language in the tiles' green (tiles_make), greyed when the mode isn't ready */
static int make_tile(int k) {
    static uint16_t t[RT_H][RT_W];
    for (int y = 0; y < TILE_H; y++) for (int x = 0; x < TILE_W; x++) {
        int edge = y == 0 || y == TILE_H - 1 || x == 0 || x == TILE_W - 1;
        int corner = (y == 0 || y == TILE_H - 1) && (x == 0 || x == TILE_W - 1);
        t[y][x] = corner ? 0 : edge ? rgb(0xF8, 0xF8, 0xF8) : 0;
    }
    t[1][1] = t[1][TILE_W - 2] = t[TILE_H - 2][1] = t[TILE_H - 2][TILE_W - 2] = rgb(0xF8, 0xF8, 0xF8);
    char id[64]; snprintf(id, sizeof id, "mode_menu_tiles.%s", ex_tiles[k].name);
    const char *name = translations_id(id);
    uint16_t from, to; exmodemenu_gradient(ex_tiles[k].name, &from, &to);
    tiles_make(t, TILE_W, TILE_H, from, to, name ? name : ex_tiles[k].english,
               rgb(72, 248, 16), 0 /* TILE_ROW */, NULL, 0);
    for (int y = 0; y < TILE_H; y++) for (int x = 0; x < TILE_W; x++) {
        uint16_t p = t[y][x];
        if (ex_tiles[k].greyed && (p >> 15)) {                 /* greyed as NETWORK is (exsetting.c) */
            int l = ((p & 31) * 77 + ((p >> 5) & 31) * 150 + ((p >> 10) & 31) * 29) >> 8;
            p = (uint16_t)(0x8000 | l | l << 5 | l << 10);
        }
        texel(x, TILE_V + TILE_H * k + y, p);
    }
    return 1;
}

static int build(void) {
    int gen = translations_generation();
    if (built == gen) return 1;
    if (!tex) {
        uint32_t m = rt_alloc_ext(TEX_W * TEX_H * 2 + 0x100, 256, "EX. MODE MENU");
        if (!m) return 0;
        tex = m; desc = m + TEX_W * TEX_H * 2; list = desc + 0x48; prim = list + 0x18; desc2 = prim + 0x48;
        memcpy(HOST(desc), HOST(RW(PAGES + 0x14)), 0x44);   /* like page 0's (16-bit 5551) */
        WW(desc, OUR_PAGE); WW(desc + 4, 0); WW(desc + 0x18, 0x01000000); WW(desc + 0x24, TEX_W); WW(desc + 0x28, TEX_H);
        uint32_t d0 = RW(TEXT_TEXTURES);
        WW(list + 8, RW(d0)); WW(list + 12, RW(d0 + 4)); WW(list + 16, OUR_PAGE);
        WW(list, list + 8); WW(list + 4, 1);
    }
    memset(HOST(tex), 0, TEX_W * TEX_H * 2);
    if (!copy_words() || !tiles_font()) return 0;            /* (the MODE MENU's pages not loaded yet) */
    make_ex();
    for (int k = 0; k < N_TILES; k++) make_tile(k);
    for (int s = 0; s < 2; s++)
        for (int y = 0; y < MENU_ARROW_H; y++) for (int x = 0; x < MENU_ARROW_W; x++) texel(8 * s + x, ARROW_V + y, menu_arrow_texel(s, x, y));
    built = gen;
    return 1;
}

/* ---------------------------------------------------------------- the game's pictures out of sight */
#define PIECES      0x092E2B88u             /* the menu's pieces: 32 of 0x94 bytes, +90 in use, +91 kind (6), +92 type, +10 y */
#define PIECE_TILES 15                      /* types 0 - 14 the tiles; 15 MODE and 26 MENU */
#define SPRITES     0x09512770u             /* objects of 0xC0 bytes: +0 in use, +2 kind; 0x82 the bottom bar's words, +22 y */
#define AWAY        0x4000
static void away(uint32_t y_at, int hide) {
    int16_t y = (int16_t)RH(y_at);
    if (hide && y < AWAY / 2) WH(y_at, (uint32_t)(uint16_t)(y + AWAY));
    else if (!hide && y >= AWAY / 2) WH(y_at, (uint32_t)(uint16_t)(y - AWAY));
}
static void game_pictures(int hide) {
    for (uint32_t i = 0; i < 32; i++) {
        uint32_t o = PIECES + 0x94u * i;
        if (!RB(o + 90) || RB(o + 91) != 6) continue;
        int t = RB(o + 92);
        if ((t < PIECE_TILES && !(hide && tile_at(t) >= 0)) || t == 15 || t == 26) away(o + 10, hide);
    }
    for (uint32_t i = 0; i < 32; i++) {
        uint32_t o = SPRITES + 0xC0u * i;
        if (RB(o) && RB(o + 2) == 0x82) away(o + 22, hide);
    }
}

/* Our tiles on the game's own tile pieces (types 0 - 14, a cursor place each): the piece at place k shows our
   texture (layer 0x12's fifth page, 0x34: a texture page entry of ours while the EX. MODE MENU is up) at our tile
   k's row; put back from its description (0x08A264C0, 16 bytes a place) on the MODE MENU page. */
#define TILE_PAGE    0x34
#define TILE_PAGE_IX 4                      /* its place in layer 0x12's page list (0x30 - 0x34) */
#define TILE_DESCS   0x08A264C0u
static int tiles_page;
static int tiles_on(void) {
    uint32_t e = PAGES + 0x18u * TILE_PAGE, e3 = PAGES + 0x18u * 0x33;
    if (!tiles_page) {
        if (RW(e) != 0 || !RW(e3 + 0x14)) return 0;   /* in use by the game, or no page to copy from */
        memcpy(HOST(desc2), HOST(RW(e3 + 0x14)), 0x44);
        WW(desc2, TILE_PAGE); WW(desc2 + 0x24, TEX_W); WW(desc2 + 0x28, TEX_H);
        WW(e, tex); WW(e + 4, tex); WW(e + 8, RW(e3 + 8)); WW(e + 0xC, RW(e3 + 0xC)); WW(e + 0x10, RW(e3 + 0x10)); WW(e + 0x14, desc2);
        tiles_page = 1;
    }
    for (uint32_t i = 0; i < 32; i++) {
        uint32_t o = PIECES + 0x94u * i;
        if (!RB(o + 90) || RB(o + 91) != 6) continue;
        int k = tile_at((int)RB(o + 92));
        if (k < 0) continue;
        WW(o + 60, TILE_PAGE_IX);
        WH(o + 64, 0); WH(o + 66, TILE_W); WH(o + 76, (uint32_t)(TILE_V + TILE_H * k)); WH(o + 78, (uint32_t)(TILE_V + TILE_H * k + TILE_H));
    }
    return 1;
}
static void tiles_off(void) {
    for (uint32_t i = 0; i < 32; i++) {
        uint32_t o = PIECES + 0x94u * i;
        if (!RB(o + 90) || RB(o + 91) != 6 || RB(o + 92) >= PIECE_TILES || RW(o + 60) != TILE_PAGE_IX) continue;
        uint32_t d = TILE_DESCS + 16u * RB(o + 92);
        WW(o + 60, RW(d + 4)); WH(o + 64, RH(d + 8)); WH(o + 76, RH(d + 10)); WH(o + 66, RH(d + 12)); WH(o + 78, RH(d + 14));
    }
    if (tiles_page) {
        uint32_t e = PAGES + 0x18u * TILE_PAGE;
        if (RW(e) == tex) memset(HOST(e), 0, 0x18);
        tiles_page = 0;
    }
}

/* ---------------------------------------------------------------- once a frame, before the menu runs */
static void sound(Cpu *c, int id) {
    uint32_t keep[8], ra = c->r[31], v0 = c->r[2]; memcpy(keep, &c->r[4], sizeof keep);
    c->r[4] = 0; c->r[5] = (uint32_t)id; c->r[6] = 0xC0; c->r[31] = 0x0888C5B0u; f_0887C4CC(c);
    memcpy(&c->r[4], keep, sizeof keep); c->r[31] = ra; c->r[2] = v0;
}
static uint32_t pad_word(int slot_, int off) { return RW(PADS + 44u * (uint32_t)slot_ + (uint32_t)off); }
static void pads_clear(uint32_t bits) {      /* the MODE MENU won't see these this frame (slots 1 - 3) */
    for (int s = 0; s < 3; s++) {
        uint32_t a = PADS + 44u * (uint32_t)s;
        WW(a + 12, RW(a + 12) & ~bits); WW(a + 4, RW(a + 4) & ~bits);
    }
}
static void to_page(Cpu *c, int p, uint32_t by) {
    page = p;
    swallow |= by; pads_clear(by);          /* (a press stays in the pads' words while it is held) */
    if (p == 0) {                           /* the MODE MENU's choice back as its cursor says */
        int8_t k = (int8_t)RB(MODE_CURSOR);
        if (k >= 0 && k < 15) WB(GAME + G_MODE, RB(MENU_MODES + (uint32_t)k));
        game_pictures(0); tiles_off();
    }
    if (c) sound(c, SND_PAGE);
}
/* the tile one step from ours in a direction, or -1: up and down wrap round the column's tiles, left and
   right go to the next column that has a tile on our row (past the last one the page turns instead) */
static int neighbour(int dir) {
    int col = ex_tiles[at].place / ROWS, row = ex_tiles[at].place % ROWS;
    if (dir == B_DOWN || dir == B_UP) {
        for (int k = 1; k < ROWS; k++) {
            int to = tile_at(PLACE(col, (row + (dir == B_DOWN ? k : ROWS - k)) % ROWS));
            if (to >= 0) return to;
        }
        return -1;
    }
    for (col += dir == B_RIGHT ? 1 : -1; col >= 0 && col < MENU_COLS; col += dir == B_RIGHT ? 1 : -1) {
        int to = tile_at(PLACE(col, row));
        if (to >= 0) return to;
    }
    return -1;
}
static void move(Cpu *c, int dir) {
    int to = neighbour(dir);
    if (to >= 0 && to != at) { at = to; sound(c, SND_CURSOR); }
}

/* padicons.c, before the MODE MENU's running state each frame */
void exmodemenu_menu_running(Cpu *c, uint32_t g) {
    (void)g;
    uint64_t now = rt_vblank_count();
    if (last_frame == ~0ull || now - last_frame > 2) { page = 0; twox_end(); freeplus_end(); twovar_end(); arcadeplus_end(); }   /* the menu has just opened: its own page, no mode of ours on */
    last_frame = now;
    uint32_t pressed = (pad_word(0, 12) | pad_word(1, 12)) & ~swallow;
    uint32_t held = pad_word(0, 4) | pad_word(1, 4);
    swallow &= held;                        /* a button that turned the page: kept from the game until let go */
    if (swallow) pads_clear(swallow);
    uint32_t fresh = held & ~held_before & ~swallow;
    held_before = held;
    uint32_t lr = fresh & (B_LEFT | B_RIGHT);
    if (lr == B_LEFT || lr == B_RIGHT) {
        int8_t k = (int8_t)RB(MODE_CURSOR);
        if (page == 0 && k >= 0 && k < MENU_ROWS * MENU_COLS
            && k / MENU_ROWS == (lr == B_RIGHT ? MENU_COLS - 1 : 0)) {           /* past the MODE MENU's side */
            cursor_left_at = k;
            to_page(c, 1, lr);
            return;
        }
        if (page == 1 && neighbour((int)lr) < 0) {   /* past our tiles: back, to the column on that side, on the row it left */
            int8_t was = cursor_left_at >= 0 ? cursor_left_at : 0;
            int8_t to = (int8_t)((lr == B_LEFT ? MENU_COLS - 1 : 0) * MENU_ROWS + was % MENU_ROWS);
            if (!RB(MODE_ON + RB(MENU_MODES + (uint32_t)to))) to = was;    /* a mode that is off there */
            WB(MODE_CURSOR, (uint32_t)(uint8_t)to);
            to_page(c, 0, lr);
            return;
        }
    }
    if (page == 0) return;

    if (pressed & B_CANCEL) { pads_clear(B_DIRS | B_CONFIRM); to_page(c, 0, B_CANCEL); return; }
    static const uint32_t dirs[4] = { B_DOWN, B_RIGHT, B_UP, B_LEFT };
    /* a fresh press moves once (the pads' pressed word stays set while a button is held, which moved the
       cursor every frame: up and down between 2X DRAMATIC BATTLE and 2XVARIABLE BATTLE went back and forth) */
    for (int i = 0; i < 4; i++) if (fresh & dirs[i]) { move(c, (int)dirs[i]); break; }
    pads_clear(B_DIRS);
    /* the game lights the tile piece of the mode in GAME + 0x72: the mode at our cursor's place */
    WB(GAME + G_MODE, RB(MENU_MODES + (uint32_t)ex_tiles[at].place));
    if ((pad_word(0, 12) | pad_word(1, 12)) & B_CONFIRM) {
        if (ex_tiles[at].greyed) { pads_clear(B_CONFIRM); swallow |= B_CONFIRM; sound(c, SND_NO); }   /* not ready: no, and the game doesn't see it */
        else {                              /* the game's own Cross / START, this frame, starts the tile's mode */
            WB(GAME + G_MODE, (uint32_t)(uint8_t)ex_tiles[at].mode);
            if (ex_tiles[at].begin) ex_tiles[at].begin();
            rt_log("exmodemenu: %s chosen (mode %d)", ex_tiles[at].english, ex_tiles[at].mode);
            /* the game's dispatch, this same frame, frees layer 0x12's pages (0x08812DDC), page 0x34 among
               them: with our tiles' texture still in it, our memory went back to the game's heap, was handed
               out again in the fight and freed twice the next time (Dan, 4 Dec: quitting a 2X fight, then 2X
               again, hung in the heap). Our page out first. */
            tiles_off();
            game_pictures(1);
            return;
        }
    }
    if (build()) tiles_on();
    game_pictures(1);
}

/* quitkey.c: 1 while the EX. MODE MENU is up, where F2 / SELECT + START do nothing, as on the MODE MENU */
int exmodemenu_up(void) {
    return FEATURE(EXTRA_MODES) && page == 1 && last_frame != ~0ull && rt_vblank_count() - last_frame <= 1;
}

/* translations_menu.c: the bottom bar's description while the EX. MODE MENU is up (ids mode_menu.<name>_1 /
   _2), or NULL */
const char *exmodemenu_description(void) {
    if (!FEATURE(EXTRA_MODES) || page != 1 || last_frame == ~0ull || rt_vblank_count() - last_frame > 1) return NULL;
    return ex_tiles[at].name;
}

int exmodemenu_description_key(void) { return at; }   /* (which tile: its description is made afresh when the cursor moves) */

/* ---------------------------------------------------------------- drawing, after the text pass */
static uint32_t fbits(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
static float ffrom(uint32_t u) { float f; memcpy(&f, &u, 4); return f; }
static float sx, sy, ox, oy;
/* the texels (u, v, tw x th) on the grid's rectangle (x, y, w x h) */
static void quad(Cpu *c, float x, float y, float w, float h, int u, int v, int tw, int th) {
    uint32_t xy = prim + 0x10, col = xy + 0x10, uv = col + 0x10;
    int x0 = (int)(x * sx + ox + 0.5f), y0 = (int)(y * sy + oy + 0.5f);
    int x1 = (int)((x + w) * sx + ox + 0.5f), y1 = (int)((y + h) * sy + oy + 0.5f);
    WH(xy + 0, x0); WH(xy + 2, y0); WH(xy + 4, x1); WH(xy + 6, y0); WH(xy + 8, x1); WH(xy + 0xA, y1); WH(xy + 0xC, x0); WH(xy + 0xE, y1);
    for (int i = 0; i < 4; i++) WW(col + 4u * (uint32_t)i, 0xFFFFFFFFu);
    int u1 = u + tw, v1 = v + th;
    WH(uv + 0, u); WH(uv + 2, v); WH(uv + 4, u1); WH(uv + 6, v); WH(uv + 8, u1); WH(uv + 0xA, v1); WH(uv + 0xC, u); WH(uv + 0xE, v1);
    WW(prim, xy); WW(prim + 4, col); WW(prim + 8, uv); WW(prim + 0xC, 4);
    c->r[4] = prim; c->r[5] = 4; c->r[6] = 0x80000060u; c->f[12] = fbits((float)LAYER);
    c->r[31] = 0x0880B0E8; f_089E1618(c);
}

/* the title in a translation: "EX. " and the language's MODE MENU, in guest memory, as text (font 2,
   centred) */
static uint32_t title_text;
static void translated_title(Cpu *c, const char *mode_menu) {
    if (!title_text && !(title_text = rt_alloc_ext(64, 16, "EX. MODE MENU title"))) return;
    char t[64]; snprintf(t, sizeof t, "EX. %s", mode_menu);
    memcpy(HOST(title_text), t, strlen(t) + 1);
    uint32_t keep[32]; memcpy(keep, c->r, sizeof keep);
    c->r[4] = title_text; c->r[5] = 2; c->r[6] = (uint32_t)(192 - 8 * (int)strlen(t)); c->r[7] = 4; c->r[8] = 9; f_0880A6CC(c);
    memcpy(c->r, keep, sizeof keep);
}

/* selectscreen.c, at the end of the text pass */
void exmodemenu_draw(Cpu *c) {
    uint64_t now = rt_vblank_count();
    if (last_frame == ~0ull || now - last_frame > 1 || !FEATURE(EXTRA_MODES)) {
        if (tiles_page) tiles_off();         /* the MODE MENU is gone: page 0x34 back for OPTION MODE (exsetting.c) */
        return;
    }
    if (!build()) return;
    const char *en = (const char *)HOST(MODE_MENU_TEXT), *mm = translations_text_of(en);
    if (page == 1 && mm != en) translated_title(c, mm);
    uint32_t keep_r[32], keep_f12 = c->f[12]; memcpy(keep_r, c->r, sizeof keep_r);
    uint32_t e = PAGES + 0x18u * OUR_PAGE, keep_page[6];
    for (int i = 0; i < 6; i++) keep_page[i] = RW(e + 4u * (uint32_t)i);
    WW(e, tex); WW(e + 4, tex); WW(e + 8, 0); WW(e + 0xC, 0); WW(e + 0x10, 0x80000000u); WW(e + 0x14, desc);
    c->r[4] = list; c->r[31] = 0x0880B0E8; f_089E0CF4(c);
    sx = ffrom(RW(0x08E759E8)); sy = ffrom(RW(0x08E759EC)); ox = ffrom(RW(0x08E75A04)); oy = ffrom(RW(0x08E75A0C));
    float ay = ARROW_MID_Y - MENU_ARROW_H / 2.0f;
    quad(c, ARROW_LX, ay, MENU_ARROW_W, MENU_ARROW_H, 0, ARROW_V, MENU_ARROW_W, MENU_ARROW_H);
    quad(c, ARROW_RX, ay, MENU_ARROW_W, MENU_ARROW_H, 8, ARROW_V, MENU_ARROW_W, MENU_ARROW_H);
    if (page == 1 && mm == en) {            /* English: EX. MODE MENU in the game's own lettering */
        float k = WORD_GRID_W / WORD_W, ex = ex_w * k;          /* the words as wide as the game shows them */
        float total = ex + 8.0f + WORD_GRID_W + 12.0f + WORD_GRID_W, x = 192.0f - total / 2.0f;
        quad(c, x, TITLE_Y, ex, TITLE_H, 0, EX_V, ex_w, LETTER_H);
        x += ex + 8.0f;
        quad(c, x, TITLE_Y, WORD_GRID_W, TITLE_H, 0, MODE_V, WORD_W, LETTER_H);
        x += WORD_GRID_W + 12.0f;
        quad(c, x, TITLE_Y, WORD_GRID_W, TITLE_H, 0, MENU_V, WORD_W, LETTER_H);
    }
    c->r[4] = TEXT_TEXTURES; c->r[31] = 0x0880B0E8; f_089E0CF4(c);
    for (int i = 0; i < 6; i++) WW(e + 4u * (uint32_t)i, keep_page[i]);
    memcpy(c->r, keep_r, sizeof keep_r); c->f[12] = keep_f12;
}
