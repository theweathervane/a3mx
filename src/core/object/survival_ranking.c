/* The SURVIVAL MODE RANKING screen (0x088C3F1C), the largest function of the program.
 *
 * Four pages ("1/4" .. "4/4"), each showing two lists of ten records side by side, four rows at a
 * time: a row's wins, its time (minutes ' seconds " hundredths), its points and its name. The third
 * page is the team (dramatic battle) one: its records hold two names and no points. Either pad
 * turns the page and scrolls the page's lists; START leaves.
 *
 * The PSP code is one flat run of about 6,200 instructions, every row of every list written out in
 * full; here a list is described by a RankList and drawn by the same few functions. What the screen
 * does to memory (the text it builds in its buffers, the text it asks for and the order it asks in)
 * is the original's exactly, slips included (see PAGE2_RIGHT_MARKS). Checked with the snapshot test
 * (snaptest.c) on all four pages.
 */
#include <stddef.h>
#include "../decomp.h"
#include "../guest_mem.h"

void f_0880A6CC(Cpu *c); void f_0880A7B0(Cpu *c); void f_088212F4(Cpu *c);
void f_088C3224(Cpu *c); void f_088C33DC(Cpu *c); void f_088C3524(Cpu *c);

/* ---- the screen's data -------------------------------------------------------------------- */

#define PAD_1             0x08E75BA0u   /* the two pads' states, 0x2C apart */
#define PAD_2             (PAD_1 + 0x2Cu)
#define PAD_PRESSED       12            /* +12: the buttons pressed this frame */
#define BUTTON_START      0x100u

#define CURSORS           0x08B02E4Cu   /* this screen's cursors */
#define CURSOR_FIRST_ROW  4             /* +4: each page's first row shown, a halfword a page */
#define CURSOR_PAGE       20            /* +20: the page, 0..3 */
#define LAST_PAGE         3
#define LAST_FIRST_ROW    9

#define ROWS              4             /* rows of a list on screen */
#define LIST_BYTES        160           /* ten records */
#define SOLO_RECORDS      0x08A07268u   /* six lists of SoloRecord */
#define TEAM_RECORDS      0x08A07628u   /* two lists of TeamRecord */

typedef struct {
    uint32_t points;      /* +0 */
    char     name[4];     /* +4 */
    uint8_t  unknown8;
    int8_t   colour;      /* +9: index into COLOURS */
    uint16_t wins;        /* +10 */
    uint8_t  unknown12;
    int8_t   time[3];     /* +13: minutes, seconds, hundredths */
} SoloRecord;
GUEST_STRUCT_SIZE(SoloRecord, 16);

typedef struct {
    char     name[2][4];  /* +0: the two partners */
    uint8_t  unknown8[2];
    int8_t   colour;      /* +10 */
    uint8_t  unknown11;
    int8_t   wins;        /* +12 */
    int8_t   time[3];     /* +13 */
} TeamRecord;
GUEST_STRUCT_SIZE(TeamRecord, 16);

/* Which record a row shows, by the page's first row: one table of halfwords for each row on screen
   (they wrap after the tenth record), and the same once more as bytes for all four rows. */
static const gaddr ROW_RECORD[ROWS] = { 0x08A3C0FCu, 0x08A3C118u, 0x08A3C132u, 0x08A3C14Au };
#define ROW_RECORD_BYTES  0x08A3C160u

#define DIGITS            0x08A3C068u   /* "0123456789" */
#define DIGITS_LEADING    0x08A3C072u   /* " 123456789": a number's leading zeroes are blank */
#define DIGIT_STRINGS     0x08A3C07Cu   /* ten strings "0".."9": a time's leading zero stays */
#define COLOURS           0x08A3C4A4u   /* halfwords, by a record's colour (-1 the one before) */

/* Where things go: a TextSpot for each text. */
typedef struct { int16_t font, x, y, pad; } TextSpot;
GUEST_STRUCT_SIZE(TextSpot, 8);
#define TIME_ROW_SPOTS    0x20          /* a row's three time spots, with a spare */
#define ROW_HEIGHT        0x20          /* the marks' spots are the first row's */
#define NAME_X            0x08A3C45Eu   /* halfwords: the left list's names, the right list's */
#define NAME_Y            0x08A3C48Cu   /* halfwords, a row each */
#define TEAM_NAME_Y       0x08A3C494u
#define PARTNER_X_STEP    0x20
#define AMPERSAND_X       0xE0
#define AMPERSAND_Y_STEP  8

/* A list's text buffers, from the address of its wins. */
enum {
    TEXT_POINTS = -0x60,  /* four of 12 bytes */
    TEXT_WINS   = 0,      /* four of 8 */
    TEXT_NAMES  = 0x40,   /* four of 4 (teams: 8, the two partners) */
    TEXT_TIMES  = 0x60,   /* four rows of 12: three fields of 3 */
    TEXT_MARKS  = 0x90,   /* four rows of 4: "'" and "\"", 2 bytes each */
};

#define TEXT_TITLE        0x089FFF18u   /* "SURVIVAL MODE RANKING" */
#define TEXT_PRESS_EXIT   0x089FFF30u   /* "PRESS    TO EXIT" */
#define TEXT_ALL          0x089FFF44u   /* "    ALL" */
#define TEXT_AMPERSAND    0x089FFF54u   /* "&" */
static const gaddr TEXT_PAGE[4] = { 0x089FFF4Cu, 0x089FFF50u, 0x089FFF58u, 0x089FFF5Cu };   /* "1/4".. */

#define NEVER_ALL         100

typedef struct {
    gaddr records;                    /* the list's ten records */
    int   team;                       /* TeamRecord rather than SoloRecord */
    gaddr text;                       /* its text buffers (TEXT_...) */
    int   all_at;                     /* the wins, less one, shown as "ALL" (their last two digits) */
    gaddr wins_at, times_at, marks_at, points_at;   /* TextSpots */
    int   column;                     /* NAME_X: 0 the left list, 1 the right */
    const gaddr (*marks_from)[2];     /* where each row's two marks are read from, when not its own */
} RankList;

/* The second page's right list draws three of its eight marks from the wrong place: the first row's
   seconds mark from the third row's (written only later in the frame), and the last row's two from
   the first page's right list. They are where the PSP code reads them. */
#define PAGE2_RIGHT_TEXT  0x08A3BEC8u
#define PAGE1_RIGHT_TEXT  0x08A3BA88u
static const gaddr PAGE2_RIGHT_MARKS[ROWS][2] = {
    { PAGE2_RIGHT_TEXT + TEXT_MARKS + 0,  PAGE2_RIGHT_TEXT + TEXT_MARKS + 10 },
    { PAGE2_RIGHT_TEXT + TEXT_MARKS + 4,  PAGE2_RIGHT_TEXT + TEXT_MARKS + 6 },
    { PAGE2_RIGHT_TEXT + TEXT_MARKS + 8,  PAGE2_RIGHT_TEXT + TEXT_MARKS + 10 },
    { PAGE1_RIGHT_TEXT + TEXT_MARKS + 12, PAGE1_RIGHT_TEXT + TEXT_MARKS + 14 },
};

#define LEFT_SPOTS   0x08A3C1AEu, 0x08A3C22Eu, 0x08A3C42Eu, 0x08A3C16Eu, 0
#define RIGHT_SPOTS  0x08A3C1CEu, 0x08A3C2AEu, 0x08A3C43Au, 0x08A3C18Eu, 1

/* The two lists of each page, in the order they are drawn. */
static const RankList LISTS[4][2] = {
    { { SOLO_RECORDS + 0 * LIST_BYTES, 0, 0x08A3B988u, 26, LEFT_SPOTS, NULL },
      { SOLO_RECORDS + 1 * LIST_BYTES, 0, PAGE1_RIGHT_TEXT, 36, RIGHT_SPOTS, NULL } },
    { { SOLO_RECORDS + 2 * LIST_BYTES, 0, 0x08A3BB88u, 7, LEFT_SPOTS, NULL },
      { SOLO_RECORDS + 4 * LIST_BYTES, 0, PAGE2_RIGHT_TEXT, NEVER_ALL, RIGHT_SPOTS, PAGE2_RIGHT_MARKS } },
    { { TEAM_RECORDS + 1 * LIST_BYTES, 1, 0x08A3BCC8u, 37, 0x08A3C20Eu, 0x08A3C3AEu, 0x08A3C452u, 0, 0, NULL },
      { TEAM_RECORDS + 0 * LIST_BYTES, 1, 0x08A3BC28u, 37, 0x08A3C1EEu, 0x08A3C32Eu, 0x08A3C446u, 0, 1, NULL } },
    { { SOLO_RECORDS + 5 * LIST_BYTES, 0, 0x08A3BFC8u, 18, LEFT_SPOTS, NULL },
      { SOLO_RECORDS + 3 * LIST_BYTES, 0, 0x08A3BDC8u, NEVER_ALL, RIGHT_SPOTS, NULL } },
};

