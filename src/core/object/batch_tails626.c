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
void f_0880A6CC(Cpu *c); void f_0880A7B0(Cpu *c); void f_088C1450(Cpu *c); void f_088C1608(Cpu *c);
void f_088C1750(Cpu *c);

#define CUR 0x08B02E3Cu   /* the cursor block: +8 the mode, +4 / +6 the modes' first rows */

/* A page's four rows of three-digit values (hex, leading zeroes blank) as the original's
 * first three pages run it: the record for (first row + row) through the s7 list, its value
 * at s6 + 20 record + off, written into the row's buffer (r[buf] + 8 row) and drawn at the
 * r[text] rects (0x0880A6CC). s3 / s1 the digit and blank tables, t2 the leading flag, t1
 * the shift, a1 the next place. */
static void value_rows(Cpu *c, uint32_t cur, uint32_t off, int buf, int text, uint32_t ra) {
    c->r[18] = 0;
    do {
        ARG(0) += c->r[18];
        ARG(0) += ARG(0);
        ARG(0) += c->r[23];
        ARG(0) = (uint32_t)S16(ARG(0));
        c->r[7] = c->r[18] << 3;
        c->r[5] = ARG(0) << 4;
        ARG(0) <<= 2;
        ARG(0) = c->r[5] + ARG(0) + c->r[22];
        c->r[8] = (uint32_t)S16(ARG(0) + off);
        ARG(0) = c->r[7] + c->r[buf];
        c->r[10] = 1;
        c->r[9] = 8;
        c->r[6] = ARG(0);
        c->r[5] = c->r[8] >> (c->r[9] & 31);
        for (;;) {
            c->r[11] = c->r[5] & 0xF;
            c->r[2] = c->r[11];
            c->r[5] = c->r[6] + 1;
            if (c->r[2] != 0) c->r[10] = 0;
            c->r[11] = (uint32_t)S8(c->r[11] + (c->r[10] == 0 ? c->r[16] : c->r[17]));
            *B(c->r[6]) = (uint8_t)c->r[11];
            c->r[6] = c->r[5];
            c->r[9] = (c->r[9] - 4) & 0xFFFF;
            if (c->r[9] == 0) break;
            c->r[5] = c->r[8] >> (c->r[9] & 31);
        }
        c->r[6] = (uint32_t)S8((c->r[8] & 0xF) + c->r[16]);
        c->r[7] += c->r[text];
        *B(c->r[5]) = (uint8_t)c->r[6];
        c->r[5] = (uint32_t)S16(c->r[7]);
        c->r[6] = (uint32_t)S16(c->r[7] + 2);
        c->r[8] = (uint32_t)S16(c->r[7] + 6);
        c->r[7] = (uint32_t)S16(c->r[7] + 4);
        c->r[31] = ra; f_0880A6CC(c);
        c->r[18] = (c->r[18] + 1) & 0xFFFF;
        c->r[5] = (int32_t)c->r[18] < 4;
        ARG(0) = (uint32_t)S16(c->r[19] + cur);
    } while (c->r[5] != 0);
}

/* The four rows' names on a left page (0x088C1750 copies the record's name from s6 +
 * nameoff, 20 a record, into the buffers at buf2.., drawn at x 0x08A3B83E, the 0x08A3B868 y
 * column): the first row's record by the s7 list, the others by their own lists (sp + 44 /
 * 40 / 36). r[rr] the row's buffer, r[ry] the y column. */
