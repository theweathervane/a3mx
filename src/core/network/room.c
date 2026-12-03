/* The link's room: two of its menu's rows of steps (the room's players shown, the room waiting for
 * its players), the kept names looked after once a frame, packets sent and queued, whether everyone
 * in the room agrees, and the menu's row run by its number.
 *
 * A menu's record: +0 its step, +2 a second step, +4 frames, +12 an answer kept, +20 the screen it
 * goes to, +24 its row's count, +28 the partner, +32, +42 / +43 its choice's text, +44 / +54 the
 * players wanted, +47 cleared with the steps.
 * Written by reading the translations; checked against them by the snapshot test.
 */
#include "../object/step.h"
#include "../frames.h"
#include "../guest_mem.h"

#define LEAVE_SCREEN   0x08A3EB14u   /* the screen a menu leaves for */
#define CHOICE_TEXTS   0x08A3EA04u   /* u32 by +42 + +43 */
#define KEPT_NAMES     0x08B02EA8u   /* u32: the first kept name's record */
#define NAME_STRIP     0x08B02EC0u
#define NAME_GONE_TEXT 0x08A012DCu
#define PACKET_SIZES   0x08A3EC50u   /* u32 by a packet's kind (its header's +1, low 4 bits) */
#define MENU_ROW_STEPS 0x08A3F0F0u   /* the step routine by row, as PSP code addresses */

void f_088E3ED8(Cpu *c); void f_088E3FD0(Cpu *c); void f_088D6950(Cpu *c); void f_088E3F44(Cpu *c);
void f_088DD164(Cpu *c); void f_088DF778(Cpu *c); void f_088D68C8(Cpu *c); void f_088DD02C(Cpu *c);
void f_088DD114(Cpu *c); void f_088D5680(Cpu *c); void f_088DCB00(Cpu *c); void f_088DF208(Cpu *c);
void f_088E1444(Cpu *c); void f_088DD124(Cpu *c); void f_088DF754(Cpu *c); void f_088DC42C(Cpu *c);
void f_0880A6CC(Cpu *c); void f_089E4F28(Cpu *c); void f_088DD8AC(Cpu *c); void f_088DDA8C(Cpu *c);
void f_088E426C(Cpu *c); void f_088E1468(Cpu *c); void f_088E187C(Cpu *c); void f_088DD370(Cpu *c);
void f_088DD380(Cpu *c); void f_088D56C4(Cpu *c);

static void step_on(gaddr p) { *H(p) = (uint16_t)(*H(p) + 1); }

/* The menu leaves for LEAVE_SCREEN, its steps and count cleared. */
static void menu_leave(gaddr p) {
    *W(p + 20) = LEAVE_SCREEN;
    *H(p + 24) = 0; *H(p + 2) = 0; *H(p) = 0;
    *B(p + 47) = 0;
}

/* The row is over: its count goes on and the steps start again. */
static void row_over(gaddr p) {
    *H(p + 24) = (uint16_t)(*H(p + 24) + 1);
    *H(p + 2) = 0; *H(p) = 0;
    *B(p + 47) = 0;
}

/* The frames at +4 counted down; once they have run out the step moves on and 1 is given. */
static int count_down(gaddr p) {
    int32_t left = S16(p + 4);
    if (left > 0) { *H(p + 4) = (uint16_t)(left - 1); return 0; }
    step_on(p);
    return 1;
}

/* (menu): the room's players shown for a while: 0 starts (0x088E3ED8 with 0xFF, 0x1E0 frames) and
   goes straight on to 1, which waits for 0x088E3FD0; 2 shows the list while the frames run out; 3
   waits for 0x088E3F44; 4 keeps 0x088DD164's answer at +12 and ends the row. Past 4 0x088DF778 runs
   and the menu leaves. The link's own line is drawn every frame. */
SFA_FUNC(088D732C, room_shown_steps) {
    gaddr p = ARG(0);
    uint32_t step = *H(p);
    if (step >= 5) { f_088DF778(c); menu_leave(p); }
    else if (step <= 1) {
        if (step == 0) { ARG(0) = 0xFF; f_088E3ED8(c); *H(p + 4) = 0x1E0; step_on(p); }
        f_088E3FD0(c);
        if (RESULT != 0) step_on(p);
    } else if (step == 2) {
        ARG(0) = p; ARG(1) = 0; f_088D6950(c);
        int16_t t = (int16_t)(S16(p + 4) - 1);
        *H(p + 4) = (uint16_t)t;
        if (t == 0) step_on(p);
    } else if (step == 3) {
        f_088E3F44(c);
        if (RESULT != 0) step_on(p);
    } else {
        ARG(0) = 1; f_088DD164(c);
        *W(p + 12) = RESULT;
        row_over(p);
    }
    ARG(0) = p; f_088D68C8(c);
}

/* (menu): the room waits for its players: 0 starts (0x168 frames, 0x088DD02C, 0x088E3ED8 with 2) and
   goes on to 1, which with +44 set wants as many players as +54 says (else 0x088D5680 with
   0x81001003); 2 calls off a stranger's request (anyone but the partner at +28), and otherwise waits:
   with +32 clear not at all, with the partner's +144 at 4 for 0x168 frames, else until the frames run
   out and 0xB4 more; 3 lets those run out; 4 forgets the partner and closes (0x088E1444, 0x088DF754
   with 0x088DD124's answer, 0x088DC42C); 5 ends the row. Past 5 the menu leaves. The choice's text
   and the link's own line are drawn every frame. Closing may wait for the link's worker, so the frame
   and the caller's return address stay. */
SFA_FUNC(088DA414, room_wait_steps) {
    gaddr p = ARG(0), partner = *W(p + 28);
    uint32_t step = *H(p), back = return_address(c);
    int close = 0;
    frame_alloc(c, 0x40);
    if (step >= 6) menu_leave(p);
    else if (step <= 1) {
        if (step == 0) {
            *H(p) = 1;
            *H(p + 4) = 0x168;
            ARG(0) = 1; ARG(1) = 0x168; f_088DD02C(c);
            ARG(0) = 2; f_088E3ED8(c);
        }
        if (*B(p + 44) == 0) step_on(p);
        else {
            f_088DD114(c);
            int32_t n = (int32_t)RESULT;
            if (n < 1 || (uint32_t)n != *B(p + 54)) { ARG(0) = p; ARG(1) = 0x81001003u; f_088D5680(c); }
            else step_on(p);
        }
    } else if (step == 2) {
        f_088DCB00(c);
        gaddr who = RESULT;
        if (who != 0 && who != partner) { ARG(0) = who + 4; f_088DF208(c); *B(who + 154) = 0; }
        else if (*B(p + 32) == 0) { step_on(p); *H(p + 4) = 0; close = count_down(p); }
        else if (*W(partner + 144) == 4) { step_on(p); *H(p + 4) = 0x168; count_down(p); }
        else {
            int16_t t = (int16_t)(S16(p + 4) - 1);
            *H(p + 4) = (uint16_t)t;
            if (t == 0) { step_on(p); *H(p + 4) = 0xB4; count_down(p); }
        }
    } else if (step == 3) close = count_down(p);
    else if (step == 4) close = 1;
    else row_over(p);
    if (close) {
        *W(p + 28) = 0;
        f_088E1444(c);
        f_088DD124(c);
        ARG(0) = RESULT; f_088DF754(c);
        f_088DC42C(c);
        step_on(p);
        row_over(p);
    }
    ARG(0) = *W(CHOICE_TEXTS + (((uint32_t)*B(p + 42) + *B(p + 43)) << 2)); ARG(1) = 2; ARG(2) = 0x30; ARG(3) = 4; c->r[8] = 9;
    f_0880A6CC(c);
    ARG(0) = p; f_088D68C8(c);
    frame_free(c, 0x40);
    set_return_address(c, back);
}

/* The kept names, once a frame: a record still counting (+12) counts down; one no longer wanted (+13
   clear) has the name strip drawn with its "gone" text and is taken out (0x088DD8AC gives the next);
   one marked (+14) is drawn again. */
SFA_FUNC(088DDB78, kept_names_frame) {
    gaddr prev = 0, cur = *W(KEPT_NAMES);
    while (cur != 0) {
        int32_t t = S8(cur + 12);
        if (t > 0) { *B(cur + 12) = (uint8_t)(t - 1); prev = cur; cur = *W(cur); }
        else if (S8(cur + 13) == 0) {
            ARG(0) = NAME_STRIP; ARG(1) = NAME_GONE_TEXT; f_089E4F28(c);
            ARG(0) = cur; ARG(1) = prev; f_088DD8AC(c);
            cur = RESULT;
        } else {
            prev = cur;
            if (S8(cur + 14) != 0) { ARG(0) = cur; f_088DDA8C(c); }
            cur = *W(prev);
        }
    }
}

/* A packet's check (0x088E426C over the size its kind names) put in its header's +2. */
static void packet_check(Cpu *c, gaddr x) {
    gaddr head = x - 4;
    ARG(0) = x; ARG(1) = *W(PACKET_SIZES + (((uint32_t)*B(head + 1) & 0xF) << 2)); f_088E426C(c);
    *H(head + 2) = (uint16_t)RESULT;
}

/* (packet): a packet sent: its check filled in and its record (12 bytes before it) handed over. */
SFA_FUNC(088E43B0, packet_send) {
    gaddr x = ARG(0);
    packet_check(c, x);
    ARG(0) = x - 12; f_088E1468(c);
}

/* (packet, n): a packet waits to be sent with n (0xF0 when n is not above 0), its check filled in;
   without a packet the queue gets (0, 0). */
SFA_FUNC(088E43FC, packet_queue) {
    gaddr x = ARG(0);
    int32_t n = (int32_t)ARG(1);
    if (x == 0) { ARG(0) = 0; ARG(1) = 0; f_088E187C(c); return; }
    packet_check(c, x);
    ARG(0) = x - 12; ARG(1) = n < 1 ? 0xF0 : (uint32_t)n; f_088E187C(c);
}

/* 1 when every player of the room (0x088DD380, from the count down to 0) has the byte `off` equal to
   `want`; 0 when one differs or is missing. */
static uint32_t all_agree(Cpu *c, uint32_t want, uint32_t off) {
    f_088DD114(c);
    for (int32_t i = (int32_t)RESULT; i >= 0; i--) {
        ARG(0) = (uint32_t)i; f_088DD380(c);
        gaddr who = RESULT;
        if (who == 0 || *B(who + off) != want) return 0;
    }
    return 1;
}

/* (): 1 when every player's +3 is the same as this one's (0x088DD370). */
SFA_FUNC(088E456C, all_agree_3) {
    f_088DD370(c);
    RETURN(all_agree(c, *B(RESULT + 3), 3));
}

/* (v): 1 when every player's +2 is v, or this one's (0x088DD370) when v is 0. */
SFA_FUNC(088E45F0, all_agree_2) {
    uint32_t want = ARG(0) & 0xFF;
    if (want == 0) { f_088DD370(c); want = *B(RESULT + 2); }
    RETURN(all_agree(c, want, 2));
}

/* (menu): the menu's row by its first word: 0x14 and 0x64 leave (0x088D56C4); the others run the step
   MENU_ROW_STEPS has for them, when it has one. */
SFA_FUNC(088E696C, menu_row_run) {
    gaddr p = ARG(0);
    uint32_t row = *H(p);
    if (row == 0x64 || row == 0x14) { f_088D56C4(c); return; }
    uint32_t fn = *W(MENU_ROW_STEPS + (row << 2));
    if (fn == 0) return;
    uint32_t back = return_address(c);
    frame_alloc(c, 0x20);
    rt_call_indirect(c, fn);
    frame_free(c, 0x20);
    set_return_address(c, back);
}

/* ---- joining a room, a kept name drawn again, a packet's record ---- */

#define ROOM_NAMES     0x08A3E93Cu   /* u32 by +42 + +43 */
#define ROOM_KINDS     0x08A3EB38u   /* u32 by +44 */
#define LINK_ON        0x08E75B98u   /* u8 */

void f_088DC3D4(Cpu *c); void f_088DCD40(Cpu *c); void f_088DEB60(Cpu *c); void f_088DEC74(Cpu *c);
void f_088DC328(Cpu *c); void f_089F3470(Cpu *c); void f_088DC18C(Cpu *c);

/* (menu): the menu leaves for LEAVE_SCREEN, its steps and count cleared. */
SFA_FUNC(088D56C4, menu_leave_eb14) { menu_leave(ARG(0)); }

/* (menu): a room joined, a step at a time: 0 starts the link (0x088DC3D4; then LINK_ON, 0x088E3ED8
   with 3 and the session torn down) and goes straight on to 1, which asks for the room the choices
   name (0x088DEB60); 2 waits for it (0x088DEC74); 3 waits for 0x088E3F44; 4 empties the peer list and
   ends the row. A failure goes to 0x088D5680 with its answer; past 4 the menu leaves. The choice's text and the
   link's own line are drawn every frame. */
SFA_FUNC(088D6F68, room_join_steps) {
    gaddr p = ARG(0);
    uint32_t step = *H(p);
    ARG(0) = step;   /* what the step routines below find in a0, as the PSP code leaves it */
    if (step >= 5) menu_leave(p);
    else if (step <= 1) {
        int ask = 1;
        if (step == 0) {
            f_088DC3D4(c);
            if ((int32_t)RESULT < 0) { ARG(1) = RESULT; ARG(0) = p; f_088D5680(c); ask = 0; }
            else {
                *B(LINK_ON) = 1;
                ARG(0) = 3; f_088E3ED8(c);
                f_088DCD40(c);
                step_on(p);
            }
        }
        if (ask) {
            step_on(p);
            ARG(0) = *W(ROOM_NAMES + (((uint32_t)*B(p + 42) + *B(p + 43)) << 2));
            ARG(1) = *W(ROOM_KINDS + ((uint32_t)*B(p + 44) << 2));
            f_088DEB60(c);
            if (RESULT != 0) { ARG(1) = RESULT; ARG(0) = p; f_088D5680(c); }
        }
    } else if (step == 2) {
        f_088DEC74(c);
        int32_t r = (int32_t)RESULT;
        if (r == 0) step_on(p);
        else if (r < 0) { ARG(1) = RESULT; ARG(0) = p; f_088D5680(c); }
    } else if (step == 3) {
        f_088E3F44(c);
        if (RESULT != 0) step_on(p);
    } else {
        f_088DC328(c);
        row_over(p);
    }
    ARG(0) = *W(CHOICE_TEXTS + (((uint32_t)*B(p + 42) + *B(p + 43)) << 2)); ARG(1) = 2; ARG(2) = 0x30; ARG(3) = 4; c->r[8] = 9;
    f_0880A6CC(c);
    ARG(0) = p; f_088D68C8(c);
}

/* (record): a kept name with a text (+8) has its buffer (+4) cleared and the name drawn again into it,
   and +14 cleared. */
SFA_FUNC(088DDA8C, name_record_redraw) {
    gaddr rec = ARG(0);
    if (rec == 0 || *W(rec + 8) == 0) return;
    if (*W(rec + 4) != 0) {
        ARG(0) = *W(rec + 4); ARG(1) = 0; ARG(2) = 0x1020; f_089F3470(c);
        ARG(0) = (*W(rec + 4) & 0xFFFFFFE0u) + 0x20; ARG(1) = *W(rec + 8); f_089E4F28(c);
    }
    *B(rec + 14) = 0;
}

/* (kind, v): a packet's record: the size the kind names and a twelve-byte header, cleared, with v at
   +4, 0xAC at +8 and the kind at +9. Gives the place past the header (12 when there was no room). */
SFA_FUNC(088E4324, packet_record_new) {
    uint32_t kind = ARG(0) & 0xFF, v = ARG(1);
    uint32_t size = *W(PACKET_SIZES + ((kind & 0xF) << 2)) + 0xC;
    ARG(0) = size; f_088DC18C(c);
    gaddr rec = RESULT;
    if (rec != 0) {
        ARG(0) = rec; ARG(1) = 0; ARG(2) = size; f_089F3470(c);
        *W(rec + 4) = v;
        *B(rec + 9) = (uint8_t)kind;
        *B(rec + 8) = 0xAC;
    }
    RETURN(rec + 0xC);
}

/* ---- making a room, and the list of its players ---- */

#define LIST_LABEL_1   0x08A01030u
#define LIST_LABEL_2   0x08A01038u
#define LIST_LABEL_3   0x08A01040u
#define LIST_LABEL_4   0x08A01044u
#define MARKED         0xA           /* the look of our own line */

void f_088DD23C(Cpu *c); void f_088DF2F4(Cpu *c); void f_088DEEC4(Cpu *c); void f_088DEFD8(Cpu *c);
void f_088E40D8(Cpu *c); void f_088E4B5C(Cpu *c);

/* (menu): a room made, a step at a time: 0 starts (every socket closed, 0x168 frames) and goes
   straight on to 1, which makes the room under our own name (0x088DD23C, 0x088DF2F4 into a name in
   the frame, 0x088DEEC4); 2 waits for it (0x088DEFD8); 3 lets the frames run out when +44 is 1 and
   goes on to 4, which waits for 0x088E3F44; 5 ends the row. A failure goes to 0x088D5680 with it;
   past 5 the menu leaves. The choice's text and the link's own line are drawn every frame. The name
   is made in the frame, so it stays. */
SFA_FUNC(088D715C, room_make_steps) {
    gaddr p = ARG(0);
    uint32_t step = *H(p);
    ARG(0) = step < 6;   /* what the step routines below find in a0, as the PSP code leaves it */
    frame_alloc(c, 0x40);
    gaddr name = frame_at(c, 0x20);
    if (step >= 6) menu_leave(p);
    else if (step <= 1) {
        if (step == 0) { f_088DF778(c); step_on(p); *H(p + 4) = 0x168; }
        step_on(p);
        ARG(0) = 0; f_088DD23C(c);
        ARG(0) = name; ARG(1) = RESULT; f_088DF2F4(c);
        ARG(0) = name; ARG(1) = 0; f_088DEEC4(c);
        if (RESULT != 0) { ARG(0) = p; ARG(1) = RESULT; f_088D5680(c); }
    } else if (step == 2) {
        f_088DEFD8(c);
        int32_t r = (int32_t)RESULT;
        if (r == 0) step_on(p);
        else if (r < 0) { ARG(0) = p; ARG(1) = (uint32_t)r; f_088D5680(c); }
    } else if (step <= 4) {
        int wait = 1;
        if (step == 3) {
            int32_t t = *B(p + 44) == 1 ? S16(p + 4) : 0;
            if (t != 0) { *H(p + 4) = (uint16_t)(t - 1); wait = 0; }
            else *H(p) = 4;
        }
        if (wait) {
            f_088E3F44(c);
            if (RESULT != 0) step_on(p);
        }
    } else row_over(p);
    ARG(0) = *W(CHOICE_TEXTS + (((uint32_t)*B(p + 42) + *B(p + 43)) << 2)); ARG(1) = 2; ARG(2) = 0x30; ARG(3) = 4; c->r[8] = 9;
    f_0880A6CC(c);
    ARG(0) = p; f_088D68C8(c);
    frame_free(c, 0x40);
}

/* A label of the list: lit (0x0880A6CC) while the list is chosen, plain (0x088E40D8) while not. */
static void list_label(Cpu *c, uint32_t sel, uint32_t text, uint32_t size, uint32_t x, uint32_t y, uint32_t look) {
    ARG(0) = text; ARG(1) = size; ARG(2) = x; ARG(3) = y; c->r[8] = look;
    if (sel != 0) f_0880A6CC(c); else f_088E40D8(c);
}

/* A player's line (0x088E4B5C): player n of the room at x, our own marked. */
static void player_line(Cpu *c, gaddr p, uint32_t n, uint32_t x, uint32_t y, uint32_t colour, uint32_t mine) {
    ARG(0) = p; ARG(1) = n; ARG(2) = x; ARG(3) = y; c->r[8] = colour; c->r[9] = mine == n ? MARKED : 0;
    f_088E4B5C(c);
}

/* (menu, sel): the list of a room's players: two labels with their lines, a third label, and in the
   rooms for three (+42 at 2 or 3) with two players or more a fourth label and the third line. The
   menu's +56 keeps sel and its +57 the lines' colour (0x10 while chosen, 0x13 while not). */
