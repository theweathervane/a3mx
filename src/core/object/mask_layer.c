/* The text pass's mask layer: a 512 x 224 picture of 16-bit texels at *0x092E22E4 (0x08F58140 in the
 * attract mode), cleared to opaque black (0x8000) each frame by the screen's setup and drawn over the
 * screen as the extra text layer (0x0880F160, object/screen.c). Sprite drawer 14 (0x0880D468) and
 * drawer 13 (0x0880D3B0, still translated) cut holes in it with 0x08811FF4: the attract mode's name
 * rows and fighters' outlines on black show the coloured panels behind them through the holes.
 *
 * 0x08811FF4 (a0 draw state, a1 sprite, a2 picture, a3 its list): each 16 x 16 cell of the picture
 * (3 bytes: a mask number, big-endian, and its flips in bits 7 / 6; 0xFF alone is an empty cell) has a
 * 1-bit mask of 32 bytes (two rows a word, top bit first) in the table 0x092D9D40[sprite + 86]; every
 * set bit clears its texel to 0 (transparent). The texel is the cell's place on the 4:3 screen, rows
 * 1 - 16 below its top (the original's own offset), 1024 bytes a row; a cell is skipped unless its x is
 * in -16 - 383 and its y in -16 - 223, and a texel before the picture's start is never written. The
 * draw state's +32 / +36 / +40 / +68 / +72 are its working values (the first column's x, the steps
 * across and down, the rows and columns left), as in the original.
 *
 * WIDE NATIVE: cells are taken from x -64 to 447, and a texel left of the 4:3 picture (x -48 - -1) goes
 * to the end of its row (texels 464 - 511, unused by the 4:3 picture), where object/screen.c draws it in
 * the left margin; the rest of the row (384 - 447) is drawn in the right margin already. Only the
 * mask layer changes; the fighters' state is the same with WIDE NATIVE on and off.
 */
#include "../decomp.h"
#include "../frames.h"
#include "../select/slot_tables.h"

extern int rt_widescreen;   /* WIDE NATIVE: extensions/widescreen.c (extensions_off.c: 0) */

#include "../guest_mem.h"

#define MASK_LAYER   0x092E22E4u   /* u32: the layer's first texel */
#define ROW_BYTES    1024
#define ROW_TEXELS   512
enum { DS_X = 0, DS_Y = 2, DS_COL_X = 32, DS_STEP_X = 36, DS_STEP_Y = 40, DS_FLIP_X = 56, DS_FLIP_Y = 60,
       DS_ROWS_LEFT = 68, DS_COLS_LEFT = 72, DS_POS_X = 80, DS_POS_Y = 82 };
enum { SP_FRAME = 28, SP_LIST = 86, SP_PIECES = 156 };
enum { PIC_CELLS = 0, PIC_COLS = 4, PIC_ROWS = 5, PIC_ORIGIN_X = 6, PIC_ORIGIN_Y = 8, PIC_MORE = 10 };

static int cell_taken(int32_t x) {
    return rt_widescreen ? (uint32_t)(x + 64) < 512u : (uint32_t)(x + 16) < 0x190u;
}

/* one cell's mask at x, y (16 x 16; flipped across / up and down as fx / fy say) */
static void mask_cell(gaddr masks, uint32_t number, int32_t x, int32_t y, int fx, int fy) {
    gaddr layer = *W(MASK_LAYER);
    gaddr bits = masks + number * 32u;
    int32_t first = (fy ? y + 15 : y) * ROW_BYTES, step = fy ? -ROW_BYTES : ROW_BYTES;
    uint32_t bit = 0x80000000u;
    gaddr row = layer + (uint32_t)(x * 2) + (uint32_t)first;   /* the original's address arithmetic */
    for (int r = 0; r < 16; r++) {
        row += (uint32_t)step;                                     /* rows 1 - 16 below the top */
        for (int i = 0; i < 16; i++, bit >>= 1) {
            if (!(*W(bits) & bit)) continue;
            int32_t col = fx ? 15 - i : i;
            gaddr a = row + (uint32_t)(col * 2);
            if (rt_widescreen) {
                int32_t tx = x + col;
                if (tx < -48 || tx >= 448) continue;
                if (tx < 0) a += ROW_TEXELS * 2;                   /* left margin: the row's end */
            }
            if (a >= layer) *H(a) = 0;
        }
        if (bit == 0) { bits += 4; bit = 0x80000000u; }
    }
}

static void mask_picture(gaddr ds, gaddr sp, gaddr pic, gaddr list) {
    int32_t cols = *B(pic + PIC_COLS), rows = *B(pic + PIC_ROWS);
    if (cols * rows == 0) return;
    gaddr cell = list + *W(pic + PIC_CELLS);
    uint32_t flip_x = *W(ds + DS_FLIP_X), flip_y = *W(ds + DS_FLIP_Y);
    int32_t x = S16(ds + DS_X), y = S16(ds + DS_Y);
    int32_t ox = S16(pic + PIC_ORIGIN_X), oy = S16(pic + PIC_ORIGIN_Y);
    *W(ds + DS_COL_X) = (uint32_t)(flip_x ? x + ox - (cols * 16 + 16) : x - ox);
    int32_t top = flip_y ? y + oy - (rows * 16 + 16) : y - oy;
    *W(ds + DS_STEP_Y) = 16;
    *W(ds + DS_STEP_X) = flip_x ? (uint32_t)-16 : 16u;
    if (flip_y) { *W(ds + DS_STEP_Y) = (uint32_t)-16; top += rows * 16; }
    gaddr masks = *W(list_tiles_at(*H(sp + SP_LIST)));
    *W(ds + DS_ROWS_LEFT) = (uint32_t)rows;
    do {
        int32_t cx = (int32_t)*W(ds + DS_COL_X);
        if (flip_x) cx += cols * 16;
        *W(ds + DS_COLS_LEFT) = (uint32_t)cols;
        int row_shown = (uint32_t)(top + 16) < 0xF0u;
        do {
            if (*B(cell) == 0xFF) cell += 1;
            else {
                uint32_t number = (uint32_t)*B(cell) << 8 | *B(cell + 1);
                uint8_t attr = *B(cell + 2);
                cell += 3;
                if (cell_taken(cx) && row_shown)
                    mask_cell(masks, number, cx, top, (int)(((attr >> 6) & 1) ^ flip_x), (int)((attr >> 7) ^ flip_y));
            }
            cx += (int32_t)*W(ds + DS_STEP_X);
            *W(ds + DS_COLS_LEFT) -= 1;
        } while (*W(ds + DS_COLS_LEFT) != 0);
        top += (int32_t)*W(ds + DS_STEP_Y);
        *W(ds + DS_ROWS_LEFT) -= 1;
    } while (*W(ds + DS_ROWS_LEFT) != 0);
}

