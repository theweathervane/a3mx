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
