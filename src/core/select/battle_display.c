/* The Survival / Free Battle select's display tasks: the state handlers that display.c's entries run
 * (0x088A712C with table 0x08A2BB08, 0x088A7694 with 0x08A2BB4C, and so on: docs/PSP_PROGRAM_MAP.md).
 * Each is called with a0 = the task, a1 = a2 = its player (a fighter) and a3 = the handler.
 *
 * A task is an object (0x94+ bytes): + 4 its state (the entry's table), + 5 the state's step, + 9 its
 * kind for 0x088A8664, + 10 which of its kind it is (0 / 1 / ...), + 12 / + 13 shown / its picture,
 * + 18 / + 22 x / y, + 78 what it shows now (a character, -1 none), + 82 a counter, + 86 / + 148 /
 * + 164 drawing set-up, + 139 / + 140 the grid row / column it follows, + 160 its alpha.
 *
 * Decompiled here so far: the backdrop's and the cursor frames' handlers 0x088A6FF8 - 0x088A762C, and
 * the Dramatic kinds' cursor frames 0x088A7CEC - 0x088A7FD0 (the same steps, by pad slot), and mode 6 /
 * TEAM's portraits and team list 0x088A76CC - 0x088A7A4C; the Dramatic kinds' portraits 0x088A8070 -
 * 0x088A8388, the panels that blink 0x088A8698 - 0x088A89E4 and the backdrop's banner 0x088A8F14 /
 * 0x088A8F48. Not reached by any scenario, left translated: 0x088A8488 - 0x088A8E64 (22 functions).
 */
#include "select.h"
#include "slot_tables.h"

void rt_call_indirect(Cpu *c, uint32_t addr);
void f_0887C4CC(Cpu *c);   /* (bank, sound, volume) */
void f_088215C4(Cpu *c);   /* (object): draw it by its kind */
void f_0882196C(Cpu *c);   /* (object, animation): start an animation */
void f_088A8664(Cpu *c); void f_088A75D0(Cpu *c); void f_088A7540(Cpu *c); void f_088A762C(Cpu *c);   /* below */
void f_088A7E20(Cpu *c); void f_088A7FD0(Cpu *c);
void f_0880A6CC(Cpu *c);   /* (text, font, x, y, colour) */
void f_088233BC(Cpu *c);   /* (task): a panel's parts changed: start again */
void f_088231C8(Cpu *c);   /* (task) */
void f_0880AEA8(Cpu *c);   /* (1, set, 0, 1, 2): load a sprite set */

/* task fields */
#define T_SUB        3      /* u8: the sub-state (0x088A6FF8's table) */
#define T_STATE      4      /* u8 */
#define T_STEP       5      /* u8 */
#define T_KIND       9      /* u8 */
#define T_WHICH      10     /* u8: which of its kind (0, 1, ...) */
#define T_SHOWN      12     /* u8 */
#define T_PICTURE    13     /* u8 */
#define T_X          18     /* s16 */
#define T_Y          22     /* s16 */
#define T_LAYER      24     /* s16 */
#define T_SHOWS      78     /* s8: the character it shows (-1 none) */
#define T_COUNTER    82     /* s16 */
#define T_DRAW_86    86     /* s16 */
#define T_PAD        112    /* s16: the player's pad slot (the Dramatic kinds' frames) */
#define T_SLOT_COPY  121    /* u8 */
#define T_GRID_ROW   139    /* u8 */
#define T_GRID_COL   140    /* u8 */
#define T_DRAW_148   148    /* u32 */
#define T_ALPHA      160    /* u8 */
#define T_DRAW_164   164    /* u32 */

#define G_FRAME20    32     /* u8: GAME + 0x20, the fight's frame counter */
#define G_TURN       197    /* s8: bit 0x80 while the first player's turn is over (training_turn) */
#define B_FREE_KIND  159
#define MODE_6       6
#define MODE_FREE    16

#define ANIMS        0x08A29FC4u   /* animation pointers: + 4 * kind */
#define CURRENT_SET  0x092E3E98u   /* u32: the display's sprite set */
#define SPRITE_SET   0x08A29A28u
#define GRID_X       0x08A2BB2Cu   /* s16 by column */
#define GRID_Y       0x08A2BB3Cu   /* s16 by row */

static int8_t mode_now(void) { return S8(GAME + G_MODE); }
static int team_mode(void) { return mode_now() == MODE_6 || (mode_now() == MODE_FREE && S8(BATTLE + B_FREE_KIND) == 2); }
static void step_up(gaddr t, int field) { *B(t + field) = (uint8_t)(*B(t + field) + 1); }

/* Clear a task's drawing state for a new kind (0x088A8664) */
static void task_reset(gaddr t, uint32_t kind) {
    *B(t + T_KIND) = (uint8_t)kind;
    *H(t + 20) = 0; *H(t + 16) = 0; *H(t + 38) = 0;
    *B(t + 15) = 0; *B(t + 14) = 0; *B(t + T_PICTURE) = 0; *B(t + T_SHOWN) = 0; *B(t + 11) = 0;
    *H(t + T_LAYER) = 7;
}

/* A sub-handler from a table by a task's byte, the registers as the original leaves them (a1 = the
   handler, a2 = the table) */
static void by_table(Cpu *c, gaddr t, int field, gaddr table) {
    gaddr fn = *W(table + *B(t + field) * 4u);
    c->r[4] = t; c->r[5] = fn; c->r[6] = table;
    rt_call_indirect(c, fn);
}
/* A step handler (task, player), as 0x088A7248 calls it: a1 = a2 = the player, a3 = the handler */
static void run_step(Cpu *c, gaddr t, gaddr p, gaddr table) {
    gaddr fn = *W(table + *B(t + T_STEP) * 4u);
    c->r[4] = t; c->r[5] = p; c->r[6] = p; c->r[7] = fn;
    rt_call_indirect(c, fn);
}

/* 0x088A6FF8 / 0x088A702C: by sub-state (+ 3) and by state (+ 4) */
static void by_sub(Cpu *c, gaddr t)   { by_table(c, t, T_SUB, 0x08A2BAD8u); }
static void by_state(Cpu *c, gaddr t) { by_table(c, t, T_STATE, 0x08A2BAF8u); }

/* 0x088A7060: the backdrop starts: sprite set, place, the animation for its kind */
static void backdrop_start(Cpu *c, gaddr t) {
    step_up(t, T_STATE);
    CALL2(f_088A8664, t, ((uint32_t)*B(t + T_WHICH) * 2 + 1) & 0xFF);
    *W(t + T_DRAW_148) = 1;
    *H(t + T_DRAW_86) = 0xB;
    *W(t + T_DRAW_164) = 1;
    *W(CURRENT_SET) = SPRITE_SET;
    *H(t + T_X) = 0xD0; *H(t + T_Y) = 0x8C; *H(t + T_LAYER) = 7;
    CALL2(f_0882196C, t, *W(ANIMS + (*B(t + T_WHICH) ? 3u : 2u) * 4));
}

/* 0x088A7164: a cursor frame starts, over its player's box (not in mode 6 / TEAM unless its player
   has chosen) */
static void frame_start(Cpu *c, gaddr t, gaddr p) {
    if (!(S16(p + F_DONE) & 0x20)) {
        if (mode_now() == MODE_6) return;
        if (mode_now() == MODE_FREE && S8(BATTLE + B_FREE_KIND) == 2) return;
    }
    step_up(t, T_STATE);
    *H(t + T_COUNTER) = 0;
    *W(t + T_DRAW_148) = 0;
    *H(t + T_DRAW_86) = 8;
    *B(t + T_SHOWS) = 0xFF;
    *B(t + T_GRID_ROW) = (uint8_t)S16(p + F_ROW);
    *B(t + T_GRID_COL) = (uint8_t)S16(p + F_COLUMN);
    CALL2(f_088A8664, t, ((uint32_t)*B(t + T_WHICH) * 2) & 0xFF);
    int8_t slot = S8(p + F_SLOT);
    *B(t + T_PICTURE) = (uint8_t)slot;
    *B(t + T_SLOT_COPY) = (uint8_t)slot;
    *B(t + T_SHOWN) = (uint8_t)slot ? 0xFF : 0;
    if (*B(t + T_WHICH)) *B(t + T_ALPHA) = 0x80;
}

/* 0x088A7248: a cursor frame's frame: its counter, then its step (0x08A2BB18) while its player
   fights, or while it is the other player's turn and that one is still choosing */
static void frame_run(Cpu *c, gaddr t, gaddr p) {
    int16_t n = (int16_t)(S16(t + T_COUNTER) + 0x80);
    *H(t + T_COUNTER) = (uint16_t)(n < 2560 ? n : 0);
    int16_t players = (int16_t)(S8(GAME + G_FIGHTS) | S8(GAME + G_CHOSE));
    int8_t slot = S8(p + F_SLOT);
    if (((1u << (slot & 31)) & 0xFFFF) & (uint16_t)players) { run_step(c, t, p, 0x08A2BB18u); return; }
    gaddr other = slot != 0 ? FIGHTER_1 : FIGHTER_2;
    if ((S8(GAME + G_TURN) & 0x80) && (S16(other + F_DONE) & 1)) run_step(c, t, p, 0x08A2BB18u);
}

/* 0x088A732C: next step */
static void next_step(gaddr t) { step_up(t, T_STEP); }

/* 0x088A733C: step 0: on to step 1, or 3 if its player's character is done; follow the cursor */
static void frame_step0(Cpu *c, gaddr t, gaddr p) {
    step_up(t, T_STEP);
    if (S16(p + F_DONE) & 1) *B(t + T_STEP) = (uint8_t)(*B(t + T_STEP) + 2);
    c->r[6] = p;
    CALL2(f_088A75D0, t, p);
}

/* 0x088A7390: step 1, choosing: follow the cursor, the frame's picture by its counter; shown while
   its player's cursor runs (or the character is done) */
static void frame_step1(Cpu *c, gaddr t, gaddr p) {
    if (S8(p + F_CHOSEN) & 1) step_up(t, T_STEP);
    CALL2(f_088A7540, t, p);
    uint32_t frame = ((uint32_t)(int32_t)(uint16_t)S16(t + T_COUNTER) >> 8) & 0xFFFF;
    CALL3(f_088A762C, t, p, frame);
    if ((S16(p + F_DONE) & 1) || *W(p + F_CURSOR_ON)) CALL1(f_088215C4, t);
}

/* 0x088A7420: step 2, chosen: blinks (every other frame) */
static void frame_step2(Cpu *c, gaddr t, gaddr p) {
    if (S16(p + F_DONE) & 1) step_up(t, T_STEP);
    CALL3(f_088A762C, t, p, 0);
    if ((uint32_t)(*B(GAME + G_FRAME20) + S8(p + F_SLOT)) & 1) CALL1(f_088215C4, t);
}

/* 0x088A749C: step 3, done: back to the start if its player takes the character back (mode 6 /
   TEAM); on to the next state once the speed is set */
static void frame_step3(Cpu *c, gaddr t, gaddr p) {
    if (team_mode() && !(S16(p + F_DONE) & 1)) { *B(t + T_STEP) = 0; *B(t + T_STATE) = 0; }
    if (S16(GAME + G_FRAME) & 0xFF00) step_up(t, T_STATE);
    CALL3(f_088A762C, t, p, 0);
    CALL1(f_088215C4, t);
}

/* 0x088A7540: follow the cursor, with a tick when it moves onto a random box (every fourth frame) */
static void frame_follow(Cpu *c, gaddr t, gaddr p) {
    if (!(S8(p + F_CHOSEN) & 1) && *B(t + T_WHICH) == 0 && S8(p + F_RANDOM_BOX) != 0 && S8(p + F_BOX) == 0
        && (*B(GAME + G_FRAME20) & 3) == 0)
        CALL3(f_0887C4CC, 0, 0x38, 0xC0);
    CALL2(f_088A75D0, t, p);
}

/* 0x088A75D0: the frame onto its player's box */
static void frame_place(gaddr t, gaddr p) {
    *B(t + T_SHOWS) = (uint8_t)S8(p + F_CHARACTER);
    int16_t col = S16(p + F_COLUMN), row = S16(p + F_ROW);
    *B(t + T_GRID_ROW) = (uint8_t)row;
    *B(t + T_GRID_COL) = (uint8_t)col;
    *H(t + T_X) = (uint16_t)S16(GRID_X + (uint32_t)((int8_t)col * 2));
    *H(t + T_Y) = (uint16_t)S16(GRID_Y + (uint32_t)((int8_t)row * 2));
}

/* 0x088A762C: the frame's animation: by its player's slot, or for the second frame by frame parity
   (6 / 7), at picture `frame` */
static void frame_anim(Cpu *c, gaddr t, gaddr p, uint32_t frame) {
    uint32_t kind = (uint8_t)S8(p + F_SLOT);
    if (*B(t + T_WHICH)) kind = (((kind + *B(GAME + G_FRAME20)) & 0xFF & 1) + 6) & 0xFF;
    CALL2(f_0882196C, t, *W(ANIMS + kind * 4) + (frame & 0xFFFF) * 8);
}

/* ---- mode 6 / TEAM: the portraits and the team list ---- */
#define B_FIGHT_STATE 79
#define MODE_SURVIVAL 7
#define TEAM_LIST_1  0x09517A28u   /* a side's team: + 0 last member, + 1 member now, + 3 / + 6 by member */
#define TEAM_LIST_2  0x09517A50u
#define TEAM_NAMES   0x08A2BB80u   /* char *: by member (+ 0), characters' names by character (+ 16) */
#define S_TEAM_MARK  0x08A2BB98u
#define NAME_COLOURS 0x08A2BB78u   /* u16: + 2 by character */
#define PORTRAIT_UP  0x08A2BB6Cu   /* s16 by which: how far above 0xCC */

static int player_up(gaddr p) {   /* its player fights, or it's the first player's turn over */
    int players = S8(GAME + G_FIGHTS) | S8(GAME + G_CHOSE);
    return (players & (1 << (S8(p + F_SLOT) & 31))) || (S8(GAME + G_TURN) & 0x80);
}
static void text0(Cpu *c, gaddr s, int32_t x, int32_t y, uint32_t colour) { CALL5(f_0880A6CC, s, 0, (uint32_t)x, (uint32_t)y, colour); }

/* 0x088A76CC: a big portrait starts, placed by mode (Survival's fights 4 / 5 by who is present) */
static void portrait_start(Cpu *c, gaddr t, gaddr p) {
    if (!player_up(p)) return;
    step_up(t, T_STATE);
    *W(t + T_DRAW_148) = 0;
    *H(t + T_DRAW_86) = 0xB;
    *W(t + T_DRAW_164) = 1;
    CALL2(f_088A8664, t, 0);
    int8_t state = S8(BATTLE + B_FIGHT_STATE);
    *B(t + T_SHOWS) = 0xFF;
    if (mode_now() == MODE_SURVIVAL && (state == 4 || state == 5)) {
        *H(t + T_Y) = 0xB4;
        int8_t slot = S8(p + F_SLOT);
        if (S8(GAME + G_PRESENT) == 2) *H(t + T_X) = slot == 0 ? 0x130 : 0x158;
        else *H(t + T_X) = slot == 0 ? 0x28 : 0x50;
        return;
    }
    *H(t + T_X) = S8(p + F_SLOT) ? 0x130 : 0x50;
    *H(t + T_Y) = 0xCC;
}

/* 0x088A781C: the portrait shows its player's character (the first) or the second's picture; the
   first only while its player chooses or has chosen */
static void portrait_run(Cpu *c, gaddr t, gaddr p) {
    uint32_t ch = (uint8_t)S8(p + F_CHARACTER);
    int same = (int32_t)S8(t + T_SHOWS) == (int32_t)ch;
    if (*B(t + T_WHICH) == 0) {
        if (!same) CALL2(f_0882196C, t, *W(ANIMS + 16) + ch * 8);
        if (!(S16(p + F_DONE) & 1) && !*W(p + F_CURSOR_ON)) return;
        *B(t + T_SHOWS) = (uint8_t)ch;
        CALL1(f_088215C4, t);
        return;
    }
    if (!same) CALL2(f_0882196C, t, *W(ANIMS + 20));
    *B(t + T_SHOWS) = (uint8_t)ch;
    CALL1(f_088215C4, t);
}

/* 0x088A7918: a team member's mark starts (which < 3: member which's) */
static void member_start(Cpu *c, gaddr t, gaddr p) {
    if (player_up(p)) {
        step_up(t, T_STATE);
        *W(t + T_DRAW_148) = 0;
        *H(t + T_DRAW_86) = 0xB;
        *W(t + T_DRAW_164) = 1;
        CALL2(f_088A8664, t, 0);
        int16_t x = S8(p + F_SLOT) ? 0x130 : 0x50;
        *B(t + T_SHOWS) = 0xFF;
        *H(t + T_X) = (uint16_t)x;
        *H(t + T_Y) = (uint16_t)(0xCC - S16(PORTRAIT_UP + *B(t + T_WHICH) * 2u));
    }
    int16_t w = (int16_t)(*B(t + T_WHICH) & 0xFF);
    if (w < 3) {
        *B(t + T_SHOWN) = 1;
        *B(t + T_PICTURE) = (uint8_t)w;
        CALL2(f_0882196C, t, *W(ANIMS + 20) + (uint32_t)w * 8 + 8);
    } else CALL2(f_0882196C, t, *W(ANIMS + 20));
}

/* 0x088A7A4C: a team member's line: step 0 its mark (lit for the member choosing now), then its name
   and character in the side's list */
