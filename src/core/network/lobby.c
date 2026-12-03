/* The link play's lobby: its loop, the screens where the match's rules are set and shown, and the game
 * made ready once a match is agreed.
 *
 * The lobby's menu record is the network state (LOBBY): +0 its step, +2 a second step, +4 frames, +20 /
 * +24 its script and the place in it, +42 / +43 the room's kind and the link's role (2 or 4 while
 * waiting for the host), +44 1 for the one who made the room, +45 whether the role is 2 or 4, +46 / +47
 * the cursor and the page, +265 / +266 two of the room's settings. RULES holds the nine bytes the two
 * machines share.
 * Written by reading the translations; checked against them by the snapshot test.
 */
#include "../object/step.h"
#include "../frames.h"
#include "../guest_mem.h"
#include "../select/slot_tables.h"

#define GAME           0x08E75910u
#define BATTLE         0x092E1228u
#define LOBBY          0x09523980u
#define RULES          0x09523C00u   /* the nine bytes the two machines share */
#define SAVED_OPTIONS  0x08A058A0u
#define PADS           0x08E75BA0u   /* 44 bytes a pad */
#define LOBBY_LINES    0x08A3EA34u   /* u8 by 11 x page + line: the line is there */
#define CHOICE_TEXTS   0x08A3EA04u   /* u32 by +42 + +43 */
#define LEAVE_SCREEN   0x08A3EB14u
#define WAIT_SCREEN    0x08A3EB24u
#define ROOM_TEXT      0x08A3EB44u   /* the room's line of text, made here */
#define ROOM_FORMAT    0x08A0109Cu
#define LOBBY_TABLE    0x08B03F50u
#define SESSION_COUNTS 0x09523438u   /* s16 at +22 and +230 */
#define RULES_TITLE_4  0x08A01060u
#define RULES_TITLE    0x08A01074u
#define LOBBY_FRAME    0x088233ECu

void f_088D55F8(Cpu *c);   /* (n): the cursor's sound */
void f_088DD114(Cpu *c);   /* (): how many players answered */
void f_088DD124(Cpu *c); void f_08822EAC(Cpu *c); void f_088DD5D0(Cpu *c); void f_08823338(Cpu *c);
void f_0880A6CC(Cpu *c); void f_089F31AC(Cpu *c);
void f_088E3294(Cpu *c); void f_088E32F0(Cpu *c); void f_088E35B8(Cpu *c); void f_088E336C(Cpu *c);
void f_088E376C(Cpu *c); void f_088E348C(Cpu *c); void f_088E3604(Cpu *c); void f_088E32BC(Cpu *c);
void f_088E5DC8(Cpu *c); void f_088D6950(Cpu *c);
void f_088D5704(Cpu *c); void f_088E30FC(Cpu *c); void f_088E358C(Cpu *c); void f_08820C94(Cpu *c);
void f_08837690(Cpu *c); void f_08887AFC(Cpu *c); void f_088DDB78(Cpu *c); void f_088D6BC0(Cpu *c);
void f_088D7FF4(Cpu *c); void f_088E3FF0(Cpu *c); void f_088859C8(Cpu *c); void f_0880B6CC(Cpu *c);
void f_088054F0(Cpu *c);
void f_088D5D18(Cpu *c); void f_088D5ACC(Cpu *c); void f_088E516C(Cpu *c); void f_0887C6E4(Cpu *c);
void f_0883DA0C(Cpu *c); void f_0880B57C(Cpu *c); void f_08823304(Cpu *c); void f_08822934(Cpu *c);
void f_088DD8F4(Cpu *c); void f_088DC0E0(Cpu *c); void f_08812DDC(Cpu *c); void f_08805564(Cpu *c);
void f_0882134C(Cpu *c); void f_088A063C(Cpu *c); void f_088D5A54(Cpu *c); void f_08804A74(Cpu *c);
void f_08805614(Cpu *c); void f_088DC42C(Cpu *c); void f_08815374(Cpu *c);

static void menu_leave(gaddr o) {
    *W(o + 20) = LEAVE_SCREEN;
    *H(o + 24) = 0; *H(o + 2) = 0; *H(o) = 0;
    *B(o + 47) = 0;
}

static void script_on(gaddr o) {
    *H(o + 2) = 0;
    *H(o + 24) = (uint16_t)(*H(o + 24) + 1);
    *H(o) = 0;
    *B(o + 47) = 0;
}

/* The frames at +4 counted down; whether they have run out. */
static int wait_over(gaddr o) {
    int16_t left = (int16_t)(S16(o + 4) - 1);
    *H(o + 4) = (uint16_t)left;
    return left == 0;
}

/* Whether a room for two or three (+42 at 2 or 3) has two players or more. */
static int room_full(Cpu *c, gaddr o) {
    uint32_t kind = *B(o + 42);
    if (kind != 3 && kind != 2) return 0;
    f_088DD114(c);
    return (int32_t)RESULT >= 2;
}

/* ---- the loop ---- */

/* The lobby (it never returns): after the set-up, each frame the link's count (+55) goes up and the
   link is served; when it has something, or the link's +8 is set, the game's frame count goes up, +57
   / +58 are cleared and the lobby's step (its script at +20, by +24) runs with the drawing; then the
   frame's routines and its end. The steps read GAME, BATTLE and the lobby from s1, s0 and s2 as the
   PSP code leaves them, so those stay set and the frame stays. */
SFA_FUNC(088D8128, lobby_loop) {
    c->r[29] -= 0x20;
    c->r[16] = BATTLE; c->r[17] = GAME; c->r[18] = LOBBY;
    ARG(0) = LOBBY; ARG(1) = GAME; ARG(2) = BATTLE; f_088D5704(c);
    for (;;) {
        *B(LOBBY + 55) = (uint8_t)(*B(LOBBY + 55) + 1);
        ARG(0) = GAME; ARG(1) = *B(LOBBY + 55); f_088E30FC(c);
        f_088E358C(c);
        if (RESULT != 0 || *W(LOBBY + 8) != 0) {
            *B(GAME + 32) = (uint8_t)(*B(GAME + 32) + 1);
            *B(LOBBY + 58) = 0;
            *B(LOBBY + 57) = 0;
            f_08820C94(c);
            uint32_t step = *W(*W(LOBBY + 20) + ((uint32_t)*H(LOBBY + 24) << 2));
            ARG(0) = LOBBY; ARG(1) = step;
            rt_call_indirect(c, step);
            f_08837690(c);
            f_08887AFC(c);
            f_088DDB78(c);
        }
        ARG(0) = LOBBY; f_088D6BC0(c);
        ARG(0) = GAME; ARG(1) = BATTLE; f_088D7FF4(c);
        ARG(0) = BATTLE; f_088E3FF0(c);
        f_088859C8(c);
        f_0880B6CC(c);
        ARG(0) = 1; f_088054F0(c);
    }
}

/* ---- the rules ---- */

/* (i): the lobby table's byte i. */
SFA_FUNC(088E4988, lobby_table_byte) { RETURN((uint32_t)S8(LOBBY_TABLE + ARG(0))); }

/* (value, most, pads): a setting changed by the pads named in `pads` (a bit each): left takes one off
   and right adds one, each with the cursor's sound; below 0 it wraps to `most` and above `most` to 0.
   Gives the new value. */
SFA_FUNC(088DD734, setting_change) {
    int32_t value = (int32_t)ARG(0), most = (int32_t)ARG(1);
    uint32_t pads = ARG(2) & 0xFF, keys = 0;
    for (uint32_t i = 0; i < 3; i++)
        if ((pads >> i) & 1) keys |= *W(PADS + 44 * i + 12) | (*W(PADS + 44 * i + 20) & 0xF);
    if (keys & 2) { value--; ARG(0) = 2; f_088D55F8(c); }
    if (keys & 1) { value++; ARG(0) = 1; f_088D55F8(c); }
    if (value < 0) value = most;
    if (most < value) value = 0;
    RETURN((uint32_t)value);
}

/* The game's rules set from the saved options or to their first values, and copied to RULES. The
   lobby's +45 says whether its role is 2 or 4; with it set the game's +118 moves to +48 as 2. Last
   +265 / +266 become 1 / 0x18 when the room is full, else 0. */
static void rules_share(Cpu *c, int saved) {
    uint32_t role = *B(LOBBY + 43);
    *B(LOBBY + 45) = role == 2 || role == 4;
    if (saved) {
        *B(GAME + 73) = *B(SAVED_OPTIONS + 60); *B(GAME + 45) = *B(SAVED_OPTIONS + 60);
        *B(GAME + 47) = *B(SAVED_OPTIONS + 61);
        *B(GAME + 77) = *B(SAVED_OPTIONS + 62); *B(GAME + 76) = *B(SAVED_OPTIONS + 62);
        *B(GAME + 46) = *B(SAVED_OPTIONS + 64); *B(GAME + 116) = *B(SAVED_OPTIONS + 64);
        *B(GAME + 48) = *B(SAVED_OPTIONS + 67);
        *B(GAME + 118) = *B(SAVED_OPTIONS + 68);
        *B(GAME + 119) = *B(SAVED_OPTIONS + 69);
        *B(GAME + 156) = *B(SAVED_OPTIONS + 516);
        if (S8(GAME + 45) < 5) { *B(GAME + 73) = 5; *B(GAME + 45) = 5; }
    } else {
        *B(GAME + 45) = 5; *B(GAME + 73) = 5;
        *B(GAME + 47) = 2;
        *B(GAME + 77) = 1; *B(GAME + 76) = 1;
        *B(GAME + 46) = 1; *B(GAME + 116) = 1;
        *B(GAME + 48) = 0;
        *B(GAME + 118) = 2;
        *B(GAME + 119) = 1;
        *B(GAME + 156) = 0;
    }
    if (S8(GAME + 47) >= 3) *B(GAME + 47) = 2;
    if (*B(LOBBY + 45) != 0 && S8(GAME + 118) != 0) { *B(GAME + 48) = 2; *B(GAME + 118) = 0; }
    static const uint8_t FROM[9] = { 0, 45, 47, 76, 46, 48, 118, 119, 156 };
    *B(RULES) = *B(LOBBY + 45);
    for (uint32_t i = 1; i < 9; i++) *B(RULES + i) = *B(GAME + FROM[i]);
    int full = room_full(c, LOBBY);
    *B(LOBBY + 265) = (uint8_t)(full ? 1 : 0);
    *B(LOBBY + 266) = (uint8_t)(full ? 0x18 : 0);
}

/* The shared rules taken into the game and the room's size noted (+265 / +266 as above); the cursor at
   7 on the page after the room's; on a step. */
static void rules_take(Cpu *c, gaddr o) {
    *B(o + 46) = 7;
    *B(o + 47) = (uint8_t)((uint32_t)*B(o + 42) + *B(o + 43) + 1);
    *B(o + 45) = *B(RULES);
    *B(GAME + 73) = *B(RULES + 1); *B(GAME + 45) = *B(RULES + 1);
    *B(GAME + 47) = *B(RULES + 2);
    *B(GAME + 77) = *B(RULES + 3); *B(GAME + 76) = *B(RULES + 3);
    *B(GAME + 46) = *B(RULES + 4); *B(GAME + 116) = *B(RULES + 4);
    *B(GAME + 48) = *B(RULES + 5);
    *B(GAME + 118) = *B(RULES + 6);
    *B(GAME + 119) = *B(RULES + 7);
    *B(GAME + 156) = *B(RULES + 8);
    int full = room_full(c, o);
    *B(o + 265) = (uint8_t)(full ? 1 : 0);
    *B(o + 266) = (uint8_t)(full ? 0x18 : 0);
    *H(o) = (uint16_t)(*H(o) + 1);
}

/* The cursor (+46) kept off the lines LOBBY_LINES leaves out for the page (+47): it moves on the way it
   was going (`before` is where it was), wrapping at 0 and 10, until it reaches a line that is there.
   Gives the cursor's line. */
