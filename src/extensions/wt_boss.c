/* World Tour's boss and S-ISM characters (Dan, 2026-12-08).
 *
 * The game lets World Tour make Shin Akuma (SELECT on Akuma, once Arcade is cleared) but never Final
 * M. Bison: 0x088A2CCC, which marks M. Bison chosen with SELECT held as Final Bison, skips World Tour
 * (mode 3) and mode 0xE (battle_select.c). EX. SETTING > EX. WORLD TOUR > FINAL M.BISON (OFF by
 * default, and not tied to the Arcade unlock) lets World Tour make one: SELECT held on M. Bison.
 *
 * The character's kind (WT_*) is ours, kept beside the game's data, which doesn't change:
 *   - the character being played (the side's 0x354-byte record, 0x09358528 or 0x0935887C by bit 0 of
 *     GAME + 53) has `playing`, set as it is made (battle_select.c tells us) or found as it is loaded;
 *   - each of the seven World Tour slots (0x09517E38) has one in a3mx.dat (savestore.c,
 *     store_wt_variants), set when a World Tour save writes the character there.
 * A slot is told from the others by its record: right after a save or a load the character being played
 * and its slot hold the very same 0x354 bytes (as saves.c finds an ENTRY slot's World Tour slot).
 *
 * In a World Tour fight a Final Bison plays with the boss's rules, as the game's own Final Bison: the
 * round's rule set 2 (+371) and +430 (0x08831558, the round behaviour: World Tour itself only asks for
 * it by +440, the computer's bosses). */
#include "rt.h"
#include "ext_features.h"
#include "unlocks.h"
#include <string.h>

int rt_wt_final_bison = 1;          /* EX. WORLD TOUR > FINAL M.BISON: 0 OFF (the game's), 1 ON (the default from 0.311.0, as the unlocks are ON) */
int rt_edit_final_bison = 1;        /* EX. EDIT MODE > FINAL M.BISON: the same for EDIT MODE's new character */
int cheats_unlocks_final_bison(void);   /* cheats_unlocks.c: the Final Bison unlock, forced or earned (from 0.311.0) */
int wt_final_bison_allowed(void) { return rt_wt_final_bison && cheats_unlocks_final_bison(); }
int edit_final_bison_allowed(void) { return rt_edit_final_bison && cheats_unlocks_final_bison(); }

enum { WT_NORMAL, WT_FINAL_BISON, WT_SISM_C, WT_SISM_B, WT_SISM_A, WT_SISM_D };
/* a kind with one plate and its own EXP table, as BOSS: Final Bison, and S-ISM D (Dan, 2026-12-08) */
int wt_boss_solo(int kind) { return kind == WT_FINAL_BISON || kind == WT_SISM_D; }
extern uint8_t store_wt_variants[7];        /* savestore.c */

#define GAME          0x08E75910u
#define G_SIDE        53                    /* s8: bit 0, the player's side */
#define G_MODE        114
#define MODE_WORLD_TOUR 3
#define MODE_EDIT     14
#define WT_RECORDS    0x09517E38u           /* the seven World Tour slots */
#define REC_SIZE      0x354u
#define REC_IN_USE    0
#define REC_CHARACTER 1
#define FIGHTER(k)    (0x092E3EA0u + 0x498u * (uint32_t)(k))
#define F_CHARACTER   338
#define F_RULES       371                   /* the round's rule set: 2 the bosses' */
#define F_FINAL       430                   /* Final Bison (character 10 with rule set 2) */
#define F_RECORD      784                   /* u32: the side's 0x354-byte record */
#define CH_BISON      10
#define F_ISM         386                   /* s8: the ISM played (-1 X, 0 A, 1 V) */

static int playing = WT_NORMAL;             /* the kind of the character being played */
static int bound = 1;                       /* 0 after a load until the character's slot is found */

static int in_world_tour(void) { return (int8_t)RB(GAME + G_MODE) == MODE_WORLD_TOUR; }
static int in_edit_mode(void) { return (int8_t)RB(GAME + G_MODE) == MODE_EDIT; }
uint32_t saves_edit_record(void);           /* saves.c: the ENTRY slot EDIT MODE edits, 0 for a new character */
static uint32_t player_fighter(void) { return (RB(GAME + G_SIDE) & 1) ? FIGHTER(0) : FIGHTER(1); }
static uint32_t player_record(void) { return (RB(GAME + G_SIDE) & 1) ? 0x09358528u : 0x0935887Cu; }
/* the World Tour slot holding the very record being played, or -1 */
static int slot_of_playing(void) {
    const uint8_t *p = HOST(player_record());
    if (!p[REC_IN_USE]) return -1;
    for (int r = 0; r < 7; r++) if (!memcmp(HOST(WT_RECORDS + (uint32_t)r * REC_SIZE), p, REC_SIZE)) return r;
    return -1;
}

