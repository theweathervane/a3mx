/* Small questions the rest of the game asks about the network (ad-hoc VS) state.
 *
 * The network task keeps its state at 0x09523980 (docs/PSP_PROGRAM_MAP.md); offline, all of it is 0
 * and these answer "no".
 */
#include "../decomp.h"
#include "../psp_os.h"

#define GAME        0x08E75910u
#define G_MODE      114            /* s8: the mode; 12 is NETWORK */
#define MODE_NETWORK 12
#define NET         0x09523980u    /* the network task's state */
#define N_FAILED    8              /* u32: the session's failure, 0 while it is fine */
#define N_BATTLE    34             /* u8: a network battle is on outside mode 12 */
#define N_STARTED   42             /* u8: 1 once the session has started */
#define N_ROLE      43             /* u8: 2 or 4 while waiting for the host's choice */
#define N_FLAG_59   59             /* s8 */
#define N_TEXT_FLAG 60             /* u8: the network text's flag, cleared at the end of every frame */
#define N_FLAG_61   61             /* u8 */
#define N_FLAG_267  267            /* s8 */
#define NET_STEP    0x09523960u    /* the network step's state */
#define NS_FLAG_25  25             /* u8 */

#include "../guest_mem.h"
#include "../select/slot_tables.h"

/* A network battle: the mode is NETWORK, or the state says one is on. */
static int network_battle(void) { return S8(GAME + G_MODE) == MODE_NETWORK || *B(NET + N_BATTLE) != 0; }

/* A network battle whose session has started. */
SFA_FUNC(088D7CE0, net_session_started) { RETURN(network_battle() && *B(NET + N_STARTED) == 1); }

/* A network battle in which this side waits for the host's choice (role 2 or 4). */
SFA_FUNC(088D5E7C, net_waits_for_host) {
    RETURN(network_battle() && (*B(NET + N_ROLE) == 2 || *B(NET + N_ROLE) == 4));
}

SFA_FUNC(088D7E80, net_flag_59) { RETURN((uint32_t)S8(NET + N_FLAG_59)); }

/* The end of a frame clears the network text's flag (the frame's last steps, object/frame.c). */
SFA_FUNC(088D7E90, net_clear_text_flag) { *B(NET + N_TEXT_FLAG) = 0; }

/* The session's failure code, 0 while it is fine. */
SFA_FUNC(088D7F18, net_session_failed) { RETURN(*W(NET + N_FAILED)); }

/* Passes on +267, and sets +61 when it is set (asked once a frame by 0x0880AA74). */
SFA_FUNC(088D7F28, net_flag_267) {
    int8_t v = S8(NET + N_FLAG_267);
    if (v != 0) *B(NET + N_FLAG_61) = 1;
    RETURN((uint32_t)v);
}

SFA_FUNC(088E3FE0, net_step_clear_25) { *B(NET_STEP + NS_FLAG_25) = 0; }

/* ---- 0.69.0 ---- */

void f_089F3470(Cpu *c);   /* memset */

SFA_FUNC(088D55D0, net_clear) { c->r[29] -= 0x20; CALL3(f_089F3470, NET, 0, 0x10C); c->r[29] += 0x20; }

/* A network battle in which this side waits for the host (role 2 or 4) and +36 is set. */
SFA_FUNC(088D5ECC, net_waits_and_36) {
    RETURN(network_battle() && (*B(NET + N_ROLE) == 2 || *B(NET + N_ROLE) == 4) && S8(NET + 36) != 0);
}

/* A network battle with +35 set. */
SFA_FUNC(088D7C4C, net_battle_and_35) { RETURN(network_battle() && *B(NET + 35) != 0); }

/* +264 up by one (argument not 0) or down by one, never under 0. */
SFA_FUNC(088D7EA0, net_count_264) {
    int8_t v = (int8_t)(S8(NET + 264) + ((int8_t)ARG(0) != 0 ? 1 : -1));
    *B(NET + 264) = (uint8_t)(v < 0 ? 0 : v);
}

/* The 64 bytes at 0x09523C20 and the word at 0x08B02EA8 cleared. */
SFA_FUNC(088DD81C, net_clear_09523C20) {
    c->r[29] -= 0x20;
    CALL3(f_089F3470, 0x09523C20u, 0, 0x40);
    *W(0x08B02EA8u) = 0;
    c->r[29] += 0x20;
}

/* The 64 KB block 0x08B02EA0 points at is cleared and given its header: a mark (0x1AE49CF0) and where
   it ends. */
SFA_FUNC(088DC080, net_block_reset) {
    gaddr s16 = c->r[16], s17 = c->r[17], s18 = c->r[18];
    gaddr block = *W(0x08B02EA0u);
    c->r[29] -= 0x20;
    c->r[16] = 0x08B00000u; c->r[17] = block; c->r[18] = 0x10000;
    CALL3(f_089F3470, block, 0, 0x10000);
    *W(block) = 0x1AE49CF0u;
    *W(block + 4) = *W(0x08B02EA0u) + 0x10000;
    c->r[29] += 0x20;
    c->r[16] = s16; c->r[17] = s17; c->r[18] = s18;
}

/* ---- 0.74.0: the session (0x09523920, task/fight_network.c) and its thread's record ---- */


#define SESSION      0x09523920u   /* the session: +16 its error, +37 / +48 up, +38 a counter, +49 halted */
#define SESSION_SIZE 0x34
#define NET_STEP_SIZE 0x1C
#define NET_THREAD   0x095236C0u   /* +4 a thread to wake, +16 whether to; 0x20 bytes */
#define NET_SEMA     0x08A3EB88u   /* u32: the semaphore "network_sema", once made */
#define NET_SEMA_NAME 0x08A01380u  /* "network_sema" */


SFA_FUNC(088E3294, net_session_clear)   { c->r[29] -= 0x20; CALL3(f_089F3470, SESSION, 0, SESSION_SIZE); c->r[29] += 0x20; }
SFA_FUNC(088E3EB0, net_step_clear)      { c->r[29] -= 0x20; CALL3(f_089F3470, NET_STEP, 0, NET_STEP_SIZE); c->r[29] += 0x20; }

/* 1 while the session has no error and has not halted the fight (+16, +49). */
SFA_FUNC(088E358C, net_session_fine)    { RETURN(*W(SESSION + 16) == 0 && S8(SESSION + 49) == 0); }

/* 1 while the session is up neither way (+48, +37). */
SFA_FUNC(088E3604, net_session_down)    { RETURN(S8(SESSION + 48) == 0 && S8(SESSION + 37) == 0); }

/* While the session is up (+48), +38 counts 0 - 3 round. */
SFA_FUNC(088E36B8, net_session_count_38) {
    if (S8(SESSION + 48) == 0) return;
    *B(SESSION + 38) = (uint8_t)((S8(SESSION + 38) + 1) & 3);
}

/* The buttons this frame (the button-config remap): while the session is up and has not failed they
   go into the session's first word and the answer is 0; otherwise they are answered as they are. */
SFA_FUNC(088E3660, net_take_buttons) {
    uint32_t buttons = ARG(0);
    if (S8(SESSION + 48) == 0) { RETURN(buttons); return; }
    c->r[29] -= 0x10;
    c->r[4] = buttons; c->r[5] = SESSION;
    f_088D7F18(c);
    uint32_t failed = c->r[2];
    c->r[29] += 0x10;
    if (failed != 0) { RETURN(buttons); return; }
    *W(SESSION) = buttons;
    RETURN(0);
}