static int32_t cursor_settle(gaddr o, uint32_t *before) {
    int32_t page = S8(o + 47) * 11, cursor = S8(o + 46);
    if (*B(LOBBY_LINES + (uint32_t)(page + cursor)) != 0) return cursor;
    int32_t was = cursor;
    do {
        cursor += was < (int32_t)*before ? -1 : 1;
        *B(o + 46) = (uint8_t)cursor;
        cursor = S8(o + 46);
        if (cursor < 0) {
            if (*before == 0xA) { *B(o + 46) = 0; was = -1; } else { *B(o + 46) = 0xA; was = 0xB; }
            cursor = S8(o + 46);
        } else if (cursor > 0xA) {
            if (*before == 0) { *B(o + 46) = 0xA; was = 0xB; } else { *B(o + 46) = 0; was = -1; }
            cursor = S8(o + 46);
        }
        *before = (uint32_t)was;
        was = cursor;
    } while (*B(LOBBY_LINES + (uint32_t)(page + cursor)) == 0);
    return cursor;
}

/* A setting (s8 at `at`) changed by the first pad, 0 - `most`. */
static void change(Cpu *c, gaddr at, uint32_t most) {
    ARG(0) = (uint32_t)S8(at); ARG(1) = most; ARG(2) = 1; f_088DD734(c);
    *B(at) = (uint8_t)RESULT;
}

/* The pair of rules (the round count `first`, the time `second`) as one setting of ten values. */
static void change_pair(Cpu *c, int32_t both, gaddr second, gaddr first) {
    ARG(0) = (uint32_t)both; ARG(1) = 9; ARG(2) = 1; f_088DD734(c);
    int32_t got = (int32_t)RESULT;
    if (got == 0) { *B(second) = 0; *B(first) = 0; }
    else if (got < 3) { *B(second) = (uint8_t)got; *B(first) = 0; }
    else { *B(second) = 0; *B(first) = (uint8_t)(got - 2); }
    if (S8(second) != 0) *B(first) = 0;
    if (S8(first) != 0) *B(second) = 0;
}

/* The screen's 21 pieces (list 0x9C), or 19 without 4 and 5. */
static const uint8_t ROOM_PIECES[21] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19,
                                         0x1E, 0x1F, 0x21, 0x22, 0x23, 0x24 };
static void room_pieces(Cpu *c, int all) {
    for (uint32_t i = 0; i < 21; i++) {
        if (!all && (ROOM_PIECES[i] == 4 || ROOM_PIECES[i] == 5)) continue;
        ARG(0) = 0x9C; ARG(1) = ROOM_PIECES[i]; f_08822EAC(c);
    }
}

static void title(Cpu *c, gaddr text, uint32_t x, uint32_t y, uint32_t look) {
    ARG(0) = text; ARG(1) = 2; ARG(2) = x; ARG(3) = y; ARG(4) = look; f_0880A6CC(c);
}

/* (lobby): the rules screen. The one who made the room (+44 at 1) with the role 2 or 4 sets the rules,
   by the step: 0 takes them from the saved options (cursor at 7); 1 makes the screen's 21 pieces and
   0x1E frames; 2 waits; 3 is the menu of 11 lines: the cursor moves (skipping the lines left out for
   the page) and the line under it changes its rule with left and right: 0 - 3, 5, 6 simple settings;
   4 the pair at +5 / +6 as one setting of ten values (or +5 alone with the first rule set); 7 puts the
   first values back and 8 goes on, both on the button; 9 and 10 +265 / +266; back sets step 0x14.
   4 and 0x14 clear the page and go on; 5 the script goes on; 0x15 on; 0x16 the script goes back with
   the menu before made again. Anyone else has the rules from the saved options at once and the script
   goes on (step 0x64 leaves instead). Then the screen's title. */
SFA_FUNC(088D88FC, lobby_rules_screen) {
    gaddr o = ARG(0);
    uint32_t step = *H(o);
    int sets = *B(o + 44) == 1 && (*B(LOBBY + 43) == 2 || *B(LOBBY + 43) == 4);
    if (!sets) {
        if (step == 0x64) menu_leave(o);
        else {
            rules_share(c, 1);
            *H(o + 24) = (uint16_t)(*H(o + 24) + 1);
            *H(o + 2) = 0; *H(o) = 0;
            *B(o + 47) = 0;
        }
        title(c, *W(CHOICE_TEXTS + (((uint32_t)*B(o + 42) + *B(o + 43)) << 2)), 0x30, 4, 9);
        return;
    }
    switch (step) {
    case 0:
        rules_share(c, 1);
        *B(o + 46) = 7;
        *B(o + 47) = (uint8_t)((uint32_t)*B(o + 42) + *B(o + 43) + 1);
        *H(o) = (uint16_t)(*H(o) + 1);
        /* fall through */
    case 1:
        *B(o + 263) = 1;
        room_pieces(c, 1);
        *H(o + 4) = 0x1E;
        *H(o) = (uint16_t)(*H(o) + 1);
        /* fall through */
    case 2:
        if (wait_over(o)) *H(o) = (uint16_t)(*H(o) + 1);
        break;
    case 3: {
        uint32_t before = (uint32_t)S8(o + 46);
        ARG(0) = o; ARG(1) = 0xB; ARG(2) = 1; f_088DD5D0(c);
        int32_t pressed = (int32_t)RESULT;
        int32_t both = S8(RULES + 6) + (S8(RULES + 5) != 0 ? S8(RULES + 5) + 2 : 0);
        if (pressed < 0) { *H(o) = 0x14; break; }
        switch (cursor_settle(o, &before)) {
        case 0:
            change(c, RULES, 1);
            if (S8(RULES) != 0 && S8(RULES + 6) != 0) { *B(RULES + 5) = 2; *B(RULES + 6) = 0; }
            break;
        case 1: change(c, RULES + 2, 2); break;
        case 2: change(c, RULES + 3, 2); break;
        case 3: change(c, RULES + 4, 3); break;
        case 4:
            if (S8(RULES) != 0) { change(c, RULES + 5, 7); *B(RULES + 6) = 0; }
            else change_pair(c, both, RULES + 6, RULES + 5);
            break;
        case 5: change(c, RULES + 7, 1); break;
        case 6: change(c, RULES + 8, 1); break;
        case 7: if (pressed > 0) rules_share(c, 0); break;
        case 8:
            if (pressed > 0) {
                *H(o + 50) = (uint16_t)(S16(o + 50) + *B(o + 55));
                *B(o + 46) = 0;
                *H(o) = (uint16_t)(*H(o) + 1);
            }
            break;
        case 9: change(c, o + 265, 5); break;
        case 10: change(c, o + 266, 0x3B); break;
        default: break;
        }
        break;
    }
    case 4: case 20:
        *B(o + 47) = 0;
        *H(o) = (uint16_t)(step + 1);
        break;
    case 5: script_on(o); break;
    case 21: *H(o) = (uint16_t)(step + 1); break;
    case 22:
        *H(o + 24) = (uint16_t)(*H(o + 24) - 1);
        *H(o + 2) = 0;
        *H(o) = 4;
        *B(o + 46) = 0;
        *B(o + 45) = 0;
        *B(o + 47) = 1;
        for (uint32_t i = 0; i < 6; i++) { ARG(0) = 0x20; ARG(1) = i; f_08823338(c); }
        break;
    default: menu_leave(o); break;
    }
    if (*B(o + 43) == 4) title(c, RULES_TITLE_4, 0x38, 4, 9);
    else title(c, RULES_TITLE, 0x58, 4, 9);
}

/* The room's line of text made (how many players are in it, through the lobby table). */
static void room_text(Cpu *c, uint32_t players, int by_table) {
    uint32_t n = players;
    if (by_table) { ARG(0) = players; f_088E4988(c); n = RESULT; }
    ARG(0) = ROOM_TEXT; ARG(1) = ROOM_FORMAT; ARG(2) = n + 1; f_089F31AC(c);
}

/* (lobby): the room's screen before a match, where the rules are shown and, for the one who made the
   room, can still be changed. Its line of text is made on the first step, when the shared rules are
   taken into the game.
   With the role 2 or 4 the rules are only shown: steps 0 - 2 set the screen up with 19 pieces and
   0x168 frames, 3 waits, 4 the script goes on.
   Otherwise: 0 - 2 set it up with 21 pieces and 0x1E frames; 3 waits, then 0x708 frames more; 4 is the
   menu of 11 lines until those run out (then 0x3C frames): the lines change the game's own rules as on
   the rules screen, line 0 is skipped, 7 puts the first values back and 8 ends the wait at once, both
   on the button; 5 the last wait; 6 and 7 the two machines made ready; 8 the script goes on. A step past
   the last ends the link's part and leaves.
   Then the line of text and, with the page set, the screen's own drawing in one of two forms by the
   role, at a height by the room's size. */
SFA_FUNC(088DB05C, lobby_room_screen) {
    gaddr o = ARG(0);
    uint32_t count = (uint32_t)(int16_t)(S16(SESSION_COUNTS + 22) + S16(SESSION_COUNTS + 230));
    ARG(0) = count; f_088DD124(c);
    uint32_t players = RESULT, role = *B(LOBBY + 43), step = *H(o);
    if (role == 2 || role == 4) {
        if (step >= 5) { f_088E35B8(c); menu_leave(o); }
        else if (step == 3) { if (wait_over(o)) { *B(o + 47) = 0; *H(o) = (uint16_t)(step + 1); } }
        else if (step == 4) script_on(o);
        else {
            if (step == 0) { room_text(c, players, 1); rules_take(c, o); }
            if (step <= 1) {
                f_088E3294(c);
                ARG(0) = count; f_088E32F0(c);
                *H(o) = (uint16_t)(*H(o) + 1);
            }
            *B(o + 263) = 0;
            room_pieces(c, 0);
            *H(o + 4) = 0x168;
            *H(o) = (uint16_t)(*H(o) + 1);
        }
    } else {
        int32_t both = S8(GAME + 118) + (S8(GAME + 48) != 0 ? S8(GAME + 48) + 2 : 0);
        switch (step) {
        case 0:
            room_text(c, players, 0);
            rules_take(c, o);
            /* fall through */
        case 1:
            f_088E3294(c);
            ARG(0) = count; f_088E32F0(c);
            if (S8(o + 36) == 0) { ARG(0) = GAME; ARG(1) = 1; f_088E336C(c); }
            *H(o) = (uint16_t)(*H(o) + 1);
            /* fall through */
        case 2:
            *B(o + 263) = 0;
            room_pieces(c, 1);
            *H(o + 4) = 0x1E;
            *H(o) = (uint16_t)(*H(o) + 1);
            break;
        case 3:
            if (wait_over(o)) { *H(o + 4) = 0x708; *H(o) = (uint16_t)(step + 1); }
            break;
        case 4: {
            if (wait_over(o)) { *H(o + 4) = 0x3C; *H(o) = (uint16_t)(step + 1); break; }
            uint32_t before = (uint32_t)S8(o + 46);
            ARG(0) = o; ARG(1) = 0xB; ARG(2) = 1; f_088DD5D0(c);
            int32_t pressed = (int32_t)RESULT;
            f_088E376C(c);
            if (RESULT == 0) pressed = 0;
            switch (cursor_settle(o, &before)) {
            case 0: *B(o + 46) = (uint8_t)(before == 0xA ? 1 : 8); break;
            case 1: change(c, GAME + 47, 2); break;
            case 2: change(c, GAME + 76, 2); *B(GAME + 77) = *B(GAME + 76); break;
            case 3: change(c, GAME + 46, 3); *B(GAME + 116) = *B(GAME + 46); break;
            case 4:
                if (*B(o + 45) != 0) {
                    if (S8(GAME + 118) != 0) { *B(GAME + 48) = 2; *B(GAME + 118) = 0; }
                    change(c, GAME + 48, 7);
                    *B(GAME + 118) = 0;
                } else change_pair(c, both, GAME + 118, GAME + 48);
                break;
            case 5: change(c, GAME + 119, 1); break;
            case 6: change(c, GAME + 156, 1); break;
            case 7: if (pressed > 0) rules_share(c, 0); break;
            case 8: if (pressed > 0) { *H(o + 4) = 1; *H(o) = (uint16_t)(*H(o) + 1); } break;
            case 9:
                change(c, o + 265, 5);
                if (room_full(c, o) && S8(o + 265) < 1) *B(o + 265) = 1;
                break;
            case 10: change(c, o + 266, 0x3B); break;
            default: break;
            }
            break;
        }
        case 5:
            if (wait_over(o)) { *B(o + 47) = 0; *H(o) = (uint16_t)(step + 1); }
            break;
        case 6:
            ARG(0) = GAME; ARG(1) = 0; f_088E348C(c);
            *H(o) = (uint16_t)(*H(o) + 1);
            /* fall through */
        case 7:
            f_088E3604(c);
            if (RESULT != 0) { f_088E32BC(c); *H(o) = (uint16_t)(*H(o) + 1); }
            break;
        case 8: script_on(o); break;
        default: f_088E35B8(c); menu_leave(o); break;
        }
    }
    title(c, ROOM_TEXT, 0x78, 5, 0xB);
    if (S8(o + 47) == 0) return;
    role = *B(LOBBY + 43);
    if (S8(o + 36) == 0 && *B(o + 32) != 0 && role != 2 && role != 4) { *B(o + 58) = 1; role = *B(LOBBY + 43); }
    if (role == 2 || role == 4) { ARG(1) = room_full(c, o) ? 0x30 : 0x4E; ARG(0) = o; f_088E5DC8(c); }
    else { ARG(1) = room_full(c, o) ? 0x42 : 0x60; ARG(0) = o; f_088D6950(c); }
}