/* drawer 14: the pieces at the sprite's +156 (6 bytes: x, y, picture; bit 15 last, bit 14 not drawn),
   last first, each at the sprite's place plus its x, y; a picture and the ones it goes on into */
static void mask_pieces(gaddr ds, gaddr sp) {
    gaddr list = *W(list_pictures_at(*H(sp + SP_LIST)));
    uint32_t frame = *H(*W(sp + SP_FRAME) + 4);
    if (frame & 0x8000) return;
    gaddr e = *W(sp + SP_PIECES) + frame * 6u;
    uint32_t n = 1;
    while (!(*H(e + 4) & 0x8000)) { e += 6; n++; }
    for (; n != 0; n--, e -= 6) {
        uint32_t p = *H(e + 4);
        if (p & 0x4000) continue;
        *H(ds + DS_X) = (uint16_t)(S16(ds + DS_POS_X) + S16(e));
        *H(ds + DS_Y) = (uint16_t)(S16(ds + DS_POS_Y) + S16(e + 2));
        gaddr pic = list + (p & 0x7FFF) * 12u;
        while (S16(pic + PIC_MORE) != 0) { mask_picture(ds, sp, pic, list); pic += 12; }
        mask_picture(ds, sp, pic, list);
    }
}

SFA_FUNC(08811FF4, mask_layer_picture) { c->r[29] -= 0x20; mask_picture(ARG(0), ARG(1), ARG(2), ARG(3)); c->r[29] += 0x20; }
SFA_FUNC(0880D468, sprite_drawer_mask_pieces) { c->r[29] -= 0x30; mask_pieces(ARG(0), ARG(1)); c->r[29] += 0x30; }

/* ---- an object's mask pictures ---- */

void f_08811FF4(Cpu *c);   /* (layer, object, entry, list): one mask picture */

/* (layer, object): the object's mask pictures: from its frame's picture in its picture list, each
   twelve-byte entry up to and with the first whose +10 is 0 (none when bit 15 is set). */
SFA_FUNC(0880D3B0, mask_pictures) {
    gaddr layer = ARG(0), o = ARG(1);
    gaddr list = *W(list_pictures_at(*H(o + 86)));
    uint32_t picture = *H(*W(o + 28) + 4);
    if (picture & 0x8000) return;
    gaddr entry = list + picture * 12;
    for (;;) {
        int last = S16(entry + 10) == 0;
        ARG(0) = layer; ARG(1) = o; ARG(2) = entry; ARG(3) = list;
        f_08811FF4(c);
        if (last) return;
        entry += 12;
    }
}


void f_08812DDC(Cpu *c);
void f_0881369C(Cpu *c);
void f_08814320(Cpu *c);
void f_08814574(Cpu *c);
void f_089E0C24(Cpu *c);

/* (): the screen-change flags (0x08E75C50/52/54): each set group of 0x089E0C24 slots released (0xA0
 * x36 and, with 0x08E75A28 set, 0x90 x4; 0xD0 x11; 0xE0 x6), the flags reset; then the seven
 * 0x08812DDC panels (8, 7, 9, 0x11, 0x12, 0x13, 0x18), slots 0x70/0x71, 0x08814320, 0x08814574 and
 * 0x0881369C. */
