/* Translations: the ENTRY screen's tabs (LOAD, DATA, ENTRY, DELETE, EXIT) in the language (0.273.0).
 *
 * The tabs along the ENTRY screen's foot are pictures (the menus' sprite set, 18, pictures 0 - 4, shown
 * by kind-0x85 objects of the first list) in a blocky letter of their own: five rows of white-to-blue
 * fill in a blue outline. In a language that names them (ids entry_tabs.<name>, tools/data/pictures.txt)
 * each picture is moved out of sight and its name drawn in its place in the same kind of letter (ours,
 * A - Z and a few more, below), and the chosen tab's purple highlight (the third list's kind-0x12
 * piece of type 1, 64 wide, +6 x, +14 width) is made as wide as the name needs, about the same middle
 * (Dan, 2026-12-02: "pay attention to highlighted box length"). In English the pictures stay.
 *
 * Drawn at the end of the text pass (selectscreen.c's after_text), like translations_menu.c's captions:
 * our texture on page 0x3C only while drawing. */
#include "rt.h"
#include "ext_features.h"
#include <string.h>

void f_089E0CF4(Cpu *c);                    /* 2D: texture list */
void f_089E1618(Cpu *c);                    /* 2D: draw (prim, count, flags; f12 layer) */
const char *translations_id_own(const char *id);
int translations_generation(void);
int saves_entry_tab_lit(int tab);          /* saves.c: the tab lit while its page runs as another's */
uint32_t translations_shade_at(float mx, float my);   /* translations_menu.c: the colour under the game's see-through black boxes */

#define SPRITES       0x09512770u           /* the first object list: 32 of 0xC0 bytes */
#define PIECES        0x092E2B88u           /* the third list: 32 of 0x94 bytes */
#define PAGES         0x08B0C334u
#define TEXT_TEXTURES 0x08A05080u
#define OUR_PAGE      0x3C
#define LAYER         22
#define AWAY          0x4000
#define TEX_W         128
#define TAB_MAX_W     68                    /* a tab's name at most this wide (grid pixels) */
/* the middle tabs moved apart a little, so MANAGE (GESTISCI) and DELETE fit side by side */
static const int nudge[7] = { 0, -8, -5, 5, 0, 0, 0 };
#define ROW_H         8                     /* a name: 5 rows of letter in a 1-pixel outline, a row spare */
#define TABS          7                     /* the five tabs, then EDIT MODE's SAVE and EXIT */
#define ENTRY_TABS    5
#define TEX_H         64                    /* (eight rows of names: a power of two) */

/* the letters: 5 rows, '#' fill (the outline is added round it) */
static const struct { char ch; const char *row[5]; } letters[] = {
    { 'A', { ".#######.", "###...###", "#########", "###...###", "###...###" } },
    { 'B', { "########.", "###...###", "########.", "###...###", "########." } },
    { 'C', { ".########", "###......", "###......", "###......", ".########" } },
    { 'D', { "########.", "###...###", "###...###", "###...###", "########." } },
    { 'E', { "#########", "###......", "########.", "###......", "#########" } },
    { 'F', { "#########", "###......", "########.", "###......", "###......" } },
    { 'G', { ".########", "###......", "###..####", "###...###", ".########" } },
    { 'H', { "###...###", "###...###", "#########", "###...###", "###...###" } },
    { 'I', { "###", "###", "###", "###", "###" } },
    { 'J', { "......###", "......###", "......###", "###...###", ".#######." } },
    { 'K', { "###..###.", "###.###..", "######...", "###.###..", "###..###." } },
    { 'L', { "###......", "###......", "###......", "###......", "#########" } },
    { 'M', { "####.####", "#########", "###.#.###", "###...###", "###...###" } },
    { 'N', { "####..###", "#####.###", "###.#####", "###..####", "###...###" } },
    { 'O', { ".#######.", "###...###", "###...###", "###...###", ".#######." } },
    { 'P', { "########.", "###...###", "########.", "###......", "###......" } },
    { 'Q', { ".#######.", "###...###", "###.#.###", "###..###.", ".#####.##" } },
    { 'R', { "########.", "###...###", "########.", "###.###..", "###..####" } },
    { 'S', { ".########", "###......", ".#######.", "......###", "########." } },
    { 'T', { "#########", "...###...", "...###...", "...###...", "...###..." } },
    { 'U', { "###...###", "###...###", "###...###", "###...###", ".#######." } },
    { 'V', { "###...###", "###...###", "###...###", ".###.###.", "..#####.." } },
    { 'W', { "###...###", "###...###", "###.#.###", "#########", "####.####" } },
    { 'X', { "###...###", ".###.###.", "..#####..", ".###.###.", "###...###" } },
    { 'Y', { "###...###", ".###.###.", "..#####..", "...###...", "...###..." } },
    { 'Z', { "#########", "....####.", "..####...", ".####....", "#########" } },
    { '.', { "...", "...", "...", "...", "###" } },
    { ' ', { "...", "...", "...", "...", "..." } },
};
static int glyph(char ch) {
    for (size_t i = 0; i < sizeof letters / sizeof *letters; i++) if (letters[i].ch == ch) return (int)i;
    return -1;
}

