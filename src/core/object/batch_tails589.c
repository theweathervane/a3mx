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
void f_088054F0(Cpu *c); void f_089E3158(Cpu *c); void f_089E32CC(Cpu *c); void f_089E36D0(Cpu *c);
void f_089E72F8(Cpu *c); void f_089E731C(Cpu *c); void f_089EB35C(Cpu *c); void hle_sceGeListEnQueue(Cpu *c);
void hle_sceKernelClearEventFlag(Cpu *c); void hle_sceKernelCreateThread(Cpu *c); void hle_sceKernelDelayThread(Cpu *c); void hle_sceKernelDeleteThread(Cpu *c);
void hle_sceKernelStartThread(Cpu *c); void hle_sceKernelWaitEventFlag(Cpu *c); void hle_sceKernelWaitThreadEnd(Cpu *c); void hle_sceUtilitySavedataInitStart(Cpu *c);

void hle_sceUtilitySavedataInitStart(Cpu *c); void hle_sceKernelWaitEventFlag(Cpu *c);
void hle_sceKernelClearEventFlag(Cpu *c); void hle_sceGeListEnQueue(Cpu *c);
void hle_sceKernelWaitThreadEnd(Cpu *c); void hle_sceKernelDeleteThread(Cpu *c);
void hle_sceKernelCreateThread(Cpu *c); void hle_sceKernelStartThread(Cpu *c); void hle_sceKernelDelayThread(Cpu *c);

/* The save data load: the parameters 0x08D653F0 (0x089E36D0 with 0x089E3158's name, the
 * 0x200-byte buffer 0x08D659F0) start the dialog, which is waited for (0x088054F0 /
 * 0x089E32CC). 0 when it loaded, -251 when there is no save (0xF7), else 0xFFFF0000. A 0x20
 * frame keeping s0 / s1. */
SFA_FUNC(089E372C, savedata_load) {
    c->r[29] -= 0x20;
    uint32_t sp = c->r[29];
    *W(sp + 16) = c->r[16];
    const uint32_t prm = 0x08D653F0u;
    c->r[16] = prm;
    *W(sp + 20) = c->r[17];
    *W(sp + 24) = c->r[31];
    c->r[31] = 0x089E3748u; f_089E3158(c);
    ARG(0) = prm; c->r[5] = c->r[2]; c->r[6] = 0x08D659F0u; c->r[7] = 0x200;
    c->r[31] = 0x089E3760u; f_089E36D0(c);
    ARG(0) = prm; c->r[31] = 0x089E3768u; hle_sceUtilitySavedataInitStart(c);
    c->r[17] = 0xFFFFFFFFu;
    do {
        ARG(0) = 1; c->r[31] = 0x089E3774u; f_088054F0(c);
        c->r[31] = 0x089E377Cu; f_089E32CC(c);
    } while (c->r[2] == c->r[17]);
    ARG(0) = *W(prm + 48);
    if (ARG(0) != 0) c->r[2] = 0xFFFF0000u;
    else {
        c->r[16] = *W(prm + 28);
        ARG(0) = 0xF7;
        if (c->r[16] == 0) c->r[2] = 0;
        else if (c->r[16] != 0xF7) c->r[2] = 0xFFFF0000u;
        else c->r[2] = 0xFFFFFF05u;
    }
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[31] = *W(sp + 24);
    c->r[29] += 0x20;
}

/* (id): waits until the display list `id` has left the queue 0x08E692D0 (its ids at +8, the
 * count +40), the queue's event flag (+44) waited for and cleared between looks. 0 once gone,
 * else the event call's error. A 0x20 frame keeping s0..s3. */
