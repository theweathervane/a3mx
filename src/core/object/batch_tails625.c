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
void f_0880A6CC(Cpu *c); void f_0880A7B0(Cpu *c); void f_088C003C(Cpu *c); void f_088C01F4(Cpu *c);
void f_088C033C(Cpu *c);

/* The record screen's digit loop, register for register: the eight hex digits of s4 from the
 * top (t1 the shift, 28 at the start, a0 already s4 >> 28) into s0 on, t0 set while leading
 * zeroes are blank (the 0x08A3B392 blanks, then the 0x08A3B388 digits), a1 the digit, a3 the
 * next place. The last digit is left to the caller. */
static void record_digits(Cpu *c) {
    do {
        ARG(0) = ARG(0) & 0xF;
        c->r[5] = ARG(0);
        c->r[7] = c->r[16] + 1;
        if (c->r[5] != 0) c->r[8] = 0;
        ARG(0) = (uint32_t)S8(ARG(0) + (c->r[8] == 0 ? c->r[22] : c->r[23]));
        *B(c->r[16]) = (uint8_t)ARG(0);
        c->r[16] = c->r[7];
        c->r[9] = (c->r[9] - 4) & 0xFFFF;
        ARG(0) = c->r[20] >> (c->r[9] & 31);
    } while (c->r[9] != 0);
}

/* One record row's texts (s5 the row, fp the record): its name (the sp + names entry, 8 bytes
 * a row: string, font, x, y, colour), its title (0x088C033C from the sp + titles table, 20 a
 * record) and its number (s1 the row's place, the colour as given). */
static void record_row(Cpu *c, uint32_t names, uint32_t bufs, uint32_t t1, uint32_t t2,
                       uint32_t colour, int own_y, uint32_t ra1, uint32_t ra2, uint32_t ra3) {
    uint32_t sp = c->r[29];
    c->r[5] = *W(sp + names);
    c->r[6] = *W(sp + bufs);
    ARG(0) += c->r[5];
    c->r[5] = c->r[7] + c->r[6];
    c->r[6] = (uint32_t)S16(ARG(0));
    c->r[7] = (uint32_t)S16(ARG(0) + 2);
    c->r[8] = (uint32_t)S16(ARG(0) + 4);
    c->r[9] = (uint32_t)S16(ARG(0) + 6);
    ARG(0) = c->r[5]; c->r[5] = c->r[6]; c->r[6] = c->r[7]; c->r[7] = c->r[8]; c->r[8] = c->r[9];
    c->r[31] = ra1; f_0880A6CC(c);
    ARG(0) = *W(sp + t1);
    c->r[5] = *W(sp + t2);
    c->r[18] += ARG(0);
    c->r[5] = c->r[19] + c->r[5];
    ARG(0) = c->r[18]; c->r[31] = ra2; f_088C033C(c);
    if (own_y) {
        c->r[7] = (uint32_t)S16(c->r[17]);
        c->r[6] = (uint32_t)S16(0x08A3B44Cu);
    } else {
        ARG(0) = *W(sp + 44);
        c->r[7] = (uint32_t)S16(c->r[17]);
        c->r[6] = (uint32_t)S16(ARG(0) + 2);
    }
    ARG(0) = c->r[18]; c->r[5] = 1; c->r[8] = colour;
    c->r[31] = ra3; f_0880A6CC(c);
    c->r[7] = *W(sp + 32);
    c->r[7] = (uint32_t)S16(c->r[7] + 8);
}

/* (x): the records screen (two pads 0x08E75BA0 / 0x08E75BCC; the cursor block 0x08B02E2C:
 * +8 the mode, +4 / +6 its two lists' first rows). Either pad's bit 0x100 leaves (x +4 3).
 * Its titles and frame, the mode and row moves (0x088C01F4 / 0x088C003C, 37 rows), then for
 * both pages the four rows shown: the record's eight-digit value (hex, leading blanks) into
 * the row's buffer, its name, title (0x088C033C) and place. The mode's footer last. A 0xA0
 * frame keeping s0..s7, fp and ra, the screen's tables on it (sp + 40..112). */
