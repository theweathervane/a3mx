/* The OPTION MODE tiles, lettered in one font.
 *
 * The font is the MODE MENU tiles' (pages 0x30, 0x31, 0x33 while the menus are up): letters with a flat
 * fill (green, or yellow on the second set of tiles), an edge colour on their rounded corners and a
 * purple outline, 13 pixels high, 3-pixel strokes. They are lifted at run time from those tiles (each
 * tile's text is known; a letter is a connected run of fill, with the edge pixels that touch it), and
 * for each character the shape seen most often is kept. The tiles have A-G, I, K-P, R-W, Y, 0, 1 and
 * the full stop; the rest (H, J, Q, X, Z, 2-9, / and -) are drawn here in the same style.
 *
 * A tile is a game tile's background with its letters wiped (the background is a diagonal gradient:
 * every pixel with red in it, the letters and their blends, is filled from the nearest clean pixels
 * along the gradient's diagonal) and the text drawn on it, centred, in yellow with the purple outline
 * (the colours of the MODE MENU's yellow tiles). No game picture is kept in the source: only our own
 * letters and the rules for lifting the rest.
 */
#include "rt.h"
#include <string.h>
#include <stdlib.h>

#define PAGES      0x08B0C334u
#define PAGE(n)    (PAGES + 0x18u * (uint32_t)(n))
#define TW 176                                      /* a MODE MENU tile: 176 x 31 at 32-pixel steps */
#define TH 31
#define CAP 13                                      /* letter height */
#define MAXW 16
static int r5(uint16_t p) { return p & 31; }
static int g5(uint16_t p) { return (p >> 5) & 31; }
static int b5(uint16_t p) { return (p >> 10) & 31; }
static uint16_t rgb(int r, int g, int b) { return (uint16_t)(0x8000 | (r >> 3) | (g >> 3) << 5 | (b >> 3) << 10); }

/* ---------------------------------------------------------------- the font */
typedef struct { int w, off; char rows[CAP + 2][MAXW + 1]; } Glyph;   /* '#' fill, 'e' edge; off: rows below the cap line */
static Glyph font[128];
static int have[128];

static const struct { char c; const char *rows[CAP]; } hand[] = {
    { 'H', { "###......###", "###......###", "###......###", "###......###", "###......###", "############", "############", "###......###", "###......###", "###......###", "###......###", "###......###", "###......###" } },
    { 'J', { "........###", "........###", "........###", "........###", "........###", "........###", "........###", "........###", "###.....###", "###.....###", "####e.e####", "###########", ".e#######e." } },
    { 'Q', { "..e.####.e...", "..########...", "e###....###e.", ".##......##..", "###......###.", "###......###.", "###......###.", "###......###.", "###...##.###.", ".##...#####..", "e###...####e.", "..##########.", "..e.####.e###" } },
    { 'X', { "###.......###", "####.....####", ".####...####.", "..####.####..", "...#######...", "....#####....", ".....###.....", "....#####....", "...#######...", "..####.####..", ".####...####.", "####.....####", "###.......###" } },
    { 'Z', { "############", "############", "........####", ".......####.", "......####..", ".....####...", "....####....", "...####.....", "..####......", ".####.......", "####........", "############", "############" } },
    { '2', { ".e########e.", "############", "###......###", ".........###", "........####", ".....######.", "...######...", ".#####e.....", "####e.......", "###.........", "###.........", "############", "############" } },
    { '3', { ".e########e.", "############", "###......###", ".........###", ".........###", "....#######.", "....#######.", ".........###", ".........###", ".........###", "###......###", "############", ".e########e." } },
    { '4', { ".......####.", "......#####.", ".....######.", "....###.###.", "...###..###.", "..###...###.", ".###....###.", "###.....###.", "############", "############", "........###.", "........###.", "........###." } },
    { '5', { "############", "############", "###.........", "###.........", "###.........", "##########e.", "###########e", ".........###", ".........###", ".........###", "###......###", "############", ".e########e." } },
    { '6', { ".e########e.", "############", "###......###", "###.........", "###.........", "##########e.", "###########e", "###......###", "###......###", "###......###", "###......###", "############", ".e########e." } },
    { '7', { "############", "############", "###......###", "........####", ".......####.", "......####..", ".....####...", ".....###....", ".....###....", ".....###....", ".....###....", ".....###....", ".....###...." } },
    { '8', { ".e########e.", "############", "###......###", "###......###", "###......###", ".##########.", ".##########.", "###......###", "###......###", "###......###", "###......###", "############", ".e########e." } },
    { '9', { ".e########e.", "############", "###......###", "###......###", "###......###", "e###########", ".e##########", ".........###", ".........###", ".........###", "###......###", "############", ".e########e." } },
    { '/', { ".....###", ".....###", "....###.", "....###.", "...###..", "...###..", "...###..", "..###...", "..###...", ".###....", ".###....", "###.....", "###....." } },
    { '-', { "........", "........", "........", "........", "........", "########", "########", "........", "........", "........", "........", "........", "........" } },
    { '+', { "........", "........", "...##...", "...##...", "...##...", "########", "########", "...##...", "...##...", "...##...", "........", "........", "........" } },   /* (FREE BATTLE+) */
};

