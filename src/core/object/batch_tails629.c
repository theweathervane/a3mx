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
void f_08805614(Cpu *c); void f_08809FC8(Cpu *c); void f_0880A6CC(Cpu *c); void f_0880A7B0(Cpu *c);
void f_0880B6CC(Cpu *c); void f_0881515C(Cpu *c); void f_0881781C(Cpu *c); void f_08817834(Cpu *c);
void f_08821B6C(Cpu *c); void f_08821F9C(Cpu *c); void f_08822EAC(Cpu *c); void f_08823338(Cpu *c);
void f_088331E4(Cpu *c); void f_08837690(Cpu *c); void f_0887C4CC(Cpu *c); void f_08887AFC(Cpu *c);

#define PRESSED 0x08B014D8u   /* the pads' newly pressed buttons */

/* (t): the save / load task's result shown (state 4; t +5 the result, +8 the mode): on any of
 * 0x8180 pressed, state 5 for a success; 4 (a full card) message 0x50 and state 0xB; a failure
 * message 0x4A (or 0x49 while saving, +8) and state 8 (+9 -1 the cursor). sysdata.c moves a
 * "Load / Save completed." on by itself. */
SFA_FUNC_WRAPPED(08817C10, save_result_wait, sysdata_result_shown) {
    uint32_t t = ARG(0);
    c->r[5] = *W(PRESSED) & 0x8180;
    if (c->r[5] == 0) return;
    c->r[5] = (uint32_t)S8(t + 5);
    c->r[6] = 4;
    if ((int32_t)c->r[5] > 0) {
        int full = c->r[5] == c->r[6];
        c->r[5] = 0x50;
        if (full) {
            c->r[6] = 0xB;
            *B(t + 4) = 0x50;
            c->r[5] = 0xFFFFFFFFu;
            *B(t + 2) = 0xB;
            *B(t + 9) = 0xFF;
            return;
        }
    } else {
        int failed = (int32_t)c->r[5] < 0;
        c->r[5] = 5;
        if (!failed) { *B(t + 2) = 5; return; }
    }
    c->r[5] = (uint32_t)S8(t + 8);
    c->r[5] = c->r[5] == 0 ? 0x4A : 0x49;
    *B(t + 4) = (uint8_t)c->r[5];
    c->r[5] = 8;
    c->r[6] = 0xFFFFFFFFu;
    *B(t + 2) = 8;
    *B(t + 9) = 0xFF;
}

/* (q): a Yes / No question's cursor (q +9: 1 Yes, -1 No), with its sounds (0x0887C4CC): 0x8 to
 * Yes, 0x4 to No; 0x100 cancels (-1), 0x8080 answers with the cursor (0 when none). The cursor
 * is cleared after. sysdata.c answers the load questions Yes by itself. A 0x20 frame keeping
 * s0..s2 and ra. */
SFA_FUNC_WRAPPED(08818BA4, yes_no_question, sysdata_question) {
    c->r[29] -= 0x20;
    uint32_t sp = c->r[29];
    *W(sp + 16) = c->r[16];
    *W(sp + 20) = c->r[17];
    uint32_t q = ARG(0);
    c->r[16] = q;
    c->r[17] = 0x08B00000u;
    ARG(0) = *W(PRESSED);
    *W(sp + 24) = c->r[18];
    c->r[5] = ARG(0) & 0x8;
    *W(sp + 28) = c->r[31];
    {
        int yes = c->r[5] != 0;
        c->r[5] = ARG(0) & 0x4;
        if (yes) {
            c->r[5] = (uint32_t)S8(q + 9);
            c->r[18] = 1;
            int there = c->r[5] == c->r[18];
            c->r[5] = ARG(0) & 0x4;
            if (!there) {
                ARG(0) = 0; c->r[5] = 0x38; c->r[6] = 0xC0;
                c->r[31] = 0x08818BF0u; f_0887C4CC(c);
                *B(q + 9) = (uint8_t)c->r[18];
                ARG(0) = *W(PRESSED);
                c->r[5] = ARG(0) & 0x4;
            }
        }
    }
    {
        int no = c->r[5] != 0;
        c->r[5] = ARG(0) & 0x100;
        if (no) {
            c->r[5] = (uint32_t)S8(q + 9);
            c->r[18] = 0xFFFFFFFFu;
            int there = c->r[5] == c->r[18];
            c->r[5] = ARG(0) & 0x100;
            if (!there) {
                ARG(0) = 0; c->r[5] = 0x38; c->r[6] = 0xC0;
                c->r[31] = 0x08818C24u; f_0887C4CC(c);
                *B(q + 9) = (uint8_t)c->r[18];
                ARG(0) = *W(PRESSED);
                c->r[5] = ARG(0) & 0x100;
            }
        }
    }
    {
        int cancel = c->r[5] != 0;
        ARG(0) &= 0x8080;
        if (cancel) {
            ARG(0) = 0; c->r[5] = 0x2F; c->r[6] = 0xC0;
            c->r[31] = 0x08818C7Cu; f_0887C4CC(c);
            *B(q + 9) = 0;
            c->r[2] = 0xFFFFFFFFu;
        } else {
            int answer = ARG(0) != 0;
            ARG(0) = 0;
            if (answer) {
                c->r[5] = 0x39; c->r[6] = 0xC0;
                c->r[31] = 0x08818C4Cu; f_0887C4CC(c);
                c->r[2] = (uint32_t)S8(q + 9);
                *B(q + 9) = 0;
            } else c->r[2] = 0;
        }
    }
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[18] = *W(sp + 24);
    c->r[31] = *W(sp + 28);
    c->r[29] += 0x20;
}