/* Wakes the network's thread (+4) when +16 asks for it. */
SFA_FUNC(088E1ABC, net_wake_thread) {
    if (S8(NET_THREAD + 16) == 0 || *W(NET_THREAD + 4) == 0) return;
    c->r[29] -= 0x20;
    os_wakeup_thread(c, (int32_t)*W(NET_THREAD + 4));
    c->r[29] += 0x20;
}

/* The thread's record cleared, and the semaphore "network_sema" (count 1 of 1) made the first time. */
SFA_FUNC(088E0A58, net_thread_reset) {
    c->r[29] -= 0x30;
    CALL3(f_089F3470, NET_THREAD, 0, 0x20);
    if (*W(NET_SEMA) == 0) {
        int32_t id = os_create_sema(c, NET_SEMA_NAME, 0, 1, 1, 0);
        if (id > 0) *W(NET_SEMA) = (uint32_t)id;
    }
    c->r[29] += 0x30;
}

void f_088DC080(Cpu *c);   /* net_block_reset */
void f_088DEB10(Cpu *c);   /* record_23740_reset (misc.c) */
void f_088DD81C(Cpu *c);   /* net_clear_09523C20 */

#define NET_BLOCK_PTR  0x08B02EA0u   /* u32: the 64 KB block (net_block_reset) */
#define NET_HEAP_SEMA  0x08B02EA4u   /* u32: the semaphore "heap_work_sema" */

/* The network's state from scratch: the 64 KB block at 0x09316A00 (and the semaphore
   "heap_work_sema", count 1 of 1), the thread's record, 0x09523740, the step, the session, the 0xF4
   bytes at 0x09523820, the text and 0x09523C20. */
SFA_FUNC(088DBF88, net_reset_all) {
    c->r[29] -= 0x30;
    *W(NET_BLOCK_PTR) = 0x09316A00u;
    *W(NET_HEAP_SEMA) = (uint32_t)os_create_sema(c, 0x08A012B8u, 0, 1, 1, 0);
    c->r[4] = 0x08B00000u;
    f_088DC080(c);
    f_088E0A58(c);
    f_088DEB10(c);
    f_088E3EB0(c);
    f_088E3294(c);
    CALL3(f_089F3470, 0x09523820u, 0, 0xF4);
    f_088D55D0(c);
    f_088DD81C(c);
    c->r[29] += 0x30;
}

/* While the session is up (+48): +46 / +30 cleared and +33 the byte at 0x08A3EB96. */
SFA_FUNC(088E3630, net_session_restart_33) {
    if (S8(SESSION + 48) == 0) return;
    *B(SESSION + 46) = 0;
    *(uint16_t *)guest_ptr(SESSION + 30) = 0;
    *B(SESSION + 33) = (uint8_t)S8(0x08A3EB96u);
}

/* A network battle whose session's +42 stands at 2 or 3. */
SFA_FUNC(088D7DB8, net_session_at_2_or_3) {
    RETURN(network_battle() && (*B(NET + N_STARTED) == 3 || *B(NET + N_STARTED) == 2));
}

/* (list): its +1 and +2 cleared (the link's two lists, after its fighters are set up again). */
SFA_FUNC(088E9380, net_list_clear) {
    gaddr list = ARG(0);
    *B(list + 2) = 0;
    *B(list + 1) = 0;
}

void f_088DD124(Cpu *c);   /* (): our own address */
void f_088E0984(Cpu *c);   /* (out): our own record */
void f_088DD314(Cpu *c);   /* (address): another's list */
void f_088E1074(Cpu *c);   /* (list, out): its record */

/* (address, out): the link's record for an address: our own (0x088E0984) when it is ours, else the
   other side's list's (0x088DD314, then 0x088E1074). */
SFA_FUNC(088E1094, net_record_for) {
    uint32_t address = ARG(0), out = ARG(1);
    if (address == CALL0(f_088DD124)) { ARG(0) = out; f_088E0984(c); return; }
    ARG(0) = address; f_088DD314(c);
    ARG(0) = c->r[2]; ARG(1) = out; f_088E1074(c);
}

void f_088DF068(Cpu *c); void f_088DF7BC(Cpu *c); void f_088E357C(Cpu *c);

/* 0x088DF068's entry, else the last live entry (0x088DF7BC), else 0x088E357C's. */
SFA_FUNC(088DC018, net_find_entry) {
    f_088DF068(c);
    if (c->r[2] != 0) return;
    f_088DF7BC(c);
    if (c->r[2] == 0) f_088E357C(c);
}

/* A few bytes of the PSP's stack for a callee to write into. */
static gaddr stack_take(Cpu *c, uint32_t n) { c->r[29] -= n; return c->r[29]; }
static void stack_give(Cpu *c, uint32_t n) { c->r[29] += n; }

void f_088DD3DC(Cpu *c);   /* (): the list's first place */
void f_088DD418(Cpu *c);   /* (place): the next entry, 0 at the end */
void f_088E0DB8(Cpu *c);   /* (entry's +228, a, b, 0) */

/* (a, b): the sum of 0x088E0DB8's positive answers over the link's list (b goes only to the calls up
   to the first that answers). The walk's place is kept on the PSP's stack. */
SFA_FUNC(088E0E64, net_entries_sum) {
    uint32_t a = ARG(0), b = ARG(1) & 0xFF, sum = 0;
    gaddr place = stack_take(c, 0x30) + 16;
    f_088DD3DC(c);
    *W(place) = c->r[2];
    for (;;) {
        ARG(0) = place; f_088DD418(c);
        gaddr entry = c->r[2];
        if (entry == 0) break;
        ARG(0) = *W(entry + 228); ARG(1) = a; ARG(2) = b; ARG(3) = 0; f_088E0DB8(c);
        int32_t got = (int32_t)c->r[2];
        if (got > 0) { sum += (uint32_t)got; b = 0; }
    }
    stack_give(c, 0x30);
    RETURN(sum);
}

void f_08804ECC(Cpu *c);   /* (): the pads reset */

/* The pads reset, then the session's first four words and its +46 cleared. */
SFA_FUNC(088E2304, pads_and_session_reset) {
    f_08804ECC(c);
    *W(SESSION) = 0; *W(SESSION + 12) = 0; *W(SESSION + 8) = 0; *W(SESSION + 4) = 0;
    *B(SESSION + 46) = 0;
}

void f_088D60D0(Cpu *c);   /* (buffer, fighter): its set-up packed */
void f_088E51DC(Cpu *c);   /* (n, buffer): sent as fighter n */
void f_0882FABC(Cpu *c);   /* (GAME, BATTLE): fighter 2 a random opponent */
void f_088E17B0(Cpu *c);   /* (): the incoming messages */
void f_088E4794(Cpu *c);

#define N_RANDOM_2   36             /* s8: fighter 2 is picked at random */
#define LINK         0x095236C0u    /* +4 what it holds, +16 s8: on */

/* Both fighters' set-ups go out over the link, packed into a buffer on the PSP's stack. Between the
   two, in a network battle with this side waiting for the host (role 2 or 4) and N_RANDOM_2 set,
   fighter 2 is made a random opponent first. */
