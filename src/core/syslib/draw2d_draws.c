/* The 2D library's draws (docs/PSP_PROGRAM_MAP.md, "The 2D library"): each builds a 28- or 12-byte
 * record and its vertices in the frame's arena (0x089E40C0) and queues it by depth (0x089E44EC), to be
 * sent in depth order when the frame ends.
 *
 * Vertices go from the game's 4:3 picture to the library's: x + 48, y - 8. Colours go from the game's
 * ABGR to the library's ARGB (red and blue swapped).
 *
 * A textured draw's record (28 bytes): +0 vertices (16 bytes each: +0 u, +2 v, +4 colour, +8 x, +10 y),
 * +4 the palette's entries (0x09525E08's base + 2 × 16 × the texture's palette number), +8 the
 * texture's pixels, +12 the caller's blend (or flags), +16 the count, +20 / +22 the texture's size,
 * +24 the pixel kind's group (below), +25, +26 the caller's effect.
 */
#include "../decomp.h"

#include "../guest_mem.h"

void f_089E40C0(Cpu *c);   /* the frame's arena: n bytes (a0), answers where */
void f_089E44EC(Cpu *c);   /* a record queued: a0 depth, a1 record, a2 its kind (0 flat, 1 textured, 2 quads) */

#define TEXTURES   0x08B0C334u   /* 24 bytes each: +0 pixels, +20 its info */
#define TEX_CUR    0x08B2333Cu   /* the descriptor picked (draw2d.c): +8 the texture's number, -1 none */
#define PAL_BASE   0x09525E08u   /* u32: where the palette entries live */
#define TEXTURED   0x80000000u   /* 0x089E1618's flags: drawn with the texture picked (otherwise colours only) */

/* info: +4 its palette's number, +24 the pixel kind (bits 24 - 31) and more (16 - 23), +36 / +40 its size */
enum { INFO_PALETTE = 4, INFO_KIND = 24, INFO_W = 36, INFO_H = 40 };

static uint32_t argb(uint32_t abgr) {
    return (abgr & 0xFF000000u) | (abgr & 0xFF0000u) >> 16 | (abgr & 0xFF00u) | (abgr & 0xFFu) << 16;
}
static gaddr arena(Cpu *c, uint32_t bytes) { return CALL1(f_089E40C0, bytes); }

/* The group the texture's pixel kind falls in: 0 for kinds 5 - 6, 1 for 7 - 8, otherwise 2, or 3 when
   bit 16 of the info's +24 is set. */
static uint8_t kind_group(uint32_t info24) {
    int32_t kind = (int32_t)(info24 >> 24 & 0xFF);
    if (kind == 5 || kind == 6) return 0;
    if (kind == 7 || kind == 8) return 1;
    return (info24 >> 16 & 1) ? 3 : 2;
}

/* The texture's part of a textured record. */
static void textured(gaddr rec, gaddr tex) {
    gaddr info = *W(tex + 20);
    uint32_t palette = (*W(info + INFO_PALETTE) << 4) & 0xFFFF;
    *W(rec + 4) = *W(PAL_BASE) + palette * 2u;
    *W(rec + 8) = *W(tex);
    *H(rec + 20) = (uint16_t)*W(info + INFO_W);
    *H(rec + 22) = (uint16_t)*W(info + INFO_H);
    *B(rec + 24) = kind_group(*W(info + INFO_KIND));
}

/* ---- 0x089E1950: textured vertices (a0 vertices of 16 bytes: +0 x, +2 y, +4 the depth (first
   vertex's low byte), +6 u, +8 v, +12 colour; a1 count; a2 texture; a3 blend; t0 effect), queued as
   kind 1 */
SFA_FUNC(089E1950, draw2d_textured) {
    gaddr in = ARG(0);
    uint32_t n = ARG(1), blend = ARG(3), effect = c->r[8];   /* read before the calls overwrite them */
    gaddr tex = TEXTURES + ARG(2) * 24u;
    gaddr rec = arena(c, 0x1C), out = arena(c, n << 4);
    *W(rec) = out;
    for (uint32_t i = 0; i < n; i++) {
        gaddr s = in + i * 16u, d = out + i * 16u;
        *H(d + 8) = (uint16_t)(S16(s) + 0x30);
        *H(d + 10) = (uint16_t)(S16(s + 2) - 8);
        *W(d + 4) = argb(*W(s + 12));
        *H(d) = *H(s + 6);
        *H(d + 2) = *H(s + 8);
    }
    textured(rec, tex);
    *W(rec + 12) = blend;
    *W(rec + 16) = n;
    *B(rec + 25) = 0;
    *B(rec + 26) = (uint8_t)effect;
    RETURN(CALL3(f_089E44EC, *H(in + 4) & 0xFF, rec, 1));
}

/* ---- 0x089E10D8: flat vertices (a0 vertices of 12 bytes: +0 x, +2 y, +4 the depth (first vertex's low
   byte), +8 colour; a1 count; a2 the record's +8), as a 12-byte record {vertices (12 bytes: +0 colour,
   +4 x, +6 y), count, a2}, queued as kind 0 */
