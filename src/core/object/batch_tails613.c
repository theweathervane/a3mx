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
void f_0880A6CC(Cpu *c); void f_088212F4(Cpu *c); void f_08844C74(Cpu *c);

/* The number writer's digit loop, register for register (the original unrolls it with other
 * registers each time): from the top digit of r[v] (s0 the shift, 4 at the start, r[s] already
 * r[v] >> 4) down to the second-last, each digit's character into r[d] on: s3's digit table
 * once a non-zero digit has come (s1 cleared), s2's blank before. r[t] the digit / character,
 * r[f] the digit again, r[n] the next place. */
static void hex_digits(Cpu *c, int v, int d, int s, int t, int f, int n) {
    do {
        c->r[t] = c->r[s] & 0xF;
        c->r[f] = c->r[t];
        c->r[n] = c->r[d] + 1;
        if (c->r[f] != 0) c->r[17] = 0;
        c->r[t] = (uint32_t)S8(c->r[t] + (c->r[17] == 0 ? c->r[18] : c->r[19]));
        *B(c->r[d]) = (uint8_t)c->r[t];
        c->r[d] = c->r[n];
        c->r[16] = (c->r[16] - 4) & 0xFFFF;
        c->r[s] = c->r[v] >> (c->r[16] & 31);
    } while (c->r[16] != 0);
}

/* x +78 times 18: the fighter's 18-byte row in each text buffer. */
static uint32_t row18(Cpu *c, uint32_t x, int tmp) {
    uint32_t n = (uint32_t)S8(x + 78);
    c->r[tmp] = n << 4;
    c->r[tmp] = n + c->r[tmp];
    return n + c->r[tmp];
}

/* One of the record's byte counts (+off, plus 1) as digits (0x088212F4) into the buffer at
 * sp + slot (the fighter's row), drawn at x fp + dx. */
static void count_block(Cpu *c, uint32_t x, uint32_t off, uint32_t slot, uint32_t dx,
                        uint32_t back1, uint32_t back2) {
    uint32_t sp = c->r[29];
    ARG(0) = *W(sp + 40);
    c->r[17] = 1;
    ARG(0) = *B(ARG(0) + off);
    c->r[16] = 4;
    ARG(0) += 1;
    c->r[31] = back1; f_088212F4(c);
    ARG(0) = (uint32_t)S8(x + 78);
    c->r[5] = c->r[2];
    ARG(0) = row18(c, x, 7);
    c->r[6] = *W(sp + slot);
    ARG(0) += c->r[6];
    c->r[23] = (c->r[5] & 0xF) + c->r[18];
    c->r[6] = c->r[5] >> (c->r[16] & 31);
    hex_digits(c, 5, 4, 6, 7, 8, 6);
    c->r[5] = (uint32_t)S8(c->r[23]);
    c->r[6] = *W(sp + slot);
    *B(ARG(0)) = (uint8_t)c->r[5];
    ARG(0) = row18(c, x, 7) + c->r[6];
    c->r[5] = c->r[30] + dx;
    c->r[6] = (uint32_t)(int32_t)(int16_t)c->r[5];
    c->r[5] = 1; c->r[7] = c->r[20]; c->r[8] = 9;
    c->r[31] = back2; f_0880A6CC(c);
    *B(c->r[2] + 3) = (uint8_t)c->r[21];
}

/* (x): a fighter's record panel (x +78 the side, +88 its data; the record 0x09524AF0 + 0x354
 * side): its title (0x089FEA60, colour 5, 3 for the first side) at the panel's place
 * (0x092E88B2 / 0x092E88B6, x +22), the fighter's number (+5 of +88 and the side into the
 * 0x08A13010 table) as digits, then with a record (+0) its labels (0x089FEA68 / 0x089FEA88)
 * and counts: +4, the time +24 (0x08844C74), +5, +6 and +7, each one more, as digits into the
 * fighter's rows of 0x08A12F40.. (0x088212F4, leading zeroes blank); else the "no record"
 * text 0x089FEA8C. Each text gets kind 6 (+3). A 0x70 frame keeping s0..s7, fp and ra. */
