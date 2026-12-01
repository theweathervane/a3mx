/* The C library's soft float: the routines that work doubles and floats out in whole numbers (the PSP
 * has no double unit), and the ends of the longer ones.
 *
 * Most of these keep the PSP code's own steps, register for register: they are entered part-way, and
 * their answers come back in v0 / v1 as the callers expect.
 */
#include "../object/step.h"
#include "../guest_mem.h"

void f_089FBCF8(Cpu *c);

/* The end of a routine that builds a double: its fraction's high part comes down eight bits first. */
SFA_FUNC(089FBDEC, tail_fbdec) {
    c->r[11] = c->r[11] >> 8;
    f_089FBCF8(c);
}

void f_089FBCFC(Cpu *c);

/* The end of a routine that builds a double, with its top word taken from the frame's +4. */
SFA_FUNC(089FBCF8, tail_fbcf8) {
    c->r[2] = *W(c->r[29] + 4);
    f_089FBCFC(c);
}

/* The end of a routine that builds a double: the top word from its sign (r12), exponent (r9) and
   the high bits of its fraction (r11), the low word from r10; both are returned from the 0x10
   frame they are put together in. */
SFA_FUNC(089FBCFC, tail_double_pack) {
    gaddr sp = c->r[29];
    ARG(2) = c->r[11] & 0x000FFFFFu;
    c->r[2] = (c->r[2] & 0xFFF00000u) | ARG(2);
    ARG(1) = (c->r[9] & 0x7FF) << 20;
    c->r[2] = (c->r[2] & 0x800FFFFFu) | ARG(1);
    c->r[3] = 0x7FFFFFFFu;
    ARG(0) = c->r[12] << 31;
    c->r[2] = (c->r[2] & 0x7FFFFFFFu) | ARG(0);
    *W(sp + 4) = c->r[2];
    *W(sp) = c->r[10];
    c->r[2] = *W(sp);
    c->r[3] = *W(sp + 4);
    c->r[29] += 0x10;
}

#include "../guest_mem.h"
#define GE       0x08E69300u /* the drawing state */
#define VOICES   0x08E74534u /* the sound's voices, 0x68 bytes each */
#define VOICE_COUNT  0x08E74508u /* how many there are */
#define VOICES_READY 0x08AD81ECu /* -1 until they are set up */

void f_089ECAA0(Cpu *c);
void f_089ECBF8(Cpu *c);
void f_089ECC5C(Cpu *c);
void f_089ECE78(Cpu *c);
void f_089ED018(Cpu *c);
void f_089EDA30(Cpu *c);
void f_089EDA4C(Cpu *c);
void f_089EDB58(Cpu *c);
void f_089EDE3C(Cpu *c);
void f_089EEB70(Cpu *c);
void f_089EEE44(Cpu *c);
void f_089EEEC4(Cpu *c);
void f_089EEFE0(Cpu *c);
void f_089EF148(Cpu *c);
void f_089F1F44(Cpu *c);
void f_089F1F48(Cpu *c);
void f_089F249C(Cpu *c);
void f_089F2928(Cpu *c);
void f_089F2E50(Cpu *c);
void f_089FBDEC(Cpu *c);
void f_089EA600(Cpu *c); void f_089EDA24(Cpu *c); void f_089EDE14(Cpu *c); void f_089EEAD0(Cpu *c); void f_089EEF64(Cpu *c); void f_089F1E98(Cpu *c); void f_089F2ABC(Cpu *c); void f_089FBEF8(Cpu *c);





/* The end of a routine that rounds a double's fraction: the carry in r2 is added to the high
   part (r11); past 29 bits both parts shift down one and the exponent (r9) goes up; the low part
   then comes down eight bits with the high part's low byte above it. */
SFA_FUNC(089FBEF8, tail_double_round) {
    c->r[11] = c->r[11] + c->r[2];
    if (0x1FFFFFFFu < c->r[11]) {
        c->r[10] = (c->r[10] >> 1) | (c->r[11] << 31);
        c->r[11] = c->r[11] >> 1;
        c->r[9] = c->r[9] + 1;
    }
    c->r[10] = c->r[10] >> 8;
    c->r[2] = c->r[11] << 24;
    c->r[10] = c->r[10] | c->r[2];
    f_089FBDEC(c);
}

#include "../guest_mem.h"


void f_089E4978(Cpu *c);
void f_089FBC3C(Cpu *c);
void f_089FBCF8(Cpu *c);
void f_089FBCFC(Cpu *c);
void f_089FBDEC(Cpu *c);
void f_089FBEF8(Cpu *c);
void f_089E0BA8(Cpu *c); void f_089FAEC0(Cpu *c); void f_089FBB1C(Cpu *c); void f_089FBBC8(Cpu *c); void f_089FBC34(Cpu *c); void f_089FBCC4(Cpu *c); void f_089FBDA8(Cpu *c); void f_089FBDC8(Cpu *c);





/* The end of a routine that stores a float's fraction: r7 to +12 of the place in r5. */
SFA_FUNC(089FBC34, tail_fraction_at_r5) {
    *W(c->r[5] + 12) = c->r[7];
}

/* (bits, out): the float the first points at, taken apart to the second. */
SFA_FUNC(089FBBC8, float_unpack) {
    gaddr out = ARG(1);
    uint32_t bits = *W(ARG(0));
    c->r[2] = bits;
    c->r[3] = 0x007FFFFFu;
    uint32_t exp = (bits >> 23) & 0xFF;
    c->r[6] = exp;
    ARG(0) = bits >> 31;
    *W(out + 4) = ARG(0);
    uint32_t frac = bits & 0x007FFFFFu;
    c->r[7] = frac;
    if (exp == 0) {
        c->r[2] = 2;
        if (frac == 0) { f_089FBC3C(c); return; }
        frac <<= 7;
        c->r[7] = frac;
        int32_t e = -126;
        c->r[3] = (uint32_t)e;
        ARG(0) = 3;
        c->r[2] = 0x3FFFFFFFu < frac;
        *W(out + 8) = (uint32_t)e;
        *W(out) = 3;
        if (c->r[2] == 0) {
            ARG(0) = 0x3FFFFFFFu;
            do {
                frac <<= 1;
                c->r[2] = 0x3FFFFFFFu < frac;
                e--;
            } while (c->r[2] == 0);
            c->r[7] = frac;
            c->r[3] = (uint32_t)e;
            *W(out + 8) = (uint32_t)e;
        }
        f_089FBC34(c);
        return;
    }
    c->r[2] = frac << 7;
    if (exp == 0xFF) {
        if (frac == 0) { c->r[2] = 4; f_089FBC3C(c); return; }
        c->r[2] = frac & 0x00100000u;
        if (c->r[2] == 0) *W(out) = 0;
        else { c->r[2] = 1; *W(out) = 1; }
        f_089FBC34(c);
        return;
    }
    c->r[3] = 0x40000000u;
    c->r[2] |= 0x40000000u;
    ARG(0) = exp - 127;
    *W(out + 12) = c->r[2];
    c->r[2] = 3;
    *W(out + 8) = ARG(0);
    f_089FBC3C(c);
}

/* A part of the routine that builds a double: the carry in r2 is added to the fraction's high
   part (r11); past 28 bits the exponent (r9) becomes 1; the low part comes down eight bits with
   the high part's low byte above it. */
SFA_FUNC(089FBDC8, tail_double_round_small) {
    c->r[11] = c->r[11] + c->r[2];
    c->r[2] = 0x0FFFFFFFu < c->r[11];
    c->r[3] = 1;
    c->r[10] = c->r[10] >> 8;
    ARG(0) = c->r[11] << 24;
    if (c->r[2] != 0) c->r[9] = 1;
    c->r[10] |= ARG(0);
    f_089FBDEC(c);
}

/* A part of the routine that builds a double, for a number too small for a whole exponent: its
   fraction (r10, r11) is rounded to the nearest at bit 8, a half going to the even side. */