/* the MODE MENU tiles and their texts (page index, row) */
static const struct { int page, y0; const char *text; } source[] = {
    { 0x30, 0, "ARCADE MODE" }, { 0x30, 32, "VS MODE" }, { 0x30, 64, "TEAM BATTLE" }, { 0x30, 128, "OPTION MODE" },
    { 0x30, 160, "ENTRY MODE" }, { 0x30, 192, "NETWORK" }, { 0x30, 224, "SURVIVAL MODE" },
    { 0x31, 0, "DRAMATIC BATTLE" }, { 0x31, 32, "FINAL BATTLE" }, { 0x31, 64, "TRAINING MODE" }, { 0x31, 96, "SCORE RANKING" },
    { 0x31, 128, "WORLD TOUR" }, { 0x31, 160, "EDIT MODE" },
    { 0x33, 0, "ARCADE MODE" }, { 0x33, 32, "R.DRAMATIC BATTLE" }, { 0x33, 64, "SURVIVAL MODE" }, { 0x33, 96, "VS 100 KUMITE" },
    { 0x33, 160, "FREE BATTLE" },
};
/* a page's pixel, as the game loaded it: a tile we have re-lettered (tiles_retitle_frame) reads from
   the copy kept of it */
static uint16_t page_pixel(uint32_t pc, int page, int x, int y);
static int is_fill(uint16_t p) {
    if (!(p >> 15)) return 0;
    int r = r5(p), g = g5(p), b = b5(p);
    return (g >= 22 && r <= 16 && b <= 11) || (r >= 25 && g >= 25 && b <= 5);   /* green or yellow */
}
static int is_edge(uint16_t p) {
    return (p >> 15) && (p == rgb(64, 104, 136) || p == rgb(128, 160, 152) || p == rgb(96, 88, 120));
}
/* candidates seen per character: shape and count */
#define NCAND 24
static struct { Glyph g; int n; } cand[128][NCAND];
static int ncand[128];
static void seen_glyph(char ch, const Glyph *g) {
    for (int i = 0; i < ncand[(int)ch]; i++)
        if (!memcmp(&cand[(int)ch][i].g, g, sizeof *g)) { cand[(int)ch][i].n++; return; }
    if (ncand[(int)ch] < NCAND) { cand[(int)ch][ncand[(int)ch]].g = *g; cand[(int)ch][ncand[(int)ch]].n = 1; ncand[(int)ch]++; }
}
static int lift_tile(uint32_t pc, int page, int y0, const char *text) {
    static uint8_t cls[TH][TW], comp[TH][TW];
    for (int y = 0; y < TH; y++) for (int x = 0; x < TW; x++) {
        uint16_t p = page_pixel(pc, page, x, y0 + y);
        cls[y][x] = is_fill(p) ? 1 : is_edge(p) ? 3 : 0;
    }
    /* fill components, left to right */
    memset(comp, 0, sizeof comp);
    struct { int x0, x1, y0, y1, id; } let[24]; int nl = 0, id = 0;
    static int stk[TH * TW];
    for (int x = 0; x < TW; x++) for (int y = 0; y < TH; y++) {
        if (cls[y][x] != 1 || comp[y][x]) continue;
        id++; int sp = 0, n = 0, bx0 = x, bx1 = x, by0 = y, by1 = y;
        stk[sp++] = y * TW + x; comp[y][x] = (uint8_t)id;
        while (sp) {
            int v = stk[--sp], cy = v / TW, cx = v % TW; n++;
            if (cx < bx0) bx0 = cx;
            if (cx > bx1) bx1 = cx;
            if (cy < by0) by0 = cy;
            if (cy > by1) by1 = cy;
            for (int dy = -1; dy <= 1; dy++) for (int dx = -1; dx <= 1; dx++) {
                int ny = cy + dy, nx = cx + dx;
                if (ny >= 0 && ny < TH && nx >= 0 && nx < TW && cls[ny][nx] == 1 && !comp[ny][nx]) { comp[ny][nx] = (uint8_t)id; stk[sp++] = ny * TW + nx; }
            }
        }
        if (n < 3) continue;
        if (nl && bx0 <= let[nl - 1].x1 - 1) {                 /* (one letter in two pieces) */
            if (bx1 > let[nl - 1].x1) let[nl - 1].x1 = bx1;
            if (by0 < let[nl - 1].y0) let[nl - 1].y0 = by0;
            if (by1 > let[nl - 1].y1) let[nl - 1].y1 = by1;
            continue;
        }
        if (nl < 24) { let[nl].x0 = bx0; let[nl].x1 = bx1; let[nl].y0 = by0; let[nl].y1 = by1; let[nl].id = id; nl++; }
    }
    char chars[24]; int nc = 0;
    for (const char *t = text; *t; t++) if (*t != ' ' && nc < 24) chars[nc++] = *t;
    if (nl != nc) return 0;
    int cap = TH;                                              /* the cap line: the highest letter top */
    for (int i = 0; i < nl; i++) if (let[i].y0 < cap) cap = let[i].y0;
    for (int i = 0; i < nl; i++) {
        Glyph g; memset(&g, 0, sizeof g);
        int w = let[i].x1 - let[i].x0 + 1, h = let[i].y1 - let[i].y0 + 1;
        if (w > MAXW || h > CAP) continue;
        g.w = w; g.off = let[i].y0 - cap;
        for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) {
            int ty = let[i].y0 + y, tx = let[i].x0 + x;
            char c = '.';
            if (cls[ty][tx] == 1 && comp[ty][tx] && tx >= let[i].x0 && tx <= let[i].x1) c = '#';
            else if (cls[ty][tx] == 3) {
                for (int dy = -1; dy <= 1; dy++) for (int dx = -1; dx <= 1; dx++) {
                    int ny = ty + dy, nx = tx + dx;
                    if (ny >= 0 && ny < TH && nx >= 0 && nx < TW && cls[ny][nx] == 1) c = 'e';
                }
            }
            g.rows[y][x] = c;
        }
        for (int y = h; y < CAP + 2; y++) for (int x = 0; x < w; x++) g.rows[y][x] = '.';
        seen_glyph(chars[i], &g);
    }
    return 1;
}
static int font_ready;
static int build_font(void) {
    memset(ncand, 0, sizeof ncand); memset(have, 0, sizeof have);
    int tiles = 0;
    for (size_t i = 0; i < sizeof source / sizeof *source; i++) {
        uint32_t pc = RW(PAGE(source[i].page) + 4);
        if (!pc) continue;
        tiles += lift_tile(pc, source[i].page, source[i].y0, source[i].text);
    }
    for (int ch = 0; ch < 128; ch++) {
        int best = -1;
        for (int i = 0; i < ncand[ch]; i++) if (best < 0 || cand[ch][i].n > cand[ch][best].n) best = i;
        if (best >= 0) { font[ch] = cand[ch][best].g; have[ch] = 1; }
    }
    for (size_t i = 0; i < sizeof hand / sizeof *hand; i++) {
        Glyph g; memset(&g, 0, sizeof g);
        g.w = (int)strlen(hand[i].rows[0]); g.off = 0;
        for (int y = 0; y < CAP; y++) memcpy(g.rows[y], hand[i].rows[y], (size_t)g.w);
        font[(int)hand[i].c] = g; have[(int)hand[i].c] = 1;
    }
    static const char need[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789./-";
    int missing = 0;
    for (const char *p = need; *p; p++) if (!have[(int)*p]) missing++;
    rt_log("tiles: letters from %d MODE MENU tiles, %d of %d characters missing", tiles, missing, (int)sizeof need - 1);
    font_ready = missing == 0;
    return font_ready;
}

/* ---------------------------------------------------------------- a tile */
#define OW 192
#define OH 32
#define YELLOW  rgb(224, 240, 8)
#define EDGE    rgb(128, 160, 152)
#define OUTLINE rgb(72, 16, 152)
/* a game tile's background, its letters wiped along the gradient's diagonal; MIRROR flips the inside */
/* a MODE MENU tile's letter: its fill, edge or purple outline */
static int is_letter_colour(uint16_t p) {
    if (!(p >> 15)) return 0;
    int r = r5(p), g = g5(p), b = b5(p);
    return is_fill(p) || is_edge(p) || (r >= 7 && r <= 11 && g <= 4 && b >= 15);
}
static void background(uint16_t out[OH][OW], uint32_t pc, int page, int v0, int mirror) {
    static uint16_t t[OH][OW]; static uint8_t m[OH][OW], m2[OH][OW];
    for (int y = 0; y < OH; y++) for (int x = 0; x < OW; x++) t[y][x] = page_pixel(pc, page, x, v0 + y);
    memset(m, 0, sizeof m);
    for (int y = 2; y < OH - 2; y++) for (int x = 3; x < OW - 3; x++) m[y][x] = (t[y][x] >> 15) && r5(t[y][x]) >= 5;   /* red: letters */
    for (int y = 0; y < OH; y++) for (int x = 0; x < OW; x++) {
        int any = 0;
        for (int dy = -1; dy <= 1 && !any; dy++) for (int dx = -1; dx <= 1; dx++) {
            int yy = y + dy, xx = x + dx;
            if (yy >= 0 && yy < OH && xx >= 0 && xx < OW && m[yy][xx]) { any = 1; break; }
        }
        m2[y][x] = (uint8_t)any;
    }
    /* which diagonal the gradient runs along: the one with the smallest change between clean neighbours */
    int dir = 0; long long bests = -1;
    for (int d = -1; d <= 1; d++) {
        long s = 0, n = 0;
        for (int y = 3; y < OH - 4; y++) for (int x = 4; x < OW - 5; x++) {
            if (m2[y][x] || m2[y + 1][x + d]) continue;
            uint16_t a = t[y][x], b = t[y + 1][x + d];
            s += abs(r5(a) - r5(b)) + abs(g5(a) - g5(b)) + abs(b5(a) - b5(b)); n++;
        }
        long long sc = n ? (long long)s * 1000 / n : 1LL << 40;
        if (bests < 0 || sc < bests) { bests = sc; dir = d; }
    }
    for (int y = 0; y < OH; y++) for (int x = 0; x < OW; x++) {
        out[y][x] = t[y][x];
        if (!m2[y][x]) continue;
        int rs = 0, gs = 0, bs = 0, ws = 0;
        for (int sg = 1; sg >= -1; sg -= 2) for (int k = 1; k < OW; k++) {
            int yy = y + sg * k, xx = x + sg * k * dir;
            if (yy < 0 || yy >= OH || xx < 0 || xx >= OW) break;
            if (!m2[yy][xx] && yy >= 2 && yy < OH - 2 && xx >= 3 && xx < OW - 3) {
                int w = 1000 / k; uint16_t p = t[yy][xx];
                rs += r5(p) * w; gs += g5(p) * w; bs += b5(p) * w; ws += w; break;
            }
        }
        if (ws) out[y][x] = (uint16_t)(0x8000 | ((rs + ws / 2) / ws) | ((gs + ws / 2) / ws) << 5 | ((bs + ws / 2) / ws) << 10);
    }
    if (mirror) for (int y = 2; y < OH - 2; y++) for (int x = 3; x < OW / 2; x++) {
        uint16_t a = out[y][x]; out[y][x] = out[y][OW - 1 - x]; out[y][OW - 1 - x] = a;
    }
}
static int mode_menu_width;                         /* letter_in's room: 0 the whole OW, else a MODE MENU tile's */
/* the text, centred, in yellow with the purple outline */
static void letter_in(uint16_t out[OH][OW], const char *text, uint16_t fill, uint16_t edge, uint16_t outline);
static void letter(uint16_t out[OH][OW], const char *text) { letter_in(out, text, YELLOW, EDGE, OUTLINE); }
static void letter_in(uint16_t out[OH][OW], const char *text, uint16_t fill, uint16_t edge, uint16_t outline) {
    static uint8_t g[OH][OW];                                 /* 1 fill, 2 edge */
    memset(g, 0, sizeof g);
    /* the gap between letters and a space's width, closed up for a long text so it fits the tile with
       room for its outline (MODE MENU tiles are 176 wide: a translation can be longer than the English) */
    int gap = 2, space = 6, width = 0, room = mode_menu_width > 0 ? mode_menu_width : OW;
    for (;;) {
        width = 0;
        for (const char *p = text; *p; p++) width += *p == ' ' ? space : font[(int)(unsigned char)*p].w + gap;
        width -= gap;
        if (width <= room - 14 || (gap == 0 && space <= 3)) break;
        if (gap > 0) gap--; else space--;
    }
    int x = (room - width) / 2, y0 = (OH - CAP) / 2;
    for (const char *p = text; *p; p++) {
        if (*p == ' ') { x += space; continue; }
        const Glyph *f = &font[(int)(unsigned char)*p];
        for (int y = 0; y < CAP + 2; y++) for (int i = 0; i < f->w; i++) {
            int yy = y0 + f->off + y, xx = x + i;
            if (yy < 0 || yy >= OH || xx < 0 || xx >= OW) continue;
            if (f->rows[y][i] == '#') g[yy][xx] = 1; else if (f->rows[y][i] == 'e') g[yy][xx] = 2;
        }
        x += f->w + gap;
    }
    for (int y = 0; y < OH; y++) for (int xx = 0; xx < OW; xx++) {
        if (g[y][xx] == 1) { out[y][xx] = fill; continue; }
        if (g[y][xx] == 2) { out[y][xx] = edge; continue; }
        for (int dy = -1; dy <= 1; dy++) for (int dx = -1; dx <= 1; dx++) {
            int yy = y + dy, xs = xx + dx;
            if (yy >= 0 && yy < OH && xs >= 0 && xs < OW && g[yy][xs]) { out[y][xx] = outline; dy = 2; break; }
        }
    }
}
/* Draw tile TEXT on the background of the game's tile at (page entry PAGE_ENTRY, row V0), into the
 * 256-wide 16-bit texture TEX at row DST (32 high). Returns 0 if the font could not be made. */
int tiles_draw(uint32_t tex, int dst, int page_entry, int v0, int mirror, const char *text) {
    if (!font_ready && !build_font()) return 0;
    uint32_t pc = RW(PAGE(page_entry) + 4);
    if (!pc) return 0;
    static uint16_t out[OH][OW];
    background(out, pc, page_entry, v0, mirror);
    { const char *translations_text_of(const char *english); letter(out, translations_text_of(text)); }   /* in the language chosen */
    for (int y = 0; y < OH; y++) memcpy(HOST(tex + (uint32_t)((32 * dst + y) * 512)), out[y], OW * 2);
    return 1;
}
void tiles_forget(void) { font_ready = 0; }   /* the pages may have been loaded afresh */

/* ---------------------------------------------------------------- the menus' own tiles (0.260.0)
 * In a language that names them (ids mode_menu_tiles.<name>, tools/data/pictures.txt), the MODE MENU's
 * and NETWORK's menu tiles, and SURVIVAL's square ones, are lettered in it, in their pages: the tile's
 * inside a gradient of its own tones (0.264.0, gradient()) and the name drawn on, centred, in the tile's
 * own fill colour (green, or yellow) with the purple outline. SURVIVAL's squares (56 x 56) have their
 * name squeezed across to fit, on two lines where the name has a new line. The game's tile is kept, and
 * put back for ENGLISH (no ids: the pictures as they are). A page loaded afresh (the menu entered again)
 * is lettered again. Read by lift_tile and background through page_pixel, so the font is always lifted
 * from the game's letters. */
const char *translations_id(const char *id);       /* translations.c: an id's line in the language, or its English */
extern int rt_original_tiles;                       /* settings.c: EX. DISPLAY's ORIGINAL TILES */
int translations_generation(void);

#define RT_W 176                                    /* the largest tile kept */
#define RT_H 56
static const struct { int page, x0, y0, w, h; const char *name; int icons; } retitles[] = {
    { 0x30, 0, 0, TW, 32, "arcade" }, { 0x30, 0, 32, TW, 32, "vs" }, { 0x30, 0, 64, TW, 32, "team_battle" },
    { 0x30, 0, 96, TW, 32, "variable" }, { 0x30, 0, 128, TW, 32, "option" }, { 0x30, 0, 160, TW, 32, "entry" },
    { 0x30, 0, 192, TW, 32, "network" }, { 0x30, 0, 224, TW, 32, "survival" },
    { 0x31, 0, 0, TW, 32, "dramatic" }, { 0x31, 0, 32, TW, 32, "final_battle" }, { 0x31, 0, 64, TW, 32, "training" },
    { 0x31, 0, 96, TW, 32, "score_ranking" }, { 0x31, 0, 128, TW, 32, "world_tour" }, { 0x31, 0, 160, TW, 32, "edit" },
    { 0x33, 0, 0, TW, 32, "arcade" }, { 0x33, 0, 32, TW, 32, "r_dramatic" }, { 0x33, 0, 64, TW, 32, "survival" },
    { 0x33, 0, 96, TW, 32, "kumite" }, { 0x33, 0, 160, TW, 32, "free_battle" }, { 0x33, 0, 192, TW, 32, "kumite" },
    /* SURVIVAL's squares (page 0x32: two rows of four from y 130, every 56; the fourth of the second is
       R.DRAMATIC with its two fighters against one: the name in its top 28 rows and the game's own icons
       for it, two fighters and a cross, kept below on the gradient, Dan 2026-12-01) and its EXIT */
    { 0x32, 0, 130, 56, 56, "survival_arcade" }, { 0x32, 56, 130, 56, 56, "survival_original" },
    { 0x32, 112, 130, 56, 56, "survival_boss" }, { 0x32, 168, 130, 56, 56, "survival_dramatic" },
    { 0x32, 0, 186, 56, 56, "survival_variable" }, { 0x32, 112, 186, 56, 56, "survival_r_dramatic" },
    { 0x32, 168, 186, 56, 56, "survival_r_dramatic_ox", 28 }, { 0x32, 191, 95, 65, 17, "survival_exit" },
};
#define N_RETITLES (int)(sizeof retitles / sizeof *retitles)
static uint16_t game_tile[N_RETITLES][RT_H][RT_W], our_tile[N_RETITLES][RT_H][RT_W];
static uint32_t lettered_at[N_RETITLES];       /* the page's pixels it was lettered in (0: the game's there) */

static uint16_t page_pixel(uint32_t pc, int page, int x, int y) {
    for (int i = 0; i < N_RETITLES; i++)
        if (lettered_at[i] == pc && retitles[i].page == page && y >= retitles[i].y0 && y < retitles[i].y0 + retitles[i].h
            && x >= retitles[i].x0 && x < retitles[i].x0 + retitles[i].w)
            return game_tile[i][y - retitles[i].y0][x - retitles[i].x0];
    return (uint16_t)RH(pc + (uint32_t)((y * 256 + x) * 2));
}

static int same_as(uint32_t pc, int i, uint16_t t[RT_H][RT_W]) {     /* (a few pixels across the tile) */
    for (int y = 1; y < retitles[i].h; y += 6) for (int x = 3; x < retitles[i].w; x += 7)
        if ((uint16_t)RH(pc + (uint32_t)(((retitles[i].y0 + y) * 256 + retitles[i].x0 + x) * 2)) != t[y][x]) return 0;
    return 1;
}
/* into the page's pixels, and into the copy drawn from (the slot's +0, in video memory once it is in the
   pool, bit 0 of +8: textures.c) */
static void put(int i, uint32_t pc, uint16_t t[RT_H][RT_W]) {
    int page = retitles[i].page;
    uint32_t copy = RW(PAGE(page)), to[2] = { pc, (RW(PAGE(page) + 8) & 1) && copy != pc ? copy : 0 };
    for (int k = 0; k < 2; k++) if (to[k])
        for (int y = 0; y < retitles[i].h; y++)
            memcpy(HOST(to[k] + (uint32_t)(((retitles[i].y0 + y) * 256 + retitles[i].x0) * 2)), t[y], (size_t)retitles[i].w * 2);
}

/* the tile's fill: its most common letter colour */
static uint16_t tile_fill(uint16_t t[RT_H][RT_W], int w, int h) {
    static uint16_t seen[64]; static int count[64]; int n = 0, best = 0;
    for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) {
        uint16_t p = t[y][x];
        if (!is_fill(p)) continue;
        int k = 0; while (k < n && seen[k] != p) k++;
        if (k == n) { if (n == 64) continue; seen[n] = p; count[n++] = 0; }
        count[k]++;
    }
    for (int k = 1; k < n; k++) if (count[k] > count[best]) best = k;
    return n ? seen[best] : YELLOW;
}