static void member_run(Cpu *c, gaddr t, gaddr p) {
    int8_t slot = S8(p + F_SLOT);
    gaddr list = slot ? TEAM_LIST_2 : TEAM_LIST_1;
    int32_t x = slot ? 0x148 : 0x20;
    uint32_t which = *B(t + T_WHICH);
    if (*B(t + T_STEP) == 0) {
        if ((int32_t)which < 3) {
            *B(t + T_PICTURE) = S8(list) == (int32_t)which ? (uint8_t)(int8_t)(slot + 4) : 6;
            if (S16(p + F_DONE) & 0x20) {
                if (S8(list) < (int32_t)which) step_up(t, T_STATE);
                else { *B(t + T_STEP) = (uint8_t)(*B(t + T_STEP) + 1); *B(t + T_SHOWN) = 0; }
            }
        } else {
            int32_t member = (int32_t)which - 3;
            *B(t + T_ALPHA) = S8(list) == member ? 0xFF : 0xC0;
            if ((S16(p + F_DONE) & 0x20) && S8(list) < member) step_up(t, T_STATE);
        }
        CALL1(f_088215C4, t);
        return;
    }
    int32_t w = (int8_t)which;
    int32_t y = (int16_t)(w * 24 + 0x20);
    text0(c, *W(TEAM_NAMES + (uint32_t)w * 4), x, y - 1, 4);
    text0(c, S_TEAM_MARK, x, y, 9);
    if (!(S8(list + 1) < (int32_t)*B(t + T_WHICH))) {
        if (slot == 0) x = (int16_t)(x + 0x10);
        int32_t ch = S8(list + (uint32_t)w + 6);
        text0(c, *W(TEAM_NAMES + (uint32_t)ch * 4 + 16), x, (int16_t)(y + 8), *H(NAME_COLOURS + (uint32_t)ch * 2 + 2));
    }
    int32_t want = S8(list + *B(t + T_WHICH) + 3);
    if ((int32_t)S8(t + T_SHOWS) != want) {
        CALL2(f_0882196C, t, *W(ANIMS + 16) + (uint32_t)want * 8);
        *B(t + T_SHOWS) = (uint8_t)want;
    }
    if (!(S8(list + 1) < (int32_t)*B(t + T_WHICH))) CALL1(f_088215C4, t);
}

/* ---- the Dramatic kinds' cursor frames (by the player's pad slot, + 775) ---- */
#define F_PAD_SLOT   775    /* s8 */

/* 0x088A7CEC: start */
static void dframe_start(Cpu *c, gaddr t, gaddr p) {
    step_up(t, T_STATE);
    *H(t + T_COUNTER) = 0;
    *W(t + T_DRAW_148) = 0;
    *H(t + T_DRAW_86) = 8;
    *B(t + T_SHOWS) = 0xFF;
    *B(t + T_GRID_ROW) = (uint8_t)S16(p + F_ROW);
    *B(t + T_GRID_COL) = (uint8_t)S16(p + F_COLUMN);
    CALL2(f_088A8664, t, *B(t + T_WHICH));
    *B(t + T_SHOWN) = S8(p + F_PAD_SLOT) ? 0xFF : 0;
    int8_t pad = S8(p + F_PAD_SLOT);
    *H(t + T_PAD) = (uint16_t)(int16_t)pad;
    *B(t + T_PICTURE) = (uint8_t)pad;
    *B(t + T_SLOT_COPY) = (uint8_t)pad;
    if (*B(t + T_WHICH)) *B(t + T_ALPHA) = 0x80;
}

/* 0x088A7D94: a frame: the counter, then the step (0x08A2BBAC) */
static void dframe_run(Cpu *c, gaddr t, gaddr p) {
    int16_t n = (int16_t)(S16(t + T_COUNTER) + 0x80);
    *H(t + T_COUNTER) = (uint16_t)(n < 2560 ? n : 0);
    run_step(c, t, p, 0x08A2BBACu);
}

/* 0x088A7DFC: step 0, then (0x088A7E20) on as 0x088A733C does */
static void dframe_step0(Cpu *c, gaddr t, gaddr p) {
    step_up(t, T_STEP);
    c->r[6] = *B(t + T_STEP);
    CALL2(f_088A7E20, t, p);
}

/* 0x088A7E74: choosing (as 0x088A7390, with 0x088A7FD0) */
static void dframe_step1(Cpu *c, gaddr t, gaddr p) {
    if (S8(p + F_CHOSEN) & 1) step_up(t, T_STEP);
    CALL2(f_088A7540, t, p);
    CALL3(f_088A7FD0, t, p, (uint32_t)((int32_t)S16(t + T_COUNTER) >> 8) & 0xFFFF);
    if ((S16(p + F_DONE) & 1) || *W(p + F_CURSOR_ON)) CALL1(f_088215C4, t);
}

/* 0x088A7F00: chosen: blinks (by the pad slot) */
static void dframe_step2(Cpu *c, gaddr t, gaddr p) {
    if (S16(p + F_DONE) & 1) step_up(t, T_STEP);
    CALL3(f_088A7FD0, t, p, 0);
    if ((uint32_t)(*B(GAME + G_FRAME20) + S16(t + T_PAD)) & 1) CALL1(f_088215C4, t);
}

/* 0x088A7F74: done: on to the next state once the speed is set */
static void dframe_step3(Cpu *c, gaddr t, gaddr p) {
    if (S16(GAME + G_FRAME) & 0xFF00) step_up(t, T_STATE);
    CALL3(f_088A7FD0, t, p, 0);
    CALL1(f_088215C4, t);
}

/* 0x088A7FD0: the frame's animation, by pad slot (the second frame: 3 / 4 by frame parity) */
static void dframe_anim(Cpu *c, gaddr t, uint32_t frame) {
    uint32_t kind = (uint32_t)S16(t + T_PAD) & 0xFF;
    if (*B(t + T_WHICH)) kind = (((kind + *B(GAME + G_FRAME20)) & 0xFF & 1) + 3) & 0xFF;
    CALL2(f_0882196C, t, *W(ANIMS + kind * 4 + 32) + (frame & 0xFFFF) * 8);
}

/* ---- the Dramatic kinds' portraits (by layout, side and pad slot) ---- */
#define B_LAYOUT     56     /* s16: 1 / 2 / 3 */
#define DRAMA_PICS_1 0x08A2BBD0u   /* u8 by (layout - 1) * 4 + slot: the portrait */
#define DRAMA_X_1    0x08A2BBDCu   /* s16 by layout * 3 (+ 6 with two players present, - 3 with one) + picture */
#define DRAMA_PICS_2 0x08A2BC10u
#define DRAMA_X_2    0x08A2BC1Cu

static int32_t drama_place(int32_t pic) {
    int32_t layout = S16(BATTLE + B_LAYOUT);
    int32_t k = (int16_t)(S8(GAME + G_PRESENT) == 2 ? layout * 3 + 6 : layout * 3 - 3);
    return k + pic;
}

/* 0x088A8070: the opponent's portrait starts */
static void dportrait_start(Cpu *c, gaddr t, gaddr p) {
    step_up(t, T_STATE);
    *W(t + T_DRAW_148) = 0;
    *H(t + T_DRAW_86) = 0xB;
    *W(t + T_DRAW_164) = 1;
    *H(t + T_COUNTER) = 0;
    CALL2(f_088A8664, t, 0);
    int32_t at = (S16(BATTLE + B_LAYOUT) - 1) * 4 + S8(p + F_SLOT);
    *H(t + T_PAD) = *B(DRAMA_PICS_1 + (uint32_t)at);
    *B(t + T_SHOWS) = 0xFF;
    *H(t + T_X) = (uint16_t)S16(DRAMA_X_1 + (uint32_t)(drama_place(S16(t + T_PAD)) * 2));
    *H(t + T_Y) = 0xB4;
}

/* 0x088A8174: the portrait shows its player's character, while that one chooses or has chosen */
static void dportrait_run(Cpu *c, gaddr t, gaddr p) {
    int8_t ch = S8(p + F_CHARACTER);
    if ((int32_t)S8(t + T_SHOWS) != (int32_t)(uint8_t)ch) {
        CALL2(f_0882196C, t, *W(ANIMS + 16) + (uint32_t)(uint8_t)ch * 8);
        *B(t + T_SHOWS) = (uint8_t)ch;
    }
    if ((S16(p + F_DONE) & 1) || *W(p + F_CURSOR_ON)) CALL1(f_088215C4, t);
}

/* 0x088A8254: a player's marker starts (by pad slot; the second one a pixel higher, half seen) */
static void dmarker_start(Cpu *c, gaddr t, gaddr p) {
    step_up(t, T_STATE);
    *W(t + T_DRAW_148) = 0;
    *H(t + T_DRAW_86) = 8;
    *H(t + T_COUNTER) = 0;
    CALL2(f_088A8664, t, 0);
    int32_t at = (S16(BATTLE + B_LAYOUT) - 1) * 4 + S8(p + F_SLOT);
    *H(t + T_PAD) = *B(DRAMA_PICS_2 + (uint32_t)at);
    *B(t + T_PICTURE) = (uint8_t)S8(p + F_PAD_SLOT);
    *B(t + T_SHOWN) = S8(p + F_PAD_SLOT) ? 0xFF : 0;
    *B(t + T_SHOWS) = 0xFF;
    *H(t + T_X) = (uint16_t)S16(DRAMA_X_2 + (uint32_t)(drama_place(S16(t + T_PAD)) * 2));
    *H(t + T_Y) = 0xB4;
    if (*B(t + T_WHICH)) {
        *B(t + T_ALPHA) = 0x80;
        *H(t + T_Y) = (uint16_t)(S16(t + T_Y) - 1);
    }
}

/* 0x088A8388: the marker: its pad slot's picture, or (the second) by its counter */
static void dmarker_run(Cpu *c, gaddr t, gaddr p) {
    if (*B(t + T_WHICH) == 0) CALL2(f_0882196C, t, *W(ANIMS + 20) + (uint32_t)(S8(p + F_PAD_SLOT) * 8) + 0x20);
    else CALL2(f_0882196C, t, *W(ANIMS + 56) + (uint32_t)(((int32_t)S16(t + T_COUNTER) >> 8) * 8));
    CALL1(f_088215C4, t);
}

/* ---- the panels that blink ---- */
#define P_STATE      128    /* u8: 0x088A8698's table */
#define P_KIND       92     /* u8: which of the fighter's parts it watches (0: none) */
#define P_FIGHTER    124    /* u32 */
#define P_SEEN       140    /* u8: the part's value it was set up for */
#define P_RISING     131    /* u8: the fade's direction */
#define P_FADE       48     /* u8 [4]: the corners' alpha */
#define PANEL_PLACES 0x08A2BC80u   /* s16 [6] by kind */
#define PANEL_TINTS  0x08A2BD64u   /* u8 [3] by mode */

/* 0x088A86CC: a panel: started again when its part changes; then its fade between 0x40 and 0xF0 */
static void panel_run(Cpu *c, gaddr t) {
    gaddr f = *W(t + P_FIGHTER);
    uint32_t kind = *B(t + P_KIND);
    if (f) {
        uint32_t seen = *B(t + P_SEEN), now;
        int32_t k = (int32_t)kind;
        if (k >= 11 && k < 15) now = *B(f + 6);
        else if (k >= 17 && k < 19) now = (uint32_t)((int32_t)S16(f + F_DONE) >> 8) & 0xFF;
        else now = (uint32_t)S16(f + F_DONE) & 0xFF;
        if (now != seen) { CALL1(f_088233BC, t); kind = *B(t + P_KIND); }
    }
    if (kind == 0) return;
    int rising = *B(t + P_RISING);
    int32_t a = (int32_t)*B(t + P_FADE) + (rising ? 4 : -4);
    if (rising ? a >= 241 : a < 64) {
        *B(t + P_RISING) = (uint8_t)(rising ^ 1);
        for (int i = 0; i < 4; i++) *B(t + P_FADE + (uint32_t)i) = rising ? 0xF0 : 0x40;
        return;
    }
    *B(t + P_FADE) = (uint8_t)a;
    for (int i = 1; i < 4; i++) *B(t + P_FADE + (uint32_t)i) = (uint8_t)(*B(t + P_FADE + (uint32_t)i) + (rising ? 4 : -4));
}

/* 0x088A885C: a panel is set up: its places by kind, and (kind 0) the mode's colours, else a fade */
static void panel_setup(gaddr t) {
    step_up(t, P_STATE);
    *B(t + 93) = 1;
    uint32_t kind = *B(t + P_KIND);
    *B(t + 55) = kind ? 7 : 6;
    *B(t + 56) = 1;
    *B(t + 1) = 1;
    *B(t + T_SUB) = 0;
    *B(t + 136) = 0xC0;
    uint32_t i = (kind * 6) & 0xFFFF;
    *H(t + 6) = (uint16_t)S16(PANEL_PLACES + i * 2);
    *H(t + 10) = (uint16_t)S16(PANEL_PLACES + (i + 1) * 2);
    if (kind == 0) {
        gaddr tint = PANEL_TINTS + (uint32_t)(S8(GAME + G_MODE) * 3);
        for (int k = 0; k < 3; k++) {
            uint8_t v = *B(tint + (uint32_t)k);
            gaddr at = t + (k == 0 ? 36u : k == 1 ? 42u : 48u);
            for (int j = 3; j >= 0; j--) *B(at + (uint32_t)j) = v;
        }
    } else {
        for (int j = 3; j >= 0; j--) { *B(t + 42 + (uint32_t)j) = 0; }
        for (int j = 3; j >= 0; j--) { *B(t + 36 + (uint32_t)j) = 0; }
        for (int j = 3; j >= 0; j--) { *B(t + 48 + (uint32_t)j) = 0xF0; }
        *B(t + P_RISING) = 0;
    }
    *H(t + 12) = (uint16_t)S16(PANEL_PLACES + (i + 2) * 2);
    *H(t + 14) = (uint16_t)S16(PANEL_PLACES + (i + 3) * 2);
    *H(t + 24) = (uint16_t)S16(PANEL_PLACES + (i + 4) * 2);
    *H(t + 26) = (uint16_t)S16(PANEL_PLACES + (i + 5) * 2);
}

/* ---- the backdrop's banner ---- */
#define BANNER_SET   0x08A2BFA4u
#define BANNER_ANIM  0x08A2BFA0u   /* u32: its animation */

/* 0x088A8F48: the banner starts, by its sub-state: 0 loads its sprite set (at 0, 0x100), 1 / 2 at
   (0xC0, 0x28) / (0xC0, 0x80) */
static void banner_start(Cpu *c, gaddr t) {
    step_up(t, T_STATE);
    *W(t + T_DRAW_148) = 0;
    *H(t + T_DRAW_86) = 0xE;
    *B(t + T_PICTURE) = 0; *B(t + T_SHOWN) = 0;
    *H(t + 38) = 0; *B(t + 14) = 0; *B(t + 11) = 0;
    *H(t + T_LAYER) = 5;
    uint32_t sub = *B(t + T_SUB);
    if (sub == 0) {
        *B(t + T_KIND) = 1;
        *H(t + T_X) = 0; *H(t + T_Y) = 0x100;
        CALL5(f_0880AEA8, 1, BANNER_SET, 0, 1, 2);
    } else {
        *B(t + T_KIND) = 0;
        *H(t + T_X) = 0xC0; *H(t + T_Y) = sub == 1 ? 0x28 : 0x80;
    }
    CALL2(f_0882196C, t, *W(BANNER_ANIM));
}

