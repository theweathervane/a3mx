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
void f_088231C8(Cpu *c); void f_088D55F8(Cpu *c); void f_088D561C(Cpu *c); void f_088D5640(Cpu *c);

/* (t): one kind of select screen display task: while the game's +196 bit 0x80 holds, its timer
 * (+82) runs by 0x80 up to 2560 and wraps, and its step (+4) handler from the 0x08A2BC40 table
 * runs (a0 the task, a1 its +92); otherwise the task ends (0x088231C8). selectscreen.c keeps
 * each player on its own side in Dramatic Battle. A 0x20 frame keeping ra. */
SFA_FUNC_WRAPPED(088A8404, select_display_task, selectscreen_own_side) {
    c->r[29] -= 0x20;
    uint32_t t = ARG(0);
    c->r[5] = (uint32_t)S8(0x08E759D4u) & 0x80;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[31] = 0x088A847Cu; f_088231C8(c);
    } else {
        c->r[5] = (uint32_t)S16(t + 82) + 0x80;
        c->r[6] = c->r[5] << 16;
        *H(t + 82) = (uint16_t)c->r[5];
        c->r[5] = (int32_t)c->r[6] >> 16 < 2560;
        if (c->r[5] == 0) *H(t + 82) = 0;
        c->r[5] = (uint32_t)*B(t + 4) << 2;
        c->r[7] = 0x08A2BC40u;
        c->r[6] = *W(t + 92);
        c->r[5] += c->r[7];
        c->r[7] = *W(c->r[5]);
        c->r[5] = c->r[6];
        c->r[31] = 0x088A8468u; rt_call_indirect(c, c->r[7]);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (menu, rows, pads): a vertical list menu's cursor (menu +46) moved by the pads named in the
 * pads mask (1 / 2 / 4: the three pads' held +12 / +56 / +100 and their direction repeats
 * +20 / +64 / +108): 8 up, 4 down (0x088D55F8 each), held within the rows (wrapping to the
 * last below 0, to 0 past the end). 0x100 backs out (0x088D5640, -1), 0x80 chooses (0x088D561C,
 * 1), else 0. netplay.c hosts Dramatic Battle by itself. A 0x10 frame keeping s0..s2 and ra. */
SFA_FUNC_WRAPPED(088DD5D0, list_menu_cursor, netplay_list_menu) {
    c->r[29] -= 0x10;
    uint32_t sp = c->r[29];
    *W(sp) = c->r[16];
    c->r[16] = c->r[5];
    c->r[5] = c->r[6] & 0xFF;
    *W(sp + 4) = c->r[17];
    *W(sp + 8) = c->r[18];
    c->r[17] = ARG(0);
    c->r[18] = 0;
    c->r[6] = c->r[5] & 1;
    *W(sp + 12) = c->r[31];
    uint32_t m = c->r[17];
    ARG(0) = (uint32_t)S8(m + 46);
    if (c->r[6] != 0) {
        c->r[6] = 0x08E75BA0u;
        c->r[7] = *W(c->r[6] + 20);
        c->r[18] = *W(c->r[6] + 12);
        c->r[6] = c->r[7] & 0xF;
        c->r[18] |= c->r[6];
    }
    c->r[6] = c->r[5] & 2;
    {
        int p2 = c->r[6] != 0;
        c->r[6] = 0x08E70000u;
        if (p2) {
            c->r[6] = 0x08E75BA0u;
            c->r[7] = *W(c->r[6] + 56);
            c->r[6] = *W(c->r[6] + 64);
            c->r[18] = c->r[7] | c->r[18];
            c->r[6] &= 0xF;
            c->r[18] |= c->r[6];
        }
    }
    c->r[5] &= 4;
    {
        int p3 = c->r[5] != 0;
        c->r[5] = c->r[18] & 8;
        if (p3) {
            c->r[5] = 0x08E75BA0u;
            c->r[6] = *W(c->r[5] + 100);
            c->r[5] = *W(c->r[5] + 108);
            c->r[18] = c->r[6] | c->r[18];
            c->r[5] &= 0xF;
            c->r[18] |= c->r[5];
            c->r[5] = c->r[18] & 8;
        }
    }
    {
        int up = c->r[5] != 0;
        c->r[5] = c->r[18] & 4;
        if (up) {
            ARG(0) -= 1;
            *B(m + 46) = (uint8_t)ARG(0);
            c->r[31] = 0x088DD67Cu; f_088D55F8(c);
            ARG(0) = (uint32_t)S8(m + 46);
            c->r[5] = c->r[18] & 4;
        }
    }
    if (c->r[5] != 0) {
        ARG(0) += 1;
        *B(m + 46) = (uint8_t)ARG(0);
        c->r[31] = 0x088DD698u; f_088D55F8(c);
        ARG(0) = (uint32_t)S8(m + 46);
    }
    {
        int neg = (int32_t)ARG(0) < 0;
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[16];
        if (neg) {
            ARG(0) = c->r[16] - 1;
            *B(m + 46) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)S8(m + 46);
            ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[16];
        }
    }
    if (ARG(0) == 0) *B(m + 46) = 0;
    ARG(0) = c->r[18] & 0x100;
    {
        int back = ARG(0) != 0;
        ARG(0) = c->r[18] & 0x80;
        if (back) {
            c->r[31] = 0x088DD6FCu; f_088D5640(c);
            c->r[2] = 0xFFFFFFFFu;
        } else if (ARG(0) != 0) {
            c->r[31] = 0x088DD6D8u; f_088D561C(c);
            c->r[2] = 1;
        } else c->r[2] = 0;
    }
    c->r[16] = *W(sp);
    c->r[17] = *W(sp + 4);
    c->r[18] = *W(sp + 8);
    c->r[31] = *W(sp + 12);
    c->r[29] += 0x10;
}

