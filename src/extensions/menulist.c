/* The menus' one layout: menulist.h says what it is. The helpers here draw through the game's own text
 * queue (0x0880A6CC: a0 string, a1 font, a2 x, a3 y, t0 colour) and button symbols (0x0880A7B0); the
 * strings must stay in guest memory until the text pass draws them, so host strings are copied into a
 * ring of our own (menu_str), never reused within a frame. */
#include "menulist.h"
#include <string.h>

void f_0880A6CC(Cpu *c);
void f_0880A7B0(Cpu *c);
void exsetting_list_bar(Cpu *c, int bar_y);  /* exsetting.c: GAME OPTION's bar object at that y this frame */

/* GAME OPTION's rows (0x088B8894) and its bar's places (0x08A37D28, one a row) */
static const uint8_t go_y[12] = { 0x20, 0x2F, 0x3E, 0x4D, 0x5C, 0x6B, 0x7A, 0x8A, 0x99, 0xA8, 0xB7, 0xC6 };
#define GO_BAR_Y   0x08A37D28u
/* a list longer than GAME OPTION's twelve: from 8 higher, 13 apart (fourteen rows end at 0xC1, above
   where GAME OPTION's last row is; 14 apart they ran off the bottom) */
#define LONG_TOP   (0x20 - 8)
#define LONG_STEP  13
int menu_row_y(int r, int rows) {
    if (rows > 12) return LONG_TOP + LONG_STEP * r;
    return r >= 0 && r < 12 ? go_y[r] : go_y[11] + 15 * (r - 11);
}
int menu_bar_y(int r, int rows) {
    if (rows <= 12 && r >= 0 && r < 12) return (int16_t)RH(GO_BAR_Y + 2u * (uint32_t)r);
    return 239 - menu_row_y(r, rows);       /* (as GAME OPTION's are: 239 - the row's y) */
}

/* a row's label as long as it is drawn: in the language chosen (translations.c swaps it as it is drawn),
   so the values' column and the cross follow a longer or shorter translation (0.250.0) */
static int label_len(const MenuRow *r) {
    const char *translations_text_of(const char *english);
    const char *s = r->label ? r->label : r->glabel ? (const char *)HOST(r->glabel) : "";
    return (int)strnlen(translations_text_of(s), 40);
}
int menu_value_x(const MenuRow *rows, int n) {
    int x = MENU_VALUE_X;
    for (int i = 0; i < n; i++) {
        if (!rows[i].value && !rows[i].gvalue) continue;
        int end = MENU_X + MENU_LETTER * label_len(&rows[i]) + 16;
        if (end > x) x = (end + 7) & ~7;
    }
    return x;
}
int menu_cross_x(const MenuRow *rows, int n) {
    int x = 0;
    for (int i = 0; i < n; i++) if (rows[i].cross) { int e = MENU_X + MENU_LETTER * label_len(&rows[i]) + 8; if (e > x) x = e; }
    return x;
}

/* the ring: 160 strings of up to 47 letters, each frame's texts well inside it */
#define RING_N   160
#define RING_SZ  48u
static uint32_t ring;
static int ring_at;
uint32_t menu_str(const char *s) {
    if (!ring && !(ring = rt_alloc(RING_N * RING_SZ, 1, 16, "menu text"))) return 0;
    uint32_t a = ring + RING_SZ * (uint32_t)ring_at;
    ring_at = (ring_at + 1) % RING_N;
    size_t n = strnlen(s, RING_SZ - 1);
    memcpy(HOST(a), s, n); ((char *)HOST(a))[n] = 0;
    return a;
}
void menu_gtext(Cpu *c, uint32_t s, int font, int x, int y, int colour) {
    if (!s) return;
    uint32_t keep[8], ra = c->r[31], v0 = c->r[2]; memcpy(keep, &c->r[4], sizeof keep);
    c->r[4] = s; c->r[5] = (uint32_t)font; c->r[6] = (uint32_t)x; c->r[7] = (uint32_t)y; c->r[8] = (uint32_t)colour;
    f_0880A6CC(c);
    memcpy(&c->r[4], keep, sizeof keep); c->r[31] = ra; c->r[2] = v0;
}
void menu_text(Cpu *c, const char *s, int font, int x, int y, int colour) { if (s && *s) menu_gtext(c, menu_str(s), font, x, y, colour); }
void menu_gtitle(Cpu *c, uint32_t t) { menu_gtext(c, t, 2, 0xC0 - 8 * (int)strnlen((const char *)HOST(t), 24), MENU_TITLE_Y, MENU_CURSOR); }
void menu_title(Cpu *c, const char *t) { menu_text(c, t, 2, 0xC0 - 8 * (int)strlen(t), MENU_TITLE_Y, MENU_CURSOR); }
void menu_symbol(Cpu *c, int id, int x, int y) {
    uint32_t keep[8], ra = c->r[31], v0 = c->r[2]; memcpy(keep, &c->r[4], sizeof keep);
    c->r[4] = (uint32_t)id; c->r[5] = (uint32_t)x; c->r[6] = (uint32_t)y; f_0880A7B0(c);
    memcpy(&c->r[4], keep, sizeof keep); c->r[31] = ra; c->r[2] = v0;
}

