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
void f_0880A6CC(Cpu *c); void f_088212F4(Cpu *c); void f_088231C8(Cpu *c); void f_08848654(Cpu *c);
void f_088486CC(Cpu *c); void f_0884A158(Cpu *c); void f_0887C4CC(Cpu *c); void f_088CE5F0(Cpu *c);

/* The 08849998 cue: 0x0887C4CC (6, sound, 0xC0). */
static void tm_cue(Cpu *c, uint32_t sound, uint32_t ra) {
    ARG(0) = 6;
    c->r[5] = sound;
    c->r[6] = 0xC0; c->r[31] = ra; f_0887C4CC(c);
}

/* (a, pad): the training menu's settings page. Up/down move the row +22 over 0..4 with wrap;
 * cancel (0x100) leaves (+1..+3 cleared, 0x2F); a confirm (0x80/0x8000) on row 4 leaves (0x39),
 * on row 3 resets (+4 1, +6 0, 0x0884A158, +20 bit 3 off, 0x39); left/right change row 0's +4
 * (1..3 wrapping, which bends +6), row 1's +6 (0..5 skipping the value +4 rules out) and row 2's
 * +12 (0 to the 0x08A1382C limit of the side's +386); then the 0x08848654 title and the three
 * 0x088486CC value texts at 0x08A1372C. */