SFA_FUNC(089E10D8, draw2d_flat) {
    gaddr in = ARG(0);
    uint32_t n = ARG(1), extra = ARG(2);
    gaddr rec = arena(c, 0xC), out = arena(c, n * 12u);
    *W(rec) = out;
    for (uint32_t i = 0; i < n; i++) {
        gaddr s = in + i * 12u, d = out + i * 12u;
        *H(d + 4) = (uint16_t)(S16(s) + 0x30);
        *H(d + 6) = (uint16_t)(S16(s + 2) - 8);
        *W(d) = argb(*W(s + 8));
    }
    *W(rec + 4) = n;
    *W(rec + 8) = extra;
    RETURN(CALL3(f_089E44EC, *H(in + 4) & 0xFF, rec, 0));
}

/* ---- 0x089E1618: a quad list (a0 {+0 places (x, y), +4 colours, +8 texel places (u, v), +12 count};
   a2 flags; f12 the depth, cut to an integer and its low byte kept), queued as kind 2. With bit 31 of
   the flags, textured from the descriptor picked (nothing at all while it has no texture, -1);
   without, colours only, the texture's fields 0. */
SFA_FUNC(089E1618, draw2d_quads) {
    gaddr list = ARG(0);
    uint32_t flags = ARG(2);
    float depth = FS(c, 12);
    gaddr pos = *W(list), colour = *W(list + 4), uv = *W(list + 8);
    if (flags & TEXTURED) {
        uint32_t texture = *W(TEX_CUR + 8);
        if (texture == 0xFFFFFFFFu) return;
        uint32_t z = (uint32_t)CVT_TRUNC(c, depth) & 0xFF;
        gaddr tex = TEXTURES + texture * 24u;
        gaddr rec = arena(c, 0x1C), out = arena(c, *W(list + 12) << 4);
        *W(rec) = out;
        for (uint32_t i = 0; i < *W(list + 12); i++, pos += 4, colour += 4, uv += 4, out += 16) {
            *H(out + 8) = (uint16_t)(S16(pos) + 0x30);
            *H(out + 10) = (uint16_t)(S16(pos + 2) - 8);
            *W(out + 4) = argb(*W(colour));
            *H(out) = *H(uv);
            *H(out + 2) = *H(uv + 2);
        }
        textured(rec, tex);
        *W(rec + 12) = flags;
        *W(rec + 16) = *W(list + 12);
        *B(rec + 25) = 0;
        *B(rec + 26) = 0;
        RETURN(CALL3(f_089E44EC, z, rec, 2));
        return;
    }
    gaddr rec = arena(c, 0x1C), out = arena(c, *W(list + 12) << 4);
    uint32_t z = (uint32_t)CVT_TRUNC(c, depth) & 0xFF;
    *W(rec) = out;
    for (uint32_t i = 0; i < *W(list + 12); i++, pos += 4, colour += 4, out += 16) {
        *H(out + 8) = (uint16_t)(S16(pos) + 0x30);
        *H(out + 10) = (uint16_t)(S16(pos + 2) - 8);
        *W(out + 4) = argb(*W(colour));
        *H(out) = 0;
        *H(out + 2) = 0;
    }
    *W(rec + 4) = 0;
    *W(rec + 8) = 0;
    *W(rec + 12) = flags;
    *H(rec + 20) = 0;
    *W(rec + 16) = *W(list + 12);
    *H(rec + 22) = 0;
    *B(rec + 24) = 0; *B(rec + 25) = 0; *B(rec + 26) = 0;
    RETURN(CALL3(f_089E44EC, z, rec, 2));
}

/* ---- the frame's pool and list, and a strip of 256 by 32 ---- */

#define FRAME_TURN     0x08E65C64u   /* u8: the frame's pool and list in use */
#define FRAME_USED     0x08E65C44u   /* u32: bytes taken from the pool */
#define FRAME_POOLS_2D 0x08D95C40u   /* 0x60000 bytes a turn */
#define FRAME_LIST_N   0x08E65C40u   /* u16: records in the list */
#define FRAME_LISTS    0x08E55C40u   /* 0x8000 bytes a turn: 8 bytes a record */
#define BLEND_BY_KIND  0x08AD7E70u   /* u32 by kind */

/* (n): n bytes, rounded up to 16, from the frame's pool. */
SFA_FUNC(089E40C0, frame_pool_take) {
    uint32_t n = ARG(0), used = *W(FRAME_USED);
    uint32_t blocks = (n >> 4) + ((n & 0xF) != 0);
    *W(FRAME_USED) = used + (blocks << 4);
    RETURN(FRAME_POOLS_2D + (uint32_t)*B(FRAME_TURN) * 0x60000 + used);
}

