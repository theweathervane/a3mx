/* The link's plumbing: its sockets closed and flushed, its peer list emptied and reset, the session
 * torn down, the handshake waited for, the outgoing queue sent, and its worker started and stopped.
 *
 * The link (LINK) keeps +0 an error, +4 what it holds, +13 / +14 its worker's busy flags; the session
 * (SESSION) its peers from +232, its own queue at +0xAC and socket at +0x98. A socket's record: +0 its
 * id, +4 its last error, +8 its kind (1 PTP, 2 PDP).
 * Written by reading the translations; checked against them by the snapshot test.
 */
#include "../object/step.h"
#include "../frames.h"
#include "../guest_mem.h"

#define LINK           0x095236C0u
#define LINK_QUEUE     0x095236E0u   /* the outgoing queue: +0 the first packet, +8 the count */
#define PEER_LIST      0x09523720u   /* +0 first, +4 last, +8 its lock, +12 / +14 / +18 counts */
#define SESSION_L      0x09523820u
#define NET_LOCK       0x08A3EB88u   /* u32: the semaphore "network_sema", once made */
#define PACKET_LENGTHS 0x08A3EC50u   /* u32 by a packet's kind */
#define HANDSHAKE_WORD 0x1CE14355u
#define SOCKET_CLOSED  0x80410707u
#define WOULD_BLOCK    0x80410709u

void f_088DF690(Cpu *c);   /* (socket): open */
void f_088DD124(Cpu *c);   /* (): our id */
void f_088E0C6C(Cpu *c); void f_088E1074(Cpu *c); void f_088E11C0(Cpu *c); void f_088E12FC(Cpu *c);
void f_088DC2C4(Cpu *c);   /* (node): freed */
void f_088DDB68(Cpu *c);   /* (buffer): let go */
void f_088DD114(Cpu *c); void f_088DD1AC(Cpu *c); void f_088DD304(Cpu *c); void f_088E06D0(Cpu *c);
void f_088E0B04(Cpu *c);   /* (queue): reset */
void f_088DE8F0(Cpu *c); void f_088DF6D4(Cpu *c); void f_089F3470(Cpu *c); void f_088DF910(Cpu *c);
void f_088E0698(Cpu *c); void f_088E1D88(Cpu *c); void f_088DF754(Cpu *c); void f_088E1BC8(Cpu *c);
void hle_sceNetAdhocPtpClose(Cpu *c); void hle_sceNetAdhocPdpDelete(Cpu *c); void hle_sceNetAdhocPtpFlush(Cpu *c);
void hle_sceKernelWaitSema(Cpu *c); void hle_sceKernelSignalSema(Cpu *c);

/* A lock (a semaphore id kept at `at`) taken and given back, when it has been made. */
static void lock_take(Cpu *c, gaddr at) {
    if (*W(at) == 0) return;
    ARG(0) = *W(at); ARG(1) = 1; ARG(2) = 0; hle_sceKernelWaitSema(c);
}
static void lock_give(Cpu *c, gaddr at) {
    if (*W(at) == 0) return;
    ARG(0) = *W(at); ARG(1) = 1; hle_sceKernelSignalSema(c);
}

/* ---- sockets ---- */

/* (socket): when open, closed by its kind; then its id -1 and +4 / +8 cleared. */
SFA_FUNC(088DF6D4, link_socket_close) {
    gaddr s = ARG(0);
    f_088DF690(c);
    if (RESULT != 0) {
        int32_t kind = (int32_t)*W(s + 8);
        if (kind == 1) { ARG(0) = *W(s); ARG(1) = 0; hle_sceNetAdhocPtpClose(c); }
        else if (kind == 2) { ARG(0) = *W(s); ARG(1) = 0; hle_sceNetAdhocPdpDelete(c); }
    }
    if (s != 0) { *W(s) = 0xFFFFFFFFu; *W(s + 8) = 0; *W(s + 4) = 0; }
}

/* (socket): an open PTP socket flushed: 1 when sent, 0 when it would block or is not a PTP socket; an
   error (SOCKET_CLOSED for a closed socket) kept at +4 and given. */
SFA_FUNC(088DFB68, link_socket_flush) {
    gaddr s = ARG(0);
    f_088DF690(c);
    uint32_t r;
    if (RESULT == 0) { r = SOCKET_CLOSED; *W(s + 4) = r; }
    else if (*W(s + 8) != 1) r = 0;
    else {
        ARG(0) = *W(s); ARG(1) = 0; ARG(2) = 1; hle_sceNetAdhocPtpFlush(c);
        r = RESULT;
        if (r == WOULD_BLOCK) r = 0;
        else if ((int32_t)r >= 0) r = 1;
        else *W(s + 4) = r;
    }
    RETURN(r);
}

/* Every socket id from the last (0x088DD114) down to 0 closed (0x088DF754). */
SFA_FUNC(088DF778, link_sockets_close_all) {
    f_088DD114(c);
    for (int32_t i = (int32_t)RESULT; i >= 0; i--) { ARG(0) = (uint32_t)i; f_088DF754(c); }
}

/* ---- peers and the session ---- */

/* (id, peer): what the link holds, unless that is nothing and id is not ours: then the peer is marked
   (+6) and its +24 read under the network lock. */
SFA_FUNC(088E0EF4, link_peer_state) {
    uint32_t id = ARG(0);
    gaddr peer = ARG(1);
    if (*W(LINK) != 0) { RETURN(*W(LINK)); return; }
    f_088DD124(c);
    if (RESULT == id) { RETURN(*W(LINK)); return; }
    *B(peer + 6) = 1;
    lock_take(c, NET_LOCK);
    uint32_t r = *W(peer + 24);
    lock_give(c, NET_LOCK);
    RETURN(r);
}

/* Under the peer list's lock, every node freed (its buffer at +148 let go first); then the list and its
   counts cleared. */
SFA_FUNC(088DC328, link_peers_empty) {
    lock_take(c, PEER_LIST + 8);
    gaddr node = *W(PEER_LIST);
    while (node != 0) {
        gaddr next = *W(node);
        if (node + 4 != 0) {
            ARG(0) = *W(node + 148); f_088DDB68(c);
            *W(node + 148) = 0;
            node = *W(PEER_LIST);
        }
        ARG(0) = node; f_088DC2C4(c);
        *W(PEER_LIST) = next;
        node = next;
    }
    *W(PEER_LIST + 4) = 0;
    *H(PEER_LIST + 14) = 0; *H(PEER_LIST + 12) = 0;
    *H(PEER_LIST + 18) = 0;
    lock_give(c, PEER_LIST + 8);
}

/* (session): every peer's queue reset (from the last), the session's +0x14 reset under the network
   lock, the local queue reset too and the session's +0 cleared. */