/* ---- the game made ready ---- */

/* (game, battle, link): the fight set from what the two machines agreed: one of two routines by the
   room's kind; the second fighter marked as the CPU when the role is 2 or 4 and +36 is set (in mode
   0xC, or with +34 set); the stage from the table 0x088E516C gives, by +37; the music 0x132 starts and
   the game's step becomes 1, 2. */
SFA_FUNC(088D5F28, link_fight_set) {
    gaddr game = ARG(0), battle = ARG(1), link = ARG(2);
    if (*B(link + 42) == 1) f_088D5D18(c); else f_088D5ACC(c);
    if (S8(GAME + 114) == 0xC || *B(LOBBY + 34) != 0) {
        uint32_t role = *B(LOBBY + 43);
        if ((role == 2 || role == 4) && S8(LOBBY + 36) != 0) *B(fighter_at(1) + 373) = 1;
    }
    ARG(0) = 0; f_088E516C(c);
    uint32_t stage = *B(RESULT + *B(link + 37) + 14);
    *H(battle) = (uint16_t)stage;
    *H(battle + 98) = (uint16_t)stage;
    *H(battle + 100) = (uint16_t)stage;
    ARG(0) = 0x132; ARG(1) = stage; f_0887C6E4(c);
    *H(game) = 1;
    *H(game + 2) = 2;
    ARG(0) = 1; ARG(1) = 2; f_0883DA0C(c);
}

/* (): the game made ready for a link match: the screens put away (a frame waited), the game's steps,
   counters and flags cleared, the four fighters numbered 0 - 3, the random numbers seeded from the
   lobby's +50 and +55, the game's mode from 0x088D5A54 (BATTLE +155 whether it is 6); GAME +53 / +41
   become 7 when the room is full, else 1 with +36 set, else 3. With the role 2 or 4 and +37 not 1 the
   fight is set at once. Last the frame's routine becomes LOBBY_FRAME. It waits, so the frame and the
   caller's return address stay. */
SFA_FUNC(088D821C, link_game_ready) {
    uint32_t back = return_address(c);
    frame_alloc(c, 0x30);
    f_0880B57C(c);
    f_08823304(c);
    f_08822934(c);
    f_088DD8F4(c);
    f_088DC0E0(c);
    ARG(0) = 0x12; f_08812DDC(c);
    ARG(0) = 2; f_08805564(c);
    ARG(0) = 1; f_088054F0(c);
    *B(GAME + 50) = 0; *B(GAME + 72) = 0; *B(GAME + 136) = 0;
    *B(GAME + 43) = 0; *B(GAME + 42) = 0; *B(GAME + 41) = 0;
    *H(BATTLE) = 0;
    for (int32_t at = 22; at >= 0; at -= 2) *H(GAME + (uint32_t)at) = 0;
    *B(GAME + 93) = 0; *B(GAME + 92) = 0;
    *B(GAME + 143) = 0; *B(GAME + 142) = 0; *B(GAME + 141) = 0;
    *B(BATTLE + 105) = 0;
    *B(GAME + 137) = 0;
    uint8_t rounds = (uint8_t)S8(GAME + 45);
    *B(GAME + 35) = 0;
    *H(GAME) = 0;
    *B(GAME + 73) = rounds;
    *B(LOBBY + 48) = rounds;
    *H(LOBBY + 52) = 0;
    *H(BATTLE + 56) = 0;
    *B(BATTLE + 90) = 0;
    *B(GAME + 52) = 1;
    *B(LOBBY + 41) = 0;
    for (uint32_t side = 0; side < 4; side++) *B(fighter_at(side) + 337) = (uint8_t)side;
    *B(GAME + 146) = 1;
    *B(GAME + 136) = 1;
    *B(GAME + 147) = 0;
    ARG(0) = (uint32_t)S16(LOBBY + 50) + *B(LOBBY + 55); ARG(1) = *B(LOBBY + 55); f_0882134C(c);
    f_088A063C(c);
    ARG(0) = LOBBY; f_088D5A54(c);
    *B(GAME + 114) = (uint8_t)RESULT;
    *B(BATTLE + 155) = S8(GAME + 114) == 6;
    uint8_t people = room_full(c, LOBBY) ? 7 : S8(LOBBY + 36) != 0 ? 1 : 3;
    *B(GAME + 53) = people;
    *B(GAME + 41) = people;
    if (*B(LOBBY + 45) != 0 && *B(LOBBY + 37) != 1) { ARG(0) = GAME; ARG(1) = BATTLE; ARG(2) = LOBBY; f_088D5F28(c); }
    ARG(0) = 1; f_08804A74(c);
    ARG(0) = LOBBY_FRAME; f_08805614(c);
    frame_free(c, 0x30);
    set_return_address(c, back);
}

/* (lobby): the lobby's last screen: its first step puts the lobby away; then the script goes on (or to
   WAIT_SCREEN with the role 2 or 4) and the game is made ready. A step past 1 leaves. It waits (in the
   game made ready), so the frame and the caller's return address stay. */
SFA_FUNC(088D7520, lobby_leave_screen) {
    gaddr o = ARG(0);
    uint32_t step = *H(o);
    if (step >= 2) { menu_leave(o); return; }
    uint32_t back = return_address(c);
    frame_alloc(c, 0x10);
    if (step == 0) {
        ARG(0) = 0x08A40000u; f_088DC42C(c);
        f_088DC0E0(c);
        f_08815374(c);
        *H(o + 4) = 0;
        *H(o) = (uint16_t)(*H(o) + 1);
    }
    uint32_t role = *B(LOBBY + 43);
    if (role == 2 || role == 4) {
        *W(o + 20) = WAIT_SCREEN;
        *H(o + 24) = 0; *H(o + 2) = 0; *H(o) = 0;
        *B(o + 47) = 0;
    } else script_on(o);
    f_088D821C(c);
    frame_free(c, 0x10);
    set_return_address(c, back);
}

/* ---- the lobby's list of players drawn ----
   Kept close to the PSP code, register for register: the PSP code branches into the middle of it
   (0x088DE138) to draw a plain name, reading what the first part left in s0 - s7, fp and the frame. */

#define NETP 0x09523980u
#define LIST 0x09523720u /* the list's state: +0 its first entry, +8 its lock, +12 the cursor,
                            +14 how many there are, +16 a count of frames, +18 the first one
                            shown */

void f_088D591C(Cpu *c); void f_0880E788(Cpu *c); void f_0880A7B0(Cpu *c); void f_088DDB68(Cpu *c);
void f_089F31AC(Cpu *c); void f_0880A6CC(Cpu *c); void f_088DDC30(Cpu *c); void f_088DC948(Cpu *c);
void f_088D595C(Cpu *c);
void hle_sceKernelWaitSema(Cpu *c); void hle_sceKernelSignalSema(Cpu *c);

/* A box from (x0, y0) to (x1, y1) in the colour given. */
static void box(Cpu *c, uint32_t x0, uint32_t y0, uint32_t x1, uint32_t y1, uint32_t colour, uint32_t back) {
    ARG(0) = x0; ARG(1) = y0; ARG(2) = x1; ARG(3) = y1; c->r[8] = colour; c->r[9] = 0xE;
    c->r[31] = back; f_0880E788(c);
}
/* An entry that is skipped has what hangs from its +148 let go. */
static void entry_release(Cpu *c, gaddr entry, uint32_t back) {
    ARG(0) = *W(entry + 148);
    if (ARG(0) != 0) {
        c->r[31] = back; f_088DDB68(c);
        *W(entry + 148) = 0;
    }
}

/* The lobby's list is drawn: a frame of as many rows as the routine at 0x088D591C says less one
   (lower down for three), each row's box, then up to seven entries from the first one shown,
   which follows the cursor (never more than six above it). Each entry by its kind (+154): 0 a
   player to pick, drawn brighter with the cursor's box (pulsing with the game's frame count)
   when the cursor is on it, and in its "ready" style when its +152 is above 0 and its +144 is
   1; 1 nothing; anything else a seat's label ("1P", "2P"..., unless the link's +43 is 4) with
   its name. A cursor on what cannot be picked moves on by itself (up, or down from the top)
   once the count at +16 runs out. Arrows show when there is more above or below. Last, a small
   box with how many players there are of how many the room takes. The list's lock is held
   while its entries are read. A 0x60 frame keeping s0..s8, with a count at +32, the cursor's
   colour at +40 and the move asked for at +48. */
static void lobby_rows(Cpu *c, int at_name);
SFA_FUNC(088DDDF0, lobby_list_draw) {
    uint32_t sv[10];
    for (int i = 0; i < 8; i++) sv[i] = c->r[16 + i];
    sv[8] = c->r[30]; sv[9] = c->r[31];
    c->r[29] -= 0x60;
    gaddr sp = c->r[29];
    *W(sp + 80) = sv[6];
    c->r[22] = LIST;
    *W(sp + 32) = 0;
    *W(sp + 56) = sv[0]; *W(sp + 60) = sv[1]; *W(sp + 64) = sv[2]; *W(sp + 68) = sv[3];
    *W(sp + 72) = sv[4]; *W(sp + 76) = sv[5]; *W(sp + 84) = sv[7]; *W(sp + 88) = sv[8];
    *W(sp + 92) = sv[9];
    call(c, f_088D591C, 0x088DDE30u);
    int32_t rows = (int32_t)RESULT - 1;
    c->r[20] = (uint32_t)rows;
    c->r[19] = 0x68;
    c->r[21] = 2;
    c->r[18] = 0xC0000026u;
    *W(sp + 52) = 0x08A3F20Cu;
    uint32_t top_y = rows == 2 ? 0x60 : 0x2E;
    c->r[16] = top_y;
    c->r[17] = top_y;
    int32_t pulse = S8(GAME + 32);
    if (pulse < 0) pulse = (int8_t)(0 - pulse);
    *W(sp + 40) = 0x7A802880u + ((uint32_t)pulse << 24);
    c->r[23] = top_y + (uint32_t)rows * 24;
    box(c, 0x62, top_y - 0x10, 0x11A, c->r[23] - 0xE, 0x2040A0FFu, 0x088DDECCu);
    box(c, 0x5E, top_y - 0x14, 0x116, c->r[23] - 0x11, 0xC0000026u, 0x088DDEE8u);
    c->r[18] = 0x3A010000u;
    if (rows > 0) {
        c->r[18] = 0x3A0080FFu;
        for (c->r[16] = (uint32_t)rows; (int32_t)c->r[16] > 0; c->r[16]--, c->r[17] += 0x18)
            box(c, 0x68, c->r[17], 0x10E, c->r[17] + 4, c->r[18], 0x088DDF14u);
    }
    int32_t cursor = S16(LIST + 12), first = S16(LIST + 18);
    uint32_t y = rows == 2 ? 0x61 : 0x2F;
    *W(sp + 36) = 0x6A;
    *W(sp + 48) = 0;
    c->r[20] = y;
    if (cursor < first) { *H(LIST + 18) = (uint16_t)cursor; first = S16(LIST + 18); }
    else if (first + 6 < cursor) { *H(LIST + 18) = (uint16_t)(cursor - 6); first = S16(LIST + 18); }
    if (first < 0) { *H(LIST + 18) = 0; first = S16(LIST + 18); }
    if (first != 0) {
        ARG(2) = (uint32_t)(int16_t)(y - 0x15); ARG(1) = 0x114; ARG(0) = 5;
        call(c, f_0880A7B0, 0x088DDFA0u);
    }
    if (*W(LIST + 8) != 0) {
        ARG(0) = *W(LIST + 8); ARG(1) = 1; ARG(2) = 0;
        call(c, hle_sceKernelWaitSema, 0x088DDFB4u);
    }
    gaddr entry = *W(LIST);
    c->r[17] = entry;
    for (c->r[16] = (uint32_t)S16(LIST + 18); entry != 0 && (int32_t)c->r[16] > 0 && *W(entry) != 0; c->r[16]--) {
        entry_release(c, entry, 0x088DDFECu);
        entry = *W(entry);
        c->r[17] = entry;
    }
    c->r[21] = *W(sp + 52);
    ARG(0) = 0x08A012E4u;
    c->r[23] = NETP;
    c->r[19] = 0;
    c->r[30] = 0x1E;
    *W(sp + 44) = ARG(0);
    ARG(2) = 1;
    lobby_rows(c, 0);
}

