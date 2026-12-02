/* The network task's menu rows (0x088EC074 - 0x088EC724, one per row 1 - 11, called through a table):
 * each draws its row's text, lit if it is the chosen row, and the chosen row's cursor bar.
 *
 * WIDE NATIVE: the bar's x is -240 instead of -192, so it stays centred in the 16:9 picture, as Rickow's
 * 16:9 patch (sfa3-PSP-widescreen, MIT) had it (docs/WIDESCREEN.md).
 *
 * network_match reaches eight of them; the rows with ids 0, 9 and 10 belong to menus no scenario opens.
 */
#include "../decomp.h"

extern int rt_widescreen;   /* WIDE NATIVE (extensions/widescreen.c; extensions_off.c: 0) */
extern int rt_extensions;
int netplay_choice_colour(uint32_t text, int colour);   /* extensions/netplay.c: GUEST greyed (0.262.0) */
/* a choice's colour for 0x0880A6CC: the game's, or the extensions' (GUEST greyed while the network's
   other players are on this PC) */
static uint32_t choice_colour(uint32_t text, uint32_t colour) {
    return rt_extensions ? (uint32_t)netplay_choice_colour(text, (int)colour) : colour;
}

#include "../guest_mem.h"

void f_0880A6CC(Cpu *c);   /* draws a text: a0 the text, a1, a2 its size, a3 its row's number, t0 its look (0xA plain, 0xB lit) */
void f_088D6D74(Cpu *c);   /* the cursor bar: a0, a1 the row's number, a2 its width, a3, t0 x, t1 */

#define NET        0x09523980u    /* the network task's state: +46 the chosen row, +47 the menu */
#define ROW_NUMBERS 0x08A3EA34u   /* u8[11] per menu: each row's number, by row id */
#define ROW_TEXTS   0x08A3F75Cu   /* u32[11]: each row's text */
#define BAR_X       0xFF40u       /* -192 as the game passes it (ori: not sign-extended) */
#define BAR_X_WIDE  0xFF10u       /* -240 */

/* A row: its id picks its number in the menu's table and is what the chosen row (+46) is compared
   with; its text is the next in ROW_TEXTS (the ids go 1 - 4, 7, 8, 0, 5, 6, 9, 10 in address order). */
static void menu_row(Cpu *c, int id, int text_n) {
    int32_t menu = (int8_t)*B(NET + 47);
    uint8_t number = *B(ROW_NUMBERS + (uint32_t)(menu * 11) + (uint32_t)id);
    gaddr text = *W(ROW_TEXTS + (uint32_t)text_n * 4u);
    if ((int8_t)*B(NET + 46) != id) { CALL5(f_0880A6CC, text, 1, 0x20, number, 0xA); return; }
    CALL5(f_0880A6CC, text, 1, 0x20, number, 0xB);
    c->r[9] = 0xE;                                       /* the sixth argument */
    CALL5(f_088D6D74, 0x1E, number, 0x140, 0x12, rt_widescreen ? BAR_X_WIDE : BAR_X);
}

static void row(Cpu *c, int id, int text_n) { c->r[29] -= 0x30; menu_row(c, id, text_n); c->r[29] += 0x30; }

SFA_FUNC(088EC074, net_menu_row_0) { row(c, 1, 0); }
SFA_FUNC(088EC11C, net_menu_row_1) { row(c, 2, 1); }
SFA_FUNC(088EC1C8, net_menu_row_2) { row(c, 3, 2); }
SFA_FUNC(088EC274, net_menu_row_3) { row(c, 4, 3); }
SFA_FUNC(088EC320, net_menu_row_4) { row(c, 7, 4); }
SFA_FUNC(088EC3CC, net_menu_row_5) { row(c, 8, 5); }
SFA_FUNC(088EC478, net_menu_row_6) { row(c, 0, 6); }
SFA_FUNC(088EC520, net_menu_row_7) { row(c, 5, 7); }
SFA_FUNC(088EC5CC, net_menu_row_8) { row(c, 6, 8); }
SFA_FUNC(088EC678, net_menu_row_9) { row(c, 9, 9); }
SFA_FUNC(088EC724, net_menu_row_10) { row(c, 10, 10); }

/* ---- the link play's lobby set up ---------------------------------------------------------------- */

void f_08804A74(Cpu *c); void f_08814320(Cpu *c); void f_08814574(Cpu *c); void f_08813770(Cpu *c);
void f_08822BD8(Cpu *c); void f_0882E0D0(Cpu *c); void f_0880A39C(Cpu *c); void f_08821FEC(Cpu *c);
void f_0880B57C(Cpu *c); void f_088051A0(Cpu *c); void f_08805564(Cpu *c); void f_088054F0(Cpu *c);
void f_088DC080(Cpu *c); void f_088DEB10(Cpu *c); void f_088E0A58(Cpu *c); void f_088E3EB0(Cpu *c);
void f_088DBF14(Cpu *c); void f_088E3294(Cpu *c); void f_088DD81C(Cpu *c); void f_089F3470(Cpu *c);
void f_088DD8F4(Cpu *c); void f_088DC0E0(Cpu *c); void f_08814ED8(Cpu *c); void f_08814260(Cpu *c);
void f_08815348(Cpu *c); void f_088157A0(Cpu *c); void f_08823338(Cpu *c); void f_0880ABD4(Cpu *c);
void f_0887C6E4(Cpu *c);

#define LOBBY_SEEN     0x08A3E8F8u   /* u8: set once the lobby has been set up */
#define LOBBY_SCRIPT   0x08A3EABCu
#define LOBBY_RECORD_SIZE 0x10C

/* (record, game, d): the link play's lobby set up: everything from the screen before put away and a
   frame waited (the game's +64 and +114 kept across it); the first time the lobby's pieces made and
   its record cleared (its +50 the kept +64), later two routines bring them back; the lobby's screen
   loaded with a frame's wait, six pieces asked for, the record's script set the first time, and the
   music 0x101. */
