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
void f_089E0540(Cpu *c); void f_089EBB5C(Cpu *c); void f_089EBC5C(Cpu *c); void f_089EBDA0(Cpu *c);
void f_089EC04C(Cpu *c); void f_089EC76C(Cpu *c); void f_089ED540(Cpu *c); void f_089EE210(Cpu *c);

void rt_call_indirect(Cpu *c, uint32_t addr);

/* The sound banks' release (one bank of 0xA414 bytes at 0x08D52380: 128 voices of 0x148 bytes
 * and the bank's buffers): each voice's data freed (+24 by 0x089EE210, +20 by 0x089E0540),
 * then the bank's (+8 by 0x089ED540, +0 / +4 by 0x089E0540). Returns 0. A 0x30 frame keeping
 * s0..s6; 0x089E1F14 enters at the bank's +4 clear. */
static void bank_release_run(Cpu *c, int entry) {
    if (entry) goto e_089E1F14;
    c->r[29] -= 0x30;
    {
        uint32_t sp = c->r[29];
        *W(sp + 20) = c->r[17];
        c->r[17] = 0x08D52380u;
        *W(sp + 16) = c->r[16];
        *W(sp + 24) = c->r[18];
        *W(sp + 28) = c->r[19];
        *W(sp + 32) = c->r[20];
        c->r[20] = 0;
        c->r[19] = 0xA414;
        c->r[18] = 0;
        c->r[16] = c->r[17];
        *W(sp + 36) = c->r[21];
        *W(sp + 40) = c->r[22];
        *W(sp + 44) = c->r[31];
    }
    for (;;) {
        c->r[22] = 0;
        c->r[21] = c->r[18] + c->r[17];
        do {
            ARG(0) = *W(c->r[21] + 20);
            if (ARG(0) != 0) {
                ARG(0) = *W(c->r[21] + 24);
                c->r[31] = 0x089E1EBCu; f_089EE210(c);
                ARG(0) = *W(c->r[21] + 20);
                *W(c->r[21] + 24) = 0;
                c->r[31] = 0x089E1EC8u; f_089E0540(c);
                *W(c->r[21] + 20) = 0;
            }
            c->r[22]++;
            ARG(0) = (int32_t)c->r[22] < 128;
            c->r[21] += 0x148;
        } while (ARG(0) != 0);
        ARG(0) = *W(c->r[16]);
        if (ARG(0) != 0) {
            ARG(0) = *W(c->r[16] + 8);
            c->r[31] = 0x089E1EF0u; f_089ED540(c);
            ARG(0) = *W(c->r[16]);
            *W(c->r[16] + 8) = 0;
            c->r[31] = 0x089E1EFCu; f_089E0540(c);
            *W(c->r[16]) = 0;
        }
        ARG(0) = *W(c->r[16] + 4);
        if (ARG(0) != 0) {
            c->r[31] = 0x089E1F14u; f_089E0540(c);
e_089E1F14:
            *W(c->r[16] + 4) = 0;
        }
        c->r[20]++;
        c->r[18] += c->r[19];
        ARG(0) = (int32_t)c->r[20] < 1;
        c->r[16] += c->r[19];
        if (ARG(0) == 0) break;
    }
    c->r[2] = 0;
    uint32_t sp = c->r[29];
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[18] = *W(sp + 24);
    c->r[19] = *W(sp + 28);
    c->r[20] = *W(sp + 32);
    c->r[21] = *W(sp + 36);
    c->r[22] = *W(sp + 40);
    c->r[31] = *W(sp + 44);
    c->r[29] += 0x30;
}
SFA_FUNC(089E1E64, sound_banks_release) { bank_release_run(c, 0); }
SFA_FUNC(089E1F14, bank_release_loop) { bank_release_run(c, 1); }

/* One voice of the mixer (s0 the voice's 0x08E72AE4 entry, s1 its number, s3 its offset, s7
 * the table, fp the history pairs; the mix in s5): a streamed voice (+24 bit 0x400) fills the
 * block buffer 0x08E72FB4 through its callback (+68 with +72: 0x70 raw bytes, or 0x10 ADPCM
 * bytes decoded by 0x089EBC5C), stopping (+28 0) when it says so; a looped one (bit 0x100)
 * mixes by 0x089EC04C, a plain one by 0x089EBDA0. The voice's volume and mix follow at
 * 0x089EBB5C (and the loop goes on from there). */