void wt_character_chosen(int final_bison) {
    playing = final_bison ? WT_FINAL_BISON : WT_NORMAL;
    bound = 1;
    rt_log("wt_boss: %s character made: %s", in_edit_mode() ? "EDIT MODE" : "World Tour", final_bison ? "Final Bison" : "as the game makes them");
}
/* saves.c: World Tour data saved (the character being played now in its slot) or loaded */
void wt_boss_saved(void) {
    if (in_edit_mode()) return;             /* (EDIT MODE's SAVE names its slot: wt_boss_edit_saved) */
    int r = slot_of_playing();
    if (r < 0) return;
    store_wt_variants[r] = (uint8_t)playing;
    rt_log("wt_boss: World Tour slot %d is kind %d", r + 1, playing);
}
/* saves.c: EDIT MODE's new character about to be saved into World Tour slot r: its kind with it (a
   character as the game makes them clears the kind of the one it replaces) */
void wt_boss_edit_saved(int r) {
    if (r < 0 || r >= 7) return;
    store_wt_variants[r] = (uint8_t)playing;
    rt_log("wt_boss: EDIT MODE saved World Tour slot %d, kind %d", r + 1, playing);
}
void wt_boss_loaded(void) { bound = 0; playing = WT_NORMAL; }
/* saves.c: a World Tour slot deleted or given another character */
void wt_boss_slot_cleared(int r) { if (r >= 0 && r < 7) store_wt_variants[r] = WT_NORMAL; }
/* a World Tour slot's kind (chartags.c's icon), WT_NORMAL for none */
int wt_boss_slot_kind(int r) { return r >= 0 && r < 7 ? store_wt_variants[r] : WT_NORMAL; }

/* a loaded character's kind, from the slot it came from: as soon as World Tour asks (SET UP's icon, the
   first round), not only at the first fight */
static void bind_loaded(void) {
    if (bound) return;
    int r = slot_of_playing();
    if (r >= 0) { playing = store_wt_variants[r]; bound = 1; rt_log("wt_boss: playing World Tour slot %d, kind %d", r + 1, playing); }
}
/* 0x08831558's end, for each fighter (anthology_rules.c's wrapper calls it first) */
int wt_boss_fighter_kind(uint32_t fighter);   /* below: a saved character's kind outside World Tour */
void wt_boss_round(uint32_t fighter) {
    int final_bison;
    if (in_world_tour()) {
        if (fighter != player_fighter()) return;
        bind_loaded();
        final_bison = playing == WT_FINAL_BISON;
    } else {
        /* (GitHub issue 5) a Final Bison ENTRY played in any other mode: the same boss rules, else he
           fights as the X-ISM M. Bison the skipped MODE SELECT leaves, while ENTRY still shows BOSS */
        final_bison = wt_boss_fighter_kind(fighter) == WT_FINAL_BISON;
    }
    if (final_bison && (int8_t)RB(fighter + F_CHARACTER) == CH_BISON) {
        WB(fighter + F_RULES, 2);
        WB(fighter + F_FINAL, 1);
    }
}

/* ---- the winged skull (chartags.c): which records are a Final Bison or an S-ISM character ---- */
#define ENTRY_SLOTS   0x09519588u           /* the six ENTRY slots */
extern uint8_t store_entry_links[6];        /* savestore.c: each ENTRY slot's World Tour slot, 0xFF none */
uint8_t *store_wt_record(int r);            /* savestore.c: a World Tour slot as saved, or NULL */
/* the character being played in World Tour, or edited in EDIT MODE (Dan, 2026-12-08: a Final Bison made
   there too): an ENTRY slot's by its slot, a new one's as it was made (as World Tour's, saved by its kind
   into the World Tour slot SAVE writes) */
