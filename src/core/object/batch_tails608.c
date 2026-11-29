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
void f_089EC0C8(Cpu *c); void f_089EC14C(Cpu *c); void f_089EC1A8(Cpu *c); void f_089EC314(Cpu *c);
void f_089EC378(Cpu *c); void f_089EC540(Cpu *c);

#define STREAMS 0x08E72AE4u   /* 0x4C-byte voice streams: +0 data, +4 its size, +24 flags, +32 read position */

/* The original's byte copy loop, register for register: from r[s] to r[d] with r[cnt] the count
 * so far, r[f] whether there is more and r[t] the byte, until the count reaches n (unsigned).
 * s and d move on, the flag ends 0. It runs at least once. */
static void byte_loop(Cpu *c, int s, int d, int cnt, int f, int t, uint32_t n) {
    do {
        c->r[t] = *B(c->r[s]);
        c->r[cnt] += 1;
        c->r[f] = c->r[cnt] < n;
        *B(c->r[d]) = (uint8_t)c->r[t];
        c->r[s] += 1;
        c->r[d] += 1;
    } while (c->r[f] != 0);
}

/* The same, clearing: n zero bytes from r[d]. */
static void zero_loop(Cpu *c, int d, int cnt, int f, uint32_t n) {
    do {
        c->r[cnt] += 1;
        c->r[f] = c->r[cnt] < n;
        *B(c->r[d]) = 0;
        c->r[d] += 1;
    } while (c->r[f] != 0);
}

/* lo / hi: the stream's offset (t0 the stream number) times 0x4C. */
static void stream_offset(Cpu *c) {
    int64_t m = (int64_t)(int32_t)c->r[8] * 0x4C;
    c->lo = (uint32_t)m; c->hi = (uint32_t)((uint64_t)m >> 32);
}

/* (n, dst): the next block of voice stream n (0x38 bytes, or 0x70 for flag 0x200) is copied
 * to dst from its read position, then the step that moves the position on (0x089EC0C8 /
 * 0x089EC1A8 for a whole block, 0x089EC14C after a stream's tail). A stream that is not
 * looping (flag 1) and has less than a block left gives its tail after a block of zeroes; a
 * looping one wraps: what is left, then the rest from its start (position 0; 0x089EC314),
 * or for a stream shorter than a block what there is (0x089EC378 / 0x089EC540 fill the rest).
 * The copies keep the original's registers, the next steps read them. */
