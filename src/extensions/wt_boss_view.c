/* World Tour's Final Bison as BOSS on World Tour's own screens (Dan, 2026-12-08), and its S-ISM characters
 * by their S-ISM: S-ISM A, C and B on the X-, A- and V-ISM panels (S-A, S-C, S-B on the plates and
 * headers), S-ISM D on A-ISM's alone with BOSS's one plate (S-D) and a pink background of its own.
 *
 * A Final Bison World Tour character (wt_boss.c's kind 1) plays as A-ISM underneath (its record's +2 is
 * 0), so the game shows it as A-ISM. It shows BOSS instead, always: the game can't make one, so there is
 * no look of the game's own to keep, and a Final Bison made earlier shows as one whatever is set now.
 * EX. DISPLAY > ISM PRESENTATION only adds his I-ISM label on the VS screen (below), and outside World
 * Tour the I-ISM wipe every entry character gets (i_ism_display.c).
 *
 * The World Tour map's info panel (0x08841214, task/fight_round.c): the game writes the ISM as one letter
 * (X / A / V, the table 0x08A12AC0 by record +2) in font 2 at (0xE0, 0x18); the "-ISM" after it is in
 * the panel's picture. Its letter becomes BOSS in X-ISM's red, over a patch of the panel's colour that
 * covers the letter and the "-ISM" (chartags.c draws it at the start of the text pass). The ISM's level after it stays:
 * it is the ISM the character plays and earns on.
 *
 * The record screen (SET UP, ENTRY VIEW: 0x0951CE28, its record at +16) shows the three ISM plates as one
 * picture, each with its level, EXP and the EXP to the next level (0x08842108's texts). For a Final Bison
 * the second and third plates are covered over; the top one has its "X ism" covered and BOSS written
 * there, with A-ISM's level and EXP (the ISM it plays and earns on) moved up into it; no plate is shaded
 * and the cursor stays on the top one. In SET UP up / down no longer move the ISM cursor for a Final
 * Bison (0x0883CABC: cheats_unlocks_wt_ism_lock, with or without ISM PRESENTATION), so confirming keeps
 * him A-ISM. */
#include "rt.h"
#include "ext_features.h"
#include <stdio.h>
#include <string.h>

int wt_boss_record_kind(uint32_t rec);      /* wt_boss.c: 1 a Final Bison, 2 - 5 S-ISM C, B, A, D */
int wt_boss_solo(int kind);                 /* wt_boss.c: Final Bison or S-ISM D (one plate, its own table) */
int wt_boss_playing_kind(void);             /* wt_boss.c: World Tour's character, or EDIT MODE's */
int saves_tag_record_info(Cpu *c, uint32_t a0, int after);   /* chartags.c: the record screen's icons */
void f_08821424(Cpu *c);                    /* an object handed on to be drawn */
void chartags_patch(int x, int y, int w, int h, uint32_t argb, float layer);   /* chartags.c */
int wt_boss_combined_exp(uint32_t rec);     /* wt_boss.c: a Final Bison levelling on his own EXP table */
int wt_boss_is_sism(int kind);              /* wt_boss.c: an S-ISM character's kind */
int wt_sism_panel(int kind);                /* wt_boss.c: its panel (-1 X, 0 A, 1 V) */
int wt_sism_base(int kind);                 /* wt_boss.c: the ISM it plays */
int wt_sism_available(void);                /* wt_boss.c: the Anthology's S-ISMs there */
void wt_sism_panel_chosen(int panel);       /* wt_boss.c: SET UP put it on another panel */
void wt_sism_record_panel(uint32_t rec);    /* wt_boss.c: its record on its panel */
uint32_t wt_boss_exp_needed(int level);     /* wt_boss.c: that EXP for a level */
void f_08842014(Cpu *c);                    /* (buffer, value, width): the value right-aligned */
void f_089E0B64(Cpu *c);                    /* the screen's clear colours (top, top, bottom) */

#define WT_FINAL_BISON 1
#define WT_SISM_D     5
#define GAME          0x08E75910u
#define G_SIDE        53                    /* s8: bit 0, the player's side */
#define G_MODE        114
#define MODE_WORLD_TOUR 3
#define FIGHTER(k)    (0x092E3EA0u + 0x498u * (uint32_t)(k))
#define F_RECORD      784                   /* u32: the side's 0x354-byte record */
#define REC_ISM       2                     /* s8: -1 X-ISM, 0 A-ISM, 1 V-ISM (as an index into the letters: +1) */
#define TEXT_QUEUE    0x092DF240u           /* 96 requests of 16 bytes (text/queue.c) */
#define TEXT_QUEUE_N  96
#define TQ_FONT       1
#define TQ_COLOUR     2
#define TQ_DEPTH      3                     /* the depth's index: 0x08812520 draws at 0x08AE03B8[+3] (2, 4, .. 16) */
#define TQ_X          4
#define TQ_Y          6
#define TQ_STRING     8
#define ISM_LETTERS   0x08A12AC0u           /* "X\0A\0V\0" */
#define MAP_ISM_X     0xE0
#define MAP_ISM_Y     0x18
#define TC_RED        1                     /* X-ISM's red, as the select box's BOSS (anthology_select.c) */

