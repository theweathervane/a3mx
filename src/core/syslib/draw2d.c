/* The 2D library's texture lists and palettes (docs/PSP_PROGRAM_MAP.md, "The 2D library").
 *
 * A texture list is {descriptors, count}; a descriptor is 12 bytes: +0 a word (its own address
 * unless set), +4 flags, +8 a word that the flags say how to read (0x800000: the value itself,
 * otherwise where it is). 0x089E0CF4 makes a list the one in use, 0x089E0EA4 picks a descriptor
 * from it into TEX_CUR.
 */
#include "../decomp.h"
#include "../frames.h"

#define TEX_LIST   0x08B23334u   /* {descriptors, count}: the list in use */
#define TEX_CUR    0x08B2333Cu   /* the descriptor picked (12 bytes) */
#define TEX_PICKED 0x08ACCD80u   /* u8: its number */
#define PAL_STATE  0x08B23348u   /* +4 u16 the palette's kind, +8 / +10 u16 the last upload's start and count */
#define PAL_BASE   0x09525E08u   /* u32: where the palette entries live */
#define FLAG_CODES 0x08ACCD88u   /* 17 {code, number} pairs */

#define D_DIRECT   0x800000u     /* +8 is the value */
#define D_OWN_WORD 0x40000000u   /* +0 was given */

#include "../guest_mem.h"

void f_089F3430(Cpu *c);   /* memcpy */

/* (list): the list in use, and its descriptor 0 picked. */
SFA_FUNC(089E0CF4, tex_use_list) {
    gaddr list = ARG(0);
    c->r[29] -= 0x20;
    CALL3(f_089F3430, TEX_LIST, list, 8);
    CALL3(f_089F3430, TEX_CUR, *W(TEX_LIST), 12);
    c->r[29] += 0x20;
    *B(TEX_PICKED) = 0;
    RETURN(0);
}

/* (n): descriptor n of the list in use picked, unless it already is. */
SFA_FUNC(089E0EA4, tex_pick) {
    uint32_t n = ARG(0);
    if (*B(TEX_PICKED) != n) {
        *B(TEX_PICKED) = (uint8_t)n;
        c->r[29] -= 0x20;
        CALL3(f_089F3430, TEX_CUR, *W(TEX_LIST) + n * 12u, 12);
        c->r[29] += 0x20;
    }
    RETURN(0);
}

/* (descriptor, word, value, flags): a descriptor set up; +0 is its own address unless given. */
SFA_FUNC(089E1204, tex_descriptor_set) {
    gaddr d = ARG(0);
    uint32_t flags = ARG(3);
    *W(d + 4) = flags;
    *W(d) = d;
    if (flags & D_DIRECT)   *W(d + 8) = ARG(2);
    if (flags & D_OWN_WORD) *W(d) = ARG(1);
}

/* A descriptor's value: +8 itself with D_DIRECT or D_OWN_WORD, otherwise the word +8 points at. */
SFA_FUNC(089E0778, tex_descriptor_value) {
    gaddr d = ARG(0);
    uint32_t flags = *W(d + 4), v = *W(d + 8);
    RETURN((flags & D_DIRECT) || (flags & D_OWN_WORD) ? v : *W(v));
}

/* The picked descriptor's value: +8 itself with D_DIRECT, otherwise the word +8 points at. */
SFA_FUNC(089E1438, tex_current_value) {
    uint32_t v = *W(TEX_CUR + 8);
    RETURN((*W(TEX_CUR + 4) & D_DIRECT) ? v : *W(v));
}

/* (code): a code's number from FLAG_CODES, by its bits 4 - 19, with its low four bits kept; a code
   not in the table is answered as it is. */
SFA_FUNC(089E055C, flag_code_number) {
    uint32_t code = ARG(0), key = code & 0xFFFF0u;
    for (int i = 0; i < 17; i++) {
        gaddr e = FLAG_CODES + (uint32_t)i * 8u;
        if (*W(e) == key) { RETURN(*W(e + 4) | (code & 0xF)); return; }
    }
    RETURN(code);
}

