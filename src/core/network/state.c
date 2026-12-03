/* Small questions the rest of the game asks about the network (ad-hoc VS) state.
 *
 * The network task keeps its state at 0x09523980 (docs/PSP_PROGRAM_MAP.md); offline, all of it is 0
 * and these answer "no".
 */
#include "../decomp.h"
#include "../frames.h"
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
    CALL3(f_089F3470, 0x09523C20u, 0, 0x40);
    *W(0x08B02EA8u) = 0;
}

/* The 64 KB block 0x08B02EA0 points at is cleared and given its header: a mark (0x1AE49CF0) and where
   it ends. */
SFA_FUNC(088DC080, net_block_reset) {
    gaddr s16 = c->r[16], s17 = c->r[17], s18 = c->r[18];
    gaddr block = *W(0x08B02EA0u);
    c->r[16] = 0x08B00000u; c->r[17] = block; c->r[18] = 0x10000;
    CALL3(f_089F3470, block, 0, 0x10000);
    *W(block) = 0x1AE49CF0u;
    *W(block + 4) = *W(0x08B02EA0u) + 0x10000;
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
    ARG(0) = buttons; ARG(1) = SESSION;
    f_088D7F18(c);
    uint32_t failed = RESULT;
    if (failed != 0) { RETURN(buttons); return; }
    *W(SESSION) = buttons;
    RETURN(0);
}

/* Wakes the network's thread (+4) when +16 asks for it. */
SFA_FUNC(088E1ABC, net_wake_thread) {
    if (S8(NET_THREAD + 16) == 0 || *W(NET_THREAD + 4) == 0) return;
    os_wakeup_thread(c, (int32_t)*W(NET_THREAD + 4));
}

/* The thread's record cleared, and the semaphore "network_sema" (count 1 of 1) made the first time. */
SFA_FUNC(088E0A58, net_thread_reset) {
    CALL3(f_089F3470, NET_THREAD, 0, 0x20);
    if (*W(NET_SEMA) == 0) {
        int32_t id = os_create_sema(c, NET_SEMA_NAME, 0, 1, 1, 0);
        if (id > 0) *W(NET_SEMA) = (uint32_t)id;
    }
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
    *W(NET_BLOCK_PTR) = 0x09316A00u;
    *W(NET_HEAP_SEMA) = (uint32_t)os_create_sema(c, 0x08A012B8u, 0, 1, 1, 0);
    ARG(0) = 0x08B00000u;
    f_088DC080(c);
    f_088E0A58(c);
    f_088DEB10(c);
    f_088E3EB0(c);
    f_088E3294(c);
    CALL3(f_089F3470, 0x09523820u, 0, 0xF4);
    f_088D55D0(c);
    f_088DD81C(c);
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
    ARG(0) = RESULT; ARG(1) = out; f_088E1074(c);
}

void f_088DF068(Cpu *c); void f_088DF7BC(Cpu *c); void f_088E357C(Cpu *c);