SFA_FUNC(088E0B9C, link_peers_reset) {
    gaddr o = ARG(0);
    f_088DD114(c);
    for (int32_t i = (int32_t)RESULT - 1; i >= 0; i--) {
        ARG(0) = (uint32_t)i; f_088DD1AC(c);
        if (RESULT != 0) { ARG(0) = RESULT + 0xAC; f_088E0B04(c); }
    }
    lock_take(c, NET_LOCK);
    ARG(0) = o + 0x14; f_088E06D0(c);
    lock_give(c, NET_LOCK);
    f_088DD304(c);
    ARG(0) = RESULT; f_088E0B04(c);
    *W(o) = 0;
}

/* A node's (or the session's own) queue reset, socket closed and buffer let go. */
static void node_shut(Cpu *c, gaddr node) {
    ARG(0) = node + 0xAC; f_088E0B04(c);
    ARG(0) = node + 0x98; f_088DF6D4(c);
    if (node + 4 != 0) { ARG(0) = *W(node + 148); f_088DDB68(c); *W(node + 148) = 0; }
}

/* The session torn down: each peer node shut and freed, then the session's own, the session cleared
   (0xE8 bytes) and 0x088DE8F0 on its +4. */
SFA_FUNC(088DCD40, link_session_teardown) {
    *W(SESSION_L + 236) = 0;
    gaddr node = *W(SESSION_L + 232);
    *B(SESSION_L + 240) = 0;
    while (node != 0) {
        gaddr cur = node;
        node = *W(cur);
        node_shut(c, cur);
        ARG(0) = cur; f_088DC2C4(c);
        *W(SESSION_L + 232) = node;
    }
    node_shut(c, SESSION_L);
    ARG(0) = SESSION_L; ARG(1) = 0; ARG(2) = 0xE8; f_089F3470(c);
    ARG(0) = SESSION_L + 4; f_088DE8F0(c);
}

/* ---- the handshake and the outgoing queue ---- */

/* (session, link): 0x088E0C6C (0), then the link's received packets (+0xAC) looked through (into the
   frame) until one starts with the handshake word: it is dropped too, 0x088E12FC, the session's +30 /
   +33 and the link's counts cleared, +2 counted on, and the session's +36 given. With none, the link's
   wait (+8 of the counts at +0xD4) counts and at 241 its +2 clears; 0 given. The packets come back
   through the frame, so it stays. */
SFA_FUNC(088E2D78, link_handshake_wait) {
    gaddr o = ARG(0), l = ARG(1), counts = l + 0xD4, queue = l + 0xAC;
    frame_alloc(c, 0x40);
    gaddr got = frame_at(c, 0x10), word = frame_at(c, 0x14);
    ARG(0) = 0; f_088E0C6C(c);
    uint32_t r = 0;
    for (;;) {
        ARG(0) = queue; ARG(1) = got; f_088E1074(c);
        if (RESULT == 0) {
            *H(counts + 8) = (uint16_t)(S16(counts + 8) + 1);
            if (S16(counts + 8) >= 241) *H(counts + 2) = 0;
            break;
        }
        *W(word) = HANDSHAKE_WORD;
        int found = *W(*W(got)) == HANDSHAKE_WORD;
        ARG(0) = queue; ARG(1) = word; ARG(2) = 0; f_088E11C0(c);
        if (!found) continue;
        f_088E12FC(c);
        *H(o + 30) = 0;
        *B(o + 33) = 0;
        *H(counts + 6) = 0;
        *H(counts + 2) = (uint16_t)(*H(counts + 2) + 1);
        *H(counts + 4) = 0;
        r = (uint32_t)S8(o + 36);
        break;
    }
    frame_free(c, 0x40);
    RETURN(r);
}

/* While the link's worker runs (+14) with no error, the outgoing queue sent packet by packet (from our
   id, its length by its kind, to its peer at +4): one sent whole is taken off under the network lock
   and freed; a part sent is tried again, nothing sent ends it, an error is kept at the link's +0. */
SFA_FUNC(088E1518, link_send_queue) {
    if (S8(LINK + 14) == 0 || *W(LINK) != 0) return;
    while (*W(LINK_QUEUE + 8) != 0 && *W(LINK) == 0) {
        gaddr pk = *W(LINK_QUEUE);
        if (pk == 0) { *W(LINK_QUEUE + 8) = 0; break; }
        uint32_t len = *W(PACKET_LENGTHS + ((*B(pk + 9) & 0xF) << 2)) + 4;
        f_088DD124(c);
        ARG(0) = RESULT; ARG(1) = pk + 8; ARG(2) = len; ARG(3) = *W(pk + 4); f_088DF910(c);
        int32_t sent = (int32_t)RESULT;
        if (sent <= 0) { if (sent < 0) *W(LINK) = (uint32_t)sent; break; }
        if ((uint32_t)sent != len) continue;
        lock_take(c, NET_LOCK);
        ARG(0) = LINK_QUEUE; f_088E0698(c);
        gaddr done = RESULT;
        lock_give(c, NET_LOCK);
        if (done != 0) { ARG(0) = done; f_088DC2C4(c); }
    }
}

/* ---- the worker ---- */

/* The link's busy flag `flag` cleared and its worker stopped; stopping waits for the worker, so the
   frame and the caller's return address stay. */
static void worker_stop_with(Cpu *c, uint32_t flag) {
    uint32_t back = c->r[31];
    c->r[29] -= 0x20;
    *B(LINK + flag) = 0;
    ARG(0) = LINK; f_088E1D88(c);
    c->r[29] += 0x20;
    c->r[31] = back;
}

/* The link's +13 cleared and its worker stopped. */
SFA_FUNC(088E0C48, link_stop_13) { worker_stop_with(c, 13); }

/* The link's +14 cleared and its worker stopped. */
SFA_FUNC(088E1444, link_stop_14) { worker_stop_with(c, 14); }

/* Unless the link's +13 is set: set it, 0x088E0C6C (0) and its worker started. */
SFA_FUNC(088E0AC0, link_start_once) {
    if (S8(LINK + 13) != 0) { ARG(0) = 1; return; }
    *B(LINK + 13) = 1;
    ARG(0) = 0; f_088E0C6C(c);
    ARG(0) = LINK; f_088E1BC8(c);
}

void f_088E0B9C(Cpu *c); void f_088E13AC(Cpu *c);
void hle_sceKernelGetThreadId(Cpu *c); void hle_sceNetFreeThreadinfo(Cpu *c); void hle_sceKernelWakeupThread(Cpu *c);
void hle_sceKernelTerminateThread(Cpu *c); void hle_sceKernelDeleteThread(Cpu *c); void hle_sceKernelWaitThreadEnd(Cpu *c);

static uint32_t this_thread(Cpu *c) { hle_sceKernelGetThreadId(c); return RESULT; }

/* (link): with its worker (+4) running (+16), and neither the caller nor busy (+13 / +14): the worker
   told to stop (+16 cleared under the network lock), its thread info freed and woken to finish, then
   waited for up to 10 s (the time given in the frame); one that cannot be woken is terminated and
   deleted, +4 cleared. Then the peers reset, the outgoing queue dropped and the caller's thread info
   freed. It waits, so the frame and the caller's return address stay. */
