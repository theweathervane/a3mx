/* 2XVARIABLE BATTLE (EX. MODE MENU's tile under 2X DRAMATIC BATTLE, exmodemenu.c; feature EXTRA_MODES):
 * VARIABLE BATTLE with a tag pair on the enemy side too.
 *
 * The mode runs on VARIABLE BATTLE (mode 15) as it is: its select screen, its two ladders (the usual one and
 * L + R's, as the PSP draws them: the first stages rolled at random, the bosses fixed), its VS screen, its tag-ins and its ending. Each ladder opponent brings a
 * partner of its own, always the same one (PARTNERS below, Dan 10 Dec: never random). The game keeps that
 * opponent as fighter 2, the lone enemy of VARIABLE's line-up (layout 3: fighters 0 and 1, the players'
 * tag pair, against fighter 2); its partner is fighter 3, made by twox.c's fourth fighter (its own heap
 * for the character, its palette line, its voices, the VS screen's fourth portrait, the partners' health
 * bars) and here put on standby as VARIABLE puts the players' partner: fighters 2 and 3 partners (+1168
 * each other's), fighter 3 off the stage in state 1 / 9 / 2. Only one of each pair is ever on the stage.
 *
 * The players' side is VARIABLE's own: alone, one pad plays whoever is in and tags as VARIABLE does; with
 * a second pad joined on the select screen (the game's own JOIN), each pad plays its own character
 * (hooks.c, playercfg.c, as in VARIABLE BATTLE).
 *
 * The enemy's tag-in. The game's computer never calls its partner (the tag-in is only reached from a
 * person's move checks, step_choosers.c, skipped while +373 says the computer plays), so this is a rule of
 * ours (Dan, 10 Dec): the on-stage enemy calls its partner in only while standing free (next_move_a, the
 * same place a person's call is checked), with the partner standing by and not knocked out, nothing
 * holding the fight (as partner_may_come asks), and TAG_COOLDOWN frames since the round's start or the
 * last tag; then each time by the game's own random (game_random), more likely the lower its health is
 * against its partner's. The tag itself is the game's own (partner_call_in), so it looks as a player's.
 * A pair's side is down as in VARIABLE: when both of it are (or either, in the variant where that ends a
 * round for the players, GAME + 137); a knocked-out enemy is replaced by its partner by the game's own
 * standby routine (partner_or_2210).
 *
 * Every hook returns at once unless 2XVARIABLE BATTLE is on (twovar_on), so VARIABLE BATTLE itself and
 * every other mode run their PSP paths untouched. The hooks are SFA_FUNC_WRAPPED on decompiled functions
 * (fighter/step_choosers.c, fighter/state.c), the rest are called from twox.c's. */
#include "rt.h"
#include "ext_features.h"
#include <string.h>

#define GAME          0x08E75910u
#define G_MODE        0x72                  /* s8: the mode chosen */
#define G_HOLD        38                    /* s8: holds the fight */
#define G_EITHER      137                   /* s8: either of a pair down ends the round (VARIABLE's variant) */
#define MODE_VARIABLE 15
#define BATTLE        0x092E1228u
#define B_HOLD_13     13                    /* s8: these three hold the fight (partner_may_come) */
#define B_HOLD_14     14
#define B_HOLD_36     36
#define B_FAR_IGNORED 109                   /* s8: the far side's knock-outs don't count (hit_side) */
#define B_KIND        79

#define FIGHTER(n)    (0x092E3EA0u + (uint32_t)(n) * 0x498u)
#define F_IN          0
#define F_SHOWN       1                     /* u8: 0 while standing by off the stage */
#define F_ROUTINE     4
#define F_STEP        5
#define F_PART        6
#define F_PART_2      7
#define F_X           18
#define F_OPPONENT    92
#define F_HEALTH      112                   /* s16: -1 knocked out */
#define F_HELD        135
#define F_CALLED      270                   /* u8: set while standing by (partner_call_in) */
#define F_CHARACTER   338
#define F_IS_CPU      373
#define F_PARTNER     1168
#define STEP_TAG      9                     /* routine 1, step 9: going out (part 0 - 1), standing by (2), coming in (3 on) */
#define PART_STANDBY  2
#define PART_COMING   3
#define STANDBY_X     (-768)                /* where VARIABLE keeps the players' partner */

