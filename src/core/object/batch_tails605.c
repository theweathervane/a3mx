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
void f_0880A6CC(Cpu *c); void f_0880A7B0(Cpu *c); void f_088D561C(Cpu *c); void f_088D56C4(Cpu *c);
void f_088DD114(Cpu *c); void f_088DD124(Cpu *c); void f_088E3F44(Cpu *c); void f_088E448C(Cpu *c);
void f_088E450C(Cpu *c); void f_088E456C(Cpu *c); void f_088E45F0(Cpu *c); void f_088E48EC(Cpu *c);
void f_088E492C(Cpu *c); void f_088E499C(Cpu *c); void f_088E4FF8(Cpu *c); void f_088E5B30(Cpu *c);
void f_088E5C28(Cpu *c); void f_089F31AC(Cpu *c);

/* A screen timer's count down (s0 the screen, +off the 16-bit timer): at 0 the screen fades
 * out (0x088E48EC, 0x81001001). */
static void timer_down_fade(Cpu *c, uint32_t m, uint32_t off, uint32_t ra) {
    ARG(0) = (uint32_t)S16(m + off) - 1;
    c->r[5] = ARG(0) << 16;
    *H(m + off) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    c->r[5] = 0x81000000u;
    if (ARG(0) != 0) return;
    ARG(0) = m; c->r[5] = 0x81001001u;
    c->r[31] = ra; f_088E48EC(c);
}

/* (m): the winners' screen step machine (+2 the step, +4 / +6 the timers, +44 1 when a
 * cue plays (8)): 0 sets 3600 frames; 1 with the cue waits for it (0x088E4FF8, 0x088E45F0)
 * then 30 / 1200 frames, without it plays the cue once +38 is set (120 / 3600 frames), the
 * +4 timer fading out meanwhile; 2 the +4 timer down, then on once the cue ends (0x088E450C,
 * 120 / 1200 frames), +6 fading out meanwhile; 3 the same with 0x088E456C; 4 on once
 * 0x088E3F44 says so (+39 1); 5 picks the next screen (+0 + 1, or 9 once +37 rows reach 3 on
 * stage 4 / 5, else 3 / 5 / 7 by 0x088DD114's count) and restarts it; 100 ends it
 * (0x088D56C4). Then 0x088E5B30 and 0x088E492C. A 0x20 frame keeping s0 / s1. */