SFA_FUNC(088D6120, link_send_fighters) {
    gaddr buffer = stack_take(c, 0x40) + 16;
    ARG(0) = buffer; ARG(1) = 0x092E3EA0u; f_088D60D0(c);
    ARG(0) = 0; ARG(1) = buffer; f_088E51DC(c);
    uint32_t role = *B(NET + N_ROLE);
    if (network_battle() && (role == 2 || role == 4) && S8(NET + N_RANDOM_2) != 0) {
        ARG(2) = GAME; ARG(0) = GAME; ARG(1) = 0x092E1228u; f_0882FABC(c);
    }
    ARG(0) = buffer; ARG(1) = 0x092E4338u; f_088D60D0(c);
    ARG(0) = 1; ARG(1) = buffer; f_088E51DC(c);
    stack_give(c, 0x40);
}

/* The link's work every frame: while it is on and holds something, the incoming messages and
   0x088E4794. */
SFA_FUNC(088E1AF8, link_every_frame) {
    int32_t on = S8(LINK + 16);
    ARG(0) = LINK; ARG(1) = (uint32_t)on;
    if (on == 0) return;
    uint32_t held = *W(LINK + 4);
    ARG(0) = held;
    if (held == 0) return;
    f_088E17B0(c);
    f_088E4794(c);
}

void f_088D6564(Cpu *c);   /* (match, record): the match settings */
void f_088D6440(Cpu *c);   /* (slot): a link slot reset */
void f_089F3430(Cpu *c);   /* (to, from, bytes): memcpy */

#define LINK_SLOTS     0x09523438u   /* three 0xD0-byte player slots */
#define LINK_SLOT_SIZE 0xD0
#define STAGES         0x08A058A0u   /* 20 bytes a stage */
#define STAGE_CHOSEN   0x09525DE4u   /* u8: twice the chosen stage */
#define PLAYER_BLOCKS  0x0951C778u   /* the last of three player blocks, 0x354 apart */
#define SETTINGS_9     0x09523C00u   /* nine setting bytes */

/* (match, record): the match settings, the three link slots and the record's own (+8) reset; the
   record's +30 takes the match's +50, which moves on by its +55; then the record takes the chosen
   stage's 20 bytes, the three players' 0x3C-byte blocks (the last first) and the nine setting bytes
   (+0xD8). */
SFA_FUNC(088D67C4, match_start_records) {
    gaddr match = ARG(0), record = ARG(1);
    f_088D6564(c);
    for (uint32_t i = 0; i < 3; i++) { ARG(0) = LINK_SLOTS + i * LINK_SLOT_SIZE; f_088D6440(c); }
    gaddr own = record + 8;
    ARG(0) = own; f_088D6440(c);
    *H(own + 22) = (uint16_t)S16(match + 50);
    *H(match + 50) = (uint16_t)(S16(match + 50) + *B(match + 55));
    uint32_t stage = (uint32_t)((int32_t)*B(STAGE_CHOSEN) >> 1);
    ARG(0) = own; ARG(1) = STAGES + 20 * stage; ARG(2) = 0x14; f_089F3430(c);
    gaddr to = own + 0x78 + 0x1C, from = PLAYER_BLOCKS;
    for (int i = 2; i >= 0; i--, to -= 0x3C, from -= 0x354) { ARG(0) = to; ARG(1) = from; ARG(2) = 0x3C; f_089F3430(c); }
    ARG(0) = record + 0xD8; ARG(1) = SETTINGS_9; ARG(2) = 9; f_089F3430(c);
}

/* The smallest of 0x088E1074 (entry + 0xAC, 0) over the link's list (a negative one counts as none
   yet); 0x81001000 for an empty list. The walk's place is kept on the PSP's stack. */
SFA_FUNC(088E114C, net_list_smallest) {
    int32_t least = (int32_t)0x81001000u;
    gaddr place = stack_take(c, 0x20) + 16;
    f_088DD3DC(c);
    *W(place) = c->r[2];
    for (;;) {
        ARG(0) = place; f_088DD418(c);
        gaddr entry = c->r[2];
        if (entry == 0) break;
        ARG(0) = entry + 0xAC; ARG(1) = 0; f_088E1074(c);
        int32_t v = (int32_t)c->r[2];
        if (least < 0 || v < least) least = v;
    }
    stack_give(c, 0x20);
    RETURN((uint32_t)least);
}

void f_088E0CC8(Cpu *c);   /* (list, a, b, d) */

/* (n, a, b, d): with the link's block empty and n not our own address, 0x088E0CC8 on n's list (a, b,
   d); otherwise the block's word. */
SFA_FUNC(088E0DB8, net_entry_call) {
    uint32_t n = ARG(0), a = ARG(1), b = ARG(2) & 0xFF, d = ARG(3);
    if (*W(LINK) == 0) {
        f_088DD124(c);
        if (n != c->r[2]) {
            ARG(0) = n; f_088DD314(c);
            ARG(0) = c->r[2]; ARG(1) = a; ARG(2) = b; ARG(3) = d; f_088E0CC8(c);
            return;
        }
    }
    RETURN(*W(LINK));
}

void f_089F33E4(Cpu *c);   /* (a, b, n): memcmp */
void f_088DCC54(Cpu *c);   /* (head, last, record): a new entry added after the last */

#define LINK_ENTRIES   0x09523820u   /* +232: the first entry; each +0 the next, +4 its address */

/* (record): the link's entry for a record's address (its first six bytes against each entry's +4): the
   one found, or a new one added after the last. */
SFA_FUNC(088DCE6C, net_entry_for) {
    gaddr record = ARG(0);
    gaddr entry = *W(LINK_ENTRIES + 232);
    while (entry != 0) {
        ARG(0) = record; ARG(1) = entry + 4; ARG(2) = 6; f_089F33E4(c);
        if (c->r[2] == 0) { RETURN(entry); return; }
        gaddr next = *W(entry);
        if (next == 0) break;
        entry = next;
    }
    ARG(0) = LINK_ENTRIES; ARG(1) = entry; ARG(2) = record; f_088DCC54(c);
}

#define N_RECORDS_ON   45            /* u8: the records are taken */
#define N_RECORDS      0x3E          /* 24 bytes a slot */
#define N_TAKEN        254           /* u8 a slot: its record taken */

/* (which, record): while the network takes records, the slot (the larger of our own address and the
   network's +12 for `which`, else the smaller) takes the 24-byte record once. */
SFA_FUNC(088E51DC, slot_record_once) {
    uint32_t which = ARG(0);
    gaddr record = ARG(1);
    if (*B(NET + N_RECORDS_ON) == 0) return;
    ARG(2) = *B(NET + N_RECORDS_ON);
    f_088DD124(c);
    int32_t a = (int32_t)c->r[2], b = (int32_t)*W(NET + 12);
    int32_t lo = a < b ? a : b, hi = a < b ? b : a;
    uint32_t slot = (uint32_t)(which != 0 ? hi : lo);
    if (S8(NET + slot + N_TAKEN) != 0) return;
    gaddr to = NET + slot * 24 + N_RECORDS;
    for (uint32_t i = 0; i < 24; i += 2) {
        *B(to + i) = (uint8_t)S8(record + i);
        *B(to + i + 1) = (uint8_t)S8(record + i + 1);
    }
    *B(NET + slot + N_TAKEN) = 1;
}

