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
void f_0880A6CC(Cpu *c); void f_0880A7B0(Cpu *c); void f_0880E788(Cpu *c); void f_0880E898(Cpu *c);
void f_088D55F8(Cpu *c); void f_088DD114(Cpu *c); void f_088DD124(Cpu *c); void f_088E701C(Cpu *c);

#define PICK 0x08A3F2B2u   /* the slot the cursor is on (signed byte) */

/* The slot of the order list (s3: 8 ids) holding id, searched from 7 down; 0 when none does.
 * Left in r[slot] as the original does, with a0 the last id read. */
static void slot_of(Cpu *c, int slot, uint32_t id) {
    c->r[slot] = 7;
    ARG(0) = c->r[slot] + c->r[19];
    for (;;) {
        ARG(0) = (uint32_t)S8(ARG(0));
        if (ARG(0) == id) { c->r[slot] = (uint32_t)(int32_t)(int16_t)c->r[slot]; return; }
        c->r[slot] -= 1;
        ARG(0) = c->r[slot] + c->r[19];
        if ((int32_t)c->r[slot] < 0) break;
    }
    c->r[slot] = 0;
}

/* The order screen's rows and cursor, the rest of 0x088E7380 in its 0x70 frame (s0 / s4 / s1
 * / s2 the panel box, s3 the order list, s5 the screen, fp the names; +52 the rows, +56 the
 * last slot, +60 the wrap slot, +64 the pad). The panel (0x0880E788) and its lines
 * (0x0880E898) at 0xC0..0x160, nine rows of 16: each of the shown rows has its name (fp + 2
 * slot) and its 0x08A0141C label, in colour 0xB / 0xA, or 4 / 2 on the cursor (0x08A3F2B2), as
 * the slot is 0x088DD124's own or not. Fewer than 8 rows close the panel off at the bottom.
 * Then for each row its fighters' marks (0x08B03EE0 / 0x08B03F18 by slot and place: 0 the
 * mark 3, 2 the mark 0, else the 0x08A01420 text; a highlight on the last while 0x08E75930
 * bit 0x10 blinks, and on the next place to fill when +40 is 0). Last the pad moves the cursor
 * (bits 0xA up, 5 down, 0x088D55F8 each), wrapping past +56 to 0 and below 0 to +60, and
 * 0x088E701C (the screen, the slot) finishes. */