SFA_FUNC(089FBDA8, tail_double_round_denormal) {
    c->r[2] = c->r[10] & 0xFF;
    ARG(0) = 0x80;
    c->r[3] = 0;
    if (c->r[2] == 0x80) {
        c->r[2] = c->r[10] & 0x100;
        if (c->r[2] == 0) {
            c->r[2] = 0x0FFFFFFFu < c->r[11];
            c->r[3] = 1;
            c->r[10] = c->r[10] >> 8;
            ARG(0) = c->r[11] << 24;
            if (c->r[2] != 0) c->r[9] = 1;
            c->r[10] |= ARG(0);
            f_089FBDEC(c);
            return;
        }
        c->r[10] += 0x80;
        c->r[2] = c->r[10] < 0x80;
    } else {
        c->r[10] += 0x7F;
        c->r[2] = c->r[10] < 0x7F;
    }
    f_089FBDC8(c);
}

/* (parts): a double put together from its parts, returned in r2 (low) and r3 (high). A 0x10
   frame the ends close. */
SFA_FUNC(089FBCC4, double_pack) {
    gaddr parts = ARG(0);
    uint32_t kind = *W(parts);
    c->r[3] = kind;
    c->r[29] -= 0x10;
    c->r[10] = *W(parts + 16);
    c->r[11] = *W(parts + 20);
    c->r[2] = kind < 2;
    c->r[12] = *W(parts + 4);
    c->r[9] = 0;
    if (kind < 2) {
        c->r[3] = 0x00080000u;
        c->r[2] = 0;
        c->r[11] |= 0x00080000u;
        c->r[9] = 0x7FF;
        f_089FBCF8(c);
        return;
    }
    int infinite = kind == 4;
    c->r[2] = kind ^ 4;
    if (!infinite && kind != 2) {
        c->r[2] = c->r[10] | c->r[11];
        if (c->r[2] == 0) { c->r[2] = *W(c->r[29] + 4); f_089FBCFC(c); return; }
        int32_t exp = (int32_t)*W(parts + 8);
        ARG(0) = (uint32_t)exp;
        if (exp < -1022) {
            uint32_t n = (uint32_t)(-1022 - exp);
            c->r[13] = n;
            c->r[3] = (int32_t)n < 57;
            if ((int32_t)n >= 57) {
                c->r[10] = 0; c->r[11] = 0;
                f_089FBDA8(c);
                return;
            }
            /* The fraction shifted down n places, with anything lost kept as its lowest bit. */
            uint64_t frac = ((uint64_t)c->r[11] << 32) | c->r[10];
            uint64_t lost = frac & (((uint64_t)1 << n) - 1);
            frac >>= n;
            ARG(1) = 0; ARG(0) = 1;
            c->r[2] = lost != 0;
            c->r[10] = (uint32_t)frac | c->r[2];
            c->r[11] = (uint32_t)(frac >> 32);
            f_089FBDA8(c);
            return;
        }
        c->r[2] = exp < 1024;
        c->r[9] = 0x7FF;
        if (exp < 1024) {
            c->r[3] = 0;
            c->r[6] = c->r[10] & 0xFF;
            c->r[7] = 0;
            c->r[9] = (uint32_t)exp + 0x3FF;
            if (c->r[6] == 0x80) {
                c->r[2] = c->r[10] & 0x100;
                if (c->r[2] == 0) {
                    c->r[2] = 0x1FFFFFFFu < c->r[11];
                    if (c->r[2] != 0) {
                        c->r[2] = c->r[11] << 31;
                        c->r[10] = (c->r[10] >> 1) | c->r[2];
                        c->r[11] = c->r[11] >> 1;
                        c->r[9] = c->r[9] + 1;
                    }
                    c->r[10] = c->r[10] >> 8;
                    c->r[2] = c->r[11] << 24;
                    c->r[10] |= c->r[2];
                    f_089FBDEC(c);
                    return;
                }
                c->r[10] += 0x80;
                c->r[2] = c->r[10] < 0x80;
            } else {
                c->r[10] += 0x7F;
                c->r[2] = c->r[10] < 0x7F;
            }
            f_089FBEF8(c);
            return;
        }
        infinite = 1;
    }
    if (infinite) c->r[9] = 0x7FF;
    c->r[10] = 0; c->r[11] = 0;
    c->r[2] = *W(c->r[29] + 4);
    f_089FBCFC(c);
}

/* (kind, sign, exponent, -, fraction low, fraction high in r8 and r9): a double from parts given
   in registers. A 0x30 frame holding them. */
SFA_FUNC(089FBB1C, double_from_parts) {
    uint32_t ra = c->r[31];
    c->r[29] -= 0x30;
    gaddr sp = c->r[29];
    c->r[2] = ARG(0);
    *W(sp + 32) = ra;
    *W(sp) = ARG(0); *W(sp + 4) = ARG(1); *W(sp + 8) = ARG(2);
    *W(sp + 16) = c->r[8]; *W(sp + 20) = c->r[9];
    ARG(0) = sp;
    f_089FBCC4(c);
    c->r[31] = ra; c->r[29] += 0x30;
}

/* (f12): the float as a double, in r2 (low) and r3 (high). A 0x30 frame with the parts at +0
   and the float at +16. */
SFA_FUNC(089FAEC0, float_to_double) {
    uint32_t ra = c->r[31];
    c->r[29] -= 0x30;
    gaddr sp = c->r[29];
    ARG(0) = sp + 0x10; ARG(1) = sp;
    *W(sp + 32) = ra;
    *W(sp + 16) = c->f[12];
    f_089FBBC8(c);
    uint32_t frac = *W(sp + 12);
    ARG(0) = *W(sp); ARG(1) = *W(sp + 4); ARG(2) = *W(sp + 8);
    c->r[2] = frac >> 2;
    c->r[9] = frac >> 2;
    c->r[8] = frac << 30;
    f_089FBB1C(c);
    c->r[31] = ra; c->r[29] += 0x30;
}


#include "../guest_mem.h"


void f_089FB958(Cpu *c);
void f_089FBA78(Cpu *c);
void f_089FBCC4(Cpu *c);
void f_089FBFA0(Cpu *c);
void f_089FB740(Cpu *c); void f_089FB928(Cpu *c); void f_089FB94C(Cpu *c); void f_089FB980(Cpu *c); void f_089FBA04(Cpu *c); void f_089FBF64(Cpu *c); void f_089FC000(Cpu *c);





/* The end of a routine that stores a double's fraction: r8 and r9 to +16 and +20 of the place in
   r10. */
SFA_FUNC(089FC000, tail_fraction_at_r10) {
    *W(c->r[10] + 16) = c->r[8];
    *W(c->r[10] + 20) = c->r[9];
}

/* (bits, out): the double the first points at, taken apart to the second. */
SFA_FUNC(089FBF64, double_unpack) {
    gaddr out = ARG(1);
    uint32_t hi = *W(ARG(0) + 4);
    c->r[2] = hi;
    c->r[3] = 0x000FFFFFu;
    c->r[10] = out;
    uint32_t exp = (hi >> 20) & 0x7FF;
    c->r[7] = exp;
    ARG(1) = hi >> 31;
    uint32_t lo = *W(ARG(0));
    c->r[8] = lo;
    uint32_t frac = hi & 0x000FFFFFu;
    c->r[9] = frac;
    *W(out + 4) = ARG(1);
    if (exp == 0) {
        c->r[2] = lo | frac;
        if (c->r[2] == 0) { c->r[2] = 2; f_089FBFA0(c); return; }
        c->r[2] = lo >> 24;
        frac = (frac << 8) | (lo >> 24);
        int32_t e = -1022;
        c->r[2] = (uint32_t)e;
        c->r[3] = 3;
        ARG(0) = 0x0FFFFFFFu < frac;
        lo <<= 8;
        *W(out + 8) = (uint32_t)e;
        *W(out) = 3;
        if (ARG(0) == 0) {
            ARG(1) = 0x0FFFFFFFu;
            do {
                c->r[3] = lo >> 31;
                frac = (frac << 1) | (lo >> 31);
                c->r[2] = 0x0FFFFFFFu < frac;
                lo <<= 1;
                e--;
            } while (c->r[2] == 0);
            ARG(0) = (uint32_t)e;
            *W(out + 8) = (uint32_t)e;
        }
        c->r[8] = lo; c->r[9] = frac;
        f_089FC000(c);
        return;
    }
    c->r[2] = 0x7FF;
    c->r[6] = lo >> 24;
    if (exp == 0x7FF) {
        c->r[2] = lo | frac;
        if (c->r[2] == 0) { c->r[2] = 4; f_089FBFA0(c); return; }
        c->r[3] = frac & 0x00080000u;
        c->r[2] = c->r[3];
        if (c->r[2] == 0) *W(out) = 0;
        else { c->r[2] = 1; *W(out) = 1; }
        f_089FC000(c);
        return;
    }
    c->r[3] = (frac << 8) | (lo >> 24) | 0x10000000u;
    ARG(1) = 0x10000000u; ARG(0) = 0;
    c->r[2] = lo << 8;
    c->r[6] = exp - 1023;
    *W(out + 16) = c->r[2];
    *W(out + 20) = c->r[3];
    c->r[2] = 3;
    *W(out + 8) = c->r[6];
    f_089FBFA0(c);
}