static void name_rows_left(Cpu *c, uint32_t cur, uint32_t nameoff, uint32_t buf2, uint32_t col,
                           int rr, int ry, const uint32_t ra[8]) {
    uint32_t sp = c->r[29];
    ARG(0) += ARG(0);
    ARG(0) += c->r[23];
    ARG(0) = (uint32_t)S16(ARG(0));
    c->r[18] = c->r[22] + nameoff;
    c->r[5] = (ARG(0) << 4) + (ARG(0) << 2) + c->r[18];
    c->r[20] = buf2;
    ARG(0) = c->r[20]; c->r[31] = ra[0]; f_088C1750(c);
    c->r[21] = 0x08A40000u;
    c->r[6] = (uint32_t)S16(0x08A3B83Eu);
    c->r[7] = (uint32_t)S16(0x08A3B868u);
    ARG(0) = c->r[20]; c->r[5] = 1; c->r[8] = col;
    c->r[31] = ra[1]; f_0880A6CC(c);
    static const uint32_t lists[3] = { 44, 40, 36 };
    for (int i = 1; i <= 3; i++) {
        ARG(0) = (uint32_t)S16(c->r[19] + cur);
        c->r[5] = *W(sp + lists[i - 1]);
        ARG(0) = ARG(0) + ARG(0) + c->r[5];
        c->r[5] = (uint32_t)S16(ARG(0));
        int row = rr;
        if (i < 3) c->r[rr] = c->r[20] + 4 * (uint32_t)i;
        else { c->r[20] += 0xC; row = 20; }
        c->r[6] = c->r[5] << 4;
        c->r[5] <<= 2;
        c->r[5] = c->r[6] + c->r[5];
        ARG(0) = c->r[row];
        c->r[5] += c->r[18];
        c->r[31] = ra[2 * i]; f_088C1750(c);
        if (i == 1) c->r[ry] = *W(sp + 32);
        c->r[6] = (uint32_t)S16(c->r[21] - 18370);
        c->r[7] = (uint32_t)S16(c->r[ry] + 2 * (uint32_t)i);
        ARG(0) = c->r[row]; c->r[5] = 1; c->r[8] = col;
        c->r[31] = ra[2 * i + 1]; f_0880A6CC(c);
    }
}

/* The same on a right page (x 0x08A3B840; s0 the name base, s1 the buffers, s4 the row's
 * buffer, s5 the y column 0x08A3B868), then the screen's footer text. */
static void name_rows_right(Cpu *c, uint32_t cur, uint32_t nameoff, uint32_t buf2, uint32_t col,
                            const uint32_t ra[8], uint32_t footer, uint32_t fra) {
    uint32_t sp = c->r[29];
    ARG(0) += ARG(0);
    ARG(0) += c->r[23];
    ARG(0) = (uint32_t)S16(ARG(0));
    c->r[16] = c->r[22] + nameoff;
    c->r[5] = (ARG(0) << 4) + (ARG(0) << 2) + c->r[16];
    c->r[17] = buf2;
    ARG(0) = c->r[17]; c->r[31] = ra[0]; f_088C1750(c);
    c->r[18] = 0x08A3B83Eu;
    c->r[6] = (uint32_t)S16(c->r[18] + 2);
    c->r[7] = (uint32_t)S16(0x08A3B868u);
    ARG(0) = c->r[17]; c->r[5] = 1; c->r[8] = col;
    c->r[31] = ra[1]; f_0880A6CC(c);
    static const uint32_t lists[3] = { 44, 40, 36 };
    for (int i = 1; i <= 3; i++) {
        ARG(0) = (uint32_t)S16(c->r[19] + cur);
        c->r[5] = *W(sp + lists[i - 1]);
        ARG(0) = ARG(0) + ARG(0) + c->r[5];
        c->r[5] = (uint32_t)S16(ARG(0));
        int row = 20;
        if (i < 3) c->r[20] = c->r[17] + 4 * (uint32_t)i;
        else { c->r[17] += 0xC; row = 17; }
        c->r[6] = c->r[5] << 4;
        c->r[5] <<= 2;
        c->r[5] = c->r[6] + c->r[5];
        ARG(0) = c->r[row];
        c->r[5] += c->r[16];
        c->r[31] = ra[2 * i]; f_088C1750(c);
        c->r[6] = (uint32_t)S16(c->r[18] + 2);
        c->r[7] = (uint32_t)S16(c->r[21] + 2 * (uint32_t)i);
        ARG(0) = c->r[row]; c->r[5] = 1; c->r[8] = col;
        c->r[31] = ra[2 * i + 1]; f_0880A6CC(c);
    }
    ARG(0) = footer; c->r[5] = 2; c->r[6] = 0x130; c->r[7] = 0xC0; c->r[8] = 9;
    c->r[31] = fra; f_0880A6CC(c);
}