SFA_FUNC(088D5704, lobby_setup) {
    gaddr record = ARG(0), game = ARG(1), d = ARG(2);
    uint32_t back = c->r[31];   /* it waits for frames: its own frame, and the caller's return address back */
    c->r[29] -= 0x30;
    int32_t kept_64 = S16(game + 64), kept_114 = S8(game + 114);
    ARG(0) = 0; f_08804A74(c);
    f_08814320(c); f_08814574(c); f_08813770(c); f_08822BD8(c); f_0882E0D0(c); f_0880A39C(c);
    f_08821FEC(c); f_0880B57C(c);
    ARG(0) = 0; f_088051A0(c);
    ARG(0) = 3; f_08805564(c);
    ARG(0) = 1; f_088054F0(c);
    *B(record + 267) = 0;
    *B(game + 146) = 1;
    *H(game + 64) = (uint16_t)kept_64; *B(game + 114) = (uint8_t)kept_114;
    *B(game + 145) = 0; *B(game + 138) = 0; *B(game + 89) = 0;
    *B(d + 23) = 0;
    int first = *B(LOBBY_SEEN) == 0;
    if (first) {
        f_088DC080(c); f_088DEB10(c); f_088E0A58(c); f_088E3EB0(c); f_088DBF14(c); f_088E3294(c); f_088DD81C(c);
        ARG(0) = record; ARG(1) = 0; ARG(2) = LOBBY_RECORD_SIZE; f_089F3470(c);
        *H(record + 50) = (uint16_t)kept_64;
    } else { f_088DD8F4(c); f_088DC0E0(c); }
    f_08814ED8(c); f_08814260(c); f_08815348(c);
    ARG(0) = 1; f_088054F0(c);
    f_088157A0(c);
    static const uint8_t pieces[6] = { 0x10, 0x11, 0x12, 0x13, 0x14, 0x19 };
    for (int i = 0; i < 6; i++) { ARG(0) = 6; ARG(1) = pieces[i]; f_08823338(c); }
    if (*B(LOBBY_SEEN) == 0) {
        *W(record + 20) = LOBBY_SCRIPT;
        *H(record + 24) = 0; *H(record + 2) = 0; *H(record) = 0; *B(record + 47) = 0;
    }
    f_0880ABD4(c);
    ARG(0) = 0x101; f_0887C6E4(c);
    *B(LOBBY_SEEN) = 1;
    c->r[29] += 0x30;
    c->r[31] = back;
}

/* ---- a network menu item placed by type ---- */

#define ITEM_WAYS      0x08A01630u   /* the way by type (below 0x27), as PSP code addresses */

/* (item): a network menu item's start: running, its menu NET +47 at +10; by its type's way left at 0,
   or at x 0xC0, 0x110 or type * 16 - 0x90 with y 0xF0 less the row's number. */
SFA_FUNC(088EBEF8, net_menu_item_place) {
    gaddr o = ARG(0);
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *B(o + 1) = 0;
    *W(o + 148) = 7; *H(o + 86) = 0x18; *W(o + 164) = 1;
    *B(o + 11) = 0; *B(o + 14) = 0; *H(o + 38) = 0; *B(o + 12) = 0;
    *H(o + 24) = 7; *B(o + 9) = 0; *H(o + 18) = 0; *H(o + 22) = 0;
    *B(o + 6) = 0xFF;
    int32_t menu = S8(NET + 47);
    uint32_t type = *B(o + 3);
    *B(o + 10) = (uint8_t)menu;
    if (type >= 0x27u) return;
    uint32_t way = *W(ITEM_WAYS + type * 4);
    int32_t x;
    switch (way) {
    case 0x088EBF84u: return;
    case 0x088EBF8Cu: x = 0xC0; break;
    case 0x088EBFC8u: x = 0x110; break;
    case 0x088EC004u: x = (int32_t)(type << 4) - 0x90; break;
    case 0x088EC040u: return;
    default: rt_bad_jump(c, way, 0x088EBF7Cu); return;
    }
    *H(o + 18) = (uint16_t)x;
    *H(o + 22) = (uint16_t)(0xF0 - *B(ROW_NUMBERS + (uint32_t)menu * 11 + 3));
}

/* ---- the network menu's status line ---- */

#define NET_STATUS     0x08B03F8Du   /* u8 */
#define STATUS_WAYS    0x08A016D0u   /* the way by status 0 - 7, as PSP code addresses */
#define STATUS_TEXTS   0x08A015DCu   /* statuses 0 - 7, 8 bytes apart */
#define STATUS_129     0x08A015CCu
#define STATUS_130     0x08A015D4u

void f_0880A6CC(Cpu *c);   /* (text, font, x, y, colour): a text */

/* (): the network menu's status line at x 0xC0 (y from the menu's row byte +4), by the status: 0 - 7
   their own texts, 129 and 130 theirs, others none. */
SFA_FUNC(088ECD14, net_status_text) {
    static const uint32_t WAYS[8] = { 0x088ECDE4u, 0x088ECE0Cu, 0x088ECE34u, 0x088ECE5Cu,
                                      0x088ECE84u, 0x088ECEACu, 0x088ECED4u, 0x088ECEFCu };
    int32_t menu = S8(NET + 47);
    uint32_t y = *B(ROW_NUMBERS + (uint32_t)menu * 11 + 4);
    uint32_t status = *B(NET_STATUS);
    uint32_t text = 0;
    if (status < 8) {
        uint32_t way = *W(STATUS_WAYS + status * 4);
        for (uint32_t i = 0; i < 8; i++) if (way == WAYS[i]) text = STATUS_TEXTS + i * 8;
        if (text == 0) { rt_bad_jump(c, way, 0x088ECD80u); return; }
    } else if (status == 129) text = STATUS_129;
    else if (status == 130) text = STATUS_130;
    if (text == 0) return;
    ARG(0) = text; ARG(1) = 1; ARG(2) = 0xC0; ARG(3) = y; c->r[8] = 0xB;
    f_0880A6CC(c);
}

/* ---- a network menu row's step: its panel growing when chosen ---- */