/* The rows from the first one shown and what follows, register for register (s1 the entry, s3
   the row, s4 its y, s5 the seat labels, s6 LIST, s7 NETP, fp 0x1E; sp + 32 the count, +36 the
   box x, +40 its colour, +44 the label format, +48 the move asked for), so that the original's
   branch into a plain name (s2 the name, s0 its y) can enter here too. */
static void lobby_rows(Cpu *c, int at_name) {
    gaddr sp = c->r[29];
    if (at_name) { ARG(0) = c->r[18]; goto name_plain; }
    for (;;) {
        c->r[8] = *W(sp + 40);
        if (c->r[17] == 0) { ARG(0) = (uint32_t)S16(c->r[22] + 12); break; }
        ARG(0) = (int32_t)c->r[19] < 7;
        if (ARG(0) == 0) { ARG(0) = (uint32_t)S16(c->r[22] + 12); break; }
        ARG(0) = (uint32_t)S8(c->r[17] + 154);
        if (ARG(0) == 0) {
            /* a player to pick */
            c->r[9] = (uint32_t)S16(c->r[17] + 152);
            ARG(0) = (uint32_t)S16(c->r[22] + 18);
            ARG(3) = c->r[20] - 9;
            ARG(1) = (uint32_t)S16(c->r[22] + 12);
            c->r[16] = (uint32_t)(int32_t)(int16_t)ARG(3);
            c->r[18] = c->r[17] + 4;
            ARG(0) = c->r[19] + ARG(0);
            ARG(3) = *W(sp + 36);
            int ready = (int32_t)c->r[9] > 0;
            if (ready) { c->r[9] = *W(c->r[17] + 144); ready = c->r[9] == ARG(2); }
            if (ready) {
                int on = ARG(1) == ARG(0);
                ARG(0) = c->r[18];
                if (on) {
                    ARG(0) = ARG(3);
                    *H(c->r[22] + 16) = (uint16_t)c->r[30];
                    ARG(3) = c->r[20] + 4; ARG(2) = 0x111; ARG(1) = c->r[20]; c->r[9] = 0xE;
                    call(c, f_0880E788, 0x088DE118u);
                    ARG(0) = c->r[18]; ARG(1) = 0x70; ARG(2) = c->r[16]; ARG(3) = 0xA; c->r[8] = 0x10;
                    call(c, f_088DDC30, 0x088DE130u);
                    c->r[17] = *W(c->r[17]);
                    goto next;
                }
name_plain:
                ARG(1) = 0x70; ARG(2) = c->r[16]; ARG(3) = 0; c->r[8] = 0x10;
                call(c, f_088DDC30, 0x088DE150u);
                c->r[17] = *W(c->r[17]);
                goto next;
            }
            {
                int on = ARG(1) == ARG(0);
                ARG(0) = c->r[18];
                if (on) {
                    /* the cursor on one not ready: it moves on once +16 runs out */
                    ARG(0) = (uint32_t)S16(c->r[22] + 16);
                    int out = ARG(0) == 0;
                    ARG(0) -= 1;
                    if (!out) *H(c->r[22] + 16) = (uint16_t)ARG(0);
                    else {
                        ARG(0) = ARG(2);
                        if (ARG(1) != 0) ARG(0) = 0xFFFFFFFFu;
                        *W(sp + 48) = ARG(0);
                    }
                    ARG(0) = ARG(3);
                    ARG(3) = c->r[20] + 4; ARG(2) = 0x111; ARG(1) = c->r[20]; c->r[9] = 0xE;
                    call(c, f_0880E788, 0x088DE19Cu);
                    ARG(0) = c->r[18]; ARG(1) = 0x70; ARG(2) = c->r[16]; ARG(3) = 9; c->r[8] = 0x10;
                    call(c, f_088DDC30, 0x088DE1B4u);
                } else {
                    ARG(1) = 0x70; ARG(2) = c->r[16]; ARG(3) = 9; c->r[8] = 0x10;
                    call(c, f_088DDC30, 0x088DE1E8u);
                }
                ARG(0) = *B(c->r[23] + 44);
                ARG(1) = 1;
                if (ARG(0) == ARG(1)) {
                    ARG(0) = *W(sp + 32) + 1;
                    *W(sp + 32) = ARG(0);
                }
                c->r[17] = *W(c->r[17]);
                goto next;
            }
        }
        {
            int seat = ARG(0) != ARG(2);
            ARG(0) = c->r[20] - 9;
            if (seat) {
                /* a seat: its label (unless the link's +43 is 4), then the name */
                ARG(1) = *B(c->r[23] + 43);
                c->r[16] = ARG(0) << 16;
                ARG(0) = 4;
                int no_label = ARG(1) == ARG(0);
                c->r[16] = (uint32_t)((int32_t)c->r[16] >> 16);
                if (!no_label) {
                    ARG(0) = *W(sp + 32);
                    ARG(2) = c->r[19] - ARG(0);
                    ARG(0) = *W(c->r[21]);
                    ARG(1) = *W(sp + 44);
                    ARG(2) += 2;
                    call(c, f_089F31AC, 0x088DE070u);
                    ARG(1) = c->r[20] - 13;
                    ARG(3) = (uint32_t)(int32_t)(int16_t)ARG(1);
                    ARG(0) = *W(c->r[21]); ARG(1) = 1; ARG(2) = 0x56; c->r[8] = 8;
                    call(c, f_0880A6CC, 0x088DE090u);
                }
                ARG(0) = c->r[17] + 4; ARG(1) = 0x70; ARG(2) = c->r[16]; ARG(3) = 0; c->r[8] = 0x10;
                call(c, f_088DDC30, 0x088DE0A8u);
            }
        }
        /* the cursor on a seat or an empty row keeps the count full */
        ARG(0) = (uint32_t)S16(c->r[22] + 18);
        ARG(1) = (uint32_t)S16(c->r[22] + 12);
        ARG(0) = c->r[19] + ARG(0);
        if (ARG(1) == ARG(0)) *H(c->r[22] + 16) = (uint16_t)c->r[30];
        c->r[17] = *W(c->r[17]);
next:
        c->r[20] += 0x18;
        c->r[19] += 1;
        c->r[21] += 4;
        ARG(2) = 1;
    }
    /* a cursor outside what is shown moves on by itself too */
    ARG(1) = (uint32_t)S16(c->r[22] + 18);
    ARG(2) = (int32_t)ARG(0) < (int32_t)ARG(1);
    ARG(1) += c->r[19];
    if (ARG(2) != 0 || (ARG(1) = (int32_t)ARG(0) < (int32_t)ARG(1)) == 0) {
        ARG(1) = (uint32_t)S16(c->r[22] + 16);
        if (ARG(1) != 0) {
            ARG(0) = ARG(1) - 1;
            *H(c->r[22] + 16) = (uint16_t)ARG(0);
        } else {
            ARG(1) = ARG(0);
            ARG(0) = 1;
            if (ARG(1) != 0) ARG(0) = 0xFFFFFFFFu;
            *W(sp + 48) = ARG(0);
        }
    }
    c->r[16] = *W(sp + 48);
    if (c->r[17] != 0) {
        /* more below: the arrow, and the rest let go */
        ARG(0) = c->r[20] - 0x22;
        ARG(2) = (uint32_t)(int32_t)(int16_t)ARG(0);
        ARG(1) = 0x114; ARG(0) = 4;
        call(c, f_0880A7B0, 0x088DE284u);
        ARG(0) = *W(c->r[17] + 148);
        for (;;) {
            if (ARG(0) != 0) {
                call(c, f_088DDB68, 0x088DE298u);
                *W(c->r[17] + 148) = 0;
            }
            c->r[17] = *W(c->r[17]);
            if (c->r[17] == 0) break;
            ARG(0) = *W(c->r[17] + 148);
        }
    }
    ARG(0) = *W(c->r[22] + 8);
    if (ARG(0) != 0) { ARG(1) = 1; call(c, hle_sceKernelSignalSema, 0x088DE2BCu); }
    c->r[8] = 0x20410000u;
    if (c->r[16] != 0) { ARG(0) = c->r[16]; call(c, f_088DC948, 0x088DE2CCu); ARG(4) = 0x20410000u; }
    ARG(0) = 0x11F; ARG(1) = 0xB3; ARG(2) = 0x175; ARG(3) = 0xC9; c->r[9] = 0xE; c->r[8] = 0x2040A0FFu;
    call(c, f_0880E788, 0x088DE2ECu);
    ARG(0) = 0x11D; ARG(1) = 0xB1; ARG(2) = 0x173; ARG(3) = 0xC7; c->r[9] = 0xE; c->r[8] = 0xC0000026u;
    call(c, f_0880E788, 0x088DE30Cu);
    /* the players count: how many there are of how many the room takes */
    ARG(0) = *W(sp + 32);
    ARG(1) = (uint32_t)S16(c->r[22] + 14);
    ARG(2) = 0x08A40000u;
    c->r[17] = ARG(1) - ARG(0);
    ARG(0) = 0x08A00000u;
    c->r[16] = 0x08A3EB60u;
    c->r[18] = 0x08A012E8u;
    call(c, f_088D595C, 0x088DE32Cu);
    ARG(3) = RESULT - 1;
    ARG(0) = c->r[16]; ARG(1) = c->r[18]; ARG(2) = c->r[17];
    call(c, f_089F31AC, 0x088DE340u);
    ARG(2) = 0x120; ARG(3) = 0xB4; ARG(0) = c->r[16]; ARG(1) = 2; c->r[8] = 4;
    call(c, f_0880A6CC, 0x088DE358u);
    c->r[16] = *W(sp + 56); c->r[17] = *W(sp + 60); c->r[18] = *W(sp + 64); c->r[19] = *W(sp + 68);
    c->r[20] = *W(sp + 72); c->r[21] = *W(sp + 76); c->r[22] = *W(sp + 80); c->r[23] = *W(sp + 84);
    c->r[30] = *W(sp + 88); c->r[31] = *W(sp + 92);
    c->r[29] += 0x60;
}
/* Where the original branches in to draw a plain name (s2 the name, s0 its y). */
SFA_FUNC(088DE138, lobby_list_at_name) { lobby_rows(c, 1); }

/* ---- the link's menu of three questions ---- */

#define LINK_MENU_TEXT 0x08A01054u
#define LINK_CANCEL    0x08A3EB00u

void f_088DCD40(Cpu *c); void f_088E4960(Cpu *c);

/* A question of `n` answers; its answer: below 0 going back, above 0 a choice. */
static int32_t ask(Cpu *c, gaddr p, uint32_t n) {
    ARG(0) = p; ARG(1) = n; ARG(2) = 3; f_088DD5D0(c);
    return (int32_t)RESULT;
}