SFA_FUNC(088D6950, room_players_list) {
    gaddr p = ARG(0);
    uint32_t sel = ARG(1);
    f_088DD124(c);
    uint32_t mine = RESULT, y = sel + 0x5E, colour = sel != 0 ? 0x10 : 0x13;
    list_label(c, sel, LIST_LABEL_1, 1, 0x3C, y - 0x10, 4);
    player_line(c, p, 0, 8, y + 5, colour, mine);
    list_label(c, sel, LIST_LABEL_2, 1, 0x10C, y - 0x10, 4);
    player_line(c, p, 1, 0xD8, y + 5, colour, mine);
    list_label(c, sel, LIST_LABEL_3, 2, 0xB0, y + 3, 9);
    uint32_t kind = *B(p + 42);
    if (kind == 3 || kind == 2) {
        f_088DD114(c);
        y += 0x29;
        if ((int32_t)RESULT >= 2) {
            list_label(c, sel, LIST_LABEL_4, 1, 0xA4, y - 0x10, 4);
            player_line(c, p, 2, 0x70, y + 5, 0x13, mine);
        }
    }
    *B(p + 56) = (uint8_t)sel;
    *B(p + 57) = (uint8_t)colour;
}

/* ---- the disconnect ---- */

#define DISCONNECT_TEXT 0x08A0104Cu

void f_088DECF4(Cpu *c); void f_088DEDE4(Cpu *c); void f_088E0C48(Cpu *c); void f_088DC0E0(Cpu *c);
void f_088DC42C(Cpu *c); void f_088E35B8(Cpu *c);

/* (menu): the network's disconnect, a step each frame: 0 the game leaves the link and 0x088E3ED8 (6);
   1 the worker and every socket stopped; 2 once 0x088DECF4 succeeds 300 frames start; 3 they count down
   while 0x088DEDE4 still reports something; 4 waits for them to drop below 121; 5 the session and peers
   torn down and the row ended; past that the menu leaves. With +8 set its text is drawn. Stopping the
   worker waits, so the frame and the caller's return address stay. */
SFA_FUNC(088D7614, net_disconnect_step) {
    gaddr o = ARG(0);
    uint32_t back = return_address(c);
    frame_alloc(c, 0x30);
    switch (*H(o)) {
    case 0: f_088E35B8(c); ARG(0) = 6; f_088E3ED8(c); step_on(o); break;
    case 1: f_088E1444(c); f_088E0C48(c); f_088DF778(c); step_on(o); break;
    case 2:
        f_088DECF4(c);
        if (RESULT == 0) { *H(o + 4) = 0x12C; step_on(o); }
        break;
    case 3: {
        int32_t t = S16(o + 4);
        if (t > 0) *H(o + 4) = (uint16_t)(t - 1);
        ARG(0) = (uint32_t)(t - 1); f_088DEDE4(c);
        if ((int32_t)RESULT <= 0) step_on(o);
        break;
    }
    case 4: {
        int32_t t = S16(o + 4);
        if (t < 121) step_on(o); else *H(o + 4) = (uint16_t)(t - 1);
        break;
    }
    case 5: f_088DCD40(c); f_088DC42C(c); f_088DC0E0(c); row_over(o); break;
    default: menu_leave(o); break;
    }
    if (*W(o + 8) != 0) { ARG(0) = DISCONNECT_TEXT; ARG(1) = 2; ARG(2) = 0x98; ARG(3) = 4; ARG(4) = 9; f_0880A6CC(c); }
    frame_free(c, 0x30);
    set_return_address(c, back);
}

/* ---- a request to another player ---- */

#define ROOM_PADS      0x08E75BA0u   /* three pads of 44 bytes; +12 what was newly pressed */
#define REFUSED        0x81001003u

void f_088DF188(Cpu *c); void f_088DCE6C(Cpu *c); void f_0880E788(Cpu *c); void f_088DDC30(Cpu *c);
void f_088E3F98(Cpu *c); void f_088DC7E8(Cpu *c); void f_0887C4CC(Cpu *c);

/* What any of the three pads newly pressed. */
static uint32_t room_pressed(void) { return *W(ROOM_PADS + 12) | *W(ROOM_PADS + 56) | *W(ROOM_PADS + 100); }

static void room_cue(Cpu *c, uint32_t n) { ARG(0) = 0; ARG(1) = n; ARG(2) = 0xC0; f_0887C4CC(c); }

/* The row moved by `by` and the steps started again. */
static void row_to(gaddr p, int by) {
    *H(p + 2) = 0;
    *H(p + 24) = (uint16_t)(*H(p + 24) + by);
    *H(p) = 0;
    *B(p + 47) = 0;
}

/* The request while it stands, by the other player's state (+144), once anyone else's request has been
   called off: gone (+152 clear) or state 4 ends it (step 0x14 with 0x13 at +16); 0 and 1 are refused;
   2 waits, and 3 too until the button 0x80 asks again (0x088DF188, giving up after four failures; the
   cue 0x39); the wait (+6) ends with the cue 0x2F and step 0x14, as the button 0x100 does; 5 accepts
   (0x088DCE6C, the other's +154 at 2) and moves on for the kinds 0 - 2 of +44. */
static void request_standing(Cpu *c, gaddr p, gaddr other) {
    f_088DCB00(c);
    gaddr who = RESULT;
    if (who != 0 && who != other) { ARG(0) = who + 4; f_088DF208(c); *B(who + 154) = 0; }
    if (S16(other + 152) == 0) { *H(p) = 0x14; *W(p + 16) = 0x13; return; }
    uint32_t state = *W(other + 144);
    if (state >= 6) return;
    if (state == 0 || state == 1) { ARG(0) = p; ARG(1) = REFUSED; f_088D5680(c); return; }
    if (state == 4) { *H(p) = 0x14; *W(p + 16) = 0x13; return; }
    if (state == 5) {
        ARG(0) = other + 4; f_088DCE6C(c);
        *B(other + 154) = 2;
        if (*B(p + 44) < 3) step_on(p);
        return;
    }
    if (state == 3 && ((room_pressed() & 0x80) || (int32_t)*H(p + 2) > 0)) {
        ARG(0) = other + 4; f_088DF188(c);
        if ((int32_t)RESULT < 0) {
            *H(p + 2) = (uint16_t)(*H(p + 2) + 1);
            if (*H(p + 2) >= 4) { *H(p) = 0x14; *H(p + 2) = 0; }
        }
        if (room_pressed() & 0x80) room_cue(c, 0x39);
        return;
    }
    int32_t wait = S16(p + 6);
    *H(p + 4) = 0;
    if (wait > 0 && !(room_pressed() & 0x100)) *H(p + 6) = (uint16_t)(wait - 1);
    else { room_cue(c, 0x2F); *B(p + 32) = 0; *H(p) = 0x14; }
}

/* (menu): a request to the player at +28. Steps 0 and 1 set it up (0x168 frames at +4 and +6, 5 at
   +16, 0x088E3ED8 with 4 when +32 is set and 7 when not) and go straight on to 2, the request standing,
   with a box and the other's name while 0x088E3FD0 agrees; 3 waits for 0x088E3F44 and goes back a row
   for the kind 1 of +44; 4 ends the row. The steps from 0x14 call it off: 0x14 cancels (and takes the
   other out of the list for the kind 1), 0x15 waits 0xB4 frames or, in the last 150, for the button
   0x100; 0x16 waits for 0x088E3F44; 0x17 goes back a row. Any other step leaves. The choice's text and
   the link's own line are drawn every frame. */
SFA_FUNC(088D97D4, request_steps) {
    gaddr p = ARG(0), other = *W(p + 28);
    uint32_t step = *H(p);
    if (step <= 2) {
        if (step != 2) {
            if (step == 0) { *H(p) = 1; *H(p + 4) = 0x168; *H(p + 6) = 0x168; }
            step_on(p);
            *H(p + 2) = 0;
            *W(p + 16) = 5;
            ARG(0) = *B(p + 32) != 0 ? 4 : 7; f_088E3ED8(c);
        }
        request_standing(c, p, other);
        f_088E3FD0(c);
        if (RESULT != 0) {
            ARG(0) = 0x6D; ARG(1) = 0x7C; ARG(2) = 0x113; ARG(3) = 0x92; ARG(4) = 0xA0800080u; ARG(5) = 0x13; f_0880E788(c);
            ARG(0) = other + 4; ARG(1) = 0x70; ARG(2) = 0x84; ARG(3) = 0; ARG(4) = 0x13; f_088DDC30(c);
            ARG(0) = 1; f_088E3F98(c);
        }
    } else if (step == 3) {
        f_088E3F44(c);
        if (RESULT != 0) { if (*B(p + 44) == 1) row_to(p, -1); else step_on(p); }
    } else if (step == 4) row_to(p, 1);
    else if (step == 0x14) {
        ARG(0) = other + 4; f_088DF208(c);
        *B(other + 154) = 0;
        uint32_t kind = *B(p + 44);
        *W(p + 28) = 0;
        if (kind == 1) { ARG(0) = other; f_088DC7E8(c); }
        f_088DCD40(c);
        *H(p + 4) = 0xB4;
        if (*B(p + 32) != 0) { ARG(0) = *W(p + 16); f_088E3ED8(c); }
        else step_on(p);
        *W(p + 16) = 0;
        step_on(p);
    } else if (step == 0x15) {
        ARG(0) = 1; f_088E3F98(c);
        int16_t t = (int16_t)(S16(p + 4) - 1);
        *H(p + 4) = (uint16_t)t;
        if (t == 0) step_on(p);
        else if (S16(p + 4) < 150 && (room_pressed() & 0x100)) { room_cue(c, 0x2F); step_on(p); }
    } else if (step == 0x16) {
        f_088E3F44(c);
        if (RESULT != 0) step_on(p);
    } else if (step == 0x17) row_to(p, -1);
    else menu_leave(p);
    ARG(0) = *W(CHOICE_TEXTS + (((uint32_t)*B(p + 42) + *B(p + 43)) << 2)); ARG(1) = 2; ARG(2) = 0x30; ARG(3) = 4; c->r[8] = 9;
    f_0880A6CC(c);
    ARG(0) = p; f_088D68C8(c);
}

/* ---- our own two bytes sent, and the menu's frame ---- */

void f_088E696C(Cpu *c); void f_088D732C(Cpu *c);

/* Our own record's +3 above its +2 sent as a kind-0 packet with 0xF0. */
static void own_bytes_send(Cpu *c, gaddr own, gaddr packet) {
    *W(packet) = ((uint32_t)*B(own + 3) << 16) + *B(own + 2);
    ARG(0) = packet; ARG(1) = 0xF0; f_088E43FC(c);
}

/* (v): our own +2 becomes v, and our two bytes are sent. */
SFA_FUNC(088E448C, own_byte_2_send) {
    uint32_t v = ARG(0);
    f_088DD370(c);
    gaddr own = RESULT;
    ARG(0) = 0; ARG(1) = 0xFFFFFFFFu; f_088E4324(c);
    *B(own + 2) = (uint8_t)v;
    own_bytes_send(c, own, RESULT);
}

/* Our own +3 counts on, and our two bytes are sent. */
SFA_FUNC(088E450C, own_byte_3_next_send) {
    f_088DD370(c);
    gaddr own = RESULT;
    ARG(0) = 0; ARG(1) = 0xFFFFFFFFu; f_088E4324(c);
    *B(own + 3) = (uint8_t)(*B(own + 3) + 1);
    own_bytes_send(c, own, RESULT);
}

/* (menu): the menu's frame: its own row (menu_row_run) for the roles 2 and 4, else the room shown; then
   the choice's text. */
SFA_FUNC(088D7468, menu_frame_by_43) {
    gaddr p = ARG(0);
    uint32_t role = *B(p + 43);
    ARG(0) = p;
    if (role == 2 || role == 4) f_088E696C(c); else f_088D732C(c);
    ARG(0) = *W(CHOICE_TEXTS + (((uint32_t)*B(p + 42) + *B(p + 43)) << 2)); ARG(1) = 2; ARG(2) = 0x30; ARG(3) = 4; c->r[8] = 9;
    f_0880A6CC(c);
}


/* (rec): set up: +20 points at 0x08A3EB2C, +0, +2, +24 and +47 cleared. */
SFA_FUNC(088D56E4, rec_reset_eb2c) {
    gaddr r = ARG(0);
    *W(r + 20) = 0x08A3EB2Cu;
    *H(r + 24) = 0; *H(r + 2) = 0; *H(r) = 0;
    *B(r + 47) = 0;
}



void f_088DD114(Cpu *c);
void f_088DD124(Cpu *c);
void f_088DD370(Cpu *c);
void f_088DD380(Cpu *c);

/* (kind): 1 when the entries all have that kind (their +2; 0 means the kind of 0x088DD370's answer):
 * with 0x088DD124 answering, entry 0x088DD380 (0) alone, else each of the 0x088DD114 entries from the
 * last down; 0 for a missing entry or another kind (s0, s1 kept, 0x20 frame). */
SFA_FUNC(088E4684, entries_all_kind) {
    frame_s0_s1_save(c);
    gaddr o, p;
    p = ARG(0) & 0xFF;
    if (p == 0) {
        call(c, f_088DD370, 0x088E46A8u);
        p = *B(RESULT + 2);
    }
    call(c, f_088DD124, 0x088E46B4u);
    if (RESULT != 0) {
        ARG(0) = 0; call(c, f_088DD380, 0x088E46C4u);
        ARG(0) = RESULT;
        if (ARG(0) == 0) { RETURN(0); tail_s0_s1(c); return; }
        ARG(0) = *B(ARG(0) + 2);
        RETURN(ARG(0) ^ p);
        RETURN(RESULT < 1u);
        tail_s0_s1(c); return;
    }
    call(c, f_088DD114, 0x088E46F8u);
    o = RESULT;
    while ((int32_t)o > 0) {
        ARG(0) = o; call(c, f_088DD380, 0x088E470Cu);
        ARG(0) = RESULT;
        if (ARG(0) == 0) { RETURN(0); tail_s0_s1(c); return; }
        ARG(0) = *B(ARG(0) + 2);
        int other = ARG(0) != p;
        o -= 1;
        if (other) { RETURN(0); tail_s0_s1(c); return; }
    }
    RETURN(1);
    tail_s0_s1(c);
}



void f_088DDCBC(Cpu *c);

/* (id, data): the link slot for id (0x088DDCBC), when free (+14 clear), taken (+14 1, +12 2, +8
 * the data). */
SFA_FUNC(088DDDA0, link_slot_take) {
    frame_alloc(c, 0x20);
    frame_keep_s(c, 16, 0);
    set_s(c, 0, ARG(1));   /* s0 as kept_name (a piece) leaves it */
    frame_keep_ra(c, 20);
    ARG(0) &= 0xFF;
    call(c, f_088DDCBC, 0x088DDDB8u);
    ARG(0) = RESULT;
    if (ARG(0) != 0) {
        ARG(1) = (uint32_t)S8(ARG(0) + 14);
        int used = ARG(1) != 0;
        ARG(1) = 1;
        if (!used) {
            ARG(2) = 2;
            *B(ARG(0) + 14) = (uint8_t)ARG(1);
            *B(ARG(0) + 12) = (uint8_t)ARG(2);
            *W(ARG(0) + 8) = get_s(c, 0);
        }
    }
    frame_take_s(c, 16, 0);
    frame_take_ra(c, 20);
    frame_free(c, 0x20);
}



void f_0880A6CC(Cpu *c);
void f_088D68C8(Cpu *c);

/* (tail, s0 the link screen): its counter (+0) on, its message (0x08A3EA04 by +42 + +43, at 0x30, 4)
 * drawn and 0x088D68C8; s0..s3 and ra restored from the 0x40 frame. */
SFA_FUNC(088DA4EC, link_message_tail) {
    ARG(0) = *H(c->r[16]) + 1;
    *H(c->r[16]) = (uint16_t)ARG(0);
    ARG(0) = *B(c->r[16] + 42);
    ARG(1) = *B(c->r[16] + 43);
    ARG(2) = 0x08A40000u;
    ARG(0) = (ARG(0) + ARG(1)) << 2;
    ARG(1) = 0x08A3EA04u;
    ARG(0) = *W(ARG(0) + ARG(1));
    ARG(1) = 2; ARG(2) = 0x30; ARG(3) = 4; c->r[8] = 9;
    call(c, f_0880A6CC, 0x088DA658u);
    ARG(0) = c->r[16]; call(c, f_088D68C8, 0x088DA660u);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[19] = *W(c->r[29] + 44);
    c->r[31] = *W(c->r[29] + 48);
    c->r[29] += 0x40;
}



void f_08813770(Cpu *c);
void f_08814134(Cpu *c);
void f_08814320(Cpu *c);
void f_08814574(Cpu *c);
void f_088DC0E0(Cpu *c);
void f_088DF754(Cpu *c);
void f_088E0C48(Cpu *c);

/* (tail, s0 the link session): unless +36 is set 0x088E0C48 and its two buffers (+12 / +16) freed
 * (0x088DF754); the page (+0) on, slots and portraits freed, 0x08813770, 0x088DC0E0, the page on
 * again then reset with +24 counted on and +2 / +47 cleared; s0 and ra restored from the 0x20
 * frame. */
