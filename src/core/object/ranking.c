/* The attract mode's ranking screen (after the third demo): its start.
 *
 * The rankings are in the system data at 0x08A05AA8: eight tables of 38 records (0x2F8 bytes each),
 * 0x14 bytes a record: +0 the score (or wins), +4 the name (three letters), +8 the character, +9 its
 * colour, +14 the table's kind (0 - 2 X-, A-, V-ISM scores, 3 - 5 their VS wins), +15 a new record.
 * Tables 0 - 5 are those kinds; 6 and 7 are the entries' (I-ISM) score and VS wins: the record writer
 * (0x08892A98) puts an entry's run there (kind 2 and 5 in its records, V-ISM's look), but the attract
 * mode only shows tables 0 - 2 (0x09358400, the attract cycle, title.c).
 *
 * 0x088BC164 (the screen's step, a0 the task): the table of the attract cycle becomes the screen's
 * (0x09525DE8), the fill and the objects reset, the background layer 0x092E8800 set, and the palettes
 * loaded: the first place's portrait (its character's 0x80 colours from 0x09336B80 by its colour +9;
 * for characters 0x14, 0x1C and 0x29 sixteen more from 0x09337240) and the screen's own five, by the
 * kind's ISM (+14 % 3: X, A, V), from 0x09335A00 on. Wrapped by extensions/i_ism_display.c, which gives an I-ISM
 * table its own look.
 */
#include "../decomp.h"
#include "../frames.h"

#include "../guest_mem.h"

void f_0880A39C(Cpu *c);   /* 0x2800 bytes at 0x092DCA40 set to 0xFF */
void f_08821FEC(Cpu *c);   /* the object lists reset */
void f_089E11C8(Cpu *c);   /* (to, from, count): colours copied */
void f_0881CE4C(Cpu *c);   /* the screen's backdrop (a0, a1) */
void f_0887C6E4(Cpu *c);   /* a sound */

#define CYCLE        0x09358400u   /* s8: the attract cycle */
#define TABLES       0x08A05AA8u
#define TABLE_SIZE   0x2F8u
#define SCREEN_TABLE 0x09525DE8u   /* the table shown */
#define PALETTES     0x092DF980u   /* 16 colours (u16) each */
#define PALETTES_DIRTY 0x092E0980u
#define LAYER        0x092E8800u
#define PORTRAITS    0x09336B80u   /* 0x80 colours by colour */
#define PORTRAITS_2  0x09337240u   /* 16 more for characters 0x14, 0x1C, 0x29 */
#define SCREEN_COLS  0x09335A00u

static void colours(Cpu *c, gaddr to, gaddr from, uint32_t n) { CALL3(f_089E11C8, to, from, n); }

static void ranking_start(Cpu *c, gaddr task) {
    *H(task + 4) = (uint16_t)(*H(task + 4) + 1);
    gaddr t = TABLES + (uint32_t)(int32_t)S8(CYCLE) * TABLE_SIZE;
    *W(SCREEN_TABLE) = t;
    ARG(0) = t;   /* left in a0 as the original leaves it */
    f_0880A39C(c);
    f_08821FEC(c);
    *H(LAYER + 18) = 0;
    *H(LAYER + 22) = 0x16;
    *W(LAYER + 132) = 0x8000;
    *W(LAYER + 136) = 0x20000;
    gaddr first = *W(SCREEN_TABLE);
    colours(c, PALETTES, PORTRAITS + ((uint32_t)(int32_t)S8(first + 9) << 8), 0x80);
    colours(c, PALETTES + 0x1A0, 0x09337180u + ((uint32_t)(int32_t)S8(*W(SCREEN_TABLE) + 9) << 5), 0x10);
    colours(c, PALETTES + 0x2E0, 0x09336B60u, 0x10);
    colours(c, PALETTES + 0x2A0, 0x09335B80u, 0x10);
    int8_t ch = S8(*W(SCREEN_TABLE) + 8);
    if (ch == 0x1C || ch == 0x14 || ch == 0x29)
        colours(c, PALETTES + 0x2C0, PORTRAITS_2 + ((uint32_t)(int32_t)S8(*W(SCREEN_TABLE) + 9) << 5), 0x10);
    DIV(c, (uint32_t)(int32_t)S8(*W(SCREEN_TABLE) + 14), 3);
    int32_t ism = (int32_t)c->hi;
    if (ism == 0) {
        colours(c, PALETTES + 0x100, SCREEN_COLS + 0xC0, 0x10);
        colours(c, PALETTES + 0x120, SCREEN_COLS, 0x10);
        colours(c, PALETTES + 0x140, SCREEN_COLS + 0xE0, 0x10);
        colours(c, PALETTES + 0x160, SCREEN_COLS + 0x20, 0x20);
        colours(c, PALETTES + 0x280, SCREEN_COLS + 0x120, 0x10);
    } else if (ism == 1) {
        colours(c, PALETTES + 0x100, SCREEN_COLS, 0x10);
        colours(c, PALETTES + 0x120, SCREEN_COLS + 0x60, 0x10);
        colours(c, PALETTES + 0x140, SCREEN_COLS + 0x20, 0x10);
        colours(c, PALETTES + 0x160, SCREEN_COLS + 0x80, 0x20);
        colours(c, PALETTES + 0x280, SCREEN_COLS + 0x140, 0x10);
    } else if (ism == 2) {
        colours(c, PALETTES + 0x100, SCREEN_COLS + 0x60, 0x10);
        colours(c, PALETTES + 0x120, SCREEN_COLS + 0xC0, 0x10);
        colours(c, PALETTES + 0x140, SCREEN_COLS + 0x80, 0x10);
        colours(c, PALETTES + 0x160, SCREEN_COLS + 0xE0, 0x20);
        colours(c, PALETTES + 0x280, SCREEN_COLS + 0x160, 0x10);
    }
    *W(PALETTES_DIRTY) = 1;
    CALL2(f_0881CE4C, 0, 1);
    CALL1(f_0887C6E4, 0x107);
}

SFA_FUNC_WRAPPED(088BC164, ranking_start_step, i_ism_display_ranking_start) {
    gaddr task = ARG(0);
    gaddr s16 = get_s(c, 0), s17 = get_s(c, 1), s18 = get_s(c, 2);
    c->r[29] -= 0x20;
    ranking_start(c, task);
    c->r[29] += 0x20;
    set_s(c, 0, s16); set_s(c, 1, s17); set_s(c, 2, s18);
}

/* ---- a finished run's place in the rankings ----------------------------------------------------- */

void f_088932A4(Cpu *c); void f_08892D6C(Cpu *c); void f_08891FE8(Cpu *c); void f_08892020(Cpu *c);
void f_088924E8(Cpu *c);

#ifndef GAME
#define GAME           0x08E75910u
#endif
#ifndef BATTLE
#define BATTLE         0x092E1228u
#endif

#define R_RUNS         341           /* s8 */
#define R_NAME         457           /* three bytes */
#define R_CHARACTER    448           /* s8 */
#define R_PLACE_A      460           /* s8: 0x27 when not placed */
#define R_PLACE_B      461
#define R_PLACE        462
#define R_TEN_PLACE    474           /* s8: below 0 when not in the ten best */
#define RANKED_SIZE    39

/* (entry): a finished run's ranking. The runs counted, the name "00-", +346 = 0x258, +348 = 0xF000,
   +350 = 0x960, and the characters 0x25 and 0x13 count as 0x15 and 0x11. In the first kind (BATTLE +
   79) it goes into one of the two 39-place rankings (0x088932A4 in mode 0x12, else 0x08892D6C; the
   other's place is 0x27): placed in neither 0x08891FE8, else the better place kept and 0x08892020
   (1). In the other kinds among the ten best, then 0x08891FE8 or 0x08892020 (1) by whether it got
   in. */
SFA_FUNC(08891E24, run_ranking) {
    gaddr entry = ARG(0);
    *B(entry + 463) = 0;
    *B(entry + R_RUNS) = (uint8_t)(S8(entry + R_RUNS) + 1);
    *B(entry + 456) = 0;
    *B(entry + R_NAME) = 0x30; *B(entry + R_NAME + 1) = 0x30; *B(entry + R_NAME + 2) = 0x2D;
    *H(entry + 350) = 0x960; *H(entry + 346) = 0x258; *H(entry + 348) = 0xF000;
    *B(entry + R_TEN_PLACE) = 0;
    if (S8(entry + R_CHARACTER) == 0x25) *B(entry + R_CHARACTER) = 0x15;
    if (S8(entry + R_CHARACTER) == 0x13) *B(entry + R_CHARACTER) = 0x11;
    ARG(0) = entry;
    if (S8(BATTLE + 79) != 0) {
        f_088924E8(c);
        ARG(0) = entry;
        if (S8(entry + R_TEN_PLACE) < 0) f_08891FE8(c);
        else { ARG(1) = 1; f_08892020(c); }
        return;
    }
    if (S8(GAME + 114) == 0x12) { f_088932A4(c); *B(entry + R_PLACE_A) = 0x27; }
    else { f_08892D6C(c); *B(entry + R_PLACE_B) = 0x27; }
    int32_t b = S8(entry + R_PLACE_B), a = S8(entry + R_PLACE_A);
    ARG(0) = entry;
    if (a >= RANKED_SIZE && b >= RANKED_SIZE) { f_08891FE8(c); return; }
    *B(entry + R_PLACE) = (uint8_t)(b < a ? b : a);
    ARG(1) = 1; f_08892020(c);
}