/* ---- making a tile (0.272.0; Dan, 2026-12-02: "a helper for creating these: gradient from, to, text to
 * render, style square or rectangle") ----
 * tiles_make draws a menu tile into out (w x h, up to RT_W x RT_H): inside its one-pixel frame (the
 * frame's pixels, and the rounded corners', are left as out has them) a diagonal gradient from `from` at
 * the top left to `to` at the bottom right, and on it the text in the MODE MENU tiles' own letters, in
 * fill with their edge and purple outline:
 *   TILE_ROW     one line, centred, closed up to fit (the MODE MENU's 176 x 32 tiles), or squeezed across
 *                as a square's lines are when closing up isn't enough;
 *   TILE_SQUARE  up to three lines (split at a new line), each squeezed across to fit and, when they are
 *                taller than the tile allows, squeezed down too (SURVIVAL's 56 x 56 squares; a tile under
 *                24 high, EXIT's, gets letters 9 high).
 * icons (or NULL): pictures to put under the text, icons_h rows of RT_W with MARK where there is
 * nothing; the text and the icons are centred on the tile together, 3 rows apart.
 * A line that won't fit even closed up (a row) or squeezed to 5/13 (a square) is cut short and ends in
 * a full stop (Dan, 2026-12-01: "replace with . if truncating"); tools/data/limits.txt's [tile_row] and
 * [tile_square] give the letters a translation should keep to, so it never comes to that. */
