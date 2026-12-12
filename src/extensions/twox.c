/* 2X DRAMATIC BATTLE (EX. MODE MENU's first tile, exmodemenu.c; feature EXTRA_MODES): your pair against an
 * enemy pair, all four fighting at once.
 *
 * DRAMATIC BATTLE's select screen with R.DRAMATIC's ladder (Dan, 2026-12-04): the mode runs on DRAMATIC
 * BATTLE (mode 8: its select screen, the CPU partner when alone, 2P joining, its VS screen), and each stage's
 * enemy pair is R.DRAMATIC's (twox_battle_setup, then twox_next_stage). Its line-up is the game's layout 3 (fighters 0 and 1
 * against fighter 2, fighter 3 out); while 2X is on, fighter 3 joins fighter 2's side each round. The game
 * keeps three characters loaded, so the pair's second character goes into a heap of 2X's own (build B:
 * twox_fourth_entry, loader/async.c); fighter 3 then starts from a copy of fighter 2 made its own character,
 * set up by the game's own round start. Without its heap (still loading, no room) it stays a copy of
 * fighter 2. Fighter 3 is only in during the fight proper (from its first frame, after the VS screen and the
 * entrances, to the next round's line-up); on the select, VS and continue screens it is out, so they never
 * see a fourth fighter.
 *
 * Rules while fighter 3 is in:
 *   - palettes: fighter 3 draws with palette lines 0x78 - 0x7F of its own (fighter 2's when the two are one
 *     character), its colours loaded into it as it comes in; the game's slot table by line-up gives layout
 *     3's fighter 3 slot 0, fighter 0's, and swapped their colours;
 *   - its place: fighter 2's partner, the players' pair mirrored; its sounds: side 2's sound numbers;
 *   - hits: a fighter's hit only lands through the line-up's pairs (fighters_hits' clashes: layout 3 has
 *     0 - 2 and 1 - 2), so fighter 3 could neither be hit nor hit back: the pairs 0 - 3 and 1 - 3 too;
 *   - its place in the pair (+122) 1, fighter 2's being 0: the defenders keep the last hit seen, the hit
 *     counts and block bits by it, and sharing fighter 2's made multi-hit moves stall and loop (Dan, 4 Dec);
 *   - bodies: fighters 0 and 1 are pushed apart from fighter 3 too (layout 3 pushes only against fighter 2);
 *   - sides: fighters 0 and 1 on side 0, fighters 2 and 3 on side 1; each hits the other pair;
 *   - each fighter faces the nearer of the other pair (from 0 - 2, 1 - 3), never one that is down;
 *   - a side is down only when both of its fighters are (the first knock-out's slow finish is held back
 *     while its partner stands), and the round's win poses and end wait for the whole pair.
 *
 * The fight is a template for two against two (Dan, 8 Dec): FREE BATTLE+ (freeplus.c) runs it too, on FREE
 * BATTLE's DRAMATIC kind for one match, with its own pads and the fourth fighter its fourth box chose
 * (twox_fourth_is). What belongs to 2X alone, R.DRAMATIC's ladder and DRAMATIC's ending, goes by ladder().
 * 2XVARIABLE BATTLE (twovar.c, 0.336.0) uses the fourth fighter too, as the enemy's tag partner: there
 * (tagging()) fighter 3 waits on standby as Variable's partner does, and twovar.c's rules replace the
 * all-four-at-once ones above for targets, sides and knock-outs (fourth_on covers both modes).
 *
 * Every hook here returns at once unless a 2X fight is on (twox_on), so the game's own modes run their
 * PSP paths untouched. The hooks are SFA_FUNC_WRAPPED on the game's functions (the files are named at each).
 * Its voices are its own (a seventh effects bank, twox_effect_bank) and the VS screen shows its portrait
 * (twox_vs_frame); it dims with its side (twox_fade_slots, twox_super_dark). The mode ends as DRAMATIC
 * does, named 2X DRAMATIC BATTLE, each clear noted in saves/2x_scores.txt (twox_clear_text). Each side's HUD
 * shows both its fighters (twox_hud_partners). Its name strip on the VS screen is fighter 2's copied
 * (vs_fourth). The enemy pair shares one super meter, as DRAMATIC's players' pair does (share_enemy_meter).
 * Pads 3 and 4 take the enemy pair over by pressing Start in a fight, with 3P / 4P PRIORITY on PLAYER
 * (hooks.c, playercfg.c). */
#include "rt.h"
#include "ext_features.h"
#include <string.h>
#include <stdio.h>
#include <time.h>

#define GAME          0x08E75910u
#define G_SCREEN      0x02                  /* u16: the fight's screen (1 select / VS / continue, 2 the rounds) */
#define G_MODE        0x72                  /* s8: the mode chosen */
#define MODE_DRAMATIC 8
#define SCREEN_ROUNDS 2
#define BATTLE        0x092E1228u
#define B_ROUND_DONE  11                    /* s8: a bit for each fighter whose round has finished */
#define B_LAYOUT      56                    /* s16: the line-up */
#define LAYOUT_PAIR_VS_ONE 3                /* fighters 0 and 1 against fighter 2 */
#define ROUND_END_SIDE 0x08A0E280u          /* s8 by the line-up: the B_ROUND_DONE bits the round's end waits for */
#define ALL_FOUR      0x0F

#define FIGHTER(n)    (0x092E3EA0u + (uint32_t)(n) * 0x498u)
#define F_IN          0                     /* u8: takes part */
#define F_NUMBER      2
#define F_ROUTINE     4                     /* u8: routine, +5 its step (1, 6: knocked out) */
#define F_STEP        5
#define F_OPPONENT    92                    /* u32: the fighter it faces */
#define F_HEALTH      112                   /* s16: below 0 knocked out */
#define F_SIDE        121                   /* u8: 0 the near side, 1 the far side */
#define F_SIDE_B      122                   /* s8: its place in its pair, the defenders' per-attacker records index by it
                                               (last hit seen +0x23A, hit counts, block bits): 0 or 1 as in the
                                               team line-ups (0x08A19602); layout 3 gives fighter 3 none */
#define F_PALETTE     13                    /* u8: its palette slot (+1 its shade) */
#define F_TARGETS     263                   /* u8: the fighters it may hit, a bit each */
#define F_ID          337                   /* s8: 0 - 3 */
#define F_CHARACTER   338
#define F_IS_CPU      373
#define F_COLOUR      376
#define F_ISM         386
#define F_PAD         775                   /* its pad slot, 255 none */
#define F_TABLES_SET  224                   /* u32: set once the character's tables are in */
#define F_DRAW_LIST   86                    /* s16: which fighter's sprite lists draw it */
#define F_COMPANION   40                    /* u32: an object of its own (shadow, stance), +44 a second */
#define F_COMPANION_2 44
#define F_ROUTINES    416                   /* u32: its routine record (RECORDS + n x RECORD_SIZE) */
#define RECORDS       0x0951CE68u           /* each fighter's character record (+416), 0xAA8 bytes */
#define RECORD_SIZE   0xAA8u

/* the per-fighter sprite lists (fighters 0 - 3 each have an entry): picture lists, tile sets, palettes,
   and the loader row each fighter took (select/slot_tables.h's list_*_at and side_heap_row_at) */
static const uint32_t SPRITE_LISTS[4] = { 0x08E75AD8u, 0x092D9D40u, 0x092D9E00u, 0x092E89E8u };

static int on;                              /* 2X chosen on the EX. MODE MENU, until the MODE MENU is back */
static int joined;                          /* fighter 3 is in this round */
static int wanted;                          /* this round's line-up is DRAMATIC's: fighter 3 joins at the fight */

static void fighter_3_out(void);
void twovar_fourth_in(void);                /* twovar.c: fighter 3 in as fighter 2's partner, standing by */
void twovar_frame(int after);
void twovar_person_calls(Cpu *c);
void twovar_targets(Cpu *c);
uint32_t twovar_sides(uint32_t sides);
uint32_t twovar_both_down(uint32_t f, uint32_t won);
void twovar_pair_frame(void);
void twovar_round_start(void);

static int clear_noted;
static int own_ism, own_colour;
void twox_begin(void) { fighter_3_out(); clear_noted = 0; own_ism = -100; own_colour = -1; on = 1; joined = 0; wanted = 0; rt_log("2x: 2X DRAMATIC BATTLE starts (DRAMATIC BATTLE with a fourth fighter)"); }
/* (twovar.c: 2XVARIABLE BATTLE starts: no fourth fighter yet, 2X off) */
void twox_fourth_reset(void) { fighter_3_out(); clear_noted = 0; own_ism = -100; own_colour = -1; on = 0; joined = 0; wanted = 0; }
/* the MODE MENU again (exmodemenu.c), also after F2 in the middle of a fight: fighter 3 must not stay in
   with fighter 2's pointers into a character heap the next mode loads again (Dan, 4 Dec: the next 2X
   crashed, Ken and Ryu against Ryu) */
void twox_end(void)   { fighter_3_out(); if (on) rt_log("2x: back on the MODE MENU"); on = 0; joined = 0; wanted = 0; }
/* The two-against-two fight below is a template: 2X DRAMATIC BATTLE runs it over R.DRAMATIC's ladder, and
   FREE BATTLE+ (freeplus.c) for one match with its own four pads and the fourth character its fourth box
   chose (Dan, 8 Dec: the same tables and logic, the HEALTH BARS setting too; only the pads and the single
   match differ). twox_on: the fight's rules are on, for either; ladder: 2X's own ladder and ending. */
int freeplus_on(void), freeplus_two_on_two(void);
static int ladder(void) { return on && FEATURE(EXTRA_MODES) && (int8_t)RB(GAME + G_MODE) == MODE_DRAMATIC; }
int freeplus_tags(void);
/* (FREE BATTLE+'s 2XVARIABLE BATTLE kind is tagging's, below, not this) */
int twox_on(void)     { return ladder() || (freeplus_two_on_two() && !freeplus_tags()); }
/* 2XVARIABLE BATTLE (twovar.c) has a fourth fighter too, fighter 2's tag partner standing by: the
   fourth fighter's loading, palettes, hits, VS portrait and health bars are shared (fourth_on); who faces
   whom and when a side is down are its own (tagging) */
int twovar_on(void), twovar_chosen(void);
static int tagging(void) { return twovar_on(); }
static int fourth_on(void) { return twox_on() || tagging(); }
static int in_fight(void) { return fourth_on() && joined; }
int twox_in_fight(void) { return twox_on() && joined; }   /* (hooks.c: pads 3 and 4 take 2X's enemy pair over) */
int twox_fourth_joined(void) { return in_fight(); }
/* EX. MODES > HEALTH BARS (Dan, 6 Dec, named 7 Dec; settings.c, NORMAL by default; SEPARATED BARS OFF / ON
   before): MULTI, each pair's partner has its bar and portrait under the first's (twox_hud_partners,
   twox_hud_portrait); MULTI NARROW, the same with every bar thinner (twox_bars_cut); NORMAL, one bar a side that
   switches between the pair as DRAMATIC BATTLE's does (hud/health_bars.c) */
extern int rt_health_bars;
int twox_bars_separated(void) { return rt_health_bars != 0; }   /* (hooks.c: pads 3 and 4 take the enemy pair over with Start) */

static int down(int n) { return (int16_t)RH(FIGHTER(n) + F_HEALTH) < 0; }
static int knocked_out(int n) { return RB(FIGHTER(n) + F_ROUTINE) == 1 && RB(FIGHTER(n) + F_STEP) == 6; }

#define F_X           18                    /* s16: its place across the stage */
#define TURN_MARGIN   24                    /* how much better a swap of enemies must be */

/* standing or walking (routine 1, step 0): not in the middle of a move, a hit or a throw, where the game
   keeps reading the one it faces */
#define F_HELD        135                   /* s8: bit 7 held by another (thrown): its frame is run by its holder,
                                               through the holder's +92 (fighters_frame), set: holding one */
static int free_to_turn(int n) {
    uint32_t f = FIGHTER(n), o = RW(f + F_OPPONENT);
    return RB(f + F_ROUTINE) == 1 && RB(f + F_STEP) == 0 && RB(f + F_HELD) == 0
        && (o == 0 || RB(o + F_HELD) == 0);
}
static int apart(int a, int b) { int d = (int16_t)RH(FIGHTER(a) + F_X) - (int16_t)RH(FIGHTER(b) + F_X); return d < 0 ? -d : d; }

