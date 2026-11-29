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
void f_0880A6CC(Cpu *c); void f_08816F5C(Cpu *c); void f_088212F4(Cpu *c); void f_08822EAC(Cpu *c);
void f_08822F54(Cpu *c); void f_08823338(Cpu *c); void f_08842014(Cpu *c); void f_08846714(Cpu *c);

/* The 0883EA28 badge: 0x08822F54 (0x27, kind) beside a's piece p at (+0x2C, -0x18) in its
 * colour; p's +40 the badge. */
static void badge_spawn(Cpu *c, uint32_t p, uint32_t colour_src) {
    ARG(0) = c->r[2];
    if (ARG(0) == 0) return;
    *W(ARG(0) + 88) = p;
    c->r[5] = (uint32_t)S16(p + 18);
    *W(p + 40) = ARG(0);
    c->r[5] += 0x2C;
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(p + 22) + 0xFFFFFFE8u;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S8(colour_src + 1);
    *H(ARG(0) + 32) = (uint16_t)c->r[5];
}

/* (a): the record select screen set up: +1 on, the camera at (-0xA0, -0x10), the 0x08823338
 * rows (6/0x10, 0x17/1, 0x17/7, two 0x17/8 cursors on 0x08B01FA3), two 0x08822EAC (0x88, 0)
 * frames; for the three records of the row +5 (0x08A123D8 picks from 0x09517E38, copied to
 * 0x09524AF0 on) a plate (0x88 1) at (0x20, 0x90 - 0x20 i), its name (0x88 2), its 0x17/3 label
 * with a badge and its 0x88 6 shadow; three 0x17/4 rows; the side's record (+784, or the
 * 0x09358528 / 0x0935887C block with +11) with its plate (0x88 3/4 at 0xC0, 0xC4), 0x17/5 label
 * and badge; then 0x08816F5C. */
