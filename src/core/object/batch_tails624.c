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
void f_089E0F0C(Cpu *c); void f_089E12F0(Cpu *c); void f_089E141C(Cpu *c);

/* The screen transform (as floats): x * 0x08E759F0 + 0x08E75A04, y * 0x08E759F4 + 0x08E75A0C. */
#define SCALE_X 0x08E759F0u
#define SCALE_Y 0x08E759F4u
#define OFF_X   0x08E75A04u
#define OFF_Y   0x08E75A0Cu

static float fword(uint32_t a) { float f; uint32_t w = *W(a); memcpy(&f, &w, 4); return f; }
static uint32_t fbits_of(float f) { uint32_t w; memcpy(&w, &f, 4); return w; }

/* A screen coordinate as the original works it: (float)v, times the scale, plus the offset,
 * truncated (each step a single-precision operation of its own). */
static uint32_t to_screen(Cpu *c, int32_t v, uint32_t scale, uint32_t off) {
    float t = (float)v;
    t = t * fword(scale);
    t = t + fword(off);
    return (uint32_t)CVT_TRUNC(c, t);
}
static uint32_t sx(Cpu *c, int32_t v) { return to_screen(c, v, SCALE_X, OFF_X); }
static uint32_t sy(Cpu *c, int32_t v) { return to_screen(c, v, SCALE_Y, OFF_Y); }

/* a point (x, y) into the halfword pair at a */
static void put_point(Cpu *c, uint32_t a, int32_t x, int32_t y) {
    *H(a) = (uint16_t)sx(c, x);
    *H(a + 2) = (uint16_t)sy(c, y);
}

/* the drawing depth for the screen's current layer (0x08AE03B8 by 0x08AD9320 +44) as a float
 * in f12 */
static void layer_depth(Cpu *c) {
    ARG(0) = *W(0x08AD9320u + 44);
    ARG(0) += ARG(0);
    ARG(0) += 0x08AE03B8u;
    ARG(0) = *H(ARG(0));
    c->f[12] = ARG(0);
    FSET(c, 12, (float)(int32_t)c->f[12]);
}

/* one gradient triangle of the gem (sp + 16: sp + 32 its points, sp + 44 its colours): the
 * second / third point at the gem's corner offsets (+12.. x, +24.. y) and the colour bytes
 * (+36 + i red, +42 + i green, +48 + i blue, the alpha above) for the point at sp + slot */
static uint32_t gem_colour(uint32_t x, uint32_t alpha, uint32_t i) {
    return alpha | ((uint32_t)*B(x + 36 + i) << 16) | ((uint32_t)*B(x + 42 + i) << 8) | *B(x + 48 + i);
}

/* (x): a menu cursor gem drawn at (x +6, +10) in screen space: the dark pentagon frame
 * (0x089E0F0C, 5 points, 0x80C0C0C0), the grey hexagon fan behind it (0x089E12F0), then four
 * gradient triangles (0x089E141C) from the centre out to the corners at +12..+20 / +24..+32
 * in the colours +36..+52 (alpha +136), and last the white outline (0x089E0F0C). A 0x110
 * frame keeping s0..s7, fp, ra and f20..f30. */