/* BOSS in guest memory, once */
static uint32_t boss_text(void) {
    static uint32_t t;
    if (!t && (t = rt_alloc_ext(8, 4, "wt boss text")) != 0) memcpy(HOST(t), "BOSS", 5);
    return t;
}
/* the S-ISMs' names and colours by panel (+1): S-ISM A red on X-ISM's, C green on A-ISM's, B blue on
   V-ISM's (the select box's, anthology_select.c). "S-ISM A" is too wide for the plates (it runs into the
   cursor and the picture's "Lv") and for the headers' room, so S-A, S-C and S-B there (Dan's fallback). */
#define TC_GREEN      4
#define TC_BLUE       6
#define TC_PINK       7                     /* S-ISM D's (the select box's) */
static const int sism_colour[3] = { TC_RED, TC_GREEN, TC_BLUE };
static uint32_t sism_text(int panel) {
    static uint32_t t;
    if (!t && (t = rt_alloc_ext(32, 4, "wt sism text")) != 0)
        for (int k = 0; k < 4; k++) memcpy(HOST(t + 8u * (uint32_t)k), k == 0 ? "S-A" : k == 1 ? "S-C" : k == 2 ? "S-B" : "S-D", 4);
    return t ? t + 8u * (uint32_t)(panel + 1) : 0;
}
static int in_guest(uint32_t rec) { return rec >= 0x08800000u && rec < 0x0A000000u; }
static int sism_record(uint32_t rec) { return in_guest(rec) && wt_boss_is_sism(wt_boss_record_kind(rec)); }
/* a record with one plate: Final Bison's or S-ISM D's */
static int solo_record(uint32_t rec) { return in_guest(rec) && wt_boss_solo(wt_boss_record_kind(rec)); }
/* a kind's label and colour on the plates and headers: BOSS red, S-D pink, S-A / S-C / S-B by the panel */
static uint32_t boss_text(void);
static uint32_t kind_text(int kind) {
    return kind == WT_FINAL_BISON ? boss_text() : kind == WT_SISM_D ? sism_text(2) : sism_text(wt_sism_panel(kind));
}
static int kind_colour(int kind) {
    return kind == WT_FINAL_BISON ? TC_RED : kind == WT_SISM_D ? TC_PINK : sism_colour[wt_sism_panel(kind) + 1];
}
static uint32_t player_record(void) {
    uint32_t f = (RB(GAME + G_SIDE) & 1) ? FIGHTER(0) : FIGHTER(1);   /* (as 0x08841214 picks it) */
    return RW(f + F_RECORD);
}
/* a World Tour record shown by its kind: Final Bison or an S-ISM character */
static int showing_kind(uint32_t rec) {
    if ((int8_t)RB(GAME + G_MODE) != MODE_WORLD_TOUR || !in_guest(rec)) return 0;
    int kind = wt_boss_record_kind(rec);
    return kind == WT_FINAL_BISON || wt_boss_is_sism(kind) ? kind : 0;
}

/* ---- the map's info panel: the patch and BOSS, places on the 480 x 272 screen ---- */
/* (patch places on this screen: x 1.23 times as wide, 54 pixels left; y 0.92 times as tall) */
#define MAP_PATCH_X   272                   /* the letter's left to "-ISM"'s right, clear of "Lv" (screen 281..350) */
#define MAP_PATCH_Y   29                    /* (screen 29..45, above the panel's edge) */
#define MAP_PATCH_W   56
#define MAP_PATCH_H   18
#define MAP_PATCH_COLOUR 0xFF5A6B9Cu        /* the panel's flat blue there (90, 107, 156) */
#define HEADER_FONT   1                     /* smaller than the letter's font 2: BOSS fits the letter and "-ISM" */
#define SISM_FONT     HEADER_FONT          /* the S-ISMs' names, as BOSS */
#define HEADER_DX     12                    /* BOSS centred where "A-ISM" was, on the "Lv" line */
#define HEADER_DY     (-1)
#define MAP_PATCH_LAYER 13.0f              /* the panel's picture and its text are at 12 (+3 = 5): the patch over */
#define BOSS_DEPTH    6                     /* the picture, BOSS (14) over the patch */
/* the header's ISM letter (font 2 at (0xE0, 0x18), the letter its table gives by the record's +2) as
   `text` in `colour`, over a patch on `layer` that hides the letter and the picture's "-ISM" (the text's
   depth index `depth` puts it over the patch) */
