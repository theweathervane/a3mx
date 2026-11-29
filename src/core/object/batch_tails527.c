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
void f_0880A6CC(Cpu *c); void f_0880E788(Cpu *c); void f_088DD114(Cpu *c); void f_088DD124(Cpu *c);
void f_088E4B5C(Cpu *c); void f_088E586C(Cpu *c);

/* One 088E701C line: 0x0880A6CC (text, 1, x, y, 1). */
static void team_line(Cpu *c, uint32_t text, uint32_t x, uint32_t y, uint32_t ra) {
    ARG(0) = text;
    c->r[5] = 1;
    c->r[6] = x;
    c->r[7] = y;
    c->r[8] = 1; c->r[31] = ra; f_0880A6CC(c);
}

/* (a, team t): the team card: 0x088E586C, the 0x0880E788 panel; among the first n + 1 slots of
 * the 0x08B03F78 list (n 3 on stage 4/5, else by 0x088DD114: 3, 5 or 7) the one holding t (and
 * the first earlier slot with the same 0x08B03F58 pair, its rank) draws the team's name, the
 * 0x08A013F8 heading, 0x088E4B5C (the name, 0xA when it is 0x088DD124's), and the rank and the
 * three member lines (0x08A01400/08/0C/14 with their 0x08A3F28F names); then the 0x0880E788
 * frame under it and 0x088E4B5C for 0x088DD124's team. */
SFA_FUNC(088E701C, team_card_draw) {
    c->r[29] -= 0x50;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 56) = c->r[22];
    c->r[22] = (uint32_t)(int32_t)(int8_t)c->r[5];
    ARG(0) = *B(c->r[16] + 43);
    *W(c->r[29] + 36) = c->r[17];
    c->r[17] = 0x10;
    c->r[5] = 4;
    *W(c->r[29] + 40) = c->r[18];
    *W(c->r[29] + 44) = c->r[19];
    *W(c->r[29] + 48) = c->r[20];
    *W(c->r[29] + 52) = c->r[21];
    *W(c->r[29] + 60) = c->r[23];
    *W(c->r[29] + 64) = c->r[31];
    c->r[18] = 0x30;
    if (ARG(0) == c->r[5] || (c->r[5] = 5, ARG(0) == c->r[5])) {
        c->r[19] = 3;
    } else {
        c->r[31] = 0x088E7080u; f_088DD114(c);
        ARG(0) = c->r[2];
        c->r[5] = (int32_t)ARG(0) < 4;
        c->r[19] = 3;
        if (c->r[5] == 0) {
            c->r[19] = 7;
            ARG(0) = (int32_t)ARG(0) < 6;
            if (ARG(0) != 0) c->r[19] = 5;
        }
        c->r[19] = (uint32_t)(int32_t)(int16_t)c->r[19];
    }
    c->r[20] = c->r[19];
    ARG(0) = c->r[16]; c->r[31] = 0x088E70B4u; f_088E586C(c);
    ARG(0) = 0xC;
    c->r[5] = 0x2C;
    c->r[6] = 0xA4;
    c->r[7] = 0x9C;
    c->r[9] = 0xE;
    c->r[8] = 0xA0F0F0B0u; c->r[31] = 0x088E70D4u; f_0880E788(c);
    ARG(0) = 0;
    c->r[5] = c->r[20] + 1;
    c->r[6] = (int32_t)ARG(0) < (int32_t)c->r[5];
    c->r[19] = 0;
    if (c->r[6] == 0) goto frame;
    c->r[6] = 0x08B03F78u;
    c->r[21] = 0x08B03F58u;
    c->r[8] = ARG(0) + c->r[6];
    for (;;) {
        c->r[8] = (uint32_t)S8(c->r[8]);
        c->r[20] = (uint32_t)(int32_t)(int8_t)c->r[8];
        if ((int32_t)ARG(0) > 0) {
            c->r[8] = (c->r[20] << 2) + c->r[21];
            c->r[7] = (c->r[7] << 2) + c->r[21];
            c->r[9] = (uint32_t)S8(c->r[8] + 3);
            c->r[10] = (uint32_t)S8(c->r[7] + 3);
            if (c->r[9] != c->r[10]) {
                c->r[19] = ARG(0);
            } else {
                c->r[8] = (uint32_t)S8(c->r[8]);
                c->r[7] = (uint32_t)S8(c->r[7]);
                if (c->r[8] != c->r[7]) c->r[19] = ARG(0);
            }
        }
        c->r[7] = c->r[20];
        {
            int other = c->r[7] != c->r[22];
            ARG(0) += 1;
            if (!other) break;
        }
        ARG(0) = (uint32_t)(int32_t)(int16_t)ARG(0);
        c->r[8] = (int32_t)ARG(0) < (int32_t)c->r[5];
        int more = c->r[8] != 0;
        c->r[8] = ARG(0) + c->r[6];
        if (!more) goto frame;
    }
    c->r[22] = 0x08A3F28Fu;
    team_line(c, c->r[20] + c->r[20] + c->r[22] + 2, c->r[17], c->r[18], 0x088E7174u);
    team_line(c, 0x08A013F8u, 0x18, c->r[18], 0x088E7190u);
    c->r[18] = 0x40;
    c->r[23] = 0; c->r[31] = 0x088E719Cu; f_088DD124(c);
    ARG(0) = c->r[20] << 2;
    c->r[21] = ARG(0) + c->r[21];
    if (c->r[20] == c->r[2]) c->r[23] = 0xA;
    ARG(0) = c->r[16];
    c->r[5] = c->r[20];
    c->r[6] = c->r[17];
    c->r[7] = c->r[18];
    c->r[8] = 0x10;
    c->r[9] = c->r[23]; c->r[31] = 0x088E71C8u; f_088E4B5C(c);
    c->r[18] = 0x50;
    team_line(c, 0x08A01400u, c->r[17], c->r[18], 0x088E71E8u);
    c->r[5] = 0x08A3F26Fu;
    ARG(0) = c->r[19] << 2;
    c->r[19] = 0x40;
    team_line(c, ARG(0) + c->r[5], c->r[19], c->r[18], 0x088E7210u);
    {
        static const uint16_t yy[3] = { 0x68, 0x78, 0x88 };
        static const uint16_t lab[3] = { 0x1408, 0x140C, 0x1414 };
        for (int i = 0; i < 3; i++) {
            c->r[18] = yy[i];
            team_line(c, 0x08A00000u + lab[i], c->r[17], c->r[18], 0x088E7230u + 0x40 * i);
            ARG(0) = (uint32_t)S8(c->r[21] + i);
            team_line(c, ARG(0) + ARG(0) + c->r[22], c->r[19], c->r[18], 0x088E7250u + 0x40 * i);
        }
    }
