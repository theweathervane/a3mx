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
void f_08805FF8(Cpu *c); void f_08806028(Cpu *c); void f_088061A0(Cpu *c); void f_088061D0(Cpu *c);
void f_08809FC8(Cpu *c); void f_0880A39C(Cpu *c); void f_0880AEA8(Cpu *c); void f_08812DDC(Cpu *c);
void f_088214E8(Cpu *c); void f_088219B0(Cpu *c); void f_08821F9C(Cpu *c); void f_08822D2C(Cpu *c);
void f_08823304(Cpu *c); void f_088325DC(Cpu *c); void f_088370D8(Cpu *c); void f_0884095C(Cpu *c);
void f_08852F40(Cpu *c); void f_08861674(Cpu *c); void f_088616EC(Cpu *c); void f_08861848(Cpu *c);
void f_08861A14(Cpu *c); void f_08862004(Cpu *c); void f_08863114(Cpu *c); void f_0886AD10(Cpu *c);
void f_0886AE04(Cpu *c); void f_0886B144(Cpu *c); void f_0886B68C(Cpu *c); void f_0886B880(Cpu *c);
void f_0886B954(Cpu *c); void f_0886CA2C(Cpu *c); void f_0886D468(Cpu *c); void f_0886DDCC(Cpu *c);
void f_0886DFC4(Cpu *c); void f_0886E3CC(Cpu *c); void f_0887C408(Cpu *c); void f_0887C614(Cpu *c);
void f_0887CD7C(Cpu *c); void f_0887D144(Cpu *c); void f_0887FD2C(Cpu *c); void f_0888CD8C(Cpu *c);
void f_088C08D4(Cpu *c); void f_088C2928(Cpu *c); void f_0891A804(Cpu *c); void f_0891B994(Cpu *c);
void f_0891DD70(Cpu *c); void f_0893C490(Cpu *c); void f_089455BC(Cpu *c); void f_089524C4(Cpu *c);
void f_0896A34C(Cpu *c); void f_0896A3A8(Cpu *c); void f_08987004(Cpu *c); void f_089870B0(Cpu *c);
void f_089870D8(Cpu *c); void f_089AB8F4(Cpu *c);

/* (obj): 0x08805FF8 with the +116 and +96 owners' entries; +28 less 1/15 (0x3D888889); then until
 * 0x08806028 is set, 0x088061A0 and the 0x08AD929C/0x08AD92A0 pair each moved on by +28 for
 * 0x088061D0. */
