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
void f_08821044(Cpu *c); void f_08821AA8(Cpu *c); void f_08822EAC(Cpu *c); void f_089D8424(Cpu *c);
void f_089D8C40(Cpu *c); void f_089DACA4(Cpu *c); void f_089F3430(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}
static void frame_x_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
static void call_x(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): an effect landing. After 0x08821044 / 0x08821AA8, once within 32 of the floor (+132)
 * and 0x089D8424 agrees, it steps on (+5) and settles (+18 the +112 anchor 64 toward the
 * facing, +22 the floor, +135 1, the speeds cleared, frame +80 + 4 by 0x089D8C40) and drops a
 * 0x4B piece (frame +80 + 5, x's colours / layer / flags, +96 0x400 away from the facing, +100
 * -0x800, 256 out from x and 208 below it), kept at +88. */
SFA_FUNC(089D9164, effect_land_drop) {
    uint32_t x = frame_x_in(c);
    call_x(c, x, f_08821044, 0x089D9178u);
    call_x(c, x, f_08821AA8, 0x089D9180u);
    c->r[5] = (uint32_t)S16(x + 22);
    ARG(0) = (S16(x + 132) + 0x20) < (int32_t)c->r[5];
    if (ARG(0) != 0) goto out;
    call_x(c, x, f_089D8424, 0x089D91A0u);
    if (c->r[2] == 0) goto out;
    *B(x + 5) = (uint8_t)(*B(x + 5) + 1);
    c->r[5] = *B(x + 11);
    int32_t anchor = S16(x + 112);
    *H(x + 18) = (uint16_t)(c->r[5] != 0 ? anchor - 0x40 : anchor + 0x40);
    *H(x + 22) = (uint16_t)S16(x + 132);
    *B(x + 135) = 1;
    int32_t frame = S8(x + 80);
    *W(x + 108) = 0;
    *W(x + 104) = 0;
    *W(x + 100) = 0;
    *W(x + 96) = 0;
    c->r[5] = (uint32_t)(frame + 4) & 0xFFFF;
    call_x(c, x, f_089D8C40, 0x089D9208u);
    ARG(0) = 0x4B; c->r[5] = 2;
    c->r[31] = 0x089D9214u; f_08822EAC(c);
    uint32_t e = c->r[2];
    ARG(0) = e;
    *B(e + 11) = *B(x + 11);
    *B(e + 116) = (uint8_t)(S8(x + 80) + 5);
    *H(e + 24) = 7;
    *B(e + 9) = *B(x + 9);
    *B(e + 117) = 0;
    *B(e + 13) = (uint8_t)S8(x + 136);
    *H(e + 112) = 0;
    *H(e + 114) = 0;
    *W(e + 96) = 0x400;
    *W(e + 100) = 0xFFFFF800u;
    *W(e + 104) = 0;
    *W(e + 108) = 0;
    *B(e + 118) = *B(x + 118);
    *B(e + 119) = *B(x + 119);
    *B(e + 80) = 0;
    *B(e + 120) = *B(x + 119);
    *B(e + 136) = 0;
    *B(e + 137) = 0;
    *B(e + 138) = (uint8_t)S8(x + 138);
    *B(e + 73) = (uint8_t)S8(x + 73);
    *B(e + 12) = (uint8_t)S8(x + 12);
    *H(e + 86) = *H(x + 86);
    *W(e + 88) = 0;
    *W(e + 148) = *W(x + 148);
    *W(x + 88) = e;
    c->r[6] = *B(e + 11);
    c->r[5] = (uint32_t)S16(x + 18);
    if (c->r[6] != 0) {
        c->r[6] = *W(e + 96);
        *H(e + 18) = (uint16_t)(c->r[5] + 0x100);
        c->r[5] = 0 - c->r[6];
        *W(e + 96) = c->r[5];
    } else {
        c->r[5] -= 0x100;
        *H(e + 18) = (uint16_t)c->r[5];
    }
    c->r[16] = (uint32_t)S16(x + 22) + 0xD0;
    *H(e + 22) = (uint16_t)c->r[16];
out:
    frame_x_out(c);
}

/* (x, p): while p's +2 is under x's +120 x falls by +104 and the spark pair timer 0x089DACA4
 * runs (x, p); after it steps on (+5) with +82 0 and +83 11. */