/* (record, a, b, c, d): a 24-byte record: +0 a, +4 b << 16, +16 c, +20 d, and by b's low byte
   +8 / +12 = 1 / 0 (0), 1 / 1 (1), 3 / 2 (2); left as they were for 3 and over. */
SFA_FUNC(089E0DE0, record_24_set) {
    gaddr r = ARG(0);
    uint32_t b = ARG(2);
    *W(r) = ARG(1);
    switch (b & 0xFF) {
    case 0: *W(r + 8) = 1; *W(r + 12) = 0; break;
    case 1: *W(r + 8) = 1; *W(r + 12) = 1; break;
    case 2: *W(r + 8) = 3; *W(r + 12) = 2; break;
    default: break;
    }
    *W(r + 4) = b << 16;
    *W(r + 16) = ARG(3);
    *W(r + 20) = ARG(4);
}

/* (start, count, entries): count palette entries copied in at start (2 bytes an entry for the kinds
   0 - 2, 4 for kind 6, none for the others). */
SFA_FUNC(089E1254, palette_upload) {
    uint32_t start = ARG(0), count = ARG(1);
    gaddr src = ARG(2);
    *H(PAL_STATE + 8) = (uint16_t)start;
    *H(PAL_STATE + 10) = (uint16_t)count;
    uint16_t kind = *H(PAL_STATE + 4);
    int32_t size = kind == 6 ? 4 : kind <= 2 ? 2 : 0;
    int64_t bytes = (int64_t)(int32_t)count * size;
    c->lo = (uint32_t)bytes; c->hi = (uint32_t)((uint64_t)bytes >> 32);
    c->r[29] -= 0x20;
    CALL3(f_089F3430, *W(PAL_BASE) + start * 2u, src, (uint32_t)bytes);
    c->r[29] += 0x20;
}

/* ---- textures by number: 24-byte records at 0x08B0C334 (+0 the pixels), and 68-byte ones at
   0x08B12334 (+4 the palette they are drawn with) ---- */
#define TEXTURES     0x08B0C334u
#define TEX_PALETTES 0x08B12334u

/* (texture): its pixels, to write into */
SFA_FUNC(089E155C, tex_pixels) { RETURN(*W(TEXTURES + ARG(0) * 24u)); }

/* (texture, palette): the palette it is drawn with */
SFA_FUNC(089E1234, tex_set_palette) { *W(TEX_PALETTES + ARG(0) * 68u + 4) = ARG(1); }

void f_089E1234(Cpu *c);
/* (n, palette): descriptor n of the list in use, when it holds its texture's number itself
   (D_DIRECT), drawn with that palette */
SFA_FUNC(089E1464, tex_list_set_palette) {
    gaddr d = *W(TEX_LIST) + ARG(0) * 12u;
    if (*W(d + 4) & D_DIRECT) CALL2(f_089E1234, *W(d + 8), ARG(1));
}

/* ---- the clear colour ---- */

#define CLEAR_COLOURS  0x08E65C54u   /* four words */

void f_089E495C(Cpu *c);

/* (a, b, d): the clear colours: a, b, d and d. */
SFA_FUNC(089E495C, four_words_set) {
    *W(CLEAR_COLOURS) = ARG(0);
    *W(CLEAR_COLOURS + 4) = ARG(1);
    *W(CLEAR_COLOURS + 8) = ARG(2);
    *W(CLEAR_COLOURS + 12) = ARG(2);
}

/* (a, b, d): the same, the game's way in. */
SFA_FUNC(089E0B64, four_words_set_framed) { f_089E495C(c); }

#include "../guest_mem.h"


void f_089E4978(Cpu *c);
void f_089FBC3C(Cpu *c);
void f_089FBCF8(Cpu *c);
void f_089FBCFC(Cpu *c);
void f_089FBDEC(Cpu *c);
void f_089FBEF8(Cpu *c);
void f_089E0BA8(Cpu *c); void f_089FAEC0(Cpu *c); void f_089FBB1C(Cpu *c); void f_089FBBC8(Cpu *c); void f_089FBC34(Cpu *c); void f_089FBCC4(Cpu *c); void f_089FBDA8(Cpu *c); void f_089FBDC8(Cpu *c);





