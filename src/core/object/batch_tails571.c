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
void f_08816AE4(Cpu *c); void f_08818634(Cpu *c); void f_0883E530(Cpu *c); void f_0883E7F4(Cpu *c);
void f_0887C4CC(Cpu *c);

/* (m): the memory card save menu by +2, with the deciding player's pad (the 0x08E75BA0 block of
 * 0x08E75910 +53, copied to the stack) and the card checks 0x08816AE4 / 0x08818634 (no card
 * clears the 0x08E75910 +10 flag). 0 picks the set (+5 by 0x0883E7F4, six choices), copies its
 * three 0x354-byte records (0x08A123D8 by +5, from 0x09517E38) to 0x09524AF0, and takes 0x80
 * (sound 0x39, on, +9 1) or 0x100 (+9 1, step 3); 1 asks yes / no (+9): yes saves (on), no
 * goes back (0); a 0x100 back (sound 0x2F, 0); 2 saves (0x0883E530, +1 on, +2 0); 3 is the
 * leave prompt: yes refuses (sound 0x2F, +1 5), no or back returns to 0. A 0x50 frame keeping
 * s0 / s1. */
SFA_FUNC(0883EE34, card_save_menu) {
    c->r[29] -= 0x50;
    uint32_t sp = c->r[29];
    *W(sp + 64) = c->r[17];
    const uint32_t G = 0x08E75910u, recs = 0x09517E38u, set = 0x08A123D8u, sets = 0x09524AF0u;
    c->r[17] = G;
    *W(sp + 60) = c->r[16];
    uint32_t m = ARG(0);
    c->r[16] = m;
    ARG(0) = (uint32_t)S8(G + 53);
    c->r[5] = 0x08E70000u;
    c->r[6] = ARG(0) & 1;
    *W(sp + 68) = c->r[31];
    uint32_t pad = 0x08E75BA0u + (c->r[6] != 0 ? 0 : 0x2C);
    for (int k = 0; k < 11; k++) *W(sp + 16 + 4 * k) = *W(pad + 4 * k);
    c->r[5] = *W(pad + 36); c->r[6] = *W(pad + 28); c->r[7] = *W(pad + 32); ARG(0) = *W(pad + 40);
    c->r[31] = 0x0883EEC8u; f_08816AE4(c);
    c->r[31] = 0x0883EED0u; f_08818634(c);
    if (c->r[2] == 0) { *H(G + 10) = 0; goto out; }
    int32_t st = S8(m + 2);
    ARG(0) = (uint32_t)st;
    c->r[5] = st < 2;
    uint32_t press;
    if (st < 0) { c->r[5] = (uint32_t)st; goto out; }
    if (st == 0) {
        ARG(0) = sp + 0x10;
        c->r[5] = (uint32_t)S8(m + 5);
        c->r[6] = 6;
        c->r[31] = 0x0883EF48u; f_0883E7F4(c);
        c->r[6] = sets;
        c->r[5] = sets;
        *B(m + 5) = (uint8_t)c->r[2];
        c->r[6] = set; c->r[7] = recs;
        c->r[12] = *W(sp + 28);
        for (ARG(0) = 0; (int32_t)ARG(0) < 3; ) {
            int32_t idx = S8(set + (uint32_t)S8(m + 5) * 3 + ARG(0));
            int64_t pr = (int64_t)idx * 0x354;
            c->lo = (uint32_t)pr; c->hi = (uint32_t)((uint64_t)pr >> 32);
            uint32_t src = c->lo + recs, dst = c->r[5];
            for (uint32_t o = 0; o < 0x354; o += 4) *W(dst + o) = *W(src + o);
            c->r[8] = src; c->r[9] = 0x350; c->r[10] = 0; c->r[11] = src + 0x350;
            c->r[2] = *W(src + 0x350); c->r[3] = dst + 0x350;
            ARG(0)++;
            c->r[8] = (int32_t)ARG(0) < 3;
            c->r[5] += 0x354;
        }
        press = c->r[12];
        ARG(0) = press & 0x100;
        if (press & 0x80) {
            ARG(0) = 0; c->r[5] = 0x39; c->r[6] = 0xC0;
            c->r[31] = 0x0883F004u; f_0887C4CC(c);
            ARG(0) = (uint32_t)S8(m + 2) + 1;
            c->r[5] = 1;
            *B(m + 2) = (uint8_t)ARG(0);
            *B(m + 9) = 1;
        } else {
            uint32_t back = ARG(0);
            ARG(0) = 1;
            if (back != 0) { c->r[5] = 3; *B(m + 9) = 1; *B(m + 2) = 3; }
        }
        goto out;
    }
    if (st == 2) {
        ARG(0) = (uint32_t)S8(m + 1);
        *B(m + 2) = 0;
        *B(m + 1) = (uint8_t)(ARG(0) + 1);
        ARG(0) = m; c->r[31] = 0x0883F0A8u; f_0883E530(c);
        goto out;
    }
    if (st > 3) { ARG(0) = st < 4; c->r[5] = st < 3; goto out; }
    /* 1 the save prompt, 3 the leave prompt: yes / no in +9 */
    ARG(0) = sp + 0x10;
    c->r[5] = (uint32_t)S8(m + 9);
    c->r[6] = 1;
    c->r[31] = st == 1 ? 0x0883F03Cu : 0x0883F0BCu; f_0883E7F4(c);
    press = *W(sp + 28);
    ARG(0) = press;
    c->r[5] = press & 0x80;
    *B(m + 9) = (uint8_t)c->r[2];
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S8(m + 9);
        int yes = ARG(0) == 0;
        if (st == 1) {
            if (yes) { ARG(0) = (uint32_t)S8(m + 2) + 1; *B(m + 2) = (uint8_t)ARG(0); }
            else *B(m + 2) = 0;
        } else {
            ARG(0) = 0;
            if (yes) {
                c->r[5] = 0x2F; c->r[6] = 0xC0;
                c->r[31] = 0x0883F0E4u; f_0887C4CC(c);
                ARG(0) = 5;
                *B(m + 1) = 5;
            } else *B(m + 2) = 0;
        }
        goto out;
    }
    ARG(0) = press & 0x100;
    if (st == 1) {
        uint32_t back = ARG(0);
        ARG(0) = 0;
        if (back != 0) {
            c->r[5] = 0x2F; c->r[6] = 0xC0;
            c->r[31] = 0x0883F088u; f_0887C4CC(c);
            *B(m + 2) = 0;
        }
    } else if (ARG(0) != 0) *B(m + 2) = 0;
out:
    c->r[16] = *W(sp + 60);
    c->r[17] = *W(sp + 64);
    c->r[31] = *W(sp + 68);
    c->r[29] += 0x50;
}