SFA_FUNC(088C0D00, records_screen) {
    c->r[29] -= 0xA0;
    uint32_t sp = c->r[29];
    *W(sp + 116) = c->r[16];
    c->r[16] = 0x08E75BA0u;
    c->r[5] = (*W(c->r[16] + 12) | *W(c->r[16] + 56)) & 0x100;
    *W(sp + 120) = c->r[17];
    *W(sp + 124) = c->r[18];
    *W(sp + 128) = c->r[19];
    *W(sp + 132) = c->r[20];
    *W(sp + 136) = c->r[21];
    *W(sp + 140) = c->r[22];
    *W(sp + 144) = c->r[23];
    *W(sp + 148) = c->r[30];
    *W(sp + 152) = c->r[31];
    {
        int leave = c->r[5] != 0;
        c->r[5] = 3;
        if (leave) { *B(ARG(0) + 4) = 3; goto out; }
    }
    ARG(0) = 0x089FFDC8u; c->r[5] = 2; c->r[6] = 0x28; c->r[7] = 0x10; c->r[8] = 0xB;
    c->r[31] = 0x088C0D70u; f_0880A6CC(c);
    c->r[19] = 1;
    ARG(0) = 0x089FFDDCu; c->r[5] = 1; c->r[6] = 0x7A; c->r[7] = 0xC0; c->r[8] = 0xB;
    c->r[31] = 0x088C0D90u; f_0880A6CC(c);
    ARG(0) = 0; c->r[5] = 0xAA; c->r[6] = 0xC0;
    c->r[31] = 0x088C0DA0u; f_0880A7B0(c);
    /* the mode (left / right on either pad) */
    c->r[18] = 0x08B02E2Cu;
    c->r[5] = (uint32_t)S16(c->r[18] + 8);
    ARG(0) = c->r[16]; c->r[6] = 1;
    c->r[31] = 0x088C0DB8u; f_088C01F4(c);
    *H(c->r[18] + 8) = (uint16_t)c->r[2];
    c->r[17] = c->r[16] + 0x2C;
    c->r[5] = (uint32_t)S16(c->r[18] + 8);
    ARG(0) = c->r[17]; c->r[6] = 1;
    c->r[31] = 0x088C0DD0u; f_088C01F4(c);
    *H(c->r[18] + 8) = (uint16_t)c->r[2];
    c->r[7] = (uint32_t)S16(c->r[18] + 8);
    /* the mode's first row (up / down on either pad) */
    *W(sp + 32) = c->r[18];
    if (c->r[7] == 0 || c->r[7] == c->r[19]) {
        uint32_t at = c->r[7] == 0 ? 4 : 6;
        uint32_t ra1 = c->r[7] == 0 ? 0x088C0DF4u : 0x088C0E30u;
        uint32_t ra2 = c->r[7] == 0 ? 0x088C0E08u : 0x088C0E44u;
        c->r[5] = (uint32_t)S16(c->r[18] + at);
        ARG(0) = c->r[16]; c->r[6] = 0x25;
        c->r[31] = ra1; f_088C003C(c);
        *H(c->r[18] + at) = (uint16_t)c->r[2];
        c->r[5] = (uint32_t)S16(c->r[18] + at);
        ARG(0) = c->r[17]; c->r[6] = 0x25;
        c->r[31] = ra2; f_088C003C(c);
        *H(c->r[18] + at) = (uint16_t)c->r[2];
        c->r[7] = (uint32_t)S16(c->r[18] + 8);
    }
    /* the screen's tables */
    *H(sp + 36) = 0;
    *W(sp + 40) = 0x08A05AA8u;
    *W(sp + 64) = 0x08A3B188u;
    *W(sp + 60) = 0x08A3B1E8u;
    *W(sp + 56) = 0x08A3B248u;
    *W(sp + 52) = 0x08A3B2A8u;
    *W(sp + 112) = 0x08A3B3CCu;
    *W(sp + 108) = 0x08A3B308u;
    *W(sp + 104) = 0x08A05AACu;
    *W(sp + 48) = 0x08A3B470u;
    *W(sp + 100) = 0x08A3B3ECu;
    *W(sp + 96) = 0x08A3B328u;
    *W(sp + 92) = 0x08A05DA4u;
    *W(sp + 44) = 0x08A3B44Cu;
    *W(sp + 88) = 0x08A3B40Cu;
    *W(sp + 84) = 0x08A3B348u;
    *W(sp + 80) = 0x08A0609Cu;
    *W(sp + 76) = 0x08A3B42Cu;
    *W(sp + 68) = 0x08A06C7Cu;
    *W(sp + 72) = 0x08A3B368u;
    ARG(0) = 0x08A06C7Cu; c->r[5] = 0x08A3B368u; c->r[6] = 0x08A3B42Cu;
    c->r[23] = 0x08A3B392u;
    c->r[22] = 0x08A3B388u;
    do {
        c->r[21] = 0;
        do {
            /* the row's record: fp = (first row + row) mod 38 */
            ARG(0) = *W(sp + 32);
            c->r[8] = *H(sp + 36);
            c->r[10] = 1;
            c->r[11] = *W(sp + 40);
            if (c->r[7] == 0 || c->r[7] == c->r[10]) {
                ARG(0) = (uint32_t)S16(ARG(0) + (c->r[7] == 0 ? 4 : 6));
                c->r[30] = (ARG(0) + c->r[21]) & 0xFF;
                ARG(0) = (int32_t)c->r[30] < 38;
            } else ARG(0) = (int32_t)c->r[30] < 38;
            if (ARG(0) == 0) c->r[30] = (c->r[30] - 38) & 0xFF;
            c->r[9] = 0x1C;
            if (c->r[7] == 0 || c->r[7] == c->r[10]) {
                /* its value from the mode's and page's table, its buffer the row's */
                ARG(0) = (c->r[30] << 4) + (c->r[30] << 2);
                c->r[5] = c->r[21] + c->r[21];
                c->r[16] = c->r[21] + c->r[5];
                ARG(0) += c->r[11];
                c->r[16] <<= 2;
                static const uint32_t val_off[2][2] = { { 0, 760 }, { 1520, 4560 } };
                static const uint32_t buf_slot[2][2] = { { 64, 60 }, { 56, 52 } };
                int mode = c->r[7] != 0, page = c->r[8] != 0;
                c->r[5] = *W(sp + buf_slot[mode][page]);
                c->r[20] = *W(ARG(0) + val_off[mode][page]);
                c->r[16] += c->r[5];
            } else ARG(0) = c->r[30] << 4;
            c->r[8] = c->r[10];
            ARG(0) = c->r[20] >> (c->r[9] & 31);
            record_digits(c);
            ARG(0) = (uint32_t)S8((c->r[20] & 0xF) + c->r[22]);
            c->r[5] = *W(sp + 32);
            *B(c->r[7]) = (uint8_t)ARG(0);
            c->r[7] = (uint32_t)S16(c->r[5] + 8);
            c->r[8] = *H(sp + 36);
            c->r[16] += 1;
            c->r[9] = *W(sp + 48);
            if (c->r[7] == 0 || c->r[7] == 1) {
                int mode = c->r[7] != 0;
                if (mode) ARG(0) = 1;
                c->r[19] = c->r[30] << 4;
                ARG(0) = c->r[30] << 2;
                c->r[5] = c->r[21] + c->r[21];
                c->r[19] += ARG(0);
                c->r[7] = c->r[21] + c->r[5];
                c->r[17] = c->r[21] + c->r[21];
                c->r[7] <<= 2;
                ARG(0) = c->r[21] << 3;
                c->r[18] = c->r[21] << 2;
                c->r[17] += c->r[9];
                if (!mode) {
                    if (c->r[8] == 0) record_row(c, 112, 64, 108, 104, 1, 1, 0x088C10F4u, 0x088C110Cu, 0x088C1128u);
                    else record_row(c, 100, 60, 96, 92, 4, 0, 0x088C116Cu, 0x088C1184u, 0x088C11A0u);
                } else {
                    if (c->r[8] == 0) record_row(c, 88, 56, 84, 80, 6, 1, 0x088C1218u, 0x088C1230u, 0x088C124Cu);
                    else record_row(c, 76, 52, 72, 68, 3, 0, 0x088C1290u, 0x088C12A8u, 0x088C12C4u);
                }
            } else {
                ARG(0) = 1;
                c->r[19] = c->r[30] << 4;
            }
            c->r[21] = (c->r[21] + 1) & 0xFFFF;
            ARG(0) = (int32_t)c->r[21] < 4;
            c->r[8] = *H(sp + 36);
        } while (ARG(0) != 0);
        ARG(0) = (c->r[8] + 1) & 0xFFFF;
        c->r[5] = (int32_t)ARG(0) < 2;
        *H(sp + 36) = (uint16_t)ARG(0);
    } while (c->r[5] != 0);
    /* the mode's footer */
    ARG(0) = 1;
    if (c->r[7] == 0 || c->r[7] == ARG(0)) {
        ARG(0) = c->r[7] == 0 ? 0x089FFDF0u : 0x089FFDF4u;
        c->r[5] = 2; c->r[6] = 0x130; c->r[8] = 9;
        uint32_t ra = c->r[7] == 0 ? 0x088C1318u : 0x088C1340u;
        c->r[7] = 0xC0;
        c->r[31] = ra; f_0880A6CC(c);
    } else ARG(0) = 0x08A00000u;
out:
    c->r[16] = *W(sp + 116);
    c->r[17] = *W(sp + 120);
    c->r[18] = *W(sp + 124);
    c->r[19] = *W(sp + 128);
    c->r[20] = *W(sp + 132);
    c->r[21] = *W(sp + 136);
    c->r[22] = *W(sp + 140);
    c->r[23] = *W(sp + 144);
    c->r[30] = *W(sp + 148);
    c->r[31] = *W(sp + 152);
    c->r[29] += 0xA0;
}