/* the tabs: picture, the name's id */
static const char *const tab_name[TABS] = {
    "entry_tabs.load", "entry_tabs.data", "entry_tabs.entry", "entry_tabs.delete", "entry_tabs.exit",
    "edit_buttons.save", "edit_buttons.exit",          /* (EDIT MODE's buttons: the same letter, 0.274.0) */
};
#define TAB_SET   18
#define EDIT_SET  29                        /* EDIT MODE's: kind-0x9B objects, the picture at +84: 111 SAVE, 112 EXIT */

static uint16_t rgb(int r, int g, int b) { return (uint16_t)(0x8000 | (r >> 3) | (g >> 3) << 5 | (b >> 3) << 10); }
static uint32_t tex, desc, list, prim;
static int made_generation = -1, have[TABS], width[TABS];   /* (the name's width in pixels, its outline in) */

static int build(void) {
    if (tex) return 1;
    uint32_t m = rt_alloc_ext(TEX_W * TEX_H * 2 + 0x100, 256, "ENTRY tabs");
    if (!m) return 0;
    tex = m; desc = m + TEX_W * TEX_H * 2; list = desc + 0x48; prim = list + 0x18;
    memcpy(HOST(desc), HOST(RW(PAGES + 0x14)), 0x44);   /* like page 0's (16-bit 5551) */
    WW(desc, OUR_PAGE); WW(desc + 4, 0); WW(desc + 0x18, 0x01000000); WW(desc + 0x24, TEX_W); WW(desc + 0x28, TEX_H);
    uint32_t d0 = RW(TEXT_TEXTURES);
    WW(list + 8, RW(d0)); WW(list + 12, RW(d0 + 4)); WW(list + 16, OUR_PAGE);
    WW(list, list + 8); WW(list + 4, 1);
    return 1;
}

/* tab k's name in the language into its row of the texture (0 if the language hasn't it) */
/* With Enhanced saves the DATA tab views the characters and ENTRY manages the ENTRY slots (ADD / REMOVE
   ENTRY), so they are VIEW and MANAGE (Dan, 2026-12-03); in English all five are then drawn in our
   letter, so the row matches. */
