/* PREVIEW: a real fight shown from an OPTION MODE screen, and back to that screen (0.183.0: one helper
 * for both screens that have it).
 *   - SCREEN SETTING > PREVIEW (screensetting.c, with the shaders feature): to see the FILTER in use on,
 *     HUD and all. Both fighters are the computer's until a pad jumps in: SELECT on pad 1 plays the
 *     fighter on GAME OPTION's PLAYER SIDE, SELECT on pad 2 the other one; SELECT again hands it back.
 *     PRESS (SELECT) TO JOIN flashes above the gauges while nobody plays.
 *   - PLAYER CONFIG > PREVIEW (exsetting.c): to play test a pad's buttons. The pad that pressed Cross
 *     plays the fighter on PLAYER SIDE at once, with its own P1 - P4 CONFIG (L2 / R2 too); the other
 *     fighter is the computer's.
 * Two random fighters on a random stage, one round, then another such fight, and so on until the player
 * leaves. The game has no CPU-against-CPU mode, so it is Free Battle's ARCADE-MODE (mode 16, kind 1:
 * player 1 against the computer) with its two menus answered here and fighters handed to the computer:
 *   1. Cross asks; the next time task 0 waits for a frame (quitkey_task_wait, task.c) OPTION MODE is left
 *      as the title task leaves for the MODE MENU (sound stopped, screen and game state reset) and Free
 *      Battle is started as the MODE MENU's dispatch starts it (mode_menu.c: player 1 chose it; the
 *      battle task as task 2, task 0 restarted at the fight loop). Nothing is saved: the settings
 *      changed on the screen are kept by leaving it as usual later. The screen shown last stays up
 *      meanwhile (rt_hold_display, not paced: these frames run at full speed). The players present
 *      (GAME + 0x35) are kept, for coming back (below).
 *   2. Free Battle's kind menu (fight screen 0, step 1): ARCADE-MODE, as if chosen (BATTLE + 159 = 1,
 *      the menu's cursor at 0x08B01F34), and on (step 2).
 *   3. Its select (screen 1, the frame step 2: battle_select.c): each fighter's choice written as the
 *      select's own rows leave it (the character from the grid's boxes, 0x08A2B378, at random; a random
 *      ISM X / A / V, colours, NORMAL style), the stage drawn as the select's RANDOM draws it
 *      (0x08A2B3E6[rand & 63]: BATTLE + 0 / + 100), and both players marked done (GAME + 10 = 3): the
 *      select's own frame then ends it (the X-ISM characters, colours kept apart) and the fight starts.
 *   4. The fight (screen 2): a fighter nobody plays is the computer's (+0x175 = 1, +336 its slot or 0,
 *      each frame, over what the select set up). The player's fighter is on PLAYER SIDE (0.181.1): with
 *      2P, pad 1 plays the game's second slot (0x08AD8FE4, hooks.c), so Free Battle is chosen as the
 *      MODE MENU has it chosen from that slot (GAME + 0x35 = 2) and the select sets fighter 2 up for the
 *      player; pad 2 feeds the other slot (hooks.c), so it plays the other fighter. A pad jumping in gets
 *      its fighter as the select set the player's up (+373 / +336; for the other fighter, not the
 *      computer's, on its own slot) and all its buttons but SELECT; in the air (+73) a hand back waits
 *      for the landing (0.181.1), the pad's buttons cut meanwhile.
 *      While the preview runs the pads give the game nothing else (preview_pad, main.c) but START from
 *      pads 1 and 2 once the fight is up: it pauses, and the pause is the game's menu as in any fight
 *      (pausefilter.c): CONTINUE, BUTTON CONFIG, FILTER (with the shaders feature) and, in place of MODE
 *      MENU, the screen the preview came from (preview_return_name). Its question is the game's; YES
 *      leaves the fight for that screen (preview_back_to_mode_menu, around 0x088325DC) instead of the
 *      MODE MENU. Whoever paused has the menu, its BUTTON CONFIG and the FILTER screen; what they set is
 *      kept (a3mx.cfg, the system data as BUTTON CONFIG keeps it).
 *      PLAYER CONFIG's pad (preview_route): its buttons go to the game as pad 1's, the other pads give
 *      nothing, and its config is in the place the game reads for the slot it plays (playercfg.c,
 *      pcfg_swap_in) until the preview ends, edits from the pause's BUTTON CONFIG then going back to
 *      that pad's own config (pcfg_swap_out).
 *   5. The round's end (the KO or the time, once shown: the round's part GAME + 6 at 5, the winner's
 *      pose; or the fight's step leaving 3): the game's fade to black (as its fade task draws it:
 *      fade_step, 16 frames), the mode left as below, and straight into Free Battle again (1 - 4: a new
 *      pick), fading in from the black once it is up. Whoever had jumped in stays in.
 *   6. Leaving (the pause's YES): what leaving a mode does (0x088325DC, mode_menu.c: voices stopped, the
 *      battle task ended, the game state cleared, the screen black), the options copied into the game
 *      state again (0x088B8DFC, as the MODE MENU does on its way into OPTION MODE: GAME OPTION shows and
 *      edits that copy, 0.181.2), the players present back as OPTION MODE had them, the mode OPTION and
 *      "back from a mode" set (the MODE MENU later saves the settings as after any OPTION MODE visit),
 *      and task 0 straight to OPTION MODE as the MODE MENU starts it; on its menu's first frames straight
 *      into the screen the preview came from, without a sound (open_origin), its cursor on PREVIEW
 *      (preview_back), the picture lets go and the screen fades in from the black (16 frames), with
 *      OPTION MODE's music. No buttons are pressed for the player on the way: no menu sounds.
 * The fight saves nothing (Free Battle keeps no records). F2 / SELECT + START during it go back to the
 * MODE MENU as from any mode. */