#define ROW_PANELS     0x08A3F650u   /* 12 bytes a row: x, y (s16), its size record */
#define PANEL_X        0x08A3F6DCu   /* u16 by row */
#define PANEL_Y        0x08A3F6FAu
#define PANEL_SIZES    0x08A3F5F0u   /* 16 bytes a row: width, height */
#define PANEL_WIDTH    0x08A3F6E6u   /* u16 by row */
#define PANEL_HEIGHT   0x08A3F6F0u
#define RW_KIND        92            /* u8: 0 - 3 a row, 5 the marker row */
#define RW_SHOWN       93
#define RW_MARKER      124
#define RW_DONE        129
#define RW_CHOSEN      130           /* u8: the chosen row it last showed */
#define RW_PANEL       132
#define RW_SHADE       136

void f_08822EAC(Cpu *c);   /* (kind, type): an object from the pool of 32 */
void f_088231C8(Cpu *c);   /* (object): freed (pool of 32) */
void f_088EB790(Cpu *c);   /* (n): whether the menu stays on the row */

/* (row): rows 0 - 3 set their panel afresh when the chosen row (NET +46) changes, shade 0x60, the chosen
   one 2 bigger each way and solid; row 5 makes its marker once, which follows the chosen row. Once the
   menu leaves the row, it is done, hidden, and row 5's marker freed. */
SFA_FUNC(088EBC84, net_menu_row_step) {
    gaddr o = ARG(0);
    uint32_t kind = *B(o + RW_KIND);
    if (kind <= 3) {
        int8_t chosen = S8(NET + 46);
        if ((uint32_t)*B(o + RW_CHOSEN) != (uint32_t)(int32_t)chosen) {
            *B(o + RW_CHOSEN) = (uint8_t)chosen;
            gaddr panel = ROW_PANELS + kind * 12, size = PANEL_SIZES + kind * 16;
            *W(o + RW_PANEL) = panel;
            *H(panel) = *H(PANEL_X + kind * 2);
            *H(panel + 2) = *H(PANEL_Y + kind * 2);
            *W(panel + 4) = size;
            *H(size) = *H(PANEL_WIDTH + kind * 2);
            *H(size + 2) = *H(PANEL_HEIGHT + kind * 2);
            *B(o + 137) = 1; *B(o + RW_SHADE) = 0x60; *B(o + 56) = 1;
            if ((int32_t)kind == S8(NET + 46)) {
                *H(panel) = (uint16_t)(S16(panel) - 2);
                *H(panel + 2) = (uint16_t)(S16(panel + 2) - 2);
                *H(size) = (uint16_t)(*H(size) + 4);
                *H(size + 2) = (uint16_t)(*H(size + 2) + 4);
                *B(o + RW_SHADE) = 0xFF; *B(o + 56) = 0;
            }
        }
        *B(o + RW_SHOWN) = 1;
    } else if (kind == 5) {
        if (*B(o + RW_CHOSEN) != 0) {
            *B(o + RW_CHOSEN) = 0;
            *W(o + RW_PANEL) = ROW_PANELS + 5 * 12;
            *H(o + 6) = 0x13; *H(o + 10) = 0x178;
            *B(o + 137) = 1; *B(o + RW_SHADE) = 0xC0;
            ARG(0) = 0x82; ARG(1) = 1; f_08822EAC(c);
            *W(o + RW_MARKER) = c->r[2];
        }
        *B(*W(o + RW_MARKER) + 10) = (uint8_t)S8(NET + 46);
        *B(o + RW_SHOWN) = 1;
    }
    ARG(0) = 2; f_088EB790(c);
    if (c->r[2] == 0) {
        *B(o + RW_DONE) = 1;
        *B(o + RW_SHOWN) = 0;
        if (*B(o + RW_KIND) == 5) { ARG(0) = *W(o + RW_MARKER); f_088231C8(c); }
    }
}

/* ---- a network menu item's step ---- */

#define GAME_NM        0x08E75910u
#define NET_PEER       0x09523C00u   /* the other side's settings */
#define STATUS         0x08B03F8Au   /* the menu's status bytes; the status line's own at +3 */
#define ITEM_OPTIONS   0x08A016F0u   /* the option by type, as PSP code addresses */
#define ITEM_ROUTINES  0x08A3F7A8u   /* by type */

void rt_call_indirect(Cpu *c, uint32_t addr);
void f_088215C4(Cpu *c);   /* (object): drawn */

/* (item): the status bytes from this side's settings, or with NET +263 the other side's; then, off the
   menu shown, the item steps away hidden (back on a later menu, on at menu 0); on it, unless its type
   names an option the row doesn't allow or is 20 / 25, its routine runs, and it is drawn while shown. */
SFA_FUNC(088ED1C8, net_menu_item_step) {
    static const uint32_t WAYS[13] = { 0x088ED4A8u, 0x088ED388u, 0x088ED3B8u, 0x088ED3E8u, 0x088ED418u, 0x088ED4D8u,
                                       0x088ED508u, 0x088ED448u, 0x088ED478u, 0x088ED538u, 0x088ED568u,
                                       0x088ED594u, 0x088ED59Cu };   /* options 0 - 10, any, none */
    gaddr o = ARG(0);
    if (S8(NET + 263) == 0) {
        *B(STATUS + 2) = (uint8_t)S8(GAME_NM + 46);
        *B(STATUS + 1) = (uint8_t)S8(GAME_NM + 77);
        *B(STATUS) = (uint8_t)S8(GAME_NM + 47);
        *B(STATUS + 4) = S8(NET_PEER) == 0;
        *B(STATUS + 5) = (uint8_t)S8(GAME_NM + 119);
        *B(STATUS + 6) = (uint8_t)S8(GAME_NM + 156);
        *B(STATUS + 7) = (uint8_t)S8(NET + 265);
        *B(STATUS + 8) = (uint8_t)S8(NET + 266);
        int32_t k = S8(GAME_NM + 118);
        *B(STATUS + 3) = k == 1 ? 0x81 : k == 2 ? 0x82 : (uint8_t)(S8(GAME_NM + 48) & 0xF);
    } else {
        *B(STATUS + 2) = (uint8_t)S8(NET_PEER + 4);
        *B(STATUS + 1) = (uint8_t)S8(NET_PEER + 3);
        *B(STATUS) = (uint8_t)S8(NET_PEER + 2);
        *B(STATUS + 4) = S8(NET_PEER) == 0;
        *B(STATUS + 5) = (uint8_t)S8(NET_PEER + 7);
        *B(STATUS + 6) = (uint8_t)S8(NET_PEER + 8);
        *B(STATUS + 7) = (uint8_t)S8(NET + 265);
        *B(STATUS + 8) = (uint8_t)S8(NET + 266);
        int32_t k = S8(NET_PEER + 6);
        *B(STATUS + 3) = k == 1 ? 0x81 : k == 2 ? 0x82 : (uint8_t)(S8(NET_PEER + 5) & 0xF);
    }
    int32_t sel = S8(NET + 47);
    if ((int32_t)*B(o + 10) != sel) {
        *B(o + 1) = 0;
        *B(o + 4) = (uint8_t)(*B(o + 4) + (sel != 0 ? -1 : 1));
    } else {
        uint32_t type = *B(o + 3);
        int run = type < 0x27u;
        if (run) {
            uint32_t way = *W(ITEM_OPTIONS + type * 4), option = 0;
            while (option < 13 && WAYS[option] != way) option++;
            if (option == 13) { rt_bad_jump(c, way, 0x088ED380u); return; }
            if (option == 12) run = 0;
            else if (option < 11 && *B(ROW_NUMBERS + (uint32_t)sel * 11 + option) == 0) run = 0;
        }
        if (type == 20 || type == 25) run = 0;
        if (run) {
            uint32_t back = c->r[31], s16 = c->r[16];
            c->r[29] -= 0x20;
            c->r[16] = o;   /* the routines read the item from s0 */
            ARG(0) = o; ARG(1) = type; ARG(2) = 1;
            rt_call_indirect(c, *W(ITEM_ROUTINES + type * 4));
            c->r[29] += 0x20;
            c->r[16] = s16; c->r[31] = back;
        } else *B(o + 1) = 0;
    }
    if (*B(o + 1) != 0) { ARG(0) = o; f_088215C4(c); }
}