SFA_FUNC(088E8954, winners_screen_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    uint32_t m = ARG(0);
    c->r[16] = m;
    uint32_t step = *H(m + 2);
    ARG(0) = step;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0x64;
    if (step >= 6) {
        if (step == 0x64) { ARG(0) = m; c->r[31] = 0x088E8C50u; f_088D56C4(c); }
        goto common;
    }
    c->r[1] = step < 5 ? step + 1 : 5;   /* left by the original's compare chain */
    switch (step) {
    case 0:
        ARG(0) = *B(m + 44);
        c->r[17] = 1;
        if (ARG(0) == 1) { ARG(0) = 8; c->r[31] = 0x088E89D8u; f_088E448C(c); }
        ARG(0) = 0xE10;
        c->r[5] = *H(m + 2);
        *H(m + 4) = 0xE10;
        *H(m + 6) = 1;
        ARG(0) = c->r[5] + 1;
        *H(m + 2) = (uint16_t)ARG(0);
        break;
    case 1:
        ARG(0) = *B(m + 44);
        c->r[5] = 1;
        if (ARG(0) == 1) {
            ARG(0) = m; c->r[31] = 0x088E8A0Cu; f_088E4FF8(c);
            ARG(0) = 8; c->r[31] = 0x088E8A14u; f_088E45F0(c);
            ARG(0) = 0x1E;
            if (c->r[2] == 0) { timer_down_fade(c, m, 4, 0x088E8A60u); break; }
            c->r[5] = *H(m + 2);
            c->r[6] = 0x4B0;
            *H(m + 4) = 0x1E;
            *H(m + 6) = 0x4B0;
            ARG(0) = c->r[5] + 1;
            *H(m + 2) = (uint16_t)ARG(0);
            break;
        }
        ARG(0) = *B(m + 38);
        if (ARG(0) == 0) { timer_down_fade(c, m, 4, 0x088E8ABCu); break; }
        ARG(0) = 8; c->r[31] = 0x088E8A78u; f_088E448C(c);
        ARG(0) = 0x78;
        c->r[5] = *H(m + 2);
        c->r[6] = 0xE10;
        *H(m + 4) = 0x78;
        *H(m + 6) = 0xE10;
        ARG(0) = c->r[5] + 1;
        *H(m + 2) = (uint16_t)ARG(0);
        break;
    case 2: {
        uint32_t t = (uint32_t)S16(m + 4);
        ARG(0) = t - 1;
        if (t != 0) { *H(m + 4) = (uint16_t)ARG(0); break; }
        ARG(0) = 8; c->r[31] = 0x088E8AE0u; f_088E45F0(c);
        if (c->r[2] == 0) { timer_down_fade(c, m, 6, 0x088E8B34u); break; }
        c->r[31] = 0x088E8AF0u; f_088E450C(c);
        ARG(0) = 0x78;
        c->r[5] = *H(m + 2);
        c->r[6] = 0x4B0;
        *H(m + 4) = 0x78;
        *H(m + 6) = 0x4B0;
        ARG(0) = c->r[5] + 1;
        *H(m + 2) = (uint16_t)ARG(0);
        break;
    }
    case 3: {
        uint32_t t = (uint32_t)S16(m + 4);
        ARG(0) = t - 1;
        if (t != 0) { *H(m + 4) = (uint16_t)ARG(0); break; }
        c->r[31] = 0x088E8B58u; f_088E456C(c);
        if (c->r[2] == 0) { timer_down_fade(c, m, 6, 0x088E8B94u); break; }
        ARG(0) = (uint32_t)*H(m + 2) + 1;
        *H(m + 2) = (uint16_t)ARG(0);
        break;
    }
    case 4:
        c->r[31] = 0x088E8BA4u; f_088E3F44(c);
        if (c->r[2] != 0) {
            ARG(0) = *H(m + 2);
            c->r[5] = 1;
            *B(m + 39) = 1;
            ARG(0) += 1;
            *H(m + 2) = (uint16_t)ARG(0);
        }
        break;
    default: { /* 5 */
        ARG(0) = *B(m + 43);
        c->r[5] = 5;
        if (ARG(0) == 4 || ARG(0) == 5) {
            c->r[5] = (int32_t)*B(m + 37) < 3;
            c->r[7] = (uint32_t)*H(m) + 1;
        } else {
            c->r[31] = 0x088E8BF8u; f_088DD114(c);
            c->r[7] = (uint32_t)*H(m) + 1;
            ARG(0) = c->r[2];
            c->r[8] = (int32_t)ARG(0) < 4;
            c->r[6] = *B(m + 37);
            /* the rows needed: 3 for under 4, 5 for under 6, else 7 */
            if (c->r[8] != 0) c->r[5] = 3;
            else {
                c->r[5] = 7;
                ARG(0) = (int32_t)ARG(0) < 6;
                if (ARG(0) != 0) c->r[5] = 5;
            }
            c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
        }
        ARG(0) = 9;
        if (c->r[5] == 0) { *H(m + 2) = 0; *H(m) = 9; }
        else { *H(m) = (uint16_t)c->r[7]; *H(m + 2) = 0; }
        break;
    }
    }
common:
    ARG(0) = m; c->r[31] = 0x088E8C58u; f_088E5B30(c);
    ARG(0) = m; c->r[31] = 0x088E8C60u; f_088E492C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (m): the ranking screen's step machine (+2 the step, +4 the timer; s1 the text buffer
 * 0x08A3F2E2, s2 the 0x08B03F50 slot ids): 0 its set-up (0x088E5C28, +36 / +38 / +39 0, +40
 * 1), the next row's slot (+12, found by id from the 0x08B03EE0 table, +37 + 1), +32 whether
 * 0x088DD124 reaches it, 600 frames and the rank text (0x08A01438, 0x089F31AC; 0x088E499C);
 * 1 the timer down (0x088D561C and on at 0; under 480 any pad's 0x80 also moves on, and the
 * text 0x08A0144C is rebuilt); 2 the screen moves on (+40 0); 100 ends it (0x088D56C4). Each
 * frame draws the text (0x0880A6CC) and, under 480, the prompt (0x0880A7B0); then 0x088E5B30
 * and 0x088E492C. A 0x30 frame keeping s0..s2. */
