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
void f_08804A74(Cpu *c); void f_088051A0(Cpu *c); void f_0880A39C(Cpu *c); void f_0880A6CC(Cpu *c);
void f_0880A87C(Cpu *c); void f_0880AA74(Cpu *c); void f_0880AEA8(Cpu *c); void f_0880B57C(Cpu *c);
void f_08812DDC(Cpu *c); void f_0881369C(Cpu *c); void f_08814320(Cpu *c); void f_08814574(Cpu *c);
void f_088152B0(Cpu *c); void f_08815374(Cpu *c); void f_0881781C(Cpu *c); void f_08817834(Cpu *c);
void f_0882134C(Cpu *c); void f_088214E8(Cpu *c); void f_0882196C(Cpu *c); void f_088219B0(Cpu *c);
void f_0882222C(Cpu *c); void f_08822444(Cpu *c); void f_08822934(Cpu *c); void f_08822D2C(Cpu *c);
void f_08822EAC(Cpu *c); void f_08823304(Cpu *c); void f_088325DC(Cpu *c); void f_08852CA0(Cpu *c);
void f_08852F40(Cpu *c); void f_0886163C(Cpu *c); void f_088616EC(Cpu *c); void f_08861848(Cpu *c);
void f_08862004(Cpu *c); void f_0886B144(Cpu *c); void f_0886B68C(Cpu *c); void f_0887C4CC(Cpu *c);
void f_088BF988(Cpu *c); void f_088CD2D8(Cpu *c); void f_088CD7E4(Cpu *c); void f_088D2E04(Cpu *c);
void f_088D2E54(Cpu *c); void f_088D325C(Cpu *c); void f_088D38C4(Cpu *c); void f_088D392C(Cpu *c);
void f_088D3968(Cpu *c); void f_088D3C80(Cpu *c); void f_088D3D94(Cpu *c); void f_088D3DD8(Cpu *c);
void f_088D3E9C(Cpu *c); void f_088D3EC0(Cpu *c); void f_088DC080(Cpu *c); void f_088DC42C(Cpu *c);
void f_088DCD40(Cpu *c); void f_088DD114(Cpu *c); void f_088DD380(Cpu *c); void f_088DD8F4(Cpu *c);
void f_088E1EC4(Cpu *c); void f_088E3F44(Cpu *c); void f_088E499C(Cpu *c); void f_08951D28(Cpu *c);
void f_089AB8F4(Cpu *c); void f_089C5B08(Cpu *c); void f_089C5BF4(Cpu *c); void f_089CF024(Cpu *c);
void f_089E0C24(Cpu *c); void f_089F3430(Cpu *c); void f_089F3470(Cpu *c);

/* (): the screen-change flags (0x08E75C50/52/54): each set group of 0x089E0C24 slots released (0xA0
 * x36 and, with 0x08E75A28 set, 0x90 x4; 0xD0 x11; 0xE0 x6), the flags reset; then the seven
 * 0x08812DDC panels (8, 7, 9, 0x11, 0x12, 0x13, 0x18), slots 0x70/0x71, 0x08814320, 0x08814574 and
 * 0x0881369C. */
SFA_FUNC(08812C74, release_screen_slots) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 40) = c->r[22];
    c->r[22] = 0x08E70000u;
    ARG(0) = *H(c->r[22] + 23632);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 36) = c->r[21];
    c->r[21] = 0x8080;
    c->r[18] = 0x8080;
    c->r[17] = 0x08E70000u;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[20];
    *W(c->r[29] + 44) = c->r[31];
    c->r[16] = 0x08E70000u;
    if (ARG(0) != c->r[21]) {
        c->r[19] = 0x08E75A18u;
        c->r[20] = 0;
        do {
            ARG(0) = c->r[20] + 0xA0; c->r[31] = 0x08812CC8u; f_089E0C24(c);
            c->r[20] += 1;
            ARG(0) = (int32_t)c->r[20] < 36;
        } while (ARG(0) != 0);
        ARG(0) = *W(c->r[19] + 16);
        c->r[20] = 0;
        if (ARG(0) != 0) {
            do {
                ARG(0) = c->r[20] + 0x90; c->r[31] = 0x08812CECu; f_089E0C24(c);
                c->r[20] += 1;
                ARG(0) = (int32_t)c->r[20] < 4;
            } while (ARG(0) != 0);
            *W(c->r[19] + 16) = 0;
        }
    }
    ARG(0) = *H(c->r[17] + 23634);
    *H(c->r[22] + 23632) = (uint16_t)c->r[18];
    if (ARG(0) != c->r[21]) {
        c->r[20] = 0;
        do {
            ARG(0) = c->r[20] + 0xD0; c->r[31] = 0x08812D18u; f_089E0C24(c);
            c->r[20] += 1;
            ARG(0) = (int32_t)c->r[20] < 11;
        } while (ARG(0) != 0);
    }
    ARG(0) = *H(c->r[16] + 23636);
    *H(c->r[17] + 23634) = (uint16_t)c->r[18];
    if (ARG(0) != 0) {
        c->r[20] = 0;
        do {
            ARG(0) = c->r[20] + 0xE0; c->r[31] = 0x08812D40u; f_089E0C24(c);
            c->r[20] += 1;
            ARG(0) = (int32_t)c->r[20] < 6;
        } while (ARG(0) != 0);
    }
    *H(c->r[16] + 23636) = 0;
    static const uint8_t panels[7] = { 8, 7, 9, 0x11, 0x12, 0x13, 0x18 };
    for (uint32_t i = 0; i < 7; i++) { ARG(0) = panels[i]; c->r[31] = 0x08812D5Cu + 8u * i; f_08812DDC(c); }
    ARG(0) = 0x70; c->r[31] = 0x08812D94u; f_089E0C24(c);
    ARG(0) = 0x71; c->r[31] = 0x08812D9Cu; f_089E0C24(c);
    c->r[31] = 0x08812DA4u; f_08814320(c);
    c->r[31] = 0x08812DACu; f_08814574(c);
    c->r[31] = 0x08812DB4u; f_0881369C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[20] = *W(c->r[29] + 32);
    c->r[21] = *W(c->r[29] + 36);
    c->r[22] = *W(c->r[29] + 40);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