#define TAG_COOLDOWN  480                   /* frames (8 s) before the enemy may tag again */

int hooks_pad_of(uint32_t f);               /* hooks.c: the pad playing a fighter, -1 the computer */
void twox_fourth_reset(void);               /* twox.c: no fourth fighter, its state as at a mode's start */
void twox_fourth_is(int character, int ism, int colour);
int twox_fourth_joined(void);               /* twox.c: fighter 3 is in this round */

static int chosen;                          /* 2XVARIABLE BATTLE chosen on the EX. MODE MENU */
void twovar_begin(void) { twox_fourth_reset(); chosen = 1; rt_log("2xvar: 2XVARIABLE BATTLE starts (VARIABLE BATTLE with an enemy tag pair)"); }
void twovar_end(void)   { if (chosen) rt_log("2xvar: back on the MODE MENU"); chosen = 0; }
int twovar_chosen(void) { return chosen; }
int freeplus_tags(void);                    /* freeplus.c: FREE BATTLE+'s 2XVARIABLE BATTLE, one match, four boxes */
int twovar_on(void)     { return (chosen && FEATURE(EXTRA_MODES) && (int8_t)RB(GAME + G_MODE) == MODE_VARIABLE) || freeplus_tags(); }

/* ---------------------------------------------------------------- the opponents' partners */
/* The partner each ladder opponent brings, by the game's character numbers (tools/asset_layout.py):
   always the same, both ways for a pair (Dan, 10 Dec). M.Bison's row is FINAL M.BISON's too (the same
   character with its own flag). The shadow forms and EX Balrog take their own character's partner. */
enum { RYU = 0x00, KEN = 0x01, AKUMA = 0x02, CHARLIE = 0x03, CHUN_LI = 0x04, ADON = 0x05, SODOM = 0x06,
       GUY = 0x07, BIRDIE = 0x08, ROSE = 0x09, BISON = 0x0A, SAGAT = 0x0B, DAN = 0x0C, SAKURA = 0x0D,
       ROLENTO = 0x0E, DHALSIM = 0x0F, ZANGIEF = 0x10, GEN = 0x11, CHUN_LI_2 = 0x12, GEN_2 = 0x13,
       SODOM_2 = 0x14, BALROG = 0x15, CAMMY = 0x16, EVIL_RYU = 0x17, HONDA = 0x18, BLANKA = 0x19,
       MIKA = 0x1A, CODY = 0x1B, VEGA = 0x1C, KARIN = 0x1D, JULI = 0x1E, JUNI = 0x1F, GUILE = 0x20,
       FEI_LONG = 0x21, DEE_JAY = 0x22, HAWK = 0x23, SHIN_AKUMA = 0x24, EX_BALROG = 0x25, EAGLE = 0x26,
       MAKI = 0x27, YUN = 0x28, INGRID = 0x29 };
