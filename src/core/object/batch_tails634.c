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
void f_08805564(Cpu *c); void f_088099D4(Cpu *c); void f_08814384(Cpu *c); void f_088D7C4C(Cpu *c);

#define CLEARS 0x08A058A0u     /* the options piece: +80 the variant kinds, +82 the modes cleared, +512 the ISM-Pluses */

/* (gs, st): a mode cleared, at the end of its last fight. The fight state is reset (gs +2 5, its
 * timers 0; st +15 / +6 1, gs +43 1), st +50 is kept at 0x09358BE0, both sides' +1 / +336 / +424
 * cleared (0x092E3EA0, 0x092E4338). ARCADE (mode 0): gs +53 the winner's bit (1 << +337 of
 * st +116's fighter if st +112's +373, else of st +112's). Otherwise, unless 0x088D7C4C (st +69 3), the mode's
 * bit goes into the clears (+82): Dramatic 3 0x400 (0x800 too with st +150), Survival 7 its kind
 * (st +79 1..6: 0x20 0x40 0x100 0x80 0x200 0x10), 8 / 15 / 17 0x4 / 0x2 / 0x8 (and the variant
 * kinds +80 1 / 2 / 4 when gs +191), 18 (VS 100 KUMITE) the winner's wins (+478: 100 0x7000, 91..
 * 0x3000, 81.. 0x1000), 9 with gs +191 0x8000 when st +112's +373 is 0, else the fight starts over
 * (0x08814384). Then 0x088099D4 and 0x08805564(3). cheats_unlocks.c runs it with its forced bits
 * off. A 0x30 frame keeping s0..s4 and ra. */
