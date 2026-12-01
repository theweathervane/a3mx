/* Enhanced saves without the PSP's save screens (the saves rework, docs/SAVES.md).
 *
 * The game saves and loads through screens of its own around the PSP's save utility: the boot's
 * auto-load (0x08816BBC), the auto-save on the way back to the MODE MENU (0x0881725C) and the save
 * task (0x08817834: SAVE LOAD's rows, World Tour, ENTRY MODE, EDIT MODE, NETWORK, the continue
 * prompt). Each asks whether a memory stick is in, how much room it has, whether the file is there,
 * then puts up "Auto-saving SYSTEM DATA... Please do not turn off the PSP", "Save completed." and
 * Yes / No questions, running frames of its own while it does.
 *
 * Here those three are answered directly (SFA_FUNC_WRAPPED in src/core/object/batch_save344.c and
 * batch_save382.c): the image the game would have written is built from the game's memory, as
 * 0x088168E0 builds it, and kept in a3mx.dat / a3mx.cfg (savestore.c); a load reads it into the game's
 * read buffer and lets the game's own job step (0x08816FC4) copy it in and put it in effect (volumes,
 * language, AUTO SAVE). No memory stick, no questions, no frames of their own. What the callers read
 * afterwards is set as a finished save or load would leave it.
 *
 * While a save or a load happens, the bottom right corner says so (saves_indicator_draw, called after
 * the text pass by selectscreen.c): the fight's V win mark, growing a little and back once a second,
 * for at least half a second (the words SAVING... / LOADING... instead if the picture can't be read).
 *
 * Not here: the EDIT MODE file screens' own loops (0x08818094, 0x088186F8): they still run as the
 * game's, kept off screen by sysdata.c. PSP original (--no-extensions, or --features -saves) is the game's own flow throughout.
 */
#include "rt.h"
#include "ext_features.h"
#include "png_decode.h"
#include <string.h>
#include <stdio.h>
#include <math.h>

/* ---------------------------------------------------------------- the game's save memory */
#define JOB          0x09523C60u    /* the save task: +2 step (0 = done), +4 message, +5 result, +6 slot,
                                       +8 saving, +10 what it is for, +12 what a load takes */
#define SAVE_PARAMS  0x08D5C7C0u    /* the save utility's parameters (+28 its result) */
#define SAVE_DATA    0x08AEF4D8u    /* the image is built here, and a load is read here (0x12000 bytes) */
#define SAVE_DATA_SZ 0x12000u
#define SAVE_WRITTEN 0x0951F94Bu    /* u8: set by a save */
#define DIALOG_UP    0x08AD3D38u    /* u32: 0x100 while the utility runs */
#define DIALOG_STATE 0x08AD7CD0u    /* u32: its last state (0 done) */
#define MARK_AT      0x280u
#define MARK         0x3399u

enum { KIND_SYSTEM = 0, KIND_WORLD_TOUR = 1, KIND_ENTRY = 4 };   /* the save task's b */
#define MSG_SAVE_DONE 0x0E          /* "Save completed." */
#define MSG_SAVE_FAIL 0x0F          /* "Save failed." */
#define MSG_LOAD_DONE 0x11          /* "Load completed." */

typedef struct { uint32_t off, len, mem; } Piece;
static const Piece sys_pieces[] = {             /* as 0x088168E0 and 0x08816FC4 (savestore.c, sysdata.c) */
    { 0x284, 0x208, 0x08A058A0u }, { 0x48C, 0x17C0, 0x08A05AA8u }, { 0x1C4C, 0x3C0, 0x08A07268u },
    { 0x200C, 0x140, 0x08A07628u }, { 0x214C, 0x13F8, 0x09519588u }, { 0x3544, 4, 0x08A05894u },
};
static const Piece wtr_pieces[] = { { 0x284, 0x174C, 0x09517E38u } };
const char *store_file(int world_tour);                               /* savestore.c: STFALPH3.SYS / .WTR */
#define SYS_FILE store_file(0)
#define WTR_FILE store_file(1)
#define SYS_SIZE 0x3600u
#define WTR_SIZE 0x1A00u

int store_save(const char *file, uint32_t buf, uint32_t n);          /* savestore.c */
long store_load(const char *file, uint32_t buf, uint32_t cap);
void sysdata_loaded(const char *file);                               /* sysdata.c */
void f_08816FC4(Cpu *c);                                             /* the save task's job step */

