/* A small script reader in three parts: an entry read (a wait, a word whose low four bits say how many
 * words follow, and those words), the wait, and the entry's own routine.
 *
 * (a, script): a is the task's step record (+6 the reader's part), the script its state (+60 its
 * place, +64 the wait, +66 the entry's word, +68 on its words, +101 set to stop).
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../frames.h"
#include "../guest_mem.h"

void rt_call_indirect(Cpu *c, uint32_t addr);
void f_089DF87C(Cpu *c); void f_089DF91C(Cpu *c); void f_089DF97C(Cpu *c);

#define S_PLACE        60
#define S_WAIT         64            /* s16 */
#define S_WORD         66            /* s16 */
#define S_WORDS        0x44
#define S_STOP         101           /* s8 */
#define A_PART         6             /* u16 */
#define A_HELD         93            /* s8 */
#define ENTRY_KINDS    0x08AB79E0u   /* by bits 4 - 5 of the entry's word */

static void part_on(gaddr a) { *H(a + A_PART) = (uint16_t)(*H(a + A_PART) + 1); }

/* (a, script): the next entry read: its wait, its word and as many words as the word's low four bits
   say; a's part moves on and the wait starts. */
SFA_FUNC(089DF87C, script_read) {
    gaddr a = ARG(0), script = ARG(1);
    gaddr at = *W(script + S_PLACE);
    *H(script + S_WAIT) = (uint16_t)S16(at);
    *H(script + S_WORD) = (uint16_t)S16(at + 2);
    at += 4;
    gaddr to = script + S_WORDS;
    for (int32_t i = 0; i < (S16(script + S_WORD) & 0xF); i++, at += 2, to += 2) *H(to) = (uint16_t)S16(at);
    *W(script + S_PLACE) = at;
    part_on(a);
    ARG(0) = a; ARG(1) = script; ARG(2) = script; f_089DF91C(c);
}

/* (a, script): unless a's +93 is set the wait counts down; when it is over a's part moves on and the
   entry runs. */
SFA_FUNC(089DF91C, script_wait) {
    gaddr a = ARG(0), script = ARG(1);
    if (S8(a + A_HELD) != 0) return;
    int32_t t = S16(script + S_WAIT) - 1;
    *H(script + S_WAIT) = (uint16_t)t;
    if ((int16_t)t > 0) return;
    part_on(a);
    ARG(0) = a; ARG(1) = script; ARG(2) = script; f_089DF97C(c);
}

/* (a, script): the entry's own routine (ENTRY_KINDS by two bits of its word); then, unless the script
   stops, a's part goes back to 1 and the next entry is read; with it stopping a's part moves on. */
SFA_FUNC(089DF97C, script_run) {
    gaddr a = ARG(0), script = ARG(1);
    uint32_t routine = *W(ENTRY_KINDS + (((uint32_t)(S16(script + S_WORD) >> 4) & 3) << 2));
    ARG(0) = a; ARG(1) = script; ARG(2) = routine;
    rt_call_indirect(c, routine);
    if (S8(script + S_STOP) != 0) { part_on(a); return; }
    *H(a + A_PART) = 1;
    ARG(0) = a; ARG(1) = script; f_089DF87C(c);
}

/* ---- the requests the frame left on the screen object ---------------------------------------------- */

void f_088233BC(Cpu *c); void f_089DEA64(Cpu *c); void f_089E0254(Cpu *c); void f_089DE9F0(Cpu *c);
void f_08822934(Cpu *c); void f_08823304(Cpu *c); void f_0882222C(Cpu *c); void f_089DFED4(Cpu *c);
void f_089E044C(Cpu *c); void f_08821FEC(Cpu *c); void f_08822444(Cpu *c); void f_08821F9C(Cpu *c);
void f_089DEB18(Cpu *c); void f_089E0324(Cpu *c);

#define GAME           0x08E75910u
#define PENDING_FREE   0x09525E00u   /* s8 set, then the word at +4 to hand to 0x088233BC */

/* Whether the request flag at `at` is set; it is cleared. */
static int take(gaddr at) { if (S8(at) == 0) return 0; *B(at) = 0; return 1; }