void f_088D6258(Cpu *c);   /* the two lists sent */
void f_088D6120(Cpu *c);   /* link_send_fighters */

/* What goes out over the link before a match, in a network battle: the two lists in mode 6, the two
   fighters in mode 1. */
SFA_FUNC(088D6378, link_send_by_mode) {
    if (!network_battle()) return;
    int32_t mode = S8(GAME + G_MODE);
    if (mode == 6) f_088D6258(c);
    else if (mode == 1) f_088D6120(c);
}

void f_088E09AC(Cpu *c);   /* (a): our own entry's call */
void f_088E11C0(Cpu *c);   /* (list, a, b) */
void f_088E32BC(Cpu *c);   /* (session) */

/* (n, a, b): 0x088E09AC (a) when n is our own address, else 0x088E11C0 on n's list (a, b). */
SFA_FUNC(088E1280, entry_call) {
    uint32_t n = ARG(0), a = ARG(1), b = ARG(2);
    f_088DD124(c);
    if (n == c->r[2]) { ARG(0) = a; f_088E09AC(c); return; }
    ARG(0) = n; f_088DD314(c);
    ARG(0) = c->r[2]; ARG(1) = a; ARG(2) = b; f_088E11C0(c);
}

/* (value): each entry of the link's list marks (+0xDE) whether our own address is under its +228; then
   the session's +24 = value and 0x088E32BC. The walk's place is kept on the PSP's stack. */
SFA_FUNC(088E32F0, entries_mark_after) {
    uint32_t value = (uint32_t)(int32_t)(int16_t)ARG(0);
    gaddr place = stack_take(c, 0x30) + 16;
    f_088DD124(c);
    int32_t own = (int32_t)c->r[2];
    f_088DD3DC(c);
    *W(place) = c->r[2];
    for (;;) {
        ARG(0) = place; f_088DD418(c);
        gaddr entry = c->r[2];
        if (entry == 0) break;
        *B(entry + 0xD4 + 10) = own < (int32_t)*W(entry + 228) ? 1 : 0;
    }
    stack_give(c, 0x30);
    *H(SESSION + 24) = (uint16_t)value;
    ARG(0) = SESSION; f_088E32BC(c);
}

void f_088DD114(Cpu *c);   /* (): the highest entry number */
void f_088DD380(Cpu *c);   /* (n): entry n, 0 for none */

#define LINK_TIMEOUTS_ON (0x095236E0u + 40)   /* s8 */

/* (): the link's time-outs, while they are on: every entry but our own, from the highest number down,
   counts its +0 down; one that has run out gets -1 and +2 = 2. */
SFA_FUNC(088E4794, net_timeouts_tick) {
    if (S8(LINK_TIMEOUTS_ON) == 0) return;
    f_088DD124(c);
    uint32_t own = c->r[2];
    f_088DD114(c);
    for (int32_t n = (int32_t)c->r[2]; n >= 0; n--) {
        if ((uint32_t)n == own) continue;
        ARG(0) = (uint32_t)n; f_088DD380(c);
        gaddr entry = c->r[2];
        if (entry == 0) continue;
        int32_t t = S16(entry);
        if (t <= 0) { *H(entry) = 0xFFFF; *B(entry + 2) = 2; }
        else *H(entry) = (uint16_t)(t - 1);
    }
}

/* ---- the link's match-up ------------------------------------------------------------------------ */

void f_088DF778(Cpu *c);   /* (step, 0): a reset */
void f_088E3ED8(Cpu *c);   /* (1) */
void f_088DD164(Cpu *c);   /* (-1): a peer picked */
void f_088D5680(Cpu *c);   /* (x, error): an error reported */
void f_088DFEF4(Cpu *c);   /* (peer): polled */
void f_088E02C0(Cpu *c);   /* (peer): the connection stepped */
void f_0880A6CC(Cpu *c);   /* (text, 2, x, y, n): a text drawn */

#define M_STEP         0             /* u16 */
#define M_FLAGS        2             /* u16: 1 poll, 2 connect */
#define M_WAIT         4             /* s16 */
#define M_TIMEOUT      6             /* s16 */
#define M_PEER         12
#define M_TARGET       16
#define M_ROUNDS       24            /* u16 */
#define M_KIND         42            /* u8 */
#define M_MESSAGES     0x08A3EA04u   /* by +42 + +43 */
#define M_TIMED_OUT    0x81001001u

/* (x): the link's match-up, by its step: 0 and 1 set the flags (3), waits of 0x12C and 0x4B0 and
   0x088E3ED8 (1), then pick whom to connect to (with more than one peer in the kinds 2 and 3 what
   0x088DD164 (-1) picks, else the peer +12 with the flags 1, or 2 when +32 is set, and a wait of
   0x12C); 2, while flags are left and before the timeout, polls the peer (flag 1) until it answers and,
   after the wait, steps the connection (flag 2) until it is done, errors reported; 3 sets a wait of
   0xB4 that 4 counts down; 5 is done: one round more and the steps start over. Any other step resets
   (0x088DF778, the handler 0x08A3EB14). Last the message for +42 + +43 is drawn. */
SFA_FUNC(088DA67C, link_match_up) {
    gaddr x = ARG(0);
    uint32_t step = *H(x + M_STEP);
    switch (step) {
    case 0:
        *H(x + M_STEP) = 1;
        *H(x + M_FLAGS) = 3;
        *H(x + M_WAIT) = 0x12C;
        *H(x + M_TIMEOUT) = 0x4B0;
        ARG(0) = 1; f_088E3ED8(c);
        /* fall through */
    case 1: {
        uint32_t kind = *B(x + M_KIND);
        int many = 0;
        if (kind == 3 || kind == 2) { f_088DD114(c); many = (int32_t)c->r[2] >= 2; }
        if (many) {
            ARG(0) = 0xFFFFFFFFu; f_088DD164(c);
            uint16_t s = *H(x + M_STEP);
            *W(x + M_TARGET) = c->r[2];
            *H(x + M_STEP) = (uint16_t)(s + 1);
        } else {
            uint32_t peer = *W(x + M_PEER);
            uint16_t s = *H(x + M_STEP);
            *W(x + M_TARGET) = peer;
            *H(x + M_FLAGS) = *B(x + 32) != 0 ? 2 : 1;
            *H(x + M_WAIT) = 0x12C;
            *H(x + M_STEP) = (uint16_t)(s + 1);
        }
        break;
    }
    case 2: {
        uint32_t flags = *H(x + M_FLAGS);
        if (flags == 0) { *H(x + M_STEP) = (uint16_t)(step + 1); break; }
        int32_t t = S16(x + M_TIMEOUT) - 1;
        *H(x + M_TIMEOUT) = (uint16_t)t;
        if ((int16_t)t == 0) { ARG(0) = x; ARG(1) = M_TIMED_OUT; f_088D5680(c); break; }
        if (flags & 1) {
            ARG(0) = *W(x + M_PEER); f_088DFEF4(c);
            int32_t r = (int32_t)c->r[2];
            if (r < 0) { ARG(0) = x; ARG(1) = (uint32_t)r; f_088D5680(c); }
            else if (r > 0) *H(x + M_FLAGS) = (uint16_t)(*H(x + M_FLAGS) & 2);
            flags = *H(x + M_FLAGS);
        }
        if (!(flags & 2)) break;
        int32_t wait = S16(x + M_WAIT);
        if (wait != 0) { *H(x + M_WAIT) = (uint16_t)(wait - 1); break; }
        ARG(0) = *W(x + M_TARGET); f_088E02C0(c);
        int32_t r = (int32_t)c->r[2];
        if (r < 0) { ARG(0) = x; ARG(1) = (uint32_t)r; f_088D5680(c); }
        else if (r > 0) *H(x + M_FLAGS) = (uint16_t)(*H(x + M_FLAGS) & 1);
        break;
    }
    case 3:
        *H(x + M_WAIT) = 0xB4;
        *H(x + M_STEP) = (uint16_t)(step + 1);
        break;
    case 4: {
        int32_t t = S16(x + M_WAIT) - 1;
        *H(x + M_WAIT) = (uint16_t)t;
        if ((int16_t)t == 0) *H(x + M_STEP) = (uint16_t)(step + 1);
        break;
    }
    case 5: {
        uint16_t n = *H(x + M_ROUNDS);
        *H(x + M_FLAGS) = 0;
        *H(x + M_ROUNDS) = (uint16_t)(n + 1);
        *H(x + M_STEP) = 0;
        *B(x + 47) = 0;
        break;
    }
    default:
        ARG(0) = step; ARG(1) = 0; f_088DF778(c);
        *W(x + 20) = 0x08A3EB14u;
        *H(x + M_ROUNDS) = 0; *H(x + M_FLAGS) = 0; *H(x + M_STEP) = 0;
        *B(x + 47) = 0;
        break;
    }
    CALL5(f_0880A6CC, *W(M_MESSAGES + (((uint32_t)*B(x + M_KIND) + *B(x + 43)) << 2)), 2, 0x30, 4, 9);
}