/* ---- entering a name for the rankings ---- */

#include "../select/slot_tables.h"

#define R_SIDE         337           /* s8: the pad it reads */
#define R_ENTRY_WAIT   346           /* s16: frames left to enter the name */
#define R_REPEAT       349           /* u8: grows by 16 while held, the letter changes when it wraps */
#define R_LETTERS      456           /* four bytes: the letters, then the end */
#define R_LAST         459
#define R_CURSOR       463           /* s8 */
#define LETTER_END     0x2F          /* "end": fills the rest */
#define LETTER_BACK    0x2E          /* "back": deletes the last letter */
#define LETTER_BLANK   0x2D

/* (fighter): a step of name entry by its side's pad. Nothing held: the repeat count 0xF0. Otherwise the
   count grows by 16 and, when it wraps, the letter at the cursor changes: a button enters it ("end"
   fills the rest with blanks; "back" deletes; at the third letter the next becomes "end"), up / down
   step through the letters ("end" / "back" / the first at the ends). */
SFA_FUNC(0889229C, name_entry_step) {
    gaddr fighter = ARG(0);
    gaddr pad = pad_at(S8(fighter + R_SIDE) != 0 ? 1 : 0);
    uint32_t held = *W(pad + 4) & 0xFFFF, pressed = *W(pad + 12) & 0xFFFF;
    if (held == 0) { *B(fighter + R_REPEAT) = 0xF0; return; }
    uint8_t repeat = (uint8_t)(*B(fighter + R_REPEAT) + 0x10);
    *H(fighter + R_ENTRY_WAIT) = 0x258;
    *B(fighter + R_REPEAT) = repeat;
    if (repeat >= 16) return;
    int32_t cursor = S8(fighter + R_CURSOR);
    gaddr at = fighter + R_LETTERS + (uint32_t)cursor;
    int32_t letter = S8(at);
    if ((pressed & 0x3F0) != 0) {
        if (letter == LETTER_END) {
            do {
                *B(at++) = LETTER_BLANK;
                *B(fighter + R_CURSOR) = (uint8_t)(S8(fighter + R_CURSOR) + 1);
            } while (S8(fighter + R_CURSOR) != 4);
            *B(fighter + R_LAST) = LETTER_BLANK;
        } else if (letter == LETTER_BACK) {
            uint8_t put = cursor == 3 ? LETTER_BLANK : 0x30;
            *B(fighter + R_CURSOR) = (uint8_t)(cursor - 1);
            if ((int8_t)(cursor - 1) < 0) { *B(fighter + R_CURSOR) = 0; put = LETTER_BACK; }
            *B(at) = put;
        } else {
            *B(at + 1) = (uint8_t)letter;
            *B(fighter + R_CURSOR) = (uint8_t)(S8(fighter + R_CURSOR) + 1);
            if (S8(fighter + R_CURSOR) == 3) *B(at + 1) = LETTER_END;
        }
        return;
    }
    int8_t put = (int8_t)letter;
    if (held & 2) {
        put = (int8_t)(letter - 1);
        if (put < 0) put = LETTER_END;
        else if (cursor == 3 && put < LETTER_BACK) put = LETTER_END;
    } else if (held & 1) {
        put = (int8_t)(letter + 1);
        if (put >= 0x30) put = cursor != 3 ? 0 : LETTER_BACK;
    }
    *B(at) = (uint8_t)put;
}

/* ---- a score put into the rankings ---- */

#define R_COLOUR       449           /* s8 */
#define R_ISM          450           /* s8: -1 - 2 */
#define R_LEVEL        451           /* s8 */
#define R_SCORE        452           /* a word */
#define R_ENTRY        784           /* its saved entry, or 0 */
#define RECORD_SIZE    0x14u
#define RECORDS        38
#define ENTRIES_TABLE  6             /* the entries' scores */
#define REC_NAME       4             /* four bytes */
#define REC_CHARACTER  8
#define REC_COLOUR     9
#define REC_ISM        10
#define REC_LEVEL      12            /* s16, BCD */
#define REC_PLACE      15
#define NOT_PLACED     0x27

void f_088212F4(Cpu *c);   /* (n): in BCD */

/* Chun-Li and Sodom count as their X versions. */
static int same_character(int32_t a, int32_t b) {
    return a == b || (a == 4 && b == 0x12) || (a == 0x12 && b == 4) || (a == 6 && b == 0x14) || (a == 0x14 && b == 6);
}
static uint32_t bcd(Cpu *c, uint32_t n) { ARG(0) = n; f_088212F4(c); return RESULT; }

/* (fighter): its score (BCD) into its ISM's ranking (the entries' table for an entry), 38 records: a
   record of the same character already scoring more keeps it out; otherwise it goes in above the lower
   scores as "CAP" with its character, colour, ISM and level, replacing its character's old record.
   +460 its place + 2 (the record's +15 too), and the other player's place moved down past it, or
   "not placed" for the same character and ISM. */
SFA_FUNC(08892D6C, ranking_insert) {
    gaddr fighter = ARG(0);
    gaddr table = TABLES + TABLE_SIZE * (uint32_t)(S8(fighter + R_ISM) + 1);
    int32_t character = S8(fighter + R_CHARACTER);
    gaddr entry = *W(fighter + R_ENTRY);
    uint32_t score = *W(fighter + R_SCORE);
    if (entry != 0 && S8(entry) != 0) table = TABLES + TABLE_SIZE * ENTRIES_TABLE;
    /* the character's own record, from the last up (none: one before the first) */
    int16_t place = RECORDS - 1;
    gaddr at = table + (RECORDS - 1) * RECORD_SIZE;
    while (!same_character(character, S8(at + REC_CHARACTER))) {
        int16_t was = place;
        place--; at -= RECORD_SIZE;
        if (was == 0) { place = RECORDS; break; }
    }
    uint32_t value = bcd(c, score);
    if ((int32_t)value < (int32_t)*W(at)) { at = table + RECORDS * RECORD_SIZE; place = RECORDS - 1; }
    else place = (int16_t)(place - 1);
    if (place != RECORDS - 1) {
        if (place >= 0) {
            for (gaddr above = at - RECORD_SIZE; (int32_t)value >= (int32_t)*W(above); above = at - RECORD_SIZE) {
                *W(at) = *W(above);
                for (int i = 4; i <= 7; i++) *B(at + i) = *B(above + i);
                *B(at + REC_CHARACTER) = (uint8_t)S8(above + REC_CHARACTER);
                *B(at + REC_PLACE) = (uint8_t)S8(above + REC_PLACE);
                *B(at + REC_COLOUR) = (uint8_t)S8(above + REC_COLOUR);
                *B(at + REC_ISM) = (uint8_t)S8(above + REC_ISM);
                *H(at + REC_LEVEL) = (uint16_t)S16(above + REC_LEVEL);
                int16_t was = place;
                at = above; place--;
                if (was == 0) break;
            }
        }
        *W(at) = value;
        *B(at + REC_NAME) = 'C'; *B(at + REC_NAME + 1) = 'A'; *B(at + REC_NAME + 2) = 'P';
        *B(at + REC_CHARACTER) = (uint8_t)S8(fighter + R_CHARACTER);
        *B(at + REC_COLOUR) = (uint8_t)S8(fighter + R_COLOUR);
        *B(at + REC_ISM) = (uint8_t)S8(fighter + R_ISM);
        *H(at + REC_LEVEL) = (uint16_t)(int32_t)(int8_t)bcd(c, (uint32_t)(int32_t)S8(fighter + R_LEVEL));
    }
    uint32_t shown = (uint32_t)(place + 2);
    *B(fighter + R_PLACE_A) = (uint8_t)shown;
    if (place == RECORDS - 1) return;
    *B(at + REC_PLACE) = (uint8_t)shown;
    gaddr other = fighter_at(S8(fighter + R_SIDE) != 0 ? 0 : 1);
    int32_t theirs = S8(other + R_PLACE_A);
    if (theirs != 0 && theirs >= (int16_t)shown && S8(fighter + R_ISM) == S8(other + R_ISM))
        *B(other + R_PLACE_A) = S8(fighter + R_CHARACTER) != S8(other + R_CHARACTER) ? (uint8_t)(theirs + 1) : NOT_PLACED;
}