SFA_FUNC(0883EA28, record_select_setup) {
    c->r[29] -= 0x50;
    c->r[5] = (uint32_t)S8(ARG(0) + 1);
    *W(c->r[29] + 20) = ARG(0);
    c->r[5] += 1;
    *B(ARG(0) + 1) = (uint8_t)c->r[5];
    c->r[5] = 0x092E88A0u;
    ARG(0) = 0xFFFFFF60u;
    c->r[6] = 0xFFFFFFF0u;
    *H(c->r[5] + 18) = (uint16_t)ARG(0);
    *H(c->r[5] + 22) = (uint16_t)c->r[6];
    ARG(0) = 6;
    for (int k = 0; k < 10; k++) *W(c->r[29] + 28 + 4 * k) = c->r[k < 8 ? 16 + k : (k == 8 ? 30 : 31)];
    c->r[5] = 0x10; c->r[31] = 0x0883EA88u; f_08823338(c);
    ARG(0) = 0x17;
    c->r[5] = 1; c->r[31] = 0x0883EA94u; f_08823338(c);
    ARG(0) = 0x17;
    c->r[5] = 7; c->r[31] = 0x0883EAA0u; f_08823338(c);
    ARG(0) = 0x08E75910u;
    c->r[17] = 0x08B01FA3u;
    c->r[18] = 0x09524AF0u;
    c->r[16] = 0;
    *W(c->r[29] + 24) = ARG(0);
    do {
        ARG(0) = 0x17;
        c->r[5] = 8; c->r[31] = 0x0883EACCu; f_08823338(c);
        *H(c->r[2] + 94) = (uint16_t)c->r[16];
        c->r[16] += 1;
        ARG(0) = (int32_t)c->r[16] < 2;
        *W(c->r[2] + 124) = c->r[17];
    } while (ARG(0) != 0);
    *W(c->r[29] + 16) = c->r[17];
    c->r[16] = 0;
    ARG(0) = 0x88;
    do {
        c->r[5] = 0; c->r[31] = 0x0883EAF4u; f_08822EAC(c);
        ARG(0) = *W(c->r[29] + 16);
        *B(c->r[2] + 76) = (uint8_t)c->r[16];
        c->r[16] += 1;
        *W(c->r[2] + 88) = ARG(0);
        ARG(0) = (int32_t)c->r[16] < 2;
        int more = ARG(0) != 0;
        ARG(0) = 0x88;
        if (!more) break;
    } while (1);
    ARG(0) = 0;
    c->r[30] = 0x08A123D8u;
    c->r[23] = 0x09517E38u;
    c->r[19] = 0;
    c->r[22] = 0x20;
    c->r[21] = 0x90;
    do {
        ARG(0) = *W(c->r[29] + 20);
        ARG(0) = (uint32_t)S8(ARG(0) + 5);
        c->r[5] = ARG(0) + ARG(0);
        ARG(0) = (uint32_t)S8(ARG(0) + c->r[5] + c->r[19] + c->r[30]);
        c->r[5] = 0x354;
        {
            int64_t m = (int64_t)(int32_t)ARG(0) * (int32_t)c->r[5];
            c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
        }
        c->r[5] = c->lo + c->r[23];
        for (uint32_t k = 0; k < 0x354; k += 4) *W(c->r[18] + k) = *W(c->r[5] + k);
        c->r[6] = 0x350;
        c->r[7] = 0;
        c->r[8] = c->r[5] + 0x350;
        c->r[16] = *W(c->r[8]);
        c->r[20] = c->r[18];
        ARG(0) = 0x88;
        c->r[5] = 1; c->r[31] = 0x0883EBACu; f_08822EAC(c);
        c->r[17] = c->r[2];
        ARG(0) = c->r[19] << 5;
        *H(c->r[17] + 18) = (uint16_t)c->r[22];
        c->r[5] = *W(c->r[29] + 16);
        ARG(0) = c->r[21] - ARG(0);
        *H(c->r[17] + 22) = (uint16_t)ARG(0);
        *W(c->r[17] + 88) = c->r[5];
        *B(c->r[17] + 78) = (uint8_t)c->r[19];
        ARG(0) = 0x88;
        c->r[5] = 2; c->r[31] = 0x0883EBD8u; f_08822EAC(c);
        ARG(0) = (uint32_t)S16(c->r[17] + 18) + 0xF0;
        c->r[16] = c->r[2];
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[17] + 22);
        *W(c->r[16] + 88) = c->r[17];
        ARG(0) += 8;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *B(c->r[16] + 78) = (uint8_t)c->r[19];
        c->r[5] = (uint32_t)S8(c->r[20] + 1);
        ARG(0) = 0x17;
        *H(c->r[16] + 32) = (uint16_t)c->r[5];
        c->r[5] = 3; c->r[31] = 0x0883EC18u; f_08823338(c);
        *W(c->r[2] + 124) = c->r[16];
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        c->r[5] = 0;
        ARG(0) += 0xFFFFFE68u;
        *H(c->r[2] + 6) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 22);
        *H(c->r[2] + 94) = (uint16_t)c->r[19];
        ARG(0) += 1;
        *H(c->r[2] + 10) = (uint16_t)ARG(0);
        ARG(0) = 0x27; c->r[31] = 0x0883EC44u; f_08822F54(c);
        badge_spawn(c, c->r[16], c->r[20]);
        ARG(0) = 0x88;
        c->r[5] = 6; c->r[31] = 0x0883EC8Cu; f_08822EAC(c);
        ARG(0) = (uint32_t)S16(c->r[17] + 18);
        c->r[18] += 0x354;
        *H(c->r[2] + 18) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[17] + 22);
        *B(c->r[2] + 78) = (uint8_t)c->r[19];
        *H(c->r[2] + 22) = (uint16_t)ARG(0);
        c->r[19] += 1;
        ARG(0) = (int32_t)c->r[19] < 3;
        *W(c->r[2] + 88) = c->r[17];
    } while (ARG(0) != 0);
    c->r[16] = 0;
    ARG(0) = 0x17;
    do {
        c->r[5] = 4; c->r[31] = 0x0883ECC4u; f_08823338(c);
        *H(c->r[2] + 102) = (uint16_t)c->r[16];
        c->r[16] += 1;
        ARG(0) = (int32_t)c->r[16] < 3;
        int more = ARG(0) != 0;
        ARG(0) = 0x17;
        if (!more) break;
    } while (1);
    ARG(0) = *W(c->r[29] + 24);
    c->r[5] = *W(c->r[29] + 20);
    ARG(0) = (uint32_t)S8(ARG(0) + 53);
    c->r[5] = (uint32_t)S8(c->r[5] + 11);
    ARG(0) &= 0x1;
    if (c->r[5] == 0) {
        c->r[17] = *W((ARG(0) != 0 ? 0x092E3EA0u : 0x092E4338u) + 784);
    } else {
        c->r[17] = 0x09358410u + (ARG(0) != 0 ? 0x118 : 0x46C);
    }
    ARG(0) = 0x88;
    c->r[5] = 3; c->r[31] = 0x0883ED34u; f_08822EAC(c);
    c->r[16] = c->r[2];
    c->r[18] = c->r[16];
    if (c->r[16] != 0) {
        ARG(0) = 0xC0;
        c->r[5] = *W(c->r[29] + 16);
        *H(c->r[18] + 18) = 0xC0;
        ARG(0) = 0xC4;
        *H(c->r[18] + 22) = 0xC4;
        *W(c->r[18] + 88) = c->r[5];
        ARG(0) = 0x88;
        c->r[5] = 4; c->r[31] = 0x0883ED64u; f_08822EAC(c);
        ARG(0) = (uint32_t)S16(c->r[18] + 18) + 0xFFFFFFF0u;
        c->r[16] = c->r[2];
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[18] + 22);
        *W(c->r[16] + 88) = c->r[18];
        ARG(0) += 8;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        c->r[5] = (uint32_t)S8(c->r[17] + 1);
        ARG(0) = 0x17;
        *H(c->r[16] + 32) = (uint16_t)c->r[5];
        c->r[5] = 5; c->r[31] = 0x0883EDA0u; f_08823338(c);
        *W(c->r[2] + 124) = c->r[16];
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = 0x27;
        *H(c->r[2] + 6) = (uint16_t)c->r[5];
        c->r[6] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = 1;
        *H(c->r[2] + 10) = (uint16_t)c->r[6]; c->r[31] = 0x0883EDC0u; f_08822F54(c);
        badge_spawn(c, c->r[16], c->r[17]);
    }
    c->r[31] = 0x0883EE04u; f_08816F5C(c);
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 28 + 4 * k);
    c->r[30] = *W(c->r[29] + 60);
    c->r[31] = *W(c->r[29] + 64);
    c->r[29] += 0x50;
}