/* The end of a routine that builds a double from the parts at the bottom of its 0x30 frame. */
SFA_FUNC(089FB94C, tail_pack_frame) {
    ARG(0) = c->r[29];
    f_089FBCC4(c);
    c->r[31] = *W(c->r[29] + 32);
    f_089FB958(c);
}

/* A part of the routine that makes a whole number a double: the size in r2 and r3 becomes the
   fraction, moved up (and the exponent at +8 down) until its leading one is at bit 28 of the
   high word. */
SFA_FUNC(089FB980, tail_normalize_frame) {
    gaddr sp = c->r[29];
    *W(sp + 16) = c->r[2];
    *W(sp + 20) = c->r[3];
    c->r[3] = *W(sp + 20);
    c->r[2] = 0x0FFFFFFFu < c->r[3];
    ARG(1) = *W(sp + 8);
    if (c->r[2] == 0) {
        c->r[6] = 0x0FFFFFFFu;
        do {
            c->r[2] = *W(sp + 16);
            c->r[3] = *W(sp + 20);
            ARG(0) = c->r[2] >> 31;
            c->r[3] = (c->r[3] << 1) | ARG(0);
            c->r[2] = c->r[2] << 1;
            *W(sp + 16) = c->r[2];
            *W(sp + 20) = c->r[3];
            ARG(0) = 0x0FFFFFFFu < *W(sp + 20);
            ARG(1) = ARG(1) - 1;
        } while (ARG(0) == 0);
        *W(sp + 8) = ARG(1);
    }
    f_089FB94C(c);
}

/* (n): the whole number as a double, in r2 (low) and r3 (high). The parts are built at the bottom
   of a 0x30 frame the ends close; the lowest number of all is answered from the constant at
   0x08A02DD8. */
SFA_FUNC(089FB928, int_to_double) {
    uint32_t n = ARG(0);
    c->r[29] -= 0x30;
    gaddr sp = c->r[29];
    c->r[3] = n >> 31;
    c->r[2] = 3;
    *W(sp + 32) = c->r[31];
    *W(sp) = 3;
    *W(sp + 4) = c->r[3];
    if (n == 0) {
        c->r[2] = 2;
        *W(sp) = 2;
        f_089FB94C(c);
        return;
    }
    c->r[2] = 0x3C;
    *W(sp + 8) = 0x3C;
    if (c->r[3] == 0) {
        c->r[2] = n;
        c->r[3] = (uint32_t)((int32_t)n >> 31);
    } else {
        c->r[2] = 0x80000000u;
        if (n == 0x80000000u) {
            c->r[2] = *W(0x08A02DD8u);
            c->r[3] = *W(0x08A02DDCu);
            c->r[31] = *W(sp + 32);
            f_089FB958(c);
            return;
        }
        c->r[2] = 0 - n;
        c->r[3] = (uint32_t)((int32_t)c->r[2] >> 31);
    }
    f_089FB980(c);
}

/* (low, high): the double as a whole number, towards zero: 0 for zero and what is not a number,
   the nearest end of the range for infinity and anything of 2 to the 31 or more. A 0x40 frame
   with the double at +32 and its parts at +0; the end returns r5. */
SFA_FUNC(089FBA04, double_to_int) {
    c->r[29] -= 0x40;
    gaddr sp = c->r[29];
    c->r[2] = ARG(0); c->r[3] = ARG(1);
    *W(sp + 32) = ARG(0);
    *W(sp + 36) = ARG(1);
    *W(sp + 48) = c->r[31];
    ARG(0) = sp + 0x20; ARG(1) = sp;
    f_089FBF64(c);
    ARG(1) = 0;
    uint32_t kind = *W(sp);
    c->r[3] = kind;
    c->r[2] = kind ^ 2;
    ARG(0) = kind < 2;
    if (kind == 2) { f_089FBA78(c); return; }
    c->r[2] = kind ^ 4;
    if (kind < 2) { f_089FBA78(c); return; }
    c->r[3] = 0x7FFF0000u;
    ARG(1) = 0x80000000u;
    if (kind != 4) {
        int32_t exp = (int32_t)*W(sp + 8);
        c->r[2] = (uint32_t)exp;
        ARG(1) = 0;
        ARG(0) = exp < 31;
        if (exp < 0) { f_089FBA78(c); return; }
        c->r[3] = 0x7FFF0000u;
        ARG(1) = 0x80000000u;
        if (exp < 31) {
            uint32_t n = 0x3Cu - (uint32_t)exp;
            ARG(0) = n;
            c->r[2] = *W(sp + 16);
            c->r[3] = *W(sp + 20);
            c->r[8] = n << 26;
            if ((int32_t)c->r[8] < 0) {
                c->r[6] = c->r[3] >> (n & 31);
                c->r[7] = 0;
            } else {
                c->r[6] = c->r[2] >> (n & 31);
                if (c->r[8] != 0) {
                    c->r[8] = c->r[3] << ((0 - n) & 31);
                    c->r[6] |= c->r[8];
                }
                c->r[7] = c->r[3] >> (n & 31);
            }
            c->r[2] = *W(sp + 4);
            ARG(1) = 0 - c->r[6];
            if (c->r[2] == 0) ARG(1) = c->r[6];
            f_089FBA78(c);
            return;
        }
    }
    c->r[2] = *W(sp + 4);
    c->r[3] |= 0xFFFF;
    if (c->r[2] == 0) ARG(1) = c->r[3];
    f_089FBA78(c);
}

/* The end of a routine that builds a double from the parts r4 points at, from a 0x70 frame that
   kept s0. */
SFA_FUNC(089FB740, tail_pack_frame_70) {
    f_089FBCC4(c);
    c->r[31] = *W(c->r[29] + 100);
    c->r[16] = *W(c->r[29] + 96);
    c->r[29] += 0x70;
}

#include "../guest_mem.h"


void f_089FB740(Cpu *c);
void f_089FBCC4(Cpu *c);
void f_089FBF64(Cpu *c);
void f_089FB6A8(Cpu *c); void f_089FB7C0(Cpu *c); void f_089FB7E4(Cpu *c); void f_089FB844(Cpu *c); void f_089FBAD8(Cpu *c);



/* The division's loop: the quotient (r14, r15) is built a bit at a time (the bit in r8, r9) from
   the high one down, the rest (r4, r5) doubling each time and the divisor (r10, r11) coming off
   it whenever it fits; r12 says whether the rest's high word is below the divisor's. With
   `subtract_first` the loop is entered where the divisor comes off, the borrow in r2. Then the
   quotient is rounded to the nearest at bit 8, a half going up only if bit 8 is set or anything
   is left over. */