static void header_label(uint32_t rec, uint32_t letters, uint32_t text, int colour, int depth, uint32_t patch, float layer, int font) {
    uint32_t letter = letters + 2u * (uint32_t)(int8_t)RB(rec + REC_ISM);
    for (uint32_t i = 0; i < TEXT_QUEUE_N; i++) {
        uint32_t q = TEXT_QUEUE + 16 * i;
        if (!RB(q) || RW(q + TQ_STRING) != letter || (int16_t)RH(q + TQ_X) != MAP_ISM_X || (int16_t)RH(q + TQ_Y) != MAP_ISM_Y) continue;
        WW(q + TQ_STRING, text); WB(q + TQ_COLOUR, (uint32_t)colour); WB(q + TQ_DEPTH, (uint32_t)depth);
        WB(q + TQ_FONT, (uint32_t)font); WH(q + TQ_X, MAP_ISM_X + HEADER_DX); WH(q + TQ_Y, MAP_ISM_Y + HEADER_DY);
        chartags_patch(MAP_PATCH_X, MAP_PATCH_Y, MAP_PATCH_W, MAP_PATCH_H, patch, layer);
        return;
    }
}
int ism_presentation_wt_map_info(Cpu *c, uint32_t a0, int after) {   /* 0x08841214 */
    (void)c; (void)a0;
    if (!after) return 0;
    uint32_t rec = player_record();
    int kind = showing_kind(rec);
    if (!kind) return 0;
    if (wt_boss_is_sism(kind)) wt_sism_record_panel(rec);   /* (an S-ISM character: on its panel) */
    uint32_t t = kind_text(kind);
    if (t) header_label(rec, ISM_LETTERS, t, kind_colour(kind), BOSS_DEPTH, MAP_PATCH_COLOUR, MAP_PATCH_LAYER, kind == WT_FINAL_BISON ? HEADER_FONT : SISM_FONT);
    return 0;
}

/* ---- the results screen after a World Tour win: its header, as the map's ---- */
#define RESULTS_LETTERS 0x08A12478u         /* 0x0883F6C0's ISM letters, by the record's +2 */
#define RESULTS_PATCH_LAYER 17.0f          /* its picture under 17, its text at 16 (+3 = 7) */
#define RESULTS_PATCH_COLOUR 0xFF636B8Cu      /* its panel's blue grey (99, 107, 140), greyer than the map's */
#define RESULTS_BOSS_DEPTH 8                /* 17: over the patch, which is drawn first */
int ism_presentation_wt_results_info(Cpu *c, uint32_t a0, int after) {   /* 0x0883F6C0 */
    (void)c; (void)a0;
    if (!after) return 0;
    uint32_t rec = player_record();
    int kind = showing_kind(rec);
    uint32_t t = kind ? kind_text(kind) : 0;
    if (t) header_label(rec, RESULTS_LETTERS, t, kind_colour(kind), RESULTS_BOSS_DEPTH, RESULTS_PATCH_COLOUR, RESULTS_PATCH_LAYER, kind == WT_FINAL_BISON ? HEADER_FONT : SISM_FONT);
    return 0;
}

/* The results screen's EXP panel and its level-up panel name the ISM in text, the letter written into the
   game's own strings: "A-ISM EXP" (0x08A12508, from 0x0883FAE0), "A-ISM LEVEL UP!" (0x08A12554) and
   "A-ISM LEVEL  2" (0x08A12564, its level in the last two places, under TOTAL LEVEL's), both from 0x08840018.
   For a Final Bison they read BOSS EXP, BOSS LEVEL UP! and BOSS LEVEL  2, the level where it was (Dan,
   2026-12-08); for an S-ISM character its S-ISM's name: S-ISM A EXP, S-ISM A LEVEL UP! and S-ISM A LEVEL
   2, its level two places on, and TOTAL LEVEL's under it (0x08A12573, from the same) with it. These texts
   are the game's English in every language. Called by translations.c's game_text hook, before anything
   else: 1 when it has put ours in. */
