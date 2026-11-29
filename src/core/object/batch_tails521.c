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
void f_08809FC8(Cpu *c); void f_0880A6CC(Cpu *c); void f_0880A7B0(Cpu *c); void f_0880B6CC(Cpu *c);
void f_08817834(Cpu *c); void f_08821330(Cpu *c); void f_08821B6C(Cpu *c); void f_08821F9C(Cpu *c);
void f_08822EAC(Cpu *c); void f_08823338(Cpu *c); void f_08824164(Cpu *c); void f_08826184(Cpu *c);
void f_088261A0(Cpu *c); void f_08837690(Cpu *c); void f_08839098(Cpu *c); void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c); void f_08861848(Cpu *c); void f_0886AC60(Cpu *c); void f_0886E17C(Cpu *c);
void f_0887C4CC(Cpu *c); void f_08887AFC(Cpu *c); void f_088CD2D8(Cpu *c); void f_088D5A74(Cpu *c);
void f_088E516C(Cpu *c); void f_08979D80(Cpu *c); void f_089E0DC4(Cpu *c); void f_089F3470(Cpu *c);

/* The 0894DD64 grab-flag set: 0x092E1233 gets the side's (+337) bit. */
static void side_flag_set(Cpu *c) {
    ARG(0) = (uint32_t)S8(c->r[16] + 337);
    c->r[6] = 0x092E1228u;
    c->r[7] = (uint32_t)S8(c->r[6] + 11);
    ARG(0) = c->r[5] << (ARG(0) & 31);
    ARG(0) = c->r[7] | ARG(0);
    *B(c->r[6] + 11) = (uint8_t)ARG(0);
}

/* (a, with the +92 target t): +16 by +96 (against +11); t from the +594 bits (the four sides);
 * with +123 and t standing, stepping 1/1, holdable and within reach the grab: +92 t, 0x0886AC60,
 * the lift (+96 0xC0000, +104 -0x8000, +100 +18, t's +22, +579/+73), 0x088616EC (2 +194 + 0x4D)
 * and 0x0886E17C; else the fall check by +100/+104 against +18 (0x08861848 unless the +238 bit),
 * step +7 by 2, t pushed one pixel (its +238 bit) and the 0x80000 / -0x10000 bounce,
 * 0x088616EC (0x52). */
