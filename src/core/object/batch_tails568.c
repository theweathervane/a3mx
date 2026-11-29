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
void f_089EBC5C(Cpu *c); void f_089EBE24(Cpu *c); void f_089EBE28(Cpu *c); void f_089EBE88(Cpu *c);
void f_089FB254(Cpu *c); void f_089FB8CC(Cpu *c);

/* lo / hi of ch * 0x4C, the voice table's stride. */
static uint32_t voice_off(Cpu *c, uint32_t ch) {
    int64_t m = (int64_t)(int32_t)ch * 0x4C;
    c->lo = (uint32_t)m; c->hi = (uint32_t)((uint64_t)m >> 32);
    return c->lo;
}
/* 16 bytes of the voice's sample data into the block buffer; the copy's registers left as the
 * original's loop leaves them (count, flag, source, dest). */
static void voice_copy16(Cpu *c, uint32_t src, uint32_t dst, int rn, int rflag, int rbyte, int rsrc, int rdst) {
    for (int i = 0; i < 16; i++) { c->r[rbyte] = *B(src + i); *B(dst + i) = (uint8_t)c->r[rbyte]; }
    c->r[rn] = 16; c->r[rflag] = 0; c->r[rsrc] = src + 16; c->r[rdst] = dst + 16;
}
/* (ch, out): a voice's next 16-byte ADPCM block. The 0x70-byte output clears, then by the
 * voice's mode (+24 of its 0x08E72AE4 entry; +0 the data, +4 the length, +32 the read position,
 * +16 the loop start): mode 2 / 1 copy the block at the position into the buffer 0x08E72FB0 (1
 * loops back to +16 at the end) for the decode 0x089EBE88; mode 0 decodes it here
 * (0x089EBC5C into the history pair at 0x08E72B14) and moves on 16. Past the end the voice
 * stops (+28 / +32 0, 0x089EBE24). Opens the 0x10 frame (s0, s1, ra) its tails pop. */