static int target_of(int n, int first) {
    uint32_t now = RW(FIGHTER(n) + F_OPPONENT);
    return now == FIGHTER(first + 1) ? first + 1 : now == FIGHTER(first) ? first : first + (n & 1);
}
static void aim(int n, int k) { if (RW(FIGHTER(n) + F_OPPONENT) != FIGHTER(k)) WW(FIGHTER(n) + F_OPPONENT, FIGHTER(k)); }

#define F_CPU         373                   /* s8: 0 a player's (its pad is read: fighter_frame), else the CPU's */
static int cpu(int n) { return (int8_t)RB(FIGHTER(n) + F_CPU) != 0; }
static int held(int n) { return (RB(FIGHTER(n) + F_HELD) & 0x80) != 0; }
static int holding(int n) { return RB(FIGHTER(n) + F_HELD) != 0 && !held(n); }

void f_088594D0(Cpu *c);                    /* fighter_pick_target (fighter, a, b), fighter/state.c */
/* the game's own choice for a fighter facing two (R.DRAMATIC's lone fighter, DRAMATIC's boss): the nearer of
   the two with health left, whichever side it is on, looked at again every 30 frames (60 for the 2P side)
   by the fighter's own count (+574), at once when one of them is out */
static void game_pick(Cpu *c, int n, int x, int y) {
    uint32_t keep[32];
    memcpy(keep, c->r, sizeof keep);
    c->r[4] = FIGHTER(n); c->r[5] = FIGHTER(x); c->r[6] = FIGHTER(y);
    f_088594D0(c);
    memcpy(c->r, keep, sizeof keep);
}

/* Who fights whom, a side at a time (targets_by_layout's place in the fighters' frame, below).

   A player's fighter turns as R.DRAMATIC BATTLE's lone fighter does, by the game's own routine (game_pick):
   to the nearer enemy, in front or behind (Dan, 7 Dec: a CPU that jumped over him and landed close behind
   was not turned to. From 4 Dec to 0.298.0 an enemy in front beat a nearer one behind, which is the
   game's rule for whom a throw takes, pick_opponent 0x0886A3FC, not for whom a fighter faces).

   The CPU's fighters keep one enemy each while all four stand (0 - 2 and 1 - 3 at the start) and swap only
   together, when the swapped pairs are nearer by TURN_MARGIN: picking for each alone sent both enemies to
   the nearer player (Dan, 4 Dec: with a second player, both CPUs went for P2 and left P1 alone). A CPU
   whose partner is a player takes the enemy the player is not on. With one of a side down its partner takes
   the nearer enemy, and with an enemy down everyone takes the one still standing. A CPU's fighter is turned
   only while standing or walking.

   In a throw: the one holding keeps the one it holds (the fighters' frame runs the held one through its
   holder's +92: turning the holder froze the thrown one, Dan, 4 Dec, video 04), and the one held takes its
   holder as its opponent, as the game's routine gives its lone fighter (+135): a thrown fighter is placed
   and let go against its own +92 (counters.c, landings.c: "the thrower's (+92)"), so one held while its
   opponent was the other enemy was put down beside that one, across the screen (Dan, 7 Dec: "throws
   teleport the character to the opposite side"). */
static void retarget(Cpu *c) {
    for (int side = 0; side < 2; side++) {
        int a = side * 2, b = a + 1, first = side ? 0 : 2, x = first, y = first + 1;
        int pair[2] = { a, b }, busy[2];
        for (int i = 0; i < 2; i++) {                            /* in a throw */
            int n = pair[i];
            busy[i] = RB(FIGHTER(n) + F_HELD) != 0;
            if (!held(n)) continue;
            for (int k = x; k <= y; k++) if (holding(k) && RW(FIGHTER(k) + F_OPPONENT) == FIGHTER(n)) aim(n, k);
        }
        for (int i = 0; i < 2; i++) {                            /* the players' */
            int n = pair[i];
            if (!cpu(n) && !busy[i] && RB(FIGHTER(n) + F_IN) && !down(n)) game_pick(c, n, x, y);
        }
        int ca = cpu(a), cb = cpu(b);
        if (!ca && !cb) continue;
        int ta = target_of(a, first), tb = target_of(b, first);
        if (down(x) || down(y)) {                                /* one enemy left: all on it */
            int k = down(x) ? y : x;
            if (down(k)) continue;
            if (ca && !down(a) && free_to_turn(a)) aim(a, k);
            if (cb && !down(b) && free_to_turn(b)) aim(b, k);
            continue;
        }
        if (down(a) || down(b)) {                                /* one of the side left: the nearer enemy */
            int n = down(a) ? b : a, t = n == a ? ta : tb, o = t == x ? y : x;
            if (cpu(n) && !down(n) && free_to_turn(n) && apart(n, o) + TURN_MARGIN < apart(n, t)) aim(n, o);
            continue;
        }
        if (!ca || !cb) {                                        /* a player's partner: the enemy the player is not on */
            int n = ca ? a : b, t = ca ? tb : ta;
            if (free_to_turn(n)) aim(n, t == x ? y : x);
            continue;
        }
        int fa = free_to_turn(a), fb = free_to_turn(b);
        if (ta == tb) {                                          /* both on one enemy: the freer one moves */
            int o = ta == x ? y : x;
            if (fb) tb = o; else if (fa) ta = o;
        } else if (fa && fb && apart(a, tb) + apart(b, ta) + TURN_MARGIN < apart(a, ta) + apart(b, tb)) {
            int t = ta; ta = tb; tb = t;                         /* the pairs swap */
        }
        if (fa) aim(a, ta);
        if (fb) aim(b, tb);
    }
}

/* what fighter_3_in overwrites (fighter 3's sprite list entries, among them its side's loader row and
   sound bank, 0x092E89E8, and its record), kept once and put back when fighter 3 goes out: kept only while
   not already borrowed, so a later round never keeps fighter 2's values as the originals */
static int borrowed;
static uint32_t lists_kept[4];
/* a side's sound number by line-up (BATTLE + 56), four sides each: added to each of its cues' own
   (fighter/state.c sound_cue_from, syslib/sound_calls.c sound_cue_run) to name the sound that plays; the
   game's line-up 3 has no side 3 and gives it -1, which takes most of its cues to no sound at all (Dan,
   4 Dec: the fourth fighter was silent), so fighter 3 takes side 2's (3, as both have in line-up 1) */
#define SIDE_VOLUMES 0x08A22D20u
static uint32_t volume_at;
static uint8_t volume_kept;
static uint8_t record_kept[RECORD_SIZE];
static uint8_t fighter_kept[0x498];         /* fighter 3 itself, as the game left it: its copy of fighter 2
                                               holds fighter 2's object and heap pointers, which the game's
                                               own clean-up on leaving a mode must never see */

static void fighter_3_out(void) {
    if (borrowed) {
        for (int t = 0; t < 4; t++) WW(SPRITE_LISTS[t] + 12, lists_kept[t]);
        memcpy(HOST(RECORDS + 3 * RECORD_SIZE), record_kept, RECORD_SIZE);
        memcpy(HOST(FIGHTER(3)), fighter_kept, sizeof fighter_kept);
        WB(volume_at, volume_kept);
        borrowed = 0;
    }
    if (!joined) return;
    WB(FIGHTER(3) + F_IN, 0);
    joined = 0;
    rt_log("2x: fighter 4 out (off the fight's screen)");
}

/* ---------------------------------------------------------------- R.DRAMATIC's ladder of pairs */
/* 2X is DRAMATIC's select screen with R.DRAMATIC's ladder (Dan, 4 Dec): the enemy pair of each stage is
   R.DRAMATIC's, picked as its pick_partner_pair (0x0882F630, task/fight_round.c) picks: the first row of
   PAIR_ROWS whose first character the player has not beaten (a win marks the beaten character's bit in
   the winner's +400 / +404, fight_round.c record_win), from row 10 in the game's second set (GAME + 191),
   over the list's length (BATTLE + 72, 9 in both modes) and one more; the row's ISM for both (+386), -2 a roll
   of -1, 0 or 1 (rows_eea8_with_rolls 0x0882F53C), and with -1 (0xFF) characters 4 and 6 as their shadow
   forms 0x12 and 0x14. */
#define PAIR_ROWS     0x08A0EEA8u           /* 3 bytes a row: first character, second, ISM */
#define G_SECOND_SET  191                   /* s8: the second set of rows (from row 10) */
#define G_PLAYER_SIDE 53                    /* s8: 2 when the 2P side plays */
#define B_LIST_AT     20                    /* s16: the place on the ladder */
#define B_LIST_LENGTH 72                    /* s16 */
#define B_STAGE       100                   /* s16: the stage picked for the round */
#define LADDER_LAST   9                     /* ten pairs a set */
#define LADDER_NAMES  0x09517988u           /* DRAMATIC's list of enemies by place (fight_round.c OPPONENT_LIST) */

void f_08821368(Cpu *c);                    /* game_random, task/fight.c */
void f_0882FC2C(Cpu *c);                    /* game_round_pick (game, battle, fighter, character): the stage */

int twovar_partner_for(int opponent);       /* twovar.c: the partner a character brings */
static int pair_second = -1;                /* the stage's second enemy, for fighter 3 */
static int own_ism = -100, own_colour = -1;   /* its own ISM and colour (FREE BATTLE+'s fourth box), or fighter 2's */

/* FREE BATTLE+ (freeplus.c): the fourth fighter is the one its box chose */
void twox_fourth_is(int character, int ism, int colour) {
    pair_second = character; own_ism = ism; own_colour = colour;
    rt_log("2x: the fourth fighter is character %d, ISM %d, colour %d", character, ism, colour);
}
static int fourth_colours = -1;             /* the character << 8 | colour its palette line has, -1 none */

static int shadow_form(int ch) { return ch == 4 ? 0x12 : ch == 6 ? 0x14 : ch; }

static int beaten(uint32_t player, int ch) {
    return ch < 32 ? (RW(player + 400) >> ch) & 1 : (RH(player + 404) >> (ch - 32)) & 1;
}

/* The stage's pair: R.DRAMATIC's first row whose first character the player has not beaten, the first as
   fighter 2 and the second kept for fighter 3, the place on the ladder (so DRAMATIC's ending comes after
   the pairs) and the stage by the first, as DRAMATIC picks it. */
static void stage_pair(Cpu *c, uint32_t g, uint32_t b) {
    uint32_t player = (int8_t)RB(g + G_PLAYER_SIDE) == 2 ? FIGHTER(1) : FIGHTER(0);
    int first = RB(g + G_SECOND_SET) ? 10 : 0, length = (int16_t)RH(b + B_LIST_LENGTH), at = 0;
    /* the NEXT STAGE screen's ladder names each rung from DRAMATIC's list of enemies, crossed out once the
       player has beaten that character (bar_numbers.c bar_icons_fill): 2X's rungs are the pairs', named by
       their first character, whose win the game records (Dan, 7 Dec: only a stray rung showed) */
    for (int i = 0; i <= LADDER_LAST && i <= length; i++) WB(LADDER_NAMES + (uint32_t)i, RB(PAIR_ROWS + 3u * (uint32_t)(first + i)));
    while (at < length && at < LADDER_LAST && beaten(player, RB(PAIR_ROWS + 3u * (uint32_t)(first + at)))) at++;
    uint32_t row = PAIR_ROWS + 3u * (uint32_t)(first + at);
    int one = RB(row), two = RB(row + 1), ism = (int8_t)RB(row + 2);
    /* R.DRAMATIC's L + R set ends with M.Bison and M.Bison, then Shin Akuma and Shin Akuma (rows 18 and
       19: one enemy fought twice over). 2X's pairs are two characters (Dan, 11 Dec): the second is the
       first one's partner from 2XVARIABLE BATTLE's table, M.Bison with Vega, Shin Akuma with Evil Ryu */
    if (two == one) two = twovar_partner_for(one);
    uint32_t keep[32];
    memcpy(keep, c->r, sizeof keep);
    if (ism == -2) { f_08821368(c); ism = (int)(c->r[2] % 3u) - 1; }
    if (ism == -1) { one = shadow_form(one); two = shadow_form(two); }
    WB(FIGHTER(2) + F_CHARACTER, one);
    WB(FIGHTER(2) + F_ISM, ism);
    pair_second = two;
    WH(b + B_LIST_AT, at);
    c->r[4] = g; c->r[5] = b; c->r[6] = player; c->r[7] = (uint32_t)one;
    f_0882FC2C(c);
    memcpy(c->r, keep, sizeof keep);
    rt_log("2x: stage %d of R.DRAMATIC's ladder%s: characters %d and %d, ISM %d, stage %d",
           at + 1, first ? " (second set)" : "", one, two, ism, (int16_t)RH(b + B_STAGE));
}

