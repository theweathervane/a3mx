/* Native replacements for game functions (listed in tools/data/hooks.txt). */
#include "rt.h"
#include "ext_features.h"
#include "host.h"
#include <string.h>
#include <stdio.h>

extern uint32_t rt_pad_buttons[8];
int rt_local_players = 3;                 /* how many local pads feed player slots (1-3) */
int rt_human[4] = { 1, -1, -1, -1 };      /* per pad: 1 plugged in, 0 not, -1 ask the host (--p2 / --p3 / --p4 for tests) */
int host_pad_connected(int i);
extern int rt_join_in[4];                 /* settings.c: OPTION MODE > EX. SETTING, 1P - 4P PRIORITY: PLAYER or COM */

/* Who plays which fighter, offline.
 *
 * The fighter objects live at fixed addresses (0x092E3EA0 + 0x498 n). +2 is the player number: the
 * controller slot (and config) the fighter reads; +775 the slot for its newly pressed buttons; +0x175
 * the "computer controlled" flag (+775 the game keeps writing; 0x08867794 is told instead: playercfg.c).
 * A side can have more fighters than players: R.Dramatic Battle's two
 * opponents and Dramatic Battle's boss all say player 1.
 *
 * The rule:
 *   - a player who started the mode or pressed Start to join (the game's players-present byte
 *     0x08E75910 + 0x35, or our own record for select screens that keep none) plays their own fighter
 *     (the first with their number), as the game has it;
 *   - every other fighter, in order, goes to the next pad nobody started with (1, 2, 3 in turn):
 *     HUMAN if that pad's PRIORITY (OPTION MODE > EX. SETTING) is PLAYER and the pad is plugged in
 *     (pad 1 also has the keyboard), otherwise it stays as the game has it (the computer). To make
 *     it read that pad, its +2 is set to the pad's slot (and put back if it goes back).
 * P1 starts R.Dramatic Battle: the two on the right are pads 2 and 3. P2 starts Arcade: the opponent
 * is pad 1. P1 starts Dramatic Battle: the partner is pad 2, the boss pad 3. */
#define FIGHTER(k) (0x092E3EA0u + 0x498u * (uint32_t)(k))
#define N_FIGHTERS 4
static struct { int8_t slot, orig2, freed; } take[N_FIGHTERS] = { { -1 }, { -1 }, { -1 }, { -1 } };   /* what we did to fighter n */
static int8_t pad_of[N_FIGHTERS] = { -1, -1, -1, -1 };   /* the pad playing fighter n by the rule, -1 the computer */
static int offline_now;                   /* set each frame by f_0880509C: not a network game */
/* the pad whose config and L2 / R2 slot k (0 - 2; 3: 2X's fourth fighter) uses: offline its host pad
   (hooks_slot_host), in a network game the slot's own number, as before (playercfg.c) */
int hooks_slot_host(int k);
int hooks_slot_pad(int k) { return offline_now ? hooks_slot_host(k) : k; }
int hooks_pad_of(uint32_t f) {            /* the pad playing fighter object f (offline), or -1 */
    if (!offline_now || f < FIGHTER(0) || (f - FIGHTER(0)) % 0x498u) return -1;
    uint32_t i = (f - FIGHTER(0)) / 0x498u;
    return i < N_FIGHTERS ? pad_of[i] : -1;
}
/* padicons.c (PAD ICONS, 0.335.0): the host pad choosing for a select box (fighter object f, Survival /
   Free Battle's select): the pad of the slot its driver reads (+820, battle_select.c's box_driver; the
   Dramatic kinds by the pad playing it, selectscreen_box_driver; FREE BATTLE+ by its own); -1 none */
int dramatic_select(void);
int freeplus_box_pad(uint32_t f);
int hooks_box_decider(uint32_t f) {
    if (f < FIGHTER(0) || (f - FIGHTER(0)) % 0x498u || (f - FIGHTER(0)) / 0x498u > 3) return -1;
    int fp = FEATURE(EXTRA_MODES) ? freeplus_box_pad(f) : -2, slot;
    if (fp != -2) slot = fp;
    else if (dramatic_select() && hooks_pad_of(f) >= 0) slot = hooks_pad_of(f);
    else {
        int d = (int)RW(f + 820);
        if (d < 0 || d > 3) return -1;
        slot = (int8_t)RB(FIGHTER(d) + 775);
    }
    if (slot < 0 || slot > 3) return -1;
    return slot == 3 ? hooks_slot_host(3) : hooks_slot_pad(slot);
}
/* Let fighter i go: its own player number back, and the computer flag back on if it goes back to the
 * computer (to_cpu). Not when its own player has just joined (issue #17): the game's join cleared the
 * flag for that player, and putting it back left the fighter to the computer for the whole fight. */
static void give_back(int i, int to_cpu) {
    uint32_t F = FIGHTER(i);
    if (take[i].slot >= 0 && RB(F + 2) == (uint32_t)take[i].slot) WB(F + 2, (uint32_t)take[i].orig2);
    if (to_cpu && take[i].freed && RB(F + 0x175) == 0) WB(F + 0x175, 1);
    take[i].slot = -1; take[i].freed = 0;
}
/* the slot we gave fighter F (its +775 is kept by the game), or -1 */
int hooks_taken_slot(uint32_t f) {
    for (int i = 0; i < N_FIGHTERS; i++) if (FIGHTER(i) == f && take[i].slot >= 0 && RB(f + 2) == (uint32_t)take[i].slot) return take[i].slot;
    return -1;
}
#define SURVIVAL_CTX 0x092E1228u
/* The select screens where a pad joins with Start: Survival Dramatic / Variable and every Free Battle
 * kind (one select screen, code 0x088A2xxx - 0x088A6xxx, context 0x092E1228; kinds at + 0x4F / + 0x9F).
 * None of them keeps a record of a second player. The boxes a pad can join, by kind (s = the starter's
 * box, fighter 0 when player 1 started, 1 when player 2 did):
 *   Survival Dramatic and Variable, Free Battle Arcade and Team: the other box, 1 - s, the first other pad to press Start
 *   Free Battle Variable and Dramatic: the partner (1 - s, pads 1 / 2) and the opponent (fighter 2, pad 3)
 *   Free Battle R.Dramatic: the two opponents (fighter 2, pads 1 / 2; fighter 3, pad 3)
 * as the boxes' labels say (2P, 3P ...). A box's turn starts in state 1 (character), in Team in state 0
 * (team size). The pad keeps that fighter until a mode is chosen again on the MODE MENU. */
