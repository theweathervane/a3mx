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
void f_088D5664(Cpu *c); void f_088D56C4(Cpu *c); void f_088DD114(Cpu *c); void f_088DD124(Cpu *c);
void f_088E3ED8(Cpu *c); void f_088E3F44(Cpu *c); void f_088E3FD0(Cpu *c); void f_088E4324(Cpu *c);
void f_088E43B0(Cpu *c); void f_088E448C(Cpu *c); void f_088E456C(Cpu *c); void f_088E45F0(Cpu *c);
void f_088E4684(Cpu *c); void f_088E48EC(Cpu *c); void f_088E492C(Cpu *c); void f_088E4C80(Cpu *c);
void f_088E4E4C(Cpu *c); void f_088E5458(Cpu *c); void f_088E54AC(Cpu *c); void f_088E565C(Cpu *c);
void f_088E5B30(Cpu *c); void f_088E5DC8(Cpu *c); void f_088E6150(Cpu *c); void f_089F3430(Cpu *c);
void f_089F3470(Cpu *c);

/* A screen timer's count down (s0 the screen, +off the 16-bit timer): at 0 the screen fades
 * out (0x088E48EC, 0x81001001). */
static void timer_fade(Cpu *c, uint32_t m, uint32_t off, uint32_t ra) {
    ARG(0) = (uint32_t)S16(m + off) - 1;
    c->r[5] = ARG(0) << 16;
    *H(m + off) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    c->r[5] = 0x81000000u;
    if (ARG(0) != 0) return;
    ARG(0) = m; c->r[5] = 0x81001001u;
    c->r[31] = ra; f_088E48EC(c);
}

/* the step on: +2 + 1 */
static void step_on(Cpu *c, uint32_t m) {
    ARG(0) = (uint32_t)*H(m + 2) + 1;
    *H(m + 2) = (uint16_t)ARG(0);
}

/* The player data copied for the link (s1 the 0xC1-byte packet from 0x088E4324): cleared, then
 * the 24-byte name rows of 0x088DD124's own slot and of +12's (m + 0x3E + 24 slot), byte pair
 * by byte pair as the original copies them. */
static void copy_names(Cpu *c, uint32_t m) {
    ARG(0) = c->r[17]; c->r[5] = 0; c->r[6] = 0xC1;
    c->r[31] = 0x088E861Cu; f_089F3470(c);
    c->r[31] = 0x088E8624u; f_088DD124(c);
    ARG(0) = c->r[2] << 3;
    c->r[5] = ARG(0) + ARG(0);
    ARG(0) = m + ARG(0) + c->r[5] + 0x3E;
    c->r[5] = 0;
    c->r[6] = 12;
    do {
        c->r[7] = ARG(0) + c->r[5];
        c->r[8] = (uint32_t)S8(c->r[7]);
        c->r[7] = (uint32_t)S8(c->r[7] + 1);
        c->r[9] = c->r[17] + c->r[5];
        *B(c->r[9]) = (uint8_t)c->r[8];
        *B(c->r[9] + 1) = (uint8_t)c->r[7];
        c->r[6] -= 1;
        c->r[5] += 2;
    } while (c->r[6] != 0);
    c->r[5] = *W(m + 12);
    ARG(0) = c->r[17] + 0x18;
    c->r[5] <<= 3;
    c->r[6] = c->r[5] + c->r[5];
    c->r[5] = m + c->r[5] + c->r[6] + 0x3E;
    c->r[6] = 0;
    c->r[7] = 12;
    do {
        c->r[8] = c->r[5] + c->r[6];
        c->r[9] = (uint32_t)S8(c->r[8]);
        c->r[8] = (uint32_t)S8(c->r[8] + 1);
        c->r[10] = ARG(0) + c->r[6];
        *B(c->r[10]) = (uint8_t)c->r[9];
        *B(c->r[10] + 1) = (uint8_t)c->r[8];
        c->r[7] -= 1;
        c->r[6] += 2;
    } while (c->r[7] != 0);
}

/* (m): the link vs screen's step machine (+2 the step by the 0x08A01490 table, +4 / +6 the
 * timers, +44 the side: 1 / 2): 0 the row pairing (0x088E4E4C for side 1) and cue 1; 1 with
 * one row and +45 set waits 1200 frames, else the screen moves on; 2 side 1 waits for
 * 0x088E5458 (then 0x088E565C, cue 9, 120 frames), side 2 sends its names every 30 frames
 * (0x088E4324 packet 3, 0x088E43B0) until 0x088E4684 (9) says done, +4 fading out
 * meanwhile; 3 the timer, then 1200 frames; 4 the same for the second exchange (packet 3
 * with m + 0x3E, cue 7); 5 waits +6 out, then for 0x088E45F0 / 0x088E456C (7), +4 fading
 * out; 6 the timer, then 0x088E4C80; 7 the screen moves on; 100 ends it (0x088D56C4). Then
 * 0x088E5B30 and 0x088E492C. A 0x20 frame keeping s0 / s1. */
