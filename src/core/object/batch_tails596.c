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
void f_089EBA74(Cpu *c); void f_089EC648(Cpu *c); void f_089EC6C8(Cpu *c); void f_089ECF08(Cpu *c);
void f_089F15D8(Cpu *c); void hle_sceAudioOutputBlocking(Cpu *c); void hle_sceKernelDelayThread(Cpu *c); void hle_sceKernelExitThread(Cpu *c);

void hle_sceAudioOutputBlocking(Cpu *c); void hle_sceKernelExitThread(Cpu *c); void hle_sceKernelDelayThread(Cpu *c);

/* The sound thread's loop test (its frame from 0x089EB958: s3 the buffer, s5 the argument,
 * s6 / s4 the buffers, s7 the base): until the quit flag (0x08E71C60) the mix passes go on
 * (fill 16 blocks by 0x089EBA74, play, flip; a 10 ms wait when there is nothing); then the
 * output is flushed and the thread exits. */
SFA_FUNC(089EBA0C, sound_thread_loop) {
    for (;;) {
        c->r[11] = *W(c->r[23] + 7264);
        c->r[5] = c->r[19] << 3;
        if (c->r[11] != 0) break;
        ARG(0) = c->r[5] - c->r[19];
        c->r[16] = ARG(0) << 8;
        ARG(0) = c->r[16] + c->r[22];
        c->r[31] = 0x089EB9B8u; f_089EBA74(c);
        c->r[20] = c->r[30] + 0x1CE4;
        if (c->r[2] == 0) {
            ARG(0) = 0x2710; c->r[31] = 0x089EBA6Cu; hle_sceKernelDelayThread(c);
            continue;
        }
        c->r[6] = c->r[16] + c->r[20];
        c->r[18] = c->r[16];
        c->r[17] = 0xE;
        c->r[16] = c->r[6] + 0x70;
        do {
            ARG(0) = c->r[16];
            c->r[17]--;
            c->r[31] = 0x089EB9DCu; f_089EBA74(c);
            c->r[16] += 0x70;
        } while ((int32_t)c->r[17] >= 0);
        ARG(0) = *W(c->r[21] + 4);
        c->r[6] = c->r[18] + c->r[20];
        c->r[5] = 0x8000;
        c->r[31] = 0x089EB9F4u; hle_sceAudioOutputBlocking(c);
        c->r[7] = c->r[19] + 1;
        c->r[10] = c->r[7] >> 31;
        c->r[9] = c->r[7] + c->r[10];
        c->r[8] = (uint32_t)((int32_t)c->r[9] >> 1);
        c->r[2] = c->r[8] << 1;
        c->r[19] = c->r[7] - c->r[2];
    }
    ARG(0) = *W(c->r[21] + 4); c->r[5] = 0; c->r[6] = 0;
    c->r[31] = 0x089EBA28u; hle_sceAudioOutputBlocking(c);
    ARG(0) = 0; c->r[31] = 0x089EBA30u; hle_sceKernelExitThread(c);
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
    c->r[2] = 0;
    c->r[29] += 0x30;
}

/* The volume ramp's mix step (its frame from 0x089EC5BC: s0 the stereo samples, t4 / t6 the
 * position, t7 the count, t2 / t0 the two channel values, t3 the voice): the pair added in
 * and clamped to 16 bits; after 28 samples the frame pops, else the next volume (+56: 0x7F
 * without the ramp bit, then 0x089EC6C8; else the ramp's (+60 - +64) * 127 / +60, then
 * 0x089EC648). */
SFA_FUNC(089EC76C, volume_mix_step) {
    c->r[5] = c->r[12] + c->r[16];
    c->r[2] = (uint32_t)S16(c->r[5]);
    c->r[6] = 0x7FFF;
    c->r[3] = 0xFFFF8000u;
    ARG(0) = c->r[2] + c->r[10];
    c->r[10] = (uint32_t)S16(c->r[5] + 2);
    c->r[9] = (uint32_t)MIN((int32_t)c->r[6], (int32_t)ARG(0));
    c->r[12] = (int32_t)c->r[9] < -32768;
    c->r[2] = c->r[10] + c->r[8];
    c->r[8] = (uint32_t)MIN((int32_t)c->r[6], (int32_t)c->r[2]);
    c->r[15]++;
    ARG(0) = (int32_t)c->r[8] < -32768;
    if (c->r[12] != 0) c->r[9] = c->r[3];
    if (ARG(0) != 0) c->r[8] = c->r[3];
    c->r[12] = (int32_t)c->r[15] < 28;
    *H(c->r[5]) = (uint16_t)c->r[9];
    c->r[14] += 2;
    *H(c->r[5] + 2) = (uint16_t)c->r[8];
    if (c->r[12] == 0) {
        c->r[18] = *W(c->r[29] + 8);
        c->r[17] = *W(c->r[29] + 4);
        c->r[16] = *W(c->r[29]);
        c->r[29] += 0x10;
        return;
    }
    uint32_t v = c->r[11];
    c->r[6] = *W(v + 24);
    c->r[9] = 0x100000;
    c->r[8] = c->r[6] & c->r[9];
    c->r[12] = 0x7F;
    if (c->r[8] == 0) { *W(v + 56) = 0x7F; f_089EC6C8(c); return; }
    ARG(0) = *W(v + 60);
    c->r[5] = *W(v + 64);
    if (ARG(0) == 0) rt_break(c, 0x089EC628u);
    c->r[3] = ARG(0) - c->r[5];
    c->r[12] = c->r[3] << 7;
    c->r[10] = c->r[12] - c->r[3];
    DIV(c, c->r[10], ARG(0));
    c->r[2] = c->lo;
    *W(v + 56) = c->r[2];
    if ((int32_t)c->r[2] < 0) *W(v + 56) = 0;
    f_089EC648(c);
}

