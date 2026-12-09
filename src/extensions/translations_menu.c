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
#define SPRITES2      0x09514B70u           /* the second: 16 of 0xC0 bytes, the same fields */
#define WORDS_KIND    0x82                  /* the bar's words: +22 y, +84 picture, +86 its sprite set */
#define PICTURE_BASE  0x18                  /* the descriptions are pictures 0x18 + n */
#define N_DESC        20                    /* (0 - 14 the MODE MENU's, 15 - 18 NETWORK's own menu's) */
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
    "kumite", "network", "survival", "dramatic", "r_dramatic", "final_battle", "score_ranking",
    "net_vs", "net_team", "net_variable", "net_dramatic", NULL,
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

static int translations_id_pair(const char *name) {    /* both lines, in the language or in English (none without strings.txt) */
    char id[48];
    for (int k = 0; k < 2; k++) {
        snprintf(id, sizeof id, "mode_menu.%s_%d", name, k + 1);
        if (!translations_id(id)) return 0;
    }
    return 1;
}

/* the two lines into the texture; 0 if the language hasn't both */
static int make(const char *name) {
    char id[48];
    const char *line[2];
    for (int k = 0; k < 2; k++) {
        snprintf(id, sizeof id, "mode_menu.%s_%d", name, k + 1);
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

/* A picture as the game holds it (16 x 16 tiles of 4 bits, packed), one grey per index, to PATH */
static int dump_picture(Cpu *c, uint32_t set, int pic, const char *path) {
    static uint32_t buf;
    if (!buf && !(buf = rt_alloc_ext(2048, 64, "MODE MENU dump"))) return 0;
    uint32_t pics = RW(MENU_SPRITES + 4u * set), tiles = RW(MENU_TILES + 4u * set);
    if (!pics || !tiles) return 0;
    uint32_t e = pics + 12u * (uint32_t)pic, cell = pics + RW(e);
    int cols = (int)RB(e + 4), rows = (int)RB(e + 5);
    if (cols <= 0 || rows <= 0 || cols > 32 || rows > 8) return 0;
    static uint8_t px[128][512];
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
    FILE *f = fopen(path, "wb");
    if (!f) return 0;
    fprintf(f, "P5 %d %d 15\n", cols * 16, rows * 16);
    for (int y = 0; y < rows * 16; y++) fwrite(px[y], 1, (size_t)(cols * 16), f);
    fclose(f);
    return 1;
}

/* A3MX_DUMP_DESC=FOLDER: each MODE MENU description shown, as FOLDER/desc_NN.pgm; and every picture of
   each sprite set an object of the first list uses, as FOLDER/set_SS_NN.pgm (to transcribe them) */
static const char *dump_folder(void) {
    static const char *folder; static int checked;
    if (!checked) { checked = 1; folder = getenv("A3MX_DUMP_DESC"); }
    return folder;
}
static void dump(Cpu *c, uint32_t o, int n) {
    static uint32_t dumped;
    const char *folder = dump_folder();
    if (!folder || (dumped >> n & 1)) return;
    char path[1200]; snprintf(path, sizeof path, "%s/desc_%02d.pgm", folder, n);
    if (!dump_picture(c, RH(o + 86), PICTURE_BASE + n, path)) return;
    dumped |= 1u << n;
    rt_log("translations: MODE MENU description %d (%s) written to %s", n, n < N_DESC && desc_name[n] ? desc_name[n] : "?", path);
}
static void dump_sets(Cpu *c) {
    static uint8_t done[64];
    const char *folder = dump_folder();
    if (!folder) return;
    for (uint32_t i = 0; i < 32; i++) {
        uint32_t s = SPRITES + 0xC0u * i, set = RH(s + 86);
        if (!RB(s) || set >= 64 || done[set]) continue;
        done[set] = 1;
        int n = 0;
        for (int pic = 0; pic < 256; pic++) {
            char path[1200]; snprintf(path, sizeof path, "%s/set_%02u_%03d.pgm", folder, set, pic);
            n += dump_picture(c, set, pic, path);
        }
        rt_log("translations: %d pictures of sprite set %u written to %s", n, set, folder);
    }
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
/* 0 when there is no such box (NETWORK's own menu draws its bar another way: our lines go a pixel
   higher there, where the pictures' are, clear of its bottom edge) */
static int box_taller(int taller) {
    int found = 0;
    for (uint32_t i = 0; i < 32; i++) {
        uint32_t p = PIECES + 0x94u * i;
        if (!RB(p + 90) || RB(p + 91) != 6 || RB(p + 92) != BOX_TYPE) continue;
        int h = (int16_t)RH(p + 26);
        found = 1;
        if (taller && h == BOX_H) WH(p + 26, BOX_H + 2);
        else if (!taller && h == BOX_H + 2) WH(p + 26, BOX_H);
    }
    return found;
}

static void away(uint32_t y_at, int hide);
/* NETWORK's own menu draws its bar as one picture (a kind-0x20 piece, type 5) that can't be made taller;
   while our lines are in it, the MODE MENU's own box (kind 6, type 0x1B) is made in its place and the
   picture moved out of sight, so the bar has the MODE MENU's extra row and our lines sit as there (Dan,
   2026-12-01). The screen's pieces are made afresh on the next screen. 1 if it did. */
void f_08823338(Cpu *c);                    /* (kind, type): a piece of the third list made */
static Cpu *the_cpu;
static int network_box(void) {
    uint32_t bar = 0;
    for (uint32_t i = 0; i < 32; i++) {
        uint32_t p = PIECES + 0x94u * i;
        if (RB(p + 90) && RB(p + 91) == 0x20 && RB(p + 92) == 5) bar = p;
    }
    if (!bar || !the_cpu) return 0;
    uint32_t keep[32]; memcpy(keep, the_cpu->r, sizeof keep);
    the_cpu->r[4] = 6; the_cpu->r[5] = BOX_TYPE; f_08823338(the_cpu);
    uint32_t made = the_cpu->r[2];
    memcpy(the_cpu->r, keep, sizeof keep);
    if (!made) return 0;
    away(bar + 10, 1);
    return 1;
}
static void away(uint32_t y_at, int hide) {
    int16_t y = (int16_t)RH(y_at);
    if (hide && y < AWAY / 2) WH(y_at, (uint32_t)(uint16_t)(y + AWAY));
    else if (!hide && y >= AWAY / 2) WH(y_at, (uint32_t)(uint16_t)(y - AWAY));
}

/* The MODE MENU's title is two pictures (MODE and MENU: kind-6 pieces of types 15 and 26, their letters
   on page 0x30). In a language that translates MODE MENU it is drawn as NETWORK's own menu draws its
   title, as text (the game's MODE MENU text, 0x08A01054, font 2, at 0x78, 4, look 9: our hook puts it in
   the language), and the pictures are moved out of sight (0.273.0). */
#define MODE_MENU_TEXT 0x08A01054u
void f_0880A6CC(Cpu *c);                    /* (text, font, x, y, look): a text shown */
const char *translations_text_of(const char *english);
static void mode_menu_title(Cpu *c) {
    uint32_t piece[2] = { 0, 0 };
    for (uint32_t i = 0; i < 32; i++) {
        uint32_t p = PIECES + 0x94u * i;
        if (!RB(p + 90) || RB(p + 91) != 6) continue;
        if (RB(p + 92) == 15) piece[0] = p;
        if (RB(p + 92) == 26) piece[1] = p;
    }
    if (!piece[0] || !piece[1]) return;
    { const char *exmodemenu_description(void); if (exmodemenu_description()) return; }   /* (the EX. MODE MENU draws its own title) */
    const char *en = (const char *)HOST(MODE_MENU_TEXT);
    int translated = translations_text_of(en) != en;
    for (int k = 0; k < 2; k++) away(piece[k] + 10, translated);
    if (!translated) return;
    uint32_t keep[32]; memcpy(keep, c->r, sizeof keep);
    c->r[4] = MODE_MENU_TEXT; c->r[5] = 2; c->r[6] = 0x78; c->r[7] = 4; c->r[8] = 9; f_0880A6CC(c);
    memcpy(c->r, keep, sizeof keep);
}

/* selectscreen.c, at the end of the text pass */
void translations_mode_menu_draw(Cpu *c) {
    mode_menu_title(c);
    the_cpu = c;
    dump_sets(c);
    { void tiles_retitle_frame(void); void tiles_survival_level(void); tiles_retitle_frame(); tiles_survival_level(); }   /* tiles.c: the MODE MENU's tiles in the language */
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
    /* on the EX. MODE MENU (exmodemenu.c), its tile's description instead (the game's picture is out of
       sight there already), in the same box */
    const char *exmodemenu_description(void), *ex = exmodemenu_description(), *name = ex ? ex : desc_name[n];
    if (ex) { int exmodemenu_description_key(void); n = N_DESC + exmodemenu_description_key(); }   /* (a key of its own for `shown`, by tile) */
    if (!name) { away(o + 22, 0); box_taller(0); return; }
    if (n != shown || gen != shown_generation) {
        shown_generation = gen;
        shown = translations_id_pair(name) && build() && make(name) ? n : -2 - n;   /* -2 - n: no lines in the language */
    }
    if (shown != n) { away(o + 22, 0); box_taller(0); return; }
    away(o + 22, 1);                        /* the game's picture out of sight while ours is shown */
    if (!box_taller(1) && network_box()) box_taller(1);
    float y = box_taller(1) ? DESC_Y : DESC_Y - 1;
    uint32_t keep_r[32], keep_f12 = c->f[12]; memcpy(keep_r, c->r, sizeof keep_r);
    uint32_t e = PAGES + 0x18u * OUR_PAGE, keep_page[6];
    for (int i = 0; i < 6; i++) keep_page[i] = RW(e + 4u * (uint32_t)i);
    WW(e, tex); WW(e + 4, tex); WW(e + 8, 0); WW(e + 0xC, 0); WW(e + 0x10, 0x80000000u); WW(e + 0x14, desc);
    c->r[4] = list; c->r[31] = 0x0880B0E8; f_089E0CF4(c);
    quad(c, DESC_MID - GLYPH_W * width / 2.0f, y, (float)TEX_W, TEX_H * DESC_SCALE_Y, TEX_W, TEX_H);
    c->r[4] = TEXT_TEXTURES; c->r[31] = 0x0880B0E8; f_089E0CF4(c);
    for (int i = 0; i < 6; i++) WW(e + 4u * (uint32_t)i, keep_page[i]);
    memcpy(c->r, keep_r, sizeof keep_r); c->f[12] = keep_f12;
}

/* ---- the ENTRY screen's words, and the ENTRY DATA view's (0.260.0) ----
 * More of the game's words that are pictures, drawn as text in a language that has their lines (ids
 * <section>.<name>_1 / _2, tools/data/pictures.txt); in English the pictures stay (those marked en, the save questions and their Yes / No, are text in English too). The picture's object
 * (the first list) is moved out of sight and the lines drawn in its place, each centred, in font 1:
 *  - the ENTRY MODE's help lines and questions ("This loads the WORLD TOUR / or the ENTRY CHARACTER
 *    DATA."): the menus' sprite set (18), kind-0x85 objects, the picture the one their animation (+28)
 *    is on (its +4). They are placed on the text grid with y up from its foot: the picture's middle is
 *    240 - y less the picture's +8 and half its rows below, x less its +6 and half its width on. White, as the MODE
 *    MENU's descriptions are.
 *  - the ENTRY DATA view's "You do not have / ISM-PLUS.": sprite set 29, a kind-0x7E object with the
 *    picture at +84, placed with y down (the middle of its letters 50 above y less the picture's +8 and
 *    half its rows below; x 5 left of x less its +6 and half its width on, seen on screen), the lines in
 *    the picture's yellow-to-red, a little smaller. */
const char *translations_id_own(const char *id);     /* translations.c: an id's line in the language, or NULL */

#define CAP_TEX_W     512
#define CAP_TEX_H     64                    /* (a slot: four lines of 16) */
#define CAP_LINES     4
#define CAP_FIT_W     288                   /* a line wider than this on the grid is drawn smaller (the save boxes) */
#define CAP_SLOTS     4
enum { ON_GRID, ON_SCREEN };
#define ISM_DX         4                    /* EDIT MODE: the description's middle on the box's */
#define ISM_DX_RECORD  4                    /* the record screen's */
#define ISM_DY_RECORD  1
#define ISM_DX_GAIN    0                    /* World Tour's gain screen's */
#define ISM_DY_GAIN    0
#define WT_INFO_DX     0                    /* World Tour's INFO lines: their middle on the picture's */
#define WT_INFO_DY     0
#define WT_INFO_FIT_W  232                  /* their room: the INFO box from its tag to its edge, less a margin */
#define ISM_WRAP       32                   /* letters a line at most, wrapped again (tools/data/limits.txt: ism_plus) */
#define ISM_SCALE      0.56f                /* one size for all: 32 letters across the box (146 of the text grid), 3 lines down it */
#define ISM_REF_PIC    67                   /* the box's middle is this 176-wide picture's: the others are 144 or 160 wide, placed each its own way */
static const struct { uint8_t kind, set, pic, place; const char *section, *name; int8_t dx; uint8_t scale; int8_t dy; uint8_t en; } captions[] = {
    /* (text in English too since 0.286.0: Dan, "we cannot rely on the PSP system font") */
    { 0x85, 18, 9, ON_GRID, "entry_mode", "load", 0, 0, 0, 1 }, { 0x85, 18, 10, ON_GRID, "entry_mode", "entry", 0, 0, 0, 1 },
    { 0x85, 18, 11, ON_GRID, "entry_mode", "view", 0, 0, 0, 1 }, { 0x85, 18, 12, ON_GRID, "entry_mode", "delete", 0, 0, 0, 1 },
    { 0x85, 18, 13, ON_GRID, "entry_mode", "exit", 0, 0, 0, 1 }, { 0x85, 18, 14, ON_GRID, "entry_mode", "data", 0, 0, 0, 1 },
    { 0x85, 18, 15, ON_GRID, "entry_mode", "kinds", -7, 0, 0, 1 }, { 0x85, 18, 21, ON_GRID, "entry_mode", "ask_delete", 8, 0, 0, 1 },
    { 0x85, 18, 22, ON_GRID, "entry_mode", "overwrite", 0, 0, 0, 1 }, { 0x85, 18, 23, ON_GRID, "entry_mode", "network", 0, 0, 0, 1 },
    { 0x7E, 29, 100, ON_SCREEN, "entry_data", "no_ism_plus", 0 },
    /* WORLD TOUR's LOAD DATA (from the START MENU's LOAD GAME): its help line, kind 0x8C in set 33, the
       picture at +84; the lines are left-aligned in the picture, so ours are centred 8 left of its middle,
       on the purple box; text in English too (0.285.0, Dan: no PSP save font in English either) */
    { 0x8C, 33, 87, ON_GRID, "world_tour_load", "choose", -8, 0, 0, 1 },
    /* The save questions and messages, Yes / No among them (0.280.0): the PSP-styled pictures of sprite
       set 28 (kind-0x88 objects, the picture at +84), text in English too (Dan: "replace with another
       font for both languages"), as the ENTRY MODE's two questions above */
    { 0x88, 28, 2, ON_GRID, "save_messages", "msg_002", 0, 0, 0, 1 },
    { 0x88, 28, 3, ON_GRID, "save_messages", "msg_003", 0, 0, 0, 1 },
    { 0x88, 28, 4, ON_GRID, "save_messages", "msg_004", 0, 0, 0, 1 },
    { 0x88, 28, 5, ON_GRID, "save_messages", "msg_005", 0, 0, 0, 1 },
    { 0x88, 28, 6, ON_GRID, "save_messages", "msg_006", 0, 0, 0, 1 },
    { 0x88, 28, 7, ON_GRID, "save_messages", "msg_007", 0, 0, 0, 1 },
    { 0x88, 28, 8, ON_GRID, "save_messages", "msg_008", 0, 0, 0, 1 },
    { 0x88, 28, 9, ON_GRID, "save_messages", "msg_009", 0, 0, 0, 1 },
    /* ENTRY MODE's questions (DELETE, overwrite) put the same Yes / No up in the second object list */
    { 0x7D, 28, 8, ON_GRID, "save_messages", "msg_008", 0, 0, 0, 1 },
    { 0x7D, 28, 9, ON_GRID, "save_messages", "msg_009", 0, 0, 0, 1 },
    { 0x88, 28, 14, ON_GRID, "save_messages", "msg_014", 0, 0, 0, 1 },
    { 0x88, 28, 15, ON_GRID, "save_messages", "msg_015", 0, 0, 0, 1 },
    { 0x88, 28, 17, ON_GRID, "save_messages", "msg_017", 0, 0, 0, 1 },
    { 0x88, 28, 18, ON_GRID, "save_messages", "msg_018", 0, 0, 0, 1 },
    { 0x88, 28, 20, ON_GRID, "save_messages", "msg_020", 0, 0, 0, 1 },
    { 0x88, 28, 21, ON_GRID, "save_messages", "msg_021", 0, 0, 0, 1 },
    { 0x88, 28, 22, ON_GRID, "save_messages", "msg_022", 0, 0, 0, 1 },
    { 0x88, 28, 23, ON_GRID, "save_messages", "msg_023", 0, 0, 0, 1 },
    { 0x88, 28, 24, ON_GRID, "save_messages", "msg_024", 0, 0, 0, 1 },
    { 0x88, 28, 25, ON_GRID, "save_messages", "msg_025", 0, 0, 0, 1 },
    { 0x88, 28, 37, ON_GRID, "save_messages", "msg_037", 0, 0, 0, 1 },
    { 0x88, 28, 39, ON_GRID, "save_messages", "msg_039", 0, 0, 0, 1 },
    { 0x88, 28, 45, ON_GRID, "save_messages", "msg_045", 0, 0, 0, 1 },
    { 0x88, 28, 47, ON_GRID, "save_messages", "msg_047", 0, 0, 0, 1 },
    { 0x88, 28, 49, ON_GRID, "save_messages", "msg_049", 0, 0, 0, 1 },
    { 0x88, 28, 64, ON_GRID, "save_messages", "msg_064", 0, 0, 0, 1 },
    { 0x88, 28, 65, ON_GRID, "save_messages", "msg_065", 0, 0, 0, 1 },
    { 0x88, 28, 66, ON_GRID, "save_messages", "msg_066", 0, 0, 0, 1 },
    { 0x88, 28, 67, ON_GRID, "save_messages", "msg_067", 0, 0, 0, 1 },
    { 0x88, 28, 71, ON_GRID, "save_messages", "msg_071", 0, 0, 0, 1 },
    { 0x88, 28, 72, ON_GRID, "save_messages", "msg_072", 0, 0, 0, 1 },
    { 0x88, 28, 73, ON_GRID, "save_messages", "msg_073", 0, 0, 0, 1 },
    { 0x88, 28, 74, ON_GRID, "save_messages", "msg_074", 0, 0, 0, 1 },
    { 0x88, 28, 75, ON_GRID, "save_messages", "msg_075", 0, 0, 0, 1 },
    { 0x88, 28, 76, ON_GRID, "save_messages", "msg_076", 0, 0, 0, 1 },
    { 0x88, 28, 81, ON_GRID, "save_messages", "msg_081", 0, 0, 0, 1 },
    /* EDIT MODE's SAVE: "Data Saved" in place of "Save completed." (0.285.0, Dan), chosen below by
       saves_edit_saved (the table's first match is msg_014) */
    { 0x88, 28, 14, ON_GRID, "save_messages", "data_saved", 0, 0, 0, 1 },
    /* The ISM PLUS descriptions: EDIT MODE's (kind-0x9B objects, the picture at +84) and the record
       screen's (ENTRY MODE's VIEW, World Tour's SET UP: kind 0x7E), sprite set 29's pictures 66 - 90 and
       116 - 118 (Air Chain Combo, Restart Knock Down, Restart Damage: 0.295.4). Their lines are joined and
       wrapped again to the box, at the biggest size it takes (ism_wrap, ism_scale). */
#define ISM_DESC(n) { 0x9B, 29, n, ON_SCREEN, "ism_plus", "desc_" #n, ISM_DX, 58, -16 }, { 0x7E, 29, n, ON_SCREEN, "ism_plus", "desc_" #n, ISM_DX_RECORD, 58, ISM_DY_RECORD }
    ISM_DESC(66), ISM_DESC(67), ISM_DESC(68), ISM_DESC(69), ISM_DESC(70), ISM_DESC(71), ISM_DESC(72),
    ISM_DESC(73), ISM_DESC(74), ISM_DESC(75), ISM_DESC(76), ISM_DESC(77), ISM_DESC(78), ISM_DESC(79),
    ISM_DESC(80), ISM_DESC(81), ISM_DESC(82), ISM_DESC(83), ISM_DESC(84), ISM_DESC(85), ISM_DESC(86),
    ISM_DESC(87), ISM_DESC(88), ISM_DESC(89), ISM_DESC(90), ISM_DESC(116), ISM_DESC(117), ISM_DESC(118),
    /* World Tour's ISM PLUS gain screen (after a fight): the description beside YOU GOT, a kind-0x80
       object of type 3 (fight_round.c's 0x0883B510), the picture at +84 (0.295.5) */
#define ISM_GAIN(n) { 0x80, 29, n, ON_GRID, "ism_plus", "desc_" #n, ISM_DX_GAIN, 0, ISM_DY_GAIN }
    ISM_GAIN(66), ISM_GAIN(67), ISM_GAIN(68), ISM_GAIN(69), ISM_GAIN(70), ISM_GAIN(71), ISM_GAIN(72),
    ISM_GAIN(73), ISM_GAIN(74), ISM_GAIN(75), ISM_GAIN(76), ISM_GAIN(77), ISM_GAIN(78), ISM_GAIN(79),
    ISM_GAIN(80), ISM_GAIN(81), ISM_GAIN(82), ISM_GAIN(83), ISM_GAIN(84), ISM_GAIN(85), ISM_GAIN(86),
    ISM_GAIN(87), ISM_GAIN(88), ISM_GAIN(89), ISM_GAIN(90), ISM_GAIN(116), ISM_GAIN(117), ISM_GAIN(118),
    /* World Tour's condition lines in the INFO box before a fight: kind-0x80 objects of type 3 in set 29,
       pictures 216 - 230 (and 18 - 27), the picture at +84; text in English too (0.295.5, Dan: "our own
       font for all languages") */
#define WT_INFO(n) { 0x80, 29, n, ON_GRID, "world_tour_info", "info_" #n, WT_INFO_DX, 0, WT_INFO_DY, 1 }
    WT_INFO(18), WT_INFO(19), WT_INFO(20), WT_INFO(21), WT_INFO(22), WT_INFO(23), WT_INFO(24), WT_INFO(25),
    WT_INFO(26), WT_INFO(27), WT_INFO(216), WT_INFO(217), WT_INFO(218), WT_INFO(219), WT_INFO(220),
    WT_INFO(221), WT_INFO(222), WT_INFO(223), WT_INFO(224), WT_INFO(225), WT_INFO(226), WT_INFO(227),
    WT_INFO(228), WT_INFO(229), WT_INFO(230),
};
#define N_CAPTIONS (int)(sizeof captions / sizeof *captions)
#define SCREEN_SCALE  0.8f                  /* (ON_SCREEN: the picture's letters are smaller than font 1's) */

static uint32_t cap_tex, cap_desc, cap_list;
static struct { int caption, generation, width, lines; } slot[CAP_SLOTS];

static int cap_build(void) {
    if (cap_tex) return 1;
    if (!build()) return 0;
    uint32_t m = rt_alloc_ext(CAP_TEX_W * CAP_TEX_H * 2 * CAP_SLOTS + 0x80, 256, "ENTRY text");
    if (!m) return 0;
    cap_tex = m; cap_desc = m + CAP_TEX_W * CAP_TEX_H * 2 * CAP_SLOTS; cap_list = cap_desc + 0x48;
    memcpy(HOST(cap_desc), HOST(RW(PAGES + 0x14)), 0x44);
    WW(cap_desc, OUR_PAGE); WW(cap_desc + 4, 0); WW(cap_desc + 0x18, 0x01000000);
    WW(cap_desc + 0x24, CAP_TEX_W); WW(cap_desc + 0x28, CAP_TEX_H * CAP_SLOTS);
    uint32_t d0 = RW(TEXT_TEXTURES);
    WW(cap_list + 8, RW(d0)); WW(cap_list + 12, RW(d0 + 4)); WW(cap_list + 16, OUR_PAGE);
    WW(cap_list, cap_list + 8); WW(cap_list + 4, 1);
    for (int i = 0; i < CAP_SLOTS; i++) slot[i].caption = -1;
    return 1;
}

/* the fill of caption k's letters at row y of a 16-row line: white, or the ISM-PLUS message's yellow
   to red */
static uint16_t cap_fill(int k, int y) {
    if (captions[k].place != ON_SCREEN || !strcmp(captions[k].section, "world_tour_info")) return rgb(0xF8, 0xF8, 0xF8);
    int t = y < 3 ? 0 : y > 12 ? 9 : y - 3;
    return rgb(0xF8, 0xE8 - t * 20, 0x40 - t * 4);
}

/* text wrapped at width letters a line (into out, when given): at the last space that fits, a word longer
   than a line cut; the number of lines, or CAP_LINES + 1 when they are more than a slot holds */
static int ism_wrap(const char *text, int width, char out[][ISM_WRAP + 1]) {
    int n = 0;
    const char *p = text;
    for (;;) {
        while (*p == ' ') p++;
        if (!*p) return n;
        if (n == CAP_LINES) return CAP_LINES + 1;
        int len = (int)strlen(p), cut = len;
        if (len > width) {
            cut = width;
            while (cut > 0 && p[cut] != ' ') cut--;
            if (cut == 0) cut = width;
        }
        int keep = cut;
        while (keep > 0 && p[keep - 1] == ' ') keep--;
        if (out) { memcpy(out[n], p, (size_t)keep); out[n][keep] = 0; }
        n++; p += cut;
    }
}

/* caption k's lines in the language into slot s; 0 if the language hasn't its first */
static int cap_make(int s, int k) {
    char id[64];
    const char *line[CAP_LINES] = { 0 };
    for (int j = 0; j < CAP_LINES; j++) {
        const char *name = captions[k].name;
        if (FEATURE(SAVES) && !strcmp(name, "load") && !strcmp(captions[k].section, "entry_mode")) name = "load_character_data";   /* (no choice: saves.c) */
        if (FEATURE(SAVES) && !strcmp(name, "delete") && !strcmp(captions[k].section, "entry_mode")) name = "delete_character_data";   /* (for good: saves.c) */
        if (FEATURE(SAVES) && !strcmp(name, "ask_delete") && !strcmp(captions[k].section, "entry_mode")) name = "ask_remove_entry";   /* (MANAGE's REMOVE ENTRY asks it) */
        /* the save screens' slots hold World Tour's and EDIT MODE's characters both: CHARACTER DATA when
           saving (Dan, 2026-12-03; World Tour's LOAD keeps WORLD TOUR DATA) */
        if (FEATURE(SAVES) && !strcmp(captions[k].section, "save_messages") && (!strcmp(name, "msg_039") || !strcmp(name, "msg_066") || !strcmp(name, "msg_067"))) {
            static char cd[24]; snprintf(cd, sizeof cd, "%s_cd", captions[k].name); name = cd;
        }
        snprintf(id, sizeof id, "%s.%s_%d", captions[k].section, name, j + 1);
        line[j] = captions[k].en ? translations_id(id) : translations_id_own(id);   /* (en: the English as text too) */
    }
    if (!line[0]) return 0;
    /* the ISM PLUS descriptions: the lines joined and wrapped again at ISM_WRAP letters, so a line takes
       the box's width (Dan, 2026-12-04: the Italian sat in a narrow column); kept as written if that
       makes more lines than a slot holds */
    static char wrapped[CAP_LINES][ISM_WRAP + 1];
    if (!strcmp(captions[k].section, "ism_plus")) {
        char all[CAP_LINES * 64] = "";
        for (int j = 0; j < CAP_LINES && line[j] && line[j][0]; j++) {
            if (all[0]) strncat(all, " ", sizeof all - strlen(all) - 1);
            strncat(all, line[j], sizeof all - strlen(all) - 1);
        }
        /* the fewest lines at ISM_WRAP letters, then as narrow as still gives that many: the lines come
           out about even (no one word left alone on the last) */
        int n = ism_wrap(all, ISM_WRAP, wrapped), ok = n > 0 && n <= CAP_LINES;
        if (ok) {
            int w = ISM_WRAP;
            while (w > 8 && ism_wrap(all, w - 1, NULL) == n) w--;
            ism_wrap(all, w, wrapped);
        }
        if (ok && n) for (int j = 0; j < CAP_LINES; j++) line[j] = j < n ? wrapped[j] : NULL;
    }
    uint32_t base = cap_tex + (uint32_t)(s * CAP_TEX_W * CAP_TEX_H * 2);
    memset(HOST(base), 0, CAP_TEX_W * CAP_TEX_H * 2);
    slot[s].width = 0; slot[s].lines = 1;
    while (slot[s].lines < CAP_LINES && line[slot[s].lines] && line[slot[s].lines][0]) slot[s].lines++;
    for (int j = 0; j < slot[s].lines; j++) {                /* the longest line: each centred on it */
        int len = (int)strlen(line[j]);
        if (len > CAP_TEX_W / GLYPH_W) len = CAP_TEX_W / GLYPH_W;
        if (len > slot[s].width) slot[s].width = len;
    }
    for (int j = 0; j < slot[s].lines; j++) {
        int len = (int)strlen(line[j]);
        if (len > CAP_TEX_W / GLYPH_W) len = CAP_TEX_W / GLYPH_W;
        int x0 = (slot[s].width - len) * GLYPH_W / 2;
        for (int i = 0; i < len; i++) for (int y = 0; y < GLYPH_H; y++) for (int x = 0; x < GLYPH_W; x++) {
            uint16_t p = font1((unsigned char)line[j][i], x, y);
            if (!(p >> 15)) continue;
            int r = p & 31, g = (p >> 5) & 31, b = (p >> 10) & 31, l = (r * 77 + g * 150 + b * 29) >> 8;
            WH(base + (uint32_t)(((j * GLYPH_H + y) * CAP_TEX_W + x0 + i * GLYPH_W + x) * 2),
               l >= 14 ? cap_fill(k, y) : rgb(0x40, 0x40, 0x50));
        }
    }
    return 1;
}

/* The record screen (ENTRY MODE's VIEW, World Tour's SET UP) and EDIT MODE dim a panel that is not the one
   chosen with a black, see-through box of the third list over it (kind 0x13 or 0x1B, a plain rectangle,
   all four corners black, alpha under 0xFF): the game's pictures under it come out darker, as the
   ISM-PLUS panel's "You do not have / ISM-PLUS.". Ours are drawn after the text pass, over that box, so
   they take its shade here: the colour our lines are drawn in (ABGR), at (mx, my) of the text grid
   (Dan, 2026-12-04: in ITALIANO the message stayed bright).
   World Tour's GO NEXT / SET UP question after a fight dims the whole screen the same way, with a box of
   kind 0x16 over all of it (384 x 256 from the top left); a smaller one of that kind is a panel's own
   see-through backdrop (the V-ISM EXP panel's), under its text, so only the whole-screen one counts
   (Dan, 2026-12-04: the INFO line stayed bright under GO NEXT; 0.295.5). */
#define SHADE_ALPHA   136
#define SCREEN_W      384
#define SCREEN_H      256
static int shade_black(uint32_t p) {
    for (uint32_t j = 0; j < 4; j++) if (RB(p + 36 + j) | RB(p + 42 + j) | RB(p + 48 + j)) return 0;
    return 1;
}
/* (translations_tabs.c too: EDIT MODE's SAVE / EXIT under the same kind of box, 0.295.3) */
uint32_t translations_shade_at(float mx, float my) {
    float keep = 1.0f;
    for (uint32_t i = 0; i < 32; i++) {
        uint32_t p = PIECES + 0x94u * i;
        int kind = RB(p + 91), a = RB(p + SHADE_ALPHA);
        int whole_screen = kind == 0x16 && (int16_t)RH(p + 14) >= SCREEN_W && (int16_t)RH(p + 26) >= SCREEN_H;
        if (!RB(p + 90) || (kind != 0x13 && kind != 0x1B && !whole_screen) || RB(p + 88) != 0 || RB(p + 3) != 0 || a == 0 || a >= 0xFF || !shade_black(p)) continue;
        int flip = RB(p + 89) != 0, x = (int16_t)RH(p + 6), y = (int16_t)RH(p + 10);
        if (!flip) y = 240 - y;
        int x0 = x + (int16_t)RH(p + 12), x1 = x0 + (int16_t)RH(p + 14);
        int y0 = flip ? y + (int16_t)RH(p + 24) : y - (int16_t)RH(p + 24), y1 = y0 + (int16_t)RH(p + 26);
        if (mx >= x0 && mx < x1 && my >= y0 && my < y1) keep *= 1.0f - a / 255.0f;
    }
    uint32_t v = (uint32_t)(255.0f * keep + 0.5f);
    return 0xFF000000u | v << 16 | v << 8 | v;
}

/* slot s's lines centred on (mid_x, mid_y) of the text grid, at scale */
static void cap_quad(Cpu *c, int s, float mid_x, float mid_y, float scale) {
    float w = (float)(slot[s].width * GLYPH_W) * scale, h = (float)(slot[s].lines * GLYPH_H) * scale;
    float sx = ffrom(RW(0x08E759E8)), sy = ffrom(RW(0x08E759EC)), ox = ffrom(RW(0x08E75A04)), oy = ffrom(RW(0x08E75A0C));
    float x = mid_x - w / 2, y = mid_y - h / 2;
    uint32_t xy = prim + 0x10, col = xy + 0x10, uv = col + 0x10;
    int x0 = (int)(x * sx + ox + 0.5f), y0 = (int)(y * sy + oy + 0.5f);
    int x1 = (int)((x + w) * sx + ox + 0.5f), y1 = (int)((y + h) * sy + oy + 0.5f);
    int v0 = s * CAP_TEX_H, v1 = v0 + slot[s].lines * GLYPH_H, u1 = slot[s].width * GLYPH_W;
    WH(xy + 0, x0); WH(xy + 2, y0); WH(xy + 4, x1); WH(xy + 6, y0); WH(xy + 8, x1); WH(xy + 0xA, y1); WH(xy + 0xC, x0); WH(xy + 0xE, y1);
    uint32_t colour = translations_shade_at(mid_x, mid_y);
    for (int i = 0; i < 4; i++) WW(col + 4u * (uint32_t)i, colour);
    WH(uv + 0, 0); WH(uv + 2, v0); WH(uv + 4, u1); WH(uv + 6, v0); WH(uv + 8, u1); WH(uv + 0xA, v1); WH(uv + 0xC, 0); WH(uv + 0xE, v1);
    WW(prim, xy); WW(prim + 4, col); WW(prim + 8, uv); WW(prim + 0xC, 4);
    c->r[4] = prim; c->r[5] = 4; c->r[6] = 0x80000060u; c->f[12] = fbits(LAYER);
    c->r[31] = 0x0880B0E8; f_089E1618(c);
}

/* the picture object o shows, by how its kind keeps it (-1: none) */
static int shown_picture(uint32_t o, int kind) {
    if (kind != 0x85) return (int)RH(o + 84);
    uint32_t a = RW(o + 28);
    return a >= 0x08800000u && a < 0x0A000000u ? (int)RH(a + 4) : -1;
}

int saves_entry_box_open(void);             /* saves.c: ENTRY MODE's ADD / REMOVE box over the help box */
int saves_edit_saving(void);                /* saves.c: EDIT MODE's SAVE, while the icon shows */
int saves_edit_saved(void);                 /* saves.c: EDIT MODE's SAVE, done */
/* Sprite set 28's pictures are the save screens' messages, one a picture (msg_NNN is picture NNN). The
   captions table has every one but those only the PSP's memory stick shows ("Checking Memory Stick
   Duo...", "Saving data... Please do not turn off the PSP...", "Loading data..." and the rest): with
   Enhanced saves these are never shown, in any mode (Dan, 2026-12-03: no references to memory cards,
   only our icon). The box stays empty while the save or load happens. */
static int is_caption_pic(int kind, int set, int pic) {
    for (int k = 0; k < N_CAPTIONS; k++) if (captions[k].kind == kind && captions[k].set == set && captions[k].pic == pic) return 1;
    return 0;
}
static int memory_stick_pic(uint32_t o) {
    return RB(o + 2) == 0x88 && RH(o + 86) == 28 && !is_caption_pic(0x88, 28, shown_picture(o, 0x88));
}
/* selectscreen.c, with Enhanced saves and translations off (with them on, translations_captions_draw
   does the same) */
void translations_memory_stick_hide(void) {
    for (uint32_t i = 0; i < 32 + 16; i++) {
        uint32_t o = i < 32 ? SPRITES + 0xC0u * i : SPRITES2 + 0xC0u * (i - 32);
        if (RB(o) && memory_stick_pic(o)) away(o + 22, 1);
    }
}
static int data_saved_k(void) {
    for (int k = 0; k < N_CAPTIONS; k++) if (!strcmp(captions[k].name, "data_saved")) return k;
    return N_CAPTIONS;
}

/* With Enhanced saves ENTRY MODE's LOAD and DELETE have one line of their own (cap_make); the game's
   pictures they stand for are not in the middle of the purple box, so the line is moved to its middle */
static int saves_line_dx(int k) {
    if (!FEATURE(SAVES) || strcmp(captions[k].section, "entry_mode")) return 0;
    if (!strcmp(captions[k].name, "load")) return -7;
    if (!strcmp(captions[k].name, "delete")) return -5;
    return 0;
}

/* World Tour's INFO box (kind-0x80 objects, types 2 and 3: its tag and its line) is drawn by the box's
   own object (type 7, at 0x08B01F80), the two it holds at +40 and +44: the ISM PLUS gain screen makes
   the description and a new tag and puts them in their place, the old line staying live but no longer
   drawn (0.295.5) */
#define WT_INFO_BOX  0x08B01F80u
static int info_box_shows(uint32_t o) {
    if (RB(o + 2) != 0x80 || RB(o + 3) > 3) return 1;
    uint32_t box = RW(WT_INFO_BOX);
    if (box < 0x08800000u || box >= 0x0A000000u) return 0;
    return RW(box + 40) == o || RW(box + 44) == o;
}

/* selectscreen.c, at the end of the text pass (after the MODE MENU's) */
void translations_captions_draw(Cpu *c) {
    struct { uint32_t o; int k; } on[CAP_SLOTS]; int n = 0;
    for (uint32_t i = 0; i < 32 + 16 && n < CAP_SLOTS; i++) {   /* the first object list, then the second */
        uint32_t o = i < 32 ? SPRITES + 0xC0u * i : SPRITES2 + 0xC0u * (i - 32);
        if (!RB(o)) continue;
        int kind = RB(o + 2), set = (int)RH(o + 86), k = 0;
        while (k < N_CAPTIONS && (captions[k].kind != kind || captions[k].set != set)) k++;
        if (k == N_CAPTIONS) continue;                       /* (no caption of this kind and set) */
        int pic = shown_picture(o, kind);
        k = 0;
        while (k < N_CAPTIONS && (captions[k].kind != kind || captions[k].set != set || captions[k].pic != pic)) k++;
        int16_t y = (int16_t)RH(o + 22);
        if (kind == 0x88 && set == 28 && (saves_edit_saving() || (FEATURE(SAVES) && memory_stick_pic(o)))) { away(o + 22, 1); continue; }   /* (the box empty while the icon shows; no memory stick text) */
        if (k < N_CAPTIONS && pic == 14 && set == 28 && saves_edit_saved()) k = data_saved_k();
        if (k < N_CAPTIONS && FEATURE(SAVES) && !strcmp(captions[k].section, "entry_mode") && saves_entry_box_open()) { away(o + 22, 1); continue; }   /* (saves.c's box in its place) */
        if (k < N_CAPTIONS && !info_box_shows(o)) continue;   /* (no longer drawn: left as it is) */
        if (k == N_CAPTIONS || !RB(o + 1)) { if (y >= AWAY / 2) away(o + 22, 0); continue; }
        on[n].o = o; on[n].k = k; n++;
    }
    if (!n) return;
    int gen = translations_generation();
    if (!cap_build()) return;
    int drawn = 0;
    uint32_t keep_r[32], keep_f12 = c->f[12];
    uint32_t e = PAGES + 0x18u * OUR_PAGE, keep_page[6];
    for (int j = 0; j < n; j++) {
        int k = on[j].k;
        if (slot[j].caption != k || slot[j].generation != gen) {
            slot[j].generation = gen;
            slot[j].caption = cap_make(j, k) ? k : -2 - k;
        }
        uint32_t o = on[j].o;
        if (slot[j].caption != k) { away(o + 22, 0); continue; }
        away(o + 22, 1);
        int16_t x = (int16_t)RH(o + 18), y = (int16_t)(RH(o + 22) - AWAY);
        uint32_t pics = RW(MENU_SPRITES + 4u * captions[k].set), pe = pics + 12u * captions[k].pic;
        int cols = (int)RB(pe + 4), rows = (int)RB(pe + 5), ax = (int16_t)RH(pe + 6), ay = (int16_t)RH(pe + 8);
        if (!drawn) {
            memcpy(keep_r, c->r, sizeof keep_r);
            for (int i = 0; i < 6; i++) keep_page[i] = RW(e + 4u * (uint32_t)i);
            WW(e, cap_tex); WW(e + 4, cap_tex); WW(e + 8, 0); WW(e + 0xC, 0); WW(e + 0x10, 0x80000000u); WW(e + 0x14, cap_desc);
            c->r[4] = cap_list; c->r[31] = 0x0880B0E8; f_089E0CF4(c);
            drawn = 1;
        }
        if (captions[k].place == ON_GRID) {
            int fit_w = strcmp(captions[k].section, "world_tour_info") ? CAP_FIT_W : WT_INFO_FIT_W;
            float fit = slot[j].width * GLYPH_W > fit_w ? (float)fit_w / (float)(slot[j].width * GLYPH_W) : 1.0f;
            int mid_x = x - ax + cols * 8;
            if (!strcmp(captions[k].section, "ism_plus")) {   /* (World Tour's gain screen: the box's middle, as below) */
                uint32_t re = pics + 12u * ISM_REF_PIC;
                mid_x = x - (int16_t)RH(re + 6) + (int)RB(re + 4) * 8;
                fit = ISM_SCALE;
            }
            else if (captions[k].scale) fit = captions[k].scale / 100.0f;
            cap_quad(c, j, (float)(mid_x + captions[k].dx + saves_line_dx(k)), (float)(240 - y - ay + rows * 8 + captions[k].dy), fit);
        }
        else {
            float sx = ffrom(RW(0x08E759E8)), sy = ffrom(RW(0x08E759EC)), ox = ffrom(RW(0x08E75A04)), oy = ffrom(RW(0x08E75A0C));
            int mid_x = x - ax + cols * 8;
            if (!strcmp(captions[k].section, "ism_plus")) {   /* (the box's middle, whatever the picture's width) */
                uint32_t re = pics + 12u * ISM_REF_PIC;
                mid_x = x - (int16_t)RH(re + 6) + (int)RB(re + 4) * 8;
            }
            float px = (float)(mid_x - 5 + captions[k].dx), py = (float)(y - ay - 50 + rows * 8 + captions[k].dy);   /* (where its letters sit) */
            float scale = captions[k].scale ? captions[k].scale / 100.0f : SCREEN_SCALE;
            if (!strcmp(captions[k].section, "ism_plus")) scale = ISM_SCALE;
            cap_quad(c, j, (px - ox) / sx, (py - oy) / sy, scale);
        }
    }
    if (!drawn) return;
    c->r[4] = TEXT_TEXTURES; c->r[31] = 0x0880B0E8; f_089E0CF4(c);
    for (int i = 0; i < 6; i++) WW(e + 4u * (uint32_t)i, keep_page[i]);
    memcpy(c->r, keep_r, sizeof keep_r); c->f[12] = keep_f12;
}