enum { JK_NONE, JK_SURVIVAL, JK_ARCADE, JK_TEAM, JK_VARIABLE, JK_DRAMATIC, JK_RDRAMATIC };
int freeplus_two_on_two(void);                  /* freeplus.c: FREE BATTLE+'s four boxes, which have their own joining */
int hooks_join_kind(void) {
    uint32_t mode = RB(0x08E75910u + 0x72);
    if (freeplus_two_on_two()) return JK_NONE;
    if (mode == 7) { uint32_t k = RB(SURVIVAL_CTX + 0x4F); return k == 4 || k == 5 ? JK_SURVIVAL : JK_NONE; }   /* Dramatic, Variable */
    if (mode != 16) return JK_NONE;
    switch (RB(SURVIVAL_CTX + 0x9F)) {
    case 1: return JK_ARCADE; case 2: return JK_TEAM; case 3: return JK_VARIABLE;
    case 4: return JK_DRAMATIC; case 5: return JK_RDRAMATIC; default: return JK_NONE;
    }
}
int dramatic_select(void) { return hooks_join_kind() != JK_NONE; }   /* (a select screen with joining) */
int hooks_join_first_state(void) { return hooks_join_kind() == JK_TEAM ? 0 : 1; }
static int8_t join_to[3] = { -1, -1, -1 };     /* the fighter pad k joined, or -1 */
/* "Pad k" here is the game's player slot k. The host pad feeding it (hooks_input_records), 0.332.0 (eight
 * pads, Dan 9 Dec): the pad that chose the mode on the MODE MENU (the starter, any of pads 1 - 8; pad 1
 * until one has) feeds the slot GAME OPTION's PLAYER SIDE names (0x08AD8FE4: 0 1P, 1 2P), the other slots
 * the other pads, lowest first, skipping the starter. "Slot" 3 is 2X DRAMATIC BATTLE's fourth fighter,
 * which has no slot of the game's: the next pad again. Pad 1 starting on the 1P side: slot k is host pad k,
 * as it always was; on the 2P side slot 1 is host pad 0 and slot 0 host pad 1 (slot 2 is host pad 2 either
 * way). Pad 8 starting on the 1P side: slot 0 is pad 8, slot 1 pad 1, slot 2 pad 2, the fourth pad 3. On
 * the MODE MENU itself every pad feeds the PLAYER SIDE slot (menu_pads below). */
static int chose;                               /* the host pad that chose the mode (0 - 7) */
int preview_on(void);                           /* preview.c: its pad comes in as pad 1 (preview_route) */
static int starter_now(void) { return preview_on() ? 0 : chose; }
#define starter starter_now()
int hooks_starter_pad(void) { return starter; }
static int8_t challenger_slot = -1, challenger_host = -1;   /* Arcade's challenger (arcade_challenger below) */
int freeplus_seat_host(int k);                  /* freeplus.c: FREE BATTLE+'s seats, by the order pads joined (10 Dec) */
int hooks_slot_host(int k) {
    int fs = freeplus_seat_host(k);
    if (fs != -2) return fs;
    int local = (int)RB(0x08AD8FE4);
    if (k == challenger_slot && challenger_host >= 0 && challenger_host != starter) return challenger_host;
    if (k == local) return starter;
    int n = k < local ? k : k - 1;              /* the slot's place among the others: 0, 1, 2 */
    for (int h = 0; h < HOST_PADS; h++) if (h != starter && n-- == 0) return h;
    return HOST_PADS - 1;
}
extern int rt_pads_forced;                      /* (padicons.c: --pads, tests) */
static int host_plugged(int h) {                /* (--p2 - --p4 for tests: pads 2 - 4; --pads: any of 1 - 8) */
    if (h < 4 && rt_human[h] >= 0) return rt_human[h];
    if (rt_pads_forced >= 0) return (rt_pads_forced >> h) & 1;
    return host_pad_connected(h);
}
int hooks_host_plugged(int h) { return h == 0 || h == starter || host_plugged(h); }   /* (as below, by host pad) */
/* whether someone can play slot k: its host pad is plugged in (host pad 0 always: it has the keyboard; the
   starter always: it chose the mode) */
int hooks_slot_plugged(int k) {
    int h = hooks_slot_host(k);
    if (h == 0 || h == starter) return 1;
    return host_plugged(h);
}