SFA_FUNC(08812C74, release_screen_slots) {
    gaddr s6 = get_s(c, 6);
    gaddr s5 = get_s(c, 5);
    gaddr s4 = get_s(c, 4);
    gaddr s3 = get_s(c, 3);
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x30);
    frame_keep_s(c, 40, 6);
    s6 = set_s(c, 6, 0x08E70000u);
    ARG(0) = *H(s6 + 23632);
    frame_keep_s(c, 20, 1);
    frame_keep_s(c, 24, 2);
    frame_keep_s(c, 36, 5);
    s5 = set_s(c, 5, 0x8080);
    s2 = set_s(c, 2, 0x8080);
    s1 = set_s(c, 1, 0x08E70000u);
    frame_keep_s(c, 16, 0);
    frame_keep_s(c, 28, 3);
    frame_keep_s(c, 32, 4);
    frame_keep_ra(c, 44);
    s0 = set_s(c, 0, 0x08E70000u);
    if (ARG(0) != s5) {
        s3 = set_s(c, 3, 0x08E75A18u);
        s4 = set_s(c, 4, 0);
        do {
            ARG(0) = s4 + 0xA0; call(c, f_089E0C24, 0x08812CC8u);
            s4 = set_s(c, 4, s4 + (1));
            ARG(0) = (int32_t)s4 < 36;
        } while (ARG(0) != 0);
        ARG(0) = *W(s3 + 16);
        s4 = set_s(c, 4, 0);
        if (ARG(0) != 0) {
            do {
                ARG(0) = s4 + 0x90; call(c, f_089E0C24, 0x08812CECu);
                s4 = set_s(c, 4, s4 + (1));
                ARG(0) = (int32_t)s4 < 4;
            } while (ARG(0) != 0);
            *W(s3 + 16) = 0;
        }
    }
    ARG(0) = *H(s1 + 23634);
    *H(s6 + 23632) = (uint16_t)s2;
    if (ARG(0) != s5) {
        s4 = set_s(c, 4, 0);
        do {
            ARG(0) = s4 + 0xD0; call(c, f_089E0C24, 0x08812D18u);
            s4 = set_s(c, 4, s4 + (1));
            ARG(0) = (int32_t)s4 < 11;
        } while (ARG(0) != 0);
    }
    ARG(0) = *H(s0 + 23636);
    *H(s1 + 23634) = (uint16_t)s2;
    if (ARG(0) != 0) {
        s4 = set_s(c, 4, 0);
        do {
            ARG(0) = s4 + 0xE0; call(c, f_089E0C24, 0x08812D40u);
            s4 = set_s(c, 4, s4 + (1));
            ARG(0) = (int32_t)s4 < 6;
        } while (ARG(0) != 0);
    }
    *H(s0 + 23636) = 0;
    static const uint8_t panels[7] = { 8, 7, 9, 0x11, 0x12, 0x13, 0x18 };
    for (uint32_t i = 0; i < 7; i++) { ARG(0) = panels[i]; call(c, f_08812DDC, 0x08812D5Cu + 8u * i); }
    ARG(0) = 0x70; call(c, f_089E0C24, 0x08812D94u);
    ARG(0) = 0x71; call(c, f_089E0C24, 0x08812D9Cu);
    call(c, f_08814320, 0x08812DA4u);
    call(c, f_08814574, 0x08812DACu);
    call(c, f_0881369C, 0x08812DB4u);
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_s(c, 24, 2);
    frame_take_s(c, 28, 3);
    frame_take_s(c, 32, 4);
    frame_take_s(c, 36, 5);
    frame_take_s(c, 40, 6);
    frame_take_ra(c, 44);
    frame_free(c, 0x30);
}



void f_088D7E80(Cpu *c);
void f_088E3550(Cpu *c);
void f_088E3FE0(Cpu *c);
void f_089E0CF4(Cpu *c);
void f_089E0EA4(Cpu *c);
void f_089E0EF8(Cpu *c);
void f_089E1438(Cpu *c);
void f_089E1950(Cpu *c);
void f_089F3430(Cpu *c);

/* (layer): the other text pass, for one layer: of the 96 text slots at 0x092DF240 (as 0x0880B098's:
 * +0 in use, +1 the font, +2 its colour row, +3 the colour set, +4 / +6 x and y, +8 the string, +12
 * the layer), those of this layer are drawn glyph by glyph as sprites (0x089E1438 then 0x089E1950,
 * the four corners on the frame at +32), then freed unless 0x088E3550 or 0x088D7E80 keeps them
 * (0x088E3FE0 after a free). The pen (0x08AD9320: +0 x, +2 y, +24 the advance, +68 the slot) moves
 * by the screen scale (0x08E759E8 / 0x08E759EC) and offset (0x08E75A04 / 0x08E75A0C). The fonts:
 * 3 21-glyph rows of the 252-wide sheet with a row's colours (0x08A04CB0), 5 16 a row in 16-pixel
 * cells, 6 its own glyph boxes (the 54-byte table at 0x08A04D08 copied to the frame +96: u, v,
 * width, height, x and y offsets, 6 bytes a glyph), 7 the arrows and marks (glyphs 0x3E, 0x1F and
 * 0x84 moved onto font 1's cells), 4 white, the others the colour row's block. Fonts' tables:
 * 0x08A04C80 cell sizes, 0x08A04C90 sheet offsets, 0x08A04CA0 advances, 0x08AE03B8 the colour sets.
 * A 0x100 frame keeping f20..f24, s0..s7, fp and ra; in it +152 the slot, +156 the string's next
 * byte, +164 the font's glyphs a row, +160 / +168 / +172 / +176 / +180 / +184 the tables, +188 the
 * layer. */
