/* The network's part of every fight frame (run by the fight loop, fight.c, even offline):
 *
 *   0x088E30FC  at a frame's start: the session's packets handled, and the fight halted
 *               (GAME + 0x59 and + 0x91) while the session waits or has failed
 *   0x088DBC7C  the network text's steps (a message box: shown, counted down, answered, closed)
 *
 * Offline both return almost at once; the rest is written from the program as it stands.
 */
#include "../decomp.h"
#include "frames.h"

void rt_call_indirect(Cpu *c, uint32_t addr);

#include "../guest_mem.h"
#include "../select/slot_tables.h"
static inline float     F(gaddr a) { float f; memcpy(&f, guest_ptr(a), 4); return f; }

#define NET            0x09523920u   /* the session */
#define NET_TEXT       0x09523980u   /* the network text */
#define PACKET_HANDLERS 0x08A3EBB8u  /* by packet + 212: (session, packet) -> handled */
#define NET_TEXT_DONE  0x08A3EB0Cu   /* what the text points at once closed */
#define NET_ERROR_TIMEOUT 0x81001005u
#define NET_TIMEOUT    1200          /* frames without word before the session fails */
#define NET_PREF       0x08E7606Cu   /* u8: nonzero = the text counts down */
#define PAD_1_PRESSED  0x08E75BACu
#define TEXT_FADE      0x08E75B9Cu   /* float */

/* GAME fields */
#define G_HALT   0x59
#define G_HALT_3 0x91
#define G_BUSY   93

void f_088D7F18(Cpu *c);   /* the session has failed */
void f_088DD3DC(Cpu *c);   /* the first received packet */
void f_088DD418(Cpu *c);   /* the next received packet (a0 the cursor's address) */
void f_088E30DC(Cpu *c);   /* (session) */
void f_088E307C(Cpu *c);   /* (session): packets done */
void f_08809BE4(Cpu *c);   /* (n) */
void f_0880ABD4(Cpu *c); void f_088099D4(Cpu *c); void f_0880AA74(Cpu *c);
void f_088E3F98(Cpu *c);   /* (on) */
void f_088E3F44(Cpu *c);   /* -> the text has been answered */
void f_0887C4CC(Cpu *c);   /* a sound (a0, a1, a2) */
void f_088E35B8(Cpu *c);
void f_088D7F48(Cpu *c);   /* (game) */
void f_088D6D3C(Cpu *c);   /* draws the text (text) */

/* No word for NET_TIMEOUT frames: the session fails once (its error set if none yet). */
static void session_timeout(void) {
    if (*W(NET + 16) == 0) *W(NET + 16) = NET_ERROR_TIMEOUT;
}

/* Hands every received packet to its handler; 1 if all of them were handled. The cursor lives on
   the stack at frame + 16, as the original passes its address on. */
static int handle_packets(Cpu *c, gaddr frame) {
    int all = 1;
    gaddr cursor = frame + 16;
    f_088DD3DC(c);
    *W(cursor) = RESULT;
    for (;;) {
        ARG(0) = cursor; f_088DD418(c);
        gaddr packet = RESULT;
        if (packet == 0) break;
        gaddr fn = *W(PACKET_HANDLERS + *H(packet + 212) * 4u);
        ARG(0) = NET; ARG(1) = packet; ARG(2) = fn;
        rt_call_indirect(c, fn);
        all &= (int)RESULT;
    }
    return all;
}

static void frame_start(Cpu *c, gaddr g, gaddr frame) {
    if (CALL0(f_088D7F18) != 0) {
        *B(NET + 49) = 1;
    } else if (S8(NET + 48) != 0) {
        *B(NET + 44) = 0;
        *B(g + G_HALT) = 0;
        *B(g + G_HALT_3) = 0;
        if (S16(NET + 30) > NET_TIMEOUT) {
            session_timeout();
        } else if (!handle_packets(c, frame)) {
            *B(NET + 49) = 1;
            CALL1(f_088E307C, NET);
        } else {
            CALL1(f_088E30DC, NET);
            if (S8(NET + 37) != 0) *H(NET + 30) = 0;
            else CALL1(f_088E307C, NET);
        }
    } else if (S8(NET + 37) == 0) {
        *B(NET + 49) = 0;
    } else {
        CALL1(f_088E30DC, NET);
        if (S16(NET + 30) > NET_TIMEOUT) session_timeout();
        else CALL1(f_088E307C, NET);
    }
    if (S8(NET + 49) != 0) {
        *B(g + G_HALT) = 1;
        *B(g + G_HALT_3) = 1;
    }
}

