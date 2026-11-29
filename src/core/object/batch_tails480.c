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

void f_088D5E44(Cpu *c); void f_088233BC(Cpu *c);

/* A help line drawn (0x0880A6CC (text, align, x, y, colour)) and given priority 2 (+12). */
static void help_text(Cpu *c, uint32_t text, uint32_t align, uint32_t x, uint32_t y, uint32_t col,
                      uint32_t back) {
    ARG(0) = text; c->r[5] = align; c->r[6] = x; c->r[7] = y; c->r[8] = col;
    c->r[31] = back; f_0880A6CC(c);
    *B(c->r[2] + 12) = 2;
}

/* The two choice texts at y, coloured by the selection (0x08E75910's +10) from 0x08A12E1E. */
static void help_choices(Cpu *c, uint32_t colours, uint32_t y, uint32_t back1, uint32_t back2) {
    ARG(0) = *H(c->r[17] + 10);
    c->r[5] = 0x08A10000u;
    help_text(c, 0x089FE9FCu, 2, 0xF8, y, *B(ARG(0) + colours), back1);
    ARG(0) = *H(c->r[17] + 10) ^ 1;
    help_text(c, 0x089FEA00u, 2, 0x138, y, *B(ARG(0) + colours), back2);
}

/* (box): the pause menu's help box (0x08E75910's +8 the page, +10 the choice; 0x088D5E44 whether it
 * is the confirm form). Closed (+128 clear) it opens on pages 0xA / 0xD / 0x12 (or 5 / 8 in the
 * confirm form): counted (+128), shown (+93), placed (x 0xF8, +10 0x26 / 0x2B by form, size 0x30 x
 * 0x10) and coloured white over grey. Open, it closes on pages 0xB / 0xE / 0x10 (6 / 9 in the
 * confirm form; 0xB there frees it, 0x088233BC); otherwise it follows the choice (x 0xF8 + choice *
 * 64, width 0x30 - choice * 16) and draws the page's question (0x08A12E20 / 0x08A12E28 / 0x089FE9F0)
 * and its two choices (s0..s2 and ra kept at +32, 0x30 frame). */
SFA_FUNC(08843DB0, pause_help_box) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 36) = c->r[17];
    c->r[5] = *B(ARG(0) + 128);
    c->r[17] = 0x08E75910u;
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 40) = c->r[18];
    *W(c->r[29] + 44) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        c->r[31] = 0x08843DE0u; f_088D5E44(c);
        int open = 0;
        if (c->r[2] == 0) {
            ARG(0) = *H(c->r[17] + 8);
            c->r[5] = 0xA;
            if (ARG(0) == c->r[5]) { c->r[5] = 0xD; open = 1; }
            else {
                c->r[5] = 0xD;
                int d = ARG(0) == c->r[5];
                c->r[5] = 0x12;
                if (d || ARG(0) == c->r[5]) open = 1;
            }
        }
        if (!open) {
            c->r[31] = 0x08843E10u; f_088D5E44(c);
            if (c->r[2] == 0) goto out;
            ARG(0) = *H(c->r[17] + 8);
            c->r[5] = 5;
            int five = ARG(0) == c->r[5];
            c->r[5] = 8;
            if (!five && ARG(0) != c->r[5]) goto out;
        }
        ARG(0) = *B(c->r[16] + 128);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 128) = (uint8_t)ARG(0);
        *B(c->r[16] + 93) = (uint8_t)c->r[5];
        ARG(0) = 7;
        *B(c->r[16] + 2) = 0;
        c->r[5] = 9;
        *B(c->r[16] + 55) = (uint8_t)ARG(0);
        c->r[17] = 0x80;
        *B(c->r[16] + 56) = (uint8_t)c->r[5];
        *B(c->r[16] + 136) = (uint8_t)c->r[17];
        ARG(0) = 0xF8;
        *B(c->r[16] + 3) = 0;
        *H(c->r[16] + 6) = (uint16_t)ARG(0);
        c->r[31] = 0x08843E70u; f_088D5E44(c);
        ARG(0) = c->r[2] != 0 ? 0x26 : 0x2B;
        *H(c->r[16] + 10) = (uint16_t)ARG(0);
        *H(c->r[16] + 12) = 0;
        ARG(0) = 0x30;
        *H(c->r[16] + 24) = 0;
        c->r[5] = 0x10;
        *H(c->r[16] + 14) = (uint16_t)ARG(0);
        ARG(0) = 0xFF;
        *H(c->r[16] + 26) = (uint16_t)c->r[5];
        for (int i = 3; i >= 0; i--) *B(c->r[16] + 36 + i) = (uint8_t)ARG(0);
        for (int i = 3; i >= 0; i--) *B(c->r[16] + 42 + i) = 0;
        for (int i = 3; i >= 0; i--) *B(c->r[16] + 48 + i) = (uint8_t)c->r[17];
        goto out;
    }
    c->r[31] = 0x08843EE0u; f_088D5E44(c);
    if (c->r[2] == 0) {
        ARG(0) = *H(c->r[17] + 8);
        c->r[5] = 0xB;
        int shut = ARG(0) == c->r[5];
        if (!shut) {
            c->r[5] = 0xE;
            shut = ARG(0) == c->r[5];
            c->r[5] = 0x10;
            if (!shut) shut = ARG(0) == c->r[5];
        } else c->r[5] = 0xE;
        if (shut) goto close;
    }
    c->r[31] = 0x08843F10u; f_088D5E44(c);
    if (c->r[2] != 0) {
        ARG(0) = *H(c->r[17] + 8);
        c->r[5] = 6;
        int shut = ARG(0) == c->r[5];
        c->r[5] = 9;
        if (shut) goto close;
        shut = ARG(0) == c->r[5];
        c->r[5] = 0xB;
        if (shut) goto close;
        if (ARG(0) == c->r[5]) {
            ARG(0) = c->r[16]; c->r[31] = 0x08843F9Cu; f_088233BC(c);
            goto out;
        }
    }
    ARG(0) = *H(c->r[17] + 10);
    c->r[5] = 0x30;
    ARG(0) = (ARG(0) << 6) + 0xF8;
    *H(c->r[16] + 6) = (uint16_t)ARG(0);
    ARG(0) = *H(c->r[17] + 10) << 4;
    ARG(0) = c->r[5] - ARG(0);
    *H(c->r[16] + 14) = (uint16_t)ARG(0);
    c->r[31] = 0x08843F84u; f_088D5E44(c);
    ARG(0) = *H(c->r[17] + 8);
    if (c->r[2] == 0) {
        c->r[5] = 0xA;
        c->r[16] = 2;
        if (ARG(0) == c->r[5]) {
            help_text(c, 0x08A12E20u, 1, 0xF8, 0xB5, 2, 0x08843FFCu);
        } else {
            c->r[5] = 0xD;
            int d = ARG(0) == c->r[5];
            c->r[5] = 0x12;
            if (d) {
                help_text(c, 0x08A12E28u, 1, 0xF8, 0xB5, 2, 0x0884402Cu);
            } else {
                int t = ARG(0) == c->r[5];
                c->r[5] = 0x13;
                if (!t && ARG(0) != c->r[5]) goto choices_dim;
                help_text(c, 0x089FE9F0u, 1, 0xF8, 0xB5, 2, 0x08844060u);
            }
        }
    choices_dim:
        c->r[18] = 0x08A12E1Eu;
        help_choices(c, c->r[18], 0xC5, 0x08844090u, 0x088440BCu);
        goto out;
    }
    c->r[5] = 5;
    int five = ARG(0) == c->r[5];
    c->r[5] = 8;
    if (five) {
        c->r[16] = 2;
        help_text(c, 0x08A12E20u, 1, 0xF8, 0xBA, 2, 0x088440ECu);
        ARG(0) = *H(c->r[17] + 8);
        c->r[5] = 0xB;
    } else if (ARG(0) == c->r[5]) {
        c->r[5] = 0xB;
        c->r[16] = 2;
        help_text(c, 0x08A12E28u, 1, 0xF8, 0xBA, 2, 0x08844120u);
        ARG(0) = *H(c->r[17] + 8);
        c->r[5] = 0xB;
    } else {
        c->r[5] = 0xB;
    }
    if (ARG(0) == c->r[5]) goto out;
    c->r[16] = 0x08A12E1Eu;
    c->r[18] = 2;
    help_choices(c, c->r[16], 0xCA, 0x08844164u, 0x08844190u);
    goto out;