/* ---- the frame ---------------------------------------------------------------------------- */

/* The PSP code keeps a 0x1C0 frame: s0..s7, fp and ra at +400 on, and under them the addresses of
   the tables above, which it had too few registers for. Nothing reads those copies but the function
   itself; they are written all the same, so the stack is left as the PSP leaves it. */
#define FRAME_SIZE   0x1C0
#define FRAME_SAVED  400
static const uint8_t SAVED_REGISTERS[10] = { 16, 17, 18, 19, 20, 21, 22, 23, 30, 31 };

typedef struct { uint16_t at; uint32_t value; } FrameSlot;

static const FrameSlot FRAME_PAGES_1_2[] = {
    { 76, 0x08A3C160u }, { 68, 0x089FFF44u }, { 64, 0x08A3C1AEu }, { 112, 0x08A3C0FCu },
    { 92, 0x08A3C22Eu }, { 120, 0x08A3C42Eu }, { 108, 0x08A3C118u }, { 136, 0x08A3C24Eu },
    { 104, 0x08A3C132u }, { 156, 0x08A3C26Eu }, { 100, 0x08A3C14Au }, { 176, 0x08A3C28Eu },
    { 216, 0x08A3C16Eu }, { 364, 0x08A3C48Cu }, { 240, 0x08A3C1CEu }, { 260, 0x08A3C2AEu },
    { 336, 0x08A3BB18u }, { 204, 0x08A3C43Au }, { 280, 0x08A3C2CEu }, { 300, 0x08A3C2EEu },
    { 320, 0x08A3C30Eu }, { 380, 0x08A3BB24u }, { 376, 0x08A3BB26u }, { 348, 0x08A3C18Eu },
    { 372, 0x08A3C45Eu }, { 0, 0 },
};
static const FrameSlot FRAME_PAGE_1[] = {
    { 72, 0x08A3B988u }, { 96, 0x08A3B9E8u }, { 200, 0x08A3BA18u }, { 140, 0x08A3B9F4u },
    { 160, 0x08A3BA00u }, { 180, 0x08A3BA0Cu }, { 220, 0x08A3B928u }, { 248, 0x08A3BA88u },
    { 268, 0x08A3BAE8u }, { 288, 0x08A3BAF4u }, { 308, 0x08A3BB00u }, { 324, 0x08A3BB0Cu },
    { 360, 0x08A3BA28u }, { 384, 0x08A3C072u }, { 388, 0x08A3C068u }, { 392, 0x08A3C07Cu },
    { 0, 0 },
};
static const FrameSlot FRAME_PAGE_2[] = {
    { 60, 0x08A3BB88u }, { 88, 0x08A3BBE8u }, { 196, 0x08A3BC18u }, { 132, 0x08A3BBF4u },
    { 152, 0x08A3BC00u }, { 172, 0x08A3BC0Cu }, { 212, 0x08A3BB28u }, { 236, 0x08A3BEC8u },
    { 256, 0x08A3BF28u }, { 356, 0x08A3BF58u }, { 368, 0x08A3BF62u }, { 276, 0x08A3BF34u },
    { 296, 0x08A3BF40u }, { 316, 0x08A3BF4Cu }, { 344, 0x08A3BE68u }, { 384, 0x08A3C07Cu },
    { 388, 0x08A3C068u }, { 392, 0x08A3C072u }, { 0, 0 },
};
static const FrameSlot FRAME_PAGE_3[] = {
    { 76, 0x08A3C160u }, { 56, 0x08A3BCC8u }, { 68, 0x089FFF44u }, { 52, 0x08A3C20Eu },
    { 112, 0x08A3C0FCu }, { 108, 0x08A3C118u }, { 104, 0x08A3C132u }, { 100, 0x08A3C14Au },
    { 84, 0x08A3BD28u }, { 192, 0x08A3BD58u }, { 116, 0x08A3C452u }, { 128, 0x08A3BD34u },
    { 148, 0x08A3BD40u }, { 168, 0x08A3BD4Cu }, { 332, 0x08A3C494u }, { 228, 0x08A3BC28u },
    { 224, 0x08A3C1EEu }, { 244, 0x08A3BC88u }, { 328, 0x08A3BCB8u }, { 184, 0x08A3C446u },
    { 264, 0x08A3BC94u }, { 284, 0x08A3BCA0u }, { 304, 0x08A3BCACu }, { 44, 0x08A3C3AEu },
    { 40, 0x08A3C3CEu }, { 36, 0x08A3C3EEu }, { 32, 0x08A3C40Eu }, { 384, 0x089FFF54u },
    { 388, 0x08A3C4A2u }, { 392, 0x08A3C14Au }, { 396, 0x08A3C14Au }, { 0, 0 },
};
static const FrameSlot FRAME_PAGE_4[] = {
    { 76, 0x08A3C160u }, { 48, 0x08A3BFC8u }, { 68, 0x089FFF44u }, { 64, 0x08A3C1AEu },
    { 112, 0x08A3C0FCu }, { 92, 0x08A3C22Eu }, { 120, 0x08A3C42Eu }, { 108, 0x08A3C118u },
    { 136, 0x08A3C24Eu }, { 104, 0x08A3C132u }, { 156, 0x08A3C26Eu }, { 100, 0x08A3C14Au },
    { 176, 0x08A3C28Eu }, { 216, 0x08A3C16Eu }, { 364, 0x08A3C48Cu }, { 240, 0x08A3C1CEu },
    { 260, 0x08A3C2AEu }, { 204, 0x08A3C43Au }, { 280, 0x08A3C2CEu }, { 300, 0x08A3C2EEu },
    { 320, 0x08A3C30Eu }, { 348, 0x08A3C18Eu }, { 80, 0x08A3C028u }, { 188, 0x08A3C058u },
    { 124, 0x08A3C034u }, { 144, 0x08A3C040u }, { 164, 0x08A3C04Cu }, { 208, 0x08A3BF68u },
    { 232, 0x08A3BDC8u }, { 252, 0x08A3BE28u }, { 352, 0x08A3BE58u }, { 272, 0x08A3BE34u },
    { 292, 0x08A3BE40u }, { 312, 0x08A3BE4Cu }, { 340, 0x08A3BD68u }, { 384, 0x08A3C068u },
    { 388, 0x08A3C072u }, { 392, 0x08A3C07Cu }, { 0, 0 },
};

static void frame_fill(Cpu *c, const FrameSlot *slot) {
    for (; slot->at != 0; slot++) *W(c->r[29] + slot->at) = slot->value;
}

static void frame_leave(Cpu *c) {
    for (int k = 0; k < 10; k++) c->r[SAVED_REGISTERS[k]] = *W(c->r[29] + FRAME_SAVED + 4 * k);
    c->r[29] += FRAME_SIZE;
}

/* ---- the game's functions this screen calls ----------------------------------------------- */

static void text(Cpu *c, gaddr string, int font, int x, int y, int colour) {
    ARG(0) = string; ARG(1) = (uint32_t)font; ARG(2) = (uint32_t)x; ARG(3) = (uint32_t)y;
    ARG(4) = (uint32_t)colour;
    f_0880A6CC(c);
}

static void text_at(Cpu *c, gaddr string, gaddr spot_at, int colour) {
    const TextSpot *spot = guest_ptr(spot_at);
    text(c, string, spot->font, spot->x, spot->y, colour);
}

static uint32_t to_bcd(Cpu *c, uint32_t n) {
    ARG(0) = n;
    f_088212F4(c);
    return c->r[2];
}

/* A name as the font's characters. */
static void name_text(Cpu *c, gaddr out, gaddr name) {
    ARG(0) = out; ARG(1) = name;
    f_088C3524(c);
}