/* the mode's first row moved by either pad (0x088C1450, 37 rows), then the screen's tables */
static void mode_setup(Cpu *c, uint32_t cur, uint32_t ra1, uint32_t ra2) {
    uint32_t sp = c->r[29];
    ARG(0) = c->r[21]; c->r[6] = 0x25;
    c->r[31] = ra1; f_088C1450(c);
    *H(c->r[19] + cur) = (uint16_t)c->r[2];
    c->r[5] = (uint32_t)S16(c->r[19] + cur);
    ARG(0) = c->r[16]; c->r[6] = 0x25;
    c->r[31] = ra2; f_088C1450(c);
    *H(c->r[19] + cur) = (uint16_t)c->r[2];
    *W(sp + 44) = 0x08A3B6CEu;
    *W(sp + 32) = 0x08A3B868u;
    *W(sp + 40) = 0x08A3B71Eu;
    *W(sp + 36) = 0x08A3B76Eu;
    c->r[5] = 0x08A3B76Eu;
    c->r[6] = 0x08A3B868u;
    ARG(0) = (uint32_t)S16(c->r[19] + cur);
    c->r[17] = 0x08A3B642u;   /* blank */
    c->r[16] = 0x08A3B638u;   /* digits */
    c->r[23] = 0x08A3B67Cu;   /* the first row's list */
    c->r[22] = 0x08A05AA8u;   /* the records */
    c->r[18] = 0;
}

static const uint32_t RA_A[8] = { 0x088C20F8u, 0x088C2118u, 0x088C2148u, 0x088C2164u, 0x088C2194u, 0x088C21ACu, 0x088C21DCu, 0x088C21F4u };
static const uint32_t RA_B[8] = { 0x088C2308u, 0x088C232Cu, 0x088C235Cu, 0x088C2374u, 0x088C23A4u, 0x088C23BCu, 0x088C23ECu, 0x088C2404u };
static const uint32_t RA_C[8] = { 0x088C25BCu, 0x088C25DCu, 0x088C260Cu, 0x088C2628u, 0x088C2658u, 0x088C2670u, 0x088C26A0u, 0x088C26B8u };
static const uint32_t RA_D[8] = { 0x088C27E0u, 0x088C2804u, 0x088C2834u, 0x088C284Cu, 0x088C287Cu, 0x088C2894u, 0x088C28C4u, 0x088C28DCu };

enum { TR_START, TR_AT_MODE1, TR_AT_MODE0 };

/* (x): the time records screen, as the records screen 0x088C0D00 with three-digit values:
 * either pad's 0x100 leaves (x +4 3); the titles, the mode (0x088C1608), and for the mode
 * (0 / 1) its first row and both pages (values at records +2292 / +3052 or +3812 / +5332,
 * names at +2284 / +3044 or +3804 / +5324) and the mode's footer. A 0x60 frame keeping
 * s0..s7, fp and ra; two more entries where the original branches in for each mode. */
