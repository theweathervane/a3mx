/* The character select screen most modes share (Arcade, the Dramatic and Variable kinds, VS ...):
 * a step of the fight task's screen 1 (0x08894040, a0 the game, a1 BATTLE), which starts the screen
 * once (0x08894138) and then runs it a frame at a time (0x08894214): each player's select cursor, the
 * players' names, and the check that everyone has chosen.
 *
 * Each player is a fighter object (FIGHTER_1 / FIGHTER_2, 0x498 bytes) whose cursor runs only while
 * its +0x338 is set. A cursor is a two-level state machine: +4 picks a state from CURSOR_STATES, and
 * the states that have steps pick one by +5 from their own table. Every state gets (this player, the
 * other player).
 */
#include "select.h"
#include "../frames.h"
#include "slot_tables.h"

void rt_call_indirect(Cpu *c, uint32_t addr);

#define NET_TEXT       0x09523980u   /* +35: a network message is up */
#define NET_NAMES      0x09523454u   /* per side 208 bytes: three names of 0x3C bytes (+0 shown) */
#define LOCAL_NAMES    0x09519588u   /* six name slots of 0x354 bytes (+0 shown) */
#define NAME_TEXT      0x08A27148u   /* u32 by slot (local) or 0x08A27160 by side (network): the text */
#define NAME_PLACE     0x08A27178u   /* { x, y } by slot: where it is drawn */
#define NAME_FONT      9

void f_088D7C1C(Cpu *c);   /* -> a continuing (network) match */
void f_08822600(Cpu *c);
void f_08894138(Cpu *c); void f_08894214(Cpu *c);   /* below */
void f_08837690(Cpu *c); void f_0883771C(Cpu *c); void f_0880B6CC(Cpu *c); void f_08819144(Cpu *c);
void f_0887C4CC(Cpu *c);   /* sound effect (0, id, volume) */
void f_088945C0(Cpu *c);   /* below: a player's cursor */
void f_088939AC(Cpu *c);   /* -> the local names are shown */
void f_0880A6CC(Cpu *c);   /* queues text (a0 text, a1, a2 x, a3 y, t0 font) */
void f_088D6378(Cpu *c);
void f_088E348C(Cpu *c);   /* (game, 1) */
void f_088969FC(Cpu *c);   /* (fighter): the choice counted (cursor.c) */

static int is_team_mode(gaddr g) { int8_t m = S8(g + G_MODE); return m == MODE_VARIABLE || m == MODE_DRAMATIC; }

/* ---- the screen ---- */

/* The screen's step (0x08894040): started once, then a frame at a time; the object lists and the end
   of the frame. In a continuing match it holds while GAME + 0x91 halts it. */
static void select_step(Cpu *c, gaddr g, gaddr battle) {
    if (CALL0(f_088D7C1C) != 0) {
        if (S8(g + G_HALT_3) != 0) {
            CALL0(f_0880B6CC);
            CALL0(f_08819144);
            return;
        }
        CALL0(f_08822600);
    }
    CALL2(*H(g + G_STEP) == 0 ? f_08894138 : f_08894214, g, battle);
    CALL0(f_08837690);
    CALL0(f_0883771C);
    CALL0(f_0880B6CC);
    CALL0(f_08819144);
}

/* The screen's start (0x08894138), once BATTLE + 90 is set or the frame counter's low byte is 7: the
   cursors of the players present (GAME + 53: 1, 2 or both) switched on, a sound, the first frame. */
static void select_start(Cpu *c, gaddr g, gaddr battle) {
    if (S8(battle + 90) == 0 && ((int16_t)*H(g + G_FRAME) & 0xFF) != 7) return;
    switch (S8(g + G_PRESENT)) {
    case 2: *W(FIGHTER_2 + F_CURSOR_ON) = 1; *W(FIGHTER_1 + F_CURSOR_ON) = 0; break;
    case 1: *W(FIGHTER_2 + F_CURSOR_ON) = 0; *W(FIGHTER_1 + F_CURSOR_ON) = 1; break;
    case 3: *W(FIGHTER_2 + F_CURSOR_ON) = 1; *W(FIGHTER_1 + F_CURSOR_ON) = 1; break;
    default: break;
    }
    *H(g + G_STEP) = (uint16_t)(*H(g + G_STEP) + 1);
    CALL3(f_0887C4CC, 0, 0x124, 0xC0);
    CALL2(f_08894214, g, battle);
}

static void draw_name(Cpu *c, gaddr text, gaddr place) {
    CALL5(f_0880A6CC, text, 0, *W(place), *W(place + 4), NAME_FONT);
}

/* The players' names, blinking (shown on frames where the counter's & 3 is set): a network match's
   three per side, unless a message or the lobby is up; offline, the six slots in use (not in World
   Tour). */
static void draw_names(Cpu *c, gaddr g) {
    if (CALL0(f_088D7C1C) != 0) {
        if (*B(NET_TEXT + 35) != 0 || S8(g + G_NET_LOBBY) != 0) return;
        for (uint32_t side = 0; side < 2; side++)
            for (uint32_t k = 0; k < 3; k++) {
                if (S8(NET_NAMES + side * 208 + k * 0x3C) == 0) continue;
                if (((int16_t)*H(g + G_FRAME) & 3) == 0) continue;
                draw_name(c, *W(NAME_TEXT + 24 + side * 4), NAME_PLACE + (k * 2 + side) * 8);
            }
        return;
    }
    if (CALL0(f_088939AC) == 0) return;
    for (uint32_t k = 0; k < 6; k++) {
        if (S8(LOCAL_NAMES + k * 0x354) == 0) continue;
        if (S8(g + G_MODE) == MODE_WORLD_TOUR) continue;
        if (((int16_t)*H(g + G_FRAME) & 3) == 0) continue;
        draw_name(c, *W(NAME_TEXT + k * 4), NAME_PLACE + k * 8);
    }
}

/* A frame of the screen (0x08894214): both cursors (player 2's first when BATTLE + 90), the names, and
   once the players who fight or chose (GAME + 57 | + 41) are all done (GAME + 10): on to the next step,
   with the team modes' players set from those present. selectscreen.c wraps it (JOIN / WAIT). */
static void select_frame(Cpu *c, gaddr g, gaddr battle) {
    gaddr first = FIGHTER_1, second = FIGHTER_2;
    if (S8(battle + 90) != 0) { first = FIGHTER_2; second = FIGHTER_1; }
    CALL2(f_088945C0, first, second);
    CALL2(f_088945C0, second, first);
    draw_names(c, g);
    if ((uint32_t)(int32_t)(S8(g + G_FIGHTS) | S8(g + G_CHOSE)) != *H(g + G_DONE)) return;
    *H(g + G_STEP) = 0;
    *H(g + G_SUB) = (uint16_t)(*H(g + G_SUB) + 1);
    CALL0(f_088D6378);
    CALL2(f_088E348C, g, 1);
    *B(g + 43) = 1;
    *B(g + 72) = 0xFF;
    *H(g + G_FRAME) = (uint16_t)((int16_t)*H(g + G_FRAME) | 0x100);
    if (is_team_mode(g)) {
        *B(g + G_FIGHTS) = *B(g + G_PRESENT);
        *B(g + G_CHOSE) = *B(g + G_PRESENT);
    }
}