/* (obj): unless the round is stopped or paused: 0x08852F40; first (+6 set) within 0xB0 of
 * 0x092E88B2 (else 0x0882196C with the 0x08A15F1C entry by +3); 0x08852CA0 on +76; on +77 the
 * 0x08A15F1C row (32 each) by 0x0880AEA8 (1, .., 0, 0x3B, 1); with +75 0x40 (or near) step 4,
 * +82 120, 0x0882196C (0x08A15F18 entry) and 0x0880AEA8 (0x08A15F3C); then 0x088219B0; always
 * 0x088214E8 (0x180). */
SFA_FUNC(088532CC, wait_near_c196c) {
    c->r[29] -= 0x30;
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[5] + 37);
    c->r[5] = (uint32_t)S8(c->r[5] + 52);
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] | c->r[5];
    *W(c->r[29] + 36) = c->r[31];
    {
        int stopped = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (stopped) goto tail;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08853300u; f_08852F40(c);
    ARG(0) = *B(c->r[16] + 6);
    {
        int later = ARG(0) != 0;
        ARG(0) = 1;
        if (!later) {
            *B(c->r[16] + 6) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)S16(c->r[16] + 18);
            c->r[5] = (uint32_t)S16(0x092E88A0u + 18) + 0xB0;
            ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
            int near = ARG(0) != 0;
            ARG(0) = 4;
            if (near) goto step4;
            ARG(0) = (*B(c->r[16] + 3) << 2) + 0x08A15F18u;
            c->r[5] = *W(ARG(0) + 4);
            ARG(0) = c->r[16]; c->r[31] = 0x08853350u; f_0882196C(c);
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08853364u; f_08852CA0(c); }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = ARG(0) << 5;
    if (ARG(0) != 0) {
        ARG(0) = 0x08A15F1Cu;
        c->r[5] += ARG(0);
        ARG(0) = 1;
        c->r[6] = 0;
        c->r[7] = 0x3B;
        c->r[8] = 1; c->r[31] = 0x08853394u; f_0880AEA8(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    c->r[5] = 0x40;
    if (ARG(0) != c->r[5]) goto move;
    ARG(0) = 4;
step4:
    c->r[5] = *B(c->r[16] + 3);
    *B(c->r[16] + 5) = (uint8_t)ARG(0);
    ARG(0) = 0x78;
    *B(c->r[16] + 6) = 0;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (c->r[5] << 2) + 0x08A15F18u;
    c->r[5] = *W(ARG(0));
    ARG(0) = c->r[16]; c->r[31] = 0x088533D8u; f_0882196C(c);
    ARG(0) = 1;
    c->r[6] = 0;
    c->r[7] = 0x3B;
    c->r[8] = 1;
    c->r[5] = 0x08A15F3Cu; c->r[31] = 0x088533F4u; f_0880AEA8(c);
move:
    ARG(0) = c->r[16]; c->r[31] = 0x088533FCu; f_088219B0(c);
    ARG(0) = c->r[16];
tail:
    c->r[5] = 0x180; c->r[31] = 0x08853408u; f_088214E8(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (): the 0x08E75912 option screen: +66 0x20; with its +5 set the 0x08A3B10C handler by +1;
 * else the frame (0x0880A6CC), the cursor stepped on both pads (0x088BF988, 0..3), and on a
 * confirm 0x0887C4CC (0x39) the first time, 0x0880A39C, +5 set, 0x08B02E2A 20 and unless on item
 * 3 0x08823304 and 0x0880A87C; on cancel 0x0887C4CC (0x2F), 0x0880A39C and +0 on. */
SFA_FUNC(088BF0FC, option_screen_step) {
    c->r[29] -= 0x30;
    c->r[5] = 0x08E75910u;
    ARG(0) = 0x20;
    *W(c->r[29] + 36) = c->r[17];
    c->r[17] = c->r[5] + 2;
    *B(c->r[5] + 66) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[17] + 5);
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 40) = c->r[18];
    *W(c->r[29] + 44) = c->r[31];
    {
        int open = ARG(0) != 0;
        ARG(0) = 0x08A00000u;
        if (open) {
            ARG(0) = (uint32_t)S8(c->r[17] + 1);
            c->r[5] = 0x08A3B10Cu;
            ARG(0) = (ARG(0) << 2) + c->r[5];
            ARG(0) = *W(ARG(0));
            c->r[31] = 0x088BF150u; rt_call_indirect(c, ARG(0));
            goto done;
        }
    }
    *B(c->r[17] + 4) = 0;
    c->r[5] = 2;
    c->r[6] = 0x58;
    c->r[7] = 5;
    c->r[8] = 0xB;
    ARG(0) = 0x089FFDB8u; c->r[31] = 0x088BF174u; f_0880A6CC(c);
    c->r[18] = 0x08E75BA0u;
    c->r[5] = (uint32_t)S8(c->r[17] + 1);
    c->r[16] = 3;
    ARG(0) = c->r[18];
    c->r[6] = 3; c->r[31] = 0x088BF190u; f_088BF988(c);
    *B(c->r[17] + 1) = (uint8_t)c->r[2];
    c->r[5] = (uint32_t)S8(c->r[17] + 1);
    ARG(0) = c->r[18] + 0x2C;
    c->r[6] = 3; c->r[31] = 0x088BF1A4u; f_088BF988(c);
    ARG(0) = *W(c->r[18] + 12) | *W(c->r[18] + 56);
    c->r[5] = ARG(0) & 0x80;
    *B(c->r[17] + 1) = (uint8_t)c->r[2];
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S8(c->r[17] + 5);
        int was = ARG(0) != 0;
        ARG(0) = 0;
        if (!was) { c->r[5] = 0x39; c->r[6] = 0xC0; c->r[31] = 0x088BF1D4u; f_0887C4CC(c); }
        c->r[31] = 0x088BF1DCu; f_0880A39C(c);
        ARG(0) = 1;
        *B(c->r[17] + 5) = (uint8_t)ARG(0);
        c->r[5] = 0x14;
        ARG(0) = 0x08B00000u;
        c->r[6] = (uint32_t)S8(c->r[17] + 1);
        *H(ARG(0) + 11818) = (uint16_t)c->r[5];
        if (c->r[6] == c->r[16]) goto done;
        c->r[31] = 0x088BF200u; f_08823304(c);
        c->r[31] = 0x088BF208u; f_0880A87C(c);
        goto done;
    }
    ARG(0) &= 0x100;
    {
        int none = ARG(0) == 0;
        ARG(0) = 0;
        if (none) goto done;
    }
    c->r[5] = 0x2F; c->r[6] = 0xC0; c->r[31] = 0x088BF228u; f_0887C4CC(c);
    c->r[31] = 0x088BF230u; f_0880A39C(c);
    ARG(0) = (uint32_t)S8(c->r[17]) + 1;
    *B(c->r[17]) = (uint8_t)ARG(0);
done:
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

/* (screen): by its step (+1): 0 the 0x08A05898 choice stepped on both pads (0x088CD2D8, 1) and on
 * confirm 0x0887C4CC (0x39), the step on, 0x0882222C, 0x08822444 and 0x0881781C, on cancel
 * 0x0887C4CC (0x2F) and 0x08E75914 / step cleared; 1 on with 0x08817834 (0, 1 or 4 by the choice);
 * 2 0x08822934, 0x08823304, 0x088CD7E4 and cleared. */
SFA_FUNC(088CC8F4, choice_screen_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 1);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[5] = (int32_t)ARG(0) < 2;
    if ((int32_t)ARG(0) > 0) {
        if (c->r[5] != 0) {
            ARG(0) += 1;
            *B(c->r[16] + 1) = (uint8_t)ARG(0);
            ARG(0) = *W(0x08A00000u + 22680);
            int two = ARG(0) != 0;
            ARG(0) = 0;
            c->r[5] = two ? 4 : 1;
            c->r[31] = two ? 0x088CCA20u : 0x088CCA10u; f_08817834(c);
            goto done;
        }
        ARG(0) = (int32_t)ARG(0) < 3;
        if (ARG(0) == 0) goto done;
        c->r[31] = 0x088CCA30u; f_08822934(c);
        c->r[31] = 0x088CCA38u; f_08823304(c);
        c->r[31] = 0x088CCA40u; f_088CD7E4(c);
        ARG(0) = 0x08E75910u;
        *H(ARG(0) + 4) = 0;
        *B(c->r[16] + 1) = 0;
        *B(c->r[16] + 9) = 0;
        goto done;
    }
    if ((int32_t)ARG(0) < 0) goto done;
    ARG(0) = 0x08E70000u;
    c->r[17] = 0x08A00000u;
    c->r[18] = ARG(0) + 0x5BA0;
    c->r[5] = *W(c->r[17] + 22680);
    ARG(0) = c->r[18];
    c->r[6] = 1; c->r[31] = 0x088CC960u; f_088CD2D8(c);
    *W(c->r[17] + 22680) = c->r[2];
    ARG(0) = c->r[18] + 0x2C;
    c->r[5] = c->r[2];
    c->r[6] = 1; c->r[31] = 0x088CC974u; f_088CD2D8(c);
    ARG(0) = *W(c->r[18] + 12) | *W(c->r[18] + 56);
    c->r[5] = ARG(0) & 0x80;
    *W(c->r[17] + 22680) = c->r[2];
    if (c->r[5] != 0) {
        ARG(0) = 0;
        c->r[5] = 0x39; c->r[6] = 0xC0; c->r[31] = 0x088CC99Cu; f_0887C4CC(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 1) + 1;
        *B(c->r[16] + 1) = (uint8_t)ARG(0); c->r[31] = 0x088CC9ACu; f_0882222C(c);
        c->r[31] = 0x088CC9B4u; f_08822444(c);
        c->r[31] = 0x088CC9BCu; f_0881781C(c);
        goto done;
    }
    ARG(0) &= 0x100;
    {
        int none = ARG(0) == 0;
        ARG(0) = 0;
        if (none) goto done;
    }
    c->r[5] = 0x2F; c->r[6] = 0xC0; c->r[31] = 0x088CC9DCu; f_0887C4CC(c);
    ARG(0) = 0x08E75910u;
    *H(ARG(0) + 4) = 0;
    *B(c->r[16] + 1) = 0;
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (screen): by its step (+0): 0 the 0x088E1EC4/0x088DCD40/0x088DC42C setup and on as 1; 1 on
 * 0x088E3F44 0x0880AA74 and on; 2 on once 0x08E7596D is clear; later the 0x08E75910 menu reset
 * (cursor, flags, 0x09525DE4 entries), 0x0882134C, 0x088051A0, the screen loads and 0x088325DC
 * (0x08E75910, 0x092E1228). */
SFA_FUNC(088D7954, menu_return_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *H(c->r[16]);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 0x08E75910u;
    if ((int32_t)ARG(0) > 0) {
        c->r[5] = (int32_t)ARG(0) < 2;
        int one = c->r[5] != 0;
        ARG(0) = (int32_t)ARG(0) < 3;
        if (one) goto step1;
        if (ARG(0) != 0) {
            ARG(0) = (uint32_t)S8(c->r[17] + 93);
            if (ARG(0) != 0) goto done;
            ARG(0) = *H(c->r[16]) + 1;
            *H(c->r[16]) = (uint16_t)ARG(0);
            goto done;
        }
        goto reset;
    }
    if ((int32_t)ARG(0) < 0) goto reset;
    c->r[31] = 0x088D79ACu; f_088E1EC4(c);
    c->r[31] = 0x088D79B4u; f_088DCD40(c);
    c->r[31] = 0x088D79BCu; f_088DC42C(c);
    ARG(0) = *H(c->r[16]) + 1;
    *H(c->r[16]) = (uint16_t)ARG(0);
step1:
    c->r[31] = 0x088D79D0u; f_088E3F44(c);
    if (c->r[2] == 0) goto done;
    c->r[31] = 0x088D79E0u; f_0880AA74(c);
    ARG(0) = *H(c->r[16]) + 1;
    *H(c->r[16]) = (uint16_t)ARG(0);
    goto done;
reset:
    c->r[31] = 0x088D7A10u; f_0880B57C(c);
    *H(c->r[17] + 6) = 0;
    *H(c->r[17] + 4) = 0;
    *H(c->r[17] + 2) = 0;
    *H(c->r[17]) = 0;
    ARG(0) = 1;
    *B(c->r[17] + 137) = (uint8_t)ARG(0);
    *B(c->r[17] + 146) = 0;
    *B(c->r[17] + 57) = 0;
    ARG(0) = *B(0x09520000u + 24036);
    *B(c->r[17] + 41) = (uint8_t)ARG(0);
    *B(c->r[17] + 53) = (uint8_t)ARG(0);
    *B(c->r[16] + 34) = 0;
    *W(c->r[16] + 8) = 0;
    *B(c->r[16] + 59) = 0;
    ARG(0) = 0x08A40000u;
    *B(ARG(0) - 5896) = 0;
    ARG(0) = (uint32_t)S16(c->r[16] + 50);
    c->r[5] = *B(c->r[16] + 55);
    ARG(0) += c->r[5]; c->r[31] = 0x088D7A64u; f_0882134C(c);
    ARG(0) = *B(0x08A058A0u + 511); c->r[31] = 0x088D7A74u; f_088051A0(c);
    ARG(0) = 0x08E70000u;
    *B(ARG(0) + 23448) = 0; c->r[31] = 0x088D7A80u; f_08815374(c);
    c->r[31] = 0x088D7A88u; f_088152B0(c);
    c->r[31] = 0x088D7A90u; f_088DD8F4(c);
    c->r[31] = 0x088D7A98u; f_088DC080(c);
    ARG(0) = 0; c->r[31] = 0x088D7AA0u; f_08804A74(c);
    c->r[5] = 0x092E1228u;
    ARG(0) = c->r[17]; c->r[31] = 0x088D7AB0u; f_088325DC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (state): every 0x088DD380 text slot up to 0x088DD114 cleared (0x089F3470, 4 bytes) and marked
 * 0x438; the state's +37..+40/+262 flags, the 0x08B03F18 line, +62 (0xC0) and +254 (8) cleared;
 * the 0x08B03EE0 header copied from 0x08A3ECD0 (or 0x08A3ED08 for kinds 4/5 or a 0x088DD114 count
 * of 4..5); then 0x088E499C. */
SFA_FUNC(088E49A4, text_slots_reset) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[20];
    *W(c->r[29] + 36) = c->r[21];
    *W(c->r[29] + 40) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x088E49CCu; f_088DD114(c);
    c->r[17] = c->r[2];
    c->r[20] = 5;
    c->r[21] = 0x08B03EE0u;
    if ((int32_t)c->r[17] >= 0) {
        c->r[19] = 0x438;
        do {
            ARG(0) = c->r[17]; c->r[31] = 0x088E49ECu; f_088DD380(c);
            c->r[18] = c->r[2];
            ARG(0) = c->r[18];
            if (c->r[18] != 0) { c->r[5] = 0; c->r[6] = 4; c->r[31] = 0x088E4A04u; f_089F3470(c); }
            c->r[17] -= 1;
            *H(c->r[18]) = (uint16_t)c->r[19];
        } while ((int32_t)c->r[17] >= 0);
    }
    *B(c->r[16] + 37) = 0;
    *B(c->r[16] + 38) = 0;
    *B(c->r[16] + 39) = 0;
    *B(c->r[16] + 40) = 0;
    *B(c->r[16] + 262) = 0;
    c->r[5] = 0;
    c->r[6] = 0x38;
    ARG(0) = 0x08B03F18u; c->r[31] = 0x088E4A38u; f_089F3470(c);
    ARG(0) = c->r[16] + 0x3E;
    c->r[5] = 0;
    c->r[6] = 0xC0; c->r[31] = 0x088E4A48u; f_089F3470(c);
    ARG(0) = c->r[16] + 0xFE;
    c->r[5] = 0;
    c->r[6] = 8; c->r[31] = 0x088E4A58u; f_089F3470(c);
    c->r[16] = *B(c->r[16] + 43);
    ARG(0) = 4;
    if (c->r[16] == ARG(0) || c->r[16] == c->r[20]) c->r[5] = 3;
    else {
        c->r[31] = 0x088E4A80u; f_088DD114(c);
        ARG(0) = c->r[2];
        c->r[6] = (int32_t)ARG(0) < 4;
        c->r[5] = 3;
        if (c->r[6] == 0) {
            c->r[5] = 7;
            ARG(0) = (int32_t)ARG(0) < 6;
            if (ARG(0) != 0) c->r[5] = c->r[20];
        }
    }
    {
        int five = c->r[5] == c->r[20];
        c->r[5] = 0x08A40000u;
        ARG(0) = c->r[21];
        c->r[6] = 0x38;
        if (five) { c->r[5] = 0x08A3ED08u; c->r[31] = 0x088E4ABCu; f_089F3430(c); }
        else { c->r[5] = 0x08A3ECD0u; c->r[31] = 0x088E4AD4u; f_089F3430(c); }
    }
    c->r[31] = 0x088E4ADCu; f_088E499C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[20] = *W(c->r[29] + 32);
    c->r[21] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* (obj): while its +40 owner has +75 negative: with its own +75 negative state 5 and move +194 *
 * 2 + 0x24; else on +77 (cleared) two 0x08822EAC (0x19, 1/0) children copying its position and
 * look (+9 1 / 0), then 0x08951D28. */
SFA_FUNC(08951B9C, spawn_pair_1d28) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 40);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[5] + 75);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(0) >= 0) goto done;
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 5;
        ARG(0) <<= 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = (ARG(0) + 0x24) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x08951BE8u; f_088616EC(c);
        goto done;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = 0x19;
        c->r[5] = 1; c->r[31] = 0x08951C08u; f_08822EAC(c);
        ARG(0) = c->r[2];
        c->r[6] = ARG(0);
        if (ARG(0) != 0) {
            ARG(0) = 1;
            *B(c->r[6] + 9) = (uint8_t)ARG(0);
            ARG(0) = *B(c->r[16] + 14);
            *B(c->r[6] + 14) = (uint8_t)ARG(0);
            ARG(0) = *B(c->r[16] + 11);
            *B(c->r[6] + 11) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)S16(c->r[16] + 38);
            *H(c->r[6] + 38) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)S8(c->r[16] + 12);
            *B(c->r[6] + 12) = (uint8_t)ARG(0);
            ARG(0) = *B(c->r[16] + 13);
            *B(c->r[6] + 13) = (uint8_t)ARG(0);
            ARG(0) = *W(c->r[16] + 16);
            *W(c->r[6] + 16) = ARG(0);
            ARG(0) = *W(c->r[16] + 20);
            *W(c->r[6] + 20) = ARG(0);
            c->r[5] = (uint32_t)S16(c->r[16] + 132);
            ARG(0) = 0x19;
            *H(c->r[6] + 132) = (uint16_t)c->r[5];
            c->r[7] = *H(c->r[16] + 24);
            c->r[5] = 0;
            *H(c->r[6] + 24) = (uint16_t)c->r[7]; c->r[31] = 0x08951C70u; f_08822EAC(c);
            ARG(0) = c->r[2];
            if (ARG(0) != 0) {
                *B(ARG(0) + 9) = 0;
                c->r[5] = *B(c->r[16] + 14);
                *B(ARG(0) + 14) = (uint8_t)c->r[5];
                c->r[5] = *B(c->r[16] + 11);
                *B(ARG(0) + 11) = (uint8_t)c->r[5];
                c->r[5] = (uint32_t)S16(c->r[16] + 38);
                *H(ARG(0) + 38) = (uint16_t)c->r[5];
                c->r[5] = (uint32_t)S8(c->r[16] + 12);
                *B(ARG(0) + 12) = (uint8_t)c->r[5];
                c->r[5] = *B(c->r[16] + 13);
                *B(ARG(0) + 13) = (uint8_t)c->r[5];
                c->r[5] = *W(c->r[16] + 16);
                *W(ARG(0) + 16) = c->r[5];
                c->r[5] = *W(c->r[16] + 20);
                *W(ARG(0) + 20) = c->r[5];
                c->r[5] = (uint32_t)S16(c->r[16] + 132);
                *H(ARG(0) + 132) = (uint16_t)c->r[5];
                c->r[5] = *H(c->r[16] + 24);
                *H(ARG(0) + 24) = (uint16_t)c->r[5];
            }
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08951CD0u; f_08951D28(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* The 089ABF4C/089AC0A4 strike: landing (0x08862004) state 1/0/3/2 and 0x0886163C (0x11); else
 * 0x08861848 and on +77 1 state st with an 0x08822D2C (0x25, kind) child set up by 0x089AB8F4
 * (+346 + add, at its floor, +260 8, +311 2, +312 8), and with +251 set and +286 not below +662 a
 * second one with +280 from +662. */
static void strike_spawn(Cpu *c, uint32_t base, uint32_t st, uint32_t kind, uint32_t add) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = base + 0x20; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 235) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = 1;
        *B(c->r[16] + 73) = 0;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        ARG(0) = 3;
        *B(c->r[16] + 5) = 0;
        c->r[5] = 2;
        *B(c->r[16] + 6) = (uint8_t)ARG(0);
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = 0x11; c->r[31] = base + 0x60; f_0886163C(c);
        goto done;
    }
    ARG(0) = c->r[16]; c->r[31] = base + 0x70; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 1;
    {
        int no = ARG(0) != c->r[5];
        ARG(0) = st;
        if (no) goto done;
    }
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 77) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0x25; c->r[6] = kind; c->r[31] = base + 0x98; f_08822D2C(c);
    c->r[19] = c->r[2];
    ARG(0) = c->r[16];
    if (c->r[19] == 0) goto done;
    c->r[5] = c->r[19]; c->r[31] = base + 0xAC; f_089AB8F4(c);
    ARG(0) = (uint32_t)S8(c->r[19] + 346);
    c->r[18] = 8;
    ARG(0) += add;
    *B(c->r[19] + 346) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[17] = 2;
    *H(c->r[19] + 132) = (uint16_t)ARG(0);
    *B(c->r[19] + 260) = (uint8_t)c->r[18];
    *B(c->r[19] + 311) = (uint8_t)c->r[17];
    *B(c->r[19] + 312) = (uint8_t)c->r[18];
    ARG(0) = (uint32_t)S8(c->r[16] + 251);
    if (ARG(0) == 0) goto done;
    ARG(0) = (uint32_t)S16(c->r[16] + 286);
    c->r[5] = (uint32_t)S16(c->r[16] + 662);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    {
        int below = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (below) goto done;
    }
    c->r[5] = 0x25; c->r[6] = kind; c->r[31] = base + 0x100; f_08822D2C(c);
    c->r[19] = c->r[2];
    ARG(0) = c->r[16];
    if (c->r[19] == 0) goto done;
    c->r[5] = c->r[19]; c->r[31] = base + 0x114; f_089AB8F4(c);
    ARG(0) = (uint32_t)S8(c->r[19] + 346) + add;
    *B(c->r[19] + 346) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    *H(c->r[19] + 132) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 662);
    *B(c->r[19] + 260) = (uint8_t)c->r[18];
    *B(c->r[19] + 280) = (uint8_t)ARG(0);
    *B(c->r[19] + 311) = (uint8_t)c->r[17];
    *B(c->r[19] + 312) = (uint8_t)c->r[18];
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