#define RESULTS_EXP_LABEL   0x08A12508u
#define RESULTS_LEVEL_UP    0x08A12554u
#define RESULTS_LEVEL       0x08A12564u
#define RESULTS_TOTAL       0x08A12573u
#define ISM_WORD_LEN        5                   /* "A-ISM" */
#define LEVEL_DIGITS_AT     12
int ism_presentation_wt_results_text(Cpu *c, uint32_t s) {
    static const struct { uint32_t text, from; } texts[] = {
        { RESULTS_EXP_LABEL, 0x0883FCB8u }, { RESULTS_LEVEL_UP, 0x08840300u }, { RESULTS_LEVEL, 0x0884031Cu },
        { RESULTS_TOTAL, 0x08840338u },
    };
    static uint32_t bufs[4];
    int i = 0;
    while (i < 4 && (texts[i].text != s || texts[i].from != c->r[31])) i++;
    int kind = i < 4 ? showing_kind(player_record()) : 0;
    if (!kind) return 0;
    const char *name = kind == WT_FINAL_BISON ? "BOSS" : kind == WT_SISM_D ? "S-ISM D"
                     : wt_sism_panel(kind) < 0 ? "S-ISM A" : wt_sism_panel(kind) > 0 ? "S-ISM B" : "S-ISM C";
    int shift = (int)strlen(name) - ISM_WORD_LEN;   /* the level's places on (BOSS: one back, kept by a space) */
    if (s == RESULTS_TOTAL && shift <= 0) return 0;
    if (!bufs[i] && (bufs[i] = rt_alloc_ext(24, 4, "wt boss results text")) == 0) return 0;
    const char *en = (const char *)HOST(s);
    size_t n = strnlen(en, 20);
    if (n <= ISM_WORD_LEN) return 0;
    char t[24];
    if (s == RESULTS_TOTAL)                 /* TOTAL LEVEL's level as far on as the S-ISM's */
        snprintf(t, sizeof t, "%.*s%*s%s", LEVEL_DIGITS_AT, en, shift, "", n > LEVEL_DIGITS_AT ? en + LEVEL_DIGITS_AT : "");
    else if (s == RESULTS_LEVEL && n > LEVEL_DIGITS_AT)   /* (BOSS: one more space before the level, in its place) */
        snprintf(t, sizeof t, "%s%.*s%s%s", name, LEVEL_DIGITS_AT - ISM_WORD_LEN, en + ISM_WORD_LEN, shift < 0 ? " " : "", en + LEVEL_DIGITS_AT);
    else
        snprintf(t, sizeof t, "%s%s", name, en + ISM_WORD_LEN);
    memcpy(HOST(bufs[i]), t, strlen(t) + 1);
    c->r[4] = bufs[i];
    return 1;
}

/* ---- the record screen (SET UP, ENTRY VIEW) ---- */
#define RECORD_SCREEN 0x0951CE28u           /* +16 the record, +24 the ISM cursor (0 X, 1 A, 2 V) */
#define RS_RECORD     16
#define RS_ISM_ROW    24
#define CURSOR_YS     0x08A12BC4u           /* s16 by the ISM cursor: the cursor's place */
#define PADS          0x08E75BA0u           /* the pads: +12 side 1's, +56 side 2's */
#define PAD_UP        8
#define PAD_DOWN      4
#define PAD_CONFIRM   0x8080
#define ROW_A         1                     /* the cursor on A-ISM: confirming keeps the record's +2 at 0 */
/* 0x08842108's texts (the left half: x under 0xC0): each plate's level at y 0x5A / 0x77 / 0x94, its EXP row at
   0x6B / 0x88 / 0xA5 */
#define REC_TEXT_X_MAX 0xC0
#define ROW1_LEVEL_Y  0x5A
#define ROW1_EXP_Y    0x6B
#define ROW2_LEVEL_Y  0x77
#define ROW2_EXP_Y    0x88
#define ROW3_LEVEL_Y  0x94
#define ROW3_EXP_Y    0xA5
/* patch places: this screen's are drawn 1.25 times as wide, 59 pixels left (x 79 is the screen's 40); y as they are */
#define PLATES_X      59                    /* the second and third plates, inside the frame (screen 15..233, 142..214) */
#define PLATES_Y      142
#define PLATES_W      175
#define PLATES_H      80
#define PLATES_COLOUR 0u                    /* chartags.c's CHARTAGS_BACKGROUND: the screen's own background (green, or red for him) */
#define BOSS_X        36                    /* BOSS, in text places */
#define BOSS_Y        91                    /* on the "Lv 1" line, clear of the EXP row */
#define BOSS_FONT     1

