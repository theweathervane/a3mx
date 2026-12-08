/* Hyper Street Fighter Alpha's S-ISM rules in the fight (EX. ANTHOLOGY > S-ISM SELECT).
 *
 * Each rule goes around the game's own decompiled code (SFA_FUNC_WRAPPED), never around translated code,
 * and only for a fighter its player gave an S-ISM (anthology_fighter_choice): the computer's fighters,
 * and everybody with ANTHOLOGY off, play the game as it is.
 *
 * What Hyper does (zero9 0x295F40, the round's set-up): the fighter's rule set (the arcade's +0x123, the
 * PSP's +371) starts as its ISM, then 2 for the bosses' "Shadaloo" mode, and for an S-ISM 2 (red, A),
 * 3 (blue, B) or 4 (green, C). The PSP keeps the arcade's +371 with the bosses' 2 (round_behaviour,
 * 0x08831558): one bar holding A-ISM's three levels, the meter filling half as fast again, M. Bison as
 * Final Bison. Pink (D) is no rule set of its own: Hyper gives it CLASSICAL (+0x15E 0x81) plus its bit
 * 0x80, Champion Edition's fighters: no supers and no bar.
 *
 * - S-ISM A: +371 = 2 each round, the game's own boss mode (and +430, Final Bison, as the game sets it).
 * - S-ISM D: CLASSICAL each round (+431, as the select sets it for CLASSIC; its ISM is X already); no
 *   meter (0x0886CA2C, the gain, skipped) and no super (0x0886C6EC, the gauge test, says no).
 * - S-ISM B (blue, X-ISM's moves, so no air block already): super cancels. A special on the ground
 *   (routine 1, part 8) may be cancelled into a super: 0x0886C164, "may it start a move?", says yes for
 *   a super's try (`take` 1). The character's move tries run in part 8 as
 *   in part 7 (0x08A19118: both 0x0885C1EC), so the super's own command and gauge tests still decide.
 *   Parry, as in Street Fighter III: forward tapped (down for a low hit) at most PARRY_WINDOW frames
 *   before a hit, free on the ground (standing, crouching or walking), and the hit doesn't land (0x08870A24, the hit
 *   landing, skipped): no damage, no stun, both held PARRY_HOLD frames, then the defender is free;
 *   a sound (parry_show).
 * - S-ISM C (green, A-ISM's moves): chains, as in Darkstalkers. A normal on the ground that has made
 *   contact (+123: hit or blocked) gives way to a stronger normal pressed (LP < LK < MP < MK < HP < HK):
 *   after the attack's frame (0x0885B7D4) the game's own attack start runs (0x088639CC) as from
 *   standing. Push block, as in Darkstalkers: two punch or kick presses within PUSH_TAPS frames (or two
 *   at once) while blocking push the opponent back (PUSH_FRAMES frames of PUSH_STEP pixels, after the
 *   input each frame). In the air the same chains (a jump attack runs in the fall's step, 0x0885AF00,
 *   wrapped), through the character's jump attack (0x08861F68). The Alpha counter is A-ISM's input only,
 *   and only with the bar full (0x0886A264).
 * - S-ISM B has one bar (the maintainer's description of Hyper, 2026-12-01): a super only with it full
 *   (0x0886C6EC), and a super empties it (meter_gain). B's super cancel also from a normal (part 5).
 * - S-ISM A and C play as A-ISM's gauge (the maintainer, 2026-12-08): every super, the three levels of 48
 *   the game's own A-ISM code gives (their ISM is A; A's boss mode, +371 2, changes none of that), and the
 *   Alpha counter at A-ISM's price. Only their gauge differs: Hyper's one continuous bar, the levels not
 *   marked on it (anthology_select.c's gauge_draw), so the stock is read by eye.
 */
#include "rt.h"
#include "ext_features.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct { int version, sism, guard; } AnthologyChoice;   /* anthology_select.c */
AnthologyChoice anthology_fighter_choice(uint32_t me);
int anthology_select_available(void);

enum { SISM_NONE, SISM_C, SISM_B, SISM_D, SISM_A };            /* anthology_select.c's order: green, blue, pink, red */

#define F_CHARACTER 338
#define F_RULES     371     /* the round's rule set: the ISM, 2 the bosses' mode (the arcade's +0x123) */
#define F_ISM       386
#define F_FINAL     430     /* Final Bison: character 10 with rule set 2 */
#define F_CLASSICAL 431
#define F_HOLD      127     /* hit stop: frames held */
#define F_PRESSED   760     /* u16: came on this frame (after facing: 2 toward the opponent, 4 down) */

#define FIGHTER0    0x092E3EA0u
#define FIGHTER_SIZE 0x498u
#define PARRY_WINDOW 10     /* frames (Street Fighter III's; Hyper's own still to be read) */
#define PARRY_HOLD   16

enum { V_ALPHA3, V_ALPHA, V_ALPHA2, V_ALPHA2G, V_ALPHA2GC, V_ALPHA2C };   /* anthology_select.c's versions */
static AnthologyChoice choice_of(uint32_t f) {
    AnthologyChoice none = { V_ALPHA3, 0, 0 };
    return anthology_select_available() ? anthology_fighter_choice(f) : none;
}
/* chains: S-ISM C on the ground and in the air; an ALPHA version on the ground (Alpha's chain combos) */
static int chains(uint32_t f, int air) {
    AnthologyChoice ch = choice_of(f);
    return ch.sism == SISM_C || (!air && ch.version == V_ALPHA);
}
static int sism_of(uint32_t f) {
    if (!anthology_select_available()) return SISM_NONE;
    return anthology_fighter_choice(f).sism;
}
/* no meter and no supers: S-ISM D, and the Classical versions (ALPHA2C, ALPHA2GC: Hyper's Classical
   characters have no super gauge, the maintainer, 2026-12-01) */