/* 0x088DF068's entry, else the last live entry (0x088DF7BC), else 0x088E357C's. */
SFA_FUNC(088DC018, net_find_entry) {
    f_088DF068(c);
    if (RESULT != 0) return;
    f_088DF7BC(c);
    if (RESULT == 0) f_088E357C(c);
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
    *W(place) = RESULT;
    for (;;) {
        ARG(0) = place; f_088DD418(c);
        gaddr entry = RESULT;
        if (entry == 0) break;
        ARG(0) = *W(entry + 228); ARG(1) = a; ARG(2) = b; ARG(3) = 0; f_088E0DB8(c);
        int32_t got = (int32_t)RESULT;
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
    *W(place) = RESULT;
    for (;;) {
        ARG(0) = place; f_088DD418(c);
        gaddr entry = RESULT;
        if (entry == 0) break;
        ARG(0) = entry + 0xAC; ARG(1) = 0; f_088E1074(c);
        int32_t v = (int32_t)RESULT;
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
        if (n != RESULT) {
            ARG(0) = n; f_088DD314(c);
            ARG(0) = RESULT; ARG(1) = a; ARG(2) = b; ARG(3) = d; f_088E0CC8(c);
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
        if (RESULT == 0) { RETURN(entry); return; }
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
    int32_t a = (int32_t)RESULT, b = (int32_t)*W(NET + 12);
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
    if (n == RESULT) { ARG(0) = a; f_088E09AC(c); return; }
    ARG(0) = n; f_088DD314(c);
    ARG(0) = RESULT; ARG(1) = a; ARG(2) = b; f_088E11C0(c);
}

/* (value): each entry of the link's list marks (+0xDE) whether our own address is under its +228; then
   the session's +24 = value and 0x088E32BC. The walk's place is kept on the PSP's stack. */
SFA_FUNC(088E32F0, entries_mark_after) {
    uint32_t value = (uint32_t)(int32_t)(int16_t)ARG(0);
    gaddr place = stack_take(c, 0x30) + 16;
    f_088DD124(c);
    int32_t own = (int32_t)RESULT;
    f_088DD3DC(c);
    *W(place) = RESULT;
    for (;;) {
        ARG(0) = place; f_088DD418(c);
        gaddr entry = RESULT;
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
    uint32_t own = RESULT;
    f_088DD114(c);
    for (int32_t n = (int32_t)RESULT; n >= 0; n--) {
        if ((uint32_t)n == own) continue;
        ARG(0) = (uint32_t)n; f_088DD380(c);
        gaddr entry = RESULT;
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
        if (kind == 3 || kind == 2) { f_088DD114(c); many = (int32_t)RESULT >= 2; }
        if (many) {
            ARG(0) = 0xFFFFFFFFu; f_088DD164(c);
            uint16_t s = *H(x + M_STEP);
            *W(x + M_TARGET) = RESULT;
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
            int32_t r = (int32_t)RESULT;
            if (r < 0) { ARG(0) = x; ARG(1) = (uint32_t)r; f_088D5680(c); }
            else if (r > 0) *H(x + M_FLAGS) = (uint16_t)(*H(x + M_FLAGS) & 2);
            flags = *H(x + M_FLAGS);
        }
        if (!(flags & 2)) break;
        int32_t wait = S16(x + M_WAIT);
        if (wait != 0) { *H(x + M_WAIT) = (uint16_t)(wait - 1); break; }
        ARG(0) = *W(x + M_TARGET); f_088E02C0(c);
        int32_t r = (int32_t)RESULT;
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
    if (kind == 3 || kind == 2) { f_088DD114(c); many = (int32_t)RESULT >= 2; }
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
    uint32_t pad = RESULT, value = 0;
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
    if (count < (int32_t)(RESULT - 1)) { ARG(0) = PEER_SIZE; f_088DC18C(c); peer = RESULT; }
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
    if (kind == 3 || kind == 2) { f_088DD114(c); third = (int32_t)RESULT >= 2; }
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
    for (int32_t n = (int32_t)RESULT; n >= 0; n--) {
        ARG(0) = (uint32_t)n; f_088DD2A8(c);
        gaddr record = RESULT;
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
    if (RESULT == 0) { RETURN(0); return; }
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
        if (RESULT != 0) {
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
            if ((int32_t)RESULT <= 0) {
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
        if (remove) { ARG(0) = PEERS; ARG(1) = peer; ARG(2) = before; f_088DC48C(c); peer = RESULT; continue; }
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
        if (RESULT != 0) *H(record) = (uint16_t)(*H(record) + 1);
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
    if (role == 2 || role == 4) RETURN(!((int32_t)RESULT < (int32_t)*W(NET + 12)));
}

/* ---- a link peer taken off the list ---- */

#define LINK_PEERS          0x09523820u   /* +232 the list, +236 the count, +240 held */
#define PEER_LIST      232
#define PEER_COUNT     236
#define PEER_HELD      240
#define PEER_ADDRESS   4             /* six bytes */
#define PEER_BUFFER    148
#define N_PLAY_44      44

void f_089F33E4(Cpu *c);   /* (a, b, n): compared */
void f_088E0B04(Cpu *c); void f_088DF6D4(Cpu *c);   /* (part): closed */
void f_088DDB68(Cpu *c);   /* (buffer): freed */
void f_088DC2C4(Cpu *c);   /* (peer): freed */
void f_088DD040(Cpu *c);   /* (1, 1) */

/* (address): the peer with this address taken off the list (unless the list is held): its two parts
   closed, its buffer and itself freed, 0x088DD040 when the link play's +44 is 1, and the count one
   down. Gives the count. */
SFA_FUNC(088DCF0C, link_peer_remove) {
    gaddr address = ARG(0);
    if (S8(LINK_PEERS + PEER_HELD) == 0) {
        gaddr before = 0;
        for (gaddr at = *W(LINK_PEERS + PEER_LIST); at != 0; ) {
            ARG(0) = address; ARG(1) = at + PEER_ADDRESS; ARG(2) = 6; f_089F33E4(c);
            gaddr next = *W(at);
            if (RESULT != 0) { before = at; at = next; continue; }
            if (before == 0) *W(LINK_PEERS + PEER_LIST) = next; else *W(before) = next;
            ARG(0) = at + 0xAC; f_088E0B04(c);
            ARG(0) = at + 0x98; f_088DF6D4(c);
            ARG(0) = *W(at + PEER_BUFFER); f_088DDB68(c);
            *W(at + PEER_BUFFER) = 0;
            ARG(0) = at; f_088DC2C4(c);
            if (*B(NET + N_PLAY_44) == 1) { ARG(0) = 1; ARG(1) = 1; f_088DD040(c); }
            *W(LINK_PEERS + PEER_COUNT) -= 1;
            break;
        }
    }
    RETURN(*W(LINK_PEERS + PEER_COUNT));
}

/* ---- a link node freed ---- */

#define NODE_KEPT      154
#define LIST_LAST      4
#define LIST_COUNT     14            /* s16 */

/* (list, node, before): the node taken out of its list (unless kept): its peer removed by address,
   its buffer and itself freed, the count down. Gives the node after the next one (0 at the end). */
SFA_FUNC(088DC48C, link_node_free) {
    gaddr list = ARG(0), node = ARG(1), before = ARG(2);
    gaddr at = node;
    if (S8(node + NODE_KEPT) == 0) {
        gaddr next = *W(node);
        if (node == *W(list)) *W(list) = next;
        if (node == *W(list + LIST_LAST)) *W(list + LIST_LAST) = before;
        if (before != 0) *W(before) = *W(node);
        ARG(0) = node + PEER_ADDRESS; f_088DCF0C(c);
        ARG(0) = *W(node + PEER_BUFFER); f_088DDB68(c);
        *W(node + PEER_BUFFER) = 0;
        ARG(0) = node; f_088DC2C4(c);
        *H(list + LIST_COUNT) = (uint16_t)(S16(list + LIST_COUNT) - 1);
        at = next;
    }
    RETURN(at != 0 ? *W(at) : 0);
}

/* ---- the session's lists under the network lock, and the heap's freed blocks ---- */

#define NET_LIST       0x095236D4u   /* first, last, count */
#define LIST_EMPTY     0x81001000u
#define RELEASED_NEXT  0x08B02EA8u
#define HEAP_BASE      0x08B02EA0u   /* u32: the heap's first block */
#define HEAP_SEMA      0x08B02EA4u
#define HEAP_FREE      0x1AE49CF0u   /* a block's mark once freed */
#define HEAP_SIZE      0x10000u
#define MENU_ROW_TEXTS 0x08A3F650u   /* 12 bytes by row */

void f_088DD84C(Cpu *c);   /* (record): released */
void f_088E06D0(Cpu *c);   /* (list): every item unmarked */
void f_088E0698(Cpu *c);   /* (list): its first item taken */

static void net_lock(Cpu *c)   { if (*W(NET_SEMA) != 0) os_wait_sema(c, (int32_t)*W(NET_SEMA), 1, 0); else ARG(1) = 1; }
static void net_unlock(Cpu *c) { if (*W(NET_SEMA) != 0) os_signal_sema(c, (int32_t)*W(NET_SEMA), 1); }
static void unmark(Cpu *c, gaddr item) { ARG(0) = item; f_088DC2C4(c); }
static void list_empty(Cpu *c, gaddr list) { ARG(0) = list; f_088E06D0(c); }

/* The first item of `list` taken under the lock: its +12 into *out (+4 into *out2 when given), the item
   unmarked; gives the list's count, or LIST_EMPTY. */
static void net_take(Cpu *c, gaddr list, gaddr out, gaddr out2) {
    net_lock(c);
    ARG(0) = list; f_088E0698(c);
    gaddr item = RESULT;
    net_unlock(c);
    if (item == 0) { RETURN(LIST_EMPTY); return; }
    *W(out) = *W(item + 12);
    if (out2 != 0) *W(out2) = *W(item + 4);
    unmark(c, item);
    RETURN(*W(list + 8));
}

/* (record, out): the record released; the next one (its +0) into *out, or kept when out is 0. Gives it. */
SFA_FUNC(088DD8AC, record_release_next) {
    gaddr record = ARG(0), out = ARG(1);
    uint32_t next = 0;
    if (record != 0) {
        next = *W(record);
        if (out == 0) { ARG(1) = 0x08B00000u; *W(RELEASED_NEXT) = next; }
        else *W(out) = next;
        f_088DD84C(c);
    }
    RETURN(next);
}

/* (): the session's list emptied under the lock. */
SFA_FUNC(088E12FC, net_session_list_clear) { net_lock(c); list_empty(c, NET_LIST); net_unlock(c); }

/* (record): under the lock its data at +12 and +8 unmarked and cleared, its lists at +0x1C and +0x10
   emptied. */
SFA_FUNC(088E0B04, net_record_clear) {
    gaddr record = ARG(0);
    if (record == 0) return;
    net_lock(c);
    if (*W(record + 12) != 0) { unmark(c, *W(record + 12)); *W(record + 12) = 0; }
    list_empty(c, record + 0x1C);
    if (*W(record + 8) != 0) { unmark(c, *W(record + 8)); *W(record + 8) = 0; }
    list_empty(c, record + 0x10);
    net_unlock(c);
}

/* (-, record): under the lock its lists at +0 and +12 emptied, its data at +28 and +24 unmarked and
   cleared; then +40 cleared. */
SFA_FUNC(088E13AC, net_record_clear_lists) {
    gaddr record = ARG(1);
    net_lock(c);
    list_empty(c, record);
    list_empty(c, record + 0xC);
    if (*W(record + 28) != 0) { unmark(c, *W(record + 28)); *W(record + 28) = 0; }
    if (*W(record + 24) != 0) { unmark(c, *W(record + 24)); *W(record + 24) = 0; }
    net_unlock(c);
    *B(record + 40) = 0;
}

/* (out): the session list's first item taken. */
SFA_FUNC(088E09AC, net_list_take) { net_take(c, NET_LIST, ARG(0), 0); }

/* (record, out, out2): the first of the record's list at +0x1C taken. */
SFA_FUNC(088E11C0, net_record_take) { net_take(c, ARG(0) + 0x1C, ARG(1), ARG(2)); }

/* (): under the heap's lock, the freed blocks unlinked from its chain (+4 the next), inside its 64 KB. */
SFA_FUNC(088DC0E0, heap_unlink_freed) {
    gaddr before = *W(HEAP_BASE), at = before;
    os_wait_sema(c, (int32_t)*W(HEAP_SEMA), 1, 0);
    gaddr base = *W(HEAP_BASE), end = base + HEAP_SIZE;
    while (at >= base && at < end) {
        uint32_t mark = *W(at), next = *W(at + 4);
        if (mark == HEAP_FREE) { *W(before + 4) = next; at = *W(before + 4); }
        else { before = next; at = next; }
    }
    os_signal_sema(c, (int32_t)*W(HEAP_SEMA), 1);
}

/* (row): a network menu row's start: its next step (+128), its text by number, colours and flags set,
   its colour bytes (but +40, +41, +46, +47) white. */
SFA_FUNC(088EB6E4, net_menu_row_start) {
    gaddr row = ARG(0);
    *B(row + 128) = (uint8_t)(*B(row + 128) + 1);
    *B(row + 54) = 0x12; *B(row + 88) = 2; *B(row + 55) = 7; *B(row + 56) = 0;
    *B(row + 137) = 0; *B(row + 136) = 0xFF;
    *W(row + 132) = MENU_ROW_TEXTS + *B(row + 92) * 12;
    *B(row + 93) = 0; *B(row + 3) = 0; *B(row + 89) = 1; *B(row + 138) = 1;
    static const uint8_t WHITE[] = { 51, 50, 49, 48, 45, 44, 43, 42, 39, 38, 37, 36 };
    for (unsigned i = 0; i < sizeof WHITE; i++) *B(row + WHITE[i]) = 0xFF;
    *W(row + 4) = 0; *W(row + 8) = 0;
    *B(row + 129) = 1;
}

/* ---- the session's members, records, message box and thread ---- */

#define SESSION_RECORDS        0x09523820u   /* +148, +228 its address, +232 its members */
#define PEER_LOCKED_LIST 0x09523720u /* +0 first, +8 its lock */
#define NET_THREAD_RECORD     0x09523740u   /* +0 the thread, +4 the result, +188 / +189 flags */
#define NET_THREAD_NAME 0x08A01308u
#define NET_THREAD_ENTRY 0x088DEA78u
#define MESSAGE_TITLE  0x08A013C8u

void f_088DD81C(Cpu *c);   /* (): 0x09523C20 cleared */
void f_088D5E7C(Cpu *c);   /* (): waiting for the host */
void f_088E3B8C(Cpu *c);   /* (shown): the message panel */
void f_088E4044(Cpu *c);   /* (kind, 8, -16): a text record */
void f_088E40D8(Cpu *c);   /* (text, ...): a text */
void f_0880A7B0(Cpu *c);   /* (n, x, y): a text from the list */

/* (): every released record taken off, 0x09523C20 cleared; under its lock +148 cleared down the peer
   list, then down the session's members and the session. */
SFA_FUNC(088DD8F4, net_records_release_all) {
    do { ARG(0) = *W(RELEASED_NEXT); ARG(1) = 0; f_088DD8AC(c); } while (RESULT != 0);
    f_088DD81C(c);
    gaddr lock = *W(PEER_LOCKED_LIST + 8);
    if (lock != 0) os_wait_sema(c, (int32_t)lock, 1, 0);
    for (gaddr p = *W(PEER_LOCKED_LIST); p != 0; p = *W(p)) *W(p + 148) = 0;
    if (*W(PEER_LOCKED_LIST + 8) != 0) os_signal_sema(c, (int32_t)*W(PEER_LOCKED_LIST + 8), 1);
    for (gaddr p = *W(SESSION_RECORDS + 232); p != 0; p = *W(p)) *W(p + 148) = 0;
    *W(SESSION_RECORDS + 148) = 0;
}

/* (count): *count down by one; the session for 0 and below (0 at exactly 0); while waiting for the host
   the member whose address is the host's (the session first, else down its members, the last if none);
   else the member count - 1 down its members (0 past the end). */
SFA_FUNC(088DD418, session_member_by_count) {
    gaddr count = ARG(0);
    int32_t n = (int32_t)*W(count);
    uint32_t member = 0;
    if (n <= 0) {
        if (n != 0) { member = SESSION_RECORDS; *W(count) = (uint32_t)(n - 1); }
        ARG(0) = (uint32_t)(n - 1);
        RETURN(member);
        return;
    }
    f_088D5E7C(c);
    int32_t k = (int32_t)*W(count) - 1;
    *W(count) = (uint32_t)k;
    if (RESULT != 0) {
        uint32_t host = *W(NET + 12);
        if (*W(SESSION_RECORDS + 228) == host) member = SESSION_RECORDS;
        else {
            member = *W(SESSION_RECORDS + 232);
            if (member != 0) while (*W(member + 228) != host && *W(member) != 0) member = *W(member);
        }
    } else {
        member = *W(SESSION_RECORDS + 232);
        while (k > 0 && member != 0) { k--; member = *W(member); }
    }
    ARG(0) = (uint32_t)k;
    RETURN(member);
}

/* (box): the network message box: its text record (kind +0 - 1, unless 0x100) made when first shown or
   missing; with +24 its two texts (the title at 96, 152; list text 0 at 144, 152 in colour 8) made when
   first shown or missing; then the panel shown by +4, and +25 set. */
SFA_FUNC(088E3CD8, net_message_box) {
    gaddr box = ARG(0);
    if (S8(box + 25) == 0 || *W(box + 8) == 0) {
        uint32_t kind = *W(box);
        if (kind != 0x100) { ARG(0) = (kind - 1) & 0xFF; ARG(1) = 8; ARG(2) = 0xFFFFFFF0u; f_088E4044(c); *W(box + 8) = RESULT; }
    }
    if (S8(box + 24) != 0 && (S8(box + 25) == 0 || *W(box + 12) == 0)) {
        ARG(0) = MESSAGE_TITLE; ARG(1) = 1; ARG(2) = 0x60; ARG(3) = 0x98; ARG(4) = 0xB; f_088E40D8(c);
        *W(box + 12) = RESULT;
        ARG(0) = 0; ARG(1) = 0x90; ARG(2) = 0x98; f_0880A7B0(c);
        *W(box + 16) = RESULT;
        if (RESULT != 0) *B(RESULT + 3) = 8;
    }
    ARG(0) = *W(box + 4) != 0;
    f_088E3B8C(c);
    *B(box + 25) = 1;
}

/* (): the network thread made and started once; 0 then, or when already running. If either fails:
   the result kept when none is, the thread's info freed and the thread deleted, its handle -1, the
   started flag cleared, the result given. */
SFA_FUNC(088DECF4, net_thread_start) {
    gaddr t = NET_THREAD_RECORD;
    if (*B(t + 189) != 0) { RETURN(0); return; }
    *B(t + 189) = 1;
    int32_t r = os_create_thread(c, NET_THREAD_NAME, NET_THREAD_ENTRY, 0x40, 0x2000, 0, 0);
    int failed = r < 0;
    if (!failed) {
        *W(t) = (uint32_t)r;
        *B(t + 188) = 1;
        r = os_start_thread(c, r, 0, 0);
        if (r < 0) { failed = 1; os_delete_thread(c, (int32_t)*W(t)); }
    }
    if (!failed) { RETURN(0); return; }
    if (*W(t + 4) == 0) *W(t + 4) = (uint32_t)r;
    if ((int32_t)*W(t) >= 0) {
        ARG(0) = *W(t); hle_sceNetFreeThreadinfo(c);
        os_delete_thread(c, (int32_t)*W(t));
    }
    *W(t) = 0xFFFFFFFFu;
    *B(t + 189) = 0;
    RETURN((uint32_t)r);
}

/* ---- the members advanced, and the network thread's loop ---- */

#define NET_STATE_ST   0x09523920u   /* +24, +30, +33, +36, +37, +42, +48 */
#define MEMBER_COUNT_AT 0xD4         /* u16 */
#define ADHOC_STOPPED  0x80410B08u

void f_088DD3DC(Cpu *c);   /* (): the session's member count */
void f_088DF0B8(Cpu *c);   /* (thread): matching ended */
void f_088DF400(Cpu *c);   /* (thread): ad hoc closed */
void f_088DF46C(Cpu *c);   /* (thread): its flags taken */

/* (record, value): when the session is up, every member at count 1 moved to 2 with its counts cleared
   (and the state's +30 / +33 / +42); then +36 = value, +33 / +37 / +30 cleared, +24 the record's +64.
   The member count lives on the stack. */
SFA_FUNC(088E348C, net_members_advance) {
    gaddr record = ARG(0);
    int32_t value = (int8_t)ARG(1);
    if (S8(NET_STATE_ST + 48) == 0) return;
    frame_alloc(c, 0x30);
    gaddr count = frame_at(c, 16);
    f_088DD3DC(c);
    *W(count) = RESULT;
    for (;;) {
        ARG(0) = count; f_088DD418(c);
        if (RESULT == 0) break;
        gaddr m = RESULT + MEMBER_COUNT_AT;
        if (*H(m) != 1) continue;
        *H(m) = 2; *H(m + 2) = 0; *H(m + 6) = 0; *H(m + 4) = 0;
        *H(NET_STATE_ST + 30) = 0; *B(NET_STATE_ST + 33) = 0; *B(NET_STATE_ST + 42) = 0;
    }
    *B(NET_STATE_ST + 36) = (uint8_t)value;
    *B(NET_STATE_ST + 33) = 0; *B(NET_STATE_ST + 37) = 0;
    *H(NET_STATE_ST + 30) = 0;
    *H(NET_STATE_ST + 24) = (uint16_t)S16(record + 64);
    frame_free(c, 0x30);
}

/* (): the network thread's loop: matching ended; while +190, ad hoc closed (stopping on 0x80410B08)
   and its flags waited for in 1 s steps; again while the ad hoc control state isn't 0 (+190 set). +20
   cleared; gives the last result. It waits, so the frame and the caller's return address stay. */
SFA_FUNC(088DE924, net_thread_loop) {
    gaddr t = NET_THREAD_RECORD;
    uint32_t back = return_address(c);
    frame_alloc(c, 0x30);
    gaddr state = frame_at(c, 16);
    uint32_t result = 0;
    for (;;) {
        ARG(0) = t; f_088DF0B8(c);
        if (*B(t + 190) != 0) {
            *W(t + 20) = 3;
            ARG(0) = t; f_088DF400(c);
            result = RESULT;
            if ((int32_t)result < 0 && result == ADHOC_STOPPED) { *B(t + 190) = 0; break; }
            *W(t + 20) = 3;
            for (;;) {
                ARG(0) = t; f_088DF46C(c);
                result = RESULT;
                if (result != 0) break;
                os_delay_thread(c, 1000000);
            }
        }
        os_net_adhocctl_get_state(c, state);
        if (*W(state) == 0) { *B(t + 190) = 0; break; }
        if (*B(t + 190) == 0) *B(t + 190) = 1;
    }
    *W(t + 20) = 0;
    RETURN(result);
    frame_free(c, 0x30);
    set_return_address(c, back);
}

/* ---- the network thread's starts, entries and name, and the heap's allocation ---- */

#define ROOM_THREAD_NAME  0x08A012F0u
#define HOST_THREAD_NAME  0x08A0131Cu
#define T_RESULT       4             /* u32: the first failure */
#define T_VALUE        24            /* u32 */
#define T_RUNNING      188           /* u8 */
#define T_ADHOCCTL_HANDLER 12        /* s32: -1 for none */
#define T_ADHOCCTL_ON  193
#define T_ADHOC_ON     192
#define T_NET_ON       191

void f_088DE3D4(Cpu *c);   /* (value, out): its hex digit */
void f_088DF288(Cpu *c);   /* (thread, name): its record named */
void f_088DEA18(Cpu *c);   /* (): the network thread's entry */

/* (out, mac): an 8-character name from a MAC address: the sum of its first three bytes in two hex
   digits, then bytes 3 - 5 in two each. The digits pass through the stack, as the PSP code keeps them. */
SFA_FUNC(088DF2F4, name_from_mac) {
    gaddr out = ARG(0), mac = ARG(1);
    frame_alloc(c, 0x40);
    gaddr high = frame_at(c, 0x10), low = frame_at(c, 0x11);
    ARG(0) = out; ARG(1) = 0; ARG(2) = 8; f_089F3470(c);
    for (int i = 2; i < 6; i++) {
        uint32_t v = i == 2 ? (*B(mac) + *B(mac + 1) + *B(mac + 2)) & 0xFF : *B(mac + i);
        ARG(0) = v >> 4; ARG(1) = high; f_088DE3D4(c);
        ARG(0) = v & 0xF; ARG(1) = low; f_088DE3D4(c);
        *B(out) = *B(high);
        *B(out + 1) = *B(low);
        out += 2;
    }
    frame_free(c, 0x40);
}

/* (name, value): a network thread made (priority 0x40, a 0x2000 stack) and started: its value kept,
   its record named when a name is given, marked running; 0 then. If either fails: the first failure
   kept, the thread's info freed and the thread deleted, its handle -1, its value cleared; the result. */
static void thread_start_with(Cpu *c, uint32_t thread_name, uint32_t entry) {
    gaddr t = NET_THREAD_RECORD, name = ARG(0), value = ARG(1);
    int32_t r = os_create_thread(c, thread_name, entry, 0x40, 0x2000, 0, 0);
    if (r >= 0) {
        *W(t) = (uint32_t)r;
        *W(t + T_VALUE) = value;
        if (name != 0) { ARG(0) = t; ARG(1) = name; f_088DF288(c); }
        *B(t + T_RUNNING) = 1;
        r = os_start_thread(c, (int32_t)*W(t), 0, 0);
        if (r >= 0) { RETURN(0); return; }
    }
    if (*W(t + T_RESULT) == 0) *W(t + T_RESULT) = (uint32_t)r;
    if ((int32_t)*W(t) >= 0) {
        ARG(0) = *W(t); hle_sceNetFreeThreadinfo(c);
        os_delete_thread(c, (int32_t)*W(t));
    }
    *W(t) = 0xFFFFFFFFu;
    *W(t + T_VALUE) = 0;
    RETURN((uint32_t)r);
}

/* (name, value): the thread that runs the link (link_up_thread) started, to join a room. */
SFA_FUNC(088DEB60, room_thread_start) { thread_start_with(c, ROOM_THREAD_NAME, 0x088DFC34u); }
/* (name, value): the thread that runs link_up_entry started, to host. */
SFA_FUNC(088DEEC4, host_thread_start) { thread_start_with(c, HOST_THREAD_NAME, 0x088DEAC4u); }

/* (): the network thread's entry: its loop; then its ad hoc control handler removed, and ad hoc
   control, ad hoc and the network ended. */
SFA_FUNC(088DEA18, net_thread_entry) {
    gaddr t = NET_THREAD_RECORD;
    f_088DE924(c);
    if ((int32_t)*W(t + T_ADHOCCTL_HANDLER) >= 0) {
        os_net_adhocctl_del_handler(c, (int32_t)*W(t + T_ADHOCCTL_HANDLER));
        *W(t + T_ADHOCCTL_HANDLER) = 0xFFFFFFFFu;
    }
    os_net_adhocctl_term(c);
    *B(t + T_ADHOCCTL_ON) = 0;
    os_net_adhoc_term(c);
    *B(t + T_ADHOC_ON) = 0;
    os_net_term(c);
    *B(t + T_NET_ON) = 0;
}

/* (): the network thread's outer entry: marked running while net_thread_entry runs, its result cleared,
   then its info freed and the thread ended. */
SFA_FUNC(088DEA78, net_thread_main) {
    gaddr t = NET_THREAD_RECORD;
    *B(t + T_RUNNING) = 1;
    f_088DEA18(c);
    *W(t + T_RESULT) = 0;
    *B(t + T_RUNNING) = 0;
    os_net_free_threadinfo(c, os_get_thread_id(c));
    os_exit_thread(c, 0);
}

/* (size): under the heap's lock, the first run of free blocks (merged as it goes) that holds size + 8
   (rounded to 4) taken: marked in use, split when more than 8 bytes are left. Gives its data (block +
   8), or 0. */
SFA_FUNC(088DC18C, heap_alloc) {
    uint32_t need = ARG(0) + 8;
    if (need & 3) need = (need & ~3u) + 4;
    gaddr at = *W(HEAP_BASE), run = at, got = 0;
    os_wait_sema(c, (int32_t)*W(HEAP_SEMA), 1, 0);
    gaddr base = *W(HEAP_BASE), end = base + HEAP_SIZE;
    while (at >= base && at < end) {
        uint32_t mark = *W(at), next = *W(at + 4);
        if (mark != HEAP_FREE) { run = next; at = next; continue; }
        if (run != at) { *W(run + 4) = next; at = run; next = *W(at + 4); }
        if (next - at < need) { at = next; continue; }
        gaddr rest = run + need;
        if (rest + 8 < next) { *W(rest) = HEAP_FREE; *W(rest + 4) = *W(at + 4); }
        else rest = next;
        *W(run) = HEAP_FREE + 1;
        *W(run + 4) = rest;
        got = run + 8;
        break;
    }
    os_signal_sema(c, (int32_t)*W(HEAP_SEMA), 1);
    RETURN(got);
}

/* ---- the scan's results, and an item added to a record's list ---- */

#define R_FLAGS        16            /* u32: bit 0 a result waits, bit 3 the scan is done */
#define R_STAGE        20
#define R_SCAN         184           /* the scan's results, from the heap */
#define R_LIST         0x10

void f_088DC18C(Cpu *c);   /* (size): heap_alloc */
void f_088E066C(Cpu *c);   /* (list, item): appended */

/* (record): stage 5; when the scan is done, stage 6 and its results read afresh into a block from the
   heap (the length on the stack), 1 then or a failed read's result; a waiting result is given and
   cleared; else 0. */
SFA_FUNC(088DF5B4, net_scan_results) {
    gaddr r = ARG(0);
    frame_alloc(c, 0x20);
    gaddr length = frame_at(c, 16);
    *W(length) = 0;
    *W(r + R_STAGE) = 5;
    uint32_t result = 0;
    if (*W(r + R_FLAGS) & 8) {
        *W(r + R_FLAGS) &= ~8u;
        *W(r + R_STAGE) = 6;
        if (*W(r + R_SCAN) != 0) { unmark(c, *W(r + R_SCAN)); *W(r + R_SCAN) = 0; }
        int32_t e = os_net_adhocctl_get_scan_info(c, length, 0);
        if (e < 0) { RETURN((uint32_t)e); frame_free(c, 0x20); return; }
        result = 1;
        if ((int32_t)*W(length) > 0) {
            ARG(0) = *W(length); f_088DC18C(c);
            gaddr block = RESULT;
            *W(r + R_SCAN) = block;
            if (block != 0) {
                e = os_net_adhocctl_get_scan_info(c, length, block);
                if (e < 0) { RETURN((uint32_t)e); frame_free(c, 0x20); return; }
                *W(length) = 0;
            }
        }
    }
    if (*W(r + R_FLAGS) & 1) { *W(r + R_FLAGS) &= ~1u; result = *W(r + 4); }
    RETURN(result);
    frame_free(c, 0x20);
}

/* (record, from, kind, value): a 16-byte item (+12 = *from, +4 value, +8 kind) from the heap added to the
   record's list under the network lock; the append's result, or LIST_EMPTY without memory. */
SFA_FUNC(088E0CC8, net_record_add) {
    gaddr rec = ARG(0), from = ARG(1);
    uint32_t kind = ARG(2) & 0xFF, value = ARG(3);
    ARG(0) = 0x10; f_088DC18C(c);
    gaddr item = RESULT;
    if (item == 0) { RETURN(LIST_EMPTY); return; }
    ARG(0) = item; ARG(1) = 0; ARG(2) = 0x10; f_089F3470(c);
    *W(item + 12) = *W(from);
    *W(item + 4) = value;
    *B(item + 8) = (uint8_t)kind;
    net_lock(c);
    ARG(0) = rec + R_LIST; ARG(1) = item; f_088E066C(c);
    uint32_t result = RESULT;
    net_unlock(c);
    RETURN(result);
}

/* ---- ad hoc matching started by mode ---- */

#define T_MATCHING     8             /* the thread record's +8: the matching's id */
#define MATCHING_PORT  0x22B

void f_088D595C(Cpu *c);   /* (): the peers the network state allows */

/* (mode, option, option length): ad hoc matching for modes 1 - 3 (else -1): initialised, made (port
   0x22B, a 0x800 buffer, a 5 s hello, a 10 s ping, 3 tries every 0.5 s, the mode's handler), its id
   kept, and started with the option. A failing step's result. Its arguments past the registers go on
   a stack frame of its own. */
SFA_FUNC(088DE734, net_matching_start) {
    static const uint32_t HANDLERS[3] = { 0x088DE664u, 0x088DE680u, 0x088DE69Cu };
    int32_t mode = (int32_t)ARG(0);
    uint32_t option = ARG(1), option_length = ARG(2);
    if (mode < 1 || mode > 3) { RETURN(0xFFFFFFFFu); return; }
    int32_t r = os_net_adhoc_matching_init(c, 0x8000);
    if (r >= 0) {
        f_088D595C(c);
        r = os_net_adhoc_matching_create(c, mode, (int32_t)RESULT, MATCHING_PORT, 0x800, 5000000, 10000000, 3, 500000,
                                         HANDLERS[mode - 1]);
        if (r >= 0) {
            *W(NET_THREAD_RECORD + T_MATCHING) = (uint32_t)r;
            r = os_net_adhoc_matching_start(c, r, 0x10, 0x2000, 0x10, 0, (int32_t)option_length, option);
        }
    }
    RETURN((uint32_t)r);
}

void f_088DF0B8(Cpu *c);   /* (thread record): matching ended */

/* (thread record, data): ad hoc matching in the record's mode (+24) with the data's +0x88 (4 bytes),
   then the ad hoc control parameters read into +0x1C; on a failure the matching ended. The result. */
SFA_FUNC(088DF10C, net_matching_for_record) {
    gaddr t = ARG(0);
    ARG(0) = *W(t + T_VALUE); ARG(1) = ARG(1) + 0x88; ARG(2) = 4;
    f_088DE734(c);
    int32_t r = (int32_t)RESULT;
    if (r >= 0) r = os_net_adhocctl_get_parameter(c, t + 0x1C);
    if (r < 0) { ARG(0) = t; f_088DF0B8(c); }
    RETURN((uint32_t)r);
}

/* (n, out): n as a hexadecimal digit's character. */
SFA_FUNC(088DE3D4, hex_digit) {
    int32_t n = (int32_t)ARG(0);
    *B(ARG(1)) = (uint8_t)(n < 10 ? n + 0x30 : n + 0x37);
}

/* (): the session's 0xF4 bytes cleared. */
SFA_FUNC(088DBF14, session_clear) {
    CALL3(f_089F3470, SESSION_RECORDS, 0, 0xF4);
}

/* (n): the n-th entry of the session's list (+232, linked by +0), or 0. */
SFA_FUNC(088DD1AC, session_list_nth) {
    int32_t n = (int32_t)ARG(0);
    uint32_t e = *W(SESSION_RECORDS + 232);
    while (n > 0 && e != 0) { n--; e = *W(e); }
    RETURN(e);
}

/* (list, item): the item added at the end of a list (+0 first, +4 last, +8 count); returns the count. */
SFA_FUNC(088E066C, list_append) {
    gaddr l = ARG(0);
    uint32_t item = ARG(1), first = *W(l), last = *W(l + 4);
    if (first == 0) *W(l) = item;
    if (last != 0) *W(last) = item;
    uint32_t n = *W(l + 8) + 1;
    *W(l + 4) = item;
    *W(l + 8) = n;
    RETURN(n);
}

/* (bytes, n): the session's checksum: 0xA0E7949F plus each byte + 1. */
SFA_FUNC(088DC054, session_checksum) {
    gaddr p = ARG(0);
    int32_t n = (int32_t)ARG(1);
    uint32_t sum = 0xA0E7949Fu;
    for (; n > 0; n--, p++) sum += (uint32_t)*B(p) + 1;
    RETURN(sum);
}

/* (flag): with a session record at 0x09523960, its +24 = whether flag (a byte) is set. */
SFA_FUNC(088E3F98, session_flag_24) {
    gaddr s = NET_RECORD;
    if (*W(s) != 0) *B(s + 24) = (int8_t)ARG(0) != 0;
}

/* (): 1 unless the session state's +48 is set and its +46 is under 2. */
SFA_FUNC(088E376C, session_state_ok) {
    gaddr s = NET_STATE_ST;
    if (S8(s + 48) == 0) { RETURN(1); return; }
    RETURN(!(S8(s + 46) < 2));
}

/* (): the answers needed = NET +265 + 4, asked again at 2, the beat every NET +266 frames. */
SFA_FUNC(088E32BC, session_bytes_08A3EB96) {
    gaddr s = NET;
    *B(ANSWERS_NEEDED) = (uint8_t)(S8(s + 265) + 4);
    *B(ANSWERS_AGAIN) = 2;
    *B(LINK_BEAT_EVERY) = (uint8_t)S8(s + 266);
}

void f_088E0698(Cpu *c);
void f_0880A6CC(Cpu *c);   /* (text, font, x, y, colour): a text */

/* (list): its first item taken off (the second, +0, follows; the last, +4, too if it was the one
   taken), the count +8 one less; answers the item, or 0 when the list is empty. */
SFA_FUNC(088E0698, list_take_first) {
    gaddr l = ARG(0);
    uint32_t n = *W(l + 8);
    if (n == 0) { RETURN(0); return; }
    gaddr item = *W(l);
    uint32_t next = *W(item);
    *W(l) = next;
    if (*W(l + 4) == item) *W(l + 4) = *W(item);
    *W(l + 8) = n - 1;
    RETURN(item);
}

/* (n): the session's place +228 moved by n: 0 past its end (+236), the end when below 0. */
SFA_FUNC(088DD164, session_place_after) {
    int32_t v = (int32_t)(*W(SESSION_RECORDS + 228) + ARG(0)), end = (int32_t)*W(SESSION_RECORDS + 236);
    if (end < v) { RETURN(0); return; }
    RETURN(v < 0 ? end : v);
}

/* (): 1 while this side waits for the host's choice, else the session's end (+236). */
SFA_FUNC(088DD3DC, session_end_unless_waiting) {
    f_088D5E7C(c);
    if (RESULT == 0) RETURN(*W(SESSION_RECORDS + 236));
}

/* (): 3 when the session is in state 2 or 3 (NET +42) with +44 = 1, else 8. */
SFA_FUNC(088D591C, net_state_3_or_8) {
    uint32_t state = *B(NET + 42);
    RETURN((state == 3 || state == 2) && *B(NET + 44) == 1 ? 3 : 8);
}

/* (record): a scan for ad-hoc groups started; the record's +20 = 5 unless it failed. Answers the scan's
   result. */
SFA_FUNC(088DF574, net_scan) {
    gaddr r = ARG(0);
    int32_t result = os_net_adhocctl_scan(c);
    if (result >= 0) *W(r + 20) = 5;
}

/* (buffer): this PSP's MAC address at +0 and its nickname (system parameter 1, up to 0x80 bytes) at +8. */
SFA_FUNC(088DE8F0, net_my_address_and_name) {
    gaddr buf = ARG(0);
    os_net_get_local_ether_addr(c, buf);
    os_utility_get_system_param_string(c, 1, buf + 8, 0x80);
}

/* (text, kind, x, y, colour): a text request (game_text) with +3 = 8. */
SFA_FUNC(088E40D8, game_text_8) {
    ARG(1) = ARG(1) & 0xFF;
    ARG(2) = (uint32_t)(int32_t)(int16_t)ARG(2);
    ARG(3) = (uint32_t)(int32_t)(int16_t)ARG(3);
    c->r[8] = c->r[8] & 0xFF;
    f_0880A6CC(c);
    if (RESULT != 0) *B(RESULT + 3) = 8;
}

/* ---- the peer list's lock, the ad hoc link's flags and calls, session members, the result numbers ---- */

#define PEERS_SEMA_NAME 0x08A012C8u
#define RESULT_PAIRS   0x08A3EBD8u   /* eleven (error, number) pairs */

void f_088E3604(Cpu *c);   /* (): the session is down */
void f_088D7F18(Cpu *c);   /* (): the session's failure */
void f_0880AA74(Cpu *c);   /* (): the fade out started */
void f_08821368(Cpu *c);   /* (): a random number */
void f_089F33E4(Cpu *c);   /* (a, b, n): memcmp */

/* (): the peer list's 20 bytes cleared and its lock made. */
SFA_FUNC(088DC3D4, adhoc_init_sema) {
    ARG(0) = PEERS; ARG(1) = 0; ARG(2) = 0x14;
    f_089F3470(c);
    int32_t id = os_create_sema(c, PEERS_SEMA_NAME, 0, 1, 1, 0);
    if (id >= 0) *W(PEERS + 8) = (uint32_t)id;
}

/* (): 0x10 unless the session's +44 is 1; then 3 in states 2 / 3 (NET +42), else 8. */
SFA_FUNC(088D595C, net_state_3_8_or_10) {
    if (*B(NET + 44) != 1) { RETURN(0x10); return; }
    uint32_t state = *B(NET + 42);
    RETURN(state == 3 || state == 2 ? 3 : 8);
}

/* (): the link's data (+4) once its flag bit 0 (+16) is up, taking the bit down; 0 in states 1, 3, 5
   (+20) or without the flag. */
SFA_FUNC(088DF068, adhoc_take_data) {
    uint32_t state = *W(NET_THREAD_RECORD + 20);
    if (state == 1 || state == 3 || state == 5) { RETURN(0); return; }
    uint32_t flags = *W(NET_THREAD_RECORD + 16);
    if (!(flags & 1)) { RETURN(0); return; }
    RETURN(*W(NET_THREAD_RECORD + 4));
    *W(NET_THREAD_RECORD + 16) = flags & ~1u;
}

/* (link): state 3 (+20); a flag bit 2 (+16) taken down gives state 4 and 1; a bit 0 taken down gives
   the link's data (+4). 0 when neither. */
SFA_FUNC(088DF46C, adhoc_take_flags) {
    gaddr l = ARG(0);
    uint32_t flags = *W(l + 16);
    *W(l + 20) = 3;
    RETURN(0);
    if (flags & 4) {
        flags &= ~4u;
        *W(l + 16) = flags;
        *W(l + 20) = 4;
        RETURN(1);
    }
    if (flags & 1) {
        flags &= ~1u;
        RETURN(*W(l + 4));
        *W(l + 16) = flags;
    }
}

/* (link): an ad-hoc group connected (named at +0xB0); +20 = 1 unless it failed. */
SFA_FUNC(088DF4BC, adhoc_connect) {
    gaddr l = ARG(0);
    int32_t r = os_net_adhocctl_connect(c, l + 0xB0);
    if (r >= 0) *W(l + 20) = 1;
}

/* (link): its matching (+8) stopped and deleted if there is one, the matching library ended, +8 = -1. */
SFA_FUNC(088DF0B8, adhoc_matching_end) {
    gaddr l = ARG(0);
    int32_t id = (int32_t)*W(l + 8);
    if (id > 0) {
        os_net_adhoc_matching_stop(c, id);
        os_net_adhoc_matching_delete(c, (int32_t)*W(l + 8));
        *W(l + 8) = 0xFFFFFFFFu;
    }
    os_net_adhoc_matching_term(c);
    *W(l + 8) = 0xFFFFFFFFu;
}

/* (object): while the session is up, the next step (+4), starting the fade out first unless the session
   failed. */
SFA_FUNC(088E9CE8, step_while_session_up) {
    gaddr o = ARG(0);
    f_088E3604(c);
    if (RESULT != 0) {
        f_088D7F18(c);
        if (RESULT == 0) f_0880AA74(c);
        *H(o + 4) = (uint16_t)(*H(o + 4) + 1);
    }
}

/* (id): the session member with this id (+228; the first is the session itself, then its list +232),
   as the address of its record (+4); the list's last when none has it, 0 when the list is empty. */
SFA_FUNC(088DD23C, session_member) {
    gaddr p = SESSION_RECORDS;
    if (*W(SESSION_RECORDS + 228) != ARG(0)) {
        p = *W(SESSION_RECORDS + 232);
        while (p != 0 && *W(p + 228) != ARG(0)) {
            gaddr next = *W(p);
            if (next == 0) break;
            p = next;
        }
    }
    RETURN(p != 0 ? p + 4 : 0);
}

#define RANDOM_14      0x08A3EAADu   /* fourteen bytes */

/* (object): +0, +98 and +100 one of the fourteen bytes, at random. */
SFA_FUNC(088D63E8, random_of_14) {
    gaddr o = ARG(0);
    f_08821368(c);
    uint32_t r = RESULT;
    c->lo = r / 14; c->hi = r % 14;   /* as the PSP code divides */
    uint16_t v = *B(RANDOM_14 + c->hi);
    *H(o) = v; *H(o + 98) = v; *H(o + 100) = v;
}

/* (record): +0 counts to 100: at 100 +20 = REC_RESTART and +24 cleared, else +8 cleared, +34 = 1 and +24
   one more; +0, +2 and +47 cleared either way. */
SFA_FUNC(088D6E1C, count_to_100) {
    gaddr r = ARG(0);
    if (*H(r) == 100) {
        *W(r + 20) = REC_RESTART;
        *H(r + 24) = 0;
    } else {
        *W(r + 8) = 0;
        *B(r + 34) = 1;
        *H(r + 24) = (uint16_t)(*H(r + 24) + 1);
    }
    *H(r + 2) = 0; *H(r) = 0; *B(r + 47) = 0;
}

/* The session member with this id (+228): the session itself, then its list (+232); the list's last
   when none has it, 0 when the list is empty (as 0x088DD23C). */
static gaddr session_find(Cpu *c, uint32_t id) {
    gaddr p = SESSION_RECORDS;
    if (*W(SESSION_RECORDS + 228) != id) {
        p = *W(SESSION_RECORDS + 232);
        while (p != 0 && *W(p + 228) != id) {
            gaddr next = *W(p);
            if (next == 0) break;
            p = next;
        }
    }
    return p;
}

/* (id): that member's +0x98 / +0xAC. */
SFA_FUNC(088DD2A8, session_member_98) { gaddr p = session_find(c, ARG(0)); RETURN(p != 0 ? p + 0x98 : 0); }
SFA_FUNC(088DD314, session_member_AC) { gaddr p = session_find(c, ARG(0)); RETURN(p != 0 ? p + 0xAC : 0); }

/* (address): the first of the session's list (+232) whose six bytes at +4 are this address; 0 if none. */
SFA_FUNC(088DCE0C, session_member_by_address) {
    gaddr key = ARG(0);
    gaddr p = *W(SESSION_RECORDS + 232);
    while (p != 0) {
        ARG(0) = key; ARG(1) = p + 4; ARG(2) = 6;
        f_089F33E4(c);
        if (RESULT == 0) break;
        p = *W(p);
    }
    RETURN(p);
}

/* (record): +20, +24, +25 cleared, +0 - +10 = 0 - 5, the three 60-byte rows from +28 cleared. */
SFA_FUNC(088D6440, record_clear_rows) {
    gaddr r = ARG(0);
    *H(r + 20) = 0; *B(r + 25) = 0; *B(r + 24) = 0;
    for (uint32_t i = 0; i < 6; i++) *H(r + i * 2) = (uint16_t)i;
    for (uint32_t k = 0; k < 3; k++)
        for (uint32_t i = 0; i < 0x3C; i++) *B(r + 0x1C + k * 0x3C + i) = 0;
}

/* (data): under the heap's lock, its block (8 before it) marked free if it was in use. */
SFA_FUNC(088DC2C4, unmark_under_lock) {
    gaddr p = ARG(0) - 8;
    os_wait_sema(c, (int32_t)*W(HEAP_SEMA), 1, 0);
    if (*W(p) == HEAP_FREE + 1) *W(p) = HEAP_FREE;
    os_signal_sema(c, (int32_t)*W(HEAP_SEMA), 1);
}

/* (code): the game's number for a result: n + 1 for 0 and up; for an error the one paired with it in
   the eleven result pairs (+ 1), else 0x12 for the 0x8041xxxx errors and 1 for the rest. */
SFA_FUNC(088E3B28, result_number) {
    uint32_t code = ARG(0);
    if ((int32_t)code >= 0) { RETURN(code + 1); return; }
    for (gaddr p = RESULT_PAIRS + 10 * 8; p >= RESULT_PAIRS; p -= 8)
        if (*W(p) == code) { RETURN(*W(p + 4) + 1); return; }
    RETURN((code & 0xFFFF0000u) == 0x80410000u ? 0x12 : 1);
}

/* ---- the ad hoc link closed, its events, parameters and threads ended; text records ---- */

#define TEXT_KINDS     0x092DF930u   /* four 20-byte text records */
#define TEXT_KIND_ROWS 0x08A05834u   /* +20: the strings, 128 bytes a kind */

void f_088DC2C4(Cpu *c);   /* unmark_under_lock */
void f_088E3B28(Cpu *c);   /* result_number */
void f_08821368(Cpu *c);   /* game_random */
void f_0880A740(Cpu *c);   /* text_record_take */
void f_088DD3DC(Cpu *c);   /* session_end_unless_waiting */
void f_089F33E4(Cpu *c);   /* game_memcmp */

/* (link): its marked data (+184) unmarked, its matching (+8) stopped, deleted and ended if there is
   one, and the ad-hoc group left. */
SFA_FUNC(088DF400, adhoc_close) {
    gaddr l = ARG(0);
    if (*W(l + 184) != 0) {
        ARG(0) = *W(l + 184);
        f_088DC2C4(c);
        *W(l + 184) = 0;
    }
    int32_t id = (int32_t)*W(l + 8);
    if (id >= 0) {
        os_net_adhoc_matching_stop(c, id);
        os_net_adhoc_matching_delete(c, (int32_t)*W(l + 8));
        os_net_adhoc_matching_term(c);
        *W(l + 8) = 0xFFFFFFFFu;
    }
    os_net_adhocctl_disconnect(c);
}

/* (code): the network step's first result kept: +0 its number (result_number), +4 the code if an
   error, +8 - +16, +22, +24, +25 cleared. Later ones are left while +4 is set. */
SFA_FUNC(088E3ED8, net_keep_result) {
    uint32_t code = ARG(0);
    if (*W(NET_STEP + 4) == 0) {
        *B(NET_STEP + 22) = 0;
        ARG(0) = code;
        f_088E3B28(c);
        *W(NET_STEP) = RESULT;
        *W(NET_STEP + 4) = (int32_t)code >= 0 ? 0 : code;
        *B(NET_STEP + 24) = 0;
        *W(NET_STEP + 8) = 0; *W(NET_STEP + 12) = 0; *W(NET_STEP + 16) = 0;
        *B(NET_STEP + 25) = 0;
    }
}

/* (link): state 1 (+20); a flag bit 1 (+16) taken down reads the group's parameters into +0x1C (its
   error answered if that fails, else 1); a bit 0 taken down gives the link's data (+4). 0 when neither. */
SFA_FUNC(088DF500, adhoc_take_parameters) {
    gaddr l = ARG(0);
    uint32_t flags = *W(l + 16);
    *W(l + 20) = 1;
    RETURN(0);
    if (flags & 2) {
        *W(l + 16) = flags & ~2u;
        if (os_net_adhocctl_get_parameter(c, l + 0x1C) < 0) return;
        RETURN(1);
        flags = *W(l + 16);
    }
    if (flags & 1) {
        RETURN(*W(l + 4));
        *W(l + 16) = flags & ~1u;
    }
}

/* (object): eight random bytes at +14 - +21, each one of the fourteen at random. */
SFA_FUNC(088D605C, random_eight_of_14) {
    gaddr o = ARG(0);
    for (uint32_t i = 0; i < 8; i++) {
        f_08821368(c);
        c->lo = RESULT / 14; c->hi = RESULT % 14;
        *B(o + 14 + i) = *B(RANDOM_14 + c->hi);
    }
}

/* (what, data): the ad-hoc link's event flags (+16): 0 the data arrived (+4 = data, bit 0); 1 joined
   (bit 1, +190 = 1); 2 left (bit 2, +190 cleared); 3 bit 3. */
SFA_FUNC(088DE6B8, adhoc_event) {
    uint32_t what = ARG(0);
    gaddr t = NET_THREAD_RECORD;
    if (what == 0) *W(t + 4) = ARG(1);
    if (what == 1) *B(t + 190) = 1;
    if (what == 2) *B(t + 190) = 0;
    if (what <= 3) *W(t + 16) |= 1u << what;
}

/* (): 1 while the link is busy (+188); else its thread (+0) waited for, ended and deleted (+0 = -1), and
   its data (+4) answered. */
SFA_FUNC(088DEC74, adhoc_end_thread) {
    if (*B(NET_THREAD_RECORD + 188) != 0) RETURN(1);
    else {
        if ((int32_t)*W(NET_THREAD_RECORD) >= 0) {
            os_net_free_threadinfo(c, (int32_t)*W(NET_THREAD_RECORD));
            os_wait_thread_end(c, (int32_t)*W(NET_THREAD_RECORD), 0);
            os_terminate_thread(c, (int32_t)*W(NET_THREAD_RECORD));
            os_delete_thread(c, (int32_t)*W(NET_THREAD_RECORD));
            *W(NET_THREAD_RECORD) = 0xFFFFFFFFu;
        }
        RETURN(*W(NET_THREAD_RECORD + 4));
    }
}

/* (target): the matching (+8) asked to pair with the target (its MAC at +0, 4 bytes from +0x88): +140 = 2
   when it was sent (or already pending, 0x80410810); else the link's first error kept (+4). */
SFA_FUNC(088DF188, adhoc_select_target) {
    gaddr t = ARG(0);
    int32_t r = os_net_adhoc_matching_select_target(c, (int32_t)*W(NET_THREAD_RECORD + 8), t, 4, t + 0x88);
    if (r >= 0 || (uint32_t)r == 0x80410810u) *W(t + 140) = 2;
    else if (*W(NET_THREAD_RECORD + 4) == 0) *W(NET_THREAD_RECORD + 4) = (uint32_t)r;
}

/* (): 1 unless the session's choice is on (+48) and its members' bytes +39 + n (n from the session's
   end down to 1) and +38 are not all the same as +39. */
SFA_FUNC(088E36EC, session_all_agree) {
    int ok = 1;
    if (S8(NET_STATE_ST + 48) != 0) {
        f_088DD3DC(c);
        int32_t n = (int32_t)RESULT;
        int8_t first = S8(NET_STATE_ST + 39);
        for (; n > 0; n--)
            if (S8(NET_STATE_ST + (uint32_t)n + 39) != first) { ok = 0; break; }
        if (ok && S8(NET_STATE_ST + 38) != first) ok = 0;
    }
    RETURN(ok);
}

/* (box, x, y, byte, kind): a text record (text_record_take) for an open box (+13 set, +14 clear) with its
   word the box's +4 rounded up past 32 bytes; the box's +12 = 4. */
SFA_FUNC(088DDAEC, box_text_record) {
    gaddr box = ARG(0);
    int16_t x = (int16_t)ARG(1), y = (int16_t)ARG(2);
    uint32_t byte = ARG(3) & 0xFF, kind = c->r[8] & 0xFF;
    if (box == 0 || S8(box + 13) == 0 || S8(box + 14) != 0) return;
    *B(box + 12) = 4;
    ARG(0) = kind; ARG(1) = (uint32_t)(int32_t)x; ARG(2) = (uint32_t)(int32_t)y;
    ARG(3) = (*W(box + 4) & 0xFFFFFFE0u) + 0x20;
    c->r[8] = byte;
    c->r[9] = 0; c->r[10] = 4; c->r[11] = 0xFFFFFFE0u;   /* as the PSP code leaves them */
    f_0880A740(c);
}

/* (kind, x, y): the first free of four 20-byte text records for the string of this kind
   (128-byte rows: its first byte at +17, the rest at +12), at (x + 0x33, y + 0x68);
   +16 = 8. 0 when all are in use. */
SFA_FUNC(088E4044, text_kind_record) {
    uint32_t kind = ARG(0) & 0xFF;
    int16_t x = (int16_t)ARG(1), y = (int16_t)ARG(2);
    gaddr p = TEXT_KINDS;
    for (uint32_t i = 0; i < 4; i++, p += 0x14) {
        if (*B(p) != 0) continue;
        gaddr t = *W(TEXT_KIND_ROWS + 20) + kind * 128;
        *B(p + 17) = *B(t);
        *B(p) = 1; *B(p + 1) = 1;
        *B(p + 18) = 0;
        *B(p + 16) = 8;
        *H(p + 10) = (uint16_t)(y + 0x68);
        *W(p + 12) = t + 1;
        *H(p + 6) = (uint16_t)(x + 0x33);
        RETURN(p);
        return;
    }
    RETURN(0);
}

/* (): 1 while the link is busy (+188); else its thread (+0) ended as 0x088DEC74 does, the calling
   thread's net info freed, and its data (+4) answered. With `clear_189`, +189 cleared with the thread. */
static void end_threads(Cpu *c, int clear_189) {
    if (*B(NET_THREAD_RECORD + 188) != 0) RETURN(1);
    else {
        if ((int32_t)*W(NET_THREAD_RECORD) >= 0) {
            os_net_free_threadinfo(c, (int32_t)*W(NET_THREAD_RECORD));
            os_wait_thread_end(c, (int32_t)*W(NET_THREAD_RECORD), 0);
            os_terminate_thread(c, (int32_t)*W(NET_THREAD_RECORD));
            os_delete_thread(c, (int32_t)*W(NET_THREAD_RECORD));
            *W(NET_THREAD_RECORD) = 0xFFFFFFFFu;
            if (clear_189) *B(NET_THREAD_RECORD + 189) = 0;
        }
        os_net_free_threadinfo(c, os_get_thread_id(c));
        RETURN(*W(NET_THREAD_RECORD + 4));
    }
}

SFA_FUNC(088DEFD8, adhoc_end_thread_and_own) { end_threads(c, 0); }

SFA_FUNC(088DEDE4, adhoc_end_thread_and_own_189) { end_threads(c, 1); }

/* (mac): the first peer whose six bytes at +4 are this address, looked for
   under its semaphore (+8) when there is one; 0 if none. */
SFA_FUNC(088DC6A0, adhoc_member_by_address) {
    gaddr mac = ARG(0);
    if (*W(PEERS + 8) != 0) os_wait_sema(c, (int32_t)*W(PEERS + 8), 1, 0);
    gaddr p = *W(PEERS);
    while (p != 0) {
        ARG(0) = p + 4; ARG(1) = mac; ARG(2) = 6;
        f_089F33E4(c);
        if (RESULT == 0) break;
        p = *W(p);
    }
    if (*W(PEERS + 8) != 0) os_signal_sema(c, (int32_t)*W(PEERS + 8), 1);
    RETURN(p);
}

/* ---- the session's lists and records, a message after +181, the matching's target ---- */

void f_088D605C(Cpu *c);   /* random_eight_of_14 */
void f_088E0698(Cpu *c);   /* list_take_first */
void f_088DC2C4(Cpu *c);   /* unmark_under_lock */
void f_089F3470(Cpu *c);   /* game_memset */
void f_088E3B8C(Cpu *c);   /* net_message_panel */
void f_088E4044(Cpu *c);   /* text_kind_record */

/* (record, fighter): a fighter's entry in a network record: +22 = its +1173 - 1, +0 / +2 / +5 / +8 / +11
   from +438 / +338 / +386 / +376 / +439, +1 cleared, eight random bytes (random_eight_of_14). */
SFA_FUNC(088D60D0, net_fighter_record) {
    gaddr r = ARG(0), f = ARG(1);
    *B(r + 22) = (uint8_t)(S8(f + 1173) - 1);
    *B(r + 1) = 0;
    *B(r) = *B(f + 438);
    *B(r + 2) = *B(f + 338);
    *B(r + 5) = *B(f + 386);
    *B(r + 8) = *B(f + 376);
    ARG(1) = (uint32_t)(int32_t)S8(f + 439);
    ARG(2) = (uint32_t)(int32_t)S8(f + 376);
    *B(r + 11) = (uint8_t)ARG(1);
    f_088D605C(c);
}

/* (list): each item taken off and unmarked, then the list's three words cleared. */
SFA_FUNC(088E06D0, list_unmark_all) {
    gaddr l = ARG(0);
    for (;;) {
        ARG(0) = l;
        f_088E0698(c);
        ARG(0) = RESULT;
        if (RESULT == 0) break;
        f_088DC2C4(c);
    }
    ARG(0) = l; ARG(1) = 0; ARG(2) = 0xC;
    f_089F3470(c);
}

/* (record): its slot (+15) in 0x09523C20 cleared, its data (+4) and itself unmarked. */
SFA_FUNC(088DD84C, record_release) {
    gaddr r = ARG(0);
    if (r != 0) {
        uint32_t slot = *B(r + 15);
        ARG(1) = 0x09520000u;
        if (slot != 0) *W(0x09523C20u + slot * 4 - 4) = 0;
        if (*W(r + 4) != 0) {
            ARG(0) = *W(r + 4);
            f_088DC2C4(c);
            *W(r + 4) = 0;
        }
        ARG(0) = r; f_088DC2C4(c);
    }
}

/* (object): +30 counts up; from 181 its text (kind 20 at 0, 0) made once into +20, and the message panel
   shown (net_message_panel 0). */
SFA_FUNC(088E307C, net_message_after_181) {
    gaddr o = ARG(0);
    *H(o + 30) = (uint16_t)(S16(o + 30) + 1);
    ARG(1) = (uint32_t)(int32_t)S16(o + 30);
    ARG(0) = S16(o + 30) < 181;
    if (ARG(0) == 0) {
        ARG(0) = 0x14;
        if (*W(o + 20) == 0) {
            ARG(1) = 0; ARG(2) = 0;
            f_088E4044(c);
            *W(o + 20) = RESULT;
        }
        ARG(0) = 0;
        f_088E3B8C(c);
    }
}

/* (target, a1, a2, data, kind): under the list's semaphore (0x09523728), the target's +144 = a1, +152 =
   a2 and, for kind 4, +140 = the word at data. */
SFA_FUNC(088DCA5C, adhoc_target_set) {
    gaddr t = ARG(0);
    uint32_t a1 = ARG(1), a2 = ARG(2), data = ARG(3), kind = c->r[8];
    uint32_t s[6] = { c->r[16], c->r[17], c->r[18], c->r[19], c->r[20], c->r[21] };
    if (*W(0x09523720u + 8) != 0) os_wait_sema(c, (int32_t)*W(0x09523720u + 8), 1, 0);
    *W(t + 144) = a1;
    *H(t + 152) = (uint16_t)a2;
    ARG(0) = 4;
    if (kind == 4) { ARG(0) = *W(data); ARG(1) = t + 0x8C; *W(t + 140) = ARG(0); }
    ARG(0) = *W(0x09523720u + 8);
    if (ARG(0) != 0) os_signal_sema(c, (int32_t)ARG(0), 1);
}

/* ---- a link message passed on by kind ---- */

#define LINK_KEYS      0x08A3EC50u   /* a word by kind */
#define LINK_HANDLERS  0x08A3EC90u   /* a routine by kind, or 0 */

void f_088E426C(Cpu *c);   /* (body, key): the body's check */

/* (a, message, body): a link message starting 0xAC passed on by the low four bits of its second byte:
   when its halfword at +2 is the body's check with the kind's key, the kind's handler (if any) gets a
   and the body. */
SFA_FUNC(088E428C, link_message_pass) {
    gaddr a = ARG(0), msg = ARG(1), body = ARG(2);
    if (*B(msg) != 0xAC) return;
    uint32_t kind = *B(msg + 1) & 0xF, word = *H(msg + 2);
    ARG(0) = body; ARG(1) = *W(LINK_KEYS + (kind << 2)); f_088E426C(c);
    if (word != RESULT) return;
    uint32_t handler = *W(LINK_HANDLERS + (kind << 2));
    if (handler == 0) return;
    uint32_t back = c->r[31];
    ARG(0) = a; ARG(1) = body;
    rt_call_indirect(c, handler);
    c->r[31] = back;
}

/* ---- a record opened, names compared, an entry by number ---- */

void f_088E3ED8(Cpu *c);
void f_088E35B8(Cpu *c);

/* (record, value): a record's +8 set once: with it +0 = 100 and +47 cleared, then 0x088E3ED8 and
   0x088E35B8. */
SFA_FUNC(088D5680, net_record_open) {
    gaddr rec = ARG(0); uint32_t v = ARG(1);
    uint32_t have = *W(rec + 8);
    if (have == 0) {
        *W(rec + 8) = v;
        *H(rec) = 100;
        *B(rec + 47) = 0;
        ARG(2) = 0x64;
        ARG(0) = v; ARG(1) = rec; f_088E3ED8(c);
        f_088E35B8(c);
    }
}

/* (a, b): compares two names, eight characters at most: 0 when they match up to the end of either, -1
   at the first difference. No frame. */
SFA_FUNC(088DE388, net_names_match) {
    gaddr a = ARG(0), b = ARG(1);
    int32_t left = 7;
    int8_t x = S8(a), y = S8(b);
    for (;;) {
        a++;
        if (x != y) { RETURN(0xFFFFFFFFu); return; }
        x = S8(a); b++;
        if (x == 0) break;
        y = S8(b); left--;
        if (y == 0 || left < 0) break;
    }
    RETURN(0);
}

/* (id): the link's entry numbered id (the head 0x09523820 itself, or down its list at +232): its
   +0xE0; the list's last entry stands in for one not found, and an empty list gives 0. No frame. */
SFA_FUNC(088DD380, net_entry_by_number) {
    uint32_t id = ARG(0);
    gaddr e = 0x09523820u;
    if (*W(e + 228) != id) {
        e = *W(e + 232);
        while (e != 0 && *W(e + 228) != id) {
            gaddr next = *W(e);
            if (next == 0) break;
            e = next;
        }
    }
    RETURN(e != 0 ? e + 0xE0 : 0);
}

/* ---- a link name by address, a checksum's low half, records and list numbers ---- */

void f_088DC054(Cpu *c);
void hle_sceNetAdhocctlGetNameByAddr(Cpu *c);

/* A call with the caller's arguments passed on. */
static void pass_on_net(Cpu *c, GuestFunc fn) { fn(c); }

/* (...): the link's name for an address, the system's call behind a frame. */
SFA_FUNC(088DE4A0, net_name_by_addr) { pass_on_net(c, hle_sceNetAdhocctlGetNameByAddr); }

/* (...): 0x088DC054's result, its low half. */
SFA_FUNC(088E426C, net_dc054_low) {
    f_088DC054(c);
    c->r[2] &= 0xFFFF;
}

/* (out): the link's record at 0x095236D4: its +8; and, with somewhere to put it and a first word set,
   that word + 12 into out. */
SFA_FUNC(088E0984, net_record_get) {
    gaddr out = ARG(0);
    if (out != 0) {
        uint32_t first = *W(0x095236D4u);
        if (first != 0) *W(out) = first + 0xC;
    }
    RETURN(*W(0x095236DCu));
}

/* (): numbers the link's list from 1 (each entry's +228; the list from 0x09523908, +0 the next), with
   the head's own +228 cleared; returns 0x0952390C. */
SFA_FUNC(088DD040, net_list_number) {
    gaddr e = *W(0x09523820u + 232);
    *W(0x09523820u + 228) = 0;
    for (uint32_t n = 1; e != 0; n++) { *W(e + 228) = n; e = *W(e); }
    RETURN(*W(0x09523820u + 236));
}

/* ---- the link joined, left when every peer is counted, and the network shut down ---- */

#define LINK_STATE_JL  0x09523920u
#define LEAVE_TEXT     0x08A0104Cu

void f_0880ABD4(Cpu *c);   /* (n): the fade out */
void f_088E336C(Cpu *c);   /* (task, delay): the link joined */
void f_088E2F80(Cpu *c);   /* (link, game): the game leaves the link */
void f_088E1EC4(Cpu *c); void f_088DCD40(Cpu *c); void f_088DC42C(Cpu *c);   /* worker, session, peers ended */
void f_08814134(Cpu *c); void f_08814574(Cpu *c); void f_08814320(Cpu *c); void f_08813770(Cpu *c);   /* ad hoc layers closed */

/* (task): the link joined for it (delay 1) and its step moved on. */
SFA_FUNC(08824404, link_join_step) {
    gaddr o = ARG(0);
    ARG(1) = 1; f_088E336C(c);
    *H(o + 6) = (uint16_t)(*H(o + 6) + 1);
}

/* (task): once the session is down, the game joins the link (delay 1), the task's step moves on with +8
   cleared, and the fade out starts. */
SFA_FUNC(08893DF4, link_join_when_ready) {
    gaddr o = ARG(0);
    f_088E3604(c);
    if (RESULT == 0) return;
    ARG(0) = GAME; ARG(1) = 1; f_088E336C(c);
    uint32_t step = *H(o + 6);
    *H(o + 8) = 0;
    *H(o + 6) = (uint16_t)(step + 1);
    ARG(0) = step + 1; f_0880ABD4(c);
}

/* (): the game leaves the link, the link's +37 and the game's +89 / +145 cleared. */
SFA_FUNC(088E35B8, link_leave_game) {
    ARG(0) = LINK_STATE_JL; ARG(1) = GAME; f_088E2F80(c);
    *B(LINK_STATE_JL + 37) = 0;
    *B(GAME + 89) = 0; *B(GAME + 145) = 0;
}

/* (link, peer): the peer's goodbye counted and the link's count up; once every member is counted the
   game leaves the link. Gives 1. */
SFA_FUNC(088E3014, link_peer_left) {
    gaddr o = ARG(0), peer = ARG(1);
    *H(peer + 212) = (uint16_t)(*H(peer + 212) + 1);
    *B(o + 42) = (uint8_t)(*B(o + 42) + 1);
    uint32_t n = *B(o + 42);
    ARG(0) = n; f_088DD3DC(c);
    if (n == RESULT) { ARG(0) = o; ARG(1) = GAME; f_088E2F80(c); }
    RETURN(1);
}

/* (net state): the link shut down (worker, session, peers, the heap's freed blocks, the ad hoc layers);
   with a block at +8 the leaving text; +0 / +2 / +47 cleared and the generation (+24) counted. */
SFA_FUNC(088D78BC, net_shutdown) {
    gaddr o = ARG(0);
    f_088E1EC4(c); f_088DCD40(c); f_088DC42C(c); f_088DC0E0(c);
    f_08814134(c); f_08814574(c); f_08814320(c); f_08813770(c);
    if (*W(o + 8) != 0) { ARG(0) = LEAVE_TEXT; ARG(1) = 2; ARG(2) = 0x98; ARG(3) = 4; ARG(4) = 9; f_0880A6CC(c); }
    uint32_t g = *H(o + 24);
    *H(o + 2) = 0;
    *H(o + 24) = (uint16_t)(g + 1);
    *H(o) = 0;
    *B(o + 47) = 0;
}

/* ---- sockets by id, the peers shut down, a peer's state, the handshake ---- */

#define LINK_HELD      0x095236C0u   /* u32: the link's own state while set */
#define HANDSHAKE      0x1CE14355u

void f_088DF6D4(Cpu *c);   /* (socket): closed */
void f_088DFB68(Cpu *c);   /* (socket): flushed */
void f_088DC328(Cpu *c);   /* (list): emptied */
void f_088DD124(Cpu *c);   /* (): our id */
void f_088E0EF4(Cpu *c);   /* (id, record): its state */
void f_088E0C6C(Cpu *c);   /* (n): reported */
void f_088E2D78(Cpu *c);   /* (session, link): its wait answered */
void hle_sceKernelDeleteSema(Cpu *c);

/* (id): its socket closed. */
SFA_FUNC(088DF754, link_socket_close_id) { f_088DD2A8(c); ARG(0) = RESULT; f_088DF6D4(c); }

/* (id): its socket flushed. */
SFA_FUNC(088DFC10, link_socket_flush_id) { f_088DD2A8(c); ARG(0) = RESULT; f_088DFB68(c); }

/* (): the peer list emptied and its lock deleted. */
SFA_FUNC(088DC42C, link_peers_shutdown) {
    ARG(0) = PEERS; f_088DC328(c);
    if (*W(PEERS + 8) == 0) return;
    ARG(0) = *W(PEERS + 8); hle_sceKernelDeleteSema(c);
    *W(PEERS + 8) = 0;
}

/* (id): the link's own state while it holds one or the id is ours, else that member's state. */
SFA_FUNC(088E0F98, link_peer_state_id) {
    uint32_t id = ARG(0);
    if (*W(LINK_HELD) != 0) { RETURN(*W(LINK_HELD)); return; }
    f_088DD124(c);
    if (RESULT == id) { RETURN(*W(LINK_HELD)); return; }
    ARG(0) = id; f_088DD314(c);
    ARG(0) = id; ARG(1) = RESULT; f_088E0EF4(c);
}

/* (session, link): reported, the handshake word sent on the link's queue (from the stack, as the PSP
   code passes it); once sent, +43 = 1, the link's counts (+0xD4: +2 on, +4 / +6 / +8 cleared) and its
   wait answered; else 0. */
SFA_FUNC(088E2E9C, link_handshake_send) {
    gaddr o = ARG(0), l = ARG(1), counts = l + 0xD4;
    frame_alloc(c, 0x30);
    gaddr word = frame_at(c, 0x10);
    ARG(0) = 0; f_088E0C6C(c);
    *W(word) = HANDSHAKE;
    ARG(0) = l + 0xAC; ARG(1) = word; ARG(2) = 0; ARG(3) = *W(l + 228); f_088E0CC8(c);
    if ((int32_t)RESULT <= 0) RETURN(0);
    else {
        *B(o + 43) = 1;
        *H(counts + 8) = 0;
        *H(counts + 2) = (uint16_t)(*H(counts + 2) + 1);
        *H(counts + 6) = 0; *H(counts + 4) = 0;
        ARG(0) = o; ARG(1) = l; f_088E2D78(c);
    }
    frame_free(c, 0x30);
}

/* ---- receiving on the link: by connection, the stream and datagram loops, the link thread ---- */

#define LINK_ERR       0x095236C0u   /* u32: the link's kept error; +12 - +16 its flags */
#define LINK_QUEUE_IN  0x095236ECu   /* the datagrams received */
#define PACKET_SIZES   0x08A3EC50u   /* a word by kind */
#define NO_DATA        0x80410709u
#define NOT_CONNECTED  0x80410707u
#define NO_PEER        0x81001000u
#define NO_QUEUE       0x81001003u

void f_088DCE0C(Cpu *c);   /* (address): the member with it */
void f_088DF690(Cpu *c);   /* (connection): whether it is open */
void f_088E087C(Cpu *c); void f_088E1518(Cpu *c); void f_088E1938(Cpu *c);   /* the link's steps */
void hle_sceNetAdhocPtpRecv(Cpu *c); void hle_sceNetAdhocPdpRecv(Cpu *c);
void hle_sceKernelSleepThread(Cpu *c); void hle_sceKernelCancelWakeupThread(Cpu *c);
void hle_sceKernelGetThreadId(Cpu *c); void hle_sceKernelExitThread(Cpu *c);

/* (address): the member with that address: its +228, or NO_PEER. */
SFA_FUNC(088DD134, net_peer_of) {
    f_088DCE0C(c);
    gaddr p = RESULT;
    RETURN(p != 0 ? *W(p + 228) : NO_PEER);
}

/* (link, buffer, length, peer out): a receive on the link's connection (not open: NOT_CONNECTED): PTP
   into the buffer, or PDP with the sender's member kept through the last argument. No data gives 0, an
   error is kept in the connection's +4 and given, success (or a kind with no receive) gives the length
   received. The length and the sender's address live on the stack, as the PSP code passes them. */
SFA_FUNC(088DFA48, net_recv) {
    gaddr buf = ARG(1), out = ARG(3);
    uint32_t length = ARG(2);
    gaddr sp = frame_alloc(c, 0x40);
    gaddr got = sp + 32, from = sp + 0x24;
    *W(got) = length;
    f_088DD2A8(c);
    gaddr h = RESULT;
    ARG(0) = h; f_088DF690(c);
    int32_t r;
    if (RESULT == 0) r = (int32_t)NOT_CONNECTED;
    else {
        int32_t kind = (int32_t)*W(h + 8);
        r = 0;
        if (kind == 1) {
            ARG(0) = *W(h); ARG(1) = buf; ARG(2) = got; ARG(3) = 0; set_reg(c, R_T0, 1);
            hle_sceNetAdhocPtpRecv(c);
            r = (int32_t)RESULT;
        } else if (kind == 2) {
            ARG(0) = *W(h); ARG(1) = from; ARG(2) = sp + 0x2A; ARG(3) = buf;
            set_reg(c, R_T0, got); set_reg(c, R_T1, 0); set_reg(c, R_T2, 1);
            hle_sceNetAdhocPdpRecv(c);
            r = (int32_t)RESULT;
            if (out != 0) { ARG(0) = from; f_088DD134(c); *W(out) = RESULT; }
        }
        if ((uint32_t)r == NO_DATA) { RETURN(0); frame_free(c, 0x40); return; }
        if (r >= 0) { RETURN(*W(got)); frame_free(c, 0x40); return; }
    }
    *W(h + 4) = (uint32_t)r;
    RETURN(r >= 0 ? NO_PEER : (uint32_t)r);
    frame_free(c, 0x40);
}

static void link_lock(Cpu *c)   { ARG(1) = 1; if (*W(NET_SEMA) != 0) { ARG(0) = *W(NET_SEMA); ARG(1) = 1; ARG(2) = 0; hle_sceKernelWaitSema(c); } }
static void link_unlock(Cpu *c) { if (*W(NET_SEMA) != 0) { ARG(0) = *W(NET_SEMA); ARG(1) = 1; hle_sceKernelSignalSema(c); } }

/* (link): a stream connection's receive loop: unless it is our own link, its queue (none: NO_QUEUE kept);
   each 16-byte packet (from the heap) is filled by receives (+4 counting the bytes still wanted), and a
   full one is handed to the queue at +0x1C under the link lock; it stops on an error (kept) or when no
   data is left. */
SFA_FUNC(088E0728, net_stream_recv) {
    gaddr link = ARG(0);
    f_088DD124(c);
    if (link == RESULT) return;
    ARG(0) = link; f_088DD314(c);
    gaddr q = RESULT;
    if (q == 0) { *W(LINK_ERR) = NO_QUEUE; return; }
    for (;;) {
        gaddr buf = *W(q + 12);
        if (buf == 0) {
            ARG(0) = 0x10; f_088DC18C(c);
            buf = RESULT;
            *W(q + 12) = buf;
            if (buf == 0) return;
            ARG(0) = buf; ARG(1) = 0; ARG(2) = 0x10; f_089F3470(c);
            *H(q + 4) = 4;
            buf = *W(q + 12);
        }
        int32_t wanted = S16(q + 4);
        ARG(0) = link; ARG(1) = buf + 0x10 - (uint32_t)wanted; ARG(2) = (uint32_t)wanted; ARG(3) = buf + 4;
        f_088DFA48(c);
        int32_t n = (int32_t)RESULT;
        if (n <= 0) { if (n < 0) *W(LINK_ERR) = (uint32_t)n; return; }
        *H(q + 4) = (uint16_t)(S16(q + 4) - n);
        if (S16(q + 4) == 0) {
            link_lock(c);
            ARG(0) = q + 0x1C; ARG(1) = *W(q + 12); f_088E066C(c);
            *W(q + 12) = 0; *H(q + 4) = 0;
            link_unlock(c);
        }
        if (*W(LINK_ERR) != 0) return;
    }
}

/* (): the datagram receive loop: while the link is open (+14) with no error kept, each 0x10C-byte
   packet (from the heap, cleared) receives up to 0x104 bytes on our link; one whose size matches its
   kind is queued under the lock, the others freed; it stops when nothing arrives (an error kept). */
SFA_FUNC(088E1650, net_datagram_recv) {
    if (S8(LINK_ERR + 14) == 0 || *W(LINK_ERR) != 0) return;
    for (;;) {
        ARG(0) = 0x10C; f_088DC18C(c);
        gaddr b = RESULT;
        if (b == 0) return;
        ARG(0) = b; ARG(1) = 0; ARG(2) = 0x10C; f_089F3470(c);
        f_088DD124(c);
        ARG(0) = RESULT; ARG(1) = b + 8; ARG(2) = 0x104; ARG(3) = b + 4; f_088DFA48(c);
        int32_t n = (int32_t)RESULT;
        if (n <= 0) {
            if (n < 0) *W(LINK_ERR) = (uint32_t)n;
            ARG(0) = b; f_088DC2C4(c);
            return;
        }
        if ((int32_t)*W(b + 4) < 0 || *W(PACKET_SIZES + ((uint32_t)(*B(b + 9) & 0xF) << 2)) + 4 != (uint32_t)n) {
            ARG(0) = b; f_088DC2C4(c);
        } else {
            link_lock(c);
            ARG(0) = LINK_QUEUE_IN; ARG(1) = b; f_088E066C(c);
            link_unlock(c);
        }
        if (*W(LINK_ERR) != 0) return;
    }
}

/* (): while the stream link is open (+13) with no error kept, each member's stream received. The
   members' count lives on the stack, as the PSP code steps it. */
SFA_FUNC(088E08F4, net_stream_recv_all) {
    if (S8(LINK_ERR + 13) == 0 || *W(LINK_ERR) != 0) return;
    frame_alloc(c, 0x20);
    gaddr count = frame_at(c, 0x10);
    f_088DD3DC(c);
    *W(count) = RESULT;
    for (;;) {
        ARG(0) = count; f_088DD418(c);
        gaddr p = RESULT;
        if (p == 0 || S8(LINK_ERR + 13) == 0 || *W(LINK_ERR) != 0) break;
        ARG(0) = *W(p + 228); f_088E0728(c);
    }
    frame_free(c, 0x20);
}

/* The link thread: +16 set; each round +15 = +12, the link's steps and the datagram and stream
   receives, then it sleeps until woken; once +16 is cleared it frees its info and exits with the kept
   error. It waits, so the frame and the caller's return address stay. */
SFA_FUNC(088E1B3C, net_link_thread) {
    uint32_t back = c->r[31];
    *B(LINK_ERR + 16) = 1;
    do {
        *B(LINK_ERR + 15) = (uint8_t)S8(LINK_ERR + 12);
        f_088E087C(c); f_088E1518(c); f_088E1938(c); f_088E1650(c); f_088E08F4(c);
        hle_sceKernelSleepThread(c);
        ARG(0) = 0; hle_sceKernelCancelWakeupThread(c);
    } while (S8(LINK_ERR + 16) != 0);
    hle_sceKernelGetThreadId(c);
    ARG(0) = RESULT; hle_sceNetFreeThreadinfo(c);
    ARG(0) = *W(LINK_ERR); hle_sceKernelExitThread(c);
    c->r[31] = back;
}

/* ---- the link shut down, its send round, left and joined ---- */

#define LINK_SEND_CURSOR 0x08A3EB8Cu   /* u32: the members' count the send round steps */

void f_088E0C48(Cpu *c); void f_088E1444(Cpu *c);   /* the worker stopped, its busy flags cleared */
void f_088E1EF8(Cpu *c);   /* (id): its sends */
void f_08804ECC(Cpu *c);   /* the pad records cleared (with what a0 holds) */
void f_0882134C(Cpu *c);   /* (n) */
void f_088D5ECC(Cpu *c);   /* (): the match is over */
void f_088D5E44(Cpu *c);   /* (): 1 in a network battle */
void f_088E0AC0(Cpu *c);   /* (): the worker started */

/* (): the worker stopped, its busy flags cleared, the caller's thread info freed. */
SFA_FUNC(088E1EC4, link_shutdown) {
    f_088E0C48(c); f_088E1444(c);
    hle_sceKernelGetThreadId(c);
    ARG(0) = RESULT; hle_sceNetFreeThreadinfo(c);
}

/* (): while the link runs (+13) with nothing pending, the send round steps through the members (from
   the count, started afresh at 0); the member it reaches sends, else the round starts again. */
SFA_FUNC(088E087C, link_send_round) {
    ARG(0) = LINK_ERR;
    if (S8(LINK_ERR + 13) == 0) return;
    ARG(0) = *W(LINK_ERR);
    if (*W(LINK_ERR) != 0) return;
    if (*W(LINK_SEND_CURSOR) == 0) { ARG(0) = 0; f_088DD3DC(c); *W(LINK_SEND_CURSOR) = RESULT; }
    ARG(0) = LINK_SEND_CURSOR; f_088DD418(c);
    gaddr p = RESULT;
    if (p == 0) *W(LINK_SEND_CURSOR) = 0;
    else { ARG(0) = *W(p + 228); f_088E1EF8(c); }
}

/* The link's inputs cleared: the side's +32 / +33 / +59, the pad records, the shared link's words +0 -
   +12 and +46, then 0x0882134C on its +24. */
static void link_inputs_clear(Cpu *c, gaddr side, gaddr link) {
    *B(side + 32) = 0; *B(side + 33) = 0; *B(side + 59) = 0;
    f_08804ECC(c);
    *W(link) = 0; *W(link + 12) = 0; *W(link + 8) = 0; *W(link + 4) = 0;
    *B(link + 46) = 0;
    ARG(0) = (uint32_t)(int32_t)S16(link + 24); f_0882134C(c);
}

/* (link, side): the link left: +48 / +16 / +26 / +28 / +42 cleared, its worker stopped, its own inputs
   cleared, then the side's and the shared link's. */
SFA_FUNC(088E2F80, link_leave) {
    gaddr o = ARG(0), side = ARG(1);
    *B(o + 48) = 0; *W(o + 16) = 0; *H(o + 26) = 0; *H(o + 28) = 0; *B(o + 42) = 0;
    f_088E0C48(c);
    f_08804ECC(c);
    *W(o) = 0; *W(o + 12) = 0; *W(o + 8) = 0; *W(o + 4) = 0;
    *B(o + 46) = 0;
    *B(side + 32) = 0; *B(side + 33) = 0; *B(side + 59) = 0;
    f_08804ECC(c);
    *W(LINK_STATE_JL) = 0; *W(LINK_STATE_JL + 12) = 0; *W(LINK_STATE_JL + 8) = 0; *W(LINK_STATE_JL + 4) = 0;
    *B(LINK_STATE_JL + 46) = 0;
    ARG(0) = (uint32_t)(int32_t)S16(o + 24); f_0882134C(c);
}

/* (side, delay): in a network battle not yet over, the shared link joined: the first time every
   member's handshake counts cleared, the link's state reset (+37 set, the delay at +47) and its worker
   started; then +48 / +49 set and the inputs cleared. The members' count lives on the stack. */
SFA_FUNC(088E336C, link_join) {
    gaddr side = ARG(0);
    int8_t delay = (int8_t)ARG(1);
    f_088D5E44(c);
    if (RESULT == 0) return;
    f_088D5ECC(c);
    if (RESULT != 0) return;
    gaddr link = LINK_STATE_JL;
    ARG(0) = (uint32_t)(int32_t)S8(link + 48);
    if (S8(link + 48) == 0) {
        frame_alloc(c, 0x30);
        gaddr count = frame_at(c, 0x10);
        f_088DD3DC(c);
        *W(count) = RESULT;
        for (;;) {
            ARG(0) = count; f_088DD418(c);
            gaddr p = RESULT;
            ARG(0) = p + 0xD4;
            if (p == 0) break;
            *H(p + 0xD4 + 2) = 0; *H(p + 0xD4) = 0; *H(p + 0xD4 + 6) = 0; *H(p + 0xD4 + 4) = 0;
        }
        frame_free(c, 0x30);
        *B(link + 36) = 0; *B(link + 37) = 1; *H(link + 30) = 0; *B(link + 43) = 0; *B(link + 34) = 0;
        *H(link + 26) = 0; *B(link + 35) = 0; *B(link + 32) = 0; *B(link + 33) = 0; *B(link + 42) = 0;
        *W(link + 20) = 0; *B(link + 46) = 0; *B(link + 47) = (uint8_t)delay;
        f_088E0AC0(c);
    }
    *B(link + 48) = 1; *B(link + 49) = 1;
    link_inputs_clear(c, side, link);
}

/* ---- the link play's upper layers: every peer agreeing, a send by kind, the thread that brings the
   wireless link up, and both sides' settings exchanged before a match ---- */

#define SWAP_PACKET    0x09523AA0u   /* +0 a sum, +4 a mark, then 0xE0 bytes */
#define LINK_PLAY      0x09523980u   /* the link play's own state */
#define SIDE_SETTINGS  0x09523438u   /* each side's settings, 208 bytes each */
#define FIRST_OPTIONS  0x09523C00u   /* the nine option bytes the first side decides */
#define PACKET_MARK    0x12345678u
#define ALREADY_UP     0x80410B07u
#define NAMES_DIFFER   0x81001006u
#define BAD_SUM        0x81001002u
#define TIMED_OUT      0x81001001u
#define LINK_MESSAGES  0x08A3EA04u   /* by +42 + +43 */
#define ADHOCCTL_PARAM 0x08A3EB68u

void f_088E233C(Cpu *c);   /* (x): every peer answered */
void f_088DC53C(Cpu *c);   /* (peer, 0x401): a new link */
void f_088DC6A0(Cpu *c);   /* (peer): its link */
void f_088DCA5C(Cpu *c);   /* (link, channel, timeout, b, a): sent */
void f_088DD22C(Cpu *c);   /* (): our own record */
void f_088DF10C(Cpu *c);   /* (thread record, own): matching for the record */
void f_088DF2F4(Cpu *c);   /* (out, own): a name from our address */
void f_088DF4BC(Cpu *c);   /* (thread record): the group connected */
void f_088DF500(Cpu *c);   /* (thread record): the group's parameters */
void f_088DF574(Cpu *c);   /* (thread record): the scan started */
void f_088DF5B4(Cpu *c);   /* (thread record): the scan's results */
void f_088DE388(Cpu *c);   /* (a, b): the names match */
void f_088DE8F0(Cpu *c);   /* (own): our address and name */
void f_088D5680(Cpu *c);   /* (record, error): reported */
void f_088D67C4(Cpu *c);   /* (x, packet): filled */
void f_088DD114(Cpu *c);   /* (): how many members */
void f_088DF778(Cpu *c);   /* (step, 0): reset */
void f_088DF910(Cpu *c);   /* (connection, data, length, 0): sent */
void f_088E3F44(Cpu *c);   /* (): ready */
void f_089F3430(Cpu *c);   /* (to, from, n): memcpy */
void hle_sceNetInit(Cpu *c); void hle_sceNetAdhocInit(Cpu *c); void hle_sceNetAdhocctlInit(Cpu *c);
void hle_sceNetAdhocctlAddHandler(Cpu *c); void hle_sceKernelDelayThread(Cpu *c);

/* (x): have all the peers answered alike? Each member in turn has its message read: with none left to
   ask, the answers are checked; one with nothing yet is reported and counts a wait at +28. The first
   answering the handshake word ends it: every member's +212 goes up with +214 - +218 cleared, and +43
   is set with +30, +33, +42 and +46 cleared. The members' count, the message and the word last seen
   live on the stack, as the PSP code keeps them. */
SFA_FUNC(088E2694, link_all_agree) {
    gaddr x = ARG(0);
    gaddr sp = frame_alloc(c, 0x40);
    gaddr message = sp + 0x10, count = sp + 0x14, last = sp + 24;
    f_088DD3DC(c);
    *W(count) = RESULT;
    uint32_t seen = *W(last);
    for (;;) {
        ARG(0) = count; f_088DD418(c);
        gaddr peer = RESULT;
        if (peer == 0) { *W(last) = seen; ARG(0) = x; f_088E233C(c); break; }
        ARG(0) = *W(peer + 228); ARG(1) = message; f_088E1094(c);
        if ((int32_t)RESULT <= 0) {
            *W(last) = seen;
            ARG(0) = 0; f_088E0C6C(c);
            *H(x + 28) = (uint16_t)(*H(x + 28) + 1);
            RETURN(0);
            break;
        }
        uint32_t got = *W(*W(message));
        seen = HANDSHAKE;
        if (got != HANDSHAKE) continue;
        *W(last) = HANDSHAKE;
        ARG(0) = got; f_088DD3DC(c);
        *W(count) = RESULT;
        for (;;) {
            ARG(0) = count; f_088DD418(c);
            peer = RESULT;
            if (peer == 0) break;
            *H(peer + 214) = 0;
            *H(peer + 212) = (uint16_t)(*H(peer + 212) + 1);
            *H(peer + 218) = 0; *H(peer + 216) = 0;
            *H(x + 30) = 0; *B(x + 33) = 0; *B(x + 42) = 0;
        }
        *B(x + 43) = 1; *B(x + 46) = 0;
        RETURN(0);
        break;
    }
    frame_free(c, 0x40);
}

/* (-, kind, peer, a, b): a message for a peer by its kind (1 - 10) on the peer's link (a new one when it
   has none): the channel by kind, a 0x2D0 timeout for the first seven, then b and a. */
SFA_FUNC(088DE4BC, link_send_kind) {
    static const uint8_t CHANNELS[10] = { 1, 3, 4, 4, 4, 5, 5, 4, 4, 4 };
    uint32_t kind = ARG(1), peer = ARG(2), a = ARG(3), b = c->r[8];
    ARG(0) = peer; f_088DC6A0(c);
    gaddr link = RESULT;
    if (link == 0) { ARG(0) = peer; ARG(1) = 0x401; f_088DC53C(c); link = RESULT; }
    if (link == 0 || kind - 1 >= 10) return;
    ARG(0) = link; ARG(1) = CHANNELS[kind - 1]; ARG(2) = kind - 1 < 7 ? 0x2D0 : 0; ARG(3) = b; c->r[8] = a;
    f_088DCA5C(c);
}

/* Polls `step` every second until it answers. Gives the answer. */
static int32_t poll_every_second(Cpu *c, GuestFunc step) {
    for (;;) {
        ARG(0) = NET_THREAD_RECORD; step(c);
        if (RESULT != 0) return (int32_t)RESULT;
        ARG(0) = 1000000; hle_sceKernelDelayThread(c);
    }
}

/* The thread that brings the wireless link up, marked running meanwhile. Whatever is not up yet is
   started and marked: the network, the ad hoc library and its control ("already up" counts as up for
   these two) and the event handler. Unless +24 is 2 the old group is scanned for first (polled every
   second); then the group is connected (polled), our address and name read, and for +24 other than 0
   or 2 every peer on the scan's list must have our name, or the result is NAMES_DIFFER. The list is
   freed, the state 2, and with +24 set the matching starts. The first result is kept at +4, and the
   thread frees its network data and exits with it. It waits, so the frame and the caller's return
   address stay; the name is built on the stack. */
SFA_FUNC(088DFC34, link_up_thread) {
    const gaddr n = NET_THREAD_RECORD;
    uint32_t back = return_address(c);
    frame_alloc(c, 0x50);
    gaddr name = frame_at(c, 0x20);
    f_088DD22C(c);
    uint32_t own = RESULT;
    int32_t res = 0;
    int net_up = S8(n + T_NET_ON) != 0;
    *B(n + T_RUNNING) = 1;
    if (!net_up) {
        ARG(0) = 0x20000; ARG(1) = 0x20; ARG(2) = 0; ARG(3) = 0x20; ARG(4) = 0; hle_sceNetInit(c);
        if ((res = (int32_t)RESULT) < 0) goto done;
        *B(n + T_NET_ON) = 1;
    }
    if (S8(n + T_ADHOC_ON) == 0) {
        ARG(0) = 0; hle_sceNetAdhocInit(c);
        res = (int32_t)RESULT;
        if (res < 0 && (uint32_t)res != ALREADY_UP) goto done;
        *B(n + T_ADHOC_ON) = 1;
    }
    if (S8(n + T_ADHOCCTL_ON) == 0) {
        ARG(0) = 0x2000; ARG(1) = 0x30; ARG(2) = ADHOCCTL_PARAM; hle_sceNetAdhocctlInit(c);
        res = (int32_t)RESULT;
        if (res < 0 && (uint32_t)res != ALREADY_UP) goto done;
        *B(n + T_ADHOCCTL_ON) = 1;
    }
    if ((int32_t)*W(n + T_ADHOCCTL_HANDLER) < 0) {
        ARG(0) = 0x088DE6B8u; ARG(1) = 0; hle_sceNetAdhocctlAddHandler(c);
        if ((res = (int32_t)RESULT) < 0) goto done;
        *W(n + T_ADHOCCTL_HANDLER) = (uint32_t)res;
    }
    if (*W(n + T_VALUE) == 2) *W(n + 20) = 1;
    else {
        ARG(0) = n; f_088DF574(c);
        if ((res = (int32_t)RESULT) < 0) goto done;
        *W(n + 20) = 5;
        if ((res = poll_every_second(c, f_088DF5B4)) < 0) goto done;
        *W(n + 20) = 1;
    }
    ARG(0) = n; f_088DF4BC(c);
    if ((res = (int32_t)RESULT) < 0) goto done;
    *W(n + 20) = 1;
    if ((res = poll_every_second(c, f_088DF500)) < 0) goto done;
    ARG(0) = own; f_088DE8F0(c);
    {
        int32_t mode = (int32_t)*W(n + T_VALUE);
        gaddr list = *W(n + R_SCAN);
        if (mode > 0 && mode != 2 && list != 0) {
            ARG(0) = name; ARG(1) = own; f_088DF2F4(c);
            for (gaddr at = *W(n + R_SCAN); at != 0; at = *W(at)) {
                ARG(0) = at + 8; ARG(1) = name; f_088DE388(c);
                if (RESULT == 0) { res = (int32_t)NAMES_DIFFER; goto done; }
            }
            list = *W(n + R_SCAN);
        }
        if (list != 0) { ARG(0) = list; f_088DC2C4(c); *W(n + R_SCAN) = 0; }
    }
    *W(n + 20) = 2;
    if (*W(n + T_VALUE) != 0) {
        ARG(0) = n; ARG(1) = own; f_088DF10C(c);
        if ((res = (int32_t)RESULT) < 0) goto done;
    }
    res = 0;
done:
    if (*W(n + T_RESULT) == 0) *W(n + T_RESULT) = (uint32_t)res;
    if (*W(n + R_SCAN) != 0) { ARG(0) = *W(n + R_SCAN); f_088DC2C4(c); *W(n + R_SCAN) = 0; }
    *B(n + T_RUNNING) = 0;
    hle_sceKernelGetThreadId(c);
    ARG(0) = RESULT; hle_sceNetFreeThreadinfo(c);
    ARG(0) = (uint32_t)res; hle_sceKernelExitThread(c);
    frame_free(c, 0x50);
    set_return_address(c, back);
}

/* One side's 208 bytes of settings taken out of the packet. */
static void keep_side_settings(uint32_t side) {
    gaddr to = SIDE_SETTINGS + side * 208;
    for (uint32_t i = 0; i < 208; i += 4) *W(to + i) = *W(SWAP_PACKET + 8 + i);
}

/* The first side's nine option bytes put where the game reads them; the link play's +265 / +266 say
   whether more than one member is there (1 and 0x18) for kinds 2 and 3. */
static void take_first_options(Cpu *c) {
    ARG(0) = FIRST_OPTIONS; ARG(1) = SWAP_PACKET + 0xD8; ARG(2) = 9; f_089F3430(c);
    *B(LINK_PLAY + 45) = *B(FIRST_OPTIONS);
    *B(GAME + 73) = *B(FIRST_OPTIONS + 1); *B(GAME + 45) = *B(FIRST_OPTIONS + 1);
    *B(GAME + 47) = *B(FIRST_OPTIONS + 2);
    *B(GAME + 77) = *B(FIRST_OPTIONS + 3); *B(GAME + 76) = *B(FIRST_OPTIONS + 3);
    *B(GAME + 46) = *B(FIRST_OPTIONS + 4); *B(GAME + 116) = *B(FIRST_OPTIONS + 4);
    *B(GAME + 48) = *B(FIRST_OPTIONS + 5);
    *B(GAME + 118) = *B(FIRST_OPTIONS + 6);
    *B(GAME + 119) = *B(FIRST_OPTIONS + 7);
    uint32_t kind = *B(LINK_PLAY + 42);
    *B(GAME + 156) = *B(FIRST_OPTIONS + 8);
    int many = 0;
    if (kind == 3 || kind == 2) { f_088DD114(c); many = (int32_t)RESULT >= 2; }
    *B(LINK_PLAY + 265) = many ? 1 : 0;
    *B(LINK_PLAY + 266) = many ? 0x18 : 0;
}

static void keep_side_and_options(Cpu *c, uint32_t side) {
    keep_side_settings(side);
    if (side == 0) take_first_options(c);
}

/* A transfer's result: an error is reported; bytes moved come off what is left (+26), and with none
   left the next step with a 0x2D0 timeout; nothing moved counts the timeout (+4) down, and at 0
   reports TIMED_OUT. */
static void transfer_moved(Cpu *c, gaddr x) {
    int32_t got = (int32_t)RESULT;
    if (got < 0) { ARG(0) = x; ARG(1) = (uint32_t)got; f_088D5680(c); return; }
    if (got > 0) {
        *H(x + 26) = (uint16_t)(S16(x + 26) - got);
        if (S16(x + 26) > 0) return;
        *H(x) = (uint16_t)(*H(x) + 1);
        *H(x + 4) = 0x2D0;
        return;
    }
    int32_t t = S16(x + 4) - 1;
    *H(x + 4) = (uint16_t)t;
    if ((int16_t)t == 0) { ARG(0) = x; ARG(1) = TIMED_OUT; f_088D5680(c); }
}

/* (x): the settings exchange before a link match, by its step:
   0, 1  the packet cleared with a 0x168 timeout and +6 whether a second round follows (more than one
         member, kinds 2 and 3); then filled and kept as this side's settings (the side is +32 for the
         link kinds 2 and 4, else ours), the first side's options taken, and marked and summed, with
         0xE4 bytes to send;
   2     sent;  3  once flushed, cleared for 0xE4 bytes to come;  4  received;
   5     the sum checked (a wrong one reported);
   6     in a second round what came is kept as side +16's and step 2 runs again; else it is the other
         side's (not +32 for kinds 2 and 4, else +12);
   7     waits until ready;  8  done: +24 goes up and the steps start over.
   Any other step resets. It ends by drawing the message for +42 + +43. */
SFA_FUNC(088DA91C, link_swap_settings) {
    gaddr x = ARG(0);
    switch (*H(x)) {
    case 0: {
        ARG(0) = SWAP_PACKET; ARG(1) = 0; ARG(2) = 0xE4; f_089F3470(c);
        *H(x + 4) = 0x168;
        uint32_t kind = *B(x + 42), rounds = 0;
        if (kind == 3 || kind == 2) { f_088DD114(c); if ((int32_t)RESULT >= 2) rounds = 1; }
        *H(x + 6) = (uint16_t)rounds;
        *H(x) = (uint16_t)(*H(x) + 1);
    }   /* fall through */
    case 1: {
        ARG(0) = x; ARG(1) = SWAP_PACKET; f_088D67C4(c);
        uint32_t side, kind = *B(LINK_PLAY + 43);
        if (kind == 2 || kind == 4) side = *B(x + 32);
        else { f_088DD124(c); side = RESULT; }
        keep_side_and_options(c, side);
        *W(SWAP_PACKET + 4) = PACKET_MARK;
        ARG(0) = SWAP_PACKET + 4; ARG(1) = 0xE0; f_088DC054(c);
        *W(SWAP_PACKET) = RESULT;
        *H(x + 26) = 0xE4;
        *H(x) = (uint16_t)(*H(x) + 1);
    }   /* fall through */
    case 2: {
        uint32_t left = (uint32_t)(int32_t)S16(x + 26);
        ARG(0) = *W(x + 12); ARG(1) = SWAP_PACKET - left + 0xE4; ARG(2) = left; ARG(3) = 0; f_088DF910(c);
        transfer_moved(c, x);
        break;
    }
    case 3:
        ARG(0) = *W(x + 12); f_088DFC10(c);
        if (RESULT != 0) {
            ARG(0) = SWAP_PACKET; ARG(1) = 0; ARG(2) = 0xE4; f_089F3470(c);
            *H(x + 26) = 0xE4;
            *H(x) = (uint16_t)(*H(x) + 1);
        }
        break;
    case 4: {
        uint32_t left = (uint32_t)(int32_t)S16(x + 26);
        ARG(0) = *W(x + 16); ARG(1) = SWAP_PACKET - left + 0xE4; ARG(2) = left; ARG(3) = 0; f_088DFA48(c);
        transfer_moved(c, x);
        break;
    }
    case 5:
        ARG(0) = SWAP_PACKET + 4; ARG(1) = 0xE0; f_088DC054(c);
        if (RESULT != *W(SWAP_PACKET)) { ARG(0) = x; ARG(1) = BAD_SUM; f_088D5680(c); }
        *H(x) = (uint16_t)(*H(x) + 1);
        break;
    case 6:
        if (S16(x + 6) != 0) {
            keep_side_and_options(c, *W(x + 16));
            *H(x + 26) = 0xE4;
            *H(x + 6) = (uint16_t)(S16(x + 6) - 1);
            *H(x) = 2;
        } else {
            uint32_t kind = *B(LINK_PLAY + 43);
            keep_side_and_options(c, kind == 2 || kind == 4 ? *B(x + 32) ^ 1u : *W(x + 12));
            *H(x) = (uint16_t)(*H(x) + 1);
        }
        break;
    case 7:
        f_088E3F44(c);
        if (RESULT != 0) *H(x) = (uint16_t)(*H(x) + 1);
        break;
    case 8:
        *H(x + 2) = 0;
        *H(x + 24) = (uint16_t)(*H(x + 24) + 1);
        *H(x) = 0;
        *B(x + 47) = 0;
        break;
    default:
        ARG(0) = *H(x); ARG(1) = 0; f_088DF778(c);
        *W(x + 20) = REC_RESTART;
        *H(x + 24) = 0; *H(x + 2) = 0; *H(x) = 0;
        *B(x + 47) = 0;
        break;
    }
    ARG(0) = *W(LINK_MESSAGES + (*B(x + 42) + *B(x + 43)) * 4); ARG(1) = 2; ARG(2) = 0x30; ARG(3) = 4; c->r[8] = 9;
    f_0880A6CC(c);
}


void f_088E0C6C(Cpu *c);
void f_088E4044(Cpu *c);

/* Whether the byte at 0x095239AB is 2 or 4. Two copies. */
static void state_39ab_2_or_4(Cpu *c) {
    ARG(0) = *B(0x09523980u + 43);
    ARG(1) = 2; RETURN(0);
    if (ARG(0) != 2) {
        ARG(1) = 4;
        if (ARG(0) != 4) return;
    }
    RETURN(1);
}

/* (n): 0x088E4044 on (n as a byte, 8, 100), in a 0x20 frame. */
SFA_FUNC(088E60A8, e4044_8_100) {
    frame_ra_in(c);
    ARG(0) &= 0xFF; ARG(1) = 8;
    ARG(2) = 100;
    call(c, f_088E4044, 0x088E60C0u);
    frame_out(c);
}

SFA_FUNC(088D59F4, state_39ab_2_or_4_a) { state_39ab_2_or_4(c); }

SFA_FUNC(088D5A24, state_39ab_2_or_4_b) { state_39ab_2_or_4(c); }

/* The end of a routine with s0, s1 kept (0x20 frame): s0's +8 one up, s1's +46 cleared, 0x088E0C6C
   (0), s1's +28 one up; 0 returned. */
SFA_FUNC(088E288C, tail_counts_then_e0c6c) {
    ARG(1) = (uint32_t)S16(c->r[16] + 8) + 1u;
    ARG(0) = 0;
    *H(c->r[16] + 8) = (uint16_t)ARG(1);
    *B(c->r[17] + 46) = 0;
    call(c, f_088E0C6C, 0x088E28A4u);
    ARG(0) = *H(c->r[17] + 28) + 1u;
    RETURN(0);
    *H(c->r[17] + 28) = (uint16_t)ARG(0);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_088DD1AC(Cpu *c);
void f_088E1094(Cpu *c);

/* (obj): its +128 one up and +3 cleared, then the routine for its kind (+92) from the table (0x20 frame). */
static void count_128_then_kind(Cpu *c, uint32_t table, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 128) + 1u;
    ARG(2) = *B(ARG(0) + 92);
    *B(ARG(0) + 128) = (uint8_t)ARG(1);
    ARG(1) = ARG(2) << 2;
    ARG(2) = table;
    *B(ARG(0) + 3) = 0;
    ARG(1) = *W(ARG(1) + ARG(2));
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = back; rt_call_indirect(c, ARG(1));
    frame_out(c);
}

SFA_FUNC(088EA008, count_128_kind_b) { count_128_then_kind(c, 0x08A3F358u, 0x088EA040u); }

/* Whether the byte at 0x095239AA is 3, looked at when the game's +114 (0x08E75982) is 12 or the
 * byte at 0x095239A2 is set; else 0. */
SFA_FUNC(088D7D28, mode_3980_is_3) {
    ARG(2) = (uint32_t)S8(0x08E75982u);
    RETURN(0);
    ARG(1) = 0xC;
    ARG(0) = 0x09523980u;
    if (ARG(2) != ARG(1)) {
        ARG(1) = *B(0x095239A2u);
        if (ARG(1) == 0) return;
    }
    ARG(0) = *B(0x095239AAu);
    ARG(1) = 3;
    if (ARG(0) == ARG(1)) RETURN(1);
}

/* (a0, x): 0x088E1094 (the +228 of what 0x088DD1AC answers, x), or 0x81001000 when it answers none (0x20 frame). */
SFA_FUNC(088E10FC, e1094_of_dd1ac) {
    frame_s0_save(c);
    gaddr o;
    o = ARG(1);
    call(c, f_088DD1AC, 0x088E1110u);
    ARG(0) = RESULT;
    RETURN(0x81000000u);
    if (ARG(0) == 0) { c->r[2] += 0x1000; frame_s0_out(c); return; }
    ARG(0) = *W(ARG(0) + 228);
    ARG(1) = o;
    call(c, f_088E1094, 0x088E1128u);
    frame_s0_out(c);
}



void f_088DD380(Cpu *c);

/* Whether the bytes at 0x095239AA and 0x095239AB are both clear, looked at when the game's +114
 * (0x08E75982) is 12 or the byte at 0x095239A2 is set; else 0. */
SFA_FUNC(088D7C90, mode_3980_both_clear) {
    ARG(2) = (uint32_t)S8(0x08E75982u);
    RETURN(0);
    ARG(1) = 0xC;
    ARG(0) = 0x09523980u;
    if (ARG(2) != ARG(1)) {
        ARG(1) = *B(0x095239A2u);
        if (ARG(1) == 0) return;
    }
    ARG(1) = *B(0x095239AAu);
    if (ARG(1) != 0) return;
    ARG(0) = *B(0x095239ABu);
    if (ARG(0) != 0) return;
    RETURN(1);
}

/* (a0, word): what 0x088DD380 answers, when any, gets the word's bytes 0 and 2 at +2, +3, and 0x438 at +0 (0x20 frame). */
SFA_FUNC(088E4114, dd380_set_438) {
    frame_s0_save(c);
    gaddr o;
    o = ARG(1);
    call(c, f_088DD380, 0x088E4128u);
    ARG(1) = RESULT;
    ARG(0) = *W(o);
    if (ARG(1) != 0) {
        ARG(2) = ARG(0) & 0xFF;
        ARG(0) >>= 16;
        *B(ARG(1) + 2) = (uint8_t)ARG(2);
        ARG(0) &= 0xFF;
        ARG(2) = 0x438;
        *B(ARG(1) + 3) = (uint8_t)ARG(0);
        *H(ARG(1)) = 0x438;
    }
    frame_s0_out(c);
}



void f_088DD114(Cpu *c);
void f_088E40D8(Cpu *c);

/* (key): the record in the list at 0x09523908 (linked by +0) whose +228 is the key; the head
 * 0x09523820 when it is that; the list's last record when none is, 0 for an empty list. */
SFA_FUNC(088DD1D4, find_by_228) {
    RETURN(0x09523820u);
    ARG(1) = *W(0x09523820u + 228);
    if (ARG(1) == ARG(0)) return;
    RETURN(*W(0x09523820u + 232));
    if (RESULT == 0) return;
    ARG(1) = *W(RESULT + 228);
    for (;;) {
        if (ARG(1) == ARG(0)) return;
        ARG(1) = *W(RESULT);
        if (ARG(1) == 0) return;
        RETURN(ARG(1));
        ARG(1) = *W(RESULT + 228);
    }
}

/* (rec): restarted (+0, +2, +47 cleared) on the script at 0x08A3EB14 (+24 cleared) when its +0 is 100,
 * else on 0x08A3EABC with +24 = 9. */
SFA_FUNC(088D6F14, rec_restart_script) {
    ARG(1) = *H(ARG(0));
    ARG(2) = 0x64;
    if (ARG(1) == ARG(2)) {
        ARG(1) = 0x08A3EB14u;
        *W(ARG(0) + 20) = ARG(1);
        *H(ARG(0) + 24) = 0;
        *H(ARG(0) + 2) = 0;
        *H(ARG(0)) = 0;
        *B(ARG(0) + 47) = 0;
        return;
    }
    ARG(1) = 0x08A3EABCu;
    *W(ARG(0) + 20) = ARG(1);
    *H(ARG(0) + 2) = 0;
    *H(ARG(0)) = 0;
    *B(ARG(0) + 47) = 0;
    *H(ARG(0) + 24) = 9;
}

/* (obj): 1 unless one of its flags +254.. (as many as 0x088DD114 answers, plus one) is clear: their
 * AND (0x10 frame, s0 at +0, s1 at +4, the return address at +8). */
SFA_FUNC(088E5458, and_of_254s) {
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x10);
    *W(frame_at(c, 0)) = s0;
    s0 = set_s(c, 0, ARG(0));
    frame_keep_s(c, 4, 1);
    frame_keep_ra(c, 8);
    s1 = set_s(c, 1, 1);
    call(c, f_088DD114, 0x088E5474u);
    ARG(0) = RESULT;
    while ((int32_t)ARG(0) >= 0) {
        ARG(1) = (uint32_t)S8(ARG(0) + s0 + 254);
        ARG(0) -= 1;
        s1 = set_s(c, 1, s1 & (ARG(1)));
    }
    RETURN(s1);
    s0 = set_s(c, 0, *W(frame_at(c, 0)));
    frame_take_s(c, 4, 1);
    frame_take_ra(c, 8);
    frame_free(c, 0x10);
}

/* The end of a routine (s0..s7 and fp kept, 0x60 frame): 0x088E40D8 (its +44, 2, 0xB0, s1, 9), then
 * s2's +56 = s5 + 0x12 and +57 = s7. */
SFA_FUNC(088E5FA0, tail_40d8_then_56) {
    ARG(0) = *W(c->r[29] + 44);
    ARG(1) = 2; ARG(2) = 0xB0; ARG(3) = c->r[17]; c->r[8] = 9;
    call(c, f_088E40D8, 0x088E5FB8u);
    ARG(0) = c->r[21] + 0x12;
    *B(c->r[18] + 56) = (uint8_t)ARG(0);
    *B(c->r[18] + 57) = (uint8_t)c->r[23];
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 48 + 4 * k);
    c->r[30] = *W(c->r[29] + 80);
    c->r[31] = *W(c->r[29] + 84);
    c->r[29] += 0x60;
}



/* The end of a set-up with the record in s0 (s0 kept at 0, 0x10 frame): +20 = 0x08A3EABC when a0 is
 * below 2, else 0x08A3EB14; +24, +2, +0 and +47 cleared. */
SFA_FUNC(088D6EA0, tail_set_eabc_or_eb14) {
    ARG(0) = (int32_t)ARG(0) < 2;
    ARG(0) = ARG(0) != 0 ? 0x08A3EABCu : 0x08A3EB14u;
    *W(c->r[16] + 20) = ARG(0);
    *H(c->r[16] + 24) = 0;
    *H(c->r[16] + 2) = 0;
    *H(c->r[16]) = 0;
    *B(c->r[16] + 47) = 0;
    c->r[16] = *W(c->r[29]);
    c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

/* (obj, n, lim): +93 = 1 when lim is below n rounded down to sixes, or when +98 is below n's
 * remainder by 6; else +93 cleared. */
SFA_FUNC(088EA688, flag_93_by_sixes) {
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1);
    ARG(3) = ARG(2);
    ARG(2) = 6;
    DIV(c, ARG(1), ARG(2));
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1);
    t0 = set_reg(c, R_T0, c->lo);
    t1 = set_reg(c, R_T1, t0 + t0);
    t0 = set_reg(c, R_T0, t0 + t1);
    t0 = set_reg(c, R_T0, t0 + t0);
    ARG(3) = (int32_t)ARG(3) < (int32_t)t0;
    if (ARG(3) != 0) { ARG(1) = 1; *B(ARG(0) + 93) = 1; return; }
    DIV(c, ARG(1), ARG(2));
    ARG(1) = *H(ARG(0) + 98);
    ARG(2) = c->hi;
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    int set = ARG(1) != 0;
    *B(ARG(0) + 93) = set ? 1 : 0;
}



/* (fighter): the four flags for its +438 set: +373 = -1 for 4, +428 = 1 for 1, +385 = 1 for 2, +431 =
 * 1 for 3 (each cleared first). */
SFA_FUNC(088D5A74, flags_by_438) {
    *B(ARG(0) + 373) = 0;
    *B(ARG(0) + 428) = 0;
    *B(ARG(0) + 385) = 0;
    ARG(2) = (uint32_t)S8(ARG(0) + 438);
    *B(ARG(0) + 431) = 0;

    if (ARG(2) == 4) { *B(ARG(0) + 373) = 0xFF; }
    if (ARG(2) == 1) *B(ARG(0) + 428) = 1;
    if (ARG(2) == 2) { *B(ARG(0) + 385) = 1; }
    if (ARG(2) == 3) *B(ARG(0) + 431) = 1;
}



/* (obj): +6 and +10 the two half-words for the player record's (0x09525DA0) +43 at 0x08A3F424; +93 =
 * 1 when the half-word at 0x08E75916 is set and the one at 0x08E75918 clear, else cleared. */
SFA_FUNC_WRAPPED(088EA718, place_by_player_43, editmode_row) {
    ARG(1) = 0x09525DA0u;
    ARG(2) = (uint32_t)S8(ARG(1) + 43);
    ARG(3) = 0x08A3F424u;
    ARG(2) <<= 1;
    ARG(2) += ARG(2);
    ARG(2) += ARG(3);
    ARG(2) = *H(ARG(2));
    *H(ARG(0) + 6) = (uint16_t)ARG(2);
    ARG(1) = (uint32_t)S8(ARG(1) + 43);
    ARG(2) = 0x08E70000u;
    ARG(1) <<= 1;
    ARG(1) += ARG(1);
    ARG(1) += ARG(3);
    ARG(1) = *H(ARG(1) + 2);
    *H(ARG(0) + 10) = (uint16_t)ARG(1);
    ARG(1) = ARG(2) + 0x5910;
    ARG(2) = *H(ARG(1) + 6);
    if (ARG(2) == 0) { *B(ARG(0) + 93) = 0; return; }
    ARG(1) = *H(ARG(1) + 8);
    int set = ARG(1) != 0;
    *B(ARG(0) + 93) = set ? 0 : 1;
}



void f_088DD124(Cpu *c);

/* (entry, rec): v0 = the bits of the row for 0x088DD124's answer at 0x08B03F18 (seven bytes a row), one
 * per column up to the rec's +37 less one, set where the byte is above zero (s0, s1 kept, 0x10 frame). */
SFA_FUNC(088E60CC, row_bits_by_dd124) {
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x10);
    frame_keep_s(c, 4, 1);
    s1 = set_s(c, 1, ARG(0));
    *W(frame_at(c, 0)) = s0;
    frame_keep_ra(c, 8);
    s0 = set_s(c, 0, 0); call(c, f_088DD124, 0x088E60E8u);
    ARG(0) = RESULT << 3;
    ARG(2) = ARG(0) - RESULT;
    ARG(0) = 0x08B03F18u;
    ARG(1) = *B(s1 + 37);
    ARG(2) += ARG(0);
    ARG(1) -= 1;
    ARG(0) = 0;
    ARG(3) = (int32_t)ARG(0) < (int32_t)ARG(1);
    if (ARG(3) != 0) {
        ARG(3) = ARG(0) + ARG(2);
        int more;
        do {
            ARG(3) = (uint32_t)S8(ARG(3));
            s0 = set_s(c, 0, s0 << (1));
            ARG(3) = 0 < (int32_t)ARG(3);
            ARG(0) += 1;
            s0 = set_s(c, 0, s0 + (ARG(3)));
            ARG(3) = (int32_t)ARG(0) < (int32_t)ARG(1);
            more = ARG(3) != 0;
            ARG(3) = ARG(0) + ARG(2);
        } while (more);
    }
    RETURN(s0);
    s0 = set_s(c, 0, *W(frame_at(c, 0)));
    frame_take_s(c, 4, 1);
    frame_take_ra(c, 8);
    frame_free(c, 0x10);
}



void f_088DD114(Cpu *c);

/* (rec): v0 = 1 when each of the flags at +254 up to a limit is set: 8 of them, or for modes 2 and 3
 * (+43) 4, 6 or 8 by 0x088DD114's answer (below 4, below 6, else) (s0, s1 kept, 0x10 frame). */
SFA_FUNC(088E54AC, all_flags_254_by_mode) {
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x10);
    *W(frame_at(c, 0)) = s0;
    s0 = set_s(c, 0, ARG(0));
    ARG(1) = *B(s0 + 43);
    frame_keep_s(c, 4, 1);
    s1 = set_s(c, 1, 1);
    ARG(2) = 2;
    frame_keep_ra(c, 8);
    int two = ARG(1) == ARG(2);
    ARG(0) = 7;
    int ask = two;
    if (!two) {
        ARG(2) = 3;
        ask = ARG(1) == ARG(2);
    }
    if (ask) {
        call(c, f_088DD114, 0x088E54E8u);
        ARG(1) = RESULT;
        ARG(2) = (int32_t)ARG(1) < 4;
        ARG(0) = 3;
        if (ARG(2) == 0) {
            ARG(0) = 7;
            ARG(1) = (int32_t)ARG(1) < 6;
            if (ARG(1) != 0) ARG(0) = 5;
        }
    }
    if ((int32_t)ARG(0) >= 0) {
        int more;
        do {
            ARG(1) = ARG(0) + s0;
            ARG(1) = (uint32_t)S8(ARG(1) + 254);
            ARG(0) -= 1;
            more = (int32_t)ARG(0) >= 0;
            s1 = set_s(c, 1, s1 & (ARG(1)));
        } while (more);
    }
    RETURN(s1);
    s0 = set_s(c, 0, *W(frame_at(c, 0)));
    frame_take_s(c, 4, 1);
    frame_take_ra(c, 8);
    frame_free(c, 0x10);
}



/* (menu): +88 = 4, +136 = 0xFF, +55 = 7, +6 = 0x20, +10 = 0x74, +12, +24 cleared, +14 = 0x42, +26 = 0x10,
 * +56 = 1, the rows at +36, +42, +48 set to 0xFC, +112 = 0x10 and +116 = 8 (leaf). */
SFA_FUNC(088EA2CC, menu_set_rows_fc) {
    ARG(1) = 4;
    ARG(2) = 0xFF;
    *B(ARG(0) + 88) = 4;
    ARG(1) = 7;
    *B(ARG(0) + 136) = 0xFF;
    ARG(2) = 0x20;
    *B(ARG(0) + 55) = 7;
    ARG(1) = 0x74;
    *H(ARG(0) + 6) = 0x20;
    *H(ARG(0) + 10) = 0x74;
    *H(ARG(0) + 12) = 0;
    ARG(1) = 0x42;
    *H(ARG(0) + 24) = 0;
    ARG(2) = 0x10;
    *H(ARG(0) + 14) = 0x42;
    ARG(1) = 1;
    *H(ARG(0) + 26) = 0x10;
    ARG(3) = 0xFC;
    *B(ARG(0) + 56) = 1;
    for (int k = 3; k >= 0; k--) {
        *B(ARG(0) + 48 + k) = 0xFC;
        *B(ARG(0) + 42 + k) = 0xFC;
        *B(ARG(0) + 36 + k) = 0xFC;
    }
    ARG(1) = 8;
    *W(ARG(0) + 112) = 0x10;
    *W(ARG(0) + 116) = 8;
}



void f_088DD114(Cpu *c);
void f_088DD124(Cpu *c);
void f_088DD380(Cpu *c);

/* (): v0 = 1 unless the byte at 0x09523708 is set and some entry below 0x088DD114's answer other than
 * 0x088DD124's (by 0x088DD380) is empty or has kind 2 (+2), then 0 (s0..s3 kept, 0x30 frame). */
SFA_FUNC(088E4840, none_of_kind_2_by_dd380) {
    gaddr s3 = get_s(c, 3);
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x30);
    ARG(0) = 0x095236E0u;
    ARG(0) = (uint32_t)S8(ARG(0) + 40);
    frame_keep_s(c, 16, 0);
    frame_keep_s(c, 20, 1);
    frame_keep_s(c, 24, 2);
    frame_keep_s(c, 28, 3);
    frame_keep_ra(c, 32);
    s3 = set_s(c, 3, 1);
    if (ARG(0) != 0) {
        call(c, f_088DD124, 0x088E4874u);
        s2 = set_s(c, 2, RESULT); call(c, f_088DD114, 0x088E487Cu);
        s1 = set_s(c, 1, RESULT);
        s0 = set_s(c, 0, 2);
        if ((int32_t)s1 >= 0) {
            int more;
            do {
                if (s1 != s2) {
                    ARG(0) = s1; call(c, f_088DD380, 0x088E4898u);
                    ARG(0) = RESULT;
                    if (ARG(0) != 0) {
                        ARG(1) = (uint32_t)S16(ARG(0));
                        if ((int32_t)ARG(1) <= 0) s3 = set_s(c, 3, 0);
                        ARG(0) = *B(ARG(0) + 2);
                        if (ARG(0) == s0) s3 = set_s(c, 3, 0);
                    }
                }
                s1 = set_s(c, 1, s1 - (1));
                more = (int32_t)s1 >= 0;
            } while (more);
        }
    }
    RETURN(s3);
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(frame_at(c, 16) + 4 * k);
    frame_take_ra(c, 32);
    frame_free(c, 0x30);
}



void f_0882134C(Cpu *c);
void f_08821368(Cpu *c);
void f_088DE3D4(Cpu *c);

/* (bytes, text): six bytes written as twelve hex digits by 0x088DE3D4 (each nibble through a stack
 * byte), then a terminating zero (s0..s5 kept, 0x30 frame). */
SFA_FUNC(088DE3F8, hex_six_bytes) {
    gaddr s5 = get_s(c, 5);
    gaddr s4 = get_s(c, 4);
    gaddr s3 = get_s(c, 3);
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x30);
    frame_keep_s(c, 20, 0);
    frame_keep_s(c, 24, 1);
    frame_keep_s(c, 28, 2);
    frame_keep_s(c, 32, 3);
    frame_keep_s(c, 36, 4);
    s4 = set_s(c, 4, 0);
    s3 = set_s(c, 3, frame_at(c, 0x10));
    s2 = set_s(c, 2, frame_at(c, 0x11));
    s1 = set_s(c, 1, ARG(0));
    s0 = set_s(c, 0, ARG(1));
    frame_keep_s(c, 40, 5);
    frame_keep_ra(c, 44);
    do {
        s5 = set_s(c, 5, s1 + s4);
        ARG(0) = *B(s5);
        ARG(1) = s3;
        ARG(0) = (uint32_t)((int32_t)ARG(0) >> 4) & 0xFF; call(c, f_088DE3D4, 0x088DE444u);
        ARG(0) = *B(s5);
        ARG(1) = s2;
        ARG(0) &= 0xF; call(c, f_088DE3D4, 0x088DE454u);
        ARG(0) = (uint32_t)S8(frame_at(c, 16));
        ARG(1) = s0 + 1;
        *B(s0) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(frame_at(c, 17));
        s4 = set_s(c, 4, s4 + (1));
        *B(ARG(1)) = (uint8_t)ARG(0);
        ARG(0) = (int32_t)s4 < 6;
        s0 = set_s(c, 0, ARG(1) + 1);
    } while (ARG(0) != 0);
    *B(s0) = 0;
    for (int k = 0; k < 6; k++) c->r[16 + k] = *W(frame_at(c, 20) + 4 * k);
    frame_take_ra(c, 44);
    frame_free(c, 0x30);
}

/* (obj): the eight bytes at 0x08B03F50 set to 0..7, 0x0882134C (its +50 + +55), and with its +43 at 4
 * or 5 the bytes shuffled with 0x08821368 (each from the top swapped with another); then +262 cleared
 * (s0..s2 kept, 0x20 frame). */
SFA_FUNC(088E5FF4, order_3f50_shuffle_by_43) {
    frame_alloc(c, 0x20);
    frame_keep_s(c, 20, 1);
    frame_keep_s(c, 16, 0);
    frame_keep_s(c, 24, 2);
    gaddr s2 = set_s(c, 2, 7);
    gaddr s0 = set_s(c, 0, ARG(0));
    gaddr s1 = set_s(c, 1, 0x08B03F50u);
    frame_keep_ra(c, 28);
    ARG(0) = s2 + s1;
    do {
        *B(ARG(0)) = (uint8_t)s2;
        s2 = set_s(c, 2, s2 - (1));
        ARG(0) = s2 + s1;
    } while ((int32_t)s2 >= 0);
    ARG(0) = (uint32_t)S16(s0 + 50);
    ARG(1) = *B(s0 + 55);
    ARG(0) += ARG(1); call(c, f_0882134C, 0x088E603Cu);
    ARG(0) = *B(s0 + 43);
    ARG(1) = 4;
    int mix = ARG(0) == ARG(1);
    s2 = set_s(c, 2, 7);
    if (!mix) {
        ARG(1) = 5;
        mix = ARG(0) == ARG(1);
        if (mix) s2 = set_s(c, 2, 7);
    }
    if (mix) {
        do {
            call(c, f_08821368, 0x088E6064u);
            ARG(0) = RESULT & 7;
            ARG(1) = s2 + s1;
            if (ARG(0) == s2) continue;
            ARG(0) += s1;
            ARG(2) = (uint32_t)S8(ARG(1));
            ARG(3) = (uint32_t)S8(ARG(0));
            s2 = set_s(c, 2, s2 - (1));
            *B(ARG(1)) = (uint8_t)ARG(3);
            *B(ARG(0)) = (uint8_t)ARG(2);
            if ((int32_t)s2 < 0) break;
        } while (1);
    }
    *B(s0 + 262) = 0;
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(frame_at(c, 16) + 4 * k);
    frame_take_ra(c, 28);
    frame_free(c, 0x20);
}



/* (effect, index, halves): kind 5 (+55), at the halves index and index + 1 (+6, +10), +24 and +12 cleared,
 * +14 and +26 the next two halves, +56 = 1, +136 = 0xC0, the bytes +36..+39 and +48..+51 cleared and
 * +42..+45 = 0xFF, 0x80, 0x40, 0x60 (leaf). */
SFA_FUNC(088EA1CC, effect_5_by_halves) {
    uint32_t t0 = get_reg(c, R_T0);
    ARG(3) = 5;
    t0 = set_reg(c, R_T0, ARG(1) + ARG(1));
    *B(ARG(0) + 55) = 5;
    ARG(3) = *H(ARG(2) + t0);
    ARG(1) += 1;
    t0 = set_reg(c, R_T0, ARG(1) + ARG(1));
    *H(ARG(0) + 6) = (uint16_t)ARG(3);
    ARG(3) = *H(ARG(2) + t0);
    *H(ARG(0) + 24) = 0;
    ARG(1) += 1;
    *H(ARG(0) + 10) = (uint16_t)ARG(3);
    ARG(3) = ARG(1) + ARG(1);
    *H(ARG(0) + 12) = 0;
    ARG(3) = ARG(2) + ARG(3);
    ARG(1) += 1;
    ARG(3) = *H(ARG(3));
    ARG(1) += ARG(1);
    *H(ARG(0) + 14) = (uint16_t)ARG(3);
    ARG(1) = *H(ARG(2) + ARG(1));
    ARG(2) = 1;
    *H(ARG(0) + 26) = (uint16_t)ARG(1);
    *B(ARG(0) + 56) = 1;
    *B(ARG(0) + 136) = 0xC0;
    static const uint8_t mid[4] = { 0xFF, 0x80, 0x40, 0x60 };
    for (int k = 0; k < 4; k++) {
        *B(ARG(0) + 36 + k) = 0;
        *B(ARG(0) + 42 + k) = mid[k];
        *B(ARG(0) + 48 + k) = 0;
    }
    ARG(1) = 0x60;
}


void f_089FB6A8(Cpu *c);
void f_089FB928(Cpu *c);
void f_089FBA04(Cpu *c);

/* (effect): at (x, y), +88 = 3, the kind (+55), +56 = 1, +136 = 0xC0, its colour bytes set (+36, +37,
 * +42, +45, +46, +50, +52 = 0xFF, the rest of +36..+52 cleared), then x (+6) run through 0x089FB928,
 * 0x089FB6A8 (with the word pair) and 0x089FBA04 (0x10 frame). Two copies. */
static void effect_x_by_b928_b6a8_at(Cpu *c, uint32_t x, uint32_t kind, uint32_t y, uint32_t pair, const uint32_t *b) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = x;
    ARG(1) = 3;
    *H(c->r[16] + 6) = (uint16_t)x;
    ARG(2) = kind;
    *B(c->r[16] + 88) = 3;
    *B(c->r[16] + 55) = (uint8_t)kind;
    ARG(0) = y;
    ARG(1) = 1;
    *H(c->r[16] + 10) = (uint16_t)y;
    ARG(0) = 0xC0;
    *B(c->r[16] + 56) = 1;
    ARG(1) = 0xFF;
    *B(c->r[16] + 136) = 0xC0;
    static const uint8_t off[13] = { 36, 42, 48, 37, 43, 49, 38, 44, 50, 39, 45, 51, 40 };
    static const uint8_t val[13] = { 0xFF, 0xFF, 0, 0xFF, 0, 0, 0, 0, 0xFF, 0, 0xFF, 0, 0 };
    for (int k = 0; k < 13; k++) *B(c->r[16] + off[k]) = val[k];
    ARG(0) = (uint32_t)S16(c->r[16] + 6);
    *B(c->r[16] + 46) = 0xFF;
    *W(c->r[29] + 4) = c->r[31];
    *B(c->r[16] + 52) = 0xFF; c->r[31] = b[0]; f_089FB928(c);
    ARG(0) = (pair + 0x8000) & 0xFFFF0000u;
    ARG(3) = *W(pair + 4);
    ARG(2) = *W(pair);
    ARG(1) = c->r[3];
    ARG(0) = RESULT; c->r[31] = b[1]; f_089FB6A8(c);
    ARG(1) = c->r[3];
    ARG(0) = RESULT; c->r[31] = b[2]; f_089FBA04(c);
    *H(c->r[16] + 6) = (uint16_t)RESULT;
    c->r[16] = *W(c->r[29]);
    c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

SFA_FUNC(088EA04C, effect_5_x_by_b928_b6a8) {
    static const uint32_t b[3] = { 0x088EA0D4u, 0x088EA0ECu, 0x088EA0F8u };
    effect_x_by_b928_b6a8_at(c, 0x6B, 5, 0x15A, 0x08A3F378u, b);
}



void f_088DD114(Cpu *c);

/* Two copies: the object's (a0) +6, +10, +14 and +26 from row +98 of four halves at the table, with
 * +12 and +24 cleared. */
static void quad_from_table_98_at(Cpu *c, uint32_t table) {
    uint32_t i = (uint32_t)*H(ARG(0) + 98) << 2;
    ARG(3) = table;
    c->r[8] = (i + 1) * 2;
    *H(ARG(0) + 6) = *H(table + i * 2);
    *H(ARG(0) + 10) = *H(table + c->r[8]);
    *H(ARG(0) + 12) = 0;
    *H(ARG(0) + 24) = 0;
    *H(ARG(0) + 14) = *H(table + (i + 2) * 2);
    *H(ARG(0) + 26) = *H(table + (i + 3) * 2);
}

/* (menu, settings): the nine bytes at 0x09523C00 copied out (the menu's +45; the settings' +73 and +45,
 * +47, +77 and +76, +46 and +116, +48, +118, +119, +156), then with the menu's +42 at 2 or 3 and
 * 0x088DD114 answering 2 or more +265 = 1 and +266 = 0x18, else both cleared (s0 kept, 0x10 frame). */
SFA_FUNC(088D64A4, settings_from_3c00_by_42) {
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x10);
    *W(frame_at(c, 0)) = s0;
    s0 = set_s(c, 0, ARG(0));
    ARG(0) = 0x09523C00u;
    *B(s0 + 45) = *B(ARG(0));
    ARG(2) = (uint32_t)S8(ARG(0) + 1);
    *B(ARG(1) + 73) = (uint8_t)ARG(2);
    *B(ARG(1) + 45) = (uint8_t)ARG(2);
    *B(ARG(1) + 47) = *B(ARG(0) + 2);
    ARG(2) = (uint32_t)S8(ARG(0) + 3);
    *B(ARG(1) + 77) = (uint8_t)ARG(2);
    *B(ARG(1) + 76) = (uint8_t)ARG(2);
    ARG(2) = (uint32_t)S8(ARG(0) + 4);
    *B(ARG(1) + 46) = (uint8_t)ARG(2);
    *B(ARG(1) + 116) = (uint8_t)ARG(2);
    *B(ARG(1) + 48) = *B(ARG(0) + 5);
    *B(ARG(1) + 118) = *B(ARG(0) + 6);
    ARG(2) = (uint32_t)S8(ARG(0) + 7);
    *B(ARG(1) + 119) = (uint8_t)ARG(2);
    ARG(0) = (uint32_t)S8(ARG(0) + 8);
    *B(ARG(1) + 156) = (uint8_t)ARG(0);
    ARG(0) = *B(s0 + 42);
    ARG(2) = 3;
    frame_keep_ra(c, 4);
    int ask = ARG(0) == ARG(2);
    ARG(1) = 2;
    if (!ask) ask = ARG(0) == ARG(1);
    int on = 0;
    if (ask) {
        call(c, f_088DD114, 0x088D6530u);
        ARG(0) = (int32_t)RESULT < 2;
        on = ARG(0) == 0;
    }
    if (on) {
        *B(s0 + 265) = 1;
        *B(s0 + 266) = 0x18;
    } else {
        *B(s0 + 265) = 0;
        *B(s0 + 266) = 0;
    }
    s0 = set_s(c, 0, *W(frame_at(c, 0)));
    frame_take_ra(c, 4);
    frame_free(c, 0x10);
}