/* ---- the cursors (their states' steps are in cursor.c) ---- */

/* A player's cursor (0x088945C0): its state's handler, while +0x338 is on. */
static void cursor(Cpu *c, gaddr me, gaddr other) {
    if (*W(me + F_CURSOR_ON) == 0) return;
    gaddr fn = *W(CURSOR_STATES + *B(me + F_STATE) * 4u);
    ARG(0) = me; ARG(1) = other; ARG(2) = other; ARG(3) = fn;   /* as the original leaves them */
    rt_call_indirect(c, fn);
}

/* A state's step by +5, from its own table (the four step dispatchers below) */
static void cursor_step(Cpu *c, gaddr table) {
    gaddr me = ARG(0);
    gaddr fn = *W(table + *B(me + F_STEP) * 4u);
    ARG(2) = fn; ARG(3) = table;
    rt_call_indirect(c, fn);
}

/* State 7 (0x0889494C): in the team modes the cursor goes over to the partner (GAME + 41 = both);
   either way, the next step. */
static void cursor_hand_over(gaddr me, gaddr other) {
    if (is_team_mode(GAME)) {
        *W(me + F_CURSOR_ON) = 0;
        *W(other + F_CURSOR_ON) = 1;
        *B(GAME + G_CHOSE) = 3;
    }
    *B(me + F_STEP) = (uint8_t)(*B(me + F_STEP) + 1);
}

/* State 4 (0x088954E0): the player has finished choosing, once: its bit in GAME + 10 and (if not
   yet) GAME + 57, BATTLE + 0 its character, the cursor to the other player, and the choice counted. */
static void cursor_done(Cpu *c, gaddr me, gaddr other) {
    uint16_t bit = (uint16_t)(1u << (S8(me + F_SLOT) & 31));
    uint16_t done = *H(GAME + G_DONE);
    if (done & bit) return;
    *H(GAME + G_DONE) = (uint16_t)(done | bit);
    int8_t fights = S8(GAME + G_FIGHTS);
    if (fights & bit) return;
    *B(GAME + G_FIGHTS) = (uint8_t)(fights | bit);
    *H(BATTLE + 0) = (uint16_t)(int16_t)S8(me + F_CHARACTER);
    *W(me + F_CURSOR_ON) = 0;
    *W(other + F_CURSOR_ON) = 1;
    CALL1(f_088969FC, me);
}

#define FRAME SELECT_FRAME
SFA_FUNC(08894040, game_select_step)       { FRAME(0x20, select_step(c, ARG(0), ARG(1))); }
SFA_FUNC(08894138, game_select_start)      { FRAME(0x20, select_start(c, ARG(0), ARG(1))); }
SFA_FUNC_WRAPPED(08894214, game_select_frame, selectscreen_frame) { FRAME(0x50, select_frame(c, ARG(0), ARG(1))); }
SFA_FUNC(088945C0, game_select_cursor)     { FRAME(0x20, cursor(c, ARG(0), ARG(1))); }
SFA_FUNC(08894610, game_select_state_0)    { FRAME(0x20, cursor_step(c, 0x08A271ECu)); }
SFA_FUNC(08894F8C, game_select_state_1)    { FRAME(0x20, cursor_step(c, 0x08A27264u)); }
SFA_FUNC(08894C40, game_select_state_2)    { FRAME(0x20, cursor_step(c, 0x08A27258u)); }
SFA_FUNC(08895304, game_select_state_3)    { FRAME(0x20, cursor_step(c, 0x08A27270u)); }
SFA_FUNC(0889494C, game_select_hand_over)  { cursor_hand_over(ARG(0), ARG(1)); }
SFA_FUNC(088954E0, game_select_done)       { FRAME(0x20, cursor_done(c, ARG(0), ARG(1))); }

/* ---- the select screen's textures freed on the way in ---- */

#define SELECT_FREED   0x08E75C50u   /* u16: 0x8080 once the grid's textures are freed */
#define SELECT_KEPT    0x08E75C52u   /* u16: the screen kept, 0x8080 once its own are freed */
#define SELECT_EXTRA   0x08E75A28u   /* u32: four more textures to free */
#define SCREEN_PIECES  0x08A055DCu   /* u32 */

void f_089E0C24(Cpu *c);   /* (n): a texture freed */

static void textures_free(Cpu *c, uint32_t first, uint32_t count) {
    for (uint32_t i = 0; i < count; i++) { ARG(0) = first + i; f_089E0C24(c); }
}

/* (x): unless already done, the grid's textures 0xA0 - 0xC3 (and 0x90 - 0x93 when asked) freed; the
   screen's own 0xD0 - 0xDA unless already freed; then x kept and the pieces at 0x092E8A00. */
SFA_FUNC(088139CC, select_textures_in) {
    uint32_t x = ARG(0);
    if (*H(SELECT_FREED) != 0x8080) {
        textures_free(c, 0xA0, 36);
        if (*W(SELECT_EXTRA) != 0) { textures_free(c, 0x90, 4); *W(SELECT_EXTRA) = 0; }
        *H(SELECT_FREED) = 0x8080;
    }
    if (*H(SELECT_KEPT) != 0x8080) textures_free(c, 0xD0, 11);
    *H(SELECT_KEPT) = (uint16_t)x;
    *W(SCREEN_PIECES) = 0x092E8A00u;
}

/* ---- the select screen's portrait timer ---- */

void f_08895B6C(Cpu *c);   /* (screen): the portrait cleared */

/* (screen): +20 counted down; at 0 the portrait is cleared. */
SFA_FUNC(08895B34, select_portrait_timer) {
    gaddr o = ARG(0);
    int16_t left = (int16_t)(S16(o + 20) - 1);
    *H(o + 20) = (uint16_t)left;
    if (left == 0) { ARG(1) = 0; ARG(2) = 0; f_08895B6C(c); }
}

/* ---- the select screen's portrait buffers ---- */

#define PORTRAIT_LIST  13            /* the sprite list the portrait draws from */
#define PORTRAIT_STATE (0x08A05070u + 4)

void f_088D7EA0(Cpu *c);   /* (on): the loader's lock */
void f_08808424(Cpu *c);   /* (archive): queued */
void f_08814320(Cpu *c);   /* (): the old portraits freed */
void f_089E0C24(Cpu *c);   /* (n): a texture freed */
void f_089E04EC(Cpu *c);   /* (size): a buffer made */

/* The loader's current record cleared for a new load. */
static void loader_record_clear_sel(void) {
    gaddr rec = 0x08E76088u + (uint32_t)*B(0x08E76084u) * 216;
    *B(rec + 202) = 0; *B(rec + 203) = 0; *H(rec + 208) = 0; *B(rec + 204) = 0;
}

/* The fighter whose portrait it is: in mode 3 the person's side; else by BATTLE +64 (1 player 2, 2 / 3
   the partners) or BATTLE +112's, the person's side when none. */
static gaddr portrait_fighter(void) {
    gaddr person = fighter_at((S8(GAME + 53) & 1) ? 0 : 1);
    if (S8(GAME + 114) == 3) return person;
    int32_t k = S8(BATTLE + 64);
    if (k >= 1 && k <= 3) return fighter_at((uint32_t)k);
    gaddr f = *W(BATTLE + 112);
    return f != 0 ? f : person;
}

