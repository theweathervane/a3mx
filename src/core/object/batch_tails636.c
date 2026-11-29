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
void f_088D7E80(Cpu *c); void f_088E3550(Cpu *c); void f_088E3FE0(Cpu *c); void f_089E0CF4(Cpu *c);
void f_089E0EA4(Cpu *c); void f_089E0EF8(Cpu *c); void f_089E1438(Cpu *c); void f_089E1950(Cpu *c);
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
    c->r[29] -= 0x100;
    uint32_t sp = c->r[29];
    *W(sp + 224) = c->r[21];
    *W(sp + 188) = ARG(0);
    c->r[21] = 0x08AD9320u;                       /* the pen */
    *W(sp + 192) = c->f[20];
    *W(sp + 196) = c->f[22];
    *W(sp + 200) = c->f[24];
    *W(sp + 204) = c->r[16];
    *W(sp + 208) = c->r[17];
    *W(sp + 212) = c->r[18];
    *W(sp + 216) = c->r[19];
    *W(sp + 220) = c->r[20];
    *W(sp + 228) = c->r[22];
    *W(sp + 232) = c->r[23];
    *W(sp + 236) = c->r[30];
    *W(sp + 240) = c->r[31];
    ARG(0) = 0x08A05080u;
    c->r[31] = 0x08812570u; f_089E0CF4(c);
    *W(c->r[21] + 68) = 0;
    *W(sp + 152) = 0x092DF240u;
    *W(sp + 160) = 0x08A04C90u;
    *W(sp + 168) = 0x08A04CB0u;
    *W(sp + 176) = 0x08A04D08u;
    *W(sp + 172) = 0x08AE03B8u;
    ARG(0) = 0x08A04C80u;
    *W(sp + 184) = ARG(0);
    c->r[5] = 0x08A04CA0u;
    c->r[19] = *W(sp + 152);
    c->r[23] = 0xFFFFFFFFu;
    c->r[8] = 4;
    *W(sp + 180) = c->r[5];
slot:
    ARG(0) = *B(c->r[19]);
    if (ARG(0) == 0) { ARG(0) = *W(c->r[21] + 68); goto next_slot; }
    ARG(0) = *B(c->r[19] + 12);
    c->r[5] = *W(sp + 188);
    if (ARG(0) != c->r[5]) { ARG(0) = *W(c->r[21] + 68); goto next_slot; }
    /* the pen at the slot's place, scaled and offset */
    ARG(0) = (uint32_t)S16(c->r[19] + 4);
    c->r[5] = 0x08E70000u;
    c->f[12] = ARG(0);
    c->f[13] = *W(0x08E759E8u);
    FSET(c, 12, (float)(int32_t)c->f[12]);
    ARG(0) = 0x08E70000u;
    FSET(c, 12, FS(c, 12) * FS(c, 13));
    c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 12));
    c->r[6] = c->f[12];
    *H(c->r[21]) = (uint16_t)c->r[6];
    c->r[6] = (uint32_t)S16(c->r[19] + 6);
    c->f[14] = *W(0x08E759ECu);
    c->f[15] = c->r[6];
    FSET(c, 15, (float)(int32_t)c->f[15]);
    ARG(0) = (uint32_t)S16(c->r[21]);
    c->r[6] = 0x08E70000u;
    c->f[12] = ARG(0);
    FSET(c, 13, FS(c, 15) * FS(c, 14));
    FSET(c, 12, (float)(int32_t)c->f[12]);
    c->f[13] = (uint32_t)CVT_TRUNC(c, FS(c, 13));
    c->r[7] = c->f[13];
    *H(c->r[21] + 2) = (uint16_t)c->r[7];
    c->f[16] = *W(0x08E75A04u);
    c->r[6] = (uint32_t)S16(c->r[21] + 2);
    FSET(c, 12, FS(c, 12) + FS(c, 16));
    c->f[14] = c->r[6];
    FSET(c, 14, (float)(int32_t)c->f[14]);
    c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 12));
    c->r[6] = c->f[12];
    *H(c->r[21]) = (uint16_t)c->r[6];
    c->f[13] = *W(0x08E75A0Cu);
    FSET(c, 13, FS(c, 14) + FS(c, 13));
    ARG(0) = *W(sp + 184);
    c->f[13] = (uint32_t)CVT_TRUNC(c, FS(c, 13));
    c->r[6] = c->f[13];
    *H(c->r[21] + 2) = (uint16_t)c->r[6];
    /* the font's cell (fp wide, s6 high) and advance */
    c->r[6] = (uint32_t)*B(c->r[19] + 1) << 1;
    ARG(0) = c->r[6] + ARG(0);
    c->r[6] = (uint32_t)S8(ARG(0));
    c->f[13] = *W(c->r[5] + 23016);
    c->r[30] = c->r[6];
    c->f[12] = c->r[30];
    FSET(c, 12, (float)(int32_t)c->f[12]);
    ARG(0) = (uint32_t)S8(ARG(0) + 1);
    c->r[5] = *W(sp + 180);
    c->r[22] = ARG(0);
    FSET(c, 12, FS(c, 12) * FS(c, 13));
    c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 12));
    ARG(0) = c->f[12];
    *H(c->r[21] + 24) = (uint16_t)ARG(0);
    ARG(0) = *B(c->r[19] + 1);
    c->r[6] = *W(c->r[19] + 8);
    ARG(0) = ARG(0) + ARG(0) + c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0));
    ARG(0) = *B(c->r[6]);
    *H(sp + 164) = (uint16_t)c->r[5];
    *W(sp + 156) = c->r[6];
    if (ARG(0) == 0) goto slot_end;