/* 2X DRAMATIC BATTLE (twox.c): the enemy pair, fighters 2 and 3, are the computer's until pad 3 or pad 4
 * presses Start during a fight with its PRIORITY (3P / 4P, EX. GAME) on PLAYER and the pad plugged in; that
 * pad then plays it until a mode is chosen again on the MODE MENU (Dan, 5 Dec). With COM the pad's Start
 * does nothing and the fighter stays the computer's. Pad 3 is the game's slot 2, as everywhere. Pad 4 (host
 * pad 3) has no slot of the game's: its buttons are turned into game bits here as a slot's are (the masks
 * 0x08804F50 reads them through) and playercfg.c reads them in slot 1's place for fighter 3, which keeps
 * player number 3 outside that read.
 * Pad 4 pauses too (Dan, 5 Dec): the game's pause knows three slots, so while pad 4 plays fighter 3 its
 * Start is handed to slot 2 for that frame (fed pad 4's buttons in place of pad 3's) and fighter 3's pause
 * check reads slot 2; the pause is then 3P's (GAME + 0x59 bit 4), titled 4P PAUSE (translations.c), and slot
 * 2 keeps reading pad 4 until it ends, so pad 4 has the pause menu. Its BUTTON CONFIG is P4 CONFIG: put in player 3's config place for
 * the pause, what was edited going back to P4 CONFIG at the end (pause_cfg below, for every pad since 0.332.0). */
int twox_on(void), twox_in_fight(void), twox_fourth_joined(void);
static int8_t twox_took[2];                     /* pad 3 has taken fighter 2, pad 4 fighter 3 */
static uint32_t pad4_held, pad4_new;            /* pad 4's game bits this frame, and those newly pressed */
static int pad4_pause;                          /* 2 pad 4 pressed Start this frame, 1 its pause is on, 0 none */
uint8_t *pcfg_block(int p);                     /* playercfg.c: P1 - P8 CONFIG */
#define GAME_HALT 0x08E75969u                   /* GAME + 0x59: who paused (a bit each slot) */
/* The pause's BUTTON CONFIG edits the pausing slot's config (the game's, by player number). P1 - P8 CONFIG
 * are the pads' (0.332.0), so while a slot fed by another pad is paused (the starter, the others in pad
 * order: hooks_slot_host; 2X's pad 4 in slot 2) that pad's config has the slot's place, and what was
 * edited goes back to the pad when the pause ends. Nothing moves when the slot is its own pad's. */
static struct { int on, slot, pad; uint8_t keep[20]; } pause_cfg;
static void pause_cfg_frame(int net) {
    uint32_t halt = net ? 0 : RB(GAME_HALT) & 7;
    if (pause_cfg.on && !(halt & (1u << pause_cfg.slot))) {      /* the pause is over */
        memcpy(pcfg_block(pause_cfg.pad), pcfg_block(pause_cfg.slot), 20);
        memcpy(pcfg_block(pause_cfg.slot), pause_cfg.keep, 20);
        pause_cfg.on = 0;
    }
    if (pause_cfg.on || !halt) return;
    int k = halt & 1 ? 0 : halt & 2 ? 1 : 2;
    int h = k == 2 && pad4_pause ? hooks_slot_host(3) : hooks_slot_host(k);
    if (h == k) return;
    memcpy(pause_cfg.keep, pcfg_block(k), 20);
    memcpy(pcfg_block(k), pcfg_block(h), 20);
    pause_cfg.on = 1; pause_cfg.slot = k; pause_cfg.pad = h;
    rt_log("pause: pad %d's config in player %d's place for the pause", h + 1, k + 1);
}
/* translations.c, the pause's title (0.335.0): the number of the pad that paused slot k, as P1 - P8 CONFIG
   and the pause's BUTTON CONFIG go by pads: PLAYER CONFIG's preview's pad (it plays as pad 1:
   preview_route), 2X's pad 4, or the slot's own pad (hooks_slot_host: the starter on its PLAYER SIDE) */
int hooks_pause_pad(int k) {
    int preview_player_pad(void), p = preview_player_pad();
    if (p >= 0) return p;
    if (k == 2 && pad4_pause) return hooks_slot_host(3);
    if (pause_cfg.on && pause_cfg.slot == k) return pause_cfg.pad;
    return k;
}
/* the configs as they live while the settings are written (pcfg_swap_hold): each back in its own place */
void hooks_pad4_pause_hold(int hold) {
    if (!pause_cfg.on) return;
    if (hold) { memcpy(pcfg_block(pause_cfg.pad), pcfg_block(pause_cfg.slot), 20); memcpy(pcfg_block(pause_cfg.slot), pause_cfg.keep, 20); }
    else { memcpy(pause_cfg.keep, pcfg_block(pause_cfg.slot), 20); memcpy(pcfg_block(pause_cfg.slot), pcfg_block(pause_cfg.pad), 20); }
}
#define BUTTON_MASKS 0x08A02DF4u                /* a slot's button n is held when the pad has a bit of mask n */
static uint32_t game_bits(uint32_t buttons) {
    uint32_t held = 0;
    for (int n = 0; n < 16; n++) if (buttons & RW(BUTTON_MASKS + 4u * (uint32_t)n)) held |= 1u << n;
    return held;
}
static int pad4_plugged(void) { return hooks_slot_plugged(3); }   /* (2X's fourth pad: host pad 3 unless the starter moved it) */
static int twox_pad_may(int n) { return n == 0 ? rt_join_in[2] && hooks_slot_plugged(2) : rt_join_in[3] && pad4_plugged(); }
/* fighter object f is 2X's fighter 3 played by pad 4 (playercfg.c) */
int hooks_pad4_fighter(uint32_t f) { return offline_now && f == FIGHTER(3) && pad_of[3] == 3; }
/* FREE BATTLE+ (freeplus.c) hands any of the four fighters to any of the four pads. Pads 1 - 3 on fighters
 * 0 - 2 go as everywhere (give_to: the fighter takes the pad's slot as its number). Pad 4 has no slot, and
 * 2X's fighter 3 keeps its number 3 (twox.c goes by it): those are read as 2X's fighter 3 under pad 4 is,
 * the pad's word and config put in place for the read only (playercfg.c asks here which pad). -1: none. */
