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

void f_088B8A2C(Cpu *c); void f_088B8A70(Cpu *c); void f_088B8AB4(Cpu *c); void f_088B8AF8(Cpu *c);
void f_088B8B3C(Cpu *c); void f_088B89E8(Cpu *c);

/* One of the stats page's upper lines (x 0x30 at y), lit or dim. */
static void stats_line(Cpu *c, uint32_t text, uint32_t y, int lit, uint32_t back) {
    ARG(0) = text; c->r[5] = 1; c->r[6] = 0x30; c->r[7] = y; c->r[8] = lit ? 0xB : 0xA;
    c->r[31] = back; f_0880A6CC(c);
}

/* (tail): the stats page from its fifth line (s7, y 0x6B) dim; the heading (fp) lit for line 6 with
 * the rest dim (0x088B8B3C), else 0x088B8AF8. */
SFA_FUNC(088B8AB4, stats_page_from_line5) {
    stats_line(c, c->r[23], 0x6B, 0, 0x088B8ACCu);
    ARG(0) = 6;
    if (c->r[18] != ARG(0)) { ARG(0) = c->r[30]; f_088B8AF8(c); return; }
    stats_line(c, c->r[30], 0x7A, 1, 0x088B8AF0u);
    ARG(0) = 7;
    f_088B8B3C(c);
}

/* (tail): the stats page from its fourth line (s6, y 0x5C) dim; the fifth lit for line 5 (then
 * 0x088B8AF8), else 0x088B8AB4. */
SFA_FUNC(088B8A70, stats_page_from_line4) {
    stats_line(c, c->r[22], 0x5C, 0, 0x088B8A88u);
    ARG(0) = 5;
    if (c->r[18] != ARG(0)) { ARG(0) = c->r[23]; f_088B8AB4(c); return; }
    stats_line(c, c->r[23], 0x6B, 1, 0x088B8AACu);
    ARG(0) = 6;
    f_088B8AF8(c);
}

/* (tail): the stats page from its third line (s4, y 0x4D) dim; the fourth lit for line 4 (then
 * 0x088B8AB4), else 0x088B8A70. */
SFA_FUNC(088B8A2C, stats_page_from_line3) {
    stats_line(c, c->r[20], 0x4D, 0, 0x088B8A44u);
    ARG(0) = 4;
    if (c->r[18] != ARG(0)) { ARG(0) = c->r[22]; f_088B8A70(c); return; }
    stats_line(c, c->r[22], 0x5C, 1, 0x088B8A68u);
    ARG(0) = 5;
    f_088B8AB4(c);
}

/* (tail): the stats page from its second line (s3, y 0x3E) dim, s0 3 (the 'none' look); the third lit
 * for line 3 (then 0x088B8A70), else 0x088B8A2C. */
SFA_FUNC(088B89E8, stats_page_from_line2) {
    stats_line(c, c->r[19], 0x3E, 0, 0x088B8A00u);
    c->r[16] = 3;
    if (c->r[18] != c->r[16]) { ARG(0) = c->r[20]; f_088B8A2C(c); return; }
    stats_line(c, c->r[20], 0x4D, 1, 0x088B8A24u);
    ARG(0) = 4;
    f_088B8A70(c);
}

/* (tail): the stats page from its title (s0, y 0x2F) dim; the second line lit for line 2 (then s0 3
 * and 0x088B8A2C), else 0x088B89E8. */
SFA_FUNC(088B89A4, stats_page_from_title) {
    stats_line(c, c->r[16], 0x2F, 0, 0x088B89BCu);
    ARG(0) = 2;
    if (c->r[18] != ARG(0)) { ARG(0) = c->r[19]; f_088B89E8(c); return; }
    stats_line(c, c->r[19], 0x3E, 1, 0x088B89E0u);
    c->r[16] = 3;
    f_088B8A2C(c);
}

void f_088DD114(Cpu *c);

/* (league, +43 its kind, +37 the rounds): the standings: the entrants (2 ^ n for kinds 4 / 5, n + 1 for
 * kinds 2 / 3; n 3 / 5 / 7 by 0x088DD114's count for the others, 3 for kinds 4 / 5) each scored over
 * the rounds played (+37 - 1, at most n) from the result bytes of 0x08B03F18 (7 per entrant: 1 a win
 * worth the round's points, 0 a draw worth half, others a loss; the points halve each round for kinds
 * 4 / 5) into its 4-byte record at 0x08B03F58 (wins, losses, draws, points), and the order at
 * 0x08B03F78 kept sorted by points then wins (s0..s2 and ra kept at the 0x10 frame). */
