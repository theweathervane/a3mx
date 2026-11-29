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
void f_08821044(Cpu *c); void f_08821330(Cpu *c); void f_08821424(Cpu *c); void f_088214E8(Cpu *c);
void f_088215C4(Cpu *c); void f_0882196C(Cpu *c); void f_088219B0(Cpu *c); void f_08822EAC(Cpu *c);
void f_0882E1A0(Cpu *c); void f_088356E8(Cpu *c); void f_088397B0(Cpu *c); void f_0883B448(Cpu *c);
void f_0883B498(Cpu *c); void f_0883B4F0(Cpu *c); void f_0883CE48(Cpu *c); void f_08852F40(Cpu *c);
void f_088616EC(Cpu *c); void f_08861848(Cpu *c); void f_08862004(Cpu *c); void f_08864888(Cpu *c);
void f_0886B0AC(Cpu *c); void f_0886B68C(Cpu *c); void f_0886B880(Cpu *c); void f_0886B954(Cpu *c);
void f_0886CC70(Cpu *c); void f_0886DEC8(Cpu *c); void f_0886E3CC(Cpu *c); void f_0887684C(Cpu *c);
void f_08876998(Cpu *c); void f_0887C408(Cpu *c); void f_0887C4CC(Cpu *c); void f_0887DD30(Cpu *c);
void f_0887DEE4(Cpu *c); void f_088BEF10(Cpu *c); void f_088BEF48(Cpu *c); void f_088CBA6C(Cpu *c);
void f_088D2DBC(Cpu *c); void f_088D2E04(Cpu *c); void f_088D35D0(Cpu *c); void f_088D36D0(Cpu *c);
void f_088D3960(Cpu *c); void f_088D3EC0(Cpu *c); void f_08956840(Cpu *c); void f_08956880(Cpu *c);
void f_0895768C(Cpu *c); void f_08957704(Cpu *c); void f_08971BE8(Cpu *c); void f_08971DA8(Cpu *c);
void f_089808B8(Cpu *c); void f_089A9ED0(Cpu *c); void f_089AA05C(Cpu *c); void f_089AA2CC(Cpu *c);
void f_089CF024(Cpu *c); void f_089CF0A4(Cpu *c);

/* (obj): its +16 wait; at the end 0x0887C4CC (0, 0x3D, 0xC0) and 0x088397B0 for the side picked by
 * +53 bit 0, its result into 0x08B01F61: set (not -1) 0x0883B448, +16 30 and the step (+8) on; else
 * by 0x09517DFC 0x0883B498 or 0x0883B4F0 and step 5. */
SFA_FUNC(0883A9FC, wait_side_b448) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 16);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] -= 1;
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 16) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    if (ARG(0) != 0) goto done;
    ARG(0) = (uint32_t)S8(c->r[16] + 53) & 1;
    ARG(0) = ARG(0) != 0 ? 0x092E3EA0u : 0x092E4338u;
    c->r[17] = ARG(0);
    ARG(0) = 0;
    c->r[5] = 0x3D; c->r[6] = 0xC0; c->r[31] = 0x0883AA60u; f_0887C4CC(c);
    ARG(0) = c->r[17]; c->r[31] = 0x0883AA68u; f_088397B0(c);
    ARG(0) = 0x08B01F60u;
    *B(ARG(0) + 1) = (uint8_t)c->r[2];
    ARG(0) = (uint32_t)S8(ARG(0) + 1);
    c->r[5] = 0xFFFFFFFFu;
    {
        int none = ARG(0) == c->r[5];
        ARG(0) = 0x09510000u;
        if (!none) {
            c->r[31] = 0x0883AA8Cu; f_0883B448(c);
            ARG(0) = *H(c->r[16] + 8);
            c->r[5] = 0x1E;
            *H(c->r[16] + 16) = (uint16_t)c->r[5];
            ARG(0) += 1;
            *H(c->r[16] + 8) = (uint16_t)ARG(0);
            goto done;
        }
    }
    ARG(0) = 0x09517A78u;
    ARG(0) = (uint32_t)S8(ARG(0) + 900);
    if (ARG(0) == 0) { c->r[31] = 0x0883AABCu; f_0883B498(c); }
    else { c->r[31] = 0x0883AACCu; f_0883B4F0(c); }
    ARG(0) = 5;
    *H(c->r[16] + 8) = (uint16_t)ARG(0);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (a, b): b's +2 from a's +24 less 1, copied to the side's (by 0x08E75945 bit 0) +386; then the
 * side's +338 stepped round (negative: 4 -> 0x12, 6 -> 0x14, 0x13 -> 0x11; else 0x12 -> 4, 0x14 ->
 * 6) into its +448/+338 and b's +1; then 0x0883CE48 (b). */