static uint32_t screen_record(void) { return RW(RECORD_SCREEN + RS_RECORD); }
/* the record screen's record: one plate (Final Bison, S-ISM D), or three S-ISM plates (A, C, B) */
static int boss_screen(void) { return solo_record(screen_record()); }
static int sism_screen(void) { return sism_record(screen_record()) && !solo_record(screen_record()); }

/* A-ISM's "EXP to the next level" on the record screen (0x08842108's text for the second plate, a
   0x08842014 number of 8): for a Final Bison levelling on his own table, that table's EXP (with or
   without ISM PRESENTATION) */
#define REC_TEXTS     0x08A12C54u           /* 0x08842108's text pointers */
#define RT_NEXT_A     48                    /* A-ISM's next-level text */
#define REC_LEVEL     4
#define REC_LEVEL_A   6
#define LEVEL_MAX     31
static void record_next_exp(Cpu *c) {
    uint32_t rec = screen_record();
    if (!wt_boss_combined_exp(rec) || RB(rec + REC_LEVEL_A) >= LEVEL_MAX || RB(rec + REC_LEVEL) >= LEVEL_MAX) return;
    uint32_t a0 = c->r[4], a1 = c->r[5], a2 = c->r[6], ra = c->r[31];
    c->r[4] = RW(REC_TEXTS + RT_NEXT_A); c->r[5] = wt_boss_exp_needed(RB(rec + REC_LEVEL_A)); c->r[6] = 8;
    f_08842014(c);
    c->r[4] = a0; c->r[5] = a1; c->r[6] = a2; c->r[31] = ra;
}


/* An S-ISM character's plates: each names its S-ISM where the picture's "X ism" / "A ism" / "V ism" was
   (the labels picture drawn without them, below), in its colour */
#define SISM_DY       29                    /* the plates' rows, 0x77 - 0x5A apart */
#define REC_TEXT_DEPTH 5                    /* 0x08842108's texts' +3 */
void f_0880A6CC(Cpu *c);                    /* queues text (a0 text, a1 font, a2 x, a3 y, t0 colour) */
static void sism_labels(Cpu *c) {
    uint32_t keep[8], ra = c->r[31];
    memcpy(keep, &c->r[4], sizeof keep);
    for (int panel = -1; panel <= 1; panel++) {
        uint32_t t = sism_text(panel);
        if (!t) break;
        c->r[4] = t; c->r[5] = BOSS_FONT; c->r[6] = BOSS_X; c->r[7] = (uint32_t)(BOSS_Y + SISM_DY * (panel + 1));
        c->r[8] = (uint32_t)sism_colour[panel + 1]; c->r[31] = 0x08842160u; f_0880A6CC(c);
        if (c->r[2]) WB(c->r[2] + TQ_DEPTH, REC_TEXT_DEPTH);
    }
    memcpy(&c->r[4], keep, sizeof keep); c->r[31] = ra;
}

/* 0x08842108, the record's texts (wrapped here for both: chartags.c's icons with Enhanced saves) */
int ism_presentation_record_info(Cpu *c, uint32_t a0, int after) {
    if (FEATURE(SAVES)) saves_tag_record_info(c, a0, after);
    if (after) record_next_exp(c);
    if (after && sism_screen()) { sism_labels(c); return 0; }
    if (!after || !boss_screen()) return 0;
    int kind = wt_boss_record_kind(screen_record());
    uint32_t boss = kind_text(kind);
    if (!boss) return 0;
    for (uint32_t i = 0; i < TEXT_QUEUE_N; i++) {
        uint32_t q = TEXT_QUEUE + 16 * i;
        if (!RB(q) || (int16_t)RH(q + TQ_X) >= REC_TEXT_X_MAX) continue;
        switch ((int16_t)RH(q + TQ_Y)) {
        case ROW1_LEVEL_Y:                  /* X-ISM's level: the BOSS label */
            WW(q + TQ_STRING, boss); WB(q + TQ_FONT, BOSS_FONT); WB(q + TQ_COLOUR, (uint32_t)kind_colour(kind));
            WH(q + TQ_X, BOSS_X); WH(q + TQ_Y, BOSS_Y); WB(q + TQ_DEPTH, BOSS_DEPTH);
            break;
        case ROW1_EXP_Y: case ROW3_LEVEL_Y: case ROW3_EXP_Y: WB(q, 0); break;   /* X-ISM's and V-ISM's rows gone */
        case ROW2_LEVEL_Y: WH(q + TQ_Y, ROW1_LEVEL_Y); break;                 /* A-ISM's up into the top plate */
        case ROW2_EXP_Y:   WH(q + TQ_Y, ROW1_EXP_Y); break;
        }
    }
    chartags_patch(PLATES_X, PLATES_Y, PLATES_W, PLATES_H, PLATES_COLOUR, MAP_PATCH_LAYER);
    return 0;
}