glyph:
    c->r[5] = (int32_t)ARG(0) < 33;
    *W(sp + 152) = c->r[19];
    if (c->r[5] != 0) goto advance;              /* spaces and below: the advance only */
    c->r[16] = ARG(0) - 33;
    ARG(0) = *B(c->r[19] + 1);
    c->r[5] = 3;
    c->r[18] = 0;
    if (ARG(0) == c->r[5]) {
        /* font 3: 21 glyphs a row of the 252-wide sheet, the colour row's four colours */
        ARG(0) = 7;
        c->r[31] = 0x08812720u; f_089E0EA4(c);
        c->r[5] = 0xFC;
        c->r[6] = (uint32_t)((int32_t)((c->r[16] * 3) << 2 << 16) >> 16);
        DIV(c, c->r[6], c->r[5]);
        ARG(0) = *W(sp + 152);
        c->r[7] = *W(sp + 168);
        c->r[8] = *B(ARG(0) + 1);
        c->r[9] = ((uint32_t)*B(ARG(0) + 2) & 0x7F) << 1 << 2;
        c->r[10] = *W(sp + 160);
        c->r[8] = c->r[8] + c->r[8];
        c->r[9] += c->r[7];
        c->r[8] += c->r[10];
        c->r[9] = *W(c->r[9]);
        c->r[8] = (uint32_t)S16(c->r[8]);
        *W(sp + 76) = c->r[9];
        *W(sp + 44) = c->r[9];
        ARG(0) = (((uint32_t)*B(ARG(0) + 2) & 0x7F) << 1 << 2) + c->r[7];
        ARG(0) = *W(ARG(0) + 4);
        c->f[20] = c->r[22];
        *W(sp + 92) = ARG(0);
        *W(sp + 60) = ARG(0);
        c->r[7] = (uint32_t)S16(c->r[21] + 2);
        FSET(c, 20, (float)(int32_t)c->f[20]);
        c->r[19] = c->r[7];
        ARG(0) = (uint32_t)S16(c->r[21]);
        c->r[7] = c->lo;
        DIV(c, c->r[6], c->r[5]);
        c->r[5] = c->r[7] * 3 << 2;
        c->r[5] += c->r[8];
        c->r[16] = (uint32_t)(int32_t)(int16_t)c->r[5];
        c->r[18] = c->r[16] + c->r[22];
        c->r[5] = c->hi;
        c->r[17] = (uint32_t)(int32_t)(int16_t)c->r[5];
        c->r[20] = c->r[17] + c->r[30];
        goto draw;
    }
    {
        c->r[5] = 5;
        int five = ARG(0) == c->r[5];
        c->r[5] = 6;
        if (five) {
            /* font 5: 16 glyphs a row in 16-pixel cells, any colour */
            ARG(0) = 6;
            c->r[31] = 0x08812804u; f_089E0EA4(c);
            ARG(0) = (uint32_t)(int32_t)(int16_t)(c->r[16] << 4);
            c->r[6] = *B(c->r[19] + 1);
            c->r[5] = (uint32_t)((int32_t)ARG(0) >> 8);
            c->r[7] = *W(sp + 160);
            c->f[20] = c->r[22];
            c->r[5] = c->r[5] >> 24;
            c->r[6] = c->r[6] + c->r[6];
            FSET(c, 20, (float)(int32_t)c->f[20]);
            c->r[5] = ARG(0) + c->r[5];
            c->r[6] += c->r[7];
            c->r[5] = (uint32_t)((int32_t)c->r[5] >> 8);
            c->r[6] = (uint32_t)S16(c->r[6]);
            c->r[5] = (c->r[5] << 4) + c->r[6];
            c->r[16] = (uint32_t)(int32_t)(int16_t)c->r[5];
            c->r[18] = c->r[16] + c->r[22];
            if ((int32_t)ARG(0) >= 0) ARG(0) = ARG(0) & 0xFF;
            else ARG(0) = 0u - ((0u - ARG(0)) & 0xFF);
            ARG(0) = (uint32_t)(int32_t)(int16_t)ARG(0);
            *W(sp + 152) = c->r[19];
            *W(sp + 92) = c->r[23];
            *W(sp + 60) = c->r[23];
            *W(sp + 76) = c->r[23];
            *W(sp + 44) = c->r[23];
            c->r[5] = (uint32_t)S16(c->r[21] + 2);
            c->r[17] = ARG(0);
            c->r[19] = c->r[5];
            ARG(0) = (uint32_t)S16(c->r[21]);
            c->r[20] = c->r[17] + c->r[30];
            goto draw;
        }
    }
    *W(sp + 152) = c->r[19];
    if (ARG(0) == c->r[5]) {
        /* font 6: each glyph its own box (u, v, width, height, x / y offset of the pen) */
        c->r[5] = *W(sp + 176);
        ARG(0) = sp + 0x60;
        c->r[6] = 0x36;
        c->r[31] = 0x088128C4u; f_089F3430(c);
        ARG(0) = 7;
        c->r[31] = 0x088128CCu; f_089E0EA4(c);
        ARG(0) = sp + c->r[16] * 6;
        c->r[5] = *B(ARG(0) + 96);
        c->r[6] = *B(ARG(0) + 97);
        c->r[7] = *B(ARG(0) + 98);
        c->r[5] &= 0xFF;
        c->r[8] = *B(ARG(0) + 99);
        c->r[9] = (uint32_t)S16(c->r[21]);
        c->r[17] = c->r[5] << 16;
        c->r[5] = *B(ARG(0) + 100);
        c->r[6] &= 0xFF;
        c->r[16] = c->r[6] << 16;
        c->r[5] = c->r[9] + c->r[5];
        c->r[6] = c->r[7] & 0xFF;
        *H(c->r[21]) = (uint16_t)c->r[5];
        c->r[30] = c->r[6] << 16;
        c->r[6] = (uint32_t)S16(c->r[21] + 2);
        ARG(0) = *B(ARG(0) + 101);
        c->r[5] = c->r[8] & 0xFF;
        ARG(0) = c->r[6] + ARG(0);
        *H(c->r[21] + 2) = (uint16_t)ARG(0);
        *W(sp + 92) = c->r[23];
        *W(sp + 60) = c->r[23];
        *W(sp + 76) = c->r[23];
        c->r[22] = c->r[5] << 16;
        *W(sp + 44) = c->r[23];
        c->r[5] = (uint32_t)S16(c->r[21] + 2);
        c->r[22] = (uint32_t)((int32_t)c->r[22] >> 16);
        c->r[17] = (uint32_t)((int32_t)c->r[17] >> 16);
        c->f[20] = c->r[22];
        c->r[16] = (uint32_t)((int32_t)c->r[16] >> 16);
        FSET(c, 20, (float)(int32_t)c->f[20]);
        c->r[30] = (uint32_t)((int32_t)c->r[30] >> 16);
        c->r[19] = c->r[5];
        ARG(0) = (uint32_t)S16(c->r[21]);
        c->r[20] = c->r[17] + c->r[30];
        c->r[18] = c->r[16] + c->r[22];
        goto draw;
    }
    c->f[20] = c->r[22];
    c->r[5] = 7;
    FSET(c, 20, (float)(int32_t)c->f[20]);
    if (ARG(0) == c->r[5]) {
        /* font 7: three marks drawn from font 1's cells, moved */
        c->r[7] = 0x3E;
        int arrow = c->r[16] == c->r[7];
        ARG(0) = 1;
        if (arrow) { c->r[18] = c->r[8]; c->r[16] = 0xC; }
        else {
            c->r[5] = 0x1F;
            int mark = c->r[16] == c->r[5];
            c->r[5] = 0x84;
            if (mark) { c->r[18] = 0; c->r[16] = c->r[7]; }
            else if (c->r[16] == c->r[5]) { c->r[18] = 0xFFFFFFFCu; c->r[16] = 0xD; }
        }
    }
    /* by the font's glyphs a row: column and row */
    c->r[5] = (uint32_t)S16(sp + 164);
    DIV(c, c->r[16], c->r[5]);
    *W(sp + 152) = c->r[19];
    *W(sp + 92) = c->r[23];
    *W(sp + 76) = c->r[23];
    c->r[6] = *W(sp + 160);
    c->r[7] = ARG(0) + ARG(0);
    c->r[6] = c->r[7] + c->r[6];
    *W(sp + 60) = c->r[23];
    *W(sp + 44) = c->r[23];
    c->r[6] = (uint32_t)S16(c->r[6]);
    c->r[7] = c->hi;
    DIV(c, c->r[16], c->r[5]);
    c->r[5] = c->lo;
    {
        int64_t m = (int64_t)(int32_t)c->r[7] * (int32_t)c->r[30];
        c->lo = (uint32_t)m; c->hi = (uint32_t)((uint64_t)m >> 32);
    }
    c->r[7] = c->lo;
    {
        int64_t m = (int64_t)(int32_t)c->r[5] * (int32_t)c->r[22];
        c->lo = (uint32_t)m; c->hi = (uint32_t)((uint64_t)m >> 32);
    }
    c->r[17] = (uint32_t)(int32_t)(int16_t)c->r[7];
    c->r[20] = c->r[17] + c->r[30];
    c->r[5] = c->lo + c->r[6];
    c->r[16] = (uint32_t)(int32_t)(int16_t)c->r[5];
    if (ARG(0) == c->r[8]) {
        /* font 4: white */
        ARG(0) = 7;
        c->r[31] = 0x08812A44u; f_089E0EA4(c);
        c->r[5] = (uint32_t)S16(c->r[21] + 2);
        ARG(0) = (uint32_t)S16(c->r[21]);
        c->r[5] = c->r[18] + c->r[5];
        c->r[19] = (uint32_t)(int32_t)(int16_t)c->r[5];
        c->r[18] = c->r[16] + c->r[22];
        goto draw;
    }
    /* the colour row's block of the sheet (0x90 a row), its texture page the high byte */
    ARG(0) = *B(*W(sp + 152) + 2) & 0x7F;
    c->r[5] = ARG(0) << 7;
    ARG(0) = c->r[5] + (ARG(0) << 4);
    ARG(0) = c->r[16] + ARG(0);
    c->r[16] = (uint32_t)(int32_t)(int16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[16] >> 8);
    c->r[31] = 0x08812A8Cu; f_089E0EA4(c);
    c->r[5] = (uint32_t)S16(c->r[21] + 2);
    ARG(0) = (uint32_t)S16(c->r[21]);
    c->r[5] = c->r[18] + c->r[5];
    c->r[19] = (uint32_t)(int32_t)(int16_t)c->r[5];
    if ((int32_t)c->r[16] >= 0) c->r[5] = c->r[16] & 0xFF;
    else c->r[5] = 0u - ((0u - c->r[16]) & 0xFF);
    c->r[16] = (uint32_t)(int32_t)(int16_t)c->r[5];
    c->r[18] = c->r[16] + c->r[22];