SFA_FUNC(088E1D88, link_worker_stop) {
    gaddr o = ARG(0);
    if (S8(o + 16) == 0) return;
    uint32_t worker = *W(o + 4);
    if (worker == this_thread(c) || S8(o + 14) != 0 || S8(o + 13) != 0) return;
    uint32_t back = return_address(c);
    frame_alloc(c, 0x30);
    gaddr timeout = frame_at(c, 0x10);
    worker = *W(o + 4);
    if ((int32_t)worker >= 0 && worker != this_thread(c)) {
        gaddr t = *W(o + 4);
        *W(timeout) = 10000000;
        lock_take(c, NET_LOCK);
        if (S8(o + 16) == 0) lock_give(c, NET_LOCK);
        else {
            *B(o + 16) = 0;
            lock_give(c, NET_LOCK);
            ARG(0) = t; hle_sceNetFreeThreadinfo(c);
            ARG(0) = t; hle_sceKernelWakeupThread(c);
            if ((int32_t)RESULT >= 0) { ARG(0) = t; ARG(1) = timeout; hle_sceKernelWaitThreadEnd(c); }
            else {
                ARG(0) = t; hle_sceKernelTerminateThread(c);
                ARG(0) = t; hle_sceKernelDeleteThread(c);
                *W(o + 4) = 0;
            }
        }
    }
    ARG(0) = o; f_088E0B9C(c);
    ARG(0) = o; ARG(1) = LINK_QUEUE; f_088E13AC(c);
    ARG(0) = this_thread(c); hle_sceNetFreeThreadinfo(c);
    frame_free(c, 0x30);
    set_return_address(c, back);
}

/* While the link's worker runs with no error: a newly queued broadcast (the queue's +28) takes the
   current one's place (+24, the old one freed), its interval +34 from +38 and its counts +32 / +36
   cleared, under the network lock; the current one is sent to everyone whenever its countdown (+32)
   runs out, the next countdown 0x14 for its first three sends (+36) and then the interval. An error is
   kept at the link's +0. */
SFA_FUNC(088E1938, link_broadcast_resend) {
    if (S8(LINK + 14) == 0 || *W(LINK) != 0) return;
    gaddr q = LINK_QUEUE;
    if (*W(q + 28) != 0) {
        lock_take(c, NET_LOCK);
        if (*W(q + 28) != 0) {
            if (*W(q + 24) != 0) { ARG(0) = *W(q + 24); f_088DC2C4(c); *W(q + 24) = 0; }
            *W(q + 24) = *W(q + 28);
            *H(q + 34) = (uint16_t)S16(q + 38);
            *H(q + 36) = 0; *H(q + 32) = 0;
            *W(q + 28) = 0;
        }
        lock_give(c, NET_LOCK);
    }
    gaddr pk = *W(q + 24);
    if (pk == 0) { *W(q + 24) = 0; *H(q + 34) = 0; return; }
    if (S16(q + 32) != 0) { *H(q + 32) = (uint16_t)(S16(q + 32) - 1); return; }
    uint32_t len = *W(PACKET_LENGTHS + ((*B(pk + 9) & 0xF) << 2)) + 4;
    f_088DD124(c);
    ARG(0) = RESULT; ARG(1) = pk + 8; ARG(2) = len; ARG(3) = 0xFFFFFFFFu; f_088DF910(c);
    int32_t sent = (int32_t)RESULT;
    if (sent < 0) *W(LINK) = (uint32_t)sent;
    else if (sent > 0 && (uint32_t)sent == len) {
        uint32_t k = *H(q + 36);
        *H(q + 32) = (int32_t)k < 3 ? 0x14 : (uint16_t)S16(q + 34);
        *H(q + 36) = (uint16_t)(k + 1);
    }
}

#define NET_LOCK_NAME  0x08A01380u   /* "network_sema" */
#define WORKER_NAME    0x08A01390u
#define WORKER_ENTRY   0x088E1B3Cu
#define WORKER_PRIORITY 0x6D
#define WORKER_TRIES   15
#define SERVER_PORT    0x401
#define SERVER_WORD    0x1AC3C501u   /* the word a server sends once it accepts */
#define ACCEPT_GAVE_UP 0x80410715u
#define SERVER_TICKS   0x258
#define SERVER_TRIES   0x3C

void f_088DD2A8(Cpu *c); void f_088DD22C(Cpu *c); void f_088DCE0C(Cpu *c);
void hle_sceKernelCreateSema(Cpu *c); void hle_sceKernelCreateThread(Cpu *c); void hle_sceKernelStartThread(Cpu *c);
void hle_sceKernelDelayThread(Cpu *c);
void hle_sceNetAdhocPtpListen(Cpu *c); void hle_sceNetAdhocPtpAccept(Cpu *c); void hle_sceNetAdhocPtpSend(Cpu *c);

/* One try at the worker: the network lock made if missing, the worker thread made if missing and
   started. Gives 0 when it worked; `result` is the last call's answer either way. */
static int worker_try(Cpu *c, gaddr o, uint32_t *result) {
    if (*W(NET_LOCK) == 0) {
        ARG(0) = NET_LOCK_NAME; ARG(1) = 0; ARG(2) = 1; ARG(3) = 1; ARG(4) = 0; hle_sceKernelCreateSema(c);
        *result = RESULT;
        if ((int32_t)*result < 0) return 1;
        *W(NET_LOCK) = *result;
    }
    uint32_t t = *W(o + 4);
    if (t == 0) {
        ARG(0) = WORKER_NAME; ARG(1) = WORKER_ENTRY; ARG(2) = WORKER_PRIORITY; ARG(3) = 0x2000; c->r[8] = 0; c->r[9] = 0;
        hle_sceKernelCreateThread(c);
        *result = RESULT;
        if ((int32_t)*result < 0) return 1;
        *W(o + 4) = t = *result;
    }
    if (t != 0) {
        ARG(0) = t; ARG(1) = 0; ARG(2) = 0; hle_sceKernelStartThread(c);
        *result = RESULT;
        if ((int32_t)*result < 0) return 1;
        *B(o + 16) = 1;
    }
    return 0;
}

/* (link): unless its worker runs (+16), up to 15 tries a millisecond apart at making the network lock
   and the worker (priority 0x6D) and starting it; gives the last answer. When the tries run out the
   error is kept at +0 and a worker made is freed and deleted, the peers reset and the outgoing queue
   dropped; as the PSP code has it, the give-up then allows one try more. Tries wait, so the frame and
   the caller's return address stay. */