SFA_FUNC(088A8664, game_bdisp_reset)        { task_reset(ARG(0), ARG(1)); c->r[5] = 7; c->r[6] = 0; }   /* (a1 / a2 as it leaves them: translated callers) */
SFA_FUNC(088A6FF8, game_bdisp_by_sub)       { SELECT_FRAME(0x20, by_sub(c, ARG(0))); }
SFA_FUNC(088A702C, game_bdisp_by_state)     { SELECT_FRAME(0x20, by_state(c, ARG(0))); }
SFA_FUNC(088A7060, game_bdisp_backdrop)     { SELECT_FRAME(0x20, backdrop_start(c, ARG(0))); }
SFA_FUNC(088A7110, game_bdisp_draw)         { SELECT_FRAME(0x20, CALL1(f_088215C4, ARG(0))); }
SFA_FUNC(088A7164, game_bdisp_frame_start)  { SELECT_FRAME(0x20, frame_start(c, ARG(0), ARG(1))); }
SFA_FUNC(088A7248, game_bdisp_frame_run)    { SELECT_FRAME(0x20, frame_run(c, ARG(0), ARG(1))); }
SFA_FUNC(088A732C, game_bdisp_next_step)    { next_step(ARG(0)); }
SFA_FUNC(088A733C, game_bdisp_frame_step0)  { SELECT_FRAME(0x20, frame_step0(c, ARG(0), ARG(1))); }
SFA_FUNC(088A7390, game_bdisp_frame_step1)  { SELECT_FRAME(0x20, frame_step1(c, ARG(0), ARG(1))); }
SFA_FUNC(088A7420, game_bdisp_frame_step2)  { SELECT_FRAME(0x20, frame_step2(c, ARG(0), ARG(1))); }
SFA_FUNC(088A749C, game_bdisp_frame_step3)  { SELECT_FRAME(0x20, frame_step3(c, ARG(0), ARG(1))); }
SFA_FUNC(088A7540, game_bdisp_frame_follow) { SELECT_FRAME(0x20, frame_follow(c, ARG(0), ARG(1))); }
SFA_FUNC(088A75D0, game_bdisp_frame_place)  { frame_place(ARG(0), ARG(1)); }
SFA_FUNC(088A762C, game_bdisp_frame_anim)   { SELECT_FRAME(0x20, frame_anim(c, ARG(0), ARG(1), ARG(2))); }
SFA_FUNC(088A7CEC, game_bdisp_dframe_start) { SELECT_FRAME(0x20, dframe_start(c, ARG(0), ARG(1))); }
SFA_FUNC(088A7D94, game_bdisp_dframe_run)   { SELECT_FRAME(0x20, dframe_run(c, ARG(0), ARG(1))); }
SFA_FUNC(088A7DFC, game_bdisp_dframe_step0) { SELECT_FRAME(0x20, dframe_step0(c, ARG(0), ARG(1))); }
SFA_FUNC(088A7E20, game_bdisp_dframe_on)    { SELECT_FRAME(0x20, frame_step0(c, ARG(0), ARG(1))); }   /* (the same as 0x088A733C) */
SFA_FUNC(088A7E74, game_bdisp_dframe_step1) { SELECT_FRAME(0x20, dframe_step1(c, ARG(0), ARG(1))); }
SFA_FUNC(088A7F00, game_bdisp_dframe_step2) { SELECT_FRAME(0x20, dframe_step2(c, ARG(0), ARG(1))); }
SFA_FUNC(088A7F74, game_bdisp_dframe_step3) { SELECT_FRAME(0x20, dframe_step3(c, ARG(0), ARG(1))); }
SFA_FUNC(088A7FD0, game_bdisp_dframe_anim)  { SELECT_FRAME(0x20, dframe_anim(c, ARG(0), ARG(2))); }
SFA_FUNC(088A76CC, game_bdisp_portrait_start) { SELECT_FRAME(0x20, portrait_start(c, ARG(0), ARG(1))); }
SFA_FUNC(088A781C, game_bdisp_portrait_run)   { SELECT_FRAME(0x20, portrait_run(c, ARG(0), ARG(1))); }
SFA_FUNC(088A7918, game_bdisp_member_start)   { SELECT_FRAME(0x30, member_start(c, ARG(0), ARG(1))); }
SFA_FUNC(088A7A4C, game_bdisp_member_run)     { SELECT_FRAME(0x40, member_run(c, ARG(0), ARG(1))); }
SFA_FUNC(088A8070, game_bdisp_dportrait_start) { SELECT_FRAME(0x20, dportrait_start(c, ARG(0), ARG(1))); }
SFA_FUNC(088A8174, game_bdisp_dportrait_run)   { SELECT_FRAME(0x20, dportrait_run(c, ARG(0), ARG(1))); }
SFA_FUNC(088A8254, game_bdisp_dmarker_start)   { SELECT_FRAME(0x20, dmarker_start(c, ARG(0), ARG(1))); }
SFA_FUNC(088A8388, game_bdisp_dmarker_run)     { SELECT_FRAME(0x20, dmarker_run(c, ARG(0), ARG(1))); }
SFA_FUNC(088A8648, game_bdisp_8648)            { SELECT_FRAME(0x20, f_088231C8(c)); }
SFA_FUNC(088A8698, game_bdisp_panel_by_state)  { SELECT_FRAME(0x20, by_table(c, ARG(0), P_STATE, 0x08A2BD94u)); }
SFA_FUNC(088A86CC, game_bdisp_panel_run)       { SELECT_FRAME(0x20, panel_run(c, ARG(0))); }
SFA_FUNC(088A885C, game_bdisp_panel_setup)     { panel_setup(ARG(0)); }
SFA_FUNC(088A8F14, game_bdisp_banner_by_state) { SELECT_FRAME(0x20, by_table(c, ARG(0), T_STATE, 0x08A2BFE4u)); }
SFA_FUNC(088A8F48, game_bdisp_banner_start)    { SELECT_FRAME(0x30, banner_start(c, ARG(0))); }

/* ---- a kind's marker set up ---------------------------------------------------------------------- */

void f_089FB928(Cpu *c);   /* (n): n as a double (a0 / a1 back as v0 / v1) */
void f_089FB6A8(Cpu *c);   /* (a, b): a / b, doubles */
void f_089FBA04(Cpu *c);   /* (a): a double as a whole number */

#define MARKER_OUTER   0x08A3F440u   /* 16 bytes by kind: two u16 places */
#define MARKER_INNER   0x08A3F4A0u   /* 4 bytes by kind */
#define MARKER_SCALE   0x08A3F4B8u   /* a double */
#define B_KIND_159     159

/* A whole number divided by MARKER_SCALE, through the game's double routines. */
static int32_t scaled_down(Cpu *c, int32_t n) {
    ARG(0) = (uint32_t)n; f_089FB928(c);
    ARG(0) = c->r[2]; ARG(1) = c->r[3]; ARG(2) = *W(MARKER_SCALE); ARG(3) = *W(MARKER_SCALE + 4); f_089FB6A8(c);
    ARG(0) = c->r[2]; ARG(1) = c->r[3]; f_089FBA04(c);
    return (int32_t)c->r[2];
}

/* (marker): by its kind (+92) its shades, two places and state: the kind the battle has chosen (+159)
   is bright, 8 further out and 4 nearer, in state 1; another is dimmer, in state 2. Then +12, +14 and
   +6 are divided by the scale. */
SFA_FUNC(088EAF40, kind_marker_setup) {
    gaddr marker = ARG(0);
    uint32_t kind = *B(marker + 92);
    gaddr outer = MARKER_OUTER + kind * 16, inner = MARKER_INNER + kind * 4;
    int chosen = (uint32_t)S8(0x092E1228u + B_KIND_159) == kind;
    *B(marker + 136) = chosen ? 0xFF : 0xC0;
    static const uint8_t shades[12] = { 51, 50, 49, 48, 45, 44, 43, 42, 39, 38, 37, 36 };
    for (int i = 0; i < 12; i++) *B(marker + shades[i]) = chosen ? 0xFF : 0x80;
    *H(marker + 12) = 0; *H(marker + 24) = 0;
    uint32_t out = chosen ? 8 : 0, in = chosen ? 0xFFFFFFFCu : 0;
    *H(marker + 14) = (uint16_t)(*H(outer) + out);
    *H(marker + 26) = (uint16_t)(*H(outer + 2) + out);
    *H(marker + 6) = (uint16_t)(*H(inner) + in);
    *H(marker + 10) = (uint16_t)(*H(inner + 2) + in);
    *B(marker + 56) = chosen ? 1 : 2;
    static const uint8_t scaled[3] = { 12, 14, 6 };
    for (int i = 0; i < 3; i++) *H(marker + scaled[i]) = (uint16_t)scaled_down(c, S16(marker + scaled[i]));
}

/* ---- a row rising by its player's side ---- */

#define SELECT_SPRITES 0x092E3E98u   /* +4: the sprites' table */

void f_0889CFE8(Cpu *c);   /* (record, layer): set up */
void f_0889CEE4(Cpu *c);   /* (record, n): its motion */
void f_0889CE34(Cpu *c);   /* (record, n): its animation */
void f_08899FD0(Cpu *c);   /* (record, fighter): its row for the character */

/* (record, player): once the player's speed is done, the next state; otherwise the next part: set up on
   layer 1, rising at 1, kind 2 drawn by setting 8, the motion and animation for the player's side, and
   its row. */
SFA_FUNC(0889B90C, row_rise_by_side) {
    gaddr record = ARG(0), player = ARG(1);
    if (S16(player + F_DONE) & DONE_SPEED) {
        *B(record + 5) = 0;
        *B(record + 4) = (uint8_t)(*B(record + 4) + 1);
        return;
    }
    ARG(0) = record; ARG(1) = 1; f_0889CFE8(c);
    *W(record + 20) = 0;
    *B(record + 6) = (uint8_t)(*B(record + 6) + 1);
    *W(record + 100) = 0xFFFF0000u;
    *W(record + 148) = 2;
    *H(record + 86) = 8;
    *W(record + 164) = 0;
    *W(SELECT_SPRITES + 4) = 0x08A27FFCu;
    uint32_t side2 = (uint32_t)(S8(player + F_SLOT) * 2);
    ARG(0) = record; ARG(1) = (side2 + 3) & 0xFFFF; f_0889CEE4(c);
    ARG(0) = record; ARG(1) = (side2 + 0xD) & 0xFFFF; f_0889CE34(c);
    ARG(0) = record; ARG(1) = player; f_08899FD0(c);
}

/* (record, player): once the player's character is done, the next state's step; otherwise the next
   part: set up on layer 1, moving at 1.5 towards the player's side, and its row. */
void f_0889C0D4(Cpu *c);   /* (record, fighter): its row */
SFA_FUNC(0889C04C, row_start_by_side) {
    gaddr record = ARG(0), player = ARG(1);
    if (S16(player + F_DONE) & DONE_CHARACTER) { *B(record + 5) = (uint8_t)(*B(record + 5) + 1); return; }
    *B(record + 6) = (uint8_t)(*B(record + 6) + 1);
    ARG(0) = record; ARG(1) = 1; f_0889CFE8(c);
    *W(record + 96) = S8(player + F_SLOT) == 0 ? 0x00018000u : 0xFFFE8000u;
    ARG(0) = record; ARG(1) = player; f_0889C0D4(c);
}

/* ---- the rows by character ---- */

#define ROW_STEPS      0x08A2AC6Cu   /* u16 by character: low byte the step, bit 15 lifts every second row */
#define ROW_TOPS       0x08ACCABCu   /* u8 by character: + 0xF4 */
#define ROWS           0x08A297ECu   /* six bytes a row: +2 y, +4 top */

/* (object, fighter): the rows set for the fighter's character: from -256, 0x28 then the step in turn
   (the top on every second row), up to the top + 0x28, eleven at most; the rest at -256. +77 = step
   + 0x28; gives the top. */
SFA_FUNC(0889D830, rows_by_character) {
    gaddr o = ARG(0), fighter = ARG(1);
    int32_t character = S8(fighter + 338);
    uint32_t h = *H(ROW_STEPS + (uint32_t)character * 2), lift = h & 0x8000, step = h & 0xFF;
    uint32_t top = *B(ROW_TOPS + (uint32_t)character) + 0xF4;
    *B(o + 77) = (uint8_t)(step + 0x28);
    int32_t limit = (int32_t)top + 0x28, y = -256;
    gaddr row = ROWS;
    uint32_t k = 0xB, n = 0xA;
    int plain = 1;
    if (limit >= -256) {
        for (;;) {
            if (plain) { y += 0x28; *H(row + 2) = (uint16_t)y; }
            else {
                y += (int32_t)step;
                *H(row + 2) = (uint16_t)y;
                if (lift) *H(row + 2) = (uint16_t)(S16(row + 2) - 8);
                *H(row + 4) = (uint16_t)top;
            }
            k = n; n = (k - 1) & 0xFFFF; row += 6;
            if (k == 0 || limit < y) break;
            plain = !plain;
        }
    }
    while (k != 0) { k = n; *H(row + 2) = 0xFF00; n = (k - 1) & 0xFFFF; row += 6; }
    RETURN(top);
}

/* ---- the VS screen's name and portrait arriving ---- */

#define VS_PALETTE_A   0x60          /* the object's two palette lists */
#define VS_PALETTE_B   0x68

void f_0889FC84(Cpu *c);   /* (object, list): its palette list stepped */
void f_088215C4(Cpu *c);   /* (object): drawn */
void f_088988FC(Cpu *c);   /* (fighter): its display side */
void f_0889CF90(Cpu *c);   /* (object, n) */
void f_0889FBF8(Cpu *c);   /* (object, side, stage): its pictures */
void f_0889EAE0(Cpu *c);   /* (object): at once */

/* (object): the VS name: step 0 waits +82 frames (none when the labels show at once), then sets its bit
   (1 << +10) in GAME +20; step 1 waits for GAME +20 bit 15, then moves on (bit 2 set for the first).
   Every frame its two palette lists step on and it is drawn. */
SFA_FUNC(0889E8E4, vs_name) {
    gaddr o = ARG(0);
    uint8_t step = *B(o + 5);
    if (step == 0) {
        if (S8(BATTLE + 81) != 0) *B(o + 5) = 1;
        else {
            int16_t n = (int16_t)(S16(o + 82) - 1);
            *H(o + 82) = (uint16_t)n;
            if (n == 0) {
                *B(o + 5) = (uint8_t)(step + 1);
                *H(GAME + 20) = (uint16_t)((uint32_t)(int32_t)S16(GAME + 20) | (1u << (*B(o + 10) & 31)));
            }
        }
    } else if (S16(GAME + 20) < 0) {
        *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
        if (*B(o + 10) == 0) *H(GAME + 20) = (uint16_t)((uint32_t)(int32_t)S16(GAME + 20) | 4);
    }
    ARG(0) = o; ARG(1) = o + VS_PALETTE_A; f_0889FC84(c);
    ARG(0) = o; ARG(1) = o + VS_PALETTE_B; f_0889FC84(c);
    ARG(0) = o; f_088215C4(c);
}

/* (object): the VS portrait: its first frame sets it up (x 0x78 or 0x108 by its fighter's display side,
   its pictures by the stage); then it moves on at once when the labels show at once, or with the
   screen's step 2. */
SFA_FUNC(0889E9F8, vs_portrait) {
    gaddr o = ARG(0);
    if (*B(o + 5) == 0) {
        *B(o + 5) = 1;
        *W(o + 148) = 0;
        *H(o + 86) = 8;
        ARG(0) = o; ARG(1) = 0; f_0889CFE8(c);
        ARG(0) = *W(o + 92); f_088988FC(c);
        uint32_t side = c->r[2];
        *H(o + 18) = side != 0 ? 0x108 : 0x78;
        ARG(0) = o; ARG(1) = 0x14; f_0889CF90(c);
        ARG(0) = o; ARG(1) = side & 0xFFFF; ARG(2) = *H(BATTLE); f_0889FBF8(c);
    } else if (S8(BATTLE + 81) != 0) { ARG(0) = o; f_0889EAE0(c); }
    else if (((uint32_t)(int32_t)S16(GAME + 20) & 0xFF00) == 0x200) {
        *B(o + 5) = 0;
        *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    }
}

/* ---- the VS portrait's other half ---- */

#define VS_HALF_STEPS  0x08A2B158u   /* by +10 */

void f_0889CEE4(Cpu *c);   /* (object, motion) */
void f_0889EF00(Cpu *c);   /* (object): at once */

/* (object): the VS portrait's other half: its first frame sets it up (its motion 0x15 + display side;
   side 1's second half starts off the right edge at 0x1F0, 0x80 sliding in) and runs its step by +10;
   then it moves on at once when the labels show at once, or with the screen's step 2. */
SFA_FUNC(0889EC8C, vs_portrait_2) {
    gaddr o = ARG(0);
    if (*B(o + 5) == 0) {
        *B(o + 5) = 1;
        *W(o + 148) = 0;
        *H(o + 86) = 8;
        ARG(0) = o; ARG(1) = 0; f_0889CFE8(c);
        ARG(0) = *W(o + 92); f_088988FC(c);
        uint32_t side = c->r[2] & 0xFF;
        ARG(0) = o; ARG(1) = (side + 0x15) & 0xFFFF; f_0889CEE4(c);
        uint8_t k = *B(o + 10);
        if (side != 0 && k == 1) {
            *H(o + 112) = 0x1F0; *H(o + 18) = 0x1F0;
            *H(o + 114) = 0x80;
            *W(o + 96) = 0xFFD4B500u;
            *W(o + 104) = 0x2B400u;
        }
        gaddr step = *W(VS_HALF_STEPS + (uint32_t)k * 4);
        uint32_t back = c->r[31], s16 = c->r[16];
        c->r[29] -= 0x20;
        c->r[16] = o;   /* the steps read the object from s0 */
        ARG(0) = o; ARG(1) = step;
        rt_call_indirect(c, step);
        c->r[29] += 0x20;
        c->r[16] = s16; c->r[31] = back;
    } else if (S8(BATTLE + 81) != 0) { ARG(0) = o; f_0889EF00(c); }
    else if (((uint32_t)(int32_t)S16(GAME + 20) & 0xFF00) == 0x200) {
        *B(o + 5) = 0;
        *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    }
}

/* ---- the VS portrait kept to its fighter ---- */

#define PORTRAIT_STAND_IN 0x08A2AA2Cu   /* u8 by character: the other side's stand-in */
#define PORTRAIT_ANIMS    0x08A27A50u   /* by choice: 8 bytes by character */

void f_0889697C(Cpu *c);   /* (character, 0, colour, slot): its palette */

/* (portrait, fighter): the VS portrait kept to its fighter: +73 / +81 / +117 follow +78 / +80 / +116; the
   character the fighter's, or with +10 bit 7 the other side's stand-in (0x24 while GAME +191). When the
   character or colour changed: kept, the palette (0x25 as 0x15) and the animation by choice and
   character; then drawn. */