/* The menu left for `next`, its counters cleared. */
static void leave_for(gaddr p, gaddr next) {
    *H(p + 24) = 0;
    *W(p + 20) = next;
    *H(p + 2) = 0;
    *H(p) = 0;
    *B(p + 47) = 0;
}

/* (menu): one frame of the link's menu. Its text first (LINK_MENU_TEXT in the first three steps, then
   the choice's). Then the step: 0 sets the menu up (the session torn down, 0x088E4960, 0x088DD8F4,
   0x088DC0E0, six list-0x20 pieces); 1 waits for GAME +93 to clear; 2 the first question, of four
   (going back counts as the last): the first two answers are kept at +42, the next two also set +43 to
   5 and +44, skipping a step, and the last leaves for LINK_CANCEL; 3 the second, of three: going back
   returns to the first with its answer; the answers give +43 as 0 (skipping two steps), 2 or 4; 4 the
   third, of two: going back returns to the question it came from; the first answer goes on (a step
   more unless the role is 2 or 4), the second skips a step with +44 at 2; 5 and 6 move on with the
   page cleared; 7 ends the row. Past 7 the menu leaves. Each choice moves +50 on by +55. */
SFA_FUNC(088D8458, link_menu_frame) {
    gaddr p = ARG(0);
    if ((int32_t)*H(p) < 3) title(c, LINK_MENU_TEXT, 0x78, 4, 9);
    else title(c, *W(CHOICE_TEXTS + (((uint32_t)*B(p + 42) + *B(p + 43)) << 2)), 0x30, 4, 9);
    uint32_t step = *H(p);
    if (step >= 8) { leave_for(p, LEAVE_SCREEN); return; }
    switch (step) {
    case 0:
        *B(p + 43) = 0;
        *B(p + 46) = *B(p + 42);
        *B(p + 44) = 0;
        *B(p + 45) = 0;
        *B(p + 37) = 0;
        *B(p + 47) = 1;
        ARG(0) = 1; f_088DCD40(c);
        f_088E4960(c);
        f_088DD8F4(c);
        f_088DC0E0(c);
        for (uint32_t k = 0; k < 6; k++) { ARG(0) = 0x20; ARG(1) = k; f_08823338(c); }
        *H(p) = (uint16_t)(*H(p) + 1);
        break;
    case 1:
        if (S8(GAME + 93) == 0) *H(p) = (uint16_t)(step + 1);
        break;
    case 2: {
        int32_t r = ask(c, p, 4);
        if (r < 0) { *B(p + 46) = 4; r = 1; }
        if (r <= 0) break;
        *H(p) = (uint16_t)(*H(p) + 1);
        int32_t sel = S8(p + 46);
        uint32_t pos = (uint32_t)(int32_t)S16(p + 50) + *B(p + 55);
        if (sel == 0 || sel == 1) { *B(p + 42) = (uint8_t)sel; *B(p + 43) = 0; *B(p + 44) = 0; }
        else if (sel == 2 || sel == 3) { *B(p + 42) = (uint8_t)sel; *B(p + 43) = 5; *B(p + 44) = 1; *H(p) = (uint16_t)(*H(p) + 1); }
        else { leave_for(p, LINK_CANCEL); *H(p + 24) = (uint16_t)(*H(p + 24) + 1); }
        *H(p + 50) = (uint16_t)pos;
        *B(p + 46) = 0;
        break;
    }
    case 3: {
        int32_t r = ask(c, p, 3);
        if (r < 0) { *B(p + 46) = *B(p + 42); *B(p + 42) = 0; *H(p) = (uint16_t)(*H(p) - 1); }
        else if (r > 0) {
            int32_t d = S8(p + 46) * 2;
            uint32_t pos = (uint32_t)(int32_t)S16(p + 50) + *B(p + 55);
            if (d == 4 || d == 2) { *B(p + 43) = (uint8_t)d; *B(p + 44) = 1; }
            else if (d == 0) { *B(p + 43) = 0; *B(p + 44) = 0; *H(p) = (uint16_t)(*H(p) + 2); }
            *H(p + 50) = (uint16_t)pos;
            *B(p + 46) = 0;
            *H(p) = (uint16_t)(*H(p) + 1);
        }
        break;
    }
    case 4: {
        int32_t r = ask(c, p, 2);
        if (r < 0) {
            uint32_t role = *B(p + 43);
            if (role == 5) { *B(p + 46) = *B(p + 42); *B(p + 42) = 0; *H(p) = (uint16_t)(*H(p) - 2); }
            else { *B(p + 46) = (uint8_t)(role >> 1); *B(p + 43) = 0; *H(p) = (uint16_t)(*H(p) - 1); }
        } else if (r > 0) {
            int32_t sel = S8(p + 46) + 1;
            uint32_t pos = (uint32_t)(int32_t)S16(p + 50) + *B(p + 55);
            uint32_t at = (uint32_t)*H(p) + 1;
            if (sel == 1) {
                *B(p + 44) = 1;
                uint32_t role = *B(LOBBY + 43);
                if (role != 2 && role != 4) { *H(p) = (uint16_t)at; at = (uint32_t)*H(p) + 1; }
            } else if (sel == 2) { *H(p) = (uint16_t)at; at = (uint32_t)*H(p) + 1; *B(p + 44) = 2; }
            *H(p + 50) = (uint16_t)pos;
            *B(p + 46) = 0;
            *H(p) = (uint16_t)at;
        }
        break;
    }
    case 5: *B(p + 47) = 0; *H(p) = 7; break;
    case 6: *B(p + 47) = 0; *H(p) = 7; break;
    default: script_on(p); break;
    }
}

/* ---- the screen where a player is picked ---- */

#define PICK_HINT      0x08A01084u
#define PICK_BACK      0x08A3EB0Cu

void f_088DD22C(Cpu *c); void f_088DCB00(Cpu *c); void f_088DC888(Cpu *c); void f_088DF188(Cpu *c);
void f_0880A7B0(Cpu *c); void f_088DC948(Cpu *c); void f_088E3ED8(Cpu *c); void f_088E3F98(Cpu *c);
void f_088DD02C(Cpu *c); void f_088E3F44(Cpu *c); void f_088DDDF0(Cpu *c); void f_088D68C8(Cpu *c);
void f_0887C4CC(Cpu *c);

static void lobby_cue(Cpu *c, uint32_t n) { ARG(0) = 0; ARG(1) = n; ARG(2) = 0xC0; f_0887C4CC(c); }

/* What any of the three pads newly pressed. */
static uint32_t lobby_pressed(void) { return *W(PADS + 12) | *W(PADS + 56) | *W(PADS + 100); }

/* (lobby): the screen where a player is picked, by its step: 0 and 1 clear its fields, refresh the
   list and go on to 2. 2: a request from another player is taken up (kept at +28) and the script goes
   on; else the button 0x80 picks the player under the cursor (for +44 at 0 or 2; kept at +28 with +32
   set, the script going on once the request can be sent) or, for +44 at 1 with players there, goes to
   step 3 after 0x1E frames; the button 0x100 leaves for PICK_BACK; otherwise up and down move the
   cursor, and for +44 at 1 a hint is drawn. 3 puts the lobby's message 0x10 up for 0xB4 frames. 4 waits:
   at its end, on the button 0x100 (+6 set) or on 0x80 in its last 150 frames (0x088DD02C), on to 5.
   5: once the message has gone, back to 0 with +6 set, else on to 6. 6 moves the script on two parts.
   Any other step leaves. Then the list, the choice's text and the link's own line are drawn. */
SFA_FUNC(088D93B0, lobby_pick_screen) {
    gaddr o = ARG(0);
    uint32_t step = *H(o);
    if (step >= 7) menu_leave(o);
    else if (step <= 2) {
        if (step == 0) { *B(o + 36) = 0; *W(o + 12) = 0; *W(o + 16) = 0; *W(o + 28) = 0; *B(o + 32) = 0; *H(o) = 1; }
        if (step <= 1) { f_088DD22C(c); *H(o) = (uint16_t)(*H(o) + 1); }
        uint32_t buttons = lobby_pressed();
        f_088DCB00(c);
        if (RESULT != 0) {
            *W(o + 28) = RESULT;
            *B(o + 32) = 0;
            lobby_cue(c, 0x39);
            script_on(o);
        } else if (buttons & 0x80) {
            uint32_t kind = *B(o + 44);
            if (kind == 0 || kind == 2) {
                f_088DC888(c);
                if (RESULT != 0) {
                    *W(o + 28) = RESULT;
                    *B(o + 32) = 1;
                    ARG(0) = RESULT + 4; f_088DF188(c);
                    if ((int32_t)RESULT >= 0) { lobby_cue(c, 0x39); script_on(o); }
                }
            } else if (kind == 1) {
                f_088DD114(c);
                if (RESULT != 0) { lobby_cue(c, 0x39); *H(o + 4) = 0x1E; *H(o) = (uint16_t)(*H(o) + 1); }
            }
        } else if (buttons & 0x100) {
            lobby_cue(c, 0x2F);
            *W(o + 20) = PICK_BACK;
            *H(o + 24) = 0; *H(o + 2) = 0; *H(o) = 0;
            *B(o + 47) = 0;
        } else {
            int hinted = 0;
            if (*B(o + 44) == 1) {
                f_088DD114(c);
                if (RESULT != 0) {
                    ARG(0) = PICK_HINT; ARG(1) = 1; ARG(2) = 0xC0; ARG(3) = 0xCC; ARG(4) = 0xB; f_0880A6CC(c);
                    ARG(0) = 3; ARG(1) = 0xEC; ARG(2) = 0xCD; f_0880A7B0(c);
                    hinted = 1;
                }
            }
            if (!hinted) {
                if (buttons & 8) { ARG(0) = 0xFFFFFFFFu; f_088DC948(c); }
                else if (buttons & 4) { ARG(0) = 1; f_088DC948(c); }
            }
        }
    } else if (step == 3) {
        ARG(0) = 0x10; f_088E3ED8(c);
        *H(o + 4) = 0xB4;
        *H(o + 6) = 0;
        *H(o) = (uint16_t)(*H(o) + 1);
    } else if (step == 4) {
        uint32_t buttons = lobby_pressed();
        ARG(0) = 1; f_088E3F98(c);
        if (wait_over(o)) { *H(o + 6) = 0; *H(o) = (uint16_t)(*H(o) + 1); }
        else if (buttons & 0x100) { lobby_cue(c, 0x2F); *H(o + 6) = 1; *H(o) = (uint16_t)(*H(o) + 1); }
        else if (S16(o + 4) < 150 && (buttons & 0x80)) {
            lobby_cue(c, 0x39);
            f_088DD02C(c);
            *H(o + 6) = 0;
            *H(o) = (uint16_t)(*H(o) + 1);
        }
    } else if (step == 5) {
        f_088E3F44(c);
        if (RESULT != 0) {
            if (S16(o + 6) != 0) { *H(o + 6) = 0; *H(o + 4) = 0; *H(o) = 0; }
            else *H(o) = (uint16_t)(*H(o) + 1);
        }
    } else {
        script_on(o);
        *H(o + 24) = (uint16_t)(*H(o + 24) + 1);
    }
    f_088DDDF0(c);
    title(c, *W(CHOICE_TEXTS + (((uint32_t)*B(o + 42) + *B(o + 43)) << 2)), 0x30, 4, 9);
    ARG(0) = o; f_088D68C8(c);
}

/* ---- the screen where a match is asked for and agreed ---- */

void f_088DD070(Cpu *c); void f_088DF754(Cpu *c); void f_088DF828(Cpu *c); void f_088D5680(Cpu *c);
void f_088E135C(Cpu *c); void f_088E448C(Cpu *c); void f_088E4324(Cpu *c); void f_088DD040(Cpu *c);
void f_088DD23C(Cpu *c); void f_089F3430(Cpu *c); void f_088E43B0(Cpu *c); void f_088DF208(Cpu *c);
void f_088E45F0(Cpu *c); void f_088E3FD0(Cpu *c); void f_0880E788(Cpu *c); void f_088E40D8(Cpu *c);
void f_088DDC30(Cpu *c); void f_088E3FC0(Cpu *c); void f_088E450C(Cpu *c); void f_088E456C(Cpu *c);
void f_088D6564(Cpu *c); void f_088E1444(Cpu *c);

