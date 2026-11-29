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
void f_089FB254(Cpu *c); void f_089FB2BC(Cpu *c); void f_089FB330(Cpu *c); void f_089FB6A8(Cpu *c);
void f_089FB8CC(Cpu *c); void f_089FB928(Cpu *c);

/* fdlibm's constants for log, below 0x08AE0000 (lo word, then hi word 4 on). */
#define LK(off) (0x08AE0000u - (off))
#define K_TWO54   30136u   /* 2^54 */
#define K_ZERO    30072u
#define K_MTWO54  30032u   /* -2^54 */
#define K_ONE     30176u
#define K_LN2HI   30152u
#define K_LN2LO   30144u
#define K_THIRD   30024u   /* 0.33333333333333333 */
#define K_HALF    30016u
#define K_TWO     30008u
#define K_LG1     30128u
#define K_LG2     30120u
#define K_LG3     30112u
#define K_LG4     30104u
#define K_LG5     30096u
#define K_LG6     30088u
#define K_LG7     30080u

/* A soft-float call on two doubles held as word pairs: a0:a1 and a2:a3 (lo, hi), the result
 * in v0:v1. fn is one of the library's double add / sub / mul / div. */
static void dcall(Cpu *c, void (*fn)(Cpu *), uint32_t back, uint32_t alo, uint32_t ahi,
                  uint32_t blo, uint32_t bhi) {
    ARG(0) = alo; c->r[5] = ahi; c->r[6] = blo; c->r[7] = bhi;
    c->r[31] = back; fn(c);
}
/* the constant at LK(off) as the second operand */
static void dcall_k(Cpu *c, void (*fn)(Cpu *), uint32_t back, uint32_t alo, uint32_t ahi, uint32_t off) {
    dcall(c, fn, back, alo, ahi, *W(LK(off)), *W(LK(off) + 4));
}
#define DADD f_089FB254
#define DSUB f_089FB2BC
#define DMUL f_089FB330
#define DDIV f_089FB6A8

