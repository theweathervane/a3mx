/* The select screen of the modes that don't run the character select's own table (screen.c): Free
 * Battle, Survival, Training, World Tour and the rest (fight.c's screen 1 hands them to 0x088A0664).
 * Up to four fighters take part (two players, and in some layouts the opponents FIGHTER_3 / FIGHTER_4);
 * BATTLE + 56 is the layout:
 *
 *   0  two players, each with a fighter      2  player 2 against two opponents
 *   1  player 1 against two opponents        3  two players against one opponent
 *
 * Its steps run by GAME + 4 from 0x08A2B5E4 (0 the start's own sub-steps by GAME + 6, 2 the frame,
 * 3 the end). This file has the step dispatch and the frame: each fighter's cursor from the table at
 * 0x08A2B7D8, the title, SPEED:, the stage, the entries' names, and moving on
 * once everyone has chosen. selectscreen.c wraps the SPEED: line (0x088A1548): WAIT on the boxes.
 */
#include "select.h"
#include "../frames.h"
#include "unlocks.h"   /* the Cheats and Unlocks extension's rows (0 without it) */

void rt_call_indirect(Cpu *c, uint32_t addr);

#define STEPS          0x08A2B5E4u   /* by GAME + 4 */
#define START_STEPS    0x08A2B5F4u   /* by GAME + 6 */
#define CURSOR_STEPS   0x08A2B7D8u   /* a fighter's cursor, by its + 4 */
#define COLOURS        0x08A2B608u   /* u16 by mode: the screen's text colour */
#define TEXT_COLOUR    0x08B02716u   /* u16: the colour now (low byte used) */
#define TITLES         0x08A2B630u   /* text by mode: the screen's title */
#define SPEED_LABEL    0x089FF444u   /* "SPEED:" */
#define SPEED_NAMES    0x08A2B688u   /* text by (speed - 1) × 2 + GAME + 124 bit 0 */
#define STAGE_LABEL    0x089FF44Cu   /* "STAGE:" */
#define STAGE_NAMES    0x08A2B428u   /* text by GAME + 193 (0 RANDOM, then the 38 stages) */
#define ENTRY_NAMES    0x08A2B698u   /* text by entry */
#define ENTRY_PLACES   0x08A2B6B0u   /* { x, y } (s32) by entry */
#define SAVED_ENTRIES  0x09519588u   /* six entries of 0x354 bytes (+0 in use) */
#define SIDE_LIST_0    0x09517A28u   /* per side, handed to the cursors (which one by GAME + 53) */
#define SIDE_LIST_1    0x09517A50u

#define B_LAYOUT       56     /* s16 */
#define B_FIGHT_STATE  79     /* s8 */
#define B_FREE_KIND    159    /* s8: Free Battle's kind (ARCADE-MODE, TEAM, VARIABLE, DRAMATIC, R.DRAMATIC ...) */

#define F_DRIVER       820    /* u32: which of the four fighters' pads moves this one's box (0 - 3) */
#define F_CURSOR_ON_W  824    /* u32 */
#define F_PLAYED       352    /* u32: cleared for both players in Survival's fights 4 and 5 */

#define MODE_TRAINING  2
#define MODE_6         6
#define MODE_SURVIVAL  7
#define MODE_13        13
#define MODE_EDIT      14
#define MODE_FREE      16
#define MODE_19        19

void f_0880A6CC(Cpu *c);   /* queues text (a0 text, a1, a2 x, a3 y, t0 font / colour): the entry */
void f_088D5E44(Cpu *c);   /* a network battle (fight.c) */
void f_088D7CE0(Cpu *c);   /* a network session that has started (mode 12 or 0x09523980 + 34, and + 42 = 1) */
void f_088E358C(Cpu *c);   /* the network lets the frame run */
void f_08837690(Cpu *c); void f_08887AFC(Cpu *c); void f_0880B6CC(Cpu *c); void f_08819144(Cpu *c);
void f_088D6378(Cpu *c);
void f_088E348C(Cpu *c);   /* (game, 1) */
void f_088A60F8(Cpu *c);   /* (fighter, which): its box and what it has chosen (below) */
void f_088A5600(Cpu *c);   /* (a, b, c): whose cursor runs, Free Battle */
void f_088A1790(Cpu *c);   /* (a, b, c): whose cursor runs, Survival */
void f_088A1750(Cpu *c);   /* (out a, out b): the two sides' cursor lists (0x09517A28 / A50), by GAME + 0x35 */
void f_088A5914(Cpu *c);   /* (a, b, c): whose cursor runs, modes 13 / 19 */
void f_088A1BA4(Cpu *c);   /* (a, b, c): three fighters' colours kept apart */
void f_088A06D8(Cpu *c); void f_088A1478(Cpu *c); void f_088A5B38(Cpu *c); void f_088A14B0(Cpu *c);
void f_088A1548(Cpu *c); void f_088A160C(Cpu *c); void f_088A167C(Cpu *c); void f_088A1AB8(Cpu *c);
void f_088A1D30(Cpu *c); void f_088A225C(Cpu *c); void f_088A1F38(Cpu *c); void f_088A1CE8(Cpu *c);
void f_088A1D08(Cpu *c); void f_088A1ED8(Cpu *c); void f_088A1828(Cpu *c);   /* below */

static int8_t mode_now(void) { return S8(GAME + G_MODE); }

/* ---- the steps ---- */

/* The screen's step (0x088A0664) and the start's sub-step (0x088A06A4), each from its table: (game,
   battle), with the handler left in a2 as the original leaves it. */
static void run_step(Cpu *c, gaddr table, uint32_t index) {
    gaddr fn = *W(table + index * 4u);
    ARG(0) = GAME; ARG(1) = BATTLE; ARG(2) = fn;
    rt_call_indirect(c, fn);
}
static void start_step(Cpu *c, gaddr g) {
    gaddr fn = *W(START_STEPS + *H(g + G_STEP) * 4u);
    ARG(2) = fn; ARG(3) = START_STEPS;   /* a0, a1 handed on as they came */
    rt_call_indirect(c, fn);
}

/* The frame step (0x088A13F8), while the network lets it run: the first frame sets the colour, the
   rest run the screen; then the object lists and the end of the frame. */
static void frame_step(Cpu *c, gaddr g, gaddr battle) {
    if (CALL0(f_088E358C) != 0) {
        CALL2(*H(g + G_STEP) == 0 ? f_088A1478 : f_088A5B38, g, battle);
        CALL0(f_08837690);
        CALL0(f_08887AFC);
    }
    CALL0(f_0880B6CC);
    CALL0(f_08819144);
}

/* The first frame (0x088A1478): the mode's text colour. */
static void first_frame(gaddr g) {
    *H(g + G_STEP) = (uint16_t)(*H(g + G_STEP) + 1);
    *H(TEXT_COLOUR) = *H(COLOURS + (uint32_t)(int32_t)S8(GAME + G_MODE) * 2u);
}

/* ---- the text ---- */

static uint32_t text(Cpu *c, gaddr t, uint32_t x, uint32_t y, uint32_t font) {
    return CALL5(f_0880A6CC, t, 3, x, y, font);
}

/* The title (0x088A14B0); outside modes 13 and 19 its entry's + 3 is 6. */
static void title(Cpu *c, gaddr g) {
    uint32_t mode = (uint16_t)(int32_t)S8(g + G_MODE);
    gaddr e = text(c, *W(TITLES + mode * 4u), 0x58, 6, *H(TEXT_COLOUR) & 0xFF);
    if (mode != MODE_13 && mode != MODE_19) *B(e + 3) = 6;
}

/* SPEED: and the speed (0x088A1548), when there is one and not in EDIT. Wrapped by selectscreen.c. */
static void speed_line(Cpu *c, gaddr g) {
    uint32_t speed = (uint16_t)(int32_t)S8(g + G_SPEED_BASE);
    if (speed == 0 || S8(g + G_MODE) == MODE_EDIT) return;
    text(c, SPEED_LABEL, 0x78, 0xC2, *H(TEXT_COLOUR) & 0xFF);
    uint32_t k = (uint16_t)((uint16_t)((uint16_t)(speed - 1) * 2) + (*B(g + 124) & 1));
    text(c, *W(SPEED_NAMES + k * 4u), 0xC0, 0xC2, *H(TEXT_COLOUR) & 0xFF);
}

/* The stage chosen (0x088A160C), unless GAME + 195 hides it. */
static void stage_line(Cpu *c, gaddr g) {
    if (S8(g + 195) != 0) return;
    text(c, STAGE_LABEL, 0x72, 0xD2, 3);
    text(c, *W(STAGE_NAMES + (uint32_t)(int32_t)S8(g + 193) * 4u), 0xBA, 0xD2, 3);
}

/* Whether the mode shows the entries' names (0x088A06D8): not World Tour, EDIT, modes 13 / 19,
   Survival's fights 4 / 5, or Free Battle's kinds 3 / 4. */
static int names_shown(void) {
    int8_t mode = mode_now();
    int8_t state = S8(BATTLE + B_FIGHT_STATE), kind = S8(BATTLE + B_FREE_KIND);
    if (mode == MODE_WORLD_TOUR || mode == MODE_EDIT || mode == MODE_13 || mode == MODE_19) return 0;
    if (mode == MODE_SURVIVAL && (state == 4 || state == 5)) return 0;
    if (mode == MODE_FREE && (kind == 4 || kind == 3)) return 0;
    return 1;
}

/* The entries' names (0x088A167C), offline. */
static void entry_names(Cpu *c) {
    if (CALL0(f_088D5E44) != 0) return;
    for (uint32_t k = 0; k < 6; k++) {
        if (S8(SAVED_ENTRIES + k * 0x354u) == 0) continue;
        if (CALL0(f_088A06D8) == 0) continue;
        gaddr place = ENTRY_PLACES + k * 8u;
        CALL5(f_0880A6CC, *W(ENTRY_NAMES + k * 4u), 0, (uint32_t)(int16_t)*W(place),
              (uint32_t)(int16_t)*W(place + 4), 9);
    }
}

/* ---- who has chosen ---- */

/* The players expected to be done (0x088A1D30, a0 the game, a1 the battle), as GAME + 10 bits: World
   Tour, EDIT and Survival's early fights the players who fight or chose; Survival's fights 4 / 5
   both (3); mode 6 1 or 3; otherwise by the layout (0 → 3, 1 → 0xD, 2 → 0xE, 3 → 7). Another layout
   returns nothing: -1, and the caller keeps v0 as it was. */
static int32_t expected_done(Cpu *c, gaddr g, gaddr battle) {
    int8_t mode = S8(g + G_MODE);
    uint32_t players = (uint32_t)((int32_t)S8(g + G_FIGHTS) | (int32_t)S8(g + G_CHOSE)) & 0xFFFF;
    if (mode == MODE_WORLD_TOUR || mode == MODE_EDIT) return (int32_t)players;
    if (mode == MODE_SURVIVAL) {
        int8_t state = S8(battle + B_FIGHT_STATE);
        return state == 4 || state == 5 ? 3 : (int32_t)players;
    }
    if (mode == MODE_6) {
        if (CALL0(f_088D7CE0) != 0 &&
            (S8(GAME + G_FIGHTS) | S8(GAME + G_CHOSE) | S8(GAME + G_PRESENT)) == 1) return 1;
        return 3;
    }
    switch (S16(battle + B_LAYOUT)) {
    case 0: return 3;
    case 1: return 0xD;
    case 2: return 0xE;
    case 3: return 7;
    default: return -1;
    }
}

/* A network battle's player whose choice ran out of time (0x088A21C4): its bit expected, and its timer
   down to 0. (An unknown layout leaves v0 at 1, from 0x088D5E44.) */
static int network_time_out(Cpu *c, gaddr me) {
    if (CALL0(f_088D5E44) == 0) return 0;
    uint32_t bit = 1u << (S8(me + F_SLOT) & 31);
    uint32_t expected = CALL2(f_088A1D30, GAME, BATTLE);
    if ((bit & expected) == 0) return 0;
    int16_t t = (int16_t)(S16(me + F_TIMER) - 1);
    *H(me + F_TIMER) = (uint16_t)t;
    return t == 0;
}

/* ---- the cursors ---- */

/* A fighter's cursor (0x088A225C) while it runs: its state's handler from CURSOR_STEPS with (fighter,
   other, list, list); the original drops a3 (`first`) and passes the list twice. */
static void fighter_cursor(Cpu *c, gaddr me, gaddr other, gaddr list) {
    if (*W(me + F_CURSOR_ON_W) == 0) {
        ARG(0) = list; ARG(2) = me; ARG(3) = list; c->r[8] = 0;
        return;
    }
    gaddr fn = *W(CURSOR_STEPS + *B(me + F_STATE) * 4u);
    ARG(0) = me; ARG(1) = other; ARG(2) = list; ARG(3) = list; c->r[8] = fn;
    rt_call_indirect(c, fn);
}

/* Who chooses now in Training (0x088A1828): the other player once this one is done (GAME + 10), or
   when the other's or this one's parts (0x197) are done; otherwise this one, with GAME + 197 = 0x80. */
static void training_turn(gaddr a, gaddr b) {
    uint32_t bit = 1u << (S8(a + F_SLOT) & 31);
    if (*H(GAME + G_DONE) & bit) { *W(b + F_CURSOR_ON_W) = 1; *W(a + F_CURSOR_ON_W) = 0; return; }
    if ((S16(b + F_DONE) & 0x197) == 0x197) { *W(b + F_CURSOR_ON_W) = 0; *W(a + F_CURSOR_ON_W) = 1; return; }
    if ((S16(a + F_DONE) & 0x197) == 0x197) { *W(b + F_CURSOR_ON_W) = 1; *W(a + F_CURSOR_ON_W) = 0; return; }
    *B(GAME + 197) = 0x80;
    *W(b + F_CURSOR_ON_W) = 0;
    *W(a + F_CURSOR_ON_W) = 1;
}

/* Free Battle's turn among three fighters (0x088A5600, VARIABLE / DRAMATIC / R.DRAMATIC): exactly one
   of a, b, c gets its cursor. Written c, b, a, in that order, as the original does. */
static void cursor_on3(gaddr a, gaddr b, gaddr cc, int on_a, int on_b, int on_c) {
    *W(cc + F_CURSOR_ON_W) = (uint32_t)on_c;
    *W(b + F_CURSOR_ON_W) = (uint32_t)on_b;
    *W(a + F_CURSOR_ON_W) = (uint32_t)on_a;
}
static int parts_done(gaddr f) { return (S16(f + F_DONE) & 0x197) == 0x197; }

/* Free Battle's whose-turn (0x088A5600), by its kind (BATTLE + 159):
     ARCADE-MODE (1), TEAM (2): between a and b, as in Training (TEAM first asks 0x088A1750 for the two
       sides' lists, and drops the answer);
     VARIABLE (3), DRAMATIC (4): a, b or c (the opponent);
     R.DRAMATIC (5): the same, with the ties settled the other way. */
static void free_battle_turn(Cpu *c, gaddr a, gaddr b, gaddr cc) {
    int kind = S8(BATTLE + B_FREE_KIND);
    if ((uint32_t)(kind - 1) >= 5) return;
    uint16_t done = *H(GAME + G_DONE);
    switch (kind) {
    case 2:
        CALL2(f_088A1750, c->r[29] + 16, c->r[29] + 20);
        /* fall through */
    case 1:
        training_turn(a, b);
        return;
    case 3: case 4: {
        if (done & (1u << (S8(b + F_SLOT) & 31))) { cursor_on3(a, b, cc, 0, 0, 1); return; }
        if (done & (1u << (S8(a + F_SLOT) & 31))) { cursor_on3(a, b, cc, 0, 1, 0); return; }
        int16_t cf = S16(cc + F_DONE);
        if ((cf & 0x197) == 0x197) { cursor_on3(a, b, cc, 1, 0, 0); return; }
        int16_t bf = S16(b + F_DONE);
        if ((bf & 0x197) == 0x197) { cursor_on3(a, b, cc, 0, 0, 1); return; }
        int16_t af = S16(a + F_DONE);
        if ((af & 0x197) == 0x197) { cursor_on3(a, b, cc, 0, 1, 0); return; }
        if (bf & 1)                { cursor_on3(a, b, cc, 1, 0, 0); return; }
        if (af & 1)                { cursor_on3(a, b, cc, 0, 1, 0); return; }
        cursor_on3(a, b, cc, 1, 0, 0);
        return;
    }
    default: {                                   /* 5 */
        if (done & (1u << (S8(b + F_SLOT) & 31))) { cursor_on3(a, b, cc, 0, 0, 1); return; }
        if (done & (1u << (S8(a + F_SLOT) & 31))) { cursor_on3(a, b, cc, 0, 1, 0); return; }
        int16_t cf = S16(cc + F_DONE);
        if ((cf & 0x197) == 0x197) { cursor_on3(a, b, cc, 1, 0, 0); return; }
        int16_t bf = S16(b + F_DONE);
        if ((bf & 0x197) == 0x197) { cursor_on3(a, b, cc, 0, 0, 1); return; }
        if (cf & 1)                { cursor_on3(a, b, cc, 0, 1, 0); return; }
        if (bf & 1)                { cursor_on3(a, b, cc, 0, 0, 1); return; }
        if (parts_done(a))         { cursor_on3(a, b, cc, 0, 1, 0); return; }
        cursor_on3(a, b, cc, 1, 0, 0);
        return;
    }
    }
}

/* Whose cursors run this frame (0x088A1AB8), by mode. */
static void cursors_on(Cpu *c, gaddr a, gaddr b, gaddr third) {
    GuestFunc by_mode = NULL;
    switch (mode_now()) {
    case MODE_FREE:     by_mode = f_088A5600; break;
    case MODE_SURVIVAL: by_mode = f_088A1790; break;
    case MODE_TRAINING: CALL3(f_088A1828, a, b, third); return;
    case MODE_6:        *W(a + F_CURSOR_ON_W) = 1; *W(b + F_CURSOR_ON_W) = 1; return;
    case MODE_13: case MODE_19: by_mode = f_088A5914; break;
    default:            *W(a + F_CURSOR_ON_W) = 1; return;
    }
    ARG(0) = a; ARG(1) = b; ARG(2) = third; ARG(3) = third; c->r[8] = third;
    by_mode(c);
}

/* ---- once everyone has chosen ---- */

/* The X-ISM character for the ISM chosen (0x088A1F38). */
static void x_ism(gaddr f) {
    int32_t to = x_ism_character(S8(f + F_CHARACTER), S8(f + F_ISM));
    if (to >= 0) *B(f + F_CHARACTER) = (uint8_t)to;
}

/* Two fighters on the same character (Balrog's two numbers count as one) with the same colours
   (0x088A1ED8): the second takes the next colours (0-5). */
static void next_colours(gaddr a, gaddr b) {
    int8_t ca = S8(a + F_CHARACTER), cb = S8(b + F_CHARACTER);
    int same = ca == cb || (ca == 0x15 && cb == 0x25) || (ca == 0x25 && cb == 0x15);
    if (!same || S8(a + F_COLOUR) != S8(b + F_COLOUR)) return;
    *B(b + F_COLOUR) = (uint8_t)(S8(a + F_COLOUR) + 1);
    if (S8(b + F_COLOUR) >= 6) *B(b + F_COLOUR) = 0;
}

/* Survival's fights 4 and 5 (0x088A1D08): both players' + 352 cleared. */
static void survival_reset(gaddr battle, gaddr a, gaddr b) {
    int8_t state = S8(battle + B_FIGHT_STATE);
    if (state != 4 && state != 5) return;
    *W(b + F_PLAYED) = 0;
    *W(a + F_PLAYED) = 0;
}

/* ---- the frame ---- */

/* A frame of the screen (0x088A5B38): the text, each fighter's cursor and box by the layout, the
   names, and once the players expected are done (GAME + 10): the next step, the X-ISM characters, and
   colours kept apart. `first` / `second` are the players with player 2 first when it alone is present
   (GAME + 53 = 2), each with a list. */
static void screen_frame(Cpu *c, gaddr g, gaddr battle) {
    gaddr p1 = FIGHTER_1, p2 = FIGHTER_2;
    gaddr first = p1, second = p2, list_first = SIDE_LIST_0, list_second = SIDE_LIST_1;
    if (S8(g + G_PRESENT) == 2) { first = p2; second = p1; list_first = SIDE_LIST_1; list_second = SIDE_LIST_0; }
    CALL1(f_088A14B0, g);
    CALL1(f_088A1548, g);
    CALL1(f_088A160C, g);

    /* the original keeps the expected players in a stack slot that another layout leaves as it was */
    uint16_t expected = *H(c->r[29] + 28);
    int16_t layout = S16(BATTLE + B_LAYOUT);
    int8_t mode;
    switch (layout) {
    case 0:   /* two players */
        CALL3(f_088A1AB8, first, second, FIGHTER_3);
        expected = (uint16_t)CALL2(f_088A1D30, g, battle);
        CALL4(f_088A225C, second, first, list_second, 1);
        CALL4(f_088A225C, first, second, list_first, 0);
        CALL2(f_088A60F8, first, 0);
        mode = mode_now();
        if (mode == MODE_TRAINING) { CALL2(f_088A60F8, second, 1); break; }
        if (mode == MODE_6) {
            if (CALL0(f_088D7CE0) == 0 ||
                (S8(GAME + G_FIGHTS) | S8(GAME + G_CHOSE) | S8(GAME + G_PRESENT)) != 1)
                CALL2(f_088A60F8, second, 1);
            break;
        }
        if (mode == MODE_FREE && (S8(BATTLE + B_FREE_KIND) == 1 || S8(BATTLE + B_FREE_KIND) == 2))
            CALL2(f_088A60F8, second, 1);
        break;
    case 1:   /* player 1 against two */
    case 2: { /* player 2 against two */
        gaddr me = layout == 1 ? p1 : p2, mate = layout == 1 ? p2 : p1;
        CALL3(f_088A1AB8, me, FIGHTER_3, FIGHTER_4);
        expected = (uint16_t)CALL2(f_088A1D30, g, battle);
        CALL4(f_088A225C, me, mate, SIDE_LIST_0, 0);
        CALL4(f_088A225C, FIGHTER_3, FIGHTER_4, SIDE_LIST_1, 0);
        CALL4(f_088A225C, FIGHTER_4, FIGHTER_3, SIDE_LIST_1, 0);
        CALL2(f_088A60F8, me, 0);
        if (mode_now() != MODE_SURVIVAL || S8(BATTLE + B_FIGHT_STATE) != 6) CALL2(f_088A60F8, FIGHTER_3, 1);
        break;
    }
    case 3:   /* two against one */
        CALL3(f_088A1AB8, first, second, FIGHTER_3);
        expected = (uint16_t)CALL2(f_088A1D30, g, battle);
        CALL4(f_088A225C, second, first, list_first, 1);
        CALL4(f_088A225C, first, second, list_first, 0);
        CALL4(f_088A225C, FIGHTER_3, FIGHTER_4, list_second, 0);
        CALL2(f_088A60F8, first, 0);
        CALL2(f_088A60F8, FIGHTER_3, 1);
        break;
    default:
        break;
    }
    *H(c->r[29] + 28) = expected;
    CALL2(f_088A167C, g, battle);
    if (*H(g + G_DONE) != expected) return;

    /* everyone expected is done: the three fighters that fight, by the layout */
    gaddr a = first, b = second, d = p2;
    switch (S16(battle + B_LAYOUT)) {
    case 0: case 3: a = p1; b = p2; d = FIGHTER_3; break;
    case 1:         a = p1; b = FIGHTER_3; d = FIGHTER_4; break;
    case 2:         a = p2; b = FIGHTER_3; d = FIGHTER_4; break;
    default:        break;
    }
    *H(g + G_STEP) = 0;
    *H(g + G_SUB) = (uint16_t)(*H(g + G_SUB) + 1);
    CALL0(f_088D6378);
    CALL2(f_088E348C, g, 1);
    *B(g + 43) = 1;
    *B(g + 72) = 0xFF;
    *H(g + G_FRAME) = (uint16_t)(S16(g + G_FRAME) | 0x100);
    CALL1(f_088A1F38, a);
    CALL1(f_088A1F38, b);
    CALL1(f_088A1F38, d);
    mode = S8(g + G_MODE);
    int8_t kind = S8(battle + B_FREE_KIND);
    if (mode == MODE_13 || mode == MODE_19 || (mode == MODE_FREE && (kind == 4 || kind == 3 || kind == 5))) {
        CALL3(f_088A1BA4, a, b, d);
    } else {
        CALL4(f_088A1CE8, g, battle, a, b);
        CALL3(f_088A1D08, battle, a, b);
    }
}