int hooks_direct_pad(uint32_t f) {
    if (!offline_now || !freeplus_two_on_two()) return -1;
    for (int i = 0; i < N_FIGHTERS; i++) if (FIGHTER(i) == f) return pad_of[i] >= 0 && (pad_of[i] == 3 || i == 3) ? pad_of[i] : -1;
    return -1;
}
static int pad4_plays(void) {                   /* pad 4 plays one of the fighters */
    for (int i = 0; i < N_FIGHTERS; i++) if (pad_of[i] == 3) return offline_now;
    return 0;
}
int hooks_pad_plugged(int p) { return p == 3 ? pad4_plugged() : hooks_slot_plugged(p); }   /* pad 1 - 4 (0 - 3) can be played */
int hooks_pad_priority(int p) { return p >= 0 && p < 4 && rt_join_in[p]; }                  /* its PRIORITY is PLAYER */
uint32_t hooks_pad_host_buttons(int p) { int fs = freeplus_seat_host(p); return rt_pad_buttons[fs >= 0 ? fs : p == 3 ? 3 : hooks_slot_host(p)]; }   /* its buttons as the host has them (Start 0x8) */
int freeplus_fighter_pad(int i);                /* freeplus.c: the pad that plays fighter i there, -1 the computer */
void freeplus_pads_frame(int fight);
uint32_t hooks_pad4_held(void) { return pad4_held; }
uint32_t hooks_pad4_new(void) { return pad4_new; }
static int starter_box(void) {                  /* fighter 0 or 1: the one whose player started */
    uint32_t gp = RB(0x08E75910u + 0x35) & 7;
    return (gp & 1) ? 0 : 1;
}
/* the boxes that can be joined (fighter numbers), and which of them is pad 3's (or -1: any pad's) */
int hooks_join_boxes(int out[4], int *pad3_box) {
    int s = starter_box(), n = 0;
    *pad3_box = -1;
    switch (hooks_join_kind()) {
    case JK_SURVIVAL: case JK_ARCADE: case JK_TEAM: out[n++] = 1 - s; break;
    case JK_VARIABLE: case JK_DRAMATIC: out[n++] = 1 - s; out[n++] = 2; *pad3_box = 2; break;
    case JK_RDRAMATIC: out[n++] = 2; out[n++] = 3; *pad3_box = 3; break;
    default: break;
    }
    return n;
}
int hooks_join_box(int k) { return k >= 0 && k < 3 ? join_to[k] : -1; }
int hooks_join_target(int k) {                  /* the box pad k would join by pressing Start now, or -1 */
    uint32_t gp = RB(0x08E75910u + 0x35) & 7;
    if (k < 0 || k > 2 || (gp & (1u << k)) || join_to[k] >= 0) return -1;
    int box[4], p3, n = hooks_join_boxes(box, &p3), t = -1;
    for (int i = 0; i < n && t < 0; i++) {
        if (p3 >= 0 && (box[i] == p3) != (k == 2)) continue;   /* pad 3's box, or the others' */
        t = box[i];
    }
    if (t < 0) return -1;
    for (int j = 0; j < 3; j++) if (join_to[j] == t) return -1;
    return t;
}
static void give_to(int i, int j) {             /* fighter i is played by pad j */
    uint32_t F = FIGHTER(i);
    if (take[i].slot >= 0 && take[i].slot != j) give_back(i, 1);
    /* (recorded even when its number is already the pad's: Free Battle Variable's opponent is player 3 on
       the select screen, and offline the game reads slot 1 for any number but 0, so pad 3's word has to be
       put in its place: playercfg.c, for a fighter handed to pad 3) */
    if (take[i].slot < 0) {
        take[i].orig2 = (int8_t)RB(F + 2); take[i].slot = (int8_t)j;
        if (RB(F + 2) != (uint32_t)j) WB(F + 2, (uint32_t)j);
    }
    if (RB(F + 0x175) != 0) { WB(F + 0x175, 0); take[i].freed = 1; }
    pad_of[i] = (int8_t)j;
}
static int joinable_box(int i) {                /* fighter i's box can be joined with Start (hooks_join_boxes) */
    /* Free Battle: every box but the starter's, in every kind; also for the first frames of its select
       screen, before its kind (+ 0x9F) is written */
    if (RB(0x08E75910u + 0x72) == 16) return 1;
    int box[4], p3, n = hooks_join_boxes(box, &p3);
    for (int b = 0; b < n; b++) if (box[b] == i) return 1;
    return 0;
}
/* a pad joined with Start: the game's confirm sound (Dan, 9 Dec: on every JOIN), played from the text pass
   (selectscreen.c), where there is a Cpu to call the game with */
static int join_sound;
void f_0887C4CC(Cpu *c);                        /* sound effect: channel, id, 0xC0 */
void hooks_join_sound(Cpu *c) {
    if (!join_sound) return;
    join_sound = 0;
    uint32_t keep[32]; memcpy(keep, c->r, sizeof keep);
    c->r[4] = 0; c->r[5] = 0x39; c->r[6] = 0xC0; c->r[31] = 0x0888C5B0u; f_0887C4CC(c);
    memcpy(c->r, keep, sizeof keep);
}
/* Arcade's new challenger (0.335.0, Dan 10 Dec). In an Arcade fight against the computer, the game reads
 * Start on the computer's side's slot (side_pressed_start, 0x08834604: pad 1 for side 0, pad 2 for side 1)
 * and brings in HERE COMES A NEW CHALLENGER (0x08833C8C, 0x08833DDC); but the computer's fighter's pause
 * check (0x08828AF4) reads that same slot through its +775, and on the PSP, where that slot is never fed
 * offline, the two never met. With local pads the pause came first: the other pad's Start paused. Now:
 *   - in an Arcade fight only the player's fighter has a pause check (hooks_pause): the computer's slot's Start
 *     is the challenger's, and slot 3's (pad 3, which plays nothing there) no longer pauses as 3P;
 *   - any other plugged-in pad that plays no fighter (pad 3 - 8, or the one the starter moved out) pressing
 *     Start feeds the computer's side's slot from then on (hooks_slot_host), so its Start, still held next
 *     frame, comes in as the challenger and it plays that side; until a mode is chosen again.
 * Pad 1 starting with pad 2 challenging is the game's own path, unchanged. */
