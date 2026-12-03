/* Drawing an object of the third list by its kind (draw_objects in frame.c): kind 0 a plain
 * rectangle, kind 1 a textured one, kind 2 a set of kind-1 parts. Kinds 3 (0x0880F820, a shape built
 * from many polygons) and 4 (0x08810128, a shaded rectangle) stay translated: no scenario draws one.
 *
 * Screen positions go through the game's float scale and offset (GAME + 0xD8 ...) and are truncated
 * to whole pixels. Every multiply and add is its own statement so the compiler cannot fuse them: the
 * PSP rounds each one.
 */
#include "../decomp.h"
#include "../frames.h"

extern int rt_widescreen;   /* WIDE NATIVE: extensions/widescreen.c (extensions_off.c: 0) */

#include "../guest_mem.h"
static inline float     F(gaddr a) { float f; memcpy(&f, guest_ptr(a), 4); return f; }

void f_089E0CF4(Cpu *c);   /* selects a texture page (a0 its descriptor) */
void f_089E0EA4(Cpu *c);   /* selects a palette (a0) */
void f_089E1438(Cpu *c);   /* returns the current texture's draw flags */
void f_089E1950(Cpu *c);   /* draws textured vertices: a0, a1 count, a2 flags, a3 blend, t0 effect */
void f_089E0C4C(Cpu *c);   /* GE drawing mode on (1) / off (0) */
void f_089E10D8(Cpu *c);   /* draws untextured vertices: a0, a1 count, a2 blend */
void f_0881032C(Cpu *c);   /* kind 1: a kind-2 object draws its parts through it */

#define DRAW_STATE   0x08AD9320u   /* +44: the depth index */
#define DEPTHS       0x08AE03B8u   /* u16[]: depth by index */
#define ANCHORS      0x08A04014u   /* u32[]: anchor records (+18 x, +22 y) */
#define TEXTURES     0x08E75A18u   /* u32[]: texture page descriptors */
#define SCALE_X      0x08E759E8u   /* float; the flipped pair is +8 / +12 */
#define SCALE_Y      0x08E759ECu
#define OFFSET_X     0x08E75A04u
#define OFFSET_Y     0x08E75A0Cu

/* An object of the third list (offsets used here; 0x94 bytes) */
enum {
    OB_ANCHOR = 3, OB_X = 6, OB_Y = 10, OB_LEFT = 12, OB_WIDTH = 14, OB_TOP = 24, OB_HEIGHT = 26,
    OB_RED = 36, OB_GREEN = 42, OB_BLUE = 48,   /* 4 corners each */
    OB_TEXTURE = 54, OB_PALETTE = 60, OB_UV = 64, OB_UV_ROT = 68, OB_UV2 = 76, OB_UV2_ROT = 80,
    OB_KIND = 88, OB_FLIP_Y = 89, OB_PARTS = 132, OB_ALPHA = 136, OB_ALPHA_2 = 137, OB_GE_MODE = 138,
    OB_EFFECT = 139,
};
#define KIND_ROTATED_UV 0x80

static uint32_t corner_colour(gaddr ob, int i) {
    return (uint32_t)*B(ob + OB_ALPHA) << 24 | (uint32_t)*B(ob + OB_RED + i) << 16 |
           (uint32_t)*B(ob + OB_GREEN + i) << 8 | *B(ob + OB_BLUE + i);
}

/* x' = trunc(x * scale + offset), rounded as the PSP does: a product, then a sum */
static int16_t to_screen(int16_t v, float scale, float offset) {
    float f = (float)v;
    f = f * scale;
    f = f + offset;
    return (int16_t)CVT_TRUNC(NULL, f);
}

/* ---- kinds 0 and 1: a rectangle placed by the object's anchor; flipped objects use the second
   scale pair and grow downwards ---- */