SFA_FUNC_WRAPPED(0882AE20, mode_cleared, cheats_unlocks_mode_cleared) {
    c->r[29] -= 0x30;
    uint32_t sp = c->r[29];
    uint32_t gs = ARG(0), st = c->r[5];
    c->r[6] = 5;
    *H(gs + 2) = 5;
    *H(gs + 10) = 0;
    *H(gs + 8) = 0;
    *H(gs + 6) = 0;
    *W(sp + 32) = c->r[20];
    *H(gs + 4) = 0;
    c->r[20] = 1;
    *B(st + 15) = 1;
    *B(gs + 43) = 1;
    *B(gs + 72) = 0;
    *B(gs + 57) = 0;
    *B(gs + 69) = 0;
    *B(st + 6) = 1;
    *B(gs + 93) = 0;
    *B(gs + 92) = 0;
    c->r[6] = (uint32_t)S8(st + 50);
    *B(st + 84) = 0;
    *W(sp + 24) = c->r[18];
    *B(st + 36) = 0;
    c->r[7] = 0x09360000u;
    c->r[18] = 0x092E3EA0u;
    *W(sp + 28) = c->r[19];
    *H(0x09358BE0u) = (uint16_t)c->r[6];
    c->r[19] = 0x092E4338u;
    *B(c->r[18] + 1) = 0;
    *B(c->r[19] + 1) = 0;
    *B(c->r[18] + 336) = 0;
    *B(c->r[19] + 336) = 0;
    *H(c->r[18] + 424) = 0;
    *H(c->r[19] + 424) = 0;
    c->r[6] = (uint32_t)S8(gs + 114);
    *W(sp + 16) = c->r[16];
    c->r[16] = gs;
    *W(sp + 20) = c->r[17];
    *W(sp + 36) = c->r[31];
    c->r[17] = st;
    if (c->r[6] == 0) {
        /* ARCADE: the winner's bit */
        ARG(0) = *W(st + 112);
        c->r[5] = (uint32_t)S8(ARG(0) + 373);
        c->r[17] = *W(st + 116);
        ARG(0) = (uint32_t)S8((c->r[5] != 0 ? c->r[17] : ARG(0)) + 337);
        ARG(0) = 1u << (ARG(0) & 31);
        *B(gs + 53) = (uint8_t)ARG(0);
        goto done;
    }
    c->r[31] = 0x0882AF04u; f_088D7C4C(c);
    c->r[5] = 3;
    if (c->r[2] != 0) { *B(st + 69) = 3; goto done; }
    ARG(0) = (uint32_t)S8(gs + 114);
    c->r[6] = 7;
    if (ARG(0) == 3) {
        /* Dramatic */
        ARG(0) = CLEARS;
        *B(st + 69) = 0;
        c->r[5] = (uint32_t)S16(CLEARS + 82) | 0x400;
        *H(CLEARS + 82) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)S8(st + 150);
        if (c->r[5] == 0) goto done;
        c->r[5] = (uint32_t)S16(CLEARS + 82) | 0x800;
        *H(CLEARS + 82) = (uint16_t)c->r[5];
        goto done;
    }
    {
        int seven = ARG(0) == c->r[6];
        c->r[6] = 8;
        if (seven) {
            /* Survival: its kind's bit */
            ARG(0) = (uint32_t)S8(st + 79);
            c->r[6] = 4;
            int four = ARG(0) == c->r[6];
            c->r[6] = 5;
            if (!four && ARG(0) != c->r[6]) c->r[5] = 2;
            *B(st + 69) = (uint8_t)c->r[5];
            ARG(0) -= 1;
            c->r[5] = ARG(0) < 6u;
            {
                int kind = c->r[5] != 0;
                c->r[5] = 0x08A00000u;
                if (!kind) goto done;
            }
            c->r[6] = ARG(0);
            c->r[5] = CLEARS;
            ARG(0) = (uint32_t)S16(c->r[5] + 82);
            static const uint16_t kind_bit[6] = { 0x10, 0x20, 0x40, 0x100, 0x80, 0x200 };
            c->r[1] = c->r[6] >= 1 && c->r[6] <= 3 ? c->r[6] + 1 : 5;
            ARG(0) |= kind_bit[c->r[6]];
            *H(c->r[5] + 82) = (uint16_t)ARG(0);
            goto done;
        }
    }
    {
        /* 8 / 15 / 17: a clear bit and a variant kind */
        uint32_t clear = 0, kind = 0;
        if (ARG(0) == c->r[6]) { c->r[6] = 0xF; *B(st + 69) = (uint8_t)c->r[5]; clear = 0x4; kind = 0x1; }
        else {
            c->r[6] = 0xF;
            if (ARG(0) == c->r[6]) { *B(st + 69) = (uint8_t)c->r[5]; clear = 0x2; kind = 0x2; }
            else {
                c->r[5] = 0x11;
                int seventeen = ARG(0) == c->r[5];
                c->r[5] = 0x12;
                if (seventeen) { ARG(0) = 2; *B(st + 69) = 2; clear = 0x8; kind = 0x4; }
            }
        }
        if (clear) {
            c->r[17] = CLEARS;
            ARG(0) = (uint32_t)S16(CLEARS + 82) | clear;
            *H(CLEARS + 82) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)S8(gs + 191);
            if (ARG(0) == 0) goto done;
            ARG(0) = (uint32_t)S8(CLEARS + 80) | kind;
            *B(CLEARS + 80) = (uint8_t)ARG(0);
            goto done;
        }
    }
    {
        int kumite = ARG(0) == c->r[5];
        c->r[5] = 9;
        if (kumite) {
            /* VS 100 KUMITE: by the winner's wins */
            ARG(0) = 4;
            *B(st + 69) = 4;
            ARG(0) = (uint32_t)S8(0x08E75945u) & 1;
            c->r[18] = ARG(0) == 0 ? *H(c->r[19] + 478) : *H(c->r[18] + 478);
            ARG(0) = 100;
            uint32_t bit;
            if (c->r[18] == ARG(0)) bit = 0x7000;
            else {
                ARG(0) = (int32_t)c->r[18] < 91;
                if (ARG(0) == 0) bit = 0x3000;
                else {
                    ARG(0) = (int32_t)c->r[18] < 81;
                    int few = ARG(0) != 0;
                    ARG(0) = 0x08A00000u;
                    if (few) goto done;
                    bit = 0x1000;
                }
            }
            ARG(0) = CLEARS;
            c->r[5] = (uint32_t)S16(CLEARS + 82) | bit;
            *H(CLEARS + 82) = (uint16_t)c->r[5];
            goto done;
        }
    }
    if (ARG(0) != c->r[5]) goto done;
    ARG(0) = (uint32_t)S8(gs + 191);
    if (ARG(0) == 0) goto done;
    ARG(0) = (uint32_t)S8(*W(st + 112) + 373);
    {
        int over = ARG(0) != 0;
        ARG(0) = 2;
        if (!over) {
            *B(st + 69) = 2;
            ARG(0) = CLEARS;
            c->r[5] = (uint32_t)S16(CLEARS + 82) | 0x8000;
            *H(CLEARS + 82) = (uint16_t)c->r[5];
            goto done;
        }
    }
    /* the fight starts over */
    *B(gs + 43) = 1;
    *B(st + 6) = 0;
    *B(st + 4) = 1;
    *B(gs + 72) = 0;
    *B(gs + 69) = 0;
    *B(gs + 125) = 0;
    *B(st + 81) = 0;
    *B(st + 15) = 1;
    *B(st + 37) = 1;
    c->r[31] = 0x0882B1C0u; f_08814384(c);
    *B(c->r[17] + 4) = 1;
    ARG(0) = 4;
    *H(c->r[16] + 2) = 4;
    *H(c->r[16] + 4) = 0;
    *H(c->r[16] + 8) = 0;