/* ---------------------------------------------------------------- the corner */
enum { SHOW_NONE, SHOW_SAVING, SHOW_LOADING };
#define SHOW_FRAMES 30                       /* half a second at least (Dan, 2026-12-01) */
#define MENU_SETUP_FRAMES 25
static int show_what;
static uint64_t show_from, show_until;
static void show(int what) {
    uint64_t now = rt_vblank_count();
    if (show_what != what || now > show_until) show_from = now;
    show_what = what;
    show_until = now + SHOW_FRAMES;
}
int saves_showing(void) { return show_what != SHOW_NONE && rt_vblank_count() <= show_until; }
void saves_show_loading(void) { show(SHOW_LOADING); }      /* bootmsg.c: the first start's notice */
void saves_show_loading_on_menu(int after) { show(SHOW_LOADING); show_until += (uint64_t)after; }   /* bootmenu.c: Boot to the MODE MENU, once the menu is shown */
/* sysdata.c: again as the MODE MENU is set up; it fades in for about 20 frames first, so the corner
   is given those too, and is up on the menu itself for its half second */
void saves_show_saving(void) { show(SHOW_SAVING); show_until += MENU_SETUP_FRAMES; }
int rt_save_notice_seen;                                  /* a3mx.cfg save_notice_seen (settings.c) */

/* ---------------------------------------------------------------- a save */
static void build(const Piece *p, size_t n) {
    memset(HOST(SAVE_DATA), 0, SAVE_DATA_SZ);
    WW(SAVE_DATA + MARK_AT, MARK);
    for (size_t i = 0; i < n; i++) memcpy(HOST(SAVE_DATA + p[i].off), HOST(p[i].mem), p[i].len);
}
/* kind 0 (system data) or 1 (World Tour): 1 when written */
static int save_kind(int kind) {
    int ok;
    if (kind == KIND_WORLD_TOUR) { build(wtr_pieces, 1); WB(SAVE_WRITTEN, 1); ok = store_save(WTR_FILE, SAVE_DATA, WTR_SIZE); }
    else { build(sys_pieces, sizeof sys_pieces / sizeof *sys_pieces); WB(SAVE_WRITTEN, 1); ok = store_save(SYS_FILE, SAVE_DATA, SYS_SIZE); }
    show(SHOW_SAVING);                       /* (a failure goes to the log only: Dan, a tiny file) */
    if (!ok) rt_warn("saves: the %s could not be written", kind == KIND_WORLD_TOUR ? "World Tour data" : "system data");
    return ok;
}

/* ---------------------------------------------------------------- a load */
/* kind 0 (system data), 1 (World Tour) or 4 (ENTRY MODE's characters, in the system data): 1 loaded
   and in effect, 0 not there, -1 not loaded. With no save yet, savestore.c makes one from the game's
   defaults (as Enhanced saves always has), so a load is always there: World Tour's LOAD GAME and ENTRY
   MODE's WORLD TOUR DATA with nothing saved start from a new World Tour, with no "no data" screen. */
static int load_kind(Cpu *c, int kind) {
    const char *file = kind == KIND_WORLD_TOUR ? WTR_FILE : SYS_FILE;
    if (store_load(file, SAVE_DATA, SAVE_DATA_SZ) < 0) return 0;
    if (RW(SAVE_DATA + MARK_AT) != MARK) return -1;
    sysdata_loaded(file);
    /* the job step as the utility leaves it when a load has finished: not running, state 0, result 0 */
    WW(DIALOG_UP, 0); WW(DIALOG_STATE, 0); WW(SAVE_PARAMS + 28, 0);
    WB(JOB + 6, 0); WB(JOB + 8, 0); WB(JOB + 12, (uint8_t)kind);
    uint32_t keep[32], f12 = c->f[12]; memcpy(keep, c->r, sizeof keep);
    c->r[31] = 0; f_08816FC4(c);
    uint32_t r = c->r[2];
    memcpy(c->r, keep, sizeof keep); c->f[12] = f12;
    if (r != 0) { rt_warn("saves: the game did not take the %s (0x%08X)", file, r); return -1; }
    show(SHOW_LOADING);
    return 1;
}

/* ---------------------------------------------------------------- the three entry points */
/* The boot's auto-load (0x08816BBC, src/core/task/title.c step 3): 1 = loaded. With no save the game's
   defaults are made one (savestore.c), so it always loads. */
int saves_boot_load(Cpu *c, uint32_t a0, int after) {
    (void)a0;
    if (after) return 0;
    if (load_kind(c, KIND_SYSTEM) != 1) return 0;        /* (the game's own, as on the PSP) */
    rt_log("saves: system data loaded");
    c->r[2] = 1;
    return 1;
}