/* (): the select screen's portrait buffers under the loader's lock: the old portraits and textures
   0x70 / 0x71 freed, three buffers made (0x400, 0x5400, 0x800) as the portrait list's pictures, tiles
   and palettes (noted too), the loader's record cleared, the portrait archive 0xC0 + character queued
   (0x13 as 0x11, 0x25 as 0x15), and slot 2's character loading. The character lives on the stack, as
   the PSP code keeps it. */
SFA_FUNC(08814384, select_portrait_buffers) {
    c->r[29] -= 0x20;
    gaddr kept = c->r[29] + 16;
    ARG(0) = 1; f_088D7EA0(c);
    f_08814320(c);
    uint32_t ch = (uint32_t)(int32_t)S8(portrait_fighter() + 338) & 0xFFFF;
    if (ch == 0x25) ch = 0x15;
    else if (ch == 0x13) ch = 0x11;
    *H(kept) = (uint16_t)ch;
    ARG(0) = 0x70; f_089E0C24(c);
    ARG(0) = 0x71; f_089E0C24(c);
    *W(PORTRAIT_STATE) = 2;
    uint32_t made[3];
    static const uint32_t SIZES[3] = { 0x400, 0x5400, 0x800 };
    for (int i = 0; i < 3; i++) { ARG(0) = SIZES[i]; f_089E04EC(c); made[i] = RESULT; }
    *W(slot_note_at(1)) = made[0]; *W(list_pictures_at(PORTRAIT_LIST)) = made[0];
    *W(slot_note_at(2)) = made[1]; *W(list_tiles_at(PORTRAIT_LIST)) = made[1];
    *W(slot_note_at(3)) = made[2]; *W(list_palettes_at(PORTRAIT_LIST)) = made[2];
    loader_record_clear_sel();
    ARG(0) = (uint32_t)*H(kept) + 0xC0; f_08808424(c);
    *H(slot_character_live_at(2)) = 0xFFFF;
    ARG(0) = 0; f_088D7EA0(c);
    c->r[29] += 0x20;
}

/* ---- leaving the select screen: for good, or on to the fight ---- */

#define FADE_GAME_SEL  0x08E75C44u   /* u16 */
#define FIGHT_SET      (0x092E5100u + 15)   /* u8: bit 7 once the fight is set */

void f_08805564(Cpu *c);   /* (n) */
void f_08821F9C(Cpu *c);   /* (n) */
void f_0880A39C(Cpu *c);   /* () */

static void select_timers_clear(gaddr o) {
    *H(o + 22) = 0; *H(o + 20) = 0; *H(o + 18) = 0; *H(o + 16) = 0;
    *H(o + 10) = 0; *H(o + 8) = 0; *H(o + 6) = 0; *H(o + 4) = 0;
}

/* (screen): leaving the select screen for good, unless +53: +2 = 6, its timers cleared, the fade
   0xFF, 0x08805564 (2), 0x08821F9C, 0x0880A39C and the portraits freed. */
SFA_FUNC(0882B824, select_quit) {
    gaddr o = ARG(0);
    if (S8(o + 53) != 0) return;
    *H(o + 2) = 6;
    select_timers_clear(o);
    *H(FADE_GAME_SEL) = 0xFF;
    ARG(0) = 2; f_08805564(c);
    f_08821F9C(c);
    f_0880A39C(c);
    f_08814320(c);
}

/* (screen): on to the fight once it is set: 0x08821F9C (0x80), its timers cleared, +43 = +54 = 1, +72
   -1, the four fighters hidden and the portraits freed. */
SFA_FUNC(088280A0, select_to_fight) {
    gaddr o = ARG(0);
    if (!(*B(FIGHT_SET) & 0x80)) return;
    ARG(0) = 0x80; f_08821F9C(c);
    select_timers_clear(o);
    *B(o + 54) = 1; *B(o + 43) = 1;
    *B(o + 72) = 0xFF;
    for (uint32_t side = 0; side < 4; side++) *B(fighter_at(side) + 1) = 0;
    ARG(0) = fighter_at(3); f_08814320(c);
}

/* ---- the select screen's background ---- */

#define BG_LIST        40            /* the background's sprite list */
#define BG_SLOT_LIST   10
#define BG_ARCHIVE     (0x08A03140u + 76)
#define BG_TILES_KEPT  0x08A056D4u   /* +4 x list */
#define BG_PALETTES    (0x092DF980u + 0x800)
#define PALETTES_DIRTY_S 0x092E0980u

void f_088054F0(Cpu *c);   /* (n): a frame waited */
void f_088075F8(Cpu *c);   /* (archive, 0, 0): loaded */
void f_089E11C8(Cpu *c);   /* (to, from, count): colours copied */
void f_089E1234(Cpu *c);   /* (texture, size): made */

/* (): the select screen's background under the loader's lock: the screen's textures freed, the
   background list's tile set put back and a buffer for its palettes made once, texture 0x18, list 10's
   pictures, tiles and palettes put back, the loader's record cleared, the background's archive loaded
   (waiting a frame at a time until it is in), the three slots loading, and 256 colours from the buffer
   into the palettes (marked changed). It waits, so the frame and the caller's return address stay. */
SFA_FUNC(08813D04, select_background_load) {
    uint32_t back = c->r[31];
    ARG(0) = 1; f_088D7EA0(c);
    ARG(0) = 0; f_088139CC(c);
    *W(list_tile_sets_at(BG_LIST)) = *W(list_tiles_kept_at(BG_LIST));
    if (*W(list_palettes_kept_at(BG_LIST)) == 0) { ARG(0) = 0x1400; f_089E04EC(c); *W(list_palettes_kept_at(BG_LIST)) = RESULT; }
    ARG(0) = 0x18; ARG(1) = 0x40; f_089E1234(c);
    *W(list_palettes_at(BG_SLOT_LIST)) = *W(list_palettes_kept_at(BG_SLOT_LIST));
    loader_record_clear_sel();
    *W(list_pictures_at(BG_SLOT_LIST)) = *W(list_pictures_kept_at(BG_SLOT_LIST));
    *W(list_tiles_at(BG_SLOT_LIST)) = *W(BG_TILES_KEPT + 4 * BG_SLOT_LIST);
    ARG(0) = *W(BG_ARCHIVE); ARG(1) = 0; ARG(2) = 0; f_088075F8(c);
    while (*B(0x08E76068u + 4) == 0) { ARG(0) = 1; f_088054F0(c); }
    for (uint32_t slot = 0; slot < 3; slot++) *H(slot_character_live_at(2 - slot)) = 0xFFFF;
    ARG(0) = BG_PALETTES; ARG(1) = *W(list_palettes_kept_at(BG_LIST)); ARG(2) = 0x100; f_089E11C8(c);
    *W(PALETTES_DIRTY_S) = 1;
    ARG(0) = 0; f_088D7EA0(c);
    c->r[31] = back;
}

/* ---- leaving the select screen ---- */

#define SELECT_ARCHIVE (0x08A03140u + 16)

void f_08814134(Cpu *c);   /* (): slot 8 put back */

/* (): leaving the select screen under the loader's lock: slot 8 put back, the loader's record cleared,
   the screen's archive loaded (waiting a frame at a time until it is in), and slot 2 loading. It
   waits, so the frame and the caller's return address stay. */