SFA_FUNC(0883CD5C, side_cycle_ce48) {
    c->r[29] -= 0x20;
    c->r[6] = 0x08E75910u;
    c->r[6] = (uint32_t)S8(c->r[6] + 53);
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] &= 1;
    c->r[6] = c->r[6] != 0 ? 0x092E3EA0u : 0x092E4338u;
    ARG(0) = (uint32_t)S8(ARG(0) + 24) - 1;
    *B(c->r[5] + 2) = (uint8_t)ARG(0);
    c->r[7] = (uint32_t)S8(c->r[5] + 2);
    ARG(0) = (uint32_t)S8(c->r[6] + 338);
    *B(c->r[6] + 386) = (uint8_t)c->r[7];
    c->r[7] = (uint32_t)S8(c->r[6] + 386);
    int st = 0;
    uint32_t v = 0;
    if ((int32_t)c->r[7] < 0) {
        c->r[7] = 6;
        if (ARG(0) == 4) { st = 1; v = 0x12; }
        else {
            c->r[7] = 0x13;
            if (ARG(0) == 6) { st = 1; v = 0x14; }
            else {
                int ne = ARG(0) != 0x13;
                ARG(0) = 0x11;
                if (!ne) { st = 1; v = 0x11; }
            }
        }
    } else {
        c->r[7] = 0x14;
        if (ARG(0) == 0x12) { st = 1; v = 4; }
        else {
            int ne = ARG(0) != 0x14;
            ARG(0) = 6;
            if (!ne) { st = 1; v = 6; }
        }
    }
    if (st) {
        ARG(0) = v;
        *B(c->r[6] + 448) = (uint8_t)v;
        *B(c->r[6] + 338) = (uint8_t)v;
        *B(c->r[5] + 1) = (uint8_t)v;
    }
    ARG(0) = c->r[5]; c->r[31] = 0x0883CE3Cu; f_0883CE48(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): unless the round is stopped or paused: on its first pass (+6 clear) 0x08852F40 and the +82
 * wait, at its end +6 set and a drift (x -0x4000 .., y 0x800); later, once +18 is below 64, reset
 * (step 1/0/0, +18 0x500, +22 0x58, x -8 .. 0x800, y 0x3000) and 0x08821044 each pass; then
 * 0x088219B0; always 0x088214E8 (0x180). */