/* (x, obj, a2, push; t1 the kind): a push's carry onto a fighter: kind 5 needs x's +135, other
 * kinds the obj's +810 not 4; with +588 the push grows by an eighth. The push comes off +112
 * (kept at 0 or more in the training mode 2, or with a2's +8 bit 7), and adds into +778
 * (+782 the push, +780 the most). */
SFA_FUNC(08872A98, push_carry) {
    uint32_t o = c->r[5];
    c->r[8] = 5;
    if (c->r[9] == c->r[8]) {
        ARG(0) = (uint32_t)S8(ARG(0) + 135);
        if (ARG(0) == 0) return;
    }
    ARG(0) = (uint32_t)S8(o + 810);
    c->r[8] = 4;
    if (ARG(0) == c->r[8]) return;
    c->r[9] = (uint32_t)S8(o + 588);
    c->r[8] = 2;
    ARG(0) = (uint32_t)S16(o + 778);
    if (c->r[9] != 0) {
        c->r[9] = (uint32_t)((int32_t)c->r[7] >> 3);
        c->r[7] = (uint32_t)(int32_t)(int16_t)(c->r[7] + c->r[9]);
    }
    c->r[9] = (uint32_t)S16(o + 112);
    c->r[10] = 0x08E70000u;
    c->r[9] -= c->r[7];
    *H(o + 112) = (uint16_t)c->r[9];
    c->r[9] = (uint32_t)S8(0x08E75910u + 114);
    int floor0;
    if (c->r[9] == c->r[8]) floor0 = 1;
    else {
        c->r[6] = *B(c->r[6] + 8);
        c->r[6] &= 0x80;
        floor0 = c->r[6] != 0;
    }
    if (floor0) {
        c->r[6] = (uint32_t)S16(o + 112);
        if ((int32_t)c->r[6] < 0) *H(o + 112) = 0;
    }
    ARG(0) += c->r[7];
    *H(o + 778) = (uint16_t)ARG(0);
    *H(o + 782) = (uint16_t)c->r[7];
    c->r[6] = (uint32_t)S16(o + 780);
    ARG(0) = (uint32_t)S16(o + 778);
    c->r[6] = (int32_t)c->r[6] < (int32_t)ARG(0);
    if (c->r[6] != 0) *H(o + 780) = (uint16_t)ARG(0);
}

/* The sequence slot loop (its frame: s0 the 0x68-byte slot, s1 the index, s2 the mask, s3 the
 * base, s4 / fp the kinds, t5 the slot count): each later slot's id refreshed (+4 from
 * 0x089ECF08 of its +0); the masked ones of kind s4, 3 or fp go to the loop body 0x089F15D8
 * with their table pair (0x08E74520 / 0x08E754B4, 0x08E74518 / 0x08E753B4, 0x08E74528 /
 * 0x08E755B4). The end returns 0. */
SFA_FUNC(089F1584, sequence_slot_loop) {
    for (;;) {
        c->r[17]++;
        c->r[12] = c->r[17] < c->r[13];
        c->r[16] += 0x68;
        if (c->r[12] == 0) break;
        ARG(0) = *B(c->r[16]);
        c->r[31] = 0x089F1548u; f_089ECF08(c);
        c->r[7] = *B(c->r[16]);
        *W(c->r[16] + 4) = c->r[2];
        c->r[2] = c->r[18] >> (c->r[7] & 31);
        c->r[25] = c->r[2] & 1;
        c->r[13] = *W(c->r[19] + 17672);
        if (c->r[25] == 0) continue;
        c->r[3] = (uint32_t)S8(c->r[16] + 1);
        if (c->r[3] == c->r[20]) {
            c->r[3] = 0x08E70000u;
            c->r[9] = 0x08E70000u;
            ARG(0) = 0x08E74520u; c->r[5] = 0x08E754B4u;
            f_089F15D8(c);
            return;
        }
        ARG(0) = (int32_t)c->r[3] < 6;
        c->r[5] = 3;
        if (ARG(0) == 0) {
            if (c->r[3] != c->r[30]) { c->r[13] = *W(c->r[19] + 17672); continue; }
            c->r[11] = 0x08E70000u;
            c->r[10] = 0x08E70000u;
            ARG(0) = 0x08E74528u; c->r[5] = 0x08E755B4u;
            f_089F15D8(c);
            return;
        }
        c->r[8] = 0x08E70000u;
        if (c->r[3] == c->r[5]) {
            c->r[6] = 0x08E70000u;
            ARG(0) = 0x08E74518u; c->r[5] = 0x08E753B4u;
            f_089F15D8(c);
            return;
        }
        c->r[13] = *W(c->r[19] + 17672);
    }
    ARG(0) = 0;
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
    c->r[2] = 0;
    c->r[29] += 0x30;
}