static const char *const enhanced_english[ENTRY_TABS] = { "LOAD", "VIEW", "MANAGE", "DELETE", "EXIT" };
static int make(int k) {
    const char *name = translations_id_own(tab_name[k]);
    if (!name && k < ENTRY_TABS && FEATURE(SAVES)) name = enhanced_english[k];
    uint32_t row = tex + (uint32_t)(k * ROW_H * TEX_W * 2);
    memset(HOST(row), 0, ROW_H * TEX_W * 2);
    if (!name) return 0;
    static uint8_t fill[ROW_H][TEX_W];
    memset(fill, 0, sizeof fill);
    int x = 1;
    for (const char *p = name; *p; p++) {
        int g = glyph(*p);
        if (g < 0) continue;
        int w = (int)strlen(letters[g].row[0]);
        if (x + w + 1 > TEX_W) break;
        for (int y = 0; y < 5; y++) for (int i = 0; i < w; i++) if (letters[g].row[y][i] == '#') fill[1 + y][x + i] = 1;
        x += w + 1;                                  /* (one pixel between: the outlines meet) */
    }
    width[k] = x;                                    /* (the last letter's outline column included) */
    /* two colours, as the game's own tab pictures (sampled from the English ones): the letter blue inside
       a white outline (Dan, 2026-12-03: "simple two colours") */
    uint16_t inside = rgb(66, 99, 198), outline = rgb(247, 247, 247);
    for (int y = 0; y < ROW_H; y++) for (int i = 0; i < TEX_W; i++) {
        uint16_t p = 0;
        if (fill[y][i]) p = inside;
        else
            for (int dy = -1; dy <= 1 && !p; dy++) for (int dx = -1; dx <= 1; dx++) {
                int yy = y + dy, xx = i + dx;
                if (yy >= 0 && yy < ROW_H && xx >= 0 && xx < TEX_W && fill[yy][xx]) { p = outline; break; }
            }
        WH(row + (uint32_t)((y * TEX_W + i) * 2), p);
    }
    return 1;
}