SFA_FUNC(088D7814, link_close_tail) {
    ARG(0) = (uint32_t)S8(c->r[16] + 36);
    if (ARG(0) == 0) {
        call(c, f_088E0C48, 0x088D7828u);
        ARG(0) = *W(c->r[16] + 12); call(c, f_088DF754, 0x088D7830u);
        ARG(0) = *W(c->r[16] + 16); call(c, f_088DF754, 0x088D7838u);
    }
    ARG(0) = *H(c->r[16]) + 1;
    *H(c->r[16]) = (uint16_t)ARG(0);
    call(c, f_08814134, 0x088D784Cu);
    call(c, f_08814574, 0x088D7854u);
    call(c, f_08814320, 0x088D785Cu);
    call(c, f_08813770, 0x088D7864u);
    call(c, f_088DC0E0, 0x088D786Cu);
    ARG(0) = *H(c->r[16]) + 1;
    *H(c->r[16]) = (uint16_t)ARG(0);
    ARG(0) = *H(c->r[16] + 24);
    *H(c->r[16] + 2) = 0;
    ARG(0) += 1;
    *H(c->r[16] + 24) = (uint16_t)ARG(0);
    *H(c->r[16]) = 0;
    *B(c->r[16] + 47) = 0;
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_0880A6CC(Cpu *c);
void f_0880E788(Cpu *c);
void f_088D68C8(Cpu *c);
void f_088DDC30(Cpu *c);
void f_088E3F98(Cpu *c);
void f_088E3FD0(Cpu *c);

/* (tail, s0 the menu, s1 the box): +0 on; with 0x088E3FD0 set the frame (0x0880E788), the box
 * (0x088DDC30) and 0x088E3F98 (1); then the 0x08A3EA04 text by +42 + +43 drawn and 0x088D68C8; s0..s2
 * and ra restored from the 0x30 frame. */
SFA_FUNC(088D9A48, menu_box_tail) {
    ARG(0) = *H(c->r[16]) + 1;
    *H(c->r[16]) = (uint16_t)ARG(0);
    call(c, f_088E3FD0, 0x088D9A84u);
    int show = RESULT != 0;
    c->r[8] = 0xA0800000u;
    if (show) {
        ARG(0) = 0x6D; ARG(1) = 0x7C; ARG(2) = 0x113; ARG(3) = 0x92; c->r[9] = 0x13;
        c->r[8] += 0x80; call(c, f_0880E788, 0x088D9AA8u);
        ARG(0) = c->r[17] + 4; ARG(1) = 0x70; ARG(2) = 0x84; ARG(3) = 0;
        ARG(4) = 0x13; call(c, f_088DDC30, 0x088D9AC0u);
        ARG(0) = 1; call(c, f_088E3F98, 0x088D9AC8u);
    }
    ARG(0) = *B(c->r[16] + 42);
    ARG(1) = *B(c->r[16] + 43);
    ARG(2) = 0x08A40000u;
    ARG(0) = (ARG(0) + ARG(1)) << 2;
    ARG(1) = ARG(2) + 0xFFFFEA04u;
    ARG(0) += ARG(1);
    ARG(0) = *W(ARG(0));
    ARG(1) = 2; ARG(2) = 0x30; ARG(3) = 4; c->r[8] = 9;
    call(c, f_0880A6CC, 0x088D9CB0u);
    ARG(0) = c->r[16]; call(c, f_088D68C8, 0x088D9CB8u);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}



void f_0880A6CC(Cpu *c);
void f_088D5680(Cpu *c);
void f_088D68C8(Cpu *c);
void f_088DCD40(Cpu *c);
void f_088DEB60(Cpu *c);
void f_088E3ED8(Cpu *c);

/* The 0x08A3EA04 menu text by +42 + +43 drawn at (2, 0x30, 4, 9). */
static void menu_box_text(Cpu *c, uint32_t b) {
    ARG(0) = *B(c->r[16] + 42);
    ARG(1) = *B(c->r[16] + 43);
    ARG(2) = 0x08A40000u;
    ARG(0) = (ARG(0) + ARG(1)) << 2;
    ARG(1) = ARG(2) + 0xFFFFEA04u;
    ARG(0) += ARG(1);
    ARG(0) = *W(ARG(0));
    ARG(1) = 2; ARG(2) = 0x30; ARG(3) = 4; c->r[8] = 9;
    c->r[31] = b; f_0880A6CC(c);
}

/* (tail, s0 the box): 0x08E75B98 set, 0x088E3ED8 (3), 0x088DCD40, +0 on twice, 0x088DEB60 with the
 * 0x08A3E93C / 0x08A3EB38 entries by +42..+44 (0x088D5680 when set), the box text and 0x088D68C8; s0
 * and ra restored from the 0x30 frame. */
SFA_FUNC(088D6FD0, menu_box_open_tail) {
    ARG(0) = 1;
    ARG(1) = 0x08E70000u;
    *B(ARG(1) + 23448) = (uint8_t)ARG(0);
    ARG(0) = 3; call(c, f_088E3ED8, 0x088D6FE4u);
    call(c, f_088DCD40, 0x088D6FECu);
    ARG(0) = *H(c->r[16]) + 1;
    *H(c->r[16]) = (uint16_t)ARG(0);
    ARG(1) = 0x08A3E93Cu;
    ARG(0) = 0x08A3EB38u;
    ARG(2) = *H(c->r[16]);
    ARG(3) = *B(c->r[16] + 42);
    c->r[8] = *B(c->r[16] + 43);
    ARG(2) += 1;
    *H(c->r[16]) = (uint16_t)ARG(2);
    ARG(2) = (ARG(3) + c->r[8]) << 2;
    ARG(3) = *B(c->r[16] + 44);
    ARG(1) = ARG(2) + ARG(1);
    ARG(2) = ARG(3) << 2;
    ARG(1) = *W(ARG(1));
    ARG(0) = ARG(2) + ARG(0);
    ARG(2) = *W(ARG(0));
    ARG(0) = ARG(1);
    ARG(1) = ARG(2); call(c, f_088DEB60, 0x088D705Cu);
    ARG(1) = RESULT;
    if (ARG(1) != 0) { ARG(0) = c->r[16]; call(c, f_088D5680, 0x088D7070u); }
    menu_box_text(c, 0x088D7144u);
    ARG(0) = c->r[16]; call(c, f_088D68C8, 0x088D714Cu);
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}



void f_08813770(Cpu *c);
void f_08814134(Cpu *c);
void f_08814320(Cpu *c);
void f_08814574(Cpu *c);
void f_088DC0E0(Cpu *c);
void f_088DF754(Cpu *c);
void f_088E0C48(Cpu *c);
void f_088E35B8(Cpu *c);

/* (screen): its step (+0): 0 0x088E35B8; 1 (with +36 clear 0x088E0C48 and the +12/+16
 * 0x088DF754s) then on as 2; 2 the five draw calls (0x08814134, 0x08814574, 0x08814320, 0x08813770,
 * 0x088DC0E0) and on as 3; 3 the page (+24) on and the steps cleared; else back to the first page
 * (+20 0x08A3EB14). */
SFA_FUNC(088D77B4, screen_page_steps) {
    frame_alloc(c, 0x20);
    frame_keep_s(c, 16, 0);
    gaddr s0 = set_s(c, 0, ARG(0));
    ARG(0) = *H(s0);
    frame_keep_ra(c, 20);
    ARG(1) = (int32_t)ARG(0) < 2;
    {
        int low = ARG(1) != 0;
        ARG(1) = (int32_t)ARG(0) < 3;
        if (!low) {
            int two = ARG(1) != 0;
            ARG(0) = (int32_t)ARG(0) < 4;
            if (two) goto draw;
            if (ARG(0) != 0) { ARG(0) = *H(s0 + 24); goto page; }
            ARG(0) = 0x08A40000u;
            goto first;
        }
    }
    if ((int32_t)ARG(0) < 0) { ARG(0) = 0x08A40000u; goto first; }
    if ((int32_t)ARG(0) == 0) {
        call(c, f_088E35B8, 0x088D77ECu);
        ARG(0) = *H(s0) + 1;
        *H(s0) = (uint16_t)ARG(0);
        goto done;
    }
    ARG(0) = (uint32_t)S8(s0 + 36);
    if (ARG(0) != 0) ARG(0) = *H(s0);
    else {
        call(c, f_088E0C48, 0x088D7828u);
        ARG(0) = *W(s0 + 12); call(c, f_088DF754, 0x088D7830u);
        ARG(0) = *W(s0 + 16); call(c, f_088DF754, 0x088D7838u);
        ARG(0) = *H(s0);
    }
    ARG(0) += 1;
    *H(s0) = (uint16_t)ARG(0);
draw:
    call(c, f_08814134, 0x088D784Cu);
    call(c, f_08814574, 0x088D7854u);
    call(c, f_08814320, 0x088D785Cu);
    call(c, f_08813770, 0x088D7864u);
    call(c, f_088DC0E0, 0x088D786Cu);
    ARG(0) = *H(s0) + 1;
    *H(s0) = (uint16_t)ARG(0);
    ARG(0) = *H(s0 + 24);
page:
    *H(s0 + 2) = 0;
    ARG(0) += 1;
    *H(s0 + 24) = (uint16_t)ARG(0);
    *H(s0) = 0;
    *B(s0 + 47) = 0;
    goto done;
first:
    ARG(0) = 0x08A3EB14u;
    *W(s0 + 20) = ARG(0);
    *H(s0 + 24) = 0;
    *H(s0 + 2) = 0;
    *H(s0) = 0;
    *B(s0 + 47) = 0;
done:
    frame_take_s(c, 16, 0);
    frame_take_ra(c, 20);
    frame_free(c, 0x20);
}



void f_0880A6CC(Cpu *c);
void f_0880E788(Cpu *c);
void f_088DD114(Cpu *c);
void f_088DD124(Cpu *c);
void f_088E4B5C(Cpu *c);
void f_088E586C(Cpu *c);

/* One 088E701C line: 0x0880A6CC (text, 1, x, y, 1). */
static void team_line(Cpu *c, uint32_t text, uint32_t x, uint32_t y, uint32_t ra) {
    ARG(0) = text;
    ARG(1) = 1;
    ARG(2) = x;
    ARG(3) = y;
    ARG(4) = 1; c->r[31] = ra; f_0880A6CC(c);
}

/* (a, team t): the team card: 0x088E586C, the 0x0880E788 panel; among the first n + 1 slots of
 * the 0x08B03F78 list (n 3 on stage 4/5, else by 0x088DD114: 3, 5 or 7) the one holding t (and
 * the first earlier slot with the same 0x08B03F58 pair, its rank) draws the team's name, the
 * 0x08A013F8 heading, 0x088E4B5C (the name, 0xA when it is 0x088DD124's), and the rank and the
 * three member lines (0x08A01400/08/0C/14 with their 0x08A3F28F names); then the 0x0880E788
 * frame under it and 0x088E4B5C for 0x088DD124's team. */
SFA_FUNC(088E701C, team_card_draw) {
    frame_alloc(c, 0x50);
    frame_keep_s(c, 32, 0);
    set_s(c, 0, ARG(0));
    frame_keep_s(c, 56, 6);
    set_s(c, 6, (uint32_t)(int32_t)(int8_t)ARG(1));
    ARG(0) = *B(get_s(c, 0) + 43);
    frame_keep_s(c, 36, 1);
    set_s(c, 1, 0x10);
    ARG(1) = 4;
    frame_keep_s(c, 40, 2);
    frame_keep_s(c, 44, 3);
    frame_keep_s(c, 48, 4);
    frame_keep_s(c, 52, 5);
    frame_keep_s(c, 60, 7);
    frame_keep_ra(c, 64);
    set_s(c, 2, 0x30);
    if (ARG(0) == ARG(1) || (ARG(1) = 5, ARG(0) == ARG(1))) {
        set_s(c, 3, 3);
    } else {
        call(c, f_088DD114, 0x088E7080u);
        ARG(0) = RESULT;
        ARG(1) = (int32_t)ARG(0) < 4;
        set_s(c, 3, 3);
        if (ARG(1) == 0) {
            set_s(c, 3, 7);
            ARG(0) = (int32_t)ARG(0) < 6;
            if (ARG(0) != 0) set_s(c, 3, 5);
        }
        set_s(c, 3, (uint32_t)(int32_t)(int16_t)get_s(c, 3));
    }
    set_s(c, 4, get_s(c, 3));
    ARG(0) = get_s(c, 0); call(c, f_088E586C, 0x088E70B4u);
    ARG(0) = 0xC;
    ARG(1) = 0x2C;
    ARG(2) = 0xA4;
    ARG(3) = 0x9C;
    set_reg(c, R_T1, 0xE);
    ARG(4) = 0xA0F0F0B0u; call(c, f_0880E788, 0x088E70D4u);
    ARG(0) = 0;
    ARG(1) = get_s(c, 4) + 1;
    ARG(2) = (int32_t)ARG(0) < (int32_t)ARG(1);
    set_s(c, 3, 0);
    if (ARG(2) == 0) goto frame;
    ARG(2) = 0x08B03F78u;
    set_s(c, 5, 0x08B03F58u);
    set_reg(c, R_T0, ARG(0) + ARG(2));
    for (;;) {
        set_reg(c, R_T0, (uint32_t)S8(get_reg(c, R_T0)));
        set_s(c, 4, (uint32_t)(int32_t)(int8_t)get_reg(c, R_T0));
        if ((int32_t)ARG(0) > 0) {
            set_reg(c, R_T0, (get_s(c, 4) << 2) + get_s(c, 5));
            ARG(3) = (ARG(3) << 2) + get_s(c, 5);
            set_reg(c, R_T1, (uint32_t)S8(get_reg(c, R_T0) + 3));
            set_reg(c, R_T2, (uint32_t)S8(ARG(3) + 3));
            if (get_reg(c, R_T1) != get_reg(c, R_T2)) {
                set_s(c, 3, ARG(0));
            } else {
                set_reg(c, R_T0, (uint32_t)S8(get_reg(c, R_T0)));
                ARG(3) = (uint32_t)S8(ARG(3));
                if (get_reg(c, R_T0) != ARG(3)) set_s(c, 3, ARG(0));
            }
        }
        ARG(3) = get_s(c, 4);
        {
            int other = ARG(3) != get_s(c, 6);
            ARG(0) += 1;
            if (!other) break;
        }
        ARG(0) = (uint32_t)(int32_t)(int16_t)ARG(0);
        set_reg(c, R_T0, (int32_t)ARG(0) < (int32_t)ARG(1));
        int more = get_reg(c, R_T0) != 0;
        set_reg(c, R_T0, ARG(0) + ARG(2));
        if (!more) goto frame;
    }
    set_s(c, 6, 0x08A3F28Fu);
    team_line(c, get_s(c, 4) + get_s(c, 4) + get_s(c, 6) + 2, get_s(c, 1), get_s(c, 2), 0x088E7174u);
    team_line(c, 0x08A013F8u, 0x18, get_s(c, 2), 0x088E7190u);
    set_s(c, 2, 0x40);
    set_s(c, 7, 0); call(c, f_088DD124, 0x088E719Cu);
    ARG(0) = get_s(c, 4) << 2;
    set_s(c, 5, ARG(0) + get_s(c, 5));
    if (get_s(c, 4) == RESULT) set_s(c, 7, 0xA);
    ARG(0) = get_s(c, 0);
    ARG(1) = get_s(c, 4);
    ARG(2) = get_s(c, 1);
    ARG(3) = get_s(c, 2);
    set_reg(c, R_T0, 0x10);
    ARG(5) = get_s(c, 7); call(c, f_088E4B5C, 0x088E71C8u);
    set_s(c, 2, 0x50);
    team_line(c, 0x08A01400u, get_s(c, 1), get_s(c, 2), 0x088E71E8u);
    ARG(1) = 0x08A3F26Fu;
    ARG(0) = get_s(c, 3) << 2;
    set_s(c, 3, 0x40);
    team_line(c, ARG(0) + ARG(1), get_s(c, 3), get_s(c, 2), 0x088E7210u);
    {
        static const uint16_t yy[3] = { 0x68, 0x78, 0x88 };
        static const uint16_t lab[3] = { 0x1408, 0x140C, 0x1414 };
        for (int i = 0; i < 3; i++) {
            set_s(c, 2, yy[i]);
            team_line(c, 0x08A00000u + lab[i], get_s(c, 1), get_s(c, 2), 0x088E7230u + 0x40 * i);
            ARG(0) = (uint32_t)S8(get_s(c, 5) + i);
            team_line(c, ARG(0) + ARG(0) + get_s(c, 6), get_s(c, 3), get_s(c, 2), 0x088E7250u + 0x40 * i);
        }
    }
frame:
    call(c, f_088DD124, 0x088E72F4u);
    ARG(0) = (get_s(c, 2) + 0x20) << 16;
    ARG(1) = RESULT << 16;
    set_s(c, 2, (uint32_t)((int32_t)ARG(0) >> 16));
    set_s(c, 3, (uint32_t)((int32_t)ARG(1) >> 16));
    ARG(1) = (uint32_t)((int32_t)((get_s(c, 2) - 1) << 16) >> 16);
    ARG(3) = (uint32_t)((int32_t)((get_s(c, 2) + 0x11) << 16) >> 16);
    ARG(0) = 0xD;
    ARG(2) = 0xA3;
    set_reg(c, R_T1, 0xE);
    ARG(4) = 0xA0800080u; call(c, f_0880E788, 0x088E7338u);
    ARG(0) = get_s(c, 0);
    ARG(1) = get_s(c, 3);
    ARG(2) = get_s(c, 1);
    ARG(3) = get_s(c, 2);
    set_reg(c, R_T0, 0x10);
    ARG(5) = 0; call(c, f_088E4B5C, 0x088E7354u);
    frame_take_s(c, 32, 0);
    frame_take_s(c, 36, 1);
    frame_take_s(c, 40, 2);
    frame_take_s(c, 44, 3);
    frame_take_s(c, 48, 4);
    frame_take_s(c, 52, 5);
    frame_take_s(c, 56, 6);
    frame_take_s(c, 60, 7);
    frame_take_ra(c, 64);
    frame_free(c, 0x50);
}

/* (a): the team ranking table: 0x088E586C, the 0x08A01424 title and the three column headings
 * (0x08A0142C/30/34 at the 0x08A3F2B4 table's x), then for the first n + 1 teams of the
 * 0x08B03F78 order (n as 088E701C) a row 0x12 apart from 0x38: the place (ties share it, by the
 * 0x08B03F58 pair), the leader's colour bar (from 0x08E75930's bits, 0x0880E788) on the first,
 * the row frame (0xC000FF00), the place digits (0x08A3F246 / 0x08A3F22C, colour 3/4 for the first
 * two places, else 0xB), the team name (0x088E4B5C, 0xA for 0x088DD124's team) and its three
 * 0x08A3F244 members. */
SFA_FUNC(088E7BD4, team_ranking_draw) {
    frame_alloc(c, 0x90);
    frame_keep_s(c, 96, 0);
    set_s(c, 0, ARG(0));
    ARG(0) = *B(get_s(c, 0) + 43);
    frame_keep_s(c, 100, 1);
    ARG(1) = 4;
    for (int k = 0; k < 6; k++) *W(frame_at(c, 104) + 4 * k) = get_reg(c, 18 + k);
    *W(frame_at(c, 128)) = get_reg(c, R_S8);
    frame_keep_ra(c, 132);
    set_s(c, 1, 0x08A3F2B4u);
    if (ARG(0) == ARG(1) || (ARG(1) = 5, ARG(0) == ARG(1))) {
        set_s(c, 7, 3);
    } else {
        call(c, f_088DD114, 0x088E7C34u);
        ARG(0) = RESULT;
        ARG(1) = (int32_t)ARG(0) < 4;
        set_s(c, 7, 3);
        if (ARG(1) == 0) {
            set_s(c, 7, 7);
            ARG(0) = (int32_t)ARG(0) < 6;
            if (ARG(0) != 0) set_s(c, 7, 5);
        }
        set_s(c, 7, (uint32_t)(int32_t)(int16_t)get_s(c, 7));
    }
    ARG(0) = get_s(c, 7) + 1;
    frame_keep_s(c, 40, 1);
    frame_keep_s(c, 84, 0);
    set_s(c, 2, (uint32_t)(int32_t)(int16_t)ARG(0));
    ARG(0) = get_s(c, 0);
    frame_keep_s(c, 64, 2); call(c, f_088E586C, 0x088E7C7Cu);
    ARG(3) = 0x18;
    ARG(1) = 2;
    ARG(2) = 0x90;
    set_reg(c, R_T0, 9);
    ARG(0) = 0x08A01424u; call(c, f_0880A6CC, 0x088E7C98u);
    set_s(c, 0, 0x28);
    set_s(c, 7, 0x38);
    {
        static const uint16_t head[3] = { 0x142C, 0x1430, 0x1434 };
        for (int i = 0; i < 3; i++) {
            ARG(2) = (uint32_t)S16(get_s(c, 1) + 4 + 2 * i);
            ARG(1) = 2;
            ARG(3) = get_s(c, 0);
            set_reg(c, R_T0, 1);
            ARG(0) = 0x08A00000u + head[i]; call(c, f_0880A6CC, 0x088E7CBCu + 0x1C * i);
        }
    }
    ARG(0) = 0;
    set_reg(c, R_S8, 0);
    ARG(1) = (int32_t)ARG(0) < (int32_t)get_s(c, 2);
    *H(frame_at(c, 36)) = 0;
    if (ARG(1) == 0) goto out;
    *W(frame_at(c, 80)) = 0x08B03F78u;
    *W(frame_at(c, 60)) = 0x08B03F58u;
    *W(frame_at(c, 76)) = 0x08E75910u;
    ARG(1) = 0x08A3F244u;
    ARG(0) = ARG(1) + 2;
    ARG(2) = 0x08A40000u;
    *W(frame_at(c, 48)) = ARG(1);
    ARG(1) = 0x08A3F22Cu;
    *W(frame_at(c, 72)) = ARG(0);
    set_s(c, 6, 0xFF);
    set_s(c, 5, 0x80);
    set_s(c, 4, 0x10);
    *W(frame_at(c, 68)) = ARG(1);
    do {
        ARG(0) = *W(frame_at(c, 80));
        set_reg(c, R_T1, (uint32_t)S16(frame_at(c, 36)));
        ARG(1) = *W(frame_at(c, 40));
        ARG(0) = (uint32_t)S8(get_reg(c, R_T1) + ARG(0));
        ARG(1) = (uint32_t)S16(ARG(1) + 8);
        set_reg(c, R_T2, (uint32_t)(int32_t)(int8_t)ARG(0));
        ARG(3) = *W(frame_at(c, 60));
        set_reg(c, R_T0, (get_reg(c, R_T2) << 2) + ARG(3));
        ARG(0) = ARG(1) + 0x10;
        *W(frame_at(c, 32)) = get_reg(c, R_T0);
        set_s(c, 2, ARG(0) << 16);
        ARG(2) = (uint32_t)S16(0x08A3F2B4u);
        ARG(0) = get_s(c, 7) + 0x10;
        set_s(c, 0, ARG(0) << 16);
        ARG(0) = ARG(2) + 0xFFFFFFF0u;
        ARG(1) = get_s(c, 7) + 0x12;
        RETURN(ARG(0) << 16);
        ARG(0) = (uint32_t)((int32_t)(ARG(1) << 16) >> 16);
        set_s(c, 2, (uint32_t)((int32_t)get_s(c, 2) >> 16));
        RETURN((uint32_t)((int32_t)RESULT >> 16));
        set_s(c, 0, (uint32_t)((int32_t)get_s(c, 0) >> 16));
        *W(frame_at(c, 52)) = ARG(0);
        if ((int32_t)get_reg(c, R_T1) > 0) {
            ARG(0) = (uint32_t)S16(frame_at(c, 56));
            ARG(1) = (uint32_t)S8(get_reg(c, R_T0) + 3);
            ARG(0) = (ARG(0) << 2) + ARG(3);
            ARG(2) = (uint32_t)S8(ARG(0) + 3);
            if (ARG(1) != ARG(2)) {
                set_reg(c, R_S8, get_reg(c, R_T1));
            } else {
                ARG(1) = (uint32_t)S8(get_reg(c, R_T0));
                ARG(0) = (uint32_t)S8(ARG(0));
                if (ARG(1) != ARG(0)) set_reg(c, R_S8, get_reg(c, R_T1));
            }
        }
        ARG(0) = (int32_t)get_reg(c, R_S8) < 3;
        *H(frame_at(c, 38)) = (uint16_t)get_reg(c, R_T2);
        *W(frame_at(c, 44)) = ARG(0);
        *H(frame_at(c, 56)) = (uint16_t)get_reg(c, R_T2);
        if (get_reg(c, R_S8) == 0) {
            ARG(0) = *W(frame_at(c, 76));
            ARG(3) = 0;
            ARG(0) = *B(ARG(0) + 32);
            set_reg(c, R_T2, 0xC0000000u);
            ARG(0) <<= 2;
            set_reg(c, R_T3, ARG(0) & 0xFF);
            ARG(0) = (uint32_t)((int32_t)get_s(c, 6) >> (ARG(3) & 31));
            do {
                set_reg(c, R_T0, (get_reg(c, R_T3) & ARG(0)) & 0xFF);
                ARG(1) = (uint32_t)((int32_t)get_s(c, 5) >> (ARG(3) & 31));
                ARG(1) = get_reg(c, R_T0) & ARG(1);
                set_reg(c, R_T1, ARG(3) + 1);
                if (ARG(1) == 0) ARG(0) = (get_reg(c, R_T0) << (get_reg(c, R_T1) & 31)) & 0xFF;
                else ARG(0) = ((ARG(0) - get_reg(c, R_T0)) << (get_reg(c, R_T1) & 31)) & 0xFF;
                ARG(1) = get_s(c, 4) - (ARG(3) << 3);
                ARG(0) <<= (ARG(1) & 31);
                ARG(3) += 1;
                set_reg(c, R_T2, get_reg(c, R_T2) | (ARG(0)));
                ARG(3) &= 0xFF;
                ARG(0) = (int32_t)ARG(3) < 3;
                int more = ARG(0) != 0;
                ARG(0) = (uint32_t)((int32_t)get_s(c, 6) >> (ARG(3) & 31));
                if (!more) break;
            } while (1);
            ARG(0) = RESULT;
            ARG(1) = get_s(c, 7);
            ARG(2) = get_s(c, 2);
            ARG(3) = get_s(c, 0);
            set_reg(c, R_T0, get_reg(c, R_T2));
            ARG(5) = 0xE; f_0880E788(c);
            ARG(0) = *W(frame_at(c, 40));
            ARG(0) = (uint32_t)S16(ARG(0) + 8) + 0x10;
            ARG(1) = (uint32_t)S16(0x08A3F2B4u) + 0xFFFFFFF0u;
            RETURN((uint32_t)((int32_t)(ARG(1) << 16) >> 16));
            set_s(c, 2, (uint32_t)((int32_t)(ARG(0) << 16) >> 16));
        }
        ARG(3) = *W(frame_at(c, 52));
        ARG(0) = RESULT;
        ARG(1) = get_s(c, 0);
        ARG(2) = get_s(c, 2);
        set_reg(c, R_T1, 0xE);
        ARG(4) = 0xC000FF00u; f_0880E788(c);
        ARG(0) = *W(frame_at(c, 44));
        set_s(c, 2, (uint32_t)S16(0x08A3F2B4u));
        ARG(3) = 1;
        if (ARG(0) != 0) {
            set_s(c, 3, 2);
            set_s(c, 1, ARG(3));
            if (get_reg(c, R_S8) != 0) {
                ARG(0) = get_reg(c, R_S8) == ARG(3) ? 4 : 3;
                set_s(c, 1, ARG(0));
            }
            set_s(c, 0, get_s(c, 4));
        } else {
            set_s(c, 3, ARG(3));
            set_s(c, 1, 0xB);
            set_s(c, 0, 8);
        }
        ARG(0) = *W(frame_at(c, 72));
        ARG(1) = get_reg(c, R_S8) + get_reg(c, R_S8);
        ARG(0) = ARG(1) + ARG(0);
        ARG(1) = get_s(c, 3);
        ARG(2) = get_s(c, 2);
        ARG(3) = get_s(c, 7);
        ARG(4) = get_s(c, 1); call(c, f_0880A6CC, 0x088E7F74u);
        ARG(0) = *W(frame_at(c, 68));
        ARG(1) = get_reg(c, R_S8) + get_reg(c, R_S8);
        ARG(1) = get_reg(c, R_S8) + ARG(1);
        ARG(2) = (uint32_t)S16(0x08A3F2B4u);
        ARG(0) = ARG(1) + ARG(0);
        ARG(2) += get_s(c, 0);
        ARG(1) = 1;
        ARG(3) = get_s(c, 7);
        ARG(4) = get_s(c, 1); f_0880A6CC(c);
        frame_take_s(c, 40, 2);
        set_s(c, 0, 0);
        set_s(c, 2, (uint32_t)S16(get_s(c, 2) + 2)); call(c, f_088DD124, 0x088E7F84u);
        ARG(0) = (uint32_t)S16(frame_at(c, 38));
        if (ARG(0) == RESULT) set_s(c, 0, 0xA);
        ARG(0) = *W(frame_at(c, 84));
        ARG(1) = (uint32_t)S16(frame_at(c, 38));
        ARG(2) = get_s(c, 2);
        ARG(3) = get_s(c, 7);
        set_reg(c, R_T0, 0x10);
        ARG(5) = get_s(c, 0); call(c, f_088E4B5C, 0x088E7FACu);
        ARG(0) = *W(frame_at(c, 44));
        set_s(c, 0, ARG(0) != 0 ? 0 : 4);
        frame_keep_s(c, 92, 5);
        frame_keep_s(c, 88, 4);
        frame_take_s(c, 32, 2);
        frame_take_s(c, 40, 4);
        frame_take_s(c, 48, 5);
        for (int m = 0; m < 3; m++) {
            ARG(0) = (uint32_t)S8(get_s(c, 2) + m);
            ARG(2) = (uint32_t)S16(get_s(c, 4) + 4 + 2 * m);
            ARG(0) = ARG(0) + ARG(0) + get_s(c, 5);
            ARG(2) += get_s(c, 0);
            ARG(1) = get_s(c, 3);
            ARG(3) = get_s(c, 7);
            ARG(4) = get_s(c, 1); call(c, f_0880A6CC, 0x088E7FF4u + 0x24 * m);
        }
        ARG(0) = (uint32_t)S16(frame_at(c, 36));
        frame_take_s(c, 52, 7);
        ARG(0) = (uint32_t)(int32_t)(int16_t)(ARG(0) + 1);
        ARG(1) = *W(frame_at(c, 64));
        *H(frame_at(c, 36)) = (uint16_t)ARG(0);
        frame_take_s(c, 88, 4);
        ARG(1) = (int32_t)ARG(0) < (int32_t)ARG(1);
        frame_take_s(c, 92, 5);
    } while (ARG(1) != 0);
out:
    frame_take_s(c, 96, 0);
    frame_take_s(c, 100, 1);
    for (int k = 0; k < 6; k++) set_reg(c, 18 + k, *W(frame_at(c, 104) + 4 * k));
    set_reg(c, R_S8, *W(frame_at(c, 128)));
    frame_take_ra(c, 132);
    frame_free(c, 0x90);
}


void f_0880A6CC(Cpu *c);
void f_0880A838(Cpu *c);
void f_0887C4CC(Cpu *c);
void f_088DD114(Cpu *c);
void f_088DD124(Cpu *c);
void f_088E4B5C(Cpu *c);
void f_088E586C(Cpu *c);

/* (a): the ranking reveal: 0x088E586C, the 0x08A01424 title; the 0x08A3F256 timer runs to
 * 0xFFFF. Before 464 the rows (n by the stage or 0x088DD114, as 1 << 3/5/7, or 8 on stage 4/5)
 * slide in from the right by the 0x08A3F2C0 timings (each row later by its +8 step: in at
 * 0x180 - 288 t / +32, then 0x60 - 288 (t - +12) / +32), else the final layout (3 rows, the
 * 0x08A3F2BE spacing); each row on screen draws its place (0x08A3F246 / 0x08A3F22C, colour
 * 1/4/3/0xB, with a 0x3B / 0x39 cue as it lands), the first three their medal (0x0880A838
 * 0/3/4) once in, and the team name (0x088E4B5C, 0xA for 0x088DD124's team). */
static void ranking_reveal_run(Cpu *c, int at_cue) {
    if (at_cue) goto landing_cue;
    c->r[29] -= 0x60;
    for (int k = 0; k < 8; k++) *W(c->r[29] + 52 + 4 * k) = c->r[16 + k];
    *W(c->r[29] + 84) = c->r[30];
    *W(c->r[29] + 88) = c->r[31];
    c->r[16] = ARG(0); f_088E586C(c);
    c->r[18] = 2;
    ARG(1) = 2;
    ARG(2) = 0x90;
    ARG(3) = 0x18;
    c->r[8] = 9;
    ARG(0) = 0x08A01424u; f_0880A6CC(c);
    c->r[20] = 0x08A40000u;
    ARG(0) = *H(0x08A3F256u);
    ARG(1) = (int32_t)ARG(0) < 464;
    c->r[19] = 0x08A3F2BEu;
    *W(c->r[29] + 48) = c->r[16];
    if (ARG(1) == 0) {
        *B(c->r[29] + 46) = (uint8_t)c->r[18];
        ARG(1) = 0x10;
        ARG(3) = (uint32_t)S16(c->r[19]);
        *H(c->r[29] + 44) = 0x10;
        ARG(1) = (uint32_t)S16(c->r[19] + 4);
        ARG(2) = ARG(0) + 0xFFFFFE30u;
        ARG(1) = ARG(3) - ARG(1);
        c->r[23] = (uint32_t)((int32_t)(ARG(2) << 16) >> 16);
        c->r[20] = (uint32_t)((int32_t)(ARG(1) << 16) >> 16);
        c->r[30] = 3;
        c->r[17] = 0;
    } else {
        ARG(2) = 1;
        ARG(1) = *B(c->r[16] + 43);
        ARG(3) = 8;
        *B(c->r[29] + 46) = 1;
        ARG(2) = 4;
        *H(c->r[29] + 44) = 8;
        c->r[17] = 3;
        if (ARG(1) == ARG(2) || (ARG(2) = 5, ARG(1) == ARG(2))) {
            c->r[23] = (uint32_t)((int32_t)(ARG(0) << 16) >> 16);
            c->r[30] = 8;
        } else {
            f_088DD114(c);
            ARG(0) = *H(c->r[20] + (uint32_t)-3498);
            ARG(1) = RESULT;
            c->r[23] = ARG(0) << 16;
            c->r[30] = 3;
            ARG(2) = (int32_t)ARG(1) < 4;
            c->r[23] = (uint32_t)((int32_t)c->r[23] >> 16);
            if (ARG(2) == 0) {
                c->r[30] = 7;
                ARG(1) = (int32_t)ARG(1) < 6;
                if (ARG(1) != 0) c->r[30] = 5;
            }
            ARG(1) = 1;
            c->r[30] = (ARG(1) << (c->r[30] & 31)) & 0xFF;
        }
        c->r[19] += 2;
        ARG(1) = (uint32_t)S16(c->r[19]);
        ARG(2) = (uint32_t)S16(c->r[19] + 4);
        c->r[20] = (uint32_t)((int32_t)((ARG(1) - ARG(2)) << 16) >> 16);
    }
    ARG(1) = (int32_t)c->r[17] < (int32_t)c->r[30];
    {
        int none = ARG(1) == 0;
        ARG(1) = 0xFFFF;
        if (none) goto timer;
    }
    *W(c->r[29] + 40) = 0x08B03F78u;
    ARG(1) = 0x08A3F246u;
    ARG(0) = 0x08A3F22Cu;
    *W(c->r[29] + 36) = ARG(1);
    *W(c->r[29] + 32) = ARG(0);
    do {
        ARG(0) = *W(c->r[29] + 40);
        c->r[21] = c->r[30] - c->r[17];
        ARG(1) = (uint32_t)S16(c->r[19] + 8);
        ARG(0) = c->r[17] + ARG(0);
        c->r[21] -= 1;
        ARG(0) = (uint32_t)S8(ARG(0));
        {
            int64_t m = (int64_t)(int32_t)c->r[21] * (int32_t)ARG(1);
            c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
        }
        ARG(1) = (uint32_t)S16(c->r[19] + 4);
        c->r[22] = ARG(0) << 24;
        ARG(0) = c->r[20] + ARG(1);
        c->r[20] = ARG(0) << 16;
        ARG(0) = c->r[23] - c->lo;
        c->r[18] = ARG(0) << 16;
        ARG(0) = (uint32_t)S16(c->r[19] + 32);
        c->r[18] = (uint32_t)((int32_t)c->r[18] >> 16);
        c->r[22] = (uint32_t)((int32_t)c->r[22] >> 24);
        c->r[20] = (uint32_t)((int32_t)c->r[20] >> 16);
        ARG(1) = (int32_t)c->r[18] < (int32_t)ARG(0);
        ARG(2) = 0x60;
        if (ARG(1) != 0) {
            ARG(2) = c->r[18] << 5;
            ARG(1) = (c->r[18] << 8) + ARG(2);
            DIV(c, ARG(1), ARG(0));
            ARG(1) = c->lo;
            ARG(0) = 0x180 - ARG(1);
            c->r[18] = (uint32_t)(int32_t)(int16_t)ARG(0);
            ARG(0) = (int32_t)c->r[18] < -207;
        } else {
            ARG(1) = (uint32_t)S16(c->r[19] + 12);
            ARG(3) = (int32_t)c->r[18] < (int32_t)ARG(1);
            if (ARG(3) != 0) {
                ARG(3) = (int32_t)c->r[17] < 3;
                c->r[18] = ARG(2);
                ARG(0) = 0;
            } else {
                ARG(3) = (int32_t)c->r[17] < 3;
                int early = ARG(3) == 0;
                ARG(1) = c->r[18] - ARG(1);
                if (!early) {
                    c->r[18] = ARG(2);
                    ARG(0) = 0;
                } else {
                    ARG(1) = (uint32_t)(int32_t)(int16_t)ARG(1);
                    ARG(3) = ARG(1) << 8;
                    ARG(1) = ARG(3) + (ARG(1) << 5);
                    DIV(c, ARG(1), ARG(0));
                    ARG(0) = ARG(2) - c->lo;
                    c->r[18] = (uint32_t)(int32_t)(int16_t)ARG(0);
                    ARG(0) = (int32_t)c->r[18] < -207;
                }
            }
        }
        {
            int off = ARG(0) != 0;
            ARG(0) = c->r[17] + 1;
            if (off) goto next;
        }
        ARG(0) = (int32_t)c->r[18] < 384;
        {
            int off = ARG(0) == 0;
            ARG(0) = c->r[17] + 1;
            if (off) goto next;
        }
        ARG(0) = (uint32_t)S16(c->r[19] + 16);
        ARG(1) = (uint32_t)S16(c->r[19] + 20);
        {
            int64_t m = (int64_t)(int32_t)c->r[21] * (int32_t)ARG(0);
            c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
        }
        ARG(0) = c->r[23] - c->lo;
        ARG(2) = (int32_t)ARG(0) < (int32_t)ARG(1);
        {
            int early = ARG(2) != 0;
            ARG(2) = 1;
            if (!early) {
                c->r[16] = ARG(2);
                if (c->r[17] != 0) {
                    c->r[16] = 4;
                    if (c->r[17] != ARG(2)) {
                        c->r[16] = 0xB;
                        ARG(2) = 2;
                        if (c->r[17] == ARG(2)) c->r[16] = 3;
                    }
                }
                if (ARG(0) == ARG(1)) {
                    if (c->r[17] == 0) {
                        ARG(0) = 0; ARG(1) = 0x3B; ARG(2) = 0xC0;
                        f_0887C4CC(c);
                    } else {
landing_cue:
                        ARG(0) = 0; ARG(1) = 0x39; ARG(2) = 0xC0;
                        f_0887C4CC(c);
                    }
                }
                ARG(0) = *W(c->r[29] + 36);
                ARG(1) = c->r[17] + c->r[17];
                ARG(0) = ARG(1) + ARG(0);
                ARG(1) = *B(c->r[29] + 46);
                ARG(2) = c->r[18];
                ARG(3) = c->r[20];
                ARG(4) = c->r[16]; f_0880A6CC(c);
                ARG(0) = *W(c->r[29] + 32);
                ARG(1) = c->r[17] + c->r[17];
                ARG(2) = (uint32_t)S16(c->r[29] + 44);
                ARG(1) = c->r[17] + ARG(1);
                ARG(0) = ARG(1) + ARG(0);
                ARG(2) = c->r[18] + ARG(2);
                ARG(1) = 1;
                ARG(3) = c->r[20];
                ARG(4) = c->r[16]; f_0880A6CC(c);
            }
        }
        ARG(0) = (int32_t)c->r[17] < 3;
        if (ARG(0) != 0) {
            ARG(0) = (uint32_t)S16(c->r[19] + 24);
            {
                int64_t m = (int64_t)(int32_t)c->r[21] * (int32_t)ARG(0);
                c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
            }
            ARG(0) = (uint32_t)S16(c->r[19] + 28);
            ARG(1) = c->r[23] - c->lo;
            ARG(0) = (int32_t)ARG(1) < (int32_t)ARG(0);
            if (ARG(0) == 0) {
                ARG(0) = c->r[18] + 0xFFFFFFDCu;
                if (c->r[17] == 0) {
                    ARG(1) = ARG(0);
                    ARG(2) = c->r[20] + 0xFFFFFFD4u;
                    ARG(0) = 0; f_0880A838(c);
                } else {
                    ARG(2) = 1;
                    int one = c->r[17] == ARG(2);
                    ARG(1) = c->r[20] + 0xFFFFFFD8u;
                    ARG(2) = ARG(1);
                    ARG(1) = ARG(0);
                    ARG(0) = one ? 3 : 4; c->r[31] = one ? 0x088E8424u : 0x088E843Cu; f_0880A838(c);
                }
            }
        }
        c->r[16] = 0; f_088DD124(c);
        if (c->r[22] == RESULT) c->r[16] = 0xA;
        ARG(0) = *W(c->r[29] + 48);
        ARG(2) = c->r[18] + 0x40;
        ARG(1) = c->r[22];
        ARG(3) = c->r[20];
        c->r[8] = 0x10;
        ARG(5) = c->r[16]; f_088E4B5C(c);
        ARG(0) = c->r[17] + 1;
    next:
        c->r[17] = (uint32_t)(int32_t)(int16_t)ARG(0);
        ARG(0) = (int32_t)c->r[17] < (int32_t)c->r[30];
        int more = ARG(0) != 0;
        ARG(0) = 0x08A40000u;
        if (!more) break;
    } while (1);
    ARG(0) = *H(0x08A3F256u);
    ARG(1) = 0xFFFF;
timer:
    ARG(1) = (int32_t)ARG(0) < (int32_t)ARG(1);
    {
        int full = ARG(1) == 0;
        ARG(0) += 1;
        if (!full) {
            ARG(1) = 0x08A40000u;
            *H(0x08A3F256u) = (uint16_t)ARG(0);
        }
    }
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 52 + 4 * k);
    c->r[30] = *W(c->r[29] + 84);
    c->r[31] = *W(c->r[29] + 88);
    c->r[29] += 0x60;
}

