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
void f_0880A39C(Cpu *c); void f_0880B6CC(Cpu *c); void f_08814670(Cpu *c); void f_08821B6C(Cpu *c);
void f_08821F9C(Cpu *c); void f_08823338(Cpu *c); void f_0882AE20(Cpu *c); void f_0882E0D0(Cpu *c);
void f_08837CC4(Cpu *c); void f_088389A0(Cpu *c); void f_0883DF50(Cpu *c); void f_0887C4CC(Cpu *c);
void f_08887AFC(Cpu *c);

/* (round, fighter): the team order screen by +4 (0x08B01F50 the menu, s3 the deciding side's
 * team block in 0x09358410: +0x118 for the 2P side, else +0x46C, its +58 the members chosen).
 * 0 sets it up: the round's halfwords cleared, 0x08821F9C, 0x0882E0D0, two 0x11 panels, the
 * cursor (+0 0xFF, +1 / +3 0), and the next pick (+8 the count + chosen; the third panel and
 * mode 2, or in the 0x09517A78 +856 mode 5 the fixed mode 4 (+20 1); else mode 3 with
 * 0x088389A0 (1)); 1 runs the menu (0x08821B6C with the pad copy) until 0x80 confirms (sound
 * 0x39); 2 waits for +93 to clear, then 0x0880A39C and 0x08821F9C; later by +20 / +8 the
 * picks go on (0x08837CC4), the order is taken (0x0882AE20 with +70 1 / +150 0 / +58 1), the
 * screen ends (0x0883DF50 (1), with a first-time 0x08814670 / 0x0882E0D0), or the scene moves
 * to 6. Then 0x08887AFC and 0x0880B6CC. A 0x60 frame keeping s0..s5. */