SFA_FUNC(0889B3B4, vs_portrait_follow) {
    gaddr o = ARG(0), f = ARG(1);
    uint32_t was = (uint32_t)(int32_t)S8(o + 78);
    uint32_t choice_was = (uint32_t)(int32_t)S8(o + 80) & 0xFFFF;
    uint32_t v116 = *B(o + 116);
    if (was != (uint32_t)(int32_t)S8(o + 73) || choice_was != (uint32_t)(int32_t)S8(o + 81) || v116 != *B(o + 117)) {
        *B(o + 73) = (uint8_t)was; *B(o + 81) = (uint8_t)choice_was; *B(o + 117) = (uint8_t)v116;
    }
    uint32_t ch = (uint32_t)(int32_t)S8(f + 338) & 0xFFFF;
    uint32_t choice = (uint32_t)(int32_t)S8(f + 386);
    uint32_t colour = (uint32_t)(int32_t)S8(f + 376) & 0xFFFF;
    if (*B(o + 10) & 0x80) {
        gaddr other = fighter_at(S8(f + 337) != 0 ? 0 : 1);
        ch = S8(GAME + 191) != 0 ? 0x24 : *B(PORTRAIT_STAND_IN + (uint32_t)(int32_t)S8(other + 338));
    }
    if (was != ch || *B(o + 117) != colour) {
        *B(o + 78) = (uint8_t)ch;
        *B(o + 80) = (uint8_t)choice;
        *B(o + 116) = (uint8_t)colour;
        if (ch == 0x25) ch = 0x15;
        ARG(0) = ch; ARG(1) = 0; ARG(2) = colour; ARG(3) = *B(o + 13); f_0889697C(c);
        ARG(0) = o; ARG(1) = *W(PORTRAIT_ANIMS + (choice << 2)) + (ch << 3); f_0882196C(c);
    }
    ARG(0) = o; f_088215C4(c);
}

/* ---- the VS screen's fighter banner ---- */

#define BANNER_SCRIPT  0x08A46154u
#define BANNER_ROWS    0x08A4604Cu
#define BANNER_352     0x08A45F50u
#define BANNER_356     0x08A45FD0u
#define BANNER_Y       0x08A4941Au   /* s16 by kind */
#define BANNER_X       0x08A49410u   /* s16 by kind */
#define BANNER_SPEED_X 0x08A49424u   /* by side */
#define BANNER_SPEED_Y 0x08A49460u   /* by side */

void f_08876998(Cpu *c);   /* (object): five copied on from +128 */
void f_088FC444(Cpu *c);   /* (object) */
void f_0887684C(Cpu *c);   /* (object, n): its frame */
void f_088FBFD4(Cpu *c);   /* (object): flip_349_then_step */

/* (banner): the VS screen's fighter banner, from its parent: on, its look and layers the parent's, its
   tables set, its place and speeds by kind and side (turned when not facing right), its frame by side;
   kind 1 under a parent with +78 -1 a step faster; then its step. */
SFA_FUNC(088FBE4C, vs_banner_setup) {
    gaddr o = ARG(0), p = *W(o + 88);
    *B(o + 4) = 1;
    *B(o + 9) = 0;
    *B(o + 13) = *B(p + 13);
    *B(o + 350) = *B(o + 13);
    *W(o + 128) = BANNER_SCRIPT;
    *W(o + 200) = BANNER_ROWS;
    ARG(0) = o; f_08876998(c);
    *H(o + 24) = *H(p + 24);
    *H(o + 86) = *H(p + 86);
    *W(o + 164) = *W(p + 164);
    if (*B(o + 3) != 0) { ARG(0) = o; f_088FC444(c); }
    uint32_t k2 = 2u * *B(o + 3);
    *H(o + 22) = (uint16_t)(S16(o + 22) + S16(BANNER_Y + k2));
    int32_t side = S8(o + 346);
    int32_t dx = S16(BANNER_X + k2);
    uint32_t k4 = (uint32_t)side << 2;
    *W(o + 100) = *W(BANNER_SPEED_Y + k4);
    uint32_t sx = *W(BANNER_SPEED_X + k4);
    if (*B(o + 11) == 0) { dx = (int16_t)-dx; sx = 0u - sx; }
    *W(o + 96) = sx;
    *H(o + 18) = (uint16_t)(S16(o + 18) + dx);
    *W(o + 352) = BANNER_352;
    *W(o + 356) = BANNER_356;
    ARG(0) = o; ARG(1) = (uint32_t)side & 0xFFFF; f_0887684C(c);
    if (*B(o + 3) == 1 && S8(p + 78) == -1) *W(o + 96) += *B(o + 11) != 0 ? 0xFFFF0000u : 0x10000u;
    ARG(0) = o; f_088FBFD4(c);
}

/* ---- the VS screen's start ---- */

#define VS_READY       (0x092E5100u + 15)   /* u8: bit 7 once the fight's set */
#define LOADER_DONE    (0x08E76068u + 4)    /* u8 */
#define VS_COLOURS_LIST 15                  /* the VS palettes' kept list */
#define SELECT_FREED_VS 0x08E75C50u         /* u16 */
#define STAGE_LOADED   0x092E89F8u          /* u16 */

void f_088D7C1C(Cpu *c);   /* (): a network battle's pause */
void f_08819144(Cpu *c);   /* (): the VS backdrop drawn */
void f_08821F9C(Cpu *c);   /* (n) */
void f_088158A4(Cpu *c);   /* (characters): the fighters matched to their heaps */
void f_0881304C(Cpu *c);   /* (a, b, partner): the fighters' colours */
void f_0880AEA8(Cpu *c);   /* (set, colours, 0, slot, count) */

/* (screen, match): the VS screen's start, once the fight is set and loaded (and not held in a network
   battle with +145): the next step, +8 / +10 / +128 cleared, the slots' characters live, the fighters
   matched to their heaps, their colours by the line-up, the VS palettes into slot 0x38, the stage kept,
   y 0x3C and +157 -1. Otherwise the VS backdrop drawn (it waits, so the frame and the caller's return
   address stay). */
SFA_FUNC(088965E4, vs_start) {
    static const uint8_t SIDES[4][3] = { { 0, 1, 9 }, { 0, 2, 3 }, { 1, 2, 3 }, { 0, 1, 2 } };
    gaddr o = ARG(0), m = ARG(1);
    uint32_t back = c->r[31];
    c->r[29] -= 0x30;
    if (!(*B(VS_READY) & 0x80) || *B(LOADER_DONE) == 0) { f_08819144(c); goto done; }
    f_088D7C1C(c);
    if (c->r[2] != 0 && S8(o + 145) != 0) { f_08819144(c); goto done; }
    *H(o + 10) = 0;
    uint32_t step = *H(o + 6) + 1u;
    *H(o + 6) = (uint16_t)step;
    *H(o + 8) = 0;
    *B(o + 128) = 0;
    ARG(0) = step; f_08821F9C(c);
    for (uint32_t slot = 0; slot < 3; slot++) *H(slot_character_live_at(slot)) = *H(slot_character_at(slot));
    ARG(0) = slot_character_live_at(0); f_088158A4(c);
    int32_t lineup = S16(m + 56);
    if (lineup >= 0 && lineup <= 3) {
        ARG(0) = fighter_at(SIDES[lineup][0]); ARG(1) = fighter_at(SIDES[lineup][1]);
        ARG(2) = SIDES[lineup][2] == 9 ? 0 : fighter_at(SIDES[lineup][2]);
        f_0881304C(c);
    }
    ARG(0) = 1; ARG(1) = *W(list_palettes_kept_at(VS_COLOURS_LIST)); ARG(2) = 0; ARG(3) = 0x38; c->r[8] = 6; f_0880AEA8(c);
    *H(SELECT_FREED_VS) = *H(STAGE_LOADED);
    *H(o + 18) = 0x3C;
    *B(o + 157) = 0xFF;
done:
    c->r[29] += 0x30;
    c->r[31] = back;
}

/* ---- the VS screen's name plate ---- */

#define PLATE_PICKS    0x08A2A0ECu  /* s8 by character: the one picked */

void f_088D5E44(Cpu *c);   /* (n): 1 in a network battle */
void f_088983D0(Cpu *c);   /* (fighter, colour): the CPU's special opponent's colour */
void f_0889844C(Cpu *c);   /* (fighter, character): the character it fights as */
void f_0889693C(Cpu *c);   /* (pictures, choice, colour, slot) */
void f_0889858C(Cpu *c);   /* (object, n): +84 from its table */

/* (plate): the VS screen's name plate by its step: 0 slides in for +82 frames, then rests at +112
   keeping the selection; 1 follows the selection: 0 slides it out (+82 = 0xB); a change for this
   plate's side sets its character and pictures again (the fighter's, the one picked with bit 14 or in
   a network battle with GAME +146, or the fourth fighter's with bit 14 in a network battle); 2 slides
   out for +82 frames and ends. Drawn. */
SFA_FUNC(088986F4, vs_name_plate_step) {
    gaddr o = ARG(0), f = *W(o + 92);
    uint32_t step = *B(o + 5);
    if (step == 0) {
        *H(o + 18) = (uint16_t)(S16(o + 18) + *W(o + 96));
        int16_t t = (int16_t)(S16(o + 82) - 1);
        *H(o + 82) = (uint16_t)t;
        if (t < 0) {
            *B(o + 5) = 1;
            *H(o + 18) = *H(o + 112);
            *W(o + 104) = (uint32_t)(int32_t)S16(BATTLE + 18);
        }
    } else if (step == 1) {
        uint32_t v = (uint32_t)(int32_t)S16(BATTLE + 18);
        if (v == 0) { *B(o + 5) = 2; *H(o + 82) = 0xB; }
        else if (v != *W(o + 104) && (int32_t)((v & 0x8000) >> 15) == S8(f + 373)) {
            ARG(0) = v; f_088D5E44(c);
            int network = c->r[2] != 0, bit14 = (S16(BATTLE + 18) & 0x4000) != 0;
            uint32_t ch = (uint32_t)(int32_t)S8(f + 338), colour;
            if (network ? S8(GAME + 146) != 0 : bit14) { ch = (uint32_t)(int32_t)S8(PLATE_PICKS + ch); colour = 2; }
            else if (network && bit14) { ch = (uint32_t)(int32_t)S8(fighter_at(3) + 338); colour = (uint32_t)(int32_t)S8(fighter_at(3) + 376); }
            else colour = (uint32_t)(int32_t)S8(f + 376);
            *B(o + 78) = (uint8_t)ch;
            ARG(0) = f; ARG(1) = colour; f_088983D0(c);
            uint32_t special = c->r[2];
            ARG(0) = f; ARG(1) = ch; f_0889844C(c);
            uint32_t pics = c->r[2];
            ARG(0) = pics; ARG(1) = (uint32_t)(int32_t)S8(f + 386); ARG(2) = special; ARG(3) = *B(o + 13); f_0889693C(c);
            ARG(0) = o; ARG(1) = (uint32_t)(int32_t)(int16_t)pics; f_0889858C(c);
            *W(o + 104) = (uint32_t)(int32_t)S16(BATTLE + 18);
        } else *W(o + 104) = v;
    } else if (step == 2) {
        *H(o + 22) = (uint16_t)(S16(o + 22) + *W(o + 100));
        int16_t t = (int16_t)(S16(o + 82) - 1);
        *H(o + 82) = (uint16_t)t;
        if (t < 0) *B(o + 4) = 2;
    }
    ARG(0) = o; f_088215C4(c);
}

/* ---- the VS screen's stage name ---- */

#define STAGE_NAME_ROWS 0x08A2B120u   /* 6 bytes by +10: layer, depth, y */

void f_0889FC34(Cpu *c);   /* (object, n, list): a palette list */

/* (name): the VS screen's stage name: its first frame sets it up (x 0x100, its layer, depth and y by
   +10), its pictures by the stage and its two palette lists; then it moves on at once when the labels
   show at once, or with the screen's step 1 (+82 = 0x10). */
SFA_FUNC(0889E7B0, vs_stage_name) {
    gaddr o = ARG(0);
    if (*B(o + 5) == 0) {
        *B(o + 5) = 1;
        *W(o + 148) = 0;
        *H(o + 86) = 8;
        ARG(0) = o; ARG(1) = 0; f_0889CFE8(c);
        uint32_t k = *B(o + 10);
        *H(o + 18) = 0x100;
        gaddr e = STAGE_NAME_ROWS + k * 6;
        *B(o + 14) = (uint8_t)S16(e);
        *H(o + 24) = *H(e + 2);
        *H(o + 22) = *H(e + 4);
        ARG(0) = o; ARG(1) = (k + 4) & 0xFFFF; ARG(2) = *H(BATTLE); f_0889FBF8(c);
        ARG(0) = o; ARG(1) = (uint32_t)*B(o + 10) & 0xFFFF; ARG(2) = o + 0x60; f_0889FC34(c);
        ARG(0) = o; ARG(1) = ((uint32_t)*B(o + 10) + 2) & 0xFFFF; ARG(2) = o + 0x68; f_0889FC34(c);
    } else if (S8(BATTLE + 81) != 0) { *B(o + 5) = 1; *B(o + 4) = 1; }
    else if (((uint32_t)(int32_t)S16(GAME + 20) & 0xFF00) == 0x100) {
        *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
        *B(o + 5) = 0;
        *H(o + 82) = 0x10;
    }
}

/* ---- a VS portrait's set-up ---- */

void f_0889CD8C(Cpu *c);   /* (object, n): its picture */
void f_0889CDC8(Cpu *c);   /* (object, n): a part */

/* (portrait, fighter): with the fighter's +424 bit 3 it moves on; otherwise set up (0x600 frames),
   facing the fighter's side, its picture by the screen's step and its two parts by side. */
SFA_FUNC(0889CAF8, vs_portrait_setup) {
    gaddr o = ARG(0), f = ARG(1);
    if ((uint32_t)(int32_t)S16(f + 424) & 8) { *B(o + 4) = (uint8_t)(*B(o + 4) + 1); *B(o + 5) = 0; return; }
    *B(o + 6) = (uint8_t)(*B(o + 6) + 1);
    *H(o + 82) = 0x600;
    *W(o + 148) = 0;
    ARG(0) = o; ARG(1) = 1; f_0889CFE8(c);
    int8_t side = S8(f + 337);
    *B(o + 13) = (uint8_t)side;
    if ((uint8_t)side != 0) *B(o + 12) = 0xFF;
    ARG(0) = o; ARG(1) = (uint32_t)(int32_t)S16(GAME + 20) & 0xFF; f_0889CD8C(c);
    uint32_t s = (uint32_t)(int32_t)S8(f + 337);
    ARG(0) = o; ARG(1) = (s + 0xC) & 0xFFFF; f_0889CEE4(c);
    ARG(0) = o; ARG(1) = (s + 0x18) & 0xFFFF; f_0889CDC8(c);
}

/* ---- the VS screen's start sparkle ---- */

#define SPARKLE_PICTURES (0x08A05834u + 8)   /* u32: eight 128-byte pictures */

void f_0889DBE4(Cpu *c);   /* (battle object): its objects */
void f_08822F8C(Cpu *c);   /* (kind, type): a list-1 object */
void f_08821368(Cpu *c);   /* (): a random number */

/* (screen, battle object): the VS screen's next step: the battle object's objects, its +82 cleared,
   and a sparkle with one of eight pictures at random. */
SFA_FUNC(08827E38, vs_start_sparkle) {
    gaddr o = ARG(0), b = ARG(1);
    *H(o + 6) = (uint16_t)(*H(o + 6) + 1);
    ARG(0) = b; f_0889DBE4(c);
    *B(b + 82) = 0;
    ARG(0) = 1; ARG(1) = 0; f_08822F8C(c);
    gaddr n = c->r[2];
    if (n == 0) return;
    *B(n) = 1; *B(n + 3) = 1; *B(n + 14) = 0; *B(n + 42) = 0xC;
    *H(n + 26) = 0x39; *H(n + 30) = 0xB8; *H(n + 32) = 0x1001;
    f_08821368(c);
    *W(n + 44) = *W(SPARKLE_PICTURES) + ((c->r[2] & 7) << 7);
}

/* ---- the VS screen's fighter name plate ---- */

/* (plate): the VS screen's fighter name plate: running, set up (15 frames); by its fighter's display
   side its look, facing, start off screen, step and rest (0x40 or 0x140); its height and step by
   whether the fighter is the CPU; then its pictures: the character it fights as, the special
   opponent's colour, the picture set and its table. */
SFA_FUNC(088985B0, vs_name_plate) {
    gaddr o = ARG(0), f = *W(o + 92);
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    ARG(0) = o; ARG(1) = 0; f_0889CFE8(c);
    *W(o + 148) = 3;
    *H(o + 86) = 8;
    *H(o + 82) = 0xF;
    *B(o + 12) = 0xFF;
    ARG(0) = f; ARG(1) = 0xFFFFFFFFu; f_088988FC(c);
    if (c->r[2] == 0) { *B(o + 13) = 0x15; *B(o + 11) = 1; *H(o + 18) = 0xFEC0; *W(o + 96) = 0x18; *H(o + 112) = 0x40; }
    else { *B(o + 13) = 0x19; *B(o + 11) = 0; *H(o + 18) = 0x2C0; *W(o + 96) = 0xFFFFFFE8u; *H(o + 112) = 0x140; }
    if (S8(f + 373) == 0) { *H(o + 22) = 0xC8; *W(o + 100) = 8; }
    else { *H(o + 22) = 0x48; *W(o + 100) = 0xFFFFFFF8u; }
    int32_t ch = S8(f + 338);
    *B(o + 78) = (uint8_t)ch;
    ARG(0) = f; ARG(1) = (uint32_t)ch; f_0889844C(c);
    uint32_t pics = c->r[2];
    ARG(0) = f; ARG(1) = (uint32_t)(int32_t)S8(f + 376); f_088983D0(c);
    ARG(0) = pics; ARG(1) = (uint32_t)(int32_t)S8(f + 386); ARG(2) = c->r[2]; ARG(3) = *B(o + 13); f_0889693C(c);
    ARG(0) = o; ARG(1) = (uint32_t)(int32_t)(int16_t)pics; f_0889858C(c);
}