SFA_FUNC(08814260, select_leave) {
    uint32_t back = c->r[31];
    ARG(0) = 1; f_088D7EA0(c);
    f_08814134(c);
    loader_record_clear_sel();
    ARG(0) = *W(SELECT_ARCHIVE); ARG(1) = 0; ARG(2) = 0; f_088075F8(c);
    while (*B(0x08E76068u + 4) == 0) { ARG(0) = 1; f_088054F0(c); }
    *H(slot_character_live_at(2)) = 0xFFFF;
    ARG(0) = 0; f_088D7EA0(c);
    c->r[31] = back;
}

/* ---- the slots' and the select screen's textures freed ---- */

/* (): the slots' textures 0x60 - 0x62 freed where their notes say they are held: the notes and the
   lists that point at them cleared (list 30's pictures, 31's tiles, 32's palettes, as the PSP code
   clears them) and the slot's tile set. */
SFA_FUNC(0881369C, free_textures_60_62) {
    const gaddr lists[3] = { list_pictures_at(30), list_tiles_at(31), list_palettes_at(32) };
    for (uint32_t k = 0; k < 3; k++) {
        if (*W(slot_list_note_at(k)) == 0) continue;
        *W(lists[k]) = 0;
        *W(slot_list_note_at(k)) = 0;
        ARG(0) = SLOT_PICTURE_TEXTURE + k; f_089E0C24(c);
        *W(list_tile_sets_at(30 + k)) = 0;
    }
}

/* (): the select screen's textures freed: the grid's 0xA0 - 0xC3 and 0x90 - 0x93 (their set cleared),
   and the screen's own 0xD0 - 0xDA unless already freed; both marked freed. */
SFA_FUNC(08813770, free_select_textures) {
    *H(SELECT_FREED) = 0x8080;
    textures_free(c, 0xA0, 0x24);
    textures_free(c, 0x90, 4);
    *W(list_tile_sets_at(4)) = 0;
    if (*H(SELECT_KEPT) != 0x8080) { textures_free(c, 0xD0, 0xB); *H(SELECT_KEPT) = 0x8080; }
}

/* ---- the big portrait's buffers (list 29) and the portrait's (list 13) ---- */

#define BIG_PORTRAIT_LIST 29

void f_089E0540(Cpu *c);   /* (buffer): freed */
void f_0880AEA8(Cpu *c);   /* (set, colours, 0, slot, count) */

/* (): the buffers held for the big portrait's and the portrait's lists freed, and the lists cleared. */
SFA_FUNC(08814574, free_slots_29_13) {
    static const uint8_t NOTES[6] = { 4, 5, 6, 1, 2, 3 };
    const gaddr lists[6] = { list_pictures_at(BIG_PORTRAIT_LIST), list_tiles_at(BIG_PORTRAIT_LIST), list_palettes_at(BIG_PORTRAIT_LIST),
                             list_pictures_at(PORTRAIT_LIST), list_tiles_at(PORTRAIT_LIST), list_palettes_at(PORTRAIT_LIST) };
    for (int k = 0; k < 6; k++) {
        uint32_t p = *W(slot_note_at(NOTES[k]));
        if (p == 0) continue;
        ARG(0) = p; f_089E0540(c);
        *W(lists[k]) = 0;
        *W(slot_note_at(NOTES[k])) = 0;
    }
}

/* (): under the loader's lock, unless the big portrait has its pictures: buffers made for its
   pictures, tiles and palettes (0x4400, 0x2F400, 0x400, noted), the loader's record cleared and its
   archive 0x10 queued; then its 0x1D palettes into slot 0. */
SFA_FUNC(08814670, alloc_slot_29) {
    ARG(0) = 1; f_088D7EA0(c);
    if (*W(list_pictures_at(BIG_PORTRAIT_LIST)) == 0) {
        static const uint32_t SIZES[3] = { 0x4400, 0x2F400, 0x400 };
        uint32_t made[3];
        for (int i = 0; i < 3; i++) { ARG(0) = SIZES[i]; f_089E04EC(c); made[i] = RESULT; }
        *W(slot_note_at(4)) = made[0]; *W(list_pictures_at(BIG_PORTRAIT_LIST)) = made[0];
        *W(slot_note_at(5)) = made[1]; *W(list_tiles_at(BIG_PORTRAIT_LIST)) = made[1];
        *W(slot_note_at(6)) = made[2]; *W(list_palettes_at(BIG_PORTRAIT_LIST)) = made[2];
        loader_record_clear_sel();
        ARG(0) = 0x10; f_08808424(c);
    }
    ARG(0) = 1; ARG(1) = *W(list_palettes_at(BIG_PORTRAIT_LIST)); ARG(2) = 0; ARG(3) = 0; c->r[8] = 0x1D; f_0880AEA8(c);
    ARG(0) = 0; f_088D7EA0(c);
}

/* ---- the select screen's chosen fighter's portrait ---- */

#define CHOSEN_LIST    21            /* the chosen fighter's portrait list */
#define STAGE_COLOURS_SEL 0x0932DE00u   /* 128 bytes by BATTLE +102 */
#define CHOSEN_COLOURS 0x0932E080u   /* 256 bytes by colour */
#define FIGHTER_LIST_SEL 26          /* the fighter's own pictures' list */
#define FIGHTER_ARCHIVES (0x08A03140u + 960)   /* by character */

void f_088D5E44(Cpu *c);   /* (): 1 in a network battle */

/* (character, colour): the select screen's chosen fighter's portrait: textures 0x70 / 0x71 freed;
   unless the character is -1, its list's pictures, tiles and palettes put back, the loader's record
   cleared, the portrait archive 0x90 + character queued (0x13 as 0x11, 0x25 as 0x15), and the stage's
   64 colours and the colour's 128 into the palettes (marked changed). */
SFA_FUNC(08813AC4, select_portrait) {
    int32_t ch = (int32_t)ARG(0);
    uint32_t colour = ARG(1);
    ARG(0) = 0x70; f_089E0C24(c);
    ARG(0) = 0x71; f_089E0C24(c);
    if (ch == -1) return;
    *W(list_pictures_at(CHOSEN_LIST)) = *W(list_pictures_kept_at(CHOSEN_LIST));
    *W(list_tiles_at(CHOSEN_LIST)) = *W(BG_TILES_KEPT + 4 * CHOSEN_LIST);
    *W(list_palettes_at(CHOSEN_LIST)) = *W(list_palettes_kept_at(CHOSEN_LIST));
    if (ch == 0x13) ch = 0x11;
    else if (ch == 0x25) ch = 0x15;
    loader_record_clear_sel();
    ARG(0) = (uint32_t)ch + 0x90; f_08808424(c);
    ARG(0) = 0x092DF980u + 0x600; ARG(1) = STAGE_COLOURS_SEL + ((uint32_t)(int32_t)S16(BATTLE + 102) << 7); ARG(2) = 0x40; f_089E11C8(c);
    ARG(0) = 0x092DF980u + 0x680; ARG(1) = CHOSEN_COLOURS + (colour << 8); ARG(2) = 0x80; f_089E11C8(c);
    *W(PALETTES_DIRTY_S) = 1;
}

/* (screen): the chosen fighter's portrait cleared, BATTLE +82 = 2, the next step, +43 and its timers
   cleared. */