SFA_FUNC(089EC04C, stream_block_fetch) {
    c->r[8] = ARG(0);
    ARG(0) = 0x4C;
    stream_offset(c);
    c->r[10] = 0x08E70000u;
    c->r[6] = STREAMS;
    c->r[11] = c->r[5];
    c->r[3] = c->lo;
    uint32_t s = c->r[3] + STREAMS;
    ARG(0) = s;
    c->r[3] = *W(s + 24);
    c->r[5] = c->r[3] & 1;
    c->r[12] = *W(s);
    if (c->r[5] == 0) {
        /* a stream played once */
        c->r[5] = c->r[3] & 0x200;
        int wide = c->r[5] != 0;
        c->r[5] = *W(s + 32);
        uint32_t block = wide ? 0x70 : 0x38;
        c->r[wide ? 14 : 9] = *W(s + 4);
        c->r[6] = 0;
        c->r[wide ? 15 : 13] = c->r[5] + block;
        c->r[7] = (int32_t)c->r[wide ? 14 : 9] < (int32_t)c->r[wide ? 15 : 13];
        ARG(0) = c->r[11];
        if (c->r[7] == 0) {
            /* a whole block */
            ARG(0) = c->r[12] + c->r[5];
            c->r[5] = c->r[11];
            byte_loop(c, 4, 5, 6, 11, 12, block);
            ARG(0) = 0x4C;
            if (wide) f_089EC1A8(c); else f_089EC0C8(c);
            return;
        }
        /* the tail: zeroes first, then what is left */
        zero_loop(c, 4, 6, wide ? 25 : 14, 0x70);
        if (wide) c->r[7] = 0x4C; else c->r[3] = 0x4C;
        stream_offset(c);
        c->r[2] = STREAMS;
        c->r[5] = c->r[11];
        c->r[7] = 0;
        uint32_t s2 = (wide ? (c->r[3] = c->lo) : (c->r[6] = c->lo)) + STREAMS;
        int pr = wide ? 13 : 24, sz = wide ? 9 : 15;
        if (wide) c->r[6] = s2; else c->r[25] = s2;
        c->r[pr] = *W(s2 + 32);
        c->r[sz] = *W(s2 + 4);
        ARG(0) = c->r[sz] - c->r[pr];
        c->r[6] = c->r[12] + c->r[pr];
        if (ARG(0) != 0) byte_loop(c, 6, 5, 7, wide ? 14 : 9, wide ? 15 : 13, ARG(0));
        c->r[5] = 0x4C;
        f_089EC14C(c);
        return;
    }
    /* a looping stream */
    c->r[24] = c->r[3] & 0x200;
    c->r[6] = 0x4C;
    if (c->r[24] == 0) {
        c->r[3] = *W(s + 4);
        c->r[25] = (int32_t)c->r[3] < 56;
        if (c->r[25] != 0) {
            /* shorter than a block: all of it */
            c->r[9] = *W(s + 32);
            c->r[6] = c->r[11];
            c->r[7] = 0;
            c->r[5] = c->r[3] - c->r[9];
            ARG(0) = c->r[12] + c->r[9];
            if (c->r[5] != 0) byte_loop(c, 4, 6, 7, 14, 15, c->r[5]);
            c->r[25] = 0x4C;
            stream_offset(c);
            c->r[24] = STREAMS;
            ARG(0) = 0x38;
            c->r[10] = ARG(0) - c->r[5];
            c->r[6] = c->lo;
            c->r[8] = c->r[6] + STREAMS;
            *W(c->r[8] + 32) = 0;
            ARG(0) = c->r[8];
            f_089EC378(c);
            return;
        }
        ARG(0) = *W(s + 32);
        c->r[13] = ARG(0) + 0x38;
        c->r[9] = (int32_t)c->r[13] < (int32_t)c->r[3];
        int whole = c->r[9] != 0;
        c->r[9] = c->r[3] - ARG(0);
        if (whole) {
            ARG(0) = c->r[12] + ARG(0);
            c->r[5] = c->r[11];
            c->r[6] = 0;
            byte_loop(c, 4, 5, 6, 7, 3, 0x38);
            ARG(0) = 0x4C;
            f_089EC0C8(c);
            return;
        }
        /* the wrap: what is left, then from the start */
        c->r[6] = c->r[12] + ARG(0);
        c->r[7] = 0;
        ARG(0) = c->r[11];
        if (c->r[9] != 0) byte_loop(c, 6, 4, 7, 15, 5, c->r[9]);
        c->r[13] = 0x4C;
        stream_offset(c);
        c->r[2] = STREAMS;
        c->r[25] = 0x38;
        c->r[5] = c->r[11] + c->r[9];
        c->r[7] = c->r[25] - c->r[9];
        c->r[24] = c->lo;
        c->r[11] = c->r[24] + STREAMS;
        *W(c->r[11] + 32) = 0;
        ARG(0) = c->r[12];
        c->r[6] = 0;
        if (c->r[7] != 0) byte_loop(c, 4, 5, 6, 12, 3, c->r[7]);
        c->r[7] = 0x4C;
        stream_offset(c);
        ARG(0) = STREAMS;
        c->r[3] = 0x38;
        f_089EC314(c);
        return;
    }
    /* a looping stream of 0x70-byte blocks */
    stream_offset(c);
    c->r[9] = STREAMS;
    c->r[15] = c->lo;
    c->r[3] = c->r[15] + STREAMS;
    ARG(0) = *W(c->r[3] + 4);
    c->r[5] = (int32_t)ARG(0) < 112;
    if (c->r[5] != 0) {
        c->r[9] = *W(c->r[3] + 32);
        c->r[6] = c->r[11];
        c->r[7] = 0;
        c->r[5] = ARG(0) - c->r[9];
        ARG(0) = c->r[12] + c->r[9];
        if (c->r[5] != 0) byte_loop(c, 4, 6, 7, 25, 13, c->r[5]);
        c->r[3] = 0x4C;
        stream_offset(c);
        c->r[15] = STREAMS;
        c->r[2] = 0x70;
        c->r[10] = c->r[2] - c->r[5];
        c->r[14] = c->lo;
        c->r[8] = c->r[14] + STREAMS;
        *W(c->r[8] + 32) = 0;
        ARG(0) = c->r[8];
        f_089EC540(c);
        return;
    }
    c->r[3] = *W(c->r[3] + 32);
    c->r[25] = c->r[3] + 0x70;
    c->r[24] = (int32_t)c->r[25] < (int32_t)ARG(0);
    c->r[9] = ARG(0) - c->r[3];
    if (c->r[24] != 0) {
        ARG(0) = c->r[12] + c->r[3];
        c->r[5] = c->r[11];
        c->r[6] = 0;
        byte_loop(c, 4, 5, 6, 13, 14, 0x70);
        ARG(0) = 0x4C;
        f_089EC1A8(c);
        return;
    }
    c->r[6] = c->r[12] + c->r[3];
    ARG(0) = c->r[11];
    c->r[7] = 0;
    if (c->r[9] != 0) byte_loop(c, 6, 4, 7, 5, 3, c->r[9]);
    c->r[7] = 0x4C;
    stream_offset(c);
    ARG(0) = 0x70;
    c->r[2] = STREAMS;
    c->r[7] = ARG(0) - c->r[9];
    c->r[5] = c->r[11] + c->r[9];
    c->r[15] = c->lo;
    c->r[11] = c->r[15] + STREAMS;
    *W(c->r[11] + 32) = 0;
    ARG(0) = c->r[12];
    c->r[6] = 0;
    if (c->r[7] != 0) byte_loop(c, 4, 5, 6, 12, 24, c->r[7]);
    c->r[6] = 0x4C;
    stream_offset(c);
    ARG(0) = STREAMS;
    c->r[3] = 0x70;
    f_089EC314(c);
}
#undef STREAMS