static void divide_loop(Cpu *c, int subtract_first) {
    for (;;) {
        int subtract = subtract_first;
        subtract_first = 0;
        if (!subtract) {
            c->r[2] = c->r[9] << 31;
            if (c->r[12] == 0) {
                c->r[2] = c->r[4] < c->r[10];
                if (c->r[11] == c->r[5] && c->r[2] != 0) c->r[2] = c->r[9] << 31;
                else subtract = 1;
            }
        }
        if (subtract) {
            c->r[5] = c->r[5] - c->r[11];
            c->r[4] = c->r[4] - c->r[10];
            c->r[5] = c->r[5] - c->r[2];
            c->r[14] |= c->r[8];
            c->r[15] |= c->r[9];
            c->r[2] = c->r[9] << 31;
        }
        c->r[8] = (c->r[8] >> 1) | c->r[2];
        c->r[3] = c->r[4] >> 31;
        c->r[7] = (c->r[5] << 1) | c->r[3];
        c->r[9] = c->r[9] >> 1;
        c->r[6] = c->r[4] << 1;
        c->r[2] = c->r[8] | c->r[9];
        c->r[4] = c->r[6];
        c->r[5] = c->r[7];
        c->r[12] = c->r[7] < c->r[11];
        if (c->r[2] == 0) break;
    }
    c->r[2] = c->r[14] & 0xFF;
    ARG(0) = 0x80;
    c->r[3] = 0;
    if (c->r[2] == 0x80) {
        c->r[2] = c->r[14] & 0x100;
        int up = c->r[2] != 0;
        if (!up) {
            c->r[2] = c->r[6] | c->r[7];
            up = c->r[2] != 0;
        }
        if (up) {
            c->r[14] += 0x80;
            c->r[2] = c->r[14] < 0x80;
            c->r[15] += c->r[2];
        }
    }
    f_089FB844(c);
}

/* The end of the division: the quotient (r14, r15) becomes the fraction of the parts r13 points
   at, and the double is built from them. */
SFA_FUNC(089FB844, tail_divide_store) {
    *W(c->r[13] + 16) = c->r[14];
    *W(c->r[13] + 20) = c->r[15];
    ARG(0) = c->r[13];
    f_089FB740(c);
}

/* The division's loop from where the divisor comes off the rest. */
SFA_FUNC(089FB7E4, tail_divide_subtract) {
    divide_loop(c, 1);
}

/* The division's loop from its start: the first bit is bit 28 of the high word. */
SFA_FUNC(089FB7C0, tail_divide_loop) {
    c->r[9] = 0x10000000u;
    c->r[8] = 0;
    c->r[14] = 0; c->r[15] = 0;
    divide_loop(c, 0);
}

/* (a low, a high, b low, b high): a divided by b, in r2 (low) and r3 (high). What is not a number
   stays so; infinity by infinity and zero by zero give the constant at 0x08A02DB0; a number by
   infinity gives zero, and by zero infinity. A 0x70 frame keeping s0, with a's parts at +0, b's
   at +32 and the two doubles at +64 and +80; the ends close it. */
SFA_FUNC(089FB6A8, double_divide) {
    c->r[29] -= 0x70;
    gaddr sp = c->r[29];
    c->r[2] = ARG(0); c->r[3] = ARG(1);
    *W(sp + 96) = c->r[16];
    *W(sp + 64) = ARG(0);
    *W(sp + 68) = ARG(1);
    *W(sp + 100) = c->r[31];
    *W(sp + 80) = ARG(2);
    *W(sp + 84) = ARG(3);
    c->r[16] = sp + 0x20;
    ARG(0) = sp + 0x40; ARG(1) = sp;
    f_089FBF64(c);
    ARG(0) = sp + 0x50; ARG(1) = c->r[16];
    f_089FBF64(c);
    uint32_t ka = *W(sp);
    ARG(1) = ka;
    c->r[13] = sp;
    c->r[2] = ka < 2;
    ARG(0) = sp;
    if (ka < 2) { f_089FB740(c); return; }
    uint32_t kb = *W(sp + 32);
    c->r[6] = kb;
    c->r[2] = kb < 2;
    ARG(0) = c->r[16];
    if (kb < 2) { f_089FB740(c); return; }
    ARG(0) = *W(sp + 36);
    c->r[3] = *W(sp + 4) ^ ARG(0);
    c->r[2] = ka ^ 4;
    *W(sp + 4) = c->r[3];
    if (ka == 4 || ka == 2) {
        if (ka != 4) c->r[2] = kb ^ 4;
        c->r[2] = 0x08A00000u;
        ARG(0) = 0x08A02DB0u;
        if (ka != kb) ARG(0) = sp;
        f_089FB740(c);
        return;
    }
    c->r[2] = kb ^ 2;
    if (kb == 4) {
        c->r[2] = 0; c->r[3] = 0;
        ARG(0) = sp;
        *W(sp + 16) = 0;
        *W(sp + 20) = 0;
        *W(sp + 8) = 0;
        f_089FB740(c);
        return;
    }
    c->r[3] = *W(sp + 8);
    if (kb == 2) {
        c->r[2] = 4;
        ARG(0) = sp;
        *W(sp) = 4;
        f_089FB740(c);
        return;
    }
    ARG(0) = *W(sp + 16);
    ARG(1) = *W(sp + 20);
    c->r[10] = *W(sp + 48);
    c->r[11] = *W(sp + 52);
    c->r[2] = *W(sp + 40);
    c->r[12] = ARG(1) < c->r[11];
    c->r[3] = c->r[3] - c->r[2];
    *W(sp + 8) = c->r[3];
    int below = c->r[12] != 0;
    if (!below) {
        c->r[2] = ARG(0) < c->r[10];
        below = c->r[11] == ARG(1) && c->r[2] != 0;
    }
    if (below) {
        /* a's fraction is below b's: it is doubled, and the exponent goes down one. */
        c->r[2] = c->r[3] - 1;
        c->r[3] = ARG(0) >> 31;
        ARG(1) = (ARG(1) << 1) | c->r[3];
        *W(sp + 8) = c->r[2];
        ARG(0) = ARG(0) << 1;
        c->r[12] = ARG(1) < c->r[11];
    }
    f_089FB7C0(c);
}

/* (low, high): the double with its sign turned. A 0x40 frame with the double at +32 and its
   parts at +0. */
SFA_FUNC(089FBAD8, double_negate) {
    uint32_t ra = c->r[31];
    c->r[29] -= 0x40;
    gaddr sp = c->r[29];
    c->r[2] = ARG(0); c->r[3] = ARG(1);
    *W(sp + 48) = ra;
    *W(sp + 32) = ARG(0);
    *W(sp + 36) = ARG(1);
    ARG(0) = sp + 0x20; ARG(1) = sp;
    f_089FBF64(c);
    ARG(0) = sp;
    c->r[2] = *W(sp + 4) < 1;
    *W(sp + 4) = c->r[2];
    f_089FBCC4(c);
    c->r[31] = ra; c->r[29] += 0x40;
}

#include "../guest_mem.h"
#define LIST 0x08E69348u /* points at the drawing list being written; its +8 is the next place */


void f_089E4978(Cpu *c); void f_089E6E40(Cpu *c); void f_089E77C8(Cpu *c); void f_089E77F4(Cpu *c); void f_089E895C(Cpu *c); void f_089E97F0(Cpu *c); void f_089E99E0(Cpu *c); void f_089F9F64(Cpu *c); void f_089FAC88(Cpu *c); void f_089FACA0(Cpu *c);



/* The float in f12 with its sign cleared, as bits. */
static uint32_t abs_bits(Cpu *c) {
    c->r[5] = 0x7FFFFFFFu;
    c->r[4] = c->f[12] & 0x7FFFFFFFu;
    return c->r[4];
}

/* (f12): 1 when the float is finite. */
SFA_FUNC(089F9F64, float_is_finite) {
    uint32_t bits = abs_bits(c);
    c->r[5] = 0x7F800000u;
    c->r[2] = (bits - 0x7F800000u) >> 31;
}

/* (f12): the float without its sign, in f0. */
SFA_FUNC(089FAC88, float_abs) {
    c->f[0] = abs_bits(c);
}