SFA_FUNC(089E7114, list_wait_done) {
    c->r[29] -= 0x20;
    uint32_t sp = c->r[29];
    *W(sp + 16) = c->r[31];
    *W(sp + 4) = c->r[17];
    *W(sp + 12) = c->r[19];
    c->r[19] = 0x08E70000u;
    *W(sp + 8) = c->r[18];
    const uint32_t q = 0x08E692D0u;
    c->r[18] = q;
    *W(sp) = c->r[16];
    c->r[16] = ARG(0) & 0xFFFF;
    c->r[7] = *W(q + 40);
    for (;;) {
        ARG(0) = 0;
        c->r[3] = q + 8;
        c->r[6] = (int32_t)ARG(0) < (int32_t)c->r[7];
        for (;;) {
            ARG(0)++;
            c->r[5] = (int32_t)ARG(0) < 16;
            if (c->r[6] == 0) break;
            c->r[8] = *H(c->r[3]);
            c->r[6] = 0;
            c->r[3] += 2;
            if (c->r[8] == c->r[16]) goto out;
            if (c->r[5] == 0) break;
            c->r[6] = (int32_t)ARG(0) < (int32_t)c->r[7];
        }
        c->r[17] = q;
        ARG(0) = *W(q + 44); c->r[6] = 0; c->r[5] = 1; c->r[7] = 0; c->r[8] = 0;
        c->r[31] = 0x089E7188u; hle_sceKernelWaitEventFlag(c);
        c->r[6] = c->r[2];
        if ((int32_t)c->r[2] < 0) goto out;
        ARG(0) = *W(q + 44); c->r[5] = 0xFFFFFFFEu;
        c->r[31] = 0x089E719Cu; hle_sceKernelClearEventFlag(c);
        if ((int32_t)c->r[2] < 0) { c->r[6] = c->r[2]; goto out; }
        c->r[7] = *W(q + 40);
    }
out:
    c->r[31] = *W(sp + 16);
    c->r[19] = *W(sp + 12);
    c->r[18] = *W(sp + 8);
    c->r[17] = *W(sp + 4);
    c->r[16] = *W(sp);
    c->r[2] = c->r[6];
    c->r[29] += 0x20;
}

/* (where, list, stall, callback arg, t0): a display list queued (the 16-byte argument block on
 * the stack: size 0x10, stall, the callback argument, t0) at the head for `where` 1
 * (0x089E731C) or the tail by sceGeListEnQueue; 0x08E692F8 cleared, 0x089E72F8 goes on. A 0x20
 * frame keeping s0. */
SFA_FUNC(089E7288, list_enqueue) {
    c->r[29] -= 0x20;
    uint32_t sp = c->r[29];
    c->r[3] = 0x10;
    c->r[9] = c->r[7];
    *W(sp + 16) = c->r[16];
    c->r[12] = ARG(0);
    c->r[16] = 0x08E70000u;
    ARG(0) = 0x08E70000u;
    *W(sp) = 0x10;
    c->r[3] = 1;
    c->r[10] = c->r[5];
    *W(0x08E692F8u) = 0;
    c->r[11] = 0x08E69300u;
    ARG(0) = c->r[5];
    *W(sp + 20) = c->r[31];
    c->r[7] = sp;
    c->r[5] = 0;
    *W(sp + 4) = c->r[6];
    *W(sp + 8) = c->r[9];
    *W(sp + 12) = c->r[8];
    if (c->r[12] == c->r[3]) { f_089E731C(c); return; }
    c->r[16] = 0x08E70000u;
    c->r[8] = 0x08E69300u;
    c->r[6] = *W(c->r[8] + 32);
    ARG(0) = c->r[10]; c->r[5] = 0; c->r[7] = sp;
    c->r[31] = 0x089E72F4u; hle_sceGeListEnQueue(c);
    ARG(0) = 0x08E69300u;
    f_089E72F8(c);
}

/* The sound thread's stop (state 0x08E71C5C 3): the eight channels released (0x089EB35C),
 * the thread told to end (0x08E71C60 1), waited for and deleted, the state back to 1; 0, or
 * 0x80440004 when it was not running. A 0x20 frame keeping s0..s3. */
