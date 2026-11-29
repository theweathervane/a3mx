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
void f_0880A39C(Cpu *c); void f_08822EAC(Cpu *c); void f_08861674(Cpu *c); void f_088616EC(Cpu *c);
void f_08861848(Cpu *c); void f_08863A50(Cpu *c); void f_0886469C(Cpu *c); void f_0886A6D4(Cpu *c);
void f_0886B144(Cpu *c); void f_0886B68C(Cpu *c); void f_0886B880(Cpu *c); void f_0886B954(Cpu *c);
void f_0886CA2C(Cpu *c); void f_0886E3CC(Cpu *c); void f_0887C4CC(Cpu *c); void f_0887DD30(Cpu *c);
void f_0888A8DC(Cpu *c); void f_088BF854(Cpu *c); void f_088BF908(Cpu *c); void f_0894FFF0(Cpu *c);
void f_089874A4(Cpu *c); void f_089874E0(Cpu *c); void f_08987728(Cpu *c); void f_089DA3E0(Cpu *c);
void f_089FB6A8(Cpu *c); void f_089FB928(Cpu *c); void f_089FBA04(Cpu *c);

/* One 0888A740 scale step: 0x089FB928 (a0), 0x089FB6A8 (v0, v1, s2, s3) and 0x089FBA04 (v0, v1);
 * the ras are the three calls'. */
static void scale_step(Cpu *c, uint32_t ra1, uint32_t ra2, uint32_t ra3) {
    c->r[31] = ra1; f_089FB928(c);
    c->r[5] = c->r[3];
    c->r[7] = c->r[19];
    c->r[6] = c->r[18];
    ARG(0) = c->r[2]; c->r[31] = ra2; f_089FB6A8(c);
    c->r[5] = c->r[3];
    ARG(0) = c->r[2]; c->r[31] = ra3; f_089FBA04(c);
}

/* (a): +128 counted on, the start bytes and halves set (+1 1 - +92, the +36..+51 and +136 0xFF),
 * 0x0888A8DC with the 0x08A26A48 row by 0x092E1228's +79, +12/+24 -4 and +14/+26 0x78, then +12,
 * +14 and +6 each scaled on (by 0x08A26B18/0x08A26B1C). */
SFA_FUNC(0888A740, ui_item_start) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 128) + 1;
    *B(c->r[16] + 128) = (uint8_t)ARG(0);
    c->r[5] = 1;
    ARG(0) = *B(c->r[16] + 92);
    c->r[6] = 7;
    *B(c->r[16] + 93) = 1;
    c->r[7] = 1;
    *B(c->r[16] + 55) = 7;
    ARG(0) = 1 - ARG(0);
    *B(c->r[16] + 1) = (uint8_t)ARG(0);
    *B(c->r[16] + 3) = 0;
    *B(c->r[16] + 54) = 0x12;
    *B(c->r[16] + 88) = 1;
    *B(c->r[16] + 89) = 1;
    *B(c->r[16] + 137) = 1;
    {
        static const uint8_t ff[] = { 136, 51, 50, 49, 48, 45, 44, 43, 42, 39, 38, 37, 36 };
        for (unsigned i = 0; i < sizeof ff; i++) *B(c->r[16] + ff[i]) = 0xFF;
    }
    *H(c->r[16] + 6) = 0x38;
    *H(c->r[16] + 10) = 0x54;
    *B(c->r[16] + 56) = 0;
    *B(c->r[16] + 138) = 1;
    ARG(0) = (uint32_t)S8(0x092E1228u + 79) << 4;
    c->r[5] = ARG(0) + 0x08A26A48u;
    *W(c->r[29] + 20) = c->r[18];
    *W(c->r[29] + 24) = c->r[19];
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0888A810u; f_0888A8DC(c);
    *H(c->r[16] + 12) = 0xFFFC;
    *H(c->r[16] + 24) = 0xFFFC;
    c->r[5] = (uint32_t)S16(c->r[16] + 12);
    *H(c->r[16] + 14) = 0x78;
    *H(c->r[16] + 26) = 0x78;
    ARG(0) = c->r[5]; c->r[31] = 0x0888A834u; f_089FB928(c);
    ARG(0) = 0x08A20000u;
    c->r[19] = *W(0x08A26B1Cu);
    c->r[18] = *W(0x08A26B18u);
    c->r[5] = c->r[3];
    c->r[7] = c->r[19];
    c->r[6] = c->r[18];
    ARG(0) = c->r[2]; c->r[31] = 0x0888A854u; f_089FB6A8(c);
    c->r[5] = c->r[3];
    ARG(0) = c->r[2]; c->r[31] = 0x0888A860u; f_089FBA04(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 14);
    *H(c->r[16] + 12) = (uint16_t)c->r[2];
    scale_step(c, 0x0888A86Cu, 0x0888A880u, 0x0888A88Cu);
    ARG(0) = (uint32_t)S16(c->r[16] + 6);
    *H(c->r[16] + 14) = (uint16_t)c->r[2];
    scale_step(c, 0x0888A898u, 0x0888A8ACu, 0x0888A8B8u);
    *H(c->r[16] + 6) = (uint16_t)c->r[2];
    c->r[16] = *W(c->r[29] + 16);
    c->r[18] = *W(c->r[29] + 20);
    c->r[19] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (): 0x08E75912's +4 3; on a 0x100 press 0x0887C4CC (0x2F), 0x0880A39C, +5/+2 cleared and
 * 0x088BF854; else the first time (+2 0 to 1) 0x088BF908 and 0x08822EAC (0x96, n) for the 31 rows. */