/* ---- the start ---- */

#define BOX_TABLE      0x08A29A28u   /* 6 bytes per entry box: +4, +274, +280 (u16) */
#define BOX_INDEX      0x08A2B3DAu   /* s8 [6]: each entry's index into ENTRY_SLOT */
#define ENTRY_SLOT     0x08A2B378u   /* +42 + index: the character in the entry's box (-1 none) */
#define ENTRY_PICTURE  0x08A27020u   /* u16 by character */
#define ENTRY_EMPTY    0x08A27074u   /* u16 by entry */
#define BOX_NONE       0x4000
#define WAIT_CHOICE_B  0x258
#define BOX_ENTRY      0x27
#define PLACES         0x08A2B858u   /* u8 { column, row } by character */
#define FIGHTER_SETUP  0x08A2BAC2u   /* u8 by layout × 4 + slot: fighter + 114 */
#define SETUP_STYLE    0x089FF588u   /* the mode's set-up (a jump table in the original) */
#define TEAM_SLOTS     0x08A2B594u   /* s8 [4], modes 13 / 19 */
#define TEXT_CLEAR     0x08B02718u   /* 48 bytes cleared at the start */
#define CAMERA_A       0x092E88A0u
#define CAMERA_B       0x092E8940u
#define TASK_COUNT     0x095176F3u   /* s8 */
#define TASKS_TWO      0x08A2B996u   /* 12 × { kind, which player, + 10 } */
#define TASKS_ALL      0x08A2B978u   /* 10 × { kind (bit 7: modes 13 / 19 only), which, + 10 } */
#define TASK_KIND_SEL  0x47

void f_0882E264(Cpu *c); void f_08814260(Cpu *c); void f_0881CE4C(Cpu *c); void f_089E11C8(Cpu *c);
void f_088969BC(Cpu *c); void f_0880AEA8(Cpu *c); void f_0882E0D0(Cpu *c); void f_0887C6E4(Cpu *c);
void f_088E3604(Cpu *c); void f_08821F9C(Cpu *c); void f_088E336C(Cpu *c); void f_088A49F0(Cpu *c);
void f_088A4B30(Cpu *c); void f_0880AC10(Cpu *c); void f_088E36EC(Cpu *c); void f_088E36B8(Cpu *c);
void f_088E2304(Cpu *c); void f_0880AABC(Cpu *c); void f_088D63E8(Cpu *c); void f_088A2134(Cpu *c);
void f_0882E380(Cpu *c); void f_0882EACC(Cpu *c); void f_08823BEC(Cpu *c); void f_08822EAC(Cpu *c);
void f_08823338(Cpu *c); void f_088A12C8(Cpu *c); void f_088A4F1C(Cpu *c);
void f_088A078C(Cpu *c); void f_088A6C74(Cpu *c); void f_088A4874(Cpu *c); void f_088A283C(Cpu *c);   /* below */

static void box_none(gaddr box) {
    *H(box + 280) = BOX_NONE; *H(box + 4) = BOX_NONE; *H(box + 274) = BOX_NONE;
}

/* The entries' boxes (0x088A078C), offline: an entry in use shows its character, an empty one its
   empty picture; none where the mode hides the names. */
static void entry_boxes(Cpu *c) {
    *H(BOX_TABLE + 274) = 0x37;
    for (int32_t k = 0; k < 6; k++) {
        gaddr e = SAVED_ENTRIES + (uint32_t)k * 0x354u;
        int shown = CALL0(f_088A06D8) != 0;
        gaddr slot = ENTRY_SLOT + (uint32_t)(int32_t)S8(BOX_INDEX + (uint32_t)k) + 42;
        gaddr box = BOX_TABLE + (uint32_t)k * 6u;
        if (!shown) {
            box_none(box);
            *B(slot) = 0xFF;
        } else if (S8(e) != 0) {
            *B(slot) = *B(e + 1);
            uint16_t pic = *H(ENTRY_PICTURE + (uint32_t)(int32_t)S8(e + 1) * 2u);
            *H(box + 280) = BOX_ENTRY;
            *H(box + 4) = pic;
        } else {
            *B(slot) = 0xFF;
            *H(box + 4) = BOX_NONE;
            *H(box + 280) = *H(ENTRY_EMPTY + (uint32_t)k * 2u);
        }
    }
}

/* The start's first sub-step (0x088A08E4): the screen set up (sound, background, difficulty from
   BATTLE + 24, the entries' boxes), then either step 1 at once (GAME + 39) or the next sub-step. */
static void start_0(Cpu *c, gaddr g, gaddr battle) {
    CALL1(f_0882E264, 0);
    *B(g + 56) = 1;
    CALL0(f_08814260);
    CALL2(f_0881CE4C, (uint32_t)(int32_t)S16(battle + 102), 1);
    CALL3(f_089E11C8, 0x092DF980u, *W(0x092D9E20u), 0x200);
    *W(0x092E0980u) = 1;
    CALL3(f_088969BC, 0x6A1, 0x24, 8);
    *B(g + 56) = 1;
    *B(g + 134) = 0;
    CALL5(f_0880AEA8, 0, 0x08A2B5C4u, 0, 0x18, 1);
    *B(g + 195) = 0;
    *B(g + 193) = (uint8_t)S16(battle + 24);   /* the stage, from the last one */
    *B(g + 194) = 0;
    *B(g + 197) = 0;
    int8_t mode = S8(g + G_MODE);
    if (mode == MODE_13 || mode == MODE_19) *B(g + 196) = 0x80;
    CALL0(f_0882E0D0);
    for (uint32_t k = 0; k < 6; k++) {
        gaddr box = BOX_TABLE + k * 6u;
        *H(box + 4) = BOX_NONE;
        *B(ENTRY_SLOT + (uint32_t)(int32_t)S8(BOX_INDEX + k) + 42) = 0xFF;
        *H(box + 274) = BOX_NONE;
        *H(box + 280) = BOX_NONE;
    }
    if (CALL0(f_088D5E44) == 0) CALL1(f_088A078C, g);
    for (uint32_t k = 0; k < 48; k++) *B(TEXT_CLEAR + k) = 0;
    if (S8(g + 39) != 0) {
        *H(g + G_SUB) = (uint16_t)(*H(g + G_SUB) + 1);
        CALL2(f_088A12C8, g, battle);
        return;
    }
    *H(g + G_STEP) = (uint16_t)(*H(g + G_STEP) + 1);
    *B(g + 72) = 0;
    *B(g + 43) = 0;
    *H(g + G_DONE) = 0; *H(g + 8) = 0; *H(g + 18) = 0; *H(g + 16) = 0;
    *H(g + G_SPEED) = 1;
    *H(g + G_FRAME) = 0;
    if (S8(g + G_MODE) != MODE_SURVIVAL) CALL1(f_0887C6E4, 0x100);
}

/* A fighter's box on the grid by its character, or the random box kept (0x088A283C). */
static void place_of(uint32_t ch, gaddr column, gaddr row) {
    gaddr p = PLACES + (ch & 0xFF) * 2u;
    *H(column) = *B(p);
    *H(row) = *B(p + 1);
}

/* The rows a mode skips (+ 112), also done (+ 424). */
static void skip_rows(gaddr f, uint16_t rows) {
    *H(f + 112) = rows;
    *H(f + F_DONE) = (uint16_t)(S16(f + F_DONE) | rows);
}

static void clear_styles(gaddr f) {
    *B(f + F_ISM_FIXED) = 0; *B(f + F_STYLE_1_ON) = 0; *B(f + F_STYLE_2_ON) = 0; *B(f + F_STYLE_4_ON) = 0;
}

/* A fighter set up for the screen (0x088A6C74, a1 its slot): cursor state 1, on its character's box;
   what its mode makes done already (+ 424, + 112: the rows it skips), the difficulty shown or not
   (GAME + 195); + 114 by the layout and slot. */
static void fighter_setup(Cpu *c, gaddr f, int8_t slot) {
    *B(f + F_STATE) = 1;
    *B(f + F_RANDOM_BOX) = 0;
    *W(f + 20) = 0;
    *W(f + 16) = 0;
    int8_t box = S8(f + F_BOX);
    *H(f + F_DONE) = 0;
    if (box != 0) CALL3(f_088A283C, (uint32_t)(box & 0x3F), f + F_COLUMN, f + F_ROW);
    else CALL3(f_088A283C, *B(f + F_CHARACTER), f + F_COLUMN, f + F_ROW);
    uint16_t done = (uint16_t)(S16(f + F_DONE) & 7);
    *B(f + F_SLOT) = (uint8_t)slot;
    *B(f + 2) = (uint8_t)slot;
    *W(f + 820) = (uint32_t)(int32_t)S8(f + F_SLOT);
    *W(f + F_CURSOR_ON_W) = 0;
    *B(f + F_RANDOM_HIGH) = 0;
    *H(f + F_DONE) = done;
    if (S8(GAME + G_SPEED_BASE) == 0) *H(f + F_DONE) = (uint16_t)(S16(f + F_DONE) | 8);
    if ((CALL1(f_088A4F1C, f) & 0xEF & 0xFF) == 1) *H(f + F_DONE) = (uint16_t)(S16(f + F_DONE) | 2);
    if (S8(GAME + 156) == 0) *H(f + F_DONE) = (uint16_t)(S16(f + F_DONE) | 2);
    *H(f + 112) = 0;

    int8_t mode = S8(GAME + G_MODE);
    switch (mode) {
    case MODE_FREE:
        *B(GAME + 195) = 0;
        if (S8(BATTLE + B_FREE_KIND) == 2) { skip_rows(f, 0x10); *B(f + F_STATE) = 0; }
        else skip_rows(f, 0x30);
        *W(f + 820) = S8(GAME + G_PRESENT) == 2;
        break;
    case MODE_TRAINING:
        *B(GAME + 195) = 0;
        skip_rows(f, 0x30);
        *W(f + 820) = S8(GAME + G_PRESENT) == 2;
        break;
    case MODE_SURVIVAL: {
        *B(GAME + 195) = 1;
        skip_rows(f, 0x70);
        int8_t state = S8(BATTLE + B_FIGHT_STATE);
        if (state == 4 || state == 5) *W(f + 820) = S8(GAME + G_PRESENT) == 2;
        break;
    }
    case MODE_6:
        *B(GAME + 195) = 1;
        skip_rows(f, 0x50);
        *B(f + F_STATE) = 0;
        clear_styles(f);
        break;
    case 1:
        *B(GAME + 195) = 1;
        clear_styles(f);
        break;
    case MODE_WORLD_TOUR: case MODE_DRAMATIC: case MODE_EDIT:
        *B(GAME + 195) = 1;
        *B(f + F_ISM_FIXED) = 0; *B(f + F_STYLE_1_ON) = 0; *B(f + F_STYLE_2_ON) = 0;
        skip_rows(f, mode == MODE_EDIT ? 0x7A : 0x72);
        break;
    case MODE_13: case MODE_19:
        *B(GAME + 195) = 1;
        clear_styles(f);
        *H(f + F_DONE) = (uint16_t)(S16(f + F_DONE) | 0x20);
        *H(f + 112) = 0x20;
        *H(f + F_DONE) = (uint16_t)(S16(f + F_DONE) & ~2);
        break;
    default:
        break;
    }
    *B(f + F_CHOSEN) = (uint8_t)*H(f + F_DONE);
    if (S8(f + F_CHARACTER) == 0x13) *B(f + F_CHARACTER) = 0x11;
    *H(f + 114) = *B(FIGHTER_SETUP + (uint32_t)(S16(BATTLE + B_LAYOUT) * 4 + S8(f + F_SLOT)));
}

/* The select's display tasks created (0x088A4874): in mode 6 and Free Battle's kind 2 twelve for the
   two players first; then (unless too many tasks are running) ten (or six) from TASKS_ALL, those
   marked only in modes 13 / 19; then 0x08823338 (10, 0). The player each shows is read back from the
   original's stack frame, where it put the two players. */
static void make_tasks(Cpu *c) {
    int8_t mode = S8(GAME + G_MODE);
    uint32_t n = 10;
    if (mode == MODE_6 || (mode == MODE_FREE && S8(BATTLE + B_FREE_KIND) == 2)) {
        gaddr t = TASKS_TWO;
        for (int k = 0; k < 12; k++, t += 3) {
            gaddr task = CALL2(f_08822EAC, TASK_KIND_SEL, *B(t));
            *W(task + 92) = *B(t + 1) == 0 ? FIGHTER_1 : FIGHTER_2;
            *B(task + 10) = *B(t + 2);
        }
        n = 6;
    }
    gaddr sp = c->r[29];
    *W(sp + 16) = FIGHTER_1;
    *W(sp + 20) = FIGHTER_2;
    if ((uint32_t)(int32_t)S8(TASK_COUNT) >= n) {
        gaddr t = TASKS_ALL;
        for (uint32_t k = 0; k < n; k++, t += 3) {
            uint8_t kind = *B(t);
            mode = S8(GAME + G_MODE);
            if (mode != MODE_13 && mode != MODE_19 && (kind & 0x80)) continue;
            gaddr task = CALL2(f_08822EAC, TASK_KIND_SEL, kind & 0x7F);
            *W(task + 92) = *W(sp + 16 + *B(t + 1) * 4u);
            *B(task + 10) = *B(t + 2);
        }
    }
    CALL2(f_08823338, 0xA, 0);
}

/* The start's second sub-step (0x088A0ADC), once the network allows: the cameras, the four fighters
   set up, and the display tasks (modes 13 / 19: their team slots instead; Free Battle's kinds 3-5:
   the opponents' boxes first). */
static void start_1(Cpu *c, gaddr g, gaddr battle) {
    if (CALL0(f_088E3604) == 0) return;
    *H(g + G_STEP) = (uint16_t)(*H(g + G_STEP) + 1);
    CALL0(f_08821F9C);
    CALL2(f_088E336C, GAME, 1);
    *B(CAMERA_A + 123) = 6;
    *B(CAMERA_A + 122) = 2;
    *B(CAMERA_B + 122) = 1;
    *W(CAMERA_B + 16) = 0x400000; *W(CAMERA_A + 16) = 0x400000;
    *W(CAMERA_B + 20) = 0xFFF00000; *W(CAMERA_A + 20) = 0xFFF00000;
    CALL2(f_088A6C74, FIGHTER_1, 0);
    CALL2(f_088A6C74, FIGHTER_2, 1);
    CALL2(f_088A6C74, FIGHTER_3, 2);
    CALL2(f_088A6C74, FIGHTER_4, 3);
    *B(SIDE_LIST_0) = 0;
    *B(SIDE_LIST_1) = 0;
    int8_t mode = S8(g + G_MODE);
    if (mode == MODE_13 || mode == MODE_19) {
        *H(g + 18) = 0x258;
        *H(g + G_STEP) = 4;
        *H(g + G_DONE) = 0;
        CALL1(f_088A49F0, 0);
        for (uint32_t k = 0; k < 4; k++) {
            int8_t v = S8(TEAM_SLOTS + k);
            if (v != -1) *B(TEAM_SLOTS + k) = (uint8_t)(v & 0x7F);
        }
        if (S8(TEAM_SLOTS) == -1) {
            uint8_t v = *B(TEAM_SLOTS + 1); *B(TEAM_SLOTS + 1) = 0xFF; *B(TEAM_SLOTS) = v;
        } else if (S8(TEAM_SLOTS + 3) == -1) {
            uint8_t v = *B(TEAM_SLOTS + 2); *B(TEAM_SLOTS + 2) = 0xFF; *B(TEAM_SLOTS + 3) = v;
        }
        return;
    }
    int8_t kind = S8(battle + B_FREE_KIND);
    if (kind == 3 || kind == 4 || kind == 5) {
        *B(FIGHTER_3) = 1; *B(FIGHTER_3 + F_SLOT) = 2;
        *B(FIGHTER_4) = 1; *B(FIGHTER_4 + F_SLOT) = 3;
        CALL0(f_088A4B30);
    } else {
        CALL0(f_088A4874);
    }
}

/* The start's third sub-step (0x088A0CE4). */
static void start_2(Cpu *c, gaddr g) {
    if (CALL0(f_088E358C) != 0) {
        *H(g + 8) = 0;
        *H(g + G_STEP) = (uint16_t)(*H(g + G_STEP) + 1);
        CALL0(f_0880AC10);
        CALL0(f_08837690);
        CALL0(f_08887AFC);
    }
    CALL0(f_0880B6CC);
    CALL0(f_08819144);
}

/* The start's fourth sub-step (0x088A0D44): waits (GAME + 93), then the frame step (GAME + 4 += 2). */
static void start_3(Cpu *c, gaddr g) {
    if (CALL0(f_088E358C) != 0) {
        uint16_t v = *H(g + 8);
        if (v == 0) {
            if (S8(g + 93) == 0) {
                CALL0(f_088E36B8);
                *H(g + 8) = (uint16_t)(*H(g + 8) + 1);
            }
        } else if (v == 1 && CALL0(f_088E36EC) != 0) {
            *H(g + 8) = 0;
            *H(g + G_SUB) = (uint16_t)(*H(g + G_SUB) + 2);
            *H(g + G_STEP) = 0;
            if (CALL0(f_088D5E44) != 0) CALL0(f_088E2304);
        }
        CALL0(f_08837690);
        CALL0(f_08887AFC);
    }
    CALL0(f_0880B6CC);
    CALL0(f_08819144);
}

/* The end step (0x088A1F98), once the network allows: a pause (World Tour first 0x0880AABC), then
   on to the fight's next screen with the screen's state cleared, the fighters set up for the fight
   by mode. */
static void end_step(Cpu *c, gaddr g, gaddr battle) {
    if (CALL0(f_088E3604) == 0) return;
    uint16_t s = *H(g + G_STEP);
    if (s == 0) {
        if (S8(GAME + G_MODE) == MODE_WORLD_TOUR) { *H(g + G_STEP) = 1; CALL0(f_0880AABC); }
        else *H(g + G_STEP) = 2;
        *H(g + 18) = 0x20;
        *B(g + G_FIGHTS) = *B(g + G_PRESENT);
        return;
    }
    if (s == 1) {
        if (S8(GAME + 93) == 0) *H(g + G_STEP) = 2;
        return;
    }
    int16_t t = (int16_t)(S16(g + 18) - 1);
    *H(g + 18) = (uint16_t)t;
    if (t != 0) return;
    *H(g + 2) = (uint16_t)(*H(g + 2) + 1);
    *H(g + 22) = 0; *H(g + 20) = 0; *H(g + 18) = 0; *H(g + 10) = 0;
    *H(g + 8) = 0; *H(g + 6) = 0; *H(g + 4) = 0;
    *B(g + 56) = 0;
    if (CALL0(f_088D5E44) != 0) CALL1(f_088D63E8, battle);
    int8_t mode = S8(GAME + G_MODE);
    if (mode == MODE_WORLD_TOUR) {
        CALL2(f_088A2134, g, battle);
    } else if (mode == MODE_EDIT) {
        CALL2(f_088A2134, g, battle);
        *H(g + G_SUB) = 0;
    } else if (S8(battle + B_FIGHT_STATE) == 0) {
        CALL2(f_0882E380, g, BATTLE);
    } else {
        CALL2(f_0882EACC, g, battle);
    }
    *B(g + G_CHOSE) = 0;
    CALL2(f_08823BEC, g, battle);
    CALL0(f_08821F9C);
}

/* ---- the cursors' states (by fighter + 4 from CURSOR_STEPS; their steps by + 5) ---- */

/* The list a cursor gets (SIDE_LIST_0 / 1): + 0 the last member, + 1 the member choosing now, and per
   member + 3 its character, + 6 its ISM, + 15 its box, + 18 its entry. */
#define L_LAST     0
#define L_NOW      1
#define L_CHAR     3
#define L_ISM      6
#define L_BOX      15
#define L_ENTRY    18
static gaddr member(gaddr list) { return list + (uint32_t)(int32_t)S8(list + L_NOW); }

#define F_HELD_NOW     362    /* u16: the pad's held buttons */
#define F_HELD_BEFORE  364    /* u16: last frame's */
#define F_PAD_SLOT     775    /* s8 */
#define F_PLAYER_PAD   820    /* u32 */
#define F_SKIPS        112    /* u16: the rows the mode skips */
#define STEPS_1        0x08A2B84Cu
#define STEPS_2        0x08A2B918u
#define STEPS_2_TEAM   0x08A2B924u   /* modes 13 / 19 */
#define STEPS_3        0x08A2B930u
#define BOX_ROWS       0x08A2B584u   /* s8 by layout × 4 + slot */
#define SOUND_MOVE     0x38
#define SOUND_CHOOSE   0x39

void f_088A5174(Cpu *c);   /* (fighter): which of the four fighters' pads drives it, -1 none (below; selectscreen.c wraps it) */
void f_0887C4CC(Cpu *c);   /* sound effect (0, id, volume) */
void f_088A6A10(Cpu *c);   /* (fighter, other, directions): the cursor moves on the grid (below) */
void f_088A2AF4(Cpu *c);   /* (fighter, other): a random box's character */
void f_088A2ED8(Cpu *c);   /* (fighter): plays as an entry */
void f_088A2CCC(Cpu *c);   /* (fighter): Final Bison where the layout allows */
void f_088A377C(Cpu *c);   /* (fighter, list): the team's next member */
void f_088A3AE0(Cpu *c);   /* (fighter, buttons): the ISM moved */
void f_088A21C4(Cpu *c); void f_088A2808(Cpu *c); void f_088A3414(Cpu *c); void f_088A37F8(Cpu *c);
void f_088A2870(Cpu *c); void f_088A29B4(Cpu *c); void f_088A315C(Cpu *c); void f_088A2FDC(Cpu *c);
void f_088A2D94(Cpu *c); void f_088A507C(Cpu *c); void f_088A5100(Cpu *c); void f_088A4E90(Cpu *c);
void f_088A4EB4(Cpu *c); void f_088A34A8(Cpu *c); void f_088A35E4(Cpu *c); void f_088A373C(Cpu *c);
void f_088A4E30(Cpu *c); void f_088A382C(Cpu *c); void f_088A3914(Cpu *c); void f_088A3B70(Cpu *c);
void f_088A39CC(Cpu *c); void f_088A3AA0(Cpu *c); void f_088A4C68(Cpu *c);   /* below */