#define MARK 0x0001                                  /* (not a colour the letters use: transparent) */
enum { TILE_ROW, TILE_SQUARE };

/* the width in pixels of text in the tiles' letters, gap between letters, space a space */
static int text_px(const char *text, int gap, int space) {
    int w = 0;
    for (const char *p = text; *p; p++) w += *p == ' ' ? space : font[(int)(unsigned char)*p].w + gap;
    return w > 0 ? w - gap : 0;
}
/* text into t (64 bytes), cut short with a full stop until it is at most most pixels wide */
static void fit_text(char t[64], const char *text, int most, int gap, int space) {
    snprintf(t, 64, "%s", text);
    int n = (int)strlen(t);
    if (text_px(t, gap, space) <= most) return;
    while (n > 1) {
        t[--n] = 0;
        if (n > 0 && t[n - 1] == ' ') continue;
        char s[64]; snprintf(s, sizeof s, "%s.", t);
        if (text_px(s, gap, space) <= most) { snprintf(t, 64, "%s", s); return; }
    }
}

static void tile_gradient(uint16_t out[RT_H][RT_W], int w, int h, uint16_t from, uint16_t to) {
    int span = (w - 2) + 4 * (h - 2);                        /* (top left 0, bottom right span) */
    for (int y = 1; y < h - 1; y++) for (int x = 1; x < w - 1; x++) {
        if ((y < 2 || y > h - 3) && (x < 2 || x > w - 3)) continue;   /* (the rounded corners) */
        int d = (x - 1) + 4 * (y - 1);
        int r = (r5(from) * (span - d) + r5(to) * d) / span, g = (g5(from) * (span - d) + g5(to) * d) / span,
            b = (b5(from) * (span - d) + b5(to) * d) / span;
        out[y][x] = (uint16_t)(0x8000 | r | g << 5 | b << 10);
    }
}