SFA_FUNC(08853418, wait_drift_reset) {
    c->r[29] -= 0x20;
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[5] + 37);
    c->r[5] = (uint32_t)S8(c->r[5] + 52);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] | c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    int stopped = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!stopped) {
        ARG(0) = *B(c->r[16] + 6);
        if (ARG(0) == 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x08853458u; f_08852F40(c);
            ARG(0) = (uint32_t)S16(c->r[16] + 82);
            int wait = ARG(0) != 0;
            ARG(0) -= 1;
            if (wait) *H(c->r[16] + 82) = (uint16_t)ARG(0);
            else {
                ARG(0) = 1;
                *B(c->r[16] + 6) = (uint8_t)ARG(0);
                ARG(0) = 0xFFFFC000u;
                *W(c->r[16] + 96) = 0;
                *W(c->r[16] + 104) = ARG(0);
                ARG(0) = 0x800;
                *W(c->r[16] + 100) = 0;
                *W(c->r[16] + 108) = ARG(0);
            }
        } else {
            ARG(0) = (uint32_t)S16(c->r[16] + 18);
            ARG(0) = (int32_t)ARG(0) < 64;
            int low = ARG(0) != 0;
            ARG(0) = 1;
            if (low) {
                *B(c->r[16] + 4) = (uint8_t)ARG(0);
                *B(c->r[16] + 6) = 0;
                ARG(0) = 0x500;
                *B(c->r[16] + 5) = 0;
                c->r[5] = 0x58;
                *H(c->r[16] + 18) = (uint16_t)ARG(0);
                *H(c->r[16] + 22) = (uint16_t)c->r[5];
                ARG(0) = 0xFFF80000u;
                c->r[5] = 0x800;
                *W(c->r[16] + 96) = ARG(0);
                ARG(0) = 0x3000;
                *W(c->r[16] + 104) = c->r[5];
                *W(c->r[16] + 100) = ARG(0);
                *W(c->r[16] + 108) = 0;
            }
            ARG(0) = c->r[16]; c->r[31] = 0x088534DCu; f_08821044(c);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x088534E4u; f_088219B0(c);
        ARG(0) = c->r[16];
    }
    c->r[5] = 0x180; c->r[31] = 0x088534F0u; f_088214E8(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): with its parent (+88) gone 0x088BEF48; else +1 set and 0x088BEF10, the first time (+4
 * clear) the step on, +24/+14 from the parent, then at the parent's floor with +86 5, +148 3, +84
 * from the 0x08A3B0F0 table by +78, +160 0xC0 and +161..+163 cleared. */
SFA_FUNC(088BEE30, follow_parent_ef10) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 88);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[17]);
    *W(c->r[29] + 24) = c->r[31];
    {
        int live = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!live) { c->r[5] = c->r[17]; c->r[31] = 0x088BEE5Cu; f_088BEF48(c); goto done; }
    }
    c->r[5] = *B(c->r[16] + 4);
    {
        int later = c->r[5] != 0;
        ARG(0) = 1;
        if (later) {
            *B(c->r[16] + 1) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = c->r[17]; c->r[31] = 0x088BEEFCu; f_088BEF10(c);
            goto done;
        }
    }
    c->r[5] += 1;
    *B(c->r[16] + 4) = (uint8_t)c->r[5];
    *B(c->r[16] + 1) = (uint8_t)ARG(0);
    c->r[5] = *H(c->r[17] + 24);
    ARG(0) = c->r[16];
    *H(c->r[16] + 24) = (uint16_t)c->r[5];
    c->r[6] = *B(c->r[17] + 14);
    c->r[5] = c->r[17];
    *B(c->r[16] + 14) = (uint8_t)c->r[6]; c->r[31] = 0x088BEE98u; f_088BEF10(c);
    ARG(0) = (uint32_t)S16(c->r[17] + 132);
    *B(c->r[16] + 12) = 0;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *B(c->r[16] + 13) = 0;
    ARG(0) = 5;
    c->r[5] = (uint32_t)S8(c->r[16] + 78);
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    ARG(0) = c->r[5] + c->r[5];
    c->r[5] = 0x08A3B0F0u;
    c->r[6] = 3;
    *W(c->r[16] + 148) = c->r[6];
    ARG(0) += c->r[5];
    ARG(0) = *H(ARG(0));
    c->r[5] = 0xC0;
    *H(c->r[16] + 84) = (uint16_t)ARG(0);
    *B(c->r[16] + 160) = (uint8_t)c->r[5];
    *B(c->r[16] + 163) = 0;
    *B(c->r[16] + 162) = 0;
    *B(c->r[16] + 161) = 0;
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): the step (+128) on, flags and colours set (+36..+51 rows 0xA0/0x90/0x70/0x50), +12/+24 from
 * the 0x08A3C590/0x08A3C5A0 tables by +92, +14 0xA0, +26 30; then 0x088CBA6C. */
SFA_FUNC(088CB998, panel_colours_init) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 128) + 1;
    c->r[6] = 1;
    *B(ARG(0) + 128) = (uint8_t)c->r[5];
    c->r[5] = 7;
    *B(ARG(0) + 93) = (uint8_t)c->r[6];
    *B(ARG(0) + 55) = (uint8_t)c->r[5];
    *B(ARG(0) + 3) = 0;
    *B(ARG(0) + 56) = (uint8_t)c->r[6];
    c->r[5] = 0xA0;
    *B(ARG(0) + 2) = 0;
    *B(ARG(0) + 136) = (uint8_t)c->r[5];
    *B(ARG(0) + 54) = 0;
    *B(ARG(0) + 88) = 0;
    *W(ARG(0) + 4) = 0;
    *W(ARG(0) + 8) = 0;
    *B(ARG(0) + 36) = (uint8_t)c->r[5];
    *B(ARG(0) + 42) = (uint8_t)c->r[5];
    c->r[6] = 0x90;
    *B(ARG(0) + 48) = (uint8_t)c->r[5];
    *B(ARG(0) + 37) = (uint8_t)c->r[6];
    *B(ARG(0) + 43) = (uint8_t)c->r[6];
    c->r[5] = 0x70;
    *B(ARG(0) + 49) = (uint8_t)c->r[6];
    *B(ARG(0) + 38) = (uint8_t)c->r[5];
    *B(ARG(0) + 44) = (uint8_t)c->r[5];
    *B(ARG(0) + 50) = (uint8_t)c->r[5];
    c->r[6] = 0x50;
    c->r[5] = *B(ARG(0) + 92);
    *B(ARG(0) + 39) = (uint8_t)c->r[6];
    *B(ARG(0) + 45) = (uint8_t)c->r[6];
    *B(ARG(0) + 51) = (uint8_t)c->r[6];
    c->r[5] += c->r[5];
    c->r[6] = c->r[5] + 0x08A3C590u;
    c->r[6] = *H(c->r[6]);
    c->r[7] = 0x08A40000u;
    *H(ARG(0) + 12) = (uint16_t)c->r[6];
    c->r[6] = 0x08A3C5A0u;
    c->r[5] += c->r[6];
    c->r[5] = *H(c->r[5]);
    c->r[6] = 0xA0;
    *H(ARG(0) + 24) = (uint16_t)c->r[5];
    c->r[5] = 0x1E;
    *H(ARG(0) + 14) = (uint16_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 26) = (uint16_t)c->r[5]; c->r[31] = 0x088CBA60u; f_088CBA6C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 0x088356E8 (0x09510000) gives a row; +18/+22 from the 0x08A3D290 pair by +78; +84 from the
 * 0x08A3CF70 table (row * 17 + the 0x08A3CEC8 entry by row and 0x0950FF44 by +78, less 6), followed
 * once when bit 7 is set, plus 0x18; then 0x088215C4. */