done:
    c->r[31] = 0x0882B1DCu; f_088099D4(c);
    ARG(0) = 3;
    c->r[31] = 0x0882B1E4u; f_08805564(c);
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[18] = *W(sp + 24);
    c->r[19] = *W(sp + 28);
    c->r[20] = *W(sp + 32);
    c->r[31] = *W(sp + 36);
    c->r[29] += 0x30;
}

/* One ISM-Plus earned: entry e's +24 / +28 take the bit unless +24 already had it (v0 0), the bit's
 * number goes to 0x08B01F61 for the message and the clears' ISM-Plus word (+512) takes +24 (v0 1). */
static void earn_ism_plus(Cpu *c, uint32_t bit, uint32_t n)
{
    uint32_t e = c->r[6];
    ARG(0) = *W(e + 24);
    c->r[5] = bit;
    c->r[7] = ARG(0) & bit;
    ARG(0) |= bit;
    if (c->r[7] != 0) { c->r[2] = 0; return; }
    *W(e + 24) = ARG(0);
    *W(e + 28) = ARG(0);
    ARG(0) = n;
    c->r[5] = 0x08B01F60u;
    *B(c->r[5] + 1) = (uint8_t)n;
    c->r[5] = CLEARS;
    ARG(0) = *W(e + 24);
    c->r[6] = *W(CLEARS + 512);
    c->r[2] = 1;
    ARG(0) = c->r[6] | ARG(0);
    *W(CLEARS + 512) = ARG(0);
}

/* (gs, st): the ISM-Pluses an entry earns at a mode's end. The side's entry (0x092E3EA0 / 0x092E4338
 * by gs +53 bit 0, +784) adds its ISM-Pluses (+24) to the clears' word when its +0 and +58 hold; then
 * the winner's entry (st +112's +784, with +0 and +58) earns the mode's: ARCADE 0x8000 (15), Survival
 * kinds 1 / 2 / 3 / 6 0x100000 / 0x200000 / 0x400000 / 0x20000 (20 21 22 17), VS 100 KUMITE with 100
 * wins 0x1000000 (24), 17 0x800000 (23) with gs +191 else 0x80000 (19), 9 with gs +191 0x4000000 (26),
 * Dramatic with st +150 0x8000000 (27). v0 1 when one was earned. cheats_unlocks.c runs it with its
 * forced bits off. */
