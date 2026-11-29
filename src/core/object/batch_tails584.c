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
void f_089EAD70(Cpu *c); void f_089EC3F0(Cpu *c);

/* (x, a1): a throw check's middle: no throw while +135 is set or +702 on (v0 0); the
 * +792 bits 0x500002, the a1 path's +643, +542 or +80 decide whether +702 is looked at; when
 * it passes, v0 is left as the caller's. */
SFA_FUNC(0886C210, throw_check_mid) {
    uint32_t x = ARG(0);
    c->r[6] = (uint32_t)S8(x + 135);
    if (c->r[6] != 0) { c->r[2] = 0; return; }
    c->r[6] = *W(x + 792);
    c->r[7] = 0x500002;
    c->r[6] &= c->r[7];
    int look = c->r[6] != 0;
    if (!look) {
        if (c->r[5] != 0) {
            c->r[5] = (uint32_t)S8(x + 643);
            look = c->r[5] != 0;
        }
        if (!look) {
            c->r[5] = (uint32_t)S8(x + 542);
            look = c->r[5] != 0;
            if (!look) {
                c->r[5] = (uint32_t)S8(x + 80);
                if (c->r[5] == 0) { c->r[2] = 0; return; }
                look = 1;
            }
        }
    }
    ARG(0) = (uint32_t)S8(x + 702);
    if (ARG(0) != 0) c->r[2] = 0;
}

/* (x, a1, a2, kind): the kind-7 throw check: with a1 set and the +792 bits 0x600004, +135
 * set refuses (v0 0); then +702 on refuses; when it passes, v0 is left as the caller's. */
SFA_FUNC(0886C268, throw_check_kind7) {
    uint32_t x = ARG(0);
    c->r[6] = 7;
    if (c->r[7] == c->r[6] && c->r[5] != 0) {
        c->r[5] = *W(x + 792);
        c->r[6] = 0x600004;
        c->r[5] &= c->r[6];
        if (c->r[5] != 0) {
            c->r[5] = (uint32_t)S8(x + 135);
            if (c->r[5] != 0) { c->r[2] = 0; return; }
        }
    }
    ARG(0) = (uint32_t)S8(x + 702);
    if (ARG(0) != 0) c->r[2] = 0;
}

/* The channel set-up's last checks in its 0x20 frame (s1 the channel, s3 its mode word, t7 the
 * error base): s2 set fails with t7 | 6, s0 set with 0x80440007; else the 0x08E72AE4 entry
 * starts (+24 the mode, +12 0x1000, +60 0x70, +64 / +0 / +4 0) and 0x089EAD70 goes on. */
SFA_FUNC(089EADBC, channel_setup_last) {
    c->r[3] = c->r[15] | 6;
    if (c->r[18] == 0) {
        c->r[18] = 0x80440000u;
        c->r[3] = 0x80440007u;
        if (c->r[16] == 0) {
            c->r[2] = 0x4C;
            int64_t m = (int64_t)(int32_t)c->r[17] * 0x4C;
            c->lo = (uint32_t)m; c->hi = (uint32_t)((uint64_t)m >> 32);
            c->r[25] = 0x08E70000u;
            c->r[24] = 0x08E72AE4u;
            ARG(0) = 0x1000;
            c->r[16] = 0x70;
            c->r[17] = c->lo;
            uint32_t e = c->r[17] + c->r[24];
            c->r[3] = e;
            *W(e + 24) = c->r[19];
            *W(e + 12) = 0x1000;
            *W(e + 60) = 0x70;
            *W(e + 64) = 0;
            *W(e) = 0;
            *W(e + 4) = 0;
            f_089EAD70(c);
            return;
        }
    }
    uint32_t sp = c->r[29];
    c->r[31] = *W(sp + 16);
    c->r[19] = *W(sp + 12);
    c->r[18] = *W(sp + 8);
    c->r[17] = *W(sp + 4);
    c->r[16] = *W(sp);
    c->r[2] = c->r[3];
    c->r[29] += 0x20;
}

/* A voice's sample fill loop (a0 the voice: +4 the loop length, +32 on to 0x089EC3F0; t4 the
 * loop source, t3 + a1 the destination, t2 the bytes left): whole loops are copied while they
 * fit, then the remaining t2 bytes. */
SFA_FUNC(089EC540, voice_fill_loop) {
    for (;;) {
        c->r[9] = *W(ARG(0) + 4);
        c->r[7] = (int32_t)c->r[9] < (int32_t)c->r[10];
        int whole = c->r[7] != 0;
        c->r[7] = c->r[11] + c->r[5];
        if (!whole) break;
        c->r[6] = c->r[12];
        c->r[8] = 0;
        if (c->r[9] != 0) {
            do {
                c->r[25] = *B(c->r[6]);
                c->r[8]++;
                c->r[24] = c->r[8] < c->r[9];
                *B(c->r[7]) = (uint8_t)c->r[25];
                c->r[6]++;
                c->r[7]++;
            } while (c->r[24] != 0);
        }
        c->r[6] = *W(ARG(0) + 4);
        c->r[10] -= c->r[6];
        c->r[5] += c->r[6];
    }
    c->r[5] = c->r[11] + c->r[5];
    c->r[6] = c->r[12];
    c->r[7] = 0;
    if (c->r[10] != 0) {
        do {
            c->r[12] = *B(c->r[6]);
            c->r[7]++;
            c->r[11] = c->r[7] < c->r[10];
            *B(c->r[5]) = (uint8_t)c->r[12];
            c->r[6]++;
            c->r[5]++;
        } while (c->r[11] != 0);
    }
    c->r[9] = *W(ARG(0) + 32);
    f_089EC3F0(c);
}
