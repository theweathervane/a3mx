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
void f_08804748(Cpu *c); void f_0880477C(Cpu *c); void f_088054F0(Cpu *c); void f_089E31E0(Cpu *c);
void f_089E3248(Cpu *c); void f_089E32CC(Cpu *c); void f_089E34E0(Cpu *c); void f_089F3470(Cpu *c);
void hle___sceSasCoreWithMix(Cpu *c); void hle_sceAudioChangeChannelVolume(Cpu *c); void hle_sceAudioOutputPanned(Cpu *c); void hle_sceGeUnsetCallback(Cpu *c);
void hle_sceIoDevctl(Cpu *c); void hle_sceKernelDeleteCallback(Cpu *c); void hle_sceKernelDeleteEventFlag(Cpu *c); void hle_sceKernelStdin(Cpu *c);
void hle_sceKernelStdout(Cpu *c); void hle_scePowerUnregisterCallback(Cpu *c); void hle_sceUtilitySavedataInitStart(Cpu *c);

void hle_sceKernelStdout(Cpu *c); void hle_sceKernelStdin(Cpu *c); void hle_sceUtilitySavedataInitStart(Cpu *c);
void hle_scePowerUnregisterCallback(Cpu *c); void hle_sceKernelDeleteCallback(Cpu *c); void hle_sceIoDevctl(Cpu *c);
void hle_sceKernelDeleteEventFlag(Cpu *c); void hle_sceGeUnsetCallback(Cpu *c);
void hle_sceAudioChangeChannelVolume(Cpu *c); void hle_sceAudioOutputPanned(Cpu *c); void hle___sceSasCoreWithMix(Cpu *c);

/* (fd, a1, a2): a file read's descriptor to handle (0 stdin, 1 stdout, 2 stderr by
 * 0x0880477C, others as they are), then the read at 0x08804748. A 0x10 frame (s0, s1, ra). */
SFA_FUNC(08804710, read_fd_handle) {
    c->r[29] -= 0x10;
    uint32_t sp = c->r[29];
    int32_t fd = (int32_t)ARG(0);
    c->r[3] = 1;
    *W(sp + 4) = c->r[17];
    c->r[17] = c->r[6];
    *W(sp) = c->r[16];
    c->r[16] = c->r[5];
    *W(sp + 8) = c->r[31];
    if (fd == 1) { c->r[31] = 0x088047ACu; hle_sceKernelStdout(c); f_08804748(c); return; }
    c->r[3] = fd < 2;
    c->r[5] = 2;
    if (fd < 2) {
        if (fd != 0) c->r[2] = (uint32_t)fd;
        else { c->r[31] = 0x0880479Cu; hle_sceKernelStdin(c); }
        f_08804748(c);
        return;
    }
    if (fd == 2) { f_0880477C(c); return; }
    c->r[2] = (uint32_t)fd;
    f_08804748(c);
}

/* The save data dialog's start (mode 8, the 20-byte buffer 0x08D64DDC cleared and linked at
 * +1488 of the parameters 0x08D64DF0 from 0x089E31E0), then the wait for it (0x089E34E0). A
 * 0x20 frame keeping s0..s2 that the wait pops. */
SFA_FUNC(089E347C, savedata_dialog_start) {
    c->r[29] -= 0x20;
    uint32_t sp = c->r[29];
    *W(sp + 24) = c->r[18];
    const uint32_t buf = 0x08D64DDCu, prm = 0x08D64DF0u;
    c->r[18] = buf;
    ARG(0) = buf; c->r[5] = 0;
    *W(sp + 16) = c->r[16];
    *W(sp + 20) = c->r[17];
    *W(sp + 28) = c->r[31];
    c->r[6] = 0x14;
    c->r[31] = 0x089E34A8u; f_089F3470(c);
    c->r[17] = prm;
    ARG(0) = prm; c->r[31] = 0x089E34B8u; f_089E31E0(c);
    c->r[16] = 8;
    *W(prm + 48) = 8;
    *W(prm + 1488) = c->r[18];
    ARG(0) = prm; c->r[31] = 0x089E34CCu; hle_sceUtilitySavedataInitStart(c);
    c->r[18] = 0xFFFFFFFFu;
    ARG(0) = 1; c->r[31] = 0x089E34D8u; f_088054F0(c);
    c->r[31] = 0x089E34E0u; f_089E32CC(c);
    f_089E34E0(c);
}