SFA_FUNC(088E1BC8, link_worker_start) {
    gaddr o = ARG(0);
    if (S8(o + 16) != 0) { RETURN(0); return; }
    uint32_t back = return_address(c), result = 0;
    frame_alloc(c, 0x50);
    int8_t tries = WORKER_TRIES;
    while (worker_try(c, o, &result)) {
        tries--;
        if (tries > 0) { ARG(0) = 0x3E8; hle_sceKernelDelayThread(c); result = 0; continue; }
        uint32_t w = *W(o + 4);
        *W(o) = result;
        if ((int32_t)w > 0) {
            ARG(0) = w; hle_sceNetFreeThreadinfo(c);
            ARG(0) = *W(o + 4); hle_sceKernelDeleteThread(c);
            ARG(0) = o; f_088E0B9C(c);
            ARG(0) = o; ARG(1) = LINK_QUEUE; f_088E13AC(c);
        }
        *W(o + 4) = 0;
        if (tries != 0) break;
        tries--;
    }
    frame_free(c, 0x50);
    set_return_address(c, back);
    RETURN(result);
}

/* (id): the server socket for a peer (0x088DD2A8; SOCKET_CLOSED without one) stepped by its state
   (+16): 0 reset (closed, tries +14 = 60, ticks +12 = 600, kind PTP); 1 listens on port 0x401 (the
   socket kept at +0); 2 accepts (each would-block counts a tick down, and each 600 a try, giving up
   with ACCEPT_GAVE_UP) and keeps the peer if it is the session's (0x088DCE0C's +228), else closes it;
   3 / 4 send SERVER_WORD until its 4 bytes are out; 5 flushes; 6 is done (1 given, the state back to
   0). A hard error spends a try: with tries left the socket goes back to state 1 and 0 is given, else
   the error is kept at +4, the socket closed and the error given. The peer's address, the word and its
   length are passed in the frame, so it stays. */
SFA_FUNC(088DFEF4, link_ptp_server_step) {
    uint32_t id = ARG(0);
    gaddr sp = frame_alloc(c, 0xE0);
    gaddr addr = sp + 0x20, port = sp + 0x26, word = sp + 0xB4, length = sp + 0xB8;
    ARG(0) = id; f_088DD2A8(c);
    gaddr s = RESULT;
    uint32_t r = 0;
    enum { DONE, FAIL, RETRY } how = DONE;
    if (s == 0) { r = SOCKET_CLOSED; *W(s + 4) = r; how = FAIL; }
    else switch (*B(s + 16)) {
    case 0:
        ARG(0) = s; f_088DF6D4(c);
        *H(s + 14) = SERVER_TRIES;
        *H(s + 12) = SERVER_TICKS; *W(s + 8) = 1; *W(s + 4) = 0;
        *B(s + 16) = (uint8_t)(*B(s + 16) + 1);
        /* fall through */
    case 1: {
        f_088DD22C(c);
        gaddr p = RESULT;
        *H(p + 6) = SERVER_PORT;
        ARG(0) = p; ARG(1) = *H(p + 6); ARG(2) = 0x1000; ARG(3) = 0x30D40u; set_reg(c, R_T0, 0x32); set_reg(c, R_T1, 1); set_reg(c, R_T2, 0);
        hle_sceNetAdhocPtpListen(c);
        r = RESULT;
        if ((int32_t)r < 0) { how = RETRY; break; }
        *W(s) = r;
        *B(s + 16) = (uint8_t)(*B(s + 16) + 1);
    }   /* fall through */
    case 2:
        ARG(0) = addr; ARG(1) = 0; ARG(2) = 0x94; f_089F3470(c);
        ARG(0) = *W(s); ARG(1) = addr; ARG(2) = port; ARG(3) = 0; set_reg(c, R_T0, 1); hle_sceNetAdhocPtpAccept(c);
        r = RESULT;
        if (r == WOULD_BLOCK) {
            r = 0;
            *H(s + 12) = (uint16_t)(*H(s + 12) - 1);
            if (*H(s + 12) == 0) {
                *H(s + 14) = (uint16_t)(*H(s + 14) - 1);
                if (*H(s + 14) != 0) *H(s + 12) = SERVER_TICKS;
                else { r = ACCEPT_GAVE_UP; *W(s + 4) = r; how = FAIL; }
            }
        } else if ((int32_t)r < 0) how = RETRY;
        else {
            ARG(0) = addr; f_088DCE0C(c);
            if (id != *W(RESULT + 228)) { ARG(0) = r; ARG(1) = 0; hle_sceNetAdhocPtpClose(c); }
            else {
                if (*W(s) != r) { ARG(0) = s; f_088DF6D4(c); }
                *W(s) = r;
                *W(s + 8) = 1;
                *B(s + 16) = (uint8_t)(*B(s + 16) + 1);
            }
            r = 0;
        }
        break;
    case 3:
        *H(s + 12) = 0;
        *B(s + 16) = 4;
        /* fall through */
    case 4:
        *W(word) = SERVER_WORD;
        *W(length) = 4 - (uint32_t)*H(s + 12);
        ARG(0) = *W(s); ARG(1) = word; ARG(2) = length; ARG(3) = 0; set_reg(c, R_T0, 1); hle_sceNetAdhocPtpSend(c);
        r = RESULT;
        if (r == WOULD_BLOCK) r = 0;
        else if ((int32_t)r < 0) how = RETRY;
        else {
            *H(s + 12) = (uint16_t)(*H(s + 12) + *W(length));
            if (*H(s + 12) >= 4) *B(s + 16) = (uint8_t)(*B(s + 16) + 1);
            r = 0;
        }
        break;
    case 5:
        ARG(0) = *W(s); ARG(1) = 0; ARG(2) = 1; hle_sceNetAdhocPtpFlush(c);
        r = RESULT;
        if (r == WOULD_BLOCK) r = 0;
        else if ((int32_t)r < 0) how = RETRY;
        else { *B(s + 16) = (uint8_t)(*B(s + 16) + 1); r = 0; }
        break;
    case 6:
        *H(s + 12) = 0; *W(s + 4) = 0; *B(s + 16) = 0;
        r = 1;
        break;
    default:
        break;
    }
    if (how == RETRY) {
        *H(s + 14) = (uint16_t)(*H(s + 14) - 1);
        if (*H(s + 14) == 0) { *W(s + 4) = r; how = FAIL; }
        else {
            ARG(0) = s; f_088DF6D4(c);
            *H(s + 12) = SERVER_TICKS; *W(s + 8) = 1; *W(s + 4) = 0; *B(s + 16) = 1;
            r = 0;
        }
    }
    if (how == FAIL) { *B(s + 16) = 0; ARG(0) = s; f_088DF6D4(c); }
    else if (how == DONE && r != 0) *B(s + 16) = 0;
    frame_free(c, 0xE0);
    RETURN(r);
}

/* ---- the peer list, the matching, the data port, the outgoing queue ---- */

#define LINK_STEP      0x09523960u
#define LINK_OWN       0x09523900u
#define MATCHING       0x09523740u   /* +4 its first error, +8 its handle */
#define CANCEL_GONE    0x8041080Cu
#define DATA_PORT      0x402
#define LINK_STOPPED   0x81001000u