int wt_boss_record_kind(uint32_t rec);
int wt_boss_playing_kind(void) {
    if (in_edit_mode()) { uint32_t e = saves_edit_record(); return e ? wt_boss_record_kind(e) : playing; }
    if (!in_world_tour()) return WT_NORMAL;
    bind_loaded();
    return playing;
}
int wt_boss_record_kind(uint32_t rec) {
    if (in_edit_mode() && rec == player_record() && !saves_edit_record()) return playing;   /* (not marked in use yet) */
    if (!RB(rec + REC_IN_USE)) return WT_NORMAL;
    if (in_world_tour() && rec == player_record()) { bind_loaded(); return playing; }
    /* a copy of the character being played or edited (the save screen's row of the slot just written, before
       the slot's kind is kept: wt_boss_saved runs once the save is done): its kind at once, so both icons
       come up together (Dan, 2026-12-08) */
    if ((in_world_tour() || (in_edit_mode() && !saves_edit_record())) && rec != player_record() && RB(player_record() + REC_IN_USE)
        && !memcmp(HOST(rec), HOST(player_record()), REC_SIZE)) { if (in_world_tour()) bind_loaded(); return playing; }
    if (rec >= ENTRY_SLOTS && rec < ENTRY_SLOTS + 6 * REC_SIZE && (rec - ENTRY_SLOTS) % REC_SIZE == 0) {
        int link = store_entry_links[(rec - ENTRY_SLOTS) / REC_SIZE];
        if (link < 7) return store_wt_variants[link];
    }
    const uint8_t *p = HOST(rec);
    for (int r = 0; r < 7; r++) {           /* a copy of a World Tour slot, in memory or as saved */
        const uint8_t *w = store_wt_record(r);
        if (!memcmp(HOST(WT_RECORDS + (uint32_t)r * REC_SIZE), p, REC_SIZE) || (w && !memcmp(w, p, REC_SIZE))) return store_wt_variants[r];
    }
    return WT_NORMAL;
}

/* an ENTRY a select is choosing (the fighter's +127, 1 - 6) made as an S-ISM or a Final Bison: it is
   already one of the eight in the carousel, so it has no style to choose: NORMAL, as the game's Final
   Bison (Dan, 2026-12-08). Saved entries only (a network one is the other side's). */
int wt_boss_entry_fixed_style(uint32_t fighter) {
    int entry = (int8_t)RB(fighter + 127);
    if (entry < 1 || entry > 6 || RB(GAME + 146)) return 0;
    return wt_boss_record_kind(ENTRY_SLOTS + (uint32_t)(entry - 1) * REC_SIZE) != WT_NORMAL;
}

/* a fighter playing a saved character outside World Tour (its record +784 in use) made as an S-ISM D:
   it never has a super bar (Dan, 2026-12-08), so anthology_select.c gives it S-ISM D's rules there too.
   Its kind is the ENTRY's chosen on the select (wt_boss_entry_chosen: the select copies the ENTRY into
   the side's record, 0x09358528 + 0x354 x side), else found by the record's bytes. Asked many times a
   frame: kept for the frame. */
#define SIDE_RECORDS  0x09358528u
static int8_t entry_kind[4] = { -1, -1, -1, -1 };
void wt_boss_entry_chosen(int side, int entry) {
    if (side < 0 || side > 3) return;
    entry_kind[side] = (int8_t)(entry >= 1 && entry <= 6 && !RB(GAME + 146) ? wt_boss_record_kind(ENTRY_SLOTS + (uint32_t)(entry - 1) * REC_SIZE) : WT_NORMAL);
}
/* a fighter's saved character's kind (WT_*) outside World Tour and EDIT MODE, WT_NORMAL otherwise */
int wt_boss_fighter_kind(uint32_t fighter) {
    static uint32_t seen_at[4], seen_frame[4]; static int8_t seen[4];
    uint32_t k = (fighter - FIGHTER(0)) / 0x498u;
    if (fighter < FIGHTER(0) || k > 3 || (fighter - FIGHTER(0)) % 0x498u || in_world_tour() || in_edit_mode()) return WT_NORMAL;
    int sd = (int8_t)RB(fighter + 337);                  /* (its side's record, as the round's set-up gives +784: also
                                                            before it, for the wipe into the first fight) */
    uint32_t rec = sd == 0 || sd == 1 ? SIDE_RECORDS + (uint32_t)sd * REC_SIZE : RW(fighter + F_RECORD), now = (uint32_t)rt_vblank_count();
    if (seen_at[k] == rec && seen_frame[k] == now) return seen[k];
    seen_at[k] = rec; seen_frame[k] = now;
    int side = rec >= SIDE_RECORDS && (rec - SIDE_RECORDS) % REC_SIZE == 0 ? (int)((rec - SIDE_RECORDS) / REC_SIZE) : -1;
    if (!(rec >= 0x08800000u && rec < 0x0A000000u && RB(rec + REC_IN_USE))) seen[k] = WT_NORMAL;
    else if (side >= 0 && side < 4 && entry_kind[side] >= 0) seen[k] = entry_kind[side];
    else seen[k] = (int8_t)wt_boss_record_kind(rec);
    return seen[k];
}
int wt_boss_fighter_sism_d(uint32_t fighter) { return wt_boss_fighter_kind(fighter) == WT_SISM_D; }

