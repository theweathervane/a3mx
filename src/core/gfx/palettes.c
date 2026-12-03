/* Palette lists: the library's lists of colour copies a screen or effect runs.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../frames.h"
#include "../guest_mem.h"

void f_089E11C8(Cpu *c);   /* (to, from, bytes): memcpy of colours */

#define PALETTE_STATE  0x09358BE0u   /* +284 the colour bank, +288 the palette lists */
#define PALETTE_RAM    0x092DF980u   /* 32 bytes a palette line */
#define PALETTES_DIRTY (0x092E0000u + 2432)   /* set when the palettes changed */

/* (n): palette list n: 4-byte entries (flags, to, from, count; bit 0x80 the last); each with no low
   flag bits copies count x 16 colours from the bank's line `from` to line `to` and marks the palettes
   changed. The registers the PSP code leaves (a2, a3, t0) are left the same. */
SFA_FUNC(089E0254, palette_list_copy) {
    int32_t n = (int16_t)ARG(0);
    gaddr entry = *W(*W(PALETTE_STATE + 288) + ((uint32_t)n << 2));
    if (entry == 0) return;
    for (;;) {
        uint32_t flags = *B(entry), to = *B(entry + 1), from = *B(entry + 2), count = *B(entry + 3);
        entry += 4;
        if ((flags & 0x7F) == 0) {
            uint32_t bank = *W(PALETTE_STATE + 284);
            ARG(3) = bank; ARG(4) = (to << 5) + PALETTE_RAM;
            ARG(0) = ARG(4); ARG(1) = bank + (from << 5); ARG(2) = count << 4; f_089E11C8(c);
            *W(PALETTES_DIRTY) = 1;
        }
        ARG(2) = entry + 1;
        if (flags & 0x80) break;
    }
}

void f_089E1234(Cpu *c);   /* (n, palette): a texture's palette */

/* (pairs): for each byte pair (n, palette) up to n = 0xFF, texture n + 0xA0 takes the palette. */
SFA_FUNC(088199CC, texture_palettes) {
    for (gaddr p = ARG(0); *B(p) != 0xFF; p += 2) {
        ARG(0) = *B(p) + 0xA0u; ARG(1) = *B(p + 1); f_089E1234(c);
    }
}

/* ---- a palette animation, a portrait's colours ----------------------------------------------------- */

void f_088231C8(Cpu *c);   /* (object): freed */

#define GAME           0x08E75910u
#define G_HALT_93      93            /* s8 */
#define G_HALT_94      94            /* s8 */
#define PALETTE_LINE_3F (PALETTE_RAM + 0x3F * 32)
#define PORTRAIT_ENTRIES 0x09525DE8u   /* a pointer to 20-byte entries */
#define PORTRAIT_PICTURES 0x08ACCC36u  /* by +73 */
#define PORTRAIT_COLOURS 0x09335A00u   /* 32-byte rows */

/* (line, colours): 16 colours into a palette line, the palettes marked changed. */
static void palette_line_copy(Cpu *c, gaddr line, gaddr colours) {
    CALL3(f_089E11C8, line, colours, 0x10);
    *W(PALETTES_DIRTY) = 1;
}

/* (animation, timer): until the timer's +2 reaches the animation's +119, every +82 frames (not while
   GAME + 93 / 94 halt it) it steps through its list (+92: frames, rows on) of 32-byte colour rows (+88),
   the row copied into palette line +73; after that its last colours (+117 of the timer's +292 list,
   unless 0xFF) go into line 0x3F and it is freed. */
SFA_FUNC(089CD120, palette_anim_step) {
    gaddr anim = ARG(0), timer = ARG(1);
    if (S16(timer + 2) < (int16_t)*B(anim + 119)) {
        if (S8(GAME + G_HALT_93) != 0 || S8(GAME + G_HALT_94) != 0) return;
        gaddr rows = *W(anim + 88), list = *W(anim + 92);
        int16_t left = (int16_t)(S16(anim + 82) - 1);
        *H(anim + 82) = (uint16_t)left;
        if (left == 0) {
            int32_t step = S8(list + 1);
            *W(anim + 88) = rows + ((uint32_t)step << 5);
            list += (uint32_t)(step * 2);
            *W(anim + 92) = list;
            *H(anim + 82) = (uint16_t)(int32_t)S8(list);
        }
        palette_line_copy(c, PALETTE_RAM + ((uint32_t)S8(anim + 73) << 5), rows);
        return;
    }
    uint32_t last = *B(anim + 117);
    if (last != 0xFF) palette_line_copy(c, PALETTE_LINE_3F, *W(*W(timer + 292) + (last << 2)));
    CALL1(f_088231C8, anim);
}