static const struct { uint8_t opponent, partner; } PARTNERS[] = {
    { RYU, KEN },           { KEN, RYU },
    { AKUMA, EVIL_RYU },    { EVIL_RYU, AKUMA },
    { CHARLIE, GUILE },     { GUILE, CHARLIE },
    { CHUN_LI, GEN },       { GEN, CHUN_LI },
    { JUNI, JULI },         { JULI, JUNI },
    { CAMMY, INGRID },      { INGRID, CAMMY },
    { GUY, MAKI },          { MAKI, GUY },
    { SODOM, ROLENTO },     { ROLENTO, SODOM },
    { CODY, EAGLE },        { EAGLE, CODY },
    { SAGAT, ADON },        { ADON, SAGAT },
    { BISON, VEGA },        { VEGA, BISON },
    { BALROG, BIRDIE },     { BIRDIE, BALROG },
    { SAKURA, KARIN },      { KARIN, SAKURA },
    { ZANGIEF, MIKA },      { MIKA, ZANGIEF },
    { HONDA, HAWK },        { HAWK, HONDA },
    { DHALSIM, ROSE },      { ROSE, DHALSIM },
    { DEE_JAY, BLANKA },    { BLANKA, DEE_JAY },
    { YUN, FEI_LONG },      { FEI_LONG, YUN },
    { DAN, SAKURA },        { SHIN_AKUMA, EVIL_RYU },
    { CHUN_LI_2, GEN },     { GEN_2, CHUN_LI },     { SODOM_2, ROLENTO },   { EX_BALROG, BIRDIE },
};
static int partner_for(int opponent) {
    for (size_t i = 0; i < sizeof PARTNERS / sizeof *PARTNERS; i++) if (PARTNERS[i].opponent == opponent) return PARTNERS[i].partner;
    return KEN;                             /* (a character the table doesn't know: never seen on the ladders) */
}
/* twox.c: 2X DRAMATIC's R.DRAMATIC rows that pair a character with itself take this partner instead */
int twovar_partner_for(int opponent) { return partner_for(opponent); }

/* The ladder's partners (Dan, 10 Dec). VARIABLE's two ladders (the usual one and L + R's, GAME + 191) are
   rows of ten opponents in 0x08A0F2FA: the first stages rolled by the game at the run's start (5 on the
   usual one, 3 on L + R's), as on the PSP, then its bosses. The run's list is in 0x09517988, the stage
   at BATTLE + 20. Each stage's partner: the boss stages' own below (STAGE_PARTNERS, 0 = the table's),
   else the opponent's from PARTNERS; then, on stages 1 - 9, one who has already been on the enemy side
   this run (an earlier opponent or partner, or this stage's opponent) gives way to the first of BACKUPS
   who has not: the same list, so the same partners, every time. Stage 10 keeps its own pair. */
#define LADDER_LIST   0x09517988u           /* u8 [10]: the run's opponents */
#define G_SECOND_SET  191                   /* s8: L + R's ladder */
#define B_STAGE       20                    /* s16: the place in the list */
#define STAGES        10
static const uint8_t STAGE_PARTNERS[2][STAGES] = {
    /* the usual one: 6 Akuma, 7 Balrog, 8 Vega, 9 Sagat, 10 M.Bison */
    { 0, 0, 0, 0, 0, EVIL_RYU, BIRDIE, JUNI, ADON, VEGA },
    /* L + R's: 4 Akuma, 5 Balrog, 6 Vega, 7 Sagat, 8 Evil Ryu, 9 M.Bison, 10 Shin Akuma */
    { 0, 0, 0, GEN, BIRDIE, JUNI, ADON, KEN, JULI, EVIL_RYU },
};
static const uint8_t BACKUPS[] = {
    JULI, JUNI, ROSE, KARIN, MAKI, GEN, KEN, RYU, GUILE, CHARLIE, CHUN_LI, CAMMY, INGRID, SAKURA, ROLENTO,
    EAGLE, CODY, GUY, SODOM, MIKA, ZANGIEF, HAWK, HONDA, BLANKA, DEE_JAY, FEI_LONG, YUN, DHALSIM, ADON,
    BIRDIE, DAN, BALROG, VEGA, SAGAT, BISON, AKUMA, EVIL_RYU,
};
static int stage_partner(int set, int stage) {
    uint8_t seen[0x30] = { 0 };
    int partner = KEN;
    for (int i = 0; i <= stage && i < STAGES; i++) {
        int opponent = RB(LADDER_LIST + (uint32_t)i) & 0x3F;
        seen[opponent] = 1;
        partner = STAGE_PARTNERS[set][i] ? STAGE_PARTNERS[set][i] : partner_for(opponent);
        if (i < STAGES - 1 && seen[partner])
            for (size_t b = 0; b < sizeof BACKUPS; b++) if (!seen[BACKUPS[b]]) { partner = BACKUPS[b]; break; }
        seen[partner & 0x3F] = 1;
    }
    return partner;
}