/* ---- the network menu: whether it stays on a row, animations by level, option texts ---- */

void f_0882196C(Cpu *c);   /* object_set_animation */
void f_0880A6CC(Cpu *c);   /* game_text */

/* (row): 1 when the network menu is open (NET +47) on this row: NET +0's screens 3 - 5 are rows 3 - 5,
   the others below 6 row 2, the rest row 0. */
SFA_FUNC(088EB790, net_menu_on_row) {
    uint32_t row = ARG(0) & 0xFF;
    if (S8(NET + 47) == 0) { RETURN(0); return; }
    uint32_t screen = *H(NET), r;
    if (!(screen < 6)) r = 0;
    else if (screen == 3) r = 3;
    else if (screen == 4) r = 4;
    else if (screen == 5) r = 5;
    else r = 2;
    RETURN(row == r);
}

/* (object): its animation 0x08A3F748 (shown, +6 = 1) or 0x08A3F74C (+6 = 0) by whether the level byte
   0x08B03F8C is at least `from`, set only when it changes; +1 = 1. */
static void animation_by_level(Cpu *c, uint32_t from) {
    gaddr o = ARG(0);
    uint32_t shown = *B(o + 6);
    ARG(0) = shown;
    if (!(*B(0x08B03F8Cu) < from)) {
        ARG(1) = 1;
        if (shown != 1) {
            ARG(0) = o; ARG(1) = *W(0x08A3F740u + 8);
            f_0882196C(c);
            *B(o + 6) = 1;
        }
    } else if (shown != 0) {
        ARG(0) = o; ARG(1) = *W(0x08A3F740u + 12);
        f_0882196C(c);
        *B(o + 6) = 0;
    }
    *B(o + 1) = 1;
}

SFA_FUNC(088ECAA8, animation_by_level_0) { animation_by_level(c, 0); }

SFA_FUNC(088ECB2C, animation_by_level_1) { animation_by_level(c, 1); }

SFA_FUNC(088ECBB0, animation_by_level_2) { animation_by_level(c, 2); }

SFA_FUNC(088ECC38, animation_by_level_3) { animation_by_level(c, 3); }

/* (row): the network menu's row's byte (NET +47's row of 0x08A3EA34) as the option is set: +5 / +6
   with the option at 0x08B03F8F / 90 (0x08A01624 / 1628, 0x08A0161C / 1620). */
static uint32_t net_menu_byte(uint32_t k) { return *B(ROW_NUMBERS + (uint32_t)S8(NET + 47) * 11 + k); }

/* A text request for the network menu: the string, kind 1 at y 0xC0, the row's byte, colour 11. */
static void net_text(Cpu *c, gaddr str, uint32_t b) {
    ARG(0) = str; ARG(1) = 1; ARG(2) = 0xC0; ARG(3) = b; c->r[8] = 0xB;
    f_0880A6CC(c);
}

/* (): the network option 0's text (STATUS +0: 0 - 3, 0x08A015A4 - B0) by the row's byte +1. */
SFA_FUNC(088EC7D0, net_text_option_0) {
    uint32_t b = net_menu_byte(1), v = *B(STATUS);
    ARG(1) = b; ARG(0) = v; ARG(2) = v < 2;
    if (v < 2) net_text(c, v == 0 ? 0x08A015A4u : 0x08A015A8u, b);
    else if (v < 3) net_text(c, 0x08A015ACu, b);
    else if (v < 4) net_text(c, 0x08A015B0u, b);
}

/* (): the network option 1's text (STATUS +1: 0 - 2, 0x08A015B4 - BC) by the row's byte +2. */
SFA_FUNC(088EC8DC, net_text_option_1) {
    uint32_t b = net_menu_byte(2), v = *B(STATUS + 1);
    ARG(1) = b; ARG(0) = v; ARG(2) = v < 2;
    if (v == 0) net_text(c, 0x08A015B4u, b);
    else if (v < 2) net_text(c, 0x08A015B8u, b);
    else if (v < 3) net_text(c, 0x08A015BCu, b);
}

/* (): the network option 5's text (on 0x08A01624, off 0x08A01628) by the row's byte +5. */
SFA_FUNC(088ECFB8, net_text_option_5) {
    uint32_t b = net_menu_byte(5);
    net_text(c, *B(STATUS + 5) != 0 ? 0x08A01624u : 0x08A01628u, b);
}