/* (f12): 1 when the float is not a number. */
SFA_FUNC(089FACA0, float_is_nan) {
    uint32_t bits = abs_bits(c);
    c->r[5] = 0x7F800000u;
    c->r[2] = (0x7F800000u - bits) >> 31;
}


#include "../guest_mem.h"


void f_089FBF64(Cpu *c);
void f_089FBB50(Cpu *c); void f_089FBC94(Cpu *c); void f_089FC1E4(Cpu *c); void f_089FC208(Cpu *c); void f_089FC2A0(Cpu *c); void f_089FC2B8(Cpu *c); void f_089FC2C8(Cpu *c); void f_089FC320(Cpu *c);





/* The end of a routine that builds a float: its fraction (r5), exponent (r7) and sign (r8) go
   together in r6 and are returned in f0. */
SFA_FUNC(089FC208, tail_float_pack) {
    c->r[3] = c->r[5] & 0x007FFFFFu;
    c->r[6] = (c->r[6] & 0xFF800000u) | c->r[3];
    ARG(1) = 0x807FFFFFu;
    ARG(0) = (c->r[7] & 0xFF) << 23;
    c->r[6] = (c->r[6] & 0x807FFFFFu) | ARG(0);
    c->r[2] = 0x7FFFFFFFu;
    c->r[3] = c->r[8] << 31;
    c->r[6] = (c->r[6] & 0x7FFFFFFFu) | c->r[3];
    c->f[0] = c->r[6];
}

/* The same after the fraction comes down seven bits. */
SFA_FUNC(089FC2C8, tail_float_pack_shift) {
    ARG(1) = ARG(1) >> 7;
    f_089FC208(c);
}

/* The same for a number too small for a whole exponent: when the rounded fraction has reached
   bit 30 the exponent (r7) becomes 1. r2 holds 0x3FFF0000. */
SFA_FUNC(089FC2B8, tail_float_small_exponent) {
    c->r[2] |= 0xFFFF;
    c->r[2] = c->r[2] < ARG(1);
    c->r[3] = 1;
    if (c->r[2] != 0) c->r[7] = 1;
    f_089FC2C8(c);
}

/* The same from the rounding: to the nearest at bit 7, a half going to the even side. */
SFA_FUNC(089FC2A0, tail_float_small_round) {
    c->r[3] = ARG(1) & 0x7F;
    if (c->r[3] == 0x40) {
        c->r[2] = ARG(1) & 0x80;
        if (c->r[2] != 0) ARG(1) += 0x40;
    } else {
        ARG(1) += 0x3F;
    }
    c->r[2] = 0x3FFF0000u;
    f_089FC2B8(c);
}

/* The end for a whole number after the rounding: a fraction that has reached bit 31 comes down
   one more and the exponent goes up. */
SFA_FUNC(089FC320, tail_float_carry) {
    if ((int32_t)ARG(1) >= 0) {
        ARG(1) = ARG(1) >> 7;
        f_089FC208(c);
        return;
    }
    ARG(1) = ARG(1) >> 1;
    c->r[7] = c->r[7] + 1;
    f_089FC2C8(c);
}

/* (parts): a float put together from its parts, returned in f0. */
SFA_FUNC(089FC1E4, float_pack) {
    gaddr parts = ARG(0);
    uint32_t kind = *W(parts);
    c->r[3] = kind;
    uint32_t frac = *W(parts + 12);
    ARG(1) = frac;
    c->r[8] = *W(parts + 4);
    c->r[2] = kind < 2;
    c->r[7] = 0;
    if (kind < 2) {
        c->r[2] = 0x00100000u;
        ARG(1) = frac | 0x00100000u;
        c->r[7] = 0xFF;
        f_089FC208(c);
        return;
    }
    c->r[2] = kind ^ 4;
    if (kind == 4) { c->r[7] = 0xFF; ARG(1) = 0; f_089FC208(c); return; }
    c->r[2] = kind ^ 2;
    if (kind == 2) { ARG(1) = 0; f_089FC208(c); return; }
    c->r[3] = 0x007F0000u;
    if (frac == 0) { f_089FC208(c); return; }
    int32_t exp = (int32_t)*W(parts + 8);
    ARG(0) = (uint32_t)exp;
    if (exp < -126) {
        uint32_t n = (uint32_t)(-126 - exp);
        ARG(0) = n;
        c->r[3] = (int32_t)n < 26;
        c->r[2] = 1;
        if ((int32_t)n < 26) {
            c->r[2] = frac & ((1u << (n & 31)) - 1);
            c->r[3] = frac >> (n & 31);
            c->r[2] = c->r[2] != 0;
            ARG(1) = c->r[3] | c->r[2];
        } else {
            ARG(1) = 0;
        }
        f_089FC2A0(c);
        return;
    }
    c->r[2] = exp < 128;
    if (exp >= 128) { c->r[7] = 0xFF; ARG(1) = 0; f_089FC208(c); return; }
    c->r[3] = frac & 0x7F;
    c->r[2] = 0x40;
    c->r[7] = (uint32_t)exp + 0x7F;
    if (c->r[3] == 0x40) {
        c->r[2] = frac & 0x80;
        if (c->r[2] != 0) ARG(1) = frac + 0x40;
    } else {
        ARG(1) = frac + 0x3F;
    }
    f_089FC320(c);
}

/* (kind, sign, exponent, fraction): a float from parts given in registers. A 0x20 frame holding
   them. */
SFA_FUNC(089FBC94, float_from_parts) {
    uint32_t ra = c->r[31];
    c->r[29] -= 0x20;
    gaddr sp = c->r[29];
    c->r[2] = ARG(0);
    *W(sp + 16) = ra;
    *W(sp) = ARG(0); *W(sp + 4) = ARG(1); *W(sp + 8) = ARG(2); *W(sp + 12) = ARG(3);
    ARG(0) = sp;
    f_089FC1E4(c);
    c->r[31] = ra; c->r[29] += 0x20;
}

/* (low, high): the double as a float, in f0. The fraction comes down 30 bits, anything lost kept
   as its lowest bit. A 0x40 frame with the double at +32 and its parts at +0. */
SFA_FUNC(089FBB50, double_to_float) {
    uint32_t ra = c->r[31];
    c->r[29] -= 0x40;
    gaddr sp = c->r[29];
    c->r[2] = ARG(0); c->r[3] = ARG(1);
    *W(sp + 48) = ra;
    *W(sp + 32) = ARG(0);
    *W(sp + 36) = ARG(1);
    ARG(0) = sp + 0x20; ARG(1) = sp;
    f_089FBF64(c);
    uint32_t lo = *W(sp + 16), hi = *W(sp + 20);
    c->r[9] = hi;
    ARG(0) = *W(sp); ARG(1) = *W(sp + 4);
    c->r[3] = 0;
    c->r[2] = lo & 0x3FFFFFFFu;
    c->r[8] = (lo >> 30) | (hi << 2);
    c->r[2] = c->r[2] != 0;
    ARG(2) = *W(sp + 8);
    c->r[2] |= c->r[8];
    ARG(3) = c->r[2];
    f_089FBC94(c);
    c->r[31] = ra; c->r[29] += 0x40;
}

#include "../guest_mem.h"


void f_089FAF60(Cpu *c);
void f_089FB08C(Cpu *c);
void f_089FB090(Cpu *c);
void f_089FB0D4(Cpu *c);
void f_089FB16C(Cpu *c);
void f_089FBCC4(Cpu *c);
void f_089FBF64(Cpu *c);
void f_089F9CC0(Cpu *c); void f_089FAF0C(Cpu *c); void f_089FB08C(Cpu *c); void f_089FB090(Cpu *c); void f_089FB0D4(Cpu *c); void f_089FB16C(Cpu *c); void f_089FB254(Cpu *c); void f_089FB2BC(Cpu *c); void f_089FB3D8(Cpu *c);



static uint64_t frac_get(gaddr rec) { return *W(rec + 16) | ((uint64_t)*W(rec + 20) << 32); }