static void match_step_on(gaddr o) { *H(o) = (uint16_t)(*H(o) + 1); }

/* The frames at `at` counted down; whether they have run out. */
static int frames_out(gaddr o, uint32_t at) {
    int16_t left = (int16_t)(S16(o + at) - 1);
    *H(o + at) = (uint16_t)left;
    return left == 0;
}

/* (o): the screen's step (o's +0), with the player picked at +28 and what this side is at +44
   (1 the one who asked):
     0  the one who asked, or the one asked (+44 at 2), goes on to 1; a side that is neither
        (+44 at 0) answers the request (+32) and the screen's script goes on.
     1, 2  the link is told, then waited on: an error ends the screen with it, an answer goes
        on.
     3, 4  the match's message and the wait's display are put up; the one who asked gathers the
        players' addresses (as many as answered, at most +54) into the request it sends, and
        waits 0xB4 frames.
     5  a request from someone else while waiting is turned down. The one who asked waits for
        the routine at 0x088E45F0, giving up (error 0x13) after ten waits; the other side can
        go on (step 0x14 with a longer wait when the picked player's +144 is 4, on bit 8, or on
        an answer), and sees a box with the player's name while the routine at 0x088E3FD0 says
        so.
     6, 7  a wait of 0x78 frames, then up to 0x4B0 more for the routine at 0x088E45F0; when
        they run out the screen gives up (step 0x14).
     8, 9  the same for the second part of the agreement, ending with error 0x81001003.
     10  a last wait, 11 the message gone and the match made ready, 12 the script goes on.
     0x14, 0x15  giving up: the link is told, the picked player let go, the list refreshed.
     0x16  a wait (cut short by bit 8) for the message to go, 0x17 the script goes back two.
   Any other step tells the link, refreshes the list and sets the script at LEAVE_SCREEN. Then
   the screen's title and its own drawing. */
SFA_FUNC(088D9CD0, lobby_match_screen) {
    gaddr o = ARG(0);
    gaddr picked = *W(o + 28);
    uint32_t step = *H(o);
    uint32_t side = *B(o + 44);
    switch (step) {
    case 0:
        if (side == 0) {
            *B(o + 54) = 1;
            ARG(0) = *B(o + 32); f_088DD070(c);
            *H(o + 2) = 0;
            *H(o + 24) = (uint16_t)(*H(o + 24) + 1);
            *H(o) = 0;
            *B(o + 47) = 0;
        } else if (side < 3) {
            *B(o + 54) = 0;
            *H(o) = 1;
        }
        break;
    case 1:
        f_088DD124(c);
        ARG(0) = RESULT; f_088DF754(c);
        match_step_on(o);
        /* fall through */
    case 2:
        f_088DD124(c);
        ARG(0) = RESULT; f_088DF828(c);
        if ((int32_t)RESULT < 0) { ARG(0) = o; ARG(1) = RESULT; f_088D5680(c); }
        else if ((int32_t)RESULT > 0) match_step_on(o);
        break;
    case 3:
        f_088E135C(c);
        if (*B(o + 44) == 1) {
            ARG(0) = 0x14; f_088E3ED8(c);
            ARG(0) = 7; f_088E448C(c);
        } else {
            ARG(0) = 2; f_088E3ED8(c);
            ARG(0) = 1; f_088E448C(c);
        }
        *H(o + 4) = 0;
        *H(o + 6) = 0xA;
        match_step_on(o);
        /* fall through */
    case 4:
        if (*B(o + 44) == 1) {
            ARG(0) = 1; ARG(1) = 0xFFFFFFFFu; f_088E4324(c);
            gaddr request = RESULT;
            f_088DD040(c);
            int32_t answered = (int32_t)RESULT;
            if (answered <= 0) {
                ARG(0) = o; ARG(1) = 0x81001003u; f_088D5680(c);
                break;
            }
            if ((int32_t)*B(o + 54) < answered) *B(o + 54) = (uint8_t)answered;
            *B(request + 76) = (uint8_t)answered;
            for (int32_t n = answered; n >= 0; n--) {
                ARG(0) = (uint32_t)n; f_088DD23C(c);
                if (RESULT != 0) {
                    gaddr to = request + ((uint32_t)n << 3) + 0xC;
                    *W(to) = *W(RESULT);
                    *W(to + 4) = *W(RESULT + 4);
                }
            }
            ARG(0) = request; ARG(1) = RULES; ARG(2) = 9; f_089F3430(c);
            ARG(0) = request; f_088E43B0(c);
            *H(o + 4) = 0xB4;
        }
        match_step_on(o);
        /* fall through */
    case 5: {
        f_088DCB00(c);
        gaddr other = RESULT;
        if (other != 0 && other != picked) {
            ARG(0) = other + 4; f_088DF208(c);
            *B(other + 154) = 0;
        }
        if (*B(o + 44) == 1) {
            ARG(0) = 0; f_088E3F98(c);
            ARG(0) = 7; f_088E45F0(c);
            if (RESULT != 0) match_step_on(o);
            else if (frames_out(o, 4)) {
                if (frames_out(o, 6)) { ARG(0) = o; ARG(1) = 0x13; f_088D5680(c); }
                else *H(o) = (uint16_t)(*H(o) - 1);
            }
            break;
        }
        ARG(0) = 1; f_088E3F98(c);
        if (*W(picked + 144) == 4) {
            ARG(0) = 5; f_088E3ED8(c);
            ARG(0) = 0; f_088E3F98(c);
            *H(o) = 0x14;
            *H(o + 4) = 0x1E0;
        } else if ((lobby_pressed() & 0x100) != 0) {
            lobby_cue(c, 0x2F);
            *H(o) = 0x14;
            *H(o + 4) = 0;
        } else {
            f_088DD124(c);
            if ((int32_t)RESULT > 0) {
                ARG(0) = 0x10; f_088E3ED8(c);
                ARG(0) = 0; f_088E3F98(c);
                lobby_cue(c, 0x39);
                match_step_on(o);
            }
        }
        f_088E3FD0(c);
        if (RESULT != 0) {
            ARG(0) = 0x6D; ARG(1) = 0x7C; ARG(2) = 0x113; ARG(3) = 0x92;
            set_reg(c, R_T0, 0xA0800080u); set_reg(c, R_T1, 0x13);
            f_0880E788(c);
            ARG(0) = 0x08A3E9B3u; ARG(1) = 1; ARG(2) = 0xB0; ARG(3) = 0x6B; set_reg(c, R_T0, 4);
            f_088E40D8(c);
            ARG(0) = picked + 4; ARG(1) = 0x70; ARG(2) = 0x84; ARG(3) = 0; set_reg(c, R_T0, 0x13);
            f_088DDC30(c);
        }
        break;
    }
    case 6:
        f_088E3FC0(c);
        ARG(0) = 7; f_088E448C(c);
        *H(o + 4) = 0x78;
        *H(o + 6) = 0x4B0;
        match_step_on(o);
        /* fall through */
    case 7:
        if (S16(o + 4) != 0) { *H(o + 4) = (uint16_t)(S16(o + 4) - 1); break; }
        ARG(0) = 7; f_088E45F0(c);
        if (RESULT != 0) match_step_on(o);
        else if (frames_out(o, 6)) {
            ARG(0) = 5; f_088E3ED8(c);
            ARG(0) = 0; f_088E3F98(c);
            lobby_cue(c, 0x2F);
            *H(o) = 0x14;
        }
        break;
    case 8:
        f_088E450C(c);
        *H(o + 4) = 0x78;
        *H(o + 6) = 0x4B0;
        match_step_on(o);
        break;
    case 9: {
        if (S16(o + 4) != 0) { *H(o + 4) = (uint16_t)(S16(o + 4) - 1); break; }
        int agreed = 0;
        ARG(0) = 7; f_088E45F0(c);
        if (RESULT != 0) {
            f_088E456C(c);
            agreed = RESULT != 0;
        }
        if (agreed) {
            *H(o + 4) = 0x5A;
            match_step_on(o);
        } else if (frames_out(o, 6)) {
            ARG(0) = o; ARG(1) = 0x81001003u; f_088D5680(c);
        }
        break;
    }
    case 10:
        if (frames_out(o, 4)) *H(o) = 11;
        break;
    case 11:
        f_088E3F44(c);
        if (RESULT != 0) {
            ARG(0) = o; f_088D6564(c);
            match_step_on(o);
        }
        break;
    case 12:
        script_on(o);
        break;
    case 20:
        f_088E3FC0(c);
        f_088E1444(c);
        f_088DD124(c);
        ARG(0) = RESULT; f_088DF754(c);
        match_step_on(o);
        /* fall through */
    case 21:
        if (picked != 0) {
            ARG(0) = picked + 4; f_088DF208(c);
            *B(picked + 154) = 0;
        }
        *W(o + 28) = 0;
        f_088DCD40(c);
        match_step_on(o);
        break;
    case 22:
        if (S16(o + 4) != 0) {
            *H(o + 4) = (uint16_t)(S16(o + 4) - 1);
            ARG(0) = 1; f_088E3F98(c);
            if ((lobby_pressed() & 0x100) != 0) *H(o + 4) = 0;
        } else {
            f_088E3F44(c);
            if (RESULT != 0) match_step_on(o);
        }
        break;
    case 23:
        *H(o + 2) = 0;
        *H(o + 24) = (uint16_t)(*H(o + 24) - 1);
        *H(o) = 0;
        *B(o + 47) = 0;
        *H(o + 24) = (uint16_t)(*H(o + 24) - 1);
        break;
    default:
        f_088E1444(c);
        f_088DD124(c);
        ARG(0) = RESULT; f_088DF754(c);
        f_088DCD40(c);
        menu_leave(o);
        break;
    }
    title(c, *W(CHOICE_TEXTS + (((uint32_t)*B(o + 42) + *B(o + 43)) << 2)), 0x30, 4, 9);
    ARG(0) = o; f_088D68C8(c);
}


/* The end of a routine with the record in s0 (s0..s2 kept at 32.., 0x30 frame): +44 = 1, +50 = a0,
 * +46 cleared, +0 = a2 (one more when the byte at 0x095239AB is neither s1 nor s2). */
SFA_FUNC(088D8838, tail_44_50_46_count) {
    ARG(1) = 1;
    *B(c->r[16] + 44) = 1;
    ARG(1) = *B(0x09523980u + 43);
    if (ARG(1) != c->r[17] && ARG(1) != c->r[18]) {
        *H(c->r[16]) = (uint16_t)ARG(2);
        ARG(2) = *H(c->r[16]) + 1u;
    }
    *H(c->r[16] + 50) = (uint16_t)ARG(0);
    *B(c->r[16] + 46) = 0;
    *H(c->r[16]) = (uint16_t)ARG(2);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}



void f_088DD124(Cpu *c);

/* (k): v0 = the 24-byte entry at 0x095239BE for the larger (k set) or smaller of 0x088DD124's answer
 * and the word at 0x0952398C (s0, s1 kept, 0x10 frame). */
SFA_FUNC(088E516C, entry_by_dd124_or_398c) {
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x10);
    *W(frame_at(c, 0)) = s0;
    frame_keep_s(c, 4, 1);
    s1 = set_s(c, 1, 0x09520000u);
    s0 = set_s(c, 0, ARG(0));
    frame_keep_ra(c, 8);
    s1 = set_s(c, 1, s1 + (0x3980)); call(c, f_088DD124, 0x088E518Cu);
    ARG(2) = RESULT;
    ARG(0) = *W(s1 + 12);
    ARG(1) = ARG(2);
    ARG(3) = (int32_t)ARG(0) < (int32_t)ARG(1);
    if (ARG(3) != 0) { ARG(1) = ARG(0); ARG(0) = ARG(2); }
    if (s0 != 0) ARG(1) = ARG(0);
    ARG(0) = ARG(1) << 3;
    ARG(1) = ARG(0) + ARG(0);
    ARG(0) += ARG(1);
    RETURN(s1 + ARG(0) + 0x3E);
    s0 = set_s(c, 0, *W(frame_at(c, 0)));
    frame_take_s(c, 4, 1);
    frame_take_ra(c, 8);
    frame_free(c, 0x10);
}