/* battle_setup (0x0882E380, task/fight_screens.c), after (from hooks_battle_setup): the first fight; DRAMATIC
   picked its one enemy, the ladder's pair instead. */
void twox_battle_setup(Cpu *c, uint32_t g, uint32_t b) {
    if (ladder()) stage_pair(c, g, b);
}

/* next_cpu_in_list (0x088300B0, task/fight_round.c), at its end: the fights after the first. DRAMATIC took
   the first enemy of its list that the player has not beaten; the ladder's pair instead. */
void twox_next_stage(Cpu *c, uint32_t g, uint32_t b) {
    if (ladder()) stage_pair(c, g, b);
}

/* ---------------------------------------------------------------- the fourth character's own heap */
/* The game keeps three characters loaded (three fighter heaps, select/slot_tables.h), so 2X loads the
   stage's second enemy into a heap of its own in the extensions' memory: the character's archive asked
   for as select_slot_load (0x08813538, select/vs_slots.c) asks for one, with fighter heap
   TWOX_FOURTH_HEAP, which the loader (loader/async.c) hands to twox_fourth_entry. Its fighter data
   (pictures, sprites, palettes) goes into the heap, and its voices into a seventh effects bank of 2X's own
   (below); its select pictures and other data are dropped. */
#define CHARACTER_ARCHIVES (0x08A03140u + 1344)   /* the archive's name, by character */
#define LOAD_REQUESTS      0x08E76088u            /* 16 x 216 bytes (loader/loader.h LoadRequest) */
#define LOAD_REQUEST_NEXT  0x08E76084u            /* u8 */
#define FOURTH_HEAP        3                      /* the request's fighter heap: async.c's TWOX_FOURTH_HEAP */
/* What 2X keeps of a fighter archive (the three fighter kinds and the 0x11 lists, each on 64 bytes) is
   0x68480 (Dan) to 0x17A340 (INGRID, pl29_u.pac): INGRID's is past the game's own fighter heap size
   (FIGHTER_HEAP_SIZE, 0x170C00; the game keeps the lists elsewhere, so its own heaps fit her with 244 bytes
   spare). The fourth heap is 4 MB in the extensions' memory (rt_alloc_ext, past the PSP's 32 MB), room for
   modded characters with bigger data too. Until 0.336.0 it was the game's size,
   and INGRID as the fourth fighter (2XVARIABLE's Cammy and Ingrid) ran 0x9740 bytes over into the
   dropped entries' room, which the rest of her archive then wrote over: the fight froze before round 1
   (Dan, 10 Dec). An entry that would still not fit is dropped and the character left unloaded, so fighter
   3 stays a copy of fighter 2 rather than run on broken data. */
#define FOURTH_HEAP_SIZE   0x400000u
#define DROPPED_SIZE       0x100000u              /* room for the largest entry it drops */
#define FOURTH_PALETTE     0x78                   /* 8 palette lines of its own (the game's three: 0, 0x40, 0x48). Not 0x50
   (0.296.0 - 0.335.0): 0x50 - 0x5F are the WALLPAPER's 256 colours (select_portrait_colours, gfx/textures.c),
   loaded only when one is chosen, so in NORMAL the border turned to noise once fighter 3 came in (Dan, 10 Dec).
   0x78 - 0x7F: empty in palette RAM and in no texture's palette in fights, stages, select and VS screens
   (probe of 10 Dec); below 0x80 for FADE_BY_SLOT */

void f_088075F8(Cpu *c);                    /* game_queue_load (name, kind, dest), loader/file.c */

static uint32_t fourth_heap, fourth_dropped, fourth_used;
static int fourth_full;                     /* an entry did not fit: the character is not usable */
static int fourth_char = -1;                /* the character in the fourth heap, or being loaded */
static uint32_t fourth_lists[3];            /* its pictures, sprite tiles, palettes */
static uint32_t fourth_data;                /* its lists (data entry 0x11) */

/* Its voices. A fighter's voice cues (group 2 and up, fighter/state.c sound_cue_from) take their side's bank
   number (0x092E89E8, the select slot its character is in: 0 - 2), which picks the cue list (the sound
   queues' +160 words, one per group + bank: QUEUES + 160 + 4 x (2 + bank), filled by the archive's data
   entry 0xD) and, for the cues that play the character's own effects, the effects bank 3 + bank (0x1204-byte
   records from 0x08ACCEE0, six of them, filled by the archive's voice entries 0x40000002 / 0x40008002 through
   the sound library). The fourth takes bank number 3: cue list word 5 (unused by the game: 0x092DA1A4) and
   effects bank 6, which the game has no record for, so syslib/tables.c entry_effect_play asks
   twox_effect_bank for it. */
#define CUE_LISTS          0x092DA190u            /* QUEUES (0x092DA0F0) + 160: a cue list per group + bank */
#define FOURTH_BANK        3                      /* its side's bank number */
#define FOURTH_EFFECTS     6                      /* its effects bank: 3 + FOURTH_BANK */
#define EFFECTS_RECORD     0x1204u                /* an effects bank's record: header, count at +4096, places from +4100 */
#define EFFECTS_MAX        ((EFFECTS_RECORD - 4100) / 4)
#define EFFECTS_DATA_SIZE  0x100000u
#define CUE_LIST_SIZE      0x800u
static uint32_t fourth_effects, fourth_effects_data, fourth_cues;   /* its effects bank's record and samples, its cue list */
static int fourth_voices;                   /* its effects bank's table is built */

/* the loader thread, an entry of the fourth's archive starting (loader/async.c entry_destination): its
   fighter data (kinds 0x00100000 / 0x00200000 / 0x00400000) and its data 0x11 (the lists its routine table
   unpacks: the record's +192, and +196 0x208 past it, as fighter_select_pictures in select/battle_display.c
   sets them from the select slot's copy) into its heap; the rest dropped */
uint32_t twox_fourth_entry(uint32_t type, uint32_t size) {
    uint32_t kind = type & 0xFFFF0000u;
    if (kind == 0x40000000u && (type & 0xFF) == 2) {            /* its voices: the bank's header, then its samples */
        if (type & 0x8000) {
            if (size <= EFFECTS_DATA_SIZE) return fourth_effects_data;
            rt_warn("2x: fourth fighter's voices are %u bytes, more than their room", size);
        } else if (size < 4096) return fourth_effects;
        return fourth_dropped;
    }
    if (kind == 0 && (type & 0xFF) == 0xD) {                     /* its cue list */
        if (size <= CUE_LIST_SIZE) return fourth_cues;
        rt_warn("2x: fourth fighter's cue list is %u bytes, more than its room", size);
        return fourth_dropped;
    }
    int k = kind == 0x00100000u ? 0 : kind == 0x00200000u ? 1 : kind == 0x00400000u ? 2 : -1;
    int lists = kind == 0 && (type & 0xFF) == 0x11;
    if (k < 0 && !lists) {
        if (size > DROPPED_SIZE) rt_warn("2x: fourth fighter's entry %08X is %u bytes, more than the room to drop it", type, size);
        return fourth_dropped;
    }
    uint32_t at = fourth_heap + fourth_used;
    if (size > FOURTH_HEAP_SIZE - fourth_used) {
        rt_warn("2x: character %d's entry %08X (%u bytes) does not fit the fourth fighter's heap: not loaded", fourth_char, type, size);
        fourth_full = 1;
        return size <= DROPPED_SIZE ? fourth_dropped : fourth_heap;    /* its own room, unused now (every entry fits one) */
    }
    if (lists) fourth_data = at; else fourth_lists[k] = at;
    fourth_used = (fourth_used + size + 63) & ~63u;
    return at;
}

/* the loader thread, an entry of the fourth's archive read (loader/async.c entry_finished): with its voices'
   header there, the effects bank's table is built from it as the sound library builds the game's own
   (sound/engine.c bank_piece_loaded): the count at +4096, each effect's place from +4100 */
void twox_fourth_finished(uint32_t type, uint32_t at) {
    if ((type & 0xFFFF80FFu) != 0x40000002u || at != fourth_effects) return;
    if (RW(at) != 0x44485050u) { rt_warn("2x: fourth fighter's voices: no PPHD header"); return; }
    uint32_t chunk = at + RW(at + 24);
    int32_t count = (int32_t)(RW(chunk + 20) - RW(chunk + 16) + 1);
    if (count < 0 || count > (int32_t)EFFECTS_MAX) { rt_warn("2x: fourth fighter's voices: %d effects", count); return; }
    WW(at + 4096, (uint32_t)count);
    for (int32_t i = 0; i < count; i++) WW(at + 4100 + 4u * (uint32_t)i, chunk + 0x20 + RW(chunk + 8) * (uint32_t)i);
    fourth_voices = 1;
    rt_log("2x: the fourth fighter's voices loaded (%d effects)", count);
}

/* syslib/tables.c entry_effect_play: the record of an effects bank past the game's six (0 for none), and
   where its samples are */
uint32_t twox_effect_bank(int bank, uint32_t *samples) {
    if (bank != FOURTH_EFFECTS || !fourth_voices) return 0;
    *samples = fourth_effects_data;
    return fourth_effects;
}

static int fourth_ready(void) {
    return fourth_char >= 0 && fourth_char == pair_second && !fourth_full && fourth_lists[0] && fourth_lists[1] && fourth_lists[2] && fourth_data;
}

static void fourth_load(Cpu *c, int ch) {
    if (!fourth_heap) {
        fourth_heap = rt_alloc_ext(FOURTH_HEAP_SIZE, 256, "2x fourth fighter heap");
        fourth_dropped = rt_alloc_ext(DROPPED_SIZE, 256, "2x fourth fighter dropped entries");
        fourth_effects = rt_alloc_ext(EFFECTS_RECORD, 64, "2x fourth fighter effects bank");
        fourth_effects_data = rt_alloc_ext(EFFECTS_DATA_SIZE, 64, "2x fourth fighter voices");
        fourth_cues = rt_alloc_ext(CUE_LIST_SIZE, 64, "2x fourth fighter cue list");
        if (!fourth_heap || !fourth_dropped || !fourth_effects || !fourth_effects_data || !fourth_cues) { rt_warn("2x: no room for the fourth fighter's heap"); fourth_heap = 0; return; }
    }
    if (ch == fourth_char) return;                          /* already there (or on its way) */
    fourth_char = ch; fourth_used = 0; fourth_data = 0; fourth_voices = 0; fourth_full = 0;
    memset(fourth_lists, 0, sizeof fourth_lists);
    uint32_t rec = LOAD_REQUESTS + RB(LOAD_REQUEST_NEXT) * 216u;
    WB(rec + 200, 3); WB(rec + 201, FOURTH_HEAP);           /* fighter list 3, the fourth heap */
    WB(rec + 202, 0); WB(rec + 203, 0); WB(rec + 204, 0); WH(rec + 208, 0);
    uint32_t keep[32];
    memcpy(keep, c->r, sizeof keep);
    c->r[4] = RW(CHARACTER_ARCHIVES + 4u * (uint32_t)ch); c->r[5] = 0; c->r[6] = 0;
    f_088075F8(c);
    memcpy(c->r, keep, sizeof keep);
    rt_log("2x: character %d loading into the fourth fighter's own heap", ch);
}

/* fighters_select_slots_3 (0x08815F9C, select/battle_display.c), after: the VS screen loads the line-up's
   three characters; 2X's fourth is asked for with them, so the VS screen's wait for the loader covers it */
int twox_select_slots(Cpu *c, uint32_t a0, int after) {
    (void)a0;
    if (after && tagging()) twovar_pair_frame();
    if (!after || !fourth_on() || pair_second < 0) return 0;
    if ((int16_t)RH(BATTLE + B_LAYOUT) != LAYOUT_PAIR_VS_ONE) return 0;
    fourth_load(c, pair_second);
    return 0;
}