/* (f12): the screen's fade, by way of the float widened to a double (which the fade does not
   read). A 0x20 frame. */
SFA_FUNC(089E0BA8, fade_alpha_set_wide) {
    uint32_t ra = return_address(c);
    frame_alloc(c, 0x20);
    *W(frame_at(c, 16)) = ra;
    f_089FAEC0(c);
    ARG(1) = c->r[3];
    ARG(0) = RESULT;
    f_089E4978(c);
    set_return_address(c, ra); frame_free(c, 0x20);
}

#include "../guest_mem.h"
#define LIST 0x08E69348u /* points at the drawing list being written; its +8 is the next place */


void f_089E4978(Cpu *c); void f_089E6E40(Cpu *c); void f_089E77C8(Cpu *c); void f_089E77F4(Cpu *c); void f_089E895C(Cpu *c); void f_089E97F0(Cpu *c); void f_089E99E0(Cpu *c); void f_089F9F64(Cpu *c); void f_089FAC88(Cpu *c); void f_089FACA0(Cpu *c);





/* (f12): the screen's fade: the float, kept between 0.00001 and 1, becomes the top byte of the
   word at 0x08AD7CE0 as a part of 255. */
SFA_FUNC(089E4978, fade_alpha_set) {
    float v = FS(c, 12);
    if (FCMP(v, 1.0f, 12)) {
        c->f[13] = 0;
        if (FCMP(v, 0.0f, 12)) { v = 1.0e-5f; c->f[12] = 0x3727C5ACu; }
    } else { v = 1.0f; c->f[12] = 0x3F800000u; }
    c->f[13] = 0x437F0000u;
    FSET(c, 12, FS(c, 12) * 255.0f);
    (void)v;
    ARG(0) = 0x08AD0000u;
    ARG(1) = *W(0x08AD7CE0u) & 0x00FFFFFFu;
    c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 12));
    ARG(2) = (c->f[12] & 0xFF) << 24;
    ARG(1) |= ARG(2);
    *W(0x08AD7CE0u) = ARG(1);
}



void f_089E1618(Cpu *c);

/* (path, a1, flags; f12 the scale): flag bit 1 walks the path's points (+0 the halves, +4 the words,
 * +12 the count) in pairs through 0x089E1618 (pairs of 2 on the stack, the f12 scale each time), else
 * 0x089E1618 on the path itself (f20 and s0..s6 and ra kept at +48, 0x60 frame). */