SFA_FUNC_WRAPPED(08812520, text_pass_layer, textpass_after) {
    gaddr sp = frame_alloc(c, 0x100);
    *W(sp + 224) = get_s(c, 5);
    *W(sp + 188) = ARG(0);
    set_s(c, 5, 0x08AD9320u);                       /* the pen */
    *W(sp + 192) = c->f[20];
    *W(sp + 196) = c->f[22];
    *W(sp + 200) = c->f[24];
    *W(sp + 204) = get_s(c, 0);
    *W(sp + 208) = get_s(c, 1);
    *W(sp + 212) = get_s(c, 2);
    *W(sp + 216) = get_s(c, 3);
    *W(sp + 220) = get_s(c, 4);
    *W(sp + 228) = get_s(c, 6);
    *W(sp + 232) = get_s(c, 7);
    *W(sp + 236) = get_reg(c, R_S8);
    *W(sp + 240) = return_address(c);
    ARG(0) = 0x08A05080u;
    call(c, f_089E0CF4, 0x08812570u);
    *W(get_s(c, 5) + 68) = 0;
    *W(sp + 152) = 0x092DF240u;
    *W(sp + 160) = 0x08A04C90u;
    *W(sp + 168) = 0x08A04CB0u;
    *W(sp + 176) = 0x08A04D08u;
    *W(sp + 172) = 0x08AE03B8u;
    ARG(0) = 0x08A04C80u;
    *W(sp + 184) = ARG(0);
    ARG(1) = 0x08A04CA0u;
    set_s(c, 3, *W(sp + 152));
    set_s(c, 7, 0xFFFFFFFFu);
    set_reg(c, R_T0, 4);
    *W(sp + 180) = ARG(1);
slot:
    ARG(0) = *B(get_s(c, 3));
    if (ARG(0) == 0) { ARG(0) = *W(get_s(c, 5) + 68); goto next_slot; }
    ARG(0) = *B(get_s(c, 3) + 12);
    ARG(1) = *W(sp + 188);
    if (ARG(0) != ARG(1)) { ARG(0) = *W(get_s(c, 5) + 68); goto next_slot; }
    /* the pen at the slot's place, scaled and offset */
    ARG(0) = (uint32_t)S16(get_s(c, 3) + 4);
    ARG(1) = 0x08E70000u;
    c->f[12] = ARG(0);
    c->f[13] = *W(0x08E759E8u);
    FSET(c, 12, (float)(int32_t)c->f[12]);
    ARG(0) = 0x08E70000u;
    FSET(c, 12, FS(c, 12) * FS(c, 13));
    c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 12));
    ARG(2) = c->f[12];
    *H(get_s(c, 5)) = (uint16_t)ARG(2);
    ARG(2) = (uint32_t)S16(get_s(c, 3) + 6);
    c->f[14] = *W(0x08E759ECu);
    c->f[15] = ARG(2);
    FSET(c, 15, (float)(int32_t)c->f[15]);
    ARG(0) = (uint32_t)S16(get_s(c, 5));
    ARG(2) = 0x08E70000u;
    c->f[12] = ARG(0);
    FSET(c, 13, FS(c, 15) * FS(c, 14));
    FSET(c, 12, (float)(int32_t)c->f[12]);
    c->f[13] = (uint32_t)CVT_TRUNC(c, FS(c, 13));
    ARG(3) = c->f[13];
    *H(get_s(c, 5) + 2) = (uint16_t)ARG(3);
    c->f[16] = *W(0x08E75A04u);
    ARG(2) = (uint32_t)S16(get_s(c, 5) + 2);
    FSET(c, 12, FS(c, 12) + FS(c, 16));
    c->f[14] = ARG(2);
    FSET(c, 14, (float)(int32_t)c->f[14]);
    c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 12));
    ARG(2) = c->f[12];
    *H(get_s(c, 5)) = (uint16_t)ARG(2);
    c->f[13] = *W(0x08E75A0Cu);
    FSET(c, 13, FS(c, 14) + FS(c, 13));
    ARG(0) = *W(sp + 184);
    c->f[13] = (uint32_t)CVT_TRUNC(c, FS(c, 13));
    ARG(2) = c->f[13];
    *H(get_s(c, 5) + 2) = (uint16_t)ARG(2);
    /* the font's cell (fp wide, s6 high) and advance */
    ARG(2) = (uint32_t)*B(get_s(c, 3) + 1) << 1;
    ARG(0) = ARG(2) + ARG(0);
    ARG(2) = (uint32_t)S8(ARG(0));
    c->f[13] = *W(ARG(1) + 23016);
    set_reg(c, R_S8, ARG(2));
    c->f[12] = get_reg(c, R_S8);
    FSET(c, 12, (float)(int32_t)c->f[12]);
    ARG(0) = (uint32_t)S8(ARG(0) + 1);
    ARG(1) = *W(sp + 180);
    set_s(c, 6, ARG(0));
    FSET(c, 12, FS(c, 12) * FS(c, 13));
    c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 12));
    ARG(0) = c->f[12];
    *H(get_s(c, 5) + 24) = (uint16_t)ARG(0);
    ARG(0) = *B(get_s(c, 3) + 1);
    ARG(2) = *W(get_s(c, 3) + 8);
    ARG(0) = ARG(0) + ARG(0) + ARG(1);
    ARG(1) = (uint32_t)S16(ARG(0));
    ARG(0) = *B(ARG(2));
    *H(sp + 164) = (uint16_t)ARG(1);
    *W(sp + 156) = ARG(2);
    if (ARG(0) == 0) goto slot_end;
