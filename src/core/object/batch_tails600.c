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
void f_088054F0(Cpu *c); void f_08820C94(Cpu *c); void f_088235C0(Cpu *c); void f_08823674(Cpu *c);
void f_088859C8(Cpu *c); void f_088D7FF4(Cpu *c); void f_088D80D8(Cpu *c); void f_088DBC7C(Cpu *c);
void f_088E30FC(Cpu *c); void f_088E3550(Cpu *c); void f_088E3FF0(Cpu *c); void hle_sceKernelCancelWakeupThread(Cpu *c);
void hle_sceKernelCreateThread(Cpu *c); void hle_sceKernelSleepThread(Cpu *c); void hle_sceKernelStartThread(Cpu *c); void hle_sceKernelWakeupThread(Cpu *c);

void hle_sceKernelCreateThread(Cpu *c); void hle_sceKernelStartThread(Cpu *c); void hle_sceKernelSleepThread(Cpu *c);
void hle_sceKernelCancelWakeupThread(Cpu *c); void hle_sceKernelWakeupThread(Cpu *c);

/* The boot code's task loop from a waiting task's countdown (its 0x40 frame: s6 + 23616 the
 * current 12-byte task, s0 the table end, s4 the running state, s5 the ready state, s3 / s2
 * / s1 the thread name, stack and attributes). A new task (state 1) gets its thread created
 * (priority 0x6B) and started; a waiting one (state 2) counts +2 down; a ready one (s5) or
 * one whose count ran out is woken; each time the boot thread sleeps until it is called back.
 * The loop ends at the table end. */
SFA_FUNC(08805450, boot_task_loop) {
    uint32_t cur = c->r[22] + 23616;
    ARG(0) = *H(c->r[5] + 2);
    goto countdown;
    for (;;) {
        ARG(0) = *H(c->r[5]);
        c->r[6] = (int32_t)ARG(0) < 3;
        if (c->r[6] == 0) {
            if (ARG(0) == c->r[21]) { *H(c->r[5]) = (uint16_t)c->r[20]; goto wake; }
            ARG(0) = c->r[5] + 0xC;
            goto advance;
        }
        {
            int32_t st = (int32_t)ARG(0);
            ARG(0) = st < 2;
            if (st <= 0) goto next;
            if (ARG(0) == 0) { ARG(0) = *H(c->r[5] + 2); goto countdown; }
        }
        /* a new task: its thread created and started */
        *H(c->r[5]) = (uint16_t)c->r[20];
        c->r[5] = *W(*W(cur) + 4);
        ARG(0) = c->r[19]; c->r[6] = 0x6B; c->r[7] = c->r[18]; c->r[8] = c->r[17]; c->r[9] = 0;
        c->r[31] = 0x0880540Cu; hle_sceKernelCreateThread(c);
        ARG(0) = *W(cur);
        c->r[5] = 0;
        *W(ARG(0) + 8) = c->r[2];
        ARG(0) = *W(*W(cur) + 8);
        c->r[6] = 0;
        c->r[31] = 0x08805428u; hle_sceKernelStartThread(c);
        c->r[31] = 0x08805430u; hle_sceKernelSleepThread(c);
        ARG(0) = 0; c->r[31] = 0x08805438u; hle_sceKernelCancelWakeupThread(c);
        c->r[5] = *W(cur);
        goto next;
countdown:
        ARG(0) -= 1;
        *H(c->r[5] + 2) = (uint16_t)ARG(0);
        ARG(0) &= 0xFFFF;
        {
            int still = ARG(0) != 0;
            c->r[5] = *W(cur);
            if (still) goto next;
        }
        *H(c->r[5]) = (uint16_t)c->r[20];
wake:
        ARG(0) = *W(*W(cur) + 8);
        c->r[31] = 0x08805478u; hle_sceKernelWakeupThread(c);
        c->r[31] = 0x08805480u; hle_sceKernelSleepThread(c);
        ARG(0) = 0; c->r[31] = 0x08805488u; hle_sceKernelCancelWakeupThread(c);
        c->r[5] = *W(cur);
next:
        ARG(0) = c->r[5] + 0xC;
advance:
        *W(cur) = ARG(0);
        ARG(0) = ARG(0) < c->r[16];
        if (ARG(0) == 0) break;
        c->r[5] = *W(cur);
    }
    uint32_t sp = c->r[29];
    c->r[16] = *W(sp + 32);
    c->r[17] = *W(sp + 36);
    c->r[18] = *W(sp + 40);
    c->r[19] = *W(sp + 44);
    c->r[20] = *W(sp + 48);
    c->r[21] = *W(sp + 52);
    c->r[22] = *W(sp + 56);
    c->r[31] = *W(sp + 60);
    c->r[29] += 0x40;
}