SFA_FUNC(088BF5F0, menu_rows_open) {
    c->r[29] -= 0x20;
    c->r[5] = 0x08E70000u;
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] = 0x08E75BA0u;
    c->r[6] = *W(c->r[5] + 12);
    ARG(0) = 3;
    c->r[16] = 0x08E75912u;
    c->r[5] = *W(c->r[5] + 56);
    *B(c->r[16] + 4) = 3;
    ARG(0) = (c->r[6] | c->r[5]) & 0x100;
    *W(c->r[29] + 20) = c->r[31];
    {
        int none = ARG(0) == 0;
        ARG(0) = 0;
        if (!none) {
            c->r[5] = 0x2F;
            c->r[6] = 0xC0; c->r[31] = 0x088BF63Cu; f_0887C4CC(c);
            c->r[31] = 0x088BF644u; f_0880A39C(c);
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 2) = 0;
            c->r[31] = 0x088BF650u; f_088BF854(c);
            goto out;
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 2);
    {
        int shown = ARG(0) != 0;
        ARG(0) += 1;
        if (shown) goto out;
    }
    *B(c->r[16] + 2) = (uint8_t)ARG(0);
    c->r[31] = 0x088BF66Cu; f_088BF908(c);
    {
        static const uint8_t rows[] = { 0x1A, 0x19, 0x1E, 0x1D, 0x1C, 0x1B, 0x18, 0x17, 0x16, 0x15, 0x14,
                                        0x13, 0x12, 0x11, 0x10, 0x0F, 0x0E, 0x0D, 0x0C, 0x0B, 0x0A, 0x09,
                                        0x08, 0x07, 0x06, 0x05, 0x04, 0x03, 0x02, 0x01, 0x00 };
        for (unsigned i = 0; i < sizeof rows; i++) {
            ARG(0) = 0x96;
            c->r[5] = rows[i]; c->r[31] = 0x088BF678u + 12 * i; f_08822EAC(c);
        }
    }
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* The 0893FFBC step on: +7 counted on and 0x088616EC (a, 5). */
static void step_on_5(Cpu *c, uint32_t ra) {
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) = c->r[16];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = 5; c->r[31] = ra; f_088616EC(c);
}

/* (a): with +77 set 0x0886E3CC (8, 8) for a and its +92, +77 cleared, the +0x3BA mark set (-1)
 * and 0x0886B68C (3 when +80 or the mark was set, else 2); on a hit 0x0886B144 (1) and the step
 * on; else 0x0886B880, and with the mark the +92 +698 check (0x0886B954) and the step on, or
 * 0x08861848. */
