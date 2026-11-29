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
void f_08814670(Cpu *c); void f_088148A4(Cpu *c); void f_0881584C(Cpu *c); void f_0881A614(Cpu *c);
void f_08821F9C(Cpu *c); void f_08822EAC(Cpu *c); void f_08823338(Cpu *c); void f_088386B0(Cpu *c);
void f_0883BC78(Cpu *c); void f_0887C6E4(Cpu *c); void f_088D2B54(Cpu *c); void f_089E0B64(Cpu *c);

/* (scene, arg): the team round's line-up screen set-up (the round block 0x09517A78, the
 * screen block 0x09524A90). After 0x08821F9C (and on the first pass 0x08814670, 0x088148A4,
 * 0x088386B0) the scene steps on (+6, +8 0). The roster 0x09524AA0 (32 halfwords) lists the
 * slot numbers (+4) of the entries whose bit is set in the round's +868 mask (by +856); the
 * four 0x09524A98 slots clear. The turn's entry (+860) gives up to three members (+8 / +12 /
 * +16 into 0x09524AE0..), each drawn by 0x0883BC78 (its place 0..2) and counted into
 * 0x09524A93; 0x09524A90 marks the current one (+894), 0x09524A91 0xFF, 0x09524A92 0. Two 0x81
 * objects (5, 6), then either the sound 0x108 (first pass) or the three 0x08823338 panels
 * (0x08B01F84 / 88 / 8C), the screen fade (0xFF0000FF to 0xFFCCCCCC), the camera 0x092E88A0
 * (+8 / +16 0x1400000, +18 / +22 from the 0x08A12330 pair by +856, +123 2), 0x092E5F78 +128
 * 0x60, and 0x0881A614, 0x0881584C, 0x088D2B54. A 0x40 frame keeping s0..s7 and fp. */