/* ---------------------------------------------------------------- the partners' health bars */
/* The fight's HUD has one health bar a side (object/hud.c part_bars: the empty bar, the red part, the fill,
   then the name). In 2X each side shows its first fighter there (fighter 0 / fighter 2: hud/health_bars.c)
   and its partner (fighter 1 / fighter 3) on a copy of that bar, COPY_DY lower, in front of the plain
   guard bar (drawn after the guard gauges, object/hud.c hud_guard), the partner's name directly under the
   first name (Dan, 5 Dec). The copy is
   the side's own elements moved down: the empty bar, the red part (catching up as the HUD's does, a step
   every fourth frame by the HUD's own counters +24 / +44) and the fill, in the colours the game gives a bar
   (bar_colour as health_bars.c's, dimmed when the fight is paused or a super darkens the screen). Its frame,
   which on the main bar is part of the HUD's own picture, is that picture again, moved down and drawn only
   over the main bar's frame (hud_element_boxed), so its corners, edges and dark lines are the main bar's
   pixel for pixel (Dan, 5 Dec: "look at the corners"), except the two corner pixels at its inner end (by
   the clock), which on the main bar sit over the clock and on the copy stood out: they are left out
   (Dan, 7 Dec). The copy's empty part is the main one's, see-through at the same strength (Dan, 7 Dec:
   it was drawn solid from 6 Dec). While the HUD slides in at a round's start the main bar is only its
   empty part (health_bars.c has not given it a length yet): the copy shows only its empty part too
   (Dan, 7 Dec). Fighter 3 is in only during the fight proper: until then its bar is shown full.
   HEALTH BARS MULTI NARROW (Dan, 7 Dec): every bar, the main ones too, NARROW_CUT rows thinner. Each bar's
   parts are drawn that much shorter (object/hud.c bar_rect, the partners' pieces here) and its frame loses as
   many rows from the middle: the picture's rows from NARROW_KEEP under the bar's top on are drawn NARROW_CUT
   higher, only over the frame (frame_cut; for the main bars twox_hud_picture draws the rest of the HUD's
   picture as it is). The partner's bar stays where it is in MULTI, and the guard graphics' background is drawn
   again, higher, in the rows between the two (object/hud.c hud_guard); the clock and the guard graphics
   themselves are where the game puts them (Dan, 7 Dec). */
#define E_X           6
#define E_Y           10                    /* the bars': up from the bottom (0xF0 - y their top) */
#define E_WIDTH       14
#define E_TOP         24
#define E_HEIGHT      26
#define E_PICTURE     60
#define BAR_FULL      0x90
#define COPY_DY       12                    /* the copy: this far under the main bar */
#define NAME_DY       9                     /* the partner's name: this far under the first name */
#define HUD_COLOURS   0x08A26CA8u           /* a bar's colour (BGR555) by the HUD's +16 / +36 */
#define HUD_LOW       0x39E                 /* the colour under 43 health */
#define NAME_PICTURES 0x08A26D4Cu           /* by character: added to the side's base */
#define EMPTY_ALPHA   0x80                  /* the empty part's strength, as part_bars draws the main one's */
#define E_LENGTH      14                    /* a bar's length: 0 until health_bars.c has run */
#define HUD_PICTURE   0x34                  /* the HUD's picture: the bars' frames, the clock */
#define FRAME_ABOVE   3                     /* the main bar's frame: these rows above the empty bar's top */
#define FRAME_BELOW   10                    /*   to these under it, */
#define FRAME_OUTER   20                    /*   this far past its outer end, */
#define FRAME_INNER   2                     /*   this far past its inner end */
#define NARROW_CUT    3                     /* MULTI NARROW: rows taken out of each bar, */
#define NARROW_KEEP   4                     /*   from this many rows under its top */
#define FAR           1000                  /* (a box edge past the screen) */
void hud_element(Cpu *c, uint32_t e);
void hud_element_boxed(Cpu *c, uint32_t e, int x0, int x1, int y0, int y1);
void hud_rect(Cpu *c, uint32_t e, uint32_t alpha, int fill_side);

static const struct { uint32_t empty, red, fill, name, name_base, colour, step; } HUD_SIDE[2] = {
    { 0x274, 0x1F4, 0x1B4, 0x2F4, 0xF6, 16, 24 },
    { 0x874, 0x834, 0x7F4, 0x934, 0x125, 36, 44 },
};
static uint32_t hud_scratch;
static int partner_red[2] = { BAR_FULL, BAR_FULL };

static void slim_colour(uint32_t e, uint32_t c, int bright, int mirrored) {   /* as health_bars.c bar_colour */
    uint8_t r = (uint8_t)(bright ? (c & 0x7C00) >> 7 : (c & 0x7C00) >> 8);
    uint8_t g = (uint8_t)(bright ? (c & 0x3E0) >> 2 : (c & 0x3E0) >> 3);
    uint8_t bl = (uint8_t)(bright ? (c & 0x1F) << 3 : (c & 0x1F) << 2);
    uint8_t fb = bright ? 0xF0 : 0x78, fg = bright ? 0xE0 : 0x70;
    uint8_t ob = mirrored ? fb : bl, og = mirrored ? fg : g, orr = mirrored ? 0 : r;
    uint8_t ib = mirrored ? bl : fb, ig = mirrored ? g : fg, ir = mirrored ? r : 0;
    WB(e + 36, ob); WB(e + 39, ob); WB(e + 37, ib); WB(e + 38, ib);
    WB(e + 42, og); WB(e + 45, og); WB(e + 43, ig); WB(e + 44, ig);
    WB(e + 48, orr); WB(e + 51, orr); WB(e + 49, ir); WB(e + 50, ir);
}

/* scratch element k: a copy of `from` with its top `down` rows under the main bar's top, x, width, height */
static uint32_t bar_part(int k, uint32_t from, uint32_t main, int down, int x, int w, int h) {
    uint32_t e = hud_scratch + 0x40u * (uint32_t)k;
    memcpy(HOST(e), HOST(from), 0x40);
    WH(e + E_Y, (uint32_t)((int16_t)RH(main + E_Y) - down));
    WH(e + E_X, (uint32_t)x); WH(e + E_WIDTH, (uint32_t)w);
    if (h > 0) WH(e + E_HEIGHT, (uint32_t)h);           /* (else its own height) */
    return e;
}
/* how far under the main bar the copy is: in MULTI NARROW as in MULTI, the rows the thinner main bar leaves
   between the two showing a strip of the guard bar's background (object/hud.c hud_guard; Dan, 7 Dec) */
static int narrow_dy(int cut) { return COPY_DY - cut; }
/* scratch element `slot` as a piece of side s's copy: `dx` along the bar from its outer end (side 1's left,
   side 2's right), as many rows under its own place as the copy is under the main bar, `cut` rows shorter */
static uint32_t piece(int slot, uint32_t from, uint32_t m, int s, int dx, int w, int cut) {
    int x0 = (int16_t)RH(m + E_X);
    int x = s == 0 ? x0 + dx : x0 + BAR_FULL - dx - w;
    return bar_part(slot, from, from, narrow_dy(cut), x, w, (int16_t)RH(from + E_HEIGHT) - cut);
}

/* MULTI NARROW: rows taken out of each bar (0: none) */
int twox_bars_cut(void) {
    return fourth_on() && rt_health_bars == 2 && (int16_t)RH(BATTLE + B_LAYOUT) == LAYOUT_PAIR_VS_ONE ? NARROW_CUT : 0;
}

/* side s's main bar frame: its columns lo - hi and the bar's top row (m: its empty part) */
static void frame_box(uint32_t m, int s, int *lo, int *hi, int *top) {
    int x0 = (int16_t)RH(m + E_X);
    *lo = x0 - (s == 0 ? FRAME_OUTER : FRAME_INNER); *hi = x0 + BAR_FULL + (s == 0 ? FRAME_INNER : FRAME_OUTER);
    *top = 0xF0 - (int16_t)RH(m + E_Y) + (int16_t)RH(m + E_TOP);
}

/* picture element `e`, `down` rows lower, only over a bar's frame (columns lo - hi, the bar's top row `top`
   before the move), its rows from NARROW_KEEP under the bar's top on `cut` rows higher. `short_side` 0 / 1:
   the frame's outer lines (its top row, at the bar's top, and its bottom row) one column short at that side's
   inner end, their corner pixels left out (the partner's copy); -1 whole. */
static void frame_cut(Cpu *c, uint32_t e, int lo, int hi, int top, int down, int cut, int short_side) {
    uint32_t copy = hud_scratch;
    int lo_edge = short_side == 1 ? lo + 1 : lo, hi_edge = short_side == 0 ? hi - 1 : hi;
    top += down;
    int y0 = top - FRAME_ABOVE, y1 = top + FRAME_BELOW, mid = cut ? top + NARROW_KEEP : top + 1;
    memcpy(HOST(copy), HOST(e), 0x40);
    WH(copy + E_Y, (uint32_t)((int16_t)RH(e + E_Y) + down));         /* (a picture's y runs down) */
    hud_element_boxed(c, copy, lo_edge, hi_edge, y0, top + 1);
    if (mid > top + 1) hud_element_boxed(c, copy, lo, hi, top + 1, mid);
    WH(copy + E_Y, (uint32_t)((int16_t)RH(e + E_Y) + down - cut));
    hud_element_boxed(c, copy, lo, hi, mid, y1 - 1 - cut);
    hud_element_boxed(c, copy, lo_edge, hi_edge, y1 - 1 - cut, y1 - cut);
}

/* side s has a partner's bar under its main one (the HUD's +12 / +32: the side's fighter): in 2X the
   main ones are fighters 0 and 2; in 2XVARIABLE whichever of each pair is on the stage, as VARIABLE's
   players' bar follows it (hud/health_bars.c), the one standing by under it */
static int partner_index(uint32_t main) {
    return main == FIGHTER(0) ? 1 : main == FIGHTER(2) ? 3 : !tagging() ? -1 : main == FIGHTER(1) ? 0 : main == FIGHTER(3) ? 2 : -1;
}
static int partner_of(uint32_t o, int s) { return partner_index(RW(o + (s ? 32 : 12))); }
static int partners_shown(void) { return fourth_on() && rt_health_bars && (int16_t)RH(BATTLE + B_LAYOUT) == LAYOUT_PAIR_VS_ONE; }

/* object/hud.c hud_guard, MULTI and MULTI NARROW: the guard graphics, but not inside a partner's bar. Its empty
   part is see-through, as the main bar's is, and the guard graphics lie under it: they showed through the bar
   (Dan, 7 Dec: "don't show the guard bar inside the health bar"). Drawn a side at a time (the screen's left
   and right halves), around the partner bar's own rows and columns.
   MULTI NARROW: first the guard graphics again NARROW_CUT rows higher, only in the rows the thinner main bar
   left above where they start and inside each bar's frame, so their background shows as a strip between the
   main bar and the partner's (Dan, 7 Dec); the strip keeps out of the partner's bar too.
   0: nothing to keep them out of, the caller draws them as they are. */
#define GUARD_TOP     9                     /* the guard graphics' first row: this far under the bar's top */
#define SCREEN_MID    192                   /* (the HUD's own columns: 384 across) */
int hud_guard_boxed(Cpu *c, uint32_t o, int up, int x0, int x1, int y0, int y1);
void hud_guard_fill(Cpu *c, uint32_t o);
int twox_hud_guard(Cpu *c, uint32_t o) {
    if (!partners_shown() || (partner_of(o, 0) < 0 && partner_of(o, 1) < 0)) return 0;
    int cut = twox_bars_cut(), fill = 0;
    for (int s = 0; s < 2; s++) {
        uint32_t m = o + HUD_SIDE[s].empty;
        int lo, hi, top, half0 = s ? SCREEN_MID : -FAR, half1 = s ? FAR : SCREEN_MID;
        frame_box(m, s, &lo, &hi, &top);
        if (partner_of(o, s) < 0) { fill = hud_guard_boxed(c, o, 0, half0, half1, -FAR, FAR); continue; }
        int bx0 = (int16_t)RH(m + E_X), bx1 = bx0 + BAR_FULL;                    /* the partner bar's columns */
        int by0 = top + narrow_dy(cut), by1 = by0 + (int16_t)RH(m + E_HEIGHT) - cut;   /*   and rows */
        if (cut) {
            int y0 = top + FRAME_BELOW - cut, y1 = top + GUARD_TOP + 1;          /* (+ the partner frame's corner) */
            int ym = y1 < by0 ? y1 : by0;
            hud_guard_boxed(c, o, cut, lo, hi, y0, ym);
            if (y1 > ym) { hud_guard_boxed(c, o, cut, lo, bx0, ym, y1); hud_guard_boxed(c, o, cut, bx1, hi, ym, y1); }
        }
        fill = hud_guard_boxed(c, o, 0, half0, half1, -FAR, by0);
        hud_guard_boxed(c, o, 0, half0, half1, by1, FAR);
        hud_guard_boxed(c, o, 0, half0, bx0, by0, by1);
        hud_guard_boxed(c, o, 0, bx1, half1, by0, by1);
    }
    if (fill) hud_guard_fill(c, o);   /* the stun bar's fill, a rectangle: once, where the game puts it */
    return 1;
}