close:
    *B(c->r[16] + 93) = 0;
    *B(c->r[16] + 128) = 0;
out:
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

/* A 1..99 count (v + 1 as a halfword, at most 99) written as two characters at dst + 12 (a space for
 * no tens; r10 10, r11 ' '). */
static void record_count(Cpu *c, uint32_t v, uint32_t dst) {
    c->r[3] = (uint32_t)(int32_t)(int16_t)(v + 1);
    c->r[8] = (int32_t)c->r[3] < 99;
    if (c->r[8] == 0) c->r[3] = 99;
    c->r[8] = (int32_t)c->r[3] < 10;
    if (c->r[8] != 0) {
        *B(dst + 12) = (uint8_t)c->r[11];
    } else {
        DIV(c, c->r[3], c->r[10]);
        c->r[8] = c->lo + 0x30;
        *B(dst + 12) = (uint8_t)c->r[8];
    }
    DIV(c, c->r[3], c->r[10]);
    c->r[8] = c->hi + 0x30;
    *B(dst + 13) = (uint8_t)c->r[8];
}

/* (panel, +88 the results): the training results panel for the side 0x08E75910's +53 picks (that
 * side's +784 record). On its first step (+5) the texts are built: the mode's two names (0x08A12550 by
 * +2, its byte into 0x08A12554 and 0x08A12564), the mode count (+6 + mode) and level (+4) into 0x08A12564 /
 * 0x08A12573, and five result rows (19 bytes each from 0x08A12582): the score (+2, '-' for above 0 else '+', and two
 * digits of its size) and the time (+12, as seconds.frames by 100). Each step its flash colour (+82,
 * 1..7, held at 2 from page 6 on or while +6 is 2) is advanced and the heading, the two counts and the rows
 * drawn (a row in white when its +12 matches its +22 best, else the mode's colour from
 * 0x08A125E1) (s0..s5 and ra kept at +32, 0x40 frame). */