/* (portrait): the next state, its owner's +24, +14 and facing, 0x40 / 0x14 from it, +12 = 1, colour
   0x16, +164 = 1, palette slot 0xE + its number (+10) mod 6; from its entry +73 and its picture (+84),
   +148 = 3; the colours for its +73 and the entry's +9 into its palette line. */
SFA_FUNC(088BC520, portrait_colours) {
    gaddr portrait = ARG(0), owner = *W(portrait + 88);
    uint32_t n = *B(portrait + 10), slot = n % 6;
    *B(portrait + 4) = (uint8_t)(*B(portrait + 4) + 1);
    *B(portrait + 9) = 0;
    *H(portrait + 24) = *H(owner + 24);
    *B(portrait + 14) = *B(owner + 14);
    *B(portrait + 11) = *B(owner + 11);
    *H(portrait + 18) = (uint16_t)(S16(owner + 18) + 0x40);
    *H(portrait + 22) = (uint16_t)(S16(owner + 22) + 0x14);
    *B(portrait + 12) = 1;
    *H(portrait + 86) = 0x16;
    *W(portrait + 164) = 1;
    *B(portrait + 13) = (uint8_t)(slot + 0xE);
    gaddr entry = *W(PORTRAIT_ENTRIES) + 20 * n;
    *B(portrait + 73) = (uint8_t)S8(entry + 8);
    int32_t look = S8(portrait + 73);
    *W(portrait + 148) = 3;
    *H(portrait + 84) = (uint16_t)(*B(PORTRAIT_PICTURES + (uint32_t)look) + 2);
    uint32_t row = ((uint32_t)(42 * (S8(entry + 9) >> 1) + look + 0xD) & 0xFFFF) << 5;
    palette_line_copy(c, PALETTE_RAM + ((slot + 0xE) << 5), PORTRAIT_COLOURS + row);
}

/* ---- a few palettes loaded by number ------------------------------------------------------------ */

#include "../select/slot_tables.h"

void f_0880AEA8(Cpu *c);   /* (list, colours, 0, line, lines): palettes loaded */

static void lines_from(Cpu *c, uint32_t list, gaddr colours, uint32_t line, uint32_t lines) {
    ARG(0) = list; ARG(1) = colours; ARG(2) = 0; ARG(3) = line; ARG(4) = lines; f_0880AEA8(c);
}

/* Six lines from 0x08A03C00 into line 0x15. */
SFA_FUNC(0880AEE4, palette_08A03C00) { lines_from(c, 0, 0x08A03C00u, 0x15, 6); }
/* One line from 0x08A328B8 into line 0x20 (list 1). */
SFA_FUNC(088AA8B4, palette_08A328B8) { lines_from(c, 1, 0x08A328B8u, 0x20, 1); }
/* (n, line, lines): list 8's palettes from its n-th into `line`. */
SFA_FUNC(088969BC, palette_fighter_0) {
    uint32_t n = ARG(0), line = ARG(1), lines = ARG(2);
    lines_from(c, 0, *W(list_palettes_at(8)) + n * 32, line, lines);
}
/* (-, colour): list 13's colour choice (eight lines each) into line 0. */
SFA_FUNC(0889DB48, palette_colour_52) { lines_from(c, 0, *W(list_palettes_at(13)) + (ARG(1) << 8), 0, 8); }

/* ---- the palette copy every colour change goes through ------------------------------------------ */

void f_089E11C8(Cpu *c);   /* (to, from, count): half-words copied */

/* (-, colours, -, line, lines): `lines` lines of 16 colours from `colours` into palette line `line`,
   and the palettes marked as changed. */