/* ---- palettes from the stage's frame lists ---- */

#define STAGE_COLOUR_LISTS 0x08A2AF04u   /* by BATTLE +102 x 4 + k */

void f_0889FCCC(Cpu *c);   /* (x, reader): the list's next palette */

/* (x, reader): the reader's count down; at 0 the list's next palette. */
SFA_FUNC(0889FC84, palette_list_count) {
    uint32_t x = ARG(0); gaddr r = ARG(1);
    int16_t n = (int16_t)(S16(r + 4) - 1);
    *H(r + 4) = (uint16_t)n;
    if (n != 0) return;
    ARG(0) = x; ARG(1) = r; ARG(2) = r; f_0889FCCC(c);
}

/* (x, k, reader): the reader started on list k of the stage's colour set, then its first palette. */
SFA_FUNC(0889FC34, palette_list_start) {
    gaddr r = ARG(2);
    uint32_t i = ((uint32_t)(int32_t)S16(BATTLE + 102) << 2) + (ARG(1) & 0xFFFF);
    *H(r + 6) = 0;
    *W(r) = *W(STAGE_COLOUR_LISTS + i * 4);
    ARG(1) = r;
    f_0889FCCC(c);
}

/* ---- the VS screen's mode banner ---- */

#define MODE_BANNER_ANIMS 0x08A283ECu   /* by 7 + display side */

void f_0889FB94(Cpu *c);   /* (object): its base height */
void f_0889F5F8(Cpu *c);   /* (object, side): its pictures */
void f_0889F7F4(Cpu *c);   /* (object): at once */

/* (banner): the VS screen's mode banner: its first frame sets it up (its height from its base and the
   fight's number, its pictures and motion by its fighter's display side, its animation); then it moves
   on at once when the labels show at once, or with the screen's step 4. */
SFA_FUNC(0889F4C8, vs_mode_banner) {
    gaddr o = ARG(0);
    if (*B(o + 5) == 0) {
        *B(o + 5) = 1;
        *B(o + 12) = 0xFF; *B(o + 13) = 0xB;
        *W(o + 148) = 2;
        *H(o + 86) = 8;
        ARG(0) = o; ARG(1) = 0; f_0889CFE8(c);
        ARG(0) = o; f_0889FB94(c);
        *H(o + 22) = (uint16_t)(c->r[2] + ((uint32_t)(int32_t)S16(BATTLE + 20) << 4));
        ARG(0) = *W(o + 92); f_088988FC(c);
        uint32_t side = (uint32_t)(int32_t)(int16_t)c->r[2];
        ARG(0) = o; ARG(1) = side & 0xFFFF; f_0889F5F8(c);
        ARG(0) = o; ARG(1) = (side + 0x12) & 0xFFFF; f_0889CEE4(c);
        ARG(0) = o; ARG(1) = *W(MODE_BANNER_ANIMS + ((side != 0 ? 8u : 7u) << 2)); f_0882196C(c);
    } else if (S8(BATTLE + 81) != 0) { ARG(0) = o; f_0889F7F4(c); }
    else if (((uint32_t)(int32_t)S16(GAME + 20) & 0xFF00) == 0x400) {
        *B(o + 5) = 0;
        *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    }
}

/* ---- the select screen's big portrait, and the VS screen's fighter picture ---- */

#define BIG_PORTRAIT_ANIMS 0x08A296C0u   /* by character */
#define FIGHTER_PIC_ROWS   0x08A2B2C8u   /* 4 bytes by side: facing, x */
#define FIGHTER_PIC_ANIMS  (0x08A27A4Cu + 32)   /* u32: 8 bytes by character */

void f_088219B0(Cpu *c);   /* (object): animated */
void f_088969BC(Cpu *c);   /* (palette, slot, count) */

/* (portrait, fighter): the select screen's big portrait kept to its fighter: +73 / +81 / +117 follow
   +78 / +80 / +116, +171 set for characters 0x26 - 0x29; when the character or colour changed: kept,
   its animation (0x25 as 0x15) and palettes (0x538 + 6 x character + colour into slot 0x20 + 2 x side;
   two for character 0x29; characters 20 and 0x1C one more into the next slot); else animated. Drawn. */
SFA_FUNC(0889D074, select_portrait_follow) {
    gaddr o = ARG(0), f = ARG(1);
    uint32_t was = (uint32_t)(int32_t)S8(o + 78), choice_was = (uint32_t)(int32_t)S8(o + 80), v116 = *B(o + 116);
    if (was != (uint32_t)(int32_t)S8(o + 73) || choice_was != (uint32_t)(int32_t)S8(o + 81) || v116 != *B(o + 117)) {
        *B(o + 73) = (uint8_t)was; *B(o + 81) = (uint8_t)choice_was; *B(o + 117) = (uint8_t)v116;
    }
    uint32_t ch = (uint32_t)(int32_t)S8(f + 338), choice = (uint32_t)(int32_t)S8(f + 386);
    uint32_t colour = (uint32_t)(int32_t)S8(f + 376);
    *B(o + 171) = (ch >= 0x26 && ch <= 0x29) ? 1 : 0;
    if (was == ch && v116 == colour) { ARG(0) = o; f_088219B0(c); }
    else {
        *B(o + 78) = (uint8_t)ch;
        *B(o + 80) = (uint8_t)choice;
        *B(o + 116) = (uint8_t)colour;
        if (ch == 0x25) ch = 0x15;
        ARG(0) = o; ARG(1) = *W(BIG_PORTRAIT_ANIMS + (ch << 2)); f_0882196C(c);
        uint32_t base = 6u * ch + 0x538;
        uint32_t slot = ((uint32_t)(int32_t)S8(f + 337) << 1) + 0x20;
        if (S8(f + 338) == 0x29) { ARG(0) = base + 2u * colour; ARG(1) = slot; ARG(2) = 2; }
        else { ARG(0) = base + colour; ARG(1) = slot; ARG(2) = 1; }
        f_088969BC(c);
        int32_t now = S8(f + 338);
        uint32_t next = ((uint32_t)(int32_t)S8(f + 337) << 1) + 0x21;
        if (now == 20) { ARG(0) = 0x63A; ARG(1) = next; ARG(2) = 1; f_088969BC(c); }
        else if (now == 0x1C) { ARG(0) = 0x63B; ARG(1) = next; ARG(2) = 1; f_088969BC(c); }
    }
    ARG(0) = o; f_088215C4(c);
}

/* (picture): the VS screen's fighter picture. Its first frame sets it up (y 0xD0): with +10 a banner
   sliding left (its animation by the frame's bit 0); else by the fighter's display side (in line-up 3
   the partner side as side + 2, flipped) its facing and x, its animation by character (0x25 as 0x15)
   and palette. Later it moves on at once when the labels show at once, or with the screen's step 5. */
SFA_FUNC(0889F924, vs_fighter_picture) {
    gaddr o = ARG(0), f = *W(o + 92);
    if (*B(o + 5) != 0) {
        if (S8(BATTLE + 81) != 0 || ((uint32_t)(int32_t)S16(GAME + 20) & 0xFF00) == 0x500) {
            *B(o + 5) = 0;
            *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
        }
        return;
    }
    ARG(0) = o; ARG(1) = 0; f_0889CFE8(c);
    *B(o + 5) = (uint8_t)(*B(o + 5) + 1);
    *B(o + 14) = 1;
    if (*B(o + 10) != 0) {
        *W(o + 148) = 1;
        *H(o + 86) = 8;
        *W(o + 16) = 0;
        *B(o + 11) = 0;
        *H(o + 22) = 0xD0;
        *W(o + 96) = 0xFFFF0000u;
        *B(o + 76) = 0; *B(o + 77) = 0x10;
        ARG(0) = o; ARG(1) = *W(MODE_BANNER_ANIMS + ((uint32_t)(*B(GAME + 32) & 1) << 2)); f_0882196C(c);
        return;
    }
    *H(o + 86) = 8;
    *W(o + 148) = 0;
    ARG(0) = f; f_088988FC(c);
    uint32_t side = c->r[2];
    if (S16(BATTLE + 56) == 3 && ((S8(GAME + 57) + S8(f + 337)) & 1) == 0) { *B(o + 12) = 0xFF; *B(o + 13) = 4; side += 2; }
    gaddr row = FIGHTER_PIC_ROWS + (side << 2);
    *B(o + 11) = (uint8_t)S16(row);
    *H(o + 22) = 0xD0;
    *H(o + 18) = *H(row + 2);
    uint32_t ch = (uint32_t)(int32_t)S8(f + 338);
    if (ch == 0x25) ch = 0x15;
    ARG(0) = o; ARG(1) = *W(FIGHTER_PIC_ANIMS) + (ch << 3); f_0882196C(c);
    ARG(0) = ch; ARG(1) = 0; ARG(2) = (uint32_t)(int32_t)S8(f + 376); ARG(3) = *B(o + 13); f_0889693C(c);
}

/* ---- the VS screen's objects, and the two fighters' select slots ---- */

#define VS_PIECES      0x092E3E98u   /* u32 */
#define VS_PIECES_SET  0x08A29768u
#define VS_TYPES       0x08A2AD10u   /* three bytes */
#define SLOTS_USED     (0x09358410u + 1984)   /* u32 by side: the slot its pictures are in */

void f_0889DB48(Cpu *c);   /* (character, colour) */
void f_08812FD4(Cpu *c);   /* (fighter): the character it shows */
void f_08813538(Cpu *c);   /* (row, character, slot): a slot loaded */
void f_088158A4(Cpu *c);   /* (characters): the fighters matched to their heaps */
void f_08812FCC(Cpu *c);   /* (fighter) */
void f_08822EAC(Cpu *c);   /* (kind, type): an object from the pool of 32 */
void f_08823338(Cpu *c);   /* (kind, type): a list-3 object */

/* (): the VS screen's objects: its pieces, the fighter whose turn it is (as for the portrait); from 7
   free three objects of kind 0x12 pointing at it; three list-1 pieces (one at x 0x20, two sliding in
   from either side); the kind-0x12 types 3 and, with BATTLE +61, 2 pointing at the fighter (else type
   6); then 0x0889DB48 for its character and colour and the stage's palettes into slot 0x1B. */
SFA_FUNC(0889DBE4, vs_objects_make) {
    *W(VS_PIECES) = VS_PIECES_SET;
    int32_t k = S8(BATTLE + 64);
    gaddr f;
    if (k >= 1 && k <= 3) f = fighter_at((uint32_t)k);
    else { f = *W(BATTLE + 112); if (f == 0) f = fighter_at((S8(GAME + 53) & 1) ? 0 : 1); }
    if (S8(0x095176F3u) >= 7)
        for (uint32_t i = 0; i < 3; i++) {
            ARG(0) = 0x12; ARG(1) = *B(VS_TYPES + i); f_08822EAC(c);
            *B(c->r[2]) = 1;
            *W(c->r[2] + 88) = f;
        }
    ARG(0) = 1; ARG(1) = 1; f_08823338(c);
    if (c->r[2] != 0) { gaddr n = c->r[2]; *W(n + 8) = 0x200000; *W(n + 108) = 0; *H(n + 26) = 0x20; }
    int made = 0;
    if (S8(GAME + 69) == 0) {
        ARG(0) = 0x12; ARG(1) = 3; f_08822EAC(c);
        *B(c->r[2]) = 1;
        if (S8(BATTLE + 61) != 0) {
            ARG(0) = 0x12; ARG(1) = 2; f_08822EAC(c);
            *B(c->r[2]) = 1;
            *W(c->r[2] + 88) = f;
            made = 1;
        }
    }
    if (!made) { ARG(0) = 0x12; ARG(1) = 6; f_08822EAC(c); *B(c->r[2]) = 1; }
    ARG(0) = 1; ARG(1) = 0; f_08823338(c);
    if (c->r[2] != 0) { gaddr n = c->r[2]; *W(n + 8) = 0x1100000; *W(n + 108) = 0xFFFD0000u; *W(n + 116) = 0xF00000; *H(n + 26) = 0x38; }
    ARG(0) = 1; ARG(1) = 0; f_08823338(c);
    if (c->r[2] != 0) { gaddr n = c->r[2]; *W(n + 8) = 0xFFF00000u; *W(n + 108) = 0x30000; *W(n + 116) = 0x180000; *H(n + 26) = 0x30; }
    ARG(0) = (uint32_t)(int32_t)S8(f + 338); ARG(1) = (uint32_t)(int32_t)S8(f + 376); f_0889DB48(c);
    ARG(0) = ((uint32_t)(int32_t)S16(BATTLE + 102) << 2) + 0x68D; ARG(1) = 0x1B; ARG(2) = 4; f_088969BC(c);
}

/* The free select slot by the heap match's bits: 0 with none in 0xF0, 1 with none in 0xF00, 2 with
   none in 0xF000, else `was`. */
static uint32_t free_slot_by(uint32_t bits, uint32_t was) {
    if ((bits & 0xF0) == 0) return 0;
    if ((bits & 0xF00) == 0) return 1;
    if ((bits & 0xF000) == 0) return 2;
    return was;
}

/* A fighter's select pictures from a slot's picture copy (and 0x208 past it). */
static void fighter_select_pictures(gaddr f, uint32_t slot) {
    uint32_t v = *W(slot_picture_note_at(slot));
    *W(*W(f + 416) + 192) = v;
    *W(*W(f + 416) + 196) = v + 0x208;
}

/* (): the two fighters' select-slot pictures: the live characters kept; each fighter (bit 0 / 1 of the
   heap match) takes the slot it already has, or a free one is found and loaded with its character;
   then their lists are their sides and 0x08812FCC runs on both. With no free slot the last one stays
   (at first what the caller leaves in s3, as the PSP code reads it). */
SFA_FUNC(08815D60, fighters_select_slots) {
    uint32_t slot = c->r[19];
    for (uint32_t i = 0; i < 3; i++) *H(slot_character_at(i)) = *H(slot_character_live_at(i));
    for (uint32_t side = 0; side < 2; side++) {
        gaddr f = fighter_at(side);
        ARG(0) = slot_character_at(0); f_088158A4(c);
        uint32_t bits = c->r[2];
        if (bits & (1u << side)) fighter_select_pictures(f, *W(SLOTS_USED + 4 * side));
        else {
            slot = free_slot_by(bits, slot);
            ARG(0) = f; f_08812FD4(c);
            ARG(0) = side; ARG(1) = c->r[2] & 0xFFFF; ARG(2) = slot; f_08813538(c);
            fighter_select_pictures(f, slot);
        }
    }
    *H(fighter_at(0) + 86) = (uint16_t)(int32_t)S8(fighter_at(0) + 337);
    *H(fighter_at(1) + 86) = (uint16_t)(int32_t)S8(fighter_at(1) + 337);
    ARG(0) = fighter_at(0); f_08812FCC(c);
    ARG(0) = fighter_at(1); f_08812FCC(c);
}

/* ---- the VS screen's name plate and the portrait's steps ---- */

#define PLATE_X        0x08A1776Cu   /* s16 by +3 (+0x10 for side 1) */
#define PLATE_PIECES   0x08A17360u

void f_08858B00(Cpu *c);   /* (object, n): its picture */
void f_088589FC(Cpu *c);   /* (object) */
void f_0889CE64(Cpu *c);   /* (): the portraits may move on */

/* (plate): the VS screen's name plate set up: on a step, at (PLATE_X by +3, 0xB6) with its layer and
   look, its picture by +3, its pieces; then 0x088589FC. */
SFA_FUNC(0885893C, vs_name_plate_set) {
    gaddr o = ARG(0);
    *B(o + 11) = 0;
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *B(o + 14) = 0;
    *H(o + 24) = 7;
    *B(o + 12) = 1; *B(o + 13) = 0x17;
    *H(o + 82) = 9;
    uint8_t which = *B(o + 3);
    uint32_t i = S8(o + 78) != 0 ? which + 0x10u : which;
    *H(o + 18) = (uint16_t)S16(PLATE_X + i * 2);
    *H(o + 22) = 0xB6;
    *H(o + 86) = 5;
    *W(o + 148) = 6;
    ARG(0) = o; ARG(1) = (uint32_t)(int32_t)(int16_t)which; ARG(2) = 6; f_08858B00(c);
    *W(o + 156) = PLATE_PIECES;
    ARG(0) = o; f_088589FC(c);
}

/* (portrait, fighter): when the portraits may move on, gone with +10 bit 7, else on a step; then kept
   to its fighter. */
SFA_FUNC(0889B344, vs_portrait_step_end) {
    gaddr o = ARG(0), f = ARG(1);
    f_0889CE64(c);
    if (c->r[2] != 0) {
        if (*B(o + 10) & 0x80) { ARG(0) = o; f_088231C8(c); }
        else *B(o + 6) = (uint8_t)(*B(o + 6) + 1);
    }
    ARG(0) = o; ARG(1) = f; f_0889B3B4(c);
}

/* (portrait, fighter): when the portraits may move on, on a step with x from +114; then kept to its
   fighter. */