/* (obj): the same as 0x088427C8 with the table at 0x08A3F380. */
SFA_FUNC(088EA10C, quad_f380_clear_fades) {
    *B(ARG(0) + 55) = 7;
    quad_from_table_98_at(c, 0x08A3F380u);
    *B(ARG(0) + 56) = 1;
    *B(ARG(0) + 136) = 0x80;
    for (int k = 0; k < 4; k++) {
        *B(ARG(0) + 36 + k) = 0;
        *B(ARG(0) + 42 + k) = 0;
        *B(ARG(0) + 48 + k) = 0;
    }
    ARG(1) = 0x10;
    ARG(2) = 8;
    *W(ARG(0) + 112) = 0x10;
    *W(ARG(0) + 116) = 8;
}



void f_0880A6CC(Cpu *c);

/* (menu, texts, x, n): the n texts of the list drawn from the last up at x, 20 apart down from
 * (0xE8 - n * 20) / 2 - 8 (at least 20), the one at the menu's cursor +46 lit (layer 0xB), by 0x0880A6CC
 * (s0..s4 kept, 0x40 frame). */
SFA_FUNC(088DD4EC, draw_text_column_by_46) {
    gaddr s4 = get_s(c, 4);
    gaddr s3 = get_s(c, 3);
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1);
    frame_alloc(c, 0x40);
    t0 = set_reg(c, R_T0, (ARG(3) << 4) + (ARG(3) << 2));
    t0 = set_reg(c, R_T0, 0xE8 - t0);
    t1 = set_reg(c, R_T1, (uint32_t)((int32_t)t0 >> 1) >> 31);
    t0 = set_reg(c, R_T0, t0 + (t1));
    frame_keep_s(c, 36, 1);
    s1 = set_s(c, 1, (uint32_t)((int32_t)t0 >> 1) - 8);
    frame_keep_s(c, 32, 0);
    t0 = set_reg(c, R_T0, (int32_t)s1 < 20);
    s0 = set_s(c, 0, ARG(0));
    frame_keep_s(c, 40, 2);
    frame_keep_s(c, 44, 3);
    frame_keep_s(c, 48, 4);
    frame_keep_ra(c, 52);
    if (t0 != 0) s1 = set_s(c, 1, 0x14);
    s4 = set_s(c, 4, ARG(3) - 1);
    s2 = set_s(c, 2, ARG(2) << 16);
    if ((int32_t)s4 >= 0) {
        ARG(0) = s4 << 4;
        ARG(2) = s4 << 2;
        s3 = set_s(c, 3, s4 << 2);
        ARG(0) += ARG(2);
        s2 = set_s(c, 2, (uint32_t)((int32_t)s2 >> 16));
        s3 = set_s(c, 3, ARG(1) + s3);
        s1 = set_s(c, 1, s1 + (ARG(0)));
        do {
            ARG(1) = *W(s3);
            if (ARG(1) != 0) {
                ARG(2) = (uint32_t)S8(s0 + 46);
                ARG(0) = ARG(2) == s4 ? 0xB : 0xA;
                t0 = set_reg(c, R_T0, ARG(0));
                ARG(3) = (uint32_t)(int32_t)(int16_t)s1;
                ARG(0) = ARG(1);
                ARG(1) = 2;
                ARG(2) = s2; call(c, f_0880A6CC, 0x088DD5A0u);
                t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1);
            }
            s4 = set_s(c, 4, s4 - (1));
            s3 = set_s(c, 3, s3 - (4));
            s1 = set_s(c, 1, s1 - (0x14));
        } while ((int32_t)s4 >= 0);
    }
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(frame_at(c, 32) + 4 * k);
    frame_take_ra(c, 52);
    frame_free(c, 0x40);
}