SFA_FUNC(0880F820, cursor_gem_draw) {
    c->r[29] -= 0x110;
    uint32_t sp = c->r[29];
    uint32_t x = ARG(0);
    *W(sp + 232) = c->r[17];
    *W(sp + 204) = c->f[20];
    *W(sp + 236) = c->r[18];
    *W(sp + 240) = c->r[19];
    *W(sp + 176) = x;
    *W(sp + 248) = c->r[21];
    *W(sp + 252) = c->r[22];
    *W(sp + 244) = c->r[20];
    *W(sp + 256) = c->r[23];
    *W(sp + 260) = c->r[30];
    *W(sp + 228) = c->r[16];
    *W(sp + 208) = c->f[22];
    *W(sp + 212) = c->f[24];
    *W(sp + 216) = c->f[26];
    *W(sp + 220) = c->f[28];
    *W(sp + 224) = c->f[30];
    *W(sp + 264) = c->r[31];
    int32_t bx = S16(x + 6), by = S16(x + 10);
    c->r[17] = (uint32_t)bx;
    c->r[18] = (uint32_t)by;
    FSET(c, 20, (float)bx);

    /* the pentagon frame */
    put_point(c, sp + 72, bx, by - 25);
    put_point(c, sp + 76, bx + 13, by - 7);
    put_point(c, sp + 80, bx + 8, by + 20);
    put_point(c, sp + 84, bx - 8, by + 20);
    put_point(c, sp + 88, bx - 13, by - 7);
    c->r[20] = 0x80C0C0C0u;
    for (uint32_t k = 92; k <= 108; k += 4) *W(sp + k) = c->r[20];
    *W(sp + 56) = sp + 72;
    *W(sp + 60) = sp + 92;
    *W(sp + 64) = 0;
    *W(sp + 68) = 5;
    /* the saved registers as the original has them at each call (its callees keep them) */
    c->r[19] = c->r[21] = c->r[22] = c->r[23] = 0x08E70000u;
    c->r[30] = 0x08AD9320u;
    c->r[16] = 0x08AE03B8u;
    *W(sp + 180) = c->r[16];
    layer_depth(c);
    ARG(0) = sp + 0x38; c->r[5] = 5; c->r[6] = 0;
    c->r[31] = 0x0880FA08u; f_089E0F0C(c);

    /* the hexagon fan: the centre, then (0, -50), (28, -15), (17, 40), (-17, 40), (-28, -15) */
    FSET(c, 22, (float)by);
    FSET(c, 24, (float)(by - 50));
    FSET(c, 26, (float)(bx + 28));
    FSET(c, 28, (float)(by - 15));
    *W(sp + 184) = fbits_of((float)(bx + 17));
    *W(sp + 188) = fbits_of((float)(by + 40));
    *W(sp + 192) = fbits_of((float)(bx - 17));
    FSET(c, 30, (float)(bx - 28));
    put_point(c, sp + 128, bx, by);
    put_point(c, sp + 132, bx, by - 50);
    put_point(c, sp + 136, bx + 28, by - 15);
    put_point(c, sp + 140, bx + 17, by + 40);
    put_point(c, sp + 144, bx - 17, by + 40);
    put_point(c, sp + 148, bx - 28, by - 15);
    for (uint32_t k = 152; k <= 172; k += 4) *W(sp + k) = c->r[20];
    *W(sp + 112) = sp + 0x80;
    *W(sp + 116) = sp + 0x98;
    *W(sp + 120) = 0;
    *W(sp + 124) = 6;
    c->r[20] = *W(sp + 180);
    layer_depth(c);
    ARG(0) = sp + 0x70; c->r[6] = 1; c->r[5] = 6;
    c->r[31] = 0x0880FBA0u; f_089E12F0(c);

    /* the four gradient triangles: the centre (colour 0) and two corners each */
    c->r[16] = *W(sp + 176);
    uint32_t alpha = (uint32_t)*B(x + 136) << 24;
    *W(sp + 16) = sp + 0x20;
    *W(sp + 20) = sp + 0x2C;
    *W(sp + 24) = 0;
    *W(sp + 28) = 3;
    *W(sp + 44) = 0;
    put_point(c, sp + 32, bx, by);
    put_point(c, sp + 36, bx + S16(x + 12), by + S16(x + 24));
    put_point(c, sp + 40, bx + S16(x + 14), by + S16(x + 26));
    *W(sp + 48) = gem_colour(x, alpha, 0);
    *W(sp + 52) = gem_colour(x, alpha, 1);
    /* the registers the original leaves from this part */
    c->r[7] = *B(x + 43);
    c->r[8] = *B(x + 48);
    c->r[9] = sy(c, by + S16(x + 26));
    c->r[23] = alpha;
    layer_depth(c);
    c->r[20] = sp + 0x10;
    ARG(0) = c->r[20]; c->r[5] = 3; c->r[6] = 0x60;
    c->r[31] = 0x0880FD08u; f_089E141C(c);
    put_point(c, sp + 36, bx + S16(x + 16), by + S16(x + 28));
    *W(sp + 48) = gem_colour(x, alpha, 2);
    *W(sp + 196) = c->r[30];
    c->r[30] = *W(sp + 180);
    layer_depth(c);
    ARG(0) = c->r[20]; c->r[6] = 0x60; c->r[5] = 3;
    c->r[31] = 0x0880FDB8u; f_089E141C(c);
    put_point(c, sp + 40, bx + S16(x + 18), by + S16(x + 30));
    *W(sp + 52) = gem_colour(x, alpha, 3);
    *W(sp + 200) = c->r[23];
    c->r[23] = *W(sp + 196);
    layer_depth(c);
    ARG(0) = c->r[20]; c->r[5] = 3; c->r[6] = 0x60;
    c->r[31] = 0x0880FE68u; f_089E141C(c);
    put_point(c, sp + 36, bx + S16(x + 20), by + S16(x + 32));
    c->r[22] = *W(sp + 200);
    *W(sp + 48) = gem_colour(x, c->r[22], 4);
    layer_depth(c);
    ARG(0) = c->r[20]; c->r[5] = 3; c->r[6] = 0x60;
    c->r[31] = 0x0880FF14u; f_089E141C(c);
    put_point(c, sp + 40, bx + S16(x + 12), by + S16(x + 24));
    c->r[17] = c->r[18] = 0x08E70000u;
    *W(sp + 52) = gem_colour(x, c->r[22], 0);
    layer_depth(c);
    ARG(0) = c->r[20]; c->r[5] = 3; c->r[6] = 0x60;
    c->r[31] = 0x0880FFC0u; f_089E141C(c);

    /* the white outline: the hexagon's rim as a pentagon */
    *W(sp + 56) = sp + 0x48;
    *W(sp + 60) = sp + 0x5C;
    *W(sp + 64) = 0;
    *W(sp + 68) = 5;
    put_point(c, sp + 72, bx, by - 50);
    put_point(c, sp + 76, bx + 28, by - 15);
    put_point(c, sp + 80, bx + 17, by + 40);
    put_point(c, sp + 84, bx - 17, by + 40);
    put_point(c, sp + 88, bx - 28, by - 15);
    c->r[6] = 0xFFFFFFFFu;
    for (uint32_t k = 92; k <= 108; k += 4) *W(sp + k) = c->r[6];
    /* f0 as the original leaves it: (bx + 17) scaled and offset, before its truncation */
    {
        float t = fword(sp + 184);
        t = t * fword(SCALE_X);
        t = t + fword(OFF_X);
        FSET(c, 0, t);
    }
    layer_depth(c);
    c->r[6] = 0; ARG(0) = sp + 0x38; c->r[5] = 5;
    c->r[31] = 0x088100E0u; f_089E0F0C(c);

    c->f[20] = *W(sp + 204);
    c->f[22] = *W(sp + 208);
    c->f[24] = *W(sp + 212);
    c->f[26] = *W(sp + 216);
    c->f[28] = *W(sp + 220);
    c->f[30] = *W(sp + 224);
    c->r[16] = *W(sp + 228);
    c->r[17] = *W(sp + 232);
    c->r[18] = *W(sp + 236);
    c->r[19] = *W(sp + 240);
    c->r[20] = *W(sp + 244);
    c->r[21] = *W(sp + 248);
    c->r[22] = *W(sp + 252);
    c->r[23] = *W(sp + 256);
    c->r[30] = *W(sp + 260);
    c->r[31] = *W(sp + 264);
    c->r[29] += 0x110;
}
#undef SCALE_X
#undef SCALE_Y
#undef OFF_X
#undef OFF_Y
