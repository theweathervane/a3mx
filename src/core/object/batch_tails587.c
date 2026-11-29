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
void f_08804460(Cpu *c); void f_088044B0(Cpu *c); void f_08804520(Cpu *c); void f_08804530(Cpu *c);
void f_08804550(Cpu *c); void f_08804880(Cpu *c); void f_088048A4(Cpu *c); void f_08808408(Cpu *c);
void f_088D7EDC(Cpu *c); void f_089E3E9C(Cpu *c); void f_089E3FC8(Cpu *c); void f_089E4D54(Cpu *c);
void f_089ECBE0(Cpu *c); void hle___sceSasGetPauseFlag(Cpu *c); void hle___sceSasSetPause(Cpu *c); void hle___sceSasSetSL(Cpu *c);
void hle_sceKernelDelayThreadCB(Cpu *c); void hle_sceKernelExitGame(Cpu *c); void hle_sceKernelStderr(Cpu *c); void hle_sceKernelStdin(Cpu *c);
void hle_sceKernelStdout(Cpu *c);

void hle_sceKernelStdout(Cpu *c); void hle_sceKernelStdin(Cpu *c); void hle_sceKernelStderr(Cpu *c);
void hle_sceKernelDelayThreadCB(Cpu *c); void hle_sceKernelExitGame(Cpu *c);
void hle___sceSasSetPause(Cpu *c); void hle___sceSasGetPauseFlag(Cpu *c); void hle___sceSasSetSL(Cpu *c);

/* (fd, a1, a2): the boot code's file write by descriptor: 1 is stdout (then 0x08804550), 0 /
 * negative 0x08804530, 2 stderr (0x08804520), others 0x08804460. A 0x10 frame (s0..s2, ra)
 * the paths pop. */
SFA_FUNC(08804428, boot_write_fd) {
    c->r[29] -= 0x10;
    uint32_t sp = c->r[29];
    int32_t fd = (int32_t)ARG(0);
    c->r[3] = 1;
    *W(sp + 8) = c->r[18];
    c->r[18] = c->r[5];
    *W(sp) = c->r[16];
    c->r[16] = c->r[6];
    *W(sp + 12) = c->r[31];
    *W(sp + 4) = c->r[17];
    if (fd == 1) { c->r[31] = 0x08804550u; hle_sceKernelStdout(c); f_08804550(c); return; }
    c->r[3] = fd < 2;
    c->r[5] = 2;
    if (fd < 2) { f_08804530(c); return; }
    if (fd == 2) { f_08804520(c); return; }
    f_08804460(c);
}

/* (fd): a descriptor mapped to its handle (0 stdin, 1 stdout, 2 stderr, others as they are)
 * for the write at 0x088044B0 (a2 = s2). */
SFA_FUNC(0880448C, boot_fd_handle) {
    int32_t fd = (int32_t)ARG(0);
    c->r[9] = 1;
    c->r[10] = fd < 2;
    if (fd == 1) { c->r[31] = 0x08804508u; hle_sceKernelStdout(c); }
    else {
        c->r[11] = 2;
        if (fd < 2) {
            if (fd != 0) c->r[2] = (uint32_t)fd;
            else { c->r[31] = 0x088044F8u; hle_sceKernelStdin(c); }
        } else if (fd == 2) { c->r[31] = 0x088044E0u; hle_sceKernelStderr(c); }
        else c->r[2] = (uint32_t)fd;
    }
    c->r[6] = c->r[18];
    f_088044B0(c);
}

/* (fd): the print path's descriptor to handle (0 stdin, 1 stdout, 2 stderr by 0x088048A4,
 * others as they are), then the print at 0x08804880. Opens its 0x10 frame. */
SFA_FUNC(08804858, print_fd_handle) {
    c->r[29] -= 0x10;
    int32_t fd = (int32_t)ARG(0);
    c->r[3] = 1;
    *W(c->r[29]) = c->r[31];
    if (fd == 1) { c->r[31] = 0x088048D4u; hle_sceKernelStdout(c); f_08804880(c); return; }
    c->r[3] = fd < 2;
    c->r[5] = 2;
    if (fd < 2) {
        if (fd != 0) c->r[2] = (uint32_t)fd;
        else { c->r[31] = 0x088048C4u; hle_sceKernelStdin(c); }
        f_08804880(c);
        return;
    }
    if (fd == 2) { f_088048A4(c); return; }
    c->r[2] = (uint32_t)fd;
    f_08804880(c);
}