SFA_FUNC(0893FFBC, mark_hit_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0) + 0x3B8;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 28) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16];
        c->r[5] = 8;
        c->r[6] = 8; c->r[31] = 0x0893FFF4u; f_0886E3CC(c);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 8;
        c->r[6] = 8; c->r[31] = 0x08940004u; f_0886E3CC(c);
        *B(c->r[16] + 77) = 0;
        c->r[5] = (uint32_t)S8(c->r[16] + 80);
        ARG(0) = 3;
        if (c->r[5] != 0) {
            *B(c->r[17] + 2) = 0xFF;
            c->r[5] = 0xFFFFFFFFu;
            c->r[5] = ARG(0);
        } else {
            c->r[5] = (uint32_t)S8(c->r[17] + 2);
            int marked = c->r[5] != 0;
            c->r[5] = ARG(0);
            if (!marked) {
                c->r[5] = 0xFFFFFFFFu;
                ARG(0) = 2;
                *B(c->r[17] + 2) = 0xFF;
                c->r[5] = ARG(0);
            }
        }
        ARG(0) = c->r[16]; c->r[31] = 0x08940044u; f_0886B68C(c);
        ARG(0) = c->r[16];
        if (c->r[2] != 0) {
            c->r[5] = 1; c->r[31] = 0x08940074u; f_0886B144(c);
            step_on_5(c, 0x0894008Cu);
            goto out;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08940054u; f_0886B880(c);
    ARG(0) = (uint32_t)S8(c->r[17] + 2);
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08940140u; f_08861848(c);
        goto out;
    }
    ARG(0) = (uint32_t)S8(c->r[18] + 698);
    {
        int clear = ARG(0) == 0;
        c->r[17] = 1;
        if (!clear) {
            ARG(0) = c->r[16]; c->r[31] = 0x089400B4u; f_0886B954(c);
            if (c->r[2] == 0) {
                ARG(0) = c->r[16]; c->r[31] = 0x089400E8u; f_08861848(c);
                goto out;
            }
            c->r[17] = 1;
        }
    }
    ARG(0) = c->r[16];
    c->r[5] = 1; c->r[31] = 0x089400CCu; f_0886B144(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 386);
    if (ARG(0) == c->r[17]) {
        ARG(0) = (uint32_t)S8(c->r[16] + 251);
        if (ARG(0) != 0) {
            ARG(0) = (uint32_t)S16(c->r[18] + 112);
            if ((int32_t)ARG(0) >= 0) *B(c->r[18] + 698) = 0;
        }
    }
    step_on_5(c, 0x08940130u);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (a): +192 2; with +373 set and +386 negative and +491 bit 3 the 1/0/7/0 start and 0x0894FFF0;
 * else +7 3, +235 1, 0x08863A50 and by +193/+194 either the 1/0/5/0 start (+194 1 with +290 low 4),
 * 0x0886CA2C (1) and 0x08861674 (0x20 or 0x21 by +78), or 0x0886CA2C with the 0x08A7E744 row by
 * +194 and 0x08861674 (0x12 or 0x18 by +78, 3 more with +193, plus +194). */