/* ---- the network text ---- */

enum { TX_STEP = 0, TX_TIMER = 4, TX_SHOWN = 59, TX_BUSY = 61, TX_COUNTS = 264, TX_OPEN = 267 };

static void next_step(gaddr t) { *H(t + TX_STEP) = (uint16_t)(*H(t + TX_STEP) + 1); }

/* Counts the timer down; 1 when it reaches 0 */
static int timer_done(gaddr t) {
    int16_t left = (int16_t)(S16(t + TX_TIMER) - 1);
    *H(t + TX_TIMER) = (uint16_t)left;
    return left == 0;
}

static void text_steps(Cpu *c, gaddr g) {
    gaddr t = NET_TEXT;
    uint16_t step = *H(t + TX_STEP);
    switch (step) {
    default:   /* 0 (or anything unknown): open it */
        if (*W(NET + 20) != 0) {
            *B(*W(NET + 20)) = 0;
            *W(NET + 20) = 0;
        }
        CALL1(f_08809BE4, 0x3C);
        *H(t + TX_TIMER) = 0x3C;
        *H(t + TX_STEP) = 1;
        *B(t + TX_SHOWN) = 1;
        *B(t + TX_BUSY) = 0;
        *B(t + TX_OPEN) = 1;
        /* fall through: step 1 runs the same frame */
    case 1:
        if (S8(g + G_BUSY) != 0) break;
        if (!FCMP(F(TEXT_FADE), 0.0f, 2)) {
            *B(t + TX_BUSY) = 1;
            ARG(0) = 1;   /* as the original leaves it */
            f_0880ABD4(c);
        }
        CALL0(f_088099D4);
        next_step(t);
        break;
    case 2:
        CALL1(f_088E3F98, 0);
        if (S8(t + TX_COUNTS) != 0 || *B(NET_PREF) == 0) { *H(t + TX_TIMER) = 0x78; break; }
        if (timer_done(t)) {
            *H(t + TX_TIMER) = 0x4B0;
            next_step(t);
        }
        break;
    case 3:
        if (S8(t + TX_COUNTS) != 0 || *B(NET_PREF) == 0) {
            CALL1(f_088E3F98, 0);
            *H(t + TX_TIMER) = 0x78;
            *H(t + TX_STEP) = 2;
            break;
        }
        CALL1(f_088E3F98, 1);
        if ((*W(PAD_1_PRESSED) & 0x100) == 0 && S8(t + 33) == 0 && !timer_done(t)) break;
        CALL3(f_0887C4CC, 0, 0x2F, 0xC0);
        next_step(t);
        break;
    case 4:
        if (CALL0(f_088E3F44) == 0) break;
        *B(t + TX_OPEN) = 0;
        CALL0(f_0880AA74);
        next_step(t);
        break;
    case 5:
        if (S8(g + G_BUSY) != 0) break;
        *B(t + TX_BUSY) = 0;
        next_step(t);
        break;
    case 6:
        *B(t + TX_SHOWN) = 0;
        *B(t + TX_BUSY) = 0;
        CALL0(f_088E35B8);
        *W(t + 20) = NET_TEXT_DONE;
        *H(t + 24) = 0;
        *H(t + 2) = 0;
        *H(t + TX_STEP) = 0;
        *B(t + 47) = 0;
        CALL1(f_088D7F48, g);
        break;
    }
    CALL1(f_088D6D3C, t);
}

/* Nothing while there is no text (+8) or the frame is skipped (BATTLE + 23) */
static void network_text(Cpu *c, gaddr g, gaddr battle) {
    if (*W(NET_TEXT + 8) == 0 || S8(battle + 23) != 0) return;
    text_steps(c, g);
}

SFA_FUNC(088E30FC, game_net_frame_start) { frame_alloc(c, 0x30); frame_start(c, ARG(0), frame_at(c, 0)); frame_free(c, 0x30); }
SFA_FUNC(088DBC7C, game_net_text_steps)  { c->r[29] -= 0x20; network_text(c, ARG(0), ARG(1)); c->r[29] += 0x20; }

/* ---- the link's two ways back into a fight ---------------------------------------------------- */

void f_0882E0D0(Cpu *c); void f_08822934(Cpu *c); void f_08823304(Cpu *c); void f_08821F9C(Cpu *c);
void f_088E9458(Cpu *c);   /* (game, battle): the fighters set up again */
void f_088E95DC(Cpu *c);   /* (game, battle): the fight set up again */

