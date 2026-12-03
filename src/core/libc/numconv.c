/* Number <-> text helpers from the game's C library, used by its printf-style formatting
 * (0x089F370C formats floats with them).
 */
#include "../decomp.h"
#include "../frames.h"

#define DIGIT_CHARS 0x08AD84E0u   /* "0123456789abcdef..." in .data */

/* Reverses a string in place; returns it. */
static gaddr reverse_string(gaddr s) {
    COVERAGE(089F3604);
    int8_t *p = guest_ptr(s);
    int32_t len = 0;
    while (p[len] != 0) len++;
    for (int32_t i = 0, j = len - 1; i < j; i++, j--) {
        int8_t t = p[i]; p[i] = p[j]; p[j] = t;
    }
    return s;
}

/* Allegrex divide-unsigned semantics (no trap; x / 0 gives all ones, remainder x). */
static uint32_t udiv(uint32_t x, uint32_t d) { return d ? x / d : 0xFFFFFFFFu; }
static uint32_t umod(uint32_t x, uint32_t d) { return d ? x % d : x; }

/* Writes value in base (2..16) to buf; returns buf.
 * Quirks kept: only base 10 negates a negative value, but a '-' is added for any negative value,
 * so in other bases it is the two's complement digits with a minus sign. */
static gaddr int_to_string(int32_t value, gaddr buf, uint32_t base) {
    int negative = value < 0;
    uint32_t v = (negative && base == 10) ? (uint32_t)-(int64_t)value : (uint32_t)value;
    const int8_t *digits = guest_ptr(DIGIT_CHARS);
    int8_t *out = guest_ptr(buf);
    uint32_t n = 0;
    do {
        out[n++] = digits[umod(v, base)];
        v = udiv(v, base);
    } while (v != 0);
    if (negative) out[n++] = '-';
    out[n] = 0;
    return reverse_string(buf);
}

/* Rounds a string of decimal digits up at its last digit, carrying left: "1299" + "5"-or-more at the
 * end becomes "1300". Returns 0 when the carry runs off the front (all nines), 1 otherwise.
 * Quirks kept: the carry stops at index 0 without looking further, and for len == 1 the carry lands
 * on buf[-1] (the caller's sign or padding byte), as on the PSP. */
static int32_t round_digits(gaddr buf, int32_t len) {
    int8_t *d = guest_ptr(buf);
    if (len <= 0) return 1;
    int32_t i = len - 1;
    if (d[i] < '5') return 1;
    int32_t j;
    for (;;) {
        d[i] = '0';
        j = i - 1;
        if (j <= 0 || d[j] != '9') break;
        i = j;
    }
    if (d[j] == '9') return 0;
    d[j] = (int8_t)(d[j] + 1);
    return 1;
}

/* char *strrev(char *s) */
SFA_FUNC(089F3604, game_strrev) { RETURN(reverse_string(ARG(0))); }

/* char *itoa(int value, char *buf, int base) */
SFA_FUNC(089F3670, game_itoa) { RETURN(int_to_string((int32_t)ARG(0), ARG(1), ARG(2))); }

/* int round_digits(char *digits, int len): used by the float formatter */
SFA_FUNC(089F35A0, game_round_digits) { RETURN(round_digits(ARG(0), (int32_t)ARG(1))); }

#include "../guest_mem.h"

void f_088047B4(Cpu *c);

/* (fd, src, n, flush): a buffered write. With flush 1 the 128-byte buffer at 0x08E757D8 goes
 * out by 0x088047B4 (its count 0x08AD8530) and starts over; else the n bytes are copied in, the
 * buffer going out whenever it fills, and the count copied (0 when a write fails) is returned.
 * A 0x30 frame keeping s0..s6. */