static int arcade_fight_cpu_side(void) {        /* the computer's side (its slot) in an Arcade fight, or -1 */
    if (!offline_now || RB(0x08E75910u + 0x72) != 0 || RB(0x08E75910u + 2) == 1) return -1;
    uint32_t present = RB(0x08E75910u + 0x35) & 3;
    if (present != 1 && present != 2) return -1;
    for (int i = 0; i < 2; i++) {
        uint32_t F = FIGHTER(i);
        if (RB(F) == 1 && RB(F + 0x175) != 0 && pad_of[i] < 0) return (int)(RB(F + 337) & 1);
    }
    return -1;
}
static void arcade_challenger(void) {
    static uint32_t prev[HOST_PADS];
    int side = arcade_fight_cpu_side();
    for (int h = 0; h < HOST_PADS; h++) {
        uint32_t b = rt_pad_buttons[h], pressed = b & ~prev[h];
        prev[h] = b;
        if (side < 0 || !(pressed & 0x8u) || challenger_host == h) continue;
        int human = side ^ 1;
        if (h == hooks_slot_host(human) || h == hooks_slot_host(side)) continue;   /* (the player's pause; the slot's own pad) */
        if (h != 0 && !host_plugged(h)) continue;
        challenger_slot = (int8_t)side; challenger_host = (int8_t)h;
        rt_log("arcade: pad %d comes in as the challenger on side %d", h + 1, side + 1);
    }
}
static void apply_local_players(void) {
    static uint32_t prev[3];
    /* Start joins only on the select screen (0x08E75910 + 2 == 1) of the Survival / Free Battle Dramatic
       kinds; elsewhere the game has its own join (Arcade's new challenger, Dramatic Battle's 0x0883465C),
       and Start in a fight is the pause */
    int select_join = RB(0x08E75910u + 2) == 1 && dramatic_select();
    arcade_challenger();
    int free2 = freeplus_two_on_two();           /* (2X's rules with FREE BATTLE+'s own pads: below) */
    int twox = twox_on() && !free2;
    if (!twox) twox_took[0] = twox_took[1] = 0;
    if (free2) freeplus_pads_frame(twox_fourth_joined());   /* (either kind: 2X DRAMATIC's or 2XVARIABLE's fourth fighter in) */
    for (int k = 0; k < 3; k++) {
        uint32_t b = rt_pad_buttons[hooks_slot_host(k)];   /* (slot k's own pad: on the 2P side not host pad k) */
        if (k == 2 && twox && ((b & ~prev[k]) & 0x8u) && !twox_took[0] && twox_in_fight() && twox_pad_may(0)) {
            twox_took[0] = 1;
            WW(0x08E75BA0u + 0x2Cu * 2 + 12, 0); WW(0x08E75BA0u + 0x2Cu * 2 + 20, 0);   /* (that Start doesn't pause too) */
            rt_log("2x: pad 3 takes over fighter 3 (Start)");
        }
        if (((b & ~prev[k]) & 0x8u) && select_join) {
            int t = hooks_join_target(k);
            if (t >= 0 && RB(FIGHTER(t) + 4) == (uint32_t)hooks_join_first_state()) {   /* (only while that box has not chosen) */
                join_to[k] = (int8_t)t;
                join_sound = 1;
                rt_log("select: pad %d joined (Start), box %d", k + 1, t);
            }
        }
        prev[k] = b;
    }
    { static uint32_t prev4;
      uint32_t b = rt_pad_buttons[hooks_slot_host(3)];
      if (twox && ((b & ~prev4) & 0x8u) && !twox_took[1] && twox_in_fight() && twox_pad_may(1)) {
          twox_took[1] = 1;
          rt_log("2x: pad 4 takes over fighter 4 (Start)");
      }
      prev4 = b; }
    uint32_t present = RB(0x08E75910u + 0x35) & 7;
    for (int i = 0; i < N_FIGHTERS; i++) pad_of[i] = -1;
    if (!present) { for (int i = 0; i < N_FIGHTERS; i++) take[i].slot = -1, take[i].freed = 0; return; }   /* attract demo */
    for (int k = 0; k < 3; k++) if (join_to[k] >= 0) present |= 1u << k;
    int free_pads[3], nfree = 0;
    for (int k = 0; k < 3; k++) if (!(present & (1u << k))) free_pads[nfree++] = k;
    int owned = 0, next = 0;
    for (int i = 0; i < N_FIGHTERS; i++) {
        uint32_t F = FIGHTER(i);
        if (take[i].slot >= 0 && RB(F + 2) != (uint32_t)take[i].slot) { take[i].slot = -1; take[i].freed = 0; }   /* set up afresh */
        if (RB(F) != 1) { take[i].slot = -1; take[i].freed = 0; continue; }
        int joined = -1;
        for (int k = 0; k < 3; k++) if (join_to[k] == i) joined = k;
        if (joined >= 0) { owned |= 1 << joined; give_to(i, joined); continue; }
        if (free2) {                                /* FREE BATTLE+: the pad its box has, whatever the fighter */
            int p = freeplus_fighter_pad(i);
            if (p < 0) { if (take[i].slot >= 0 || take[i].freed) give_back(i, 1); continue; }
            if (p == 3 || i == 3) {                 /* read in place (hooks_direct_pad): its number stays */
                if (take[i].slot >= 0) give_back(i, 0);
                if (RB(F + 0x175) != 0) { WB(F + 0x175, 0); take[i].freed = 1; }
                pad_of[i] = (int8_t)p;
            } else give_to(i, p);
            continue;
        }
        if (twox && i >= 2) {                       /* 2X's enemy pair: only by Start (above) */
            int human = twox_took[i - 2] && twox_pad_may(i - 2);
            if (i == 2) { if (human) give_to(2, 2); else if (take[2].slot >= 0 || take[2].freed) give_back(2, 1); continue; }
            if (human) { if (RB(F + 0x175) != 0) { WB(F + 0x175, 0); take[3].freed = 1; } pad_of[3] = 3; }
            else if (take[3].freed) { if (RB(F + 0x175) == 0) WB(F + 0x175, 1); take[3].freed = 0; }
            continue;
        }
        int k = take[i].slot >= 0 ? take[i].orig2 : (int8_t)RB(F + 2);   /* the player number the game gave it */
        if (k >= 0 && k < 3 && (present & (1u << k)) && join_to[k] < 0 && !(owned & (1 << k))) {
            owned |= 1 << k; pad_of[i] = (int8_t)k;
            if (take[i].slot >= 0 || take[i].freed) give_back(i, 0);   /* (its player plays it now) */
            continue;
        }
        if (next >= nfree) { if (take[i].slot >= 0 || take[i].freed) give_back(i, 1); continue; }
        int j = free_pads[next++];
        /* a box a pad can join with Start (every Free Battle kind, Survival's partner) is the computer's
           until one does: PRIORITY is for fighters no pad could otherwise play (issue #17: with 2P PLAYER,
           Free Battle had no computer opponent while pad 2 was plugged in). The pad is still used up, so
           the fighters after it get the same pads as before. */
        if (joinable_box(i)) { if (take[i].slot >= 0 || take[i].freed) give_back(i, 1); continue; }
        int human = rt_join_in[j] && hooks_slot_plugged(j);
        if (!human) { if (take[i].slot >= 0 || take[i].freed) give_back(i, 1); continue; }
        give_to(i, j);
    }
}