static int no_meter(uint32_t f) {
    if (!anthology_select_available()) return 0;
    AnthologyChoice ch = anthology_fighter_choice(f);
    return ch.sism == SISM_D || ch.version == V_ALPHA2C || ch.version == V_ALPHA2GC;
}

/* 0x08831558 (BATTLE's game, battle, fighter): the round's rule set. The fighter is the third argument;
   kept from the call for after it. */
int anthology_round_behaviour(Cpu *c, uint32_t g, int after) {
    static uint32_t fighter;
    (void)g;
    if (!after) { fighter = c->r[6]; return 0; }
    int s = sism_of(fighter);
    if (s == SISM_A || s == SISM_D)
        rt_log("anthology: fighter %#x S-ISM %c: %s", fighter, s == SISM_A ? 'A' : 'D', s == SISM_A ? "rule set 2 (the bosses' mode)" : "CLASSICAL, no meter, no supers");
    switch (s) {
    case SISM_A:
        WB(fighter + F_RULES, 2);
        WB(fighter + F_FINAL, (int8_t)RB(fighter + F_CHARACTER) == 10 ? 1 : 0);
        break;
    case SISM_D:
        WB(fighter + F_CLASSICAL, 1);
        break;
    default: break;
    }
    return 0;
}
/* The wrapper of 0x08831558 (fight.c), on with any feature: World Tour's Final Bison (wt_boss.c, with
   Cheats and Unlocks), then the S-ISMs' rules (with the Anthology). */
void wt_boss_round(uint32_t fighter);       /* wt_boss.c */
void wt_boss_round_start(uint32_t fighter); /* wt_boss.c: a World Tour S-ISM character's ISM for the round */
int round_rules_behaviour(Cpu *c, uint32_t g, int after) {
    static uint32_t fighter;                /* (the third argument, kept from the call for after it) */
    if (!after) { fighter = c->r[6]; wt_boss_round_start(fighter); }
    else if (FEATURE(CHEATS_UNLOCKS)) wt_boss_round(fighter);
    return FEATURE(ANTHOLOGY) ? anthology_round_behaviour(c, g, after) : 0;
}

/* 0x0886CA2C (fighter, amount): S-ISM D's and the Classical versions' meter doesn't move. An older version on AUTO guard has one
   level only, as in Hyper (its save states: the gauge stops at 48, with MAX): afterwards its meter is
   kept to 48. */
#define AUTO_GAUGE_TOP 48
static int one_bar(uint32_t f) { return sism_of(f) == SISM_B; }   /* (S-ISM A and C: A-ISM's levels) */
int anthology_meter_gain(Cpu *c, uint32_t f, int after) {
    static int32_t amount;
    if (!after) { amount = (int32_t)c->r[5]; if (no_meter(f)) WH(f + 366, 0); return no_meter(f); }
    /* S-ISM B: one bar; whatever spends from it (a super) empties it (the
       maintainer, 2026-12-01) */
    if (amount < 0 && one_bar(f)) WH(f + 366, 0);
    AnthologyChoice ch = choice_of(f);
    if (ch.guard && ch.version != V_ALPHA3 && (int16_t)RH(f + 366) > AUTO_GAUGE_TOP) WH(f + 366, AUTO_GAUGE_TOP);
    return 0;
}

/* 0x0886C6EC (fighter): enough gauge for a super? Not for S-ISM D or a Classical version; S-ISM B only when full;
   S-ISM A and C as A-ISM (the game's own test: 48 a level). */
int anthology_super_gauge(Cpu *c, uint32_t f, int after) {
    if (after) return 0;
    /* S-ISM B: one bar: a super only once it is full (the maintainer, 2026-12-01: A-ISM's levels let one
       go at 48) */
    if (!no_meter(f) && !(one_bar(f) && (int16_t)RH(f + 366) < 144)) return 0;
    c->r[2] = 0;
    return 1;
}

/* 0x0886C164 (fighter, take): may the fighter start a move now? S-ISM B: a super from a special or a normal
   (the maintainer, 2026-12-01; only with the bar full: 0x0886C6EC), on
   the ground (the caller, 0x0886C6EC's reset_when_free, refuses in the air first). Any time in the
   special for now: +123 (the fighter's own hit landed) isn't set by a fireball's hit, and Hyper's own
   window is still to be read from its code. */
int anthology_may_start(Cpu *c, uint32_t f, int after) {
    static uint32_t take;
    if (!after) { take = c->r[5]; return 0; }
    if (c->r[2] != 0 || take == 0 || sism_of(f) != SISM_B) return 0;
    if (RB(f + 4) == 1 && RB(f + 5) == 0 && (RB(f + 6) == 8 || RB(f + 6) == 5) && RB(f + 702) == 0)   /* a special (8) or a normal (5) */
    {
        static uint32_t told_f, told_move;
        c->r[2] = 1;
        if (told_f != f || told_move != RH(f + 84)) { told_f = f; told_move = RH(f + 84); } else return 0;
        rt_log("anthology: fighter %#x S-ISM B: a super may cancel its special (move %u)", f, (unsigned)RH(f + 84));
    }
    return 0;
}

/* ---------------------------------------------------------------- S-ISM B's parry */