static void training_settings_page_run(Cpu *c, int entry) {
    switch (entry) {
    case 0: break;
    case 1: goto e_08849A44;
    case 2: ARG(0) = c->r[17] & 0x80; goto e_08849AAC;
    case 3: ARG(0) = c->r[17] & 0x3; goto e_08849B3C;
    case 4: c->r[6] = 1; goto e_08849C94;
    }
    c->r[29] -= 0x30;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = c->r[5] & 0xFFFF;
    c->r[5] = (uint32_t)S8(0x08E75910u + 53);
    *W(c->r[29] + 28) = c->r[19];
    c->r[19] = 6;
    c->r[5] &= 0x1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 32) = c->r[31];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8((c->r[5] != 0 ? 0x092E3EA0u : 0x092E4338u) + 386);
    c->r[18] = (ARG(0) + 1) & 0xFF;
    ARG(0) = c->r[17] & 0x8;
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 22);
        c->r[5] = 0xFF;
        ARG(0) -= 1;
        *B(c->r[16] + 22) = (uint8_t)ARG(0);
        ARG(0) &= 0xFF;
        int wrap = ARG(0) == c->r[5];
        ARG(0) = 6;
        if (wrap) { *B(c->r[16] + 22) = 4; ARG(0) = 6; }
        c->r[5] = 0x38;
        c->r[6] = 0xC0; c->r[31] = 0x08849A3Cu; f_0887C4CC(c);
        ARG(0) = c->r[17] & 0x100;
    } else {
e_08849A44:;
        ARG(0) = c->r[17] & 0x4;
        int down = ARG(0) != 0;
        ARG(0) = c->r[17] & 0x100;
        if (down) {
            ARG(0) = *B(c->r[16] + 22);
            c->r[5] = 5;
            ARG(0) += 1;
            *B(c->r[16] + 22) = (uint8_t)ARG(0);
            ARG(0) &= 0xFF;
            if (ARG(0) == c->r[5]) *B(c->r[16] + 22) = 0;
            tm_cue(c, 0x38, 0x08849A7Cu);
            ARG(0) = c->r[17] & 0x100;
        }
    }
    {
        int cancel = ARG(0) != 0;
        ARG(0) = c->r[17] & 0x80;
        if (cancel) {
            *B(c->r[16] + 1) = 0;
            *B(c->r[16] + 2) = 0;
            *B(c->r[16] + 3) = 0;
            tm_cue(c, 0x2F, 0x08849AA4u);
            ARG(0) = 0x08A10000u;
            goto texts;
        }
    }
    {
e_08849AAC:;
        int confirm = ARG(0) != 0;
        ARG(0) = c->r[17] & 0x8000;
        if (!confirm) {
            int other = ARG(0) != 0;
            ARG(0) = c->r[17] & 0x3;
            confirm = other;
        }
        if (confirm) {
            ARG(0) = *B(c->r[16] + 22);
            c->r[5] = 4;
            int four = ARG(0) == c->r[5];
            c->r[5] = 3;
            if (four) {
                *B(c->r[16] + 1) = 0;
                *B(c->r[16] + 2) = 0;
                *B(c->r[16] + 3) = 0;
                tm_cue(c, 0x39, 0x08849AECu);
                ARG(0) = 0x08A10000u;
                goto texts;
            }
            int three = ARG(0) == c->r[5];
            ARG(0) = 0x08A10000u;
            if (!three) goto texts;
            ARG(0) = 1;
            *B(c->r[16] + 4) = 1;
            *B(c->r[16] + 6) = 0;
            ARG(0) = 0; c->r[31] = 0x08849B14u; f_0884A158(c);
            ARG(0) = *B(c->r[16] + 20);
            c->r[5] = 0xFFFFFFF7u;
            ARG(0) &= c->r[5];
            *B(c->r[16] + 20) = (uint8_t)ARG(0);
            tm_cue(c, 0x39, 0x08849B34u);
            ARG(0) = 0x08A10000u;
            goto texts;
        }
    }
    {
e_08849B3C:;
        int none = ARG(0) == 0;
        ARG(0) = 0x08A10000u;
        if (none) goto texts;
    }
    c->r[6] = c->r[17] & 0x2;
    ARG(0) = 1;
    c->r[17] = *B(c->r[16] + 22);
    c->r[5] = 2;
    if (c->r[6] != 0) ARG(0) = 0xFFFFFFFFu;
    if (c->r[17] == c->r[5]) {
        c->r[5] = *B(c->r[16] + 12);
        c->r[6] = 0x08A10000u;
        ARG(0) = c->r[5] + ARG(0);
        *B(c->r[16] + 12) = (uint8_t)ARG(0);
        ARG(0) = c->r[6] + 0x382C;
        c->r[7] = *B(c->r[16] + 12);
        ARG(0) = c->r[18] + ARG(0);
        c->r[6] = 0xFF;
        c->r[5] = *B(ARG(0));
        if (c->r[7] == c->r[6]) {
            *B(c->r[16] + 12) = (uint8_t)c->r[5];
            c->r[5] = *B(ARG(0));
        }
        ARG(0) = *B(c->r[16] + 12);
        c->r[5] += 1;
        if (ARG(0) == c->r[5]) *B(c->r[16] + 12) = 0;
        tm_cue(c, 0x38, 0x08849BB8u);
        ARG(0) = 0x08A10000u;
        goto texts;
    }
    {
        int not0 = c->r[17] != 0;
        c->r[6] = 1;
        if (not0) goto row1;
    }
    c->r[6] = *B(c->r[16] + 4);
    ARG(0) = c->r[6] + ARG(0);
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    c->r[6] = *B(c->r[16] + 4);
    {
        int set = c->r[6] != 0;
        ARG(0) = *B(c->r[16] + 6);
        if (!set) {
            c->r[6] = 3;
            *B(c->r[16] + 4) = 3;
            c->r[6] = *B(c->r[16] + 4);
        }
    }
    c->r[7] = 4;
    {
        int four = c->r[6] == c->r[7];
        c->r[6] = 1;
        if (four) *B(c->r[16] + 4) = 1;
    }
    {
        int two = ARG(0) == c->r[5];
        c->r[5] = 3;
        if (two) {
            c->r[5] = *B(c->r[16] + 4);
            c->r[6] = (int32_t)c->r[5] < 2;
            if (c->r[6] == 0) {
                ARG(0) = (int32_t)c->r[5] < 3;
                int lt3 = ARG(0) != 0;
                ARG(0) = 3;
                if (lt3) {
                    *B(c->r[16] + 6) = 3;
                    ARG(0) = *B(c->r[16] + 6);
                } else {
                    *B(c->r[16] + 6) = 0;
                    ARG(0) = *B(c->r[16] + 6);
                }
                c->r[5] = 3;
            } else if ((int32_t)c->r[5] <= 0) {
                *B(c->r[16] + 6) = 0;
                ARG(0) = *B(c->r[16] + 6);
                c->r[5] = 3;
            } else {
                c->r[5] = 3;
            }
        }
    }
    {
        int three = ARG(0) == c->r[5];
        ARG(0) = 6;
        if (three) {
            ARG(0) = *B(c->r[16] + 4);
            c->r[5] = (int32_t)ARG(0) < 2;
            if (c->r[5] == 0) {
                ARG(0) = (int32_t)ARG(0) < 3;
                int lt3 = ARG(0) != 0;
                ARG(0) = 6;
                if (!lt3) { *B(c->r[16] + 6) = 0; ARG(0) = 6; }
            } else {
                int le0 = (int32_t)ARG(0) <= 0;
                ARG(0) = 2;
                if (le0) *B(c->r[16] + 6) = 0;
                else *B(c->r[16] + 6) = 2;
                ARG(0) = 6;
            }
        }
    }
    c->r[5] = 0x38;
    c->r[6] = 0xC0; c->r[31] = 0x08849C8Cu; f_0887C4CC(c);
    ARG(0) = 0x08A10000u;
    goto texts;