/* The save data size check's start (mode 7 on the parameters 0x08D5C7C0 from 0x089E3248):
 * -1 when it does not start, else the state 0x08AD3D38 0x101 and 0. */
SFA_FUNC(089E3E00, savedata_size_start) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    const uint32_t prm = 0x08D5C7C0u;
    c->r[16] = prm;
    ARG(0) = prm;
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0;
    c->r[31] = 0x089E3E20u; f_089E3248(c);
    *W(prm + 48) = 7;
    ARG(0) = prm; c->r[31] = 0x089E3E30u; hle_sceUtilitySavedataInitStart(c);
    uint32_t neg = c->r[2] & 0x80000000u;
    ARG(0) = 0x101;
    if (neg) c->r[2] = 0xFFFFFFFFu;
    else {
        c->r[5] = 0x08AD0000u;
        *W(0x08AD3D38u) = 0x101;
        c->r[2] = 0;
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* The system callbacks' removal at exit: the power callback (0x08AD7CD8), the exit callback
 * (0x08D64DD8), and the memory stick callback (0x08D64DD4, unregistered from the ms device
 * by devctl 0x02415822) deleted. A 0x30 frame keeping s0. */
SFA_FUNC(089E3FC8, system_callbacks_remove) {
    c->r[29] -= 0x30;
    uint32_t sp = c->r[29];
    *W(sp + 36) = c->r[16];
    *W(sp + 40) = c->r[31];
    ARG(0) = *W(0x08AD7CD8u);
    c->r[31] = 0x089E3FE0u; hle_scePowerUnregisterCallback(c);
    ARG(0) = *W(0x08D64DD8u);
    c->r[31] = 0x089E3FECu; hle_sceKernelDeleteCallback(c);
    c->r[16] = 0x08D60000u;
    *W(sp + 32) = *W(0x08D64DD4u);
    ARG(0) = 0x08A01DC0u; c->r[5] = 0x02415822u; c->r[6] = sp + 0x20; c->r[7] = 4; c->r[8] = 0; c->r[9] = 0;
    c->r[31] = 0x089E401Cu; hle_sceIoDevctl(c);
    ARG(0) = *W(0x08D64DD4u);
    c->r[31] = 0x089E4024u; hle_sceKernelDeleteCallback(c);
    c->r[16] = *W(sp + 36);
    c->r[31] = *W(sp + 40);
    c->r[29] += 0x30;
}

/* The display list system's shutdown: its event flag (0x08E692FC) deleted and the GE callback
 * (+32 of 0x08E69300) removed, the state's +0 cleared; 0x80000001 when it was not up, else 0. */
SFA_FUNC(089E7838, list_system_shutdown) {
    c->r[29] -= 0x10;
    uint32_t sp = c->r[29];
    *W(sp) = c->r[16];
    const uint32_t st = 0x08E69300u;
    c->r[16] = 0x08E70000u;
    c->r[2] = 0x80000000u;
    ARG(0) = *W(st);
    *W(sp + 4) = c->r[17];
    c->r[3] = 0x80000001u;
    c->r[17] = st;
    *W(sp + 8) = c->r[31];
    if (ARG(0) != 0) {
        c->r[3] = 0x08E70000u;
        ARG(0) = *W(0x08E692FCu);
        c->r[31] = 0x089E786Cu; hle_sceKernelDeleteEventFlag(c);
        ARG(0) = *W(st + 32);
        c->r[31] = 0x089E7874u; hle_sceGeUnsetCallback(c);
        *W(st) = 0;
        c->r[3] = 0;
    }
    c->r[31] = *W(sp + 8);
    c->r[17] = *W(sp + 4);
    c->r[16] = *W(sp);
    c->r[2] = c->r[3];
    c->r[29] += 0x10;
}

/* (ch, left, right): an audio channel's (0..3, the 0x08E72FB8 table) volumes, each up to
 * 0x8000; 0x80440010 / 0x8044000A for bad arguments. */
SFA_FUNC(089EB458, audio_channel_volume) {
    uint32_t ch = ARG(0);
    c->r[29] -= 0x10;
    c->r[9] = 0x8000;
    c->r[2] = 0x80440000u;
    c->r[10] = ch < 4;
    *W(c->r[29]) = c->r[31];
    c->r[7] = 0x80440010u;
    c->r[8] = c->r[9] < c->r[5];
    if (c->r[10] != 0) {
        c->r[10] = 0x80440000u;
        c->r[9] = c->r[9] < c->r[6];
        c->r[7] = 0x8044000Au;
        if (c->r[8] == 0) {
            c->r[11] = 0x08E70000u;
            c->r[7] = ch << 2;
            c->r[8] = 0x08E72FB8u;
            ARG(0) = 0x80440000u;
            c->r[3] = c->r[7] + c->r[8];
            c->r[7] = 0x8044000Au;
            if (c->r[9] == 0) {
                ARG(0) = *W(c->r[3]);
                c->r[31] = 0x089EB4ACu; hle_sceAudioChangeChannelVolume(c);
                c->r[7] = c->r[2];
            }
        }
    }
    c->r[31] = *W(c->r[29]);
    c->r[2] = c->r[7];
    c->r[29] += 0x10;
}
/* (ch, left, right, buffer): an audio channel's panned output, the same checks. */
SFA_FUNC(089EB4C0, audio_output_panned) {
    uint32_t ch = ARG(0);
    c->r[29] -= 0x10;
    c->r[10] = 0x8000;
    c->r[2] = 0x80440000u;
    c->r[11] = ch < 4;
    *W(c->r[29]) = c->r[31];
    c->r[8] = 0x80440010u;
    c->r[9] = c->r[10] < c->r[5];
    if (c->r[11] != 0) {
        c->r[11] = 0x80440000u;
        c->r[10] = c->r[10] < c->r[6];
        c->r[8] = 0x8044000Au;
        if (c->r[9] == 0) {
            c->r[12] = 0x08E70000u;
            c->r[8] = ch << 2;
            c->r[9] = 0x08E72FB8u;
            ARG(0) = 0x80440000u;
            c->r[3] = c->r[8] + c->r[9];
            c->r[8] = 0x8044000Au;
            if (c->r[10] == 0) {
                ARG(0) = *W(c->r[3]);
                c->r[31] = 0x089EB514u; hle_sceAudioOutputPanned(c);
                c->r[8] = c->r[2];
            }
        }
    }
    c->r[31] = *W(c->r[29]);
    c->r[2] = c->r[8];
    c->r[29] += 0x10;
}

/* (samples, buffer, volume): the SAS core mixes `samples` (a non-zero multiple of 64) into the
 * buffer; 0x80420100 before the core is up, 0x80420005 for a bad count. */
SFA_FUNC(089EC93C, sas_core_mix) {
    uint32_t n = ARG(0);
    c->r[7] = 0x08E70000u;
    c->r[9] = *W(0x08E73000u);
    c->r[29] -= 0x10;
    c->r[3] = 0x80420000u;
    *W(c->r[29]) = c->r[31];
    c->r[8] = c->r[5];
    c->r[7] = c->r[6];
    c->r[2] = 0x80420100u;
    if (c->r[9] != 0) {
        c->r[5] = 0x80420000u;
        c->r[3] = n & 0x3F;
        c->r[2] = 0x80420005u;
        if (n != 0) {
            c->r[2] = 0x08E70000u;
            c->r[6] = c->r[8];
            c->r[8] = 0x80420000u;
            c->r[5] = n;
            ARG(0) = 0x08E73040u;
            c->r[2] = 0x80420005u;
            if (c->r[3] == 0) { c->r[31] = 0x089EC994u; hle___sceSasCoreWithMix(c); }
        }
    }
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}
