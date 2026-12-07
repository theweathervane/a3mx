/* The small frame and call steps that many of the game's routines share, one definition each.
 *
 * The PSP code repeats a few shapes all over: open a 0x20-byte stack frame and save s0 / ra in it,
 * call another routine with the return address the original sets, put s0 / s1 / ra back and close the
 * frame. During the decomp each batch file had its own copy of these steps (about two thousand copies,
 * a few dozen shapes); the third readability pass puts each shape here once. They keep every effect the
 * original has on s0 - s7, sp, ra and the stack, since the code around them reads those: a call sets the
 * return address (c->r[31]) before it, as the callee may save it on the stack.
 *
 * These are our helpers, not game routines: they have no PSP address of their own. They are checked
 * through the routines that use them (snaptest.c, A3MX_SNAP_STRICT=1, and the parity scenarios).
 */
#ifndef A3MX_FRAMES_H
#define A3MX_FRAMES_H
#include "decomp.h"
#include "guest_mem.h"

/* ---- calls: the arguments, the return address the original sets, then the routine ---- */

/* fn, with the return address the original sets before it (the arguments as they are) */
static inline void call(Cpu *c, void (*fn)(Cpu *), uint32_t back) { c->r[31] = back; fn(c); }

/* fn, run as the original's call at `back` runs it (ra = back while it runs), for routines that keep no PSP frame:
   the calling routine's own return address is as it was afterwards, as the original's is once it returns. */
static inline void run_at(Cpu *c, void (*fn)(Cpu *), uint32_t back) {
    uint32_t ra = c->r[31];
    c->r[31] = back; fn(c);
    c->r[31] = ra;
}
/* run_at() for a routine reached through a pointer (a handler from a table, a callback): the guest address `fn`
   runs as the original's jalr at `back` runs it, the calling routine's own return address kept. No routine the
   game calls through a pointer reads s0 - s7 or leaves them changed (live.py's union over every routine whose
   address is taken), so a caller may keep its s-registers as C locals around this call. */
static inline void run_ptr_at(Cpu *c, uint32_t fn, uint32_t back) {
    uint32_t ra = c->r[31];
    c->r[31] = back; rt_call_indirect(c, fn);
    c->r[31] = ra;
}
/* run_at() with fn's first argument / first two arguments */
static inline void run_at1(Cpu *c, uint32_t a0, void (*fn)(Cpu *), uint32_t back) { ARG(0) = a0; run_at(c, fn, back); }
static inline void run_at2(Cpu *c, uint32_t a0, uint32_t a1, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = a0; ARG(1) = a1; run_at(c, fn, back);
}

/* fn (a0) */
static inline void call1(Cpu *c, uint32_t a0, void (*fn)(Cpu *), uint32_t back) { ARG(0) = a0; c->r[31] = back; fn(c); }

/* fn (a0, a1) */
static inline void call2(Cpu *c, uint32_t a0, uint32_t a1, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = a0; ARG(1) = a1; c->r[31] = back; fn(c);
}