frame:
    c->r[31] = 0x088E72F4u; f_088DD124(c);
    ARG(0) = (c->r[18] + 0x20) << 16;
    c->r[5] = c->r[2] << 16;
    c->r[18] = (uint32_t)((int32_t)ARG(0) >> 16);
    c->r[19] = (uint32_t)((int32_t)c->r[5] >> 16);
    c->r[5] = (uint32_t)((int32_t)((c->r[18] - 1) << 16) >> 16);
    c->r[7] = (uint32_t)((int32_t)((c->r[18] + 0x11) << 16) >> 16);
    ARG(0) = 0xD;
    c->r[6] = 0xA3;
    c->r[9] = 0xE;
    c->r[8] = 0xA0800080u; c->r[31] = 0x088E7338u; f_0880E788(c);
    ARG(0) = c->r[16];
    c->r[5] = c->r[19];
    c->r[6] = c->r[17];
    c->r[7] = c->r[18];
    c->r[8] = 0x10;
    c->r[9] = 0; c->r[31] = 0x088E7354u; f_088E4B5C(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[19] = *W(c->r[29] + 44);
    c->r[20] = *W(c->r[29] + 48);
    c->r[21] = *W(c->r[29] + 52);
    c->r[22] = *W(c->r[29] + 56);
    c->r[23] = *W(c->r[29] + 60);
    c->r[31] = *W(c->r[29] + 64);
    c->r[29] += 0x50;
}

