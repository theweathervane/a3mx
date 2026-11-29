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
void f_08818658(Cpu *c); void f_08818680(Cpu *c); void f_08838D48(Cpu *c); void f_08839014(Cpu *c);
void f_08839E40(Cpu *c);

/* (round, fighter): the turn set-up of a team or tag round (0x09517A78). The four side blocks'
 * +815 flags clear; the round's entry is the fixed 0x08A1207C one (+936 and the +944 slot);
 * 0x08839E40 (the two front sides swapped by the round's +53 bit) and 0x08839014 run, and the
 * fighter's +17 clears. Then by the mode +904 the waiting partners (+924, +928) are brought in
 * through 0x08838D48 into the panels 0x0951CE68 / 0x0951D910 (front, by the +53 side) or
 * 0x0951E3B8 / 0x0951EE60 (back), each marking its side block's +815. A 0x40 frame keeping
 * s0..s6. */
SFA_FUNC(08838A54, team_turn_setup) {
    c->r[29] -= 0x40;
    uint32_t sp = c->r[29];
    static const uint32_t side[4] = { 0x092E3EA0u, 0x092E4338u, 0x092E47D0u, 0x092E4C68u };
    *W(sp + 44) = c->r[19];
    *W(sp + 48) = c->r[20];
    *W(sp + 52) = c->r[21];
    *W(sp + 56) = c->r[22];
    for (int k = 0; k < 4; k++) { c->r[19 + k] = side[k]; *B(side[k] + 815) = 0; }
    uint32_t round = ARG(0), fighter = c->r[5];
    c->r[6] = (uint32_t)S8(round + 53);
    *W(sp + 32) = c->r[16];
    *W(sp + 40) = c->r[18];
    c->r[16] = round;
    const uint32_t T = 0x09517A78u;
    c->r[18] = T;
    int p2 = (c->r[6] & 1) != 0;
    *W(sp + 36) = c->r[17];
    *W(sp + 60) = c->r[31];
    c->r[17] = fighter;
    c->r[7] = p2 ? side[0] : side[1];
    c->r[8] = p2 ? side[1] : side[0];
    const uint32_t ent = 0x08A1207Cu;
    *W(ent) = *W(T + 936);
    ARG(0) = (uint32_t)S16(T + 944);
    c->r[5] = ent;
    *B(ent + 4) = (uint8_t)ARG(0);
    *W(T + 860) = ent;
    *W(T + 920) = 0;
    *B(T + 900) = 0;
    *B(T + 898) = 0;
    ARG(0) = round; c->r[5] = fighter; c->r[6] = T;
    c->r[31] = 0x08838B18u; f_08839E40(c);
    ARG(0) = round; c->r[5] = fighter; c->r[6] = T;
    c->r[31] = 0x08838B28u; f_08839014(c);
    *B(fighter + 17) = 0;
    int32_t mode = S8(T + 904);
    ARG(0) = (uint32_t)mode;
    *W(T + 864) = 0;
    const uint32_t front1 = 0x0951CE68u, front2 = 0x0951D910u, back1 = 0x0951E3B8u, back2 = 0x0951EE60u;
    if (mode == 0) {
        if (*W(T + 924) == 0) goto out;
        c->r[16] = 1;
        int f2 = S8(round + 53) & 1;
        *B(side[f2 ? 1 : 0] + 815) = 1;
        ARG(0) = f2 ? front2 : front1; c->r[5] = *W(T + 924);
        c->r[31] = f2 ? 0x08838B68u : 0x08838B84u; f_08838D48(c);
        goto out;
    }
    c->r[17] = 1;
    c->r[5] = 3;
    int pair = mode == 1 || mode == 3;
    if (mode != 1) c->r[5] = 4;
    if (!pair) {
        c->r[5] = 5;
        if (mode != 4 && mode != 5) goto out;
    }
    if (*W(T + 924) != 0) {
        *B(side[2] + 815) = 1;
        ARG(0) = back1; c->r[5] = *W(T + 924);
        c->r[31] = pair ? 0x08838BC0u : 0x08838C18u; f_08838D48(c);
    }
    ARG(0) = *W(T + 928);
    if (ARG(0) == 0) goto out;
    if (pair) {
        *B(side[3] + 815) = 1;
        ARG(0) = back2; c->r[5] = *W(T + 928);
        c->r[31] = 0x08838BE0u; f_08838D48(c);
    } else {
        int f2 = S8(round + 53) & 1;
        *B(side[f2 ? 1 : 0] + 815) = 1;
        ARG(0) = f2 ? front2 : front1; c->r[5] = *W(T + 928);
        c->r[31] = f2 ? 0x08838C48u : 0x08838C60u; f_08838D48(c);
    }
out:
    c->r[16] = *W(sp + 32);
    c->r[17] = *W(sp + 36);
    c->r[18] = *W(sp + 40);
    c->r[19] = *W(sp + 44);
    c->r[20] = *W(sp + 48);
    c->r[21] = *W(sp + 52);
    c->r[22] = *W(sp + 56);
    c->r[31] = *W(sp + 60);
    c->r[29] += 0x40;
}

