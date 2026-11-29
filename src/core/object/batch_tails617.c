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
void f_089F8308(Cpu *c); void f_089FB254(Cpu *c); void f_089FB330(Cpu *c); void f_089FB6A8(Cpu *c);
void f_089FB928(Cpu *c);

/* fdlibm's constants for log10, below 0x08AE0000 (lo word, then hi word 4 on). */
#define LK(off) (0x08AE0000u - (off))
#define K_TWO54     30136u
#define K_ZERO      30072u
#define K_MTWO54    30032u
#define K_L10_2LO   30048u   /* log10(2) low part */
#define K_IVLN10    30064u   /* 1 / ln(10) */
#define K_L10_2HI   30056u   /* log10(2) high part */

/* A soft-float call on two word-pair doubles (a0:a1, a2:a3), the result in v0:v1. */
static void dcall2(Cpu *c, void (*fn)(Cpu *), uint32_t back, uint32_t alo, uint32_t ahi,
                   uint32_t blo, uint32_t bhi) {
    ARG(0) = alo; c->r[5] = ahi; c->r[6] = blo; c->r[7] = bhi;
    c->r[31] = back; fn(c);
}
static void dcall2_k(Cpu *c, void (*fn)(Cpu *), uint32_t back, uint32_t alo, uint32_t ahi, uint32_t off) {
    dcall2(c, fn, back, alo, ahi, *W(LK(off)), *W(LK(off) + 4));
}

static void log10_out(Cpu *c) {
    uint32_t sp = c->r[29];
    c->r[16] = *W(sp + 40);
    c->r[17] = *W(sp + 44);
    c->r[18] = *W(sp + 48);
    c->r[19] = *W(sp + 52);
    c->r[20] = *W(sp + 56);
    c->r[21] = *W(sp + 60);
    c->r[31] = *W(sp + 64);
    c->r[29] += 0x50;
}

/* (x as a0:a1): the C library's log10 (fdlibm's __ieee754_log10) on a word-pair double:
 * log10(0) = -2^54 / 0, below 0 0 / 0, inf or NaN x + x; else with x = 2^n m (n = k + i, m's
 * exponent made 0 or -1 by the sign of n), y = n: y log10_2lo + ivln10 log(m) (0x089F8308)
 * + y log10_2hi. A 0x50 frame keeping s0..s5 and ra. */
SFA_FUNC(089F8BCC, lib_log10) {
    c->r[29] -= 0x50;
    uint32_t sp = c->r[29];
    *W(sp + 20) = c->r[5];
    *W(sp + 16) = ARG(0);
    c->r[7] = *W(sp + 20);                  /* hx */
    c->r[8] = 0x100000;
    *W(sp + 44) = c->r[17];
    *W(sp + 48) = c->r[18];
    c->r[6] = *W(sp + 16);                  /* lx */
    c->r[18] = 0;                           /* k */
    c->r[17] = c->r[5];
    c->r[8] = (int32_t)c->r[7] < (int32_t)c->r[8];
    *W(sp + 40) = c->r[16];
    *W(sp + 52) = c->r[19];
    *W(sp + 56) = c->r[20];
    *W(sp + 60) = c->r[21];
    *W(sp + 64) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[8] != 0) {
        /* x < 2^-1022 */
        ARG(0) = (c->r[7] & 0x7FFFFFFFu) | c->r[6];
        {
            int nonzero = ARG(0) != 0;
            ARG(0) = 0x08AE0000u;
            if (!nonzero) {
                c->r[6] = 0x08AE0000u;
                dcall2(c, f_089FB6A8, 0x089F8C44u, *W(LK(K_MTWO54)), *W(LK(K_MTWO54) + 4),
                       *W(LK(K_ZERO)), *W(LK(K_ZERO) + 4));
                log10_out(c);
                return;
            }
        }
        if ((int32_t)c->r[7] < 0) {
            c->r[9] = *W(LK(K_ZERO) + 4);
            c->r[8] = *W(LK(K_ZERO));
            dcall2(c, f_089FB6A8, 0x089F8CC0u, c->r[8], c->r[9], c->r[8], c->r[9]);
            log10_out(c);
            return;
        }
        /* subnormal: scaled up by 2^54 */
        c->r[18] = 0xFFFFFFCAu;
        dcall2_k(c, f_089FB330, 0x089F8C8Cu, c->r[16], c->r[17], K_TWO54);
        c->r[17] = c->r[3];
        c->r[16] = c->r[2];
        *W(sp + 28) = c->r[17];
        *W(sp + 24) = c->r[16];
        c->r[7] = *W(sp + 28);
    }
    ARG(0) = (int32_t)c->r[7] < 0x7FF00000;
    {
        int finite = ARG(0) != 0;
        ARG(0) = (uint32_t)((int32_t)c->r[7] >> 20);
        if (!finite) {
            dcall2(c, f_089FB254, 0x089F8D08u, c->r[16], c->r[17], c->r[16], c->r[17]);
            log10_out(c);
            return;
        }
    }
    ARG(0) = c->r[18] + ARG(0) - 1023;
    c->r[5] = (ARG(0) & 0x80000000u) >> 31;          /* i: 1 for a negative exponent */
    c->r[6] = 0x000FFFFFu;
    c->r[8] = 0x3FF;
    c->r[6] = c->r[7] & c->r[6];
    c->r[7] = (c->r[8] - c->r[5]) << 20;
    c->r[18] = c->r[6] | c->r[7];                    /* m's high word */
    ARG(0) = c->r[5] + ARG(0);
    c->r[31] = 0x089F8D64u; f_089FB928(c);           /* y = n */
    *W(sp + 36) = c->r[17];
    *W(sp + 32) = c->r[16];
    *W(sp + 36) = c->r[18];
    c->r[17] = *W(sp + 36);
    c->r[16] = *W(sp + 32);
    c->r[21] = c->r[3];
    c->r[20] = c->r[2];
    dcall2_k(c, f_089FB330, 0x089F8D98u, c->r[20], c->r[21], K_L10_2LO);
    c->r[19] = c->r[3];
    c->r[18] = c->r[2];
    ARG(0) = c->r[16]; c->r[5] = c->r[17];
    c->r[31] = 0x089F8DACu; f_089F8308(c);           /* log(m) */
    dcall2_k(c, f_089FB330, 0x089F8DC4u, c->r[2], c->r[3], K_IVLN10);
    dcall2(c, f_089FB254, 0x089F8DD8u, c->r[18], c->r[19], c->r[2], c->r[3]);
    c->r[17] = c->r[3];
    c->r[16] = c->r[2];
    dcall2_k(c, f_089FB330, 0x089F8DF8u, c->r[20], c->r[21], K_L10_2HI);
    dcall2(c, f_089FB254, 0x089F8E0Cu, c->r[16], c->r[17], c->r[2], c->r[3]);
    log10_out(c);
}
#undef LK