/* 08842108 text: 0x0880A6CC (text, a1, x, y, colour). */
static void rec_text(Cpu *c, uint32_t text, uint32_t a1, uint32_t x, uint32_t y, uint32_t colour, uint32_t ra) {
    ARG(0) = text;
    c->r[5] = a1;
    c->r[6] = x;
    c->r[7] = y;
    c->r[8] = colour; c->r[31] = ra; f_0880A6CC(c);
}

/* 08842108 number: 0x08842014 (buffer, value, digits). */
static void rec_number(Cpu *c, uint32_t buf, uint32_t value, uint32_t digits, uint32_t ra) {
    ARG(0) = buf;
    c->r[5] = value;
    c->r[6] = digits; c->r[31] = ra; f_08842014(c);
}

/* 08842108 rank: the rank v (record +5..+7) as "--" past 30, "??" when the level +4 is past 30,
 * else the table word (0x08A11E0C/0x08A11E88/0x08A11F04) as a number at (0x77, y); returns the
 * text drawn. */
static uint32_t rec_rank(Cpu *c, uint32_t v, uint32_t field, uint32_t table, uint32_t y, const uint32_t *ra) {
    if (!((int32_t)v < 31)) {
        rec_text(c, *W(c->r[18] + 80), 0, 0x77, y, 0xB, ra[0]);
        return c->r[2];
    }
    uint32_t lvl = *B(c->r[16] + 4);
    if (!((int32_t)lvl < 31)) {
        rec_text(c, *W(c->r[18] + 84), 0, 0x77, y, 0xB, ra[1]);
        return c->r[2];
    }
    c->r[5] = 0x08A10000u + table;
    c->r[6] = *W(c->r[18] + field);
    ARG(0) = (v << 2) + c->r[5];
    rec_number(c, c->r[6], *W(ARG(0)), 8, ra[2]);
    rec_text(c, *W(c->r[18] + field), 0, 0x77, y, 0xA, ra[3]);
    return c->r[2];
}

/* (): the record's page (the 0x0951CE38 record, texts at 0x08A12C54): the level (+4 + 1) at
 * 0x8F/0x24; for the three ranks rows (y 0x47 then 0x6B/0x88/0xA5) their labels, the +8 / +12 /
 * +16 / +20 numbers, the +5..+7 levels at 0x64 and the ranks; the five stats at 0x140 (+38..+46,
 * colour 0xA under their +48..+56 limit, else 0xB). Every text's +3 gets 5. */