/* (f): a fighter's newly pressed buttons, one bit each (0x10..0x200, 0x4000, 0x8000 -> bits 0..7):
 * in TRAINING (0x08E75982 2) its own +362 less +364, else its pad's (+775: 0..2) presses at
 * 0x08E75BAC / 0x08E75BD8 / 0x08E75C04; none for no pad. playercfg.c adds L2 / R2. */
SFA_FUNC_WRAPPED(08867794, fighter_new_presses, playercfg_new_presses) {
    uint32_t f = ARG(0);
    c->r[6] = (uint32_t)S8(0x08E75982u);
    c->r[5] = 2;
    c->r[2] = 0;
    if (c->r[6] == c->r[5]) {
        c->r[5] = *H(f + 364);
        ARG(0) = *H(f + 362);
        c->r[5] = ~c->r[5];
        ARG(0) = (ARG(0) & c->r[5]) & 0xFFFF;
        c->r[5] = ARG(0) & 0x10;
    } else {
        ARG(0) = (uint32_t)S8(f + 775);
        if ((int32_t)ARG(0) > 0) {
            int one = (int32_t)ARG(0) < 2;
            ARG(0) = (int32_t)ARG(0) < 3;
            if (one) ARG(0) = *W(0x08E75BD8u) & 0xFFFF;
            else if (ARG(0) != 0) ARG(0) = *W(0x08E75C04u) & 0xFFFF;
            else { c->r[5] = ARG(0) & 0x10; goto bits; }
            c->r[5] = ARG(0) & 0x10;
        } else if ((int32_t)ARG(0) < 0) {
            c->r[5] = ARG(0) & 0x10;
        } else {
            ARG(0) = *W(0x08E75BACu) & 0xFFFF;
            c->r[5] = ARG(0) & 0x10;
        }
    }
bits:
    /* one bit each, a1 the last button tested as the original leaves it */
    if (c->r[5] != 0) c->r[2] = 1;
    {
        static const uint32_t pad[6] = { 0x20, 0x40, 0x80, 0x100, 0x200, 0x4000 };
        for (int i = 0; i < 6; i++) {
            c->r[5] = ARG(0) & pad[i];
            if (c->r[5] != 0) c->r[2] = (c->r[2] | (2u << i)) & 0xFF;
        }
    }
    ARG(0) &= 0x8000;
    if (ARG(0) != 0) c->r[2] = (c->r[2] | 0x80) & 0xFF;
}