SFA_FUNC(089E12F0, path_segments) {
    gaddr s6 = get_s(c, 6);
    gaddr s5 = get_s(c, 5);
    gaddr s4 = get_s(c, 4);
    gaddr s3 = get_s(c, 3);
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x60);
    frame_keep_s(c, 52, 0);
    frame_keep_s(c, 60, 2);
    s2 = set_s(c, 2, frame_at(c, 0x20));
    s0 = set_s(c, 0, ARG(0));
    ARG(0) = frame_at(c, 0x28);
    frame_keep_s(c, 16, 2);
    *W(frame_at(c, 20)) = ARG(0);
    ARG(3) = 2;
    *W(frame_at(c, 24)) = 0;
    *W(frame_at(c, 28)) = 2;
    *W(frame_at(c, 48)) = c->f[20];
    c->f[20] = c->f[12];
    ARG(3) = ARG(2) & 1;
    frame_keep_s(c, 56, 1);
    frame_keep_s(c, 64, 3);
    frame_keep_s(c, 68, 4);
    frame_keep_s(c, 72, 5);
    frame_keep_s(c, 76, 6);
    frame_keep_ra(c, 80);
    s1 = set_s(c, 1, ARG(2));
    if (ARG(3) == 0) {
        ARG(0) = s0;
        c->f[12] = c->f[20];
        ARG(2) = s1;
        call(c, f_089E1618, 0x089E13F0u);
    } else {
        ARG(1) = *W(s0);
        ARG(2) = (uint32_t)S16(ARG(1));
        ARG(1) = (uint32_t)S16(ARG(1) + 2);
        *H(s2) = (uint16_t)ARG(2);
        *H(s2 + 2) = (uint16_t)ARG(1);
        ARG(1) = *W(*W(s0 + 4));
        s2 = set_s(c, 2, 1);
        *W(ARG(0)) = ARG(1);
        s3 = set_s(c, 3, frame_at(c, 0x24));
        if (s2 < *W(s0 + 12)) {
            s5 = set_s(c, 5, frame_at(c, 0x2C));
            s6 = set_s(c, 6, frame_at(c, 0x10));
            s4 = set_s(c, 4, 4);
            do {
                ARG(0) = *W(s0) + s4;
                c->f[12] = c->f[20];
                ARG(1) = (uint32_t)S16(ARG(0));
                ARG(0) = (uint32_t)S16(ARG(0) + 2);
                *H(s3) = (uint16_t)ARG(1);
                *H(s3 + 2) = (uint16_t)ARG(0);
                ARG(1) = *W(s0 + 4) + s4;
                ARG(2) = *W(ARG(1));
                *W(s5) = ARG(2);
                ARG(0) = s6; ARG(1) = 2; ARG(2) = s1;
                call(c, f_089E1618, 0x089E13C4u);
                s2 = set_s(c, 2, s2 + (1));
                s4 = set_s(c, 4, s4 + (4));
            } while (s2 < *W(s0 + 12));
        }
    }
    c->f[20] = *W(frame_at(c, 48));
    frame_take_s(c, 52, 0);
    frame_take_s(c, 56, 1);
    frame_take_s(c, 60, 2);
    frame_take_s(c, 64, 3);
    frame_take_s(c, 68, 4);
    frame_take_s(c, 72, 5);
    frame_take_s(c, 76, 6);
    frame_take_ra(c, 80);
    frame_free(c, 0x60);
}



void f_089E40C0(Cpu *c);
void f_089E44EC(Cpu *c);

/* (poly, colour index, f12 the depth): the polygon's +12 points (+0 halves, +4 colour words) closed on
 * the first, copied to the frame; a 0x1C draw command and its (points + 1) 16-byte vertices
 * (0x089E40C0 each) with the points moved (+0x30, -8) and the colours' red and blue swapped, then
 * queued by 0x089E44EC (the depth's low byte, 2) (f20, s0..s2 and ra kept at +80, 0x70 frame). */