#include "rt.h"
#include "host.h"
#include "ext_features.h"
#include "shader.h"
#include "preview.h"
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define CUR_TASK    0x08E75C40u
#define TASK0       0x08AD8FE8u
#define MODE_MENU   0x0888C268u
#define OPTION_TASK 0x088B5F48u
#define FIGHT_LOOP  0x088233ECu             /* task 0 while a mode fights (fight.c) */
#define BATTLE_TASK 0x08833B6Cu             /* task 2 (fight.c) */
#define GAME        0x08E75910u
#define BATTLE      0x092E1228u             /* +0 the stage */
#define FIGHTER(k)  (0x092E3EA0u + 0x498u * (uint32_t)(k))
#define BACK_FROM_MODE 0x0951CE54u          /* u16: a mode is returning to the MODE MENU (its auto-save of the settings) */
#define KIND_CURSOR 0x08B01F34u             /* s8: Free Battle's kind menu's cursor */
#define BGRID_BOXES 0x08A2B378u             /* s8 by row * 7 + column: the character, 0x40 + a random box's kind, < 0 none */
#define RANDOM_STAGES 0x08A2B3E6u           /* s8 by a random number & 0x3F: the select's RANDOM stage */
#define SIDE_LIST_0 0x09517A28u             /* the select's lists, player 1's (GAME + 53 = 1) then the other */
#define SIDE_LIST_1 0x09517A50u
#define MODE_OPTION 5
#define MODE_FREE   16
#define KIND_ARCADE 1
#define OPT         0x08E75912u             /* OPTION MODE's context: +0 state, +1 the menu's cursor, +6 in a submenu, +7 its row */
#define OPT_STATES  0x08A37A04u             /* OPTION MODE's states by OPT + 0 */
#define OPTION_MENU 0x088B6164u             /* the state of its menu */
#define SUB_TIMER   0x08B02E0Cu             /* +2 the held direction's repeat count */
#define ITEM_SCREEN 2                       /* the menu's SCREEN SETTING */
#define FADE_LEVEL  0x08E75B9Cu             /* float: the fade, 0 clear - 1 the full colour (fade.c) */
#define FADE_UPDATED 0x08E75B9Au            /* u16: set to 1 when the level changes */
#define FADE_WAIT   60                      /* frames the fade out may take, at most */
#define SHOW_WAIT   300                     /* frames the screen may take to open, at most */
#define ROUND_OVER  5                       /* the round's part (GAME + 6) to go on at: after the KO, before the pose */
#define OVER_WAIT   600                     /* frames of the KO's part before going on, at most */
#define PROMPT_Y    0xB8                    /* above the super gauges (where SCORE RANKING's PRESS TO EXIT was, 0.180.0) */
#define PROMPT_BLINK 20                     /* frames on, then off */
#define SELECT_W    0x20                    /* the SELECT symbol (font 6) and a gap */
#define CPU_FLAG    0x175                   /* a fighter's +373: played by the computer */
#define PAD_OF      336                     /* a fighter's +336: the pad playing it */
#define IN_AIR      73                      /* a fighter's +73: in the air */
#define LAND_WAIT   300                     /* frames a hand back waits for the fighter to land, at most */
#define LOCAL_SLOT  0x08AD8FE4u             /* u8: the game's slot pad 1 plays, 1 with PLAYER SIDE 2P (hooks.c) */
#define PAUSED      0x59                    /* GAME + 0x59: the players who paused (bits) */
#define N_JOIN      2                       /* pads 1 and 2 */
#define G_ROUNDS    76                      /* GAME + 76: ROUNDS (0: 1), from the options' + 0x3E (option_mode.c, options_to_game) */
#define G_SPEED     48                      /* GAME + 48: SPEED TURBO1 - 7 (1 - 7; 0: NORMAL / FREE), from + 0x43 */
#define G_FREE_SPEED 118                    /* GAME + 118: with SPEED 0, NORMAL / FREE1 / FREE2, from + 0x44 */