SFA_FUNC(08895B6C, select_portrait_clear) {
    gaddr o = ARG(0);
    ARG(0) = 0xFFFFFFFFu; ARG(1) = 0; f_08813AC4(c);
    *B(BATTLE + 82) = 2;
    *H(o + 6) = (uint16_t)(*H(o + 6) + 1);
    *B(o + 43) = 0;
    *H(o + 22) = 0; *H(o + 20) = 0; *H(o + 18) = 0; *H(o + 10) = 0; *H(o + 8) = 0;
}

/* (wait): outside a network battle, leaving the select screen for the person's fighter's own pictures:
   textures 0x70 / 0x71 freed, the portrait state 1, its list's pictures and tiles put back, the
   loader's record cleared, the fighter's archive loaded and, with `wait`, a frame at a time until it is
   in. BATTLE +151 cleared either way. It may wait, so the frame and the caller's return address
   stay. */
SFA_FUNC(08814D94, select_leave_for_fighter) {
    uint32_t wait = ARG(0);
    uint32_t back = c->r[31];
    f_088D5E44(c);
    if (RESULT == 0) {
        gaddr f = fighter_at((S8(GAME + 57) & 1) ? 0 : 1);
        ARG(0) = 0x70; f_089E0C24(c);
        ARG(0) = 0x71; f_089E0C24(c);
        *W(PORTRAIT_STATE) = 1;
        *W(list_pictures_at(FIGHTER_LIST_SEL)) = *W(list_pictures_kept_at(FIGHTER_LIST_SEL));
        *W(list_tiles_at(FIGHTER_LIST_SEL)) = *W(BG_TILES_KEPT + 4 * FIGHTER_LIST_SEL);
        loader_record_clear_sel();
        ARG(0) = *W(FIGHTER_ARCHIVES + ((uint32_t)(int32_t)S8(f + 338) << 2)); ARG(1) = 0; ARG(2) = 0; f_088075F8(c);
        if (wait != 0) while (*B(0x08E76068u + 4) == 0) { ARG(0) = 1; f_088054F0(c); }
    }
    ARG(0) = BATTLE;
    *B(BATTLE + 151) = 0;
    c->r[31] = back;
}

/* ---- slot 8 put back ---- */

#define SLOT8_LIST     8
#define SLOT11_LIST    11
#define SLOT8_FREED    0x08E75C54u   /* u16: its textures 0xE0 - 0xE5 made */
#define SLOT8_ARCHIVE  (0x08A03140u + 92)

/* (): when lists 8 and 11 are all empty: put back from their kept copies (8's pictures, tiles and
   palettes, 11's pictures and tiles); textures 0xE0 - 0xE5 freed if made (then marked); the loader's
   record cleared and the archive loaded. */
SFA_FUNC(08814134, select_slot_8_back) {
    if (*W(list_pictures_at(SLOT8_LIST)) != 0 || *W(list_tiles_at(SLOT8_LIST)) != 0 || *W(list_palettes_at(SLOT8_LIST)) != 0
        || *W(list_pictures_at(SLOT11_LIST)) != 0 || *W(list_tiles_at(SLOT11_LIST)) != 0) return;
    *W(list_pictures_at(SLOT8_LIST)) = *W(list_pictures_kept_at(SLOT8_LIST));
    *W(list_palettes_at(SLOT8_LIST)) = *W(list_palettes_kept_at(SLOT8_LIST));
    *W(list_tiles_at(SLOT8_LIST)) = *W(BG_TILES_KEPT + 4 * SLOT8_LIST);
    *W(list_pictures_at(SLOT11_LIST)) = *W(list_pictures_kept_at(SLOT11_LIST));
    *W(list_tiles_at(SLOT11_LIST)) = *W(BG_TILES_KEPT + 4 * SLOT11_LIST);
    if (*H(SLOT8_FREED) != 0) textures_free(c, 0xE0, 6);
    *H(SLOT8_FREED) = 1;
    loader_record_clear_sel();
    ARG(0) = *W(SLOT8_ARCHIVE); ARG(1) = 0; ARG(2) = 0; f_088075F8(c);
}

/* ---- list 18's pictures, a list's buffers freed, the VS screen's stage background ---- */

#define LIST_18        0x12
#define LIST_18_ARCHIVE (0x08A03140u + 88)
#define STAGE_ARCHIVES (0x08A03140u + 192)   /* by stage */
#define STAGE_SHOWN    0x092E89F8u   /* u16 */
#define STAGE_WIDE     0x08A05158u   /* u8 by stage: list 4 takes the wide tile set */
#define WIDE_TILES     0x08A051B4u   /* the wide tile set; +4 the stage's flag */
#define STAGE_BYTES    0x08A051BCu   /* u8 by stage */
#define STAGE_BYTE_AT  (0x08A053CCu + 4)
#define STAGE_LIST     15

void f_089E157C(Cpu *c);   /* (set): freed */

/* Waits a frame at a time until the loader is done. */
static void loader_wait(Cpu *c) { while (*B(0x08E76068u + 4) == 0) { ARG(0) = 1; f_088054F0(c); } }

/* (): under the loader's lock, unless list 18 already has its pictures: textures 0xE0 - 0xE5 freed if
   made (then marked), the loader's record cleared, three buffers made as list 18's pictures, tiles and
   palettes (noted), the record cleared again, its tile set put back, its archive loaded and waited for.
   It waits, so the frame and the caller's return address stay. */
SFA_FUNC(08814ED8, select_list18_load) {
    uint32_t back = c->r[31];
    ARG(0) = 1; f_088D7EA0(c);
    if (*W(list_pictures_at(LIST_18)) == 0) {
        if (*H(SLOT8_FREED) != 0) textures_free(c, 0xE0, 6);
        *H(SLOT8_FREED) = 1;
        loader_record_clear_sel();
        static const uint32_t SIZES[3] = { 0x2000, 0x16C00, 0x800 };
        uint32_t made[3];
        for (int i = 0; i < 3; i++) { ARG(0) = SIZES[i]; f_089E04EC(c); made[i] = RESULT; }
        *W(slot_note_at(7)) = made[0]; *W(list_pictures_at(LIST_18)) = made[0];
        *W(slot_note_at(8)) = made[1]; *W(list_tiles_at(LIST_18)) = made[1];
        *W(slot_note_at(9)) = made[2]; *W(list_palettes_at(LIST_18)) = made[2];
        loader_record_clear_sel();
        *W(list_tile_sets_at(LIST_18)) = *W(list_tiles_kept_at(LIST_18));
        ARG(0) = *W(LIST_18_ARCHIVE); ARG(1) = 0; ARG(2) = 0; f_088075F8(c);
        loader_wait(c);
    }
    ARG(0) = 0; f_088D7EA0(c);
    c->r[31] = back;
}

/* The three buffers noted from `note` freed and taken off list `list`. */
static void free_noted(Cpu *c, uint32_t list, uint32_t note) {
    const gaddr lists[3] = { list_pictures_at(list), list_tiles_at(list), list_palettes_at(list) };
    const uint32_t bufs[3] = { *W(slot_note_at(note)), *W(slot_note_at(note + 1)), *W(slot_note_at(note + 2)) };
    for (uint32_t n = 0; n < 3; n++) {
        if (bufs[n] == 0) continue;
        ARG(0) = bufs[n]; f_089E0540(c);
        *W(lists[n]) = 0;
        *W(slot_note_at(note + n)) = 0;
    }
}