/* (depth, record, b): a draw record entered in the frame's list: the record, b and the depth. */
SFA_FUNC(089E44EC, frame_list_enter) {
    uint32_t depth = ARG(0) & 0xFF, b = ARG(2) & 0xFF;
    gaddr at = ((uint32_t)*B(FRAME_TURN) << 15) + ((uint32_t)*H(FRAME_LIST_N) << 3) + FRAME_LISTS;
    *W(at) = ARG(1);
    *H(at + 4) = (uint16_t)b;
    *H(at + 6) = (uint16_t)depth;
    *H(FRAME_LIST_N) = (uint16_t)(*H(FRAME_LIST_N) + 1);
}

/* (depth, x, y, texture, kind): a strip of 256 by 32 drawn at (x + 0x30, y - 8): a textured record and
   its four corners from the frame's pool, the blend the kind names, entered under the depth. Nothing
   without a texture. */
SFA_FUNC(089E4F94, strip_256x32_draw) {
    uint32_t depth = ARG(0), x = ARG(1), y = ARG(2), tex = ARG(3), kind = c->r[8];
    if (tex == 0) return;
    ARG(0) = 0x1C; f_089E40C0(c);
    gaddr rec = c->r[2];
    ARG(0) = 0x40; f_089E40C0(c);
    gaddr v = c->r[2];
    *W(rec) = v;
    for (uint32_t i = 0; i < 4; i++, v += 0x10) {
        *H(v + 8) = (uint16_t)(x + ((i & 1) ? 0x130 : 0x30));
        *H(v + 10) = (uint16_t)(y + ((i & 2) ? 0x18 : 0xFFFFFFF8u));
        *W(v + 4) = 0xFFFFFFFFu;
        *H(v) = (i & 1) ? 0x100 : 0;
        *H(v + 2) = (i & 2) ? 0x20 : 0;
    }
    *H(rec + 20) = 0x100;
    *H(rec + 22) = 0x20;
    *W(rec + 8) = tex;
    *W(rec + 4) = *W(BLEND_BY_KIND + (kind << 2));
    *W(rec + 12) = 0x80000000u;
    *W(rec + 16) = 4;
    *B(rec + 24) = 0;
    *B(rec + 25) = 2;
    *B(rec + 26) = 0;
    ARG(0) = depth & 0xFF; ARG(1) = rec; ARG(2) = 1; f_089E44EC(c);
}

/* ---- the frame's records drawn, and the screen, its fade and its background ---- */

#define FADE_COLOUR    0x08AD7CE0u   /* the fade's colour (ABGR) */
#define FADE_VERTICES  0x08E67128u   /* two vertices of 12 bytes */
#define SCREEN_VERTICES 0x08E67140u  /* two vertices of 16 bytes */
#define SCREEN_PICTURE 0x08D65C08u   /* u32: the picture the game drew */
#define SCREEN_BARS    0x08E65C65u   /* u8: the middle 384 only */
#define BACK_VERTICES  0x08E67164u   /* eight vertices of 12 bytes */
#define BACK_COLOURS   0x08E65C54u   /* the clear colours (draw2d.c) */
#define FORMATS        0x08AD7EA8u   /* u32 by the record's +24 */
#define PALETTE_SENT   0x08AD7EA0u   /* u32: the palette last sent */
#define PALETTE_SENT_FORMAT 0x08AD7EA4u   /* u8 */
#define PALETTE_STARTS 0x08AD7EB8u   /* u32 by the record's +25 */
#define VTX_PLAIN      0x0080011Cu   /* the vertex type: colour and position */
#define VTX_TEXTURED   0x0080011Eu   /* with texture coordinates */

void f_089E8C8C(Cpu *c);   /* (op, src, dst, fix a, fix b): the blend */
void f_089E7E8C(Cpu *c);   /* (state): off */
void f_089E7E34(Cpu *c);   /* (state): on */
void f_089E8010(Cpu *c);   /* (kind, type, count, -, vertices): drawn */
void f_089E87A8(Cpu *c); void f_089E8BC0(Cpu *c); void f_089E877C(Cpu *c); void f_089E8740(Cpu *c);
void f_089E8914(Cpu *c); void f_089E89EC(Cpu *c); void f_089E8A28(Cpu *c);
void hle_sceKernelDcacheWritebackRange(Cpu *c);

static void state_on(Cpu *c, uint32_t s) { ARG(0) = s; f_089E7E34(c); }
static void state_off(Cpu *c, uint32_t s) { ARG(0) = s; f_089E7E8C(c); }

/* The blend the plain things are drawn with: (0, 2, 3, 0, 0). */
static void blend_plain(Cpu *c) { ARG(0) = 0; ARG(1) = 2; ARG(2) = 3; ARG(3) = 0; c->r[8] = 0; f_089E8C8C(c); }

/* A record's blend by its +26: 0 plain, 1 (0, 0xA, 0xA, -1, -1). */
static void blend_by(Cpu *c, gaddr rec) {
    uint32_t blend = *B(rec + 26);
    if (blend == 0) blend_plain(c);
    else if (blend == 1) { ARG(0) = 0; ARG(1) = 0xA; ARG(2) = 0xA; ARG(3) = 0xFFFFFFFFu; c->r[8] = 0xFFFFFFFFu; f_089E8C8C(c); }
}