/* ---- a name made plain, and the names replaced ---- */

#define NAME_SWAPS     0x08A26DF4u   /* 32 of 8 bytes: four letters, then the three they become */

/* (name): letters from "." on made "-"; then, if it is one of the 32 swapped names, its first three
   letters become the swap's. Gives the last letter compared. */
SFA_FUNC(08892438, name_replace) {
    gaddr name = ARG(0);
    for (int i = 0; i < 4; i++) if ((int32_t)*B(name + i) >= 46) *B(name + i) = LETTER_BLANK;
    uint32_t last = 0;
    for (int n = 0; n < 32; n++) {
        gaddr swap = NAME_SWAPS + (uint32_t)n * 8;
        int j;
        for (j = 0; j < 4; j++) { last = *B(swap + j); if (*B(name + j) != last) break; }
        if (j < 4) continue;
        for (int k = 0; k < 3; k++) *B(name + k) = *B(swap + 4 + k);
        break;
    }
    RETURN(last);
}

/* ---- whether a record keeps its place ---- */

#define R_472          472
#define R_TIME         478           /* u16 */
#define R_THREE        469           /* three s8 */
#define REC_SET        12
#define REC_TIME       10            /* u16 */
#define REC_THREE      13

static int32_t three_bytes(gaddr at) {
    return (int32_t)(((uint32_t)S8(at) << 16) | ((uint32_t)S8(at + 1) << 8) | (uint32_t)S8(at + 2));
}

/* (entry, record): 0 when the entry beats the record, else 1. A record not set loses to an entry with
   +472. Else the time (less wins), then the three bytes (more wins), then the score. */
SFA_FUNC(088934BC, record_keeps_place) {
    gaddr entry = ARG(0), record = ARG(1);
    if (S8(entry + R_472) != 0 && S8(record + REC_SET) == 0) { RETURN(1); return; }
    int32_t a = *H(entry + R_TIME), b = *H(record + REC_TIME);
    if (a != b) { RETURN(a < b ? 0 : 1); return; }
    int32_t a3 = three_bytes(entry + R_THREE), b3 = three_bytes(record + REC_THREE);
    if (a3 != b3) { RETURN(b3 < a3 ? 0 : 1); return; }
    RETURN((int32_t)*W(entry + R_SCORE) < (int32_t)*W(record) ? 0 : 1);
}

/* ---- a result put into the rankings by its level ---- */

#define LEVEL_TABLES   (TABLES + 0xBE0)   /* by ISM, 760 bytes each */
#define LEVEL_ENTRIES_TABLE (TABLES + 0x14C8)
#define R_PLACE_LEVEL  461

/* (fighter): its level (BCD) into the level rankings for its ISM (the entries' table for an entry),
   38 records: its character's own record (or, below it, from under the table, "not placed") is where
   it starts; records its level is not below move down one and it goes in as "CAP" with its score,
   character, colour and ISM. +461 its place + 2. */
SFA_FUNC(088932A4, ranking_insert_by_level) {
    gaddr fighter = ARG(0);
    gaddr table = LEVEL_TABLES + (uint32_t)(S8(fighter + R_ISM) * 760);
    int32_t character = S8(fighter + R_CHARACTER);
    gaddr entry = *W(fighter + R_ENTRY);
    uint32_t raw = (uint32_t)(int32_t)S8(fighter + R_LEVEL);
    if (entry != 0 && S8(entry) != 0) table = LEVEL_ENTRIES_TABLE;
    gaddr at = table + (RECORDS - 1) * RECORD_SIZE;
    int32_t place = RECORDS - 1;
    while (!same_character(character, S8(at + REC_CHARACTER))) {
        int32_t was = place;
        place = (int16_t)(place - 1);
        at -= RECORD_SIZE;
        if (was == 0) { place = RECORDS; break; }
    }
    ARG(2) = 4; ARG(3) = 0x12; c->r[8] = 6; c->r[9] = 0x14;
    ARG(0) = raw; ARG(1) = (uint32_t)(int32_t)S8(at + REC_CHARACTER); f_088212F4(c);
    int32_t level = (int32_t)RESULT;
    if (level < S16(at + REC_LEVEL)) { place = RECORDS; at = table + RECORDS * RECORD_SIZE; }
    place = (int16_t)(place - 1);
    if (place == RECORDS - 1) { *B(fighter + R_PLACE_LEVEL) = NOT_PLACED; return; }
    if (place >= 0) {
        for (gaddr above = at - RECORD_SIZE; level >= S16(above + REC_LEVEL); above = at - RECORD_SIZE) {
            *W(at) = *W(above);
            for (int i = 4; i <= 10; i++) *B(at + i) = *B(above + i);
            *B(at + REC_PLACE) = *B(above + REC_PLACE);
            *H(at + REC_LEVEL) = *H(above + REC_LEVEL);
            int32_t was = place;
            at = above;
            place = (int16_t)(place - 1);
            if (was == 0) break;
        }
    }
    ARG(0) = *W(fighter + R_SCORE); f_088212F4(c);
    *W(at) = RESULT;
    *B(at + REC_NAME) = 'C'; *B(at + REC_NAME + 1) = 'A'; *B(at + REC_NAME + 2) = 'P';
    *B(at + REC_CHARACTER) = (uint8_t)S8(fighter + R_CHARACTER);
    *B(at + REC_COLOUR) = (uint8_t)S8(fighter + R_COLOUR);
    *H(at + REC_LEVEL) = (uint16_t)level;
    *B(at + REC_ISM) = (uint8_t)S8(fighter + R_ISM);
    *B(fighter + R_PLACE_LEVEL) = (uint8_t)(place + 2);
}

/* ---- a result among a kind's ten best ---- */

#define BEST_TEN       0x08A07268u   /* 160 bytes a kind (the kinds from 7 after the first six) */
#define BEST_SIZE      16
#define R_BEST_SHOWN   474
#define B_KIND_R       79

void f_088934BC(Cpu *c);   /* record_keeps_place */

static int beats(Cpu *c, gaddr fighter, gaddr record) { ARG(0) = fighter; ARG(1) = record; f_088934BC(c); return RESULT != 0; }

/* (fighter): its result among its kind's ten best: one that does not beat the last is out (+460 = 3,
   +474 = -1); else those it beats move down one and it is written where it stops ("CAP", character,
   ISM (2 for an entry), time and bytes), its place at +460 and +474 = 1. */
SFA_FUNC(088924E8, best_ten_insert) {
    gaddr fighter = ARG(0);
    int32_t kind = S8(BATTLE + B_KIND_R);
    kind = kind < 7 ? kind - 1 : kind - 4;
    gaddr slot = BEST_TEN + (uint32_t)kind * 160 + 9 * BEST_SIZE;
    if (!beats(c, fighter, slot)) { *B(fighter + R_PLACE_A) = 3; *B(fighter + R_BEST_SHOWN) = 0xFF; return; }
    uint32_t place = 9;
    for (;;) {
        gaddr above = slot - BEST_SIZE;
        if (!beats(c, fighter, above)) break;
        for (uint32_t i = 0; i < BEST_SIZE; i++) *B(slot + i) = *B(above + i);
        place -= 1;
        slot = above;
        if (place == 0) break;
    }
    *B(fighter + R_PLACE_A) = (uint8_t)place;
    *B(fighter + R_BEST_SHOWN) = 1;
    *W(slot) = *W(fighter + R_SCORE);
    *B(slot + 4) = 'C'; *B(slot + 5) = 'A'; *B(slot + 6) = 'P';
    *B(slot + 8) = (uint8_t)S8(fighter + R_CHARACTER);
    *B(slot + 9) = S8(*W(fighter + R_ENTRY)) != 0 ? 2 : (uint8_t)S8(fighter + R_ISM);
    *H(slot + 10) = *H(fighter + R_TIME);
    *B(slot + 12) = (uint8_t)S8(fighter + R_472);
    for (int i = 0; i < 3; i++) *B(slot + 13 + i) = (uint8_t)S8(fighter + R_THREE + i);
}

/* ---- a fighter's name written into the rankings, and the ranking screen's rows ---- */

#define G_NAME_DONE    82            /* u8: a name entry has finished */
#define B_KIND_79      79            /* s8: the other modes' fights */
#define MODE_RANKINGS  0x08A07268u   /* the other modes' tables: 160 bytes a mode, 16 an entry */
#define NAME_LETTERS   0x08A26DC0u   /* the name entry's letters */
#define ROW_CELLS      0x08A3848Cu   /* 84 bytes a row: 6-byte cells (x, y, glyph) */
#define ROW_SHADOWS    0x08A392CCu   /* 18 bytes a row */
#define ROW_ANIMS      0x08A39234u   /* by row */