SFA_FUNC(0880AEA8, palette_load) {
    ARG(0) = PALETTE_RAM + (ARG(3) << 5);
    ARG(2) = c->r[8] << 4;
    f_089E11C8(c);
    ARG(0) = 1; ARG(1) = 0x092E0000u;   /* as the PSP code leaves them */
    *W(PALETTES_DIRTY) = 1;
}

/* (a, n, line, lines) as s8s: `lines` lines from the n-th of 0x08A2C7A8 into `line`. */
SFA_FUNC(088AC488, palette_08A2C7A8) {
    int32_t a = (int8_t)ARG(0), n = (int8_t)ARG(1), line = (int8_t)ARG(2), lines = (int8_t)ARG(3);
    c->r[9] = (uint32_t)a;
    ARG(0) = 1; ARG(1) = 0x08A2C7A8u + (uint32_t)n * 32; ARG(2) = (uint32_t)a; ARG(3) = (uint32_t)line;
    c->r[8] = (uint32_t)lines;
    f_0880AEA8(c);
}

/* ---- the palettes uploaded each frame ---- */

#define PALETTES_ALL   0x092DF980u   /* 0x800 colours */
#define PALETTES_SENT  0x092E12E0u   /* the copy uploaded */
#define PALETTES_TO_SEND 0x092E12D8u /* u32 */

void f_089E11C8(Cpu *c);   /* (to, from, count): colours copied */
void f_089E1254(Cpu *c);   /* (first, count, colours): uploaded */

/* Each frame: when the palettes changed, all 0x800 colours copied and marked to send; when marked,
   uploaded. */
/* (wrapped by extensions/anthology_rules.c: a super finish's line 0x3F in Hyper's colours, every frame) */
SFA_FUNC_WRAPPED(0880B74C, palettes_upload, anthology_finish_upload) {
    if (*W(PALETTES_DIRTY) != 0) {
        *W(PALETTES_DIRTY) = 0;
        *W(PALETTES_TO_SEND) = 1;
        ARG(0) = PALETTES_SENT; ARG(1) = PALETTES_ALL; ARG(2) = 0x800; f_089E11C8(c);
    }
    if (*W(PALETTES_TO_SEND) != 0) {
        *W(PALETTES_TO_SEND) = 0;
        ARG(0) = 0; ARG(1) = 0x800; ARG(2) = PALETTES_SENT; f_089E1254(c);
    }
}


void f_089E11E4(Cpu *c);

/* (list): releases the finished entries of a 12-byte entry list (+0 the entries, +4 the count):
 * an entry's object (+8, word aligned) in state 2 (+16) with +64 1 and both +8 / +12 set is
 * handed to 0x089E11E4 (the entry taking the object's +0) and, when that takes, cleared (+0 / +4
 * -1, the rest 0) with the live count 0x092E0984 one less. -1 for an empty list, else 0. A 0x40
 * frame keeping s0..s7 and fp. */
SFA_FUNC(0880AF14, entry_list_release) {
    gaddr sp = frame_alloc(c, 0x40);
    static const int keep[] = { 16, 17, 18, 19, 20, 21, 22, 23, 30, 31 };
    for (int k = 0; k < 10; k++) *W(sp + 16 + 4 * k) = get_reg(c, keep[k]);
    uint32_t list = ARG(0);
    int32_t n = (int32_t)*W(list + 4);
    set_s(c, 1, (uint32_t)n);
    set_s(c, 0, list);
    if (n == 0) { RETURN(0xFFFFFFFFu); goto out; }
    set_s(c, 2, 0);
    ARG(0) = 0 < n;
    set_s(c, 5, 2);
    if (n > 0) {
        set_s(c, 6, 1);
        set_reg(c, R_S8, 0xFFFFFFFFu);
        set_s(c, 3, 0);
        set_s(c, 7, 0x092E0000u);
        do {
            uint32_t e = *W(list) + get_s(c, 3);
            ARG(0) = e;
            uint32_t ob = *W(e + 8);
            set_s(c, 4, ob);
            int take = 0;
            if ((ARG(1) = ob & 3) == 0 && (ARG(1) = *W(ob + 16)) == 2 && (ARG(1) = *H(ob + 64)) == 1
                && (ARG(1) = *W(ob + 8)) != 0 && (ARG(1) = *W(ob + 12)) != 0) {
                ARG(2) = *W(ob);
                ARG(1) = e;
                ARG(0) = ob;
                *W(e + 8) = ARG(2);
                call(c, f_089E11E4, 0x0880B004u);
                take = (int32_t)RESULT >= 0;
            }
            if (take) {
                *W(0x092E0984u) -= 1;
                *W(ob) = 0xFFFFFFFFu;
                *W(ob + 4) = 0xFFFFFFFFu;
                for (uint32_t k = 8; k <= 52; k += 4) if (k != 16) *W(ob + k) = 0;
                *W(ob + 16) = 0;
                *H(ob + 64) = 0;
            }
            set_s(c, 2, get_s(c, 2) + 1);
            ARG(0) = (int32_t)get_s(c, 2) < n;
            set_s(c, 3, get_s(c, 3) + (0xC));
        } while ((int32_t)get_s(c, 2) < n);
    }
    RETURN(0);
out:
    for (int k = 0; k < 10; k++) set_reg(c, keep[k], *W(sp + 16 + 4 * k));
    frame_free(c, 0x40);
}