void f_0882F9D0(Cpu *c);

/* (state, slot): the slot's 24-byte row marked (+63 2, +85 1) and its three picks (+64, +65, +66) rolled
 * by 0x0882F9D0 into +67.. against +62 and the state's +84: the second re-rolled until it differs from the
 * first and the third until it differs from both, up to 16 tries each (s0..s5 and ra kept at +16, 0x30
 * frame). */
SFA_FUNC(088E553C, roll_three_picks) {
    frame_alloc(c, 0x30);
    frame_keep_s(c, 28, 3);
    gaddr s3 = set_s(c, 3, ARG(0) + ARG(1) * 24);
    *B(s3 + 63) = 2;
    *B(s3 + 85) = 1;
    frame_keep_s(c, 20, 1);
    frame_keep_s(c, 24, 2);
    gaddr s1 = set_s(c, 1, ARG(0) + 0x54);
    gaddr s2 = set_s(c, 2, s3 + 0x3E);
    frame_keep_s(c, 16, 0);
    frame_keep_s(c, 32, 4);
    frame_keep_s(c, 36, 5);
    frame_keep_ra(c, 40);
    ARG(0) = s3 + 0x40; ARG(1) = s3 + 0x43; ARG(2) = s2; ARG(3) = s1;
    c->r[8] = ARG(0);
    call(c, f_0882F9D0, 0x088E55ACu);
    gaddr s0 = set_s(c, 0, 0x10);
    gaddr s5 = set_s(c, 5, s3 + 0x41);
    gaddr s4 = set_s(c, 4, s3 + 0x44);
    for (;;) {
        ARG(0) = s5; ARG(1) = s4; ARG(2) = s2; ARG(3) = s1;
        call(c, f_0882F9D0, 0x088E55CCu);
        s0 = set_s(c, 0, (s0 - 1) & 0xFF);
        if (s0 == 0) { s0 = set_s(c, 0, 0x10); break; }
        if (*B(s3 + 65) != *B(s3 + 64)) { s0 = set_s(c, 0, 0x10); break; }
    }
    s5 = set_s(c, 5, s3 + 0x42);
    s4 = set_s(c, 4, s3 + 0x45);
    for (;;) {
        ARG(0) = s5; ARG(1) = s4; ARG(2) = s2; ARG(3) = s1;
        call(c, f_0882F9D0, 0x088E560Cu);
        s0 = set_s(c, 0, (s0 - 1) & 0xFF);
        if (s0 == 0) break;
        if (*B(s3 + 65) == *B(s3 + 64)) continue;
        if (*B(s3 + 66) == *B(s3 + 64)) continue;
        break;
    }
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_s(c, 24, 2);
    frame_take_s(c, 28, 3);
    frame_take_s(c, 32, 4);
    frame_take_s(c, 36, 5);
    frame_take_ra(c, 40);
    frame_free(c, 0x30);
}

