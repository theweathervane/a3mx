/* FREE BATTLE+ (EX. MODE MENU's second tile, exmodemenu.c; feature EXTRA_MODES): FREE BATTLE for four pads.
 *
 * The tile starts FREE BATTLE (mode 16) with this file's flag on. While it is on, FREE BATTLE MODE's menu
 * is FREE BATTLE MODE+ (ARCADE MODE+, 2X DRAMATIC BATTLE and 2XVARIABLE BATTLE at the top, EXIT at the bottom) and its select
 * screen (for the two 2X modes) has four
 * boxes: 1P and 2P on the player's side, 3P and 4P on the enemy's, 4P's label in a yellow square. Always
 * two against two (Dan, 8 Dec). A box whose pad is plugged in says JOIN; a pad that presses Start picks
 * its side, then its character. A box nobody joined is the computer's: 1P picks its character, as FREE
 * BATTLE has it, unless a person has joined that box's side, who then picks for the side. The boxes, pads
 * and characters of the four are tables of this mode's own, so the game's modes keep theirs (Dan, 4 Dec).
 *
 * The fight is 2X DRAMATIC BATTLE's two against two (twox.c: its rules, its fourth fighter and the HEALTH
 * BARS setting, the template for this kind of fight; Dan, 8 Dec), for one match of FREE BATTLE's, with only
 * the pads different: each fighter is played by the pad that has its box (hooks.c, playercfg.c), and the
 * fourth fighter is the character its box chose (twox_fourth_is).
 *
 * FREE BATTLE MODE+ is FREE BATTLE MODE's own menu (task/fight_round.c menu6_cursor: six items, EXIT 0
 * and the five kinds 1 - 5, each a piece of kind 0x1C whose type is the item):
 *   - the title is the game's FREE BATTLE MODE, in the language, with a + (freeplus_title_text);
 *   - items 1 - 3's pieces show our tiles (0.338.0, Dan 12 Dec: ARCADE MODE+, 2X DRAMATIC BATTLE, 2XVARIABLE
 *     BATTLE; mode_menu_tiles.<name>, made by tiles_make as the EX. MODE MENU's are, on texture page 0x34,
 *     which the menu leaves free), and items 4 - 5's pieces are out of sight (freeplus_objects_3); EXIT stays
 *     where the game has it, at the bottom;
 *   - the cursor goes over items 1 - 3 and EXIT only (freeplus_menu_cursor);
 *   - item 1, ARCADE MODE+ (the texture's TILE3_V rows), is FREE BATTLE's own item 1, its ARCADE-MODE kind,
 *     as the game has it (Dan, 12 Dec: a copy of FREE BATTLE's for now, which may part from it later); only
 *     its select screen's title has the + (arcade set);
 *   - choosing item 2 starts FREE BATTLE's DRAMATIC kind (4: the pair's line-up, fighters 0 and 1 against
 *     fighter 2) with two_on_two set, which the select screen and the fight go by (freeplus_menu_leaves);
 *   - item 3 (0.336.0, Dan 10 Dec) is 2XVARIABLE BATTLE (mode_menu_tiles.two_x_variable, the texture's
 *     TILE2_V rows): the same select screen, pads and fourth fighter, the fight FREE BATTLE's VARIABLE kind
 *     (3: the same line-up, the players a tag pair) with tags set, so twovar.c's rules run it (freeplus_tags).
 *
 * Every hook returns at once unless FREE BATTLE+ is on (freeplus_on). */
#include "rt.h"
#include "ext_features.h"
#include "host.h"                           /* (HOST_PADS) */
#include <string.h>
#include <stdio.h>

#define GAME             0x08E75910u
#define G_MODE           0x72               /* s8: the mode chosen */
#define MODE_FREE_BATTLE 16
#define BATTLE           0x092E1228u
#define B_LAYOUT         56                 /* s16: the line-up */
#define B_FREE_KIND      159                /* s8: FREE BATTLE's kind, the menu's item (0 EXIT, 1 ARCADE-MODE ... 5 R.DRAMATIC) */
#define KIND_VARIABLE    3
#define KIND_DRAMATIC    4
#define LAYOUT_PAIR_VS_ONE 3
#define ITEM_EXIT        0
#define ITEM_ARCADE      1                  /* our tiles: the menu's first item, ARCADE MODE+ (0.338.0: FREE BATTLE's own ARCADE-MODE) */
#define ITEM_TWO_X       2                  /*   its second, 2X DRAMATIC BATTLE */
#define ITEM_TWO_X_VAR   3                  /*   and its third, 2XVARIABLE BATTLE (0.336.0) */
#define ITEM_LAST        ITEM_TWO_X_VAR

static int on;                              /* chosen on the EX. MODE MENU, until the MODE MENU is back */
static int two_on_two;                      /* 2X DRAMATIC BATTLE or 2XVARIABLE BATTLE chosen on FREE BATTLE MODE+: four boxes */
static int tags;                            /*   2XVARIABLE BATTLE: two tag pairs (twovar.c's rules) */
static int arcade;                          /* ARCADE MODE+ chosen on FREE BATTLE MODE+: FREE BATTLE's ARCADE-MODE, the select title with a + */
static uint64_t menu_frame = ~0ull;         /* the last frame FREE BATTLE MODE+'s cursor ran */

static void page_off(void);

static void nobody_joined(void);
void freeplus_begin(void) { on = 1; two_on_two = tags = arcade = 0; nobody_joined(); rt_log("free+: FREE BATTLE+ starts"); }
static int siding;                          /* the select screen's SIDE SELECT box is up */
void freeplus_end(void)   { siding = 0; page_off(); if (on) rt_log("free+: back on the MODE MENU"); on = 0; two_on_two = tags = arcade = 0; }
/* quitkey.c, before F2 has the game reset itself: it frees the menus' pages, and ours must be out of the
   list first (page_off's care), or our texture goes to the game's heap and the next screen crashes (Dan, 9 Dec:
   F2 on FREE BATTLE MODE+) */
void freeplus_quit(void)  { siding = 0; page_off(); menu_frame = ~0ull; }
int freeplus_on(void)     { return on && FEATURE(EXTRA_MODES) && (int8_t)RB(GAME + G_MODE) == MODE_FREE_BATTLE; }
/* the fight (and its select screen) is FREE BATTLE+'s two against two */
int freeplus_two_on_two(void) { return freeplus_on() && two_on_two; }
/* and its kind: 2XVARIABLE BATTLE's two tag pairs (twovar.c), not 2X DRAMATIC's four at once (twox.c) */
int freeplus_tags(void) { return freeplus_two_on_two() && tags; }
static int menu_up(void) { return freeplus_on() && menu_frame != ~0ull && rt_vblank_count() - menu_frame <= 1; }

/* ---------------------------------------------------------------- our tile's picture */
#define RT_H 56                             /* tiles.c's tile buffers */
#define RT_W 176
void tiles_make(uint16_t out[RT_H][RT_W], int w, int h, uint16_t from, uint16_t to, const char *text,
                uint16_t fill, int style, uint16_t icons[RT_H][RT_W], int icons_h);
int tiles_font(void);
void exmodemenu_gradient(const char *mode, uint16_t *from, uint16_t *to);   /* exmodemenu.c: a mode's tile's colours */
const char *translations_id(const char *id);
const char *translations_text_of(const char *english);
int translations_generation(void);

#define PAGES        0x08B0C334u            /* the texture pages, 0x18 bytes each */
#define TILE_PAGE    0x34                   /* layer 0x12's fifth page: free on FREE BATTLE MODE's menu */
#define TILE_PAGE_IX 4                      /* its place in the layer's page list (0x30 - 0x34) */
#define TEX_W 256
#define TEX_H 256                           /* the tile and the title's + in the top 32 rows, the select screen's words under them, then SIDE SELECT's */
#define TILE_W 176
#define TILE_H 32
#define TILE2_V 160                         /* the second tile, 2XVARIABLE BATTLE's, below SIDE SELECT's */
#define TILE3_V 208                         /* the third, ARCADE MODE+'s (0.338.0), below it */
static uint32_t tex, page_desc;
static int plus_made;                       /* the title's + is in the texture too */
static int built = -1;                      /* the language the tile was made in */
static int page_ours;
static void make_words(void);

static uint16_t rgb(int r, int g, int b) { return (uint16_t)(0x8000 | (r >> 3) | (g >> 3) << 5 | (b >> 3) << 10); }

/* the tile as the EX. MODE MENU's (exmodemenu.c make_tile): the game's white frame with rounded corners
   round a purple-to-dark-blue gradient, the name in the language in the tiles' green */
static int build(void) {
    int gen = translations_generation();
    if (built == gen) return 1;
    if (!tex) {
        uint32_t m = rt_alloc_ext(TEX_W * TEX_H * 2 + 0x48, 256, "FREE BATTLE MODE+");
        if (!m) return 0;
        tex = m; page_desc = m + TEX_W * TEX_H * 2;
    }
    if (!tiles_font()) return 0;            /* (the menus' pages not loaded yet) */
    static uint16_t t[RT_H][RT_W];
    const uint16_t white = rgb(0xF8, 0xF8, 0xF8);
    for (int y = 0; y < TILE_H; y++) for (int x = 0; x < TILE_W; x++) {
        int edge = y == 0 || y == TILE_H - 1 || x == 0 || x == TILE_W - 1;
        int corner = (y == 0 || y == TILE_H - 1) && (x == 0 || x == TILE_W - 1);
        t[y][x] = corner ? 0 : edge ? white : 0;
    }
    t[1][1] = t[1][TILE_W - 2] = t[TILE_H - 2][1] = t[TILE_H - 2][TILE_W - 2] = white;
    static uint16_t frame[RT_H][RT_W];
    memcpy(frame, t, sizeof frame);
    const char *name = translations_id("mode_menu_tiles.two_x_dramatic");
    uint16_t from, to; exmodemenu_gradient("two_x_dramatic", &from, &to);
    tiles_make(t, TILE_W, TILE_H, from, to, name ? name : "2X DRAMATIC BATTLE",
               rgb(72, 248, 16), 0 /* TILE_ROW */, NULL, 0);
    memset(HOST(tex), 0, TEX_W * TEX_H * 2);
    plus_made = 0;
    for (int y = 0; y < TILE_H; y++) for (int x = 0; x < TILE_W; x++) WH(tex + (uint32_t)((y * TEX_W + x) * 2), t[y][x]);
    memcpy(t, frame, sizeof frame);
    name = translations_id("mode_menu_tiles.two_x_variable");
    exmodemenu_gradient("two_x_variable", &from, &to);
    tiles_make(t, TILE_W, TILE_H, from, to, name ? name : "2XVARIABLE BATTLE",
               rgb(72, 248, 16), 0 /* TILE_ROW */, NULL, 0);
    for (int y = 0; y < TILE_H; y++) for (int x = 0; x < TILE_W; x++) WH(tex + (uint32_t)(((TILE2_V + y) * TEX_W + x) * 2), t[y][x]);
    memcpy(t, frame, sizeof frame);
    name = translations_id("mode_menu_tiles.arcade_plus");
    exmodemenu_gradient("arcade_plus", &from, &to);
    tiles_make(t, TILE_W, TILE_H, from, to, name ? name : "ARCADE MODE+",
               rgb(72, 248, 16), 0 /* TILE_ROW */, NULL, 0);
    for (int y = 0; y < TILE_H; y++) for (int x = 0; x < TILE_W; x++) WH(tex + (uint32_t)(((TILE3_V + y) * TEX_W + x) * 2), t[y][x]);
    make_words();
    built = gen;
    return 1;
}

/* page 0x34 ours while FREE BATTLE MODE+ is up: an entry like page 0x33's with our texture */
static int page_on(void) {
    uint32_t e = PAGES + 0x18u * TILE_PAGE, e3 = PAGES + 0x18u * 0x33;
    if (page_ours) return 1;
    if (RW(e) != 0 || !RW(e3 + 0x14)) return 0;   /* in use, or no page to copy from */
    memcpy(HOST(page_desc), HOST(RW(e3 + 0x14)), 0x44);
    WW(page_desc, TILE_PAGE); WW(page_desc + 0x24, TEX_W); WW(page_desc + 0x28, TEX_H);
    WW(e, tex); WW(e + 4, tex); WW(e + 8, RW(e3 + 8)); WW(e + 0xC, RW(e3 + 0xC)); WW(e + 0x10, RW(e3 + 0x10)); WW(e + 0x14, page_desc);
    page_ours = 1;
    return 1;
}
/* out before the game frees the layer's pages (0x08812DDC(0x12)): with our texture still in the entry its
   memory went back to the game's heap (exmodemenu.c's same care) */
static void page_off(void) {
    if (!page_ours) return;
    uint32_t e = PAGES + 0x18u * TILE_PAGE;
    if (RW(e) == tex) memset(HOST(e), 0, 0x18);
    page_ours = 0;
}

/* ---------------------------------------------------------------- FREE BATTLE MODE+ */
#define PIECES       0x092E2B88u            /* the menu's pieces: 32 of 0x94 bytes, +90 in use, +91 kind, +92 type, +10 y */
#define PIECE_ITEM   0x1C                   /* FREE BATTLE MODE's items: the type is the item */
#define AWAY         0x4000
#define MENU6_CURSOR 0x08B01F34u            /* s8: the menu's cursor, 0 - 5 */
#define MENU6_TITLE  0x089FE160u            /* " FREE BATTLE MODE " */
#define TITLE_LETTER 16                     /* font 2 */
#define B_TEAM_FLAG  155                    /* s8: set by the menu's item 2 */