/* `count` vertices drawn as `kind` with the vertex type given. */
static void draw_vertices(Cpu *c, uint32_t kind, uint32_t type, uint32_t count, gaddr v) {
    ARG(0) = kind; ARG(1) = type; ARG(2) = count; ARG(3) = 0; c->r[8] = v; f_089E8010(c);
}

/* A colour with its red and blue changed over. */
static uint32_t turned(uint32_t colour) {
    return ((colour & 0xFF) << 16) | (colour & 0xFF00) | ((colour & 0x00FF0000u) >> 16) | (colour & 0xFF000000u);
}

/* A record's texture (+8, its size at +20 / +22) and format (+24); for formats 0 and 1 its palette
   (+4, starting by +25) is sent when it is not the one last sent. */
static void record_texture(Cpu *c, gaddr rec) {
    ARG(0) = 0; ARG(1) = *H(rec + 20); ARG(2) = *H(rec + 22); ARG(3) = *H(rec + 20); c->r[8] = *W(rec + 8); f_089E8914(c);
    ARG(0) = *W(FORMATS + ((uint32_t)*B(rec + 24) << 2)); ARG(1) = 0; ARG(2) = 0; ARG(3) = 0; f_089E8740(c);
    uint32_t format = *B(rec + 24);
    if (format >= 2 || (*B(PALETTE_SENT_FORMAT) == format && *W(PALETTE_SENT) == *W(rec + 4))) return;
    *W(PALETTE_SENT) = *W(rec + 4);
    *B(PALETTE_SENT_FORMAT) = *B(rec + 24);
    ARG(0) = *W(PALETTE_STARTS + ((uint32_t)*B(rec + 25) << 2)); ARG(1) = 0; ARG(2) = 0xFF; ARG(3) = 0; f_089E89EC(c);
    ARG(0) = format == 0 ? 1 : 0x10; ARG(1) = *W(rec + 4); f_089E8A28(c);
}

/* (record): a record drawn without a texture: plain blending, state 9 off and state 4 by its +8, then
   its vertices (+0, +4 of them) as a strip. */
SFA_FUNC(089E4370, record_plain_draw) {
    gaddr rec = ARG(0);
    blend_plain(c);
    state_off(c, 9);
    if (*W(rec + 8) != 0) state_on(c, 4); else state_off(c, 4);
    draw_vertices(c, 4, VTX_PLAIN, *W(rec + 4), *W(rec));
}

/* (record): a record drawn with its texture: its blend, state 9 on, its texture and palette, state 4 by
   its +12, then its vertices (+0, +16 of them) as a strip. */
SFA_FUNC(089E50D4, record_textured_draw) {
    gaddr rec = ARG(0);
    blend_by(c, rec);
    state_on(c, 9);
    record_texture(c, rec);
    if (*W(rec + 12) != 0) state_on(c, 4); else state_off(c, 4);
    draw_vertices(c, 4, VTX_TEXTURED, *W(rec + 16), *W(rec));
}

/* (record): a record drawn by its flags (+12): its blend; with the top bit its texture and palette, else
   state 9 off; state 4 by bit 0x40; its vertices as a fan (bit 0x20) or as lines. A record with no
   flags is drawn as lines with both states off. */
SFA_FUNC(089E52D4, record_flagged_draw) {
    gaddr rec = ARG(0);
    blend_by(c, rec);
    if (*W(rec + 12) == 0) {
        state_off(c, 9);
        state_off(c, 4);
        draw_vertices(c, 2, VTX_TEXTURED, *W(rec + 16), *W(rec));
        return;
    }
    if (*W(rec + 12) & 0x80000000u) { state_on(c, 9); record_texture(c, rec); }
    else state_off(c, 9);
    if (*W(rec + 12) & 0x40) state_on(c, 4); else state_off(c, 4);
    uint32_t fan = *W(rec + 12) & 0x20;
    draw_vertices(c, fan != 0 ? 5 : 2, VTX_TEXTURED, *W(rec + 16), *W(rec));
}

/* The screen's fade: its colour (red and blue changed over) at the two corners of 480 by 224, drawn with
   plain blending as a sprite. */
SFA_FUNC(089E4590, fade_draw) {
    gaddr v = FADE_VERTICES;
    uint32_t colour = turned(*W(FADE_COLOUR));
    *H(v + 4) = 0; *H(v + 6) = 0; *W(v) = colour;
    *H(v + 16) = 0x1E0; *H(v + 18) = 0xE0; *W(v + 12) = colour;
    ARG(0) = v; ARG(1) = 0x18; hle_sceKernelDcacheWritebackRange(c);
    ARG(0) = 0; ARG(1) = 1; f_089E87A8(c);
    state_off(c, 9);
    state_on(c, 4);
    blend_plain(c);
    draw_vertices(c, 6, VTX_PLAIN, 2, v);
}

