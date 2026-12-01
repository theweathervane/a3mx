/* Translations: the MODE MENU's descriptions as text (0.245.0).
 *
 * The two lines under the MODE MENU's tiles ("Experience all the action and / story of the arcade hit !")
 * are a picture per mode on the PSP: the bar's words object (kind 0x82 in the first object list, its
 * picture at +84: 0x18 + the mode's description, 0x08A37790 by mode). There is no text to swap. So the
 * picture is moved out of sight and its two lines (ids mode_menu.<mode>_1 / _2, docs/TRANSLATIONS.md)
 * are drawn as text in its place, in the language chosen, or in English (ENGLISH, or a line the
 * language leaves out): font 1's letters (8 x 16, the text's own font sheet), white with a dark grey
 * edge as the pictures' are, the two lines starting together and centred, a pixel lower than the
 * pictures' (as the 2X DRAMATIC BATTLE bar was first drawn; Dan, 2026-12-01: text is the standard, in
 * English too). The game's picture stays only without strings.txt (--no-assets, nothing extracted) or
 * with the translations feature off (PSP original).
 *
 * Drawn at the end of the text pass (selectscreen.c's after_text), as padicons.c draws on the MODE
 * MENU: our texture on page 0x3C only while drawing, layer 22.
 *
 * A3MX_DUMP_DESC=FOLDER writes each description picture the MODE MENU shows as FOLDER/desc_NN.pgm (to
 * transcribe them: tools/data/pictures.txt). */
#include "rt.h"
#include "ext_features.h"
#include <string.h>

void f_089E0CF4(Cpu *c);                    /* 2D: texture list */
void f_089E1618(Cpu *c);                    /* 2D: draw (prim, count, flags; f12 layer) */
void f_088D2B64(Cpu *c);                    /* unpack a picture's tile (src, dst: rows 32 bytes apart) */
const char *translations_id(const char *id);   /* translations.c: an id's translation, or NULL */
int translations_generation(void);          /* translations.c: changes with each language loaded */

#define SPRITES       0x09512770u           /* the first object list: 32 of 0xC0 bytes, +0 in use, +2 kind */
#define WORDS_KIND    0x82                  /* the bar's words: +22 y, +84 picture, +86 its sprite set */
#define PICTURE_BASE  0x18                  /* the descriptions are pictures 0x18 + n */
#define N_DESC        16
#define MENU_SPRITES  0x08E75AD8u           /* picture lists by sprite set */
#define MENU_TILES    0x092D9D40u           /* tile sets by sprite set */
#define PAGES         0x08B0C334u
#define TEXT_TEXTURES 0x08A05080u           /* the text's texture list: font 1's glyphs too */
#define OUR_PAGE      0x3C                  /* set only while drawing (scaled_endings_stages.c has it in the endings) */
#define LAYER         22
#define TEX_W         256
#define TEX_H         32
#define GLYPH_W       8
#define GLYPH_H       16
#define FONT_SET_H    144                   /* font 1's sheet: a colour set every 144 rows; colour 9's shapes */
#define FONT1_Y       32
/* on the text's 384 x 224 grid, where the game's own lines are */
#define DESC_MID      188.0f
#define DESC_Y        186.5f                /* a pixel below the game's own lines (Dan, 2026-12-01: clear of the box's top) */
#define DESC_SCALE_Y  (16.5f / 16.0f)
#define AWAY          0x4000                /* added to the picture's y while ours is shown */

/* the descriptions' names by picture (0x18 + n): the ids' mode_menu.<name>_1 / _2 */
static const char *const desc_name[N_DESC] = {
    "arcade", "variable", "training", "free_battle", "option", "world_tour", "edit", "entry",
    "kumite", "network", "survival", "dramatic", "r_dramatic", "final_battle", "score_ranking", NULL,
};

static uint32_t tex, desc, list, prim;
static int shown = -1, width;               /* the description in the texture (-1: none), its longest line */
static int shown_generation = -1;

static uint16_t rgb(int r, int g, int b) { return (uint16_t)(0x8000 | (r >> 3) | (g >> 3) << 5 | (b >> 3) << 10); }
static void texel(int u, int v, uint16_t p) { WH(tex + (uint32_t)((v * TEX_W + u) * 2), p); }

/* font 1's glyph for ch (colour 9's shapes: every glyph 8 x 16, 32 a row from '!'), texel x, y */
static uint16_t font1(int ch, int x, int y) {
    int i = ch - '!';
    if (i < 0 || i >= 96) return 0;
    int v = FONT_SET_H * 9 + FONT1_Y + (i / 32) * GLYPH_H + y, u = (i % 32) * GLYPH_W + x;
    uint32_t l = RW(TEXT_TEXTURES), pg = RW(l + 12u * (uint32_t)(v >> 8) + 8), t = RW(PAGES + 0x18u * pg);
    return t ? (uint16_t)RH(t + (uint32_t)(((v & 255) * 256 + u) * 2)) : 0;
}