void f_0880B3A8(Cpu *c);
void f_0880B398(Cpu *c);

/* The next scale step: t0 *= s3, then on at 0x0880B3A8. */
SFA_FUNC(0880B398, scale_multiply) {
    int64_t m = (int64_t)(int32_t)c->r[8] * (int32_t)c->r[19];
    c->lo = (uint32_t)m; c->hi = (uint32_t)((uint64_t)m >> 32);
    c->r[8] = c->lo;
    f_0880B3A8(c);
}

/* A scale step: a0 = s0 / a0, then on at 0x0880B398. */
SFA_FUNC(0880B388, scale_divide) {
    DIV(c, c->r[16], ARG(0));
    ARG(0) = c->lo;
    f_0880B398(c);
}



void f_0880A3C4(Cpu *c);
void f_089E0CF4(Cpu *c);
void f_089E0EA4(Cpu *c);
void f_089E0EF8(Cpu *c);
void f_089E1618(Cpu *c);

/* The text pass: the 96 text slots at 0x092DF240 (16 bytes each: +0 in use, +1 the font, +2 its
 * colour row (0x7F) and style, +3 the layer, +4 / +6 x and y, +8 the string), each drawn glyph by
 * glyph (0x089E1618 with the quad at 0x08AD92A4: positions 0x08AD92B4, texture rectangle
 * 0x08AD92D4, colours 0x08AD92C4), then freed. The screen scale (0x08E759E8 / 0x08E759EC) and offset
 * (0x08E75A04 / 0x08E75A0C) place each slot; the font's tables (0x08A03CE6 glyph widths a font,
 * 0x08A03CF0 its cell size, 0x08A03CFA its advance, 0x08A03D04 its colour rows) shape it. Fonts 3
 * and 4 are 21-glyph rows in a 252-wide sheet (3 with a row's colours, 4 white), the others are
 * 16-glyph rows offset by the colour row (x 0x90 a row) with any colour. 0x0880B30C and 0x0880B3A8
 * are entries into the loop (the translator split it), so it is written once here as a run from
 * an entry: the function's start, or a glyph's cell for fonts 3 (B30C) or 4 / other (B3A8). The
 * frame (0x80) keeps f20..f30, s0..s7, fp and ra; in it +16 the string's next byte, +20 the slot's
 * width, +24 the font's cell size, +28 / +32 / +52 / +56 the font tables, +36 the layer's depth,
 * +40 the advance, +44 the quad, +48 the slot. */
enum { TEXT_START, TEXT_B30C, TEXT_B3A8 };

