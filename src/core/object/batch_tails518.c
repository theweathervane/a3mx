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
void f_08809FC8(Cpu *c); void f_0880A6CC(Cpu *c); void f_0880AA74(Cpu *c); void f_0880B6CC(Cpu *c);
void f_0881DF10(Cpu *c); void f_08833220(Cpu *c); void f_08837690(Cpu *c); void f_0883771C(Cpu *c);
void f_088379B8(Cpu *c); void f_08861848(Cpu *c); void f_0886B68C(Cpu *c); void f_0886B880(Cpu *c);
void f_0886B954(Cpu *c); void f_0886E3CC(Cpu *c); void f_0887C408(Cpu *c); void f_0887C4CC(Cpu *c);
void f_08886E18(Cpu *c); void f_08887AFC(Cpu *c); void f_088A18A0(Cpu *c); void f_088A196C(Cpu *c);
void f_088A1A38(Cpu *c); void f_088CCEBC(Cpu *c); void f_088CD2D8(Cpu *c); void f_088CD490(Cpu *c);
void f_088D7DB8(Cpu *c); void f_088E348C(Cpu *c); void f_0891C350(Cpu *c);

/* One 0882CB34 row: 0x0880A6CC (text, 3, 0x90, y) lit (3) when the cursor +22 is this row, else
 * dim (9); then the cursor read back into s3. */
static void option_row_draw(Cpu *c, uint32_t text, uint32_t y, int lit, uint32_t ra_lit, uint32_t ra_dim) {
    ARG(0) = text;
    c->r[5] = 3;
    c->r[6] = 0x90;
    c->r[7] = y;
    c->r[8] = lit ? 3 : 9; c->r[31] = lit ? ra_lit : ra_dim; f_0880A6CC(c);
}

/* (a): up/down move the cursor +22 over three rows with wrap (0x0887C4CC 0x38), a confirm the
 * page +4 on (0x39); the three rows (0x089FE0E0/0x089FE0EC/0x089FE0F8 at 0x9D/0xAD/0xBD) and
 * 0x08837690, 0x088379B8, 0x0883771C, 0x08886E18, 0x08887AFC, 0x0881DF10, 0x0880B6CC. */