void f_088DC48C(Cpu *c); void f_088E066C(Cpu *c);
void hle_sceNetAdhocMatchingCancelTarget(Cpu *c); void hle_sceNetAdhocPdpCreate(Cpu *c);

/* (x): x taken out of the peer list (0x088DC48C with the one before it), under the list's lock. */
SFA_FUNC(088DC7E8, list_3720_remove) {
    gaddr x = ARG(0);
    lock_take(c, PEER_LIST + 8);
    gaddr prev = 0;
    for (gaddr cur = *W(PEER_LIST); cur != 0; prev = cur, cur = *W(cur))
        if (cur == x) { ARG(0) = PEER_LIST; ARG(1) = x; ARG(2) = prev; f_088DC48C(c); break; }
    lock_give(c, PEER_LIST + 8);
}

/* (): the link's own record. */
SFA_FUNC(088DD370, place_9523900) { RETURN(LINK_OWN); }

/* (target): the matching with the target called off: its +140 goes to 4 unless that fails (CANCEL_GONE
   counts as done, giving 0); another failure is kept as the matching's first error. Gives the answer. */
SFA_FUNC(088DF208, match_cancel_target) {
    gaddr t = ARG(0);
    ARG(0) = *W(MATCHING + 8); ARG(1) = t; hle_sceNetAdhocMatchingCancelTarget(c);
    uint32_t r = RESULT;
    if (r == CANCEL_GONE) { r = 0; *W(t + 140) = 4; }
    else if ((int32_t)r >= 0) *W(t + 140) = 4;
    else if (*W(MATCHING + 4) == 0) *W(MATCHING + 4) = r;
    RETURN(r);
}

/* (x): the data port for x opened (its socket from 0x088DD2A8, our address from 0x088DD22C; port
   0x402, 0x1000 of buffer). Gives 1 with the socket kept; 0 after a failure that may be tried again
   (the tries at +16, 15 at most, the socket closed); the error, also kept at +4 and the socket closed,
   after the last try or without a socket (SOCKET_CLOSED). */
SFA_FUNC(088DF828, port_open) {
    gaddr x = ARG(0);
    f_088DD22C(c);
    gaddr addr = RESULT;
    ARG(0) = x; f_088DD2A8(c);
    gaddr s = RESULT;
    uint32_t r;
    int failed = 0;
    if (s == 0) { r = SOCKET_CLOSED; *B(s + 16) = 0; failed = 1; }
    else {
        *W(s + 4) = 0;
        *W(s + 8) = 2;
        *H(addr + 6) = DATA_PORT;
        ARG(0) = addr; ARG(1) = *H(addr + 6); ARG(2) = 0x1000; ARG(3) = 0; hle_sceNetAdhocPdpCreate(c);
        r = RESULT;
        if ((int32_t)r >= 0) { *W(s) = r; *B(s + 16) = 0; }
        else {
            uint32_t tries = *B(s + 16);
            if (tries >= 15) { *B(s + 16) = 0; failed = 1; }
            else { ARG(0) = s; f_088DF6D4(c); *B(s + 16) = (uint8_t)(tries + 1); }
        }
    }
    if (failed) { *W(s + 4) = r; ARG(0) = s; f_088DF6D4(c); RETURN(r); }
    else RETURN((int32_t)r >= 0 ? 1 : 0);
}

/* Once (the link's +14): the outgoing queue cleared (0x2C bytes) and the worker started. */
SFA_FUNC(088E135C, link_state_once) {
    if (S8(LINK + 14) != 0) return;
    ARG(0) = LINK_QUEUE; ARG(1) = 0; ARG(2) = 0x2C; f_089F3470(c);
    *B(LINK + 14) = 1;
    ARG(0) = LINK; f_088E1BC8(c);
}

/* (x): x put on the outgoing queue (0x088E066C) under the network lock, giving its answer; while the
   link has an error x is freed and LINK_STOPPED given. */
SFA_FUNC(088E1468, link_hand_over) {
    gaddr x = ARG(0);
    if (*W(LINK) != 0) { ARG(0) = x; f_088DC2C4(c); RETURN(LINK_STOPPED); return; }
    lock_take(c, NET_LOCK);
    ARG(0) = LINK_QUEUE; ARG(1) = x; f_088E066C(c);
    uint32_t r = RESULT;
    lock_give(c, NET_LOCK);
    RETURN(r);
}

/* (x, n): x to be broadcast, under the network lock: as the current one (+24, n its interval at +34,
   its counts +32 / +36 cleared, a newer one waiting freed) when there is none, else as the newer one
   (+28, its interval n at +38) in place of the one waiting. */
SFA_FUNC(088E187C, link_queue_two) {
    gaddr x = ARG(0), q = LINK_QUEUE;
    uint32_t n = ARG(1);
    lock_take(c, NET_LOCK);
    uint32_t waiting = *W(q + 28);
    if (*W(q + 24) == 0) {
        *W(q + 24) = x;
        *H(q + 32) = 0; *H(q + 36) = 0;
        *H(q + 34) = (uint16_t)n;
        if (waiting != 0) { ARG(0) = waiting; f_088DC2C4(c); *W(q + 28) = 0; }
    } else {
        if (waiting != 0) { ARG(0) = waiting; f_088DC2C4(c); *W(q + 28) = 0; }
        *H(q + 38) = (uint16_t)n;
        *W(q + 28) = x;
    }
    lock_give(c, NET_LOCK);
}

/* The link step's +24 cleared. */
SFA_FUNC(088E3FC0, clear_byte_3978) { *B(LINK_STEP + 24) = 0; }

/* ---- a packet sent, the inputs exchanged, the start-up handshake ---- */

#define NO_PEER        0x80410702u
#define EVERYONE       0x08A3EB80u   /* the broadcast address */
#define LINK_DELAY     0x08A3EB96u   /* s8: the frames of input delay */
#define PAD_FEEDS      0x08E75C28u   /* three 8-byte input records for the pads */
#define LINK_STATE     0x09523980u   /* the network state */
#define LINK_PADS      0x08E75BA0u   /* three pad records, 0x2C apart */
#define HANDSHAKE_1    0xE198DE71u
#define HANDSHAKE_2    0x53201336u
#define HANDSHAKE_3    0x7F035D72u
#define LINK_LOST      0x81001004u

void f_088DD23C(Cpu *c);   /* (peer): its address */
void hle_sceNetAdhocPdpSend(Cpu *c);
void f_08804F50(Cpu *c);   /* (pad, record): an input fed */
void f_088D5E7C(Cpu *c);   /* (): a link for two */
void f_088DD3DC(Cpu *c);   /* (): the last peer's number */
void f_088E1280(Cpu *c);   /* (who, to, 0): their input word */
void f_08804ECC(Cpu *c); void f_088E0CC8(Cpu *c); void f_088E0F98(Cpu *c);

/* (id, data, length, peer): the socket for id, when open, sends by its kind: PTP (the length passed in
   the frame), or PDP to the peer's address (NO_PEER without one; a negative peer sends to everyone) and
   port. Gives the length when sent (or for another kind), 0 when it would block; an error is kept at
   the socket's +4 and given. */