static void order_rows_draw(Cpu *c) {
    uint32_t x = c->r[21];
    c->r[5] = 0x30;
    c->r[20] = 0x160;
    ARG(0) = c->r[22]; c->r[6] = c->r[20]; c->r[7] = 0x30; c->r[8] = 0xFFFFFFFFu; c->r[9] = 0xE;
    c->r[31] = 0x088E7704u; f_0880E898(c);
    c->r[23] = 0x08A0141Cu;
    c->r[17] = 0x40;
    c->r[16] = 0;
    /* the nine rows: their lines, and the names of those shown */
    do {
        slot_of(c, 18, c->r[16]);
        ARG(0) = c->r[22]; c->r[5] = c->r[17]; c->r[6] = c->r[20]; c->r[7] = c->r[17];
        c->r[8] = 0xFFFFFFFFu; c->r[9] = 0xE;
        c->r[31] = 0x088E775Cu; f_0880E898(c);
        ARG(0) = (int32_t)c->r[16] < (int32_t)*W(c->r[29] + 52);
        c->r[5] = c->r[16] + 1;
        if (ARG(0) != 0) {
            c->r[31] = 0x088E7774u; f_088DD124(c);
            ARG(0) = (uint32_t)S8(PICK);
            int own = c->r[18] == c->r[2];
            c->r[5] = ARG(0);
            if (own) ARG(0) = c->r[16] == c->r[5] ? 4 : 0xB;
            else ARG(0) = c->r[16] == c->r[5] ? 2 : 0xA;
            *H(c->r[29] + 68) = (uint16_t)c->r[20];
            c->r[20] = ARG(0);
            ARG(0) = c->r[18] + c->r[18] + c->r[30];
            c->r[6] = 0xC8; c->r[5] = 1; c->r[7] = c->r[17]; c->r[8] = c->r[20];
            c->r[31] = 0x088E77CCu; f_0880A6CC(c);
            c->r[6] = 0xD0; ARG(0) = c->r[23]; c->r[5] = 1; c->r[7] = c->r[17]; c->r[8] = c->r[20];
            c->r[31] = 0x088E77E4u; f_0880A6CC(c);
            c->r[20] = (uint32_t)S16(c->r[29] + 68);
            c->r[5] = c->r[16] + 1;
        }
        ARG(0) = c->r[17] + 0x10;
        c->r[16] = (uint32_t)(int32_t)(int16_t)c->r[5];
        c->r[17] = (uint32_t)(int32_t)(int16_t)ARG(0);
        ARG(0) = (int32_t)c->r[16] < 9;
    } while (ARG(0) != 0);
    c->r[17] = 0x160;
    c->r[16] = 0xC0;
    ARG(0) = 0xE0; c->r[5] = 0x40; c->r[6] = c->r[17]; c->r[7] = c->r[16];
    c->r[8] = 0xFFFFFFFFu; c->r[9] = 0xE;
    c->r[31] = 0x088E782Cu; f_0880E898(c);
    if ((int32_t)*W(c->r[29] + 52) < 8) {
        /* fewer rows: the panel closed off below the last */
        uint32_t d = (7 - *W(c->r[29] + 56)) << 4;
        c->r[5] = (uint32_t)(int32_t)(int16_t)(c->r[16] - d) + 1;
        c->r[16] = (uint32_t)(int32_t)(int16_t)(c->r[17] - d);
        ARG(0) = c->r[5] << 16;
        c->r[17] = (uint32_t)(int32_t)(int16_t)c->r[5];
        c->r[18] = 0x161;
        c->r[20] = 0xC0000000u;
        c->r[7] = 0xC1; ARG(0) = 0xC0; c->r[5] = c->r[17]; c->r[6] = c->r[18]; c->r[8] = c->r[20]; c->r[9] = 0x10;
        c->r[31] = 0x088E7894u; f_0880E788(c);
        ARG(0) = (uint32_t)(int32_t)(int16_t)(c->r[16] + 1);
        c->r[5] = 0x30; c->r[6] = c->r[18]; c->r[7] = c->r[17]; c->r[8] = c->r[20]; c->r[9] = 0x10;
        c->r[31] = 0x088E78B8u; f_0880E788(c);
    }
    ARG(0) = *W(c->r[29] + 52);
    c->r[17] = 0;
    c->r[20] = 0x40;
    if ((int32_t)ARG(0) > 0) {
        *W(c->r[29] + 48) = 0x08B03F18u;
        *W(c->r[29] + 44) = 0x08A01420u;
        c->r[23] = 0x08B03EE0u;
        c->r[30] = 0x08E75910u;
        do {
            /* row r17 at y r20: its places */
            ARG(0) = *B(x + 37);
            c->r[6] = c->r[20] + 0x10;
            c->r[18] = 0;
            c->r[5] = ARG(0) - 1;
            c->r[22] = (uint32_t)(int32_t)(int16_t)c->r[6];
            if ((int32_t)c->r[18] < (int32_t)c->r[5]) {
                do {
                    slot_of(c, 16, c->r[17]);
                    ARG(0) = c->r[16] * 7 + c->r[18];
                    c->r[5] = (uint32_t)S8(ARG(0) + c->r[23]) << 4;
                    c->r[6] = *W(c->r[29] + 48);
                    ARG(0) = (uint32_t)S8(ARG(0) + c->r[6]) + 1;
                    c->r[5] += 0xE0;
                    c->r[16] = (uint32_t)(int32_t)(int16_t)c->r[5];
                    ARG(0) = (uint32_t)(int32_t)(int16_t)ARG(0);
                    if (ARG(0) == 0) {
                        ARG(0) = 3; c->r[5] = c->r[16]; c->r[6] = c->r[20];
                        c->r[31] = 0x088E7990u; f_0880A7B0(c);
                    } else if (ARG(0) == 2) {
                        ARG(0) = 0; c->r[5] = c->r[16]; c->r[6] = c->r[20];
                        c->r[31] = 0x088E79BCu; f_0880A7B0(c);
                    } else {
                        c->r[5] = 2;
                        ARG(0) = *W(c->r[29] + 44); c->r[6] = c->r[16] + 4; c->r[5] = 1;
                        c->r[7] = c->r[20]; c->r[8] = 0xB;
                        c->r[31] = 0x088E79E8u; f_0880A6CC(c);
                    }
                    ARG(0) = *B(x + 37);
                    c->r[5] = ARG(0) - *B(x + 40) - 1;
                    {
                        int last = c->r[18] == c->r[5];
                        c->r[5] = c->r[18] + 1;
                        if (last && (*B(c->r[30] + 32) & 0x10) != 0) {
                            /* the place being filled, blinking */
                            c->r[6] = (uint32_t)(int32_t)(int16_t)(c->r[16] + 0x10);
                            c->r[8] = 0x98FFFFFFu;
                            ARG(0) = c->r[16]; c->r[5] = c->r[20]; c->r[7] = c->r[22]; c->r[9] = 0xE;
                            c->r[31] = 0x088E7A38u; f_0880E788(c);
                            ARG(0) = *B(x + 37);
                            c->r[5] = c->r[18] + 1;
                        } else if (last) c->r[5] = c->r[18] + 1;
                    }
                    c->r[18] = (uint32_t)(int32_t)(int16_t)c->r[5];
                    c->r[5] = (int32_t)c->r[18] < (int32_t)(ARG(0) - 1);
                    c->r[16] = 7;
                } while (c->r[5] != 0);
            }
            c->r[5] = *B(x + 40);
            if (c->r[5] == 0 && ARG(0) != 0) {
                c->r[6] = *B(c->r[30] + 32) & 0x10;
                int blink = c->r[6] != 0;
                c->r[6] = c->r[5];
                if (blink) {
                    /* the next place to fill, blinking: after the row's last */
                    c->r[5] = 7;
                    ARG(0) -= c->r[6];
                    c->r[6] = 7 + c->r[19];
                    for (;;) {
                        c->r[6] = (uint32_t)S8(c->r[6]);
                        int found = c->r[6] == c->r[17];
                        c->r[6] = c->r[5] << 3;
                        if (found) { c->r[5] = c->r[6] - c->r[5]; ARG(0) = c->r[5] + ARG(0); break; }
                        c->r[5] -= 1;
                        c->r[6] = c->r[5] + c->r[19];
                        if ((int32_t)c->r[5] < 0) break;
                    }
                    ARG(0) = ((uint32_t)S8(ARG(0) + c->r[23] - 1) << 4) + 0xE0;
                    ARG(0) = (uint32_t)(int32_t)(int16_t)ARG(0);
                    c->r[6] = (uint32_t)(int32_t)(int16_t)(ARG(0) + 0x10);
                    c->r[8] = 0x88ACACACu;
                    c->r[5] = c->r[20]; c->r[7] = c->r[22]; c->r[9] = 0xE;
                    c->r[31] = 0x088E7AF8u; f_0880E788(c);
                }
            }
            ARG(0) = c->r[17] + 1;
            c->r[5] = *W(c->r[29] + 52);
            c->r[17] = (uint32_t)(int32_t)(int16_t)ARG(0);
            ARG(0) = (int32_t)c->r[17] < (int32_t)c->r[5];
            c->r[20] = c->r[22];
        } while (ARG(0) != 0);
    }
    /* the cursor */
    c->r[5] = *W(c->r[29] + 64);
    ARG(0) = *W(c->r[5] + 12);
    c->r[6] = ARG(0) & 0xA;
    ARG(0) &= 5;
    if (c->r[6] != 0) {
        c->r[16] = c->r[5]; c->r[31] = 0x088E7B30u; f_088D55F8(c);
        c->r[5] = 0x08A40000u;
        c->r[6] = (uint32_t)S8(PICK) - 1;
        ARG(0) = *W(c->r[16] + 12);
        *B(PICK) = (uint8_t)c->r[6];
        ARG(0) &= 5;
    }
    c->r[16] = 0x08A40000u;
    if (ARG(0) != 0) {
        c->r[31] = 0x088E7B58u; f_088D55F8(c);
        ARG(0) = (uint32_t)S8(PICK) + 1;
        *B(PICK) = (uint8_t)ARG(0);
    }
    c->r[5] = *W(c->r[29] + 56);
    ARG(0) = (uint32_t)S8(PICK);
    if ((int32_t)c->r[5] < (int32_t)ARG(0)) {
        *B(PICK) = 0;
        ARG(0) = (uint32_t)S8(PICK);
        c->r[5] = ARG(0);
    } else {
        c->r[5] = ARG(0);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = (uint32_t)S16(c->r[29] + 60);
            *B(PICK) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)S8(PICK);
            c->r[5] = ARG(0);
        }
    }
    ARG(0) = x; c->r[31] = 0x088E7BA4u; f_088E701C(c);
    uint32_t sp = c->r[29];
    c->r[16] = *W(sp + 72);
    c->r[17] = *W(sp + 76);
    c->r[18] = *W(sp + 80);
    c->r[19] = *W(sp + 84);
    c->r[20] = *W(sp + 88);
    c->r[21] = *W(sp + 92);
    c->r[22] = *W(sp + 96);
    c->r[23] = *W(sp + 100);
    c->r[30] = *W(sp + 104);
    c->r[31] = *W(sp + 108);
    c->r[29] += 0x70;
}
/* The own slot's box (s0 / s4 / s1 / s2), where 0x088E7380 branches in for a slot that is the
 * cursor's, then the rows. */