SFA_FUNC(089ABF4C, strike_spawn_a) { strike_spawn(c, 0x089ABF4Cu, 2, 5, 0xF); }
SFA_FUNC(089AC0A4, strike_spawn_b) { strike_spawn(c, 0x089AC0A4u, 3, 1, 3); }

/* (obj): with +77 1 the state (+7) up 2, +836 -1 and 0x0886B144 (0x66); else 0x088D3EC0 and the
 * +77 command (16..19) as in 0x089B70E8 but 19 being 0x088D38C4 (-16, 0x40); then airborne on
 * 0x08862004 it lands (+20 at the floor). */
SFA_FUNC(089B73C0, command_steps_land) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == c->r[6]) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xFFFFFFFFu;
        ARG(0) += 2;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 836) = c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = 0x66; c->r[31] = 0x089B7404u; f_0886B144(c);
        goto land;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089B7414u; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = ARG(0) & 0x10;
    {
        int none = c->r[5] == 0;
        c->r[5] = (int32_t)ARG(0) < 18;
        if (none) goto land;
    }
    if (c->r[5] != 0) {
        c->r[5] = (int32_t)ARG(0) < 16;
        int low = c->r[5] != 0;
        ARG(0) = (int32_t)ARG(0) < 17;
        if (low) goto clear;
        int sixteen = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!sixteen) {
            c->r[5] = 0x15; c->r[31] = 0x089B7498u; f_088D2E04(c);
            ARG(0) = c->r[16];
            c->r[5] = 0x1E; c->r[31] = 0x089B74A4u; f_088D2E04(c);
            goto clear;
        }
        ARG(0) = c->r[16];
        c->r[5] = 0x32; c->r[31] = 0x089B744Cu; f_088D2E54(c);
        ARG(0) = c->r[16];
        c->r[5] = 0xFFFFFFE0u; c->r[6] = 0; c->r[31] = 0x089B745Cu; f_088D392C(c);
        ARG(0) = (uint32_t)S8(c->r[17] + 337);
        c->r[5] = 3; c->r[31] = 0x089B7468u; f_088D3C80(c);
        goto clear;
    }
    c->r[5] = (int32_t)ARG(0) < 19;
    {
        int eighteen = c->r[5] != 0;
        ARG(0) = (int32_t)ARG(0) < 20;
        if (eighteen) {
            ARG(0) = c->r[16];
            c->r[5] = 6; c->r[31] = 0x089B74B8u; f_088D2E54(c);
            ARG(0) = c->r[16];
            c->r[5] = 0xFFFFFFE0u; c->r[6] = 0x10; c->r[31] = 0x089B74C8u; f_088D38C4(c);
            ARG(0) = c->r[16];
            c->r[5] = 0x52; c->r[31] = 0x089B74D4u; f_0886B68C(c);
            ARG(0) = c->r[16];
            c->r[5] = 0xFFFFFFE0u; c->r[6] = 0; c->r[31] = 0x089B74E4u; f_088D3968(c);
            goto clear;
        }
        int nineteen = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (nineteen) { c->r[5] = 0xFFFFFFF0u; c->r[6] = 0x40; c->r[31] = 0x089B74FCu; f_088D38C4(c); }
    }