static int slot_of_fighter(uint32_t f) {
    if (f < FIGHTER0 || f >= FIGHTER0 + 4 * FIGHTER_SIZE || (f - FIGHTER0) % FIGHTER_SIZE) return -1;
    return (int)((f - FIGHTER0) / FIGHTER_SIZE);
}
static uint32_t frames[4], forward_at[4], down_at[4];   /* the frame of each fighter's last input, and its last taps */
static int8_t push_left[4], push_dir[4];                   /* S-ISM C's push block: on the fighter pushed */
#define PUSH_FRAMES 14
#define PUSH_STEP   4
#define PUSH_TAPS   10      /* frames between two presses that make a push block */
static uint32_t tap_at[4];  /* S-ISM C: the frame of its last punch or kick while blocking */
#define F_X         18      /* s16: the fighter's x */
#define F_HIT_KIND  117     /* -1: the hit taken was blocked */
#define F_OPPONENT  92

/* 0x08859650 (fighter): the frame's input edges; afterwards the taps are noted. */
int anthology_input_edges(Cpu *c, uint32_t f, int after) {
    (void)c;
    int k = slot_of_fighter(f);
    if (!after || k < 0) return 0;
    uint32_t now = (uint32_t)rt_vblank_count();
    int new_frame = now != frames[k];                               /* (the edges can run twice in a frame) */
    frames[k] = now;
    uint32_t pressed = RH(f + F_PRESSED);
    if (pressed & 2) forward_at[k] = frames[k];
    if (pressed & 4) down_at[k] = frames[k];
    if (push_left[k] > 0 && new_frame) {                                         /* being pushed off a push block */
        push_left[k]--;
        WH(f + F_X, (uint32_t)(int16_t)((int16_t)RH(f + F_X) + push_dir[k] * PUSH_STEP));
    }
    if (sism_of(f) == SISM_C && RB(f + 4) == 1 && RB(f + 5) == 1 && RB(f + F_HIT_KIND) == 0xFF
        && (pressed & 0x3F0) && new_frame) {
        /* a punch or kick pressed while blocking, the second within PUSH_TAPS frames of the one before
           (or two at once): the push (Darkstalkers' push block, by rapid presses; the maintainer, 2026-12-01) */
        uint32_t p = pressed & 0x3F0, last = tap_at[k];
        tap_at[k] = frames[k];
        if ((p & (p - 1)) != 0 || (last && frames[k] - last <= PUSH_TAPS)) {
            uint32_t o = RW(f + F_OPPONENT);
            int j = slot_of_fighter(o);
            if (j >= 0 && push_left[j] == 0) {
                push_dir[j] = (int16_t)RH(o + F_X) >= (int16_t)RH(f + F_X) ? 1 : -1;
                push_left[j] = PUSH_FRAMES;
                rt_log("anthology: fighter %#x S-ISM C push block", f);
            }
        }
    }
    return 0;
}

/* ---------------------------------------------------------------- the ALPHA versions' rules
   Each older version plays its Alpha 3 character with its game's rules on top (the characters' own
   move lists and numbers come later). The game has what they need as World Tour's abilities, the
   fighter's flags at +792, set for the round by 0x08865540:
   - AUTO guard (GUARD SELECT's AUTO): flag 0x20, a hit is blocked without holding back (0x088758E8).
     ALPHA's lasts AUTO_BLOCKS blocks a round, as Hyper's "AUTO 10"; ALPHA2's and ALPHA2G's never ends.
   - ALPHA2, ALPHA2G: custom combos, flag 0x80 (0x0886A1E4: a punch and the kick of its strength with
     half a gauge, as V-ISM's).
   - ALPHA: chain combos on the ground (chains(), with S-ISM C's).
   - ALPHA2GC: CLASSICAL (+431), as the Classical versions were.
   - Every older version: no guard gauge (the older games had no guard crush): as EX. FIGHTERS > GUARD
     OFF does it (cheats_unlocks.c): its guard damage (+0x22D) kept at 0 after each hit (so never a crush),
     and the HUD's plain bar in place of the gauge's marks (anthology_guard_off, object/hud.c; the
     maintainer, 2026-11-30). */
#define F_ABILITIES 792
#define F_GUARD_DAMAGE 0x22D
#define AB_AUTO_GUARD   0x20u
#define AB_CUSTOM_COMBO 0x80u
#define AUTO_BLOCKS 10
static uint8_t auto_blocks[4];

/* ---------------------------------------------------------------- the super finish's colours
   The backdrop of a super (or custom combo) finish cycles through 28 colour rows, a row every 2 frames
   (0x0887EDD8 its start, 0x0887EF10 a step): the game's own come from the stage colours (by the finishing
   hit: A-ISM's green from row 0x54, X-ISM's red from 0x38, V-ISM's purple from 0xA8). By the finisher
   (the maintainer, 2026-12-01):
   - ALPHA, ALPHA2, ALPHA2G with ALPHA PRESENTATION on: a super in Hyper's yellow, white and orange; an
     ALPHA2 / ALPHA2G custom combo in Hyper's blue. Off: a super in A-ISM's green, a custom combo in
     V-ISM's purple.
   - S-ISM PRESENTATION on: S-ISM A in X-ISM's red, B in Hyper's blue, C in A-ISM's green (D has no supers;
     its cherry blossom cycle is made for later). Off: A-ISM's green.
   - I-ISM (an entry) with ISM PRESENTATION on: a gold and yellow to white sandstorm. Off: A-ISM's green.
   Our own cycles are super_finish.bin's (tools/anthology_hud.py: yellow, blue, sandstorm, blossom, 28 rows
   each): after the game loads each row into palette line 0x3F it is loaded again from ours, moving the same
   way (+135). A game cycle is started at its row instead (the object's +132), and the game runs it. */