static int build(void) {
    if (tex) return 1;
    uint32_t m = rt_alloc_ext(TEX_W * TEX_H * 2 + 0x100, 256, "MODE MENU text");
    if (!m) return 0;
    tex = m; desc = m + TEX_W * TEX_H * 2; list = desc + 0x48; prim = list + 0x18;
    memcpy(HOST(desc), HOST(RW(PAGES + 0x14)), 0x44);   /* like page 0's (16-bit 5551) */
    WW(desc, OUR_PAGE); WW(desc + 4, 0); WW(desc + 0x18, 0x01000000); WW(desc + 0x24, TEX_W); WW(desc + 0x28, TEX_H);
    uint32_t d0 = RW(TEXT_TEXTURES);
    WW(list + 8, RW(d0)); WW(list + 12, RW(d0 + 4)); WW(list + 16, OUR_PAGE);
    WW(list, list + 8); WW(list + 4, 1);
    return 1;
}

static int translations_id_pair(int n) {    /* both lines, in the language or in English (none without strings.txt) */
    char id[48];
    for (int k = 0; k < 2; k++) {
        snprintf(id, sizeof id, "mode_menu.%s_%d", desc_name[n], k + 1);
        if (!translations_id(id)) return 0;
    }
    return 1;
}

/* the two lines into the texture; 0 if the language hasn't both */
static int make(int n) {
    char id[48];
    const char *line[2];
    for (int k = 0; k < 2; k++) {
        snprintf(id, sizeof id, "mode_menu.%s_%d", desc_name[n], k + 1);
        if (!(line[k] = translations_id(id))) return 0;
    }
    memset(HOST(tex), 0, TEX_W * TEX_H * 2);
    width = 0;
    for (int k = 0; k < 2; k++) {
        int len = (int)strlen(line[k]);
        if (len > TEX_W / GLYPH_W) len = TEX_W / GLYPH_W;
        if (len > width) width = len;
        for (int i = 0; i < len; i++) for (int y = 0; y < GLYPH_H; y++) for (int x = 0; x < GLYPH_W; x++) {
            uint16_t p = font1((unsigned char)line[k][i], x, y);
            if (!(p >> 15)) continue;
            int r = p & 31, g = (p >> 5) & 31, b = (p >> 10) & 31, l = (r * 77 + g * 150 + b * 29) >> 8;
            texel(i * GLYPH_W + x, k * GLYPH_H + y, l >= 14 ? rgb(0xF8, 0xF8, 0xF8) : rgb(0x40, 0x40, 0x50));
        }
    }
    return 1;
}

/* A3MX_DUMP_DESC: the picture as the game holds it (16 x 16 tiles of 4 bits, packed), one grey per index */
static void dump(Cpu *c, uint32_t o, int n) {
    static const char *folder;
    static int checked;
    static uint16_t dumped;
    static uint32_t buf;
    if (!checked) { checked = 1; folder = getenv("A3MX_DUMP_DESC"); }
    if (!folder || (dumped >> n & 1)) return;
    if (!buf && !(buf = rt_alloc_ext(2048, 64, "MODE MENU dump"))) return;
    uint32_t set = RH(o + 86), pics = RW(MENU_SPRITES + 4u * set), tiles = RW(MENU_TILES + 4u * set);
    if (!pics || !tiles) return;
    uint32_t e = pics + 12u * (uint32_t)(PICTURE_BASE + n), cell = pics + RW(e);
    int cols = (int)RB(e + 4), rows = (int)RB(e + 5);
    if (cols <= 0 || rows <= 0 || cols > 32 || rows > 4) return;
    static uint8_t px[64][512];
    memset(px, 0, sizeof px);
    uint32_t keep[32]; memcpy(keep, c->r, sizeof keep);
    for (int r = 0; r < rows; r++) for (int k = 0; k < cols; k++) {
        if (RB(cell) == 0xFF) { cell++; continue; }
        uint32_t tile = RB(cell) << 8 | RB(cell + 1), fl = RB(cell + 2);
        cell += 3;
        c->r[4] = tiles + RW(tiles + tile * 4); c->r[5] = buf; f_088D2B64(c);
        for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) {
            uint8_t b = (uint8_t)RB(buf + (uint32_t)(y * 32 + x / 2));
            int xx = (fl & 0x40) ? 15 - x : x, yy = (fl & 0x80) ? 15 - y : y;
            px[r * 16 + yy][k * 16 + xx] = (uint8_t)((x & 1) ? b >> 4 : b & 15);
        }
    }
    memcpy(c->r, keep, sizeof keep);
    char path[1200]; snprintf(path, sizeof path, "%s/desc_%02d.pgm", folder, n);
    FILE *f = fopen(path, "wb");
    if (!f) return;
    fprintf(f, "P5 %d %d 15\n", cols * 16, rows * 16);
    for (int y = 0; y < rows * 16; y++) fwrite(px[y], 1, (size_t)(cols * 16), f);
    fclose(f);
    dumped |= (uint16_t)(1u << n);
    rt_log("translations: MODE MENU description %d (%s) written to %s", n, desc_name[n] ? desc_name[n] : "?", path);
}