SFA_FUNC(088E84CC, link_vs_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    uint32_t m = ARG(0);
    c->r[16] = m;
    uint32_t step = *H(m + 2);
    ARG(0) = step;
    *W(c->r[29] + 20) = c->r[17];
    c->r[5] = (int32_t)step < 8;
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0x64;
    if (step >= 8) {
        if (step == 0x64) { ARG(0) = m; c->r[31] = 0x088E8930u; f_088D56C4(c); }
        goto common;
    }
    c->r[1] = *W(0x08A01490u + (step << 2));    /* the original's jump table */
    switch (step) {
    case 0:
        ARG(0) = *B(m + 44);
        c->r[5] = 1;
        if (ARG(0) == 1) { ARG(0) = m; c->r[31] = 0x088E8538u; f_088E4E4C(c); }
        ARG(0) = 1; c->r[31] = 0x088E8540u; f_088E3ED8(c);
        step_on(c, m);
        break;
    case 1:
        c->r[6] = *B(m + 37);
        c->r[5] = 1;
        if (c->r[6] == 1) {
            c->r[6] = *B(m + 45);
            int set = c->r[6] != 0;
            c->r[6] = 0x4B0;
            if (set) {
                *H(m + 4) = 0x4B0;
                *H(m + 6) = (uint16_t)c->r[5];
                ARG(0) = step + 1;
                *B(m + 38) = 0;
                *H(m + 2) = (uint16_t)ARG(0);
                break;
            }
        }
        ARG(0) = *H(m);
        *H(m + 2) = 0;
        ARG(0) += 1;
        *H(m) = (uint16_t)ARG(0);
        break;
    case 2:
        ARG(0) = *B(m + 44);
        c->r[5] = 1;
        if (ARG(0) == 1) {
            ARG(0) = m; c->r[31] = 0x088E85B0u; f_088E5458(c);
            if (c->r[2] == 0) break;
            ARG(0) = m; c->r[31] = 0x088E85C0u; f_088E565C(c);
            ARG(0) = 9; c->r[31] = 0x088E85C8u; f_088E448C(c);
            ARG(0) = *H(m + 2);
            c->r[5] = 0x78;
            *H(m + 4) = 0x78;
            *H(m + 2) = (uint16_t)(ARG(0) + 1);
            break;
        }
        ARG(0) = (uint32_t)S16(m + 6) - 1;
        c->r[5] = ARG(0) << 16;
        *H(m + 6) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        {
            int waiting = ARG(0) != 0;
            ARG(0) = 3;
            if (waiting) { timer_fade(c, m, 4, 0x088E8714u); break; }
        }
        c->r[5] = 0xFFFFFFFFu; c->r[31] = 0x088E8600u; f_088E4324(c);
        c->r[17] = c->r[2];
        ARG(0) = 0x1E;
        if (c->r[17] != 0) {
            copy_names(c, m);
            ARG(0) = 0xFFFFFFFFu;
            *B(c->r[17] + 192) = 0xFF;
            ARG(0) = c->r[17]; c->r[31] = 0x088E86BCu; f_088E43B0(c);
            ARG(0) = 0x1E;
        }
        *H(m + 6) = (uint16_t)ARG(0);
        ARG(0) = 9; c->r[31] = 0x088E86CCu; f_088E4684(c);
        if (c->r[2] == 0) break;
        ARG(0) = *H(m + 2);
        c->r[5] = 0x78;
        *H(m + 4) = 0x78;
        *H(m + 2) = (uint16_t)(ARG(0) + 1);
        break;
    case 3:
        c->r[5] = (uint32_t)S16(m + 4) - 1;
        c->r[6] = c->r[5] << 16;
        *H(m + 4) = (uint16_t)c->r[5];
        {
            int left = ((int32_t)c->r[6] >> 16) != 0;
            c->r[5] = 0x4B0;
            if (left) break;
        }
        c->r[6] = 1;
        *H(m + 4) = 0x4B0;
        ARG(0) = step + 1;
        *H(m + 6) = 1;
        *H(m + 2) = (uint16_t)ARG(0);
        break;
    case 4:
        ARG(0) = *B(m + 44);
        c->r[5] = 2;
        if (ARG(0) == 2) {
            ARG(0) = m; c->r[31] = 0x088E8768u; f_088E54AC(c);
            if (c->r[2] == 0) break;
            ARG(0) = 7; c->r[31] = 0x088E8778u; f_088E448C(c);
        } else {
            ARG(0) = (uint32_t)S16(m + 6) - 1;
            c->r[5] = ARG(0) << 16;
            *H(m + 6) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
            {
                int waiting = ARG(0) != 0;
                ARG(0) = 3;
                if (waiting) { timer_fade(c, m, 4, 0x088E885Cu); break; }
            }
            c->r[5] = 0xFFFFFFFFu; c->r[31] = 0x088E87B8u; f_088E4324(c);
            c->r[17] = c->r[2];
            ARG(0) = 0x1E;
            if (c->r[17] != 0) {
                ARG(0) = c->r[17]; c->r[5] = 0; c->r[6] = 0xC1;
                c->r[31] = 0x088E87D4u; f_089F3470(c);
                c->r[5] = m + 0x3E; ARG(0) = c->r[17]; c->r[6] = 0xC0;
                c->r[31] = 0x088E87E4u; f_089F3430(c);
                ARG(0) = 7;
                *B(c->r[17] + 192) = 7;
                ARG(0) = c->r[17]; c->r[31] = 0x088E87F4u; f_088E43B0(c);
                ARG(0) = 0x1E;
            }
            *H(m + 6) = (uint16_t)ARG(0);
            ARG(0) = 7; c->r[31] = 0x088E8804u; f_088E4684(c);
            if (c->r[2] == 0) break;
            ARG(0) = 7; c->r[31] = 0x088E8814u; f_088E448C(c);
        }
        ARG(0) = 0x4B0;
        c->r[5] = *H(m + 2);
        c->r[6] = 0x78;
        *H(m + 4) = 0x4B0;
        *H(m + 6) = 0x78;
        ARG(0) = c->r[5] + 1;
        *H(m + 2) = (uint16_t)ARG(0);
        break;
    case 5: {
        uint32_t t = (uint32_t)S16(m + 6);
        ARG(0) = t - 1;
        if (t != 0) { *H(m + 6) = (uint16_t)ARG(0); break; }
        ARG(0) = 7; c->r[31] = 0x088E8880u; f_088E45F0(c);
        if (c->r[2] == 0) { timer_fade(c, m, 4, 0x088E88D4u); break; }
        c->r[31] = 0x088E8890u; f_088E456C(c);
        if (c->r[2] == 0) { timer_fade(c, m, 4, 0x088E88D4u); break; }
        ARG(0) = *H(m + 2);
        c->r[5] = 0x78;
        *H(m + 4) = 0x78;
        *H(m + 2) = (uint16_t)(ARG(0) + 1);
        break;
    }
    case 6:
        ARG(0) = (uint32_t)S16(m + 4) - 1;
        c->r[5] = ARG(0) << 16;
        *H(m + 4) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        if (ARG(0) != 0) break;
        ARG(0) = m; c->r[31] = 0x088E8900u; f_088E4C80(c);
        ARG(0) = *H(m + 2);
        *B(m + 38) = 0;
        *H(m + 2) = (uint16_t)(ARG(0) + 1);
        break;
    default: /* 7 */
        ARG(0) = *H(m);
        *H(m + 2) = 0;
        *H(m) = (uint16_t)(ARG(0) + 1);
        break;
    }
common:
    ARG(0) = m; c->r[31] = 0x088E8938u; f_088E5B30(c);
    ARG(0) = m; c->r[31] = 0x088E8940u; f_088E492C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (m): the vs result screen's step machine (+2 the step by the 0x08A014B0 table, +4 the
 * timer): 0 1200 frames then 1 waits for 0x088E456C (cue 3, 0x088E6150's result to
 * 0x088E3ED8, 480 frames), +4 fading out meanwhile; 2 on once 0x088E3FD0 says so; 3 the
 * timer with 0x088E5DC8 drawing, then 1200 frames; 4 waits for 0x088E45F0 (0) and 0x088E456C,
 * fading out meanwhile; 5 the timer from 960 down, then 0; 6 on once 0x088E3F44 says so (120
 * frames); 7 and 9 the timer, then on; 8 by 0x088DD114's count against +12: the screen moves
 * on, or 60 frames (1 without +32); 10 0x088D5664; 100 ends it (0x088D56C4). Then 0x088E5B30
 * and 0x088E492C. A 0x20 frame keeping s0. */