static void frac_set(gaddr rec, uint64_t f) { *W(rec + 16) = (uint32_t)f; *W(rec + 20) = (uint32_t)(f >> 32); }

/* A fraction moved down by `places`, one at a time, each bit that falls off kept in the lowest. */
static uint64_t shifted_down(uint64_t f, uint32_t places) {
    do f = (f & 1) | (f >> 1); while (--places != 0);
    return f;
}

/* Two doubles (a0/a1 and a2/a3) are taken apart into a 0x90 frame, the second's sign turned
   round for a subtraction, added, and the sum put together again in r2/r3. */
static void add_or_subtract(Cpu *c, int subtract, uint32_t back) {
    uint32_t s0 = c->r[16], ra = c->r[31];
    c->r[29] -= 0x90;
    gaddr sp = c->r[29];
    c->r[3] = ARG(1); c->r[2] = ARG(0);
    *W(sp + 128) = s0;
    c->r[16] = sp + 0x20;
    *W(sp + 132) = ra;
    *W(sp + 112) = ARG(2); *W(sp + 116) = ARG(3);
    *W(sp + 96) = c->r[2]; *W(sp + 100) = c->r[3];
    ARG(0) = sp + 0x60; ARG(1) = sp;
    c->r[31] = back + 0x34; f_089FBF64(c);
    ARG(0) = sp + 0x70; ARG(1) = sp + 0x20;
    c->r[31] = back + 0x40; f_089FBF64(c);
    if (subtract) {
        c->r[2] = *W(sp + 36) ^ 1;
        *W(sp + 36) = c->r[2];
    }
    ARG(1) = sp + 0x20; ARG(2) = sp + 0x40; ARG(0) = sp;
    c->r[31] = back + (subtract ? 0x5C : 0x50); f_089FAF0C(c);
    ARG(0) = c->r[2];
    c->r[31] = back + (subtract ? 0x64 : 0x58); f_089FBCC4(c);
    c->r[31] = ra; c->r[16] = s0; c->r[29] += 0x90;
}

/* The sum (the record in r10, its fraction's top word in r2) is finished: its class is a
   number, and a fraction that has reached bit 61 is halved, keeping the bit that falls off, with
   the exponent one up. The record is the answer. */
SFA_FUNC(089FB16C, tail_sum_finish) {
    gaddr sum = c->r[10];
    *W(sum) = 3;
    if (c->r[2] > 0x1FFFFFFFu) {
        uint64_t f = frac_get(sum);
        frac_set(sum, (f & 1) | (f >> 1));
        *W(sum + 8) = *W(sum + 8) + 1;
    }
    ARG(2) = sum;
    f_089FAF60(c);
}

/* The difference (the record in r10) is brought up to the usual form: while its fraction is
   short of bit 60 it is doubled and the exponent taken one down. Then it is finished. */
SFA_FUNC(089FB0D4, tail_sum_normalize) {
    gaddr sum = c->r[10];
    uint64_t f = frac_get(sum);
    while (f - 1 < 0x0FFFFFFFFFFFFFFFull) {
        f <<= 1;
        *W(sum + 8) = *W(sum + 8) - 1;
        frac_set(sum, f);
    }
    c->r[8] = (uint32_t)f; c->r[9] = (uint32_t)(f >> 32);
    c->r[2] = *W(sum + 20);
    f_089FB16C(c);
}

/* The two fractions, brought to the same exponent (r11), are added or subtracted into the
   record in r10: r6 is the first's sign, r8 the second's record, r12/r13 and r14/r15 the
   fractions. With the same sign they are added; otherwise the smaller is taken from the larger
   and the sign is that of the larger. */
SFA_FUNC(089FB090, tail_sum_combine) {
    gaddr sum = c->r[10];
    uint32_t sign_a = c->r[6], sign_b = *W(c->r[8] + 4);
    uint64_t fa = c->r[12] | ((uint64_t)c->r[13] << 32), fb = c->r[14] | ((uint64_t)c->r[15] << 32);
    if (sign_a == sign_b) {
        *W(sum + 4) = sign_a;
        *W(sum + 8) = c->r[11];
        frac_set(sum, fa + fb);
        c->r[2] = *W(sum + 20);
        f_089FB16C(c);
        return;
    }
    int64_t d = (int64_t)(sign_a != 0 ? fb - fa : fa - fb);
    c->r[2] = 1;
    if (d < 0) {
        *W(sum + 4) = 1;
        *W(sum + 8) = c->r[11];
        frac_set(sum, (uint64_t)-d);
    } else {
        *W(sum + 8) = c->r[11];
        frac_set(sum, (uint64_t)d);
        *W(sum + 4) = 0;
    }
    f_089FB0D4(c);
}

/* The same, with the first's sign still to be read from its record (r7). */
SFA_FUNC(089FB08C, tail_sum_combine_signed) {
    c->r[6] = *W(c->r[7] + 4);
    f_089FB090(c);
}

/* (a, b, sum): two doubles taken apart are added; the answer is one of the three records, in
   r2. A NaN gives itself; infinity gives itself, unless the other is the opposite infinity (the
   NaN at 0x08A02DB0); zero gives the other, and two zeros a zero that is negative only when
   both are. Otherwise the one with the smaller exponent is moved down to the other's (to nothing
   when they are 64 or more apart) and the fractions are combined. */
SFA_FUNC(089FAF0C, double_parts_add) {
    gaddr a = ARG(0), b = ARG(1), sum = ARG(2);
    c->r[7] = a; c->r[10] = sum; c->r[8] = b;
    uint32_t class_a = *W(a);
    if (class_a < 2) { ARG(2) = a; f_089FAF60(c); return; }
    uint32_t class_b = *W(b);
    if (class_b < 2) { ARG(2) = b; f_089FAF60(c); return; }
    if (class_a == 4) {
        if (class_b == 4 && *W(a + 4) != *W(b + 4)) ARG(2) = 0x08A02DB0u;
        else ARG(2) = a;
        f_089FAF60(c);
        return;
    }
    if (class_b == 4) { ARG(2) = b; f_089FAF60(c); return; }
    if (class_b == 2) {
        if (class_a != 2) { ARG(2) = a; f_089FAF60(c); return; }
        *W(sum) = class_a;
        ARG(2) = sum;
        *W(sum + 4) = *W(a + 4);
        *W(sum + 8) = *W(a + 8);
        *W(sum + 12) = *W(a + 12);
        *W(sum + 16) = *W(a + 16);
        *W(sum + 20) = *W(a + 20);
        *W(sum + 4) = *W(a + 4) & *W(b + 4);
        f_089FAF60(c);
        return;
    }
    if (class_a == 2) { ARG(2) = b; f_089FAF60(c); return; }
    int32_t exp_a = (int32_t)*W(a + 8), exp_b = (int32_t)*W(b + 8);
    uint64_t fa = frac_get(a), fb = frac_get(b);
    int32_t apart = exp_a - exp_b;
    if (apart < 0) apart = -apart;
    int first_signed = 1; /* whether the first's sign is already in r6 */
    if (apart < 64) {
        if (exp_b < exp_a) { fb = shifted_down(fb, (uint32_t)(exp_a - exp_b)); exp_b = exp_a; }
        if (exp_a < exp_b) { fa = shifted_down(fa, (uint32_t)(exp_b - exp_a)); exp_a = exp_b; first_signed = 0; }
    } else if (exp_b < exp_a) {
        fb = 0;
    } else {
        fa = 0;
        exp_a = exp_b;
        first_signed = 0;
    }
    c->r[11] = (uint32_t)exp_a;
    c->r[9] = (uint32_t)exp_b;
    c->r[12] = (uint32_t)fa; c->r[13] = (uint32_t)(fa >> 32);
    c->r[14] = (uint32_t)fb; c->r[15] = (uint32_t)(fb >> 32);
    if (first_signed) { c->r[6] = *W(a + 4); f_089FB090(c); }
    else f_089FB08C(c);
}

/* (a, b as doubles): a + b, in r2/r3. */
SFA_FUNC(089FB254, double_add) {
    add_or_subtract(c, 0, 0x089FB254u);
}

