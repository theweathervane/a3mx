/* ARCADE MODE+ (EX. MODE MENU's first tile, exmodemenu.c; feature EXTRA_MODES; 0.338.0, Dan 12 Dec): ARCADE
 * MODE as the game has it, on the arcade's 12-stage ladder. The PSP keeps the ladder's pictures for stages 11
 * and 12 (select_u.pac, set 8: the VS screen's stage boxes 390 - 401 and 402 - 413, in the table 0x08A2B1F4)
 * and its banner heights for a 12-fight ladder (0x08A2B2D8), but ARCADE MODE never goes past fight 10.
 *
 * The tile starts ARCADE MODE (mode 0) with this file's flag on (arcadeplus_on). The ladder (Dan, 12 Dec):
 *
 *     stage  1 - 4   the CPU's picks, as the game makes them   (the game's fights 1 - 4)
 *     stage  5       a character at random                     (plays as the game's fight 4)
 *     stage  6       the rival, the mid-boss                   (the game's fight 5)
 *     stage  7 - 9   the CPU's picks                           (the game's fights 6 - 8)
 *     stage 10       a character at random                     (plays as the game's fight 8)
 *     stage 11       the second boss                           (the game's fight 9)
 *     stage 12       the final boss                            (the game's fight 10)
 *
 * The two new stages' characters are never one already on the ladder, nor of the kind of the stages beside
 * them, nor in the player's character's list of the ones the CPU never picks (the game's own rules,
 * cpu_pick_random). Each stage plays exactly as the game's fight it copies (right column): the computer's
 * difficulty, its ISM, the music, the bosses' special fights and endings ("the bosses feel exactly as they
 * do now", Dan): arcadeplus_fight gives that fight to the game's code that goes by the fight's number
 * (task/fight.c, fight_round.c, fight_tune.c, fighter/handicaps.c, misc.c). The ladder itself (BATTLE + 72,
 * the last fight: 11) and what is drawn by the fight's number (the VS screen's stage box and banner, the
 * STAGE number) use the stage. The ladder screen also comes before stages 11 and 12, which the game skips
 * for its boss stages (arcadeplus_ladder_before_bosses, Dan 12 Dec); the fights themselves are unchanged.
 *
 * The VS screen's column of beaten opponents is the game's ten icons (0x08A282C6, with another table after
 * it): ARCADE MODE+'s twelve are a table of its own, drawn as the game's row is (arcadeplus_icon_row_start,
 * arcadeplus_icons_fill).
 *
 * There is no ranking of ARCADE MODE+ (Dan, 12 Dec: a SCORE RANKING+ later, for every new mode): a finished
 * run asks for no name, and is a line in saves/arcade_plus_scores.txt (arcadeplus_ranking), as 2X DRAMATIC
 * BATTLE's clears are in 2x_scores.txt.
 *
 * Every hook returns at once unless ARCADE MODE+ is on, so ARCADE MODE runs its PSP paths untouched. */
#include "rt.h"
#include "ext_features.h"
#include <string.h>
#include <stdio.h>
#include <time.h>

#define GAME          0x08E75910u
#define G_PLAYERS     57                    /* s8: bit 0, player 1 fights */
#define G_MODE        0x72                  /* s8: the mode chosen */
#define G_AFTER_29    192                   /* the opponent after character 0x29 */
#define MODE_ARCADE   0
#define BATTLE        0x092E1228u
#define B_FIGHT       20                    /* s16: the fight's number on the ladder, from 0 */
#define B_LAST        72                    /* s16: the ladder's last fight */
#define B_LIST_DONE   70                    /* s8: -1 once the ladder's last fight is won (fight_round.c list_done) */
#define FIGHTER(n)    (0x092E3EA0u + (uint32_t)(n) * 0x498u)
#define F_CHARACTER   338                   /* s8 */

#define STAGES        12
#define GAME_FIGHTS   10                    /* the game's ladder */
#define LAST_FIGHT    (STAGES - 1)
/* each stage's fight on the game's ladder (from 0) */
static const uint8_t AS_GAME[STAGES] = { 0, 1, 2, 3, 3, 4, 5, 6, 7, 7, 8, 9 };
/* the stages that are new: their characters at random */
#define NEW_A         4
#define NEW_B         9