SFA_FUNC(089EBDA0, voice_next_block) {
    uint32_t ch = ARG(0), out = c->r[5];
    c->r[3] = 0x4C;
    uint32_t off = voice_off(c, ch);
    c->r[29] -= 0x10;
    uint32_t sp = c->r[29];
    *W(sp + 8) = c->r[31];
    c->r[7] = ch;
    ARG(0) = 0x08E70000u;
    *W(sp + 4) = c->r[17];
    const uint32_t vt = 0x08E72AE4u, buf_p = 0x08E72FB0u;
    c->r[2] = vt;
    *W(sp) = c->r[16];
    uint32_t e = off + vt;
    c->r[10] = out;
    uint32_t base = *W(e);
    c->r[8] = base;
    for (uint32_t i = 0; i < 0x70; i++) *B(out + i) = 0;
    c->r[3] = 0x70; c->r[6] = 0;
    c->r[5] = 0x4C;
    off = voice_off(c, ch);
    c->r[11] = vt;
    c->r[9] = 1;
    c->r[12] = off;
    c->r[5] = e;
    uint32_t mode = *B(e + 24);
    c->r[3] = mode;
    c->r[13] = (int32_t)mode < 2;
    if (mode == 2) {
        ARG(0) = 2;
        int32_t len = (int32_t)*W(e + 4);
        c->r[3] = (uint32_t)len;
        ARG(0) = len < 16;
        c->r[31] = *W(sp + 8);
        if (ARG(0) != 0) { f_089EBE28(c); return; }
        uint32_t pos = *W(e + 32);
        ARG(0) = pos;
        c->r[6] = pos + 0x10;
        c->r[11] = len < (int32_t)c->r[6];
        if (c->r[11] != 0) { *W(e + 28) = 0; *W(e + 32) = 0; f_089EBE24(c); return; }
        c->r[11] = 0x08E70000u;
        voice_copy16(c, base + pos, *W(buf_p), 6, 12, 13, 4, 5);
        c->r[5] = 0x4C;
        f_089EBE88(c);
        return;
    }
    if (mode > 2) { ARG(0) = 2; f_089EBE24(c); return; }
    if (mode == 0) {
        c->r[31] = *W(sp + 8);
        uint32_t pos = *W(e + 32);
        c->r[9] = pos;
        c->r[15] = *W(e + 4);
        c->r[16] = pos + 0x10;
        c->r[14] = (int32_t)c->r[15] < (int32_t)c->r[16];
        if (c->r[14] != 0) { *W(e + 28) = 0; *W(e + 32) = 0; f_089EBE24(c); return; }
        c->r[11] = 0x08E70000u;
        voice_copy16(c, base + pos, *W(buf_p), 8, 17, 24, 5, 6);
        c->r[2] = 0x4C;
        off = voice_off(c, ch);
        c->r[5] = *W(buf_p);
        c->r[3] = off;
        c->r[25] = off + vt;
        c->r[9] = *W(c->r[25] + 32);
        c->r[7] = off + vt + 0x34;
        ARG(0) = out;
        c->r[8] = c->r[9] + 0x10;
        *W(c->r[25] + 32) = c->r[8];
        c->r[11] = vt + 0x30;
        c->r[6] = off + vt + 0x30;
        c->r[31] = 0x089EBFA0u; f_089EBC5C(c);
        c->r[31] = *W(c->r[29] + 8);
        f_089EBE28(c);
        return;
    }
    /* mode 1: a looping voice */
    int32_t len = (int32_t)*W(e + 4);
    c->r[3] = (uint32_t)len;
    c->r[12] = len < 16;
    c->r[31] = *W(sp + 8);
    if (c->r[12] != 0) { f_089EBE28(c); return; }
    uint32_t pos = *W(e + 32);
    c->r[13] = pos + 0x10;
    c->r[5] = len < (int32_t)c->r[13];
    c->r[9] = 0x4C;
    if (c->r[5] == 0) {
        c->r[11] = 0x08E70000u;
        voice_copy16(c, base + pos, *W(buf_p), 6, 14, 15, 4, 5);
    } else {
        off = voice_off(c, ch);
        c->r[25] = vt;
        c->r[11] = 0x08E70000u;
        c->r[24] = off;
        c->r[17] = e;
        c->r[16] = *W(e + 16);
        *W(e + 32) = c->r[16];
        voice_copy16(c, base + c->r[16], *W(buf_p), 6, 8, 3, 4, 5);
    }
    c->r[5] = 0x4C;
    f_089EBE88(c);
}

/* (x as lo, hi): fdlibm's floor. The exponent picks the case: under 0 it is 0 or -1 (when
 * huge + x > 0, the inexact flag's test, 0x089FB254 / 0x089FB8CC); under 20 the integer bits are
 * in the high word (negative values rounded down); 20..51 in the low word (a carry into the
 * high word); from 52 x is already whole (inf / NaN return x + x). The result in v0 (lo) /
 * v1 (hi). A 0x30 frame keeping s0..s3. */