static void rect_on_screen(gaddr ob, int16_t *X0, int16_t *X1, int16_t *Y0, int16_t *Y1) {
    int flip = *B(ob + OB_FLIP_Y) != 0;
    int16_t x = S16(ob + OB_X), y = S16(ob + OB_Y);
    if (!flip) y = (int16_t)(0xF0 - y);
    uint8_t anchor = *B(ob + OB_ANCHOR);
    if (anchor != 0) {
        gaddr rec = *W(ANCHORS + anchor * 4u);
        x = (int16_t)(x - S16(rec + 18));
        y = (int16_t)(y + S16(rec + 22));
    }
    int16_t x0 = (int16_t)(x + S16(ob + OB_LEFT)), x1 = (int16_t)(x0 + S16(ob + OB_WIDTH));
    int16_t y0 = flip ? (int16_t)(y + S16(ob + OB_TOP)) : (int16_t)(y - S16(ob + OB_TOP));
    int16_t y1 = (int16_t)(y0 + S16(ob + OB_HEIGHT));
    float sx = F(flip ? SCALE_X + 8 : SCALE_X), sy = F(flip ? SCALE_Y + 8 : SCALE_Y);
    *X0 = to_screen(x0, sx, F(OFFSET_X)); *X1 = to_screen(x1, sx, F(OFFSET_X));
    *Y0 = to_screen(y0, sy, F(OFFSET_Y)); *Y1 = to_screen(y1, sy, F(OFFSET_Y));
}

/* corner colours: the object's corners 0 - 3 are top-left, top-right, bottom-right, bottom-left;
   vertices go top-left, bottom-left, top-right, bottom-right */
static const uint8_t CORNER_OF_VERTEX[4] = { 0, 3, 1, 2 };

/* Kind 0: a plain rectangle, colour per corner. Vertices at frame + 16, 12 bytes each: x, y, depth,
   colour (+8). */
void widescreen_plain_adjust(gaddr ob, int *left, int *right);   /* WIDE NATIVE: extensions/widescreen.c */
int widescreen_plain_halves(gaddr ob);                             /* WIDE NATIVE: extensions/widescreen.c */
static void draw_plain(Cpu *c, gaddr ob, gaddr frame) {
    int16_t X0, X1, Y0, Y1;
    rect_on_screen(ob, &X0, &X1, &Y0, &Y1);
    if (rt_widescreen) {   /* WIDE NATIVE: some are drawn wider or moved (widescreen.c); only the drawing */
        int l, r;
        widescreen_plain_adjust(ob, &l, &r);
        X0 = (int16_t)(X0 + l); X1 = (int16_t)(X1 + r);
    }
    /* WIDE NATIVE: a rectangle across the whole 4:3 picture is carried on to the screen's sides by the
       renderer (platform/ge_soft.c, wide_margins_rect); one that must stop where it is drawn (the profile
       screen's text box, widescreen_plain_halves) goes in two halves, neither across the picture */
    int halves = rt_widescreen && widescreen_plain_halves(ob);
    int16_t mid = (int16_t)(X0 + (X1 - X0) / 2);
    for (int part = 0; part < (halves ? 2 : 1); part++) {
        int16_t L = halves && part ? mid : X0, R = halves && !part ? mid : X1;
        gaddr v = frame + 16;
        const int16_t xy[4][2] = { { L, Y0 }, { L, Y1 }, { R, Y0 }, { R, Y1 } };
        uint16_t z = *H(DEPTHS + *W(DRAW_STATE + 44) * 2u);
        for (int i = 0; i < 4; i++) {
            *H(v + i * 12 + 0) = (uint16_t)xy[i][0];
            *H(v + i * 12 + 2) = (uint16_t)xy[i][1];
            *H(v + i * 12 + 4) = z;
            *W(v + i * 12 + 8) = corner_colour(ob, CORNER_OF_VERTEX[i]);
        }
        CALL3(f_089E10D8, v, 4, *B(ob + OB_ALPHA) != 0xFF);
    }
}

/* ---- kind 1: a textured rectangle ---- */

/* The vertices at frame + 32, 16 bytes each: x, y, depth, u, v, colour (+12). Corners in the order
   top-left, bottom-left, top-right, bottom-right. */