SFA_FUNC(088D11D8, row_table_84) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x09510000u;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 0x0950FF40u; c->r[31] = 0x088D11F8u; f_088356E8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    c->r[6] = ARG(0) << 1;
    c->r[6] += c->r[6];
    c->r[5] = c->r[6] + 0x08A3D290u;
    c->r[6] = *H(c->r[5]);
    *H(c->r[16] + 18) = (uint16_t)c->r[6];
    c->r[5] = *H(c->r[5] + 2);
    c->r[6] = 0x08A40000u;
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    c->r[7] = c->r[2] << 2;
    c->r[5] = c->r[7] + 0x08A3CEC8u;
    c->r[6] = *B(c->r[17] + 4);
    c->r[5] = *W(c->r[5]);
    c->r[6] <<= 2;
    c->r[5] += c->r[6];
    ARG(0) = c->r[5] + ARG(0);
    ARG(0) = (uint32_t)S8(ARG(0));
    c->r[5] = c->r[2] << 4;
    ARG(0) = (ARG(0) - 6) & 0xFF;
    c->r[5] = c->r[2] + c->r[5];
    c->r[6] = c->r[5] + ARG(0);
    ARG(0) = 0x08A3CF70u;
    c->r[6] += ARG(0);
    c->r[6] = *B(c->r[6]);
    c->r[7] = c->r[6] & 0x80;
    if (c->r[7] != 0) {
        c->r[6] &= 0x7F;
        c->r[5] += c->r[6];
        ARG(0) = c->r[5] + ARG(0);
        c->r[6] = *B(ARG(0));
    }
    ARG(0) = c->r[6] + 0x18;
    *H(c->r[16] + 84) = (uint16_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x088D1298u; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): as 0x088FF990 but the state (+7) goes on when +77 is taken. */