/* A state's step by + 5 from its table (fighter, other, list handed on; fn in a3, the table in t0). */
static void state_step(Cpu *c, gaddr table) {
    gaddr fn = *W(table + *B(ARG(0) + F_STEP) * 4u);
    ARG(3) = fn; c->r[8] = table;
    rt_call_indirect(c, fn);
}

/* State 2's steps (0x088A3414): modes 13 / 19 have a table of their own. */
static void state_2_step(Cpu *c) {
    gaddr me = ARG(0), list = ARG(2);
    int8_t mode = S8(GAME + G_MODE);
    gaddr fn = *W((mode == MODE_13 || mode == MODE_19 ? STEPS_2_TEAM : STEPS_2) + *B(me + F_STEP) * 4u);
    ARG(2) = list; ARG(3) = fn; c->r[8] = list;
    c->r[9] = mode == MODE_13 ? list : MODE_19; c->r[10] = MODE_13;
    rt_call_indirect(c, fn);
}

/* The buttons of the pad driving a fighter (0x088A507C newly pressed, 0x088A5100 held): 0x088A5174
   picks one of the four fighters, whose + 362 / + 364 are its pad's held buttons now and before. The
   original keeps the four in its stack frame and reads the one picked from there. */
static uint32_t driving_pad(Cpu *c, gaddr me, int pressed) {
    gaddr sp = c->r[29];
    *W(sp + 16) = FIGHTER_1; *W(sp + 20) = FIGHTER_2; *W(sp + 24) = FIGHTER_3; *W(sp + 28) = FIGHTER_4;
    ARG(0) = me; ARG(1) = FIGHTER_4;
    f_088A5174(c);
    int32_t i = (int32_t)RESULT;
    if (i == -1) return 0;
    gaddr f = *W(sp + 16 + (uint32_t)i * 4u);
    if (!pressed) return *H(f + F_HELD_NOW);
    return (uint32_t)(*H(f + F_HELD_NOW) & (uint16_t)~*H(f + F_HELD_BEFORE));
}

/* Which fighter's pad drives a box (0x088A5174): its + 820, when that is 0 - 3; otherwise -1. (The
   original counts up to it; a5 is left one past the count, which no caller reads.) */
static int32_t box_driver(gaddr me) {
    int32_t i = (int32_t)*W(me + F_DRIVER);
    return i >= 0 && i < 4 ? i : -1;
}

/* ---- the grid (0x088A6A10) ---- */
#define BGRID_LOCK     0x08A2B3A9u   /* s8 by row * 7 + column: -1 open to anyone; otherwise only to a player present */
#define BGRID_BOXES    0x08A2B378u   /* s8 by row * 7 + column: the character, or 0x40 + a random box's kind; < 0 no box */
static int16_t bgrid_next(int16_t v) { v = (int16_t)(v + 1); return v < 7 ? v : 0; }
static int16_t bgrid_prev(int16_t v) { return v == 0 ? 6 : (int16_t)(v - 1); }

/* The cursor moves on the grid (0x088A6A10; directions: 1 right, 2 left, 4 down, 8 up), along a row
   if it moves across at all, otherwise along its column, skipping empty boxes (and boxes a player
   present doesn't have, if this one isn't). On a random box the character is drawn (0x088A2AF4).
   Unless the character is done, the ISM goes back to the one last chosen (0 on a random box). */
static void bselect_grid(Cpu *c, gaddr me, gaddr other, uint32_t dirs) {
    dirs &= 0xFFFF;
    CALL3(f_0887C4CC, 0, SOUND_MOVE, 0xC0);
    int16_t col = S16(me + F_COLUMN), row = S16(me + F_ROW);
    *B(me + F_BOX) = 0;
    int present = (1 << (S8(me + F_SLOT) & 31)) & S8(GAME + G_PRESENT);
    int32_t box;
    for (;;) {
        if (dirs & 3) {
            if (dirs & 1) col = bgrid_next(col);
            if (dirs & 2) col = bgrid_prev(col);
        } else {
            if (dirs & 4) row = bgrid_next(row);
            if (dirs & 8) row = bgrid_prev(row);
        }
        uint32_t at = (uint32_t)(row * 7 + col);
        box = S8(BGRID_BOXES + at);
        if (box < 0) continue;
        if (S8(BGRID_LOCK + at) != -1 && !present) continue;
        break;
    }
    int32_t character;
    if (box & 0x40) {
        *B(me + F_RANDOM_BOX) = (uint8_t)((box & 0xF) + 0x2A);
        character = (int32_t)CALL2(f_088A2AF4, me, other);
    } else {
        *B(me + F_RANDOM_HIGH) = 0;
        *B(me + F_RANDOM_BOX) = 0;
        character = box;
    }
    int done = S16(me + F_DONE) & 4;
    *B(me + F_CHARACTER) = (uint8_t)character;
    *H(me + F_COLUMN) = (uint16_t)col;
    *H(me + F_ROW) = (uint16_t)row;
    if (done) return;
    *B(me + F_ISM) = S8(me + F_RANDOM_BOX) != 0 ? 0 : *B(me + F_LAST_ISM);
}

static void sound_choose(Cpu *c) { CALL3(f_0887C4CC, 0, SOUND_CHOOSE, 0xC0); }

/* Whether a fighter's box is on the right (0x088A4EB4): by the layout and slot, flipped for the
   two-against-one layout when player 2 started alone. */
static uint32_t box_on_right(gaddr me) {
    int16_t layout = S16(BATTLE + B_LAYOUT);
    int8_t v = S8(BOX_ROWS + (uint32_t)(layout * 4 + S8(me + F_SLOT)));
    if (S8(GAME + G_PRESENT) == 2 && layout == 3) return ((uint32_t)(int32_t)v ^ 1) != 0;
    return v != 0;
}

/* ---- a fighter's box: its heading, what it has chosen, its record (0x088A60F8) ---- */
#define BOX_PLACES      0x08A2B4C4u   /* s16 x, y: by side (36 bytes each): heading, then rows; + 136 / + 144 Survival's headings */
#define BOX_HEADINGS    0x08A2BA48u   /* char *: by side (+ 0); the ISMs' names by ISM + 1 (+ 8); modes 13 / 19 by side (+ 20); Free Battle by box (+ 40) */
#define BOX_COLOURS     0x08A2BA78u   /* u8: the ISM's colour by ISM + 1; + 2 the heading's, by side or box */
#define BOX_NUMBERS     0x08A2BA7Cu   /* char *: two-digit number buffers, five per side */
#define BOX_RANKS       0x08A2B5B0u   /* char *: + 4 by rank (GAME + 126 + side) */
#define BOX_DIFF_NAMES  0x08A2B820u   /* char *: by difficulty (GAME + 190) */
#define BOX_STYLE_NAMES 0x08A2BA34u   /* char *: by style (+ 438) */
#define S_ISM           0x089FF564u   /* "ISM" */
#define S_WINS          0x089FF568u   /* "WIN" */
#define S_RECORD_1      0x089FF56Cu   /* " V:", " S:", "SS:", " P:" (4 bytes apart), then "VITAL" */
#define S_RECORD_5      0x089FF57Cu
#define S_DIFFICULTY    0x089FF4B8u   /* "DIFF" */
#define S_STYLE         0x089FF4DCu   /* "MODE" */
#define F_RECORD        433    /* s8 [4]: the record's numbers; + 437 the wins */
#define F_WINS          437    /* s8 */
#define G_RANK          126    /* u8 by side */
#define G_DIFFICULTY    190    /* s8 */
void f_088A22AC(Cpu *c);   /* (fighter): modes 13 / 19: the team's members */
void f_088D5E7C(Cpu *c);   /* nonzero: mode 6 shows no win count */
void f_088A2480(Cpu *c); void f_088A2578(Cpu *c); void f_088A4D30(Cpu *c);   /* below */

static uint32_t box_colour(void) { return *H(TEXT_COLOUR) & 0xFF; }
static void box_text(Cpu *c, gaddr s, int32_t x, int32_t y, uint32_t colour) {
    CALL5(f_0880A6CC, s, 3, (uint32_t)(int32_t)(int16_t)x, (uint32_t)(int32_t)(int16_t)y, colour);
}
/* a two-digit number into one of the side's buffers, drawn in colour 9 */
static void box_number(Cpu *c, uint32_t buffer, int8_t v, int32_t x, int32_t y) {
    gaddr s = *W(BOX_NUMBERS + buffer * 4u);
    *B(s) = (uint8_t)(v / 10 + '0');
    *B(s + 1) = (uint8_t)(v % 10 + '0');
    box_text(c, s, x, y, 9);
}

/* The difficulty line (0x088A2578): Free Battle, the second box */
static void box_difficulty(Cpu *c, gaddr me) {
    uint32_t side = CALL1(f_088A4EB4, me) & 0xFF;
    gaddr at = BOX_PLACES + side * 4u + 152;
    int16_t x = S16(at), y = S16(at + 2);
    box_text(c, S_DIFFICULTY, x, y, box_colour());
    box_text(c, *W(BOX_DIFF_NAMES + (uint32_t)((int32_t)S8(GAME + G_DIFFICULTY) * 4)), x + 0x40, y, box_colour());
}

/* The style line (0x088A4D30): for a player present, outside the two-against-one layout, when the
   mode offers more than one style */
static void box_style(Cpu *c, gaddr me, uint32_t colour) {
    colour &= 0xFF;
    if (S16(BATTLE + B_LAYOUT) == 3) return;
    if (!(S8(GAME + G_PRESENT) & (1 << (S8(me + F_SLOT) & 31)))) return;
    if (CALL1(f_088A4F1C, me) == 1) return;
    uint32_t style = (uint8_t)S8(me + F_STYLE);
    gaddr at = BOX_PLACES + (uint32_t)((S8(me + F_SLOT) * 2 + 18) * 4);
    box_text(c, S_STYLE, S16(at), S16(at + 2), colour);
    box_text(c, *W(BOX_STYLE_NAMES + style * 4u), S16(at + 4), S16(at + 6), colour);
}

/* Mode 6's and TEAM's lines (0x088A2480): two headings, then the team's size (+ 441: 0 or 1), in
   their places for the box's side */
#define TEAM_TEXTS     0x08A2B810u   /* char *: two headings, then by team size */
#define F_TEAM_SIZE    441    /* s8 */
static void box_team(Cpu *c, gaddr me) {
    uint32_t side = CALL1(f_088A4EB4, me) & 0xFF;
    gaddr at = BOX_PLACES + (side ? 0xB0u : 0xA0u);
    box_text(c, *W(TEAM_TEXTS), S16(at), S16(at + 2), box_colour());
    box_text(c, *W(TEAM_TEXTS + 4), S16(at + 4), S16(at + 6), box_colour());
    uint32_t colour = box_colour();
    int8_t size = S8(me + F_TEAM_SIZE);
    gaddr p = size ? at + 12 : at + 8;
    box_text(c, *W(TEAM_TEXTS + (uint32_t)(size * 4) + 8), S16(p), S16(p + 2), colour);
}

/* A fighter's box (0x088A60F8; which: 0 the first box, 1 the second): its heading, the ISM, the play
   style, the mode's extras (mode 6 and TEAM's members, the difficulty in Free Battle), mode 6's win
   count and mode 1's record */
static void fighter_box(Cpu *c, gaddr me, uint32_t which) {
    uint32_t side = CALL1(f_088A4EB4, me) & 0xFF;
    gaddr at = BOX_PLACES + side * 36u;
    int16_t x0 = S16(at), y0 = S16(at + 2);
    gaddr row = at + 4;                          /* where the next line goes */
    int8_t mode = mode_now(), kind = S8(BATTLE + B_FREE_KIND);

    /* the heading */
    if (mode == MODE_FREE && (kind == 3 || kind == 4 || kind == 5)) {   /* VARIABLE, DRAMATIC, R.DRAMATIC: by box */
        if (S8(me + F_SLOT) == 3) return;
        box_text(c, *W(BOX_HEADINGS + which * 4u + 40), side == 0 ? x0 - 16 : x0 - 40, y0 - 8, *B(BOX_COLOURS + which + 2));
        mode = mode_now();
    }
    uint32_t heading_colour = *B(BOX_COLOURS + side + 2);
    if (mode == MODE_13 || mode == MODE_19) {
        if (S8(me + F_SLOT) == 3) return;
        box_text(c, *W(BOX_HEADINGS + side * 4u + 20), side == 0 ? x0 - 16 : x0 - 40, y0 - 8, heading_colour);
        CALL1(f_088A22AC, me);
    } else {
        gaddr s = *W(BOX_HEADINGS + side * 4u);
        int8_t state = S8(BATTLE + B_FIGHT_STATE);
        if (mode == MODE_6 || (mode == MODE_FREE && S8(BATTLE + B_FREE_KIND) == 2)) box_text(c, s, x0, y0 - 20, heading_colour);
        else if (mode == MODE_SURVIVAL && (state == 4 || state == 5)) {
            gaddr p = BOX_PLACES + side * 4u + (S8(GAME + G_PRESENT) == 1 ? 136 : 144);
            box_text(c, s, S16(p), S16(p + 2), heading_colour);
        } else box_text(c, s, x0, y0, heading_colour);
    }
    mode = mode_now();
    uint32_t colour = *H(TEXT_COLOUR);

    /* the ISM (in Survival, only for a side with a player); while on a random box, in colour 9 */
    if (mode != MODE_SURVIVAL || (S8(GAME + G_PRESENT) & (1 << (side & 31)))) {
        box_text(c, S_ISM, S16(row), S16(row + 2), colour & 0xFF);
        uint32_t ism = (uint32_t)(S8(me + F_ISM) + 1) & 0xFF;
        uint32_t col = *B(BOX_COLOURS + ism);
        if (S8(me + F_RANDOM_BOX) != 0 && S8(me + F_RANDOM_FLAG) == 0 && S8(me + F_RANDOM_HIGH) == 0 && S8(me + F_BOX) == 0) col = 9;
        box_text(c, *W(BOX_HEADINGS + ism * 4u + 8), S16(row + 4), S16(row + 6), col);
        row += 8;
        colour = *H(TEXT_COLOUR);
    }
    CALL2(f_088A4D30, me, colour);

    mode = mode_now();
    if (mode == MODE_6 || (mode == MODE_FREE && S8(BATTLE + B_FREE_KIND) == 2)) { CALL2(f_088A2480, me, which); mode = mode_now(); }
    if (mode == MODE_FREE && which != 0) { CALL2(f_088A2578, me, which); mode = mode_now(); }

    if (mode == MODE_6) {
        if (CALL0(f_088D5E7C) == 0) {            /* the win count */
            int16_t x = S16(row), y = (int16_t)(S16(row + 2) + 0x38);
            box_number(c, (side * 5) & 0xFF, S8(me + F_WINS), x, y);
            box_text(c, S_WINS, x + 0x18, y, box_colour());
            return;
        }
    }
    if (which != 0 || mode_now() != 1) return;

    /* mode 1: the wins, the record's four rows, the rank */
    uint32_t buffer = (side * 5) & 0xFF;
    int16_t x = S16(row), y = S16(row + 2);
    box_number(c, buffer, S8(me + F_WINS), x, y);
    box_text(c, S_WINS, x + 0x18, y, box_colour());
    row += 4;
    for (int k = 0; k < 4; k++, row += 4) {
        x = S16(row); y = S16(row + 2);
        box_text(c, S_RECORD_1 + 4u * (uint32_t)k, x, y, box_colour());
        buffer = (buffer + 1) & 0xFF;
        box_number(c, buffer, S8(me + F_RECORD + k), x + 0x24, y);
    }
    x = S16(row); y = S16(row + 2);
    box_text(c, S_RECORD_5, x, y, box_colour());
    uint32_t rank = *B(GAME + G_RANK + side);
    box_text(c, *W(BOX_RANKS + rank * 4u + 4), x + 2, y + 8, box_colour());
}

/* A row's panel (0x08823338 (10, kind)) for the fighter, with its parts done; and the time to choose. */
static void row_panel(Cpu *c, gaddr me, uint32_t kind) {
    gaddr t = CALL2(f_08823338, 0xA, kind & 0xFF);
    if (t != 0) {
        *W(t + 124) = me;
        *B(t + 140) = (uint8_t)*H(me + F_DONE);
    }
    *H(me + F_TIMER) = WAIT_CHOICE_B;
}

/* A row's wait (0x088A373C, the style): then the next state, done. */
static void row_wait(gaddr me, uint16_t bit) {
    int16_t t = (int16_t)(S16(me + F_TIMER) - 1);
    *H(me + F_TIMER) = (uint16_t)t;
    if (t != 0) return;
    *B(me + F_STATE) = (uint8_t)(*B(me + F_STATE) + 1);
    *B(me + F_STEP) = 0;
    *H(me + F_DONE) = (uint16_t)(S16(me + F_DONE) | bit);
}

/* ---- state 1: the character ---- */

static int team_kind(void) {   /* mode 6, or Free Battle's kind 2: a team chosen member by member */
    int8_t mode = S8(GAME + G_MODE);
    return mode == MODE_6 || (mode == MODE_FREE && S8(BATTLE + B_FREE_KIND) == 2);
}

/* Enter (0x088A2870): the cursor on the character's box (a team member's from the list), or the
   random box kept; then the ISM-style state at once if the character is done, otherwise the move step. */
static void character_enter(Cpu *c, gaddr me, gaddr other, gaddr list) {
    *B(me + F_ENTRY_BOX) = 0; *B(me + F_RANDOM_HIGH) = 0; *B(me + F_RANDOM_FLAG) = 0;
    *B(me + 73) = 0; *B(me + F_RANDOM_BOX) = 0;
    if (team_kind()) {
        *B(me + F_CHARACTER) = *B(member(list) + L_CHAR);
        *B(me + F_ISM) = *B(member(list) + L_ISM);
        uint8_t box = *B(member(list) + L_BOX);
        *B(me + F_RANDOM_BOX) = 0;
        *B(me + F_BOX) = box;
    }
    uint32_t at = (uint8_t)S8(me + F_CHARACTER);
    int8_t box = S8(me + F_BOX);
    if (box != 0) {
        *B(me + F_RANDOM_HIGH) = (uint8_t)(box & 0x80);
        *B(me + F_RANDOM_BOX) = (uint8_t)(box & 0x3F);
        *B(me + F_ISM) = *B(member(list) + L_ISM);
        at = (uint32_t)(box & 0x3F);
    }
    CALL3(f_088A283C, at, me + F_COLUMN, me + F_ROW);
    if (S16(me + F_DONE) & DONE_CHARACTER) {
        *B(me + F_STATE) = (uint8_t)(*B(me + F_STATE) + 1);
        CALL3(f_088A3414, me, other, list);
        return;
    }
    *B(me + F_STEP) = (uint8_t)(*B(me + F_STEP) + 1);
    *H(me + F_TIMER) = 0x4B0;
    *B(me + F_BOX) = *B(me + F_RANDOM_BOX);
}

/* Choosing as himself (0x088A2D94): a player's entry cleared (World Tour: marked in use), SELECT's
   extras (Shin Akuma, the first Balrog; Final Bison by 0x088A2CCC). */
static void as_himself(Cpu *c, gaddr me) {
    int8_t slot = S8(me + F_SLOT);
    gaddr mine = 0x09358528u + (uint32_t)(int32_t)slot * 0x354u;
    if (!(slot & 2)) for (uint32_t i = 0; i < 0x354; i++) *B(mine + i) = 0;
    if (S8(GAME + G_MODE) == MODE_WORLD_TOUR)
        *B(0x09358528u + (uint32_t)(int32_t)S8(me + F_SLOT) * 0x354u) = 1;
    uint32_t ch = (uint16_t)(int32_t)S8(me + F_CHARACTER);
    uint32_t held = CALL1(f_088A5100, me);
    *B(me + F_FINAL_BISON) = 0;
    *B(me + 430) = 0;
    int extras = 1;
    if (CALL0(f_088D5E44) == 0) extras = S16(SYS + SYS_UNLOCKS) & 1;
    if (!(held & 0x4000) || !extras) return;
    if (ch == 2 && !UNLOCK_BLOCKED(UNLOCK_SHIN_AKUMA))    { ch = 0x24; *B(me + F_CHARACTER) = 0x24; }
    if (ch == 0x25 && !UNLOCK_BLOCKED(UNLOCK_EX_BALROG))  { ch = 0x15; *B(me + F_CHARACTER) = 0x15; }
    if (ch == 0xA && !UNLOCK_BLOCKED(UNLOCK_FINAL_BISON)) CALL1(f_088A2CCC, me);
}

/* Chosen (0x088A2FDC, a2 the button): as an entry or as himself; a new character clears + 400 / 404
   / 411; the colours by the button (an entry's own otherwise); a sound. */
static void character_chosen(Cpu *c, gaddr me, uint32_t buttons) {
    buttons &= 0xFFFF;
    *B(me + F_STEP) = (uint8_t)(*B(me + F_STEP) + 1);
    *B(me + F_CHOSEN) = (uint8_t)(S8(me + F_CHOSEN) | 1);
    *B(me + F_FINAL_BISON) = 0;
    if (S8(me + F_ENTRY_BOX) == 0) CALL1(f_088A2D94, me);
    else CALL1(f_088A2ED8, me);
    uint32_t ch = (uint16_t)(int32_t)S8(me + F_CHARACTER);
    uint32_t last = (uint16_t)(int32_t)S8(me + F_LAST_CHARACTER);
    int same = (ch == 4 && last == 0x12) || (ch == 6 && last == 0x14) || ch == last;
    if (!same) {
        *B(me + 411) = 0;
        *H(me + F_KEPT_400 + 4) = 0;
        *W(me + F_KEPT_400) = 0;
        *B(me + F_LAST_CHARACTER) = (uint8_t)ch;
    }
    uint8_t colour;
    if (S8(me + F_ENTRY_BOX) != 0) {
        colour = *B(me + F_COLOUR);
    } else {
        colour = 0;
        if (buttons & 0x20)  colour = 2;
        if (buttons & 0x40)  colour = 4;
        if (buttons & 0x80)  colour = 1;
        if (buttons & 0x100) colour = 3;
        if (buttons & 0x200) colour = 5;
    }
    *B(me + F_COLOUR) = colour;
    *B(me + F_COLOUR_COPY) = colour;
    *H(me + F_TIMER) = 8;
    CALL0(f_088A4E90);
}

/* Move (0x088A29B4): which entry's box the cursor is on (they sit on row 6); then an attack button
   chooses, a direction moves (0x088A6A10), a random box draws; a network timeout chooses with 0x20.
   The member's character and entry go into the list. */