SFA_FUNC(088DF910, link_send) {
    uint32_t id = ARG(0), data = ARG(1), len = ARG(2), peer = ARG(3);
    frame_alloc(c, 0x40);
    gaddr length = frame_at(c, 0x20);
    *W(length) = len;
    ARG(0) = id; f_088DD2A8(c);
    gaddr s = RESULT;
    ARG(0) = s; f_088DF690(c);
    uint32_t r = 0;
    int failed = 0;
    if (RESULT == 0) { r = SOCKET_CLOSED; failed = 1; }
    else {
        int32_t kind = (int32_t)*W(s + 8);
        if (kind == 1) {
            ARG(0) = *W(s); ARG(1) = data; ARG(2) = length; ARG(3) = 0; set_reg(c, R_T0, 1); hle_sceNetAdhocPtpSend(c);
            r = RESULT;
        } else if (kind == 2) {
            gaddr mac = EVERYONE;
            if ((int32_t)peer >= 0) { ARG(0) = peer; f_088DD23C(c); mac = RESULT; }
            if (mac == 0) { r = NO_PEER; failed = 1; }
            else {
                ARG(0) = *W(s); ARG(1) = mac; ARG(2) = *H(mac + 6); ARG(3) = data; set_reg(c, R_T0, *W(length)); set_reg(c, R_T1, 0); set_reg(c, R_T2, 1);
                hle_sceNetAdhocPdpSend(c);
                r = RESULT;
            }
        }
        if (!failed) {
            if (r == WOULD_BLOCK) r = 0;
            else if ((int32_t)r >= 0) r = *W(length);
            else failed = 1;
        }
    }
    if (failed) *W(s + 4) = r;
    frame_free(c, 0x40);
    RETURN(r);
}

/* An input fed to pad n (its record: n, 1, the input). */
static void pad_feed(Cpu *c, uint32_t n, uint32_t input) {
    gaddr rec = PAD_FEEDS + 8 * n;
    *H(rec) = (uint16_t)n; *H(rec + 2) = 1; *W(rec + 4) = input;
    ARG(0) = LINK_PADS + 0x2C * n; ARG(1) = rec; f_08804F50(c);
}

/* (link): the three input words (cleared first) taken from the peers: in a link for two ours and the
   other's (+12) in id order, else each peer from the last down. With +47 set (and +43 clear) their
   frame bytes (the top byte) must match, else +46 is cleared, +16 = LINK_LOST (once) and 0 given. While
   the start delay lasts (+32 above minus the delay) blank inputs are fed to the pads, +32 counted down
   and +4 - +12 / +46 cleared; else the inputs' low halves are fed and kept (+4 / +8 / +12) and +46
   counts up to 2. Then +26 / +35 counted, each pad's bits 16 - 17 into +39 - +41, and 1 given. The
   words are gathered in the frame, so it stays. */
SFA_FUNC(088E233C, link_input_exchange) {
    gaddr o = ARG(0);
    frame_alloc(c, 0x50);
    gaddr words = frame_at(c, 0x10);
    ARG(0) = o; f_088DD3DC(c);
    int32_t last = (int32_t)RESULT;
    ARG(0) = words; ARG(1) = 0; ARG(2) = 0xC; f_089F3470(c);
    f_088D5E7C(c);
    if (RESULT != 0) {
        f_088DD124(c);
        int32_t me = (int32_t)RESULT, other = (int32_t)*W(LINK_STATE + 12);
        int32_t first = me < other ? other : me, second = me < other ? me : other;
        ARG(0) = (uint32_t)first; ARG(1) = words + 4; ARG(2) = 0; f_088E1280(c);
        ARG(0) = (uint32_t)second; ARG(1) = words; ARG(2) = 0; f_088E1280(c);
    } else
        for (int32_t i = last; i >= 0; i--) { ARG(0) = (uint32_t)i; ARG(1) = words + 4 * (uint32_t)i; ARG(2) = 0; f_088E1280(c); }
    if (S8(o + 43) == 0 && S8(o + 47) != 0) {
        f_088DD3DC(c);
        uint32_t frame = *W(words) & 0xFF000000u;
        for (int32_t j = (int32_t)RESULT; j > 0; j--)
            if ((*W(words + 4 * (uint32_t)j) & 0xFF000000u) != frame) {
                *B(o + 46) = 0;
                if (*W(o + 16) == 0) *W(o + 16) = LINK_LOST;
                frame_free(c, 0x50);
                RETURN(0);
                return;
            }
    }
    int32_t delay = S8(o + 32);
    if (-(int32_t)S8(LINK_DELAY) < delay) {
        *B(o + 32) = (uint8_t)(delay - 1);
        *B(o + 46) = 0;
        for (uint32_t n = 0; n < 3; n++) pad_feed(c, n, 0);
        *W(o + 4) = 0; *W(o + 8) = 0; *W(o + 12) = 0;
    } else {
        uint32_t in[3];
        for (uint32_t n = 0; n < 3; n++) in[n] = *W(words + 4 * n) & 0xFFFF;
        for (uint32_t n = 0; n < 3; n++) pad_feed(c, n, in[n]);
        *W(o + 4) = in[0];
        int32_t steady = S8(o + 46);
        *W(o + 8) = in[1]; *W(o + 12) = in[2];
        if (steady < 2) *B(o + 46) = (uint8_t)(steady + 1);
    }
    uint32_t h26 = (uint32_t)*H(o + 26) + 1, b35 = (uint32_t)*B(o + 35) + 1;
    for (int32_t i = 2; i >= 0; i--) *B(o + 39 + (uint32_t)i) = (uint8_t)(((int32_t)*W(words + 4 * (uint32_t)i) >> 16) & 3);
    *H(o + 26) = (uint16_t)h26;
    *B(o + 35) = (uint8_t)b35;
    frame_free(c, 0x50);
    RETURN(1);
}

/* A handshake word sent on the link's queue (to its +228) from the frame; whether it went. */
static int handshake_send(Cpu *c, gaddr l, gaddr at, uint32_t word) {
    *W(at) = word;
    ARG(0) = l + 0xAC; ARG(1) = at; ARG(2) = 0; ARG(3) = *W(l + 228); f_088E0CC8(c);
    return (int32_t)RESULT > 0;
}

/* Words read from the link's queue into the frame until none is left; the expected one moves the step
   to `next` (and counts a peer in when asked). The word after the place is overwritten each time. */
static void handshake_wait(Cpu *c, gaddr o, gaddr l, gaddr counts, gaddr at, uint32_t word, uint16_t next, int count) {
    for (;;) {
        ARG(0) = l + 0xAC; ARG(1) = at; ARG(2) = 0; f_088E11C0(c);
        if ((int32_t)RESULT < 0) return;
        int hit = *W(at) == word;
        *W(at + 4) = word;
        if (hit) { *H(counts + 4) = next; if (count) *B(o + 42) = (uint8_t)(*B(o + 42) + 1); }
    }
}