static int on;                              /* chosen on the EX. MODE MENU, until the MODE MENU is back */
void arcadeplus_begin(void) { on = 1; rt_log("arcade+: ARCADE MODE+ starts (the 12-stage ladder)"); }
void arcadeplus_end(void)   { if (on) rt_log("arcade+: back on the MODE MENU"); on = 0; }
int arcadeplus_on(void)     { return on && FEATURE(EXTRA_MODES) && (int8_t)RB(GAME + G_MODE) == MODE_ARCADE; }

/* (task/fight.c, fight_round.c, fight_tune.c, fighter/handicaps.c, misc.c) the fight on the game's ladder
   that ARCADE MODE+'s fight `fight` plays as; `fight` itself outside ARCADE MODE+ */
int arcadeplus_fight(int fight) {
    if (!arcadeplus_on() || fight < 0 || fight >= STAGES) return fight;
    return AS_GAME[fight];
}
/* (task/fight.c win_screen_sub) the ladder screen before the boss stages too (11 and 12; Dan, 12 Dec: the
   game goes from the win straight to a boss's VS screen, so its boxes 11 and 12 would never be seen) */
int arcadeplus_ladder_before_bosses(void) { return arcadeplus_on(); }
/* (task/fight.c) the ladder's last fight: 11 in ARCADE MODE+, `last` outside it */
int arcadeplus_last_fight(int last) { return arcadeplus_on() ? LAST_FIGHT : last; }

/* ---------------------------------------------------------------- the ladder */
#define TAKEN         0x09517988u           /* u8 by fight: its opponent (the game's TAKEN_CHARACTERS) */
#define NOTED         0x095179B0u           /* u8 by fight: its kind, the opponent's ISM (ROUTE_NOTED) */
#define AVOID_LISTS   0x08A0EA24u           /* by character: the characters its CPU never picks, 0xFF ends */
#define CHARACTERS_N  0x2A
void f_08821368(Cpu *c);                    /* (): a random number */
void f_08831798(Cpu *c);                    /* (character): its kind */

static uint32_t call1(Cpu *c, void (*fn)(Cpu *), uint32_t a0) { c->r[4] = a0; fn(c); return c->r[2]; }
static int same(int a, int b) { return a == b || (a == 4 && b == 0x12) || (a == 0x12 && b == 4) || (a == 6 && b == 0x14) || (a == 0x14 && b == 6); }

/* a character at random for stage k of `route`: none on the ladder already (k's own place empty, 0xFF), not
   of the kind of the stages beside it, not in the player's list */
static uint8_t pick_new(Cpu *c, const uint8_t route[STAGES], int k, uint32_t player) {
    uint32_t avoid = RW(AVOID_LISTS + ((uint32_t)(int32_t)(int8_t)RB(player + F_CHARACTER) << 2));
    for (int tries = 0; tries < 1000; tries++) {
        int ch = (int)(call1(c, f_08821368, 0) % CHARACTERS_N), ok = 1;
        for (int j = 0; j < STAGES && ok; j++) if (j != k && route[j] != 0xFF && same(route[j], ch)) ok = 0;
        uint32_t kind = call1(c, f_08831798, (uint32_t)ch);
        if (ok && k > 0 && call1(c, f_08831798, route[k - 1]) == kind) ok = 0;
        if (ok && k < LAST_FIGHT && route[k + 1] != 0xFF && call1(c, f_08831798, route[k + 1]) == kind) ok = 0;
        for (uint32_t i = 0; ok && avoid && RB(avoid + i) != 0xFF; i++) if (RB(avoid + i) == (uint32_t)ch) ok = 0;
        if (ok) return (uint8_t)ch;
    }
    for (int ch = 0; ch < CHARACTERS_N; ch++) {   /* (never reached: some character is always free) */
        int ok = 1;
        for (int j = 0; j < STAGES && ok; j++) if (j != k && route[j] != 0xFF && same(route[j], ch)) ok = 0;
        if (ok) return (uint8_t)ch;
    }
    return 0;
}

/* arcade_route_make (0x0882ECD0, task/fight_round.c), after: the game's ten fights made into the twelve
   stages (AS_GAME), the two new ones picked, each stage's kind (the opponent's ISM) the one of the fight it
   plays as */
