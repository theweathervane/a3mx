/* Still longer character and object steps no scenario reaches, each written by hand from its translation,
 * the registers each leaves set kept as the PSP code leaves them. Checked with the snapshot test
 * (snaptest.c) where it can run them.
 */
#include "step.h"
#include "../guest_mem.h"

void f_08861848(Cpu *c); void f_0886163C(Cpu *c); void f_088616EC(Cpu *c); void f_08861674(Cpu *c);
void f_0886469C(Cpu *c); void f_0886DB2C(Cpu *c); void f_0886A530(Cpu *c); void f_08862004(Cpu *c);
void f_0886B144(Cpu *c); void f_0886DDCC(Cpu *c); void f_0886DEC8(Cpu *c); void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c); void f_08821424(Cpu *c); void f_0887C614(Cpu *c); void f_08864740(Cpu *c);
void f_088D3EC0(Cpu *c); void f_0886CA2C(Cpu *c);

void f_08863114(Cpu *c); void f_088D3A64(Cpu *c); void f_0886D468(Cpu *c); void f_088370D8(Cpu *c);
void f_088D31AC(Cpu *c); void f_08821368(Cpu *c); void f_088D2E04(Cpu *c); void f_089D8C40(Cpu *c);
void f_08821AA8(Cpu *c); void f_08821044(Cpu *c);

void f_0886B68C(Cpu *c); void f_0886E3CC(Cpu *c); void f_0887DD30(Cpu *c); void f_0887C408(Cpu *c);
void f_0882196C(Cpu *c); void f_08822EAC(Cpu *c); void f_0886E294(Cpu *c); void f_0886AE04(Cpu *c);
void f_0886C6EC(Cpu *c); void f_0886D2EC(Cpu *c); void f_08837098(Cpu *c); void f_08863A50(Cpu *c);
void f_088D35D0(Cpu *c); void f_088D36D0(Cpu *c); void f_08821330(Cpu *c); void f_0886BB1C(Cpu *c);
void f_088768F0(Cpu *c); void f_0887684C(Cpu *c); void f_0887DF88(Cpu *c); void f_088231C8(Cpu *c);
void f_08821A64(Cpu *c); void f_08863114(Cpu *c); void f_0886A6D4(Cpu *c); void f_0887FD2C(Cpu *c);
void f_0880A6CC(Cpu *c); void f_0880AEA8(Cpu *c); void f_08822D2C(Cpu *c); void f_089426E4(Cpu *c);
void f_088D3A64(Cpu *c); void f_088D2E04(Cpu *c); void f_088D31AC(Cpu *c); void f_08821AA8(Cpu *c);
void f_0883F168(Cpu *c); void f_0886163C(Cpu *c); void f_08861674(Cpu *c); void f_088616EC(Cpu *c);
void f_08861848(Cpu *c); void f_0886E3CC(Cpu *c); void f_0887E14C(Cpu *c); void f_08887AFC(Cpu *c);
void f_088D2E04(Cpu *c); void f_088D31EC(Cpu *c); void f_088D3A30(Cpu *c); void f_088D3EC0(Cpu *c);
void f_08937C84(Cpu *c); void f_0899AB40(Cpu *c); void f_0899AB88(Cpu *c); void f_0899ABDC(Cpu *c);
void f_0899ABF8(Cpu *c); void f_089B47B4(Cpu *c); void f_089E8EE8(Cpu *c); void f_089F7C10(Cpu *c);

static void t_call0(Cpu *c, void (*fn)(Cpu *), uint32_t back) { c->r[31] = back; fn(c); }
static void t_call1(Cpu *c, uint32_t a, void (*fn)(Cpu *), uint32_t back) { ARG(0) = a; c->r[31] = back; fn(c); }
static void t_call2(Cpu *c, uint32_t a, uint32_t b, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = a; c->r[5] = b; c->r[31] = back; fn(c);
}
static void t_call3(Cpu *c, uint32_t a, uint32_t b, uint32_t d, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = a; c->r[5] = b; c->r[6] = d; c->r[31] = back; fn(c);
}
/* The caller's 0x20 frame popped: s0 .. s(n-1) from +16 on, then ra. */
static void pop20(Cpu *c, int n) {
    for (int k = 0; k < n; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 16 + 4 * n);
    c->r[29] += 0x20;
}