#define G_MODE_AT      114           /* s8: the mode */
#define HIT_BLOCKS     0x09358410u   /* +0x118 and +0x46C: two blocks of 0x354 bytes */

/* (game, battle): 0x08821F9C (with the argument registers as the calls before leave them), then the
   fighters and the fight set up again. */
static void fight_again(Cpu *c, gaddr game, gaddr battle) {
    f_08821F9C(c);
    ARG(0) = game; ARG(1) = battle; f_088E9458(c);
    ARG(0) = game; ARG(1) = battle; f_088E95DC(c);
}

/* (game, battle): the link's fight from the start: 0x0882E0D0 outside mode 6, 0x08822934,
   0x08823304, 0x08821F9C, the fighters and the fight set up again, the two blocks at HIT_BLOCKS
   cleared, and game + 2 at 1. */
SFA_FUNC(088E967C, link_fight_from_start) {
    gaddr game = ARG(0), battle = ARG(1);
    if (S8(game + G_MODE_AT) != 6) f_0882E0D0(c);
    f_08822934(c);
    f_08823304(c);
    fight_again(c, game, battle);
    for (uint32_t i = 0; i < 0x354; i++) *B(HIT_BLOCKS + 0x118 + i) = 0;
    for (uint32_t i = 0; i < 0x354; i++) *B(HIT_BLOCKS + 0x46C + i) = 0;
    *H(game + 2) = 1;
}

/* (game, battle): the link's next fight: 0x0882E0D0 outside mode 6, 0x08821F9C, the fighters and the
   fight set up again, and game + 2 at 2. */
SFA_FUNC(088E973C, link_fight_next) {
    gaddr game = ARG(0), battle = ARG(1);
    if (S8(game + G_MODE_AT) != 6) f_0882E0D0(c);
    fight_again(c, game, battle);
    *H(game + 2) = 2;
}

/* ---- the link's start, and a fighter set up again for it -------------------------------------- */

void f_08809FC8(Cpu *c);   /* the sound thread's bit 8 */
void f_088099D4(Cpu *c);   /* the callback tables reset */
void f_08822600(Cpu *c);
void f_08805564(Cpu *c);   /* (n) */
void f_089E0B64(Cpu *c);   /* (three colours) */
void f_08804A74(Cpu *c);   /* (n): the frame pacing */
void f_088054F0(Cpu *c);   /* (n): a frame passes */
void f_08805614(Cpu *c);   /* (routine): the running task restarts there */
void f_088D7DB8(Cpu *c);   /* (): net_session_at_2_or_3 */

#define FILE_DONE      0x08E76068u   /* +4: the file read is done */

/* (game): the link's start: the sound thread's bit 8, the callback tables reset, 0x08821F9C,
   0x08822600, 0x08805564 (2), the screen black, mode 0xC, the frame pacing 0; then frames pass until the
   network's +264 is clear and the file read is done, and the task restarts at 0x088D8128. */
SFA_FUNC(088D7F48, link_start) {
    gaddr game = ARG(0);
    f_08809FC8(c);
    f_088099D4(c);
    f_08821F9C(c);
    f_08822600(c);
    ARG(0) = 2; f_08805564(c);
    ARG(0) = 0xFF000000u; ARG(1) = 0xFF000000u; ARG(2) = 0xFF000000u; f_089E0B64(c);
    *B(game + 114) = 0xC;
    ARG(0) = 0; f_08804A74(c);
    while (S8(NET_TEXT + 264) != 0 || *B(FILE_DONE + 4) == 0) { ARG(0) = 1; f_088054F0(c); }
    ARG(0) = 0x088D8128u; f_08805614(c);
}

/* (fighter, flag): a fighter set up again for the link: its counters cleared, its character and choice
   from +448 and +450, the next gauge at 0x90, +340 at 2; the computer's mark with the flag and its
   +775 at 2; and with the link's session at 2 or 3 and GAME's +22 at 1, its +374, +426 and +451
   cleared. */