SFA_FUNC(08842108, record_info_draw) {
    static const uint32_t ra_r1[4] = { 0x088422C0u, 0x088422ECu, 0x08842314u, 0x0884232Cu };
    static const uint32_t ra_r2[4] = { 0x088423C0u, 0x088423ECu, 0x08842414u, 0x0884242Cu };
    static const uint32_t ra_r3[4] = { 0x088424C0u, 0x088424ECu, 0x08842514u, 0x0884252Cu };
    c->r[29] -= 0x40;
    ARG(0) = 0x0951CE28u;
    *W(c->r[29] + 36) = c->r[17];
    c->r[17] = 0x08A10000u;
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 40) = c->r[18];
    c->r[16] = *W(ARG(0) + 16);
    c->r[18] = c->r[17] + 0x2C54;
    *W(c->r[29] + 44) = c->r[19];
    *W(c->r[29] + 48) = c->r[31];
    rec_number(c, *W(c->r[18] + 8), *B(c->r[16] + 4) + 1, 2, 0x08842148u);
    rec_text(c, *W(c->r[18] + 8), 2, 0x8F, 0x24, 0xB, 0x08842160u);
    rec_text(c, *W(c->r[17] + 11348), 0, 0x11, 0x47, 0xA, 0x08842178u);
    rec_number(c, *W(c->r[18] + 16), *W(c->r[16] + 8), 8, 0x08842188u);
    rec_text(c, *W(c->r[18] + 16), 0, 0x2F, 0x47, 0xA, 0x088421A0u);
    {
        static const uint8_t yy[3] = { 0x5A, 0x77, 0x94 };
        static const uint32_t base[3] = { 0x088421B4u, 0x088421E8u, 0x08842218u };
        for (int i = 0; i < 3; i++) {
            rec_number(c, *W(c->r[18] + 24 + 4 * i), *B(c->r[16] + 5 + i) + 1, 2, base[i]);
            rec_text(c, *W(c->r[18] + 24 + 4 * i), 1, 0x64, yy[i], 0xB, base[i] + 0x18);
            if (i == 0) c->r[19] = 5;
            *B(c->r[2] + 3) = (uint8_t)c->r[19];
        }
    }
    {
        static const uint8_t yy[3] = { 0x6B, 0x88, 0xA5 };
        static const uint16_t tab[3] = { 0x1E0C, 0x1E88, 0x1F04 };
        static const uint32_t ra_lbl[3] = { 0x0884224Cu, 0x0884234Cu, 0x0884244Cu };
        const uint32_t *ra_rank[3] = { ra_r1, ra_r2, ra_r3 };
        for (int i = 0; i < 3; i++) {
            rec_text(c, *W(c->r[17] + 11348), 0, 0x11, yy[i], 0xA, ra_lbl[i]);
            *B(c->r[2] + 3) = (uint8_t)c->r[19];
            rec_number(c, *W(c->r[18] + 36 + 8 * i), *W(c->r[16] + 12 + 4 * i), 8, ra_lbl[i] + 0x14);
            rec_text(c, *W(c->r[18] + 36 + 8 * i), 0, 0x2F, yy[i], 0xA, ra_lbl[i] + 0x2C);
            *B(c->r[2] + 3) = (uint8_t)c->r[19];
            rec_text(c, *W(c->r[18] + 4), 0, 0x6F, yy[i], 0xA, ra_lbl[i] + 0x48);
            *B(c->r[2] + 3) = (uint8_t)c->r[19];
            uint32_t v = *B(c->r[16] + 5 + i);
            if (i == 2) c->r[17] = v;
            uint32_t t = rec_rank(c, v, 40 + 8 * i, tab[i], yy[i], ra_rank[i]);
            if (i == 2) c->r[17] = t;
            else ARG(0) = t;
            *B(t + 3) = (uint8_t)c->r[19];
        }
    }
    for (int i = 0; i < 5; i++) {
        c->r[17] = (uint32_t)S16(c->r[16] + 38 + 2 * i);
        ARG(0) = (uint32_t)S16(c->r[16] + 48 + 2 * i);
        c->r[19] = 0xA;
        ARG(0) = (int32_t)c->r[17] < (int32_t)ARG(0);
        if (ARG(0) == 0) c->r[19] = 0xB;
        rec_number(c, *W(c->r[18] + 60 + 4 * i), c->r[17], 4, 0x0884255Cu + 0x40 * i);
        rec_text(c, *W(c->r[18] + 60 + 4 * i), 0, 0x140, 0x80 + 0x10 * i, c->r[19] & 0xFF, 0x08842574u + 0x40 * i);
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[19] = *W(c->r[29] + 44);
    c->r[31] = *W(c->r[29] + 48);
    c->r[29] += 0x40;
}