row1:
e_08849C94:;
    if (c->r[17] != c->r[6]) { ARG(0) = 0x08A10000u; goto texts; }
    c->r[6] = *B(c->r[16] + 6);
    c->r[8] = 0xFF;
    c->r[6] += ARG(0);
    *B(c->r[16] + 6) = (uint8_t)c->r[6];
    c->r[7] = *B(c->r[16] + 6);
    {
        int wrap = c->r[7] == c->r[8];
        c->r[6] = *B(c->r[16] + 4);
        if (wrap) {
            c->r[7] = 5;
            *B(c->r[16] + 6) = 5;
            c->r[7] = *B(c->r[16] + 6);
        }
    }
    {
        int six = c->r[7] == c->r[19];
        c->r[8] = (int32_t)c->r[6] < 2;
        if (six) {
            *B(c->r[16] + 6) = 0;
            c->r[7] = *B(c->r[16] + 6);
        }
    }
    if (c->r[8] == 0) {
        c->r[6] = (int32_t)c->r[6] < 3;
        int z = c->r[6] == 0;
        c->r[6] = 3;
        if (z) goto r1_skip;
        int ne = c->r[7] != c->r[5];
        ARG(0) = c->r[7] + ARG(0);
        if (!ne) *B(c->r[16] + 6) = (uint8_t)ARG(0);
        goto r1_cue;
    }
    {
        int le0 = (int32_t)c->r[6] <= 0;
        c->r[6] = 3;
        if (le0) goto r1_skip;
        c->r[5] = 3;
        int ne = c->r[7] != c->r[5];
        ARG(0) = c->r[7] + ARG(0);
        if (!ne) *B(c->r[16] + 6) = (uint8_t)ARG(0);
        goto r1_cue;
    }
r1_skip:
    if (c->r[7] == c->r[6]) {
        ARG(0) += ARG(0);
    } else if (c->r[7] != c->r[5]) {
        ARG(0) = 6;
        goto r1_sound;
    } else {
        ARG(0) += ARG(0);
    }
    ARG(0) = c->r[7] + ARG(0);
    *B(c->r[16] + 6) = (uint8_t)ARG(0);
r1_cue:
    ARG(0) = 6;
r1_sound:
    c->r[5] = 0x38;
    c->r[6] = 0xC0; c->r[31] = 0x08849D48u; f_0887C4CC(c);
    ARG(0) = 0x08A10000u;
texts:
    c->r[5] = 6;
    ARG(0) += 0x36E4; c->r[31] = 0x08849D58u; f_08848654(c);
    ARG(0) = 0x08A10000u;
    c->r[5] = *B(c->r[16] + 22);
    c->r[17] = ARG(0) + 0x372C;
    c->r[6] = *B(c->r[16] + 4);
    ARG(0) = c->r[17]; c->r[31] = 0x08849D70u; f_088486CC(c);
    c->r[5] = *B(c->r[16] + 22);
    c->r[6] = *B(c->r[16] + 6);
    ARG(0) = c->r[17] + 8; c->r[31] = 0x08849D80u; f_088486CC(c);
    ARG(0) = c->r[18] << 3;
    c->r[5] = c->r[17] + 0x10;
    ARG(0) += c->r[5];
    c->r[5] = *B(c->r[16] + 22);
    c->r[6] = *B(c->r[16] + 12); c->r[31] = 0x08849D98u; f_088486CC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

SFA_FUNC(08849998, training_settings_page) { training_settings_page_run(c, 0); }