static void draw_textured(Cpu *c, gaddr ob, gaddr frame) {
    CALL1(f_089E0CF4, *W(TEXTURES + *B(ob + OB_TEXTURE) * 4u));
    CALL1(f_089E0EA4, *W(ob + OB_PALETTE));

    int16_t X0, X1, Y0, Y1;
    rect_on_screen(ob, &X0, &X1, &Y0, &Y1);

    gaddr v = frame + 32;
    const int16_t xy[4][2] = { { X0, Y0 }, { X0, Y1 }, { X1, Y0 }, { X1, Y1 } };
    uint16_t z = *H(DEPTHS + *W(DRAW_STATE + 44) * 2u);
    for (int i = 0; i < 4; i++) {
        *H(v + i * 16 + 0) = (uint16_t)xy[i][0];
        *H(v + i * 16 + 2) = (uint16_t)xy[i][1];
        *H(v + i * 16 + 4) = z;
    }
    /* texture coordinates: u from OB_UV (+0 left, +2 right), v from OB_UV2 (+0 top, +2 bottom);
       a rotated object gives each corner its own pair */
    if (*B(ob + OB_KIND) & KIND_ROTATED_UV) {
        static const uint8_t u_of[4] = { OB_UV, OB_UV + 2, OB_UV_ROT, OB_UV_ROT + 2 };
        static const uint8_t v_of[4] = { OB_UV2, OB_UV2 + 2, OB_UV2_ROT, OB_UV2_ROT + 2 };
        for (int i = 0; i < 4; i++) { *H(v + i * 16 + 6) = *H(ob + u_of[i]); *H(v + i * 16 + 8) = *H(ob + v_of[i]); }
    } else {
        for (int i = 0; i < 4; i++) {
            *H(v + i * 16 + 6) = *H(ob + OB_UV + (i >> 1) * 2);
            *H(v + i * 16 + 8) = *H(ob + OB_UV2 + (i & 1) * 2);
        }
    }
    for (int i = 0; i < 4; i++) *W(v + i * 16 + 12) = corner_colour(ob, CORNER_OF_VERTEX[i]);

    if ((int8_t)*B(ob + OB_GE_MODE) != 0) CALL1(f_089E0C4C, 1);
    uint32_t blend = *B(ob + OB_ALPHA_2) != 0 || *B(ob + OB_ALPHA) != 0xFF;
    f_089E1438(c);
    uint32_t flags = RESULT;
    CALL5(f_089E1950, v, 4, flags, blend, (uint32_t)(int32_t)(int8_t)*B(ob + OB_EFFECT));
    if ((int8_t)*B(ob + OB_GE_MODE) != 0) CALL1(f_089E0C4C, 0);
}

/* ---- kind 2: parts ---- */

/* One part (+0 x, +2 y, +4 image, +8 nonzero on the last) into the stack object, moved dx across:
   the image gives +0 width, +2 height, +4 palette, +8 / +10 / +12 / +14 texture coordinates. */
static void set_part(gaddr tmp, gaddr ob, gaddr part, int32_t dx) {
    gaddr image = *W(part + 4);
    *H(tmp + OB_X) = (uint16_t)(S16(ob + OB_X) + S16(part + 0) + dx);
    *H(tmp + OB_Y) = (uint16_t)(S16(ob + OB_Y) + S16(part + 2));
    *H(tmp + OB_TOP) = 0;
    *H(tmp + OB_LEFT) = 0;
    *W(tmp + OB_PALETTE) = *W(image + 4);
    *H(tmp + OB_WIDTH) = *H(image + 0);
    *H(tmp + OB_HEIGHT) = *H(image + 2);
    *H(tmp + OB_UV) = *H(image + 8);
    *H(tmp + OB_UV2) = *H(image + 10);
    *H(tmp + OB_UV + 2) = *H(image + 12);
    *H(tmp + OB_UV2 + 2) = *H(image + 14);
}

/* WIDE NATIVE: a kind-2 object whose parts repeat across (the same image again one width on: the
   menus' tiled ALPHA-logo backdrop, 256 x 256 tiles from x 0 to 768) but stop short of the 16:9
   picture's sides (x -48 or 432 on the screen) gets more copies of its end columns until they
   reach them. The objects that already reach (the menus' scrolling bands) are left alone. */