/* The screen itself: the picture the game drew (a texture of 512 by 512, 256 wide in memory) put on the
   display as one sprite of 480 by 272, or with the bars on as the middle 384 of it. */
SFA_FUNC(089E4668, screen_draw) {
    gaddr v = SCREEN_VERTICES;
    uint32_t bars = *B(SCREEN_BARS);
    *H(v + 8) = 0; *H(v + 10) = 0; *W(v + 4) = 0xFFFFFFFFu;
    *H(v) = bars != 0 ? 0x30 : 0; *H(v + 2) = 0;
    *H(v + 24) = 0x1E0; *H(v + 26) = 0x110; *W(v + 20) = 0xFFFFFFFFu;
    *H(v + 16) = bars != 0 ? 0x1B0 : 0x1E0; *H(v + 18) = 0xE0;
    ARG(0) = v; ARG(1) = 0x20; hle_sceKernelDcacheWritebackRange(c);
    ARG(0) = 0; ARG(1) = 0; ARG(2) = 0x1E0; ARG(3) = 0x110; f_089E8BC0(c);
    state_off(c, 0);
    ARG(0) = 0; ARG(1) = 0; f_089E87A8(c);
    ARG(0) = 7; ARG(1) = 1; f_089E877C(c);
    ARG(0) = 1; ARG(1) = 0; ARG(2) = 0; ARG(3) = 0; f_089E8740(c);
    ARG(0) = 0; ARG(1) = 0x200; ARG(2) = 0x100; ARG(3) = 0x200; c->r[8] = *W(SCREEN_PICTURE); f_089E8914(c);
    state_on(c, 9);
    state_off(c, 4);
    blend_plain(c);
    draw_vertices(c, 6, VTX_TEXTURED, 2, v);
}

/* The screen's background: a black rectangle of 480 by 224 and, over it, the middle 384 in the four
   clear colours; two strips with plain blending and states 4 and 9 off. */
SFA_FUNC(089E5570, background_draw) {
    gaddr v = BACK_VERTICES;
    static const uint16_t XY[8][2] = { { 0, 0 }, { 0x1E0, 0 }, { 0, 0xE0 }, { 0x1E0, 0xE0 },
                                       { 0x30, 0 }, { 0x1B0, 0 }, { 0x30, 0xE0 }, { 0x1B0, 0xE0 } };
    for (uint32_t i = 0; i < 8; i++) {
        gaddr p = v + 12 * i;
        *H(p + 4) = XY[i][0];
        *H(p + 6) = XY[i][1];
        *W(p) = i < 4 ? 0xFF000000u : turned(*W(BACK_COLOURS + 4 * (i - 4)));
    }
    ARG(0) = v; ARG(1) = 0x60; hle_sceKernelDcacheWritebackRange(c);
    ARG(0) = 0; ARG(1) = 0; f_089E87A8(c);
    state_off(c, 9);
    state_off(c, 4);
    blend_plain(c);
    draw_vertices(c, 4, VTX_PLAIN, 4, v);
    draw_vertices(c, 4, VTX_PLAIN, 4, v + 0x30);
}

#include "../guest_mem.h"


void f_089E43FC(Cpu *c);
void f_089EECB8(Cpu *c);
void f_089E4408(Cpu *c); void f_089E8EE8(Cpu *c); void f_089EEC08(Cpu *c); void f_089EF4E4(Cpu *c); void f_089F0104(Cpu *c);





/* The frame's list (8 bytes an entry, 0x8000 a frame from 0x08E55C40: a record, a kind and a
   layer) is run once for each of the 24 layers in turn: every entry of the layer has its record
   handed to the routine its kind names in the table 0x08AD7EC4. The count is the word at
   0x08E65C42. A 0x30 frame keeping s0..s6. */
SFA_FUNC(089E4408, frame_list_run) {
    uint32_t sv[8];
    for (int i = 0; i < 7; i++) sv[i] = c->r[16 + i];
    sv[7] = c->r[31];
    c->r[29] -= 0x30;
    gaddr sp = c->r[29];
    for (int i = 0; i < 7; i++) *W(sp + 16 + 4 * (uint32_t)i) = sv[i];
    *W(sp + 44) = sv[7];
    f_089E43FC(c);
    c->r[16] = 0x08AD7EC4u; c->r[17] = 0x08E60000u; c->r[20] = 0x08E55C40u; c->r[21] = 0x08E60000u;
    int32_t count = *H(0x08E65C42u);
    for (uint32_t layer = 0; layer < 24; layer++) {
        c->r[22] = layer;
        gaddr e = ((uint32_t)*B(0x08E65C64u) << 15) + 0x08E55C40u;
        for (uint32_t i = 0; (int32_t)i < count; i = (i + 1) & 0xFFFF, e += 8) {
            c->r[18] = i; c->r[19] = e;
            if (*H(e + 6) == layer) {
                uint32_t fn = *W(0x08AD7EC4u + ((uint32_t)*H(e + 4) << 2));
                ARG(2) = fn;
                ARG(0) = *W(e);
                rt_call_indirect(c, fn);
            }
            count = *H(0x08E65C42u);
        }
    }
    for (int i = 0; i < 7; i++) c->r[16 + i] = sv[i];
    c->r[31] = sv[7]; c->r[29] += 0x30;
}



