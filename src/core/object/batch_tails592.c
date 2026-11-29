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
void f_08837690(Cpu *c); void f_0883F160(Cpu *c); void f_0886E3CC(Cpu *c); void f_08912AF8(Cpu *c);
void f_08941964(Cpu *c);

void rt_call_indirect(Cpu *c, uint32_t addr);

/* (f12): a GE 0xD0 command with the float's high 24 bits on the list context's end. */
SFA_FUNC(089E89C0, list_cmd_d0_float) {
    c->r[9] = 0x08E70000u;
    uint32_t ctx = *W(0x08E69348u);
    c->r[6] = ctx;
    c->r[3] = c->f[12];
    c->r[8] = 0xD0000000u;
    uint32_t p = *W(ctx + 8);
    c->r[5] = p;
    c->r[7] = c->r[3] >> 8;
    ARG(0) = c->r[7] | c->r[8];
    c->r[2] = p + 4;
    *W(p) = ARG(0);
    *W(ctx + 8) = c->r[2];
}

/* (light, f12): a light's GE command 0x2C + light with the float (after a 0xFF000000 word). */
SFA_FUNC(089E8DB4, list_light_float) {
    c->r[12] = 0x08E70000u;
    uint32_t ctx = *W(0x08E69348u);
    c->r[9] = ctx;
    c->r[5] = c->f[12];
    c->r[7] = ARG(0) + 0x2C;
    uint32_t p = *W(ctx + 8);
    c->r[10] = p;
    c->r[2] = c->r[7] << 24;
    c->r[6] = c->r[5] >> 8;
    c->r[7] = p + 4;
    c->r[11] = 0xFF000000u;
    c->r[8] = c->r[2] | c->r[6];
    c->r[3] = c->r[7] + 4;
    *W(p) = c->r[11];
    *W(ctx + 8) = c->r[3];
    *W(c->r[7]) = c->r[8];
}

/* (light, f12, f13, f14): a light's three GE words 0x7B / 0x7C / 0x7D + 3 * light with the
 * floats' high 24 bits. */
SFA_FUNC(089E8670, list_light_vector) {
    c->r[3] = 0x08E70000u;
    uint32_t ctx = *W(0x08E69348u);
    c->r[11] = ctx;
    uint32_t n = ARG(0);
    c->r[2] = n << 1;
    c->r[8] = c->f[12];
    uint32_t p = *W(ctx + 8);
    c->r[14] = p;
    c->r[5] = c->f[13];
    c->r[7] = c->f[14];
    c->r[25] = c->r[2] + n;                      /* 3 * light */
    ARG(0) = c->r[25] + 0x7B;
    c->r[9] = c->r[25] + 0x7D;
    c->r[15] = c->r[25] + 0x7C;
    c->r[6] = ARG(0) << 24;
    c->r[10] = c->r[8] >> 8;
    c->r[2] = c->r[9] << 24;
    c->r[12] = c->r[15] << 24;
    c->r[9] = p + 4;
    c->r[13] = c->r[5] >> 8;
    c->r[8] = c->r[7] >> 8;
    c->r[24] = c->r[6] | c->r[10];
    ARG(0) = c->r[9] + 8;
    c->r[10] = c->r[12] | c->r[13];
    c->r[6] = c->r[2] | c->r[8];
    *W(p) = c->r[24];
    *W(ctx + 8) = ARG(0);
    *W(c->r[9]) = c->r[10];
    *W(c->r[9] + 4) = c->r[6];
}

/* The current mode's (0x08E75910 +10) screen handler from the 0x08A12420 table on the screen
 * block 0x08B01FB8, then 0x08837690; 0x0883F160 pops the frame. */
SFA_FUNC(0883F124, mode_screen_handler) {
    c->r[29] -= 0x20;
    uint32_t mode = *H(0x08E75910u + 10);
    c->r[5] = *W(0x08A12420u + (mode << 2));
    ARG(0) = 0x08B00000u;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = 0x08B01FB8u;
    c->r[31] = 0x0883F158u; rt_call_indirect(c, c->r[5]);
    c->r[31] = 0x0883F160u; f_08837690(c);
    f_0883F160(c);
}

/* (x): a throw's hold step: the 2P side runs 0x08912AF8; else with +77 1 both x and the
 * partner (+92) take the 0x0886E3CC (9, 12) push, then the hold's handler from the
 * 0x08A5AF48 table by +834. A 0x20 frame keeping s0 / s1. */