void f_0887C4CC(Cpu *c); void f_0880A6CC(Cpu *c); void f_0880A7F4(Cpu *c);
void f_08814320(Cpu *c); void f_0880A39C(Cpu *c); void f_08821FEC(Cpu *c); void f_088AC618(Cpu *c);
void f_08804A74(Cpu *c); void f_08813744(Cpu *c); void f_08805614(Cpu *c); void f_088054C8(Cpu *c);
void f_08823304(Cpu *c); void f_08822934(Cpu *c); void f_08809FC8(Cpu *c); void f_08805564(Cpu *c);
void f_08822BD8(Cpu *c); void f_0882E0D0(Cpu *c); void f_089E0B64(Cpu *c); void f_089E0BD8(Cpu *c);
void f_088B8078(Cpu *c);                    /* option_mode.c: a menu item's objects (item) */
void f_088B8DFC(Cpu *c);                    /* option_mode.c: the OPTION settings into the game state */
void rt_hold_display(int frames); void rt_hold_display_set(int frames);
void pcfg_swap_in(int pad, int slot); void pcfg_swap_out(void);   /* playercfg.c */
void exsetting_players_reopen(Cpu *c);      /* exsetting.c: PLAYER CONFIG, on PREVIEW */
int filterscreen_in_pause(void);
extern int quitkey_nosave;                  /* quitkey.c: F2 is leaving for the MODE MENU */
extern int pause_menu_yes;                  /* menu_screen.c: the pause's YES is leaving the mode */

enum { P_OFF, P_ASKED, P_FIGHT, P_FADE, P_BACK, P_SHOW, P_FADE_IN };
static int phase, origin, chosen, shown, fought, over, back;   /* back: the screen is to put its cursor on PREVIEW */
static int player_pad;                      /* PLAYER CONFIG: the pad that plays (0 - 3) */
static int faded, waited;                   /* the fade out was started; frames waited in this phase */
static int unfading;                        /* the next fight is up: fading in from the black (16 frames) */
static int side;                            /* pad 1's fighter: 0, or 1 with PLAYER SIDE 2P (0.181.1) */
static uint8_t present;                     /* GAME + 0x35 (the players present) as OPTION MODE had it (0.181.2) */
/* per pad 1 and 2: playing its fighter; SELECT asked to jump in / out (for the task); handed back in
   the air, waiting (frames) for the landing; its fighter's +373 / +336 to play it, as the select set
   them up (the player's) or as they are for a player (the other fighter: not the computer's, its slot) */
static int jumped[N_JOIN], to_player[N_JOIN], to_computer[N_JOIN], handing[N_JOIN], landing[N_JOIN];
static uint8_t play_cpu[N_JOIN], play_pad[N_JOIN], cpu_pad[N_JOIN];
static long cross_at[HOST_PADS] = { -100, -100, -100, -100, -100, -100, -100, -100 };   /* when each pad last pressed Cross (any screen) */
static long ended_at = -1000;               /* when the last preview ended (back on its screen) */
static unsigned held_confirm;               /* pads holding Cross or START (bit a pad) */
static int wait_release;                    /* a preview ended: Cross and START to be let go on every pad first */
#define COOL_DOWN   60                      /* frames after a preview before PREVIEW takes Cross again */
static unsigned blink;
static uint32_t words;                      /* guest memory: PRESS, TO JOIN, the return target's name */
static uint32_t seed = 0x9E3779B9u;         /* our own random numbers (xorshift): the game's are left alone */
static int pick(int n) { seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5; if (!seed) seed = 1; return n > 0 ? (int)(seed % (uint32_t)n) : 0; }
int preview_on(void) { return phase != P_OFF; }
int preview_origin(void) { return phase != P_OFF ? origin : -1; }
int preview_player_pad(void) { return phase != P_OFF && origin == PREVIEW_PLAYER_CONFIG ? player_pad : -1; }   /* (hooks.c: its pause title) */
int preview_back(int from) { if (!back || from != origin) return 0; back = 0; return 1; }
const char *preview_return_name(void) { return origin == PREVIEW_PLAYER_CONFIG ? "PLAYER CONFIG" : "SCREEN SETTING"; }
/* PREVIEW can be chosen: a second after the last preview ended, and with Cross and START let go on every
   pad (a Cross held from the pause's YES started the preview again at once: 0.183.0). Until then the row
   is greyed. */