/* A player joins on a select screen (Start pressed): 0x0883465C sets the player up (a2 = its object)
 * and adds it to the players present (0x08E75910 + 0x35). Whose cursor moves is +0x338 of the
 * object, which the select screen only sets when it starts, so on the PSP a late joiner (always the
 * other side, which a PSP never had) was frozen. Switch it on, except in Dramatic Battle (mode 8) and
 * Variable Battle (15), where the cursors take turns. */
int hooks_player_joins(Cpu *c, uint32_t a0, int after) {
    (void)a0;
    static uint32_t obj;
    if (!after) { obj = c->r[6]; return 0; }
    uint32_t mode = RB(0x08E75910u + 0x72);
    if (mode != 8 && mode != 15 && RW(obj + 0x338) == 0) {
        WW(obj + 0x338, 1);
        rt_log("select: player %u joined, cursor switched on", RB(obj + 0x151) + 1);
    }
    return 0;
}

/* A player who is not playing presses Start (0x08833DDC, a0 = 0x08E75910, a1 = 0x092E1228, a2 = its
 * fighter, +0x19C the request): on a select screen the game lets it join (0x0883465C), in a fight it
 * comes in as a new challenger. Not in R.DRAMATIC BATTLE from the MODE MENU (mode 17): whoever started
 * it plays it, and the others play only through PRIORITY (EX. SETTING, docs/PLAYERS.md). Their Start
 * pauses the fight instead (f_08828AF4). (a1 + 6 or + 0x46 set: the continue path, left alone.) */
#define MODE_RDRAMATIC 17
int hooks_player_presses_start(Cpu *c, uint32_t a0, int after) {
    (void)a0;
    if (after) return 0;
    uint32_t pl = c->r[5], f = c->r[6];
    if (RB(0x08E75910u + 0x72) == MODE_RDRAMATIC && !(RB(pl + 6) | RB(pl + 0x46))) {
        WB(f + 0x19C, 0);
        return 1;
    }
    return 0;
}

/* The MODE MENU (and its EX. MODE MENU page): any pad, 1 - 8, presses Start, moves, confirms and cancels
 * (Dan, 9 Dec). Every pad's buttons go to the PLAYER SIDE slot, so the game sees one player (the one who
 * chooses plays the PLAYER SIDE side), and the pad that pressed Cross or Circle (the game's confirm,
 * 0x8080) last is kept: if the press chose a mode (hooks_mode_chosen), that pad is the starter. The
 * running state (padicons.c) and the Press Start screen (bootmenu.c) say each frame that it is on. */
static uint64_t menu_seen = ~0ull;
static int confirm_pad = -1;                    /* the pad that pressed confirm last (-1 none) */
static uint64_t confirm_at;                     /* and when (the dispatch comes a frame or two after the press) */
void hooks_menu_frame(void) { menu_seen = rt_vblank_count(); }
static int menu_on(void) { return menu_seen != ~0ull && rt_vblank_count() - menu_seen <= 1; }
#define GAME_CONFIRM 0x8080u
/* The menus a mode's tile opens (ENTRY, OPTION MODE and its pages, SCORE RANKING, NETWORK, EDIT MODE): any
   connected pad moves, confirms and backs out there, as on the MODE MENU (Dan, 11 Dec; before, only the pad
   that chose the tile and the next one, the two slots those menus read). Not while a PREVIEW's fight is on:
   its pads play. */
