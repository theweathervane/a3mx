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
void f_088071E4(Cpu *c); void f_088215C4(Cpu *c); void f_08861848(Cpu *c); void f_0886E294(Cpu *c);
void f_0887FD2C(Cpu *c); void f_08882E94(Cpu *c); void f_08883B08(Cpu *c); void f_0894DD64(Cpu *c);
void f_0895FBA8(Cpu *c); void f_0895FC34(Cpu *c); void f_0895FCC4(Cpu *c); void f_089600F4(Cpu *c);
void f_08960130(Cpu *c); void f_089E8324(Cpu *c); void f_089E9588(Cpu *c); void f_089E9694(Cpu *c);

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

/* (sample, out, state, odd): one ADPCM encode step. The difference of the 16-bit sample from the
 * state's prediction (+0) is quantised against the step size of the state's index (+4, table
 * 0x08A02FD8) into the code bits 8 (sign), 4, 2 and 1; the 1 bit and the rest of the step are the
 * tail 0x088071E4. Here the 1 bit is clear: the prediction moves by the accumulated step and is
 * clamped to 16 bits, the index moves by the 0x08A02F98 table (0..88), and the code goes into the
 * low nibble of *out (odd) or the high one. */
SFA_FUNC(08807164, adpcm_encode_step) {
    uint32_t st = c->r[6];
    c->r[8] = *B(st + 4);
    c->r[10] = *W(st);
    c->r[12] = *W(0x08A02FD8u + (c->r[8] << 2));
    c->r[9] = (c->r[8] << 2);
    int32_t diff = S16(ARG(0)) - (int32_t)c->r[10];
    ARG(0) = 0;
    c->r[11] = (uint32_t)((int32_t)c->r[12] >> 1);
    if (diff < 0) { ARG(0) = 8; diff = -diff; }
    c->r[9] = 0;
    c->r[2] = (uint32_t)((int32_t)c->r[12] >> 3);
    c->r[13] = diff < (int32_t)c->r[12];
    if (c->r[13] == 0) {
        c->r[9] = 4;
        diff -= (int32_t)c->r[12];
        c->r[2] += c->r[12];
    }
    c->r[12] = c->r[11];
    c->r[13] = diff < (int32_t)c->r[12];
    c->r[11] = (uint32_t)((int32_t)c->r[12] >> 1);
    if (c->r[13] == 0) {
        c->r[9] |= 2;
        diff -= (int32_t)c->r[12];
        c->r[2] += c->r[12];
    }
    c->r[3] = diff < (int32_t)c->r[11];
    if (c->r[3] == 0) { f_088071E4(c); return; }

    if (ARG(0) == 0) c->r[10] += c->r[2];
    else c->r[10] -= c->r[2];
    c->r[11] = c->r[10];
    c->r[2] = 0x7FFF < (int32_t)c->r[11];
    c->r[10] = (int32_t)c->r[10] < -32768;
    if (c->r[2] != 0) c->r[11] = 0x7FFF;
    else if (c->r[10] != 0) c->r[11] = 0xFFFF8000u;
    uint32_t code = c->r[9] | ARG(0);
    ARG(0) = code;
    c->r[10] = 0x08A02F98u;
    c->r[9] = *W(0x08A02F98u + (code << 2));
    int32_t idx = (int32_t)c->r[8] + (int32_t)c->r[9];
    if (idx < 0) idx = 0;
    c->r[9] = idx < 89;
    if (idx >= 89) idx = 0x58;
    c->r[8] = (uint32_t)idx;
    if (c->r[7] != 0) {
        c->r[7] = (uint32_t)S8(c->r[5]);
        ARG(0) = c->r[7] | (code & 0xF);
    } else ARG(0) = (code << 4) & 0xF0;
    *B(c->r[5]) = (uint8_t)ARG(0);
    *W(st) = c->r[11];
    *B(st + 4) = (uint8_t)c->r[8];
}

/* (x): 0x08861848, then the +77 event bits: 1 clear with +237 set takes the +573 hit sound from
 * the 0x08A7912C table (by 0x0886E294's pick, or +194 with +81 clear; +237 / +594 cleared); 2
 * spawns effect (0x28, 0x66) by 0x0887FD2C; 4 pushes +18 by +76 toward the facing +11; 8 steps
 * on with the +194 speeds of 0x08A79130 (+96 / +104, +100 the high half of x) and 0x0894DD64.
 * Each bit is cleared as it is taken (2 and 4). */
