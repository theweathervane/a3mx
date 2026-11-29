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
void f_08804460(Cpu *c); void f_08804540(Cpu *c); void f_08804748(Cpu *c); void f_08804880(Cpu *c);
void f_089E5B24(Cpu *c); void f_089E72F8(Cpu *c); void f_089E7A7C(Cpu *c); void hle_sceAudioChangeChannelConfig(Cpu *c);
void hle_sceDisplayWaitVblankStart(Cpu *c); void hle_sceFontClose(Cpu *c); void hle_sceFontDoneLib(Cpu *c); void hle_sceGeBreak(Cpu *c);
void hle_sceGeContinue(Cpu *c); void hle_sceGeListEnQueueHead(Cpu *c); void hle_sceKernelCreateEventFlag(Cpu *c); void hle_sceKernelDeleteEventFlag(Cpu *c);
void hle_sceKernelSetEventFlag(Cpu *c); void hle_sceKernelStderr(Cpu *c); void hle_sceKernelStdin(Cpu *c); void hle_sceKernelWaitEventFlag(Cpu *c);

void hle_sceKernelStderr(Cpu *c); void hle_sceKernelStdin(Cpu *c); void hle_sceDisplayWaitVblankStart(Cpu *c);
void hle_sceFontClose(Cpu *c); void hle_sceFontDoneLib(Cpu *c); void hle_sceKernelCreateEventFlag(Cpu *c);
void hle_sceKernelDeleteEventFlag(Cpu *c); void hle_sceKernelWaitEventFlag(Cpu *c);
void hle_sceGeListEnQueueHead(Cpu *c); void hle_sceGeBreak(Cpu *c); void hle_sceGeContinue(Cpu *c);
void hle_sceKernelSetEventFlag(Cpu *c); void hle_sceAudioChangeChannelConfig(Cpu *c);

/* The boot code's standard handles: stderr's id on to 0x08804460 (a0). */
SFA_FUNC(08804520, boot_stderr_on) {
    c->r[31] = 0x08804528u; hle_sceKernelStderr(c);
    ARG(0) = c->r[2];
    f_08804460(c);
}
/* stdin's id, then 0x08804540 passes it on. */
SFA_FUNC(08804538, boot_stdin_on) {
    c->r[31] = 0x08804540u; hle_sceKernelStdin(c);
    f_08804540(c);
}
/* stderr's id for the print paths at 0x08804748 / 0x08804880. */
SFA_FUNC(0880477C, print_stderr_a) {
    c->r[31] = 0x08804784u; hle_sceKernelStderr(c);
    f_08804748(c);
}
SFA_FUNC(088048A4, print_stderr_b) {
    c->r[31] = 0x088048ACu; hle_sceKernelStderr(c);
    f_08804880(c);
}

/* Waits for the next vertical blank. */
SFA_FUNC(089E4940, wait_vblank) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[31];
    c->r[31] = 0x089E4950u; hle_sceDisplayWaitVblankStart(c);
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* Closes the font (0x08E65C6C) and its library (0x08E65C68) when the font system is up
 * (0x08AD7EFC). */
SFA_FUNC(089E4D54, font_shutdown) {
    c->r[29] -= 0x20;
    ARG(0) = *W(0x08AD7EFCu);
    *W(c->r[29] + 16) = c->r[31];
    int up = ARG(0) != 0;
    ARG(0) = 0x08E60000u;
    if (up) {
        ARG(0) = *W(0x08E65C6Cu);
        c->r[31] = 0x089E4D74u; hle_sceFontClose(c);
        ARG(0) = *W(0x08E65C68u);
        c->r[31] = 0x089E4D80u; hle_sceFontDoneLib(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (name): an event flag (attribute 0x200, clear) created. */
SFA_FUNC(089E5AF0, event_flag_create) {
    c->r[29] -= 0x20;
    c->r[5] = 0x200; c->r[6] = 0;
    *W(c->r[29] + 16) = c->r[31];
    c->r[7] = 0;
    c->r[31] = 0x089E5B08u; hle_sceKernelCreateEventFlag(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
/* (id): the event flag deleted; 0x089E5B24 finishes with the frame. */
SFA_FUNC(089E5B14, event_flag_delete) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = 0x089E5B24u; hle_sceKernelDeleteEventFlag(c);
    f_089E5B24(c);
}
/* (id, bits): waits for the bits (mode 1, the result on the stack, no timeout). */
SFA_FUNC(089E5BA0, event_flag_wait) {
    c->r[29] -= 0x30;
    c->r[7] = c->r[29] + 0x20;
    c->r[6] = 1;
    *W(c->r[29] + 36) = c->r[31];
    c->r[8] = 0;
    c->r[31] = 0x089E5BB8u; hle_sceKernelWaitEventFlag(c);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}
/* The event flag's bit 1 set (a0 the id) in the caller's 0x10 frame (s0, ra), which pops. */
SFA_FUNC(089EA5A8, event_flag_set_1) {
    c->r[5] = 1;
    c->r[31] = 0x089EA5B0u; hle_sceKernelSetEventFlag(c);
    c->r[31] = *W(c->r[29] + 4);
    c->r[16] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* A display list queued at the head (t3 its stack at +32), then 0x089E72F8 with the list state
 * 0x08E69300 (s0 the base). */
SFA_FUNC(089E731C, list_enqueue_head) {
    c->r[6] = *W(c->r[11] + 32);
    c->r[31] = 0x089E7324u; hle_sceGeListEnQueueHead(c);
    ARG(0) = c->r[16] - 0x6D00;
    f_089E72F8(c);
}
/* (mode): the GE broken off, the break parameter at 0x08E692C0. */
SFA_FUNC(089E7A4C, ge_break) {
    c->r[2] = 0x08E70000u;
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[31];
    c->r[5] = 0x08E692C0u;
    c->r[31] = 0x089E7A60u; hle_sceGeBreak(c);
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}
/* The GE continued; 0x089E7A7C finishes with the frame. */
SFA_FUNC(089E7A6C, ge_continue) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[31];
    c->r[31] = 0x089E7A7Cu; hle_sceGeContinue(c);
    f_089E7A7C(c);
}

/* (mode): the audio output's channel set-up for mode 0..3 (the 0x08E72FB8 table); 0x80440010
 * for another. */
SFA_FUNC(089EB83C, audio_channel_mode) {
    uint32_t mode = ARG(0);
    c->r[3] = 0x08E70000u;
    c->r[6] = mode << 2;
    c->r[8] = 0x08E72FB8u;
    c->r[29] -= 0x10;
    c->r[3] = c->r[6] + c->r[8];
    c->r[7] = 0x80440000u;
    c->r[6] = mode < 4;
    *W(c->r[29]) = c->r[31];
    c->r[2] = 0x80440010u;
    if (c->r[6] != 0) {
        ARG(0) = *W(c->r[3]);
        c->r[31] = 0x089EB86Cu; hle_sceAudioChangeChannelConfig(c);
    }
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}