/* Tail: 0x08887AFC, then on at 0x0883F168. */
SFA_FUNC(0883F160, frame_call_then_on) {
    t_call0(c, f_08887AFC, 0x0883F168u);
    f_0883F168(c);
}

/* Tail of a three-in-a-row hit (s0 the fighter, s1 the other): when the other's frame +1 is set,
 * the 0x088D3A30 (-40, 0x3C) push, 0x0887E14C, action 0x13, the step on and both fighters' +127
 * and +605 timers 0xD; then +127 counts down, 0x08861848 at 0. */
SFA_FUNC(08925584, three_in_a_row_tail) {
    uint32_t x = c->r[16], y = c->r[17];
    if (*B(*W(y + 296) + 1) != 0) {
        t_call3(c, x, 0xFFFFFFD8u, 0x3C, f_088D3A30, 0x089255A0u);
        t_call1(c, x, f_0887E14C, 0x089255A8u);
        t_call2(c, x, 0x13, f_088616EC, 0x089255B4u);
        *B(x + 3) = (uint8_t)(*B(x + 3) + 1);
        *B(x + 127) = 0xD;
        *B(y + 127) = 0xD;
        *B(x + 605) = 0xD;
        *B(y + 605) = 0xD;
    }
    int32_t t = S8(x + 127);
    if (t != 0) *B(x + 127) = (uint8_t)(t - 1);
    else t_call1(c, x, f_08861848, 0x08925658u);
    pop20(c, 2);
}

/* Tails of move 13's setup: 0x08937C84 (side 0 / 1), then 0x0886E3CC (8, 4). */
SFA_FUNC(08937AF4, setup_move13_tail_0) {
    uint32_t x = c->r[16];
    t_call2(c, x, 0, f_08937C84, 0x08937B00u);
    t_call3(c, x, 8, 4, f_0886E3CC, 0x08937B10u);
    pop20(c, 1);
}
SFA_FUNC(08937BE0, setup_move13_tail_1) {
    uint32_t x = c->r[16];
    t_call2(c, x, 1, f_08937C84, 0x08937BECu);
    t_call3(c, x, 8, 4, f_0886E3CC, 0x08937BFCu);
    pop20(c, 2);
}

/* Tail of the get-up pick (s0 the fighter, s1 its own kind): with +290's low bits set the kind
 * +194 picks 0x0899AB40 (none), 0x0899AB88 (s1's), 0x0899ABDC (+508 under 72); otherwise action
 * 6 + 2 * kind, or 7 + 2 * kind (0x0899ABF8 for kind 2) when the 0x08A9AF98 limit is under
 * +508. */
SFA_FUNC(0899D6FC, get_up_pick_tail) {
    uint32_t x = c->r[16];
    int32_t kind = S8(x + 194);
    c->r[6] = (uint32_t)kind;
    if (*H(x + 290) & 3) {
        if (kind == 0) { t_call1(c, x, f_0899AB40, 0x0899D71Cu); pop20(c, 2); return; }
        if ((uint32_t)kind == c->r[17]) { t_call1(c, x, f_0899AB88, 0x0899D7ACu); pop20(c, 2); return; }
        if (S16(x + 508) < 72) { t_call1(c, x, f_0899ABDC, 0x0899D790u); pop20(c, 2); return; }
    }
    uint32_t base = 6;
    if (S16(0x08A9AF98u + 2 * kind) < S16(x + 508)) {
        if (kind == 2) { t_call1(c, x, f_0899ABF8, 0x0899D7DCu); pop20(c, 2); return; }
        base = 7;
    }
    t_call2(c, x, (base + ((uint32_t)kind << 1)) & 0xFFFF, f_08861674, 0x0899D780u);
    pop20(c, 2);
}

/* The drift turn shared by two step tails: +76 cleared; a +77 with 0x80 flips the facing +11 and
 * keeps its low nibble. Returns the step (0 none). */
