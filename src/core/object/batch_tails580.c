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
void f_088054F0(Cpu *c); void f_089E0B64(Cpu *c); void f_089E32CC(Cpu *c); void f_089E3E00(Cpu *c);
void f_089E7550(Cpu *c); void f_089E9BFC(Cpu *c); void f_089EA7D8(Cpu *c); void f_089EA82C(Cpu *c);
void f_089EA864(Cpu *c); void f_089ECBBC(Cpu *c);

/* Tail of a load step in its parent's 0x20 frame (s0 the state): with a0 1 the screen goes
 * black, the loader 0x089E3E00 runs and is waited for (0x088054F0 / 0x089E32CC), the screen
 * fades in (0xFF000080 to 0xFF000010), +2 5, +9 -1 and +4 the next screen (0x49, or 0x4A with
 * +8 clear). */
SFA_FUNC(088185A4, load_fade_screen) {
    c->r[5] = 1;
    uint32_t go = ARG(0) == c->r[5];
    ARG(0) = 0xFF000000u;
    if (go) {
        c->r[5] = 0xFF000000u; c->r[6] = 0xFF000000u;
        c->r[31] = 0x088185BCu; f_089E0B64(c);
        c->r[31] = 0x088185C4u; f_089E3E00(c);
        c->r[17] = 0xFFFFFFFFu;
        do {
            ARG(0) = 1; c->r[31] = 0x088185D0u; f_088054F0(c);
            c->r[31] = 0x088185D8u; f_089E32CC(c);
            ARG(0) = 0xFF000000u;
        } while (c->r[2] == c->r[17]);
        ARG(0) = 0xFF000080u; c->r[5] = 0xFF000080u; c->r[6] = 0xFF000010u;
        c->r[31] = 0x088185F4u; f_089E0B64(c);
        uint32_t s = c->r[16];
        *B(s + 2) = 5;
        c->r[5] = 0xFFFFFFFFu;
        ARG(0) = (uint32_t)S8(s + 8);
        *B(s + 9) = 0xFF;
        ARG(0) = ARG(0) != 0 ? 0x49 : 0x4A;
        *B(s + 4) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (mask): the first pass of the light switch loop over the list state 0x08E69300: light 0 on
 * or off by mask bit 0 (0x089E9BFC on +72), its bit kept in +68; the loop goes on at
 * 0x089E7550. Opens the 0x20 frame (s0..s3, ra) the loop pops. */
SFA_FUNC(089E74F8, light_mask_first) {
    c->r[29] -= 0x20;
    uint32_t sp = c->r[29];
    *W(sp + 16) = c->r[31];
    c->r[3] = 0x08E70000u;
    *W(sp + 12) = c->r[19];
    c->r[19] = 1;
    *W(sp + 8) = c->r[18];
    c->r[18] = ARG(0);
    *W(sp + 4) = c->r[17];
    const uint32_t st = 0x08E69300u;
    c->r[17] = st;
    *W(sp) = c->r[16];
    c->r[16] = 0;
    ARG(0) = c->r[18];
    c->r[3] = ARG(0) & 1;
    c->r[5] = 0;
    c->r[6] = 1;
    if (c->r[3] != 0) {
        ARG(0) = *W(st + 72);
        c->r[31] = 0x089E7540u; f_089E9BFC(c);
        c->r[6] = *W(st + 68);
        c->r[2] = 1;
        c->r[5] = c->r[6] | c->r[2];
        *W(st + 68) = c->r[5];
    } else {
        ARG(0) = *W(st + 72); c->r[5] = 0; c->r[6] = 0;
        c->r[31] = 0x089E758Cu; f_089E9BFC(c);
        c->r[8] = *W(st + 68);
        c->r[10] = 1;
        c->r[9] = ~c->r[10];
        c->r[7] = c->r[8] & c->r[9];
        *W(st + 68) = c->r[7];
    }
    f_089E7550(c);
}

/* (x, y, colour, text): queues a debug text line into the current print buffer (0x08E69C38;
 * its count at 0x08E71C3C, 1024 glyphs of 16 bytes from 0x08E69C3C): the colour split into
 * bytes, then packed to 16 bits (5-6-5, 0x089EA7D8) or kept (0x08E71C48 set, 0x089EA864); a
 * full buffer takes nothing. */
SFA_FUNC(089EA764, debug_print_begin) {
    c->r[24] = 0x08E70000u;
    uint32_t buf = *W(0x08E69C38u);
    c->r[10] = buf;
    c->r[15] = 0x08E70000u;
    c->r[2] = 0x08E71C3Cu;
    c->r[3] = (buf << 2) + c->r[2];
    uint32_t n = *W(c->r[3]);
    c->r[11] = n;
    c->r[9] = 0x08E70000u;
    c->r[12] = buf << 14;
    c->r[8] = 0x08E69C3Cu;
    c->r[10] = (int32_t)n < 1024;
    c->r[9] = c->r[12] + c->r[8];
    c->r[14] = ARG(0);
    if (c->r[10] == 0) return;
    uint32_t col = c->r[6];
    c->r[8] = 0x08E70000u;
    c->r[10] = *W(0x08E71C48u);
    ARG(0) = col >> 8;
    c->r[13] = col >> 16;
    c->r[25] = n << 4;
    c->r[3] = ARG(0) & 0xFF;
    c->r[9] += c->r[25];
    ARG(0) = c->r[13] & 0xFF;
    c->r[8] = c->r[14];
    c->r[12] = col & 0xFF;
    c->r[13] = col >> 24;
    if (c->r[10] != 0) { f_089EA864(c); return; }
    c->r[6] = (uint32_t)((int32_t)ARG(0) >> 3);
    c->r[3] = (uint32_t)((int32_t)c->r[3] >> 2);
    c->r[2] = c->r[6] << 11;
    f_089EA7D8(c);
}

/* The glyph loop of the debug print (t1 the text, t0 / a1 the pen, a2 the colour word, t3 the
 * count, t1's slot in t1 = s): the end stores the count; a newline moves the pen down 8 to the
 * line start; a glyph (char - 0x20) goes in with its pen and colour, the pen 8 on. The next
 * glyph is 0x089EA82C; a full buffer ends it. */
SFA_FUNC(089EA7E4, debug_print_glyph) {
    c->r[6] = c->r[2] | c->r[12];
    c->r[2] = (uint32_t)S8(c->r[7]);
    if (c->r[2] != 0) {
        c->r[3] = c->r[2];
        c->r[10] = 0xA;
        ARG(0) = c->r[3] - 0x20;
        if (c->r[3] == c->r[10]) {
            c->r[8] = c->r[14];
            c->r[5] += 8;
            c->r[7]++;
            f_089EA82C(c);
            return;
        }
        c->r[11]++;
        c->r[12] = (int32_t)c->r[11] < 1024;
        *W(c->r[9]) = c->r[8];
        c->r[7]++;
        c->r[8] += 8;
        *B(c->r[9] + 12) = (uint8_t)ARG(0);
        *W(c->r[9] + 4) = c->r[5];
        *W(c->r[9] + 8) = c->r[6];
        c->r[9] += 0x10;
        if (c->r[12] != 0) { f_089EA82C(c); return; }
    }
    c->r[9] = *W(c->r[24] - 25544);
    c->r[14] = c->r[15] + 0x1C3C;
    c->r[7] = c->r[9] << 2;
    c->r[5] = c->r[7] + c->r[14];
    *W(c->r[5]) = c->r[11];
}

/* (): the sequence slots in use: 0x089ECBBC's mask without the bits (+0) of the empty slots
 * (+1 clear) among the 0x08E74508 slots of 0x08E74534; 0 before the library starts
 * (0x08AD81EC -1). */
SFA_FUNC(089F2570, sequence_busy_mask) {
    c->r[3] = 0x08AE0000u;
    c->r[6] = *W(0x08AD81ECu);
    c->r[29] -= 0x10;
    c->r[5] = 0xFFFFFFFFu;
    *W(c->r[29]) = c->r[31];
    ARG(0) = 0;
    if (c->r[6] != c->r[5]) {
        c->r[31] = 0x089F2594u; f_089ECBBC(c);
        ARG(0) = 0x08E70000u;
        c->r[6] = c->r[2];
        c->r[2] = *W(0x08E74508u);
        c->r[5] = 0;
        if (c->r[2] != 0) {
            c->r[8] = 0x08E70000u;
            c->r[3] = 0x08E74534u;
            c->r[7] = c->r[2];
            c->r[8] = 1;
            do {
                c->r[9] = (uint32_t)S8(c->r[3] + 1);
                c->r[5]++;
                ARG(0) = c->r[5] < c->r[7];
                if (c->r[9] == 0) {
                    c->r[12] = *B(c->r[3]);
                    c->r[11] = c->r[8] << (c->r[12] & 31);
                    c->r[10] = ~c->r[11];
                    c->r[6] &= c->r[10];
                }
                c->r[3] += 0x68;
            } while (ARG(0) != 0);
        }
        ARG(0) = c->r[6];
    }
    c->r[31] = *W(c->r[29]);
    c->r[2] = ARG(0);
    c->r[29] += 0x10;
}