SFA_FUNC(088E586C, league_standings) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 43);
    *W(c->r[29] + 8) = c->r[18];
    c->r[18] = 4;
    *W(c->r[29] + 4) = c->r[17];
    *W(c->r[29] + 12) = c->r[31];
    c->r[17] = 0;
    if (ARG(0) == c->r[18] || ARG(0) == 5) {
        c->r[5] = *B(c->r[16] + 37) - 1;
        c->r[6] = 3;
        c->r[7] = (uint32_t)(int32_t)(int16_t)c->r[5];
    } else {
        c->r[31] = 0x088E58C0u; f_088DD114(c);
        ARG(0) = *B(c->r[16] + 37);
        c->r[5] = c->r[2];
        c->r[7] = (ARG(0) - 1) << 16;
        c->r[6] = 3;
        c->r[8] = (int32_t)c->r[5] < 4;
        ARG(0) = *B(c->r[16] + 43);
        c->r[7] = (uint32_t)((int32_t)c->r[7] >> 16);
        if (c->r[8] == 0) c->r[6] = (int32_t)c->r[5] < 6 ? 5 : 7;
        c->r[6] = (uint32_t)(int32_t)(int16_t)c->r[6];
    }
    if (ARG(0) == c->r[18] || ARG(0) == 5) {
        c->r[5] = 5;
        c->r[17] = (uint32_t)(int32_t)(int16_t)(1u << (c->r[6] & 31));
    } else {
        c->r[5] = 3;
        if (ARG(0) == 2 || ARG(0) == 3) c->r[17] = (uint32_t)(int32_t)(int16_t)(c->r[6] + 1);
    }
    ARG(0) = (int32_t)c->r[6] < (int32_t)c->r[7];
    if (ARG(0) != 0) c->r[7] = c->r[6];
    c->r[8] = 0;
    ARG(0) = (int32_t)c->r[8] < (int32_t)c->r[17];
    c->r[5] = 1;
    if (ARG(0) != 0) {
        c->r[6] = (uint32_t)(int32_t)(int16_t)(c->r[5] << (c->r[6] & 31));
        c->r[2] = 0x08B03F78u;
        c->r[9] = 0x08B03F58u;
        c->r[11] = 0x08B03F18u;
        ARG(0) = 5;
        c->r[3] = c->r[8] << 2;
        do {
            c->r[3] += c->r[9];
            *B(c->r[3] + 3) = 0;
            *B(c->r[3] + 2) = 0;
            *B(c->r[3] + 1) = 0;
            *B(c->r[3]) = 0;
            c->r[10] = *B(c->r[16] + 43);
            c->r[12] = 2;
            if (c->r[10] == c->r[18] || c->r[10] == ARG(0)) c->r[12] = c->r[6];
            c->r[14] = 0;
            c->r[10] = (int32_t)c->r[14] < (int32_t)c->r[7];
            if (c->r[10] != 0) {
                c->r[13] = (c->r[8] << 3) - c->r[8];
                c->r[10] = c->r[13] + c->r[14];
                do {
                    c->r[10] = (uint32_t)S8(c->r[10] + c->r[11]);
                    if (c->r[10] == c->r[5]) {
                        c->r[10] = (uint32_t)S8(c->r[3]) + 1;
                        c->r[15] = (uint32_t)S8(c->r[3] + 3);
                        *B(c->r[3]) = (uint8_t)c->r[10];
                        *B(c->r[3] + 3) = (uint8_t)(c->r[15] + c->r[12]);
                    } else if (c->r[10] == 0) {
                        c->r[10] = (uint32_t)S8(c->r[3] + 2) + 1;
                        c->r[15] = (uint32_t)S8(c->r[3] + 3);
                        c->r[24] = (uint32_t)((int32_t)c->r[12] >> 1);
                        *B(c->r[3] + 2) = (uint8_t)c->r[10];
                        *B(c->r[3] + 3) = (uint8_t)(c->r[15] + c->r[24]);
                    } else {
                        c->r[10] = (uint32_t)S8(c->r[3] + 1) + 1;
                        *B(c->r[3] + 1) = (uint8_t)c->r[10];
                    }
                    c->r[10] = *B(c->r[16] + 43);
                    if (c->r[10] == c->r[18] || c->r[10] == ARG(0)) {
                        c->r[10] = (uint32_t)((int32_t)c->r[12] >> 1);
                        c->r[12] = (uint32_t)(int32_t)(int16_t)c->r[10];
                    }
                    c->r[10] = c->r[14] + 1;
                    c->r[14] = (uint32_t)(int32_t)(int16_t)c->r[10];
                    c->r[10] = (int32_t)c->r[14] < (int32_t)c->r[7];
                    int more = c->r[10] != 0;
                    c->r[10] = c->r[13] + c->r[14];
                    if (!more) break;
                } while (1);
            }
            c->r[10] = c->r[8] + c->r[2];
            *B(c->r[10]) = (uint8_t)c->r[8];
            c->r[10] = c->r[8];
            while ((int32_t)c->r[10] > 0) {
                c->r[3] = c->r[10] + c->r[2];
                c->r[12] = (uint32_t)S8(c->r[3]);
                c->r[13] = (uint32_t)S8(c->r[3] - 1);
                c->r[15] = (uint32_t)(int32_t)(int8_t)c->r[13];
                c->r[14] = (c->r[12] << 2) + c->r[9];
                c->r[25] = (uint32_t)S8(c->r[14] + 3);
                c->r[24] = (c->r[15] << 2) + c->r[9];
                c->r[15] = (uint32_t)(int32_t)(int8_t)c->r[25];
                c->r[25] = (uint32_t)(int32_t)(int8_t)S8(c->r[24] + 3);
                c->r[31] = (int32_t)c->r[15] < (int32_t)c->r[25];
                if (c->r[31] != 0) break;
                if (c->r[15] == c->r[25]) {
                    c->r[15] = (uint32_t)S8(c->r[24]);
                    c->r[14] = (uint32_t)S8(c->r[14]);
                    c->r[14] = (int32_t)c->r[15] < (int32_t)c->r[14];
                    if (c->r[14] == 0) break;
                }
                c->r[10] -= 1;
                *B(c->r[3]) = (uint8_t)c->r[13];
                c->r[10] = (uint32_t)(int32_t)(int16_t)c->r[10];
                *B(c->r[3] - 1) = (uint8_t)c->r[12];
            }
            c->r[8] += 1;
            c->r[8] = (uint32_t)(int32_t)(int16_t)c->r[8];
            c->r[10] = (int32_t)c->r[8] < (int32_t)c->r[17];
            c->r[3] = c->r[8] << 2;
        } while (c->r[10] != 0);
    }
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[18] = *W(c->r[29] + 8);
    c->r[31] = *W(c->r[29] + 12);
    c->r[29] += 0x10;
}