/* ---- Final Bison's levels (Dan, 2026-12-08): he earns on A-ISM's EXP (+0x10) as the game has it, but
   each level needs 1.05 x A-ISM's EXP for that level, MASTER at 3,675,000 ---- */
#define REC_ISM       2                     /* s8: -1 X-ISM, 0 A-ISM, 1 V-ISM; the slot is it + 1 */
#define REC_LEVEL     4                     /* the level over all the ISMs */
#define REC_ISM_LEVEL 5                     /* + slot: that ISM's level */
#define REC_ISM_EXP   12                    /* + 4 * slot: that ISM's EXP */
#define LEVEL_MAX     0x1F
#define EXP_CAP       9999999u              /* an ISM's EXP at most (0x088393E0) */
#define A_ISM_EXP     0x08A11E88u           /* A-ISM's table: the EXP each level needs */
/* the EXP a Final Bison or an S-ISM D needs to pass level `level` (0 .. 30): A-ISM's x 1.05 */
uint32_t wt_boss_exp_needed(int level) {
    uint64_t need = (uint64_t)RW(A_ISM_EXP + 4u * (uint32_t)level) * 21u / 20u;
    return need > EXP_CAP ? EXP_CAP : (uint32_t)need;
}
/* whether this record levels as a Final Bison (or an S-ISM D, on A-ISM's panel as he is): one made earlier
   goes on levelling as one, FINAL M.BISON set or not (that only lets World Tour make one) */
int wt_boss_combined_exp(uint32_t rec) {
    return FEATURE(CHEATS_UNLOCKS) && rec >= 0x08800000u && rec < 0x0A000000u
        && (int8_t)RB(rec + REC_ISM) == 0 && wt_boss_solo(wt_boss_record_kind(rec));
}
/* 0x088394E8 (reset.c, from score_add_steps), (_, record): how many levels the ISM moves on by its EXP,
   as the game counts them, against the combined EXP */
int cheats_unlocks_wt_level_up(Cpu *c, uint32_t a0, int after) {
    (void)a0;
    uint32_t rec = c->r[5];
    if (after || !wt_boss_combined_exp(rec)) return 0;
    uint32_t slot = (uint32_t)((int8_t)RB(rec + REC_ISM) + 1);
    uint32_t total = RB(rec + REC_LEVEL), level = RB(rec + REC_ISM_LEVEL + slot);
    uint32_t exp = RW(rec + REC_ISM_EXP + 4 * slot), steps = 0;
    if (total < LEVEL_MAX && level < LEVEL_MAX) {
        while (exp >= wt_boss_exp_needed((int)level)) {
            steps++;
            WB(rec + REC_ISM_LEVEL + slot, ++level);
            if (level == LEVEL_MAX || ++total == LEVEL_MAX) break;
        }
    }
    rt_log("wt_boss: own table: EXP %u, %u level(s) up, now level %u needing %u", (unsigned)exp, (unsigned)steps,
           (unsigned)level, level < LEVEL_MAX ? (unsigned)wt_boss_exp_needed((int)level) : 0u);
    c->r[2] = steps;
    return 1;
}

/* ---- World Tour's S-ISM characters (Dan, 2026-12-08; with the Anthology: anthology_select.c makes them on
   World Tour's select box, S-ISM SELECT on). Each S-ISM sits on one of the ISM panels, which keeps its
   level and EXP as the game has them (the record's +2): S-ISM A on X-ISM's, S-ISM C on A-ISM's, S-ISM B
   on V-ISM's (Dan). It plays on its S-ISM's ISM (+386: A and C on A-ISM, B and D on X-ISM, the Anthology's
   sism_ism), and anthology_rules.c's S-ISM rules apply (anthology_fighter_choice asks wt_boss_sism).
   Without the S-ISMs (the Anthology off, its data missing or S-ISM SELECT off) it plays its panel's ISM.
   In SET UP A, C and B change with the panel, as the game's ISMs do (wt_boss_view.c). S-ISM D follows
   BOSS's rules (Dan): A-ISM's panel only, levelling on its own table (wt_boss_solo), one plate. ---- */