/* The plates' labels ("X ism  Lv", "A ism  Lv", "V ism  Lv") are a picture of their own over the plates (sprite
   set 29's picture 32, 5 x 5 cells): for a Final Bison it is drawn from a copy without the top row's
   "X ism" (its first three cells), so the plate shows through and BOSS takes its place (0x0880E150) */
#define LABELS_SET    29
#define LABELS_PIC    32
#define MENU_SPRITES  0x08E75AD8u           /* picture lists by sprite set */
#define PIC_COLS      4
#define PIC_ROWS      5
#define CELL_EMPTY    0xFF
#define X_ISM_CELLS   3                     /* the top row's first three cells */
/* the cells of "X ism", "A ism" and "V ism": the first three of rows 0, 2 and 4, and row 3's first two
   (the foot of A's) */
static int ism_cell(int k) { int r = k / 5, col = k % 5; return (r == 0 || r == 2 || r == 4) ? col < 3 : r == 3 && col < 2; }
static uint32_t labels_copy(uint32_t list, uint32_t pic, int all);
static uint32_t labels_without_x(uint32_t list, uint32_t pic) { return labels_copy(list, pic, 0); }
static uint32_t labels_copy(uint32_t list, uint32_t pic, int all) {
    static uint32_t copies[2], for_list[2];
    uint32_t copy = copies[all];
    if (copy && for_list[all] == list) return copy;
    int cols = RB(pic + PIC_COLS), rows = RB(pic + 5);
    uint32_t n = 12u + 3u * (uint32_t)(cols * rows);
    uint32_t m = copy ? copy : rt_alloc_ext(n + 64, 16, all ? "wt sism labels" : "wt boss labels");
    if (!m) return 0;
    memcpy(HOST(m), HOST(pic), 12);
    uint32_t from = list + RW(pic), to = m + 12;
    for (int k = 0; k < cols * rows; k++) {
        if (RB(from) == CELL_EMPTY) { WB(to++, CELL_EMPTY); from++; continue; }
        if (all ? ism_cell(k) : k < X_ISM_CELLS) WB(to++, CELL_EMPTY);
        else { WB(to, RB(from)); WB(to + 1, RB(from + 1)); WB(to + 2, RB(from + 2)); to += 3; }
        from += 3;
    }
    WW(m, m + 12 - list);                   /* its cells, from the list as the game counts them */
    copies[all] = m; for_list[all] = list;
    return m;
}
int anthology_draw_picture(Cpu *c, uint32_t ds, int after);   /* anthology.c */
/* 0x0880E150 (a0 draw state, a1 sprite, a2 picture, a3 its list): ours, then Anthology's */
int freeplus_picture(Cpu *c, uint32_t ds, int after);    /* freeplus.c: its select screen's labels */
int ism_presentation_draw_picture(Cpu *c, uint32_t ds, int after) {
    if (FEATURE(EXTRA_MODES) && freeplus_picture(c, ds, after)) return 1;   /* (a box SIDE SELECT shows itself) */
    uint32_t list = c->r[7], pic = c->r[6];
    if (!after && list && list == RW(MENU_SPRITES + 4u * LABELS_SET) && pic == list + 12u * LABELS_PIC && (boss_screen() || sism_screen())) {
        uint32_t copy = boss_screen() ? labels_without_x(list, pic) : labels_copy(list, pic, 1);
        if (copy) c->r[6] = copy;
    }
    return FEATURE(ANTHOLOGY) ? anthology_draw_picture(c, ds, after) : 0;
}

/* 0x08842E08: a plate's shade (shown on the plates the cursor is not on): none for a Final Bison */
int ism_presentation_wt_plate_shade(Cpu *c, uint32_t obj, int after) {
    (void)c;
    if (after && boss_screen()) WB(obj + 93, 0);
    return 0;
}

/* 0x08841BDC: the ISM cursor's place by the cursor: on the top plate for a Final Bison */
int ism_presentation_wt_plate_cursor(Cpu *c, uint32_t obj, int after) {
    if (after || !boss_screen()) return 0;
    WH(obj + 22, RH(CURSOR_YS));
    c->r[4] = obj; c->r[31] = 0x08841C0Cu; f_08821424(c);
    return 1;
}