SFA_FUNC(0894AFD8, move_event_bits) {
    uint32_t x = frame_x_in(c);
    call_x(c, x, f_08861848, 0x0894AFECu);
    uint32_t f = (uint32_t)S8(x + 77);
    c->r[5] = f & 2;
    if (!(f & 1) && S8(x + 237) != 0) {
        call_x(c, x, f_0886E294, 0x0894B010u);
        c->r[6] = (uint32_t)S8(x + 81);
        f = (uint32_t)S8(x + 77);
        uint32_t k = c->r[6] == 0 ? (uint32_t)S8(x + 194) : c->r[2];
        c->r[6] = 0x08A7912Cu;
        c->r[5] = (uint32_t)S8(k + 0x08A7912Cu);
        *B(x + 237) = 0;
        *B(x + 573) = (uint8_t)c->r[5];
        *B(x + 594) = 0;
        c->r[5] = f & 2;
    }
    c->r[5] = f & 4;
    if (f & 2) {
        *B(x + 77) = (uint8_t)(f & 0xFD);
        c->r[5] = 0x28; c->r[6] = 0x66;
        call_x(c, x, f_0887FD2C, 0x0894B064u);
        f = (uint32_t)S8(x + 77);
        c->r[5] = f & 4;
    }
    if (c->r[5] != 0) {
        *B(x + 77) = (uint8_t)(f & 0xFB);
        c->r[7] = *B(x + 11);
        c->r[6] = (uint32_t)S8(x + 76);
        f = (uint32_t)S8(x + 77);
        c->r[5] = (uint32_t)S16(x + 18);
        c->r[5] = c->r[7] != 0 ? c->r[5] + c->r[6] : c->r[5] - c->r[6];
        *H(x + 18) = (uint16_t)c->r[5];
    }
    ARG(0) = f & 8;
    if (ARG(0) != 0) {
        *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
        uint32_t t = 0x08A79130u + ((uint32_t)S8(x + 194) << 3);
        c->r[6] = *W(x + 16);
        *W(x + 96) = *W(t);
        *W(x + 104) = *W(t + 4);
        c->r[5] = 0xFFFF0000u;
        *W(x + 100) = c->r[6] & c->r[5];
        call_x(c, x, f_0894DD64, 0x0894B0FCu);
    }
    frame_x_out(c);
}

/* Tail of a sprite draw in its parent's 0x20 frame (t1 the sprite, t0/t2/t4/t5 the stacked
 * arguments): the draw by kind 0x089E9694 with the sprite's +24 kind, +40 / +44 origin, the
 * size +48 - +40 + 1 by +52 - +44 + 1, +72 / +76 and +80 stacked; then the frame pops
 * (0x089E8324). */
SFA_FUNC(089E832C, sprite_draw_tail_b) {
    uint32_t o = c->r[7], sp = c->r[29];
    c->r[10] = *W(o + 80);
    c->r[8] = *W(o + 40);
    c->r[2] = *W(o + 48);
    c->r[9] = *W(o + 44);
    c->r[15] = *W(o + 52);
    *W(sp) = c->r[10];
    ARG(0) = o;
    c->r[11] = c->r[2] - c->r[8];
    *W(sp + 4) = c->r[12];
    c->r[7] = c->r[15] - c->r[9];
    c->r[8] = c->r[11] + 1;
    *W(sp + 8) = c->r[14];
    c->r[9] = c->r[7] + 1;
    *W(sp + 12) = c->r[13];
    c->r[5] = *W(o + 24);
    c->r[6] = *W(o + 40);
    c->r[7] = *W(o + 44);
    c->r[10] = *W(o + 72);
    c->r[11] = *W(o + 76);
    c->r[31] = 0x089E837Cu; f_089E9694(c);
    c->r[31] = *W(c->r[29] + 16);
    f_089E8324(c);
}

