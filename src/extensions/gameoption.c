/* OPTION MODE > GAME OPTION on two pages, with a description under the rows (0.253.0), as EX. SETTING:
 *   page 1   DIFFICULTY, TIME, ROUNDS, DAMAGE, SPEED, S.C. GAUGE, DEFAULT, EXIT
 *   page 2   MODE SELECT, PLAYER SIDE, BGM VOLUME, S.E.VOLUME, DEFAULT, EXIT
 * The game's GAME OPTION (option_mode.c: frame 0x088B82E4, text 0x088B8894) keeps its twelve rows in the
 * option context's + 7, and so does this: + 7 is always the game's row, so the game's own handlers change
 * the values, its DEFAULT resets both pages and its EXIT and Circle close as before. What changes:
 *   - Up / down move over the page's rows only (the game's sound and repeat: 20 frames, then every 6).
 *   - L / R anywhere, and left / right on DEFAULT and EXIT, turn the page (EX. SETTING's keys:
 *     menulist.c, menu_page_step). DEFAULT and EXIT stay DEFAULT and EXIT; another row goes to the same
 *     place on the other page, or the last row with a value.
 *   - The page's rows are drawn on GAME OPTION's grid from its first row (menulist.c), so page 1's rows
 *     are where the game draws them: DIFFICULTY's and DAMAGE's stars and TIME's no-limit, the game's own
 *     pictures at fixed places, still sit on their rows. Page 2 hides them (exsetting_attack_picture).
 *   - The green bar (the game's, kind 4: exsetting_green_bar) goes on the row's place on its page.
 *   - Under the rows the row's description (two lines of at most 32, the small font: menu_description),
 *     the page number (x / 2) and EX. SETTING's side arrows (exsetting_other_arrows).
 * The descriptions are the project's text: tools/strings.py reads them from here ([game_option] in
 * tools/data/strings.txt), and a translation gives them in its language (docs/TRANSLATIONS.md).
 * With the extensions off (--no-extensions) GAME OPTION is the PSP's: one page of twelve rows. */
#include "rt.h"
#include "menulist.h"
#include <string.h>

void inner_f_088B82E4(Cpu *c);
void f_0887C4CC(Cpu *c);                    /* sound effect: a0 0, a1 id, a2 0xC0 */
void exsetting_other_arrows(Cpu *c, int y, int x, int up_y, int down_y);

#define GAME       0x08E75910u
#define OPT        0x08E75912u              /* option context: + 2 submenu state, + 5 the submenu shown, + 7 row */
#define SYS        0x08A058A0u
#define PADS       0x08E75BA0u              /* 44 bytes a pad: + 4 held (repeating), + 12 newly pressed */
#define TIMER      0x08B02E0Cu              /* + 0 frames since the screen opened (input from 5), + 1 SPEED, + 2 repeat count */
#define GO_ITEM    1                        /* + 5 while GAME OPTION is shown */
#define GO_TITLE   0x089FF944u              /* GAME OPTION */
#define GO_LABELS  0x089FF000u
#define GO_TIMES   0x08A379C0u              /* text by GAME + 47 (3, no limit, is a picture) */
#define GO_ROUNDS  0x08A379D0u              /* by GAME + 76 */
#define GO_SPEEDS  0x08A379DCu              /* by TIMER + 1 */
#define GO_GAUGES  0x08A37AE4u              /* by GAME + 119 */
#define GO_SELECTS 0x08A37AECu              /* by SYS + 516 */
#define GO_SIDES   0x08A37B34u              /* by SYS + 511 */
#define GO_VOLUMES 0x08A37AF4u              /* by GAME + 187 / + 188 */
#define B_UP       0x8u
#define B_DOWN     0x4u
#define SOUND_MOVE 0x38

/* the game's rows, in its order (+ 7) */
enum { G_DIFFICULTY, G_TIME, G_ROUNDS, G_DAMAGE, G_SPEED, G_GAUGE, G_SELECT, G_SIDE, G_MUSIC, G_EFFECTS, G_DEFAULT, G_EXIT, G_ROWS };
#define PAGES 2
static const int8_t page_rows[PAGES][8] = {
    { G_DIFFICULTY, G_TIME, G_ROUNDS, G_DAMAGE, G_SPEED, G_GAUGE, G_DEFAULT, G_EXIT },
    { G_SELECT, G_SIDE, G_MUSIC, G_EFFECTS, G_DEFAULT, G_EXIT } };