/* (entry): once only (the byte at 0x095239A6), when the entry's +8 is the count at 0x095239A5 less one,
 * its eight bytes (+7 down to +0) copied into the column for it at 0x08B03F49 (seven apart), or into
 * 0x08B03F50 when that is below zero; then the byte = 1 (leaf). */
SFA_FUNC(088E50E4, copy_entry_column_once) {
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1), t2 = get_reg(c, R_T2), t3 = get_reg(c, R_T3);
    t2 = set_reg(c, R_T2, 0x09523980u);
    ARG(1) = *B(t2 + 38);
    if (ARG(1) != 0) return;
    if (ARG(0) == 0) return;
    ARG(1) = *B(t2 + 37);
    ARG(2) = (uint32_t)S8(ARG(0) + 8);
    ARG(1) -= 1;
    t1 = set_reg(c, R_T1, ARG(1) << 24);
    t1 = set_reg(c, R_T1, (uint32_t)((int32_t)t1 >> 24));
    int other = ARG(2) != t1;
    ARG(1) = 0x08B00000u;
    if (other) return;
    ARG(2) = t1 + 0x31;
    ARG(1) += 0x3F18;
    ARG(2) += ARG(1);
    ARG(1) = 0x08B03F50u;
    t0 = set_reg(c, R_T0, 7);
    int more;
    do {
        ARG(3) = t0 + ARG(0);
        int neg = (int32_t)t1 < 0;
        ARG(3) = (uint32_t)S8(ARG(3));
        if (neg) {
            t3 = set_reg(c, R_T3, t0 + ARG(1));
            *B(t3) = (uint8_t)ARG(3);
        } else {
            *B(ARG(2)) = (uint8_t)ARG(3);
        }
        t0 = set_reg(c, R_T0, t0 - 1);
        more = (int32_t)t0 >= 0;
        ARG(2) -= 7;
    } while (more);
    ARG(0) = 1;
    *B(t2 + 38) = 1;
}



void f_088DD114(Cpu *c);
void f_088DD380(Cpu *c);

/* (league): for each player from the 0x088DD114 count down, its match against the opponent (by
 * 0x08B03F50 and the 7-byte rows of 0x08B03EE0 at round +37 - 1) scored into the 0x08B03F18 rows: a
 * 0x088DD380 result 4 is a win (1 / -1), 5 a loss (-1 / 1) (s0..s7, fp and ra kept at +20, 0x40 frame). */
SFA_FUNC(088E4CF0, league_score_round) {
    frame_alloc(c, 0x40);
    for (int k = 0; k < 8; k++) *W(frame_at(c, 20) + 4 * k) = get_s(c, k);
    *W(frame_at(c, 52)) = get_reg(c, R_S8);
    frame_keep_ra(c, 56);
    set_s(c, 0, ARG(0));
    call(c, f_088DD114, 0x088E4D24u);
    set_s(c, 3, *B(get_s(c, 0) + 37) - 1);
    set_s(c, 1, RESULT);
    if ((int32_t)get_s(c, 1) >= 0) {
        *W(frame_at(c, 16)) = 0x08B03EE0u;
        set_s(c, 4, 0x08B03F18u);
        set_s(c, 2, get_s(c, 1) * 7 + get_s(c, 3) + get_s(c, 4));
        set_s(c, 0, 0x08B03F50u);
        set_reg(c, R_S8, 4);
        set_s(c, 6, 1);
        set_s(c, 5, 0xFFFFFFFFu);
        set_s(c, 7, 5);
        do {
            ARG(0) = get_s(c, 1);
            call(c, f_088DD380, 0x088E4D78u);
            ARG(1) = (uint32_t)S8(get_s(c, 1) + get_s(c, 0));
            ARG(1) = (uint32_t)S8(ARG(1) * 7 + get_s(c, 3) + *W(frame_at(c, 16)));
            ARG(0) = RESULT;
            for (ARG(2) = 7; ; ) {
                ARG(3) = (uint32_t)S8(ARG(2) + get_s(c, 0));
                if (ARG(3) == ARG(1)) break;
                ARG(2) -= 1;
                if ((int32_t)ARG(2) < 0) { ARG(2) = 0; break; }
            }
            if (ARG(0) != 0) {
                ARG(0) = *B(ARG(0) + 2);
                uint32_t other = ARG(2) * 7 + get_s(c, 3) + get_s(c, 4);
                if (ARG(0) == get_reg(c, R_S8)) {
                    *B(get_s(c, 2)) = (uint8_t)get_s(c, 6);
                    *B(other) = (uint8_t)get_s(c, 5);
                } else if (ARG(0) == get_s(c, 7)) {
                    *B(get_s(c, 2)) = (uint8_t)get_s(c, 5);
                    *B(other) = (uint8_t)get_s(c, 6);
                } else {
                    ARG(0) = ARG(2) << 3;
                }
            }
            set_s(c, 1, get_s(c, 1) - (1));
            set_s(c, 2, get_s(c, 2) - (7));
        } while ((int32_t)get_s(c, 1) >= 0);
    }
    for (int k = 0; k < 8; k++) set_s(c, k, *W(frame_at(c, 20) + 4 * k));
    set_reg(c, R_S8, *W(frame_at(c, 52)));
    frame_take_ra(c, 56);
    frame_free(c, 0x40);
}



void f_088D821C(Cpu *c);

/* (tail, a0 the step, s0 the cursor): below 2 by 0x095239AB (2 or 4: script 0x08A3EB24 restarted;
 * else +24 on), cleared and 0x088D821C; else script 0x08A3EB14 restarted; s0 and ra restored from
 * the 0x10 frame. */
SFA_FUNC(088D754C, cursor_script_tail) {
    ARG(0) = (int32_t)ARG(0) < 2;
    int low = ARG(0) != 0;
    ARG(0) = 0x09520000u;
    if (low) {
        ARG(0) = *B(ARG(0) + 0x3980 + 43);
        ARG(1) = 2;
        int restart = ARG(0) == ARG(1);
        ARG(1) = 4;
        if (!restart) restart = ARG(0) == ARG(1);
        if (restart) {
            ARG(0) = 0x08A3EB24u;
            *W(c->r[16] + 20) = ARG(0);
            *H(c->r[16] + 24) = 0;
            *H(c->r[16] + 2) = 0;
            *H(c->r[16]) = 0;
            *B(c->r[16] + 47) = 0;
        } else {
            ARG(0) = *H(c->r[16] + 24);
            *H(c->r[16] + 2) = 0;
            ARG(0) += 1;
            *H(c->r[16] + 24) = (uint16_t)ARG(0);
            *H(c->r[16]) = 0;
            *B(c->r[16] + 47) = 0;
        }
        call(c, f_088D821C, 0x088D75E4u);
    } else {
        ARG(0) = 0x08A3EB14u;
        *W(c->r[16] + 20) = ARG(0);
        *H(c->r[16] + 24) = 0;
        *H(c->r[16] + 2) = 0;
        *H(c->r[16]) = 0;
        *B(c->r[16] + 47) = 0;
    }
    c->r[16] = *W(c->r[29]);
    c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}



void f_088E4324(Cpu *c);
void f_088E43B0(Cpu *c);
void f_089F3470(Cpu *c);

/* (obj): every 30 frames (+6) an 0x088E4324 (2, -1) text: 0x089F3470 (.., 0, 9) and its 8 bytes
 * from the 0x08B03F18 row by +37 - 1 (or 0x08B03F50 when that is negative), +8 that index, and
 * 0x088E43B0. */
SFA_FUNC(088E4FF8, timed_text_row) {
    gaddr s4 = get_s(c, 4);
    gaddr s3 = get_s(c, 3);
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x30);
    ARG(1) = (uint32_t)S16(ARG(0) + 6) - 1;
    frame_keep_s(c, 16, 0);
    s0 = set_s(c, 0, ARG(0));
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 6) = (uint16_t)ARG(1);
    ARG(0) = (uint32_t)((int32_t)ARG(2) >> 16);
    frame_keep_s(c, 20, 1);
    frame_keep_s(c, 24, 2);
    frame_keep_s(c, 28, 3);
    frame_keep_s(c, 32, 4);
    frame_keep_ra(c, 36);
    {
        int wait = ARG(0) != 0;
        ARG(0) = 2;
        if (wait) goto done;
    }
    ARG(1) = 0xFFFFFFFFu; call(c, f_088E4324, 0x088E503Cu);
    s4 = set_s(c, 4, RESULT);
    ARG(0) = 0x1E;
    if (s4 != 0) {
        s2 = set_s(c, 2, *B(s0 + 37) - 1);
        s3 = set_s(c, 3, 7);
        s1 = set_s(c, 1, (uint32_t)((int32_t)(s2 << 24) >> 24));
        ARG(0) = s4;
        ARG(1) = 0;
        ARG(2) = 9; call(c, f_089F3470, 0x088E506Cu);
        ARG(2) = s1 + 0x31 + 0x08B03F18u;
        ARG(0) = 0x08B03F50u;
        do {
            ARG(1) = s3 + s4;
            if ((int32_t)s1 < 0) ARG(3) = (uint32_t)S8(s3 + ARG(0));
            else ARG(3) = (uint32_t)S8(ARG(2));
            *B(ARG(1)) = (uint8_t)ARG(3);
            s3 = set_s(c, 3, s3 - (1));
            ARG(2) -= 7;
        } while ((int32_t)s3 >= 0);
        *B(s4 + 8) = (uint8_t)s2;
        ARG(0) = s4; call(c, f_088E43B0, 0x088E50BCu);
        ARG(0) = 0x1E;
    }
    *H(s0 + 6) = (uint16_t)ARG(0);
done:
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_s(c, 24, 2);
    frame_take_s(c, 28, 3);
    frame_take_s(c, 32, 4);
    frame_take_ra(c, 36);
    frame_free(c, 0x30);
}



void f_088DD114(Cpu *c);
void f_088DD380(Cpu *c);
void f_088E499C(Cpu *c);
void f_089F3430(Cpu *c);
void f_089F3470(Cpu *c);

/* (state): every 0x088DD380 text slot up to 0x088DD114 cleared (0x089F3470, 4 bytes) and marked
 * 0x438; the state's +37..+40/+262 flags, the 0x08B03F18 line, +62 (0xC0) and +254 (8) cleared;
 * the 0x08B03EE0 header copied from 0x08A3ECD0 (or 0x08A3ED08 for kinds 4/5 or a 0x088DD114 count
 * of 4..5); then 0x088E499C. */