glyph:
    ARG(1) = (int32_t)ARG(0) < 33;
    *W(sp + 152) = get_s(c, 3);
    if (ARG(1) != 0) goto advance;              /* spaces and below: the advance only */
    set_s(c, 0, ARG(0) - 33);
    ARG(0) = *B(get_s(c, 3) + 1);
    ARG(1) = 3;
    set_s(c, 2, 0);
    if (ARG(0) == ARG(1)) {
        /* font 3: 21 glyphs a row of the 252-wide sheet, the colour row's four colours */
        ARG(0) = 7;
        call(c, f_089E0EA4, 0x08812720u);
        ARG(1) = 0xFC;
        ARG(2) = (uint32_t)((int32_t)((get_s(c, 0) * 3) << 2 << 16) >> 16);
        DIV(c, ARG(2), ARG(1));
        ARG(0) = *W(sp + 152);
        ARG(3) = *W(sp + 168);
        set_reg(c, R_T0, *B(ARG(0) + 1));
        set_reg(c, R_T1, ((uint32_t)*B(ARG(0) + 2) & 0x7F) << 1 << 2);
        set_reg(c, R_T2, *W(sp + 160));
        set_reg(c, R_T0, get_reg(c, R_T0) + get_reg(c, R_T0));
        set_reg(c, R_T1, get_reg(c, R_T1) + (ARG(3)));
        set_reg(c, R_T0, get_reg(c, R_T0) + (get_reg(c, R_T2)));
        set_reg(c, R_T1, *W(get_reg(c, R_T1)));
        set_reg(c, R_T0, (uint32_t)S16(get_reg(c, R_T0)));
        *W(sp + 76) = get_reg(c, R_T1);
        *W(sp + 44) = get_reg(c, R_T1);
        ARG(0) = (((uint32_t)*B(ARG(0) + 2) & 0x7F) << 1 << 2) + ARG(3);
        ARG(0) = *W(ARG(0) + 4);
        c->f[20] = get_s(c, 6);
        *W(sp + 92) = ARG(0);
        *W(sp + 60) = ARG(0);
        ARG(3) = (uint32_t)S16(get_s(c, 5) + 2);
        FSET(c, 20, (float)(int32_t)c->f[20]);
        set_s(c, 3, ARG(3));
        ARG(0) = (uint32_t)S16(get_s(c, 5));
        ARG(3) = c->lo;
        DIV(c, ARG(2), ARG(1));
        ARG(1) = ARG(3) * 3 << 2;
        ARG(1) += get_reg(c, R_T0);
        set_s(c, 0, (uint32_t)(int32_t)(int16_t)ARG(1));
        set_s(c, 2, get_s(c, 0) + get_s(c, 6));
        ARG(1) = c->hi;
        set_s(c, 1, (uint32_t)(int32_t)(int16_t)ARG(1));
        set_s(c, 4, get_s(c, 1) + get_reg(c, R_S8));
        goto draw;
    }
    {
        ARG(1) = 5;
        int five = ARG(0) == ARG(1);
        ARG(1) = 6;
        if (five) {
            /* font 5: 16 glyphs a row in 16-pixel cells, any colour */
            ARG(0) = 6;
            call(c, f_089E0EA4, 0x08812804u);
            ARG(0) = (uint32_t)(int32_t)(int16_t)(get_s(c, 0) << 4);
            ARG(2) = *B(get_s(c, 3) + 1);
            ARG(1) = (uint32_t)((int32_t)ARG(0) >> 8);
            ARG(3) = *W(sp + 160);
            c->f[20] = get_s(c, 6);
            ARG(1) = ARG(1) >> 24;
            ARG(2) = ARG(2) + ARG(2);
            FSET(c, 20, (float)(int32_t)c->f[20]);
            ARG(1) = ARG(0) + ARG(1);
            ARG(2) += ARG(3);
            ARG(1) = (uint32_t)((int32_t)ARG(1) >> 8);
            ARG(2) = (uint32_t)S16(ARG(2));
            ARG(1) = (ARG(1) << 4) + ARG(2);
            set_s(c, 0, (uint32_t)(int32_t)(int16_t)ARG(1));
            set_s(c, 2, get_s(c, 0) + get_s(c, 6));
            if ((int32_t)ARG(0) >= 0) ARG(0) = ARG(0) & 0xFF;
            else ARG(0) = 0u - ((0u - ARG(0)) & 0xFF);
            ARG(0) = (uint32_t)(int32_t)(int16_t)ARG(0);
            *W(sp + 152) = get_s(c, 3);
            *W(sp + 92) = get_s(c, 7);
            *W(sp + 60) = get_s(c, 7);
            *W(sp + 76) = get_s(c, 7);
            *W(sp + 44) = get_s(c, 7);
            ARG(1) = (uint32_t)S16(get_s(c, 5) + 2);
            set_s(c, 1, ARG(0));
            set_s(c, 3, ARG(1));
            ARG(0) = (uint32_t)S16(get_s(c, 5));
            set_s(c, 4, get_s(c, 1) + get_reg(c, R_S8));
            goto draw;
        }
    }
    *W(sp + 152) = get_s(c, 3);
    if (ARG(0) == ARG(1)) {
        /* font 6: each glyph its own box (u, v, width, height, x / y offset of the pen) */
        ARG(1) = *W(sp + 176);
        ARG(0) = sp + 0x60;
        ARG(2) = 0x36;
        call(c, f_089F3430, 0x088128C4u);
        ARG(0) = 7;
        call(c, f_089E0EA4, 0x088128CCu);
        ARG(0) = sp + get_s(c, 0) * 6;
        ARG(1) = *B(ARG(0) + 96);
        ARG(2) = *B(ARG(0) + 97);
        ARG(3) = *B(ARG(0) + 98);
        ARG(1) &= 0xFF;
        set_reg(c, R_T0, *B(ARG(0) + 99));
        set_reg(c, R_T1, (uint32_t)S16(get_s(c, 5)));
        set_s(c, 1, ARG(1) << 16);
        ARG(1) = *B(ARG(0) + 100);
        ARG(2) &= 0xFF;
        set_s(c, 0, ARG(2) << 16);
        ARG(1) = get_reg(c, R_T1) + ARG(1);
        ARG(2) = ARG(3) & 0xFF;
        *H(get_s(c, 5)) = (uint16_t)ARG(1);
        set_reg(c, R_S8, ARG(2) << 16);
        ARG(2) = (uint32_t)S16(get_s(c, 5) + 2);
        ARG(0) = *B(ARG(0) + 101);
        ARG(1) = get_reg(c, R_T0) & 0xFF;
        ARG(0) = ARG(2) + ARG(0);
        *H(get_s(c, 5) + 2) = (uint16_t)ARG(0);
        *W(sp + 92) = get_s(c, 7);
        *W(sp + 60) = get_s(c, 7);
        *W(sp + 76) = get_s(c, 7);
        set_s(c, 6, ARG(1) << 16);
        *W(sp + 44) = get_s(c, 7);
        ARG(1) = (uint32_t)S16(get_s(c, 5) + 2);
        set_s(c, 6, (uint32_t)((int32_t)get_s(c, 6) >> 16));
        set_s(c, 1, (uint32_t)((int32_t)get_s(c, 1) >> 16));
        c->f[20] = get_s(c, 6);
        set_s(c, 0, (uint32_t)((int32_t)get_s(c, 0) >> 16));
        FSET(c, 20, (float)(int32_t)c->f[20]);
        set_reg(c, R_S8, (uint32_t)((int32_t)get_reg(c, R_S8) >> 16));
        set_s(c, 3, ARG(1));
        ARG(0) = (uint32_t)S16(get_s(c, 5));
        set_s(c, 4, get_s(c, 1) + get_reg(c, R_S8));
        set_s(c, 2, get_s(c, 0) + get_s(c, 6));
        goto draw;
    }
    c->f[20] = get_s(c, 6);
    ARG(1) = 7;
    FSET(c, 20, (float)(int32_t)c->f[20]);
    if (ARG(0) == ARG(1)) {
        /* font 7: three marks drawn from font 1's cells, moved */
        ARG(3) = 0x3E;
        int arrow = get_s(c, 0) == ARG(3);
        ARG(0) = 1;
        if (arrow) { set_s(c, 2, get_reg(c, R_T0)); set_s(c, 0, 0xC); }
        else {
            ARG(1) = 0x1F;
            int mark = get_s(c, 0) == ARG(1);
            ARG(1) = 0x84;
            if (mark) { set_s(c, 2, 0); set_s(c, 0, ARG(3)); }
            else if (get_s(c, 0) == ARG(1)) { set_s(c, 2, 0xFFFFFFFCu); set_s(c, 0, 0xD); }
        }
    }
    /* by the font's glyphs a row: column and row */
    ARG(1) = (uint32_t)S16(sp + 164);
    DIV(c, get_s(c, 0), ARG(1));
    *W(sp + 152) = get_s(c, 3);
    *W(sp + 92) = get_s(c, 7);
    *W(sp + 76) = get_s(c, 7);
    ARG(2) = *W(sp + 160);
    ARG(3) = ARG(0) + ARG(0);
    ARG(2) = ARG(3) + ARG(2);
    *W(sp + 60) = get_s(c, 7);
    *W(sp + 44) = get_s(c, 7);
    ARG(2) = (uint32_t)S16(ARG(2));
    ARG(3) = c->hi;
    DIV(c, get_s(c, 0), ARG(1));
    ARG(1) = c->lo;
    {
        int64_t m = (int64_t)(int32_t)ARG(3) * (int32_t)get_reg(c, R_S8);
        c->lo = (uint32_t)m; c->hi = (uint32_t)((uint64_t)m >> 32);
    }
    ARG(3) = c->lo;
    {
        int64_t m = (int64_t)(int32_t)ARG(1) * (int32_t)get_s(c, 6);
        c->lo = (uint32_t)m; c->hi = (uint32_t)((uint64_t)m >> 32);
    }
    set_s(c, 1, (uint32_t)(int32_t)(int16_t)ARG(3));
    set_s(c, 4, get_s(c, 1) + get_reg(c, R_S8));
    ARG(1) = c->lo + ARG(2);
    set_s(c, 0, (uint32_t)(int32_t)(int16_t)ARG(1));
    if (ARG(0) == get_reg(c, R_T0)) {
        /* font 4: white */
        ARG(0) = 7;
        call(c, f_089E0EA4, 0x08812A44u);
        ARG(1) = (uint32_t)S16(get_s(c, 5) + 2);
        ARG(0) = (uint32_t)S16(get_s(c, 5));
        ARG(1) = get_s(c, 2) + ARG(1);
        set_s(c, 3, (uint32_t)(int32_t)(int16_t)ARG(1));
        set_s(c, 2, get_s(c, 0) + get_s(c, 6));
        goto draw;
    }
    /* the colour row's block of the sheet (0x90 a row), its texture page the high byte */
    ARG(0) = *B(*W(sp + 152) + 2) & 0x7F;
    ARG(1) = ARG(0) << 7;
    ARG(0) = ARG(1) + (ARG(0) << 4);
    ARG(0) = get_s(c, 0) + ARG(0);
    set_s(c, 0, (uint32_t)(int32_t)(int16_t)ARG(0));
    ARG(0) = (uint32_t)((int32_t)get_s(c, 0) >> 8);
    call(c, f_089E0EA4, 0x08812A8Cu);
    ARG(1) = (uint32_t)S16(get_s(c, 5) + 2);
    ARG(0) = (uint32_t)S16(get_s(c, 5));
    ARG(1) = get_s(c, 2) + ARG(1);
    set_s(c, 3, (uint32_t)(int32_t)(int16_t)ARG(1));
    if ((int32_t)get_s(c, 0) >= 0) ARG(1) = get_s(c, 0) & 0xFF;
    else ARG(1) = 0u - ((0u - get_s(c, 0)) & 0xFF);
    set_s(c, 0, (uint32_t)(int32_t)(int16_t)ARG(1));
    set_s(c, 2, get_s(c, 0) + get_s(c, 6));