/* game_objects_3 (0x08887AFC, object/lists.c), after: the menu's pieces have run (an item's piece takes its
   picture and place from the game's tables every frame). Items 1 - 3 show our tiles, items 4 - 5 go out of
   sight. */
int freeplus_objects_3(Cpu *c, uint32_t a0, int after) {
    (void)c; (void)a0;
    if (!after || !menu_up()) return 0;
    int ours = build() && page_on();
    for (uint32_t i = 0; i < 32; i++) {
        uint32_t o = PIECES + 0x94u * i;
        if (!RB(o + 90) || RB(o + 91) != PIECE_ITEM) continue;
        int item = RB(o + 92);
        if (item > ITEM_LAST) { if ((int16_t)RH(o + 10) < AWAY / 2) WH(o + 10, (uint32_t)(uint16_t)((int16_t)RH(o + 10) + AWAY)); }
        else if (item != ITEM_EXIT && ours) {
            WW(o + 60, TILE_PAGE_IX);
            WH(o + 64, 0); WH(o + 66, TILE_W); { int v = item == ITEM_ARCADE ? TILE3_V : item == ITEM_TWO_X ? 0 : TILE2_V; WH(o + 76, (uint32_t)v); WH(o + 78, (uint32_t)(v + TILE_H)); }   /* (u, v from - to) */
        }
    }
    return 0;
}

/* menu6_cursor (0x088304FC, task/fight_round.c): FREE BATTLE MODE's cursor, once a frame while the menu is
   up. After: the game moved it over six items; ours are items 1 - 3 and EXIT, so a step down from item 3 (to
   4) lands on EXIT and a step up from EXIT (to 5) on item 3. A pick made on the same frame as such a step is
   the item's the cursor ends on. */
int freeplus_menu_cursor(Cpu *c, uint32_t a0, int after) {
    (void)c; (void)a0;
    if (!freeplus_on()) return 0;
    if (!after) {
        if (menu_frame == ~0ull || rt_vblank_count() - menu_frame > 1) two_on_two = tags = arcade = 0;   /* the menu has just opened */
        menu_frame = rt_vblank_count();
        return 0;
    }
    int at = (int8_t)RB(MENU6_CURSOR);
    if (at <= ITEM_LAST) return 0;
    int to = at == ITEM_LAST + 1 ? ITEM_EXIT : ITEM_LAST;   /* down from item 3 (to 4): EXIT; up from EXIT (to 5): item 3 */
    WB(MENU6_CURSOR, (uint32_t)to);
    if ((int8_t)RB(BATTLE + B_FREE_KIND) == at) {   /* (a cancel has already put 0 there) */
        WB(BATTLE + B_FREE_KIND, (uint32_t)to);
    }
    return 0;
}

/* fight_to_next_screen (0x088307A0, task/fight_round.c), before: the menu is left, for the select screen
   (BATTLE + 159 the item chosen) or the MODE MENU (0: EXIT or a cancel). Our item 1 stays FREE BATTLE's
   ARCADE-MODE; item 2 becomes FREE BATTLE's DRAMATIC kind with its line-up, two against two, item 3 its
   VARIABLE kind; our page goes out first, as the game frees the layer's pages here. */
int freeplus_menu_leaves(Cpu *c, uint32_t a0, int after) {
    (void)c; (void)a0;
    if (after || !freeplus_on()) return 0;
    page_off();
    menu_frame = ~0ull;
    if ((int8_t)RB(BATTLE + B_FREE_KIND) == ITEM_ARCADE) {
        arcade = 1; two_on_two = tags = 0;   /* (the game's own item 1, untouched) */
        rt_log("free+: ARCADE MODE+ chosen (FREE BATTLE's ARCADE-MODE)");
    } else if ((int8_t)RB(BATTLE + B_FREE_KIND) == ITEM_TWO_X) {
        /* (item 2 is TEAM BATTLE's on the game's menu: its flag off) */
        WB(BATTLE + B_FREE_KIND, KIND_DRAMATIC);
        WB(BATTLE + B_TEAM_FLAG, 0);
        WH(BATTLE + B_LAYOUT, LAYOUT_PAIR_VS_ONE);
        two_on_two = 1; tags = 0;
        rt_log("free+: 2X DRAMATIC BATTLE chosen (FREE BATTLE's DRAMATIC kind, two against two)");
    } else if ((int8_t)RB(BATTLE + B_FREE_KIND) == ITEM_TWO_X_VAR) {
        /* FREE BATTLE's VARIABLE kind (3: the same line-up, fighters 0 and 1 a tag pair against fighter 2),
           its own item on the game's menu */
        WB(BATTLE + B_FREE_KIND, KIND_VARIABLE);
        WH(BATTLE + B_LAYOUT, LAYOUT_PAIR_VS_ONE);
        two_on_two = 1; tags = 1;
        rt_log("free+: 2XVARIABLE BATTLE chosen (FREE BATTLE's VARIABLE kind, two tag pairs)");
    }
    return 0;
}

/* The title's +. The title is the game's FREE BATTLE MODE (font 2, in the language); font 2 has no +, so
   ours is a picture beside our tile's (16 x 16, as a letter of font 2): a plus in the colours of the
   title's own letters, row by row from its E (the letter's first lit texel of each row the fill, its
   first texel the outline), drawn after the text pass where the title's next letter would be. */
#define FONT_LIST    0x08A05080u
#define FONT_SET_H   144                    /* rows of the font's pages a colour */
#define FONT2_Y      80                     /* font 2's rows in a colour: 16 x 16 letters, 16 a row, from the space */
#define TITLE_COLOUR 0xB
#define PLUS_U       192                    /* in our texture */
#define PLUS_SIZE    16
static int title_end = -1, title_y;         /* the text place after the title's last letter, as asked this frame */
static uint64_t title_frame;

static uint16_t font2_texel(int colour, int ch, int x, int y) {
    int k = ch - ' ', v = FONT_SET_H * colour + FONT2_Y + PLUS_SIZE * (k / 16) + y, u = PLUS_SIZE * (k % 16) + x;
    uint32_t list = RW(FONT_LIST), page = RW(list + 12u * (uint32_t)(v >> 8) + 8), pc = RW(PAGES + 0x18u * page);
    return pc ? (uint16_t)RH(pc + (uint32_t)(((v & 255) * 256 + u) * 2)) : 0;
}
static int lit(uint16_t p) { return (p >> 15) && ((p & 31) >= 18 || ((p >> 5) & 31) >= 18); }
static void make_plus(void) {
    uint16_t fill[PLUS_SIZE], outline = 0;
    int top = PLUS_SIZE, bottom = -1;
    for (int y = 0; y < PLUS_SIZE; y++) {
        fill[y] = 0;
        for (int x = 0; x < PLUS_SIZE; x++) {
            uint16_t p = font2_texel(TITLE_COLOUR, 'E', x, y);
            if ((p >> 15) && !outline && !lit(p)) outline = p;
            if (lit(p) && !fill[y]) fill[y] = p;
        }
        if (fill[y]) { if (y < top) top = y; bottom = y; }
    }
    if (bottom < 0) return;                 /* (the font not loaded yet) */
    if (!outline) outline = rgb(0x20, 0x10, 0x00);
    static uint8_t m[PLUS_SIZE][PLUS_SIZE];
    memset(m, 0, sizeof m);
    int mid = (top + bottom) / 2, arm = (bottom - top + 1) / 2 - 1;
    if (arm > 5) arm = 5;
    for (int d = -arm; d <= arm; d++) for (int w = -1; w <= 1; w++) {
        if (mid + d >= 0 && mid + d < PLUS_SIZE) m[mid + d][7 + w] = 1;
        if (mid + w >= 0 && mid + w < PLUS_SIZE && 7 + d >= 0) m[mid + w][7 + d] = 1;
    }
    for (int y = 0; y < PLUS_SIZE; y++) for (int x = 0; x < PLUS_SIZE; x++) {
        uint16_t p = 0;
        if (m[y][x]) p = fill[y] ? fill[y] : fill[top];
        else for (int dy = -1; dy <= 1 && !p; dy++) for (int dx = -1; dx <= 1; dx++) {
            int yy = y + dy, xx = x + dx;
            if (yy >= 0 && yy < PLUS_SIZE && xx >= 0 && xx < PLUS_SIZE && m[yy][xx]) { p = outline; break; }
        }
        WH(tex + (uint32_t)((y * TEX_W + PLUS_U + x) * 2), p);
    }
    plus_made = 1;
}

/* game_text (0x0880A6CC), before (from translations_text): the menu's title is asked for: where its + goes.
   0: the title itself goes on as it is. */
#define SELECT_TITLE  0x089FF3D4u           /* " FREE BATTLE MODE ", the select screen's (font 3) */
#define SELECT_PLAYER 0x089FF52Cu           /* "PLAYER" and "ENEMY" over the sides' boxes */
#define SELECT_ENEMY  0x089FF534u
#define SELECT_1P     0x089FF508u           /* "1P" and "2P" under them */
#define SELECT_2P     0x089FF50Cu
int freeplus_title_text(Cpu *c, uint32_t s) {
    if ((s == SELECT_1P || s == SELECT_2P) && freeplus_two_on_two()) {   /* the game's 1P and 2P under them: in the line above now */
        static uint32_t none;
        if (!none && !(none = rt_alloc_ext(4, 4, "FREE BATTLE+ no text"))) return 0;
        WB(none, 0); c->r[4] = none;
        return 1;
    }
    if (s == SELECT_TITLE && freeplus_on() && arcade) {   /* ARCADE MODE+'s select screen (0.338.0): only its title's + */
        static uint32_t abuf;
        if (!abuf && !(abuf = rt_alloc_ext(64, 4, "FREE BATTLE+ arcade title"))) return 0;
        const char *t = translations_text_of((const char *)HOST(s));
        size_t n = strnlen(t, 60);
        while (n && t[n - 1] == ' ') n--;
        memcpy(HOST(abuf), t, n); memcpy((char *)HOST(abuf) + n, "+ ", 3);
        c->r[4] = abuf;
        return 1;
    }
    if ((s == SELECT_TITLE || s == SELECT_PLAYER || s == SELECT_ENEMY) && freeplus_two_on_two()) {
        /* our select screen: the title with a +, and SIDE over each side's boxes, the game's 1P and 2P under
           it (Dan, 9 Dec: the pads pick their sides, so neither is the enemy's) */
        static uint32_t buf;
        if (!buf && !(buf = rt_alloc_ext(3 * 64, 4, "FREE BATTLE+ select texts"))) return 0;
        uint32_t b = buf + (s == SELECT_TITLE ? 0 : s == SELECT_PLAYER ? 64u : 128u);
        if (s == SELECT_TITLE) {
            const char *t = translations_text_of((const char *)HOST(s));
            size_t n = strnlen(t, 60);
            while (n && t[n - 1] == ' ') n--;
            memcpy(HOST(b), t, n); memcpy((char *)HOST(b) + n, "+ ", 3);
        } else {                             /* one line over the side's two boxes (Dan, 9 Dec): SIDE 1P, SIDE 2P */
            snprintf((char *)HOST(b), 64, "%.8s %s", translations_text_of("SIDE"), s == SELECT_PLAYER ? "1P" : "2P");
            if (siding) WB(b, 0);            /* (SIDE SELECT has its own, bigger) */
            int over = (int)strlen((const char *)HOST(b)) - 7;      /* SIDE 2P starts where the game's SIDE did, less its 2P's width */
            if (s == SELECT_ENEMY) c->r[6] = (uint32_t)((int)c->r[6] - 6);
            if (over > 0) c->r[6] = (uint32_t)((int)c->r[6] - 5 * over);   /* (a longer word: kept in the middle) */
        }
        c->r[4] = b;
        return 1;
    }
    if (s != MENU6_TITLE || !freeplus_on()) return 0;
    const char *en = (const char *)HOST(MENU6_TITLE), *t = translations_text_of(en);
    size_t n = strnlen(t, 60);
    while (n && t[n - 1] == ' ') n--;
    title_end = (int16_t)c->r[6] + TITLE_LETTER * (int)n;
    title_y = (int16_t)c->r[7];
    title_frame = rt_vblank_count();
    return 0;
}

/* ---------------------------------------------------------------- our drawing */
/* selectscreen.c, at the end of the text pass: the title's + and the select screen's words,
   textured quads through the game's 2D library (as exmodemenu.c's: our texture on page 0x3C only while
   drawing, layer 22). A quad's place is in the text's units across (384 of them, the middle of the screen)
   and on a grid of 224 rows down, where the text's own y has the screen's 272. */