SFA_FUNC(089E0F0C, polygon_queue) {
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1), t2 = get_reg(c, R_T2), t3 = get_reg(c, R_T3);
    frame_alloc(c, 0x70);
    frame_keep_s(c, 84, 0);
    gaddr s0 = set_s(c, 0, ARG(0));
    frame_keep_s(c, 92, 2);
    gaddr s2 = set_s(c, 2, *W(s0 + 12));
    ARG(1) = 0;
    *W(frame_at(c, 80)) = c->f[20];
    c->f[20] = c->f[12];
    ARG(3) = ARG(1) < s2;
    ARG(0) = *W(s0);
    frame_keep_s(c, 88, 1);
    frame_keep_ra(c, 96);
    gaddr s1 = set_s(c, 1, ARG(2));
    if (ARG(3) != 0) {
        ARG(2) = 0;
        ARG(3) = frame_at(c, 0x10);
        t0 = set_reg(c, R_T0, frame_at(c, 0x30));
        do {
            ARG(0) += ARG(2);
            t1 = set_reg(c, R_T1, (uint32_t)S16(ARG(0)));
            ARG(0) = (uint32_t)S16(ARG(0) + 2);
            *H(ARG(3)) = (uint16_t)t1;
            *H(ARG(3) + 2) = (uint16_t)ARG(0);
            ARG(0) = *W(*W(s0 + 4) + ARG(2));
            t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
            ARG(1) += 1;
            ARG(2) += 4;
            *W(t0) = ARG(0);
            s2 = set_s(c, 2, *W(s0 + 12));
            ARG(3) += 4;
            t0 = set_reg(c, R_T0, t0 + 4);
            t1 = set_reg(c, R_T1, ARG(1) < s2);
            ARG(0) = *W(s0);
        } while (t1 != 0);
    }
    ARG(1) = frame_at(c, 0) + (s2 << 2) + 0x10;
    ARG(2) = (uint32_t)S16(ARG(0));
    ARG(0) = (uint32_t)S16(ARG(0) + 2);
    *H(ARG(1)) = (uint16_t)ARG(2);
    *H(ARG(1) + 2) = (uint16_t)ARG(0);
    ARG(0) = *W(s0 + 12) << 2;
    ARG(1) = *W(*W(s0 + 4));
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
    ARG(2) = frame_at(c, 0) + ARG(0) + 0x30;
    ARG(0) = 0x1C;
    *W(ARG(2)) = ARG(1);
    call(c, f_089E40C0, 0x089E0FD4u);
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
    ARG(0) = (*W(s0 + 12) << 4) + 0x10;
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
    s2 = set_s(c, 2, RESULT);
    call(c, f_089E40C0, 0x089E0FE8u);
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
    *W(s2) = RESULT;
    ARG(2) = *W(s0 + 12) + 1;
    ARG(0) = 0;
    ARG(2) = ARG(0) < ARG(2);
    ARG(1) = RESULT;
    if (ARG(2) != 0) {
        ARG(2) = frame_at(c, 0);
        ARG(3) = 0xFF0000;
        t0 = set_reg(c, R_T0, 0xFF000000u);
        do {
            *H(ARG(1) + 8) = (uint16_t)((uint32_t)S16(ARG(2) + 16) + 0x30);
            *H(ARG(1) + 10) = (uint16_t)((uint32_t)S16(ARG(2) + 18) - 8);
            t1 = set_reg(c, R_T1, *W(ARG(2) + 48));
            t2 = set_reg(c, R_T2, (t1 & 0xFF) << 16);
            t3 = set_reg(c, R_T3, t1 & 0xFF00);
            RETURN(t1 & ARG(3));
            t2 = set_reg(c, R_T2, t2 | (t3));
            t3 = set_reg(c, R_T3, RESULT >> 16);
            t1 = set_reg(c, R_T1, t1 & t0);
            t1 = set_reg(c, R_T1, t2 | t3 | t1);
            *W(ARG(1) + 4) = t1;
            *H(ARG(1)) = 0;
            *H(ARG(1) + 2) = 0;
            t1 = set_reg(c, R_T1, *W(s0 + 12) + 1);
            ARG(0) += 1;
            ARG(1) += 0x10;
            t1 = set_reg(c, R_T1, ARG(0) < t1);
            ARG(2) += 4;
        } while (t1 != 0);
    }
    *W(s2 + 4) = 0;
    c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 20));
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
    *W(s2 + 8) = 0;
    *W(s2 + 12) = s1;
    ARG(0) = *W(s0 + 12);
    *H(s2 + 20) = 0;
    ARG(1) = c->f[12];
    *W(s2 + 16) = ARG(0) + 1;
    *H(s2 + 22) = 0;
    *B(s2 + 24) = 0;
    *B(s2 + 25) = 0;
    ARG(0) = ARG(1) & 0xFF;
    *B(s2 + 26) = 0;
    ARG(1) = s2; ARG(2) = 2;
    call(c, f_089E44EC, 0x089E10BCu);
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
    c->f[20] = *W(frame_at(c, 80));
    frame_take_s(c, 84, 0);
    frame_take_s(c, 88, 1);
    frame_take_s(c, 92, 2);
    frame_take_ra(c, 96);
    frame_free(c, 0x70);
}



/* (v): the half-word at 0x08B2334C = v. */
SFA_FUNC(089E0B80, set_08B2334C) { *H(0x08B23348u + 4) = (uint16_t)ARG(0); }

/* (x): x truncated to a whole number, as a float (f0); f12 and a0 keep the whole number's bits. */
SFA_FUNC(089E0EF8, float_trunc) {
    int32_t n = CVT_TRUNC(c, FS(c, 12));
    c->f[12] = (uint32_t)n; ARG(0) = (uint32_t)n;
    float x = (float)n;
    FSET(c, 0, x);
}