int preview_ready(void) { return phase == P_OFF && (long)rt_vblank_count() - ended_at > COOL_DOWN && !wait_release; }
int preview_cross_pad(void) {               /* the pad that has just pressed Cross or START (the latest), or -1 */
    long now = (long)rt_vblank_count(); int best = -1;
    for (int i = 0; i < HOST_PADS; i++) if (now - cross_at[i] <= 2 && (best < 0 || cross_at[i] > cross_at[best])) best = i;
    return best;
}
static uint32_t fighter_of(int k) { return FIGHTER(k ? 1 - side : side); }   /* pad k's fighter */

static void call(Cpu *c, void (*f)(Cpu *), uint32_t a0) { c->r[4] = a0; c->r[31] = 0; f(c); }
static void keep_regs(Cpu *c, uint32_t keep[9]) { memcpy(keep, &c->r[4], 8 * sizeof *keep); keep[8] = c->r[31]; }
static void put_regs(Cpu *c, const uint32_t keep[9]) { memcpy(&c->r[4], keep, 8 * sizeof *keep); c->r[31] = keep[8]; }
static void text(Cpu *c, uint32_t s, int font, int x, int y, int colour) {
    uint32_t keep[9]; keep_regs(c, keep);
    c->r[4] = s; c->r[5] = (uint32_t)font; c->r[6] = (uint32_t)x; c->r[7] = (uint32_t)y; c->r[8] = (uint32_t)colour;
    f_0880A6CC(c);
    put_regs(c, keep);
}
static void select_symbol(Cpu *c, int x, int y) {
    uint32_t keep[9]; keep_regs(c, keep);
    c->r[4] = 0; c->r[5] = (uint32_t)x; c->r[6] = (uint32_t)y; f_0880A7F4(c);
    put_regs(c, keep);
}
static void sound(Cpu *c, int id) {
    uint32_t keep[9]; keep_regs(c, keep);
    c->r[4] = 0; c->r[5] = (uint32_t)id; c->r[6] = 0xC0; f_0887C4CC(c);
    put_regs(c, keep);
}

void preview_start(Cpu *c, int from, int pad) {
    if (!FEATURE(MENUS) || !preview_ready()) return;
    if (from == PREVIEW_SCREEN_SETTING && !FEATURE(SHADERS)) return;
    seed ^= (uint32_t)time(NULL) * 2654435761u ^ (uint32_t)rt_vblank_count() * 40503u;   /* a new pick each time */
    present = (uint8_t)RB(GAME + 0x35);
    origin = from; player_pad = pad >= 0 && pad < HOST_PADS ? pad : 0;
    phase = P_ASKED; unfading = 0;
    memset(jumped, 0, sizeof jumped); memset(to_player, 0, sizeof to_player); memset(to_computer, 0, sizeof to_computer);
    memset(handing, 0, sizeof handing);
    if (origin == PREVIEW_PLAYER_CONFIG) jumped[0] = 1;     /* the pad plays at once (as pad 1: preview_route) */
    sound(c, 0x39);
    if (origin == PREVIEW_PLAYER_CONFIG) rt_log("preview: PLAYER CONFIG, pad %d plays", player_pad + 1);
    else rt_log("preview: SCREEN SETTING, a fight with %s", filter_get(rt_filter >= 0 && rt_filter < filter_count() ? rt_filter : 0)->name);
}

/* main.c, each frame, before the pads are read (raw host bits): PLAYER CONFIG's pad gives its buttons as
   pad 1's, and the other pads nothing, while the preview runs */
void preview_route(uint32_t raw[HOST_PADS]) {
    if (phase == P_OFF || origin != PREVIEW_PLAYER_CONFIG) return;
    raw[0] = raw[player_pad];
    for (int i = 1; i < HOST_PADS; i++) raw[i] = 0;
}

/* main.c, each frame, each pad (PSP bits): while the preview runs the game gets nothing but START from
   pads 1 and 2 in the fight (it pauses: pausefilter.c), all the buttons of a pad that plays but SELECT
   (PLAYER CONFIG's: SELECT too, a button of the fight there), and while paused the buttons of pads 1
   and 2 (the menu reads whoever paused). SCREEN SETTING: SELECT, let go without a START while it was
   held (SELECT + START is the way back to the MODE MENU, main.c), has the pad jump in or hands its
   fighter back to the computer. Cross and START are noted on any screen, for PLAYER CONFIG > PREVIEW
   (whichever pad pressed one: preview_cross_pad). */