void f_089E0CF4(Cpu *c);                    /* 2D: texture list */
void f_089E1618(Cpu *c);                    /* 2D: draw (prim, count, flags; f12 layer) */
#define TEXT_TEXTURES 0x08A05080u
#define TEXT_COLOURS  0x08A03D04u           /* per text colour: top and bottom vertex colours */
#define WORD_COLOUR   9
#define OUR_PAGE      0x3C
#define LAYER         22
static uint32_t draw_mem;                   /* our page's description, the texture list, the quad */
static uint32_t fbits(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
static float ffrom(uint32_t u) { float f; memcpy(&f, &u, 4); return f; }

/* the pieces of the texture's lower half (make_words): words of a 5 x 7 font in a dark outline, as
   selectscreen.c's JOIN and WAIT */
enum { P_JOIN, P_OK, P_GO, P_LEFT, P_RIGHT, P_COM, P_CROSS, P_CIRCLE, P_COUNT };
static struct { int u, v, w, h; } piece[P_COUNT];
static const char *const glyphs[] = {       /* 5 x 7, I 3 wide, the arrows 4 (Dan, 10 Dec: bigger) */
    "J", "..###", "...#.", "...#.", "...#.", "#..#.", "#..#.", ".##..",
    "O", ".###.", "#...#", "#...#", "#...#", "#...#", "#...#", ".###.",
    "I", "###", ".#.", ".#.", ".#.", ".#.", ".#.", "###",
    "N", "#...#", "##..#", "#.#.#", "#..##", "#...#", "#...#", "#...#",
    "W", "#...#", "#...#", "#...#", "#.#.#", "#.#.#", "##.##", "#...#",
    "A", ".###.", "#...#", "#...#", "#####", "#...#", "#...#", "#...#",
    "T", "#####", "..#..", "..#..", "..#..", "..#..", "..#..", "..#..",
    "S", ".####", "#....", "#....", ".###.", "....#", "....#", "####.",
    "D", "####.", "#...#", "#...#", "#...#", "#...#", "#...#", "####.",
    "E", "#####", "#....", "#....", "####.", "#....", "#....", "#####",
    "K", "#...#", "#..#.", "#.#..", "##...", "#.#..", "#..#.", "#...#",
    "C", ".###.", "#...#", "#....", "#....", "#....", "#...#", ".###.",
    "M", "#...#", "##.##", "#.#.#", "#.#.#", "#...#", "#...#", "#...#",
    "G", ".###.", "#...#", "#....", "#.###", "#...#", "#...#", ".###.",
    "!", "#", "#", "#", "#", "#", ".", "#",
    "x", "#.....#", ".#...#.", "..#.#..", "...#...", "..#.#..", ".#...#.", "#.....#",     /* the Cross and Circle buttons */
    "o", "..###..", ".#...#.", "#.....#", "#.....#", "#.....#", ".#...#.", "..###..",
    "<", "...#", "..##", ".###", "####", ".###", "..##", "...#",
    ">", "#...", "##..", "###.", "####", "###.", "##..", "#...",
};
#define WORDS_V 32
static void make_words(void) {
    for (int y = 0; y < 4; y++) for (int x = 0; x < 4; x++) WH(tex + (uint32_t)(((43 + y) * TEX_W + x) * 2), 0xFFFF);   /* ASSIST's highlight's block (BLOCK_U, BLOCK_V) */
    static const char *const words[P_COUNT] = { "JOIN", "OK", "GO!", "<", ">", "COM", "x", "o" };
    const uint16_t white = 0xFFFF, dark = (uint16_t)(0x8000 | (2 << 10) | (2 << 5) | 3);
    int u = 0;
    for (int w = 0; w < P_COUNT; w++) {
        static uint8_t ink[9][32];
        memset(ink, 0, sizeof ink);
        int x = 1;
        for (const char *ch = words[w]; *ch; ch++)
            for (size_t g = 0; g < sizeof glyphs / sizeof glyphs[0]; g += 8) {
                if (glyphs[g][0] != *ch) continue;
                int gw = (int)strlen(glyphs[g + 1]);
                for (int y = 0; y < 7; y++) for (int k = 0; k < gw; k++) if (glyphs[g + 1 + y][k] == '#') ink[1 + y][x + k] = 1;
                x += gw + 1;
            }
        piece[w].u = u; piece[w].v = WORDS_V; piece[w].w = x; piece[w].h = 9;
        for (int y = 0; y < 9; y++) for (int k = 0; k < x; k++) {
            uint16_t px = 0;
            if (ink[y][k]) px = white;
            else for (int dy = -1; dy <= 1 && !px; dy++) for (int dx = -1; dx <= 1; dx++) {
                int yy = y + dy, xx = k + dx;
                if (yy >= 0 && yy < 9 && xx >= 0 && xx < 32 && ink[yy][xx]) { px = dark; break; }
            }
            WH(tex + (uint32_t)(((WORDS_V + y) * TEX_W + u + k) * 2), px);
        }
        u += x + 1;
    }
}

/* quads asked for this frame: a piece centred on a place */
static struct { int piece; float x, y; } quads[32];
static int nquads;
static void put(int pc, float cx, float cy) { if (nquads < 32) { quads[nquads].piece = pc; quads[nquads].x = cx; quads[nquads].y = cy; nquads++; } }
static void side_select_draw(Cpu *c);
static int select_up(void);
#define ROW_BAR_LAYER 12.0f                 /* under the text (as anthology_select.c's: a textured quad of a white block) */
#define BLOCK_U      0                      /* a white block in our texture, 4 x 4, under the words */
#define BLOCK_V      43
static int assist_bars(Cpu *c, int draw);
#define ROW_BAR      0xFF00006Bu            /* the game's row highlight (0, 0, 107), as anthology_select.c's TYPE */

/* a plain quad in one colour (ABGR, its alpha see-through), untextured (as saves.c's) */
static float solid_layer = (float)LAYER;
static void solid(Cpu *c, float x, float y, float fw, float fh, uint32_t abgr) {
    uint32_t prim = draw_mem + 0x48 + 0x18;
    float sx = ffrom(RW(0x08E759E8)), sy = ffrom(RW(0x08E759EC)), ox = ffrom(RW(0x08E75A04)), oy = ffrom(RW(0x08E75A0C));
    uint32_t xy = prim + 0x10, col = xy + 0x10, uv = col + 0x10;
    int x0 = (int)(x * sx + ox + 0.5f), y0 = (int)(y * sy + oy + 0.5f), x1 = (int)((x + fw) * sx + ox + 0.5f), y1 = (int)((y + fh) * sy + oy + 0.5f);
    WH(xy + 0, x0); WH(xy + 2, y0); WH(xy + 4, x1); WH(xy + 6, y0); WH(xy + 8, x1); WH(xy + 0xA, y1); WH(xy + 0xC, x0); WH(xy + 0xE, y1);
    for (uint32_t i = 0; i < 4; i++) { WW(col + 4 * i, abgr); WW(uv + 4 * i, 0); }
    WW(prim, xy); WW(prim + 4, col); WW(prim + 8, uv); WW(prim + 0xC, 4);
    c->r[4] = prim; c->r[5] = 4; c->r[6] = 0x00000060u; c->f[12] = fbits(solid_layer);
    c->r[31] = 0x0880B0E8; f_089E1618(c);
}

static float quad_layer = (float)LAYER;
static void quad(Cpu *c, int u, int v, int w, int h, float x, float y, float fw, float fh, uint32_t top, uint32_t bottom) {
    uint32_t prim = draw_mem + 0x48 + 0x18;
    float sx = ffrom(RW(0x08E759E8)), sy = ffrom(RW(0x08E759EC)), ox = ffrom(RW(0x08E75A04)), oy = ffrom(RW(0x08E75A0C));
    uint32_t xy = prim + 0x10, col = xy + 0x10, uv = col + 0x10;
    int x0 = (int)(x * sx + ox + 0.5f), y0 = (int)(y * sy + oy + 0.5f), x1 = (int)((x + fw) * sx + ox + 0.5f), y1 = (int)((y + fh) * sy + oy + 0.5f);
    WH(xy + 0, x0); WH(xy + 2, y0); WH(xy + 4, x1); WH(xy + 6, y0); WH(xy + 8, x1); WH(xy + 0xA, y1); WH(xy + 0xC, x0); WH(xy + 0xE, y1);
    WW(col + 0, top); WW(col + 4, top); WW(col + 8, bottom); WW(col + 0xC, bottom);
    WH(uv + 0, u); WH(uv + 2, v); WH(uv + 4, u + w); WH(uv + 6, v); WH(uv + 8, u + w); WH(uv + 0xA, v + h); WH(uv + 0xC, u); WH(uv + 0xE, v + h);
    WW(prim, xy); WW(prim + 4, col); WW(prim + 8, uv); WW(prim + 0xC, 4);
    c->r[4] = prim; c->r[5] = 4; c->r[6] = 0x80000060u; c->f[12] = fbits(quad_layer);
    c->r[31] = 0x0880B0E8; f_089E1618(c);
}

void freeplus_draw(Cpu *c) {
    int plus = title_end >= 0 && rt_vblank_count() - title_frame <= 1 && menu_up();
    static uint64_t box_frame = ~0ull;      /* (two text passes a frame: the box in the first only) */
    int box = siding && select_up() && box_frame != rt_vblank_count();
    int bars = assist_bars(c, 0);
    if (!plus && !nquads && !box && !bars) return;
    if (!build()) { nquads = 0; return; }
    if (plus && !plus_made) make_plus();
    if (!draw_mem) {
        if (!(draw_mem = rt_alloc_ext(0x48 + 0x18 + 0x48, 16, "FREE BATTLE+ drawing"))) { nquads = 0; return; }
        uint32_t desc = draw_mem, list = desc + 0x48, d0 = RW(TEXT_TEXTURES);
        memcpy(HOST(desc), HOST(RW(PAGES + 0x14)), 0x44);   /* like page 0's (16-bit 5551) */
        WW(desc, OUR_PAGE); WW(desc + 4, 0); WW(desc + 0x18, 0x01000000); WW(desc + 0x24, TEX_W); WW(desc + 0x28, TEX_H);
        WW(list + 8, RW(d0)); WW(list + 12, RW(d0 + 4)); WW(list + 16, OUR_PAGE);
        WW(list, list + 8); WW(list + 4, 1);
    }
    uint32_t desc = draw_mem, list = desc + 0x48;
    uint32_t keep_r[32], keep_f12 = c->f[12]; memcpy(keep_r, c->r, sizeof keep_r);
    uint32_t e = PAGES + 0x18u * OUR_PAGE, keep_page[6];
    for (int i = 0; i < 6; i++) keep_page[i] = RW(e + 4u * (uint32_t)i);
    WW(e, tex); WW(e + 4, tex); WW(e + 8, 0); WW(e + 0xC, 0); WW(e + 0x10, 0x80000000u); WW(e + 0x14, desc);
    c->r[4] = list; c->r[31] = 0x0880B0E8; f_089E0CF4(c);
    if (plus && plus_made)                  /* (a text's letters start 2 points under its y) */
        quad(c, PLUS_U, 0, PLUS_SIZE, PLUS_SIZE, (float)title_end, (title_y + 2) * 224.0f / 272.0f, PLUS_SIZE, PLUS_SIZE * 224.0f / 272.0f, 0xFFFFFFFFu, 0xFFFFFFFFu);
    uint32_t top = RW(TEXT_COLOURS + 8u * WORD_COLOUR), bottom = RW(TEXT_COLOURS + 8u * WORD_COLOUR + 4);
    if (box) { box_frame = rt_vblank_count(); side_select_draw(c); }
    if (bars) assist_bars(c, 1);

    for (int q = 0; q < nquads; q++) {
        int k = quads[q].piece;
        float w = (float)piece[k].w, h = (float)piece[k].h;
        quad(c, piece[k].u, piece[k].v, piece[k].w, piece[k].h, (float)(int)(quads[q].x - w / 2 + 0.5f), (float)(int)(quads[q].y - h / 2 + 0.5f), w, h,
             top, bottom);
    }
    nquads = 0;
    c->r[4] = TEXT_TEXTURES; c->r[31] = 0x0880B0E8; f_089E0CF4(c);
    for (int i = 0; i < 6; i++) WW(e + 4u * (uint32_t)i, keep_page[i]);
    memcpy(c->r, keep_r, sizeof keep_r); c->f[12] = keep_f12;
}

/* ---------------------------------------------------------------- the select screen: four boxes */
/* FREE BATTLE's select screen for its DRAMATIC kind (select/battle_select.c, the line-up of two against one)
   has three boxes: the pair's and the opponent's, each a cursor frame on the grid, a portrait and a marker
   (the coloured square that says 1P, 2P or 3P), display tasks of kind 0x47 following the box's fighter
   (task/fight_round.c objects_17_by_layout). All four fighters are set up for the screen whatever the
   line-up; ours runs the fourth's cursor too and gives it the same pieces, beside the opponent's.

   The boxes are the fighters: 0 and 1 the pair on the starter's side, 2 and 3 the pair on the other. Whose
   they are is ours (Dan, 8 Dec):
     - each box carries a pad's label (owner): 1P and 2P on the starter's side, 3P and 4P on the other,
       4P's in a yellow square (the game has three pads' colours: ours is a palette line of its own, and
       its square is 3P's with the label's 3 made a 4 in the picture);
     - the screen opens with SIDE SELECT, a dark box over it (Dan, 9 Dec): the four pads' squares in a column
       down the middle. A pad is OUT until it presses Start (JOIN, on the squares whose pad is plugged in);
       the pad that started the mode is in from the start. A pad that is in moves its square left or right,
       to SIDE 1P or SIDE 2P (two a side at most), and locks it there with Cross; Circle unlocks it. Two
       thirds of a second after every pad that is in has locked, the boxes are dealt: each side's pads take its two boxes in the
       pads' order, and the labels nobody joined with go on the boxes left over;
     - then everyone who is in chooses at once, each with its own cursor (Dan, 9 Dec: no turns), first its
       own box and then the computer's boxes it chooses for;
     - a box nobody joined is the computer's. Its character is chosen by the person on its side if there
       is one, else by the starter, as FREE BATTLE has it;
     - in the fight each fighter is its box's pad's (hooks.c asks freeplus_fighter_pad), or the
       computer's. A pad that never joined takes its box's fighter by pressing Start in the fight if its
       PRIORITY (EX. GAME) is PLAYER, as 2X DRAMATIC BATTLE's enemy pair is taken. */
#define FIGHTER(n)     (0x092E3EA0u + (uint32_t)(n) * 0x498u)
#define G_SCREEN       0x02                 /* u16: the fight's screen (1 the select) */
#define G_DONE         10                   /* u16: a bit for each box that has finished choosing */
#define G_PRESENT      53                   /* s8: the players present, a bit a side (2: player 2 started alone) */
#define F_STATE        4                    /* u8: the box's state (1 choosing its character) */
#define F_SLOT         337                  /* s8: the box's number, 0 - 3 */
#define F_CHARACTER    338
#define F_COLOUR       376
#define F_ISM          386
#define F_DONE         424                  /* s16: the parts chosen (1 the character; 0x197 all its own) */
#define F_PAD_SLOT     775                  /* s8: its pad, which its marker's picture goes by */
#define F_CURSOR_ON    824                  /* u32: its cursor runs this frame */
#define PARTS          0x197
#define SIDE_LIST_0    0x09517A28u          /* the sides' lists, handed to the cursors */
#define SIDE_LIST_1    0x09517A50u
#define POOL           0x09512770u          /* the display tasks: 32 of 0xC0 bytes */
#define TASK_SELECT    0x47
#define T_KIND         2
#define T_TYPE         3
#define T_WHICH        10                   /* u8: which of its type */
#define T_PALETTE_KIND 12                   /* s8: 0 its picture's palette line, -1 that plus T_PALETTE, 1 line T_PALETTE (object/sprite_cache.c) */
#define T_PALETTE      13
#define T_X            18                   /* s16: its middle, in the text's units */
#define T_Y            22                   /* s16: up from row 0xF0 of the 224 */
#define T_PLAYER       92                   /* u32: the fighter it follows */
#define T_PLACE        112                  /* s16: a portrait's or marker's place among the boxes; a frame's pad */
#define T_PAD_COPY     121                  /* u8: a frame's pad again */
#define TASKS_FREE     0x095176F3u          /* s8: how many of the pool are free */
#define TYPE_FRAME     4
#define TYPE_PORTRAIT  5
#define TYPE_MARKER    6
#define BOX_X_OUTER_LEFT  40                /* the boxes' places across (the game's: 40 and 80, 304 and 344) */
#define BOX_X_OUTER_RIGHT 344
#define PAD_HELD       0x08A0E074u          /* by slot: a pointer to that pad's held buttons, as the fighters take them */
#define PALETTE_RAM    0x092DF980u          /* 32 bytes a palette line */
#define PALETTES_DIRTY 0x092E0980u
#define LINE_1P        22                   /* the markers' and frames' lines: 1P's, then 2P's and 3P's */
#define LINE_3P        24
#define LINE_4P        44                   /* ours: a line the select screen leaves empty */
#define HOST_START     0x0008u              /* the host's buttons */
#define HOST_RIGHT     0x0020u
#define HOST_LEFT      0x0080u
#define HOST_FACE      0xF000u              /* triangle, circle, cross, square */

void f_08822EAC(Cpu *c);                    /* (kind, type): a display task made, or 0 */
void f_088A225C(Cpu *c);                    /* (fighter, other, list, 0): a box's cursor, select/battle_select.c */
void f_088A1F38(Cpu *c);                    /* (fighter): the X-ISM character for the ISM chosen */
void f_088A1ED8(Cpu *c);                    /* (a, b): b takes the next colours if it is a's character in a's */
int hooks_pad_plugged(int p), hooks_pad_priority(int p), hooks_starter_pad(void);
uint32_t hooks_pad_host_buttons(int p), hooks_pad4_held(void);
void twox_fourth_is(int character, int ism, int colour);

static int select_up(void) { return freeplus_two_on_two() && RH(GAME + G_SCREEN) == 1; }
static int starter_right(void) { return (int8_t)RB(GAME + G_PRESENT) == 2; }   /* player 2 started alone: the pair is on the right */

enum { OUT, SIDE, IN };
static int8_t owner[4] = { 0, 1, 2, 3 };    /* the pad whose label box n carries */
#define SS_PADS_MAX 8                       /* SIDE SELECT takes up to eight pads (Dan, 9 Dec: TEAM's four a side, VARIABLE's three) */
static int ss_pads = 4, ss_a_side = 2;      /* this mode's: four pads, two a side */
static int8_t state[SS_PADS_MAX];           /* each pad: OUT, picking its SIDE, or IN */
static uint32_t host_now[SS_PADS_MAX], host_before[SS_PADS_MAX];   /* and as the host has them */
extern uint32_t rt_pad_buttons[8];
/* The seats (Dan, 10 Dec): "pad" p here (state[p], owner[], the game's slot p, the label pP) is seat p, not
   host pad p. Whoever started the mode (any of pads 1 - 8) has the starter's seat (1P, or 2P when it started
   on the 2P side), and the seats fill in the order other pads press Start, whichever pads they are: pad 6
   joining next is 2P. seat[p] is the host pad in seat p, -1 a free seat (the computer's). hooks.c feeds the
   game's slots by it (hooks_slot_host), so the fight's buttons, the pause's title and P<n> CONFIG all go by
   the pad in the seat. Pad 1 starting and pad 2 joining: seat k is pad k, as before. */
static int8_t seat[4] = { -1, -1, -1, -1 };
static int seats_on;                        /* from the first SIDE SELECT until FREE BATTLE+ is left */
static int free_start = -1;                 /* this frame: a host pad in no seat, plugged in, that pressed Start */
/* 2XVARIABLE BATTLE's TAG row (Dan, 11 Dec; first called ASSIST, as the names here still are): a person alone on a side says who plays its partner, PLAYER
   (itself: it plays whichever of the pair is on the stage, as before) or COM (the computer plays the
   partner, and tags by its own rule, twovar.c). Asked on the select screen once the sides are dealt, under
   the side's boxes, before that person's cursors start: left and right change it, Cross confirms. Two people
   on a side are not asked. Kept by seat from one match to the next. */
static int8_t assist_com[4], asking[4];
static void nobody_joined(void) {
    memset(state, OUT, sizeof state);
    for (int i = 0; i < 4; i++) { owner[i] = (int8_t)i; seat[i] = -1; }
    memset(assist_com, 0, sizeof assist_com); memset(asking, 0, sizeof asking);
    seats_on = 0;
}
static int seated(int h) { for (int k = 0; k < 4; k++) if (seat[k] == h) return 1; return 0; }
static int starter_pad(void);
/* The seats fill in JOIN order. 2XVARIABLE BATTLE and 2X DRAMATIC BATTLE (Dan, 10 Dec): the starter's pair
   first (1P, its 2P coming along with it), the next pad the other pair (3P, 4P with it), then the pairs'
   second seats (2XVARIABLE's third pad takes over 3P instead: third_takes_3p) */
static int seat_next_free(void) {
    int s = starter_pad(), order[4] = { 0, 1, 2, 3 };
    if (two_on_two) { order[0] = s; order[1] = s < 2 ? 2 : 0; order[2] = s ^ 1; order[3] = s < 2 ? 3 : 1; }
    for (int j = 0; j < 4; j++) if (seat[order[j]] < 0) return order[j];
    return -1;
}
/* how many host pads in no seat are plugged in (that many free seats say JOIN, the rest COM) */
int hooks_host_plugged(int h);
static int joinable(void) { int n = 0; for (int h = 0; h < HOST_PADS; h++) n += !seated(h) && hooks_host_plugged(h); return n; }
/* hooks.c (hooks_slot_host): the host pad feeding the game's slot k (3 the fourth fighter) on FREE BATTLE+,
   -2 none of ours. A free seat is fed by a pad in no seat (the n-th free seat by the n-th such pad), as the
   slots of the pads that aren't playing always were. */
int freeplus_seat_host(int k) {
    if (!seats_on || !freeplus_on() || k < 0 || k > 3) return -2;
    if (seat[k] >= 0) return seat[k];
    int n = 0;
    for (int j = 0; j < k; j++) n += seat[j] < 0;
    for (int h = 0; h < HOST_PADS; h++) if (!seated(h) && n-- == 0) return h;
    return HOST_PADS - 1;
}
/* a host pad in no seat takes the next free seat: its number logged, -1 none free */
static int take_seat(int h, const char *how) {
    int k = seat_next_free();
    if (k < 0) return -1;
    seat[k] = (int8_t)h;
    host_now[k] = host_before[k] = rt_pad_buttons[h];   /* (its Start is spent) */
    rt_log("free+: pad %d joined (%s), seat %dP", h + 1, how, k + 1);
    return k;
}
static int8_t side_of[SS_PADS_MAX], locked[SS_PADS_MAX];        /* SIDE SELECT: each pad's side (-1 the middle, 0 left, 1 right), and locked there */
static uint32_t held[4], before[4];         /* each pad's buttons as the game has them, this frame and the last */
static int box_x[4], box_y[4];              /* each box's middle, as its marker has it */

static int starter_pad(void) { return starter_right() ? 1 : 0; }
static int box_of(int pad) { for (int i = 0; i < 4; i++) if (owner[i] == pad) return i; return 0; }
static int blink_on(void) { return (rt_vblank_count() / 30) % 2 == 0; }
/* the pad that chooses for box i: its own once it has joined, else its side's person's, else the starter's */
static int driver(int i) {
    int p = owner[i], q = owner[i ^ 1];
    return state[p] != OUT ? p : state[q] != OUT ? q : starter_pad();
}
/* padicons.c (PAD ICONS): on FREE BATTLE+'s select, the game pad (0 - 3, 3 the fourth) choosing for box
   object f; -1 none; -2 not this select */
int freeplus_box_pad(uint32_t f) {
    if (!select_up()) return -2;
    int i = f >= FIGHTER(0) ? (int)((f - FIGHTER(0)) / 0x498u) : 4;
    if (i > 3) return -1;
    int p = driver(i);
    return state[p] == IN ? p : -1;
}
/* padicons.c (PAD ICONS): on FREE BATTLE+'s select, whether box object f is a joined pad's own (1), not (a
   computer's box another pad chooses for, 0), or -2 not this select: only a joined box has a bubble under it */
int freeplus_box_joined(uint32_t f) {
    if (!select_up()) return -2;
    int i = f >= FIGHTER(0) ? (int)((f - FIGHTER(0)) / 0x498u) : 4;
    if (i > 3) return 0;
    if (state[owner[i]] == IN) return 1;
    return tags && state[owner[i ^ 1]] == IN && !assist_com[owner[i ^ 1]];   /* 2XVARIABLE BATTLE: a person alone on a side has both its boxes */
}
/* hooks.c: the pad that plays fighter i in the fight, -1 the computer */
static int own_pad(int i) { return i >= 0 && i < 4 && state[owner[i]] != OUT ? owner[i] : -1; }
/* In 2XVARIABLE BATTLE a person alone on a side plays whichever of its pair is on the stage, as VARIABLE
   BATTLE's one player does: the partner takes its mate's pad, on both sides. (The game's own sharing, every
   fighter of the Variable kinds reading the starter's slot, is only right while the starter is that side's
   person: with the starter on the 3P side, 1P's tag brought 2P in under the starter's pad, Dan 11 Dec) */
int freeplus_fighter_pad(int i) {
    int p = own_pad(i);
    if (p < 0 && tags && i >= 0 && i < 4 && !assist_com[owner[i ^ 1]]) p = own_pad(i ^ 1);
    return p;
}
/* 2XVARIABLE BATTLE's SIDE SELECT: a seat nobody has joined goes along with its pair's first seat (2P with
   1P, 4P with 3P) while that one's person is in and its side has room: the side it is shown on, -1 none */
static int companion_side(int p) {
    if (!two_on_two || p >= 4 || state[p] != OUT) return -1;   /* (2X DRAMATIC's SIDE SELECT too, Dan 10 Dec) */
    int q = p ^ 1;
    if (state[q] == OUT || side_of[q] < 0) return -1;
    int there = 0;
    for (int k = 0; k < 4; k++) there += k != q && state[k] != OUT && side_of[k] == side_of[q];
    return there ? -1 : side_of[q];
}
static int unjoined_side(int p);
/* 2XVARIABLE BATTLE (Dan, 10 Dec): a pair is all people or all computer, never a person with a computer
   partner (it couldn't know when to tag). A seat nobody has joined on SIDE SELECT is the person's on the side
   it is shown on, or in the middle its pair's: the seat of that person, -1 none (then it says COM) */
static int person_of(int p) {
    if (!tags || p >= 4 || state[p] != OUT) return -1;
    int s = unjoined_side(p);
    if (s < 0) return state[p ^ 1] != OUT ? p ^ 1 : -1;
    for (int k = 0; k < 4; k++) if (state[k] != OUT && side_of[k] == s) return k;
    return -1;
}
/* 2XVARIABLE BATTLE (Dan, 10 Dec): a seat nobody has joined, once two people are on one side, can only be on
   the other: it jumps across there. Else its pair's side (companion_side), else -1 the middle */
static int unjoined_side(int p) {
    int cs = companion_side(p);
    if (cs >= 0 || p >= 4 || state[p] != OUT) return cs;   /* (2X DRAMATIC too: the same one assignment left) */
    int n[2] = { 0, 0 };
    for (int k = 0; k < 4; k++) if (state[k] != OUT && side_of[k] >= 0) n[side_of[k]]++;
    return n[0] >= 2 ? 1 : n[1] >= 2 ? 0 : -1;
}

/* hooks.c, once a frame after the pads are read: each seat's buttons, and a pad in no seat pressing Start;
   in a fight such a pad takes the next free seat's fighter with Start when its PRIORITY is PLAYER */
#define PADS 0x08E75BA0u                    /* the game's three slots, 0x2C bytes each: +12 and +20 the new presses */
void freeplus_pads_frame(int fight) {
    static uint32_t was[HOST_PADS];
    free_start = -1;
    /* A pad in a seat pressing Start again joins nothing (Dan, 11 Dec). Nor does a pad in no seat whose Start
       comes in the very frame a seated pad's does: one controller the host shows twice, not a second person */
    int seated_start = 0;
    for (int h = 0; h < HOST_PADS; h++) seated_start |= two_on_two && seated(h) && (rt_pad_buttons[h] & ~was[h] & HOST_START);
    for (int h = 0; h < HOST_PADS; h++) {
        if (seats_on && free_start < 0 && !seated_start && (rt_pad_buttons[h] & ~was[h] & HOST_START) && !seated(h) && hooks_host_plugged(h)) free_start = h;
        was[h] = rt_pad_buttons[h];
    }
    for (int p = 0; p < 4; p++) {
        host_before[p] = host_now[p]; host_now[p] = hooks_pad_host_buttons(p);
        before[p] = held[p]; held[p] = (p == 3 ? hooks_pad4_held() : RW(RW(PAD_HELD + 4u * (uint32_t)p))) & 0xFFFF;
    }
    if (!fight || free_start < 0 || !(free_start < 4 && hooks_pad_priority(free_start))) return;   /* (PRIORITY: pads 1 - 4 have one) */
    int p = take_seat(free_start, "Start, in the fight");
    if (p < 0) return;
    state[p] = IN;
    if (p < 3) { WW(PADS + 0x2Cu * (uint32_t)p + 12, 0); WW(PADS + 0x2Cu * (uint32_t)p + 20, 0); }   /* (that Start doesn't pause too) */
    rt_log("free+: it takes over fighter %d", box_of(p) + 1);
    free_start = -1;
}

static uint32_t call(Cpu *c, void (*fn)(Cpu *), uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
    uint32_t keep[32], r;
    memcpy(keep, c->r, sizeof keep);
    c->r[4] = a0; c->r[5] = a1; c->r[6] = a2; c->r[7] = a3;
    fn(c);
    r = c->r[2];
    memcpy(c->r, keep, sizeof keep);
    return r;
}

/* objects_17_by_layout (0x088A4B30, task/fight_round.c), after: the select screen starts, its three boxes'
   pieces made; the fourth's the same way (the frame and its second, the marker, the portrait, the marker's
   second). The labels are back at home; whoever had joined is still in, and picks a side again. */
int freeplus_select_tasks(Cpu *c, uint32_t a0, int after) {
    (void)a0;
    if (!after || !freeplus_two_on_two()) return 0;
    static const uint8_t pieces[5][2] = { { TYPE_FRAME, 0 }, { TYPE_FRAME, 1 }, { TYPE_MARKER, 0 }, { TYPE_PORTRAIT, 0 }, { TYPE_MARKER, 1 } };
    for (int p = 0; p < 4; p++) { owner[p] = (int8_t)p; box_x[p] = 0; if (state[p] == IN) state[p] = SIDE; side_of[p] = -1; locked[p] = 0; asking[p] = 0; }
    int anyone = 0;
    for (int p = 0; p < 4; p++) anyone |= seat[p] >= 0;
    if (!seats_on || !anyone) { seats_on = 1; seat[starter_pad()] = (int8_t)hooks_starter_pad(); }   /* (the seats kept from one fight to the next) */
    if (seat[starter_pad()] >= 0) state[starter_pad()] = SIDE;
    siding = 1;
    WB(FIGHTER(3) + F_PAD_SLOT, 2);
    if ((int8_t)RB(TASKS_FREE) < 5) { rt_warn("free+: no room for the fourth box's pieces"); return 0; }
    for (int i = 0; i < 5; i++) {
        uint32_t t = call(c, f_08822EAC, TASK_SELECT, pieces[i][0], 0, 0);
        if (!t) break;
        WW(t + T_PLAYER, FIGHTER(3));
        WB(t + T_WHICH, pieces[i][1]);
    }
    rt_log("free+: the select screen's four boxes");
    return 0;
}

/* dportrait_start / dmarker_start (0x088A8070, 0x088A8254, select/battle_display.c), after: a box's portrait
   or marker has taken its place from the game's table by line-up and box; the table has none for the
   fourth box: the outer place on the opponent's side */
int freeplus_box_start(Cpu *c, uint32_t task, int after) {
    (void)c;
    if (!after || !freeplus_two_on_two() || RW(task + T_PLAYER) != FIGHTER(3)) return 0;
    WH(task + T_PLACE, 3);
    WH(task + T_X, starter_right() ? BOX_X_OUTER_LEFT : BOX_X_OUTER_RIGHT);
    return 0;
}

/* box_on_right (0x088A4EB4), after: the fourth box is on the opponent's side */
int freeplus_select_box_right(Cpu *c, uint32_t f, int after) {
    if (after && f == FIGHTER(3) && freeplus_two_on_two()) c->r[2] = starter_right() ? 0 : 1;
    return 0;
}

/* expected_done (0x088A1D30), after: all four boxes choose */
int freeplus_select_expected(Cpu *c, uint32_t a0, int after) {
    (void)a0;
    if (after && select_up()) c->r[2] = 0xF;
    return 0;
}

/* free_battle_turn (0x088A5600), in its place: whose cursors run. The game has its three take turns in this
   kind; ours has none while SIDE SELECT is up, and then one for each pad that is in, all at once (Dan, 9
   Dec). A pad's cursor goes over the boxes it chooses for, its own first, then the computer's: their
   characters, then each box's own rows, and last the rows that end each box's choosing (Dan, 9 Dec: a
   side's characters before the other options). */
int freeplus_select_turn(Cpu *c, uint32_t a0, int after) {
    (void)c; (void)a0;
    if (after || !select_up()) return 0;
    int run[4] = { 0, 0, 0, 0 };
    uint32_t done = RH(GAME + G_DONE);
    for (int d = 0; d < 4 && !siding; d++) {
        int chain[4], n = 0;
        if (state[d] != IN) continue;
        chain[n++] = box_of(d);
        for (int i = 0; i < 4; i++) if (i != chain[0] && driver(i) == d) chain[n++] = i;
        int ended[4], parts[4], picked[4], all_picked = 1, all_parts = 1;
        for (int k = 0; k < n; k++) {
            uint32_t f = FIGHTER(chain[k]);
            ended[k] = (done >> ((int8_t)RB(f + F_SLOT) & 31)) & 1;
            parts[k] = (RH(f + F_DONE) & PARTS) == PARTS;
            picked[k] = RH(f + F_DONE) & 1;
            all_picked &= picked[k]; all_parts &= parts[k];
        }
        const int *stage = !all_picked ? picked : !all_parts ? parts : ended;
        for (int k = 0; k < n; k++) if (!stage[k]) { run[chain[k]] = 1; break; }
    }
    for (int i = 3; i >= 0; i--) WW(FIGHTER(i) + F_CURSOR_ON, (uint32_t)run[i]);
    return 1;
}

/* box_pad_pressed / box_pad_held (0x088A507C, 0x088A5100, select/battle_select.c), in their place: the
   buttons a box's cursor reads are its driver's, and none while that pad is still picking its side */
static uint32_t box_buttons(uint32_t f, int pressed) {
    int i = f >= FIGHTER(0) ? (int)((f - FIGHTER(0)) / 0x498u) : 4;
    if (i > 3) return 0;
    int p = driver(i);
    if (state[p] != IN) return 0;
    return pressed ? held[p] & ~before[p] : held[p];
}
int freeplus_select_pressed(Cpu *c, uint32_t f, int after) {
    if (after || !select_up()) return 0;
    c->r[2] = box_buttons(f, 1);
    return 1;
}
int freeplus_select_held(Cpu *c, uint32_t f, int after) {
    if (after || !select_up()) return 0;
    c->r[2] = box_buttons(f, 0);
    return 1;
}

/* Our palette lines (44 on: the select screen leaves them empty). 4P's is 3P's, whose pictures 4P's are, its
   greens made yellows, so the square has the same dark middle, bright rim and glow as the others' (Dan, 9
   Dec); the letters' outline its darkest yellow. 3P's is the game's with the letters' outline its darkest green. A picture is cached by its palette line (object/
   sprite_cache.c), so a line of its own is also a copy of the picture of its own, whose label we draw
   (freeplus_picture): 4P's frame has a line for each place its label can take, and each pad's frame one more
   for the four labels in one box. */
enum { LINE_4P_BOTTOM = LINE_4P + 1, LINE_4P_TOP, LINE_4P_QUARTER, LINE_QUARTER /* + pad, 1P - 3P */, LINE_3P_OURS = LINE_QUARTER + 3 };
/* the letters' outlines (Dan, 9 Dec): as dark as the darkest of the pad's square. A line's colours 2 - 12 are
   the square's, from dark to bright, and the game's outline (colour 14) is a shade under the darkest: 1P's
   10 0 0 under 12 2 2, 2P's 0 4 12 under 2 4 14. 3P's has 1P's brown-red in the game; ours are made the same
   way from 3P's green and 4P's yellow, each frame, so they fade with the screen. */
static uint32_t outline_3p, outline_4p;
static uint32_t darkest(int line) {
    uint32_t p = RH(PALETTE_RAM + 32u * (uint32_t)line + 2 * 2), r = p & 31, g = (p >> 5) & 31, b = (p >> 10) & 31;
    r = r > 2 ? r - 2 : 0; g = g > 2 ? g - 2 : 0; b = b > 2 ? b - 2 : 0;
    return (p & 0x8000) | b << 10 | g << 5 | r;
}
static void line_copy(int to_line, int from_line, int yellow, uint32_t outline) {
    uint32_t from = PALETTE_RAM + 32u * (uint32_t)from_line, to = PALETTE_RAM + 32u * (uint32_t)to_line;
    int changed = 0;
    for (uint32_t q = 0; q < 16; q++) {
        uint32_t p = RH(from + 2 * q);
        if (yellow && q >= 1 && q <= 12) {
            uint32_t r = p & 31, g = (p >> 5) & 31, b = (p >> 10) & 31, v = r > g ? r : g;
            v = v + v / 4; if (v > 31) v = 31;
            p = (p & 0x8000) | (b / 2) << 10 | v << 5 | v;
        }
        if (outline && q == 14) p = (p & 0x8000) | (outline & 0x7FFF);
        if (RH(to + 2 * q) != p) { WH(to + 2 * q, p); changed = 1; }
    }
    if (changed) WW(PALETTES_DIRTY, 1);
}
static void our_lines(void) {
    outline_3p = darkest(LINE_3P);
    const uint32_t grey = 6 | 6 << 5 | 7 << 10;      /* ALL's outline: a dark grey, no pad's colour (Dan, 9 Dec) */
    for (int k = 0; k < 4; k++) line_copy(LINE_4P + k, LINE_3P, 1, LINE_4P + k == LINE_4P_QUARTER ? grey : outline_4p);
    outline_4p = darkest(LINE_4P);
    for (int p = 0; p < 3; p++) line_copy(LINE_QUARTER + p, LINE_1P + p, 0, grey);
    line_copy(LINE_3P_OURS, LINE_3P, 0, outline_3p);
}

/* each box's pieces show its pad: the frame and the marker go by the pad's number for their pictures and
   palette line (1P - 3P the game's); 4P's are 3P's on our yellow line. A frame has its label at a height of
   its pad's (2P's at the top, 3P's in the middle, 1P's at the bottom), so that frames on one box of the grid
   all show. 4P's is in the middle too, unless 3P's frame is on the same box: then at the bottom, or at the
   top if 1P's is there as well. With all four on one box every frame says ALL, in the middle, in a dark grey
   outline (Dan, 9 Dec). */
static int label(int pad) { return pad < 3 ? pad : 2; }
static void labels(void) {
    int shown[4] = { 0, 0, 0, 0 }, fx[4], fy[4], with[3], quarters, line_4p = LINE_4P;
    our_lines();
    for (int i = 0; i < 4; i++) WB(FIGHTER(i) + F_PAD_SLOT, (uint32_t)label(owner[i]));
    for (int pass = 0; pass < 2; pass++) {
        if (pass) {
            for (int p = 0; p < 3; p++) with[p] = shown[3] && shown[p] && fx[p] == fx[3] && fy[p] == fy[3];
            quarters = with[0] && with[1] && with[2];
            if (with[2]) line_4p = with[0] ? LINE_4P_TOP : LINE_4P_BOTTOM;
        }
        for (uint32_t n = 0; n < 32; n++) {
            uint32_t o = POOL + 0xC0u * n, f = RW(o + T_PLAYER);
            if (!RB(o) || RB(o + T_KIND) != TASK_SELECT || f < FIGHTER(0) || f > FIGHTER(3)) continue;
            int type = RB(o + T_TYPE), i = (int)((f - FIGHTER(0)) / 0x498u), p = owner[i], lab = label(p), first = !RB(o + T_WHICH);
            if (type != TYPE_FRAME && type != TYPE_MARKER) continue;
            if (!pass) {
                int x = (int16_t)RH(o + T_X), y = 0xF0 - (int16_t)RH(o + T_Y);
                if (!first) continue;
                if (type == TYPE_MARKER) { box_x[i] = x; box_y[i] = y; }
                else if ((RH(f + F_DONE) & 1) || RW(f + F_CURSOR_ON)) { shown[p] = 1; fx[p] = x; fy[p] = y; }
                continue;
            }
            if (type == TYPE_FRAME) { WH(o + T_PLACE, (uint32_t)lab); WB(o + T_PAD_COPY, (uint32_t)lab); }
            int line = p == 3 ? LINE_4P : p == 2 ? LINE_3P_OURS : -1;
            if (type == TYPE_FRAME && first) {
                if (quarters) line = p == 3 ? LINE_4P_QUARTER : LINE_QUARTER + p;
                else if (p == 3) line = line_4p;
            }
            if (line >= 0) { WB(o + T_PALETTE_KIND, 1); WB(o + T_PALETTE, (uint32_t)line); }
            else { WB(o + T_PALETTE_KIND, lab ? 0xFF : 0); WB(o + T_PALETTE, (uint32_t)lab); }
        }
    }
}

/* the game's sounds (0x0887C4CC: channel, id, 0xC0), as the menus' */
void f_0887C4CC(Cpu *c);
#define SND_CONFIRM 0x39
#define SND_CANCEL  0x2F
static void sound(Cpu *c, int id) {
    uint32_t keep[32]; memcpy(keep, c->r, sizeof keep);
    c->r[4] = 0; c->r[5] = (uint32_t)id; c->r[6] = 0xC0; c->r[31] = 0x0888C5B0u; f_0887C4CC(c);
    memcpy(c->r, keep, sizeof keep);
}
static int unpicked(int i) { return RB(FIGHTER(i) + F_STATE) <= 1 && !(RH(FIGHTER(i) + F_DONE) & 1); }
/* After SIDE SELECT (Dan, 9 Dec): a pad that missed it, or was plugged in since, can still join. Its label's
   box says JOIN until the box's character is chosen, and Start takes the box. */
static void late_joins(Cpu *c) {
    int can = joinable();
    for (int i = 0; i < 4 && can > 0; i++) {   /* (the boxes in order: as many say JOIN as there are pads to join) */
        int p = owner[i];
        if (state[p] != OUT || seat[p] >= 0 || !unpicked(i) || !box_x[i]) continue;
        can--;
        if (free_start >= 0 && seat_next_free() == p) {   /* (the free seats fill in order) */
            take_seat(free_start, "Start, late"); free_start = -1;
            state[p] = IN; sound(c, SND_CONFIRM);
        } else if (blink_on()) put(P_JOIN, (float)box_x[i], (float)box_y[i] - 5);
    }
}

/* SIDE SELECT is over: the boxes dealt. The left side's boxes are the pair's unless player 2 started alone. */
static void sides_settled(void) {
    int left = starter_right() ? 2 : 0, n[2] = { 0, 0 }, taken[4] = { 0, 0, 0, 0 };
    for (int p = 0; p < 4; p++) {
        if (state[p] != SIDE) continue;
        int b = (side_of[p] ? 2 - left : left) + n[side_of[p]]++;
        owner[b] = (int8_t)p; taken[b] = 1; state[p] = IN;
        rt_log("free+: seat %dP (pad %d) is on the %s side, box %d", p + 1, seat[p] + 1, side_of[p] ? "right" : "left", b + 1);
    }
    for (int p = 0; p < 4; p++) {              /* 2XVARIABLE BATTLE: an unjoined seat with its pair's person */
        int s = companion_side(p);
        if (s < 0 || state[p] == IN) continue;
        int b = (s ? 2 - left : left) + n[s];
        if (n[s] >= 2 || taken[b]) continue;
        n[s]++; owner[b] = (int8_t)p; taken[b] = -1;
    }
    for (int b = 0; b < 4; b++) if (taken[b] < 0) taken[b] = 2;   /* (placed: not to be dealt again) */
    for (int p = 0, b = 0; p < 4; p++) {
        if (state[p] == IN) continue;
        int placed = 0;
        for (int k = 0; k < 4; k++) placed |= taken[k] == 2 && owner[k] == p;
        if (placed) continue;
        while (taken[b]) b++;
        owner[b] = (int8_t)p; taken[b] = 1;
    }
    siding = 0;
    for (int p = 0; p < 4; p++) asking[p] = (int8_t)(tags && state[p] == IN && state[owner[box_of(p) ^ 1]] == OUT);
}

static void assist_step(Cpu *c);
/* SIDE SELECT, once a frame after the cursors would have run (so the button that locks the last side is not
   also a box's first choice): joining with Start, a side with left and right, Cross locks, Circle unlocks */
#define SS_SETTLE   40                      /* frames */
#define HOST_CIRCLE 0x2000u
#define HOST_CROSS  0x4000u
/* 2XVARIABLE BATTLE (Dan, 10 Dec): the third pad to press Start takes over the second pair's 3P, which
   snaps back to the middle with GO! for it to choose its side; the pair's person keeps 4P, where it was */
static void third_takes_3p(void) {
    int q1 = starter_pad() < 2 ? 2 : 0, q2 = q1 + 1;
    if (!tags || free_start < 0 || seat[q1] < 0 || seat[q2] >= 0 || state[q1] == OUT) return;
    seat[q2] = seat[q1]; state[q2] = state[q1]; side_of[q2] = side_of[q1]; locked[q2] = locked[q1];
    host_now[q2] = host_now[q1]; host_before[q2] = host_before[q1];
    seat[q1] = -1; state[q1] = OUT; side_of[q1] = -1; locked[q1] = 0;
    rt_log("free+: pad %d moves to seat %dP, for the pad joining", seat[q2] + 1, q2 + 1);
}
static void pads_step(Cpu *c) {
    int in = 0, all = 1;
    third_takes_3p();
    for (int p = 0; p < ss_pads; p++) {
        uint32_t pressed = host_now[p] & ~host_before[p];
        if (state[p] == OUT) {
            if (p < 4 && free_start >= 0 && seat_next_free() == p) {   /* the next free seat taken by whoever pressed Start */
                take_seat(free_start, "Start"); free_start = -1;
                state[p] = SIDE; side_of[p] = -1; locked[p] = 0; sound(c, SND_CONFIRM);
            }
        } else if (locked[p]) {
            if (pressed & HOST_CIRCLE) { locked[p] = 0; sound(c, SND_CANCEL); }
        } else if ((pressed & HOST_CIRCLE) && p < 4 && seat[p] >= 0) {
            /* Circle with no side locked: the pad bows out, its seat free for another pad's Start (or its own
               again) (Dan, 11 Dec) */
            rt_log("free+: pad %d leaves seat %dP", seat[p] + 1, p + 1);
            seat[p] = -1; state[p] = OUT; side_of[p] = -1; assist_com[p] = 0; sound(c, SND_CANCEL);
        } else {
            int to = side_of[p];
            if (pressed & HOST_LEFT) to = to == 1 ? -1 : 0;
            else if (pressed & HOST_RIGHT) to = to == 0 ? -1 : 1;
            if (to != side_of[p] && to >= 0) {       /* two a side */
                int there = 0;
                for (int q = 0; q < ss_pads; q++) there += q != p && state[q] != OUT && side_of[q] == to;
                if (there >= ss_a_side) to = side_of[p];
            }
            side_of[p] = (int8_t)to;
            if ((pressed & HOST_CROSS) && to >= 0) { locked[p] = 1; sound(c, SND_CONFIRM); }
        }
        if (state[p] != OUT) { in++; all &= locked[p]; }
    }
    /* everyone locked: over a moment later, so the last to lock can still unlock, and a pad still join */
    static int settled_for;
    settled_for = in && all ? settled_for + 1 : 0;
    if (settled_for > SS_SETTLE) { settled_for = 0; sides_settled(); }
}

/* ---------------------------------------------------------------- SIDE SELECT's pictures */
#define TILE_PLACES  0x08A042ECu            /* u32[16]: where the i-th cell of a cache page is in its texture */
#define DS_PALETTE   84                     /* u8: the draw state's palette line */
void f_0880EB84(Cpu *c);                    /* (draw state, picture, sprite): its cache page, or 0 */
/* In our texture under the words: the title and the sides' names in the game's font 2 (the menu titles'),
   the help in font 1, all in the language (the boxes' words, JOIN, GO! and OK, are the same in every one:
   Dan, 9 Dec), and each pad's square, the boxes' own markers.
   Drawn over the whole screen: the title on its banner, a side's name over each side, the help, and each
   pad's square in its row, in the middle or on its side, with its word. Made for any mode
   of several pads (Dan, 9 Dec: TEAM BATTLE's eight, VARIABLE's six): ss_pads pads, ss_a_side a side at most,
   a square and a row for each of up to eight; what a mode does with the sides is its own (sides_settled). */
#define FONT1_Y      32                     /* font 1's rows in a colour: 8 x 16 letters, 32 a row, from '!' */
#define SS_TITLE_V   48
#define SS_SIDES_V   64                     /* SIDE 1P at u 0, SIDE 2P at 128 */
#define SS_HELP_V    80                     /* two lines */
static int ss_made = -1, ss_title_w, ss_side_w[2], ss_help_w[3];
#define SS_BUTTON_V  112                    /* the Cross button at u 0, the Circle button at 16, left at 32, right at 48 */
#define FONT5_V      1728                   /* font 5 in the font's pages: 16 x 16 button symbols (0 Circle, 1 Triangle, 2 Square, 3 Cross) */
static uint16_t font5_texel(int symbol, int x, int y) {
    int v = FONT5_V + y, u = 16 * symbol + x;
    uint32_t list = RW(FONT_LIST), page = RW(list + 12u * (uint32_t)(v >> 8) + 8), pc = RW(PAGES + 0x18u * page);
    return pc ? (uint16_t)RH(pc + (uint32_t)(((v & 255) * 256 + u) * 2)) : 0;
}
static void ss_texel(int u, int v, uint16_t px) { if (u >= 0 && u < TEX_W && v >= 0 && v < TEX_H) WH(tex + (uint32_t)((v * TEX_W + u) * 2), px); }
static uint16_t font1_texel(int ch, int x, int y) {
    int i = ch - '!';
    if (i < 0 || i >= 96) return 0;
    int v = FONT_SET_H * 9 + FONT1_Y + (i / 32) * 16 + y, u = (i % 32) * 8 + x;
    uint32_t list = RW(FONT_LIST), page = RW(list + 12u * (uint32_t)(v >> 8) + 8), pc = RW(PAGES + 0x18u * page);
    return pc ? (uint16_t)RH(pc + (uint32_t)(((v & 255) * 256 + u) * 2)) : 0;
}
/* text in font 2 at (u, v), in the title's own colours or tinted (r, g, b of 31); its width, 0 with no font yet */
static int ss_big(const char *text, int u, int v, int most, int r, int g, int b) {
    int n = (int)strnlen(text, 32), drawn = 0;
    if (n > most) n = most;
    for (int i = 0; i < n; i++) for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) {
        uint16_t p = text[i] > ' ' ? font2_texel(TITLE_COLOUR, (unsigned char)text[i] - 1, x, y) : 0;   /* (the font starts at '!') */
        if (p >> 15) {
            drawn = 1;
            if (r >= 0) {
                int pr = p & 31, pg = (p >> 5) & 31, pb = (p >> 10) & 31, l = pr > pg ? pr : pg;
                if (pb > l) l = pb;
                p = lit(p) ? (uint16_t)(0x8000 | (r * l / 31) | (g * l / 31) << 5 | (b * l / 31) << 10) : (uint16_t)(0x8000 | 1 | 1 << 5 | 3 << 10);
            }
        }
        ss_texel(u + 16 * i + x, v + y, p);
    }
    return drawn ? 16 * n : 0;
}
static int ss_small(const char *text, int u, int v, int most) {
    int n = (int)strnlen(text, 32), drawn = 0;
    if (n > most) n = most;
    for (int i = 0; i < n; i++) for (int y = 0; y < 16; y++) for (int x = 0; x < 8; x++) {
        uint16_t p = font1_texel((unsigned char)text[i], x, y);
        if (p >> 15) {
            int r = p & 31, g = (p >> 5) & 31, b = (p >> 10) & 31;
            drawn = 1;
            p = (r * 77 + g * 150 + b * 29) >> 8 >= 14 ? 0xFFFF : (uint16_t)(0x8000 | 4 | 4 << 5 | 6 << 10);
        }
        ss_texel(u + 8 * i + x, v + y, p);
    }
    return drawn ? 8 * n : 0;
}
/* The pads' squares are the select screen's own boxes (Dan, 9 Dec: the same boxes, to the pixel). While
   SIDE SELECT is up a box's marker (its square, half see-through, and the outline and label over it) is not
   drawn where the game has it: its draw state, as the game set it for that draw, is noted
   (freeplus_picture), and SIDE SELECT has the game's own cell drawer (0x08810D84, object/sprite_grid.c)
   draw it from the picture cache with that state at the pad's place and on our layer. So far for this
   mode's four boxes. */