SFA_FUNC(08840018, training_results) {
    c->r[29] -= 0x40;
    *W(c->r[29] + 44) = c->r[19];
    c->r[19] = ARG(0);
    *W(c->r[29] + 48) = c->r[20];
    c->r[20] = *W(c->r[19] + 88);
    c->r[5] = 0x08E75910u;
    c->r[10] = *B(c->r[19] + 5);
    ARG(0) = (uint32_t)S8(c->r[5] + 53);
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 40) = c->r[18];
    c->r[8] = 0x08A10000u;
    *W(c->r[29] + 36) = c->r[17];
    c->r[9] = ARG(0) & 1;
    c->r[6] = 0x64;
    c->r[17] = 0x08A12564u;
    c->r[16] = 0x08A12573u;
    c->r[18] = 0x08A12582u;
    c->r[7] = 2;
    *W(c->r[29] + 52) = c->r[21];
    *W(c->r[29] + 56) = c->r[31];
    ARG(0) = 0x08A10000u;
    c->r[21] = c->r[9] == 0 ? 0x092E4338u : 0x092E3EA0u;
    c->r[21] = *W(c->r[21] + 784);
    if (c->r[10] == 0) {
        c->r[9] = c->r[10] + 1;
        c->r[10] = 1;
        *B(c->r[19] + 5) = (uint8_t)c->r[9];
        *H(c->r[19] + 82) = (uint16_t)c->r[10];
        c->r[10] = 0x08A12550u;
        c->r[9] = *B((uint32_t)S8(c->r[21] + 2) + c->r[10] + 1);
        *B(ARG(0) + 9556) = (uint8_t)c->r[9];
        c->r[9] = *B((uint32_t)S8(c->r[21] + 2) + c->r[10] + 1);
        *B(c->r[8] + 9572) = (uint8_t)c->r[9];
        c->r[8] = (uint32_t)S8(c->r[21] + 2);
        c->r[8] = *B(c->r[21] + c->r[8] + 6);
        c->r[10] = 0xA;
        c->r[8] = (uint32_t)(int32_t)(int16_t)(c->r[8] & 0xFF);
        c->r[11] = 0x20;
        record_count(c, c->r[8], c->r[17]);
        record_count(c, *B(c->r[21] + 4), c->r[16]);
        c->r[15] = 0; c->r[3] = 0x2B; c->r[12] = 0x2D;
        c->r[14] = c->r[20]; c->r[13] = c->r[18];
        do {
            /* the score: sign and two digits */
            c->r[2] = (uint32_t)S16(c->r[14] + 2);
            int pos = (int32_t)c->r[2] > 0;
            c->r[8] = 0 - c->r[2];
            if (!pos) {
                c->r[2] = (uint32_t)(int32_t)(int16_t)c->r[8];
                DIV(c, c->r[2], c->r[10]);
                *B(c->r[13] + 10) = (uint8_t)c->r[3];
            } else {
                DIV(c, c->r[2], c->r[10]);
                *B(c->r[13] + 10) = (uint8_t)c->r[12];
            }
            c->r[9] = (int32_t)c->r[2] < 10;
            c->r[8] = c->hi + 0x30;
            if (c->r[9] != 0) {
                *B(c->r[13] + 11) = (uint8_t)c->r[11];
            } else {
                DIV(c, c->r[2], c->r[10]);
                c->r[9] = c->lo + 0x30;
                *B(c->r[13] + 11) = (uint8_t)c->r[9];
            }
            *B(c->r[13] + 12) = (uint8_t)c->r[8];
            /* the time: seconds and hundredths */
            c->r[8] = (uint32_t)S16(c->r[14] + 12);
            c->r[9] = (int32_t)c->r[8] < 100;
            if (c->r[9] == 0) {
                DIV(c, c->r[8], c->r[6]);
                c->r[9] = c->hi;
                DIV(c, c->r[8], c->r[6]);
                c->r[8] = (uint32_t)(int32_t)(int16_t)c->r[9];
                c->r[9] = (int32_t)c->r[8] < 10;
                c->r[2] = c->lo;
                DIV(c, c->r[8], c->r[10]);
                c->r[2] += 0x30;
                *B(c->r[13] + 15) = (uint8_t)c->r[2];
                c->r[2] = c->hi + 0x30;
            } else {
                DIV(c, c->r[8], c->r[10]);
                *B(c->r[13] + 15) = (uint8_t)c->r[11];
                c->r[9] = (int32_t)c->r[8] < 10;
                c->r[2] = c->hi + 0x30;
            }
            int blank = 0;
            if (c->r[9] != 0) {
                c->r[9] = (uint32_t)S16(c->r[14] + 12);
                c->r[9] = (int32_t)c->r[9] < 10;
                blank = c->r[9] != 0;
            }
            if (blank) {
                *B(c->r[13] + 16) = (uint8_t)c->r[11];
            } else {
                DIV(c, c->r[8], c->r[10]);
                c->r[8] = c->lo + 0x30;
                *B(c->r[13] + 16) = (uint8_t)c->r[8];
            }
            *B(c->r[13] + 17) = (uint8_t)c->r[2];
            c->r[15] += 1;
            c->r[14] += 2;
            c->r[8] = (int32_t)c->r[15] < 5;
            c->r[13] += 0x13;
        } while (c->r[8] != 0);
    }
    /* the flash colour */
    c->r[6] = *H(c->r[5] + 8);
    c->r[6] = (int32_t)c->r[6] < 6;
    int hold = c->r[6] == 0;
    if (!hold) {
        c->r[5] = *H(c->r[5] + 6);
        hold = c->r[5] == c->r[7];
    }
    if (hold) {
        *H(c->r[19] + 82) = (uint16_t)c->r[7];
    } else {
        c->r[5] = (uint32_t)S16(c->r[19] + 82);
        c->r[6] = 8;
        c->r[5] += 1;
        c->r[7] = c->r[5] << 16;
        *H(c->r[19] + 82) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
        int wrap = c->r[5] == c->r[6];
        c->r[5] = 1;
        if (wrap) *H(c->r[19] + 82) = (uint16_t)c->r[5];
    }
    /* the heading and counts */
    ARG(0) += 0x2554;
    c->r[5] = 1; c->r[6] = 0xD8; c->r[7] = 0x58; c->r[8] = 9;
    c->r[31] = 0x08840300u; f_0880A6CC(c);
    c->r[5] = (uint32_t)S16(c->r[19] + 82);
    ARG(0) = c->r[17];
    c->r[8] = c->r[5] & 0xFF;
    c->r[5] = 1; c->r[6] = 0x10; c->r[7] = 0x54;
    c->r[31] = 0x0884031Cu; f_0880A6CC(c);
    c->r[8] = (uint32_t)S16(c->r[19] + 82) & 0xFF;
    ARG(0) = c->r[16];
    c->r[5] = 1; c->r[6] = 0x10; c->r[7] = 0x64;
    c->r[31] = 0x08840338u; f_0880A6CC(c);
    /* the rows */
    c->r[17] = c->r[20];
    c->r[16] = c->r[18];
    c->r[19] = 0;
    c->r[18] = 0x70;
    c->r[20] = 0x08A125E1u;
    do {
        c->r[5] = (uint32_t)S16(c->r[17] + 12);
        c->r[6] = (uint32_t)S16(c->r[17] + 22);
        ARG(0) = (uint32_t)(int32_t)(int16_t)c->r[18];
        if (c->r[5] == c->r[6]) {
            c->r[7] = ARG(0);
            ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0xD8; c->r[8] = 3;
            c->r[31] = 0x0884037Cu; f_0880A6CC(c);
        } else {
            c->r[5] = (uint32_t)S8(c->r[21] + 2);
            c->r[7] = ARG(0);
            c->r[5] += c->r[20];
            c->r[8] = *B(c->r[5] + 1);
            ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0xD8;
            c->r[31] = 0x088403A4u; f_0880A6CC(c);
        }
        c->r[19] += 1;
        c->r[17] += 2;
        c->r[16] += 0x13;
        ARG(0) = (int32_t)c->r[19] < 5;
        c->r[18] += 8;
    } while (ARG(0) != 0);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[19] = *W(c->r[29] + 44);
    c->r[20] = *W(c->r[29] + 48);
    c->r[21] = *W(c->r[29] + 52);
    c->r[31] = *W(c->r[29] + 56);
    c->r[29] += 0x40;
}

/* The full-stock blink frame (r8 the frame counter): 0x1D, 0x1E, 0x1F, then 0x1E (r9 left as used). */
static void stock_blink(Cpu *c) {
    c->r[9] = (c->r[8] & 3) < 3;
    if (c->r[9] != 0) {
        c->r[8] = ((c->r[8] & 3) + 0x1D) & 0xFFFF;
    } else {
        c->r[9] = c->r[8];
        c->r[8] = 0x21;
        c->r[8] = (c->r[8] - (c->r[9] & 3)) & 0xFFFF;
    }
}