uint32_t preview_pad(int i, uint32_t raw) {
    static uint32_t prev[HOST_PADS];
    static int select_held[N_JOIN], select_spoilt[N_JOIN];
    if (i < 0 || i >= HOST_PADS) return raw;
    uint32_t now = raw & ~prev[i];
    prev[i] = raw;
    if (now & (PSP_CROSS | PSP_START)) cross_at[i] = (long)rt_vblank_count();
    if (raw & (PSP_CROSS | PSP_START)) held_confirm |= 1u << i; else held_confirm &= ~(1u << i);
    if (!held_confirm) wait_release = 0;
    if (phase == P_OFF) { if (i < N_JOIN) select_held[i] = 0; return raw; }
    if (i >= N_JOIN) return 0;
    int fight = phase == P_FIGHT && shown, paused = fight && (RB(GAME + PAUSED) || filterscreen_in_pause());
    if (origin == PREVIEW_SCREEN_SETTING) {                /* SELECT: on its release */
        if (raw & PSP_SELECT) {
            if (!select_held[i]) { select_held[i] = 1; select_spoilt[i] = 0; }
            if (raw & PSP_START) select_spoilt[i] = 1;
        } else if (select_held[i]) {
            select_held[i] = 0;
            if (!select_spoilt[i] && !paused && fight) { if (jumped[i] && !handing[i]) to_computer[i] = 1; else to_player[i] = 1; }
        }
    }
    if (!fight) return 0;
    uint32_t keep_select = origin == PREVIEW_PLAYER_CONFIG ? PSP_SELECT : 0;
    if (paused) return raw & ~(PSP_SELECT & ~keep_select);
    if (handing[i]) return 0;                              /* handed back, still landing: no more of its moves */
    if (jumped[i]) return raw & ~(PSP_SELECT & ~keep_select);
    return raw & PSP_START;
}

/* 1: out of OPTION MODE, into Free Battle (as the MODE MENU's dispatch starts it, mode_menu.c) */
static void start_fight(Cpu *c) {
    phase = P_FIGHT; chosen = shown = fought = over = 0;
    for (int k = 0; k < N_JOIN; k++) { to_player[k] = to_computer[k] = 0; if (handing[k]) jumped[k] = handing[k] = 0; }   /* handed back as the round ended: the computer's */
    side = RB(LOCAL_SLOT) ? 1 : 0;
    rt_hold_display(900);
    call(c, f_088B8DFC, 0);                                 /* GAME OPTION's settings into the game, as the MODE MENU puts them (0.181.2) */
    WB(GAME + G_ROUNDS, 0); WB(GAME + G_SPEED, 2); WB(GAME + G_FREE_SPEED, 0);   /* but 1 round, TURBO2 (0.183.0; GAME OPTION's own are put back on leaving) */
    call(c, f_08814320, 0);
    for (uint32_t off = 0; off <= 0x16; off += 2) WH(GAME + off, 0);
    call(c, f_0880A39C, GAME); call(c, f_08821FEC, 0); call(c, f_088AC618, 0); call(c, f_08804A74, 0); call(c, f_08813744, 0);
    call(c, f_08823304, 0); call(c, f_08822934, 0);
    WB(GAME + 50, 0); WB(GAME + 72, 0); WB(GAME + 0x88, 0); WB(GAME + 43, 0); WB(GAME + 42, 0); WB(GAME + 41, 0);
    WH(GAME + 22, 0); WH(BATTLE, 0);
    for (uint32_t off = 2; off <= 20; off += 2) WH(GAME + off, 0);
    WB(GAME + 0x5D, 0); WB(GAME + 92, 0); WB(BATTLE + 105, 0); WB(BATTLE + 155, 0); WB(GAME + 0x89, 0);
    call(c, f_0880A39C, 0);
    WB(GAME + 35, 0); WH(GAME + 0, 0); WB(GAME + 0xBF, 0); WB(BATTLE + 90, 0); WB(GAME + 0x34, 1);
    WB(FIGHTER(0) + 337, 0); WB(FIGHTER(1) + 337, 1);
    WB(GAME + 0x72, MODE_FREE); WB(GAME + 0x35, side ? 2 : 1); WB(GAME + 0x88, 1);   /* Free Battle, chosen by player 1 (from their slot) */
    c->r[4] = 2; c->r[5] = BATTLE_TASK; c->r[31] = 0; f_088054C8(c);
    call(c, f_08805614, FIGHT_LOOP);                       /* (does not come back) */
}