void f_089E40C0(Cpu *c);
void f_089E44EC(Cpu *c);

/* (vertices, count, slot, colour, r8 the layer, r9 the texture row): a textured polygon: the blend
 * mode by the slot's (0x08B0C334, 24 bytes) +20 texture's +24 word (top byte 5..6: 0, 7..8: 1, others
 * 2, or 3 with bit 0 of the next byte), a 0x1C draw command with its vertices
 * (moved +0x30 / -8, red and blue swapped, the +6 / +8 texture places), the texture's size (+36 /
 * +40), its row (0x09525E08 + 32 * row), and queued by 0x089E44EC (the first vertex's +4 low byte, 1)
 * (s0..s7, fp and ra kept at +24, 0x40 frame). */
SFA_FUNC(089E1B34, textured_polygon_queue) {
    c->r[29] -= 0x40;
    c->r[6] <<= 3;
    c->r[10] = c->r[6] + c->r[6];
    *W(c->r[29] + 48) = c->r[22];
    c->r[22] = c->r[6] + c->r[10] + 0x08B0C334u;
    *W(c->r[29] + 44) = c->r[21];
    c->r[21] = *W(c->r[22] + 20);
    *W(c->r[29] + 36) = c->r[19];
    c->r[19] = c->r[5];
    c->r[5] = *W(c->r[21] + 24);
    *W(c->r[29] + 32) = c->r[18];
    *W(c->r[29] + 52) = c->r[23];
    c->r[23] = ARG(0);
    c->r[18] = 0xFF000000u;
    *W(c->r[29] + 28) = c->r[17];
    ARG(0) = (c->r[5] & c->r[18]) >> 24;
    c->r[17] = 0xFF0000;
    c->r[5] &= c->r[17];
    *W(c->r[29] + 56) = c->r[30];
    c->r[30] = (c->r[9] << 4) & 0xFFFF;
    ARG(0) &= 0xFF;
    c->r[5] = (c->r[5] >> 16) & 0xFF;
    *W(c->r[29] + 16) = c->r[8];
    c->r[6] = (int32_t)ARG(0) < 7;
    *W(c->r[29] + 24) = c->r[16];
    *W(c->r[29] + 40) = c->r[20];
    *W(c->r[29] + 60) = c->r[31];
    *W(c->r[29] + 20) = c->r[7];
    int check = 0;
    if (c->r[6] != 0) {
        ARG(0) = (int32_t)ARG(0) < 5;
        c->r[20] = 2;
        if (ARG(0) != 0) check = 1; else c->r[20] = 0;
    } else {
        ARG(0) = (int32_t)ARG(0) < 9;
        c->r[20] = 2;
        if (ARG(0) == 0) check = 1; else c->r[20] = 1;
    }
    if (check) {
        ARG(0) = c->r[5] & 1;
        if (ARG(0) != 0) c->r[20] = 3;
    }
    ARG(0) = 0x1C;
    f_089E40C0(c);
    c->r[16] = c->r[2];
    ARG(0) = c->r[19] << 4;
    f_089E40C0(c);
    c->r[5] = 0;
    *W(c->r[16]) = c->r[2];
    c->r[6] = c->r[5] < c->r[19];
    ARG(0) = c->r[2];
    if (c->r[6] != 0) {
        c->r[6] = c->r[23];
        do {
            *H(ARG(0) + 8) = (uint16_t)((uint32_t)S16(c->r[6]) + 0x30);
            *H(ARG(0) + 10) = (uint16_t)((uint32_t)S16(c->r[6] + 2) - 8);
            c->r[7] = *W(c->r[6] + 12);
            c->r[8] = (c->r[7] & 0xFF) << 16;
            c->r[9] = c->r[7] & 0xFF00;
            c->r[10] = c->r[7] & c->r[17];
            c->r[8] |= c->r[9];
            c->r[9] = c->r[10] >> 16;
            c->r[7] &= c->r[18];
            c->r[7] = c->r[8] | c->r[9] | c->r[7];
            *W(ARG(0) + 4) = c->r[7];
            c->r[7] = *H(c->r[6] + 6);
            c->r[5] += 1;
            *H(ARG(0)) = (uint16_t)c->r[7];
            c->r[7] = *H(c->r[6] + 8);
            c->r[6] += 0x10;
            *H(ARG(0) + 2) = (uint16_t)c->r[7];
            c->r[7] = c->r[5] < c->r[19];
            ARG(0) += 0x10;
        } while (c->r[7] != 0);
    }
    ARG(0) = *W(c->r[21] + 36);
    c->r[5] = c->r[30] + c->r[30];
    *H(c->r[16] + 20) = (uint16_t)ARG(0);
    ARG(0) = *W(c->r[21] + 40);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = *W(0x09520000u + 24072) + c->r[5];
    *W(c->r[16] + 4) = ARG(0);
    ARG(0) = *W(c->r[29] + 20);
    c->r[5] = *W(c->r[22]);
    *W(c->r[16] + 12) = ARG(0);
    *W(c->r[16] + 8) = c->r[5];
    *W(c->r[16] + 16) = c->r[19];
    ARG(0) = *W(c->r[29] + 16);
    *B(c->r[16] + 24) = (uint8_t)c->r[20];
    *B(c->r[16] + 25) = 0;
    *B(c->r[16] + 26) = (uint8_t)ARG(0);
    ARG(0) = *H(c->r[23] + 4) & 0xFF;
    c->r[5] = c->r[16]; c->r[6] = 1;
    f_089E44EC(c);
    c->r[16] = *W(c->r[29] + 24);
    c->r[17] = *W(c->r[29] + 28);
    for (int k = 2; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 24 + 4 * k);
    c->r[30] = *W(c->r[29] + 56);
    c->r[31] = *W(c->r[29] + 60);
    c->r[29] += 0x40;
}