/* One of two routines in a fresh 0x20 frame with ra at +16: `b` when take_b, else `a`. */
static inline void ra20_pick(Cpu *c, int take_b, void (*a)(Cpu *), uint32_t ra_a, void (*b)(Cpu *), uint32_t ra_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    if (take_b) { c->r[31] = ra_b; b(c); }
    else { c->r[31] = ra_a; a(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* fn in a frame of `size` bytes with ra kept at +ra_at; ra back afterwards. */
static inline void framed_call(Cpu *c, uint32_t size, uint32_t ra_at, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= size;
    *W(c->r[29] + ra_at) = c->r[31];
    c->r[31] = back; fn(c);
    c->r[31] = *W(c->r[29] + ra_at);
    c->r[29] += size;
}

/* fn in a frame of `size` bytes with ra kept at +slot (ra kept in C as well); ra back afterwards. */
static inline void wrap(Cpu *c, uint32_t size, uint32_t slot, uint32_t back, void (*fn)(Cpu *)) {
    uint32_t ra = c->r[31];
    c->r[29] -= size;
    *W(c->r[29] + slot) = ra;
    c->r[31] = back; fn(c);
    c->r[31] = ra;
    c->r[29] += size;
}

/* ---- frames: opening ---- */

/* A 0x20 frame with ra at +16. Closed by frame_out(). */
static inline void frame_ra_in(Cpu *c) { c->r[29] -= 0x20; *W(c->r[29] + 16) = c->r[31]; }

/* A frame of `size` bytes for the routine's own stack data; its address (the new sp) returned. Closed by frame_free(). */
static inline uint32_t frame_alloc(Cpu *c, uint32_t size) { c->r[29] -= size; return c->r[29]; }
static inline void frame_free(Cpu *c, uint32_t size) { c->r[29] += size; }
/* the stack pointer set back to a value kept earlier (a frame sized at run time, left through s8) */
static inline void frame_reset(Cpu *c, uint32_t sp) { c->r[29] = sp; }

/* The steps of a frame one at a time, for routines whose frame code is spread between their other statements: */
/* the address `at` bytes into the routine's frame (sp + at) */
static inline uint32_t frame_at(Cpu *c, uint32_t at) { return c->r[29] + at; }
/* ra kept in the frame at +at / ra back from +at */
static inline void frame_keep_ra(Cpu *c, uint32_t at) { *W(c->r[29] + at) = c->r[31]; }
static inline void frame_take_ra(Cpu *c, uint32_t at) { c->r[31] = *W(c->r[29] + at); }
/* sN kept in the frame at +at / sN back from +at */
static inline void frame_keep_s(Cpu *c, uint32_t at, int n) { *W(c->r[29] + at) = c->r[16 + n]; }
static inline void frame_take_s(Cpu *c, uint32_t at, int n) { c->r[16 + n] = *W(c->r[29] + at); }
/* the return address the routine was called with, and setting it back (or to another one) */
static inline uint32_t return_address(Cpu *c) { return c->r[31]; }
static inline void set_return_address(Cpu *c, uint32_t ra) { c->r[31] = ra; }

/* A frame of `size` bytes with ra at +at. Closed by frame_out_at() with the same numbers. */
static inline void frame_ra_in_at(Cpu *c, uint32_t size, uint32_t at) { c->r[29] -= size; *W(c->r[29] + at) = c->r[31]; }
static inline void frame_out_at(Cpu *c, uint32_t size, uint32_t at) { c->r[31] = *W(c->r[29] + at); c->r[29] += size; }

/* A 0x20 frame with ra at +16 (ra also kept in *ra). */
static inline void frame_in(Cpu *c, uint32_t *ra) { *ra = c->r[31]; c->r[29] -= 0x20; *W(c->r[29] + 16) = *ra; }

/* A 0x20 frame keeping s0 (+16) and ra (+20); s0 = a0, returned. */
static inline uint32_t frame_x_in(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

/* A 0x20 frame keeping s0 (+16), s1 (+20) and ra (+24); s0 = a, s1 = b. Closed by tail_s0_s1(). */
static inline void frame_s0_s1_in(Cpu *c, uint32_t a, uint32_t b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16]; *W(c->r[29] + 20) = c->r[17]; *W(c->r[29] + 24) = c->r[31];
    c->r[16] = a; c->r[17] = b;
}

/* A 0x20 frame keeping s0 (+16), s1 (+20) and ra (+24); s0 = a0, returned (s1 is set later with set_s1).
   Closed by tail_s0_s1(). */
static inline uint32_t frame_s0_s1_keep(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16]; *W(c->r[29] + 20) = c->r[17]; *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

/* A 0x20 frame keeping s0 (+16) and ra (+20). Closed by frame_s0_out(). */
static inline void frame_s0_save(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16]; *W(c->r[29] + 20) = c->r[31];
}

/* A 0x20 frame keeping s0 (+16), s1 (+20) and ra (+24). Closed by tail_s0_s1(). */
static inline void frame_s0_s1_save(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16]; *W(c->r[29] + 20) = c->r[17]; *W(c->r[29] + 24) = c->r[31];
}

/* s1 = v (kept for the code the routine calls), v returned */
static inline uint32_t set_s1(Cpu *c, uint32_t v) { c->r[17] = v; return v; }

/* sN = v (s0 - s7; kept for the code the routine calls), v returned */
static inline uint32_t set_s(Cpu *c, int n, uint32_t v) { c->r[16 + n] = v; return v; }

/* sN as the caller left it (s0 - s7), to be put back with set_s() before the routine returns */
static inline uint32_t get_s(Cpu *c, int n) { return c->r[16 + n]; }

/* The scratch registers by their MIPS names. A routine that leaves a value in one for the piece of code after it
   (the game's split routines do) keeps it there with set_reg(); its own reads use a C local that mirrors it. */
enum { R_AT = 1, R_V1 = 3, R_T0 = 8, R_T1 = 9, R_T2 = 10, R_T3 = 11, R_T4 = 12, R_T5 = 13, R_T6 = 14, R_T7 = 15,
       R_T8 = 24, R_T9 = 25, R_S8 = 30 };
/* register n's value as the code before left it / register n = v, v returned */
static inline uint32_t get_reg(Cpu *c, int n) { return c->r[n]; }
static inline uint32_t set_reg(Cpu *c, int n, uint32_t v) { c->r[n] = v; return v; }

/* A frame of `size` bytes keeping s0 .. s(n-1) at +at, +at+4, ... and ra at +ra_at. Closed by frame_close(). */
static inline void frame_open(Cpu *c, uint32_t size, uint32_t at, int n, uint32_t ra_at) {
    c->r[29] -= size;
    for (int k = 0; k < n; k++) *W(c->r[29] + at + 4u * k) = c->r[16 + k];
    *W(c->r[29] + ra_at) = c->r[31];
}

/* s0 .. s(n-1) and ra as frame_open() kept them, the frame closed. */
static inline void frame_close(Cpu *c, uint32_t size, uint32_t at, int n, uint32_t ra_at) {
    for (int k = 0; k < n; k++) c->r[16 + k] = *W(c->r[29] + at + 4u * k);
    c->r[31] = *W(c->r[29] + ra_at);
    c->r[29] += size;
}

/* A 0x20 frame keeping s0 (+16) and ra (+20), both also in sv; s0 = o. Closed by leave(). */
static inline void enter(Cpu *c, uint32_t o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

/* ---- frames: closing ---- */

/* ra from +16, the 0x20 frame closed. */
static inline void frame_out(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* ra as kept by frame_in(), the 0x20 frame closed. */
static inline void frame_out_ra(Cpu *c, uint32_t ra) { c->r[31] = ra; c->r[29] += 0x20; }

/* s0 from +16, ra from +20, the 0x20 frame closed. */
static inline void frame_s0_out(Cpu *c) { c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20); c->r[29] += 0x20; }

/* s0 from +16, s1 from +20, ra from +24, the 0x20 frame closed. */
static inline void tail_s0_s1(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24); c->r[29] += 0x20;
}

/* s0 and ra as enter() kept them, the 0x20 frame closed. */
static inline void leave(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* ---- guest stack buffers ---- */

/* A buffer of `size` bytes on the game's stack for data the routine hands to the routines it calls by address
   (they write or read through it: a pair of words to swap, a palette built for a copy, a stick read back) or reads
   as the stack holds it. It has to be in the PSP's memory, where the PSP code keeps it in its stack frame: the
   stack pointer moves down by `size` as that frame does and the buffer's address is returned. The routine is plain
   C otherwise; tools/progress.py counts these apart ("a guest stack buffer"). Closed by stack_buffer_free(). */
static inline uint32_t stack_buffer(Cpu *c, uint32_t size) { c->r[29] -= size; return c->r[29]; }
static inline void stack_buffer_free(Cpu *c, uint32_t size) { c->r[29] += size; }

/* ---- small steps ---- */

/* The byte at a, one up; the new value. */
static inline uint8_t inc8(uint32_t a) { uint8_t v = (uint8_t)(*B(a) + 1); *B(a) = v; return v; }

#endif
