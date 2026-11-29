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
void f_0880A6CC(Cpu *c); void f_08822EAC(Cpu *c); void f_088231C8(Cpu *c); void f_088233BC(Cpu *c);

#define GS 0x08E75910u   /* the game's state */

/* The box's three colour bytes, each four times: +36..+39, +42..+45, +48..+51 (written from
 * the top down as the original does). */
static void box_colours(uint32_t x, uint32_t r, uint32_t g, uint32_t b) {
    *B(x + 39) = (uint8_t)r; *B(x + 38) = (uint8_t)r; *B(x + 37) = (uint8_t)r; *B(x + 36) = (uint8_t)r;
    *B(x + 45) = (uint8_t)g; *B(x + 44) = (uint8_t)g; *B(x + 43) = (uint8_t)g; *B(x + 42) = (uint8_t)g;
    *B(x + 51) = (uint8_t)b; *B(x + 50) = (uint8_t)b; *B(x + 49) = (uint8_t)b; *B(x + 48) = (uint8_t)b;
}

/* the box's place and size: +6 x, +10 y, +14 width, +26 height */
static void box_rect(uint32_t x, uint32_t px, uint32_t py, uint32_t w, uint32_t h) {
    *H(x + 6) = (uint16_t)px; *H(x + 10) = (uint16_t)py; *H(x + 14) = (uint16_t)w; *H(x + 26) = (uint16_t)h;
}

/* The selected box's flash (kinds 5..9 by the cursor 0x08E7591E + base): the box in the
 * flash level 0x08E75920 / green 0x40 / blue 0x80, the level moving by 0x08E75924 and
 * turning back at 0xFE and 0x80; any other box dark. */
static void box_flash(Cpu *c, uint32_t x, uint32_t kind, uint32_t base, int at8) {
    c->r[7] = (uint32_t)S16(GS + 14) + base;
    if (c->r[7] != kind) {
        *B(x + 136) = (uint8_t)c->r[6];
        box_colours(x, 0, 0, c->r[6]);
        return;
    }
    c->r[5] = (uint32_t)S16(GS + 16);
    c->r[7] = 0x40;
    *B(x + 136) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S16(GS + 16);
    box_colours(x, c->r[5], 0x40, c->r[6]);
    if (!at8) {
        c->r[5] = (uint32_t)S16(GS + 16);
        c->r[16] = (uint32_t)S16(GS + 20);
        c->r[6] = 0xFE;
        c->r[5] += c->r[16];
        *H(GS + 16) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)S16(GS + 16);
        int edge = c->r[5] == c->r[6];
        c->r[6] = 0x80;
        if (edge || c->r[5] == c->r[6]) {
            c->r[5] = 0 - c->r[16];
            *H(GS + 20) = (uint16_t)c->r[5];
        }
    } else {
        c->r[6] = (uint32_t)S16(GS + 16);
        c->r[5] = (uint32_t)S16(GS + 20);
        c->r[7] = 0xFE;
        c->r[6] += c->r[5];
        *H(GS + 16) = (uint16_t)c->r[6];
        c->r[16] = (uint32_t)S16(GS + 16);
        int edge = c->r[16] == c->r[7];
        c->r[6] = 0x80;
        if (edge || c->r[16] == c->r[6]) {
            c->r[5] = 0 - c->r[5];
            *H(GS + 20) = (uint16_t)c->r[5];
        }
    }
}

/* The option screen's record box text (kind 1): the play count of 0x092E3EA0 or 0x092E4338
 * (by the game's +53 bit 1; its +352) right-aligned in 0x08A12E54 +7..+12 (a 0, and spaces
 * on the left), the play time 0x08E7599D..9F (hours, minutes, seconds; minutes in fifths of
 * three) as digit pairs at +19.., and the +357 count at +39 / +40. Its rect and colour 0. */