/* (screen): what other code asked of it this frame, each flag cleared as it is served: +99 (GAME + 93
   / 94 cleared, a pending free handed on, then 0x089DEA64); +101 (GAME + 2 on: the step stops); the
   four palette lists +126 .. +132 taken into +24 .. +30 when they differ (0x089E0254 with the new and
   the old); +102 the teams (0x089DE9F0); +104 (0x08822934, 0x08823304, 0x0882222C, 0x089DFED4,
   0x089E044C); +105; +106 by its number (1: 0x08821FEC and 0x089E044C, 2: 0x08822444, 4: 0x08821F9C
   and 0x089E044C); +107 (0x089DEB18); +100 (palette list +150); +98 (0x089E0324 with +110); +109. */
SFA_FUNC(089DF624, screen_requests_serve) {
    gaddr screen = ARG(0);
    if (S8(screen + 99) != 0) {
        *B(GAME + 93) = 0; *B(GAME + 94) = 0;
        if (take(PENDING_FREE)) { ARG(0) = *W(PENDING_FREE + 4); f_088233BC(c); }
        *B(screen + 99) = 0;
        ARG(0) = screen; f_089DEA64(c);
    }
    if (take(screen + S_STOP)) *H(GAME + 2) = (uint16_t)(*H(GAME + 2) + 1);
    for (uint32_t i = 0; i < 4; i++) {
        int16_t have = S16(screen + 24 + 2 * i), want = S16(screen + 126 + 2 * i);
        if (have == want) continue;
        *H(screen + 24 + 2 * i) = (uint16_t)want;
        ARG(0) = (uint32_t)(int32_t)want; ARG(1) = (uint32_t)(int32_t)have; f_089E0254(c);
    }
    if (take(screen + 102)) { ARG(0) = screen; f_089DE9F0(c); }
    if (S8(screen + 104) != 0) {
        f_08822934(c); f_08823304(c); f_0882222C(c);   /* with the argument registers as they are */
        ARG(0) = screen; f_089DFED4(c);
        *B(screen + 104) = 0;
        ARG(0) = screen; f_089E044C(c);
    }
    take(screen + 105);
    int32_t k = S8(screen + 106);
    if (k != 0) {
        if (k == 1) { f_08821FEC(c); ARG(0) = screen; f_089E044C(c); }
        else if (k == 2) f_08822444(c);
        else if (k == 4) { f_08821F9C(c); ARG(0) = screen; f_089E044C(c); }
        *B(screen + 106) = 0;
    }
    if (take(screen + 107)) { ARG(0) = screen; f_089DEB18(c); }
    if (take(screen + 100)) { ARG(0) = (uint32_t)(int32_t)S16(screen + 150); f_089E0254(c); }
    if (S8(screen + 98) != 0) { ARG(0) = (uint32_t)(int32_t)S16(screen + 110); f_089E0324(c); *B(screen + 98) = 0; }
    take(screen + 109);
}


void f_08821F9C(Cpu *c);
void f_089DEB18(Cpu *c);
void f_089E0254(Cpu *c);
void f_089E0324(Cpu *c);
void f_089E044C(Cpu *c);

/* The end of a routine with s0 kept in a 0x20 frame (a0 a kind): for kind 4, 0x08821F9C and 0x089E044C
 * (s0); +106 cleared; then each pending request answered and cleared: +107 by 0x089DEB18, +100 by
 * 0x089E0254 (+150), +98 by 0x089E0324 (+110), and +109 cleared. */
SFA_FUNC(089DF790, tail_requests_106_109) {
    ARG(1) = 4;
    if (ARG(0) == 4) {
        call(c, f_08821F9C, 0x089DF7BCu);
        ARG(0) = c->r[16]; call(c, f_089E044C, 0x089DF7C4u);
    }
    *B(c->r[16] + 106) = 0;
    ARG(0) = (uint32_t)S8(c->r[16] + 107);
    if (ARG(0) != 0) {
        *B(c->r[16] + 107) = 0;
        ARG(0) = c->r[16]; call(c, f_089DEB18, 0x089DF7E0u);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 100);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 150);
        *B(c->r[16] + 100) = 0; call(c, f_089E0254, 0x089DF7F8u);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 98);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 110); call(c, f_089E0324, 0x089DF80Cu);
        *B(c->r[16] + 98) = 0;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 109);
    if (ARG(0) != 0) *B(c->r[16] + 109) = 0;
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