#define DS_BYTES     96
#define DS_DEPTH_AT  44                     /* u32: index into the depths */
#define DEPTHS       0x08AE03B8u            /* u16[] */
void f_08810D84(Cpu *c);                    /* (draw state, picture, base, page): 16-pixel cells from the cache */
static struct { uint32_t ds, o, pic, base; uint8_t state[DS_BYTES]; } noted[4][2];
static void ss_note(uint32_t ds, uint32_t o, uint32_t pic, uint32_t base, int box, int which) {
    noted[box][which].ds = ds; noted[box][which].o = o; noted[box][which].pic = pic; noted[box][which].base = base;
    memcpy(noted[box][which].state, HOST(ds), DS_BYTES);
}
/* box's marker, its outline's place (x, y), the square where the game has it from there */
static void ss_box(Cpu *c, int box, int x, int y) {
    for (int k = 1; k >= 0; k--) {
        uint32_t ds = noted[box][k].ds, depth;
        uint8_t keep[DS_BYTES];
        if (!ds || !noted[box][0].ds) continue;
        memcpy(keep, HOST(ds), DS_BYTES); memcpy(HOST(ds), noted[box][k].state, DS_BYTES);
        WH(ds + 0, (uint32_t)(x + (int16_t)RH(ds + 0) - (int16_t)(noted[box][0].state[0] | noted[box][0].state[1] << 8)));
        WH(ds + 2, (uint32_t)(y + (int16_t)RH(ds + 2) - (int16_t)(noted[box][0].state[2] | noted[box][0].state[3] << 8)));
        depth = DEPTHS + 2 * RW(ds + DS_DEPTH_AT);
        uint32_t keep_depth = RH(depth);
        WH(depth, LAYER);
        uint32_t page = call(c, f_0880EB84, ds, noted[box][k].pic, noted[box][k].o, 0);
        if (page) call(c, f_08810D84, ds, noted[box][k].pic, noted[box][k].base, page);
        WH(depth, keep_depth);
        memcpy(HOST(ds), keep, DS_BYTES);
    }
}
static int ss_make(void) {
    int gen = translations_generation();
    if (ss_made == gen) return 1;
    char name[2][24];
    const char *side = translations_text_of("SIDE");
    snprintf(name[0], sizeof name[0], "%.5s 1P", side); snprintf(name[1], sizeof name[1], "%.5s 2P", side);
    for (int v = SS_TITLE_V; v < TILE2_V; v++) for (int u = 0; u < TEX_W; u++) ss_texel(u, v, 0);   /* (not the second tile) */
    ss_title_w = ss_big(translations_text_of("SIDE SELECT"), 0, SS_TITLE_V, 16, -1, 0, 0);
    ss_side_w[0] = ss_big(name[0], 0, SS_SIDES_V, 8, 10, 18, 31);
    ss_side_w[1] = ss_big(name[1], 128, SS_SIDES_V, 8, 31, 8, 10);
    ss_help_w[0] = ss_small(translations_text_of("CHOOSE A SIDE"), 0, SS_HELP_V, 20);
    ss_help_w[1] = ss_small(translations_text_of("CONFIRM"), 0, SS_HELP_V + 16, 15);
    ss_help_w[2] = ss_small(translations_text_of("CHANGE"), 128, SS_HELP_V + 16, 15);
    static const uint8_t symbols[4] = { 3, 0, 6, 7 };   /* the game's own Cross, Circle, left and right (font 5, BUTTON CONFIG's) */
    for (int k = 0; k < 4; k++)
        for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) ss_texel(16 * k + x, SS_BUTTON_V + y, font5_texel(symbols[k], x, y));
    if (ss_title_w && ss_side_w[0] && ss_help_w[0]) ss_made = gen;      /* (else the fonts aren't loaded yet: again next frame) */
    return ss_title_w != 0;
}
/* texels (u, v, w, h) as they are, their middle at (x, y): a texel is a point across and 224 / 272 of one down */
static void ss_put(Cpu *c, int u, int v, int w, int h, float x, float y) {
    float fh = h * 224.0f / 272.0f;
    quad(c, u, v, w, h, (float)(int)(x - w / 2.0f + 0.5f), y - fh / 2, (float)w, fh, 0xFFFFFFFFu, 0xFFFFFFFFu);
}
#define SS_LEFT_X   72
#define SS_MID_X    192
#define SS_RIGHT_X  312
#define SS_PANEL_1P 0xA0101850u             /* the see-through panel's 1P half (left), a dark navy (Dan, 10 Dec; was a dark grey): */
#define SS_PANEL_2P 0xA0501410u             /* its 2P half (right), a dark red; red in the low byte's place is blue here (seen, 10 Dec) */
#define SS_FOOT     0xD0100C0Cu             /* the help's band */
#define SS_BANNER   0xE88C5C5Fu             /* and its BUTTON CONFIG's banner behind the title */
#define SS_PICTURE_W  384.0f              /* the 4:3 picture across, in the 2D library's units */
#define SS_WIDE_LEFT  -48.0f              /* WIDE NATIVE: the 16:9 screen's sides */
#define SS_WIDE_RIGHT 432.0f
extern int rt_widescreen;                   /* WIDE NATIVE (widescreen.c; extensions_off.c: 0) */
#define WORD_UP     8                       /* the top of a box: its pad's bubble's middle above the box's middle, clear of its outline */
#define WORD_DOWN   3                       /* a box's word: its middle under the box's, just over its label, clear of the bubble (Dan, 10 Dec) */
#define BUBBLE_MID  5                       /* the small bubble's disc middle, down from its tile's top */
void padicons_mark(int pad, int x, int y);
static void side_select_draw(Cpu *c) {
    /* as the pause menu's BUTTON CONFIG (Dan, 9 Dec): its see-through panel over the picture, and its
       banner behind the title. Only over the picture itself (Dan, 10 Dec): NORMAL and WIDE, the 4:3
       picture (x 0 - 384), never the wallpaper's bars beside it; WIDE NATIVE, the 16:9 screen (x -48 - 432) */
    float left = rt_widescreen ? SS_WIDE_LEFT : 0.0f, right = rt_widescreen ? SS_WIDE_RIGHT : SS_PICTURE_W;
    solid(c, left, -40, SS_MID_X - left, 320, SS_PANEL_1P);   /* split at the screen's middle (the boxes' column) */
    solid(c, SS_MID_X, -40, right - SS_MID_X, 320, SS_PANEL_2P);
    solid(c, left, 4, right - left, 15, SS_BANNER);
    solid(c, left, 207, right - left, 17, SS_FOOT);        /* and a band under the help, at the bottom */
    if (!ss_make()) return;
    ss_put(c, 0, SS_TITLE_V, ss_title_w, 16, SS_MID_X, 12);
    ss_put(c, 0, SS_SIDES_V, ss_side_w[0], 16, SS_LEFT_X, 30);
    ss_put(c, 128, SS_SIDES_V, ss_side_w[1], 16, SS_RIGHT_X, 30);
    {   /* the help, one line: left and right CHOOSE A SIDE, the Cross button CONFIRM, the Circle button CHANGE */
        int icon = 16 + 2, gap = 12, total = 16 + icon + ss_help_w[0] + gap + icon + ss_help_w[1] + gap + icon + ss_help_w[2];
        float x = SS_MID_X - total / 2.0f, y = 216;
        ss_put(c, 32, SS_BUTTON_V, 16, 16, x + 8, y); x += 16;
        ss_put(c, 48, SS_BUTTON_V, 16, 16, x + 8, y); x += icon;
        ss_put(c, 0, SS_HELP_V, ss_help_w[0], 16, x + ss_help_w[0] / 2.0f, y); x += ss_help_w[0] + gap;
        ss_put(c, 0, SS_BUTTON_V, 16, 16, x + 8, y); x += icon;
        ss_put(c, 0, SS_HELP_V + 16, ss_help_w[1], 16, x + ss_help_w[1] / 2.0f, y); x += ss_help_w[1] + gap;
        ss_put(c, 16, SS_BUTTON_V, 16, 16, x + 8, y); x += icon;
        ss_put(c, 128, SS_HELP_V + 16, ss_help_w[2], 16, x + ss_help_w[2] / 2.0f, y);
    }
    /* The rows. A box is drawn by the game's drawer on the screen's own pixels, 17 to 14 of these units
       down and 5 to 4 across: only at a place a whole 14 down and 4 across from the game's own boxes' (y 60,
       x 40) does it fall on the pixels as theirs do, line for line (Dan, 9 Dec). Past four pads, 14 or 28
       apart from 60, the boxes overlapping. Four pads: 34 apart, about 4 lines between the boxes, the first box's
       top 4 lines under the SIDE headings (Dan, 10 Dec, from his mockups). */
    int step = ss_pads > 4 ? 14 * (126 / (ss_pads - 1) / 14 > 0 ? 126 / (ss_pads - 1) / 14 : 1) : 34;
    int top = ss_pads > 4 ? 60 : 54, can = joinable();
    for (int p = 0; p < ss_pads; p++) {
        int cs = unjoined_side(p);
        float x = cs >= 0 ? (cs ? SS_RIGHT_X : SS_LEFT_X) : side_of[p] < 0 || state[p] == OUT ? SS_MID_X : side_of[p] ? SS_RIGHT_X : SS_LEFT_X, y = (float)(top + step * p);
        if (p < 4) {
            ss_box(c, p, (int)x, (int)y);
            /* at its top, the small bubble of the pad in its seat, its word under it (Dan, 10 Dec: the pad
               first, then what it does; they were the other way round), none on a free seat; its 9-across
               disc centred (the tile's left 5 left of the middle) */
            if (seat[p] >= 0) padicons_mark(seat[p], (int)x - 5, (int)y - WORD_UP - BUBBLE_MID);
            else if (person_of(p) >= 0) padicons_mark(seat[person_of(p)], (int)x - 5, (int)y - WORD_UP - BUBBLE_MID);
        }
        /* its word, as the boxes', in the middle under the pad's bubble: JOIN (Start), GO! in the middle, the
           Cross button on a side, each on and off; OK once it is locked. The ways it can go beside it. */
        if (state[p] == OUT) {               /* a free seat: JOIN on as many as there are pads to join, the rest COM */
            int rank = 0;
            for (int q = 0; q < p; q++) rank += state[q] == OUT;
            if (rank < can) { if (blink_on()) put(P_JOIN, x, y + WORD_DOWN); }
            else if (person_of(p) < 0) put(P_COM, x, y + WORD_DOWN);   /* (2XVARIABLE: a person's pair's box is theirs) */
        }
        else if (locked[p]) put(P_OK, x, y + WORD_DOWN);
        else {
            if (blink_on()) { if (side_of[p] < 0) put(P_GO, x, y + WORD_DOWN); else ss_put(c, 0, SS_BUTTON_V, 16, 16, x, y + WORD_DOWN); }
            if (side_of[p] != 0) put(P_LEFT, x - 22.5f, y);      /* (their inner edges 19.5 from the middle, as before they grew) */
            if (side_of[p] != 1) put(P_RIGHT, x + 22.5f, y);
        }
    }
}