SFA_FUNC(0894DD64, leap_grab_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 92);
    c->r[7] = *B(c->r[16] + 11);
    ARG(0) = *W(c->r[16] + 16);
    c->r[5] = *W(c->r[16] + 96);
    *W(c->r[29] + 24) = c->r[31];
    c->r[6] = (uint32_t)S8(c->r[16] + 594);
    ARG(0) = c->r[7] != 0 ? ARG(0) + c->r[5] : ARG(0) - c->r[5];
    *W(c->r[16] + 16) = ARG(0);
    {
        static const uint32_t sides[4] = { 0x092E3EA0u, 0x092E4338u, 0x092E47D0u, 0x092E4C68u };
        for (int i = 0; i < 4; i++) {
            ARG(0) = c->r[6] & (1u << i);
            int set = ARG(0) != 0;
            if (i < 3) ARG(0) = c->r[6] & (2u << i);
            if (set) { c->r[17] = sides[i]; break; }
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 123);
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    if ((int32_t)ARG(0) <= 0) goto fall;
    ARG(0) = (uint32_t)S8(c->r[17] + 702) | (uint32_t)S8(c->r[17] + 135);
    c->r[5] = (uint32_t)S8(c->r[17] + 135);
    if (ARG(0) != 0) goto fall_h;
    c->r[5] = *B(c->r[17] + 4);
    ARG(0) = 1;
    if (c->r[5] != ARG(0)) goto fall_h;
    c->r[5] = *B(c->r[17] + 5);
    if (c->r[5] != ARG(0)) goto fall_h;
    ARG(0) = *B(c->r[17] + 117);
    c->r[5] = 0xFF;
    if (ARG(0) == c->r[5]) goto fall_h;
    ARG(0) = (uint32_t)S16(c->r[17] + 132) + 0x20;
    c->r[5] = (uint32_t)S16(c->r[17] + 22);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) goto fall_h;
    *W(c->r[16] + 92) = c->r[17];
    ARG(0) = c->r[16]; c->r[31] = 0x0894DE64u; f_0886AC60(c);
    if (c->r[2] == 0) goto fall_h;
    ARG(0) = *B(c->r[16] + 7) + 1;
    c->r[5] = 0xC0000;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 0xFFFF8000u;
    *W(c->r[16] + 96) = c->r[5];
    *W(c->r[16] + 104) = ARG(0);
    *B(c->r[17] + 579) = 0;
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    *W(c->r[16] + 100) = ARG(0);
    *H(c->r[17] + 22) = (uint16_t)c->r[5];
    *B(c->r[17] + 73) = 0;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = ((c->r[5] << 1) + 0x4D) & 0xFFFF; c->r[31] = 0x0894DEB8u; f_088616EC(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0894DEC0u; f_0886E17C(c);
    goto out;
fall_h:
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
fall:
    ARG(0) = *W(c->r[16] + 100);
    c->r[6] = c->r[5] << 16;
    c->r[7] = *W(c->r[16] + 104);
    ARG(0) = c->r[6] - ARG(0) + c->r[7];
    c->r[6] = (c->r[7] << 1) < ARG(0);
    {
        int over = c->r[6] != 0;
        ARG(0) = *B(c->r[16] + 11);
        if (!over) {
            c->r[6] = (uint32_t)S8(c->r[16] + 238);
            c->r[7] = 1u << (ARG(0) & 31);
            c->r[6] &= c->r[7];
            if (c->r[6] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0894DF0Cu; f_08861848(c); goto out; }
        }
    }
    c->r[6] = *B(c->r[16] + 7) + 2;
    *B(c->r[16] + 7) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)S16(c->r[17] + 18);
    c->r[7] = c->r[5];
    if (ARG(0) == 0) {
        c->r[5] = 1;
        c->r[7] = (int32_t)c->r[6] < (int32_t)c->r[7];
    } else {
        c->r[5] = 0xFFFFFFFFu;
        c->r[7] = (int32_t)c->r[7] < (int32_t)c->r[6];
    }
    if (c->r[7] == 0) {
        c->r[7] = (uint32_t)S8(c->r[17] + 238);
        c->r[8] = 1;
        ARG(0) = c->r[7] & (c->r[8] << (ARG(0) & 31));
        if (ARG(0) != 0) {
            ARG(0) = c->r[6] + c->r[5];
            *H(c->r[17] + 18) = (uint16_t)ARG(0);
            *B(c->r[17] + 238) = 0;
        }
    }
    ARG(0) = 0x80000;
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = 0xFFFF0000u;
    *W(c->r[16] + 104) = ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0x52; c->r[31] = 0x0894DF8Cu; f_088616EC(c);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (a): by step +7: 0 the start (+82 60, +11 from +697 and toward the 0x08821330 target under
 * 192 away, 0x0886163C 0); 1 with the pause flags (0x092E124C/0x092E1244) 0x08861848, else on,
 * 0x08979D80 and 0x0886163C (0x27); 2 0x08861848; 3 on, +591 1, the 3-pixel walk (+96 by +11)
 * and 0x0886163C (0x40); 4 the +82 count (at 0 the side's 0x092E1233 bit), 0x08861848 and with
 * +77 on and turned (+11 flipped, +16 by +96); else the count, +16 by +96 and the walk stopped
 * past 0x280 of the target, 0x08861848. */
SFA_FUNC(0897243C, walk_turn_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1;
    if (ARG(0) == 0) {
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] = 0x3C;
        ARG(0) = (uint32_t)S8(c->r[16] + 697);
        *H(c->r[16] + 82) = 0x3C;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x08972478u; f_08821330(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        c->r[5] = (uint32_t)S16(c->r[2] + 18);
        ARG(0) = (int32_t)(ARG(0) - c->r[5]) < 192;
        int near_ = ARG(0) != 0;
        ARG(0) = 1;
        *B(c->r[16] + 11) = near_ ? 1 : 0;
        ARG(0) = c->r[16];
        c->r[5] = 0; c->r[31] = 0x089724A8u; f_0886163C(c);
        goto out;
    }
    c->r[6] = 2;
    if (ARG(0) == c->r[5]) {
        c->r[5] = 0x092E1228u;
        c->r[6] = (uint32_t)S8(c->r[5] + 36);
        if (c->r[6] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x089724D4u; f_08861848(c); goto out; }
        c->r[5] = (uint32_t)S8(c->r[5] + 28);
        ARG(0) += 1;
        if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x089724ECu; f_08861848(c); goto out; }
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x08972500u; f_08979D80(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x27; c->r[31] = 0x0897250Cu; f_0886163C(c);
        goto out;
    }
    {
        int other = ARG(0) != c->r[6];
        c->r[6] = 3;
        if (!other) { ARG(0) = c->r[16]; c->r[31] = 0x08972524u; f_08861848(c); goto out; }
    }
    {
        int other = ARG(0) != c->r[6];
        c->r[6] = ARG(0);
        if (!other) {
            ARG(0) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = *B(c->r[16] + 11);
            *B(c->r[16] + 591) = (uint8_t)c->r[5];
            ARG(0) = ARG(0) != 0 ? 0xFFFD0000u : 0x30000u;
            *W(c->r[16] + 96) = ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x40; c->r[31] = 0x08972568u; f_0886163C(c);
            goto out;
        }
    }
    c->r[7] = 4;
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    {
        int four = c->r[6] == c->r[7];
        int zero = ARG(0) == 0;
        ARG(0) -= 1;
        if (!zero) {
            c->r[6] = ARG(0) << 16;
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
            int left = ARG(0) != 0;
            c->r[6] = 0x092E0000u;
            if (!left) side_flag_set(c);
        }
        if (four) {
            ARG(0) = c->r[16]; c->r[31] = 0x089725B8u; f_08861848(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 77);
            if (ARG(0) == 0) goto out;
            ARG(0) = *B(c->r[16] + 7);
            c->r[5] = *B(c->r[16] + 11);
            ARG(0) += 1;
            c->r[6] = *W(c->r[16] + 16);
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[5] ^ 1;
            c->r[5] = *W(c->r[16] + 96);
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
            ARG(0) = c->r[6] + c->r[5];
            *W(c->r[16] + 16) = ARG(0);
            goto out;
        }
    }
    c->r[5] = *W(c->r[16] + 16);
    c->r[6] = *W(c->r[16] + 96);
    ARG(0) = c->r[16];
    c->r[5] += c->r[6];
    *W(c->r[16] + 16) = c->r[5]; c->r[31] = 0x0897263Cu; f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    c->r[5] = (uint32_t)S16(c->r[2] + 18);
    ARG(0) = (int32_t)(ARG(0) - c->r[5] + 0x100) < 896;
    if (ARG(0) == 0) *W(c->r[16] + 96) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x08972660u; f_08861848(c);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (a): the pad (as 08832DDC) to 0x09524A38; by the step +6: 0 0x08809FC8, on, 0x08821F9C, the
 * eight 0x08823338 rows, two 0x08822EAC (0x9A, 7) pieces (+10 0 and 1) and the 0x09524A28 menu
 * (0xFF, 0, 2, 0); 1 with a direction 0x08821B6C on the menu, else a confirm (0x39) to its row +
 * 2 or a cancel (0x2F) to 4; 2 0x08817834 (1, 0), 0x08821F9C and 3; 4 0x08821F9C and the page
 * cleared; always the two 0x0880A6CC lines (0x089FE2BC, 0x089FE2D4), 0x0880A7B0 (0, 0x98, 0xCA),
 * 0x08837690, 0x08887AFC and 0x0880B6CC. */
SFA_FUNC(088338C8, yes_no_menu_steps) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 53);
    c->r[7] = ARG(0) & 1;
    c->r[5] = 0x09520000u;
    c->r[6] = c->r[7] != 0 ? 0x08E75BA0u : 0x08E75BCCu;
    *W(c->r[29] + 36) = c->r[31];
    ARG(0) = 0x09524A38u;
    {
        uint32_t w[11];
        for (int i = 0; i < 11; i++) w[i] = *W(c->r[6] + 4 * i);
        for (int i = 0; i < 11; i++) *W(ARG(0) + 4 * i) = w[i];
        c->r[5] = w[9];
        c->r[7] = w[7];
        c->r[8] = w[8];
        c->r[9] = w[2];
    }
    c->r[6] = *H(c->r[16] + 6);
    c->r[5] = c->r[6] < 5u;
    if (c->r[5] == 0) { ARG(0) = 0x08A00000u; goto tail; }
    switch (c->r[6]) {
    case 0:
        c->r[1] = 4;
        c->r[31] = 0x08833990u; f_08809FC8(c);
        ARG(0) = *H(c->r[16] + 6) + 1;
        *H(c->r[16] + 6) = (uint16_t)ARG(0); c->r[31] = 0x088339A0u; f_08821F9C(c);
        {
            static const uint8_t rows[8][2] = { { 6, 0x10 }, { 6, 0x11 }, { 6, 0x12 }, { 6, 0x13 },
                                                { 6, 0x14 }, { 6, 0x19 }, { 0x18, 1 }, { 0x10, 6 } };
            for (int i = 0; i < 8; i++) {
                ARG(0) = rows[i][0];
                c->r[5] = rows[i][1]; c->r[31] = 0x088339ACu + 12 * i; f_08823338(c);
            }
        }
        ARG(0) = 0x9A;
        c->r[5] = 7; c->r[31] = 0x08833A0Cu; f_08822EAC(c);
        *B(c->r[2] + 10) = 0;
        ARG(0) = 0x9A;
        c->r[5] = 7; c->r[31] = 0x08833A1Cu; f_08822EAC(c);
        ARG(0) = 1;
        *B(c->r[2] + 10) = 1;
        ARG(0) = 0xFF;
        c->r[5] = 0x09520000u;
        c->r[6] = 0x09524A28u;
        *B(c->r[6]) = 0xFF;
        *B(c->r[6] + 3) = 0;
        ARG(0) = 2;
        *B(c->r[6] + 1) = 0;
        *B(c->r[6] + 2) = 2;
        break;
    case 1:
        c->r[1] = 2;
        c->r[5] = *W(ARG(0) + 4) & 0xF;
        {
            int none = c->r[5] == 0;
            c->r[5] = ARG(0);
            if (!none) {
                ARG(0) = 0x09524A28u; c->r[31] = 0x08833A64u; f_08821B6C(c);
                ARG(0) = 0x08A00000u;
                goto tail;
            }
        }
        ARG(0) = *W(ARG(0) + 12);
        c->r[5] = ARG(0) & 0x80;
        ARG(0) &= 0x100;
        if (c->r[5] != 0) {
            ARG(0) = 0;
            c->r[5] = 0x39;
            c->r[6] = 0xC0; c->r[31] = 0x08833A8Cu; f_0887C4CC(c);
            ARG(0) = *B(0x09524A29u) + 2;
            *H(c->r[16] + 6) = (uint16_t)ARG(0);
            break;
        }
        {
            int none = ARG(0) == 0;
            ARG(0) = 0x08A00000u;
            if (none) goto tail;
        }
        ARG(0) = 0;
        c->r[5] = 0x2F;
        c->r[6] = 0xC0; c->r[31] = 0x08833ABCu; f_0887C4CC(c);
        ARG(0) = 4;
        *H(c->r[16] + 6) = 4;
        break;
    case 2:
        c->r[1] = 3;
        ARG(0) = 1;
        c->r[5] = 0; c->r[31] = 0x08833AD4u; f_08817834(c);
        c->r[31] = 0x08833ADCu; f_08821F9C(c);
        ARG(0) = 3;
        *H(c->r[16] + 6) = 3;
        break;
    case 3:
        c->r[1] = 4;
        break;
    default:
        c->r[1] = 4;
        c->r[31] = 0x08833AF4u; f_08821F9C(c);
        *H(c->r[16] + 4) = 0;
        *H(c->r[16] + 6) = 0;
        break;
    }
    ARG(0) = 0x08A00000u;
tail:
    c->r[5] = 2;
    c->r[6] = 0x88;
    c->r[7] = 5;
    c->r[8] = 0xB;
    ARG(0) = 0x089FE2BCu; c->r[31] = 0x08833B18u; f_0880A6CC(c);
    ARG(0) = 0x089FE2D4u;
    c->r[5] = 1;
    c->r[6] = 0x68;
    c->r[7] = 0xCA;
    c->r[8] = 0xB; c->r[31] = 0x08833B34u; f_0880A6CC(c);
    ARG(0) = 0;
    c->r[5] = 0x98;
    c->r[6] = 0xCA; c->r[31] = 0x08833B44u; f_0880A7B0(c);
    c->r[31] = 0x08833B4Cu; f_08837690(c);
    c->r[31] = 0x08833B54u; f_08887AFC(c);
    c->r[31] = 0x08833B5Cu; f_0880B6CC(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* The 08839BE4 round end: +5 -1, +32 cleared, with the round the last (+8 - 1 = +2) +32 -1 and
 * +55 on. */
static void round_end_mark(Cpu *c, uint32_t rounds) {
    *B(c->r[16] + 5) = 0xFF;
    *B(c->r[16] + 32) = 0;
    c->r[8] = rounds - 1;
    c->r[9] = (uint32_t)S16(c->r[16] + 2);
    if (c->r[8] == c->r[9]) {
        c->r[8] = (uint32_t)S8(c->r[16] + 55);
        *B(c->r[16] + 32) = 0xFF;
        c->r[7] = c->r[8] + 1;
        *B(c->r[16] + 55) = (uint8_t)c->r[7];
    }
}

/* (a, b, x, y): the round's winner. x/y by b's +12 bit 0 into +112/+116 with 0x08826184's third z,
 * +50/+51 their +338. Single (+56 0): +83 -1 when x's +112 is 0x90, y's +407 -1 on the ground,
 * x's +374 wins on; at +8 the match end (+5, +32, the last-round mark) and with x on the ground
 * 0x08839098 (0x09517A78). Team (+56 1..3): +83 0, on +56 3 with +64 bit 0 z's +338 to +50;
 * 0x088261A0 decides: bit 0 clear y and z +407 -1, else also z's +374 on; at +8 the end and
 * 0x08839098 unless the 0x088261A0 bit 1 or by +56 3. */
SFA_FUNC(08839BE4, round_win_count) {
    c->r[29] -= 0x30;
    ARG(0) = (uint32_t)S8(c->r[5] + 12);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 32) = c->r[20];
    c->r[20] = 0x90;
    ARG(0) &= 0x1;
    c->r[16] = c->r[5];
    c->r[17] = c->r[6];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 36) = c->r[21];
    *W(c->r[29] + 40) = c->r[31];
    c->r[18] = c->r[7];
    if (ARG(0) == 0) {
        ARG(0) = c->r[17];
        c->r[17] = c->r[18];
        c->r[18] = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08839C34u; f_08826184(c);
    *W(c->r[16] + 112) = c->r[17];
    *W(c->r[16] + 116) = c->r[18];
    ARG(0) = (uint32_t)S8(c->r[17] + 338);
    c->r[19] = c->r[2];
    *B(c->r[16] + 50) = (uint8_t)ARG(0);
    c->r[5] = (uint32_t)S8(c->r[18] + 338);
    ARG(0) = (uint32_t)S16(c->r[16] + 56);
    *B(c->r[16] + 51) = (uint8_t)c->r[5];
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S16(c->r[17] + 112);
        int full = ARG(0) == c->r[20];
        ARG(0) = 0xFFFFFFFFu;
        *B(c->r[16] + 83) = full ? 0xFF : 0;
        ARG(0) = (uint32_t)S8(c->r[18] + 373);
        {
            int air = ARG(0) != 0;
            ARG(0) = 0xFFFFFFFFu;
            if (!air) *B(c->r[18] + 407) = 0xFF;
        }
        c->r[5] = (uint32_t)S8(c->r[17] + 374) + 1;
        ARG(0) = (uint32_t)S8(c->r[16] + 8);
        c->r[6] = c->r[5] << 24;
        *B(c->r[17] + 374) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[6] >> 24);
        {
            int more = c->r[5] != ARG(0);
            c->r[5] = 0xFFFFFFFFu;
            if (more) goto out;
        }
        *B(c->r[16] + 5) = 0xFF;
        c->r[6] = (uint32_t)S8(c->r[16] + 79);
        *B(c->r[16] + 32) = 0;
        if (c->r[6] == 0) {
            c->r[6] = (uint32_t)S16(c->r[16] + 2);
            ARG(0) -= 1;
            if (ARG(0) == c->r[6]) {
                ARG(0) = (uint32_t)S8(c->r[16] + 55);
                *B(c->r[16] + 32) = (uint8_t)c->r[5];
                ARG(0) += 1;
                *B(c->r[16] + 55) = (uint8_t)ARG(0);
            }
        }
        ARG(0) = (uint32_t)S8(c->r[17] + 373);
        {
            int air = ARG(0) != 0;
            ARG(0) = 0x09510000u;
            if (air) goto out;
        }
        ARG(0) = 0x09517A78u; c->r[31] = 0x08839CE8u; f_08839098(c);
        goto out;
    }
    c->r[5] = ARG(0);
    *B(c->r[16] + 83) = 0;
    c->r[21] = 3;
    ARG(0) = (uint32_t)S8(c->r[16] + 64);
    if (c->r[5] == c->r[21]) {
        ARG(0) &= 0x1;
        if (ARG(0) != 0) {
            ARG(0) = (uint32_t)S8(c->r[19] + 338);
            *B(c->r[16] + 50) = (uint8_t)ARG(0);
        }
    } else if (ARG(0) == c->r[21]) {
        ARG(0) = (uint32_t)S8(c->r[19] + 338);
        *B(c->r[16] + 50) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08839D34u; f_088261A0(c);
    ARG(0) = c->r[2];
    c->r[5] = ARG(0) & 0x1;
    c->r[6] = 0xFFFFFFFFu;
    if (c->r[5] == 0) {
        *B(c->r[18] + 407) = 0xFF;
        *B(c->r[19] + 407) = 0xFF;
        c->r[7] = (uint32_t)S16(c->r[17] + 112);
        if (c->r[7] == c->r[20]) *B(c->r[16] + 83) = 0xFF;
        c->r[6] = (uint32_t)S8(c->r[17] + 374) + 1;
        *B(c->r[17] + 374) = (uint8_t)c->r[6];
    } else {
        c->r[6] = (uint32_t)S16(c->r[17] + 112);
        if (c->r[6] == c->r[20]) {
            c->r[6] = (uint32_t)S16(c->r[19] + 112);
            int full = c->r[6] == c->r[20];
            c->r[6] = 0xFFFFFFFFu;
            if (full) *B(c->r[16] + 83) = 0xFF;
        }
        c->r[6] = (uint32_t)S8(c->r[17] + 374) + 1;
        *B(c->r[17] + 374) = (uint8_t)c->r[6];
        c->r[6] = (uint32_t)S8(c->r[19] + 374) + 1;
        *B(c->r[19] + 374) = (uint8_t)c->r[6];
    }
    c->r[17] = (uint32_t)S8(c->r[17] + 374);
    c->r[6] = (uint32_t)S8(c->r[16] + 8);
    {
        int more = c->r[6] != c->r[17];
        c->r[7] = 0xFFFFFFFFu;
        if (more) goto out;
    }
    round_end_mark(c, c->r[6]);
    c->r[6] = (uint32_t)S16(c->r[16] + 56);
    {
        int skip = c->r[5] == 0 ? c->r[6] == c->r[21] : c->r[6] != c->r[21];
        ARG(0) &= 0x2;
        if (skip) goto out;
    }
    {
        int set = ARG(0) != 0;
        ARG(0) = 0x09510000u;
        if (set) goto out;
    }
    ARG(0) = 0x09517A78u; c->r[31] = c->r[5] == 0 ? 0x08839DFCu : 0x08839E1Cu; f_08839098(c);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[20] = *W(c->r[29] + 32);
    c->r[21] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* A 0x354-byte record copy as the 088CCC6C loop does it (a1 the target, a2 the source), with
 * its registers at the end. */
static void record_copy_354(Cpu *c) {
    for (uint32_t k = 0; k < 0x354; k += 4) *W(c->r[5] + k) = *W(c->r[6] + k);
    c->r[9] = 0x350;
    c->r[10] = 0;
    c->r[3] = c->r[5] + 0x350;
    c->r[11] = c->r[6] + 0x350;
    c->r[2] = *W(c->r[11]);
}

/* (a): the record list page: the 0x08A00084 / 0x08A00094 title (by 0x08A05898), the cursor +9
 * by both pads' 0x088CD2D8 (6 or 5 rows), the three records from +9 (the 0x08A3C650 rows of
 * 0x09517E38, or 0x08A3C665 of 0x0951A980) copied to 0x09524AF0; a confirm with 0x09524E44 set
 * (0x39) +1 on, a cancel (0x2F) 0x08E75914 and +1 cleared. */
SFA_FUNC(088CCC6C, record_list_page) {
    c->r[29] -= 0x40;
    *W(c->r[29] + 36) = c->r[17];
    *W(c->r[29] + 40) = c->r[18];
    c->r[17] = 0x08A00000u;
    *W(c->r[29] + 48) = c->r[20];
    c->r[5] = *W(c->r[17] + 22680);
    c->r[18] = 0x08E75BA0u;
    *W(c->r[29] + 44) = c->r[19];
    c->r[19] = c->r[18] + 0x2C;
    c->r[20] = 0x09524AF0u;
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 52) = c->r[31];
    c->r[16] = ARG(0);
    {
        int alt = c->r[5] != 0;
        uint32_t rows = alt ? 5 : 6;
        uint32_t base = alt ? 0x088CCD10u : 0x088CCCC8u;
        ARG(0) = alt ? 0x08A00094u : 0x08A00084u;
        c->r[5] = 2;
        c->r[6] = alt ? 0x60 : 0x48;
        c->r[7] = 5;
        c->r[8] = 0xB; c->r[31] = base; f_0880A6CC(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 9);
        ARG(0) = c->r[18];
        c->r[6] = rows; c->r[31] = base + 0x10; f_088CD2D8(c);
        *B(c->r[16] + 9) = (uint8_t)c->r[2];
        c->r[5] = (uint32_t)S8(c->r[16] + 9);
        ARG(0) = c->r[19];
        c->r[6] = rows; c->r[31] = base + 0x24; f_088CD2D8(c);
        *B(c->r[16] + 9) = (uint8_t)c->r[2];
    }
    c->r[7] = 0x08A3C650u;
    c->r[8] = 0x09517E38u;
    c->r[12] = 0x08A3C665u;
    c->r[13] = 0x0951A980u;
    ARG(0) = 0;
    c->r[5] = c->r[20];
    for (;;) {
        c->r[6] = (uint32_t)S8(c->r[16] + 9);
        c->r[9] = *W(c->r[17] + 22680);
        c->r[10] = c->r[6] + c->r[6];
        c->r[6] = c->r[6] + c->r[10] + ARG(0);
        int alt = c->r[9] != 0;
        c->r[6] = (uint32_t)S8(c->r[6] + (alt ? c->r[12] : c->r[7]));
        c->r[9] = 0x354;
        {
            int64_t m = (int64_t)(int32_t)c->r[6] * (int32_t)c->r[9];
            c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
        }
        c->r[6] = c->lo + (alt ? c->r[13] : c->r[8]);
        record_copy_354(c);
        ARG(0) += 1;
        c->r[6] = (int32_t)ARG(0) < 3;
        c->r[5] += 0x354;
        if (c->r[6] == 0) break;
    }
    ARG(0) = *W(c->r[18] + 12);
    c->r[18] = *W(c->r[18] + 56);
    c->r[18] = ARG(0) | c->r[18];
    ARG(0) = c->r[18] & 0x80;
    {
        int confirm = ARG(0) != 0;
        ARG(0) = c->r[18] & 0x100;
        if (confirm) {
            ARG(0) = (uint32_t)S8(c->r[20] + 852);
            int empty = ARG(0) == 0;
            ARG(0) = 0;
            if (empty) goto out;
            c->r[5] = 0x39;
            c->r[6] = 0xC0; c->r[31] = 0x088CCE68u; f_0887C4CC(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 1) + 1;
            *B(c->r[16] + 1) = (uint8_t)ARG(0);
            goto out;
        }
    }
    {
        int none = ARG(0) == 0;
        ARG(0) = 0;
        if (none) goto out;
    }
    c->r[5] = 0x2F;
    c->r[6] = 0xC0; c->r[31] = 0x088CCE8Cu; f_0887C4CC(c);
    ARG(0) = 0x08E75910u;
    *H(ARG(0) + 4) = 0;
    *B(c->r[16] + 1) = 0;
out:
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[19] = *W(c->r[29] + 44);
    c->r[20] = *W(c->r[29] + 48);
    c->r[31] = *W(c->r[29] + 52);
    c->r[29] += 0x40;
}