/* the lines' height on a square tile h high, and the lines (split at a new line) */
static int square_lines(const char *text, char line[3][40], int h, int *total, int *th) {
    int lines = 0;
    for (const char *p = text; *p && lines < 3; ) {
        int n = 0;
        while (*p && *p != '\n' && n < 39) line[lines][n++] = *p++;
        line[lines++][n] = 0;
        if (*p == '\n') p++;
    }
    *total = lines * (CAP + 2) + (lines - 1) * 2;            /* (a line with its outline, 2 between) */
    int room = h < 24 ? 11 : h - 4;
    *th = *total < room ? *total : room;
    return lines;
}

/* square_lines' lines from row top, each squeezed across to fit w less 6 (and down, th of total) */
static void letter_square(uint16_t out[RT_H][RT_W], int w, int h, int top, char line[3][40], int lines,
                          int total, int th, uint16_t fill) {
    static uint16_t buf[OH][OW];
    int lh = CAP + 2, gap = 2;
    for (int k = 0; k < lines; k++) {
        for (int y = 0; y < OH; y++) for (int x = 0; x < OW; x++) buf[y][x] = MARK;
        letter_in(buf, line[k], fill, EDGE, OUTLINE);
        int x0 = OW, x1 = -1;                                /* the letters' extent (their outline included) */
        for (int y = 0; y < OH; y++) for (int x = 0; x < OW; x++) if (buf[y][x] != MARK) { if (x < x0) x0 = x; if (x > x1) x1 = x; }
        if (x1 < 0) continue;
        int lw = x1 - x0 + 1, room = w - 6, dw = lw < room ? lw : room, dx = (w - dw) / 2;
        int y0 = (OH - CAP) / 2 - 1;                         /* the line's top in buf (with its outline) */
        int ly0 = top + k * (lh + gap) * th / total, ly1 = top + (k * (lh + gap) + lh) * th / total;
        for (int ty = ly0; ty < ly1; ty++) for (int x = 0; x < dw; x++) {
            int sy = y0 + (ty - ly0) * lh / (ly1 - ly0), sx = x0 + x * lw / dw, tx = dx + x;
            if (sy < 0 || sy >= OH || ty < 0 || ty >= h || tx < 0 || tx >= w) continue;
            if (buf[sy][sx] != MARK) out[ty][tx] = buf[sy][sx];
        }
    }
}