/* (window): +93 shown; off its row (+98 against +8 of 0x08E75910) dark (+88 0, +136 0x80, colours 0);
 * on it lit (+88 4, +136 0xFF) and, while the game runs (+6), its colour +112 bounced between 8 and 248 by
 * the step +116, else 0xF8. */
SFA_FUNC_WRAPPED(088EA9B8, row_highlight_pulse, editmode_window) {
    ARG(1) = 0x08E75910u;
    ARG(2) = *H(ARG(0) + 98);
    ARG(3) = *H(ARG(1) + 8);
    int on = ARG(2) == ARG(3);
    ARG(2) = 4;
    uint32_t v;
    if (!on) {
        *B(ARG(0) + 88) = 0;
        *B(ARG(0) + 136) = 0x80;
        v = 0;
    } else {
        ARG(3) = 0xFF;
        *B(ARG(0) + 88) = 4;
        *B(ARG(0) + 136) = 0xFF;
        ARG(1) = *H(ARG(1) + 6);
        if (ARG(1) == 0) {
            v = 0xF8;
        } else {
            ARG(2) = *W(ARG(0) + 112);
            v = ARG(2);
        }
    }
    for (int k = 0; k < 4; k++) {
        *B(ARG(0) + 36 + k) = (uint8_t)v;
        *B(ARG(0) + 42 + k) = (uint8_t)v;
        *B(ARG(0) + 48 + k) = (uint8_t)v;
    }
    if (on && ARG(1) != 0) {
        ARG(1) = *W(ARG(0) + 116);
        ARG(3) = (int32_t)ARG(2) < 8;
        if (ARG(3) != 0 || !((int32_t)ARG(2) < 248)) {
            ARG(3) = (int32_t)ARG(2) < 248;
            ARG(1) = 0 - ARG(1);
            *W(ARG(0) + 116) = ARG(1);
        }
        *W(ARG(0) + 112) = ARG(2) + ARG(1);
    }
    ARG(1) = 1;
    *B(ARG(0) + 93) = 1;
}



void f_0880A6CC(Cpu *c);
void f_08822600(Cpu *c);
void f_0887C4CC(Cpu *c);
void f_088DD114(Cpu *c);
void f_088E3F44(Cpu *c);
void f_088E3F98(Cpu *c);
void f_089F3430(Cpu *c);

/* (slot, record): the record's 208 bytes from +8 into slot's place at 0x09523438; for slot 0 also its 9
 * settings (+0xD8) into 0x09523C00 by 0x089F3430 and spread into 0x09523980's +45 and 0x08E75910 (+73/
 * +45, +47, +77/+76, +46/+116, +48, +118, +119, +156); in modes 2 and 3 of +42, +265/+266 1 and 0x18 when
 * 0x088DD114 gives 2 or more (else clear) (s0, s1 and ra kept at +16). */
SFA_FUNC(088D6688, store_record_slot) {
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1), t2 = get_reg(c, R_T2), t3 = get_reg(c, R_T3);
    frame_alloc(c, 0x20);
    frame_keep_s(c, 16, 0);
    s0 = set_s(c, 0, ARG(1));
    t0 = set_reg(c, R_T0, ARG(0) * 208 + 0x09523438u);
    ARG(3) = s0 + 8;
    frame_keep_s(c, 20, 1);
    frame_keep_ra(c, 24);
    for (ARG(2) = 0, ARG(1) = 0x1A; ARG(1) != 0; ARG(1)--, ARG(2) += 8) {
        t1 = set_reg(c, R_T1, ARG(3) + ARG(2));
        t2 = set_reg(c, R_T2, *W(t1));
        t1 = set_reg(c, R_T1, *W(t1 + 4));
        t3 = set_reg(c, R_T3, t0 + ARG(2));
        *W(t3) = t2;
        *W(t3 + 4) = t1;
    }
    if (ARG(0) == 0) {
        s1 = set_s(c, 1, 0x09523C00u);
        ARG(1) = s0 + 0xD8;
        ARG(0) = s1; ARG(2) = 9;
        call(c, f_089F3430, 0x088D6708u);
        t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
        s0 = set_s(c, 0, 0x09523980u);
        *B(s0 + 45) = (uint8_t)S8(s1);
        ARG(1) = 0x08E75910u;
        ARG(0) = (uint32_t)S8(s1 + 1);
        *B(ARG(1) + 73) = (uint8_t)ARG(0);
        *B(ARG(1) + 45) = (uint8_t)ARG(0);
        *B(ARG(1) + 47) = (uint8_t)S8(s1 + 2);
        ARG(0) = (uint32_t)S8(s1 + 3);
        *B(ARG(1) + 77) = (uint8_t)ARG(0);
        *B(ARG(1) + 76) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(s1 + 4);
        *B(ARG(1) + 46) = (uint8_t)ARG(0);
        *B(ARG(1) + 116) = (uint8_t)ARG(0);
        *B(ARG(1) + 48) = (uint8_t)S8(s1 + 5);
        *B(ARG(1) + 118) = (uint8_t)S8(s1 + 6);
        ARG(3) = 3;
        ARG(2) = (uint32_t)S8(s1 + 7);
        ARG(0) = *B(s0 + 42);
        *B(ARG(1) + 119) = (uint8_t)ARG(2);
        ARG(2) = (uint32_t)S8(s1 + 8);
        *B(ARG(1) + 156) = (uint8_t)ARG(2);
        if (ARG(0) == ARG(3) || ARG(0) == 2) {
            call(c, f_088DD114, 0x088D678Cu);
            t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
            ARG(0) = (int32_t)RESULT < 2;
            if (ARG(0) == 0) {
                ARG(0) = 1; ARG(1) = 0x18;
                *B(s0 + 265) = 1;
                *B(s0 + 266) = 0x18;
            } else {
                ARG(0) = 1;
                *B(s0 + 265) = 0;
                *B(s0 + 266) = 0;
            }
        } else {
            ARG(1) = 2;
            *B(s0 + 265) = 0;
            *B(s0 + 266) = 0;
        }
    } else {
        ARG(0) = 0x09520000u;
    }
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_ra(c, 24);
    frame_free(c, 0x20);
}

/* (screen): the attract notice by its +0 phase: 0 sets 60 at +4 and goes on; 1 shows it (0x088E3F98 0)
 * for that long, then 1800 at +4; 2 (0x088E3F98 1) waits for it or a start press (bit 0x100 of
 * 0x08E75BAC) and plays sound 0x2F; 3 waits for 0x088E3F44; 4 clears +8 and 0x08822600; past 4 (or after
 * 4) the next +24 round with +2, +0 and +47 clear; always the 0x08A0104C text at (0x98, 4) (s0 and ra
 * kept at +32, 0x30 frame). */
SFA_FUNC(088D7AC4, attract_notice_steps) {
    frame_alloc(c, 0x30);
    frame_keep_s(c, 32, 0);
    gaddr s0 = set_s(c, 0, ARG(0));
    ARG(0) = *H(s0);
    frame_keep_ra(c, 36);
    ARG(1) = ARG(0) < 5u;
    int next = 0;
    if (ARG(1) == 0) {
        next = 1;
    } else {
        uint32_t ph = ARG(0);
        c->r[1] = ph == 0 || ph >= 3 ? 4 : ph + 1;
        if (ph == 0) {
            ARG(1) = 0x3C;
            *H(s0 + 4) = 0x3C;
            *H(s0) = (uint16_t)(ph + 1);
            ph = 1;
        }
        if (ph == 1) {
            ARG(0) = 0; call(c, f_088E3F98, 0x088D7B20u);
            ARG(0) = (uint32_t)S16(s0 + 4) - 1;
            *H(s0 + 4) = (uint16_t)ARG(0);
            if ((int16_t)ARG(0) == 0) {
                ARG(1) = 0x708;
                *H(s0 + 4) = 0x708;
                *H(s0) = (uint16_t)(*H(s0) + 1);
            }
        } else if (ph == 2) {
            ARG(0) = 1; call(c, f_088E3F98, 0x088D7B5Cu);
            int go = (*W(0x08E75BA0u + 12) & 0x100) != 0;
            if (!go) {
                ARG(0) = (uint32_t)S16(s0 + 4) - 1;
                *H(s0 + 4) = (uint16_t)ARG(0);
                go = (int16_t)ARG(0) == 0;
            }
            if (go) {
                ARG(0) = 0; ARG(1) = 0x2F; ARG(2) = 0xC0;
                call(c, f_0887C4CC, 0x088D7BA0u);
                *H(s0) = (uint16_t)(*H(s0) + 1);
            }
        } else if (ph == 3) {
            call(c, f_088E3F44, 0x088D7BB8u);
            if (RESULT != 0) *H(s0) = (uint16_t)(*H(s0) + 1);
        } else {
            *W(s0 + 8) = 0;
            call(c, f_08822600, 0x088D7BD8u);
            next = 1;
        }
    }
    if (next) {
        ARG(0) = *H(s0 + 24);
        *H(s0 + 2) = 0;
        *H(s0 + 24) = (uint16_t)(ARG(0) + 1);
        *H(s0) = 0;
        *B(s0 + 47) = 0;
    }
    ARG(0) = 0x08A0104Cu; ARG(1) = 2; ARG(2) = 0x98; ARG(3) = 4; c->r[8] = 9;
    call(c, f_0880A6CC, 0x088D7C0Cu);
    frame_take_s(c, 32, 0);
    frame_take_ra(c, 36);
    frame_free(c, 0x30);
}



void f_089F33E4(Cpu *c);
void f_089FB6A8(Cpu *c);
void f_089FB928(Cpu *c);
void f_089FBA04(Cpu *c);

/* The slot of the 7-byte rows at 0x08B03F18 for a number by the 8-entry list 0x08B03F50 (the last
 * entry from 7 down that matches it), the first row when none does; i is the register the search
 * counts with, j the one it reads through. */
static uint32_t row_for(Cpu *c, int i, int j, uint32_t want) {
    c->r[i] = 7;
    c->r[j] = c->r[i] + c->r[17];
    for (;;) {
        c->r[j] = (uint32_t)S8(c->r[j]);
        if (c->r[j] == want) {
            c->r[j] = c->r[i] << 3;
            return c->r[j] - c->r[i] + c->r[19];
        }
        c->r[i] -= 1;
        c->r[j] = c->r[i] + c->r[17];
        if ((int32_t)c->r[i] < 0) return c->r[19];
    }
}

/* Twelve byte pairs (24 bytes) copied from src to dst, pair by pair. */
static void copy_pairs24(Cpu *c, gaddr src, gaddr dst, int ra, int rb, int rc) {
    c->r[ra] = 0;
    c->r[rc] = 0xC;
    do {
        uint32_t a = (uint32_t)S8(src + c->r[ra]);
        uint32_t b = (uint32_t)S8(src + c->r[ra] + 1);
        c->r[rb] = dst + c->r[ra];
        *B(c->r[rb]) = (uint8_t)a;
        *B(c->r[rb] + 1) = (uint8_t)b;
        c->r[rc] -= 1;
        c->r[ra] += 2;
    } while (c->r[rc] != 0);
}

/* One radar point (as 0x08842A1C, batch 476): the stat (at least 8) as a float in f. */
static void radar_point_stat(Cpu *c, int f, gaddr at) {
    c->r[19] = (uint32_t)S16(at);
    if ((int32_t)c->r[19] < 8) c->r[19] = 8;
    c->f[f] = c->r[19];
    FSET(c, f, (float)(int32_t)c->f[f]);
}

/* (entry, +37 its column): for a +43 4 / 5 entry the column of the 7 x 8 table at 0x08B03EE0 cleared
 * (-1) and then, for each row still unmatched (negative), the first later row with a negative cell
 * whose 7-byte name row (0x08B03F18 by the 0x08B03F50 list) equals its own by 0x089F33E4 over the
 * column's length is paired with it (each cell the other's row) (s0..s7, fp and ra kept at +20,
 * 0x40 frame). */
SFA_FUNC(088E5C28, pair_matching_rows) {
    frame_alloc(c, 0x40);
    ARG(1) = *B(ARG(0) + 43);
    ARG(2) = 4;
    for (int k = 0; k < 8; k++) *W(frame_at(c, 20) + 4 * k) = get_s(c, k);
    *W(frame_at(c, 52)) = get_reg(c, R_S8);
    frame_keep_ra(c, 56);
    int go = ARG(1) == ARG(2);
    ARG(2) = 5;
    if (!go && ARG(1) != ARG(2)) goto out;
    set_s(c, 6, *B(ARG(0) + 37));
    ARG(3) = 0x08B00000u;
    if (get_s(c, 6) == 0) goto out;
    ARG(1) = get_s(c, 6) + 0x31;
    ARG(3) += 0x3EE0;
    ARG(2) = 7;
    ARG(0) = 0xFFFFFFFFu;
    ARG(1) += ARG(3);
    do {
        *B(ARG(1)) = 0xFF;
        ARG(2) -= 1;
        ARG(1) -= 7;
    } while ((int32_t)ARG(2) >= 0);
    set_s(c, 1, 0x08B03F50u);
    set_s(c, 3, 0x08B03F18u);
    *W(frame_at(c, 16)) = ARG(3);
    set_s(c, 5, 0);
    set_reg(c, R_S8, get_s(c, 6) + ARG(3));
    do {
        ARG(0) = (uint32_t)S8(get_reg(c, R_S8));
        set_s(c, 7, get_s(c, 5) + 1);
        if ((int32_t)ARG(0) < 0) {
            set_s(c, 4, row_for(c, 20, 4, get_s(c, 5)));
            set_s(c, 0, get_s(c, 7));
            ARG(0) = (int32_t)get_s(c, 0) < 8;
            if (ARG(0) != 0) {
                ARG(0) = get_s(c, 7) << 3;
                frame_take_s(c, 16, 2);
                ARG(0) = ARG(0) - get_s(c, 7) + get_s(c, 6);
                set_s(c, 2, ARG(0) + get_s(c, 2));
                do {
                    ARG(0) = (uint32_t)S8(get_s(c, 2));
                    if ((int32_t)ARG(0) < 0) {
                        ARG(0) = row_for(c, 4, 5, get_s(c, 0));
                        ARG(1) = ARG(0);
                        ARG(0) = get_s(c, 4);
                        ARG(2) = get_s(c, 6);
                        call(c, f_089F33E4, 0x088E5D64u);
                        if (RESULT == 0) {
                            *B(get_s(c, 2)) = (uint8_t)get_s(c, 5);
                            *B(get_reg(c, R_S8)) = (uint8_t)get_s(c, 0);
                            break;
                        }
                    } else {
                        ARG(0) = 7;
                    }
                    set_s(c, 0, get_s(c, 0) + (1));
                    ARG(0) = (int32_t)get_s(c, 0) < 8;
                    set_s(c, 2, get_s(c, 2) + (7));
                } while (ARG(0) != 0);
            }
        }
        set_s(c, 5, get_s(c, 7));
        ARG(0) = (int32_t)get_s(c, 5) < 7;
        set_reg(c, R_S8, get_reg(c, R_S8) + (7));
    } while (ARG(0) != 0);
out:
    for (int k = 0; k < 8; k++) set_s(c, k, *W(frame_at(c, 20) + 4 * k));
    set_reg(c, R_S8, *W(frame_at(c, 52)));
    frame_take_ra(c, 56);
    frame_free(c, 0x40);
}

/* (slot, names): with the name entry on (+45 of 0x09523980) and not yet done (+262): for a new slot
 * (+192 of names negative) its 24-byte name into the slot's row (+0x3E + 24 * slot, +254 set) and the
 * matching earlier slot's (by the 0x08B03F50 / 0x08B03EE0 tables) from names + 0x18; otherwise each
 * slot from +192 down not yet set takes its 24 bytes of names, and +262 is set. */
SFA_FUNC(088E52A4, name_rows_fill) {
    ARG(2) = 0x09523980u;
    ARG(3) = *B(ARG(2) + 45);
    if (ARG(3) == 0) return;
    ARG(3) = (uint32_t)S8(ARG(2) + 262);
    if (ARG(3) != 0) return;
    ARG(3) = (uint32_t)S8(ARG(1) + 192);
    set_reg(c, R_T0, ARG(3));
    if ((int32_t)ARG(3) < 0) {
        ARG(3) = ARG(0) + ARG(2);
        set_reg(c, R_T1, (uint32_t)S8(ARG(3) + 254));
        set_reg(c, R_T2, 0x08B00000u);
        if (get_reg(c, R_T1) != 0) return;
        set_reg(c, R_T2, 0x08B03F50u);
        set_reg(c, R_T0, (uint32_t)S8(ARG(0) + get_reg(c, R_T2)));
        set_reg(c, R_T3, *B(ARG(2) + 37));
        set_reg(c, R_T0, get_reg(c, R_T0) * 7 + get_reg(c, R_T3));
        set_reg(c, R_T3, (uint32_t)S8(get_reg(c, R_T0) + 0x08B03EE0u - 1));
        set_reg(c, R_T0, 7);
        RETURN(get_reg(c, R_T0) + get_reg(c, R_T2));
        for (;;) {
            RETURN((uint32_t)S8(RESULT));
            if (RESULT == get_reg(c, R_T3)) break;
            set_reg(c, R_T0, get_reg(c, R_T0) - (1));
            RETURN(get_reg(c, R_T0) + get_reg(c, R_T2));
            if ((int32_t)get_reg(c, R_T0) < 0) { set_reg(c, R_T0, 0); break; }
        }
        RETURN(get_reg(c, R_T0) + ARG(2));
        ARG(0) = ARG(0) * 24 + ARG(2) + 0x3E;
        ARG(5) = ARG(1);
        copy_pairs24(c, get_reg(c, R_T1), ARG(0), 10, 13, 11);
        ARG(0) = 1;
        *B(ARG(3) + 254) = 1;
        ARG(0) = (uint32_t)S8(RESULT + 254);
        if (ARG(0) != 0) { ARG(0) = get_reg(c, R_T0) << 3; return; }
        ARG(2) = ARG(2) + get_reg(c, R_T0) * 24 + 0x3E;
        ARG(0) = ARG(1) + 0x18;
        copy_pairs24(c, ARG(0), ARG(2), 5, 10, 7);
        ARG(0) = 1;
        *B(RESULT + 254) = 1;
        return;
    }
    ARG(0) = 1;
    ARG(3) *= 24;
    set_reg(c, R_T1, ARG(2) + ARG(3));
    ARG(3) = ARG(1) + ARG(3);
    ARG(1) = get_reg(c, R_T1) + 0x3E;
    do {
        set_reg(c, R_T1, get_reg(c, R_T0) + ARG(2));
        set_reg(c, R_T2, (uint32_t)S8(get_reg(c, R_T1) + 254));
        int set = get_reg(c, R_T2) != 0;
        set_reg(c, R_T2, 0);
        if (!set) {
            copy_pairs24(c, ARG(3), ARG(1), 10, 12, 11);
            *B(get_reg(c, R_T1) + 254) = (uint8_t)ARG(0);
        }
        set_reg(c, R_T0, get_reg(c, R_T0) - (1));
        ARG(3) -= 24;
        ARG(1) -= 24;
    } while ((int32_t)get_reg(c, R_T0) >= 0);
    *B(ARG(2) + 262) = (uint8_t)ARG(0);
}

/* (chart): the five-point stat chart (as 0x08842A1C, batch 476) of the stats at +20..+28 of 0x09525DA0
 * with the double pair at 0x08A3F378 (s0..s3 and ra kept at the 0x20 frame). */
SFA_FUNC_WRAPPED(088EA498, stat_chart_points_b, editmode_chart) {
    frame_alloc(c, 0x20);
    ARG(2) = 0xBE1D036Au;
    ARG(1) = 0x09525DA0u;
    c->f[13] = ARG(2);
    frame_keep_s(c, 12, 3);
    ARG(2) = 0x3ECCCCCDu;
    c->f[12] = ARG(2);
    frame_keep_s(c, 0, 0);
    frame_keep_s(c, 4, 1);
    frame_keep_s(c, 8, 2);
    frame_keep_ra(c, 16);
    radar_point_stat(c, 14, ARG(1) + 20);
    ARG(2) = 0xBF000000u;
    c->f[15] = ARG(2);
    *H(ARG(0) + 12) = 0;
    FSET(c, 14, FS(c, 14) * FS(c, 15));
    c->f[14] = (uint32_t)CVT_TRUNC(c, FS(c, 14));
    ARG(2) = c->f[14];
    *H(ARG(0) + 24) = (uint16_t)ARG(2);
    static const uint32_t kx[3] = { 0x3EF258BFu, 0x3E962FC9u, 0xBE962FC9u };
    static const int fy[3] = { 13, 12, 12 };
    for (int k = 0; k < 3; k++) {
        radar_point_stat(c, 14, ARG(1) + 22 + 2 * (uint32_t)k);
        ARG(2) = kx[k];
        c->f[15] = ARG(2);
        FSET(c, 15, FS(c, 14) * FS(c, 15));
        int out = k == 2 ? 12 : 14;
        FSET(c, out, FS(c, 14) * FS(c, fy[k]));
        c->f[15] = (uint32_t)CVT_TRUNC(c, FS(c, 15));
        c->f[out] = (uint32_t)CVT_TRUNC(c, FS(c, out));
        ARG(2) = c->f[15];
        *H(ARG(0) + 14 + 2 * (uint32_t)k) = (uint16_t)ARG(2);
        ARG(2) = c->f[out];
        *H(ARG(0) + 26 + 2 * (uint32_t)k) = (uint16_t)ARG(2);
    }
    radar_point_stat(c, 12, ARG(1) + 28);
    ARG(1) = 0xBEF258BFu;
    c->f[14] = ARG(1);
    ARG(2) = 1;
    FSET(c, 14, FS(c, 12) * FS(c, 14));
    *B(ARG(0) + 93) = 1;
    set_s(c, 1, *W(0x08A3F37Cu));
    set_s(c, 0, *W(0x08A3F378u));
    FSET(c, 12, FS(c, 12) * FS(c, 13));
    c->f[14] = (uint32_t)CVT_TRUNC(c, FS(c, 14));
    set_s(c, 3, 0);
    set_s(c, 2, ARG(0));
    c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 12));
    ARG(1) = c->f[14];
    *H(ARG(0) + 20) = (uint16_t)ARG(1);
    ARG(1) = c->f[12];
    *H(ARG(0) + 32) = (uint16_t)ARG(1);
    do {
        ARG(0) = (uint32_t)S16(get_s(c, 2) + 12);
        call(c, f_089FB928, 0x088EA638u);
        ARG(1) = get_reg(c, R_V1); ARG(3) = get_s(c, 1); ARG(0) = RESULT; ARG(2) = get_s(c, 0);
        call(c, f_089FB6A8, 0x088EA64Cu);
        ARG(1) = get_reg(c, R_V1); ARG(0) = RESULT;
        call(c, f_089FBA04, 0x088EA658u);
        *H(get_s(c, 2) + 12) = (uint16_t)RESULT;
        set_s(c, 3, get_s(c, 3) + (1));
        ARG(0) = (int32_t)get_s(c, 3) < 5;
        set_s(c, 2, get_s(c, 2) + (2));
    } while (ARG(0) != 0);
    frame_take_s(c, 0, 0);
    frame_take_s(c, 4, 1);
    frame_take_s(c, 8, 2);
    frame_take_s(c, 12, 3);
    frame_take_ra(c, 16);
    frame_free(c, 0x20);
}



void f_088DD114(Cpu *c);

/* (league, +43 its kind, +37 the rounds): the standings: the entrants (2 ^ n for kinds 4 / 5, n + 1 for
 * kinds 2 / 3; n 3 / 5 / 7 by 0x088DD114's count for the others, 3 for kinds 4 / 5) each scored over
 * the rounds played (+37 - 1, at most n) from the result bytes of 0x08B03F18 (7 per entrant: 1 a win
 * worth the round's points, 0 a draw worth half, others a loss; the points halve each round for kinds
 * 4 / 5) into its 4-byte record at 0x08B03F58 (wins, losses, draws, points), and the order at
 * 0x08B03F78 kept sorted by points then wins (s0..s2 and ra kept at the 0x10 frame). */
SFA_FUNC(088E586C, league_standings) {
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    uint32_t v1 = get_reg(c, R_V1), t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1), t2 = get_reg(c, R_T2), t3 = get_reg(c, R_T3), t4 = get_reg(c, R_T4), t5 = get_reg(c, R_T5), t6 = get_reg(c, R_T6), t7 = get_reg(c, R_T7), t8 = get_reg(c, R_T8), t9 = get_reg(c, R_T9);
    frame_alloc(c, 0x10);
    *W(frame_at(c, 0)) = s0;
    s0 = set_s(c, 0, ARG(0));
    ARG(0) = *B(s0 + 43);
    frame_keep_s(c, 8, 2);
    s2 = set_s(c, 2, 4);
    frame_keep_s(c, 4, 1);
    frame_keep_ra(c, 12);
    s1 = set_s(c, 1, 0);
    if (ARG(0) == s2 || ARG(0) == 5) {
        ARG(1) = *B(s0 + 37) - 1;
        ARG(2) = 3;
        ARG(3) = (uint32_t)(int32_t)(int16_t)ARG(1);
    } else {
        call(c, f_088DD114, 0x088E58C0u);
        v1 = get_reg(c, R_V1); t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3); t4 = get_reg(c, R_T4); t5 = get_reg(c, R_T5); t6 = get_reg(c, R_T6); t7 = get_reg(c, R_T7); t8 = get_reg(c, R_T8); t9 = get_reg(c, R_T9);
        ARG(0) = *B(s0 + 37);
        ARG(1) = RESULT;
        ARG(3) = (ARG(0) - 1) << 16;
        ARG(2) = 3;
        t0 = set_reg(c, R_T0, (int32_t)ARG(1) < 4);
        ARG(0) = *B(s0 + 43);
        ARG(3) = (uint32_t)((int32_t)ARG(3) >> 16);
        if (t0 == 0) ARG(2) = (int32_t)ARG(1) < 6 ? 5 : 7;
        ARG(2) = (uint32_t)(int32_t)(int16_t)ARG(2);
    }
    if (ARG(0) == s2 || ARG(0) == 5) {
        ARG(1) = 5;
        s1 = set_s(c, 1, (uint32_t)(int32_t)(int16_t)(1u << (ARG(2) & 31)));
    } else {
        ARG(1) = 3;
        if (ARG(0) == 2 || ARG(0) == 3) s1 = set_s(c, 1, (uint32_t)(int32_t)(int16_t)(ARG(2) + 1));
    }
    ARG(0) = (int32_t)ARG(2) < (int32_t)ARG(3);
    if (ARG(0) != 0) ARG(3) = ARG(2);
    t0 = set_reg(c, R_T0, 0);
    ARG(0) = (int32_t)t0 < (int32_t)s1;
    ARG(1) = 1;
    if (ARG(0) != 0) {
        ARG(2) = (uint32_t)(int32_t)(int16_t)(ARG(1) << (ARG(2) & 31));
        RETURN(0x08B03F78u);
        t1 = set_reg(c, R_T1, 0x08B03F58u);
        t3 = set_reg(c, R_T3, 0x08B03F18u);
        ARG(0) = 5;
        v1 = set_reg(c, R_V1, t0 << 2);
        do {
            v1 = set_reg(c, R_V1, v1 + (t1));
            *B(v1 + 3) = 0;
            *B(v1 + 2) = 0;
            *B(v1 + 1) = 0;
            *B(v1) = 0;
            t2 = set_reg(c, R_T2, *B(s0 + 43));
            t4 = set_reg(c, R_T4, 2);
            if (t2 == s2 || t2 == ARG(0)) t4 = set_reg(c, R_T4, ARG(2));
            t6 = set_reg(c, R_T6, 0);
            t2 = set_reg(c, R_T2, (int32_t)t6 < (int32_t)ARG(3));
            if (t2 != 0) {
                t5 = set_reg(c, R_T5, (t0 << 3) - t0);
                t2 = set_reg(c, R_T2, t5 + t6);
                do {
                    t2 = set_reg(c, R_T2, (uint32_t)S8(t2 + t3));
                    if (t2 == ARG(1)) {
                        t2 = set_reg(c, R_T2, (uint32_t)S8(v1) + 1);
                        t7 = set_reg(c, R_T7, (uint32_t)S8(v1 + 3));
                        *B(v1) = (uint8_t)t2;
                        *B(v1 + 3) = (uint8_t)(t7 + t4);
                    } else if (t2 == 0) {
                        t2 = set_reg(c, R_T2, (uint32_t)S8(v1 + 2) + 1);
                        t7 = set_reg(c, R_T7, (uint32_t)S8(v1 + 3));
                        t8 = set_reg(c, R_T8, (uint32_t)((int32_t)t4 >> 1));
                        *B(v1 + 2) = (uint8_t)t2;
                        *B(v1 + 3) = (uint8_t)(t7 + t8);
                    } else {
                        t2 = set_reg(c, R_T2, (uint32_t)S8(v1 + 1) + 1);
                        *B(v1 + 1) = (uint8_t)t2;
                    }
                    t2 = set_reg(c, R_T2, *B(s0 + 43));
                    if (t2 == s2 || t2 == ARG(0)) {
                        t2 = set_reg(c, R_T2, (uint32_t)((int32_t)t4 >> 1));
                        t4 = set_reg(c, R_T4, (uint32_t)(int32_t)(int16_t)t2);
                    }
                    t2 = set_reg(c, R_T2, t6 + 1);
                    t6 = set_reg(c, R_T6, (uint32_t)(int32_t)(int16_t)t2);
                    t2 = set_reg(c, R_T2, (int32_t)t6 < (int32_t)ARG(3));
                    int more = t2 != 0;
                    t2 = set_reg(c, R_T2, t5 + t6);
                    if (!more) break;
                } while (1);
            }
            t2 = set_reg(c, R_T2, t0 + RESULT);
            *B(t2) = (uint8_t)t0;
            t2 = set_reg(c, R_T2, t0);
            while ((int32_t)t2 > 0) {
                v1 = set_reg(c, R_V1, t2 + RESULT);
                t4 = set_reg(c, R_T4, (uint32_t)S8(v1));
                t5 = set_reg(c, R_T5, (uint32_t)S8(v1 - 1));
                t7 = set_reg(c, R_T7, (uint32_t)(int32_t)(int8_t)t5);
                t6 = set_reg(c, R_T6, (t4 << 2) + t1);
                t9 = set_reg(c, R_T9, (uint32_t)S8(t6 + 3));
                t8 = set_reg(c, R_T8, (t7 << 2) + t1);
                t7 = set_reg(c, R_T7, (uint32_t)(int32_t)(int8_t)t9);
                t9 = set_reg(c, R_T9, (uint32_t)(int32_t)(int8_t)S8(t8 + 3));
                set_return_address(c, (int32_t)t7 < (int32_t)t9);
                if (return_address(c) != 0) break;
                if (t7 == t9) {
                    t7 = set_reg(c, R_T7, (uint32_t)S8(t8));
                    t6 = set_reg(c, R_T6, (uint32_t)S8(t6));
                    t6 = set_reg(c, R_T6, (int32_t)t7 < (int32_t)t6);
                    if (t6 == 0) break;
                }
                t2 = set_reg(c, R_T2, t2 - 1);
                *B(v1) = (uint8_t)t5;
                t2 = set_reg(c, R_T2, (uint32_t)(int32_t)(int16_t)t2);
                *B(v1 - 1) = (uint8_t)t4;
            }
            t0 = set_reg(c, R_T0, t0 + 1);
            t0 = set_reg(c, R_T0, (uint32_t)(int32_t)(int16_t)t0);
            t2 = set_reg(c, R_T2, (int32_t)t0 < (int32_t)s1);
            v1 = set_reg(c, R_V1, t0 << 2);
        } while (t2 != 0);
    }
    s0 = set_s(c, 0, *W(frame_at(c, 0)));
    frame_take_s(c, 4, 1);
    frame_take_s(c, 8, 2);
    frame_take_ra(c, 12);
    frame_free(c, 0x10);
}