/* One 088D5ACC table byte: the 0x09523438 colour table at 208 side + 60 row (the record's +22)
 * + off, s (the side pointer) in a0. */
static void colour_table_byte(Cpu *c, uint32_t off) {
    ARG(0) = *W(c->r[5] + 16);
    c->r[6] = (uint32_t)S8(c->r[19] + 22);
    c->r[7] = (uint32_t)S8(ARG(0) + 337);
    c->r[8] = c->r[6] << 6;
    c->r[9] = c->r[7] + c->r[7];
    c->r[10] = c->r[7] << 8;
    c->r[7] = (c->r[7] + c->r[9]) << 4;
    c->r[6] <<= 2;
    c->r[7] = c->r[10] - c->r[7];
    c->r[6] = c->r[8] - c->r[6];
    c->r[6] = c->r[7] + c->r[6] + c->r[17];
    c->r[6] = (uint32_t)S8(c->r[6] + off);
}

/* (): for both sides the record 0x088E516C (n) gives: the 0x354-byte 0x09358528 slot cleared
 * (0x089F3470), the side's +2 n and with a colour row (+22) its +338/+386/+376/+449 from the
 * 0x09523438 table, +438/+439, and 0x089E0DC4 (slot, the table's row at +0x1C, 0x3C); without
 * one +338/+386/+438/+376/+439 from the record; then 0x08824164 and 0x088D5A74 for both. */
