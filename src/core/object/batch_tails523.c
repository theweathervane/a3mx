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
void f_0880A6CC(Cpu *c); void f_08821424(Cpu *c); void f_08822F54(Cpu *c); void f_088231C8(Cpu *c);
void f_088331E4(Cpu *c); void f_08833220(Cpu *c); void f_0887C408(Cpu *c); void f_0887C4CC(Cpu *c);
void f_08885234(Cpu *c); void f_088CCEBC(Cpu *c); void f_088CD2D8(Cpu *c); void f_088CD490(Cpu *c);
void f_088D4870(Cpu *c); void f_0894D034(Cpu *c); void f_0894D070(Cpu *c); void f_0894D0A0(Cpu *c);

/* (): the stat editor screen (0x09525DA0, texts at 0x08A25380): the points (0x08885234, 8
 * digits) at 0x68/0x66; the five stats at 0x88 down from 0x88 by 0x10, each colour 0xA under
 * its 0x08A3E87A limit (row +42) else 0xB; the six marks of the cell's row (0x08A3E850 bits of
 * +16 clear) from the 0x08A2539C places; the +40 value at 0x128/0x6F unless -1. Every text's +3
 * gets 5. */
SFA_FUNC(08885328, stat_editor_draw) {
    static const uint32_t ra_num[5] = { 0x088853E0u, 0x08885428u, 0x08885470u, 0x088854B8u, 0x088854FCu };
    c->r[29] -= 0x50;
    *W(c->r[29] + 64) = c->r[30];
    c->r[30] = 0x08A20000u;
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 56) = c->r[22];
    c->r[16] = 0x08A25380u;
    c->r[22] = 0x09525DA0u;
    ARG(0) = *W(c->r[16] + 4);
    c->r[5] = *W(c->r[22] + 4);
    *W(c->r[29] + 36) = c->r[17];
    *W(c->r[29] + 40) = c->r[18];
    *W(c->r[29] + 44) = c->r[19];
    *W(c->r[29] + 48) = c->r[20];
    *W(c->r[29] + 52) = c->r[21];
    *W(c->r[29] + 60) = c->r[23];
    *W(c->r[29] + 68) = c->r[31];
    c->r[6] = 8; c->r[31] = 0x08885374u; f_08885234(c);
    ARG(0) = *W(c->r[16] + 4);
    c->r[5] = 1;
    c->r[6] = 0x68;
    c->r[7] = 0x66;
    c->r[8] = 0xB; c->r[31] = 0x0888538Cu; f_0880A6CC(c);
    c->r[23] = 5;
    *B(c->r[2] + 3) = 5;
    ARG(0) = (uint32_t)S8(c->r[22] + 42);
    c->r[5] = ARG(0) + (ARG(0) << 3);
    ARG(0) += c->r[5];
    c->r[5] = 0x08A3E87Au;
    c->r[18] = ARG(0) + c->r[5];
    for (int i = 0; i < 5; i++) {
        ARG(0) = (uint32_t)S16(c->r[22] + 20 + 2 * i);
        c->r[5] = (uint32_t)S16(c->r[18]);
        c->r[17] = 0xA;
        if (i < 4) c->r[18] += 2;
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] == 0) c->r[17] = 0xB;
        c->r[5] = ARG(0);
        ARG(0) = *W(c->r[16] + 8 + 4 * i);
        c->r[6] = 4; c->r[31] = ra_num[i]; f_08885234(c);
        ARG(0) = *W(c->r[16] + 8 + 4 * i);
        c->r[8] = c->r[17] & 0xFF;
        c->r[5] = 0;
        c->r[6] = 0x88;
        c->r[7] = 0x88 + 0x10 * i; c->r[31] = ra_num[i] + 0x18; f_0880A6CC(c);
        if (i == 4) ARG(0) = c->r[2];
        *B(c->r[2] + 3) = (uint8_t)c->r[23];
    }
    c->r[5] = (uint32_t)S8(c->r[22] + 45);
    c->r[6] = (uint32_t)S8(c->r[22] + 46);
    c->r[7] = c->r[5] + c->r[5];
    c->r[5] = (c->r[5] + c->r[7] + c->r[6]) & 0xFF;
    c->r[6] = 6;
    DIV(c, c->r[5], c->r[6]);
    c->r[21] = 0x08A3E850u;
    c->r[19] = 0x089FEF40u;
    c->r[18] = 0x08A2539Cu;
    c->r[16] = 0;
    c->r[20] = 1;
    c->r[5] = c->lo;
    c->r[6] = c->r[5] + c->r[5];
    c->r[5] += c->r[6];
    c->r[17] = (c->r[5] + c->r[5]) & 0xFF;
    do {
        c->r[5] = c->r[17] + c->r[21];
        c->r[6] = *W(c->r[22] + 16);
        c->r[5] = *B(c->r[5]);
        c->r[5] = c->r[6] & (c->r[20] << (c->r[5] & 31));
        if (c->r[5] == 0) {
            ARG(0) = (c->r[16] << 2) + c->r[18];
            c->r[5] = *H(ARG(0));
            ARG(0) = *H(ARG(0) + 2);
            c->r[6] = (uint32_t)(int32_t)(int16_t)c->r[5];
            c->r[7] = (uint32_t)(int32_t)(int16_t)ARG(0);
            ARG(0) = c->r[19];
            c->r[5] = 0;
            c->r[8] = 0xA; c->r[31] = 0x088855BCu; f_0880A6CC(c);
            ARG(0) = c->r[2];
        }
        c->r[16] = (c->r[16] + 1) & 0xFF;
        c->r[17] += 1;
        *B(ARG(0) + 3) = (uint8_t)c->r[23];
        c->r[5] = (int32_t)c->r[16] < 6;
        c->r[17] &= 0xFF;
    } while (c->r[5] != 0);
    c->r[22] = (uint32_t)S16(c->r[22] + 40);
    ARG(0) = 0xFFFFFFFFu;
    if (c->r[22] != ARG(0)) {
        ARG(0) = *W(c->r[30] + 21376);
        c->r[5] = c->r[22];
        c->r[6] = 8; c->r[31] = 0x088855FCu; f_08885234(c);
        ARG(0) = *W(c->r[30] + 21376);
        c->r[5] = 1;
        c->r[6] = 0x128;
        c->r[7] = 0x6F;
        c->r[8] = 0xB; c->r[31] = 0x08885614u; f_0880A6CC(c);
        *B(c->r[2] + 3) = (uint8_t)c->r[23];
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[19] = *W(c->r[29] + 44);
    c->r[20] = *W(c->r[29] + 48);
    c->r[21] = *W(c->r[29] + 52);
    c->r[22] = *W(c->r[29] + 56);
    c->r[23] = *W(c->r[29] + 60);
    c->r[30] = *W(c->r[29] + 64);
    c->r[31] = *W(c->r[29] + 68);
    c->r[29] += 0x50;
}