clear:
    *B(c->r[16] + 77) = 0;
land:
    ARG(0) = (uint32_t)S8(c->r[16] + 73);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089B7514u; f_08862004(c);
        if (c->r[2] != 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            *B(c->r[16] + 73) = 0;
            ARG(0) <<= 16;
            *W(c->r[16] + 20) = ARG(0);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): whether its +236 move may go on, by kind: 0/12 always, 1 (+78 cleared), 2 airborne,
 * 3 airborne with +238 set (+193 set), 4 with +112 positive, 5 0x088D325C with +386 not positive,
 * 6 0x088D325C with +386 clear and airborne, 8 with +254 set (+235 cleared), 11 airborne with +238
 * set (+193 cleared); others no. */
SFA_FUNC(089B9C5C, move_may_continue_b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 236);
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] = c->r[5] < 0xDu;
    if (c->r[6] == 0) goto no;
    c->r[5] <<= 2;
    c->r[1] = *W(0x08A00000u + c->r[5] + 6104);
    switch (c->r[5] >> 2) {
    case 0: case 12: goto yes;
    case 1: *B(ARG(0) + 78) = 0; goto yes;
    case 2:
        ARG(0) = (uint32_t)S8(ARG(0) + 73);
        if (ARG(0) == 0) goto no;
        goto yes;
    case 3:
        c->r[5] = (uint32_t)S8(ARG(0) + 73);
        if (c->r[5] == 0) goto no;
        c->r[5] = (uint32_t)S8(ARG(0) + 238);
        c->r[2] = 1;
        if (c->r[5] == 0) goto no;
        *B(ARG(0) + 193) = (uint8_t)c->r[2];
        goto out;
    case 4:
        ARG(0) = (uint32_t)S16(ARG(0) + 112);
        if ((int32_t)ARG(0) <= 0) goto no;
        goto yes;
    case 5:
        c->r[5] = (uint32_t)S8(ARG(0) + 386);
        if ((int32_t)c->r[5] > 0) goto no;
        c->r[31] = 0x089B9D9Cu; f_088D325C(c);
        goto out;
    case 6:
        c->r[5] = (uint32_t)S8(ARG(0) + 386);
        if (c->r[5] != 0) goto no;
        c->r[5] = (uint32_t)S8(ARG(0) + 73);
        if (c->r[5] == 0) goto no;
        c->r[31] = 0x089B9D7Cu; f_088D325C(c);
        goto out;
    case 8:
        c->r[5] = (uint32_t)S8(ARG(0) + 254);
        if (c->r[5] == 0) goto no;
        *B(ARG(0) + 235) = 0;
        goto yes;
    case 11:
        c->r[5] = (uint32_t)S8(ARG(0) + 73);
        if (c->r[5] == 0) goto no;
        c->r[5] = (uint32_t)S8(ARG(0) + 238);
        if (c->r[5] == 0) goto no;
        *B(ARG(0) + 193) = 0;
        goto yes;
    default: goto no;
    }
