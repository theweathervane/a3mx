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
void f_0880A3C4(Cpu *c); void f_089E0CF4(Cpu *c); void f_089E0EA4(Cpu *c); void f_089E0EF8(Cpu *c);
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
    c->r[31] = 0x0880B0E8u; f_089E0CF4(c);
    /* the quad: positions, colours, texture rectangle, 4 corners */
    c->r[21] = 0x08AD92B4u;
    *W(0x08AD92A4u) = c->r[21];
    c->r[23] = 0x08AD92C4u;
    ARG(0) = 0x08AD92A4u;
    *W(ARG(0) + 4) = c->r[23];
    c->r[20] = 0x08AD92D4u;
    *W(c->r[29] + 44) = ARG(0);
    c->r[5] = 4;
    *W(ARG(0) + 8) = c->r[20];
    *W(ARG(0) + 12) = c->r[5];
    *W(c->r[29] + 48) = 0;
    *W(c->r[29] + 32) = 0x08A03CF0u;
    *W(c->r[29] + 28) = 0x08A03D04u;
    *W(c->r[29] + 56) = 0x08A03CE6u;
    c->r[5] = 0x08A03CFAu;
    c->r[22] = 0x092E0000u;
    ARG(0) = 0x3F000000u;
    *W(c->r[29] + 52) = c->r[5];
    c->f[22] = ARG(0);                            /* 0.5 */
    c->r[22] = 0x092DF240u;
    c->r[17] = 0x08E70000u;
slot:
    ARG(0) = *B(c->r[22]);
    if (ARG(0) == 0) { ARG(0) = *W(c->r[29] + 48); goto slot_done; }
    /* the slot's place on screen, its width and the font's advance */
    ARG(0) = (uint32_t)S16(c->r[22] + 4);
    c->r[5] = (uint32_t)S16(c->r[22] + 6);
    c->f[12] = ARG(0);
    ARG(0) = *B(c->r[22] + 1);
    c->f[14] = c->r[5];
    c->f[13] = *W(c->r[17] + 23016);
    FSET(c, 12, (float)(int32_t)c->f[12]);
    c->r[5] = *W(c->r[29] + 56);
    FSET(c, 14, (float)(int32_t)c->f[14]);
    c->r[6] = ARG(0) << 1;
    c->r[5] = c->r[6] + c->r[5];
    c->r[6] = 0x08E70000u;
    FSET(c, 20, FS(c, 12) * FS(c, 13));
    c->f[15] = *W(c->r[6] + 23020);
    c->r[6] = (uint32_t)S8(c->r[5]);
    c->r[7] = 0x08E70000u;
    FSET(c, 26, FS(c, 14) * FS(c, 15));
    c->f[12] = *W(c->r[7] + 23044);
    c->f[24] = c->r[6];
    FSET(c, 20, FS(c, 12) + FS(c, 20));
    c->f[14] = *W(c->r[7] + 23052);
    FSET(c, 24, (float)(int32_t)c->f[24]);
    c->r[5] = (uint32_t)S8(c->r[5] + 1);
    c->r[7] = *W(c->r[29] + 52);
    FSET(c, 26, FS(c, 14) + FS(c, 26));
    ARG(0) = ARG(0) + ARG(0);
    c->r[30] = c->r[5] << 24;
    FSET(c, 12, FS(c, 24) * FS(c, 13));
    *W(c->r[29] + 20) = c->r[6];
    ARG(0) = ARG(0) + c->r[7];
    c->r[5] = *B(c->r[22] + 3);
    ARG(0) = (uint32_t)S16(ARG(0));
    c->r[5] = c->r[5] << 24;
    *W(c->r[29] + 40) = c->f[12];
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> 24);
    *H(c->r[29] + 24) = (uint16_t)ARG(0);
    c->r[30] = (uint32_t)((int32_t)c->r[30] >> 24);
    /* the layer's depth */
    c->r[5] += 0x10;
    ARG(0) = 0;
    c->r[31] = 0x0880B224u; f_0880A3C4(c);
    c->f[12] = c->r[2];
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
    c->r[5] = 3;
    c->r[16] -= 33;
    if (ARG(0) != c->r[5]) goto other_font;
    /* font 3: a row's colours, 21 glyphs a row of the 252-wide sheet */
    ARG(0) = 7;
    c->r[31] = 0x0880B270u; f_089E0EA4(c);
    ARG(0) = (uint32_t)((int32_t)((c->r[16] * 3) << 2 << 16) >> 16);
    c->r[5] = 0xFC;
    DIV(c, ARG(0), c->r[5]);
    c->r[6] = *B(c->r[22] + 1);
    c->r[7] = *B(c->r[22] + 2);
    c->r[8] = *W(c->r[29] + 32);
    c->r[7] &= 0x7F;
    c->r[6] = c->r[6] + c->r[6];
    c->r[9] = *W(c->r[29] + 28);
    c->r[7] = c->r[7] << 1 << 2;
    c->r[6] += c->r[8];
    c->r[6] = (uint32_t)S16(c->r[6]);
    c->r[7] += c->r[9];
    c->r[7] = *W(c->r[7]);
    c->r[8] = 0x08AE0000u;
    *W(c->r[23] + 4) = c->r[7];
    *W(0x08AD92C4u) = c->r[7];
    c->r[7] = *B(c->r[22] + 2);
    c->r[8] = 0x08E70000u;
    c->r[7] = (c->r[7] & 0x7F) << 1 << 2;
    c->f[12] = *W(c->r[8] + 23016);
    c->r[7] += c->r[9];
    c->r[7] = *W(c->r[7] + 4);
    FSET(c, 12, FS(c, 24) * FS(c, 12));
    c->r[19] = *W(c->r[29] + 20);
    *W(c->r[23] + 12) = c->r[7];
    *W(c->r[23] + 8) = c->r[7];
    FSET(c, 12, FS(c, 20) + FS(c, 12));
    FSET(c, 12, FS(c, 12) + FS(c, 22));
    c->r[7] = c->lo;