SFA_FUNC(089DAC20, spark_pair_until) {
    c->r[29] -= 0x20;
    uint32_t x = ARG(0), p = c->r[5];
    c->r[7] = p;
    c->r[6] = S16(p + 2) < (int32_t)(int16_t)*B(x + 120);
    c->r[5] = x;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = p;
    if (c->r[6] == 0) {
        ARG(0) = (uint32_t)*B(x + 5) + 1;
        c->r[6] = x + 0x52;
        *B(x + 5) = (uint8_t)ARG(0);
        ARG(0) = 0xB;
        *B(x + 82) = 0;
        *B(x + 83) = 0xB;
    } else {
        c->r[8] = *W(x + 104);
        c->r[7] = *W(x + 20) + c->r[8];
        c->r[6] = p;
        ARG(0) = x;
        *W(x + 20) = c->r[7];
        c->r[5] = p;
        c->r[31] = 0x089DAC98u; f_089DACA4(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (dst, begin, end, out_len): a number's text [begin, end] with the thousands grouped by
 * commas, built backwards in a stack buffer and copied to dst by 0x089F3430 (its length to
 * *out_len). The fraction after a '.' is left alone; a number with an exponent (e / E) is not
 * touched and begin is returned; missing arguments return 0; else dst. An fp frame of 0x30
 * with the buffer below it, keeping s0..s2. */
SFA_FUNC(089F54CC, number_group_digits) {
    c->r[29] -= 0x30;
    uint32_t fp = c->r[29];
    *W(fp + 36) = c->r[30];
    c->r[30] = fp;
    *W(fp + 24) = c->r[16];
    uint32_t dst = ARG(0), begin = c->r[5], end = c->r[6];
    c->r[16] = dst;
    uint32_t len = end - begin + 10;
    ARG(0) = len;
    *W(fp + 28) = c->r[17];
    c->r[8] = len + 15;
    c->r[9] = 0xFFFFFFF0u;
    c->r[17] = c->r[7];
    c->r[7] = c->r[8] & c->r[9];
    *W(fp + 32) = c->r[18];
    *W(fp + 40) = c->r[31];
    c->r[29] -= c->r[7];
    uint32_t w = c->r[29] + 0x10 + len - 1;      /* the buffer is filled from its end */
    c->r[7] = w;
    c->r[8] = 0;
    if (dst == 0 || begin == 0 || end == 0) { c->r[2] = 0; goto out; }

    /* Find the decimal point and any exponent. */
    *W(fp + 16) = 0;
    c->r[13] = begin;
    *W(fp + 20) = end;
    c->r[11] = 2;
    c->r[2] = 'e'; c->r[3] = 'E'; c->r[12] = '.';
    c->r[9] = 0;                                  /* 0 none yet, 1 a point, 2 an exponent */
    c->r[14] = end;                               /* where the point is */
    c->r[10] = end < c->r[13];
    while (c->r[10] == 0 && c->r[9] != 2) {
        c->r[10] = (uint32_t)S8(c->r[13]);
        if (c->r[10] == 'e' || c->r[10] == 'E') c->r[9] = 2;
        else if (c->r[10] == '.') {
            c->r[14] = c->r[13];
            if (c->r[9] == 0) c->r[9] = 1;
        }
        c->r[13]++;
        c->r[10] = end < c->r[13];
    }
    *W(fp + 16) = c->r[9];
    *W(fp + 20) = c->r[14];
    c->r[9] = *W(fp + 16);
    c->r[10] = begin < end;
    if (c->r[9] == 2) { c->r[2] = begin; goto out; }
    c->r[9] = (uint32_t)S8(end);
    if (c->r[10] != 0) {
        /* Copy backwards, a comma before every third digit left of the point. */
        c->r[10] = *W(fp + 20);
        c->r[11] = 3;
        c->r[2] = ',';
        uint32_t pos = end;
        do {
            *B(c->r[7]) = (uint8_t)c->r[9];
            c->r[9] = c->r[10] < pos;
            c->r[7]--;
            if (c->r[9] == 0) {
                DIV(c, c->r[8], c->r[11]);
                c->r[9] = c->hi;
                if (c->r[9] == 0 && c->r[8] != 0) {
                    *B(c->r[7]) = ',';
                    c->r[7]--;
                    ARG(0)++;
                }
                c->r[8]++;
            }
            pos--;
            c->r[6] = pos;
            c->r[3] = begin < pos;
            c->r[9] = (uint32_t)S8(pos);
        } while (c->r[3] != 0);
    }
    c->r[18] = ARG(0) - 10;
    *B(c->r[7]) = (uint8_t)c->r[9];
    ARG(0) = dst; c->r[5] = c->r[7]; c->r[6] = c->r[18];
    c->r[31] = 0x089F5674u; f_089F3430(c);
    *W(c->r[17]) = c->r[18];
    c->r[2] = c->r[16];
out:
    c->r[29] = c->r[30];
    c->r[16] = *W(c->r[29] + 24);
    c->r[17] = *W(c->r[29] + 28);
    c->r[18] = *W(c->r[29] + 32);
    c->r[30] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}