/* 0x0883CABC, SET UP's ISM cursor: a Final Bison stays on A-ISM (up / down do nothing) */
int cheats_unlocks_wt_ism_lock(Cpu *c, uint32_t m, int after) {
    (void)c;
    if (after || m != RECORD_SCREEN || !solo_record(screen_record())) return 0;
    WB(m + RS_ISM_ROW, ROW_A);
    uint32_t pads = RW(PADS + ((RB(GAME + G_SIDE) & 1) ? 12u : 56u)) & 0xFFFF;
    return (pads & (PAD_UP | PAD_DOWN)) && !(pads & PAD_CONFIRM);
}

/* 0x0883FAE0, the results screen's EXP rows (screen +6 0: the next level's EXP is the 8 characters at
   0x08A124EA): a Final Bison's, from his table */
#define RESULTS_NEXT  0x08A124EAu
#define RSC_MAXED     6
int cheats_unlocks_wt_results_next(Cpu *c, uint32_t s, int after) {
    (void)c;
    uint32_t rec = player_record();
    if (!after || RB(s + RSC_MAXED) != 0 || !wt_boss_combined_exp(rec) || RB(rec + REC_LEVEL_A) >= LEVEL_MAX) return 0;
    char t[12];
    snprintf(t, sizeof t, "%8u", (unsigned)wt_boss_exp_needed(RB(rec + REC_LEVEL_A)));
    memcpy(HOST(RESULTS_NEXT), t, 8);       /* (as the game writes it: right-aligned, spaces before) */
    return 0;
}

/* 0x0883CE48 (record): the record screen's background by the record's ISM (SET UP / ENTRY VIEW, set up
   and on SET UP's confirm): a Final Bison's in X-ISM's red, his record staying A-ISM, and an S-ISM D's in
   a pink of its own (Dan, 2026-12-08: as X-ISM's red runs, the S wipe's pink, i_ism_display.c); always,
   with or without ISM PRESENTATION */
#define X_ISM_TOP     0xFF800000u           /* (0x0883CE48's colours for a record below zero) */
#define X_ISM_BOTTOM  0xFF100000u
#define PINK_TOP      0xFF8C2073u           /* (0xAARRGGBB as X-ISM's: the wipe's pink, PINK[9], to near black) */
#define PINK_BOTTOM   0xFF180012u
static void solo_colours(int kind, uint32_t *top, uint32_t *bottom) {
    *top = kind == WT_SISM_D ? PINK_TOP : X_ISM_TOP; *bottom = kind == WT_SISM_D ? PINK_BOTTOM : X_ISM_BOTTOM;
}
int ism_presentation_wt_screen_colours(Cpu *c, uint32_t rec, int after) {
    if (after) return 0;
    if (sism_record(rec)) {                 /* an S-ISM character on its panel (new, its first fight to come;
                                               or SET UP's confirm, below), the screen's ISM cursor with it */
        wt_sism_record_panel(rec);
        if (rec == screen_record()) WB(RECORD_SCREEN + RS_ISM_ROW, (uint32_t)((int8_t)RB(rec + REC_ISM) + 1));
    }
    if (!solo_record(rec)) return 0;
    uint32_t ra = c->r[31], top, bottom;
    solo_colours(wt_boss_record_kind(rec), &top, &bottom);
    c->r[4] = top; c->r[5] = top; c->r[6] = bottom; c->r[31] = 0x0883CE6Cu;
    f_089E0B64(c);
    c->r[31] = ra;
    return 1;
}

/* 0x089E0B64 (top, top, bottom: the screen's clear colours), from EDIT MODE's stat editor (0x088D4430,
   its A-ISM call at 0x088D461C; it picks them by the record's ISM): a Final Bison's in X-ISM's red, as on
   SET UP, whether EDIT MODE came from ENTRY MODE's slot, after World Tour or made in EDIT MODE itself;
   always, as SET UP */
#define EDIT_A_ISM_COLOURS 0x088D461Cu
uint32_t saves_edit_record(void);           /* saves.c: the ENTRY slot EDIT MODE edits, or 0 */
int ism_presentation_wt_edit_colours(Cpu *c, uint32_t a0, int after) {
    (void)a0;
    if (after || c->r[31] != EDIT_A_ISM_COLOURS) return 0;
    int kind = wt_boss_playing_kind();      /* (an ENTRY slot's, or a new character's) */
    if (!wt_boss_solo(kind)) return 0;
    uint32_t top, bottom;
    solo_colours(kind, &top, &bottom);
    c->r[4] = top; c->r[5] = top; c->r[6] = bottom;
    return 0;
}