void f_08892438(Cpu *c);   /* (name): replaced */
void f_088BD2F0(Cpu *c);   /* (letter): its glyph, or -1 */
void f_08822F54(Cpu *c);   /* (kind, type): an object from the pool of 42 */
void f_08821330(Cpu *c);   /* (object): its layer's camera */
void f_08822EAC(Cpu *c);   /* (kind, type): an object from the pool of 32 */
void f_08823338(Cpu *c);   /* (kind, type): a list-3 object */
void f_0882196C(Cpu *c);   /* (object, animation) */

/* The fighter's three name letters (+456 - +458) into a ranking entry's name (+4). */
static void put_name(gaddr f, gaddr entry) {
    for (int k = 0; k < 3; k++) *B(entry + 4 + k) = *B(NAME_LETTERS + (uint32_t)(int32_t)S8(f + 456 + k));
}

/* (fighter): after its name entry step, unless the time (+350, then +346) runs on and the name isn't
   finished (+463 = 4; then the panel's texts): GAME +82 set, +341 on, +347 0x3C, +459 0x2D, the name
   replaced, and the name written into its places: the score table (1 + ISM, or 6 for an entry, +784)
   at the better of +460 / +461 (+462), and the versus table (4 + ISM, or 7) at +461, for places under
   38. With BATTLE +79 (the other modes' tables) only at
   +460 + 1, for places under 10. */
SFA_FUNC(08892A98, record_ranking) {
    gaddr f = ARG(0);
    f_0889229C(c);
    int32_t b79 = S8(BATTLE + B_KIND_79);
    int32_t place = S8(f + 460);
    int32_t done = S8(f + 463);
    if (b79 == 0) {
        int32_t vs = S8(f + 461);
        if (vs < place) place = vs;
        *B(f + 462) = (uint8_t)place;
        int finish = done == 4;
        if (!finish) {
            uint16_t t = *H(f + 350); *H(f + 350) = (uint16_t)(t - 1);
            if (t == 0) finish = 1;
            else {
                uint16_t u = *H(f + 346); *H(f + 346) = (uint16_t)(u - 1);
                if (u == 0) finish = 1;
            }
        }
        if (!finish) { ARG(0) = f; ARG(1) = 1; f_08892020(c); return; }
        *B(GAME + G_NAME_DONE) = 1;
        *B(f + 341) = (uint8_t)(S8(f + 341) + 1);
        *B(f + 347) = 0x3C; *B(f + 459) = 0x2D;
        ARG(0) = f + 0x1C8; f_08892438(c);
        int32_t ism = S8(f + 450);
        gaddr entry = *W(f + 784);
        int is_entry = entry != 0 && S8(entry) != 0;
        gaddr tbl = is_entry ? TABLES + TABLE_SIZE * 6 : TABLES + (uint32_t)((1 + ism) * TABLE_SIZE);
        int32_t at = S8(f + 460);
        if (at < 38) put_name(f, tbl + (uint32_t)(at * 20) - 20);
        ism = S8(f + 450);
        entry = *W(f + 784);
        is_entry = entry != 0 && S8(entry) != 0;
        tbl = is_entry ? TABLES + TABLE_SIZE * 7 : TABLES + (uint32_t)((4 + ism) * TABLE_SIZE);
        at = S8(f + 461);
        if (at < 38) put_name(f, tbl + (uint32_t)(at * 20) - 20);
    } else {
        *B(f + 462) = (uint8_t)(place + 1);
        if (done != 4) { ARG(0) = f; ARG(1) = 1; f_08892020(c); return; }
        *B(f + 341) = (uint8_t)(S8(f + 341) + 1);
        *B(f + 347) = 0x3C; *B(f + 459) = 0x2D;
        int32_t mode = S8(BATTLE + 79);
        mode = mode < 7 ? mode - 1 : mode - 4;
        gaddr entry = MODE_RANKINGS + (uint32_t)(mode * 160) + (uint32_t)(place * 16);
        ARG(0) = f + 0x1C8; f_08892438(c);
        if (S8(f + 460) < 10) put_name(f, entry);
    }
}


/* ---- the ranking screen's rows ---- */

/* One 6-byte cell: x, y, glyph. */
static gaddr cell(gaddr p, int32_t x, int32_t y, uint32_t g) {
    *H(p) = (uint16_t)x; *H(p + 2) = (uint16_t)y; *H(p + 4) = (uint16_t)g;
    return p + 6;
}

/* An object of kind 0x22 for a list of cells: type `type`, following the row (+88), kept at the row's
   `slot` and `slot2`. */
static void cells_object(Cpu *c, gaddr row, uint32_t type, uint32_t slot, uint32_t slot2) {
    ARG(0) = 0x22; ARG(1) = type; f_08822F54(c);
    gaddr o = RESULT;
    if (o != 0) { *W(o + 88) = row; *W(row + slot) = o; *W(row + slot2) = o; }
}

/* (row): row n's (+10) cells from its entry (20 bytes apart in the table shown): into its 84 bytes of ROW_CELLS its place
   (rank + 0x87 and a suffix 0x9A + n for the first three, else 0x9D; two digits + 0x63 from 10), the
   name's letters (index_in_3af8c + 0x6D, 16 apart from -0x68) with their shadows into its 18 bytes of
   ROW_SHADOWS (an object of type 4 at +104 / +48 for them), then the score's digits (+0, leading zeros left
   out, from -0x28) or for kinds 3 and up (+14) the count +12 with 0x9E; its last cell marked (bit 15)
   and an object of type 5 at +108 / +40. */
SFA_FUNC(088BD4A0, ranking_row_cells) {
    gaddr row = ARG(0);
    uint32_t n = *B(row + 10);
    gaddr e = *W(SCREEN_TABLE) + n * 20;
    gaddr p = ROW_CELLS + n * 84, sh = ROW_SHADOWS + n * 18;
    int32_t rank = (int16_t)(n + 1);
    const int32_t y = -12;
    if (rank < 10) {
        p = cell(p, -0x98, y, (uint32_t)(rank + 0x87));
        p = cell(p, -0x88, y, rank < 4 ? *B(row + 10) + 0x9Au : 0x9Du);
    } else {
        DIV(c, (uint32_t)rank, 10);
        p = cell(p, -0x98, y, c->lo + 0x63);
        p = cell(p, -0x90, y, c->hi + 0x63);
        p = cell(p, -0x88, y, 0x9D);
    }
    uint32_t letters = 0;
    int32_t x = -0x68, xs = -0x65;
    for (uint32_t ch = *B(e + 4); ch != 0; ch = *B(e + letters + 4), x += 0x10, xs += 0x10) {
        ARG(0) = ch; f_088BD2F0(c);
        int32_t g = (int32_t)RESULT;
        letters++;
        if (g < 0) continue;
        p = cell(p, x, y, (uint32_t)(g + 0x6D));
        sh = cell(sh, xs, -10, (uint32_t)(g + 0x6D));
    }
    if (letters != 0) {
        *H(sh - 6 + 4) |= 0x8000;
        cells_object(c, row, 4, 104, 48);
    }
    gaddr last;
    if (S8(e + 14) < 3) {
        int drawn = 0;
        int32_t dx = -0x28;
        for (int32_t i = 6, shift = 0x18; i >= 0; i--, shift -= 4, dx += 0x10) {
            uint32_t d = (uint32_t)((int32_t)*W(e) >> shift) & 0xF;
            if (d == 0 && i != 0 && !drawn) continue;
            p = cell(p, dx, y, d + 0x87);
            drawn = 1;
        }
        last = p - 6;
    } else {
        int32_t v = S16(e + 12);
        uint32_t tens = (uint32_t)(v >> 4) & 0xF;
        if (tens != 0) { p = cell(p, -0x18, y, tens + 0x87); v = S16(e + 12); }
        p = cell(p, -8, y, ((uint32_t)v & 0xF) + 0x87);
        last = p;
        cell(p, 8, y, 0x9E);
    }
    *H(last + 4) |= 0x8000;
    cells_object(c, row, 5, 108, 40);
}

/* (row): a ranking row's start: lit (+1, +12 1, +13 0xB, +14 1, +24 7, layer 0), the entry's new flag
   (+15) taken into +121, placed from its layer's camera (+0xE0, +0x104) sliding left (-0x80000); the
   face (kind 0x23 type 1, its ISM plate kind 0xB / (+14 mod 3) + 1 linked both ways), the profile box
   (kind 0x23 type 9), its cells; +86 0x16, +164 1, its cells at +156, +148 6, animation
   by row; a new first-place row (type 0xA) 0x180 further right. */