void tiles_make(uint16_t out[RT_H][RT_W], int w, int h, uint16_t from, uint16_t to, const char *text,
                uint16_t fill, int style, uint16_t icons[RT_H][RT_W], int icons_h) {
    tile_gradient(out, w, h, from, to);
    if (style == TILE_ROW && text_px(text, 0, 3) <= w - 14) {   /* (fits closed up; else squeezed, below) */
        static uint16_t row[OH][OW];
        for (int y = 0; y < OH; y++) for (int x = 0; x < OW; x++) row[y][x] = y < h && x < w ? out[y][x] : 0;
        mode_menu_width = w;
        letter_in(row, text, fill, EDGE, OUTLINE);
        mode_menu_width = 0;
        for (int y = 0; y < h && y < OH; y++) for (int x = 0; x < w; x++) out[y][x] = row[y][x];
        return;
    }
    char line[3][40]; int total, th;
    int lines = square_lines(text, line, icons ? h - icons_h - 3 : h, &total, &th);
    for (int k = 0; k < lines; k++) {                        /* (squeezed to 5/13 at most: a whole English word fits, R.DRAMATIC too) */
        char t[64]; fit_text(t, line[k], 13 * (w - 6) / 5, 2, 6);
        snprintf(line[k], 40, "%s", t);
    }
    int group = th + (icons ? 3 + icons_h : 0), top = (h - group) / 2;
    letter_square(out, w, h, top, line, lines, total, th, fill);
    if (icons)
        for (int y = 0; y < icons_h; y++) for (int x = 1; x < w - 1; x++)
            if (icons[y][x] != MARK && top + th + 3 + y < h - 1) out[top + th + 3 + y][x] = icons[y][x];
}