/* the stage's opponent (fighter 2) as the game has set it, its partner for twox.c's fourth fighter (its
   heap, the VS screen's portrait): each frame of the select / VS screens, told again only on a change */
static int told = -1;
void twovar_pair_frame(void) {
    if (!twovar_on() || freeplus_tags()) { told = -1; return; }   /* (FREE BATTLE+: the fourth box's choice) */
    int opponent = (int8_t)RB(FIGHTER(2) + F_CHARACTER);
    int stage = (int16_t)RH(BATTLE + B_STAGE), set = (int8_t)RB(GAME + G_SECOND_SET) ? 1 : 0;
    if (opponent < 0 || stage < 0 || stage >= STAGES) return;   /* (-1 while the game looks for the next) */
    int on_list = stage >= 0 && stage < STAGES && RB(LADDER_LIST + (uint32_t)stage) == (uint32_t)opponent;
    int key = opponent | (on_list ? stage + 1 : 0) << 8 | set << 12;
    if (key == told) return;
    told = key;
    int partner = on_list ? stage_partner(set, stage) : partner_for(opponent);
    twox_fourth_is(partner, -100, -1);      /* (its ISM and colour as fighter 2's) */
    rt_log("2xvar: stage %d (set %d), opponent %d brings partner %d", on_list ? stage + 1 : 0, set + 1, opponent, partner);
}

/* ---------------------------------------------------------------- the enemy pair on the stage */
static int down(int n) { return (int16_t)RH(FIGHTER(n) + F_HEALTH) < 0; }
static int in_tag_step(int n) { return RB(FIGHTER(n) + F_ROUTINE) == 1 && RB(FIGHTER(n) + F_STEP) == STEP_TAG; }
static int standing_by(int n) { return in_tag_step(n) && RB(FIGHTER(n) + F_PART) == PART_STANDBY; }
static int computers(int n) { return hooks_pad_of(FIGHTER(n)) < 0; }

/* who of a pair is on the stage: not tagged out; of two in the tag step the one coming in; never one
   knocked out while the other stands. Kept as it was while the two rank the same. */
static int rank(int n) { return down(n) ? 0 : !in_tag_step(n) ? 3 : RB(FIGHTER(n) + F_PART) >= PART_COMING ? 2 : 1; }
static int lead[2] = { 0, 2 };              /* the players' and the enemies' one on the stage */
static int on_stage_of(int side) {
    int a = side * 2, ra = rank(a), rb = rank(a + 1);
    if (ra != rb) lead[side] = rb > ra ? a + 1 : a;
    return lead[side];
}
static int on_stage(void) { return on_stage_of(1); }

static int to_standby;                      /* fighter 3 goes on standby once the game's round start has set it up */
static int since_tag[2];                    /* frames since the round's start or the side's last tag (the players' pair's: FREE BATTLE+) */

/* twox.c, fighter 3 in at the fight's first frame (a copy of fighter 2, its own character's round start
   to come), placed beside fighter 2: it and fighter 2 made partners, the players facing fighter 2. It
   leaves the stage when the players' partner does (twovar_frame), so a match starts with both of each
   pair on screen (Dan, 10 Dec) */
void twovar_fourth_in(void) {
    uint32_t f2 = FIGHTER(2), f3 = FIGHTER(3);
    WW(f2 + F_PARTNER, f3); WW(f3 + F_PARTNER, f2);
    WB(f3 + F_IS_CPU, 1);
    to_standby = 1; since_tag[0] = since_tag[1] = 0; lead[1] = 2;
    lead[0] = RB(FIGHTER(0) + F_ROUTINE) == 1 && RB(FIGHTER(0) + F_STEP) == STEP_TAG ? 1 : 0;
}

/* fighter_start_place (twox.c, after) for fighter 3: each round's start (VARIABLE's rounds run on without a
   new line-up, the game's round start setting up every fighter in, fighter 3 too): the pair again, fighter
   3 beside fighter 2 until the players' partner leaves or is found standing by (twovar_frame) */