/* The four select portraits (looks 13..20, +3): as 0x088C9F94's panels (batch 477) but by the jump
 * table at 0x08A00000 + toff (cases at case0, 0x58 apart), the character entry's byte at +off picking
 * the frame (+84, 0x08ACCC60 + 0x80) and facing (+11, 0x08ACCC8A). */
static void select_portrait_look(Cpu *c, uint32_t cur, uint32_t toff, uint32_t ents, uint32_t off_lo,
                                 uint32_t off_hi, uint32_t case0, uint32_t jr_pc) {
    static const uint32_t rows[4] = { 0x08A3C0FCu, 0x08A3C118u, 0x08A3C132u, 0x08A3C14Au };
    c->r[5] = *B(ARG(0) + 3) - 13;
    c->r[6] = c->r[5] < 8u;
    c->r[9] = 0x08B00000u;
    if (c->r[6] == 0) return;
    c->r[9] = 0x08B02E4Cu;
    c->r[10] = c->r[5];
    c->r[8] = (uint32_t)S16(c->r[9] + cur);
    c->r[7] = ents;
    c->r[6] = 0x08ACCC60u;
    c->r[8] += c->r[8];
    c->r[10] <<= 2;
    c->r[1] = *W(0x08A00000u + c->r[10] + toff);
    uint32_t t = c->r[1];
    c->r[5] = 0x08ACCC8Au;
    uint32_t d = t - case0;
    if (d % 0x58 != 0 || d / 0x58 >= 8) { rt_bad_jump(c, t, jr_pc); return; }
    uint32_t k = d / 0x58, off = k < 4 ? off_lo : off_hi;
    c->r[10] = rows[k & 3];
    c->r[8] = ((uint32_t)S16(c->r[8] + c->r[10]) << 4) + c->r[7];
    c->r[8] = (uint32_t)S8(c->r[8] + off);
    c->r[6] = *B(c->r[8] + c->r[6]) + 0x80;
    *H(ARG(0) + 84) = (uint16_t)c->r[6];
    c->r[6] = (uint32_t)S16(c->r[9] + cur);
    c->r[6] = c->r[6] + c->r[6] + c->r[10];
    c->r[6] = ((uint32_t)S16(c->r[6]) << 4) + c->r[7];
    c->r[6] = (uint32_t)S8(c->r[6] + off);
    c->r[5] = *B(c->r[6] + c->r[5]);
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
}

/* The first portrait (cursor +4). */
SFA_FUNC(088CAA44, select_portrait_a) { select_portrait_look(c, 4, 0xFFFFFFE0u, 0x08A07268u, 168, 8, 0x088CAA94u, 0x088CAA8Cu); }

/* The second portrait (cursor +6). */
SFA_FUNC(088CAD58, select_portrait_b) { select_portrait_look(c, 6, 0, 0x08A07268u, 648, 328, 0x088CADA8u, 0x088CADA0u); }

/* The third portrait (cursor +8). */
SFA_FUNC(088CB06C, select_portrait_c) { select_portrait_look(c, 8, 32, 0x08A07628u, 9, 169, 0x088CB0BCu, 0x088CB0B4u); }

