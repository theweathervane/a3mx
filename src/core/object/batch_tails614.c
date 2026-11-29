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
void f_0880A6CC(Cpu *c); void f_088212F4(Cpu *c); void f_08846714(Cpu *c);

/* The number writer's digit loop as 0x08846F8C has it (see 0x08844E60's: the same, with the
 * characters read unsigned): from the top digit of r[v] (s0 the shift, r[s] already r[v] >> 4)
 * down to the second-last, each digit's character into r[d] on, s2's blank until a non-zero
 * digit has come (s1 cleared), then s3's digits. */
static void digits_u(Cpu *c, int v, int d, int s, int t, int f, int n) {
    do {
        c->r[t] = c->r[s] & 0xF;
        c->r[f] = c->r[t];
        c->r[n] = c->r[d] + 1;
        if (c->r[f] != 0) c->r[17] = 0;
        c->r[t] = *B(c->r[t] + (c->r[17] == 0 ? c->r[18] : c->r[19]));
        *B(c->r[d]) = (uint8_t)c->r[t];
        c->r[d] = c->r[n];
        c->r[16] = (c->r[16] - 4) & 0xFFFF;
        c->r[s] = c->r[v] >> (c->r[16] & 31);
    } while (c->r[16] != 0);
}

/* x +78 times 18, the fighter's row in each text buffer, with r[tmp] left as the original's. */
static uint32_t row_of(Cpu *c, uint32_t x, int tmp) {
    uint32_t n = (uint32_t)S8(x + 78);
    c->r[tmp] = n << 4;
    c->r[tmp] = n + c->r[tmp];
    return n + c->r[tmp];
}

/* A record byte (+off, plus 1) as digits (0x088212F4) into the buffer at sp + slot, drawn at
 * s7 + dx. */
static void count_u(Cpu *c, uint32_t x, uint32_t off, uint32_t slot, uint32_t dx,
                    uint32_t back1, uint32_t back2) {
    uint32_t sp = c->r[29];
    ARG(0) = *W(sp + 44);
    c->r[17] = 1;
    ARG(0) = *B(ARG(0) + off);
    c->r[16] = 4;
    ARG(0) += 1;
    c->r[31] = back1; f_088212F4(c);
    c->r[5] = c->r[2];
    ARG(0) = row_of(c, x, 7);
    c->r[6] = *W(sp + slot);
    ARG(0) += c->r[6];
    c->r[30] = (c->r[5] & 0xF) + c->r[18];
    c->r[6] = c->r[5] >> (c->r[16] & 31);
    digits_u(c, 5, 4, 6, 7, 8, 6);
    c->r[5] = *B(c->r[30]);
    c->r[6] = *W(sp + slot);
    *B(ARG(0)) = (uint8_t)c->r[5];
    ARG(0) = row_of(c, x, 7) + c->r[6];
    c->r[5] = c->r[23] + dx;
    c->r[6] = (uint32_t)(int32_t)(int16_t)c->r[5];
    c->r[5] = 1; c->r[7] = c->r[20]; c->r[8] = 9;
    c->r[31] = back2; f_0880A6CC(c);
    *B(c->r[2] + 3) = (uint8_t)c->r[21];
}

/* (x): the other record panel, as 0x08844E60 with its own texts (0x089FEA98 title, 0x089FEAA0
 * / 0x089FEAC0 labels, 0x089FEAC4 "no record"), number table 0x08A133C3 and buffers
 * 0x08A131C8.. (blank 0x08A13262, digits 0x08A13258), the time through 0x08846714 and kind 5
 * texts; x 2 to the left. A 0x70 frame keeping s0..s7, fp and ra. */