/* Moves the cursor at `at` by one pad, with `mover` (the page's cursor or a list's). */
static void cursor_move(Cpu *c, void (*mover)(Cpu *), gaddr pad, gaddr at, int last) {
    ARG(0) = pad; ARG(1) = (uint32_t)S16(at); ARG(2) = (uint32_t)last;
    mover(c);
    *H(at) = (uint16_t)c->r[2];
}

/* ---- a list ------------------------------------------------------------------------------- */

/* A row of a list on screen. Which record it shows is looked up again at every use, from the
   cursor on, as the PSP code does. */
typedef struct {
    const RankList *list;
    gaddr first_at;       /* the page's first row shown */
    int   row;
} Row;

static gaddr record_at(const RankList *list, int index) {
    return list->records + ((uint32_t)index << 4);
}

/* The row's record, from the row's own table. */
static gaddr row_record(Row r) {
    return record_at(r.list, S16(ROW_RECORD[r.row] + (uint32_t)(2 * S16(r.first_at))));
}

/* The same from the table of bytes (the wins and the points use this one). */
static gaddr row_record_bytes(Row r) {
    return record_at(r.list, S8(ROW_RECORD_BYTES + (uint32_t)(S16(r.first_at) + r.row)));
}

static int8_t record_colour_index(const RankList *list, gaddr record) {
    if (list->team) return ((const TeamRecord *)guest_ptr(record))->colour;
    return ((const SoloRecord *)guest_ptr(record))->colour;
}

static int record_colour(const RankList *list, gaddr record) {
    return S16(COLOURS + (uint32_t)(2 * record_colour_index(list, record)));
}

static uint32_t record_wins(const RankList *list, gaddr record) {
    if (list->team) return (uint32_t)(int32_t)((const TeamRecord *)guest_ptr(record))->wins;
    return ((const SoloRecord *)guest_ptr(record))->wins;
}

static int8_t record_time(const RankList *list, gaddr record, int field) {
    if (list->team) return ((const TeamRecord *)guest_ptr(record))->time[field];
    return ((const SoloRecord *)guest_ptr(record))->time[field];
}

/* Writes a binary-coded decimal number as `digits` characters, no terminator (the buffers keep
   theirs). Leading zeroes come from the blank table, or with `zero_strings` from the strings'. */
static void put_number(gaddr out, uint32_t bcd, int digits, int zero_strings) {
    int leading = 1;
    for (int place = digits - 1; place > 0; place--) {
        uint32_t digit = (bcd >> (4 * place)) & 0xF;
        if (digit != 0) leading = 0;
        if (!leading)          *B(out) = (uint8_t)S8(DIGITS + digit);
        else if (zero_strings) *B(out) = (uint8_t)S8(*W(DIGIT_STRINGS + 4 * digit));
        else                   *B(out) = (uint8_t)S8(DIGITS_LEADING + digit);
        out++;
    }
    *B(out) = (uint8_t)S8(DIGITS + (bcd & 0xF));
}

/* The row's wins: three digits, or "ALL" at the list's own number (by its last two digits). */
static void row_wins(Cpu *c, Row r) {
    gaddr out = r.list->text + TEXT_WINS + 8 * r.row;
    uint32_t bcd = to_bcd(c, record_wins(r.list, row_record_bytes(r)));
    put_number(out, bcd, 3, 0);
    int last_two = (int)(((bcd >> 4) & 0xF) * 10 + (bcd & 0xF));
    text_at(c, last_two - 1 == r.list->all_at ? TEXT_ALL : out, r.list->wins_at + 8 * r.row,
            record_colour(r.list, row_record_bytes(r)));
}

/* The row's time: each field two digits, then the two marks. */
static void row_time(Cpu *c, Row r) {
    static const char MARK[2] = { '\'', '"' };
    for (int field = 0; field < 3; field++) {
        gaddr out = r.list->text + TEXT_TIMES + 12 * r.row + 3 * field;
        put_number(out, to_bcd(c, (uint32_t)(int32_t)record_time(r.list, row_record(r), field)), 2, 1);
        text_at(c, out, r.list->times_at + TIME_ROW_SPOTS * r.row + 8 * field,
                record_colour(r.list, row_record(r)));
    }
    for (int mark = 0; mark < 2; mark++) {
        gaddr own = r.list->text + TEXT_MARKS + 4 * r.row + 2 * mark;
        gaddr spot = r.list->marks_at + 6 * mark;   /* font, x, y */
        *B(own) = (uint8_t)MARK[mark];
        text(c, r.list->marks_from ? r.list->marks_from[r.row][mark] : own, S16(spot), S16(spot + 2),
             S16(spot + 4) + ROW_HEIGHT * r.row, record_colour(r.list, row_record(r)));
    }
}

/* The row's points, eight digits. */
static void row_points(Cpu *c, Row r) {
    gaddr out = r.list->text + TEXT_POINTS + 12 * r.row;
    put_number(out, to_bcd(c, ((const SoloRecord *)guest_ptr(row_record_bytes(r)))->points), 8, 0);
    text_at(c, out, r.list->points_at + 8 * r.row, record_colour(r.list, row_record_bytes(r)));
}

static void row_name(Cpu *c, Row r) {
    gaddr out = r.list->text + TEXT_NAMES + 4 * r.row;
    name_text(c, out, row_record(r) + offsetof(SoloRecord, name));
    text(c, out, 1, S16(NAME_X + 2 * r.list->column), S16(NAME_Y + 2 * r.row),
         record_colour(r.list, row_record(r)));
}

/* The team page: the left list shows the first partner only, the right list both with an "&"
   between them. These take the colour the long way round: its index wraps as a byte. */
static void row_team_names(Cpu *c, Row r) {
    gaddr out = r.list->text + TEXT_NAMES + 8 * r.row;
    int x = S16(NAME_X + 2 * r.list->column), y = S16(TEAM_NAME_Y + 2 * r.row);
    name_text(c, out, row_record(r) + offsetof(TeamRecord, name[0]));
    gaddr colour_at = COLOURS - 2 + 2u * (uint8_t)(record_colour_index(r.list, row_record(r)) + 1);
    text(c, out, 1, x, y, S16(colour_at));
    if (r.list->column == 0) return;
    text(c, TEXT_AMPERSAND, 0, AMPERSAND_X, S16(NAME_Y + 2 * r.row) + AMPERSAND_Y_STEP, S16(colour_at));
    name_text(c, out + 4, row_record(r) + offsetof(TeamRecord, name[1]));
    text(c, out + 4, 1, x + PARTNER_X_STEP, y, S16(colour_at));
}

/* A list, a column of the screen at a time. */
static void list_draw(Cpu *c, const RankList *list, gaddr first_at) {
    Row r = { list, first_at, 0 };
    for (r.row = 0; r.row < ROWS; r.row++) row_wins(c, r);
    for (r.row = 0; r.row < ROWS; r.row++) row_time(c, r);
    if (!list->team) for (r.row = 0; r.row < ROWS; r.row++) row_points(c, r);
    for (r.row = 0; r.row < ROWS; r.row++) {
        if (list->team) row_team_names(c, r); else row_name(c, r);
    }
}

/* ---- the screen --------------------------------------------------------------------------- */

/* One page: its lists scrolled by either pad, then drawn, and the page's number. */
static void ranking_page(Cpu *c, int page, gaddr pad_1, gaddr pad_2, gaddr cursors) {
    static const FrameSlot *const FRAME[4] = { FRAME_PAGE_1, FRAME_PAGE_2, FRAME_PAGE_3, FRAME_PAGE_4 };
    gaddr first_at = cursors + CURSOR_FIRST_ROW + 2 * (uint32_t)page;
    cursor_move(c, f_088C3224, pad_1, first_at, LAST_FIRST_ROW);
    cursor_move(c, f_088C3224, pad_2, first_at, LAST_FIRST_ROW);
    frame_fill(c, FRAME[page]);
    list_draw(c, &LISTS[page][0], first_at);
    list_draw(c, &LISTS[page][1], first_at);
    text(c, TEXT_PAGE[page], 2, 0x130, 0xC0, 9);
}