/* ASSIST's lines under a lone person's side, over its ISM's: its word and under it PLAYER or COM, both
   centred on the side's boxes as ISM and the ISM's name are, in the screen's font (the game's text, so in the
   language). It is a row of that person's own box, the one before the ISM's (Dan, 11 Dec): when the box's
   rows reach the ISM (the game's ism_enter, from anthology_select.c's wrapper) ASSIST is chosen first, up and
   down changing it and an attack button choosing, as the game's rows, with the rows' blue highlight under
   the value and PAD ICONS' bubble left of it (padicons.c), no sound and nothing blinking. A side with two
   people, or nobody, has no such row and shows nothing. */
#define BOX_PLACES   0x08A2B4C4u            /* s16 x, y by side, 36 bytes each: the heading, then the ISM's line (select/battle_select.c) */
#define TEXT_COLOUR  0x08B02716u            /* u16: the screen's text colour now */
#define ASSIST_UP    24                     /* its word's height over the ISM's line, its value a line under it (as ISM and the ISM's name) */
#define ASSIST_LINE  10
#define BOX_LETTER   12                     /* the box font's letters across, 10 of it the letter */
#define TC_GREEN     4
#define TC_RED       1
#define PAD_UP_DOWN  0xCu                   /* the game's buttons: up and down; the attack buttons */
#define PAD_ATTACKS  0x3F0u
void f_0880A6CC(Cpu *c);                    /* text: a0 string, a1 font, a2 x, a3 y, t0 colour */
void f_088A4E90(Cpu *c);                    /* battle_select.c: the sound of a row's choice */
static uint64_t assist_seen[4];             /* the frame each seat's ASSIST row last ran */
static int assist_fresh[4];                 /* its first frame: the button that chose the row before is not its own */
static void assist_text(Cpu *c, const char *t, int x, int y, int colour) {
    static uint32_t buf; static int next;
    if (!buf && !(buf = rt_alloc_ext(8 * 16, 4, "FREE BATTLE+ ASSIST texts"))) return;
    uint32_t b = buf + 16u * (uint32_t)(next++ & 7), keep[32];
    snprintf((char *)HOST(b), 16, "%.8s", t);
    memcpy(keep, c->r, sizeof keep);
    c->r[4] = b; c->r[5] = 3; c->r[6] = (uint32_t)x; c->r[7] = (uint32_t)y; c->r[8] = (uint32_t)colour; f_0880A6CC(c);
    memcpy(c->r, keep, sizeof keep);
}
static const char *assist_value(int p) { return assist_com[p] ? "COM" : translations_text_of("PLAYER"); }
static int text_width(const char *t) { return BOX_LETTER * (int)strnlen(t, 8) - 2; }
/* seat p's ASSIST: where its value starts (x, y) and its side (0 left); 0 when it has none (not alone on its side) */
static int assist_place(int p, int *x, int *y, int *side) {
    if (!tags || siding || p < 0 || p > 3 || state[p] != IN) return 0;
    int b = box_of(p), left = starter_right() ? 2 : 0;
    if (state[owner[b ^ 1]] != OUT) return 0;
    *side = (b & 2) == left ? 0 : 1;
    uint32_t at = BOX_PLACES + (uint32_t)*side * 36u + 4;       /* the ISM's word: three letters, the boxes' middle its middle */
    *x = (int16_t)RH(at) + (3 * BOX_LETTER - 2) / 2 - text_width(assist_value(p)) / 2;
    *y = (int16_t)RH(at + 2) - ASSIST_UP + ASSIST_LINE;
    return 1;
}
static int assist_running(int p) { return asking[p] && rt_vblank_count() - assist_seen[p] <= 1; }
/* anthology_select.c's wrapper of ism_enter (0x088A382C), before: box me's rows have reached the ISM. 1 while
   its person is choosing ASSIST (the ISM's row not entered yet) */