/* (list): its buffers freed: lists 13 and 18 the ones the select screen made (18 also textures 0x30 -
   0x34), any other its tile set. */
SFA_FUNC(08812DDC, list_free) {
    uint32_t list = ARG(0);
    if (list == PORTRAIT_LIST) free_noted(c, list, 1);
    else if (list == LIST_18) { free_noted(c, list, 7); textures_free(c, 0x30, 5); }
    else if (*W(list_tile_sets_at(list)) != 0) { ARG(0) = *W(list_tile_sets_at(list)); f_089E157C(c); *W(list_tile_sets_at(list)) = 0; }
}

/* (stage, wait): the VS screen's stage background under the loader's lock, unless it is already shown:
   the stage kept, the select screen's textures freed, list 4 (the wide tile set for wide stages) and
   the stage list's pictures, tiles and palettes put back, the stage's bytes kept, the loader's record
   cleared, the screen's pieces, the stage's archive loaded; with `wait`, waited for, its six palettes
   into slot 0x38 and marked shown. It may wait, so the frame and the caller's return address stay. */
SFA_FUNC(08813818, vs_stage_load) {
    uint32_t stage = ARG(0), wait = ARG(1);
    uint32_t back = c->r[31];
    ARG(0) = 1; f_088D7EA0(c);
    uint32_t shown = *H(SELECT_FREED);
    if (shown != stage) {
        *H(STAGE_SHOWN) = (uint16_t)stage;
        ARG(0) = shown; f_08813770(c);
        uint32_t wide = *B(STAGE_WIDE + stage);
        if (wide != 0) *W(list_tile_sets_at(4)) = WIDE_TILES;
        *W(list_palettes_at(STAGE_LIST)) = *W(list_palettes_kept_at(STAGE_LIST));
        *W(WIDE_TILES + 4) = wide;
        *W(STAGE_BYTE_AT) = *B(STAGE_BYTES + stage);
        loader_record_clear_sel();
        *W(list_pictures_at(4)) = *W(list_pictures_kept_at(4));
        *W(list_pictures_at(STAGE_LIST)) = *W(list_pictures_kept_at(STAGE_LIST));
        *W(list_tiles_at(STAGE_LIST)) = *W(BG_TILES_KEPT + 4 * STAGE_LIST);
        *W(SLOT_NOTES) = 0x092E8A00u;
        ARG(0) = *W(STAGE_ARCHIVES + (stage << 2)); ARG(1) = 0; ARG(2) = 0; f_088075F8(c);
        if (wait != 0) {
            loader_wait(c);
            ARG(0) = 1; ARG(1) = *W(list_palettes_kept_at(STAGE_LIST)); ARG(2) = 0; ARG(3) = 0x38; c->r[8] = 6; f_0880AEA8(c);
            *H(SELECT_FREED) = *H(STAGE_SHOWN);
        }
    }
    ARG(0) = 0; f_088D7EA0(c);
    c->r[31] = back;
}

/* ---- the portraits freed ---- */

#define PORTRAIT_TEXTURES (0x08A05070u + 4)   /* u32: how many portrait textures from 0x70 */

/* (): the portrait list's buffers freed and its textures 0x70 on. */
SFA_FUNC(08814320, select_portraits_free) {
    ARG(0) = PORTRAIT_LIST; f_08812DDC(c);
    for (uint32_t n = 0; n < *W(PORTRAIT_TEXTURES); n++) { ARG(0) = 0x70 + n; f_089E0C24(c); }
}

/* ---- after a pick, back to the start, the common lists ---- */

#define COMMON_ARCHIVE_A 0
#define COMMON_ARCHIVE_B 3
#define COMMON_ARCHIVE_C 0x1C

void f_08821F58(Cpu *c);   /* (n, on) */
void f_0888D5B0(Cpu *c);   /* (n) */
void f_0881CE4C(Cpu *c);   /* (stage, 0) */
void f_08892018(Cpu *c);   /* () */
void f_08813F44(Cpu *c);   /* (): the fight's common pictures */

/* (screen, battle): after a pick: on a step, +43 = 1, +72 = -1, the battle's +37 = 1, 0x08821F58
   (-1, 1); with the battle's +105 set 0x0888D5B0 with it and 0x0881CE4C (the stage, 0); the next
   portrait's buffers, archive 4 queued, the screen's timers and the battle's +15 / +81 cleared,
   0x08892018. The portrait's buffers wait, so the frame and the caller's return address stay. */
SFA_FUNC(0882B260, select_after_pick) {
    gaddr o = ARG(0), b = ARG(1);
    uint32_t back = c->r[31];
    *H(o + 4) = (uint16_t)(*H(o + 4) + 1);
    *B(o + 43) = 1;
    *B(o + 72) = 0xFF;
    *B(b + 37) = 1;
    ARG(0) = 0xFFFFFFFFu; ARG(1) = 1; f_08821F58(c);
    int32_t k = S8(b + 105);
    if (k != 0) {
        ARG(0) = (uint32_t)k; f_0888D5B0(c);
        ARG(0) = (uint32_t)(int32_t)S16(b + 102); ARG(1) = 0; f_0881CE4C(c);
    }
    f_08814384(c);
    ARG(0) = 4; f_08808424(c);
    *H(o + 22) = 0; *H(o + 20) = 0; *H(o + 18) = 0; *H(o + 10) = 0; *H(o + 8) = 0; *H(o + 6) = 0;
    *B(b + 81) = 0;
    *B(b + 15) = 0;
    f_08892018(c);
    c->r[31] = back;
}

/* (): the select screen's common lists under the loader's lock: lists 5, 6, 16 and 28's pictures,
   tiles and palettes put back from their kept copies, archives 0, 3 and 0x1C queued and the fight's
   common pictures. */
SFA_FUNC(08813E70, select_common_load) {
    ARG(0) = 1; f_088D7EA0(c);
    static const uint32_t LISTS[4] = { 5, 6, 16, 28 };
    for (int n = 0; n < 4; n++) {
        uint32_t list = LISTS[n];
        *W(list_pictures_at(list)) = *W(list_pictures_kept_at(list));
        *W(list_tiles_at(list)) = *W(BG_TILES_KEPT + 4 * list);
        *W(list_palettes_at(list)) = *W(list_palettes_kept_at(list));
    }
    ARG(0) = COMMON_ARCHIVE_A; f_08808424(c);
    ARG(0) = COMMON_ARCHIVE_B; f_08808424(c);
    ARG(0) = COMMON_ARCHIVE_C; f_08808424(c);
    f_08813F44(c);
    ARG(0) = 0; f_088D7EA0(c);
}

/* (screen, battle): back to the select screen's start: with +137 clear on to step 4 (timers cleared,
   the battle's +15 = 1 and +55 cleared, both fighters marked CPU (+373), the next portrait's buffers);
   else step 3 (+2 = 3, all timers cleared, +43 = 1, +72 = -1, the battle's +56 / +81 cleared, +15 =
   -1, +37 = 1). Either way the four fighters' +1 cleared. */