SFA_FUNC(0889B254, vs_portrait_step_in) {
    gaddr o = ARG(0), f = ARG(1);
    f_0889CE64(c);
    if (c->r[2] != 0) {
        *B(o + 6) = (uint8_t)(*B(o + 6) + 1);
        *H(o + 18) = (uint16_t)S16(o + 114);
    }
    ARG(0) = o; ARG(1) = f; f_0889B3B4(c);
}

/* (portrait, fighter): on a step (+114 from +112, +96 cleared) once the fighter is ready: with +10 bit 7
   when the other side's fighter's +78 low nibble is 0xF, else when this one's +78 bit 0 is set; then
   kept to its fighter. */
SFA_FUNC(0889B2AC, vs_portrait_wait) {
    gaddr o = ARG(0), f = ARG(1);
    int go;
    if (*B(o + 10) & 0x80) go = (S8(fighter_at(S8(f + 337) != 0 ? 0 : 1) + 78) & 0xF) == 0xF;
    else go = (S8(f + 78) & 1) != 0;
    if (go) {
        *B(o + 6) = (uint8_t)(*B(o + 6) + 1);
        *H(o + 114) = (uint16_t)S16(o + 112);
        *W(o + 96) = 0;
    }
    ARG(0) = o; ARG(1) = f; f_0889B3B4(c);
}

/* ---- three fighters' select slots shown ---- */

void f_08815F9C(Cpu *c);   /* (a, b, c): three fighters' select slots */

/* (a, b, c): the slots' live characters kept, the three fighters' select slots set and each one's
   pictures put up. */
SFA_FUNC(088131E0, fighters_select_slots_3_show) {
    gaddr fa = ARG(0), fb = ARG(1), fc = ARG(2);
    for (uint32_t slot = 0; slot < 3; slot++) *H(slot_character_at(slot)) = (uint16_t)S16(slot_character_live_at(slot));
    ARG(0) = fa; ARG(1) = fb; ARG(2) = fc; f_08815F9C(c);
    ARG(0) = fa; f_08812FCC(c);
    ARG(0) = fb; f_08812FCC(c);
    ARG(0) = fc; f_08812FCC(c);
}

/* ---- three fighters' select-slot pictures ---- */

#define LINEUP_SLOT_ROWS 0x08A05874u   /* s8 by 4 x line-up + side: the row of SLOTS_USED */

void f_08813538(Cpu *c);   /* (side, character, slot): a slot loaded */

/* (a, b, c): three fighters' select-slot pictures: each one (its bit of the heap match) takes the slot
   its line-up row already has, or a free one is found and loaded with its character; then +86 = each
   one's side. With no free slot the last one stays (at first what the caller leaves in s4, as the PSP
   code reads it). */
SFA_FUNC(08815F9C, fighters_select_slots_3) {
    const gaddr fs[3] = { ARG(0), ARG(1), ARG(2) };
    uint32_t slot = c->r[20];
    for (uint32_t n = 0; n < 3; n++) {
        gaddr f = fs[n];
        ARG(0) = slot_character_at(0); f_088158A4(c);
        uint32_t bits = c->r[2];
        if (bits & (1u << n)) {
            uint32_t row = (uint32_t)(int32_t)S8(LINEUP_SLOT_ROWS + ((uint32_t)(int32_t)S16(BATTLE + 56) << 2) + (uint32_t)(int32_t)S8(f + 337));
            fighter_select_pictures(f, *W(SLOTS_USED + 4 * row));
        } else {
            slot = free_slot_by(bits, slot);
            ARG(0) = f; f_08812FD4(c);
            ARG(0) = (uint32_t)(int32_t)S8(f + 337); ARG(1) = c->r[2] & 0xFFFF; ARG(2) = slot; f_08813538(c);
            fighter_select_pictures(f, slot);
        }
    }
    for (uint32_t n = 0; n < 3; n++) *H(fs[n] + 86) = (uint16_t)(int32_t)S8(fs[n] + 337);
}

/* ---- the VS screen's name banner, and a select-screen fighter picture ---- */

#define BOSS_FLAGS     (0x09358410u + 280)   /* s8, 0x354 bytes by side */
#define NAME_ANIMS     0x08A27730u   /* u32: 8 bytes by choice from +8; +16 the boss's */
#define PICTURE_ANIMS  0x08A27A4Cu   /* u32 by choice, from +4: 8 bytes by character */
#define SHOW_ROWS      0x08A2A126u   /* u8 by 4 x line-up + side */

void f_08898308(Cpu *c);   /* (banner): at once */
void f_08898954(Cpu *c);   /* (picture) */
void f_0889697C(Cpu *c);   /* (character, choice, shade, slot): its palette */

/* Whether this match shows the special rows: modes 0x13, 0xD and 0x11; or, with a fight state (BATTLE
   +79), GAME +137 or BATTLE +159 set, the object's +127 at 4. */
static int banner_special_rows(gaddr o) {
    int32_t m = S8(GAME + 114);
    if (m == 0x13 || m == 0xD || m == 0x11) return 1;
    if (S8(BATTLE + 79) != 0 || S8(GAME + 137) != 0 || S8(BATTLE + 159) != 0) return S8(o + 127) == 4;
    return 0;
}

/* (banner): the VS screen's fighter name banner (its fighter at +92). Its first frame sets it up (drawn
   as a plain piece unless 0x088D5E44 says so without GAME +146), y 0x35 (0x3D for line-up 3 or the
   special rows), its slot 0xC + display side, its picture 0x3D + side, its palette (the choice's, or
   the boss's), +4 = 2 when the fighter is out (+431 for a person, or +371 = 2), and its name
   animation as for the drawing. Later it moves on at once with the labels showing at once, or at GAME
   +20's low byte 0x1F. */
SFA_FUNC_WRAPPED(08898F5C, vs_name_banner, anthology_vs_banner) {
    gaddr o = ARG(0);
    if (*B(o + 5) != 0) {
        if (S8(BATTLE + 81) != 0) {
            *B(o + 5) = 0;
            *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
            ARG(0) = o; f_08898308(c);
        } else if (((uint32_t)(int32_t)S16(GAME + 20) & 0xFF) == 0x1F) {
            *B(o + 5) = 0;
            *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
        }
        return;
    }
    gaddr f = *W(o + 92);
    *B(o + 5) = 1;
    ARG(0) = 1; f_088D5E44(c);
    if (c->r[2] == 0 || S8(GAME + 146) != 0) { *W(o + 148) = 0; *H(o + 86) = 8; }
    ARG(0) = o; ARG(1) = 0; f_0889CFE8(c);
    *H(o + 22) = (S16(BATTLE + 56) == 3 || banner_special_rows(o)) ? 0x3D : 0x35;
    ARG(0) = f; f_088988FC(c);
    int32_t side = (int16_t)(c->r[2] & 0xFF);
    uint32_t slot = (uint32_t)(side + 0xC);
    *B(o + 12) = 1;
    *B(o + 13) = (uint8_t)slot;
    ARG(0) = o; ARG(1) = (uint32_t)(side + 0x3D); f_0889CEE4(c);
    int32_t s = S8(f + 337);
    int boss = s < 2 && S8(BOSS_FLAGS + (uint32_t)(s * 0x354)) != 0;
    ARG(0) = boss ? 0x147 : (uint32_t)(int32_t)S8(f + 386) + 0x145; ARG(1) = slot; ARG(2) = 1; f_088969BC(c);
    if ((S8(f + 431) != 0 && S8(f + 373) == 0) || S8(f + 371) == 2) *B(o + 4) = 2;
    f_088D5E44(c);
    if (c->r[2] == 0 || S8(GAME + 146) != 0) {
        ARG(0) = o;
        ARG(1) = boss ? *W(NAME_ANIMS + 16) : *W(NAME_ANIMS) + ((uint32_t)(int32_t)S8(f + 386) << 3) + 8;
        f_0882196C(c);
    }
}

/* (picture): a select-screen fighter picture's set-up (its fighter at +92): on a step, drawn as kind
   0xB, 0x08898954; then by the match its facing (from the display side), its slot (4 x the row) and its
   picture (0x1B + 8 x +10, 6 more for type 4), from the line-up, the fighter's side, who is a person
   (GAME +57), the fight state and the special rows (character 0xA takes shade 2; 0x1F the other row);
   y 0x78 (or from +10 = 2 on, the motion kept and y from +114); then its palette (0x25 as 0x15) and its
   animation by its choice and character. */
SFA_FUNC(08898988, select_fighter_picture) {
    gaddr o = ARG(0), f = *W(o + 92);
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    uint32_t shade = (uint32_t)(int32_t)S8(f + 376) & 0xFFFF;
    *H(o + 86) = 0xB;
    *W(o + 148) = 0;
    *W(o + 164) = 1;
    ARG(0) = o; f_08898954(c);
    ARG(0) = f; f_088988FC(c);
    uint32_t side = c->r[2], pic = side, row = side;
    int32_t lineup = S16(BATTLE + 56);
    if (lineup != 0) {
        int32_t s = S8(f + 337), people = S8(GAME + 57);
        row = (uint32_t)s;
        int to_rows = lineup == 3 || (people & (1 << (s & 31))) || S8(BATTLE + 79) != 0 || S8(o + 127) == 4;
        if (!to_rows) {
            int32_t ch = S8(f + 338);
            if (ch == 0xA) { shade = 2; row = side; }
            else {
                uint32_t other = (people & 2) == 0;
                if (ch == 0x1F) other ^= 1;
                pic = (people & 1) == 0 ? other + 2 : 5 - other;
                row = ch == 0x1F ? 2 : side;
            }
        } else if (banner_special_rows(o)) {
            if (lineup == 1) {
                if ((s & 2) == 0) pic = (uint32_t)(s + 2);
                else { pic = (uint32_t)(7 - s); if (s == 2) *B(o + 9) = (uint8_t)(*B(o + 9) + 1); }
            } else pic = (s & 2) == 0 ? (uint32_t)(5 - s) : (uint32_t)s;
            row = *B(SHOW_ROWS + ((uint32_t)lineup << 2) + (uint32_t)s);
        } else if ((s & 2) == 0) pic = (S8(GAME + 57) & 1) == 0 ? (uint32_t)(5 - s) : (uint32_t)(s + 2);
    }
    *B(o + 12) = 0xFF;
    *B(o + 11) = (uint8_t)((side ^ 1) & 1);
    *B(o + 13) = (uint8_t)(row << 2);
    if (*B(o + 3) == 4) pic += 6;
    ARG(0) = o; ARG(1) = pic + ((uint32_t)*B(o + 10) << 3) + 0x1B; f_0889CEE4(c);
    if (*B(o + 10) < 2) *H(o + 22) = 0x78;
    else {
        *W(o + 100) = *W(o + 96);
        *W(o + 108) = *W(o + 104);
        *H(o + 22) = (uint16_t)S16(o + 114);
        *H(o + 114) = 0x78;
    }
    uint32_t ch = (uint32_t)(int32_t)S8(f + 338);
    if (ch == 0x25) ch = 0x15;
    ARG(0) = ch; ARG(1) = (uint32_t)(int32_t)S8(f + 386); ARG(2) = shade; ARG(3) = *B(o + 13); f_0889697C(c);
    ARG(0) = o; ARG(1) = *W(PICTURE_ANIMS + ((uint32_t)(int32_t)S8(f + 386) << 2) + 4) + (ch << 3); f_0882196C(c);
}

/* ---- a palette from a list, and a name panel's set-up ---- */

void f_088A0594(Cpu *c);   /* (object, n): its speed */
void f_088A053C(Cpu *c);   /* (object, n) */

/* (-, reader): the next of a list of half-words (bit 15 ends it, back to the first): palette 0x20 + it
   into the list's slot (its second half-word); the list's first half-word kept at +4. */
SFA_FUNC(0889FCCC, palette_from_list) {
    gaddr r = ARG(1), p = *W(r);
    uint32_t i = *H(r + 6);
    *H(r + 4) = *H(p);
    uint32_t slot = *H(p + 2), e = *H(p + 4 + i * 2);
    if (e & 0x8000) { i = 0; e = *H(p + 4); }
    *H(r + 6) = (uint16_t)(i + 1);
    ARG(0) = e + 0x20; ARG(1) = slot; ARG(2) = 1; f_088969BC(c);
}

/* (panel, from): a name panel set up from another (its look +14 / +15, layer +24 and +38), drawn as kind
   8, facing and +36 / +148 cleared, on a step; its speed from +38 and +36 from the other's +77. */
SFA_FUNC(088A01BC, name_panel_setup_77) {
    gaddr o = ARG(0), src = ARG(1);
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *W(o + 148) = 0;
    *H(o + 86) = 8;
    *B(o + 11) = 0;
    *B(o + 14) = *B(src + 14);
    *B(o + 15) = *B(src + 15);
    *H(o + 24) = *H(src + 24);
    int16_t b38 = S16(src + 38);
    *H(o + 36) = 0;
    *H(o + 38) = (uint16_t)b38;
    ARG(0) = o; ARG(1) = (uint32_t)(int32_t)b38; f_088A0594(c);
    ARG(0) = o; ARG(1) = (uint32_t)(int32_t)S8(src + 77) & 0xFFFF; f_088A053C(c);
}

/* ---- the ISM box's steps ---- */

void f_0889AD44(Cpu *c);   /* (box) */

/* The ISM box: when the portraits may move on, on a step (and with `set_x` x from +114); then the box
   and drawn. */
static void ism_box_step(Cpu *c, gaddr o, int set_x) {
    f_0889CE64(c);
    if (c->r[2] != 0) {
        int16_t x = S16(o + 114);
        *B(o + 6) = (uint8_t)(*B(o + 6) + 1);
        if (set_x) *W(o + 16) = (uint32_t)x << 16;
    }
    ARG(0) = o; f_0889AD44(c);
    ARG(0) = o; f_088215C4(c);
}

/* (box): the ISM box waiting. */
SFA_FUNC(0889ACFC, ism_box_wait) { ism_box_step(c, ARG(0), 0); }

/* (box): the ISM box arriving. */
SFA_FUNC(0889AC50, ism_box_arrive) { ism_box_step(c, ARG(0), 1); }

/* (box, row): once the row's +78 has bit 1 (confirmed), on a step, +114 from +112 and its speed
   cleared; then the box and drawn. */
SFA_FUNC(0889ACA4, ism_box_confirmed) {
    gaddr o = ARG(0);
    if (S8(ARG(1) + 78) & 2) {
        int16_t y = S16(o + 112);
        *B(o + 6) = (uint8_t)(*B(o + 6) + 1);
        *H(o + 114) = (uint16_t)y;
        *W(o + 96) = 0;
    }
    ARG(0) = o; f_0889AD44(c);
    ARG(0) = o; f_088215C4(c);
}

/* ---- the ISM box ---- */

#define ISM_BOX_Y      0x08A2A9DCu   /* s16 by ISM + 1 */

/* (box): the ISM box: when its fighter's ISM (+386) changed it is kept (+80) with its height from the
   table; its blink (+0x52 the frame 0 - 3, +0x53 the count from 6) steps on; when the frame or the ISM
   changed, palette 0x138 + 4 x (ISM + 1) + frame into slot 0x14 + the fighter's side. */
SFA_FUNC(0889AD44, ism_box) {
    gaddr o = ARG(0), f = *W(o + 92), blink = o + 0x52;
    int8_t ism = S8(f + 386);
    if (S8(o + 80) != ism) {
        *B(o + 80) = (uint8_t)ism;
        *H(o + 22) = (uint16_t)S16(ISM_BOX_Y + (uint32_t)(ism + 1) * 2);
    }
    int8_t now = S8(o + 80);
    *B(blink + 1) = (uint8_t)(*B(blink + 1) - 1);
    if (*B(blink + 1) == 0) {
        *B(blink + 1) = 6;
        *B(blink) = (uint8_t)((*B(blink) + 1) & 3);
    } else if (S8(o + 81) == now) return;
    *B(o + 81) = (uint8_t)now;
    ARG(0) = ((uint32_t)(now + 1) << 2) + *B(blink) + 0x138; ARG(1) = (uint32_t)(S8(f + 337) + 0x14); ARG(2) = 1;
    f_088969BC(c);
}

/* ---- the select screen's big portrait's steps, the objects arriving, a name panel ---- */

void f_0889CEA4(Cpu *c);   /* (object): arrived */
void f_0889EAE0(Cpu *c); void f_0889EF00(Cpu *c);

/* (portrait, fighter): when the portraits may move on, on a step; then kept to its fighter. */
SFA_FUNC(0889AAC0, select_portrait_step) {
    gaddr o = ARG(0), f = ARG(1);
    f_0889CE64(c);
    if (c->r[2] != 0) *B(o + 6) = (uint8_t)(*B(o + 6) + 1);
    ARG(0) = o; ARG(1) = f; f_0889D074(c);
}

/* (portrait, fighter): on a step (+114 from +112, +96 cleared) once the fighter's +78 bit 0 is set;
   then kept to its fighter. */
SFA_FUNC(0889AA6C, select_portrait_wait) {
    gaddr o = ARG(0), f = ARG(1);
    if (S8(f + 78) & 1) {
        *B(o + 6) = (uint8_t)(*B(o + 6) + 1);
        *H(o + 114) = (uint16_t)S16(o + 112);
        *W(o + 96) = 0;
    }
    ARG(0) = o; ARG(1) = f; f_0889D074(c);
}

/* (portrait, fighter): when the portraits may move on, on a step with x from +114; then kept to its
   fighter. */