SFA_FUNC(0883C3A0, team_lineup_setup) {
    c->r[29] -= 0x40;
    uint32_t sp = c->r[29];
    static const int keep[] = { 16, 17, 18, 19, 20, 21, 22, 23, 30, 31 };
    for (int k = 0; k < 10; k++) *W(sp + 24 + 4 * k) = c->r[keep[k]];
    const uint32_t T = 0x09517A78u, S = 0x09524A90u, roster = 0x09524AA0u, members = 0x09524AE0u;
    uint32_t scene = ARG(0), arg = c->r[5];
    c->r[18] = T;
    c->r[20] = arg;
    c->r[16] = scene;
    c->r[31] = 0x0883C3E0u; f_08821F9C(c);
    c->r[22] = 0x09520000u;
    int first = (int32_t)*H(scene + 6) < 4;
    c->r[6] = scene;
    c->r[5] = S;
    c->r[23] = 0x09520000u;
    *W(sp + 20) = S;
    c->r[17] = 0xFFFFFFFFu;
    ARG(0) = (uint32_t)first;
    c->r[19] = 1;
    c->r[16] = roster;
    c->r[21] = members;
    *W(sp + 16) = scene;
    if (first) {
        c->r[30] = scene;
        c->r[31] = 0x0883C420u; f_08814670(c);
        c->r[31] = 0x0883C428u; f_088148A4(c);
        ARG(0) = scene; c->r[5] = arg;
        c->r[31] = 0x0883C434u; f_088386B0(c);
    }
    c->r[5] = (uint32_t)*H(scene + 6) + 1;
    *H(scene + 8) = 0;
    *H(scene + 6) = (uint16_t)c->r[5];
    uint32_t ents = *W(T + 852), turn = *W(T + 860);
    c->r[20] = ents;
    c->r[30] = turn;
    for (uint32_t i = 0; i < 32; i++) *H(roster + 2 * i) = 0xFFFF;
    /* the roster: the slot of each entry the round's mask lets in */
    uint32_t n = 0;
    for (uint32_t j = 0; j < 32; j++) {
        c->r[7] = 1u << j;
        c->r[6] = *W(T + ((uint32_t)S8(T + 856) << 2) + 868) & c->r[7];
        if (c->r[6] != 0) {
            c->r[6] = (uint32_t)S8(*W(ents + (j << 2)) + 4);
            c->r[7] = roster + n * 2;
            *H(c->r[7]) = (uint16_t)c->r[6];
            n = (n + 1) & 0xFFFF;
        }
    }
    c->r[5] = 32; c->r[6] = 0;
    for (uint32_t i = 0; i < 4; i++) *H(0x09524A98u + 2 * i) = 0xFFFF;
    c->r[5] = 4; c->r[6] = 8;
    c->r[17] = S;
    *B(S + 1) = 0xFF;
    *B(S + 2) = 0;
    /* the turn's members: up to three slots, each drawn at its place */
    uint32_t count = 0;
    static const uint32_t ra[3] = { 0x0883C548u, 0x0883C580u, 0x0883C5B8u };
    for (uint32_t k = 0; k < 3; k++) {
        uint32_t slot = *W(turn + 8 + 4 * k);
        c->r[5] = slot << 16;
        *H(members + 2 * k) = (uint16_t)slot;
        ARG(0) = (uint32_t)(int32_t)(int16_t)slot;
        if ((int16_t)slot >= 0) {
            count = (count + 1) & 0xFFFF;
            c->r[16] = count;
            ARG(0) = *W(ents + ((uint32_t)S16(members + 2 * k) << 2));
            c->r[5] = k;
            c->r[31] = ra[k]; f_0883BC78(c);
        } else c->r[16] = count;
        if (k < 2) ARG(0) = *W(turn + 12 + 4 * k);
    }
    *B(S + 3) = (uint8_t)count;
    *B(S) = 0;
    for (uint32_t k = 0; k < 3; k++) {
        ARG(0) = (uint32_t)S16(members + 2 * k);
        c->r[5] = (uint32_t)S16(T + 894);
        if (ARG(0) == c->r[5]) *B(S) = (uint8_t)k;
    }
    c->r[16] = 3;
    ARG(0) = 6;
    ARG(0) = 0x81; c->r[5] = 5; c->r[31] = 0x0883C5FCu; f_08822EAC(c);
    ARG(0) = 0x81; c->r[5] = 6; c->r[31] = 0x0883C608u; f_08822EAC(c);
    if ((int32_t)*H(*W(sp + 16) + 6) < 4) {
        ARG(0) = 0x108; c->r[31] = 0x0883C668u; f_0887C6E4(c);
    } else {
        ARG(0) = 0x14; c->r[5] = 0; c->r[31] = 0x0883C624u; f_08823338(c);
        *W(0x08B01F84u) = c->r[2];
        *B(c->r[2] + 131) = 1;
        ARG(0) = 0x14; c->r[5] = 1; c->r[31] = 0x0883C640u; f_08823338(c);
        *W(0x08B01F88u) = c->r[2];
        ARG(0) = 4; c->r[5] = 4; c->r[31] = 0x0883C654u; f_08823338(c);
        ARG(0) = 0x08B00000u;
        *W(0x08B01F8Cu) = c->r[2];
    }
    ARG(0) = 0xFF0000FFu; c->r[5] = 0xFF0000FFu; c->r[6] = 0xFFCCCCCCu;
    c->r[31] = 0x0883C680u; f_089E0B64(c);
    const uint32_t cam = 0x092E88A0u, pos = 0x08A12330u;
    *H(cam + 90) = 0;
    *B(cam + 123) = 2;
    *W(cam + 8) = 0x01400000u;
    *W(cam + 16) = 0x01400000u;
    *W(cam + 20) = 0;
    c->r[6] = pos;
    *H(cam + 18) = (uint16_t)S16(((uint32_t)S8(T + 856) << 2) + pos);
    c->r[7] = 0x092E0000u;
    c->r[5] = (uint32_t)S16(((uint32_t)S8(T + 856) << 2) + pos + 2);
    c->r[6] = 0x60;
    *H(cam + 22) = (uint16_t)c->r[5];
    ARG(0) = 0x092E5F78u;
    *H(0x092E5F78u + 128) = 0x60;
    c->r[31] = 0x0883C6F0u; f_0881A614(c);
    c->r[31] = 0x0883C6F8u; f_0881584C(c);
    c->r[31] = 0x0883C700u; f_088D2B54(c);
    for (int k = 0; k < 10; k++) c->r[keep[k]] = *W(sp + 24 + 4 * k);
    c->r[29] += 0x40;
}