SFA_FUNC(0894F270, fall_land_start) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 2;
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 192) = 2;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 1;
    if (c->r[5] != 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 386);
        if ((int32_t)c->r[5] < 0) {
            c->r[5] = (uint32_t)S8(c->r[16] + 491) & 0x8;
            int bit = c->r[5] != 0;
            c->r[5] = 1;
            if (bit) {
                *B(c->r[16] + 4) = 1;
                c->r[5] = 7;
                *B(c->r[16] + 5) = 0;
                *B(c->r[16] + 6) = 7;
                *B(c->r[16] + 7) = 0;
                *B(c->r[16] + 236) = (uint8_t)ARG(0);
                *B(c->r[16] + 235) = 1;
                ARG(0) = c->r[16]; c->r[31] = 0x0894F304u; f_0894FFF0(c);
                goto out;
            }
        }
    }
    ARG(0) = 3;
    *B(c->r[16] + 7) = 3;
    *B(c->r[16] + 235) = 1;
    ARG(0) = c->r[16]; c->r[31] = 0x0894F2C8u; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0x08A80000u;
    if (*B(c->r[16] + 193) != 0 && ARG(0) == c->r[17]) {
        c->r[5] = *H(c->r[16] + 290) & 0xF;
        c->r[6] = 4;
        int four = c->r[5] == c->r[6];
        c->r[5] = 0x08A80000u;
        if (four) {
            *B(c->r[16] + 4) = 1;
            ARG(0) = 5;
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = 5;
            *B(c->r[16] + 7) = 0;
            ARG(0) = c->r[16];
            c->r[5] = 1; c->r[31] = 0x0894F358u; f_0886CA2C(c);
            *B(c->r[16] + 123) = 0;
            *B(c->r[16] + 199) = 0;
            c->r[5] = (uint32_t)S8(c->r[16] + 78);
            ARG(0) = c->r[5] != 0 ? 0x21 : 0x20;
            c->r[5] = ARG(0) & 0xFFFF;
            ARG(0) = c->r[16]; c->r[31] = 0x0894F37Cu; f_08861674(c);
            goto out;
        }
    }
    ARG(0) += ARG(0);
    c->r[5] += 0xFFFFE744u;
    ARG(0) += c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0));
    ARG(0) = c->r[16]; c->r[31] = 0x0894F3A8u; f_0886CA2C(c);
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    c->r[5] = c->r[6] == 0 ? 0x12 : 0x18;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[7] = (uint32_t)S8(c->r[16] + 193);
    c->r[6] = c->r[5];
    if (c->r[7] != 0) {
        c->r[5] += 3;
        c->r[6] = (uint32_t)(int32_t)(int16_t)c->r[5];
    }
    c->r[5] = (c->r[6] + ARG(0)) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x0894F3E4u; f_08861674(c);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (a): with +192 2 0x08987728; else by step +7: 0 on (+11 from +697, 0x088616EC 0); 1 0x08861848
 * unless +75 is negative, then 0x0886A6D4 (0x2D) to step 3 (0x089874E0, 0x088616EC 4) or on
 * (0x088616EC 1); 2 0x08861848 or 0x0886469C by +75; 3 with +77 the step on, 0x0887DD30 (0x5F),
 * 0x0886E3CC for a and its +92 (0x08A93D88 +1/+3, 4) and 0x0886B144 (0x2D), then 0x08861848;
 * 4 0x08861848 then 0x0886469C or the +77 flip of +11; always 0x089874A4. */