SFA_FUNC(088E8098, ranking_reveal_draw) { ranking_reveal_run(c, 0); }

/* A later row's landing cue (0x39), where the original branches in, then the rest of the pass. */
SFA_FUNC(088E8364, ranking_reveal_at_cue) { ranking_reveal_run(c, 1); }



void f_0880A6CC(Cpu *c);
void f_0880A7B0(Cpu *c);
void f_088E492C(Cpu *c);
void f_088E5B30(Cpu *c);

/* An ending scene's step on in its parent's 0x30 frame (s0 the scene, s1 the help text): +0
 * on, +2 / +40 0; the help text (0x0880A6CC) and, while +4 is under 480, its prompt
 * (0x0880A7B0), then 0x088E5B30 and 0x088E492C. */
SFA_FUNC(088E8E3C, ending_scene_next) {
    uint32_t s = c->r[16];
    ARG(0) = (uint32_t)*H(s) + 1;
    *B(s + 40) = 0;
    *H(s) = (uint16_t)ARG(0);
    *H(s + 2) = 0;
    ARG(0) = c->r[17]; ARG(1) = 1; ARG(2) = 0x24; ARG(3) = 0xC8; c->r[8] = 0xB;
    call(c, f_0880A6CC, 0x088E8E74u);
    ARG(0) = S16(s + 4) < 480;
    int show = ARG(0) != 0;
    ARG(0) = 3;
    if (show) { ARG(1) = 0xE8; ARG(2) = 0xC9; call(c, f_0880A7B0, 0x088E8E90u); }
    ARG(0) = s; call(c, f_088E5B30, 0x088E8E98u);
    ARG(0) = s; call(c, f_088E492C, 0x088E8EA0u);
    uint32_t sp = c->r[29];
    c->r[16] = *W(sp + 32);
    c->r[17] = *W(sp + 36);
    c->r[18] = *W(sp + 40);
    c->r[31] = *W(sp + 44);
    c->r[29] += 0x30;
}