/* Tails of 08849998, entered at their own points in its frame. */
SFA_FUNC(08849A44, training_settings_tail_down) { training_settings_page_run(c, 1); }
SFA_FUNC(08849AAC, training_settings_tail_confirm) { training_settings_page_run(c, 2); }
SFA_FUNC(08849B3C, training_settings_tail_lr) { training_settings_page_run(c, 3); }
SFA_FUNC(08849C94, training_settings_tail_row1) { training_settings_page_run(c, 4); }

/* The 088CEEEC BCD digits: the value r[rv] shifted by s0 (r16) written to the pointer r[rp] as
 * leading blanks (0x08A3C7D0, s1 = r17 still set) or digits (0x08A3C7C6), one per 4 bits until
 * s0 runs out; registers as the original loop leaves them. */
static void row_bcd_digits(Cpu *c, int rp, int rv, int rsh, int rd, int rnext, int rf) {
    do {
        c->r[rd] = (c->r[rsh] & 0xFF) & 0xF;
        c->r[rf] = c->r[rd] & 0xFF;
        c->r[rnext] = c->r[rp] + 1;
        if (c->r[rf] != 0) c->r[17] = 0;
        c->r[rd] = (uint32_t)S8(c->r[rd] + (c->r[17] == 0 ? c->r[18] : c->r[19]));
        *B(c->r[rp]) = (uint8_t)c->r[rd];
        c->r[rp] = c->r[rnext];
        c->r[16] = (c->r[16] - 4) & 0xFFFF;
        c->r[rsh] = c->r[rv] >> (c->r[16] & 31);
    } while (c->r[16] != 0);
}

/* (a, with owner +88 o): one line of the record list (a's +78 the row, its 0x354-byte record at
 * 0x09524AF0): unless 0x09525881 or the page (0x08E75914/6) is not 2 with a list open, the line's
 * marker (0x08A000C8, colour 0xB on row 1), the character name number (0x08A3CA44/0x08A3CA51 by
 * 0x08A05898, o's +9) at x + 0xD0, and for a used record its level (+4 + 1) at x + 0x178 and
 * the 0x088CE5F0 value of +24 at x + 0x1E8; an empty one 0x08A000C0. Without a list open
 * 0x088231C8. */