#define WIDE_SIDE 48
static void wide_more_parts(Cpu *c, gaddr ob, gaddr tmp, gaddr first, uint32_t count) {
    int32_t lo = 0x7FFFFFFF, hi = -0x7FFFFFFF, repeats = 0;
    for (uint32_t i = 0; i < count; i++) {
        gaddr p = first + i * 12;
        int32_t x = S16(p), w = *H(*W(p + 4));
        if (x < lo) lo = x;
        if (x + w > hi) hi = x + w;
        for (uint32_t j = 0; j < count; j++) {
            gaddr q = first + j * 12;
            if (S16(q) == x + w && S16(q + 2) == S16(p + 2) && *W(q + 4) == *W(p + 4)) repeats = 1;
        }
    }
    if (!repeats) return;
    for (uint32_t i = 0; i < count; i++) {
        gaddr p = first + i * 12;
        int32_t x = S16(p), w = *H(*W(p + 4));
        if (w <= 0) continue;
        int16_t X0, X1, Y0, Y1;
        if (x == lo) {
            for (int k = 1; k <= 4; k++) {
                set_part(tmp, ob, p, -k * w);
                rect_on_screen(tmp, &X0, &X1, &Y0, &Y1);
                if (X1 <= -WIDE_SIDE) break;
                CALL1(f_0881032C, tmp);
            }
        }
        if (x + w == hi) {
            for (int k = 1; k <= 4; k++) {
                set_part(tmp, ob, p, k * w);
                rect_on_screen(tmp, &X0, &X1, &Y0, &Y1);
                if (X0 >= 384 + WIDE_SIDE) break;
                CALL1(f_0881032C, tmp);
            }
        }
    }
}

/* The object's parts (OB_PARTS: 12 bytes each), drawn last to first, each as a kind-1 object made on
   the stack from the object and the part's image. Only these fields of the stack object are written;
   the rest is whatever the stack held, as in the original. */
static void draw_parts(Cpu *c, gaddr ob, gaddr frame) {
    gaddr part = *W(ob + OB_PARTS), first = part;
    uint32_t count = 0;
    while (*H(part + 8) == 0) { part += 12; count++; }
    count++;

    gaddr tmp = frame + 16;
    static const uint8_t copied[] = {
        OB_TEXTURE, OB_KIND, OB_FLIP_Y, OB_ANCHOR, OB_ALPHA, OB_ALPHA_2, OB_GE_MODE,
        OB_RED, OB_RED + 1, OB_RED + 2, OB_RED + 3, OB_GREEN, OB_GREEN + 1, OB_GREEN + 2, OB_GREEN + 3,
        OB_BLUE, OB_BLUE + 1, OB_BLUE + 2, OB_BLUE + 3,
    };
    for (size_t i = 0; i < sizeof copied; i++) *B(tmp + copied[i]) = *B(ob + copied[i]);

    uint32_t n = count;
    for (; count != 0; count--, part -= 12) {
        set_part(tmp, ob, part, 0);
        CALL1(f_0881032C, tmp);
    }
    if (rt_widescreen) wide_more_parts(c, ob, tmp, first, n);
}

SFA_FUNC(0880F4FC, game_draw_plain)    { frame_alloc(c, 0x50); draw_plain(c, ARG(0), frame_at(c, 0)); frame_free(c, 0x50); }
SFA_FUNC(0881032C, game_draw_textured) { frame_alloc(c, 0x70); draw_textured(c, ARG(0), frame_at(c, 0)); frame_free(c, 0x70); }
SFA_FUNC(08810754, game_draw_parts)    { frame_alloc(c, 0xC0); draw_parts(c, ARG(0), frame_at(c, 0)); frame_free(c, 0xC0); }


void f_089E0F0C(Cpu *c);

/* (a): a sprite quad to 0x089E0F0C: the corners from +6/+10 (+10 flipped from 0xF0 unless
 * +89) with +12/+14 and +24/+26, scaled and moved by the 0x08E759E8/0x08E759EC scales and
 * 0x08E75A04/0x08E75A0C offsets, the four colours from the +36..+39/+42..+45/+48..+51 bytes with
 * +136 alpha, and the 0x08AE03B8 texture by 0x08AD9320's +44. */
