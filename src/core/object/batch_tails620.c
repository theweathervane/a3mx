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
void f_08805C64(Cpu *c); void f_08805CC0(Cpu *c); void f_08805D98(Cpu *c); void f_08805E70(Cpu *c);
void f_08805ECC(Cpu *c); void f_089E0CB4(Cpu *c); void f_089E0CBC(Cpu *c);

#define SC 0x08E75FA8u   /* the scene: +0 its step, +12 / +16 timers, +96..+112 its four objects */

/* f[n] = the float with these bits */
static void fbits(Cpu *c, int n, uint32_t bits) { c->f[n] = bits; }
/* the word at a as f[n] */
static void fload(Cpu *c, int n, uint32_t a) { c->f[n] = *W(a); }
/* f[n] into the word at a */
static void fstore(Cpu *c, int n, uint32_t a) { *W(a) = c->f[n]; }

/* the scene's timer +12 one less (left in a0): 1 when it has run out */
static int scene_timer(Cpu *c) {
    ARG(0) = *W(SC + 12) - 1;
    *W(SC + 12) = ARG(0);
    return ARG(0) == 0;
}

/* An object shown: +0 1, +4 bit 0x800 on and 0x00200000 off. */
static void obj_show(Cpu *c, uint32_t slot) {
    ARG(0) = *W(SC + slot);
    c->r[5] = *W(ARG(0) + 4) | 0x800;
    *W(ARG(0) + 4) = c->r[5];
    ARG(0) = *W(SC + slot);
    c->r[5] = 0xFFDFFFFFu;
    c->r[6] = *W(ARG(0) + 4);
    c->r[5] = c->r[6] & c->r[5];
    *W(ARG(0) + 4) = c->r[5];
}

/* The boot logo scene's step (the 0x089FD180 table by +0): 0 the logo (+96) starts moving
 * in (from -19.5 at 19.55 / 0, scale 1, 20 frames); 1 moves on by its speed, then -1638.4;
 * 2 sways by sin / cos (0x089E0CB4 / 0x089E0CBC) of its angle (+52), held at 500, then its
 * speed to come back in 30 frames; 3 the way back, then the second object (+104) shows and
 * the logo goes to the 0x08A02EDC place; 4 the logo fades out as the second fades in
 * (0.05 a frame); 5 the third (+108) drops in; 6 it bounces by the 0x08A02F6C table; 7 a
 * wait; 8 the third slides off as the fourth (+100) and the fifth (+112) come in; 9 their
 * fade by the 0x08AD9258 colour ramp (0x111111 a frame, then 0x08805C64), the fifth fading
 * out after +16, the fourth's +44 down to 0; 10 the frame counter 0x08E75912. Each step
 * ends in 0x08805ECC (and 1..3 in 0x08805CC0). A 0x30 frame keeping s0 / s1 / f20..f24. */