static void voice_mix_body(Cpu *c, uint32_t mode) {
    const uint32_t blk = 0x08E72FB4u, adp = 0x08E72FB0u;
    c->r[3] = mode;
    c->r[6] = mode & 0x400;
    c->r[20]++;
    if (c->r[6] != 0) {
        c->r[11] = *W(c->r[16] + 68);
        if (c->r[11] != 0) {
            c->r[12] = 0x08E70000u;
            uint32_t b = *W(blk);
            for (uint32_t i = 0; i < 0x70; i++) *B(b + i) = 0;
            ARG(0) = 0x70; c->r[13] = 0; c->r[3] = b + 0x70;
            uint32_t e = c->r[19] + c->r[23];
            c->r[18] = e;
            c->r[15] = *W(e + 24);
            c->r[14] = c->r[15] & 0x100;
            c->r[25] = 0x08E70000u;
            if (c->r[14] == 0) {
                c->r[22] = 0x08E70000u;
                c->r[2] = *W(e + 68);
                c->r[5] = *W(adp);
                c->r[7] = *W(e + 72);
                ARG(0) = c->r[17];
                c->r[6] = 0x10;
                c->r[31] = 0x089EBC04u; rt_call_indirect(c, c->r[2]);
                if (c->r[2] != 0) *W(c->r[18] + 28) = 0;
                c->r[24] = 0x08E70000u;
                c->r[5] = *W(adp);
                ARG(0) = *W(blk);
                c->r[22] = 0x08E70000u;
                c->r[18] = 0x08E72B18u;
                c->r[6] = c->r[19] + c->r[30];
                c->r[7] = c->r[19] + c->r[18];
                c->r[31] = 0x089EBC2Cu; f_089EBC5C(c);
            } else {
                c->r[22] = *W(e + 68);
                c->r[5] = *W(blk);
                c->r[7] = *W(e + 72);
                ARG(0) = c->r[17];
                c->r[6] = 0x70;
                c->r[31] = 0x089EBC4Cu; rt_call_indirect(c, c->r[22]);
                if (c->r[2] != 0) *W(c->r[18] + 28) = 0;
            }
        }
    } else if ((c->r[7] = mode & 0x100) != 0) {
        c->r[10] = *W(c->r[16]);
        if (c->r[10] != 0) {
            c->r[2] = 0x08E70000u;
            c->r[5] = *W(blk);
            ARG(0) = c->r[17];
            c->r[31] = 0x089EBBA0u; f_089EC04C(c);
        }
    } else {
        c->r[8] = *W(c->r[16]);
        c->r[9] = 0x08E70000u;
        if (c->r[8] != 0) {
            c->r[5] = *W(blk);
            ARG(0) = c->r[17];
            c->r[31] = 0x089EBB80u; f_089EBDA0(c);
        }
    }
    c->r[3] = 0x08E70000u;
    f_089EBB5C(c);
}
/* (out): the voice mixer over the 8 voices (out the 0x70-byte mix, cleared): idle voices
 * (+28 clear) are skipped, the rest mixed (see voice_mix_body); returns the voices mixed.
 * Opens the 0x30 frame (s0..s7, fp, ra); 0x089EBAF0 is its next-voice test. */
void f_089EBAF0(Cpu *c);
SFA_FUNC(089EBA74, voice_mix_first) {
    c->r[29] -= 0x30;
    uint32_t sp = c->r[29];
    *W(sp + 36) = c->r[31];
    c->r[3] = ARG(0);
    *W(sp + 32) = c->r[30];
    *W(sp + 28) = c->r[23];
    *W(sp + 24) = c->r[22];
    *W(sp + 12) = c->r[19];
    *W(sp + 8) = c->r[18];
    *W(sp + 4) = c->r[17];
    *W(sp) = c->r[16];
    *W(sp + 20) = c->r[21];
    c->r[21] = ARG(0);
    ARG(0) = 0;
    *W(sp + 16) = c->r[20];
    c->r[20] = 0;
    for (uint32_t i = 0; i < 0x70; i++) *B(c->r[21] + i) = 0;
    ARG(0) = 0x70; c->r[5] = 0; c->r[3] = c->r[21] + 0x70;
    const uint32_t vt = 0x08E72AE4u;
    ARG(0) = 0x08E70000u;
    c->r[3] = vt;
    c->r[16] = vt;
    c->r[17] = 0;
    c->r[30] = vt + 0x30;
    c->r[19] = 0;
    c->r[23] = vt;
    c->r[5] = *W(c->r[16] + 28);
    if (c->r[5] != 0) { voice_mix_body(c, *W(c->r[16] + 24)); return; }
    c->r[17]++;
    f_089EBAF0(c);
}
SFA_FUNC(089EBAF0, voice_mix_next) {
    for (;;) {
        ARG(0) = (int32_t)c->r[17] < 8;
        c->r[16] += 0x4C;
        c->r[19] += 0x4C;
        if (ARG(0) == 0) break;
        c->r[5] = *W(c->r[16] + 28);
        if (c->r[5] != 0) { voice_mix_body(c, *W(c->r[16] + 24)); return; }
        c->r[17]++;
    }
    c->r[2] = c->r[20];
    uint32_t sp = c->r[29];
    c->r[31] = *W(sp + 36);
    c->r[30] = *W(sp + 32);
    c->r[23] = *W(sp + 28);
    c->r[22] = *W(sp + 24);
    c->r[21] = *W(sp + 20);
    c->r[20] = *W(sp + 16);
    c->r[19] = *W(sp + 12);
    c->r[18] = *W(sp + 8);
    c->r[17] = *W(sp + 4);
    c->r[16] = *W(sp);
    c->r[29] += 0x30;
}