void f_088D7DAC(Cpu *c);
void f_088DE4BC(Cpu *c);
void f_088E52A4(Cpu *c);
void f_088EA1CC(Cpu *c);

/* (kind): a link message sent (0x088DE4BC) from a 0x30 frame. */
SFA_FUNC(088DE664, link_send_a) { framed_call(c, 0x30, 32, f_088DE4BC, 0x088DE674u); }

/* (kind): a link message sent (0x088DE4BC), the second caller. */
SFA_FUNC(088DE680, link_send_b) { framed_call(c, 0x30, 32, f_088DE4BC, 0x088DE690u); }

/* (): the name rows filled (0x088E52A4). */
SFA_FUNC(088E4250, name_rows) { framed_call(c, 0x20, 16, f_088E52A4, 0x088E4260u); }

/* (link): 0x088D7DAC when the link's +42 is 2. */
SFA_FUNC(088D7D9C, link_if_state_2) {
    ARG(0) = *B(ARG(0) + 42);
    ARG(1) = 2;
    if (ARG(0) != ARG(1)) return;
    f_088D7DAC(c);
}

/* (effect): the effect's halves (0x088EA1CC) by its +98 entry of the table at 0x08A3F3A8. */
SFA_FUNC(088EA27C, effect_halves_a) {
    frame_ra_in(c);
    ARG(1) = *H(ARG(0) + 98) << 2;
    ARG(2) = 0x08A3F3A8u;
    call(c, f_088EA1CC, 0x088EA298u);
    frame_out(c);
}

/* (effect): the same by the table at 0x08A3F3D8. */
SFA_FUNC(088EA2A4, effect_halves_b) {
    frame_ra_in(c);
    ARG(1) = *H(ARG(0) + 98) << 2;
    ARG(2) = 0x08A3F3D8u;
    call(c, f_088EA1CC, 0x088EA2C0u);
    frame_out(c);
}



void f_088DD124(Cpu *c);
void f_088E4840(Cpu *c);
void f_088E50E4(Cpu *c);
void f_088EA688(Cpu *c);

/* (flag, rows): with flag clear and 0x088DD124 set, the rows filled by 0x088E50E4. */
SFA_FUNC(088E4214, rows_fill_if) {
    frame_open(c, 0x20, 16, 1, 20);
    gaddr s0 = set_s(c, 0, ARG(1));
    if (ARG(0) == 0) {
        call(c, f_088DD124, 0x088E4230u);
        if (RESULT != 0) { ARG(0) = s0; call(c, f_088E50E4, 0x088E4240u); }
    }
    frame_close(c, 0x20, 16, 1, 20);
}

/* (rec): reset to 8 / 0 (+0 / +2) when 0x088E4840 finds it unset. */
SFA_FUNC(088E492C, rec_default_8) {
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x10);
    *W(frame_at(c, 0)) = s0;
    frame_keep_ra(c, 4);
    s0 = set_s(c, 0, ARG(0));
    call(c, f_088E4840, 0x088E4940u);
    ARG(0) = 8;
    if (RESULT == 0) {
        *H(s0 + 2) = 0;
        *H(s0) = (uint16_t)ARG(0);
    }
    s0 = set_s(c, 0, *W(frame_at(c, 0)));
    frame_take_ra(c, 4);
    frame_free(c, 0x10);
}

/* (_): 0x088EA688 with 0x09525DA0's +44 and its +47 entry (6 bytes each). */
SFA_FUNC(088EA6E4, call_a688_by_5da0) {
    frame_ra_in(c);
    ARG(1) = 0x09525DA0u;
    ARG(2) = (uint32_t)S8(ARG(1) + 47);
    ARG(3) = ARG(2) + ARG(2);
    ARG(1) = (uint32_t)S8(ARG(1) + 44);
    ARG(2) += ARG(3);
    ARG(2) += ARG(2);
    call(c, f_088EA688, 0x088EA70Cu);
    frame_out(c);
}



void f_088DC080(Cpu *c);
void f_088E35B8(Cpu *c);
void f_088E3ED8(Cpu *c);
void hle_sceKernelCreateSema(Cpu *c);
void hle_sceKernelWaitThreadEnd(Cpu *c);
void hle_sceNetFreeThreadinfo(Cpu *c);

/* (rec, data): an empty record (+8 clear) takes the data with +2 100, then 0x088E3ED8 and
 * 0x088E35B8. */
SFA_FUNC(088E48EC, rec_take_data) {
    frame_ra_in(c);
    ARG(2) = ARG(1);
    ARG(3) = *W(ARG(0) + 8);
    ARG(1) = ARG(0);
    ARG(0) = ARG(2);
    if (ARG(3) == 0) {
        ARG(2) = 0x64;
        *W(ARG(1) + 8) = ARG(0);
        *H(ARG(1) + 2) = (uint16_t)ARG(2);
        call(c, f_088E3ED8, 0x088E4918u);
        call(c, f_088E35B8, 0x088E4920u);
    }
    frame_out(c);
}

/* (): the link thread (0x09523740) stopped: its net thread info freed (sceNetFreeThreadinfo) and
 * its end waited for (sceKernelWaitThreadEnd). */
SFA_FUNC(088DEE78, link_thread_stop) {
    frame_alloc(c, 0x20);
    frame_keep_s(c, 16, 0);
    gaddr s0 = set_s(c, 0, 0x09523740u);
    ARG(0) = *W(s0);
    frame_keep_ra(c, 20);
    if ((int32_t)ARG(0) >= 0) {
        call(c, hle_sceNetFreeThreadinfo, 0x088DEEA0u);
        ARG(0) = *W(s0);
        if ((int32_t)ARG(0) >= 0) { ARG(1) = 0; call(c, hle_sceKernelWaitThreadEnd, 0x088DEEB4u); }
    }
    frame_take_s(c, 16, 0);
    frame_take_ra(c, 20);
    frame_free(c, 0x20);
}

/* (): the link buffers (0x08B02EA0 = 0x09316A00) and their semaphore (sceKernelCreateSema
 * ("...", 0, 1, 1, 0) at 0x08B02EA4), then 0x088DC080. */
SFA_FUNC(088DBF3C, link_buffers_init) {
    uint32_t t1 = get_reg(c, R_T1);
    frame_ra_in_at(c, 0x30, 32);
    t1 = get_reg(c, R_T1);
    ARG(0) = 0x09316A00u;
    t1 = set_reg(c, R_T1, 0x08B00000u);
    *W(t1 + 11936) = ARG(0);
    ARG(0) = 0x08A012B8u;
    ARG(1) = 0; ARG(2) = 1; ARG(3) = 1; set_reg(c, R_T0, 0);
    call(c, hle_sceKernelCreateSema, 0x088DBF70u);
    ARG(0) = 0x08B00000u;
    *W(ARG(0) + 11940) = RESULT;
    call(c, f_088DC080, 0x088DBF7Cu);
    frame_out_at(c, 0x30, 32);
}



void f_088DD3DC(Cpu *c);
void f_088DD418(Cpu *c);
void f_088E0EF4(Cpu *c);

/* (): the sum of 0x088E0EF4 over every entry's +228 (0x088DD3DC / 0x088DD418 walk), counting only
 * positive results. */
SFA_FUNC(088E100C, sum_entries) {
    frame_alloc(c, 0x20);
    frame_keep_s(c, 20, 0);
    frame_keep_s(c, 24, 1);
    frame_keep_ra(c, 28);
    gaddr s1 = set_s(c, 1, 0);
    call(c, f_088DD3DC, 0x088E1024u);
    *W(frame_at(c, 16)) = RESULT;
    gaddr s0 = set_s(c, 0, frame_at(c, 0x10));
    for (;;) {
        ARG(0) = s0; call(c, f_088DD418, 0x088E1034u);
        ARG(0) = RESULT;
        ARG(1) = ARG(0) + 0xAC;
        if (ARG(0) == 0) break;
        ARG(0) = *W(ARG(0) + 228);
        call(c, f_088E0EF4, 0x088E1048u);
        ARG(0) = RESULT;
        if ((int32_t)ARG(0) > 0) s1 = set_s(c, 1, ARG(0) + s1);
    }
    RETURN(s1);
    frame_take_s(c, 20, 0);
    frame_take_s(c, 24, 1);
    frame_take_ra(c, 28);
    frame_free(c, 0x20);
}



void f_0882134C(Cpu *c);
void f_088D5664(Cpu *c);
void f_088D6688(Cpu *c);
void f_088D67C4(Cpu *c);
void f_089F3470(Cpu *c);

/* (link): a 228-byte message cleared (0x089F3470) on the stack, filled (0x088D67C4) and sent
 * (0x088D6688 (0, msg)); 0x0882134C (+50 + +55) and 0x088D5664 three times. */
SFA_FUNC(088E57F0, link_send_message) {
    frame_alloc(c, 0x100);
    frame_keep_s(c, 244, 0);
    frame_keep_s(c, 248, 1);
    gaddr s0 = set_s(c, 0, ARG(0));
    gaddr s1 = set_s(c, 1, frame_at(c, 0x10));
    ARG(0) = s1;
    ARG(1) = 0;
    frame_keep_ra(c, 252);
    ARG(2) = 0xE4; call(c, f_089F3470, 0x088E5818u);
    ARG(0) = s0;
    ARG(1) = s1; call(c, f_088D67C4, 0x088E5824u);
    ARG(0) = 0;
    ARG(1) = s1; call(c, f_088D6688, 0x088E5830u);
    ARG(0) = (uint32_t)S16(s0 + 50);
    ARG(1) = *B(s0 + 55);
    ARG(0) += ARG(1); call(c, f_0882134C, 0x088E5840u);
    ARG(0) = s0; call(c, f_088D5664, 0x088E5848u);
    ARG(0) = s0; call(c, f_088D5664, 0x088E5850u);
    ARG(0) = s0; call(c, f_088D5664, 0x088E5858u);
    frame_take_s(c, 244, 0);
    frame_take_s(c, 248, 1);
    frame_take_ra(c, 252);
    frame_free(c, 0x100);
}



void f_088E60CC(Cpu *c);

/* (league): the round's stage for kinds 4 / 5 (+43) by the round (+37): 0..1 stage 23, 2
 * 0x088E60CC + 30, others 0x088E60CC + 32; other kinds return +37 + 22. */
SFA_FUNC(088E6150, league_round_stage) {
    frame_ra_in(c);
    ARG(2) = *B(ARG(0) + 37);
    ARG(1) = *B(ARG(0) + 43);
    ARG(3) = 4;
    RETURN(ARG(2) + 0x16);
    int cup = ARG(1) == ARG(3);
    if (!cup) { ARG(3) = 5; cup = ARG(1) == ARG(3); }
    if (cup) {
        ARG(1) = (int32_t)ARG(2) < 2;
        int early = ARG(1) != 0;
        ARG(1) = (int32_t)ARG(2) < 3;
        if (early && (int32_t)ARG(2) >= 0) RETURN(0x17);
        else if (!early && ARG(1) != 0) { call(c, f_088E60CC, 0x088E61ACu); c->r[2] += 0x1E; }
        else { call(c, f_088E60CC, 0x088E61C4u); c->r[2] += 0x20; }
    }
    frame_out(c);
}



void f_088DCE6C(Cpu *c);
void f_088EA464(Cpu *c);
void f_089F33E4(Cpu *c);
void f_089F3470(Cpu *c);

/* (key, value): when 0x089F33E4 (key, 0x09523824, 6) matches, a 0x94 record on the stack (zeroed,
 * the key's two words) goes to 0x088DCE6C; the value is stored at the result's +228 (or at
 * 0x09523904 on no match). */
SFA_FUNC(088DD08C, make_record_228) {
    frame_alloc(c, 0xC0);
    frame_keep_s(c, 172, 2);
    gaddr s2 = set_s(c, 2, 0x09520000u);
    frame_keep_s(c, 164, 0);
    gaddr s0 = set_s(c, 0, ARG(1));
    s2 = set_s(c, 2, s2 + (0x3820));
    frame_keep_s(c, 168, 1);
    gaddr s1 = set_s(c, 1, ARG(0));
    ARG(1) = s2 + 4;
    frame_keep_ra(c, 176);
    ARG(2) = 6; call(c, f_089F33E4, 0x088DD0BCu);
    if (RESULT != 0) {
        s2 = set_s(c, 2, frame_at(c, 0x10));
        ARG(0) = s2;
        ARG(1) = 0;
        ARG(2) = 0x94; call(c, f_089F3470, 0x088DD0D8u);
        ARG(0) = *W(s1);
        ARG(1) = *W(s1 + 4);
        *W(frame_at(c, 16)) = ARG(0);
        *W(frame_at(c, 20)) = ARG(1);
        ARG(0) = s2; call(c, f_088DCE6C, 0x088DD0F0u);
        s2 = set_s(c, 2, RESULT);
    }
    if (s2 != 0) *W(s2 + 228) = s0;
    frame_take_s(c, 164, 0);
    frame_take_s(c, 168, 1);
    frame_take_s(c, 172, 2);
    frame_take_ra(c, 176);
    frame_free(c, 0xC0);
}

/* (sprite): set up 0xA0 x 0x70 with look 12, colours 0xA0 and layers 7; then 0x088EA464. */
SFA_FUNC(088EA3E4, sprite_setup_a0) {
    frame_ra_in(c);
    ARG(1) = 7;
    *B(ARG(0) + 55) = (uint8_t)ARG(1);
    *B(ARG(0) + 56) = (uint8_t)ARG(1);
    ARG(1) = 0xA0;
    *B(ARG(0) + 2) = 0;
    ARG(2) = 0x70;
    *B(ARG(0) + 136) = (uint8_t)ARG(1);
    *H(ARG(0) + 6) = (uint16_t)ARG(2);
    *H(ARG(0) + 24) = 0;
    ARG(2) = 0xA0;
    *H(ARG(0) + 12) = 0;
    ARG(3) = 0xC;
    *H(ARG(0) + 14) = (uint16_t)ARG(2);
    *H(ARG(0) + 26) = (uint16_t)ARG(3);
    *B(ARG(0) + 39) = 0;
    *B(ARG(0) + 38) = 0;
    *B(ARG(0) + 37) = 0;
    *B(ARG(0) + 36) = 0;
    *B(ARG(0) + 45) = (uint8_t)ARG(1);
    *B(ARG(0) + 44) = (uint8_t)ARG(1);
    *B(ARG(0) + 43) = (uint8_t)ARG(1);
    *B(ARG(0) + 42) = (uint8_t)ARG(1);
    *B(ARG(0) + 51) = (uint8_t)ARG(1);
    *B(ARG(0) + 50) = (uint8_t)ARG(1);
    *B(ARG(0) + 49) = (uint8_t)ARG(1);
    *B(ARG(0) + 48) = (uint8_t)ARG(1);
    call(c, f_088EA464, 0x088EA458u);
    frame_out(c);
}



void f_088EA464(Cpu *c);

/* (sprite): set up 0xA0 x 0x70 with layers 7 / 5, colours 0x80 and 0x20; then 0x088EA464. */
SFA_FUNC(088EA358, sprite_setup_a0_b) {
    frame_ra_in(c);
    ARG(1) = 7;
    ARG(2) = 5;
    *B(ARG(0) + 55) = (uint8_t)ARG(1);
    *B(ARG(0) + 56) = (uint8_t)ARG(2);
    ARG(1) = 0xA0;
    *B(ARG(0) + 2) = 0;
    ARG(2) = 0x70;
    *B(ARG(0) + 136) = (uint8_t)ARG(1);
    ARG(1) = 0xA0;
    *H(ARG(0) + 6) = (uint16_t)ARG(2);
    *H(ARG(0) + 10) = (uint16_t)ARG(1);
    *H(ARG(0) + 14) = 0;
    *H(ARG(0) + 12) = 0;
    *H(ARG(0) + 26) = 0;
    ARG(1) = 0x80;
    *H(ARG(0) + 24) = 0;
    *B(ARG(0) + 39) = (uint8_t)ARG(1);
    *B(ARG(0) + 38) = (uint8_t)ARG(1);
    *B(ARG(0) + 37) = (uint8_t)ARG(1);
    ARG(2) = 0x20;
    *B(ARG(0) + 36) = (uint8_t)ARG(1);
    *B(ARG(0) + 45) = (uint8_t)ARG(2);
    *B(ARG(0) + 44) = (uint8_t)ARG(2);
    *B(ARG(0) + 43) = (uint8_t)ARG(2);
    *B(ARG(0) + 42) = (uint8_t)ARG(2);
    *B(ARG(0) + 51) = (uint8_t)ARG(1);
    *B(ARG(0) + 50) = (uint8_t)ARG(1);
    *B(ARG(0) + 49) = (uint8_t)ARG(1);
    *B(ARG(0) + 48) = (uint8_t)ARG(1);
    call(c, f_088EA464, 0x088EA3D8u);
    frame_out(c);
}



void f_088EA99C(Cpu *c);

/* (sprite): without 0x0950FF4A 0x088EA99C; at step 0 (+129) it grows (+14 by 10, +26 by 6) to 160,
 * then step 1 and 0x0950FF4A 2; later +93 from whether 0x0950FF4A is not 3. */
SFA_FUNC(088EA78C, grow_banner) {
    frame_ra_in(c);
    ARG(1) = 0x0950FF40u;
    ARG(3) = *B(ARG(1) + 10);
    if (ARG(3) == 0) { call(c, f_088EA99C, 0x088EA7B0u); }
    else {
        ARG(2) = *B(ARG(0) + 129);
        if (ARG(2) == 0) {
            ARG(3) = (uint32_t)S16(ARG(0) + 14);
            c->r[8] = (int32_t)ARG(3) < 160;
            ARG(2) += 1;
            if (c->r[8] != 0) {
                ARG(1) = (uint32_t)S16(ARG(0) + 26);
                ARG(2) = ARG(3) + 0xA;
                *H(ARG(0) + 14) = (uint16_t)ARG(2);
                ARG(1) += 6;
                *H(ARG(0) + 26) = (uint16_t)ARG(1);
            } else {
                *B(ARG(0) + 129) = (uint8_t)ARG(2);
                ARG(0) = 2;
                *B(ARG(1) + 10) = (uint8_t)ARG(0);
            }
        } else {
            ARG(1) = 3;
            int three = ARG(3) == ARG(1);
            ARG(1) = 1;
            if (three) *B(ARG(0) + 93) = 0;
            else *B(ARG(0) + 93) = (uint8_t)ARG(1);
        }
    }
    frame_out(c);
}



void f_088DC48C(Cpu *c);
void f_089F33E4(Cpu *c);
void hle_sceKernelSignalSema(Cpu *c);
void hle_sceKernelWaitSema(Cpu *c);

/* (key): under the 0x09523728 lock, the 0x09523720 list's entry whose +4 matches the key
 * (0x089F33E4, 6) is removed with 0x088DC48C (list, entry, previous). */
SFA_FUNC(088DC734, list_remove_key) {
    frame_alloc(c, 0x30);
    frame_keep_s(c, 24, 2);
    gaddr s2 = set_s(c, 2, 0x09523720u);
    frame_keep_s(c, 16, 0);
    gaddr s0 = set_s(c, 0, ARG(0));
    ARG(0) = *W(s2 + 8);
    frame_keep_s(c, 20, 1);
    frame_keep_s(c, 28, 3);
    frame_keep_ra(c, 32);
    gaddr s1 = set_s(c, 1, 0);
    if (ARG(0) != 0) { ARG(1) = 1; ARG(2) = 0; call(c, hle_sceKernelWaitSema, 0x088DC770u); }
    gaddr s3 = set_s(c, 3, *W(s2));
    if (s3 == 0) ARG(0) = *W(s2 + 8);
    else {
        ARG(0) = s3 + 4;
        for (;;) {
            ARG(1) = s0;
            ARG(2) = 6; call(c, f_089F33E4, 0x088DC78Cu);
            int other = RESULT != 0;
            ARG(0) = s2;
            if (!other) {
                ARG(1) = s3;
                ARG(2) = s1; call(c, f_088DC48C, 0x088DC7A0u);
                ARG(0) = *W(s2 + 8);
                break;
            }
            s1 = set_s(c, 1, s3);
            s3 = set_s(c, 3, *W(s1));
            int more = s3 != 0;
            ARG(0) = s3 + 4;
            if (!more) { ARG(0) = *W(s2 + 8); break; }
        }
    }
    if (ARG(0) != 0) { ARG(1) = 1; call(c, hle_sceKernelSignalSema, 0x088DC7CCu); }
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_s(c, 24, 2);
    frame_take_s(c, 28, 3);
    frame_take_ra(c, 32);
    frame_free(c, 0x30);
}



void f_0880A6CC(Cpu *c);
void f_088D5680(Cpu *c);
void f_088DFEF4(Cpu *c);
void f_088E02C0(Cpu *c);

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

/* (tail, a1 the flags, s0 the box): flag 1 checks 0x088DFEF4 (+12): negative 0x088D5680, positive
 * keeps only flag 2; flag 2 counts +4 down, then checks 0x088E02C0 (+16): negative 0x088D5680,
 * positive keeps only flag 1; then the box text; s0, s1 and ra restored from the 0x30 frame. */
SFA_FUNC(088DA7BC, box_wait_tail) {
    ARG(0) = ARG(1) & 1;
    int f1 = ARG(0) != 0;
    ARG(0) = ARG(1) & 2;
    if (f1) {
        ARG(0) = *W(c->r[16] + 12); call(c, f_088DFEF4, 0x088DA7D0u);
        ARG(1) = RESULT;
        ARG(0) = ARG(1);
        if ((int32_t)ARG(1) < 0) {
            ARG(0) = c->r[16]; call(c, f_088D5680, 0x088DA7E4u);
            ARG(1) = *H(c->r[16] + 2);
        } else {
            int pos = (int32_t)ARG(0) > 0;
            ARG(1) = *H(c->r[16] + 2);
            if (pos) {
                ARG(0) = ARG(1) & 2;
                *H(c->r[16] + 2) = (uint16_t)ARG(0);
                ARG(1) = *H(c->r[16] + 2);
            }
        }
        ARG(0) = ARG(1) & 2;
    }
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 4);
        int wait = ARG(0) != 0;
        ARG(0) -= 1;
        if (wait) *H(c->r[16] + 4) = (uint16_t)ARG(0);
        else {
            ARG(0) = *W(c->r[16] + 16); call(c, f_088E02C0, 0x088DA828u);
            ARG(0) = RESULT;
            ARG(1) = ARG(0);
            if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; call(c, f_088D5680, 0x088DA83Cu); }
            else if ((int32_t)ARG(0) > 0) {
                ARG(0) = *H(c->r[16] + 2) & 1;
                *H(c->r[16] + 2) = (uint16_t)ARG(0);
            }
        }
    }
    menu_box_text(c, 0x088DA908u);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}



void f_088D5A74(Cpu *c);
void f_088E516C(Cpu *c);

/* (): for both sides the 0x088E516C (side) record copied: the side's +2 index, its 0x09517A28 /
 * 0x09517A50 header byte, +438/+441 bytes and the list of 3-byte rows; then 0x088D5A74 for each
 * side. */
SFA_FUNC(088D5D18, copy_side_records) {
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1);
    frame_alloc(c, 0x30);
    *W(frame_at(c, 16)) = 0x092E3EA0u;
    *W(frame_at(c, 20)) = 0x092E4338u;
    *W(frame_at(c, 24)) = 0x09517A28u;
    ARG(0) = 0x09517A50u;
    frame_keep_s(c, 32, 0);
    *W(frame_at(c, 28)) = ARG(0);
    gaddr s0 = set_s(c, 0, 0);
    frame_keep_ra(c, 36);
    do {
        ARG(0) = s0; call(c, f_088E516C, 0x088D5D60u);
        t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1);
        ARG(1) = frame_at(c, 0) + (s0 << 2);
        ARG(0) = *W(ARG(1) + 16);
        ARG(2) = RESULT;
        *B(ARG(0) + 2) = (uint8_t)s0;
        ARG(0) = *B(ARG(2) + 1);
        ARG(3) = *W(ARG(1) + 24);
        *B(ARG(3)) = (uint8_t)ARG(0);
        ARG(0) = *B(ARG(2));
        ARG(3) = *W(ARG(1) + 16);
        *B(ARG(3) + 438) = (uint8_t)ARG(0);
        ARG(0) = *B(ARG(2) + 23);
        t0 = set_reg(c, R_T0, *W(ARG(1) + 16));
        *B(t0 + 441) = (uint8_t)ARG(0);
        ARG(0) = *W(ARG(1) + 24);
        t0 = set_reg(c, R_T0, (uint32_t)S8(ARG(0)));
        t0 = set_reg(c, R_T0, (int32_t)t0 < 0);
        ARG(3) = 0;
        if (t0 == 0) {
            t0 = set_reg(c, R_T0, ARG(2) + ARG(3));
            for (;;) {
                t1 = set_reg(c, R_T1, *B(t0 + 2));
                ARG(0) += ARG(3);
                *B(ARG(0) + 3) = (uint8_t)t1;
                ARG(0) = *W(ARG(1) + 24);
                t1 = set_reg(c, R_T1, *B(t0 + 5));
                ARG(0) += ARG(3);
                *B(ARG(0) + 6) = (uint8_t)t1;
                ARG(0) = *W(ARG(1) + 24);
                t1 = set_reg(c, R_T1, *B(t0 + 8));
                ARG(0) += ARG(3);
                *B(ARG(0) + 9) = (uint8_t)t1;
                ARG(0) = *W(ARG(1) + 24);
                t0 = set_reg(c, R_T0, (uint32_t)S8(t0 + 11));
                ARG(0) += ARG(3);
                *B(ARG(0) + 12) = (uint8_t)t0;
                ARG(0) = *W(ARG(1) + 24);
                ARG(3) = (uint32_t)((int32_t)((ARG(3) + 1) << 24) >> 24);
                t0 = set_reg(c, R_T0, (uint32_t)S8(ARG(0)));
                t0 = set_reg(c, R_T0, (int32_t)t0 < (int32_t)ARG(3));
                int stop = t0 != 0;
                t0 = set_reg(c, R_T0, ARG(2) + ARG(3));
                if (stop) break;
            }
        }
        ARG(0) = s0 + 1;
        s0 = set_s(c, 0, (uint32_t)((int32_t)(ARG(0) << 24) >> 24));
        ARG(0) = (int32_t)s0 < 2;
    } while (ARG(0) != 0);
    ARG(0) = *W(frame_at(c, 16)); call(c, f_088D5A74, 0x088D5E2Cu);
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1);
    ARG(0) = *W(frame_at(c, 20)); call(c, f_088D5A74, 0x088D5E34u);
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1);
    frame_take_s(c, 32, 0);
    frame_take_ra(c, 36);
    frame_free(c, 0x30);
}



void f_08804A74(Cpu *c);
void f_088051A0(Cpu *c);
void f_0880AA74(Cpu *c);
void f_0880B57C(Cpu *c);
void f_088152B0(Cpu *c);
void f_08815374(Cpu *c);
void f_0882134C(Cpu *c);
void f_088325DC(Cpu *c);
void f_088DC080(Cpu *c);
void f_088DC42C(Cpu *c);
void f_088DCD40(Cpu *c);
void f_088DD8F4(Cpu *c);
void f_088E1EC4(Cpu *c);
void f_088E3F44(Cpu *c);

/* (screen): by its step (+0): 0 the 0x088E1EC4/0x088DCD40/0x088DC42C setup and on as 1; 1 on
 * 0x088E3F44 0x0880AA74 and on; 2 on once 0x08E7596D is clear; later the 0x08E75910 menu reset
 * (cursor, flags, 0x09525DE4 entries), 0x0882134C, 0x088051A0, the screen loads and 0x088325DC
 * (0x08E75910, 0x092E1228). */
SFA_FUNC(088D7954, menu_return_steps) {
    frame_alloc(c, 0x20);
    frame_keep_s(c, 16, 0);
    set_s(c, 0, ARG(0));
    ARG(0) = *H(get_s(c, 0));
    frame_keep_s(c, 20, 1);
    frame_keep_ra(c, 24);
    set_s(c, 1, 0x08E75910u);
    if ((int32_t)ARG(0) > 0) {
        ARG(1) = (int32_t)ARG(0) < 2;
        int one = ARG(1) != 0;
        ARG(0) = (int32_t)ARG(0) < 3;
        if (one) goto step1;
        if (ARG(0) != 0) {
            ARG(0) = (uint32_t)S8(get_s(c, 1) + 93);
            if (ARG(0) != 0) goto done;
            ARG(0) = *H(get_s(c, 0)) + 1;
            *H(get_s(c, 0)) = (uint16_t)ARG(0);
            goto done;
        }
        goto reset;
    }
    if ((int32_t)ARG(0) < 0) goto reset;
    call(c, f_088E1EC4, 0x088D79ACu);
    call(c, f_088DCD40, 0x088D79B4u);
    call(c, f_088DC42C, 0x088D79BCu);
    ARG(0) = *H(get_s(c, 0)) + 1;
    *H(get_s(c, 0)) = (uint16_t)ARG(0);
step1:
    call(c, f_088E3F44, 0x088D79D0u);
    if (RESULT == 0) goto done;
    call(c, f_0880AA74, 0x088D79E0u);
    ARG(0) = *H(get_s(c, 0)) + 1;
    *H(get_s(c, 0)) = (uint16_t)ARG(0);
    goto done;
reset:
    call(c, f_0880B57C, 0x088D7A10u);
    *H(get_s(c, 1) + 6) = 0;
    *H(get_s(c, 1) + 4) = 0;
    *H(get_s(c, 1) + 2) = 0;
    *H(get_s(c, 1)) = 0;
    ARG(0) = 1;
    *B(get_s(c, 1) + 137) = (uint8_t)ARG(0);
    *B(get_s(c, 1) + 146) = 0;
    *B(get_s(c, 1) + 57) = 0;
    ARG(0) = *B(0x09520000u + 24036);
    *B(get_s(c, 1) + 41) = (uint8_t)ARG(0);
    *B(get_s(c, 1) + 53) = (uint8_t)ARG(0);
    *B(get_s(c, 0) + 34) = 0;
    *W(get_s(c, 0) + 8) = 0;
    *B(get_s(c, 0) + 59) = 0;
    ARG(0) = 0x08A40000u;
    *B(ARG(0) - 5896) = 0;
    ARG(0) = (uint32_t)S16(get_s(c, 0) + 50);
    ARG(1) = *B(get_s(c, 0) + 55);
    ARG(0) += ARG(1); call(c, f_0882134C, 0x088D7A64u);
    ARG(0) = *B(0x08A058A0u + 511); call(c, f_088051A0, 0x088D7A74u);
    ARG(0) = 0x08E70000u;
    *B(ARG(0) + 23448) = 0; call(c, f_08815374, 0x088D7A80u);
    call(c, f_088152B0, 0x088D7A88u);
    call(c, f_088DD8F4, 0x088D7A90u);
    call(c, f_088DC080, 0x088D7A98u);
    ARG(0) = 0; call(c, f_08804A74, 0x088D7AA0u);
    ARG(1) = 0x092E1228u;
    ARG(0) = get_s(c, 1); call(c, f_088325DC, 0x088D7AB0u);
done:
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_ra(c, 24);
    frame_free(c, 0x20);
}



void f_088EA99C(Cpu *c);

/* (panel): without the 0x0950FF4A flag 0x088EA99C; else after the +129 delay (only while the flag
 * is 2) the +42/+48 colour pulse by 2 between 0x40 and 0xA0 (direction +131) copied to +43..+45
 * and +49..+51, and with the flag not 3 +93 set and +10 from the 0x08A3F438 table by
 * 0x0950FF48. */
SFA_FUNC(088EA834, panel_pulse_step) {
    frame_alloc(c, 0x20);
    ARG(1) = 0x0950FF40u;
    ARG(2) = *B(ARG(1) + 10);
    frame_keep_ra(c, 16);
    if (ARG(2) == 0) { call(c, f_088EA99C, 0x088EA858u); goto done; }
    ARG(3) = *B(ARG(0) + 129);
    if (ARG(3) == 0) {
        ARG(1) = 2;
        int other = ARG(2) != ARG(1);
        ARG(1) = ARG(3) + 1;
        if (!other) *B(ARG(0) + 129) = (uint8_t)ARG(1);
        goto done;
    }
    ARG(2) = *B(ARG(0) + 131);
    {
        int up = ARG(2) != 0;
        ARG(3) = *B(ARG(0) + 48);
        if (!up) {
            ARG(3) -= 2;
            uint32_t low = set_reg(c, R_T0, (int32_t)ARG(3) < 64);
            ARG(2) ^= 1;
            if (low != 0) {
                ARG(3) = 0x40;
                *B(ARG(0) + 131) = (uint8_t)ARG(2);
                *B(ARG(0) + 42) = (uint8_t)ARG(3);
                *B(ARG(0) + 48) = (uint8_t)ARG(3);
            } else {
                ARG(2) = *B(ARG(0) + 42);
                *B(ARG(0) + 48) = (uint8_t)ARG(3);
                ARG(2) -= 2;
                *B(ARG(0) + 42) = (uint8_t)ARG(2);
            }
        } else {
            ARG(3) += 2;
            uint32_t below = set_reg(c, R_T0, (int32_t)ARG(3) < 161);
            ARG(2) ^= 1;
            if (below == 0) {
                ARG(3) = 0xA0;
                *B(ARG(0) + 131) = (uint8_t)ARG(2);
                *B(ARG(0) + 42) = (uint8_t)ARG(3);
                *B(ARG(0) + 48) = (uint8_t)ARG(3);
            } else {
                ARG(2) = *B(ARG(0) + 42);
                *B(ARG(0) + 48) = (uint8_t)ARG(3);
                ARG(2) += 2;
                *B(ARG(0) + 42) = (uint8_t)ARG(2);
            }
        }
    }
    ARG(3) = *B(ARG(0) + 48);
    ARG(2) = *B(ARG(0) + 42);
    *B(ARG(0) + 45) = (uint8_t)ARG(2);
    *B(ARG(0) + 44) = (uint8_t)ARG(2);
    *B(ARG(0) + 43) = (uint8_t)ARG(2);
    *B(ARG(0) + 51) = (uint8_t)ARG(3);
    *B(ARG(0) + 50) = (uint8_t)ARG(3);
    *B(ARG(0) + 49) = (uint8_t)ARG(3);
    ARG(2) = *B(ARG(1) + 10);
    ARG(3) = 3;
    {
        int three = ARG(2) == ARG(3);
        ARG(2) = 1;
        if (three) { *B(ARG(0) + 93) = 0; goto done; }
    }
    *B(ARG(0) + 93) = (uint8_t)ARG(2);
    ARG(1) = *B(ARG(1) + 8);
    ARG(2) = 0x08A3F438u;
    ARG(1) = ARG(1) + ARG(1) + ARG(2);
    ARG(1) = (uint32_t)S16(ARG(1));
    *H(ARG(0) + 10) = (uint16_t)ARG(1);
done:
    frame_take_ra(c, 16);
    frame_free(c, 0x20);
}



void f_0882F9D0(Cpu *c);
void f_088E553C(Cpu *c);