/* the light and mid tones of the game's tile t (its pixels that aren't letters, inside its frame, by
   brightness: the one 85% up and the middle one) */
static int lum(uint16_t p) { return r5(p) * 77 + g5(p) * 150 + b5(p) * 29; }
static uint16_t tone(uint16_t *px, int n, int at) {          /* the average of the pixels around px[at] */
    int r = 0, g = 0, b = 0, k = 0;
    for (int j = at - n / 20; j <= at + n / 20; j++) if (j >= 0 && j < n) { r += r5(px[j]); g += g5(px[j]); b += b5(px[j]); k++; }
    return k ? (uint16_t)(0x8000 | (r / k) | (g / k) << 5 | (b / k) << 10) : 0x8000;
}
static int by_lum(const void *a, const void *b) { return lum(*(const uint16_t *)a) - lum(*(const uint16_t *)b); }
static void tile_tones(uint16_t t[RT_H][RT_W], int w, int h, uint16_t *light, uint16_t *mid) {
    static uint16_t px[RT_H * RT_W]; int n = 0;
    for (int y = 1; y < h - 1; y++) for (int x = 1; x < w - 1; x++)
        if ((t[y][x] >> 15) && !is_letter_colour(t[y][x])) px[n++] = t[y][x];
    qsort(px, (size_t)n, sizeof *px, by_lum);
    *mid = tone(px, n, n / 2); *light = tone(px, n, n * 85 / 100);
}

/* The game's icons below row y0 of tile t into icons (from its row 0), MARK elsewhere: each is ringed by
   the tiles' purple outline, so what can't be reached from the area's edge without crossing that outline
   is an icon (the outline too); the art around them is not taken. Gives the rows they take. */
static int is_outline(uint16_t p) { return (p >> 15) && r5(p) >= 10 && r5(p) <= 15 && g5(p) <= 2 && b5(p) >= 24; }
static int icons_of(uint16_t t[RT_H][RT_W], int w, int h, int y0, uint16_t icons[RT_H][RT_W]) {
    static uint8_t seen[RT_H][RT_W]; static int stack[RT_H * RT_W];
    memset(seen, 0, sizeof seen);
    int sp = 0;
    for (int y = y0; y < h; y++) for (int x = 0; x < w; x++)
        if ((y == y0 || y == h - 1 || x == 0 || x == w - 1) && !is_outline(t[y][x])) { seen[y][x] = 1; stack[sp++] = y * RT_W + x; }
    while (sp) {
        int v = stack[--sp], y = v / RT_W, x = v % RT_W;
        static const int d[4][2] = { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } };
        for (int k = 0; k < 4; k++) {
            int ny = y + d[k][1], nx = x + d[k][0];
            if (ny < y0 || ny >= h || nx < 0 || nx >= w || seen[ny][nx] || is_outline(t[ny][nx])) continue;
            seen[ny][nx] = 1; stack[sp++] = ny * RT_W + nx;
        }
    }
    int first = -1, last = -1;
    for (int y = y0; y < h - 1; y++) for (int x = 1; x < w - 1; x++) if (!seen[y][x]) { if (first < 0) first = y; last = y; }
    for (int y = 0; y < RT_H; y++) for (int x = 0; x < RT_W; x++) icons[y][x] = MARK;
    if (first < 0) return 0;
    for (int y = first; y <= last; y++) for (int x = 1; x < w - 1; x++) if (!seen[y][x]) icons[y - first][x] = t[y][x];
    return last - first + 1;
}

