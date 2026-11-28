/* The library's own arithmetic for doubles, continued: multiplication and comparison. A double
   taken apart is the record of batch_float435.c: +0 its class (0 and 1 a NaN, 2 zero, 3 a
   number, 4 infinity), +4 its sign, +8 its exponent, +16 its fraction (64 bits, the top bit of a
   number at bit 60). Only the library's number formatting and its other maths call these, and no
   scenario reaches them; the differential test checks them against the originals.

   The multiplication is one routine in the original with places inside it that the analysis
   took for functions of their own (each is entered only by falling into it); here it is written
   once, as mul_rest with the place it is entered at, and each place is a one-line function.
 */
#include "step.h"
#include "../guest_mem.h"

void f_089FBF64(Cpu *c); void f_089FB3D8(Cpu *c); void f_089FC0A4(Cpu *c);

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
    c->r[31] = 0x089FB374u; f_089FBF64(c);
    ARG(0) = sp + 0x70; ARG(1) = b;
    c->r[31] = 0x089FB380u; f_089FBF64(c);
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
    c->r[31] = 0x089FB900u; f_089FBF64(c);
    ARG(0) = sp + 0x50; ARG(1) = sp + 0x20;
    c->r[31] = 0x089FB90Cu; f_089FBF64(c);
    ARG(1) = sp + 0x20; ARG(0) = sp;
    c->r[31] = 0x089FB918u; f_089FC080(c);
    c->r[31] = *W(sp + 100);
    c->r[16] = *W(sp + 96);
    c->r[29] += 0x70;
}
