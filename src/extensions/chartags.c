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
 * stars stay as the game has them.
 *
 * The same icon also goes under the Lv box of a character's own screens, where the game has no star:
 * the record screen (ENTRY MODE's VIEW, World Tour's SET UP) and EDIT MODE's screen, which gets the
 * record screen's Lv box too (below: "the character's own screens"). */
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
#define TEX_W         128
#define TEX_H         16
#define TAG_U         16                    /* the second icon's column in the texture */
#define LV_U          32                    /* the Lv box's "Lv" (sprite set 29's picture 29), filled on the EDIT MODE screen */
#define TAGS_MAX      24
#define MODE_EDIT     14                    /* the game's mode (0x08E75910 +114); 3 World Tour */

enum { TAG_WORLD_TOUR, TAG_EDIT_MODE, TAG_BOSS, TAG_SISM, TAG_SISM_D, N_TAGS };
static const char *const files[N_TAGS] = { "extensions/saves/tag_world_tour.png", "extensions/saves/tag_edit_mode.png",
                                           "extensions/saves/tag_boss.png", "extensions/saves/tag_sism.png",
                                           "extensions/saves/tag_sism_d.png" };
static const int tag_u[N_TAGS] = { 0, TAG_U, 48, 64, 80 };   /* (32 - 47 the Lv picture's) */
static int tag_w[N_TAGS], tag_h[N_TAGS];
#define BOSS_DX       12                    /* the winged skull, right of the other icon in the lists (Dan, 2026-12-08); on
                                                 the character's own screens it takes the icon's place and the icon moves left */
int wt_boss_record_kind(uint32_t rec);      /* wt_boss.c: 0 a character as the game makes them, else Final Bison / S-ISM */
int wt_boss_playing_kind(void);             /* wt_boss.c: the same for World Tour's character being played (0 elsewhere) */
static int loaded = -1;                     /* -1 not tried, 0 no pictures, 1 ready */
/* the second icon for a character's kind (wt_boss.c): the winged skull for Final Bison; the swipe's S
   for an S-ISM character, gold for S-ISM A, B and C, pink for S-ISM D, which like BOSS has rules of its
   own (Dan, 2026-12-08); -1 none */
static int kind_tag(int kind) {
    int t = kind == 1 ? TAG_BOSS : kind == 5 ? TAG_SISM_D : kind >= 2 && kind <= 4 ? TAG_SISM : -1;
    return t >= 0 && tag_w[t] ? t : -1;
}
static uint32_t tex, desc, list, prim;

static struct { int16_t x, y; uint8_t kind, under; } tags[TAGS_MAX];   /* (under: the character's own screens', drawn under a box over them) */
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
    for (int k = 0; k < N_TAGS; k++) {
        snprintf(path, sizeof path, "%s/%s", base, files[k]);
        PngImage img;
        if (png_decode_file(path, &img, err, sizeof err) != 0) {
            if (k >= TAG_BOSS) { rt_log("chartags: no %s (%s): no %s", path, err, k == TAG_BOSS ? "skull" : "S"); continue; }
            rt_log("chartags: no %s (%s): the game's stars", path, err); return 0;
        }
        tag_w[k] = img.w < TAG_U ? img.w : TAG_U; tag_h[k] = img.h < TEX_H ? img.h : TEX_H;
        for (int y = 0; y < tag_h[k]; y++) for (int x = 0; x < tag_w[k]; x++) {
            const uint8_t *p = img.rgba + (size_t)(y * img.w + x) * 4;
            uint16_t px = p[3] < 128 ? 0 : (uint16_t)(0x8000 | (p[0] >> 3) | (p[1] >> 3) << 5 | (p[2] >> 3) << 10);
            WH(m + (uint32_t)((y * TEX_W + tag_u[k] + x) * 2), px);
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
    tags[ntags].under = 0;
    ntags++;
    int second = kind_tag(wt_boss_record_kind(rec));
    if (second >= 0 && ntags < TAGS_MAX) {
        tags[ntags] = tags[ntags - 1];
        tags[ntags].x = (int16_t)(x + BOSS_DX); tags[ntags].kind = (uint8_t)second;
        ntags++;
    }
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
#define TOP_ROW_DX  (-7)                    /* the top row's portrait corner from the first slot row's owner, a few pixels
                                               in from the card's edge as the slot rows' icons (Dan, 2026-12-08; -12 before) */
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
        tags[ntags].under = 0;
        ntags++;
        int second = kind_tag(wt_boss_playing_kind());
        if (second >= 0 && ntags < TAGS_MAX) {
            tags[ntags] = tags[ntags - 1];
            tags[ntags].x = (int16_t)(tags[ntags].x + BOSS_DX); tags[ntags].kind = (uint8_t)second;
            ntags++;
        }
    }
    return 0;
}
/* The record list's lines (0x088CEEEC: ENTRY MODE's character data rows, every tab): the game writes each
   row's numbers as two-letter texts, a leading blank for one digit, into 0x08A3C748 (18 bytes a row: the
   slot +0, the level +3, the ISM-PLUS count +6) and queues them in font 2. Its LV and ISMPLUS labels
   end where a second digit starts, so "LV 14" came out "LI 4" and "ISMPLUS 12" ran together (Dan,
   2026-12-04). With Enhanced saves the two numbers are drawn a letter to the right, right-aligned clear
   of their labels as the slot list above has them, and the slot number gets its dot ("7" -> "7.",
   the digit where it was), as the list above and the rest of the game. PSP original: as the game. */