SFA_FUNC(08846F8C, record_panel_draw_b) {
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
    *W(sp + 68) = c->r[16];
    *W(sp + 76) = c->r[18];
    c->r[7] = c->lo;
    *W(sp + 80) = c->r[19];
    *W(sp + 84) = c->r[20];
    c->r[16] = *W(x + 88);
    c->r[6] = c->r[7] + 0x09524AF0u;
    *W(sp + 88) = c->r[21];
    *W(sp + 92) = c->r[22];
    c->r[21] = 5;
    *W(sp + 44) = c->r[6];
    c->r[20] = 0x08A131C8u;    /* the number buffers */
    c->r[19] = 0x08A13262u;    /* blank */
    c->r[18] = 0x08A13258u;    /* digits */
    c->r[22] = x;
    *W(sp + 72) = c->r[17];
    *W(sp + 96) = c->r[23];
    *W(sp + 100) = c->r[30];
    *W(sp + 104) = c->r[31];
    if (c->r[5] == 0) c->r[21] = 3;
    /* the title */
    *W(sp + 60) = c->r[19];
    c->r[5] = 0x092E88A0u;
    ARG(0) = (uint32_t)S16(x + 22);
    c->r[6] = (uint32_t)S16(0x092E88B2u);
    c->r[5] = (uint32_t)S16(0x092E88B6u);
    c->r[6] += 0x70;
    ARG(0) = c->r[5] - ARG(0);
    c->r[30] = ARG(0) + 0xF0;
    c->r[19] = c->r[6] & 0xFFFF;
    ARG(0) = c->r[19] + 0x3D;
    c->r[30] &= 0xFFFF;
    c->r[23] = ARG(0) << 16;
    ARG(0) = c->r[30] - 6;
    c->r[6] = (uint32_t)((int32_t)c->r[23] >> 16);
    c->r[23] = (uint32_t)(int32_t)(int16_t)ARG(0);
    ARG(0) <<= 16;
    c->r[21] &= 0xFF;
    c->r[5] = 1;
    *W(sp + 64) = c->r[6];
    c->r[7] = c->r[23]; c->r[8] = c->r[21];
    ARG(0) = 0x089FEA98u;
    c->r[31] = 0x08847068u; f_0880A6CC(c);
    *B(c->r[2] + 3) = 5;
    /* the fighter's number */
    ARG(0) = (uint32_t)S8(c->r[16] + 5) + (uint32_t)S8(x + 78) + 0x08A133C3u;
    c->r[5] = 0x08A133C3u;
    c->r[17] = 1;
    c->r[16] = 4;
    ARG(0) = (uint32_t)S8(ARG(0));
    c->r[31] = 0x08847098u; f_088212F4(c);
    ARG(0) = c->r[2];
    c->r[6] = row_of(c, x, 6) + c->r[20];
    c->r[9] = c->r[19];
    c->r[5] = (ARG(0) & 0xF) + c->r[18];
    c->r[10] = c->r[23];
    c->r[19] = *W(sp + 60);
    c->r[23] = *W(sp + 64);
    c->r[7] = ARG(0) >> (c->r[16] & 31);
    digits_u(c, 4, 6, 7, 8, 11, 7);
    ARG(0) = *B(c->r[5]);
    *W(sp + 40) = c->r[10];
    *B(c->r[6]) = (uint8_t)ARG(0);
    *W(sp + 32) = c->r[9];
    ARG(0) = row_of(c, x, 5) + c->r[20];
    c->r[5] = c->r[9] + 0x57;
    c->r[6] = (uint32_t)(int32_t)(int16_t)c->r[5];
    c->r[5] = 1; c->r[7] = c->r[10]; c->r[8] = 9;
    c->r[31] = 0x0884715Cu; f_0880A6CC(c);
    ARG(0) = 5;
    c->r[5] = *W(sp + 44);
    *B(c->r[2] + 3) = 5;
    c->r[5] = (uint32_t)S8(c->r[5]);
    if (c->r[5] == 0) {
        /* no record */
        c->r[5] = *W(sp + 32);
        c->r[16] = ARG(0);
        c->r[6] = (uint32_t)(int32_t)(int16_t)(c->r[5] + 0xB8);
        c->r[7] = *W(sp + 40);
        c->r[5] = 2; c->r[8] = c->r[21];
        ARG(0) = 0x089FEAC4u;
        c->r[31] = 0x0884763Cu; f_0880A6CC(c);
        *B(c->r[2] + 3) = (uint8_t)c->r[16];
        goto out;
    }
    /* the record's labels */
    *W(sp + 64) = c->r[19];
    c->r[19] = c->r[20];
    c->r[7] = *W(sp + 40);
    c->r[5] = 1; c->r[6] = c->r[23]; c->r[8] = c->r[21];
    ARG(0) = 0x089FEAA0u;
    c->r[31] = 0x08847198u; f_0880A6CC(c);
    ARG(0) = *W(sp + 32) + 0x74;
    c->r[5] = c->r[30] - 7;
    c->r[6] = ARG(0) << 16;
    c->r[20] = (uint32_t)(int32_t)(int16_t)c->r[5];
    c->r[16] = 5;
    *B(c->r[2] + 3) = 5;
    c->r[6] = (uint32_t)((int32_t)c->r[6] >> 16);
    c->r[5] = 2; c->r[7] = c->r[20]; c->r[8] = c->r[21];
    ARG(0) = 0x089FEAC0u;
    c->r[31] = 0x088471D4u; f_0880A6CC(c);
    *B(c->r[2] + 3) = (uint8_t)c->r[16];
    /* +4 */
    ARG(0) = *W(sp + 44);
    c->r[17] = 1;
    ARG(0) = *B(ARG(0) + 4);
    c->r[16] = 4;
    ARG(0) += 1;
    c->r[31] = 0x088471F0u; f_088212F4(c);
    ARG(0) = (uint32_t)S8(x + 78);
    c->r[7] = c->r[19] + 6;
    c->r[5] = ARG(0) << 4;
    c->r[8] = c->r[19] + 9;
    *W(sp + 36) = c->r[7];
    c->r[5] = ARG(0) + c->r[5];
    c->r[9] = c->r[19] + 0xC;
    *W(sp + 48) = c->r[8];
    c->r[6] = c->r[2];
    ARG(0) = ARG(0) + c->r[5];
    c->r[7] = c->r[19] + 0xF;
    *W(sp + 52) = c->r[9];
    c->r[5] = c->r[19] + 3;
    c->r[30] = c->r[6] & 0xF;
    *W(sp + 56) = c->r[7];
    ARG(0) += c->r[5];
    c->r[30] += c->r[18];
    c->r[19] = *W(sp + 64);
    c->r[7] = c->r[6] >> (c->r[16] & 31);
    digits_u(c, 6, 4, 7, 8, 9, 7);
    c->r[6] = *B(c->r[30]);
    c->r[23] = *W(sp + 32);
    *B(ARG(0)) = (uint8_t)c->r[6];
    c->r[6] = c->r[23] + 0x96;
    ARG(0) = row_of(c, x, 7) + c->r[5];
    c->r[6] = (uint32_t)(int32_t)(int16_t)c->r[6];
    c->r[5] = 2; c->r[7] = c->r[20]; c->r[8] = 9;
    c->r[31] = 0x088472C8u; f_0880A6CC(c);
    c->r[21] = 5;
    *B(c->r[2] + 3) = 5;
    /* the time, +24 */
    ARG(0) = *W(sp + 44);
    c->r[17] = 1;
    ARG(0) = *W(ARG(0) + 24);
    c->r[16] = 4;
    c->r[31] = 0x088472E4u; f_08846714(c);
    ARG(0) = c->r[2];
    c->r[31] = 0x088472ECu; f_088212F4(c);
    ARG(0) = (uint32_t)S8(x + 78);
    c->r[20] = c->r[2];
    c->r[5] = ARG(0) << 4;
    c->r[7] = *W(sp + 36);
    c->r[5] = ARG(0) + c->r[5];
    ARG(0) = ARG(0) + c->r[5];
    c->r[30] = (c->r[20] & 0xF) + c->r[18];
    ARG(0) += c->r[7];
    c->r[5] = c->r[20] >> (c->r[16] & 31);
    digits_u(c, 20, 4, 5, 6, 8, 5);
    c->r[5] = *B(c->r[30]);
    *B(ARG(0)) = (uint8_t)c->r[5];
    c->r[5] = c->r[23] + 0x12E;
    ARG(0) = row_of(c, x, 6);
    c->r[20] = *W(sp + 40);
    ARG(0) += c->r[7];
    c->r[6] = (uint32_t)(int32_t)(int16_t)c->r[5];
    c->r[5] = 1; c->r[7] = c->r[20]; c->r[8] = 9;
    c->r[31] = 0x088473A0u; f_0880A6CC(c);
    *B(c->r[2] + 3) = (uint8_t)c->r[21];
    /* +5 and +6 */
    count_u(c, x, 5, 48, 0xC6, 0x088473BCu, 0x08847470u);
    count_u(c, x, 6, 52, 0xE6, 0x0884748Cu, 0x08847540u);
    /* +7 */
    ARG(0) = *W(sp + 44);
    c->r[17] = 1;
    ARG(0) = *B(ARG(0) + 7);
    c->r[16] = 4;
    ARG(0) += 1;
    c->r[31] = 0x0884755Cu; f_088212F4(c);
    c->r[5] = c->r[2];
    ARG(0) = row_of(c, x, 6);
    c->r[8] = *W(sp + 56);
    ARG(0) += c->r[8];
    c->r[30] = (c->r[5] & 0xF) + c->r[18];
    c->r[6] = c->r[5] >> (c->r[16] & 31);
    digits_u(c, 5, 4, 6, 6, 9, 7);
    c->r[5] = *B(c->r[30]);
    *B(ARG(0)) = (uint8_t)c->r[5];
    c->r[5] = c->r[23] + 0x106;
    ARG(0) = row_of(c, x, 6) + c->r[8];
    c->r[6] = (uint32_t)(int32_t)(int16_t)c->r[5];
    c->r[5] = 1; c->r[7] = c->r[20]; c->r[8] = 9;
    c->r[31] = 0x0884760Cu; f_0880A6CC(c);
    *B(c->r[2] + 3) = (uint8_t)c->r[21];
out:
    c->r[16] = *W(sp + 68);
    c->r[17] = *W(sp + 72);
    c->r[18] = *W(sp + 76);
    c->r[19] = *W(sp + 80);
    c->r[20] = *W(sp + 84);
    c->r[21] = *W(sp + 88);
    c->r[22] = *W(sp + 92);
    c->r[23] = *W(sp + 96);
    c->r[30] = *W(sp + 100);
    c->r[31] = *W(sp + 104);
    c->r[29] += 0x70;
}