int freeplus_assist_row(Cpu *c, uint32_t me) {
    int i = me >= FIGHTER(0) && (me - FIGHTER(0)) % 0x498u == 0 ? (int)((me - FIGHTER(0)) / 0x498u) : 4, x, y, side;
    if (i > 3 || !select_up() || !tags) return 0;
    int p = owner[i];
    if (!asking[p] || !assist_place(p, &x, &y, &side)) { asking[p] = 0; return 0; }
    if (rt_vblank_count() - assist_seen[p] > 1) assist_fresh[p] = 1;
    assist_seen[p] = rt_vblank_count();
    uint32_t pressed = assist_fresh[p] ? 0 : held[p] & ~before[p];
    assist_fresh[p] = 0;
    if (pressed & PAD_ATTACKS) {
        asking[p] = 0;
        call(c, f_088A4E90, 0, 0, 0, 0);       /* the rows' own sound of a choice (Dan, 11 Dec) */
        rt_log("free+: seat %dP (pad %d) has TAG %s", p + 1, seat[p] + 1, assist_com[p] ? "COM" : "PLAYER");
        return 1;                            /* (the ISM's row from the next frame: this press is not its choice) */
    }
    if (pressed & PAD_UP_DOWN) assist_com[p] ^= 1;
    return 1;
}
/* padicons.c (PAD ICONS): box me's ASSIST is being chosen: its value's place, for the pad's bubble left of it */
int freeplus_assist_choosing(uint32_t me, int *x, int *y) {
    int i = me >= FIGHTER(0) && (me - FIGHTER(0)) % 0x498u == 0 ? (int)((me - FIGHTER(0)) / 0x498u) : 4, side;
    if (i > 3 || !select_up() || !tags || !assist_running(owner[i])) return 0;
    return assist_place(owner[i], x, y, &side);
}
/* The lines themselves, on both sides always (Dan, 11 Dec): TAG and under it who plays the side's partner.
   A side nobody is on says COM, one with two people PLAYER, neither a choice; a person alone has theirs. */
