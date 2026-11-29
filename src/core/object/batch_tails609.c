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
void f_089EC93C(Cpu *c); void f_089ECADC(Cpu *c); void f_089ECECC(Cpu *c); void f_089ECF08(Cpu *c);
void f_089F1584(Cpu *c); void f_089F15D8(Cpu *c); void f_089F29C0(Cpu *c); void f_089F2BC8(Cpu *c);

/* The voice lists: eight lists of voice pointers at 0x08E75334 + 0x80 k, their counts at
 * 0x08E74514 + 4 k; a voice's +1 is the list state it is in. */
#define VBASE 0x08E70000u

/* (a0, a1, a2): the sound frame's voice update. Unless 0x08AD81EC is -1 (returns -1): voices
 * waiting to stop are keyed off (0x089ECADC) and those finished let go (0x089F29C0), each moved
 * on: list 2 to list 3 (state 5, key off only), list 4 to list 1 (state 3), list 6 to list 5
 * (state 7), list 0 to list 1 (state 3, let go only), list 7 to list 5 (state 7, let go only);
 * the lists left empty. Then 0x089F2BC8 and the mixer's set-up 0x089EC93C (a0, a1, a2; below 0
 * returns -1); with the playing mask (0x089ECECC) the voices of 0x08E74534 (count 0x08E74508)
 * are walked from the first (0x089ECF08 its position into +4), a voice whose bit is set and in
 * state 5 / 3 / 7 moving to its list's end (0x089F15D8), the rest on to the next (0x089F1584).
 * With no voices it returns 0. A 0x30 frame keeping s0..s7, fp and ra. */