draw:
    /* the four corners on the frame (+32 + 16 each: x, y, u, v, colour), rounded by 0x089E0EF8:
       x a0 / + fp scaled, y s3 / + s6 scaled; u s1 / s4, v s0 / s2 */
    ARG(0) = (uint32_t)(int32_t)(int16_t)ARG(0);
    c->f[12] = ARG(0);
    FSET(c, 22, (float)(int32_t)c->f[12]);
    c->f[12] = c->f[22];
    c->r[31] = 0x08812AE4u; f_089E0EF8(c);
    c->f[13] = c->r[30];
    ARG(0) = 0x08E70000u;
    FSET(c, 13, (float)(int32_t)c->f[13]);
    c->f[15] = *W(0x08E759E8u);
    c->f[14] = (uint32_t)CVT_TRUNC(c, FS(c, 0));
    FSET(c, 12, FS(c, 13) * FS(c, 15));
    ARG(0) = c->f[14];
    *H(sp + 48) = (uint16_t)ARG(0);
    *H(sp + 32) = (uint16_t)ARG(0);
    FSET(c, 12, FS(c, 22) + FS(c, 12));
    c->r[31] = 0x08812B10u; f_089E0EF8(c);
    c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 0));
    c->f[16] = c->r[19];
    FSET(c, 24, (float)(int32_t)c->f[16]);
    ARG(0) = c->f[12];
    *H(sp + 80) = (uint16_t)ARG(0);
    *H(sp + 64) = (uint16_t)ARG(0);
    c->f[12] = c->f[24];
    c->r[31] = 0x08812B30u; f_089E0EF8(c);
    ARG(0) = 0x08E70000u;
    c->f[13] = (uint32_t)CVT_TRUNC(c, FS(c, 0));
    c->f[14] = *W(0x08E759ECu);
    FSET(c, 12, FS(c, 20) * FS(c, 14));
    ARG(0) = c->f[13];
    *H(sp + 66) = (uint16_t)ARG(0);
    *H(sp + 34) = (uint16_t)ARG(0);
    FSET(c, 12, FS(c, 24) + FS(c, 12));
    c->r[31] = 0x08812B54u; f_089E0EF8(c);
    c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 0));
    ARG(0) = *W(sp + 152);
    c->r[5] = *W(sp + 172);
    c->r[6] = c->f[12];
    *H(sp + 82) = (uint16_t)c->r[6];
    *H(sp + 50) = (uint16_t)c->r[6];
    ARG(0) = *B(ARG(0) + 3);
    ARG(0) = *H(ARG(0) + ARG(0) + c->r[5]);       /* the colour set's entry */
    *H(sp + 54) = (uint16_t)c->r[17];
    *H(sp + 84) = (uint16_t)ARG(0);
    *H(sp + 68) = (uint16_t)ARG(0);
    *H(sp + 52) = (uint16_t)ARG(0);
    *H(sp + 36) = (uint16_t)ARG(0);
    *H(sp + 38) = (uint16_t)c->r[17];
    *H(sp + 86) = (uint16_t)c->r[20];
    *H(sp + 70) = (uint16_t)c->r[20];
    *H(sp + 72) = (uint16_t)c->r[16];
    *H(sp + 40) = (uint16_t)c->r[16];
    *H(sp + 88) = (uint16_t)c->r[18];
    *H(sp + 56) = (uint16_t)c->r[18];
    c->r[31] = 0x08812BB0u; f_089E1438(c);
    ARG(0) = sp + 0x20;
    c->r[5] = 4;
    c->r[6] = c->r[2];
    c->r[7] = 1;
    c->r[8] = 0;
    c->r[31] = 0x08812BC8u; f_089E1950(c);
    c->r[8] = 4;