static void log_out(Cpu *c) {
    uint32_t sp = c->r[29];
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

/* (x as a0:a1): the C library's log (fdlibm's __ieee754_log) on a word-pair double through the
 * library's soft-float calls (0x089FB254 add, 0x089FB2BC sub, 0x089FB330 mul, 0x089FB6A8
 * div, 0x089FB8CC compare, 0x089FB928 int to double), kept to the original's call order and
 * saved registers. log(0) = -2^54 / 0, log(x < 0) = 0 / 0, log(inf or NaN) = x + x; x is split
 * as 2^k (1 + f) with sqrt(2)/2 < 1 + f < sqrt(2); a tiny f uses the short series, else
 * s = f / (2 + f) and the Lg1..Lg7 polynomial. A 0x60 frame keeping s0..s7, fp and ra. */
SFA_FUNC(089F8308, lib_log) {
    c->r[29] -= 0x60;
    uint32_t sp = c->r[29];
    *W(sp + 4) = c->r[5];
    *W(sp) = ARG(0);
    c->r[8] = *W(sp + 4);                   /* hx */
    *W(sp + 64) = c->r[18];
    c->r[18] = 0x100000;
    *W(sp + 56) = c->r[16];
    c->r[9] = *W(sp);                       /* lx */
    c->r[16] = 0;                           /* k */
    c->r[7] = c->r[5];
    c->r[10] = (int32_t)c->r[8] < 0x100000;
    *W(sp + 60) = c->r[17];
    *W(sp + 68) = c->r[19];
    *W(sp + 72) = c->r[20];
    *W(sp + 76) = c->r[21];
    *W(sp + 80) = c->r[22];
    *W(sp + 84) = c->r[23];
    *W(sp + 88) = c->r[30];
    *W(sp + 92) = c->r[31];
    c->r[6] = ARG(0);
    if (c->r[10] != 0) {
        /* x < 2^-1022 */
        ARG(0) = (c->r[8] & 0x7FFFFFFFu) | c->r[9];
        {
            int nonzero = ARG(0) != 0;
            ARG(0) = 0x08AE0000u;
            if (!nonzero) {
                c->r[6] = 0x08AE0000u;
                dcall(c, DDIV, 0x089F838Cu, *W(LK(K_MTWO54)), *W(LK(K_MTWO54) + 4),
                      *W(LK(K_ZERO)), *W(LK(K_ZERO) + 4));
                log_out(c);
                return;
            }
        }
        if ((int32_t)c->r[8] < 0) {
            c->r[9] = *W(LK(K_ZERO) + 4);
            c->r[8] = *W(LK(K_ZERO));
            dcall(c, DDIV, 0x089F841Cu, c->r[8], c->r[9], c->r[8], c->r[9]);
            log_out(c);
            return;
        }
        /* subnormal: scaled up by 2^54 */
        c->r[9] = *W(LK(K_TWO54) + 4);
        c->r[8] = *W(LK(K_TWO54));
        c->r[16] = 0xFFFFFFCAu;             /* k = -54 */
        dcall(c, DMUL, 0x089F83E8u, c->r[6], c->r[7], c->r[8], c->r[9]);
        c->r[7] = c->r[3];
        c->r[6] = c->r[2];
        *W(sp + 12) = c->r[7];
        *W(sp + 8) = c->r[6];
        c->r[8] = *W(sp + 12);
    }
    ARG(0) = (int32_t)c->r[8] < 0x7FF00000;
    c->r[5] = 0x100000;
    if (ARG(0) == 0) {
        /* inf or NaN: x + x */
        dcall(c, DADD, 0x089F84F4u, c->r[6], c->r[7], c->r[6], c->r[7]);
        log_out(c);
        return;
    }
    ARG(0) = (uint32_t)((int32_t)c->r[8] >> 20);
    c->r[17] = 0x000FFFFFu;
    ARG(0) = c->r[16] + ARG(0);
    c->r[16] = c->r[8] & c->r[17];          /* hx & 0xfffff */
    c->r[5] = (c->r[16] + 0x95F64) & c->r[18];
    c->r[18] = ARG(0) - 1023;
    *W(sp + 20) = c->r[7];
    ARG(0) = c->r[5] ^ 0x3FF00000u;
    *W(sp + 16) = c->r[6];
    ARG(0) = c->r[16] | ARG(0);
    *W(sp + 20) = ARG(0);                   /* x normalised to [sqrt(2)/2, sqrt(2)) */
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 20);
    c->r[7] = *W(sp + 20);
    c->r[18] += ARG(0);                     /* k */
    c->r[6] = *W(sp + 16);
    c->r[9] = *W(LK(K_ONE) + 4);
    c->r[8] = *W(LK(K_ONE));
    dcall(c, DSUB, 0x089F84C8u, c->r[6], c->r[7], c->r[8], c->r[9]);   /* f = x - 1 */
    ARG(0) = (c->r[16] + 2) & c->r[17];
    c->r[21] = c->r[3];
    ARG(0) = (int32_t)ARG(0) < 3;
    c->r[20] = c->r[2];
    if (ARG(0) != 0) {
        /* |f| < 2^-20 */
        c->r[17] = *W(LK(K_ZERO) + 4);
        c->r[16] = *W(LK(K_ZERO));
        dcall(c, f_089FB8CC, 0x089F8544u, c->r[20], c->r[21], c->r[16], c->r[17]);
        if (c->r[2] == 0) {
            /* f == 0: k * ln2 (0 for k 0) */
            if (c->r[18] == 0) {
                c->r[3] = c->r[17];
                c->r[2] = c->r[16];
                log_out(c);
                return;
            }
            ARG(0) = c->r[18]; c->r[31] = 0x089F855Cu; f_089FB928(c);
            c->r[17] = c->r[3];
            c->r[16] = c->r[2];
            dcall_k(c, DMUL, 0x089F857Cu, c->r[16], c->r[17], K_LN2HI);
            c->r[19] = c->r[3];
            c->r[18] = c->r[2];
            dcall_k(c, DMUL, 0x089F859Cu, c->r[16], c->r[17], K_LN2LO);
            dcall(c, DADD, 0x089F85B0u, c->r[18], c->r[19], c->r[2], c->r[3]);
            log_out(c);
            return;
        }
        /* R = f * f * (0.5 - f / 3) */
        c->r[5] = c->r[21];
        dcall(c, DMUL, 0x089F8624u, c->r[20], c->r[21], c->r[20], c->r[21]);
        c->r[17] = c->r[3];
        c->r[16] = c->r[2];
        dcall_k(c, DMUL, 0x089F8644u, c->r[20], c->r[21], K_THIRD);
        dcall(c, DSUB, 0x089F865Cu, *W(LK(K_HALF)), *W(LK(K_HALF) + 4), c->r[2], c->r[3]);
        dcall(c, DMUL, 0x089F8670u, c->r[16], c->r[17], c->r[2], c->r[3]);
        c->r[17] = c->r[3];
        c->r[16] = c->r[2];
        if (c->r[18] == 0) {
            dcall(c, DSUB, 0x089F8690u, c->r[20], c->r[21], c->r[16], c->r[17]);   /* f - R */
            log_out(c);
            return;
        }
        /* dk * ln2_hi - ((R - dk * ln2_lo) - f) */
        ARG(0) = c->r[18]; c->r[31] = 0x089F86C8u; f_089FB928(c);
        c->r[19] = c->r[3];
        c->r[18] = c->r[2];
        dcall_k(c, DMUL, 0x089F86E8u, c->r[18], c->r[19], K_LN2HI);
        c->r[23] = c->r[3];
        c->r[22] = c->r[2];
        dcall_k(c, DMUL, 0x089F8708u, c->r[18], c->r[19], K_LN2LO);
        dcall(c, DSUB, 0x089F871Cu, c->r[16], c->r[17], c->r[2], c->r[3]);
        dcall(c, DSUB, 0x089F8730u, c->r[2], c->r[3], c->r[20], c->r[21]);
        dcall(c, DSUB, 0x089F8744u, c->r[22], c->r[23], c->r[2], c->r[3]);
        log_out(c);
        return;
    }
    /* s = f / (2 + f), z = s * s, w = z * z */
    ARG(0) = 0x08AE0000u;
    c->r[19] = c->r[16];                    /* i = hx & 0xfffff */
    dcall_k(c, DADD, 0x089F878Cu, c->r[20], c->r[21], K_TWO);
    *W(sp + 52) = c->r[21];
    *W(sp + 48) = c->r[20];
    dcall(c, DDIV, 0x089F87A8u, c->r[20], c->r[21], c->r[2], c->r[3]);
    c->r[17] = c->r[3];
    c->r[16] = c->r[2];
    ARG(0) = c->r[18]; c->r[31] = 0x089F87B8u; f_089FB928(c);   /* dk */
    *W(sp + 44) = c->r[17];
    *W(sp + 40) = c->r[16];
    *W(sp + 36) = c->r[3];
    *W(sp + 32) = c->r[2];
    dcall(c, DMUL, 0x089F87DCu, c->r[16], c->r[17], c->r[16], c->r[17]);
    c->r[23] = c->r[3];
    c->r[22] = c->r[2];
    c->r[30] = c->r[19] - 0x6147A;
    dcall(c, DMUL, 0x089F8804u, c->r[22], c->r[23], c->r[22], c->r[23]);
    ARG(0) = 0x6B851;
    c->r[19] = 0x6B851 - c->r[19];
    c->r[17] = c->r[3];
    c->r[16] = c->r[2];
    /* t1 = w * (Lg2 + w * (Lg4 + w * Lg6)) */
    dcall_k(c, DMUL, 0x089F8830u, c->r[16], c->r[17], K_LG6);
    dcall_k(c, DADD, 0x089F8848u, c->r[2], c->r[3], K_LG4);
    dcall(c, DMUL, 0x089F885Cu, c->r[16], c->r[17], c->r[2], c->r[3]);
    dcall_k(c, DADD, 0x089F8874u, c->r[2], c->r[3], K_LG2);
    dcall(c, DMUL, 0x089F8888u, c->r[16], c->r[17], c->r[2], c->r[3]);
    c->r[21] = c->r[3];
    c->r[20] = c->r[2];
    /* t2 = z * (Lg1 + w * (Lg3 + w * (Lg5 + w * Lg7))) */
    dcall_k(c, DMUL, 0x089F88A8u, c->r[16], c->r[17], K_LG7);
    dcall_k(c, DADD, 0x089F88C0u, c->r[2], c->r[3], K_LG5);
    dcall(c, DMUL, 0x089F88D4u, c->r[16], c->r[17], c->r[2], c->r[3]);
    dcall_k(c, DADD, 0x089F88ECu, c->r[2], c->r[3], K_LG3);
    dcall(c, DMUL, 0x089F8900u, c->r[16], c->r[17], c->r[2], c->r[3]);
    dcall_k(c, DADD, 0x089F8918u, c->r[2], c->r[3], K_LG1);
    dcall(c, DMUL, 0x089F892Cu, c->r[22], c->r[23], c->r[2], c->r[3]);
    c->r[19] = c->r[30] | c->r[19];         /* i */
    dcall(c, DADD, 0x089F8944u, c->r[20], c->r[21], c->r[2], c->r[3]);   /* R = t2 + t1 */
    c->r[5] = c->r[3];
    ARG(0) = c->r[2];
    *W(sp + 28) = c->r[5];
    *W(sp + 24) = ARG(0);
    c->r[17] = *W(sp + 44);
    c->r[16] = *W(sp + 40);
    c->r[21] = *W(sp + 52);
    c->r[20] = *W(sp + 48);
    if ((int32_t)c->r[19] > 0) {
        /* hfsq = 0.5 * f * f */
        c->r[30] = c->r[18];
        dcall_k(c, DMUL, 0x089F8984u, c->r[20], c->r[21], K_HALF);
        dcall(c, DMUL, 0x089F8998u, c->r[2], c->r[3], c->r[20], c->r[21]);
        c->r[19] = c->r[3];
        c->r[18] = c->r[2];
        dcall(c, DADD, 0x089F89B4u, *W(sp + 24), *W(sp + 28), c->r[18], c->r[19]);
        dcall(c, DMUL, 0x089F89C8u, c->r[16], c->r[17], c->r[2], c->r[3]);   /* s * (hfsq + R) */
        c->r[23] = c->r[3];
        c->r[22] = c->r[2];
        if (c->r[30] == 0) {
            /* f - (hfsq - s * (hfsq + R)) */
            dcall(c, DSUB, 0x089F89E8u, c->r[18], c->r[19], c->r[22], c->r[23]);
            dcall(c, DSUB, 0x089F89FCu, c->r[20], c->r[21], c->r[2], c->r[3]);
            log_out(c);
            return;
        }
        /* dk * ln2_hi - ((hfsq - (s * (hfsq + R) + dk * ln2_lo)) - f) */
        *W(sp + 52) = c->r[21];
        *W(sp + 48) = c->r[20];
        c->r[17] = *W(sp + 36);
        c->r[16] = *W(sp + 32);
        dcall_k(c, DMUL, 0x089F8A2Cu, c->r[16], c->r[17], K_LN2HI);
        c->r[21] = c->r[3];
        c->r[20] = c->r[2];
        dcall_k(c, DMUL, 0x089F8A4Cu, c->r[16], c->r[17], K_LN2LO);
        dcall(c, DADD, 0x089F8A60u, c->r[22], c->r[23], c->r[2], c->r[3]);
        dcall(c, DSUB, 0x089F8A74u, c->r[18], c->r[19], c->r[2], c->r[3]);
        dcall(c, DSUB, 0x089F8A88u, c->r[2], c->r[3], *W(sp + 48), *W(sp + 52));
        dcall(c, DSUB, 0x089F8A9Cu, c->r[20], c->r[21], c->r[2], c->r[3]);
        log_out(c);
        return;
    }
    /* s * (f - R) */
    c->r[22] = c->r[18];
    dcall(c, DSUB, 0x089F8AE4u, c->r[20], c->r[21], ARG(0), c->r[5]);
    dcall(c, DMUL, 0x089F8AF8u, c->r[16], c->r[17], c->r[2], c->r[3]);
    c->r[19] = c->r[3];
    c->r[18] = c->r[2];
    if (c->r[22] == 0) {
        dcall(c, DSUB, 0x089F8B18u, c->r[20], c->r[21], c->r[18], c->r[19]);   /* f - s * (f - R) */
        log_out(c);
        return;
    }
    /* dk * ln2_hi - ((s * (f - R) - dk * ln2_lo) - f) */
    c->r[17] = *W(sp + 36);
    c->r[16] = *W(sp + 32);
    dcall_k(c, DMUL, 0x089F8B40u, c->r[16], c->r[17], K_LN2HI);
    c->r[23] = c->r[3];
    c->r[22] = c->r[2];
    dcall_k(c, DMUL, 0x089F8B60u, c->r[16], c->r[17], K_LN2LO);
    dcall(c, DSUB, 0x089F8B74u, c->r[18], c->r[19], c->r[2], c->r[3]);
    dcall(c, DSUB, 0x089F8B88u, c->r[2], c->r[3], c->r[20], c->r[21]);
    dcall(c, DSUB, 0x089F8B9Cu, c->r[22], c->r[23], c->r[2], c->r[3]);
    log_out(c);
}
#undef DADD
#undef DSUB
#undef DMUL
#undef DDIV
#undef LK