SFA_FUNC(088E76C0, order_screen_draw) {
    ARG(0) = c->r[16]; c->r[5] = c->r[20]; c->r[6] = c->r[17]; c->r[7] = c->r[18];
    c->r[9] = 0xE; c->r[8] = 0x88808000u;
    c->r[31] = 0x088E76E0u; f_0880E788(c);
    c->r[22] = 0xC0;
    order_rows_draw(c);
}
#undef PICK

/* (x): the order screen (x +43 the stage, +37 the rows): the rows shown (+37 - 1, else 3 / 5
 * / 7 by 0x088DD114's count, 3 on stage 4 / 5) go into +52, the last slot +56 and the wrap slot
 * +60; on a first visit (0x08A3F2B1 clear, one row) the cursor starts on 0x088DD124's slot.
 * The left panel (0xC0..0x160 by 0x30..0xC0) with its column lines, each of the nine columns
 * shown its name (0x08A3F2A1 + 2 slot, 0xB for 0x088DD124's own, else 0xA); then the own and
 * the cursor's rows and columns boxed (a different colour where the cursor is not on the own
 * slot), the rest in 0x088E76C0's rows. A 0x70 frame keeping s0..s7, fp and ra; +64 the pad. */
SFA_FUNC(088E7380, order_screen) {
    c->r[29] -= 0x70;
    uint32_t sp = c->r[29];
    *W(sp + 92) = c->r[21];
    uint32_t x = ARG(0);
    c->r[21] = x;
    c->r[6] = 0x08E70000u;
    *W(sp + 84) = c->r[19];
    *W(sp + 104) = c->r[30];
    ARG(0) = *B(x + 43);
    c->r[6] = 0x08E75BA0u;
    c->r[19] = 0x08B03F50u;
    c->r[30] = 0x08A3F2A1u;
    *W(sp + 72) = c->r[16];
    c->r[5] = 4;
    *W(sp + 64) = c->r[6];
    c->r[16] = 0x08A40000u;
    *W(sp + 76) = c->r[17];
    *W(sp + 80) = c->r[18];
    *W(sp + 88) = c->r[20];
    *W(sp + 96) = c->r[22];
    *W(sp + 100) = c->r[23];
    *W(sp + 108) = c->r[31];
    c->r[17] = 0x08A40000u;
    if (ARG(0) == 4 || (c->r[5] = 5, ARG(0) == 5)) {
        ARG(0) = (uint32_t)*B(x + 37) - 1;
        c->r[5] = 3;
    } else {
        c->r[31] = 0x088E7404u; f_088DD114(c);
        ARG(0) = *B(x + 37);
        c->r[6] = c->r[2];
        c->r[5] = 3;
        c->r[7] = (int32_t)c->r[6] < 4;
        ARG(0) -= 1;
        if (c->r[7] == 0) {
            c->r[5] = 7;
            c->r[6] = (int32_t)c->r[6] < 6;
            if (c->r[6] != 0) c->r[5] = 5;
        }
        c->r[5] = (uint32_t)(int32_t)(int16_t)c->r[5];
    }
    c->r[6] = c->r[5] + 1;
    *W(sp + 56) = c->r[5];
    *W(sp + 52) = c->r[6];
    *H(sp + 60) = (uint16_t)c->r[5];
    if (ARG(0) != 0) *B(0x08A3F2B1u) = 0;
    else {
        ARG(0) = (uint32_t)S8(0x08A3F2B1u);
        if (ARG(0) == 0) {
            /* the first visit: the cursor on the own slot */
            c->r[31] = 0x088E745Cu; f_088DD124(c);
            ARG(0) = 1;
            *B(0x08A3F2B2u) = (uint8_t)c->r[2];
            *B(0x08A3F2B1u) = 1;
        }
    }
    c->r[23] = 0xC0;
    c->r[22] = 0x30;
    c->r[8] = 0x808080A0u;
    c->r[6] = 0x160;
    ARG(0) = c->r[23]; c->r[5] = c->r[22]; c->r[7] = c->r[23]; c->r[9] = 0xE;
    c->r[31] = 0x088E7498u; f_0880E788(c);
    ARG(0) = c->r[23]; c->r[5] = c->r[22]; c->r[6] = c->r[23]; c->r[7] = c->r[23];
    c->r[8] = 0xFFFFFFFFu; c->r[9] = 0xE;
    c->r[31] = 0x088E74B4u; f_0880E898(c);
    c->r[20] = 0xE0;
    c->r[16] = 0;
    /* the nine columns: their lines, and the names of those shown */
    do {
        slot_of(c, 17, c->r[16]);
        ARG(0) = c->r[20]; c->r[5] = c->r[22]; c->r[6] = c->r[20]; c->r[7] = c->r[23];
        c->r[8] = 0xFFFFFFFFu; c->r[9] = 0xE;
        c->r[31] = 0x088E7504u; f_0880E898(c);
        ARG(0) = (int32_t)c->r[16] < (int32_t)*W(sp + 52);
        c->r[5] = c->r[16] + 1;
        if (ARG(0) != 0) {
            c->r[18] = c->r[17] + c->r[17] + c->r[30];
            c->r[17] = 0xA;
            c->r[31] = 0x088E7524u; f_088DD124(c);
            if (c->r[2] == c->r[16]) c->r[17] = 0xB;
            c->r[6] = c->r[20] + 4; ARG(0) = c->r[18]; c->r[5] = 1; c->r[7] = c->r[22]; c->r[8] = c->r[17];
            c->r[31] = 0x088E7544u; f_0880A6CC(c);
            c->r[5] = c->r[16] + 1;
        }
        ARG(0) = c->r[20] + 0x10;
        c->r[16] = (uint32_t)(int32_t)(int16_t)c->r[5];
        c->r[20] = (uint32_t)(int32_t)(int16_t)ARG(0);
        ARG(0) = (int32_t)c->r[16] < 9;
    } while (ARG(0) != 0);
    /* the own row (0x40 + 16 slot), and the cursor's when it is elsewhere */
    c->r[20] = 0xC0;
    c->r[31] = 0x088E756Cu; f_088DD124(c);
    c->r[16] = (uint32_t)(int32_t)(int16_t)((c->r[2] << 4) + 0x40);
    ARG(0) = c->r[16] + 0x10;
    c->r[17] = (uint32_t)(int32_t)(int16_t)ARG(0);
    ARG(0) = 0x08A40000u;
    c->r[18] = 0x160;
    c->r[22] = (uint32_t)S8(0x08A3F2B2u);
    c->r[31] = 0x088E7598u; f_088DD124(c);
    if (c->r[22] == c->r[2]) {
        ARG(0) = c->r[20]; c->r[5] = c->r[16]; c->r[6] = c->r[18]; c->r[7] = c->r[17]; c->r[9] = 0xE;
        c->r[8] = 0x88808000u;
        c->r[31] = 0x088E7620u; f_0880E788(c);
        c->r[22] = 0x08A40000u;
    } else {
        ARG(0) = c->r[20]; c->r[5] = c->r[16]; c->r[6] = c->r[18]; c->r[7] = c->r[17]; c->r[9] = 0xE;
        c->r[8] = 0x44808000u;
        c->r[31] = 0x088E75C0u; f_0880E788(c);
        c->r[22] = 0x08A40000u;
        c->r[8] = 0x66010000u;
        c->r[5] = (uint32_t)(int32_t)(int16_t)(((uint32_t)S8(0x08A3F2B2u) << 4) + 0x40);
        c->r[7] = (uint32_t)(int32_t)(int16_t)(c->r[5] + 0x10);
        ARG(0) = c->r[20]; c->r[6] = c->r[18]; c->r[9] = 0xE;
        c->r[8] = 0x66008080u;
        c->r[31] = 0x088E75FCu; f_0880E788(c);
    }
    /* the own column (0xE0 + 16 slot), and the cursor's when it is elsewhere */
    c->r[31] = 0x088E762Cu; f_088DD124(c);
    c->r[16] = (uint32_t)(int32_t)(int16_t)((c->r[2] << 4) + 0xE0);
    ARG(0) = c->r[16] + 0x10;
    c->r[20] = 0x30;
    c->r[17] = (uint32_t)(int32_t)(int16_t)ARG(0);
    c->r[18] = 0xC0;
    c->r[23] = (uint32_t)S8(c->r[22] - 3406);
    c->r[31] = 0x088E7658u; f_088DD124(c);
    c->r[8] = 0x88810000u;
    if (c->r[23] == c->r[2]) { f_088E76C0(c); return; }
    ARG(0) = c->r[16]; c->r[5] = c->r[20]; c->r[6] = c->r[17]; c->r[7] = c->r[18]; c->r[9] = 0xE;
    c->r[8] = 0x66808000u;
    c->r[31] = 0x088E7680u; f_0880E788(c);
    ARG(0) = (uint32_t)(int32_t)(int16_t)(((uint32_t)S8(c->r[22] - 3406) << 4) + 0xE0);
    c->r[8] = 0x44010000u;
    c->r[6] = (uint32_t)(int32_t)(int16_t)(ARG(0) + 0x10);
    c->r[5] = c->r[20]; c->r[7] = c->r[18]; c->r[9] = 0xE;
    c->r[8] = 0x44008080u;
    c->r[31] = 0x088E76B8u; f_0880E788(c);
    c->r[22] = 0xC0;
    order_rows_draw(c);
}