/* The game's exit: waits (10 ms steps) while 0x089E3E9C is busy or 0x08808408 holds, then
 * 0x088D7EDC, 0x089E3FC8, the font shutdown, 0x08A02DE8 1 and sceKernelExitGame. */
SFA_FUNC(08804A88, game_exit) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    for (;;) {
        c->r[31] = 0x08804A98u; f_089E3E9C(c);
        if (c->r[2] == 0) {
            c->r[31] = 0x08804AA8u; f_08808408(c);
            if (c->r[2] == 0) break;
        }
        ARG(0) = 0x2710; c->r[31] = 0x08804AB8u; hle_sceKernelDelayThreadCB(c);
    }
    c->r[31] = 0x08804AC8u; f_088D7EDC(c);
    c->r[31] = 0x08804AD0u; f_089E3FC8(c);
    c->r[31] = 0x08804AD8u; f_089E4D54(c);
    ARG(0) = 1;
    c->r[5] = 0x08A00000u;
    *W(0x08A02DE8u) = 1;
    c->r[31] = 0x08804AE8u; hle_sceKernelExitGame(c);
    c->r[2] = 0;
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* The SAS core 0x08E73040 is up once 0x08E73000 is set; its calls fail with 0x80420100
 * before. */
/* (voice, pause): one voice (0..31) paused or resumed; 0x80420010 for a bad voice. */
SFA_FUNC(089ECB18, sas_pause_voice) {
    c->r[6] = 0x08E70000u;
    c->r[9] = *W(0x08E73000u);
    c->r[29] -= 0x10;
    c->r[3] = 0x80420000u;
    *W(c->r[29]) = c->r[31];
    c->r[7] = ARG(0);
    c->r[8] = ARG(0) < 32;
    c->r[6] = c->r[5];
    c->r[2] = 0x80420100u;
    if (c->r[9] != 0) {
        c->r[5] = 0x08E70000u;
        c->r[2] = 1;
        ARG(0) = 0x08E73040u;
        c->r[5] = c->r[2] << (c->r[7] & 31);
        c->r[7] = 0x80420000u;
        c->r[2] = 0x80420010u;
        if (c->r[8] != 0) { c->r[31] = 0x089ECB64u; hle___sceSasSetPause(c); }
    }
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}
/* (mask, pause): the voices of the mask paused or resumed. */
SFA_FUNC(089ECB70, sas_pause_mask) {
    c->r[6] = 0x08E70000u;
    c->r[8] = *W(0x08E73000u);
    c->r[7] = ARG(0);
    c->r[29] -= 0x10;
    c->r[3] = 0x80420000u;
    c->r[2] = 0x08E70000u;
    c->r[6] = c->r[5];
    *W(c->r[29]) = c->r[31];
    c->r[5] = c->r[7];
    ARG(0) = 0x08E73040u;
    c->r[7] = 0x80420100u;
    if (c->r[8] != 0) {
        c->r[31] = 0x089ECBA8u; hle___sceSasSetPause(c);
        c->r[7] = c->r[2];
    }
    c->r[31] = *W(c->r[29]);
    c->r[2] = c->r[7];
    c->r[29] += 0x10;
}
/* (): the paused voices (0 before the core is up); 0x089ECBE0 pops the frame. */
SFA_FUNC(089ECBBC, sas_pause_flags) {
    c->r[3] = 0x08E70000u;
    c->r[5] = *W(0x08E73000u);
    c->r[2] = 0x08E70000u;
    c->r[29] -= 0x10;
    ARG(0) = 0x08E73040u;
    *W(c->r[29]) = c->r[31];
    c->r[2] = 0;
    if (c->r[5] != 0) { c->r[31] = 0x089ECBF0u; hle___sceSasGetPauseFlag(c); }
    c->r[31] = *W(c->r[29]);
    f_089ECBE0(c);
}
/* (voice, level): a voice's sustain level. */
SFA_FUNC(089ECE2C, sas_set_sustain) {
    c->r[6] = 0x08E70000u;
    c->r[8] = *W(0x08E73000u);
    c->r[7] = ARG(0);
    c->r[29] -= 0x10;
    c->r[3] = 0x80420000u;
    c->r[2] = 0x08E70000u;
    c->r[6] = c->r[5];
    *W(c->r[29]) = c->r[31];
    c->r[5] = c->r[7];
    ARG(0) = 0x08E73040u;
    c->r[7] = 0x80420100u;
    if (c->r[8] != 0) {
        c->r[31] = 0x089ECE64u; hle___sceSasSetSL(c);
        c->r[7] = c->r[2];
    }
    c->r[31] = *W(c->r[29]);
    c->r[2] = c->r[7];
    c->r[29] += 0x10;
}