SFA_FUNC(088FF898, hit_count_m4_on) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x5A; c->r[31] = 0x088FF8CCu; f_0886B68C(c);
        int set = c->r[2] != 0;
        ARG(0) = 5;
        if (set) goto step;
        ARG(0) = (uint32_t)S16(c->r[16] + 82);
        c->r[5] = *W(c->r[16] + 92);
        ARG(0) += 0x100;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = c->r[5];
        c->r[5] = 9; c->r[6] = 8; c->r[31] = 0x088FF8F4u; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 9; c->r[6] = 0xC; c->r[31] = 0x088FF904u; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x088FF90Cu; f_0886B880(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82) & 0xFF00;
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x088FF968u; f_08861848(c); goto done; }
    ARG(0) = *W(c->r[16] + 92);
    ARG(0) = (uint32_t)S8(ARG(0) + 698);
    {
        int clear = ARG(0) == 0;
        ARG(0) = 5;
        if (clear) goto step;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x088FF934u; f_0886B954(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x088FF980u; f_08861848(c); goto done; }
    ARG(0) = 5;
step:
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 4; c->r[31] = 0x088FF950u; f_088616EC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08956880; rising slowly (y below 2) with +838 clear it is set and move 0xF; else
 * falling (y negative) the state (+7) on, y -8, 0x0887C408 (+337, 0x20A), 0x0886E3CC (.., 4) for
 * itself and its owner from the 0x08A82F54 pair by +194 and move 7; then 0x08956840 and 0x08861848. */
SFA_FUNC(089549E4, fall_e3cc_7) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x089549FCu; f_08956880(c);
    ARG(0) = *W(c->r[16] + 100);
    c->r[5] = 0x20000;
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    {
        int slow = c->r[5] != 0;
        c->r[5] = c->r[16] + 0x334;
        if (slow) {
            c->r[6] = (uint32_t)S8(c->r[5] + 8);
            if (c->r[6] == 0) {
                ARG(0) = 1;
                *B(c->r[5] + 8) = (uint8_t)ARG(0);
                ARG(0) = c->r[16];
                c->r[5] = 0xF; c->r[31] = 0x08954ABCu; f_088616EC(c);
                goto done;
            }
        }
    }
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0xFFF80000u;
        *W(c->r[16] + 100) = ARG(0);
        ARG(0) = c->r[16];
        c->r[6] = 0x20A; c->r[31] = 0x08954A48u; f_0887C408(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 0x08A80000u;
        c->r[17] = 0x08A82F54u;
        ARG(0) += c->r[17];
        c->r[5] = *B(ARG(0));
        ARG(0) = c->r[16];
        c->r[6] = 4; c->r[31] = 0x08954A68u; f_0886E3CC(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = *W(c->r[16] + 92);
        ARG(0) += c->r[17];
        c->r[6] = *B(ARG(0) + 1);
        ARG(0) = c->r[5];
        c->r[5] = c->r[6];
        c->r[6] = 4; c->r[31] = 0x08954A88u; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 7; c->r[31] = 0x08954A94u; f_088616EC(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08954A9Cu; f_08956840(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08954AA4u; f_08861848(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): step 0: on 0x0895768C a hop (x 0x2000, mirrored when +3 bit 0 differs from the facing;
 * y 0x1C000 falling 0x1800) from the floor and the step on, then 0x088219B0; step 1: on 0x0895768C
 * the step on at the floor and 0x08957704 (0x18 + +3 bit 0), then 0x088219B0; always 0x08821424. */
SFA_FUNC(08957418, hop_then_7704) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1;
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0895743Cu; f_0895768C(c);
        if (c->r[2] != 0) {
            ARG(0) = *B(c->r[16] + 3);
            c->r[5] = 0x2000;
            *W(c->r[16] + 96) = c->r[5];
            c->r[5] = *B(c->r[16] + 11);
            ARG(0) &= 1;
            c->r[5] = ARG(0) ^ c->r[5];
            ARG(0) = *B(c->r[16] + 5);
            if (c->r[5] != 0) {
                c->r[5] = 0 - *W(c->r[16] + 96);
                *W(c->r[16] + 96) = c->r[5];
            }
            ARG(0) += 1;
            c->r[5] = (uint32_t)S16(c->r[16] + 132);
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
            ARG(0) = 0x1C000;
            c->r[5] = 0xFFFFE800u;
            *W(c->r[16] + 100) = ARG(0);
            *W(c->r[16] + 108) = c->r[5];
        }
        ARG(0) = c->r[16]; c->r[31] = 0x0895749Cu; f_088219B0(c);
    } else if (ARG(0) == c->r[5]) {
        ARG(0) = c->r[16]; c->r[31] = 0x089574B4u; f_0895768C(c);
        if (c->r[2] != 0) {
            ARG(0) = *B(c->r[16] + 5);
            c->r[5] = (uint32_t)S16(c->r[16] + 132);
            ARG(0) += 1;
            c->r[6] = *B(c->r[16] + 3);
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
            c->r[5] = (c->r[6] & 1) + 0x18;
            ARG(0) = c->r[16]; c->r[31] = 0x089574E4u; f_08957704(c);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x089574ECu; f_088219B0(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089574F4u; f_08821424(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): every 4th frame (+832) 0x0887DD30 (0x5D, 0x5E with +82 bit 3) and 0x0886E3CC (9, 4)
 * for its owner; then the +82 count: at its end +6 on, 0x0882E1A0, a push back (x -16 .., mirrored
 * when facing 0) and 0x0887DEE4 (0x20 or -0x20, 0). */
SFA_FUNC(08961F64, shake_then_push) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 832) + 1;
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    c->r[5] &= 3;
    *W(c->r[29] + 20) = c->r[31];
    *W(c->r[16] + 832) = c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = ARG(0) & 8;
        ARG(0) = c->r[5] != 0 ? 0x5E : 0x5D;
        c->r[5] = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x08961FACu; f_0887DD30(c);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 9; c->r[6] = 4; c->r[31] = 0x08961FBCu; f_0886E3CC(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 82);
    }
    ARG(0) -= 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *B(c->r[16] + 6);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 6) = (uint8_t)c->r[5]; c->r[31] = 0x08961FECu; f_0882E1A0(c);
        ARG(0) = 0xFFF00000u;
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = 0x10000;
        *W(c->r[16] + 104) = ARG(0);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = 0x20;
        if (c->r[5] == 0) {
            ARG(0) = 0x100000;
            *W(c->r[16] + 96) = ARG(0);
            ARG(0) = 0xFFFF0000u;
            *W(c->r[16] + 104) = ARG(0);
            ARG(0) = 0xFFFFFFE0u;
        }
        c->r[5] = (uint32_t)((int32_t)(ARG(0) << 16) >> 16);
        ARG(0) = c->r[16];
        c->r[6] = 0; c->r[31] = 0x08962030u; f_0887DEE4(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): the step (+4) on, 0x08971DA8, +9 2, +82 10; placed by its parent's (+88) 0x08821330 side
 * (+0x170 drifting right, or +0x10 drifting left for a parent facing 1), +22 0x20, y 0x20 up, +78
 * and +86 from the parent's +337, 0x08971BE8, +164 from the parent, 0x0882196C (0x08A8C940 word) and
 * 0x088215C4. */
SFA_FUNC(089704F0, place_from_parent) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    ARG(0) = *B(c->r[16] + 4) + 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0897051Cu; f_08971DA8(c);
    ARG(0) = 2;
    c->r[5] = 0xA;
    *B(c->r[16] + 9) = (uint8_t)ARG(0);
    *H(c->r[16] + 82) = (uint16_t)c->r[5];
    ARG(0) = c->r[17]; c->r[31] = 0x08970534u; f_08821330(c);
    c->r[5] = *B(c->r[17] + 11);
    ARG(0) = c->r[2];
    if (c->r[5] == 0) {
        c->r[5] = 0x8000;
        *W(c->r[16] + 96) = c->r[5];
        ARG(0) = (uint32_t)S16(ARG(0) + 18) + 0x170;
    } else {
        c->r[5] = 0xFFFF8000u;
        *W(c->r[16] + 96) = c->r[5];
        ARG(0) = (uint32_t)S16(ARG(0) + 18) + 0x10;
    }
    c->r[5] = 0x20;
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    ARG(0) = 0x200000;
    *W(c->r[16] + 100) = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[17] + 337);
    ARG(0) = c->r[16];
    *B(c->r[16] + 78) = (uint8_t)c->r[5]; c->r[31] = 0x08970588u; f_08971BE8(c);
    ARG(0) = (uint32_t)S8(c->r[17] + 337);
    c->r[5] = 0x08A90000u;
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    ARG(0) = *W(c->r[17] + 164);
    *W(c->r[16] + 164) = ARG(0);
    ARG(0) = 0x08A8C90Cu;
    c->r[5] = *W(ARG(0) + 52);
    ARG(0) = c->r[16]; c->r[31] = 0x089705B4u; f_0882196C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089705BCu; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): the step (+4) on, +9 cleared, +344 -1, +24/+86/+164 from its parent (+88), the 0x08A910E0
 * tables into +352/+356/+128/+200, 0x08876998, 0x089808B8, stopped and grounded, +78 from +346, +18
 * 60 back or on by facing and 0x0887684C (6). */
SFA_FUNC(089804F8, child_tables_init) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    c->r[5] = *W(c->r[16] + 88);
    ARG(0) += 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = 0xFFFFFFFFu;
    *B(c->r[16] + 9) = 0;
    *B(c->r[16] + 344) = (uint8_t)ARG(0);
    ARG(0) = *H(c->r[5] + 24);
    *H(c->r[16] + 24) = (uint16_t)ARG(0);
    ARG(0) = *H(c->r[5] + 86);
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    ARG(0) = *W(c->r[5] + 164);
    c->r[6] = 0x08A90000u;
    *W(c->r[16] + 164) = ARG(0);
    c->r[5] = 0x08A910E0u;
    *W(c->r[16] + 352) = c->r[5];
    *W(c->r[16] + 356) = 0x08A91100u;
    *W(c->r[16] + 128) = 0x08A9125Cu;
    ARG(0) = 0x08A91222u;
    *W(c->r[16] + 200) = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08980574u; f_08876998(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0898057Cu; f_089808B8(c);
    *B(c->r[16] + 73) = 0;
    *W(c->r[16] + 96) = 0;
    *W(c->r[16] + 100) = 0;
    ARG(0) = (uint32_t)S8(c->r[16] + 346);
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 108) = 0;
    c->r[5] = *B(c->r[16] + 11);
    *B(c->r[16] + 78) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    ARG(0) += c->r[5] != 0 ? 0x3C : 0xFFFFFFC4u;
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 6; c->r[31] = 0x089805C4u; f_0887684C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): unless +77 is set: +656 from +76 / 2, +100 down (at its end 1 and 0x0886CC70 (1)), the
 * +820 timer (every 6 frames an 0x08822EAC (0x44, 4) child with +88 and +78 from it, +96 up 2); then
 * the +82 count: at its end +656 cleared, the state (+7) on and move 0x52; else 0x08861848. */
SFA_FUNC(089965B4, spawn_count_52) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 76);
        c->r[5] = *W(c->r[16] + 100);
        ARG(0) = (uint32_t)((int32_t)ARG(0) >> 1);
        *B(c->r[16] + 656) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] - 1;
        *W(c->r[16] + 100) = ARG(0);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = 1;
            *W(c->r[16] + 100) = ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 1; c->r[31] = 0x089965FCu; f_0886CC70(c);
        }
        ARG(0) = *W(c->r[16] + 820) - 1;
        *W(c->r[16] + 820) = ARG(0);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = 5;
            *W(c->r[16] + 820) = ARG(0);
            ARG(0) = 0x44;
            c->r[5] = 4; c->r[31] = 0x08996620u; f_08822EAC(c);
            ARG(0) = c->r[2];
            if (ARG(0) != 0) {
                c->r[5] = *W(c->r[16] + 96);
                *W(ARG(0) + 88) = c->r[16];
                *B(ARG(0) + 78) = (uint8_t)c->r[5];
                ARG(0) = *W(c->r[16] + 96) + 2;
                *W(c->r[16] + 96) = ARG(0);
            }
        }
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 656) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x52; c->r[31] = 0x08996688u; f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x08996668u; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): by +192: 0 (+696 cleared) 0x089A9ED0 or with +193 set 0x089AA05C; 1 (+696 set)
 * 0x089AA2CC; else a fall (first in state 1 with x 4 by facing, y -0x4C000) moved on and at its
 * floor 0x08864888, otherwise 0x08861848. */
