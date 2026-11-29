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
void f_088054F0(Cpu *c); void f_08818BA4(Cpu *c); void f_088E69CC(Cpu *c); void f_088E7380(Cpu *c);
void f_088E7BD4(Cpu *c); void f_088E8098(Cpu *c); void f_089E32CC(Cpu *c); void f_089E3E00(Cpu *c);
void f_089E724C(Cpu *c); void f_089E7258(Cpu *c); void f_089E7750(Cpu *c); void f_089E775C(Cpu *c);

/* (state): a load step: 0x08818BA4's answer 1 runs the loader 0x089E3E00 and waits for it
 * (0x088054F0 / 0x089E32CC), -1 goes straight on; then +4 the next screen (0x49, or 0x4A with
 * +8 clear), +2 8 and +9 -1. Other answers do nothing. A 0x20 frame keeping s0 / s1. */
SFA_FUNC(08817FEC, load_step_screen) {
    c->r[29] -= 0x20;
    uint32_t sp = c->r[29];
    *W(sp + 16) = c->r[16];
    *W(sp + 20) = c->r[17];
    *W(sp + 24) = c->r[31];
    uint32_t s = ARG(0);
    c->r[16] = s;
    c->r[31] = 0x08818004u; f_08818BA4(c);
    int32_t r = (int32_t)c->r[2];
    ARG(0) = (uint32_t)r;
    c->r[5] = 1;
    if (r >= 0) {
        if (r != 1) goto out;
        c->r[31] = 0x08818038u; f_089E3E00(c);
        c->r[17] = 0xFFFFFFFFu;
        do {
            ARG(0) = 1; c->r[31] = 0x08818044u; f_088054F0(c);
            c->r[31] = 0x0881804Cu; f_089E32CC(c);
        } while (c->r[2] == c->r[17]);
    } else {
        ARG(0) = r < -1;
        if (ARG(0) != 0) goto out;
    }
    ARG(0) = S8(s + 8) != 0 ? 0x49 : 0x4A;
    *B(s + 4) = (uint8_t)ARG(0);
    ARG(0) = 8;
    c->r[5] = 0xFFFFFFFFu;
    *B(s + 2) = 8;
    *B(s + 9) = 0xFF;
out:
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[31] = *W(sp + 24);
    c->r[29] += 0x20;
}

/* (s): the ending at state 9 (+0): by the scene +43 (4 / 5 against the rest) either the
 * closing pair 0x088E8098 / 0x088E7BD4 (from +2 2 with the +4 timer run out) or the scene
 * pair 0x088E69CC (clearing 0x08A3F256) / 0x088E7380. */
SFA_FUNC(088E5B78, ending_state_9) {
    c->r[29] -= 0x20;
    uint32_t s = ARG(0);
    c->r[5] = *H(s);
    c->r[6] = 9;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 9) {
        c->r[5] = *H(s + 2);
        c->r[6] = *B(s + 43);
        c->r[7] = (int32_t)c->r[5] < 2;
        int scene = c->r[7] != 0;
        c->r[5] = 4;
        if (!scene) {
            c->r[7] = (uint32_t)S16(s + 4);
            scene = (int32_t)c->r[7] > 0;
        }
        int pair = c->r[6] == 4 || c->r[6] == 5;
        c->r[5] = 5;
        if (!scene) {
            if (pair) { c->r[31] = 0x088E5BC8u; f_088E8098(c); }
            else { c->r[31] = 0x088E5BDCu; f_088E7BD4(c); }
        } else if (pair) {
            c->r[31] = 0x088E5C00u; f_088E69CC(c);
            ARG(0) = 0x08A40000u;
            *H(0x08A3F256u) = 0;
        } else { c->r[31] = 0x088E5C1Cu; f_088E7380(c); }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (addr): a display-list call (GE 0x10 base and 0x0A call, with the 0x0C / 0xE1 words kept
 * in a1 / t2 for the tail): queued on the list state 0x08E69300's context (+72, its end +8),
 * or with the state's +16 mode 1 handed to 0x089E7258. A 0x10 frame its tails pop. */
SFA_FUNC(089E71C8, list_call_list) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[31];
    uint32_t a = ARG(0);
    const uint32_t st = 0x08E69300u;
    c->r[7] = 0x00FFFFFFu;
    c->r[9] = st;
    c->r[10] = a >> 24;
    c->r[11] = *W(st + 16);
    c->r[2] = a & 0x00FFFFFFu;
    c->r[25] = a >> 16;
    c->r[3] = 0x0A000000u;
    c->r[24] = c->r[25] & 0xFFF;
    c->r[15] = 0x0E110000u;
    c->r[14] = (c->r[10] & 0xF) << 16;
    c->r[12] = a & 0xFFFF;
    c->r[13] = 0x0C000000u;
    c->r[6] = c->r[2] | c->r[3];
    c->r[2] = 1;
    c->r[8] = c->r[14] | 0x10000000u;
    c->r[10] = c->r[24] | c->r[15];
    c->r[5] = c->r[12] | c->r[13];
    if (c->r[11] == c->r[2]) { f_089E7258(c); return; }
    uint32_t ctx = *W(st + 72);
    c->r[13] = ctx;
    uint32_t p = *W(ctx + 8);
    c->r[5] = p;
    c->r[12] = p + 4;
    c->r[2] = c->r[12] + 4;
    *W(p) = c->r[8];
    *W(ctx + 8) = c->r[2];
    *W(c->r[12]) = c->r[6];
    c->r[3] = 0;
    c->r[31] = *W(c->r[29]);
    f_089E724C(c);
}

/* (): a display-list return: the context's call depth (+116) drops and the saved return slot
 * (+120 by depth) is patched to jump back to the list end (base 0x10 and 0x09 jump); with no
 * call open v0 gets 0x80000025. The state's +12 picks the tail (0x089E775C when clear). A 0x10
 * frame its tails pop. */
SFA_FUNC(089E76D0, list_return) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[31];
    const uint32_t st = 0x08E69300u;
    c->r[8] = st;
    uint32_t ctx = *W(st + 72);
    ARG(0) = ctx;
    c->r[2] = 0x80000000u;
    c->r[3] = *W(ctx + 116);
    c->r[6] = 0x00FFFFFFu;
    c->r[5] = 0x80000025u;
    c->r[2] = c->r[3] - 1;
    c->r[7] = c->r[2] << 2;
    c->r[3] = c->r[7] + ctx;
    if ((int32_t)c->r[2] >= 0) {
        c->r[5] = *W(ctx + 8);
        c->r[9] = *W(c->r[3] + 120);
        c->r[14] = 0x10000000u;
        c->r[24] = c->r[5] >> 24;
        c->r[15] = c->r[24] & 0xF;
        c->r[11] = c->r[5] & c->r[6];
        c->r[13] = c->r[15] << 16;
        c->r[12] = 0x09000000u;
        c->r[7] = c->r[13] | c->r[14];
        c->r[10] = c->r[11] | c->r[12];
        *W(ctx + 116) = c->r[2];
        *W(c->r[9] + 4) = c->r[10];
        *W(c->r[9]) = c->r[7];
        c->r[6] = *W(st + 12);
        if (c->r[6] == 0) { f_089E775C(c); return; }
        c->r[5] = 0;
    }
    c->r[31] = *W(c->r[29]);
    f_089E7750(c);
}