SFA_FUNC(08810128, sprite_quad_draw) {
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1), t2 = get_reg(c, R_T2), t3 = get_reg(c, R_T3);
    frame_alloc(c, 0x50);
    ARG(1) = frame_at(c, 0x20);
    ARG(2) = frame_at(c, 0x30);
    *W(frame_at(c, 16)) = ARG(1);
    *W(frame_at(c, 20)) = ARG(2);
    ARG(1) = 4;
    *W(frame_at(c, 24)) = 0;
    *W(frame_at(c, 28)) = 4;
    t0 = set_reg(c, R_T0, *B(ARG(0) + 89));
    ARG(2) = (uint32_t)S16(ARG(0) + 6);
    ARG(1) = (uint32_t)S16(ARG(0) + 10);
    frame_keep_ra(c, 64);
    ARG(3) = 0x08AD9320u;
    if (t0 == 0) {
        t0 = set_reg(c, R_T0, 0xF0);
        ARG(1) = (uint32_t)(int32_t)(int16_t)(t0 - ARG(1));
    }
    t0 = set_reg(c, R_T0, (uint32_t)S16(ARG(0) + 12));
    t1 = set_reg(c, R_T1, (uint32_t)S16(ARG(0) + 24));
    ARG(2) = (uint32_t)(int32_t)(int16_t)(ARG(2) + t0);
    t0 = set_reg(c, R_T0, (uint32_t)S16(ARG(0) + 14));
    t0 = set_reg(c, R_T0, ARG(2) + t0);
    c->f[12] = ARG(2);
    FSET(c, 12, (float)(int32_t)c->f[12]);
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
    ARG(2) = (uint32_t)(int32_t)(int16_t)t0;
    c->f[13] = ARG(2);
    ARG(1) -= t1;
    FSET(c, 13, (float)(int32_t)c->f[13]);
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
    t1 = set_reg(c, R_T1, (uint32_t)S16(ARG(0) + 26));
    ARG(2) = 0x08E70000u;
    c->f[14] = *W(0x08E759E8u);
    ARG(1) = (uint32_t)(int32_t)(int16_t)ARG(1);
    t0 = set_reg(c, R_T0, ARG(1) + t1);
    c->f[15] = ARG(1);
    FSET(c, 12, FS(c, 12) * FS(c, 14));
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
    FSET(c, 13, FS(c, 13) * FS(c, 14));
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
    c->f[16] = *W(0x08E75A04u);
    FSET(c, 15, (float)(int32_t)c->f[15]);
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
    t0 = set_reg(c, R_T0, (uint32_t)(int32_t)(int16_t)t0);
    ARG(1) = 0x08E70000u;
    FSET(c, 12, FS(c, 12) + FS(c, 16));
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
    FSET(c, 13, FS(c, 13) + FS(c, 16));
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
    c->f[17] = *W(0x08E759ECu);
    c->f[19] = t0;
    FSET(c, 14, FS(c, 15) * FS(c, 17));
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
    c->f[18] = *W(0x08E75A0Cu);
    c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 12));
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
    FSET(c, 16, (float)(int32_t)c->f[19]);
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
    c->f[13] = (uint32_t)CVT_TRUNC(c, FS(c, 13));
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
    FSET(c, 14, FS(c, 14) + FS(c, 18));
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
    ARG(2) = c->f[12];
    FSET(c, 15, FS(c, 16) * FS(c, 17));
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
    *H(frame_at(c, 44)) = (uint16_t)ARG(2);
    *H(frame_at(c, 32)) = (uint16_t)ARG(2);
    ARG(2) = c->f[13];
    *H(frame_at(c, 40)) = (uint16_t)ARG(2);
    c->f[14] = (uint32_t)CVT_TRUNC(c, FS(c, 14));
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
    FSET(c, 15, FS(c, 15) + FS(c, 18));
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
    *H(frame_at(c, 36)) = (uint16_t)ARG(2);
    t1 = set_reg(c, R_T1, c->f[14]);
    c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 15));
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
    *H(frame_at(c, 38)) = (uint16_t)t1;
    *H(frame_at(c, 34)) = (uint16_t)t1;
    t2 = set_reg(c, R_T2, c->f[12]);
    *H(frame_at(c, 46)) = (uint16_t)t2;
    *H(frame_at(c, 42)) = (uint16_t)t2;
    t0 = set_reg(c, R_T0, (uint32_t)*B(ARG(0) + 136) << 24);
    for (int i = 0; i < 4; i++) {
        t1 = set_reg(c, R_T1, (uint32_t)*B(ARG(0) + 36 + i) << 16);
        t2 = set_reg(c, R_T2, (uint32_t)*B(ARG(0) + 42 + i) << 8);
        t3 = set_reg(c, R_T3, *B(ARG(0) + 48 + i));
        ARG(2) = t0 | t1 | t2 | t3;
        *W(frame_at(c, 48) + 4 * i) = ARG(2);
    }
    ARG(2) = t1 | t2;
    t3 = set_reg(c, R_T3, *B(ARG(0) + 45));
    ARG(0) = *W(ARG(3) + 44);
    ARG(1) = 0x08AE03B8u;
    ARG(0) += ARG(0);
    ARG(1) = ARG(0) + ARG(1);
    ARG(2) = *H(ARG(1));
    ARG(0) = frame_at(c, 0x10);
    c->f[12] = ARG(2);
    ARG(1) = 4;
    ARG(2) = 0x40;
    FSET(c, 12, (float)(int32_t)c->f[12]); call(c, f_089E0F0C, 0x08810320u);
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
    frame_take_ra(c, 64);
    frame_free(c, 0x50);
}



