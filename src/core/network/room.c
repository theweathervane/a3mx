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
        if (c->r[2] != 0) step_on(p);
    } else if (step == 2) {
        ARG(0) = p; ARG(1) = 0; f_088D6950(c);
        int16_t t = (int16_t)(S16(p + 4) - 1);
        *H(p + 4) = (uint16_t)t;
        if (t == 0) step_on(p);
    } else if (step == 3) {
        f_088E3F44(c);
        if (c->r[2] != 0) step_on(p);
    } else {
        ARG(0) = 1; f_088DD164(c);
        *W(p + 12) = c->r[2];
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
    uint32_t step = *H(p), back = c->r[31];
    int close = 0;
    c->r[29] -= 0x40;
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
            int32_t n = (int32_t)c->r[2];
            if (n < 1 || (uint32_t)n != *B(p + 54)) { ARG(0) = p; ARG(1) = 0x81001003u; f_088D5680(c); }
            else step_on(p);
        }
    } else if (step == 2) {
        f_088DCB00(c);
        gaddr who = c->r[2];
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
        ARG(0) = c->r[2]; f_088DF754(c);
        f_088DC42C(c);
        step_on(p);
        row_over(p);
    }
    ARG(0) = *W(CHOICE_TEXTS + (((uint32_t)*B(p + 42) + *B(p + 43)) << 2)); ARG(1) = 2; ARG(2) = 0x30; ARG(3) = 4; c->r[8] = 9;
    f_0880A6CC(c);
    ARG(0) = p; f_088D68C8(c);
    c->r[29] += 0x40;
    c->r[31] = back;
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
            cur = c->r[2];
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
    *H(head + 2) = (uint16_t)c->r[2];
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
    for (int32_t i = (int32_t)c->r[2]; i >= 0; i--) {
        ARG(0) = (uint32_t)i; f_088DD380(c);
        gaddr who = c->r[2];
        if (who == 0 || *B(who + off) != want) return 0;
    }
    return 1;
}

/* (): 1 when every player's +3 is the same as this one's (0x088DD370). */
SFA_FUNC(088E456C, all_agree_3) {
    f_088DD370(c);
    RETURN(all_agree(c, *B(c->r[2] + 3), 3));
}