/* object/hud.c part_bars, MULTI NARROW: the HUD's picture with both main bars' frames `cut` rows shorter;
   0 if the two bars are not level, drawn as it is then */
int twox_hud_picture(Cpu *c, uint32_t o, int cut) {
    if (!hud_scratch && !(hud_scratch = rt_alloc_ext(6 * 0x40, 64, "2x partners' health bars"))) return 0;
    int lo[2], hi[2], top[2];
    for (int s = 0; s < 2; s++) frame_box(o + HUD_SIDE[s].empty, s, &lo[s], &hi[s], &top[s]);
    if (top[0] != top[1] || hi[0] > lo[1]) return 0;
    uint32_t pic = o + HUD_PICTURE;
    int y0 = top[0] - FRAME_ABOVE, y1 = top[0] + FRAME_BELOW;
    hud_element_boxed(c, pic, -FAR, FAR, -FAR, y0);                  /* all but the two frames, as it is */
    hud_element_boxed(c, pic, -FAR, FAR, y1, FAR);
    hud_element_boxed(c, pic, -FAR, lo[0], y0, y1);
    hud_element_boxed(c, pic, hi[0], lo[1], y0, y1);
    hud_element_boxed(c, pic, hi[1], FAR, y0, y1);
    for (int s = 0; s < 2; s++) frame_cut(c, pic, lo[s], hi[s], top[s], 0, cut, -1);
    return 1;
}

void twox_hud_partners(Cpu *c, uint32_t o) {
    if (!fourth_on() || !rt_health_bars || (int16_t)RH(BATTLE + B_LAYOUT) != LAYOUT_PAIR_VS_ONE) return;
    if (!hud_scratch && !(hud_scratch = rt_alloc_ext(6 * 0x40, 64, "2x partners' health bars"))) return;
    int halted = (int8_t)RB(GAME + 89) != 0 || (int8_t)RB(GAME + 145) != 0;
    int bright = !((int8_t)RB(BATTLE + 37) != 0 || halted);
    for (int s = 0; s < 2; s++) {
        uint32_t main = RW(o + (s ? 32 : 12));
        int n = partner_of(o, s);
        if (n < 0) continue;
        uint32_t p = FIGHTER(n);
        int in = n != 3 || RB(p + F_IN);
        int hp = in ? (int16_t)RH(p + F_HEALTH) : BAR_FULL;
        if (hp < 0) hp = 0;
        if (hp > BAR_FULL) hp = BAR_FULL;
        int *red = &partner_red[s];
        static int bar_of[2] = { -1, -1 };              /* whose bar it was: in 2XVARIABLE a tag swaps the two */
        if (bar_of[s] != n) { bar_of[s] = n; *red = hp; }   /* a new fighter's bar: its true value at once, no red drain (Dan, 10 Dec) */
        uint32_t main_fill = o + HUD_SIDE[s].fill;
        int sliding_in = (int16_t)RH(main_fill + E_LENGTH) == 0 && (int16_t)RH(main + F_HEALTH) > 0;
        if (sliding_in) *red = hp = 0;                      /* the main bar is only its empty part yet */
        if (!halted && (int16_t)RH(o + HUD_SIDE[s].step) == 0 && *red > hp) (*red)--;
        if (*red < hp) *red = hp;
        uint32_t m = o + HUD_SIDE[s].empty;
        int cut = twox_bars_cut();
        /* the bar: the empty part (see-through, as the main's), the red part and the fill run from the inner end */
        hud_rect(c, piece(1, m, m, s, 0, BAR_FULL, cut), EMPTY_ALPHA, -1);
        if (*red > 0) hud_rect(c, piece(2, o + HUD_SIDE[s].red, m, s, BAR_FULL - *red, *red, cut), 0xFF, -1);
        if (hp > 0) {
            uint32_t fill = piece(3, o + HUD_SIDE[s].fill, m, s, BAR_FULL - hp, hp, cut);
            uint32_t colour = in && hp < 43 ? HUD_LOW : RH(HUD_COLOURS + 2u * (uint32_t)(int32_t)(int8_t)RB(o + HUD_SIDE[s].colour));
            slim_colour(fill, colour, bright, s);
            hud_rect(c, fill, 0xFF, s);
        }
        /* the frame: the HUD's picture as far lower, only where the main bar's frame is */
        { int lo, hi, top; frame_box(m, s, &lo, &hi, &top); frame_cut(c, o + HUD_PICTURE, lo, hi, top, narrow_dy(cut), cut, s); }
        uint32_t name = hud_scratch + 4 * 0x40u;            /* its name, directly under the first */
        memcpy(HOST(name), HOST(o + HUD_SIDE[s].name), 0x40);
        int ch = (int8_t)RB(p + F_CHARACTER);
        if (ch < 0) continue;
        WH(name + E_PICTURE, (uint32_t)(RB(NAME_PICTURES + (uint32_t)ch) + HUD_SIDE[s].name_base));
        WH(name + E_Y, (uint32_t)((int16_t)RH(name + E_Y) + NAME_DY));   /* (a picture's y runs down) */
        hud_element(c, name);
    }
}

/* The partner's portrait (Dan, 5 Dec): a copy of the side's portrait element with the partner's picture, set
   a little in from the main one, level with it (Dan, 5 Dec), drawn by part_bars just after the side's
   green wings and before its health bar (object/hud.c), so it is in front of the wings and behind the health
   bar and the main portrait (drawn later, part_ten). Its palette is the partner's own line, as the main
   portrait's is its fighter's (health_bars.c: +2 of the element = the fighter's palette slot, +13): it flashes
   with the partner's hits as the main portrait does with its fighter's. Not before fighter 3 is in. */
#define PORTRAIT_DX   12                    /* in from the main portrait, towards the middle */
#define PORTRAITS     0x08A26D76u           /* the portrait picture by character: added to the side's base */
void twox_hud_portrait(Cpu *c, uint32_t o, int s) {
    if (!fourth_on() || !rt_health_bars || (int16_t)RH(BATTLE + B_LAYOUT) != LAYOUT_PAIR_VS_ONE) return;
    if (!hud_scratch && !(hud_scratch = rt_alloc_ext(6 * 0x40, 64, "2x partners' health bars"))) return;
    int n = partner_of(o, s);
    if (n < 0) return;
    uint32_t p = FIGHTER(n);
    if (n == 3 && !RB(p + F_IN)) return;
    int ch = (int8_t)RB(p + F_CHARACTER);
    if (ch < 0) return;
    uint32_t e = hud_scratch + 5 * 0x40u;
    memcpy(HOST(e), HOST(o + (s ? 0x8F4u : 0x2B4u)), 0x40);
    WH(e + E_PICTURE, (uint32_t)(RB(PORTRAITS + (uint32_t)ch) + (s ? 0x1AA : 0x17D)));
    WB(e + 2, RB(p + F_PALETTE));
    WH(e + E_X, (uint32_t)((int16_t)RH(e + E_X) + (s ? -PORTRAIT_DX : PORTRAIT_DX)));
    hud_element(c, e);
}

/* ---------------------------------------------------------------- the round's line-up */
/* round_lineup (0x08829460, fighter/round_setup.c), after: DRAMATIC's layout 3, fighter 3 out. Fighter 3 is
   NOT put in here: the round's line-up runs before the VS screen and the fighters' entrances (screen 2's
   steps 1 and 2), which wait on the fighters in play and hung with a fourth one there (Dan, 4 Dec, Ryu and
   Ken against Chun-Li). It is only noted that this round wants it; it joins once the fight proper runs. */
int twox_round_lineup(Cpu *c, uint32_t g, int after) {
    (void)c; (void)g;
    if (!after || !fourth_on()) return 0;
    fighter_3_out();                        /* last round's: out, and what it borrowed back */
    wanted = (int16_t)RH(BATTLE + B_LAYOUT) == LAYOUT_PAIR_VS_ONE;
    if (!wanted) rt_warn("2x: line-up %d, not DRAMATIC's: no fourth fighter", (int16_t)RH(BATTLE + B_LAYOUT));
    return 0;
}

/* the fight proper: the game's first three words 1, 2, 3 (task 0's fight loop, screen 2, its step 3; as the
   game's own run_lines, task/fight_screens.c, asks it), after the VS screen and the entrances */
static int fight_proper(void) { return RH(GAME) == 1 && RH(GAME + G_SCREEN) == SCREEN_ROUNDS && RH(GAME + 4) == 3; }

/* Its place at the start: the game's line-up 3 puts fighter 2 0x60 from the middle (0x280) and the second
   of the players' pair 0x4A (fighter/state.c fighter_start_place); fighter 3 as fighter 2's partner, 0x4A
   on its side, the players' pair mirrored. It took fighter 2's own place, right behind it (Dan, 4 Dec: with
   Ryu and Ken the one behind could not be seen). */
#define F_FACING      11                    /* u8: 0 facing right */
#define START_MIDDLE  0x280
#define START_PARTNER 0x4A
static void start_place(uint32_t f) {
    WH(f + F_X, (uint16_t)(START_MIDDLE + (RB(f + F_FACING) == 0 ? START_PARTNER : -START_PARTNER)));
}

/* fighter_start_place (0x08864BC8, fighter/state.c), after: each round's start, fighter 3 too */
int twox_start_place(Cpu *c, uint32_t f, int after) {
    (void)c;
    if (!after || !in_fight() || (int8_t)RB(f + F_ID) != 3) return 0;
    start_place(f);
    if (tagging()) twovar_round_start();    /* 2XVARIABLE: beside fighter 2, then out as the players' partner goes */
    return 0;
}

/* fade_layout_60 (0x0882DE3C, task/fight_round.c), after: a super's dark screen. The game dims each fighter by
   its palette slot's fade (FADE_BY_SLOT, pool.c colour_dimmed): in line-up 3 the side that isn't doing the
   super goes dark, a partner of the one doing it stays lit. Fighter 3's own slot (FOURTH_PALETTE) the same:
   dark with its side when the near side does the super; lit with its partner when either of them does it,
   and then the near side dark */
#define FADE_BY_SLOT  0x092E11A0u           /* u8 by palette slot: how bright it is drawn, 0xFF full */
#define FADE_ALL      0x092E1220u           /* u8: the level the dark screen set */
#define F_FADES       237                   /* s8: its super darkens the fight */
#define SLOT_LINES    8
static void fade_lines(int first, uint8_t level) { for (int i = 0; i < SLOT_LINES; i++) WB(FADE_BY_SLOT + (uint32_t)(first + i), level); }
int twox_super_dark(Cpu *c, uint32_t rec, int after) {
    (void)c; (void)rec;
    if (!after || !in_fight() || !RB(FIGHTER(3) + F_IN)) return 0;
    int near = RB(FIGHTER(0) + F_FADES) || RB(FIGHTER(1) + F_FADES), far = RB(FIGHTER(2) + F_FADES) || RB(FIGHTER(3) + F_FADES);
    uint8_t dark = RB(FADE_ALL);
    if (far) {
        fade_lines(0x48, 0xFF); fade_lines(FOURTH_PALETTE, 0xFF);
        if (!near) { fade_lines(0, dark); fade_lines(0x40, dark); }
    } else fade_lines(FOURTH_PALETTE, RB(FADE_BY_SLOT + 0x48));
    return 0;
}

/* fade_slots (0x0882DE00, task/fight_round.c), before: whatever dims fighter 2's slots (0x48 - 0x4F: the
   pause, a round's end, the super's dark screen) dims fighter 3's own (FOURTH_PALETTE) the same */