/* The fourth portrait (cursor +10). */
SFA_FUNC(088CB380, select_portrait_d) { select_portrait_look(c, 10, 64, 0x08A07268u, 488, 808, 0x088CB3D0u, 0x088CB3C8u); }

void f_0880AEA8(Cpu *c); void f_0880A39C(Cpu *c); void f_08821F9C(Cpu *c); void f_0880ABD4(Cpu *c);

/* A side's portrait texture: the record's +376 entry (256 bytes each for character 0x29, else 160)
 * of the list, in its colour (+13), by 0x0880AEA8 (0, entry, 0, colour, 3). */
static void side_portrait(Cpu *c, uint32_t chr, uint32_t idx, uint32_t list, uint32_t colour,
                          uint32_t ra29, uint32_t ra) {
    int big = chr == 0x29;
    c->r[7] = colour;
    c->r[5] = big ? list + (idx << 8) : list + (idx << 7) + (idx << 5);
    ARG(0) = 0; c->r[6] = 0; c->r[8] = 3;
    c->r[31] = big ? ra29 : ra; f_0880AEA8(c);
}

/* (versus state, round): the round's start: the state cleared and stepped (+4 on, +125 / +43 set),
 * the round's flags reset (+15 / +6 set, +56 / +55 / +84 / +36 clear); both sides' portraits (lists
 * +0 / +4 of 0x092D9E00) in mode 7 with +79 4 / 5, mode 8 / 0xF or +146; otherwise each player side's
 * (+373 clear) portrait; then both marked (+373), +424 / +336 / +1 cleared and 0x0880A39C,
 * 0x08821F9C and 0x0880ABD4 (s0..s4 and ra kept at +32, 0x40 frame). */