void f_0880A6CC(Cpu *c);
void f_0880A7B0(Cpu *c);
void f_088D5640(Cpu *c);
void f_088D56C4(Cpu *c);
void f_088D56E4(Cpu *c);
void f_088DD124(Cpu *c);
void f_088DF754(Cpu *c);
void f_088E1444(Cpu *c);
void f_088E4770(Cpu *c);
void f_088E5B78(Cpu *c);

/* The step dispatch the three screen step machines share: steps 0..5 go by a chain of
 * compares that leaves at (r1) one past the step (5 for the last); the caller then switches. */
static void step_compare_trace(Cpu *c, uint32_t step) {
    c->r[1] = step < 5 ? step + 1 : 5;
}

/* (m): a results screen's step machine (+2 the step, +4 / +6 the timers): 0 its start
 * (0x088E4770, 0x088E1444) runs on into 1, which sets the next row (0x088DD124's entry by
 * 0x088DF754; +12 / +16 0, 180 frames, +40 1, +37 + 1); 2 the timer +4 down, then 960 frames
 * (+6) and on; 3 +6 down, then 1200 frames and on; 4 shows the prompt text (0x08A01478 at
 * 104 / 202, 0x0880A6CC / 0x0880A7B0) until any pad's +12 / +56 / +100 bit 0x100 or +6 running
 * out moves on (0x088D5640); 5 clears +37 / +38 / +39 / +262 and leaves (0x088D56E4); 100
 * ends it (0x088D56C4). Then 0x088E5B78. A 0x30 frame keeping s0..s2. */
SFA_FUNC(088E9178, results_screen_steps) {
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    frame_alloc(c, 0x30);
    frame_keep_s(c, 32, 0);
    uint32_t m = ARG(0);
    set_s(c, 0, m);
    uint32_t step = *H(m + 2);
    ARG(0) = step;
    frame_keep_s(c, 36, 1);
    frame_keep_s(c, 40, 2);
    frame_keep_ra(c, 44);
    ARG(1) = 0x64;
    if (step >= 6) {
        if (step == 0x64) { ARG(0) = m; call(c, f_088D56C4, 0x088E9360u); }
        goto common;
    }
    step_compare_trace(c, step);
    switch (step) {
    case 0:
        call(c, f_088E4770, 0x088E91F0u);
        call(c, f_088E1444, 0x088E91F8u);
        ARG(0) = (uint32_t)*H(m + 2) + 1;
        s2 = set_s(c, 2, 0xB4);
        *H(m + 2) = (uint16_t)ARG(0);
        s1 = set_s(c, 1, 1);
        goto next_row;
    case 1:
        s2 = set_s(c, 2, 0xB4);
        s1 = set_s(c, 1, 1);
next_row:
        call(c, f_088DD124, 0x088E9220u);
        ARG(0) = RESULT; call(c, f_088DF754, 0x088E9228u);
        ARG(0) = *B(m + 37);
        *W(m + 12) = 0;
        *W(m + 16) = 0;
        *H(m + 4) = (uint16_t)s2;
        ARG(1) = *H(m + 2);
        *B(m + 40) = (uint8_t)s1;
        *B(m + 37) = (uint8_t)(ARG(0) + 1);
        ARG(0) = ARG(1) + 1;
        *H(m + 2) = (uint16_t)ARG(0);
        break;
    case 2:
    case 3: {
        /* step 2 counts +4 down into 960 frames on +6; step 3 counts +6 down into 1200 */
        uint32_t at = step == 2 ? 4 : 6;
        ARG(1) = (uint32_t)S16(m + at) - 1;
        ARG(2) = ARG(1) << 16;
        *H(m + at) = (uint16_t)ARG(1);
        ARG(1) = (uint32_t)((int32_t)ARG(2) >> 16);
        ARG(0) = step + 1;
        if (ARG(1) != 0) break;
        ARG(1) = step == 2 ? 0x3C0 : 0x4B0;
        *H(m + 2) = (uint16_t)ARG(0);
        *H(m + 6) = (uint16_t)ARG(1);
        break;
    }
    case 4: {
        uint32_t pads = 0x08E75BA0u;
        ARG(1) = *W(pads + 12);
        ARG(2) = *W(pads + 56);
        ARG(0) = *W(pads + 100);
        ARG(1) |= ARG(2);
        ARG(0) = (ARG(1) | ARG(0)) & 0x100;
        if (ARG(0) == 0) {
            ARG(0) = (uint32_t)S16(m + 6) - 1;
            ARG(1) = ARG(0) << 16;
            *H(m + 6) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)ARG(1) >> 16);
            int left = ARG(0) != 0;
            ARG(0) = 0x08A00000u;
            if (left) goto prompt_text;
        }
        call(c, f_088D5640, 0x088E92F8u);
        ARG(0) = (uint32_t)*H(m + 2) + 1;
        *H(m + 2) = (uint16_t)ARG(0);
prompt_text:
        ARG(0) = 0x08A01478u; ARG(1) = 1; ARG(2) = 0x68; ARG(3) = 0xCA; c->r[8] = 0xB;
        call(c, f_0880A6CC, 0x088E9320u);
        ARG(0) = 0; ARG(1) = 0x98; ARG(2) = 0xCA;
        call(c, f_0880A7B0, 0x088E9330u);
        break;
    }
    default: /* 5 */
        *B(m + 37) = 0;
        *B(m + 38) = 0;
        *B(m + 39) = 0;
        *B(m + 262) = 0;
        ARG(0) = m; call(c, f_088D56E4, 0x088E9350u);
        break;
    }
common:
    ARG(0) = m; call(c, f_088E5B78, 0x088E9368u);
    frame_take_s(c, 32, 0);
    frame_take_s(c, 36, 1);
    frame_take_s(c, 40, 2);
    frame_take_ra(c, 44);
    frame_free(c, 0x30);
}


void f_0880A6CC(Cpu *c);
void f_0880A7B0(Cpu *c);
void f_088D561C(Cpu *c);
void f_088D56C4(Cpu *c);
void f_088DD114(Cpu *c);
void f_088DD124(Cpu *c);
void f_088E3F44(Cpu *c);
void f_088E448C(Cpu *c);
void f_088E450C(Cpu *c);
void f_088E456C(Cpu *c);
void f_088E45F0(Cpu *c);
void f_088E48EC(Cpu *c);
void f_088E492C(Cpu *c);
void f_088E499C(Cpu *c);
void f_088E4FF8(Cpu *c);
void f_088E5B30(Cpu *c);
void f_088E5C28(Cpu *c);
void f_089F31AC(Cpu *c);

/* A screen timer's count down (s0 the screen, +off the 16-bit timer): at 0 the screen fades
 * out (0x088E48EC, 0x81001001). */
static void timer_down_fade(Cpu *c, uint32_t m, uint32_t off, uint32_t ra) {
    ARG(0) = (uint32_t)S16(m + off) - 1;
    ARG(1) = ARG(0) << 16;
    *H(m + off) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)ARG(1) >> 16);
    ARG(1) = 0x81000000u;
    if (ARG(0) != 0) return;
    ARG(0) = m; ARG(1) = 0x81001001u;
    c->r[31] = ra; f_088E48EC(c);
}

/* (m): the winners' screen step machine (+2 the step, +4 / +6 the timers, +44 1 when a
 * cue plays (8)): 0 sets 3600 frames; 1 with the cue waits for it (0x088E4FF8, 0x088E45F0)
 * then 30 / 1200 frames, without it plays the cue once +38 is set (120 / 3600 frames), the
 * +4 timer fading out meanwhile; 2 the +4 timer down, then on once the cue ends (0x088E450C,
 * 120 / 1200 frames), +6 fading out meanwhile; 3 the same with 0x088E456C; 4 on once
 * 0x088E3F44 says so (+39 1); 5 picks the next screen (+0 + 1, or 9 once +37 rows reach 3 on
 * stage 4 / 5, else 3 / 5 / 7 by 0x088DD114's count) and restarts it; 100 ends it
 * (0x088D56C4). Then 0x088E5B30 and 0x088E492C. A 0x20 frame keeping s0 / s1. */
SFA_FUNC(088E8954, winners_screen_steps) {
    frame_alloc(c, 0x20);
    frame_keep_s(c, 16, 0);
    uint32_t m = ARG(0);
    set_s(c, 0, m);
    uint32_t step = *H(m + 2);
    ARG(0) = step;
    frame_keep_s(c, 20, 1);
    frame_keep_ra(c, 24);
    ARG(1) = 0x64;
    if (step >= 6) {
        if (step == 0x64) { ARG(0) = m; call(c, f_088D56C4, 0x088E8C50u); }
        goto common;
    }
    set_reg(c, R_AT, step < 5 ? step + 1 : 5);   /* left by the original's compare chain */
    switch (step) {
    case 0:
        ARG(0) = *B(m + 44);
        set_s(c, 1, 1);
        if (ARG(0) == 1) { ARG(0) = 8; call(c, f_088E448C, 0x088E89D8u); }
        ARG(0) = 0xE10;
        ARG(1) = *H(m + 2);
        *H(m + 4) = 0xE10;
        *H(m + 6) = 1;
        ARG(0) = ARG(1) + 1;
        *H(m + 2) = (uint16_t)ARG(0);
        break;
    case 1:
        ARG(0) = *B(m + 44);
        ARG(1) = 1;
        if (ARG(0) == 1) {
            ARG(0) = m; call(c, f_088E4FF8, 0x088E8A0Cu);
            ARG(0) = 8; call(c, f_088E45F0, 0x088E8A14u);
            ARG(0) = 0x1E;
            if (RESULT == 0) { timer_down_fade(c, m, 4, 0x088E8A60u); break; }
            ARG(1) = *H(m + 2);
            ARG(2) = 0x4B0;
            *H(m + 4) = 0x1E;
            *H(m + 6) = 0x4B0;
            ARG(0) = ARG(1) + 1;
            *H(m + 2) = (uint16_t)ARG(0);
            break;
        }
        ARG(0) = *B(m + 38);
        if (ARG(0) == 0) { timer_down_fade(c, m, 4, 0x088E8ABCu); break; }
        ARG(0) = 8; call(c, f_088E448C, 0x088E8A78u);
        ARG(0) = 0x78;
        ARG(1) = *H(m + 2);
        ARG(2) = 0xE10;
        *H(m + 4) = 0x78;
        *H(m + 6) = 0xE10;
        ARG(0) = ARG(1) + 1;
        *H(m + 2) = (uint16_t)ARG(0);
        break;
    case 2: {
        uint32_t t = (uint32_t)S16(m + 4);
        ARG(0) = t - 1;
        if (t != 0) { *H(m + 4) = (uint16_t)ARG(0); break; }
        ARG(0) = 8; call(c, f_088E45F0, 0x088E8AE0u);
        if (RESULT == 0) { timer_down_fade(c, m, 6, 0x088E8B34u); break; }
        call(c, f_088E450C, 0x088E8AF0u);
        ARG(0) = 0x78;
        ARG(1) = *H(m + 2);
        ARG(2) = 0x4B0;
        *H(m + 4) = 0x78;
        *H(m + 6) = 0x4B0;
        ARG(0) = ARG(1) + 1;
        *H(m + 2) = (uint16_t)ARG(0);
        break;
    }
    case 3: {
        uint32_t t = (uint32_t)S16(m + 4);
        ARG(0) = t - 1;
        if (t != 0) { *H(m + 4) = (uint16_t)ARG(0); break; }
        call(c, f_088E456C, 0x088E8B58u);
        if (RESULT == 0) { timer_down_fade(c, m, 6, 0x088E8B94u); break; }
        ARG(0) = (uint32_t)*H(m + 2) + 1;
        *H(m + 2) = (uint16_t)ARG(0);
        break;
    }
    case 4:
        call(c, f_088E3F44, 0x088E8BA4u);
        if (RESULT != 0) {
            ARG(0) = *H(m + 2);
            ARG(1) = 1;
            *B(m + 39) = 1;
            ARG(0) += 1;
            *H(m + 2) = (uint16_t)ARG(0);
        }
        break;
    default: { /* 5 */
        ARG(0) = *B(m + 43);
        ARG(1) = 5;
        if (ARG(0) == 4 || ARG(0) == 5) {
            ARG(1) = (int32_t)*B(m + 37) < 3;
            ARG(3) = (uint32_t)*H(m) + 1;
        } else {
            call(c, f_088DD114, 0x088E8BF8u);
            ARG(3) = (uint32_t)*H(m) + 1;
            ARG(0) = RESULT;
            c->r[8] = (int32_t)ARG(0) < 4;
            ARG(2) = *B(m + 37);
            /* the rows needed: 3 for under 4, 5 for under 6, else 7 */
            if (c->r[8] != 0) ARG(1) = 3;
            else {
                ARG(1) = 7;
                ARG(0) = (int32_t)ARG(0) < 6;
                if (ARG(0) != 0) ARG(1) = 5;
            }
            ARG(1) = (int32_t)ARG(2) < (int32_t)ARG(1);
        }
        ARG(0) = 9;
        if (ARG(1) == 0) { *H(m + 2) = 0; *H(m) = 9; }
        else { *H(m) = (uint16_t)ARG(3); *H(m + 2) = 0; }
        break;
    }
    }
common:
    ARG(0) = m; call(c, f_088E5B30, 0x088E8C58u);
    ARG(0) = m; call(c, f_088E492C, 0x088E8C60u);
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_ra(c, 24);
    frame_free(c, 0x20);
}

/* (m): the ranking screen's step machine (+2 the step, +4 the timer; s1 the text buffer
 * 0x08A3F2E2, s2 the 0x08B03F50 slot ids): 0 its set-up (0x088E5C28, +36 / +38 / +39 0, +40
 * 1), the next row's slot (+12, found by id from the 0x08B03EE0 table, +37 + 1), +32 whether
 * 0x088DD124 reaches it, 600 frames and the rank text (0x08A01438, 0x089F31AC; 0x088E499C);
 * 1 the timer down (0x088D561C and on at 0; under 480 any pad's 0x80 also moves on, and the
 * text 0x08A0144C is rebuilt); 2 the screen moves on (+40 0); 100 ends it (0x088D56C4). Each
 * frame draws the text (0x0880A6CC) and, under 480, the prompt (0x0880A7B0); then 0x088E5B30
 * and 0x088E492C. A 0x30 frame keeping s0..s2. */
SFA_FUNC(088E8C74, ranking_screen_steps) {
    gaddr s2 = get_s(c, 2);
    frame_alloc(c, 0x30);
    frame_keep_s(c, 32, 0);
    uint32_t m = ARG(0);
    set_s(c, 0, m);
    uint32_t step = *H(m + 2);
    ARG(1) = step;
    frame_keep_s(c, 36, 1);
    uint32_t text = 0x08A3F2E2u;
    set_s(c, 1, text);
    ARG(2) = 0x64;
    ARG(0) = 1;
    frame_keep_s(c, 40, 2);
    frame_keep_ra(c, 44);
    if (step == 0x64) {
        ARG(0) = m; call(c, f_088D56C4, 0x088E8E5Cu);
        goto draw;
    }
    ARG(2) = 2;
    if (step == 2) {
        ARG(0) = (uint32_t)*H(m) + 1;
        *B(m + 40) = 0;
        *H(m) = (uint16_t)ARG(0);
        *H(m + 2) = 0;
        goto draw;
    }
    if (step == 1) { ARG(0) = (uint32_t)S16(m + 4); goto count; }
    ARG(0) = text;
    if (step != 0) goto draw_text;

    /* step 0 */
    ARG(0) = m; call(c, f_088E5C28, 0x088E8CC8u);
    *B(m + 38) = 0;
    ARG(0) = 1;
    *B(m + 39) = 0;
    *B(m + 40) = 1;
    *B(m + 36) = 0;
    call(c, f_088DD124, 0x088E8CE0u);
    s2 = set_s(c, 2, 0x08B03F50u);
    {
        uint32_t id = (uint32_t)S8(RESULT + s2);
        ARG(2) = *B(m + 37);
        ARG(0) = id * 7 + ARG(2);
        ARG(2) += 1;
        *B(m + 37) = (uint8_t)ARG(2);
        ARG(3) = 0x08B00000u;
        ARG(1) = (uint32_t)S8(ARG(0) + 0x08B03EE0u);
        /* the slot from 7 down whose id matches, 0 when none does */
        ARG(0) = 7;
        ARG(2) = 7 + s2;
        for (;;) {
            ARG(2) = (uint32_t)S8(ARG(2));
            if (ARG(2) == ARG(1)) break;
            ARG(0) -= 1;
            ARG(2) = ARG(0) + s2;
            if ((int32_t)ARG(0) < 0) { ARG(0) = 0; break; }
        }
    }
    *W(m + 12) = ARG(0);
    call(c, f_088DD124, 0x088E8D4Cu);
    ARG(0) = *W(m + 12);
    ARG(1) = 0x258;
    ARG(2) = ((int32_t)RESULT < (int32_t)ARG(0)) ^ 1;
    *B(m + 32) = (uint8_t)ARG(2);
    *H(m + 4) = 0x258;
    ARG(0) += s2;
    ARG(2) = (uint32_t)S8(ARG(0)) + 1;
    ARG(0) = text; ARG(1) = 0x08A01438u;
    call(c, f_089F31AC, 0x088E8D80u);
    call(c, f_088E499C, 0x088E8D88u);
    ARG(0) = (uint32_t)*H(m + 2) + 1;
    *H(m + 2) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(m + 4);
count:
    ARG(0) -= 1;
    ARG(1) = ARG(0) << 16;
    *H(m + 4) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)ARG(1) >> 16);
    if (ARG(0) == 0) {
        call(c, f_088D561C, 0x088E8DB8u);
        ARG(0) = (uint32_t)*H(m + 2) + 1;
        *H(m + 2) = (uint16_t)ARG(0);
        goto draw;
    }
    {
        int late = (int32_t)S16(m + 4) < 480;
        ARG(0) = late;
        if (!late) { ARG(0) = text; goto draw_text; }
    }
    {
        uint32_t pads = 0x08E75BA0u;
        ARG(1) = *W(pads + 12);
        ARG(2) = *W(pads + 56);
        ARG(0) = *W(pads + 100);
        ARG(1) |= ARG(2);
        ARG(0) = (ARG(1) | ARG(0)) & 0x80;
        s2 = set_s(c, 2, 0x08B03F50u);
        if (ARG(0) != 0) {
            call(c, f_088D561C, 0x088E8E08u);
            ARG(0) = (uint32_t)*H(m + 2) + 1;
            *H(m + 2) = (uint16_t)ARG(0);
        }
    }
    ARG(0) = *W(m + 12) + s2;
    ARG(2) = (uint32_t)S8(ARG(0)) + 1;
    ARG(1) = 0x08A0144Cu;
    ARG(0) = text;
    call(c, f_089F31AC, 0x088E8E34u);
    ARG(0) = text;
    goto draw_text;
draw:
    ARG(0) = text;
draw_text:
    ARG(1) = 1; ARG(2) = 0x24; ARG(3) = 0xC8; c->r[8] = 0xB;
    call(c, f_0880A6CC, 0x088E8E74u);
    {
        int late = (int32_t)S16(m + 4) < 480;
        ARG(0) = 3;
        if (late) { ARG(1) = 0xE8; ARG(2) = 0xC9; call(c, f_0880A7B0, 0x088E8E90u); }
    }
    ARG(0) = m; call(c, f_088E5B30, 0x088E8E98u);
    ARG(0) = m; call(c, f_088E492C, 0x088E8EA0u);
    frame_take_s(c, 32, 0);
    frame_take_s(c, 36, 1);
    frame_take_s(c, 40, 2);
    frame_take_ra(c, 44);
    frame_free(c, 0x30);
}


#define PICK 0x08A3F2B2u   /* the slot the cursor is on (signed byte) */

void f_0880A6CC(Cpu *c);
void f_0880A7B0(Cpu *c);
void f_0880E788(Cpu *c);
void f_0880E898(Cpu *c);
void f_088D55F8(Cpu *c);
void f_088DD114(Cpu *c);
void f_088DD124(Cpu *c);
void f_088E701C(Cpu *c);
void f_088E76C0(Cpu *c);

/* The slot of the order list (s3: 8 ids) holding id, searched from 7 down; 0 when none does.
 * Left in r[slot] as the original does, with a0 the last id read. */