static void character_move(Cpu *c, gaddr me, gaddr other, gaddr list) {
    if (CALL1(f_088A21C4, me) != 0) {
        CALL4(f_088A2FDC, me, other, 0x20, list);
    } else {
        uint32_t row = (uint16_t)S16(me + F_ROW), col = (uint16_t)S16(me + F_COLUMN);
        uint32_t k = 0;
        for (; k < 6; k++)
            if (row == 6 && (uint32_t)(int32_t)S8(BOX_INDEX + k) == col) break;
        *B(me + F_ENTRY_BOX) = (uint8_t)(k == 6 ? 0 : k + 1);
        uint32_t pressed = CALL1(f_088A507C, me);
        if (pressed & 0x3F0) {
            CALL4(f_088A2FDC, me, other, pressed & 0x3F0, list);
        } else if (pressed & 0xF) {
            CALL3(f_088A6A10, me, other, pressed & 0xF);
        } else if (S8(me + F_RANDOM_BOX) != 0) {
            *B(me + F_CHARACTER) = (uint8_t)CALL2(f_088A2AF4, me, other);
        }
    }
    gaddr m = member(list);
    *B(m + L_CHAR) = *B(me + F_CHARACTER);
    *B(m + L_ENTRY) = *B(me + F_ENTRY_BOX);
}

/* Wait (0x088A315C): the character shown a while; then done, the box to come back to kept (an entry's
   + 0x2B, or the random box) in the fighter and the list; Final Bison's styles cleared. */
static void character_wait(gaddr me, gaddr list) {
    int16_t t = (int16_t)(S16(me + F_TIMER) - 1);
    *H(me + F_TIMER) = (uint16_t)t;
    if (t != 0) return;
    *B(me + F_STATE) = (uint8_t)(*B(me + F_STATE) + 1);
    *B(me + F_STEP) = 0;
    *B(me + 6) = 0;
    *H(me + F_DONE) = (uint16_t)(S16(me + F_DONE) | DONE_CHARACTER);
    if (S8(me + F_FINAL_BISON) != 0) {
        *B(me + F_STYLE_1_ON) = 0; *B(me + F_STYLE_2_ON) = 0; *B(me + F_ISM_FIXED) = 0; *B(me + F_ISM) = 0;
    }
    int8_t entry = S8(me + F_ENTRY_BOX), v;
    if (entry != 0) v = (int8_t)(entry + 0x2B);
    else {
        int8_t r = S8(me + F_RANDOM_BOX);
        v = r != 0 ? (int8_t)(r | S8(me + F_RANDOM_HIGH)) : 0;
    }
    *B(me + F_BOX) = (uint8_t)v;
    *B(member(list) + L_BOX) = (uint8_t)v;
}

/* ---- state 2: the play style ---- */

/* The style's flags (0x088A4E30), as the character select's. */
static void style_flags(gaddr me) {
    *B(me + F_STYLE_4_ON) = 0; *B(me + F_STYLE_1_ON) = 0; *B(me + F_STYLE_2_ON) = 0;
    int8_t s = S8(me + F_STYLE);
    *B(me + F_ISM_FIXED) = 0;
    if (s == 4) *B(me + F_STYLE_4_ON) = 0xFF;
    if (s == 1) *B(me + F_STYLE_1_ON) = 1;
    if (s == 2) *B(me + F_STYLE_2_ON) = 1;
    if (s == 3) { *B(me + F_ISM_FIXED) = 1; *B(me + F_ISM) = 0xFF; }
}

/* Enter (0x088A34A8): skipped (straight to the wait) when another pad drives the fighter, for a team's
   later members, when one style is offered, for Final Bison, or when done; otherwise the panel. */
static void style_enter(Cpu *c, gaddr me, gaddr other, gaddr list) {
    int skip;
    if ((uint32_t)(int32_t)S8(me + F_PAD_SLOT) != *W(me + F_PLAYER_PAD) &&
        !(S8(GAME + G_PRESENT) & (1 << (S8(me + F_SLOT) & 31))))
        skip = 1;
    else if (team_kind() && S8(list + L_NOW) != 0) skip = 1;
    else if (CALL1(f_088A4F1C, me) == 1) skip = 1;
    else if (S8(me + F_FINAL_BISON) != 0) skip = 1;
    else skip = (S16(me + F_DONE) & 2) != 0;
    if (skip) {
        *H(me + F_TIMER) = 1;
        CALL3(f_088A373C, me, other, list);
        return;
    }
    *B(me + F_STEP) = (uint8_t)(*B(me + F_STEP) + 1);
    uint32_t right = (uint16_t)(int32_t)(int8_t)CALL1(f_088A4EB4, me);
    row_panel(c, me, right + 6);
}

/* Choose (0x088A35E4): an attack button (or, network, time) chooses; up / down go round the styles
   offered (up to 4; 3 in a network battle). */
static void style_choose(Cpu *c, gaddr me) {
    int chosen = CALL1(f_088A21C4, me) != 0;
    int32_t pressed = 0;
    if (!chosen) {
        pressed = (int16_t)CALL1(f_088A507C, me);
        chosen = (pressed & 0x3F0) != 0;
    }
    if (chosen) {
        *B(me + F_STEP) = (uint8_t)(*B(me + F_STEP) + 1);
        *H(me + F_TIMER) = 8;
        *B(me + F_CHOSEN) = (uint8_t)(S8(me + F_CHOSEN) | 4);
        CALL0(f_088A4E90);
        CALL1(f_088A4E30, me);
        return;
    }
    if (!(pressed & 0xC)) return;
    CALL3(f_0887C4CC, 0, SOUND_MOVE, 0xC0);
    int16_t s = S8(me + F_STYLE);
    int32_t offered = (int16_t)(CALL1(f_088A4F1C, me) & 0xFF);
    int16_t last = CALL0(f_088D5E44) != 0 ? 3 : 4;
    if (pressed & 4) {
        do { int16_t was = s; s = (int16_t)(s + 1); if (was == last) s = 0; } while (!(offered & (1 << (s & 31))));
    } else if (pressed & 8) {
        do { int16_t was = s; s = (int16_t)(s - 1); if (was == 0) s = last; } while (!(offered & (1 << (s & 31))));
    }
    *B(me + F_STYLE) = (uint8_t)s;
}

/* ---- state 3: the ISM ---- */

/* An ISM chosen (0x088A3AA0). */
static void ism_chosen(Cpu *c, gaddr me) {
    *B(me + F_STEP) = (uint8_t)(*B(me + F_STEP) + 1);
    *B(me + F_LAST_ISM) = *B(me + F_ISM);
    *B(me + F_CHOSEN) = (uint8_t)(S8(me + F_CHOSEN) | 4);
    *H(me + F_TIMER) = 8;
    CALL0(f_088A4E90);
}

/* Enter (0x088A382C): an ISM already decided (CLASSICAL, an entry, Final Bison, a random box) goes into
   the list and straight to the wait, as does one done; otherwise the panel. */
static void ism_enter(Cpu *c, gaddr me, gaddr other, gaddr list) {
    int decided = S8(me + F_ISM_FIXED) != 0 || S8(me + F_ENTRY_BOX) != 0 || S8(me + F_FINAL_BISON) != 0 ||
                  (S8(me + F_RANDOM_BOX) != 0 && S8(me + F_RANDOM_FLAG) == 0 && S8(me + F_RANDOM_HIGH) == 0);
    if (decided) {
        uint8_t ism = *B(me + F_ISM);
        *B(me + F_LAST_ISM) = ism;
        *B(member(list) + L_ISM) = ism;
    } else if (!(S16(me + F_DONE) & 4)) {
        *B(me + F_STEP) = (uint8_t)(*B(me + F_STEP) + 1);
        row_panel(c, me, CALL1(f_088A4EB4, me) + 1);
        return;
    }
    *H(me + F_TIMER) = 1;
    CALL3(f_088A3B70, me, other, list);
}

/* Choose (0x088A3914): an attack button (or, network, time) chooses; up / down move (0x088A3AE0). The
   ISM goes into the list (not after a timeout). */
static void ism_choose(Cpu *c, gaddr me, gaddr other, gaddr list) {
    if (CALL1(f_088A21C4, me) != 0) { CALL4(f_088A3AA0, me, other, 0, list); return; }
    int32_t pressed = (int16_t)CALL1(f_088A507C, me);
    if (pressed & 0x3F0) CALL4(f_088A3AA0, me, other, (uint32_t)pressed & 0xFFFF, list);
    else if (pressed & 0xC) CALL2(f_088A3AE0, me, (uint32_t)pressed & 0xFFFF);
    *B(member(list) + L_ISM) = *B(me + F_ISM);
}

/* The X-ISM character for the ISM, and the colours flipped against the other fighter once it has its
   character or style (0x088A4C68). */
static void ism_character(gaddr me, gaddr other) {
    int32_t to = x_ism_character(S8(me + F_CHARACTER), S8(me + F_ISM));
    if (to >= 0) { *B(me + F_LAST_CHARACTER) = (uint8_t)to; *B(me + F_CHARACTER) = (uint8_t)to; }
    if ((S8(other + F_CHOSEN) & 5) == 0) return;
    if (S8(other + F_COLOUR) != S8(me + F_COLOUR)) return;
    int8_t a = S8(me + F_CHARACTER), b = S8(other + F_CHARACTER);
    if (a == b || (a == 0x15 && b == 0x25) || (a == 0x25 && b == 0x15))
        *B(me + F_COLOUR) = (uint8_t)(S8(me + F_COLOUR) ^ 1);
}

/* The modes where both share one ISM (0x088A39CC): 13, 19, Survival's fights 4 / 5, Free Battle's
   kinds 3-5: the other fighter takes this one's. Returns 0. */
static void shared_ism(gaddr me, gaddr other) {
    int8_t mode = S8(GAME + G_MODE), state = S8(BATTLE + B_FIGHT_STATE), kind = S8(BATTLE + B_FREE_KIND);
    int share = mode == MODE_13 || mode == MODE_19 ||
                (mode == MODE_SURVIVAL && (state == 5 || state == 4)) ||
                (mode == MODE_FREE && (kind == 3 || kind == 4 || kind == 5));
    if (!share) return;
    uint8_t ism = *B(me + F_ISM);
    *B(other + F_ISM) = ism;
    *B(other + F_LAST_ISM) = ism;
    *H(other + F_DONE) = (uint16_t)(S16(other + F_DONE) | 4);
}

/* Wait (0x088A3B70): then the next state; for a team, the member's ISM into the list and the next
   member (back to state 1) until the last. */
static void ism_wait(Cpu *c, gaddr me, gaddr other, gaddr list) {
    int16_t t = (int16_t)(S16(me + F_TIMER) - 1);
    *H(me + F_TIMER) = (uint16_t)t;
    if (t != 0) return;
    if (!team_kind()) {
        CALL2(f_088A39CC, me, other);
        CALL2(f_088A4C68, me, other);
        *B(me + F_STATE) = (uint8_t)(*B(me + F_STATE) + 1);
        *B(me + F_STEP) = 0;
        *H(me + F_DONE) = (uint16_t)(S16(me + F_DONE) | 4);
        return;
    }
    *B(member(list) + L_ISM) = *B(me + F_ISM);
    CALL2(f_088A4C68, me, other);
    CALL2(f_088A377C, me, list);
    int8_t next = (int8_t)(S8(list + L_NOW) + 1);
    *B(list + L_NOW) = (uint8_t)next;
    uint16_t done = *H(me + F_DONE);
    if (S8(list + L_LAST) < next) {
        *B(me + F_STATE) = (uint8_t)(*B(me + F_STATE) + 1);
        *B(me + F_STEP) = 0;
        *H(me + F_DONE) = (uint16_t)((int16_t)done | 4);
        return;
    }
    *B(me + F_STATE) = 1;
    *B(me + F_STEP) = 0;
    *H(me + F_DONE) = (uint16_t)((int16_t)done & 0x1F8);
    *B(me + F_CHOSEN) = (uint8_t)(S8(me + F_CHOSEN) & 0x1F8);
    gaddr m = member(list);
    *B(m + L_CHAR) = *B(me + F_CHARACTER);
    *B(m + L_ISM) = *B(me + F_ISM);
    *B(m + L_BOX) = *B(me + F_BOX);
}

/* ---- states 4-9 ---- */

#define STEPS_4        0x08A2B948u
#define STEPS_5        0x08A2B960u
#define STEPS_6        0x08A2B954u
#define STEPS_7        0x08A2B93Cu
#define STEPS_8        0x08A2B96Cu
#define SPEEDS_B       0x08A2B3E0u   /* u8 by GAME + 124 + GAME + 118 - 1: BATTLE + 22 */
#define RANDOM_STAGES  0x08A2B3E6u   /* s8 by stage choice - 1, or by a random number & 0x3F for RANDOM */
#define G_SPEED_PICK   124           /* u8: bit 0 the speed choice */
#define G_STAGE        193           /* s8: 0 RANDOM, 1-38 */
#define G_STAGE_SHOWN  194           /* s8: the stage row is up (one fighter chooses for both) */

void f_088A3DE8(Cpu *c); void f_088A3EF8(Cpu *c); void f_088A3E80(Cpu *c); void f_08821368(Cpu *c);
void f_088969FC(Cpu *c);   /* (fighter): the choice counted (cursor.c) */

/* A state's step by + 5 from its table, second kind (the handler in a2, the table in a3). */
static void state_step_b(Cpu *c, gaddr table) {
    gaddr fn = *W(table + *B(ARG(0) + F_STEP) * 4u);
    ARG(2) = fn; ARG(3) = table;
    rt_call_indirect(c, fn);
}

/* A row's panel, kind `kind`, for the fighter (no timer), with its parts done (+ 424's low byte, or
   with `high` its high byte). */
static void panel_only(Cpu *c, gaddr me, uint32_t kind, int high) {
    gaddr t = CALL2(f_08823338, 0xA, kind & 0xFF);
    if (t == 0) return;
    *W(t + 124) = me;
    *B(t + 140) = (uint8_t)(high ? S16(me + F_DONE) >> 8 : S16(me + F_DONE));
}

static void step_by(gaddr me, int n) { *B(me + F_STEP) = (uint8_t)(*B(me + F_STEP) + n); }
static void state_done(gaddr me, uint16_t bit) {
    *H(me + F_DONE) = (uint16_t)(S16(me + F_DONE) | bit);
    *B(me + F_STATE) = (uint8_t)(*B(me + F_STATE) + 1);
    *B(me + F_STEP) = 0;
}

/* State 4's enter (0x088A3F98): done (0x10) on to the next state; otherwise its panel (kind 4, or 9 in
   modes 13 / 19, plus the box's side). */
static void state4_enter(Cpu *c, gaddr me) {
    *H(me + F_TIMER) = WAIT_CHOICE_B;
    if (S16(me + F_DONE) & 0x10) { *B(me + F_STATE) = (uint8_t)(*B(me + F_STATE) + 1); return; }
    step_by(me, 1);
    uint32_t right = CALL1(f_088A4EB4, me);
    int8_t mode = S8(GAME + G_MODE);
    panel_only(c, me, (mode == MODE_13 || mode == MODE_19 ? 9 : 4) + right, 0);
}

/* State 5's enter (0x088A4410): for a team (mode 6, Free Battle's kind 2) its panel (kind 0x11 plus
   the side, + 424's high byte) and the time; otherwise straight to its last step. */
static void state5_enter(Cpu *c, gaddr me) {
    uint32_t right = CALL1(f_088A4EB4, me);
    if (!team_kind()) { step_by(me, 2); return; }
    step_by(me, 1);
    panel_only(c, me, right + 0x11, 1);
    *H(me + F_TIMER) = WAIT_CHOICE_B;
}

/* State 6's enter (0x088A4210, the difficulty): only in Free Battle, for the fighter on the starter's
   side; skipped to the wait when the other has chosen and the layout isn't two players. */
static void difficulty_enter(Cpu *c, gaddr me, gaddr other) {
    uint32_t right = CALL1(f_088A4EB4, me);
    uint32_t side = S8(GAME + G_PRESENT) == 2 ? 0 : 1;
    if (S8(GAME + G_MODE) != MODE_FREE || right != side) { step_by(me, 2); return; }
    if ((S16(other + F_DONE) & 0x80) && S16(BATTLE + B_LAYOUT) != 0) { step_by(me, 2); return; }
    step_by(me, 1);
    panel_only(c, me, right + 0xF, 0);
}

/* State 6's choice (0x088A42E0): up / down step GAME + 190 round 0-7; an attack button chooses. */
static void difficulty_choose(Cpu *c, gaddr me) {
    uint32_t pressed = CALL1(f_088A507C, me);
    gaddr d = GAME + G_DIFFICULTY;
    if (pressed & 8) {
        *B(d) = (uint8_t)(S8(d) - 1);
        CALL3(f_0887C4CC, 0, SOUND_MOVE, 0xC0);
    } else if (pressed & 4) {
        *B(d) = (uint8_t)(S8(d) + 1);
        CALL3(f_0887C4CC, 0, SOUND_MOVE, 0xC0);
    }
    *B(d) = (uint8_t)(S8(d) + 8);
    int32_t v = S8(d);
    *B(d) = (uint8_t)(v >= 0 ? (v & 7) : -((-v) & 7));
    if (pressed & 0x3F0) {
        CALL0(f_088A4E90);
        step_by(me, 1);
    }
}

/* State 7's enter (0x088A3D0C, the speed): shown by the first fighter to get here (GAME + 20's high
   byte), with its panel; without a speed (GAME + 118) or already shown, straight to the wait. */
static void speed_enter(Cpu *c, gaddr me, gaddr other) {
    if (!(S16(me + F_DONE) & 8) && !(S16(GAME + G_SPEED) & 0xFF00)) {
        step_by(me, 1);
        *H(GAME + G_SPEED) = (uint16_t)(S16(GAME + G_SPEED) | 0x101);
        *H(me + F_TIMER) = WAIT_CHOICE_B;
        panel_only(c, me, 3, 0);
        CALL2(f_088A3DE8, me, other);
        return;
    }
    if (S8(GAME + G_SPEED_BASE) == 0) {
        int16_t v = S16(GAME + G_SPEED);
        if ((v & 0xFF00) == 0) *H(GAME + G_SPEED) = (uint16_t)(v | 0x101);
    }
    *H(me + F_TIMER) = 1;
    CALL2(f_088A3EF8, me, other);
}

/* The speed chosen (0x088A3E80): BATTLE + 22 from SPEEDS_B. */
static void speed_chosen(Cpu *c, gaddr me) {
    step_by(me, 1);
    uint32_t k = (uint8_t)(uint16_t)(*B(GAME + G_SPEED_PICK) + S8(GAME + G_SPEED_BASE) - 1);
    *B(BATTLE + BT_SPEED) = *B(SPEEDS_B + k);
    *B(me + F_CHOSEN) = (uint8_t)(S8(me + F_CHOSEN) | 4);
    *H(me + F_TIMER) = 8;
    CALL0(f_088A4E90);
}

/* State 7's choice (0x088A3DE8): an attack button (or, network, time) chooses; up / down switch. */
static void speed_choose(Cpu *c, gaddr me) {
    if (CALL1(f_088A21C4, me) != 0) { CALL1(f_088A3E80, me); return; }
    int32_t pressed = (int16_t)CALL1(f_088A507C, me);
    if (pressed & 0x3F0) { CALL1(f_088A3E80, me); return; }
    if (!(pressed & 0xC)) return;
    CALL3(f_0887C4CC, 0, SOUND_MOVE, 0xC0);
    *B(GAME + G_SPEED_PICK) = (uint8_t)(*B(GAME + G_SPEED_PICK) ^ 1);
}

/* State 7's wait (0x088A3EF8): then done; outside Training and Free Battle the stage's state too. */
static void speed_wait(gaddr me) {
    int16_t t = (int16_t)(S16(me + F_TIMER) - 1);
    *H(me + F_TIMER) = (uint16_t)t;
    if (t != 0) return;
    *B(me + F_STATE) = (uint8_t)(*B(me + F_STATE) + 1);
    *B(me + F_STEP) = 0;
    *H(me + F_DONE) = (uint16_t)(S16(me + F_DONE) | 8);
    int8_t mode = S8(GAME + G_MODE);
    if (mode != MODE_TRAINING && mode != MODE_FREE) *B(me + F_STATE) = (uint8_t)(*B(me + F_STATE) + 1);
}

/* State 8's enter (0x088A45B8, the stage): done, or already up for the other fighter: the next
   state; otherwise up (GAME + 194), with its panel. */
static void stage_enter(Cpu *c, gaddr me) {
    *H(me + F_TIMER) = WAIT_CHOICE_B;
    if ((S16(me + F_DONE) & 0x40) || S8(GAME + G_STAGE_SHOWN) != 0) { state_done(me, 0x40); return; }
    step_by(me, 1);
    *B(GAME + G_STAGE_SHOWN) = 1;
    panel_only(c, me, 8, 0);
}

/* State 8's choice (0x088A4650): up / down go round the stages (0 RANDOM, 1-38); an attack button (or,
   network, time) chooses: BATTLE + 24. */
static void stage_choose(Cpu *c, gaddr me) {
    int chosen = CALL1(f_088A21C4, me) != 0;
    int32_t pressed = 0;
    if (!chosen) { pressed = (int16_t)CALL1(f_088A507C, me); chosen = (pressed & 0x3F0) != 0; }
    gaddr st = GAME + G_STAGE;
    if (chosen) {
        step_by(me, 1);
        *B(me + F_CHOSEN) = (uint8_t)(S8(me + F_CHOSEN) | 0x40);
        *H(me + F_TIMER) = 8;
        *H(BATTLE + 24) = (uint16_t)(int16_t)S8(st);
        CALL0(f_088A4E90);
    } else if (pressed & 4) {
        CALL3(f_0887C4CC, 0, SOUND_MOVE, 0xC0);
        *B(st) = (uint8_t)(S8(st) + 1);
        if (S8(st) >= 39) *B(st) = 0;
    } else if (pressed & 8) {
        CALL3(f_0887C4CC, 0, SOUND_MOVE, 0xC0);
        *B(st) = (uint8_t)(S8(st) - 1);
        if (S8(st) < 0) *B(st) = 0x26;
    }
}

/* State 9 (0x088A47A0): the fighter is done, once (GAME + 10); unless it fights already (GAME + 57),
   BATTLE + 0 and + 100 the stage (RANDOM draws one), and the choice counted. */
static void fighter_done(Cpu *c, gaddr me) {
    uint16_t bit = (uint16_t)(1u << (S8(me + F_SLOT) & 31));
    uint16_t done = *H(GAME + G_DONE);
    if (done & bit) return;
    *H(GAME + G_DONE) = (uint16_t)(done | bit);
    if (S8(GAME + G_FIGHTS) & bit) return;
    int8_t stage = S8(GAME + G_STAGE);
    int32_t v;
    if (stage == 0) v = S8(RANDOM_STAGES + (CALL0(f_08821368) & 0x3F));
    else v = S8(RANDOM_STAGES + (uint32_t)(int32_t)stage - 1);
    *H(BATTLE + 0) = (uint16_t)v;
    *H(BATTLE + 100) = (uint16_t)v;
    CALL1(f_088969FC, me);
}

/* The frame's one-line handlers */
static void colours_two(Cpu *c, gaddr a, gaddr b) { CALL2(f_088A1ED8, a, b); }