SFA_FUNC(08806860, logo_scene_step) {
    c->r[29] -= 0x30;
    uint32_t sp = c->r[29];
    *W(sp + 28) = c->r[16];
    c->r[16] = SC;
    uint32_t step = *B(SC);
    ARG(0) = step;
    *W(sp + 16) = c->f[20];
    c->r[5] = step < 11;
    *W(sp + 20) = c->f[22];
    *W(sp + 24) = c->f[24];
    *W(sp + 32) = c->r[17];
    *W(sp + 36) = c->r[31];
    if (c->r[5] == 0) goto tail;
    c->r[1] = *W(0x089FD180u + (step << 2));    /* the original's jump table */
    switch (step) {
    case 0: {
        ARG(0) = step + 1;
        *B(SC) = (uint8_t)ARG(0);
        c->r[5] = 0x14;
        uint32_t a = *W(SC + 96);
        ARG(0) = a;
        *W(SC + 12) = 0x14;
        c->r[5] = *W(a + 4);
        c->r[6] = 1;
        c->f[12] = 0;
        c->r[7] = 0x200000;
        *W(a) = 1;
        c->r[6] = c->r[7] + 0x2800;
        c->r[5] |= c->r[6];
        *W(a + 4) = c->r[5];
        c->r[5] = 0xC19C0000u;
        fbits(c, 13, c->r[5]);
        c->r[5] = 0x419C0000u;
        fstore(c, 13, a + 24);
        c->r[5] |= 0x6666;
        fstore(c, 12, a + 28);
        fbits(c, 12, c->r[5]);
        fstore(c, 12, a + 32);
        c->r[5] = 0x3F800000u;
        fbits(c, 12, c->r[5]);
        fstore(c, 12, a + 72);
        break;
    }
    case 1: {
        c->r[17] = *W(SC + 96);
        uint32_t a = c->r[17];
        fload(c, 12, a + 12);
        fload(c, 13, a + 24);
        fload(c, 14, a + 16);
        FSET(c, 12, FS(c, 12) + FS(c, 13));
        fload(c, 15, a + 28);
        fload(c, 16, a + 20);
        fload(c, 17, a + 32);
        FSET(c, 14, FS(c, 14) + FS(c, 15));
        fstore(c, 12, a + 12);
        FSET(c, 12, FS(c, 16) + FS(c, 17));
        fstore(c, 14, a + 16);
        fstore(c, 12, a + 20);
        if (scene_timer(c)) {
            ARG(0) = (uint32_t)*B(SC) + 1;
            c->r[5] = 0xA;
            *B(SC) = (uint8_t)ARG(0);
            ARG(0) = 0xC4CCCCCDu;
            *W(SC + 12) = 0xA;
            fbits(c, 12, ARG(0));
            fstore(c, 12, a + 64);
        }
        ARG(0) = SC; c->r[31] = 0x08806980u; f_08805CC0(c);
        break;
    }
    case 2: {
        c->r[17] = *W(SC + 96);
        uint32_t a = c->r[17];
        ARG(0) = *W(a + 52);
        fload(c, 12, a + 64);
        fbits(c, 13, ARG(0));
        FSET(c, 13, (float)(int32_t)c->f[13]);
        fload(c, 20, a + 12);
        FSET(c, 12, FS(c, 13) + FS(c, 12));
        c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 12));
        ARG(0) = c->f[12];
        *W(a + 52) = ARG(0);
        ARG(0) += 0xFFFFC000u;
        c->r[31] = 0x088069B8u; f_089E0CB4(c);
        ARG(0) = 0x41200000u;
        fbits(c, 22, ARG(0));
        FSET(c, 13, FS(c, 0) * FS(c, 22));
        ARG(0) = *W(a + 52);
        fload(c, 24, a + 20);
        ARG(0) += 0xFFFFC000u;
        FSET(c, 12, FS(c, 20) + FS(c, 13));
        fstore(c, 12, a + 12);
        c->r[31] = 0x088069DCu; f_089E0CBC(c);
        FSET(c, 14, FS(c, 0) * FS(c, 22));
        ARG(0) = 0x43FA0000u;
        fbits(c, 12, ARG(0));
        FSET(c, 14, FS(c, 24) + FS(c, 14));
        fstore(c, 14, a + 20);
        c->fcc = FCMP(FS(c, 14), FS(c, 12), 12);
        if (!c->fcc) fstore(c, 12, a + 20);
        if (scene_timer(c)) {
            ARG(0) = (uint32_t)*B(SC) + 1;
            c->r[5] = 0x1E;
            *B(SC) = (uint8_t)ARG(0);
            *W(SC + 12) = 0x1E;
            ARG(0) = 0xC1F00000u;
            fload(c, 12, a + 12);
            fbits(c, 13, ARG(0));
            FSET(c, 12, FS(c, 12) / FS(c, 13));
            fload(c, 14, a + 20);
            ARG(0) = 0xC4EEEEEFu;
            FSET(c, 13, FS(c, 14) / FS(c, 13));
            fstore(c, 12, a + 24);
            c->f[12] = 0;
            fstore(c, 12, a + 28);
            fbits(c, 12, ARG(0));
            fstore(c, 12, a + 64);
            fstore(c, 13, a + 32);
        }
        ARG(0) = SC; c->r[31] = 0x08806A64u; f_08805CC0(c);
        break;
    }
    case 3: {
        c->r[17] = *W(SC + 96);
        uint32_t a = c->r[17];
        ARG(0) = *W(a + 52);
        fload(c, 12, a + 12);
        fload(c, 13, a + 24);
        fbits(c, 14, ARG(0));
        FSET(c, 14, (float)(int32_t)c->f[14]);
        fload(c, 15, a + 16);
        fload(c, 16, a + 28);
        FSET(c, 12, FS(c, 12) + FS(c, 13));
        fload(c, 17, a + 64);
        fload(c, 18, a + 20);
        FSET(c, 15, FS(c, 15) + FS(c, 16));
        FSET(c, 14, FS(c, 14) + FS(c, 17));
        fload(c, 19, a + 32);
        fstore(c, 12, a + 12);
        FSET(c, 12, FS(c, 18) + FS(c, 19));
        fstore(c, 15, a + 16);
        c->f[13] = (uint32_t)CVT_TRUNC(c, FS(c, 14));
        fstore(c, 12, a + 20);
        ARG(0) = c->f[13];
        *W(a + 52) = ARG(0);
        if (scene_timer(c)) {
            ARG(0) = *W(a + 4) | 0x800;
            *W(a + 4) = ARG(0);
            ARG(0) = (uint32_t)*B(SC) + 1;
            c->r[5] = *W(SC + 104);
            *B(SC) = (uint8_t)ARG(0);
            ARG(0) = 1;
            *W(c->r[5]) = 1;
            c->f[12] = 0;
            obj_show(c, 104);
            ARG(0) = *W(SC + 104);
            fstore(c, 12, ARG(0) + 72);
            ARG(0) = *W(SC + 104);
            c->r[5] = 0x3F800000u;
            fstore(c, 12, ARG(0) + 76);
            fbits(c, 13, c->r[5]);
            ARG(0) = *W(SC + 104);
            c->r[5] = 0x14;
            fstore(c, 12, ARG(0) + 80);
            ARG(0) = *W(SC + 104);
            fstore(c, 13, ARG(0) + 84);
            *W(SC + 12) = 0x14;
            /* the logo to its place: 0x08A02EDC (+12..+20) and 0x08A02EE8 (+48..+56) */
            c->r[5] = 0x08A00000u;
            fload(c, 13, 0x08A02EDCu);
            c->r[5] = 0x08A02EDCu;
            fload(c, 14, c->r[5] + 4);
            c->r[6] = c->f[13];
            ARG(0) = a + 0xC;
            fload(c, 15, c->r[5] + 8);
            c->r[5] = c->f[14];
            *W(ARG(0)) = c->r[6];
            c->r[6] = c->f[15];
            *W(ARG(0) + 4) = c->r[5];
            *W(ARG(0) + 8) = c->r[6];
            c->r[5] = 0x08A00000u;
            fstore(c, 12, a + 20);
            c->r[6] = 0x08A02EE8u;
            c->r[5] = *W(0x08A02EE8u);
            c->r[7] = *W(c->r[6] + 4);
            ARG(0) = a + 0x30;
            c->r[6] = *W(c->r[6] + 8);
            *W(ARG(0)) = c->r[5];
            *W(ARG(0) + 4) = c->r[7];
            *W(ARG(0) + 8) = c->r[6];
        }
        ARG(0) = SC; c->r[31] = 0x08806BB0u; f_08805CC0(c);
        break;
    }
    case 4: {
        /* the logo fades out, the second object in */
        ARG(0) = *W(SC + 96);
        c->r[5] = 0x3D4CCCCDu;
        fload(c, 12, ARG(0) + 72);
        fbits(c, 13, c->r[5]);
        FSET(c, 12, FS(c, 12) - FS(c, 13));
        fstore(c, 12, ARG(0) + 72);
        for (uint32_t off = 76; off <= 84; off += 4) {
            ARG(0) = *W(SC + 96);
            fload(c, 12, ARG(0) + off);
            FSET(c, 12, FS(c, 12) - FS(c, 13));
            fstore(c, 12, ARG(0) + off);
        }
        ARG(0) = *W(SC + 104);
        fload(c, 12, ARG(0) + 72);
        FSET(c, 12, FS(c, 12) + FS(c, 13));
        fstore(c, 12, ARG(0) + 72);
        if (!scene_timer(c)) break;
        ARG(0) = *B(SC);
        c->r[5] = *W(SC + 96);
        ARG(0) += 1;
        *B(SC) = (uint8_t)ARG(0);
        *W(c->r[5]) = 0;
        ARG(0) = *W(SC + 104);
        c->r[5] = 0x3F800000u;
        fbits(c, 12, c->r[5]);
        c->r[6] = 0xC1A00000u;
        fstore(c, 12, ARG(0) + 72);
        ARG(0) = *W(SC + 108);
        fbits(c, 12, c->r[6]);
        c->r[5] = 1;
        *W(ARG(0)) = 1;
        ARG(0) = *W(SC + 108);
        c->r[5] = 0xA;
        fstore(c, 12, ARG(0) + 28);
        *W(SC + 12) = 0xA;
        break;
    }
    case 5:
        c->r[17] = *W(SC + 108);
        fload(c, 12, c->r[17] + 16);
        fload(c, 13, c->r[17] + 28);
        FSET(c, 12, FS(c, 12) + FS(c, 13));
        fstore(c, 12, c->r[17] + 16);
        if (!scene_timer(c)) break;
        ARG(0) = *B(SC);
        c->f[12] = 0;
        ARG(0) += 1;
        *B(SC) = (uint8_t)ARG(0);
        fstore(c, 12, c->r[17] + 16);
        *W(SC + 12) = 0;
        break;
    case 6:
        /* the bounce: the 0x08A02F6C table by the timer, until a 0 */
        ARG(0) = (uint32_t)S8(*W(SC + 12) + 0x08A02F6Cu);
        c->r[5] = *W(SC + 104);
        fbits(c, 12, ARG(0));
        FSET(c, 12, (float)(int32_t)c->f[12]);
        fload(c, 13, c->r[5] + 16);
        ARG(0) = 0x40000000u;
        fbits(c, 14, ARG(0));
        FSET(c, 13, FS(c, 13) - FS(c, 12));
        FSET(c, 14, FS(c, 12) * FS(c, 14));
        c->f[20] = 0;
        fstore(c, 13, c->r[5] + 16);
        ARG(0) = *W(SC + 108);
        c->fcc = FCMP(FS(c, 12), FS(c, 20), 2);
        fload(c, 13, ARG(0) + 16);
        FSET(c, 13, FS(c, 13) + FS(c, 14));
        fstore(c, 13, ARG(0) + 16);
        ARG(0) = *W(SC + 12) + 1;
        *W(SC + 12) = ARG(0);
        if (!c->fcc) break;
        ARG(0) = *B(SC);
        c->r[5] = *W(SC + 104);
        ARG(0) += 1;
        *B(SC) = (uint8_t)ARG(0);
        fstore(c, 20, c->r[5] + 16);
        ARG(0) = *W(SC + 108);
        c->r[5] = 0xC2470000u;
        fstore(c, 20, ARG(0) + 16);
        ARG(0) = c->r[5] | 0x999A;
        c->r[5] = *W(SC + 108);
        fbits(c, 12, ARG(0));
        ARG(0) = 0xA;
        fstore(c, 12, c->r[5] + 32);
        *W(SC + 12) = 0xA;
        break;
    case 7:
        c->r[5] = *W(SC + 12) - 1;
        *W(SC + 12) = c->r[5];
        if (c->r[5] != 0) break;
        ARG(0) = step + 1;
        c->r[5] = 0xA;
        *B(SC) = (uint8_t)ARG(0);
        *W(SC + 12) = 0xA;
        break;
    case 8:
        c->r[17] = *W(SC + 108);
        fload(c, 12, c->r[17] + 20);
        fload(c, 13, c->r[17] + 32);
        ARG(0) = SC;
        FSET(c, 12, FS(c, 12) + FS(c, 13));
        fstore(c, 12, c->r[17] + 20);
        c->r[31] = 0x08806D8Cu; f_08805D98(c);
        ARG(0) = SC; c->r[31] = 0x08806D94u; f_08805E70(c);
        if (!scene_timer(c)) break;
        ARG(0) = *B(SC);
        c->r[5] = 0x3DCC0000u;
        ARG(0) += 1;
        *B(SC) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] | 0xCCCD;
        fbits(c, 12, ARG(0));
        c->r[6] = 0x3F800000u;
        fstore(c, 12, c->r[17] + 20);
        c->r[5] = *W(SC + 100);
        fbits(c, 12, c->r[6]);
        ARG(0) = 1;
        *W(c->r[5]) = 1;
        c->r[5] = *W(SC + 100);
        c->r[6] = 0xBC880000u;
        fstore(c, 12, c->r[5] + 44);
        c->r[5] = c->r[6] | 0x8889;
        c->r[6] = *W(SC + 100);
        fbits(c, 13, c->r[5]);
        fstore(c, 13, c->r[6] + 32);
        c->r[5] = *W(SC + 100);
        c->f[13] = 0;
        c->r[6] = *W(c->r[5] + 4) | 0x800;
        *W(c->r[5] + 4) = c->r[6];
        c->r[5] = *W(SC + 100);
        c->r[6] = 0x42240000u;
        fstore(c, 13, c->r[5] + 72);
        c->r[5] = *W(SC + 100);
        fbits(c, 13, c->r[6]);
        fstore(c, 13, c->r[5] + 20);
        c->r[5] = *W(SC + 112);
        *W(c->r[5]) = ARG(0);
        obj_show(c, 112);
        ARG(0) = *W(SC + 112);
        c->r[5] = 0x28;
        fstore(c, 12, ARG(0) + 72);
        ARG(0) = *W(SC + 108);
        *W(SC + 16) = 0x28;
        *W(ARG(0)) = 0;
        break;
    case 9:
        ARG(0) = SC; c->r[31] = 0x08806E70u; f_08805E70(c);
        c->r[6] = 0x08AE0000u;
        c->f[20] = 0;
        c->r[5] = *W(0x08AD9258u);
        c->r[7] = 0x3F800000u;
        ARG(0) = 0xFFFFFFFFu;
        fbits(c, 22, c->r[7]);
        if (c->r[5] != ARG(0)) {
            /* the colour ramp: three words up by 0x111111 a frame until the first is white */
            c->r[7] = 0x111111;
            c->r[8] = 0x08AD9258u;
            c->r[5] += c->r[7];
            c->r[9] = *W(c->r[8] + 4);
            *W(0x08AD9258u) = c->r[5];
            c->r[6] = *W(c->r[8] + 8);
            c->r[9] += c->r[7];
            *W(c->r[8] + 4) = c->r[9];
            c->r[6] += c->r[7];
            *W(c->r[8] + 8) = c->r[6];
            if (c->r[5] == ARG(0)) {
                ARG(0) = *W(SC + 108);
                c->r[5] = 1;
                *W(ARG(0)) = 1;
                ARG(0) = *W(SC + 108);
                c->r[5] = 6;
                c->r[31] = 0x08806ED4u; f_08805C64(c);
                ARG(0) = *W(SC + 104);
                *W(ARG(0)) = 0;
            }
        }
        /* the fourth object's +72 up to 1 */
        ARG(0) = *W(SC + 100);
        fload(c, 12, ARG(0) + 72);
        c->fcc = FCMP(FS(c, 12), FS(c, 22), 2);
        c->r[5] = 0x3D800000u;
        if (!c->fcc) {
            fbits(c, 13, c->r[5]);
            FSET(c, 12, FS(c, 12) + FS(c, 13));
            c->fcc = FCMP(FS(c, 12), FS(c, 22), 12);
            fstore(c, 12, ARG(0) + 72);
            if (!c->fcc) {
                ARG(0) = *W(SC + 100);
                fstore(c, 22, ARG(0) + 72);
            }
        }
        /* the fifth's +72 down to 0 after +16 frames */
        {
            uint32_t t = *W(SC + 16);
            ARG(0) = t - 1;
            if (t != 0) *W(SC + 16) = ARG(0);
            else {
                ARG(0) = *W(SC + 112);
                fload(c, 12, ARG(0) + 72);
                c->fcc = FCMP(FS(c, 12), FS(c, 20), 14);
                c->r[5] = 0x3D800000u;
                if (!c->fcc) {
                    fbits(c, 13, c->r[5]);
                    FSET(c, 12, FS(c, 12) - FS(c, 13));
                    c->fcc = FCMP(FS(c, 12), FS(c, 20), 14);
                    fstore(c, 12, ARG(0) + 72);
                    if (c->fcc) {
                        ARG(0) = *W(SC + 112);
                        fstore(c, 20, ARG(0) + 72);
                    }
                }
            }
        }
        /* the fourth's +44 by its +32, the step on at 0 */
        c->r[17] = *W(SC + 100);
        fload(c, 12, c->r[17] + 44);
        fload(c, 13, c->r[17] + 32);
        FSET(c, 12, FS(c, 12) + FS(c, 13));
        c->fcc = FCMP(FS(c, 12), FS(c, 20), 14);
        fstore(c, 12, c->r[17] + 44);
        if (!c->fcc) break;
        ARG(0) = (uint32_t)*B(SC) + 1;
        *B(SC) = (uint8_t)ARG(0);
        *W(c->r[17]) = 0;
        break;
    default: /* 10 */
        ARG(0) = 0x08E75910u;
        c->r[5] = (uint32_t)*H(ARG(0) + 2) + 1;
        *H(ARG(0) + 2) = (uint16_t)c->r[5];
        break;
    }
tail:
    c->r[31] = 0x08806FB0u; f_08805ECC(c);
    c->f[20] = *W(sp + 16);
    c->f[22] = *W(sp + 20);
    c->f[24] = *W(sp + 24);
    c->r[16] = *W(sp + 28);
    c->r[17] = *W(sp + 32);
    c->r[31] = *W(sp + 36);
    c->r[29] += 0x30;
}
#undef SC