/* (a, b as doubles): a - b, in r2/r3. */
SFA_FUNC(089FB2BC, double_subtract) {
    add_or_subtract(c, 1, 0x089FB2BCu);
}

/* The end of the doubles' multiplication: the record in a0 put together, and its 0xA0 frame's
   registers given back (s1 is not among them). */
SFA_FUNC(089FB3D8, tail_double_multiply_end) {
    gaddr sp = c->r[29];
    f_089FBCC4(c);
    c->r[31] = *W(sp + 148);
    c->r[21] = *W(sp + 144); c->r[20] = *W(sp + 140); c->r[19] = *W(sp + 136);
    c->r[18] = *W(sp + 132); c->r[16] = *W(sp + 128);
    c->r[29] += 0xA0;
}

/* (x as a double): x rounded to a whole number, in r2/r3, the way the processor rounds (to the
   nearest, a tie to the even one): 2 to the power 52, with x's sign, is added and taken away
   again, after the bits below a half are gathered into one so the first sum cannot round
   twice. Whole numbers, zeros and infinity come back as they are, and a NaN as x + x. A 0x40
   frame keeping s0..s3. */
SFA_FUNC(089F9CC0, double_round) {
    uint32_t s0 = c->r[16], s1 = c->r[17], s2 = c->r[18], s3 = c->r[19], ra = c->r[31];
    c->r[29] -= 0x40;
    gaddr sp = c->r[29];
    uint32_t lo = ARG(0), hi = ARG(1);
    *W(sp + 4) = hi; *W(sp) = lo;
    uint32_t i0 = hi, i1 = lo;
    int32_t j0 = (int32_t)((hi >> 20) & 0x7FF) - 0x3FF;
    *W(sp + 40) = s0;
    uint32_t negative = hi >> 31;
    c->r[16] = negative;
    c->r[3] = hi; c->r[2] = lo;
    *W(sp + 44) = s1; *W(sp + 48) = s2; *W(sp + 52) = s3; *W(sp + 56) = ra;
    const gaddr two52 = 0x08AD8E60u + (negative << 3);
    if (j0 < 20) {
        if (j0 < 0) {
            c->r[17] = 0x7FFFFFFFu;
            if (((i0 & 0x7FFFFFFFu) | i1) == 0) goto done;
            i1 |= i0 & 0x000FFFFFu;
            i0 &= 0xFFFE0000u;
            i0 |= ((i1 | (0 - i1)) >> 12) & 0x00080000u;
            *W(sp + 12) = hi; *W(sp + 8) = lo; *W(sp + 12) = i0;
            c->r[19] = *W(two52 + 4); c->r[18] = *W(two52);
            ARG(3) = *W(sp + 12); ARG(2) = *W(sp + 8); ARG(1) = c->r[19]; ARG(0) = c->r[18];
            f_089FB254(c);
            ARG(1) = c->r[3]; ARG(3) = c->r[19]; ARG(2) = c->r[18]; ARG(0) = c->r[2];
            f_089FB2BC(c);
            *W(sp + 20) = c->r[3]; *W(sp + 16) = c->r[2];
            *W(sp + 28) = c->r[3]; *W(sp + 24) = c->r[2];
            *W(sp + 28) = (*W(sp + 20) & 0x7FFFFFFFu) | (negative << 31);
            c->r[3] = *W(sp + 28); c->r[2] = *W(sp + 24);
            goto done;
        }
        uint32_t i = (uint32_t)(0x000FFFFF >> (j0 & 31));
        if (((i0 & i) | i1) == 0) goto done;
        i >>= 1;
        c->r[17] = *W(two52 + 4); c->r[16] = *W(two52);
        if (((i0 & i) | i1) != 0) {
            if (j0 == 19) i1 = 0x40000000u;
            else i0 = (i0 & ~i) | (uint32_t)(0x00020000 >> (j0 & 31));
        }
    } else {
        if (j0 >= 52) {
            if (j0 == 0x400) {
                ARG(1) = hi; ARG(3) = hi; ARG(0) = lo; ARG(2) = lo;
                f_089FB254(c);
            }
            goto done;
        }
        uint32_t i = 0xFFFFFFFFu >> ((j0 - 20) & 31);
        if ((i1 & i) == 0) goto done;
        i >>= 1;
        c->r[17] = *W(two52 + 4); c->r[16] = *W(two52);
        if ((i1 & i) != 0) i1 = (i1 & ~i) | (0x40000000u >> ((j0 - 20) & 31));
    }
    *W(sp + 36) = i0; *W(sp + 32) = i1;
    ARG(3) = *W(sp + 36); ARG(2) = *W(sp + 32); ARG(1) = c->r[17]; ARG(0) = c->r[16];
    f_089FB254(c);
    ARG(1) = c->r[3]; ARG(3) = c->r[17]; ARG(0) = c->r[2]; ARG(2) = c->r[16];
    f_089FB2BC(c);
done:
    c->r[16] = s0; c->r[17] = s1; c->r[18] = s2; c->r[19] = s3; c->r[31] = ra; c->r[29] += 0x40;
}

#include "../guest_mem.h"


void f_089FB3D8(Cpu *c);
void f_089FBF64(Cpu *c);
void f_089FC0A4(Cpu *c);
void f_089FB330(Cpu *c); void f_089FB4B4(Cpu *c); void f_089FB4DC(Cpu *c); void f_089FB5E4(Cpu *c); void f_089FB614(Cpu *c); void f_089FB8CC(Cpu *c); void f_089FC080(Cpu *c); void f_089FC110(Cpu *c); void f_089FC1C0(Cpu *c);



static uint64_t pair(const Cpu *c, int lo) { return c->r[lo] | ((uint64_t)c->r[lo + 1] << 32); }

static void set_pair(Cpu *c, int lo, uint64_t v) { c->r[lo] = (uint32_t)v; c->r[lo + 1] = (uint32_t)(v >> 32); }

/* The answer is one of the two records as it is, with the sign the two signs give: the frame's
   end puts it together. */
static void give_signed(Cpu *c, gaddr rec, gaddr a, gaddr b) {
    *W(rec + 4) = (*W(a + 4) ^ *W(b + 4)) != 0;
    ARG(0) = rec;
    f_089FB3D8(c);
}

/* The rest of the multiplication. The records are in r13 (a), r16 (b) and r12 (the product).
   Entered at
     0x089FB4B4  with the four partial products: bh*ah in r20/r21, the middle sum bl*ah + bh*al
                 in r14/r15 (its carry, as 2^32, in r18/r19) and bl*al in r6/r7;
     0x089FB4DC  with the low half of the product in r24/r25 and the carries in r18/r19;
     0x089FB5E4  in the loop that brings the high half (r10/r11) up to bit 60, the low half
                 (r8/r9) still to move;
     0x089FB614  with the fraction (r10/r11) finished.
   The high half of the 128-bit product is the fraction: it is moved down to bit 60 (a low half
   that loses a set bit gets its top bit set, a sticky bit, but is not moved otherwise) or up to
   it (taking the low half's top bit each time), with the exponent following. Only an exact half
   in the lowest byte is settled here (up when bit 8 is set or anything is left in the low half,
   to the even one otherwise); the packing rounds the rest. */