/* 3: the select's choices, for both fighters */
static int random_character(void) {
    int pick_from[64], n = 0;
    for (uint32_t k = 0; k < 49; k++) { int8_t b = (int8_t)RB(BGRID_BOXES + k); if (b >= 0 && b < 0x40 && n < 64) pick_from[n++] = b; }
    return n ? pick_from[pick(n)] : 0;
}
static void choose(void) {
    static const char *const isms[3] = { "X", "A", "V" };
    for (int k = 0; k < 2; k++) {
        uint32_t f = FIGHTER(k), list = k ? SIDE_LIST_1 : SIDE_LIST_0;
        int ch = random_character(), ism = pick(3) - 1, colour = pick(6);
        WB(f + 338, (uint32_t)ch); WB(f + 448, (uint32_t)ch);                          /* the character (and the last one) */
        WB(f + 386, (uint32_t)(int8_t)ism); WB(f + 450, (uint32_t)(int8_t)ism);         /* the ISM: -1 X, 0 A, 1 V */
        WB(f + 376, (uint32_t)colour); WB(f + 449, (uint32_t)colour);
        WB(f + 438, 0); WB(f + 428, 0); WB(f + 385, 0); WB(f + 431, 0); WB(f + 439, 0);   /* NORMAL, no extras */
        WB(f + 127, 0); WB(f + 81, 0); WB(f + 126, 0); WB(f + 429, 0);                    /* not an entry, not a random box */
        WH(f + 424, 0x197);                                                               /* every row done */
        uint32_t m = list + (uint32_t)(int32_t)(int8_t)RB(list + 1);
        WB(m + 3, (uint32_t)ch); WB(m + 6, (uint32_t)(int8_t)ism); WB(m + 15, 0); WB(m + 18, 0);
        rt_log("preview: fighter %d is character %d, %s-ISM, colours %d", k + 1, ch, isms[ism + 1], colour);
    }
    int stage = (int8_t)RB(RANDOM_STAGES + (uint32_t)pick(64));
    WH(BATTLE + 0, (uint32_t)stage); WH(BATTLE + 100, (uint32_t)stage); WH(BATTLE + 24, 0);
    WH(GAME + 10, 3);                                       /* both done: the select ends itself */
    rt_log("preview: stage %d", stage);
}

/* out of the fight (leaving a mode as 0x088325DC does) */
static void end_fight(Cpu *c) {
    rt_hold_display(900);
    call(c, f_08814320, 0);
    call(c, f_08809FC8, 0);
    call(c, f_08805564, 2);                                 /* the battle task */
    call(c, f_08822BD8, 0); call(c, f_0882E0D0, 0); call(c, f_0880A39C, 0); call(c, f_08821FEC, 0);
    c->r[4] = c->r[5] = c->r[6] = 0xFF000000u; c->r[31] = 0; f_089E0B64(c);
    call(c, f_08823304, 0); call(c, f_08822934, 0);
    for (uint32_t off = 0; off <= 0x16; off += 2) WH(GAME + off, 0);
    WH(BATTLE, 0); WB(GAME + 0x5D, 0); WB(GAME + 0x35, 0); WB(GAME + 0x88, 0); WB(GAME + 0x89, 0);
    call(c, f_0880A39C, 0);
}
/* 6: ... and into OPTION MODE, as the MODE MENU's dispatch starts it */
static void leave_fight(Cpu *c) {
    phase = P_BACK; back = 0; waited = 0;
    memset(jumped, 0, sizeof jumped); memset(handing, 0, sizeof handing);
    end_fight(c);
    pcfg_swap_out();                                        /* PLAYER CONFIG's pad: its config back where it lives */
    call(c, f_088B8DFC, 0);                                 /* and back for GAME OPTION, which shows and edits them there (0.181.2) */
    WB(GAME + 0x35, present);                               /* the players present back as they were (Free Battle's player 1, cleared on the way out) */
    WB(GAME + 0x72, MODE_OPTION); WH(BACK_FROM_MODE, 1);
    rt_log("preview: back to %s", preview_return_name());
    call(c, f_08805614, OPTION_TASK);                      /* (does not come back) */
}
/* 5: the round's end: the next fight, behind the black picture held up (leaving the mode as above, then
   into Free Battle again as from the MODE MENU), until the player leaves */
static void next_fight(Cpu *c) {
    rt_log("preview: the next fight");
    end_fight(c);
    unfading = 1;
    start_fight(c);                                         /* (does not come back) */
}

/* The pause's YES (the game's question on its last row, which reads the screen the preview came from:
   pausefilter.c) calls 0x088325DC, which leaves the mode for the MODE MENU (mode_menu.c, around it):
   in the preview, the screen it came from instead (6). F2 (quitkey.c, quitkey_nosave set) still goes
   to the MODE MENU; PLAYER CONFIG's pad's config goes back first. Outside the preview, the pause's YES
   fades the fight out to the MODE MENU (sysdata_pause_quit). */
void sysdata_pause_quit(void);              /* sysdata.c */
int preview_back_to_mode_menu(Cpu *c, uint32_t a0, int after) {
    (void)a0;
    if (!after && phase == P_OFF && pause_menu_yes && !quitkey_nosave && FEATURE(SAVES)) sysdata_pause_quit();
    if (after || phase == P_OFF) return 0;
    if (quitkey_nosave || RW(CUR_TASK) != TASK0 || !pause_menu_yes) {
        rt_log("preview: off (the MODE MENU)");
        pcfg_swap_out(); phase = P_OFF; ended_at = (long)rt_vblank_count(); wait_release = 1; rt_hold_display_set(0);
        return 0;
    }
    rt_log("preview: the pause's YES");
    pause_menu_yes = 0;                                     /* (leave_fight does not come back to clear it) */
    leave_fight(c);                                         /* (does not come back) */
    return 1;
}