SFA_FUNC(088CEEEC, record_list_line) {
    c->r[29] -= 0x60;
    c->r[6] = (uint32_t)S8(ARG(0) + 78);
    c->r[5] = 0x354;
    {
        int64_t m = (int64_t)(int32_t)c->r[6] * (int32_t)c->r[5];
        c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    }
    c->r[5] = 0x09524AF0u;
    *W(c->r[29] + 64) = c->r[21];
    c->r[7] = c->lo;
    c->r[21] = *W(ARG(0) + 88);
    c->r[5] = c->r[7] + c->r[5];
    *W(c->r[29] + 36) = c->r[5];
    *W(c->r[29] + 60) = c->r[20];
    *W(c->r[29] + 72) = c->r[23];
    c->r[23] = 0xA;
    c->r[7] = 1;
    c->r[5] = 0x08E75910u;
    c->r[20] = ARG(0);
    *W(c->r[29] + 44) = c->r[16];
    *W(c->r[29] + 48) = c->r[17];
    *W(c->r[29] + 52) = c->r[18];
    *W(c->r[29] + 56) = c->r[19];
    *W(c->r[29] + 68) = c->r[22];
    *W(c->r[29] + 76) = c->r[30];
    *W(c->r[29] + 80) = c->r[31];
    if (c->r[6] == c->r[7]) c->r[23] = 0xB;
    ARG(0) = 0x092E88A0u;
    c->r[6] = (uint32_t)S16(ARG(0) + 18) & 0xFFFF;
    c->r[30] = (uint32_t)S16(ARG(0) + 22) & 0xFFFF;
    *B(c->r[20] + 1) = 0;
    ARG(0) = 0x09520000u;
    c->r[7] = (uint32_t)S8(0x09525881u);
    ARG(0) = *H(c->r[5] + 4);
    if (c->r[7] != 0) goto check;
    c->r[7] = *H(c->r[5] + 6);
    *W(c->r[29] + 40) = c->r[5];
    c->r[5] = 2;
    if (c->r[7] != c->r[5] || ARG(0) == 0) goto check;
    *W(c->r[29] + 32) = c->r[6];
    ARG(0) = 1;
    c->r[5] = (uint32_t)S16(c->r[20] + 22);
    *B(c->r[20] + 1) = 1;
    ARG(0) = c->r[6] + 0xB8;
    c->r[6] = ARG(0) << 16;
    ARG(0) = c->r[30] - c->r[5] + 0xE8;
    c->r[7] = ARG(0) << 16;
    c->r[23] &= 0xFF;
    c->r[6] = (uint32_t)((int32_t)c->r[6] >> 16);
    c->r[7] = (uint32_t)((int32_t)c->r[7] >> 16);
    c->r[5] = 1;
    c->r[8] = c->r[23];
    ARG(0) = 0x08A000C8u; c->r[31] = 0x088CEFE4u; f_0880A6CC(c);
    c->r[22] = 6;
    *B(c->r[2] + 3) = 6;
    ARG(0) = (uint32_t)S8(c->r[20] + 78);
    c->r[5] = (uint32_t)S8(c->r[21] + 9);
    c->r[6] = *W(0x08A05898u);
    c->r[21] = 0x08A3C748u;
    c->r[19] = 0x08A3C7D0u;
    c->r[17] = 1;
    c->r[16] = 4;
    ARG(0) = c->r[5] + ARG(0);
    c->r[18] = 0x08A3C7C6u;
    c->r[5] = c->r[6] != 0 ? 0x08A3CA51u : 0x08A3CA44u;
    ARG(0) = (uint32_t)S8(ARG(0) + c->r[5]); c->r[31] = c->r[6] != 0 ? 0x088CF068u : 0x088CF038u; f_088212F4(c);
    c->r[5] = (uint32_t)S8(c->r[20] + 78);
    ARG(0) = c->r[2];
    c->r[6] = c->r[5] + (c->r[5] << 4);
    c->r[8] = c->r[5] + c->r[6] + c->r[21];
    c->r[5] = (ARG(0) & 0xF) + c->r[18];
    c->r[6] = ARG(0) >> (c->r[16] & 31);
    row_bcd_digits(c, 8, 4, 6, 7, 6, 9);
    ARG(0) = (uint32_t)S8(c->r[5]);
    c->r[16] = *W(c->r[29] + 32);
    *B(c->r[8]) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[20] + 78);
    c->r[5] = (uint32_t)S16(c->r[20] + 22);
    c->r[6] = ARG(0) + (ARG(0) << 4);
    ARG(0) += c->r[6];
    c->r[5] = c->r[30] - c->r[5];
    c->r[6] = c->r[16] + 0xD0;
    c->r[5] += 0xE8;
    c->r[6] <<= 16;
    c->r[7] = c->r[5] << 16;
    ARG(0) += c->r[21];
    c->r[6] = (uint32_t)((int32_t)c->r[6] >> 16);
    c->r[7] = (uint32_t)((int32_t)c->r[7] >> 16);
    c->r[5] = 1;
    c->r[8] = c->r[23]; c->r[31] = 0x088CF128u; f_0880A6CC(c);
    c->r[9] = *W(c->r[29] + 36);
    *B(c->r[2] + 3) = (uint8_t)c->r[22];
    ARG(0) = (uint32_t)S8(c->r[9]);
    c->r[6] = c->r[16];
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S16(c->r[20] + 22);
        c->r[5] = c->r[6] + 0xF8;
        ARG(0) = c->r[30] - ARG(0) + 0xEA;
        c->r[7] = ARG(0) << 16;
        c->r[6] = c->r[5] << 16;
        c->r[6] = (uint32_t)((int32_t)c->r[6] >> 16);
        c->r[7] = (uint32_t)((int32_t)c->r[7] >> 16);
        c->r[5] = 2;
        c->r[8] = c->r[23];
        ARG(0) = 0x08A000C0u; c->r[31] = 0x088CF33Cu; f_0880A6CC(c);
        ARG(0) = *W(c->r[29] + 40);
        *B(c->r[2] + 3) = (uint8_t)c->r[22];
        ARG(0) = *H(ARG(0) + 4);
        goto check;
    }
    ARG(0) = *B(c->r[9] + 4);
    c->r[17] = 1;
    c->r[16] = 4;
    ARG(0) += 1; c->r[31] = 0x088CF150u; f_088212F4(c);
    ARG(0) = (uint32_t)S8(c->r[20] + 78);
    c->r[7] = c->r[2];
    c->r[5] = ARG(0) + (ARG(0) << 4);
    ARG(0) += c->r[5];
    c->r[6] = c->r[21] + 3;
    c->r[5] = c->r[7] & 0xF;
    ARG(0) += c->r[6];
    c->r[5] += c->r[18];
    c->r[21] += 6;
    c->r[8] = c->r[7] >> (c->r[16] & 31);
    row_bcd_digits(c, 4, 7, 8, 9, 8, 10);
    c->r[5] = (uint32_t)S8(c->r[5]);
    c->r[7] = *W(c->r[29] + 32);
    *B(ARG(0)) = (uint8_t)c->r[5];
    ARG(0) = (uint32_t)S8(c->r[20] + 78);
    c->r[5] = (uint32_t)S16(c->r[20] + 22);
    c->r[8] = ARG(0) + (ARG(0) << 4);
    ARG(0) += c->r[8];
    c->r[7] += 0x178;
    ARG(0) += c->r[6];
    c->r[5] = c->r[30] - c->r[5];
    c->r[6] = c->r[7] << 16;
    c->r[5] += 0xEA;
    c->r[7] = c->r[5] << 16;
    c->r[6] = (uint32_t)((int32_t)c->r[6] >> 16);
    c->r[7] = (uint32_t)((int32_t)c->r[7] >> 16);
    c->r[5] = 2;
    c->r[8] = c->r[23]; c->r[31] = 0x088CF218u; f_0880A6CC(c);
    *B(c->r[2] + 3) = (uint8_t)c->r[22];
    ARG(0) = *W(c->r[29] + 36);
    c->r[17] = 1;
    ARG(0) = *W(ARG(0) + 24);
    c->r[16] = 4; c->r[31] = 0x088CF230u; f_088CE5F0(c);
    ARG(0) = c->r[2]; c->r[31] = 0x088CF238u; f_088212F4(c);
    ARG(0) = (uint32_t)S8(c->r[20] + 78);
    c->r[6] = c->r[2];
    c->r[5] = ARG(0) + (ARG(0) << 4);
    ARG(0) += c->r[5];
    c->r[5] = c->r[6] & 0xF;
    ARG(0) += c->r[21];
    c->r[5] += c->r[18];
    c->r[7] = c->r[6] >> (c->r[16] & 31);
    row_bcd_digits(c, 4, 6, 7, 7, 8, 9);
    c->r[5] = (uint32_t)S8(c->r[5]);
    c->r[6] = *W(c->r[29] + 32);
    *B(ARG(0)) = (uint8_t)c->r[5];
    ARG(0) = (uint32_t)S8(c->r[20] + 78);
    c->r[5] = (uint32_t)S16(c->r[20] + 22);
    c->r[7] = ARG(0) + (ARG(0) << 4);
    c->r[5] = c->r[30] - c->r[5];
    ARG(0) += c->r[7];
    c->r[6] += 0x1E8;
    c->r[5] += 0xEA;
    c->r[6] <<= 16;
    c->r[7] = c->r[5] << 16;
    ARG(0) += c->r[21];
    c->r[6] = (uint32_t)((int32_t)c->r[6] >> 16);
    c->r[7] = (uint32_t)((int32_t)c->r[7] >> 16);
    c->r[5] = 2;
    c->r[8] = c->r[23]; c->r[31] = 0x088CF2F8u; f_0880A6CC(c);
    ARG(0) = *W(c->r[29] + 40);
    *B(c->r[2] + 3) = (uint8_t)c->r[22];
    ARG(0) = *H(ARG(0) + 4);
check:
    if (ARG(0) == 0) { ARG(0) = c->r[20]; c->r[31] = 0x088CF358u; f_088231C8(c); }
    c->r[16] = *W(c->r[29] + 44);
    c->r[17] = *W(c->r[29] + 48);
    c->r[18] = *W(c->r[29] + 52);
    c->r[19] = *W(c->r[29] + 56);
    c->r[20] = *W(c->r[29] + 60);
    c->r[21] = *W(c->r[29] + 64);
    c->r[22] = *W(c->r[29] + 68);
    c->r[23] = *W(c->r[29] + 72);
    c->r[30] = *W(c->r[29] + 76);
    c->r[31] = *W(c->r[29] + 80);
    c->r[29] += 0x60;
}