/* (x, parent): an effect that follows its parent. Step 0 (+5) waits: with the parent's +77 clear
 * it sits on the parent (+18, the floor +132 as +22, the facing +11 turned round) offset by the
 * parent's +296 frame entry in the +112 table (dx toward the facing, dy, a facing flip, +84),
 * then 0x08883B08; once +77 is set it steps on and flies off (+96 0xC0000 against the facing,
 * +100 0x38000, +108 -0x5800 gravity). Then 0x088215C4. Later steps fly (x / y by the speeds,
 * the speeds by +104 / +108) and run 0x08882E94. */
static void follow_parent_run(Cpu *c, uint32_t base) {
    uint32_t p = c->r[5];
    c->r[6] = p;
    uint32_t x = frame_x_in(c);
    c->r[5] = *B(x + 5);
    ARG(0) = p;
    if (c->r[5] == 0) {
        c->r[6] = (uint32_t)S8(p + 77);
        c->r[5] = 1;
        if (c->r[6] != 0) {
            *B(x + 5) = 1;
            c->r[5] = *B(p + 11) != 0 ? 0xFFF40000u : 0xC0000u;
            *W(x + 96) = c->r[5];
            *W(x + 104) = 0;
            c->r[4] = 0x38000;
            c->r[5] = 0xFFFFA800u;
            *W(x + 100) = c->r[4];
            *W(x + 108) = c->r[5];
        } else {
            *H(x + 18) = (uint16_t)S16(p + 18);
            *H(x + 22) = (uint16_t)S16(p + 132);
            *B(x + 11) = (uint8_t)(*B(p + 11) ^ 1);
            c->r[7] = *B(*W(p + 296) + 8);
            c->r[5] = x + 0x70;
            if (c->r[7] != 0) {
                uint32_t e = *W(x + 112) + (c->r[7] << 3);
                int32_t dx = S16(e);
                if (*B(p + 11) != 0) dx = -dx;
                c->r[8] = (uint32_t)S16(x + 18);
                c->r[9] = (uint32_t)S16(x + 22);
                *H(x + 18) = (uint16_t)(c->r[8] + (uint32_t)dx);
                *H(x + 22) = (uint16_t)(c->r[9] + (uint32_t)S16(e + 2));
                *B(x + 11) = (uint8_t)(*B(p + 11) ^ (uint32_t)S16(e + 4));
                c->r[5] = (uint32_t)S16(e + 6);
                c->r[6] = e + 6;
                c->r[7] = e + 2;
                *H(x + 84) = (uint16_t)c->r[5];
                call_x(c, x, f_08883B08, base + 0xC0);
            }
        }
        call_x(c, x, f_088215C4, base + 0x100);
    } else {
        uint32_t vx = *W(x + 96), vy = *W(x + 100);
        c->r[7] = *W(x + 20);
        *W(x + 16) += vx;
        *W(x + 96) = vx + *W(x + 104);
        c->r[5] = vy;
        c->r[6] = c->r[7] + vy;
        *W(x + 20) = c->r[6];
        *W(x + 100) = vy + *W(x + 108);
        call_x(c, x, f_08882E94, base + 0x148);
    }
    frame_x_out(c);
}
SFA_FUNC(088829FC, follow_parent_a) { follow_parent_run(c, 0x088829FCu); }
SFA_FUNC(088834D8, follow_parent_b) { follow_parent_run(c, 0x088834D8u); }

/* (x): a thrown object tied to its owner +92. After 0x08861848, +123 picks: negative ends it
 * (0x0895FBA8); positive starts the bounce (+591 -1, +836 0xFF, +840 2, +123 0, the owner's +127
 * from the height over the floor / 16 + 16) and counts +83 down, ending at -1 by 0x0895FC34.
 * Without +836 the +828 timer runs and at 0 turns +78 one step toward 0x089600F4's pick (then
 * 0x08960130). Then x / y move by +96 / +100 and 0x0895FCC4 runs. A 0x20 frame keeping s0 / s1. */