/* the system data saved now (sysdata.c: the way back to the MODE MENU): 1 when written */
int saves_save_system(void) { return save_kind(KIND_SYSTEM); }

/* The auto-save on the way back to the MODE MENU (0x0881725C, src/core/task/mode_menu.c SAVE_WAIT):
   5 saved, 6 failed (sysdata.c goes on without it). AUTO SAVE is always on: the row is gone. */
int saves_auto_save(Cpu *c, uint32_t a0, int after) {
    (void)a0;
    if (after) return 0;
    c->r[2] = save_kind(KIND_SYSTEM) ? 5 : 6;
    return 1;
}

/* The save task (0x08817834, a0 = 1 to save, a1 = the kind), as it ends after a save or a load that
   worked: step 0, the "completed" message and result 0 (exsetting.c and the game read them). */
int saves_save_task(Cpu *c, uint32_t saving, int after) {
    if (after) return 0;
    int kind = (int8_t)c->r[5];
    if (saving) {
        if (kind != KIND_SYSTEM && kind != KIND_WORLD_TOUR) { rt_log("saves: save of kind %d left to the game", kind); return 0; }
        int ok = save_kind(kind);
        WB(JOB + 8, 1); WB(JOB + 10, (uint8_t)kind);
        WB(JOB + 2, 0); WB(JOB + 4, ok ? MSG_SAVE_DONE : MSG_SAVE_FAIL); WB(JOB + 5, ok ? 0 : 0xFF);
        return 1;
    }
    if (kind != KIND_SYSTEM && kind != KIND_WORLD_TOUR && kind != KIND_ENTRY) { rt_log("saves: load of kind %d left to the game", kind); return 0; }
    if (load_kind(c, kind) != 1) return 0;               /* (the game's own, kept off screen by sysdata.c) */
    WB(JOB + 8, 0); WB(JOB + 10, (uint8_t)kind);
    WB(JOB + 2, 0); WB(JOB + 4, MSG_LOAD_DONE); WB(JOB + 5, 0);
    return 1;
}

/* ---------------------------------------------------------------- drawing the corner
 * Textured quads through the game's 2D library, as padicons.c draws the MODE MENU's: our 16-bit
 * texture on page 0x3B only while drawing, layer 22. The words are in the game's own font (font 1, as
 * translations_menu.c draws its captions) and in the language chosen (assets/translations, section
 * [saves]: SAVING..., LOADING..., SAVE FAILED). */
void f_089E0CF4(Cpu *c);
void f_089E1618(Cpu *c);
const char *translations_text_of(const char *english);   /* translations.c (the English when it is off) */
int translations_generation(void);
#define PAGES      0x08B0C334u
#define TEXT_TEXTURES 0x08A05080u
#define OUR_PAGE   0x3B                      /* a page of its own (0x3C - 0x3E are translations_menu.c, padicons.c, selectscreen.c) */
#define LAYER      22
#define TEX_W      256
#define TEX_H      64
#define GLYPH_W    8
#define GLYPH_H    16
#define FONT_SET_H 144                       /* font 1's sheet: a colour set every 144 rows; colour 9's shapes */
#define FONT1_Y    32
#define WORD_MAX   ((ICON_U) / GLYPH_W)      /* letters a word can have */
#define ICON       32                        /* the icon: up to 32 x 32 at u 192, v 0 */
#define ICON_U     192
#define EDGE       4                         /* from the bottom right, in the 2D library's units */
#define GRID_W     384
#define GRID_H     224
#define PULSE      0.15f                     /* the icon grows and shrinks by this much, once a second */

/* The icon: the fight's V win mark (Dan's choice), from the extracted game graphics. The HUD draws it
   from its shared texture page (texture 0 of the list at 0x08A04D40, the cell 0xBE of picture 0xCE in
   list 9: u 224, v 176), which the fight loads from pit_u.pac's texture 4 (16-bit, 32-byte header,
   unswizzled): screens/pit/textures/04_texture_10000100.png. Without it the corner shows the words. */
#define ICON_STEM  "pit_u"
#define ICON_FILE  "04_texture_10000100.png"
#define ICON_X     224
#define ICON_Y     176
#define ICON_W     16
#define ICON_H     16
#define ICON_SHOWN 24                        /* drawn this size (before the pulse) */

static const char *const words[] = { "SAVING...", "LOADING..." };   /* without the icon, by SHOW_ - 1, v = GLYPH_H * i */
static int word_w[2];