SFA_FUNC(089A9DE0, by_kind_or_fall) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 192);
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] = c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 193);
        *B(ARG(0) + 696) = 0;
        if (c->r[5] != 0) { c->r[31] = 0x089A9E1Cu; f_089AA05C(c); }
        else { c->r[31] = 0x089A9E08u; f_089A9ED0(c); }
        goto done;
    }
    c->r[5] = 1;
    if (c->r[6] == c->r[5]) {
        *B(ARG(0) + 696) = (uint8_t)c->r[5]; c->r[31] = 0x089A9E3Cu; f_089AA2CC(c);
        goto done;
    }
    c->r[6] = *B(ARG(0) + 7);
    c->r[5] = (uint32_t)S16(ARG(0) + 132);
    if (c->r[6] == 0) {
        c->r[6] = 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[6];
        c->r[6] = 0xFFFB4000u;
        *W(ARG(0) + 100) = c->r[6];
        c->r[7] = *B(ARG(0) + 11);
        c->r[6] = c->r[7] != 0 ? 0x40000 : 0xFFFC0000u;
        *W(ARG(0) + 96) = c->r[6];
    }
    c->r[6] = *W(ARG(0) + 20);
    c->r[7] = *W(ARG(0) + 16);
    c->r[8] = *W(ARG(0) + 100);
    c->r[9] = *W(ARG(0) + 96);
    c->r[6] += c->r[8];
    c->r[7] += c->r[9];
    *W(ARG(0) + 20) = c->r[6];
    *W(ARG(0) + 16) = c->r[7];
    c->r[6] = (uint32_t)S16(ARG(0) + 22);
    c->r[6] = (int32_t)c->r[5] < (int32_t)c->r[6];
    if (c->r[6] != 0) { c->r[31] = 0x089A9EC4u; f_08861848(c); }
    else { *H(ARG(0) + 22) = (uint16_t)c->r[5]; c->r[31] = 0x089A9EB0u; f_08864888(c); }