/* (a): for each of the 8 slots from 7 down with +254 clear: a fresh pick (0x088E553C with +42 1,
 * else 0x0882F9D0 on the slot's +0x40/+0x43/+0x3E/+0x54) until its +64 matches no set slot (at
 * most 255 tries), then +254 set; +262 1. */
SFA_FUNC(088E565C, slot_unique_picks) {
    frame_alloc(c, 0x40);
    frame_keep_s(c, 24, 2);
    set_s(c, 2, ARG(0) + 0xA8);
    frame_keep_s(c, 16, 0);
    frame_keep_s(c, 28, 3);
    frame_keep_s(c, 32, 4);
    frame_keep_s(c, 36, 5);
    frame_keep_s(c, 40, 6);
    frame_keep_s(c, 44, 7);
    set_s(c, 3, 7);
    set_s(c, 7, get_s(c, 2) + 0x40);
    set_s(c, 6, get_s(c, 2) + 0x43);
    set_s(c, 5, get_s(c, 2) + 0x3E);
    set_s(c, 4, get_s(c, 2) + 0x54);
    set_s(c, 0, ARG(0));
    frame_keep_s(c, 20, 1);
    *W(frame_at(c, 48)) = get_reg(c, R_S8);
    frame_keep_ra(c, 52);
    do {
        set_reg(c, R_S8, get_s(c, 3) + get_s(c, 0));
        ARG(0) = (uint32_t)S8(get_reg(c, R_S8) + 254);
        if (ARG(0) != 0) { set_s(c, 3, get_s(c, 3) - (1)); goto next; }
        ARG(0) = *B(get_s(c, 0) + 42);
        ARG(1) = 1;
        set_s(c, 1, 0);
        if (ARG(0) == ARG(1)) {
            ARG(0) = get_s(c, 0);
            for (;;) {
                ARG(1) = get_s(c, 3); call(c, f_088E553C, 0x088E56D0u);
                ARG(2) = 1;
                ARG(3) = *B(get_s(c, 2) + 64);
                ARG(1) = 7;
                ARG(0) = get_s(c, 0) + 0xA8;
                for (;;) {
                    set_reg(c, R_T0, (uint32_t)S8(ARG(1) + get_s(c, 0) + 254));
                    if (get_reg(c, R_T0) != 0) {
                        set_reg(c, R_T0, *B(ARG(0) + 64));
                        if (get_reg(c, R_T0) == ARG(3)) { ARG(1) -= 1; ARG(2) = 0; break; }
                    }
                    ARG(1) -= 1;
                    int more = (int32_t)ARG(1) >= 0;
                    ARG(0) -= 0x18;
                    if (!more) break;
                }
                set_s(c, 1, (get_s(c, 1) + 1) & 0xFF);
                if (get_s(c, 1) == 0) { ARG(0) = 1; break; }
                ARG(0) = get_s(c, 0);
                if (ARG(2) != 0) { ARG(0) = 1; break; }
            }
        } else {
            ARG(0) = get_s(c, 7);
            for (;;) {
                ARG(1) = get_s(c, 6);
                ARG(2) = get_s(c, 5);
                ARG(3) = get_s(c, 4); call(c, f_0882F9D0, 0x088E5740u);
                ARG(1) = 1;
                ARG(0) = *B(get_s(c, 2) + 64);
                ARG(2) = 7;
                ARG(3) = get_s(c, 0) + 0xA8;
                for (;;) {
                    set_reg(c, R_T0, (uint32_t)S8(ARG(2) + get_s(c, 0) + 254));
                    if (get_reg(c, R_T0) != 0) {
                        set_reg(c, R_T0, *B(ARG(3) + 64));
                        if (get_reg(c, R_T0) == ARG(0)) { ARG(2) -= 1; ARG(1) = 0; break; }
                    }
                    ARG(2) -= 1;
                    int more = (int32_t)ARG(2) >= 0;
                    ARG(3) -= 0x18;
                    if (!more) break;
                }
                set_s(c, 1, (get_s(c, 1) + 1) & 0xFF);
                if (get_s(c, 1) == 0) { ARG(0) = 1; break; }
                ARG(0) = get_s(c, 7);
                if (ARG(1) != 0) { ARG(0) = 1; break; }
            }
        }
        *B(get_reg(c, R_S8) + 254) = (uint8_t)ARG(0);
        set_s(c, 3, get_s(c, 3) - (1));
    next:
        set_s(c, 2, get_s(c, 2) - (0x18));
        set_s(c, 7, get_s(c, 7) - (0x18));
        set_s(c, 6, get_s(c, 6) - (0x18));
        set_s(c, 5, get_s(c, 5) - (0x18));
        set_s(c, 4, get_s(c, 4) - (0x18));
    } while ((int32_t)get_s(c, 3) >= 0);
    ARG(0) = 1;
    *B(get_s(c, 0) + 262) = 1;
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_s(c, 24, 2);
    frame_take_s(c, 28, 3);
    frame_take_s(c, 32, 4);
    frame_take_s(c, 36, 5);
    frame_take_s(c, 40, 6);
    frame_take_s(c, 44, 7);
    set_reg(c, R_S8, *W(frame_at(c, 48)));
    frame_take_ra(c, 52);
    frame_free(c, 0x40);
}



void f_088EA688(Cpu *c);

/* The 088EAAD4 glow: the four levels to +36..+39 when lit, else to +42..+45, the rest and
 * +48..+51 cleared. */
static void glow_set(Cpu *c, int lit, const uint8_t v[4]) {
    for (int i = 0; i < 4; i++) {
        *B(c->r[16] + 36 + i) = lit ? v[i] : 0;
        *B(c->r[16] + 42 + i) = lit ? 0 : v[i];
        *B(c->r[16] + 48 + i) = 0;
    }
}

/* (a): the cell k = 3 row + column of 0x09525DA0 (+45/+46); 0x088EA688 (a, 0x1A, k); the glow
 * (0xFF/0x80/0x40/0x60 when a's +98 is k % 6, else 0x80/0x40/0x20/0x30 for the half row) lit
 * when the 0x08A3E850 bit is set in 0x09525DA0's +12. */
SFA_FUNC_WRAPPED(088EAAD4, cell_glow_set, editmode_cell) {
    uint32_t t2 = get_reg(c, R_T2), t3 = get_reg(c, R_T3);
    frame_alloc(c, 0x20);
    frame_keep_s(c, 20, 1);
    gaddr s1 = set_s(c, 1, 0x09525DA0u);
    frame_keep_s(c, 16, 0);
    gaddr s0 = set_s(c, 0, ARG(0));
    ARG(0) = (uint32_t)S8(s1 + 45);
    frame_keep_s(c, 24, 2);
    gaddr s2 = set_s(c, 2, (uint32_t)S8(s1 + 46));
    ARG(1) = ARG(0) + ARG(0);
    ARG(0) += ARG(1);
    s2 = set_s(c, 2, ARG(0) + s2);
    ARG(0) = s0;
    ARG(1) = 0x1A;
    frame_keep_ra(c, 28);
    ARG(2) = s2; call(c, f_088EA688, 0x088EAB18u);
    t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
    ARG(0) = 6;
    DIV(c, s2, ARG(0));
    t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
    ARG(0) = *H(s0 + 98);
    ARG(2) = 0x08A3E850u;
    ARG(1) = *W(s1 + 12);
    ARG(3) = 1;
    set_reg(c, R_T0, 0x80);
    t2 = set_reg(c, R_T2, c->hi);
    set_reg(c, R_T1, 0x40);
    if (t2 == ARG(0)) {
        ARG(0) = *B(s2 + ARG(2));
        s2 = set_s(c, 2, 0xFF);
        ARG(0) = ARG(3) << (ARG(0) & 31);
        ARG(1) &= ARG(0);
        ARG(0) = 0x60;
        static const uint8_t v[4] = { 0xFF, 0x80, 0x40, 0x60 };
        glow_set(c, ARG(1) != 0, v);
        t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
    } else {
        t2 = set_reg(c, R_T2, (uint32_t)S8(s1 + 45));
        t3 = set_reg(c, R_T3, (uint32_t)((int32_t)t2 >> 1) >> 31);
        t2 = set_reg(c, R_T2, (uint32_t)((int32_t)(t2 + t3) >> 1));
        t3 = set_reg(c, R_T3, t2 + t2);
        t2 = set_reg(c, R_T2, t2 + (t3));
        t2 = set_reg(c, R_T2, t2 + t2);
        ARG(0) = *B(t2 + ARG(0) + ARG(2));
        s1 = set_s(c, 1, 0x20);
        ARG(0) = ARG(3) << (ARG(0) & 31);
        ARG(1) &= ARG(0);
        ARG(0) = 0x30;
        static const uint8_t v[4] = { 0x80, 0x40, 0x20, 0x30 };
        glow_set(c, ARG(1) != 0, v);
    }
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_s(c, 24, 2);
    frame_take_ra(c, 28);
    frame_free(c, 0x20);
}



void f_0880A6CC(Cpu *c);
void f_088DD124(Cpu *c);
void f_088DD22C(Cpu *c);
void f_088E40D8(Cpu *c);
void f_088E4B5C(Cpu *c);
void f_089F31AC(Cpu *c);

/* One 088E5DC8 label: 0x0880A6CC on the second screen (b set), else 0x088E40D8. */
static void label_draw(Cpu *c, uint32_t ra_a, uint32_t ra_b) {
    if (c->r[21] != 0) { c->r[31] = ra_a; f_0880A6CC(c); }
    else { c->r[31] = ra_b; f_088E40D8(c); }
}

/* (a, b): the two name labels: 0x088DD22C; for the first (x 8, or 0xD8 with +32) and the
 * second (the other x) the 0x08B03F50 name by 0x088DD124 / +12 formatted (0x089F31AC with the
 * 0x08A013E8 text) into 0x08A3F118 / 0x08A3F137, drawn at x + 0x34 and b + 0x60, and
 * 0x088E4B5C (a, the name, x, b + 0x75, 0x13 or 0x10 with b, 0xA / 0); the 0x08A013F4 line at
 * b + 0x73; +56 b + 0x12 and +57 the row. */
SFA_FUNC(088E5DC8, name_labels_draw) {
    frame_alloc(c, 0x60);
    frame_keep_s(c, 68, 5);
    set_s(c, 5, ARG(1));
    frame_keep_s(c, 48, 0);
    frame_keep_s(c, 52, 1);
    frame_keep_s(c, 56, 2);
    frame_keep_s(c, 60, 3);
    frame_keep_s(c, 64, 4);
    frame_keep_s(c, 72, 6);
    frame_keep_s(c, 76, 7);
    *W(frame_at(c, 80)) = get_reg(c, R_S8);
    frame_keep_ra(c, 84);
    set_s(c, 2, ARG(0)); call(c, f_088DD22C, 0x088E5E00u);
    ARG(1) = *B(get_s(c, 2) + 32);
    ARG(0) = get_s(c, 5) + 0x70;
    *W(frame_at(c, 32)) = 0x08A013E8u;
    ARG(2) = ARG(0) + 5;
    set_s(c, 4, ARG(0) - 16);
    *W(frame_at(c, 36)) = ARG(2);
    ARG(0) += 3;
    ARG(2) = 0x08A013F4u;
    *W(frame_at(c, 40)) = ARG(0);
    set_s(c, 1, 0x08A3F118u);
    set_reg(c, R_S8, 0x08B03F50u);
    set_s(c, 6, 0x08A3F137u);
    set_s(c, 3, ARG(1) != 0 ? 0xD8 : 8);
    *W(frame_at(c, 44)) = ARG(2);
    set_s(c, 0, get_s(c, 3) + 0x34);
    set_s(c, 7, get_s(c, 5) != 0 ? 0x10 : 0x13);
    call(c, f_088DD124, 0x088E5E70u);
    ARG(0) = RESULT + get_reg(c, R_S8);
    ARG(2) = (uint32_t)S8(ARG(0)) + 1;
    ARG(1) = *W(frame_at(c, 32));
    ARG(0) = get_s(c, 1); call(c, f_089F31AC, 0x088E5E88u);
    ARG(0) = get_s(c, 1);
    ARG(1) = 1;
    ARG(2) = get_s(c, 0);
    ARG(3) = get_s(c, 4);
    ARG(4) = 4;
    label_draw(c, 0x088E5EA8u, 0x088E5EC4u);
    call(c, f_088DD124, 0x088E5ECCu);
    ARG(3) = *W(frame_at(c, 36));
    ARG(0) = get_s(c, 2);
    ARG(1) = RESULT;
    ARG(2) = get_s(c, 3);
    set_reg(c, R_T0, get_s(c, 7));
    ARG(5) = 0xA; call(c, f_088E4B5C, 0x088E5EE8u);
    ARG(0) = *B(get_s(c, 2) + 32);
    set_s(c, 3, *W(get_s(c, 2) + 12));
    frame_take_s(c, 40, 1);
    set_s(c, 0, ARG(0) != 0 ? 8 : 0xD8);
    ARG(0) = get_s(c, 3) + get_reg(c, R_S8);
    ARG(2) = (uint32_t)S8(ARG(0)) + 1;
    ARG(1) = *W(frame_at(c, 32));
    ARG(0) = get_s(c, 6); call(c, f_089F31AC, 0x088E5F18u);
    set_reg(c, R_S8, get_s(c, 0) + 0x34);
    ARG(0) = get_s(c, 6);
    ARG(1) = 1;
    ARG(2) = get_reg(c, R_S8);
    ARG(3) = get_s(c, 4);
    ARG(4) = 4;
    label_draw(c, 0x088E5F38u, 0x088E5F58u);
    set_reg(c, R_S8, *W(get_s(c, 2) + 12));
    ARG(3) = *W(frame_at(c, 36));
    ARG(0) = get_s(c, 2);
    ARG(1) = get_reg(c, R_S8);
    ARG(2) = get_s(c, 0);
    set_reg(c, R_T0, get_s(c, 7));
    ARG(5) = 0; call(c, f_088E4B5C, 0x088E5F78u);
    ARG(0) = *W(frame_at(c, 44));
    ARG(1) = 2;
    ARG(2) = 0xB0;
    ARG(3) = get_s(c, 1);
    ARG(4) = 9;
    label_draw(c, 0x088E5F98u, 0x088E5FB8u);
    ARG(0) = get_s(c, 5) + 0x12;
    *B(get_s(c, 2) + 56) = (uint8_t)ARG(0);
    *B(get_s(c, 2) + 57) = (uint8_t)get_s(c, 7);
    frame_take_s(c, 48, 0);
    frame_take_s(c, 52, 1);
    frame_take_s(c, 56, 2);
    frame_take_s(c, 60, 3);
    frame_take_s(c, 64, 4);
    frame_take_s(c, 68, 5);
    frame_take_s(c, 72, 6);
    frame_take_s(c, 76, 7);
    set_reg(c, R_S8, *W(frame_at(c, 80)));
    frame_take_ra(c, 84);
    frame_free(c, 0x60);
}



void f_08824164(Cpu *c);
void f_088D5A74(Cpu *c);
void f_088E516C(Cpu *c);
void f_089E0DC4(Cpu *c);
void f_089F3470(Cpu *c);

/* One 088D5ACC table byte: the 0x09523438 colour table at 208 side + 60 row (the record's +22)
 * + off, s (the side pointer) in a0. */
static void colour_table_byte(Cpu *c, uint32_t off) {
    ARG(0) = *W(ARG(1) + 16);
    ARG(2) = (uint32_t)S8(c->r[19] + 22);
    ARG(3) = (uint32_t)S8(ARG(0) + 337);
    c->r[8] = ARG(2) << 6;
    c->r[9] = ARG(3) + ARG(3);
    c->r[10] = ARG(3) << 8;
    ARG(3) = (ARG(3) + c->r[9]) << 4;
    ARG(2) <<= 2;
    ARG(3) = c->r[10] - ARG(3);
    ARG(2) = c->r[8] - ARG(2);
    ARG(2) = ARG(3) + ARG(2) + c->r[17];
    ARG(2) = (uint32_t)S8(ARG(2) + off);
}

/* (): for both sides the record 0x088E516C (n) gives: the 0x354-byte 0x09358528 slot cleared
 * (0x089F3470), the side's +2 n and with a colour row (+22) its +338/+386/+376/+449 from the
 * 0x09523438 table, +438/+439, and 0x089E0DC4 (slot, the table's row at +0x1C, 0x3C); without
 * one +338/+386/+438/+376/+439 from the record; then 0x08824164 and 0x088D5A74 for both. */
SFA_FUNC(088D5ACC, sides_from_records) {
    gaddr s4 = get_s(c, 4);
    gaddr s3 = get_s(c, 3);
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x30);
    *W(frame_at(c, 16)) = 0x092E3EA0u;
    ARG(0) = 0x092E4338u;
    *W(frame_at(c, 20)) = ARG(0);
    frame_keep_s(c, 28, 1);
    ARG(0) = 0x09360000u;
    s1 = set_s(c, 1, 0x09523438u);
    frame_keep_s(c, 32, 2);
    frame_keep_s(c, 24, 0);
    frame_keep_s(c, 40, 4);
    s4 = set_s(c, 4, 0);
    s2 = set_s(c, 2, 0x09358528u);
    s0 = set_s(c, 0, s1 + 0x1C);
    frame_keep_s(c, 36, 3);
    frame_keep_ra(c, 44);
    do {
        ARG(0) = s4; call(c, f_088E516C, 0x088D5B24u);
        ARG(0) = 0x354;
        {
            int64_t m = (int64_t)(int32_t)s4 * (int32_t)ARG(0);
            c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
        }
        s3 = set_s(c, 3, RESULT);
        ARG(1) = 0;
        ARG(2) = 0x354;
        ARG(0) = c->lo + s2; call(c, f_089F3470, 0x088D5B44u);
        ARG(1) = frame_at(c, 0) + (s4 << 2);
        ARG(2) = (uint32_t)S8(s3 + 22);
        ARG(0) = *W(ARG(1) + 16);
        *B(ARG(0) + 2) = (uint8_t)s4;
        if ((int32_t)ARG(2) >= 0) {
            colour_table_byte(c, 29);
            *B(ARG(0) + 338) = (uint8_t)ARG(2);
            colour_table_byte(c, 30);
            *B(ARG(0) + 386) = (uint8_t)ARG(2);
            colour_table_byte(c, 31);
            ARG(3) = *W(ARG(1) + 16);
            *B(ARG(0) + 376) = (uint8_t)ARG(2);
            *B(ARG(3) + 449) = (uint8_t)ARG(2);
            ARG(0) = *B(s3);
            ARG(2) = *W(ARG(1) + 16);
            *B(ARG(2) + 438) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)S8(s3 + 11);
            ARG(2) = *W(ARG(1) + 16);
            ARG(3) = 0x354;
            *B(ARG(2) + 439) = (uint8_t)ARG(0);
            ARG(0) = *W(ARG(1) + 16);
            ARG(0) = (uint32_t)S8(ARG(0) + 337);
            ARG(1) = (uint32_t)S8(s3 + 22);
            {
                int64_t m = (int64_t)(int32_t)ARG(0) * (int32_t)ARG(3);
                c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
            }
            ARG(2) = ARG(0) + ARG(0);
            ARG(3) = ARG(0) << 8;
            ARG(0) += ARG(2);
            ARG(2) = ARG(0) << 4;
            ARG(2) = ARG(3) - ARG(2);
            ARG(3) = ARG(1) << 6;
            ARG(1) <<= 2;
            ARG(1) = ARG(3) - ARG(1);
            ARG(0) = c->lo;
            ARG(1) = ARG(2) + ARG(1);
            ARG(0) += s2;
            ARG(1) += s0;
            ARG(2) = 0x3C; call(c, f_089E0DC4, 0x088D5C7Cu);
        } else {
            ARG(0) = *B(s3 + 2);
            ARG(2) = *W(ARG(1) + 16);
            *B(ARG(2) + 338) = (uint8_t)ARG(0);
            ARG(0) = *B(s3 + 5);
            ARG(2) = *W(ARG(1) + 16);
            *B(ARG(2) + 386) = (uint8_t)ARG(0);
            ARG(0) = *B(s3);
            ARG(2) = *W(ARG(1) + 16);
            *B(ARG(2) + 438) = (uint8_t)ARG(0);
            ARG(0) = *B(s3 + 8);
            ARG(2) = *W(ARG(1) + 16);
            *B(ARG(2) + 376) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)S8(s3 + 11);
            ARG(1) = *W(ARG(1) + 16);
            *B(ARG(1) + 439) = (uint8_t)ARG(0);
        }
        ARG(0) = s4 + 1;
        s4 = set_s(c, 4, (uint32_t)(int32_t)(int8_t)ARG(0));
        ARG(0) = (int32_t)s4 < 2;
    } while (ARG(0) != 0);
    ARG(0) = *W(frame_at(c, 16));
    ARG(1) = *W(frame_at(c, 20)); call(c, f_08824164, 0x088D5CE8u);
    ARG(0) = *W(frame_at(c, 16)); call(c, f_088D5A74, 0x088D5CF0u);
    ARG(0) = *W(frame_at(c, 20)); call(c, f_088D5A74, 0x088D5CF8u);
    frame_take_s(c, 24, 0);
    frame_take_s(c, 28, 1);
    frame_take_s(c, 32, 2);
    frame_take_s(c, 36, 3);
    frame_take_s(c, 40, 4);
    frame_take_ra(c, 44);
    frame_free(c, 0x30);
}


void f_088D7D9C(Cpu *c);

/* (): unless the mode +114 of 0x08E75910 is 0xC, only with 0x09523980's +34 set, on into
 * 0x088D7D9C (0 so far). */
SFA_FUNC(088D7D70, mode_c_or_flag_then) {
    ARG(2) = (uint32_t)S8(0x08E75910u + 114);
    ARG(0) = 0x09523980u;
    RETURN(0);
    ARG(1) = 0xC;
    if (ARG(2) != 0xC) {
        ARG(1) = *B(ARG(0) + 34);
        if (ARG(1) == 0) return;
    }
    f_088D7D9C(c);
}



void f_088DEA18(Cpu *c);
void f_088DEE78(Cpu *c);
void f_088DF778(Cpu *c);
void f_088E1EC4(Cpu *c);
void f_088E35B8(Cpu *c);

/* (): the five ending-screen routines 0x088E35B8, 0x088DF778, 0x088E1EC4, 0x088DEE78,
 * 0x088DEA18. */
SFA_FUNC(088D7EDC, screen_parts_run) {
    frame_keep_ra(c, 0);
    call(c, f_088E35B8, 0x088D7EECu);
    call(c, f_088DF778, 0x088D7EF4u);
    call(c, f_088E1EC4, 0x088D7EFCu);
    call(c, f_088DEE78, 0x088D7F04u);
    call(c, f_088DEA18, 0x088D7F0Cu);
    set_return_address(c, *W(frame_at(c, 0)));
}



void f_088D64A4(Cpu *c);
void f_088DD08C(Cpu *c);
void f_088DD124(Cpu *c);
void f_089F3430(Cpu *c);

/* (a, d): unless a or 0x088DD124 is set, the record d's slots (+76 the last, raising the
 * 0x09523980 +54 high mark) handed to 0x088DD08C from the last down, then 0x089F3430
 * (0x09523C00, d, 9) and 0x088D64A4 (0x09523980, 0x08E75910). A 0x30 frame. */
SFA_FUNC(088E4160, record_slots_store) {
    gaddr s3 = get_s(c, 3);
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    frame_alloc(c, 0x30);
    for (int k = 0; k < 4; k++) *W(frame_at(c, 16) + 4 * k) = c->r[16 + k];
    frame_keep_ra(c, 32);
    set_s(c, 0, ARG(1));
    if (ARG(0) == 0) {
        call(c, f_088DD124, 0x088E4188u);
        s3 = set_s(c, 3, 0x09520000u);
        if (RESULT == 0) {
            uint32_t d = get_s(c, 0);
            s2 = set_s(c, 2, *B(d + 76));
            s3 = set_s(c, 3, 0x09523980u);
            if ((int32_t)*B(s3 + 54) < (int32_t)s2) *B(s3 + 54) = (uint8_t)s2;
            if ((int32_t)s2 >= 0) {
                s1 = set_s(c, 1, d + (s2 << 3) + 0xC);
                do {
                    ARG(0) = s1; ARG(1) = s2;
                    call(c, f_088DD08C, 0x088E41C8u);
                    s2 = set_s(c, 2, s2 - (1));
                    s1 = set_s(c, 1, s1 - (8));
                } while ((int32_t)s2 >= 0);
            }
            ARG(0) = 0x09523C00u; ARG(1) = d; ARG(2) = 9;
            call(c, f_089F3430, 0x088E41E8u);
            ARG(0) = s3; ARG(1) = 0x08E75910u;
            call(c, f_088D64A4, 0x088E41F8u);
        }
    }
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(frame_at(c, 16) + 4 * k);
    frame_take_ra(c, 32);
    frame_free(c, 0x30);
}



void f_088D56C4(Cpu *c);
void f_088E3ED8(Cpu *c);
void f_088E3F44(Cpu *c);
void f_088E57F0(Cpu *c);

/* (m): an ending scene's steps by +2: 0 sets +36 to +32 + 1 with 0x088E3ED8 (0x10) and a 0x78
 * wait at +4; 1 counts the wait down; 2 waits on 0x088E3F44; 3 resets (+2, +0) and runs
 * 0x088E57F0; 0x64 runs 0x088D56C4. */
SFA_FUNC(088E6754, ending_scene_steps) {
    uint32_t m = frame_x_in(c);
    uint32_t s = *H(m + 2);
    ARG(0) = s;
    ARG(1) = 0x64;
    if (s == 0x64) { ARG(1) = 3; call1(c, m, f_088D56C4, 0x088E682Cu); frame_s0_out(c); return; }
    if (s == 3) {
        ARG(1) = 2;
        *H(m + 2) = 0;
        *H(m) = 0;
        call1(c, m, f_088E57F0, 0x088E681Cu);
        frame_s0_out(c); return;
    }
    if (s == 2) {
        ARG(1) = 1;
        call(c, f_088E3F44, 0x088E67F0u);
        if (RESULT != 0) *H(m + 2) = (uint16_t)(*H(m + 2) + 1);
        frame_s0_out(c); return;
    }
    ARG(1) = 1;
    if (s != 1 && s != 0) { frame_s0_out(c); return; }
    if (s == 0) {
        ARG(1) = *B(m + 32) + 1;
        ARG(0) = 0x10;
        *B(m + 36) = (uint8_t)ARG(1);
        call(c, f_088E3ED8, 0x088E67A8u);
        ARG(0) = *H(m + 2);
        ARG(1) = 0x78;
        *H(m + 4) = 0x78;
        *H(m + 2) = (uint16_t)(ARG(0) + 1);
    }
    int32_t t = S16(m + 4) - 1;
    *H(m + 4) = (uint16_t)t;
    if ((int16_t)t == 0) *H(m + 2) = (uint16_t)(*H(m + 2) + 1);
    frame_s0_out(c);
}



void f_088D56C4(Cpu *c);
void f_088DD124(Cpu *c);
void f_088DF754(Cpu *c);
void f_088E1444(Cpu *c);
void f_088E448C(Cpu *c);
void f_088E4770(Cpu *c);
void f_088E48EC(Cpu *c);

/* (m): an ending scene's steps by +2: 0 starts a 0xB4 wait at +4 with 0x088E448C (2); 1 counts
 * it down; 2 runs 0x088E4770 and 0x088E1444; 3 0x088DF754 (0x088DD124) and clears +12 / +16 /
 * +37; 4 0x088E48EC (m, 0x81001003); 0x64 0x088D56C4. */
SFA_FUNC(088E683C, ending_scene_steps_b) {
    uint32_t m = frame_x_in(c);
    uint32_t s = *H(m + 2);
    ARG(0) = s;
    ARG(1) = 0x64;
    if (!((int32_t)s < 5)) {
        if (s == 0x64) call1(c, m, f_088D56C4, 0x088E695Cu);
    } else if (s == 0 || s == 1) {
        int32_t t;
        if (s == 0) {
            *H(m + 4) = 0xB4;
            ARG(0) = 2; call(c, f_088E448C, 0x088E68ACu);
            uint32_t st = *H(m + 2);
            ARG(1) = (uint32_t)S16(m + 4);
            *H(m + 2) = (uint16_t)(st + 1);
            t = (int32_t)ARG(1) - 1;
        } else t = S16(m + 4) - 1;
        ARG(1) = (uint32_t)t << 16;
        *H(m + 4) = (uint16_t)t;
        if ((int16_t)t == 0) *H(m + 2) = (uint16_t)(*H(m + 2) + 1);
    } else if (s == 2) {
        call(c, f_088E4770, 0x088E68F8u);
        call(c, f_088E1444, 0x088E6900u);
        *H(m + 2) = (uint16_t)(*H(m + 2) + 1);
    } else if (s == 3) {
        call(c, f_088DD124, 0x088E6918u);
        ARG(0) = RESULT; call(c, f_088DF754, 0x088E6920u);
        uint32_t st = *H(m + 2);
        *W(m + 12) = 0;
        *W(m + 16) = 0;
        *B(m + 37) = 0;
        *H(m + 2) = (uint16_t)(st + 1);
    } else if (s == 4) {
        ARG(0) = m; ARG(1) = 0x81001003u;
        call(c, f_088E48EC, 0x088E694Cu);
    }
    frame_s0_out(c);
}



void f_088D56C4(Cpu *c);
void f_088DD124(Cpu *c);
void f_088DF6B0(Cpu *c);
void f_088DF754(Cpu *c);
void f_088DF828(Cpu *c);
void f_088E135C(Cpu *c);
void f_088E3ED8(Cpu *c);
void f_088E475C(Cpu *c);
void f_088E4780(Cpu *c);
void f_088E48EC(Cpu *c);
void f_088E49A4(Cpu *c);
void f_088E5FF4(Cpu *c);

/* (m): an ending scene's steps by +2 (at, the compare register, keeps the last step tested):
 * 0 clears +39 / +40 and with +37 runs 0x088E475C / 0x088E4780 and moves the scene on (+0 + 1,
 * step 0), else 0x088E3ED8 (1); 1 waits on 0x088DF6B0 for the 0x088DD124 handle to reach 2
 * (skipping step 2), else releases it (0x088DF754); 2 asks 0x088DF828: negative 0x088E48EC,
 * positive steps on; 3 runs 0x088E49A4, 0x088E5FF4 and 0x088E135C; 4 moves the scene on; 0x64
 * releases the handle and ends (0x088D56C4). A 0x20 frame keeping s0 / s1. */
SFA_FUNC(088E61D4, ending_scene_steps_c) {
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    gaddr sp = frame_alloc(c, 0x20);
    *W(sp + 16) = s0;
    uint32_t m = ARG(0);
    s0 = set_s(c, 0, m);
    uint32_t s = *H(m + 2);
    ARG(0) = s;
    *W(sp + 20) = s1;
    *W(sp + 24) = return_address(c);
    ARG(1) = 0x64;
    if (s >= 5) {
        if (s == 0x64) {
            call(c, f_088DD124, 0x088E635Cu);
            ARG(0) = RESULT; call(c, f_088DF754, 0x088E6364u);
            ARG(0) = m; call(c, f_088D56C4, 0x088E636Cu);
        }
        goto out;
    }
    c->r[1] = s + 1 < 4 ? s + 1 : 4;
    switch (s) {
    case 0:
        *B(m + 39) = 0;
        ARG(0) = *B(m + 37);
        *B(m + 40) = 0;
        if (ARG(0) != 0) {
            call(c, f_088E475C, 0x088E6250u);
            call(c, f_088E4780, 0x088E6258u);
            ARG(0) = *H(m);
            *H(m + 2) = 0;
            *H(m) = (uint16_t)(ARG(0) + 1);
        } else {
            ARG(0) = 1; call(c, f_088E3ED8, 0x088E6274u);
            *H(m + 2) = (uint16_t)(*H(m + 2) + 1);
        }
        break;
    case 1: {
        call(c, f_088DD124, 0x088E628Cu);
        s1 = set_s(c, 1, RESULT);
        ARG(0) = s1; call(c, f_088DF6B0, 0x088E6298u);
        if (RESULT == 2) {
            ARG(0) = 2;
            *H(m + 2) = (uint16_t)(*H(m + 2) + 1);
        } else {
            ARG(0) = s1; call(c, f_088DF754, 0x088E62C4u);
        }
        s1 = set_s(c, 1, (uint32_t)*H(m + 2) + 1);
        *H(m + 2) = (uint16_t)s1;
        break;
    }
    case 2:
        call(c, f_088DD124, 0x088E62DCu);
        ARG(0) = RESULT; call(c, f_088DF828, 0x088E62E4u);
        ARG(0) = RESULT;
        ARG(1) = RESULT;
        if ((int32_t)RESULT < 0) { ARG(0) = m; call(c, f_088E48EC, 0x088E62F8u); }
        else if ((int32_t)RESULT > 0) *H(m + 2) = (uint16_t)(*H(m + 2) + 1);
        break;
    case 3:
        ARG(0) = m; call(c, f_088E49A4, 0x088E6320u);
        ARG(0) = m; call(c, f_088E5FF4, 0x088E6328u);
        call(c, f_088E135C, 0x088E6330u);
        *H(m + 2) = (uint16_t)(*H(m + 2) + 1);
        break;
    case 4:
        ARG(0) = *H(m);
        *H(m + 2) = 0;
        *H(m) = (uint16_t)(ARG(0) + 1);
        break;
    }
out:
    s0 = set_s(c, 0, *W(sp + 16));
    s1 = set_s(c, 1, *W(sp + 20));
    set_return_address(c, *W(sp + 24));
    frame_free(c, 0x20);
}



void f_088E69CC(Cpu *c);
void f_088E7380(Cpu *c);

/* (x): the ending's scene by +43: 4 and 5 run 0x088E69CC, the rest 0x088E7380. */
SFA_FUNC(088E5B30, ending_scene_pick) {
    frame_ra_in(c);
    ARG(1) = *B(ARG(0) + 43);
    ARG(2) = 5;
    if (ARG(1) == 4 || ARG(1) == 5) { call(c, f_088E69CC, 0x088E5B58u); }
    else { call(c, f_088E7380, 0x088E5B6Cu); }
    frame_out(c);
}



void f_088E69CC(Cpu *c);
void f_088E7380(Cpu *c);
void f_088E7BD4(Cpu *c);
void f_088E8098(Cpu *c);

/* (s): the ending at state 9 (+0): by the scene +43 (4 / 5 against the rest) either the
 * closing pair 0x088E8098 / 0x088E7BD4 (from +2 2 with the +4 timer run out) or the scene
 * pair 0x088E69CC (clearing 0x08A3F256) / 0x088E7380. */
SFA_FUNC(088E5B78, ending_state_9) {
    frame_ra_in(c);
    uint32_t s = ARG(0);
    ARG(1) = *H(s);
    ARG(2) = 9;
    if (ARG(1) == 9) {
        ARG(1) = *H(s + 2);
        ARG(2) = *B(s + 43);
        ARG(3) = (int32_t)ARG(1) < 2;
        int scene = ARG(3) != 0;
        ARG(1) = 4;
        if (!scene) {
            ARG(3) = (uint32_t)S16(s + 4);
            scene = (int32_t)ARG(3) > 0;
        }
        int pair = ARG(2) == 4 || ARG(2) == 5;
        ARG(1) = 5;
        if (!scene) {
            if (pair) { call(c, f_088E8098, 0x088E5BC8u); }
            else { call(c, f_088E7BD4, 0x088E5BDCu); }
        } else if (pair) {
            call(c, f_088E69CC, 0x088E5C00u);
            ARG(0) = 0x08A40000u;
            *H(0x08A3F256u) = 0;
        } else { call(c, f_088E7380, 0x088E5C1Cu); }
    }
    frame_out(c);
}