SFA_FUNC(08805CC0, scroll_pair_loop) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 116);
    c->r[5] = *W(c->r[16] + 96);
    ARG(0) = *W(ARG(0) + 92);
    c->r[5] = *W(c->r[5] + 92);
    ARG(0) = *W(ARG(0) + 4);
    c->r[5] = *W(c->r[5] + 4);
    ARG(0) = *W(ARG(0) + 4);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[20];
    *W(c->r[29] + 36) = c->r[31];
    c->r[5] = *W(c->r[5] + 4); c->r[31] = 0x08805D04u; f_08805FF8(c);
    ARG(0) = 0x3D888889u;
    c->f[12] = *W(c->r[16] + 28);
    c->f[13] = ARG(0);
    FSET(c, 12, FS(c, 12) - FS(c, 13));
    c->r[20] = 0x08AE0000u;
    c->r[18] = 0x08AE0000u;
    c->r[19] = 0x08AD929Cu;
    c->r[17] = 0x08AD92A0u;
    *W(c->r[16] + 28) = c->f[12];
    for (;;) {
        c->r[31] = 0x08805D34u; f_08806028(c);
        ARG(0) = c->r[19];
        if (c->r[2] != 0) break;
        c->r[5] = c->r[17]; c->r[31] = 0x08805D44u; f_088061A0(c);
        c->f[12] = *W(c->r[16] + 28);
        c->f[13] = *W(c->r[20] - 28004);
        c->f[14] = *W(c->r[18] - 28000);
        FSET(c, 12, FS(c, 13) + FS(c, 12));
        ARG(0) = c->r[19];
        c->r[5] = c->r[17];
        *W(c->r[20] - 28004) = c->f[12];
        c->f[12] = *W(c->r[16] + 28);
        FSET(c, 12, FS(c, 14) + FS(c, 12));
        *W(c->r[18] - 28000) = c->f[12];
        c->r[31] = 0x08805D70u; f_088061D0(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[20] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (a, b): 0x08823304, 0x0880A39C; with b's +79 set 0x0888CD8C (0x08A0F16C entry), 0x08812DDC (0x12),
 * a's +2 count on (+4 cleared), b's +105 from 0x08A058E1, a's +56 set and the flags cleared, then
 * 0x08821F9C; else 0x08809FC8 and 0x088325DC (a, b). */
SFA_FUNC(0882C614, round_start_or_c5dc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = c->r[5];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = ARG(0); c->r[31] = 0x0882C630u; f_08823304(c);
    c->r[31] = 0x0882C638u; f_0880A39C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 79);
    c->r[5] = 0x08A10000u;
    if (ARG(0) != 0) {
        c->r[5] = 0x08A0F16Cu;
        ARG(0) += c->r[5];
        ARG(0) = (uint32_t)S8(ARG(0)); c->r[31] = 0x0882C654u; f_0888CD8C(c);
        ARG(0) = 0x12; c->r[31] = 0x0882C65Cu; f_08812DDC(c);
        ARG(0) = *H(c->r[17] + 2);
        *H(c->r[17] + 4) = 0;
        ARG(0) += 1;
        *H(c->r[17] + 2) = (uint16_t)ARG(0);
        ARG(0) = 0x08A058A0u;
        ARG(0) = (uint32_t)S8(ARG(0) + 65);
        c->r[5] = 1;
        *B(c->r[16] + 105) = (uint8_t)ARG(0);
        *B(c->r[17] + 56) = (uint8_t)c->r[5];
        *B(c->r[16] + 59) = 0;
        *B(c->r[16] + 45) = 0;
        *B(c->r[16] + 36) = 0;
        *B(c->r[17] + 125) = 0;
        *B(c->r[16] + 15) = 0;
        *B(0x092E4C68u + 1) = 0;
        *B(0x092E47D0u + 1) = 0;
        *B(0x092E4338u + 1) = 0;
        ARG(0) = 0x092E3EA0u;
        *B(ARG(0) + 1) = 0;
        c->r[31] = 0x0882C6CCu; f_08821F9C(c);
    } else {
        c->r[31] = 0x0882C6DCu; f_08809FC8(c);
        ARG(0) = c->r[17];
        c->r[5] = c->r[16]; c->r[31] = 0x0882C6E8u; f_088325DC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): set up by its kind (+3): +148 3, +86 0x1D, +84 (kind - 5) * 2 + 7, +18 0xC0, +22 0x30 (0xD8
 * for kind 5); +160 by the 0x08E75910 count (below 4: 0 or 0x10 for kind 6; else 0xE0 or 0xF0 with
 * +5 and the count's +8 set and 0x0884095C); then +82 14 and +9 set. */
SFA_FUNC(08840624, kind_setup_160) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[7] = *B(c->r[16] + 3);
    ARG(0) = 3;
    c->r[6] = c->r[7] - 5;
    *W(c->r[16] + 148) = ARG(0);
    c->r[5] = 0x1D;
    ARG(0) = c->r[6] << 1;
    *H(c->r[16] + 86) = (uint16_t)c->r[5];
    ARG(0) += 7;
    c->r[5] = 0xC0;
    *H(c->r[16] + 84) = (uint16_t)ARG(0);
    *H(c->r[16] + 18) = (uint16_t)c->r[5];
    *W(c->r[29] + 20) = c->r[17];
    c->r[6] = 0x30;
    c->r[8] = 5;
    ARG(0) = 6;
    c->r[5] = 0x08E75910u;
    c->r[17] = 1;
    *W(c->r[29] + 24) = c->r[31];
    if (c->r[7] == c->r[8]) c->r[6] = 0xD8;
    *H(c->r[16] + 22) = (uint16_t)c->r[6];
    c->r[6] = *H(c->r[5] + 6);
    c->r[6] = (int32_t)c->r[6] < 4;
    if (c->r[6] != 0) {
        int other = c->r[7] != ARG(0);
        ARG(0) = 0x10;
        *B(c->r[16] + 160) = other ? (uint8_t)ARG(0) : 0;
    } else {
        int other = c->r[7] != ARG(0);
        ARG(0) = 0xF0;
        if (!other) ARG(0) = 0xE0;
        *B(c->r[16] + 160) = (uint8_t)ARG(0);
        *B(c->r[16] + 5) = (uint8_t)c->r[17];
        *H(c->r[5] + 8) = (uint16_t)c->r[17];
        ARG(0) = c->r[16]; c->r[31] = 0x088406D8u; f_0884095C(c);
    }
    ARG(0) = 0xE;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    *B(c->r[16] + 9) = (uint8_t)c->r[17];
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): unless the round is stopped or paused: the +82 wait, at its end the nearer side's (the lower
 * of 0x092E4338/0x092E3EA0 +18) position picks the step (+5): 4 for state 1 or when 0x092E88A0 +18
 * + 0xB0 is not below it, else 3 with +114 from it; then 0x08852F40 and 0x088219B0; always
 * 0x088214E8 (0x180). */
SFA_FUNC(088531F0, wait_pick_side_step) {
    c->r[29] -= 0x20;
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[5] + 37);
    c->r[5] = (uint32_t)S8(c->r[5] + 52);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] | c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    int stopped = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!stopped) {
        ARG(0) = (uint32_t)S16(c->r[16] + 82);
        int wait = ARG(0) != 0;
        ARG(0) -= 1;
        if (wait) *H(c->r[16] + 82) = (uint16_t)ARG(0);
        else {
            c->r[5] = 0x092E4338u;
            c->r[6] = (uint32_t)S16(c->r[5] + 18);
            ARG(0) = 0x092E3EA0u;
            c->r[7] = (uint32_t)S16(ARG(0) + 18);
            c->r[6] = (int32_t)c->r[6] < (int32_t)c->r[7];
            if (c->r[6] != 0) ARG(0) = c->r[5];
            c->r[5] = *B(c->r[16] + 7);
            c->r[6] = 1;
            int first = c->r[5] == c->r[6];
            c->r[5] = 0x092F0000u;
            int four = first;
            if (!first) {
                c->r[5] = 0x092E88A0u;
                c->r[5] = (uint32_t)S16(c->r[5] + 18);
                c->r[6] = (uint32_t)S16(ARG(0) + 18);
                c->r[5] += 0xB0;
                c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
                four = c->r[5] != 0;
                if (!four) c->r[5] = 3;
            }
            if (four) {
                ARG(0) = 4;
                *B(c->r[16] + 5) = (uint8_t)ARG(0);
            } else {
                *B(c->r[16] + 5) = (uint8_t)c->r[5];
                ARG(0) = (uint32_t)S16(ARG(0) + 18);
                *H(c->r[16] + 114) = (uint16_t)ARG(0);
            }
        }
        ARG(0) = c->r[16]; c->r[31] = 0x088532A8u; f_08852F40(c);
        ARG(0) = c->r[16]; c->r[31] = 0x088532B0u; f_088219B0(c);
        ARG(0) = c->r[16];
    }
    c->r[5] = 0x180; c->r[31] = 0x088532BCu; f_088214E8(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* The 088C07B4/088C1BD0 setup: the step (+4) on, flags cleared, +12 -1, +24 7, +18 0xC8 and +13 5
 * (0x10 and 1 from kind 9), +22 from the table by kind, fn, +86 0x12, +148 3, +164 0 and 0x0880AEA8
 * (0, 0x092D9E48 word, 0, 0, 0x10). */
static void kind_tab_setup(Cpu *c, uint32_t tab, void (*fn)(Cpu *), uint32_t ra1, uint32_t ra2) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *H(c->r[16] + 38) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *B(c->r[16] + 15) = 0;
    *B(c->r[16] + 14) = 0;
    ARG(0) = 0xFFFFFFFFu;
    *B(c->r[16] + 9) = 0;
    c->r[5] = 7;
    *B(c->r[16] + 12) = (uint8_t)ARG(0);
    *H(c->r[16] + 24) = (uint16_t)c->r[5];
    ARG(0) = 0xC8;
    *B(c->r[16] + 11) = 0;
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    c->r[5] = 5;
    ARG(0) = *B(c->r[16] + 3);
    *B(c->r[16] + 13) = (uint8_t)c->r[5];
    c->r[5] = (int32_t)ARG(0) < 9;
    *W(c->r[29] + 36) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = 0x10;
        c->r[6] = 1;
        *H(c->r[16] + 18) = (uint16_t)c->r[5];
        *B(c->r[16] + 13) = (uint8_t)c->r[6];
    }
    ARG(0) += ARG(0);
    c->r[5] = tab;
    ARG(0) += c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) - 10);
    ARG(0) = c->r[16];
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    c->r[31] = ra1; fn(c);
    ARG(0) = 0x12;
    c->r[5] = 3;
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    *W(c->r[16] + 148) = c->r[5];
    *W(c->r[16] + 164) = 0;
    ARG(0) = 0x092D9E00u;
    c->r[5] = *W(ARG(0) + 72);
    ARG(0) = 0;
    c->r[6] = 0;
    c->r[7] = 0;
    c->r[8] = 0x10; c->r[31] = ra2; f_0880AEA8(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

SFA_FUNC(088C07B4, kind_tab_setup_a) { kind_tab_setup(c, 0x08A3B450u, f_088C08D4, 0x088C0844u, 0x088C0878u); }
SFA_FUNC(088C1BD0, kind_tab_setup_b) { kind_tab_setup(c, 0x08A3B842u, f_088C2928, 0x088C1C60u, 0x088C1C94u); }

/* The 0891A700/0891AB14 air step: 0x0891B994, 0x0891DD70; rising (+100 below 0) the state (+7) set,
 * x speeds stopped and move 0xB; else with +100 set and the owner's +73 set, by +830's +9 0x0886AD10
 * or (with +296's byte set) 0x0886AE04 (mv) choosing 0x0891A804; otherwise 0x08861848. */
static void air_step_a804(Cpu *c, uint32_t st, uint32_t mv, uint32_t base) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = base + 0x14; f_0891B994(c);
    ARG(0) = c->r[16]; c->r[31] = base + 0x1C; f_0891DD70(c);
    ARG(0) = *W(c->r[16] + 100);
    c->r[6] = ARG(0);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = st;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 96) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0xB; c->r[31] = base + 0x44; f_088616EC(c);
        goto done;
    }
    ARG(0) = *W(c->r[16] + 92);
    if (c->r[6] != 0) {
        ARG(0) = (uint32_t)S8(ARG(0) + 73);
        int up = ARG(0) != 0;
        ARG(0) = c->r[16] + 0x334;
        if (up) {
            ARG(0) = *B(ARG(0) + 9);
            int a = ARG(0) == 0;
            ARG(0) = c->r[16];
            if (a) {
                c->r[5] = mv; c->r[31] = base + 0xD4; f_0886AD10(c);
                ARG(0) = c->r[16];
                if (c->r[2] != 0) { c->r[31] = base + 0xE4; f_0891A804(c); }
                else { c->r[31] = base + 0xF4; f_08861848(c); }
                goto done;
            }
            ARG(0) = *W(c->r[16] + 296);
            ARG(0) = *B(ARG(0));
            int b = ARG(0) != 0;
            ARG(0) = c->r[16];
            if (b) {
                c->r[5] = mv; c->r[31] = base + 0xA4; f_0886AE04(c);
                ARG(0) = c->r[16];
                if (c->r[2] != 0) { c->r[31] = base + 0xB4; f_0891A804(c); }
                else { c->r[31] = base + 0xC4; f_08861848(c); }
                goto done;
            }
            c->r[31] = base + 0x94; f_08861848(c);
            goto done;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = base + 0x68; f_08861848(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(0891A700, air_step_a804_7) { air_step_a804(c, 7, 0x3C, 0x0891A700u); }
SFA_FUNC(0891AB14, air_step_a804_9) { air_step_a804(c, 9, 0x3D, 0x0891AB14u); }

/* (obj): with +77 set it is cleared, 0x0886E3CC (9, 4) for itself and its owner, and 0x0886B68C
 * (0x84 the first time, +824 on, else 0x85): set gives state 5 and move 1; then 0x0886B880 and with
 * +824 set state 5 and move 1 when the owner's +698 is clear or 0x0886B954 is set; else 0x08861848. */
SFA_FUNC(089283BC, hit_count_m1) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 9; c->r[6] = 4; c->r[31] = 0x089283F0u; f_0886E3CC(c);
        ARG(0) = c->r[17];
        c->r[5] = 9; c->r[6] = 4; c->r[31] = 0x08928400u; f_0886E3CC(c);
        ARG(0) = *W(c->r[16] + 824);
        int again = ARG(0) != 0;
        ARG(0) += 1;
        if (!again) {
            *W(c->r[16] + 824) = ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x84; c->r[31] = 0x0892841Cu; f_0886B68C(c);
        } else {
            ARG(0) = c->r[16];
            c->r[5] = 0x85; c->r[31] = 0x08928438u; f_0886B68C(c);
        }
        int set = c->r[2] != 0;
        ARG(0) = 5;
        if (set) goto step;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08928448u; f_0886B880(c);
    ARG(0) = *W(c->r[16] + 824);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0892845Cu; f_08861848(c); goto done; }
    ARG(0) = (uint32_t)S8(c->r[17] + 698);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08928490u; f_0886B954(c);
        int set = c->r[2] != 0;
        ARG(0) = 5;
        if (!set) { ARG(0) = c->r[16]; c->r[31] = 0x089284A0u; f_08861848(c); goto done; }
    }
    ARG(0) = 5;
step:
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 1; c->r[31] = 0x08928480u; f_088616EC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): facing from +697, +235 set, 0x08863114; with +373 clear and +386 not -1 the state (+7)
 * on, +955 cleared, 0x0886CA2C (+194) and 0x08861674 (+194 + 6, or with +290 bit 0 the state on
 * again, +955 -1 and +194 + 0x1E); otherwise 0x0893C490. */