static uint16_t c5551(uint32_t rgb) { return (uint16_t)(0x8000 | ((rgb >> 19) & 31) | (((rgb >> 11) & 31) << 5) | (((rgb >> 3) & 31) << 10)); }
static void texel(uint32_t m, int u, int v, uint16_t px) { if (u >= 0 && u < TEX_W && v >= 0 && v < TEX_H) WH(m + (uint32_t)((v * TEX_W + u) * 2), px); }

/* a texel of font 1's glyph for ch (as translations_menu.c reads it: colour 9's shapes) */
static uint16_t font1(int ch, int x, int y) {
    int i = ch - '!';
    if (i < 0 || i >= 96) return 0;
    int v = FONT_SET_H * 9 + FONT1_Y + (i / 32) * GLYPH_H + y, u = (i % 32) * GLYPH_W + x;
    uint32_t l = RW(TEXT_TEXTURES), pg = RW(l + 12u * (uint32_t)(v >> 8) + 8), t = RW(PAGES + 0x18u * pg);
    return t ? (uint16_t)RH(t + (uint32_t)(((v & 255) * 256 + u) * 2)) : 0;
}
/* the word in the language, white on a dark outline, at v: its width in texels; 0 while the font is not
   loaded yet (made again next time) */
static int word(uint32_t m, const char *english, int v) {
    const char *w = translations_text_of(english);
    int n = (int)strlen(w);
    if (n > WORD_MAX) n = WORD_MAX;
    for (int y = 0; y < GLYPH_H; y++) for (int u = 0; u < ICON_U; u++) texel(m, u, v + y, 0);
    int drawn = 0;
    for (int i = 0; i < n; i++) for (int y = 0; y < GLYPH_H; y++) for (int x = 0; x < GLYPH_W; x++) {
        uint16_t p = font1((unsigned char)w[i], x, y);
        if (!(p >> 15)) continue;
        drawn = 1;
        int r = p & 31, g = (p >> 5) & 31, b = (p >> 10) & 31, l = (r * 77 + g * 150 + b * 29) >> 8;
        texel(m, i * GLYPH_W + x, v + y, l >= 14 ? c5551(0xFFFFFF) : c5551(0x404050));
    }
    return drawn ? n * GLYPH_W : 0;
}

extern char rt_assets_root[1024];
int asset_index_folder(const char *root, const char *stem, char *out, size_t outn);
/* the V from the extracted graphics into the texture at ICON_U, 0: 1 when it is there */
static int icon(uint32_t m) {
    const char *stem = ICON_STEM;
    if (!rt_assets_root[0]) return 0;
    char folder[1100], path[1300], err[128];
    if (asset_index_folder(rt_assets_root, stem, folder, sizeof folder) != 0) return 0;
    snprintf(path, sizeof path, "%s/textures/%s", folder, ICON_FILE);
    PngImage img;
    if (png_decode_file(path, &img, err, sizeof err) != 0) { rt_log("saves: the V: %s: %s", path, err); return 0; }
    int ok = img.w >= ICON_X + ICON_W && img.h >= ICON_Y + ICON_H && ICON_W <= ICON && ICON_H <= ICON;
    for (int y = 0; ok && y < ICON_H; y++) for (int x = 0; x < ICON_W; x++) {
        const uint8_t *p = img.rgba + ((ICON_Y + y) * img.w + ICON_X + x) * 4;
        texel(m, ICON_U + x, y, p[3] >= 128 ? c5551((uint32_t)p[0] << 16 | (uint32_t)p[1] << 8 | p[2]) : 0);
    }
    png_free(&img);
    return ok;
}

static uint32_t tex, desc, list, prim;
static int have_icon, words_for = -1;        /* the language generation the words were made in */
static int make(void) {
    if (!tex) {
        uint32_t m = rt_alloc_ext(TEX_W * TEX_H * 2 + 0x100, 256, "save corner");
        if (!m) return 0;
        memset(HOST(m), 0, TEX_W * TEX_H * 2);
        have_icon = icon(m);
        if (!have_icon) rt_log("saves: no V for the corner: the words instead");
        tex = m;
        desc = m + TEX_W * TEX_H * 2;
        list = desc + 0x48; prim = list + 0x18;
        memcpy(HOST(desc), HOST(RW(PAGES + 0x14)), 0x44);   /* like page 0's (16-bit 5551) */
        WW(desc, OUR_PAGE); WW(desc + 4, 0); WW(desc + 0x18, 0x01000000); WW(desc + 0x24, TEX_W); WW(desc + 0x28, TEX_H);
        uint32_t d0 = RW(TEXT_TEXTURES);
        WW(list + 8, RW(d0)); WW(list + 12, RW(d0 + 4)); WW(list + 16, OUR_PAGE);
        WW(list, list + 8); WW(list + 4, 1);
    }
    int gen = FEATURE(TRANSLATIONS) ? translations_generation() : 0;
    if (gen != words_for) {
        int ok = 1;
        for (int i = 0; i < 2; i++) ok &= (word_w[i] = word(tex, words[i], GLYPH_H * i)) > 0;
        if (ok) words_for = gen;
    }
    return 1;
}