/* (a): the record save page: by +2: 0 both pads' 0x088CD490, a confirm (0x39) to the overwrite
 * question (+13 1, 0x09525881 1) when the 0x09519588 slot (+7 + 2 +8) is used, else straight to
 * 2; a cancel (0x2F) +1 1; 1 (first frame +3 clear) the yes/no 0x088CD2D8 into +13, a confirm on
 * yes (+3 counts) or no, a cancel back; 2 0x088CCEBC and the record (+9, from 0x09517E38 or
 * 0x0951A980 by 0x08A05898) copied into the slot, +1 1. Always a 0x8000 press leaves the page. */
SFA_FUNC(088CDCF4, record_save_page) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 2);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[17] = 0x08E75BA0u;
    if (ARG(0) == 0) {
        ARG(0) = c->r[17];
        c->r[5] = c->r[16]; c->r[31] = 0x088CDD28u; f_088CD490(c);
        ARG(0) = c->r[17] + 0x2C;
        c->r[5] = c->r[16]; c->r[31] = 0x088CDD34u; f_088CD490(c);
        ARG(0) = *W(c->r[17] + 12) | *W(c->r[17] + 56);
        c->r[5] = ARG(0) & 0x80;
        ARG(0) &= 0x100;
        if (c->r[5] != 0) {
            ARG(0) = 0;
            c->r[5] = 0x39;
            c->r[6] = 0xC0; c->r[31] = 0x088CDD5Cu; f_0887C4CC(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 8);
            c->r[5] = (uint32_t)S8(c->r[16] + 7);
            ARG(0) = c->r[5] + (ARG(0) << 1);
            c->r[5] = 0x354;
            {
                int64_t m = (int64_t)(int32_t)ARG(0) * (int32_t)c->r[5];
                c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
            }
            c->r[5] = c->lo;
            ARG(0) = (uint32_t)S8(c->r[5] + 0x09519588u);
            int used = ARG(0) != 0;
            ARG(0) = 1;
            if (!used) {
                ARG(0) = 2;
                *B(c->r[16] + 2) = 2;
            } else {
                c->r[5] = 0x09520000u;
                *B(0x09525881u) = 1;
                c->r[5] = (uint32_t)S8(c->r[16] + 2);
                *B(c->r[16] + 13) = 1;
                ARG(0) = c->r[5] + 1;
                *B(c->r[16] + 2) = (uint8_t)ARG(0);
            }
            goto leave;
        }
        {
            int none = ARG(0) == 0;
            ARG(0) = 0;
            if (none) goto leave;
        }
        c->r[5] = 0x2F;
        c->r[6] = 0xC0; c->r[31] = 0x088CDDCCu; f_0887C4CC(c);
        ARG(0) = 1;
        *B(c->r[16] + 1) = 1;
        ARG(0) = 0x09520000u;
        *B(0x09525881u) = 0;
        goto leave;
    }
    c->r[18] = 1;
    {
        int other = ARG(0) != c->r[18];
        c->r[5] = 2;
        if (other) {
            if (ARG(0) != c->r[5]) { ARG(0) = *W(c->r[17] + 12); goto check; }
            ARG(0) = c->r[16]; c->r[31] = 0x088CDE98u; f_088CCEBC(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 8);
            c->r[5] = (uint32_t)S8(c->r[16] + 7);
            ARG(0) = c->r[5] + (ARG(0) << 1);
            c->r[5] = 0x354;
            {
                int64_t m = (int64_t)(int32_t)ARG(0) * (int32_t)c->r[5];
                c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
            }
            ARG(0) = (uint32_t)S8(c->r[16] + 9);
            c->r[5] = 0x354;
            c->r[6] = *W(0x08A05898u);
            c->r[7] = 0x09519588u;
            c->r[8] = c->lo;
            {
                int64_t m = (int64_t)(int32_t)ARG(0) * (int32_t)c->r[5];
                c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
            }
            c->r[5] = c->lo;
            ARG(0) = c->r[8] + c->r[7];
            c->r[5] += c->r[6] != 0 ? 0x0951A980u : 0x09517E38u;
            for (uint32_t k = 0; k < 0x354; k += 4) *W(ARG(0) + k) = *W(c->r[5] + k);
            c->r[6] = 0x350;
            c->r[7] = 0;
            c->r[8] = c->r[5] + 0x350;
            c->r[9] = *W(c->r[8]);
            c->r[10] = ARG(0) + 0x350;
            ARG(0) = 0x09520000u;
            *B(0x09525881u) = 0;
            *B(c->r[16] + 1) = (uint8_t)c->r[18];
            *B(c->r[16] + 2) = 0;
            *B(c->r[16] + 3) = 0;
            goto leave;
        }
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 3);
    {
        int later = c->r[5] != 0;
        ARG(0) += 1;
        if (later) { *B(c->r[16] + 2) = (uint8_t)ARG(0); goto leave; }
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 13);
    ARG(0) = c->r[17];
    c->r[6] = 1; c->r[31] = 0x088CDE08u; f_088CD2D8(c);
    *B(c->r[16] + 13) = (uint8_t)c->r[2];
    c->r[5] = (uint32_t)S8(c->r[16] + 13);
    ARG(0) = c->r[17] + 0x2C;
    c->r[6] = 1; c->r[31] = 0x088CDE1Cu; f_088CD2D8(c);
    *B(c->r[16] + 13) = (uint8_t)c->r[2];
    ARG(0) = *W(c->r[17] + 12) | *W(c->r[17] + 56);
    c->r[5] = ARG(0) & 0x80;
    ARG(0) &= 0x100;
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 13);
        if (ARG(0) == 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 3) + 1;
            *B(c->r[16] + 3) = (uint8_t)ARG(0);
        } else {
            *B(c->r[16] + 2) = 0;
            *B(c->r[16] + 3) = 0;
            ARG(0) = 0x09520000u;
            *B(0x09525881u) = 0;
        }
        goto leave;
    }
    if (ARG(0) == 0) { ARG(0) = *W(c->r[17] + 12); goto check; }
    *B(c->r[16] + 2) = 0;
    *B(c->r[16] + 3) = 0;
    ARG(0) = 0x09520000u;
    *B(0x09525881u) = 0;