SFA_FUNC(088D5ACC, sides_from_records) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = 0x092E3EA0u;
    ARG(0) = 0x092E4338u;
    *W(c->r[29] + 20) = ARG(0);
    *W(c->r[29] + 28) = c->r[17];
    ARG(0) = 0x09360000u;
    c->r[17] = 0x09523438u;
    *W(c->r[29] + 32) = c->r[18];
    *W(c->r[29] + 24) = c->r[16];
    *W(c->r[29] + 40) = c->r[20];
    c->r[20] = 0;
    c->r[18] = 0x09358528u;
    c->r[16] = c->r[17] + 0x1C;
    *W(c->r[29] + 36) = c->r[19];
    *W(c->r[29] + 44) = c->r[31];
    do {
        ARG(0) = c->r[20]; c->r[31] = 0x088D5B24u; f_088E516C(c);
        ARG(0) = 0x354;
        {
            int64_t m = (int64_t)(int32_t)c->r[20] * (int32_t)ARG(0);
            c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
        }
        c->r[19] = c->r[2];
        c->r[5] = 0;
        c->r[6] = 0x354;
        ARG(0) = c->lo + c->r[18]; c->r[31] = 0x088D5B44u; f_089F3470(c);
        c->r[5] = c->r[29] + (c->r[20] << 2);
        c->r[6] = (uint32_t)S8(c->r[19] + 22);
        ARG(0) = *W(c->r[5] + 16);
        *B(ARG(0) + 2) = (uint8_t)c->r[20];
        if ((int32_t)c->r[6] >= 0) {
            colour_table_byte(c, 29);
            *B(ARG(0) + 338) = (uint8_t)c->r[6];
            colour_table_byte(c, 30);
            *B(ARG(0) + 386) = (uint8_t)c->r[6];
            colour_table_byte(c, 31);
            c->r[7] = *W(c->r[5] + 16);
            *B(ARG(0) + 376) = (uint8_t)c->r[6];
            *B(c->r[7] + 449) = (uint8_t)c->r[6];
            ARG(0) = *B(c->r[19]);
            c->r[6] = *W(c->r[5] + 16);
            *B(c->r[6] + 438) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)S8(c->r[19] + 11);
            c->r[6] = *W(c->r[5] + 16);
            c->r[7] = 0x354;
            *B(c->r[6] + 439) = (uint8_t)ARG(0);
            ARG(0) = *W(c->r[5] + 16);
            ARG(0) = (uint32_t)S8(ARG(0) + 337);
            c->r[5] = (uint32_t)S8(c->r[19] + 22);
            {
                int64_t m = (int64_t)(int32_t)ARG(0) * (int32_t)c->r[7];
                c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
            }
            c->r[6] = ARG(0) + ARG(0);
            c->r[7] = ARG(0) << 8;
            ARG(0) += c->r[6];
            c->r[6] = ARG(0) << 4;
            c->r[6] = c->r[7] - c->r[6];
            c->r[7] = c->r[5] << 6;
            c->r[5] <<= 2;
            c->r[5] = c->r[7] - c->r[5];
            ARG(0) = c->lo;
            c->r[5] = c->r[6] + c->r[5];
            ARG(0) += c->r[18];
            c->r[5] += c->r[16];
            c->r[6] = 0x3C; c->r[31] = 0x088D5C7Cu; f_089E0DC4(c);
        } else {
            ARG(0) = *B(c->r[19] + 2);
            c->r[6] = *W(c->r[5] + 16);
            *B(c->r[6] + 338) = (uint8_t)ARG(0);
            ARG(0) = *B(c->r[19] + 5);
            c->r[6] = *W(c->r[5] + 16);
            *B(c->r[6] + 386) = (uint8_t)ARG(0);
            ARG(0) = *B(c->r[19]);
            c->r[6] = *W(c->r[5] + 16);
            *B(c->r[6] + 438) = (uint8_t)ARG(0);
            ARG(0) = *B(c->r[19] + 8);
            c->r[6] = *W(c->r[5] + 16);
            *B(c->r[6] + 376) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)S8(c->r[19] + 11);
            c->r[5] = *W(c->r[5] + 16);
            *B(c->r[5] + 439) = (uint8_t)ARG(0);
        }
        ARG(0) = c->r[20] + 1;
        c->r[20] = (uint32_t)(int32_t)(int8_t)ARG(0);
        ARG(0) = (int32_t)c->r[20] < 2;
    } while (ARG(0) != 0);
    ARG(0) = *W(c->r[29] + 16);
    c->r[5] = *W(c->r[29] + 20); c->r[31] = 0x088D5CE8u; f_08824164(c);
    ARG(0) = *W(c->r[29] + 16); c->r[31] = 0x088D5CF0u; f_088D5A74(c);
    ARG(0) = *W(c->r[29] + 20); c->r[31] = 0x088D5CF8u; f_088D5A74(c);
    c->r[16] = *W(c->r[29] + 24);
    c->r[17] = *W(c->r[29] + 28);
    c->r[18] = *W(c->r[29] + 32);
    c->r[19] = *W(c->r[29] + 36);
    c->r[20] = *W(c->r[29] + 40);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}
