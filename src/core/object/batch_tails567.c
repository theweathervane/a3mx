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
void f_0880A39C(Cpu *c); void f_08814574(Cpu *c); void f_08817834(Cpu *c); void f_08821FEC(Cpu *c);
void f_0882222C(Cpu *c); void f_08822934(Cpu *c); void f_08823304(Cpu *c); void f_08827910(Cpu *c);
void f_0883C730(Cpu *c); void f_0883C880(Cpu *c); void f_0887C4CC(Cpu *c); void f_088CD490(Cpu *c);
void f_088CD7E4(Cpu *c); void f_089E0B64(Cpu *c); void f_089F7938(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}
static void frame_x_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
static void call_x(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (category, name): the locale set (0x089F7938) on the library's own state 0x08AD84DC. */
SFA_FUNC(089F7B8C, setlocale_global) {
    c->r[29] -= 0x20;
    c->r[6] = c->r[5];
    c->r[5] = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = *W(0x08AD84DCu);
    c->r[31] = 0x089F7BA8u; f_089F7938(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (s, round): the continue prompt (0x0883C880); once it is done the scene steps on (+6, +8 0,
 * +18 1). */
SFA_FUNC(0883AD64, scene_continue_step) {
    uint32_t s = frame_x_in(c);
    call_x(c, s, f_0883C880, 0x0883AD78u);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)*H(s + 6) + 1;
        *H(s + 8) = 0;
        c->r[5] = 1;
        *H(s + 6) = (uint16_t)ARG(0);
        *H(s + 18) = 1;
    }
    frame_x_out(c);
}

/* (s, round): the first pass (+10 0) clears the 0x092E88A0 +123 flag and opens the prompt
 * screen 0x0883C730 (0); then the continue prompt runs and, once done, the scene goes to step
 * 4 (+8 / +10 0) from black (0x089E0B64). */
SFA_FUNC(0883C28C, scene_prompt_open) {
    c->r[6] = *H(ARG(0) + 10);
    uint32_t s = frame_x_in(c);
    ARG(0) = c->r[5];
    if (c->r[6] == 0) {
        *B(0x092E88A0u + 123) = 0;
        ARG(0) = 0; c->r[31] = 0x0883C2BCu; f_0883C730(c);
        ARG(0) = (uint32_t)*H(s + 10) + 1;
        *H(s + 10) = (uint16_t)ARG(0);
    } else {
        call_x(c, s, f_0883C880, 0x0883C2D8u);
        ARG(0) = 4;
        if (c->r[2] != 0) {
            *H(s + 6) = 4;
            *H(s + 8) = 0;
            *H(s + 10) = 0;
            ARG(0) = 0xFF000000u; c->r[5] = 0xFF000000u; c->r[6] = 0xFF000000u;
            c->r[31] = 0x0883C2FCu; f_089E0B64(c);
        }
    }
    frame_x_out(c);
}

/* (s, round): the game-over prompt: 0x08817834 (1, 0), the 0x092E88A0 +123 flag cleared, the
 * prompt screen 0x0883C730 (2), the continue prompt, and the scene's +4 on. A 0x20 frame
 * keeping s0 / s1. */
SFA_FUNC(088CC270, game_over_prompt) {
    c->r[29] -= 0x20;
    uint32_t sp = c->r[29];
    *W(sp + 20) = c->r[17];
    uint32_t s = ARG(0), round = c->r[5];
    c->r[17] = s;
    *W(sp + 16) = c->r[16];
    c->r[16] = round;
    *W(sp + 24) = c->r[31];
    ARG(0) = 1; c->r[5] = 0; c->r[31] = 0x088CC294u; f_08817834(c);
    *B(0x092E88A0u + 123) = 0;
    ARG(0) = 2; c->r[31] = 0x088CC2A8u; f_0883C730(c);
    ARG(0) = s; c->r[5] = round; c->r[31] = 0x088CC2B4u; f_0883C880(c);
    ARG(0) = (uint32_t)*H(s + 4) + 1;
    *H(s + 4) = (uint16_t)ARG(0);
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[31] = *W(sp + 24);
    c->r[29] += 0x20;
}

/* (s, round): unless +93, the continue prompt; once done the screen goes from black and the
 * round closes (0x0880A39C, 0x08821FEC, 0x08823304, 0x08814574, then 0x08827910). A 0x20
 * frame keeping s0 / s1. */
SFA_FUNC(088CC2D4, game_over_close) {
    c->r[29] -= 0x20;
    uint32_t sp = c->r[29];
    uint32_t s = ARG(0), round = c->r[5];
    c->r[6] = (uint32_t)S8(s + 93);
    *W(sp + 20) = c->r[17];
    c->r[17] = s;
    *W(sp + 16) = c->r[16];
    *W(sp + 24) = c->r[31];
    c->r[16] = round;
    if (c->r[6] == 0) {
        ARG(0) = s; c->r[5] = round; c->r[31] = 0x088CC300u; f_0883C880(c);
        ARG(0) = 0xFF000000u;
        if (c->r[2] != 0) {
            c->r[5] = 0xFF000000u; c->r[6] = 0xFF000000u;
            c->r[31] = 0x088CC314u; f_089E0B64(c);
            c->r[31] = 0x088CC31Cu; f_0880A39C(c);
            c->r[31] = 0x088CC324u; f_08821FEC(c);
            c->r[31] = 0x088CC32Cu; f_08823304(c);
            c->r[31] = 0x088CC334u; f_08814574(c);
            ARG(0) = s; c->r[5] = round; c->r[31] = 0x088CC340u; f_08827910(c);
        }
    }
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[31] = *W(sp + 24);
    c->r[29] += 0x20;
}

/* (m): the gallery's page select by +1. 0 reads both pads (0x088CD490): a 0x80 press opens the
 * entry +7 + 2 * +8 when its record (0x09519588, 0x354 each) is unlocked (sound 0x39, +1 on),
 * else refuses (sound 0x2F, +1 0); a 0x100 press backs out (sound 0x2F, the 0x08E75910 +4
 * cleared). 1 opens the page (+2: the 0x092E88A0 flag cleared, 0x08E75910 +124 1, screen
 * 0x0883C730 (0x80 + entry)), then runs the continue prompt until done (0x08822934, 0x08823304,
 * 0x0882222C, from black, +124 0), else 0x088CD7E4 closes it (+1 / +2 0). A 0x20 frame keeping
 * s0 / s1. */
SFA_FUNC(088CCA6C, gallery_page_select) {
    c->r[29] -= 0x20;
    uint32_t sp = c->r[29];
    *W(sp + 16) = c->r[16];
    uint32_t m = ARG(0);
    c->r[16] = m;
    int32_t st = S8(m + 1);
    ARG(0) = (uint32_t)st;
    *W(sp + 20) = c->r[17];
    *W(sp + 24) = c->r[31];
    c->r[5] = (uint32_t)st;
    const uint32_t pads = 0x08E75BA0u, G = 0x08E75910u;
    if (st == 0) {
        c->r[17] = pads;
        ARG(0) = pads; c->r[5] = m; c->r[31] = 0x088CCAA0u; f_088CD490(c);
        ARG(0) = pads + 0x2C; c->r[5] = m; c->r[31] = 0x088CCAACu; f_088CD490(c);
        uint32_t press = *W(pads + 12) | *W(pads + 56);
        c->r[5] = press & 0x80;
        ARG(0) = press & 0x100;
        if (c->r[5] != 0) {
            int32_t k = S8(m + 7) + (S8(m + 8) << 1);
            int64_t pr = (int64_t)k * 0x354;
            c->lo = (uint32_t)pr; c->hi = (uint32_t)((uint64_t)pr >> 32);
            c->r[5] = c->lo;
            ARG(0) = (uint32_t)S8(c->lo + 0x09519588u);
            if (ARG(0) != 0) {
                c->r[5] = (uint32_t)S8(m + 1) + 1;
                ARG(0) = 0;
                *B(m + 1) = (uint8_t)c->r[5];
                c->r[5] = 0x39; c->r[6] = 0xC0;
                c->r[31] = 0x088CCB14u; f_0887C4CC(c);
            } else {
                *B(m + 1) = 0;
                ARG(0) = 0; c->r[5] = 0x2F; c->r[6] = 0xC0;
                c->r[31] = 0x088CCB2Cu; f_0887C4CC(c);
            }
        } else {
            uint32_t back = ARG(0);
            ARG(0) = 0;
            if (back != 0) {
                c->r[5] = 0x2F; c->r[6] = 0xC0;
                c->r[31] = 0x088CCB48u; f_0887C4CC(c);
                ARG(0) = G;
                *H(G + 4) = 0;
                *B(m + 1) = 0;
            }
        }
        goto out;
    }
    ARG(0) = 1;
    if (st != 1) goto out;
    c->r[5] = (uint32_t)S8(m + 2);
    if (c->r[5] == 0) {
        *B(m + 2) = 1;
        *B(0x092E88A0u + 123) = 0;
        c->r[5] = 1;
        *B(G + 124) = 1;
        c->r[5] = (uint32_t)S8(m + 7);
        ARG(0) = c->r[5] + ((uint32_t)S8(m + 8) << 1) + 0x80;
        c->r[31] = 0x088CCBB0u; f_0883C730(c);
        goto out;
    }
    c->r[17] = 0x08E70000u;
    if (c->r[5] == 1) {
        c->r[17] = G;
        ARG(0) = G; c->r[5] = 0x092E1228u;
        c->r[31] = 0x088CCBD4u; f_0883C880(c);
        if (c->r[2] != 0) {
            ARG(0) = (uint32_t)S8(m + 2) + 1;
            *B(m + 2) = (uint8_t)ARG(0);
            c->r[31] = 0x088CCBECu; f_08822934(c);
            c->r[31] = 0x088CCBF4u; f_08823304(c);
            c->r[31] = 0x088CCBFCu; f_0882222C(c);
            ARG(0) = 0xFF000000u; c->r[5] = 0xFF000000u; c->r[6] = 0xFF000000u;
            c->r[31] = 0x088CCC0Cu; f_089E0B64(c);
            *B(G + 124) = 0;
        }
    } else {
        c->r[31] = 0x088CCC1Cu; f_088CD7E4(c);
        *B(m + 2) = 0;
        *B(m + 1) = 0;
    }
out:
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[31] = *W(sp + 24);
    c->r[29] += 0x20;
}