SFA_FUNC(089F3E94, buffered_write) {
    gaddr sp = frame_alloc(c, 0x30);
    *W(sp + 20) = get_s(c, 1);
    *W(sp + 24) = get_s(c, 2);
    set_reg(c, R_T0, 1);
    uint32_t fd = ARG(0), src = ARG(1), n = ARG(2);
    set_s(c, 2, fd); set_s(c, 1, src);
    *W(sp + 16) = get_s(c, 0);
    *W(sp + 28) = get_s(c, 3);
    *W(sp + 32) = get_s(c, 4);
    *W(sp + 36) = get_s(c, 5);
    *W(sp + 40) = get_s(c, 6);
    *W(sp + 44) = return_address(c);
    set_s(c, 0, n);
    const uint32_t buf = 0x08E757D8u, count = 0x08AD8530u, pos = 0x08AD8534u;
    if (ARG(3) == 1) {
        set_s(c, 0, 0x08AE0000u);
        set_s(c, 1, buf);
        ARG(0) = fd; ARG(1) = buf; ARG(2) = *W(count);
        call(c, f_088047B4, 0x089F3F08u);
        *W(count) = 0;
        ARG(0) = 0x08AE0000u;
        *W(pos) = buf;
    } else {
        set_s(c, 3, 0);
        set_s(c, 6, 0x08E70000u);
        if (n != 0) {
            set_s(c, 6, buf);
            set_s(c, 4, set_s(c, 5, 0x08AE0000u));
            do {
                *B(*W(pos)) = (uint8_t)S8(src + get_s(c, 3));
                *W(pos) += 1;
                uint32_t k = *W(count) + 1;
                ARG(0) = k;
                ARG(1) = (int32_t)k < 128;
                *W(count) = k;
                if (ARG(1) == 0) {
                    ARG(0) = fd; ARG(1) = buf; ARG(2) = k;
                    call(c, f_088047B4, 0x089F3F7Cu);
                    *W(pos) = buf;
                    *W(count) = 0;
                    if (RESULT == 0) { RETURN(0); goto out; }
                }
                set_s(c, 3, get_s(c, 3) + 1);
                ARG(0) = src + get_s(c, 3);
            } while (get_s(c, 3) < n);
        } else ARG(0) = 0;
        RETURN(get_s(c, 3));
    }
out:
    set_s(c, 0, *W(sp + 16));
    set_s(c, 1, *W(sp + 20));
    set_s(c, 2, *W(sp + 24));
    set_s(c, 3, *W(sp + 28));
    set_s(c, 4, *W(sp + 32));
    set_s(c, 5, *W(sp + 36));
    set_s(c, 6, *W(sp + 40));
    set_return_address(c, *W(sp + 44));
    frame_free(c, 0x30);
}


void f_089F3E94(Cpu *c);

/* (h): flushes nothing: the buffered write of handle h's +14 with no bytes (mode 2). */
SFA_FUNC(089F3E6C, buffered_write_none) {
    frame_ra_in(c);
    ARG(0) = (uint32_t)S16(ARG(0) + 14);
    ARG(1) = 0; ARG(2) = 0; ARG(3) = 2;
    call(c, f_089F3E94, 0x089F3E88u);
    frame_out(c);
}



#define CK(off) (0x08AE0000u - (off))
#define C_ZERO  31480u
#define C_ONE   31472u
#define C_TEN   31464u
#define C_K5    31456u   /* multiplied by ten for the rounding limit */
#define C_HALF  31448u
#define CVT_BUF 0x08E75734u   /* the conversion's own buffer */
#define FSUB f_089FB2BC
#define FMUL f_089FB330
#define FDIV f_089FB6A8
#define FCMP f_089FB8CC
#define FTOI f_089FBA04
#define ITOF f_089FB928

void f_089F34D8(Cpu *c);
void f_089F35A0(Cpu *c);
void f_089F3670(Cpu *c);
void f_089F7C44(Cpu *c);
void f_089F7E9C(Cpu *c);
void f_089FB2BC(Cpu *c);
void f_089FB330(Cpu *c);
void f_089FB6A8(Cpu *c);
void f_089FB8CC(Cpu *c);
void f_089FB928(Cpu *c);
void f_089FBA04(Cpu *c);
void f_089FBAD8(Cpu *c);

/* A soft-float call on two word-pair doubles (a0:a1, a2:a3), the result in v0:v1. */
static void fcall(Cpu *c, void (*fn)(Cpu *), uint32_t back, uint32_t alo, uint32_t ahi,
                  uint32_t blo, uint32_t bhi) {
    ARG(0) = alo; ARG(1) = ahi; ARG(2) = blo; ARG(3) = bhi;
    c->r[31] = back; fn(c);
}

static void fcall_k(Cpu *c, void (*fn)(Cpu *), uint32_t back, uint32_t alo, uint32_t ahi, uint32_t off) {
    fcall(c, fn, back, alo, ahi, *W(CK(off)), *W(CK(off) + 4));
}