static void slot_of(Cpu *c, int slot, uint32_t id) {
    c->r[slot] = 7;
    ARG(0) = c->r[slot] + c->r[19];
    for (;;) {
        ARG(0) = (uint32_t)S8(ARG(0));
        if (ARG(0) == id) { c->r[slot] = (uint32_t)(int32_t)(int16_t)c->r[slot]; return; }
        c->r[slot] -= 1;
        ARG(0) = c->r[slot] + c->r[19];
        if ((int32_t)c->r[slot] < 0) break;
    }
    c->r[slot] = 0;
}

/* The order screen's rows and cursor, the rest of 0x088E7380 in its 0x70 frame (s0 / s4 / s1
 * / s2 the panel box, s3 the order list, s5 the screen, fp the names; +52 the rows, +56 the
 * last slot, +60 the wrap slot, +64 the pad). The panel (0x0880E788) and its lines
 * (0x0880E898) at 0xC0..0x160, nine rows of 16: each of the shown rows has its name (fp + 2
 * slot) and its 0x08A0141C label, in colour 0xB / 0xA, or 4 / 2 on the cursor (0x08A3F2B2), as
 * the slot is 0x088DD124's own or not. Fewer than 8 rows close the panel off at the bottom.
 * Then for each row its fighters' marks (0x08B03EE0 / 0x08B03F18 by slot and place: 0 the
 * mark 3, 2 the mark 0, else the 0x08A01420 text; a highlight on the last while 0x08E75930
 * bit 0x10 blinks, and on the next place to fill when +40 is 0). Last the pad moves the cursor
 * (bits 0xA up, 5 down, 0x088D55F8 each), wrapping past +56 to 0 and below 0 to +60, and
 * 0x088E701C (the screen, the slot) finishes. */
static void order_rows_draw(Cpu *c) {
    uint32_t x = c->r[21];
    ARG(1) = 0x30;
    c->r[20] = 0x160;
    ARG(0) = c->r[22]; ARG(2) = c->r[20]; ARG(3) = 0x30; c->r[8] = 0xFFFFFFFFu; c->r[9] = 0xE;
    f_0880E898(c);
    c->r[23] = 0x08A0141Cu;
    c->r[17] = 0x40;
    c->r[16] = 0;
    /* the nine rows: their lines, and the names of those shown */
    do {
        slot_of(c, 18, c->r[16]);
        ARG(0) = c->r[22]; ARG(1) = c->r[17]; ARG(2) = c->r[20]; ARG(3) = c->r[17];
        c->r[8] = 0xFFFFFFFFu; c->r[9] = 0xE;
        f_0880E898(c);
        ARG(0) = (int32_t)c->r[16] < (int32_t)*W(c->r[29] + 52);
        ARG(1) = c->r[16] + 1;
        if (ARG(0) != 0) {
            f_088DD124(c);
            ARG(0) = (uint32_t)S8(PICK);
            int own = c->r[18] == RESULT;
            ARG(1) = ARG(0);
            if (own) ARG(0) = c->r[16] == ARG(1) ? 4 : 0xB;
            else ARG(0) = c->r[16] == ARG(1) ? 2 : 0xA;
            *H(c->r[29] + 68) = (uint16_t)c->r[20];
            c->r[20] = ARG(0);
            ARG(0) = c->r[18] + c->r[18] + c->r[30];
            ARG(2) = 0xC8; ARG(1) = 1; ARG(3) = c->r[17]; c->r[8] = c->r[20];
            f_0880A6CC(c);
            ARG(2) = 0xD0; ARG(0) = c->r[23]; ARG(1) = 1; ARG(3) = c->r[17]; c->r[8] = c->r[20];
            f_0880A6CC(c);
            c->r[20] = (uint32_t)S16(c->r[29] + 68);
            ARG(1) = c->r[16] + 1;
        }
        ARG(0) = c->r[17] + 0x10;
        c->r[16] = (uint32_t)(int32_t)(int16_t)ARG(1);
        c->r[17] = (uint32_t)(int32_t)(int16_t)ARG(0);
        ARG(0) = (int32_t)c->r[16] < 9;
    } while (ARG(0) != 0);
    c->r[17] = 0x160;
    c->r[16] = 0xC0;
    ARG(0) = 0xE0; ARG(1) = 0x40; ARG(2) = c->r[17]; ARG(3) = c->r[16];
    c->r[8] = 0xFFFFFFFFu; c->r[9] = 0xE;
    f_0880E898(c);
    if ((int32_t)*W(c->r[29] + 52) < 8) {
        /* fewer rows: the panel closed off below the last */
        uint32_t d = (7 - *W(c->r[29] + 56)) << 4;
        ARG(1) = (uint32_t)(int32_t)(int16_t)(c->r[16] - d) + 1;
        c->r[16] = (uint32_t)(int32_t)(int16_t)(c->r[17] - d);
        ARG(0) = ARG(1) << 16;
        c->r[17] = (uint32_t)(int32_t)(int16_t)ARG(1);
        c->r[18] = 0x161;
        c->r[20] = 0xC0000000u;
        ARG(3) = 0xC1; ARG(0) = 0xC0; ARG(1) = c->r[17]; ARG(2) = c->r[18]; c->r[8] = c->r[20]; c->r[9] = 0x10;
        f_0880E788(c);
        ARG(0) = (uint32_t)(int32_t)(int16_t)(c->r[16] + 1);
        ARG(1) = 0x30; ARG(2) = c->r[18]; ARG(3) = c->r[17]; c->r[8] = c->r[20]; c->r[9] = 0x10;
        f_0880E788(c);
    }
    ARG(0) = *W(c->r[29] + 52);
    c->r[17] = 0;
    c->r[20] = 0x40;
    if ((int32_t)ARG(0) > 0) {
        *W(c->r[29] + 48) = 0x08B03F18u;
        *W(c->r[29] + 44) = 0x08A01420u;
        c->r[23] = 0x08B03EE0u;
        c->r[30] = 0x08E75910u;
        do {
            /* row r17 at y r20: its places */
            ARG(0) = *B(x + 37);
            ARG(2) = c->r[20] + 0x10;
            c->r[18] = 0;
            ARG(1) = ARG(0) - 1;
            c->r[22] = (uint32_t)(int32_t)(int16_t)ARG(2);
            if ((int32_t)c->r[18] < (int32_t)ARG(1)) {
                do {
                    slot_of(c, 16, c->r[17]);
                    ARG(0) = c->r[16] * 7 + c->r[18];
                    ARG(1) = (uint32_t)S8(ARG(0) + c->r[23]) << 4;
                    ARG(2) = *W(c->r[29] + 48);
                    ARG(0) = (uint32_t)S8(ARG(0) + ARG(2)) + 1;
                    ARG(1) += 0xE0;
                    c->r[16] = (uint32_t)(int32_t)(int16_t)ARG(1);
                    ARG(0) = (uint32_t)(int32_t)(int16_t)ARG(0);
                    if (ARG(0) == 0) {
                        ARG(0) = 3; ARG(1) = c->r[16]; ARG(2) = c->r[20];
                        f_0880A7B0(c);
                    } else if (ARG(0) == 2) {
                        ARG(0) = 0; ARG(1) = c->r[16]; ARG(2) = c->r[20];
                        f_0880A7B0(c);
                    } else {
                        ARG(1) = 2;
                        ARG(0) = *W(c->r[29] + 44); ARG(2) = c->r[16] + 4; ARG(1) = 1;
                        ARG(3) = c->r[20]; c->r[8] = 0xB;
                        f_0880A6CC(c);
                    }
                    ARG(0) = *B(x + 37);
                    ARG(1) = ARG(0) - *B(x + 40) - 1;
                    {
                        int last = c->r[18] == ARG(1);
                        ARG(1) = c->r[18] + 1;
                        if (last && (*B(c->r[30] + 32) & 0x10) != 0) {
                            /* the place being filled, blinking */
                            ARG(2) = (uint32_t)(int32_t)(int16_t)(c->r[16] + 0x10);
                            c->r[8] = 0x98FFFFFFu;
                            ARG(0) = c->r[16]; ARG(1) = c->r[20]; ARG(3) = c->r[22]; c->r[9] = 0xE;
                            f_0880E788(c);
                            ARG(0) = *B(x + 37);
                            ARG(1) = c->r[18] + 1;
                        } else if (last) ARG(1) = c->r[18] + 1;
                    }
                    c->r[18] = (uint32_t)(int32_t)(int16_t)ARG(1);
                    ARG(1) = (int32_t)c->r[18] < (int32_t)(ARG(0) - 1);
                    c->r[16] = 7;
                } while (ARG(1) != 0);
            }
            ARG(1) = *B(x + 40);
            if (ARG(1) == 0 && ARG(0) != 0) {
                ARG(2) = *B(c->r[30] + 32) & 0x10;
                int blink = ARG(2) != 0;
                ARG(2) = ARG(1);
                if (blink) {
                    /* the next place to fill, blinking: after the row's last */
                    ARG(1) = 7;
                    ARG(0) -= ARG(2);
                    ARG(2) = 7 + c->r[19];
                    for (;;) {
                        ARG(2) = (uint32_t)S8(ARG(2));
                        int found = ARG(2) == c->r[17];
                        ARG(2) = ARG(1) << 3;
                        if (found) { ARG(1) = ARG(2) - ARG(1); ARG(0) = ARG(1) + ARG(0); break; }
                        ARG(1) -= 1;
                        ARG(2) = ARG(1) + c->r[19];
                        if ((int32_t)ARG(1) < 0) break;
                    }
                    ARG(0) = ((uint32_t)S8(ARG(0) + c->r[23] - 1) << 4) + 0xE0;
                    ARG(0) = (uint32_t)(int32_t)(int16_t)ARG(0);
                    ARG(2) = (uint32_t)(int32_t)(int16_t)(ARG(0) + 0x10);
                    c->r[8] = 0x88ACACACu;
                    ARG(1) = c->r[20]; ARG(3) = c->r[22]; c->r[9] = 0xE;
                    f_0880E788(c);
                }
            }
            ARG(0) = c->r[17] + 1;
            ARG(1) = *W(c->r[29] + 52);
            c->r[17] = (uint32_t)(int32_t)(int16_t)ARG(0);
            ARG(0) = (int32_t)c->r[17] < (int32_t)ARG(1);
            c->r[20] = c->r[22];
        } while (ARG(0) != 0);
    }
    /* the cursor */
    ARG(1) = *W(c->r[29] + 64);
    ARG(0) = *W(ARG(1) + 12);
    ARG(2) = ARG(0) & 0xA;
    ARG(0) &= 5;
    if (ARG(2) != 0) {
        c->r[16] = ARG(1); f_088D55F8(c);
        ARG(1) = 0x08A40000u;
        ARG(2) = (uint32_t)S8(PICK) - 1;
        ARG(0) = *W(c->r[16] + 12);
        *B(PICK) = (uint8_t)ARG(2);
        ARG(0) &= 5;
    }
    c->r[16] = 0x08A40000u;
    if (ARG(0) != 0) {
        f_088D55F8(c);
        ARG(0) = (uint32_t)S8(PICK) + 1;
        *B(PICK) = (uint8_t)ARG(0);
    }
    ARG(1) = *W(c->r[29] + 56);
    ARG(0) = (uint32_t)S8(PICK);
    if ((int32_t)ARG(1) < (int32_t)ARG(0)) {
        *B(PICK) = 0;
        ARG(0) = (uint32_t)S8(PICK);
        ARG(1) = ARG(0);
    } else {
        ARG(1) = ARG(0);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = (uint32_t)S16(c->r[29] + 60);
            *B(PICK) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)S8(PICK);
            ARG(1) = ARG(0);
        }
    }
    ARG(0) = x; f_088E701C(c);
    uint32_t sp = c->r[29];
    c->r[16] = *W(sp + 72);
    c->r[17] = *W(sp + 76);
    c->r[18] = *W(sp + 80);
    c->r[19] = *W(sp + 84);
    c->r[20] = *W(sp + 88);
    c->r[21] = *W(sp + 92);
    c->r[22] = *W(sp + 96);
    c->r[23] = *W(sp + 100);
    c->r[30] = *W(sp + 104);
    c->r[31] = *W(sp + 108);
    c->r[29] += 0x70;
}

/* The own slot's box (s0 / s4 / s1 / s2), where 0x088E7380 branches in for a slot that is the
 * cursor's, then the rows. */
SFA_FUNC(088E76C0, order_screen_draw) {
    ARG(0) = get_s(c, 0); ARG(1) = get_s(c, 4); ARG(2) = get_s(c, 1); ARG(3) = get_s(c, 2);
    c->r[9] = 0xE; c->r[8] = 0x88808000u;
    call(c, f_0880E788, 0x088E76E0u);
    set_s(c, 6, 0xC0);
    order_rows_draw(c);
}

/* (x): the order screen (x +43 the stage, +37 the rows): the rows shown (+37 - 1, else 3 / 5
 * / 7 by 0x088DD114's count, 3 on stage 4 / 5) go into +52, the last slot +56 and the wrap slot
 * +60; on a first visit (0x08A3F2B1 clear, one row) the cursor starts on 0x088DD124's slot.
 * The left panel (0xC0..0x160 by 0x30..0xC0) with its column lines, each of the nine columns
 * shown its name (0x08A3F2A1 + 2 slot, 0xB for 0x088DD124's own, else 0xA); then the own and
 * the cursor's rows and columns boxed (a different colour where the cursor is not on the own
 * slot), the rest in 0x088E76C0's rows. A 0x70 frame keeping s0..s7, fp and ra; +64 the pad. */
SFA_FUNC(088E7380, order_screen) {
    c->r[29] -= 0x70;
    uint32_t sp = c->r[29];
    *W(sp + 92) = c->r[21];
    uint32_t x = ARG(0);
    c->r[21] = x;
    ARG(2) = 0x08E70000u;
    *W(sp + 84) = c->r[19];
    *W(sp + 104) = c->r[30];
    ARG(0) = *B(x + 43);
    ARG(2) = 0x08E75BA0u;
    c->r[19] = 0x08B03F50u;
    c->r[30] = 0x08A3F2A1u;
    *W(sp + 72) = c->r[16];
    ARG(1) = 4;
    *W(sp + 64) = ARG(2);
    c->r[16] = 0x08A40000u;
    *W(sp + 76) = c->r[17];
    *W(sp + 80) = c->r[18];
    *W(sp + 88) = c->r[20];
    *W(sp + 96) = c->r[22];
    *W(sp + 100) = c->r[23];
    *W(sp + 108) = c->r[31];
    c->r[17] = 0x08A40000u;
    if (ARG(0) == 4 || (ARG(1) = 5, ARG(0) == 5)) {
        ARG(0) = (uint32_t)*B(x + 37) - 1;
        ARG(1) = 3;
    } else {
        call(c, f_088DD114, 0x088E7404u);
        ARG(0) = *B(x + 37);
        ARG(2) = RESULT;
        ARG(1) = 3;
        ARG(3) = (int32_t)ARG(2) < 4;
        ARG(0) -= 1;
        if (ARG(3) == 0) {
            ARG(1) = 7;
            ARG(2) = (int32_t)ARG(2) < 6;
            if (ARG(2) != 0) ARG(1) = 5;
        }
        ARG(1) = (uint32_t)(int32_t)(int16_t)ARG(1);
    }
    ARG(2) = ARG(1) + 1;
    *W(sp + 56) = ARG(1);
    *W(sp + 52) = ARG(2);
    *H(sp + 60) = (uint16_t)ARG(1);
    if (ARG(0) != 0) *B(0x08A3F2B1u) = 0;
    else {
        ARG(0) = (uint32_t)S8(0x08A3F2B1u);
        if (ARG(0) == 0) {
            /* the first visit: the cursor on the own slot */
            call(c, f_088DD124, 0x088E745Cu);
            ARG(0) = 1;
            *B(0x08A3F2B2u) = (uint8_t)RESULT;
            *B(0x08A3F2B1u) = 1;
        }
    }
    c->r[23] = 0xC0;
    c->r[22] = 0x30;
    c->r[8] = 0x808080A0u;
    ARG(2) = 0x160;
    ARG(0) = c->r[23]; ARG(1) = c->r[22]; ARG(3) = c->r[23]; c->r[9] = 0xE;
    call(c, f_0880E788, 0x088E7498u);
    ARG(0) = c->r[23]; ARG(1) = c->r[22]; ARG(2) = c->r[23]; ARG(3) = c->r[23];
    c->r[8] = 0xFFFFFFFFu; c->r[9] = 0xE;
    call(c, f_0880E898, 0x088E74B4u);
    c->r[20] = 0xE0;
    c->r[16] = 0;
    /* the nine columns: their lines, and the names of those shown */
    do {
        slot_of(c, 17, c->r[16]);
        ARG(0) = c->r[20]; ARG(1) = c->r[22]; ARG(2) = c->r[20]; ARG(3) = c->r[23];
        c->r[8] = 0xFFFFFFFFu; c->r[9] = 0xE;
        call(c, f_0880E898, 0x088E7504u);
        ARG(0) = (int32_t)c->r[16] < (int32_t)*W(sp + 52);
        ARG(1) = c->r[16] + 1;
        if (ARG(0) != 0) {
            c->r[18] = c->r[17] + c->r[17] + c->r[30];
            c->r[17] = 0xA;
            call(c, f_088DD124, 0x088E7524u);
            if (RESULT == c->r[16]) c->r[17] = 0xB;
            ARG(2) = c->r[20] + 4; ARG(0) = c->r[18]; ARG(1) = 1; ARG(3) = c->r[22]; c->r[8] = c->r[17];
            call(c, f_0880A6CC, 0x088E7544u);
            ARG(1) = c->r[16] + 1;
        }
        ARG(0) = c->r[20] + 0x10;
        c->r[16] = (uint32_t)(int32_t)(int16_t)ARG(1);
        c->r[20] = (uint32_t)(int32_t)(int16_t)ARG(0);
        ARG(0) = (int32_t)c->r[16] < 9;
    } while (ARG(0) != 0);
    /* the own row (0x40 + 16 slot), and the cursor's when it is elsewhere */
    c->r[20] = 0xC0;
    call(c, f_088DD124, 0x088E756Cu);
    c->r[16] = (uint32_t)(int32_t)(int16_t)((RESULT << 4) + 0x40);
    ARG(0) = c->r[16] + 0x10;
    c->r[17] = (uint32_t)(int32_t)(int16_t)ARG(0);
    ARG(0) = 0x08A40000u;
    c->r[18] = 0x160;
    c->r[22] = (uint32_t)S8(0x08A3F2B2u);
    call(c, f_088DD124, 0x088E7598u);
    if (c->r[22] == RESULT) {
        ARG(0) = c->r[20]; ARG(1) = c->r[16]; ARG(2) = c->r[18]; ARG(3) = c->r[17]; c->r[9] = 0xE;
        c->r[8] = 0x88808000u;
        call(c, f_0880E788, 0x088E7620u);
        c->r[22] = 0x08A40000u;
    } else {
        ARG(0) = c->r[20]; ARG(1) = c->r[16]; ARG(2) = c->r[18]; ARG(3) = c->r[17]; c->r[9] = 0xE;
        c->r[8] = 0x44808000u;
        call(c, f_0880E788, 0x088E75C0u);
        c->r[22] = 0x08A40000u;
        c->r[8] = 0x66010000u;
        ARG(1) = (uint32_t)(int32_t)(int16_t)(((uint32_t)S8(0x08A3F2B2u) << 4) + 0x40);
        ARG(3) = (uint32_t)(int32_t)(int16_t)(ARG(1) + 0x10);
        ARG(0) = c->r[20]; ARG(2) = c->r[18]; c->r[9] = 0xE;
        c->r[8] = 0x66008080u;
        call(c, f_0880E788, 0x088E75FCu);
    }
    /* the own column (0xE0 + 16 slot), and the cursor's when it is elsewhere */
    call(c, f_088DD124, 0x088E762Cu);
    c->r[16] = (uint32_t)(int32_t)(int16_t)((RESULT << 4) + 0xE0);
    ARG(0) = c->r[16] + 0x10;
    c->r[20] = 0x30;
    c->r[17] = (uint32_t)(int32_t)(int16_t)ARG(0);
    c->r[18] = 0xC0;
    c->r[23] = (uint32_t)S8(c->r[22] - 3406);
    call(c, f_088DD124, 0x088E7658u);
    c->r[8] = 0x88810000u;
    if (c->r[23] == RESULT) { f_088E76C0(c); return; }
    ARG(0) = c->r[16]; ARG(1) = c->r[20]; ARG(2) = c->r[17]; ARG(3) = c->r[18]; c->r[9] = 0xE;
    c->r[8] = 0x66808000u;
    call(c, f_0880E788, 0x088E7680u);
    ARG(0) = (uint32_t)(int32_t)(int16_t)(((uint32_t)S8(c->r[22] - 3406) << 4) + 0xE0);
    c->r[8] = 0x44010000u;
    ARG(2) = (uint32_t)(int32_t)(int16_t)(ARG(0) + 0x10);
    ARG(1) = c->r[20]; ARG(3) = c->r[18]; c->r[9] = 0xE;
    c->r[8] = 0x44008080u;
    call(c, f_0880E788, 0x088E76B8u);
    c->r[22] = 0xC0;
    order_rows_draw(c);
}