#define LINE_TEXTS   0x08A3C748u
#define LINE_SIZE    18
#define TEXT_QUEUE   0x092DF240u             /* 96 requests of 16 bytes: +0 used, +4 x, +8 the text */
#define TEXT_QUEUE_N 96
#define FONT2_CELL   12                      /* a letter of font 2, in the queue's x */
#define LV_GAP       4                       /* LV's V sits closer to its number than ISMPLUS's S */
int saves_record_line_numbers(Cpu *c, uint32_t o, int after) {
    (void)c;
    static uint8_t used_before[TEXT_QUEUE_N];
    if (!after) {
        for (uint32_t i = 0; i < TEXT_QUEUE_N; i++) used_before[i] = RB(TEXT_QUEUE + 16 * i);
        return 0;
    }
    uint32_t line = LINE_TEXTS + (uint32_t)((int8_t)RB(o + 78)) * LINE_SIZE;
    for (uint32_t i = 0; i < TEXT_QUEUE_N; i++) {
        uint32_t q = TEXT_QUEUE + 16 * i, text = RW(q + 8);
        if (!RB(q) || used_before[i]) continue;
        if (text == line + 3) WH(q + 4, (uint32_t)(uint16_t)((int16_t)RH(q + 4) + FONT2_CELL + LV_GAP));
        else if (text == line + 6) WH(q + 4, (uint32_t)(uint16_t)((int16_t)RH(q + 4) + FONT2_CELL));
        else if (text == line && RB(line) == ' ' && RB(line + 1) >= '0' && RB(line + 1) <= '9') {
            WB(line, RB(line + 1)); WB(line + 1, '.');
            WH(q + 4, (uint32_t)(uint16_t)((int16_t)RH(q + 4) + FONT2_CELL));
        }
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
static void quad(Cpu *c, int k, int x, int y, float layer) {
    float sx = ffrom(RW(0x08E759E8)), sy = ffrom(RW(0x08E759EC)), ox = ffrom(RW(0x08E75A04)), oy = ffrom(RW(0x08E75A0C));
    float w = (float)tag_w[k], h = (float)tag_h[k];
    float mx = (float)(x + STAR_DX), my = (float)(240 - y - STAR_DY), gx = mx - w / 2, gy = my - h / 2;
    uint32_t xy = prim + 0x10, col = xy + 0x10, uv = col + 0x10;
    int x0 = (int)(gx * sx + ox + 0.5f), y0 = (int)(gy * sy + oy + 0.5f);
    int x1 = (int)((gx + w) * sx + ox + 0.5f), y1 = (int)((gy + h) * sy + oy + 0.5f);
    int u0 = tag_u[k], u1 = u0 + tag_w[k], v1 = tag_h[k];
    WH(xy + 0, x0); WH(xy + 2, y0); WH(xy + 4, x1); WH(xy + 6, y0); WH(xy + 8, x1); WH(xy + 0xA, y1); WH(xy + 0xC, x0); WH(xy + 0xE, y1);
    for (int i = 0; i < 4; i++) WW(col + 4u * (uint32_t)i, 0xFFFFFFFFu);
    WH(uv + 0, u0); WH(uv + 2, 0); WH(uv + 4, u1); WH(uv + 6, 0); WH(uv + 8, u1); WH(uv + 0xA, v1); WH(uv + 0xC, u0); WH(uv + 0xE, v1);
    WW(prim, xy); WW(prim + 4, col); WW(prim + 8, uv); WW(prim + 0xC, 4);
    c->r[4] = prim; c->r[5] = 4; c->r[6] = 0x80000060u; c->f[12] = fbits(layer);
    c->r[31] = 0x0880B0E8; f_089E1618(c);
}

/* ---- the character's own screens (Dan, 2026-12-04) ----
 * ENTRY MODE's VIEW and World Tour's SET UP show one character's record (0x0951CE28 +16) on the record
 * screen, whose text step (record_info_draw, 0x08842108) writes its level in the Lv box and its EXP
 * under the portrait. The icon goes at the portrait panel's bottom right: right of the EXP, under the
 * Lv box's right end. EDIT MODE's screen (its text step stat_editor_draw, 0x08885328) has no Lv box:
 * the record screen's is drawn there, beside the portrait as on the record screen (4 left and 18 lower
 * on the screen, where EDIT MODE's portrait is), with its "Lv" (sprite set 29's picture 29, in the
 * record screen's yellow) and the level as record_info_draw writes it (0x08842014, then font 2 in colour
 * 0xB), and the icon under it in the same place. The level is that of the ENTRY slot's character being
 * edited (saves.c), or 1 for a new one, which is EDIT MODE's.
 *
 * Places are given on the 480 x 272 screen as these screens show them (the 2D library's 384 x 224 a
 * pixel across from 48 in, and 272 / 224 down): PX() / PY() turn them into the library's units, which
 * the game's text and the quads below take.
 *
 * Where a see-through box of the game's is over them (a plain piece of the third list, its alpha under
 * 0xFF: EDIT MODE's QUIT MODE? box, the black over a panel not chosen, on the 2D list's layer 16) they
 * are drawn on the layer below that box's, as the panel's own pictures are, so it covers them as it
 * covers the panel (Dan, 2026-12-04: the notepad stayed bright over the purple box); elsewhere on our
 * usual layer (the record screen's panel is drawn above 15). */
#define PIECES        0x092E2B88u           /* the third list: 32 of 0x94 bytes */
#define DEPTHS        0x08AE03B8u           /* u16[]: the 2D list's layer by a piece's depth (+55) */
/* our layer for a rectangle (x0, y0) - (x1, y1) of the library's units, y down */
static float layer_under(float x0, float y0, float x1, float y1) {
    int low = 0;
    for (uint32_t i = 0; i < 32; i++) {
        uint32_t p = PIECES + 0x94u * i;
        int a = RB(p + 136);
        if (!RB(p + 90) || !RB(p + 93) || RB(p + 88) != 0 || RB(p + 3) != 0 || a == 0 || a >= 0xFF) continue;
        int flip = RB(p + 89) != 0, x = (int16_t)RH(p + 6), y = (int16_t)RH(p + 10);
        if (!flip) y = 240 - y;
        int px0 = x + (int16_t)RH(p + 12), px1 = px0 + (int16_t)RH(p + 14);
        int py0 = flip ? y + (int16_t)RH(p + 24) : y - (int16_t)RH(p + 24), py1 = py0 + (int16_t)RH(p + 26);
        if (x1 <= px0 || x0 >= px1 || y1 <= py0 || y0 >= py1) continue;
        int d = (int16_t)RH(DEPTHS + 2u * RB(p + 55));
        if (d > 0 && (!low || d < low)) low = d;
    }
    return low ? (float)(low - 1) : (float)LAYER;
}
#define DATA_BLOCK    0x0951CE28u           /* the record screen's: +16 the record shown */
#define MODE_GAME     0x08E75910u           /* +114 the mode */
#define SCREEN_X0     48                    /* (the library's x 0 on the screen) */
#define PX(x)         ((x) - SCREEN_X0)
#define PY(y)         ((y) * 224 / 272.0f)
#define DATA_BOX_X    170                   /* the record screen's Lv box: its left and top edges on the screen */
#define DATA_BOX_Y    41
#define EDIT_BOX_X    (DATA_BOX_X - 4)      /* EDIT MODE's: beside its portrait */
#define EDIT_BOX_Y    (DATA_BOX_Y + 18)
#define BOX_W         53                    /* screen pixels, its edges in */
#define BOX_H         42
#define ICON_DX       45                    /* the icon's middle from the box's top left: under its right end */
#define DATA_ICON_DY  50                    /* (on the EXP's row) */
#define EDIT_ICON_DY  49                    /* (clear of the panel's foot) */
#define LABEL_DX      2                     /* "Lv" (16 x 16 of the library's units) from the box's top left */
#define LABEL_DY      3
#define LEVEL_DX      21                    /* the level's two places, as record_info_draw writes them (0x8F, 0x24) */
#define LEVEL_DY      3
#define LEVEL_FONT    2
#define LEVEL_COLOUR  0xB
#define LV_SET        29                    /* sprite set 29 (the record and EDIT MODE screens'): picture 29 "Lv" */
#define LV_PIC        29
#define MENU_SPRITES  0x08E75AD8u           /* picture lists by sprite set */
#define MENU_TILES    0x092D9D40u           /* tile sets by sprite set */
void f_088D2B64(Cpu *c);                    /* unpack a picture's tile (src, dst: rows 32 bytes apart) */
void f_08842014(Cpu *c);                    /* (buffer, value, width): the value in decimal, right-aligned */
void f_0880A6CC(Cpu *c);                    /* text(string, font, x, y, colour) */
int saves_edit_character(int *edit_made);   /* saves.c: the level of the character EDIT MODE edits */

/* an icon noted with its middle at (x, y) on the screen */
static void note_at(int x, int y, int kind) {
    if (ntags >= TAGS_MAX) return;
    tags[ntags].x = (int16_t)(PX(x) - STAR_DX);
    tags[ntags].y = (int16_t)(240 - (int)(PY(y) + 0.5f) + STAR_DY);   /* (quad's place: y up from 240) */
    tags[ntags].kind = (uint8_t)kind;
    tags[ntags].under = 1;
    ntags++;
}

int saves_tag_record_info(Cpu *c, uint32_t a0, int after) {      /* 0x08842108 */
    (void)c; (void)a0;
    uint32_t rec = RW(DATA_BLOCK + 16);
    if (!after || rec < 0x08800000u || rec >= 0x0A000000u || !load()) return 0;
    int second = kind_tag(wt_boss_record_kind(rec));
    note_at(DATA_BOX_X + ICON_DX - (second >= 0 ? BOSS_DX : 0), DATA_BOX_Y + DATA_ICON_DY, (int8_t)RB(rec + REC_EDITED) ? TAG_EDIT_MODE : TAG_WORLD_TOUR);
    if (second >= 0) note_at(DATA_BOX_X + ICON_DX, DATA_BOX_Y + DATA_ICON_DY, second);
    return 0;
}

/* the "Lv" picture, from the game's own tile, in the record screen's colours: 0 until set 29 has it */
static int lv_ready;
static int lv_fill(Cpu *c) {
    if (lv_ready) return 1;
    uint32_t pics = RW(MENU_SPRITES + 4u * LV_SET), tiles = RW(MENU_TILES + 4u * LV_SET);
    if (!pics || !tiles) return 0;
    uint32_t e = pics + 12u * LV_PIC, cell = pics + RW(e);
    if (RB(e + 4) != 1 || RB(e + 5) != 1 || RB(cell) == 0xFF) return 0;   /* (one 16 x 16 tile) */
    static uint32_t buf;
    if (!buf && !(buf = rt_alloc_ext(512, 64, "character tags Lv"))) return 0;
    uint32_t tile = RB(cell) << 8 | RB(cell + 1), fl = RB(cell + 2);
    uint32_t keep[32]; memcpy(keep, c->r, sizeof keep);
    c->r[4] = tiles + RW(tiles + tile * 4); c->r[5] = buf; c->r[31] = 0x0880B0E8; f_088D2B64(c);
    memcpy(c->r, keep, sizeof keep);
    for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) {
        uint8_t b = (uint8_t)RB(buf + (uint32_t)(y * 32 + x / 2));
        int i = (x & 1) ? b >> 4 : b & 15;
        int xx = (fl & 0x40) ? 15 - x : x, yy = (fl & 0x80) ? 15 - y : y;
        /* the record screen's yellow (index 12), its shade (13) and its dark edge (15), as it shows them */
        uint16_t px = i == 12 ? 0x8000 | 30 | 30 << 5 : i == 13 ? 0x8000 | 25 | 25 << 5 | 1 << 10 : i == 15 ? 0x8000 | 10 | 6 << 5 | 10 << 10 : 0;
        WH(tex + (uint32_t)((yy * TEX_W + LV_U + xx) * 2), px);
    }
    lv_ready = 1;
    return 1;
}

static int edit_box;                        /* EDIT MODE's Lv box this frame */
int saves_tag_edit_level(Cpu *c, uint32_t a0, int after) {       /* 0x08885328 */
    (void)a0;
    if (!after || (int8_t)RB(MODE_GAME + 114) != MODE_EDIT || !load() || !lv_fill(c)) return 0;
    int edit_made, level = saves_edit_character(&edit_made);
    static uint32_t text;
    if (!text && !(text = rt_alloc_ext(16, 16, "character tags level"))) return 0;
    uint32_t keep[32]; memcpy(keep, c->r, sizeof keep);
    c->r[4] = text; c->r[5] = (uint32_t)level; c->r[6] = 2; c->r[31] = 0x0880B0E8; f_08842014(c);
    WB(text + 2, 0);   /* (0x08842014 ends a number other than 0 with no 0 byte: record_info_draw's buffer has one
                          after it, ours had what was there before, drawn on after the level: 0.337.2) */
    c->r[4] = text; c->r[5] = LEVEL_FONT; c->r[6] = (uint32_t)PX(EDIT_BOX_X + LEVEL_DX);
    c->r[7] = (uint32_t)(int)(PY(EDIT_BOX_Y + LEVEL_DY) + 0.5f); c->r[8] = LEVEL_COLOUR;
    c->r[31] = 0x0880B0E8; f_0880A6CC(c);
    memcpy(c->r, keep, sizeof keep);
    edit_box = 1;
    /* (a Final Bison or S-ISM character: the MODE icon moves left and the winged skull takes its place, as
       on the record screen) */
    int second = kind_tag(wt_boss_playing_kind());   /* (an ENTRY slot's, or a new character's) */
    note_at(EDIT_BOX_X + ICON_DX - (second >= 0 ? BOSS_DX : 0), EDIT_BOX_Y + EDIT_ICON_DY, edit_made ? TAG_EDIT_MODE : TAG_WORLD_TOUR);
    if (second >= 0) note_at(EDIT_BOX_X + ICON_DX, EDIT_BOX_Y + EDIT_ICON_DY, second);
    return 0;
}

/* a plain quad in one colour (0xAARRGGBB, as the library takes it here), untextured: screen pixels (x, y), w x h of them, both
   corners placed by the library's scale and offset (the far one too, so the box's edges meet: 0.295.3) */
static void shaded(Cpu *c, int x, int y, int w, int h, uint32_t top, uint32_t bottom, float layer) {
    float sx = ffrom(RW(0x08E759E8)), sy = ffrom(RW(0x08E759EC)), ox = ffrom(RW(0x08E75A04)), oy = ffrom(RW(0x08E75A0C));
    int X0 = (int)(PX(x) * sx + ox + 0.5f), Y0 = (int)(PY(y) * sy + oy + 0.5f);
    int X1 = (int)(PX(x + w) * sx + ox + 0.5f), Y1 = (int)(PY(y + h) * sy + oy + 0.5f);
    if (X1 <= X0) X1 = X0 + 1;
    if (Y1 <= Y0) Y1 = Y0 + 1;
    uint32_t xy = prim + 0x10, col = xy + 0x10, uv = col + 0x10;
    WH(xy + 0, X0); WH(xy + 2, Y0); WH(xy + 4, X1); WH(xy + 6, Y0); WH(xy + 8, X1); WH(xy + 0xA, Y1); WH(xy + 0xC, X0); WH(xy + 0xE, Y1);
    for (int i = 0; i < 4; i++) { WW(col + 4u * (uint32_t)i, i < 2 ? top : bottom); WW(uv + 4u * (uint32_t)i, 0); }   /* (top left, top right, bottom right, bottom left) */
    WW(prim, xy); WW(prim + 4, col); WW(prim + 8, uv); WW(prim + 0xC, 4);
    c->r[4] = prim; c->r[5] = 4; c->r[6] = 0x00000060u; c->f[12] = fbits(layer);
    c->r[31] = 0x0880B0E8; f_089E1618(c);
}
static void solid(Cpu *c, int x, int y, int w, int h, uint32_t argb, float layer) { shaded(c, x, y, w, h, argb, argb, layer); }
/* the "Lv" texels with their top left at (x, y) on the screen, 16 x 16 of the library's units */
static void label(Cpu *c, int x, int y, float layer) {
    float sx = ffrom(RW(0x08E759E8)), sy = ffrom(RW(0x08E759EC)), ox = ffrom(RW(0x08E75A04)), oy = ffrom(RW(0x08E75A0C));
    uint32_t xy = prim + 0x10, col = xy + 0x10, uv = col + 0x10;
    float gx = (float)PX(x), gy = (float)(int)(PY(y) + 0.5f);
    int x0 = (int)(gx * sx + ox + 0.5f), y0 = (int)(gy * sy + oy + 0.5f), x1 = (int)((gx + 16) * sx + ox + 0.5f), y1 = (int)((gy + 16) * sy + oy + 0.5f);
    WH(xy + 0, x0); WH(xy + 2, y0); WH(xy + 4, x1); WH(xy + 6, y0); WH(xy + 8, x1); WH(xy + 0xA, y1); WH(xy + 0xC, x0); WH(xy + 0xE, y1);
    for (int i = 0; i < 4; i++) WW(col + 4u * (uint32_t)i, 0xFFFFFFFFu);
    WH(uv + 0, LV_U); WH(uv + 2, 0); WH(uv + 4, LV_U + 16); WH(uv + 6, 0); WH(uv + 8, LV_U + 16); WH(uv + 0xA, 16); WH(uv + 0xC, LV_U); WH(uv + 0xE, 16);
    WW(prim, xy); WW(prim + 4, col); WW(prim + 8, uv); WW(prim + 0xC, 4);
    c->r[4] = prim; c->r[5] = 4; c->r[6] = 0x80000060u; c->f[12] = fbits(layer);
    c->r[31] = 0x0880B0E8; f_089E1618(c);
}
/* the record screen's Lv box with its top left at (x, y) on the screen: sunk, two dark rows on top and a
   dark column at the left, a light column at the right and two light rows at the bottom, in the colours
   it shows them */
static void lv_box(Cpu *c, int x, int y) {
    float layer = layer_under((float)PX(x), PY(y), (float)PX(x + BOX_W), PY(y + BOX_H));
    solid(c, x, y, BOX_W - 1, 1, 0xFF394263u, layer);
    solid(c, x, y + 1, BOX_W - 1, 1, 0xFF424A6Bu, layer);
    solid(c, x, y + 2, 1, BOX_H - 4, 0xFF424263u, layer);
    solid(c, x + BOX_W - 1, y, 1, BOX_H - 2, 0xFFADBDCEu, layer);
    solid(c, x, y + BOX_H - 2, BOX_W, 1, 0xFF8494ADu, layer);
    solid(c, x, y + BOX_H - 1, BOX_W, 1, 0xFF8C9CB5u, layer);
    label(c, x + LABEL_DX, y + LABEL_DY, layer);
}

/* selectscreen.c, at the end of the text pass: the icons noted since the last time */
/* The SAVE DATA screens' boxes (third-list pieces of kind 0x17: the help / message box type 7 and the
 * Yes / No box type 8, purple, and the Yes / No highlight bar): the game draws these boxes twice over, so
 * at its half alpha they come out solid purple; at 0x4B the two passes give ENTRY MODE's notes box's
 * one pass at half, see-through alike. The bar as long as the box less 4 each side, for longer words
 * in other languages (Dan, 2026-12-03). */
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
/* Plain patches over a piece of a game picture, for wt_boss_view.c (World Tour's Final Bison under ISM
   PRESENTATION): a rectangle of screen pixels in one colour, on a given layer, drawn as the text pass starts;
   CHARTAGS_BACKGROUND for the screen's own background there (its gradient). */
#define CHARTAGS_BACKGROUND 0u
#define PATCHES_MAX 8
#define CLEAR_COLOURS 0x08E65C54u           /* the screen's background: top left, top right, bottom, bottom (draw2d.c) */
static struct { int16_t x, y, w, h; uint32_t colour; float layer; } patches[PATCHES_MAX];
/* the background's colour `y` screen rows down: its top colour to its bottom one over the game's 224 rows */
static uint32_t background_at(int y) {
    uint32_t top = RW(CLEAR_COLOURS), bottom = RW(CLEAR_COLOURS + 8), out = 0;
    float t = PY(y) / 224.0f;
    if (t < 0) t = 0;
    if (t > 1) t = 1;
    for (int sh = 0; sh < 32; sh += 8) {
        float a = (float)((top >> sh) & 0xFF), b = (float)((bottom >> sh) & 0xFF);
        out |= (uint32_t)(a + (b - a) * t + 0.5f) << sh;
    }
    return out;
}
static int npatches;
void chartags_patch(int x, int y, int w, int h, uint32_t argb, float layer) {
    if (!load() || npatches >= PATCHES_MAX) return;
    patches[npatches].x = (int16_t)x; patches[npatches].y = (int16_t)y; patches[npatches].w = (int16_t)w; patches[npatches].h = (int16_t)h;
    patches[npatches].colour = argb; patches[npatches].layer = layer;
    npatches++;
}
/* selectscreen.c, as the text pass starts: the patches, on a layer over the pictures' and under the text
   the caller moves in front of them */
void chartags_patches_draw(Cpu *c) {
    int np = npatches;
    npatches = 0;
    if (!np || loaded != 1) return;
    uint32_t keep_r[32], keep_f12 = c->f[12];
    memcpy(keep_r, c->r, sizeof keep_r);
    for (int i = 0; i < np; i++) {
        if (patches[i].colour == CHARTAGS_BACKGROUND)   /* the screen's background, shaded as it is */
            shaded(c, patches[i].x, patches[i].y, patches[i].w, patches[i].h, background_at(patches[i].y),
                   background_at(patches[i].y + patches[i].h), patches[i].layer);
        else solid(c, patches[i].x, patches[i].y, patches[i].w, patches[i].h, patches[i].colour, patches[i].layer);
    }
    memcpy(c->r, keep_r, sizeof keep_r); c->f[12] = keep_f12;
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
    if (edit_box && lv_ready) lv_box(c, EDIT_BOX_X, EDIT_BOX_Y);
    edit_box = 0;
    for (int i = 0; i < n; i++) {
        float mx = (float)(tags[i].x + STAR_DX), my = (float)(240 - tags[i].y - STAR_DY), hw = tag_w[tags[i].kind] / 2.0f, hh = tag_h[tags[i].kind] / 2.0f;
        quad(c, tags[i].kind, tags[i].x, tags[i].y, tags[i].under ? layer_under(mx - hw, my - hh, mx + hw, my + hh) : (float)LAYER);
    }
    c->r[4] = TEXT_TEXTURES; c->r[31] = 0x0880B0E8; f_089E0CF4(c);
    for (int i = 0; i < 6; i++) WW(e + 4u * (uint32_t)i, keep_page[i]);
    memcpy(c->r, keep_r, sizeof keep_r); c->f[12] = keep_f12;
}