int twox_fade_slots(Cpu *c, uint32_t first, int after) {
    if (after || !in_fight()) return 0;
    uint32_t count = c->r[5];
    if (first <= 0x48 && first + count > 0x48) fade_lines(FOURTH_PALETTE, (uint8_t)c->r[6]);
    return 0;
}

/* ---------------------------------------------------------------- the end of the mode */
/* DRAMATIC's ending runs as it is (Dan, 4 Dec): CONGRATULATIONS!!, the mode's name and ALL CLEAR, the staff
   roll, GAME OVER, the MODE MENU. The name is the records' DRAMATIC BATTLE (CLEAR_NAME, drawn as text by
   0x088D18D4 through game_text, which translations.c hooks): 2X DRAMATIC BATTLE instead (its id
   records.two_x_dramatic_battle in a translation), kept centred. There is no ranking of 2X yet (Dan: a
   SCORE RANKING+ tile later, for every new mode): each clear is a line in saves/2x_scores.txt for it to read */
#define CLEAR_NAME     0x08A00184u            /* "DRAMATIC BATTLE" */
#define CLEAR_NAME_AT  0x088D18D4u            /* the ALL CLEAR screen's call */
#define CLEAR_LETTER   16                     /* font 2 */
#define F_SCORE        352                    /* u32 */
static uint32_t clear_name;
const char *translations_id(const char *id);

static void clear_note(const char *mode, const char *cleared) {
    if (clear_noted) return;
    clear_noted = 1;
    int side = (int8_t)RB(GAME + G_PLAYER_SIDE) == 2;
    uint32_t player = FIGHTER(side), partner = FIGHTER(side ^ 1);
    char path[1200];
    snprintf(path, sizeof path, "%s", rt_save_root);
    char *ms = strrchr(path, '/');
    if (ms && !strcmp(ms, "/ms0")) *ms = 0;
    strncat(path, "/2x_scores.txt", sizeof path - strlen(path) - 1);
    FILE *f = fopen(path, "a");
    if (!f) { rt_warn("2x: can't write %s", path); return; }
    time_t now = time(NULL);
    char when[32]; strftime(when, sizeof when, "%Y-%m-%d %H:%M", localtime(&now));
    fprintf(f, "%s\t%s %s\tscore %u\tcharacter %d\tpartner %d\tset %d\n", when,
            mode, cleared, RW(player + F_SCORE), (int8_t)RB(player + F_CHARACTER), (int8_t)RB(partner + F_CHARACTER), RB(GAME + G_SECOND_SET) ? 2 : 1);
    fclose(f);
    rt_log("2x: %s %s, score %u noted in %s", mode, cleared, RW(player + F_SCORE), path);
}

/* game_text (0x0880A6CC), before (from translations_text): 1 when it has put the 2X name in */
/* 2XVARIABLE BATTLE (twovar.c) ends as VARIABLE does, its name VARIABLE BATTLE's (VARIABLE_NAME at its call):
   2X VARIABLE BATTLE instead, styled as 2X DRAMATIC BATTLE's (Dan, 10 Dec; records.two_x_variable_battle),
   the same way, and its clear noted in the same file under that name; its second line (ALL_CLEAR at its
   call) COMPLETE (Dan, 10 Dec: "2X VARIABLE BATTLE COMPLETE"; records.complete) */
#define VARIABLE_NAME     0x08A00144u         /* "VARIABLE BATTLE" */
#define VARIABLE_NAME_AT  0x088D17BCu
#define ALL_CLEAR         0x08A00154u         /* "ALL CLEAR" */
#define VARIABLE_CLEAR_AT 0x088D17D4u
static uint32_t clear_line;
int twox_clear_text(Cpu *c, uint32_t s) {
    const char *t, *english;
    if (s == CLEAR_NAME && c->r[31] == CLEAR_NAME_AT && ladder()) { english = "2X DRAMATIC BATTLE"; t = translations_id("records.two_x_dramatic_battle"); }
    else if (s == VARIABLE_NAME && c->r[31] == VARIABLE_NAME_AT && tagging()) { english = "2X VARIABLE BATTLE"; t = translations_id("records.two_x_variable_battle"); }
    else if (s == ALL_CLEAR && c->r[31] == VARIABLE_CLEAR_AT && tagging()) {
        t = translations_id("records.complete");
        if (!t) t = "COMPLETE";
        if (!clear_line) clear_line = rt_alloc_ext(64, 4, "2x complete line");
        if (!clear_line) return 0;
        size_t n = strnlen(t, 63), en = strlen((const char *)HOST(s));
        memcpy(HOST(clear_line), t, n); WB(clear_line + (uint32_t)n, 0);
        c->r[4] = clear_line;
        c->r[6] = (uint32_t)((int32_t)(int16_t)c->r[6] + CLEAR_LETTER * ((int)en - (int)n) / 2);
        return 1;
    }
    else return 0;
    if (!t) t = english;
    if (!clear_name) clear_name = rt_alloc_ext(64, 4, "2x all clear name");
    if (!clear_name) return 0;
    size_t n = strnlen(t, 63), en = strlen((const char *)HOST(s));
    memcpy(HOST(clear_name), t, n); WB(clear_name + (uint32_t)n, 0);
    c->r[4] = clear_name;
    c->r[6] = (uint32_t)((int32_t)(int16_t)c->r[6] + CLEAR_LETTER * ((int)en - (int)n) / 2);
    clear_note(english, tagging() ? "COMPLETE" : "ALL CLEAR");
    return 1;
}

/* fighter 3 joins as a copy of fighter 2 as it stands at the fight's first frame (a live, stepped fighter:
   its animation, place and character tables; one set up by hand from fewer fields hangs the CPU's reach
   check), then made a fighter of its own: number 3, played by the CPU, no pad; and fighter 2's record */
static void fighter_3_in(void) {
    uint32_t f2 = FIGHTER(2), f3 = FIGHTER(3);
    if (!borrowed) {
        for (int t = 0; t < 4; t++) lists_kept[t] = RW(SPRITE_LISTS[t] + 12);
        memcpy(record_kept, HOST(RECORDS + 3 * RECORD_SIZE), RECORD_SIZE);
        memcpy(fighter_kept, HOST(f3), sizeof fighter_kept);
        volume_at = SIDE_VOLUMES + 4u * (uint32_t)(int16_t)RH(BATTLE + B_LAYOUT) + 3;
        volume_kept = RB(volume_at);
        borrowed = 1;
    }
    WB(volume_at, RB(volume_at - 1));   /* its sounds: the line-up has no side 3, whose -1 loses most of them */
    int own = fourth_ready();
    memcpy(HOST(f3), HOST(f2), 0x498);
    WB(f3 + F_IN, 1); WB(f3 + F_NUMBER, 3); WB(f3 + F_ID, 3); WB(f3 + F_PAD, 255); WB(f3 + F_IS_CPU, 1);
    for (int t = 0; t < 4; t++) WW(SPRITE_LISTS[t] + 12, RW(SPRITE_LISTS[t] + 8));
    if (own) {
        /* its own character: its heap's pictures, sprites and palettes, its own routine record, and the
           game's round start (fighter_round_start 0x08865290, run by its frame while +4 is 0) sets it up
           for that character as it does every fighter */
        for (int t = 0; t < 3; t++) WW(SPRITE_LISTS[t] + 12, fourth_lists[t]);
        WB(f3 + F_CHARACTER, pair_second);
        if (own_ism != -100) WB(f3 + F_ISM, (uint32_t)own_ism);
        if (own_colour >= 0) WB(f3 + F_COLOUR, (uint32_t)own_colour);
        WH(f3 + F_DRAW_LIST, 3);                            /* its own sprite lists: the VS screen sets this for the */
        WW(f3 + F_COMPANION, 0); WW(f3 + F_COMPANION_2, 0); /* line-up's three; and not fighter 2's companions */
        WW(f3 + F_ROUTINES, RECORDS + 3 * RECORD_SIZE);
        WW(RECORDS + 3 * RECORD_SIZE + 192, fourth_data); WW(RECORDS + 3 * RECORD_SIZE + 196, fourth_data + 0x208);
        WB(f3 + F_ROUTINE, 0); WB(f3 + F_STEP, 0); WB(f3 + 6, 0); WB(f3 + 7, 0);
        if (fourth_voices) {                                /* its own voices: bank number 3 */
            WW(SPRITE_LISTS[3] + 12, FOURTH_BANK);
            WW(CUE_LISTS + 4u * (2 + FOURTH_BANK), fourth_cues);
        }
    } else {
        memcpy(HOST(RECORDS + 3 * RECORD_SIZE), HOST(RECORDS + 2 * RECORD_SIZE), RECORD_SIZE);
    }
    WB(f3 + F_SIDE, 1); WB(f3 + F_SIDE_B, 1); WB(f3 + F_TARGETS, 0x03);   /* its own place: not fighter 2's 0 */ WB(FIGHTER(2) + F_TARGETS, 0x03);
    WB(FIGHTER(0) + F_TARGETS, 0x0C); WB(FIGHTER(1) + F_TARGETS, 0x0C);
    start_place(f3);
    if (tagging()) twovar_fourth_in();      /* 2XVARIABLE: fighter 2's partner, out as the players' partner goes; the players face fighter 2 */
    else {
        WW(FIGHTER(0) + F_OPPONENT, f2); WW(FIGHTER(1) + F_OPPONENT, f3);
        WW(f2 + F_OPPONENT, FIGHTER(0)); WW(f3 + F_OPPONENT, FIGHTER(1));
    }
    joined = 1;
    fourth_colours = -1;                    /* its palette line loaded afresh this round (twox_palette_slot) */
    if (own) rt_log("2x: fighter 4 in at the fight's start, its own character %d", pair_second);
    else rt_log("2x: fighter 4 in at the fight's start, character %d as fighter 3's", (int)RB(f2 + F_CHARACTER));
}

/* game_fight_screen_1 (0x08823A34, task/fight.c), before: the select, VS and continue screens: fighter 3 out */
int twox_fight_screen_1(Cpu *c, uint32_t g, int after) {
    (void)c; (void)g;
    if (!after && (on || freeplus_on() || twovar_chosen())) { fighter_3_out(); wanted = 0; }
    return 0;
}

/* ---------------------------------------------------------------- sides and character */
/* fighter_side_numbers (0x0886499C, fighter/fighter_frame.c), after: the round start's side numbers come from
   the layout's tables, where fighter 3 has none in layout 3: 2X's two pairs instead */
int twox_side_numbers(Cpu *c, uint32_t f, int after) {
    (void)c;
    if (!after || !in_fight()) return 0;
    int n = (int)RB(f + F_ID);
    if (n < 0 || n > 3) return 0;
    WB(f + F_SIDE, n < 2 ? 0 : 1);
    WB(f + F_TARGETS, n < 2 ? 0x0C : 0x03);
    if (n == 3) WB(f + F_SIDE_B, 1);
    return 0;
}

/* fighters_frame (0x08858E80, fighter/fighter_frame.c), before: every frame the fighters run. Fighter 3 joins
   on the fight proper's first frame, once fighter 2 is in with its character's tables; then who faces whom */
/* The enemy pair's super meter (+366, 0 - 144), one for the two of them. On DRAMATIC's line-up the players'
   pair already has one (fighter/meter.c meter_gain: fighter 0's, copied to fighter 1; their spending through
   fighter_frame.c's pair helpers), and fighter 2 has its own. In 2X fighter 3 is fighter 2's partner: what
   each of them spent since the last frame comes off the pair's meter, which both then hold; of what they
   gained, the larger (DRAMATIC refills every fighter's meter by 2 a frame, gauge_fill in meter.c: taken from
   both, the pair's would fill twice as fast). Fighter 3 comes in as a copy of fighter 2, with its ISM, so
   the pair has one ISM too. */
#define F_METER       366
#define METER_FULL    0x90
static int enemy_meter = -1;                /* the pair's meter last frame, -1 before fighter 3 is in */
static void share_enemy_meter(void) {
    int m2 = (int16_t)RH(FIGHTER(2) + F_METER), m3 = (int16_t)RH(FIGHTER(3) + F_METER);
    int now = m2;
    if (enemy_meter >= 0) {
        int d2 = m2 - enemy_meter, d3 = m3 - enemy_meter;
        int gain = d2 > d3 ? d2 : d3;
        now = enemy_meter + (gain > 0 ? gain : 0) + (d2 < 0 ? d2 : 0) + (d3 < 0 ? d3 : 0);
    }
    if (now < 0) now = 0;
    if (now > METER_FULL) now = METER_FULL;
    WH(FIGHTER(2) + F_METER, (uint32_t)now); WH(FIGHTER(3) + F_METER, (uint32_t)now);
    enemy_meter = now;
}