SFA_FUNC(0882781C, select_back_to_start) {
    gaddr o = ARG(0), b = ARG(1);
    if (S8(o + 137) == 0) {
        *H(o + 4) = 4;
        *H(o + 22) = 0; *H(o + 20) = 0; *H(o + 18) = 0; *H(o + 10) = 0; *H(o + 8) = 0; *H(o + 6) = 0;
        *B(b + 15) = 1;
        *B(b + 55) = 0;
        *B(fighter_at(0) + 373) = 1; *B(fighter_at(1) + 373) = 1;
        ARG(0) = b; ARG(1) = o; ARG(2) = 1; ARG(3) = 4; f_08814384(c);
    } else {
        *H(o + 2) = 3;
        *H(b + 56) = 0;
        *B(b + 81) = 0;
        select_timers_clear(o);
        *B(o + 43) = 1;
        *B(o + 72) = 0xFF;
        *B(b + 15) = 0xFF;
        *B(b + 37) = 1;
    }
    for (int side = 3; side >= 0; side--) *B(fighter_at((uint32_t)side) + 1) = 0;
}

/* ---- the select screen's start and its twelve frames ---- */

#define SELECT_SEEN    0x08B02E70u   /* 0x13 bytes cleared at the start */
#define SELECT_FRAME_TYPES 0x08A24C04u   /* u8 by frame */
#define SELECT_FRAME_Y 0x08A24C10u   /* s16 by frame */
#define SELECT_FRAMES  12
#define NET_SELECT_FLAG 0x09525881u

void f_088CD7E4(Cpu *c);   /* (count, from, 0) */
void f_08822EAC(Cpu *c);   /* (list, type): an object made */
void f_08823338(Cpu *c);   /* (list, type): a piece made */
void f_0889DB48(Cpu *c);   /* (character, colour) */
void f_088969BC(Cpu *c);   /* (palette, slot, count) */

/* (): the select screen's start: GAME +2 counted on (and handed to slot 29's set-up), the screen's
   seen bytes cleared, its objects made (0x088CD7E4) and the network's select flag cleared. */
SFA_FUNC(088CC73C, select_screen_start) {
    uint16_t n = (uint16_t)(*H(GAME + 2) + 1);
    *H(GAME + 2) = n;
    ARG(1) = n; f_08814670(c);
    for (uint32_t i = 0; i < 0x13; i++) *B(SELECT_SEEN + i) = 0;
    ARG(0) = 0x13; ARG(1) = SELECT_SEEN + 0x13; ARG(2) = 0; f_088CD7E4(c);
    *B(NET_SELECT_FLAG) = 0;
}

/* (-, fighter): with 12 objects free: the twelve list-0xD frames (their types and heights from the
   tables, the last made first), the first pointing at the fighter whose turn it is (as for the
   portrait); then that fighter's (or the given one's when none were made) colour palettes, 4 stage
   palettes into slot 0x1B, a list-4 type-0 piece (+98 / +104 cleared) and the fade 0xFF. */
SFA_FUNC(08881BEC, select_frames) {
    gaddr f = ARG(1);
    if (S8(0x095176F3u) > 0xB) {
        gaddr n = 0;
        for (int32_t i = SELECT_FRAMES - 1; i >= 0; i--) {
            ARG(0) = 0xD; ARG(1) = *B(SELECT_FRAME_TYPES + (uint32_t)i); f_08822EAC(c);
            n = RESULT;
            *H(n + 22) = *H(SELECT_FRAME_Y + 2 * (uint32_t)i);
        }
        f = *W(BATTLE + 112);
        if (f == 0) f = fighter_at(S8(GAME + 53) != 0 ? 0 : 1);
        *W(n + 88) = f;
    }
    ARG(0) = (uint32_t)(int32_t)S8(f + 338); ARG(1) = (uint32_t)(int32_t)S8(f + 376); f_0889DB48(c);
    ARG(0) = ((uint32_t)(int32_t)S16(BATTLE + 102) << 2) + 0x68D; ARG(1) = 0x1B; ARG(2) = 4; f_088969BC(c);
    ARG(0) = 4; ARG(1) = 0; f_08823338(c);
    gaddr n = RESULT;
    *H(n + 98) = 0;
    *W(n + 104) = 0;
    *H(FADE_GAME_SEL) = 0xFF;
}

#include "../guest_mem.h"

void f_08808424(Cpu *c);
void f_088139CC(Cpu *c);
void f_088D7EA0(Cpu *c);

/* The round reset: 0x088D7EA0 (1); unless 0x08E75C52 is 2, 0x088139CC (2), the camera and 0x092E5FF8
 * reset, the current voice's (0x08E76088 + 0xD8 * 0x08E76084) fields cleared and 0x08808424 (10);
 * then 0x088D7EA0 (0). */
SFA_FUNC(088148A4, round_reset) {
    frame_ra_in(c);
    ARG(0) = 1; call(c, f_088D7EA0, 0x088148B4u);
    ARG(1) = *H(0x08E75C52u);
    ARG(0) = 2;
    if (ARG(1) != ARG(0)) {
        ARG(0) = 2; call(c, f_088139CC, 0x088148D0u);
        ARG(0) = 0x092E88A0u;
        ARG(1) = 2;
        *H(ARG(0) + 90) = 0;
        *B(ARG(0) + 123) = (uint8_t)ARG(1);
        ARG(1) = 0x01400000u;
        *W(ARG(0) + 8) = ARG(1);
        ARG(0) = 0x092E5F78u;
        ARG(1) = *B(0x08E76084u);
        ARG(2) = 0x60;
        *H(ARG(0) + 128) = (uint16_t)ARG(2);
        ARG(0) = ARG(1) << 5;
        ARG(1) = ARG(0) - ARG(1);
        ARG(1) <<= 3;
        ARG(0) = ARG(1) - ARG(0);
        ARG(1) = 0x08E76088u;
        ARG(0) += ARG(1);
        *B(ARG(0) + 202) = 0;
        *B(ARG(0) + 203) = 0;
        *H(ARG(0) + 208) = 0;
        *B(ARG(0) + 204) = 0;
        ARG(0) = 0xA; call(c, f_08808424, 0x08814938u);
    }
    ARG(0) = 0; call(c, f_088D7EA0, 0x08814940u);
    frame_out(c);
}



void f_088054F0(Cpu *c);
void f_088075F8(Cpu *c);
void f_088D7EA0(Cpu *c);

/* (): 0x088D7EA0 (1); the current 0x08E76088 entry (216 bytes each, by 0x08E76084) cleared at
 * +202..+208, the three +132 words copied from 0x08A0562C/0x08A056D4/0x08A0577C, 0x088075F8
 * (0x08A03184 word, 0, 0); then 0x088054F0 (1) until 0x08E7606C is set, and 0x088D7EA0 (0). */