SFA_FUNC(088D21C8, versus_round_start) {
    c->r[29] -= 0x40;
    c->r[6] = *H(ARG(0) + 4);
    *H(ARG(0) + 22) = 0;
    *H(ARG(0) + 4) = (uint16_t)(c->r[6] + 1);
    *H(ARG(0) + 20) = 0;
    *H(ARG(0) + 18) = 0;
    *H(ARG(0) + 16) = 0;
    *H(ARG(0) + 10) = 0;
    *H(ARG(0) + 8) = 0;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = 1;
    *H(ARG(0) + 6) = 0;
    *B(ARG(0) + 125) = 1;
    *B(ARG(0) + 43) = 1;
    *B(c->r[5] + 15) = 1;
    *B(c->r[5] + 6) = 1;
    *H(c->r[5] + 56) = 0;
    *B(c->r[5] + 55) = 0;
    *B(c->r[5] + 84) = 0;
    *B(c->r[5] + 36) = 0;
    *B(ARG(0) + 69) = 0;
    *B(ARG(0) + 57) = 0;
    *B(ARG(0) + 72) = 0;
    *B(ARG(0) + 93) = 0;
    *W(c->r[29] + 36) = c->r[17];
    c->r[6] = (uint32_t)S8(ARG(0) + 114);
    c->r[17] = 0x092E3EA0u;
    *W(c->r[29] + 44) = c->r[19];
    *B(ARG(0) + 92) = 0;
    c->r[7] = 7;
    *W(c->r[29] + 40) = c->r[18];
    *W(c->r[29] + 48) = c->r[20];
    *W(c->r[29] + 52) = c->r[31];
    c->r[19] = 0x092E4338u;
    int both = 1;
    if (c->r[6] == c->r[7]) {
        c->r[8] = (uint32_t)S8(c->r[5] + 79);
        c->r[9] = 4;
        if (c->r[8] != c->r[9]) {
            c->r[5] = (uint32_t)S8(c->r[5] + 79);
            c->r[7] = 5;
            if (c->r[5] != c->r[7]) c->r[5] = 8;
            else goto lit;
        } else goto lit;
    } else c->r[5] = 8;
    {
        int is8 = c->r[6] == c->r[5];
        c->r[5] = 0xF;
        if (!is8 && c->r[6] != c->r[5]) {
            ARG(0) = (uint32_t)S8(ARG(0) + 146);
            if (ARG(0) == 0) both = 0;
        }
    }
lit:
    if (both) {
        c->r[7] = (uint32_t)S8(c->r[17] + 338);
        c->r[5] = (uint32_t)S8(c->r[17] + 376);
        ARG(0) = *B(c->r[17] + 13);
        c->r[20] = 0x092D9E00u;
        c->r[6] = *W(c->r[20]);
        c->r[18] = 0x29;
        side_portrait(c, c->r[7], c->r[5], c->r[6], ARG(0), 0x088D22E4u, 0x088D231Cu);
        c->r[6] = *W(c->r[20] + 4);
        ARG(0) = (uint32_t)S8(c->r[19] + 338);
        c->r[5] = (uint32_t)S8(c->r[19] + 376);
        c->r[20] = *B(c->r[19] + 13);
        side_portrait(c, ARG(0), c->r[5], c->r[6], c->r[20], 0x088D2350u, 0x088D237Cu);
    } else {
        ARG(0) = (uint32_t)S8(c->r[17] + 373);
        if (ARG(0) == 0) {
            c->r[7] = (uint32_t)S8(c->r[17] + 338);
            c->r[5] = (uint32_t)S8(c->r[17] + 376);
            ARG(0) = *W(0x092D9E00u);
            c->r[8] = 0x29;
            c->r[6] = *B(c->r[17] + 13);
            side_portrait(c, c->r[7], c->r[5], ARG(0), c->r[6], 0x088D23C8u, 0x088D23F4u);
        }
        ARG(0) = (uint32_t)S8(c->r[19] + 373);
        if (ARG(0) == 0) {
            c->r[7] = (uint32_t)S8(c->r[19] + 338);
            ARG(0) = *W(0x092D9E00u + 4);
            c->r[5] = (uint32_t)S8(c->r[19] + 376);
            c->r[8] = 0x29;
            c->r[6] = *B(c->r[19] + 13);
            side_portrait(c, c->r[7], c->r[5], ARG(0), c->r[6], 0x088D2438u, 0x088D2464u);
        } else {
            ARG(0) = 0x092E0000u;
        }
    }
    *B(c->r[17] + 373) = (uint8_t)c->r[16];
    *B(c->r[19] + 373) = (uint8_t)c->r[16];
    *H(c->r[19] + 424) = 0;
    *H(c->r[17] + 424) = 0;
    *B(c->r[19] + 336) = 0;
    *B(c->r[17] + 336) = 0;
    *B(0x092E4C68u + 1) = 0;
    ARG(0) = 0x092E47D0u;
    *B(ARG(0) + 1) = 0;
    *B(c->r[19] + 1) = 0;
    *B(c->r[17] + 1) = 0;
    c->r[31] = 0x088D24A0u; f_0880A39C(c);
    c->r[31] = 0x088D24A8u; f_08821F9C(c);
    c->r[31] = 0x088D24B0u; f_0880ABD4(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[19] = *W(c->r[29] + 44);
    c->r[20] = *W(c->r[29] + 48);
    c->r[31] = *W(c->r[29] + 52);
    c->r[29] += 0x40;
}

void f_08823338(Cpu *c); void f_08822F54(Cpu *c); void f_08822F1C(Cpu *c);

/* A 0x354-byte palette block copied from src to dst two words at a time, each pair's next word read
 * before the pair is written (r4 src, r5 0x350, r6 0, r7 / r9 the last word's places, r8 its value). */
static void copy_palette_354(Cpu *c, uint32_t src, uint32_t dst) {
    c->r[4] = src;
    c->r[5] = 0; c->r[6] = 0x6A; c->r[9] = dst;
    c->r[7] = src;
    c->r[8] = *W(c->r[7]);
    do {
        c->r[7] = *W(c->r[7] + 4);
        *W(c->r[9]) = c->r[8];
        c->r[5] += 8;
        *W(c->r[9] + 4) = c->r[7];
        c->r[7] = c->r[4] + c->r[5];
        c->r[6] -= 1;
        c->r[8] = *W(c->r[7]);
        c->r[9] = dst + c->r[5];
    } while (c->r[6] != 0);
    *W(c->r[9]) = c->r[8];
}

/* (menu): the three option rows built (the menu's +1 counted, 0x092E88A0's +18 / +22 set to -161 /
 * 20): each row's palette (by its kind +9 and row from the byte tables at 0x08A3C650 / 0x08A3C665,
 * blocks at 0x09517E38 / 0x0951A980 by whether 0x08A05898 is set) copied to 0x09524AF0 + row * 0x354,
 * then its frame (0x85 look 8 at x 32, y 0x90 - row * 32), its two parts (looks 9 and 0xD), the
 * cursor (0x12), the two labels (0x26 looks 0 / 2) and the shine (0x7D), each tied to its parent
 * (+88) and row (+78) (s0..s7, fp and ra kept at +32, 0x50 frame). */
SFA_FUNC(088CDA04, option_rows_build) {
    c->r[29] -= 0x50;
    c->r[5] = (uint32_t)S8(ARG(0) + 1) + 1;
    *B(ARG(0) + 1) = (uint8_t)c->r[5];
    c->r[5] = 0x092E88A0u;
    c->r[6] = 0xFFFFFF5Fu;
    c->r[7] = 0x14;
    *H(c->r[5] + 18) = (uint16_t)c->r[6];
    *H(c->r[5] + 22) = (uint16_t)c->r[7];
    c->r[5] = 0x08A3C650u;
    *W(c->r[29] + 20) = c->r[5];
    *W(c->r[29] + 36) = c->r[17];
    *W(c->r[29] + 48) = c->r[20];
    *W(c->r[29] + 60) = c->r[23];
    *W(c->r[29] + 64) = c->r[30];
    c->r[6] = 0x09517E38u;
    c->r[5] = 0x09524AF0u;
    *W(c->r[29] + 40) = c->r[18];
    *W(c->r[29] + 44) = c->r[19];
    *W(c->r[29] + 52) = c->r[21];
    *W(c->r[29] + 56) = c->r[22];
    c->r[18] = 0;
    *W(c->r[29] + 16) = c->r[6];
    c->r[22] = 0x20;
    c->r[21] = 0x90;
    c->r[17] = c->r[5];
    c->r[19] = ARG(0);
    c->r[30] = 0x08A3C665u;
    c->r[23] = 0x0951A980u;
    c->r[20] = 0x08B02E70u;
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 68) = c->r[31];
    do {
        ARG(0) = (uint32_t)S8(c->r[19] + 9);
        c->r[5] = 0x08A00000u;
        c->r[6] = ARG(0) + ARG(0);
        c->r[5] = *W(c->r[5] + 22680);
        ARG(0) = ARG(0) + c->r[6] + c->r[18];
        uint32_t tab, blocks;
        if (c->r[5] == 0) {
            c->r[5] = *W(c->r[29] + 20);
            c->r[6] = 0x354;
            tab = c->r[5];
            blocks = *W(c->r[29] + 16);
            c->r[7] = blocks;
        } else {
            tab = c->r[30];
            c->r[5] = 0x354;
            blocks = c->r[23];
        }
        ARG(0) = (uint32_t)S8(ARG(0) + tab);
        int64_t m = (int64_t)(int32_t)ARG(0) * 0x354;
        c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
        copy_palette_354(c, c->lo + blocks, c->r[17]);

        ARG(0) = 0x85; c->r[5] = 8;
        c->r[31] = 0x088CDB80u; f_08822EAC(c);
        c->r[16] = c->r[2];
        ARG(0) = c->r[18] << 5;
        if (c->r[16] != 0) {
            /* the frame */
            *H(c->r[16] + 18) = (uint16_t)c->r[22];
            ARG(0) = c->r[21] - ARG(0);
            *W(c->r[29] + 28) = c->r[21];
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            *W(c->r[16] + 88) = c->r[20];
            *W(c->r[29] + 24) = c->r[20];
            *B(c->r[16] + 78) = (uint8_t)c->r[18];
            /* its first part, 0xF0 right and 8 down */
            ARG(0) = 0x85; c->r[5] = 9;
            c->r[31] = 0x088CDBB4u; f_08822EAC(c);
            ARG(0) = (uint32_t)S16(c->r[16] + 18);
            c->r[20] = c->r[2];
            *H(c->r[20] + 18) = (uint16_t)(ARG(0) + 0xF0);
            ARG(0) = (uint32_t)S16(c->r[16] + 22);
            *W(c->r[20] + 88) = c->r[16];
            *H(c->r[20] + 22) = (uint16_t)(ARG(0) + 8);
            *B(c->r[20] + 78) = (uint8_t)c->r[18];
            c->r[5] = (uint32_t)S8(c->r[17] + 1);
            ARG(0) = 0x85;
            *H(c->r[20] + 32) = (uint16_t)c->r[5];
            /* its second part */
            c->r[5] = 0xD; c->r[31] = 0x088CDBF4u; f_08822EAC(c);
            c->r[21] = c->r[2];
            *W(c->r[21] + 88) = c->r[20];
            *B(c->r[21] + 78) = (uint8_t)c->r[18];
            /* the cursor, 360 left of the part and 1 down */
            ARG(0) = 0x12; c->r[5] = 0;
            c->r[31] = 0x088CDC0Cu; f_08823338(c);
            *W(c->r[2] + 124) = c->r[20];
            ARG(0) = (uint32_t)S16(c->r[20] + 18);
            c->r[5] = 0;
            *H(c->r[2] + 6) = (uint16_t)(ARG(0) - 360);
            ARG(0) = (uint32_t)S16(c->r[20] + 22);
            *H(c->r[2] + 94) = (uint16_t)c->r[18];
            *H(c->r[2] + 10) = (uint16_t)(ARG(0) + 1);
            /* the first label, 44 right and 24 up of the part */
            ARG(0) = 0x26; c->r[31] = 0x088CDC38u; f_08822F54(c);
            *W(c->r[2] + 88) = c->r[20];
            ARG(0) = (uint32_t)S16(c->r[20] + 18);
            *W(c->r[20] + 40) = c->r[2];
            *H(c->r[2] + 18) = (uint16_t)(ARG(0) + 0x2C);
            ARG(0) = (uint32_t)S16(c->r[20] + 22);
            *H(c->r[2] + 22) = (uint16_t)(ARG(0) - 24);
            c->r[5] = (uint32_t)S8(c->r[17] + 1);
            ARG(0) = 0x26;
            *H(c->r[2] + 32) = (uint16_t)c->r[5];
            /* the second label */
            c->r[5] = 2; c->r[31] = 0x088CDC74u; f_08822F54(c);
            *W(c->r[2] + 88) = c->r[21];
            *W(c->r[21] + 40) = c->r[2];
            *B(c->r[2] + 78) = (uint8_t)c->r[18];
            /* the shine, as the first part */
            ARG(0) = 0x7D; c->r[5] = 0;
            c->r[31] = 0x088CDC8Cu; f_08822F1C(c);
            ARG(0) = (uint32_t)S16(c->r[16] + 18);
            *H(c->r[2] + 18) = (uint16_t)(ARG(0) + 0xF0);
            ARG(0) = (uint32_t)S16(c->r[16] + 22);
            *W(c->r[2] + 88) = c->r[16];
            *H(c->r[2] + 22) = (uint16_t)(ARG(0) + 8);
            *B(c->r[2] + 78) = (uint8_t)c->r[18];
            c->r[20] = *W(c->r[29] + 24);
            c->r[21] = *W(c->r[29] + 28);
        }
        c->r[18] += 1;
        ARG(0) = (int32_t)c->r[18] < 3;
        c->r[17] += 0x354;
    } while (ARG(0) != 0);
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

void f_088219B0(Cpu *c); void f_08821424(Cpu *c);

/* One axis of a thrown piece (r5 its motion block at +0x60): two 16.16 positions (+pos, +pos2) moved by
 * their speeds (<< 8) and the speeds by their pulls; once the parent's +132 is no longer above the
 * second position's whole part, the axis lands (flag 0xFF, the whole part set to the piece's +132). */
static void piece_axis(Cpu *c, uint32_t v, uint32_t pos, uint32_t v2, uint32_t pos2, uint32_t a,
                       uint32_t a2, uint32_t flag) {
    c->r[6] = (uint32_t)S16(c->r[5] + v);
    c->r[7] = *W(c->r[5] + pos);
    c->r[6] <<= 8;
    c->r[8] = (uint32_t)S16(c->r[5] + v2);
    c->r[9] = *W(c->r[5] + pos2);
    c->r[6] = c->r[7] + c->r[6];
    *W(c->r[5] + pos) = c->r[6];
    c->r[6] = c->r[8] << 8;
    c->r[7] = (uint32_t)S16(c->r[5] + v);
    c->r[6] = c->r[9] + c->r[6];
    c->r[8] = (uint32_t)S16(c->r[5] + a);
    *W(c->r[5] + pos2) = c->r[6];
    c->r[6] = (uint32_t)S16(c->r[5] + v2);
    c->r[7] = c->r[7] + c->r[8];
    c->r[8] = (uint32_t)S16(c->r[5] + a2);
    *H(c->r[5] + v) = (uint16_t)c->r[7];
    c->r[6] = c->r[6] + c->r[8];
    *H(c->r[5] + v2) = (uint16_t)c->r[6];
    c->r[6] = (uint32_t)S16(c->r[17] + 132);
    c->r[7] = (uint32_t)S16(c->r[5] + pos2 + 2);
    c->r[6] = (int32_t)c->r[6] < (int32_t)c->r[7];
    if (c->r[6] != 0) return;
    c->r[6] = 0xFF;
    c->r[7] = (uint32_t)S16(c->r[16] + 132);
    *B(c->r[16] + flag) = (uint8_t)c->r[6];
    *H(c->r[5] + pos2 + 2) = (uint16_t)c->r[7];
}

/* (piece, +88 its parent): a piece knocked off a parent. State 0 places it 14 to the parent's facing
 * side (+11) and 14 down, gives it 0x08A679B8's +92 look and frees it at once (0x08821424); state 1
 * waits for the parent's +77, then sets its throw (x speed -0x340 / -0x2C0 with the facing flipped,
 * from 4 / 0x11 off the piece; y speeds 0x500 / 0x400 with pulls -0xA0) with the second positions
 * 0x34 / 0x4D below. Each step after moves both axes until each lands, shows the first or second
 * position by the frame (0x08E75910's +66 + +59 odd for the second), counts the landing (+4) and
 * frees the piece once the shown axis has landed (s0, s1 and ra kept at +16). */
SFA_FUNC(08929894, thrown_piece) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 88);
    if (ARG(0) == 0) {
        ARG(0) = 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = c->r[5] == 0 ? 0xFFFFFFF2u : 0xE;
        c->r[5] = (uint32_t)S16(c->r[17] + 18);
        *H(c->r[16] + 18) = (uint16_t)(c->r[5] + ARG(0));
        ARG(0) = (uint32_t)S16(c->r[17] + 22);
        c->r[5] = 0x08A60000u;
        *H(c->r[16] + 22) = (uint16_t)(ARG(0) + 0xE);
        ARG(0) = 0x08A679B8u;
        c->r[5] = *W(ARG(0) + 92);
        ARG(0) = c->r[16]; c->r[31] = 0x089298F8u; f_0882196C(c);
        goto free_piece;
    }
    c->r[5] = 1;
    if (ARG(0) == c->r[5]) {
        int waiting = S8(c->r[17] + 77) != 0;
        ARG(0) = 2;
        if (waiting) goto free_piece;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        *H(c->r[16] + 16) = 0;
        *B(c->r[16] + 7) = 0;
        ARG(0) = *B(c->r[16] + 11);
        *B(c->r[16] + 6) = 0;
        c->r[5] = c->r[16] + 0x60;
        if (ARG(0) == 0) {
            ARG(0) = 0xFFFC0000u; *W(c->r[5] + 16) = ARG(0);
            ARG(0) = 0xFFEF0000u; c->r[6] = 0xFFFFFCC0u;
            *W(c->r[5] + 20) = ARG(0);
            ARG(0) = 0xFFFFFD40u;
        } else {
            ARG(0) = 0x40000u; *W(c->r[5] + 16) = ARG(0);
            ARG(0) = 0x110000u; c->r[6] = 0x340;
            *W(c->r[5] + 20) = ARG(0);
            ARG(0) = 0x2C0;
        }
        *H(c->r[5]) = (uint16_t)c->r[6];
        *H(c->r[5] + 2) = (uint16_t)ARG(0);
        *H(c->r[5] + 8) = 0;
        ARG(0) = 0x500;
        *H(c->r[5] + 10) = 0;
        c->r[6] = 0x400;
        *H(c->r[5] + 4) = (uint16_t)ARG(0);
        ARG(0) = 0xFFFFFF60u;
        *H(c->r[5] + 6) = (uint16_t)c->r[6];
        *H(c->r[5] + 12) = (uint16_t)ARG(0);
        *H(c->r[5] + 14) = (uint16_t)ARG(0);
        ARG(0) = *W(c->r[5] + 16);
        c->r[6] = *W(c->r[16] + 16);
        c->r[7] = *W(c->r[5] + 20);
        *W(c->r[5] + 16) = ARG(0) + c->r[6];
        ARG(0) = *W(c->r[16] + 16);
        c->r[6] = *W(c->r[5] + 24);
        *W(c->r[5] + 20) = c->r[7] + ARG(0);
        ARG(0) = *W(c->r[16] + 20);
        c->r[7] = 0x340000u;
        ARG(0) = ARG(0) + c->r[6] + c->r[7];
        *W(c->r[5] + 24) = ARG(0);
        ARG(0) = *W(c->r[16] + 20);
        c->r[6] = *W(c->r[5] + 28);
        c->r[7] = 0x4D0000u;
        ARG(0) = ARG(0) + c->r[6] + c->r[7];
        *W(c->r[5] + 28) = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089299F8u; f_088219B0(c);
    c->r[6] = *B(c->r[16] + 6);
    c->r[5] = c->r[16] + 0x60;
    ARG(0) = 0xFF;
    if (c->r[6] == 0) piece_axis(c, 0, 16, 4, 24, 8, 12, 6);
    c->r[6] = *B(c->r[16] + 7);
    if (c->r[6] == 0) piece_axis(c, 2, 20, 6, 28, 10, 14, 7);
    c->r[6] = 0x08E75910u;
    c->r[7] = (uint32_t)S8(c->r[6] + 66);
    c->r[8] = (uint32_t)S8(c->r[6] + 59);
    c->r[7] = (c->r[7] + c->r[8]) & 1;
    c->r[6] = *B(c->r[16] + 6);
    if (c->r[7] == 0) {
        c->r[7] = (uint32_t)S16(c->r[5] + 18);
        c->r[8] = c->r[6] & 0xFF;
        *H(c->r[16] + 18) = (uint16_t)c->r[7];
        c->r[5] = (uint32_t)S16(c->r[5] + 26);
        c->r[7] = c->r[8] << 16;
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    } else {
        c->r[7] = (uint32_t)S16(c->r[5] + 22);
        c->r[8] = *B(c->r[16] + 7);
        *H(c->r[16] + 18) = (uint16_t)c->r[7];
        c->r[5] = (uint32_t)S16(c->r[5] + 30);
        c->r[7] = c->r[8] & 0xFF;
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)(c->r[7] << 16) >> 16);
    }
    if (c->r[6] == ARG(0)) {
        c->r[6] = *B(c->r[16] + 7);
        if (c->r[6] == ARG(0)) {
            ARG(0) = *B(c->r[16] + 4) + 1;
            *B(c->r[16] + 4) = (uint8_t)ARG(0);
        }
    }
    if (c->r[5] != 0) goto out;
free_piece:
    ARG(0) = c->r[16]; c->r[31] = 0x08929B78u; f_08821424(c);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}