static void record_text(Cpu *c, uint32_t x) {
    c->r[5] = (uint32_t)S8(ARG(0) + 53) & 1;
    c->r[10] = 0x08A12E54u;
    c->r[8] = 0xA;
    c->r[5] = c->r[5] == 0 ? 0x092E4338u : 0x092E3EA0u;
    c->r[6] = *W(c->r[5] + 352);
    c->r[7] = 12;
    if (c->r[6] != 0) {
        c->r[11] = 0xA;
        do {
            DIVU(c, c->r[6], c->r[11]);
            c->r[2] = c->r[7] + c->r[10];
            c->r[3] = c->hi;
            DIVU(c, c->r[6], c->r[11]);
            c->r[6] = c->r[3] + 0x30;
            *B(c->r[2]) = (uint8_t)c->r[6];
            c->r[6] = c->lo;
            c->r[7] -= 1;
        } while (c->r[6] != 0);
    }
    c->r[6] = 12;
    {
        int none = c->r[7] == c->r[6];
        c->r[6] = (int32_t)c->r[7] < 6;
        if (none) {
            c->r[6] = 0x30;
            c->r[11] = c->r[7] + c->r[10];
            *B(c->r[11]) = '0';
            c->r[7] -= 1;
            c->r[6] = (int32_t)c->r[7] < 6;
        }
    }
    {
        int full = c->r[6] != 0;
        c->r[6] = 0x20;
        if (!full) {
            c->r[11] = c->r[7] + c->r[10];
            do {
                c->r[7] -= 1;
                *B(c->r[11]) = ' ';
                c->r[11] = (int32_t)c->r[7] < 6;
                int more = c->r[11] == 0;
                c->r[11] = c->r[7] + c->r[10];
                if (!more) break;
            } while (1);
        }
    }
    /* the play time */
    c->r[6] = (uint32_t)S8(ARG(0) + 141);
    DIV(c, c->r[6], c->r[8]);
    c->r[6] = (uint32_t)S8(ARG(0) + 143);
    c->r[11] = c->r[6] << 2;
    c->r[6] += c->r[11];
    c->r[7] = 3;
    c->r[11] = c->lo + 0x30;
    *B(c->r[10] + 19) = (uint8_t)c->r[11];
    c->r[11] = (uint32_t)S8(ARG(0) + 141);
    DIV(c, c->r[11], c->r[8]);
    c->r[11] = c->hi + 0x30;
    DIV(c, c->r[6], c->r[7]);
    *B(c->r[10] + 20) = (uint8_t)c->r[11];
    c->r[6] = (uint32_t)S8(ARG(0) + 142);
    c->r[7] = c->lo;
    DIV(c, c->r[6], c->r[8]);
    c->r[6] = c->lo + 0x30;
    *B(c->r[10] + 22) = (uint8_t)c->r[6];
    DIV(c, c->r[7], c->r[8]);
    ARG(0) = (uint32_t)S8(ARG(0) + 142);
    c->r[6] = c->lo;
    DIV(c, ARG(0), c->r[8]);
    ARG(0) = c->r[6] + 0x30;
    *B(c->r[10] + 25) = (uint8_t)ARG(0);
    ARG(0) = c->hi;
    DIV(c, c->r[7], c->r[8]);
    ARG(0) += 0x30;
    *B(c->r[10] + 23) = (uint8_t)ARG(0);
    ARG(0) = c->hi + 0x30;
    *B(c->r[10] + 26) = (uint8_t)ARG(0);
    /* the +357 count, a space for one digit */
    ARG(0) = (uint32_t)S8(c->r[5] + 357);
    c->r[6] = (int32_t)ARG(0) < 10;
    if (c->r[6] != 0) {
        ARG(0) = 0x20;
        *B(c->r[10] + 39) = ' ';
    } else {
        DIV(c, ARG(0), c->r[8]);
        ARG(0) = c->lo + 0x30;
        *B(c->r[10] + 39) = (uint8_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[5] + 357);
    DIV(c, ARG(0), c->r[8]);
    ARG(0) = 0x38; c->r[5] = 0x180; c->r[6] = 0x24; c->r[8] = 0;
    c->r[7] = c->hi + 0x30;
    *B(c->r[10] + 40) = (uint8_t)c->r[7];
    box_rect(x, 0, 0x38, 0x180, 0x24);
}

/* (x): an option screen box (+129 its kind, +128 its state). The first time it is set up
 * (unless the cursor 0x08E7591E is 0xFF for kinds 5..7): shown, its rect by kind from the
 * 0x089FEA08 table's cases (the title, the record text, the three rows, the six choices,
 * the language and the message boxes) and its colour from the 0x08A12E36 table (3 bytes,
 * index t0 for kinds past 11). Afterwards by kind (the 0x089FEA38 table): 2..4 the rows
 * cycle their colour and slide in (+98 the delay), with their text (0x0880A6CC); 5..7 and
 * 8..9 the choice under the cursor flashes; 11 the message box opens (0x08822EAC), waits for
 * the game's step 0xB to close it (0x088231C8), then shrinks away (0x088233BC). A 0x30
 * frame keeping s0 / s1. */
SFA_FUNC(088441AC, option_box_step) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    uint32_t x = ARG(0);
    c->r[16] = x;
    c->r[9] = *B(x + 128);
    ARG(0) = GS;
    *W(c->r[29] + 36) = c->r[17];
    *W(c->r[29] + 40) = c->r[31];
    uint32_t kind = *B(x + 129);
    c->r[5] = kind;
    if (c->r[9] == 0) {
        /* the set-up */
        c->r[6] = 5;
        if (kind == 5 || (c->r[6] = 6, kind == 6) || (c->r[6] = 7, kind == 7)) {
            c->r[6] = (uint32_t)S16(GS + 14);
            c->r[7] = 0xFF;
            if (c->r[6] == c->r[7]) goto out;
        }
        c->r[6] = c->r[9] + 1;
        c->r[7] = 1;
        *B(x + 128) = (uint8_t)c->r[6];
        *B(x + 93) = 1;
        c->r[6] = 7;
        *B(x + 2) = 0;
        *B(x + 55) = 7;
        c->r[6] = 0x80;
        *B(x + 56) = 0;
        *B(x + 136) = 0x80;
        *B(x + 3) = 0;
        *H(x + 12) = 0;
        *H(x + 24) = 0;
        c->r[6] = kind < 12;
        c->r[9] = 0x08A12E36u;
        if (c->r[6] != 0) {
            c->r[5] = kind << 2;
            c->r[1] = *W(0x089FEA08u + c->r[5]);    /* the original's jump table */
            switch (kind) {
            case 0:  ARG(0) = 0x22; c->r[5] = 0x180; box_rect(x, 0, 0xEA, 0x180, 0x22); c->r[8] = 0; break;
            case 1:  record_text(c, x); break;
            case 2:  ARG(0) = 0x78; c->r[5] = 4; box_rect(x, 0xFFFFFF58u, 0xB4, 0x78, 4); c->r[8] = 1; break;
            case 3:  ARG(0) = 0x78; c->r[5] = 4; box_rect(x, 0xFFFFFF58u, 0xA0, 0x78, 4); c->r[8] = 1; break;
            case 4:  ARG(0) = 0x78; c->r[5] = 4; box_rect(x, 0xFFFFFF58u, 0x8C, 0x78, 4); c->r[8] = 1; break;
            case 5: case 6: case 7: {
                static const uint16_t px[3] = { 0x40, 0xA0, 0x100 };
                *B(x + 93) = 0;
                ARG(0) = 0x40;
                c->r[5] = 0x10;
                box_rect(x, px[kind - 5], 0x30, 0x40, 0x10);
                *B(x + 56) = 0;
                c->r[8] = 2;
                break;
            }
            case 8: case 9:
                ARG(0) = 9; c->r[5] = 0x10;
                box_rect(x, kind == 8 ? 0x60 : 0xE0, 0x30, 0x40, 0x10);
                *B(x + 56) = 9;
                c->r[8] = 2;
                break;
            case 10:
                ARG(0) = *B(x + 130);
                if (ARG(0) != 0) { c->r[5] = 0x45; *H(x + 6) = 0x123; *H(x + 14) = 0x45; }
                else { c->r[5] = 0x65; *H(x + 6) = 0x103; *H(x + 14) = 0x65; }
                ARG(0) = 0x58; c->r[5] = 0x20;
                *H(x + 10) = 0x58;
                *H(x + 26) = 0x20;
                *B(x + 56) = 0;
                c->r[8] = 9;
                break;
            default: /* 11 */
                ARG(0) = 0x20;
                *B(x + 93) = 0;
                c->r[5] = 0x36;
                *H(x + 6) = 0x20;
                *H(x + 10) = 0x36;
                *H(x + 12) = 0;
                *H(x + 24) = 0;
                *B(x + 56) = 0;
                c->r[8] = 9;
                break;
            }
        }
        /* its colour: three bytes at 0x08A12E36 + 3 t0 */
        ARG(0) = c->r[8] + c->r[8] + c->r[8] + c->r[9];
        c->r[5] = *B(ARG(0));
        uint32_t r = c->r[5];
        c->r[5] = *B(ARG(0) + 1);
        uint32_t g = c->r[5];
        ARG(0) = *B(ARG(0) + 2);
        box_colours(x, r, g, ARG(0));
        goto out;
    }
    /* afterwards, by kind */
    c->r[6] = kind - 2;
    c->r[7] = c->r[6] < 10;
    if (c->r[7] == 0) goto out;
    c->r[1] = *W(0x089FEA38u + (c->r[6] << 2));     /* the original's jump table */
    switch (kind) {
    case 2: case 3: case 4: {
        /* the rows: their colour cycles (states 1..6), then they slide in */
        c->r[7] = *B(x + 130);
        ARG(0) = (uint32_t)S16(x + 6);
        c->r[6] = 0x08A12E54u;
        c->r[8] = *H(x + 98);
        if (c->r[7] != 0) {
            c->r[7] += 1;
            *B(x + 130) = (uint8_t)c->r[7];
            c->r[9] = c->r[7] & 0xFF;
            c->r[10] = 7;
            c->r[7] = 0x08A12E36u;
            if (c->r[9] == c->r[10]) { c->r[9] = 1; *B(x + 130) = 1; }
            c->r[9] = *B(x + 130);
            c->r[10] = c->r[9] + c->r[9];
            c->r[9] = c->r[9] + c->r[10];
            c->r[7] = c->r[9] + c->r[7];
            box_colours(x, *B(c->r[7] + 6), *B(c->r[7] + 7), *B(c->r[7] + 8));
            c->r[9] = *B(c->r[7] + 7);
            c->r[7] = *B(c->r[7] + 8);
        }
        {
            int waiting = c->r[8] != 0;
            c->r[7] = c->r[8] - 1;
            if (waiting) {
                *H(x + 98) = (uint16_t)c->r[7];
                c->r[7] = kind << 4;
            } else {
                c->r[7] = 0x18;
                int there = ARG(0) == c->r[7];
                c->r[7] = kind << 4;
                if (!there) {
                    ARG(0) += 0x10;
                    *H(x + 6) = (uint16_t)ARG(0);
                    ARG(0) = (uint32_t)S16(x + 6);
                    c->r[7] = kind << 4;
                }
            }
        }
        /* the row's text: 0x08A12E38 + 14 kind, at its x + 8, y 20 kind + 8 */
        c->r[7] = c->r[7] - kind - kind;
        c->r[6] += 0xFFFFFFE4u;
        ARG(0) += 8;
        c->r[8] = kind << 4;
        c->r[9] = c->r[7] + c->r[6];
        c->r[5] = kind << 2;
        c->r[6] = (uint32_t)(int32_t)(int16_t)ARG(0);
        ARG(0) = c->r[8] + c->r[5] + 8;
        c->r[7] = (uint32_t)(int32_t)(int16_t)ARG(0);
        ARG(0) = c->r[9]; c->r[5] = 1; c->r[8] = 9;
        c->r[31] = 0x0884476Cu; f_0880A6CC(c);
        break;
    }
    case 5: case 6: case 7:
        c->r[7] = *H(GS + 8);
        c->r[8] = 0xD;
        c->r[6] = 0x80;
        if (c->r[7] == c->r[8]) { c->r[7] = 1; *B(x + 93) = 1; }
        box_flash(c, x, kind, 5, 0);
        break;
    case 8: case 9:
        c->r[7] = *H(GS + 8);
        c->r[8] = 2;
        c->r[6] = 0x80;
        if (c->r[7] == c->r[8]) *B(x + 56) = 0;
        box_flash(c, x, kind, 8, 1);
        break;
    case 11: {
        c->r[5] = *B(x + 130);
        c->r[17] = 1;
        if (c->r[5] == 0) {
            /* opens on the game's step 4 */
            ARG(0) = *H(GS + 8);
            c->r[6] = 4;
            int go = ARG(0) == c->r[6];
            ARG(0) = c->r[5] + 1;
            if (go) { c->r[5] = 1; *B(x + 130) = (uint8_t)ARG(0); *B(x + 93) = 1; }
            break;
        }
        c->r[6] = 2;
        if (c->r[5] == c->r[17]) {
            /* growing to 176 by 11, then the message (0x08822EAC) */
            ARG(0) = (uint32_t)S16(x + 14);
            c->r[6] = (uint32_t)S16(x + 26);
            ARG(0) += 0xB;
            *H(x + 14) = (uint16_t)ARG(0);
            ARG(0) = c->r[6] + 2;
            c->r[6] = (uint32_t)S16(x + 14);
            *H(x + 26) = (uint16_t)ARG(0);
            ARG(0) = (int32_t)c->r[6] < 176;
            int growing = ARG(0) != 0;
            ARG(0) = c->r[5] + 1;
            if (growing) break;
            c->r[5] = 0xB0;
            *B(x + 130) = (uint8_t)ARG(0);
            *H(x + 14) = 0xB0;
            *H(x + 26) = 0x20;
            ARG(0) = 0x80; c->r[5] = 9;
            c->r[31] = 0x0884498Cu; f_08822EAC(c);
            *H(c->r[2] + 18) = 0x78;
            *H(c->r[2] + 22) = 0x26;
            ARG(0) = *H(x + 98);
            *B(c->r[2] + 78) = 0;
            *H(c->r[2] + 84) = (uint16_t)ARG(0);
            ARG(0) = 0xA;
            c->r[5] = 0x26;
            *B(c->r[2] + 12) = (uint8_t)c->r[17];
            *B(c->r[2] + 13) = 0xA;
            *W(x + 124) = c->r[2];
            break;
        }
        if (c->r[5] == c->r[6]) {
            /* closed on the game's step 0xB */
            ARG(0) = *H(GS + 8);
            c->r[5] = 0xB;
            if (ARG(0) != c->r[5]) break;
            ARG(0) = *W(x + 124); c->r[31] = 0x088449DCu; f_088231C8(c);
            ARG(0) = (uint32_t)*B(x + 130) + 1;
            *B(x + 130) = (uint8_t)ARG(0);
            break;
        }
        /* shrinking away, then gone (0x088233BC) */
        ARG(0) = (uint32_t)S16(x + 14);
        c->r[5] = (uint32_t)S16(x + 26);
        ARG(0) += 0xFFFFFFF5u;
        *H(x + 14) = (uint16_t)ARG(0);
        ARG(0) = c->r[5] - 2;
        c->r[5] = (uint32_t)S16(x + 14);
        *H(x + 26) = (uint16_t)ARG(0);
        if (c->r[5] != 0) break;
        ARG(0) = x; c->r[31] = 0x08844A10u; f_088233BC(c);
        break;
    }
    default: /* 10: nothing */
        break;
    }
out:
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}
#undef GS