/* (v): 1 when every player's +2 is v, or this one's (0x088DD370) when v is 0. */
SFA_FUNC(088E45F0, all_agree_2) {
    uint32_t want = ARG(0) & 0xFF;
    if (want == 0) { f_088DD370(c); want = *B(c->r[2] + 2); }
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
    uint32_t back = c->r[31];
    c->r[29] -= 0x20;
    rt_call_indirect(c, fn);
    c->r[29] += 0x20;
    c->r[31] = back;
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
            if ((int32_t)c->r[2] < 0) { ARG(1) = c->r[2]; ARG(0) = p; f_088D5680(c); ask = 0; }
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
            if (c->r[2] != 0) { ARG(1) = c->r[2]; ARG(0) = p; f_088D5680(c); }
        }
    } else if (step == 2) {
        f_088DEC74(c);
        int32_t r = (int32_t)c->r[2];
        if (r == 0) step_on(p);
        else if (r < 0) { ARG(1) = c->r[2]; ARG(0) = p; f_088D5680(c); }
    } else if (step == 3) {
        f_088E3F44(c);
        if (c->r[2] != 0) step_on(p);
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
    gaddr rec = c->r[2];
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
    c->r[29] -= 0x40;
    gaddr name = c->r[29] + 0x20;
    if (step >= 6) menu_leave(p);
    else if (step <= 1) {
        if (step == 0) { f_088DF778(c); step_on(p); *H(p + 4) = 0x168; }
        step_on(p);
        ARG(0) = 0; f_088DD23C(c);
        ARG(0) = name; ARG(1) = c->r[2]; f_088DF2F4(c);
        ARG(0) = name; ARG(1) = 0; f_088DEEC4(c);
        if (c->r[2] != 0) { ARG(0) = p; ARG(1) = c->r[2]; f_088D5680(c); }
    } else if (step == 2) {
        f_088DEFD8(c);
        int32_t r = (int32_t)c->r[2];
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
            if (c->r[2] != 0) step_on(p);
        }
    } else row_over(p);
    ARG(0) = *W(CHOICE_TEXTS + (((uint32_t)*B(p + 42) + *B(p + 43)) << 2)); ARG(1) = 2; ARG(2) = 0x30; ARG(3) = 4; c->r[8] = 9;
    f_0880A6CC(c);
    ARG(0) = p; f_088D68C8(c);
    c->r[29] += 0x40;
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
    uint32_t mine = c->r[2], y = sel + 0x5E, colour = sel != 0 ? 0x10 : 0x13;
    list_label(c, sel, LIST_LABEL_1, 1, 0x3C, y - 0x10, 4);
    player_line(c, p, 0, 8, y + 5, colour, mine);
    list_label(c, sel, LIST_LABEL_2, 1, 0x10C, y - 0x10, 4);
    player_line(c, p, 1, 0xD8, y + 5, colour, mine);
    list_label(c, sel, LIST_LABEL_3, 2, 0xB0, y + 3, 9);
    uint32_t kind = *B(p + 42);
    if (kind == 3 || kind == 2) {
        f_088DD114(c);
        y += 0x29;
        if ((int32_t)c->r[2] >= 2) {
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
    uint32_t back = c->r[31];
    c->r[29] -= 0x30;
    switch (*H(o)) {
    case 0: f_088E35B8(c); ARG(0) = 6; f_088E3ED8(c); step_on(o); break;
    case 1: f_088E1444(c); f_088E0C48(c); f_088DF778(c); step_on(o); break;
    case 2:
        f_088DECF4(c);
        if (c->r[2] == 0) { *H(o + 4) = 0x12C; step_on(o); }
        break;
    case 3: {
        int32_t t = S16(o + 4);
        if (t > 0) *H(o + 4) = (uint16_t)(t - 1);
        ARG(0) = (uint32_t)(t - 1); f_088DEDE4(c);
        if ((int32_t)c->r[2] <= 0) step_on(o);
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
    if (*W(o + 8) != 0) { ARG(0) = DISCONNECT_TEXT; ARG(1) = 2; ARG(2) = 0x98; ARG(3) = 4; c->r[8] = 9; f_0880A6CC(c); }
    c->r[29] += 0x30;
    c->r[31] = back;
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
    gaddr who = c->r[2];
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
        if ((int32_t)c->r[2] < 0) {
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
        if (c->r[2] != 0) {
            ARG(0) = 0x6D; ARG(1) = 0x7C; ARG(2) = 0x113; ARG(3) = 0x92; c->r[8] = 0xA0800080u; c->r[9] = 0x13; f_0880E788(c);
            ARG(0) = other + 4; ARG(1) = 0x70; ARG(2) = 0x84; ARG(3) = 0; c->r[8] = 0x13; f_088DDC30(c);
            ARG(0) = 1; f_088E3F98(c);
        }
    } else if (step == 3) {
        f_088E3F44(c);
        if (c->r[2] != 0) { if (*B(p + 44) == 1) row_to(p, -1); else step_on(p); }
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
        if (c->r[2] != 0) step_on(p);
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
    gaddr own = c->r[2];
    ARG(0) = 0; ARG(1) = 0xFFFFFFFFu; f_088E4324(c);
    *B(own + 2) = (uint8_t)v;
    own_bytes_send(c, own, c->r[2]);
}

/* Our own +3 counts on, and our two bytes are sent. */
SFA_FUNC(088E450C, own_byte_3_next_send) {
    f_088DD370(c);
    gaddr own = c->r[2];
    ARG(0) = 0; ARG(1) = 0xFFFFFFFFu; f_088E4324(c);
    *B(own + 3) = (uint8_t)(*B(own + 3) + 1);
    own_bytes_send(c, own, c->r[2]);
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

static void tail_s0_s1(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (kind): 1 when the entries all have that kind (their +2; 0 means the kind of 0x088DD370's answer):
 * with 0x088DD124 answering, entry 0x088DD380 (0) alone, else each of the 0x088DD114 entries from the
 * last down; 0 for a missing entry or another kind (s0, s1 kept, 0x20 frame). */
SFA_FUNC(088E4684, entries_all_kind) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    if (c->r[17] == 0) {
        f_088DD370(c);
    }
    f_088DD124(c);
    if (c->r[2] != 0) {
        ARG(0) = 0; f_088DD380(c);
        ARG(0) = c->r[2];
        if (ARG(0) == 0) { c->r[2] = 0; tail_s0_s1(c); return; }
        ARG(0) = *B(ARG(0) + 2);
        c->r[2] = ARG(0) ^ c->r[17];
        c->r[2] = c->r[2] < 1u;
        tail_s0_s1(c);
        return;
    }
    f_088DD114(c);
    while ((int32_t)c->r[16] > 0) {
        ARG(0) = c->r[16]; f_088DD380(c);
        ARG(0) = c->r[2];
        if (ARG(0) == 0) { c->r[2] = 0; tail_s0_s1(c); return; }
        ARG(0) = *B(ARG(0) + 2);
        int other = ARG(0) != c->r[17];
        c->r[16] -= 1;
        if (other) { c->r[2] = 0; tail_s0_s1(c); return; }
    }
    c->r[2] = 1;
    tail_s0_s1(c);
}