void menu_rows(Cpu *c, const MenuRow *rows, int n, int cursor, int value_x) {
    if (value_x < 0) value_x = menu_value_x(rows, n);
    int cross_x = menu_cross_x(rows, n);
    for (int i = 0; i < n; i++) {
        const MenuRow *r = &rows[i];
        int y = menu_row_y(i, n), on = i == cursor;
        int lc = r->greyed ? (on ? MENU_GREY_ON : MENU_GREY) : on ? MENU_CURSOR : MENU_ROW;
        int vc = r->greyed ? (on ? MENU_GREY_ON : MENU_GREY) : MENU_VALUE;   /* values: always yellow, as GAME OPTION's */
        if (r->label) menu_text(c, r->label, 1, MENU_X, y, lc); else menu_gtext(c, r->glabel, 1, MENU_X, y, lc);
        if (r->cross) menu_symbol(c, 3, cross_x, y);
        if (r->value) menu_text(c, r->value, 1, value_x, y, vc); else if (r->gvalue) menu_gtext(c, r->gvalue, 1, value_x, y, vc);
    }
}
void menu_description(Cpu *c, const char *a, const char *b) {
    if (a) menu_text(c, a, 0, MENU_DESC_X, MENU_DESC_Y, MENU_DESC);
    if (b) menu_text(c, b, 0, MENU_DESC_X, MENU_DESC_Y + 10, MENU_DESC);
}
void menu_page(Cpu *c, int page, int pages) {
    char t[16];
    int n = 0, a = page + 1, b = pages;     /* (one or two digits each) */
    if (a >= 10) t[n++] = (char)('0' + a / 10);
    t[n++] = (char)('0' + a % 10); t[n++] = '/';
    if (b >= 10) t[n++] = (char)('0' + b / 10);
    t[n++] = (char)('0' + b % 10); t[n] = 0;
    menu_text(c, t, 2, MENU_PAGE_X - 16 * (n - 3), MENU_PAGE_Y, MENU_DESC);   /* (right edge kept: "5/11" was cut off, 0.312.0) */
}
#define B_LEFT  0x2u
#define B_RIGHT 0x1u
#define B_L     0x40u
#define B_R     0x200u
int menu_page_step(uint32_t p, int row, int first_plain) {
    if (p & (B_L | B_R)) return (p & B_R) ? 1 : -1;
    if (row >= first_plain && (p & (B_LEFT | B_RIGHT))) return (p & B_RIGHT) ? 1 : -1;
    return 0;
}
void menu_bar(Cpu *c, int r, int rows) { exsetting_list_bar(c, menu_bar_y(r, rows)); }

/* as wide as the longest row needs in English or in the language chosen (translations.c), the margin
   round it, and never less than the game's 160 */
int menu_popup_width(const char *const *rows, int n) {
    const char *translations_text_of(const char *english);
    int w = MENU_POPUP_MIN_W;
    for (int i = 0; i < n; i++) if (rows[i]) {
        int len = (int)strlen(rows[i]), tr = (int)strlen(translations_text_of(rows[i]));
        int need = MENU_POPUP_LETTER * (tr > len ? tr : len) + MENU_POPUP_PAD;
        if (need > w) w = need;
    }
    return w;
}
int menu_popup_left(int width) { return MENU_POPUP_MID - width / 2; }
int menu_popup_text_x(const char *row) { return MENU_POPUP_MID - MENU_POPUP_LETTER * (int)strlen(row) / 2; }

uint16_t menu_arrow_texel(int side, int x, int y) {
    int d = y <= MENU_ARROW_H / 2 ? y : MENU_ARROW_H - 1 - y;       /* rows from the nearer end: 0 - 6 */
    int from_point = side ? MENU_ARROW_W - 1 - x : x;               /* 0 at the point */
    int inside = from_point >= MENU_ARROW_W - 1 - d;                /* the triangle: wider towards the middle */
    int edge = inside && (from_point == MENU_ARROW_W - 1 - d || from_point == MENU_ARROW_W - 1 || d == 0);
    int r = 0xFF, g = 0xFF, b = 0xFF;
    if (!inside) return 0;
    if (!edge) { int t = from_point * 255 / (MENU_ARROW_W - 1); r = 0x60 + t * 0x60 / 255; g = 0x90 - t * 0x70 / 255; b = 0xFF; }
    return (uint16_t)(0x8000u | (uint32_t)(r >> 3) | (uint32_t)(g >> 3) << 5 | (uint32_t)(b >> 3) << 10);
}