static void time_records_run(Cpu *c, int entry) {
    uint32_t sp;
    if (entry == TR_AT_MODE1) { sp = c->r[29]; ARG(0) = (int32_t)ARG(0) < 2; goto mode_pick; }
    if (entry == TR_AT_MODE0) { sp = c->r[29]; c->r[5] = (uint32_t)S16(c->r[19] + 4); goto mode0; }
    c->r[29] -= 0x60;
    sp = c->r[29];
    *W(sp + 76) = c->r[21];
    c->r[21] = 0x08E75BA0u;
    c->r[5] = (*W(c->r[21] + 12) | *W(c->r[21] + 56)) & 0x100;
    *W(sp + 56) = c->r[16];
    *W(sp + 60) = c->r[17];
    *W(sp + 64) = c->r[18];
    *W(sp + 68) = c->r[19];
    *W(sp + 72) = c->r[20];
    *W(sp + 80) = c->r[22];
    *W(sp + 84) = c->r[23];
    *W(sp + 88) = c->r[30];
    *W(sp + 92) = c->r[31];
    {
        int leave = c->r[5] != 0;
        c->r[5] = 3;
        if (leave) { *B(ARG(0) + 4) = 3; goto out; }
    }
    ARG(0) = 0x089FFE38u; c->r[5] = 2; c->r[6] = 0x20; c->r[7] = 0x10; c->r[8] = 0xB;
    c->r[31] = 0x088C1ED0u; f_0880A6CC(c);
    ARG(0) = 0x089FFE50u; c->r[5] = 1; c->r[6] = 0x7A; c->r[7] = 0xC0; c->r[8] = 0xB;
    c->r[31] = 0x088C1EECu; f_0880A6CC(c);
    ARG(0) = 0; c->r[5] = 0xAA; c->r[6] = 0xC0;
    c->r[31] = 0x088C1EFCu; f_0880A7B0(c);
    c->r[19] = CUR;
    c->r[5] = (uint32_t)S16(CUR + 8);
    ARG(0) = c->r[21]; c->r[6] = 1;
    c->r[31] = 0x088C1F14u; f_088C1608(c);
    *H(CUR + 8) = (uint16_t)c->r[2];
    c->r[16] = c->r[21] + 0x2C;
    c->r[5] = (uint32_t)S16(CUR + 8);
    ARG(0) = c->r[16]; c->r[6] = 1;
    c->r[31] = 0x088C1F2Cu; f_088C1608(c);
    *H(CUR + 8) = (uint16_t)c->r[2];
    ARG(0) = (uint32_t)S16(CUR + 8);
    if ((int32_t)ARG(0) > 0) {
        ARG(0) = (int32_t)ARG(0) < 2;
        goto mode_pick;
    }
    if ((int32_t)ARG(0) < 0) goto out;
    c->r[5] = (uint32_t)S16(CUR + 4);
mode0:
    mode_setup(c, 4, 0x088C1F70u, 0x088C1F84u);
    c->r[21] = 0x08A3B538u;
    c->r[20] = 0x08A3B7BEu;
    c->r[30] = 0x08A3B558u;
    value_rows(c, 4, 2292, 21, 20, 0x088C20ACu);
    *W(sp + 48) = c->r[23];
    *W(sp + 52) = c->r[22];
    name_rows_left(c, 4, 0x8EC, 0x08A3B5B8u, 1, 23, 22, RA_A);
    ARG(0) = (uint32_t)S16(c->r[19] + 4);
    c->r[21] = c->r[22];
    c->r[20] = 0x08A3B7DEu;
    c->r[23] = *W(sp + 48);
    c->r[22] = *W(sp + 52);
    value_rows(c, 4, 3052, 30, 20, 0x088C22C4u);
    name_rows_right(c, 4, 0xBE4, 0x08A3B5D8u, 4, RA_B, 0x089FFE64u, 0x088C2420u);
    goto out;
mode_pick:
    if (ARG(0) == 0) goto out;
    c->r[5] = (uint32_t)S16(c->r[19] + 6);
    mode_setup(c, 6, 0x088C2434u, 0x088C2448u);
    c->r[21] = 0x08A3B578u;
    c->r[20] = 0x08A3B7FEu;
    c->r[30] = 0x08A3B598u;
    value_rows(c, 6, 3812, 21, 20, 0x088C2570u);
    *W(sp + 48) = c->r[16];
    *W(sp + 52) = c->r[30];
    name_rows_left(c, 6, 0xEDC, 0x08A3B5F8u, 6, 30, 16, RA_C);
    ARG(0) = (uint32_t)S16(c->r[19] + 6);
    c->r[21] = c->r[16];
    c->r[20] = 0x08A3B81Eu;
    c->r[30] = *W(sp + 52);
    c->r[18] = 0;
    c->r[16] = *W(sp + 48);
    /* the second page's values, as the original runs this last one */
    do {
        ARG(0) += c->r[18];
        ARG(0) += ARG(0);
        ARG(0) += c->r[23];
        c->r[5] = (uint32_t)S16(ARG(0));
        ARG(0) = 1;
        c->r[6] = (c->r[5] << 4) + (c->r[5] << 2);
        c->r[7] = c->r[18] << 3;
        c->r[6] += c->r[22];
        c->r[10] = c->r[7] + c->r[30];
        c->r[5] = 8;
        c->r[6] = (uint32_t)S16(c->r[6] + 5332);
        c->r[8] = c->r[10];
        c->r[9] = c->r[6] >> (c->r[5] & 31);
        for (;;) {
            c->r[11] = c->r[9] & 0xF;
            c->r[2] = c->r[11];
            c->r[9] = c->r[8] + 1;
            if (c->r[2] != 0) ARG(0) = 0;
            c->r[11] = (uint32_t)S8(c->r[11] + (ARG(0) == 0 ? c->r[16] : c->r[17]));
            *B(c->r[8]) = (uint8_t)c->r[11];
            c->r[8] = c->r[9];
            c->r[5] = (c->r[5] - 4) & 0xFFFF;
            if (c->r[5] == 0) break;
            c->r[9] = c->r[6] >> (c->r[5] & 31);
        }
        ARG(0) = (uint32_t)S8((c->r[6] & 0xF) + c->r[16]);
        c->r[5] = c->r[7] + c->r[20];
        *B(c->r[9]) = (uint8_t)ARG(0);
        c->r[6] = (uint32_t)S16(c->r[5]);
        c->r[7] = (uint32_t)S16(c->r[5] + 2);
        c->r[8] = (uint32_t)S16(c->r[5] + 4);
        c->r[9] = (uint32_t)S16(c->r[5] + 6);
        c->r[5] = c->r[6]; c->r[6] = c->r[7]; c->r[7] = c->r[8];
        ARG(0) = c->r[10]; c->r[8] = c->r[9];
        c->r[31] = 0x088C279Cu; f_0880A6CC(c);
        c->r[18] = (c->r[18] + 1) & 0xFFFF;
        c->r[5] = (int32_t)c->r[18] < 4;
        ARG(0) = (uint32_t)S16(c->r[19] + 6);
    } while (c->r[5] != 0);
    name_rows_right(c, 6, 0x14CC, 0x08A3B618u, 3, RA_D, 0x089FFE68u, 0x088C28F8u);
out:
    c->r[16] = *W(sp + 56);
    c->r[17] = *W(sp + 60);
    c->r[18] = *W(sp + 64);
    c->r[19] = *W(sp + 68);
    c->r[20] = *W(sp + 72);
    c->r[21] = *W(sp + 76);
    c->r[22] = *W(sp + 80);
    c->r[23] = *W(sp + 84);
    c->r[30] = *W(sp + 88);
    c->r[31] = *W(sp + 92);
    c->r[29] += 0x60;
}
SFA_FUNC(088C1E60, time_records_screen) { time_records_run(c, TR_START); }
/* Where the original branches in: the mode test (a0 the mode), and mode 0's rows. */
SFA_FUNC(088C1F4C, time_records_at_mode1) { time_records_run(c, TR_AT_MODE1); }
SFA_FUNC(088C1F60, time_records_at_mode0) { time_records_run(c, TR_AT_MODE0); }
#undef CUR