yes:
    c->r[2] = 1;
    goto out;
no:
    c->r[2] = 0;
out:
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 0x088D3DD8 and moved (x unless held by +123); with its parent's (+88) +539 set state 4, a
 * hop (x 6 mirrored when facing 1, y 8, y step -0x6000) and 0x089C5B08 (3); else landing at the
 * parent's floor: held while the parent is in 1/0/8 state 3 and reset (live, 0x089C5B08 (+194 +
 * 8)), otherwise the state on and 0x089C5B08 (2). */
SFA_FUNC(089C4EC8, move_or_land_5b08) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 88); c->r[31] = 0x089C4EE4u; f_088D3DD8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 123);
    if (ARG(0) == 0) {
        c->r[5] = *W(c->r[16] + 16);
        c->r[6] = *W(c->r[16] + 96);
        c->r[5] += c->r[6];
        *W(c->r[16] + 16) = c->r[5];
    }
    c->r[5] = *W(c->r[16] + 20);
    c->r[6] = *W(c->r[16] + 100);
    c->r[5] += c->r[6];
    *W(c->r[16] + 20) = c->r[5];
    c->r[5] = (uint32_t)S8(c->r[17] + 539);
    if (c->r[5] != 0) {
        ARG(0) = 4;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x60000;
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = 0x80000;
        *W(c->r[16] + 100) = ARG(0);
        c->r[5] = 0xFFFFA000u;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 108) = c->r[5];
        if (ARG(0) != 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
        ARG(0) = c->r[16];
        c->r[5] = 3; c->r[31] = 0x089C4F5Cu; f_089C5B08(c);
        goto done;
    }
    c->r[6] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (uint32_t)S16(c->r[17] + 132);
    c->r[6] = (int32_t)c->r[6] < (int32_t)c->r[5];
    {
        int below = c->r[6] != 0;
        c->r[6] = ARG(0);
        if (!below) goto done;
    }
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    ARG(0) = 1;
    *H(c->r[16] + 20) = 0;
    if (c->r[6] != ARG(0)) goto next;
    c->r[5] = *B(c->r[17] + 4);
    if (c->r[5] != ARG(0)) goto next;
    ARG(0) = *B(c->r[17] + 5);
    if (ARG(0) != 0) goto next;
    ARG(0) = *B(c->r[17] + 6);
    c->r[5] = 8;
    {
        int other = ARG(0) != c->r[5];
        ARG(0) = 3;
        if (other) goto next;
    }
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 234) = 0;
    *B(c->r[16] + 123) = 0;
    ARG(0) = 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16]) = (uint8_t)ARG(0);
    c->r[5] += 8;
    ARG(0) = c->r[16]; c->r[31] = 0x089C4FDCu; f_089C5B08(c);
    goto done;