/* (screen): the screen's frame. START on either pad sets the screen's step (+4) to 3 instead. */
SFA_FUNC(088C3F1C, survival_ranking) {
    gaddr screen = ARG(0);
    c->r[29] -= FRAME_SIZE;
    for (int k = 0; k < 10; k++) *W(c->r[29] + FRAME_SAVED + 4 * k) = c->r[SAVED_REGISTERS[k]];

    if (((*W(PAD_1 + PAD_PRESSED) | *W(PAD_2 + PAD_PRESSED)) & BUTTON_START) != 0) {
        *B(screen + 4) = 3;
        frame_leave(c);
        return;
    }
    text(c, TEXT_TITLE, 2, 0x18, 0x10, 0xB);
    text(c, TEXT_PRESS_EXIT, 1, 0x7A, 0xC0, 0xB);
    ARG(0) = 0; ARG(1) = 0xAA; ARG(2) = 0xC0;   /* the START button between the two words */
    f_0880A7B0(c);

    cursor_move(c, f_088C33DC, PAD_1, CURSORS + CURSOR_PAGE, LAST_PAGE);
    cursor_move(c, f_088C33DC, PAD_2, CURSORS + CURSOR_PAGE, LAST_PAGE);
    int page = S16(CURSORS + CURSOR_PAGE);
    if (page >= 0 && page <= LAST_PAGE) {
        if (page < 2) frame_fill(c, FRAME_PAGES_1_2);
        ranking_page(c, page, PAD_1, PAD_2, CURSORS);
    }
    frame_leave(c);
}

/* Not a function of the game's: the instruction after the branch that tells the first two pages
   from the last two (the test for the third page), which the program's analysis took for an entry of
   its own. Run from here, the PSP code goes on with whatever the registers hold: a0 as the page
   (anything under 3 is the third page, 3 the fourth), s3 and s0 as the pads, s6 as the cursors;
   and it leaves through the frame of a function it never entered. */
SFA_FUNC(088C4158, survival_ranking_from_4158) {
    int32_t page = (int32_t)ARG(0);
    if (page < 4) ranking_page(c, page < 3 ? 2 : 3, c->r[19], c->r[16], c->r[22]);
    frame_leave(c);
}


void f_0880AA74(Cpu *c);
void f_08819CFC(Cpu *c);
void f_08821424(Cpu *c);

/* (obj): when either pad word at 0x08E75BAC / 0x08E75BD8 has 0x100, the object's byte at `at`
   becomes 2 (a1 left 2 either way). */
static void on_button_100(Cpu *c, uint32_t at) {
    c->r[6] = *W(0x08E75BA0u + 12);
    c->r[5] = (c->r[6] | *W(0x08E75BA0u + 56)) & 0x100u;
    int pressed = c->r[5] != 0;
    c->r[5] = 2;
    if (pressed) *B(ARG(0) + at) = 2;
}

SFA_FUNC(088CBA6C, on_button_100_d) { on_button_100(c, 128); }

/* (obj): its +18 moves 4 on until it reaches 0x40, then 0x08821424 on it (0x20 frame). */
SFA_FUNC(088CBC84, obj_18_to_40_then_end) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S16(ARG(0) + 18);
    ARG(2) = 0x40;
    *W(c->r[29] + 16) = c->r[31];
    int there = ARG(1) == 0x40;
    ARG(1) += 4;
    if (!there) *H(ARG(0) + 18) = (uint16_t)ARG(1);
    f_08821424(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 0x0880AA74, its +4 (a half-word) one up, then 0x08819CFC (0x10 frame, s0 at +0). */
SFA_FUNC(088CBF98, fade_then_next_then_19cfc) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[31];
    c->r[16] = ARG(0);
    f_0880AA74(c);
    ARG(0) = *H(c->r[16] + 4) + 1u;
    *H(c->r[16] + 4) = (uint16_t)ARG(0);
    f_08819CFC(c);
    c->r[16] = *W(c->r[29]); c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}



void f_08821424(Cpu *c);

/* (obj): its +82 count one down; below zero its step goes one up; then 0x08821424 (0x20 frame). */
SFA_FUNC(088CBC44, count_82_next_step_then_end) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1u;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = *B(ARG(0) + 4) + 1u;
        *B(ARG(0) + 4) = (uint8_t)ARG(1);
    }
    f_08821424(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(088CBEA8, count_82_next_step_then_end_b) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1u;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = *B(ARG(0) + 4) + 1u;
        *B(ARG(0) + 4) = (uint8_t)ARG(1);
    }
    f_08821424(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its +18 moves 4 back until it reaches 0x114, then its step goes one up; then 0x08821424
   (0x20 frame). */
SFA_FUNC(088CBEE8, obj_slide_to_114) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S16(ARG(0) + 18);
    ARG(2) = 0x114;
    *W(c->r[29] + 16) = c->r[31];
    int there = ARG(1) == 0x114;
    ARG(1) -= 4;
    if (!there) *H(ARG(0) + 18) = (uint16_t)ARG(1);
    else {
        ARG(1) = *B(ARG(0) + 4) + 1u;
        *B(ARG(0) + 4) = (uint8_t)ARG(1);
    }
    f_08821424(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_08821F9C(Cpu *c);

/* (obj, rec): the rec's +150 cleared; the obj's step 3 and +6..+22 cleared, then 0x08821F9C (0x10 frame). */
SFA_FUNC(088CC55C, step_3_clear_then_1f9c) {
    c->r[29] -= 0x10;
    *B(ARG(1) + 150) = 0;
    c->r[5] = 3;
    *H(ARG(0) + 4) = 3;
    for (int o = 22; o >= 8; o -= 2) *H(ARG(0) + o) = 0;
    *W(c->r[29]) = c->r[31];
    *H(ARG(0) + 6) = 0;
    f_08821F9C(c);
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}



void f_0880A6CC(Cpu *c);
void f_0880AA74(Cpu *c);

/* (rec): its count at +18 one down (at zero +4 one up and 0x0880AA74), its frame at +20 one up (8 wraps to
 * 1), then 0x0880A6CC (0x08A00060, 2, 0x18, 0x70, the frame) (s0 kept, 0x30 frame). */
SFA_FUNC(088CC420, count_18_frame_20_a6cc) {
    c->r[29] -= 0x30;
    ARG(1) = (uint32_t)S16(ARG(0) + 18);
    *W(c->r[29] + 32) = c->r[16];
    ARG(1) -= 1;
    c->r[16] = ARG(0);
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    ARG(0) = (uint32_t)((int32_t)ARG(2) >> 16);
    *W(c->r[29] + 36) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = *H(c->r[16] + 4) + 1u;
        *H(c->r[16] + 4) = (uint16_t)ARG(0); f_0880AA74(c);
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 20);
    ARG(1) = 8;
    ARG(0) += 1;
    ARG(2) = ARG(0) << 16;
    *H(c->r[16] + 20) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)ARG(2) >> 16);
    if (ARG(0) == ARG(1)) {
        ARG(0) = 1;
        *H(c->r[16] + 20) = 1;
    }
    ARG(0) = 0x08A00000u;
    c->r[8] = (uint32_t)S16(c->r[16] + 20);
    ARG(1) = 2;
    ARG(2) = 0x18;
    ARG(3) = 0x70;
    ARG(0) += 0x60; f_0880A6CC(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}



void f_0882196C(Cpu *c);
void f_0889693C(Cpu *c);

/* (object): set up the pick portrait (+86 0xB, +164 1, look 7 at (-0xC0, 0x70) facing right, +82 8,
 * +12 -1, +13 0x18), 0x0889693C (character from +338 of the side's block 0x092E3EA0 / 0x092E4338, 0x15
 * for 0x25; its +386, +376) and 0x0882196C from the +386 table of 0x08A27A4C (+4) at 8 * the character
 * (s0..s2 and ra kept at +16). */