/* SURVIVAL's squares stand level (Dan, 2026-12-02): the game draws the first and fourth of each row 4
   higher (top row) or lower (bottom row) than the middle two; while they are lettered, they are put in
   line with the middle ones (kind-14 pieces of the third list, types 1 - 8, +10 their y in half pixels:
   96 / 104 and 240 / 232). A chosen square is only made taller (+26: 112 to 120), its y kept, so the
   y alone says where a square stands (before 0.278.0 a chosen one was taken as 8 higher, and a middle
   square of the bottom row was lifted 8 when the cursor reached it and stayed there).
   Levelled around each square's step (translations_survival_square, before and after 0x088BE7DC: the
   step that sets a square up gives it its y), so a square
   is level the first frame it is drawn, and again once a frame (translations_menu.c). */
#define SURVIVAL_PAGE 0x32
static int survival_lettered(void) {
    return !rt_original_tiles && RW(PAGE(SURVIVAL_PAGE) + 4) && translations_id("mode_menu_tiles.survival_arcade");
}
static void survival_square_level(uint32_t p) {
    if (!RB(p + 90) || RB(p + 91) != 14 || RB(p + 92) < 1 || RB(p + 92) > 8) return;
    if ((int16_t)RH(p + 26) < 112 || (int16_t)RH(p + 26) > 120) return;   /* (a square: 112 high, 120 chosen; kind 14 is also the VS screen's) */
    int y = (int16_t)RH(p + 10);
    if (y == 96) WH(p + 10, 104);
    else if (y == 240) WH(p + 10, 232);
}
void tiles_survival_level(void) {
    if (!survival_lettered()) return;
    for (uint32_t i = 0; i < 32; i++) survival_square_level(0x092E2B88u + 0x94u * i);
}
/* around the third list's kind-14 step (0x088BE7DC, core/task/option_mode.c), a0 the piece */
int translations_survival_square(Cpu *c, uint32_t a0, int after) {
    (void)c;
    (void)after;
    if (a0 >= 0x092E2B88u && a0 < 0x092E2B88u + 0x94u * 32 && survival_lettered()) survival_square_level(a0);
    return 0;
}

/* each frame (translations_menu.c): the tiles in the language as chosen */
void tiles_retitle_frame(void) {
    static int checked_generation = -1;
    int gen = translations_generation();
    for (int i = 0; i < N_RETITLES; i++) {
        uint32_t pc = RW(PAGE(retitles[i].page) + 4);
        if (!pc) { lettered_at[i] = 0; continue; }
        char id[64]; snprintf(id, sizeof id, "mode_menu_tiles.%s", retitles[i].name);
        const char *name = rt_original_tiles ? NULL : translations_id(id);   /* (the language's, or the English: ours in every language) */
        int x0 = retitles[i].x0, y0 = retitles[i].y0, w = retitles[i].w, h = retitles[i].h;
        if (lettered_at[i] && (lettered_at[i] != pc || !same_as(pc, i, our_tile[i]))) lettered_at[i] = 0;   /* loaded afresh */
        if (!name) {
            if (lettered_at[i]) { put(i, pc, game_tile[i]); lettered_at[i] = 0; }
            continue;
        }
        if (lettered_at[i] && gen == checked_generation) continue;
        if (!font_ready && !build_font()) return;            /* (from the game's letters: none lettered yet, or kept) */
        if (!lettered_at[i])
            for (int y = 0; y < h; y++) for (int x = 0; x < w; x++)
                game_tile[i][y][x] = (uint16_t)RH(pc + (uint32_t)(((y0 + y) * 256 + x0 + x) * 2));
        lettered_at[i] = pc;                                 /* (background reads the game's tile from here on) */
        uint16_t light, mid;
        tile_tones(game_tile[i], w, h, &light, &mid);
        for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) our_tile[i][y][x] = game_tile[i][y][x];   /* (its frame) */
        static uint16_t icons[RT_H][RT_W];
        int ih = retitles[i].icons ? icons_of(game_tile[i], w, h, retitles[i].icons, icons) : 0;
        tiles_make(our_tile[i], w, h, light, mid, name, tile_fill(game_tile[i], w, h),
                   w == TW ? TILE_ROW : TILE_SQUARE, ih ? icons : NULL, ih);
        put(i, pc, our_tile[i]);
    }
    checked_generation = gen;
}

/* the tiles' letters lifted, for tiles_make from outside (exmodemenu.c): 0 while the MODE MENU's pages aren't loaded */
int tiles_font(void) { return font_ready || build_font(); }
