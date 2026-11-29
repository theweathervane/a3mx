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
void f_0880A838(Cpu *c); void f_0880E788(Cpu *c); void f_088DD124(Cpu *c); void f_088E4B5C(Cpu *c);

#define BR_X     0x08A3F258u   /* the bracket's x (+8 its y at 0x08A3F260) */
#define BR_W     0x08A3F262u   /* its width */
#define BR_GROW  0x08A3F26Cu   /* how far the lines have grown (16-bit) */
#define BR_HOLD  0x08A3F26Eu   /* set once the growth is to stop */

/* The low 16 bits of v, sign-extended, as the original's << 16 / >> 16 pairs leave them. */
static uint32_t h16(uint32_t v) { return (uint32_t)(int32_t)(int16_t)v; }

/* (x): the tournament bracket: its two panel boxes (0x0880E788), then for each of the 8 teams
 * (+64): its slot (0x08B03F50, from 7 down), its lines' corner points into 0x08B03F80 (the
 * 0x08A3F260 layout, + or - each level's step by the team's bits), each level's two lines
 * (white) up to where the team went out, the trophy (0x0880A838) at the top for a winner; then
 * the lines grown so far (BR_GROW) in red, level by level while the team's 0x08B03F18 results
 * last, and the team's name box and name (0x088E4B5C; 0xA for 0x088DD124's own team, the box
 * brighter). The growth runs on by one each frame while 0x08A3F26E is set (x +39 sets it), and
 * at the longest line (+40) stops there and clears it. A 0x80 frame keeping s0..s7, fp and ra. */
