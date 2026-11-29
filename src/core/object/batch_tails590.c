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
void f_08807574(Cpu *c); void f_08807EF8(Cpu *c); void f_088080D8(Cpu *c); void f_08808144(Cpu *c);
void f_089E0DC4(Cpu *c); void f_089E2AA0(Cpu *c); void f_089E2E28(Cpu *c); void f_089EBA0C(Cpu *c);
void f_089EBA74(Cpu *c); void hle_sceAudioOutputBlocking(Cpu *c); void hle_sceIoLseek(Cpu *c); void hle_sceIoReadAsync(Cpu *c);
void hle_sceKernelDelayThread(Cpu *c); void hle_sceKernelExitThread(Cpu *c);

void hle_sceAudioOutputBlocking(Cpu *c); void hle_sceKernelExitThread(Cpu *c); void hle_sceKernelDelayThread(Cpu *c);
void hle_sceIoLseek(Cpu *c); void hle_sceIoReadAsync(Cpu *c);

/* (argc, argp): one pass of the sound thread. With the quit flag (0x08E71C60) the output is
 * flushed (sceAudioOutputBlocking with no samples) and the thread exits. Else the next of
 * the two 0x700-byte mix buffers at 0x08E71CE4 is filled: 0x089EBA74 on its first 0x70 block
 * (nothing to play: a 10 ms wait), then on its 15 others, the buffer played (volume 0x8000 on
 * argp's +4 channel) and the buffer index flipped; the loop goes on at 0x089EBA0C. Opens the
 * 0x30 frame (s0..s7, fp, ra) the loop keeps. */
