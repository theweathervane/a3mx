/* Enhanced saves: the characters' tags (Dan, 2026-12-03).
 *
 * The game marks a character made or changed in EDIT MODE with a small star at the top left of its
 * portrait (record +58, set as EDIT MODE keeps the stats: 0x088D4A38), and a World Tour character with
 * nothing. Both get a pixel icon of their own in its place: an outline globe for WORLD TOUR and a
 * notepad with a pen for EDIT MODE (assets/extensions/saves/tag_world_tour.png and tag_edit_mode.png,
 * beside assets/<region>, drawn a texel a pixel). The star's three objects are the game's:
 *
 *   0x08847E80  ENTRY's list of the seven (rows at 0x09524AF0, by +78), 0x2D right and 15 down of its owner
 *   0x08846CFC  the save screens' slot rows (0x09524AF0 by +78), 246 right and 21 up of its owner
 *   0x08847F90  the list of the seven (rows at 0x09524AF0, by +78), 246 right and 65 up of its owner
 *   0x08847F2C  the six ENTRY slots (0x09519588), at the table 0x08A133F0 by slot, 4 right and 4 up
 *   0x08848050  the ENTRY slots at the fighters' points (0x08A13408), 4 right and 4 up
 *
 * Each still runs, then the object is kept hidden and, for a slot in use, its place noted; the icons
 * are drawn there at the end of the text pass (selectscreen.c), through the game's 2D library like the
 * other words and pictures of ours, on a page of our own only while drawing. Without the pictures the
 * stars stay as the game has them. */
#include "rt.h"
#include "png_decode.h"
#include <string.h>
#include <stdio.h>

void f_089E0CF4(Cpu *c);                    /* 2D: texture list */
void f_089E1618(Cpu *c);                    /* 2D: draw (prim, count, flags; f12 layer) */
extern char rt_assets_root[1024];

#define REC_SIZE      0x354u
#define REC_EDITED    58                    /* s8: made or changed in EDIT MODE */
#define LIST_ROWS     0x09524AF0u
#define ENTRY_SLOTS   0x09519588u
#define PAGES         0x08B0C334u
#define TEXT_TEXTURES 0x08A05080u
#define OUR_PAGE      0x3B                  /* (saves.c's too: each only while drawing) */
#define LAYER         22
#define TEX_W         32
#define TEX_H         16
#define TAG_U         16                    /* the second icon's column in the texture */
#define TAGS_MAX      24
#define MODE_EDIT     14                    /* the game's mode (0x08E75910 +114); 3 World Tour */

enum { TAG_WORLD_TOUR, TAG_EDIT_MODE };
static const char *const files[2] = { "extensions/saves/tag_world_tour.png", "extensions/saves/tag_edit_mode.png" };
static int tag_w[2], tag_h[2];
static int loaded = -1;                     /* -1 not tried, 0 no pictures, 1 ready */
static uint32_t tex, desc, list, prim;

static struct { int16_t x, y; uint8_t kind; } tags[TAGS_MAX];
static int ntags;

static int load(void) {
    if (loaded >= 0) return loaded;
    loaded = 0;
    if (!rt_assets_root[0]) return 0;
    char base[1024], path[1200], err[128];
    snprintf(base, sizeof base, "%s", rt_assets_root);
    char *slash = strrchr(base, '/'), *back = strrchr(base, '\\');
    if (back > slash) slash = back;
    if (!slash) return 0;
    *slash = 0;                                                       /* assets/ */
    uint32_t m = rt_alloc_ext(TEX_W * TEX_H * 2 + 0x100, 256, "character tags");
    if (!m) return 0;
    memset(HOST(m), 0, TEX_W * TEX_H * 2);
    for (int k = 0; k < 2; k++) {
        snprintf(path, sizeof path, "%s/%s", base, files[k]);
        PngImage img;
        if (png_decode_file(path, &img, err, sizeof err) != 0) { rt_log("chartags: no %s (%s): the game's stars", path, err); return 0; }
        tag_w[k] = img.w < TAG_U ? img.w : TAG_U; tag_h[k] = img.h < TEX_H ? img.h : TEX_H;
        for (int y = 0; y < tag_h[k]; y++) for (int x = 0; x < tag_w[k]; x++) {
            const uint8_t *p = img.rgba + (size_t)(y * img.w + x) * 4;
            uint16_t px = p[3] < 128 ? 0 : (uint16_t)(0x8000 | (p[0] >> 3) | (p[1] >> 3) << 5 | (p[2] >> 3) << 10);
            WH(m + (uint32_t)((y * TEX_W + k * TAG_U + x) * 2), px);
        }
        png_free(&img);
    }
    tex = m; desc = m + TEX_W * TEX_H * 2; list = desc + 0x48; prim = list + 0x18;
    memcpy(HOST(desc), HOST(RW(PAGES + 0x14)), 0x44);   /* like page 0's (16-bit 5551) */
    WW(desc, OUR_PAGE); WW(desc + 4, 0); WW(desc + 0x18, 0x01000000); WW(desc + 0x24, TEX_W); WW(desc + 0x28, TEX_H);
    uint32_t d0 = RW(TEXT_TEXTURES);
    WW(list + 8, RW(d0)); WW(list + 12, RW(d0 + 4)); WW(list + 16, OUR_PAGE);
    WW(list, list + 8); WW(list + 4, 1);
    loaded = 1;
    return 1;
}