SFA_FUNC(088CBB2C, pick_portrait_setup) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(0x08E75910u + 53);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[18] = (ARG(1) & 1) ? 0x092E3EA0u : 0x092E4338u;
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    ARG(0) = (uint32_t)S8(c->r[18] + 376);
    *H(c->r[16] + 86) = 0xB;
    *W(c->r[16] + 148) = 0;
    *W(c->r[16] + 164) = 1;
    *H(c->r[16] + 38) = 0;
    *B(c->r[16] + 15) = 0;
    *B(c->r[16] + 14) = 0;
    *B(c->r[16] + 9) = 0;
    *H(c->r[16] + 18) = 0xFF40;
    *H(c->r[16] + 22) = 0x70;
    *H(c->r[16] + 82) = 8;
    *H(c->r[16] + 24) = 7;
    *B(c->r[16] + 12) = 0xFF;
    *B(c->r[16] + 11) = 1;
    *B(c->r[16] + 13) = 0x18;
    ARG(0) &= 0xFFFF;
    c->r[17] = (uint32_t)S8(c->r[18] + 338);
    if (c->r[17] == 0x25) c->r[17] = 0x15;
    ARG(2) = ARG(0);
    ARG(1) = (uint32_t)S8(c->r[18] + 386);
    ARG(3) = *B(c->r[16] + 13);
    ARG(0) = c->r[17];
    f_0889693C(c);
    ARG(1) = *W(((uint32_t)S8(c->r[18] + 386) << 2) + 0x08A27A4Cu + 4) + (c->r[17] << 3);
    ARG(0) = c->r[16]; f_0882196C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}



void f_0880AEA8(Cpu *c);
void f_088212F4(Cpu *c);
void f_08821424(Cpu *c);

/* The four select-cursor panels (looks 5..12, +3): by the look's entry of the jump table at
 * 0x08A00000 - back (cases at case0, 0x4C apart) the cursor half (+cur of 0x08B02E4C) through the
 * case's row table (0x08A3C0FC / 0x08A3C118 / 0x08A3C132 / 0x08A3C14A, by case % 4) picks the 16-byte
 * character entry of ents (0x08A07268, or 0x08A07628 for the third panel), whose byte at +off (off_lo for cases 0..3, off_hi for 4..7) indexes
 * the halves of 0x08A3C4A2 (+2) for +13; +84 the frame byte of the case's table (0x08A3C0D4 /
 * 0x08A3C0DE / 0x08A3C0E8 / 0x08A3C0F2) by the cursor. */
static void cursor_panel_look(Cpu *c, uint32_t cur, uint32_t back, uint32_t ents, uint32_t off_lo, uint32_t off_hi,
                              uint32_t case0, uint32_t jr_pc) {
    static const uint32_t rows[4] = { 0x08A3C0FCu, 0x08A3C118u, 0x08A3C132u, 0x08A3C14Au };
    static const uint32_t frames[4] = { 0x08A3C0D4u, 0x08A3C0DEu, 0x08A3C0E8u, 0x08A3C0F2u };
    c->r[5] = *B(ARG(0) + 3) - 5;
    c->r[6] = c->r[5] < 8u;
    c->r[8] = 0x08B00000u;
    if (c->r[6] == 0) return;
    c->r[8] = 0x08B02E4Cu;
    c->r[9] = c->r[5];
    c->r[7] = (uint32_t)S16(c->r[8] + cur);
    c->r[6] = ents;
    c->r[7] += c->r[7];
    c->r[9] <<= 2;
    c->r[1] = *W(0x08A00000u + c->r[9] - back);
    uint32_t t = c->r[1];
    c->r[5] = 0x08A3C4A2u;
    uint32_t d = t - case0;
    if (d % 0x4C != 0 || d / 0x4C >= 8) { rt_bad_jump(c, t, jr_pc); return; }
    uint32_t k = d / 0x4C;
    c->r[9] = rows[k & 3];
    c->r[7] = (uint32_t)S16(c->r[7] + c->r[9]) << 4;
    c->r[6] = c->r[7] + c->r[6];
    c->r[6] = (uint32_t)S8(c->r[6] + (k < 4 ? off_lo : off_hi));
    c->r[5] = c->r[6] + c->r[6] + c->r[5];
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] = 0x08A40000u;
    *B(ARG(0) + 13) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[8] + cur);
    c->r[6] = frames[k & 3];
    c->r[5] = *B(c->r[5] + c->r[6]) & 0xFF;
    *H(ARG(0) + 84) = (uint16_t)c->r[5];
}

/* (badge): the side's (by +53 of 0x08E75910) record's three ranks (+5.. + 1, 0x088212F4 each) into
 * 0x08B02E64.., the badge's look 0x1D / 0x1E / 0x1F by which of them is least, then set up (+4 on,
 * layer 7 at (0x200, 0xF8), 8 frames of 0x1D, +84 0xE8) and its text drawn (0x0880AEA8 (1, +116 of
 * 0x092D9E00 + 0x3A0, 0, 0x1D, 3)) (s0..s5 and ra kept at +32, 0x40 frame). */
SFA_FUNC(088CBD20, rank_badge_setup) {
    c->r[29] -= 0x40;
    ARG(1) = (uint32_t)S8(0x08E75910u + 53);
    *W(c->r[29] + 44) = c->r[19];
    c->r[19] = 0x08B00000u;
    *W(c->r[29] + 48) = c->r[20];
    *W(c->r[29] + 52) = c->r[21];
    c->r[21] = 0x1D;
    ARG(1) &= 1;
    c->r[20] = c->r[19] + 0x2E64;
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 36) = c->r[17];
    *W(c->r[29] + 40) = c->r[18];
    *W(c->r[29] + 56) = c->r[31];
    c->r[16] = ARG(0);
    ARG(0) = ARG(1) != 0 ? 0x092E3EA0u : 0x092E4338u;
    c->r[17] = *W(ARG(0) + 784);
    c->r[18] = 0;
    ARG(0) = c->r[17] + c->r[18];
    do {
        ARG(0) = *B(ARG(0) + 5) + 1;
        f_088212F4(c);
        ARG(0) = (c->r[18] << 2) + c->r[20];
        c->r[18] += 1;
        *W(ARG(0)) = c->r[2];
        c->r[18] &= 0xFFFF;
        ARG(0) = (int32_t)c->r[18] < 3;
        if (ARG(0) == 0) break;
        ARG(0) = c->r[17] + c->r[18];
    } while (1);
    c->r[19] = *W(c->r[19] + 11876);
    ARG(0) = *W(c->r[20] + 4);
    ARG(1) = *W(c->r[20] + 8);
    ARG(3) = c->r[19] < ARG(0);
    ARG(2) = *B(c->r[16] + 4);
    if (ARG(3) != 0) {
        ARG(0) = ARG(0) < ARG(1);
        ARG(0) = ARG(0) != 0 ? 0x1F : 0x1E;
        *B(c->r[16] + 13) = (uint8_t)ARG(0);
    } else {
        ARG(0) = c->r[19] < ARG(1);
        int least = ARG(0) != 0;
        ARG(0) = 0x1E;
        *B(c->r[16] + 13) = least ? 0x1E : (uint8_t)c->r[21];
    }
    ARG(0) = ARG(2) + 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *H(c->r[16] + 38) = 0;
    *B(c->r[16] + 15) = 0;
    *B(c->r[16] + 11) = 0;
    *B(c->r[16] + 9) = 0;
    *H(c->r[16] + 24) = 7;
    *B(c->r[16] + 14) = 0;
    *H(c->r[16] + 18) = 0x200;
    *H(c->r[16] + 22) = 0xF8;
    *B(c->r[16] + 12) = 0xFF;
    *H(c->r[16] + 82) = 8;
    *H(c->r[16] + 86) = (uint16_t)c->r[21];
    *W(c->r[16] + 148) = 3;
    *W(c->r[16] + 164) = 0;
    *H(c->r[16] + 84) = 0xE8;
    ARG(1) = *W(0x092D9E00u + 116) + 0x3A0;
    ARG(0) = 1; ARG(2) = 0; ARG(3) = 0x1D; c->r[8] = 3;
    f_0880AEA8(c);
    for (int k = 0; k < 6; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 56);
    c->r[29] += 0x40;
}

/* The first panel (cursor +4). */
SFA_FUNC(088C9F94, cursor_panel_look_a) { cursor_panel_look(c, 4, 160, 0x08A07268u, 169, 9, 0x088C9FDCu, 0x088C9FD4u); }

/* The second panel (cursor +6). */
SFA_FUNC(088CA240, cursor_panel_look_b) { cursor_panel_look(c, 6, 128, 0x08A07268u, 649, 329, 0x088CA288u, 0x088CA280u); }

/* The third panel (cursor +8). */
SFA_FUNC(088CA4EC, cursor_panel_look_c) { cursor_panel_look(c, 8, 96, 0x08A07628u, 10, 170, 0x088CA534u, 0x088CA52Cu); }