SFA_FUNC(088E69CC, bracket_draw) {
    c->r[29] -= 0x80;
    uint32_t sp = c->r[29];
    c->r[5] = 0;
    *W(sp + 60) = ARG(0);
    *W(sp + 80) = c->r[16];
    *H(sp + 40) = 0;
    c->r[16] = 0x08A40000u;
    c->r[6] = (uint32_t)S16(BR_W);
    ARG(0) = 0x67 - c->r[6];
    c->r[5] = ARG(0) << 16;
    ARG(0) = c->r[6] + 0x79;
    *W(sp + 84) = c->r[17];
    c->r[7] = ARG(0) << 16;
    c->r[17] = 0x08A40000u;
    *W(sp + 88) = c->r[18];
    ARG(0) = (uint32_t)S16(BR_X);
    c->r[18] = BR_X;
    c->r[6] = (uint32_t)S16(BR_X + 8);
    ARG(0) = h16(ARG(0) - 5);
    c->r[6] = h16(c->r[6] + 0x2A);
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> 16);
    c->r[7] = (uint32_t)((int32_t)c->r[7] >> 16);
    c->r[9] = 0xE;
    *W(sp + 92) = c->r[19];
    *W(sp + 96) = c->r[20];
    *W(sp + 100) = c->r[21];
    *W(sp + 104) = c->r[22];
    *W(sp + 108) = c->r[23];
    *W(sp + 112) = c->r[30];
    *W(sp + 116) = c->r[31];
    c->r[8] = 0x80F0F060u;
    c->r[31] = 0x088E6A60u; f_0880E788(c);
    ARG(0) = (uint32_t)S16(BR_X);
    c->r[6] = (uint32_t)S16(BR_W);
    c->r[7] = (uint32_t)S16(BR_X + 8);
    c->r[7] = (c->r[7] + 0x28) << 16;
    c->r[5] = 0x69 - c->r[6];
    c->r[8] = c->r[6] + 0x77;
    c->r[6] = (uint32_t)((int32_t)c->r[7] >> 16);
    c->r[7] = h16(c->r[8]);
    ARG(0) = h16(ARG(0) - 3);
    c->r[5] = h16(c->r[5]);
    c->r[9] = 0xE;
    c->r[8] = 0xD0000040u;
    c->r[31] = 0x088E6AB0u; f_0880E788(c);
    ARG(0) = 0;
    *H(sp + 64) = 0;
    c->r[5] = 0x08B03F18u;
    *W(sp + 48) = 0x08B03F18u;
    *W(sp + 32) = 0x08B03F80u;
    c->r[5] = BR_W;
    ARG(0) = 0x08B03F50u;
    *W(sp + 68) = BR_W;
    *W(sp + 72) = 0x08B03F50u;
    *W(sp + 36) = c->r[18];
    do {
        /* team r20: its slot */
        c->r[20] = (uint32_t)S16(sp + 64);
        c->r[21] = *W(sp + 32);
        c->r[22] = *W(sp + 36);
        ARG(0) = 7;
        c->r[19] = 3;
        c->r[8] = *W(sp + 68);
        c->r[5] = *W(sp + 72);
        for (;;) {
            c->r[5] = (uint32_t)S8(ARG(0) + c->r[5]);
            if (c->r[5] == c->r[20]) { ARG(0) = h16(ARG(0)); *W(sp + 52) = ARG(0); break; }
            ARG(0) -= 1;
            if ((int32_t)ARG(0) < 0) { ARG(0) = 0; *W(sp + 52) = 0; break; }
            c->r[5] = *W(sp + 72);
        }
        /* the corner points, from the top level down: each step + or - by the team's bit */
        ARG(0) = *W(sp + 52);
        c->r[7] = (uint32_t)S16(c->r[8] + 8);
        *H(sp + 56) = (uint16_t)ARG(0);
        c->r[5] = ARG(0) << 3;
        *H(c->r[21] + 8) = (uint16_t)c->r[7];
        ARG(0) = c->r[5] - ARG(0);
        c->r[6] = c->r[19];
        *W(sp + 44) = ARG(0);
        do {
            ARG(0) = c->r[6] + c->r[6];
            c->r[5] = ARG(0) + c->r[8];
            c->r[9] = (uint32_t)S16(c->r[5] + 2);
            c->r[5] = (uint32_t)S16(c->r[5]);
            c->r[10] = (uint32_t)((int32_t)c->r[20] >> (c->r[6] & 31));
            c->r[5] = (c->r[9] - c->r[5]) << 16;
            c->r[9] = c->r[10] & 1;
            c->r[5] = (uint32_t)((int32_t)c->r[5] >> 16);
            c->r[5] = c->r[9] == 0 ? h16(c->r[7] + c->r[5]) : h16(c->r[7] - c->r[5]);
            c->r[7] = c->r[5];
            c->r[5] = c->r[6] - 1;
            ARG(0) += c->r[21];
            c->r[6] = h16(c->r[5]);
            *H(ARG(0)) = (uint16_t)c->r[7];
        } while ((int32_t)c->r[6] >= 0);
        /* the white lines, level by level up to where the team went out */
        c->r[18] = 0;
        ARG(0) = 0;
        for (;;) {
            c->r[5] = ARG(0) + c->r[22];
            ARG(0) += c->r[21];
            c->r[17] = (uint32_t)S16(c->r[5] + 2);
            c->r[6] = (uint32_t)S16(ARG(0));
            c->r[5] = (uint32_t)S16(c->r[5]);
            ARG(0) = (uint32_t)S16(ARG(0) + 2);
            c->r[16] = h16(c->r[6] + 0x70);
            c->r[5] -= 1;
            c->r[23] = h16(ARG(0) + 0x70);
            c->r[6] = c->r[16] - 1;
            ARG(0) = c->r[5] << 16;
            c->r[30] = h16(c->r[6]);
            c->r[5] = (c->r[17] + 2) << 16;
            c->r[6] = c->r[16] + 2;
            *W(sp + 76) = c->r[16];
            c->r[16] = (uint32_t)((int32_t)c->r[5] >> 16);
            ARG(0) = (uint32_t)((int32_t)ARG(0) >> 16);
            c->r[7] = h16(c->r[6]);
            c->r[5] = c->r[30]; c->r[6] = c->r[16]; c->r[8] = 0xFFFFFFFFu; c->r[9] = 0xE;
            c->r[31] = 0x088E6C34u; f_0880E788(c);
            ARG(0) = h16(c->r[17] - 1);
            c->r[7] = h16(c->r[23] + 2);
            c->r[5] = c->r[30]; c->r[6] = c->r[16]; c->r[8] = 0xFFFFFFFFu; c->r[9] = 0xE;
            c->r[31] = 0x088E6C60u; f_0880E788(c);
            ARG(0) = (uint32_t)((int32_t)c->r[20] >> (c->r[18] & 31)) & 1;
            c->r[16] = *W(sp + 76);
            if (ARG(0) != 0) break;           /* out at this level */
            ARG(0) = c->r[18] + 1;
            if (c->r[18] == c->r[19]) {
                /* the winner: the trophy above */
                c->r[5] = c->r[17] + 4; c->r[6] = c->r[16] - 0x20; ARG(0) = 0;
                c->r[31] = 0x088E6C88u; f_0880A838(c);
                ARG(0) = c->r[18] + 1;
            }
            c->r[18] = h16(ARG(0));
            ARG(0) = (int32_t)c->r[18] < 4;
            int more = ARG(0) != 0;
            ARG(0) = c->r[18] + c->r[18];
            if (!more) break;
        }
        /* the red lines grown so far, while the team's results last */
        c->r[19] = 0;
        c->r[22] = 0;
        ARG(0) = *W(sp + 44);
        for (;;) {
            c->r[30] = *W(sp + 48);
            ARG(0) += c->r[22];
            c->r[30] = ARG(0) + c->r[30];
            if (c->r[22] == 0) {
                ARG(0) = (uint32_t)S8(c->r[30]);
                int none = (int32_t)ARG(0) <= 0;
                ARG(0) = 0x08B00000u;
                if (none) goto name;
            }
            c->r[5] = *W(sp + 36);
            ARG(0) = c->r[22] + c->r[22];
            c->r[6] = *W(sp + 32);
            c->r[5] = ARG(0) + c->r[5];
            c->r[8] = (uint32_t)S16(c->r[5]);
            ARG(0) += c->r[6];
            c->r[18] = (uint32_t)S16(c->r[5] + 2);
            c->r[5] = (uint32_t)S16(ARG(0));
            ARG(0) = (uint32_t)S16(ARG(0) + 2);
            c->r[17] = h16(c->r[5] + 0x70);
            c->r[21] = h16(ARG(0) + 0x70);
            c->r[5] += 0x70;
            ARG(0) += 0x70;
            c->r[7] = c->r[8] - c->r[18];
            c->r[23] = c->r[17] - c->r[21];
            c->r[16] = h16(c->r[7]);
            c->r[20] = h16(c->r[23]);
            ARG(0) = (uint32_t)S16(BR_GROW);
            if ((int32_t)c->r[16] < 0) { c->r[5] = 0 - c->r[16]; c->r[16] = h16(c->r[5]); }
            c->r[5] = (int32_t)c->r[19] < (int32_t)ARG(0);
            if ((int32_t)c->r[20] < 0) {
                c->r[5] = 0 - c->r[20];
                c->r[20] = h16(c->r[5]);
                c->r[5] = (int32_t)c->r[19] < (int32_t)ARG(0);
            }
            {
                /* the across part */
                int left = c->r[5] != 0;
                c->r[5] = c->r[17] - 2;
                if (left) {
                    ARG(0) -= c->r[19];
                    c->r[9] = h16(c->r[5]);
                    c->r[6] = (int32_t)ARG(0) < (int32_t)c->r[16];
                    if (c->r[6] != 0) {
                        ARG(0) = (int32_t)c->r[7] <= 0 ? h16(c->r[8] + ARG(0)) : h16(c->r[8] - ARG(0));
                        c->r[18] = ARG(0);
                    }
                    c->r[6] = h16(c->r[18] + 3);
                    c->r[5] = c->r[17] + 3;
                    ARG(0) = h16(c->r[8] - 2);
                    c->r[7] = h16(c->r[5]);
                    c->r[5] = c->r[9];
                    c->r[9] = 0xE;
                    c->r[8] = 0xFFFF0000u;
                    c->r[31] = 0x088E6DC0u; f_0880E788(c);
                }
            }
            c->r[19] = h16(c->r[19] + c->r[16]);
            ARG(0) = (uint32_t)S8(c->r[30]);
            if ((int32_t)ARG(0) > 0) {
                /* the up part, once it has won this level */
                ARG(0) = (uint32_t)S16(BR_GROW);
                c->r[5] = (int32_t)c->r[19] < (int32_t)ARG(0);
                int left = c->r[5] != 0;
                c->r[5] = c->r[17] - 2;
                if (left) {
                    ARG(0) -= c->r[19];
                    c->r[8] = h16(c->r[5]);
                    c->r[6] = (int32_t)ARG(0) < (int32_t)c->r[20];
                    if (c->r[6] != 0) {
                        ARG(0) = (int32_t)c->r[23] <= 0 ? h16(c->r[17] + ARG(0)) : h16(c->r[17] - ARG(0));
                        c->r[21] = ARG(0);
                    }
                    c->r[6] = h16(c->r[18] + 3);
                    c->r[5] = c->r[21] + 3;
                    ARG(0) = h16(c->r[18] - 2);
                    c->r[7] = h16(c->r[5]);
                    c->r[5] = c->r[8];
                    c->r[9] = 0xE;
                    c->r[8] = 0xFFFF0000u;
                    c->r[31] = 0x088E6E54u; f_0880E788(c);
                }
                c->r[19] = h16(c->r[19] + c->r[20]);
            }
            ARG(0) = (uint32_t)S16(sp + 40);
            ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[19];
            if (ARG(0) != 0) *H(sp + 40) = (uint16_t)c->r[19];
            ARG(0) = (uint32_t)S8(c->r[30]);
            {
                int out = (int32_t)ARG(0) <= 0;
                ARG(0) = 0x08B00000u;
                if (out) break;
            }
            c->r[22] = h16(c->r[22] + 1);
            ARG(0) = (int32_t)c->r[22] < 4;
            if (ARG(0) == 0) { ARG(0) = 0x08B00000u; break; }
            ARG(0) = *W(sp + 44);
        }
name:
        /* the team's name box and name */
        c->r[18] = h16(h16((uint32_t)S16(0x08B03F80u) - 8) + 0x70);
        ARG(0) = 0x08A40000u;
        ARG(0) = (uint32_t)S16(BR_X) + 0xFFFFFF66u;
        c->r[17] = h16(ARG(0));
        c->r[31] = 0x088E6ECCu; f_088DD124(c);
        c->r[7] = h16(c->r[17] - 3);
        c->r[8] = h16(c->r[17] + 0x93);
        c->r[9] = h16(c->r[18] + 0x11);
        ARG(0) = h16(c->r[18] - 1);
        c->r[5] = *W(sp + 52);
        {
            uint32_t colour = c->r[5] != c->r[2] ? 0xA0000000u : 0xA0800000u;
            uint32_t ra = c->r[5] != c->r[2] ? 0x088E6F54u : 0x088E6F28u;
            c->r[5] = ARG(0);
            c->r[6] = colour;
            ARG(0) = c->r[7];
            c->r[10] = colour + 0x80;
            c->r[6] = c->r[8];
            c->r[7] = c->r[9];
            c->r[8] = c->r[10];
            c->r[9] = 0xE;
            c->r[31] = ra; f_0880E788(c);
        }
        c->r[16] = 0;
        c->r[31] = 0x088E6F5Cu; f_088DD124(c);
        ARG(0) = *W(sp + 52);
        if (ARG(0) == c->r[2]) c->r[16] = 0xA;
        c->r[19] = *W(sp + 60);
        c->r[5] = (uint32_t)S16(sp + 56);
        ARG(0) = c->r[19]; c->r[6] = c->r[17]; c->r[7] = c->r[18]; c->r[8] = 0x10; c->r[9] = c->r[16];
        c->r[31] = 0x088E6F88u; f_088E4B5C(c);
        ARG(0) = h16((uint32_t)S16(sp + 64) + 1);
        c->r[5] = (int32_t)ARG(0) < 8;
        *H(sp + 64) = (uint16_t)ARG(0);
    } while (c->r[5] != 0);
    /* the growth: on by one while 0x08A3F26E is set, stopping at the longest line */
    c->r[5] = *B(c->r[19] + 39);
    c->r[6] = 0x08A40000u;
    ARG(0) = (uint32_t)S16(BR_GROW);
    if (c->r[5] != 0) { c->r[5] = 1; c->r[7] = 0x08A40000u; *B(BR_HOLD) = 1; }
    c->r[5] = (uint32_t)S16(sp + 40);
    c->r[8] = (int32_t)ARG(0) < (int32_t)c->r[5];
    c->r[7] = 0x08A40000u;
    if (c->r[8] == 0) {
        *H(BR_GROW) = (uint16_t)c->r[5];
        *B(BR_HOLD) = 0;
    } else {
        c->r[5] = (uint32_t)S8(BR_HOLD);
        ARG(0) += 1;
        if (c->r[5] != 0) *H(BR_GROW) = (uint16_t)ARG(0);
    }
    c->r[16] = *W(sp + 80);
    c->r[17] = *W(sp + 84);
    c->r[18] = *W(sp + 88);
    c->r[19] = *W(sp + 92);
    c->r[20] = *W(sp + 96);
    c->r[21] = *W(sp + 100);
    c->r[22] = *W(sp + 104);
    c->r[23] = *W(sp + 108);
    c->r[30] = *W(sp + 112);
    c->r[31] = *W(sp + 116);
    c->r[29] += 0x80;
}
#undef BR_X
#undef BR_W
#undef BR_GROW
#undef BR_HOLD