/* (): the network option 6's text (on 0x08A0161C, off 0x08A01620) by the row's byte +6. */
SFA_FUNC(088ED04C, net_text_option_6) {
    uint32_t b = net_menu_byte(6);
    net_text(c, *B(STATUS + 6) != 0 ? 0x08A0161Cu : 0x08A01620u, b);
}

/* (object): the network menu's row (NET +47 on): +129 = 3 - 5 on screens 3 - 5 (NET +0), 0 from 6 up,
   else 2 with +130 = -1; with the menu off +128 one more. */
SFA_FUNC(088EB808, net_menu_row_129) {
    gaddr o = ARG(0);
    ARG(1) = NET;
    if (S8(NET + 47) == 0) { ARG(1) = *B(o + 128) + 1; *B(o + 128) = (uint8_t)ARG(1); return; }
    uint32_t screen = *H(NET);
    if (!(screen < 6)) { *B(o + 129) = 0; return; }
    if (screen == 3 || screen == 4 || screen == 5) { *B(o + 129) = (uint8_t)screen; return; }
    *B(o + 129) = 2; *B(o + 130) = 0xFF;
}

/* ---- the network menu's head row ---- */

void f_0880A6CC(Cpu *c);   /* game_text */
void f_088EB790(Cpu *c);   /* net_menu_on_row */

/* (object): the network menu's head row: for row +92 0 - 2 its text from 0x08A3F698 (lit, colour 11,
   when NET +46 is that row, else 10); then, off row 3, +129 = 1 and +93 cleared. */
SFA_FUNC(088EB8F8, net_menu_head) {
    gaddr o = ARG(0);
    uint32_t row = *B(o + 92);
    ARG(0) = NET;
    if (row <= 2) {
        int32_t on = S8(NET + 46);
        static const uint16_t xy[3][2] = { { 0x90, 0x60 }, { 0x90, 0x70 }, { 0x70, 0x80 } };
        ARG(0) = *W(0x08A3F698u + row * 4);
        ARG(1) = 2; ARG(2) = xy[row][0]; ARG(3) = xy[row][1];
        c->r[8] = on == (int32_t)row ? 0xB : 0xA;
        f_0880A6CC(c);
    }
    ARG(0) = 3;
    f_088EB790(c);
    if (c->r[2] == 0) { *B(o + 129) = 1; *B(o + 93) = 0; }
}


void f_0880A6CC(Cpu *c);
void f_088EB790(Cpu *c);

/* Ends of routines (0x30 frame): the text 0x0880A6CC of the string at 0x08A015A8 (or 0x08A015B8)
   with (1, 0xC0, a1, 11). */