SFA_FUNC(088E8EB8, vs_result_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    uint32_t m = ARG(0);
    c->r[16] = m;
    uint32_t step = *H(m + 2);
    ARG(0) = step;
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0x64;
    if (step >= 11) {
        if (step == 0x64) { ARG(0) = m; c->r[31] = 0x088E9158u; f_088D56C4(c); }
        goto common;
    }
    c->r[1] = *W(0x08A014B0u + (step << 2));    /* the original's jump table */
    switch (step) {
    case 0:
        c->r[5] = 0x4B0;
        ARG(0) = step + 1;
        *H(m + 4) = 0x4B0;
        *H(m + 2) = (uint16_t)ARG(0);
        /* fall through: step 1 at once */
    case 1:
        c->r[31] = 0x088E8F20u; f_088E456C(c);
        if (c->r[2] == 0) { timer_fade(c, m, 4, 0x088E8F7Cu); break; }
        ARG(0) = 3; c->r[31] = 0x088E8F30u; f_088E448C(c);
        ARG(0) = m; c->r[31] = 0x088E8F38u; f_088E6150(c);
        ARG(0) = c->r[2]; c->r[31] = 0x088E8F40u; f_088E3ED8(c);
        ARG(0) = *H(m + 2);
        c->r[5] = 0x1E0;
        *H(m + 4) = 0x1E0;
        *H(m + 2) = (uint16_t)(ARG(0) + 1);
        break;
    case 2:
        c->r[31] = 0x088E8F8Cu; f_088E3FD0(c);
        if (c->r[2] != 0) step_on(c, m);
        break;
    case 3:
        ARG(0) = m; c->r[5] = 0; c->r[31] = 0x088E8FB0u; f_088E5DC8(c);
        ARG(0) = (uint32_t)S16(m + 4) - 1;
        c->r[5] = ARG(0) << 16;
        *H(m + 4) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        if (ARG(0) != 0) break;
        ARG(0) = *H(m + 2);
        c->r[5] = 0x4B0;
        *H(m + 4) = 0x4B0;
        *H(m + 2) = (uint16_t)(ARG(0) + 1);
        break;
    case 4:
        ARG(0) = m; c->r[5] = 0; c->r[31] = 0x088E8FF0u; f_088E5DC8(c);
        ARG(0) = 0; c->r[31] = 0x088E8FF8u; f_088E45F0(c);
        if (c->r[2] == 0) { timer_fade(c, m, 4, 0x088E9044u); break; }
        c->r[31] = 0x088E9008u; f_088E456C(c);
        if (c->r[2] == 0) { timer_fade(c, m, 4, 0x088E9044u); break; }
        step_on(c, m);
        break;
    case 5:
        ARG(0) = m; c->r[5] = 0; c->r[31] = 0x088E9058u; f_088E5DC8(c);
        ARG(0) = (uint32_t)S16(m + 4);
        c->r[5] = (int32_t)ARG(0) < 961;
        ARG(0) -= 1;
        if (c->r[5] == 0) { *H(m + 4) = (uint16_t)ARG(0); break; }
        ARG(0) = *H(m + 2);
        *H(m + 4) = 0;
        *H(m + 2) = (uint16_t)(ARG(0) + 1);
        break;
    case 6:
        c->r[31] = 0x088E908Cu; f_088E3F44(c);
        if (c->r[2] == 0) break;
        ARG(0) = *H(m + 2);
        c->r[5] = 0x78;
        *H(m + 4) = 0x78;
        *H(m + 2) = (uint16_t)(ARG(0) + 1);
        break;
    case 7:
    case 9:
        c->r[5] = (uint32_t)S16(m + 4) - 1;
        c->r[6] = c->r[5] << 16;
        *H(m + 4) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
        ARG(0) = step + 1;
        if (c->r[5] == 0) *H(m + 2) = (uint16_t)ARG(0);
        break;
    case 8:
        c->r[31] = 0x088E90D8u; f_088DD114(c);
        ARG(0) = *W(m + 12);
        ARG(0) = (int32_t)c->r[2] < (int32_t)ARG(0);
        if (ARG(0) != 0) {
            ARG(0) = *H(m);
            *H(m + 2) = 0;
            *H(m) = (uint16_t)(ARG(0) + 1);
        } else {
            c->r[6] = *B(m + 32);
            c->r[5] = 1;
            ARG(0) = *H(m + 2);
            if (c->r[6] != 0) c->r[5] = 0x3C;
            ARG(0) += 1;
            *H(m + 4) = (uint16_t)c->r[5];
            *H(m + 2) = (uint16_t)ARG(0);
        }
        break;
    default: /* 10 */
        ARG(0) = m; c->r[31] = 0x088E9148u; f_088D5664(c);
        break;
    }
common:
    ARG(0) = m; c->r[31] = 0x088E9160u; f_088E5B30(c);
    ARG(0) = m; c->r[31] = 0x088E9168u; f_088E492C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