static void text_pass_run(Cpu *c, int entry)
{
    if (entry == TEXT_B30C) goto font3_cell;
    if (entry == TEXT_B3A8) goto cell_scaled;
    c->r[29] -= 0x80;
    *W(c->r[29] + 60) = c->f[20];
    *W(c->r[29] + 64) = c->f[22];
    *W(c->r[29] + 68) = c->f[24];
    *W(c->r[29] + 72) = c->f[26];
    *W(c->r[29] + 76) = c->f[28];
    *W(c->r[29] + 80) = c->f[30];
    *W(c->r[29] + 84) = c->r[16];
    *W(c->r[29] + 88) = c->r[17];
    *W(c->r[29] + 92) = c->r[18];
    *W(c->r[29] + 96) = c->r[19];
    *W(c->r[29] + 100) = c->r[20];
    *W(c->r[29] + 104) = c->r[21];
    *W(c->r[29] + 108) = c->r[22];
    *W(c->r[29] + 112) = c->r[23];
    *W(c->r[29] + 116) = c->r[30];
    *W(c->r[29] + 120) = c->r[31];
    ARG(0) = 0x08A05080u;
    f_089E0CF4(c);
    /* the quad: positions, colours, texture rectangle, 4 corners */
    c->r[21] = 0x08AD92B4u;
    *W(0x08AD92A4u) = c->r[21];
    c->r[23] = 0x08AD92C4u;
    ARG(0) = 0x08AD92A4u;
    *W(ARG(0) + 4) = c->r[23];
    c->r[20] = 0x08AD92D4u;
    *W(c->r[29] + 44) = ARG(0);
    ARG(1) = 4;
    *W(ARG(0) + 8) = c->r[20];
    *W(ARG(0) + 12) = ARG(1);
    *W(c->r[29] + 48) = 0;
    *W(c->r[29] + 32) = 0x08A03CF0u;
    *W(c->r[29] + 28) = 0x08A03D04u;
    *W(c->r[29] + 56) = 0x08A03CE6u;
    ARG(1) = 0x08A03CFAu;
    c->r[22] = 0x092E0000u;
    ARG(0) = 0x3F000000u;
    *W(c->r[29] + 52) = ARG(1);
    c->f[22] = ARG(0);                            /* 0.5 */
    c->r[22] = 0x092DF240u;
    c->r[17] = 0x08E70000u;
slot:
    ARG(0) = *B(c->r[22]);
    if (ARG(0) == 0) { ARG(0) = *W(c->r[29] + 48); goto slot_done; }
    /* the slot's place on screen, its width and the font's advance */
    ARG(0) = (uint32_t)S16(c->r[22] + 4);
    ARG(1) = (uint32_t)S16(c->r[22] + 6);
    c->f[12] = ARG(0);
    ARG(0) = *B(c->r[22] + 1);
    c->f[14] = ARG(1);
    c->f[13] = *W(c->r[17] + 23016);
    FSET(c, 12, (float)(int32_t)c->f[12]);
    ARG(1) = *W(c->r[29] + 56);
    FSET(c, 14, (float)(int32_t)c->f[14]);
    ARG(2) = ARG(0) << 1;
    ARG(1) = ARG(2) + ARG(1);
    ARG(2) = 0x08E70000u;
    FSET(c, 20, FS(c, 12) * FS(c, 13));
    c->f[15] = *W(ARG(2) + 23020);
    ARG(2) = (uint32_t)S8(ARG(1));
    ARG(3) = 0x08E70000u;
    FSET(c, 26, FS(c, 14) * FS(c, 15));
    c->f[12] = *W(ARG(3) + 23044);
    c->f[24] = ARG(2);
    FSET(c, 20, FS(c, 12) + FS(c, 20));
    c->f[14] = *W(ARG(3) + 23052);
    FSET(c, 24, (float)(int32_t)c->f[24]);
    ARG(1) = (uint32_t)S8(ARG(1) + 1);
    ARG(3) = *W(c->r[29] + 52);
    FSET(c, 26, FS(c, 14) + FS(c, 26));
    ARG(0) = ARG(0) + ARG(0);
    c->r[30] = ARG(1) << 24;
    FSET(c, 12, FS(c, 24) * FS(c, 13));
    *W(c->r[29] + 20) = ARG(2);
    ARG(0) = ARG(0) + ARG(3);
    ARG(1) = *B(c->r[22] + 3);
    ARG(0) = (uint32_t)S16(ARG(0));
    ARG(1) = ARG(1) << 24;
    *W(c->r[29] + 40) = c->f[12];
    ARG(1) = (uint32_t)((int32_t)ARG(1) >> 24);
    *H(c->r[29] + 24) = (uint16_t)ARG(0);
    c->r[30] = (uint32_t)((int32_t)c->r[30] >> 24);
    /* the layer's depth */
    ARG(1) += 0x10;
    ARG(0) = 0;
    f_0880A3C4(c);
    c->f[12] = RESULT;
    ARG(0) = *W(c->r[22] + 8);
    FSET(c, 12, (float)(int32_t)c->f[12]);
    c->r[16] = *B(ARG(0));
    *W(c->r[29] + 16) = ARG(0);
    *W(c->r[29] + 36) = c->f[12];
    if (c->r[16] == 0) goto string_done;
    c->f[28] = c->r[30];
    FSET(c, 30, FS(c, 26) + FS(c, 22));
    FSET(c, 28, (float)(int32_t)c->f[28]);
glyph:
    /* one character: spaces and below take only the advance */
    ARG(0) = (int32_t)c->r[16] < 33;
    if (ARG(0) != 0) { ARG(0) = *W(c->r[29] + 16); goto advance; }
    ARG(0) = *B(c->r[22] + 1);
    ARG(1) = 3;
    c->r[16] -= 33;
    if (ARG(0) != ARG(1)) goto other_font;
    /* font 3: a row's colours, 21 glyphs a row of the 252-wide sheet */
    ARG(0) = 7;
    f_089E0EA4(c);
    ARG(0) = (uint32_t)((int32_t)((c->r[16] * 3) << 2 << 16) >> 16);
    ARG(1) = 0xFC;
    DIV(c, ARG(0), ARG(1));
    ARG(2) = *B(c->r[22] + 1);
    ARG(3) = *B(c->r[22] + 2);
    c->r[8] = *W(c->r[29] + 32);
    ARG(3) &= 0x7F;
    ARG(2) = ARG(2) + ARG(2);
    c->r[9] = *W(c->r[29] + 28);
    ARG(3) = ARG(3) << 1 << 2;
    ARG(2) += c->r[8];
    ARG(2) = (uint32_t)S16(ARG(2));
    ARG(3) += c->r[9];
    ARG(3) = *W(ARG(3));
    c->r[8] = 0x08AE0000u;
    *W(c->r[23] + 4) = ARG(3);
    *W(0x08AD92C4u) = ARG(3);
    ARG(3) = *B(c->r[22] + 2);
    c->r[8] = 0x08E70000u;
    ARG(3) = (ARG(3) & 0x7F) << 1 << 2;
    c->f[12] = *W(c->r[8] + 23016);
    ARG(3) += c->r[9];
    ARG(3) = *W(ARG(3) + 4);
    FSET(c, 12, FS(c, 24) * FS(c, 12));
    c->r[19] = *W(c->r[29] + 20);
    *W(c->r[23] + 12) = ARG(3);
    *W(c->r[23] + 8) = ARG(3);
    FSET(c, 12, FS(c, 20) + FS(c, 12));
    FSET(c, 12, FS(c, 12) + FS(c, 22));
    ARG(3) = c->lo;
font3_cell:
    /* (0x0880B30C) the glyph's cell: column and row of the sheet */
    DIV(c, ARG(0), ARG(1));
    ARG(0) = ARG(3) * 3 << 2;
    ARG(0) += ARG(2);
    c->r[16] = (uint32_t)(int32_t)(int16_t)ARG(0);
    c->r[17] = c->r[16] + c->r[30];
    ARG(0) = c->hi;
    c->r[18] = (uint32_t)(int32_t)(int16_t)ARG(0);
    c->r[19] = c->r[18] + c->r[19];
    goto draw;

other_font:
    /* the other fonts: 16 glyphs a row */
    ARG(0) = (uint32_t)S16(c->r[29] + 24);
    DIV(c, c->r[16], ARG(0));
    ARG(1) = 0xFFFFFFFFu;
    *W(c->r[23] + 12) = ARG(1);
    *W(c->r[23] + 8) = ARG(1);
    *W(c->r[23] + 4) = ARG(1);
    c->r[19] = *W(c->r[29] + 20);
    ARG(2) = 0x08AE0000u;
    *W(0x08AD92C4u) = ARG(1);
    ARG(1) = *B(c->r[22] + 1);
    ARG(2) = *W(c->r[29] + 32);
    ARG(3) = ARG(1) + ARG(1);
    ARG(2) = ARG(3) + ARG(2);
    ARG(2) = (uint32_t)S16(ARG(2));
    ARG(3) = 4;
    c->r[8] = c->hi;
    /* (0x0880B388 / 0x0880B398, split off by the translator: the row and column scaled) */
    DIV(c, c->r[16], ARG(0));
    ARG(0) = c->lo;
    {
        int64_t m = (int64_t)(int32_t)c->r[8] * (int32_t)c->r[19];
        c->lo = (uint32_t)m; c->hi = (uint32_t)((uint64_t)m >> 32);
    }
    c->r[8] = c->lo;
cell_scaled:
    /* (0x0880B3A8) */
    {
        int64_t m = (int64_t)(int32_t)ARG(0) * (int32_t)c->r[30];
        c->lo = (uint32_t)m; c->hi = (uint32_t)((uint64_t)m >> 32);
    }
    c->r[18] = (uint32_t)(int32_t)(int16_t)c->r[8];
    c->r[19] = c->r[18] + c->r[19];
    ARG(0) = c->lo + ARG(2);
    c->r[16] = (uint32_t)(int32_t)(int16_t)ARG(0);
    if (ARG(1) == ARG(3)) {
        /* font 4: white */
        ARG(0) = 7;
        f_089E0EA4(c);
        ARG(0) = 0x08E70000u;
        c->f[12] = *W(ARG(0) + 23016);
        FSET(c, 12, FS(c, 24) * FS(c, 12));
        c->r[17] = c->r[16] + c->r[30];
        FSET(c, 12, FS(c, 20) + FS(c, 12));
        FSET(c, 12, FS(c, 12) + FS(c, 22));
        goto draw;
    }
    /* any colour: the colour row's block of the sheet (0x90 a row), the texture page its high byte */
    ARG(0) = *B(c->r[22] + 2) & 0x7F;
    ARG(1) = ARG(0) << 7;
    ARG(0) = ARG(1) + (ARG(0) << 4);
    ARG(0) = c->r[16] + ARG(0);
    c->r[16] = (uint32_t)(int32_t)(int16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[16] >> 8);
    f_089E0EA4(c);
    c->f[12] = *W(c->r[17] + 23016);
    FSET(c, 12, FS(c, 24) * FS(c, 12));
    FSET(c, 12, FS(c, 20) + FS(c, 12));
    FSET(c, 12, FS(c, 12) + FS(c, 22));
    if ((int32_t)c->r[16] >= 0) ARG(0) = c->r[16] & 0xFF;
    else ARG(0) = 0u - ((0u - c->r[16]) & 0xFF);
    c->r[16] = (uint32_t)(int32_t)(int16_t)ARG(0);
    c->r[17] = c->r[16] + c->r[30];
draw:
    /* the glyph's quad: corners x (f20, then f12 rounded by 0x089E0EF8), y (f30 and f26 + scaled
       height), texture u (s0 / s1) and v (s3 / s2) */
    c->f[13] = (uint32_t)CVT_TRUNC(c, FS(c, 20));
    ARG(0) = 0x08AE0000u;
    ARG(1) = c->f[13];
    *H(c->r[21] + 12) = (uint16_t)ARG(1);
    *H(0x08AD92B4u) = (uint16_t)ARG(1);
    f_089E0EF8(c);
    c->f[14] = (uint32_t)CVT_TRUNC(c, FS(c, 0));
    c->f[12] = c->f[30];
    ARG(0) = c->f[14];
    *H(c->r[21] + 8) = (uint16_t)ARG(0);
    *H(c->r[21] + 4) = (uint16_t)ARG(0);
    f_089E0EF8(c);
    ARG(0) = 0x08E70000u;
    c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 0));
    c->f[15] = *W(ARG(0) + 23020);
    FSET(c, 13, FS(c, 28) * FS(c, 15));
    ARG(0) = c->f[12];
    *H(c->r[21] + 6) = (uint16_t)ARG(0);
    *H(c->r[21] + 2) = (uint16_t)ARG(0);
    FSET(c, 12, FS(c, 26) + FS(c, 13));
    FSET(c, 12, FS(c, 12) + FS(c, 22));
    f_089E0EF8(c);
    c->f[14] = (uint32_t)CVT_TRUNC(c, FS(c, 0));
    ARG(0) = 0x08AE0000u;
    *H(c->r[20] + 12) = (uint16_t)c->r[18];
    *H(0x08AD92D4u) = (uint16_t)c->r[18];
    *H(c->r[20] + 8) = (uint16_t)c->r[19];
    ARG(0) = c->f[14];
    *H(c->r[21] + 14) = (uint16_t)ARG(0);
    *H(c->r[21] + 10) = (uint16_t)ARG(0);
    *H(c->r[20] + 4) = (uint16_t)c->r[19];
    *H(c->r[20] + 6) = (uint16_t)c->r[16];
    *H(c->r[20] + 2) = (uint16_t)c->r[16];
    ARG(0) = *W(c->r[29] + 44);
    *H(c->r[20] + 14) = (uint16_t)c->r[17];
    ARG(2) = 0x80000060u;
    *H(c->r[20] + 10) = (uint16_t)c->r[17];
    c->f[12] = *W(c->r[29] + 36);
    ARG(1) = 4;
    f_089E1618(c);
    ARG(0) = *W(c->r[29] + 16);