SFA_FUNC(08839810, team_order_screen) {
    c->r[29] -= 0x60;
    uint32_t sp = c->r[29];
    uint32_t round = ARG(0), f = c->r[5];
    c->r[8] = f;
    c->r[5] = (uint32_t)S8(round + 53);
    *W(sp + 64) = c->r[17];
    *W(sp + 68) = c->r[18];
    const uint32_t T = 0x09517A78u, menu = 0x08B01F50u, teams = 0x09358410u;
    c->r[17] = T;
    c->r[18] = menu;
    *W(sp + 60) = c->r[16];
    *W(sp + 76) = c->r[20];
    uint32_t state = *H(round + 4);
    c->r[6] = state;
    c->r[16] = round;
    c->r[5] &= 1;
    c->r[20] = 1;
    c->r[7] = teams;
    *W(sp + 72) = c->r[19];
    *W(sp + 80) = c->r[21];
    *W(sp + 84) = c->r[31];
    ARG(0) = f;
    uint32_t team = teams + (c->r[5] != 0 ? 0x118 : 0x46C);
    c->r[19] = team;
    if (state == 0) {
        c->r[5] = 1;
        *H(round + 4) = 1;
        c->r[6] = 0xFFFFFFFFu;
        *B(round + 72) = 0xFF;
        *B(round + 43) = 1;
        *B(f + 37) = 1;
        c->r[5] = 0;
        *B(f + 81) = 0;
        *H(round + 22) = 0; *H(round + 20) = 0; *H(round + 18) = 0; *H(round + 16) = 0;
        *H(round + 10) = 0; *H(round + 8) = 0; *H(round + 6) = 0;
        *B(f + 15) = 0;
        ARG(0) = (uint32_t)S8(round + 53) & 1;
        c->r[21] = ARG(0) != 0 ? 0x092E3EA0u : 0x092E4338u;
        c->r[31] = 0x088398E8u; f_08821F9C(c);
        c->r[31] = 0x088398F0u; f_0882E0D0(c);
        ARG(0) = 0x11; c->r[5] = 0; c->r[31] = 0x088398FCu; f_08823338(c);
        ARG(0) = 0x11; c->r[5] = 1; c->r[31] = 0x08839908u; f_08823338(c);
        *B(menu) = 0xFF;
        *B(menu + 3) = 0;
        *B(menu + 1) = 0;
        uint32_t chosen = (uint32_t)S8(team + 58);
        c->r[19] = chosen;
        if (chosen != 0) {
            ARG(0) = *B(menu + 1) + chosen;
            c->r[5] = 2;
            *H(round + 8) = (uint16_t)ARG(0);
            *B(menu + 2) = 2;
            ARG(0) = 0x11; c->r[5] = 2; c->r[31] = 0x08839944u; f_08823338(c);
        } else {
            ARG(0) = (uint32_t)S8(T + 856);
            c->r[5] = 5;
            if (ARG(0) == 5) {
                *H(round + 20) = 1;
                *B(menu + 2) = 4;
                ARG(0) = 0x11; c->r[5] = 4; c->r[31] = 0x08839974u; f_08823338(c);
            } else {
                ARG(0) = *B(menu + 1) + chosen;
                c->r[5] = 3;
                *H(round + 8) = (uint16_t)ARG(0);
                *B(menu + 2) = 3;
                ARG(0) = 0x11; c->r[5] = 2; c->r[31] = 0x0883999Cu; f_08823338(c);
            }
            ARG(0) = T; c->r[5] = c->r[21]; c->r[6] = 1;
            c->r[31] = 0x088399ACu; f_088389A0(c);
        }
        ARG(0) = 0x20;
        *H(menu + 4) = 0x20;
        *H(menu + 6) = 0x20;
        goto draw;
    }
    if (state == 1) {
        uint32_t pad = c->r[5] != 0 ? 0x08E75BA0u : 0x08E75BCCu;
        for (int k = 0; k < 11; k++) *W(sp + 16 + 4 * k) = *W(pad + 4 * k);
        c->r[6] = *W(pad + 28); c->r[7] = *W(pad + 32);
        ARG(0) = menu; c->r[5] = sp + 0x10;
        c->r[31] = 0x08839A3Cu; f_08821B6C(c);
        ARG(0) = (uint32_t)S16(round + 20);
        c->r[18] = *B(menu + 1);
        if (ARG(0) != 0) ARG(0) = c->r[18] & 0xFF;
        else ARG(0) = c->r[18] + (uint32_t)S8(team + 58);
        *H(round + 8) = (uint16_t)ARG(0);
        ARG(0) = *W(sp + 28) & 0x80;
        if (ARG(0) != 0) {
            c->r[5] = (uint32_t)*H(round + 4) + 1;
            ARG(0) = 0;
            *H(round + 4) = (uint16_t)c->r[5];
            c->r[5] = 0x39; c->r[6] = 0xC0;
            c->r[31] = 0x08839A8Cu; f_0887C4CC(c);
        }
        goto draw;
    }
    if (state == 2) {
        c->r[5] = 2;
        ARG(0) = 3;
        if (S8(round + 93) != 0) goto draw;
        *H(round + 4) = 3;
        *H(round + 6) = 0;
        c->r[31] = 0x08839AB4u; f_0880A39C(c);
        c->r[31] = 0x08839ABCu; f_08821F9C(c);
        goto draw;
    }
    c->r[5] = 2;
    c->r[6] = (uint32_t)S16(round + 20);
    uint32_t pick = *H(round + 8);
    c->r[5] = pick;
    int fixed = c->r[6] != 0;
    if (fixed) c->r[6] = (int32_t)pick < 2;
    else if ((int32_t)pick > 0) ARG(0) = (int32_t)pick < 2;
    if (pick == 0) {
        c->r[5] = f;
        ARG(0) = round;
        c->r[31] = 0x08839B6Cu; f_08837CC4(c);
        c->r[31] = 0x08839B74u; f_0882E0D0(c);
        goto draw;
    }
    if (fixed && pick == 1) {
        c->r[5] = f;
        *B(f + 70) = 1;
        *B(f + 150) = 0;
        *B(team + 58) = 1;
        ARG(0) = round;
        c->r[31] = 0x08839BB0u; f_0882AE20(c);
        goto draw;
    }
    if (fixed) ARG(0) = (int32_t)pick < 3;
    if ((fixed && pick < 3) || (!fixed && pick == 1)) {
        ARG(0) = *H(round + 6);
        if (ARG(0) == 0) {
            ARG(0) = 1;
            *H(round + 6) = 1;
            *H(round + 10) = 0;
            c->r[31] = 0x08839B1Cu; f_08814670(c);
            c->r[31] = 0x08839B24u; f_0882E0D0(c);
        } else ARG(0) += 1;
        ARG(0) = 1; c->r[31] = 0x08839B2Cu; f_0883DF50(c);
        goto out;
    }
    ARG(0) = 6;
    *H(round + 2) = 6;
    *H(round + 18) = 0;
    *H(round + 16) = 0;
    *H(round + 14) = 0;
    *H(round + 6) = 0;
    *H(round + 4) = 0;
draw:
    c->r[31] = 0x08839BB8u; f_08887AFC(c);
    c->r[31] = 0x08839BC0u; f_0880B6CC(c);
out:
    c->r[16] = *W(sp + 60);
    c->r[17] = *W(sp + 64);
    c->r[18] = *W(sp + 68);
    c->r[19] = *W(sp + 72);
    c->r[20] = *W(sp + 76);
    c->r[21] = *W(sp + 80);
    c->r[31] = *W(sp + 84);
    c->r[29] += 0x60;
}