/* The fade to black, a step a frame, as the game's fade task steps it (fade.c: the level 0 - 1 by 1/16,
   drawn as a full-screen black). Done here rather than by that task (0x0880AA74), which the fight loop
   then waits on for good. 1 once black. */
static int fade_step(Cpu *c) {
    float f;
    if (!faded) { faded = 1; c->r[4] = 0xFF000000u; c->r[31] = 0; f_089E0BD8(c); f = 0.0f; }
    else memcpy(&f, HOST(FADE_LEVEL), 4);
    f += 1.0f / 16;
    if (f > 1.0f) f = 1.0f;
    memcpy(HOST(FADE_LEVEL), &f, 4); WH(FADE_UPDATED, 1);
    return f >= 1.0f || ++waited > FADE_WAIT;
}
/* ... and back from black: 1 once clear */
static int unfade_step(void) {
    float f;
    memcpy(&f, HOST(FADE_LEVEL), 4);
    f -= 1.0f / 16;
    if (!(f > 0.0f)) f = 0.0f;
    memcpy(HOST(FADE_LEVEL), &f, 4); WH(FADE_UPDATED, 1);
    return f <= 0.0f;
}

/* SELECT's jump in / out for pad k, on its fighter */
static void jump(Cpu *c, int k) {
    uint32_t f = fighter_of(k);
    if (to_player[k] && handing[k]) { handing[k] = 0; rt_log("preview: pad %d stays in", k + 1); }
    else if (to_computer[k] && RB(f + IN_AIR)) { handing[k] = 1; landing[k] = 0; rt_log("preview: pad %d's fighter to the computer once landed", k + 1); }
    else {
        jumped[k] = to_player[k];
        rt_log(jumped[k] ? "preview: pad %d jumps in (fighter %d)" : "preview: pad %d's fighter %d back to the computer", k + 1, (k ? 1 - side : side) + 1);
    }
    sound(c, 0x39);
}

/* PRESS (SELECT) TO JOIN, in SCORE RANKING's small yellow font, flashing, above the gauges */
static void prompt(Cpu *c) {
    if (!words) {
        if (!(words = rt_alloc(0x40, 1, 4, "preview"))) return;
        strcpy((char *)HOST(words), "PRESS"); strcpy((char *)HOST(words + 0x10), "TO JOIN");
    }
    if ((++blink / PROMPT_BLINK) & 1) return;               /* flashing: on, off, ... */
    /* "PRESS " + the symbol + "TO JOIN", centred: as long as the language's words are (translations.c
       swaps them as they are drawn) */
    const char *translations_text_of(const char *english);
    int a = 8 * ((int)strlen(translations_text_of("PRESS")) + 1), b = 8 * (int)strlen(translations_text_of("TO JOIN"));
    int w = a + SELECT_W + b, x = 192 - w / 2;
    text(c, words, 1, x, PROMPT_Y, 0xB);
    select_symbol(c, x + a, PROMPT_Y);
    text(c, words + 0x10, 1, x + a + SELECT_W, PROMPT_Y, 0xB);
}

/* 2 - 4: each frame of the fight loop while the preview runs */
static void fight_frame(Cpu *c) {
    int screen = RH(GAME + 2), st = RH(GAME + 4);
    if (screen == 0 && st == 1) { WB(KIND_CURSOR, KIND_ARCADE); WB(BATTLE + 159, KIND_ARCADE); WH(GAME + 4, 2); }
    if (screen == 1 && st == 2 && RH(GAME + 6) >= 1 && !chosen) { choose(); chosen = 1; }
    if (screen != 2) return;
    if (!shown) {
        shown = 1; rt_hold_display_set(0);
        for (int k = 0; k < N_JOIN; k++) { uint32_t f = fighter_of(k); play_cpu[k] = (uint8_t)RB(f + CPU_FLAG); play_pad[k] = (uint8_t)RB(f + PAD_OF); cpu_pad[k] = play_pad[k]; }
        play_cpu[1] = 0; play_pad[1] = (uint8_t)(1 - side);  /* the other fighter, for pad 2: a player's, on its own slot */
        cpu_pad[0] = (uint8_t)(side ? play_pad[0] : 0);
    }
    if (unfading && unfade_step()) unfading = 0;           /* the next fight: in from the black */
    for (int k = 0; k < N_JOIN; k++) {
        uint32_t f = fighter_of(k);
        if ((to_player[k] || to_computer[k]) && phase == P_FIGHT) jump(c, k);
        to_player[k] = to_computer[k] = 0;
        if (handing[k] && (!RB(f + IN_AIR) || ++landing[k] > LAND_WAIT)) {   /* on the floor: the computer's now */
            handing[k] = jumped[k] = 0;
            rt_log("preview: pad %d's fighter landed, back to the computer", k + 1);
        }
        if (jumped[k]) { WB(f + CPU_FLAG, play_cpu[k]); WB(f + PAD_OF, play_pad[k]); }
        else { WB(f + CPU_FLAG, 1); WB(f + PAD_OF, cpu_pad[k]); }
    }
    /* the round: step 3 (screen 10), its own steps in GAME + 6: 2 - 3 the fighting, 4 the KO or the time,
       5 the winner's pose, 6 - 7 the round's end */
    int part = RH(GAME + 6);
    if (st == 3 && part >= 2 && part <= 3) fought = 1;
    if (phase == P_FIGHT && fought && (st != 3 || part >= ROUND_OVER || (part == 4 && ++over > OVER_WAIT))) {
        rt_log("preview: the round is over");
        phase = P_FADE; faded = 0; waited = 0;               /* fade out, then the next fight */
    }
    if (phase != P_FIGHT || origin != PREVIEW_SCREEN_SETTING || jumped[0] || jumped[1] || RB(GAME + PAUSED) || filterscreen_in_pause()) return;
    prompt(c);                                             /* (not while fading out, somebody playing, or paused) */
}