SFA_FUNC(088BCDD8, ranking_row_start) {
    gaddr o = ARG(0);
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *B(o + 1) = 1; *B(o + 9) = 0; *B(o + 14) = 1; *H(o + 24) = 7; *B(o + 11) = 0;
    *B(o + 12) = 1; *B(o + 13) = 0xB;
    gaddr e = *W(SCREEN_TABLE) + *B(o + 10) * 20;
    *B(o + 121) = (uint8_t)S8(e + 15);
    *B(e + 15) = 0;
    ARG(0) = o; f_08821330(c);
    gaddr cam = RESULT;
    *H(o + 18) = (uint16_t)(S16(cam + 18) + 0xE0);
    *H(o + 22) = (uint16_t)(S16(cam + 22) + 0x104);
    *W(o + 96) = 0xFFF80000u;
    ARG(0) = 0x23; ARG(1) = 1; f_08822EAC(c);
    gaddr face = RESULT;
    if (face != 0) {
        *W(face + 88) = o;
        *B(face + 10) = *B(o + 10);
        DIV(c, (uint32_t)(int32_t)S8(e + 14), 3);
        ARG(0) = 0xB; ARG(1) = (c->hi + 1) & 0xFF; f_08823338(c);
        gaddr plate = RESULT;
        if (plate != 0) { *W(plate + 124) = face; *W(face + 92) = plate; }
        ARG(0) = 0x23; ARG(1) = 9; f_08822EAC(c);
        if (RESULT != 0) *W(RESULT + 88) = o;
    }
    ARG(0) = o; f_088BD4A0(c);
    *H(o + 86) = 0x16;
    *W(o + 164) = 1;
    *W(o + 156) = ROW_CELLS;
    *W(o + 148) = 6;
    ARG(0) = o; ARG(1) = *W(ROW_ANIMS + *B(o + 10) * 4); f_0882196C(c);
    if (*B(o + 3) == 0xA && S8(o + 121) != 0) *H(o + 18) = (uint16_t)(S16(o + 18) + 0x180);
}

/* (row): GAME +10 = 0xFF78, then the row's start. */
SFA_FUNC(088BD158, ranking_first_row_start) {
    *H(GAME + 10) = 0xFF78;
    f_088BCDD8(c);
}


void f_08891FE8(Cpu *c);

/* (rec): 0x08891FE8 on both fighters (0x092E3EA0, 0x092E4338), then the rec's +10 one up (0x20
   frame, s0). */
SFA_FUNC(08892A14, both_fighters_91fe8_then_count) {
    gaddr o = frame_x_in(c);
    ARG(0) = 0x092E3EA0u;
    call(c, f_08891FE8, 0x08892A30u);
    ARG(0) = 0x092E4338u;
    call(c, f_08891FE8, 0x08892A3Cu);
    ARG(0) = *H(o + 10) + 1u;
    *H(o + 10) = (uint16_t)ARG(0);
    frame_s0_out(c);
}



void f_08891FA0(Cpu *c);

/* The end of a routine (s0..s3 kept, 0x30 frame): 0x08891FA0 (s2) for a0 1; then when both s3's and
 * s2's +341 are s1, s0's +8 one up. */
SFA_FUNC(088929B0, tail_both_341_up) {
    ARG(1) = 1;
    if (ARG(0) == ARG(1)) { ARG(0) = c->r[18]; call(c, f_08891FA0, 0x088929C4u); }
    ARG(0) = (uint32_t)S8(c->r[19] + 341);
    if (ARG(0) == c->r[17]) {
        ARG(0) = (uint32_t)S8(c->r[18] + 341);
        if (ARG(0) == c->r[17]) {
            ARG(0) = *H(c->r[16] + 8) + 1u;
            *H(c->r[16] + 8) = (uint16_t)ARG(0);
        }
    }
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}



/* (fighter): its +456..+463 set (0, 0x30, 0x30, 0x2D, .. 0), +350 = 0x960, +346 = 0x258, +348 = 0xF000,
 * +474 cleared, and its +448 moved on: 0x25 becomes 0x15, 0x13 becomes 0x11. */
SFA_FUNC(0889268C, reset_456_and_448) {
    *B(ARG(0) + 463) = 0;
    ARG(1) = 0x30;
    *B(ARG(0) + 456) = 0;
    *B(ARG(0) + 457) = 0x30;
    *B(ARG(0) + 458) = 0x30;
    ARG(1) = 0x960;
    *B(ARG(0) + 459) = 0x2D;
    *H(ARG(0) + 350) = 0x960;
    ARG(1) = 0xF000;
    *H(ARG(0) + 346) = 0x258;
    *H(ARG(0) + 348) = 0xF000;
    ARG(1) = (uint32_t)S8(ARG(0) + 448);
    *B(ARG(0) + 474) = 0;
    if (ARG(1) == 0x25) { ARG(1) = 0x15; *B(ARG(0) + 448) = 0x15; }
    ARG(1) = (uint32_t)S8(ARG(0) + 448);
    int other = ARG(1) != 0x13;
    if (!other) *B(ARG(0) + 448) = 0x11;
}

/* The end of a routine with s0..s3 kept in a 0x30 frame: s3 = s2 + 4 when bit 0 of s0's +337 is set;
 * then the bytes for s0's +456..+458 at 0x08A26DC0 written to s3 one after another. */
SFA_FUNC(088928C4, tail_write_456_by_6dc0) {
    ARG(0) = (uint32_t)S8(c->r[16] + 337) & 1;
    if (ARG(0) != 0) c->r[19] = c->r[18] + 4;
    ARG(1) = 0x08A26DC0u;
    ARG(0) = 0;
    do {
        ARG(2) = ARG(0) + c->r[16];
        ARG(2) = (uint32_t)S8(ARG(2) + 456);
        ARG(0) += 1;
        ARG(2) += ARG(1);
        ARG(2) = *B(ARG(2));
        ARG(3) = (int32_t)ARG(0) < 3;
        *B(c->r[19]) = (uint8_t)ARG(2);
        c->r[19] += 1;
    } while (ARG(3) != 0);
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}



/* (have, want): r2 = 1 when what is had covers what is wanted: with +472 set a clear +11 of the want is
 * enough; else its +12 must not be above +478, and when equal the three bytes +13..+15 against +469..+471
 * must come out higher. */
SFA_FUNC(088937D4, version_covers_478) {
    uint32_t t0 = get_reg(c, R_T0);
    uint32_t have = ARG(0), want = ARG(1);
    ARG(2) = (uint32_t)S8(have + 472);
    if (ARG(2) != 0) {
        ARG(2) = (uint32_t)S8(want + 11);
        if (ARG(2) == 0) { RETURN(1); return; }
    }
    ARG(3) = *H(have + 478);
    ARG(2) = (uint32_t)S8(want + 12);
    t0 = set_reg(c, R_T0, (int32_t)ARG(3) < (int32_t)ARG(2));
    ARG(2) = (int32_t)ARG(2) < (int32_t)ARG(3);
    if (t0 != 0) { RETURN(0); return; }
    int newer = ARG(2) != 0;
    ARG(2) = want;
    if (newer) { RETURN(1); return; }
    ARG(1) = (uint32_t)S8(have + 469) << 16;
    ARG(3) = (uint32_t)S8(have + 470) << 8;
    t0 = set_reg(c, R_T0, (uint32_t)S8(ARG(2) + 13));
    ARG(0) = (uint32_t)S8(have + 471);
    ARG(1) |= ARG(3);
    ARG(3) = (uint32_t)S8(ARG(2) + 14);
    ARG(1) |= ARG(0);
    t0 = set_reg(c, R_T0, t0 << 16);
    ARG(0) = ARG(3) << 8;
    ARG(2) = (uint32_t)S8(ARG(2) + 15);
    ARG(0) = t0 | ARG(0) | ARG(2);
    ARG(2) = (int32_t)ARG(0) < (int32_t)ARG(1);
    int older = ARG(2) != 0;
    ARG(0) = (int32_t)ARG(1) < (int32_t)ARG(0);
    if (older) { RETURN(0); return; }
    RETURN(ARG(0) != 0 ? 1 : 0);
}



void f_08892020(Cpu *c);
void f_0889229C(Cpu *c);
void f_08892438(Cpu *c);

/* (entry): 0x0889229C, +462 = +460 + 1; at +463 4 the name is entered (+341 on, +347 60, +459 45,
 * 0x08892438 on +0x1C8) and, under 10 entries, its three letters (+456..) written through 0x08A26DC0
 * into its 16-byte row of 0x08A07628 (0x08A076C8 outside mode 4 of +79 of 0x092E1228, 4 further on for
 * odd +337 outside mode 5); otherwise 0x08892020 (1) (s0..s3 and ra kept at +16, 0x30 frame). */