SFA_FUNC(08987554, guard_cycle_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 192);
    ARG(0) = 2;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    if (c->r[5] == ARG(0)) {
        ARG(0) = c->r[16]; c->r[31] = 0x0898770Cu; f_08987728(c);
        goto tail;
    }
    c->r[5] = *B(c->r[16] + 7);
    c->r[6] = 1;
    switch (c->r[5]) {
    case 0:
        ARG(0) = c->r[5] + 1;
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = 0; c->r[31] = 0x089875A0u; f_088616EC(c);
        break;
    case 1:
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        {
            int neg = (int32_t)ARG(0) < 0;
            ARG(0) = c->r[16];
            if (!neg) { c->r[31] = 0x089875C4u; f_08861848(c); break; }
        }
        c->r[5] = 0x2D; c->r[31] = 0x089875D4u; f_0886A6D4(c);
        ARG(0) = 3;
        if (c->r[2] != 0) {
            *B(c->r[16] + 7) = 3;
            ARG(0) = c->r[16]; c->r[31] = 0x089875E8u; f_089874E0(c);
            ARG(0) = c->r[16];
            c->r[5] = 4; c->r[31] = 0x089875F4u; f_088616EC(c);
        } else {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 1; c->r[31] = 0x08987614u; f_088616EC(c);
        }
        break;
    case 2:
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x08987638u; f_08861848(c); }
        else { ARG(0) = c->r[16]; c->r[31] = 0x08987648u; f_0886469C(c); }
        break;
    case 3:
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        {
            int clear = ARG(0) == 0;
            ARG(0) = c->r[5] + 1;
            if (!clear) {
                *B(c->r[16] + 7) = (uint8_t)ARG(0);
                *B(c->r[16] + 77) = 0;
                ARG(0) = c->r[16];
                c->r[5] = 0x5F; c->r[31] = 0x08987678u; f_0887DD30(c);
                c->r[17] = 0x08A93D88u;
                c->r[5] = *B(c->r[17] + 1);
                ARG(0) = c->r[16];
                c->r[6] = 4; c->r[31] = 0x08987690u; f_0886E3CC(c);
                ARG(0) = *W(c->r[16] + 92);
                c->r[5] = *B(c->r[17] + 3);
                c->r[6] = 4; c->r[31] = 0x089876A0u; f_0886E3CC(c);
                ARG(0) = c->r[16];
                c->r[5] = 0x2D; c->r[31] = 0x089876ACu; f_0886B144(c);
            }
        }
        ARG(0) = c->r[16]; c->r[31] = 0x089876B4u; f_08861848(c);
        break;
    case 4:
        ARG(0) = c->r[16]; c->r[31] = 0x089876CCu; f_08861848(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x089876E0u; f_0886469C(c);
            break;
        }
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) {
            ARG(0) = *B(c->r[16] + 11);
            *B(c->r[16] + 77) = 0;
            ARG(0) ^= 1;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
        }
        break;
    default:
        break;
    }
tail:
    ARG(0) = c->r[16]; c->r[31] = 0x08987714u; f_089874A4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* One 089D9F44 copy: 0x08822EAC (0x4F, 0x14) and on a slot the owner (s1) copied in: +88, the
 * +73/+118/+119/+116/+12/+13/+9 bytes, +137 the mark, +138 0, then +86/+148/+164 (5, +148, 1 when
 * the owner's +137 is clear). Returns 0 with a0 the owner when none was free. */
static int copy_spawn(Cpu *c, uint32_t ra, int mark) {
    ARG(0) = 0x4F;
    c->r[5] = 0x14; c->r[31] = ra; f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) == 0) { ARG(0) = c->r[17]; return 0; }
    uint32_t o = ARG(0), s = c->r[17];
    *W(o + 88) = s;
    *B(o + 73) = *B(s + 73);
    *B(o + 118) = *B(s + 118);
    *B(o + 119) = *B(s + 119);
    *B(o + 116) = *B(s + 116);
    *B(o + 12) = *B(s + 12);
    if (mark) c->r[6] = 1;
    *B(o + 13) = *B(s + 13);
    c->r[5] = *B(s + 9);
    if (mark) { *B(o + 137) = 1; *B(o + 9) = (uint8_t)c->r[5]; *B(o + 138) = 0; }
    else { *B(o + 138) = 0; *B(o + 9) = (uint8_t)c->r[5]; *B(o + 137) = 0; }
    c->r[5] = (uint32_t)S8(s + 137);
    if (c->r[5] == 0) {
        *H(o + 86) = 5;
        c->r[5] = *W(s + 148);
        c->r[6] = 1;
        *W(o + 148) = c->r[5];
        *W(o + 164) = 1;
    } else {
        c->r[5] = *H(s + 86);
        *H(o + 86) = (uint16_t)c->r[5];
        c->r[5] = *W(s + 148);
        *W(o + 148) = c->r[5];
        c->r[5] = *W(s + 164);
        *W(o + 164) = c->r[5];
    }
    return 1;
}

/* (a, b): with +138 clear two copies (the second marked +137 1); always 0x089DA3E0 (a, b). */
SFA_FUNC(089D9F44, spawn_twin_copies) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 138);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = c->r[5];
    if (c->r[6] == 0 && copy_spawn(c, 0x089D9F70u, 0)) copy_spawn(c, 0x089DA008u, 1);
    ARG(0) = c->r[17];
    c->r[5] = c->r[16]; c->r[31] = 0x089DA0A4u; f_089DA3E0(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}