static void tail_text(Cpu *c, gaddr text, uint32_t back) {
    ARG(3) = ARG(1);
    ARG(0) = text; ARG(1) = 1; ARG(2) = 0xC0; c->r[8] = 11;
    c->r[31] = back; f_0880A6CC(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

SFA_FUNC(088EC86C, tail_text_15a8) { tail_text(c, 0x08A015A8u, 0x088EC888u); }

SFA_FUNC(088EC96C, tail_text_15b8) { tail_text(c, 0x08A015B8u, 0x088EC988u); }

/* (rec): 1 when its +42 is 2 or 3, else 0. */
SFA_FUNC(088D58F4, rec_42_is_2_or_3) {
    ARG(0) = *B(ARG(0) + 42);
    c->r[2] = 0;
    if (ARG(0) != 3) {
        if (ARG(0) != 2) return;
    }
    c->r[2] = 1;
}

/* (obj): its +129 becomes 1 when 0x088EB790 (0) answers no (0x20 frame, s0 the object). */
SFA_FUNC(088EB898, mark_129_unless_eb790) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 0;
    f_088EB790(c);
    ARG(0) = 1;
    if (c->r[2] == 0) *B(c->r[16] + 129) = 1;
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08821424(Cpu *c);
void f_088E3FD0(Cpu *c);

/* (obj): 0x08821424 when 0x088E3FD0 answers 1 and the half-word at 0x08E75916 is 1 (0x20 frame,
   s0). */
SFA_FUNC(088ED6D4, end_if_e3fd0_and_5916) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088E3FD0(c);
    ARG(0) = 1;
    c->r[5] = 0x08E70000u;
    if (c->r[2] == 1) {
        c->r[5] = *H(0x08E75910u + 6);
        if (c->r[5] == 1) { ARG(0) = c->r[16]; f_08821424(c); }
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_0882196C(Cpu *c);

static void tail_s0_s1(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): unless its +6 is 1, 0x0882196C (obj, the picture at `pic`) and +6 = 1; +1 = 1 either way (s0,
 * s1 kept, 0x20 frame). Two copies. */
static void picture_once(Cpu *c, uint32_t pic, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 6);
    *W(c->r[29] + 20) = c->r[17];
    c->r[6] = 1;
    c->r[17] = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != c->r[6]) {
        ARG(0) = 0x08A3F740u;
        c->r[5] = *W(pic);
        ARG(0) = c->r[16];
        c->r[31] = back; f_0882196C(c);
        *B(c->r[16] + 6) = (uint8_t)c->r[17];
    }
    *B(c->r[16] + 1) = (uint8_t)c->r[17];
    tail_s0_s1(c);
}

SFA_FUNC(088ECA54, picture_once_f750) { picture_once(c, 0x08A3F750u, 0x088ECA8Cu); }

SFA_FUNC(088ECCC0, picture_once_f754) { picture_once(c, 0x08A3F754u, 0x088ECCF8u); }



void f_0880A6CC(Cpu *c);
void f_088EB790(Cpu *c);

/* The end of a routine with the record in s0 (s0 kept at 32, 0x30 frame): 0x0880A6CC (the word at
 * 0x08A3F698, 2, 0x90, 0x60, 0xA when a0's +46 is set, else 0xB), then +129 = 1 and +93 cleared unless
 * 0x088EB790 (3) says so. */
SFA_FUNC(088EB960, tail_a6cc_by_46_b790) {
    c->r[5] = (uint32_t)S8(ARG(0) + 46);
    ARG(0) = *W(0x08A3F698u);
    c->r[5] = c->r[5] != 0;
    uint32_t k = c->r[5] ? 0xA : 0xB, back = c->r[5] ? 0x088EB9A0u : 0x088EB984u;
    c->r[5] = 2;
    c->r[6] = 0x90;
    c->r[7] = 0x60;
    c->r[8] = k; c->r[31] = back; f_0880A6CC(c);
    ARG(0) = 3; f_088EB790(c);
    int yes = c->r[2] != 0;
    ARG(0) = 1;
    if (!yes) { *B(c->r[16] + 129) = 1; *B(c->r[16] + 93) = 0; }
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* The byte at 0x08A3F7A2 = 0x34 + the byte at 0x09523A89; 0x0880A6CC (0x08A3F7A2, 1, 0xC0, the +9 of the
 * 11-byte entry for the byte at 0x095239AF in the table at 0x08A3EA34, 0xB) (0x30 frame). */
SFA_FUNC(088ED0E0, text_by_39af_a6cc) {
    c->r[29] -= 0x30;
    ARG(0) = 0x09523980u;
    ARG(1) = (uint32_t)S8(ARG(0) + 47);
    ARG(2) = ARG(1) << 3;
    ARG(2) = ARG(1) + ARG(2);
    ARG(2) = ARG(1) + ARG(2);
    ARG(1) = ARG(1) + ARG(2);
    ARG(2) = 0x08A3EA34u;
    ARG(0) = (uint32_t)S8(ARG(0) + 265);
    ARG(1) += ARG(2);
    ARG(3) = *B(ARG(1) + 9);
    ARG(0) += 0x34;
    ARG(1) = 0x08A40000u;
    *B(0x08A3F7A2u) = (uint8_t)ARG(0);
    ARG(0) = 0x08A3F7A2u;
    ARG(1) = 1;
    ARG(2) = 0xC0;
    *W(c->r[29] + 32) = c->r[31];
    c->r[8] = 0xB; f_0880A6CC(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}



void f_0880A6CC(Cpu *c);
void f_088EB790(Cpu *c);

/* The end of a routine with the record in s0 (s0 kept at 32, 0x30 frame): 0x0880A6CC (the word at
 * 0x08A3F698 + o, 2, x, 0x60, 0xA when a0's +46 is set, else 0xB), then +129 = 1 and +93 cleared unless
 * 0x088EB790 (n) says so. Two copies. */
static void tail_a6cc_by_46_b790_at(Cpu *c, int o, uint32_t x, uint32_t n, uint32_t bA, uint32_t bB, uint32_t b790) {
    c->r[5] = (uint32_t)S8(ARG(0) + 46);
    ARG(0) = *W(0x08A3F698u + o);
    uint32_t k = c->r[5] != 0 ? 0xA : 0xB, back = c->r[5] != 0 ? bA : bB;
    c->r[5] = 2;
    c->r[6] = x;
    c->r[7] = 0x60;
    c->r[8] = k; c->r[31] = back; f_0880A6CC(c);
    ARG(0) = n; c->r[31] = b790; f_088EB790(c);
    int yes = c->r[2] != 0;
    ARG(0) = 1;
    if (!yes) { *B(c->r[16] + 129) = 1; *B(c->r[16] + 93) = 0; }
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

SFA_FUNC(088EBABC, tail_a6cc_by_46_b790_4) { tail_a6cc_by_46_b790_at(c, 12, 0xA0, 4, 0x088EBB00u, 0x088EBAE4u, 0x088EBB54u); }

SFA_FUNC(088EBBCC, tail_a6cc_by_46_b790_5) { tail_a6cc_by_46_b790_at(c, 20, 0x68, 5, 0x088EBC10u, 0x088EBBF4u, 0x088EBC64u); }



void f_0880A6CC(Cpu *c);
void f_088EB790(Cpu *c);

/* The end of a routine with s0 kept in a 0x30 frame (a0 a record, a1 a count): for counts 0 and 1,
 * 0x0880A6CC (the word at 0x08A3F698 + w, 2, x, 0x70, 11 when the record's +46 is 1, else 10); then
 * unless 0x088EB790 (n) says so, s0's +129 = 1 and +93 cleared. Two copies. */
static void tail_a6cc_by_46_at(Cpu *c, uint32_t w, uint32_t x, uint32_t n, const uint32_t *b) {
    c->r[5] = (int32_t)c->r[5] < 2;
    if (c->r[5] != 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 46);
        ARG(0) = 0x08A3F698u;
        c->r[6] = 1;
        int one = c->r[5] == 1;
        ARG(0) = *W(ARG(0) + w);
        c->r[5] = 2;
        c->r[6] = x;
        c->r[7] = 0x70;
        if (one) { c->r[8] = choice_colour(ARG(0), 0xB); c->r[31] = b[0]; f_0880A6CC(c); }
        else { c->r[8] = choice_colour(ARG(0), 0xA); c->r[31] = b[1]; f_0880A6CC(c); }
    }
    ARG(0) = n; c->r[31] = b[2]; f_088EB790(c);
    int yes = c->r[2] != 0;
    ARG(0) = 1;
    if (!yes) {
        *B(c->r[16] + 129) = 1;
        *B(c->r[16] + 93) = 0;
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

SFA_FUNC(088EBAA8, tail_a6cc_by_46_98) {
    static const uint32_t b[3] = { 0x088EBB30u, 0x088EBB4Cu, 0x088EBB54u };
    tail_a6cc_by_46_at(c, 16, 0x98, 4, b);
}

SFA_FUNC(088EBBB8, tail_a6cc_by_46_68) {
    static const uint32_t b[3] = { 0x088EBC40u, 0x088EBC5Cu, 0x088EBC64u };
    tail_a6cc_by_46_at(c, 24, 0x68, 5, b);
}



void f_0880A6CC(Cpu *c);

/* (): the two digits of the number at 0x09523A8A written as text at 0x08A3F7A4 and the line drawn,
 * 0x0880A6CC (0x08A3F7A4, 1, 0xC0, the byte at +10 of the 11-byte record for 0x095239AF at 0x08A3EA34,
 * 0xB) (0x30 frame). */
SFA_FUNC(088ED144, draw_two_digits_a6cc) {
    c->r[29] -= 0x30;
    ARG(0) = 0x09520000u;
    c->r[10] = ARG(0) + 0x3980;
    ARG(0) = (uint32_t)S8(c->r[10] + 266);
    c->r[9] = 0xA;
    DIV(c, ARG(0), c->r[9]);
    ARG(0) = (uint32_t)S8(c->r[10] + 47);
    ARG(1) = ARG(0) << 3;
    ARG(1) = ARG(0) + ARG(1);
    ARG(1) = ARG(0) + ARG(1);
    ARG(0) += ARG(1);
    ARG(1) = 0x08A3EA34u;
    ARG(0) += ARG(1);
    c->r[11] = 0x08A40000u;
    ARG(3) = *B(ARG(0) + 10);
    c->r[2] = c->lo + 0x30;
    *B(c->r[11] - 2140) = (uint8_t)c->r[2];
    c->r[10] = (uint32_t)S8(c->r[10] + 266);
    DIV(c, c->r[10], c->r[9]);
    ARG(0) = c->r[11] - 0x85C;
    ARG(1) = 1;
    ARG(2) = 0xC0;
    c->r[8] = 0xB;
    *W(c->r[29] + 32) = c->r[31];
    c->r[9] = c->hi + 0x30;
    *B(ARG(0) + 1) = (uint8_t)c->r[9]; f_0880A6CC(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}


void f_0880A6CC(Cpu *c);

/* (): 0x0880A6CC (0x08A0161C, or 0x08A01620 when the byte at 0x08B03F8E is clear, 1, 0xC0, the first
 * byte of the 11-byte record for 0x095239AF at 0x08A3EA34, 0xB) (0x30 frame). */
SFA_FUNC(088ECF24, draw_label_by_3f8e) {
    c->r[29] -= 0x30;
    ARG(0) = 0x09523980u;
    ARG(0) = (uint32_t)S8(ARG(0) + 47);
    ARG(1) = ARG(0) << 3;
    ARG(1) = ARG(0) + ARG(1);
    ARG(1) = ARG(0) + ARG(1);
    ARG(0) += ARG(1);
    ARG(1) = 0x08A3EA34u;
    ARG(0) += ARG(1);
    ARG(1) = 0x08B03F8Au;
    ARG(1) = *B(ARG(1) + 4);
    *W(c->r[29] + 32) = c->r[31];
    ARG(0) = *B(ARG(0));
    ARG(3) = ARG(0);
    int clear = ARG(1) == 0;
    ARG(1) = 1;
    ARG(2) = 0xC0;
    c->r[8] = 0xB;
    ARG(0) = clear ? 0x08A01620u : 0x08A0161Cu;
    c->r[31] = clear ? 0x088ECFACu : 0x088ECF84u; f_0880A6CC(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}



void f_0880AEA8(Cpu *c);

/* (obj): +4 one up, +9, +14, +13, +11, +1, +10, +164 cleared, +12 = 1, +24 = 8, +84 = 0xED, placed at
 * (0xC0, 0x64), +86 = 0x12, +148 = 3, +169 = 1, then 0x0880AEA8 (0, the word at 0x092D9E48, 0, 0, 1)
 * (0x30 frame). */
SFA_FUNC(088ED63C, start_label_ed_aea8) {
    c->r[29] -= 0x30;
    ARG(1) = *B(ARG(0) + 4);
    *B(ARG(0) + 9) = 0;
    ARG(1) += 1;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    ARG(1) = 1;
    *B(ARG(0) + 14) = 0;
    *B(ARG(0) + 12) = 1;
    ARG(2) = 8;
    *B(ARG(0) + 13) = 0;
    *H(ARG(0) + 24) = 8;
    ARG(2) = 0xED;
    *B(ARG(0) + 11) = 0;
    ARG(3) = 0xC0;
    *H(ARG(0) + 84) = 0xED;
    ARG(2) = 0x64;
    *H(ARG(0) + 18) = 0xC0;
    *H(ARG(0) + 22) = 0x64;
    ARG(2) = 0x12;
    *B(ARG(0) + 1) = 0;
    ARG(3) = 3;
    *H(ARG(0) + 86) = 0x12;
    *W(ARG(0) + 148) = 3;
    *W(ARG(0) + 164) = 0;
    *B(ARG(0) + 169) = 1;
    *B(ARG(0) + 10) = 0;
    ARG(0) = 0x092D9E00u;
    ARG(1) = *W(ARG(0) + 72);
    ARG(0) = 0;
    ARG(2) = 0;
    ARG(3) = 0;
    *W(c->r[29] + 32) = c->r[31];
    c->r[8] = 1; f_0880AEA8(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}



void f_0880A6CC(Cpu *c);
void f_088EB790(Cpu *c);

/* (the tail of a menu item; a0 the menu, a1 the level, s0 the item): the texts at the words 0x08A3F69C
 * (level below 2, at 0x90, 0x70) or 0x08A3F6A0 (level 2, at 0x70, 0x80) drawn by 0x0880A6CC in colour
 * 0xB when the menu's +46 picks them (1, 2), else 0xA; then +129 = 1 and +93 cleared unless 0x088EB790
 * (3) answers; then the caller's s0 and ra back and its 0x30 frame gone. */
SFA_FUNC(088EB944, menu_item_tail_f698) {
    int32_t n = (int32_t)c->r[5];
    c->r[6] = n < 2;
    c->r[5] = n < 3;
    if (c->r[6] != 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 46);
        c->r[6] = 1;
        int hit = c->r[5] == c->r[6];
        ARG(0) = *W(0x08A3F69Cu);
        c->r[5] = 2;
        c->r[6] = 0x90;
        c->r[7] = 0x70;
        if (hit) { c->r[8] = 0xB; f_0880A6CC(c); }
        else { c->r[8] = 0xA; f_0880A6CC(c); }
    } else if (c->r[5] != 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 46);
        c->r[6] = 2;
        int hit = c->r[5] == c->r[6];
        ARG(0) = *W(0x08A3F6A0u);
        c->r[5] = 2;
        c->r[6] = 0x70;
        c->r[7] = 0x80;
        if (hit) { c->r[8] = 0xB; f_0880A6CC(c); }
        else { c->r[8] = 0xA; f_0880A6CC(c); }
    }
    ARG(0) = 3; f_088EB790(c);
    int busy = c->r[2] != 0;
    ARG(0) = 1;
    if (!busy) {
        *B(c->r[16] + 129) = 1;
        *B(c->r[16] + 93) = 0;
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}


void f_0880A6CC(Cpu *c);
void f_088EB790(Cpu *c);

/* Two copies: the menu's (a0) two choices from the words at 0x08A3F698 (+w0 at (x0, 0x60) for choice 0,
 * +w1 at (x1, 0x70) for 1), the one at +46 of 0x09523980 lit (layer 0xB), drawn by 0x0880A6CC for its
 * choice +92 (0 or 1); then with 0x088EB790 (n) clear +129 = 1 and +93 cleared (s0 kept, 0x30 frame). */
static void draw_choice_f698_at(Cpu *c, uint32_t w0, uint32_t x0, uint32_t w1, uint32_t x1, uint32_t n,
                                const uint32_t *b) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 92);
    *W(c->r[29] + 36) = c->r[31];
    ARG(0) = 0x09523980u;
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 46);
        int lit = c->r[5] == 0;
        ARG(0) = *W(0x08A3F698u + w0);
        c->r[5] = 2;
        c->r[6] = x0;
        c->r[7] = 0x60;
        c->r[8] = lit ? 0xB : 0xA; c->r[31] = lit ? b[0] : b[1]; f_0880A6CC(c);
    } else {
        c->r[6] = 1;
        if (c->r[5] == c->r[6]) {
            c->r[5] = (uint32_t)S8(ARG(0) + 46);
            int lit = c->r[5] == c->r[6];
            ARG(0) = *W(0x08A3F698u + w1);
            c->r[5] = 2;
            c->r[6] = x1;
            c->r[7] = 0x70;
            c->r[8] = choice_colour(ARG(0), lit ? 0xB : 0xA); c->r[31] = lit ? b[2] : b[3]; f_0880A6CC(c);
        }
    }
    ARG(0) = n; c->r[31] = b[4]; f_088EB790(c);
    int keep = c->r[2] != 0;
    ARG(0) = 1;
    if (!keep) {
        *B(c->r[16] + 129) = 1;
        *B(c->r[16] + 93) = 0;
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (menu): the choices +12 at (0xA0, 0x60) and +16 at (0x98, 0x70), with 0x088EB790 (4). */
SFA_FUNC(088EBA64, draw_choice_f698_4) {
    static const uint32_t b[5] = { 0x088EBAE4u, 0x088EBB00u, 0x088EBB30u, 0x088EBB4Cu, 0x088EBB54u };
    draw_choice_f698_at(c, 12, 0xA0, 16, 0x98, 4, b);
}

/* (menu): the choices +20 at (0x68, 0x60) and +24 at (0x68, 0x70), with 0x088EB790 (5). */
SFA_FUNC(088EBB74, draw_choice_f698_5) {
    static const uint32_t b[5] = { 0x088EBBF4u, 0x088EBC10u, 0x088EBC40u, 0x088EBC5Cu, 0x088EBC64u };
    draw_choice_f698_at(c, 20, 0x68, 24, 0x68, 5, b);
}



void f_0880A6CC(Cpu *c);
void f_088D59F4(Cpu *c);
void f_088DD124(Cpu *c);
void f_088E4988(Cpu *c);
void f_089F31AC(Cpu *c);

/* The 0x08A3F798 message from the 0x08A015C0 text with 0x088DD124 + 1 (through 0x088E4988 when
 * 0x088D59F4 (0x09523980) is set), drawn at (1, 0x78, 4, 0xB). */
SFA_FUNC(088EC9B8, draw_count_msg) {
    c->r[29] -= 0x30;
    ARG(0) = 0x09520000u;
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 36) = c->r[17];
    *W(c->r[29] + 40) = c->r[31];
    ARG(0) += 0x3980; f_088D59F4(c);
    c->r[17] = 0x08A3F798u;
    c->r[16] = 0x08A015C0u;
    if (c->r[2] != 0) {
        f_088DD124(c);
        ARG(0) = c->r[2]; f_088E4988(c);
        c->r[6] = c->r[2] + 1;
        ARG(0) = c->r[17];
        c->r[5] = c->r[16]; f_089F31AC(c);
    } else {
        f_088DD124(c);
        c->r[6] = c->r[2] + 1;
        ARG(0) = c->r[17];
        c->r[5] = c->r[16]; f_089F31AC(c);
    }
    ARG(0) = c->r[17];
    c->r[5] = 1; c->r[6] = 0x78; c->r[7] = 4; c->r[8] = 0xB;
    f_0880A6CC(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}


#include "../object/step.h"

SFA_FUNC(088ED608, step_088ED608) { run_step(c, *B(ARG(0) + 4), 0x08A3F848u, 5, 0x088ED630u); }



/* ---------------------------------------------------------------- counters */
static void inc8(gaddr a) { *B(a) = (uint8_t)(*B(a) + 1); }

SFA_FUNC(088EC048, step_on_4_c) { inc8(ARG(0) + 4); }

SFA_FUNC(088EB8CC, count_128_d) { inc8(ARG(0) + 128); }



#define WRAP20(back, fn) wrap(c, 0x20, 16, back, fn)

void f_088231C8(Cpu *c);
void f_088233BC(Cpu *c);

/* One call inside a frame of `frame` bytes with the return address kept at `slot` (+16 in a 0x20
   frame, +0 in a 0x10 one), as the original wrappers do; the callee gets every argument register as
   it came in, and `back` as its return address. */
static void wrap(Cpu *c, uint32_t frame, uint32_t slot, uint32_t back, void (*fn)(Cpu *)) {
    uint32_t ra = c->r[31];
    c->r[29] -= frame;
    *W(c->r[29] + slot) = ra;
    c->r[31] = back;
    fn(c);
    c->r[31] = ra;
    c->r[29] += frame;
}

SFA_FUNC(088EC058, call_088231C8_l) { WRAP20(0x088EC068u, f_088231C8); }

SFA_FUNC(088EB8DC, call_088233BC_f) { WRAP20(0x088EB8ECu, f_088233BC); }