/* The 08847670 two-digit write: the BCD value (r[rv]) to dst as a tens digit (blank from
 * 0x08A13262 while leading, else from 0x08A13258) and the units digit (0x08A13258), with the
 * registers the original's loop leaves (shift r[rshift], leading flag r[rflag]). Leaves a0 at the
 * last byte and a1 the units digit. */
static void bcd_two_digits(Cpu *c, uint32_t dst, int rv, int rsh, int rd, int rnext, int rf,
                           int rshift, int rflag) {
    c->r[5] = (c->r[rv] & 0xF) + c->r[18];
    ARG(0) = dst;
    c->r[rsh] = c->r[rv] >> (c->r[rshift] & 31);
    do {
        c->r[rd] = (c->r[rsh] & 0xFF) & 0xF;
        c->r[rf] = c->r[rd] & 0xFF;
        c->r[rnext] = ARG(0) + 1;
        if (c->r[rf] != 0) c->r[rflag] = 0;
        c->r[rd] = *B(c->r[rd] + (c->r[rflag] == 0 ? c->r[18] : c->r[19]));
        *B(ARG(0)) = (uint8_t)c->r[rd];
        ARG(0) = c->r[rnext];
        c->r[rshift] = (c->r[rshift] - 4) & 0xFFFF;
        c->r[rsh] = c->r[rv] >> (c->r[rshift] & 31);
    } while (c->r[rshift] != 0);
    c->r[5] = *B(c->r[5]);
}

/* The 08847670 label: 0x0880A6CC (text, a1, x, y, 9) and its +3 5. */
static void card_text(Cpu *c, uint32_t text, uint32_t a1, uint32_t x, uint32_t y, uint32_t ra) {
    c->r[6] = x;
    *B(ARG(0)) = (uint8_t)c->r[5];
    ARG(0) = text;
    c->r[5] = a1;
    c->r[7] = y;
    c->r[8] = 9; c->r[31] = ra; f_0880A6CC(c);
    *B(c->r[2] + 3) = (uint8_t)c->r[23];
}

/* (a, with owner +88 o): the record card under a at y 0xEC - a's +22: the two 0x0880A6CC
 * headings (0x089FEAA0, 0x089FEAC0) and the side's record (o's +11: the 0x09358528/0x0935887C
 * block, else the side's +784) as two-digit BCD texts (0x088212F4) at 0x08A13246..: the level
 * (+4 + 1), the 0x08846714 value of +24, and +5..+7 + 1. */