next:
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) = c->r[16];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = 2; c->r[31] = 0x089C4FFCu; f_089C5B08(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): the step (+4) on, timers and flags cleared, +255 5, the 0x08AAE4AC tables into +356/+128/
 * +200, 0x088D3E9C (0), 0x088D3D94 (0x08AAE05C, 5), 0x089C5BF4; placed 0x100 behind its parent's
 * (+88) facing with x 4 the other way, 0xD0 above it, y -8, and its look copied (+24, +12, +13,
 * +11, +1/+140/+171 set). */
SFA_FUNC(089C53E4, child_behind_parent) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    ARG(0) = *B(c->r[16] + 4);
    *H(c->r[16] + 112) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 112);
    *B(c->r[16] + 7) = 0;
    *H(c->r[16] + 114) = (uint16_t)ARG(0);
    ARG(0) = 5;
    *B(c->r[16] + 123) = 0;
    *B(c->r[16] + 255) = (uint8_t)ARG(0);
    *W(c->r[16] + 356) = 0x08AAE4ACu;
    *W(c->r[16] + 128) = 0x08AAF22Cu;
    *W(c->r[16] + 200) = 0x08AAEFA6u;
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0; c->r[31] = 0x089C5454u; f_088D3E9C(c);
    *B(c->r[16] + 78) = 0;
    *B(c->r[16] + 142) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0x08AADFA8u + 0xB4;
    c->r[6] = 5; c->r[31] = 0x089C5474u; f_088D3D94(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089C547Cu; f_089C5BF4(c);
    c->r[5] = *B(c->r[17] + 11);
    ARG(0) = (uint32_t)S16(c->r[17] + 18);
    if (c->r[5] == 0) {
        ARG(0) -= 0x100;
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        ARG(0) = 0x40000;
    } else {
        ARG(0) += 0x100;
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        ARG(0) = 0xFFFC0000u;
    }
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[17] + 22) + 0xD0;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = 0xFFF80000u;
    *W(c->r[16] + 100) = ARG(0);
    *W(c->r[16] + 108) = 0;
    ARG(0) = *H(c->r[17] + 24);
    c->r[5] = 1;
    *H(c->r[16] + 24) = (uint16_t)ARG(0);
    *B(c->r[16] + 140) = (uint8_t)c->r[5];
    ARG(0) = (uint32_t)S8(c->r[17] + 12);
    c->r[6] = 1;
    *B(c->r[16] + 12) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[17] + 13);
    *B(c->r[16] + 13) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[17] + 11);
    *B(c->r[16] + 1) = (uint8_t)c->r[6];
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *B(c->r[16] + 171) = (uint8_t)c->r[5];
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj, ref): until ref's +2 reaches +119 the step (+4) on; else by +5: 0 once +120 is reached on,
 * 1 moved with the 0x092E88A0 camera (both on x) and on once 0x089CF024 clears +78, 2 tracking;
 * the 0x0951FAB2/0x0951FAB6 target follows 0x092E88B2/B6 and the 0x0951F95A/0x0951FA8A pair takes
 * its x. */