leave:
    ARG(0) = *W(c->r[17] + 12);
check:
    c->r[5] = *W(c->r[17] + 56);
    ARG(0) = (ARG(0) | c->r[5]) & 0x8000;
    {
        int none = ARG(0) == 0;
        ARG(0) = 0x08E70000u;
        if (!none) {
            ARG(0) = 0x08E75910u;
            *H(ARG(0) + 4) = 0;
            *B(c->r[16] + 1) = 0;
            *B(c->r[16] + 2) = 0;
            *B(c->r[16] + 3) = 0;
            *B(c->r[16] + 7) = 0;
            *B(c->r[16] + 8) = 0;
            ARG(0) = 0x09520000u;
            *B(0x09525881u) = 0;
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (a): the stat editor cursor: up/down move the row +46 (0..2 left of column 8, 0..1 right of
 * it), left/right the column +45 (0..8, the row cut back past cell 25), each cueing 0x38 when it
 * moved; a 0x088331E4 confirm buys (0x39) or sells back (0x2F) the cell's 0x08A3E850 upgrade
 * (cost 0x08A3E810, points +4, owned +12; buying needs the points and fewer than 12 at +44),
 * then 0x088D4870; else 0x08833220 cancels (+6 0, 0x2F). */
SFA_FUNC(088D5310, stat_cursor_buy) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[16] = ARG(0);
    c->r[17] = 0x09520000u;
    ARG(0) = *W(c->r[17] + 24048);
    c->r[5] = *W(ARG(0) + 12);
    c->r[6] = *W(ARG(0) + 20);
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = 0x09525DA0u;
    c->r[5] = (c->r[5] | c->r[6]) & 0xFFFF;
    c->r[6] = (uint32_t)S8(c->r[18] + 45);
    c->r[8] = (uint32_t)S8(c->r[18] + 46);
    c->r[7] = c->r[6];
    c->r[10] = c->r[5] & 0x8;
    *W(c->r[29] + 28) = c->r[31];
    c->r[9] = c->r[8];
    if (c->r[10] != 0) {
        ARG(0) = c->r[8] - 1;
        *B(c->r[18] + 46) = (uint8_t)ARG(0);
        c->r[8] = (uint32_t)S8(c->r[18] + 46);
        if ((int32_t)c->r[8] < 0) {
            *B(c->r[18] + 46) = 0;
            c->r[8] = (uint32_t)S8(c->r[18] + 46);
        }
        int same = c->r[9] == c->r[8];
        ARG(0) = 0;
        if (same) goto out;
        c->r[5] = 0x38;
        c->r[6] = 0xC0; c->r[31] = 0x088D5390u; f_0887C4CC(c);
        goto out;
    }
    c->r[10] = c->r[5] & 0x4;
    if (c->r[10] != 0) {
        ARG(0) = c->r[8] + 1;
        *B(c->r[18] + 46) = (uint8_t)ARG(0);
        ARG(0) = (int32_t)c->r[6] < 8;
        c->r[8] = (uint32_t)S8(c->r[18] + 46);
        if (ARG(0) != 0) {
            ARG(0) = (int32_t)c->r[8] < 3;
            int ok = ARG(0) != 0;
            ARG(0) = 2;
            if (!ok) *B(c->r[18] + 46) = 2;
        } else {
            ARG(0) = (int32_t)c->r[8] < 2;
            int ok = ARG(0) != 0;
            ARG(0) = 1;
            if (!ok) *B(c->r[18] + 46) = 1;
        }
        ARG(0) = (uint32_t)S8(c->r[18] + 46);
        int same = c->r[9] == ARG(0);
        ARG(0) = 0;
        if (same) goto out;
        c->r[5] = 0x38;
        c->r[6] = 0xC0; c->r[31] = 0x088D53F4u; f_0887C4CC(c);
        goto out;
    }
    c->r[10] = c->r[5] & 0x2;
    c->r[5] &= 0x1;
    if (c->r[10] != 0) {
        ARG(0) = c->r[6] - 1;
        *B(c->r[18] + 45) = (uint8_t)ARG(0);
        c->r[6] = (uint32_t)S8(c->r[18] + 45);
        if ((int32_t)c->r[6] < 0) {
            *B(c->r[18] + 45) = 0;
            c->r[6] = (uint32_t)S8(c->r[18] + 45);
        }
        int same = c->r[7] == c->r[6];
        ARG(0) = 0;
        if (same) goto out;
        c->r[5] = 0x38;
        c->r[6] = 0xC0; c->r[31] = 0x088D5434u; f_0887C4CC(c);
        goto out;
    }
    if (c->r[5] != 0) {
        ARG(0) = c->r[6] + 1;
        *B(c->r[18] + 45) = (uint8_t)ARG(0);
        c->r[6] = (uint32_t)S8(c->r[18] + 45);
        ARG(0) = (int32_t)c->r[6] < 9;
        {
            int ok = ARG(0) != 0;
            ARG(0) = c->r[6] + c->r[6];
            if (!ok) {
                ARG(0) = 8;
                *B(c->r[18] + 45) = 8;
                c->r[6] = (uint32_t)S8(c->r[18] + 45);
                ARG(0) = c->r[6] + c->r[6];
            }
        }
        ARG(0) = (int32_t)(c->r[6] + ARG(0) + c->r[8]) < 26;
        {
            int ok = ARG(0) != 0;
            ARG(0) = 1;
            if (!ok) *B(c->r[18] + 46) = 1;
        }
        {
            int moved = c->r[7] != c->r[6];
            ARG(0) = 0;
            if (!moved) {
                ARG(0) = (uint32_t)S8(c->r[18] + 46);
                if (c->r[9] == ARG(0)) goto out;
                ARG(0) = 0;
            }
        }
        c->r[5] = 0x38;
        c->r[6] = 0xC0; c->r[31] = 0x088D54A8u; f_0887C4CC(c);
        goto out;
    }
    c->r[5] = 0; c->r[31] = 0x088D54B8u; f_088331E4(c);
    if (c->r[2] == 0) {
        ARG(0) = *W(c->r[17] + 24048); c->r[31] = 0x088D559Cu; f_08833220(c);
        if (c->r[2] == 0) goto out;
        *H(c->r[16] + 6) = 0;
        ARG(0) = 0;
        c->r[5] = 0x2F;
        c->r[6] = 0xC0; c->r[31] = 0x088D55B8u; f_0887C4CC(c);
        goto out;
    }
    ARG(0) = (uint32_t)S8(c->r[18] + 45);
    c->r[5] = (uint32_t)S8(c->r[18] + 46);
    c->r[6] = ARG(0) + ARG(0);
    ARG(0) = ARG(0) + c->r[6] + c->r[5];
    c->r[6] = 0x08A3E810u;
    c->r[5] = ARG(0) + ARG(0) + c->r[6];
    c->r[6] = 0x08A3E850u;
    c->r[5] = (uint32_t)S16(c->r[5]);
    c->r[6] = ARG(0) + c->r[6];
    c->r[7] = *W(c->r[18] + 16);
    ARG(0) = c->r[5] & 0xFFFF;
    c->r[5] = *B(c->r[6]);
    c->r[6] = 1;
    c->r[5] = c->r[6] << (c->r[5] & 31);
    c->r[6] = c->r[7] & c->r[5];
    if (c->r[6] != 0) {
        c->r[6] = *W(c->r[18] + 12);
        c->r[8] = c->r[6] & c->r[5];
        c->r[7] = *W(c->r[18] + 4);
        if (c->r[8] != 0) {
            c->r[5] = c->r[6] ^ c->r[5];
            ARG(0) = c->r[7] + ARG(0);
            *W(c->r[18] + 12) = c->r[5];
            *W(c->r[18] + 4) = ARG(0);
            ARG(0) = 0;
            c->r[5] = 0x2F;
            c->r[6] = 0xC0; c->r[31] = 0x088D5544u; f_0887C4CC(c);
        } else {
            c->r[8] = (int32_t)c->r[7] < (int32_t)ARG(0);
            if (c->r[8] == 0) {
                c->r[8] = (uint32_t)S8(c->r[18] + 44);
                c->r[8] = (int32_t)c->r[8] < 12;
                int full = c->r[8] == 0;
                c->r[5] = c->r[6] ^ c->r[5];
                if (!full) {
                    ARG(0) = c->r[7] - ARG(0);
                    *W(c->r[18] + 12) = c->r[5];
                    *W(c->r[18] + 4) = ARG(0);
                    ARG(0) = 0;
                    c->r[5] = 0x39;
                    c->r[6] = 0xC0; c->r[31] = 0x088D5584u; f_0887C4CC(c);
                }
            }
        }
    }
    ARG(0) = c->r[18]; c->r[31] = 0x088D558Cu; f_088D4870(c);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (a, with owner +88 o and target +92 t): a held-object effect. Step +4: 0 the start (+9 2, t's
 * +14/+15/+24/+121, +72 1, +86 o's side, +164), 0x0894D0A0, 0x0894D070, 0x0887C408 (o, +337,
 * 0x220), +82 t's +628 and 0x0894D034; 1 0x0894D070, and unless t is held (+628/+629) and no
 * pause flag, on with t's +656 cleared; a new +628 restarts it (0x0894D0A0, +656 1, 0x0887C408,
 * 0x0894D034, 0x08821424); else +5 0 counts +78 to the 0x08822F54 (0x1E, 0) spark at +52 (when
 * 0x095176F6), +5 1 counts to 0x0894D034 (0xA) and at 6 the (0x1E, 1) spark at +48, then
 * 0x08821424; 2 on, o's +828 cleared and both sparks ended (+4 3); 3 0x088231C8. */
SFA_FUNC(0894E23C, hold_effect_steps) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = *W(c->r[16] + 92);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[31];
    c->r[19] = 1;
    if (ARG(0) == 0) {
        ARG(0) += 1;
        c->r[5] = 2;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        *B(c->r[16] + 9) = 2;
        *B(c->r[16] + 11) = 0;
        *B(c->r[16] + 12) = 0;
        *B(c->r[16] + 13) = 0;
        ARG(0) = *B(c->r[18] + 14);
        *B(c->r[16] + 14) = (uint8_t)ARG(0);
        ARG(0) = *B(c->r[18] + 15);
        *B(c->r[16] + 15) = (uint8_t)ARG(0);
        ARG(0) = *H(c->r[18] + 24);
        *H(c->r[16] + 32) = 0;
        *H(c->r[16] + 24) = (uint16_t)ARG(0);
        *H(c->r[16] + 34) = 0;
        *H(c->r[16] + 36) = 0;
        *B(c->r[16] + 72) = (uint8_t)c->r[19];
        ARG(0) = (uint32_t)S8(c->r[18] + 121);
        *B(c->r[16] + 121) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[17] + 337);
        *H(c->r[16] + 86) = (uint16_t)ARG(0);
        c->r[5] = *W(c->r[17] + 164);
        ARG(0) = c->r[16];
        *W(c->r[16] + 164) = c->r[5];
        c->r[5] = c->r[18]; c->r[31] = 0x0894E2DCu; f_0894D0A0(c);
        ARG(0) = c->r[16];
        c->r[5] = c->r[18]; c->r[31] = 0x0894E2E8u; f_0894D070(c);
        c->r[5] = (uint32_t)S8(c->r[17] + 337);
        ARG(0) = c->r[17];
        c->r[6] = 0x220; c->r[31] = 0x0894E2F8u; f_0887C408(c);
        ARG(0) = (uint32_t)S8(c->r[18] + 628);
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        c->r[5] = (uint32_t)S16(c->r[16] + 82);
        ARG(0) = c->r[16]; c->r[31] = 0x0894E314u; f_0894D034(c);
        goto out;
    }
    c->r[5] = 2;
    if (ARG(0) == c->r[19]) {
        ARG(0) = c->r[16];
        c->r[5] = c->r[18]; c->r[31] = 0x0894E330u; f_0894D070(c);
        ARG(0) = (uint32_t)S8(c->r[18] + 628);
        c->r[5] = 0x092E0000u;
        int held = 1;
        if (ARG(0) == 0) {
            c->r[5] = (uint32_t)S8(c->r[18] + 629);
            if (c->r[5] == 0) held = 0;
            else c->r[5] = 0x092E0000u;
        }
        if (held) {
            c->r[5] = 0x092E1228u;
            c->r[6] = (uint32_t)S8(c->r[5] + 13);
            c->r[5] = (uint32_t)S8(c->r[5] + 14);
            c->r[7] = 0x08E75910u;
            c->r[5] |= c->r[6];
            c->r[6] = (uint32_t)S8(c->r[7] + 38);
            c->r[5] |= c->r[6];
            if (c->r[5] == 0) { c->r[5] = (uint32_t)S16(c->r[16] + 82); goto held_on; }
        }
        ARG(0) = *B(c->r[16] + 4) + 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        *B(c->r[18] + 656) = 0;
        goto out;
    held_on:
        if (ARG(0) != c->r[5]) {
            *B(c->r[16] + 5) = 0;
            c->r[5] = (uint32_t)S8(c->r[18] + 628);
            ARG(0) = c->r[16];
            *H(c->r[16] + 82) = (uint16_t)c->r[5];
            c->r[5] = c->r[18]; c->r[31] = 0x0894E3B0u; f_0894D0A0(c);
            *B(c->r[18] + 656) = (uint8_t)c->r[19];
            c->r[5] = (uint32_t)S8(c->r[17] + 337);
            ARG(0) = c->r[17];
            c->r[6] = 0x220; c->r[31] = 0x0894E3C4u; f_0887C408(c);
            c->r[5] = (uint32_t)S16(c->r[16] + 82);
            ARG(0) = c->r[16]; c->r[31] = 0x0894E3D0u; f_0894D034(c);
            ARG(0) = c->r[16]; c->r[31] = 0x0894E3D8u; f_08821424(c);
            goto out;
        }
        ARG(0) = *B(c->r[16] + 5);
        if (ARG(0) == 0) {
            c->r[5] = (uint32_t)S8(c->r[16] + 78) - 1;
            c->r[6] = c->r[5] << 24;
            *B(c->r[16] + 78) = (uint8_t)c->r[5];
            c->r[5] = (uint32_t)((int32_t)c->r[6] >> 24);
            int wait = c->r[5] != 0;
            c->r[5] = 0x09510000u;
            if (!wait) {
                c->r[5] = (uint32_t)S8(0x095176F6u);
                int off = (int32_t)c->r[5] <= 0;
                ARG(0) += 1;
                if (!off) {
                    c->r[5] = 0xC;
                    *B(c->r[16] + 5) = (uint8_t)ARG(0);
                    *B(c->r[16] + 78) = 0xC;
                    ARG(0) = 0x1E;
                    c->r[5] = 0; c->r[31] = 0x0894E428u; f_08822F54(c);
                    ARG(0) = c->r[2];
                    if (ARG(0) != 0) {
                        *W(ARG(0) + 88) = c->r[16];
                        *W(c->r[16] + 52) = ARG(0);
                    }
                }
            }
        } else if (ARG(0) == c->r[19]) {
            c->r[5] = (uint32_t)S8(c->r[16] + 78) - 1;
            c->r[6] = c->r[5] << 24;
            *B(c->r[16] + 78) = (uint8_t)c->r[5];
            c->r[5] = (uint32_t)((int32_t)c->r[6] >> 24);
            int wait = c->r[5] != 0;
            ARG(0) += 1;
            if (!wait) {
                *B(c->r[16] + 5) = (uint8_t)ARG(0);
                ARG(0) = c->r[16];
                c->r[5] = 0xA; c->r[31] = 0x0894E474u; f_0894D034(c);
                *B(c->r[18] + 656) = 0;
            } else {
                ARG(0) = (uint32_t)S8(c->r[16] + 78);
                c->r[5] = 6;
                if (ARG(0) == c->r[5]) {
                    ARG(0) = (uint32_t)S8(c->r[18] + 628);
                    int set = ARG(0) != 0;
                    ARG(0) = 0x1E;
                    if (!set) {
                        c->r[5] = 1; c->r[31] = 0x0894E4A0u; f_08822F54(c);
                        ARG(0) = c->r[2];
                        if (ARG(0) != 0) {
                            *W(ARG(0) + 88) = c->r[16];
                            *W(c->r[16] + 48) = ARG(0);
                        }
                    }
                }
            }
        }
        ARG(0) = c->r[16]; c->r[31] = 0x0894E4BCu; f_08821424(c);
        goto out;
    }
    {
        int other = ARG(0) != c->r[5];
        c->r[5] = 3;
        if (other) {
            if (ARG(0) == c->r[5]) { ARG(0) = c->r[16]; c->r[31] = 0x0894E52Cu; f_088231C8(c); }
            goto out;
        }
    }
    ARG(0) += 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *W(c->r[17] + 828) = 0;
    c->r[17] = *W(c->r[16] + 48);
    if (c->r[17] != 0) {
        ARG(0) = *W(c->r[17] + 88);
        int mine = c->r[16] == ARG(0);
        ARG(0) = 3;
        if (mine) {
            *B(c->r[17] + 4) = 3;
            *W(c->r[16] + 48) = 0;
        }
    }
    ARG(0) = *W(c->r[16] + 52);
    if (ARG(0) == 0) goto out;
    c->r[5] = *W(ARG(0) + 88);
    {
        int mine = c->r[16] == c->r[5];
        c->r[5] = 3;
        if (mine) {
            *B(ARG(0) + 4) = 3;
            *W(c->r[16] + 52) = 0;
        }
    }
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}