SFA_FUNC(088A0664, game_bselect_step)        { SELECT_FRAME(0x20, run_step(c, STEPS, *H(GAME + G_SUB))); }
SFA_FUNC(088A06A4, game_bselect_start_step)  { SELECT_FRAME(0x20, start_step(c, ARG(0))); }
SFA_FUNC(088A13F8, game_bselect_frame_step)  { SELECT_FRAME(0x20, frame_step(c, ARG(0), ARG(1))); }
SFA_FUNC(088A1478, game_bselect_first_frame) { first_frame(ARG(0)); }
SFA_FUNC(088A5B38, game_bselect_frame)       { SELECT_FRAME(0x50, screen_frame(c, ARG(0), ARG(1))); }
SFA_FUNC(088A14B0, game_bselect_title)       { SELECT_FRAME(0x30, title(c, ARG(0))); }
SFA_FUNC_WRAPPED(088A1548, game_bselect_speed, selectscreen_speed) { SELECT_FRAME(0x30, speed_line(c, ARG(0))); }
SFA_FUNC(088A160C, game_bselect_stage_line)  { SELECT_FRAME(0x30, stage_line(c, ARG(0))); }
/* (EDIT MODE shows the entries too with Enhanced saves, to edit one and save it back: saves_edit_entries_shown) */
SFA_FUNC_WRAPPED(088A06D8, game_bselect_names_shown, saves_edit_entries_shown) { RETURN(names_shown()); }
SFA_FUNC(088A167C, game_bselect_entry_names) { SELECT_FRAME(0x40, entry_names(c)); }
SFA_FUNC(088A1D30, game_bselect_expected) {
    int32_t r;
    SELECT_FRAME(0x10, r = expected_done(c, ARG(0), ARG(1)));
    if (r >= 0) RETURN(r);
}
SFA_FUNC(088A21C4, game_bselect_net_timeout) { int r; SELECT_FRAME(0x20, r = network_time_out(c, ARG(0))); RETURN(r); }
SFA_FUNC(088A225C, game_bselect_cursor)      { SELECT_FRAME(0x20, fighter_cursor(c, ARG(0), ARG(1), ARG(2))); }
SFA_FUNC(088A1828, game_bselect_training_turn) { training_turn(ARG(0), ARG(1)); }
SFA_FUNC_WRAPPED(088A5174, game_bselect_box_driver, selectscreen_box_driver) { RETURN(box_driver(ARG(0))); }
SFA_FUNC_WRAPPED(088A60F8, game_bselect_fighter_box, ism_presentation_bselect_box) { SELECT_FRAME(0x60, fighter_box(c, ARG(0), ARG(1))); }
SFA_FUNC(088A2578, game_bselect_difficulty)  { SELECT_FRAME(0x30, box_difficulty(c, ARG(0))); }
SFA_FUNC_WRAPPED(088A4D30, game_bselect_style_line, anthology_bselect_style_line) { SELECT_FRAME(0x40, box_style(c, ARG(0), ARG(1) & 0xFFFF)); }
SFA_FUNC_WRAPPED(088A6A10, game_bselect_grid, i_ism_select_bselect_grid) { SELECT_FRAME(0x30, bselect_grid(c, ARG(0), ARG(1), ARG(2))); }
SFA_FUNC(088A2480, game_bselect_team_lines)  { SELECT_FRAME(0x40, box_team(c, ARG(0))); }
SFA_FUNC(088A5600, game_bselect_free_turn)  { SELECT_FRAME(0x30, free_battle_turn(c, ARG(0), ARG(1), ARG(2))); }
SFA_FUNC(088A1AB8, game_bselect_cursors_on)  { SELECT_FRAME(0x20, cursors_on(c, ARG(0), ARG(1), ARG(2))); }
SFA_FUNC(088A1F38, game_bselect_x_ism)       { x_ism(ARG(0)); }
SFA_FUNC(088A1ED8, game_bselect_next_colours) { next_colours(ARG(0), ARG(1)); }
SFA_FUNC(088A1CE8, game_bselect_colours_two) { SELECT_FRAME(0x20, colours_two(c, ARG(2), ARG(3))); }
SFA_FUNC(088A1D08, game_bselect_survival_reset) { survival_reset(ARG(0), ARG(1), ARG(2)); }
SFA_FUNC(088A08E4, game_bselect_start_0)    { SELECT_FRAME(0x40, start_0(c, ARG(0), ARG(1))); }
SFA_FUNC(088A078C, game_bselect_entry_boxes) { SELECT_FRAME(0x30, entry_boxes(c)); }
SFA_FUNC(088A0ADC, game_bselect_start_1)    { SELECT_FRAME(0x40, start_1(c, ARG(0), ARG(1))); }
SFA_FUNC(088A0CE4, game_bselect_start_2)    { SELECT_FRAME(0x10, start_2(c, ARG(0))); }
SFA_FUNC(088A0D44, game_bselect_start_3)    { SELECT_FRAME(0x10, start_3(c, ARG(0))); }
SFA_FUNC(088A1F98, game_bselect_end)        { SELECT_FRAME(0x20, end_step(c, ARG(0), ARG(1))); }
SFA_FUNC(088A283C, game_bselect_place)      { place_of(ARG(0), ARG(1), ARG(2)); }
SFA_FUNC(088A6C74, game_bselect_fighter_setup) { SELECT_FRAME(0x30, fighter_setup(c, ARG(0), (int8_t)ARG(1))); }
SFA_FUNC(088A4874, game_bselect_make_tasks) { SELECT_FRAME(0x40, make_tasks(c)); }
SFA_FUNC(088A2808, game_bselect_state_1)    { SELECT_FRAME(0x20, state_step(c, STEPS_1)); }
SFA_FUNC(088A3414, game_bselect_state_2)    { SELECT_FRAME(0x20, state_2_step(c)); }
SFA_FUNC(088A37F8, game_bselect_state_3)    { SELECT_FRAME(0x20, state_step(c, STEPS_3)); }
SFA_FUNC(088A507C, game_bselect_pad_pressed) { uint32_t r; SELECT_FRAME(0x30, r = driving_pad(c, ARG(0), 1)); RETURN(r); }
SFA_FUNC(088A5100, game_bselect_pad_held)   { uint32_t r; SELECT_FRAME(0x30, r = driving_pad(c, ARG(0), 0)); RETURN(r); }
SFA_FUNC(088A4E90, game_bselect_sound_choose) { SELECT_FRAME(0x20, sound_choose(c)); }
SFA_FUNC(088A4EB4, game_bselect_box_right)  { RETURN(box_on_right(ARG(0))); }
/* (anthology_select.c: TYPE, MODE with the S-ISMs, MANUAL / AUTO in Survival and Training) */
SFA_FUNC_WRAPPED(088A2870, game_bselect_char_enter, anthology_bselect_character) { SELECT_FRAME(0x20, character_enter(c, ARG(0), ARG(1), ARG(2))); }
SFA_FUNC(088A29B4, game_bselect_char_move)  { SELECT_FRAME(0x20, character_move(c, ARG(0), ARG(1), ARG(2))); }
SFA_FUNC(088A2FDC, game_bselect_char_chosen) { SELECT_FRAME(0x20, character_chosen(c, ARG(0), ARG(2))); }
SFA_FUNC(088A2D94, game_bselect_as_himself) { SELECT_FRAME(0x30, as_himself(c, ARG(0))); }
SFA_FUNC(088A315C, game_bselect_char_wait)  { character_wait(ARG(0), ARG(2)); }
SFA_FUNC(088A4E30, game_bselect_style_flags) { style_flags(ARG(0)); }
SFA_FUNC_WRAPPED(088A34A8, game_bselect_style_enter, anthology_bselect_style_enter) { SELECT_FRAME(0x30, style_enter(c, ARG(0), ARG(1), ARG(2))); }
SFA_FUNC_WRAPPED(088A35E4, game_bselect_style_choose, anthology_bselect_style_choose) { SELECT_FRAME(0x30, style_choose(c, ARG(0))); }
SFA_FUNC(088A373C, game_bselect_style_wait) { row_wait(ARG(0), 2); }
SFA_FUNC(088A3AA0, game_bselect_ism_chosen) { SELECT_FRAME(0x10, ism_chosen(c, ARG(0))); }
SFA_FUNC_WRAPPED(088A382C, game_bselect_ism_enter, anthology_bselect_ism_enter) { SELECT_FRAME(0x20, ism_enter(c, ARG(0), ARG(1), ARG(2))); }
SFA_FUNC_WRAPPED(088A3914, game_bselect_ism_choose, anthology_bselect_ism_choose) { SELECT_FRAME(0x20, ism_choose(c, ARG(0), ARG(1), ARG(2))); }
SFA_FUNC(088A4C68, game_bselect_ism_character) { ism_character(ARG(0), ARG(1)); }
SFA_FUNC(088A39CC, game_bselect_shared_ism) { shared_ism(ARG(0), ARG(1)); RETURN(0); }
SFA_FUNC(088A3B70, game_bselect_ism_wait)   { SELECT_FRAME(0x20, ism_wait(c, ARG(0), ARG(1), ARG(2))); }
SFA_FUNC(088A3F64, game_bselect_state_4)    { SELECT_FRAME(0x20, state_step_b(c, STEPS_4)); }
SFA_FUNC(088A43DC, game_bselect_state_5)    { SELECT_FRAME(0x20, state_step(c, STEPS_5)); }
SFA_FUNC(088A41DC, game_bselect_state_6)    { SELECT_FRAME(0x20, state_step_b(c, STEPS_6)); }
SFA_FUNC(088A3CD8, game_bselect_state_7)    { SELECT_FRAME(0x20, state_step_b(c, STEPS_7)); }
SFA_FUNC(088A4584, game_bselect_state_8)    { SELECT_FRAME(0x20, state_step_b(c, STEPS_8)); }
SFA_FUNC(088A3F98, game_bselect_state4_enter) { SELECT_FRAME(0x20, state4_enter(c, ARG(0))); }
SFA_FUNC(088A4410, game_bselect_state5_enter) { SELECT_FRAME(0x20, state5_enter(c, ARG(0))); }
SFA_FUNC(088A4564, game_bselect_state5_done) { *H(ARG(0) + F_DONE) = (uint16_t)(S16(ARG(0) + F_DONE) | 0x100); *B(ARG(0) + F_STATE) = (uint8_t)(*B(ARG(0) + F_STATE) + 1); *B(ARG(0) + F_STEP) = 0; }
SFA_FUNC(088A4210, game_bselect_diff_enter) { SELECT_FRAME(0x20, difficulty_enter(c, ARG(0), ARG(1))); }
SFA_FUNC(088A42E0, game_bselect_diff_choose) { SELECT_FRAME(0x20, difficulty_choose(c, ARG(0))); }
SFA_FUNC(088A43BC, game_bselect_diff_done)  { state_done(ARG(0), 0x80); }
SFA_FUNC(088A3D0C, game_bselect_speed_enter) { SELECT_FRAME(0x20, speed_enter(c, ARG(0), ARG(1))); }
SFA_FUNC(088A3DE8, game_bselect_speed_choose) { SELECT_FRAME(0x20, speed_choose(c, ARG(0))); }
SFA_FUNC(088A3E80, game_bselect_speed_chosen) { SELECT_FRAME(0x10, speed_chosen(c, ARG(0))); }
SFA_FUNC(088A3EF8, game_bselect_speed_wait) { speed_wait(ARG(0)); }
SFA_FUNC(088A45B8, game_bselect_stage_enter) { SELECT_FRAME(0x20, stage_enter(c, ARG(0))); }
SFA_FUNC(088A4650, game_bselect_stage_choose) { SELECT_FRAME(0x20, stage_choose(c, ARG(0))); }
SFA_FUNC(088A4760, game_bselect_stage_wait) { row_wait(ARG(0), 0x40); }
SFA_FUNC(088A47A0, game_bselect_fighter_done) { SELECT_FRAME(0x30, fighter_done(c, ARG(0))); }

/* ---- a colour not yet taken ---- */

#define F_CHARACTER_BS 338
#define F_COLOUR_BS    376
#define F_439_BS       439
#define COLOURS_TAKEN  0x08B02718u   /* by character: a bit for each of the six colours */

/* (fighter, list): the character put in the list (+3 + its count +1), and the first colour from +376
   on that the character has not taken yet; it and +439 go to +9 / +12 of the list's place. */
SFA_FUNC(088A377C, take_free_colour) {
    gaddr fighter = ARG(0), list = ARG(1);
    int32_t character = S8(fighter + F_CHARACTER_BS);
    *B(list + (uint32_t)(int32_t)S8(list + 1) + 3) = (uint8_t)character;
    gaddr taken = COLOURS_TAKEN + (uint32_t)character;
    uint32_t bits = *B(taken);
    int32_t colour = S8(fighter + F_COLOUR_BS);
    uint32_t bit = 1u << (colour & 31);
    for (int j = 0; j < 6 && (bits & bit) != 0; j++) {
        if (++colour >= 6) colour -= 6;
        bit = 1u << (colour & 31);
    }
    *B(taken) = (uint8_t)(bits | bit);
    gaddr at = list + (uint32_t)(int32_t)S8(list + 1);
    *B(at + 9) = (uint8_t)colour;
    *B(at + 12) = (uint8_t)S8(fighter + F_439_BS);
    RETURN(0);
}

/* ---- a choice of two ---- */

#define F_CHOICE_441   441           /* s8: 0 or 1 */

void f_088A21C4(Cpu *c);   /* (): the network's time is out */
void f_088A507C(Cpu *c);   /* (player): its pad's new presses */
void f_088A4E90(Cpu *c);   /* (): the choose sound */

/* (player): a choice of two moved by the pad (up / down), and on any button (or the network's time
   out) the choose sound and the next step. */
SFA_FUNC(088A44B8, bselect_choice_441) {
    gaddr me = ARG(0);
    f_088A21C4(c);
    int done = RESULT != 0;
    if (!done) {
        ARG(0) = me; f_088A507C(c);
        uint32_t pressed = RESULT;
        int32_t choice = S8(me + F_CHOICE_441), moved;
        if (pressed & 8) { *B(me + F_CHOICE_441) = (uint8_t)(choice - 1); moved = S8(me + F_CHOICE_441) + 2; }
        else if (pressed & 4) { *B(me + F_CHOICE_441) = (uint8_t)(choice + 1); moved = S8(me + F_CHOICE_441) + 2; }
        else moved = choice + 2;
        *B(me + F_CHOICE_441) = (uint8_t)moved;
        int32_t n = S8(me + F_CHOICE_441);
        *B(me + F_CHOICE_441) = (uint8_t)(n >= 0 ? n & 1 : -(n & 1));
        ARG(1) = pressed;
        ARG(0) = pressed & 0x3F0;
        done = (pressed & 0x3F0) != 0;
    }
    if (!done) return;
    f_088A4E90(c);
    *B(me + 5) = (uint8_t)(*B(me + 5) + 1);
}

#include "../guest_mem.h"

void f_08821F9C(Cpu *c);
void f_08823BEC(Cpu *c);
void f_0882EACC(Cpu *c);
void f_088A3AE0(Cpu *c);
void f_088A4E90(Cpu *c);

/* The end of a routine with s0..s3 kept at +0..+12 and the return address at +16 (0x20 frame):
   s0's +386 takes a1's, and a1's +338 is returned. */
SFA_FUNC(088A2BB4, tail_copy_386_return_338) {
    ARG(0) = (uint32_t)S8(ARG(1) + 386);
    *B(c->r[16] + 386) = (uint8_t)ARG(0);
    RETURN((uint32_t)S8(ARG(1) + 338));
    c->r[16] = *W(c->r[29]); c->r[17] = *W(c->r[29] + 4); c->r[18] = *W(c->r[29] + 8);
    c->r[19] = *W(c->r[29] + 12); c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): unless the mode byte at 0x08E75982 is 3 or 14, its +439 becomes 1 and +386 is
   cleared. */
SFA_FUNC(088A2D18, fighter_439_unless_mode) {
    ARG(1) = (uint32_t)S8(0x08E75910u + 114);
    if (ARG(1) == 3) { return; }
    int skip = ARG(1) == 14;
    if (skip) return;
    *B(ARG(0) + 439) = 1;
    *B(ARG(0) + 386) = 0;
}

/* The end of a routine with s0..s2 kept (0x20 frame): 0x0882EACC (s0, s1), s0's +41 cleared,
   0x08823BEC (s0, s1), then 0x08821F9C. */
SFA_FUNC(088A20F8, tail_eacc_3bec_1f9c) {
    ARG(0) = c->r[16]; ARG(1) = c->r[17];
    call(c, f_0882EACC, 0x088A2104u);
    *B(c->r[16] + 41) = 0;
    ARG(0) = c->r[16]; ARG(1) = c->r[17];
    call(c, f_08823BEC, 0x088A2114u);
    call(c, f_08821F9C, 0x088A211Cu);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (obj): its +5 one up, bit 3 set in its +78, +82 = 8, then 0x088A4E90 (0x10 frame, the return
   address at +0). */
SFA_FUNC(088A4164, obj_5_up_78_then_a4e90) {
    frame_ra_in_at(c, 0x10, 0);
    ARG(2) = (uint32_t)S8(ARG(0) + 78);
    *B(ARG(0) + 5) = (uint8_t)(*B(ARG(0) + 5) + 1u);
    ARG(1) = ARG(2) | 8;
    ARG(2) = 8;
    *B(ARG(0) + 78) = (uint8_t)ARG(1);
    *H(ARG(0) + 82) = 8;
    call(c, f_088A4E90, 0x088A4190u);
    frame_out_at(c, 0x10, 0);
}

/* The end of a routine with s0..s2 kept (0x20 frame; s0 a record, s2 a fighter): with bits 2..3 of
   a0, 0x088A3AE0 (s2, a0 as a half-word); then the record's byte at +6 + its +1 takes the fighter's
   +386. */
SFA_FUNC(088A3990, tail_a3ae0_note_386) {
    ARG(1) = ARG(0) & 0xC;
    int any = ARG(1) != 0;
    ARG(1) = ARG(0) & 0xFFFF;
    if (any) { ARG(0) = c->r[18]; call(c, f_088A3AE0, 0x088A39A4u); }
    ARG(0) = c->r[16] + (uint32_t)S8(c->r[16] + 1);
    ARG(1) = (uint32_t)S8(c->r[18] + 386);
    *B(ARG(0) + 6) = (uint8_t)ARG(1);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}



/* (n): where n (as a byte) is in the list at 0x08A2B594 (each entry's low seven bits), as a signed
   byte; the list is assumed to hold it. */
SFA_FUNC(088A0E6C, index_in_b594) {
    ARG(1) = 0x08A2B594u;
    ARG(3) = ARG(0) & 0xFF;
    ARG(0) = (uint32_t)S8(ARG(1)) & 0x7F;
    ARG(2) = 0;
    for (;;) {
        RETURN(ARG(2) << 24);
        if (ARG(0) == ARG(3)) break;
        ARG(1) += 1;
        ARG(0) = (uint32_t)S8(ARG(1));
        ARG(2) += 1;
        ARG(0) &= 0x7F;
    }
    RETURN((uint32_t)((int32_t)RESULT >> 24));
}

/* (rec): its +16 count one down; at zero its step (+4, a half-word) goes one up and +18, +16 and +6
   are cleared. */
SFA_FUNC(088A13BC, count_16_then_next_step) {
    ARG(1) = (uint32_t)S16(ARG(0) + 16) - 1u;
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 16) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 16);
    if (ARG(1) != 0) return;
    ARG(1) = *H(ARG(0) + 4);
    *H(ARG(0) + 18) = 0;
    ARG(1) += 1;
    *H(ARG(0) + 4) = (uint16_t)ARG(1);
    *H(ARG(0) + 16) = 0;
    *H(ARG(0) + 6) = 0;
}



/* (obj): its count at +82 one down; when it runs out, the next step (+4, +5 cleared) and bit 4 of +424 set. */
SFA_FUNC(088A419C, count_82_then_424) {
    ARG(1) = (uint32_t)S16(ARG(0) + 82) - 1;
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 16);
    if (ARG(1) != 0) return;
    ARG(1) = *B(ARG(0) + 4) + 1u;
    ARG(2) = (uint32_t)S16(ARG(0) + 424);
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    *B(ARG(0) + 5) = 0;
    ARG(1) = ARG(2) | 0x10;
    *H(ARG(0) + 424) = (uint16_t)ARG(1);
}



/* (fighter, n): for n below 3 the second fighter (0x092E4338), for n 3 the third (0x092E47D0): when
 * it is that one, +439 = 1 and +386 cleared. */
SFA_FUNC(088A2CFC, fighter_439_by_slot) {
    ARG(2) = (int32_t)ARG(1) < 3;
    ARG(1) = (int32_t)ARG(1) < 4;
    if (ARG(2) != 0) ARG(1) = 0x092E4338u;
    else {
        int three = ARG(1) != 0;
        ARG(1) = 0x092E0000u;
        if (!three) return;
        ARG(1) = 0x092E47D0u;
    }
    int other = ARG(0) != ARG(1);
    if (other) return;
    *B(ARG(0) + 439) = 1;
    *B(ARG(0) + 386) = 0;
}



/* (fighter, k): +448 and +338 = k, +376 and +449 = 2, +429, +81, +438 and the steps cleared; when bit 1
 * of its +337 is set, +112 = 0x12 and +424 gets 0x12. */
SFA_FUNC(088A0E18, reset_steps_by_k) {
    *B(ARG(0) + 448) = (uint8_t)ARG(1);
    *B(ARG(0) + 338) = (uint8_t)ARG(1);
    *B(ARG(0) + 376) = 2;
    *B(ARG(0) + 449) = 2;
    *B(ARG(0) + 429) = 0;
    *B(ARG(0) + 81) = 0;
    *B(ARG(0) + 438) = 0;
    *B(ARG(0) + 6) = 0;
    ARG(1) = (uint32_t)S8(ARG(0) + 337);
    *B(ARG(0) + 5) = 0;
    ARG(1) &= 2;
    *B(ARG(0) + 4) = 0;
    if (ARG(1) == 0) return;
    ARG(1) = (uint32_t)S16(ARG(0) + 424);
    *H(ARG(0) + 112) = 0x12;
    ARG(1) |= 0x12;
    *H(ARG(0) + 424) = (uint16_t)ARG(1);
}



/* The end of a search with the fighter in s0 (s0..s4 kept, 0x30 frame): when bit 3 of s4 is set, s3
 * steps down (wrapping to s1 below zero) until a bit of the mask s2 is set at it; +438 = s3. */
SFA_FUNC(088A36E4, tail_find_bit_down_438) {
    ARG(0) = c->r[20] & 8;
    int skip = ARG(0) == 0;
    ARG(0) = 1;
    if (!skip) {
        ARG(1) = c->r[19] - 1;
        for (;;) {
            ARG(2) = c->r[19];
            c->r[19] = (uint32_t)((int32_t)(ARG(1) << 16) >> 16);
            if (ARG(2) == 0) c->r[19] = c->r[17];
            ARG(1) = ARG(0) << (c->r[19] & 31);
            ARG(1) = c->r[18] & ARG(1);
            int none = ARG(1) == 0;
            ARG(1) = c->r[19] - 1;
            if (!none) break;
        }
    }
    *B(c->r[16] + 438) = (uint8_t)c->r[19];
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[20] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}



/* (id): the one of the four fighters (0x092E3EA0 on, 0x498 apart) whose +775 is id, else the first
 * (leaf, the four kept in a 0x10 frame). */