/* (m): a memory card load by +2, read with the deciding player's pad (the 0x08E75BA0 block of
 * 0x08E75910 +53, copied to the stack). 0 marks the save slot (the 0x08A123D8 table by +5 into
 * the 0x354-byte records at 0x09517E38) and starts the load (0x08818658); 1 polls it
 * (0x08818680 into +12): failed steps on, done copies the three records of the set into
 * 0x09524AF0 and steps on; 2 waits for the 0x80 press to clear the 0x08E75910 +10 flag (on a
 * failure) or close (+1 6). A 0x40 frame keeping s0 / s1. */
SFA_FUNC(0883E2AC, card_load_steps) {
    c->r[29] -= 0x40;
    uint32_t sp = c->r[29];
    *W(sp + 44) = c->r[16];
    uint32_t m = ARG(0);
    c->r[16] = m;
    const uint32_t G = 0x08E75910u, recs = 0x09517E38u, set = 0x08A123D8u;
    ARG(0) = G;
    c->r[7] = (uint32_t)S8(G + 53) & 1;
    int32_t state = S8(m + 2);
    c->r[6] = (uint32_t)state;
    uint32_t pad = 0x08E75BA0u + (c->r[7] != 0 ? 0 : 0x2C);
    *W(sp + 48) = c->r[17];
    *W(sp + 52) = c->r[31];
    c->r[17] = 1;
    for (int k = 0; k < 11; k++) *W(sp + 4 * k) = *W(pad + 4 * k);
    c->r[7] = *W(pad + 36);
    c->r[8] = *W(pad + 28);
    c->r[9] = *W(pad + 32);
    c->r[5] = *W(pad + 40);
    if (state == 0) {
        int32_t slot = S8(m + 5);
        c->r[5] = (uint32_t)(state + 1);
        *B(m + 2) = (uint8_t)c->r[5];
        c->r[6] = (uint32_t)slot * 2;
        int32_t idx = S8(set + (uint32_t)slot * 3);
        uint64_t lo = (uint64_t)((int64_t)idx * 0x354);
        c->lo = (uint32_t)lo; c->hi = (uint32_t)(lo >> 32);
        c->r[5] = c->lo;
        ARG(0) = c->r[5] + recs;
        *B(ARG(0)) = 1;
        c->r[31] = 0x0883E38Cu; f_08818658(c);
        goto out;
    }
    c->r[5] = 2;
    if (state == 1) {
        c->r[31] = 0x0883E3A4u; f_08818680(c);
        *B(m + 12) = (uint8_t)c->r[2];
        int32_t res = S8(m + 12);
        ARG(0) = (uint32_t)res;
        if (res < 0) { ARG(0) = (uint32_t)S8(m + 2) + 1; *B(m + 2) = (uint8_t)ARG(0); goto out; }
        if (res != 1) goto out;
        ARG(0) = (uint32_t)S8(m + 2) + 1;
        *B(m + 2) = (uint8_t)ARG(0);
        c->r[7] = 0x09524AF0u;
        ARG(0) = set; c->r[5] = recs;
        for (c->r[6] = 0; (int32_t)c->r[6] < 3; ) {
            int32_t idx = S8(set + (uint32_t)S8(m + 5) * 3 + c->r[6]);
            int64_t pr = (int64_t)idx * 0x354;
            c->lo = (uint32_t)pr; c->hi = (uint32_t)((uint64_t)pr >> 32);
            uint32_t src = c->lo + recs, dst = c->r[7];
            c->r[8] = src;
            for (uint32_t o = 0; o < 0x354; o += 4) *W(dst + o) = *W(src + o);
            c->r[9] = 0x350;
            c->r[10] = 0;
            c->r[11] = src + 0x350;
            c->r[2] = *W(src + 0x350);
            c->r[3] = dst + 0x350;
            c->r[6]++;
            c->r[8] = (int32_t)c->r[6] < 3;
            c->r[7] += 0x354;
        }
        goto out;
    }
    if (state != 2) goto out;
    c->r[5] = *W(sp + 12) & 0x80;
    if (c->r[5] == 0) goto out;
    c->r[5] = (uint32_t)S8(m + 12);
    if ((int32_t)c->r[5] < 0) { *H(G + 10) = 0; goto out; }
    ARG(0) = 6;
    if (c->r[5] == 1) *B(m + 1) = 6;
out:
    c->r[16] = *W(sp + 44);
    c->r[17] = *W(sp + 48);
    c->r[31] = *W(sp + 52);
    c->r[29] += 0x40;
}