/* (a): the team ranking table: 0x088E586C, the 0x08A01424 title and the three column headings
 * (0x08A0142C/30/34 at the 0x08A3F2B4 table's x), then for the first n + 1 teams of the
 * 0x08B03F78 order (n as 088E701C) a row 0x12 apart from 0x38: the place (ties share it, by the
 * 0x08B03F58 pair), the leader's colour bar (from 0x08E75930's bits, 0x0880E788) on the first,
 * the row frame (0xC000FF00), the place digits (0x08A3F246 / 0x08A3F22C, colour 3/4 for the first
 * two places, else 0xB), the team name (0x088E4B5C, 0xA for 0x088DD124's team) and its three
 * 0x08A3F244 members. */
SFA_FUNC(088E7BD4, team_ranking_draw) {
    c->r[29] -= 0x90;
    *W(c->r[29] + 96) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 43);
    *W(c->r[29] + 100) = c->r[17];
    c->r[5] = 4;
    for (int k = 0; k < 6; k++) *W(c->r[29] + 104 + 4 * k) = c->r[18 + k];
    *W(c->r[29] + 128) = c->r[30];
    *W(c->r[29] + 132) = c->r[31];
    c->r[17] = 0x08A3F2B4u;
    if (ARG(0) == c->r[5] || (c->r[5] = 5, ARG(0) == c->r[5])) {
        c->r[23] = 3;
    } else {
        c->r[31] = 0x088E7C34u; f_088DD114(c);
        ARG(0) = c->r[2];
        c->r[5] = (int32_t)ARG(0) < 4;
        c->r[23] = 3;
        if (c->r[5] == 0) {
            c->r[23] = 7;
            ARG(0) = (int32_t)ARG(0) < 6;
            if (ARG(0) != 0) c->r[23] = 5;
        }
        c->r[23] = (uint32_t)(int32_t)(int16_t)c->r[23];
    }
    ARG(0) = c->r[23] + 1;
    *W(c->r[29] + 40) = c->r[17];
    *W(c->r[29] + 84) = c->r[16];
    c->r[18] = (uint32_t)(int32_t)(int16_t)ARG(0);
    ARG(0) = c->r[16];
    *W(c->r[29] + 64) = c->r[18]; c->r[31] = 0x088E7C7Cu; f_088E586C(c);
    c->r[7] = 0x18;
    c->r[5] = 2;
    c->r[6] = 0x90;
    c->r[8] = 9;
    ARG(0) = 0x08A01424u; c->r[31] = 0x088E7C98u; f_0880A6CC(c);
    c->r[16] = 0x28;
    c->r[23] = 0x38;
    {
        static const uint16_t head[3] = { 0x142C, 0x1430, 0x1434 };
        for (int i = 0; i < 3; i++) {
            c->r[6] = (uint32_t)S16(c->r[17] + 4 + 2 * i);
            c->r[5] = 2;
            c->r[7] = c->r[16];
            c->r[8] = 1;
            ARG(0) = 0x08A00000u + head[i]; c->r[31] = 0x088E7CBCu + 0x1C * i; f_0880A6CC(c);
        }
    }
    ARG(0) = 0;
    c->r[30] = 0;
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[18];
    *H(c->r[29] + 36) = 0;
    if (c->r[5] == 0) goto out;
    *W(c->r[29] + 80) = 0x08B03F78u;
    *W(c->r[29] + 60) = 0x08B03F58u;
    *W(c->r[29] + 76) = 0x08E75910u;
    c->r[5] = 0x08A3F244u;
    ARG(0) = c->r[5] + 2;
    c->r[6] = 0x08A40000u;
    *W(c->r[29] + 48) = c->r[5];
    c->r[5] = 0x08A3F22Cu;
    *W(c->r[29] + 72) = ARG(0);
    c->r[22] = 0xFF;
    c->r[21] = 0x80;
    c->r[20] = 0x10;
    *W(c->r[29] + 68) = c->r[5];
    do {
        ARG(0) = *W(c->r[29] + 80);
        c->r[9] = (uint32_t)S16(c->r[29] + 36);
        c->r[5] = *W(c->r[29] + 40);
        ARG(0) = (uint32_t)S8(c->r[9] + ARG(0));
        c->r[5] = (uint32_t)S16(c->r[5] + 8);
        c->r[10] = (uint32_t)(int32_t)(int8_t)ARG(0);
        c->r[7] = *W(c->r[29] + 60);
        c->r[8] = (c->r[10] << 2) + c->r[7];
        ARG(0) = c->r[5] + 0x10;
        *W(c->r[29] + 32) = c->r[8];
        c->r[18] = ARG(0) << 16;
        c->r[6] = (uint32_t)S16(0x08A3F2B4u);
        ARG(0) = c->r[23] + 0x10;
        c->r[16] = ARG(0) << 16;
        ARG(0) = c->r[6] + 0xFFFFFFF0u;
        c->r[5] = c->r[23] + 0x12;
        c->r[2] = ARG(0) << 16;
        ARG(0) = (uint32_t)((int32_t)(c->r[5] << 16) >> 16);
        c->r[18] = (uint32_t)((int32_t)c->r[18] >> 16);
        c->r[2] = (uint32_t)((int32_t)c->r[2] >> 16);
        c->r[16] = (uint32_t)((int32_t)c->r[16] >> 16);
        *W(c->r[29] + 52) = ARG(0);
        if ((int32_t)c->r[9] > 0) {
            ARG(0) = (uint32_t)S16(c->r[29] + 56);
            c->r[5] = (uint32_t)S8(c->r[8] + 3);
            ARG(0) = (ARG(0) << 2) + c->r[7];
            c->r[6] = (uint32_t)S8(ARG(0) + 3);
            if (c->r[5] != c->r[6]) {
                c->r[30] = c->r[9];
            } else {
                c->r[5] = (uint32_t)S8(c->r[8]);
                ARG(0) = (uint32_t)S8(ARG(0));
                if (c->r[5] != ARG(0)) c->r[30] = c->r[9];
            }
        }
        ARG(0) = (int32_t)c->r[30] < 3;
        *H(c->r[29] + 38) = (uint16_t)c->r[10];
        *W(c->r[29] + 44) = ARG(0);
        *H(c->r[29] + 56) = (uint16_t)c->r[10];
        if (c->r[30] == 0) {
            ARG(0) = *W(c->r[29] + 76);
            c->r[7] = 0;
            ARG(0) = *B(ARG(0) + 32);
            c->r[10] = 0xC0000000u;
            ARG(0) <<= 2;
            c->r[11] = ARG(0) & 0xFF;
            ARG(0) = (uint32_t)((int32_t)c->r[22] >> (c->r[7] & 31));
            do {
                c->r[8] = (c->r[11] & ARG(0)) & 0xFF;
                c->r[5] = (uint32_t)((int32_t)c->r[21] >> (c->r[7] & 31));
                c->r[5] = c->r[8] & c->r[5];
                c->r[9] = c->r[7] + 1;
                if (c->r[5] == 0) ARG(0) = (c->r[8] << (c->r[9] & 31)) & 0xFF;
                else ARG(0) = ((ARG(0) - c->r[8]) << (c->r[9] & 31)) & 0xFF;
                c->r[5] = c->r[20] - (c->r[7] << 3);
                ARG(0) <<= (c->r[5] & 31);
                c->r[7] += 1;
                c->r[10] |= ARG(0);
                c->r[7] &= 0xFF;
                ARG(0) = (int32_t)c->r[7] < 3;
                int more = ARG(0) != 0;
                ARG(0) = (uint32_t)((int32_t)c->r[22] >> (c->r[7] & 31));
                if (!more) break;
            } while (1);
            ARG(0) = c->r[2];
            c->r[5] = c->r[23];
            c->r[6] = c->r[18];
            c->r[7] = c->r[16];
            c->r[8] = c->r[10];
            c->r[9] = 0xE; c->r[31] = 0x088E7E9Cu; f_0880E788(c);
            ARG(0) = *W(c->r[29] + 40);
            ARG(0) = (uint32_t)S16(ARG(0) + 8) + 0x10;
            c->r[5] = (uint32_t)S16(0x08A3F2B4u) + 0xFFFFFFF0u;
            c->r[2] = (uint32_t)((int32_t)(c->r[5] << 16) >> 16);
            c->r[18] = (uint32_t)((int32_t)(ARG(0) << 16) >> 16);
        }
        c->r[7] = *W(c->r[29] + 52);
        ARG(0) = c->r[2];
        c->r[5] = c->r[16];
        c->r[6] = c->r[18];
        c->r[9] = 0xE;
        c->r[8] = 0xC000FF00u; c->r[31] = 0x088E7EE4u; f_0880E788(c);
        ARG(0) = *W(c->r[29] + 44);
        c->r[18] = (uint32_t)S16(0x08A3F2B4u);
        c->r[7] = 1;
        if (ARG(0) != 0) {
            c->r[19] = 2;
            c->r[17] = c->r[7];
            if (c->r[30] != 0) {
                ARG(0) = c->r[30] == c->r[7] ? 4 : 3;
                c->r[17] = ARG(0);
            }
            c->r[16] = c->r[20];
        } else {
            c->r[19] = c->r[7];
            c->r[17] = 0xB;
            c->r[16] = 8;
        }
        ARG(0) = *W(c->r[29] + 72);
        c->r[5] = c->r[30] + c->r[30];
        ARG(0) = c->r[5] + ARG(0);
        c->r[5] = c->r[19];
        c->r[6] = c->r[18];
        c->r[7] = c->r[23];
        c->r[8] = c->r[17]; c->r[31] = 0x088E7F48u; f_0880A6CC(c);
        ARG(0) = *W(c->r[29] + 68);
        c->r[5] = c->r[30] + c->r[30];
        c->r[5] = c->r[30] + c->r[5];
        c->r[6] = (uint32_t)S16(0x08A3F2B4u);
        ARG(0) = c->r[5] + ARG(0);
        c->r[6] += c->r[16];
        c->r[5] = 1;
        c->r[7] = c->r[23];
        c->r[8] = c->r[17]; c->r[31] = 0x088E7F74u; f_0880A6CC(c);
        c->r[18] = *W(c->r[29] + 40);
        c->r[16] = 0;
        c->r[18] = (uint32_t)S16(c->r[18] + 2); c->r[31] = 0x088E7F84u; f_088DD124(c);
        ARG(0) = (uint32_t)S16(c->r[29] + 38);
        if (ARG(0) == c->r[2]) c->r[16] = 0xA;
        ARG(0) = *W(c->r[29] + 84);
        c->r[5] = (uint32_t)S16(c->r[29] + 38);
        c->r[6] = c->r[18];
        c->r[7] = c->r[23];
        c->r[8] = 0x10;
        c->r[9] = c->r[16]; c->r[31] = 0x088E7FACu; f_088E4B5C(c);
        ARG(0) = *W(c->r[29] + 44);
        c->r[16] = ARG(0) != 0 ? 0 : 4;
        *W(c->r[29] + 92) = c->r[21];
        *W(c->r[29] + 88) = c->r[20];
        c->r[18] = *W(c->r[29] + 32);
        c->r[20] = *W(c->r[29] + 40);
        c->r[21] = *W(c->r[29] + 48);
        for (int m = 0; m < 3; m++) {
            ARG(0) = (uint32_t)S8(c->r[18] + m);
            c->r[6] = (uint32_t)S16(c->r[20] + 4 + 2 * m);
            ARG(0) = ARG(0) + ARG(0) + c->r[21];
            c->r[6] += c->r[16];
            c->r[5] = c->r[19];
            c->r[7] = c->r[23];
            c->r[8] = c->r[17]; c->r[31] = 0x088E7FF4u + 0x24 * m; f_0880A6CC(c);
        }
        ARG(0) = (uint32_t)S16(c->r[29] + 36);
        c->r[23] = *W(c->r[29] + 52);
        ARG(0) = (uint32_t)(int32_t)(int16_t)(ARG(0) + 1);
        c->r[5] = *W(c->r[29] + 64);
        *H(c->r[29] + 36) = (uint16_t)ARG(0);
        c->r[20] = *W(c->r[29] + 88);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        c->r[21] = *W(c->r[29] + 92);
    } while (c->r[5] != 0);
out:
    c->r[16] = *W(c->r[29] + 96);
    c->r[17] = *W(c->r[29] + 100);
    for (int k = 0; k < 6; k++) c->r[18 + k] = *W(c->r[29] + 104 + 4 * k);
    c->r[30] = *W(c->r[29] + 128);
    c->r[31] = *W(c->r[29] + 132);
    c->r[29] += 0x90;
}