/* the star object o after its step: hidden, and the slot's icon noted at (x, y) when the slot is used */
static void tag(uint32_t o, uint32_t rec, int x, int y) {
    if (!load()) return;
    WB(o + 1, 0);
    if (!RB(rec) || ntags >= TAGS_MAX) return;
    tags[ntags].x = (int16_t)x; tags[ntags].y = (int16_t)y;
    tags[ntags].kind = (int8_t)RB(rec + REC_EDITED) ? TAG_EDIT_MODE : TAG_WORLD_TOUR;
    ntags++;
}

int saves_tag_list_row(Cpu *c, uint32_t o, int after) {           /* 0x08847F90 */
    (void)c;
    if (!after) return 0;
    uint32_t own = RW(o + 88);
    tag(o, LIST_ROWS + (uint32_t)((int8_t)RB(o + 78)) * REC_SIZE, (int16_t)RH(own + 18) + 0xF6, (int16_t)RH(own + 22) + 0x41);
    return 0;
}
int saves_tag_owner_mark(Cpu *c, uint32_t o, int after) {         /* 0x08847E80: ENTRY's list */
    (void)c;
    if (!after || (int16_t)RH(0x08E75916u) != 2 || !RH(0x08E75914u) || RB(0x09525881u)) return 0;
    uint32_t own = RW(o + 88);
    tag(o, LIST_ROWS + (uint32_t)((int8_t)RB(o + 78)) * REC_SIZE, (int16_t)RH(own + 18) + 0x2D, (int16_t)RH(own + 22) - 15);
    return 0;
}
#define TOP_ROW_DX  (-12)                   /* the top row's portrait corner from the first slot row's owner */
#define TOP_ROW_DY  59
int saves_tag_save_row(Cpu *c, uint32_t o, int after) {           /* 0x08846CFC: the save screens' slots */
    (void)c;
    if (!after) return 0;
    uint32_t own = RW(o + 88);
    int k = (int8_t)RB(o + 78);
    tag(o, LIST_ROWS + (uint32_t)k * REC_SIZE, (int16_t)RH(own + 18) + 0xF6, (int16_t)RH(own + 22) + 0x15);
    /* the character being saved, in the row above the slots, by what is saving it: EDIT MODE's SAVE or
       World Tour's (Dan, 2026-12-03), at its portrait's top left */
    if (k == 0 && loaded == 1 && ntags < TAGS_MAX) {
        tags[ntags].x = (int16_t)((int16_t)RH(own + 18) + TOP_ROW_DX); tags[ntags].y = (int16_t)((int16_t)RH(own + 22) + TOP_ROW_DY);
        tags[ntags].kind = (int8_t)RB(0x08E75910u + 114) == MODE_EDIT ? TAG_EDIT_MODE : TAG_WORLD_TOUR;
        ntags++;
    }
    return 0;
}
int saves_tag_entry_slot(Cpu *c, uint32_t o, int after) {         /* 0x08847F2C */
    (void)c;
    if (!after) return 0;
    int k = (int8_t)RB(o + 78);
    uint32_t e = 0x08A133F0u + (uint32_t)k * 4;
    tag(o, ENTRY_SLOTS + (uint32_t)k * REC_SIZE, (int16_t)RH(e) + 4, (int16_t)RH(e + 2) - 4);
    return 0;
}
int saves_tag_fighter_point(Cpu *c, uint32_t o, int after) {      /* 0x08848050 */
    (void)c;
    if (!after) return 0;
    int k = (int8_t)RB(o + 78);
    uint32_t e = 0x08A13408u + (uint32_t)k * 4;
    tag(o, ENTRY_SLOTS + (uint32_t)k * REC_SIZE, (int16_t)RH(e) + 4, (int16_t)RH(e + 2) - 4);
    return 0;
}