/* (_, fighter, side): a side's super gauge on the HUD (0x092E51C0, side records 20 bytes on): the
 * bar's frame (0x34C / 0x3DD + gauge +366), the stock count (gauge past 48 / 96 / 144), the gauge
 * picture (0x1D on, the full-stock blink at 3 stocks, the level's flash in mode 1, the low-gauge
 * blink in mode 2 under 72 unless +251), the 'MAX' sign (0x167, flashing on frames 43 / 85 of 128) at
 * 3 stocks, the stock digit, its x (0xB1 - gauge left, 0xD0 + gauge right), the shown stock (0x08B02714
 * + side) tracking the gauge for the in-play fighter, the colour by +194 or the bar's mode, and the
 * picture's palette (0x092D9E00's +64 + frame * 32, 0x0880AEA8 slot 0xF / 0x11) (ra kept at +32). */
SFA_FUNC(0889192C, super_gauge) {
    c->r[29] -= 0x30;
    ARG(0) = c->r[6] << 4;
    c->r[7] = c->r[6] << 2;
    c->r[10] = ARG(0) + c->r[7];
    ARG(0) = 0x092E51C0u;
    c->r[3] = 0x08B00000u;
    c->r[12] = 0x08B02714u;
    c->r[24] = (uint32_t)S16(c->r[5] + 366);
    c->r[10] = ARG(0) + c->r[10];
    c->r[11] = 1;
    c->r[2] = 2;
    c->r[13] = c->r[6] + c->r[12];
    *W(c->r[29] + 32) = c->r[31];
    c->r[14] = 0x092D9E00u;
    int right = c->r[6] != 0;
    c->r[7] = ARG(0) + (right ? 0xAB4 : 0x474);
    c->r[8] = c->r[24] + (right ? 0x3DD : 0x34C);
    *H(c->r[7] + 60) = (uint16_t)c->r[8];
    c->r[24] = (uint32_t)S16(c->r[5] + 366);
    c->r[15] = (uint32_t)S8(c->r[10] + 17);
    c->r[7] = (int32_t)c->r[24] < 48;
    c->r[8] = (int32_t)c->r[24] < 96;
    c->r[9] = (int32_t)c->r[24] < 144;
    /* the stocks */
    c->r[25] = c->r[7];
    c->r[7] = 0;
    if (c->r[25] == 0) c->r[7] = c->r[11];
    if (c->r[8] == 0) c->r[7] += 1;
    if (c->r[9] == 0) c->r[7] += 1;
    /* the gauge picture */
    c->r[8] = 0x1D;
    if ((int32_t)c->r[7] > 0) {
        c->r[9] = (int32_t)c->r[7] < 3;
        int under3 = c->r[9] != 0;
        c->r[9] = (int32_t)c->r[7] < 4;
        if (under3) {
            if (c->r[15] == c->r[11]) {
                c->r[25] = *B(ARG(0) + 9);
                c->r[9] = c->r[25] & 1;
                if (c->r[9] != 0) c->r[8] = (c->r[7] + 0x1F) & 0xFFFF;
            }
        } else if (c->r[9] != 0) {
            c->r[8] = *B(ARG(0) + 8);
            stock_blink(c);
        }
    }
    c->r[9] = (int32_t)c->r[24] < 72;
    int shifted = 0;
    if (c->r[15] == c->r[2]) {
        int blink = 1;
        if (c->r[9] != 0) {
            c->r[9] = (uint32_t)S8(c->r[5] + 251);
            if (c->r[9] == 0) { c->r[8] <<= 3; shifted = 1; blink = 0; }
        }
        if (blink) {
            c->r[8] = *B(ARG(0) + 8);
            stock_blink(c);
        }
    }
    if (!shifted) c->r[8] <<= 3;
    c->r[8] <<= 2;
    /* the MAX sign */
    c->r[9] = ARG(0) + (right ? 0xAF4 : 0x4B4);
    c->r[15] = 3;
    int full = c->r[7] == c->r[15];
    c->r[15] = 0x8000;
    if (!full) {
        *H(c->r[9] + 60) = (uint16_t)c->r[15];
    } else {
        c->r[15] = 0x167;
        *H(c->r[9] + 60) = (uint16_t)c->r[15];
        c->r[15] = *H(ARG(0) + 6) & 0x7F;
        c->r[15] = (int32_t)c->r[15] < 43;
        if (c->r[15] == 0) *H(c->r[9] + 60) = (uint16_t)(*H(c->r[9] + 60) + 1);
        c->r[15] = *H(ARG(0) + 6) & 0x7F;
        c->r[15] = (int32_t)c->r[15] < 85;
        if (c->r[15] == 0) *H(c->r[9] + 60) = (uint16_t)(*H(c->r[9] + 60) + 1);
    }
    c->r[15] = (uint32_t)S8(c->r[5] + 251);
    int hidden = c->r[15] != 0;
    c->r[15] = 0x8000;
    if (hidden) *H(c->r[9] + 60) = (uint16_t)c->r[15];
    /* the stock digit */
    c->r[15] = ARG(0) + (right ? 0xB34 : 0x4F4);
    c->r[9] = 0x8000;
    if (c->r[7] == 0) *H(c->r[15] + 60) = (uint16_t)c->r[9];
    else { c->r[9] = c->r[7] + 0x344; *H(c->r[15] + 60) = (uint16_t)c->r[9]; }
    c->r[9] = (uint32_t)S8(c->r[10] + 17);
    c->r[7] = (int32_t)c->r[7] < 3;
    if (c->r[9] != c->r[11]) {
        int under3 = c->r[7] != 0;
        c->r[7] = 0x8000;
        if (under3) *H(c->r[15] + 60) = (uint16_t)c->r[7];
    }
    c->r[7] = (uint32_t)S8(c->r[5] + 251);
    hidden = c->r[7] != 0;
    c->r[7] = 0x8000;
    if (hidden) *H(c->r[15] + 60) = (uint16_t)c->r[7];
    /* the bar's x */
    c->r[7] = (uint32_t)S16(c->r[5] + 366);
    if (!right) {
        c->r[9] = 0xB1;
        c->r[11] = ARG(0) + 0x534;
        c->r[7] = c->r[9] - c->r[7];
        *H(c->r[11] + 6) = (uint16_t)c->r[7];
    } else {
        c->r[9] = ARG(0) + 0xB74;
        c->r[7] += 0xD0;
        *H(c->r[9] + 6) = (uint16_t)c->r[7];
    }
    /* the shown stock */
    c->r[7] = (uint32_t)S8(c->r[5] + 237);
    c->r[9] = *B(c->r[13]);
    if (c->r[7] == 0) {
        if (c->r[9] != 0) *B(c->r[13]) = 0;
    } else if (c->r[9] == 0) {
        c->r[7] = (uint32_t)S16(c->r[5] + 366);
        *B(c->r[13]) = (uint8_t)c->r[7];
        c->r[7] = (uint32_t)S8(c->r[10] + 17);
        if (c->r[7] != c->r[2]) {
            c->r[7] = (uint32_t)S8(c->r[5] + 194);
            c->r[9] = *B(c->r[13]);
            c->r[11] = c->r[7] << 4;
            c->r[15] = c->r[11] + c->r[11];
            c->r[11] = c->r[11] + c->r[15];
            c->r[9] = c->r[11] + c->r[9] + 0x30;
            c->r[9] = (int32_t)c->r[9] < 145;
            int fits = c->r[9] != 0;
            c->r[9] = 0xFFFFFFD0u;
            if (!fits) {
                int64_t m = (int64_t)(int32_t)c->r[7] * (int32_t)c->r[9];
                c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
                c->r[7] = c->lo + 0x60;
                *B(c->r[13]) = (uint8_t)c->r[7];
            }
        }
    }
    /* the bar's colour */
    c->r[7] = (uint32_t)S8(c->r[5] + 237);
    if (c->r[7] != 0) {
        c->r[7] = *B(ARG(0) + 9);
        c->r[10] = (uint32_t)S8(c->r[10] + 17);
        c->r[7] &= 1;
        if (!right) {
            ARG(0) += 0x474;
            if (c->r[10] != c->r[2]) {
                c->r[3] = *B(c->r[3] + 10004);
                if (c->r[7] != 0) {
                    c->r[5] = (uint32_t)S8(c->r[5] + 194) << 4;
                    c->r[7] = c->r[5] + c->r[5];
                    c->r[5] = c->r[3] + c->r[5] + c->r[7] + 0x37C;
                } else c->r[5] = c->r[3] + 0x34C;
            } else {
                c->r[5] = 0x34C;
                if (c->r[7] != 0) c->r[5] = *B(c->r[3] + 10004) + 0x34C;
            }
        } else {
            ARG(0) += 0xAB4;
            if (c->r[10] != c->r[2]) {
                c->r[12] = *B(c->r[12] + 1);
                if (c->r[7] != 0) {
                    c->r[5] = (uint32_t)S8(c->r[5] + 194) << 4;
                    c->r[7] = c->r[5] + c->r[5];
                    c->r[5] = c->r[12] + c->r[5] + c->r[7] + 0x40D;
                } else c->r[5] = c->r[12] + 0x3DD;
            } else {
                c->r[5] = 0x3DD;
                if (c->r[7] != 0) c->r[5] = *B(c->r[12] + 1) + 0x3DD;
            }
        }
        *H(ARG(0) + 60) = (uint16_t)c->r[5];
    }
    c->r[14] = *W(c->r[14] + 64) + c->r[8];
    ARG(0) = 0; c->r[5] = c->r[14]; c->r[6] = 0; c->r[7] = right ? 0x11 : 0xF; c->r[8] = 1;
    c->r[31] = right ? 0x08891DE4u : 0x08891DC0u; f_0880AEA8(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

void f_08804904(Cpu *c); void f_088049C0(Cpu *c); void f_088049DC(Cpu *c); void f_08806FF0(Cpu *c);
void f_088325DC(Cpu *c); void f_0882B5FC(Cpu *c); void f_0883BC3C(Cpu *c); void f_0884A158(Cpu *c);
void f_0886E354(Cpu *c); void f_088DE4BC(Cpu *c); void f_088E52A4(Cpu *c); void f_088765C0(Cpu *c);
void f_089195F4(Cpu *c); void f_08939CD4(Cpu *c); void f_0894311C(Cpu *c); void f_08946558(Cpu *c);
void f_08947458(Cpu *c); void f_08957704(Cpu *c); void f_0898DA90(Cpu *c); void f_089A080C(Cpu *c);
void f_089A9574(Cpu *c); void f_089B6F28(Cpu *c); void f_089BD63C(Cpu *c); void f_089C2FB8(Cpu *c);
void f_089D8D40(Cpu *c);
void hle_sceIoRename(Cpu *c); void hle_sceKernelLibcClock(Cpu *c); void hle_sceKernelLibcTime(Cpu *c);
void hle_sceKernelLibcGettimeofday(Cpu *c);

/* A call made inside a frame of its own: the frame (size bytes, ra kept at ra_at) opened, fn called
 * (returning to back) and the frame closed. */
static void framed_call(Cpu *c, uint32_t size, uint32_t ra_at, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= size;
    *W(c->r[29] + ra_at) = c->r[31];
    c->r[31] = back; fn(c);
    c->r[31] = *W(c->r[29] + ra_at);
    c->r[29] += size;
}

/* A system call in a 0x10 frame whose return is the shared frame end that follows. */
static void sys_call_then(Cpu *c, void (*sys)(Cpu *), uint32_t back, void (*tail)(Cpu *)) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[31];
    c->r[31] = back; sys(c);
    tail(c);
}

/* (old, new): rename a file (sceIoRename), the frame closed by 0x08804904. */
SFA_FUNC(088048F4, io_rename) { sys_call_then(c, hle_sceIoRename, 0x08804904u, f_08804904); }

/* (): the C library's clock(). */
SFA_FUNC(08804994, libc_clock) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[31];
    c->r[31] = 0x088049A4u; hle_sceKernelLibcClock(c);
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (t): the C library's time(), the frame closed by 0x088049C0. */
SFA_FUNC(088049B0, libc_time) { sys_call_then(c, hle_sceKernelLibcTime, 0x088049C0u, f_088049C0); }

/* (tv, tz): the C library's gettimeofday(), the frame closed by 0x088049DC. */
SFA_FUNC(088049CC, libc_gettimeofday) { sys_call_then(c, hle_sceKernelLibcGettimeofday, 0x088049DCu, f_088049DC); }

/* (rec): 0x08806FF0 (clear the record's two words) for a record, nothing for none. */
SFA_FUNC(08806FE8, rec_clear_if_any) {
    if (ARG(0) == 0) return;
    f_08806FF0(c);
}

/* (): back to the mode menu (0x088325DC). */
SFA_FUNC(08833044, to_mode_menu) { framed_call(c, 0x20, 16, f_088325DC, 0x08833054u); }

/* (): the fight screen's four steps (0x0882B5FC). */
SFA_FUNC(08837DE0, fight_screen_steps) { framed_call(c, 0x20, 16, f_0882B5FC, 0x08837DF0u); }

/* (): 0x0883BC3C's step by 6. */
SFA_FUNC(08838628, step_by_6) { framed_call(c, 0x20, 16, f_0883BC3C, 0x08838638u); }

/* (): both sides set (0x0884A158 for side 0 then side 1). */
SFA_FUNC(0884A1EC, set_both_sides) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = 0; c->r[31] = 0x0884A1FCu; f_0884A158(c);
    ARG(0) = 1; c->r[31] = 0x0884A204u; f_0884A158(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (tail): both stands (0x092E47D0 and 0x092E4C68) stepped by 0x0886E354, the 0x20 frame closed. */
SFA_FUNC(0886E31C, both_stands_step) {
    ARG(0) = 0x092E47D0u; c->r[31] = 0x0886E328u; f_0886E354(c);
    ARG(0) = 0x092E4C68u; c->r[31] = 0x0886E334u; f_0886E354(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (kind): a link message sent (0x088DE4BC) from a 0x30 frame. */
SFA_FUNC(088DE664, link_send_a) { framed_call(c, 0x30, 32, f_088DE4BC, 0x088DE674u); }

/* (kind): a link message sent (0x088DE4BC), the second caller. */
SFA_FUNC(088DE680, link_send_b) { framed_call(c, 0x30, 32, f_088DE4BC, 0x088DE690u); }

/* (): the name rows filled (0x088E52A4). */
SFA_FUNC(088E4250, name_rows) { framed_call(c, 0x20, 16, f_088E52A4, 0x088E4260u); }

/* (obj, mask): the count by mask (0x088765C0), one of its seven wrappers. */
SFA_FUNC(088F15D0, count_by_mask_a) { framed_call(c, 0x20, 16, f_088765C0, 0x088F15E0u); }

/* (obj, mask): the count by mask (0x088765C0). */
SFA_FUNC(08900AD8, count_by_mask_b) { framed_call(c, 0x20, 16, f_088765C0, 0x08900AE8u); }

/* (fighter): the fighter's 196s cleared (0x089195F4). */
SFA_FUNC(08919454, fighter_clear_196s) { framed_call(c, 0x20, 16, f_089195F4, 0x08919464u); }

/* (fighter): the fighter's random 0x3BC pick (0x08939CD4). */
SFA_FUNC(08939C78, fighter_random_3bc) { framed_call(c, 0x20, 16, f_08939CD4, 0x08939C88u); }

/* A fighter step with a fixed move: fn (fighter, move) from a 0x20 frame. */
static void move_call(Cpu *c, uint32_t move, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = move; c->r[31] = back; fn(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x0894311C with move 0x2B. */
SFA_FUNC(089430E4, land_move_2b) { move_call(c, 0x2B, f_0894311C, 0x089430F4u); }

/* (fighter): 0x0894311C with move 0x2C. */
SFA_FUNC(08943100, land_move_2c) { move_call(c, 0x2C, f_0894311C, 0x08943110u); }


/* (fighter): 0x08946558 with move 0x46. */
SFA_FUNC(0894653C, face_step_46_a) { move_call(c, 0x46, f_08946558, 0x0894654Cu); }

/* (fighter): 0x08946558 with move 0x47. */
SFA_FUNC(08946780, face_step_47) { move_call(c, 0x47, f_08946558, 0x08946790u); }

/* (fighter): 0x08946558 with move 0x46 (a second caller). */
SFA_FUNC(08946CD0, face_step_46_b) { move_call(c, 0x46, f_08946558, 0x08946CE0u); }

/* (obj): one throw shard (0x08947458 kind 1). */
SFA_FUNC(08947420, throw_shards_1) { move_call(c, 1, f_08947458, 0x08947430u); }

/* (obj): three throw shards (0x08947458 kind 3). */
SFA_FUNC(0894743C, throw_shards_3) { move_call(c, 3, f_08947458, 0x0894744Cu); }

/* (obj): 0x08957704 with 0x16. */
SFA_FUNC(08957314, edcc_call_16) { move_call(c, 0x16, f_08957704, 0x08957324u); }

/* (obj): 0x08957704 with the object's +3 + 0x11. */
SFA_FUNC(089576E4, edcc_call_by_kind) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 3);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] += 0x11; c->r[31] = 0x089576F8u; f_08957704(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj, mask): the count by mask (0x088765C0). */
SFA_FUNC(08965E50, count_by_mask_c) { framed_call(c, 0x20, 16, f_088765C0, 0x08965E60u); }

/* (obj, mask): the count by mask (0x088765C0). */
SFA_FUNC(08980A50, count_by_mask_d) { framed_call(c, 0x20, 16, f_088765C0, 0x08980A60u); }

/* (obj): 0x0898DA90. */
SFA_FUNC(0898DA74, call_0898da90) { framed_call(c, 0x20, 16, f_0898DA90, 0x0898DA84u); }

/* (obj, mask): the count by mask (0x088765C0). */
SFA_FUNC(0899D53C, count_by_mask_e) { framed_call(c, 0x20, 16, f_088765C0, 0x0899D54Cu); }

/* (obj): 0x089A080C (its step twice). */
SFA_FUNC(089A07F0, step_a04d8_twice) { framed_call(c, 0x20, 16, f_089A080C, 0x089A0800u); }

/* (obj, mask): the count by mask (0x088765C0). */
SFA_FUNC(089A54FC, count_by_mask_f) { framed_call(c, 0x20, 16, f_088765C0, 0x089A550Cu); }

/* (obj): 0x089A9574 (its steps by +75). */
SFA_FUNC(089A99C4, steps_by_75) { framed_call(c, 0x20, 16, f_089A9574, 0x089A99D4u); }

/* (obj): 0x089B6F28 (its two tables). */
SFA_FUNC(089B6F9C, two_tables_b6f28) { framed_call(c, 0x20, 16, f_089B6F28, 0x089B6FACu); }

/* (obj): 0x089BD63C (the handler by +7). */
SFA_FUNC(089BD6D8, handler_by_7) { framed_call(c, 0x20, 16, f_089BD63C, 0x089BD6E8u); }

/* (obj): 0x089C2FB8 (its two tables). */
SFA_FUNC(089C302C, two_tables_c2fb8) { framed_call(c, 0x20, 16, f_089C2FB8, 0x089C303Cu); }

/* (obj, mask): the count by mask (0x088765C0). */
SFA_FUNC(089CBC5C, count_by_mask_g) { framed_call(c, 0x20, 16, f_088765C0, 0x089CBC6Cu); }

/* (effect): the effect placed on its parent's (+88) frame (0x089D8D40). */
SFA_FUNC(089D3638, effect_on_parent) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(ARG(0) + 88);
    c->r[31] = 0x089D3648u; f_089D8D40(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

void f_088177A0(Cpu *c); void f_088179FC(Cpu *c); void f_088168E0(Cpu *c); void f_0882F794(Cpu *c);
void f_08828F60(Cpu *c); void f_08814320(Cpu *c); void f_08814574(Cpu *c); void f_0880AABC(Cpu *c);
void f_0880B6CC(Cpu *c); void f_0883F170(Cpu *c); void f_088432E0(Cpu *c); void f_0885D6C4(Cpu *c);
void f_08883994(Cpu *c); void f_088839C8(Cpu *c); void f_088A8540(Cpu *c); void f_088A8D8C(Cpu *c);
void f_088A8DC4(Cpu *c); void f_088B07E8(Cpu *c); void f_088B09B8(Cpu *c); void f_088B4A90(Cpu *c);
void f_088B4ABC(Cpu *c); void f_088D2970(Cpu *c); void f_088D7DAC(Cpu *c); void f_088EA1CC(Cpu *c);
void f_089083F0(Cpu *c); void f_08932ED4(Cpu *c); void f_08940228(Cpu *c); void f_08942564(Cpu *c);
void f_08948690(Cpu *c); void f_08986034(Cpu *c); void f_089B7AD4(Cpu *c); void f_089C4BC4(Cpu *c);
void f_089CB0A4(Cpu *c); void f_089CCCD8(Cpu *c); void f_089D978C(Cpu *c); void f_089E06BC(Cpu *c);
void f_089E1F78(Cpu *c); void f_089E1D2C(Cpu *c); void f_08861848(Cpu *c);
void hle_sceIoLseek(Cpu *c); void hle_sceIoClose(Cpu *c);

/* A step that counts its state byte (+at) on and runs fn (obj, the new count) from a 0x20 frame. */
static void bump_then(Cpu *c, uint32_t at, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + at);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] += 1;
    *B(ARG(0) + at) = (uint8_t)c->r[5];
    c->r[31] = back; fn(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* Two steps on the same object (s0 kept at +16, ra at +20, 0x20 frame). */
static void two_steps(Cpu *c, void (*f1)(Cpu *), uint32_t b1, void (*f2)(Cpu *), uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f1(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f2(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (tail, v0 the file, a2 / s2 the offset, s1 the whence): the file's seek (sceIoLseek, the offset's
 * high word from s2's sign) and the 0x10 frame's s0..s2 and ra restored. */
SFA_FUNC(088044B0, io_lseek_tail) {
    c->r[7] = (uint32_t)((int32_t)c->r[18] >> 31);
    ARG(0) = c->r[2];
    c->r[8] = c->r[17];
    c->r[31] = 0x088044C0u; hle_sceIoLseek(c);
    c->r[31] = *W(c->r[29] + 12);
    c->r[18] = *W(c->r[29] + 8);
    c->r[17] = *W(c->r[29] + 4);
    c->r[16] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (tail, v0 the file or an error): the file closed (sceIoClose) and its result returned, or -9 when
 * it never opened (the 0x10 frame closed). */
SFA_FUNC(08804880, io_close_tail) {
    c->r[3] = 0xFFFFFFF7u;
    if ((int32_t)c->r[2] >= 0) {
        ARG(0) = c->r[2];
        c->r[31] = 0x08804890u; hle_sceIoClose(c);
        c->r[3] = c->r[2];
    }
    c->r[31] = *W(c->r[29]);
    c->r[2] = c->r[3];
    c->r[29] += 0x10;
}

/* (rec): the record marked (+0 1, +1 0) and reset (0x088177A0). */
SFA_FUNC(08817518, rec_mark_and_reset) {
    c->r[29] -= 0x20;
    c->r[5] = 1;
    *B(ARG(0)) = (uint8_t)c->r[5];
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 1) = 0;
    c->r[31] = 0x08817530u; f_088177A0(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (): back to the mode menu (0x088325DC (0x08E75910, 0x092E1228)). */
SFA_FUNC(08817778, back_to_mode_menu) {
    c->r[29] -= 0x20;
    ARG(0) = 0x08E75910u;
    c->r[5] = 0x092E1228u;
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = 0x08817794u; f_088325DC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (): the 0x09523C60 table's byte for its +6 (0x088179FC). */
SFA_FUNC(08818634, table_byte_by_3c66) {
    c->r[29] -= 0x20;
    ARG(0) = 0x09523C60u;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = (uint32_t)S8(ARG(0) + 6);
    c->r[31] = 0x0881864Cu; f_088179FC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (): the save screen's save (0x088168E0 (1, 0x09523C60's +6)). */
SFA_FUNC(08818658, save_screen_save_now) {
    c->r[29] -= 0x20;
    ARG(0) = 0x09523C60u;
    c->r[5] = (uint32_t)S8(ARG(0) + 6);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = 1; c->r[31] = 0x08818674u; f_088168E0(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (_, team): the team's pick counted on (+20) and the member picked (0x0882F794). */
SFA_FUNC(0882FE94, team_pick_next) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(c->r[5] + 20);
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] += 1;
    *H(c->r[5] + 20) = (uint16_t)c->r[6];
    c->r[31] = 0x0882FEACu; f_0882F794(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (): the fight screen's seventh step, then the select portraits and slots 29..13 freed. */
SFA_FUNC(08837E4C, fight_screen_leave) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = 0x08837E5Cu; f_08828F60(c);
    c->r[31] = 0x08837E64u; f_08814320(c);
    c->r[31] = 0x08837E6Cu; f_08814574(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (): the game's page set to 3 (0x08E75910's +8) and 0x0880AABC. */
SFA_FUNC(0883D7B8, set_page_3) {
    c->r[29] -= 0x10;
    c->r[5] = 0x08E75910u;
    ARG(0) = 3;
    *W(c->r[29]) = c->r[31];
    *H(c->r[5] + 8) = (uint16_t)ARG(0);
    c->r[31] = 0x0883D7D4u; f_0880AABC(c);
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (tail): the game's end of frame (0x0880B6CC), then the shared frame end 0x0883F170. */
SFA_FUNC(0883F168, end_of_frame_tail) {
    c->r[31] = 0x0883F170u; f_0880B6CC(c);
    f_0883F170(c);
}

/* (box): the box hidden (+93) and its open count stepped (+128), then 0x088432E0. */
SFA_FUNC(088432B8, box_hide_step) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 128);
    *B(ARG(0) + 93) = 0;
    c->r[5] += 1;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 128) = (uint8_t)c->r[5];
    c->r[31] = 0x088432D4u; f_088432E0(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): the knock-down state (+7) stepped on (0x0885D6C4). */
SFA_FUNC(0885D6A0, knocked_step) { bump_then(c, 7, f_0885D6C4, 0x0885D6B8u); }

/* (obj): moved by its facing, then moved and sped up. */
SFA_FUNC(08883968, obj_move_both) { two_steps(c, f_08883994, 0x0888397Cu, f_088839C8, 0x08883984u); }

/* (obj): its look by nibble set, then drawn (0x088215C4). */
SFA_FUNC(088A8514, obj_look_and_draw) { two_steps(c, f_088A8540, 0x088A8528u, f_088215C4, 0x088A8530u); }

/* (obj): swapped and drawn, then raised (+82). */
SFA_FUNC(088A8D60, obj_swap_and_raise) { two_steps(c, f_088A8D8C, 0x088A8D74u, f_088A8DC4, 0x088A8D7Cu); }

/* (obj): swapped, then its +32 / +34 ticked. */
SFA_FUNC(088B07BC, obj_swap_tick_a) { two_steps(c, f_088B07E8, 0x088B07D0u, f_088B09B8, 0x088B07D8u); }

/* (obj): swapped, then its +32 / +34 ticked (the second kind). */
SFA_FUNC(088B4A64, obj_swap_tick_b) { two_steps(c, f_088B4A90, 0x088B4A78u, f_088B4ABC, 0x088B4A80u); }

/* (credits): the credits started (+4 1, +40 / +1 clear) and their lines scrolled. */
SFA_FUNC(088D2948, credits_start) {
    c->r[29] -= 0x20;
    c->r[5] = 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    *H(ARG(0) + 40) = 0;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 1) = 0;
    c->r[31] = 0x088D2964u; f_088D2970(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (link): 0x088D7DAC when the link's +42 is 2. */
SFA_FUNC(088D7D9C, link_if_state_2) {
    ARG(0) = *B(ARG(0) + 42);
    c->r[5] = 2;
    if (ARG(0) != c->r[5]) return;
    f_088D7DAC(c);
}

/* (effect): the effect's halves (0x088EA1CC) by its +98 entry of the table at 0x08A3F3A8. */
SFA_FUNC(088EA27C, effect_halves_a) {
    c->r[29] -= 0x20;
    c->r[5] = *H(ARG(0) + 98) << 2;
    c->r[6] = 0x08A3F3A8u;
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = 0x088EA298u; f_088EA1CC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (effect): the same by the table at 0x08A3F3D8. */
SFA_FUNC(088EA2A4, effect_halves_b) {
    c->r[29] -= 0x20;
    c->r[5] = *H(ARG(0) + 98) << 2;
    c->r[6] = 0x08A3F3D8u;
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = 0x088EA2C0u; f_088EA1CC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): the state (+11) stepped on (0x089083F0). */
SFA_FUNC(089083CC, state11_step) { bump_then(c, 11, f_089083F0, 0x089083E4u); }

/* (fighter): 0 unless +536 is clear, then the 196s cleared (0x089195F4). */
SFA_FUNC(0891942C, clear_196s_unless_536) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 536);
    *W(c->r[29] + 16) = c->r[31];
    c->r[2] = 0;
    if (c->r[5] == 0) { c->r[31] = 0x08919448u; f_089195F4(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0 when +386 is negative, else the 196s cleared (0x089195F4). */
SFA_FUNC(08919470, clear_196s_unless_386) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    c->r[2] = 0;
    if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x0891948Cu; f_089195F4(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its +82 count marked (0x08932ED4), then the fighter's 0x08861848. */
SFA_FUNC(08932EA8, mark_then_61848) { two_steps(c, f_08932ED4, 0x08932EBCu, f_08861848, 0x08932EC4u); }

/* (obj): the state (+7) stepped on (0x08940228). */
SFA_FUNC(08940204, state7_step_flag) { bump_then(c, 7, f_08940228, 0x0894021Cu); }

/* (obj): the state (+6) stepped on (0x08942564). */
SFA_FUNC(08942098, state6_step_owner) { bump_then(c, 6, f_08942564, 0x089420B0u); }

/* (obj): kind 2 (+9) and 0x08948690 with 0xA. */
SFA_FUNC(089482D0, kind2_then_8690) {
    c->r[29] -= 0x20;
    c->r[5] = 2;
    *B(ARG(0) + 9) = (uint8_t)c->r[5];
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = 0xA; c->r[31] = 0x089482E8u; f_08948690(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): kind 1 (+9) and 0x08957704 with 0x1A. */
SFA_FUNC(08957330, kind1_then_7704) {
    c->r[29] -= 0x20;
    c->r[5] = 1;
    *B(ARG(0) + 9) = (uint8_t)c->r[5];
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = 0x1A; c->r[31] = 0x08957348u; f_08957704(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): the state (+7) stepped on (0x08986034). */
SFA_FUNC(08986010, state7_step_drop) { bump_then(c, 7, f_08986034, 0x08986028u); }

/* (obj): the state (+4) stepped on (0x089B7AD4). */
SFA_FUNC(089B7AB0, state4_step_b7ad4) { bump_then(c, 4, f_089B7AD4, 0x089B7AC8u); }

/* (obj): the state (+4) stepped on (0x089C4BC4). */
SFA_FUNC(089C4BA0, state4_step_c4bc4) { bump_then(c, 4, f_089C4BC4, 0x089C4BB8u); }

/* (obj): the state (+4) stepped on (0x089CB0A4). */
SFA_FUNC(089CB080, state4_step_cb0a4) { bump_then(c, 4, f_089CB0A4, 0x089CB098u); }

/* (obj): the state (+4) stepped on (0x089CCCD8). */
SFA_FUNC(089CCCB4, state4_step_ccd8) { bump_then(c, 4, f_089CCCD8, 0x089CCCCCu); }

/* (obj): +86 5 and 0x089D978C with 0x77. */
SFA_FUNC(089D96D4, set86_then_978c) {
    c->r[29] -= 0x20;
    c->r[5] = 5;
    *H(ARG(0) + 86) = (uint16_t)c->r[5];
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = 0x77; c->r[31] = 0x089D96ECu; f_089D978C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (holder): the held texture freed (0x089E06BC) and 0 returned. */
SFA_FUNC(089E11E4, free_held_texture) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = *W(ARG(0));
    c->r[31] = 0x089E11F4u; f_089E06BC(c);
    c->r[2] = 0;
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (tail): the records entered (0x089E1F78), then the shared end 0x089E1D2C. */
SFA_FUNC(089E1D24, enter_records_tail) {
    c->r[31] = 0x089E1D2Cu; f_089E1F78(c);
    f_089E1D2C(c);
}