static int32_t drift_step(Cpu *c, uint32_t x) {
    *B(x + 76) = 0;
    int32_t v = S8(x + 77);
    if (v == 0) return 0;
    if (v & 0x80) {
        *B(x + 11) = (uint8_t)(*B(x + 11) ^ 1);
        *B(x + 77) = (uint8_t)(v & 0xF);
        v &= 0xF;
    }
    return v;
}
/* The drift's x move +18 by s1 (mirrored when the facing +11 is clear). */
static void drift_move(Cpu *c, uint32_t x) {
    if (*B(x + 11) == 0) c->r[17] = (uint32_t)(int32_t)(int16_t)(0 - c->r[17]);
    *H(x + 18) = (uint16_t)(S16(x + 18) + c->r[17]);
}
/* The drift's end: a hit flag +75 sets action `act` and steps on. */
static void drift_end(Cpu *c, uint32_t x, uint32_t act, uint32_t ra) {
    if (S8(x + 75) < 0) {
        t_call2(c, x, act, f_0886163C, ra);
        *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
    }
    pop20(c, 2);
}
/* The y fall: +20 by the speed +100, the speed by +108. */
static void drift_fall(uint32_t x) {
    uint32_t v = *W(x + 100), a = *W(x + 108);
    *W(x + 20) = *W(x + 20) + v;
    *W(x + 100) = v + a;
}

/* Tail of the drift cue steps (a0 the cue kind: 2 pushes -0x4E, 0x4E): the drift steps 1..5
 * (2 a rise 0x37000 / -0x5000 and step 2, a fall with x 1, x 1, a rise 0x70000 / -0x10000 and
 * step 5, a fall with x -11). */
SFA_FUNC(0899DFC0, drift_cue_tail) {
    uint32_t x = c->r[16];
    if (ARG(0) == 2) t_call3(c, x, 0xFFFFFFB2u, 0x4E, f_088D3A30, 0x0899DFD8u);
    int32_t v = drift_step(c, x);
    if (v != 0) {
        uint32_t k = (uint32_t)v - 1;
        if (k < 5) {
            if (k == 1) { drift_fall(x); c->r[17] = 1; }
            else if (k == 2) c->r[17] = 1;
            else if (k == 3) {
                *B(x + 77) = 5;
                *W(x + 100) = 0x70000;
                *W(x + 108) = 0xFFFF0000u;
            } else if (k == 4) { drift_fall(x); c->r[17] = 0xFFFFFFF5u; }
            else {
                *B(x + 77) = 2;
                *W(x + 100) = 0x37000;
                *W(x + 108) = 0xFFFFB000u;
            }
        }
        drift_move(c, x);
    }
    drift_end(c, x, 0x30, 0x0899E0FCu);
}

/* Tail of the d3a30 step moves (a0 the cue kind: 2 pushes -0x2E, 0x50): steps 1 (x 3), 2 (a
 * jump: step 3, y +9, speed 0x80000 / -0x10000), 3 (a fall with x 6), 4 (x -4). */
SFA_FUNC(089BF528, step_moves_tail) {
    uint32_t x = c->r[16];
    if (ARG(0) == 2) t_call3(c, x, 0xFFFFFFD2u, 0x50, f_088D3A30, 0x089BF540u);
    int32_t v = drift_step(c, x);
    if (v != 0) {
        if (v < 3) {
            if (v > 0) {
                if (v < 2) c->r[17] = 3;
                else {
                    *B(x + 77) = 3;
                    *W(x + 108) = 0xFFFF0000u;
                    *W(x + 20) = *W(x + 20) + 0x90000;
                    *W(x + 100) = 0x80000;
                }
            }
        } else if (v < 4) { drift_fall(x); c->r[17] = 6; }
        else if (v < 5) c->r[17] = 0xFFFFFFFCu;
        drift_move(c, x);
    }
    drift_end(c, x, 0x36, 0x089BF634u);
}

/* Tail of the d3a30 hop rows (s0 the fighter, s1 the row, s2 the owner): the row's 0x08AA703A
 * hop through 0x089B47B4 starts the hop (+82 its time, the owner's step, 0x17, the row's
 * 0x08AA7034 action); then +82 counts down, at 0 the 0x08AA7028 push, 0x16 and the next row
 * (+828); 0x088D3EC0 at the end. */
