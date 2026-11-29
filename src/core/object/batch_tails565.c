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
void f_0880A6CC(Cpu *c); void f_0880A7B0(Cpu *c); void f_0883CABC(Cpu *c); void f_0883CBBC(Cpu *c);
void f_0883CF0C(Cpu *c); void f_0883D0D8(Cpu *c); void f_0887C4CC(Cpu *c); void f_089F34A4(Cpu *c);
void f_089F34D8(Cpu *c); void f_089F351C(Cpu *c);

/* (round): the continue / quit prompt in 0x0951CE28 (+0 the state, +2 the page, +16 the
 * argument, +28 / +29 the choices), read with the deciding player's pad (+53 bit 1: the
 * 0x08E75BA0 block's +12, else +56). State 0 sets up (0x0883CF0C) and picks the page or state
 * 2 by +28 / +29; state 1 runs page 0 / 1 / 2 (0x0883CABC / 0x0883CBBC / 0x0883D0D8) or moves
 * to state 2; state 2 draws the prompt (with or without its second line) and takes the
 * answer: 0x8080 goes on (sound 0x39, next state), 0x100 confirms (sound 0x2F) to state 1 on
 * the page +28 / +29 / the 0x08E75910 +118 flag choose. 0 while it runs, 1 past state 2. A 0x30
 * frame keeping s0 / s1. */
SFA_FUNC(0883C880, continue_prompt) {
    c->r[29] -= 0x30;
    uint32_t sp = c->r[29];
    *W(sp + 32) = c->r[16];
    const uint32_t M = 0x0951CE28u, pads = 0x08E75BA0u;
    c->r[16] = M;
    c->r[6] = (uint32_t)S8(ARG(0) + 53) & 1;
    *W(sp + 36) = c->r[17];
    ARG(0) = *W(M + 16);
    *W(sp + 40) = c->r[31];
    uint32_t state = *H(M);
    c->r[5] = state;
    uint32_t pad = (c->r[6] != 0 ? *W(pads + 12) : *W(pads + 56)) & 0xFFFF;
    c->r[17] = pad;
    c->r[2] = 1;
    if (state == 0) {
        ARG(0) = 1;
        *H(M) = 1;
        c->r[31] = 0x0883C8DCu; f_0883CF0C(c);
        ARG(0) = (uint32_t)S8(M + 29);
        if (ARG(0) != 0) {
            c->r[5] = (uint32_t)S8(M + 28);
            ARG(0) = 2;
            if (c->r[5] == 0) *H(M) = 2;
            else *H(M + 2) = 2;
        }
        goto ok;
    }
    if (state == 1) {
        c->r[6] = *H(M + 2);
        c->r[5] = ARG(0);
        if (c->r[6] == 0) { ARG(0) = M; c->r[31] = 0x0883C938u; f_0883CABC(c); goto ok; }
        c->r[7] = 2;
        if (c->r[6] == 1) { ARG(0) = M; c->r[31] = 0x0883C954u; f_0883CBBC(c); goto ok; }
        if (c->r[6] == 2) { ARG(0) = M; c->r[31] = 0x0883C970u; f_0883D0D8(c); goto ok; }
        c->r[5] = state;
        ARG(0) = state + 1;
        *H(M) = (uint16_t)ARG(0);
        goto ok;
    }
    ARG(0) = 2;
    if (state != 2) goto out;
    if (S8(M + 29) == 0) {
        ARG(0) = 0x089FE5C0u; c->r[5] = 0; c->r[6] = 0x7C; c->r[7] = 0xD0; c->r[8] = 0xB;
        c->r[31] = 0x0883C9B0u; f_0880A6CC(c);
        ARG(0) = 3; c->r[5] = 0x7C; c->r[6] = 0xCC;
        c->r[31] = 0x0883C9C0u; f_0880A7B0(c);
        ARG(0) = 0; c->r[5] = 0xBC; c->r[6] = 0xCC;
        c->r[31] = 0x0883C9D0u; f_0880A7B0(c);
    } else {
        ARG(0) = 0x089FE5D4u; c->r[5] = 0; c->r[6] = 0x7C; c->r[7] = 0xD0; c->r[8] = 0xB;
        c->r[31] = 0x0883C9F4u; f_0880A6CC(c);
        ARG(0) = 3; c->r[5] = 0xB0; c->r[6] = 0xCC;
        c->r[31] = 0x0883CA04u; f_0880A7B0(c);
    }
    if (pad & 0x8080) {
        ARG(0) = 0; c->r[5] = 0x39; c->r[6] = 0xC0;
        c->r[31] = 0x0883CA20u; f_0887C4CC(c);
        ARG(0) = (uint32_t)*H(M) + 1;
        *H(M) = (uint16_t)ARG(0);
        goto ok;
    }
    ARG(0) = 0;
    if (!(pad & 0x100)) goto ok;
    c->r[5] = 0x2F; c->r[6] = 0xC0;
    c->r[31] = 0x0883CA44u; f_0887C4CC(c);
    c->r[5] = (uint32_t)S8(M + 29);
    ARG(0) = (uint32_t)S8(M + 28);
    if (c->r[5] != 0) {
        uint32_t pick = ARG(0);
        ARG(0) = 1;
        if (pick != 0) { c->r[5] = 2; *H(M) = 1; *H(M + 2) = 2; }
    } else {
        c->r[5] = ARG(0);
        ARG(0) = 1;
        *H(M) = 1;
        if (c->r[5] != 0) { ARG(0) = 2; *H(M + 2) = 2; }
        else {
            c->r[5] = (uint32_t)S8(0x08E75910u + 118);
            *H(M + 2) = c->r[5] != 0 ? 1 : 0;
        }
    }
ok:
    c->r[2] = 0;
out:
    c->r[16] = *W(sp + 32);
    c->r[17] = *W(sp + 36);
    c->r[31] = *W(sp + 40);
    c->r[29] += 0x30;
}