/* The fourth panel (cursor +10). */
SFA_FUNC(088CA798, cursor_panel_look_d) { cursor_panel_look(c, 10, 64, 0x08A07268u, 489, 809, 0x088CA7E0u, 0x088CA7D8u); }

/* (portrait, looks 21..30): cancel (0x100 of either pad at 0x08E75BA0) ends it (+4 2); on the select
 * page (+20 of 0x08B02E4C 2) placed by its half (looks 21..26 at 0x140, 27.. at 0x88) and, for rows
 * 0..3, its frame (+84, 0x08ACCC60 + 0x80) and facing (+11, 0x08ACCC8A) by the character under the
 * cursor (+8) in that row (0x08A3C0FC / 0x08A3C118 / 0x08A3C132 / 0x08A3C14A, the 16-byte entries of
 * 0x08A07628 + 160 * half); drawn by 0x08821424 (ra kept at +16). */
SFA_FUNC(088CB694, select_portrait_by_cursor) {
    static const uint32_t rows[4] = { 0x08A3C0FCu, 0x08A3C118u, 0x08A3C132u, 0x08A3C14Au };
    c->r[29] -= 0x20;
    ARG(1) = 0x08E75BA0u;
    ARG(2) = *W(ARG(1) + 12);
    ARG(1) = *W(ARG(1) + 56);
    ARG(1) = (ARG(2) | ARG(1)) & 0x100;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) {
        ARG(1) = 2;
        *B(ARG(0) + 4) = 2;
        c->r[31] = *W(c->r[29] + 16);
        c->r[29] += 0x20;
        return;
    }
    ARG(1) = 0x08B02E4Cu;
    ARG(3) = (uint32_t)S16(ARG(1) + 20);
    ARG(2) = 2;
    if (ARG(3) == ARG(2)) {
        ARG(3) = *B(ARG(0) + 3);
        if ((int32_t)ARG(3) < 27) {
            ARG(3) = (uint32_t)(int32_t)(int16_t)(ARG(3) - 21);
            *H(ARG(0) + 18) = 0x140;
            ARG(2) = 0;
        } else {
            ARG(3) = (uint32_t)(int32_t)(int16_t)(ARG(3) - 27);
            *H(ARG(0) + 18) = 0x88;
            ARG(2) = 1;
        }
        ARG(1) = (uint32_t)S16(ARG(1) + 8);
        int32_t k = (int32_t)ARG(3);
        if (k >= 0 && k <= 3) {
            uint32_t half = ARG(2) * 160;
            c->r[8] = ARG(1) + ARG(1) + rows[k];
            c->r[10] = ((uint32_t)S16(c->r[8]) << 4) + half + 0x08A07628u;
            c->r[10] = (uint32_t)S8(c->r[10] + 8);
            ARG(1) = *B(c->r[10] + 0x08ACCC60u) + 0x80;
            *H(ARG(0) + 84) = (uint16_t)ARG(1);
            ARG(1) = ((uint32_t)S16(c->r[8]) << 4) + half + 0x08A07628u;
            ARG(1) = (uint32_t)S8(ARG(1) + 8);
            ARG(1) = *B(ARG(1) + 0x08ACCC8Au);
            *B(ARG(0) + 11) = (uint8_t)ARG(1);
        }
        f_08821424(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



/* The four select portraits (looks 13..20, +3): as 0x088C9F94's panels (batch 477) but by the jump
 * table at 0x08A00000 + toff (cases at case0, 0x58 apart), the character entry's byte at +off picking
 * the frame (+84, 0x08ACCC60 + 0x80) and facing (+11, 0x08ACCC8A). */
static void select_portrait_look(Cpu *c, uint32_t cur, uint32_t toff, uint32_t ents, uint32_t off_lo,
                                 uint32_t off_hi, uint32_t case0, uint32_t jr_pc) {
    static const uint32_t rows[4] = { 0x08A3C0FCu, 0x08A3C118u, 0x08A3C132u, 0x08A3C14Au };
    c->r[5] = *B(ARG(0) + 3) - 13;
    c->r[6] = c->r[5] < 8u;
    c->r[9] = 0x08B00000u;
    if (c->r[6] == 0) return;
    c->r[9] = 0x08B02E4Cu;
    c->r[10] = c->r[5];
    c->r[8] = (uint32_t)S16(c->r[9] + cur);
    c->r[7] = ents;
    c->r[6] = 0x08ACCC60u;
    c->r[8] += c->r[8];
    c->r[10] <<= 2;
    c->r[1] = *W(0x08A00000u + c->r[10] + toff);
    uint32_t t = c->r[1];
    c->r[5] = 0x08ACCC8Au;
    uint32_t d = t - case0;
    if (d % 0x58 != 0 || d / 0x58 >= 8) { rt_bad_jump(c, t, jr_pc); return; }
    uint32_t k = d / 0x58, off = k < 4 ? off_lo : off_hi;
    c->r[10] = rows[k & 3];
    c->r[8] = ((uint32_t)S16(c->r[8] + c->r[10]) << 4) + c->r[7];
    c->r[8] = (uint32_t)S8(c->r[8] + off);
    c->r[6] = *B(c->r[8] + c->r[6]) + 0x80;
    *H(ARG(0) + 84) = (uint16_t)c->r[6];
    c->r[6] = (uint32_t)S16(c->r[9] + cur);
    c->r[6] = c->r[6] + c->r[6] + c->r[10];
    c->r[6] = ((uint32_t)S16(c->r[6]) << 4) + c->r[7];
    c->r[6] = (uint32_t)S8(c->r[6] + off);
    c->r[5] = *B(c->r[6] + c->r[5]);
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
}

/* The first portrait (cursor +4). */
SFA_FUNC(088CAA44, select_portrait_a) { select_portrait_look(c, 4, 0xFFFFFFE0u, 0x08A07268u, 168, 8, 0x088CAA94u, 0x088CAA8Cu); }

/* The second portrait (cursor +6). */
SFA_FUNC(088CAD58, select_portrait_b) { select_portrait_look(c, 6, 0, 0x08A07268u, 648, 328, 0x088CADA8u, 0x088CADA0u); }

/* The third portrait (cursor +8). */
SFA_FUNC(088CB06C, select_portrait_c) { select_portrait_look(c, 8, 32, 0x08A07628u, 9, 169, 0x088CB0BCu, 0x088CB0B4u); }

/* The fourth portrait (cursor +10). */
SFA_FUNC(088CB380, select_portrait_d) { select_portrait_look(c, 10, 64, 0x08A07268u, 488, 808, 0x088CB3D0u, 0x088CB3C8u); }



void f_0880B6CC(Cpu *c);
void f_08837690(Cpu *c);
void f_08886E18(Cpu *c);
void f_08887AFC(Cpu *c);

/* A screen's frame: its page handler (the table at tab by the screen's +off) called, then the four
 * shared passes. */
static void screen_frame(Cpu *c, uint32_t off, uint32_t tab, uint32_t back, void (*p1)(Cpu *), uint32_t b1,
                         void (*p2)(Cpu *), uint32_t b2, void (*p3)(Cpu *), uint32_t b3, uint32_t b4) {
    c->r[29] -= 0x20;
    c->r[6] = *H(ARG(0) + off) << 2;
    c->r[7] = tab;
    c->r[6] = *W(c->r[6] + c->r[7]);
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = back; rt_call_indirect(c, c->r[6]);
    c->r[31] = b1; p1(c);
    c->r[31] = b2; p2(c);
    c->r[31] = b3; p3(c);
    c->r[31] = b4; f_0880B6CC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (screen): the select screen's frame by its page (+4, handlers at 0x08A3C620). */
SFA_FUNC(088CBF44, select_frame) {
    screen_frame(c, 4, 0x08A3C620u, 0x088CBF6Cu, f_08887AFC, 0x088CBF74u, f_08837690, 0x088CBF7Cu,
                 f_08886E18, 0x088CBF84u, 0x088CBF8Cu);
}



void f_0880A6CC(Cpu *c);
void f_0880ABD4(Cpu *c);
void f_08814384(Cpu *c);

/* (screen): without +93 0x08814384, the page (+4) on and 0x0880ABD4; with it the blink count (+20,
 * 1..7) on and the 0x08A00060 message drawn at (2, 0x18, 0x70, count). */
SFA_FUNC(088CC4B0, blink_message) {
    c->r[29] -= 0x30;
    ARG(1) = (uint32_t)S8(ARG(0) + 93);
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 36) = c->r[31];
    c->r[16] = ARG(0);
    if (ARG(1) == 0) {
        f_08814384(c);
        ARG(0) = *H(c->r[16] + 4);
        *H(c->r[16] + 6) = 0;
        ARG(0) += 1;
        *H(c->r[16] + 4) = (uint16_t)ARG(0);
        f_0880ABD4(c);
    } else {
        ARG(0) = (uint32_t)S16(c->r[16] + 20) + 1;
        ARG(1) = 8;
        ARG(2) = ARG(0) << 16;
        *H(c->r[16] + 20) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)ARG(2) >> 16);
        int wrap = ARG(0) == ARG(1);
        ARG(0) = 0x08A00000u;
        if (wrap) {
            ARG(0) = 1;
            *H(c->r[16] + 20) = (uint16_t)ARG(0);
            ARG(0) = 0x08A00000u;
        }
        c->r[8] = (uint32_t)S16(c->r[16] + 20);
        ARG(1) = 2; ARG(2) = 0x18; ARG(3) = 0x70;
        ARG(0) += 0x60; f_0880A6CC(c);
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}



void f_08809BE4(Cpu *c);
void f_0880ABD4(Cpu *c);
void f_0880AEA8(Cpu *c);
void f_0881A614(Cpu *c);
void f_08821F9C(Cpu *c);
void f_08822934(Cpu *c);
void f_08823304(Cpu *c);
void f_089E0B64(Cpu *c);

/* (screen): its fade (+12, +14) stepped down (by 16 / 13, held at 0) and applied through 0x089E0B64;
 * returns whether a fade was running (0 to start with). */
static void fade_down(Cpu *c, uint32_t s, uint32_t bf) {
    ARG(0) = (uint32_t)S16(s + 12);
    if (ARG(0) == 0) return;
    ARG(0) += 0xFFFFFFF0u;
    c->r[5] = (uint32_t)S16(s + 14);
    *H(s + 12) = (uint16_t)ARG(0);
    c->r[5] += 0xFFFFFFF3u;
    ARG(0) = (uint32_t)S16(s + 12);
    *H(s + 14) = (uint16_t)c->r[5];
    if ((int32_t)ARG(0) < 0) {
        *H(s + 12) = 0;
        *H(s + 14) = 0;
        ARG(0) = (uint32_t)S16(s + 12);
    }
    c->r[5] = (uint32_t)S16(s + 14);
    c->r[6] = 0x01000000u;
    c->r[7] = c->r[5] << 16;
    c->r[8] = c->r[5] << 8;
    c->r[7] += c->r[8];
    ARG(0) -= c->r[6];
    c->r[5] = c->r[7] + c->r[5];
    c->r[6] = c->r[5] - c->r[6];
    c->r[5] = ARG(0); c->r[31] = bf; f_089E0B64(c);
}

/* (screen): the fade stepped; unless +93 is set 0x0880ABD4, the page (+4) on with the fade cleared,
 * 0x08823304, 0x08822934 and 0x0880AEA8 (1, 0x092D9E74, 0, 0, 0x1D); then 0x0881A614. */
SFA_FUNC(088CC19C, fade_then_page) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 36) = c->r[31];
    fade_down(c, c->r[16], 0x088CC204u);
    ARG(0) = (uint32_t)S8(c->r[16] + 93);
    if (ARG(0) == 0) {
        f_0880ABD4(c);
        ARG(0) = *H(c->r[16] + 4);
        *H(c->r[16] + 12) = 0;
        ARG(0) += 1;
        *H(c->r[16] + 4) = (uint16_t)ARG(0);
        *H(c->r[16] + 14) = 0;
        f_08823304(c);
        f_08822934(c);
        ARG(0) = 0x092D9E00u;
        ARG(1) = *W(ARG(0) + 116);
        ARG(0) = 1; ARG(2) = 0; ARG(3) = 0;
        c->r[8] = 0x1D; f_0880AEA8(c);
    }
    f_0881A614(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (screen, slot): the fade stepped; unless +93 is set 0x08809BE4 (60), the slot's +84 cleared, the
 * page (+4) on with +18 180, 0x08821F9C, a full 0x089E0B64 fade and 0x0880ABD4. */
SFA_FUNC(088CC354, fade_then_page_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(1);
    fade_down(c, c->r[17], 0x088CC3C4u);
    ARG(0) = (uint32_t)S8(c->r[17] + 93);
    if (ARG(0) == 0) {
        ARG(0) = 0x3C; f_08809BE4(c);
        *B(c->r[16] + 84) = 0;
        ARG(0) = *H(c->r[17] + 4);
        ARG(1) = 0xB4;
        ARG(0) += 1;
        *H(c->r[17] + 4) = (uint16_t)ARG(0);
        *H(c->r[17] + 18) = (uint16_t)ARG(1);
        f_08821F9C(c);
        ARG(0) = 0xFF000000u;
        ARG(1) = ARG(0);
        ARG(2) = ARG(0); f_089E0B64(c);
        f_0880ABD4(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_088CBA6C(Cpu *c);

/* (obj): the step (+128) on, flags and colours set (+36..+51 rows 0xA0/0x90/0x70/0x50), +12/+24 from
 * the 0x08A3C590/0x08A3C5A0 tables by +92, +14 0xA0, +26 30; then 0x088CBA6C. */
SFA_FUNC(088CB998, panel_colours_init) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 128) + 1;
    ARG(2) = 1;
    *B(ARG(0) + 128) = (uint8_t)ARG(1);
    ARG(1) = 7;
    *B(ARG(0) + 93) = (uint8_t)ARG(2);
    *B(ARG(0) + 55) = (uint8_t)ARG(1);
    *B(ARG(0) + 3) = 0;
    *B(ARG(0) + 56) = (uint8_t)ARG(2);
    ARG(1) = 0xA0;
    *B(ARG(0) + 2) = 0;
    *B(ARG(0) + 136) = (uint8_t)ARG(1);
    *B(ARG(0) + 54) = 0;
    *B(ARG(0) + 88) = 0;
    *W(ARG(0) + 4) = 0;
    *W(ARG(0) + 8) = 0;
    *B(ARG(0) + 36) = (uint8_t)ARG(1);
    *B(ARG(0) + 42) = (uint8_t)ARG(1);
    ARG(2) = 0x90;
    *B(ARG(0) + 48) = (uint8_t)ARG(1);
    *B(ARG(0) + 37) = (uint8_t)ARG(2);
    *B(ARG(0) + 43) = (uint8_t)ARG(2);
    ARG(1) = 0x70;
    *B(ARG(0) + 49) = (uint8_t)ARG(2);
    *B(ARG(0) + 38) = (uint8_t)ARG(1);
    *B(ARG(0) + 44) = (uint8_t)ARG(1);
    *B(ARG(0) + 50) = (uint8_t)ARG(1);
    ARG(2) = 0x50;
    ARG(1) = *B(ARG(0) + 92);
    *B(ARG(0) + 39) = (uint8_t)ARG(2);
    *B(ARG(0) + 45) = (uint8_t)ARG(2);
    *B(ARG(0) + 51) = (uint8_t)ARG(2);
    ARG(1) += ARG(1);
    ARG(2) = ARG(1) + 0x08A3C590u;
    ARG(2) = *H(ARG(2));
    ARG(3) = 0x08A40000u;
    *H(ARG(0) + 12) = (uint16_t)ARG(2);
    ARG(2) = 0x08A3C5A0u;
    ARG(1) += ARG(2);
    ARG(1) = *H(ARG(1));
    ARG(2) = 0xA0;
    *H(ARG(0) + 24) = (uint16_t)ARG(1);
    ARG(1) = 0x1E;
    *H(ARG(0) + 14) = (uint16_t)ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 26) = (uint16_t)ARG(1); f_088CBA6C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_08809BE4(Cpu *c);
void f_0880AA74(Cpu *c);
void f_0881A614(Cpu *c);
void f_0883B800(Cpu *c);

/* The 088CC09C confirm: the step (+4) on, 0x0880AA74, 0x08809BE4 (0x3C), +12 0xFF, +14 0xCC and on
 * 0x0883B800 (a, b) the step 6 with +6/+8 cleared. */
static void confirm_b800(Cpu *c, uint32_t ra) {
    ARG(0) = *H(c->r[17] + 4) + 1;
    *H(c->r[17] + 4) = (uint16_t)ARG(0); c->r[31] = ra; f_0880AA74(c);
    ARG(0) = 0x3C; c->r[31] = ra + 8; f_08809BE4(c);
    ARG(0) = 0xFF;
    c->r[5] = 0xCC;
    *H(c->r[17] + 12) = (uint16_t)ARG(0);
    *H(c->r[17] + 14) = (uint16_t)c->r[5];
    ARG(0) = c->r[17];
    c->r[5] = c->r[16]; c->r[31] = ra + 0x24; f_0883B800(c);
    int ok = c->r[2] != 0;
    ARG(0) = 6;
    if (ok) {
        *H(c->r[17] + 4) = (uint16_t)ARG(0);
        *H(c->r[17] + 6) = 0;
        *H(c->r[17] + 8) = 0;
    }
}

/* (a, b): a's +18 wait, or once it runs out a button press (0x08E75BAC/0x08E75BD8 bits 0x8080),
 * confirms; always 0x0881A614. */
SFA_FUNC(088CC09C, wait_or_press_b800) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 18) - 1;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    ARG(3) = ARG(2) << 16;
    *H(ARG(0) + 18) = (uint16_t)ARG(2);
    ARG(0) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(1);
    if ((int32_t)ARG(0) < 0) confirm_b800(c, 0x088CC0DCu);
    else {
        ARG(0) = 0x08E75BA0u;
        ARG(1) = *W(ARG(0) + 12);
        ARG(0) = *W(ARG(0) + 56);
        ARG(0) = (ARG(1) | ARG(0)) & 0x8080;
        if (ARG(0) != 0) confirm_b800(c, 0x088CC148u);
    }
    f_0881A614(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_0883A754(Cpu *c);

/* A call to fn in a fresh frame of `size` bytes keeping ra at `at`. */
static void framed_call(Cpu *c, uint32_t size, uint32_t at, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= size;
    *W(c->r[29] + at) = c->r[31];
    c->r[31] = back; fn(c);
    c->r[31] = *W(c->r[29] + at);
    c->r[29] += size;
}

SFA_FUNC(088CC540, call_3a754) { framed_call(c, 0x20, 16, f_0883A754, 0x088CC550u); }



void f_0880A39C(Cpu *c);
void f_0880ABD4(Cpu *c);
void f_08814670(Cpu *c);
void f_088148A4(Cpu *c);
void f_0881584C(Cpu *c);
void f_08819CFC(Cpu *c);
void f_0881A614(Cpu *c);
void f_08821F58(Cpu *c);
void f_08822EAC(Cpu *c);
void f_0887C6E4(Cpu *c);
void f_088D2AC0(Cpu *c);
void f_089E0B64(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (m): the ending screen's start unless its +93 is set (then 0x08819CFC): the page +4 on
 * (0x0880A39C with it), 0x08821F58, the 0x089E0B64 fade (0xFF0000FF, 0xFF0000FF, 0xFFCCCCCC),
 * 0x08814670, 0x088148A4, the 0x092E88A0 window at (0x140, -0x10), 0x0881A614, the 0x0887C6E4
 * music 0x102, 0x08822EAC (0x8E, 0 / 1), 0x088D2AC0, 0x0880ABD4, +18 0x1D4C and 0x0881584C. */
SFA_FUNC(088CBFCC, ending_screen_start) {
    c->r[5] = (uint32_t)S8(ARG(0) + 93);
    uint32_t m = frame_x_in(c);
    if (c->r[5] != 0) { f_08819CFC(c); frame_x_out(c); return; }
    ARG(0) = *H(m + 4) + 1;
    *H(m + 4) = (uint16_t)ARG(0);
    f_0880A39C(c);
    f_08821F58(c);
    ARG(0) = 0xFF0000FFu; c->r[5] = 0xFF0000FFu; c->r[6] = 0xFFCCCCCCu;
    f_089E0B64(c);
    f_08814670(c);
    f_088148A4(c);
    c->r[5] = 0x092E88A0u;
    ARG(0) = 0x140;
    c->r[6] = 0xFFFFFFF0u;
    *H(c->r[5] + 18) = 0x140;
    *H(c->r[5] + 22) = 0xFFF0;
    f_0881A614(c);
    ARG(0) = 0x102; f_0887C6E4(c);
    ARG(0) = 0x8E; c->r[5] = 0; f_08822EAC(c);
    ARG(0) = 0x8E; c->r[5] = 1; f_08822EAC(c);
    f_088D2AC0(c);
    f_0880ABD4(c);
    ARG(0) = 0x1D4C;
    *H(m + 18) = 0x1D4C;
    f_0881584C(c);
    frame_x_out(c);
}



void f_0880A39C(Cpu *c);
void f_08814574(Cpu *c);
void f_08817834(Cpu *c);
void f_08821FEC(Cpu *c);
void f_08823304(Cpu *c);
void f_08827910(Cpu *c);
void f_0883C730(Cpu *c);
void f_0883C880(Cpu *c);
void f_089E0B64(Cpu *c);

/* (s, round): the game-over prompt: 0x08817834 (1, 0), the 0x092E88A0 +123 flag cleared, the
 * prompt screen 0x0883C730 (2), the continue prompt, and the scene's +4 on. A 0x20 frame
 * keeping s0 / s1. */
SFA_FUNC(088CC270, game_over_prompt) {
    c->r[29] -= 0x20;
    uint32_t sp = c->r[29];
    *W(sp + 20) = c->r[17];
    uint32_t s = ARG(0), round = c->r[5];
    c->r[17] = s;
    *W(sp + 16) = c->r[16];
    c->r[16] = round;
    *W(sp + 24) = c->r[31];
    ARG(0) = 1; c->r[5] = 0; f_08817834(c);
    *B(0x092E88A0u + 123) = 0;
    ARG(0) = 2; f_0883C730(c);
    ARG(0) = s; c->r[5] = round; f_0883C880(c);
    ARG(0) = (uint32_t)*H(s + 4) + 1;
    *H(s + 4) = (uint16_t)ARG(0);
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[31] = *W(sp + 24);
    c->r[29] += 0x20;
}

/* (s, round): unless +93, the continue prompt; once done the screen goes from black and the
 * round closes (0x0880A39C, 0x08821FEC, 0x08823304, 0x08814574, then 0x08827910). A 0x20
 * frame keeping s0 / s1. */
SFA_FUNC(088CC2D4, game_over_close) {
    c->r[29] -= 0x20;
    uint32_t sp = c->r[29];
    uint32_t s = ARG(0), round = c->r[5];
    c->r[6] = (uint32_t)S8(s + 93);
    *W(sp + 20) = c->r[17];
    c->r[17] = s;
    *W(sp + 16) = c->r[16];
    *W(sp + 24) = c->r[31];
    c->r[16] = round;
    if (c->r[6] == 0) {
        ARG(0) = s; c->r[5] = round; f_0883C880(c);
        ARG(0) = 0xFF000000u;
        if (c->r[2] != 0) {
            c->r[5] = 0xFF000000u; c->r[6] = 0xFF000000u;
            f_089E0B64(c);
            f_0880A39C(c);
            f_08821FEC(c);
            f_08823304(c);
            f_08814574(c);
            ARG(0) = s; c->r[5] = round; f_08827910(c);
        }
    }
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[31] = *W(sp + 24);
    c->r[29] += 0x20;
}


#include "step.h"

SFA_FUNC(088CB930, step_088CB930) { run_step(c, *B(ARG(0) + 92), 0x08A3C5B0u, 5, 0x088CB958u); }

SFA_FUNC(088CB964, step_088CB964) { run_step(c, *B(ARG(0) + 128), 0x08A3C5D8u, 5, 0x088CB98Cu); }

SFA_FUNC(088CBAC4, step_088CBAC4) { run_step(c, *B(ARG(0) + 3), 0x08A3C5E8u, 5, 0x088CBAECu); }

SFA_FUNC(088CBAF8, step_088CBAF8) { run_step(c, *B(ARG(0) + 4), 0x08A3C5F0u, 5, 0x088CBB20u); }

SFA_FUNC(088CBCEC, step_088CBCEC) { run_step(c, *B(ARG(0) + 4), 0x08A3C604u, 5, 0x088CBD14u); }