SFA_FUNC(08844E60, record_panel_draw) {
    c->r[29] -= 0x70;
    uint32_t sp = c->r[29];
    uint32_t x = ARG(0);
    c->r[5] = (uint32_t)S8(x + 78);
    c->r[6] = 0x354;
    {
        int64_t m = (int64_t)(int32_t)c->r[5] * 0x354;
        c->lo = (uint32_t)m; c->hi = (uint32_t)((uint64_t)m >> 32);
    }
    c->r[6] = 0x09524AF0u;
    *W(sp + 60) = c->r[16];
    *W(sp + 68) = c->r[18];
    c->r[7] = c->lo;
    *W(sp + 72) = c->r[19];
    *W(sp + 76) = c->r[20];
    c->r[16] = *W(x + 88);
    c->r[6] = c->r[7] + 0x09524AF0u;
    *W(sp + 80) = c->r[21];
    *W(sp + 84) = c->r[22];
    c->r[21] = 5;
    *W(sp + 40) = c->r[6];
    c->r[20] = 0x08A12F40u;    /* the number buffers */
    c->r[19] = 0x08A12FC8u;    /* blank */
    c->r[18] = 0x08A12FBEu;    /* digits */
    c->r[22] = x;
    *W(sp + 64) = c->r[17];
    *W(sp + 88) = c->r[23];
    *W(sp + 92) = c->r[30];
    *W(sp + 96) = c->r[31];
    if (c->r[5] == 0) c->r[21] = 3;
    /* the title */
    c->r[5] = 0x092E88A0u;
    ARG(0) = (uint32_t)S16(x + 22);
    c->r[6] = (uint32_t)S16(0x092E88B2u);
    c->r[5] = (uint32_t)S16(0x092E88B6u);
    c->r[30] = (c->r[6] + 0x72) & 0xFFFF;
    ARG(0) = c->r[5] - ARG(0);
    c->r[23] = (ARG(0) + 0xF0) & 0xFFFF;
    ARG(0) = c->r[30] + 0x3D;
    c->r[5] = c->r[23] - 8;
    c->r[6] = ARG(0) << 16;
    *W(sp + 56) = c->r[23];
    ARG(0) = c->r[5] << 16;
    c->r[23] = (uint32_t)((int32_t)ARG(0) >> 16);
    c->r[21] &= 0xFF;
    c->r[6] = (uint32_t)((int32_t)c->r[6] >> 16);
    c->r[5] = 1; c->r[7] = c->r[23]; c->r[8] = c->r[21];
    ARG(0) = 0x089FEA60u;
    c->r[31] = 0x08844F38u; f_0880A6CC(c);
    *B(c->r[2] + 3) = 6;
    /* the fighter's number */
    ARG(0) = (uint32_t)S8(c->r[16] + 5) + (uint32_t)S8(x + 78) + 0x08A13010u;
    c->r[5] = 0x08A13010u;
    c->r[17] = 1;
    c->r[16] = 4;
    ARG(0) = (uint32_t)S8(ARG(0));
    c->r[31] = 0x08844F68u; f_088212F4(c);
    ARG(0) = c->r[2];
    c->r[6] = row18(c, x, 6) + c->r[20];
    c->r[5] = (ARG(0) & 0xF) + c->r[18];
    c->r[9] = c->r[23];
    c->r[23] = *W(sp + 56);
    c->r[7] = ARG(0) >> (c->r[16] & 31);
    hex_digits(c, 4, 6, 7, 8, 10, 7);
    ARG(0) = (uint32_t)S8(c->r[5]);
    *W(sp + 36) = c->r[9];
    *B(c->r[6]) = (uint8_t)ARG(0);
    c->r[5] = c->r[30] + 0x57;
    ARG(0) = row18(c, x, 6) + c->r[20];
    c->r[6] = (uint32_t)(int32_t)(int16_t)c->r[5];
    c->r[5] = 1; c->r[7] = c->r[9]; c->r[8] = 9;
    c->r[31] = 0x08845020u; f_0880A6CC(c);
    ARG(0) = 6;
    c->r[5] = *W(sp + 40);
    *B(c->r[2] + 3) = 6;
    c->r[5] = (uint32_t)S8(c->r[5]);
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        /* no record */
        c->r[6] = (uint32_t)(int32_t)(int16_t)(c->r[30] + 0xB8);
        c->r[7] = *W(sp + 36);
        c->r[5] = 2; c->r[8] = c->r[21];
        ARG(0) = 0x089FEA8Cu;
        c->r[31] = 0x088454FCu; f_0880A6CC(c);
        *B(c->r[2] + 3) = (uint8_t)c->r[16];
        goto out;
    }
    /* the record's labels */
    c->r[6] = (uint32_t)(int32_t)(int16_t)(c->r[30] + 0x3F);
    *W(sp + 56) = c->r[19];
    c->r[19] = c->r[20];
    c->r[7] = *W(sp + 36);
    c->r[5] = 1; c->r[8] = c->r[21];
    ARG(0) = 0x089FEA68u;
    c->r[31] = 0x08845064u; f_0880A6CC(c);
    ARG(0) = c->r[30] + 0x74;
    c->r[5] = c->r[23] - 7;
    c->r[6] = ARG(0) << 16;
    c->r[20] = (uint32_t)(int32_t)(int16_t)c->r[5];
    c->r[16] = 6;
    *B(c->r[2] + 3) = 6;
    c->r[6] = (uint32_t)((int32_t)c->r[6] >> 16);
    c->r[5] = 2; c->r[7] = c->r[20]; c->r[8] = c->r[21];
    ARG(0) = 0x089FEA88u;
    c->r[31] = 0x0884509Cu; f_0880A6CC(c);
    *B(c->r[2] + 3) = (uint8_t)c->r[16];
    /* +4 */
    ARG(0) = *W(sp + 40);
    c->r[17] = 1;
    ARG(0) = *B(ARG(0) + 4);
    c->r[16] = 4;
    ARG(0) += 1;
    c->r[31] = 0x088450B8u; f_088212F4(c);
    ARG(0) = (uint32_t)S8(x + 78);
    c->r[7] = c->r[19] + 6;
    c->r[5] = ARG(0) << 4;
    c->r[8] = c->r[19] + 9;
    *W(sp + 32) = c->r[7];
    c->r[5] = ARG(0) + c->r[5];
    c->r[9] = c->r[19] + 0xC;
    *W(sp + 44) = c->r[8];
    c->r[6] = c->r[2];
    ARG(0) = ARG(0) + c->r[5];
    c->r[7] = c->r[19] + 0xF;
    *W(sp + 48) = c->r[9];
    c->r[5] = c->r[19] + 3;
    c->r[23] = c->r[6] & 0xF;
    *W(sp + 52) = c->r[7];
    ARG(0) += c->r[5];
    c->r[23] += c->r[18];
    c->r[19] = *W(sp + 56);
    c->r[7] = c->r[6] >> (c->r[16] & 31);
    hex_digits(c, 6, 4, 7, 8, 9, 7);
    c->r[6] = (uint32_t)S8(c->r[23]);
    *B(ARG(0)) = (uint8_t)c->r[6];
    c->r[6] = c->r[30] + 0x96;
    ARG(0) = row18(c, x, 7) + c->r[5];
    c->r[6] = (uint32_t)(int32_t)(int16_t)c->r[6];
    c->r[5] = 2; c->r[7] = c->r[20]; c->r[8] = 9;
    c->r[31] = 0x0884518Cu; f_0880A6CC(c);
    c->r[21] = 6;
    *B(c->r[2] + 3) = 6;
    /* the time, +24 */
    ARG(0) = *W(sp + 40);
    c->r[17] = 1;
    ARG(0) = *W(ARG(0) + 24);
    c->r[16] = 4;
    c->r[31] = 0x088451A8u; f_08844C74(c);
    ARG(0) = c->r[2];
    c->r[31] = 0x088451B0u; f_088212F4(c);
    ARG(0) = (uint32_t)S8(x + 78);
    c->r[20] = c->r[2];
    c->r[5] = ARG(0) << 4;
    c->r[7] = *W(sp + 32);
    c->r[5] = ARG(0) + c->r[5];
    ARG(0) = ARG(0) + c->r[5];
    c->r[23] = (c->r[20] & 0xF) + c->r[18];
    ARG(0) += c->r[7];
    c->r[5] = c->r[20] >> (c->r[16] & 31);
    hex_digits(c, 20, 4, 5, 6, 8, 5);
    c->r[5] = (uint32_t)S8(c->r[23]);
    *B(ARG(0)) = (uint8_t)c->r[5];
    c->r[5] = c->r[30] + 0x130;
    ARG(0) = row18(c, x, 6);
    c->r[20] = *W(sp + 36);
    ARG(0) += c->r[7];
    c->r[6] = (uint32_t)(int32_t)(int16_t)c->r[5];
    c->r[5] = 1; c->r[7] = c->r[20]; c->r[8] = 9;
    c->r[31] = 0x08845264u; f_0880A6CC(c);
    *B(c->r[2] + 3) = (uint8_t)c->r[21];
    /* +5 and +6 */
    count_block(c, x, 5, 44, 0xC8, 0x08845280u, 0x08845334u);
    count_block(c, x, 6, 48, 0xE8, 0x08845350u, 0x08845404u);
    /* +7 */
    ARG(0) = *W(sp + 40);
    c->r[17] = 1;
    ARG(0) = *B(ARG(0) + 7);
    c->r[16] = 4;
    ARG(0) += 1;
    c->r[31] = 0x08845420u; f_088212F4(c);
    ARG(0) = (uint32_t)S8(x + 78);
    c->r[5] = c->r[2];
    ARG(0) = row18(c, x, 6);
    c->r[8] = *W(sp + 52);
    ARG(0) += c->r[8];
    c->r[23] = (c->r[5] & 0xF) + c->r[18];
    c->r[6] = c->r[5] >> (c->r[16] & 31);
    hex_digits(c, 5, 4, 6, 6, 9, 7);
    c->r[5] = (uint32_t)S8(c->r[23]);
    *B(ARG(0)) = (uint8_t)c->r[5];
    c->r[5] = c->r[30] + 0x108;
    ARG(0) = row18(c, x, 6) + c->r[8];
    c->r[6] = (uint32_t)(int32_t)(int16_t)c->r[5];
    c->r[5] = 1; c->r[7] = c->r[20]; c->r[8] = 9;
    c->r[31] = 0x088454D0u; f_0880A6CC(c);
    *B(c->r[2] + 3) = (uint8_t)c->r[21];
out:
    c->r[16] = *W(sp + 60);
    c->r[17] = *W(sp + 64);
    c->r[18] = *W(sp + 68);
    c->r[19] = *W(sp + 72);
    c->r[20] = *W(sp + 76);
    c->r[21] = *W(sp + 80);
    c->r[22] = *W(sp + 84);
    c->r[23] = *W(sp + 88);
    c->r[30] = *W(sp + 92);
    c->r[31] = *W(sp + 96);
    c->r[29] += 0x70;
}