SFA_FUNC(088A1A38, fighter_by_775) {
    frame_alloc(c, 0x10);
    ARG(1) = ARG(0) << 24;
    *W(frame_at(c, 0)) = 0x092E3EA0u;
    *W(frame_at(c, 4)) = 0x092E4338u;
    *W(frame_at(c, 8)) = 0x092E47D0u;
    ARG(0) = 0x092E4C68u;
    *W(frame_at(c, 12)) = ARG(0);
    ARG(1) = (uint32_t)((int32_t)ARG(1) >> 24);
    ARG(0) = 0;
    ARG(2) = 0;
    int more;
    do {
        RETURN(*W(frame_at(c, 0) + ARG(2)));
        ARG(2) = (uint32_t)S8(RESULT + 775);
        int found = ARG(2) == ARG(1);
        ARG(0) += 1;
        if (found) { frame_free(c, 0x10); return; }
        ARG(0) = (uint32_t)(int32_t)(int8_t)ARG(0);
        more = (int32_t)ARG(0) < 4;
        ARG(2) = ARG(0) << 2;
    } while (more);
    RETURN(*W(frame_at(c, 0)));
    frame_free(c, 0x10);
}



/* (): when at least three of the four bytes at 0x08A2B594 have bit 7 set, bit 7 set on each of them that
 * is 2 (leaf). */
SFA_FUNC(088A1248, mark_2s_when_three_marked) {
    uint32_t t0 = get_reg(c, R_T0);
    ARG(0) = 0x08A2B594u;
    ARG(2) = 0;
    ARG(1) = 0;
    ARG(3) = ARG(1) + ARG(0);
    int more;
    do {
        ARG(3) = (uint32_t)S8(ARG(3)) & 0x80;
        if (ARG(3) != 0) ARG(2) = (ARG(2) + 1) & 0xFF;
        ARG(1) = (ARG(1) + 1) & 0xFF;
        more = ARG(1) < 4u;
        ARG(3) = ARG(1) + ARG(0);
    } while (more);
    ARG(1) = (int32_t)ARG(2) < 3;
    int few = ARG(1) != 0;
    ARG(1) = 0;
    if (few) return;
    ARG(2) = 2;
    t0 = set_reg(c, R_T0, ARG(1) + ARG(0));
    do {
        ARG(3) = (uint32_t)S8(t0);
        int other = ARG(3) != ARG(2);
        ARG(3) |= 0x80;
        if (!other) *B(t0) = (uint8_t)ARG(3);
        ARG(1) = (ARG(1) + 1) & 0xFF;
        more = ARG(1) < 4u;
        t0 = set_reg(c, R_T0, ARG(1) + ARG(0));
    } while (more);
}



void f_08823338(Cpu *c);
void f_088A373C(Cpu *c);
void f_088A4EB4(Cpu *c);

/* (rec, a, b): with bit 1 of its +424, +82 = 1 and 0x088A373C (rec, a, b); else +6 cleared, +5 one up,
 * 0x08823338 (10, 0xB + 0x088A4EB4's answer) with the new object linked back (+124 the rec, +140 its +6)
 * and +82 = 0x258 (s0 kept, 0x20 frame). */
SFA_FUNC(088A31F8, by_424_373c_or_spawn_by_4eb4) {
    gaddr o = frame_x_in(c);
    ARG(3) = (uint32_t)S16(ARG(0) + 424);
    ARG(3) &= 2;
    ARG(0) = ARG(2);
    if (ARG(3) != 0) {
        ARG(2) = ARG(0);
        ARG(0) = 1;
        *H(o + 82) = 1;
        ARG(0) = o; call(c, f_088A373C, 0x088A322Cu);
        frame_s0_out(c); return;
    }
    ARG(0) = *B(o + 5);
    *B(o + 6) = 0;
    ARG(0) += 1;
    *B(o + 5) = (uint8_t)ARG(0);
    ARG(0) = o; call(c, f_088A4EB4, 0x088A324Cu);
    ARG(0) = RESULT << 24;
    ARG(0) = (uint32_t)((int32_t)ARG(0) >> 24);
    ARG(0) &= 0xFFFF;
    ARG(1) = (ARG(0) + 0xB) & 0xFF;
    ARG(0) = 0xA; call(c, f_08823338, 0x088A3268u);
    ARG(0) = RESULT;
    if (ARG(0) != 0) {
        *W(ARG(0) + 124) = o;
        ARG(1) = *B(o + 6);
        *B(ARG(0) + 140) = (uint8_t)ARG(1);
    }
    ARG(0) = 0x258;
    *H(o + 82) = 0x258;
    frame_s0_out(c);
}



/* (fighter): +439 = 1 and +386 cleared when the round's half at 0x092E1260 names it (0: unless the
 * byte at 0x08E75982 is 3 or 0xE; 1: the first fighter at 0x092E3EA0; 2: 0x092E4338; 3: 0x092E47D0)
 * (leaf). */
SFA_FUNC(088A2CCC, mark_439_by_round_56) {
    ARG(1) = (uint32_t)S16(0x092E1260u);
    int32_t v = (int32_t)ARG(1);
    ARG(2) = v < 2;
    int lo = ARG(2) != 0;
    ARG(2) = v < 3;
    uint32_t want;
    if (lo) {
        if (v < 0) return;
        ARG(1) = 0x08E70000u;
        if (v == 0) {
            ARG(1) = (uint32_t)S8(0x08E75982u);
            ARG(2) = 3;
            int three = ARG(1) == ARG(2);
            ARG(2) = 0xE;
            if (three) return;
            int e = ARG(1) == ARG(2);
            ARG(1) = 1;
            if (e) return;
            *B(ARG(0) + 439) = 1;
            *B(ARG(0) + 386) = 0;
            return;
        }
        want = 0x092E3EA0u;
    } else if (ARG(2) != 0) {
        ARG(1) = v < 4;
        want = 0x092E4338u;
    } else {
        ARG(1) = v < 4;
        int four = ARG(1) != 0;
        ARG(1) = 0x092E0000u;
        if (!four) return;
        want = 0x092E47D0u;
    }
    ARG(1) = want;
    int other = ARG(0) != ARG(1);
    if (other) return;
    *B(ARG(0) + 439) = 1;
    *B(ARG(0) + 386) = 0;
}



/* Two copies: the trio key of the three fighters (a0..a2), four bytes on the stack that start at -1
 * with each fighter's +775 at its slot +337, looked up in twelve five-byte rows of the table; the
 * matching row's fifth byte, or -1. */
static void match_trio_key_at(Cpu *c, uint32_t table) {
    c->r[29] -= 0x10;
    uint32_t sp = c->r[29];
    RETURN(0xFFFFFFFFu);
    for (int k = 0; k < 4; k++) *B(sp + k) = 0xFF;
    uint32_t f0 = ARG(0), f1 = ARG(1), f2 = ARG(2);
    c->r[8] = (uint32_t)S8(f1 + 337);
    ARG(1) = (uint32_t)S8(f1 + 775);
    *B(sp + (uint32_t)S8(f0 + 337)) = (uint8_t)S8(f0 + 775);
    ARG(3) = (uint32_t)S8(f2 + 337);
    ARG(2) = (uint32_t)S8(f2 + 775);
    *B(sp + c->r[8]) = (uint8_t)ARG(1);
    *B(sp + ARG(3)) = (uint8_t)ARG(2);
    c->r[9] = (uint32_t)S8(sp);
    c->r[8] = (uint32_t)S8(sp + 1);
    ARG(3) = (uint32_t)S8(sp + 2);
    ARG(2) = (uint32_t)S8(sp + 3);
    ARG(0) = table;
    ARG(1) = 0;
    c->r[10] = 0;
    for (;;) {
        c->r[10] = ARG(1) + c->r[10] + table;
        c->r[11] = (uint32_t)S8(c->r[10]);
        if (c->r[9] == c->r[11]) {
            c->r[11] = (uint32_t)S8(c->r[10] + 1);
            if (c->r[8] == c->r[11]) {
                c->r[11] = (uint32_t)S8(c->r[10] + 2);
                if (ARG(3) == c->r[11]) {
                    c->r[11] = (uint32_t)S8(c->r[10] + 3);
                    if (ARG(2) == c->r[11]) {
                        RETURN((uint32_t)S8(c->r[10] + 4));
                        c->r[29] += 0x10;
                        return;
                    }
                }
            }
        }
        ARG(1) = (uint32_t)(int32_t)(int8_t)(ARG(1) + 1);
        c->r[10] = ARG(1) << 2;
        if ((int32_t)ARG(1) >= 12) break;
    }
    c->r[29] += 0x10;
}

/* (three fighters): their trio key's entry in the table at 0x08A2B6E8, or -1. */
SFA_FUNC(088A18A0, trio_key_b6e8) {
    match_trio_key_at(c, 0x08A2B6E8u);
}

/* (three fighters): their trio key's entry in the table at 0x08A2B760, or -1. */
SFA_FUNC(088A196C, trio_key_b760) {
    match_trio_key_at(c, 0x08A2B760u);
}



/* a * b into lo/hi, the low word back. */
static uint32_t mul_lo(Cpu *c, uint32_t a, uint32_t b) {
    int64_t m = (int64_t)(int32_t)a * (int32_t)b;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    return c->lo;
}

/* (fighter): its 0x354-byte block (+337) at 0x09358528 copied from the +127 - 1 entry of 0x09519588,
 * +439 and +430 clear, +376 and +449 from the entry's +3, and +386 from its +2 (or -1 with +431 in mode 6
 * of 0x08E75910's +114, or 0x10 with 0x092E1228's +159 at 2); the entry kept at +144 of 0x08E75910. */
SFA_FUNC(088A2ED8, load_fighter_block) {
    uint32_t t4;
    uint32_t t0;
    set_reg(c, R_T2, (uint32_t)S8(ARG(0) + 127) - 1);
    t4 = mul_lo(c, (uint32_t)S8(ARG(0) + 337), 0x354) + 0x09358528u;
    set_reg(c, R_T1, mul_lo(c, (uint32_t)(int32_t)(int16_t)get_reg(c, R_T2), 0x354) + 0x09519588u);
    for (uint32_t k = 0; k < 0x354; k += 4) *W(t4 + k) = *W(get_reg(c, R_T1) + k);
    RETURN(0);
    set_reg(c, R_T3, get_reg(c, R_T1) + 0x350);
    t0 = *W(get_reg(c, R_T3));
    ARG(3) = (uint32_t)S8(get_reg(c, R_T1) + 3);
    *B(ARG(0) + 439) = 0;
    *B(ARG(0) + 376) = (uint8_t)ARG(3);
    *B(ARG(0) + 449) = (uint8_t)ARG(3);
    *B(ARG(0) + 430) = 0;
    ARG(2) = 0x08E75910u;
    t0 = (uint32_t)S8(ARG(2) + 114);
    int special = t0 == 6;
    if (!special && t0 == 0x10) special = S8(0x092E1228u + 159) == 2;
    ARG(1) = (uint32_t)S8(ARG(0) + 431);
    if (special && ARG(1) != 0) ARG(1) = 0xFFFFFFFFu;
    else ARG(1) = (uint32_t)S8(get_reg(c, R_T1) + 2);
    *B(ARG(0) + 386) = (uint8_t)ARG(1);
    *B(ARG(2) + 144) = (uint8_t)get_reg(c, R_T2);
}



void f_08822EAC(Cpu *c);
void f_08823338(Cpu *c);

/* (mode): the backdrop pieces: in mode 0 with 8 or more at +30451 of 0x09510000 eight 0x47 objects from
 * the 3-byte rows of 0x08A2B9BA (kind, -, +10), then 0x08823338 (0xA, 0); in other modes the side
 * blocks for +56 of 0x092E1228 (1 or 2) kept on the stack and with 15 or more fifteen 0x47 objects from
 * the 3-byte rows of 0x08A2B9D2 (kind, block index into +92, +10) (s0, s1 and ra kept at +28, 0x30
 * frame). */
SFA_FUNC(088A49F0, backdrop_pieces) {
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x30);
    ARG(1) = ARG(0);
    frame_keep_s(c, 28, 0);
    frame_keep_s(c, 32, 1);
    frame_keep_ra(c, 36);
    ARG(0) = (uint32_t)S8(0x09510000u + 30451);
    if (ARG(1) == 0) {
        if (!((int32_t)ARG(0) < 8)) {
            ARG(0) = 0x08A2B9BAu;
            for (s0 = set_s(c, 0, 8); s0 != 0; ) {
                ARG(1) = *B(ARG(0));
                s1 = set_s(c, 1, ARG(0) + 1);
                ARG(0) = 0x47;
                call(c, f_08822EAC, 0x088A4A38u);
                ARG(0) = s1 + 1;
                ARG(1) = *B(ARG(0));
                ARG(0) += 1;
                s0 = set_s(c, 0, s0 - (1));
                *B(RESULT + 10) = (uint8_t)ARG(1);
            }
        }
        ARG(0) = 0xA; ARG(1) = 0;
        call(c, f_08823338, 0x088A4A5Cu);
    } else {
        ARG(1) = (uint32_t)S16(0x092E1228u + 56);
        ARG(2) = 1;
        if (ARG(1) == ARG(2)) {
            *W(frame_at(c, 16)) = 0x092E3EA0u;
            *W(frame_at(c, 20)) = 0x092E47D0u;
            *W(frame_at(c, 24)) = 0x092E4C68u;
        }
        ARG(2) = 2;
        if (ARG(1) == ARG(2)) {
            *W(frame_at(c, 16)) = 0x092E4338u;
            *W(frame_at(c, 20)) = 0x092E47D0u;
            *W(frame_at(c, 24)) = 0x092E4C68u;
        }
        ARG(1) = 0x092E0000u;
        if (!((int32_t)ARG(0) < 15)) {
            ARG(0) = 0x08A2B9D2u;
            for (s0 = set_s(c, 0, 0xF); s0 != 0; ) {
                ARG(1) = *B(ARG(0));
                s1 = set_s(c, 1, ARG(0) + 1);
                ARG(0) = 0x47;
                call(c, f_08822EAC, 0x088A4AF0u);
                ARG(0) = *B(s1);
                ARG(1) = s1 + 1;
                ARG(2) = *W(frame_at(c, 0) + (ARG(0) << 2) + 16);
                ARG(0) = ARG(1) + 1;
                *W(RESULT + 92) = ARG(2);
                ARG(1) = *B(ARG(1));
                s0 = set_s(c, 0, s0 - (1));
                *B(RESULT + 10) = (uint8_t)ARG(1);
            }
        } else {
            ARG(0) = 0x08A30000u;
        }
    }
    frame_take_s(c, 28, 0);
    frame_take_s(c, 32, 1);
    frame_take_ra(c, 36);
    frame_free(c, 0x30);
}



void f_08823338(Cpu *c);
void f_0887C4CC(Cpu *c);
void f_088A21C4(Cpu *c);
void f_088A4E90(Cpu *c);
void f_088A4EB4(Cpu *c);
void f_088A507C(Cpu *c);
void f_088E376C(Cpu *c);

/* (key, slot): the order list of 0x08A2B594 (four slots, -1 empty, bit 0x80 locked): key 2 swaps the
 * slot with the nearest free entry before it, key 1 with the nearest after it (both only when the slot
 * and its partner slot ^ 1 are set); other keys lock the slot (bit 0x80) with sound 0x39 when bit 0x80
 * of the key and 0x088E376C allow (s0, s1 and ra kept at +16). */
SFA_FUNC(088A0EA8, order_list_key) {
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1);
    const uint32_t base = 0x08A2B594u;
    frame_alloc(c, 0x20);
    frame_keep_s(c, 20, 1);
    gaddr s1 = set_s(c, 1, ARG(0) & 0xFFFF);
    frame_keep_s(c, 16, 0);
    gaddr s0 = set_s(c, 0, (uint32_t)(int32_t)(int8_t)ARG(1));
    ARG(0) = 2;
    frame_keep_ra(c, 24);
    if (s1 == 2 || s1 == 1) {
        int up = s1 == 2;
        ARG(3) = up ? s0 - 1 : s0 + 1;
        if (up ? (int32_t)ARG(3) >= 0 : (int32_t)ARG(3) < 4) {
            ARG(2) = base;
            ARG(1) = s0 + ARG(2);
            ARG(0) = (uint32_t)S8(ARG(1));
            t0 = set_reg(c, R_T0, s0 ^ 1);
            if ((int32_t)ARG(0) >= 0) {
                t0 = set_reg(c, R_T0, (uint32_t)S8(t0 + ARG(2)));
                s0 = set_s(c, 0, 0xFFFFFFFFu);
                ARG(3) <<= 24;
                if (t0 != s0) {
                    ARG(3) = (uint32_t)((int32_t)ARG(3) >> 24);
                    int found = 0;
                    for (;;) {
                        t1 = set_reg(c, R_T1, ARG(3) + ARG(2));
                        t0 = set_reg(c, R_T0, (uint32_t)S8(t1));
                        if ((int32_t)t0 >= 0 || t0 == s0) { found = 1; break; }
                        ARG(3) = (uint32_t)(int32_t)(int8_t)(up ? ARG(3) - 1 : ARG(3) + 1);
                        if (up ? (int32_t)ARG(3) < 0 : !((int32_t)ARG(3) < 4)) break;
                    }
                    if (up) {
                        if (found && (int32_t)ARG(3) >= 0) {
                            *B(ARG(1)) = (uint8_t)t0;
                            *B(t1) = (uint8_t)ARG(0);
                        }
                    } else {
                        t0 = set_reg(c, R_T0, (int32_t)ARG(3) < 4);
                        ARG(2) = ARG(3) + ARG(2);
                        if (t0 != 0) {
                            ARG(3) = (uint32_t)S8(ARG(2));
                            *B(ARG(1)) = (uint8_t)ARG(3);
                            *B(ARG(2)) = (uint8_t)ARG(0);
                        }
                    }
                }
            }
        } else {
            ARG(2) = 0x08A30000u;
        }
    } else {
        call(c, f_088E376C, 0x088A0FE4u);
        t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1);
        ARG(0) = s1 & 0x80;
        if (RESULT != 0 && ARG(0) != 0) {
            ARG(1) = s0 + base;
            ARG(0) = (uint32_t)S8(ARG(1));
            int set = (int32_t)ARG(0) >= 0;
            ARG(0) |= 0x80;
            if (set) {
                *B(ARG(1)) = (uint8_t)ARG(0);
                ARG(0) = 0; ARG(1) = 0x39; ARG(2) = 0xC0;
                call(c, f_0887C4CC, 0x088A101Cu);
                t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1);
            }
        }
    }
    tail_s0_s1(c);
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1);
}

/* (cursor): the key (0x088A507C) when 0x088A21C4 takes or with a select key (0x3F0): in mode 0xD the
 * first press (+6) opens the 0x0A menu piece (kind 0xD + 0x088A4EB4's pick, +124 the cursor, +140) with
 * 600 at +82, the second closes it; elsewhere the cursor is done (+78 bit 4, +5 on, 8 at +82); both with
 * 0x088A4E90; the side keys (0xC) instead flip +79 or +81 (by +6) of the round's 0x09358410 block with
 * sound 0x38 (s0, s1 and ra kept at +16). */
SFA_FUNC(088A3298, cursor_key_step) {
    frame_open(c, 0x20, 16, 2, 24);
    uint32_t s0, s1;
    s0 = set_s(c, 0, ARG(0));
    call(c, f_088A507C, 0x088A32B0u);
    s1 = set_s(c, 1, (uint32_t)(int32_t)(int16_t)RESULT);
    ARG(0) = s0; call(c, f_088A21C4, 0x088A32C0u);
    int sel = RESULT != 0 || (s1 & 0x3F0) != 0;
    if (sel) {
        ARG(2) = (uint32_t)S8(0x08E75910u + 114);
        ARG(1) = 0xD;
        ARG(0) = *B(s0 + 6);
        if (ARG(2) == ARG(1) && ARG(0) == 0) {
            *B(s0 + 6) = 1;
            *B(s0 + 438) = 0;
            ARG(0) = s0; call(c, f_088A4EB4, 0x088A3304u);
            ARG(1) = ((uint32_t)(int32_t)(int8_t)RESULT + 0xD) & 0xFF;
            ARG(0) = 0xA;
            call(c, f_08823338, 0x088A331Cu);
            ARG(0) = RESULT;
            if (ARG(0) != 0) {
                *W(ARG(0) + 124) = s0;
                ARG(1) = *B(s0 + 6);
                *B(ARG(0) + 140) = (uint8_t)ARG(1);
            }
            ARG(0) = 0x258;
            *H(s0 + 82) = 0x258;
            call(c, f_088A4E90, 0x088A3370u);
        } else {
            int mode13 = ARG(2) == ARG(1);
            ARG(1) = (uint32_t)S8(s0 + 78) | 4;
            ARG(2) = *B(s0 + 5);
            *B(s0 + 78) = (uint8_t)ARG(1);
            *B(s0 + 438) = 0;
            *B(s0 + 5) = (uint8_t)(ARG(2) + 1);
            *B(s0 + 6) = mode13 ? 0 : (uint8_t)(ARG(0) + 1);
            ARG(0) = mode13 ? 8 : ARG(0) + 1;
            ARG(1) = 8;
            *H(s0 + 82) = 8;
            call(c, f_088A4E90, mode13 ? 0x088A3370u : 0x088A33A8u);
        }
    } else {
        ARG(0) = s1 & 0xC;
        if (ARG(0) != 0) {
            ARG(0) = 0; ARG(1) = 0x38; ARG(2) = 0xC0;
            call(c, f_0887C4CC, 0x088A33C4u);
            ARG(0) = *B(s0 + 6);
            ARG(1) = 0x09358410u;
            s0 = set_s(c, 0, (uint32_t)S16(0x092E1228u + 56) + ARG(1));
            uint32_t at = ARG(0) != 0 ? 81 : 79;
            ARG(0) = (uint32_t)S8(s0 + at) ^ 1;
            *B(s0 + at) = (uint8_t)ARG(0);
        }
    }
    frame_close(c, 0x20, 16, 2, 24);
}



void f_0880A6CC(Cpu *c);
void f_08821368(Cpu *c);
void f_088A167C(Cpu *c);
void f_088A1AB8(Cpu *c);
void f_088A1BA4(Cpu *c);
void f_088A1CE8(Cpu *c);
void f_088A1D08(Cpu *c);
void f_088A1D30(Cpu *c);
void f_088A1F38(Cpu *c);
void f_088A225C(Cpu *c);
void f_088A60F8(Cpu *c);
void f_088D6378(Cpu *c);
void f_088E348C(Cpu *c);

/* (fighter, rival): r2 its character; its +386 colour for the round when its side (by +56 of
 * 0x092E1228 in 0x08A2B584) is the one being set up (+105, or the frame parity +32 of 0x08E75910):
 * in mode 8 the rival's colour for the +145 side; with +429 a free random character (0x08A2B8BC,
 * available by +73 of 0x08A058A0, as 0x08A2B8E2); then -1 for +431, or (without +80 / +126 / +429) by
 * the frame and +81 from 0x08A2B8E8 (s0..s3 and ra kept at the 0x20 frame). */