SFA_FUNC(088E8C74, ranking_screen_steps) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    uint32_t m = ARG(0);
    c->r[16] = m;
    uint32_t step = *H(m + 2);
    c->r[5] = step;
    *W(c->r[29] + 36) = c->r[17];
    uint32_t text = 0x08A3F2E2u;
    c->r[17] = text;
    c->r[6] = 0x64;
    ARG(0) = 1;
    *W(c->r[29] + 40) = c->r[18];
    *W(c->r[29] + 44) = c->r[31];
    if (step == 0x64) {
        ARG(0) = m; c->r[31] = 0x088E8E5Cu; f_088D56C4(c);
        goto draw;
    }
    c->r[6] = 2;
    if (step == 2) {
        ARG(0) = (uint32_t)*H(m) + 1;
        *B(m + 40) = 0;
        *H(m) = (uint16_t)ARG(0);
        *H(m + 2) = 0;
        goto draw;
    }
    if (step == 1) { ARG(0) = (uint32_t)S16(m + 4); goto count; }
    ARG(0) = text;
    if (step != 0) goto draw_text;

    /* step 0 */
    ARG(0) = m; c->r[31] = 0x088E8CC8u; f_088E5C28(c);
    *B(m + 38) = 0;
    ARG(0) = 1;
    *B(m + 39) = 0;
    *B(m + 40) = 1;
    *B(m + 36) = 0;
    c->r[31] = 0x088E8CE0u; f_088DD124(c);
    c->r[18] = 0x08B03F50u;
    {
        uint32_t id = (uint32_t)S8(c->r[2] + c->r[18]);
        c->r[6] = *B(m + 37);
        ARG(0) = id * 7 + c->r[6];
        c->r[6] += 1;
        *B(m + 37) = (uint8_t)c->r[6];
        c->r[7] = 0x08B00000u;
        c->r[5] = (uint32_t)S8(ARG(0) + 0x08B03EE0u);
        /* the slot from 7 down whose id matches, 0 when none does */
        ARG(0) = 7;
        c->r[6] = 7 + c->r[18];
        for (;;) {
            c->r[6] = (uint32_t)S8(c->r[6]);
            if (c->r[6] == c->r[5]) break;
            ARG(0) -= 1;
            c->r[6] = ARG(0) + c->r[18];
            if ((int32_t)ARG(0) < 0) { ARG(0) = 0; break; }
        }
    }
    *W(m + 12) = ARG(0);
    c->r[31] = 0x088E8D4Cu; f_088DD124(c);
    ARG(0) = *W(m + 12);
    c->r[5] = 0x258;
    c->r[6] = ((int32_t)c->r[2] < (int32_t)ARG(0)) ^ 1;
    *B(m + 32) = (uint8_t)c->r[6];
    *H(m + 4) = 0x258;
    ARG(0) += c->r[18];
    c->r[6] = (uint32_t)S8(ARG(0)) + 1;
    ARG(0) = text; c->r[5] = 0x08A01438u;
    c->r[31] = 0x088E8D80u; f_089F31AC(c);
    c->r[31] = 0x088E8D88u; f_088E499C(c);
    ARG(0) = (uint32_t)*H(m + 2) + 1;
    *H(m + 2) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(m + 4);
count:
    ARG(0) -= 1;
    c->r[5] = ARG(0) << 16;
    *H(m + 4) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if (ARG(0) == 0) {
        c->r[31] = 0x088E8DB8u; f_088D561C(c);
        ARG(0) = (uint32_t)*H(m + 2) + 1;
        *H(m + 2) = (uint16_t)ARG(0);
        goto draw;
    }
    {
        int late = (int32_t)S16(m + 4) < 480;
        ARG(0) = late;
        if (!late) { ARG(0) = text; goto draw_text; }
    }
    {
        uint32_t pads = 0x08E75BA0u;
        c->r[5] = *W(pads + 12);
        c->r[6] = *W(pads + 56);
        ARG(0) = *W(pads + 100);
        c->r[5] |= c->r[6];
        ARG(0) = (c->r[5] | ARG(0)) & 0x80;
        c->r[18] = 0x08B03F50u;
        if (ARG(0) != 0) {
            c->r[31] = 0x088E8E08u; f_088D561C(c);
            ARG(0) = (uint32_t)*H(m + 2) + 1;
            *H(m + 2) = (uint16_t)ARG(0);
        }
    }
    ARG(0) = *W(m + 12) + c->r[18];
    c->r[6] = (uint32_t)S8(ARG(0)) + 1;
    c->r[5] = 0x08A0144Cu;
    ARG(0) = text;
    c->r[31] = 0x088E8E34u; f_089F31AC(c);
    ARG(0) = text;
    goto draw_text;
draw:
    ARG(0) = text;
draw_text:
    c->r[5] = 1; c->r[6] = 0x24; c->r[7] = 0xC8; c->r[8] = 0xB;
    c->r[31] = 0x088E8E74u; f_0880A6CC(c);
    {
        int late = (int32_t)S16(m + 4) < 480;
        ARG(0) = 3;
        if (late) { c->r[5] = 0xE8; c->r[6] = 0xC9; c->r[31] = 0x088E8E90u; f_0880A7B0(c); }
    }
    ARG(0) = m; c->r[31] = 0x088E8E98u; f_088E5B30(c);
    ARG(0) = m; c->r[31] = 0x088E8EA0u; f_088E492C(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}