SFA_FUNC(089128E8, throw_hold_step) {
    c->r[29] -= 0x20;
    uint32_t sp = c->r[29];
    *W(sp + 20) = c->r[17];
    uint32_t x = ARG(0);
    c->r[17] = *W(x + 92);
    c->r[5] = (uint32_t)S8(x + 373);
    *W(sp + 16) = c->r[16];
    *W(sp + 24) = c->r[31];
    c->r[16] = x;
    if (c->r[5] != 0) { ARG(0) = x; c->r[31] = 0x0891296Cu; f_08912AF8(c); goto out; }
    ARG(0) = (uint32_t)S8(x + 77);
    c->r[5] = 1;
    int push = ARG(0) == c->r[5];
    ARG(0) = x + 0x334;
    if (push) {
        ARG(0) = x; c->r[5] = 9; c->r[6] = 0xC;
        c->r[31] = 0x08912928u; f_0886E3CC(c);
        ARG(0) = c->r[17]; c->r[5] = 9; c->r[6] = 0xC;
        c->r[31] = 0x08912938u; f_0886E3CC(c);
        ARG(0) = x + 0x334;
    }
    ARG(0) = (uint32_t)S16(ARG(0) + 14);
    c->r[5] = 0x08A60000u;
    c->r[5] = *W(0x08A5AF48u + (ARG(0) << 2));
    ARG(0) = x;
    c->r[31] = 0x0891295Cu; rt_call_indirect(c, c->r[5]);
out:
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[31] = *W(sp + 24);
    c->r[29] += 0x20;
}

/* (x): a helper follows its owner (+88): while the owner is in its (1, 0, 8) step the
 * helper's step +5 handler from the 0x08A746D0 table runs; otherwise the helper ends (+4 2,
 * +5..+7 0, 0x08941964). */
SFA_FUNC(08941768, helper_follow_owner) {
    c->r[29] -= 0x20;
    uint32_t x = ARG(0);
    uint32_t o = *W(x + 88);
    c->r[5] = o;
    c->r[7] = *B(o + 4);
    c->r[6] = 1;
    *W(c->r[29] + 16) = c->r[31];
    int follow = 0;
    if (c->r[7] == c->r[6] && (c->r[6] = *B(o + 5)) == 0) {
        c->r[5] = *B(o + 6);
        c->r[6] = 8;
        follow = c->r[5] == c->r[6];
    }
    c->r[5] = 2;
    if (follow) {
        c->r[5] = *B(x + 5);
        c->r[6] = 0x08A746D0u;
        c->r[5] = *W(0x08A746D0u + (c->r[5] << 2));
        c->r[31] = 0x089417C0u; rt_call_indirect(c, c->r[5]);
    } else {
        *B(x + 4) = 2;
        *B(x + 5) = 0;
        *B(x + 6) = 0;
        *B(x + 7) = 0;
        c->r[31] = 0x089417E0u; f_08941964(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (state): the C library's exit: the exit handler blocks (+328, each a count at +4 and the
 * handlers from +8) called last first, then the state's +60 cleanup with the state; a null
 * state is the library's own 0x08AD84DC. A 0x30 frame keeping s0..s3. */
SFA_FUNC(089F30A0, libc_run_exit_handlers) {
    c->r[29] -= 0x30;
    uint32_t sp = c->r[29];
    *W(sp + 16) = c->r[16];
    *W(sp + 20) = c->r[17];
    *W(sp + 24) = c->r[18];
    *W(sp + 28) = c->r[19];
    *W(sp + 32) = c->r[31];
    c->r[16] = ARG(0);
    if (ARG(0) == 0) { ARG(0) = 0x08AE0000u; c->r[16] = *W(0x08AD84DCu); }
    uint32_t st = c->r[16];
    for (c->r[19] = *W(st + 328); c->r[19] != 0; c->r[19] = *W(c->r[19])) {
        c->r[18] = *W(c->r[19] + 4);
        c->r[18]--;
        c->r[17] = c->r[18] << 2;
        if ((int32_t)c->r[18] < 0) continue;
        c->r[17] += c->r[19];
        do {
            ARG(0) = *W(c->r[17] + 8);
            c->r[31] = 0x089F30F4u; rt_call_indirect(c, ARG(0));
            c->r[18]--;
            c->r[17] -= 4;
        } while ((int32_t)c->r[18] >= 0);
    }
    ARG(0) = *W(st + 60);
    c->r[5] = ARG(0);
    if (ARG(0) != 0) { ARG(0) = st; c->r[31] = 0x089F3120u; rt_call_indirect(c, c->r[5]); }
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[18] = *W(sp + 24);
    c->r[19] = *W(sp + 28);
    c->r[31] = *W(sp + 32);
    c->r[29] += 0x30;
}