void f_088E3B18(Cpu *c);   /* (box, kind, 2): a message box's frame (+22) counted */

#define NET_RECORD     0x09523960u

/* (match-up): 1 when its kind (+42) is 2 or 3 and the highest entry number is 2 or more. */
SFA_FUNC(088D59A0, session_236_two) {
    uint32_t kind = *B(ARG(0) + M_KIND);
    uint32_t many = 0;
    if (kind == 3 || kind == 2) { f_088DD114(c); many = (int32_t)c->r[2] >= 2; }
    RETURN(many);
}

/* 1 with no record at NET_RECORD; else 0, after counting its frame on (0x088E3B18) when its +22 is 2. */
SFA_FUNC(088E3F44, net_record_check) {
    if (*W(NET_RECORD) == 0) { RETURN(1); return; }
    if (*B(NET_RECORD + 22) == 2) { ARG(0) = NET_RECORD; ARG(1) = 2; ARG(2) = 2; f_088E3B18(c); }
    RETURN(0);
}

/* ---- a fighter's value by the local pad ------------------------------------------------------------ */


void f_088D7E24(Cpu *c);   /* (): the local player's pad */

#define B_LAYOUT_56    56            /* the battle's +56, s16: the line-up */
#define F_PAD_775      775           /* s8 */
#define F_VALUE_1172   1172          /* s8 */

/* The fighters each line-up has (sides; -1 for none): 0 the two players, 1 / 2 one player and the
   partners, 3 the players and the first partner. */
static const int8_t LINEUP_SIDES[4][3] = { { 0, 1, -1 }, { 0, 2, 3 }, { 1, 2, 3 }, { 0, 1, 2 } };

/* (battle): the +1172 of whichever of the line-up's fighters has the local pad (+775); 0 if none. */
SFA_FUNC(088E9EB0, fighter_value_by_pad) {
    int32_t lineup = S16(ARG(0) + B_LAYOUT_56);
    f_088D7E24(c);
    uint32_t pad = c->r[2], value = 0;
    if (lineup >= 0 && lineup <= 3)
        for (int i = 0; i < 3 && LINEUP_SIDES[lineup][i] >= 0; i++) {
            gaddr fighter = fighter_at((uint32_t)LINEUP_SIDES[lineup][i]);
            if ((uint32_t)S8(fighter + F_PAD_775) == pad) { value = (uint32_t)S8(fighter + F_VALUE_1172); break; }
        }
    RETURN(value);
}

/* ---- the link's table of peers --------------------------------------------------------------------- */

void hle_sceKernelWaitSema(Cpu *c);
void hle_sceKernelSignalSema(Cpu *c);
void f_088D595C(Cpu *c);   /* (): how many peers there may be */
void f_088DC18C(Cpu *c);   /* (bytes): an allocation */
void f_088DE4A0(Cpu *c);   /* (address, to): the address's name written */
void f_088DC6A0(Cpu *c);   /* (address): the peer it already has, or 0 */

#define PEERS          0x09523720u   /* +0 first, +4 last, +8 a lock, +14 the count (s16) */
#define PEER_SIZE      0x9C

static void peers_lock(Cpu *c)   { if (*W(PEERS + 8) != 0) CALL3(hle_sceKernelWaitSema, *W(PEERS + 8), 1, 0); }
static void peers_unlock(Cpu *c) { if (*W(PEERS + 8) != 0) CALL2(hle_sceKernelSignalSema, *W(PEERS + 8), 1); }

/* (address, value): a new peer, made under the lock while there is room (the count below 0x088D595C's
   limit less one): cleared, +152 = 0x2D0, the six address bytes at +4, the value at +10 and the
   address's name at +12. A peer the address already has is given instead; else the new one is hung at
   the end and counted. The peer, or 0. */
SFA_FUNC(088DC53C, net_peer_add) {
    gaddr address = ARG(0);
    uint32_t value = ARG(1) & 0xFFFF;
    gaddr peer = 0;
    peers_lock(c);
    int32_t count = S16(PEERS + 14);
    f_088D595C(c);
    if (count < (int32_t)(c->r[2] - 1)) { ARG(0) = PEER_SIZE; f_088DC18C(c); peer = c->r[2]; }
    peers_unlock(c);
    if (peer != 0) {
        CALL3(f_089F3470, peer, 0, PEER_SIZE);
        *H(peer + 152) = 0x2D0;
        for (int i = 0; i < 6; i++) *B(peer + 4 + i) = *B(address + i);
        *H(peer + 10) = (uint16_t)value;
        CALL2(f_088DE4A0, address, peer + 0xC);
        gaddr known = CALL1(f_088DC6A0, address);
        if (known != 0) peer = known;
        else {
            peers_lock(c);
            if (*W(PEERS) == 0) *W(PEERS) = peer;
            if (*W(PEERS + 4) != 0) *W(*W(PEERS + 4)) = peer;
            *W(PEERS + 4) = peer;
            *H(PEERS + 14) = (uint16_t)(S16(PEERS + 14) + 1);
            peers_unlock(c);
        }
    }
    RETURN(peer);
}

/* (list, after, record): a new entry (0xE8 bytes, cleared) for the link's list: the record's first
   eight bytes at +4 and its name (128 bytes from +8) at +12, or the name the system has for that
   address when the record has none; hung after `after`, or as the list's first (+232), and counted
   (+236). The entry, or 0 with no memory. */