/* (x as a0:a1, precision a2, format a3 ('e' / 'f' / 'g'..), t0 the '#' flag, t1 where a '-'
 * goes, 0 for the buffer): the printf double conversion into 0x08E75734, returning its start.
 * Infinities and NaNs as text (0x08A02938 / 0x08A02940 / 0x08A02944). Else the sign, the
 * integer part's digits (by fmod 10, at most 163) reversed into place, the exponent of a pure
 * fraction (scaled by ten while under one, down to -1020), then the fraction's digits to the
 * precision while they are not within the shrinking error of 0 or 1, rounded at the last
 * (0x089F35A0, a carry making a leading 1), the point, trailing zeroes taken off for '#' off,
 * and for an exponent format its sign and digits (0x089F3670). A 0x80 frame keeping s0..s7,
 * fp and ra. */
SFA_FUNC(089F370C, lib_cvt_double) {
    gaddr sp = frame_alloc(c, 0x80);
    *W(sp + 20) = ARG(1);
    *W(sp + 104) = get_s(c, 6);
    *W(sp + 16) = ARG(0);
    set_s(c, 6, (uint32_t)(int32_t)(int8_t)ARG(3));   /* the format */
    set_reg(c, R_T2, get_reg(c, R_T0));
    ARG(3) = *W(sp + 20);
    set_reg(c, R_T0, 0x000FFFFFu);
    set_reg(c, R_T3, ARG(3) >> 20);
    ARG(3) &= get_reg(c, R_T0);
    *W(sp + 80) = get_s(c, 0);
    set_reg(c, R_T4, ARG(2));
    set_reg(c, R_T0, get_reg(c, R_T3) & 0x800);
    set_s(c, 0, 0x08E70000u);
    *W(sp + 84) = get_s(c, 1);
    *W(sp + 88) = get_s(c, 2);
    *W(sp + 92) = get_s(c, 3);
    *W(sp + 100) = get_s(c, 5);
    ARG(2) = *W(sp + 16);
    set_reg(c, R_T3, get_reg(c, R_T3) & (0x7FF));
    RETURN(0x7FF);
    set_s(c, 3, ARG(1));
    set_s(c, 1, get_reg(c, R_T1));
    set_s(c, 2, ARG(0));
    set_s(c, 5, CVT_BUF);
    *W(sp + 96) = get_s(c, 4);
    *W(sp + 108) = get_s(c, 7);
    *W(sp + 112) = get_reg(c, R_S8);
    *W(sp + 116) = return_address(c);
    *W(sp + 60) = get_reg(c, R_T2);
    if (get_reg(c, R_T3) == RESULT) {
        /* inf or NaN */
        ARG(0) = ARG(3) | ARG(2);
        ARG(1) = 0x08A00000u;
        *W(sp + 48) = get_s(c, 5);
        uint32_t text, back;
        if (ARG(0) != 0) { text = 0x08A02944u; back = 0x089F37E8u; }
        else if (get_reg(c, R_T0) == 0) { text = 0x08A02940u; back = 0x089F37D0u; }
        else { text = 0x08A02938u; back = 0x089F37B8u; }
        ARG(0) = get_s(c, 5); ARG(1) = text;
        call(c, f_089F34D8, back);
        goto out;
    }
    *W(sp + 56) = get_reg(c, R_T4);
    set_s(c, 4, get_reg(c, R_T4));
    set_s(c, 7, 0);
    fcall_k(c, FCMP, 0x089F3814u, get_s(c, 2), get_s(c, 3), C_ZERO);
    *W(sp + 48) = get_s(c, 5);
    if ((int32_t)RESULT >= 0) {
        *W(sp + 36) = get_s(c, 5);
    } else {
        /* negative: the sign, then |x| */
        ARG(0) = 0x2D;
        if (get_s(c, 1) == 0) {
            ARG(1) = get_s(c, 5) + 1;
            *B(get_s(c, 0) + 22324) = '-';
            *W(sp + 36) = ARG(1);
        } else {
            *B(get_s(c, 1)) = '-';
            *W(sp + 36) = get_s(c, 5);
        }
        *W(sp + 48) = get_s(c, 5);
        ARG(0) = get_s(c, 2); ARG(1) = get_s(c, 3);
        call(c, f_089FBAD8, 0x089F384Cu);
        set_s(c, 3, get_reg(c, R_V1));
        set_s(c, 2, RESULT);
    }
    fcall_k(c, FCMP, 0x089F3874u, get_s(c, 2), get_s(c, 3), C_ONE);
    if ((int32_t)RESULT >= 0) {
        /* the integer part's digits, last first */
        ARG(0) = get_s(c, 2); ARG(1) = get_s(c, 3);
        call(c, f_089F7C44, 0x089F3888u);
        set_s(c, 1, get_reg(c, R_V1));
        set_s(c, 0, RESULT);
        fcall(c, FSUB, 0x089F38A4u, get_s(c, 2), get_s(c, 3), get_s(c, 0), get_s(c, 1));
        set_s(c, 3, get_reg(c, R_V1));
        set_s(c, 2, RESULT);
        set_s(c, 5, *W(sp + 36));
        for (;;) {
            ARG(0) = (int32_t)get_s(c, 7) < 163;
            ARG(1) = get_s(c, 7) - 1;
            if (ARG(0) == 0) break;
            *W(sp + 68) = get_s(c, 3);
            *W(sp + 64) = get_s(c, 2);
            set_s(c, 3, *W(CK(C_TEN) + 4));
            set_s(c, 2, *W(CK(C_TEN)));
            fcall(c, f_089F7E9C, 0x089F38E4u, get_s(c, 0), get_s(c, 1), get_s(c, 2), get_s(c, 3));
            ARG(0) = RESULT; ARG(1) = get_reg(c, R_V1);
            set_return_address(c, 0x089F38F0u); FTOI(c);
            ARG(0) = RESULT + 0x30;
            ARG(1) = get_s(c, 5) + get_s(c, 7);
            *B(ARG(1)) = (uint8_t)ARG(0);
            set_s(c, 7, get_s(c, 7) + 1);
            ARG(0) = RESULT; set_return_address(c, 0x089F3908u); ITOF(c);
            fcall(c, FSUB, 0x089F391Cu, get_s(c, 0), get_s(c, 1), RESULT, get_reg(c, R_V1));
            fcall(c, FDIV, 0x089F3930u, RESULT, get_reg(c, R_V1), get_s(c, 2), get_s(c, 3));
            set_s(c, 1, get_reg(c, R_V1));
            set_s(c, 0, RESULT);
            fcall_k(c, FCMP, 0x089F3950u, get_s(c, 0), get_s(c, 1), C_ONE);
            set_s(c, 3, *W(sp + 68));
            set_s(c, 2, *W(sp + 64));
            if ((int32_t)RESULT < 0) { ARG(1) = get_s(c, 7) - 1; break; }
        }
        /* reversed into place */
        ARG(2) = 0;
        ARG(0) = ARG(1);
        ARG(3) = (int32_t)ARG(2) < (int32_t)ARG(0);
        if (ARG(3) != 0) {
            ARG(3) = *W(sp + 36);
            do {
                set_reg(c, R_T0, ARG(2) + ARG(3));
                ARG(3) = ARG(1) + ARG(3);
                set_reg(c, R_T1, (uint32_t)S8(get_reg(c, R_T0)));
                set_reg(c, R_T2, (uint32_t)S8(ARG(3)));
                ARG(1) = ARG(0) - 1;
                *B(get_reg(c, R_T0)) = (uint8_t)get_reg(c, R_T2);
                ARG(2)++;
                *B(ARG(3)) = (uint8_t)get_reg(c, R_T1);
                ARG(0) = ARG(1);
                ARG(3) = (int32_t)ARG(2) < (int32_t)ARG(0);
                if (ARG(3) == 0) break;
                ARG(3) = *W(sp + 36);
            } while (1);
        }
    }
    *W(sp + 40) = get_s(c, 7);
    if (get_s(c, 7) == 0) {
        /* no integer digits */
        ARG(0) = 0x66;
        if (get_s(c, 6) == ARG(0)) {
            ARG(0) = *W(sp + 36) + get_s(c, 7);
            ARG(1) = 0x30;
            set_s(c, 7, get_s(c, 7) + 1);
            *B(ARG(0)) = '0';
        } else {
            fcall_k(c, FCMP, 0x089F39D0u, get_s(c, 2), get_s(c, 3), C_ZERO);
            if (RESULT != 0) {
                /* a fraction: its exponent, scaled by ten while under one */
                set_s(c, 1, *W(CK(C_TEN) + 4));
                set_s(c, 0, *W(CK(C_TEN)));
                fcall(c, FMUL, 0x089F39F8u, get_s(c, 2), get_s(c, 3), get_s(c, 0), get_s(c, 1));
                ARG(1) = get_reg(c, R_V1);
                ARG(0) = RESULT;
                set_s(c, 5, *W(sp + 40));
                for (;;) {
                    set_s(c, 3, ARG(1));
                    set_s(c, 2, ARG(0));
                    fcall_k(c, FCMP, 0x089F3A1Cu, ARG(0), ARG(1), C_ONE);
                    {
                        int done = (int32_t)RESULT >= 0;
                        ARG(0) = get_s(c, 5) - 1;
                        if (done) break;
                    }
                    ARG(0) = (int32_t)get_s(c, 5) < -1020;
                    {
                        int done = ARG(0) != 0;
                        ARG(0) = get_s(c, 5) - 1;
                        if (done) break;
                    }
                    set_s(c, 5, get_s(c, 5) - (1));
                    fcall(c, FMUL, 0x089F3A48u, get_s(c, 2), get_s(c, 3), get_s(c, 0), get_s(c, 1));
                    ARG(1) = get_reg(c, R_V1);
                    ARG(0) = RESULT;
                }
                *W(sp + 40) = ARG(0);
            }
            fcall_k(c, FCMP, 0x089F3A70u, get_s(c, 2), get_s(c, 3), C_ONE);
            if ((int32_t)RESULT >= 0) {
                set_s(c, 4, get_s(c, 4) + (1));
                fcall_k(c, FDIV, 0x089F3A90u, get_s(c, 2), get_s(c, 3), C_TEN);
                set_s(c, 3, get_reg(c, R_V1));
                set_s(c, 2, RESULT);
            }
        }
    }
    /* the digits to the precision (fp, more for 'f' by the exponent) */
    *B(sp + 52) = (uint8_t)get_s(c, 6);
    set_reg(c, R_S8, get_s(c, 4));
    fcall_k(c, FMUL, 0x089F3AD0u, get_s(c, 2), get_s(c, 3), C_TEN);
    ARG(0) = *W(sp + 40);
    *W(sp + 28) = get_reg(c, R_V1);
    *W(sp + 24) = RESULT;
    if ((int32_t)ARG(0) >= 0) {
        ARG(1) = 0x66;
        *B(sp + 52) = (uint8_t)get_s(c, 6);
        if (get_s(c, 6) != ARG(1)) set_reg(c, R_S8, get_s(c, 4) + 1);
        else {
            set_reg(c, R_S8, 1);
            if ((int32_t)ARG(0) > 0) set_reg(c, R_S8, ARG(0));
            set_reg(c, R_S8, get_s(c, 4) + get_reg(c, R_S8));
        }
    }
    *W(sp + 32) = get_reg(c, R_S8);
    ARG(2) = 0x08AE0000u;
    fcall(c, FMUL, 0x089F3B24u, *W(CK(C_K5)), *W(CK(C_K5) + 4), *W(CK(C_TEN)), *W(CK(C_TEN) + 4));
    ARG(0) = get_reg(c, R_S8) + 1;
    set_s(c, 1, get_reg(c, R_V1));
    set_s(c, 0, RESULT);
    set_s(c, 2, (int32_t)get_s(c, 7) < (int32_t)get_reg(c, R_S8));
    *W(sp + 44) = ARG(0);
    for (;;) {
        *W(sp + 72) = get_s(c, 7);
        set_s(c, 5, *W(sp + 28));
        set_s(c, 4, *W(sp + 24));
        *W(sp + 76) = get_s(c, 2);
        ARG(0) = get_s(c, 4); ARG(1) = get_s(c, 5);
        set_return_address(c, 0x089F3B54u); FTOI(c);
        set_s(c, 6, RESULT);
        ARG(0) = get_s(c, 6); set_return_address(c, 0x089F3B60u); ITOF(c);
        fcall(c, FSUB, 0x089F3B74u, get_s(c, 4), get_s(c, 5), RESULT, get_reg(c, R_V1));
        set_s(c, 7, *W(sp + 72));
        ARG(0) = *W(sp + 76);
        set_s(c, 3, get_reg(c, R_V1));
        set_s(c, 5, get_s(c, 1));
        set_s(c, 2, RESULT);
        set_s(c, 4, get_s(c, 0));
        if (ARG(0) == 0) { ARG(0) = 0x08AE0000u; break; }
        fcall(c, FCMP, 0x089F3BA4u, get_s(c, 0), get_s(c, 1), get_s(c, 2), get_s(c, 3));
        ARG(0) = 0x08AE0000u;
        if ((int32_t)RESULT > 0) break;                 /* within the error of 0 */
        fcall(c, FSUB, 0x089F3BC4u, *W(CK(C_ONE)), *W(CK(C_ONE) + 4), get_s(c, 0), get_s(c, 1));
        fcall(c, FCMP, 0x089F3BD8u, get_s(c, 2), get_s(c, 3), RESULT, get_reg(c, R_V1));
        ARG(0) = 0x08AE0000u;
        if ((int32_t)RESULT > 0) break;                 /* within the error of 1 */
        ARG(0) = *W(sp + 36) + get_s(c, 7);
        ARG(1) = get_s(c, 6) + 0x30;
        *B(ARG(0)) = (uint8_t)ARG(1);
        set_s(c, 1, *W(CK(C_TEN) + 4));
        set_s(c, 0, *W(CK(C_TEN)));
        set_s(c, 7, get_s(c, 7) + 1);
        fcall(c, FMUL, 0x089F3C14u, get_s(c, 2), get_s(c, 3), get_s(c, 0), get_s(c, 1));
        *W(sp + 28) = get_reg(c, R_V1);
        *W(sp + 24) = RESULT;
        fcall(c, FMUL, 0x089F3C30u, get_s(c, 4), get_s(c, 5), get_s(c, 0), get_s(c, 1));
        set_s(c, 1, get_reg(c, R_V1));
        set_s(c, 0, RESULT);
        set_s(c, 2, (int32_t)get_s(c, 7) < (int32_t)get_reg(c, R_S8));
    }
    /* the last digit rounded, then zeroes to the precision */
    fcall_k(c, FCMP, 0x089F3C58u, get_s(c, 2), get_s(c, 3), C_HALF);
    set_s(c, 0, *W(sp + 32));
    set_s(c, 1, *W(sp + 40));
    set_s(c, 4, (uint32_t)S8(sp + 52));
    set_s(c, 5, 0x66);
    if ((int32_t)RESULT >= 0) set_s(c, 6, get_s(c, 6) + (1));
    ARG(0) = *W(sp + 36) + get_s(c, 7);
    ARG(1) = get_s(c, 6) + 0x30;
    set_s(c, 6, get_s(c, 7) + 1);
    set_s(c, 7, get_s(c, 6));
    *B(ARG(0)) = (uint8_t)ARG(1);
    ARG(0) = (int32_t)get_reg(c, R_S8) < (int32_t)get_s(c, 7);
    {
        int full = ARG(0) != 0;
        ARG(0) = 0x30;
        if (!full) {
            ARG(1) = *W(sp + 36);
            ARG(2) = ARG(1) + get_s(c, 6);
            do {
                set_s(c, 6, get_s(c, 7) + 1);
                set_s(c, 7, get_s(c, 6));
                *B(ARG(2)) = '0';
                ARG(2) = (int32_t)get_reg(c, R_S8) < (int32_t)get_s(c, 7);
                int more = ARG(2) == 0;
                ARG(2) = ARG(1) + get_s(c, 6);
                if (!more) break;
            } while (1);
        }
    }
    set_s(c, 2, *W(sp + 44));
    ARG(0) = *W(sp + 36); ARG(1) = get_s(c, 2);
    call(c, f_089F35A0, 0x089F3CC4u);               /* round; 0 for a carry out */
    if (RESULT == 0) {
        ARG(0) = *W(sp + 36);
        ARG(1) = 0x31;
        *B(ARG(0)) = '1';
        set_s(c, 0, get_s(c, 2));
        set_s(c, 1, get_s(c, 1) + (1));
    }
    ARG(0) = *W(sp + 56);
    if (ARG(0) == 0) set_s(c, 0, get_s(c, 0) - (1));
    else {
        /* the point, after the integer digits (one for an exponent format) */
        ARG(1) = 1;
        if (get_s(c, 4) == get_s(c, 5) && (int32_t)get_s(c, 1) > 0) ARG(1) = get_s(c, 1);
        ARG(0) = get_s(c, 0);
        ARG(3) = (int32_t)ARG(1) < (int32_t)ARG(0);
        ARG(2) = *W(sp + 36);
        if (ARG(3) != 0) {
            ARG(3) = ARG(0) + ARG(2);
            do {
                set_reg(c, R_T0, (uint32_t)S8(ARG(3) - 1));
                ARG(0) -= 1;
                *B(ARG(3)) = (uint8_t)get_reg(c, R_T0);
                ARG(3) = (int32_t)ARG(1) < (int32_t)ARG(0);
                int more = ARG(3) != 0;
                ARG(3) = ARG(0) + ARG(2);
                if (!more) break;
            } while (1);
        }
        ARG(0) = ARG(2) + ARG(1);
        ARG(1) = 0x2E;
        *B(ARG(0)) = '.';
    }
    ARG(0) = *W(sp + 60);
    *W(sp + 32) = get_s(c, 0);
    if (ARG(0) != 0) {
        /* trailing zeroes off, and a point left last */
        ARG(3) = *W(sp + 32);
        set_reg(c, R_T0, *W(sp + 36));
        ARG(0) = 0x30;
        ARG(2) = (uint32_t)S8(get_reg(c, R_T0) + ARG(3));
        ARG(1) = 0x2E;
        while (ARG(3) != 0 && ARG(2) == ARG(0)) {
            ARG(3) -= 1;
            ARG(2) = (uint32_t)S8(get_reg(c, R_T0) + ARG(3));
        }
        *W(sp + 32) = ARG(3);
        if (ARG(2) == ARG(1)) {
            ARG(0) = *W(sp + 32) - 1;
            *W(sp + 32) = ARG(0);
        }
    }
    set_s(c, 0, *W(sp + 32));
    ARG(1) = *W(sp + 36);
    if (get_s(c, 4) == get_s(c, 5)) {
        ARG(0) = ARG(1) + get_s(c, 0);
        *B(ARG(0) + 1) = 0;
        goto out;
    }
    /* the exponent: its letter, sign and at least two digits */
    ARG(0) = get_s(c, 0) + 1;
    ARG(2) = ARG(1) + ARG(0);
    *B(ARG(2)) = (uint8_t)get_s(c, 4);
    {
        int neg = (int32_t)get_s(c, 1) < 0;
        ARG(0) += 1;
        if (!neg) {
            ARG(2) = 0x2B;
            ARG(3) = ARG(1) + ARG(0);
            *B(ARG(3)) = '+';
            ARG(0) += 1;
            if (get_s(c, 1) != 0) set_s(c, 1, get_s(c, 1) - (1));
            ARG(2) = (int32_t)get_s(c, 1) < 10;
            int one_digit = ARG(2) != 0;
            ARG(2) = 0x30;
            if (one_digit) {
                ARG(3) = ARG(1) + ARG(0);
                *B(ARG(3)) = '0';
                ARG(0) += 1;
            }
        } else {
            ARG(2) = 0x2D;
            if ((int32_t)get_s(c, 1) < 0) {
                ARG(3) = ARG(1) + ARG(0);
                *B(ARG(3)) = '-';
                ARG(2) = (int32_t)get_s(c, 1) < -9;
                int two = ARG(2) != 0;
                ARG(0) += 1;
                if (!two) {
                    ARG(2) = 0x30;
                    ARG(3) = ARG(1) + ARG(0);
                    *B(ARG(3)) = '0';
                    ARG(0) += 1;
                }
                set_s(c, 1, 0 - get_s(c, 1));
            }
        }
    }
    ARG(1) += ARG(0);
    ARG(0) = get_s(c, 1); ARG(2) = 10;
    call(c, f_089F3670, 0x089F3E28u);
out:
    RETURN(*W(sp + 48));
    set_s(c, 0, *W(sp + 80));
    set_s(c, 1, *W(sp + 84));
    set_s(c, 2, *W(sp + 88));
    set_s(c, 3, *W(sp + 92));
    set_s(c, 4, *W(sp + 96));
    set_s(c, 5, *W(sp + 100));
    set_s(c, 6, *W(sp + 104));
    set_s(c, 7, *W(sp + 108));
    set_reg(c, R_S8, *W(sp + 112));
    set_return_address(c, *W(sp + 116));
    frame_free(c, 0x80);
}