advance:
    c->f[12] = *W(c->r[29] + 40);
    ARG(0) += 1;
    c->r[16] = *B(ARG(0));
    FSET(c, 20, FS(c, 20) + FS(c, 12));
    *W(c->r[29] + 16) = ARG(0);
    c->r[17] = 0x08E70000u;
    if (c->r[16] != 0) goto glyph;
string_done:
    ARG(0) = *W(c->r[29] + 48);
slot_done:
    *B(c->r[22]) = 0;                             /* the slot is free again */
    ARG(0) += 1;
    *W(c->r[29] + 48) = ARG(0);
    ARG(0) = (int32_t)ARG(0) < 96;
    c->r[22] += 0x10;
    if (ARG(0) != 0) goto slot;
    c->f[20] = *W(c->r[29] + 60);
    c->f[22] = *W(c->r[29] + 64);
    c->f[24] = *W(c->r[29] + 68);
    c->f[26] = *W(c->r[29] + 72);
    c->f[28] = *W(c->r[29] + 76);
    c->f[30] = *W(c->r[29] + 80);
    c->r[16] = *W(c->r[29] + 84);
    c->r[17] = *W(c->r[29] + 88);
    c->r[18] = *W(c->r[29] + 92);
    c->r[19] = *W(c->r[29] + 96);
    c->r[20] = *W(c->r[29] + 100);
    c->r[21] = *W(c->r[29] + 104);
    c->r[22] = *W(c->r[29] + 108);
    c->r[23] = *W(c->r[29] + 112);
    c->r[30] = *W(c->r[29] + 116);
    c->r[31] = *W(c->r[29] + 120);
    c->r[29] += 0x80;
}

/* selectscreen.c draws JOIN / WAIT and its other pictures after it (and widescreen.c moves the HUD
 * text around it). */
SFA_FUNC_WRAPPED(0880B098, text_pass, textpass_after) { text_pass_run(c, TEXT_START); }

SFA_FUNC(0880B30C, text_pass_font3_cell) { text_pass_run(c, TEXT_B30C); }

SFA_FUNC(0880B3A8, text_pass_cell_scaled) { text_pass_run(c, TEXT_B3A8); }


/* (object): at its owner's (+88) place moved by (0x50, 0x10) / (0x70, -10). */
static void at_owner(gaddr o, int dx, int dy) {
    gaddr w = *W(o + 88);
    *H(o + 18) = (uint16_t)(S16(w + 18) + dx);
    *H(o + 22) = (uint16_t)(S16(w + 22) + dy);
}

SFA_FUNC(088BC650, at_owner_50_10) { at_owner(ARG(0), 0x50, 0x10); }