SFA_FUNC(0882CB34, three_row_menu) {
    c->r[29] -= 0x40;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x08E75BA0u;
    c->r[5] = *W(ARG(0) + 12);
    c->r[6] = *W(ARG(0) + 56);
    *W(c->r[29] + 40) = c->r[18];
    c->r[5] |= c->r[6];
    *W(c->r[29] + 44) = c->r[19];
    c->r[5] &= 0xFFFF;
    *W(c->r[29] + 36) = c->r[17];
    ARG(0) = 3;
    c->r[6] = c->r[5] & 0x8;
    c->r[19] = 0x089FE0E0u;
    c->r[18] = 0x089FE0ECu;
    *W(c->r[29] + 48) = c->r[31];
    c->r[17] = 0x089FE0F8u;
    if (c->r[6] != 0 || (c->r[6] = c->r[5] & 0x4) != 0) {
        int up = (c->r[5] & 0x8) != 0;
        if (up) {
            *H(c->r[16] + 22) = (uint16_t)(S16(c->r[16] + 22) - 1);
            *H(c->r[16] + 22) = (uint16_t)(S16(c->r[16] + 22) + 3);
        } else {
            *H(c->r[16] + 22) = (uint16_t)(S16(c->r[16] + 22) + 1);
        }
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        DIV(c, c->r[5], ARG(0));
        ARG(0) = 0;
        c->r[5] = 0x38;
        c->r[6] = 0xC0;
        c->r[7] = c->hi;
        *H(c->r[16] + 22) = (uint16_t)c->r[7]; c->r[31] = up ? 0x0882CBC4u : 0x0882CC04u; f_0887C4CC(c);
    } else {
        ARG(0) = c->r[5] & 0x80;
        if (ARG(0) != 0) {
            c->r[5] = *H(c->r[16] + 4);
            ARG(0) = 0;
            c->r[5] += 1;
            *H(c->r[16] + 4) = (uint16_t)c->r[5];
            c->r[5] = 0x39;
            c->r[6] = 0xC0; c->r[31] = 0x0882CC34u; f_0887C4CC(c);
        }
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 22);
    option_row_draw(c, c->r[19], 0x9D, ARG(0) == 0, 0x0882CC58u, 0x0882CC74u);
    c->r[19] = (uint32_t)S16(c->r[16] + 22);
    option_row_draw(c, c->r[18], 0xAD, c->r[19] == 1, 0x0882CC9Cu, 0x0882CCB8u);
    c->r[19] = (uint32_t)S16(c->r[16] + 22);
    option_row_draw(c, c->r[17], 0xBD, c->r[19] == 2, 0x0882CCE0u, 0x0882CCFCu);
    c->r[31] = 0x0882CD04u; f_08837690(c);
    c->r[31] = 0x0882CD0Cu; f_088379B8(c);
    c->r[31] = 0x0882CD14u; f_0883771C(c);
    c->r[31] = 0x0882CD1Cu; f_08886E18(c);
    c->r[31] = 0x0882CD24u; f_08887AFC(c);
    c->r[31] = 0x0882CD2Cu; f_0881DF10(c);
    c->r[31] = 0x0882CD34u; f_0880B6CC(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[19] = *W(c->r[29] + 44);
    c->r[31] = *W(c->r[29] + 48);
    c->r[29] += 0x40;
}

/* (a, b): on a confirm from the side 0x08B01F36 bit 0 names (its pad 0x08E75BA0 +12, else +56)
 * +20 cleared, 0x0887C4CC (0x39), that side's select state reset (as 0882CE94, +340 2), on
 * b's +79 4 the other side (by a's +53) ready (+404/+400 0, +340 1); a's +53/+41/+57 from
 * 0x08B01F36, 0x088E348C (a, 1), 0x08809FC8, 0x0880AA74 and the page 5/5/0; always 0x0880A6CC
 * (0x089FE0D0), 0x08837690 and 0x08887AFC. */
SFA_FUNC(0882D2E0, side_confirm_reset) {
    c->r[29] -= 0x40;
    *W(c->r[29] + 36) = c->r[17];
    c->r[17] = 0x08B00000u;
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 44) = c->r[19];
    c->r[16] = ARG(0);
    c->r[19] = (uint32_t)S8(c->r[17] + 7990) & 0x1;
    ARG(0) = 0x08E75BA0u;
    *W(c->r[29] + 40) = c->r[18];
    *W(c->r[29] + 48) = c->r[31];
    c->r[18] = c->r[5];
    ARG(0) = *W(ARG(0) + (c->r[19] != 0 ? 12 : 56)) & 0xFFFF;
    ARG(0) &= 0x80;
    {
        int none = ARG(0) == 0;
        ARG(0) = 0x08A00000u;
        if (none) goto tail;
    }
    *H(c->r[16] + 20) = 0;
    ARG(0) = 0;
    c->r[5] = 0x39;
    c->r[6] = 0xC0; c->r[31] = 0x0882D34Cu; f_0887C4CC(c);
    ARG(0) = c->r[19] != 0 ? 0x092E3EA0u : 0x092E4338u;
    *B(ARG(0) + 432) = 0;
    *B(ARG(0) + 431) = 0;
    *B(ARG(0) + 428) = 0;
    *B(ARG(0) + 385) = 0;
    *B(ARG(0) + 430) = 0;
    *B(ARG(0) + 356) = 0;
    *B(ARG(0) + 451) = 0;
    *H(ARG(0) + 426) = 0;
    *B(ARG(0) + 374) = 0;
    *B(ARG(0) + 373) = 0;
    *H(ARG(0) + 404) = 0;
    c->r[6] = (uint32_t)S8(ARG(0) + 448);
    *W(ARG(0) + 400) = 0;
    *W(ARG(0) + 352) = 0;
    c->r[5] = (uint32_t)S8(ARG(0) + 450);
    *B(ARG(0) + 338) = (uint8_t)c->r[6];
    c->r[6] = 0x90;
    *B(ARG(0) + 386) = (uint8_t)c->r[5];
    *H(ARG(0) + 420) = 0x90;
    *H(ARG(0) + 424) = 0;
    *B(ARG(0) + 412) = 0;
    c->r[5] = 2;
    *B(ARG(0) + 336) = 0;
    *B(ARG(0) + 340) = 2;
    *B(ARG(0) + 341) = 0;
    ARG(0) = (uint32_t)S8(c->r[18] + 79);
    c->r[5] = 4;
    if (ARG(0) == c->r[5]) {
        ARG(0) = (uint32_t)S8(c->r[16] + 53) & 0x1;
        ARG(0) = ARG(0) != 0 ? 0x092E4338u : 0x092E3EA0u;
        c->r[5] = 0;
        *H(ARG(0) + 404) = 0;
        c->r[6] = 1;
        *W(ARG(0) + 400) = 0;
        *B(ARG(0) + 340) = 1;
    }
    c->r[5] = (uint32_t)S8(c->r[17] + 7990);
    ARG(0) = c->r[16];
    *B(c->r[16] + 53) = (uint8_t)c->r[5];
    *B(c->r[16] + 41) = (uint8_t)c->r[5];
    *B(c->r[16] + 57) = (uint8_t)c->r[5];
    c->r[5] = 1; c->r[31] = 0x0882D444u; f_088E348C(c);
    c->r[31] = 0x0882D44Cu; f_08809FC8(c);
    c->r[31] = 0x0882D454u; f_0880AA74(c);
    ARG(0) = 5;
    *H(c->r[16] + 2) = 5;
    *H(c->r[16] + 4) = 5;
    *H(c->r[16] + 6) = 0;
    ARG(0) = 0x08A00000u;
tail:
    c->r[5] = 2;
    c->r[6] = 0x58;
    c->r[7] = 5;
    c->r[8] = 0xB;
    ARG(0) = 0x089FE0D0u; c->r[31] = 0x0882D480u; f_0880A6CC(c);
    c->r[31] = 0x0882D488u; f_08837690(c);
    c->r[31] = 0x0882D490u; f_08887AFC(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[19] = *W(c->r[29] + 44);
    c->r[31] = *W(c->r[29] + 48);
    c->r[29] += 0x40;
}

/* (a, b, c): the +824 marks of the three fighters. Unless 0x088D7DB8 says so or a 0x08E75910
 * +57/+41/+53 bit 2 is set, the pair x/y (0x088A1A38 of 0x088A18A0 and 0x088A196C) and the third
 * z (0x088A1A38 (2)), z's +820 x's +337; with the 0x092E1228 +56 side in x or y the +424 bit 0
 * and the 0x08E7591A bit choose between x and z (y 1), else among x, y and z; otherwise a and b
 * 1 and c 1 unless b's +424 has all of 0x197 or c's bit 0 is set. */
SFA_FUNC(088A5914, team_marks_set) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = c->r[6];
    c->r[17] = c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[20];
    *W(c->r[29] + 36) = c->r[21];
    *W(c->r[29] + 40) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x088A5944u; f_088D7DB8(c);
    c->r[20] = 1;
    if (c->r[2] == 0) goto plain;
    c->r[19] = 0x08E75910u;
    ARG(0) = (uint32_t)S8(c->r[19] + 57);
    c->r[5] = (uint32_t)S8(c->r[19] + 41);
    c->r[6] = (uint32_t)S8(c->r[19] + 53);
    ARG(0) = (ARG(0) | c->r[5] | c->r[6]) & 0x4;
    c->r[21] = c->r[16];
    if (ARG(0) != 0) goto plain;
    ARG(0) = c->r[21];
    c->r[5] = c->r[17];
    c->r[6] = c->r[18]; c->r[31] = 0x088A5984u; f_088A18A0(c);
    ARG(0) = c->r[2]; c->r[31] = 0x088A598Cu; f_088A1A38(c);
    c->r[16] = c->r[2];
    ARG(0) = c->r[21];
    c->r[5] = c->r[17];
    c->r[6] = c->r[18]; c->r[31] = 0x088A59A0u; f_088A196C(c);
    ARG(0) = c->r[2]; c->r[31] = 0x088A59A8u; f_088A1A38(c);
    c->r[17] = c->r[2];
    c->r[18] = 2;
    ARG(0) = 2; c->r[31] = 0x088A59B8u; f_088A1A38(c);
    c->r[6] = (uint32_t)S8(c->r[16] + 337);
    ARG(0) = c->r[2];
    *W(ARG(0) + 820) = c->r[6];
    c->r[7] = *H(c->r[19] + 10);
    c->r[5] = (uint32_t)S16(0x092E1228u + 56);
    c->r[6] = c->r[20] << (c->r[6] & 31);
    c->r[6] = c->r[7] & c->r[6];
    {
        int side_in = 0;
        if (c->r[5] == c->r[20]) {
            c->r[7] = 0x092E3EA0u;
            side_in = c->r[16] == c->r[7] || c->r[17] == c->r[7];
        }
        if (!side_in) {
            int two = c->r[5] == c->r[18];
            c->r[5] = 0x092E0000u;
            if (two) {
                c->r[5] = 0x092E4338u;
                side_in = c->r[16] == c->r[5] || c->r[17] == c->r[5];
            }
        }
        if (side_in) {
            if (c->r[6] != 0) {
                *W(ARG(0) + 824) = 1;
                *W(c->r[16] + 824) = 0;
            } else {
                c->r[5] = (uint32_t)S16(ARG(0) + 424) & 0x1;
                if (c->r[5] != 0) {
                    *W(ARG(0) + 824) = 0;
                    *W(c->r[16] + 824) = 1;
                } else {
                    c->r[5] = (uint32_t)S16(c->r[16] + 424) & 0x1;
                    if (c->r[5] != 0) {
                        *W(ARG(0) + 824) = 1;
                        *W(c->r[16] + 824) = 0;
                    } else {
                        *W(ARG(0) + 824) = 0;
                        *W(c->r[16] + 824) = 1;
                    }
                }
            }
            *W(c->r[17] + 824) = 1;
            goto out;
        }
    }
    if (c->r[6] != 0) {
        *W(c->r[16] + 824) = 0;
        *W(ARG(0) + 824) = 1;
        *W(c->r[17] + 824) = 1;
        goto out;
    }
    c->r[5] = (uint32_t)S16(c->r[16] + 424);
    c->r[6] = (uint32_t)S16(c->r[17] + 424);
    c->r[7] = c->r[5] & 0x1;
    c->r[5] = c->r[6] & 0x1;
    if (c->r[7] != 0) {
        if (c->r[5] != 0) {
            *W(c->r[16] + 824) = 1;
            *W(ARG(0) + 824) = 0;
            *W(c->r[17] + 824) = 0;
            goto out;
        }
        *W(c->r[17] + 824) = 1;
    } else {
        *W(c->r[17] + 824) = c->r[5] != 0 ? 0 : 1;
    }
    c->r[17] = (uint32_t)S16(c->r[16] + 424) & 0x1;
    *W(c->r[16] + 824) = c->r[17] == 0 ? 1 : 0;
    goto out;
plain:
    *W(c->r[16] + 824) = c->r[20];
    ARG(0) = (uint32_t)S16(c->r[17] + 424) & 0x197;
    c->r[5] = 0x197;
    *W(c->r[17] + 824) = c->r[20];
    if (ARG(0) == c->r[5]) { *W(c->r[18] + 824) = c->r[20]; goto out; }
    ARG(0) = (uint32_t)S16(c->r[18] + 424) & 0x1;
    *W(c->r[18] + 824) = ARG(0) == 0 ? 1 : 0;
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[20] = *W(c->r[29] + 32);
    c->r[21] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* The 088CCEF0 record: the 0x354-byte 0x09519588 slot (+7 + 2 +8). */
static uint32_t edit_record(Cpu *c) {
    ARG(0) = (uint32_t)S8(c->r[16] + 8);
    c->r[5] = (uint32_t)S8(c->r[16] + 7);
    ARG(0) = c->r[5] + (ARG(0) << 1);
    c->r[5] = 0x354;
    int64_t m = (int64_t)(int32_t)ARG(0) * (int32_t)c->r[5];
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    return c->lo;
}

/* (a): by +1: 0 both pads' 0x088CD490; a confirm (0x39) to 2 on an empty record, else on with
 * +13 1; a cancel (0x2F) 0x08E75914 and +1 cleared; 1 (first frame +2 clear) the yes/no pick
 * 0x088CD2D8 into +13 for both pads, a confirm ends (+1 0) on yes or counts +2, a cancel ends;
 * 2 0x088CCEBC, the record cleared, 0x08E75914, +1 and +2 cleared. */
SFA_FUNC(088CCEF0, record_erase_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 1);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 1;
    if (ARG(0) == 0) {
        c->r[17] = 0x08E75BA0u;
        ARG(0) = c->r[17];
        c->r[5] = c->r[16]; c->r[31] = 0x088CCF24u; f_088CD490(c);
        ARG(0) = c->r[17] + 0x2C;
        c->r[5] = c->r[16]; c->r[31] = 0x088CCF30u; f_088CD490(c);
        ARG(0) = *W(c->r[17] + 12) | *W(c->r[17] + 56);
        c->r[5] = ARG(0) & 0x80;
        ARG(0) &= 0x100;
        if (c->r[5] != 0) {
            ARG(0) = 0;
            c->r[5] = 0x39;
            c->r[6] = 0xC0; c->r[31] = 0x088CCF58u; f_0887C4CC(c);
            c->r[5] = edit_record(c);
            ARG(0) = (uint32_t)S8(c->r[5] + 0x09519588u);
            int used = ARG(0) != 0;
            ARG(0) = 2;
            if (!used) { *B(c->r[16] + 1) = 2; goto out; }
            ARG(0) = (uint32_t)S8(c->r[16] + 1) + 1;
            c->r[5] = 1;
            *B(c->r[16] + 1) = (uint8_t)ARG(0);
            *B(c->r[16] + 13) = 1;
            goto out;
        }
        {
            int none = ARG(0) == 0;
            ARG(0) = 0;
            if (none) goto out;
        }
        c->r[5] = 0x2F;
        c->r[6] = 0xC0; c->r[31] = 0x088CCFC0u; f_0887C4CC(c);
        ARG(0) = 0x08E75910u;
        *H(ARG(0) + 4) = 0;
        *B(c->r[16] + 1) = 0;
        goto out;
    }
    {
        int other = ARG(0) != c->r[5];
        c->r[5] = 2;
        if (other) {
            if (ARG(0) != c->r[5]) goto out;
            ARG(0) = c->r[16]; c->r[31] = 0x088CD080u; f_088CCEBC(c);
            c->r[6] = edit_record(c);
            c->r[5] = c->r[6] + 0x09519588u;
            for (ARG(0) = 0; ARG(0) < 0x354; ARG(0)++) *B(c->r[5] + ARG(0)) = 0;
            c->r[5] += 0x354;
            c->r[6] = 0;
            ARG(0) = 0x08E75910u;
            *H(ARG(0) + 4) = 0;
            *B(c->r[16] + 1) = 0;
            *B(c->r[16] + 2) = 0;
            goto out;
        }
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 2);
    {
        int later = c->r[5] != 0;
        ARG(0) += 1;
        if (later) { *B(c->r[16] + 1) = (uint8_t)ARG(0); goto out; }
    }
    c->r[17] = 0x08E75BA0u;
    c->r[5] = (uint32_t)S8(c->r[16] + 13);
    ARG(0) = c->r[17];
    c->r[6] = 1; c->r[31] = 0x088CD000u; f_088CD2D8(c);
    *B(c->r[16] + 13) = (uint8_t)c->r[2];
    c->r[5] = (uint32_t)S8(c->r[16] + 13);
    ARG(0) = c->r[17] + 0x2C;
    c->r[6] = 1; c->r[31] = 0x088CD014u; f_088CD2D8(c);
    *B(c->r[16] + 13) = (uint8_t)c->r[2];
    ARG(0) = *W(c->r[17] + 12) | *W(c->r[17] + 56);
    c->r[5] = ARG(0) & 0x80;
    ARG(0) &= 0x100;
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 13);
        if (ARG(0) != 0) {
            *B(c->r[16] + 1) = 0;
            *B(c->r[16] + 2) = 0;
        } else {
            ARG(0) = (uint32_t)S8(c->r[16] + 2) + 1;
            *B(c->r[16] + 2) = (uint8_t)ARG(0);
        }
        goto out;
    }
    if (ARG(0) != 0) {
        *B(c->r[16] + 1) = 0;
        *B(c->r[16] + 2) = 0;
    }
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* The 088D465C cue: 0x0887C4CC (0, 0x38, 0xC0). */
static void stat_cue(Cpu *c, uint32_t ra) {
    ARG(0) = 0;
    c->r[5] = 0x38;
    c->r[6] = 0xC0; c->r[31] = ra; f_0887C4CC(c);
}