static uint32_t fbits(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
static float ffrom(uint32_t u) { float f; memcpy(&f, &u, 4); return f; }

/* tab k's name centred on (mid_x, mid_y) of the text grid, a texel a grid pixel */
static void quad(Cpu *c, int k, float mid_x, float mid_y) {
    float sx = ffrom(RW(0x08E759E8)), sy = ffrom(RW(0x08E759EC)), ox = ffrom(RW(0x08E75A04)), oy = ffrom(RW(0x08E75A0C));
    float w = (float)width[k] + 1, h = 7;
    if (w > TAB_MAX_W) w = TAB_MAX_W;               /* (a long name narrowed, so it keeps clear of the next) */
    float x = mid_x - w / 2, y = mid_y - h / 2;
    uint32_t xy = prim + 0x10, col = xy + 0x10, uv = col + 0x10;
    int x0 = (int)(x * sx + ox + 0.5f), y0 = (int)(y * sy + oy + 0.5f);
    int x1 = (int)((x + w) * sx + ox + 0.5f), y1 = (int)((y + h) * sy + oy + 0.5f);
    int v0 = k * ROW_H, v1 = v0 + 7, u1 = width[k] + 1;
    WH(xy + 0, x0); WH(xy + 2, y0); WH(xy + 4, x1); WH(xy + 6, y0); WH(xy + 8, x1); WH(xy + 0xA, y1); WH(xy + 0xC, x0); WH(xy + 0xE, y1);
    /* EDIT MODE's SAVE / EXIT: the game dims the one not chosen with a see-through black box over it
       (the third list's kind 0x1B, type 1); ours are drawn after it, so they take its shade here
       (Dan, 2026-12-04: in ITALIANO SALVA / ESCI stayed bright) */
    uint32_t colour = k >= ENTRY_TABS ? translations_shade_at(mid_x, mid_y) : 0xFFFFFFFFu;
    for (int i = 0; i < 4; i++) WW(col + 4u * (uint32_t)i, colour);
    WH(uv + 0, 0); WH(uv + 2, v0); WH(uv + 4, u1); WH(uv + 6, v0); WH(uv + 8, u1); WH(uv + 0xA, v1); WH(uv + 0xC, 0); WH(uv + 0xE, v1);
    WW(prim, xy); WW(prim + 4, col); WW(prim + 8, uv); WW(prim + 0xC, 4);
    c->r[4] = prim; c->r[5] = 4; c->r[6] = 0x80000060u; c->f[12] = fbits(LAYER);
    c->r[31] = 0x0880B0E8; f_089E1618(c);
}

static void away(uint32_t y_at, int hide) {
    int16_t y = (int16_t)RH(y_at);
    if (hide && y < AWAY / 2) WH(y_at, (uint32_t)(uint16_t)(y + AWAY));
    else if (!hide && y >= AWAY / 2) WH(y_at, (uint32_t)(uint16_t)(y - AWAY));
}

/* the picture an object's animation (+28) is on (its +4), -1 for none */
static int shown_picture(uint32_t o) {
    uint32_t a = RW(o + 28);
    return a >= 0x08800000u && a < 0x0A000000u ? (int)RH(a + 4) : -1;
}

/* selectscreen.c, at the end of the text pass */
void translations_tabs_draw(Cpu *c) {
    uint32_t tab[TABS] = { 0 };
    for (uint32_t i = 0; i < 32; i++) {
        uint32_t o = SPRITES + 0xC0u * i;
        if (!RB(o) || RB(o + 2) != 0x85 || RH(o + 86) != TAB_SET) continue;
        int pic = shown_picture(o);
        if (pic >= 0 && pic < ENTRY_TABS && RB(o + 3) == pic) tab[pic] = o;   /* (types 0 - 4 show pictures 0 - 4) */
    }
    for (uint32_t i = 0; i < 32; i++) {
        uint32_t o = SPRITES + 0xC0u * i;
        if (!RB(o) || RB(o + 2) != 0x9B || RH(o + 86) != EDIT_SET) continue;
        if (RH(o + 84) == 111) tab[5] = o;
        if (RH(o + 84) == 112) tab[6] = o;
    }
    int any = 0;
    for (int k = 0; k < TABS; k++) any |= tab[k] != 0;
    if (!any) return;
    int gen = translations_generation();
    if (!build()) return;
    if (gen != made_generation) { made_generation = gen; for (int k = 0; k < TABS; k++) have[k] = make(k); }
    uint32_t keep_r[32], keep_f12 = c->f[12];
    uint32_t e = PAGES + 0x18u * OUR_PAGE, keep_page[6];
    int drawn = 0;
    for (int k = 0; k < TABS; k++) {
        uint32_t o = tab[k];
        if (!o) continue;
        if (!have[k]) { away(o + 22, 0); continue; }
        away(o + 22, 1);
        int16_t x = (int16_t)RH(o + 18), y = (int16_t)(RH(o + 22) - AWAY);
        if (!drawn) {
            memcpy(keep_r, c->r, sizeof keep_r);
            for (int i = 0; i < 6; i++) keep_page[i] = RW(e + 4u * (uint32_t)i);
            WW(e, tex); WW(e + 4, tex); WW(e + 8, 0); WW(e + 0xC, 0); WW(e + 0x10, 0x80000000u); WW(e + 0x14, desc);
            c->r[4] = list; c->r[31] = 0x0880B0E8; f_089E0CF4(c);
            drawn = 1;
        }
        quad(c, k, (float)(x + nudge[k]), (float)(240 - y));      /* (the picture's middle: 240 - y less its +8, 8, and half its 16 rows) */
    }
    if (drawn) {
        c->r[4] = TEXT_TEXTURES; c->r[31] = 0x0880B0E8; f_089E0CF4(c);
        for (int i = 0; i < 6; i++) WW(e + 4u * (uint32_t)i, keep_page[i]);
        memcpy(c->r, keep_r, sizeof keep_r); c->f[12] = keep_f12;
    }
    /* the chosen tab's highlight: as wide as its name and 4 pixels each side, never narrower than 64,
       about its middle */
    for (uint32_t i = 0; i < 32; i++) {
        uint32_t p = PIECES + 0x94u * i;
        if (!RB(p + 90) || RB(p + 91) != 0x12 || RB(p + 92) != 1) continue;
        int w = (int16_t)RH(p + 14), mid = (int16_t)RH(p + 6) + w / 2, best = -1, bd = 1 << 30;
        for (int k = 0; k < ENTRY_TABS; k++) if (tab[k]) {
            int d = (int16_t)RH(tab[k] + 18) - mid; if (d < 0) d = -d;
            if (d < bd) { bd = d; best = k; }
        }
        if (best < 0) continue;
        { int lit = saves_entry_tab_lit(best); if (lit >= 0 && lit < ENTRY_TABS && tab[lit]) best = lit; }   /* (REMOVE ENTRY runs as DELETE, DELETE as ENTRY) */
        int want = have[best] ? width[best] + 1 + 8 : 64;
        if (want < 64) want = 64;
        int tx = (int16_t)RH(tab[best] + 18) + (have[best] ? nudge[best] : 0);
        WH(p + 14, (uint32_t)want); WH(p + 6, (uint32_t)(uint16_t)(tx - want / 2));
    }
}