draw:
    /* the four corners on the frame (+32 + 16 each: x, y, u, v, colour), rounded by 0x089E0EF8:
       x a0 / + fp scaled, y s3 / + s6 scaled; u s1 / s4, v s0 / s2 */
    ARG(0) = (uint32_t)(int32_t)(int16_t)ARG(0);
    c->f[12] = ARG(0);
    FSET(c, 22, (float)(int32_t)c->f[12]);
    c->f[12] = c->f[22];
    call(c, f_089E0EF8, 0x08812AE4u);
    c->f[13] = get_reg(c, R_S8);
    ARG(0) = 0x08E70000u;
    FSET(c, 13, (float)(int32_t)c->f[13]);
    c->f[15] = *W(0x08E759E8u);
    c->f[14] = (uint32_t)CVT_TRUNC(c, FS(c, 0));
    FSET(c, 12, FS(c, 13) * FS(c, 15));
    ARG(0) = c->f[14];
    *H(sp + 48) = (uint16_t)ARG(0);
    *H(sp + 32) = (uint16_t)ARG(0);
    FSET(c, 12, FS(c, 22) + FS(c, 12));
    call(c, f_089E0EF8, 0x08812B10u);
    c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 0));
    c->f[16] = get_s(c, 3);
    FSET(c, 24, (float)(int32_t)c->f[16]);
    ARG(0) = c->f[12];
    *H(sp + 80) = (uint16_t)ARG(0);
    *H(sp + 64) = (uint16_t)ARG(0);
    c->f[12] = c->f[24];
    call(c, f_089E0EF8, 0x08812B30u);
    ARG(0) = 0x08E70000u;
    c->f[13] = (uint32_t)CVT_TRUNC(c, FS(c, 0));
    c->f[14] = *W(0x08E759ECu);
    FSET(c, 12, FS(c, 20) * FS(c, 14));
    ARG(0) = c->f[13];
    *H(sp + 66) = (uint16_t)ARG(0);
    *H(sp + 34) = (uint16_t)ARG(0);
    FSET(c, 12, FS(c, 24) + FS(c, 12));
    call(c, f_089E0EF8, 0x08812B54u);
    c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 0));
    ARG(0) = *W(sp + 152);
    ARG(1) = *W(sp + 172);
    ARG(2) = c->f[12];
    *H(sp + 82) = (uint16_t)ARG(2);
    *H(sp + 50) = (uint16_t)ARG(2);
    ARG(0) = *B(ARG(0) + 3);
    ARG(0) = *H(ARG(0) + ARG(0) + ARG(1));       /* the colour set's entry */
    *H(sp + 54) = (uint16_t)get_s(c, 1);
    *H(sp + 84) = (uint16_t)ARG(0);
    *H(sp + 68) = (uint16_t)ARG(0);
    *H(sp + 52) = (uint16_t)ARG(0);
    *H(sp + 36) = (uint16_t)ARG(0);
    *H(sp + 38) = (uint16_t)get_s(c, 1);
    *H(sp + 86) = (uint16_t)get_s(c, 4);
    *H(sp + 70) = (uint16_t)get_s(c, 4);
    *H(sp + 72) = (uint16_t)get_s(c, 0);
    *H(sp + 40) = (uint16_t)get_s(c, 0);
    *H(sp + 88) = (uint16_t)get_s(c, 2);
    *H(sp + 56) = (uint16_t)get_s(c, 2);
    call(c, f_089E1438, 0x08812BB0u);
    ARG(0) = sp + 0x20;
    ARG(1) = 4;
    ARG(2) = RESULT;
    ARG(3) = 1;
    ARG(4) = 0;
    call(c, f_089E1950, 0x08812BC8u);
    set_reg(c, R_T0, 4);