static void assist_step(Cpu *c) {
    if (!tags || siding) return;
    int left = starter_right() ? 2 : 0;
    const char *word = translations_text_of("TAG");
    for (int side = 0; side < 2; side++) {
        int first = side ? 2 - left : left, people = 0, alone = -1, x, y, sd;
        for (int b = first; b < first + 2; b++) if (state[owner[b]] == IN) { people++; alone = owner[b]; }
        const char *value = people == 0 ? "COM" : people == 2 ? translations_text_of("PLAYER") : assist_value(alone);
        if (people == 1 && assist_place(alone, &x, &y, &sd)) ;
        else {
            uint32_t at = BOX_PLACES + (uint32_t)side * 36u + 4;
            x = (int16_t)RH(at) + (3 * BOX_LETTER - 2) / 2 - text_width(value) / 2;
            y = (int16_t)RH(at + 2) - ASSIST_UP + ASSIST_LINE;
        }
        assist_text(c, word, x + text_width(value) / 2 - text_width(word) / 2, y - ASSIST_LINE, (int)(RH(TEXT_COLOUR) & 0xFF));
        assist_text(c, value, x, y, value[0] == 'C' && !strcmp(value, "COM") ? TC_RED : TC_GREEN);
    }
}

/* freeplus_draw: ASSIST's highlight while it is chosen, the rows' blue under the value: how many (draw 0), or drawn */
static int assist_bars(Cpu *c, int draw) {
    int n = 0;
    if (!select_up() || !tags) return 0;
    for (int p = 0; p < 4; p++) {
        int x, y, side;
        if (!assist_running(p) || !assist_place(p, &x, &y, &side)) continue;
        n++;
        if (!draw) continue;
        quad_layer = ROW_BAR_LAYER;
        quad(c, BLOCK_U + 1, BLOCK_V + 1, 2, 2, (float)(x - 2), (float)(y + 2), (float)(text_width(assist_value(p)) + 4), 10.0f, ROW_BAR, ROW_BAR);
        quad_layer = (float)LAYER;
    }
    return n;
}