int preview_on(void);
static int menu_mode(void) {
    uint32_t m = RB(0x08E75910u + 0x72);
    return (m == 4 || m == 5 || m == 11 || m == 12 || m == 14) && !preview_on();
}
static uint32_t menu_pads(Cpu *c, uint32_t pad1) {
    static uint32_t prev[HOST_PADS];
    uint32_t all = pad1;
    for (int h = 0; h < HOST_PADS; h++) {
        uint32_t b = pad1;
        if (h > 0) {
            b = 0;
            if (rt_pad_buttons[h]) { c->r[4] = rt_pad_buttons[h]; c->r[31] = 0x088052F4; f_088E3660(c); b = c->r[2]; }
            all |= b;
        }
        if (game_bits(b) & ~game_bits(prev[h]) & GAME_CONFIRM) { confirm_pad = h; confirm_at = rt_vblank_count(); }   /* (b is in PSP bits here: the game's bits by its button masks) */
        prev[h] = b;
    }
    return all;
}

/* Every frame the game fills three input records {slot, present, buttons} at 0x08E75C28 and hands
 * each to the per-player input processor (state at 0x08E75BA0 + 0x2C * slot). On a PSP only the
 * slot named by the byte at 0x08AD8FE4 gets the local pad; the others come over the wireless link.
 * Offline, we feed local pads 2 and 3 into the other slots, through the same button-config remap
 * (0x088E3660) that player 1's buttons went through. */
int hooks_input_records(Cpu *c, uint32_t a0, int after) {
    (void)a0;
    if (after) return 0;
    uint32_t ra = c->r[31];
    c->r[31] = 0x088050BC; f_088D7F18(c);
    int net = c->r[2] != 0;
    offline_now = !net;
    if (!net) {
        c->r[31] = 0x088050CC; f_088E3550(c);
        if (c->r[2] != 0) { c->r[31] = ra; return 1; }
    }
    const uint32_t rec = 0x08E75C28, state = 0x08E75BA0;
    uint32_t local = RB(0x08AD8FE4), pad = RW(0x08AD8FE0);
    { static uint32_t prev4;                    /* pad 4's pause (2X): see twox_took above */
      uint32_t b4 = net ? 0 : rt_pad_buttons[hooks_slot_host(3)];
      if (pad4_pause == 2) {                    /* last frame's Start: paused (3P's bit), or not after all */
          if (RB(GAME_HALT) & 4) { pad4_pause = 1; rt_log("2x: pad 4 paused"); }
          else pad4_pause = 0;
      } else if (pad4_pause == 1 && !(RB(GAME_HALT) & 4)) pad4_pause = 0;   /* the pause is over */
      if (!pad4_pause && ((b4 & ~prev4) & 0x8u) && !RB(GAME_HALT) && pad4_plays()) pad4_pause = 2;
      prev4 = b4; }
    pause_cfg_frame(net);
    int menu = !net && (menu_on() || menu_mode());
    for (uint32_t k = 0; k < 3; k++) {
        uint32_t b = 0;
        if (menu) { if (k == local) b = menu_pads(c, pad); }   /* the MODE MENU: every pad, as the PLAYER SIDE slot */
        else if (k == local && (net || starter == 0)) b = pad;
        else if (k == 2 && pad4_pause && !net) {   /* (pad 4's pause: slot 2 is pad 4's) */
            c->r[4] = rt_pad_buttons[hooks_slot_host(3)]; c->r[31] = 0x088052F4; f_088E3660(c);
            b = c->r[2];
        }
        else if (!net && (k == local || (int)k < rt_local_players)) {
            int other = hooks_slot_host((int)k);                /* the starter, or the next local pad */
            if (other == 0) b = pad;
            else if (rt_pad_buttons[other]) {
                c->r[4] = rt_pad_buttons[other]; c->r[31] = 0x088052F4; f_088E3660(c);
                b = c->r[2];
            }
        }
        WH(rec + 8 * k, k); WH(rec + 8 * k + 2, 1); WW(rec + 8 * k + 4, b);
        c->r[4] = state + 0x2C * k; c->r[5] = rec + 8 * k;
        c->r[31] = 0x08805118; f_08804F50(c);
    }
    { uint32_t held = !net && rt_local_players >= 3 ? game_bits(rt_pad_buttons[hooks_slot_host(3)]) : 0;   /* pad 4 (2X) */
      pad4_new = held & ~pad4_held; pad4_held = held; }
    if (!net) apply_local_players();
    c->r[31] = ra;
    return 1;
}

/* The next battle is set up (0x0882E380, a0 = game state 0x08E75910). +0x39 has a bit for each player
 * who finished choosing; only the one who finishes second sets it (0x088954E0), so with two players
 * present (+0x35) both are marked here. In Arcade (mode 0) the PSP then always takes the opponent from
 * the Arcade ladder (0x0882FEB8 writes its character +0x152, +0x173, +0x182, +0x56): the challenger
 * path was cut. With two humans, each fighter keeps its own choice. Other modes have a two-player path
 * of their own; Dramatic and Variable Battle (8, 15) manage these bits themselves. */
void twox_battle_setup(Cpu *c, uint32_t g, uint32_t b);   /* twox.c */
int hooks_battle_setup(Cpu *c, uint32_t gs, int after) {
    (void)c;
    static const uint32_t keep_off[1] = { 0x152 };
    static uint8_t keep[2][1];
    static int two;
    static uint32_t mode;
    if (!after) {
        mode = RB(gs + 0x72);
        two = (RB(gs + 0x35) & 3) == 3 && mode != 8 && mode != 15;
        if (two && (RB(gs + 0x39) & 3) != 3) WB(gs + 0x39, RB(gs + 0x39) | 3);
        for (int k = 0; k < 2; k++) for (int i = 0; i < 1; i++) keep[k][i] = (uint8_t)RB(FIGHTER(k) + keep_off[i]);
        return 0;
    }
    twox_battle_setup(c, gs, SURVIVAL_CTX);   /* 2X: R.DRAMATIC's enemy pair (twox.c; the battle record) */
    if (two && mode == 0) {
        for (int k = 0; k < 2; k++) for (int i = 0; i < 1; i++) WB(FIGHTER(k) + keep_off[i], keep[k][i]);
        rt_log("arcade: player against player (characters %u and %u)", keep[0][0], keep[1][0]);
    }
    return 0;
}