int twox_fighters_frame(Cpu *c, uint32_t a0, int after) {
    (void)a0;
    if (!fourth_on()) return 0;
    if (tagging()) { twovar_frame(after); if (after) twovar_person_calls(c); }
    if (after) return 0;
    if (wanted && !joined && fight_proper() && RB(FIGHTER(2) + F_IN) && RW(FIGHTER(2) + F_TABLES_SET)) fighter_3_in();
    if (!in_fight() || !RB(FIGHTER(3) + F_IN)) { enemy_meter = -1; return 0; }
    share_enemy_meter();
    return 0;
}

/* targets_by_layout (0x08859418, task/fight_round.c), in its place: each frame, before the fighters' own
   frames and the note of which side each one's opponent is on, the game picks the lone fighter's opponent
   (line-up 3: fighter 2 against 0 and 1). With four in the fight every fighter's is picked here instead */
int twox_targets(Cpu *c, uint32_t a0, int after) {
    (void)a0;
    if (after || !in_fight() || !RB(FIGHTER(3) + F_IN)) return 0;
    if (tagging()) twovar_targets(c); else retarget(c);
    return 1;
}

/* ---------------------------------------------------------------- knock-outs and the round's end */
/* hit_sides (0x088261E0, fighter/hit_check.c), after: bit 0 the far side down, bit 1 the near side: in 2X a
   side is down only when both of its fighters are */
int twox_hit_sides(Cpu *c, uint32_t g, int after) {
    (void)g;
    if (!after || !in_fight()) return 0;
    if (tagging()) { if (RB(FIGHTER(3) + F_IN)) c->r[2] = twovar_sides(c->r[2]); return 0; }
    uint32_t now = 0;
    if (down(2) && down(3)) now |= 1;
    if (down(0) && down(1)) now |= 2;
    c->r[2] = now;
    return 0;
}

/* set_battle_28_once (0x088748FC, object/small_steps.c), before: the round's first knock-out (its slow finish):
   in 2X only once the fighter's partner is down too; until then the fight goes on against the partner */
int twox_first_ko(Cpu *c, uint32_t f, int after) {
    if (after || !in_fight()) return 0;
    int n = (int)RB(f + F_ID);
    if (n < 0 || n > 3 || down(n ^ 1)) return 0;
    if (tagging()) {                        /* 2XVARIABLE: the players' pair is VARIABLE's own */
        if (n < 2 || !RB(FIGHTER(3) + F_IN) || (int8_t)RB(GAME + 137)) return 0;   /* (+137: either down ends it) */
        rt_log("2xvar: fighter %d down, its partner comes in", n + 1);
        return 1;
    }
    rt_log("2x: fighter %d down, its partner fights on", n + 1);
    retarget(c);
    return 1;
}

/* fighters_both_in_step_6 (0x088632C4, fighter/state.c), after: the round is won (the winners' poses) only
   when both fighters of one pair are knocked out */
int twox_both_down(Cpu *c, uint32_t a0, int after) {
    (void)a0;
    if (!after || !in_fight() || !c->r[2]) return 0;
    if (tagging()) { if (RB(FIGHTER(3) + F_IN)) c->r[2] = twovar_both_down(a0, c->r[2]); return 0; }
    if (!((knocked_out(0) && knocked_out(1)) || (knocked_out(2) && knocked_out(3)))) c->r[2] = 0;
    return 0;
}

/* vitality_lead_by_mode (0x08828184, task/fight_round.c), after: time is up. The game's line-up 3 weighs
   fighters 0 and 1 against twice fighter 2, so fighter 3's life counted for nothing (and fighter 2's twice).
   With the fourth fighter in, each pair's life is added up, a knocked-out fighter's as none, and the pair
   with more wins the round (BATTLE + 12: 1 the first pair, 2 the second, 3 level) (Dan, 11 Dec) */
int twox_time_up(Cpu *c, uint32_t a0, int after) {
    (void)c; (void)a0;
    if (!after || !in_fight() || (int16_t)RH(BATTLE + B_LAYOUT) != LAYOUT_PAIR_VS_ONE) return 0;
    int life[4];
    for (int i = 0; i < 4; i++) { life[i] = (int16_t)RH(FIGHTER(i) + F_HEALTH); if (life[i] < 0) life[i] = 0; }
    int first = life[0] + life[1], second = life[2] + life[3];
    WB(BATTLE + 12, (uint8_t)(first == second ? 3 : first > second ? 1 : 2));
    rt_log("2x: time up, %d + %d against %d + %d", life[0], life[1], life[2], life[3]);
    return 0;
}

/* round_last_frames_for_kind (0x0882687C, task/fight_round.c), before: the round's end waits until the
   line-up's fighters have finished (BATTLE + 11, a bit each, against ROUND_END_SIDE's bits for layout 3); with
   fighter 3 in, all four bits stand for the line-up's */
int twox_round_end_wait(Cpu *c, uint32_t x, int after) {
    (void)c; (void)x;
    if (after || !in_fight()) return 0;
    uint8_t want = (uint8_t)RB(ROUND_END_SIDE + (uint32_t)(int16_t)RH(BATTLE + B_LAYOUT));
    if (RB(BATTLE + B_ROUND_DONE) == ALL_FOUR && want != ALL_FOUR) WB(BATTLE + B_ROUND_DONE, want);
    return 0;
}

/* ---------------------------------------------------------------- palettes and bodies */
/* Its own palette line's colours. The game loads the line-up's three fighters' colours with the line-up
   (fighter 3, a copy of fighter 2, says it has them: its shade, +657, is fighter 2's), and a fighter's own
   reloads them only when its shade changes (a hit, a super's flash), so its line stayed empty and fighter 3
   drew see-through, its shadow and hit sparks alone showing (Dan, 4 Dec). Its colour's palettes from its
   side's list (palette_by_side 0x0886EE28) and its effect rows (palettes_effect_and_side 0x0886F5D8),
   each asked with a shade it does not have, once a round and again if its character or colour changes. */
#define F_SHADE       657                   /* s8: the shade its palettes have (fighter/palettes.c) */
#define NO_SHADE      0x80                  /* a shade no fighter has */
void f_0886EE28(Cpu *c);                    /* palette_by_side (fighter, shade), fighter/palettes.c */
void f_0886F5D8(Cpu *c);                    /* palettes_effect_and_side (fighter, shade) */
void f_0886EFEC(Cpu *c);                    /* fighter_mode_palette (fighter, shade): Ingrid's effect lines */
#define INGRID        0x29
void f_0880AEA8(Cpu *c);                    /* palette_load (-, colours, -, line, lines), gfx/palettes.c */

static void fourth_palettes(Cpu *c, uint32_t f) {
    uint8_t shade = (uint8_t)RB(f + F_SHADE);
    uint32_t keep[32];
    memcpy(keep, c->r, sizeof keep);
    WB(f + F_SHADE, NO_SHADE); c->r[4] = f; c->r[5] = 0; f_0886F5D8(c);
    WB(f + F_SHADE, NO_SHADE); c->r[4] = f; c->r[5] = 0; f_0886EE28(c);
    /* Ingrid's colours are 256-byte rows of eight lines: her effects (her specials' fire) in lines 4 - 7 of
       her slot, which the game loads for her by fighter_mode_palette; the two above left them empty or in
       the effects table's colours, so fighter 3's specials drew in the wrong colours (Dan, 10 Dec: 4 x Ingrid,
       one Ingrid's specials green) */
    if (RB(f + F_CHARACTER) == INGRID) {
        WB(f + F_SHADE, NO_SHADE); c->r[4] = f; c->r[5] = 0; f_0886EFEC(c);
        /* and line 3 of her row, which the effects table's row had taken */
        c->r[4] = 0; c->r[5] = RW(0x092D9E00u + 4u * (uint32_t)(int8_t)RB(f + F_ID)) + ((uint32_t)RB(f + F_COLOUR) << 8) + 0x60;
        c->r[6] = 0; c->r[7] = RB(f + F_PALETTE) + 3u; c->r[8] = 1; f_0880AEA8(c);
    }
    WB(f + F_SHADE, shade);
    memcpy(c->r, keep, sizeof keep);
}
/* fighter_set_slot (0x08864D40, fighter/hit.c), after: a fighter's palette slot from the line-up's table
   (0x08A19622), which in layout 3 gives fighter 3 slot 0, fighter 0's: its colours then went into fighter
   0's palettes and back (Dan, 4 Dec: Ryu and Ken in Cammy's colours). Fighter 3 shares fighter 2's slot. */
int twox_palette_slot(Cpu *c, uint32_t f, int after) {
    if (!after || !in_fight() || (int8_t)RB(f + F_ID) != 3) return 0;
    if (RB(f + F_CHARACTER) == RB(FIGHTER(2) + F_CHARACTER) && RB(f + F_COLOUR) == RB(FIGHTER(2) + F_COLOUR)) { WB(f + F_PALETTE, RB(FIGHTER(2) + F_PALETTE)); return 0; }
    WB(f + F_PALETTE, FOURTH_PALETTE);
    int colours = RB(f + F_CHARACTER) << 8 | RB(f + F_COLOUR);
    if (colours != fourth_colours) { fourth_colours = colours; fourth_palettes(c, f); }
    return 0;
}

void f_08875FB8(Cpu *c);                    /* fighters_push_apart (a, b), fighter/hit_check.c */
static void push_apart(Cpu *c, uint32_t a, uint32_t b) {
    WB(a + 648, 0); WB(b + 648, 0);         /* both push counts cleared first, as the game's own pairs */
    c->r[4] = a; c->r[5] = b; f_08875FB8(c);
}

/* fighters_push_by_layout (0x08873D5C, fighter/hit_check.c), after: layout 3 pushes fighters 0 and 1 off
   fighter 2 only, so fighter 3 was walked through (Dan, 4 Dec: Ken could not reach the other Cammy);
   fighters 0 and 1 against fighter 3 too */
int twox_push_apart(Cpu *c, uint32_t a0, int after) {
    (void)a0;
    if (!after || !in_fight() || !RB(FIGHTER(3) + F_IN)) return 0;
    if ((int16_t)RH(BATTLE + B_LAYOUT) != LAYOUT_PAIR_VS_ONE) return 0;
    uint32_t keep[32];
    memcpy(keep, c->r, sizeof keep);
    push_apart(c, FIGHTER(0), FIGHTER(3));
    push_apart(c, FIGHTER(1), FIGHTER(3));
    memcpy(c->r, keep, sizeof keep);
    return 0;
}

void f_088593D8(Cpu *c);                    /* fighter_note_opponent_side (fighter), fighter/state.c */

/* fighters_note_opponent_side (0x088592E4, fighter/state.c), after: each frame the game notes which side
   every fighter's opponent is on (+697, the facing it turns to), but only for the line-up's fighters
   (layout 3: the first three), so fighter 3 kept the side of the enemy it had first and, given a new one
   behind it, walked backwards without turning (Dan, 4 Dec: the CPU at the far left). */
int twox_note_sides(Cpu *c, uint32_t a0, int after) {
    (void)a0;
    if (!after || !in_fight() || !RB(FIGHTER(3) + F_IN)) return 0;
    if ((int16_t)RH(BATTLE + B_LAYOUT) != LAYOUT_PAIR_VS_ONE) return 0;
    uint32_t keep[32];
    memcpy(keep, c->r, sizeof keep);
    c->r[4] = FIGHTER(3);
    f_088593D8(c);
    memcpy(c->r, keep, sizeof keep);
    return 0;
}

void f_0887530C(Cpu *c);                    /* hit_clash (a, b, a's hit, b's hit), fighter/hit_check.c */
#define F_HIT_TAKEN   272                   /* u32: the hit that touched it this frame */
#define F_HIT_BY      276                   /* u32: whose */

