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
void f_08888EE4(Cpu *c);

/* (o): the pause BUTTON CONFIG green bar (object kind 3 type 5), once a frame (o +124 its
 * context: +0..+2 the rows of its three groups, +4 the group, +5 its state; o +102 the group
 * shown, +98 the flash level, +94 its timer): placed on its group's row (the 0x08A2620C /
 * 0x08A2623C / 0x08A2626C row tables, 4 bytes a row: x, y), its alpha (+136) 0x40 + half the
 * flash, the flash going down for 50 frames and up for 50 (a 101-frame cycle); it goes
 * (0x08888EE4) in TRAINING once 0x0950FF40 is 1, when 0x0950FF4A is not 3, when its group is
 * not the context's, or when the context's state is 0. exsetting.c moves the bar onto its own
 * rows. A 0x20 frame keeping s0..s2 and ra. */
SFA_FUNC_WRAPPED(08888CC0, config_green_bar, exsetting_config_green_bar) {
    c->r[29] -= 0x20;
    uint32_t sp = c->r[29];
    *W(sp + 16) = c->r[16];
    uint32_t o = ARG(0);
    c->r[16] = o;
    *W(sp + 20) = c->r[17];
    c->r[17] = *W(o + 124);
    uint32_t ctx = c->r[17];
    ARG(0) = (uint32_t)S8(ctx) << 1;
    c->r[5] = (uint32_t)S8(ctx + 1) << 1;
    c->r[6] = (uint32_t)S8(ctx + 2) << 1;
    c->r[7] = (uint32_t)S16(o + 102);
    c->r[9] = *H(o + 98);
    c->r[8] = 2;
    c->r[10] = (uint32_t)S16(o + 94);
    *W(sp + 24) = c->r[18];
    *W(sp + 28) = c->r[31];
    c->r[18] = 0x09510000u;
    /* on the group's row */
    if (c->r[7] == 0) {
        c->r[5] = 0x08A2620Cu;
        ARG(0) = ARG(0) + ARG(0) + c->r[5];
    } else {
        int one = c->r[7] == 1;
        ARG(0) = c->r[5] + c->r[5];
        if (one) { c->r[5] = 0x08A2623Cu; ARG(0) += c->r[5]; }
        else {
            int two = c->r[7] == c->r[8];
            ARG(0) = c->r[9] & 0xFF;
            if (!two) goto alpha;
            c->r[5] = 0x08A2626Cu;
            ARG(0) = c->r[6] + c->r[6] + c->r[5];
        }
    }
    c->r[5] = *H(ARG(0));
    *H(o + 6) = (uint16_t)c->r[5];
    ARG(0) = *H(ARG(0) + 2);
    *H(o + 10) = (uint16_t)ARG(0);
    ARG(0) = c->r[9] & 0xFF;
alpha:
    c->r[5] = (uint32_t)((int32_t)ARG(0) >> 1) >> 31;
    ARG(0) = (uint32_t)((int32_t)(ARG(0) + c->r[5]) >> 1) + 0x40;
    *B(o + 136) = (uint8_t)ARG(0);
    /* the flash: down for 50 frames, up for 50 */
    if ((int32_t)c->r[10] < 50) {
        ARG(0) = c->r[9] - 5;
        *H(o + 98) = (uint16_t)ARG(0);
    } else if ((int32_t)c->r[10] >= 51) {
        ARG(0) = c->r[9] + 5;
        *H(o + 98) = (uint16_t)ARG(0);
    }
    ARG(0) = c->r[10] + 1;
    c->r[5] = ARG(0) << 16;
    *H(o + 94) = (uint16_t)ARG(0);
    ARG(0) = (int32_t)c->r[5] >> 16 < 101;
    if (ARG(0) == 0) *H(o + 94) = 0;
    /* when it goes */
    ARG(0) = (uint32_t)S8(0x08E75982u);
    {
        int training = ARG(0) == c->r[8];
        ARG(0) = c->r[18] - 192;
        if (training) {
            ARG(0) = *B(c->r[18] - 192);
            c->r[5] = 1;
            int on = ARG(0) == c->r[5];
            ARG(0) = c->r[18] - 192;
            if (on) {
                ARG(0) = o; c->r[31] = 0x08888E10u; f_08888EE4(c);
                ARG(0) = c->r[18] - 192;
            }
        }
    }
    ARG(0) = *B(ARG(0) + 10);
    c->r[5] = 3;
    if (ARG(0) != c->r[5]) { ARG(0) = o; c->r[31] = 0x08888E2Cu; f_08888EE4(c); }
    ARG(0) = (uint32_t)S8(ctx + 4);
    c->r[5] = (uint32_t)S16(o + 102);
    if (ARG(0) != c->r[5]) { ARG(0) = o; c->r[31] = 0x08888E44u; f_08888EE4(c); }
    ARG(0) = (uint32_t)S8(ctx + 5);
    if (ARG(0) == 0) { ARG(0) = o; c->r[31] = 0x08888E58u; f_08888EE4(c); }
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[18] = *W(sp + 24);
    c->r[31] = *W(sp + 28);
    c->r[29] += 0x20;
}