SFA_FUNC(089EB5E0, sound_thread_stop) {
    c->r[29] -= 0x20;
    uint32_t sp = c->r[29];
    *W(sp + 12) = c->r[19];
    c->r[19] = 0x08E70000u;
    c->r[3] = 0x80440000u;
    c->r[2] = *W(0x08E71C5Cu);
    c->r[5] = 3;
    *W(sp + 16) = c->r[31];
    ARG(0) = 0x80440004u;
    *W(sp + 8) = c->r[18];
    *W(sp + 4) = c->r[17];
    *W(sp) = c->r[16];
    if (c->r[2] == c->r[5]) {
        c->r[16] = 0;
        ARG(0) = 0;
        do {
            c->r[16]++;
            c->r[31] = 0x089EB620u; f_089EB35C(c);
            ARG(0) = (int32_t)c->r[16] < 8;
            if (ARG(0) != 0) ARG(0) = c->r[16];
        } while ((int32_t)c->r[16] < 8);
        c->r[16] = 0x08E70000u;
        ARG(0) = *W(0x08E72FA4u);
        c->r[17] = 0x08E70000u;
        c->r[18] = 1;
        c->r[5] = 0;
        *W(0x08E71C60u) = 1;
        c->r[31] = 0x089EB648u; hle_sceKernelWaitThreadEnd(c);
        ARG(0) = *W(0x08E72FA4u);
        c->r[31] = 0x089EB650u; hle_sceKernelDeleteThread(c);
        *W(0x08E71C60u) = 0;
        ARG(0) = 0;
        *W(0x08E71C5Cu) = c->r[18];
    }
    c->r[31] = *W(sp + 16);
    c->r[19] = *W(sp + 12);
    c->r[18] = *W(sp + 8);
    c->r[17] = *W(sp + 4);
    c->r[16] = *W(sp);
    c->r[2] = ARG(0);
    c->r[29] += 0x20;
}

/* (priority): the sound thread's start: created (0x08A02884, entry 0x089EB958, 0x1000 stack)
 * with its id at 0x08E72FA4 and the priority at +8, started with the 12-byte block, a 10 ms
 * wait and the state 0x08E71C5C 3; 0, or 0x80440003 when it fails. A 0x10 frame keeping s0. */
SFA_FUNC(089EB8B4, sound_thread_start) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    uint32_t prio = ARG(0);
    c->r[5] = 0x08A00000u;
    c->r[16] = prio;
    c->r[2] = 0x089F0000u;
    ARG(0) = 0x08A02884u;
    c->r[7] = 0x1000;
    c->r[5] = 0x089EB958u;
    c->r[6] = prio;
    c->r[10] = 0x08E70000u;
    c->r[8] = 0;
    c->r[9] = 0;
    *W(c->r[29] + 4) = c->r[31];
    *W(0x08E71C60u) = 0;
    c->r[31] = 0x089EB8F0u; hle_sceKernelCreateThread(c);
    const uint32_t blk = 0x08E72FA4u;
    c->r[6] = 0x08E70000u;
    c->r[3] = 0x80440000u;
    c->r[7] = 0x80440003u;
    c->r[3] = blk;
    *W(blk) = c->r[2];
    ARG(0) = c->r[2];
    c->r[5] = 0xC;
    c->r[6] = c->r[3];
    if ((int32_t)c->r[2] >= 0) {
        *W(blk + 8) = c->r[16];
        c->r[31] = 0x089EB91Cu; hle_sceKernelStartThread(c);
        c->r[6] = 0x80440000u;
        ARG(0) = 0x2710;
        c->r[7] = 0x80440003u;
        if (c->r[2] == 0) {
            c->r[31] = 0x089EB934u; hle_sceKernelDelayThread(c);
            c->r[7] = 3;
            ARG(0) = 0x08E70000u;
            *W(0x08E71C5Cu) = 3;
            c->r[7] = 0;
        }
    }
    c->r[31] = *W(c->r[29] + 4);
    c->r[16] = *W(c->r[29]);
    c->r[2] = c->r[7];
    c->r[29] += 0x10;
}