void f_0880AEA8(Cpu *c);   /* (0, colours, 0, line, lines) */
extern char rt_assets_root[1024];
extern int rt_sism_presentation, rt_alpha_presentation;   /* anthology_select.c: EX. ANTHOLOGY */
#define F_LIFE      0x70
#define FINISH_CYCLE 28
enum { OWN_YELLOW, OWN_BLUE, OWN_SAND, OWN_BLOSSOM, OWN_COUNT };
enum { ROW_GREEN = 0x54, ROW_RED = 0x38, ROW_PURPLE = 0xA8 };
#define FIN_OWN(k)  (0x1000 | (k))          /* our cycle k */
#define FIN_NONE    0                       /* the game's own, as it chose */
static uint32_t finish_rows, finish_obj; static int finish_n = -1, finish_at, finish_base;
static void finish_read(void) {
    finish_n = 0;
    if (!rt_assets_root[0]) return;
    char path[1200]; snprintf(path, sizeof path, "%s/anthology/hud/super_finish.bin", rt_assets_root);
    FILE *fp = fopen(path, "rb");
    if (!fp) return;
    uint8_t head[10]; uint16_t n = 0;
    if (fread(head, 1, 10, fp) == 10 && !memcmp(head, "A3MXSFC1", 8)) n = (uint16_t)(head[8] | head[9] << 8);
    if (n && n <= 256 && (finish_rows = rt_alloc_ext(32u * n, 64, "anthology super finish"))
        && fread(HOST(finish_rows), 32, n, fp) == n) finish_n = n;
    fclose(fp);
    if (finish_n) rt_log("anthology: the super finish colours read (%d rows)", finish_n);
}
static void line_3f(Cpu *c, uint32_t colours) {
    uint32_t keep[8], ra = c->r[31]; memcpy(keep, &c->r[4], sizeof keep);
    c->r[4] = 0; c->r[5] = colours; c->r[6] = 0; c->r[7] = 0x3F; c->r[8] = 1;
    f_0880AEA8(c);
    memcpy(&c->r[4], keep, sizeof keep); c->r[31] = ra;
}
static void finish_load(Cpu *c) { line_3f(c, finish_rows + 32u * (uint32_t)(finish_base + finish_at)); }
/* an entry's fighter (I-ISM), as the wipe tells it (i_ism_display.c): its player has an entry in use */
#define ENTRIES     0x09358528u
#define ENTRY_SIZE  0x354u
static int plays_entry(uint32_t f) {
    if ((int8_t)RB(0x08E75910u + 0x72) == 3 || (int8_t)RB(f + 438) == 3) return 0;   /* World Tour; CLASSIC */
    int player = (int8_t)RB(f + 337);
    return player >= 0 && player < 2 && RB(ENTRIES + ENTRY_SIZE * (uint32_t)player) != 0;
}
int anthology_combo_running(int side);   /* anthology_select.c */
static const char *finish_test;          /* A3MX_FINISH_TEST: every finish in one cycle (to look at it) */
/* the finisher: the backdrop's owner (+92), or the other fighter when the owner is the one knocked out.
   Its colours: FIN_OWN(k), a game row (ROW_*), or FIN_NONE */
static int finish_choice(uint32_t obj, int *combo) {
    *combo = 0;
    uint32_t owner = RW(obj + 92);
    if (owner != FIGHTER0 && owner != FIGHTER0 + FIGHTER_SIZE) return FIN_NONE;
    if ((int16_t)RH(owner + F_LIFE) <= 0) owner = owner == FIGHTER0 ? FIGHTER0 + FIGHTER_SIZE : FIGHTER0;
    if (finish_test) {
        if (!strcmp(finish_test, "yellow")) return FIN_OWN(OWN_YELLOW);
        if (!strcmp(finish_test, "blue")) return FIN_OWN(OWN_BLUE);
        if (!strcmp(finish_test, "sand")) return FIN_OWN(OWN_SAND);
        if (!strcmp(finish_test, "blossom")) return FIN_OWN(OWN_BLOSSOM);
    }
    if (plays_entry(owner)) return FEATURE(I_ISM_DISPLAY) ? FIN_OWN(OWN_SAND) : ROW_GREEN;
    if (!anthology_select_available()) return FIN_NONE;
    AnthologyChoice ch = choice_of(owner);
    int side = owner == FIGHTER0 ? 0 : 1;
    if (ch.version == V_ALPHA || ch.version == V_ALPHA2 || ch.version == V_ALPHA2G) {
        *combo = ch.version != V_ALPHA && anthology_combo_running(side);
        if (*combo) return rt_alpha_presentation ? FIN_OWN(OWN_BLUE) : ROW_PURPLE;
        return rt_alpha_presentation ? FIN_OWN(OWN_YELLOW) : ROW_GREEN;
    }
    switch (ch.sism) {
    case SISM_A: return rt_sism_presentation ? ROW_RED : ROW_GREEN;
    case SISM_B: return rt_sism_presentation ? FIN_OWN(OWN_BLUE) : ROW_GREEN;
    case SISM_C: return ROW_GREEN;
    case SISM_D: return rt_sism_presentation ? FIN_OWN(OWN_BLOSSOM) : ROW_GREEN;
    }
    return FIN_NONE;
}
int anthology_finish_start(Cpu *c, uint32_t obj, int after) {
    static uint32_t o;
    if (!after) { o = obj; return 0; }
    if (finish_n < 0) { finish_read(); finish_test = getenv("A3MX_FINISH_TEST"); }
    if (o == finish_obj) finish_obj = 0;               /* (another object starting meanwhile leaves ours running) */
    if ((int8_t)RB(0x092E1228u + 36) == 0 || (int8_t)RB(o + 135) == 0) return 0;
    int combo, pick = finish_choice(o, &combo);
    /* a custom combo's finish starts again with each of its later hits: it keeps the combo's colours */
    static uint32_t combo_at; static uint32_t combo_owner; static int combo_pick;
    uint32_t now = (uint32_t)rt_vblank_count();
    if (!combo && combo_at && now - combo_at < 180 && RW(o + 92) == combo_owner) { pick = combo_pick; combo = 1; }
    if (combo) { combo_at = now; combo_owner = RW(o + 92); combo_pick = pick; }
    if (pick == FIN_NONE) return 0;
    if (pick & 0x1000) {
        int k = pick & 0xFF;
        if (finish_n < FINISH_CYCLE * (k + 1)) return 0;
        finish_obj = o; finish_at = 0; finish_base = FINISH_CYCLE * k;
        finish_load(c);
        return 0;
    }
    /* a game cycle: started at its row, run by the game (forwards) */
    WH(o + 132, (uint16_t)pick); WB(o + 135, 1);
    line_3f(c, RW(0x092D9E00u + 4u * 17u) + ((uint32_t)pick << 5));
    return 0;
}
/* 0x0880B74C, the palettes sent each frame: while one of our cycles runs, line 0x3F is ours, whatever the
   frame did to it (a super's freeze puts the game's own back) */