SFA_FUNC(0889280C, name_entry_store) {
    gaddr s3 = get_s(c, 3);
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x30);
    for (int k = 0; k < 4; k++) *W(frame_at(c, 16) + 4 * k) = c->r[16 + k];
    frame_keep_ra(c, 32);
    s0 = set_s(c, 0, ARG(0));
    call(c, f_0889229C, 0x0889282Cu);
    ARG(0) = (uint32_t)S8(s0 + 460);
    ARG(2) = (uint32_t)S8(s0 + 463);
    *B(s0 + 462) = (uint8_t)(ARG(0) + 1);
    ARG(1) = 4;
    if (ARG(2) != ARG(1)) {
        ARG(0) = s0; ARG(1) = 1;
        call(c, f_08892020, 0x0889291Cu);
    } else {
        *B(s0 + 341) = (uint8_t)((uint32_t)S8(s0 + 341) + 1);
        *B(s0 + 347) = 0x3C;
        s1 = set_s(c, 1, 0x092E1228u);
        *B(s0 + 459) = 0x2D;
        ARG(2) = (uint32_t)S8(s1 + 79);
        ARG(0) <<= 4;
        s3 = set_s(c, 3, 0x08A07628u + (ARG(2) != ARG(1) ? 0xA0 : 0) + ARG(0));
        s2 = set_s(c, 2, s3);
        ARG(0) = s0 + 0x1C8;
        call(c, f_08892438, 0x0889289Cu);
        if ((int32_t)S8(s0 + 460) < 10) {
            if (S8(s1 + 79) != 5 && (S8(s0 + 337) & 1)) s3 = set_s(c, 3, s2 + 4);
            ARG(1) = 0x08A26DC0u;
            for (ARG(0) = 0; (int32_t)ARG(0) < 3; ) {
                ARG(2) = (uint32_t)S8(ARG(0) + s0 + 456);
                ARG(0) += 1;
                ARG(2) = *B(ARG(2) + ARG(1));
                ARG(3) = (int32_t)ARG(0) < 3;
                *B(s3) = (uint8_t)ARG(2);
                s3 = set_s(c, 3, s3 + (1));
            }
        }
    }
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(frame_at(c, 16) + 4 * k);
    frame_take_ra(c, 32);
    frame_free(c, 0x30);
}


void f_088212F4(Cpu *c);

/* (record): the record's time (+451 by 0x088212F4) entered into its course's ranking (38 20-byte
 * entries from 0x08A06688 + 760 * +450, or 0x08A06F70 with the +784 record's first byte): its own
 * character's entry (the shadow pairs 4 / 0x12 and 6 / 0x14 count as one) is replaced when beaten,
 * the entries below shifted down while slower, and the new entry ('CAP', the +452 name by 0x088212F4,
 * the character / colour / course, the time) written; +461 the place (+2), and the rival's place one
 * lower (0x27 for the same character) when it was behind on the same course (s0..s6 and ra kept at +16,
 * 0x30 frame). */
SFA_FUNC(08893004, ranking_insert_3004) {
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1), t2 = get_reg(c, R_T2);
    frame_alloc(c, 0x30);
    frame_keep_s(c, 16, 0);
    gaddr s0 = set_s(c, 0, ARG(0));
    ARG(1) = (uint32_t)S8(s0 + 450) << 3;
    ARG(2) = 0 - ARG(1);
    ARG(1) <<= 5;
    ARG(2) += ARG(1);
    ARG(1) <<= 1;
    frame_keep_s(c, 28, 3);
    gaddr s3 = set_s(c, 3, ARG(2) + ARG(1));
    ARG(1) = 0x08A05AA8u;
    ARG(0) = (uint32_t)S8(s0 + 448);
    frame_keep_s(c, 20, 1);
    ARG(3) = ARG(1) + 0xBE0;
    ARG(2) = *W(s0 + 784);
    gaddr s1 = set_s(c, 1, 0x092E3EA0u);
    frame_keep_s(c, 24, 2);
    frame_keep_s(c, 36, 5);
    gaddr s2 = set_s(c, 2, 0x25);
    s3 = set_s(c, 3, s3 + (ARG(3)));
    gaddr s5 = set_s(c, 5, (uint32_t)S8(s0 + 451));
    frame_keep_s(c, 32, 4);
    frame_keep_s(c, 40, 6);
    frame_keep_ra(c, 44);
    gaddr s6 = set_s(c, 6, 0x25);
    if (ARG(2) != 0) {
        ARG(2) = (uint32_t)S8(ARG(2));
        if (ARG(2) != 0) s3 = set_s(c, 3, ARG(1) + 0x14C8);
    }
    gaddr s4 = set_s(c, 4, 0x2E4);
    s4 = set_s(c, 4, s3 + s4);
    ARG(2) = 4; ARG(3) = 0x12; t0 = set_reg(c, R_T0, 6); t1 = set_reg(c, R_T1, 0x14);
    for (;;) {
        ARG(1) = (uint32_t)S8(s4 + 8);
        if (ARG(0) == ARG(1)) break;
        if (ARG(0) == ARG(2) && ARG(1) == ARG(3)) break;
        if (ARG(0) == ARG(3) && ARG(1) == ARG(2)) break;
        if (ARG(0) == t0 && ARG(1) == t1) break;
        if (ARG(0) == t1 && ARG(1) == t0) break;
        ARG(1) = s2 - 1;
        t2 = set_reg(c, R_T2, s2);
        s2 = set_s(c, 2, (uint32_t)(int32_t)(int16_t)ARG(1));
        s4 = set_s(c, 4, s4 - (20));
        if (t2 == 0) { s2 = set_s(c, 2, 0x26); break; }
    }
    ARG(0) = s5;
    call(c, f_088212F4, 0x08893110u);
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2);
    ARG(0) = (uint32_t)S16(s4 + 12);
    s5 = set_s(c, 5, RESULT);
    ARG(0) = (int32_t)s5 < (int32_t)ARG(0);
    if (ARG(0) != 0) {
        s2 = set_s(c, 2, 0x26);
        s4 = set_s(c, 4, s3 + 0x2F8);
    }
    ARG(0) = s2 - 1;
    s2 = set_s(c, 2, (uint32_t)(int32_t)(int16_t)ARG(0));
    ARG(0) = s2 + 2;
    if (s2 != s6) {
        ARG(0) = s4 - 20;
        if ((int32_t)s2 >= 0) {
            for (;;) {
                ARG(1) = (uint32_t)S16(ARG(0) + 12);
                ARG(1) = (int32_t)s5 < (int32_t)ARG(1);
                if (ARG(1) != 0) break;
                *W(s4) = *W(ARG(0));
                *B(s4 + 4) = *B(ARG(0) + 4);
                *B(s4 + 5) = *B(ARG(0) + 5);
                *B(s4 + 6) = *B(ARG(0) + 6);
                *B(s4 + 7) = *B(ARG(0) + 7);
                *B(s4 + 8) = (uint8_t)S8(ARG(0) + 8);
                *B(s4 + 15) = (uint8_t)S8(ARG(0) + 15);
                *B(s4 + 9) = (uint8_t)S8(ARG(0) + 9);
                ARG(1) = (uint32_t)S8(ARG(0) + 10);
                ARG(2) = s2 - 1;
                *B(s4 + 10) = (uint8_t)ARG(1);
                *H(s4 + 12) = (uint16_t)S16(ARG(0) + 12);
                ARG(1) = s2;
                s4 = set_s(c, 4, ARG(0));
                s2 = set_s(c, 2, (uint32_t)(int32_t)(int16_t)ARG(2));
                ARG(0) = s4 - 20;
                if (ARG(1) == 0) break;
            }
        }
        ARG(0) = *W(s0 + 452);
        call(c, f_088212F4, 0x088931CCu);
        t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2);
        *W(s4) = RESULT;
        *B(s4 + 4) = 0x43;
        ARG(1) = 0x41;
        *B(s4 + 5) = 0x41;
        *B(s4 + 6) = 0x50;
        *B(s4 + 8) = (uint8_t)S8(s0 + 448);
        ARG(1) = (uint32_t)(int32_t)(int8_t)s5;
        *B(s4 + 9) = (uint8_t)S8(s0 + 449);
        *B(s4 + 10) = (uint8_t)S8(s0 + 450);
        *H(s4 + 12) = (uint16_t)ARG(1);
        ARG(0) = s2 + 2;
    }
    *B(s0 + 461) = (uint8_t)ARG(0);
    if (s2 != s6) {
        *B(s4 + 15) = (uint8_t)ARG(0);
        ARG(1) = (uint32_t)S8(s0 + 337);
        if (ARG(1) == 0) s1 = set_s(c, 1, 0x092E4338u);
        ARG(1) = (uint32_t)S8(s1 + 461);
        ARG(0) <<= 16;
        if (ARG(1) != 0) {
            ARG(0) = (uint32_t)((int32_t)ARG(0) >> 16);
            ARG(0) = (int32_t)ARG(1) < (int32_t)ARG(0);
            if (ARG(0) == 0 && S8(s0 + 450) == S8(s1 + 450)) {
                ARG(2) = (uint32_t)S8(s1 + 450);
                ARG(0) = (uint32_t)S8(s0 + 448);
                ARG(2) = (uint32_t)S8(s1 + 448);
                if (ARG(0) != ARG(2)) *B(s1 + 461) = (uint8_t)(ARG(1) + 1);
                else *B(s1 + 461) = 0x27;
            }
        }
    }
    for (int k = 0; k < 7; k++) c->r[16 + k] = *W(frame_at(c, 16) + 4 * k);
    frame_take_ra(c, 44);
    frame_free(c, 0x30);
}