void f_089E06BC(Cpu *c);
void f_089E1D2C(Cpu *c);
void f_089E1F78(Cpu *c);

/* (holder): the held texture freed (0x089E06BC) and 0 returned. */
SFA_FUNC(089E11E4, free_held_texture) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = *W(ARG(0));
    f_089E06BC(c);
    c->r[2] = 0;
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (tail): the records entered (0x089E1F78), then the shared end 0x089E1D2C. */
SFA_FUNC(089E1D24, enter_records_tail) {
    f_089E1F78(c);
    f_089E1D2C(c);
}


#define TEX_LAST 0x08AD7EA0u
#define TEX_LAST_FORMAT 0x08AD7EA4u

void f_089E1D24(Cpu *c);
void f_089E2004(Cpu *c);
void f_089E7E34(Cpu *c);
void f_089E7E8C(Cpu *c);
void f_089E8010(Cpu *c);
void f_089E89EC(Cpu *c);
void f_089E8A28(Cpu *c);

/* A record's texture (+4, format +24, palette +25 into the 0x08AD7EB8 table) bound unless it is
 * the one already bound (`format` the caller's copy of +24): 0x089E89EC (the palette, 0, 0xFF,
 * 0), then 0x089E8A28 (mode, the texture). */
static void record_texture_bind(Cpu *c, uint32_t rec, uint32_t format, uint32_t mode, uint32_t ra) {
    uint32_t tex = *W(rec + 4);
    if (*B(TEX_LAST_FORMAT) == format && *W(TEX_LAST) == tex) return;
    *W(TEX_LAST) = tex;
    *B(TEX_LAST_FORMAT) = *B(rec + 24);
    ARG(0) = *W(0x08AD7EB8u + ((uint32_t)*B(rec + 25) << 2));
    c->r[5] = 0; c->r[6] = 0xFF; c->r[7] = 0;
    c->r[31] = ra; f_089E89EC(c);
    ARG(0) = mode; c->r[5] = *W(rec + 4);
    c->r[31] = ra + 0xC; f_089E8A28(c);
}

/* The end of the textured record draw (s0 the record): the state 4 on or off by +12, the +16
 * vertices at +0 as a strip of type 0x80011E; s0 and ra restored, the 0x30 frame popped. */