static uint32_t route_fighter;
int arcadeplus_route(Cpu *c, uint32_t a0, int after) {
    (void)a0;
    if (!arcadeplus_on()) return 0;
    if (!after) { route_fighter = c->r[6]; return 0; }
    uint32_t keep[8];
    memcpy(keep, &c->r[2], sizeof keep);
    uint8_t game[GAME_FIGHTS], noted[GAME_FIGHTS], route[STAGES], kinds[STAGES];
    for (int i = 0; i < GAME_FIGHTS; i++) { game[i] = (uint8_t)RB(TAKEN + (uint32_t)i); noted[i] = (uint8_t)RB(NOTED + (uint32_t)i); }
    for (int k = 0; k < STAGES; k++) {
        int fresh = k == NEW_A || k == NEW_B;
        route[k] = fresh ? 0xFF : game[AS_GAME[k]];
        kinds[k] = noted[AS_GAME[k]];
    }
    for (int k = 0; k < STAGES; k++) {
        if (k != NEW_A && k != NEW_B) continue;
        route[k] = pick_new(c, route, k, route_fighter);
        if (kinds[k] == 0xFF) {             /* (the game's rule for its stages of that kind) */
            if (route[k] == 4) route[k] = 0x12;
            if (route[k] == 6) route[k] = 0x14;
        }
    }
    for (int k = 0; k < STAGES; k++) {
        WB(TAKEN + (uint32_t)k, route[k]);
        WB(NOTED + (uint32_t)k, kinds[k]);
        if (k > 0 && route[k - 1] == 0x29) WB(GAME + G_AFTER_29, route[k]);
    }
    WH(BATTLE + B_LAST, LAST_FIGHT);
    memcpy(&c->r[2], keep, sizeof keep);
    char line[STAGES * 4 + 1] = "";
    for (int k = 0; k < STAGES; k++) snprintf(line + strlen(line), sizeof line - strlen(line), " %02X", route[k]);
    rt_log("arcade+: the ladder:%s (stages 5 and 10 new)", line);
    return 0;
}

/* ---------------------------------------------------------------- the VS screen's icons */
#define ICON_ROW      0x08A282C6u           /* the game's ten: x, y, picture */
#define ICON_PICTURES 0x08A2B190u           /* u16 by character */
#define ICON_BLANK    0x1EF
#define PIECE_TABLES  0x092E3E98u           /* drawers 1 and 2's piece tables */
#define R_SHOWN       82                    /* s16: how many icons the row shows */
#define R_DRAWER      148                   /* a word: 2, the game's piece table */
#define R_PIECES      156                   /* a word: drawer 6's pieces */
#define DRAWER_OWN    6
void f_08830384(Cpu *c);                    /* (character, fighter): it was beaten */
static uint32_t icons;                      /* twelve pieces and the end */

static int icons_made(void) {
    if (!icons && !(icons = rt_alloc_ext(6 * (STAGES + 1), 4, "ARCADE MODE+ icons"))) return 0;
    int16_t x = (int16_t)RH(ICON_ROW), y0 = (int16_t)RH(ICON_ROW + 2), dy = (int16_t)((int16_t)RH(ICON_ROW + 8) - y0);
    for (uint32_t i = 0; i < STAGES; i++) {
        WH(icons + 6 * i, (uint32_t)(uint16_t)x);
        WH(icons + 6 * i + 2, (uint32_t)(uint16_t)(y0 + dy * (int)i));
        WH(icons + 6 * i + 4, ICON_BLANK);
    }
    WH(icons + 6 * STAGES, 0); WH(icons + 6 * STAGES + 2, 0); WH(icons + 6 * STAGES + 4, 0xC000);   /* the end, not drawn */
    return 1;
}

/* icon_row_start (0x0889F0DC, hud/icon_row.c): on its first step the row draws our twelve (drawer 6: the
   pieces at +156, by the same frame the game's table had) */