SFA_FUNC(0889AA10, select_portrait_step_in) {
    gaddr o = ARG(0), f = ARG(1);
    f_0889CE64(c);
    if (c->r[2] != 0) {
        *B(o + 6) = (uint8_t)(*B(o + 6) + 1);
        *W(o + 16) = (uint32_t)(int32_t)S16(o + 114) << 16;
    }
    ARG(0) = o; ARG(1) = f; f_0889D074(c);
}

/* Where an arriving object's place goes: y, x by +10, or x by +3. */
enum { ARRIVE_Y, ARRIVE_X_10, ARRIVE_X };

/* (object): with the labels showing at once, `at_once`; otherwise once `arrived` says so: on a substep,
   its place from +114, and its bit (1 << +3, or +10) set in GAME +20. */
static void arrive(Cpu *c, GuestFunc at_once, GuestFunc arrived, int kind) {
    gaddr o = ARG(0);
    if (S8(BATTLE + 81) != 0) { ARG(0) = o; at_once(c); return; }
    ARG(0) = o; arrived(c);
    if (c->r[2] == 0) return;
    *B(o + 5) = (uint8_t)(*B(o + 5) + 1);
    int16_t v = S16(o + 114);
    unsigned bit;
    if (kind == ARRIVE_Y) { *H(o + 22) = (uint16_t)v; *H(o + 20) = 0; bit = *B(o + 3); }
    else if (kind == ARRIVE_X_10) { *H(o + 18) = (uint16_t)v; *H(o + 16) = 0; bit = *B(o + 10); }
    else { *W(o + 16) = (uint32_t)v << 16; bit = *B(o + 3); }
    *H(GAME + 20) = (uint16_t)((uint32_t)(int32_t)S16(GAME + 20) | (1u << (bit & 31)));
}

/* (object): arriving down to its y. */
SFA_FUNC(0889EB40, arrive_y) { arrive(c, f_0889EAE0, f_0889CEA4, ARRIVE_Y); }

/* (object): arriving across to its x (its bit by +10). */
SFA_FUNC(0889EF94, arrive_x_10) { arrive(c, f_0889EF00, f_0889CE64, ARRIVE_X_10); }

/* (object): arriving across to its x. */
SFA_FUNC(0889F76C, arrive_x) { arrive(c, f_0889F7F4, f_0889CE64, ARRIVE_X); }

/* (panel, from): a name panel set up from another (its look, layer and +38), drawn as kind 8, facing
   and +36 / +148 cleared, on a step; its speed from +38 and +36 from 0x18 + its fighter's side. */
SFA_FUNC(088A02EC, name_panel_setup) {
    gaddr o = ARG(0), src = ARG(1), f = *W(src + 92);
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *W(o + 148) = 0;
    *H(o + 86) = 8;
    *B(o + 11) = 0;
    *B(o + 14) = *B(src + 14);
    *B(o + 15) = *B(src + 15);
    *H(o + 24) = *H(src + 24);
    int16_t b38 = S16(src + 38);
    *H(o + 36) = 0;
    *H(o + 38) = (uint16_t)b38;
    ARG(0) = o; ARG(1) = (uint32_t)(int32_t)b38; f_088A0594(c);
    ARG(0) = o; ARG(1) = (uint32_t)(S8(f + 337) + 0x18) & 0xFFFF; f_088A053C(c);
}

/* ---- the menus' choice and cursor steps ---- */

void f_0889C640(Cpu *c); void f_0889CCD4(Cpu *c); void f_0889C954(Cpu *c); void f_0889D01C(Cpu *c);

/* (menu, x): when the portraits may move on, on a step (with `keep` x from +114); then `then`
   (menu, x), and drawn when `draw`. */
static void step_when(Cpu *c, int keep, GuestFunc then, int draw) {
    gaddr m = ARG(0), x = ARG(1);
    f_0889CE64(c);
    if (c->r[2] != 0) {
        uint32_t k = *H(m + 114);
        *B(m + 6) = (uint8_t)(*B(m + 6) + 1);
        if (keep) *W(m + 16) = (uint32_t)(int32_t)(int16_t)k << 16;
    }
    ARG(0) = m; ARG(1) = x; then(c);
    if (draw) { ARG(0) = m; f_088215C4(c); }
}

/* (menu, x): a choice's step. */
SFA_FUNC(0889C5AC, menu_choice_step) { step_when(c, 0, f_0889C640, 1); }

/* (menu, x): a choice's step, x kept. */
SFA_FUNC(0889C4D4, menu_choice_step_keep) { step_when(c, 1, f_0889C640, 1); }

/* (menu, x): the game cursor's step, x kept. */
SFA_FUNC(0889CBC4, menu_cursor_game_keep) { step_when(c, 1, f_0889CCD4, 0); }

/* (menu, item): with the item's +78 bit `bit` on a step, +114 from +112, +96 cleared and the cursor's
   cue; then `then` (menu, item). */
static void confirm(Cpu *c, uint32_t bit, GuestFunc then) {
    gaddr m = ARG(0), item = ARG(1);
    if (S8(item + 78) & bit) {
        int32_t k = S16(m + 112);
        *B(m + 6) = (uint8_t)(*B(m + 6) + 1);
        *H(m + 114) = (uint16_t)k;
        *W(m + 96) = 0;
        ARG(0) = m; f_0889D01C(c);
    }
    ARG(0) = m; ARG(1) = item; then(c);
}

/* (menu, item): an item confirmed (bit 2). */
SFA_FUNC(0889C8A0, menu_item_confirm) { confirm(c, 4, f_0889C954); }

/* (menu, item): the game confirmed (bit 3). */
SFA_FUNC(0889CC20, menu_game_confirm) { confirm(c, 8, f_0889CCD4); }

#include "../guest_mem.h"

void f_088215C4(Cpu *c);
void f_0889B3B4(Cpu *c);

/* The end of a routine with s0, s1 kept (0x20 frame): s1's +6 one up, then 0x0889B3B4 on (s1, s0). */
SFA_FUNC(0889B388, tail_6_up_then_9b3b4) {
    ARG(0) = *B(c->r[17] + 6) + 1u;
    *B(c->r[17] + 6) = (uint8_t)ARG(0);
    ARG(0) = c->r[17]; ARG(1) = c->r[16];
    f_0889B3B4(c);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): swapped as 088B07E8 (+96 with +74, +100 with +28), then 0x088215C4 (0x20 frame). */