void f_088D56C4(Cpu *c);
void f_088E3F44(Cpu *c);
void f_088E448C(Cpu *c);
void f_088E450C(Cpu *c);
void f_088E456C(Cpu *c);
void f_088E45F0(Cpu *c);
void f_088E475C(Cpu *c);
void f_088E48EC(Cpu *c);
void f_088E492C(Cpu *c);
void f_088E4CF0(Cpu *c);
void f_088E5B30(Cpu *c);
void f_088E60A8(Cpu *c);

/* The step dispatch the three screen step machines share: steps 0..5 go by a chain of
 * compares that leaves at (r1) one past the step (5 for the last); the caller then switches. */
static void step_compare_trace(Cpu *c, uint32_t step) {
    c->r[1] = step < 5 ? step + 1 : 5;
}

/* The long countdown (s0 the screen): +6 - 1, and at 0 the screen's fade out 0x088E48EC
 * (0x81001001). */
static void long_timer_down(Cpu *c, uint32_t m, uint32_t ra) {
    ARG(0) = (uint32_t)S16(m + 6) - 1;
    ARG(1) = ARG(0) << 16;
    *H(m + 6) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)ARG(1) >> 16);
    ARG(1) = 0x81000000u;
    if (ARG(0) != 0) return;
    ARG(0) = m; ARG(1) = 0x81001001u;
    c->r[31] = ra; f_088E48EC(c);
}

/* (m): a demo screen's step machine (+2 the step, +4 the timer, +37 its rows). With no rows
 * the screen moves on (+0 + 1, +38 / +2 clear) and only 0x088E5B30 runs. Otherwise by step:
 * 0 the opening cue (0x088E448C: 6 at stage +41 3, else 4 or 5 as +32 + 1 matches it), 120
 * frames; 1 the timer down, then on; 2 the cue 0x088E450C and 120 frames; 3 the timer down,
 * then +6 1 and on (steps 0..3 each draw 0x088E60A8 0xF); 4 on once 0x088E456C says so (+38
 * clear); 5 the screen moves on; 100 ends it (0x088D56C4). Then 0x088E4CF0, 0x088E492C and
 * 0x088E5B30. */
SFA_FUNC(088E6380, demo_screen_steps) {
    frame_alloc(c, 0x20);
    uint32_t m = ARG(0);
    ARG(1) = *B(m + 37);
    frame_keep_s(c, 16, 0);
    frame_keep_ra(c, 20);
    set_s(c, 0, m);
    if (ARG(1) == 0) {
        ARG(0) = (uint32_t)*H(m) + 1;
        *B(m + 38) = 0;
        *H(m) = (uint16_t)ARG(0);
        *H(m + 2) = 0;
        goto finish;
    }
    uint32_t step = *H(m + 2);
    ARG(0) = step;
    ARG(1) = 0x64;
    if (step >= 6) {
        if (step == 0x64) { ARG(0) = m; call(c, f_088D56C4, 0x088E6538u); }
        goto common;
    }
    step_compare_trace(c, step);
    switch (step) {
    case 0:
        ARG(0) = *B(m + 41);
        ARG(1) = 3;
        if (ARG(0) == 3) { ARG(0) = 6; call(c, f_088E448C, 0x088E6408u); }
        else {
            ARG(1) = (uint32_t)*B(m + 32) + 1;
            if (ARG(0) != ARG(1)) { ARG(0) = 5; }
            else { ARG(0) = 4; }
            f_088E448C(c);
        }
        ARG(0) = 0xF; call(c, f_088E60A8, 0x088E643Cu);
        ARG(0) = (uint32_t)*H(m + 2) + 1;
        ARG(1) = 0x78;
        *H(m + 4) = 0x78;
        *H(m + 2) = (uint16_t)ARG(0);
        break;
    case 1:
        ARG(1) = (uint32_t)S16(m + 4) - 1;
        ARG(2) = ARG(1) << 16;
        *H(m + 4) = (uint16_t)ARG(1);
        ARG(1) = (uint32_t)((int32_t)ARG(2) >> 16);
        ARG(0) = step + 1;
        if (ARG(1) == 0) *H(m + 2) = (uint16_t)ARG(0);
        ARG(0) = 0xF; call(c, f_088E60A8, 0x088E647Cu);
        break;
    case 2:
        call(c, f_088E450C, 0x088E648Cu);
        ARG(0) = 0x78;
        *H(m + 4) = 0x78;
        ARG(0) = (uint32_t)*H(m + 2) + 1;
        ARG(1) = (uint32_t)S16(m + 4);
        *H(m + 2) = (uint16_t)ARG(0);
        ARG(0) = ARG(1) - 1;
        goto timer_down;
    case 3:
        ARG(0) = (uint32_t)S16(m + 4) - 1;
timer_down:
        ARG(1) = ARG(0) << 16;
        *H(m + 4) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)ARG(1) >> 16);
        if (ARG(0) == 0) {
            ARG(0) = (uint32_t)*H(m + 2) + 1;
            ARG(1) = 1;
            *H(m + 6) = 1;
            *H(m + 2) = (uint16_t)ARG(0);
        }
        ARG(0) = 0xF; call(c, f_088E60A8, 0x088E64E4u);
        break;
    case 4:
        call(c, f_088E456C, 0x088E64F4u);
        if (RESULT != 0) {
            ARG(0) = (uint32_t)*H(m + 2) + 1;
            *B(m + 38) = 0;
            *H(m + 2) = (uint16_t)ARG(0);
        }
        ARG(0) = 0xF; call(c, f_088E60A8, 0x088E6514u);
        break;
    default: /* 5 */
        ARG(0) = (uint32_t)*H(m) + 1;
        *H(m + 2) = 0;
        *H(m) = (uint16_t)ARG(0);
        break;
    }
common:
    ARG(0) = m; call(c, f_088E4CF0, 0x088E6540u);
    ARG(0) = m; call(c, f_088E492C, 0x088E6548u);
finish:
    ARG(0) = m; call(c, f_088E5B30, 0x088E656Cu);
    frame_take_s(c, 16, 0);
    frame_take_ra(c, 20);
    frame_free(c, 0x20);
}

/* (m): a timed screen's step machine (+2 the step, +4 the short timer, +6 the long one): 0
 * its start (0x088E475C, cue 1) and 60 frames; 1 the short timer down, then 3600 frames (+6)
 * and on; 2 waits for 0x088E45F0 (1), then 60 / 1200 frames and the cue 0x088E450C, the long
 * timer running down meanwhile; 3 the short timer down, then on once 0x088E456C says so, the
 * long timer again meanwhile; 4 on once 0x088E3F44 says so; 5 the screen moves on (+0 + 1,
 * +2 0); 100 ends it (0x088D56C4). Then 0x088E5B30 and 0x088E492C. */
SFA_FUNC(088E657C, timed_screen_steps) {
    frame_alloc(c, 0x20);
    frame_keep_s(c, 16, 0);
    uint32_t m = ARG(0);
    set_s(c, 0, m);
    uint32_t step = *H(m + 2);
    ARG(0) = step;
    frame_keep_ra(c, 20);
    ARG(1) = 0x64;
    if (step >= 6) {
        if (step == 0x64) { ARG(0) = m; call(c, f_088D56C4, 0x088E6734u); }
        goto common;
    }
    step_compare_trace(c, step);
    switch (step) {
    case 0:
        call(c, f_088E475C, 0x088E65ECu);
        ARG(0) = 1; call(c, f_088E448C, 0x088E65F4u);
        ARG(0) = (uint32_t)*H(m + 2) + 1;
        ARG(1) = 0x3C;
        *H(m + 4) = 0x3C;
        *H(m + 2) = (uint16_t)ARG(0);
        break;
    case 1: {
        ARG(1) = (uint32_t)S16(m + 4) - 1;
        ARG(2) = ARG(1) << 16;
        *H(m + 4) = (uint16_t)ARG(1);
        int left = ((int32_t)ARG(2) >> 16) != 0;
        ARG(1) = 0xE10;
        if (left) break;
        ARG(0) = step + 1;
        *H(m + 6) = 0xE10;
        *H(m + 2) = (uint16_t)ARG(0);
        break;
    }
    case 2:
        ARG(0) = 1; call(c, f_088E45F0, 0x088E6640u);
        ARG(0) = 0x3C;
        if (RESULT == 0) { long_timer_down(c, m, 0x088E6690u); break; }
        ARG(1) = 0x4B0;
        *H(m + 4) = 0x3C;
        *H(m + 6) = 0x4B0;
        call(c, f_088E450C, 0x088E6658u);
        ARG(0) = (uint32_t)*H(m + 2) + 1;
        *H(m + 2) = (uint16_t)ARG(0);
        break;
    case 3: {
        uint32_t t = (uint32_t)S16(m + 4);
        ARG(0) = t - 1;
        if (t != 0) { *H(m + 4) = (uint16_t)ARG(0); break; }
        call(c, f_088E456C, 0x088E66B4u);
        if (RESULT == 0) { long_timer_down(c, m, 0x088E66F0u); break; }
        ARG(0) = (uint32_t)*H(m + 2) + 1;
        *H(m + 2) = (uint16_t)ARG(0);
        break;
    }
    case 4:
        call(c, f_088E3F44, 0x088E6700u);
        if (RESULT != 0) {
            ARG(0) = (uint32_t)*H(m + 2) + 1;
            *H(m + 2) = (uint16_t)ARG(0);
        }
        break;
    default: /* 5 */
        ARG(0) = (uint32_t)*H(m) + 1;
        *H(m + 2) = 0;
        *H(m) = (uint16_t)ARG(0);
        break;
    }
common:
    ARG(0) = m; call(c, f_088E5B30, 0x088E673Cu);
    ARG(0) = m; call(c, f_088E492C, 0x088E6744u);
    frame_take_s(c, 16, 0);
    frame_take_ra(c, 20);
    frame_free(c, 0x20);
}



void f_088D55F8(Cpu *c);
void f_088D561C(Cpu *c);
void f_088D5640(Cpu *c);

/* (menu, rows, pads): a vertical list menu's cursor (menu +46) moved by the pads named in the
 * pads mask (1 / 2 / 4: the three pads' held +12 / +56 / +100 and their direction repeats
 * +20 / +64 / +108): 8 up, 4 down (0x088D55F8 each), held within the rows (wrapping to the
 * last below 0, to 0 past the end). 0x100 backs out (0x088D5640, -1), 0x80 chooses (0x088D561C,
 * 1), else 0. netplay.c hosts Dramatic Battle by itself. A 0x10 frame keeping s0..s2 and ra. */
SFA_FUNC_WRAPPED(088DD5D0, list_menu_cursor, netplay_list_menu) {
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    gaddr sp = frame_alloc(c, 0x10);
    *W(sp) = s0;
    s0 = set_s(c, 0, ARG(1));
    ARG(1) = ARG(2) & 0xFF;
    *W(sp + 4) = s1;
    *W(sp + 8) = s2;
    s1 = set_s(c, 1, ARG(0));
    s2 = set_s(c, 2, 0);
    ARG(2) = ARG(1) & 1;
    *W(sp + 12) = return_address(c);
    uint32_t m = get_s(c, 1);
    ARG(0) = (uint32_t)S8(m + 46);
    if (ARG(2) != 0) {
        ARG(2) = 0x08E75BA0u;
        ARG(3) = *W(ARG(2) + 20);
        s2 = set_s(c, 2, *W(ARG(2) + 12));
        ARG(2) = ARG(3) & 0xF;
        s2 = set_s(c, 2, s2 | (ARG(2)));
    }
    ARG(2) = ARG(1) & 2;
    {
        int p2 = ARG(2) != 0;
        ARG(2) = 0x08E70000u;
        if (p2) {
            ARG(2) = 0x08E75BA0u;
            ARG(3) = *W(ARG(2) + 56);
            ARG(2) = *W(ARG(2) + 64);
            s2 = set_s(c, 2, ARG(3) | s2);
            ARG(2) &= 0xF;
            s2 = set_s(c, 2, s2 | (ARG(2)));
        }
    }
    ARG(1) &= 4;
    {
        int p3 = ARG(1) != 0;
        ARG(1) = s2 & 8;
        if (p3) {
            ARG(1) = 0x08E75BA0u;
            ARG(2) = *W(ARG(1) + 100);
            ARG(1) = *W(ARG(1) + 108);
            s2 = set_s(c, 2, ARG(2) | s2);
            ARG(1) &= 0xF;
            s2 = set_s(c, 2, s2 | (ARG(1)));
            ARG(1) = s2 & 8;
        }
    }
    {
        int up = ARG(1) != 0;
        ARG(1) = s2 & 4;
        if (up) {
            ARG(0) -= 1;
            *B(m + 46) = (uint8_t)ARG(0);
            call(c, f_088D55F8, 0x088DD67Cu);
            ARG(0) = (uint32_t)S8(m + 46);
            ARG(1) = s2 & 4;
        }
    }
    if (ARG(1) != 0) {
        ARG(0) += 1;
        *B(m + 46) = (uint8_t)ARG(0);
        call(c, f_088D55F8, 0x088DD698u);
        ARG(0) = (uint32_t)S8(m + 46);
    }
    {
        int neg = (int32_t)ARG(0) < 0;
        ARG(0) = (int32_t)ARG(0) < (int32_t)s0;
        if (neg) {
            ARG(0) = s0 - 1;
            *B(m + 46) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)S8(m + 46);
            ARG(0) = (int32_t)ARG(0) < (int32_t)s0;
        }
    }
    if (ARG(0) == 0) *B(m + 46) = 0;
    ARG(0) = s2 & 0x100;
    {
        int back = ARG(0) != 0;
        ARG(0) = s2 & 0x80;
        if (back) {
            call(c, f_088D5640, 0x088DD6FCu);
            RETURN(0xFFFFFFFFu);
        } else if (ARG(0) != 0) {
            call(c, f_088D561C, 0x088DD6D8u);
            RETURN(1);
        } else RETURN(0);
    }
    s0 = set_s(c, 0, *W(sp));
    s1 = set_s(c, 1, *W(sp + 4));
    s2 = set_s(c, 2, *W(sp + 8));
    set_return_address(c, *W(sp + 12));
    frame_free(c, 0x10);
}



void f_0880A6CC(Cpu *c);
void f_0880E788(Cpu *c);
void f_088DC18C(Cpu *c);
void f_088DD22C(Cpu *c);
void f_088DD84C(Cpu *c);
void f_088DDC30(Cpu *c);
void f_089E4F28(Cpu *c);
void f_089F3470(Cpu *c);
void f_088DDC30(Cpu *c); void f_089E4F28(Cpu *c);

/* (text): a name's record: 0x10 bytes from 0x088DC18C, with a buffer of 0x1020 at +4 that the
   name is drawn into (from its first place of 32), the text at +8 and 1 at +13; it goes to the
   front of the list at 0x08B02EA8. Returns it, or 0 without a text or without room. A frame
   keeping s0, s1. */
SFA_FUNC(088DD9BC, name_record_new) {
    gaddr text = ARG(0);
    uint32_t s0 = c->r[16], s1 = c->r[17], ra = c->r[31];
    gaddr sp = frame_alloc(c, 0x20);
    *W(sp + 16) = s0; *W(sp + 20) = s1; *W(sp + 24) = ra;
    c->r[16] = text;
    uint32_t rec = 0;
    if (text != 0) {
        ARG(0) = 0x10; f_088DC18C(c);
        rec = RESULT;
        c->r[17] = rec;
        if (rec != 0) {
            ARG(0) = rec; ARG(1) = 0; ARG(2) = 0x10; f_089F3470(c);
            ARG(0) = 0x1020; f_088DC18C(c);
            gaddr buf = RESULT;
            *W(rec + 4) = buf;
            if (buf != 0) {
                ARG(0) = (buf & 0xFFFFFFE0u) + 0x20; ARG(1) = text; f_089E4F28(c);
                gaddr head = *W(0x08B02EA8u);
                if (head != 0) *W(rec) = head;
                *W(0x08B02EA8u) = rec;
                *B(rec + 13) = 1;
                *W(rec + 8) = text;
                *B(rec + 14) = 0;
                *B(rec + 15) = 0;
            } else {
                ARG(0) = rec; f_088DD84C(c);
                rec = 0;
            }
        }
    }
    RETURN(rec);
    c->r[16] = s0; c->r[17] = s1; c->r[31] = ra; frame_free(c, 0x20);
}

/* (object): the link's own line: the name of 0x088DD22C's object at (5, 0xD1), a box
   (0x0880E788), and the text the object's +44 names in the table 0x08A3EA28. A 0x30 frame keeping
   s0. */
SFA_FUNC(088D68C8, link_own_line) {
    gaddr o = ARG(0);
    uint32_t s0 = get_s(c, 0), ra = return_address(c);
    frame_alloc(c, 0x30);
    *W(frame_at(c, 32)) = s0; *W(frame_at(c, 36)) = ra;
    set_s(c, 0, o);
    f_088DD22C(c);
    ARG(3) = 0; set_reg(c, R_T0, 0x10);
    ARG(0) = RESULT; ARG(1) = 5; ARG(2) = 0xD1; f_088DDC30(c);
    ARG(3) = 0xDE; set_reg(c, R_T0, 0xC0000026u); set_reg(c, R_T1, 0xE);
    ARG(0) = 2; ARG(1) = 0xC9; ARG(2) = 0xA4; f_0880E788(c);
    ARG(3) = 0xB8; set_reg(c, R_T0, 9);
    ARG(0) = *W(0x08A3EA28u + ((uint32_t)*B(o + 44) << 2)); ARG(1) = 1; ARG(2) = 4; f_0880A6CC(c);
    set_s(c, 0, s0); set_return_address(c, ra); frame_free(c, 0x30);
}



void f_0880ABD4(Cpu *c);
void f_088D7F48(Cpu *c);
void f_088E967C(Cpu *c);
void f_088E973C(Cpu *c);

/* (x, y): unless x's +93 is set, the link's step by x's +22: 0 the next fight and 1 the fight from
   the start, each followed by 0x0880ABD4; 2 the link's start. */
SFA_FUNC(088E9D38, link_step_by_22) {
    gaddr x = ARG(0), y = ARG(1);
    uint32_t ra = return_address(c);
    frame_alloc(c, 0x20);
    *W(frame_at(c, 16)) = ra;
    if (S8(x + 93) == 0) {
        int32_t k = S16(x + 22);
        if (k == 0) {
            ARG(0) = x; ARG(1) = y; f_088E973C(c);
            f_0880ABD4(c);
        } else if (k == 1) {
            ARG(0) = x; ARG(1) = y; f_088E967C(c);
            f_0880ABD4(c);
        } else if (k == 2) { ARG(0) = x; ARG(1) = x; f_088D7F48(c); }
    }
    set_return_address(c, ra); frame_free(c, 0x20);
}


#include "../object/step.h"

void f_088DC18C(Cpu *c);
void f_088DC2C4(Cpu *c);
void f_088DD124(Cpu *c);
void f_088DD314(Cpu *c);
void f_088DF910(Cpu *c);
void f_088DFC10(Cpu *c);
void f_088E066C(Cpu *c);
void f_088E0698(Cpu *c);
void hle_sceKernelSignalSema(Cpu *c);
void hle_sceKernelWaitSema(Cpu *c);

/* (id): a peer's queued packets merged, sent and split back onto the resend queue, register
   for register (s0 the id, then the block; s3 the peer's state from 0x088DD314: +0 the bytes
   left, +2 the bytes in the packet, +6 a mark, +8 the packet, +16 its queue; s5 the lock
   0x08A3EB88, fp the link state 0x095236C0, s7 the resend queue). Nothing for the own id. A
   queue with work (or the mark) runs: a packet is gathered from the queue (0x088E0698, several
   merged into one block of 0x088DC18C when two or more wait, alike ones' payloads packed, the
   rest put back by 0x088E066C), sent (0x088DF910, a failure kept in the link state), and once
   all of it is gone either freed or, for a packet to be kept (+8), split back by four-byte
   pieces into 0x14-byte copies on the resend queue. The mark ends in 0x088DFC10. A 0x40 frame
   keeping s0..s7, fp and ra; a second entry at the split. */
static void peer_send_run(Cpu *c, int at_split) {
    gaddr sp = c->r[29];
    if (at_split) { c->r[18] = 0; goto split; }
    c->r[29] -= 0x40;
    sp = c->r[29];
    *W(sp + 24) = c->r[16]; *W(sp + 28) = c->r[17]; *W(sp + 32) = c->r[18]; *W(sp + 36) = c->r[19];
    *W(sp + 40) = c->r[20]; *W(sp + 44) = c->r[21]; *W(sp + 48) = c->r[22]; *W(sp + 52) = c->r[23];
    *W(sp + 56) = c->r[30]; *W(sp + 60) = c->r[31];
    c->r[16] = ARG(0);
    call(c, f_088DD124, 0x088E1F2Cu);
    ARG(1) = c->r[16];
    c->r[30] = 0x09520000u;
    if (ARG(1) == RESULT) goto out;
    *W(sp + 16) = ARG(1);
    ARG(0) = ARG(1);
    c->r[30] = 0x095236C0u;
    call(c, f_088DD314, 0x088E1F48u);
    c->r[19] = RESULT;
    ARG(0) = 0x81000000u;
    if (c->r[19] == 0) { ARG(0) += 0x1003; *W(c->r[30]) = ARG(0); goto out; }
    ARG(0) = (uint32_t)S8(c->r[19] + 6);
    ARG(1) = *W(c->r[19] + 8);
    c->r[22] = c->r[19] + 0x10;
    ARG(1) |= ARG(0);
    *B(sp + 20) = (uint8_t)ARG(0);
    if (ARG(1) == 0) {
        ARG(0) = *W(c->r[22] + 8);
        ARG(1) = (uint32_t)S8(c->r[30] + 15);
        ARG(0) = (int32_t)ARG(0) < (int32_t)ARG(1);
        if (ARG(0) != 0) { ARG(0) = (uint32_t)S8(sp + 20); goto mark; }
    }
    c->r[23] = c->r[30] + 0x14;
    c->r[21] = 0x08A40000u;
    ARG(0) = *W(c->r[19] + 8);
    for (;;) {
        if (ARG(0) == 0) {
            /* a packet gathered from the queue */
            *H(c->r[19]) = 0;
            ARG(0) = *W(c->r[21] - 5240);
            ARG(1) = 1;
            if (ARG(0) != 0) { ARG(2) = 0; call(c, hle_sceKernelWaitSema, 0x088E1FACu); }
            ARG(0) = *W(c->r[22] + 8);
            ARG(1) = (int32_t)ARG(0) < 2;
            ARG(0) <<= 2;
            if (ARG(1) != 0) {
                ARG(0) = c->r[22]; call(c, f_088E0698, 0x088E20A8u);
                *W(c->r[19] + 8) = RESULT;
                if (RESULT != 0) { ARG(0) = 4; *H(c->r[19]) = 4; }
                ARG(0) = *W(c->r[21] - 5240);
            } else {
                ARG(0) += 0x10; call(c, f_088DC18C, 0x088E1FC4u);
                *W(c->r[19] + 8) = RESULT;
                if (RESULT == 0) ARG(0) = *W(c->r[21] - 5240);
                else {
                    c->r[18] = *W(c->r[22] + 8);
                    c->r[16] = 0;
                    ARG(0) = (int32_t)c->r[16] < (int32_t)c->r[18];
                    c->r[17] = 0;
                    if (ARG(0) == 0) ARG(0) = *W(c->r[21] - 5240);
                    else for (;;) {
                        ARG(0) = c->r[22]; call(c, f_088E0698, 0x088E1FE8u);
                        ARG(0) = RESULT;
                        if (ARG(0) == 0) { ARG(0) = *W(c->r[21] - 5240); break; }
                        ARG(1) = *W(c->r[19] + 8);
                        if (c->r[16] == 0) {
                            /* the first: the whole head copied */
                            ARG(2) = *W(ARG(0));
                            ARG(3) = *W(ARG(0) + 4);
                            c->r[8] = *W(ARG(0) + 8);
                            *W(ARG(1)) = ARG(2);
                            ARG(2) = *W(ARG(0) + 12);
                            *W(ARG(1) + 4) = ARG(3);
                            *W(ARG(1) + 8) = c->r[8];
                            *W(ARG(1) + 12) = ARG(2);
                            call(c, f_088DC2C4, 0x088E207Cu);
                            ARG(0) = (uint32_t)S16(c->r[19]) + 4;
                            *H(c->r[19]) = (uint16_t)ARG(0);
                            c->r[16] += 1;
                        } else {
                            ARG(2) = *W(ARG(1) + 4);
                            ARG(3) = *W(ARG(0) + 4);
                            int alike = ARG(2) == ARG(3);
                            if (alike) {
                                ARG(2) = *B(ARG(1) + 8);
                                ARG(3) = *B(ARG(0) + 8);
                                alike = ARG(2) == ARG(3);
                                ARG(2) = ARG(0) + 0xC;
                            }
                            if (alike) {
                                /* alike: its payload word packed on */
                                ARG(1) += c->r[17];
                                ARG(2) = *W(ARG(2));
                                ARG(1) += 0xC;
                                *W(ARG(1)) = ARG(2);
                                ARG(1) = (uint32_t)S16(c->r[19]) + 4;
                                *H(c->r[19]) = (uint16_t)ARG(1);
                                call(c, f_088DC2C4, 0x088E203Cu);
                                c->r[16] += 1;
                            } else {
                                ARG(1) = ARG(0);
                                ARG(0) = c->r[22]; call(c, f_088E066C, 0x088E2050u);
                                c->r[16] += 1;
                            }
                        }
                        ARG(0) = (int32_t)c->r[16] < (int32_t)c->r[18];
                        c->r[17] += 4;
                        if (ARG(0) == 0) { ARG(0) = *W(c->r[21] - 5240); break; }
                    }
                }
            }
            if (ARG(0) != 0) {
                ARG(1) = 1; call(c, hle_sceKernelSignalSema, 0x088E20CCu);
                ARG(1) = *W(c->r[19] + 8);
            } else ARG(1) = *W(c->r[19] + 8);
            if (ARG(1) == 0) { *H(c->r[19]) = 0; *H(c->r[19] + 2) = 0; goto done; }
            ARG(0) = (uint32_t)S16(c->r[19]);
            if (ARG(0) == 0) {
                ARG(0) = ARG(1); call(c, f_088DC2C4, 0x088E20ECu);
                *W(c->r[19] + 8) = 0;
                *H(c->r[19] + 2) = 0;
                goto done;
            }
            *H(c->r[19] + 2) = (uint16_t)ARG(0);
            ARG(0) = *W(c->r[19] + 8);
            ARG(1) = (uint32_t)S16(c->r[19] + 2);
        } else ARG(1) = (uint32_t)S16(c->r[19] + 2);
        /* the rest of the packet sent */
        ARG(2) = (uint32_t)S16(c->r[19]);
        ARG(3) = ARG(0) + 0xC;
        ARG(1) -= ARG(2);
        ARG(1) = ARG(3) + ARG(1);
        ARG(3) = *W(ARG(0) + 4);
        ARG(0) = *W(sp + 16);
        call(c, f_088DF910, 0x088E2128u);
        ARG(0) = RESULT;
        if ((int32_t)ARG(0) <= 0) {
            if ((int32_t)ARG(0) >= 0) { ARG(0) = (uint32_t)S8(sp + 20); goto mark; }
            *W(c->r[30]) = ARG(0);
            goto done;
        }
        ARG(1) = (uint32_t)S16(c->r[19]);
        ARG(0) = ARG(1) - ARG(0);
        *H(c->r[19]) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[19]);
        if (ARG(0) != 0) { ARG(0) = *W(c->r[30]); goto again; }
        ARG(0) = *W(c->r[19] + 8);
        ARG(1) = *B(ARG(0) + 8);
        if (ARG(1) == 0) {
            if (ARG(0) == 0) { ARG(0) = *W(c->r[30]); goto again; }
            call(c, f_088DC2C4, 0x088E228Cu);
            *W(c->r[19] + 8) = 0;
            ARG(0) = *W(c->r[30]);
            goto again;
        }
        c->r[20] = (uint32_t)S16(c->r[19] + 2) >> 2;
        ARG(1) = (int32_t)c->r[20] < 2;
        c->r[18] = 0;
        if (ARG(1) != 0) {
            /* one piece: the packet itself back on the resend queue */
            ARG(1) = *W(c->r[21] - 5240);
            if (ARG(1) == 0) ARG(1) = ARG(0);
            else {
                ARG(0) = ARG(1); ARG(1) = 1; ARG(2) = 0;
                call(c, hle_sceKernelWaitSema, 0x088E218Cu);
                ARG(0) = *W(c->r[19] + 8);
                ARG(1) = ARG(0);
            }
            ARG(0) = c->r[23]; call(c, f_088E066C, 0x088E219Cu);
            *W(c->r[19] + 8) = 0;
            ARG(0) = *W(c->r[21] - 5240);
            if (ARG(0) != 0) { ARG(1) = 1; call(c, hle_sceKernelSignalSema, 0x088E21B4u); }
            ARG(0) = *W(c->r[30]);
            goto again;
        }
split:
        /* several pieces: each four bytes in a 0x14-byte copy of the head */
        ARG(1) = (int32_t)c->r[18] < (int32_t)c->r[20];
        c->r[17] = 0;
        if (ARG(1) != 0) {
            do {
                ARG(0) = 0x14; call(c, f_088DC18C, 0x088E21D4u);
                c->r[16] = RESULT;
                if (c->r[16] != 0) {
                    ARG(0) = *W(c->r[19] + 8);
                    ARG(1) = *W(ARG(0));
                    ARG(2) = *W(ARG(0) + 4);
                    ARG(3) = *W(ARG(0) + 8);
                    *W(c->r[16]) = ARG(1);
                    ARG(0) = *W(ARG(0) + 12);
                    *W(c->r[16] + 4) = ARG(2);
                    *W(c->r[16] + 8) = ARG(3);
                    *W(c->r[16] + 12) = ARG(0);
                    ARG(0) = *W(c->r[19] + 8);
                    ARG(1) = c->r[16] + 0xC;
                    ARG(0) = *W(ARG(0) + c->r[17] + 0xC);
                    *W(ARG(1)) = ARG(0);
                    ARG(0) = *W(c->r[21] - 5240);
                    ARG(1) = 1;
                    if (ARG(0) != 0) { ARG(2) = 0; call(c, hle_sceKernelWaitSema, 0x088E2230u); }
                    ARG(0) = c->r[23]; ARG(1) = c->r[16];
                    call(c, f_088E066C, 0x088E223Cu);
                    c->r[16] = *W(c->r[21] - 5240);
                    ARG(0) = c->r[16];
                    if (c->r[16] != 0) { ARG(1) = 1; call(c, hle_sceKernelSignalSema, 0x088E2250u); }
                }
                c->r[18] += 1;
                ARG(0) = (int32_t)c->r[18] < (int32_t)c->r[20];
                c->r[17] += 4;
            } while (ARG(0) != 0);
            ARG(0) = *W(c->r[19] + 8);
        }
        if (ARG(0) == 0) { ARG(0) = *W(c->r[30]); goto again; }
        call(c, f_088DC2C4, 0x088E2274u);
        *W(c->r[19] + 8) = 0;
        ARG(0) = *W(c->r[30]);
again:
        if (ARG(0) != 0) goto done;
        ARG(0) = *W(c->r[19] + 8);
    }
done:
    ARG(0) = (uint32_t)S8(sp + 20);
mark:
    if (ARG(0) != 0) {
        ARG(0) = *W(sp + 16); call(c, f_088DFC10, 0x088E22C4u);
        *B(c->r[19] + 6) = 0;
    }
out:
    c->r[16] = *W(sp + 24); c->r[17] = *W(sp + 28); c->r[18] = *W(sp + 32); c->r[19] = *W(sp + 36);
    c->r[20] = *W(sp + 40); c->r[21] = *W(sp + 44); c->r[22] = *W(sp + 48); c->r[23] = *W(sp + 52);
    c->r[30] = *W(sp + 56); c->r[31] = *W(sp + 60);
    c->r[29] += 0x40;
}

SFA_FUNC(088E1EF8, link_peer_send) { peer_send_run(c, 0); }

/* Where the original branches in at the split (s3 the peer, s4 the pieces). */
SFA_FUNC(088E21BC, link_peer_send_at_split) { peer_send_run(c, 1); }


void f_0887C4CC(Cpu *c);

/* A plain cue at volume 0, pan 0xC0. */
static void menu_cue(Cpu *c, uint32_t cue, uint32_t back) {
    uint32_t ra = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = ra;
    ARG(0) = 0; ARG(1) = cue; ARG(2) = 0xC0;
    c->r[31] = back; f_0887C4CC(c);
    c->r[31] = ra;
    c->r[29] += 0x20;
}

SFA_FUNC(088D55F8, menu_cue_38) { menu_cue(c, 0x38, 0x088D5610u); }

SFA_FUNC(088D561C, menu_cue_39) { menu_cue(c, 0x39, 0x088D5634u); }

SFA_FUNC(088D5640, menu_cue_2f) { menu_cue(c, 0x2F, 0x088D5658u); }



SFA_FUNC(088E9FD4, step_088E9FD4) { run_step(c, *B(ARG(0) + 128), 0x08A3F348u, 5, 0x088E9FFCu); }

SFA_FUNC(088EA464, step_088EA464) { run_step(c, *B(ARG(0) + 92), 0x08A3F408u, 5, 0x088EA48Cu); }



#define SESSION_TINY1  0x09523820u   /* the network session's records (0x088DDxxx) */

SFA_FUNC(088D6438, nothing_088D6438) { (void)c; }

/* (object or 0): +13 cleared. */
SFA_FUNC(088DDB68, clear_13_if_any) { gaddr o = ARG(0); if (o) *B(o + 13) = 0; }

/* The session's +240 = 1. */
SFA_FUNC(088DD02C, session_240_1) { *B(SESSION_TINY1 + 240) = 1; }

/* The session's +236 / +228 words, and the addresses of its +4 and +172. */
SFA_FUNC(088DD114, session_236) { RETURN(*W(SESSION_TINY1 + 236)); }

SFA_FUNC(088DD124, session_228) { RETURN(*W(SESSION_TINY1 + 228)); }

SFA_FUNC(088DD22C, session_at_4) { RETURN(SESSION_TINY1 + 4); }

SFA_FUNC(088DD304, session_at_172) { RETURN(SESSION_TINY1 + 0xAC); }



#define SESSION_TINY2 0x09523820u
#define WRAP10(back, fn) wrap(c, 0x10, 0, back, fn)

void f_08822600(Cpu *c);

/* (record): +49 and +20 cleared, then 0x08822600. */
SFA_FUNC(088E30DC, clear_49_20_then_08822600) {
    gaddr r = ARG(0);
    *B(r + 49) = 0; *W(r + 20) = 0;
    WRAP10(0x088E30F0u, f_08822600);
}

/* (record): the byte at 0x08A3E960 + its +42 + its +43. */
SFA_FUNC(088D5A54, byte_by_42_43) { gaddr r = ARG(0); RETURN(*B(0x08A3E960u + *B(r + 42) + *B(r + 43))); }

/* (record or 0): its +8, or 0 for none or when +0 is negative. */
SFA_FUNC(088DF690, word_8_if_valid) {
    gaddr r = ARG(0);
    RETURN(r != 0 && (int32_t)*W(r) >= 0 ? *W(r + 8) : 0);
}

/* (list, out or 0): the list (+0x1C)'s +8; *out = its first entry + 0xC when there is one. */
SFA_FUNC(088E1074, list_first) {
    gaddr list = ARG(0) + 0x1C, out = ARG(1);
    if (out != 0) {
        uint32_t first = *W(list);
        if (first != 0) *W(out) = first + 0xC;
    }
    RETURN(*W(list + 8));
}

/* (v): the session's +228 = v, and its partner's (+232) +228 = v ^ 1. */
SFA_FUNC(088DD070, session_228_pair) {
    uint32_t v = ARG(0);
    gaddr other = *W(SESSION_TINY2 + 232);
    *W(SESSION_TINY2 + 228) = v;
    *W(other + 228) = v ^ 1;
}