static uint32_t fbits(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
static float ffrom(uint32_t u) { float f; memcpy(&f, &u, 4); return f; }

/* the star's picture is centred 1 right and 5 up of the object's place (on the text grid, y up from 240) */
#define STAR_DX 1
#define STAR_DY 0
static void quad(Cpu *c, int k, int x, int y) {
    float sx = ffrom(RW(0x08E759E8)), sy = ffrom(RW(0x08E759EC)), ox = ffrom(RW(0x08E75A04)), oy = ffrom(RW(0x08E75A0C));
    float w = (float)tag_w[k], h = (float)tag_h[k];
    float mx = (float)(x + STAR_DX), my = (float)(240 - y - STAR_DY), gx = mx - w / 2, gy = my - h / 2;
    uint32_t xy = prim + 0x10, col = xy + 0x10, uv = col + 0x10;
    int x0 = (int)(gx * sx + ox + 0.5f), y0 = (int)(gy * sy + oy + 0.5f);
    int x1 = (int)((gx + w) * sx + ox + 0.5f), y1 = (int)((gy + h) * sy + oy + 0.5f);
    int u0 = k * TAG_U, u1 = u0 + tag_w[k], v1 = tag_h[k];
    WH(xy + 0, x0); WH(xy + 2, y0); WH(xy + 4, x1); WH(xy + 6, y0); WH(xy + 8, x1); WH(xy + 0xA, y1); WH(xy + 0xC, x0); WH(xy + 0xE, y1);
    for (int i = 0; i < 4; i++) WW(col + 4u * (uint32_t)i, 0xFFFFFFFFu);
    WH(uv + 0, u0); WH(uv + 2, 0); WH(uv + 4, u1); WH(uv + 6, 0); WH(uv + 8, u1); WH(uv + 0xA, v1); WH(uv + 0xC, u0); WH(uv + 0xE, v1);
    WW(prim, xy); WW(prim + 4, col); WW(prim + 8, uv); WW(prim + 0xC, 4);
    c->r[4] = prim; c->r[5] = 4; c->r[6] = 0x80000060u; c->f[12] = fbits(LAYER);
    c->r[31] = 0x0880B0E8; f_089E1618(c);
}

/* selectscreen.c, at the end of the text pass: the icons noted since the last time */
/* The SAVE DATA screens' boxes (third-list pieces of kind 0x17: the help / message box type 7 and the
 * Yes / No box type 8, purple, and the Yes / No highlight bar): the game draws these boxes twice over, so
 * at its half alpha they come out solid purple; at 0x4B the two passes give ENTRY MODE's notes box's
 * one pass at half, see-through alike. The bar as long as the box less 4 each side, for longer words
 * in other languages (Dan, 2026-12-03). */
#define PIECES        0x092E2B88u           /* the third list: 32 of 0x94 bytes */
#define P_X           6
#define P_W           14
#define P_COLOUR      36                    /* red by corner; the box's purple has 0x80 in each */
#define P_ALPHA       136
#define SAVE_SCREEN   0x17
#define BOX_RED       0x80808080u
#define BAR_RED       0x76767676u
#define TWICE_HALF    0x4E                  /* 1 - (1 - a)^2 = 1/2 */
static void save_boxes(void) {
    uint32_t yes_no = 0, bar = 0;
    for (uint32_t i = 0; i < 32; i++) {
        uint32_t p = PIECES + 0x94u * i;
        if (!RB(p + 90) || RB(p + 91) != SAVE_SCREEN) continue;
        int type = RB(p + 92);
        if (RW(p + P_COLOUR) == BOX_RED && (type == 7 || type == 8)) {
            if (RB(p + P_ALPHA) == 0x80) WB(p + P_ALPHA, TWICE_HALF);
            if (type == 8) yes_no = p;
        }
        if (type == 8 && RW(p + P_COLOUR) == BAR_RED) bar = p;
    }
    if (yes_no && bar) {
        int bx = (int16_t)RH(yes_no + P_X), bw = (int16_t)RH(yes_no + P_W);
        WH(bar + P_X, (uint32_t)(uint16_t)(bx + 4)); WH(bar + P_W, (uint32_t)(bw - 8));
    }
}
void saves_tags_draw(Cpu *c) {
    save_boxes();
    int n = ntags;
    ntags = 0;
    if (!n || loaded != 1) return;
    uint32_t keep_r[32], keep_f12 = c->f[12];
    uint32_t e = PAGES + 0x18u * OUR_PAGE, keep_page[6];
    memcpy(keep_r, c->r, sizeof keep_r);
    for (int i = 0; i < 6; i++) keep_page[i] = RW(e + 4u * (uint32_t)i);
    WW(e, tex); WW(e + 4, tex); WW(e + 8, 0); WW(e + 0xC, 0); WW(e + 0x10, 0x80000000u); WW(e + 0x14, desc);
    c->r[4] = list; c->r[31] = 0x0880B0E8; f_089E0CF4(c);
    for (int i = 0; i < n; i++) quad(c, tags[i].kind, tags[i].x, tags[i].y);
    c->r[4] = TEXT_TEXTURES; c->r[31] = 0x0880B0E8; f_089E0CF4(c);
    for (int i = 0; i < 6; i++) WW(e + 4u * (uint32_t)i, keep_page[i]);
    memcpy(c->r, keep_r, sizeof keep_r); c->f[12] = keep_f12;
}