SFA_FUNC(08815074, wait_load_entry) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 1; call(c, f_088D7EA0, 0x08815088u);
    ARG(0) = *B(0x08E76084u);
    ARG(1) = ARG(0) << 5;
    ARG(0) = ARG(1) - ARG(0);
    ARG(0) <<= 3;
    ARG(0) -= ARG(1);
    ARG(1) = 0x08E76088u;
    ARG(0) += ARG(1);
    *B(ARG(0) + 202) = 0;
    *B(ARG(0) + 203) = 0;
    *H(ARG(0) + 208) = 0;
    ARG(1) = 0x08A03140u;
    *B(ARG(0) + 204) = 0;
    ARG(0) = *W(ARG(1) + 68);
    ARG(1) = *W(0x08A0562Cu + 132);
    ARG(2) = 0x08E75AD8u;
    *W(ARG(2) + 132) = ARG(1);
    ARG(1) = *W(0x08A056D4u + 132);
    ARG(2) = 0x092D9D40u;
    *W(ARG(2) + 132) = ARG(1);
    ARG(1) = *W(0x08A0577Cu + 132);
    ARG(2) = 0x092D9E00u;
    *W(ARG(2) + 132) = ARG(1);
    ARG(1) = 0;
    ARG(2) = 0; call(c, f_088075F8, 0x0881511Cu);
    c->r[16] = 0x08E76068u;
    ARG(0) = *B(c->r[16] + 4);
    while (ARG(0) == 0) {
        ARG(0) = 1; call(c, f_088054F0, 0x08815138u);
        ARG(0) = *B(c->r[16] + 4);
    }
    ARG(0) = 0; call(c, f_088D7EA0, 0x0881514Cu);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_088054F0(Cpu *c);
void f_088075F8(Cpu *c);
void f_0880AEA8(Cpu *c);
void f_088D7EA0(Cpu *c);
void f_089E04EC(Cpu *c);

/* (): 0x088D7EA0 (1); the first time (0x08E75B4C clear) three 0x089E04EC buffers (0x4400, 0x2F400,
 * 0x400) hung on 0x08A055EC.. and the three +116 slots, the current 0x08E76088 entry cleared and
 * 0x088075F8 (0x08A03180 word, 0, 0) with 0x088054F0 (1) until 0x08E7606C is set; then 0x0880AEA8
 * (1, 0x092D9E74 word, 0, 0, 0x1D) and 0x088D7EA0 (0). */
SFA_FUNC(08814770, load_buffers_once) {
    c->r[29] -= 0x40;
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 36) = c->r[17];
    *W(c->r[29] + 40) = c->r[18];
    *W(c->r[29] + 44) = c->r[19];
    *W(c->r[29] + 48) = c->r[31];
    ARG(0) = 1; call(c, f_088D7EA0, 0x08814790u);
    c->r[16] = 0x08E75AD8u;
    ARG(0) = *W(c->r[16] + 116);
    c->r[17] = 0x092D9E00u;
    if (ARG(0) == 0) {
        ARG(0) = 0x4400; call(c, f_089E04EC, 0x088147B0u);
        c->r[18] = RESULT;
        ARG(0) = 0x2F400; call(c, f_089E04EC, 0x088147C0u);
        c->r[19] = RESULT;
        ARG(0) = 0x400; call(c, f_089E04EC, 0x088147CCu);
        ARG(0) = 0x08A055DCu;
        *W(ARG(0) + 16) = c->r[18];
        *W(c->r[16] + 116) = c->r[18];
        *W(ARG(0) + 20) = c->r[19];
        ARG(1) = 0x092D9D40u;
        *W(ARG(1) + 116) = c->r[19];
        ARG(1) = *B(0x08E76084u);
        *W(ARG(0) + 24) = RESULT;
        ARG(0) = ARG(1) << 5;
        ARG(1) = ARG(0) - ARG(1);
        ARG(1) <<= 3;
        ARG(0) = ARG(1) - ARG(0);
        ARG(1) = 0x08E76088u;
        *W(c->r[17] + 116) = RESULT;
        ARG(0) += ARG(1);
        *B(ARG(0) + 202) = 0;
        *B(ARG(0) + 203) = 0;
        *H(ARG(0) + 208) = 0;
        ARG(1) = 0x08A03140u;
        *B(ARG(0) + 204) = 0;
        ARG(0) = *W(ARG(1) + 64);
        ARG(1) = 0;
        ARG(2) = 0; call(c, f_088075F8, 0x08814840u);
        c->r[16] = 0x08E76068u;
        ARG(0) = *B(c->r[16] + 4);
        while (ARG(0) == 0) {
            ARG(0) = 1; call(c, f_088054F0, 0x0881485Cu);
            ARG(0) = *B(c->r[16] + 4);
        }
    }
    ARG(1) = *W(c->r[17] + 116);
    ARG(0) = 1;
    ARG(2) = 0;
    ARG(3) = 0;
    c->r[8] = 0x1D; call(c, f_0880AEA8, 0x08814880u);
    ARG(0) = 0; call(c, f_088D7EA0, 0x08814888u);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[19] = *W(c->r[29] + 44);
    c->r[31] = *W(c->r[29] + 48);
    c->r[29] += 0x40;
}



void f_0882B9BC(Cpu *c);
void f_0882BB68(Cpu *c);
void f_088D5E44(Cpu *c);
void f_0882B8EC(Cpu *c); void f_0882BB68(Cpu *c);

/* (game, a1): 0 while 0x088D5E44 says so, else whether a pad pressed one of mask. */
static void pressed_mask(Cpu *c, uint32_t mask, uint32_t b1, uint32_t b2) {
    gaddr g = ARG(0); uint32_t a1 = ARG(1);
    uint32_t s0 = c->r[16], s1 = c->r[17], s2 = c->r[18], ra = c->r[31];
    c->r[29] -= 0x20;
    gaddr sp = c->r[29];
    *W(sp + 16) = s0; *W(sp + 20) = s1;
    c->r[16] = a1; c->r[17] = g;
    *W(sp + 24) = s2; *W(sp + 28) = ra;
    c->r[18] = 0;
    c->r[31] = b1; f_088D5E44(c);
    ARG(2) = mask;
    if (RESULT == 0) {
        ARG(0) = g; ARG(1) = a1; c->r[31] = b2; f_0882BB68(c);
        c->r[18] = RESULT;
    }
    c->r[2] = c->r[18];
    c->r[16] = s0; c->r[17] = s1; c->r[18] = s2; c->r[31] = ra; c->r[29] += 0x20;
}

/* a menu button (0x83F0) */
SFA_FUNC(0882B8EC, menu_pressed) { pressed_mask(c, 0x83F0, 0x0882B910u, 0x0882B924u); }

/* button bit 15 (0x8000) */
SFA_FUNC(0882B894, pressed_8000) { pressed_mask(c, 0x8000, 0x0882B8B8u, 0x0882B8CCu); }

/* (game, a1): 0 while 0x088D5E44 says so; else the menu press for the game's pads (+57), or 0x0882B9BC
   without any. */
SFA_FUNC(0882B944, menu_pressed_any) {
    gaddr g = ARG(0); uint32_t a1 = ARG(1);
    uint32_t s0 = c->r[16], s1 = c->r[17], ra = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = s0; c->r[16] = a1;
    *W(c->r[29] + 20) = s1; *W(c->r[29] + 24) = ra;
    c->r[17] = g;
    f_088D5E44(c);
    if (RESULT != 0) c->r[2] = 0;
    else if (S8(g + 57) == 0) { ARG(0) = g; ARG(1) = a1; f_0882B9BC(c); }
    else { ARG(0) = g; ARG(1) = a1; f_0882B8EC(c); }
    c->r[16] = s0; c->r[17] = s1; c->r[31] = ra; c->r[29] += 0x20;
}