void twovar_round_start(void) {
    if (!twovar_on()) return;
    WW(FIGHTER(2) + F_PARTNER, FIGHTER(3)); WW(FIGHTER(3) + F_PARTNER, FIGHTER(2));
    to_standby = 1; since_tag[0] = since_tag[1] = 0; lead[1] = 2;
}

/* fighter 3 standing by as VARIABLE's players' partner does: off the stage, state 1 / 9 / 2 */
static void standby(uint32_t f) {
    WB(f + F_ROUTINE, 1); WB(f + F_STEP, STEP_TAG); WB(f + F_PART, PART_STANDBY); WB(f + F_PART_2, 0);
    WH(f + F_X, (uint32_t)(uint16_t)STANDBY_X);
    WB(f + F_SHOWN, 0); WB(f + F_CALLED, 1); WB(f + F_IS_CPU, 1);
}

/* hud/health_bars.c: the enemy whose bar is the side's main one */
uint32_t twovar_enemy_lead(void) { return twox_fourth_joined() && RB(FIGHTER(3) + F_IN) ? FIGHTER(on_stage()) : FIGHTER(2); }

/* fighters_frame, before and after (twox.c): fighter 3 to standby once its round start has run; the
   tag's cooldown; and both enemies the computer's (the game's tag-in gives the one coming in to the
   person, +373 cleared, as it must for the players' pair) */
void twovar_frame(int after) {
    if (!twovar_on() || !twox_fourth_joined() || !RB(FIGHTER(3) + F_IN)) return;
    for (int n = freeplus_tags() ? 0 : 2; n < 4; n++) if (computers(n)) WB(FIGHTER(n) + F_IS_CPU, 1);
    if (after) return;
    if (to_standby && RB(FIGHTER(3) + F_ROUTINE) != 0) {
        /* the players' partner leaving the stage at the fight's start (VARIABLE: state 1 / 9, part 0 - 1,
           jumping off) takes fighter 3 off the same way; found already standing by, fighter 3 goes there */
        for (int n = 0; n < 2; n++) {
            uint32_t p = FIGHTER(n), f3 = FIGHTER(3);
            if (RB(p + F_ROUTINE) != 1 || RB(p + F_STEP) != STEP_TAG) continue;
            if (RB(p + F_PART) < PART_STANDBY) {
                WB(f3 + F_ROUTINE, 1); WB(f3 + F_STEP, STEP_TAG); WB(f3 + F_PART, 0); WB(f3 + F_PART_2, 0);
                WB(f3 + F_CALLED, 1); WB(f3 + F_IS_CPU, 1);
                rt_log("2xvar: fighter 4 (character %d) leaves the stage with the players' partner", (int8_t)RB(f3 + F_CHARACTER));
            } else {
                standby(f3);
                rt_log("2xvar: fighter 4 (character %d) standing by", (int8_t)RB(f3 + F_CHARACTER));
            }
            to_standby = 0;
            break;
        }
    }
    for (int k = 0; k < 2; k++) if (since_tag[k] < TAG_COOLDOWN) since_tag[k]++;
}

/* targets_by_layout's place (twox.c): VARIABLE's line-up has the game pick fighter 2's opponent of the
   players' two (fighter_pick_target: the nearer with health), which works while the one standing by is far
   off the stage. With a pair on each side every fighter faces the other side's one on the stage, coming in
   from standby included (picking the nearer, one just called in from off the stage took the players' one
   standing by, and the players' bar showed that one for a moment). Not while held or holding in a throw. */
void twovar_targets(Cpu *c) {
    (void)c;
    uint32_t e = FIGHTER(on_stage()), p = FIGHTER(on_stage_of(0));
    for (int n = 0; n < 4; n++) {
        uint32_t f = FIGHTER(n), want = n < 2 ? e : p;
        if (down(n) || RB(f + F_HELD) || RW(f + F_OPPONENT) == want) continue;
        WW(f + F_OPPONENT, want);
    }
}

/* hit_sides (twox.c, after): the far side is down when both of the enemy pair are (either, in the
   variant where that holds for the players: GAME + 137), as VARIABLE has it for the players' pair */