done:
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 0x088D3EC0, 0x08862004; when 0x088D35D0 gives 1 the state (+7) on, grounded, a hop (x 6
 * mirrored when facing 0, y step -0x6000), move 0x1C, 0x088D2DBC, 0x088D36D0 and 0x088D3960 (0, 0);
 * else with +76 set and 0x0886B0AC (0x2F) 1 state 10, move 0x10, 0x088D2E04 (0x16) and 0x0886DEC8. */
SFA_FUNC(089BB508, d35d0_hop) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x089BB520u; f_088D3EC0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089BB528u; f_08862004(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089BB530u; f_088D35D0(c);
    c->r[17] = 1;
    if (c->r[2] == c->r[17]) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x60000;
        c->r[5] = 0xFFFFA000u;
        *W(c->r[16] + 96) = ARG(0);
        *W(c->r[16] + 104) = c->r[5];
        *W(c->r[16] + 100) = 0;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 108) = c->r[5];
        if (ARG(0) == 0) {
            ARG(0) = *W(c->r[16] + 96);
            c->r[5] = *W(c->r[16] + 104);
            ARG(0) = 0 - ARG(0);
            *W(c->r[16] + 96) = ARG(0);
            ARG(0) = 0 - c->r[5];
            *W(c->r[16] + 104) = ARG(0);
        }
        ARG(0) = c->r[16];
        c->r[5] = 0x1C; c->r[31] = 0x089BB590u; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089BB598u; f_088D2DBC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089BB5A0u; f_088D36D0(c);
        ARG(0) = c->r[16];
        c->r[5] = 0; c->r[6] = 0; c->r[31] = 0x089BB5B0u; f_088D3960(c);
        goto done;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    {
        int clear = ARG(0) == 0;
        ARG(0) = c->r[16];
        if (clear) goto done;
    }
    c->r[5] = 0x2F; c->r[31] = 0x089BB5C8u; f_0886B0AC(c);
    {
        int no = c->r[2] != c->r[17];
        ARG(0) = 0xA;
        if (no) goto done;
    }
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0x10; c->r[31] = 0x089BB5E0u; f_088616EC(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x16; c->r[31] = 0x089BB5ECu; f_088D2E04(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089BB5F4u; f_0886DEC8(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj, ref): step 0: once ref's +2 reaches +120 step 1 with +78 3; step 1: with +117 set
 * 0x0951FAB4 less +100, 0x08821044, 0x089CF024, 0x089CF0A4 and with +78 run out the step on; then
 * the +82 count on, +160 0x70 on odd frames else 0x90, and 0x088215C4. */
SFA_FUNC(089CE968, blink_count_wait) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        c->r[6] = *B(c->r[16] + 120) & 0xFF;
        c->r[5] = (uint32_t)S16(c->r[5] + 2);
        c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
        ARG(0) += 1;
        if (c->r[5] == 0) {
            c->r[5] = 3;
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            *B(c->r[16] + 78) = (uint8_t)c->r[5];
        }
        ARG(0) = (uint32_t)S16(c->r[16] + 82);
    } else {
        c->r[5] = 1;
        if (ARG(0) == c->r[5]) {
            ARG(0) = *B(c->r[16] + 117);
            c->r[5] = 0x09520000u;
            if (ARG(0) != 0) {
                ARG(0) = *W(c->r[16] + 100);
                c->r[5] = 0x0951F950u;
                c->r[6] = *W(c->r[5] + 164);
                ARG(0) = c->r[6] - ARG(0);
                *W(c->r[5] + 164) = ARG(0);
            }
            ARG(0) = c->r[16]; c->r[31] = 0x089CE9E4u; f_08821044(c);
            ARG(0) = c->r[16]; c->r[31] = 0x089CE9ECu; f_089CF024(c);
            ARG(0) = c->r[16]; c->r[31] = 0x089CE9F4u; f_089CF0A4(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 78);
            if (ARG(0) == 0) {
                ARG(0) = *B(c->r[16] + 5) + 1;
                *B(c->r[16] + 5) = (uint8_t)ARG(0);
            }
        }
        ARG(0) = (uint32_t)S16(c->r[16] + 82);
    }
    ARG(0) += 1;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (ARG(0) & 1) != 0 ? 0x70 : 0x90;
    *B(c->r[16] + 160) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x089CEA3Cu; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