/* (a): the stat editor at 0x09525DA0 (pad 0x09525DF0's +12/+20): down/up move the row +43 over
 * 0..4 with wrap; right raises the row's +0x14 value by one within the 0x08A3E870 limit (column
 * +42) and spends 2/3/4 points (+4, by the new value against 101/121), left lowers it (not below
 * the +0x1E floor) and gives them back within +8; else 0x08833220 (the pad) cancels (+6 0,
 * 0x0887C4CC 0x2F). Each move cues 0x38. */
SFA_FUNC(088D465C, stat_points_edit) {
    c->r[29] -= 0x20;
    c->r[7] = *W(0x09525DF0u);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[7] + 12);
    c->r[5] = *W(c->r[7] + 20);
    c->r[8] = 0x09520000u;
    c->r[6] = (ARG(0) | c->r[5]) & 0xFFFF;
    ARG(0) = 0x09525DA0u;
    c->r[8] = c->r[6] & 0x4;
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = ARG(0) + 0x14;
    if (c->r[8] != 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 43) + 1;
        c->r[6] = c->r[5] << 24;
        *B(ARG(0) + 43) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[6] >> 24);
        c->r[5] = (int32_t)c->r[5] < 5;
        if (c->r[5] == 0) *B(ARG(0) + 43) = 0;
        stat_cue(c, 0x088D46C8u);
        goto out;
    }
    c->r[8] = c->r[6] & 0x8;
    if (c->r[8] != 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 43) - 1;
        c->r[6] = c->r[5] << 24;
        *B(ARG(0) + 43) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[6] >> 24);
        int ok = (int32_t)c->r[5] >= 0;
        c->r[5] = 4;
        if (!ok) *B(ARG(0) + 43) = 4;
        stat_cue(c, 0x088D470Cu);
        goto out;
    }
    c->r[8] = c->r[6] & 0x1;
    c->r[6] &= 0x2;
    if (c->r[8] != 0) {
        c->r[6] = (uint32_t)S8(ARG(0) + 42);
        c->r[7] = (uint32_t)S8(ARG(0) + 43);
        c->r[6] = c->r[6] + (c->r[6] << 2) + c->r[7];
        c->r[8] = c->r[6] + c->r[6];
        c->r[7] += c->r[7];
        c->r[9] = 0x08A3E870u;
        c->r[6] = c->r[5] + c->r[7];
        c->r[7] = (uint32_t)S16(c->r[6]);
        c->r[9] = (uint32_t)S16(c->r[8] + c->r[9] + 10);
        c->r[7] += 1;
        c->r[8] = 2;
        c->r[10] = (int32_t)c->r[7] < 101;
        c->r[5] = *W(ARG(0) + 4);
        if (c->r[10] == 0) {
            c->r[8] = 4;
            c->r[10] = (int32_t)c->r[7] < 121;
            if (c->r[10] != 0) c->r[8] = 3;
        }
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[8];
        {
            int short_ = c->r[5] != 0;
            c->r[5] = (int32_t)c->r[9] < (int32_t)c->r[7];
            if (short_) goto out;
        }
        {
            int over = c->r[5] != 0;
            c->r[5] = ARG(0);
            if (over) goto out;
        }
        *H(c->r[6]) = (uint16_t)c->r[7];
        c->r[6] = *W(c->r[5] + 4) - c->r[8];
        ARG(0) = 0;
        *W(c->r[5] + 4) = c->r[6];
        c->r[5] = 0x38;
        c->r[6] = 0xC0; c->r[31] = 0x088D47A8u; f_0887C4CC(c);
        goto out;
    }
    if (c->r[6] != 0) {
        c->r[9] = (uint32_t)S8(ARG(0) + 43);
        c->r[8] = 2;
        c->r[9] += c->r[9];
        c->r[6] = c->r[5] + c->r[9];
        c->r[7] = (uint32_t)S16(c->r[6]) - 1;
        c->r[10] = (int32_t)c->r[7] < 100;
        c->r[5] = *W(ARG(0) + 4);
        if (c->r[10] == 0) {
            c->r[8] = 4;
            c->r[10] = (int32_t)c->r[7] < 120;
            if (c->r[10] != 0) c->r[8] = 3;
        }
        c->r[10] = *W(ARG(0) + 8);
        c->r[5] += c->r[8];
        c->r[5] = (int32_t)c->r[10] < (int32_t)c->r[5];
        {
            int full = c->r[5] != 0;
            c->r[5] = ARG(0) + 0x1E;
            if (full) goto out;
        }
        c->r[5] = (uint32_t)S16(c->r[5] + c->r[9]);
        c->r[5] = (int32_t)c->r[7] < (int32_t)c->r[5];
        {
            int floor_ = c->r[5] != 0;
            c->r[5] = ARG(0);
            if (floor_) goto out;
        }
        *H(c->r[6]) = (uint16_t)c->r[7];
        c->r[6] = *W(c->r[5] + 4) + c->r[8];
        ARG(0) = 0;
        *W(c->r[5] + 4) = c->r[6];
        c->r[5] = 0x38;
        c->r[6] = 0xC0; c->r[31] = 0x088D4834u; f_0887C4CC(c);
        goto out;
    }
    ARG(0) = c->r[7]; c->r[31] = 0x088D4844u; f_08833220(c);
    if (c->r[2] == 0) goto out;
    *H(c->r[16] + 6) = 0;
    ARG(0) = 0;
    c->r[5] = 0x2F;
    c->r[6] = 0xC0; c->r[31] = 0x088D4860u; f_0887C4CC(c);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (a, with +92 o and the +0x52 counts): when the +0x53 timer runs out (back to 0xE) the +0x52
 * count on, 0x0886E3CC (0x08A641EC +0/+1, 4) for a and o, 0x0887C408 (+337, 0x23F) on the first
 * with o's +698, and 0x0886B68C (0x41) to 0x0891C350; else 0x0886B880, the o +698 check
 * (0x0886B954) to 0x0891C350, o's +656 0 (0xB when the +0x33A half runs out, back to 2), o's +22
 * shake by 0x08E7594B bit 0 and 0x08861848. */
