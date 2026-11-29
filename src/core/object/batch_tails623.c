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

/* The cursor lists the pick uses, one per row (by the piece's index & 3). */
static const uint32_t PICK_LISTS[4] = { 0x08A3B67Cu, 0x08A3B6CEu, 0x08A3B71Eu, 0x08A3B76Eu };

/* The piece's cell from the cursor (t1 already twice it, t0 the cursor block): the row's
 * list entry picks a 20-byte cell (0x08A05AA8 + col), whose byte indexes the 0x08ACCC60
 * table for +84 (+ 0x80); the cursor at t0 + pos picks again for the 0x08ACCC8A table into
 * +11. Register for register as the original's eight unrolled cases. */
static void cell_pick(Cpu *c, uint32_t x, uint32_t pos, uint32_t list, uint32_t col) {
    c->r[10] = list;
    c->r[9] += c->r[10];
    c->r[9] = (uint32_t)S16(c->r[9]);
    c->r[11] = c->r[9] << 4;
    c->r[9] <<= 2;
    c->r[9] = c->r[11] + c->r[9];
    c->r[9] += c->r[7];
    c->r[9] = (uint32_t)S8(c->r[9] + col);
    c->r[6] = c->r[9] + c->r[6];
    c->r[6] = (uint32_t)*B(c->r[6]) + 0x80;
    *H(x + 84) = (uint16_t)c->r[6];
    c->r[6] = (uint32_t)S16(c->r[8] + pos);
    c->r[6] += c->r[6];
    c->r[6] += c->r[10];
    c->r[6] = (uint32_t)S16(c->r[6]);
    c->r[8] = c->r[6] << 4;
    c->r[6] <<= 2;
    c->r[6] = c->r[8] + c->r[6];
    c->r[6] += c->r[7];
    c->r[6] = (uint32_t)S8(c->r[6] + col);
    c->r[5] = c->r[6] + c->r[5];
    c->r[5] = *B(c->r[5]);
    *B(x + 11) = (uint8_t)c->r[5];
}

/* (x): a summoned piece's look from the cursors (x +3 its index, 13..20 the pieces; the
 * cursor block 0x08B02E3C: +8 the page, +4 / +6 the page's cursor). By the 0x089FFEB0 /
 * 0x089FFED0 jump tables: the piece's row list and the page's cell table (0x08A06690 /
 * 0x08A06398 for page 0, 0x08A06F78 / 0x08A06988 for page 1, the first for indexes 0..3). */
SFA_FUNC(088C2A14, piece_look) {
    uint32_t x = ARG(0);
    c->r[8] = 0x08B02E3Cu;
    c->r[5] = *B(x + 3);
    c->r[6] = (uint32_t)S16(c->r[8] + 8);
    c->r[5] += 0xFFFFFFF3u;                        /* the piece's index */
    uint32_t i = c->r[5];
    if (c->r[6] == 0) {
        c->r[6] = i < 8;
        if (c->r[6] == 0) return;
        c->r[9] = (uint32_t)S16(c->r[8] + 4);
        c->r[10] = i;
        c->r[7] = 0x08A05AA8u;
        c->r[6] = 0x08ACCC60u;
        c->r[9] += c->r[9];
        c->r[10] <<= 2;
        c->r[1] = *W(0x089FFEB0u + c->r[10]);     /* the original's jump table */
        c->r[5] = 0x08ACCC8Au;
        cell_pick(c, x, 4, PICK_LISTS[i & 3], i < 4 ? 3048 : 2288);
    } else {
        c->r[6] = i < 8;
        c->r[10] = i;
        if (c->r[6] == 0) return;
        c->r[9] = (uint32_t)S16(c->r[8] + 6);
        c->r[7] = 0x08A05AA8u;
        c->r[6] = 0x08ACCC60u;
        c->r[5] = 0x08ACCC8Au;
        c->r[10] <<= 2;
        c->r[1] = *W(0x089FFED0u + c->r[10]);     /* the original's jump table */
        c->r[9] += c->r[9];
        cell_pick(c, x, 6, PICK_LISTS[i & 3], i < 4 ? 5328 : 3808);
    }
}