advance:
    ARG(0) = (uint32_t)S16(c->r[21]);
    c->r[5] = (uint32_t)S16(c->r[21] + 24);
    c->r[6] = *W(sp + 156);
    ARG(0) += c->r[5];
    *H(c->r[21]) = (uint16_t)ARG(0);
    c->r[5] = c->r[6] + 1;
    ARG(0) = *B(c->r[5]);
    c->r[19] = *W(sp + 152);
    *W(sp + 156) = c->r[5];
    if (ARG(0) != 0) goto glyph;
slot_end:
    /* the slot is freed unless it is kept */
    c->r[31] = 0x08812BFCu; f_088E3550(c);
    if (c->r[2] != 0) { ARG(0) = *W(c->r[21] + 68); goto next_slot; }
    c->r[31] = 0x08812C0Cu; f_088D7E80(c);
    if (c->r[2] != 0) { ARG(0) = *W(c->r[21] + 68); goto next_slot; }
    *B(c->r[19]) = 0;
    c->r[31] = 0x08812C1Cu; f_088E3FE0(c);
    ARG(0) = *W(c->r[21] + 68);
next_slot:
    c->r[19] += 0x10;
    ARG(0) += 1;
    *W(c->r[21] + 68) = ARG(0);
    ARG(0) = (int32_t)ARG(0) < 96;
    c->r[8] = 4;
    if (ARG(0) != 0) goto slot;
    c->f[20] = *W(sp + 192);
    c->f[22] = *W(sp + 196);
    c->f[24] = *W(sp + 200);
    c->r[16] = *W(sp + 204);
    c->r[17] = *W(sp + 208);
    c->r[18] = *W(sp + 212);
    c->r[19] = *W(sp + 216);
    c->r[20] = *W(sp + 220);
    c->r[21] = *W(sp + 224);
    c->r[22] = *W(sp + 228);
    c->r[23] = *W(sp + 232);
    c->r[30] = *W(sp + 236);
    c->r[31] = *W(sp + 240);
    c->r[29] += 0x100;
}