SFA_FUNC_WRAPPED(0883B800, entry_ism_pluses, cheats_unlocks_ism_pluses) {
    uint32_t gs = ARG(0), st = c->r[5];
    c->r[6] = (uint32_t)S8(gs + 53) & 1;
    c->r[6] = *W((c->r[6] == 0 ? 0x092E4338u : 0x092E3EA0u) + 784);
    if (c->r[6] == 0) goto none;
    c->r[7] = (uint32_t)S8(c->r[6]);
    if (c->r[7] != 0) {
        c->r[7] = (uint32_t)S8(c->r[6] + 58);
        int on = c->r[7] != 0;
        c->r[7] = 0x08A00000u;
        if (on) {
            c->r[6] = *W(c->r[6] + 24);
            c->r[7] = CLEARS;
            c->r[8] = *W(CLEARS + 512);
            c->r[6] = c->r[8] | c->r[6];
            *W(CLEARS + 512) = c->r[6];
        }
    }
    c->r[6] = *W(*W(st + 112) + 784);
    if (c->r[6] == 0) goto none;
    c->r[7] = (uint32_t)S8(c->r[6]);
    if (c->r[7] == 0) goto none;
    c->r[7] = (uint32_t)S8(c->r[6] + 58);
    if (c->r[7] == 0) goto none;
    c->r[9] = (uint32_t)S8(gs + 114);
    c->r[8] = 7;
    if (c->r[9] == 0) {
        /* ARCADE (tested in a1, not a3) */
        uint32_t e = c->r[6];
        ARG(0) = *W(e + 24);
        c->r[5] = ARG(0) & 0x8000;
        ARG(0) |= 0x8000;
        if (c->r[5] != 0) goto none;
        *W(e + 24) = ARG(0);
        *W(e + 28) = ARG(0);
        ARG(0) = 0xF;
        *B(0x08B01F61u) = 0xF;
        c->r[5] = CLEARS;
        ARG(0) = *W(e + 24);
        c->r[6] = *W(CLEARS + 512);
        c->r[2] = 1;
        ARG(0) = c->r[6] | ARG(0);
        *W(CLEARS + 512) = ARG(0);
        return;
    }
    if (c->r[9] == c->r[8]) {
        /* Survival: kinds 1 and 2 */
        c->r[7] = (uint32_t)S8(st + 79);
        c->r[2] = 1;
        c->r[10] = 2;
        if (c->r[7] == c->r[2]) { earn_ism_plus(c, 0x100000, 0x14); return; }
        if (c->r[7] == c->r[10]) { earn_ism_plus(c, 0x200000, 0x15); return; }
    }
    c->r[7] = 0x12;
    if (c->r[9] == c->r[8]) {
        /* Survival: kinds 3 and 6 */
        c->r[7] = (uint32_t)S8(st + 79);
        c->r[8] = 3;
        int three = c->r[7] == c->r[8];
        c->r[8] = 6;
        if (three) { earn_ism_plus(c, 0x400000, 0x16); return; }
        int six = c->r[7] == c->r[8];
        c->r[7] = 0x12;
        if (six) { earn_ism_plus(c, 0x20000, 0x11); return; }
    }
    {
        int kumite = c->r[9] == c->r[7];
        c->r[7] = 0x11;
        if (kumite) {
            /* VS 100 KUMITE: with 100 wins */
            ARG(0) = (uint32_t)S8(0x08E75945u) & 1;
            ARG(0) = *H((ARG(0) == 0 ? 0x092E4338u : 0x092E3EA0u) + 478);
            c->r[5] = 100;
            if (ARG(0) != c->r[5]) goto none;
            earn_ism_plus(c, 0x1000000, 0x18);
            return;
        }
    }
    {
        int seventeen = c->r[9] == c->r[7];
        c->r[7] = 9;
        if (seventeen) {
            c->r[5] = (uint32_t)S8(gs + 191);
            if (c->r[5] != 0) earn_ism_plus(c, 0x800000, 0x17);
            else earn_ism_plus(c, 0x80000, 0x13);
            return;
        }
    }
    if (c->r[9] == c->r[7]) {
        ARG(0) = (uint32_t)S8(gs + 191);
        if (ARG(0) == 0) goto none;
        earn_ism_plus(c, 0x4000000, 0x1A);
        return;
    }
    ARG(0) = 3;
    if (c->r[9] != ARG(0)) goto none;
    ARG(0) = (uint32_t)S8(st + 150);
    if (ARG(0) == 0) goto none;
    earn_ism_plus(c, 0x8000000, 0x1B);
    return;
none:
    c->r[2] = 0;
}
