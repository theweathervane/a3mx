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
void f_089FB330(Cpu *c); void f_089FB6A8(Cpu *c);

/* The C library's fmod (fdlibm's __ieee754_fmod) on doubles held as word pairs, kept to the
 * original's registers since its callers and the four places the original branches in read
 * them: t5:t2 the |x| words (hx, lx), t6:t3 |y| (hy, ly), t4 x's sign, a2 / a1 the exponents
 * ix / iy, a0 0x00100000. Zero[] is at 0x08AD8A28 (+0 and -0). A 0x30 frame keeping ra. */
enum { FM_START, FM_IX_LOOP, FM_IX_NORMAL, FM_IY_LOOP, FM_IY_NORMAL };

/* the signed zero of x's sign, from the Zero table, and out */
static void fmod_zero(Cpu *c) {
    ARG(0) = (c->r[12] >> 31) << 3;
    c->r[5] = 0x08AD8A28u;
    ARG(0) += c->r[5];
    c->r[3] = *W(ARG(0) + 4);
    c->r[2] = *W(ARG(0));
}

static void fmod_run(Cpu *c, int entry) {
    switch (entry) {
    case FM_IX_LOOP:   c->r[5] = c->r[13] << 11; goto ix_subnormal_hi;
    case FM_IX_NORMAL: c->r[6] = (uint32_t)((int32_t)c->r[13] >> 20); goto ix_normal;
    case FM_IY_LOOP:   c->r[7] = c->r[14] << 11; goto iy_subnormal_hi;
    case FM_IY_NORMAL: c->r[5] = (uint32_t)((int32_t)c->r[14] >> 20); goto iy_normal;
    default: break;
    }
    c->r[29] -= 0x30;
    *W(c->r[29] + 4) = c->r[5];
    *W(c->r[29]) = ARG(0);
    c->r[13] = *W(c->r[29] + 4);
    *W(c->r[29] + 12) = c->r[7];
    *W(c->r[29] + 8) = c->r[6];
    c->r[10] = *W(c->r[29]);
    c->r[14] = *W(c->r[29] + 12);
    c->r[8] = 0x7FFFFFFFu;
    c->r[11] = *W(c->r[29] + 8);
    c->r[12] = c->r[13] & 0x80000000u;        /* sx */
    c->r[14] &= c->r[8];                      /* hy = |hy| */
    c->r[13] ^= c->r[12];                     /* hx = |hx| */
    c->r[3] = c->r[5];
    c->r[15] = c->r[14] | c->r[11];
    c->r[9] = c->r[7];
    c->r[2] = ARG(0);
    *W(c->r[29] + 32) = c->r[31];
    c->r[8] = c->r[6];
    /* y 0, x not finite, or y NaN: (x * y) / (x * y) */
    if (c->r[15] == 0) goto invalid;
    ARG(0) = (int32_t)c->r[13] < 0x7FF00000;
    {
        int bad = ARG(0) == 0;
        ARG(0) = 0 - c->r[11];
        if (bad) goto invalid;
    }
    ARG(0) = ((c->r[11] | ARG(0)) >> 31) | c->r[14];
    c->r[5] = 0x7FF00000u;
    ARG(0) = c->r[5] < ARG(0);
    {
        int bad = ARG(0) != 0;
        ARG(0) = (int32_t)c->r[14] < (int32_t)c->r[13];
        if (bad) goto invalid;
    }
    /* |x| <= |y| */
    {
        int bigger = ARG(0) != 0;
        ARG(0) = (int32_t)c->r[13] < (int32_t)c->r[14];
        if (bigger) { ARG(0) = 0x100000; goto ix_test; }
    }
    {
        int smaller = ARG(0) != 0;
        ARG(0) = c->r[10] < c->r[11];
        if (smaller || ARG(0) != 0) goto out;      /* |x| < |y|: x */
    }
    {
        int same = c->r[10] == c->r[11];
        ARG(0) = c->r[12] >> 31;
        if (same) { fmod_zero(c); goto out; }      /* |x| == |y| */
    }
    ARG(0) = 0x100000;
ix_test:
    /* ix = ilogb(x) */
    c->r[5] = (int32_t)c->r[13] < (int32_t)ARG(0);
    if (c->r[5] == 0) { c->r[6] = (uint32_t)((int32_t)c->r[13] >> 20); goto ix_normal; }
    {
        int hi = c->r[13] != 0;
        c->r[5] = c->r[13] << 11;
        if (hi) goto ix_subnormal_hi;
    }
    c->r[5] = c->r[10];
    {
        int none = (int32_t)c->r[5] <= 0;
        c->r[6] = 0xFFFFFBEDu;                     /* -1043 */
        if (none) goto ix_done;
    }
    do {
        c->r[5] <<= 1;
        c->r[6] -= 1;
    } while ((int32_t)c->r[5] > 0);
    c->r[5] = (int32_t)c->r[14] < (int32_t)ARG(0);
    goto iy_test;
ix_subnormal_hi:
    {
        int none = (int32_t)c->r[5] <= 0;
        c->r[6] = 0xFFFFFC02u;                     /* -1022 */
        if (none) goto ix_done;
    }
    do {
        c->r[5] <<= 1;
        c->r[6] -= 1;
    } while ((int32_t)c->r[5] > 0);
    c->r[5] = (int32_t)c->r[14] < (int32_t)ARG(0);
    goto iy_test;
ix_normal:
    c->r[6] += 0xFFFFFC01u;                        /* - 1023 */
ix_done:
    c->r[5] = (int32_t)c->r[14] < (int32_t)ARG(0);
iy_test:
    /* iy = ilogb(y) */
    {
        int normal = c->r[5] == 0;
        c->r[5] = (uint32_t)((int32_t)c->r[14] >> 20);
        if (normal) goto iy_normal;
    }
    {
        int hi = c->r[14] != 0;
        c->r[7] = c->r[14] << 11;
        if (hi) goto iy_subnormal_hi;
    }
    c->r[7] = c->r[11];
    {
        int none = (int32_t)c->r[7] <= 0;
        c->r[5] = 0xFFFFFBEDu;
        if (none) goto iy_done;
    }
    do {
        c->r[7] <<= 1;
        c->r[5] -= 1;
    } while ((int32_t)c->r[7] > 0);
    c->r[8] = (int32_t)c->r[6] < -1022;
    goto align;
iy_subnormal_hi:
    {
        int none = (int32_t)c->r[7] <= 0;
        c->r[5] = 0xFFFFFC02u;
        if (none) goto iy_done;
    }
    do {
        c->r[7] <<= 1;
        c->r[5] -= 1;
    } while ((int32_t)c->r[7] > 0);
    c->r[8] = (int32_t)c->r[6] < -1022;
    goto align;
iy_normal:
    c->r[5] += 0xFFFFFC01u;
iy_done:
    c->r[8] = (int32_t)c->r[6] < -1022;
align:
    /* x's and y's significands to fixed point (the hidden bit set, or shifted up) */
    {
        int sub = c->r[8] != 0;
        c->r[7] = (int32_t)c->r[5] < -1022;
        if (!sub) {
            c->r[8] = 0x000FFFFFu;
            c->r[13] = (c->r[13] & c->r[8]) | ARG(0);
        } else {
            c->r[8] = 0xFFFFFC02u - c->r[6];
            c->r[9] = (int32_t)c->r[8] < 32;
            int big = c->r[9] == 0;
            c->r[9] = 0x20;
            if (!big) {
                c->r[9] -= c->r[8];
                c->r[13] <<= c->r[8] & 31;
                c->r[9] = c->r[10] >> (c->r[9] & 31);
                c->r[13] |= c->r[9];
                c->r[10] <<= c->r[8] & 31;
            } else {
                c->r[13] = c->r[8] - 32;
                c->r[13] = c->r[10] << (c->r[13] & 31);
                c->r[10] = 0;
            }
        }
    }
    {
        int sub = c->r[7] != 0;
        c->r[8] = 0xFFFFFC02u;
        if (!sub) {
            c->r[8] = 0x000FFFFFu;
            c->r[14] = (c->r[14] & c->r[8]) | ARG(0);
            c->r[8] = c->r[10] < c->r[11];
            c->r[9] = c->r[13] - c->r[14];
            c->r[2] = c->r[10] - c->r[11];
        } else {
            c->r[8] -= c->r[5];
            c->r[9] = (int32_t)c->r[8] < 32;
            int big = c->r[9] == 0;
            c->r[9] = 0x20;
            if (!big) {
                c->r[9] -= c->r[8];
                c->r[14] <<= c->r[8] & 31;
                c->r[9] = c->r[11] >> (c->r[9] & 31);
                c->r[14] |= c->r[9];
                c->r[11] <<= c->r[8] & 31;
                c->r[8] = c->r[10] < c->r[11];
                c->r[9] = c->r[13] - c->r[14];
                c->r[2] = c->r[10] - c->r[11];
            } else {
                c->r[14] = c->r[8] - 32;
                c->r[14] = c->r[11] << (c->r[14] & 31);
                c->r[11] = 0;
                c->r[8] = 0;
                c->r[9] = c->r[13] - c->r[14];
                c->r[2] = c->r[10];
            }
        }
    }
    /* fixed point fmod: n = ix - iy subtract-and-shift steps (t1:v0 the difference, t0 its
       borrow) */
    c->r[3] = c->r[6] - c->r[5];
    {
        int none = c->r[3] == 0;
        c->r[6] = c->r[3] - 1;
        if (none) goto last;
    }
    for (;;) {
        c->r[3] = c->r[8];
        c->r[8] = c->r[9];
        if (c->r[3] != 0) c->r[8] = c->r[9] - 1;
        {
            int pos = (int32_t)c->r[8] >= 0;
            c->r[9] = c->r[8] | c->r[2];
            if (!pos) {
                /* hz < 0: hx = hx + hx + (lx >> 31); lx += lx */
                c->r[13] += c->r[13];
                c->r[8] = c->r[10] >> 31;
                c->r[13] += c->r[8];
                c->r[10] += c->r[10];
            } else {
                int zero = c->r[9] == 0;
                c->r[13] = c->r[8] + c->r[8];
                if (zero) { fmod_zero(c); goto out; }   /* exact: a signed zero */
                c->r[8] = c->r[2] >> 31;
                c->r[13] += c->r[8];
                c->r[10] = c->r[2] + c->r[2];
            }
        }
        c->r[8] = c->r[10] < c->r[11];
        c->r[3] = c->r[6] - 1;
        c->r[9] = c->r[13] - c->r[14];
        c->r[2] = c->r[10] - c->r[11];
        c->r[15] = c->r[6];
        c->r[6] = c->r[3];
        if (c->r[15] == 0) break;
    }
last:
    c->r[6] = c->r[9];
    if (c->r[8] != 0) c->r[6] = c->r[9] - 1;
    if ((int32_t)c->r[6] < 0) c->r[6] = c->r[13] | c->r[10];
    else {
        c->r[13] = c->r[6];
        c->r[10] = c->r[2];
        c->r[6] = c->r[13] | c->r[10];
    }
    {
        int zero = c->r[6] == 0;
        c->r[6] = (int32_t)c->r[13] < (int32_t)ARG(0);
        if (zero) { fmod_zero(c); goto out; }
    }
    if (c->r[6] != 0) {
        /* normalise: shift up until the hidden bit, iy down with it */
        c->r[13] += c->r[13];
        for (;;) {
            c->r[6] = c->r[10] >> 31;
            c->r[13] += c->r[6];
            c->r[10] += c->r[10];
            c->r[6] = (int32_t)c->r[13] < (int32_t)ARG(0);
            c->r[5] -= 1;
            if (c->r[6] == 0) break;
            c->r[13] += c->r[13];
        }
        c->r[7] = (int32_t)c->r[5] < -1022;
    }
    if (c->r[7] == 0) {
        /* a normal result */
        c->r[5] += 0x3FF;
        ARG(0) = c->r[13] - ARG(0);
        c->r[5] <<= 20;
        ARG(0) = (ARG(0) | c->r[5]) | c->r[12];
        *W(c->r[29] + 20) = ARG(0);
        *W(c->r[29] + 16) = c->r[10];
        c->r[3] = *W(c->r[29] + 20);
        c->r[2] = *W(c->r[29] + 16);
        goto out;
    }
    /* a subnormal result: shifted down by -1022 - iy */
    ARG(0) = 0xFFFFFC02u;
    c->r[5] = ARG(0) - c->r[5];
    ARG(0) = (int32_t)c->r[5] < 21;
    {
        int far = ARG(0) == 0;
        ARG(0) = (int32_t)c->r[5] < 32;
        if (!far) {
            ARG(0) = 0x20 - c->r[5];
            ARG(0) = c->r[13] << (ARG(0) & 31);
            c->r[10] >>= c->r[5] & 31;
            c->r[13] = (uint32_t)((int32_t)c->r[13] >> (c->r[5] & 31));
            c->r[10] |= ARG(0);
            c->r[13] |= c->r[12];
        } else if (ARG(0) != 0) {
            ARG(0) = 0x20 - c->r[5];
            ARG(0) = c->r[13] << (ARG(0) & 31);
            c->r[10] >>= c->r[5] & 31;
            c->r[10] = ARG(0) | c->r[10];
            c->r[13] = c->r[12];
        } else {
            ARG(0) = 0x20;
            c->r[10] = c->r[5] - 32;
            c->r[10] = (uint32_t)((int32_t)c->r[13] >> (c->r[10] & 31));
            c->r[13] = c->r[12];
        }
    }
    *W(c->r[29] + 28) = c->r[13];
    *W(c->r[29] + 24) = c->r[10];
    c->r[3] = *W(c->r[29] + 28);
    c->r[2] = *W(c->r[29] + 24);
    goto out;
invalid:
    c->r[5] = c->r[3]; c->r[7] = c->r[9]; ARG(0) = c->r[2]; c->r[6] = c->r[8];
    c->r[31] = 0x089F7F44u; f_089FB330(c);                 /* x * y */
    c->r[5] = c->r[3]; c->r[7] = c->r[3]; ARG(0) = c->r[2]; c->r[6] = c->r[2];
    c->r[31] = 0x089F7F58u; f_089FB6A8(c);                 /* / itself */
out:
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}
SFA_FUNC(089F7E9C, lib_fmod) { fmod_run(c, FM_START); }
/* Where the original branches into the ilogb loops. */
SFA_FUNC(089F7FE4, lib_fmod_at_ix_loop) { fmod_run(c, FM_IX_LOOP); }
SFA_FUNC(089F8004, lib_fmod_at_ix_normal) { fmod_run(c, FM_IX_NORMAL); }
SFA_FUNC(089F8040, lib_fmod_at_iy_loop) { fmod_run(c, FM_IY_LOOP); }
SFA_FUNC(089F8060, lib_fmod_at_iy_normal) { fmod_run(c, FM_IY_NORMAL); }