#define PALETTE_RAM 0x092DF980u
#define PALETTES_DIRTY 0x092E0980u
int anthology_finish_upload(Cpu *c, uint32_t a0, int after) {
    (void)c; (void)a0;
    if (after || !finish_obj) return 0;
    if ((int8_t)RB(0x092E1228u + 36) == 0) { finish_obj = 0; return 0; }
    memcpy(HOST(PALETTE_RAM + 0x3Fu * 32u), HOST(finish_rows + 32u * (uint32_t)(finish_base + finish_at)), 32);
    WW(PALETTES_DIRTY, 1);
    return 0;
}
int anthology_finish_cycle(Cpu *c, uint32_t obj, int after) {
    static uint32_t o;
    if (!after) { o = obj; return 0; }
    /* any object stepping line 0x3F during the finish (an earlier start of it, or the stage's own) is
       overwritten with ours; the finish's own object moves ours on */
    if (!finish_obj || RB(o + 134) != 2) return 0;
    if ((int8_t)RB(0x092E1228u + 36) == 0) { finish_obj = 0; return 0; }
    if (o == finish_obj) finish_at = (finish_at + (int8_t)RB(o + 135) + FINISH_CYCLE) % FINISH_CYCLE;
    finish_load(c);
    return 0;
}

/* 0x08865540 (fighter): the round's abilities. Afterwards the version's are added. */
int anthology_abilities(Cpu *c, uint32_t f, int after) {
    (void)c;
    int k = slot_of_fighter(f);
    if (!after || k < 0) return 0;
    AnthologyChoice ch = choice_of(f);
    if (ch.version == V_ALPHA3) return 0;
    uint32_t add = 0;
    if (ch.guard) add |= AB_AUTO_GUARD;
    if (ch.version == V_ALPHA2 || ch.version == V_ALPHA2G) add |= AB_CUSTOM_COMBO;
    if (ch.version == V_ALPHA2GC || ch.version == V_ALPHA2C) WB(f + F_CLASSICAL, 1);
    WW(f + F_ABILITIES, RW(f + F_ABILITIES) | add);
    auto_blocks[k] = 0;
    rt_log("anthology: fighter %#x version %d%s: abilities %#x", f, ch.version, ch.guard ? " AUTO" : "", RW(f + F_ABILITIES));
    return 0;
}

/* object/hud.c: an older version's side shows the guard gauge as GUARD OFF does (its plain bar) */
int anthology_guard_off(int side) {
    return side >= 0 && side <= 1 && choice_of(FIGHTER0 + FIGHTER_SIZE * (uint32_t)side).version != V_ALPHA3;
}

/* after a hit landed: an ALPHA fighter's block made without holding back counts against its AUTO guard */
static void auto_guard_count(uint32_t d) {
    int k = slot_of_fighter(d);
    if (k < 0 || !(RW(d + F_ABILITIES) & AB_AUTO_GUARD) || RB(d + F_HIT_KIND) != 0xFF) return;
    AnthologyChoice ch = choice_of(d);
    if (ch.version != V_ALPHA || !ch.guard || (RH(d + 752) & 1)) return;
    if (++auto_blocks[k] >= AUTO_BLOCKS) {
        WW(d + F_ABILITIES, RW(d + F_ABILITIES) & ~AB_AUTO_GUARD);
        rt_log("anthology: fighter %#x ALPHA's AUTO guard used up", d);
    }
}

/* What a parry sounds like, for now with the game's own cue the gauge plays when it fills (0x31; Hyper's
   own, and a flash, are still to be found: 0x08880034's sparks showed nothing in a fight). */