SFA_FUNC(088A8D8C, obj_swap_then_215c4) {
    c->r[29] -= 0x20;
    gaddr o = ARG(0);
    ARG(1) = *W(o + 96);
    ARG(2) = (uint32_t)S8(o + 74);
    ARG(3) = *W(o + 100);
    *W(o + 96) = ARG(2);
    ARG(2) = *W(o + 28);
    *B(o + 74) = (uint8_t)ARG(1);
    *W(o + 100) = ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    *W(o + 28) = ARG(3);
    f_088215C4(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



/* (obj): the byte at 0x08B02748 set to 1, then the handler its +3 picks from the table at 0x08A2BE68
   (0x20 frame). */
SFA_FUNC(088A89E4, mark_2748_then_step_be68) {
    c->r[29] -= 0x20;
    ARG(1) = 1;
    *B(0x08B02748u) = 1;
    ARG(2) = 0x08A2BE68u;
    ARG(1) = *W((*B(ARG(0) + 3) << 2) + 0x08A2BE68u);
    *W(c->r[29] + 16) = c->r[31];
    rt_call_indirect(c, ARG(1));
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_088215C4(Cpu *c);

static void frame_s0_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x088215C4 on it, then its step one up unless the half-word at 0x08E75910 is 1 (0x20 frame). */
static void c4_then_step_unless_5910(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = back; f_088215C4(c);
    c->r[5] = *H(0x08E75910u);
    ARG(0) = 1;
    if (c->r[5] != ARG(0)) {
        ARG(0) = *B(c->r[16] + 4) + 1u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    frame_s0_out(c);
}

SFA_FUNC(088A8AE8, c4_step_unless_5910_a) { c4_then_step_unless_5910(c, 0x088A8AFCu); }

SFA_FUNC(088A8BD4, c4_step_unless_5910_b) { c4_then_step_unless_5910(c, 0x088A8BE8u); }



static void frame_s0_out_tails447(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): placed (x +18, y +22) at the pair for 4 x +3 + 2 x the byte at 0x08B02748 in the table at
 * 0x08A2BECC. */
SFA_FUNC(088A8E0C, place_by_3_and_2748) {
    ARG(1) = *B(ARG(0) + 3);
    ARG(2) = 0x08B00000u;
    ARG(1) = (uint32_t)((int32_t)(ARG(1) << 16) >> 16) << 2;
    ARG(2) = (uint32_t)S8(0x08B02748u);
    ARG(1) = (uint32_t)((int32_t)(ARG(1) << 16) >> 16);
    ARG(2) <<= 1;
    ARG(1) += ARG(2);
    ARG(1) = (uint32_t)((int32_t)(ARG(1) << 16) >> 16);
    ARG(2) = 0x08A2BECCu;
    ARG(1) = ARG(1) + ARG(1) + ARG(2);
    ARG(2) = (uint32_t)S16(ARG(1));
    *H(ARG(0) + 18) = (uint16_t)ARG(2);
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
}

/* (obj): the handler the table at 0x08A2BEC4 holds for its +5, called; then its step (+4) one up unless
 * the half-word at 0x08E75910 is 1 (0x20 frame). */
SFA_FUNC(088A8CCC, step_5_bec4_next_by_5910) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    c->r[5] = 0x08A2BEC4u;
    c->r[5] = *W((ARG(0) << 2) + c->r[5]);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; rt_call_indirect(c, c->r[5]);
    c->r[5] = *H(0x08E75910u);
    ARG(0) = 1;
    if (c->r[5] != 1) {
        ARG(0) = *B(c->r[16] + 4) + 1u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    frame_s0_out_tails447(c);
}

/* (obj): step (+4) one up and set up from its owner (+88: +12, +24): +9, +14, +15 and +38 cleared,
 * +13 = 1, +82 = 32, +84 = 0x15D, +86 = 9, +148 = 10. */
SFA_FUNC(088A913C, next_set_up_from_owner) {
    ARG(1) = *B(ARG(0) + 4);
    ARG(2) = *W(ARG(0) + 88);
    ARG(1) += 1;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    *B(ARG(0) + 9) = 0;
    ARG(1) = (uint32_t)S8(ARG(2) + 12);
    *B(ARG(0) + 12) = (uint8_t)ARG(1);
    *B(ARG(0) + 13) = 1;
    *B(ARG(0) + 14) = 0;
    *B(ARG(0) + 15) = 0;
    ARG(1) = *H(ARG(2) + 24);
    *H(ARG(0) + 24) = (uint16_t)ARG(1);
    *H(ARG(0) + 38) = 0;
    *H(ARG(0) + 82) = 0x20;
    *H(ARG(0) + 84) = 0x15D;
    *H(ARG(0) + 86) = 9;
    *W(ARG(0) + 148) = 0xA;
}



/* (obj): while its count at +82 runs, its picture (+84) blinks between 0x15D and 0x8000 (bit 1 of the
 * count); after that +84 counts up, and from 355 on its step (+4) goes one up. */
SFA_FUNC(088A9198, blink_then_count_84) {
    ARG(1) = (uint32_t)S16(ARG(0) + 82);
    if (ARG(1) != 0) {
        ARG(1) -= 1;
        *H(ARG(0) + 82) = (uint16_t)ARG(1);
        ARG(1) = (uint32_t)S16(ARG(0) + 82);
        ARG(2) = ARG(1) & 2;
        ARG(2) = ARG(2) == 0 ? 0x15D : 0x8000;
        *H(ARG(0) + 84) = (uint16_t)ARG(2);
    }
    if (ARG(1) != 0) return;
    ARG(1) = *H(ARG(0) + 84) + 1u;
    *H(ARG(0) + 84) = (uint16_t)ARG(1);
    ARG(1) = *H(ARG(0) + 84);
    ARG(1) = (int32_t)ARG(1) < 355;
    if (ARG(1) != 0) return;
    ARG(1) = *B(ARG(0) + 4) + 1u;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
}



void f_0880AEA8(Cpu *c);
void f_0881304C(Cpu *c);

/* The end of a routine with s0, s1 kept in a 0x30 frame: 0x0881304C (0x092E3EA0, 0x092E4338,
 * 0x092E47D0), 0x0880AEA8 (1, the word at 0x08A057B8, 0, 0x38, 6), the half-word at 0x08E75C50 from
 * the one at 0x092E89F8, then s0's +18 = 60 and +157 = -1. */
SFA_FUNC(08896748, tail_304c_aea8_set_5c50) {
    ARG(0) = 0x092E3EA0u;
    c->r[5] = 0x092E4338u;
    c->r[6] = 0x092E47D0u; f_0881304C(c);
    ARG(0) = 0x08A0577Cu;
    c->r[5] = *W(ARG(0) + 60);
    ARG(0) = 1;
    c->r[6] = 0;
    c->r[7] = 0x38;
    c->r[8] = 6; f_0880AEA8(c);
    ARG(0) = *H(0x092E89F8u);
    c->r[5] = 0x08E70000u;
    *H(0x08E75C50u) = (uint16_t)ARG(0);
    ARG(0) = 0x3C;
    c->r[5] = 0xFFFFFFFFu;
    *H(c->r[16] + 18) = 0x3C;
    *B(c->r[16] + 157) = 0xFF;
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}



void f_0880AEA8(Cpu *c);
void f_0881304C(Cpu *c);

/* The end of a routine with s0, s1 kept in a 0x30 frame: 0x0881304C (0x092E4338, 0x092E47D0,
 * 0x092E4C68), 0x0880AEA8 (1, the word at 0x08A057B8, 0, 0x38, 6), the half-word at 0x08E75C50 from
 * the one at 0x092E89F8, then s0's +18 = 60 and +157 = -1. */
SFA_FUNC(08896724, tail_304c_b_aea8_set_5c50) {
    ARG(0) = 0x092E4338u;
    c->r[5] = 0x092E47D0u;
    c->r[6] = 0x092E4C68u; f_0881304C(c);
    ARG(0) = 0x08A0577Cu;
    c->r[5] = *W(ARG(0) + 60);
    ARG(0) = 1;
    c->r[6] = 0;
    c->r[7] = 0x38;
    c->r[8] = 6; f_0880AEA8(c);
    ARG(0) = *H(0x092E89F8u);
    c->r[5] = 0x08E70000u;
    *H(0x08E75C50u) = (uint16_t)ARG(0);
    ARG(0) = 0x3C;
    c->r[5] = 0xFFFFFFFFu;
    *H(c->r[16] + 18) = 0x3C;
    *B(c->r[16] + 157) = 0xFF;
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}



void f_0880AEA8(Cpu *c);
void f_0881304C(Cpu *c);
void f_0882196C(Cpu *c);

static void frame_out(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (the tail of a round setup; s0 the round block, s1 the fighter count): 0x0881304C for the other
 * three fighters (from 0x092E4338 with fewer than 3, from 0x092E3EA0 with 3), 0x0880AEA8 (1, the word at
 * 0x08A057B8, 0, 0x38, 6), the half at 0x08E75C50 from 0x092E89F8, the block's +18 = 0x3C and +157 =
 * -1; then the caller's s0, s1 and ra back and its 0x30 frame gone. */
SFA_FUNC(088966E8, round_setup_tail_304c) {
    ARG(0) = (int32_t)c->r[17] < 3;
    int few = ARG(0) != 0;
    ARG(0) = 0x092E0000u;
    if (few) {
        c->r[5] = 0x092E47D0u;
        c->r[6] = 0x092E4C68u;
        ARG(0) = 0x092E4338u; f_0881304C(c);
    } else {
        ARG(0) = (int32_t)c->r[17] < 4;
        int three = ARG(0) != 0;
        ARG(0) = 0x092E0000u;
        if (three) {
            c->r[5] = 0x092E4338u;
            c->r[6] = 0x092E47D0u;
            ARG(0) = 0x092E3EA0u; f_0881304C(c);
        }
    }
    ARG(0) = 0x08A0577Cu;
    c->r[5] = *W(ARG(0) + 60);
    ARG(0) = 1;
    c->r[6] = 0;
    c->r[7] = 0x38;
    c->r[8] = 6; f_0880AEA8(c);
    ARG(0) = *H(0x092E89F8u);
    c->r[5] = 0x08E70000u;
    *H(0x08E75C50u) = (uint16_t)ARG(0);
    ARG(0) = 0x3C;
    c->r[5] = 0xFFFFFFFFu;
    *H(c->r[16] + 18) = 0x3C;
    *B(c->r[16] + 157) = 0xFF;
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* (obj): +26 = 1 (3 when the first half is zero) and 0x0882196C (obj, the script at 0x08A2BE28 for the
 * second half) of the pair at 0x08A2BF14 for its +3 * 4 + the byte at 0x08B02748 * 2 (0x20 frame). */
SFA_FUNC(088A8E64, script_by_3_2748_bf14) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 3) & 0xFF;
    ARG(1) = (uint32_t)((int32_t)(ARG(1) << 16) >> 16);
    ARG(1) <<= 2;
    ARG(2) = (uint32_t)S8(0x08B02748u);
    ARG(1) = (uint32_t)((int32_t)(ARG(1) << 16) >> 16);
    ARG(2) <<= 1;
    ARG(1) += ARG(2);
    ARG(1) = (uint32_t)((int32_t)(ARG(1) << 16) >> 16);
    ARG(2) = 0x08A2BF14u;
    ARG(1) = (ARG(1) << 2) + ARG(2);
    ARG(2) = *W(ARG(1));
    ARG(1) = *W(ARG(1) + 4);
    ARG(1) = (uint32_t)((int32_t)(ARG(1) << 16) >> 16);
    ARG(3) = 0x08A2BE28u;
    ARG(2) = (uint32_t)((int32_t)(ARG(2) << 16) >> 16);
    ARG(1) <<= 2;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) += ARG(3);
    if (ARG(2) != 0) {
        ARG(2) = 1;
        *H(ARG(0) + 26) = 1;
        ARG(1) = *W(ARG(1)); f_0882196C(c);
    } else {
        ARG(2) = 3;
        *H(ARG(0) + 26) = 3;
        ARG(1) = *W(ARG(1)); f_0882196C(c);
    }
    frame_out(c);
}



void f_0882196C(Cpu *c);

static void frame_out_tails474(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (object): its look +13 from 0x08A2BC50 by 0x092E1228's +154 and its +10 nibble (+112 the same, +12 -1
 * when it is set, +78 -1), +18 from the 0x08A2BC70 halves by +56; then 0x0882196C with +20 of
 * 0x08A29FC4 + 8 * +112 + 0x20, or (+10 bit 0x10) +56 of it + 8 * (+82 >> 8, 0 when the nibble's bit of
 * 0x08E75910's +196 is set). */
SFA_FUNC(088A8540, look_by_nibble) {
    c->r[29] -= 0x20;
    c->r[9] = 0x092E1228u;
    c->r[8] = *B(ARG(0) + 10);
    ARG(2) = c->r[8] & 0xF;
    ARG(1) = (uint32_t)S8(((uint32_t)S8(c->r[9] + 154) << 2) + ARG(2) + 0x08A2BC50u);
    *B(ARG(0) + 13) = (uint8_t)ARG(1);
    *H(ARG(0) + 112) = (uint16_t)(ARG(1) & 0xFF);
    c->r[10] = *B(ARG(0) + 13);
    ARG(1) = 0x08A29FC4u;
    ARG(3) = c->r[10] != 0 ? 0xFFFFFFFFu : 0;
    *W(c->r[29] + 16) = c->r[31];
    c->r[10] = 0xFFFFFFFFu;
    *B(ARG(0) + 12) = (uint8_t)ARG(3);
    *B(ARG(0) + 78) = 0xFF;
    ARG(3) = (uint32_t)S16(c->r[9] + 56);
    ARG(3) = (uint32_t)S16((ARG(3) * 3 + ARG(2)) * 2 + 0x08A2BC70u - 6);
    *H(ARG(0) + 18) = (uint16_t)ARG(3);
    c->r[8] &= 0x10;
    if (c->r[8] == 0) {
        ARG(1) = *W(ARG(1) + 20) + ((uint32_t)S16(ARG(0) + 112) << 3) + 0x20;
        f_0882196C(c);
    } else {
        c->r[8] = 1u << (ARG(2) & 31);
        ARG(2) = (uint32_t)(int32_t)(int16_t)((int32_t)S16(ARG(0) + 82) >> 8);
        ARG(3) = (uint32_t)S8(0x08E75910u + 196) & c->r[8];
        c->r[9] = 1;
        if (ARG(3) != 0) ARG(2) = 0;
        ARG(1) = *W(ARG(1) + 56) + (ARG(2) << 3);
        f_0882196C(c);
    }
    frame_out_tails474(c);
}



void f_088215C4(Cpu *c);
void f_088A8540(Cpu *c);
void f_088A8D8C(Cpu *c);
void f_088A8DC4(Cpu *c);

/* Two steps on the same object (s0 kept at +16, ra at +20, 0x20 frame). */
static void two_steps(Cpu *c, void (*f1)(Cpu *), uint32_t b1, void (*f2)(Cpu *), uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f1(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f2(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its look by nibble set, then drawn (0x088215C4). */
SFA_FUNC(088A8514, obj_look_and_draw) { two_steps(c, f_088A8540, 0x088A8528u, f_088215C4, 0x088A8530u); }

/* (obj): swapped and drawn, then raised (+82). */
SFA_FUNC(088A8D60, obj_swap_and_raise) { two_steps(c, f_088A8D8C, 0x088A8D74u, f_088A8DC4, 0x088A8D7Cu); }



void f_088A8D8C(Cpu *c);

/* (obj): started (+5 on, +96 the speed from +74, +100 from +28) and swapped (0x088A8D8C). */
SFA_FUNC(088A8D2C, obj_start_swap) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 5);
    ARG(2) = (uint32_t)S8(ARG(0) + 74);
    ARG(1) += 1;
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    ARG(1) = *W(ARG(0) + 28);
    *W(ARG(0) + 96) = ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 100) = ARG(1);
    f_088A8D8C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_088A8E0C(Cpu *c);
void f_088A8E64(Cpu *c);

/* (obj): the state (+4) on, +148 cleared, +86 10, layer 3 (+9), +38 / +11..+15 cleared, +24 7,
 * 0x088A8E0C and 0x088A8E64. */
SFA_FUNC(088A8B60, obj_reset_8e0c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4) + 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = 0xA;
    *W(c->r[16] + 148) = 0;
    c->r[6] = 3;
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    c->r[5] = 0;
    *B(c->r[16] + 9) = (uint8_t)c->r[6];
    *H(c->r[16] + 38) = 0;
    *B(c->r[16] + 15) = 0;
    *B(c->r[16] + 14) = 0;
    *B(c->r[16] + 13) = 0;
    *B(c->r[16] + 12) = 0;
    ARG(0) = 7;
    *B(c->r[16] + 11) = 0;
    *H(c->r[16] + 24) = (uint16_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_088A8E0C(c);
    ARG(0) = c->r[16]; f_088A8E64(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_088A8E0C(Cpu *c);
void f_088A8E64(Cpu *c);

/* (obj): the state (+4) on, set up as a layer-3 sprite (look 7, +86 10, colours and box cleared),
 * 0x088A8E0C, 0x088A8E64, +82 / +34 / +32 cleared. */
SFA_FUNC(088A8C4C, setup_layer3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4) + 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = 0xA;
    *W(c->r[16] + 148) = 0;
    c->r[6] = 3;
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    c->r[5] = 0;
    *B(c->r[16] + 9) = (uint8_t)c->r[6];
    *H(c->r[16] + 38) = 0;
    *B(c->r[16] + 15) = 0;
    *B(c->r[16] + 14) = 0;
    *B(c->r[16] + 13) = 0;
    *B(c->r[16] + 12) = 0;
    ARG(0) = 7;
    *B(c->r[16] + 11) = 0;
    *H(c->r[16] + 24) = (uint16_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_088A8E0C(c);
    ARG(0) = c->r[16]; f_088A8E64(c);
    *H(c->r[16] + 82) = 0;
    *H(c->r[16] + 34) = 0;
    *H(c->r[16] + 32) = 0;
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_088A8540(Cpu *c);
void f_088A8664(Cpu *c);
void f_088A8E0C(Cpu *c);
void f_088A8E64(Cpu *c);

/* (obj, arg): the state (+4) on, +148 / +82 cleared, +86 8, 0x088A8664 (0), 0x088A8540 (arg), the
 * +22 timer 180 (179 with +160 0x80 when +10 has 0x10). */
SFA_FUNC(088A8488, setup_8664_8540) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4) + 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = 8;
    *W(c->r[16] + 148) = 0;
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = c->r[5];
    *H(c->r[16] + 82) = 0;
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0; f_088A8664(c);
    ARG(0) = c->r[16];
    c->r[5] = c->r[17]; f_088A8540(c);
    ARG(0) = 0xB4;
    c->r[5] = *B(c->r[16] + 10);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[5] & 0x10;
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = 0x80;
        *B(c->r[16] + 160) = (uint8_t)c->r[5];
        ARG(0) -= 1;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): the state (+4) on, set up as a layer-1 sprite (look 7, +86 10, colours cleared), 0x08E75926
 * made odd, 0x088A8E0C and 0x088A8E64. */
SFA_FUNC(088A8A58, setup_layer1) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4) + 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = 0xA;
    *W(c->r[16] + 148) = 0;
    c->r[6] = 1;
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    c->r[5] = 0;
    *B(c->r[16] + 9) = (uint8_t)c->r[6];
    *H(c->r[16] + 38) = 0;
    *B(c->r[16] + 14) = 0;
    *B(c->r[16] + 13) = 0;
    *B(c->r[16] + 12) = 0;
    *B(c->r[16] + 11) = 0;
    ARG(0) = 7;
    c->r[5] = 0x08E75910u;
    *H(c->r[16] + 24) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[5] + 22);
    c->r[6] = ARG(0) & 0xFF & 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) |= 1;
    if (c->r[6] == 0) *H(c->r[5] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[16]; f_088A8E0C(c);
    ARG(0) = c->r[16]; f_088A8E64(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_088231C8(Cpu *c);

/* (t): one kind of select screen display task: while the game's +196 bit 0x80 holds, its timer
 * (+82) runs by 0x80 up to 2560 and wraps, and its step (+4) handler from the 0x08A2BC40 table
 * runs (a0 the task, a1 its +92); otherwise the task ends (0x088231C8). selectscreen.c keeps
 * each player on its own side in Dramatic Battle. A 0x20 frame keeping ra. */
SFA_FUNC_WRAPPED(088A8404, select_display_task, selectscreen_own_side) {
    c->r[29] -= 0x20;
    uint32_t t = ARG(0);
    ARG(1) = (uint32_t)S8(0x08E759D4u) & 0x80;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        f_088231C8(c);
    } else {
        ARG(1) = (uint32_t)S16(t + 82) + 0x80;
        ARG(2) = ARG(1) << 16;
        *H(t + 82) = (uint16_t)ARG(1);
        ARG(1) = (int32_t)ARG(2) >> 16 < 2560;
        if (ARG(1) == 0) *H(t + 82) = 0;
        ARG(1) = (uint32_t)*B(t + 4) << 2;
        ARG(3) = 0x08A2BC40u;
        ARG(2) = *W(t + 92);
        ARG(1) += ARG(3);
        ARG(3) = *W(ARG(1));
        ARG(1) = ARG(2);
        rt_call_indirect(c, ARG(3));
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_0882B944(Cpu *c);

static void enter2(Cpu *c, gaddr o, gaddr a1, uint32_t sv[3]) {
    sv[0] = c->r[16]; sv[1] = c->r[17]; sv[2] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1]; *W(c->r[29] + 24) = sv[2];
    c->r[16] = a1; c->r[17] = o;
}

static void leave2(Cpu *c, const uint32_t sv[3]) { c->r[16] = sv[0]; c->r[17] = sv[1]; c->r[31] = sv[2]; c->r[29] += 0x20; }

/* the screen's timer at `off` counts down: 1 once it runs out */
static int timer_out(gaddr o, uint32_t off) {
    int32_t t = S16(o + off) - 1;
    *H(o + off) = (uint16_t)t;
    return (int16_t)t < 0;
}

static void call_oa(Cpu *c, gaddr o, gaddr a1, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = a1; c->r[31] = back; fn(c);
}

/* (screen, a1): unless +38, on a menu press (any pad) or when +18 runs out +6 on and a1's +82 = 1. */
SFA_FUNC(08827F08, screen_next_82) {
    gaddr o = ARG(0), a1 = ARG(1); uint32_t sv[3]; enter2(c, o, a1, sv);
    if (S8(o + 38) == 0) {
        call_oa(c, o, a1, f_0882B944, 0x08827F34u);
        if (c->r[2] != 0 || timer_out(o, 18)) { *H(o + 6) = (uint16_t)(*H(o + 6) + 1); *B(a1 + 82) = 1; }
    }
    leave2(c, sv);
}

/* (screen, item): unless +38, on a menu press (any pad) or when +18 runs out the item goes to step 8;
   with +69 the screen restarts (+2 = 3, its counters cleared, the item's +56 / +81 cleared), else +6 on
   and the item's +81 cleared; +43 = 1 both ways. */
SFA_FUNC(08827F80, screen_item_done) {
    gaddr o = ARG(0), it = ARG(1); uint32_t sv[3]; enter2(c, o, it, sv);
    if (S8(o + 38) == 0) {
        call_oa(c, o, it, f_0882B944, 0x08827FACu);
        if (c->r[2] != 0 || timer_out(o, 18)) {
            *B(it + 44) = 8;
            if (S8(o + 69) != 0) {
                *H(o + 2) = 3; *H(it + 56) = 0; *B(it + 81) = 0;
                static const uint8_t z[] = { 22, 20, 18, 16, 10, 8, 6, 4 };
                for (unsigned i = 0; i < sizeof z; i++) *H(o + z[i]) = 0;
                *B(o + 43) = 1;
            } else {
                *B(o + 43) = 1;
                *H(o + 6) = (uint16_t)(*H(o + 6) + 1);
                *B(it + 81) = 0;
            }
        }
    }
    leave2(c, sv);
}



void f_088215C4(Cpu *c);
void f_0889C640(Cpu *c);
void f_0889D01C(Cpu *c);

/* (menu, item): with the item's +78 bit 1 the step (+6) moves on, +114 = +112, +96's high half
   cleared and the cursor cue; then the choice (0x0889C640) and 0x088215C4. */
SFA_FUNC(0889C538, menu_choice_confirm) {
    gaddr m = ARG(0), it = ARG(1);
    int32_t f = S8(it + 78);
    if (f & 2) {
        int32_t k = S16(m + 112);
        uint32_t w = *W(m + 96);
        *B(m + 6) = (uint8_t)(*B(m + 6) + 1);
        *H(m + 114) = (uint16_t)k;
        *W(m + 96) = w & 0xFFFF;
        ARG(0) = m; f_0889D01C(c);
    }
    ARG(0) = m; ARG(1) = it; f_0889C640(c);
    ARG(0) = m; f_088215C4(c);
}



void f_0889C954(Cpu *c);
void f_0889CCD4(Cpu *c);
void f_0889CE64(Cpu *c);

/* (menu, x): the menu's step (+6) moves on when 0x0889CE64 says so; then the cursor (`fn`). */
static void cursor_step(Cpu *c, uint32_t back1, void (*fn)(Cpu *), uint32_t back2) {
    gaddr m = ARG(0), x = ARG(1);
    uint32_t ra = c->r[31], s0 = c->r[16], s1 = c->r[17];
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = s1;
    c->r[17] = m;
    *W(c->r[29] + 16) = s0; *W(c->r[29] + 24) = ra;
    c->r[16] = x;
    c->r[31] = back1; f_0889CE64(c);
    if (c->r[2] != 0) *B(m + 6) = (uint8_t)(*B(m + 6) + 1);
    ARG(0) = m; ARG(1) = x;
    c->r[31] = back2; fn(c);
    c->r[16] = s0; c->r[17] = s1; c->r[31] = ra;
    c->r[29] += 0x20;
}

SFA_FUNC(0889C904, menu_cursor_item_step) { cursor_step(c, 0x0889C920u, f_0889C954, 0x0889C940u); }

SFA_FUNC(0889CC84, menu_cursor_game_step) { cursor_step(c, 0x0889CCA0u, f_0889CCD4, 0x0889CCC0u); }


#define GAME    0x08E75910u

void f_0881CFD0(Cpu *c);
void f_088215C4(Cpu *c);

/* (object): drawn; kind 2 (+3) hides and moves on once GAME +2 reaches 5, kind 0 also draws the
   backdrop picture at (0x80, 0xB8). */
SFA_FUNC(088A904C, draw_kind_0_backdrop) {
    gaddr o = ARG(0), s16 = c->r[16];
    c->r[29] -= 0x20;
    c->r[16] = o;
    f_088215C4(c);
    uint32_t k = *B(o + 3);
    if (k == 2) {
        if (*H(GAME + 2) >= 5) {
            *B(o + 1) = 0;
            *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
        }
    } else if (k == 0) {
        c->r[4] = 0x80; c->r[5] = 0xB8;
        f_0881CFD0(c);
    }
    c->r[29] += 0x20;
    c->r[16] = s16;
}


/* (object): +4 = +5 = 1, +20 = 0x3E0000. */
SFA_FUNC(0889EAE0, start_20_3E) { gaddr o = ARG(0); *B(o + 5) = 1; *B(o + 4) = 1; *W(o + 20) = 0x3E0000u; }



#define WRAP20(back, fn) wrap(c, 0x20, 16, back, fn)

void f_088231C8(Cpu *c);

/* One call inside a frame of `frame` bytes with the return address kept at `slot` (+16 in a 0x20
   frame, +0 in a 0x10 one), as the original wrappers do; the callee gets every argument register as
   it came in, and `back` as its return address. */
static void wrap(Cpu *c, uint32_t frame, uint32_t slot, uint32_t back, void (*fn)(Cpu *)) {
    uint32_t ra = c->r[31];
    c->r[29] -= frame;
    *W(c->r[29] + slot) = ra;
    c->r[31] = back;
    fn(c);
    c->r[31] = ra;
    c->r[29] += frame;
}

/* (object): +4 = +5 = 1, +16 = its +114 as a 16.16 place. */
static void start_16_from_114(gaddr o) {
    int16_t x = S16(o + 114);
    *B(o + 5) = 1; *B(o + 4) = 1;
    *W(o + 16) = (uint32_t)x << 16;
}

SFA_FUNC(088988E0, call_088231C8_b) { WRAP20(0x088988F0u, f_088231C8); }

SFA_FUNC(0889F7F4, start_16_from_114_b) { start_16_from_114(ARG(0)); }