/* (state, category, name): a locale set (2 the full set, 0 the main category). No name asks:
 * the current name 0x08AD8A04 for the full set, else "C" (0x08A02D50). The names taken are the
 * 0x08A02D50 / 0x08A02D4C pair, and for the full set also 0x08A02D54 / 0x08A02D5C / 0x08A02D64
 * (anything else returns 0). Setting keeps the old name at 0x08AD8A0C, copies the new one in
 * (0x089F34D8) and sets the character width 0x08AD89D0 (1 for the main category; for the full
 * set 8 on the 0x08A02D54 group's own name, else 1 or 2 by the name's length 0x089F351C). The
 * state keeps the category (+48) and name (+52); the full set returns the old name, else "C".
 * A 0x30 frame keeping s0..s5. */
SFA_FUNC(089F7938, locale_set) {
    c->r[29] -= 0x30;
    uint32_t sp = c->r[29];
    *W(sp + 20) = c->r[17];
    *W(sp + 24) = c->r[18];
    *W(sp + 28) = c->r[19];
    c->r[19] = 2;
    uint32_t st = ARG(0), cat = c->r[5], name = c->r[6];
    c->r[18] = st; c->r[17] = cat;
    *W(sp + 16) = c->r[16];
    *W(sp + 32) = c->r[20];
    *W(sp + 36) = c->r[21];
    *W(sp + 40) = c->r[31];
    c->r[16] = name;
    const uint32_t cur = 0x08AD8A04u, old = 0x08AD8A0Cu, width = 0x08AD89D0u;
    if (name == 0) {
        c->r[2] = cat != 2 ? 0x08A02D50u : cur;
        goto out;
    }
    c->r[21] = 0x08A02D50u;
    if (cat != 2) {
        ARG(0) = name; c->r[5] = c->r[21]; c->r[31] = 0x089F7984u; f_089F34A4(c);
        c->r[5] = 0x08A00000u;
        if (c->r[2] != 0) {
            ARG(0) = name; c->r[5] = 0x08A02D4Cu; c->r[31] = 0x089F7998u; f_089F34A4(c);
            if (c->r[2] != 0) { c->r[2] = 0; goto out; }
        }
        ARG(0) = 0x08AE0000u;
        if (cat == 0) {
            c->r[20] = cur;
            ARG(0) = old; c->r[5] = cur; c->r[31] = 0x089F79BCu; f_089F34D8(c);
            ARG(0) = cur; c->r[5] = name; c->r[31] = 0x089F79C8u; f_089F34D8(c);
            ARG(0) = 1;
            c->r[5] = 0x08AE0000u;
            *W(width) = 1;
        }
    } else {
        ARG(0) = name; c->r[5] = c->r[21]; c->r[31] = 0x089F79E4u; f_089F34A4(c);
        c->r[20] = 0x08A02D54u;
        int known = c->r[2] == 0;
        if (!known) {
            c->r[5] = 0x08A02D4Cu; ARG(0) = name; c->r[31] = 0x089F7A00u; f_089F34A4(c);
            ARG(0) = name;
            known = c->r[2] == 0;
        }
        if (!known) {
            static const uint32_t more[4] = { 0x08A02D50u, 0x08A02D54u, 0x08A02D5Cu, 0x08A02D64u };
            static const uint32_t ra[4] = { 0x089F7A10u, 0x089F7A24u, 0x089F7A3Cu, 0x089F7A54u };
            for (int k = 0; k < 4 && !known; k++) {
                ARG(0) = name; c->r[5] = more[k]; c->r[31] = ra[k]; f_089F34A4(c);
                if (k < 3) c->r[21] = c->r[20];
                known = c->r[2] == 0;
            }
            if (!known) { c->r[2] = 0; goto out; }
        }
        c->r[21] = c->r[20];
        c->r[20] = cur;
        ARG(0) = old; c->r[5] = cur; c->r[31] = 0x089F7A78u; f_089F34D8(c);
        ARG(0) = cur; c->r[5] = name; c->r[31] = 0x089F7A84u; f_089F34D8(c);
        c->r[20] = 8;
        ARG(0) = name; c->r[5] = c->r[21]; c->r[31] = 0x089F7A94u; f_089F34A4(c);
        if (c->r[2] != 0) {
            c->r[20] = 1;
            ARG(0) = name; c->r[31] = 0x089F7AD4u; f_089F351C(c);
            ARG(0) = c->r[2] < 2;
            if (ARG(0) == 0) c->r[20] = c->r[19];
        }
        ARG(0) = 0x08AE0000u;
        *W(width) = c->r[20];
    }
    *W(st + 48) = cat;
    *W(st + 52) = name;
    c->r[2] = cat != 2 ? 0x08A02D50u : old;
out:
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[18] = *W(sp + 24);
    c->r[19] = *W(sp + 28);
    c->r[20] = *W(sp + 32);
    c->r[21] = *W(sp + 36);
    c->r[31] = *W(sp + 40);
    c->r[29] += 0x30;
}