SFA_FUNC(088DCC54, net_entry_add) {
    gaddr list = ARG(0), after = ARG(1), record = ARG(2);
    gaddr entry = CALL1(f_088DC18C, 0xE8);
    if (entry != 0) {
        CALL3(f_089F3470, entry, 0, 0xE8);
        *W(entry + 228) = 0;
        *W(entry + 4) = *W(record);
        *W(entry + 8) = *W(record + 4);
        if (S8(record + 8) == 0) CALL3(f_088DE4A0, entry + 4, entry + 0xC, 0);
        else for (uint32_t i = 0; i < 0x80; i += 4) *W(entry + 0xC + i) = *W(record + 8 + i);
        if (after != 0) *W(after) = entry;
        else *W(list + 232) = entry;
        *W(list + 236) += 1;
    }
    RETURN(entry);
}

/* ---- the battle's settings from the link ----------------------------------------------------------- */

#define NET_SETTINGS   0x09523C00u   /* nine s8: what the host chose */

/* (match): the battle's settings from the link (NET_SETTINGS: +0 the match's +45; then GAME + 73 and
   +45, +47, +76 and +77, +46 and +116, +48, +118 (the speed base), +119, +156); for kinds 2 and 3 a
   third player row (+265 = 1, +266 = 0x18) when the highest entry number is 2 or more, else none; then
   GAME's round records cleared (+148 .. +159, +160 .. +175, +176 .. +185, +126, +127; +180 and +182 =
   100) and the match's +35. */
SFA_FUNC(088D6564, match_settings_from_net) {
    gaddr match = ARG(0), from = NET_SETTINGS;
    *B(match + 45) = (uint8_t)S8(from);
    static const unsigned to[8][2] = { { 73, 45 }, { 47, 47 }, { 77, 76 }, { 46, 116 }, { 48, 48 },
                                       { 118, 118 }, { 119, 119 }, { 156, 156 } };
    for (int i = 0; i < 8; i++) {
        uint8_t v = (uint8_t)S8(from + 1 + i);
        *B(GAME + to[i][0]) = v; *B(GAME + to[i][1]) = v;
    }
    uint32_t kind = *B(match + M_KIND);
    int third = 0;
    if (kind == 3 || kind == 2) { f_088DD114(c); third = (int32_t)c->r[2] >= 2; }
    *B(match + 265) = third ? 1 : 0;
    *B(match + 266) = third ? 0x18 : 0;
    *W(GAME + 152) = 0; *W(GAME + 148) = 0;
    *B(GAME + 158) = 0;
    *H(GAME + 180) = 0x64; *H(GAME + 182) = 0x64;
    *B(GAME + 184) = 0;
    *W(GAME + 176) = 0;
    *B(GAME + 185) = 0; *B(GAME + 127) = 0; *B(GAME + 126) = 0; *B(GAME + 159) = 0;
    *B(match + 35) = 0;
    for (uint32_t i = 0; i < 8; i++) { *B(GAME + 160 + i) = 0; *B(GAME + 168 + i) = 0; }
}

void f_088DD2A8(Cpu *c);   /* (n): entry n's record, 0 for none */

/* The last entry, from the highest number down, whose record's +4 is set: that +4, or 0. */
SFA_FUNC(088DF7BC, last_live_entry) {
    f_088DD114(c);
    for (int32_t n = (int32_t)c->r[2]; n >= 0; n--) {
        ARG(0) = (uint32_t)n; f_088DD2A8(c);
        gaddr record = c->r[2];
        if (record != 0 && *W(record + 4) != 0) { RETURN(*W(record + 4)); return; }
    }
    RETURN(0);
}

/* ---- the pads fed on the link's beat --------------------------------------------------------------- */

void f_088D59A0(Cpu *c);   /* (session): 1 while the link is up */
void f_08804F50(Cpu *c);   /* (pad, input record) */

#define LINK_BEAT_EVERY 0x08A3EBA8u  /* u8: the beat comes every this many frames */

/* (link): with the link up, on its beat (+35 a multiple of LINK_BEAT_EVERY, +32 not above 0), the
   pads' inputs (+4, +8, +12) fed in (each pad's input record: its number, 1, the input) and the beat
   counted; 1 then, else 0. */
SFA_FUNC(088E29A0, link_feed_pads) {
    gaddr link = ARG(0);
    uint32_t beat = *B(link + 35);
    ARG(0) = NET; f_088D59A0(c);
    if (c->r[2] == 0) { RETURN(0); return; }
    uint32_t every = *B(LINK_BEAT_EVERY);
    if (every == 0 || S8(link + 32) > 0 || beat % every != 0) { RETURN(0); return; }
    uint32_t input[PAD_SLOTS];
    for (uint32_t pad = 0; pad < PAD_SLOTS; pad++) input[pad] = *W(link + 4 + 4 * pad);
    for (uint32_t pad = 0; pad < PAD_SLOTS; pad++) {
        gaddr record = pad_input_at(pad);
        *H(record) = (uint16_t)pad; *H(record + 2) = 1; *W(record + 4) = input[pad];
        ARG(0) = pad_at(pad); ARG(1) = record; f_08804F50(c);
    }
    *B(link + 35) = (uint8_t)(*B(link + 35) + 1);
    RETURN(1);
}

void f_088D55F8(Cpu *c);   /* (sema, index, peer): the slot taken */

#define PEER_LIVE(p)   (S16((p) + 152) > 0 && *W((p) + 144) == 1)
#define PEER_CURRENT   12            /* PEERS + 12, s16: the current slot */

/* (count): under the peers' lock the list is walked up to the current slot + count for the last live
   peer; with a positive count and none found by then, the first live peer after that point (keeping the
   walk's index) or none. A slot found is taken (0x088D55F8) and becomes the current one. */
SFA_FUNC(088DC948, net_next_slot) {
    uint32_t count = ARG(0);
    int32_t limit = (int32_t)((uint32_t)S16(PEERS + PEER_CURRENT) + count);
    int32_t found = -1;
    uint32_t lock = *W(PEERS + 8);
    if (lock != 0) { ARG(0) = lock; ARG(1) = 1; ARG(2) = 0; hle_sceKernelWaitSema(c); lock = *W(PEERS + 8); }
    gaddr peer = *W(PEERS);
    int32_t i = 0;
    for (; peer != 0 && i <= limit; peer = *W(peer), i++)
        if (PEER_LIVE(peer)) found = i;
    if ((int32_t)count > 0 && found < limit) {
        found = -1;
        for (; peer != 0; peer = *W(peer))
            if (PEER_LIVE(peer)) { found = i; break; }
    }
    ARG(1) = (uint32_t)i; ARG(2) = peer;
    ARG(0) = lock;
    if (lock != 0) { ARG(1) = 1; hle_sceKernelSignalSema(c); }
    if (found >= 0) {
        f_088D55F8(c);
        *H(PEERS + PEER_CURRENT) = (uint16_t)found;
    }
}

/* ---- the link's incoming messages ------------------------------------------------------------------ */

void f_088E0698(Cpu *c);   /* (queue): the next message taken off, 0 for none */
void f_088E428C(Cpu *c);   /* (kind, a, b): a message passed on */
void f_088DC2C4(Cpu *c);   /* (block): freed */

#define LINK_STATE     0x095236C0u   /* +0 a pending message, +14 s8 up */
#define LINK_QUEUE     0x095236ECu   /* +8 how many */
#define LINK_LOCK      0x08A3EB88u   /* a word: the semaphore */

/* While the link is up, nothing is pending and its queue holds messages, the next one is taken off
   under the lock, passed on (its +4, +8, +12) and freed. */