#define BR_X     0x08A3F258u   /* the bracket's x (+8 its y at 0x08A3F260) */
#define BR_W     0x08A3F262u   /* its width */
#define BR_GROW  0x08A3F26Cu   /* how far the lines have grown (16-bit) */
#define BR_HOLD  0x08A3F26Eu   /* set once the growth is to stop */

void f_0880A838(Cpu *c);
void f_0880E788(Cpu *c);
void f_088DD124(Cpu *c);
void f_088E4B5C(Cpu *c);

/* The low 16 bits of v, sign-extended, as the original's << 16 / >> 16 pairs leave them. */
static uint32_t h16(uint32_t v) { return (uint32_t)(int32_t)(int16_t)v; }

/* (x): the tournament bracket: its two panel boxes (0x0880E788), then for each of the 8 teams
 * (+64): its slot (0x08B03F50, from 7 down), its lines' corner points into 0x08B03F80 (the
 * 0x08A3F260 layout, + or - each level's step by the team's bits), each level's two lines
 * (white) up to where the team went out, the trophy (0x0880A838) at the top for a winner; then
 * the lines grown so far (BR_GROW) in red, level by level while the team's 0x08B03F18 results
 * last, and the team's name box and name (0x088E4B5C; 0xA for 0x088DD124's own team, the box
 * brighter). The growth runs on by one each frame while 0x08A3F26E is set (x +39 sets it), and
 * at the longest line (+40) stops there and clears it. A 0x80 frame keeping s0..s7, fp and ra. */
SFA_FUNC(088E69CC, bracket_draw) {
    gaddr sp = frame_alloc(c, 0x80);
    ARG(1) = 0;
    *W(sp + 60) = ARG(0);
    *W(sp + 80) = get_s(c, 0);
    *H(sp + 40) = 0;
    set_s(c, 0, 0x08A40000u);
    ARG(2) = (uint32_t)S16(BR_W);
    ARG(0) = 0x67 - ARG(2);
    ARG(1) = ARG(0) << 16;
    ARG(0) = ARG(2) + 0x79;
    *W(sp + 84) = get_s(c, 1);
    ARG(3) = ARG(0) << 16;
    set_s(c, 1, 0x08A40000u);
    *W(sp + 88) = get_s(c, 2);
    ARG(0) = (uint32_t)S16(BR_X);
    set_s(c, 2, BR_X);
    ARG(2) = (uint32_t)S16(BR_X + 8);
    ARG(0) = h16(ARG(0) - 5);
    ARG(2) = h16(ARG(2) + 0x2A);
    ARG(1) = (uint32_t)((int32_t)ARG(1) >> 16);
    ARG(3) = (uint32_t)((int32_t)ARG(3) >> 16);
    set_reg(c, R_T1, 0xE);
    *W(sp + 92) = get_s(c, 3);
    *W(sp + 96) = get_s(c, 4);
    *W(sp + 100) = get_s(c, 5);
    *W(sp + 104) = get_s(c, 6);
    *W(sp + 108) = get_s(c, 7);
    *W(sp + 112) = get_reg(c, R_S8);
    *W(sp + 116) = return_address(c);
    ARG(4) = 0x80F0F060u;
    call(c, f_0880E788, 0x088E6A60u);
    ARG(0) = (uint32_t)S16(BR_X);
    ARG(2) = (uint32_t)S16(BR_W);
    ARG(3) = (uint32_t)S16(BR_X + 8);
    ARG(3) = (ARG(3) + 0x28) << 16;
    ARG(1) = 0x69 - ARG(2);
    set_reg(c, R_T0, ARG(2) + 0x77);
    ARG(2) = (uint32_t)((int32_t)ARG(3) >> 16);
    ARG(3) = h16(get_reg(c, R_T0));
    ARG(0) = h16(ARG(0) - 3);
    ARG(1) = h16(ARG(1));
    set_reg(c, R_T1, 0xE);
    ARG(4) = 0xD0000040u;
    call(c, f_0880E788, 0x088E6AB0u);
    ARG(0) = 0;
    *H(sp + 64) = 0;
    ARG(1) = 0x08B03F18u;
    *W(sp + 48) = 0x08B03F18u;
    *W(sp + 32) = 0x08B03F80u;
    ARG(1) = BR_W;
    ARG(0) = 0x08B03F50u;
    *W(sp + 68) = BR_W;
    *W(sp + 72) = 0x08B03F50u;
    *W(sp + 36) = get_s(c, 2);
    do {
        /* team r20: its slot */
        set_s(c, 4, (uint32_t)S16(sp + 64));
        set_s(c, 5, *W(sp + 32));
        set_s(c, 6, *W(sp + 36));
        ARG(0) = 7;
        set_s(c, 3, 3);
        set_reg(c, R_T0, *W(sp + 68));
        ARG(1) = *W(sp + 72);
        for (;;) {
            ARG(1) = (uint32_t)S8(ARG(0) + ARG(1));
            if (ARG(1) == get_s(c, 4)) { ARG(0) = h16(ARG(0)); *W(sp + 52) = ARG(0); break; }
            ARG(0) -= 1;
            if ((int32_t)ARG(0) < 0) { ARG(0) = 0; *W(sp + 52) = 0; break; }
            ARG(1) = *W(sp + 72);
        }
        /* the corner points, from the top level down: each step + or - by the team's bit */
        ARG(0) = *W(sp + 52);
        ARG(3) = (uint32_t)S16(get_reg(c, R_T0) + 8);
        *H(sp + 56) = (uint16_t)ARG(0);
        ARG(1) = ARG(0) << 3;
        *H(get_s(c, 5) + 8) = (uint16_t)ARG(3);
        ARG(0) = ARG(1) - ARG(0);
        ARG(2) = get_s(c, 3);
        *W(sp + 44) = ARG(0);
        do {
            ARG(0) = ARG(2) + ARG(2);
            ARG(1) = ARG(0) + get_reg(c, R_T0);
            set_reg(c, R_T1, (uint32_t)S16(ARG(1) + 2));
            ARG(1) = (uint32_t)S16(ARG(1));
            set_reg(c, R_T2, (uint32_t)((int32_t)get_s(c, 4) >> (ARG(2) & 31)));
            ARG(1) = (get_reg(c, R_T1) - ARG(1)) << 16;
            set_reg(c, R_T1, get_reg(c, R_T2) & 1);
            ARG(1) = (uint32_t)((int32_t)ARG(1) >> 16);
            ARG(1) = get_reg(c, R_T1) == 0 ? h16(ARG(3) + ARG(1)) : h16(ARG(3) - ARG(1));
            ARG(3) = ARG(1);
            ARG(1) = ARG(2) - 1;
            ARG(0) += get_s(c, 5);
            ARG(2) = h16(ARG(1));
            *H(ARG(0)) = (uint16_t)ARG(3);
        } while ((int32_t)ARG(2) >= 0);
        /* the white lines, level by level up to where the team went out */
        set_s(c, 2, 0);
        ARG(0) = 0;
        for (;;) {
            ARG(1) = ARG(0) + get_s(c, 6);
            ARG(0) += get_s(c, 5);
            set_s(c, 1, (uint32_t)S16(ARG(1) + 2));
            ARG(2) = (uint32_t)S16(ARG(0));
            ARG(1) = (uint32_t)S16(ARG(1));
            ARG(0) = (uint32_t)S16(ARG(0) + 2);
            set_s(c, 0, h16(ARG(2) + 0x70));
            ARG(1) -= 1;
            set_s(c, 7, h16(ARG(0) + 0x70));
            ARG(2) = get_s(c, 0) - 1;
            ARG(0) = ARG(1) << 16;
            set_reg(c, R_S8, h16(ARG(2)));
            ARG(1) = (get_s(c, 1) + 2) << 16;
            ARG(2) = get_s(c, 0) + 2;
            *W(sp + 76) = get_s(c, 0);
            set_s(c, 0, (uint32_t)((int32_t)ARG(1) >> 16));
            ARG(0) = (uint32_t)((int32_t)ARG(0) >> 16);
            ARG(3) = h16(ARG(2));
            ARG(1) = get_reg(c, R_S8); ARG(2) = get_s(c, 0); set_reg(c, R_T0, 0xFFFFFFFFu); ARG(5) = 0xE;
            call(c, f_0880E788, 0x088E6C34u);
            ARG(0) = h16(get_s(c, 1) - 1);
            ARG(3) = h16(get_s(c, 7) + 2);
            ARG(1) = get_reg(c, R_S8); ARG(2) = get_s(c, 0); set_reg(c, R_T0, 0xFFFFFFFFu); ARG(5) = 0xE;
            call(c, f_0880E788, 0x088E6C60u);
            ARG(0) = (uint32_t)((int32_t)get_s(c, 4) >> (get_s(c, 2) & 31)) & 1;
            set_s(c, 0, *W(sp + 76));
            if (ARG(0) != 0) break;           /* out at this level */
            ARG(0) = get_s(c, 2) + 1;
            if (get_s(c, 2) == get_s(c, 3)) {
                /* the winner: the trophy above */
                ARG(1) = get_s(c, 1) + 4; ARG(2) = get_s(c, 0) - 0x20; ARG(0) = 0;
                call(c, f_0880A838, 0x088E6C88u);
                ARG(0) = get_s(c, 2) + 1;
            }
            set_s(c, 2, h16(ARG(0)));
            ARG(0) = (int32_t)get_s(c, 2) < 4;
            int more = ARG(0) != 0;
            ARG(0) = get_s(c, 2) + get_s(c, 2);
            if (!more) break;
        }
        /* the red lines grown so far, while the team's results last */
        set_s(c, 3, 0);
        set_s(c, 6, 0);
        ARG(0) = *W(sp + 44);
        for (;;) {
            set_reg(c, R_S8, *W(sp + 48));
            ARG(0) += get_s(c, 6);
            set_reg(c, R_S8, ARG(0) + get_reg(c, R_S8));
            if (get_s(c, 6) == 0) {
                ARG(0) = (uint32_t)S8(get_reg(c, R_S8));
                int none = (int32_t)ARG(0) <= 0;
                ARG(0) = 0x08B00000u;
                if (none) goto name;
            }
            ARG(1) = *W(sp + 36);
            ARG(0) = get_s(c, 6) + get_s(c, 6);
            ARG(2) = *W(sp + 32);
            ARG(1) = ARG(0) + ARG(1);
            set_reg(c, R_T0, (uint32_t)S16(ARG(1)));
            ARG(0) += ARG(2);
            set_s(c, 2, (uint32_t)S16(ARG(1) + 2));
            ARG(1) = (uint32_t)S16(ARG(0));
            ARG(0) = (uint32_t)S16(ARG(0) + 2);
            set_s(c, 1, h16(ARG(1) + 0x70));
            set_s(c, 5, h16(ARG(0) + 0x70));
            ARG(1) += 0x70;
            ARG(0) += 0x70;
            ARG(3) = get_reg(c, R_T0) - get_s(c, 2);
            set_s(c, 7, get_s(c, 1) - get_s(c, 5));
            set_s(c, 0, h16(ARG(3)));
            set_s(c, 4, h16(get_s(c, 7)));
            ARG(0) = (uint32_t)S16(BR_GROW);
            if ((int32_t)get_s(c, 0) < 0) { ARG(1) = 0 - get_s(c, 0); set_s(c, 0, h16(ARG(1))); }
            ARG(1) = (int32_t)get_s(c, 3) < (int32_t)ARG(0);
            if ((int32_t)get_s(c, 4) < 0) {
                ARG(1) = 0 - get_s(c, 4);
                set_s(c, 4, h16(ARG(1)));
                ARG(1) = (int32_t)get_s(c, 3) < (int32_t)ARG(0);
            }
            {
                /* the across part */
                int left = ARG(1) != 0;
                ARG(1) = get_s(c, 1) - 2;
                if (left) {
                    ARG(0) -= get_s(c, 3);
                    set_reg(c, R_T1, h16(ARG(1)));
                    ARG(2) = (int32_t)ARG(0) < (int32_t)get_s(c, 0);
                    if (ARG(2) != 0) {
                        ARG(0) = (int32_t)ARG(3) <= 0 ? h16(get_reg(c, R_T0) + ARG(0)) : h16(get_reg(c, R_T0) - ARG(0));
                        set_s(c, 2, ARG(0));
                    }
                    ARG(2) = h16(get_s(c, 2) + 3);
                    ARG(1) = get_s(c, 1) + 3;
                    ARG(0) = h16(get_reg(c, R_T0) - 2);
                    ARG(3) = h16(ARG(1));
                    ARG(1) = get_reg(c, R_T1);
                    set_reg(c, R_T1, 0xE);
                    ARG(4) = 0xFFFF0000u;
                    call(c, f_0880E788, 0x088E6DC0u);
                }
            }
            set_s(c, 3, h16(get_s(c, 3) + get_s(c, 0)));
            ARG(0) = (uint32_t)S8(get_reg(c, R_S8));
            if ((int32_t)ARG(0) > 0) {
                /* the up part, once it has won this level */
                ARG(0) = (uint32_t)S16(BR_GROW);
                ARG(1) = (int32_t)get_s(c, 3) < (int32_t)ARG(0);
                int left = ARG(1) != 0;
                ARG(1) = get_s(c, 1) - 2;
                if (left) {
                    ARG(0) -= get_s(c, 3);
                    set_reg(c, R_T0, h16(ARG(1)));
                    ARG(2) = (int32_t)ARG(0) < (int32_t)get_s(c, 4);
                    if (ARG(2) != 0) {
                        ARG(0) = (int32_t)get_s(c, 7) <= 0 ? h16(get_s(c, 1) + ARG(0)) : h16(get_s(c, 1) - ARG(0));
                        set_s(c, 5, ARG(0));
                    }
                    ARG(2) = h16(get_s(c, 2) + 3);
                    ARG(1) = get_s(c, 5) + 3;
                    ARG(0) = h16(get_s(c, 2) - 2);
                    ARG(3) = h16(ARG(1));
                    ARG(1) = get_reg(c, R_T0);
                    set_reg(c, R_T1, 0xE);
                    ARG(4) = 0xFFFF0000u;
                    call(c, f_0880E788, 0x088E6E54u);
                }
                set_s(c, 3, h16(get_s(c, 3) + get_s(c, 4)));
            }
            ARG(0) = (uint32_t)S16(sp + 40);
            ARG(0) = (int32_t)ARG(0) < (int32_t)get_s(c, 3);
            if (ARG(0) != 0) *H(sp + 40) = (uint16_t)get_s(c, 3);
            ARG(0) = (uint32_t)S8(get_reg(c, R_S8));
            {
                int out = (int32_t)ARG(0) <= 0;
                ARG(0) = 0x08B00000u;
                if (out) break;
            }
            set_s(c, 6, h16(get_s(c, 6) + 1));
            ARG(0) = (int32_t)get_s(c, 6) < 4;
            if (ARG(0) == 0) { ARG(0) = 0x08B00000u; break; }
            ARG(0) = *W(sp + 44);
        }
name:
        /* the team's name box and name */
        set_s(c, 2, h16(h16((uint32_t)S16(0x08B03F80u) - 8) + 0x70));
        ARG(0) = 0x08A40000u;
        ARG(0) = (uint32_t)S16(BR_X) + 0xFFFFFF66u;
        set_s(c, 1, h16(ARG(0)));
        call(c, f_088DD124, 0x088E6ECCu);
        ARG(3) = h16(get_s(c, 1) - 3);
        set_reg(c, R_T0, h16(get_s(c, 1) + 0x93));
        set_reg(c, R_T1, h16(get_s(c, 2) + 0x11));
        ARG(0) = h16(get_s(c, 2) - 1);
        ARG(1) = *W(sp + 52);
        {
            uint32_t colour = ARG(1) != RESULT ? 0xA0000000u : 0xA0800000u;
            uint32_t ra = ARG(1) != RESULT ? 0x088E6F54u : 0x088E6F28u;
            ARG(1) = ARG(0);
            ARG(2) = colour;
            ARG(0) = ARG(3);
            set_reg(c, R_T2, colour + 0x80);
            ARG(2) = get_reg(c, R_T0);
            ARG(3) = get_reg(c, R_T1);
            set_reg(c, R_T0, get_reg(c, R_T2));
            ARG(5) = 0xE;
            call(c, f_0880E788, ra);
        }
        set_s(c, 0, 0);
        call(c, f_088DD124, 0x088E6F5Cu);
        ARG(0) = *W(sp + 52);
        if (ARG(0) == RESULT) set_s(c, 0, 0xA);
        set_s(c, 3, *W(sp + 60));
        ARG(1) = (uint32_t)S16(sp + 56);
        ARG(0) = get_s(c, 3); ARG(2) = get_s(c, 1); ARG(3) = get_s(c, 2); set_reg(c, R_T0, 0x10); ARG(5) = get_s(c, 0);
        call(c, f_088E4B5C, 0x088E6F88u);
        ARG(0) = h16((uint32_t)S16(sp + 64) + 1);
        ARG(1) = (int32_t)ARG(0) < 8;
        *H(sp + 64) = (uint16_t)ARG(0);
    } while (ARG(1) != 0);
    /* the growth: on by one while 0x08A3F26E is set, stopping at the longest line */
    ARG(1) = *B(get_s(c, 3) + 39);
    ARG(2) = 0x08A40000u;
    ARG(0) = (uint32_t)S16(BR_GROW);
    if (ARG(1) != 0) { ARG(1) = 1; ARG(3) = 0x08A40000u; *B(BR_HOLD) = 1; }
    ARG(1) = (uint32_t)S16(sp + 40);
    set_reg(c, R_T0, (int32_t)ARG(0) < (int32_t)ARG(1));
    ARG(3) = 0x08A40000u;
    if (get_reg(c, R_T0) == 0) {
        *H(BR_GROW) = (uint16_t)ARG(1);
        *B(BR_HOLD) = 0;
    } else {
        ARG(1) = (uint32_t)S8(BR_HOLD);
        ARG(0) += 1;
        if (ARG(1) != 0) *H(BR_GROW) = (uint16_t)ARG(0);
    }
    set_s(c, 0, *W(sp + 80));
    set_s(c, 1, *W(sp + 84));
    set_s(c, 2, *W(sp + 88));
    set_s(c, 3, *W(sp + 92));
    set_s(c, 4, *W(sp + 96));
    set_s(c, 5, *W(sp + 100));
    set_s(c, 6, *W(sp + 104));
    set_s(c, 7, *W(sp + 108));
    set_reg(c, R_S8, *W(sp + 112));
    set_return_address(c, *W(sp + 116));
    frame_free(c, 0x80);
}


void f_088D5664(Cpu *c);
void f_088D56C4(Cpu *c);
void f_088DD114(Cpu *c);
void f_088DD124(Cpu *c);
void f_088E3ED8(Cpu *c);
void f_088E3F44(Cpu *c);
void f_088E3FD0(Cpu *c);
void f_088E4324(Cpu *c);
void f_088E43B0(Cpu *c);
void f_088E448C(Cpu *c);
void f_088E456C(Cpu *c);
void f_088E45F0(Cpu *c);
void f_088E4684(Cpu *c);
void f_088E48EC(Cpu *c);
void f_088E492C(Cpu *c);
void f_088E4C80(Cpu *c);
void f_088E4E4C(Cpu *c);
void f_088E5458(Cpu *c);
void f_088E54AC(Cpu *c);
void f_088E565C(Cpu *c);
void f_088E5B30(Cpu *c);
void f_088E5DC8(Cpu *c);
void f_088E6150(Cpu *c);
void f_089F3430(Cpu *c);
void f_089F3470(Cpu *c);

/* A screen timer's count down (s0 the screen, +off the 16-bit timer): at 0 the screen fades
 * out (0x088E48EC, 0x81001001). */
static void timer_fade(Cpu *c, uint32_t m, uint32_t off, uint32_t ra) {
    ARG(0) = (uint32_t)S16(m + off) - 1;
    ARG(1) = ARG(0) << 16;
    *H(m + off) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)ARG(1) >> 16);
    ARG(1) = 0x81000000u;
    if (ARG(0) != 0) return;
    ARG(0) = m; ARG(1) = 0x81001001u;
    c->r[31] = ra; f_088E48EC(c);
}

/* the step on: +2 + 1 */
static void step_on_tails619(Cpu *c, uint32_t m) {
    ARG(0) = (uint32_t)*H(m + 2) + 1;
    *H(m + 2) = (uint16_t)ARG(0);
}