SFA_FUNC(088A2AF4, round_colour_pick) {
    gaddr s3 = get_s(c, 3);
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    uint32_t t0 = get_reg(c, R_T0);
    frame_alloc(c, 0x20);
    *W(frame_at(c, 0)) = s0;
    s0 = set_s(c, 0, ARG(0));
    ARG(0) = 0x092E1228u;
    ARG(2) = (uint32_t)S8(s0 + 337);
    ARG(3) = (uint32_t)S16(ARG(0) + 56);
    t0 = set_reg(c, R_T0, 0x08A2B584u);
    ARG(3) = (ARG(3) << 2) + ARG(2);
    RETURN((uint32_t)S8(s0 + 338));
    ARG(3) = (uint32_t)(int32_t)(int8_t)*B(ARG(3) + t0);
    t0 = set_reg(c, R_T0, (uint32_t)S8(ARG(0) + 105));
    frame_keep_s(c, 4, 1);
    s1 = set_s(c, 1, 0x08E75910u);
    frame_keep_s(c, 8, 2);
    frame_keep_s(c, 12, 3);
    frame_keep_ra(c, 16);
    if (t0 == 0) {
        t0 = set_reg(c, R_T0, *B(s1 + 32) & 1);
        if (t0 != ARG(3)) goto out;
    }
    ARG(3) = (uint32_t)S8(s1 + 114);
    t0 = set_reg(c, R_T0, 8);
    if (ARG(3) == t0) {
        ARG(0) = (uint32_t)S8(ARG(0) + 145);
        if (ARG(0) != ARG(2)) {
            ARG(0) = (uint32_t)S8(ARG(1) + 386);
            *B(s0 + 386) = (uint8_t)ARG(0);
            RETURN((uint32_t)S8(ARG(1) + 338));
            goto out;
        }
    }
    ARG(0) = (uint32_t)S8(s0 + 429);
    s2 = set_s(c, 2, 0x08A30000u);
    if (ARG(0) == 0) {
        s3 = set_s(c, 3, 0x08A058A0u);
        s2 = set_s(c, 2, 0x08A2B8BCu);
        for (;;) {
            call(c, f_08821368, 0x088A2BF0u);
            t0 = get_reg(c, R_T0);
            c->r[2] &= 0x3F;
            ARG(0) = (int32_t)RESULT < 38;
            int ok = ARG(0) != 0;
            ARG(0) = RESULT + s2;
            if (!ok) continue;
            RETURN((uint32_t)S8(ARG(0)));
            if ((int32_t)RESULT >= 0) break;
            c->r[2] &= 0x7F;
            ARG(0) = (uint32_t)S8(RESULT + s3 + 73);
            int free = ARG(0) != 0;
            ARG(0) = 0x08A30000u;
            if (!free) continue;
            ARG(0) = *B(RESULT + 0x08A2B8E2u);
            RETURN((uint32_t)(int32_t)(int8_t)ARG(0));
            break;
        }
    }
    ARG(1) = (uint32_t)S8(s0 + 431);
    ARG(0) = (uint32_t)S8(s0 + 386);
    if (ARG(1) != 0) {
        ARG(0) = 0xFFFFFFFFu;
    } else if (S8(s0 + 80) == 0 && S8(s0 + 126) == 0 && S8(s0 + 429) == 0) {
        ARG(1) = (uint32_t)S8(s0 + 429);
        ARG(0) = (uint32_t)(int32_t)(int8_t)*B(s1 + 32);
        ARG(1) = (uint32_t)(int32_t)(int8_t)(((uint32_t)S8(s0 + 81) & 1) << 4);
        ARG(0) = (uint32_t)(int32_t)(int8_t)(ARG(1) + (ARG(0) & 0xF));
        ARG(1) = 0x08A2B8E8u;
        ARG(0) = (uint32_t)S8(ARG(0) + ARG(1));
    }
    *B(s0 + 386) = (uint8_t)ARG(0);
out:
    s0 = set_s(c, 0, *W(frame_at(c, 0)));
    frame_take_s(c, 4, 1);
    frame_take_s(c, 8, 2);
    frame_take_s(c, 12, 3);
    frame_take_ra(c, 16);
    frame_free(c, 0x20);
}

/* (fighter): for a +337 bit-1-clear side, the round's HUD labels at the places of 0x08A2B51C (round
 * 1) / 0x08A2B534: 0x089FF484, the +80 entry of 0x08A2B800 (the round's record at 0x09357C10), in mode
 * 0xD 0x089FF48C and its +82 entry (+8), 0x089FF494 and the 4 - +84 entry of 0x08A2B5B0 (s0..s4 and ra
 * kept at +32, 0x40 frame). */
SFA_FUNC(088A22AC, round_hud_labels) {
    gaddr s4 = get_s(c, 4);
    gaddr s3 = get_s(c, 3);
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x40);
    ARG(0) = (uint32_t)S8(ARG(0) + 337);
    frame_keep_s(c, 32, 0);
    ARG(0) &= 2;
    for (int k = 1; k < 5; k++) *W(frame_at(c, 32) + 4 * k) = c->r[16 + k];
    frame_keep_ra(c, 52);
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S16(0x092E1228u + 56) - 1;
        s2 = set_s(c, 2, 0x09357C10u);
        s4 = set_s(c, 4, (uint32_t)(int32_t)(int16_t)ARG(0));
        s3 = set_s(c, 3, 0x08A2B4C4u);
        s0 = set_s(c, 0, 0x08A2B800u);
        s1 = set_s(c, 1, s4 + s2);
        s3 = set_s(c, 3, s3 + (s4 != 0 ? 0x70 : 0x58));
        ARG(0) = s3 + 2;
        ARG(2) = (uint32_t)S16(s3);
        ARG(3) = (uint32_t)S16(ARG(0));
        s3 = set_s(c, 3, ARG(0) + 2);
        ARG(0) = 0x089FF484u; ARG(1) = 3; set_reg(c, R_T0, 5);
        call(c, f_0880A6CC, 0x088A2340u);
        ARG(0) = (uint32_t)S8(s1 + 80) << 2;
        ARG(1) = s3 + 2;
        ARG(2) = (uint32_t)S16(s3);
        ARG(3) = (uint32_t)S16(ARG(1));
        s3 = set_s(c, 3, ARG(1) + 2);
        ARG(0) = *W(ARG(0) + s0);
        ARG(1) = 3; set_reg(c, R_T0, 5);
        call(c, f_0880A6CC, 0x088A2374u);
        ARG(2) = (uint32_t)S8(0x08E75910u + 114);
        ARG(1) = 0xD;
        ARG(0) = s3 + 2;
        if (ARG(2) == ARG(1)) {
            ARG(2) = (uint32_t)S16(s3);
            ARG(3) = (uint32_t)S16(ARG(0));
            s3 = set_s(c, 3, ARG(0) + 2);
            ARG(0) = 0x089FF48Cu; ARG(1) = 3; set_reg(c, R_T0, 5);
            call(c, f_0880A6CC, 0x088A23ACu);
            ARG(0) = (uint32_t)S8(s1 + 82) << 2;
            ARG(1) = s3 + 2;
            ARG(2) = (uint32_t)S16(s3);
            ARG(3) = (uint32_t)S16(ARG(1));
            s3 = set_s(c, 3, ARG(1) + 2);
            ARG(0) = *W(ARG(0) + s0 + 8);
            ARG(1) = 3; set_reg(c, R_T0, 5);
            call(c, f_0880A6CC, 0x088A23E0u);
            ARG(0) = s3 + 2;
        } else {
            ARG(0) += 2;
            s3 = set_s(c, 3, ARG(0) + 4);
            ARG(0) = s3 + 2;
        }
        ARG(2) = (uint32_t)S16(s3);
        ARG(3) = (uint32_t)S16(ARG(0));
        s0 = set_s(c, 0, ARG(0) + 2);
        ARG(0) = 0x089FF494u; ARG(1) = 0; set_reg(c, R_T0, 5);
        call(c, f_0880A6CC, 0x088A2418u);
        ARG(0) = (uint32_t)S16(s4 + s4 + s2 + 84);
        ARG(0) = (uint32_t)(int32_t)(int16_t)(4 - ARG(0));
        ARG(2) = s0 + 2;
        ARG(3) = (uint32_t)S16(ARG(2));
        ARG(2) = (uint32_t)S16(s0);
        ARG(0) = *W((ARG(0) << 2) + 0x08A2B5B0u);
        ARG(1) = 3; set_reg(c, R_T0, 5);
        call(c, f_0880A6CC, 0x088A2460u);
    } else {
        ARG(0) = 0x092E0000u;
    }
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(frame_at(c, 32) + 4 * k);
    frame_take_ra(c, 52);
    frame_free(c, 0x40);
}

/* (tail of the team-battle round set-up, s0 / s4 / s6 the fighters, s5 the round, the frame's words at
 * +16..+36): the pairings set (0x088A1AB8, 0x088A1D30 into +28, three 0x088A225C, 0x088A60F8 0 and 1
 * unless mode 7 with a +79 6 record), the round started by 0x088A167C; when its +10 matches, the three
 * on stage by the round number (+56 0..3), +4 on (0x088D6378, 0x088E348C 1, +43 1, +72 -1, +22 bit 8),
 * each by 0x088A1F38, and 0x088A1BA4 for modes 0xD / 0x13 / 0x10 with +159 3..5, else 0x088A1CE8 and
 * 0x088A1D08; then s0..s7, fp and ra back from +40 and the 0x50 frame gone. */
SFA_FUNC(088A5DC8, team_round_setup_tail) {
    c->r[20] = *W(c->r[29] + 24);
    c->r[22] = 0x092E4C68u;
    ARG(0) = c->r[20]; ARG(1) = c->r[16]; ARG(2) = c->r[22];
    call(c, f_088A1AB8, 0x088A5DE4u);
    ARG(1) = *W(c->r[29] + 32);
    ARG(0) = c->r[21]; call(c, f_088A1D30, 0x088A5DF0u);
    ARG(1) = *W(c->r[29] + 20);
    *H(c->r[29] + 28) = (uint16_t)RESULT;
    ARG(0) = c->r[20]; ARG(2) = c->r[19]; ARG(3) = 0;
    call(c, f_088A225C, 0x088A5E08u);
    ARG(0) = c->r[16]; ARG(1) = c->r[22]; ARG(2) = c->r[17]; ARG(3) = 0;
    call(c, f_088A225C, 0x088A5E1Cu);
    ARG(0) = c->r[22]; ARG(1) = c->r[16]; ARG(2) = c->r[17]; ARG(3) = 0;
    call(c, f_088A225C, 0x088A5E30u);
    ARG(0) = c->r[20]; ARG(1) = 0;
    call(c, f_088A60F8, 0x088A5E3Cu);
    ARG(0) = (uint32_t)S8(c->r[18] + 114);
    ARG(1) = 7;
    int skip = 0;
    if (ARG(0) == ARG(1)) {
        ARG(0) = *W(c->r[29] + 16);
        ARG(1) = 6;
        ARG(0) = (uint32_t)S8(ARG(0) + 79);
        skip = ARG(0) == ARG(1);
    }
    if (!skip) {
        ARG(0) = c->r[16]; ARG(1) = 1;
        call(c, f_088A60F8, 0x088A5E6Cu);
    }
    c->r[16] = *W(c->r[29] + 32);
    ARG(0) = c->r[21]; ARG(1) = c->r[16];
    call(c, f_088A167C, 0x088A5F3Cu);
    ARG(0) = *H(c->r[21] + 10);
    c->r[18] = *W(c->r[29] + 20);
    ARG(3) = *W(c->r[29] + 24);
    ARG(1) = *H(c->r[29] + 28);
    c->r[17] = *W(c->r[29] + 36);
    if (ARG(0) == ARG(1)) {
        ARG(0) = (uint32_t)S16(c->r[16] + 56);
        int32_t n = (int32_t)ARG(0);
        if (n == 0) { c->r[23] = 0x092E47D0u; c->r[17] = c->r[23]; c->r[30] = ARG(3); c->r[23] = c->r[18]; }
        else if (n == 1) { c->r[23] = 0x092E47D0u; c->r[17] = 0x092E4C68u; c->r[30] = ARG(3); }
        else if (n == 2) { c->r[23] = 0x092E47D0u; c->r[17] = 0x092E4C68u; c->r[30] = c->r[18]; }
        else if (n == 3) { c->r[30] = ARG(3); c->r[23] = c->r[18]; c->r[17] = 0x092E47D0u; }
        ARG(0) = *H(c->r[21] + 4);
        *H(c->r[21] + 6) = 0;
        ARG(0) += 1;
        *H(c->r[21] + 4) = (uint16_t)ARG(0);
        call(c, f_088D6378, 0x088A5FE8u);
        ARG(0) = c->r[21]; ARG(1) = 1;
        call(c, f_088E348C, 0x088A5FF4u);
        ARG(0) = 1;
        ARG(1) = (uint32_t)S16(c->r[21] + 22);
        ARG(2) = 0xFFFFFFFFu;
        *B(c->r[21] + 43) = 1;
        *B(c->r[21] + 72) = 0xFF;
        *H(c->r[21] + 22) = (uint16_t)(ARG(1) | 0x100);
        ARG(0) = c->r[30]; call(c, f_088A1F38, 0x088A6018u);
        ARG(0) = c->r[23]; call(c, f_088A1F38, 0x088A6020u);
        ARG(0) = c->r[17]; call(c, f_088A1F38, 0x088A6028u);
        ARG(1) = (uint32_t)S8(c->r[21] + 114);
        int both = ARG(1) == 0xD || ARG(1) == 0x13;
        if (!both && ARG(1) == 0x10) {
            ARG(2) = (uint32_t)S8(c->r[16] + 159);
            both = ARG(2) == 4 || ARG(2) == 3 || ARG(2) == 5;
        }
        if (both) {
            ARG(0) = c->r[30]; ARG(1) = c->r[23]; ARG(2) = c->r[17];
            call(c, f_088A1BA4, 0x088A60A0u);
        } else {
            ARG(0) = c->r[21]; ARG(1) = c->r[16]; ARG(2) = c->r[30]; ARG(3) = c->r[23];
            call(c, f_088A1CE8, 0x088A60B8u);
            ARG(0) = c->r[16]; ARG(1) = c->r[30]; ARG(2) = c->r[23];
            call(c, f_088A1D08, 0x088A60C8u);
        }
    }
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 40 + 4 * k);
    c->r[30] = *W(c->r[29] + 72);
    c->r[31] = *W(c->r[29] + 76);
    c->r[29] += 0x50;
}



void f_0880B6CC(Cpu *c);
void f_08819144(Cpu *c);
void f_08837690(Cpu *c);
void f_08887AFC(Cpu *c);
void f_088D5E44(Cpu *c);
void f_088E2304(Cpu *c);
void f_088E36EC(Cpu *c);

/* (tail, a0 the count, s0 the menu): with fewer than 2 and 0x088E36EC set, the page (+4) on by 2
 * with +6 / +8 cleared, and 0x088E2304 in the confirm form; then the shared passes, the end of frame
 * and 0x08819144; s0 and ra restored from the 0x10 frame. */
SFA_FUNC(088A0D7C, menu_page_tail) {
    ARG(0) = (int32_t)ARG(0) < 2;
    if (ARG(0) != 0) {
        call(c, f_088E36EC, 0x088A0DB8u);
        if (RESULT != 0) {
            ARG(0) = *H(c->r[16] + 4);
            *H(c->r[16] + 8) = 0;
            ARG(0) += 2;
            *H(c->r[16] + 4) = (uint16_t)ARG(0);
            *H(c->r[16] + 6) = 0;
            call(c, f_088D5E44, 0x088A0DD8u);
            if (RESULT != 0) { call(c, f_088E2304, 0x088A0DE8u); }
        }
    }
    call(c, f_08837690, 0x088A0DF0u);
    call(c, f_08887AFC, 0x088A0DF8u);
    call(c, f_0880B6CC, 0x088A0E00u);
    call(c, f_08819144, 0x088A0E08u);
    c->r[16] = *W(c->r[29]);
    c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}



void f_08821FC8(Cpu *c);
void f_0887C6E4(Cpu *c);
void f_088A1030(Cpu *c);
void f_088A4874(Cpu *c);
void f_088A6C74(Cpu *c);

/* The two pairs at 0x08A2B594: each pair swapped (0x088A1030) when its second's low nibble is
 * below its first's. */
SFA_FUNC(088A11BC, sort_pairs) {
    frame_alloc(c, 0x20);
    frame_keep_s(c, 24, 2);
    gaddr s2 = set_s(c, 2, 0x08A2B594u);
    ARG(0) = (uint32_t)S8(s2);
    ARG(1) = (uint32_t)S8(s2 + 1);
    frame_keep_s(c, 20, 1);
    gaddr s1 = set_s(c, 1, (uint32_t)S8(s2 + 2));
    ARG(0) &= 0xFF;
    ARG(1) &= 0xFF;
    ARG(1) &= 0xF;
    ARG(0) &= 0xF;
    frame_keep_s(c, 16, 0);
    gaddr s0 = set_s(c, 0, (uint32_t)S8(s2 + 3));
    s1 = set_s(c, 1, s1 & (0xFF));
    ARG(0) = (int32_t)ARG(1) < (int32_t)ARG(0);
    frame_keep_ra(c, 28);
    s0 = set_s(c, 0, s0 & (0xFF));
    if (ARG(0) != 0) {
        ARG(1) = s2 + 1;
        ARG(0) = s2; call(c, f_088A1030, 0x088A1214u);
    }
    ARG(0) = s0 & 0xF;
    ARG(1) = s1 & 0xF;
    ARG(0) = (int32_t)ARG(0) < (int32_t)ARG(1);
    int swap = ARG(0) != 0;
    ARG(0) = s2 + 2;
    if (swap) { ARG(1) = s2 + 3; call(c, f_088A1030, 0x088A1230u); }
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_s(c, 24, 2);
    frame_take_ra(c, 28);
    frame_free(c, 0x20);
}

/* (menu): the page (+6) on with its timers reset (+16 16, +20 1), 0x08821FC8, sound 0x100, the four
 * sides' 0x088A6C74 (record, side) and 0x088A4874. */
SFA_FUNC(088A131C, page_sides_reset) {
    frame_ra_in(c);
    ARG(1) = *H(ARG(0) + 6) + 1;
    ARG(2) = 0x10;
    *H(ARG(0) + 6) = (uint16_t)ARG(1);
    *H(ARG(0) + 16) = (uint16_t)ARG(2);
    *H(ARG(0) + 10) = 0;
    *H(ARG(0) + 8) = 0;
    ARG(1) = 1;
    *H(ARG(0) + 18) = 0;
    *H(ARG(0) + 20) = (uint16_t)ARG(1);
    *H(ARG(0) + 22) = 0;
    *B(ARG(0) + 72) = 0;
    *B(ARG(0) + 43) = 0;
    *B(ARG(0) + 39) = 0;
    call(c, f_08821FC8, 0x088A1360u);
    ARG(0) = 0x100; call(c, f_0887C6E4, 0x088A1368u);
    ARG(0) = 0x092E3EA0u; ARG(1) = 0; call(c, f_088A6C74, 0x088A1378u);
    ARG(0) = 0x092E4338u; ARG(1) = 1; call(c, f_088A6C74, 0x088A1388u);
    ARG(0) = 0x092E47D0u; ARG(1) = 2; call(c, f_088A6C74, 0x088A1398u);
    ARG(0) = 0x092E4C68u; ARG(1) = 3; call(c, f_088A6C74, 0x088A13A8u);
    call(c, f_088A4874, 0x088A13B0u);
    frame_out(c);
}



void f_08839308(Cpu *c);

/* (menu, slot): the chosen side's record (0x092E3EA0, or 0x092E4338 with +53 odd) copies its
 * character, colour and +386 into its +784 entry and goes to 0x08839308; the slot's +17 cleared and
 * page 5 (+4) with +6 cleared.
 * EDIT MODE with an entry picked keeps the entry as it is (saves_edit_side_pick, src/extensions/saves.c). */
SFA_FUNC_WRAPPED(088A2134, side_pick_page5, saves_edit_side_pick) {
    frame_alloc(c, 0x20);
    ARG(2) = (uint32_t)S8(ARG(0) + 53);
    frame_keep_s(c, 20, 1);
    gaddr s1 = set_s(c, 1, ARG(0));
    ARG(0) = ARG(2) & 1;
    frame_keep_s(c, 16, 0);
    frame_keep_ra(c, 24);
    gaddr s0 = set_s(c, 0, ARG(1));
    ARG(2) = ARG(0) != 0 ? 0x092E3EA0u : 0x092E4338u;
    ARG(1) = *W(ARG(2) + 784);
    ARG(0) = (uint32_t)S8(ARG(2) + 338);
    ARG(3) = ARG(1);
    *B(ARG(3) + 1) = (uint8_t)ARG(0);
    ARG(1) = (uint32_t)S8(ARG(2) + 376);
    ARG(0) = ARG(2);
    *B(ARG(3) + 3) = (uint8_t)ARG(1);
    ARG(2) = (uint32_t)S8(ARG(2) + 386);
    ARG(1) = ARG(3);
    *B(ARG(3) + 2) = (uint8_t)ARG(2);
    call(c, f_08839308, 0x088A21A0u);
    *B(s0 + 17) = 0;
    ARG(0) = 5;
    *H(s1 + 4) = (uint16_t)ARG(0);
    *H(s1 + 6) = 0;
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_ra(c, 24);
    frame_free(c, 0x20);
}



void f_088A21C4(Cpu *c);
void f_088A4164(Cpu *c);
void f_088A507C(Cpu *c);

/* (obj): with 0x088A21C4 set, or a 0x088A507C direction (bits 4..9), 0x088A4164; else left/right
 * steps the selection: in modes 13 and 19 the 0x09358492 slot (by 0x092E1260, 0..4 wrapping),
 * otherwise the side's +126 (0..3) at 0x08E75910 + +337. */
SFA_FUNC(088A4044, select_step) {
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x20);
    frame_keep_s(c, 16, 0);
    frame_keep_ra(c, 20);
    s0 = set_s(c, 0, ARG(0)); call(c, f_088A21C4, 0x088A4058u);
    if (RESULT != 0) { ARG(0) = s0; call(c, f_088A4164, 0x088A4094u); goto done; }
    ARG(0) = s0; call(c, f_088A507C, 0x088A4068u);
    ARG(0) = (uint32_t)((int32_t)(RESULT << 16) >> 16);
    ARG(1) = ARG(0) & 0x3F0;
    {
        int dir = ARG(1) != 0;
        ARG(1) = ARG(0) & 3;
        if (dir) { ARG(0) = s0; call(c, f_088A4164, 0x088A4084u); goto done; }
    }
    {
        int none = ARG(1) == 0;
        ARG(1) = 0x08E70000u;
        if (none) goto done;
    }
    ARG(1) = 0x08E75910u;
    ARG(2) = (uint32_t)S8(ARG(1) + 114);
    ARG(3) = 0xD;
    {
        int list = ARG(2) == ARG(3);
        ARG(3) = 0x13;
        if (!list) list = ARG(2) == ARG(3);
        if (list) {
            ARG(1) = 0x092E0000u + 0x1228;
            ARG(1) = (uint32_t)S16(ARG(1) + 56);
            ARG(2) = 0x09358410u;
            ARG(1) = ARG(1) + ARG(1) + ARG(2);
            ARG(2) = (uint32_t)S16(ARG(1) + 82);
            ARG(3) = ARG(0) & 2;
            ARG(0) = (uint32_t)((int32_t)((ARG(2) + 1) << 16) >> 16);
            if (ARG(3) != 0) ARG(0) = (uint32_t)((int32_t)((ARG(0) - 2) << 16) >> 16);
            ARG(2) = (int32_t)ARG(0) < 5;
            if (ARG(2) == 0) ARG(0) = 0;
            if ((int32_t)ARG(0) < 0) ARG(0) = 4;
            *H(ARG(1) + 82) = (uint16_t)ARG(0);
            goto done;
        }
    }
    ARG(2) = (uint32_t)S8(s0 + 337);
    ARG(3) = ARG(0);
    ARG(0) = ARG(2) + ARG(1);
    ARG(1) = *B(ARG(0) + 126);
    ARG(2) = ARG(3) & 1;
    s0 = set_s(c, 0, (ARG(1) + 1) & 0xFF);
    if (ARG(2) != 0) s0 = set_s(c, 0, (s0 - 2) & 0xFF);
    ARG(1) = s0 & 3;
    *B(ARG(0) + 126) = (uint8_t)ARG(1);