/* entry_names (0x088A167C), before: once a frame of the screen, after the game ran its three boxes'
   cursors: the fourth's, with the opponent's list; then SIDE SELECT's pads, and the labels */
int freeplus_select_frame(Cpu *c, uint32_t a0, int after) {
    (void)a0;
    if (after || !select_up()) return 0;
    call(c, f_088A225C, FIGHTER(3), FIGHTER(2), starter_right() ? SIDE_LIST_0 : SIDE_LIST_1, 0);
    if (siding) pads_step(c); else { late_joins(c); assist_step(c); }
    labels();
    return 0;
}

/* fighters_pads (0x08820DE8, task/fight.c), after: every frame the game gives each fighter its pad slot by the
   line-up (the fourth none); on our select screen the slot is the label its box shows */
int freeplus_fighters_pads(Cpu *c, uint32_t a0, int after) {
    (void)c; (void)a0;
    if (!after || !select_up()) return 0;
    for (int i = 0; i < 4; i++) WB(FIGHTER(i) + F_PAD_SLOT, (uint32_t)label(owner[i]));
    return 0;
}

/* colours_differ (0x088A1BA4), after: everyone has chosen, and the game has given its three the X-ISM
   characters and kept their colours apart: the fourth's too, which the fight then takes (twox.c) */
int freeplus_select_colours(Cpu *c, uint32_t a0, int after) {
    (void)a0;
    if (!after || !select_up()) return 0;
    call(c, f_088A1F38, FIGHTER(3), 0, 0, 0);
    for (int pass = 0; pass < 2; pass++)
        for (int k = 0; k < 3; k++) call(c, f_088A1ED8, FIGHTER(k), FIGHTER(3), 0, 0);
    twox_fourth_is((int8_t)RB(FIGHTER(3) + F_CHARACTER), (int8_t)RB(FIGHTER(3) + F_ISM), RB(FIGHTER(3) + F_COLOUR));
    return 0;
}

/* ---------------------------------------------------------------- the labels in the pictures */
/* A frame's or a marker's first picture is 48 x 48 (3 x 3 cells of 16): a white outline (colour 15) round
   nothing, and inside it the pad's label, white letters in a dark outline (14), part of the picture. The
   game draws a picture from the picture cache, where it is kept by its data and its palette line; a picture
   drawn on one of our lines is ours alone, and we write its label there before it is drawn (the cache
   filled first, as 0x0880E150 does, if it is not yet): 4P's in the game's letters where 3P's was, or at
   the bottom or the top, or a quarter of the box in thinner letters for each pad (labels()). Every frame:
   the writing is the same each time, and a page given back and filled again has the game's label again. */
#define INK          15
#define OUTLINE      14
void f_0880E9E0(Cpu *c);                    /* (draw state, picture, base, sprite): pages taken for it */
void f_0880EE34(Cpu *c);                    /* (draw state, picture, base, page): its cells unpacked into them */

/* the game's letters (7 x 5, strokes two wide) */
static const char *const wide_4[5] = { "##..##.", "##..##.", "#######", "....##.", "....##." };
static const char *const wide_p[5] = { "######.", "##...##", "######.", "##.....", "##....." };
static const char *const all_a[5] = { ".####.", "##..##", "######", "##..##", "##..##" };   /* ALL: six wide, to fit a box */
static const char *const all_l[5] = { "##....", "##....", "##....", "##....", "######" };
enum { V_MARKER, V_MIDDLE, V_BOTTOM, V_TOP, V_QUARTER /* + pad */, V_COUNT = V_QUARTER + 4 };
static uint8_t canvas[V_COUNT][48][48];     /* each label's picture: 0xFF where the game's stays */
static int canvas_made;
static void ink(uint8_t cv[48][48], const char *const *rows, int n, int x, int y) {
    for (int r = 0; r < n; r++) for (int k = 0; rows[r][k]; k++) if (rows[r][k] == '#') cv[y + r][x + k] = INK;
}
static void make_canvas(void) {
    static const int wide_y[4] = { 33, 22, 29, 14 };         /* the letters' top row: the marker's, a frame's middle, bottom, top */
    memset(canvas, 0xFF, sizeof canvas);
    for (int v = 0; v < V_COUNT; v++) {
        uint8_t (*cv)[48] = canvas[v];
        int x0 = v == V_MARKER ? 16 : 13, x1 = v == V_MARKER ? 32 : 34, y0 = v == V_MARKER ? 32 : 13, y1 = v == V_MARKER ? 38 : 34;
        for (int y = y0; y <= y1; y++) for (int x = x0; x <= x1; x++) cv[y][x] = 0;   /* inside the outline: nothing but the label */
        if (v < V_QUARTER) { ink(cv, wide_4, 5, 17, wide_y[v]); ink(cv, wide_p, 5, 25, wide_y[v]); }
        else {
            ink(cv, all_a, 5, 14, wide_y[1]); ink(cv, all_l, 5, 21, wide_y[1]); ink(cv, all_l, 5, 28, wide_y[1]);   /* 20 wide and its outline: the 22 inside the frame */
        }
        for (int y = y0; y <= y1; y++) for (int x = x0; x <= x1; x++)
            if (!cv[y][x] && (cv[y - 1][x] == INK || cv[y + 1][x] == INK || cv[y][x - 1] == INK || cv[y][x + 1] == INK)) cv[y][x] = OUTLINE;
    }
    canvas_made = 1;
}

/* 0x0880E150 (sprite_draw_picture; from wt_boss_view.c's hook), before: (draw state, sprite, picture, base);
   1 for a picture that is not to be drawn */
static void picture_before(Cpu *c, uint32_t ds);
int freeplus_picture(Cpu *c, uint32_t ds, int after) {
    if (after) return 0;
    uint32_t o = c->r[5], pic = c->r[6], base = c->r[7], f;
    if (!select_up() || o < POOL || o >= POOL + 32 * 0xC0u || RB(o + T_KIND) != TASK_SELECT) return 0;
    picture_before(c, ds);
    /* While SIDE SELECT is up the boxes are its squares: a box's marker is noted for it in place of being
       drawn, with the palette line the draw would set (object/sprite_cache.c) and cached as it would be. */
    if (!siding || RB(o + T_TYPE) != TYPE_MARKER || (f = RW(o + T_PLAYER)) < FIGHTER(0) || f > FIGHTER(3) || !RB(pic + 4) || !RB(pic + 5)) return 0;
    uint32_t cells = base + RW(pic);
    while (RB(cells) == 0xFF) cells++;
    int kind = (int8_t)RB(o + T_PALETTE_KIND), first = RB(cells + 2) & 0x1F;
    if (kind == 0) WB(ds + DS_PALETTE, (uint32_t)first);
    else if (kind == 1 || kind == -2) WB(ds + DS_PALETTE, RB(o + T_PALETTE));
    else if (kind == -1) WB(ds + DS_PALETTE, (uint32_t)(first + RB(o + T_PALETTE)) & 0xFF);
    if (!call(c, f_0880EB84, ds, pic, o, 0)) {
        uint32_t page = call(c, f_0880E9E0, ds, pic, base, o);
        call(c, f_0880EE34, ds, pic, base, page);
    }
    ss_note(ds, o, pic, base, (int)((f - FIGHTER(0)) / 0x498u), RB(o + T_WHICH) ? 1 : 0);
    return 1;
}
static void picture_before(Cpu *c, uint32_t ds) {
    uint32_t o = c->r[5], pic = c->r[6], base = c->r[7];
    if (RB(o + T_WHICH)) return;
    int type = RB(o + T_TYPE), line = RB(o + T_PALETTE), v;
    if ((int8_t)RB(o + T_PALETTE_KIND) != 1 || line < LINE_4P || line > LINE_QUARTER + 2) return;   /* (3P's own line keeps the game's label) */
    if (type == TYPE_MARKER && line == LINE_4P) v = V_MARKER;
    else if (type != TYPE_FRAME) return;
    else if (line >= LINE_QUARTER) v = V_QUARTER + (line - LINE_QUARTER);
    else v = line == LINE_4P ? V_MIDDLE : line == LINE_4P_BOTTOM ? V_BOTTOM : line == LINE_4P_TOP ? V_TOP : V_QUARTER + 3;
    if (RB(pic + 4) != 3 || RB(pic + 5) != 3) return;       /* (not the pictures we know) */
    if (!canvas_made) make_canvas();
    WB(ds + DS_PALETTE, (uint32_t)line);                    /* as the draw sets it, for a sprite of palette kind 1 */
    uint32_t page = call(c, f_0880EB84, ds, pic, o, 0);
    if (!page) {
        page = call(c, f_0880E9E0, ds, pic, base, o);
        call(c, f_0880EE34, ds, pic, base, page);
    }
    uint32_t cell = base + RW(pic), pixels = RW(PAGES + RW(page + 8) * 0x18u);
    for (int k = 0, n = 0; k < 9; k++) {
        if (RB(cell) == 0xFF) { cell++; continue; }
        uint32_t tile = pixels + RW(TILE_PLACES + 4u * (uint32_t)n);
        for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) {
            uint8_t want = canvas[v][16 * (k / 3) + y][16 * (k % 3) + x];
            if (want == 0xFF) continue;
            uint32_t at = tile + 32u * (uint32_t)y + (uint32_t)(x >> 1), b = RB(at);
            uint32_t nb = x & 1 ? (b & 0x0F) | (uint32_t)want << 4 : (b & 0xF0) | want;
            if (nb != b) WB(at, nb);
        }
        cell += 3; n++;
    }
}