SFA_FUNC(088E17B0, link_incoming) {
    if (S8(LINK_STATE + 14) == 0 || *W(LINK_STATE) != 0) return;
    while (*W(LINK_QUEUE + 8) != 0) {
        if (*W(LINK_LOCK) != 0) CALL3(hle_sceKernelWaitSema, *W(LINK_LOCK), 1, 0);
        gaddr message = CALL1(f_088E0698, LINK_QUEUE);
        if (*W(LINK_LOCK) != 0) CALL2(hle_sceKernelSignalSema, *W(LINK_LOCK), 1);
        if (message == 0) return;
        CALL3(f_088E428C, *W(message + 4), message + 8, message + 0xC);
        CALL1(f_088DC2C4, message);
        if (*W(LINK_STATE) != 0) return;
    }
}

/* ---- the link play's frame for a peer -------------------------------------------------------------- */

void f_088E0C6C(Cpu *c);   /* (on) */
void f_088E0E64(Cpu *c);   /* (words, n): sent; above 0 when it went */
void f_088E29A0(Cpu *c);   /* (link): the pads fed on the beat */
void f_088E27DC(Cpu *c);   /* (link, answers): the wait for the peers */

#define LINK_BEAT_EVERY_AT 0x08A3EBA8u   /* u8 */

/* (x, peer): nothing (0) while x's +44; 1 for a peer other than the one we play (NET + 12). Else
   0x088E0C6C (1), and while x's +49 is clear or it leads (+32 above 0) our input goes out, unless the
   link holds it on this count (+34): the word at x with x's +38 (two bits) and a check byte (the frame,
   GAME + 64 and the count). A send that fails reports (0x088E0C6C (0)), counts a wait (+28) and gives
   0. A sent one clears the word and counts; with a lead it is used up by one, the pads' input records
   reset and x's +4 .. +12 cleared: 1. Otherwise the pads on the beat, and when that gives 0 the wait
   for the peers' answers (peer + 0xD4); else 1. */
SFA_FUNC(088E2AE4, link_frame) {
    gaddr x = ARG(0), peer = ARG(1);
    if (S8(x + 44) != 0) { RETURN(0); return; }
    if (*W(peer + 228) != *W(NET + 12)) { RETURN(1); return; }
    CALL1(f_088E0C6C, 1);
    if (S8(x + 49) == 0 || S8(x + 32) > 0) {
        uint32_t count = *B(x + 34);
        ARG(0) = NET; ARG(1) = count; f_088D59A0(c);
        uint32_t now = *B(x + 34);
        int hold = 0;
        if (c->r[2] != 0) {
            uint32_t every = *B(LINK_BEAT_EVERY_AT);
            if (every != 0 && S8(x + 32) <= 0) hold = count % every == 0;
        }
        if (hold) *B(x + 34) = (uint8_t)(now + 1);
        else {
            uint32_t word = *W(x) & 0xFFFF;
            word += ((uint32_t)S8(x + 38) & 3) << 16;
            word += (((uint32_t)*B(GAME + 32) + (uint32_t)S16(GAME + 64) + now) & 0xFF) << 24;
            gaddr out = stack_take(c, 0x30) + 16;
            *W(out) = word;
            CALL2(f_088E0E64, out, 1);
            stack_give(c, 0x30);
            if ((int32_t)c->r[2] <= 0) {
                CALL1(f_088E0C6C, 0);
                *H(x + 28) = (uint16_t)(*H(x + 28) + 1);
                RETURN(0);
                return;
            }
            *W(x) = 0;
            *B(x + 34) = (uint8_t)(*B(x + 34) + 1);
            int32_t lead = S8(x + 32);
            if (lead > 0) {
                *B(x + 32) = (uint8_t)(lead - 1);
                CALL1(f_088E0C6C, 0);
                for (uint32_t pad = 0; pad < PAD_SLOTS; pad++) {
                    gaddr record = pad_input_at(pad);
                    *H(record) = (uint16_t)pad; *H(record + 2) = 1; *W(record + 4) = 0;
                    CALL2(f_08804F50, pad_at(pad), record);
                }
                *W(x + 4) = 0; *W(x + 8) = 0; *W(x + 12) = 0;
                RETURN(1);
                return;
            }
        }
    }
    if (CALL1(f_088E29A0, x) == 0) CALL2(f_088E27DC, x, peer + 0xD4);
    else RETURN(1);
}

/* ---- the link's thread, its sends by kind, the wait for every peer's answer ------------------------ */

void f_088DE4BC(Cpu *c);   /* a message sent by kind */
void f_088DE924(Cpu *c);   /* (1, link) */
void f_088DFC34(Cpu *c);   /* (a, b): the link thread's body */
void f_088E114C(Cpu *c);   /* (): how many answers have come */
void f_088E2694(Cpu *c);   /* (x, y): the answers checked */

#define LINK_THREAD    0x09523740u   /* +188 set while it runs */
#define ANSWERS_NEEDED 0x08A3EB96u   /* s8 */
#define ANSWERS_AGAIN  0x08A3EB97u   /* s8 */

/* The send by kind behind a 0x30 frame of its own, as the PSP code calls it (its arguments past the
   registers sit above that frame). */
SFA_FUNC(088DE69C, link_send_kind_framed) {
    stack_take(c, 0x30);
    f_088DE4BC(c);
    stack_give(c, 0x30);
}

/* (a, b): the link thread's entry: marked running, 0x088DE924 (1, link), then its body (a, b). */
SFA_FUNC(088DEAC4, link_up_entry) {
    uint32_t a = ARG(0), b = ARG(1);
    *B(LINK_THREAD + 188) = 1;
    CALL2(f_088DE924, 1, LINK_THREAD);
    CALL2(f_088DFC34, a, b);
}

/* One more frame to wait: reported (0x088E0C6C (0)) and counted at x + 28; 0. */
static void wait_more(Cpu *c, gaddr x) {
    CALL1(f_088E0C6C, 0);
    *H(x + 28) = (uint16_t)(*H(x + 28) + 1);
    RETURN(0);
}

/* (x, y): the wait for the peers' answers, by how many have come. Not started (+32) and fewer than
   needed: reported, +46 cleared, 0. While the delay (+33) runs: fewer than needed less one counts y's +8
   and waits; else the delay comes down, and until it is out the same. Then (y's +8 cleared without a
   delay): with y's +6 set, fewer than ANSWERS_AGAIN waits, else +6 is cleared and the answers checked;
   with it clear any answer runs the check, and none sets it and waits. */
SFA_FUNC(088E27DC, link_wait_answers) {
    gaddr x = ARG(0), y = ARG(1);
    int32_t n = (int32_t)CALL0(f_088E114C);
    if (S8(x + 32) == 0 && n < S8(ANSWERS_NEEDED)) {
        CALL1(f_088E0C6C, 0);
        *B(x + 46) = 0;
        RETURN(0);
        return;
    }
    int32_t delay = S8(x + 33);
    if (delay == 0) *H(y + 8) = 0;
    else {
        if (n < S8(ANSWERS_NEEDED) - 1) { *H(y + 8) = (uint16_t)(S16(y + 8) + 1); *B(x + 46) = 0; wait_more(c, x); return; }
        *B(x + 33) = (uint8_t)(delay - 1);
        if ((int8_t)(delay - 1) != 0) { *H(y + 8) = (uint16_t)(S16(y + 8) + 1); *B(x + 46) = 0; wait_more(c, x); return; }
    }
    if (*H(y + 6) != 0) {
        if (n < S8(ANSWERS_AGAIN)) { wait_more(c, x); return; }
        *H(y + 6) = 0;
    } else if (n <= 0) {
        *H(y + 6) = 1;
        wait_more(c, x);
        return;
    }
    CALL2(f_088E2694, x, y);
}