SFA_FUNC(089F7C44, floor_d) {
    c->r[29] -= 0x30;
    uint32_t sp = c->r[29];
    *W(sp + 4) = c->r[5];
    *W(sp) = ARG(0);
    *W(sp + 16) = c->r[16];
    uint32_t hi = *W(sp + 4);
    c->r[16] = hi;
    *W(sp + 24) = c->r[18];
    int32_t j0 = (int32_t)(((uint32_t)((int32_t)hi >> 20) & 0x7FF) + 0xFFFFFC01u);
    c->r[6] = (uint32_t)((int32_t)hi >> 20);
    c->r[18] = (uint32_t)j0;
    *W(sp + 20) = c->r[17];
    uint32_t lo = *W(sp);
    c->r[17] = lo;
    c->r[3] = c->r[5];
    c->r[6] = j0 < 20;
    *W(sp + 28) = c->r[19];
    *W(sp + 32) = c->r[31];
    c->r[2] = ARG(0);
    const uint32_t huge = 0x08AD8A18u, zero = 0x08AD8A88u;
    /* huge + x > 0 */
#define INEXACT(ra1, ra2) do { \
        c->r[7] = *W(huge + 4); c->r[6] = *W(huge); c->r[5] = c->r[3]; ARG(0) = c->r[2]; \
        c->r[31] = ra1; f_089FB254(c); \
        c->r[7] = *W(zero + 4); c->r[6] = *W(zero); c->r[5] = c->r[3]; ARG(0) = c->r[2]; \
        c->r[31] = ra2; f_089FB8CC(c); \
    } while (0)
    if (j0 < 20) {
        ARG(0) = 0x100000;
        if (j0 < 0) {
            INEXACT(0x089F7CA8u, 0x089F7CC0u);
            if ((int32_t)c->r[2] <= 0) { *W(sp + 12) = c->r[16]; goto store_lo; }
            ARG(0) = 0x80000000u;
            if ((int32_t)c->r[16] >= 0) { c->r[17] = 0; c->r[16] = 0; goto store; }
            ARG(0) = (c->r[16] & 0x7FFFFFFFu) | c->r[17];
            if (ARG(0) == 0) { *W(sp + 12) = c->r[16]; goto store_lo; }
            c->r[17] = 0; c->r[16] = 0xBFF00000u;
            goto store;
        }
        c->r[19] = (uint32_t)((int32_t)(0x100000 - 1) >> (j0 & 31));
        ARG(0) = (c->r[16] & c->r[19]) | c->r[17];
        if (ARG(0) == 0) { ARG(0) = 0x08AE0000u; goto whole; }
        INEXACT(0x089F7D28u, 0x089F7D40u);
        if ((int32_t)c->r[2] <= 0) { *W(sp + 12) = c->r[16]; goto store_lo; }
        uint32_t keep = ~c->r[19];
        if ((int32_t)c->r[16] < 0) { ARG(0) = (uint32_t)((int32_t)0x100000 >> (j0 & 31)); c->r[16] += ARG(0); }
        c->r[19] = keep;
        c->r[16] &= c->r[19];
        c->r[17] = 0;
        goto store;
    }
    ARG(0) = j0 < 52;
    c->r[19] = (uint32_t)j0 - 20;
    if (ARG(0) == 0) {
        c->r[5] = c->r[3];
        c->r[6] = 0x400;
        ARG(0) = c->r[2];
        if ((uint32_t)j0 == 0x400) {
            c->r[7] = c->r[3]; c->r[6] = c->r[2];
            c->r[31] = 0x089F7D98u; f_089FB254(c);
            c->r[5] = c->r[3];
            ARG(0) = c->r[2];
        }
        c->r[3] = c->r[5];
        c->r[2] = ARG(0);
        goto restore;
    }
    c->r[19] = 0xFFFFFFFFu >> (c->r[19] & 31);
    ARG(0) = c->r[17] & c->r[19];
    if (ARG(0) == 0) { ARG(0) = 0x08AE0000u; goto whole; }
    INEXACT(0x089F7DECu, 0x089F7E04u);
    if ((int32_t)c->r[2] <= 0) { *W(sp + 12) = c->r[16]; goto store_lo; }
    c->r[19] = ~c->r[19];
    if ((int32_t)c->r[16] < 0) {
        ARG(0) = 0x34;
        if ((uint32_t)j0 == 20) c->r[16] += 1;
        else {
            c->r[5] = c->r[17];
            ARG(0) = ARG(0) - (uint32_t)j0;
            c->r[6] = 1;
            c->r[17] = c->r[5] + (c->r[6] << (ARG(0) & 31));
            ARG(0) = c->r[17] < c->r[5];
            if (ARG(0) != 0) c->r[16] += 1;
        }
    }
    c->r[17] &= c->r[19];
#undef INEXACT
store:
    *W(sp + 12) = c->r[16];
store_lo:
    *W(sp + 8) = c->r[17];
    c->r[3] = *W(sp + 12);
    c->r[2] = *W(sp + 8);
    goto restore;
whole:
    /* x is already whole: v0 / v1 still hold it. */
restore:
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[18] = *W(sp + 24);
    c->r[19] = *W(sp + 28);
    c->r[31] = *W(sp + 32);
    c->r[29] += 0x30;
}