static uint32_t fbits(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
static float ffrom(uint32_t u) { float f; memcpy(&f, &u, 4); return f; }
/* texels u0, v0 (w x h) drawn at x0, y0 on screen, dw x dh */
static void quad(Cpu *c, int x0, int y0, int dw, int dh, int u0, int v0, int w, int h) {
    uint32_t xy = prim + 0x10, col = xy + 0x10, uv = col + 0x10;
    int x1 = x0 + dw, y1 = y0 + dh, u1 = u0 + w, v1 = v0 + h;
    WH(xy + 0, x0); WH(xy + 2, y0); WH(xy + 4, x1); WH(xy + 6, y0); WH(xy + 8, x1); WH(xy + 0xA, y1); WH(xy + 0xC, x0); WH(xy + 0xE, y1);
    for (int i = 0; i < 4; i++) WW(col + 4u * (uint32_t)i, 0xFFFFFFFFu);
    WH(uv + 0, u0); WH(uv + 2, v0); WH(uv + 4, u1); WH(uv + 6, v0); WH(uv + 8, u1); WH(uv + 0xA, v1); WH(uv + 0xC, u0); WH(uv + 0xE, v1);
    WW(prim, xy); WW(prim + 4, col); WW(prim + 8, uv); WW(prim + 0xC, 4);
    c->r[4] = prim; c->r[5] = 4; c->r[6] = 0x80000060u; c->f[12] = fbits(LAYER);
    c->r[31] = 0x0880B0E8; f_089E1618(c);
}

/* selectscreen.c, after the text pass, every frame: the corner while a save or a load is showing */
void saves_indicator_draw(Cpu *c) {
    if (!saves_showing() || !make()) return;
    uint32_t keep_r[32], keep_f12 = c->f[12]; memcpy(keep_r, c->r, sizeof keep_r);
    uint32_t e = PAGES + 0x18u * OUR_PAGE, keep_page[6];
    for (int i = 0; i < 6; i++) keep_page[i] = RW(e + 4u * (uint32_t)i);
    WW(e, tex); WW(e + 4, tex); WW(e + 8, 0); WW(e + 0xC, 0); WW(e + 0x10, 0x80000000u); WW(e + 0x14, desc);
    c->r[4] = list; c->r[31] = 0x0880B0E8; f_089E0CF4(c);
    float sx = ffrom(RW(0x08E759E8)), sy = ffrom(RW(0x08E759EC)), ox = ffrom(RW(0x08E75A04)), oy = ffrom(RW(0x08E75A0C));
    int right = (int)((GRID_W - EDGE) * sx + ox + 0.5f), bottom = (int)((GRID_H - EDGE) * sy + oy + 0.5f);   /* the 2D library's 384 x 224, as padicons.c */
    if (have_icon) {                         /* the V alone (Dan), growing a little and back once a second */
        float t = (float)(rt_vblank_count() - show_from) / 60.0f;
        float s = 1.0f + PULSE * 0.5f * (1.0f - cosf(t * 6.2831853f));   /* from its own size, never smaller */
        int dw = (int)(ICON_SHOWN * s + 0.5f), dh = (int)(ICON_SHOWN * s + 0.5f);
        int cx = right - ICON_SHOWN * 2 / 3, cy = bottom - ICON_SHOWN * 2 / 3;   /* room for it to grow */
        quad(c, cx - dw / 2, cy - dh / 2, dw, dh, ICON_U, 0, ICON_W, ICON_H);
    } else {
        int i = show_what - 1, ww = word_w[i];
        quad(c, right - ww, bottom - GLYPH_H, ww, GLYPH_H, 0, GLYPH_H * i, ww, GLYPH_H);
    }
    c->r[4] = TEXT_TEXTURES; c->r[31] = 0x0880B0E8; f_089E0CF4(c);
    for (int k = 0; k < 6; k++) WW(e + 4u * (uint32_t)k, keep_page[k]);
    memcpy(c->r, keep_r, sizeof keep_r); c->f[12] = keep_f12;
}