static void textured_end(Cpu *c) {
    uint32_t rec = c->r[16];
    ARG(0) = 4;
    if (*W(rec + 12) != 0) { f_089E7E34(c); }
    else { f_089E7E8C(c); }
    c->r[6] = *W(rec + 16);
    c->r[16] = *W(rec);
    ARG(0) = 4; c->r[5] = 0x0080011Eu; c->r[7] = 0; c->r[8] = c->r[16];
    f_089E8010(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* The end of the flagged record draw (s0 the record, s1 its vertex type): the state 4 by +12's
 * 0x40, the +16 vertices at +0 as a strip (5) or list (2) by +12's 0x20; s0, s1 and ra restored,
 * the 0x30 frame popped. */
static void flagged_end(Cpu *c) {
    uint32_t rec = c->r[16];
    ARG(0) = 4;
    if (*W(rec + 12) & 0x40) { f_089E7E34(c); }
    else { f_089E7E8C(c); }
    uint32_t strip = *W(rec + 12) & 0x20;
    c->r[6] = *W(rec + 16);
    c->r[16] = *W(rec);
    ARG(0) = strip ? 5 : 2; c->r[5] = c->r[17]; c->r[7] = 0; c->r[8] = c->r[16];
    c->r[31] = strip ? 0x089E5510u : 0x089E552Cu; f_089E8010(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* Tails of 089E50D4's textured record draw (s0 the record, a0 its format): the texture bound
 * for formats under 2 (mode 1 for format 0, 0x10 otherwise), then the end. */
SFA_FUNC(089E5194, textured_draw_tail_format) {
    uint32_t format = ARG(0);
    if ((int32_t)format < 2) record_texture_bind(c, c->r[16], format, 0x10, 0x089E526Cu);
    textured_end(c);
}

SFA_FUNC(089E51A8, textured_draw_tail_format0) {
    record_texture_bind(c, c->r[16], ARG(0), 1, 0x089E5200u);
    textured_end(c);
}

SFA_FUNC(089E5214, textured_draw_tail_format1) {
    record_texture_bind(c, c->r[16], ARG(0), 0x10, 0x089E526Cu);
    textured_end(c);
}

/* Tails of 089E52D4's flagged record draw, the same way. */
SFA_FUNC(089E53B8, flagged_draw_tail_format) {
    uint32_t format = ARG(0);
    if ((int32_t)format < 2) record_texture_bind(c, c->r[16], format, 0x10, 0x089E5490u);
    flagged_end(c);
}

SFA_FUNC(089E53CC, flagged_draw_tail_format0) {
    record_texture_bind(c, c->r[16], ARG(0), 1, 0x089E5424u);
    flagged_end(c);
}

SFA_FUNC(089E5438, flagged_draw_tail_format1) {
    record_texture_bind(c, c->r[16], ARG(0), 0x10, 0x089E5490u);
    flagged_end(c);
}

/* 0x089E2004 in a 0x10 frame, then on at 0x089E1D24 (which pops it). */
SFA_FUNC(089E1D14, polygon_queue_flush_then_on) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[31];
    f_089E2004(c);
    f_089E1D24(c);
}



void f_089E4408(Cpu *c);
void f_089E4590(Cpu *c);
void f_089E4668(Cpu *c);
void f_089E5570(Cpu *c);
void f_089E6CEC(Cpu *c);
void f_089E73F0(Cpu *c);
void f_089E7894(Cpu *c);
void f_089E7E34(Cpu *c);
void f_089E7E8C(Cpu *c);
void f_089E877C(Cpu *c);
void f_089E87A8(Cpu *c);
void f_089E8BC0(Cpu *c);

/* The frame is drawn: the frame's count is kept (0x08E65C40 to 0x08E65C42), a list begun at the
   frame's buffer (0x08E65C48), states 0 and 2 switched on, the scissor set to 480 by 224, the
   back screen made the target, the background drawn, the frame's records run by layer and the
   fade drawn; then the target set to the frame's other buffer (0x08E65C4C) with state 2 off for
   the screen's own drawing. The list is finished, and its size as a part of 0x18000 bytes, out
   of 240, is kept at 0x08E67160. A 0x20 frame. */
SFA_FUNC(089E47C4, frame_draw) {
    uint32_t ra = c->r[31];
    c->r[29] -= 0x20;
    ARG(1) = *W(0x08E65C48u);
    *H(0x08E65C42u) = *H(0x08E65C40u);
    *W(c->r[29] + 16) = ra;
    ARG(0) = 0; ARG(2) = 4; f_089E6CEC(c);
    ARG(0) = 0; f_089E7E34(c);
    ARG(0) = 2; f_089E7E34(c);
    ARG(3) = 0xE0;
    ARG(0) = 0; ARG(1) = 0; ARG(2) = 0x1E0; f_089E8BC0(c);
    ARG(0) = 1; ARG(1) = *W(0x08D65C08u); ARG(2) = 0x200; f_089E73F0(c);
    ARG(0) = 4; ARG(1) = 0; f_089E877C(c);
    f_089E5570(c);
    ARG(0) = 0; ARG(1) = 1; f_089E87A8(c);
    f_089E4408(c);
    f_089E4590(c);
    ARG(0) = 1; ARG(1) = *W(0x08E65C4Cu); ARG(2) = 0x200; f_089E73F0(c);
    ARG(0) = 2; f_089E7E8C(c);
    f_089E4668(c);
    f_089E7894(c);
    ARG(0) = (c->r[2] << 8) - (c->r[2] << 4);
    ARG(1) = 0x18000;
    DIVU(c, ARG(0), ARG(1));

    *H(0x08E67160u) = (uint16_t)c->lo;
    c->r[31] = ra; c->r[29] += 0x20;
}



#define WRAP20(back, fn) wrap(c, 0x20, 16, back, fn)

void f_089F3430(Cpu *c);

/* One call inside a frame of `frame` bytes with the return address kept at `slot` (+16 in a 0x20
   frame, +0 in a 0x10 one), as the original wrappers do; the callee gets every argument register as
   it came in, and `back` as its return address. */
static void wrap(Cpu *c, uint32_t frame, uint32_t slot, uint32_t back, void (*fn)(Cpu *)) {
    uint32_t ra = c->r[31];
    c->r[29] -= frame;
    *W(c->r[29] + slot) = ra;
    c->r[31] = back;
    fn(c);
    c->r[31] = ra;
    c->r[29] += frame;
}

/* (dst, src, n): 0x089F3430 (the game's memcpy) with n half-words. */
SFA_FUNC(089E11C8, copy_halfwords) { ARG(2) += ARG(2); WRAP20(0x089E11D8u, f_089F3430); }