void f_0887C408(Cpu *c);   /* (object, side, cue): a sound from where it stands */
#define PARRY_CUE 0x31
static void parry_show(Cpu *c, uint32_t d) {
    uint32_t keep[8], s16 = c->r[16], s17 = c->r[17], ra = c->r[31], v0 = c->r[2];
    memcpy(keep, &c->r[4], sizeof keep);
    c->r[4] = d; c->r[5] = (uint32_t)(int32_t)(int8_t)RB(d + 337); c->r[6] = PARRY_CUE; f_0887C408(c);
    memcpy(&c->r[4], keep, sizeof keep); c->r[16] = s16; c->r[17] = s17; c->r[31] = ra; c->r[2] = v0;
}

/* 0x08870A24 (attacker or its fireball, defender, hit): a hit landing. An S-ISM B defender parries it. */
int anthology_hit_land(Cpu *c, uint32_t x, int after) {
    static uint32_t defender;
    if (!after) defender = c->r[5]; else { auto_guard_count(defender); if (choice_of(defender).version != V_ALPHA3 && slot_of_fighter(defender) >= 0) WB(defender + F_GUARD_DAMAGE, 0); return 0; }
    uint32_t d = c->r[5], h = c->r[6];
    int k = slot_of_fighter(d);
    if (k < 0 || sism_of(d) != SISM_B) return 0;
    if ((int8_t)RB(d + 73) != 0) return 0;                          /* on the ground only */
    if (RB(d + 4) != 1 || RB(d + 5) != 0 || RB(d + 6) > 3) return 0;   /* free: standing, crouching, walking (routine 1, parts 0 - 3) */
    int low = (RB(h + 21) & 1) != 0;
    uint32_t at = low ? down_at[k] : forward_at[k];
    if (at == 0 || frames[k] - at > PARRY_WINDOW) return 0;
    forward_at[k] = down_at[k] = 0;                                 /* one tap, one parry */
    WB(d + 0x23A + (uint32_t)(int8_t)RB(x + 122), RB(h + 14) & 0x7F);   /* the hit spent, as a landing marks it */
    WB(x + F_HOLD, PARRY_HOLD);
    WB(d + F_HOLD, PARRY_HOLD);
    parry_show(c, d);
    rt_log("anthology: fighter %#x S-ISM B parried a %s hit", d, low ? "low" : "high");
    return 1;
}

/* ---------------------------------------------------------------- S-ISM C's chains */

void f_088639CC(Cpu *c);   /* fighter_start_routine_1_5: an attack started with the button pressed */
void f_08861F68(Cpu *c);   /* jump_again: an attack in the air (the character's jump attack, +416's +68) */
#define F_KICK      193     /* the attack's button: 1 a kick */
#define F_STRENGTH  194     /* 0 light, 1 medium, 2 heavy */

/* the strongest attack button pressed, as a rank (LP 0, LK 1, MP 2, MK 3, HP 4, HK 5), or -1 */
static int pressed_rank(uint32_t pressed) {
    static const uint16_t bit[6] = { 0x10, 0x80, 0x20, 0x100, 0x40, 0x200 };
    for (int r = 5; r >= 0; r--) if (pressed & bit[r]) return r;
    return -1;
}

/* A chain from the attack under way into a stronger one pressed, once it made contact (+123). */
static void chain(Cpu *c, uint32_t f, int air) {
    static int inside;
    if (inside || (int8_t)RB(f + 123) == 0) return;                /* no contact yet */
    int now = (int8_t)RB(f + F_STRENGTH) * 2 + ((int8_t)RB(f + F_KICK) != 0);
    int next = pressed_rank(RH(f + F_PRESSED));
    if (next <= now) return;
    uint32_t keep[8], s16 = c->r[16], ra = c->r[31], v0 = c->r[2];
    memcpy(keep, &c->r[4], sizeof keep);
    inside = 1;
    c->r[4] = f;
    if (air) f_08861F68(c); else f_088639CC(c);
    inside = 0;
    memcpy(&c->r[4], keep, sizeof keep); c->r[16] = s16; c->r[31] = ra; c->r[2] = v0;
    rt_log("anthology: fighter %#x chained rank %d into %d%s", f, now, next, air ? " in the air" : "");
}

/* 0x0885B7D4 (fighter): a ground attack's frame (routine 1, part 5). Afterwards an S-ISM C fighter
   chains through the game's attack start. */
int anthology_attack_frame(Cpu *c, uint32_t f, int after) {
    if (!after || !chains(f, 0)) return 0;
    if (RB(f + 4) != 1 || RB(f + 5) != 0 || RB(f + 6) != 5 || (int8_t)RB(f + 73) != 0) return 0;
    chain(c, f, 0);
    return 0;
}

/* 0x0885AF00 (fighter): a fall's frame, where a jump attack runs (routine 1, part 3, step 3, +192 2).
   Afterwards an S-ISM C fighter chains through its jump attack. */
int anthology_fall_frame(Cpu *c, uint32_t f, int after) {
    if (!after || !chains(f, 1)) return 0;
    if (RB(f + 4) != 1 || RB(f + 5) != 0 || RB(f + 6) != 3 || RB(f + 7) != 3 || (int8_t)RB(f + 73) == 0
        || (int8_t)RB(f + 192) != 2) return 0;
    chain(c, f, 1);
    return 0;
}
/* ---------------------------------------------------------------- S-ISM C's Alpha counter */


/* 0x0886A264 (fighter): the Alpha counter's input (forward, a punch and the kick of its strength, while
   blocking). S-ISM C: A-ISM's input only, no other (the maintainer, 2026-12-01), at A-ISM's price, its gauge
   being A-ISM's three levels (2026-12-08; until 0.309.2 it needed the one bar full): the game's own test
   decides, nothing is changed here. */