/* MODE MENU: a mode was chosen (around 0x0888CD94, src/core/task/mode_menu.c): players 2 and 3 have to
   press Start again to join */
int hooks_mode_chosen(Cpu *c, uint32_t a0, int after) {
    (void)a0;
    if (!after) {
        memset(join_to, -1, sizeof join_to); twox_took[0] = twox_took[1] = 0;
        challenger_slot = challenger_host = -1;
        if ((int32_t)c->r[6] >= 0) {            /* (a mode chosen, not a cancel): who chose it */
            int was = chose;
            chose = confirm_pad >= 0 && rt_vblank_count() - confirm_at <= 4 ? confirm_pad : 0;
            confirm_pad = -1;
            if (chose != was || chose) rt_log("mode menu: pad %d chose the mode: it plays the PLAYER SIDE side", chose + 1);
        }
    }
    return 0;
}

/* Pause (0x08828AF4, decompiled in src/core/task/fight.c, which runs this around it: SFA_FUNC_WRAPPED;
 * a0 = the game, a1 = a fighter on screen, once a frame for each). It takes the check over and runs it
 * (inner_f_08828AF4) once or more, from different pads: Start pressed on
 * the slot in the fighter's +775 pauses, for that player (a0 + 0x59 = the player's bit). Offline, a fighter
 * a pad plays is paused from that pad; in the Variable modes the team (fighters 0 and 1) has one fighter
 * on screen, so its tagged-out teammate's pad can pause too. */
static int variable_mode(void) {
    uint32_t m = RB(0x08E75910u + 0x72);
    return m == 15 || (m == 7 && RB(SURVIVAL_CTX + 0x4F) == 5) || (m == 16 && RB(SURVIVAL_CTX + 0x9F) == 3);
}
void inner_f_08828AF4(Cpu *c);   /* the pause check as this run has it (decomp.h) */
static void pause_from(Cpu *c, uint32_t f, int pad) {
    int keep = (int8_t)RB(f + 775);
    WB(f + 775, (uint32_t)pad);
    inner_f_08828AF4(c);
    WB(f + 775, (uint32_t)keep);
}
int freeplus_tags(void);
int hooks_pause(Cpu *c, uint32_t a0, int after) {
    (void)a0;
    if (after) return 0;
    uint32_t game = c->r[4], f = c->r[5];
    uint32_t keep[3] = { c->r[4], c->r[5], c->r[6] };
    int pad = hooks_pad_of(f);
    { int cpu = arcade_fight_cpu_side();         /* Arcade: only the player's fighter pauses; the others' slots' Start is a challenger (arcade_challenger) */
      if (cpu >= 0 && pad < 0 && (RB(f + 0x175) != 0 || (int)(RB(f + 337) & 1) == cpu || (f != FIGHTER(0) && f != FIGHTER(1)))) return 1; }
    if (pad > 2) pad = pad4_pause == 2 ? 2 : -1;   /* (pad 4, 2X: its Start is in slot 2 this frame) */
    if (pad >= 0 && pad != (int8_t)RB(f + 775)) pause_from(c, f, pad); else inner_f_08828AF4(c);
    if (RB(game + 0x72) == MODE_RDRAMATIC && pad >= 0 && !RB(game + 0x59)) {   /* R.DRAMATIC: a pad playing no fighter pauses too */
        for (int k = 0; k < 3 && !RB(game + 0x59); k++) {
            int used = 0;
            for (int i = 0; i < N_FIGHTERS; i++) if (RB(FIGHTER(i)) == 1 && hooks_pad_of(FIGHTER(i)) == k) used = 1;
            if (!used) { c->r[4] = keep[0]; c->r[5] = keep[1]; c->r[6] = keep[2]; pause_from(c, f, k); }
        }
        c->r[4] = keep[0]; c->r[5] = keep[1]; c->r[6] = keep[2];
    }
    /* (FREE BATTLE+'s 2XVARIABLE BATTLE: the second pair's too, each of its two a person's: the pad whose
       fighter 4 stood by could not pause, Dan's videos 11 Dec) */
    int second_pair = freeplus_tags() && (f == FIGHTER(2) || f == FIGHTER(3));
    if (!variable_mode() || RB(game + 0x59) || (f != FIGHTER(0) && f != FIGHTER(1) && !second_pair)) return 1;
    uint32_t mate = f == FIGHTER(0) ? FIGHTER(1) : f == FIGHTER(1) ? FIGHTER(0) : f == FIGHTER(2) ? FIGHTER(3) : FIGHTER(2);
    int mp = hooks_pad_of(mate);
    /* (pad 4, or FREE BATTLE+'s 4P seat, playing the tagged-out mate: the game has three slots, so its Start
       reaches the check through slot 2 on the frame it is pressed, as above. Read as a slot of its own, the
       "fourth slot" was the input records' memory: a pause of nobody's, bit 3, that nothing could end
       (0.336.1, Dan's video: pad 3 as 4P beside pad 1 in FREE BATTLE+'s 2XVARIABLE BATTLE)) */
    if (mp > 2) mp = pad4_pause == 2 ? 2 : -1;
    if (mp < 0 || mp == pad) return 1;
    c->r[4] = keep[0]; c->r[5] = keep[1]; c->r[6] = keep[2];
    pause_from(c, f, mp);
    return 1;
}