/* (t): entering NETWORK (t +6 the state, +53 bit 0 which pad): the pad's 44-byte state copied to
 * 0x09524A38, then 0 sets the question up (0x08809FC8, 0x08821F9C, the 0x08823338 cues, two
 * 0x08822EAC boxes, the answer block 0x09524A28, 0x0881781C) and on to 1; 1 asks "Save SYSTEM
 * DATA now?" (a held direction 0x08821B6C, the answer 0x088331E4: state 2 + the answer, cancel
 * 4); 2 saves (0x08817834) and moves to 3; 3 enters (0x0881515C, +146 / +136 1, 0x08805614 with
 * 0x088D8128); 4 goes back (+4 6). States 0 / 1 draw the question's texts and boxes
 * (0x08837690, 0x08887AFC, 0x0880B6CC). sysdata.c answers No by itself. A 0x30 frame keeping
 * s0 / s1 and ra. */
SFA_FUNC_WRAPPED(088335B8, network_entry, sysdata_network_entry) {
    c->r[29] -= 0x30;
    uint32_t sp = c->r[29];
    *W(sp + 32) = c->r[16];
    uint32_t t = ARG(0);
    c->r[16] = t;
    ARG(0) = (uint32_t)S8(t + 53);
    c->r[6] = ARG(0) & 1;
    ARG(0) = 0x09520000u;
    c->r[5] = 0x08E75BA0u;
    *W(sp + 36) = c->r[17];
    *W(sp + 40) = c->r[31];
    c->r[17] = 0x09524A38u;
    if (c->r[6] == 0) c->r[5] += 0x2C;
    /* the pad's state, as the original copies it */
    c->r[6] = *W(c->r[5]);
    c->r[7] = *W(c->r[5] + 4);
    c->r[8] = *W(c->r[5] + 8);
    *W(0x09524A38u) = c->r[6];
    ARG(0) = *W(c->r[5] + 12);
    *W(c->r[17] + 4) = c->r[7];
    c->r[6] = *W(c->r[5] + 16);
    *W(c->r[17] + 8) = c->r[8];
    c->r[7] = *W(c->r[5] + 20);
    *W(c->r[17] + 12) = ARG(0);
    ARG(0) = *W(c->r[5] + 24);
    *W(c->r[17] + 16) = c->r[6];
    c->r[6] = *W(c->r[5] + 28);
    *W(c->r[17] + 20) = c->r[7];
    c->r[7] = *W(c->r[5] + 32);
    *W(c->r[17] + 24) = ARG(0);
    ARG(0) = *W(c->r[5] + 36);
    *W(c->r[17] + 28) = c->r[6];
    c->r[5] = *W(c->r[5] + 40);
    *W(c->r[17] + 32) = c->r[7];
    *W(c->r[17] + 36) = ARG(0);
    *W(c->r[17] + 40) = c->r[5];
    c->r[5] = *H(t + 6);
    ARG(0) = c->r[5] < 5;
    {
        int known = ARG(0) != 0;
        ARG(0) = 0x08A00000u;
        if (!known) goto draw;
    }
    c->r[1] = c->r[5] >= 1 && c->r[5] <= 3 ? c->r[5] + 1 : 4;   /* the original's compare chain */
    switch (c->r[5]) {
    case 0:
        c->r[31] = 0x08833684u; f_08809FC8(c);
        ARG(0) = (uint32_t)*H(t + 6) + 1;
        *H(t + 6) = (uint16_t)ARG(0);
        c->r[31] = 0x08833694u; f_08821F9C(c);
        {
            static const struct { uint8_t a, b; uint32_t ra; } CUES[6] = {
                { 6, 0x10, 0x088336A0u }, { 6, 0x11, 0x088336ACu }, { 6, 0x12, 0x088336B8u },
                { 6, 0x13, 0x088336C4u }, { 6, 0x14, 0x088336D0u }, { 6, 0x19, 0x088336DCu },
            };
            for (int i = 0; i < 6; i++) {
                ARG(0) = CUES[i].a; c->r[5] = CUES[i].b;
                c->r[31] = CUES[i].ra; f_08823338(c);
            }
        }
        c->r[16] = 1;
        ARG(0) = 0x18; c->r[5] = 1; c->r[31] = 0x088336ECu; f_08823338(c);
        ARG(0) = 0x10; c->r[5] = 6; c->r[31] = 0x088336F8u; f_08823338(c);
        ARG(0) = 0x9A; c->r[5] = 7; c->r[31] = 0x08833704u; f_08822EAC(c);
        *B(c->r[2] + 10) = 0;
        ARG(0) = 0x9A; c->r[5] = 7; c->r[31] = 0x08833714u; f_08822EAC(c);
        *B(c->r[2] + 10) = (uint8_t)c->r[16];
        ARG(0) = 0xFF;
        c->r[5] = 0x09520000u;
        c->r[6] = 0x09524A28u;
        *B(0x09524A28u) = 0xFF;
        *B(c->r[6] + 3) = 0;
        ARG(0) = 2;
        *B(c->r[6] + 1) = 0;
        *B(c->r[6] + 2) = 2;
        c->r[31] = 0x0883373Cu; f_0881781C(c);
        ARG(0) = 0x08A00000u;
        break;
    case 1:
        ARG(0) = *W(c->r[17] + 4) & 0xF;
        {
            int held = ARG(0) != 0;
            ARG(0) = c->r[17];
            if (held) {
                ARG(0) = 0x09524A28u; c->r[5] = c->r[17];
                c->r[31] = 0x088337D0u; f_08821B6C(c);
                ARG(0) = 0x08A00000u;
                break;
            }
        }
        c->r[5] = 0; c->r[31] = 0x088337E4u; f_088331E4(c);
        {
            int answered = c->r[2] != 0;
            ARG(0) = 0;
            if (answered) {
                c->r[5] = 0x39; c->r[6] = 0xC0;
                c->r[31] = 0x088337F8u; f_0887C4CC(c);
                ARG(0) = (uint32_t)*B(0x09524A29u) + 2;
                *H(t + 6) = (uint16_t)ARG(0);
                ARG(0) = 0x08A00000u;
                break;
            }
        }
        ARG(0) = *W(c->r[17] + 12) & 0x100;
        {
            int cancel = ARG(0) != 0;
            ARG(0) = 0x08A00000u;
            if (!cancel) break;
        }
        ARG(0) = 0; c->r[5] = 0x2F; c->r[6] = 0xC0;
        c->r[31] = 0x08833830u; f_0887C4CC(c);
        ARG(0) = 4;
        *H(t + 6) = 4;
        ARG(0) = 0x08A00000u;
        break;
    case 2:
        ARG(0) = 1; c->r[5] = 0; c->r[31] = 0x08833848u; f_08817834(c);
        c->r[31] = 0x08833850u; f_08821F9C(c);
        ARG(0) = 3;
        *H(t + 6) = 3;
        goto out;
    case 3:
        c->r[31] = 0x08833874u; f_0881515C(c);
        ARG(0) = 1;
        *B(t + 146) = 1;
        *B(t + 136) = 1;
        ARG(0) = 0x088D8128u; c->r[31] = 0x0883388Cu; f_08805614(c);
        goto out;
    default: /* 4 */
        c->r[31] = 0x088338A8u; f_08821F9C(c);
        ARG(0) = 6;
        *H(t + 4) = 6;
        *H(t + 6) = 0;
        goto out;
    }
draw:
    ARG(0) = 0x089FE2BCu; c->r[5] = 2; c->r[6] = 0x88; c->r[7] = 5; c->r[8] = 0xB;
    c->r[31] = 0x08833758u; f_0880A6CC(c);
    ARG(0) = 0x089FE2D4u; c->r[5] = 1; c->r[6] = 0x68; c->r[7] = 0xCA; c->r[8] = 0xB;
    c->r[31] = 0x08833774u; f_0880A6CC(c);
    ARG(0) = 0; c->r[5] = 0x98; c->r[6] = 0xCA;
    c->r[31] = 0x08833784u; f_0880A7B0(c);
    c->r[31] = 0x0883378Cu; f_08837690(c);
    c->r[31] = 0x08833794u; f_08887AFC(c);
    c->r[31] = 0x0883379Cu; f_0880B6CC(c);
out:
    c->r[16] = *W(sp + 32);
    c->r[17] = *W(sp + 36);
    c->r[31] = *W(sp + 40);
    c->r[29] += 0x30;
}
#undef PRESSED