SFA_FUNC(08847670, record_card_draw) {
    c->r[29] -= 0x60;
    *W(c->r[29] + 80) = c->r[30];
    c->r[30] = ARG(0);
    ARG(0) = *W(c->r[30] + 88);
    *W(c->r[29] + 64) = c->r[20];
    c->r[5] = (uint32_t)S8(ARG(0) + 11);
    c->r[20] = 0x08A13246u;
    ARG(0) = 0x08E75910u;
    c->r[6] = c->r[20] + 3;
    ARG(0) = (uint32_t)S8(ARG(0) + 53);
    c->r[7] = c->r[20] + 6;
    *W(c->r[29] + 32) = c->r[6];
    *W(c->r[29] + 56) = c->r[18];
    *W(c->r[29] + 60) = c->r[19];
    c->r[8] = c->r[20] + 9;
    *W(c->r[29] + 36) = c->r[7];
    *W(c->r[29] + 76) = c->r[23];
    c->r[6] = c->r[20] + 0xC;
    *W(c->r[29] + 40) = c->r[8];
    c->r[23] = 5;
    ARG(0) &= 0x1;
    c->r[19] = 0x08A13262u;
    c->r[18] = 0x08A13258u;
    *W(c->r[29] + 48) = c->r[16];
    *W(c->r[29] + 52) = c->r[17];
    *W(c->r[29] + 68) = c->r[21];
    *W(c->r[29] + 72) = c->r[22];
    *W(c->r[29] + 84) = c->r[31];
    *W(c->r[29] + 44) = c->r[6];
    if (c->r[5] == 0) c->r[22] = *W((ARG(0) != 0 ? 0x092E3EA0u : 0x092E4338u) + 784);
    else c->r[22] = 0x09358410u + (ARG(0) != 0 ? 0x118 : 0x46C);
    ARG(0) = (uint32_t)S16(c->r[30] + 22);
    c->r[5] = 0xEC;
    ARG(0) = c->r[5] - ARG(0);
    c->r[16] = ARG(0) & 0xFFFF;
    c->r[30] = (uint32_t)(int32_t)(int16_t)(c->r[16] - 3);
    c->r[6] = 0x4F;
    c->r[5] = 1;
    c->r[7] = c->r[30];
    c->r[8] = 4;
    ARG(0) = 0x089FEAA0u; c->r[31] = 0x08847768u; f_0880A6CC(c);
    c->r[21] = (uint32_t)(int32_t)(int16_t)(c->r[16] - 4);
    *B(c->r[2] + 3) = (uint8_t)c->r[23];
    c->r[6] = 0x84;
    c->r[5] = 2;
    c->r[7] = c->r[21];
    c->r[8] = 4;
    ARG(0) = 0x089FEAC0u; c->r[31] = 0x08847794u; f_0880A6CC(c);
    *B(c->r[2] + 3) = (uint8_t)c->r[23];
    ARG(0) = *B(c->r[22] + 4);
    c->r[17] = 1;
    c->r[16] = 4;
    ARG(0) += 1; c->r[31] = 0x088477ACu; f_088212F4(c);
    c->r[6] = c->r[2];
    bcd_two_digits(c, c->r[20], 6, 7, 8, 7, 9, 16, 17);
    card_text(c, c->r[20], 2, 0xA6, c->r[21], 0x08847830u);
    ARG(0) = *W(c->r[22] + 24);
    c->r[17] = 1;
    c->r[16] = 4; c->r[31] = 0x08847844u; f_08846714(c);
    ARG(0) = c->r[2]; c->r[31] = 0x0884784Cu; f_088212F4(c);
    c->r[8] = *W(c->r[29] + 32);
    c->r[21] = c->r[2];
    bcd_two_digits(c, c->r[8], 21, 6, 7, 6, 9, 16, 17);
    card_text(c, c->r[8], 1, 0x140, c->r[30], 0x088478D4u);
    {
        static const uint32_t ra_n[2] = { 0x088478ECu, 0x0884798Cu };
        static const uint32_t ra_t[2] = { 0x08847974u, 0x08847A14u };
        static const uint16_t xx[2] = { 0xD8, 0xF8 };
        for (int i = 0; i < 2; i++) {
            ARG(0) = *B(c->r[22] + 5 + i);
            c->r[17] = 1;
            c->r[16] = 4;
            ARG(0) += 1; c->r[31] = ra_n[i]; f_088212F4(c);
            c->r[9] = *W(c->r[29] + 36 + 4 * i);
            c->r[6] = c->r[2];
            bcd_two_digits(c, c->r[9], 6, 7, 8, 7, 10, 16, 17);
            card_text(c, c->r[9], 1, xx[i], c->r[30], ra_t[i]);
        }
    }
    ARG(0) = *B(c->r[22] + 7);
    c->r[16] = 1;
    c->r[17] = 4;
    ARG(0) += 1; c->r[31] = 0x08847A2Cu; f_088212F4(c);
    c->r[8] = *W(c->r[29] + 44);
    c->r[22] = c->r[2];
    bcd_two_digits(c, c->r[8], 22, 6, 6, 7, 9, 17, 16);
    card_text(c, c->r[8], 1, 0x118, c->r[30], 0x08847AB4u);
    c->r[16] = *W(c->r[29] + 48);
    c->r[17] = *W(c->r[29] + 52);
    c->r[18] = *W(c->r[29] + 56);
    c->r[19] = *W(c->r[29] + 60);
    c->r[20] = *W(c->r[29] + 64);
    c->r[21] = *W(c->r[29] + 68);
    c->r[22] = *W(c->r[29] + 72);
    c->r[23] = *W(c->r[29] + 76);
    c->r[30] = *W(c->r[29] + 80);
    c->r[31] = *W(c->r[29] + 84);
    c->r[29] += 0x60;
}
