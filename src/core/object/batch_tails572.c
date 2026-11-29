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
void f_0880B6CC(Cpu *c); void f_088331E4(Cpu *c); void f_08833220(Cpu *c); void f_08837690(Cpu *c);
void f_0887C4CC(Cpu *c); void f_08887AFC(Cpu *c); void f_088D465C(Cpu *c); void f_088D48E8(Cpu *c);
void f_088D4A38(Cpu *c); void f_088D4AE4(Cpu *c); void f_088D5310(Cpu *c);

/* (s, arg): an options screen with five entries in 0x09525DA0. On the list page (+6 0) the
 * input object (0x09525DF0) confirms (0x088331E4: the page opens, sound 0x39) or backs out
 * (0x08833220: entry 4, sound 0x2F), and its directions (+12) move the cursor +8 around the
 * entries' layout (sound 0x38); on an entry's page its handler runs (0x088D465C, 0x088D5310,
 * 0x088D48E8, 0x088D4A38, 0x088D4AE4). Then the help line +40 takes the 0x08A3E810 text of the
 * +45 / +46 item when its 0x08A3E850 bit is set in +16 (else -1), and 0x08837690, 0x08887AFC,
 * 0x0880B6CC draw. The compare register (at) keeps the last entry tested. A 0x20 frame keeping
 * s0..s2. */
SFA_FUNC(088D4F60, options_five_entries) {
    c->r[29] -= 0x20;
    uint32_t sp = c->r[29];
    *W(sp + 16) = c->r[16];
    uint32_t s = ARG(0), arg = c->r[5];
    c->r[6] = *H(s + 6);
    const uint32_t O = 0x09525DA0u, input = 0x09525DF0u;
    c->r[16] = O;
    *W(sp + 20) = c->r[17];
    c->r[17] = s;
    *W(sp + 24) = c->r[18];
    *W(sp + 28) = c->r[31];
    ARG(0) = arg;
    uint32_t cur;
    if (c->r[6] == 0) {
        c->r[18] = 0x09520000u;
        ARG(0) = *W(input); c->r[5] = 0;
        c->r[31] = 0x088D4F9Cu; f_088331E4(c);
        if (c->r[2] != 0) {
            c->r[5] = (uint32_t)*H(s + 6) + 1;
            *H(s + 6) = (uint16_t)c->r[5];
            ARG(0) = 0; c->r[5] = 0x39; c->r[6] = 0xC0;
            c->r[31] = 0x088D4FC0u; f_0887C4CC(c);
            goto help;
        }
        ARG(0) = *W(input);
        c->r[31] = 0x088D4FD0u; f_08833220(c);
        ARG(0) = 4;
        if (c->r[2] != 0) {
            *H(s + 8) = 4;
            ARG(0) = 0; c->r[5] = 0x2F; c->r[6] = 0xC0;
            c->r[31] = 0x088D4FECu; f_0887C4CC(c);
            goto help;
        }
        cur = *H(s + 8);
        c->r[5] = cur;
        ARG(0) = cur < 5;
        if (ARG(0) == 0) goto help;
        uint32_t dirs = *W(*W(input) + 12);
        c->r[18] = dirs;
        c->r[1] = cur + 1 < 4 ? cur + 1 : 4;
        if (cur == 0) c->r[1] = 4;
        /* The entries' layout: for each entry the moves by direction bit (1, 2, 4, 8 tried in
         * the order listed), -1 none. */
        static const struct { uint32_t bit[3]; int32_t to[3]; uint32_t ra[3]; uint32_t none; } nav[5] = {
            { { 1, 0, 0 }, { 1, -1, -1 }, { 0x088D5050u, 0, 0 }, 1 },
            { { 2, 4, 0 }, { 0, 2, -1 }, { 0x088D5078u, 0x088D50A0u, 0 }, 2 },
            { { 2, 4, 8 }, { 0, 3, 1 }, { 0x088D50C8u, 0x088D50F4u, 0x088D511Cu }, 1 },
            { { 2, 1, 8 }, { 0, 4, 2 }, { 0x088D5144u, 0x088D5170u, 0x088D5198u }, 2 },
            { { 2, 8, 0 }, { 3, 2, -1 }, { 0x088D51C4u, 0x088D51ECu, 0 }, 2 },
        };
        int moved = 0;
        for (int k = 0; k < 3 && nav[cur].to[k] >= 0; k++) {
            ARG(0) = dirs & nav[cur].bit[k];
            if (ARG(0) != 0) {
                *H(s + 8) = (uint16_t)nav[cur].to[k];
                ARG(0) = 0; c->r[5] = 0x38; c->r[6] = 0xC0;
                c->r[31] = nav[cur].ra[k]; f_0887C4CC(c);
                moved = 1;
                break;
            }
        }
        if (!moved) ARG(0) = nav[cur].none;
        goto help;
    }
    cur = *H(s + 8);
    c->r[5] = cur;
    c->r[6] = cur < 5;
    if (c->r[6] == 0) goto help;
    c->r[1] = cur == 0 ? 4 : cur + 1 < 4 ? cur + 1 : 4;
    {
        static void (*const page[5])(Cpu *) = { f_088D465C, f_088D5310, f_088D48E8, f_088D4A38, f_088D4AE4 };
        static const uint32_t ra[5] = { 0x088D5234u, 0x088D5248u, 0x088D525Cu, 0x088D5270u, 0x088D5284u };
        ARG(0) = s; c->r[5] = arg;
        c->r[31] = ra[cur]; page[cur](c);
    }
help:
    {
        int32_t item = S8(O + 45) * 3 + S8(O + 46);
        ARG(0) = (uint32_t)item;
        c->r[6] = *W(O + 16);
        c->r[7] = 1;
        c->r[5] = c->r[6] & (1u << (*B(0x08A3E850u + (uint32_t)item) & 31));
        if (c->r[5] != 0) {
            c->r[5] = 0x08A3E810u;
            ARG(0) = (uint32_t)S16(0x08A3E810u + ((uint32_t)item << 1));
            *H(O + 40) = (uint16_t)ARG(0);
        } else {
            c->r[5] = 0x08A40000u;
            ARG(0) = 0xFFFFFFFFu;
            *H(O + 40) = 0xFFFF;
        }
    }
    c->r[31] = 0x088D52E8u; f_08837690(c);
    c->r[31] = 0x088D52F0u; f_08887AFC(c);
    c->r[31] = 0x088D52F8u; f_0880B6CC(c);
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[18] = *W(sp + 24);
    c->r[31] = *W(sp + 28);
    c->r[29] += 0x20;
}