void f_0881CE4C(Cpu *c);
void f_0887C6E4(Cpu *c);
void f_089E11C8(Cpu *c);

/* (tail, s0 the screen): its palettes (+0x100.. +0x280) copied from 0x09335A60.., 0x092E0980 set,
 * 0x0881CE4C (0, 1) and sound 0x107; s0..s2 and ra restored from the 0x20 frame. */
SFA_FUNC(088BC3C0, screen_palettes_tail) {
    ARG(0) = c->r[16] + 0x100; ARG(2) = 0x10; ARG(1) = 0x09335A60u; call(c, f_089E11C8, 0x088BC3D4u);
    ARG(0) = c->r[16] + 0x120; ARG(2) = 0x10; ARG(1) = 0x09335AC0u; call(c, f_089E11C8, 0x088BC3E8u);
    ARG(0) = c->r[16] + 0x140; ARG(2) = 0x10; ARG(1) = 0x09335A80u; call(c, f_089E11C8, 0x088BC3FCu);
    ARG(0) = c->r[16] + 0x160; ARG(2) = 0x20; ARG(1) = 0x09335AE0u; call(c, f_089E11C8, 0x088BC410u);
    ARG(0) = c->r[16] + 0x280; ARG(2) = 0x10; ARG(1) = 0x09335B60u; call(c, f_089E11C8, 0x088BC424u);
    ARG(0) = 1;
    ARG(1) = 0x092E0000u;
    *W(ARG(1) + 2432) = ARG(0);
    ARG(0) = 0;
    ARG(1) = 1; call(c, f_0881CE4C, 0x088BC43Cu);
    ARG(0) = 0x107; call(c, f_0887C6E4, 0x088BC444u);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}



void f_08891FA0(Cpu *c);
void f_0889280C(Cpu *c);

/* (menu): both sides' records step (0x0889280C at +341 0, 0x08891FA0 at 1); once both are at 2 the
 * page (+8) on. */
SFA_FUNC(08892938, both_sides_ready) {
    frame_alloc(c, 0x30);
    frame_keep_s(c, 28, 3);
    gaddr s3 = set_s(c, 3, 0x092E3EA0u);
    frame_keep_s(c, 16, 0);
    gaddr s0 = set_s(c, 0, ARG(0));
    frame_keep_s(c, 24, 2);
    ARG(0) = (uint32_t)S8(s3 + 341);
    gaddr s2 = set_s(c, 2, 0x092E4338u);
    frame_keep_s(c, 20, 1);
    frame_keep_ra(c, 32);
    gaddr s1 = set_s(c, 1, 2);
    if (ARG(0) == 0) { ARG(0) = s3; call(c, f_0889280C, 0x08892978u); }
    else {
        ARG(1) = 1;
        if (ARG(0) == ARG(1)) { ARG(0) = s3; call(c, f_08891FA0, 0x08892994u); }
    }
    ARG(0) = (uint32_t)S8(s2 + 341);
    ARG(1) = 1;
    if (ARG(0) == 0) { ARG(0) = s2; call(c, f_0889280C, 0x088929A8u); }
    else if (ARG(0) == ARG(1)) { ARG(0) = s2; call(c, f_08891FA0, 0x088929C4u); }
    ARG(0) = (uint32_t)S8(s3 + 341);
    if (ARG(0) == s1) {
        ARG(0) = (uint32_t)S8(s2 + 341);
        if (ARG(0) == s1) {
            ARG(0) = *H(s0 + 8) + 1;
            *H(s0 + 8) = (uint16_t)ARG(0);
        }
    }
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_s(c, 24, 2);
    frame_take_s(c, 28, 3);
    frame_take_ra(c, 32);
    frame_free(c, 0x30);
}



void f_088937D4(Cpu *c);

/* (a, b): the ranking entry. Unless 0x088937D4 rejects the last row of the 0x08A07628 table
 * (+0x90, or +0x130 off stage 4 by 0x092E1228's +79) both +460 get 0xA and a's +474 -1; else the
 * rows above the place shift down (0x088937D4 per row, at most 9), both +460 the place and +474 1,
 * the row filled: "CAP"/"COM" per side by 0x08E75945 (clearing +474 for a COM), the two +448
 * characters, a's +450, +478, +472 and +469..+471. */
SFA_FUNC(088935D8, ranking_entry_add) {
    gaddr s7 = get_s(c, 7);
    gaddr s6 = get_s(c, 6);
    gaddr s5 = get_s(c, 5);
    gaddr s4 = get_s(c, 4);
    gaddr s3 = get_s(c, 3);
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x40);
    frame_keep_s(c, 16, 0);
    s0 = set_s(c, 0, ARG(0));
    ARG(3) = (uint32_t)S8(0x092E1228u + 79);
    ARG(0) = 0x08A07628u;
    ARG(2) = 4;
    frame_keep_s(c, 20, 1);
    frame_keep_s(c, 24, 2);
    frame_keep_s(c, 28, 3);
    frame_keep_s(c, 32, 4);
    frame_keep_s(c, 36, 5);
    frame_keep_s(c, 40, 6);
    frame_keep_s(c, 44, 7);
    frame_keep_ra(c, 48);
    s1 = set_s(c, 1, ARG(1));
    s2 = set_s(c, 2, ARG(3) != ARG(2) ? ARG(0) + 0xA0 + 0x90 : ARG(0) + 0x90);
    ARG(0) = s0;
    ARG(1) = s2; call(c, f_088937D4, 0x08893640u);
    ARG(0) = 0xA;
    if (RESULT == 0) {
        *B(s0 + 460) = 0xA;
        *B(s1 + 460) = 0xA;
        ARG(0) = 0xFFFFFFFFu;
        *B(s0 + 474) = 0xFF;
        goto out;
    }
    s6 = set_s(c, 6, 0x08E75910u);
    s3 = set_s(c, 3, 9);
    s5 = set_s(c, 5, 1);
    s7 = set_s(c, 7, 0x43);
    s4 = set_s(c, 4, s2);
    for (;;) {
        s2 = set_s(c, 2, s4 - 16);
        ARG(0) = s0;
        ARG(1) = s2; call(c, f_088937D4, 0x08893670u);
        ARG(0) = s2;
        if (RESULT == 0) break;
        for (ARG(1) = 0; ARG(1) < 0x10; ) {
            ARG(2) = *B(ARG(0));
            ARG(1) += 1;
            *B(s4) = (uint8_t)ARG(2);
            ARG(0) += 1;
            s4 = set_s(c, 4, s4 + (1));
        }
        ARG(2) = 0;
        s3 = set_s(c, 3, s3 - (1));
        s4 = set_s(c, 4, s2);
        if (s3 == 0) break;
    }
    *B(s0 + 460) = (uint8_t)s3;
    *B(s1 + 460) = (uint8_t)s3;
    *B(s0 + 474) = (uint8_t)s5;
    *B(s1 + 474) = (uint8_t)s5;
    ARG(0) = (uint32_t)S8(s0 + 337);
    ARG(1) = (uint32_t)S8(s6 + 53);
    ARG(0) = ARG(1) & (s5 << (ARG(0) & 31));
    {
        int human = ARG(0) != 0;
        ARG(0) = human ? 0x41 : 0x4F;
        ARG(1) = human ? 0x50 : 0x4D;
        *B(s4) = (uint8_t)s7;
        *B(s4 + 1) = (uint8_t)ARG(0);
        *B(s4 + 2) = (uint8_t)ARG(1);
        if (!human) *B(s0 + 474) = 0;
    }
    ARG(0) = (uint32_t)S8(s1 + 337);
    ARG(1) = (uint32_t)S8(s6 + 53);
    s5 = set_s(c, 5, ARG(1) & (s5 << (ARG(0) & 31)));
    {
        int human = s5 != 0;
        ARG(0) = human ? 0x41 : 0x4F;
        ARG(1) = human ? 0x50 : 0x4D;
        *B(s4 + 4) = (uint8_t)s7;
        *B(s4 + 5) = (uint8_t)ARG(0);
        *B(s4 + 6) = (uint8_t)ARG(1);
        if (!human) *B(s1 + 474) = 0;
    }
    s7 = set_s(c, 7, (uint32_t)S8(s0 + 448));
    *B(s4 + 8) = (uint8_t)s7;
    ARG(0) = (uint32_t)S8(s1 + 448);
    *B(s4 + 9) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(s0 + 450);
    *B(s4 + 10) = (uint8_t)ARG(0);
    ARG(0) = *H(s0 + 478);
    *B(s4 + 12) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(s0 + 472);
    *B(s4 + 11) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(s0 + 469);
    *B(s4 + 13) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(s0 + 470);
    *B(s4 + 14) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(s0 + 471);
    *B(s4 + 15) = (uint8_t)ARG(0);