int anthology_select_available(void);       /* anthology_select.c */
extern int rt_sism_select;                  /* anthology_select.c: EX. ANTHOLOGY > S-ISM SELECT */
enum { SISM_C = 1, SISM_B = 2, SISM_D = 3, SISM_A = 4 };  /* the Anthology's numbering (anthology_rules.c) */
int wt_sism_available(void) { return anthology_select_available() && rt_sism_select; }
static int is_sism(int kind) { return kind == WT_SISM_A || kind == WT_SISM_B || kind == WT_SISM_C || kind == WT_SISM_D; }
static const char *sism_name(int kind) { return kind == WT_SISM_A ? "S-ISM A" : kind == WT_SISM_B ? "S-ISM B" : kind == WT_SISM_C ? "S-ISM C" : kind == WT_SISM_D ? "S-ISM D" : "no S-ISM"; }
/* the panel (the record's +2) and the ISM played (+386) of an S-ISM kind */
int wt_sism_panel(int kind) { return kind == WT_SISM_A ? -1 : kind == WT_SISM_B ? 1 : 0; }
int wt_sism_base(int kind) { return kind == WT_SISM_B || kind == WT_SISM_D ? -1 : 0; }
/* the S-ISM kind of a panel (-1 X, 0 A, 1 V) */
int wt_sism_of_panel(int panel) { return panel < 0 ? WT_SISM_A : panel > 0 ? WT_SISM_B : WT_SISM_C; }
int wt_boss_is_sism(int kind) { return is_sism(kind); }
/* anthology_select.c: the World Tour character made as an S-ISM (or not) on its select box */
void wt_sism_chosen(int kind) {
    if (playing == WT_FINAL_BISON) return;
    playing = is_sism(kind) ? kind : WT_NORMAL;
    bound = 1;
    rt_log("wt_boss: %s character made: %s", in_edit_mode() ? "EDIT MODE" : "World Tour", sism_name(kind));
}
/* wt_boss_view.c: SET UP moved the character being played to another panel */
void wt_sism_panel_chosen(int panel) {
    bind_loaded();
    if (!is_sism(playing) || playing == WT_SISM_D) return;   /* (S-ISM D stays on A-ISM's panel) */
    playing = wt_sism_of_panel(panel);
    rt_log("wt_boss: S-ISM character now %s", sism_name(playing));
}
/* anthology_select.c (anthology_fighter_choice in World Tour): the player's S-ISM (SISM_*), 0 none */
int wt_boss_sism(uint32_t fighter) {
    if (!in_world_tour() || fighter != player_fighter() || !wt_sism_available()) return 0;
    bind_loaded();
    return playing == WT_SISM_A ? SISM_A : playing == WT_SISM_B ? SISM_B : playing == WT_SISM_C ? SISM_C : playing == WT_SISM_D ? SISM_D : 0;
}
/* 0x08831558's start, for each fighter (anthology_rules.c): an S-ISM character's record on its panel and
   its ISM for the round, before the round's rules are read from it */
void wt_boss_round_start(uint32_t fighter) {
    if (!in_world_tour() || fighter != player_fighter()) return;
    bind_loaded();
    if (!is_sism(playing)) return;
    uint32_t rec = RW(fighter + F_RECORD);
    int panel = wt_sism_panel(playing);
    if (rec >= 0x08800000u && rec < 0x0A000000u) WB(rec + REC_ISM, (uint32_t)panel);
    WB(fighter + F_ISM, (uint32_t)(wt_sism_available() ? wt_sism_base(playing) : panel));
}
/* wt_boss_view.c: a record shown before its first fight keeps its S-ISM's panel (the select box left the
   ISM played in +2) */
void wt_sism_record_panel(uint32_t rec) {
    int kind = wt_boss_record_kind(rec);
    if (is_sism(kind)) WB(rec + REC_ISM, (uint32_t)wt_sism_panel(kind));
}