font3_cell:
    /* (0x0880B30C) the glyph's cell: column and row of the sheet */
    DIV(c, ARG(0), c->r[5]);
    ARG(0) = c->r[7] * 3 << 2;
    ARG(0) += c->r[6];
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
    c->r[5] = 0xFFFFFFFFu;
    *W(c->r[23] + 12) = c->r[5];
    *W(c->r[23] + 8) = c->r[5];
    *W(c->r[23] + 4) = c->r[5];
    c->r[19] = *W(c->r[29] + 20);
    c->r[6] = 0x08AE0000u;
    *W(0x08AD92C4u) = c->r[5];
    c->r[5] = *B(c->r[22] + 1);
    c->r[6] = *W(c->r[29] + 32);
    c->r[7] = c->r[5] + c->r[5];
    c->r[6] = c->r[7] + c->r[6];
    c->r[6] = (uint32_t)S16(c->r[6]);
    c->r[7] = 4;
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
    ARG(0) = c->lo + c->r[6];
    c->r[16] = (uint32_t)(int32_t)(int16_t)ARG(0);
    if (c->r[5] == c->r[7]) {
        /* font 4: white */
        ARG(0) = 7;
        c->r[31] = 0x0880B3D4u; f_089E0EA4(c);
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
    c->r[5] = ARG(0) << 7;
    ARG(0) = c->r[5] + (ARG(0) << 4);
    ARG(0) = c->r[16] + ARG(0);
    c->r[16] = (uint32_t)(int32_t)(int16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[16] >> 8);
    c->r[31] = 0x0880B418u; f_089E0EA4(c);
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
    c->r[5] = c->f[13];
    *H(c->r[21] + 12) = (uint16_t)c->r[5];
    *H(0x08AD92B4u) = (uint16_t)c->r[5];
    c->r[31] = 0x0880B46Cu; f_089E0EF8(c);
    c->f[14] = (uint32_t)CVT_TRUNC(c, FS(c, 0));
    c->f[12] = c->f[30];
    ARG(0) = c->f[14];
    *H(c->r[21] + 8) = (uint16_t)ARG(0);
    *H(c->r[21] + 4) = (uint16_t)ARG(0);
    c->r[31] = 0x0880B484u; f_089E0EF8(c);
    ARG(0) = 0x08E70000u;
    c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 0));
    c->f[15] = *W(ARG(0) + 23020);
    FSET(c, 13, FS(c, 28) * FS(c, 15));
    ARG(0) = c->f[12];
    *H(c->r[21] + 6) = (uint16_t)ARG(0);
    *H(c->r[21] + 2) = (uint16_t)ARG(0);
    FSET(c, 12, FS(c, 26) + FS(c, 13));
    FSET(c, 12, FS(c, 12) + FS(c, 22));
    c->r[31] = 0x0880B4ACu; f_089E0EF8(c);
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
    c->r[6] = 0x80000060u;
    *H(c->r[20] + 10) = (uint16_t)c->r[17];
    c->f[12] = *W(c->r[29] + 36);
    c->r[5] = 4;
    c->r[31] = 0x0880B4F8u; f_089E1618(c);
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