advance:
    ARG(0) = (uint32_t)S16(get_s(c, 5));
    ARG(1) = (uint32_t)S16(get_s(c, 5) + 24);
    ARG(2) = *W(sp + 156);
    ARG(0) += ARG(1);
    *H(get_s(c, 5)) = (uint16_t)ARG(0);
    ARG(1) = ARG(2) + 1;
    ARG(0) = *B(ARG(1));
    set_s(c, 3, *W(sp + 152));
    *W(sp + 156) = ARG(1);
    if (ARG(0) != 0) goto glyph;
slot_end:
    /* the slot is freed unless it is kept */
    call(c, f_088E3550, 0x08812BFCu);
    if (RESULT != 0) { ARG(0) = *W(get_s(c, 5) + 68); goto next_slot; }
    call(c, f_088D7E80, 0x08812C0Cu);
    if (RESULT != 0) { ARG(0) = *W(get_s(c, 5) + 68); goto next_slot; }
    *B(get_s(c, 3)) = 0;
    call(c, f_088E3FE0, 0x08812C1Cu);
    ARG(0) = *W(get_s(c, 5) + 68);
next_slot:
    set_s(c, 3, get_s(c, 3) + (0x10));
    ARG(0) += 1;
    *W(get_s(c, 5) + 68) = ARG(0);
    ARG(0) = (int32_t)ARG(0) < 96;
    set_reg(c, R_T0, 4);
    if (ARG(0) != 0) goto slot;
    c->f[20] = *W(sp + 192);
    c->f[22] = *W(sp + 196);
    c->f[24] = *W(sp + 200);
    set_s(c, 0, *W(sp + 204));
    set_s(c, 1, *W(sp + 208));
    set_s(c, 2, *W(sp + 212));
    set_s(c, 3, *W(sp + 216));
    set_s(c, 4, *W(sp + 220));
    set_s(c, 5, *W(sp + 224));
    set_s(c, 6, *W(sp + 228));
    set_s(c, 7, *W(sp + 232));
    set_reg(c, R_S8, *W(sp + 236));
    set_return_address(c, *W(sp + 240));
    frame_free(c, 0x100);
}


void f_089E1950(Cpu *c);

/* (text): its string (+12: first byte the start x offset, then characters; 0 = a new line whose next
   byte is that line's x offset) drawn from (+6, +10) with colour +16 (the colour table 0x08AE03B8),
   +17 characters, font cell = character + +18 - 1 (32 cells a row of 8 x 16 at v 0x50); each a quad
   of four 16-byte vertices on the stack, x / y through the scales 0x08E759E8 / 0x08E759EC and offsets
   0x08E75A04 / 0x08E75A0C, sent with 0x089E1950 (4, 0x8C, 1, 0). The pen lives at 0x08AD9320. */