SFA_FUNC(0891C16C, grab_shake_steps) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = ARG(0) + 0x52;
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = *B(c->r[18] + 1) - 1;
    c->r[6] = c->r[5] & 0xFF;
    *B(c->r[18] + 1) = (uint8_t)c->r[5];
    c->r[5] = c->r[6] & 0x80;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S8(c->r[18]);
        c->r[5] = 0xE;
        *B(c->r[18] + 1) = 0xE;
        ARG(0) += 1;
        *B(c->r[18]) = (uint8_t)ARG(0);
        c->r[19] = 0x08A60000u;
        c->r[5] = *B(c->r[19] + 16876);
        ARG(0) = c->r[16];
        c->r[6] = 4; c->r[31] = 0x0891C1D0u; f_0886E3CC(c);
        ARG(0) = c->r[19] + 0x41EC;
        c->r[5] = *B(ARG(0) + 1);
        ARG(0) = *W(c->r[16] + 92);
        c->r[6] = 4; c->r[31] = 0x0891C1E4u; f_0886E3CC(c);
        ARG(0) = (uint32_t)S8(c->r[17] + 698);
        if (ARG(0) != 0) {
            ARG(0) = (uint32_t)S8(c->r[18]);
            c->r[5] = 1;
            if (ARG(0) == c->r[5]) {
                c->r[5] = (uint32_t)S8(c->r[16] + 337);
                ARG(0) = c->r[16];
                c->r[6] = 0x23F; c->r[31] = 0x0891C210u; f_0887C408(c);
            }
        }
        ARG(0) = c->r[16];
        c->r[5] = 0x41; c->r[31] = 0x0891C21Cu; f_0886B68C(c);
        if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0891C248u; f_0891C350(c); goto out; }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0891C22Cu; f_0886B880(c);
    ARG(0) = (uint32_t)S8(c->r[18]);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(c->r[17] + 698);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0891C2D4u; f_0891C350(c); goto out; }
        ARG(0) = c->r[16]; c->r[31] = 0x0891C274u; f_0886B954(c);
        if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0891C2B0u; f_0891C350(c); goto out; }
    }
    *B(c->r[17] + 656) = 0;
    ARG(0) = c->r[16] + 0x334;
    c->r[5] = (uint32_t)S16(ARG(0) + 6) - 1;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 6) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    {
        int out_ = (int32_t)c->r[5] < 0;
        c->r[5] = 2;
        if (out_) {
            *H(ARG(0) + 6) = 2;
            ARG(0) = 0xB;
            *B(c->r[17] + 656) = 0xB;
        }
    }
    ARG(0) = (uint32_t)S16(c->r[17] + 22);
    c->r[5] = 0x08E70000u;
    ARG(0) += 1;
    *H(c->r[17] + 22) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S8(0x08E75910u + 59) & 0x1;
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S16(c->r[17] + 22) - 2;
        *H(c->r[17] + 22) = (uint16_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0891C334u; f_08861848(c);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}