SFA_FUNC(089CE6C8, camera_follow_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = *B(c->r[16] + 119);
    ARG(0) = (uint32_t)S16(c->r[5] + 2);
    c->r[5] = (uint32_t)((int32_t)((c->r[6] & 0xFF) << 16) >> 16);
    *W(c->r[29] + 20) = c->r[17];
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 0x0951F950u;
    if (c->r[5] == 0) {
        ARG(0) = *B(c->r[16] + 4) + 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        goto out_x;
    }
    c->r[5] = *B(c->r[16] + 5);
    if ((int32_t)c->r[5] > 0) {
        ARG(0) = (int32_t)c->r[5] < 2;
        int one = ARG(0) != 0;
        ARG(0) = (int32_t)c->r[5] < 3;
        if (one) {
            ARG(0) = *W(c->r[16] + 16);
            c->r[5] = *W(c->r[16] + 96);
            c->r[6] = 0x092F0000u;
            ARG(0) += c->r[5];
            *W(c->r[16] + 16) = ARG(0);
            c->r[6] = 0x092E88A0u;
            c->r[7] = *W(c->r[6] + 16);
            ARG(0) = c->r[16];
            c->r[5] = c->r[7] + c->r[5];
            *W(c->r[6] + 16) = c->r[5]; c->r[31] = 0x089CE7B4u; f_089CF024(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 78);
            if (ARG(0) == 0) {
                ARG(0) = *B(c->r[16] + 5) + 1;
                *B(c->r[16] + 5) = (uint8_t)ARG(0);
            }
            goto track;
        }
        if (ARG(0) != 0) goto track;
        ARG(0) = (uint32_t)S16(c->r[17] + 162);
        goto store;
    }
    if ((int32_t)c->r[5] < 0) { ARG(0) = (uint32_t)S16(c->r[17] + 162); goto store; }
    c->r[6] = *B(c->r[16] + 120);
    c->r[6] = (uint32_t)((int32_t)((c->r[6] & 0xFF) << 16) >> 16);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[6];
    if (ARG(0) == 0) {
        ARG(0) = c->r[5] + 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
track:
    ARG(0) = 0x092E88A0u;
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    ARG(0) = (uint32_t)S16(ARG(0) + 22);
    *H(c->r[17] + 162) = (uint16_t)c->r[5];
    *H(c->r[17] + 166) = (uint16_t)ARG(0);
out_x:
    ARG(0) = (uint32_t)S16(c->r[17] + 162);
store:
    *H(c->r[17] + 10) = (uint16_t)ARG(0);
    *H(c->r[17] + 314) = (uint16_t)ARG(0);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}