#define FLIP_SCALE_X 0x08E759F0u
#define FLIP_SCALE_Y 0x08E759F4u
#define OFF_X   0x08E75A04u
#define OFF_Y   0x08E75A0Cu

void f_089E0F0C(Cpu *c);
void f_089E12F0(Cpu *c);
void f_089E141C(Cpu *c);

static float fword(uint32_t a) { float f; uint32_t w = *W(a); memcpy(&f, &w, 4); return f; }

static uint32_t fbits_of(float f) { uint32_t w; memcpy(&w, &f, 4); return w; }

/* A screen coordinate as the original works it: (float)v, times the scale, plus the offset,
 * truncated (each step a single-precision operation of its own). */
static uint32_t to_screen_tails624(Cpu *c, int32_t v, uint32_t scale, uint32_t off) {
    float t = (float)v;
    t = t * fword(scale);
    t = t + fword(off);
    return (uint32_t)CVT_TRUNC(c, t);
}

static uint32_t sx_tails624(Cpu *c, int32_t v) { return to_screen_tails624(c, v, FLIP_SCALE_X, OFF_X); }

static uint32_t sy_tails624(Cpu *c, int32_t v) { return to_screen_tails624(c, v, FLIP_SCALE_Y, OFF_Y); }

/* a point (x, y) into the halfword pair at a */
static void put_point(Cpu *c, uint32_t a, int32_t x, int32_t y) {
    *H(a) = (uint16_t)sx_tails624(c, x);
    *H(a + 2) = (uint16_t)sy_tails624(c, y);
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
    gaddr sp = frame_alloc(c, 0x110);
    uint32_t x = ARG(0);
    *W(sp + 232) = get_s(c, 1);
    *W(sp + 204) = c->f[20];
    *W(sp + 236) = get_s(c, 2);
    *W(sp + 240) = get_s(c, 3);
    *W(sp + 176) = x;
    *W(sp + 248) = get_s(c, 5);
    *W(sp + 252) = get_s(c, 6);
    *W(sp + 244) = get_s(c, 4);
    *W(sp + 256) = get_s(c, 7);
    *W(sp + 260) = get_reg(c, R_S8);
    *W(sp + 228) = get_s(c, 0);
    *W(sp + 208) = c->f[22];
    *W(sp + 212) = c->f[24];
    *W(sp + 216) = c->f[26];
    *W(sp + 220) = c->f[28];
    *W(sp + 224) = c->f[30];
    *W(sp + 264) = return_address(c);
    int32_t bx = S16(x + 6), by = S16(x + 10);
    set_s(c, 1, (uint32_t)bx);
    set_s(c, 2, (uint32_t)by);
    FSET(c, 20, (float)bx);

    /* the pentagon frame */
    put_point(c, sp + 72, bx, by - 25);
    put_point(c, sp + 76, bx + 13, by - 7);
    put_point(c, sp + 80, bx + 8, by + 20);
    put_point(c, sp + 84, bx - 8, by + 20);
    put_point(c, sp + 88, bx - 13, by - 7);
    set_s(c, 4, 0x80C0C0C0u);
    for (uint32_t k = 92; k <= 108; k += 4) *W(sp + k) = get_s(c, 4);
    *W(sp + 56) = sp + 72;
    *W(sp + 60) = sp + 92;
    *W(sp + 64) = 0;
    *W(sp + 68) = 5;
    /* the saved registers as the original has them at each call (its callees keep them) */
    set_s(c, 3, set_s(c, 5, set_s(c, 6, set_s(c, 7, 0x08E70000u))));
    set_reg(c, R_S8, 0x08AD9320u);
    set_s(c, 0, 0x08AE03B8u);
    *W(sp + 180) = get_s(c, 0);
    layer_depth(c);
    ARG(0) = sp + 0x38; ARG(1) = 5; ARG(2) = 0;
    call(c, f_089E0F0C, 0x0880FA08u);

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
    for (uint32_t k = 152; k <= 172; k += 4) *W(sp + k) = get_s(c, 4);
    *W(sp + 112) = sp + 0x80;
    *W(sp + 116) = sp + 0x98;
    *W(sp + 120) = 0;
    *W(sp + 124) = 6;
    set_s(c, 4, *W(sp + 180));
    layer_depth(c);
    ARG(0) = sp + 0x70; ARG(2) = 1; ARG(1) = 6;
    call(c, f_089E12F0, 0x0880FBA0u);

    /* the four gradient triangles: the centre (colour 0) and two corners each */
    set_s(c, 0, *W(sp + 176));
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
    ARG(3) = *B(x + 43);
    set_reg(c, R_T0, *B(x + 48));
    set_reg(c, R_T1, sy_tails624(c, by + S16(x + 26)));
    set_s(c, 7, alpha);
    layer_depth(c);
    set_s(c, 4, sp + 0x10);
    ARG(0) = get_s(c, 4); ARG(1) = 3; ARG(2) = 0x60;
    call(c, f_089E141C, 0x0880FD08u);
    put_point(c, sp + 36, bx + S16(x + 16), by + S16(x + 28));
    *W(sp + 48) = gem_colour(x, alpha, 2);
    *W(sp + 196) = get_reg(c, R_S8);
    set_reg(c, R_S8, *W(sp + 180));
    layer_depth(c);
    ARG(0) = get_s(c, 4); ARG(2) = 0x60; ARG(1) = 3;
    call(c, f_089E141C, 0x0880FDB8u);
    put_point(c, sp + 40, bx + S16(x + 18), by + S16(x + 30));
    *W(sp + 52) = gem_colour(x, alpha, 3);
    *W(sp + 200) = get_s(c, 7);
    set_s(c, 7, *W(sp + 196));
    layer_depth(c);
    ARG(0) = get_s(c, 4); ARG(1) = 3; ARG(2) = 0x60;
    call(c, f_089E141C, 0x0880FE68u);
    put_point(c, sp + 36, bx + S16(x + 20), by + S16(x + 32));
    set_s(c, 6, *W(sp + 200));
    *W(sp + 48) = gem_colour(x, get_s(c, 6), 4);
    layer_depth(c);
    ARG(0) = get_s(c, 4); ARG(1) = 3; ARG(2) = 0x60;
    call(c, f_089E141C, 0x0880FF14u);
    put_point(c, sp + 40, bx + S16(x + 12), by + S16(x + 24));
    set_s(c, 1, set_s(c, 2, 0x08E70000u));
    *W(sp + 52) = gem_colour(x, get_s(c, 6), 0);
    layer_depth(c);
    ARG(0) = get_s(c, 4); ARG(1) = 3; ARG(2) = 0x60;
    call(c, f_089E141C, 0x0880FFC0u);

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
    ARG(2) = 0xFFFFFFFFu;
    for (uint32_t k = 92; k <= 108; k += 4) *W(sp + k) = ARG(2);
    /* f0 as the original leaves it: (bx + 17) scaled and offset, before its truncation */
    {
        float t = fword(sp + 184);
        t = t * fword(FLIP_SCALE_X);
        t = t + fword(OFF_X);
        FSET(c, 0, t);
    }
    layer_depth(c);
    ARG(2) = 0; ARG(0) = sp + 0x38; ARG(1) = 5;
    call(c, f_089E0F0C, 0x088100E0u);

    c->f[20] = *W(sp + 204);
    c->f[22] = *W(sp + 208);
    c->f[24] = *W(sp + 212);
    c->f[26] = *W(sp + 216);
    c->f[28] = *W(sp + 220);
    c->f[30] = *W(sp + 224);
    set_s(c, 0, *W(sp + 228));
    set_s(c, 1, *W(sp + 232));
    set_s(c, 2, *W(sp + 236));
    set_s(c, 3, *W(sp + 240));
    set_s(c, 4, *W(sp + 244));
    set_s(c, 5, *W(sp + 248));
    set_s(c, 6, *W(sp + 252));
    set_s(c, 7, *W(sp + 256));
    set_reg(c, R_S8, *W(sp + 260));
    set_return_address(c, *W(sp + 264));
    frame_free(c, 0x110);
}
