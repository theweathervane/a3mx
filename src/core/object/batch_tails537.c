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
void f_08821AA8(Cpu *c); void f_08876678(Cpu *c); void f_08876744(Cpu *c); void f_0887E14C(Cpu *c);
void f_088D7D9C(Cpu *c); void f_08904C94(Cpu *c); void f_0892D7F4(Cpu *c); void f_0892ECB4(Cpu *c);
void f_0893FFBC(Cpu *c); void f_089576E4(Cpu *c); void f_08957780(Cpu *c); void f_089D2920(Cpu *c);
void f_089E04EC(Cpu *c); void f_089E0540(Cpu *c); void f_089EA1E8(Cpu *c); void f_089EE6FC(Cpu *c);
void f_089F5820(Cpu *c);

/* A call to fn(a0) in a fresh 0x20 frame keeping s0 (= x) at +16 and ra at +20, then the
 * follow-up `then`(x). */
static void keep_x_call2(Cpu *c, void (*fn)(Cpu *), uint32_t back, void (*then)(Cpu *), uint32_t back2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = back; fn(c);
    ARG(0) = c->r[16];
    c->r[31] = back2; then(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
/* A 0x20 frame with ra at +16 around one call. */
static void ra20_call(Cpu *c, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = back; fn(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
/* A 0x10 frame with ra at +0 around one call. */
static void ra10_call(Cpu *c, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[31];
    c->r[31] = back; fn(c);
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (): unless the mode +114 of 0x08E75910 is 0xC, only with 0x09523980's +34 set, on into
 * 0x088D7D9C (0 so far). */
SFA_FUNC(088D7D70, mode_c_or_flag_then) {
    c->r[6] = (uint32_t)S8(0x08E75910u + 114);
    ARG(0) = 0x09523980u;
    c->r[2] = 0;
    c->r[5] = 0xC;
    if (c->r[6] != 0xC) {
        c->r[5] = *B(ARG(0) + 34);
        if (c->r[5] == 0) return;
    }
    f_088D7D9C(c);
}

/* (x): 0x08904C94 (x, x's +88), then 0x08876678 / 0x08876744. */
static void owner_step_then(Cpu *c, void (*then)(Cpu *), uint32_t back, uint32_t back2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = *W(c->r[16] + 88);
    c->r[31] = back; f_08904C94(c);
    ARG(0) = c->r[16];
    c->r[31] = back2; then(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
SFA_FUNC(08904D9C, owner_step_76678) { owner_step_then(c, f_08876678, 0x08904DB4u, 0x08904DBCu); }
SFA_FUNC(08904DCC, owner_step_76744) { owner_step_then(c, f_08876744, 0x08904DE4u, 0x08904DECu); }

/* (x): x's step +7 on, then 0x0887E14C (the 656 flag cleared first in the third). */
static void step_on_then_7e14c(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[31] = back; f_0887E14C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(08911834, step_on_7e14c_a) { step_on_then_7e14c(c, 0x0891184Cu); }
SFA_FUNC(08911C9C, step_on_7e14c_b) { step_on_then_7e14c(c, 0x08911CB4u); }
SFA_FUNC(08922C40, step_on_7e14c_clear656) {
    *B(ARG(0) + 656) = 0;
    step_on_then_7e14c(c, 0x08922C5Cu);
}

/* (x): x's +696 2 when its +192 is set, else 0, then 0x0892D7F4. */
SFA_FUNC(0892D7C4, flag696_then_d7f4) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 192);
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 696) = 0;
    if (c->r[5] != 0) { c->r[5] = 2; *B(ARG(0) + 696) = 2; }
    c->r[31] = 0x0892D7E8u; f_0892D7F4(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (x): 0x0892ECB4, 0x08957780 or 0x089D2920 on x, then the second routine. */
SFA_FUNC(0892EE18, ecb4_then_76678) { keep_x_call2(c, f_0892ECB4, 0x0892EE2Cu, f_08876678, 0x0892EE34u); }
SFA_FUNC(0892EE44, ecb4_then_76744) { keep_x_call2(c, f_0892ECB4, 0x0892EE58u, f_08876744, 0x0892EE60u); }
SFA_FUNC(089572A4, d7780_then_576e4) { keep_x_call2(c, f_08957780, 0x089572B8u, f_089576E4, 0x089572C0u); }
SFA_FUNC(089D1160, d2920_then_21aa8) { keep_x_call2(c, f_089D2920, 0x089D1174u, f_08821AA8, 0x089D117Cu); }

/* (x): x's +139 from the 0x08A6D974 table by its +346, then 0x08876678 / 0x08876744. */
static void kind139_then(Cpu *c, void (*then)(Cpu *), uint32_t back) {
    c->r[29] -= 0x20;
    c->r[6] = 0x08A6D974u;
    c->r[5] = (uint32_t)S8(c->r[6] + S8(ARG(0) + 346));
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 139) = (uint8_t)c->r[5];
    c->r[31] = back; then(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(08933228, kind139_76678) { kind139_then(c, f_08876678, 0x0893324Cu); }
SFA_FUNC(08933258, kind139_76744) { kind139_then(c, f_08876744, 0x0893327Cu); }

/* (x): the step on, the timer +240 0xB4, the +954 flag cleared, then 0x0893FFBC. */
SFA_FUNC(0893FF88, step_on_timer_b4) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1;
    c->r[6] = 0xB4;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *H(ARG(0) + 240) = 0xB4;
    c->r[5] = ARG(0) + 0x3B8;
    *W(c->r[29] + 16) = c->r[31];
    *B(c->r[5] + 2) = 0;
    c->r[31] = 0x0893FFB0u; f_0893FFBC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (x): 0x08876678 / 0x08876744, then x's +108 cleared unless its +5 is set. */
static void then_clear108(Cpu *c, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = back; fn(c);
    ARG(0) = *B(c->r[16] + 5);
    if (ARG(0) == 0) *W(c->r[16] + 108) = 0;
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
SFA_FUNC(089CBC78, run_76678_clear108) { then_clear108(c, f_08876678, 0x089CBC8Cu); }
SFA_FUNC(089CBCA8, run_76744_clear108) { then_clear108(c, f_08876744, 0x089CBCBCu); }

/* (a, n): 0x089E04EC (n, or 1 for 0). */
SFA_FUNC(089E4BC4, e04ec_at_least_1) {
    if (c->r[5] == 0) c->r[5] = 1;
    ARG(0) = c->r[5];
    ra20_call(c, f_089E04EC, 0x089E4BDCu);
}
/* (a, p): 0x089E0540 (p) for a nonzero p. */
SFA_FUNC(089E4BE8, e0540_if_set) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[5];
    if (c->r[5] != 0) { c->r[31] = 0x089E4C00u; f_089E0540(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* Tail: a result v0 not negative is kept at a0's +28 and 0 returned, else returned; s0 and ra
 * restored, the 0x20 frame popped. */
SFA_FUNC(089E72F8, result_to_28) {
    c->r[3] = c->r[2];
    if ((int32_t)c->r[2] >= 0) {
        *W(ARG(0) + 28) = c->r[2];
        c->r[3] = 0;
    }
    c->r[31] = *W(c->r[29] + 20);
    c->r[16] = *W(c->r[29] + 16);
    c->r[2] = c->r[3];
    c->r[29] += 0x20;
}

/* (n): bit n (under 22) of the word at 0x08E69344, else 0. */
SFA_FUNC(089E7F74, list_state_bit) {
    c->r[5] = (int32_t)ARG(0) < 22;
    c->r[3] = 0;
    if (c->r[5] != 0) {
        c->r[2] = 0x08E70000u;
        c->r[6] = *W(0x08E69344u);
        c->r[5] = c->r[6] >> (ARG(0) & 31);
        c->r[3] = c->r[5] & 1;
    }
    c->r[2] = c->r[3];
}

/* (a, b): 0x089EA1E8 (the list context, a, b). */
SFA_FUNC(089E84E4, list_colour_call) {
    c->r[2] = 0x08E70000u;
    c->r[7] = ARG(0);
    ARG(0) = *W(0x08E69348u);
    c->r[6] = c->r[5];
    c->r[5] = c->r[7];
    ra10_call(c, f_089EA1E8, 0x089E8504u);
}

/* (ch): channel ch's (under 8) +28 word of the 0x08E72AE4 table (0x4C each), else 0x80440005. */
SFA_FUNC(089EB0C4, channel_word28) {
    c->r[2] = 0x80440000u;
    c->r[5] = ARG(0) < 8;
    c->r[3] = 0x80440005u;
    if (c->r[5] != 0) {
        c->r[7] = 0x4C;
        int64_t m = (int64_t)(int32_t)ARG(0) * 0x4C;
        c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
        c->r[6] = 0x08E70000u;
        c->r[3] = 0x08E72AE4u;
        c->r[5] = c->lo;
        ARG(0) = c->r[5] + c->r[3];
        c->r[3] = *W(ARG(0) + 28);
    }
    c->r[2] = c->r[3];
}

/* (a, b, d, e, f): 0x089EE6FC (a, b, 0xFF, d, 0, 0, e, f) / (a, b, 0xFF, 0xFF, d, 0, e, f). */
SFA_FUNC(089EDD4C, ee6fc_d) {
    c->r[10] = c->r[7];
    c->r[11] = c->r[8];
    c->r[7] = c->r[6];
    c->r[8] = 0;
    c->r[6] = 0xFF;
    c->r[9] = 0;
    ra10_call(c, f_089EE6FC, 0x089EDD70u);
}
SFA_FUNC(089EDD7C, ee6fc_ff_d) {
    c->r[11] = c->r[8];
    c->r[10] = c->r[7];
    c->r[8] = c->r[6];
    c->r[7] = 0xFF;
    c->r[6] = 0xFF;
    c->r[9] = 0;
    ra10_call(c, f_089EE6FC, 0x089EDDA0u);
}

/* (r, a, b): 0x089F5820 (r's +84, r, a, b). */
SFA_FUNC(089F57F8, f5820_with_84) {
    c->r[29] -= 0x20;
    c->r[7] = c->r[6];
    c->r[6] = c->r[5];
    c->r[5] = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = *W(c->r[5] + 84);
    c->r[31] = 0x089F5814u; f_089F5820(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