SFA_FUNC(089F1280, voices_update) {
    c->r[3] = 0x08AE0000u;
    c->r[7] = *W(0x08AD81ECu);
    c->r[29] -= 0x30;
    uint32_t sp = c->r[29];
    *W(sp + 28) = c->r[23];
    c->r[23] = c->r[5];
    c->r[5] = 0xFFFFFFFFu;
    *W(sp + 32) = c->r[30];
    c->r[30] = c->r[6];
    *W(sp + 24) = c->r[22];
    c->r[22] = ARG(0);
    ARG(0) = 0xFFFFFFFFu;
    *W(sp + 36) = c->r[31];
    *W(sp + 20) = c->r[21];
    *W(sp + 16) = c->r[20];
    *W(sp + 12) = c->r[19];
    *W(sp + 8) = c->r[18];
    *W(sp + 4) = c->r[17];
    *W(sp) = c->r[16];
    if (c->r[7] == c->r[5]) goto out;

    /* list 2 -> list 3, keyed off */
    c->r[19] = VBASE;
    ARG(0) = *W(VBASE + 17692);
    c->r[17] = 0;
    if (ARG(0) != 0) {
        c->r[5] = VBASE; c->r[2] = VBASE;
        c->r[21] = VBASE + 0x54B4;
        c->r[16] = VBASE + 0x5434;
        c->r[18] = VBASE;
        c->r[20] = 5;
        do {
            c->r[14] = *W(c->r[16]);
            c->r[17]++;
            ARG(0) = *B(c->r[14]); c->r[31] = 0x089F1304u; f_089ECADC(c);
            c->r[12] = *W(c->r[18] + 17696);
            c->r[9] = *W(c->r[16]);
            c->r[13] = c->r[12] << 2;
            c->r[11] = c->r[13] + c->r[21];
            c->r[10] = c->r[12] + 1;
            *W(c->r[11]) = c->r[9];
            *W(c->r[18] + 17696) = c->r[10];
            *B(c->r[9] + 1) = (uint8_t)c->r[20];
            c->r[8] = *W(c->r[19] + 17692);
            c->r[6] = c->r[17] < c->r[8];
            c->r[16] += 4;
        } while (c->r[6] != 0);
    }
    /* list 4 -> list 1, keyed off and let go */
    c->r[20] = VBASE;
    c->r[15] = *W(VBASE + 17700);
    *W(c->r[19] + 17692) = 0;
    c->r[17] = 0;
    if (c->r[15] != 0) {
        c->r[16] = VBASE; c->r[18] = VBASE;
        c->r[21] = VBASE + 0x53B4;
        c->r[19] = 3;
        c->r[16] = VBASE + 0x5534;
        do {
            c->r[8] = *W(c->r[16]);
            c->r[17]++;
            ARG(0) = *B(c->r[8]); c->r[31] = 0x089F1370u; f_089ECADC(c);
            ARG(0) = *W(c->r[16]); c->r[31] = 0x089F1378u; f_089F29C0(c);
            c->r[6] = *W(c->r[18] + 17688);
            c->r[7] = *W(c->r[16]);
            c->r[3] = c->r[6] << 2;
            c->r[5] = c->r[3] + c->r[21];
            ARG(0) = c->r[6] + 1;
            *W(c->r[5]) = c->r[7];
            *W(c->r[18] + 17688) = ARG(0);
            *B(c->r[7] + 1) = (uint8_t)c->r[19];
            c->r[25] = *W(c->r[20] + 17700);
            c->r[24] = c->r[17] < c->r[25];
            c->r[16] += 4;
        } while (c->r[24] != 0);
    }
    /* list 6 -> list 5, keyed off and let go */
    c->r[18] = VBASE;
    c->r[19] = *W(VBASE + 17708);
    *W(c->r[20] + 17700) = 0;
    c->r[17] = 0;
    if (c->r[19] != 0) {
        c->r[20] = VBASE; c->r[9] = VBASE;
        c->r[16] = VBASE + 0x5634;
        c->r[21] = VBASE + 0x55B4;
        c->r[19] = VBASE;
        c->r[20] = 7;
        do {
            c->r[25] = *W(c->r[16]);
            c->r[17]++;
            ARG(0) = *B(c->r[25]); c->r[31] = 0x089F13E4u; f_089ECADC(c);
            ARG(0) = *W(c->r[16]); c->r[31] = 0x089F13ECu; f_089F29C0(c);
            c->r[15] = *W(c->r[19] + 17704);
            c->r[12] = *W(c->r[16]);
            c->r[24] = c->r[15] << 2;
            c->r[14] = c->r[24] + c->r[21];
            c->r[13] = c->r[15] + 1;
            *W(c->r[14]) = c->r[12];
            *W(c->r[19] + 17704) = c->r[13];
            *B(c->r[12] + 1) = (uint8_t)c->r[20];
            c->r[11] = *W(c->r[18] + 17708);
            c->r[10] = c->r[17] < c->r[11];
            c->r[16] += 4;
        } while (c->r[10] != 0);
    }
    /* list 0 -> list 1, let go */
    c->r[19] = VBASE;
    c->r[21] = *W(VBASE + 17684);
    *W(c->r[18] + 17708) = 0;
    c->r[17] = 0;
    if (c->r[21] != 0) {
        c->r[18] = VBASE; c->r[2] = VBASE;
        c->r[21] = VBASE + 0x53B4;
        c->r[16] = VBASE + 0x5334;
        c->r[20] = 3;
        do {
            ARG(0) = *W(c->r[16]);
            c->r[17]++;
            c->r[31] = 0x089F1454u; f_089F29C0(c);
            c->r[9] = *W(c->r[18] + 17688);
            c->r[5] = *W(c->r[16]);
            c->r[3] = c->r[9] << 2;
            c->r[8] = c->r[3] + c->r[21];
            c->r[6] = c->r[9] + 1;
            *W(c->r[8]) = c->r[5];
            *W(c->r[18] + 17688) = c->r[6];
            *B(c->r[5] + 1) = (uint8_t)c->r[20];
            ARG(0) = *W(c->r[19] + 17684);
            c->r[7] = c->r[17] < ARG(0);
            c->r[16] += 4;
        } while (c->r[7] != 0);
    }
    /* list 7 -> list 5, let go */
    c->r[18] = VBASE;
    c->r[16] = *W(VBASE + 17712);
    *W(c->r[19] + 17684) = 0;
    c->r[17] = 0;
    if (c->r[16] != 0) {
        c->r[20] = VBASE;
        c->r[21] = VBASE + 0x55B4;
        c->r[16] = VBASE + 0x56B4;
        c->r[20] = 7;
        c->r[19] = VBASE;
        do {
            ARG(0) = *W(c->r[16]);
            c->r[17]++;
            c->r[31] = 0x089F14BCu; f_089F29C0(c);
            c->r[15] = *W(c->r[19] + 17704);
            c->r[12] = *W(c->r[16]);
            c->r[24] = c->r[15] << 2;
            c->r[14] = c->r[24] + c->r[21];
            c->r[13] = c->r[15] + 1;
            *W(c->r[14]) = c->r[12];
            *W(c->r[19] + 17704) = c->r[13];
            *B(c->r[12] + 1) = (uint8_t)c->r[20];
            c->r[11] = *W(c->r[18] + 17712);
            c->r[10] = c->r[17] < c->r[11];
            c->r[16] += 4;
        } while (c->r[10] != 0);
    }
    *W(c->r[18] + 17712) = 0;
    c->r[31] = 0x089F14F4u; f_089F2BC8(c);
    ARG(0) = c->r[22]; c->r[5] = c->r[23]; c->r[6] = c->r[30];
    c->r[31] = 0x089F1504u; f_089EC93C(c);
    {
        int failed = (int32_t)c->r[2] < 0;
        ARG(0) = 0xFFFFFFFFu;
        if (failed) goto out;
    }
    c->r[19] = VBASE;
    c->r[31] = 0x089F1514u; f_089ECECC(c);
    c->r[22] = *W(VBASE + 17672);
    c->r[18] = c->r[2];
    c->r[17] = 0;
    if (c->r[22] == 0) { ARG(0) = 0; goto out; }

    /* the first playing voice, the rest in 0x089F1584's loop */
    c->r[23] = VBASE;
    c->r[16] = VBASE + 0x4534;
    c->r[20] = 5;
    c->r[23] = VBASE;
    c->r[22] = VBASE;
    c->r[21] = 1;
    c->r[30] = 7;
    ARG(0) = *B(c->r[16]); c->r[31] = 0x089F1548u; f_089ECF08(c);
    c->r[7] = *B(c->r[16]);
    *W(c->r[16] + 4) = c->r[2];
    c->r[2] = c->r[18] >> (c->r[7] & 31);
    c->r[25] = c->r[2] & 1;
    c->r[13] = *W(c->r[19] + 17672);
    if (c->r[25] == 0) { f_089F1584(c); return; }
    c->r[3] = (uint32_t)S8(c->r[16] + 1);
    if (c->r[3] == c->r[20]) {
        /* state 5: to list 3 */
        c->r[3] = VBASE;
        c->r[9] = VBASE;
        ARG(0) = VBASE + 0x4520; c->r[5] = VBASE + 0x54B4;
        f_089F15D8(c); return;
    }
    ARG(0) = (int32_t)c->r[3] < 6;
    c->r[5] = 3;
    if (ARG(0) == 0) {
        if (c->r[3] != c->r[30]) { c->r[13] = *W(c->r[19] + 17672); f_089F1584(c); return; }
        /* state 7: to list 5 */
        c->r[11] = VBASE; c->r[10] = VBASE;
        ARG(0) = VBASE + 0x4528; c->r[5] = VBASE + 0x55B4;
        f_089F15D8(c); return;
    }
    c->r[8] = VBASE;
    if (c->r[3] == c->r[5]) {
        /* state 3: to list 1 */
        c->r[6] = VBASE;
        ARG(0) = VBASE + 0x4518; c->r[5] = VBASE + 0x53B4;
        f_089F15D8(c); return;
    }
    c->r[13] = *W(c->r[19] + 17672);
    f_089F1584(c);
    return;
out:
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
    c->r[2] = ARG(0);
    c->r[29] += 0x30;
}
#undef VBASE