SFA_FUNC(089EB958, sound_thread_pass) {
    c->r[29] -= 0x30;
    uint32_t sp = c->r[29];
    *W(sp + 28) = c->r[23];
    c->r[23] = 0x08E70000u;
    c->r[3] = *W(0x08E71C60u);
    *W(sp + 20) = c->r[21];
    c->r[21] = c->r[5];
    *W(sp + 12) = c->r[19];
    c->r[19] = 0;
    *W(sp + 36) = c->r[31];
    *W(sp + 32) = c->r[30];
    *W(sp + 24) = c->r[22];
    *W(sp + 16) = c->r[20];
    *W(sp + 8) = c->r[18];
    *W(sp + 4) = c->r[17];
    *W(sp) = c->r[16];
    if (c->r[3] != 0) {
        ARG(0) = *W(c->r[21] + 4); c->r[5] = 0; c->r[6] = 0;
        c->r[31] = 0x089EBA28u; hle_sceAudioOutputBlocking(c);
        ARG(0) = 0; c->r[31] = 0x089EBA30u; hle_sceKernelExitThread(c);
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
        return;
    }
    const uint32_t bufs = 0x08E71CE4u;
    c->r[3] = 0x08E70000u;
    c->r[30] = 0x08E70000u;
    c->r[22] = bufs;
    c->r[5] = c->r[19] << 3;
    ARG(0) = c->r[5] - c->r[19];
    c->r[16] = ARG(0) << 8;                       /* the buffer's offset, 0x700 each */
    ARG(0) = c->r[16] + c->r[22];
    c->r[31] = 0x089EB9B8u; f_089EBA74(c);
    c->r[20] = bufs;
    if (c->r[2] == 0) {
        ARG(0) = 0x2710; c->r[31] = 0x089EBA6Cu; hle_sceKernelDelayThread(c);
        f_089EBA0C(c);
        return;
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
    c->r[19] = c->r[7] - c->r[2];                 /* the other buffer next */
    f_089EBA0C(c);
}

/* A whole-file read in the loader's 0x40 frame (s0 the file object, s1 the destination): the
 * size by two lseeks (to the end, back to 0, the offset pair at 0x08A03790) into +180, then
 * chunks of up to 0x8000 bytes (+164 sectors, +152 bytes) read into 0x08E76E20 by 0x088080D8
 * (a failed read goes to 0x08807574), finished by 0x08807EF8 and copied on (0x089E0DC4,
 * +140 the destination, +144 left). Then 0x08808144 and the size. */
SFA_FUNC(08807490, file_read_whole) {
    uint32_t f = c->r[16];
    ARG(0) = *W(f);
    c->r[5] = 0x08A00000u;
    c->r[19] = *W(0x08A03794u);
    c->r[18] = *W(0x08A03790u);
    c->r[8] = 2;
    c->r[7] = c->r[19];
    c->r[6] = c->r[18];
    c->r[31] = 0x088074B0u; hle_sceIoLseek(c);
    ARG(0) = c->r[2];
    c->r[5] = *W(f);
    *W(f + 180) = ARG(0);
    c->r[7] = c->r[19]; c->r[6] = c->r[18]; ARG(0) = c->r[5]; c->r[8] = 0;
    c->r[31] = 0x088074D0u; hle_sceIoLseek(c);
    ARG(0) = *W(f + 180);
    *W(f + 140) = c->r[17];
    *W(f + 144) = ARG(0);
    *W(f + 148) = (uint32_t)((int32_t)(ARG(0) + 0x7FF) >> 11);
    *W(f + 156) = 0;
    *W(f + 152) = 0;
    *W(f + 184) = 0;
    *W(f + 164) = 0;
    *W(f + 192) = 0;
    ARG(0) = *W(f + 144);
    *H(f + 210) = 0;
    if ((int32_t)ARG(0) > 0) {
        const uint32_t buf = 0x08E76E20u;
        c->r[17] = 0x8000;
        c->r[18] = 0x10;
        c->r[19] = buf;
        do {
            if ((int32_t)ARG(0) < 0x8000) {
                ARG(0) = *W(f + 148);
                c->r[5] = *W(f + 144);
                *W(f + 164) = ARG(0);
                *W(f + 152) = c->r[5];
            } else {
                *W(f + 164) = 0x10;
                *W(f + 152) = 0x8000;
            }
            ARG(0) = *W(f + 164) << 11;
            c->r[2] = *W(f);
            c->r[6] = ARG(0);
            ARG(0) = c->r[2];
            c->r[5] = buf;
            c->r[31] = 0x0880756Cu; f_088080D8(c);
            if (c->r[2] == 0) { f_08807574(c); return; }
            ARG(0) = c->r[2]; c->r[31] = 0x08807590u; f_08807EF8(c);
            *W(f + 136) = buf;
            c->r[6] = *W(f + 152);
            ARG(0) = *W(f + 140);
            c->r[5] = *W(f + 136);
            *W(f + 156) = c->r[6];
            c->r[31] = 0x088075A8u; f_089E0DC4(c);
            ARG(0) = *W(f + 140);
            c->r[5] = *W(f + 156);
            c->r[6] = *W(f + 144);
            ARG(0) += c->r[5];
            c->r[5] = *W(f + 156);
            *W(f + 140) = ARG(0);
            ARG(0) = c->r[6] - c->r[5];
            *W(f + 144) = ARG(0);
        } while ((int32_t)ARG(0) > 0);
    }
    ARG(0) = f; c->r[31] = 0x088075D4u; f_08808144(c);
    c->r[16] = *W(f + 180);
    c->r[2] = c->r[16];
    uint32_t sp = c->r[29];
    c->r[16] = *W(sp + 32);
    c->r[17] = *W(sp + 36);
    c->r[18] = *W(sp + 40);
    c->r[19] = *W(sp + 44);
    c->r[31] = *W(sp + 48);
    c->r[29] += 0x40;
}

/* An archive file's open and first read in the loader's 0x40 frame (s0 the file object, s1
 * the flags, +144 the size): the handle (+140) from 0x089E2AA0 (bit 7: the archive by the
 * flag bytes) or 0x089E2E28 ('SMPB', the low byte, bit 15); then the first chunk (up to
 * 0x8000 bytes) read asynchronously into 0x08E76E20, the state +172 9 (busy), 3 (started) or
 * 8 (failed). Returns 0. */
SFA_FUNC(088092DC, archive_open_read) {
    uint32_t f = c->r[16], fl = c->r[17];
    c->r[5] = fl & 0x80;
    ARG(0) = *W(f + 144);
    if (c->r[5] != 0) {
        c->r[6] = ARG(0);
        c->r[5] = (uint32_t)(int32_t)(int8_t)((fl >> 8) & 0xFF);
        ARG(0) = (uint32_t)(int32_t)(int8_t)(fl & 0x7F);
        c->r[31] = 0x0880930Cu; f_089E2AA0(c);
    } else {
        c->r[6] = ARG(0);
        c->r[7] = (fl >> 15) & 1;
        c->r[5] = (uint32_t)(int32_t)(int8_t)(fl & 0xFF);
        ARG(0) = 0x42504D53u;
        c->r[31] = 0x08809340u; f_089E2E28(c);
    }
    *W(f + 140) = c->r[2];
    uint32_t size = *W(f + 144);
    *W(f + 152) = 0;
    *W(f + 148) = (uint32_t)((int32_t)(size + 0x7FF) >> 11);
    c->r[5] = 0x8000;
    *W(f + 156) = 0;
    c->r[6] = (int32_t)size < 0x8000;
    *W(f + 164) = 0;
    c->r[5] = 0;
    if (c->r[6] != 0) {
        c->r[6] = *W(f + 148);
        c->r[5] = size;
        *W(f + 164) = c->r[6];
        *W(f + 156) = size;
        *W(f + 152) = size;
    } else {
        c->r[6] = 0x8000;
        *W(f + 164) = 0x10;
        *W(f + 156) = 0x8000;
        *W(f + 152) = 0x8000;
    }
    ARG(0) = *W(f);
    c->r[5] = *W(f + 164);
    c->r[6] = c->r[5] << 11;
    c->r[5] = 0x08E76E20u;
    c->r[31] = 0x08809428u; hle_sceIoReadAsync(c);
    c->r[5] = 0x80020329u;
    ARG(0) = c->r[2];
    if (c->r[2] == c->r[5]) *W(f + 172) = 9;
    else {
        ARG(0) = 8;
        if (c->r[2] != 0) *W(f + 172) = 8;
        else { ARG(0) = 3; *W(f + 172) = 3; }
    }
    if (c->r[2] == c->r[5]) ARG(0) = 9;
    c->r[2] = 0;
    uint32_t sp = c->r[29];
    c->r[16] = *W(sp + 32);
    c->r[17] = *W(sp + 36);
    c->r[18] = *W(sp + 40);
    c->r[19] = *W(sp + 44);
    c->r[31] = *W(sp + 48);
    c->r[29] += 0x40;
}