/* mult: lo / hi of a * b (signed). */
static void mult(Cpu *c, uint32_t a, uint32_t b) {
    int64_t m = (int64_t)(int32_t)a * (int32_t)b;
    c->lo = (uint32_t)m; c->hi = (uint32_t)((uint64_t)m >> 32);
}
#define SRA(v, n) ((uint32_t)((int32_t)(v) >> (n)))
/* The volume ramp's sample pair (t9 + s1 the voice, t6 / s2 the samples, t7 the count; t8 the
 * 1/127 factor 0x81020409): the voice's volume (+56) times its levels (+8 / +12) / 127 gives
 * the two gains, which times the mono sample (or each of the stereo pair for +24 bits 0x100 |
 * 0x200), / 4096 rounded toward zero, go into t2 (left) / t0 (right) for the mix step
 * 0x089EC76C. The multiplies follow the original's order, hi / lo included. */
SFA_FUNC(089EC6C8, volume_sample_pair) {
    uint32_t e = c->r[25] + c->r[17];
    ARG(0) = e;
    c->r[3] = *W(e + 24);
    c->r[10] = c->r[3] & 0x100;
    if (c->r[10] != 0) {
        c->r[9] = c->r[3] & 0x200;
        if (c->r[9] != 0) {
            /* stereo */
            c->r[10] = *W(e + 56);
            c->r[7] = *W(e + 12);
            c->r[3] = *W(e + 8);
            c->r[12] = c->r[15] << 2;
            mult(c, c->r[7], c->r[10]);
            c->r[9] = c->r[12] + c->r[18];
            c->r[5] = (uint32_t)S16(c->r[9]);
            c->r[7] = (uint32_t)S16(c->r[9] + 2);
            c->r[6] = c->lo;
            mult(c, c->r[3], c->r[10]);
            c->r[10] = SRA(c->r[6], 31);
            ARG(0) = c->lo;
            mult(c, ARG(0), c->r[24]);
            c->r[9] = SRA(ARG(0), 31);
            c->r[8] = c->hi;
            mult(c, c->r[6], c->r[24]);
            c->r[2] = c->r[8] + ARG(0);
            c->r[8] = SRA(c->r[2], 6);
            ARG(0) = c->r[8] - c->r[9];             /* left gain */
            c->r[3] = c->hi;
            mult(c, ARG(0), c->r[5]);
            c->r[9] = c->r[3] + c->r[6];
            c->r[6] = SRA(c->r[9], 6);
            c->r[2] = c->r[6] - c->r[10];           /* right gain */
            c->r[3] = c->lo;
            mult(c, c->r[2], c->r[7]);
            c->r[10] = SRA(c->r[3], 31);
            c->r[5] = c->r[10] >> 20;
            c->r[7] = c->r[3] + c->r[5];
            c->r[10] = SRA(c->r[7], 12);            /* left */
            c->r[9] = c->lo;
            ARG(0) = SRA(c->r[9], 31);
            c->r[8] = ARG(0) >> 20;
            c->r[6] = c->r[9] + c->r[8];
            c->r[8] = SRA(c->r[6], 12);             /* right */
            f_089EC76C(c);
            return;
        }
    }
    /* mono */
    c->r[3] = *W(e + 56);
    c->r[12] = *W(e + 12);
    c->r[10] = *W(e + 8);
    c->r[9] = (uint32_t)S16(c->r[14]);
    mult(c, c->r[12], c->r[3]);
    c->r[12] = c->r[15] << 2;
    c->r[6] = c->lo;
    mult(c, c->r[10], c->r[3]);
    c->r[10] = SRA(c->r[6], 31);
    c->r[2] = c->lo;
    mult(c, c->r[2], c->r[24]);
    c->r[8] = SRA(c->r[2], 31);
    c->r[7] = c->hi;
    mult(c, c->r[6], c->r[24]);
    c->r[5] = c->r[7] + c->r[2];
    ARG(0) = SRA(c->r[5], 6);
    c->r[5] = ARG(0) - c->r[8];                     /* left gain */
    c->r[3] = c->hi;
    c->r[8] = c->r[3] + c->r[6];
    c->r[7] = SRA(c->r[8], 6);
    c->r[2] = c->r[7] - c->r[10];                   /* right gain */
    mult(c, c->r[2], c->r[9]);
    c->r[8] = c->lo;
    mult(c, c->r[5], c->r[9]);
    c->r[9] = SRA(c->r[8], 31);
    ARG(0) = c->r[9] >> 20;
    c->r[10] = c->r[8] + ARG(0);
    c->r[8] = SRA(c->r[10], 12);                    /* right */
    c->r[7] = c->lo;
    c->r[5] = SRA(c->r[7], 31);
    c->r[6] = c->r[5] >> 20;
    c->r[3] = c->r[7] + c->r[6];
    c->r[10] = SRA(c->r[3], 12);                    /* left */
    f_089EC76C(c);
}
#undef SRA