SFA_FUNC(0895F644, thrown_by_owner) {
    c->r[29] -= 0x20;
    uint32_t sp = c->r[29];
    *W(sp + 16) = c->r[16];
    *W(sp + 20) = c->r[17];
    *W(sp + 24) = c->r[31];
    uint32_t x = ARG(0);
    c->r[16] = x;
    uint32_t owner = *W(x + 92);
    c->r[17] = owner;
    c->r[31] = 0x0895F660u; f_08861848(c);
    int32_t pick = S8(x + 123);
    if (pick < 0) {
        ARG(0) = x; c->r[31] = 0x0895F674u; f_0895FBA8(c);
        goto out;
    }
    if (pick != 0) {
        c->r[5] = 0xFF;
        *B(x + 591) = 0xFF;
        *W(x + 836) = 0xFF;
        *W(x + 840) = 2;
        *B(x + 123) = 0;
        c->r[5] = (uint32_t)S16(x + 132);
        *B(owner + 127) = (uint8_t)(((S16(owner + 22) - (int32_t)c->r[5]) >> 4) + 0x10);
        c->r[6] = x + 0x52;
        int32_t t = S8(x + 83) - 1;
        c->r[5] = (uint32_t)t << 24;
        *B(x + 83) = (uint8_t)t;
        if ((int8_t)t < 0) {
            ARG(0) = x; c->r[31] = 0x0895F6FCu; f_0895FC34(c);
            goto out;
        }
    }
    if (*W(x + 836) == 0) {
        uint32_t t = *W(x + 828) - 1;
        *W(x + 828) = t;
        if (t == 0) {
            c->r[17] = (uint32_t)S8(x + 78);
            ARG(0) = x; c->r[31] = 0x0895F728u; f_089600F4(c);
            uint32_t want = c->r[2];
            c->r[5] = want;
            if (c->r[17] != (want & 0xFF)) {
                int32_t cur = S8(x + 78);
                c->r[5] = (int32_t)want < cur;
                *B(x + 78) = (uint8_t)(c->r[5] != 0 ? cur - 1 : cur + 1);
                c->r[5] = (uint32_t)S8(x + 78);
                ARG(0) = x; c->r[31] = 0x0895F76Cu; f_08960130(c);
            }
        }
    }
    c->r[6] = *W(x + 20);
    c->r[5] = *W(x + 100);
    *W(x + 16) += *W(x + 96);
    *W(x + 20) = c->r[6] + c->r[5];
    ARG(0) = x; c->r[31] = 0x0895F794u; f_0895FCC4(c);
out:
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[31] = *W(sp + 24);
    c->r[29] += 0x20;
}

/* Fragment of a list draw (s0 the list context, a1 the kind, t4 the colour, t0 the depth): a
 * vertex strip of n entries (16, or 32 for kind 3) is put inline in the display list behind a
 * base / jump pair (0x10 base, 0x08 jump over it); each entry is the colour word, u (column
 * (i / 2 + i % 2) << 6, << 5 for kind 3), v ((i % 2) * 17 << 4) and the depth. The draw goes on
 * at 0x089E9588 with a2 the new list end. */
SFA_FUNC(089E94E4, list_strip_inline) {
    int wide = c->r[5] == 3;
    int n = wide ? 32 : 16, ushift = wide ? 5 : 6;
    c->r[3] = 0xFF0000;
    uint32_t p = *W(c->r[16] + 8);
    uint32_t end = p + 8 + (uint32_t)n * 12;
    *W(c->r[16] + 8) = end;
    *W(p) = 0x10000000u | (((end >> 24) & 0xF) << 16);
    *W(p + 4) = 0x08000000u | (end & 0xFFFFFF);
    uint32_t v = p + 8;
    uint32_t half = 0, odd = 0, u = 0, vv = 0;
    for (int i = 0; i < n; i++, v += 12) {
        half = (uint32_t)(i / 2);
        odd = (uint32_t)(i % 2);
        u = (half + odd) << ushift;
        vv = (odd * 17) << 4;
        *H(v + 4) = (uint16_t)u;
        *H(v + 6) = (uint16_t)vv;
        *W(v) = c->r[12];
        *H(v + 8) = (uint16_t)c->r[8];
    }
    c->r[4] = half << 1;
    c->r[5] = v;
    c->r[7] = (uint32_t)n;
    c->r[9] = p + 8;
    c->r[14] = 0;
    c->r[15] = u;
    c->r[2] = vv;
    c->r[24] = wide ? odd * 17 : half + odd;
    c->r[25] = wide ? half + odd : odd * 17;
    c->r[6] = *W(c->r[16] + 8);
    f_089E9588(c);
}