SFA_FUNC(088E49A4, text_slots_reset) {
    gaddr s5 = get_s(c, 5);
    gaddr s4 = get_s(c, 4);
    gaddr s3 = get_s(c, 3);
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x30);
    frame_keep_s(c, 16, 0);
    frame_keep_s(c, 20, 1);
    frame_keep_s(c, 24, 2);
    frame_keep_s(c, 28, 3);
    frame_keep_s(c, 32, 4);
    frame_keep_s(c, 36, 5);
    frame_keep_ra(c, 40);
    s0 = set_s(c, 0, ARG(0)); call(c, f_088DD114, 0x088E49CCu);
    s1 = set_s(c, 1, RESULT);
    s4 = set_s(c, 4, 5);
    s5 = set_s(c, 5, 0x08B03EE0u);
    if ((int32_t)s1 >= 0) {
        s3 = set_s(c, 3, 0x438);
        do {
            ARG(0) = s1; call(c, f_088DD380, 0x088E49ECu);
            s2 = set_s(c, 2, RESULT);
            ARG(0) = s2;
            if (s2 != 0) { ARG(1) = 0; ARG(2) = 4; call(c, f_089F3470, 0x088E4A04u); }
            s1 = set_s(c, 1, s1 - (1));
            *H(s2) = (uint16_t)s3;
        } while ((int32_t)s1 >= 0);
    }
    *B(s0 + 37) = 0;
    *B(s0 + 38) = 0;
    *B(s0 + 39) = 0;
    *B(s0 + 40) = 0;
    *B(s0 + 262) = 0;
    ARG(1) = 0;
    ARG(2) = 0x38;
    ARG(0) = 0x08B03F18u; call(c, f_089F3470, 0x088E4A38u);
    ARG(0) = s0 + 0x3E;
    ARG(1) = 0;
    ARG(2) = 0xC0; call(c, f_089F3470, 0x088E4A48u);
    ARG(0) = s0 + 0xFE;
    ARG(1) = 0;
    ARG(2) = 8; call(c, f_089F3470, 0x088E4A58u);
    s0 = set_s(c, 0, *B(s0 + 43));
    ARG(0) = 4;
    if (s0 == ARG(0) || s0 == s4) ARG(1) = 3;
    else {
        call(c, f_088DD114, 0x088E4A80u);
        ARG(0) = RESULT;
        ARG(2) = (int32_t)ARG(0) < 4;
        ARG(1) = 3;
        if (ARG(2) == 0) {
            ARG(1) = 7;
            ARG(0) = (int32_t)ARG(0) < 6;
            if (ARG(0) != 0) ARG(1) = s4;
        }
    }
    {
        int five = ARG(1) == s4;
        ARG(1) = 0x08A40000u;
        ARG(0) = s5;
        ARG(2) = 0x38;
        if (five) { ARG(1) = 0x08A3ED08u; call(c, f_089F3430, 0x088E4ABCu); }
        else { ARG(1) = 0x08A3ECD0u; call(c, f_089F3430, 0x088E4AD4u); }
    }
    call(c, f_088E499C, 0x088E4ADCu);
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_s(c, 24, 2);
    frame_take_s(c, 28, 3);
    frame_take_s(c, 32, 4);
    frame_take_s(c, 36, 5);
    frame_take_ra(c, 40);
    frame_free(c, 0x30);
}



void f_08821368(Cpu *c);
void f_088DD114(Cpu *c);
void f_088E4CF0(Cpu *c);

/* (a): with +37 rows (r = +37 - 1): 0x088DD114 (n) and 0x088E4CF0; for the 8 slots from 7 down
 * (0x08B03F50 their ids), the slot j with the same id as the 0x08B03EE0 entry (7 id + r) pairs
 * the bytes x (0x08B03F18 + 0x31 + r - 7 i) and y (0x08B03F18 + 7 j + r): past n with i also past
 * it a random -1/0/1 (0x08821368) to x and minus it to y; on stage 4/5 (+43) x clear made -1/1;
 * then x + y nonzero leaves the one set and makes the other its negative. The second entry is
 * the slot search's next step. */
static void row_pair_bias_run(Cpu *c, int mid) {
    if (mid) goto next_slot;
    c->r[29] -= 0x40;
    *W(c->r[29] + 36) = c->r[20];
    c->r[20] = *B(ARG(0) + 37);
    *W(c->r[29] + 20) = c->r[16];
    *W(c->r[29] + 24) = c->r[17];
    *W(c->r[29] + 28) = c->r[18];
    *W(c->r[29] + 32) = c->r[19];
    *W(c->r[29] + 40) = c->r[21];
    *W(c->r[29] + 44) = c->r[22];
    *W(c->r[29] + 48) = c->r[23];
    *W(c->r[29] + 52) = c->r[30];
    *W(c->r[29] + 56) = c->r[31];
    c->r[23] = ARG(0);
    if (c->r[20] == 0) goto out;
    c->r[19] = 7;
    c->r[20] -= 1; f_088DD114(c);
    c->r[21] = RESULT;
    ARG(0) = c->r[23]; f_088E4CF0(c);
    ARG(0) = 0x08B03EE0u;
    c->r[22] = 0x08B03F18u;
    c->r[18] = c->r[20] + 0x31 + c->r[22];
    c->r[16] = 0x08B03F50u;
    *W(c->r[29] + 16) = ARG(0);
    c->r[30] = 1;
    do {
        ARG(0) = (uint32_t)S8(c->r[19] + c->r[16]);
        ARG(1) = *W(c->r[29] + 16);
        ARG(2) = ARG(0) << 3;
        ARG(0) = (uint32_t)S8(ARG(2) - ARG(0) + c->r[20] + ARG(1));
        c->r[17] = 7;
        ARG(1) = c->r[17] + c->r[16];
        for (;;) {
            ARG(1) = (uint32_t)S8(ARG(1));
            if (ARG(1) == ARG(0)) { ARG(0) = c->r[17] << 3; break; }
next_slot:
            c->r[17] -= 1;
            int more = (int32_t)c->r[17] >= 0;
            ARG(1) = c->r[17] + c->r[16];
            if (!more) { c->r[17] = 0; ARG(0) = 0; break; }
        }
        ARG(1) = (int32_t)c->r[21] < (int32_t)c->r[17];
        ARG(0) -= c->r[17];
        c->r[17] = ARG(0) + c->r[20] + c->r[22];
        if (ARG(1) != 0) {
            ARG(0) = (int32_t)c->r[21] < (int32_t)c->r[19];
            if (ARG(0) != 0) {
                f_08821368(c);
                ARG(0) = (RESULT & 0x3) - 1;
                ARG(1) = (int32_t)ARG(0) < 2;
                if (ARG(1) == 0) ARG(0) = 0xFFFFFFFFu;
                *B(c->r[18]) = (uint8_t)ARG(0);
                ARG(0) = 0 - ARG(0);
                *B(c->r[17]) = (uint8_t)ARG(0);
            }
        }
        ARG(1) = *B(c->r[23] + 43);
        ARG(2) = 4;
        ARG(0) = (uint32_t)S8(c->r[18]);
        if (ARG(1) == ARG(2) || (ARG(2) = 5, ARG(1) == ARG(2))) {
            if (ARG(0) == 0) {
                ARG(0) = 0xFFFFFFFFu;
                *B(c->r[18]) = 0xFF;
                *B(c->r[17]) = (uint8_t)c->r[30];
                ARG(0) = (uint32_t)S8(c->r[18]);
            }
        }
        ARG(1) = (uint32_t)S8(c->r[17]);
        ARG(2) = ARG(0) + ARG(1);
        if (ARG(2) != 0) {
            int x0 = ARG(0) == 0;
            ARG(0) = 0 - ARG(0);
            if (!x0) *B(c->r[17]) = (uint8_t)ARG(0);
            else {
                int y0 = ARG(1) == 0;
                ARG(0) = 0 - ARG(1);
                if (!y0) *B(c->r[18]) = (uint8_t)ARG(0);
            }
        }
        c->r[19] -= 1;
        c->r[18] += 0xFFFFFFF9u;
    } while ((int32_t)c->r[19] >= 0);
out:
    c->r[16] = *W(c->r[29] + 20);
    c->r[17] = *W(c->r[29] + 24);
    c->r[18] = *W(c->r[29] + 28);
    c->r[19] = *W(c->r[29] + 32);
    c->r[20] = *W(c->r[29] + 36);
    c->r[21] = *W(c->r[29] + 40);
    c->r[22] = *W(c->r[29] + 44);
    c->r[23] = *W(c->r[29] + 48);
    c->r[30] = *W(c->r[29] + 52);
    c->r[31] = *W(c->r[29] + 56);
    c->r[29] += 0x40;
}

SFA_FUNC(088E4E4C, row_pair_bias) { row_pair_bias_run(c, 0); }

/* The slot search's next step (ARG(0) the id sought, s1 the slot), where the original loops. */
SFA_FUNC(088E4F00, row_pair_bias_next_slot) { row_pair_bias_run(c, 1); }



void f_088DD114(Cpu *c);
void f_088DDDA0(Cpu *c);
void f_088E4B08(Cpu *c);

/* (a): from 0x088DD114's count + 1 up to 7, each slot's 0x088E4B08 (a, n) into 0x088DDDA0 (n,
 * it). */
SFA_FUNC(088E4C80, slots_from_count) {
    frame_alloc(c, 0x20);
    frame_keep_s(c, 16, 0);
    frame_keep_s(c, 20, 1);
    frame_keep_s(c, 24, 2);
    frame_keep_ra(c, 28);
    set_s(c, 0, ARG(0));
    call(c, f_088DD114, 0x088E4C9Cu);
    for (set_s(c, 1, RESULT + 1); (int32_t)get_s(c, 1) < 8; set_s(c, 1, get_s(c, 1) + 1)) {
        set_s(c, 2, get_s(c, 1) & 0xFF);
        ARG(0) = get_s(c, 0); ARG(1) = get_s(c, 1);
        call(c, f_088E4B08, 0x088E4CBCu);
        ARG(0) = get_s(c, 2); ARG(1) = RESULT;
        call(c, f_088DDDA0, 0x088E4CC8u);
    }
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_s(c, 24, 2);
    frame_take_ra(c, 28);
    frame_free(c, 0x20);
}



void f_088DD114(Cpu *c);
void f_088DD23C(Cpu *c);
void f_088DDC30(Cpu *c);
void f_088DDD30(Cpu *c);
void f_088E4B08(Cpu *c);
void f_088DDC30(Cpu *c); void f_088DDD30(Cpu *c); void f_088E4B08(Cpu *c);

/* (p, i): the text of the i-th entry of p: one of the 42 of 20 bytes at 0x08A3ED44 by the byte
   at +64 of its 24-byte record, and the one at 0x08A3ED40 when the entry is not in use (+254) or
   the byte is past them. */
SFA_FUNC(088E4B08, entry_text) {
    gaddr p = ARG(0);
    uint32_t i = ARG(1);
    RETURN(0x08A3ED40u);
    if (S8(p + i + 254) != 0) {
        uint32_t v = *B(p + i * 24 + 64);
        if ((int32_t)v < 42) RETURN(v * 20 + 0x08A3ED44u);
    }
}

/* (p, n, x, y, a, b): the n-th line of a list of players at (x, y + 5): past the players there
   are (0x088DD114) a kept name, the entry's text when p's +45 is set and one of the fixed texts
   of 0x08A3F0D0 otherwise; among them the player's own name (0x088DD23C). A 0x40 frame keeping
   s0..s6. */
SFA_FUNC(088E4B5C, player_line_show) {
    gaddr p = ARG(0);
    uint32_t n = ARG(1);
    uint32_t sv[8];
    for (int i = 0; i < 7; i++) sv[i] = c->r[16 + i];
    sv[7] = c->r[31];
    gaddr sp = frame_alloc(c, 0x40);
    for (int i = 0; i < 7; i++) *W(sp + 32 + 4 * i) = sv[i];
    *W(sp + 60) = sv[7];
    uint32_t x = (uint32_t)(int32_t)(int16_t)ARG(2);
    uint32_t y = (uint32_t)(int32_t)(int16_t)(ARG(3) + 5);
    uint32_t a = c->r[8] & 0xFF, b = c->r[9] & 0xFF;
    c->r[19] = c->r[9]; c->r[18] = c->r[8]; c->r[20] = ARG(3); c->r[21] = ARG(2);
    c->r[16] = n; c->r[17] = p;
    f_088DD114(c);
    int32_t players = (int32_t)RESULT;
    c->r[21] = x; c->r[20] = y; c->r[19] = b; c->r[18] = a;
    if (players < (int32_t)n) {
        uint32_t text;

        c->r[22] = n & 0xFF;
        if (*B(p + 45) != 0) {
            ARG(0) = p; ARG(1) = n; f_088E4B08(c);
            text = RESULT;

        } else {
            text = *W(0x08A3F0D0u + ((n - (uint32_t)players) << 2) - 4);

        }
        ARG(3) = y; c->r[8] = b; c->r[9] = a;
        ARG(0) = n & 0xFF; ARG(1) = text; ARG(2) = x; f_088DDD30(c);
    } else {
        ARG(0) = n; f_088DD23C(c);
        ARG(3) = b; c->r[8] = a;
        ARG(0) = RESULT; ARG(1) = x; ARG(2) = y; f_088DDC30(c);
    }
    for (int i = 0; i < 7; i++) c->r[16 + i] = sv[i];
    c->r[31] = sv[7]; frame_free(c, 0x40);
}