/* ---- the fight: a Final Bison plays World Tour on the boss's rules (fighter +371 2), and the game shows
   such a fighter as a boss: no ISM label under his name on the VS screen (0x08898F5C marks him out), and
   in the fight the boss's gauge frame (0x0888DB10: 0x1D8 / 0x1DF) without the "I-ISM Lv" over it that
   every World Tour character has (Dan, 2026-12-08). Around those two the fighter's +371 is the ISM's
   (+386), as for any World Tour character, and put back after: the gauge always, the VS label always
   too (I-ISM, as any made character: Dan, 2026-12-11; with ISM PRESENTATION only before). The wipe into the
   fight is X-ISM's in World Tour, an ENTRY's I elsewhere with ISM PRESENTATION (i_ism_display.c, by
   wt_boss_fighter). ---- */
#define F_RULES       371                   /* s8: 2 the boss's rules */
#define F_ISM         386
#define BOSS_RULES    2
/* the fighter is a Final Bison: in World Tour by his record (+784); in the other modes a Final Bison ENTRY
   (wt_boss.c, GitHub issue 5), so his gauge keeps the "I-ISM Lv" an ENTRY shows there too */
int wt_boss_fighter_kind(uint32_t fighter);     /* wt_boss.c */
int wt_boss_fighter(uint32_t f) {
    if ((int8_t)RB(GAME + G_MODE) != MODE_WORLD_TOUR) return wt_boss_fighter_kind(f) == WT_FINAL_BISON;
    uint32_t rec = RW(f + F_RECORD);
    return rec >= 0x08800000u && rec < 0x0A000000u && RB(rec) && wt_boss_record_kind(rec) == WT_FINAL_BISON;
}
static uint32_t held_at[3]; static uint8_t held_rules[3]; static int held_n;
static void rules_as_ism(uint32_t f) {
    if (held_n >= 3 || !wt_boss_fighter(f) || (int8_t)RB(f + F_RULES) != BOSS_RULES) return;
    held_at[held_n] = f; held_rules[held_n++] = RB(f + F_RULES);
    WB(f + F_RULES, RB(f + F_ISM));
}
static void rules_back(void) {
    while (held_n > 0) { held_n--; WB(held_at[held_n] + F_RULES, held_rules[held_n]); }
}
/* 0x0888DB10, the fight's status display laid out (its fighters 1 - 3) */
int ism_presentation_wt_gauge(Cpu *c, uint32_t o, int after) {
    (void)c; (void)o;
    if (after) { rules_back(); return 0; }
    held_n = 0;
    for (uint32_t k = 0; k < 3; k++) rules_as_ism(FIGHTER(k));
    return 0;
}
/* 0x08898F5C, the VS screen's name banner (its fighter at +92; set up on its first frame, +5 0):
   ours around Anthology's (anthology_rules.c: an S-ISM's label) */
int anthology_vs_banner(Cpu *c, uint32_t o, int after);
int ism_presentation_vs_banner(Cpu *c, uint32_t o, int after) {
    static int held;
    if (!after) {
        held = 0;
        if (RB(o + 5) == 0) { held_n = 0;   /* (I-ISM under a made Final Bison whatever ISM PRESENTATION is: Dan, 2026-12-11) */
                              rules_as_ism(RW(o + 92)); held = held_n; }
        return FEATURE(ANTHOLOGY) ? anthology_vs_banner(c, o, 0) : 0;
    }
    if (FEATURE(ANTHOLOGY)) anthology_vs_banner(c, o, 1);
    if (held) { held_n = held; rules_back(); held = 0; }
    return 0;
}

/* 0x0883CD5C (screen, record), SET UP's ISM confirmed: an S-ISM character takes the panel's S-ISM
   (wt_boss.c), and with the S-ISMs there the game's confirm goes by the ISM it plays (the cursor moved to
   it meanwhile): the fighter's ISM and its X-ISM character by that; the record's panel and the cursor
   come back as the screen's colours are set (0x0883CE48, above) */
int ism_presentation_wt_sism_confirm(Cpu *c, uint32_t m, int after) {
    uint32_t rec = c->r[5];
    if (after || m != RECORD_SCREEN || !sism_record(rec) || solo_record(rec)) return 0;   /* (S-ISM D stays on A-ISM's) */
    int panel = (int8_t)RB(m + RS_ISM_ROW) - 1;
    if (panel < -1 || panel > 1) return 0;
    wt_sism_panel_chosen(panel);
    if (wt_sism_available()) WB(m + RS_ISM_ROW, (uint32_t)(wt_sism_base(wt_boss_record_kind(rec)) + 1));
    return 0;
}