/* (out, in, hist1, hist2): one 16-byte ADPCM block decoded to 28 samples. The header byte gives
 * the shift (low nibble) and the filter (high nibble; coefficients at 0x08A02878 +f and +f + 5),
 * the flag byte is returned; flag 7 (end) decodes nothing. Each sample is the nibble scaled by
 * the shift plus the filtered history, >> 6 and clamped to 16 bits. A 0x20 frame keeping
 * s0..s4. */
SFA_FUNC(089EBC5C, adpcm_decode_block) {
    c->r[29] -= 0x20;
    uint32_t sp = c->r[29];
    *W(sp + 16) = c->r[20];
    *W(sp + 12) = c->r[19];
    *W(sp + 8) = c->r[18];
    *W(sp + 4) = c->r[17];
    *W(sp) = c->r[16];
    uint32_t out = ARG(0), in = c->r[5], h1p = c->r[6], h2p = c->r[7];
    c->r[15] = in; c->r[19] = h1p; c->r[20] = h2p;
    c->r[2] = 0x08A02878u;
    c->r[12] = 2;
    uint32_t head = *B(in);
    c->r[17] = *B(in + 1);
    c->r[10] = *W(h2p);
    c->r[9] = *W(h1p);
    c->r[8] = (uint32_t)((int32_t)head >> 4) + 0x08A02878u;
    c->r[6] = 7;
    c->r[5] = head & 0xF;
    c->r[14] = (uint32_t)S8(c->r[8] + 5);
    c->r[13] = (uint32_t)S8(c->r[8]);
    c->r[3] = 7;
    if (c->r[17] != 7) {
        uint32_t shift = c->r[5];
        int32_t k0 = (int32_t)c->r[13], k1 = (int32_t)c->r[14];
        c->r[16] = 14 - shift;
        c->r[24] = shift + 10;
        c->r[25] = 0x7FFF;
        c->r[18] = 0xFFFFFFF0u;
        int32_t h1 = (int32_t)c->r[9], h2 = (int32_t)c->r[10];
        int64_t last = 0;
        uint32_t o = out;
        for (int k = 0; k < 14; k++) {
            int32_t b = S8(in + 2 + k);
            int32_t lo = (int32_t)((uint32_t)b << 28) >> (c->r[24] & 31);
            int32_t hi = (int32_t)((uint32_t)(b & -16) << (c->r[16] & 31));
            int32_t s1 = (int32_t)((uint32_t)lo + (uint32_t)(h1 * k0) + (uint32_t)(h2 * k1)) >> 6;
            if (s1 > 0x7FFF) s1 = 0x7FFF;
            if (s1 < -32768) s1 = -32768;
            *H(o) = (uint16_t)s1;
            last = (int64_t)s1 * k0;
            int32_t s2 = (int32_t)((uint32_t)hi + (uint32_t)last + (uint32_t)(h1 * k1)) >> 6;
            if (s2 > 0x7FFF) s2 = 0x7FFF;
            if (s2 < -32768) s2 = -32768;
            *H(o + 2) = (uint16_t)s2;
            o += 4;
            h2 = s1;
            h1 = s2;
        }
        c->lo = (uint32_t)last; c->hi = (uint32_t)(last >> 32);
        c->r[4] = (uint32_t)h1; c->r[9] = (uint32_t)h1;
        c->r[5] = (uint32_t)h2; c->r[10] = (uint32_t)h2;
        c->r[6] = 0x7FFF; c->r[7] = 0xFFFF8000u;
        c->r[8] = o; c->r[11] = 0xFFFFFFFFu; c->r[12] = 16;
        *W(h1p) = (uint32_t)h1;
        c->r[3] = c->r[17];
        *W(h2p) = (uint32_t)h2;
    }
    c->r[20] = *W(sp + 16);
    c->r[19] = *W(sp + 12);
    c->r[18] = *W(sp + 8);
    c->r[17] = *W(sp + 4);
    c->r[16] = *W(sp);
    c->r[2] = c->r[3];
    c->r[29] += 0x20;
}