SFA_FUNC(0893C3B0, pick_c490) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    c->r[5] = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *B(c->r[16] + 235) = (uint8_t)c->r[5];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0893C3E0u; f_08863114(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    int other = ARG(0) != 0;
    if (!other) {
        ARG(0) = (uint32_t)S8(c->r[16] + 386);
        c->r[18] = 0xFFFFFFFFu;
        other = ARG(0) == c->r[18];
    }
    if (other) { ARG(0) = c->r[16]; c->r[31] = 0x0893C478u; f_0893C490(c); }
    else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[17] = c->r[16] + 0x3B8;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[17] + 3) = 0;
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16]; c->r[31] = 0x0893C41Cu; f_0886CA2C(c);
        ARG(0) = *H(c->r[16] + 290) & 1;
        if (ARG(0) != 0) {
            ARG(0) = *B(c->r[16] + 7) + 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *B(c->r[17] + 3) = (uint8_t)c->r[18];
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            ARG(0) = c->r[16];
            c->r[5] = (c->r[5] + 0x1E) & 0xFFFF; c->r[31] = 0x0893C468u; f_08861674(c);
        } else {
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            ARG(0) = c->r[16];
            c->r[5] = (c->r[5] + 6) & 0xFFFF; c->r[31] = 0x0893C440u; f_08861674(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): with +75 negative, airborne and 0x089455BC: rising (+100 below 0) state 4, x speeds
 * stopped and move 0x1A; else on 0x0886AE04 (0x5C) 0x0887CD7C, 0x0887C408 (+337, 0x08A749F8 half)
 * and state/move by +194 (6/0x19, 9/0x1C, 0xE/0x1F); with +75 not negative 0x08861848. */
SFA_FUNC(089454D0, air_or_cd7c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x089455A8u; f_08861848(c); goto done; }
    c->r[17] = 1;
    *B(c->r[16] + 73) = (uint8_t)c->r[17];
    ARG(0) = c->r[16]; c->r[31] = 0x089454FCu; f_089455BC(c);
    ARG(0) = *W(c->r[16] + 100);
    {
        int down = (int32_t)ARG(0) >= 0;
        ARG(0) = c->r[16];
        if (!down) {
            ARG(0) = 4;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *W(c->r[16] + 104) = 0;
            *W(c->r[16] + 96) = 0;
            ARG(0) = c->r[16];
            c->r[5] = 0x1A; c->r[31] = 0x08945524u; f_088616EC(c);
            goto done;
        }
    }
    c->r[5] = 0x5C; c->r[31] = 0x08945534u; f_0886AE04(c);
    if (c->r[2] == 0) goto done;
    ARG(0) = c->r[16]; c->r[31] = 0x08945544u; f_0887CD7C(c);
    ARG(0) = 0x08A749E4u;
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    c->r[6] = *H(ARG(0) + 20);
    ARG(0) = c->r[16]; c->r[31] = 0x0894555Cu; f_0887C408(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 6;
    if (ARG(0) == 0) ARG(0) = 0x19;
    else {
        c->r[5] = 0xE;
        if (ARG(0) != c->r[17]) ARG(0) = 0x1F;
        else { c->r[5] = 9; ARG(0) = 0x1C; }
    }
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x08945598u; f_088616EC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): with 0x089524C4 negative and at or below its floor: state 9, turned round, grounded
 * (+22 at the floor, +20 0), 0x0887C614 and move 0x2C; else with +75 negative the +820 count down:
 * at 0 the state (+7) on and move 0x2B, else move +194 * 2 + 0x26; with +75 not negative 0x08861848. */
SFA_FUNC(08950C8C, land_turn_or_count) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x08950CA0u; f_089524C4(c);
    int land = 0;
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        land = c->r[5] == 0;
    }
    if (land) {
        c->r[5] = *B(c->r[16] + 11);
        c->r[6] = 9;
        *B(c->r[16] + 7) = (uint8_t)c->r[6];
        c->r[5] ^= 1;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        c->r[5] = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *B(c->r[16] + 73) = 0;
        ARG(0) = 0;
        *H(c->r[16] + 20) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x08950CECu; f_0887C614(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x2C; c->r[31] = 0x08950CF8u; f_088616EC(c);
        goto done;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    {
        int pos = (int32_t)ARG(0) >= 0;
        ARG(0) = c->r[16] + 0x334;
        if (pos) { ARG(0) = c->r[16]; c->r[31] = 0x08950D64u; f_08861848(c); goto done; }
    }
    c->r[5] = *B(ARG(0)) - 1;
    *B(ARG(0)) = (uint8_t)c->r[5];
    ARG(0) = c->r[5] & 0xFF;
    if (ARG(0) != 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] = ((c->r[5] << 1) + 0x26) & 0xFFFF; c->r[31] = 0x08950D54u; f_088616EC(c);
    } else {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x2B; c->r[31] = 0x08950D38u; f_088616EC(c);
    }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x0896A3A8 and with its owner below 40 the owner landed and stopped; 0x0896A34C; below -8
 * the state (+7) on, 0x092E124B 0x30, 0x0886B68C (0x48), 0x0886E3CC (10, 12) for both, 0x08861A14
 * (0x2E, 2), +22 0x38 and move 0x2D; then 0x08861848. */
SFA_FUNC(08969B74, drop_owner_land) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); c->r[31] = 0x08969B90u; f_0896A3A8(c);
    ARG(0) = (uint32_t)S16(c->r[17] + 22);
    ARG(0) = (int32_t)ARG(0) < 40;
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S16(c->r[17] + 132);
        *W(c->r[17] + 96) = 0;
        *H(c->r[17] + 22) = (uint16_t)ARG(0);
        *W(c->r[17] + 104) = 0;
        *W(c->r[17] + 100) = 0;
        *W(c->r[17] + 108) = 0;
        *H(c->r[17] + 20) = 0;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08969BC4u; f_0896A34C(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (int32_t)ARG(0) < -8;
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0x30;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x092E1228u;
        *B(ARG(0) + 35) = (uint8_t)c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = 0x48; c->r[31] = 0x08969BFCu; f_0886B68C(c);
        ARG(0) = c->r[16];
        c->r[5] = 0xA; c->r[6] = 0xC; c->r[31] = 0x08969C0Cu; f_0886E3CC(c);
        ARG(0) = c->r[17];
        c->r[5] = 0xA; c->r[6] = 0xC; c->r[31] = 0x08969C1Cu; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x2E; c->r[6] = 2; c->r[31] = 0x08969C2Cu; f_08861A14(c);
        ARG(0) = 0x38;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x2D; c->r[31] = 0x08969C40u; f_088616EC(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08969C48u; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): 0x08861848, 0x0886B880; with +77 set it is cleared, +82 on, 0x0886B68C (0x54) and
 * 0x0886E3CC (8, 6) for both; then on 0x0886B954 state 6 and move 0x43 once +82 passes +194 + 3, else
 * the state (+7) on and move 0x42; always 0x0886DDCC. */
SFA_FUNC(089771C0, hits_then_move) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); c->r[31] = 0x089771DCu; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089771E4u; f_0886B880(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 82);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x54; c->r[31] = 0x0897720Cu; f_0886B68C(c);
        ARG(0) = c->r[16];
        c->r[5] = 8; c->r[6] = 6; c->r[31] = 0x0897721Cu; f_0886E3CC(c);
        ARG(0) = c->r[17];
        c->r[5] = 8; c->r[6] = 6; c->r[31] = 0x0897722Cu; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08977234u; f_0886B954(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089772A4u; f_0886DDCC(c); goto done; }
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = (uint32_t)S16(c->r[16] + 82);
    ARG(0) += 3;
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    {
        int past = ARG(0) != 0;
        ARG(0) = 6;
        if (past) {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x43; c->r[31] = 0x08977264u; f_088616EC(c);
            ARG(0) = c->r[16]; c->r[31] = 0x0897726Cu; f_0886DDCC(c);
        } else {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 0x42; c->r[31] = 0x0897728Cu; f_088616EC(c);
            ARG(0) = c->r[16]; c->r[31] = 0x08977294u; f_0886DDCC(c);
        }
    }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): with +75 bit 7 and +240 clear the state (+7) on and move 0x17; else with +77 set it is
 * cleared, 0x0886E3CC (8, 6) for both and on 0x0886B68C (0x28) state 2, 0x0886B144 (0x26) and
 * 0x08861848; otherwise 0x0886B880, 0x0886B954 and 0x08861848. */