/* fighters_hits (0x08874E6C, fighter/hit_pass.c), after: the game lands the frame's hits through the
   line-up's pairs only (layout 3: 0 - 2 and 1 - 2), so nothing landed on or from fighter 3 (Dan, 4 Dec: Ken
   could not hit the second enemy, and it could not be knocked out: TIME OVER). The pairs 0 - 3 and 1 - 3,
   each passing only a hit that came from the other of the pair (a hit from fighter 2 was landed already). */
int twox_hit_clashes(Cpu *c, uint32_t a0, int after) {
    (void)a0;
    if (!after || !in_fight() || !RB(FIGHTER(3) + F_IN)) return 0;
    if ((int16_t)RH(BATTLE + B_LAYOUT) != LAYOUT_PAIR_VS_ONE) return 0;
    uint32_t keep[32];
    memcpy(keep, c->r, sizeof keep);
    uint32_t f3 = FIGHTER(3);
    for (int n = 0; n < 2; n++) {
        uint32_t f = FIGHTER(n);
        uint32_t f_hit = RW(f + F_HIT_BY) == f3 ? RW(f + F_HIT_TAKEN) : 0;
        uint32_t f3_hit = RW(f3 + F_HIT_BY) == f ? RW(f3 + F_HIT_TAKEN) : 0;
        if (!f_hit && !f3_hit) continue;
        c->r[4] = f; c->r[5] = f3; c->r[6] = f_hit; c->r[7] = f3_hit;
        f_0887530C(c);
    }
    memcpy(c->r, keep, sizeof keep);
    return 0;
}

/* game_clear (0x08822BD8, reset.c), before: leaving a mode for the MODE MENU (0x088325DC: F2, the pause's
   quit) clears the game state; fighter 3 goes out and gives back what it borrowed first, before the next
   mode's select loads its characters (Dan, 4 Dec: F2 out of a 2X fight, then 2X again, crashed) */
int twox_game_clear(Cpu *c, uint32_t a0, int after) {
    (void)c; (void)a0;
    if (!after) { fighter_3_out(); wanted = 0; }
    return 0;
}

/* ---------------------------------------------------------------- the VS screen's second enemy */
/* DRAMATIC's VS screen shows its line-up's three: the player's pair (fighters 0 and 1) and fighter 2. Its
   pieces are list-1 objects of kind 0xE (32 x 0xC0 from 0x09512770), each with its fighter at +92; type 0 is
   the portrait (select_fighter_picture, select/battle_display.c): its picture from the VS sheet (list 11),
   which holds every character's, by the animation PICTURE_ANIMS[choice] + 8 x character, and its four
   palette lines at +13 (4 x its row: 0 - 11; the ISM labels take 12 and 13). The second enemy gets a copy
   of fighter 2's portrait made its own: its picture and palette (lines VS_FOURTH_LINE), 48 further in,
   behind fighter 2's as R.DRAMATIC draws its pair. Its fighter's fields are set as the stage's pair has
   them (fighter 3 is out until the fight: fighter_3_in copies fighter 2 over them).
   Its name strip is a copy of fighter 2's (below, in vs_fourth). */
#define LIST1          0x09512770u
#define LIST1_SIZE     32
#define LIST1_FREE     0x095176F3u            /* s8: the pool's free count */
#define VS_KIND        0x0E
#define VS_PORTRAIT    0
#define VS_STRIP       2                      /* the blue strip under the portraits */
#define VS_NAME        3                      /* the name on it */
#define O_X            16                     /* an object's column (s16.16: +18 the column) */
#define O_Y            20                     /* an object's height (s16.16: +22 the row), */
#define O_VY           100                    /*   its speed, */
#define O_AY           108                    /*   its speed's change, */
#define O_TARGET       114                    /*   the row it stops at (s16) */
#define PICTURE_ANIMS  0x08A27A4Cu            /* u32 by choice, from +4: 8 bytes by character */
#define VS_FOURTH_LINE 16
#define VS_PAIR_APART  48
#define VS_MIDDLE      192                    /* the screen's middle column */
void f_0882196C(Cpu *c);                      /* (object, animation) */
void f_0889697C(Cpu *c);                      /* (character, choice, colour, line): a portrait's palette */
static uint32_t vs_piece(int type, uint32_t f) {
    for (uint32_t i = 0; i < LIST1_SIZE; i++) {
        uint32_t o = LIST1 + 0xC0u * i;
        if (RB(o) && RB(o + 2) == VS_KIND && RB(o + 3) == (uint32_t)type && RW(o + 92) == f) return o;
    }
    return 0;
}
static uint32_t vs_free_piece(void) {
    for (int i = LIST1_SIZE - 1; i >= 0; i--) { uint32_t o = LIST1 + 0xC0u * (uint32_t)i; if (!RB(o)) return o; }
    return 0;
}
static int vs_made;
static void call_keeping(Cpu *c, void (*fn)(Cpu *), uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
    uint32_t keep[32];
    memcpy(keep, c->r, sizeof keep);
    c->r[4] = a0; c->r[5] = a1; c->r[6] = a2; c->r[7] = a3;
    fn(c);
    memcpy(c->r, keep, sizeof keep);
}
/* the layer-0 queue (object/frame.c): an object queued there moved to its end, drawn last, in front */
#define LAYER_COUNT    0x092E2488u
#define LAYER_SPRITES  0x092E2490u
#define LAYER_COUNT_H  0x092E2690u
#define LAYER_SPRITES_H 0x092E2698u
static void queue_to_end(uint32_t count, uint32_t entries, uint32_t o) {
    int n = RB(count);
    for (int i = 0; i < n - 1; i++)
        if (RW(entries + 4u * (uint32_t)i) == o) {
            for (int k = i; k < n - 1; k++) WW(entries + 4u * (uint32_t)k, RW(entries + 4u * (uint32_t)(k + 1)));
            WW(entries + 4u * (uint32_t)(n - 1), o);
            return;
        }
}
/* piece o rises as `like` does (the players' pair's piece in the same place). Not where it stops (O_TARGET):
   the VS screen brings its strips in one of two ways, up from below (O_TARGET a row) or in from the sides
   (O_TARGET a column, the players' 0 and the enemies' 384), and the players' column given to the enemies'
   strips put them on top of the players' own: the blue strips gone from the enemy side (0.297.2) */
static void vs_follow(uint32_t o, uint32_t like) {
    if (!like) return;
    WW(o + O_Y, RW(like + O_Y)); WW(o + O_VY, RW(like + O_VY)); WW(o + O_AY, RW(like + O_AY));
}
static void to_front(uint32_t o) { queue_to_end(LAYER_COUNT, LAYER_SPRITES, o); queue_to_end(LAYER_COUNT_H, LAYER_SPRITES_H, o); }
static void vs_fourth(Cpu *c) {
    uint32_t f2 = FIGHTER(2), f3 = FIGHTER(3);
    uint32_t a = vs_piece(VS_PORTRAIT, f2);
    if (!a) { vs_made = 0; return; }                                /* no VS screen up */
    if (!vs_made) {
        uint32_t b = vs_free_piece();
        vs_made = 1;
        if (!b) { rt_warn("2x: no free VS piece for the second enemy's portrait"); return; }
        int ch = pair_second;
        uint32_t pc = ch == 0x25 ? 0x15 : (uint32_t)ch;            /* as select_fighter_picture */
        WB(f3 + 337, 3); WB(f3 + F_CHARACTER, (uint32_t)ch); WB(f3 + 373, 1);
        WB(f3 + 376, own_colour >= 0 ? (uint32_t)own_colour : RB(f2 + 376)); WB(f3 + 386, own_ism != -100 ? (uint32_t)own_ism : RB(f2 + 386));
        uint32_t ism = (uint32_t)(int32_t)(int8_t)RB(f3 + 386);
        memcpy(HOST(b), HOST(a), 0xC0);
        WW(b + 92, f3);
        WB(LIST1_FREE, (uint32_t)(uint8_t)((int8_t)RB(LIST1_FREE) - 1));
        WB(b + 13, VS_FOURTH_LINE);
        call_keeping(c, f_0889697C, pc, ism, (uint32_t)(int32_t)(int8_t)RB(f3 + 376), VS_FOURTH_LINE);
        call_keeping(c, f_0882196C, b, RW(PICTURE_ANIMS + (ism << 2) + 4) + (pc << 3), 0, 0);
        rt_log("2x: VS screen: the second enemy's portrait, character %d", ch);
    }
    uint32_t b = vs_piece(VS_PORTRAIT, f3);                         /* kept beside fighter 2's as the game moves it */
    /* (48 towards the middle: to the left with the enemy pair on the right, to the right when the starter is
       on the 2P side and the pair is on the left. It was always to the left, so there it sat off behind
       fighter 2's, a sliver of it showing: Dan, 12 Dec) */
    if (b) { int in = (int16_t)RH(a + 18) < VS_MIDDLE ? VS_PAIR_APART : -VS_PAIR_APART; WH(b + 18, (uint32_t)(uint16_t)((int16_t)RH(a + 18) + in)); WH(b + 22, RH(a + 22)); }
    /* its name strip: copies of fighter 2's blue strip (type 2) and name (type 3), once the game has set them
       up. The enemy pair's strips and names go exactly where the players' pair has theirs: fighter 2's follow
       fighter 0's, fighter 3's fighter 1's. Each frame the piece takes its partner piece's height, the speed
       it rises at and the height it stops at (O_Y, O_VY, O_AY, O_TARGET), so the two rise and stop together
       and the game's own arrival (object_move_y_to_target, which sets y to the target) lands on the same row.
       (Before 0.297.2 an offset was added and taken back each frame, which drifted when the game set y
       itself: names too low, a strip off the screen on a rematch.) The name copy draws its own fighter's
       name; its palette row (+13, which the game sets on fighter 2's as it goes) follows fighter 2's. The
       copies take free pieces below the portraits in the list, so twox_draw_layer moves them to the end of
       the layer's queue, in front of them. */
    for (int t = VS_STRIP; t <= VS_NAME; t++) {
        uint32_t s2 = vs_piece(t, f2), s3 = vs_piece(t, f3);
        if (!s2 || !RB(s2 + 5)) continue;
        if (!s3 && (s3 = vs_free_piece())) {
            memcpy(HOST(s3), HOST(s2), 0xC0);
            WW(s3 + 92, f3);
            WB(LIST1_FREE, (uint32_t)(uint8_t)((int8_t)RB(LIST1_FREE) - 1));
        }
        uint32_t like0 = vs_piece(t, FIGHTER(0)), like1 = vs_piece(t, FIGHTER(1));
        vs_follow(s2, like0);
        if (!s3) continue;
        vs_follow(s3, like1);
        /* where they stop. Rising (the players' two pieces stop on different rows): on the players' rows, as
           they rise with them. Sliding in (the players' two stop at the same column): fighter 2's at its own
           column, and the copy, made a frame later, beside it all the way */
        if (like0 && like1 && RH(like0 + O_TARGET) != RH(like1 + O_TARGET)) {
            WH(s2 + O_TARGET, RH(like0 + O_TARGET)); WH(s3 + O_TARGET, RH(like1 + O_TARGET));
        } else { WH(s3 + O_TARGET, RH(s2 + O_TARGET)); WW(s3 + O_X, RW(s2 + O_X)); }
        WB(s3 + 13, RB(s2 + 13));
    }
}
/* frame.c's layer drawing (game_draw_layer), before layer 0's queue is drawn: every VS strip, then every name,
   moved to the queue's end, in front of the portraits. The queue follows the list's order, and which slots the
   portraits and strips get depends on when each is made (the loading's timing, and the fourth portrait, which
   takes the highest free slot): on Dan's PC both enemy strips at times went behind the portraits (7 Dec). */
int twox_draw_layer(Cpu *c, uint32_t layer, int after) {
    (void)c;
    if (after || layer != 0 || !fourth_on() || !vs_made) return 0;
    for (int t = VS_STRIP; t <= VS_NAME; t++)                      /* every fighter's strips, then the names */
        for (uint32_t i = 0; i < LIST1_SIZE; i++) {
            uint32_t o = LIST1 + 0xC0u * i;
            if (RB(o) && RB(o + 2) == VS_KIND && RB(o + 3) == (uint32_t)t) to_front(o);
        }

    return 0;
}

/* selectscreen.c's text pass, every frame while EXTRA_MODES is on */
void twox_vs_frame(Cpu *c) {
    twovar_pair_frame();
    if (!fourth_on()) { vs_made = 0; return; }
    vs_fourth(c);
}