/* The player data copied for the link (s1 the 0xC1-byte packet from 0x088E4324): cleared, then
 * the 24-byte name rows of 0x088DD124's own slot and of +12's (m + 0x3E + 24 slot), byte pair
 * by byte pair as the original copies them. */
static void copy_names(Cpu *c, uint32_t m) {
    ARG(0) = c->r[17]; ARG(1) = 0; ARG(2) = 0xC1;
    f_089F3470(c);
    f_088DD124(c);
    ARG(0) = RESULT << 3;
    ARG(1) = ARG(0) + ARG(0);
    ARG(0) = m + ARG(0) + ARG(1) + 0x3E;
    ARG(1) = 0;
    ARG(2) = 12;
    do {
        ARG(3) = ARG(0) + ARG(1);
        c->r[8] = (uint32_t)S8(ARG(3));
        ARG(3) = (uint32_t)S8(ARG(3) + 1);
        c->r[9] = c->r[17] + ARG(1);
        *B(c->r[9]) = (uint8_t)c->r[8];
        *B(c->r[9] + 1) = (uint8_t)ARG(3);
        ARG(2) -= 1;
        ARG(1) += 2;
    } while (ARG(2) != 0);
    ARG(1) = *W(m + 12);
    ARG(0) = c->r[17] + 0x18;
    ARG(1) <<= 3;
    ARG(2) = ARG(1) + ARG(1);
    ARG(1) = m + ARG(1) + ARG(2) + 0x3E;
    ARG(2) = 0;
    ARG(3) = 12;
    do {
        c->r[8] = ARG(1) + ARG(2);
        c->r[9] = (uint32_t)S8(c->r[8]);
        c->r[8] = (uint32_t)S8(c->r[8] + 1);
        c->r[10] = ARG(0) + ARG(2);
        *B(c->r[10]) = (uint8_t)c->r[9];
        *B(c->r[10] + 1) = (uint8_t)c->r[8];
        ARG(3) -= 1;
        ARG(2) += 2;
    } while (ARG(3) != 0);
}

/* (m): the link vs screen's step machine (+2 the step by the 0x08A01490 table, +4 / +6 the
 * timers, +44 the side: 1 / 2): 0 the row pairing (0x088E4E4C for side 1) and cue 1; 1 with
 * one row and +45 set waits 1200 frames, else the screen moves on; 2 side 1 waits for
 * 0x088E5458 (then 0x088E565C, cue 9, 120 frames), side 2 sends its names every 30 frames
 * (0x088E4324 packet 3, 0x088E43B0) until 0x088E4684 (9) says done, +4 fading out
 * meanwhile; 3 the timer, then 1200 frames; 4 the same for the second exchange (packet 3
 * with m + 0x3E, cue 7); 5 waits +6 out, then for 0x088E45F0 / 0x088E456C (7), +4 fading
 * out; 6 the timer, then 0x088E4C80; 7 the screen moves on; 100 ends it (0x088D56C4). Then
 * 0x088E5B30 and 0x088E492C. A 0x20 frame keeping s0 / s1. */
SFA_FUNC(088E84CC, link_vs_steps) {
    frame_alloc(c, 0x20);
    frame_keep_s(c, 16, 0);
    uint32_t m = ARG(0);
    set_s(c, 0, m);
    uint32_t step = *H(m + 2);
    ARG(0) = step;
    frame_keep_s(c, 20, 1);
    ARG(1) = (int32_t)step < 8;
    frame_keep_ra(c, 24);
    ARG(1) = 0x64;
    if (step >= 8) {
        if (step == 0x64) { ARG(0) = m; call(c, f_088D56C4, 0x088E8930u); }
        goto common;
    }
    set_reg(c, R_AT, *W(0x08A01490u + (step << 2)));    /* the original's jump table */
    switch (step) {
    case 0:
        ARG(0) = *B(m + 44);
        ARG(1) = 1;
        if (ARG(0) == 1) { ARG(0) = m; call(c, f_088E4E4C, 0x088E8538u); }
        ARG(0) = 1; call(c, f_088E3ED8, 0x088E8540u);
        step_on_tails619(c, m);
        break;
    case 1:
        ARG(2) = *B(m + 37);
        ARG(1) = 1;
        if (ARG(2) == 1) {
            ARG(2) = *B(m + 45);
            int set = ARG(2) != 0;
            ARG(2) = 0x4B0;
            if (set) {
                *H(m + 4) = 0x4B0;
                *H(m + 6) = (uint16_t)ARG(1);
                ARG(0) = step + 1;
                *B(m + 38) = 0;
                *H(m + 2) = (uint16_t)ARG(0);
                break;
            }
        }
        ARG(0) = *H(m);
        *H(m + 2) = 0;
        ARG(0) += 1;
        *H(m) = (uint16_t)ARG(0);
        break;
    case 2:
        ARG(0) = *B(m + 44);
        ARG(1) = 1;
        if (ARG(0) == 1) {
            ARG(0) = m; call(c, f_088E5458, 0x088E85B0u);
            if (RESULT == 0) break;
            ARG(0) = m; call(c, f_088E565C, 0x088E85C0u);
            ARG(0) = 9; call(c, f_088E448C, 0x088E85C8u);
            ARG(0) = *H(m + 2);
            ARG(1) = 0x78;
            *H(m + 4) = 0x78;
            *H(m + 2) = (uint16_t)(ARG(0) + 1);
            break;
        }
        ARG(0) = (uint32_t)S16(m + 6) - 1;
        ARG(1) = ARG(0) << 16;
        *H(m + 6) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)ARG(1) >> 16);
        {
            int waiting = ARG(0) != 0;
            ARG(0) = 3;
            if (waiting) { timer_fade(c, m, 4, 0x088E8714u); break; }
        }
        ARG(1) = 0xFFFFFFFFu; call(c, f_088E4324, 0x088E8600u);
        set_s(c, 1, RESULT);
        ARG(0) = 0x1E;
        if (get_s(c, 1) != 0) {
            copy_names(c, m);
            ARG(0) = 0xFFFFFFFFu;
            *B(get_s(c, 1) + 192) = 0xFF;
            ARG(0) = get_s(c, 1); call(c, f_088E43B0, 0x088E86BCu);
            ARG(0) = 0x1E;
        }
        *H(m + 6) = (uint16_t)ARG(0);
        ARG(0) = 9; call(c, f_088E4684, 0x088E86CCu);
        if (RESULT == 0) break;
        ARG(0) = *H(m + 2);
        ARG(1) = 0x78;
        *H(m + 4) = 0x78;
        *H(m + 2) = (uint16_t)(ARG(0) + 1);
        break;
    case 3:
        ARG(1) = (uint32_t)S16(m + 4) - 1;
        ARG(2) = ARG(1) << 16;
        *H(m + 4) = (uint16_t)ARG(1);
        {
            int left = ((int32_t)ARG(2) >> 16) != 0;
            ARG(1) = 0x4B0;
            if (left) break;
        }
        ARG(2) = 1;
        *H(m + 4) = 0x4B0;
        ARG(0) = step + 1;
        *H(m + 6) = 1;
        *H(m + 2) = (uint16_t)ARG(0);
        break;
    case 4:
        ARG(0) = *B(m + 44);
        ARG(1) = 2;
        if (ARG(0) == 2) {
            ARG(0) = m; call(c, f_088E54AC, 0x088E8768u);
            if (RESULT == 0) break;
            ARG(0) = 7; call(c, f_088E448C, 0x088E8778u);
        } else {
            ARG(0) = (uint32_t)S16(m + 6) - 1;
            ARG(1) = ARG(0) << 16;
            *H(m + 6) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)ARG(1) >> 16);
            {
                int waiting = ARG(0) != 0;
                ARG(0) = 3;
                if (waiting) { timer_fade(c, m, 4, 0x088E885Cu); break; }
            }
            ARG(1) = 0xFFFFFFFFu; call(c, f_088E4324, 0x088E87B8u);
            set_s(c, 1, RESULT);
            ARG(0) = 0x1E;
            if (get_s(c, 1) != 0) {
                ARG(0) = get_s(c, 1); ARG(1) = 0; ARG(2) = 0xC1;
                call(c, f_089F3470, 0x088E87D4u);
                ARG(1) = m + 0x3E; ARG(0) = get_s(c, 1); ARG(2) = 0xC0;
                call(c, f_089F3430, 0x088E87E4u);
                ARG(0) = 7;
                *B(get_s(c, 1) + 192) = 7;
                ARG(0) = get_s(c, 1); call(c, f_088E43B0, 0x088E87F4u);
                ARG(0) = 0x1E;
            }
            *H(m + 6) = (uint16_t)ARG(0);
            ARG(0) = 7; call(c, f_088E4684, 0x088E8804u);
            if (RESULT == 0) break;
            ARG(0) = 7; call(c, f_088E448C, 0x088E8814u);
        }
        ARG(0) = 0x4B0;
        ARG(1) = *H(m + 2);
        ARG(2) = 0x78;
        *H(m + 4) = 0x4B0;
        *H(m + 6) = 0x78;
        ARG(0) = ARG(1) + 1;
        *H(m + 2) = (uint16_t)ARG(0);
        break;
    case 5: {
        uint32_t t = (uint32_t)S16(m + 6);
        ARG(0) = t - 1;
        if (t != 0) { *H(m + 6) = (uint16_t)ARG(0); break; }
        ARG(0) = 7; call(c, f_088E45F0, 0x088E8880u);
        if (RESULT == 0) { timer_fade(c, m, 4, 0x088E88D4u); break; }
        call(c, f_088E456C, 0x088E8890u);
        if (RESULT == 0) { timer_fade(c, m, 4, 0x088E88D4u); break; }
        ARG(0) = *H(m + 2);
        ARG(1) = 0x78;
        *H(m + 4) = 0x78;
        *H(m + 2) = (uint16_t)(ARG(0) + 1);
        break;
    }
    case 6:
        ARG(0) = (uint32_t)S16(m + 4) - 1;
        ARG(1) = ARG(0) << 16;
        *H(m + 4) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)ARG(1) >> 16);
        if (ARG(0) != 0) break;
        ARG(0) = m; call(c, f_088E4C80, 0x088E8900u);
        ARG(0) = *H(m + 2);
        *B(m + 38) = 0;
        *H(m + 2) = (uint16_t)(ARG(0) + 1);
        break;
    default: /* 7 */
        ARG(0) = *H(m);
        *H(m + 2) = 0;
        *H(m) = (uint16_t)(ARG(0) + 1);
        break;
    }
common:
    ARG(0) = m; call(c, f_088E5B30, 0x088E8938u);
    ARG(0) = m; call(c, f_088E492C, 0x088E8940u);
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_ra(c, 24);
    frame_free(c, 0x20);
}

/* (m): the vs result screen's step machine (+2 the step by the 0x08A014B0 table, +4 the
 * timer): 0 1200 frames then 1 waits for 0x088E456C (cue 3, 0x088E6150's result to
 * 0x088E3ED8, 480 frames), +4 fading out meanwhile; 2 on once 0x088E3FD0 says so; 3 the
 * timer with 0x088E5DC8 drawing, then 1200 frames; 4 waits for 0x088E45F0 (0) and 0x088E456C,
 * fading out meanwhile; 5 the timer from 960 down, then 0; 6 on once 0x088E3F44 says so (120
 * frames); 7 and 9 the timer, then on; 8 by 0x088DD114's count against +12: the screen moves
 * on, or 60 frames (1 without +32); 10 0x088D5664; 100 ends it (0x088D56C4). Then 0x088E5B30
 * and 0x088E492C. A 0x20 frame keeping s0. */
SFA_FUNC(088E8EB8, vs_result_steps) {
    frame_alloc(c, 0x20);
    frame_keep_s(c, 16, 0);
    uint32_t m = ARG(0);
    set_s(c, 0, m);
    uint32_t step = *H(m + 2);
    ARG(0) = step;
    frame_keep_ra(c, 20);
    ARG(1) = 0x64;
    if (step >= 11) {
        if (step == 0x64) { ARG(0) = m; call(c, f_088D56C4, 0x088E9158u); }
        goto common;
    }
    c->r[1] = *W(0x08A014B0u + (step << 2));    /* the original's jump table */
    switch (step) {
    case 0:
        ARG(1) = 0x4B0;
        ARG(0) = step + 1;
        *H(m + 4) = 0x4B0;
        *H(m + 2) = (uint16_t)ARG(0);
        /* fall through: step 1 at once */
    case 1:
        call(c, f_088E456C, 0x088E8F20u);
        if (RESULT == 0) { timer_fade(c, m, 4, 0x088E8F7Cu); break; }
        ARG(0) = 3; call(c, f_088E448C, 0x088E8F30u);
        ARG(0) = m; call(c, f_088E6150, 0x088E8F38u);
        ARG(0) = RESULT; call(c, f_088E3ED8, 0x088E8F40u);
        ARG(0) = *H(m + 2);
        ARG(1) = 0x1E0;
        *H(m + 4) = 0x1E0;
        *H(m + 2) = (uint16_t)(ARG(0) + 1);
        break;
    case 2:
        call(c, f_088E3FD0, 0x088E8F8Cu);
        if (RESULT != 0) step_on_tails619(c, m);
        break;
    case 3:
        ARG(0) = m; ARG(1) = 0; call(c, f_088E5DC8, 0x088E8FB0u);
        ARG(0) = (uint32_t)S16(m + 4) - 1;
        ARG(1) = ARG(0) << 16;
        *H(m + 4) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)ARG(1) >> 16);
        if (ARG(0) != 0) break;
        ARG(0) = *H(m + 2);
        ARG(1) = 0x4B0;
        *H(m + 4) = 0x4B0;
        *H(m + 2) = (uint16_t)(ARG(0) + 1);
        break;
    case 4:
        ARG(0) = m; ARG(1) = 0; call(c, f_088E5DC8, 0x088E8FF0u);
        ARG(0) = 0; call(c, f_088E45F0, 0x088E8FF8u);
        if (RESULT == 0) { timer_fade(c, m, 4, 0x088E9044u); break; }
        call(c, f_088E456C, 0x088E9008u);
        if (RESULT == 0) { timer_fade(c, m, 4, 0x088E9044u); break; }
        step_on_tails619(c, m);
        break;
    case 5:
        ARG(0) = m; ARG(1) = 0; call(c, f_088E5DC8, 0x088E9058u);
        ARG(0) = (uint32_t)S16(m + 4);
        ARG(1) = (int32_t)ARG(0) < 961;
        ARG(0) -= 1;
        if (ARG(1) == 0) { *H(m + 4) = (uint16_t)ARG(0); break; }
        ARG(0) = *H(m + 2);
        *H(m + 4) = 0;
        *H(m + 2) = (uint16_t)(ARG(0) + 1);
        break;
    case 6:
        call(c, f_088E3F44, 0x088E908Cu);
        if (RESULT == 0) break;
        ARG(0) = *H(m + 2);
        ARG(1) = 0x78;
        *H(m + 4) = 0x78;
        *H(m + 2) = (uint16_t)(ARG(0) + 1);
        break;
    case 7:
    case 9:
        ARG(1) = (uint32_t)S16(m + 4) - 1;
        ARG(2) = ARG(1) << 16;
        *H(m + 4) = (uint16_t)ARG(1);
        ARG(1) = (uint32_t)((int32_t)ARG(2) >> 16);
        ARG(0) = step + 1;
        if (ARG(1) == 0) *H(m + 2) = (uint16_t)ARG(0);
        break;
    case 8:
        call(c, f_088DD114, 0x088E90D8u);
        ARG(0) = *W(m + 12);
        ARG(0) = (int32_t)RESULT < (int32_t)ARG(0);
        if (ARG(0) != 0) {
            ARG(0) = *H(m);
            *H(m + 2) = 0;
            *H(m) = (uint16_t)(ARG(0) + 1);
        } else {
            ARG(2) = *B(m + 32);
            ARG(1) = 1;
            ARG(0) = *H(m + 2);
            if (ARG(2) != 0) ARG(1) = 0x3C;
            ARG(0) += 1;
            *H(m + 4) = (uint16_t)ARG(1);
            *H(m + 2) = (uint16_t)ARG(0);
        }
        break;
    default: /* 10 */
        ARG(0) = m; call(c, f_088D5664, 0x088E9148u);
        break;
    }
common:
    ARG(0) = m; call(c, f_088E5B30, 0x088E9160u);
    ARG(0) = m; call(c, f_088E492C, 0x088E9168u);
    frame_take_s(c, 16, 0);
    frame_take_ra(c, 20);
    frame_free(c, 0x20);
}


void f_088DD9BC(Cpu *c);
void f_088DDAEC(Cpu *c);
void f_088DDCBC(Cpu *c);
void f_088DD9BC(Cpu *c); void f_088DDCBC(Cpu *c);

/* (object, x, y, a, b): the object's name (its text at +8, the record kept at +144 and made the
   first time) shown at (x, y) with a and b. A 0x40 frame keeping s0..s4. */
SFA_FUNC(088DDC30, object_name_show) {
    gaddr o = ARG(0);
    uint32_t sv[6];
    for (int i = 0; i < 5; i++) sv[i] = c->r[16 + i];
    sv[5] = c->r[31];
    gaddr sp = frame_alloc(c, 0x40);
    for (int i = 0; i < 5; i++) *W(sp + 32 + 4 * i) = sv[i];
    *W(sp + 52) = sv[5];
    c->r[20] = (uint32_t)(int32_t)(int16_t)ARG(1);
    c->r[19] = (uint32_t)(int32_t)(int16_t)ARG(2);
    c->r[18] = ARG(3) & 0xFF;
    c->r[17] = c->r[8] & 0xFF;
    c->r[16] = o;
    if (o != 0) {
        if (*W(o + 144) == 0) {
            ARG(0) = o + 8; f_088DD9BC(c);
            *W(o + 144) = RESULT;
        }
        ARG(3) = c->r[18]; c->r[8] = c->r[17];
        ARG(0) = *W(o + 144); ARG(1) = c->r[20]; ARG(2) = c->r[19]; f_088DDAEC(c);
    }
    for (int i = 0; i < 5; i++) c->r[16 + i] = sv[i];
    c->r[31] = sv[5]; frame_free(c, 0x40);
}

/* (i, text): the i-th of the sixteen kept names at 0x09523C20, made from the text the first time
   (its +15 is then i + 1). Returns its record, 0 past the sixteenth. A frame keeping s0, s1. */
SFA_FUNC(088DDCBC, kept_name) {
    uint32_t i = ARG(0);
    gaddr text = ARG(1);
    uint32_t s0 = c->r[16], s1 = c->r[17], ra = c->r[31];
    gaddr sp = frame_alloc(c, 0x20);
    *W(sp + 20) = s1;
    gaddr at = 0x09523C20u + (i << 2);
    c->r[17] = at;
    *W(sp + 16) = s0;
    c->r[16] = i;
    uint32_t rec = *W(at);
    *W(sp + 24) = ra;
    ARG(0) = text;
    if (!((int32_t)i < 16)) rec = 0;
    else if (rec == 0) {
        f_088DD9BC(c);
        rec = RESULT;
        if (rec != 0) {
            *W(at) = rec;
            *B(rec + 15) = (uint8_t)(i + 1);
        }
    }
    RETURN(rec);
    c->r[16] = s0; c->r[17] = s1; c->r[31] = ra; frame_free(c, 0x20);
}

/* (i, text, x, y, a, b): the i-th kept name shown at (x, y) with a and b. A 0x40 frame keeping
   s0..s3. */
SFA_FUNC(088DDD30, kept_name_show) {
    uint32_t sv[5];
    for (int i = 0; i < 4; i++) sv[i] = c->r[16 + i];
    sv[4] = c->r[31];
    gaddr sp = frame_alloc(c, 0x40);
    for (int i = 0; i < 4; i++) *W(sp + 32 + 4 * i) = sv[i];
    *W(sp + 48) = sv[4];
    c->r[19] = (uint32_t)(int32_t)(int16_t)ARG(2);
    c->r[18] = (uint32_t)(int32_t)(int16_t)ARG(3);
    c->r[17] = c->r[8] & 0xFF;
    c->r[16] = c->r[9] & 0xFF;
    ARG(0) = ARG(0) & 0xFF;
    f_088DDCBC(c);
    ARG(1) = c->r[19];
    if (RESULT != 0) {
        ARG(3) = c->r[17]; c->r[8] = c->r[16];
        ARG(0) = RESULT; ARG(1) = c->r[19]; ARG(2) = c->r[18]; f_088DDAEC(c);
    }
    for (int i = 0; i < 4; i++) c->r[16 + i] = sv[i];
    c->r[31] = sv[4]; frame_free(c, 0x40);
}