static const int page_n[PAGES] = { 8, 6 };

/* the rows' descriptions, two lines of at most 32 letters */
static const char *const what[G_ROWS][2] = {
    { "HOW WELL THE COMPUTER FIGHTS.", "1 STAR EASIEST, 8 THE HARDEST." },
    { "THE TIME LIMIT OF EACH ROUND:", "30, 60, 99 OR NO LIMIT." },
    { "HOW MANY ROUNDS A MATCH HAS:", "BEST OF 1, 3 OR 5." },
    { "HOW MUCH A HIT HURTS.", "1 STAR LEAST, 4 THE MOST." },
    { "THE GAME SPEED. FREE - CHOSEN", "AFTER SELECT. TURBO 1 - 7 FIXED." },
    { "THE SUPER COMBO GAUGE AT THE", "START OF A FIGHT: 0 OR MAX." },
    { "ON - CHOOSE NORMAL, CLASSIC,", "SAIKYO OR MAZI AFTER SELECT." },
    { "FIGHT FROM THE 1P OR 2P SIDE.", "" },    /* line 2 by the value: side_cheats */
    { "THE MUSIC VOLUME, 0 TO 15.", "" },
    { "THE SOUND EFFECTS VOLUME,", "0 TO 15." },
    { "EVERY GAME OPTION, ON BOTH", "PAGES, BACK TO ITS DEFAULT." },
    { "BACK TO OPTION MODE.", "" } };

/* PLAYER SIDE's second line, by its value (SYS + 511: 0 1P, 1 2P): which fighter EX. FIGHTERS' 1P / 2P /
   3P rows act on in the fights of two against one (cheats_unlocks.c, row_slot) */
static const char *const side_cheats[2] = { "CHEATS: YOU 1P, CPU 2P, PAIR 3P.", "CHEATS: YOU 2P, CPU 1P, PAIR 3P." };

static int page;                            /* the page shown, 0 or 1 */

static int pos_of(int pg, int r) {          /* the game's row r's place on page pg, or -1 */
    for (int i = 0; i < page_n[pg]; i++) if (page_rows[pg][i] == r) return i;
    return -1;
}
/* the page a row is on (DEFAULT and EXIT: the one shown) */
static int page_of(int r) { return r >= G_SELECT && r < G_DEFAULT ? 1 : r < G_SELECT ? 0 : page; }
static int shown(void) { return RB(OPT + 6) && RB(OPT + 5) == GO_ITEM; }
static uint32_t pressed(void) { return RW(PADS + 12) | RW(PADS + 56); }
static uint32_t held(void) { return RW(PADS + 4) | RW(PADS + 48); }
static void sound(Cpu *c, int id) {
    uint32_t keep[8], ra = c->r[31]; memcpy(keep, &c->r[4], sizeof keep);
    c->r[4] = 0; c->r[5] = (uint32_t)id; c->r[6] = 0xC0; f_0887C4CC(c);
    memcpy(&c->r[4], keep, sizeof keep); c->r[31] = ra;
}
static void turn_page(Cpu *c, int step) {
    int r = (int8_t)RB(OPT + 7), pos = pos_of(page, r), n = page_n[page];
    const int from_end = n - pos;           /* DEFAULT and EXIT stay DEFAULT and EXIT */
    page = (page + step + PAGES) % PAGES;
    int n2 = page_n[page];
    pos = from_end <= 2 ? n2 - from_end : pos < n2 - 2 ? pos : n2 - 3;
    WB(OPT + 7, (uint32_t)page_rows[page][pos]);
    sound(c, SOUND_MOVE);
}

/* GAME OPTION's frame (0x088B82E4: SYS, GAME): up / down over the page, and the page turned, here; all
   else the game's (its row's handler, Circle, closing) */