SFA_FUNC(088E938C, link_fighter_again) {
    gaddr fighter = ARG(0);
    uint32_t flag = ARG(1);
    *B(fighter + 432) = 0;
    *B(fighter + 430) = 0;
    *B(fighter + 356) = 0;
    *B(fighter + 373) = 0;
    *H(fighter + 404) = 0;
    *W(fighter + 400) = 0;
    *W(fighter + 352) = 0;
    *B(fighter + 338) = (uint8_t)S8(fighter + 448);
    *B(fighter + 386) = (uint8_t)S8(fighter + 450);
    *H(fighter + 420) = 0x90;
    *H(fighter + 422) = 0;
    *H(fighter + 424) = 0;
    *B(fighter + 412) = 0;
    *B(fighter + 336) = 0;
    *B(fighter + 340) = 2;
    *B(fighter + 341) = 0;
    if (flag != 0 && S8(fighter + 775) == 2) *B(fighter + 373) = 1;
    f_088D7DB8(c);
    if (RESULT != 0 && S16(0x08E75910u + 22) == 1) {
        *B(fighter + 451) = 0;
        *H(fighter + 426) = 0;
        *B(fighter + 374) = 0;
    }
}

/* ---- the link's fight set up again ----------------------------------------------------------------- */

void f_08836538(Cpu *c);
void f_0883680C(Cpu *c);   /* (line-up) */

#define NET_FIGHT_KIND (0x09523980u + 52)   /* s16: the line-up */
#define NET_FIGHT_SPEED (0x09523980u + 48)  /* s8 */

/* (x, y): x's counters (+2 .. +22) cleared, y's +15 and +81 and x's +69 and +72 cleared, x's +41 and
   +57 its +53, +43 set, the line-up from the link and x's +45 and +73 too; then 0x08836538, and
   0x0883680C with a line-up. */
SFA_FUNC(088E95DC, link_fight_again) {
    gaddr x = ARG(0), y = ARG(1);
    for (uint32_t at = 2; at <= 22; at += 2) if (at != 12) *H(x + at) = 0;
    *B(y + 15) = 0; *B(y + 81) = 0;
    *B(x + 72) = 0; *B(x + 69) = 0;
    int32_t side = S8(x + 53);
    *B(x + 43) = 1; *B(x + 41) = (uint8_t)side; *B(x + 57) = (uint8_t)side;
    int32_t lineup = S16(NET_FIGHT_KIND);
    *H(y + 56) = (uint16_t)lineup;
    int32_t speed = S8(NET_FIGHT_SPEED);
    *B(x + 45) = (uint8_t)speed; *B(x + 73) = (uint8_t)speed;
    ARG(1) = (uint32_t)speed; ARG(2) = (uint32_t)lineup;
    f_08836538(c);
    if (S16(y + 56) != 0) CALL1(f_0883680C, (uint32_t)(int32_t)S16(y + 56));
}


void f_08820C94(Cpu *c);   /* (line-up, link) */
void f_088E938C(Cpu *c);   /* (fighter, flag): set up again */
void f_088E9380(Cpu *c);   /* (list) */

#define LINK_LIST_1    0x09517A28u
#define LINK_LIST_2    0x09517A50u

/* The fighters of each line-up (sides; -1 for none): 0 the two players, 1 the first player and the
   partners, 2 the second player and the partners, 3 the players and the first partner. */
static const int8_t LINK_LINEUPS[4][3] = { { 0, 1, -1 }, { 0, 2, 3 }, { 1, 2, 3 }, { 0, 1, 2 } };

/* (x, y): the link's fighters set up again: the line-up from the link, 0x08820C94, then each of its
   fighters set up, the last first, with the flag in modes 0xD and 0x13 unless x's +53 has bit 2; both
   lists' +1 and +2 cleared. (A line-up past 3 sets up whatever the PSP code's stack held; none
   here.) */
SFA_FUNC(088E9458, link_fighters_again) {
    gaddr x = ARG(0), y = ARG(1);
    int32_t lineup = S16(NET_FIGHT_KIND);
    *H(y + 56) = (uint16_t)lineup;
    CALL2(f_08820C94, (uint32_t)lineup, 0x09523980u);
    lineup = S16(y + 56);
    int32_t mode = S8(x + 114);
    uint32_t flag = (mode == 0x13 || mode == 0xD) && !(S8(x + 53) & 4);
    if (lineup >= 0 && lineup <= 3)
        for (int i = 2; i >= 0; i--)
            if (LINK_LINEUPS[lineup][i] >= 0) CALL2(f_088E938C, fighter_at((uint32_t)LINK_LINEUPS[lineup][i]), flag);
    CALL1(f_088E9380, LINK_LIST_1);
    CALL1(f_088E9380, LINK_LIST_2);
}