static uint32_t fbits(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
static float ffrom(uint32_t u) { float f; memcpy(&f, &u, 4); return f; }

static void quad(Cpu *c, float x, float y, float w, float h, int tw, int th) {
    float sx = ffrom(RW(0x08E759E8)), sy = ffrom(RW(0x08E759EC)), ox = ffrom(RW(0x08E75A04)), oy = ffrom(RW(0x08E75A0C));
    uint32_t xy = prim + 0x10, col = xy + 0x10, uv = col + 0x10;
    int x0 = (int)(x * sx + ox + 0.5f), y0 = (int)(y * sy + oy + 0.5f);
    int x1 = (int)((x + w) * sx + ox + 0.5f), y1 = (int)((y + h) * sy + oy + 0.5f);
    WH(xy + 0, x0); WH(xy + 2, y0); WH(xy + 4, x1); WH(xy + 6, y0); WH(xy + 8, x1); WH(xy + 0xA, y1); WH(xy + 0xC, x0); WH(xy + 0xE, y1);
    for (int i = 0; i < 4; i++) WW(col + 4u * (uint32_t)i, 0xFFFFFFFFu);
    WH(uv + 0, 0); WH(uv + 2, 0); WH(uv + 4, tw); WH(uv + 6, 0); WH(uv + 8, tw); WH(uv + 0xA, th); WH(uv + 0xC, 0); WH(uv + 0xE, th);
    WW(prim, xy); WW(prim + 4, col); WW(prim + 8, uv); WW(prim + 0xC, 4);
    c->r[4] = prim; c->r[5] = 4; c->r[6] = 0x80000060u; c->f[12] = fbits(LAYER);
    c->r[31] = 0x0880B0E8; f_089E1618(c);
}

/* The bar's box (the menu's piece of type 0x1B: kind 6 in the 0x94-byte list at 0x092E2B88, its height at
   +26 in half pixels, 64) a row taller while our lines are in it, so the second line clears its bottom
   edge (Dan, 2026-12-01: "add that extra row please"); the game's 64 again with its pictures. */
#define PIECES       0x092E2B88u
#define BOX_TYPE     0x1B
#define BOX_H        64
static void box_taller(int taller) {
    for (uint32_t i = 0; i < 32; i++) {
        uint32_t p = PIECES + 0x94u * i;
        if (!RB(p + 90) || RB(p + 91) != 6 || RB(p + 92) != BOX_TYPE) continue;
        int h = (int16_t)RH(p + 26);
        if (taller && h == BOX_H) WH(p + 26, BOX_H + 2);
        else if (!taller && h == BOX_H + 2) WH(p + 26, BOX_H);
    }
}

static void away(uint32_t y_at, int hide) {
    int16_t y = (int16_t)RH(y_at);
    if (hide && y < AWAY / 2) WH(y_at, (uint32_t)(uint16_t)(y + AWAY));
    else if (!hide && y >= AWAY / 2) WH(y_at, (uint32_t)(uint16_t)(y - AWAY));
}

/* selectscreen.c, at the end of the text pass */
void translations_mode_menu_draw(Cpu *c) {
    uint32_t o = 0;
    for (uint32_t i = 0; i < 32 && !o; i++) {
        uint32_t s = SPRITES + 0xC0u * i;
        if (RB(s) && RB(s + 2) == WORDS_KIND) o = s;
    }
    if (!o) { shown = -1; return; }
    int n = (int)RH(o + 84) - PICTURE_BASE;
    if (n < 0 || n >= N_DESC) return;
    dump(c, o, n);
    int gen = translations_generation();
    if (!desc_name[n]) { away(o + 22, 0); box_taller(0); return; }
    if (n != shown || gen != shown_generation) {
        shown_generation = gen;
        shown = translations_id_pair(n) && build() && make(n) ? n : -2 - n;   /* -2 - n: no lines in the language */
    }
    if (shown != n) { away(o + 22, 0); box_taller(0); return; }
    away(o + 22, 1);                        /* the game's picture out of sight while ours is shown */
    box_taller(1);
    uint32_t keep_r[32], keep_f12 = c->f[12]; memcpy(keep_r, c->r, sizeof keep_r);
    uint32_t e = PAGES + 0x18u * OUR_PAGE, keep_page[6];
    for (int i = 0; i < 6; i++) keep_page[i] = RW(e + 4u * (uint32_t)i);
    WW(e, tex); WW(e + 4, tex); WW(e + 8, 0); WW(e + 0xC, 0); WW(e + 0x10, 0x80000000u); WW(e + 0x14, desc);
    c->r[4] = list; c->r[31] = 0x0880B0E8; f_089E0CF4(c);
    quad(c, DESC_MID - GLYPH_W * width / 2.0f, DESC_Y, (float)TEX_W, TEX_H * DESC_SCALE_Y, TEX_W, TEX_H);
    c->r[4] = TEXT_TEXTURES; c->r[31] = 0x0880B0E8; f_089E0CF4(c);
    for (int i = 0; i < 6; i++) WW(e + 4u * (uint32_t)i, keep_page[i]);
    memcpy(c->r, keep_r, sizeof keep_r); c->f[12] = keep_f12;
}