/* Into the screen the preview came from at once, as the menu's Cross on it does, without a sound; its
   cursor then on PREVIEW (preview_back). SCREEN SETTING (0x088B6164): the screen and its row cleared, in a
   submenu, the repeat count, the item's objects (its bar); the menu's cursor left on SCREEN SETTING, so
   EXIT comes back to it there. PLAYER CONFIG: exsetting.c's own. */
static void open_origin(Cpu *c) {
    if (origin == PREVIEW_PLAYER_CONFIG) { exsetting_players_reopen(c); return; }
    WB(OPT + 1, ITEM_SCREEN);
    call(c, f_0880A39C, 0);
    WB(OPT + 7, 0); WB(OPT + 6, 1); WB(SUB_TIMER + 2, 0x14);
    call(c, f_088B8078, ITEM_SCREEN);
}

/* quitkey_task_wait (task.c's frame wait): 1 if task 0 was restarted here. When it goes on to wait, the
   wait's own argument (a0: the frames) and the other registers are as they came. */
static int task_wait(Cpu *c);
int preview_task_wait(Cpu *c) {
    if (phase == P_OFF) return 0;
    uint32_t keep[9]; keep_regs(c, keep);
    int r = task_wait(c);
    if (!r) put_regs(c, keep);
    return r;
}
static int task_wait(Cpu *c) {
    if (phase == P_OFF || RW(CUR_TASK) != TASK0) return 0;
    uint32_t task = RW(TASK0 + 4);
    if (phase == P_ASKED) {
        if (task != OPTION_TASK) { phase = P_OFF; return 0; }
        if (origin == PREVIEW_PLAYER_CONFIG) pcfg_swap_in(player_pad, RB(LOCAL_SLOT) ? 1 : 0);   /* the pad's config where its slot's is read */
        start_fight(c);
        return 1;
    }
    if (task == MODE_MENU) {                                    /* the MODE MENU (F2 or SELECT + START), however it came */
        pcfg_swap_out(); phase = P_OFF; ended_at = (long)rt_vblank_count(); wait_release = 1; rt_hold_display_set(0);
        return 0;
    }
    if ((phase == P_FIGHT || phase == P_FADE) && task == FIGHT_LOOP) {
        fight_frame(c);
        if (phase == P_FADE && fade_step(c)) {                  /* the black picture stays up */
            rt_hold_display(900);
            next_fight(c);
            return 1;
        }
        return 0;
    }
    if (phase == P_BACK && task == OPTION_TASK) {               /* its menu up (and laid out): straight into the screen */
        rt_hold_display(30);
        if (RW(OPT_STATES + 4u * (uint32_t)(int32_t)(int8_t)RB(OPT)) == OPTION_MENU && !RB(OPT + 6) && ++waited >= 2) {
            open_origin(c);
            phase = P_SHOW; back = 1; waited = 0;
        }
        return 0;
    }
    if (phase == P_SHOW) {                                      /* until the screen takes input (it took back) */
        if (!back || ++waited > SHOW_WAIT) { phase = P_FADE_IN; back = 0; rt_hold_display_set(1); }
        else rt_hold_display(30);
        return 0;
    }
    if (phase == P_FADE_IN && unfade_step()) { phase = P_OFF; ended_at = (long)rt_vblank_count(); wait_release = 1; }   /* the screen fades in from the black */
    return 0;
}