static void mul_rest(Cpu *c, uint32_t from) {
    gaddr a = c->r[13], b = c->r[16], prod = c->r[12];
    uint64_t high, low;
    int32_t exp;
    if (from == 0x089FB5E4u) {
        high = pair(c, 10); low = pair(c, 8);
        exp = (int32_t)*W(prod + 8);
        goto move_low;
    }
    if (from == 0x089FB614u) {
        high = pair(c, 10);
        goto store;
    }
    if (from == 0x089FB4B4u) {
        uint64_t middle = pair(c, 14), last = pair(c, 6), carries = pair(c, 18);
        uint64_t sum = last + (middle << 32);
        if (sum < last) carries++;
        set_pair(c, 24, sum);
        set_pair(c, 18, carries);
    }
    low = pair(c, 24);
    high = pair(c, 18) + pair(c, 20) + c->r[15];
    exp = (int32_t)(*W(a + 8) + *W(b + 8) + 4);
    *W(prod + 8) = (uint32_t)exp;
    *W(prod + 4) = (*W(a + 4) ^ *W(b + 4)) != 0;
    if ((uint32_t)(high >> 32) > 0x1FFFFFFFu) {
        do {
            int dropped = (int)(high & 1);
            high >>= 1;
            *W(prod + 8) = (uint32_t)++exp;
            if (dropped) low = (low >> 1) | 0x8000000000000000ull;
        } while ((uint32_t)(high >> 32) > 0x1FFFFFFFu);
    }
    if ((uint32_t)(high >> 32) <= 0x0FFFFFFFu) {
        do {
            high <<= 1;
            *W(prod + 8) = (uint32_t)--exp;
            if ((int32_t)(low >> 32) < 0) high |= 1;
        move_low:
            low <<= 1;
        } while ((uint32_t)(high >> 32) <= 0x0FFFFFFFu);
    }
    if ((high & 0xFF) == 0x80 && ((high & 0x100) != 0 || low != 0)) high += 0x80;
store:
    *W(prod + 16) = (uint32_t)high;
    *W(prod + 20) = (uint32_t)(high >> 32);
    c->r[2] = 3;
    *W(prod) = 3;
    ARG(0) = prod;
    f_089FB3D8(c);
}

/* (a, b): two doubles taken apart are compared, in r2: 1 when a > b, -1 when a < b, 0 when
   equal (two zeros are equal whatever their signs), and 1 when either is a NaN. */
static int32_t parts_compare(gaddr a, gaddr b) {
    uint32_t class_a = *W(a);
    if (class_a < 2) return 1;
    uint32_t class_b = *W(b);
    if (class_b < 2) return 1;
    uint32_t sign_a = *W(a + 4), sign_b = *W(b + 4);
    if (class_a == 4 && class_b == 4) return (int32_t)(sign_b - sign_a);
    if (class_a == 4) return sign_a == 0 ? 1 : -1;
    if (class_b == 4) return sign_b == 0 ? -1 : 1;
    if (class_a == 2) return class_b == 2 ? 0 : (sign_b == 0 ? -1 : 1);
    if (class_b == 2) return sign_a == 0 ? 1 : -1;
    int32_t larger = sign_a == 0 ? 1 : -1;   /* what a larger a (in size) means */
    if (sign_a != sign_b) return larger;
    int32_t exp_a = (int32_t)*W(a + 8), exp_b = (int32_t)*W(b + 8);
    if (exp_a > exp_b) return larger;
    if (exp_a < exp_b) return -larger;
    uint64_t frac_a = *W(a + 16) | ((uint64_t)*W(a + 20) << 32);
    uint64_t frac_b = *W(b + 16) | ((uint64_t)*W(b + 20) << 32);
    if (frac_a > frac_b) return larger;
    if (frac_a < frac_b) return -larger;
    return 0;
}

/* (a, b as doubles): a * b, in r2/r3. Both are taken apart in a 0xA0 frame (a at +0, b at +0x20,
   the product at +0x40) that keeps s0 and s2..s5; the frame's end gives them back. A NaN gives
   itself, infinity times zero the NaN at 0x08A02DB0, and otherwise an infinity or a zero gives
   itself, each with the sign of the product. Two numbers are multiplied as four 32 x 32 bit
   products. */
SFA_FUNC(089FB330, double_multiply) {
    c->r[29] -= 0xA0;
    gaddr sp = c->r[29];
    c->r[2] = ARG(0); c->r[3] = ARG(1);
    *W(sp + 128) = c->r[16];
    *W(sp + 96) = ARG(0); *W(sp + 100) = ARG(1);
    *W(sp + 148) = c->r[31];
    *W(sp + 112) = ARG(2); *W(sp + 116) = ARG(3);
    *W(sp + 144) = c->r[21]; *W(sp + 140) = c->r[20]; *W(sp + 136) = c->r[19]; *W(sp + 132) = c->r[18];
    gaddr a = sp, b = sp + 0x20, prod = sp + 0x40;
    c->r[16] = b;
    ARG(0) = sp + 0x60; ARG(1) = a;
    f_089FBF64(c);
    ARG(0) = sp + 0x70; ARG(1) = b;
    f_089FBF64(c);
    c->r[13] = a; c->r[12] = prod;
    uint32_t class_a = *W(a), class_b = *W(b);
    if (class_a < 2) { give_signed(c, a, a, b); return; }
    if (class_b < 2) { give_signed(c, b, a, b); return; }
    if (class_a == 4) {
        if (class_b == 2) { ARG(0) = 0x08A02DB0u; f_089FB3D8(c); }
        else give_signed(c, a, a, b);
        return;
    }
    if (class_b == 4) {
        if (class_a == 2) { ARG(0) = 0x08A02DB0u; f_089FB3D8(c); }
        else give_signed(c, b, a, b);
        return;
    }
    if (class_a == 2) { give_signed(c, a, a, b); return; }
    if (class_b == 2) { give_signed(c, b, a, b); return; }

    uint32_t al = *W(a + 16), ah = *W(a + 20), bl = *W(b + 16), bh = *W(b + 20);
    uint64_t lo_hi = (uint64_t)bl * ah, hi_lo = (uint64_t)bh * al;
    uint64_t middle = lo_hi + hi_lo;
    set_pair(c, 18, middle < hi_lo ? 0x100000000ull : 0);
    set_pair(c, 20, (uint64_t)bh * ah);
    set_pair(c, 14, middle);
    uint64_t last = (uint64_t)bl * al;
    c->hi = (uint32_t)(last >> 32); c->lo = (uint32_t)last;
    set_pair(c, 6, last);
    c->r[10] = 0;
    mul_rest(c, 0x089FB4B4u);
}

SFA_FUNC(089FB4B4, tail_multiply_low_half) { mul_rest(c, 0x089FB4B4u); }

SFA_FUNC(089FB4DC, tail_multiply_high_half) { mul_rest(c, 0x089FB4DCu); }

SFA_FUNC(089FB5E4, tail_multiply_normalize) { mul_rest(c, 0x089FB5E4u); }

SFA_FUNC(089FB614, tail_multiply_store) { mul_rest(c, 0x089FB614u); }

SFA_FUNC(089FC080, double_parts_compare) {
    ARG(0) = (uint32_t)parts_compare(ARG(0), ARG(1));
    f_089FC0A4(c);
}

/* Two ends of the comparison: the answer in r4 is turned round when the sign in r3 (or r6) is
   clear, to the one in r2. */
SFA_FUNC(089FC110, tail_compare_by_r3) {
    if (c->r[3] == 0) ARG(0) = c->r[2];
    f_089FC0A4(c);
}

SFA_FUNC(089FC1C0, tail_compare_by_r6) {
    if (c->r[6] == 0) ARG(0) = c->r[2];
    f_089FC0A4(c);
}

/* (a, b as doubles): a compared with b, in r2 (see parts_compare). A 0x70 frame keeping s0. */
SFA_FUNC(089FB8CC, double_compare) {
    c->r[29] -= 0x70;
    gaddr sp = c->r[29];
    c->r[3] = ARG(1); c->r[2] = ARG(0);
    *W(sp + 96) = c->r[16];
    *W(sp + 100) = c->r[31];
    *W(sp + 64) = ARG(0); *W(sp + 68) = ARG(1);
    *W(sp + 80) = ARG(2); *W(sp + 84) = ARG(3);
    c->r[16] = sp + 0x20;
    ARG(0) = sp + 0x40; ARG(1) = sp;
    f_089FBF64(c);
    ARG(0) = sp + 0x50; ARG(1) = sp + 0x20;
    f_089FBF64(c);
    ARG(1) = sp + 0x20; ARG(0) = sp;
    f_089FC080(c);
    c->r[31] = *W(sp + 100);
    c->r[16] = *W(sp + 96);
    c->r[29] += 0x70;
}
