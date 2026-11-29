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
void f_0880AEA8(Cpu *c); void f_08861674(Cpu *c); void f_08863A50(Cpu *c); void f_0886CA2C(Cpu *c);
void f_088C2A14(Cpu *c); void f_08948F7C(Cpu *c); void f_0894CC44(Cpu *c);

/* (x): a summoned piece starts: +4 on, +38 / +15 / +14 / +9 0, +12 -1, +13 0x11, +24 7;
 * 0x088C2A14; its x +18 0x158 (0xA0 from the 17th on), y +22 from the 0x08A3B838 table by
 * +3, +86 0x12, +148 3, +164 0; and its sprite panel (0x0880AEA8: the 0x092D9E00 +72 base
 * + 0x200, 0x11 by 0x14). A 0x30 frame keeping s0. */
SFA_FUNC(088C1D48, piece_start) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    uint32_t x = ARG(0);
    c->r[16] = x;
    ARG(0) = (uint32_t)*B(x + 4) + 1;
    *H(x + 38) = 0;
    *B(x + 4) = (uint8_t)ARG(0);
    *B(x + 15) = 0;
    *B(x + 14) = 0;
    *B(x + 9) = 0;
    c->r[5] = 0x11;
    *B(x + 12) = 0xFF;
    ARG(0) = 7;
    *B(x + 13) = 0x11;
    *H(x + 24) = 7;
    *W(c->r[29] + 36) = c->r[31];
    ARG(0) = x; c->r[31] = 0x088C1D94u; f_088C2A14(c);
    c->r[5] = 0x158;
    uint32_t n = *B(x + 3);
    ARG(0) = n;
    *H(x + 18) = 0x158;
    c->r[5] = (int32_t)n < 17;
    if (c->r[5] == 0) { c->r[5] = 0xA0; *H(x + 18) = 0xA0; }
    c->r[5] = 0x08A3B852u;
    ARG(0) = (uint32_t)S16((n << 1) + 0x08A3B852u - 26);
    c->r[5] = 0x12;
    *H(x + 22) = (uint16_t)ARG(0);
    ARG(0) = 3;
    *H(x + 86) = 0x12;
    *W(x + 148) = 3;
    ARG(0) = 0x092E0000u;
    *W(x + 164) = 0;
    ARG(0) = 0x092D9E00u;
    c->r[5] = *W(0x092D9E00u + 72) + 0x200;
    ARG(0) = 0; c->r[6] = 0; c->r[7] = 0x11; c->r[8] = 0x14;
    c->r[31] = 0x088C1E04u; f_0880AEA8(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (x): a landed hit's reaction for a third fighter (step 3): unless +386 is -1 or the 1P side
 * holds, the 2P side's +491 bit 0x10 takes the special 0x0894CC44 (0x13) then 0x08948F7C,
 * its bit 8 marks a crouch (+193 1). Then +192 2, +235 1, 0x08863A50, 0x0886CA2C (+194), and
 * the action 0x12 (0x18 in the air +78), + 3 crouching, + the strength +194 (0x08861674). */
SFA_FUNC(08948E94, hit_reaction_c) {
    c->r[29] -= 0x20;
    uint32_t x = ARG(0);
    c->r[5] = (uint32_t)S8(x + 386);
    c->r[6] = 0xFFFFFFFFu;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = x;
    if (c->r[5] != c->r[6]) {
        ARG(0) = (uint32_t)S8(x + 373);
        int p2 = ARG(0) != 0;
        ARG(0) = 3;
        if (p2) {
            uint32_t in = (uint32_t)S8(x + 491);
            c->r[5] = in & 0x10;
            ARG(0) = in & 8;
            if (c->r[5] != 0) {
                ARG(0) = x; c->r[5] = 0x13;
                c->r[31] = 0x08948EE8u; f_0894CC44(c);
                ARG(0) = x; c->r[31] = 0x08948EF0u; f_08948F7C(c);
                goto out;
            }
            int crouch = ARG(0) != 0;
            ARG(0) = 1;
            if (crouch) *B(x + 193) = 1;
            ARG(0) = 3;
        }
    } else ARG(0) = 3;
    c->r[5] = 2;
    *B(x + 7) = (uint8_t)ARG(0);
    ARG(0) = 1;
    *B(x + 192) = 2;
    *B(x + 235) = 1;
    ARG(0) = x; c->r[31] = 0x08948F24u; f_08863A50(c);
    c->r[5] = (uint32_t)S8(x + 194);
    ARG(0) = x; c->r[31] = 0x08948F30u; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(x + 78);
    c->r[5] = ARG(0) == 0 ? 0x12 : 0x18;
    c->r[6] = (uint32_t)S8(x + 193);
    ARG(0) = c->r[5];
    if (c->r[6] != 0) ARG(0) = (c->r[5] + 3) & 0xFFFF;
    c->r[6] = (uint32_t)S8(x + 194);
    c->r[5] = (ARG(0) + c->r[6]) & 0xFFFF;
    ARG(0) = x; c->r[31] = 0x08948F6Cu; f_08861674(c);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