SFA_FUNC(089B493C, hop_rows_tail) {
    uint32_t x = c->r[16];
    uint32_t row = c->r[17];
    c->r[17] = 0x08AA703Au;
    t_call2(c, x, (uint32_t)S8(0x08AA703Au + 2 * row), f_089B47B4, 0x089B4958u);
    if (c->r[2] != 0) {
        *H(x + 82) = (uint16_t)S8(0x08AA703Au + 2 * *W(x + 828) + 1);
        *B(x + 3) = *B(c->r[18] + 3);
        t_call2(c, x, 0x17, f_088D2E04, 0x089B4990u);
        t_call2(c, x, *H(0x08AA7034u + 2 * *W(x + 828)), f_088616EC, 0x089B49B0u);
    }
    int32_t t = S16(x + 82);
    if (t != 0) {
        *H(x + 82) = (uint16_t)(t - 1);
        if ((int16_t)(t - 1) == 0) {
            uint32_t p = 0x08AA7028u + 4 * *W(x + 828);
            t_call3(c, x, (uint32_t)S16(p), (uint32_t)S16(p + 2), f_088D3A30, 0x089B49F8u);
            t_call2(c, x, 0x16, f_088D2E04, 0x089B4A04u);
            *W(x + 828) = *W(x + 828) + 1;
        }
    }
    t_call1(c, x, f_088D3EC0, 0x089B4A18u);
    pop20(c, 3);
}

/* Tail of the hop steps (a0 the step): under 2 the hop start through 0x089B47B4 (action 0x2B,
 * speeds 0x60000 / 0 / 0x3C000 / -0xC000, x mirrored on the 2P side +337, +73 set, the step on);
 * 2 with +73 set the 0x088D31EC fall until +132 reaches +22, else a +75 hit (action 0x23, +828
 * 0x58). */
SFA_FUNC(089B4A7C, hop_steps_tail) {
    uint32_t x = c->r[16];
    int32_t s = (int32_t)ARG(0);
    if (s < 2) {
        t_call2(c, x, 0, f_089B47B4, 0x089B4ABCu);
        if (c->r[2] != 0) {
            t_call2(c, x, 0x2B, f_088616EC, 0x089B4ACCu);
            *W(x + 96) = 0x60000;
            *W(x + 104) = 0;
            *W(x + 100) = 0x3C000;
            *W(x + 108) = 0xFFFF4000u;
            uint32_t step = *B(x + 3);
            if (S8(x + 337) == 0) *W(x + 96) = 0 - *W(x + 96);
            *B(x + 73) = 1;
            *B(x + 3) = (uint8_t)(step + 1);
        }
    } else if (s < 3) {
        if (S8(x + 73) != 0) {
            t_call1(c, x, f_088D31EC, 0x089B4B2Cu);
            if (!(S16(x + 132) < S16(x + 22))) *B(x + 73) = 0;
        } else if (S8(x + 75) & 0x80) {
            *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
            *W(x + 828) = 0x58;
            *B(x + 3) = 0;
            t_call2(c, x, 0x23, f_0886163C, 0x089B4B78u);
        }
    }
    pop20(c, 1);
}

/* Tail of the primitive list: 0x089E8EE8 (t8, 6, 0x12800102, 2, 0, t7), then its 0x10 frame
 * popped. */
SFA_FUNC(089E9340, list_primitive_tail) {
    c->r[6] = 0x12800102u;
    c->r[9] = c->r[15];
    c->r[7] = 2;
    c->r[8] = 0;
    t_call2(c, c->r[24], 6, f_089E8EE8, 0x089E9360u);
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* Tail of malloc (t3 the chunk, v0 its size): the next chunk's in-use bit set, the chunk taken
 * off its bin list, the lock released and its memory returned. */
SFA_FUNC(089F7194, malloc_take_chunk) {
    uint32_t p = c->r[11];
    *W(c->r[29] + 20) = p;
    *W(p + c->r[2] + 4) |= 1;
    uint32_t bk = *W(p + 12), fd = *W(p + 8);
    *W(fd + 12) = bk;
    *W(bk + 8) = fd;
    t_call0(c, f_089F7C10, 0x089F71BCu);
    c->r[2] = *W(c->r[29] + 20) + 8;
    c->r[16] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* Tail of malloc trim (s1 the arena, s2 the amount, s3 the top size): the top chunk's size
 * (s3 - s2) | 1, the arena's total at 0x08AD89A4 less s2, the lock released, 1 returned. */
SFA_FUNC(089F7684, malloc_trim_done) {
    *W(*W(c->r[17] + 8) + 4) = (c->r[19] - c->r[18]) | 1;
    *W(0x08AD89A4u) = *W(0x08AD89A4u) - c->r[18];
    t_call1(c, c->r[16], f_089F7C10, 0x089F76ACu);
    c->r[2] = 1;
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}