static uint32_t row_starting;
int arcadeplus_icon_row_start(Cpu *c, uint32_t bar, int after) {
    (void)c;
    if (!arcadeplus_on()) return 0;
    if (!after) { row_starting = RB(bar + 5) == 0 && icons_made() ? bar : 0; return 0; }
    if (row_starting != bar) return 0;
    row_starting = 0;
    WW(bar + R_PIECES, icons - (ICON_ROW - RW(PIECE_TABLES + 4)));
    WW(bar + R_DRAWER, DRAWER_OWN);
    return 0;
}

/* bar_icons_fill (0x0889F35C, hud/bar_numbers.c), before: the game's fill into our twelve */
int arcadeplus_icons_fill(Cpu *c, uint32_t bar, int after) {
    if (after || !arcadeplus_on() || !icons) return 0;
    uint32_t fighter = (RB(GAME + G_PLAYERS) & 1) ? FIGHTER(0) : FIGHTER(1);
    uint32_t last = RH(BATTLE + B_LAST), has = 0, shown = 0;
    for (uint32_t i = 0; i < STAGES; i++) {
        uint32_t kind = RB(TAKEN + i), picture = ICON_BLANK;
        c->r[4] = kind; c->r[5] = fighter; f_08830384(c);
        if (c->r[2] != 0) {
            has++;
            if ((int32_t)shown < (int16_t)RH(bar + R_SHOWN)) { picture = RH(ICON_PICTURES + 2 * kind); shown++; }
        }
        WH(icons + 6 * i + 4, picture);
        if (i == last) break;
    }
    c->r[2] = (has - shown) & 0xFFFF;
    return 1;
}

/* ---------------------------------------------------------------- the end of a run */
#define R_RUNS        341                   /* s8 */
#define R_CHARACTER   448                   /* s8 */
#define R_SCORE       452                   /* u32 */
void f_08891FE8(Cpu *c);                    /* (entry): a run not placed in the rankings */

/* run_ranking (0x08891E24, object/ranking.c), before: a run of ARCADE MODE+ is counted as the game counts
   one, but placed in no ranking (no name asked); its score is a line in saves/arcade_plus_scores.txt */
int arcadeplus_ranking(Cpu *c, uint32_t entry, int after) {
    if (after || !arcadeplus_on()) return 0;
    int stage = (int16_t)RH(BATTLE + B_FIGHT) + 1, cleared = stage == STAGES && (int8_t)RB(BATTLE + B_LIST_DONE) == -1;
    char path[1200];
    snprintf(path, sizeof path, "%s", rt_save_root);
    char *ms = strrchr(path, '/');
    if (ms && !strcmp(ms, "/ms0")) *ms = 0;
    strncat(path, "/arcade_plus_scores.txt", sizeof path - strlen(path) - 1);
    FILE *f = fopen(path, "a");
    if (f) {
        time_t now = time(NULL);
        char when[32]; strftime(when, sizeof when, "%Y-%m-%d %H:%M", localtime(&now));
        fprintf(f, "%s\tARCADE MODE+ %s\tscore %u\tcharacter %d\tstage %d\n", when, cleared ? "ALL CLEAR" : "GAME OVER",
                RW(entry + R_SCORE), (int8_t)RB(entry + R_CHARACTER), stage);
        fclose(f);
        rt_log("arcade+: %s, score %u (stage %d) noted in %s", cleared ? "ALL CLEAR" : "GAME OVER", RW(entry + R_SCORE), stage, path);
    } else rt_warn("arcade+: can't write %s", path);
    /* the game's own start of it (object/ranking.c run_ranking), then not placed */
    WB(entry + 463, 0);
    WB(entry + R_RUNS, (uint32_t)(uint8_t)((int8_t)RB(entry + R_RUNS) + 1));
    WB(entry + 456, 0);
    WB(entry + 457, 0x30); WB(entry + 458, 0x30); WB(entry + 459, 0x2D);
    WH(entry + 350, 0x960); WH(entry + 346, 0x258); WH(entry + 348, 0xF000);
    WB(entry + 474, 0);
    if ((int8_t)RB(entry + R_CHARACTER) == 0x25) WB(entry + R_CHARACTER, 0x15);
    if ((int8_t)RB(entry + R_CHARACTER) == 0x13) WB(entry + R_CHARACTER, 0x11);
    c->r[4] = entry; f_08891FE8(c);
    return 1;
}