/* (link state, link): the start-up handshake, a step (the counts' +4) each frame: 0 blank inputs fed to
   the pads, +4 - +12 cleared, the +10 toggle flipped and on 1 or 2; 1 sends HANDSHAKE_1 (to 4); 2 waits
   for it (to 3); 3 sends HANDSHAKE_2 (to 6); 4 waits for it (to 5; 240 empty waits back to 1); 5 sends
   HANDSHAKE_3 (to 7); 6 waits for it (to 8, a peer counted; the empty waits counted); 7 once
   0x088E0F98 of +228 is clear, a peer counted (to 8); 8 once every peer is counted, on; past that all
   reset for the next try. +44 = 1 and +36 given. The words pass through the frame, so it stays. */
SFA_FUNC(088E3798, link_handshake_step) {
    gaddr o = ARG(0), l = ARG(1), counts = l + 0xD4;
    gaddr sp = frame_alloc(c, 0x50);
    ARG(0) = 0; f_088E0C6C(c);
    switch (*H(counts + 4)) {
    case 0:
        for (uint32_t n = 0; n < 3; n++) pad_feed(c, n, 0);
        *W(o + 4) = 0; *W(o + 8) = 0; *W(o + 12) = 0;
        *H(counts + 8) = 0;
        *B(counts + 10) = (uint8_t)((*B(counts + 10) + 1) & 1);
        *H(counts + 4) = (uint16_t)(*H(counts + 4) + 1);
        if (*B(counts + 10) != 0) *H(counts + 4) = (uint16_t)(*H(counts + 4) + 1);
        break;
    case 1: if (handshake_send(c, l, sp + 0x10, HANDSHAKE_1)) *H(counts + 4) = 4; break;
    case 2: handshake_wait(c, o, l, counts, sp + 0x14, HANDSHAKE_1, 3, 0); break;
    case 3: if (handshake_send(c, l, sp + 0x1C, HANDSHAKE_2)) { *H(o + 30) = 0; *H(counts + 4) = 6; } break;
    case 4:
        handshake_wait(c, o, l, counts, sp + 0x20, HANDSHAKE_2, 5, 0);
        *H(counts + 8) = (uint16_t)(S16(counts + 8) + 1);
        if (S16(counts + 8) >= 241) { *H(counts + 4) = 1; *H(counts + 8) = 0; }
        break;
    case 5: if (handshake_send(c, l, sp + 0x28, HANDSHAKE_3)) { *H(o + 30) = 0; *H(counts + 4) = 7; } break;
    case 6:
        handshake_wait(c, o, l, counts, sp + 0x2C, HANDSHAKE_3, 8, 1);
        *H(counts + 8) = (uint16_t)(S16(counts + 8) + 1);
        break;
    case 7:
        ARG(0) = *W(l + 228); f_088E0F98(c);
        if (RESULT == 0) { *B(o + 42) = (uint8_t)(*B(o + 42) + 1); *H(counts + 4) = 8; }
        break;
    case 8: {
        uint32_t counted = *B(o + 42);
        f_088DD3DC(c);
        if (counted == RESULT) *H(counts + 4) = (uint16_t)(*H(counts + 4) + 1);
        break;
    }
    default:
        f_08804ECC(c);
        *W(o) = 0; *W(o + 12) = 0; *W(o + 8) = 0; *W(o + 4) = 0;
        *B(o + 46) = 0;
        f_088E12FC(c);
        *B(o + 43) = 0;
        *B(o + 32) = (uint8_t)S8(LINK_DELAY);
        *H(counts + 2) = 0;
        *H(counts) = (uint16_t)(*H(counts) + 1);
        *H(counts + 6) = 0; *H(counts + 4) = 0;
        *H(o + 30) = 0; *B(o + 33) = 0; *B(o + 42) = 0;
        break;
    }
    *B(o + 44) = 1;
    frame_free(c, 0x50);
    RETURN((uint32_t)S8(o + 36));
}

/* ---- connecting to a peer ---- */

#define REFUSED_PTP    0x80410718u
#define CONNECT_GAVE_UP 0x80410715u
#define PEER_PORT      0x401
#define CONNECT_TICKS  0x4B0

void hle_sceNetAdhocPtpOpen(Cpu *c); void hle_sceNetAdhocPtpConnect(Cpu *c); void hle_sceNetAdhocPtpRecv(Cpu *c);

/* (peer): one step of connecting to a peer (its socket from 0x088DD2A8; SOCKET_CLOSED without one;
   +0 the socket, +4 the last error, +12 ticks, +14 tries left, +16 the step): 0 closes what was there,
   30 tries, 0x4B0 ticks, and goes on as 1; 1 opens a socket from our address to the peer's (port 0x401,
   0x1000 bytes, 200 ms, 0x32 tries) and goes on as 2; 2 connects without waiting (each would-block a
   tick, each 0x4B0 a try, giving up with CONNECT_GAVE_UP; refused closes and waits 0x3C in step 50;
   done goes on to 3); 3 / 4 read four bytes (the reply comes back through the frame), then 5; 5 is done
   (1 given). 50 waits, then 51 starts over at 1, as does a failed call while tries are left. With no
   tries left the socket is closed, the error kept at +4 and given, the step 0; else 0 while at work. */
