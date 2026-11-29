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
void f_0880A6CC(Cpu *c); void f_0880A7B0(Cpu *c); void f_088D5640(Cpu *c); void f_088D56C4(Cpu *c);
void f_088D56E4(Cpu *c); void f_088DD124(Cpu *c); void f_088DF754(Cpu *c); void f_088E1444(Cpu *c);
void f_088E3F44(Cpu *c); void f_088E448C(Cpu *c); void f_088E450C(Cpu *c); void f_088E456C(Cpu *c);
void f_088E45F0(Cpu *c); void f_088E475C(Cpu *c); void f_088E4770(Cpu *c); void f_088E48EC(Cpu *c);
void f_088E492C(Cpu *c); void f_088E4CF0(Cpu *c); void f_088E5B30(Cpu *c); void f_088E5B78(Cpu *c);
void f_088E60A8(Cpu *c);

/* The step dispatch the three screen step machines share: steps 0..5 go by a chain of
 * compares that leaves at (r1) one past the step (5 for the last); the caller then switches. */
static void step_compare_trace(Cpu *c, uint32_t step) {
    c->r[1] = step < 5 ? step + 1 : 5;
}

/* (m): a demo screen's step machine (+2 the step, +4 the timer, +37 its rows). With no rows
 * the screen moves on (+0 + 1, +38 / +2 clear) and only 0x088E5B30 runs. Otherwise by step:
 * 0 the opening cue (0x088E448C: 6 at stage +41 3, else 4 or 5 as +32 + 1 matches it), 120
 * frames; 1 the timer down, then on; 2 the cue 0x088E450C and 120 frames; 3 the timer down,
 * then +6 1 and on (steps 0..3 each draw 0x088E60A8 0xF); 4 on once 0x088E456C says so (+38
 * clear); 5 the screen moves on; 100 ends it (0x088D56C4). Then 0x088E4CF0, 0x088E492C and
 * 0x088E5B30. */
SFA_FUNC(088E6380, demo_screen_steps) {
    c->r[29] -= 0x20;
    uint32_t m = ARG(0);
    c->r[5] = *B(m + 37);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = m;
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)*H(m) + 1;
        *B(m + 38) = 0;
        *H(m) = (uint16_t)ARG(0);
        *H(m + 2) = 0;
        goto finish;
    }
    uint32_t step = *H(m + 2);
    ARG(0) = step;
    c->r[5] = 0x64;
    if (step >= 6) {
        if (step == 0x64) { ARG(0) = m; c->r[31] = 0x088E6538u; f_088D56C4(c); }
        goto common;
    }
    step_compare_trace(c, step);
    switch (step) {
    case 0:
        ARG(0) = *B(m + 41);
        c->r[5] = 3;
        if (ARG(0) == 3) { ARG(0) = 6; c->r[31] = 0x088E6408u; f_088E448C(c); }
        else {
            c->r[5] = (uint32_t)*B(m + 32) + 1;
            if (ARG(0) != c->r[5]) { ARG(0) = 5; c->r[31] = 0x088E6434u; }
            else { ARG(0) = 4; c->r[31] = 0x088E6424u; }
            f_088E448C(c);
        }
        ARG(0) = 0xF; c->r[31] = 0x088E643Cu; f_088E60A8(c);
        ARG(0) = (uint32_t)*H(m + 2) + 1;
        c->r[5] = 0x78;
        *H(m + 4) = 0x78;
        *H(m + 2) = (uint16_t)ARG(0);
        break;
    case 1:
        c->r[5] = (uint32_t)S16(m + 4) - 1;
        c->r[6] = c->r[5] << 16;
        *H(m + 4) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
        ARG(0) = step + 1;
        if (c->r[5] == 0) *H(m + 2) = (uint16_t)ARG(0);
        ARG(0) = 0xF; c->r[31] = 0x088E647Cu; f_088E60A8(c);
        break;
    case 2:
        c->r[31] = 0x088E648Cu; f_088E450C(c);
        ARG(0) = 0x78;
        *H(m + 4) = 0x78;
        ARG(0) = (uint32_t)*H(m + 2) + 1;
        c->r[5] = (uint32_t)S16(m + 4);
        *H(m + 2) = (uint16_t)ARG(0);
        ARG(0) = c->r[5] - 1;
        goto timer_down;
    case 3:
        ARG(0) = (uint32_t)S16(m + 4) - 1;
timer_down:
        c->r[5] = ARG(0) << 16;
        *H(m + 4) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        if (ARG(0) == 0) {
            ARG(0) = (uint32_t)*H(m + 2) + 1;
            c->r[5] = 1;
            *H(m + 6) = 1;
            *H(m + 2) = (uint16_t)ARG(0);
        }
        ARG(0) = 0xF; c->r[31] = 0x088E64E4u; f_088E60A8(c);
        break;
    case 4:
        c->r[31] = 0x088E64F4u; f_088E456C(c);
        if (c->r[2] != 0) {
            ARG(0) = (uint32_t)*H(m + 2) + 1;
            *B(m + 38) = 0;
            *H(m + 2) = (uint16_t)ARG(0);
        }
        ARG(0) = 0xF; c->r[31] = 0x088E6514u; f_088E60A8(c);
        break;
    default: /* 5 */
        ARG(0) = (uint32_t)*H(m) + 1;
        *H(m + 2) = 0;
        *H(m) = (uint16_t)ARG(0);
        break;
    }