SFA_FUNC(08812284, text_line_draw) {
    gaddr t = ARG(0);
    uint32_t ra = c->r[31];
    uint32_t sv[9] = { c->r[16], c->r[17], c->r[18], c->r[19], c->r[20], c->r[21], c->r[22], c->r[23], c->r[30] };
    gaddr sp = frame_alloc(c, 0x90);
    for (int i = 0; i < 8; i++) *W(sp + 96 + 4 * i) = sv[i];
    *W(sp + 128) = sv[8]; *W(sp + 132) = ra;
    const gaddr pen = 0x08AD9320u;
    c->r[16] = pen;
    gaddr s = *W(t + 12);
    *H(pen + 2) = (uint16_t)S16(t + 10);
    *H(pen) = (uint16_t)(S16(t + 6) + S8(s));
    *W(pen + 44) = *B(t + 16);
    s++;
    c->r[19] = t;
    int32_t i = 0;
    int32_t count = *B(t + 17);
    c->r[20] = s; c->r[21] = 0;
    if (0 < count) {
        c->r[30] = 0x08AE03B8u; c->r[18] = 0xFFFFFFFFu; c->r[23] = 0x8C; c->r[22] = sp + 0x20;
        for (;;) {
            uint32_t ch = (uint32_t)(int32_t)S8(s) & 0xFFFF;
            s++;
            int32_t next;
            if (ch == 0) {
                *H(pen + 2) = (uint16_t)(S16(pen + 2) + 0x10);
                *H(pen) = (uint16_t)(S16(t + 6) + S8(s));
                s++;
                next = i;
            } else {
                c->f[12] = (uint32_t)(int32_t)S16(pen);
                FSET(c, 12, (float)(int32_t)c->f[12]);
                c->f[13] = RW(0x08E759E8u);
                c->f[14] = RW(0x08E75A04u);
                FSET(c, 12, FS(c, 12) * FS(c, 13));
                FSET(c, 12, FS(c, 12) + FS(c, 14));
                c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 12));
                uint32_t x0 = c->f[12];
                *H(sp + 48) = (uint16_t)x0; *H(sp + 32) = (uint16_t)x0;
                c->f[15] = (uint32_t)(S16(pen) + 8);
                FSET(c, 15, (float)(int32_t)c->f[15]);
                c->f[16] = RW(0x08E759ECu);
                FSET(c, 13, FS(c, 15) * FS(c, 13));
                FSET(c, 12, FS(c, 13) + FS(c, 14));
                c->f[15] = RW(0x08E75A0Cu);
                c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 12));
                uint32_t x1 = c->f[12];
                *H(sp + 80) = (uint16_t)x1; *H(sp + 64) = (uint16_t)x1;
                c->f[13] = (uint32_t)(int32_t)S16(pen + 2);
                FSET(c, 13, (float)(int32_t)c->f[13]);
                uint32_t cell = ch + *B(t + 18);
                FSET(c, 13, FS(c, 13) * FS(c, 16));
                FSET(c, 12, FS(c, 13) + FS(c, 15));
                c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 12));
                uint32_t y0 = c->f[12];
                *H(sp + 66) = (uint16_t)y0; *H(sp + 34) = (uint16_t)y0;
                c->f[13] = (uint32_t)(S16(pen + 2) + 0x10);
                FSET(c, 13, (float)(int32_t)c->f[13]);
                cell = ((cell & 0xFFFF) - 1) & 0xFFFF;
                FSET(c, 13, FS(c, 13) * FS(c, 16));
                FSET(c, 12, FS(c, 13) + FS(c, 15));
                uint32_t u = (cell & 0x1F) << 3;
                c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 12));
                uint32_t v = (((uint32_t)((int32_t)cell >> 5)) << 4) + 0x50;
                uint32_t y1 = c->f[12];
                *H(sp + 82) = (uint16_t)y1; *H(sp + 50) = (uint16_t)y1;
                uint16_t col = *H(0x08AE03B8u + 2 * *W(pen + 44));
                *H(sp + 84) = col; *H(sp + 68) = col; *H(sp + 52) = col; *H(sp + 36) = col;
                *H(pen + 8) = (uint16_t)u;
                *H(pen + 10) = (uint16_t)v;
                *H(sp + 54) = (uint16_t)S16(pen + 8); *H(sp + 38) = (uint16_t)S16(pen + 8);
                *H(sp + 86) = (uint16_t)(S16(pen + 8) + 8); *H(sp + 70) = (uint16_t)(S16(pen + 8) + 8);
                *H(sp + 72) = (uint16_t)S16(pen + 10); *H(sp + 40) = (uint16_t)S16(pen + 10);
                *W(sp + 92) = 0xFFFFFFFFu;
                *H(sp + 88) = (uint16_t)(S16(pen + 10) + 0x10); *H(sp + 56) = (uint16_t)(S16(pen + 10) + 0x10);
                *W(sp + 76) = 0xFFFFFFFFu; *W(sp + 60) = 0xFFFFFFFFu; *W(sp + 44) = 0xFFFFFFFFu;
                *W(pen + 76) = 0x8C;
                c->r[17] = s; c->r[20] = s; c->r[21] = (uint32_t)i;
                ARG(0) = sp + 0x20; ARG(1) = 4; ARG(2) = 0x8C; ARG(3) = 1; c->r[8] = 0;
                f_089E1950(c);
                *H(pen) = (uint16_t)(S16(pen) + 8);
                next = i + 1;
            }
            count = *B(t + 17);
            i = next;
            c->r[17] = s; c->r[20] = s; c->r[21] = (uint32_t)i;
            if (!(i < count)) break;
        }
    }
    for (int k = 0; k < 8; k++) c->r[16 + k] = sv[k];
    c->r[30] = sv[8];
    c->r[31] = ra;
    frame_free(c, 0x90);
}