done:
    frame_take_s(c, 16, 0);
    frame_take_ra(c, 20);
    frame_free(c, 0x20);
}



void f_0887C4CC(Cpu *c);
void f_088A1030(Cpu *c);
void f_088E376C(Cpu *c);

/* (button, slot): the 0x08A2B594 slot byte (negative = locked): button 2 or 1 picks from the pair
 * at +0/+1 (or +2/+3) the first that is free (-1) or unflagged (bit 7) for 0x088A1030 (entry,
 * slot ptr); 0x80 with 0x088E376C locks the slot and 0x0887C4CC (0, 0x39, 0xC0). */
SFA_FUNC(088A1044, pick_slot_1030) {
    frame_alloc(c, 0x20);
    frame_keep_s(c, 20, 1);
    gaddr s1 = set_s(c, 1, ARG(0));
    ARG(0) = ARG(1) << 24;
    frame_keep_s(c, 16, 0);
    gaddr s0 = set_s(c, 0, (uint32_t)((int32_t)ARG(0) >> 24));
    ARG(1) = 0x08A30000u;
    ARG(0) = 0x08A2B594u;
    s0 = set_s(c, 0, s0 + (ARG(0)));
    ARG(2) = (uint32_t)S8(s0);
    frame_keep_ra(c, 24);
    s1 = set_s(c, 1, s1 & (0xFFFF));
    if ((int32_t)ARG(2) < 0) goto done;
    ARG(2) = 2;
    uint32_t off = 0;
    uint32_t ra0;
    if (s1 == ARG(2)) { off = 0; ra0 = 0x088A109Cu; }
    else {
        ARG(1) = 1;
        if (s1 != ARG(1)) {
            call(c, f_088E376C, 0x088A117Cu);
            int none = RESULT == 0;
            ARG(0) = 0x80;
            if (none || s1 != ARG(0)) goto done;
            ARG(1) = (uint32_t)S8(s0) | 0x80;
            ARG(0) = 0;
            *B(s0) = (uint8_t)ARG(1);
            ARG(1) = 0x39; ARG(2) = 0xC0; call(c, f_0887C4CC, 0x088A11A8u);
            goto done;
        }
        off = 2; ra0 = 0x088A1118u;
    }
    /* the pair at off/off+1 */
    ARG(2) = (uint32_t)S8(ARG(0) + off);
    ARG(1) = 0xFFFFFFFFu;
    ARG(3) = ARG(1);
    if (ARG(2) == ARG(1)) {
        ARG(0) += off;
        ARG(1) = s0; call(c, f_088A1030, ra0);
        goto done;
    }
    ARG(1) = (uint32_t)S8(ARG(0) + off + 1);
    ARG(2) &= 0x80;
    if (ARG(1) == ARG(3)) {
        ARG(0) += off + 1;
        ARG(1) = s0; call(c, f_088A1030, off ? 0x088A1138u : 0x088A10BCu);
        goto done;
    }
    ARG(1) &= 0x80;
    if (ARG(2) == 0) {
        ARG(0) += off;
        ARG(1) = s0; call(c, f_088A1030, off ? 0x088A1154u : 0x088A10D4u);
        goto done;
    }
    ARG(0) += off + 1;
    if (ARG(1) != 0) goto done;
    ARG(1) = s0; call(c, f_088A1030, off ? 0x088A116Cu : 0x088A10ECu);
done:
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_ra(c, 24);
    frame_free(c, 0x20);
}



void f_088A18A0(Cpu *c);
void f_088A196C(Cpu *c);
void f_088A1A38(Cpu *c);
void f_088D7DB8(Cpu *c);

/* (a, b, c): the +824 marks of the three fighters. Unless 0x088D7DB8 says so or a 0x08E75910
 * +57/+41/+53 bit 2 is set, the pair x/y (0x088A1A38 of 0x088A18A0 and 0x088A196C) and the third
 * z (0x088A1A38 (2)), z's +820 x's +337; with the 0x092E1228 +56 side in x or y the +424 bit 0
 * and the 0x08E7591A bit choose between x and z (y 1), else among x, y and z; otherwise a and b
 * 1 and c 1 unless b's +424 has all of 0x197 or c's bit 0 is set. */
SFA_FUNC(088A5914, team_marks_set) {
    gaddr s5 = get_s(c, 5);
    gaddr s4 = get_s(c, 4);
    gaddr s3 = get_s(c, 3);
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x30);
    frame_keep_s(c, 20, 1);
    frame_keep_s(c, 24, 2);
    s2 = set_s(c, 2, ARG(2));
    s1 = set_s(c, 1, ARG(1));
    frame_keep_s(c, 16, 0);
    frame_keep_s(c, 28, 3);
    frame_keep_s(c, 32, 4);
    frame_keep_s(c, 36, 5);
    frame_keep_ra(c, 40);
    s0 = set_s(c, 0, ARG(0)); call(c, f_088D7DB8, 0x088A5944u);
    s4 = set_s(c, 4, 1);
    if (RESULT == 0) goto plain;
    s3 = set_s(c, 3, 0x08E75910u);
    ARG(0) = (uint32_t)S8(s3 + 57);
    ARG(1) = (uint32_t)S8(s3 + 41);
    ARG(2) = (uint32_t)S8(s3 + 53);
    ARG(0) = (ARG(0) | ARG(1) | ARG(2)) & 0x4;
    s5 = set_s(c, 5, s0);
    if (ARG(0) != 0) goto plain;
    ARG(0) = s5;
    ARG(1) = s1;
    ARG(2) = s2; call(c, f_088A18A0, 0x088A5984u);
    ARG(0) = RESULT; call(c, f_088A1A38, 0x088A598Cu);
    s0 = set_s(c, 0, RESULT);
    ARG(0) = s5;
    ARG(1) = s1;
    ARG(2) = s2; call(c, f_088A196C, 0x088A59A0u);
    ARG(0) = RESULT; call(c, f_088A1A38, 0x088A59A8u);
    s1 = set_s(c, 1, RESULT);
    s2 = set_s(c, 2, 2);
    ARG(0) = 2; call(c, f_088A1A38, 0x088A59B8u);
    ARG(2) = (uint32_t)S8(s0 + 337);
    ARG(0) = RESULT;
    *W(ARG(0) + 820) = ARG(2);
    ARG(3) = *H(s3 + 10);
    ARG(1) = (uint32_t)S16(0x092E1228u + 56);
    ARG(2) = s4 << (ARG(2) & 31);
    ARG(2) = ARG(3) & ARG(2);
    {
        int side_in = 0;
        if (ARG(1) == s4) {
            ARG(3) = 0x092E3EA0u;
            side_in = s0 == ARG(3) || s1 == ARG(3);
        }
        if (!side_in) {
            int two = ARG(1) == s2;
            ARG(1) = 0x092E0000u;
            if (two) {
                ARG(1) = 0x092E4338u;
                side_in = s0 == ARG(1) || s1 == ARG(1);
            }
        }
        if (side_in) {
            if (ARG(2) != 0) {
                *W(ARG(0) + 824) = 1;
                *W(s0 + 824) = 0;
            } else {
                ARG(1) = (uint32_t)S16(ARG(0) + 424) & 0x1;
                if (ARG(1) != 0) {
                    *W(ARG(0) + 824) = 0;
                    *W(s0 + 824) = 1;
                } else {
                    ARG(1) = (uint32_t)S16(s0 + 424) & 0x1;
                    if (ARG(1) != 0) {
                        *W(ARG(0) + 824) = 1;
                        *W(s0 + 824) = 0;
                    } else {
                        *W(ARG(0) + 824) = 0;
                        *W(s0 + 824) = 1;
                    }
                }
            }
            *W(s1 + 824) = 1;
            goto out;
        }
    }
    if (ARG(2) != 0) {
        *W(s0 + 824) = 0;
        *W(ARG(0) + 824) = 1;
        *W(s1 + 824) = 1;
        goto out;
    }
    ARG(1) = (uint32_t)S16(s0 + 424);
    ARG(2) = (uint32_t)S16(s1 + 424);
    ARG(3) = ARG(1) & 0x1;
    ARG(1) = ARG(2) & 0x1;
    if (ARG(3) != 0) {
        if (ARG(1) != 0) {
            *W(s0 + 824) = 1;
            *W(ARG(0) + 824) = 0;
            *W(s1 + 824) = 0;
            goto out;
        }
        *W(s1 + 824) = 1;
    } else {
        *W(s1 + 824) = ARG(1) != 0 ? 0 : 1;
    }
    s1 = set_s(c, 1, (uint32_t)S16(s0 + 424) & 0x1);
    *W(s0 + 824) = s1 == 0 ? 1 : 0;
    goto out;
plain:
    *W(s0 + 824) = s4;
    ARG(0) = (uint32_t)S16(s1 + 424) & 0x197;
    ARG(1) = 0x197;
    *W(s1 + 824) = s4;
    if (ARG(0) == ARG(1)) { *W(s2 + 824) = s4; goto out; }
    ARG(0) = (uint32_t)S16(s2 + 424) & 0x1;
    *W(s2 + 824) = ARG(0) == 0 ? 1 : 0;
out:
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_s(c, 24, 2);
    frame_take_s(c, 28, 3);
    frame_take_s(c, 32, 4);
    frame_take_s(c, 36, 5);
    frame_take_ra(c, 40);
    frame_free(c, 0x30);
}



void f_088A131C(Cpu *c);
void f_088A13BC(Cpu *c);

/* (a, b): 0x088A131C (a, b) when a's +6 is clear, else 0x088A13BC (a, b). */
SFA_FUNC(088A12C8, pick_by_6) {
    uint32_t a = ARG(0), b = ARG(1);
    ARG(3) = *H(a + 6);
    ARG(0) = a; ARG(1) = b; ARG(2) = b;
    ra20_pick(c, ARG(3) != 0, f_088A131C, 0x088A12F4u, f_088A13BC, 0x088A1310u);
}



void f_0880A6CC(Cpu *c);
void f_0880B6CC(Cpu *c);
void f_08819144(Cpu *c);
void f_08837690(Cpu *c);
void f_08887AFC(Cpu *c);
void f_088A0E18(Cpu *c);
void f_088A0E6C(Cpu *c);
void f_088A0EA8(Cpu *c);
void f_088A1044(Cpu *c);
void f_088A11BC(Cpu *c);
void f_088A1248(Cpu *c);
void f_088A49F0(Cpu *c);
void f_088D5E44(Cpu *c);
void f_088D7DB8(Cpu *c);
void f_088E358C(Cpu *c);

/* (list, base, which): 0x088A0E6C's slot for player `which` in the 0x08A2B594 table, bit 7
 * set: that player has chosen. */
static void mark_chosen(Cpu *c, uint32_t which, uint32_t ra, int last) {
    ARG(0) = which; c->r[31] = ra; f_088A0E6C(c);
    uint32_t a = RESULT + c->r[19];
    if (!last) {
        ARG(1) = a;
        ARG(2) = (uint32_t)S8(a) | 0x80;
        *B(a) = (uint8_t)ARG(2);
    } else {
        ARG(0) = a;
        ARG(1) = (uint32_t)S8(a) | 0x80;
        *B(a) = (uint8_t)ARG(1);
    }
}

/* (scene, round): the three-player colour select (s3 the 0x08A2B594 choices, four bytes, -1
 * empty, bit 7 taken). Once 0x088E358C agrees: while 0x088D5E44 holds, the +18 timer runs out
 * and marks every player's slot taken; each player's pad (the 0x08E75BA0 blocks) works its
 * slot through 0x088A1044 (or 0x088A0EA8 when 0x088D7DB8 is off or a 0x08E75910 +41 / +53 /
 * +57 bit 4 is set), then 0x088A11BC / 0x088A1248. When no slot is left, the colours are
 * fixed: +196 0, the scene steps to 2, the side blocks 0x092E47D0 / 0x092E4C68 take +337 2 /
 * 3, 0x088A49F0 (1), the 0x09358410 +80..+87 cleared, and the three side blocks get their
 * places by 0x088A0E18 (0x092E1228 +56 1: 0x092E3EA0 first, else 0x092E4338). Then the free
 * slot's pair (+56 + 1) and the matching pattern of the seven at 0x08A2B598 (+154, its taken
 * bits into +196), the three help texts (0x0880A6CC), 0x08837690, 0x08887AFC; always
 * 0x0880B6CC and 0x08819144. A 0x50 frame keeping s0..s7 and fp; 0x088A5434 enters it at the
 * second order of places. */
static void colour_select_run(Cpu *c, int entry) {
    static const int keep[] = { 17, 16, 18, 19, 20, 21, 22, 23, 30, 31 };
    static const int at[] = { 36, 32, 40, 44, 48, 52, 56, 60, 64, 68 };
    const uint32_t choice = 0x08A2B594u;
    if (entry) goto e_088A5434;
    c->r[29] -= 0x50;
    for (int k = 0; k < 10; k++) *W(c->r[29] + at[k]) = c->r[keep[k]];
    c->r[17] = ARG(1);
    c->r[16] = ARG(0);
    f_088E358C(c);
    if (RESULT == 0) goto tail;
    f_088D5E44(c);
    c->r[18] = 0x08A30000u;
    c->r[20] = 0x08E75BA0u;
    c->r[22] = 3;
    c->r[23] = 1;
    c->r[19] = choice;
    c->r[30] = 0xFFFFFFFFu;
    if (RESULT != 0) {
        int32_t t = S16(c->r[16] + 18) - 1;
        ARG(1) = (uint32_t)t << 16;
        *H(c->r[16] + 18) = (uint16_t)t;
        ARG(0) = (uint32_t)(int32_t)(int16_t)t;
        if ((int16_t)t == 0) {
            mark_chosen(c, 0, 0x088A5234u, 0);
            mark_chosen(c, 1, 0x088A524Cu, 0);
            mark_chosen(c, 2, 0x088A5264u, 1);
        }
    }
    f_088D7DB8(c);
    {
        uint32_t pads = c->r[20];
        c->r[21] = *W(pads + 12) & 0xFFFF;
        int alt = RESULT == 0;
        if (!alt) {
            const uint32_t G = 0x08E75910u;
            ARG(0) = G;
            ARG(1) = (uint32_t)(S8(G + 57) | S8(G + 41));
            ARG(2) = (uint32_t)S8(G + 41);
            ARG(0) = (ARG(1) | (uint32_t)S8(G + 53)) & 4;
            alt = ARG(0) != 0;
        }
        void (*work)(Cpu *) = alt ? f_088A0EA8 : f_088A1044;
        static const uint32_t ra[2][6] = {
            { 0x088A52B8u, 0x088A52C4u, 0x088A52D4u, 0x088A52E0u, 0x088A52F0u, 0x088A52FCu },
            { 0x088A531Cu, 0x088A5328u, 0x088A5338u, 0x088A5344u, 0x088A5354u, 0x088A5360u },
        };
        for (uint32_t j = 0; j < 3; j++) {
            ARG(0) = j; c->r[31] = ra[alt][2 * j]; f_088A0E6C(c);
            ARG(0) = j == 0 ? c->r[21] : j == 1 ? c->r[21] : c->r[20];
            ARG(1) = RESULT;
            c->r[31] = ra[alt][2 * j + 1]; work(c);
            if (j == 0) { ARG(1) = *W(pads + 56); c->r[21] = ARG(1) & 0xFFFF; }
            if (j == 1) { ARG(1) = *W(pads + 100); c->r[20] = ARG(1) & 0xFFFF; }
        }
        if (!alt) {
            f_088A11BC(c);
            f_088A1248(c);
        }
        c->r[18] = (uint32_t)S8(choice);
    }
    ARG(0) = 0;
    if ((int32_t)c->r[18] >= 0) goto search;
    for (uint32_t k = 1; k < 4; k++) {
        ARG(0) = (uint32_t)S8(choice + k);
        if ((int32_t)ARG(0) >= 0) { ARG(0) = 0; goto search; }
    }
    /* every slot taken: the colours are fixed */
    ARG(0) = 2;
    *B(c->r[16] + 196) = 0;
    *H(c->r[16] + 6) = 2;
    *H(c->r[16] + 10) = 0;
    ARG(0) = 1;
    c->r[20] = 0x092E4C68u;
    c->r[18] = 0x092E47D0u;
    *B(0x092E4C68u) = 1;
    *B(0x092E47D0u) = 1;
    ARG(1) = 2;
    *B(c->r[18] + 337) = 2;
    *B(c->r[20] + 337) = (uint8_t)c->r[22];
    ARG(0) = 1; f_088A49F0(c);
    {
        const uint32_t tb = 0x09358410u;
        ARG(0) = tb;
        *B(tb + 80) = 0; *B(tb + 81) = 0; *B(tb + 82) = 0; *B(tb + 83) = 0;
        *H(tb + 84) = 0;
        ARG(1) = 0x092E1228u;
        *H(tb + 86) = 0;
        ARG(0) = (uint32_t)S16(0x092E1228u + 56);
        int first = ARG(0) == c->r[23];
        ARG(0) = 0x092E0000u;
        if (first) {
            ARG(0) = 0x092E3EA0u; ARG(1) = 0; f_088A0E18(c);
            ARG(0) = c->r[18]; ARG(1) = 1; f_088A0E18(c);
            ARG(0) = c->r[20]; ARG(1) = 2; f_088A0E18(c);
            ARG(0) = 0;
            goto search;
        }
    }
e_088A5434:;
    ARG(0) = 0x092E4338u; ARG(1) = 1; f_088A0E18(c);
    ARG(0) = c->r[18]; ARG(1) = 0; f_088A0E18(c);
    ARG(0) = c->r[20]; ARG(1) = 2; f_088A0E18(c);
    ARG(0) = 0;
search:
    /* the free slot's pair */
    for (ARG(0) = 0; (int32_t)ARG(0) < 4; ) {
        ARG(2) = (uint32_t)S8(ARG(0) + c->r[19]);
        if (ARG(2) == c->r[30]) ARG(1) = (uint32_t)((int32_t)ARG(0) >> 1) & 0xFFFF;
        ARG(0) = (ARG(0) + 1) & 0xFFFF;
        ARG(2) = (int32_t)ARG(0) < 4;
        ARG(2) = ARG(0) + c->r[19];
    }
    /* the pattern of the seven at 0x08A2B598 that the taken slots match (bit 7 the taken) */
    c->r[8] = 0x08A2B598u;
    ARG(0) = 0;
    c->r[9] = 0;
    do {
        ARG(2) = 0;
        ARG(3) = 0;
        c->r[9] += c->r[8];
        c->r[10] = c->r[19];
        for (c->r[11] = 0; (int32_t)c->r[11] < 3; ) {
            RETURN(c->r[10]);
            c->r[10] = (uint32_t)S8(RESULT);
            RESULT++;
            if (c->r[10] == c->r[30]) { c->r[10] = (uint32_t)S8(RESULT); RESULT++; }
            c->r[3] = c->r[23] << (c->r[11] & 31);
            if (c->r[10] & 0x80) ARG(3) = (uint32_t)(int32_t)(int8_t)(ARG(3) | c->r[3]);
            c->r[3] = (uint32_t)S8(c->r[9]);
            c->r[10] &= 0x7F;
            if (c->r[3] == c->r[10]) ARG(2) = (uint32_t)(int32_t)(int8_t)(ARG(2) + 1);
            c->r[11] = (c->r[11] + 1) & 0xFFFF;
            c->r[10] = RESULT;
            RETURN((int32_t)c->r[11] < 3);
            c->r[9]++;
        }
        if (ARG(2) != c->r[22]) ARG(0) = (ARG(0) + 1) & 0xFFFF;
        c->r[9] = (int32_t)ARG(0) < 7;
        if (c->r[9] == 0) ARG(0) = 0;
        c->r[9] = ARG(0) << 2;
    } while (ARG(2) != c->r[22]);
    ARG(1) += 1;
    *H(c->r[17] + 56) = (uint16_t)ARG(1);
    *B(c->r[17] + 154) = (uint8_t)ARG(0);
    *B(c->r[16] + 196) = (uint8_t)(S8(c->r[16] + 196) & 0x80);
    ARG(1) = 3;
    *B(c->r[16] + 196) = (uint8_t)((uint32_t)S8(c->r[16] + 196) | ARG(3));
    ARG(0) = 0x089FF4E4u; ARG(1) = 3; ARG(2) = 0x60; ARG(3) = 6; c->r[8] = 3;
    f_0880A6CC(c);
    ARG(0) = 0x089FF4F8u; ARG(1) = 3; ARG(2) = 0x10; ARG(3) = 0x1C; c->r[8] = 6;
    f_0880A6CC(c);
    ARG(0) = 0x089FF500u; ARG(1) = 3; ARG(2) = 0x120; ARG(3) = 0x1C; c->r[8] = 1;
    f_0880A6CC(c);
    f_08837690(c);
    f_08887AFC(c);
tail:
    f_0880B6CC(c);
    f_08819144(c);
    for (int k = 0; k < 10; k++) c->r[keep[k]] = *W(c->r[29] + at[k]);
    c->r[29] += 0x50;
}

SFA_FUNC(088A51A8, colour_select_three) { colour_select_run(c, 0); }

SFA_FUNC(088A5434, colour_select_places_b) { colour_select_run(c, 1); }



void f_08821F9C(Cpu *c);
void f_08823BEC(Cpu *c);
void f_0882E380(Cpu *c);
void f_0882EACC(Cpu *c);
void f_088A2134(Cpu *c);

/* A round's end in its parent's 0x20 frame (s0 the round, s1 the fighter, s2 the mode): mode
 * 0xE runs 0x088A2134 (+4 0); a fighter with +79 runs 0x0882EACC, else 0x0882E380 (the
 * battle block 0x092E1228); +41 clears, then 0x08823BEC and 0x08821F9C. */
SFA_FUNC(088A20B8, round_end_mode) {
    uint32_t r = c->r[16], f = c->r[17];
    ARG(0) = 0xE;
    int m14 = c->r[18] == ARG(0);
    ARG(0) = r;
    if (m14) {
        ARG(1) = f; call(c, f_088A2134, 0x088A20CCu);
        *H(r + 4) = 0;
        *B(r + 41) = 0;
    } else {
        ARG(0) = (uint32_t)S8(f + 79);
        int alt = ARG(0) != 0;
        ARG(0) = r;
        if (alt) {
            ARG(1) = f; call(c, f_0882EACC, 0x088A2104u);
            *B(r + 41) = 0;
        } else {
            ARG(1) = 0x092E1228u;
            call(c, f_0882E380, 0x088A20F0u);
            *B(r + 41) = 0;
        }
    }
    ARG(0) = r; ARG(1) = f; call(c, f_08823BEC, 0x088A2114u);
    call(c, f_08821F9C, 0x088A211Cu);
    uint32_t sp = c->r[29];
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[18] = *W(sp + 24);
    c->r[31] = *W(sp + 28);
    c->r[29] += 0x20;
}