uint32_t twovar_sides(uint32_t sides) {
    int far_counts = !((int8_t)RB(BATTLE + B_KIND) != 0 && (int8_t)RB(BATTLE + B_FAR_IGNORED) != 0);
    int either = (int8_t)RB(GAME + G_EITHER) != 0;
    int far = far_counts && (either ? (down(2) || down(3)) : (down(2) && down(3)));
    return (sides & ~1u) | (far ? 1u : 0u);
}

/* fighters_both_in_step_6 (twox.c, after): a player's side has won only when the enemy pair is knocked out
   (state 1 / 6) as hit_sides counts them; the enemy's question (both players) is the game's own */
#define F_SIDE_BITS   337
static int knocked_out(int n) { return RB(FIGHTER(n) + F_ROUTINE) == 1 && RB(FIGHTER(n) + F_STEP) == 6; }
uint32_t twovar_both_down(uint32_t f, uint32_t won) {
    if (!won || (RB(f + F_SIDE_BITS) & 2)) return won;
    int either = (int8_t)RB(GAME + G_EITHER) != 0;
    return either ? (knocked_out(2) || knocked_out(3)) : (knocked_out(2) && knocked_out(3));
}

/* ---------------------------------------------------------------- the enemy's tag-in */
void f_08821368(Cpu *c);                    /* game_random, task/fight.c */
void f_08862164(Cpu *c);                    /* partner_call_in (fighter), fighter/partners.c */
void f_088679BC(Cpu *c);                    /* new_press_36_or_37 (fighter), fighter/commands.c: its new press is the tag's button */
#define F_BUTTON_STATE 760                  /* u16: bits 4 - 9 the buttons held */

/* how likely a call is, one in this many each time the enemy stands free: more likely the lower its health
   against its partner's */
static uint32_t one_in(int own, int partner) {
    if (own * 2 < partner) return 12;
    if (own < partner) return 32;
    return 128;
}

/* FREE BATTLE+ with TAG COM (Dan, 11 and 12 Dec): a person whose fighter stands by while the computer's
   partner fights calls itself back in with the tag's buttons, as it would call the partner from the stage
   (partner_may_come's test of the buttons, on the one standing by). The press lands at once when the
   computer's fighter is on its feet and free (routine 1, step 0: standing, walking, crouching; not in a move,
   a jump, a hit or a hold), else it is ignored: nothing is remembered, and the computer never tags by itself.
   twox.c, after the fighters' frame. */
void twovar_person_calls(Cpu *c) {
    if (!freeplus_tags() || !twox_fourth_joined() || !RB(FIGHTER(3) + F_IN)) return;
    if ((int8_t)RB(BATTLE + B_HOLD_36) || (int8_t)RB(BATTLE + B_HOLD_13) || (int8_t)RB(BATTLE + B_HOLD_14) || (int8_t)RB(GAME + G_HOLD)) return;
    for (int n = 0; n < 4; n++) {
        uint32_t f = FIGHTER(n), m = FIGHTER(n ^ 1), keep[32];
        if (computers(n) || !computers(n ^ 1) || !standing_by(n) || down(n)) continue;
        uint32_t buttons = RH(f + F_BUTTON_STATE) & 0x3F0;
        int asked = buttons == 0x110 || buttons == 0xA0;
        if (!asked) { memcpy(keep, c->r, sizeof keep); c->r[4] = f; f_088679BC(c); asked = c->r[2] != 0; memcpy(c->r, keep, sizeof keep); }
        if (!asked) continue;
        if (RB(m + F_ROUTINE) != 1 || RB(m + F_STEP) != 0 || RB(m + F_HELD) || down(n ^ 1) || RW(m + F_PARTNER) != f || to_standby) continue;
        memcpy(keep, c->r, sizeof keep);
        c->r[4] = m;
        f_08862164(c);
        memcpy(c->r, keep, sizeof keep);
        since_tag[n / 2] = 0;
        rt_log("2xvar: fighter %d's person calls it in for the computer's fighter %d", n + 1, (n ^ 1) + 1);
    }
}