/* ---- both sides' parties sent over the link, the link's peers looked over ------------------------ */

void f_088D61F8(Cpu *c);   /* (buffer, party, size): the party packed */
void f_088E51DC(Cpu *c);   /* (n, buffer): sent */
void f_0882FB0C(Cpu *c);   /* (side's random flag, NET): the side's three drawn */
void f_088DCF0C(Cpu *c); void f_088DC48C(Cpu *c);
void hle_sceKernelWaitSema(Cpu *c); void hle_sceKernelSignalSema(Cpu *c);

#define PARTY_1        0x09517A28u
#define PARTY_2        0x09517A50u
#define N_RANDOM_36    36
#define PEERS          0x09523720u   /* +0 the first peer, +8 the lock */
#define P_STATE        144           /* a word */
#define P_WAIT         152           /* s16 */
#define P_MARK         154           /* s8: 1 picked, 2 to remove */

/* One side's party sent: a 24-byte buffer on the stack takes the fighter's +438 (first byte), +441
   (last byte) and the packed party, then goes out as number `n`. */
static void send_party(Cpu *c, gaddr buffer, gaddr fighter, gaddr party, uint32_t n, int keep_a3) {
    *B(buffer) = (uint8_t)S8(fighter + 438);
    *B(buffer + 23) = (uint8_t)S8(fighter + 441);
    if (keep_a3) ARG(3) = party;
    ARG(0) = buffer; ARG(1) = party; ARG(2) = (uint32_t)S8(party); f_088D61F8(c);
    ARG(0) = n; ARG(1) = buffer; f_088E51DC(c);
}

/* Both sides' parties go out over the link. Between the two, in a network battle for the roles 2 and
   4 with the second side drawn at random, its three are drawn first. */
SFA_FUNC(088D6258, link_send_lists) {
    gaddr frame = stack_take(c, 0x50), buffer = frame + 16;
    send_party(c, buffer, fighter_at(0), PARTY_1, 0, 0);
    uint32_t role = *B(NET + N_ROLE);
    if (network_battle() && (role == 2 || role == 4) && S8(NET + N_RANDOM_36) != 0) {
        ARG(0) = (uint32_t)S8(NET + N_RANDOM_36); ARG(1) = NET; f_0882FB0C(c);
    }
    send_party(c, buffer, fighter_at(1), PARTY_2, 1, 1);
    stack_give(c, 0x50);
}

/* The link's peers looked over under the list's lock. A peer marked for removal is taken out and freed
   unless its state is 5. Another one's wait counts down; while it still runs the first unmarked peer in
   state 3 becomes the pick (marked 1); an unmarked peer whose wait is over is freed. Gives the pick, or
   0. */
SFA_FUNC(088DCB00, link_peers_sweep) {
    uint32_t lock = *W(PEERS + 8);
    if (lock != 0) { ARG(0) = lock; ARG(1) = 1; ARG(2) = 0; hle_sceKernelWaitSema(c); }
    gaddr peer = *W(PEERS), before = 0, pick = 0;
    while (peer != 0) {
        int32_t mark = S8(peer + P_MARK);
        int remove = 0;
        if (mark == 2) {
            if (*W(peer + P_STATE) != 5) {
                ARG(0) = peer + 4; f_088DCF0C(c);
                *B(peer + P_MARK) = 0;
                remove = 1;
            }
        } else {
            int32_t wait = S16(peer + P_WAIT);
            if (wait > 0) {
                *H(peer + P_WAIT) = (uint16_t)(wait - 1);
                if (S16(peer + P_WAIT) > 0 && *W(peer + P_STATE) == 3 && ((uint32_t)S8(peer + P_MARK) | pick) == 0) {
                    pick = peer;
                    *B(peer + P_MARK) = 1;
                }
            } else if (mark == 0) remove = 1;
        }
        if (remove) { ARG(0) = PEERS; ARG(1) = peer; ARG(2) = before; f_088DC48C(c); peer = c->r[2]; continue; }
        before = peer;
        peer = *W(before);
    }
    lock = *W(PEERS + 8);
    if (lock != 0) { ARG(0) = lock; ARG(1) = 1; hle_sceKernelSignalSema(c); }
    RETURN(pick);
}

/* ---- a network record's count -------------------------------------------------------------------- */

void f_088E3F44(Cpu *c);

#define REC_AGAIN      0x08A3EABCu
#define REC_RESTART    0x08A3EB14u

/* (record): its count: 0 waits for 0x088E3F44 and counts on; 1 sets it going again, 2 or more starts
   it over; either clears the count, +2, +24 and +47. */
SFA_FUNC(088D6E74, net_record_count) {
    gaddr record = ARG(0);
    uint16_t count = *H(record);
    if (count == 0) {
        f_088E3F44(c);
        if (c->r[2] != 0) *H(record) = (uint16_t)(*H(record) + 1);
        return;
    }
    *W(record + 20) = count == 1 ? REC_AGAIN : REC_RESTART;
    *H(record + 24) = 0; *H(record + 2) = 0; *H(record) = 0; *B(record + 47) = 0;
}

/* ---- the lobby's pick under the cursor --------------------------------------------------------- */

#define PEERS_CURSOR   12            /* s16: the cursor's place in the list */

/* The lobby's peer under the cursor, picked with the list's lock held: the cursor walks down the list
   (set back to the last place when the list is shorter); the peer is given with its mark 1 when it is
   ready to be picked (its wait running and state 1), else 0. */
SFA_FUNC(088DC888, lobby_cursor_pick) {
    uint32_t lock = *W(PEERS + 8);
    ARG(0) = lock; ARG(1) = 1;
    if (lock != 0) { ARG(2) = 0; hle_sceKernelWaitSema(c); }
    int32_t cursor = S16(PEERS + PEERS_CURSOR);
    gaddr peer = *W(PEERS);
    for (int32_t left = cursor; left > 0; left--) {
        if (peer == 0) { *H(PEERS + PEERS_CURSOR) = (uint16_t)(cursor - left); break; }
        if (*W(peer) != 0) peer = *W(peer);
    }
    if (peer != 0 && S16(peer + P_WAIT) > 0 && *W(peer + P_STATE) == 1) *B(peer + P_MARK) = 1;
    else peer = 0;
    lock = *W(PEERS + 8);
    ARG(0) = lock;
    if (lock != 0) { ARG(1) = 1; hle_sceKernelSignalSema(c); }
    RETURN(peer);
}

/* ---- the session's count reached ---------------------------------------------------------------- */

void f_088DD124(Cpu *c);

/* 0x088DD124's count, and for the roles 2 and 4 whether it has reached the session's +12. */
SFA_FUNC(088D7E24, session_228_reached) {
    f_088DD124(c);
    uint8_t role = *B(NET + N_ROLE);
    if (role == 2 || role == 4) c->r[2] = !((int32_t)c->r[2] < (int32_t)*W(NET + 12));
}