SFA_FUNC(088E02C0, link_connect_step) {
    uint32_t peer = ARG(0);
    gaddr sp = frame_alloc(c, 0x40);
    gaddr reply = sp + 0x20, length = sp + 0x24;
    ARG(0) = peer; f_088DD2A8(c);
    gaddr n = RESULT;
    uint32_t res = 0, sock;
    if (n == 0) { res = SOCKET_CLOSED; goto fail; }
    uint32_t step = *B(n + 16);
    switch (step) {
    case 0:
        ARG(0) = n; f_088DF6D4(c);
        *H(n + 14) = 0x1E;
        *H(n + 12) = CONNECT_TICKS;
        *W(n + 8) = 1;
        *W(n + 4) = 0;
        *B(n + 16) = (uint8_t)(*B(n + 16) + 1);
        /* fall through */
    case 1: {
        ARG(0) = peer; f_088DD23C(c);
        gaddr to = RESULT;
        *H(to + 6) = PEER_PORT;
        f_088DD22C(c);
        ARG(0) = RESULT; ARG(1) = 0; ARG(2) = to; ARG(3) = *H(to + 6);
        set_reg(c, R_T0, 0x1000); set_reg(c, R_T1, 0x30D40); set_reg(c, R_T2, 0x32); ARG(7) = 0;
        hle_sceNetAdhocPtpOpen(c);
        res = RESULT;
        if ((int32_t)res < 0) goto retry;
        *W(n) = res;
        *B(n + 16) = (uint8_t)(*B(n + 16) + 1);
        sock = res;
        goto connect;
    }
    case 2:
        sock = *W(n);
    connect:
        ARG(0) = sock; ARG(1) = 0; ARG(2) = 1; hle_sceNetAdhocPtpConnect(c);
        res = RESULT;
        if (res == WOULD_BLOCK) {
            res = 0;
            *H(n + 12) = (uint16_t)(*H(n + 12) - 1);
            if (*H(n + 12) == 0) {
                *H(n + 14) = (uint16_t)(*H(n + 14) - 1);
                if (*H(n + 14) == 0) { res = CONNECT_GAVE_UP; goto fail; }
                *H(n + 12) = CONNECT_TICKS;
            }
        } else if (res == REFUSED_PTP) {
            ARG(0) = n; f_088DF6D4(c);
            *B(n + 16) = 0x32;
            *H(n + 12) = 0x3C;
            res = 0;
        } else if (res != 0) goto retry;
        else *B(n + 16) = (uint8_t)(*B(n + 16) + 1);
        break;
    case 3:
        *H(n + 12) = 0;
        *B(n + 16) = (uint8_t)(step + 1);
        /* fall through */
    case 4:
        *W(length) = 4;
        ARG(0) = *W(n); ARG(1) = reply; ARG(2) = length; ARG(3) = 0; ARG(4) = 1; hle_sceNetAdhocPtpRecv(c);
        res = RESULT;
        if (res == WOULD_BLOCK) res = 0;
        else if ((int32_t)res < 0) goto retry;
        else {
            *H(n + 12) = (uint16_t)(*H(n + 12) + *W(length));
            if (*H(n + 12) >= 4u) *B(n + 16) = (uint8_t)(*B(n + 16) + 1);
            res = 0;
        }
        break;
    case 5:
        *H(n + 12) = 0; *B(n + 16) = 0; *W(n + 4) = 0;
        res = 1;
        break;
    case 50:
        *H(n + 12) = (uint16_t)(*H(n + 12) - 1);
        if (*H(n + 12) != 0) break;
        *H(n + 14) = (uint16_t)(*H(n + 14) - 1);
        if (*H(n + 14) != 0) { *B(n + 16) = (uint8_t)(step + 1); break; }
        *W(n + 4) = REFUSED_PTP;
        goto retry;
    case 51:
        goto restart;
    default:
        break;
    }
    if (res != 0) *B(n + 16) = 0;
    frame_free(c, 0x40);
    RETURN(res);
    return;
retry:
    *H(n + 14) = (uint16_t)(*H(n + 14) - 1);
    if (*H(n + 14) == 0) goto fail;
restart:
    ARG(0) = n; f_088DF6D4(c);
    *H(n + 12) = CONNECT_TICKS;
    *W(n + 8) = 1;
    *W(n + 4) = 0;
    *B(n + 16) = 1;
    frame_free(c, 0x40);
    RETURN(0);
    return;
fail:
    ARG(0) = n; f_088DF6D4(c);
    *W(n + 4) = res;
    *B(n + 16) = 0;
    frame_free(c, 0x40);
    RETURN(res);
}


void f_088E11C0(Cpu *c);
void f_088E12FC(Cpu *c);

/* (tail, s4 / s1 the link and peer, s0 the session, s5 the counters): 0x088E11C0 (s4, s1, 0) and
 * 0x088E12FC, the session's +30 / +33 cleared, the counters' +2 on with +4 / +6 cleared, and its
 * +36 returned; s0..s5 and ra restored from the 0x40 frame. */
SFA_FUNC(088E2E00, link_round_tail) {
    ARG(0) = c->r[20]; ARG(1) = c->r[17];
    ARG(2) = 0; call(c, f_088E11C0, 0x088E2E10u);
    call(c, f_088E12FC, 0x088E2E18u);
    *H(c->r[16] + 30) = 0;
    *B(c->r[16] + 33) = 0;
    ARG(0) = *H(c->r[21] + 2);
    *H(c->r[21] + 6) = 0;
    ARG(0) += 1;
    *H(c->r[21] + 2) = (uint16_t)ARG(0);
    *H(c->r[21] + 4) = 0;
    RETURN((uint32_t)S8(c->r[16] + 36));
    c->r[16] = *W(c->r[29] + 24);
    c->r[17] = *W(c->r[29] + 28);
    c->r[18] = *W(c->r[29] + 32);
    c->r[19] = *W(c->r[29] + 36);
    c->r[20] = *W(c->r[29] + 40);
    c->r[21] = *W(c->r[29] + 44);
    c->r[31] = *W(c->r[29] + 48);
    c->r[29] += 0x40;
}



void f_088DC48C(Cpu *c);
void hle_sceKernelSignalSema(Cpu *c);

/* (list head, s0 the entry, s2 the link): the list walked from a0 for the entry; when found
 * 0x088DC48C (link, entry, previous) unlinks it; then the link's semaphore (+8) signalled; s0..s2
 * and ra restored from the 0x20 frame. */
SFA_FUNC(088DC84C, link_unlink_signal) {
    c->r[17] = ARG(0);
    for (;;) {
        ARG(0) = *W(c->r[17]);
        if (ARG(0) == 0) { ARG(0) = *W(c->r[18] + 8); break; }
        if (ARG(0) != c->r[16]) { c->r[17] = ARG(0); continue; }
        ARG(0) = c->r[18]; ARG(1) = c->r[16]; ARG(2) = c->r[17];
        call(c, f_088DC48C, 0x088DC844u);
        ARG(0) = *W(c->r[18] + 8);
        break;
    }
    if (ARG(0) != 0) { ARG(1) = 1; call(c, hle_sceKernelSignalSema, 0x088DC870u); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}



/* (object): +22 counted on. */
SFA_FUNC(088E3B18, count_22) { inc8(ARG(0) + 22); }

SFA_FUNC(088E3FD0, byte_09523977) { RETURN((int32_t)S8(0x09523960u + 23)); }



#define WITH_S0(o) \
    uint32_t ra_ = c->r[31], s0_ = c->r[16]; \
    c->r[29] -= 0x20; *W(c->r[29] + 16) = s0_; *W(c->r[29] + 20) = ra_; c->r[16] = (o)
#define END_S0() do { c->r[16] = s0_; c->r[31] = ra_; c->r[29] += 0x20; } while (0)

void f_088D59A0(Cpu *c);

/* (flag): the record at 0x095236C0's +12: 1 with the flag clear; else 3 when 0x088D59A0 (0x09523980)
   says so, 2 when not. */
SFA_FUNC(088E0C6C, net_state_12) {
    uint32_t flag = ARG(0) & 0xFF;
    gaddr r = 0x095236C0u;
    WITH_S0(r);
    if (flag == 0) { ARG(0) = 1; *B(r + 12) = 1; }
    else {
        ARG(0) = 0x09523980u;
        call(c, f_088D59A0, 0x088E0C94u);
        ARG(0) = RESULT ? 3 : 2;
        *B(r + 12) = (uint8_t)ARG(0);
    }
    END_S0();
}