int anthology_counter_input(Cpu *c, uint32_t f, int after) {
    (void)c; (void)f; (void)after;
    return 0;
}

/* ---------------------------------------------------------------- the VS screen

   0x08898F5C (banner): the VS screen's name banner hides the ISM label of a fighter that is "out" of the
   ISMs (+431 CLASSICAL for a player, or rule set 2, the bosses'): S-ISM D and A are both, from the
   round's set-up. Their own label (anthology_select.c's VS labels) is to show, so for the banner's first
   frame the two are as the select left them, and back after. */
int anthology_vs_banner(Cpu *c, uint32_t o, int after) {
    static uint32_t fighter; static uint8_t rules, classical; static int held;
    (void)c;
    if (!after) {
        held = 0;
        if (RB(o + 5) != 0) return 0;                                 /* (not the first frame) */
        uint32_t f = RW(o + 92);
        int s = sism_of(f);
        if (s != SISM_A && s != SISM_D) return 0;
        fighter = f; rules = RB(f + F_RULES); classical = RB(f + F_CLASSICAL); held = 1;
        WB(f + F_RULES, RB(f + F_ISM)); WB(f + F_CLASSICAL, 0);
        return 0;
    }
    if (held) { WB(fighter + F_RULES, rules); WB(fighter + F_CLASSICAL, classical); held = 0; }
    return 0;
}

/* ---------------------------------------------------------------- the versions' move lists

   0x08867708 and its five like it (fighter, the move's command slot, command number): is this move's
   command entered? Each of a character's moves has a command slot of its own in the fighter (+0x350
   on, 8 bytes each), so the character and the slot name the move. A move its version doesn't have
   never has its command entered. */
typedef struct { int8_t character; uint16_t slot; uint8_t versions; } NoMove;   /* versions: a bit per V_ */
#define IN(v) (1u << (v))
#define OLDER (IN(V_ALPHA) | IN(V_ALPHA2) | IN(V_ALPHA2G))
/* The supers Alpha 3 added, which none of the older games had (checked against SuperCombo Wiki's Alpha,
   Alpha 2 and Alpha 3 move lists, 2026-11-29). The slots come from each character's command list in the
   PSP program (the motion checked with each slot). Still to come: moves Alpha 3 added for others whose
   slots aren't yet tied to a move for certain, specials, and the older games' own moves. */
static const NoMove NO_MOVE[] = {
    { 0x00, 0x388, OLDER },          /* Ryu: Metsu Shoryuken (qcf, qcf + K) */
    { 0x01, 0x388, OLDER },          /* Ken: Shippu Jinraikyaku (qcb, qcb + K) */
    { 0x07, 0x350, OLDER },          /* Guy: Bushin Musou Renge */
    { 0x0E, 0x368, OLDER },          /* Rolento: Steel Rain (qcf, qcf + K) */
    { 0x06, 0x390, OLDER },          /* Sodom: Yagura Reverse (reverse dragon motion + K) */
    { 0x0B, 0x388, OLDER },          /* Sagat: Angry Charge (qcf + the taunt button: command 0x22, checked by 0x08868640) */
    { -1, 0, 0 }
};
int anthology_command(Cpu *c, uint32_t f, int after) {
    static int dump = -1; static uint32_t slot_in;
    if (dump < 0) dump = getenv("A3MX_COMMAND_DUMP") != NULL;
    if (after) {
        if (dump && f == FIGHTER0 && c->r[2] != 0) rt_log("command dump: slot %#x entered", slot_in);
        return 0;
    }
    if (slot_of_fighter(f) < 0) return 0;
    uint32_t slot = c->r[5] - f, n = c->r[6];
    slot_in = slot;
    int character = (int8_t)RB(f + F_CHARACTER);
    if (dump && f == FIGHTER0) {
        static uint8_t seen[64][64];
        uint32_t k = (slot - 0x340u) / 8u;
        if (k < 64 && n < 64 && !(seen[k][n] & 1)) { seen[k][n] |= 1; rt_log("command dump: character %#x ism %d slot %#x command %#x", character, (int8_t)RB(f + F_ISM), slot, n); }
    }
    int version = choice_of(f).version;
    if (version == V_ALPHA3) return 0;
    { static int test_slot = -1;                                   /* (a test's own: A3MX_NO_MOVE_SLOT=0x368) */
      if (test_slot < 0) { const char *e = getenv("A3MX_NO_MOVE_SLOT"); test_slot = e ? (int)strtol(e, NULL, 0) : 0; }
      if (test_slot && (uint32_t)test_slot == slot) { c->r[2] = 0; return 1; } }
    for (const NoMove *m = NO_MOVE; m->character >= 0; m++)
        if (m->character == character && m->slot == slot && (m->versions & IN(version))) { c->r[2] = 0; return 1; }
    return 0;
}

/* ---------------------------------------------------------------- the versions' numbers

   Hyper keeps each version's attack records in Alpha 3's layout (a record's number is the same attack in
   every version), so its numbers go over this game's Alpha 3 records one by one. tools/anthology_numbers.py
   writes the ones that differ (for now the damage level, +8, and the stun, +12) from the user's disc into
   assets/us/anthology/versions/numbers.bin. The fighter's attack records come with its ISM's data
   (0x08862D88, wrapped: +224); a version's fighter gets its own copy of them, its numbers laid over, so
   the other fighter (the same character, Alpha 3) keeps the game's. */