out:
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_s(c, 24, 2);
    frame_take_s(c, 28, 3);
    frame_take_s(c, 32, 4);
    frame_take_s(c, 36, 5);
    frame_take_s(c, 40, 6);
    frame_take_s(c, 44, 7);
    frame_take_ra(c, 48);
    frame_free(c, 0x40);
}



void f_0881CE4C(Cpu *c);
void f_0887C6E4(Cpu *c);
void f_089E11C8(Cpu *c);

/* Tail of a palette set-up (s0 the palette buffer, s1 the first source, a0 the mode): modes 0 / 1
 * copy s1 and the 0x09335A60 / 5A20 / 5A80 / 5B40 rows, mode 2 the 5A60 / 5AC0 / 5A80 / 5AE0 /
 * 5B60 rows (0x089E11C8, 0x10 each, 0x20 for the fourth) to +0x100.. +0x280; then 0x092E0980 1,
 * 0x0881CE4C (0, 1) and the 0x0887C6E4 music 0x107; s0..s2 and ra restored. */
SFA_FUNC(088BC33C, palette_rows_copy) {
    static const uint16_t dst[5] = { 0x100, 0x120, 0x140, 0x160, 0x280 };
    static const uint8_t len[5] = { 0x10, 0x10, 0x10, 0x20, 0x10 };
    static const uint16_t src01[5] = { 0, 0x5A60, 0x5A20, 0x5A80, 0x5B40 };
    static const uint16_t src2[5] = { 0x5A60, 0x5AC0, 0x5A80, 0x5AE0, 0x5B60 };
    int32_t mode = (int32_t)ARG(0);
    ARG(1) = mode < 2;
    if (mode < 3) {
        uint32_t ra = mode < 2 ? 0x088BC368u : 0x088BC3D4u;
        for (int i = 0; i < 5; i++) {
            ARG(0) = c->r[16] + dst[i];
            ARG(1) = mode < 2 && i == 0 ? c->r[17] : 0x09330000u + (mode < 2 ? src01[i] : src2[i]);
            ARG(2) = len[i];
            c->r[31] = ra + 0x14 * i;
            f_089E11C8(c);
        }
    } else ARG(1) = 0x09330000u;
    ARG(0) = 1;
    ARG(1) = 0x092E0000u;
    *W(0x092E0980u) = 1;
    ARG(0) = 0; ARG(1) = 1; call(c, f_0881CE4C, 0x088BC43Cu);
    ARG(0) = 0x107; call(c, f_0887C6E4, 0x088BC444u);
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}



void f_08892020(Cpu *c);
void f_0889268C(Cpu *c);
void f_08892A14(Cpu *c);
void f_088935D8(Cpu *c);

/* (m, d): a versus round's result: the round count +8 on; when the 2P side's +337 bit is in m's
 * +53 the 2P fighter's +469..+472 and +478 are copied to the 1P fighter; both fighters'
 * 0x0889268C and 0x088935D8 (1P, 2P); a negative 1P +474 runs 0x08892A14 (m, d), else each side's
 * +474 picks 0x08892020 (it, 1) or +341 2. A 0x30 frame. */
SFA_FUNC(088926F4, versus_round_result) {
    gaddr s3 = get_s(c, 3);
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x30);
    uint32_t m = ARG(0);
    *H(m + 8) = (uint16_t)(*H(m + 8) + 1);
    frame_keep_s(c, 16, 0);
    s0 = set_s(c, 0, 0x092E4338u);
    ARG(2) = (uint32_t)S8(m + 53);
    ARG(3) = 1u << ((uint32_t)S8(s0 + 337) & 31);
    frame_keep_s(c, 20, 1);
    s1 = set_s(c, 1, 0x092E3EA0u);
    frame_keep_s(c, 28, 3);
    s3 = set_s(c, 3, m);
    frame_keep_s(c, 24, 2);
    frame_keep_ra(c, 32);
    s2 = set_s(c, 2, ARG(1));
    uint32_t p1 = get_s(c, 1), p2 = get_s(c, 0);
    if (ARG(2) & ARG(3)) {
        for (int k = 469; k <= 472; k++) *B(p1 + k) = (uint8_t)S8(p2 + k);
        *H(p1 + 478) = *H(p2 + 478);
    }
    ARG(0) = p1; call(c, f_0889268C, 0x08892778u);
    ARG(0) = p2; call(c, f_0889268C, 0x08892780u);
    ARG(0) = p1; ARG(1) = p2; call(c, f_088935D8, 0x0889278Cu);
    int32_t r1 = S8(p1 + 474);
    if (r1 < 0) {
        ARG(0) = s3; ARG(1) = s2;
        call(c, f_08892A14, 0x088927A4u);
    } else {
        if (r1 != 0) { ARG(0) = p1; ARG(1) = 1; call(c, f_08892020, 0x088927C0u); }
        else { ARG(0) = 2; *B(p1 + 341) = 2; }
        s1 = set_s(c, 1, (uint32_t)S8(p2 + 474));
        if (s1 != 0) { ARG(0) = p2; ARG(1) = 1; call(c, f_08892020, 0x088927E4u); }
        else { ARG(0) = 2; *B(p2 + 341) = 2; }
    }
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_s(c, 24, 2);
    frame_take_s(c, 28, 3);
    frame_take_ra(c, 32);
    frame_free(c, 0x30);
}



void f_08821424(Cpu *c);
void f_088231C8(Cpu *c);

/* (object): while its parent (+88) lives, its step (+4) from the table and drawn if on screen;
   otherwise freed. */
static void step_while_parent(Cpu *c, gaddr table, int clear_92) {
    gaddr o = ARG(0), s16 = c->r[16], p = *W(o + 88);
    c->r[29] -= 0x20;
    c->r[16] = o;
    if (*B(p) == 0) {
        if (clear_92) *W(o + 92) = 0;
        ARG(0) = o; ARG(1) = p;
        f_088231C8(c);
    } else {
        gaddr fn = *W(table + (uint32_t)*B(o + 4) * 4);
        ARG(0) = o; ARG(1) = fn;
        rt_call_indirect(c, fn);
        ARG(0) = o;
        f_08821424(c);
    }
    c->r[29] += 0x20;
    c->r[16] = s16;
}

SFA_FUNC(088BC4B8, step_while_parent_a) { step_while_parent(c, 0x08A3AF28u, 1); }



void f_088231C8(Cpu *c);
void f_0882324C(Cpu *c);

/* (object): freed (0x088231C8 / 0x0882324C) once GAME + 4 is 0; until then the step by +3 from the table. */
static void step_or_free(Cpu *c, gaddr table, void (*free_fn)(Cpu *)) {
    gaddr o = ARG(0);
    uint32_t screen = *H(GAME + 4);
    c->r[29] -= 0x20;
    if (screen == 0) {
        ARG(1) = 0;
        free_fn(c);
    } else {
        uint32_t fn = *W(table + (uint32_t)*B(o + 3) * 4);
        ARG(1) = fn; ARG(2) = table;
        rt_call_indirect(c, fn);
    }
    c->r[29] += 0x20;
}

SFA_FUNC(088BC45C, step_or_free_32_aef8) { step_or_free(c, 0x08A3AEF8u, f_088231C8); }

SFA_FUNC(088BD7D8, step_or_free_42_afc0) { step_or_free(c, 0x08A3AFC0u, f_0882324C); }


#include "step.h"

SFA_FUNC(08892658, step_08892658) { run_step(c, *H(ARG(0) + 8), 0x08A26F50u, 6, 0x08892680u); }