/* The game's frame loop (s1 the game state, s0 the input; it never returns). Each pass, while
 * 0x088E3550 reports a frame to run and no pause (+89 / +138 / +145) holds, the frame counter
 * +32 moves and 0x088235C0 / 0x08820C94 run; then the frame's work (0x088D7FF4, 0x088DBC7C,
 * 0x088E3FF0, 0x088859C8, 0x08823674, 0x088D80D8). When the next frame is not yet due, the
 * wait 0x088054F0 (1) and the frame skip +36 -1 (0x088E30FC) come in, as the skip flag +36 and
 * the input's +23 decide. The two entries are where the original branches in. */
static void frame_loop_run(Cpu *c, uint32_t entry) {
    uint32_t g = c->r[17], in = c->r[16];
    if (entry == 0x088234C4u) { ARG(0) = (uint32_t)S8(g + 89); goto paused_test; }
    ARG(0) = (uint32_t)S8(g + 36);
    goto skip_test;
    for (;;) {
wait:
        ARG(0) = 1; c->r[31] = 0x08823598u; f_088054F0(c);
        ARG(0) = 0xFFFFFFFFu;
        *B(g + 36) = (uint8_t)ARG(0);
        ARG(0) = g; c->r[31] = 0x08823468u; f_088E30FC(c);
again:
        c->r[31] = 0x08823470u; f_088E3550(c);
        ARG(0) = (uint32_t)S8(g + 89);
        if (c->r[2] != 0) {
            int held = ARG(0) != 0 || (ARG(0) = (uint32_t)S8(g + 138)) != 0 || (ARG(0) = (uint32_t)S8(g + 145)) != 0;
            ARG(0) = g;
            if (!held) {
                c->r[5] = (uint32_t)*B(g + 32) + 1;
                *B(g + 32) = (uint8_t)c->r[5];
                c->r[5] = in; c->r[31] = 0x088234B4u; f_088235C0(c);
                c->r[31] = 0x088234BCu; f_08820C94(c);
                ARG(0) = g;
            }
            goto work;
        }
paused_test:
        {
            int held = ARG(0) != 0 || (ARG(0) = (uint32_t)S8(g + 138)) != 0 || (ARG(0) = (uint32_t)S8(g + 145)) != 0;
            if (!held) {
                ARG(0) = (uint32_t)*B(g + 32) + 1;
                *B(g + 32) = (uint8_t)ARG(0);
            }
            ARG(0) = g;
            c->r[5] = in; c->r[31] = 0x08823500u; f_088235C0(c);
            c->r[31] = 0x08823508u; f_08820C94(c);
            ARG(0) = g;
        }
work:
        c->r[5] = in; c->r[31] = 0x08823514u; f_088D7FF4(c);
        ARG(0) = g; c->r[5] = in; c->r[31] = 0x08823520u; f_088DBC7C(c);
        ARG(0) = in; c->r[31] = 0x08823528u; f_088E3FF0(c);
        c->r[31] = 0x08823530u; f_088859C8(c);
        ARG(0) = g; c->r[5] = in; c->r[31] = 0x0882353Cu; f_08823674(c);
        c->r[31] = 0x08823544u; f_088D80D8(c);
        c->r[31] = 0x0882354Cu; f_088E3550(c);
        if (c->r[2] != 0) {
            if ((ARG(0) = (uint32_t)S8(g + 89)) != 0 || (ARG(0) = (uint32_t)S8(g + 138)) != 0
                || (ARG(0) = (uint32_t)S8(g + 145)) != 0) goto wait;
            ARG(0) = (uint32_t)S8(g + 36);
            if (ARG(0) == 0) goto again;
            ARG(0) = (uint32_t)S8(in + 23);
            if (ARG(0) != 0) goto again;
            goto wait;
        }
        ARG(0) = (uint32_t)S8(g + 36);
skip_test:
        if (ARG(0) == 0) goto again;
        ARG(0) = (uint32_t)S8(in + 23);
        if (ARG(0) == 0) goto wait;
        goto again;
    }
}
SFA_FUNC(088234C4, frame_loop_at_paused) { frame_loop_run(c, 0x088234C4u); }
SFA_FUNC(088235A0, frame_loop_at_skip) { frame_loop_run(c, 0x088235A0u); }