/* next_move_a (0x08859E80, fighter/step_choosers.c: a fighter standing), around it: the game's standing step
   gives a person the call of its partner (partner_called) and the computer only its tick. When the
   computer's enemy has stood through it (its state the same after as before: no round's end, no hold, no
   turn), it may call its partner in (the rule above), as a person standing there may. */
static uint32_t state_before;
#define F_TOWARDS     697                   /* s8: the side its opponent is on (fighter_faces_away) */
#define F_FACING      11
int twovar_standing(Cpu *c, uint32_t f, int after) {
    if (!twovar_on() || !twox_fourth_joined() || !RB(FIGHTER(3) + F_IN)) return 0;
    /* (FREE BATTLE+: the players' pair too, when the computer plays it: nobody joined its side) */
    int n = f == FIGHTER(2) ? 2 : f == FIGHTER(3) ? 3 : freeplus_tags() && f == FIGHTER(0) ? 0 : freeplus_tags() && f == FIGHTER(1) ? 1 : -1;
    if (n < 0) return 0;
    uint32_t state = RW(f + F_ROUTINE);
    if (!after) { state_before = state; return 0; }
    int mate = n ^ 1;
    if ((state & 0xFFFFFF) != (state_before & 0xFFFFFF) || RB(f + F_ROUTINE) != 1 || RB(f + F_STEP) != 0) return 0;
    if (!RB(f + F_IS_CPU) || !computers(n) || since_tag[n / 2] < TAG_COOLDOWN || to_standby || RB(f + F_HELD)) return 0;
    if ((int8_t)RB(f + F_TOWARDS) != (int8_t)RB(f + F_FACING)) return 0;
    if (RW(f + F_PARTNER) != FIGHTER(mate) || down(mate) || !standing_by(mate)) return 0;
    if ((int8_t)RB(BATTLE + B_HOLD_36) || (int8_t)RB(BATTLE + B_HOLD_13) || (int8_t)RB(BATTLE + B_HOLD_14) || (int8_t)RB(GAME + G_HOLD)) return 0;
    uint32_t keep[32];
    memcpy(keep, c->r, sizeof keep);
    int own = (int16_t)RH(f + F_HEALTH), theirs = (int16_t)RH(FIGHTER(mate) + F_HEALTH);
    if (freeplus_tags() && !computers(mate)) {
        /* FREE BATTLE+ with TAG COM: the partner standing by is a person's, who alone decides when to come
           back in (twovar_person_calls); never by the computer's own rule (Dan, 12 Dec) */
        memcpy(c->r, keep, sizeof keep);
        return 0;
    }
    f_08821368(c);
    uint32_t roll = c->r[2];
    if (roll % one_in(own, theirs) != 0) { memcpy(c->r, keep, sizeof keep); return 0; }
    c->r[4] = f;
    f_08862164(c);
    memcpy(c->r, keep, sizeof keep);
    since_tag[n / 2] = 0;
    rt_log("2xvar: fighter %d (health %d) tags in fighter %d (health %d)", n + 1, own, mate + 1, theirs);
    return 0;
}

/* knockback_fall_start (0x088613C8) and partner_or_2210 (0x08861300), fighter/state.c, after: a fighter
   coming in (a tag-in, or the partner taking over from one knocked out) is given to the person (+373
   cleared); the enemy pair stays the computer's */
static void keep_computer(void) {
    if (!twovar_on() || !twox_fourth_joined()) return;
    for (int n = freeplus_tags() ? 0 : 2; n < 4; n++) if (RB(FIGHTER(n) + F_IN) && computers(n)) WB(FIGHTER(n) + F_IS_CPU, 1);
}
int twovar_coming_in(Cpu *c, uint32_t f, int after) { (void)c; (void)f; if (after) keep_computer(); return 0; }
int twovar_takes_over(Cpu *c, uint32_t f, int after) { (void)c; (void)f; if (after) keep_computer(); return 0; }
