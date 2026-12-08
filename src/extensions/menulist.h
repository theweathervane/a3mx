/* The menus' one layout (menulist.c, 0.185.0): every OPTION MODE list (GAME OPTION, SCREEN SETTING, SAVE
 * LOAD, EX. SETTING, PLAYER CONFIG and its CONTROLS pages) and the pause's BUTTON CONFIG are laid out on
 * GAME OPTION's grid, so their banners, rows and values start at the same places on every screen:
 *   - the banner: font 2, centred, at the top (y 5), as the game's;
 *   - the rows: font 1, labels from x 0x30, the first at y 0x20, GAME OPTION's spacing (15, one 16);
 *     a list longer than GAME OPTION's twelve rows from 8 higher, 13 apart, so fourteen still fit;
 *   - the values: one column for the screen, GAME OPTION's x 0xA0, or 16 past the longest label when a
 *     label would run into it (EX. SETTING's longer names);
 *   - a Cross symbol after the labels it opens, all at one x;
 *   - under the rows: a description in the small font (y 0xBC), the page number of a paginated list
 *     (x / N, font 2, bottom right) and EX. SETTING's side arrows (exsetting.c);
 *   - GAME OPTION's green bar on the cursor's row (exsetting.c owns the object: menu_bar).
 * The 4:3 text grid (384 x 224) is the same on NORMAL, WIDE and WIDE NATIVE, so is this. */
#pragma once
#include "rt.h"

#define MENU_X          0x30                /* labels */
#define MENU_VALUE_X    0xA0                /* values (GAME OPTION's) */
#define MENU_TITLE_Y    5
#define MENU_DESC_X     0x30
#define MENU_DESC_Y     0xBC                /* two lines, 10 apart, small font */
#define MENU_PAGE_X     (0x178 - 48)        /* "1/9": three letters of 16, ending at 0x178 (longer counts move left: menu_page) */
#define MENU_PAGE_Y     0xB6
#define MENU_LETTER     8                   /* font 1's letters */
#define MENU_ROW        0xA                 /* colours: a row, the cursor's row, a value */
#define MENU_CURSOR     0xB
#define MENU_VALUE      0xB
#define MENU_GREY       14                  /* greyed (exsetting.c's colours of font 1) */
#define MENU_GREY_ON    15
#define MENU_DESC       9

typedef struct {
    const char *label;                      /* or glabel: a string in guest memory (the game's) */
    uint32_t glabel;
    const char *value;                      /* NULL / 0: none (or drawn by the screen itself: a picture) */
    uint32_t gvalue;
    int cross;                              /* the Cross symbol after the label: Cross opens it */
    int greyed;                             /* can't be used now: label and value in grey */
} MenuRow;

int menu_row_y(int r, int rows);            /* the text y of row r of a list of `rows` */
int menu_bar_y(int r, int rows);            /* the green bar's y (object units) for that row */
int menu_value_x(const MenuRow *rows, int n);   /* the screen's value column */
int menu_cross_x(const MenuRow *rows, int n);   /* the Cross symbols' x */
uint32_t menu_str(const char *s);           /* s in guest memory until the text pass has drawn it */
void menu_text(Cpu *c, const char *s, int font, int x, int y, int colour);
void menu_gtext(Cpu *c, uint32_t s, int font, int x, int y, int colour);
void menu_title(Cpu *c, const char *title);
void menu_gtitle(Cpu *c, uint32_t title);
void menu_symbol(Cpu *c, int id, int x, int y);   /* a button symbol (font 5): 0 Circle, 1 Triangle, 2 Square, 3 Cross, 8 L, 9 R */
/* a static list: every row, the cursor's lit, values in the column (value_x < 0: menu_value_x) */
void menu_rows(Cpu *c, const MenuRow *rows, int n, int cursor, int value_x);
void menu_description(Cpu *c, const char *line1, const char *line2);
void menu_page(Cpu *c, int page, int pages);   /* a paginated list's "page / pages" (page from 0) */
/* a paginated list's keys: L / R anywhere, left / right on the rows that have no value (DEFAULT, EXIT:
   from `first_plain`), turn the page. Returns -1, 0 or 1 */
int menu_page_step(uint32_t pressed, int row, int first_plain);
void menu_bar(Cpu *c, int r, int rows);
/* EX. SETTING's side arrows (also on the MODE MENU's two pages: exmodemenu.c): a white edge round a purple fill,
 * lighter towards the point; side 0 points left, 1 right. A texel, 0 where there is none. */
#define MENU_ARROW_W 7
#define MENU_ARROW_H 13
uint16_t menu_arrow_texel(int side, int x, int y);     /* GAME OPTION's green bar on row r this frame (exsetting.c) */

/* Pop-up menus (the fight's pause menu, pausefilter.c; 0.186.0): rows centred in a see-through panel
 * with a bar on the lit row, both as wide as the longest row needs, at least the game's 160. The game's
 * pause rows are font 3, MENU_POPUP_LETTER a letter, centred on x MENU_POPUP_MID; its panel and bar
 * start at x 112, 160 wide. */
#define MENU_POPUP_MID     192
#define MENU_POPUP_LETTER  12
#define MENU_POPUP_MIN_W   160
#define MENU_POPUP_PAD     40               /* the panel's margin round the longest row: 8 a side, and a letter's
                                               room more each side for other languages (0.250.0; Dan, 2026-12-01) */
int menu_popup_width(const char *const *rows, int n);   /* the panel's and bar's width for these rows */
int menu_popup_left(int width);             /* their x, centred on MENU_POPUP_MID */
int menu_popup_text_x(const char *row);     /* a row's x, centred */
