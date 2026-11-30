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
    c->r[4] = t;   /* left in a0 as the original leaves it */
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
    gaddr s16 = c->r[16], s17 = c->r[17], s18 = c->r[18];
    c->r[29] -= 0x20;
    ranking_start(c, task);
    c->r[29] += 0x20;
    c->r[16] = s16; c->r[17] = s17; c->r[18] = s18;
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
static uint32_t bcd(Cpu *c, uint32_t n) { ARG(0) = n; f_088212F4(c); return c->r[2]; }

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