SFA_FUNC(089782A4, hit_or_b144) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] &= 0x80;
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 240);
        if (ARG(0) == 0) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 0x17; c->r[31] = 0x089782ECu; f_088616EC(c);
            goto done;
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 8; c->r[6] = 6; c->r[31] = 0x08978320u; f_0886E3CC(c);
        ARG(0) = c->r[17];
        c->r[5] = 8; c->r[6] = 6; c->r[31] = 0x08978330u; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x28; c->r[31] = 0x0897833Cu; f_0886B68C(c);
        int set = c->r[2] != 0;
        ARG(0) = 2;
        if (set) {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x26; c->r[31] = 0x08978374u; f_0886B144(c);
            ARG(0) = c->r[16]; c->r[31] = 0x0897837Cu; f_08861848(c);
            goto done;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0897834Cu; f_0886B880(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08978354u; f_0886B954(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0897835Cu; f_08861848(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): 0x08862004; with the owner below its floor 0x0886E3CC (10, 20) for both, the state (+7) on,
 * +74 set, +20 the floor's high half, +16 its whole part, grounded, 0x092E124B 0x10 and 0x0886B68C
 * (0x29, or 0x2B for +192 2); then 0x08861848 and 0x0886DFC4. */
SFA_FUNC(08980114, owner_floor_hit) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); c->r[31] = 0x08980130u; f_08862004(c);
    ARG(0) = (uint32_t)S16(c->r[17] + 22);
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    {
        int below = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (below) {
            c->r[5] = 0xA; c->r[6] = 0x14; c->r[31] = 0x08980150u; f_0886E3CC(c);
            ARG(0) = c->r[17];
            c->r[5] = 0xA; c->r[6] = 0x14; c->r[31] = 0x08980160u; f_0886E3CC(c);
            ARG(0) = *B(c->r[16] + 7);
            c->r[5] = (uint32_t)S16(c->r[16] + 132);
            ARG(0) += 1;
            c->r[6] = 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[5] << 16;
            *B(c->r[16] + 74) = (uint8_t)c->r[6];
            *W(c->r[16] + 20) = ARG(0);
            c->r[5] = 0xFFFF0000u;
            c->r[6] = *W(c->r[16] + 16);
            ARG(0) &= c->r[5];
            *W(c->r[16] + 20) = ARG(0);
            ARG(0) = c->r[6] & c->r[5];
            *W(c->r[16] + 16) = ARG(0);
            *B(c->r[16] + 73) = 0;
            ARG(0) = 0x10;
            c->r[5] = 0x092E1228u;
            *B(c->r[5] + 35) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)S8(c->r[16] + 192);
            c->r[17] = 0x29;
            c->r[5] = 2;
            if (ARG(0) == c->r[5]) c->r[17] = 0x2B;
            ARG(0) = c->r[16];
            c->r[5] = c->r[17]; c->r[31] = 0x089801CCu; f_0886B68C(c);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089801D4u; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089801DCu; f_0886DFC4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): on 0x089870B0 0x089870D8; else the +82 count: at its end +235 set and with +833 clear
 * 0x08987004, otherwise +591 set, the state (+7) on, 0x0887D144, 0x0886D468, 0x088370D8, +237 (1, or
 * -1 with +81 clear), +82 50, 0x0887FD2C (-25 or 40 for +386 negative, 0x65) and move 0x21. */
SFA_FUNC(08986E88, count_then_fd2c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x08986EA0u; f_089870B0(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08986EB0u; f_089870D8(c); goto done; }
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    c->r[17] = 1;
    if (ARG(0) != 0) goto done;
    *B(c->r[16] + 235) = (uint8_t)c->r[17];
    ARG(0) = c->r[16] + 0x33C;
    ARG(0) = (uint32_t)S8(ARG(0) + 5);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08986EECu; f_08987004(c); goto done; }
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 591) = (uint8_t)c->r[17];
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x08986F08u; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08986F10u; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08986F18u; f_088370D8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 81);
    {
        int clear = ARG(0) == 0;
        ARG(0) = 0xFFFFFFFFu;
        *B(c->r[16] + 237) = clear ? (uint8_t)ARG(0) : (uint8_t)c->r[17];
    }
    ARG(0) = 0x32;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 386);
    ARG(0) = 0xFFFFFFE7u;
    if ((int32_t)c->r[5] < 0) ARG(0) = 0x28;
    c->r[5] = ARG(0);
    c->r[6] = 0x65;
    ARG(0) = c->r[16]; c->r[31] = 0x08986F58u; f_0887FD2C(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x21; c->r[31] = 0x08986F64u; f_088616EC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; with +77 set state 2, +82 4 and an 0x08822D2C (0x25, 0) child set up by
 * 0x089AB8F4 (+260 11, +311 2, +312 8); with +251 set and +286 not below +662 a second one with +280
 * from +662. */
SFA_FUNC(089AB808, spawn_ab8f4) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[20];
    *W(c->r[29] + 36) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x089AB82Cu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    {
        int clear = ARG(0) == 0;
        ARG(0) = 2;
        if (clear) goto done;
    }
    c->r[5] = 4;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *H(c->r[16] + 82) = (uint16_t)c->r[5];
    ARG(0) = c->r[16];
    c->r[5] = 0x25; c->r[6] = 0; c->r[31] = 0x089AB854u; f_08822D2C(c);
    c->r[20] = c->r[2];
    ARG(0) = c->r[16];
    if (c->r[20] == 0) goto done;
    c->r[5] = c->r[20]; c->r[31] = 0x089AB868u; f_089AB8F4(c);
    c->r[19] = 0xB;
    c->r[18] = 2;
    *B(c->r[20] + 260) = (uint8_t)c->r[19];
    c->r[17] = 8;
    *B(c->r[20] + 311) = (uint8_t)c->r[18];
    *B(c->r[20] + 312) = (uint8_t)c->r[17];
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
    c->r[5] = 0x25; c->r[6] = 0; c->r[31] = 0x089AB8ACu; f_08822D2C(c);
    c->r[20] = c->r[2];
    ARG(0) = c->r[16];
    if (c->r[20] == 0) goto done;
    c->r[5] = c->r[20]; c->r[31] = 0x089AB8C0u; f_089AB8F4(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 662);
    *B(c->r[20] + 260) = (uint8_t)c->r[19];
    *B(c->r[20] + 280) = (uint8_t)ARG(0);
    *B(c->r[20] + 311) = (uint8_t)c->r[18];
    *B(c->r[20] + 312) = (uint8_t)c->r[17];
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[20] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}