int gameoption_frame(Cpu *c, uint32_t a0, int after) {
    (void)a0;
    if (after) return 0;
    if ((int8_t)RB(OPT + 2) != 0) {         /* closing (or opening): back to page 1, the arrows away */
        page = 0;
        exsetting_other_arrows(c, -1, 0, -1, -1);
        return 0;
    }
    int r = (int8_t)RB(OPT + 7);
    if (r < 0 || r >= G_ROWS) return 0;
    page = page_of(r);
    if ((int8_t)RB(TIMER) + 1 < 5) return 0;   /* no input yet: the game counts */
    uint32_t p = pressed(), h = held();
    int pos = pos_of(page, r), n = page_n[page], step = 0;
    if (p & (B_UP | B_DOWN)) {              /* as the game's cursor (0x088B82E4): at once, then wait 20 */
        step = (p & B_UP) ? -1 : 1;
        WB(TIMER + 2, 0x14);
    } else if (h & (B_UP | B_DOWN)) {       /* held: every 6 after that */
        int left = (int8_t)RB(TIMER + 2) - 1;
        WB(TIMER + 2, (uint32_t)left);
        if (left < 0) { step = (h & B_UP) ? -1 : 1; WB(TIMER + 2, 6); }
    } else {
        int turn = menu_page_step(p, pos, n - 2);
        if (!turn) return 0;                /* the game's: a value, DEFAULT, EXIT, Circle */
        turn_page(c, turn);
    }
    if (step) {
        sound(c, SOUND_MOVE);
        WB(OPT + 7, (uint32_t)page_rows[page][(pos + step + n) % n]);
    }
    WB(TIMER, 5);
    menu_gtext(c, GO_TITLE, 2, 0x68, 5, MENU_CURSOR);   /* (the game draws its title first thing) */
    return 1;
}

/* GAME OPTION's text (0x088B8894, option_mode.c's go_text), through the menus' one layout (menulist.c):
   the page's rows and their values (as text: the stars and TIME's no-limit are the game's pictures),
   the cursor's row lit, its description, the page number and the side arrows */
int gameoption_text(Cpu *c, uint32_t a0, int after) {
    (void)a0;
    if (after) return 0;
    static const uint16_t labels[G_ROWS] = { 0x990, 0x99C, 0x9A4, 0x9AC, 0x9B4, 0x9BC, 0x9C8, 0x9D4, 0x9E0, 0x9EC, 0x8A4, 0x9F8 };
    MenuRow all[G_ROWS];
    memset(all, 0, sizeof all);
    for (int k = 0; k < G_ROWS; k++) all[k].glabel = GO_LABELS + labels[k];
    int8_t time = (int8_t)RB(GAME + 47);
    if (time != 3) all[G_TIME].gvalue = RW(GO_TIMES + 4u * (uint32_t)time);
    all[G_ROUNDS].gvalue = RW(GO_ROUNDS + 4u * (uint32_t)(int8_t)RB(GAME + 76));
    all[G_SPEED].gvalue = RW(GO_SPEEDS + 4u * (uint32_t)(int8_t)RB(TIMER + 1));
    all[G_GAUGE].gvalue = RW(GO_GAUGES + 4u * (uint32_t)(int8_t)RB(GAME + 119));
    all[G_SELECT].gvalue = RW(GO_SELECTS + 4u * (uint32_t)(int8_t)RB(SYS + 516));
    all[G_SIDE].gvalue = RW(GO_SIDES + 4u * RB(SYS + 511));
    all[G_MUSIC].gvalue = RW(GO_VOLUMES + 4u * (uint32_t)(int8_t)RB(GAME + 187));
    all[G_EFFECTS].gvalue = RW(GO_VOLUMES + 4u * (uint32_t)(int8_t)RB(GAME + 188));
    int r = (int8_t)RB(OPT + 7);
    if (r < 0 || r >= G_ROWS) r = 0;
    page = page_of(r);
    int n = page_n[page];
    MenuRow mr[8];
    for (int i = 0; i < n; i++) mr[i] = all[page_rows[page][i]];
    menu_rows(c, mr, n, pos_of(page, r), MENU_VALUE_X);
    const char *line2 = r == G_SIDE ? side_cheats[RB(SYS + 511) & 1] : what[r][1];
    menu_description(c, what[r][0], line2[0] ? line2 : NULL);
    menu_page(c, page, PAGES);
    if (shown()) exsetting_other_arrows(c, menu_row_y(0, n), 0, -1, -1);
    return 1;
}

/* exsetting.c: the green bar's y on its page (-1: the game's place), and whether page 2 hides page 1's
   pictures (the stars, TIME's no-limit) */
int gameoption_bar_y(void) {
    if (RB(OPT + 5) != GO_ITEM) return -1;
    int r = (int8_t)RB(OPT + 7);
    if (r < 0 || r >= G_ROWS) return -1;
    int pg = page_of(r);
    return menu_bar_y(pos_of(pg, r), page_n[pg]);
}
int gameoption_hides_pictures(void) { return RB(OPT + 5) == GO_ITEM && page == 1; }