common:
    ARG(0) = m; c->r[31] = 0x088E6540u; f_088E4CF0(c);
    ARG(0) = m; c->r[31] = 0x088E6548u; f_088E492C(c);
finish:
    ARG(0) = m; c->r[31] = 0x088E656Cu; f_088E5B30(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* The long countdown (s0 the screen): +6 - 1, and at 0 the screen's fade out 0x088E48EC
 * (0x81001001). */
static void long_timer_down(Cpu *c, uint32_t m, uint32_t ra) {
    ARG(0) = (uint32_t)S16(m + 6) - 1;
    c->r[5] = ARG(0) << 16;
    *H(m + 6) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    c->r[5] = 0x81000000u;
    if (ARG(0) != 0) return;
    ARG(0) = m; c->r[5] = 0x81001001u;
    c->r[31] = ra; f_088E48EC(c);
}

/* (m): a timed screen's step machine (+2 the step, +4 the short timer, +6 the long one): 0
 * its start (0x088E475C, cue 1) and 60 frames; 1 the short timer down, then 3600 frames (+6)
 * and on; 2 waits for 0x088E45F0 (1), then 60 / 1200 frames and the cue 0x088E450C, the long
 * timer running down meanwhile; 3 the short timer down, then on once 0x088E456C says so, the
 * long timer again meanwhile; 4 on once 0x088E3F44 says so; 5 the screen moves on (+0 + 1,
 * +2 0); 100 ends it (0x088D56C4). Then 0x088E5B30 and 0x088E492C. */
SFA_FUNC(088E657C, timed_screen_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    uint32_t m = ARG(0);
    c->r[16] = m;
    uint32_t step = *H(m + 2);
    ARG(0) = step;
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0x64;
    if (step >= 6) {
        if (step == 0x64) { ARG(0) = m; c->r[31] = 0x088E6734u; f_088D56C4(c); }
        goto common;
    }
    step_compare_trace(c, step);
    switch (step) {
    case 0:
        c->r[31] = 0x088E65ECu; f_088E475C(c);
        ARG(0) = 1; c->r[31] = 0x088E65F4u; f_088E448C(c);
        ARG(0) = (uint32_t)*H(m + 2) + 1;
        c->r[5] = 0x3C;
        *H(m + 4) = 0x3C;
        *H(m + 2) = (uint16_t)ARG(0);
        break;
    case 1: {
        c->r[5] = (uint32_t)S16(m + 4) - 1;
        c->r[6] = c->r[5] << 16;
        *H(m + 4) = (uint16_t)c->r[5];
        int left = ((int32_t)c->r[6] >> 16) != 0;
        c->r[5] = 0xE10;
        if (left) break;
        ARG(0) = step + 1;
        *H(m + 6) = 0xE10;
        *H(m + 2) = (uint16_t)ARG(0);
        break;
    }
    case 2:
        ARG(0) = 1; c->r[31] = 0x088E6640u; f_088E45F0(c);
        ARG(0) = 0x3C;
        if (c->r[2] == 0) { long_timer_down(c, m, 0x088E6690u); break; }
        c->r[5] = 0x4B0;
        *H(m + 4) = 0x3C;
        *H(m + 6) = 0x4B0;
        c->r[31] = 0x088E6658u; f_088E450C(c);
        ARG(0) = (uint32_t)*H(m + 2) + 1;
        *H(m + 2) = (uint16_t)ARG(0);
        break;
    case 3: {
        uint32_t t = (uint32_t)S16(m + 4);
        ARG(0) = t - 1;
        if (t != 0) { *H(m + 4) = (uint16_t)ARG(0); break; }
        c->r[31] = 0x088E66B4u; f_088E456C(c);
        if (c->r[2] == 0) { long_timer_down(c, m, 0x088E66F0u); break; }
        ARG(0) = (uint32_t)*H(m + 2) + 1;
        *H(m + 2) = (uint16_t)ARG(0);
        break;
    }
    case 4:
        c->r[31] = 0x088E6700u; f_088E3F44(c);
        if (c->r[2] != 0) {
            ARG(0) = (uint32_t)*H(m + 2) + 1;
            *H(m + 2) = (uint16_t)ARG(0);
        }
        break;
    default: /* 5 */
        ARG(0) = (uint32_t)*H(m) + 1;
        *H(m + 2) = 0;
        *H(m) = (uint16_t)ARG(0);
        break;
    }
common:
    ARG(0) = m; c->r[31] = 0x088E673Cu; f_088E5B30(c);
    ARG(0) = m; c->r[31] = 0x088E6744u; f_088E492C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (m): a results screen's step machine (+2 the step, +4 / +6 the timers): 0 its start
 * (0x088E4770, 0x088E1444) runs on into 1, which sets the next row (0x088DD124's entry by
 * 0x088DF754; +12 / +16 0, 180 frames, +40 1, +37 + 1); 2 the timer +4 down, then 960 frames
 * (+6) and on; 3 +6 down, then 1200 frames and on; 4 shows the prompt text (0x08A01478 at
 * 104 / 202, 0x0880A6CC / 0x0880A7B0) until any pad's +12 / +56 / +100 bit 0x100 or +6 running
 * out moves on (0x088D5640); 5 clears +37 / +38 / +39 / +262 and leaves (0x088D56E4); 100
 * ends it (0x088D56C4). Then 0x088E5B78. A 0x30 frame keeping s0..s2. */
SFA_FUNC(088E9178, results_screen_steps) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    uint32_t m = ARG(0);
    c->r[16] = m;
    uint32_t step = *H(m + 2);
    ARG(0) = step;
    *W(c->r[29] + 36) = c->r[17];
    *W(c->r[29] + 40) = c->r[18];
    *W(c->r[29] + 44) = c->r[31];
    c->r[5] = 0x64;
    if (step >= 6) {
        if (step == 0x64) { ARG(0) = m; c->r[31] = 0x088E9360u; f_088D56C4(c); }
        goto common;
    }
    step_compare_trace(c, step);
    switch (step) {
    case 0:
        c->r[31] = 0x088E91F0u; f_088E4770(c);
        c->r[31] = 0x088E91F8u; f_088E1444(c);
        ARG(0) = (uint32_t)*H(m + 2) + 1;
        c->r[18] = 0xB4;
        *H(m + 2) = (uint16_t)ARG(0);
        c->r[17] = 1;
        goto next_row;
    case 1:
        c->r[18] = 0xB4;
        c->r[17] = 1;
next_row:
        c->r[31] = 0x088E9220u; f_088DD124(c);
        ARG(0) = c->r[2]; c->r[31] = 0x088E9228u; f_088DF754(c);
        ARG(0) = *B(m + 37);
        *W(m + 12) = 0;
        *W(m + 16) = 0;
        *H(m + 4) = (uint16_t)c->r[18];
        c->r[5] = *H(m + 2);
        *B(m + 40) = (uint8_t)c->r[17];
        *B(m + 37) = (uint8_t)(ARG(0) + 1);
        ARG(0) = c->r[5] + 1;
        *H(m + 2) = (uint16_t)ARG(0);
        break;
    case 2:
    case 3: {
        /* step 2 counts +4 down into 960 frames on +6; step 3 counts +6 down into 1200 */
        uint32_t at = step == 2 ? 4 : 6;
        c->r[5] = (uint32_t)S16(m + at) - 1;
        c->r[6] = c->r[5] << 16;
        *H(m + at) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
        ARG(0) = step + 1;
        if (c->r[5] != 0) break;
        c->r[5] = step == 2 ? 0x3C0 : 0x4B0;
        *H(m + 2) = (uint16_t)ARG(0);
        *H(m + 6) = (uint16_t)c->r[5];
        break;
    }
    case 4: {
        uint32_t pads = 0x08E75BA0u;
        c->r[5] = *W(pads + 12);
        c->r[6] = *W(pads + 56);
        ARG(0) = *W(pads + 100);
        c->r[5] |= c->r[6];
        ARG(0) = (c->r[5] | ARG(0)) & 0x100;
        if (ARG(0) == 0) {
            ARG(0) = (uint32_t)S16(m + 6) - 1;
            c->r[5] = ARG(0) << 16;
            *H(m + 6) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
            int left = ARG(0) != 0;
            ARG(0) = 0x08A00000u;
            if (left) goto prompt_text;
        }
        c->r[31] = 0x088E92F8u; f_088D5640(c);
        ARG(0) = (uint32_t)*H(m + 2) + 1;
        *H(m + 2) = (uint16_t)ARG(0);
prompt_text:
        ARG(0) = 0x08A01478u; c->r[5] = 1; c->r[6] = 0x68; c->r[7] = 0xCA; c->r[8] = 0xB;
        c->r[31] = 0x088E9320u; f_0880A6CC(c);
        ARG(0) = 0; c->r[5] = 0x98; c->r[6] = 0xCA;
        c->r[31] = 0x088E9330u; f_0880A7B0(c);
        break;
    }
    default: /* 5 */
        *B(m + 37) = 0;
        *B(m + 38) = 0;
        *B(m + 39) = 0;
        *B(m + 262) = 0;
        ARG(0) = m; c->r[31] = 0x088E9350u; f_088D56E4(c);
        break;
    }
common:
    ARG(0) = m; c->r[31] = 0x088E9368u; f_088E5B78(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}