extern char rt_assets_root[1024];
#define F_ATTACKS    224     /* its ISM's attack records, 32 bytes each */
#define COPY_RECORDS 256
typedef struct { uint8_t version, character; uint16_t n; const uint8_t *patch; } Numbers;
static Numbers numbers[96];
static int numbers_n = -1;                 /* -1 not read yet */
static uint8_t *numbers_blob;
static uint32_t copies[4];                 /* each fighter's own records in guest memory */

static void numbers_read(void) {
    numbers_n = 0;
    if (!rt_assets_root[0]) return;
    char path[1200];
    snprintf(path, sizeof path, "%s/anthology/versions/numbers.bin", rt_assets_root);
    FILE *f = fopen(path, "rb");
    if (!f) return;
    fseek(f, 0, SEEK_END); long size = ftell(f); fseek(f, 0, SEEK_SET);
    numbers_blob = size > 10 ? malloc((size_t)size) : NULL;
    if (!numbers_blob || fread(numbers_blob, 1, (size_t)size, f) != (size_t)size || memcmp(numbers_blob, "A3MXNUM1", 8)) { fclose(f); return; }
    fclose(f);
    int count = numbers_blob[8] | numbers_blob[9] << 8;
    long at = 10;
    for (int k = 0; k < count && numbers_n < 96 && at + 4 <= size; k++) {
        Numbers *e = &numbers[numbers_n];
        e->version = numbers_blob[at]; e->character = numbers_blob[at + 1];
        e->n = (uint16_t)(numbers_blob[at + 2] | numbers_blob[at + 3] << 8);
        e->patch = numbers_blob + at + 4;
        at += 4 + 3L * e->n;
        if (at > size) break;
        numbers_n++;
    }
    rt_log("anthology: the versions' numbers read (%d versions)", numbers_n);
}

/* Hyper's version number for a choice, or -1 (ALPHA3) */
static int hyper_version(int version, int character) {
    static const int8_t gold_classical[0x11] = { 0x7B, 0x7A, -1, -1, 0x7C, -1, -1, -1, -1, -1, 0x78, 0x79, -1, -1, -1, 0x76, 0x75 };
    switch (version) {
    case V_ALPHA:    return character <= 0x0C ? 0x30 + character : -1;
    case V_ALPHA2:   return character <= 0x11 ? 0x40 + character : character == 0x24 ? 0x54 : -1;   /* (0x24 Shin Akuma) */
    case V_ALPHA2G:  return character <= 0x11 ? 0x60 + character : character == 0x24 ? 0x74 : -1;
    case V_ALPHA2GC: return character <= 0x10 && gold_classical[character] >= 0 ? (uint8_t)gold_classical[character] : -1;
    case V_ALPHA2C:  return character == 0x10 ? 0x55 : character == 0x0F ? 0x56 : -1;
    }
    return -1;
}

/* 0x08862D88 (fighter): the fighter's ISM data loaded. Afterwards a version's fighter gets its numbers. */
int anthology_ism_data(Cpu *c, uint32_t f, int after) {
    (void)c;
    int k = slot_of_fighter(f);
    if (!after || k < 0) return 0;
    AnthologyChoice ch = choice_of(f);
    int character = (int8_t)RB(f + F_CHARACTER);
    int v = hyper_version(ch.version, character);
    if (v < 0) return 0;
    if (numbers_n < 0) numbers_read();
    const Numbers *e = NULL;
    for (int i = 0; i < numbers_n; i++) if (numbers[i].version == v && numbers[i].character == character) { e = &numbers[i]; break; }
    if (!e || e->n == 0) { rt_log("anthology: no numbers for Hyper version %#x (character %#x)", v, character); return 0; }
    if (!copies[k]) copies[k] = rt_alloc(COPY_RECORDS * 32u, 1, 64, "anthology version records");
    if (!copies[k]) { rt_log("anthology: no room for fighter %#x's own attack records", f); return 0; }
    uint32_t from = RW(f + F_ATTACKS);
    if (!from || from == copies[k]) return 0;
    memcpy(HOST(copies[k]), HOST(from), COPY_RECORDS * 32u);
    for (int i = 0; i < e->n; i++) {
        const uint8_t *p = e->patch + 3 * i;
        if (p[1] < 32) WB(copies[k] + 32u * p[0] + p[1], p[2]);
    }
    WW(f + F_ATTACKS, copies[k]);
    rt_log("anthology: fighter %#x Hyper version %#x: %d numbers over its attack records", f, v, e->n);
    return 0;
}

/* ---------------------------------------------------------------- the versions' HUD label

   Until Hyper's own ALPHA gauges are drawn, a version's fighter keeps the game's A-ISM gauge with a small
   label by it: the version, and ALPHA's AUTO blocks left (anthology_select.c draws it). 0 when the
   fighter plays no older version. */
int anthology_version_label(uint32_t f, const char **version, int *auto_left) {
    static const char *const names[] = { NULL, "ALPHA", "ALPHA2", "ALPHA2G", "ALPHA2G", "ALPHA2" };
    int k = slot_of_fighter(f);
    if (k < 0) return 0;
    AnthologyChoice ch = choice_of(f);
    if (ch.version == V_ALPHA3 || ch.version < 0 || ch.version > V_ALPHA2C) return 0;
    *version = names[ch.version];
    *auto_left = !ch.guard ? -1 : ch.version == V_ALPHA ? AUTO_BLOCKS - auto_blocks[k] : -2;   /* -2: AUTO without a count */
    return 1 + (ch.version == V_ALPHA2GC || ch.version == V_ALPHA2C);   /* 2: a Classical version (blue) */
}
