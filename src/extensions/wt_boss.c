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

int rt_wt_final_bison;              /* EX. WORLD TOUR > FINAL M.BISON: 0 OFF (the game's), 1 ON */
int rt_edit_final_bison;            /* EX. EDIT MODE > FINAL M.BISON: the same for EDIT MODE's new character */
int wt_final_bison_allowed(void) { return FEATURE(CHEATS_UNLOCKS) && rt_wt_final_bison; }
int edit_final_bison_allowed(void) { return FEATURE(CHEATS_UNLOCKS) && rt_edit_final_bison; }

enum { WT_NORMAL, WT_FINAL_BISON, WT_SISM_C, WT_SISM_B, WT_SISM_A };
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
void wt_boss_round(uint32_t fighter) {
    if (!in_world_tour() || fighter != player_fighter()) return;
    bind_loaded();
    if (playing == WT_FINAL_BISON && (int8_t)RB(fighter + F_CHARACTER) == CH_BISON) {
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
    if (!RB(rec + REC_IN_USE)) return WT_NORMAL;
    if (in_world_tour() && rec == player_record()) { bind_loaded(); return playing; }
    if (in_edit_mode() && rec == player_record() && !saves_edit_record()) return playing;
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

/* ---- Final Bison's levels (Dan, 2026-12-08): he earns on A-ISM's EXP (+0x10) as the game has it, but
   each level needs 1.05 x A-ISM's EXP for that level, MASTER at 3,675,000 ---- */
#define REC_ISM       2                     /* s8: -1 X-ISM, 0 A-ISM, 1 V-ISM; the slot is it + 1 */
#define REC_LEVEL     4                     /* the level over all the ISMs */
#define REC_ISM_LEVEL 5                     /* + slot: that ISM's level */
#define REC_ISM_EXP   12                    /* + 4 * slot: that ISM's EXP */
#define LEVEL_MAX     0x1F
#define EXP_CAP       9999999u              /* an ISM's EXP at most (0x088393E0) */
#define A_ISM_EXP     0x08A11E88u           /* A-ISM's table: the EXP each level needs */
/* the EXP a Final Bison needs to pass level `level` (0 .. 30): A-ISM's x 1.05 */
uint32_t wt_boss_exp_needed(int level) {
    uint64_t need = (uint64_t)RW(A_ISM_EXP + 4u * (uint32_t)level) * 21u / 20u;
    return need > EXP_CAP ? EXP_CAP : (uint32_t)need;
}
/* whether this record levels as a Final Bison: one made earlier goes on levelling as one, FINAL M.BISON
   set or not (that only lets World Tour make one) */
int wt_boss_combined_exp(uint32_t rec) {
    return FEATURE(CHEATS_UNLOCKS) && rec >= 0x08800000u && rec < 0x0A000000u
        && (int8_t)RB(rec + REC_ISM) == 0 && wt_boss_record_kind(rec) == WT_FINAL_BISON;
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
    rt_log("wt_boss: Final Bison EXP %u, %u level(s) up, now level %u needing %u", (unsigned)exp, (unsigned)steps,
           (unsigned)level, level < LEVEL_MAX ? (unsigned)wt_boss_exp_needed((int)level) : 0u);
    c->r[2] = steps;
    return 1;
}
